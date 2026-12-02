# UAC SD P2 — WAIT_STATS migration candidate (pending CYD)

Base main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29; previous asset commit
1bcc8254d30b9788425a19a3cc124c13af3d6043 (CI push 46984632026 SUCCESS).
Replace app-flash background with one sequential SD stream; keep existing
physical text painter, hitbox, transition, audio and classic fallback.
Build validates canonical 29 BMPs and exact SD payload; embeds 30 CRC32
values (120 bytes), not 153600 pixels. Runtime validates length and CRC
before each strip; corruption/read/present failure closes the file and
existing caller repaints the full classic modal. CRC is corruption detection,
not a cryptographic authentication mechanism. 5120 bytes explicit strip
scratch, existing heap guards, plus filesystem overhead to measure. One
file open during the modal paint, on the same task as audio; no active SD
operation across audio pump or TFT write. Existing menu precedent permits
idle asset handles during audio service. PAK safety checked before open;
font SD suspended before opening. File closed before return. No changes
to gameplay or death UI in P2; no PAK or partition change. No new task.

Test normal esp32-cyd: copy both canonical RGB565 files into /doomrpg/img,
flash, load Entrance checkpoint slot06 (or complete Entrance normally).
Finish level, compare same graphical report, check one out-of-button touch,
then Continue and Junction. Repeat inverted/normal if available. Capture
[ENDMISSION] DRAW source=sd-rgb565 opens=1 reads=30 bytes=153600 bands=30/30
flashBytes=120 scratch=5120 file=NONE scratch=FREE, totalUs/firstBandUs/sdUs,
heap8/largest8 before/during/after, INTER audio underruns/recoveries and
transition completion. P2 historical flash baseline 73386/73372 us.
Then temporarily rename end_mission_background.rgb565, repeat transition:
expect FALLBACK, full usable classic report and normal Continue. Restore
file. No hardware evidence yet. Host tests and CI pending; do not merge.
The shared death reader/generalization and Test Runner adapter are separate
next increments; no claim of automatic real-CYD execution in this commit.

## CYD nominal PASS — 2026-12-03

Firmware candidate 76a72889112072a6b19da9e24010151f978cfed2; CI push 46987925127 SUCCESS, including host
pixel/text parity, SD fault matrix and canonical exports. Log
platformio-device-monitor-261203-000335.log, 790 lines, NORMAL orientation
on alternate panel. User confirms visual quality.

DRAW PASS 29/29 mask 1fffffff, 30/30 bands, one open, 30 reads, 153600 B,
SD 135609 us, LCD 38513 us, first band 40427 us, total 231738 us, scratch
5120 B, CRC table 120 B, 30 pumps/3 blocks, error 0, file NONE scratch FREE.
Heap8 49276 -> 44140 -> 53640, largest8 36852 -> 31732 -> 36852.
+4364 B after draw is consistent with font-SD suspension (not independently
isolated); same delta through INTER ACK 70128 -> 74492. No local loss shown.
INTER ready-to-present 298 ms (previous 138 ms), 114749 frames, zero
underruns/recoveries/gapsOver90us, ACK closes file/ring/timer. 15 misses,
one Continue, completion bit1, Junction READY, subsequent clean exit to menu
with checkpoint unchanged; shapeData/mediaTexels NULL. Only initial boot.
Report 41:26, enemies30/30, secrets6/6, XP+213, credits46, items unavailable.
Historical flash baseline 73379 us mean: SD +158359 us; original BMP
5057168 us -> 231738 us (~21.8x). User accepts appearance and speed.
No missing-file, real corruption, inverted orientation or sound-off test
in this capture; host faults passed, not hardware. P2 nominal accepted,
branch remains draft. No firmware changes in this evidence commit.
