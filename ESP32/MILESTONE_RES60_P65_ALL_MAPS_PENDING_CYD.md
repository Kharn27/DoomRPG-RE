# RES60-P65 — all original BSP static preview (candidate)

P64 double CI and bounded CYD PASS, docs-only 51061a1ac13ba0901e5a1e67de6f5f49c678c735. Main 36501ca1f103b6321869b2eae2bdb327bea6490a ancestor; same branch agent/esp32-res60-p1 and Draft PR364, no merge.

Freeze P64 72 camera FNVs and 16 tile IDs for Junction Destroyed and Reactor (both traversal orders). Preserve all historical guards and tags. Admit Items ID11 /items.bsp (4 lines, arena3345, CRC548142ea, spawn73 angle0) and Endgame ID13 /endgame.bsp (28 lines, arena3095, CRC39999137, spawn878 angle64). These are small original BSPs, not ordinary sectors. Their diagnostic plan samples at most 8 distinct clear tiles other than spawn, bounded by the raw line extent with the cardinal 16-unit camera offset inside. Farthest-first Manhattan, deterministic lower-index ties. At least one witness required; actual plan count is logged and all planned views must replay exactly. This is not a polygon or reachability proof: existing geometry guards remain strict. Prior maps retain exactly eight witnesses each. Each small map independently attempts eight spawn views, 8*N tile views, and exact spawn restoration/release. Always restore Entrance. No raster/codec changes or added framebuffer/heap owners; existing witness and tile arrays reused. Host fixtures test the small planner (partial count, blocked cells, deterministic replay, read failure, line bounds) and all 13 inventory/lease identities. No local build claimed.

Hardware: START, center once, complete grouped sweep, MENU. Require all historical checks and P64-GOLDEN-PASS mapId=10/12 spawn=8/8 tiles=64/64; SMALL-PLAN mapId=11/13 tiles=N (1..8) ok=1; SECTOR-PASS mapId=11/13 completed=8 matched=4 tiles=N tileCompleted=8*N tileMatched=4*N exact=1 released=1. ALL-MAPS-PASS items=1 endgame=1 prior=1 entranceExact=1. Verify actual witness counts, CRC/FNV, deferred sprites, unsupported columns, heap/min/largest, return MENU, MAPFLASH no erase/write. This establishes bounded repeatability only; no gameplay/audio or independent legacy pixel parity. CI/CYD pending.

## CYD P65 partial PASS / runtime rejection (2 December 2026)

Serial platformio-device-monitor-261202-110432.log: 2375212 bytes, 21565 splitlines, SHA256 144795923d06de373114c95938357bd84652c0ba0b2ebed4c41fe6a9d89e0972. Candidate d347fd79085133980a6bd1f796351a0811223f50, push CI46855446045 and PR46855457053 SUCCESS. 1139 presented 3D frames, all historical and P64 golden passes (144 comparisons); catalog13/13. Items/Endgame CRC verified, then MAPRT FAILED unsupported plan/source before any arena/render; both SECTOR-FAIL completed=0 released=1. ALL-MAPS-FAIL items=0 endgame=0 prior=1 entranceExact=1. Heap8 min83092, largest57332, Entrance105748, MENU FNV20b23b34, boot-hit erase/write0. No hardware regression on eleven maps; no small-map render claimed.

Root cause: planIsSupported used stringsOffset >= blockMapOffset, rejecting valid zero-count string tables. Arena arithmetic (10B/node,10B/line,5B/sprite,256+2048+96 fixed) accounts for all 3345/3095 bytes; events, bytecodes and strings are zero by this plan. The real reader sets stringsOffset immediately after the count and blockMapOffset after the records; both equal when count is zero. buildStringOffsetTable already handles zero iterations correctly.

## P65b candidate

Permit equal string/block-map offsets iff strings=0, zero string data; require exact source span (2B per string length plus payload bytes), reject reversed ranges and inconsistent counts. This corrects the shared native runtime structural contract on the isolated branch; no production main change or renderer change. Add real reader + runtime synthetic fixtures with Items/Endgame record counts and a nonempty table including an empty string, malformed plan/no allocation checks, read fault cleanup, exact FNV replay. Log count and offsets for cold map admission. Retain all P65 sweep criteria. CI and CYD pending; a later render/planner rejection remains possible and must not be masked.

## P65b — CYD partial PASS, second frontier (2 December 2026)

Serial `platformio-device-monitor-261202-111907.log`: 2402482 bytes, 21818 Python splitlines, SHA256 `b744693c4776586929d6c3295e541e3842033be598279d987d93e86bc30f78c2`. Candidate context `0cb989048b20385ff5636a121dec0c9ed97bed33`, push CI [46858815482](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46858815482) and PR CI [46858831704](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46858831704) jobs SUCCESS. Main unchanged 36501ca1f103b6321869b2eae2bdb327bea6490a. 1150 P7 FRAME reports, all historical and P64 golden PASS, catalog13/13. Items zero strings source offsets990/990, runtime3345/892f55eb; Endgame zero strings offsets740/740, runtime3095/303e28b1. Both admitted and rendered, both released=1. Items spawn turns0..2 FNV 4b4ead86/a7c032be/74889fa9; turn3 camera608,144: P42 centerFront134 (179 parents), P43 FAIL CLOSED stage=edge-bounds; queue64 limit is independently insufficient for this density, stage can be stale; exact failing predicate not logged. Endgame spawn FNV 56f7de12/2c80efa7/f4de7b74/133d2716 and reverse exact; eight planned tiles766/737/984/965/756/745/793/892; first tile766 camera1952,1520 angle64, raycast hitColumns0 reads28, no tile frame presented. AABB-only sampling does not establish enclosed geometry. ALL-MAPS-FAIL items0 endgame0 prior1 entranceExact1. Heap8 min82984 (108 lower than P65), largest57332, Items117776 Endgame117868, Entrance105748, MENU20b23b34, MAPFLASH boot-hit no erase/write; no crash or watchdog signature. One 55296B framebuffer, 6144B scratch; no new gameplay/audio or legacy parity claim. Retain all historical goldens; the partial Items and exact Endgame spawn fingerprints above are evidence, not a complete new golden set.

