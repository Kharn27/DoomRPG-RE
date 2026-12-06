# GAME-COMPLETE-SCRIPT P3c — CYD PASS (2026-12-02)

Candidate `71e290827c2b46095032aa99ff20a874f48e6a76`, branch `agent/esp32-game-complete-script-p1`, draft PR #496; base main `36501ca1f103b6321869b2eae2bdb327bea6490a`.
User log `platformio-device-monitor-261202-105207.log`, SHA256 `3ab998a05dfff4fd1bd81bca77ccced1e1ddd7a243e1125073b4480c6cf65466`.
Explicit esp32-cyd-script-test profile, slot01 Junction V11, classic CYD 240 MHz/4 MB/no PSRAM. All three terminal summaries PASS: P1 7/7, P2 7/7, P3c 3/3 maps (9 scenarios).

| Map | CRC | Arena bytes / FNV | Commands | Pauses |
|---|---|---|---:|---:|
| Sector6 | 867c5466 | see serial MAPRT | 23+22 | 7+7 |
| Sector7 | 2ab2d682 | 17400 / cec370dd | 81+29+12 | 1+13+4 |
| Reactor | 982c391d | 13179 / 1dfcf8c7 | 55+10+46+21 | 25+2+22+7 |

299 commands, 88 pause/resume boundaries, 236 B caller-owned cursor on Xtensa, 67 actual packed removed bits in Sector7, exact script snapshot restoration for every scenario, 60 GOTO/3 TRIGGER/1 ACTIVE_PORTAL operands verified. No actual gameplay effects dispatched by P3c. P1/P2 real effects retain exact rollback and RNG. Journal 1256 B, heap recovery 1272 B on all four releases. Sector5 audio guard unchanged: 45124 B after tentative ring vs 46080 B minimum, deficit 956 B, freed. Final parked heap8 112688 B / largest86004 B stable at 38681 and 43682 ms; no panic/reset after initial power-on, shapeData/mediaTexels NULL in active sessions. Save test does not write checkpoint.

Host original-corpus oracle job 142799897385 PASS, full CI 46691499414 FAIL at RC9 source-wide coordinator census because the diagnostic TU acquired a second reset callsite. This is not a hardware failure; correct the probe through a shared reset helper without relaxing RC9. P3c is hardware-pass, not merge-ready. PAK stays on branch; final merge must exclude binary ancestry. Next: actual settled player view/dispatch orientation GOTO transaction, then publication/arrival and script routing, portal spawn/persistence remain open.
