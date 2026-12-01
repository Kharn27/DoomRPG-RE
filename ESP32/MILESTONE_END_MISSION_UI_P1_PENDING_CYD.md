# END-MISSION-UI P1 — pending host CI and classic CYD
Base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`; asset head `170ce4709e677145666d321af06ae3f789b29674`.
The 29 existing BMPs are the only runtime graphics format. A generated static table is checked against manifest/SHA256SUMS by the host. SHA256 + BMP V4 geometry preflight is one file at a time, before INTER admission; previous track is closed via the existing audio owner. Preflight scratch 5120 B freed before audio ring admission. Physical compositor owns eight RGB565 scanlines and one BGRA source row (6400 B transient); BMPs close before each bounded music pump or TFT transaction. Descending source rows within each strip preserve contiguous bottom-up BMP reads. No extra physical framebuffer, resident asset cache, new task, ZIP or save version. Existing no-I/O classic logical framebuffer remains ready for a complete fallback repaint even after a later short read. A stable SD between preflight/draw is assumed; second pass checks header, range and short reads, not a second full SHA.
The report uses native source-map enemies/secrets and existing saved elapsed time/XP baseline; timestamp sampled before the new graphics/audio work. OBJETS "--" (unknown); CREDITS SOLDE is the real current balance, not level income. Legacy incomplete time/XP show REPRISE. No new saved statistics. Shared unchanged HUB crisp5x7 masks, native physical text scaling, no font SD reads. Physical hitbox [69,251)x[202,239), existing orientation-calibrated callback and fresh-release barrier; fallback retains legacy any-tap ACK. Completion commit remains after destination configuration.
Host test compiles production C compositor/decoder, compares 29 assets and empty preview pixel-exact RGB565, tests SHA/header/missing, mid-strip faults, text bounds, hitbox, and generates a synthetic fixture PNG (not actual gameplay statistics). Firmware/CI and CYD are not yet verified.
CYD grouped test: install all 29 BMP files under /doomrpg/img, use esp32-cyd. Entrance finish -> summary; observe picture/text and M_INTER onset vs first/full screen; tap outside, hold/release, then tap Continue, observe Junction load and music; repeat in inverse orientation; verify sound OFF, and rename one BMP then repeat fallback (restore file). Capture complete Serial including [ENDMISSION] PREFLIGHT/DRAW/STATS/TOUCH, [INTERMUSIC] PRESTART/PRESENT/ACK, [ENTRANCEMUSIC] FINAL underruns/recoveries, native completion/NULL/heap. No new flash requested until CI build is verified. P1 must measure readyToPresentMs and actual acoustic/visual sync; no claim that SD composition is already fast enough. If too slow, optimize measured bottleneck rather than add a second framebuffer.

## P1 real CYD result — 2026-12-01
Serial platformio-device-monitor-261201-133202.log, source Entrance -> Junction:
PREFLIGHT 29/29, 1195784 us; DRAW 29/29, 30/30, 154 opens,
589900 bytes, SD 4741265 us, LCD 39266 us, total 5057168 us.
49168 -> 42752 -> 49168 heap8, largest 36852 -> 30708 -> 36852.
User confirms visual beauty; visible slow scanout is a performance FAIL.
Full-level 41:27, enemies 30/30, secrets 6/6, XP +213, credits balance 46.
Seven out-of-hitbox presses rejected, one Continue accepted. M_INTER zero
underruns/recoveries, ACK closed file/ring/timer before BSP, completion bit
0x1 committed, Junction READY shapeData/mediaTexels NULL. Inverse rotation,
sound-off and missing-BMP fallback not tested by this capture.
