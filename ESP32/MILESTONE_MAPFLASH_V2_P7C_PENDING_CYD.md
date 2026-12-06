# MAPFLASH-V2 P7c / FINAL — CYD + CI PASS

## Candidat et preuves
Firmware contextual `113f5910e25afadf7a4b2ce4a5e7b784cfbd15d5` (main `8eca2bd3ae931323c0fa215142fc33b843f5396f`), PR #490. CI push 46531685375 and PR 46531696970 completed SUCCESS; PR job PlatformIO esp32-cyd includes all six MAPFLASH host suites, classic/alternate release, diagnostic bringup and production trace builds. No local build claimed.

Serial `platformio-device-monitor-261201-004529.log`: 268307 bytes, 1963 splitlines, SHA256 `70ff9e01462b0d28bb10cb61d1538cebff5c3e59ac5ce66abb8180f021e27ff3`. One POWERON, ESP32-D0WD-V3 rev3, 240MHz, 4MiB flash, no PSRAM, alternate-panel, P7c banner. Last line truncated during menu music SIGNAL after second successful EXIT; no inference from truncated suffix.

## P7c hardware
Three authoritative source probes, all 241 entries/4820B/10 calls, FNV3a51cc4d, times 7487/7483/7443us. At lines 1395–1400, 1422–1427, 1434–1439: map2/map9/map2; 16521/21051/16521B, CRC f60dfb2b/4a2c5800/f60dfb2b; all PROBE-LEASE backing=verified-flash sdFile=CLOSED logical=1 epoch=5 followed by PROBE-READ verified-flash, no cache pollution. Total 54093B BSP payload, zero SD payload. CHANGEMAP source9 target2 COMMIT and READY. Logical lease still prohibits general verifiedFlashLeaseEpoch and duplicate begin; revocation/read error fail closed; explicit SD route retains SD file. Host tests witness closure, idempotent end, duplicate begin, epoch/read failures, unchanged audio policy. No hardware negative fault injection in this run.

## Timings and invariants
| witness | us |
|---|---:|
| boot raw FNV (308077+113663) | 421740 |
| Junction raw FNV (308066+113659) | 421725 |
| Sector1 raw FNV (308068+113665) | 421733 |
| CRC-PASS | 552438 |
| BOOT-HIT | 976359 |
| BOOT-ADOPT | 125861 |
| Junction full HIT | 440611 |
| Sector1 full HIT | 440933 |
| same-target HANDOFF | 17253 |

All FNV scans 599 calls/2452554B, FNV4eb90778, scratch4096. CRC 241 files, 0 directories, 2452554B; two CRC-REUSE scope boot-identity, no changes to proof criteria. Four ordinary SD open scans 6948/6724/6674/6707us, 10 vs 241 calls, boot only FNV. Four SD plan scans 7219/7194/7233/7219us. Seven flash INDEX-BATCH 1858–1956us. Cache geometry unchanged: PAK2457398B, index4820B, staged payload2452554B, metadata12288B, partition2752512B, 13/13 BSP, common2226920B + all BSP225634B; max BSP25706B. Plan-only headroom479232B is lower-bound planning geometry, not free space in all-maps layout. Physical partition minus metadata minus staged payload = 287670B, not claim of allocatable firmware flash.

Fresh Entrance, LOAD Junction, actual Sector1 transition RELEASE1401/2866/1397ms (nonpaired, not proof of total loading speedup). Three ENGINESESSION READY shapeData=0x0 mediaTexels=0x0; reserve11364/20136/13400B. 48/48 RA2B frames flash sdRangeUs=0. Five reported eraseBytes/writeBytes both zero; no observed strict miss or probe failure. Audio counters: 23 underruns=0 witnesses, 5 underflows=0, 11 recoveries=0, 17 recoveryStarts=0, 6 queueOverflow=0/drop=0/sfxRejectedTrack=0. Two SYS EXIT and SYSEXIT MENU-READY, saveWrite=no, resident empty. Existing LOAD exercised, no new SAVE. No changed PAK, fresh rebuild or physical interrupted-write test this session; host recovery and corruption matrices passed.

## Final campaign audit
- P7a: SD open index batching 25 records/500B, preserves per-entry bounds/order validation and boot FNV; 241->10 calls (-95.85%).
- P7b1: byte CRC32 table preserves reflected IEEE CRC and initial/final XOR. P6c634962us -> P7c552438us (-13.0%); BOOT-HIT1058306->976359us (-7.7%). No claim of faster whole loading or more RAM. Table adds 960 constant bytes vs nibble table, no persistent heap owner.
- P7b2: mmap functionally passed but +5.3% boot FNV time; removed, exact raw FNV and recovery harness restored before P7c. No runtime mmap or SDK header additions retained.
- P7b3: combined CRC/FNV scan not implemented; hash-sorted index does not prove physical non-overlap/coverage; retain independent validations. Future optimization requires actual PAK layout evidence, bounded scratch and corruption oracle.
- P7c: SD file released after authoritative index and exact entry match, logical ownership and epoch checks retained. No permission change for audio, no concurrent SD, no ZIP, no new explicit owner, unchanged PAK/partition/DMF2-v2.
- Final diff restricted to PAK source/header, four existing MAPFLASH host tests and docs. No renderer/gameplay/audio/save/partition changes in P7 delta from current main. CI full host and firmware green. This post-test commit is docs-only. No further firmware flash required for this campaign provided main stays compatible; maintainer decides merge. Issue #476 broader historical recovery/format scope not automatically closed.

