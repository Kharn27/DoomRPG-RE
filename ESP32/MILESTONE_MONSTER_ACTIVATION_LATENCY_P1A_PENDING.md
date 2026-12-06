# MONSTER-ACTIVATION-LATENCY P1a — source audit and guard boundary TNR (pending CI)

Issue #503. Base main `1829c74a3212d7a0ef4c231ce64d510edce9f0c2`, verified before branch creation. AUDIO-PDM #508 remains draft, HEAD 34485781f8f14fe0e2794b442d62ab07e5c415fd, not cross-merged. No production source, flags, assets, saves, scheduler or registry changes in P1a. No hardware acceptance claim; this is a preparatory audit, not a fix.

## Historical and legacy evidence

P9 capture platformio-device-monitor-261203-105121.log SHA256 bbd4b1ae6a2cb3c1260f09f183b3b27a714bef68be0dd8c9e326c28564ecea8c, as documented in MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md (raw capture not independently reread here). Door event71 seq190 activates sprites220/264, SIGHT5070, turn87, delivered attack220 then SIGHT-HOLD, WAIT, ARM500, pose+150 SFX and final idle/COMPLETE. Five hold witnesses in that capture. Nominal 850ms is not an elapsed measurement.

| Stage | Desktop executable reference | Native main |
|---|---|---|
| Reveal | src/Render.c:2154–2168 Render_renderSpriteObject activates an eligible not-yet-active visible monster | ESP32/src/esp_native_gameplay_monster_activation_gate.c:125–145 observeVisible records bit and order once, no RNG |
| Cohort | src/Game.c:113–153 Game_activate links active entity; soundMonster is highest subtype eligible for SIGHT | ESP32/src/esp_native_monster_ambience.c:151–185 selects one live highest subtype from new ordinal prefix, private audio RNG |
| Cry | src/DoomCanvas.c:3025–3031 loop tail ST_PLAYING/AUTOMAP plays randomized sound and clears pointer; src/Sound.c:325–384 submits to audio channel, no explicit wait for SIGHT completion | ambience publishes intent then retains 350ms absolute guard using service nowMs; ESP32/src/esp_native_audio_intent.c publishes into bounded FIFO (16), ACK is consumer handling not acoustic playback |
| AI and move | src/DoomCanvas.c:2582 calls Game_updateMonsters when eligible; src/Game.c:2611–2629 calls AI once, lerps, initiates combat or ends turn; src/Entity.c Entity_aiThink decides attack/move | activation gate delivers turn; active_sequence.c:219–310 snapshots historical activation prefix, pauses for resolved probe; movement_activation.c rejects inactive monsters |
| Initial attack | src/Combat.c:502–560 Combat_monsterSeq stage0 sets +250ms; stage1 waits strictly past that deadline before setting pose. No SIGHT-specific 350ms check in this path | monster_attack_visual.c:543–655 rejects invalid/unsettled attacker, tests SIGHT guard then distinct pain hold, before arming first pose |
| SFX/cadence | src/Combat.c:560–625 pose sets +150ms sound deadline; phase interval = 10*monsterWpInfo subtype field; projectile updated | monster_attack_visual.c:657–743 renders first pose; sound due +150ms, phase due after render return, not from sight publication |
| Commit/return | src/Combat.c:627–665 stage2 applies accumulated damage and completes combat | monster_retaliation.c:356 waits for completed visual probe, lastResolvedProbe advances at commit; active_sequence.c:257–273 resumes ordinal only after resolution |
| WORLD | original turn/state gates; no dedicated SIGHT audio-completion barrier in inspected path | monster_attack_visual.c:501–535 treats raw or delivered unarmed probe as busy; preserve no input during combat |

This is a source comparison of the desktop reference, not a measured J2ME/device timing trace. The native 350ms is a presentation policy, not directly inherited from the inspected legacy combat path. It is not equivalent to legacy +250ms initial attack staging. The audio SIGHT cohort milestone (MILESTONE_AUDIO_SIGHT_COHORT_PENDING_CYD.md) records why it was added/extended and a bounded accepted CYD witness for exactly sprites220/264; cannot discard that oracle just because the port differs. Native private audio RNG is an established architecture contract; no claim of cross-engine RNG equality.

## Important native overlap and backend dependency

The guard starts from ambience service time, not the first attack wait. Four ordinal-range slots; fifth overlapping cohort conservatively coalesces with latest guard and may extend it. SOUND OFF at publication consumes new prefix without guard/replay. Existing holds are not canceled merely by SOUND OFF; session reset clears owner. Expired guard queries do not restart hold.

