# GAME-COMPLETE-SCRIPT P3d — settled GOTO pose: CYD PASS (2026-12-02)

PR #496 (draft), branch agent/esp32-game-complete-script-p1, base main 36501ca1f103b6321869b2eae2bdb327bea6490a. Tested candidate 26a6eadb11be4a696b269e6d9940bc02a73e2fae; push CI 46855982593 and PR CI 46855994030 both SUCCESS, including RC9 coordinator census. Original PAK oracle and cursor/pose host job PASS. No local build claimed.

Physical classic CYD, ESP32-D0WD-V3, 240MHz, 4MiB flash, PSRAM 0, logical framebuffer 160x120/38400 B, profile esp32-cyd-script-test (platformio-script-test.ini). Serial platformio-device-monitor-261202-112956.log SHA256 da645d4163d6bc470005c5e4e4575dff7a6272765080bc5fac500c92a046f9e3. Junction slot01 read, test campaign saveFileIO=none. P1 7/7, P2 7/7, P3c 9/9 on maps 7/8/12 (299 cursor commands, 88 pause boundaries, 67 removed bits, exact packed rollback). P3d:
```
[GC-SCRIPT-P3D] PASS map=8 goto=15 rollback=15 rejected=75 txBytes=176 script=exact settledPose=real render=no arrival=no
[GC-SCRIPT-P3D] PASS map=12 goto=45 rollback=45 rejected=225 txBytes=176 script=exact settledPose=real render=no arrival=no
[GC-SCRIPT-P3D] SUMMARY PASS maps=2/2 pose=real effects=arrival-deferred saveFileIO=none
```
60 actual operands, 60 exact pose/turn owner rollbacks, 300 rejection checks; adjacent replacement also asserted. No world session or actual rendering/arrival in P3d; explicit header fixture, not general GOTO execution. No claim of same-map ABA protection. Sector7/Reactor runtime identity verified; Reactor CRC982c391d arena13179 FNV1dfcf8c7. Four journal releases recover 1272 B each, P2 final heap8 53716. Sector5 audio guard remains intact (61524 before, 45124 tentative, minimum46080, deficit956 B). Final teardown heap8 112688 largest86004 stable on five ALIVE lines from 44761 to 64765 ms. Single power-on reset, no panic/backtrace, shapeData/mediaTexels NULL in resident sessions. MAPFLASH reuse without erase/write. Menu audio one gapOver90us; Sector2 midpoint ring max publish gap551ms with zero underrun; no blanket audio timing PASS. No save mutation reported; no bytewise file comparison claimed.

Next: real resident GOTO presentation, then destination ENTER/automap/facing/touch/turn ownership and actual WAIT cadence, without ordinary MOVE/source EXIT. Keep unsupported chains fail closed. TRIGGER and portal effects not yet integrated. Issue #500 common runner separate. Original PAK dev-only on branch, remove from final PR tree and keep original binary out of main ancestry (squash/clean integration). No merge.
