# SCRIPT + END-MISSION-STATS — delivery sync

Pending combined CI and CYD validation, 6 December 2026.

- Main baseline: `b5ba77ff99155f4533a83b0d6ae4273f594960cb`
- Stats parent (#499): `114f39c9755f2aab5c9009c9d7c2d98c40b9edfc` (V12, independent CI green).
- Script parent (#496): `9edd4da48b658162786c92a3b754f40041232cc8` (clean validated script scope, separate audio experiment archive).
- All non-overlapping production source blobs retained exactly from their parent. Shared runner lifecycle and registry, host report/TNR and CI wiring combined; no new gameplay feature or intentional save layout change.
- Original PAK fixture fetched by CI from pinned historical commit with SHA256 verification; not present in delivery tree.
- Combined runner: 81 FULL; isolated SCRIPTS DIALOG 4 + FULL twice = 166 expected PASS. Real hardware pending.
- Normal firmware: back up existing saves, load V12 slot01, finish Entrance if necessary, speak to Junction scientist (tile 558 / event 1), verify dialog continuation, health cap and event state, repeat dialog and visit STORE. Check mission stats and normal exit without saving over slot01. No forced replay of unrelated levels.
- Existing normal stats log `platformio-device-monitor-261205-235155.log` establishes the previous missing opcode 21 regression, not combined PASS.
- Do not merge until combined CI and physical acceptance. No P6 or additional scope. Preserve archive and close #484 only after main contains the correction.

Latest main PERF-UI (#512) integrated: eight LOAD UI cases and ROM-backed presentation; save UI-only hunks applied exactly with original-main reconstruction verified. Combined runner 81 FULL, isolated 4 + 2 x 81 = 166. No downgrade of V12 serialization.

## Final combined physical acceptance — 6 December 2026

Tested runner exact SHA `95154edb0dcaca3039dfba4d88202bfea6c09e09`, inverted profile, one cold boot. Normal capture contextual same candidate; normal Serial has no embedded build SHA. Main verified unchanged at `b5ba77ff99155f4533a83b0d6ae4273f594960cb`; no further main sync required. CI push [47583693419](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47583693419) and PR [47583699753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47583699753) both SUCCESS, including host, original PAK corpus, both normal and runner builds and production ELF isolation.

### Runner

Capture `platformio-device-monitor-261206-011643.log`: 982464 bytes, 7583 splitlines, SHA256 4d30f8bcbc457e5360698e95de1ef27a60bfb25aeaec0b131732672e8b98353b. Registered 22 suites, 81 FULL cases. Run1 scripts_dialog 4/4; run2 FULL 81/81; run3 FULL 81/81. Exact repeated case set, 166 PASS, no FAIL/SKIP/UNSAFE; one power-on, no panic. All 12 SCRIPT-MODAL PASS (42 subcases), 9 WAIT minima, 64 LOADUI-RGB, 32 REGION, 16 LEASE. Two complete mission sweeps include real V12/V11 fixture reload, dynamic pickup, crate, monster/secret and storage witnesses. Minimum aggregate heap8 47528 B, largest36852 B, stack HWM1728 B. Of 166 CLEAN witnesses 164 exact; first save_isolation -200 B and first load_ui_rgb -444 B, all second FULL handbacks exact at settled 105448 B. No shapeData/mediaTexels non-null witness. All saves in diagnostic namespace; user saves untouched. Independent direct Serial enumeration used for this review; repository Python report not executed locally.

### Normal production smoke

Capture `platformio-device-monitor-261206-013324.log`: 156370 bytes, 1141 splitlines, SHA256 c9bc5dfced998b37a76bed93a3c7bf7280de819706a83919e47ed6af4831dfb7. One power-on, no panic. ROM-backed load UI two PASS, assetSdOpens/Reads=0, metadata hit29us. Slot01 V12 5604 B exact restore (player a7d19024, arena c3882516, consumed68, topology68b47ff3, monster67ebc586, position8ee235dd, activationf04d10e6, drops7cb54451). New loading art release Entrance1742ms/Junction1584ms. Real exit seq11, 445 moves, 670760ms, 74 objects=68 BSP+6 dynamic, 25/30 monsters, 4/6 secrets, XP169 credits22. Physical draw PASS assets29/29 bands30/30 scratch5120 freed, 271786us. SOURCE/PAINT/ACK FNV2cf2818e stable completion8000; one accepted ACK, MARK8001, target fresh baseline169. Both gameplay READY NULL shapeData/mediaTexels.

Real Junction doctor SELECT seq14 tile558 event1 unsupported=0, DIALOGNOBACK close -> HEALTH20->33/33 amount100 actual13 -> RESUME handled4 -> COMMIT hp33 credits22. Follow-up SELECT seq17/19 opens offsets5/7 and resumes6/8. No UNSUPPORTED_RESUME. Full cycle, rollback, heal-at-full and STORE covered three times in runner, not all repeated in normal capture. Final SYSEXIT MENU-READY resident empty saveWrite=no checkpoint=unchanged. Sampled ALIVE heap8 minimum50980 B. Missing music files, SFX-only fallback; no music/PDM parity claim. Outside-touch rejection not repeated here; earlier P5 evidence retained. No all-campaign parity claim.

Combined acceptance PASS in exercised scope. No new firmware needed for this Markdown-only record; final documentation CI pending. No merge of main performed. #496 ancestry and #484 disposition must be verified after #499 merge; do not merge standalone #496 independently.
