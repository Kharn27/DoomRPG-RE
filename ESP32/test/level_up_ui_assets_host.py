#!/usr/bin/env python3
from pathlib import Path
import zlib, re
root=Path(__file__).resolve().parents[2]
src=(root/'ESP32/src/esp_level_up_ui.c').read_text()
header=(root/'ESP32/include/esp_level_up_ui.h').read_text()
base=root/'sdroot/doomrpg/img'
assert '#define ESP_LU_BASE_PATH "/doomrpg/img/base_p1.rgb565"' in header
assert '#define ESP_LU_HEALTH_PATH "/doomrpg/img/health_restored_p1.rgb565"' in header
assert not (base/'level_up'/'base_p1.rgb565').exists()
assert not (base/'level_up'/'health_restored_p1.rgb565').exists()
for filename,chunk,count,name in [('base_p1.rgb565',5120,30,'baseCrc'),('health_restored_p1.rgb565',254,11,'healthCrc')]:
    raw=(base/filename).read_bytes()
    assert len(raw)==chunk*count
    table=re.search(r'EspLevelUpUi_'+name+r'\[[^\]]+\]=\{([^}]+)\}',src).group(1)
    expected=[int(x,16) for x in re.findall(r'0x([0-9a-f]+)U',table)]
    assert expected==[zlib.crc32(raw[i:i+chunk]) for i in range(0,len(raw),chunk)]
print('PASS LEVEL-UP-UI exact SD asset sizes and CRC tables')
