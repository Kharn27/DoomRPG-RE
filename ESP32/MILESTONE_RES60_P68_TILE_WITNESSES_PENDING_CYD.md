# RES60-P68 — per-parent TILE coverage (candidate)

P67b partial material PASS 13/13 baseline, 3/4 TILE maps, 1577 presented frames. Reactor 0 admitted candidates in generic poses. See P67 evidence; docs-only d6f3baddb5a370642fcc49d81320b8ba01ceaa69. Main 36501ca1f103b6321869b2eae2bdb327bea6490a; branch agent/esp32-res60-p1, Draft PR364, no merge.

Keep all historical goldens and all four 73-frame TILE-enabled generic sweeps. Before spawn restoration/release on each affected map, scan actual immutable active TILE parents, plan <=16 nearby clear-cell cameras per parent (normal to plane, within 256 world units on each axis, nearest Manhattan distance then tile ID, existing four cardinal wall geometry witness, no reachability claim). Convert absolute angle to spawn-relative quarter turns. No ID or coordinate whitelist. For each target, render normal full view, require positive target raster pixels, subtract just that parent in same full queue, require zero target pixels, then replay normal view, require exact FNV and same pixel count; pass only if on != off. Continue independent parents on missing coverage; fail closed on invalid source or failed renderer/replay. Reuse 6144B loan, no new heap/framebuffer, bounded stack candidate list, small diagnostic state. Target reset between attempts, mode off after each map; restore original Entrance and menu. Generic pixels reported separately, no false pass from another parent's pixels. C11 planner checks deterministic order, both sides, clear cells, failed reads and invalid pose/angle; historical source inverse restores P67 before prior inverses.

Expected 16 individual PARENT-PASS (4/8/2/2), PARENT-MAP-PASS, PARENT-SWEEP-PASS parents=16/16 maps=4/4 prior1 entranceExact1. If target completely occluded or no suitable camera, PARENT-MISS is honest coverage failure. This does not yet enable gameplay, ambient animation, mutable map rendering or all-pixel original SDL parity. No local full build claimed; CI and CYD pending. One click START/center sweep/MENU.

## P68 CYD evidence (2 December 2026)

Code 1b38c630f2615bc17ae1e488cbc306f65dea6ab8, push CI46880650287 and PR CI46880659393 both SUCCESS. Serial platformio-device-monitor-261202-140358.log, 3427470 bytes, 31350 splitlines, SHA256 29189a0485d0e0aa359d4f1e45717aedcafa7a4d6d80e530fe81a9e383d323ba. 1620 P7 FRAME reports, all previous goldens PASS, CATALOG-PASS valid13/13, ALL-MAPS-PASS items1 endgame1 prior1 entranceExact1. Generic TILE totals unchanged 27278/3994/3834/0. All four sector sweeps exact1/released1; 14 positive target proofs (each 12288 pixels, attempted1/16).

| map | index | logical | tile | turn | on/replay | off |
|---:|---:|---:|---:|---:|---|---|
|3|229|48|464|2|7162dbbe|0ab0f255|
|3|232|48|592|2|af7108c5|cfa3b0ad|
|3|244|71|465|1|a4b21a92|65d36348|
|3|245|71|561|1|4a39bb44|536e05ff|
|8|144|63|266|3|7fb356f8|a8332ff0|
|8|173|48|173|3|be14b43d|a320d862|
|8|174|48|205|3|6784e3d5|bbe028c6|
|8|181|49|174|3|b25a9b7d|d13eaa7e|
|8|182|49|206|3|73771839|eaf8acc4|
|8|218|63|338|0|2b47c58d|2e04b3a4|
|8|286|63|89|3|862f0382|33d7dd31|
|8|317|62|124|3|79e78050|bd1656cb|
|10|123|17|623|1|f8942e9d|d5afe93c|
|10|124|17|655|1|17fe74a7|f6c71fa9|

Reactor index155 no candidate, index156 sole candidate tile304 angle0 camera1040,608; walls filled18432 pixels, TILE admitted0/drawn0. PARENT-SWEEP-FAIL parents14/16 maps3/4 prior1 entranceExact1. No fail-closed stage, panic, watchdog or FNV mismatch; coverage predicate alone failed. Min heap8 82968 (-8B vs P67b), largest57332, Entrance105732, boot-hit erase/write0, MENU action and FNV20b23b34, metadata release556. One framebuffer55296B, scratch6144B. P69 freezes 14 proofs and adds broader ray-preflight camera search; no change to wall depth or block map. Not full static parity or gameplay.
