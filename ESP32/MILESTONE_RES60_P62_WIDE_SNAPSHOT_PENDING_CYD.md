# RES60-P62 — exact wide snapshot in existing 6144B owner (candidate)

P61 candidate cb3b361c2c40af05877d667acb5157639fc7fe31 double CI PASS, CYD partial PASS (catalog13/13, Sector2 PASS, Sector3 capacity reject). Evidence docs-only 50e193dea18a24f59e91152c75a760fe5396ba4f. Main 36501ca1f103b6321869b2eae2bdb327bea6490a is ancestor; same agent/esp32-res60-p1, Draft PR364, env esp32-cyd-res60-inverted.

P61 measured maximum 676 lines (Sector7), maximum planned arena18110B (Sector5), zero BSP resource-ID overflow in every catalog map, six maps exceed old 512 limit. Keep original P15 12B snapshot path for <=512 lines. P62 explicitly gated to P18 heap snapshot (defaults on for full P43 renderer), exact 9B record for 513..682: four 12-bit coordinates 0..2048, 8-bit texture 0..255, 10-bit original line ID and two existing ray-visible flag bits. No quantization or tie reordering; byte accesses avoid unaligned halfword loads. Reject all invalid source values (including culled lines) before raycast; 683 rejected before source read. Same 6144B owner, 682*9=6138, maximum measured 676*9=6084; no extra buffer, allocation, per-ray read or raster/UV math change. Keep 16-bit texture in old small path. Wider cache/geometry admission shares one conditional bound. Historical 512-only host profiles unaffected. All maps now geometry-eligible if catalog unchanged; not a claim that every material or sprite fits.

Freeze Sector2 four spawn FNVs and 32 tile FNVs (8+64 checks) and all 8 tile IDs. Retry Sector3 (524 lines), and explicitly admit Sector7 mapId8 (676 lines) to test worst original line count, no implicit Sector4/5/6 admission. Same sequential 8+64+1 preview per new map, existing witnesses reused, independent attempts, restore Entrance even on failure. No gameplay, audio, production 160x120 change or legacy pixel parity claim. Host test uses original full P14 record oracle with only temporary test-local bound lifted, compares exact pixels/UV/stats/ties for 513/524/676/682, rejects 683, texture256, coord2049 and reader failure, exercises source IDs600/681 and old 512 path. P12/P13 six-map identity tests extended. CI and CYD pending; no local firmware build claimed.

Test START, center once, await sweep, MENU. Require all historical checks, P61-GOLDEN-PASS spawn=8/8 tiles=64/64, CATALOG-PASS valid=13/13 geometryEligible=13 maxLines=676 maxArena=18110 capacity=682, WIDE lines=524 and 676 with usedBytes<=6144 and readerCalls==lines, SECTOR-PASS mapId=4 and mapId=8 each completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 exact=1 released=1, WIDE-MULTIMAP-PASS catalog=1 sector2=1 sector3=1 sector7=1 entranceExact=1. Capture material/sprite rejections and actual heap/rays timing; fail closed is not render PASS. No erase_flash.

## Material evidence — 2 December 2026 — CYD PASS (bounded static preview)

Serial platformio-device-monitor-261202-091255.log, 1605661 bytes, 14501 physical lines, SHA256 59e2b21b671c1f7f10a67e5b49f88de0f2b5370a838a08ec9561b1619087d44a. Contextual candidate f3cb667c917c63e497c925fb7ff4632b215c70de; push46691498807 and PR46691522445 completed SUCCESS on exact candidate. 778 P7 frames, all historical checks PASS; P61 golden spawn8/8 tiles64/64; catalog13/13 geometryEligible13 capacity682 maxLines676 maxArena18110. Sector2,3,7 each 8/4 spawn +64/32 tile replay, exact1 released1; WIDE-MULTIMAP-PASS catalog1 sector2=1 sector3=1 sector7=1 entranceExact1. Entrance heap8 105748 restored, menu FNV20b23b34, descriptor released; no panic/watchdog/reject, flash BOOT-HIT erase/write0. No gameplay/audio, no independent legacy pixel parity.

Sector3 73 frames: arena14260 FNV8ebd1b09 CRC08b56a9e, heap8 105624 min87144; cold WIDE 524 readerCalls, 76 candidates/684B; rays mean13172us range411..39615, frame mean213998us. Sector7 73 frames: arena17400 FNVcec370dd CRC2ab2d682, heap8 102084 min85948; cold WIDE 676 readerCalls, 9 candidates/81B; rays mean16728us range402..48653, frame mean216034us. Largest8 57332 throughout. Wide worst source capacity 6084B for 676 lines; actual cold candidate counts are not maximum across all frames. No unsupported wall columns in warm reports. Sprite deferred counts: Sector3 0, Sector7 8, Sector2 4 (not full sprite admission). No claim of isolated decode cost versus old codec, which could not render these maps.

### Frozen witnesses (spawn-relative turns 0/1/2/3)

Sector3 spawn 3316dfdb/2ab20f0f/58e7361c/fec0efac; angles64/128/192/0.

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|37|12fe2f3f|1e534afa|8e2cd98d|534bb3a7|
|930|a2da3c1f|43d9e46c|1ef6c7d1|be6cba59|
|368|362b9ba1|e107d7d5|0e2cbdb6|58fedb81|
|883|087d3b01|37027eca|086ce103|f010c95a|
|55|95736389|76f4aad8|892c2dd3|219df415|
|583|0c6f69f5|058950c2|748f372a|7330df8c|
|503|6b8d535a|b2796e2b|6ddbe8b0|c70a95dc|
|956|8e061ff7|a53d3a71|a0313ded|0884deb6|

Sector7 spawn 2bba5045/4c5e3c2b/4a03facd/dade7963; angles0/64/128/192.

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|35|0155117f|79ff89f9|7881670c|b67a9326|
|933|839d3f00|f0a4eae3|21343301|5f9527f2|
|62|0a014a25|3d7dcb96|6a250a62|0c795d01|
|368|c0eb5834|d7a711d7|c678d0ee|daa76d97|
|514|1a88e3b3|5151855d|270930bf|220287a3|
|979|cf33fe51|ec6feabb|b31334a4|13cde9af|
|683|80d4d11a|3b564964|0bb7de03|6f04fc6e|
|50|f1800584|f76bb829|b90a3d85|72207fd5|
