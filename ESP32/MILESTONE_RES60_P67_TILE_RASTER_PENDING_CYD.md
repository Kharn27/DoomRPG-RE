# RES60-P67 — opaque oriented TILE static preview (candidate)

P66 bounded CYD and double CI PASS, code e9240048780e765d8b246aedfa9d61f98d3285c5; docs-only 3ac310e3625d526a9cd2cb7094e5047df3671ab2. See P66 evidence. Main unchanged 36501ca1f103b6321869b2eae2bdb327bea6490a; same parallel Draft PR364, no merge.

All 16 audited parents are normal, two-sided, oriented, base-frame 0, no flip, no CROSS; flags common 08060000 plus one cardinal orientation and logical ID. Admit only this audited pose contract (generic logical ID via required-texture bitset, not a hardcoded whitelist). Legacy Render_renderSpriteObject uses mediaTexturesIds + anim, Render_renderSprite sets full -32..32 width/height64 and flags0. Reuse P55 cardinal basis, wall depth and center sort with true per-column depth. Opaque row-major 64x64 4bpp wtexels with low-nibble-first and original raw palette conversion; palette index0 is opaque. No bitshape mask or billboard depth bias. Actual descriptor and entry checked by current full-wall lease, reuse existing Frame.texels/palette and 64-entry P65c queue. No new heap allocation/framebuffer. TILE reads one 2048B payload per admitted candidate, not claimed free. Static pose only, no ambient animation or independent SDL raster/parent-sort parity.

Retain the entire historical 13-map sweep with TILE disabled. Then rerun the four affected maps in the same grouped test with TILE enabled, exact tile IDs, forward/reverse fingerprints and spawn restoration/release; require nonzero TILE pixels per map (if ordinary witnesses do not see a TILE, expand targeted coverage next, not a false PASS). Restore TILE off and Entrance exact. New mode currently diagnostic-only. C11 independent full 64x64 pixel/canary fixture, zero nibble, clipping/depth, malformed payload and pose rejection. Historical inverse explicitly restores P66 sprite source before earlier inverses. CI/CYD pending; no local full build claimed.

Test START, center once, complete sweep, MENU; require ALL-MAPS-PASS (baseline), TILE-MAP-PASS mapId3/8/10/12 repeat1 pixels>0, TILE-SWEEP-PASS maps=4/4 prior1 entranceExact1. Check TILE parents4/8/2/2, deferred0 in full-feature mode, new goldens, RAM and ownership. If not all parents actually drawn, later targeted witnesses required before full static family claim.

## P67b material evidence (2 December 2026)

P67 first build failed due duplicate local tileOk in platform_video.cpp; fixed only five lines in 650d39627273a411cdbf7a621ac3318d1ea4148d, push CI46876911418 and PR46876921550 SUCCESS. Serial platformio-device-monitor-261202-131120.log, 3330907 bytes, 30447 splitlines, SHA256 ce67a6ac49e26e42f7992f8ba731f05b9ff58a9be65bf186033a2190e3822017. 1577 P7 FRAME reports, all baseline goldens PASS, ALL-MAPS-PASS items1 endgame1 prior1 entranceExact1. Four TILE-enabled map sweeps each 8 spawn +64 tile views +1 restoration, exact1/released1; all TILE records enumerated per frame and zero deferral. No crash, watchdog, FAIL CLOSED or FNV mismatch; coverage predicate alone failed.

| Map | Frames | Candidate draws (not distinct parents) | Pixels | Max pixels/frame |
|---|---:|---:|---:|---:|
|3 Sector2|73|12|27278|6147|
|8 Sector7|73|12|3994|1225|
|10 Destroyed|73|6|3834|1750|
|12 Reactor|73|0|0|0|

TILE-SWEEP-FAIL maps3/4 prior1 entranceExact1. Reactor has two valid parent records 155/156 at (1280,288)/(1280,352), logical17, info08260011; ordinary sampled cameras never admitted either. No unique-parent pixel proof yet. Heap8 minimum82976 versus82984 (-8B), largest57332 unchanged, Entrance105740 versus105748, MENU20b23b34 observed with ACTION MENU and plane metadata release556. 55296 framebuffer, 6144 scratch, boot-hit no erase/write. This is static preview, not gameplay. P68 targeted cameras and per-parent draw evidence, not relaxation of pixel guard.
