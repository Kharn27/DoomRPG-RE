# GAME-AI-14 SUBTYPE10 P1e — actual suffix refill, miss and rollback (pending CI/CYD)

P1d 006378fab2c508afc4039924ec2a5877416e5fda: push47958609801 and PR47958617508 SUCCESS. Existing lazy SUBTYPE10 case, same profile, one cold boot four consecutive passes (mode0 historical high-roll, mode1 real refill hit, mode2 real refill miss, mode3 real refill injected stage rejection). No extra runner registration. Mode increments only after successful teardown.

Actual native provider uses fixed test-only seed/resetRand 140665/1 (first bytes0,2) or 1568/1 (255,2). Snapshot both hidden globals, independently predict full 128-byte table, restore seeded state, then real ordered producer crosses cursor127 at hit byte after special125 and AI126. Whole actual post-refill table and hidden globals checked before overwriting only seven unused ordinary cohort bytes with 2 (explicit tail fixture). Normal commits 17 total gameplay draws, cursor9. No-refill retains existing high-roll control. Miss uses isolated agility255 player state with unmodified original formula. Fault mode injects failure at existing pain-stage admission after player damage and feedback staged; requires actual suffix rollback, prefix/alternate retained, no committed attack/miss/impact, exact player/cohort, abort ordered turn, seven gameplay bytes, cursor126. After >=1500ms, replay reserved three suffix bytes and compare full table and hidden generator; no second refill. Test cleanup restores original hidden globals and Random_t, session/saves untouched. No acoustic claim. Fault injection is at stage admission, not actual raster failure or terminal/dog path. Prefix itself still no refill. Production source paths remain compiled out; no PAK/SAVE/profile changes.

Historical SDL-F25 P1e changes exactly reversed before P1d inverse. Reporter requires new real refill witness and exact outcome, old captures remain valid. Host reporter mutations added. Pending CI/physical; no local PlatformIO claim. No merge authorization.

## Physical qualification — PASS (2026-12-08)

Exact flashed SHA `b5a9c8b43ec4aa9ee7558711e8f7aba4583a906f`, profile esp32-cyd-test-runner-inverted; log platformio-device-monitor-261208-103952.log, 126497 bytes, SHA256 d66eee83172af5c048f5e3fdb098cfdab9a9cee98518b31b23299c40f652986a.
One POWERON, four consecutive SUBTYPE10 runs, 4 PASS / 0 FAIL / 0 SKIP / 0 unsafe. Source /level01.bsp map2, arena 82d2ee25, sprite149 tile268, spawn267 pickup133. Six previews per run (24 total), exact RNG/world and rejected boundary.

| run | scenario | calcHit | hit byte | damage | HP | gameplay draws | elapsed us |
|---|---|---:|---:|---:|---|---:|---:|
|1|no-refill noncritical|272|255|4|30->26|17|3683994|
|2|real refill critical|272|0|10|30->20|17|3876098|
|3|real refill miss|114|255|0|30->30|17|2547753|
|4|real refill stage rejection|300|0|0 (8 planned)|30->30|7|3114406|

Runs2/3 real 127->0 refill reservation, exact hidden/table, suffix commit, cursor9, seven isolated tail bytes. Run3 MISS-COMMIT with missProjectileRng=1, Dodged! rendered, player FNV bebedbc0 unchanged, no impact. Runs1/2 impact187 mode7 physical frames0/1/2 pixels2517/1/2503. Run4 stage-busy rollback feedback/player/RNG yes, suffix rejected, prefix retained, alternate 1->0; cursor126, full reserved table replay after >=1500ms, exact hidden state, no tail fixture, no impact or committed miss. Only suffix rolled back, earlier cohort movements retained. Runs1–3 ordered 10/10; run4 deliberate abort before later cohort. Immutable script ba8af70f, activation f5753fc2, drops 3f6ceb89 exact; target position/link/visual exact. All four cleanup root retained soundRestored=1 rngRestored=1, CLEAN 112304->112304 B, minimum heap64812, largest/DMA42996, stackHWM2368; shapeData/mediaTexels NULL. Audio backend silent, saves untouched. No claim for production admission, lethal/dog paths, movement or revival.

Physical PASS independent of CI: both P1e workflows failed SDL-F20 historical provider blob gate (new diagnostic-only appended accessors); exact inverse required, no baseline SHA update.
