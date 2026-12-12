# RES60-P66 — TILE source and texture lease audit (candidate)

P65c bounded CYD PASS 13/13, code 8e760932deae86574ec3a815e2b5463b08ad05b5, double CI SUCCESS. Evidence and full actual FNV table in [P65](MILESTONE_RES60_P65_ALL_MAPS_PENDING_CYD.md), docs-only bc091d24a00056dca343ee56a0024f952eac3419. Same branch agent/esp32-res60-p1, Draft PR364, no merge. Main 36501ca1f103b6321869b2eae2bdb327bea6490a unchanged.

Freeze Items/Endgame 72 camera witnesses and 16 tile IDs; require all 144 comparisons and existing historical goldens in the same automated sweep. P65c fully enabled frames defer only TILE (Sector2 4, Sector7 8, Destroyed 2, Reactor 2). Legacy Render_loadMap adds texture resource for TILE after checking CROSS IDs; Render_renderSpriteObject resolves mediaTexturesIds[i]+anim before CROSS and Render_renderSprite uses full width -32..32, height64, line flags0. Cardinal orientation, flip, TWO_SIDED, wall-attached nudge, animation and legacy span mode matter. Do not send TILE to bitshape decoder. No original pixel parity claim. Remaining implicit glow dependencies are separate from deferred classification.

P66 deliberately does not render this family yet: actual IDs and flags not in P65c Serial. Cold wall lease audit scans the immutable map, logs each active TILE source record, raw flags/coordinates, legacy static render mode, CROSS conflict, texture descriptor nibble offset and palette offset from the same validated wall lease. Confirm texture required in native bitset and lease admission; distinguish hidden/skipped/conflict, fail closed for bad source/mapping/count. All 13 map IDs expected active counts recorded from P65c; no extra heap owner, no new PAK reads, warm path unchanged, no pixel changes. Fixed pose audit refers to base texture only; animated mappings and raster behavior remain gated. C11 fixture covers active/hidden/skip/CROSS-conflict, missing texture, failed source, invalid bytes and coordinates. Existing historical tests retained. No local build claimed.

Test esp32-cyd-res60-inverted: START, center once, complete grouped sweep, then MENU. Require TILE-AUDIT-PASS for all 13 distinct map IDs, active counts 4/8/2/2 on IDs3/8/10/12, 0 otherwise, record mapped/conflict for every active parent. P65-GOLDEN-PASS mapId=11/13 spawn=8/8 tiles=64/64; ALL-MAPS-PASS items=1 endgame=1 prior=1 entranceExact=1. Verify heap, batch counts, no runtime ZIP or new allocations. CI/CYD pending. P67 will admit the recovered concrete TILE raster family only after audit.

## Material evidence — P66 CYD PASS (2 December 2026)

Serial platformio-device-monitor-261202-122544.log, 2686913 bytes, 24434 splitlines, SHA256 e4ff1f6375128823e8aad74ce5519b5f12b2ebfc11c4606e766b342d92ebcf18. Candidate context e9240048780e765d8b246aedfa9d61f98d3285c5, push CI46866088871 / PR46866099017 SUCCESS, exact main 36501ca1f103b6321869b2eae2bdb327bea6490a. 1285 P7 FRAME reports, all historical and P65 golden passes (144 new checks), ALL-MAPS-PASS items1 endgame1 prior1 entranceExact1. 14 cold audit reports (13 distinct IDs, Entrance twice), active16/mapped16/crossConflict0; no hidden or skipped TILE. Heap8 minimum82984 largest57332 unchanged vs P65c, Entrance105748. MENU action and FNV20b23b34 observed, plane metadata release556; boot-hit erase/write0; no FAIL/panic/watchdog. Single framebuffer55296, scratch6144.

| Map | Index | Logical | Info | x,y | Source nibble | Palette offset |
|---|---:|---:|---|---|---:|---:|
|3|229|48|08260030|1088,928|24576|256|
|3|232|48|08260030|1088,1184|24576|256|
|3|244|71|080e0047|1120,960|32768|336|
|3|245|71|08160047|1120,1152|32768|336|
|8|144|63|080e003f|672,576|28672|304|
|8|173|48|08160030|864,384|24576|256|
|8|174|48|080e0030|864,448|24576|256|
|8|181|49|08160031|928,384|24576|256|
|8|182|49|080e0031|928,448|24576|256|
|8|218|63|0826003f|1216,672|28672|304|
|8|286|63|080e003f|1632,192|28672|304|
|8|317|62|0816003e|1824,256|28672|304|
|10|123|17|08160011|992,1280|8192|80|
|10|124|17|08160011|992,1344|8192|80|
|12|155|17|08260011|1280,288|8192|80|
|12|156|17|08260011|1280,352|8192|80|

All are oriented and two-sided, normal mode, no flip or fixed animation; base pose only. No sprite raster yet. P67 must preserve the off-mode goldens, then independently witness active TILE pixels.
