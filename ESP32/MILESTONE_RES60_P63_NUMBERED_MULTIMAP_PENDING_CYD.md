# RES60-P63 — all numbered sectors static preview (candidate)

P62 double CI and bounded CYD PASS, evidence docs-only 2cbbaaf373f4bea907d8cdf4de0a002f805441cd. Same branch agent/esp32-res60-p1, Draft PR364, no merge. Main 36501ca1f103b6321869b2eae2bdb327bea6490a already ancestor.

Freeze P62 Sector3 and Sector7 four spawn and 32 tile FNVs each plus eight tile IDs, checking both traversal orders in addition to prior P61 Sector2 golden. Reuse 144B witness array and 16B tile list. Admit numbered Sector4/5/6 explicitly via shared map identity (IDs5/6/7); keep non-numbered remaining maps excluded. Independently attempt all three after catalog audit and owner boundary checks; same 8 spawn +64 tile +1 exact restore and release per map. Always restore Entrance. No raster/codec/heap owner change, no extra framebuffer, no gameplay/audio. Host inventory and lease fixtures now exercise new identities and foreign-hit rejection. No local build claimed.

Hardware: START, center once, complete grouped sweep, MENU. All historical passes, P62-GOLDEN-PASS mapId=4 and 8 spawn=8/8 tiles=64/64; SECTOR-PASS mapId=5/6/7 completed=8 matched=4 tiles=8 tileCompleted=64 tileMatched=32 exact=1 released=1. NUMBERED-MULTIMAP-PASS sector4=1 sector5=1 sector6=1 prior=1 entranceExact=1. Sector5 arena18110B is the biggest; measure actual heap/min/largest, deferred sprites, WIDE 572/592/638, readerCalls and timings. Keep MAPFLASH read-only BOOT-HIT, no erase_flash. A catalog or repeatability PASS does not demonstrate independent legacy parity or complete sprite admission. CI and CYD pending.

## Material evidence — 2 December 2026 — bounded static CYD PASS

Serial platformio-device-monitor-261202-092645.log, 2079189 bytes, 18847 splitlines, SHA256 0a60ad8c6f68a7e03d7129cc58a644186f35e345dffe03870b3332c6cf2870b2. Tested context HEAD 9e1e709a6144bf65e35e1da91fcdbc89060e51c8, code ecef3e9152f87842e9fdafc875e60c1930593e8b; both CI push46840641459/PR46840650437 SUCCESS on HEAD. 1001 P7 FRAME reports; all historical goldens PASS including P62 map4/8 8/8+64/64. CATALOG-PASS valid13/13 geometryEligible13 capacity682 maxLines676 maxArena18110. NUMBERED-MULTIMAP-PASS sector4=1 sector5=1 sector6=1 prior=1 entranceExact=1. Each new map 8/4 spawn +64/32 tile replay, 73 frames, exact1 released1. Entrance heap8 105748 restored, MENU FNV20b23b34, BOOT-HIT erase/write0; no panic/watchdog. Single framebuffer55296B, scratch6144B. No gameplay/audio or legacy pixel parity.

| Sector | Arena/FNV | CRC | Heap8 | Min cumulative | Cold wide used/readerCalls | Warm rays mean/max us | Frame mean us | Draws/pixels |
|---|---|---|---|---|---|---|---|---|
|4|15893/f674ae16|14e47619|103588|85868|783/572|14494/41717|215632|304/220933|
|5|18110/3626820d|58fbefae|101612|83092|2871/592|15197/42562|217055|264/249868|
|6|17908/b7bfe544|867c5466|102376|83092|387/638|16222/45928|213653|235/87164|

Largest8 57332 throughout; zero deferred in P43 reports and zero unsupportedCols in all 216 warm reports for these three maps. Cold usedBytes is candidate-only, not maximum over warm views. 108 camera witnesses below: each spawn replay exact, all 32 tile hashes match inverse replay. Turn order spawn-relative.

### Sector 4

Spawn: 5125836c/6c954487/49026518/f8b5dbc9

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|66|a836d069|e6751b74|4b598d1b|e2d31620|
|249|41ed9db3|540e4615|9c7c52da|c0f662ec|
|457|e88889cc|a76662fc|38cf283e|85fbbe4d|
|701|a3687ef5|a015666f|288c401b|f427d475|
|111|3190a3fe|8fc1a64e|5b2df60b|8da6ac61|
|533|6ccecb41|31d1b5ff|93fc8f7c|cc3676d9|
|577|4ee88a3a|3a7ce14d|5f9ae45e|db52d553|
|622|b22b9217|e727872c|c39dc0e6|b2ed8366|

### Sector 5

Spawn: db5f933b/2ea59715/3bf6e687/4197c571

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|34|279232bd|5a576113|668c9bca|977569cd|
|964|af45e7a6|814b7c5d|917c751a|04ba7ec0|
|184|f399b814|47659fef|433d3d5a|206f90a8|
|459|c27c27f3|174508ce|08d81737|f701a8f9|
|598|9a7cde00|0e2eefe0|34626221|64a826d3|
|814|e9666505|03edc811|3dc5e5a9|474d5abe|
|47|03ca5db6|4f03f8dc|34c7ac71|a36069ee|
|414|d8572690|71ac229a|6884f5a1|21d4fbad|

### Sector 6

Spawn: 553c34de/a917d4d5/51e5d1fc/3de3ca52

| Tile | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
|865|2667a313|46f177c4|5ae5c5d2|cde83442|
|196|cfa9621b|58415899|dc666225|578f4f8d|
|591|4840c06e|9d8ba0ed|89929e91|b3053df3|
|478|2a50c8a3|d1204134|0cd4a0c6|5aa72c1a|
|792|8f5368fe|cf3d84e7|5200d47f|43bc9fba|
|273|dd5f9ef2|ea0aee0e|5e8ebcd6|5e69de58|
|481|432fc200|f58d17b6|aadfb5ba|aaaf3ff9|
|394|8cd789d7|bb18e8e2|b750c287|e3a6b5b4|
