#!/usr/bin/env python3
from pathlib import Path
import zlib, re, runpy, hashlib
root=Path(__file__).resolve().parents[2]
src=(root/'ESP32/src/esp_level_up_ui.c').read_text()
header=(root/'ESP32/include/esp_level_up_ui.h').read_text()
base=root/'sdroot/doomrpg/img'
assert '#define ESP_LU_BASE_PATH "/doomrpg/img/base_p1.rgb565"' in header
assert '#define ESP_LU_HEALTH_PATH "/doomrpg/img/health_restored_p1.rgb565"' in header
assert not (base/'level_up'/'base_p1.rgb565').exists()
assert not (base/'level_up'/'health_restored_p1.rgb565').exists()
builder=runpy.run_path(str(root/'ESP32/scripts/generate_level_up_rom.py'))
for filename,chunk,count,name in [('base_p1.rgb565',5120,30,'baseCrc'),('health_restored_p1.rgb565',338,15,'healthCrc')]:
    original=(base/filename).read_bytes()
    assert hashlib.sha256(original).hexdigest()==builder['SOURCE_SHA'][filename]
    raw=builder['recompose'](filename,original)
    if name=='baseCrc':
        assert raw[:58*640]==original[:58*640]
        assert raw[174*640:]==original[174*640:]
    else:
        assert len(original)==2794
    assert len(raw)==chunk*count
    table=re.search(r'EspLevelUpUi_'+name+r'\[[^\]]+\]=\{([^}]+)\}',src).group(1)
    expected=[int(x,16) for x in re.findall(r'0x([0-9a-f]+)U',table)]
    assert expected==[zlib.crc32(raw[i:i+chunk]) for i in range(0,len(raw),chunk)]
print('PASS LEVEL-UP-UI original artwork SHA and recomposed ROM sizes/CRC tables')

