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
    assert 'kLevelUpBaseRom[' not in generated and 'kLevelUpLz4Rom[' not in generated
    def array(name):
        match=re.search(name+r'\[[^\]]+\] = \{([^}]+)\}',generated)
        assert match,name
        return [int(x,16) for x in re.findall(r'0x([0-9a-f]+)',match.group(1))]
    indices=bytes(array('kLevelUpIndexRom'))
    palette=array('kLevelUpIndexPalette')
    crcs=array('kLevelUpIndexCrc')
    assert len(indices)==76800 and len(palette)==256 and len(crcs)==30
    assert all(0<=p<=65535 for p in palette)
    raw=builder['recompose']('base_p1.rgb565',(base/'base_p1.rgb565').read_bytes())
    ref_indices,ref_palette,ref_crcs,expanded=builder['encode_index8'](raw)
    assert indices==ref_indices and palette==ref_palette and crcs==ref_crcs
    # Compile a host expansion oracle over the real generated flash arrays.
    import subprocess
    oracle=Path(tmp)/'index.cpp'
    oracle.write_text(r'''
#include "level_up_rom.h"
#include <cstdio>
#include <cassert>
int main(){
    for(unsigned i=0;i<sizeof(kLevelUpIndexRom);++i){
        const uint16_t p=kLevelUpIndexPalette[kLevelUpIndexRom[i]];
        assert(putchar(p&255)!=EOF&&putchar(p>>8)!=EOF);
    }
    assert(fwrite(kLevelUpHealthRom,1,sizeof(kLevelUpHealthRom),stdout)==sizeof(kLevelUpHealthRom));
}
''')
    exe=Path(tmp)/'index'
    subprocess.run(['c++','-std=c++11','-Wall','-Wextra','-Werror','-O2',str(oracle),'-o',str(exe)],check=True)
    health=builder['recompose']('health_restored_p1.rgb565',(base/'health_restored_p1.rgb565').read_bytes())
    assert subprocess.check_output([str(exe)])==expanded+health
    assert crcs==[zlib.crc32(expanded[i:i+5120]) for i in range(0,len(expanded),5120)]
    print('PASS LEVEL UP INDEX8 global palette, exact quantized RGB565 expansion, canonical health overlay')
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
