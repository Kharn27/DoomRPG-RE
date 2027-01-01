# RES60-P64 — Junction Destroyed and Reactor static preview (candidate)

P63 double CI and bounded CYD PASS, docs-only e04bfe989d39dbb0536e65944ac42efe99ea706b. Main 36501ca1f103b6321869b2eae2bdb327bea6490a ancestor; same branch agent/esp32-res60-p1, Draft PR364, no merge.

Freeze P63 108 camera FNVs and 24 tile IDs for Sector4/5/6 (both traversal orders). Keep prior golden and pass tags. New explicit sweep predicate admits Junction Destroyed ID10 /junction_destroyed.bsp (474 lines, arena12342) and Reactor ID12 /reactor.bsp (527 lines, arena13179). Preserve numbered-sector predicate; Items and Endgame remain excluded. Same inventory/lease admission and capacity guards; each map independently attempts eight spawn views +64 tile views + exact restore and release. Strict eight-cell planner retained; if fewer eligible cells are found this candidate fails closed rather than lowering coverage silently. Always restore Entrance. No raster/codec changes or added framebuffer/heap owners; existing 144B witness and 16B tile list. Host fixtures extend foreign-key isolation to eleven maps. No local build claimed.

Hardware: START, center once, complete grouped sweep, MENU. Require all historical checks and P63-GOLDEN-PASS mapId=5/6/7 spawn=8/8 tiles=64/64; SECTOR-PASS mapId=10 and 12 completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 exact=1 released=1. LATE-MULTIMAP-PASS destroyed=1 reactor=1 prior=1 entranceExact=1. Verify Reactor WIDE 527 readerCalls, cold scratch <=6144; Junction Destroyed old 12B path; all material/sprite deferrals, heap8/min/largest, return MENU, MAPFLASH no erase/write. No gameplay/audio or independent legacy pixel parity. CI/CYD pending.

## Material evidence — 2 December 2026 — bounded static CYD PASS

Serial platformio-device-monitor-261202-104324.log, 2392271 bytes, 21717 splitlines, SHA256 dc4dcdece3ddbffb35ff532859a169d183aa1c4e22cf74b1db58f5dca9a9b975. Tested candidate context 468e3f6cb09a7137b482d01190a9365f8d20f439; push CI46852929396 and PR46852941002 SUCCESS on exact SHA. 1148 P7 FRAME reports; all historical passes and P63 golden map5/6/7 8/8+64/64 PASS (216 checks). CATALOG-PASS valid13/13 geometryEligible13 capacity682 maxLines676 maxArena18110. SECTOR-PASS map10 and12 completed8 matched4 tiles8 tileCompleted64 tileMatched32 exact1 released1. LATE-MULTIMAP-PASS destroyed1 reactor1 prior1 entranceExact1. Return MENU FNV20b23b34, Entrance heap8 105748, BOOT-HIT erase/write0, no panic/watchdog. Single framebuffer55296B, scratch6144B, no gameplay/audio.

| Map | Arena/FNV | CRC | Heap8 | Min cumulative | Warm rays mean/max us | Frame mean us | Draws/pixels |
|---|---|---|---|---|---|---|---|
|Junction Destroyed|12342/ce8d49c7|04cf8f8a|107340|83092|10147/28920|209891|266/199753|
|Reactor|13179/1dfcf8c7|982c391d|106384|83092|13266/42585|214590|484/195335|

Largest8 57332 throughout new views; both maps report deferred=2 in every P43 SPRITES report, unsupportedCols=0 in all 144 warm reports. Reactor cold WIDE lines527 candidates167 usedBytes1503 scratch6144 readerCalls527. This is repeatability, not complete sprite admission or independent legacy pixel parity.

### Map 10
Spawn: 30edee4b/7988a15c/376453dd/1f77894e

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|865|c68dda76|6c1c7cbe|9683fb81|a7c032be|
|233|f6116f9e|d0f665f0|8a52baaf|206f44de|
|975|cafe25ea|be56c4dd|a5dc5084|d0d9d2c9|
|990|0c3b91cd|c6f01135|326adf6c|6041cd4a|
|549|e8f45f6a|346766f4|f539f6d0|06a23fc6|
|560|da02f381|7e1188d4|742edd2f|6eb77af8|
|746|5531a64a|897364ea|7ab114cd|d0df126d|
|787|26943e9d|8fb6956a|67c2a1b9|0450b8ad|

### Map 12
Spawn: aaa54ad4/e9d11996/7ebdc8ff/b5057cab

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|821|60d8e8e9|b87d331e|cfdb9019|57369c8e|
|345|08013ed9|1b1c459d|632ea41a|b0dbed7e|
|525|6e213028|084da752|9ea59fd7|3c074576|
|708|27590968|935edda2|58132c38|77e62593|
|908|a015666f|f674a932|ccf34d41|0e727177|
|303|f1921c14|8b00af3a|e3cc6894|c1baf109|
|468|cd84aea8|c4325f04|d69d7fd9|802e5829|
|452|ad7cdd47|36a9c913|067ec5b6|c5fc564e|

72 camera witnesses and 16 tile IDs; reverse sequence verified independently from Serial. Turns are spawn-relative.