# Verify generated ROM is exactly equal to the canonical byte source and the
# enlarged app leaves the full PAK cache valid, sector-aligned and disjoint.
import tempfile, struct
with tempfile.TemporaryDirectory() as tmp:
    out=Path(tmp)/'level_up_rom.h'
    builder['generate'](root,out,reference=True)
    generated=out.read_text()
    for name,filename in [('kLevelUpBaseRom','base_p1.rgb565'),('kLevelUpHealthRom','health_restored_p1.rgb565')]:
        data=re.search(name+r'\[[^\]]+\] = \{([^}]+)\}',generated)
        assert data
        actual=bytes(int(x,16) for x in re.findall(r'0x([0-9a-f]{2})',data.group(1)))
        assert actual==builder['recompose'](filename,(base/filename).read_bytes())
    # Production arrays must reconstruct exactly the quantized RGB565 image.
    builder['generate'](root,out)
    generated=out.read_text()
    assert all(n+'[' not in generated for n in ('kLevelUpBaseRom','kLevelUpLz4Rom','kLevelUpIndexRom'))
    def array(name):
        match=re.search(name+r'\[[^\]]+\] = \{([^}]+)\}',generated)
        assert match,name
        return [int(x,16) for x in re.findall(r'0x([0-9a-f]+)',match.group(1))]
    pack=bytes(array('kLevelUpIndexLz4Rom'))
    offsets=array('kLevelUpIndexOffsets')
    palette=array('kLevelUpIndexPalette')
    crcs=array('kLevelUpIndexCrc')
    assert len(pack)==57912 and len(offsets)==31 and len(palette)==256 and len(crcs)==30
    assert offsets[0]==0 and offsets[-1]==len(pack)
    assert all(0<b-a<=2560 for a,b in zip(offsets,offsets[1:]))
    assert all(0<=p<=65535 for p in palette)
    raw=builder['recompose']('base_p1.rgb565',(base/'base_p1.rgb565').read_bytes())
    ref_indices,ref_palette,ref_crcs,expanded=builder['encode_index8'](raw)
    assert hashlib.sha256(ref_indices).hexdigest()==builder['P3_INDEX_SHA']
    assert palette==ref_palette and crcs==ref_crcs
    # Compile a host expansion oracle over the real generated flash arrays.
    import subprocess
    oracle=Path(tmp)/'index.cpp'
    oracle.write_text(r'''
#include "level_up_rom.h"
#include "esp_level_up_index_lz4.h"
#include <cstdio>
#include <cassert>
#include <cstring>
#include <initializer_list>
using namespace EspLevelUpIndexLz4;
int main(){
    uint16_t guarded[Pixels+2], *band=guarded+1;
    auto reset=[&](){for(auto &p:guarded)p=0xa55a;};
    auto guards=[&](){assert(guarded[0]==0xa55a && guarded[Pixels+1]==0xa55a);};
    for(unsigned b=0;b<30;++b){
        reset();
        const size_t begin=kLevelUpIndexOffsets[b],end=kLevelUpIndexOffsets[b+1];
        assert(decodeIndices(kLevelUpIndexLz4Rom,sizeof(kLevelUpIndexLz4Rom),begin,end,band,Pixels));
        guards();
        for(unsigned i=Pixels/2;i<Pixels;++i)assert(band[i]==0xa55a);
        assert(fwrite(band,1,Pixels,stdout)==Pixels);
        assert(expand(band,Pixels,kLevelUpIndexPalette));
        guards();
        for(unsigned i=0;i<Pixels;++i){
            const uint16_t p=band[i];
            assert(putchar(p&255)!=EOF&&putchar(p>>8)!=EOF);
        }
        // Every proper prefix of each compressed block must fail.
        if(end-begin<Pixels)for(size_t cut=begin;cut<end;++cut){
            reset();
            assert(!decodeIndices(kLevelUpIndexLz4Rom,sizeof(kLevelUpIndexLz4Rom),begin,cut,band,Pixels));
            guards();
            for(unsigned i=Pixels/2;i<Pixels;++i)assert(band[i]==0xa55a);
        }
    }
    reset();
    uint8_t raw[Pixels+1];
    for(unsigned i=0;i<Pixels+1;++i)raw[i]=uint8_t(i);
    assert(decodeIndices(raw,sizeof(raw),0,Pixels,band,Pixels));
    assert(memcmp(band,raw,Pixels)==0);
    assert(expand(band,Pixels,kLevelUpIndexPalette));
    for(unsigned i=0;i<Pixels;++i)assert(band[i]==kLevelUpIndexPalette[raw[i]]);
    guards();
    reset();
    const uint8_t zeroOffset[]={0x10,0x42,0,0,0};
    const uint8_t farOffset[]={0x10,0x42,2,0,0};
    const uint8_t truncated[]={0xf0,255};
    const uint8_t tooLong[]={0x1f,0x42,1,0,255,255,255,255,255,255,255,255,255,255,255,0,0};
    for(const auto* p:{zeroOffset,farOffset})assert(!decodeIndices(p,5,0,5,band,Pixels));
    assert(!decodeIndices(truncated,sizeof(truncated),0,sizeof(truncated),band,Pixels));
    assert(!decodeIndices(tooLong,sizeof(tooLong),0,sizeof(tooLong),band,Pixels));
    assert(!decodeIndices(raw,sizeof(raw),0,Pixels+1,band,Pixels));
    assert(!decodeIndices(raw,sizeof(raw),1,0,band,Pixels));
    assert(!decodeIndices(raw,sizeof(raw),0,sizeof(raw)+1,band,Pixels));
    assert(!decodeIndices(raw,sizeof(raw),0,Pixels,band,Pixels-1));
    assert(!decodeIndices(nullptr,sizeof(raw),0,Pixels,band,Pixels));
    assert(!decodeIndices(raw,sizeof(raw),0,Pixels,nullptr,Pixels));
    assert(!expand(band,Pixels-1,kLevelUpIndexPalette));
    assert(!expand(band,Pixels,nullptr));
    guards();
    for(unsigned i=Pixels/2;i<Pixels;++i)assert(band[i]==0xa55a);
    assert(fwrite(kLevelUpHealthRom,1,sizeof(kLevelUpHealthRom),stdout)==sizeof(kLevelUpHealthRom));
}
''')
    exe=Path(tmp)/'index'
    subprocess.run(['c++','-std=c++11','-Wall','-Wextra','-Werror','-O2','-I',str(root/'ESP32/include'),str(oracle),'-o',str(exe)],check=True)
    health=builder['recompose']('health_restored_p1.rgb565',(base/'health_restored_p1.rgb565').read_bytes())
    actual=subprocess.check_output([str(exe)])
    expected=b''.join(ref_indices[i*2560:(i+1)*2560]+expanded[i*5120:(i+1)*5120] for i in range(30))+health
    assert actual==expected
    assert len(pack)+512+124+120+len(health)==63738
    assert crcs==[zlib.crc32(expanded[i:i+5120]) for i in range(0,len(expanded),5120)]
    print('PASS LEVEL UP INDEX8 LZ4 exact P3 indices and RGB565, raw passthrough, truncations, bounds, canaries and canonical health overlay')
parts={}
for line in (root/'ESP32/partitions_cyd_raw_pak.csv').read_text().splitlines():
    if not line.strip() or line.lstrip().startswith('#'):continue
    fields=[f.strip() for f in line.split(',')]
    parts[fields[0]]=(int(fields[3],0),int(fields[4],0))
