# END-MISSION-UI P2 — build-time flash background, CYD + CI PASS
P1 real CYD functional PASS, performance FAIL (5.057 s; SD 4.741 s, LCD 39 ms).
P1 normal CI app usage 969033/1310720 B, 341687 B headroom.
P2 precomposes canonical 29 SHA-verified BMPs offline at every real PlatformIO
build into 76800 immutable uint16_t pixels in app flash (+153600 B before
code/link savings). No PAK partition change, no SD graphic I/O, no runtime
preflight, no physical RAM framebuffer. 5120 B transient eight-line strip.
The original P1 C BMP compositor remains the independent host reference;
P2 shares its precise font, positions and text painting. On device only
the flash renderer is called. No SD asset deployment required. Missing
or invalid source BMP now refuses the firmware build, not a running game;
a runtime allocation/present/report failure still paints the classic modal.
No dynamic asset replacement from SD: edit source BMPs/manifests and rebuild.
Retain existing INTER prestart, bounded music pump between finished TFT
strips, touch/ACK, stat snapshot, save/transition. Remove P1 runtime SHA and
early prior-track teardown; normal INTER prestart owns track replacement.
Host tests compare generated image, P1/P2 full pixels, dynamic report,
zero SD opens and invalid length/LCD faults, all original tests retained.
Goal: full visible frame <150 ms after audio ready (target, not measured).
Test same Entrance checkpoint, check image identical, near-instant paint,
M_INTER, outside/Continue, Junction. Serial [ENDMISSION] DRAW source=app-flash
opens=0 bytes=0 sdUs=0 flashBytes=153600 scratch=5120, firstBandUs and totalUs,
[INTERMUSIC] PRESENT readyToPresentMs and FINAL underruns.
No hardware validation until new Serial capture.

## CYD FINAL — 2026-12-01
Contextual firmware 62f898b378ae2d0b2145aa1425c07adafa98c112; main fbd3fdd6ff22617cee10e927ca1fe585319ca0df.
Serial platformio-device-monitor-261201-135051.log (1382 lines).
Two complete slot06 Entrance -> Junction cycles in a single boot. First
INVERSE (rotation 3), then return menu, change NORMAL (rotation 1), reload.

| Witness | INVERSE | NORMAL |
|---|---:|---:|
| DRAW total us | 73386 | 73372 |
| LCD us | 38540 | 38543 |
| first band us | 2588 | 2585 |
| Heap8 before/during/after | 49276/44140/49276 | 49088/43952/49088 |
| Largest before/during/after | 36852/31732/36852 | 36852/31732/36852 |
| INTER prestart ms | 1112 | 1112 |
| INTER ready-to-present ms | 138 | 138 |
| INTER frames consumed | 49505 | 193535 |
| INTER underruns/recoveries | 0/0 | 0/0 |
| Heap8 before audio/after ACK | 70128/70128 | 69928/69928 |

Both DRAW PASS mask 1fffffff, 29/29 source layers, 30/30 bands, zero SD
opens/bytes/us, 153600 flash bytes, 5120 scratch, 30 audio pumps/1 block,
file NONE scratch FREE. Actual allocator charge 5136 B; all restored,
largest restored exactly; 188 B variation across sessions already exists
before draw, not attributed to compositor. P1 DRAW 5057168us -> mean
73379us (68.92x, 98.55% less). Goal <150ms met including ready-to-present
138ms; audio clock preflight ~1.1s remains independent. User confirms
visual quality and fast appearance. Three misses in INVERSE, two valid
Continue across cycles. Full history stats: 41:42 and 41:27, enemies
30/30, secrets 6/6, moves704, XP+213, credit balance46, item count unavailable.
Two ACK before BSP with file/ring/timer released, two completion marks
bit1, map9 READY and M_DEAD, unchanged shapeData/mediaTexels NULL.
No panic/reset observed beyond initial boot. No assertion that all
possible long-run leaks are excluded.

CI push 46648045160 and PR 46648052421 SUCCESS on tested head.
P2 generated background SHA256 db3de98c5fa91f80165ddffade0de94e51feedefdafb80601e66b379db9091c7.
Normal esp32-cyd app 1117369/1310720 B, 193351 B left, +148336 B vs
P1 969033; static RAM 96252 vs 96260 B. Alternate inverted app1117385,
bringup1141977, trace1138405, all fit. MAPFLASH partition unchanged.
Remaining caveats: sound OFF, missing music, forced low heap/present
failure and heavier maps not tested on CYD; host invalid-size/present
and pixel/text parity tested. For future maps the existing 32768 free
heap/16384 largest post-allocation guard returns classic fallback.
Do not grow app artwork blindly: monitor remaining app partition
alongside experimental renderer and other work. No compression or
further runtime tuning justified by current measurements.
Firmware frozen; docs-only final commit, no reflash required.
