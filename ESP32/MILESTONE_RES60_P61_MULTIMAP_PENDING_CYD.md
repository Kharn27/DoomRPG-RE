# RES60-P61 — catalog capacity audit and two more static maps (candidate)

P60 CYD + both CI PASS, 576 committed 3D views, docs-only b153e99bd0dfa79fde8c2f8af1ad31a09fe8aedd. Sync main 36501ca1f103b6321869b2eae2bdb327bea6490a via non-rewriting two-parent merge 2d1088ae5b187c49502067f390a7062a5777f222; includes production end-mission and DMA final docs, no main merge. Same branch agent/esp32-res60-p1, Draft PR364, env esp32-cyd-res60-inverted.

P61 freezes Sector1's 4 spawn FNVs (8 checks) and all 32 tile FNVs (64 checks), including tile IDs/order. No rasterization changes. Audit all 13 original catalog BSPs sequentially with the actual inventory reader, existing 2048B loan of 6144B snapshot, one scalar inventory, no arena allocation. Check complete consumed bytes, CRC, planned arena and closed ownership. Report actual lines, nodes, sprites, resource counts/overflows, planned arena, spawn and geometryEligible; geometryEligible is only the existing 512-line and cardinal-spawn admission, not proof of materials/sprites/renderability. Capacity excess in an inventory-only map is reported, not an audit failure; CRC/parser/ownership failure is failure.

Admit only two extra catalog IDs (3 /level02.bsp, 4 /level03.bsp), same cache and lease identity, same original data and raster. 8 spawn frames, 64 tile frames, spawn restore and release per map. Reuse 144B witness array and 16B tile list. Both maps attempted independently after historical checks/catalog PASS, provided owner boundary is clean. Always attempt Entrance restore, no simultaneous arenas or new persistent allocation. Existing 512-line, material, sprite and geometry guards remain; P61 is an admission attempt and real-data measurement, not a claim that both maps fit. Coverage uses existing ordinary/additive-nearby tile planner and does not prove reachability. Host cache/lease tests extend foreign-map rejection to 5 admitted IDs. No local firmware build or independent legacy pixel parity claimed.

Test START, center once, await entire automatic sweep, MENU. Require all historical checks; [RES60P61] P60-GOLDEN-PASS spawn=8/8 tiles=64/64; CATALOG-PASS valid=13/13 (geometryEligible and maxima measured); SECTOR-PASS mapId=3 and mapId=4 each completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 exact=1 released=1; MULTIMAP-PASS catalog=1 sector2=1 sector3=1 entranceExact=1. Capture exact capacity/material/reader rejections, even if a map fails and the next succeeds. A successful catalog audit alone is not render PASS. No audio/gameplay/legacy world start. Keep SD PAK/cache; no erase_flash. CI/CYD pending.


## Material evidence — 1 December 2026 (PARTIAL PASS, not overall PASS)

Serial `platformio-device-monitor-261201-171441.log`, 1310879 bytes, 11795 splitlines, SHA256 `8171cbec5b0f3dbd02d0741c2ab55117f242a6f08588fd961dda97e1dfd2ead2`. Contextual tested code cb3b361c2c40af05877d667acb5157639fc7fe31; push46682292103 and PR46682308209 SUCCESS. 639 P7 frames, all historical and P60-GOLDEN checks PASS. Sector2 PASS completed8 matched4 tiles8 tileCompleted64 tileMatched32 exact1 released1; heap8 105264 for all73 views, largest57332, minimum87144. Arena FNV e1cc1826. Sector3 CAPACITY-REJECT 524>512 before arena, SECTOR-FAIL completed0 released1; final MULTIMAP-FAIL catalog1 sector2=1 sector3=0 entranceExact1. Entrance heap8 105748 (8B less than P60), MENU and descriptor release, no panic/watchdog; BOOT-HIT erase/write0. No gameplay or independent legacy parity.

All 13 catalog inventories CRC verified, overflow0/0/0, 7 geometry eligible at old capacity; maxLines676 map8, maxArena18110 map6.

| ID | BSP bytes | CRC | Arena | Nodes | Lines | Sprites | Wall IDs | Plane IDs | Sprite IDs | Spawn | Angle |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 21823 | 623f34e4 | 14095 | 223 | 480 | 344 | 20 | 12 | 48 | 904 | 64 |
| 2 | 16521 | f60dfb2b | 12476 | 187 | 448 | 278 | 20 | 9 | 52 | 477 | 192 |
| 3 | 18777 | f39f0256 | 14619 | 283 | 500 | 377 | 17 | 13 | 57 | 93 | 128 |
| 4 | 19615 | 08b56a9e | 14260 | 209 | 524 | 342 | 17 | 12 | 47 | 638 | 64 |
| 5 | 21628 | 14e47619 | 15893 | 287 | 572 | 408 | 18 | 17 | 52 | 880 | 128 |
| 6 | 25706 | 58fbefae | 18110 | 335 | 592 | 504 | 14 | 16 | 46 | 892 | 128 |
| 7 | 23860 | 867c5466 | 17908 | 325 | 638 | 336 | 13 | 9 | 53 | 120 | 0 |
| 8 | 20841 | 2ab2d682 | 17400 | 349 | 676 | 354 | 16 | 18 | 54 | 764 | 0 |
| 9 | 21051 | 4a2c5800 | 8867 | 77 | 207 | 48 | 22 | 6 | 16 | 943 | 64 |
| 10 | 15496 | 04cf8f8a | 12342 | 155 | 474 | 215 | 25 | 11 | 44 | 665 | 128 |
| 11 | 3294 | 548142ea | 3345 | 1 | 4 | 179 | 1 | 5 | 39 | 73 | 0 |
| 12 | 13978 | 982c391d | 13179 | 163 | 527 | 251 | 21 | 14 | 47 | 229 | 192 |
| 13 | 3044 | 39999137 | 3095 | 17 | 28 | 49 | 5 | 4 | 40 | 878 | 64 |

Sector2 spawn FNV in turn order 128/192/0/64: 74dc9330/e11ad365/2c1750c5/e22438a5. Tile witnesses in same turn order:

| Tile | 128 | 192 | 0 | 64 |
|---|---|---|---|---|
| 961 | 465a69a4 | 153cfc82 | 28275a65 | db18b53d |
| 65 | 74889fa9 | eec9fae1 | c22ab4f0 | a7c032be |
| 560 | 02007a4d | 80212cff | 53931e76 | eb40ce05 |
| 111 | 3530f3f6 | ccb4403a | eb7e6711 | 0ed24eb4 |
| 483 | 66a65240 | 1789a27c | e365e8b5 | a77fa9b3 |
| 541 | 84d33dbc | 691ba271 | 43704616 | 8d3ada12 |
| 810 | 8a5113d7 | 00c36940 | de8f8e67 | e29e6bf7 |
| 278 | b2fb851f | 736cb913 | 3495f081 | f8de28ce |
