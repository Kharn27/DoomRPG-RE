# AUDIO-PDM P10 — combined qualification (pending physical CYD)

Base main verified after PR #521 merge: `019b35d07e12f5d3038b451facf5ecf01dc54a96`. PR #520 credits/title/intro and PR #521 axe/SFX attribution both merged. Combined #521 head eb470786ee9aa6c0d168ca613668dfe84eda09a5, push 47854834499 / PR 47854850941 SUCCESS. Prior normal CYD evidence: MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md and MILESTONE_AUDIO_PDM_P9H_AXE_ROUTES_PENDING_CYD.md. Individual acoustic acceptance is not combined physical certification.

## P10a — freeze and qualify existing runner

No firmware, assets, guards, partition, runner registry, profile or expected witness changes. No separate audio profile. Original SD PAK and current PCM assets, existing inverted panel environment `esp32-cyd-test-runner-inverted`, Serial 115200. Capture from cold reset including embedded SHA. Same flash and boot:
1. AUDIO SD GATE (1): require blocked=1 granted=1 outerHeld=1 depthRestored=1 joined=1 gateIdle=1 prefill=1; no unsafe teardown.
2. AUDIO NATIVE (4): real header-spawn Junction (M_DEAD), Entrance (M_STALKS), Sector2 (M_E2M2), Sector1 (M_E1M3), in that order. Require actual route admission, stream, exactly one mixed SFX/no rejected, memory and owner handback, cold replay where applicable. No relaxed guards or skipped case.
3. FULL REGRESSION (102): only if targeted cases pass; expected 107/107 total, no FAIL/SKIP/UNSAFE. If any failure, capture Serial and diagnose exact cause before changing production or test. FULL covers registered cases only, not all gameplay.

Existing runner isolates test persistence; no user save edits. No local build or physical result asserted. Combined normal gameplay smoke (fresh START/HELP/LOAD, SOUND OFF, SAVE/reload, combat, transitions and assigned/unassigned map route verification) is a distinct later gate. Remaining maps' soundtrack selection and actual heap admission are not yet certified; issue #507 and #261 stay open. Loading music remains deliberately deferred; do not broaden this qualification into continuous-loading audio or arbitrary buffer/voice changes.

Next decision from actual Serial. No new code until baseline warrants it. No merge authorization for this new PR.
