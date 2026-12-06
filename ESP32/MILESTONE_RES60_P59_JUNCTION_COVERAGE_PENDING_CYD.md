# RES60-P59 — Junction distributed static coverage (candidate)

P58 CYD + both CI PASS, 430 frames, 8/4 Junction views and exact Entrance restore, docs-only commit 9c7d6a03c0de86aa16eb2f5c62051ef9047c9ad9. Main fbd3fdd6ff22617cee10e927ca1fe585319ca0df already integrated, same branch and draft PR364.

P59 freezes P58 spawn FNVs a11ae323/83726e9e/32f61c54/10334845, checked on all 8 views. Extends same Junction lease to eight distinct clear cells near non-oriented non-CROSS sprite parents (cardinal offsets radius1..3, farthest-first Manhattan from spawn/selected, stable low-tile tie). No reachable-path assertion, no new renderer math, no extra permanent heap. Existing 144B first[] witnesses reused for 32 cameras and 64 forward/reverse renders; 16B transient tiles. Verify Junction spawn restored exactly, then release map/catalog and restore Entrance original FNV. No gameplay, scripts, entity or audio mutation. Existing limits 512 lines/64 admitted sprite copies kept; broader views may expose material, capacity or visual gaps. Host C harness adds deterministic permutation, blocked cells, uniqueness, reader fault, invalid coordinate and invalid spawn. No local firmware build claimed.

Test START, center once, await all sweeps, MENU. Require all historical checks, P59 P58-GOLDEN-PASS matched=8/8 and P59 TILE-PASS tiles=8 completed=64 matched=32 junctionExact=1 entranceExact=1. Capture eight tile coordinates, fingerprints, sprite family admissions, deferred counts, RAM and failures. CI and CYD pending. No legacy independent pixel parity claim.


## Material evidence — 1 December 2026

Serial `platformio-device-monitor-261201-135522.log`, 990632 B, 8866 splitlines, SHA256 `3616739784e911fc2a0817d131bc22f6044b5a5bd03d6a868374afd186a5c7f3`. Contextual tested code `e60f9f18a0806d533ff80648a5e88a7c019576b9` (Serial has no independent firmware SHA). Both [push CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46645647502) and [PR CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46645657660) SUCCESS on that SHA. 491 P7 FRAME markers, all P49–P59 historical checks PASS, including P58-GOLDEN 8/8 and TILE-PASS tiles=8 completed=64 matched=32 junctionExact=1 entranceExact=1. MENU observed, no fail closed/panic/watchdog. MAPFLASH BOOT-HIT zero writes/erase. 65 Junction frames after TILE-BEGIN (64 tile views plus spawn restore): 124 sprite draws / 62416 pixel writes, additive 47/47 / 18507 writes, deferred=0, no CROSS/oriented parents. Heap8 111344 on Junction, 105756 on Entrance, largest57332 and min87836 stable. No gameplay or audio started.

| Tile | angle64 | angle128 | angle192 | angle0 |
|---|---|---|---|---|
| 578 | abc9b072 | e4f78372 | be1d0671 | 7c3dd05a |
| 604 | 18a5bc6a | 19eb1377 | f23d2ad9 | c8e351dc |
| 558 | 5b2e75a4 | 89958337 | f91d6942 | 48486e38 |
| 757 | 923d6698 | e0504877 | 6b1343cc | c8782f7c |
| 838 | 0724591a | e6f36787 | 93e8cb68 | 6341c400 |
| 682 | d0d9d2c9 | 593d8246 | be56c4dd | 836369bd |
| 631 | 47a38a41 | 11cfc434 | 3d31bfc1 | bac808d9 |
| 719 | 96e0e031 | cf0b5bd0 | 84126b2c | ed55eb24 |

All 32 reverse witnesses match the corresponding forward camera/FNV. Not a legacy pixel parity or full traversability claim.
