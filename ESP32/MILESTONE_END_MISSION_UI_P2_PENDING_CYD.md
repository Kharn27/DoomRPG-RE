# END-MISSION-UI P2 — build-time flash background, pending CYD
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
