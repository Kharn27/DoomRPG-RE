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