# P2k combined runner: exact new layout; retain all full-PAK and boundary checks.
assert parts['app0']==(0x10000,0x180000) and parts['spiffs']==(0x190000,0x260000)
assert parts['app0'][0]+parts['app0'][1]==parts['spiffs'][0]
assert parts['spiffs'][0]+parts['spiffs'][1]==parts['coredump'][0]
assert parts['coredump'][0]+parts['coredump'][1]==0x400000
pak=(root/'sdroot/DoomRPG-ESP32.pak').read_bytes()
magic,version,count,index_offset,data_offset=struct.unpack_from('<8sIIII',pak)
align=lambda x:(x+4095)&~4095
end=align(align(4096+count*20)+len(pak)-data_offset)
assert 0<data_offset<len(pak) and end<=parts['spiffs'][1]
print('PASS LEVELUP ROM exact bytes / full PAK fits, remaining=%d'% (parts['spiffs'][1]-end))

# LOAD/SAVE P5: exact lossless base and independent regional access.
with tempfile.TemporaryDirectory() as tmp:
    tmp=Path(tmp)
    load=runpy.run_path(str(root/'ESP32/scripts/generate_load_save_rom.py'))
    load['generate'](root,tmp/'load.h')
    generated=(tmp/'load.h').read_text()
    assert 'kLoadBaseRom[' not in generated
    def load_array(name):
        match=re.search(name+r'\[[^\]]+\] = \{([^}]+)\}',generated)
        assert match,name
        return [int(x,16) for x in re.findall(r'0x([0-9a-f]+)',match.group(1))]
    pack=bytes(load_array('kLoadBaseLz4Rom'))
    offsets=load_array('kLoadBaseOffsets')
    overlays=bytes(load_array('kLoadPackRom'))
    raw=(base/'load_save'/'base_p3.rgb565').read_bytes()
    assert overlays==(base/'load_save'/'overlays_p3.rgb565').read_bytes()
    assert len(offsets)==31 and offsets[0]==0 and offsets[-1]==len(pack)
    assert len(pack)+124<len(raw)
    oracle=tmp/'load.cpp'
    oracle.write_text(r'''
#include "load.h"
#include "esp_ui_asset_block.h"
#include <cassert>
#include <cstdio>
#include <cstring>
int main(){
    uint8_t guard[5122],*band=guard+1;
    for(unsigned order=0;order<30;++order){
        const unsigned block=(order*7)%30;
        const size_t a=kLoadBaseOffsets[block],b=kLoadBaseOffsets[block+1];
        memset(guard,0xa5,sizeof guard);
        assert(EspUiAssetBlock::decode(kLoadBaseLz4Rom,sizeof(kLoadBaseLz4Rom),a,b,band,5120,5120));
        assert(guard[0]==0xa5&&guard[5121]==0xa5);
        assert(fwrite(band,1,5120,stdout)==5120);
        if(b-a<5120)for(size_t cut=a;cut<b;++cut){
            assert(!EspUiAssetBlock::decode(kLoadBaseLz4Rom,sizeof(kLoadBaseLz4Rom),a,cut,band,5120,5120));
            assert(guard[0]==0xa5&&guard[5121]==0xa5);
        }
        assert(!EspUiAssetBlock::decode(kLoadBaseLz4Rom,sizeof(kLoadBaseLz4Rom),a,b,band,5120,5119));
        assert(!EspUiAssetBlock::decode(kLoadBaseLz4Rom,sizeof(kLoadBaseLz4Rom),b,a,band,5120,5120));
        assert(!EspUiAssetBlock::decode(kLoadBaseLz4Rom,sizeof(kLoadBaseLz4Rom),a,sizeof(kLoadBaseLz4Rom)+1,band,5120,5120));
        assert(guard[0]==0xa5&&guard[5121]==0xa5);
    }
    assert(fwrite(kLoadPackRom,1,sizeof(kLoadPackRom),stdout)==sizeof(kLoadPackRom));
}
''')
    exe=tmp/'load'
    subprocess.run(['c++','-std=c++11','-Wall','-Wextra','-Werror','-O2','-I',str(root/'ESP32/include'),str(oracle),'-o',str(exe)],check=True)
    actual=subprocess.check_output([str(exe)])
    assert actual==b''.join(raw[i*5120:(i+1)*5120] for i in [(n*7)%30 for n in range(30)])+overlays
    print('PASS LOAD/SAVE exact lossless RGB565 random-access bands, raw overlays, bounds, truncations, canaries')
