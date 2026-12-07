# AUDIO-PDM P10 — combined runner qualification (physical CYD PASS)

Base main verified after PR #521 merge: `019b35d07e12f5d3038b451facf5ecf01dc54a96`. PR #520 credits/title/intro and PR #521 axe/SFX attribution both merged. Combined #521 head eb470786ee9aa6c0d168ca613668dfe84eda09a5, push 47854834499 / PR 47854850941 SUCCESS. Prior normal CYD evidence: MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md and MILESTONE_AUDIO_PDM_P9H_AXE_ROUTES_PENDING_CYD.md. Individual acoustic acceptance is not combined physical certification.

## P10a — freeze and qualify existing runner

No firmware, assets, guards, partition, runner registry, profile or expected witness changes. No separate audio profile. Original SD PAK and current PCM assets, existing inverted panel environment `esp32-cyd-test-runner-inverted`, Serial 115200. Capture from cold reset including embedded SHA. Same flash and boot:
1. AUDIO SD GATE (1): require blocked=1 granted=1 outerHeld=1 depthRestored=1 joined=1 gateIdle=1 prefill=1; no unsafe teardown.
2. AUDIO NATIVE (4): real header-spawn Junction (M_DEAD), Entrance (M_STALKS), Sector2 (M_E2M2), Sector1 (M_E1M3), in that order. Require actual route admission, stream, exactly one mixed SFX/no rejected, memory and owner handback, cold replay where applicable. No relaxed guards or skipped case.
3. FULL REGRESSION (102): only if targeted cases pass; expected 107/107 total, no FAIL/SKIP/UNSAFE. If any failure, capture Serial and diagnose exact cause before changing production or test. FULL covers registered cases only, not all gameplay.

Existing runner isolates test persistence; no user save edits. No local build or physical result asserted. Combined normal gameplay smoke (fresh START/HELP/LOAD, SOUND OFF, SAVE/reload, combat, transitions and assigned/unassigned map route verification) is a distinct later gate. Remaining maps' soundtrack selection and actual heap admission are not yet certified; issue #507 and #261 stay open. Loading music remains deliberately deferred; do not broaden this qualification into continuous-loading audio or arbitrary buffer/voice changes.

Next decision from actual Serial. No new code until baseline warrants it. No merge authorization for this new PR.

## P10a physical acceptance — 7 December 2026

Exact firmware `26874f91f528e7816744b539f068b1ac8ef8767e`, esp32-cyd-test-runner-inverted, capture platformio-device-monitor-261207-170718.log, 709657 bytes, SHA256 50b6d8957684ce9505e5a7fbd35e06d55af323d5a9e53bd5c567e2c092de2b66. One POWERON_RESET, 30 registered suites, 102 FULL cases. Main still 019b35d07e12f5d3038b451facf5ecf01dc54a96; PR #522 tested head push [47857612053](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47857612053) and PR [47857626668](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47857626668) SUCCESS.

| Run | PASS | FAIL/SKIP/UNSAFE | Sampled min heap8 / largest / runner stack (B) |
| --- | --- | --- | --- |
| 1 AUDIO SD GATE | 1/1 | 0/0/0 | 110392 / 73716 / 5068 |
| 2 AUDIO NATIVE | 4/4 | 0/0/0 | 47120 / 38900 / 2460 |
| 3 FULL | 102/102 | 0/0/0 | 46948 / 36852 / 1276 |

107 actual CASE results PASS. Both SD gate witnesses all seven flags=1. AUDIO NATIVE four actual routes twice plus cold Junction replay: nine production Core0 FINALs, 3973920 submitted samples / 8279 TX (~180.22 s), zero overflow, DMA errors, short writes, SD wait misses, final clipping, all four SFX rejection reasons and reserve empties. All nine route streams mixed=1/rejected=0, immutable=1/player=exact, cleanup task JOINED, pin RELEASED, file CLOSED, gate OFF. Minimum production worker stack 1892 B. Maximum gap 41065 us, maximum read 5426 us. Junction reserve7680 B, Sector1 3840 B, Entrance/Sector2 reserve0 in this runner: direct path passed the exercised steady stream, not proof of buffered SAVE or stress resilience with zero reserve. PDM standalone PASS, separate diagnostic worker and all four resident cases PASS; five diagnostic workers each completed both cues and exact heap handback; their min stack1124 B distinct from production runtime. Junction Destroyed resident worker uses test M_STALKS, not proof of a production soundtrack assignment.

Cold baseline 112816 B -> 112344 B (-472, exact replay and subsequent route releases), save_isolation first case -200 B, standalone PDM -36 B, final 112108 B. All other 104 case clean witnesses exact heap before/after, memory=1 for all 107. These are bounded first-use retentions observed on this boot, not a proof of permanent allocation or general absence of leaks. No reset or unsafe cleanup. FULL ends COVERAGE scope=registered-only. Original PAK 241 entries, boot flash HIT no writes. No change to firmware, test or guards after test.

P10a PASS for combined registered runner. No need to repeat FULL102 for documentation-only commit. Remaining actual normal gameplay qualification and soundtrack routing/admission on Sector3 and the six unassigned maps (Sector4-7, Junction Destroyed, Reactor) are separate. Do not equate PDM resident test track override or SD gate synthetic stress with all-map production music and SAVE proof. No acoustic conclusion solely from runner log. Issues #507/#261 remain open; no merge without explicit authorization.
