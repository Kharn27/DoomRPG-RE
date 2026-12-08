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
    # Compile the real bounded decoder on host, then verify every byte of
    # every generated block, including overlap and corrupted stream guards.
    import subprocess
    builder['generate'](root,out)
    assert 'kLevelUpBaseRom[' not in out.read_text()
    raw=builder['recompose']('base_p1.rgb565',(base/'base_p1.rgb565').read_bytes())
    health=builder['recompose']('health_restored_p1.rgb565',(base/'health_restored_p1.rgb565').read_bytes())
    oracle=Path(tmp)/'oracle.cpp'
    oracle.write_text(r'''
#include "esp_lz4_block.h"
#include "level_up_rom.h"
#include <cstdio>
#include <cassert>
int main(){
    uint8_t out[5122]={};
    out[0]=0x71;out[5121]=0x72;
    assert(kLevelUpLz4Offsets[0]==0&&kLevelUpLz4Offsets[30]==sizeof(kLevelUpLz4Rom));
    for(unsigned i=0;i<30;++i){
        const auto a=kLevelUpLz4Offsets[i],b=kLevelUpLz4Offsets[i+1];
        assert(b>a&&b-a<=5120&&b<=sizeof(kLevelUpLz4Rom));
        if(b-a==5120)memcpy(out+1,kLevelUpLz4Rom+a,5120);
        else assert(EspLz4Block::decode(kLevelUpLz4Rom+a,b-a,out+1,5120));
        assert(out[0]==0x71&&out[5121]==0x72);
        assert(fwrite(out+1,1,5120,stdout)==5120);
    }
    assert(fwrite(kLevelUpHealthRom,1,sizeof(kLevelUpHealthRom),stdout)==sizeof(kLevelUpHealthRom));
    const uint8_t overlap[]={0x15,'A',1,0,0x50,'B','C','D','E','F'};
    uint8_t small[17]={};small[0]=1;small[16]=2;
    assert(EspLz4Block::decode(overlap,sizeof overlap,small+1,15));
    assert(memcmp(small+1,"AAAAAAAAAABCDEF",15)==0&&small[0]==1&&small[16]==2);
    for(size_t n=0;n<sizeof overlap;++n)
        assert(!EspLz4Block::decode(overlap,n,small+1,15));
    const uint8_t badOffset[]={0x10,'A',0,0,0x50,'B','C','D','E','F'};
    const uint8_t badFar[]={0x10,'A',2,0,0x50,'B','C','D','E','F'};
    const uint8_t badLen[]={0xf0,255,255};
    assert(!EspLz4Block::decode(badOffset,sizeof badOffset,small+1,15));
    assert(!EspLz4Block::decode(badFar,sizeof badFar,small+1,15));
    assert(!EspLz4Block::decode(badLen,sizeof badLen,small+1,15));
    assert(!EspLz4Block::decode(overlap,sizeof overlap,small+1,14));
    assert(small[0]==1&&small[16]==2);
}
''')
    exe=Path(tmp)/'oracle'
    subprocess.run(['c++','-std=c++11','-Wall','-Wextra','-Werror','-O2',
                    '-I'+str(root/'ESP32/include'),str(oracle),'-o',str(exe)],check=True)
    assert subprocess.check_output([str(exe)])==raw+health
    print('PASS LEVEL UP LZ4 production decoder / byte-exact full image and overlay / malformed blocks')
    # Optional host-only palette comparison. No Pillow dependency in firmware build.
    try:
        from PIL import Image,ImageChops,ImageStat
    except ImportError:
        print('SKIP host palette comparison: Pillow unavailable')
    else:
        rgb=bytearray()
        for (p,) in struct.iter_unpack('<H',raw):
            r,g,b=p>>11,(p>>5)&63,p&31
            rgb.extend(((r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)))
        original=Image.frombytes('RGB',(320,240),bytes(rgb))
        for rows in (240,40,8):
            restored=Image.new('RGB',original.size)
            for y in range(0,240,rows):
                crop=original.crop((0,y,320,y+rows))
                quant=crop.quantize(colors=256,dither=Image.Dither.NONE)
                pal=quant.getpalette()
                # Measure the actual RGB565 palette, not 24-bit ideal colors.
                for i in range(0,len(pal),3):
                    r,g,b=pal[i]>>3,pal[i+1]>>2,pal[i+2]>>3
                    pal[i:i+3]=[(r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)]
                quant.putpalette(pal)
                restored.paste(quant.convert('RGB'),(0,y))
            rms=ImageStat.Stat(ImageChops.difference(original,restored)).rms
            print('[LEVELUP-INDEX8-HOST] paletteRows=%d bytes=%d RGB_RMS=%s' %
                  (rows,76800+(240//rows)*512,rms))
parts={}
for line in (root/'ESP32/partitions_cyd_raw_pak.csv').read_text().splitlines():
    if not line.strip() or line.lstrip().startswith('#'):continue
    fields=[f.strip() for f in line.split(',')]
    parts[fields[0]]=(int(fields[3],0),int(fields[4],0))
assert parts['app0']==(0x10000,0x170000) and parts['spiffs']==(0x180000,0x270000)
assert parts['app0'][0]+parts['app0'][1]==parts['spiffs'][0]
assert parts['spiffs'][0]+parts['spiffs'][1]==parts['coredump'][0]
assert parts['coredump'][0]+parts['coredump'][1]==0x400000
pak=(root/'sdroot/DoomRPG-ESP32.pak').read_bytes()
magic,version,count,index_offset,data_offset=struct.unpack_from('<8sIIII',pak)
align=lambda x:(x+4095)&~4095
end=align(align(4096+count*20)+len(pak)-data_offset)
assert 0<data_offset<len(pak) and end<=parts['spiffs'][1]
print('PASS LEVELUP ROM exact bytes / full PAK fits, remaining=%d'% (parts['spiffs'][1]-end))