esp_native_gameplay_frame.c:545–592 marks finalPresented after successful presentation, then releases PAK and pumps audio at frame tail. esp_audio_entrance_music.cpp:1808–1850 pumpGameplay calls ambience after first presented door frame only when music/SFX-only backend and SD safety gates permit. It refills then mixes; main.cpp:605–619 calls gameplay coordinator before ordinary audio service. Consequently guard can overlap subsequent door frames and AI; only remaining portion can delay first attack, and first pose cadence starts after render return. No proof of how much overlap in event71. Publication timestamp does not imply first PCM output or audible onset. CydTestLive_service explicitly does not service ordinary audio consumer or physical touch, so a runner must acquire audio separately if testing actual playback.

## Hypotheses, current evidence

- H1: confirmed native-only SIGHT policy in examined paths; excess duration not established (prior ordering regression).
- H2: guard blocks first attack presentation, not necessarily turn begin or move; partial serialization is structural, actual overlap unknown.
- H3: expiry uses signed modulo delta and is polled; deadline overshoot plausible, not measured.
- H4: no per-member repeated publication in the normal ordinal-prefix contract; fourth/fifth slot overlap policy is conservative, not shown to occur in historical incident.
- H5: extra presentation not established; keep LCD P9 unchanged.
- H6: member budget/retaliation gating intentional; no measured reason to increase it.
- H7: frame pump and ordinary main audio service depend on current backend; #508 changes must be remeasured after merge. Existing main may lack compatible ADPCM files on the user's SD.

## P1a test scope

Extend existing audio_monster_ambience_host.c (actual production ambience TU, mocked activation/state/audio owners). Existing assertions unchanged. New cases cover short unsigned wrap, exact expiry, late first observation, repeated service, SOUND OFF new cohort and reset while a guard remains live. This is NOT a complete real gameplay/runner or audio-latency oracle. Existing workflow invokes audio_monster_ambience_host.py; CI pending. No new firmware test requested for P1a.

## Next implementation gate

Use existing esp_perf_game_p1 inputAccepted/inputCommit/sequence/member/frame and service gap observer. Add only bounded transaction correlation for actual reveal/guard remaining time and expiry observation, probe arm/present/resolve, audio intent sequence and consumer/mix witnesses. Use monotone microsecond timestamps for durations and keep production guard's modulo ms semantics. Report one transaction summary or bounded diagnostic trace outside hot frame loops; quantify instrumentation overhead. Main currently has PERF_GAME_P1=1 and STATS=0 in platformio.ini; do not silently assume all aggregate measurements enabled. Runner-only diagnostics must be absent in both production ELFs. Record each timed transaction, not sums of independent marginal medians. Define thresholds after baseline; no behavior change yet.

Existing registry 22 suites, documented FULL81. Existing mission_secret uses real filtered SELECT door fixture derived from original BSP (arena c3882516) and turns audio off; it is not proven to be event71 or to exercise sprites220/264. Verify that fixture against immutable source before reusing or extend its read-only discovery. MONSTER REVEAL / monster_reveal not registered in P1a. For N new cases, isolated suite + FULL twice = 162+3N; exact count only after registry implementation. Normal alternate panel profile esp-cyd-inverted; diagnostic esp32-cyd-test-runner-inverted. Do not request a flash or claim an A/B candidate until the real transaction witnesses are implemented. Keep user saves isolated and existing RNG/oracles intact; full suite, report negatives, measured audio with compatible assets, final production visual acceptance all remain open.

## P1b — pinned original source fixture (CI pending)

Read the original PAK blob c82d8549127ff56c65573852133f7357b0358b57 (2,457,398 bytes) from the same historical commit 465333b0753462dfb36438e8a45e19a2450d6d24 used by the existing corpus CI. Independently decoded Entrance /intro.bsp (offset 1945016, 21823 bytes; computed CRC32 623f34e4), including event71 at tile657 (17,20), commands199/200 opcode15, args68/67, flags0x300. Original line68 runs (1088,1280) to (1088,1344); line67 runs (1152,1344) to (1152,1280). Sprite220 at (1184,1312), tile658, definition17 type1 subtype0; sprite264 at (1440,1376), tile694, definition26 type1 subtype3.

Candidate test placement: tile656 (16,20), center (1056,1312), facing east angle0 toward tile657. Raw source block flag0, no base sprite or event at tile656. Source block flags for 657/658/694 = 2/2/0. This is a static candidate only: historical player position, dynamic collision, BSP admission, action commit, actual turn and audio still require live witnesses. Do not equate this with a validated reproduction.

Added monster_reveal_fixture_host.py to the existing original PAK CI job. It verifies the complete pinned PAK SHA256, all pack entry CRCs, Entrance identity, exact event commands/eligibility, door records, sprite records and entity definitions, and the empty approach cell. No new PAK/assets committed, no new runtime reader. Full PAK SHA256 verification and execution of the new Python test remain CI gates; the independent read above verified the BSP CRC and extracted the stated records, not a local execution of this new test.
