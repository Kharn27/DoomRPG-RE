# MAPFLASH-V2 P7b2 — CYD + CI functional PASS / performance REJECTED

Serial platformio-device-monitor-261130-234743.log, 415870 bytes, 3084 splitlines, SHA256 182f8e616ccebacf54b34bbe5062116249d0983018fe5de0247837f0b33c1756. Contextual candidate 10a26a06826bf51bbea0989d9b5480d098e9d648. Push CI 46524103560 and PR CI 46524113993 SUCCESS. One POWERON, alternate panel. Three FNV-MAPPED:
| scope | mapUs | scanUs | unmapUs | sumUs |
|---|---:|---:|---:|---:|
| boot |7550|431002|6290|444842|
| Junction |7579|431031|6300|444910|
| Sector1 |7593|431015|6299|444907|

All 2452554B, 38 windows, FNV4eb90778, liveHandles=0. No mmap unavailable/bypass. P7ab boot raw 308699+113690=422389us; mmap +22453us (+5.3%). CRC-PASS552423us/241 files unchanged, BOOT-HIT1000544 vs977017us. BOOT-ADOPT125948us, full HIT467260/467532us, HANDOFF17381us, 2 CRC-REUSE. SD open 6835/6663/6638/6666us, 10/241. 3 BSP probes 16521+21051+16521=54093B, exact CRC f60dfb2b/4a2c5800/f60dfb2b. 48/48 RA2B flash sdRangeUs=0, three READY NULL, reserve11364/20136/13400, RELEASE1383/2752/1409ms (nonpaired). Two EXIT-CONFIRMED saveWrite=no, no observed erase/write/underrun/underflow/recovery/queueOverflow/drop/rejected SFX. No physical fault injection or new SAVE. Functional success but slower; do not retain production mmap. Restore exact P7ab raw scanner and recovery harness; no proof or format change. P7c separate boundary.

