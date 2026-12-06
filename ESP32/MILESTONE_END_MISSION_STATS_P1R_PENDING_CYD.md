# END-MISSION-STATS P1-R — opt-in runner migration (pending CI / CYD)

Main 061b1a410a5bcc3a1854bb8dd96108313189a28f; sync 6ab0ecab99fb279c5658417ccd9f3713dd80706b. Preserve PR #499 and both existing exact fixture assertion matrices. Main synchronization is a non-force two-parent integration. Historical P1 document describes the former boot probe, not the current workflow.

MISSION STATS: one live-gameplay case in fresh Junction, no user checkpoint, no physical audio, no save transport. Both original owner fixtures execute only after real session admission; resource fixture restores player and resource owner, dynamic fixture restores drop owner, external player/drop snapshot and immutable runtime equality, pose and empty queue checked. A fixture failure parks after cleanup (conservative unsafe), no false PASS. Production Arduino build excludes both probes and registry; host dog oracle still executes its fixture. Exact frozen SDL-F27 inverse retained, session source restored to main, no new historical hash. Main test runner save namespace retained in merged V12 save owner.

Test esp32-cyd-test-runner-inverted: select MISSION STATS, then FULL twice (53 registered cases per full run), capture one boot. Require mission_stats via cyd_test_report.py, clean SHA, profile inverted, min-full 2. CI must pass first. No CYD or local firmware build claimed.

Remaining: real V12 save/load roundtrip in isolated namespace, legacy V11 compatibility on actual storage, actual crate transformation and gameplay pickup/report integration, all remaining stats families. Do not overwrite personal V11 saves; old firmware cannot read V12. No merge authorization.
