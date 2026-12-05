# RES60-P60 — third original map / Sector 1 (candidate)

P59 CYD + double CI PASS, docs-only cf29221686ae6141e6ff2ddb613d97b9a2d2ee18. Main fbd3fdd6ff22617cee10e927ca1fe585319ca0df already ancestor. Same branch and draft PR364. Freeze all 32 P59 Junction tile FNVs and all eight tile IDs, compare all 64 frames. No raster math changes.

Admit only catalog ID 2, /level01.bsp, in addition to Entrance/Junction. Explicit map ID on preview dispatch; same map-keyed inventory/lease and same static pipeline. Cold Sector 1 inventory prints BSP CRC, exact arena plan, nodes/lines/sprites and distinct material counts before map allocation. If lines exceed the active 512-line snapshot, reject and restore Entrance; no arbitrary buffer enlargement. Existing material, sprite and geometry guards remain. Original PAK binary not available in this context, actual Sector 1 sizes/capacity not assumed; no independent host firmware build claimed. Reuse same 144B witnesses and 16B tile list for 8 spawn and 64 distributed frames, clear cells near ordinary/additive sprite parents, no reachability claim. Restore Sector 1 spawn exactly, release and reload Entrance even on third-map failure. No game/audio/script/entity start. Host cache/lease tests extend foreign-map rejection and 512/513 bound.

Test START, center once, await entire automatic sweep, MENU. P60 P59-GOLDEN-PASS matched=64/64; P60 INVENTORY; P60 SECTOR1-PASS completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 sectorExact=1 entranceExact=1. Capture material/capacity errors, arena/CRC, sprite families, heap and flash writes. Failure not a PASS even with exact restore. CI/CYD pending. No legacy pixel parity assertion.


## Material evidence — 1 December 2026

Serial `platformio-device-monitor-261201-163221.log`, 1169286 bytes, 10513 splitlines, SHA256 `bc3053e41a06e0fd97cf39df08e75676f5be408c7476ce10bc8b61c35a1540c3`. Contextual tested code 3389962e419140b4323b0c077a231c49fad409f5 (no independent firmware SHA in Serial). Both [push CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46652674061) and [PR CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46652684450) SUCCESS. 576 P7 frames, including manual views after sweep, all historical checks, P59-GOLDEN 64/64 and SECTOR1-PASS completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 sectorExact=1 entranceExact=1. Real BSP 16521B CRC f60dfb2b arena12476 FNV82d2ee25 nodes187 lines448 sprites278; 20 direct wall IDs, 31 wall catalog records/1240B FNV8027fecf, 9 plane textures/436B metadata, 52 direct sprite IDs. Spawn tile477 at 1888,928 angle192. Spawn full FNVs in turn order 261b5cc4/93baa8aa/a07af286/2d5e62b6. Sector1 73 frames (8+64+1), 312 draws/248111 writes, CROSS46/8394, ADD36/15906, ORIENT94/144159, final deferred0. Heap8 Sector1 107576 (all 73), Junction111344 (73), Entrance105756 (430); largest57332/min87836 after warm. No errors/panic/watchdog, BOOT-HIT no writes/erase, MENU and metadata release observed. No gameplay/audio or independent legacy parity. The 64 tile records match exactly in reverse including camera coordinates.

| Tile | angle192 | angle0 | angle64 | angle128 |
|---|---|---|---|---|
| 802 | f94a3f72 | 88aeeff9 | f6e911ca | 9c88f663 |
| 72 | 1610b506 | a1e23eea | dbb00dc6 | 2a0ad9ed |
| 590 | e6c4cbd9 | a6ecd4db | 5af606f7 | f33e56ae |
| 119 | c647dba9 | 50ae546c | a3a18818 | 9d5413ba |
| 322 | f0b1a524 | 5532f08a | c185128c | d1d4026e |
| 239 | f945707f | ffdcc602 | b0a90de9 | d0943eec |
| 695 | ec38c12f | c029dcb1 | c3905db8 | 1dc8565a |
| 875 | 8eda576d | e2710ee7 | 2694ec3c | 27c62c73 |