## P65c candidate — bounded dense sprites and geometric witnesses

Keep P65b structural fix and every existing renderer/material guard. Items P42 centerFront134 exposes independent 64-candidate capacity defect; ambiguous old stage may also conceal asset failure. Reuse 64 slots in the existing 6144B loan: stable descending depth, ascending original parent/copy index, bounded re-scan for later batches, no discarded eligible sprite, no extra framebuffer, no dynamic allocation. Same single batch/order for old views, explicit batch count and edge-bounds failure identity. Keep original P42 near rules and decoder guards. No claim of legacy parent-group/bias parity. Endgame planner now requires actual center-adjacent wall intersection in each cardinal camera, in addition to original clear-cell/AABB/offset guards; no zero-hit frame acceptance, no change to raycast, at most eight witnesses and exact forward/reverse criteria unchanged. Test actual C queue helper against unbounded independent stable sort for 0/1/63/64/65/134/179/716 candidates, and disjoint-room AABB gap fixture. Frozen SDL history inverse restores exact pre-P65c source; host/firmware CI and CYD pending; local build not claimed. Test START, center once, complete grouped sweep, MENU; require ALL-MAPS-PASS and dense SPRITE-BATCHES with candidates>64, all historical hashes exact, no failures or truncated candidate counts. P66 deferred until material PASS.

## P65c — bounded CYD PASS (2 December 2026)

Serial `platformio-device-monitor-261202-114408.log`: 2681615 bytes, 24395 splitlines, SHA256 `ae9b5f5b3bb0ec1b5e7da7ba61bd84b43970bd6dba9627d365aa2d2036b23d77`. Code candidate context `8e760932deae86574ec3a815e2b5463b08ad05b5` (no independent firmware SHA in Serial), [push CI46862336597](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46862336597) and [PR CI46862348028](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46862348028) SUCCESS, main unchanged 36501ca1f103b6321869b2eae2bdb327bea6490a. 1285 P7 FRAME reports, all historical and P64 golden PASS, CATALOG-PASS valid13/13. Both small maps 8 spawn +64 tile frames, exact restore/release=1 and 8 distinct witness tiles. ALL-MAPS-PASS items=1 endgame=1 prior=1 entranceExact=1. Both prior defects resolved for these witnesses. 32 SPRITE-BATCHES reports, max273/5 batches, capacity64; Items previous failing turn3 now 248 candidates/4 batches, exact replay. Heap8 min82984 largest57332 unchanged, Items117776 Endgame117868, Entrance105748, restored FNV bff71bd5. Initial MENU20b23b34; capture ends at ALL-MAPS-PASS (no final MENU action observed). Boot-hit erase/write0; no panic/WDT/fail-closed. Single framebuffer55296B, scratch6144B. Remaining fully enabled deferrals TILE=4/8/2/2 on Sector2/Sector7/Junction Destroyed/Reactor respectively; no remaining other categories in fully enabled sampled reports. Static repeatability, not legacy pixel/gameplay parity.

### Items (map11)
Spawn turns 0..3: 4b4ead86/a7c032be/74889fa9/8da4984c.

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|950|3ab0e7c7|f9f306df|02f7f4db|7bfe69c0|
|310|214d0cf4|0be9cc29|7099bbca|7612f36f|
|620|fca457cb|2d870cac|a6eac167|a6cc7cf1|
|937|ff70bfda|c5f6b600|be0a3c25|6c1c7cbe|
|83|c3e85462|f8b5dbc9|a41de90c|01726b5b|
|238|cb106898|8c251f17|cfee9854|264512e0|
|393|e7aa6c14|52832768|7779d152|ea43ee31|
|465|d6f78a70|43578933|0f452f9d|8bdde0c7|

### Endgame (map13)
Spawn turns 0..3: 56f7de12/2c80efa7/f4de7b74/133d2716.

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|970|006c4b93|0e6051d4|008a50ed|8835047c|
|978|cf49fe90|29ff4fb7|008a50ed|b5b38bc4|
|842|38ae2a15|f1fd4d20|dd685da1|6570e2c0|
|849|6aa9557a|575e34f1|8710f724|b129feec|
|907|c64650c8|bcf12674|16c5389d|8980265c|
|912|74c27177|896037dd|16c5389d|ab324926|
|941|304852da|0372c137|7930236e|f83daadc|
|975|d774c800|51dfe4f9|008a50ed|94c2cd1c|

72 unique camera witnesses/144 forward+reverse comparisons, 16 tile IDs; extracted from actual P7 RASTER/P20 WARM sequence, reverse order and restoration independently checked. Turns are spawn-relative.
