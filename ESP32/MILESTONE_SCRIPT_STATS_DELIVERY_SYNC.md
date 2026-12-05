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
