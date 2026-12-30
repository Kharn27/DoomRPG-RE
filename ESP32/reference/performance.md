# Performance, timing, scheduling and rejected optimizations

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [PERF-DUALCORE P7a — CYD + CI PASS (observer)](#record-e8496353ea3530d2) — `MILESTONE_PERF_DUALCORE_P7A_PENDING_CYD.md:1`
- [PERF-DUALCORE P7b — candidate discrimination (CI/CYD PASS)](#record-6a6181316f25630a) — `MILESTONE_PERF_DUALCORE_P7B_PENDING_CYD.md:1`
- [PERF-DUALCORE P7c — first read-only worker (CYD worker PASS / integration FAIL — experiment retired)](#record-9f4c91ad9eb483fb) — `MILESTONE_PERF_DUALCORE_P7C_PENDING_CYD.md:1`
- [PERF-DUALCORE P7d — reclaim obsolete telemetry, preserve fast AI (CYD + CI PASS)](#record-5bc61c007486618c) — `MILESTONE_PERF_DUALCORE_P7D_PENDING_CYD.md:1`
- [PERF-DUALCORE P7e — optional session-scoped ADPCM predecode (CYD PASS / CI FAIL — retired by P7f)](#record-f3c30750883e2593) — `MILESTONE_PERF_DUALCORE_P7E_PENDING_CYD.md:1`
- [PERF-DUALCORE P7f — existing DAC IRQ affinity, no persistent worker (CYD single-cycle PASS / CI PASS)](#record-4e9447ff26a9d19f) — `MILESTONE_PERF_DUALCORE_P7F_PENDING_CYD.md:1`
- [PERF-DUALCORE P7g — production consolidation (CYD + CI PASS — FINAL)](#record-8af31d3fd0aa2bcc) — `MILESTONE_PERF_DUALCORE_P7G_PENDING_CYD.md:1`
- [PERF-DUALCORE P8a — pure sprite-work admission screen (CI/CYD pending)](#record-4efe1601a342c774) — `MILESTONE_PERF_DUALCORE_P8A_PENDING_CYD.md:1`
- [PERF-GAME-P1 — instrumentation candidate, PENDING CYD](#record-cfaf4be1441dce45) — `MILESTONE_PERF_GAME_P1_BASELINE_PENDING_CYD.md:1`
- [PERF-GAME-P2a / #454 — BSP move classification shadow](#record-5141cad1923f60a3) — `MILESTONE_PERF_GAME_P2A_PENDING_CYD.md:1`
- [PERF-GAME-P3b — bounded 32-bit wall raster (pending CYD)](#record-fc82d1d34462593b) — `MILESTONE_PERF_GAME_P3B_PENDING_CYD.md:1`
- [PERF-GAME-P3c — partition resident range descriptors (pending CYD)](#record-16b1a006c93e93e6) — `MILESTONE_PERF_GAME_P3C_PENDING_CYD.md:1`
- [PERF-GAME-P3d — exact-tile spatial line index (pending CYD)](#record-791079314dd188de) — `MILESTONE_PERF_GAME_P3D_PENDING_CYD.md:1`
- [PERF-GAME-P3e — exact-tile spatial sprite index (pending CYD)](#record-fe6ab6c79657da8c) — `MILESTONE_PERF_GAME_P3E_PENDING_CYD.md:1`
- [PERF-GAME-P3f — bounded small PAK lookup (pending CYD)](#record-a89dcaf37cddf742) — `MILESTONE_PERF_GAME_P3F_PENDING_CYD.md:1`
- [PERF-GAME-P3g — plane row last-slot reuse (pending CYD)](#record-fa35ecd49c83abe7) — `MILESTONE_PERF_GAME_P3G_PENDING_CYD.md:1`
- [PERF-GAME-P3h — exact plane descriptor collection and native row step (pending CYD)](#record-f9f5034eca244b80) — `MILESTONE_PERF_GAME_P3H_PENDING_CYD.md:1`
- [PERF-GAME-P3i — bounded continuation UART diagnostics (pending CYD)](#record-182e754674b7135f) — `MILESTONE_PERF_GAME_P3I_PENDING_CYD.md:1`
- [PERF-GAME-P3j — one canonical line-state admission per spatial build (pending CYD)](#record-fca26b19eff4d519) — `MILESTONE_PERF_GAME_P3J_PENDING_CYD.md:1`
- [PERF-GAME-P3k — normal-profile chain and CROSS diagnostics (pending CYD)](#record-14c3144540e341ba) — `MILESTONE_PERF_GAME_P3K_PENDING_CYD.md:1`
- [PERF-GAME-P3l — native topology refresh CPU (pending CYD)](#record-084d6b54a6525da6) — `MILESTONE_PERF_GAME_P3L_PENDING_CYD.md:1`
- [PERF-GAME-P3m — sprite bounds-only scratch initialization (pending CYD)](#record-f786f30008ccf5d8) — `MILESTONE_PERF_GAME_P3M_PENDING_CYD.md:1`
- [PERF-GAME-P3n — bounded sprite mask run search (pending CYD)](#record-a92dd3f15a843544) — `MILESTONE_PERF_GAME_P3N_PENDING_CYD.md:1`
- [PERF-GAME-P4a — sprite decode count and scratch writes (pending CYD)](#record-6a596702f73d473a) — `MILESTONE_PERF_GAME_P4A_PENDING_CYD.md:1`
- [PERF-GAME-P4b — compact activation witnesses (pending CYD)](#record-608655a44437051d) — `MILESTONE_PERF_GAME_P4B_PENDING_CYD.md:1`
- [PERF-GAME-P4c — compact ordered turn boundary diagnostics (pending CYD)](#record-04d440d7d480710d) — `MILESTONE_PERF_GAME_P4C_PENDING_CYD.md:1`
- [PERF-GAME-P4d — branch-reduced sprite mask run scanning (pending CYD)](#record-5f127a613529fead) — `MILESTONE_PERF_GAME_P4D_PENDING_CYD.md:1`
- [PERF-GAME-P4e — batch same-texture plane LRU touches (pending CYD)](#record-4611b4e95cd715f6) — `MILESTONE_PERF_GAME_P4E_PENDING_CYD.md:1`
- [PERF-GAME-P4f — batch plane pixel accounting and branchless nibble (pending CYD)](#record-8d0fa1fc90fe2f44) — `MILESTONE_PERF_GAME_P4F_PENDING_CYD.md:1`
- [PERF-GAME-P4g — identify remaining redundant composition cost (pending CYD)](#record-22180d1f036053dc) — `MILESTONE_PERF_GAME_P4G_PENDING_CYD.md:1`
- [PERF-GAME-P4h — bounded exact LCD row retention (pending CYD)](#record-e2a391386469d43e) — `MILESTONE_PERF_GAME_P4H_PENDING_CYD.md:1`
- [PERF-GAME-P4i — first-goal continuity shadow (candidate)](#record-910150a79b108d31) — `MILESTONE_PERF_GAME_P4I_PENDING_CYD.md:1`
- [PERF-GAME-P4j — tile-only topology publication (candidate)](#record-b0716b595f62427b) — `MILESTONE_PERF_GAME_P4J_PENDING_CYD.md:1`
- [PERF-GAME-P4k — immutable topology FNV prefix (candidate)](#record-47e18ed67b3e4802) — `MILESTONE_PERF_GAME_P4K_PENDING_CYD.md:1`
- [PERF-GAME-P4l — dense sprite ordering (candidate)](#record-84a4b4a4dd5bcc70) — `MILESTONE_PERF_GAME_P4L_PENDING_CYD.md:1`
- [PERF-GAME-P4m — grouped immutable plane texture collection (candidate)](#record-d84021f4a6857d1a) — `MILESTONE_PERF_GAME_P4M_PENDING_CYD.md:1`
- [PERF-GAME P5a — CYD witness, 28 November 2026](#record-3293822d46b4bd83) — `MILESTONE_PERF_GAME_P5A_CYD.md:1`
- [PERF-GAME P5b — CYD PASS, diagnostic scope (28 November 2026)](#record-72bf97c69b8ef0c2) — `MILESTONE_PERF_GAME_P5B_CYD.md:1`
- [PERF-GAME P5c — CYD diagnostic PASS; broadened first-goal skip rejected](#record-7d1a0342a0290d49) — `MILESTONE_PERF_GAME_P5C_CYD.md:1`
- [Grouped P5c/P6a + AI14 A4 P11/P12 — CYD regression PASS, targeted witnesses pending](#record-453152b36cb2547b) — `MILESTONE_PERF_GAME_P6A_AI14_GROUPED_CYD.md:1`
- [PERF-GAME P6b — CYD regression PASS (28 November 2026)](#record-9683e27aaf82a96d) — `MILESTONE_PERF_GAME_P6B_CYD.md:1`
- [PERF-GAME P6c — CYD regression PASS / campaign stopping point](#record-22febe47718f44ee) — `MILESTONE_PERF_GAME_P6C_CYD.md:1`
- [PERF-UI P1b — single read-only overlay lease (pending CI/CYD)](#record-7bba7170978d7b80) — `MILESTONE_PERF_UI_P1B_PENDING_CYD.md:1`
- [PERF-UI P1c — CYD PASS for tested selector paths (5 December 2026)](#record-e5ee6c0db08973a8) — `MILESTONE_PERF_UI_P1C_CYD_PASS.md:1`
- [PERF-UI P1d — CYD RGB/selector PASS, audio comparison pending (5 December 2026)](#record-566ef95416455b07) — `MILESTONE_PERF_UI_P1D_CYD_PASS.md:1`
- [PERF-UI P1d — exact same-page dirty-band repaint (pending CI/CYD)](#record-c355a01cf065e7c5) — `MILESTONE_PERF_UI_P1D_PENDING_CYD.md:1`
- [PERF-UI P1e — CYD metadata PASS, latency target NOT met (6 December 2026)](#record-3f28ced1f7e94ba3) — `MILESTONE_PERF_UI_P1E_CYD_PASS.md:1`
- [PERF-UI P1e — same-page presentation metadata reuse (pending CI/CYD)](#record-44957263cae30f49) — `MILESTONE_PERF_UI_P1E_PENDING_CYD.md:1`
- [PERF-UI P1f — CYD PASS and user acceptance (6 December 2026)](#record-5bcf0f2165101fd5) — `MILESTONE_PERF_UI_P1F_CYD_PASS.md:1`
- [PERF-UI P1f — exact RGB565 in app flash (pending CI/CYD)](#record-d94ca3eb5b88f0dc) — `MILESTONE_PERF_UI_P1F_PENDING_CYD.md:1`
- [PERF-UI P1 — CYD RGB565 PASS; performance objective pending](#record-59d3012a761fb3c2) — `MILESTONE_PERF_UI_P1_CYD_PASS.md:1`
- [PR #241 — input réactif et pickup blanc pulsé (CANDIDAT)](#record-2f68b7f9173296ef) — `MILESTONE_PR241_FEEDBACK_INPUT_LATENCY.md:1`
- [SDL-B4 — Retrait des deux hooks mémoire SDL dormants : PASS matériel classic CYD](#record-488818f450398d72) — `MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md:1`
- [PERF-UI P1 — RGB565 CYD PASS, SD bottleneck still open (5 December 2026)](#record-5bcc64911a58fc5d) — `PORTING_STATUS.md:80`
- [PERF-DUALCORE P8a FINAL — CYD measurement PASS / worker REJECTED (1 décembre 2026)](#record-af4c66f004a53cc2) — `PORTING_STATUS.md:248`, `DOCUMENTATION.md:244`
- [PERF-DUALCORE P7a–P7g FINAL — CYD + CI PASS (1 décembre 2026)](#record-ab54af48ac534ed4) — `PORTING_STATUS.md:254`, `DOCUMENTATION.md:250`
- [PERF-GAME P6c — CYD regression PASS; final candidate (29 novembre 2026)](#record-5f8682764e7a15cd) — `PORTING_STATUS.md:302`, `DOCUMENTATION.md:298`
- [PERF-GAME P6b — CYD regression PASS (28 November 2026)](#record-4d22afbfd7a72ff2) — `PORTING_STATUS.md:308`, `DOCUMENTATION.md:304`
- [PERF-GAME P6a + AI14 A4 P11/P12 — test groupé CYD (28 novembre 2026)](#record-cdbbbb7b919e170d) — `PORTING_STATUS.md:320`, `DOCUMENTATION.md:316`
- [PERF-GAME P5c — diagnostic CYD PASS; first-goal expansion rejected (28 November 2026)](#record-de2ea833d89ddff2) — `PORTING_STATUS.md:326`, `DOCUMENTATION.md:322`
- [PERF-GAME P5a–P5b — diagnostic CYD + CI PASS (28 novembre 2026)](#record-d82e11f5fd528896) — `PORTING_STATUS.md:338`, `DOCUMENTATION.md:334`
- [PERF-GAME P4a–P4m + STORE-HUD — consolidation CYD + CI PASS (28 novembre 2026)](#record-e4b7c8cf06de1b22) — `PORTING_STATUS.md:356`, `DOCUMENTATION.md:352`
- [PERF-GAME P3b–P3n — consolidation CYD + CI PASS (28 novembre 2026)](#record-31d28509a70f9639) — `PORTING_STATUS.md:368`, `DOCUMENTATION.md:364`
- [PERF-GAME P2–P3a — PASS consolidation CYD (27 novembre 2026)](#record-58b627ea83ec364f) — `PORTING_STATUS.md:374`, `DOCUMENTATION.md:370`
- [PR #278 — SDL-B4, hooks mémoire SDL dormants retirés : PASS CYD normal (9 novembre 2026)](#record-369efe61943bc9d7) — `PORTING_STATUS.md:1294`
- [PR #236 — jalons A/B + cache immutable BSP : PASS matériel ciblé, performance récupérée (28 octobre 2026)](#record-8b5ab33e458a5075) — `PORTING_STATUS.md:1734`
- [PR #279 — Root-C, retrait du compteur desktop `memoryBeg` : PASS CYD (9 novembre 2026)](#record-42f3dbc11b87320d) — `PORTING_STATUS.md:4153`
- [SDL-B4 — Retrait des hooks mémoire SDL inutilisés : PASS CYD (9 novembre 2026)](#record-88de92fb4d4f6e06) — `DOCUMENTATION.md:1199`
- [Root-C — suppression de `memoryBeg` desktop du root CYD : PASS matériel (9 novembre 2026)](#record-0d1492fae72424d3) — `DOCUMENTATION.md:3095`

---

<a id="record-e8496353ea3530d2"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7A_PENDING_CYD.md:1`

# PERF-DUALCORE P7a — CYD + CI PASS (observer)

Base d4ae409d0cb4f214fb160d741ca60013d1bc4879 (MAPFLASH #482 merged during P7a; initial base 717a3b3404b022f9d61bc77fb73636bad7f08a4c); #459 / #453. No worker or gameplay/render/audio policy change. #447 paired replay, #454/#455 conservative skip/budget, #458 exact renderer work and #460 input policy remain separate.

## Static audit
- Platform espressif32 6.12.0 / Arduino 2.0.17. Upstream sdkconfig: running core 1, 1kHz ticks, trace and runtime stats disabled, task WDT 5s IDLE0 enabled, IDLE1 disabled. Confirm real build with BEGIN/task logs. Do not redefine precompiled SDK ABI. Loop stack 9216 B (esp32_loop_stack.cpp).
- main.cpp setup/loop owns state/RNG/session coordinator, rendering/activation/automap, menu/help, cleanup, audio producer and turn lamp. No parallel mutations.
- esp_audio_entrance_music.cpp owns SD File/ADPCM/SFX/ring publication on loop. Timer group1 timer1 level1 IRAM callback consumes SPSC ring; interrupt allocated on calling core, expected owner core (not direct ISR measurement). Existing maxIsrCycles, gaps and underruns retained.
- platform_video.cpp synchronous startWrite/pushPixels/endWrite, stack row 640B, one framebuffer; TFT HSPI. SoftXpt2046 polls IRQ and bitbangs GPIO, no touch ISR. SD separate SPI; flash backing esp_partition_read may stall both cores/cache. Existing RA2B present/SD/flash are elapsed, not CPU time. No SPI/flash changes. MAPFLASH-V2 P6 now included in base.
- P7TASK reports presence, affinity, priority, watchdog subscription result and HWM for stable named SDK handles; task count and OTHER show unknown tasks, not full census. No direct per-task runtime stats in stock SDK.

## Observer
Two IRAM tick hooks, single writer per core, aligned cumulative 32-bit counters; no heap, task, mutex, queue or framebuffer. P7CORE BEGIN and P7TASK at boot; WINDOW + two CPU lines + one compact P7PHASE line at heartbeat, at least 10s apart. Both cores sampled by owner phase (wallUs,L0,I0,O0,L1,I1,O1); wall includes nested I/O, render, preemption, nested audio in game. Delay explicit, report overhead next window. Tick coverage versus wall*Hz; delayed/missing ticks, alias, ISR time and busy-poll cannot be separated from CPU work by this method. Boundary skew possible, cumulative deltas reconcile. Registration mask 3 required. HWM bytes historical minima. min8 lifetime minimum differs from ALIVE samples. Static payload reported excluding padding/read-only constants. Disable with -D DOOMRPG_PERF_DUALCORE=0. No measured gain.

## CYD protocol after CI
Normal esp32-cyd, same saves: menu idle 20s, Sector1 slot05 idle 20s at same pose, rotate/move/fire into heavy group for several minutes, idle 20s, exit menu, slot09 or fresh Entrance, exit. Uninterrupted Serial including boot, no save. Compare coverage, phase samples, P1, RA2B, audio, MAPFLASH, heap/FNV. Host classifier/missing/wrap oracle does not prove ISR placement or timing. P7b/P7c conditional on actual evidence.

## CYD + CI PASS — 30 November 2026

Contextual candidate 40c2d7ed33cdb5923b1196b8fc5917880d4f2e87; CI push 46404472630 and PR 46404481348 SUCCESS. Capture platformio-device-monitor-261130-120307.log, 381523 B / 2758 splitlines, SHA256 d361bd240ea5defa7d44508f82b362fe0a444d8de33ba06dff2d6cc092cdd895. Serial does not embed Git SHA; display banner explicitly alternate-panel inversion=off (production esp-cyd-inverted profile, not proof of exact env), diagnostics disabled, 160x120, no PSRAM. Preserve panel profile in paired tests, do not claim normal classic panel RAM comparison.

21 complete windows 229898863us, core0 ticks229899 idle222646, core1 ticks229898 idle118019; 9 windows containing nonempty enemy COMPLETE records 93946475us, idle89563/93946 core0 and 29040/93946 core1; most loaded core1 window 10793486us, 32 delivered, core0 idle10045/10793 (93.07%), core1 idle591/10794 (5.48%). Boot six tasks: loopTask core1 priority1 WDT not subscribed, IDLE0 core0 subscribed, IDLE1 core1 not subscribed, esp_timer core0 priority22, ipc0/1 priority24 each pinned; Tmr Svc absent. Both hooks registered (3), trace/runtime stats off, static payload777B. IPC0 explains all sampled non-idle on core0; no direct proof of IPC cause or ISR residency. Tick totals agree with wall to about 1 tick/window; phase labels suffer alias (e.g. window 10006474us game wall2337627us vs core0 game3194 ticks, core1 1919): use whole-window results for headroom, NOT exact per-phase CPU %. Report wall ~45–50ms, mostly serial path; instrumentation overhead not paired. DAC maxIsrCycles469, one gap >90us in second sector session, zero underflows/underruns/recovery. Do not claim complete ISR census.

59 ordered COMPLETE, 25 nonempty, 150 delivered, max historical active31, 53/53 PLAN/COMMIT, 24 AI14NOMOVE, two menu exits, two MAPFLASH reuse HIT, NULL invariants, no unexpected reset. 45 SFX played (21+24), zero audible drops/rejects, six cumulative intentional handoff discards; maximum publication gap444ms. ALIVE heap8 min47748, allocator lifetime min28168, loop HWM1648 B, idle0 HWM440 B, idle1 HWM544 B. 48 RA2B samples all flash, 43 physical; marginal median world17234, sprite11966, hud1285, present39234, total76123, flashRead5206 us; no paired speedup claim. Two Sector1 loads, no new save. P7a PASS for bounded observation; no worker, no exact CPU/ISR durations, no proof of speedup. P7b to isolate LCD expansion vs driver transfer and existing sampled sprite geometry/read stages before any worker.



---

<a id="record-6a6181316f25630a"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7B_PENDING_CYD.md:1`

# PERF-DUALCORE P7b — candidate discrimination (CI/CYD PASS)
Base d4ae409d0cb4f214fb160d741ca60013d1bc4879; same PR #488. P7a CYD baseline documented separately in d39498c407a5b6137916d7ae07de602f0fc63e5e (docs-only). Headroom: 95.34% core0 idle ticks in nine windows containing enemy deliveries. No exact CPU attribution. P7a phase sampling suffers cadence alias, therefore use whole windows for occupancy; avoid interpreting phase ratios as measured CPU time.

## Candidate audit
| Candidate | Existing cost / dependence | Memory and risk / decision |
| --- | --- | --- |
| LCD scanout | 39.234ms median on 43 physical RA2B frames. 153600 wire bytes, nominal 55MHz => 22.34ms ideal wire-only floor (actual clock not measured). One framebuffer, synchronous TFT_eSPI startWrite/pushPixels/endWrite. | Row expansion and push separated by P7LCD. Parallel row expansion gain bounded by measured expand time; concurrent next-frame overwrite prohibited. DMA/row pipeline not authorized until data and explicit ownership/driver audit. |
| BSP / vertex projection | world 17.234ms median includes planes, texture read, ordered walls, shared Render scratch; visibility pass in sprites builds depth/leaf data and shared scratch. | Pure transform/project possible but must separate resolved immutable input from dynamic overlays, preserve ordered occlusion; no speculative map-wide projection buffer. Measure existing visibility/order first. |
| Sprite prep/raster | sprite11.966ms median, cold frame up to100.884ms in sample; buildOrder, persistent drop prime, automap publish, ordered draws with shared pack/cache, source and blend. | Reuse existing P2J visibility/order/source/draw/read/span sample, no code change in renderer. readUs overlaps other fields; order includes publication and is NOT pure. Only consider bounded snapshot/job after cost and exact semantics. |
| Planes | drawPlaneRow arithmetic per row then spanPlane shared cache/palette and framebuffer; no isolated current cost. | Pure arithmetic likely small, raster partition would need separate cache/scratch and texture ownership. Not selected without evidence. |
| Enemy navigation | first/continuation planners include rollback, local RNG and topology; first 9 calls77377us and continuation4 calls138115us in initial 9-delivery turn, pure aiGoalPlan 33033/17451us. | Cannot process monsters in parallel without world/RNG ordering. Investigate independent candidate directions within one committed snapshot only if later worth cost. |
| Audio | existing owner pumps SD/ADPCM/SFX, ring ISR; zero underflow, max gap444ms. | Moving producer changes SD/cache/ISR protocol, new stack and synchronization; not first target. |
No worker, no scheduler change, no new frame, no allocations by observer. P7b deliberately resolves the largest uncertainty in a single hardware capture, rather than offloading a synchronous function and immediately waiting.

## Instrumentation
P7LCD samples every 16th actual classic full scanout: setup, row expansion, push calls and endWrite, aggregate sums/max per game-phase/other-phase once per existing report. UAC, region, lamp excluded. No changed pixels, transfer count/order, or I/O; no per-frame log. micros wrap safe. Core0 idle/IPC0 tick deltas during sampled transfers are approximate boundary samples, not cycle counts; pushUs includes driver execution/polling/peripheral wait, not exact SPI wire time or CPU execution. Sample overhead 241 additional micros reads plus one at start/close (243 total for 120 rows), no overhead calibration yet. New observer static/stack costs reported or audited; existing P2J sprite sample explicitly enabled, P2 shadow remains OFF; P2J emits its existing small batch 1/16 attempts; Serial and timer observer effects must be considered. Host oracle exercises actual timing bucket code, wrap and max. No performance improvement claimed.
 
## Test after CI
Use SAME production panel profile as P7a (Serial said alternate-panel inversion=off; likely esp-cyd-inverted), preserve cache and saves. Sector1 slot05, idle 15s, repeat same initial back/back + 4 right turns then move to crowded fire room, combat for 60–90s, rotate away, idle 15s, menu exit; slot09 optional if convenient. Full Serial. Need P7B BEGIN, P7LCD and PERFGAMEP2J, existing P1/RA2B/audio and heap/stack. Select candidate only if measured recoverable wall time justifies bounded worker stack and sync. No prototype until evidence.

## CYD + CI PASS — 30 November 2026
Candidate c6decb819661f7a941d8d6deb51f06823b8cca8e; push 46407404997 and PR 46407423045 SUCCESS. Serial platformio-device-monitor-261130-122152.log, 351704 B, 2552 splitlines, SHA256 764b2211ec3d86eb968d667420360197e6e905b7c46ca2f8e26ead01d71ce5f3. Same inverted-panel production banner, 160x120, diagnostics off, no PSRAM. 34 complete core windows, 266038 ticks/core in game=1 windows, core0 idle259809 (97.66%), core1 idle139430. 73 game-phase LCD samples: total2676246us, setup11174, expand36373, push2625128, close3571, max36707; idle0 ticks2666, ipc0=0. Two other-phase samples separate. Expansion ~498us, push ~35961us (98.09% elapsed), not pure wire or CPU time. Do not parallelize x2 expansion alone. 65 P2J samples: preview45 (visibility/order/sources/draw/tail median 576/7893/277/7885/49us); normal20 (999/14170/302.5/4516/90us). 15 early preview samples same idle pose; sample bias and instrumentation/Serial cost prevent paired speedup claim. buildOrder includes mutable combat syncOwner and normal activation/automap; no direct worker call permitted. Dynamic line reads also update shared diagnostics; no concurrent BSP render. LCD/SD overlap not yet authorized; TFT remains loop-owned. 48 RA2B including 5 suppressed prime frames; physical medians world17404 sprite12656 hud1305 present39797 total83425us. 33 COMPLETE, 22 nonempty, 176 deliveries, max historical31. ALIVE min47620, allocator min28072, loop stack1692, 32 SFX no reject/drop, 3 handoff discards, max audio publish gap476ms, zero underruns, one DAC gap >90us, no reset, menu return, MAPFLASH reuse, NULL invariants. P7b observation PASS. Next P7c bounded first worker for pure frame hashes: parallel existing preflight read-only hashes, sampled scanout shadow, no I/O or gameplay owner transfer. Small potential gain, experimental lifecycle/overlap validation, not a claim of recovered 14/36ms.



---

<a id="record-9f4c91ad9eb483fb"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7C_PENDING_CYD.md:1`

# PERF-DUALCORE P7c — first read-only worker (CYD worker PASS / integration FAIL — experiment retired)
Same branch / PR #488; main d4ae409d0cb4f214fb160d741ca60013d1bc4879. P7b CYD report docs-only 78912d3861a9f4ad23370ed1e2e4bae9c9611f2d.
 
P7b: row expansion 0.498ms, transfer 35.961ms. Do not offload the tiny expansion; TFT/SD overlap would change established peripheral ownership and is not authorized. Sprite order 7.9/14.2ms median preview/normal includes topology getters with mutable syncOwner, activation, automap. Dynamic BSP also updates shared diagnostics. No naive call of these functions on another core.

First worker proves a narrow, genuinely independent job: full-frame byte-exact FNV, already required by pre/post compose validation, parallel to existing viewport/HUD hashes. Result joined before any mutation or publication; no second framebuffer or copied pixel payload. For each sampled gameplay LCD full transfer also run read-only shadow FNV on Core0 while Core1 remains sole TFT owner; compare serial reference after scanout before lamp/return. This tests overlap without moving TFT, PAK, SD, audio, gameplay, RNG, map or render scratch. No worker call from tick ISR. Allocation once at boot, 2048-byte stack + TCB + binary semaphore; if init fails use unchanged serial path. Only loopTask can start/join. Dedicated worker notification and semaphore, no loop notification collision. No outstanding lease on false; join timeout aborts instead of permitting a write/free during a lease. Worker stays blocked between jobs; 1 priority on Core0. Worker result sampled with independent serial byte loop (first and every16 preflight, every LCD shadow); mismatch/wrong core disables further dispatch and substitutes reference. Off switch DOOMRPG_PERF_DUALCORE_WORKER=0. No added frame or altered draw cadence. Host oracle checks known FNV and unaligned/tails/full length; RTOS behavior requires CYD. P7WORK per-window sums: dispatch, work, overlap before join, wait, verification, wall, max wait, stack, core, mismatch, disabled. Overlap includes elapsed scheduling, not exact CPU cycles. Observer overhead includes serial verification, P2J and LCD probes, cannot infer production gain from unpaired runs.

This is a temporary calibration and small real preflight offload, NOT a solution to the dominant LCD/sprite cost. Retain a permanent worker only if useful overlap justifies its stack; next candidate would require removing hidden mutable synchronization from sprite data access or carefully designing an independent audio/display contract. No promise of speedup. Test same esp-cyd-inverted panel profile, slot05 Sector1, 15s idle, rotations/move and 60–90s combat, menu return. Expect P7WORK BEGIN ready=1, both job kinds, mismatch=wrongCore=disabled=0, stack margin, no timeout/reset, unchanged audio and heap margins. Compare against P7b; no merge before hardware validation.

## CYD — 30 November 2026: worker mechanics PASS; integration FAIL
Tested f5c73c1731f74f5b5a1e349419bd88bb2bb6c895; Serial platformio-device-monitor-261130-145141.log, 280395 B, 2096 splitlines, SHA256 3ffa11206a7cbc26672b0c6600eb4796dbf170c411812c7ac1a047cfb51c08bf. Panel alternate inversion off, diagnostics disabled, no PSRAM. User reported no sound in gameplay.
- 12 complete worker reports per kind: 994 preflight jobs, 63 reference checks, zero mismatch/wrongCore/disabled; 490 completed before join. Sum work 801822us, dispatch 14912us, overlap 535730us, wait 276592us, verify 61492us, wall 947331us, max wait 568us. Mean work 807us, observed overlap 539us, wait 278us per job; no isolated paired speedup claim.
- 37 LCD-shadow jobs, all reference checked and finished before join, work/overlap 29934us, wait 206us total max6us, verify 36234us. No mismatch, wrong core or disabled. Worker min HWM1516B, loop HWM1660B. Worker dynamic heap cost 199364->196840 =2524B; reported static fields 222B (not ELF delta).
- 52 ordered complete enemy turns, 15 nonempty, 78 deliveries, max active32; MAPFLASH HIT zero erase/write, menu return, NULL invariants. No unexpected reset. ALIVE min49020 is misleading for comparison because gameplay audio was not allocated.
- Menu audio played; Sector1 WAV valid. HEAP-POST-REJECT before65752 after44976 minAfter47104, largest30708 minLargest16384. Deficit 2128B, consistent with the new 2524B boot allocation. FAIL-HEAP closes the file, ring and timer; gameplay intents backend=silent. User audible failure is authoritative. Menu music starts again on exit. No gameplay audio stability or speedup claim. Existing 16KB ring and safety threshold must remain untouched.
- CI push 46410857627 / PR 46410868840 both FAILURE at SDL-F27 original body parity (gameplay frame worker edits break strict historical reverse transform A2-P1f); earlier hash oracle passed. Do not weaken the historical oracle.
Decision: reject permanent worker for this workload on classic CYD. Its demonstrated overlap is small relative to 36ms LCD and 8–14ms sprite-order time, and audio regression outweighs it. Prototype is preserved in tested Git commit, not in shipping source. P7c1 restores exact P7b runtime, test and build blobs; retains P7a/b observers and the measured result. No new stack, threshold reduction, smaller audio ring, cache cut, or new owner. Confirm audio recovery on same checkpoint with short gameplay and menu return after CI success. P7c1 recovery CYD + CI PASS below; campaign remains draft. A future useful worker requires measured independent work, a real RAM funding plan, and audio-first admission/lifetime proof.


## P7c1 audio recovery — CYD + CI PASS (30 November 2026)
Firmware ac9ebd258b9ad5a6bf02a3bde1c0305b242a2bef, CI push 46433866649 / PR 46433877397 SUCCESS. Serial platformio-device-monitor-261130-193044.log, 383418 bytes, 2733 splitlines, SHA256 cea6bbdd759bf0e8c4fb51c2530196db84e74b1d4bf85429c1095b139b834bff. One boot, no worker, 6 tasks, heap8 boot199588 (+2748 vs failed P7c); same alternate-panel inversion off. Sector1 slot05: 68492 before audio, 47716 after allocation (612 above then-current 47104 guard), largest34804. PRESTART ready=1, ring16384, failClosed=0; 3964103 frames consumed, 35 SFX played, zero rejected/dropped/underrun/recovery/gapsOver90us; max publish gap429ms. 27 COMPLETE, 179 delivered, MAPFLASH reuse without erase/write, NULL invariants, menu return and title restart, no save. ALIVE heap8 min47620, allocator min28072, loop HWM1632. Audio engine recovery PASS; no separate audible confirmation beyond user's test report. P7c experiment remains rejected. Main advanced to 8eca2bd3ae931323c0fa215142fc33b843f5396f (#489 AUDIO-INTER, independently changed post-ring guard to46080); integrated candidate needs new CYD regression, not attributed to P7c1.



---

<a id="record-5bc61c007486618c"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7D_PENDING_CYD.md:1`

# PERF-DUALCORE P7d — reclaim obsolete telemetry, preserve fast AI (CYD + CI PASS)
Main 8eca2bd3ae931323c0fa215142fc33b843f5396f integrated at 6debfebf174ced693fd88efb6bc93c3e2e16b8c7; P7c1 report 82c6290fb6cad9492240370b0d4c551cb74e9557. Same branch/PR #488.

P7c worker cost 2524B heap + static fields, negligible gain relative to LCD/sprite cost, rejected due audio. Recovery P7c1 47716B post-ring with old 47104 guard; current main independently changes guard to 46080 for intermission. Do not spend that change as a worker budget. No new task in P7d.

P1 observer originally temporary. It shares a TU and compile flag with real trace cache and both spatial indexes. Never disable DOOMRPG_PERF_GAME_P1: that would silently disable optimized geometry. Keep it 1. New DOOMRPG_PERF_GAME_P1_STATS=0 in production config compiles out 16 histogram distributions, 2 cohorts, 6 load records, 10 phase records, timing arrays, counters and Serial reports. Shared cache objects, types, capacities, callers, fast flags, builds/queries and reset semantics retained. The off implementation uses external no-ops with unchanged signatures so evaluation of side-effecting arguments (line-index begin) remains mandatory. Snapshot calls return unavailable without touching output. No change to render, AI, gameplay, audio, PAK, cache capacities or task affinity. Some caller timer reads still remain; no claim of complete removal of sampling overhead. P7 observer/LCD and P2J remain for targeted measurements; re-enable P1 stats with =1 for diagnostic builds. Legacy test default =1.

Host oracle compares actual compiled object symbol sets, sizes and data savings (host only), checks all three cache symbols and public API identical, no diagnostic data symbols, trace lookup, side effect and reset invalidation. Existing P1 full observer oracle remains unchanged. CI full build required. CYD: normal same inverted profile, slot05, move/rotate, combat 60–90s, door/shots, return menu and reload (if convenient). Expect P7D p1Stats=off, no PERFGAMEP1 histogram reports, ordered COMPLETE/PLAN/COMMIT and correct SFX, same NULL/flash invariants, post-ring free and largest block recorded. Compare heap before/after audio and boot vs P7c1; main changed so attribution not exact; target >=1600 bytes reclaimed host symbol estimate, not guaranteed target delta. Do not create worker until there is measured surplus and an independent useful job. No claim of dual-core speedup. This step reduces actual runtime diagnostic RAM and serial overhead and establishes a memory-funding baseline.

## CYD — 30 November 2026
Candidate 015a17a192784c04eacab4a14a8d53b0053aa545; CI push 46489209581 and PR 46489218387 SUCCESS. Serial platformio-device-monitor-261130-231410.log, 386509 bytes, 2764 splitlines, SHA256 9ef19c679e86c2d89bb3c82601a30175bbff72ec965f3deead5a1a9ca652e387. One boot, 6 tasks, P7D stats=off and zero old PERFGAMEP1 reports. Boot heap8 201892 (+2304 vs P7c1); Sector1 checkpoint slot05 pre-ring70796/post-ring50020 (+2304), largest34804 unchanged. Main includes #489 independently lowering guard to46080, so margin3940 at priming, not solely P7d. 66 ordered COMPLETE, 19 nonempty, 99 deliveries, max historical34, 106 SFX played zero rejected/dropped, three deliberate handoff discards, 3750271 gameplay music frames, zero underrun/recovery/gapsOver90us, max publish gap386ms. MAPFLASH BOOT-ADOPT/reuse, no erase/write, NULL invariants, doors/pickups/dialog/combat and menu/title EOF. No second load, no save, no intermission exercised. ALIVE min47304 (all states), allocator minimum29888, loop HWM1600. 43 physical RA2B samples median world15377 sprite8658 HUD1282 present39136 total72238 flashRead4742us; not matched poses or isolated speedup. 61 gameplay-phase P7LCD samples total2232193us, expansion30147 push2192979, idle0Ticks2236 ipc0Ticks0. No new task and no unexpected reset. P7d recovery baseline PASS; next worker admission must be after successful audio start and remain optional. No claim of whole-game speedup.



---

<a id="record-f3c30750883e2593"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7E_PENDING_CYD.md:1`

# PERF-DUALCORE P7e — optional session-scoped ADPCM predecode (CYD PASS / CI FAIL — retired by P7f)
Same branch and draft PR #488. Main 8eca2bd3ae931323c0fa215142fc33b843f5396f. P7d CYD/CI PASS docs-only 495046116d72ae08b1635b5ed433eb33b322cfed. P7d recovered 2304B boot/post-ring; 50020B post-ring on slot05, largest34804. Audio floor independently 46080 by #489. Do not lower it.

Actual independent work: decode the next music ADPCM block (up to 1024 compressed bytes / 2041 DAC bytes) on Core0 while Core1 continues gameplay/raster/presentation. No second sample buffer or ring; reuse raw and decoded arrays, exclusively loaned until completion. Core1 still reads SD, validates owner, owns WAV cursor/loop, gain selection, volume, ring publication, SFX, ISR setup and all gameplay/TFT/PAK state. No SD or ring pointer on worker. Only after normal safe gameplay pump, q>=12274, <=16384, <2 physical reads this pump, no EOF/rewind, closed PAK/verified flash, prepare at most one extra block within unused normal read budget. Normal refill only consumes prepared block when existing capacity check passes, then updates counters/cursor exactly once. No publish early; no prime/menu/intermission worker. All ordinary unprepared blocks still synchronous. The existing underrun/clock guards and audio reserve remain unchanged. Pending read may be discarded on track close; file closed afterwards, never reused in next track.

Admission once per track after successful playback, precheck free8>=49152, largest8>=19456, create dynamic 2048B stack task pinned Core0 priority1. Actual post-create free8>=47104 and largest8>=16384 or stop task and fall back. No boot allocation or task on unconfigured/low-memory routes. Atomic release/acquire state + direct notification to dedicated task (no loop notification or semaphore), worker self-deletes after explicit stop acknowledgment, idle reclaims task storage. Bounded 250ms wait fails closed via abort rather than overwrite a live lease. No task access to job after Done or Stopped acknowledgment. First/every32 decoded blocks and errors compare independent owner re-execution of existing pure decoder (FNV of output plus exact stats; serial result used for sampled blocks). Any divergence/wrong core disables further prefetch for track. Worker failure invalid input falls through to existing decoder failure. No runtime heap claim until CYD. DOOMRPG_PERF_DUALCORE_AUDIO=0 compiles out worker and all prefetch, same serial read/publish code.

P7E ADMIT, WINDOW, FINAL, RELEASE: cumulative jobs, admitted publication, discarded pending, checked, mismatch, wrongCore, readyBeforeJoin, work/wait/age/verify microseconds, stack. Age includes scheduling/owner work, not exact simultaneous CPU. No claim of substantial frame speedup: ADPCM work may be too small to justify task even with overlap. This is a real asynchronous useful job unlike P7c hash shadow; keep only if measurements and audio safety justify it. Host oracle exercises policy boundaries and exact decoded output/stats at multiple sizes/gains/fades, invalid block. Real scheduling/stack/heap/SD/ISR need CYD.

Test same esp-cyd-inverted profile: slot05 Sector1, move and rotate continuously (including big combats), then idle 10s; return menu and reload same slot (important worker lifetime), short combat, return menu. Expect ADMIT ready=1 on sufficiently funded session; if ready=0 audio must still play and report fallback. On admitted session nonzero jobs and published, checked>0, mismatch/wrongCore/disabled=0, stack headroom, no TIMEOUT, release on exit, no task in menu, second session successful. Audio ring16384, zero underrun/drop/reject, NULL/MAPFLASH/order unchanged. Compare measured work vs wait and verification cost. No merge before CYD + CI.


## CYD — 30 November 2026
Candidate 3bec0b8778afd3b23287f9b7fb39c11cea013d2c; Serial platformio-device-monitor-261130-234309.log, 296794 bytes, 2167 splitlines, SHA256 676fff5cc5b2647960172b0dd400273d5b80fdf775bda37132280adb506fa1b1. Two Sector1 slot05 loads and two menu returns. Both admitted on core0; heap8 49836->47412 and 49828->47404, task cost 2424B each, largest34804 unchanged, worker HWM1504B. Final totals across sessions: 360 jobs/published, zero discarded, 13 checked, zero mismatch/wrongCore/disabled, 359 ready before join, work595078us, wait3014us, verify29188us, maxWait1428us, maxWork1872us. 1099263+560899 gameplay DAC frames (~75.3s), zero underrun/recovery, gapOver90us zero, maxPublishGap425ms. 25 SFX played zero drop/reject, 6 cumulative explicit handoff discards, 33 ordered COMPLETE (26 nonempty) /105 delivered, 46/46 continuations, max historical31, NULL invariants, two MAPFLASH reuse hits, no write/save, no reset, 6->7 tasks and returns to menu. ALIVE min47364, allocator minimum28184, loop HWM1644, boot heap201764 (-128 vs P7d). Both release reports heap88768, subsequent audio close heap109544/largest86004. No EOF of gameplay track, no failed admission or injected timeout. 43 physical RA2B samples median total93342us/world16391/sprite22382/present40776/flashRead10937; nonmatched scenes, no speedup claim.
CI push 46526827799 and PR 46526839505 failed at AUDIO-R2a historical ownership test (worker contradicts no-new-task contract); no waiver. Hardware validates independent useful work and two lifetime cycles, but 595ms work per ~75s, net work minus wait/reference ~563ms (<0.8% elapsed, not measured frame gain), 2424B persistent task is not justified. Retire experiment rather than relax historical guard; P7f restores P7d serial decoder and studies existing DAC IRQ affinity without a permanent task.



---

<a id="record-4e9447ff26a9d19f"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7F_PENDING_CYD.md:1`

# PERF-DUALCORE P7f — existing DAC IRQ affinity, no persistent worker (CYD single-cycle PASS / CI PASS)
PR #488, same branch. Main 8eca2bd3ae931323c0fa215142fc33b843f5396f. P7e actual two-session CYD PASS but CI FAIL (AUDIO-R2a line57 no xTaskCreate). Retired: 2424B task for 595ms decode work over ~75s. Restore P7d serial ADPCM (no worker, no extra prefetch, no header or test), no guard waiver.

Instead move the existing TG1T1 22050Hz IRAM LEVEL1 DAC callback to Core0 only for configured gameplay tracks; menu/intro/intermission stay Core1. No permanent task/stack/ring/queue. SDK ESP-IDF v4.4.7 source components/driver/timer.c confirms timer_isr_callback_add calls timer_isr_register->esp_intr_alloc_intrstatus on caller core, callback_remove masks source then esp_intr_free, timer_deinit pauses/disables/frees driver object. See https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32/api-reference/system/intr_alloc.html and https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32/api-reference/system/ipc.html. Use existing ipc0 task only at install/remove, blocking call completion. No IPC in frame, mixer or ISR. If remote registration fails, retry original local route before clock; if removal fails, abort rather than free a live ring. Actual clock core witness and play core witness captured once per phase; original frequency guard unchanged. Pause timer, mask source, remove on allocator CPU, then deinit/free. Release/acquire lifecycle publication; SPSC rd/wr unchanged. Use relaxed atomic DAC byte load/store for published SFX overlay, and re-check reader lead after each potentially slow flash read in all three mixers; existing 64-frame checks and lead thresholds remain. No guarantee of arbitrary scheduling stall immunity; no added ring or critical section. No SD/PAK/gameplay in IRQ. IPC stack use needs CYD; existing ipc0 high water was 516B prior, no claim of sufficient margin until tested. Observed callback-body cycle count modulo 2^32 excludes driver wrapper and measurement overhead; compare clock/play core and zero underruns, gaps, SFX and memory, not claim frame speedup. IRQ tick count is not represented by FreeRTOS task occupancy.

Host fake IPC compiles actual route helpers: two matching remote lifecycle calls, menu/intermission local, remote allocation failure and IPC failure local fallback; checks lifecycle ordering and atomic ring publication. Historical SFX and R2f clock source guards updated to match exact atomic mix, phase publication and uncapped clock increment; no weakening of no-task AUDIO-R2a or PCM/clock checks. First CI failed on old SFX source anchors; tests-only correction bd217b78463a2b7e890de2539584eaddef4e7169 fixed them. Flag DOOMRPG_PERF_DUALCORE_DAC=0 keeps local allocation, still atomic byte/phase hardening and reporting.

CYD: same esp-cyd-inverted profile, boot/menu music, load Sector1 slot05, move/rotate and combat incl barrel and sustained SFX, idle, quit, reload slot05 then exit again. Require P7F INSTALL owner=1 irq=0 ipc=1 and CLOCK clockCore=0, STREAM/FINAL playCore=0 for gameplay; menu IRQ1; paired REMOVE same core before ring free; tasks=6, no P7E, heap restored near P7d, safe ipc0 stack water, no audio drops/underruns/clock failure/stack overflow. If fallback occurs record reason; no claim of migrated IRQ. Verify return menu and second load; no merge until real test and CI. If cross-core DAC timing worsens or IPC stack/IRQ unsafe, restore P7d exact.

## CYD — 1 December 2026
Candidate bd217b78463a2b7e890de2539584eaddef4e7169, push 46531354301 / PR 46531363236 SUCCESS. Serial platformio-device-monitor-261201-005003.log 245609B /1826 splitlines, SHA256 4e6d89112df3af3bc07f3cbcb65ec2738a653f2d71bf6a100afa026c8db2c155. Boot heap8=201860; six tasks throughout. Menu IRQ1, HELP navigation/back, single successful Sector1 slot05 load (earlier slot selection canceled), remote IRQ0 install/clock/play/remove, IPC stack HWM404B both install/remove, 22025Hz calibration, final 2926288 frames (132.71s nominal), 1081231651 body cycles (4.505s @240MHz, ~3.4% of wall interval, not full ISR or paired renderer speedup), maxGap14427 cycles (~60.1us), maxIsr600 cycles, no underrun/recovery/gapOver90us, maxPublishGap442ms. Ring16384 unchanged. Heap8 post-install49904 largest34804, ALIVE min49824, allocator lifetime min30076, loop stack HWM1740B. Relative to P7e post-admission +2492B, not exact causal delta. 38 played SFX zero reject/drop, 5 cumulative handoff discards, 22 ordered COMPLETE/66 delivered, 28/28 continuation PLAN/COMMIT, one barrel chain of two, MAPFLASH reuse without writes and NULL invariants. 43 physical RA2B median total78315us/world14037/sprite7828/hud2175/present41791/flashRead5786, different scenes; no paired gain claim. Clean return menu IRQ1 + ready=1, session off and no save. Only one remote lifecycle, no second reload, no EOF/transition/SOUND OFF/failure injection exercised. Retain IRQ migration; P7g retire temporary observers by build flags and test multi-track lifecycle. Keep CI host oracles.



---

<a id="record-8af31d3fd0aa2bcc"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P7G_PENDING_CYD.md:1`

# PERF-DUALCORE P7g — production consolidation (CYD + CI PASS — FINAL)
Same branch agent/esp32-perf-dualcore-p7 / draft #488. Main 8eca2bd3ae931323c0fa215142fc33b843f5396f. P7f candidate bd217b78463a2b7e890de2539584eaddef4e7169 hardware single-cycle PASS and CI push 46531354301 / PR 46531363236 SUCCESS; evidence in P7f report, docs-only commit 65a0e8a5e7b29fc77ba9274f22f7d9a8227a5fab.

Keep the exact P7f audio implementation and host oracles: real IRQ0 gameplay, IRQ1 menu/intro/intermission, existing IPC only at boundaries, no persistent worker, unchanged SD producer/16KiB ring and guards. Keep P1 cache owners and P1_STATS=0. Retire only temporary P7 tick/phase/LCD and P2J sprite sampling from normal builds by setting DOOMRPG_PERF_DUALCORE=0 and DOOMRPG_PERF_SPRITE_SAMPLE=0. P7f DAC affinity remains independent (DOOMRPG_PERF_DUALCORE_DAC=1). P2 shadow remains off, coalescence and RA2B remain on as in main. Existing no-op observer API retained for diagnostic A/B; no runtime owner or rendering arithmetic changed. Host test builds the real observer disabled and requires empty object and no linked observer symbols, compiles actual no-op API, checks production flag independence. P7 observer had 893B reported static fields, P2J 12 uint32 + active flag (alignment dependent); expect ~0.9KiB static reclaimed, exact ELF/heap delta and timing pending. No claim of frame speedup. Avoid further permanent task experiments without materially useful work and memory funding; P7c/P7e rejected on measured tradeoff. Scope does not close experimental high-resolution renderer or MAPFLASH campaigns.

Final CYD protocol, same esp-cyd-inverted: load Sector1 slot05, move/rotate/attack (including barrel if available), exit menu, reload slot05 or Junction, check music and SFX and exit again. If practical, exercise SOUND OFF/ON via options and a level transition with M_INTER. Require gameplay P7F INSTALL/CLOCK/STREAM/FINAL/REMOVE core0, menu core1, paired release, six tasks, no P7CORE/P7PHASE/P7LCD/P7B/P2J logs, no new P7E worker. Existing P2L or other independent diagnostics may still print. Check boot heap8 vs P7f201860 and post-install vs 49904 on same slot, largest8, IPC stack >= observed404B as target (not a new runtime gate), no underrun/recovery/drop/clock failure, NULL, MAPFLASH, ordered AI. At least two gameplay IRQ lifetimes needed for final confidence; no failure-injection claim. If all pass, record docs-only final evidence, summarize in PORTING_STATUS and DOCUMENTATION, make PR merge-ready but do not merge without request. No local firmware build claim.


## CYD final — 1 December 2026
Candidate 4bee868ae15406d3fe89479dcbcfc4300b37101c; CI push 46540957076 and PR 46540964387 SUCCESS. Serial platformio-device-monitor-261201-010130.log: 476526 bytes, 3514 splitlines, SHA256 c5dd753d4058202ffb92b9926c025b31bf4244ae1e6d0f49b99a40f61a70a43a. Alternate-panel inversion=off, one power-on boot, six tasks at every P7F witness; no P7CORE/P7PHASE/P7LCD/P7B/P7D/P2J/P7E logs. Boot heap8 202928 (+1068 versus P7f201860); stable post-install Sector1 same slot05 50868 (+964 versus49904), largest38900 (+4096 versus34804). Gameplay ALIVE min49296 across different maps; Sector1 later 49600 (not matched pose). No measured allocator-lifetime minimum in this observer-off build. IPC0 HWM404B each add/remove, owner1 HWM1532B at later local intermission/menu witnesses. Four complete remote lifetimes: Sector1 2404690 frames/893667982 cycles, Junction148738/54854986, Entrance38413/13947242, Junction628055/233066923. Total3219896 frames (~146s nominal), 1195537133 callback body cycles (~4.98s @240MHz, ~3.4% elapsed; not total ISR cost nor paired frame speedup). IRQ0 clock/play witnesses on each, paired remove before file/ring release, no fallback. Menu and M_INTER IRQ1; M_INTER534393 frames, prestart1113ms, readyToPresent66ms, ACK closed before BSP. Zero underruns/recoveries/gapsOver90us in all final reports, worst gameplay gap14647cycles, body max600 cycles, max publish gap499ms (close to 500ms telemetry threshold but below 743ms ring budget); 61 gameplay SFX played (56+0+1+4) no reject/drop, four cumulative explicit handoff discards, queue/cursor errors zero. Two clean menu exits. 62 ordered turn COMPLETE, 13 nonempty, 44 deliveries, max active34, 12/12 continuation PLAN/COMMIT; barrel chain of two; 48 RA2B reports incl five suppressed, 43 physical medians world14701 sprite9849 HUD2167 present41720 total75861 flashRead6621us (not matched scenes). Five ENGINESESSION READY NULL, seven MAPFLASH reuse HIT (including same-transition handoffs), no save writes, no panic/reset. Sector2 route=deferred unknown_track, not an IRQ failure; five fail-closed chaingun attacks multi-loop-presentation-family are separate gameplay coverage gap, not attributed to P7g. No SOUND OFF/ON, gameplay EOF or forced IRQ allocation/removal failure material witness. P7g complete for planned scope; retain exact runtime blobs and document only. No new flash test required solely for docs.



---

<a id="record-4efe1601a342c774"></a>

**Retained source:** `ESP32/MILESTONE_PERF_DUALCORE_P8A_PENDING_CYD.md:1`

# PERF-DUALCORE P8a — pure sprite-work admission screen (CI/CYD pending)

Base verified main `590fb760863f1130ed3baa76f3e535d659117333`, merged PR #488 (merge commit same SHA). Branch `agent/esp32-perf-dualcore-p8`; no merge authorization. P7a–g and current PORTING_STATUS/DOCUMENTATION reviewed, including rejected FNV and ADPCM workers. Scope classic CYD 160x120, 4MiB flash, no PSRAM. No P7 performance claim beyond measured IRQ body migration.

## Source audit and candidate disposition

- LCD: platform_video.cpp PlatformVideo_present owns one 640B row, repeats each row twice in a single synchronous TFT_eSPI transaction. P7b 73 gameplay samples: expansion 36373/73=498us, push 2625128/73=35961us, total 2676246/73=36661us; push 98.09%, not isolated wire time or CPU time. Nominal HSPI 55MHz and 153600 wire bytes imply ideal 22.34ms, not measured. Row expansion alone cannot justify task/IPC. Async DMA needs capability/alignment, transaction completion and immutable row lifetime, and shared driver/flash/SD audit. No independent next-frame raster is legal while scanout still owns the sole framebuffer. DMA could reduce CPU polling without using Core0; separate display campaign, not part of P8a.
- BSP visibility: esp_native_bsp_visibility.c buildForView uses live Render columnScale, restores before/after Scratch (each capped 740B); traversal/culling is ordered, not a pure parallel operation. mapSpriteVisibleReadOnly calls cachedSpriteLeaf, which mutates lazy global 2048B cache on misses/map change and consults projected monster owner. ReadOnly means no gameplay activation, not reentrant/thread-safe. Normal mapSpriteVisible also activates monsters; esp_native_gameplay_sprite_overlay.c resolves live positions, crates and consumed/pose visuals.
- Sprite buildOrder: only the resolved coordinate nudge, fixed-point sort depth, order insertion and order FNV can be isolated without owner calls. At most 64 admitted Order records, 12B each on target (768B existing workspace); no new snapshot here. P4l already optimizes dense insertions with exact tie order. P7b P2J order includes buildOrder + drop prime + automap publication (preview median7893us, normal14170us), NOT pure geometry. Measure the actual pure subset before considering a job. Do not copy all map sprites or offload cachedSpriteLeaf. Drop priming/automap publication remain owner-only.
- Planes: esp_native_plane_renderer.c drawPlaneRow -> spanPlaneCore uses shared PlaneWork cache/palette, PAK ranges and framebuffer. Pure row math is not independent expensive raster; no duplicate caches or framebuffer.
- AI: movement planning and publication depend on live occupancy, RNG sequence, commit/rollback, render and continuation order. No inter-monster parallelism, no duplicated live caches; only future bounded immutable candidate inputs might be considered after profiling.
- P7c 2524B worker + 222B reported static, mean preflight work807us, audio admission failed; P7e 2424B worker for 595078us / ~75s, retired; do not lower audio reserves. P7g same slot post-install50868B, floor46080B, largest38900B, six tasks, IPC0 stack HWM404B; margin4788B is not guaranteed disposable. P7f existing IRQ0 audio stays unchanged. ESP-IDF v4.4 IPC docs require simple short nonblocking callbacks (https://github.com/espressif/esp-idf/blob/v4.4/docs/en/api-reference/system/ipc.rst); high priority/shared mutex and small stack mean no using IPC as a general worker. DMA docs require DRAM/aligned DMA-capable buffers (https://github.com/espressif/esp-idf/blob/v4.4/docs/en/api-guides/memory-types.rst). No task creation or driver changes.

## P8a implementation

Temporary independent flag DOOMRPG_PERF_DUALCORE_P8_PROBE=1 in normal/inverted inherited profile. P7/P2J/P1 stats remain off, DAC=1 and caches unchanged. Exact existing buildOrder arithmetic/insertion/hash; sample first and every 16th order attempt, cap 48 successful reports/boot. No extra reads, replay, copies, allocations, worker, or framebuffer writes. Two byte counters and small local timing fields; target ELF/stack/heap delta not measured yet. No timers in rejected/hidden loop, no timer reads in unsampled attempts. Report after successful sprite render and PAK close/scratch restore, not in candidate loop.

[P8SPRITE] sample preview objects candidates drops candidateUs hashUs scanUs postScanUs clockPairUs orderFNV. candidateUs includes coordinate/depth/insertion/record assignments for admitted candidates only, hashUs exact existing order hash; both wall-clock, timer overhead/quantization/preemption included, not measured independent CPU time. scanUs includes admission + pure work and measurement overhead; postScanUs includes drop prime and automap; do not add pure time to scan time. clockPairUs is a single back-to-back witness, not a reliable correction; report raw values. No speedup claim. Existing host admission oracle exercises observed vs unobserved actual buildOrder (fake clock) with same stats, candidate array, owner calls and malformed leaf fail-closed in normal and trace; existing old/new parity unchanged; CI pending. Flag=0 removes probe code and fields.

## Acceptance and test

After CI green, use same release panel as P7 (esp-cyd-inverted for alternate/inversion off, otherwise esp32-cyd). Preserve saves/PAK; load slot05 Sector1; move/rotate and combat near crowded rooms for 60–90s, include quiet and dense views, then menu return and optionally Junction reload if sample budget remains. Capture full Serial. Expect [P8SPRITE] nonzero samples for normal and preview, 0..64 candidates, candidateUs+hashUs <= scanUs (raw intervals), stable order accounting; compare by candidate count and preview, not unpaired FPS. Require audio IRQ0/gameplay IRQ1/menu, ring16384, zero underrun/recovery/reject on active music, six tasks, NULL, MAPFLASH, ordered AI and clean exit. No full local firmware build or target data claimed.

Decision gate: do not create a worker unless raw pure-work measurements show a material opportunity even before copy/dispatch/join and identify independent owner work to overlap. For screening, target at least 2ms typical on dense views (engineering threshold, not predicted gain); outliers alone insufficient. If measured work is far below this, retire probe, restore exact runtime/test/config blobs (retain report), conclude P8 without speculative worker. If above, separately design bounded snapshot and paired A/B with audio-first RAM admission. No forced flash just for a docs-only update.


## CYD — 1 December 2026: measurement PASS, worker admission REJECTED, candidate CI FAIL

Contextual candidate `49b7f33e580a4eb268e420e7bdb62c8d3944238e` (Serial does not embed Git SHA); alternate-panel inversion off, classic 160x120, no PSRAM. Capture `platformio-device-monitor-261201-014031.log`, 456096 bytes, 3366 decoded splitlines (UTF-8 replacement for boot bytes), SHA256 `a3d9fda9222cc755fe996ab55ce43e9c99e303283a24c28dd7c24231abe98e29`. One power-on boot, Sector1 slot05 V11 -> menu. 48/48 consecutive P8SPRITE samples, 41 normal/7 preview, all 278 source sprites, 0..34 candidates, median11.5. Every candidateUs+hashUs <= scanUs, no candidate count overflow. Clock pair0..1us. Raw wall-time intervals, not isolated CPU or paired frame speedup.

| Cohort | n | candidates max | pure candidate+hash median / max (us) | scan median (us) | post-scan median (us) |
| --- | ---: | ---: | ---: | ---: | ---: |
| All | 48 | 34 | 98.5 / 218 | 2702 | 2636 |
| Normal | 41 | 21 | 103 / 192 | 2700 | 2682 |
| Preview | 7 | 34 | 82 / 218 | 2763 | 86 |
| Dense >=20 | 5 | 34 | 167 / 218 | 3034 | 2878 |

CandidateUs median76/max199/sum4053; hashUs median20/max26/sum948; pure total5001us, scan total134296us (3.724%), post-scan94375us (pure 2.187% of scan+post). Densest sample4 preview34 candidates, pure218us (199+19), scan3216us, post49us. No sample reaches 2ms screening threshold, maximum9.17x below. Coverage limited to one map and five >=20 candidate samples, no extrapolated full-map bound or paired gain. Reject worker: sub-millisecond independent work before dispatch/copy/join, no funding for a new stack or duplicated mutable cache; no use of IPC for per-frame work.

P7 regression witnesses: boot heap8=202928, Sector1 same slot post-IRQ=50868 largest38900, same as P7g; game ALIVE min48128, largest sampled min34804 (not allocator lifetime min). Six tasks, IPC0 HWM404B both installation/removal, IRQ0 clock/play, 3548419 DAC frames (~160.9s nominal), 1321558495 ISR body cycles (~5.51s @240MHz, not FPS gain). Menu IRQ1 before/after, 22024Hz calibration. Final gameplay zero underrun/recovery/gapsOver90us, max gap14726 cycles, max ISR600 cycles, max publish gap488ms (near 500ms telemetry threshold); 88 SFX played zero reject/drop/overflow/cursor gap, 3 explicit handoff discards. 68 ordered COMPLETE/BEGIN, 60 nonempty, 443 delivered, max active34, 131 PLAN/131 COMMIT continuations, 65 chain completions, 8 retaliation commits. 48 RA2B samples (5 suppressed), all flash SD range=0; 43 physical medians world14170 sprite10194 HUD2747 present38145 total74778 flashRead6525us, unmatched scenes. MAPFLASH BOOT-HIT and one REUSE HIT, no erase/write witnessed, reserve margin14392B, NULL shapeData/mediaTexels, resident reset empty=1 and menu-ready, checkpoint unchanged, no save or unexpected reset/panic/WDT. No multi-map/reload/transition/SOUND OFF/ON or fault-injection coverage; no audio/AI feature closure inferred.

CI push [46546392460](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46546392460) and PR [46546428447](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46546428447) both FAILURE at SDL-F28 frozen historical parity; job log explicitly shows perf_game_p2a_history.py line614 P2l wiring inverse assertion for esp_native_sprite_renderer.c. The new host admission check was skipped; no claim of its execution or full CI success. No waiver or historical inverse alteration. Since measured workload fails admission, retire P8a completely: restore exact source/config/test blobs from merged P7 main `590fb760863f1130ed3baa76f3e535d659117333`. Final branch diff against that base is docs-only, no new firmware candidate needed solely for report. Final CI must pass before merge-ready; no merge authorization. P8 closes this candidate investigation, not proof that all imaginable parallelism is impossible. DMA/pipeline requires a separate display ownership/peripheral campaign; revisit multicore only with materially independent workload and measured memory funding.



---

<a id="record-cfaf4be1441dce45"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P1_BASELINE_PENDING_CYD.md:1`

# PERF-GAME-P1 — instrumentation candidate, PENDING CYD

Issue [#447](https://github.com/Kharn27/DoomRPG-RE/issues/447) in epic [#453](https://github.com/Kharn27/DoomRPG-RE/issues/453).
Base main: e84f2f9498fca0c2172af4c0ef03742e1d701b18.
Branch: agent/esp32-perf-game-p1-baseline.

**This is a measurement candidate, not a CYD PASS or an optimization.** No scheduling, AI, RNG, collision, render, SAVE, audio or input policy changes intended. One live member per service and serialized one-probe-in-flight remain intact. No framebuffer, PSRAM, ZIP, or heap allocation by the observer.

## Measurement contract

The normal \`esp32-cyd\` firmware has temporary \`DOOMRPG_PERF_GAME_P1=1\`. For a local A/B comparator, switch only the build flag to 0, rebuild the *same* normal environment and label firmware provenance; do not use bringup/trace as a memory/performance comparator. All observer hooks are compile-time disabled with inline no-ops when flag=0.

The observer has one loopTask writer, two fixed cohorts (\`pre\` historical activationCount < 16; \`mass\` >=16), bounded static histograms and **two cumulative aggregate log lines every 8 completed turns**. The 24 activations are historical, not 24 living or on-screen monsters. p50/p95 output is the *upper limit of a power-of-two millisecond bucket*, **not exact quantiles**; max values are exact microseconds to the clock resolution.

- \`wall\`: first active-sequence service entry through completion, including gaps and external work.
- \`service\`: sum of time within calls to \`ActiveSequence_service\` (wall-clock microseconds, may include RTOS preemption and pre-existing Serial logging, **not pure CPU cycles**).
- \`gap\`: sum of inter-service gaps after previous return until next entry. This may contain rendering, audio, input polling, other services, delay(5) and RTOS scheduling.
- \`member\`: immediate probe plus movement/attack transaction only. No added member printing.
- \`composedFrames\`/\`framePresents\`: calls to the native composed frame and their published physical frames, plus preview count and max LCD present microseconds. **Direct UI/feedback presents outside the frame compositor are not measured here**.
- \`inputResponses\`: semantic accepted touch through the end of the consuming resident service. This is **not raw physical touch→interrupt and not by itself a world commit**. `committedActions` separately times accepted touch→successful final MOVE, MOVE-DIALOG or TURN marker **after rendering and rollback checks**; this is an upper-bound confirmation latency, not the instant of the early logical commit. SELECT/PASS/weapon are not included. Combat-blocked taps and one-slot input BUSY are counted without policy changes.
- \`aborted\`: explicitly terminated/fail-closed sequencer paths; not included as successful turn latency.

Measured clocks: ESP-IDF \`esp_timer_get_time()\`, monotonic microseconds since timer initialization. Calling the clock adds some cost. Initial first-member work may be recorded in a cohort before the sequence wrapper learns of a transition; member samples are categorized directly by its captured \`activeCount\`.

## Reproducible CYD protocol

1. Build and flash **normal** \`esp32-cyd\` at the PR's exact commit; record SHA, PlatformIO flags and serial log filename. The firmware does *not* currently self-report binary SHA in Serial.
2. From the same Sector 1 SAVE/checkpoint, follow an identical move/facing/weapon path and RNG/control sequence. Record baseline before wakeup then activate the clustered eight (about 24 historical activations / seven handled). Continue for **at least 8 full turns after the wakeup**.
3. Exercise on-screen, off-screen, occluded and entry/exit visibility, subtype4 three-goal, no-move collision, multiple attacks. Annotate cases from gameplay/serial, not inferred solely from \`activeCount\`.
4. Capture \`[PERFGAMEP1]\`, \`[MONSTERACTIVESEQ] BEGIN/COMPLETE\`, \`[MONSTER3GOAL]\`, \`[VIEWANIM]\`, \`[MONSTERRETAL]\`, \`[RAMBUDGET]\`, \`[AUDIO*]\` and state/RNG/topology fingerprints where already available.
5. If assessing measurement overhead, perform an independent A/B run with macro OFF and identical scenario at normal env; use pre-existing log landmarks since the OFF binary has no PERF lines. Note that exact gameplay/RNG equality is **not yet proven** and do not claim quantitative speedups from unlike runs.
6. Check heap8/largest8/DMA, \`shapeData/mediaTexels=NULL\`, watchdog/panic and music underflow/recovery and SFX gaps. Report any perceptible touch regression from instrumentation.

## Remaining P1 gates (do not close #447 yet)

The new host fixture tests observer accumulation, cohorts, aborted turns and input token attribution, **not the actual active-sequence implementation with mocked 7–24 live/dead members**. The existing \`monster_active_sequence_budget_host.c\` tests only the budget predicate, not complete AI/RNG/oracle behavior. Need to add true owner oracle, paired state/RNG/topology fingerprints, committed-action latency probes for SELECT/PASS/other actions, complete direct UI-present counts / redraw reasons, and numeric thresholds after a real baseline. Only then consider P2–P4; no guessed gains and no premature parallelism.


## P1b — completed-turn frame attribution (candidate)

First CYD acquisition prompted a narrower follow-up: actual delivered buckets 0 / 1–3 / 4–7 / 8+ (IDs 0–3), independent of historical prefix. [PERFGAMEP1B] records cumulative compositor time within sequencer calls, between calls while a turn is open, and outside the sequencer turn. LCD time is a subset of frame time; nonFrameServiceUs subtracts measured compositor time from service wall time, **not pure AI CPU**. Pre-existing logs, audio pumps after frame measurement, transactions, preemption remain in residual. Aborted turns excluded from completed buckets. Final attack retaliation may outlive sequencer completion; outside is not synonymous with ambient. No direct UI present census, no visibility decision, no gameplay or budget change. Same normal env and scenario for next CYD capture. The true simulation oracle and finer AI/transaction timings remain pending.

## P1b CYD acquisition 24 Nov 2026 / P1c candidate

Capture platformio-device-monitor-261124-125316.log SHA256 8fe7675d00a1e6f2d2a00c93a451db34c9d5cb602aafd48888616ef4fe74d920, slot05 Sector 1. Eight completed turns at report; bucket2 four turns, seven delivered each, service 9187251 us, 34 composed frames 4354019 us, residual 4833232 us, LCD subset 1329800 us; outside 111 frames 12884903 us. Ten completed turns in full capture, eleventh incomplete. Zero music underflow reported, heap8 51868 largest8 36852 at end; no exit audit. Not an A/B: different checkpoint/RNG from P1a. Candidate P1c splits selected immediate attack probe and movement transaction including post-goal chain via disjoint clocks and frame deltas. No scheduling or rendering change. Cumulative phases include failed attempts, not exclusively completed turns; residual is not pure CPU. Same scenario, seek 16 completed turns, inspect PERFGAMEP1C. Existing historical restoration remains exact. Further planner/publisher split and full oracle pending.

## P1c CYD / P1d candidate

Capture platformio-device-monitor-261124-130200.log SHA256 455a031c7f2799b17c590150b1a1758df7702905fb1ee3b310b8da49bb98399f. Slot05 Sector1 restored, RNG differs from P1b. 24 completed turns, 151 delivered, zero aborted. Immediate probe 50288 us / 151, max436 us; movement+post-goals 47715482 us, 167 frames 19766013 us, residual 27949469 us, max1457565 us. Bucket2 20 turns, 43895693 us service, 17893256 us compositor; bucket3 one turn, 3869116 us service and 1631874 us compositor between services. Worst sequence wall7657996 us, gap3788880 us, 171 paused calls. Music underflows3477 recoveries2 maxSilentFrames1915 maxPublishGapMs571; SFXGEN DROP 5081 reader-caught-up, not audio PASS. Heap8 51756 largest36852, menu return successful. P1d adds four nested call scopes: first planner, first publisher, continuation planner, continuation publisher. P1C parent includes these; do not sum parent and child. Residual still wall time (not CPU); unassigned parent remainder includes post-goal attack, RNG guards and logs. No behavior changes, no audio fix yet. Hardware and CI pending. Full deterministic oracle remains pending.

## P1d CYD / P1e candidate

Capture platformio-device-monitor-261124-131034.log SHA256 c1b15041a9d1b38507783852c98b96a342d4b7887919ac21574e53b7ffee8cf6. Slot05 Sector1. 24-turn report: 170 delivered, zero aborts, zero paused calls. Movement parent 46101972 us; initial planner 17958182 us/170; continuation planner 5372022 us/38; initial publication 17501127 us including 15599194 us compositor; continuation publication 4487972 us including 3963855 us compositor. Planners 23330204 us (50.6% parent). Worst sequence wall3773407 us. Last music stream 92173 ms, zero underflows/recoveries, max publish gap550 ms, one ISR gap over90us, heap8 51588 largest36852. No exit audit. NPC issue #444 updated independently with sprite93 event64 no eligible witness. P1e adds nested goal-plan and cardinal-trace timings, each trace counted even when returning early. Trace scopes include readiness LOS outside goal plan where applicable; cannot subtract aggregate trace totals from goal totals without matching scope. No gameplay change, no rebase, no merge. CI/hardware and deterministic oracle pending.

## P1f: bounded directed-trace memoization shadow

P1e hardware report at 8 turns: 712 initial +290 continuation traces, 5034097 us trace wall time, 5046162 us aiGoalPlan wall time. Both implementations currently scan global line and sprite arrays for each tested tile. First reversible experiment: memoize only identical directed trace requests within one synchronous aiGoalPlan; no carry across goals, monsters, doors, or turns. Full key includes endpoints, attacker, mask and strict-special. Only 0/1 stored; negative outcomes stay reference. Capacity 36 per planner, fixed BSS, no heap, full fallback. Every trace still executes reference body; shadow compares cached and actual result, returns actual result unconditionally. P1F reports calls/hits/mismatches. This is NOT the tile index or a speedup yet. Zero mismatches + useful hit rate required before enabling fast path. Reference logs retained. Host fixture covers directed key, mask, attacker, strict, negative, capacity and scope reset; CI and hardware pending. No merge/rebase. P1 deterministic full-turn oracle remains open.

## P1f CYD acquisition / P1g fast candidate

Log platformio-device-monitor-261124-133621.log SHA256 5628a882db01117a68bff1b315b23d31e0c33a12dc12b232b6a850f73905231b. Slot05 Sector1, 32 complete turns, 203 delivered, 31 historical activations. First traces 3252, hits 904, mismatches 0; continuation 1416, hits 192, mismatches 0; total 4668/1096 (23.48%). Trace wall 23476763 us; movement parent 52686326 us, compositor 23909369 us. Music last stream 101907 ms, zero underflows/recoveries, max publish gap462ms; heap8 49612 largest32756; clean menu exit checkpoint unchanged. Boot free heap8 delta -1760 vs P1e. Different RNG/action path, not paired replay. P1g activates cached 0/1 results only within one synchronous aiGoalPlan and shares one bounded cache between initial/continuation planners (same loopTask, non-overlapping calls). Miss/negative/full fallback stays reference. DOOMRPG_PERF_TRACE_FAST=0 retains shadow comparator; default 1 is experimental fast path, not a mismatch oracle (hits no longer independently recomputed). No changes to RNG order or render cadence intended; full deterministic sequence oracle still pending. No rebase/merge; CI and hardware pending. Compare normalized trace wall/call and goal wall/call, heap/audio, rollback and same-turn ordering; verify shadow mode too before production promotion.


## P1g CYD capture / P1h spatial-sprite shadow (24 November 2026)

Capture `platformio-device-monitor-261124-134349.log`, SHA256 `16186ce683fd2151bc7990b5822c9b96d80199855bbda84932d4ae119c16dd0e`, P1g HEAD `81507479a83b3c468b512c2000bfaeffe15cf062` by flashing context, not a binary-embedded SHA. At cumulative **24 completed turns**, the first 3 delivered 0, the next 21 delivered 7 each: 147 member deliveries, 0 aborted, max wall 2,930,223 us; p50 upper bucket 2,048 ms, p95 upper bucket 4,096 ms, 12 combat-blocked taps (cumulative 24-turn snapshot). First planner 2,332 traces / 660 hits; continuation 976 / 148; total 3,308 / 808 = 24.43% effective cache hits. Traces measured 8,257,099 + 4,068,153 = 12,325,252 us, mean 3,726 us/call, compared with P1f 23,476,763 / 4,668 = 5,029 us/call (apparent -25.9% but NOT paired replay). Initial aiGoalPlan 8,289,245 / 147 = 56.4 ms/call, continuation 4,080,016 / 42 = 97.1 ms/call. Fast cache 0 mismatches is not independent equivalence evidence.

**Audio NOT PASS:** Sector 1 FINAL has 727 underruns, 2 recoveries, max 403 silent samples, max publish gap 474 ms; AudioIntent audit has 2 audibleSfxDropped and 2 sfxRejectedTrack, queueOverflow/consumerCursorGap 0. `RESIDENTRESET empty=1`, `SYSEXIT MENU-READY`, SAVE unchanged, no observed panic/WDT; heap8 in play 50,484 B, largest8 32,756 B. No causal attribution to memoization is possible without paired run. CI P1g run 45395686097 fails at SDL-F20 historical Git SHA because the P1 movement-probe instrumentation was not reversed before the pinned comparison; firmware compile never started.

P1h uses 64 4x4-tile sprite buckets, 512-sprite capacity, a shared ~1.2KiB BSS scratch index and **one fresh build per synchronous `aiGoalPlan()`**. All candidate hits recheck exact tile, attacker, mask, mutable link/order, strict special-plane behavior. Ascending sprite order is preserved; a failed build/capacity goes directly to the full original scan. `DOOMRPG_PERF_SPATIAL_FAST=0` default **shadow** compares indexed and full original answers and always returns original. Not an independently demonstrated speedup; do not enable fast until shadow, host, CI and CYD gates. P1h also restores SDL-F20/F26 tests' exact original hashes by strict reverse-only helpers, without changing their Git SHA targets. The separate existing trace memoization remains experimental-fast. The line scan optimization, deterministic full-sequencer oracle, and audio root cause remain pending.

## P1h CYD shadow PASS (bounded) / P1i fast candidate

Capture platformio-device-monitor-261124-143725.log SHA256 eda3ad33989716c1561642459903578c1a6f881cb5d2ec3bb78d635810e8cb9b, attributed to 68992a43335a589d001f30439c36d36fb8cae5bc by flashing context, not embedded SHA. Sector1 slot05 V11, 24 completed turns at last aggregate, 147 members, 0 aborted, 31 historical activations. Spatial shadow first 2890 + continuation 1470 = 4360 independent checks, zero mismatch. Trace timing 2357 + 1000 calls, 8496354 + 4331783 us (3821 us/call); cache 2356/652 and 1000/144 (3356 scoped calls, 796 hits; one timed call outside cache scope). First goal 9131421/147 us, continuation 4424699/42 us. Movement parent 35564021 us including composition 18144869 us. Max turn 2994393 us; p50/p95 upper buckets 2048/4096 ms; 9 blocked taps at last aggregate. Heap8 49308 B, largest8 32756 B; compared with P1g observed delta -1176 B, largest unchanged. Sector1 final zero underruns/recoveries/maxSilentFrames, max publish gap493ms, zero audibleSfxDropped/rejected/overflow/cursorGap. Clean menu return saveWrite=no checkpoint=unchanged, NULL invariants. Door open, subtype4 continuation and barrel deaths exercised; no exhaustive special-plane or deterministic replay proof.

P1i activates the already shadow-tested sprite index by default (DOOMRPG_PERF_SPATIAL_FAST=1); override 0 for independent shadow. No changes to the lookup algorithm, scope, line scans, renderer, RNG or scheduler. Added host rebuild/movement/unlink/relink and exhaustive bucket enumeration fixture. Fast counters count actual indexed queries, not independent mismatch checks. Keep reference fallback on failed build. CI and CYD pending. Preserve experimental base for comparable measurements; main advanced by one unrelated menu-theme commit since base. Full sequencer oracle and line index remain open.


## P1i CYD fast sprite lookup / P1j spatial-line shadow (24 November 2026)

P1i log `platformio-device-monitor-261124-222023.log` SHA256 `ead590c5955a1bd4ec71e2f8e5a914e1004169d72747bc569399bd45d3da16f3`, normal classic CYD, Sector 1 slot05 V11; firmware attributed by flashing context to `4e31c95e756a2d3f8b4491a013d7be1fa8ee6419` (no firmware SHA in Serial). 26 sequence COMPLETE lines, last cumulative PERF report at 24 completed turns: 128 delivered, 0 aborted; 31 historical activations, 6 combat-blocked taps, max turn wall 2,040,878us. Fast spatial-sprite checks 2,676 initial + 1,088 continuation = 3,764 indexed lookups; zero mismatches is NOT an independent comparison in fast mode. First traces 2,160 calls / 3,057,633us and continuation 726 / 1,235,939us = 2,886 traces, ~1,488us/trace; first goal 3,316,823us / 128 (25.91ms), continuation goal 1,306,157us / 35 (37.32ms); 604+84 shared memo hits. Movement parent 23,271,832us including 15,678,686us compositor; 351 composed/presented frames cumulative. Heap8 49,308B, largest8 32,756B. Sector 1 FINAL underruns=0 recoveries=0 maxPublishGapMs=454; audio audit 20 SFX played / 0 dropped / 0 rejected; clean RESIDENTRESET empty=1 and MENU-READY saveWrite=no checkpoint=unchanged; NULL invariants. Special-plane fail-closed and subtype10 unowned remain unchanged. P1h trace mean 3.82ms; apparent speedup is not paired or deterministic.

P1j **candidate, not hardware-validated**: add a 64-bucket, 512-line BSS index built from `EspMapRuntime_getLine` public projected geometry and each planner's existing `lineEntityTile` (including nudges). Descending original line-order preserved; every candidate rechecks mutable openness, projected texture, type/mask and exact tile. Initial planner's type0 source-axis exception retains separate original query. Every failed build falls back to global scan. Default `DOOMRPG_PERF_LINE_FAST=0` computes the independent original reference, compares indexed and returns original; no live collision rule changes. Rebuild each synchronous goal, invalidate on return, no heap per lookup. New `PERFGAMEP1J` reports builds/failed builds and first block/source/continuation mismatch. Do not turn fast on until host, double CI, and real CYD shadow demonstrate zero mismatches across moving doors, subtype4 and special cases. Actual active sequencer deterministic oracle is still open under #447; this shadow validates lookup only.


### P1j active-sequencer executable owner oracle (host candidate)

Added a real-C executable of `esp_native_gameplay_monster_active_sequence.c` using deterministic mocked external monster/AI owners, not a copy of the ordinal loop. Scenarios with 7 and 24 historical members cover per-member order, dead and subtype10 skips, one-probe attack pause/restart, per-move simulated RNG and topology fingerprint, failed-move rollback, activation after turn snapshot, and a fail-closed ordered-read error preserving the committed prefix. This tests the **real sequencer orchestration** but does NOT prove actual AI, world collision, rendering, death effects, hardware RNG equality or full end-to-end replay. Those require a paired in-engine state/RNG/topology oracle under #447. CI not yet verified at authoring time.


## P1k fast line candidate (24 November 2026)

P1j hardware capture platformio-device-monitor-261124-225135.log: three independent shadow query families exercised, zero mismatches and zero failed builds at the reported aggregates. Both P1j CI runs 45491913261 and 45491895481 succeeded. SHA attributed by flashing context, not embedded Serial. P1k enables DOOMRPG_PERF_LINE_FAST=1 by default, retains override 0 for independent shadow, and prevalidates every public open-state read during the existing per-plan build, including off-bucket indices. Any failure disables the whole index and uses the original scan. No new persistent allocation, no scheduler or render changes. The scope remains synchronous and must not mutate line owners. Host fixture now checks actual projected bucket membership after rebuild and injects an off-bucket open-state failure. Fast counters are indexed lookups, not independent comparisons. Hardware and candidate CI pending; no merge or rebase.



---

<a id="record-5141cad1923f60a3"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P2A_PENDING_CYD.md:1`

# PERF-GAME-P2a / #454 — BSP move classification shadow

Base 69c70eb98bc12b830e5239df1edc2a7f73a42263, classic CYD. Shared publisher covers first and continuation goals. Observe source and destination using the same settled BSP visibility already built inside the actual dynamic-door renderer. No second BSP walk (two leaf queries only), no extra framebuffer or heap; no change to simulation, rendering or rollback. Multiple settled frames, failed render and invalid leaves are unknown. Counts are render attempts, not committed moves. RejectedBoth is only an upper bound for possible elimination, not permission: automap, activation, effects, door animation and swept visibility still require proof. Serial every 16 attempts [PERFGAMEP2A]. Existing moving-sprite production C oracle extended to check explicit old coordinates. CI and CYD pending. P1k was merged with user approval; end-to-end replay #447 remains open.

## P2a material shadow / P2b candidate

P2a hardware shadow: 160 classified attempts, 149 both rejected, 10 both visible, 1 source only, no unknown. The measured opportunity is not an actual skip rate. Existing CI failed at frozen historical F24 hash before firmware compilation; exact P2 inverse retains all historical SHA expectations.

P2b activates one-shot reuse ONLY on a synchronous synthetic three-goal continuation. First goals and cross-leaf moves always render. A successful full frame seeds its 128-byte BSP leaf mask; exact prior destination, same rejected leaf and cardinal segment required. Prior witness consumed even on fallback; no chained reuse. Quiet owner checks before and after full composition (door, move events, UI, attack, pain, hit, gib, pickup, indicator, asset lease), no transient or visible damage tint. Existing ambient due scheduler remains authoritative, with additional 250ms max age. This deliberately coalesces incidental ambient redraws within the existing cadence, NOT exact time-dependent pixel replay. No synthetic presentation stats; position/topology/RNG verification and rollback remain common; audio pump retained. Flag DOOMRPG_PERF_MOVE_REUSE=0 is shadow fallback. Host C oracle for both modes added; full CI and CYD pending. Monitor [PERFGAMEP2B] REUSE and cumulative fallback counters; actual skip rate may be much smaller than P2a, zero is possible. PR remains draft.

## P2b CYD witness / P2c candidate (25 November 2026)

P2b code a8b8df0c4cb50b710684fb17b683ab1fd55eb956, attribution by flashing context, CI push/PR success 45704560634 / 45704570205. Capture platformio-device-monitor-261125-222939.log SHA256 5ff262935173883e7da8daf66c41db9e12432d2b16bfc22297c02a52f73ec377. Last P2 cumulative: 144 full renders, 129 both rejected, 15 both visible, 0 unknown; 30 continuation attempts, 3 actual skips, 24 quiet fallback, 3 witness fallback, no leaf/age fallback. Last P1 aggregate 24 turns, 99 delivered, zero aborted; movement phase 11866348/15595241 us frame time, 105 frames; continuation publisher 22 calls / 19 frames. Audio 25 played, 0 rejected/dropped/underruns/recovery; max gap 447 ms, clean menu, checkpoint unchanged, NULL invariants. No matched end-to-end speed claim. Activation: 21 historical activated and 21 dead at restore; 13 initial turns zero delivered, rotation activates ten with source=bsp-render-visible before first reuse. Desktop Render_renderSpriteObject calls Game_activate: render-driven initial activation is intentional reference behavior; do not change gameplay for performance.

P2c: preserve all quiet/ambient/leaf admission conditions; add individual blocker counters (multiple blockers can count on one continuation), and allow second reuse only after first transaction commits and owner remains quiet. Witness deadline remains the initial 250ms, never refreshed by a skip, max two skips, first goal full render, rollback invalidation. Full render witness now finalized after position/topology/RNG postchecks. Host fast/shadow tests cover chaining, no commit, rollback, busy owner, original deadline. Historical inverse remains strict. This is a bounded continuation optimization, not first-goal reuse across cooperative service boundaries. CI and CYD pending.

## P2c CYD / P2d phase-aware wall indicator (25 November 2026)

Capture platformio-device-monitor-261125-223926.log 177514 B, SHA256 29de7a7f53b0c4212fb935e7122451b268ed07233f30506ce1384f0b6c9c6d6a, code 6a6a5c818cf5f069b71ead8c84c3f16130b6a9bd attribution by context. Last periodic P2 report: 80 full renders, 77 both rejected, 3 both admitted, 0 unknown; 18 continuations, 5 skips, 12 quiet rejects, 1 leaf reject, zero witness/age rejects. Two chained skips (sprite83 goals 2/3 and 3/3), all commits logged. Blocker counts indicator12/ambient11, all others0. Last P1 cumulative 16 turns/47 delivered, movement 4972000/7209161 us frame time, 10 continuation publisher calls/5 frames. Audio zero underruns/recoveries/drops/rejects, 11 played, max publish gap503ms (one >500ms), heap8 47884 steady, clean menu checkpoint unchanged. P2c double CI failed F26 historical inverse ambiguous topology anchor; fix anchors with exact adjacent position lookup and independently reverse against P2b source without replacing historical SHA.

P2d retains all P2c barriers except unconditional indicator visibility. A visible red/green wall indicator is static within the actual original wall-clock phase; reuse checks EspNativeFirstFrame_indicatorDue(nowMs) and the existing combined ambientDue(nowMs), never resets either scheduler or extends the original 250ms lease. No change to animation cadence or first-goal rules. Host fixture tests phase-equal green, phase-change green and doubled red breath; existing real C lease tests both modes. Indicator and ambient counts may overlap by design; this is not an attempt to bypass actual due animations. Expect modest extra admission, possibly zero on a phase-heavy route. CI and CYD pending. Activation parity follow-up recorded in #442 (comment 7175453313), not changed here.

## P2d CYD / P2e first-goal predictive shadow (25 November 2026)

Capture platformio-device-monitor-261125-225619.log, 209913 bytes, SHA256 fcde36d6c048a088d1cdfb252c9a3a43a77b61e6ec156d0aefc316bb571f744f. P2d HEAD 484f4186e1685857b63880e74b1f5786d1a4199c by flashing context; CI 45707039197 and 45707029184 success. Last P2 summary 144 full renders, 140 both rejected, 4 both visible, 0 unknown; 32 continuations, 7 skips, 2 chained, 23 quiet fallback, 2 leaf fallback. Indicator and ambient 23 each, door2 feedback4 pickup2 (overlap). Last P1 16 turns/89 delivered zero aborted; 96 movement frames (80 first,16 continuation), 9999674/13765853 us frame share. 22 COMPLETE lines total. Actual barrel chain, enemy death/drop and triple attack observed. Audio 21 played/0 rejected/dropped/underruns/recoveries, maxPublishGap424ms; checkpoint unchanged clean menu, NULL invariants. Heap8 47884 before combat, 47804 after combat; do not conflate different live owners. No matched benchmark.

P2e: keep P2d actual continuation behavior unchanged. Before each first publisher render, predict using previous movement witness (valid, under 250ms, quiet, matching arena/pose/line/texture context, same rejected BSP leaf). Always execute the original full first render. Compare prediction with actual BSP admission, full-frame FNV before/after and activation/automap changes plus post-owner quiet. FNV is a diagnostic, not proof of byte equality; geometry context fingerprints are not a permission to skip across service boundaries. Log PERFGAMEP2E every 16 first attempts, no new framebuffer/heap allocation, no first skips. Tests verify shadow can predict without enabling first skip, mismatching pose, blocker, leaf, age and invalidation. CI/CYD pending.

## P2e CYD / P2f absolute-phase lease and compositor invalidation (25 November 2026)

Capture platformio-device-monitor-261125-230621.log, 167626 bytes, SHA256 8239b388cb1f841bd2a3b8fe6831b6c7149b3e8f034da0f915a209a809df88e5; contextual P2e HEAD 323feac1bed15033e8242189950d1e6b357cacb5; CI 45709428422/45709418257 green. Last P2e report 64 first attempts, 22 predicted/22 confirmed/0 disagreed, 8 changed framebuffer FNV, 14 unchanged, 0 side effects/quiet-after failures. 56 first moves rejected at actual endpoints, 25 equal full-frame FNV. P2b last 20 continuations/10 skips/4 chained; P2a 80 full/72 rejected/8 visible/0 unknown. P1 16 turns/91 deliveries/0 aborted, 91 movement frames (79 first,12 continuation), 9688949/13618471 us frame share. Audio stream no underflow/recovery; gameplay heap8 47788 then 47708 after combat. Capture ends in live gameplay, no exit/audio-final audit claimed. No deterministic A/B.

P2f corrects a real lease gap: ambientDue is an elapsed redraw scheduler, not a phase-equality proof. For each admitted billboard draw (even near/clip-culled, CROSS and glow), record earliest next absolute animation boundary from the same original stagger/cadence; fixed sprites do not arm it. Both continuation fast admission and first shadow reject at/after that boundary, preserve existing blockers and 250ms maximum, never renew the phase window on a skip. Any unrelated renderComposed call (including previews or unpublished compositions) invalidates the previous movement witness; preview inside an armed move marks unsafe. First shadow remains non-skipping: cooperative service and non-compositor mutations still require proof. New PERFGAMEP2F reports extra phase rejections, predicted first candidates crossing a prior phase deadline by actual sprite sample, correlated changed FNV and unrelated-frame invalidations. This does not change the actual ambient scheduler or animation cadence. Host fixture tests staggered fire, rapid monster, earliest deadline, fixed sprites, invalidation. No new heap or pixel copy. Historical wiring inverses exact against prior files; CI and CYD pending. Main advanced independently, retain PR branch without rebase for isolated comparison.

## P2f CYD / P2g packed sprite mask hot path (25 November 2026)

P2f capture platformio-device-monitor-261125-231123.log, 211905 bytes, SHA256 6921c5abc71c96a069abb393e2bbd523e7181c7f8a4f5a01dd62697d9bdc3702, contextual firmware 29e174154cdeb6405218d0c56c80f781e49f0792. Last P2a 112 renders, 98 rejected both, 2 source-only, 1 dest-only, 11 both visible, 0 unknown. P2b 26 continuation attempts, 2 skips, no chain. P2e 80 first attempts, 2 predictions/2 confirmed/2 unchanged/0 changed/0 side effects; 68 rejected current, 30 equal FNV. P2f 32 first-phase rejects, 4 continuation-phase rejects, 11 unrelated-frame invalidations. P1 at 16 turns 73 delivered, 0 aborted; 80 movement frames, 9196869/12440210 us frame/wall (73.9%). Audio final Sector1 0 underruns/recovery/maxSilentFrames, maxPublishGap424ms, 26 played/0 rejected/dropped/overflow/cursorGap; clean reset and menu with unchanged checkpoint. Startup gameplay heap8 47756, 47676 after combat; no PSRAM, NULL invariants. P2f safety gates retained; actual skip opportunity now sparse, no first-goal skip authorized.

P2g optimizes real required frames, not their scheduling: exact LSB-first packed mask byte popcount instead of per-row bit count for frame prefix construction; full homogeneous byte skip in transparent/opaque span traversal with identical texel cursor, run endpoints, clipping, blending, activation, error guards, PAK reads and stats semantics. Last partial byte ignores padding. No additional framebuffer, heap or map cache. Host exhaustive 16-bit patterns at all heights and starting offsets plus 64-row random/repeated-byte corpus compares against original bit loops. CI step and exact reverse historical wiring included. Hardware compare spriteUs and movement-frame wall time, no matched-run gain claimed. P2f CI still running at preparation; P2g CI/CYD pending. Main remains untouched.

## P2g CYD / P2h bounded normal opaque span (25 November 2026)

Capture platformio-device-monitor-261125-231958.log, 264913 bytes, SHA256 e181fb1eacb9f13ac7ed98422eef64e913e06c684ce3ce9fa8d98bb3787b18e9; contextual P2g HEAD 299862ccdc0ed9200333c9460fb8960312132ba2. P2a last 128 full renders, 116 rejected both, 12 both visible, 0 unknown. P2b 28 attempts/1 skip; P2e 96 first attempts/2 predicted/2 confirmed/2 unchanged, zero mismatches or side effects; P2f 32 first and 3 continuation phase rejects, 12 unrelated invalidations. P1 at 16 turns/81 deliveries/0 aborted, movement 80 calls/86 frames, 9428677/12575053 us frame share (75.0%). Same initial 208-read fire preview scene spriteUs median 43566.5 us over 18 samples vs roughly 49ms in P2f; not a deterministic A/B. Same initial load frame hashes recur and no render DIAG/crash observed. Gameplay heap8 47756 at start, 47716 after first combat; final Sector1 28 SFX played/0 rejected/dropped, no underruns/recoveries, maxPublishGap430ms; clean resident reset and unchanged checkpoint. CI P2g runs 45711638086/45711628552 failed at FIRE-VIS extracted C fixture (missing new helper header); P2h repairs this include, does not weaken tests.

P2h keeps the exact previous span loop for additive/glow and invalid resources. For a positive-length normal non-glow span, a single 64-bit endpoint bound proves every packed texel index valid; then a 32-bit cursor removes per-pixel 64-bit arithmetic, per-pixel mode/bounds branches and counter updates. No new heap or retained data. The previous actual C body is reconstructed in the FIRE-VIS fixture and compared for exact full framebuffer, return status and stats across 4096 deterministic masks/clip/depth/mode/invalid-size cases. Historical inverse checked against P2g source. Existing P2g mask oracle unchanged. CI and CYD pending; no main merge/rebase.

## P2h CYD / P2i constant-depth and additive spans (25 November 2026)

Capture platformio-device-monitor-261125-232825.log, 196515 bytes, SHA256 5f5d399f030bcbc1bd8cecb4d0e6841d54e58260585f9af4b44ab6e62bc8680c; contextual firmware ac895809bde4f0bf9e64ba14ba66c2888db7beef. Both CI runs 45713024537/45713009180 successful. Same 208 logical sprite read fire-preview cohort: 14 samples, median spriteUs=42001 (39853..44005), versus P2g 43566.5, about 3.6% lower; not deterministic A/B. At 16 turns 99 delivered/0 aborted; movement calls99 frames106 11605616/15757880 us (73.65%). Last P2a128 full/108 rejected/1 dest-only/19 both-visible/0 unknown; P2b26 continuations/2 skips; P2e96 first/5 confirmed/5 unchanged/0 mismatches/0 side effects; P2f39 first-phase rejects/6 continuation-phase rejects/2 phase crossings with zero changed FNV/12 unrelated invalidations. Gameplay heap8=47756; final audio 14 played/0 rejected/dropped/overflows, no underruns/recoveries, maxPublishGap428ms. Resident reset empty and unchanged checkpoint. No visual regression inferred from log; not exhaustive pixel proof on hardware.

P2i retains all P2f safety gates and P2h fallback. Exact dSide==0 recurrence allows a single scale division for a nonempty constant-depth billboard; nonconstant depths retain original calculation. Occluded columns avoid unused fixed multiply but advance both original recurrences. For valid mode-7 spans reuse the bounded 32-bit cursor proof, preserve the approximate RGB565 saturation and glow/base accounting; malformed ranges retain original partial-failure loop. No new heap or cache. Extend extracted real C raster oracle to 4096 deterministic multi-column cases, both constant and varying depth, mixed occlusion, clipping, normal/add/glow, truncated resources, comparing exact pixels, status and counters to P2h and original loop. Historical inverse checked against P2h source. CI and CYD pending. No merge/rebase.

## P2i CYD / P2j sampled sprite cost breakdown (25 November 2026)

Capture platformio-device-monitor-261125-234811.log, 183031 bytes, SHA256 7bfeb3c38833b1f7f24a54dc55aa55e08576ffec30fc66d2a24ce91fc43bcbe9; contextual P2i firmware f3d2df9e5201c167df1a762bc8507b13126caf5b (not embedded in Serial). CI 45714216494/45714206761 success. Same 208-read preview fire cohort 11 samples median 41586 us (39800..43416), vs P2h 42001 us, only ~1% lower, uncontrolled comparison. P1 at 16 turns 99 deliveries/0 aborted, 108 movement frames 11001802/14959721 us (73.5%); 18 COMPLETE lines total. Last P2a112 full/105 rejected both/1 source-only/6 both visible/0 unknown. P2b24 attempts/1 skip. P2e96 first/6 predicted/6 confirmed/5 unchanged/1 changed FNV/0 side effects; P2f38 first-phase rejects/6 continuation-phase rejects, one first prediction crossed phase during rendering with changed FNV, 12 unrelated invalidations. Do not authorize first skip. Heap8=47756 before dialog, 46608 after 1132B lazy dialog-chain owner plus allocator overhead. Sector1 music 0 underruns/recoveries maxPublishGap435ms. **One ambient SFX lost during event27 dialogue PAK ownership**: SFXGEN DROP 5108 reader-caught-up mixed=19045/23814 immediately after DIALOG CLOSE/RESUME; final audit audibleSfxDropped=1, sfxPlayedTrack=13, sfxRejectedTrack=1, no overflow/cursor gap. Not proof of P2i causality; separate audio owner work, no audio changes here. Resident reset empty, menu checkpoint unchanged, NULL invariants.

P2j changes measurement only: one in 16 sprite render attempts after successful workspace allocation, aggregate one line for successful samples; normal esp32-cyd enabled, compile-time DOOMRPG_PERF_SPRITE_SAMPLE=0 disables. Measure visibility (including setup/lease observation), admission/order/automap, sources open/init, draw, tail validation/cleanup; accumulate successful readRange time/calls, map-parent loadFrame time/calls, and map-parent spans time/calls including CROSS/glow. readUs overlaps other buckets and mapLoadUs includes reads; do not sum overlapping measurements. Drops/transient raster time included in draw but not mapSpanUs/mapLoadUs. No per-pixel timing, extra reads, changed gameplay, frame copies, dynamic allocations or scheduling change. Small static counter owner and sampled timer/Serial overhead acknowledged; no speedup claimed. Restore historical oracle by exact inverse, original FIRE-VIS fixture unchanged outside ARDUINO guard. CI/CYD pending. Retain branch without rebase or merge. Next decision based on measured data; no further speculative raster micro-optimization.

## P2j CYD / P2k sorted owner lookups (26 November 2026)

Capture platformio-device-monitor-261126-090324.log, 206440 bytes, SHA256 4c637eb896479b3b83133e0e4c773bed89f4d4ed27993d35256c8300e67401fb; contextual firmware b578962d61668238e66ad569371a44a5fc2454ed. CI 45716795890/45716785978 SUCCESS. Twenty P2j samples ordinal16..320: medians visibility 717.5us, order 8831us, sources 190us, draw 8095us, reads 3073.5us, mapLoad 4308.5us, mapSpan 1178.5us. Nonadditive medians; mapLoad includes reads, order includes automap, sampled logging/timer overhead. Sample96 30 loads/14 span calls, 23434us mapLoad vs 2306us mapSpan; load avoidance must retain resource validation and ambient witnesses. Last P2a144 full/129 rejected both/2 source-only/1 dest-only/12 both visible/0 unknown; P2b30 attempts/1 skip; P2e112 first/4 confirmed/4 unchanged/0 pixelChanged/0 sideEffects; P2f32 first-phase rejects/9 continuation rejects/3 crossings with unchanged FNV/15 unrelated invalidations. At 16 turns 90 deliveries/0 aborted, movement102 frames 11736147/15399826us (76.2%); 12 combat-input-block lines total. Heap8 47724 initially, 47684 after combat. Final audio 20 played, zero rejected/dropped/overflow/consumer gap, no music underruns/recovery, maxPublishGap424ms. Clean menu checkpoint unchanged; prior audio fault not reproduced in this capture.

P2k targets admission/projection: projectionRecordIndex and position findMutable now binary-search existing sorted record arrays (no new owner, RAM, serialization or change in ordinals). MonsterState construction scans ascending map indices; restored records validated strictly increasing; MonsterPosition construction copies sorted identities and validated restore mirrors those identities. Existing MonsterState_findMutable already uses binary search. Retain checked map access, projected BSP traversal, activation/automap order, exact rollback and shadow guards. New extracted actual C host fixture compares both functions against linear reference over every uint16 key for every count 0..100 and checks invalid/null views and upper bound. Exact historical inverse recorded. CI and CYD pending; no local build claimed. No rebase or merge, no HUD indicator yet (separate owner needed; not part of performance comparison).

## P2k CYD / P2l same-render rejected sprite memo (26 November 2026)

Capture platformio-device-monitor-261126-091124.log, 230149 bytes, SHA256 054f69e1d69e0f9c85dbc451bf92f703cec3494e143f2ba70b91a88c501a8af4; contextual P2k eed9943f34490ef4fe1d0af96deaee42e95b72e3. Both CI 45780760146/45780752389 SUCCESS. P2j 23 samples median order=8124us vs 8831us previous capture (~8% lower, different poses); settled 12 samples median8456us, preview 11 median6559us. 16-turn P1 99 delivered, 0 aborted, 108 movement frames 13104829/17276908us (75.9%), wallMax2212546us, five blocked input taps by cumulative P1 at turn16. Last P2a176 renders/154 both rejected/1 source-only/1 dest-only/20 both visible/0 unknown; P2b36 attempts/1 skip; P2e144 first/3 candidates/3 confirmed/3 unchanged; P2f43 first and 7 continuation phase rejects. Turn8 player (1184,736) angle0, no sprite pixels and identical full hashes on multiple consecutive movement frames ~91ms; supports invisible-work complaint, not proof distance itself increases pathfinding cost. 23 completed turns; Sector1 audio 21 played/0 rejected/dropped/underruns, maxPublishGap427ms, clean menu checkpoint unchanged. Heap8 47724 initial. No deterministic A/B.

P2l memoizes only successfully resolved negative BSP sprite queries during buildOrder; 128 bytes in existing per-render workspace, zero new persistent or separate allocation. Automap second pass skips only these indices; keeps all positive and hidden/unqueried queries in original order, including activation wrapper and invalid-leaf failure. Original public API remains fallback; oversized maps, drop/transient frames and previews do not reuse. No first-goal skip, no altered activation, world or animation behavior. New sampled PERFGAMEP2L count; compare settled orderUs against P2k. Extracted C oracle checks reveal bytes, activation order, invalid leaf, and oversized fallback. Historical inverses checked exact. CI/CYD pending. No merge/rebase, HUD indicator remains separate.

## P2l CYD / P2m projected-coordinate BSP leaf cache (26 November 2026)

Capture platformio-device-monitor-261126-122647.log, 183610 bytes, 1266 lines, SHA256 e9a8e90a18091c01a159a5128a4639dfb1f3ad209ea97579ce60f0ec188afd87; contextual P2l 25a6f1c4cf354e888c1163b6e2535b9195ea5e9c. Eleven settled P2L samples 195..226 reused negative queries (median222/278). P2J median settled order4316us (P2k8456us, -49% observational), preview4068us (3 samples, different poses), no deterministic A/B. 17 turns completed; latest P1 16 turns/94 delivered/0 aborted, movement 98 frames 10541431/14301180us (73.7%), wallMax6463519us includes triple-attack pause in turn7, 11 combatBlocked. P2a96 full/79 both rejected/17 both visible/0 unknown; P2b18 attempts/2 skips; P2e80 first/4 predicted/4 checked/4 confirmed/4 unchanged/0 sideEffects or disagreement; P2f22 first and 3 continuation phase rejects, four phase crossings with no changed FNV. Heap8 47724 initial, 47684 post-combat, largest29684. Audio 18 played, no rejects/drops/underruns/recovery, maxPublishGap427ms, clean menu checkpoint unchanged. P2l both CI runs failed at new host fixture due to static function conflicting with public header; corrected in P2m (no runtime change to P2l).

P2m adds a 64-slot exact effective-coordinate -> immutable BSP leaf cache for projected sprite queries. Still fetches current overlay sprite on every lookup; visual coordinate transform remains authoritative. Cache key includes exact x/y (not tile or truncated offsets), arena pointer/FNV and node count, checked range; collisions use original traversal, negative/out-of-range coordinates and invalid map use checked fallback, never cache failures. 384B slots plus map identity and counters (~404B BSS on CYD), no heap, no change to activation/reveal/geometry or gameplay order. New PERFGAMEP2M cumulative hit/miss sample every1024 queries; existing moving-sprite real-C host regression now exercises actual cache, stale-spawn mutant, coordinate offset, collision parity and map identity. Historical inverse checked byte-for-byte for P2m. First-goal skip remains shadow-only; no merge or rebase. CI and CYD pending, no local build claimed.

## P2m CYD / P2n retain P2l, retire unproven coordinate cache (26 November 2026)

Capture platformio-device-monitor-261126-124005.log, 185930 bytes, 1277 lines, SHA256 87bc9e2123dbad2e240702106ebc5bf37bbf37501c24ca8562fa78abd9728d08; contextual P2m 98ef42413f819d408c631b314cc2d026db95462b. 8192 sampled coordinate queries / 4782 hits (58.37%); 400B actual static heap reduction vs P2l, 47324 heap8 and largest32756 stable during play. P2J 10 non-preview median order5311us vs P2l4316us; preview6 median4526us. No demonstrated speed gain; observational routes and RNG differ, synchronous diagnostic printing may perturb sampled frames. 18 completed turns; last P1 16 turns/99 delivered/0 paused/0 aborted, 105 movement frames 9886496/13680046us (72.27%), wallMax1957605us; 11 total combat-input-block lines. Last P2a112 full/109 both rejected/3 both visible/0 unknown; P2b24 continuations/4 skips; P2e96 first/9 confirmed/9 unchanged/0 mismatch, pixel changes or side effects; P2f35 first and 11 continuation phase rejects/5 phase crossings without changed FNV/12 unrelated frames. Turn7 seq27..36 same full a3c968b5, unchanged viewport/HUD/world. Sector1 audio13 played/0 rejected/dropped/underruns/recovery, maxPublishGap427ms; menu clean checkpoint unchanged. Both CI failed at historical drop catalog preflight raw-brace extractor (P2l conditional branches each open an if brace). P2l host declaration correction passed. P2n fixes duplicate opening braces without weakening the old test.

P2n removes P2m runtime cache and restores moving-BSP host fixture from P2l, recovering 400B observed static RAM; no stale-spawn cache allowed. Keeps P2l negative memo. Automap line pass scans visible-minus-revealed bytes through checked read-only owner view, only calls existing setters for actual new reveals in ascending order; mismatched view uses original checked reads. Full negative memo bytes skip eight redundant queries at a time, trailing bits bounded, positives/unknown still execute activation wrapper. No new allocation, no changes to turn ordering, RNG, save or renderer/presentation. Host fixture extends exact reveal/order parity, known-negative full/partial bytes, already revealed lines, owner metadata fallback. Historical P2n inverses verified against P2l baseline; drop extractor brace check performed, no local firmware build claimed. CI/CYD pending. No rebase or merge. Main observed 7659ee3a355952b00c710bfcba3f5adae0c30aad; branch remains experimental for comparison. Future high-impact target is reducing whole renders without dropping animation or activation side effects; first-goal skip remains shadow only.


## P2n CYD verdict / CI fixture repair (26 November 2026)

Capture platformio-device-monitor-261126-141401.log, 208503 bytes, 1417 splitlines, SHA256 442bb1d589d6e1393b6fb2d8c35f808e6e5c263880e53d94a3f0a6e77599c367; contextual P2n firmware 26cc358640c530deabc0c853b8ec389e505dcc50 (no embedded SHA). 21 COMPLETE turns; last P1 16 turns/99 delivered/0 aborted, wallMax2516111us, movement 110 frames 12710666/17156421us (74.09%); 11 combat-input-block lines total. P2a last 144 renders/126 both rejected/1 source-only/17 both-visible/0 unknown; P2b 30 continuation attempts/1 skip; P2e 112 first/6 predicted/6 confirmed/5 unchanged/1 changed FNV/0 side effects/disagreement; P2f 32 first and 5 continuation phase rejects, 3 phase crossings with 1 changed FNV, 14 unrelated invalidations. First-goal skip NOT authorized. P2J 12 settled median order4829.5us (P2l4316, P2m5311), 6 preview median3814.5us; uncontrolled route, no speedup guarantee. No P2M samples, heap8=47724 largest32756 throughout normal gameplay, +400B vs P2m. Sector1 audio14 played, zero rejected/dropped/overflow/cursor gap, no underruns/recovery, maxPublishGap429ms. Clean resident reset/menu, checkpoint unchanged; NULL invariants. Legacy V11 human gap and subtype10/special-plane deferrals remain preexisting. Hardware witness bounded; CI NOT green: PR run 45813268602 failed compiling P2l automap host fixture after inclusion of real automap header transitively imports EspMapRuntimeView; duplicate mock type and static linkage conflict. Repair fixture to use real runtime type, designated fields and external linkage; no firmware source changes in this repair, old historical oracles unchanged. No merge/rebase.

## P2o — semantic vs visual publication shadow (26 November 2026)

Separate same rejected-leaf prediction from indicator/ambient due flags for measurement only. Preserve existing P2e/F and continuation guards, full first-goal renderer, transactional rollback. New P2O checks prior/current automap FNV, activation count and player FNV, prior settled frame FNV vs actual next frame-before FNV, actual BSP classification, output FNV and observed post-render owner effects/quietness. Phase-due and static subsets separate. actualNoop counts current rejected full renders with equal FNV and no observed automap/activation/player effect; semanticSame is the subset with bounded prior geometric/owner witness, actual framebuffer continuity, quietness and equality. actualNoopUs/semanticNoopUs are observed composition+present time, NOT measured savings. FNV equality is diagnostic, not pixel proof. No first-goal skip; prior witness invalidates with existing visibility owner. No new heap/cache/framebuffer, bounded static counters/witness (RAM cost to measure), extra player fingerprint and candidate leaf checks. Host fixture tests phase-only case, owner mismatch, continuity drift, changed frame, side effect, changed player, hard blocker and invalidation. Exact publisher inverse verified against parent. CI/CYD pending, no local firmware build claimed, no merge/rebase. Legacy Render_renderSpriteObject calls Game_activate before clip; Game_monsterAI iterates active-list order, both retained. Next target is an explicit semantic publication boundary with independently scheduled due animation; do not bypass compositor until owner proof is complete.


## P2o CYD / P2p phase-independent near-cull witness (26 November 2026)

Capture platformio-device-monitor-261126-190235.log, 215396 bytes, 1461 splitlines, SHA256 a3999b79e89a55b1f0400a3122378e268109ee6e769ac6a2e58a73654ff4b205; contextual P2o ab483fb95d08360bdda05a178750535e4998b4ea (no embedded SHA), push/PR CI 45828279303/45828288039 SUCCESS. 21 COMPLETE turns, last P1 16 turns/83 delivered/0 aborted, wallMax5875000us includes triple-attack waits, movement 85 frames 9499265/12817150us (74.11%). P2a128 renders/109 rejected both/2 source only/17 both visible/0 unknown. P2b last report26 continuation/3 skips. P2e96 first/4 confirmed/4 unchanged, zero disagreement/effects/changed; P2f42 first and 9 continuation phase rejects. P2o96 first/51 semantic/47 phase due/0 static; 30 same (26 due), 21 changed; zero ownerMismatch, continuityMismatch, notRejected, effectsOrBusy or invalidated. 46 current noops/4156416us, semantic subset2704109us, NOT measured savings. Median settled order4392.5us, uncontrolled comparison. Heap8 initial47628 (-96B vs P2n), post-combat47588, largest29684. Sector1 26 SFX played, zero reject/drop/overflow/gap, 3 handoff discards, zero music underruns/recovery, maxPublishGap425ms. Clean exit, unchanged checkpoint, NULL invariants. User did not deliberately run prolonged facing-away cohort; log includes cardinal rotations and multiple poses, no controlled matched route. Functional witness bounded, first-goal skip still not authorized.

P2p moves only the conservative phase-note boundary for non-oriented billboards past the existing center-depth rejection (center coordinates/transform and constant offset are independent of frame bounds/animation). Retain resource load/validation and actual raster, all oriented, clip, mask and potentially-visible deadlines; no change to ambient scheduler or timing. Only continuation reuse may benefit, all other guards remain. New raster-subset deadline diagnoses whether a phase crossed among previously rasterized sprites at the real next sample, vs only potentially visible, or neither; counts are not causal proof (indicator/other visual changes may contribute, culled frame bounds can change). Near-cull count is eligible billboard draw attempts, not unique sprites. Full first render retained, no new heap/framebuffer, static diagnostic words only. Real C host fixture tests excluded near-cull, concurrent other deadline, raster deadline and invalid sample; exact sprite renderer inverse verified against P2o. CI/CYD pending, no local firmware build claimed. No merge/rebase.


## P2p CYD verdict / P2q early billboard decode rejection (26 November 2026)

Capture platformio-device-monitor-261126-191200.log, 225395 bytes, 1536 splitlines, SHA256 e17656ec68a060d7ca45ab886742290b6f617203105a6810bebfe76e027023fd; contextual firmware 04805ba88f3f5c85124e8c006852a75da0b120d8 (no embedded SHA), CI push 45873432237 and PR 45873441431 both SUCCESS. 22 COMPLETE turns; last P1 16 turns/98 delivered/0 aborted, movement 111 frames 12232722/16661565us (73.42%), wallMax6529308us includes attack holds, 18 combat-input-block lines across full log. P2a144 renders/118 both rejected/26 both visible/0 unknown; P2b34 continuations/4 skips; P2e112 first/3 confirmed/3 unchanged, no disagreement or effects; P2f44 first/13 continuation phase rejects. P2o112 first/58 semantic/55 due/1 static; 41 same (38 due), 17 changed, zero owner/continuity/classification/effect/invalidated counters. 63 actualNoop/5921511us; semantic subset3890247us, observed work not savings. P2p61 eligible near-cull draw attempts; rasterCrossSame/Changed35/10, potentialOnlySame/Changed3/5, noCrossSame/Changed3/2, sampleUnknown0. Thus even absence of sprite phase crossings does not guarantee pixel equivalence; first-goal skipping not authorized. 14 settled P2j samples median order8178us, not matched route. Heap8 initial47580 (-48 vs P2o), later47500, largest29684..32756. Sector1 audio24 played no rejected/dropped/overflow/cursor gap, 3 handoff discards, zero underruns/recoveries, maxPublishGap504ms (1 gap over500ms). P1J mismatch0/build failures0; clean menu exit, checkpoint unchanged, NULL invariants.

P2q actual renderer optimization: on verified active map-flash backing without SD source probe, ordinary non-oriented non-glow non-CROSS billboard whose transformed center depth is below 0x40000 can skip loadFrame entirely. Center transform hoisted once, same arithmetic and threshold. Logical bounds/catalog checks retained; unused invisible physical frame payload validation deferred until a drawable request; SD, source probe, invalid logical, glow, CROSS, oriented and visible requests retain original decoder. BSP admission, activation, automap, sort order, existing phase witness and ambient scheduler unchanged; no heap/framebuffer allocation or first-goal skip. Sampled [PERFGAMEP2Q] reports skipped map loads (not time saved) and actual load calls. Host fixture extends real extracted drawAt against historical reference with near, exact threshold, SD/probe/glow fallback and visible I/O failures; existing CROSS tests unchanged semantically. Exact historical sprite inverse checked against parent, CI/CYD pending; no local firmware build claimed. No merge/rebase.


## P2q CYD / P2r delayed sprite payload after geometric clip (26 November 2026)

Capture platformio-device-monitor-261126-193924.log, 203629 bytes, 1409 splitlines, SHA256 079a263c450dfb3f421d22c3fdb38d0f564a698b526e50eb3261bc48e9cbfd02; contextual firmware e082e79ef2da3f511c9601a420c3ec5f2921325e (no embedded SHA), CI push 45874430475 and PR 45874439990 SUCCESS. 16 COMPLETE turns/109 delivered/0 aborted, wallMax5833777us includes triple attacks, 17 blocked input taps. Movement 119 frames 12455906/17067445us (72.98%). P2a112 renders/95 rejected both/1 source only/1 dest only/15 visible both/0 unknown; P2b22 continuation/1 skipped; P2o96 first/47 semantic/35 same/12 changed/53 actualNoop (4831715us observed, not savings), zero owner/continuity/classification/effects/invalidations. P2p94 near-cull attempts, rasterCrossSame/Changed27/5, potentialOnlySame/Changed0/4, noCrossSame/Changed8/3. P2q14 samples 16 avoided loads (not extrapolated); actual optimization exercised. Heap8 initial47580 and after combat47540 largest29684..32756; P1J zero mismatch or failed builds. Sector1 audio26 played zero rejects/drops/overflow/gaps in intent queue, zero underruns/recoveries, maxPublishGap433ms, one ISR gap over90us; clean exit/checkpoint unchanged, NULL invariants. No controlled matched route or visual screenshot parity.

P2r splits the existing decoder into bounds and payload (same caller Frame, two scalar offsets). Ordinary non-oriented non-glow non-CROSS map billboards on verified flash with no source probe read exact logical/physical mapping and shape header first; only if the unchanged geometry survives clipping do they read palette, mask and texels. Full decoder wrapper for other consumers (CROSS, oriented, glow, SD, source probe, drops, pickup and impact); no new persistent allocation/cache, no changes to activation/order, ambient phase guards or gameplay. Invisible payload validation is deferred until actually requested for rasterization; header validation remains fail-closed. Sampled [PERFGAMEP2R] reports bounds-only calls/timing and avoided payloads; P2J mapLoadUs now excludes separately reported boundsUs on this path, so compare their sum. Extended extracted drawAt fixture checks clip parity and visible payload failure; historical renderer inverse checked exactly against parent. CI/CYD pending; no local firmware build claimed. No rebase/merge.


## P2r CYD / P2s fully wall-occluded billboard payload (26 November 2026)

Capture platformio-device-monitor-261126-214800.log, 221821 bytes, 1515 splitlines, SHA256 92aeb424496bf071b6f8f5fe7ed3f5b570d44f166da6659b3af0cdca0f7a4352; contextual P2r 5a488114d9f3144bbd7c76ef6bb64290198b3567 (no embedded SHA). Both P2r CI runs failed FIRE-VIS-P1 extraction of loadFrame wrapper without its newly split helper dependencies; device was independently compiled/tested by user. Hardware PASS: 26 COMPLETE turns; last P1 24/115 delivered/0 aborted, wallMax2356882us; movement 129 frames 13632127/18666380us (73.03%); 15 blocked input taps. Last P2a144/121 both rejected/1 source only/22 both visible/0 unknown; P2b34 continuation/0 skips; P2e112 first/4 confirmed unchanged/0 mismatches and effects; P2o112 first/74 semantic/35 same/39 changed/45 actual no-op 4272312us observed not measured savings. P2p68 near-cull attempts, rasterCrossSame/Changed30/27, potentialOnlySame/Changed1/6, noCrossSame/Changed4/6. P2r18 sampled images 45 payloads avoided from 160 bounds loads, no extrapolation. Initial heap8 47564 (-16B vs P2q), later47524 largest29684..32756; zero P1J mismatch/build failures. Sector1 audio19 played/0 rejects/0 drops/0 intent overflow or gap, 3 handoff discards, zero underruns/recoveries, maxPublishGap428ms. Clean menu exit/checkpoint unchanged/NULL invariants. Not a controlled matched-route timing or pixel-perfect screenshot comparison.

P2s retains P2r bounds-only path on verified flash (no source probe), extends rejection AFTER clipping and projection to an entirely wall-occluded constant-depth billboard. Uses same exact integer horizontal interval and scale as spans; equality is drawable, any visible column or unsupported/degenerate geometry falls back to original decoder. Preserves wallOccludedColumns exactly and conservative ambient potential guard, no raster witness for zero pixels. No RNG, activation, order or world changes, no cache. Invisible payload validation deferred as in P2r. Additional 4B sampled diagnostic counter [PERFGAMEP2S]. FIRE-VIS-P1 compiles actual split decoder and wall proof, tests exact occluded count, equality, viewport clipping and invalid/nonconstant depth; CROSS draw fixture tests wiring and no payload reads on wall rejection. Historical P2s inverse verified against P2r. CI pending, no local build claimed. No merge/rebase.


## P2s + AI14-A4 integration — fidelity gate before further renderer optimization (26 November 2026)

User reports regression in subtype 4/13 three-goal behavior. Last P2r capture shows sprite83 executes all three goals; sprite202 hits `calcPath-special-plane-corpus-needed` at goal2 (tiles 242/274), identical pre-existing #439 documented in main. Verified current main 7659ee3a355952b00c710bfcba3f5adae0c30aad and P2s 17645749bd994cd8f0eb792bf1904406ce2b1b6a have byte-identical movement, three_goal_turn and active_sequence TUs. This does not rule out additional performance-branch regressions; no controlled matched comparison yet.

Transplant only the already CYD-tested AI14-A4-P2 #468 delta (documentary head 1f4e5d25d41ab32603a3228bfbd647a7a91e4342) onto PERF; no merge parent/rebase because PERF is two main commits behind and must not falsely record unrelated main changes as integrated. Actual two planners and source-backed 4480-case oracle are exact #468 blobs; reconcile workflow registration and SDL history inverse blocks with PERF equivalents. #468 CYD record: sprite202 39 plane-witness plans, 369 clear/24 blocked consultations, 55/55 continuation commits over 30 chains, 3 early-attack shortcuts, 20/20 completed turns, no continuation defer. See imported milestone for scope and limits. No claim of subtype13 CYD proof or combined firmware PASS. No merge into main and no change to RES60. Combined normal esp32-cyd test must keep sprite202 alive, observe goals2/3 or legitimate early attacks, and verify P2s visibility, audio, memory and save invariants before any further performance evolution.


## P2s accounting regression / cold-frame fix (26 November 2026)

FAIL CYD twice, normal inverted-panel profile, contextual combined head c29a9ccf97172e0e6e3b9e3be98762c016bedd47 (Serial no embedded SHA; push CI 45894243850 SUCCESS). Captures: platformio-device-monitor-261126-222052.log 52497 B, 512 splitlines, SHA256 9a87b6ebd5c03cab86855ca673ff178c112efe3aad0c49ebd35dedcff25bdce1; platformio-device-monitor-261126-222243.log 30393 B, 296 splitlines, SHA256 2e783b69097cfa3299e2f3890d2dbea6986b0ed51dddcc708113a1fb9be8c8d8. Both restore V11 slot05 5604 B map2 pose1056,736 angle0, runtime82d2ee25, player0656c75e, state d6898440, topology8168a269, positions ee62c76e, activation e989ef68. Verified map flash reuse, CACHE_POST heap8 75208 / 75420, largest53236. Both abort at stage5 small-cache cold frame progress85, identical diagnostic objects278 hidden44 rejected226 candidates8 unsupported0 modes8/0 base6+0+0 glows0 order7c8f5839 reads46; renderStable=yes pack=0. No successful gameplay entry. Root cause P2s wall early return increments wallOccludedColumns but omits draws, unlike the original spans success even with no drawable columns. Restore exactly one base completion before return, preserve no payload/no pixels/no ambient raster witness; no relaxation of either accounting gate, no save/AI change, no added RAM. Host CROSS/drawAt regression fixture now extracts actual spriteViewAccountingComplete and recreates 278/44/226/8 with six prior completed bases and two wall rejects; requires gate false after first, true after second, false again with missing counts. No local firmware build claimed; combined CI and reload CYD pending. Further performance changes suspended until first frame and AI fidelity pass.


## P2s hotfix — combined CYD PASS (26 November 2026)

Candidate 206edc01aa4f540572b84af1ae1f1fcad740cb5e (contextual firmware attribution, no embedded SHA). Capture platformio-device-monitor-261126-222624.log, 248532 B, 1674 splitlines, SHA256 bb38c512e751766c37001de4f2ccc19becdb10f58e0f0dbb219e5e67ea6689f0. Same slot05 V11 5604 B, identical pose and state witnesses; CACHE-COLD/WARM/LEARN/READY, transition 100%, ENGINESESSION READY, 20/20 monster turns, no TURNFRAME DIAG or ENGINESESSION FAILED. 36 three-goal chains (18 sprite202, 18 sprite83), 68 plans/68 commits, 34 full chains and 2 early attack shortcuts (sprite202, goal1), zero continuation/attack defer. 50 AI14PLANE plans (458 clear,34 blocked), all sprite202. Subtype13 not exercised; subtype10 remains known unowned. P2s 11 wall payloads avoided across 20 sampled images, 125 bounds calls (not extrapolated). P2a 192/152 rejectedBoth/1 sourceOnly/1 destOnly/38 bothVisible/0 unknown; P2b 8/65 continuation skips. P2o 67/128 actualNoop, observed 6089951us not savings; semantic 79, 52 same/27 changed; zero owner/continuity/effects/invalidated. P2p noCross 9 same/3 changed, first skip remains shadow. P1j zero mismatch/failed builds. Heap8 47556 initial,47516 later largest29684. Audio 24 played, no reject/drop/overflow/cursor gap, zero underruns/recovery, maxPublishGap427ms. Clean return menu, checkpoint unchanged, NULL invariants. No matched-route timing/pixel parity claim.

## P2t — batch verified Flash boundary mapping reads (pending CYD)

Repeated BOUNDARY-INLINE work scans all four mapping pairs for every catalog texture to resolve the one legacy successor nibble. Keep per-frame guard ownership and strict bound of four, exact successor tie/order, validation, one-byte limit, and the scalar SD/source-probe fallback. On active map flash only, read the four contiguous mapping pairs in one 32B range instead of four 8B calls, preserving per-phase validation. For 31 textures: 157->64 logical read calls per successful guard (including header and successor byte), same requested bytes, not measured physical reads or latency. No heap or static owner added; 32B bounded stack buffer. No cross-frame cache because source lifetime must be proven independently. Host actual resolver and sampler, original Render_SpanMode0 parity: compile fast and scalar, expected 12->6 calls /85 B on two-texture fixture, verify fallback and invalid fourth-phase rejection; historical inverse checked exact. No local build claimed, CI/CYD pending. No changes to movement, saves, activation, compositor gates or phase rules. Test same slot05, turn toward sprite202 and move back/forth then turn away, watch BOUNDARY-INLINE, RA2B reads/worldUs and no failures. Do not extrapolate savings without matched route.

## Main comparison — 26 November 2026 (not a matched benchmark)

User-supplied main capture platformio-device-monitor-261126-223127.log versus P2s hotfix 222624.log. Same slot05, start pose, map arena and player witnesses, different paths/attacks, no embedded firmware SHA. Last cumulative P1 main 24 turns/157 delivered, 184 movement frames/21611560us, movement wall27234658us; P2s 16 turns/126 delivered, 153 frames/16579716us, wall23680561us. Mean frame 117.45 vs 108.36ms; movement wall per delivered 173.47 vs 187.94ms; residual per delivered 35.82 vs 56.36ms (not a pure CPU measurement). Same first two settled poses total 95.657/92.346 vs 93.178/89.838ms, sprite 14.530/9.589 vs 11.707/6.367ms. LCD roughly 40ms unchanged. Main heap8 48148 vs 47556. P2-only log lines 170, 24106 bytes (normalized newline), approximately 2.09s UART wire time at 115200 8N1, NOT measured synchronous delay. Main 26 completed turns/173 delivered, P2s 20/162; audio clean both. Main now also demonstrates AI14 plane continuation. Do not promote a speedup claim or merge based on these incomparable runs. Next isolate diagnostic cost and repeat fixed-route no-attack and away-facing cohorts before more speculative optimizations. P2t host scalar/batched boundary tests passed with identical golden ae456812, 12/6 reads, 85B; CI 45898561293 failed only later at pack-provenance harness missing macro default. Fix host default to scalar; no firmware change in fix. Full CI pending.


## PERF-GAME-P2-CLEAN — pending CYD

Freeze speculative optimizations after main comparison. Same branch; no merge/rebase, retain P2t batch and all prior real optimizations including continuation-only reuse. Both normal/inverted profiles explicitly set DOOMRPG_PERF_P2_SHADOW=0 and DOOMRPG_PERF_SPRITE_SAMPLE=0. Remove shadow-only context/owner snapshots, player fingerprints, first-goal double BSP lookups, all shadow-only state/functions and per-reuse verbose logging from normal firmware. Compact P2CLEAN cumulative line every 16 renders; retain common P1 and RA2B, all error logs, strict BSP/owner/phase/age/rollback gates, same first-goal render and two-continuation maximum. The raster phase hook still updates conservative deadline and validates sample; only its diagnostic-only raster window is removed. Near-cull still checks sample coherence. Do not change existing main-equivalent diagnostic messages (CROSS, BOUNDARY-INLINE, FIREVIS etc.), audio, presentation, gameplay or saves. Shadow mode can be restored on exact same code by setting both flags to 1; host default remains shadow for oracle. CI four-way shadow x reuse matrix and nm absence check; existing historical publisher inverse remains byte exact. No new allocations. No local firmware build claimed. Compare fixed route from same slot05, first two forwards, strafe right, left, left, turn left, back, alternate safe strafe left/right if health permits, avoid attacks/barrels during timing cohort. Record complete logs and subjective latency; separate attack holds. P2t is not independently CYD validated, so comparison to P2s is combined and cannot attribute gains solely to diagnostics removal; matched shadow rebuild is optional follow-up. No merge until measured net benefit and correctness.


## P2-CLEAN CYD result — 26 November 2026

Capture platformio-device-monitor-261126-224216.log: 309974 B, 2110 splitlines, SHA256 6f87b7a0ab7342ae5db038c4105af95b6b2bdd949fc3179d824494d5d20bea72. Same slot05/5604B/map2 pose1056,736 angle0 runtime82d2ee25 player0656c75e monster d6898440 topology8168a269 pos ee62c76e activation e989ef68. CI 45899672825 success. 43/43 completed turns, 44 Phantom chains, 88/88 continuation plans/commits, 44 complete three-goal chains; no continuation defer, subtype10 existing unowned, no subtype13 hardware evidence. P1 last 40 turns/262 members, 298 movement frames 30081080us /39074645us (76.98%); mean 100.94ms/frame, 149.14ms/member wall, 34.33ms/member residual. 17 input blocks total, max turn 2539988us. P2CLEAN 304 rendered, 248 rejected both, 84 continuations, 6 skipped, 33 blockers/25 leaf/20 phase fallback, unknown0. Heap8 47940 initial (+384 vs P2s), largest32756; audio 27 played zero rejection/overflow/cursor gaps/drops/underruns/recoveries, maxPublishGap450ms. Clean menu exit, checkpoint unchanged, NULL invariants. User reports still not responsive enough. Same first settled poses 93.863/90.117ms vs main 95.657/92.346ms; not controlled route/seed benchmark. Main advanced to 841bb66e7329a453f4cf93771ddc0b548642277d; experimental branch unchanged base, no merge/rebase. P2t + CLEAN combined; no isolated attribution.

## P2U — bounded invisible continuation cosmetic coalescence (pending CYD)

Actual optimization, not additional shadow. Same synchronous continuation owner only; first goals still always render; no attack or movement logic change. Original verified settled frame provides bitset, cardinal snap endpoints, same sprite, source continuity, quiet gates, bounded original age strictly <250ms, at most two skips, commit/rollback invalidation. Allow different rejected leaves (both endpoint bits explicitly rejected, no interpolated monster trajectory), and allow ambient-only scheduler/phase deadlines to be coalesced into next mandatory actual render or idle scheduler. Never ignore indicator, owner, damage, door, transition, PAK, UI or other blockers; no renewal of age/sample or ambientPresentedMs. The actual visual cadence can skip an intermediate cosmetic animation frame; no claim of pixel-identical per-goal history, only unchanged simulation and mandatory catch-up by existing owner. Optional profile flag DOOMRPG_PERF_P2_COALESCE=1, baseline 0. Eight host combinations of shadow/reuse/coalesce including first goal, visible destination, hard blocker, time expiry, phase sample mismatch, rollback, max two. [PERFGAMEP2U] cumulative compact counts (overlap possible) every 16 actual renders. Test same no-attack route, away/facing, inspect fire/Phantom animation, door indicators and audio; stop if visual regression. No new allocations, no local build claimed.


## P2U CYD — 26 November 2026

Candidate 341d38f1d8d593d7f41f7897f675f8ef630e611d; CI 45900542964 SUCCESS. Serial platformio-device-monitor-261126-225215.log 237124 bytes SHA256 1ea96ffd243049cb2263693c56e8e3a88bdcf86df9f898081cc3c6745fd61dd4. Sector1 slot05 V11; 25/25 completed turns, 40 Phantom chains, 80/80 plans/commits, no compositor DIAG, subtype10 still unowned (20 defers); no subtype13 witness. Last P2U snapshot 208 renders, 171 rejectedBoth, 74 continuations, 18 skipped (17 ambient, 1 cross-leaf), unknown=0. P1 at 24 turns/171 delivered: 212 frames 20027143us, movement wall 27969907us, max turn 2312589us, 12 blocked inputs in full capture. Heap8 47932, largest32756; zero audio underruns/recoveries, queue overflow/drop/cursor gaps; menu return clean, shapeData/mediaTexels NULL. Route differs from P2-CLEAN; not a controlled speed comparison. User requests main synchronization and blinking minimap busy lamp.

## Main synchronization

Integrate exact main 4f7f802f288a94bf809800deaa9c44503a4589e0 as additional parent of experimental head (no history rewrite); main wins on A4-P3 three-goal player sentinel, dedicated oracle and documentation. Combine workflow steps and historical inverses; keep all nonoverlapping P2 optimizations and tests. Main A0/A1/A1b/A1c oracles retained. No merge into main.


## P2V — physical monster-turn lamp (pending CYD)

Requested tester UX: 6x6 logical (12x12 LCD) red square with black edge at x152,y2 inside top-right AUTOMAP zone; 200ms on/off, starts lit, clears when exact existing attackVisual OR activeSequence busy gate releases. Main-task only, serviced after session coordinator and every actual full world present. Physical-only 72-byte exact underlay captured from last full presentation, restored on off/idle without changing logical framebuffer/FNV, no PAK/SD/allocation/full redraw. Modal/automap/death/menu/transition ownership gates suppress lamp and discard old patch; region overlap invalidates. No new input lock or gameplay semantics. Fast turns with no observable service/present need not blink; long blocking compositor can delay edge until main task resumes. Host clock tests start/phase/full repaint/release/unsigned wrap; CYD must verify restore, overlay location and release during long hidden and visible turns, attack and modal/menu transitions. No claimed local firmware build.

Main advanced during implementation to 4bc36f2577082ffea3ef60d32c93a2bac8f821ed (#467 A1d sequence transaction oracle, three test/docs paths only); integrated exact blobs as additional parent, no further production changes.


## P2V CYD verdict — 26 November 2026

Candidate 185dfb16c923e02f52744536b6c60edfbc619007 (contextual; SHA absent from serial). Hardware log platformio-device-monitor-261126-230529.log, 285198 B, SHA256 e035c5dc7cbde82cc33dcdbb95f258f9d61452160af4f9266bc17e2e8ae024c8. User confirms blinking square works and distinguishes input lock from missed touches. Sector1 slot05 V11 5604B, 29/29 turns 203 delivered, 34 Phantom chains 64/64 continuations, 32 full + 2 early three-shot attacks, 12 explicit input blocks, 27 existing subtype10 defers; no DIAG or FAILED. At last 24-turn P1 sample: 166 movement calls 179 frames 20082743us / 26765179us wall, residual 6682436us, max turn 6166308us (includes attack holds; not comparable to P2U route). P2U snapshot 208 renders, 152 rejectedBoth, 62 continuations 17 skipped, unknown0; ambient15 crossLeaf3 overlap. RAM8 47852 initial, 47812 later, largest29684 later; music 0 underruns/recoveries, max gap430ms; 43 SFX played zero rejected/overflow/drop/gap. Clean menu exit no save write, NULL invariants. CI 45901707503 / 45901700086 failed SDL-F18 historical resident hash because lamp inverse was missing there; F18 now calls same exact inverse as F27, no hash changed. Not a full CI pass.

## P2W — one-entry verified flash wall boundary memo (pending CYD)

176 BOUNDARY-INLINE messages in P2V capture. Existing per-frame guard still capped at 4; add one successful memo keyed by nonrecycled verified flash activation epoch, entry sizes, exact ordered catalog texture IDs (<=64, each <=255) and current logical/actual/source offset. Only active physical verified flash lease, never SD/sourceProbe. No pointer or hash-only identity, no heap, no new logs; no per-frame catalog mapping rescan or successor read on hit. Existing full resolver and fail-closed span logic unchanged on miss; no retention across first-frame reset or flash clear/verify/stage. Host scalar/batch/memo parity, zero reads next frame, catalog order/epoch/probe miss tests. Expected 96-ish bytes BSS plus epoch, hardware gain not yet measured. No local firmware build claim.


## P2W CYD — 26 November 2026

Candidate 5d957fa53de2b16b4d35d9009d01a3e02d7da24a (contextual SHA). Capture platformio-device-monitor-261126-231447.log, 222276 B, 1497 splitlines, SHA256 0b4ab44a38f8ca0d5b4b5ea452a9903f75e76bffd262337fb382fef2ce416525. Same slot05 V11/5604B map2 initial pose1056,736 angle0; 24/24 completed turns, 171 delivered, 38 full Phantom chains/76 plans/76 commits, 19 existing subtype10 defers, no subtype13 evidence. Only 3 BOUNDARY-INLINE misses (logical29/15/48) vs 176 in prior differing route. P1 192 movement frames 17533869us /25183308us wall, residual7649439us, mean91.32ms/frame vs P2V112.19ms (not matched route/seed); first publisher148 frames/171 calls, continuation44/76. P2U 32 skips/76 continuations, 8 ambient/4 cross-leaf, unknown0. Heap8 47756 (-96 B), largest32756. 13 blocked inputs, music 0 underruns/recoveries, maxPublishGap432ms, 14 SFX played zero rejected/drop/overflow/cursor gaps, clean menu/checkpoint unchanged, shapeData/mediaTexels NULL. CI 45903106947/45903113310 failed Root-J2 historical main.cpp hash (lamp service hook not yet reversed), F18 passed. No claim of green CI.

## P2X — byte-exact unrolled render fingerprints (pending CYD)

Unroll two hot framebuffer FNV-1a functions eight bytes per loop, retain exact hash initialization, ordered byte/multiply operations, NULL behavior and bounded tail. No omitted guards, no new heap/BSS, no changes to visual/gameplay or present. Host oracle extracts both real functions and compares scalar over 4 seeds, 8 alignments, lengths 0..511 and full HUD/viewport/frame sizes, split continuation and NULL. Frozen source hashes restored by exact inverse. Root-J2/J3/J4/J5 shared history helper now reverses only P2V main lamp service. Main verified 1773d61b5e0cf2533c3862f43e1f27977c95002b; no rebase or merge. Hardware gain pending; no local firmware build.


## P2X CYD — 26 November 2026

Candidate 77e526590d499763fc131e1701d170c4b331815a (contextual SHA). Capture platformio-device-monitor-261126-232201.log 338791 B, 2342 splitlines, SHA256 093dadf3e5c71ab7af339d7d002d02040e2d666f51c3ad160b491dae484a5709. Sector1 slot05 31/31 turns, 202 delivered, 46 Phantom chains, 90/90 continuation plans/commits, one early triple attack, 22 known subtype10 defers, 11 input blocks, 3 wall memo misses. P1 last nonzero 24-turn sample 139 calls, 162 frames 15484954us /22523102us wall, residual7038148us. P2U last sample 224 renders, 156 rejectedBoth, 86 continuations, 33 skipped, 30 ambient, 2 crossLeaf, unknown0. Same initial map/pose warm compose 47330->42138us; first two settled moves same full/viewport/world/HUD hashes 93659->88251 and 89236->84169us; first midpoint91493->85454us. No controlled identical timing/seed. User reports clearly improved responsiveness even in Start Game; two clean menu exits, no save write, NULL invariants. Sector1 23 SFX, no audio drops/overflow/cursor gaps, zero music underruns/recoveries max gap448ms; heap8 47756 later47716. Start Game map1 READY, 12 empty active-prefix turns (no COMPLETE log for empty prefix), no compositor error. Entrance music refused by post-ring heap gate: 67844->47068 bytes vs minimum47104, largest31732 vs16384, 36-byte shortfall, FAIL-HEAP, failClosed=1. Do not relax reserve. CI 45903928108 /45903933328 failed loading_doom_title_host.py extracted TFT region due lamp owner undeclared; Root-J2 passed.

## P2Y — compact wall memo generation (pending CYD)

Remove duplicate 64-ID ordered texture witness, replace with monotonic saturating uint32 texture owner epoch. Reset and successful catalog build advance; sprite-only expansion/ensure copy exact immutable texture prefix, do not change token. No pointer/hash-only identity. Zero disables reuse. Flash epoch, entry sizes, source logical/actual/offset and original resolver remain. Expected static saving 60B net (alignment/linker may differ), eliminates O(textureCount) per memo hit; could restore 36B Entrance music shortfall, not guaranteed after allocator variation. No reserve change. Host wall memo oracle now tests new generation, zero token, flash and source probe misses; loading host compiles actual region function with actual lamp clock header and loading world=false, checks lamp invalidation. Historical inverse exact. No local firmware build or merge.


## P2Y CYD — 26 November 2026

Candidate 05ce2e7957808a2c2ced4aefbaca0aab917b3da6 (contextual SHA). Capture platformio-device-monitor-261126-233451.log 396723 B, 2794 splitlines, SHA256 7ab344a311b7e856c01809c9e56a362017bc6ace839c5c240ada03f6a2106ada. Same slot05 Sector1 map2 followed by fresh Entrance. 44/44 total ordered turns, 149 delivered, 31 Phantom chains, 61/61 plans/commits, 1 triple shortcut, 16 known subtype10 defers, 19 input blocks. 4 wall memo misses across capture. Last mass P1 24 turns/146 delivered, movement144 calls/166 frames 15786986us /22777180us wall, 6990194us residual (95.10ms mean; route differs). P2U 160 renders,121 rejectedBoth,59 continuations,21 skipped,21 ambient,2 crossleaf,unknown0. Boot and settled heap8 +48B, Sector1 47804 later47764, largest32756/29684. Warm compose 41853us, first two settled moves 87674/83220us. Sector1 music35 SFX played, zero rejected/overflow/drops/cursor gaps, no underruns/recoveries, maxPublishGap535ms. Both maps READY, NULL invariants, no compositor DIAG, menu clean/no save write. Entrance music STILL refused on post-ring reserve: 67072->46296 <47104 by808B; subsequent audio-intent overflow reached20. Do not relax guard. CI 45904981889 and 45904975957 SUCCESS. P2Y renderer/cache PASS, audio issue remains.

## P2Z — compact resident PAK range descriptors (pending CYD)

Each of 256 descriptors now stores source absolute byte offset instead of duplicate name hash+relative offset: 8B instead of12B, exact 1024B owner reduction (19112->18088B). Original validated entry/range bounds establish safe addition. Exact length, 15KiB payload, 256 records, small/large admission/eviction/recycle unchanged. Physical reset clears cache before backing changes, source probe bypasses. No new allocation, no ring shrink, no reserve relaxation. Real extracted read core and cache host test covers same hash/different offset, same absolute alias, length, validation, strict excluded miss, authoritative probe and reset, mixed eviction/recycle and SD fallback. Expected Entrance margin +216B on last observed path, not hardware-proven. Main unchanged 1773d61b5e0cf2533c3862f43e1f27977c95002b; no local firmware build, no merge.


## P2Z CYD — 26 November 2026

Candidate eaeab2153b6ff937bb36370f469ade67eb524f47. platformio-device-monitor-261126-234441.log 328870B, 2254 splitlines, SHA256 e1382653bea3cd96fa958428227682fa567b05a696df18c6c1bacb48f456d073. Sector1 same slot05 and fresh Entrance: both cache owners exactly18088B, payload15360 entries256; Sector1 heap8 48828 (+1024), later48788, largest34804/30708. Entrance prestart M_STALKS ready=1 failClosed=0 post-ring heap47320 vs47104 minimum (+216); user confirms music returned. Sector1 37 and Entrance 9 SFX played, zero rejects/overflow/cursor gaps/drops; zero underruns/recoveries, max gaps422/462ms. 29/29 ordered turns,137 delivered,33 Phantom chains,62/62 continuation plans/commits,2 shortcuts,16 known subtype10 defers,13 input blocks, one wall memo miss, no DIAG/FAILED, both READY NULL invariants, clean exits/no save. Warm compose41925us, first midpoint84533us, settled87475/84501us (different ambient/touch timing). Last mass P1 movement115 calls134 frames13993642us/19841927us wall; continuation planner50 calls1588601us, aiGoal357184us. P2CLEAN144 renders87 rejectedBoth56 continuations20 skipped17 ambient0 crossleaf unknown0. CI45906213645/45906206932 fail RC4 read core fixture stale signatures; corrected below.

## P3A — constant-time resident large-range boundary (pending CYD)

Keep P2Z owner18088B and payload/admission/recycle unchanged. Replace uint32 bytesUsed with two uint16 fields bytesUsed and largeCount (capacity15360, max7 large blocks). Large blocks contiguous from high end, only lowest evicted, clear/recycle reset count. Boundary and stats count now O(1), reverse scan on eviction, no additional RAM. Host extracts actual functions and independently scans all live descriptors after each read; 3000 deterministic mixed small/large requests plus disable/clear/recycle, checks contiguous small bytes, nonoverlap, exact payload and count. RC4 stub adapted to exact absolute-offset/length ABI, original adverse and observer checks retained. No local firmware build, CI pending, main unchanged, no merge.


## P3A CYD — 26 November 2026; consolidation recommendation

Candidate `e414f931ab57b2533fdc96eca536941e8a9b8607` (contextual attribution, SHA absent from Serial). Capture `platformio-device-monitor-261126-235744.log`, 244659 bytes, 1674 splitlines, SHA256 `eb08abca55d9b9eb659d6869ce965abd020725021085883f4ee0e70e600d1347`. Push CI 45907306221 and PR CI 45907312546 both SUCCESS. Sector1 slot05 V11/5604B, initial pose1056,736 angle0, arena82d2ee25, player0656c75e. 26/26 ordered turns,155 delivered,38 complete Phantom chains,76/76 continuation plans/commits,18 historical subtype10 defers,14 combat input blocks. Last P1 snapshot 24 turns/139 delivered,138 movement calls,177 frames16187697us /22645179us wall, residual6457482us; max turn5333918us includes attack pauses. P2CLEAN192 renders,151 rejectedBoth,74 continuations,14 skips,unknown0; P2U ambient11 crossLeaf3, original max age249ms. Last differential counters: memo mismatches0, spatial checks3450/2043 mismatch0, source/block checks2028/1429/2043 mismatch0, failed builds0. Three wall memo misses. Cache owner18088B, payload15360B, slots256 unchanged; preaudio heap8 69668, gameplay48828->48748, largest34804/30708. Warm compose41888us, first midpoint85033us, settled87607/83681us. No controlled performance comparison or direct O(1) timing witness; cache layout additionally covered by green host oracle. Sector1 music ready,28 SFX played,zero reject/overflow/cursor gaps/drops/underruns/recoveries, max publish gap428ms, three handoff discards. Clean menu return, checkpoint unchanged, no save write, NULL invariants, no crash or compositor DIAG. Fresh Entrance not exercised on P3A; P2Z restored music with only216B reserve margin. Older V11 human topology gap and subtype10 remain existing limitations.

Consolidation recommended: freeze P2/P3A runtime and retain PR #464. At review main `1773d61b5e0cf2533c3862f43e1f27977c95002b`, branch41 ahead/1 behind before this docs-only commit; missing main commit touches only special-death host oracles/docs, GitHub reports mergeable. Integrate current main and verify combined CI, then normal classic CYD smoke: fresh Entrance music, same Sector1 slot05, busy lamp, combat, save/load on disposable slot and exit. No global speedup claim without matched workload; #447 replay and remaining optimization work stay open. No local firmware build claimed. Main not merged without explicit user approval.

## PERF-GAME P2–P3a — PASS consolidation CYD (27 novembre 2026)

PR #464, candidat intégré `99326ee5f9cb08c1f46562b3a19305840deaecdc` (SHA contextuel, absent du Serial), CI push [45908410747](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908410747) et PR [45908419098](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908419098) SUCCESS. Optimisations conservées: reuse borné des continuations invisibles, coalescence cosmétique, sprite/wall/PAK, FNV byte-exact, lampe physique du tour ennemi, cache compact 18088B/15360B/256 entrées (1024B récupérés), frontière large O(1). Aucun changement gameplay volontaire ni relaxation des réserves audio.

Capture `platformio-device-monitor-261127-000417.log`, 1398363 B, 10171 splitlines, SHA256 `25b6d3d04937f45721b772d9b1d289cecf99ac9777566e26179bdd9b64d84deb`. Uptime final1062952ms; cinq sessions READY (Entrance neuve, Junction slot01, Sector1 transition, Sector1 slot05 et slot02), toutes shapeData/mediaTexels NULL et cache18088B. 253/253 tours non vides (192 membres délivrés), 44 tours préfixe vide sans COMPLETE par contrat, 25 chaînes Phantom, 47/47 plans/commits, 23 fins à trois goals + 2 attaques anticipées, 12 defers subtype10 historiques, 9 blocages input combat. Tous compteurs différentiels publiés à zéro mismatch/failedBuilds; P2CLEAN dernier snapshot192 renders/64 rejectedBoth/45 continuations/12 skips/unknown0 (cumul intersessions). Audio cinq prestarts ready=1 failClosed=0; Entrance post-ring47940B (836B au-dessus seuil47104), heap8 jeu minimum observé41968B après allocations paresseuses; Junction56628, Sector1 47308/48536/48616B. 268 SFX joués (207+4+34+23+0), zéro rejet/overflow/cursor gap/drop/underrun/recovery; 2 gaps publication >500ms (567/506ms), cinq handoff discards cumulés, pas de coupure observée par compteurs. Menu thème0->1 sauvegardé. Slot02 V11 5604B écrit atomiquement puis restauré (player e34d854d, arena82d2ee25, script b58c82cd, lines ed9a8949, textures46fe54be, resources31, removal2ce1b85f, automap056a8ee6, monsters c4a8a79f, topology77847780, positions b5857d03, activation264ba559); exit sans nouvelle écriture, menu et musique relancés. Aucun DIAG/FAILED/crash. Six TOUCHFEEDBACK SKIP overlay-unavailable en menus, inputQueued=yes fatal=no; pas de preuve visuelle directe de la lampe sur cette capture (P2V utilisateur confirmé). Aucun benchmark global apparié, replay #447 et limites IA subtype10/death restent ouverts. Autorisation utilisateur de fusion explicite après PASS; documentation seulement après test. Détails et historique: [milestone P2–P3a](MILESTONE_PERF_GAME_P2A_PENDING_CYD.md).




---

<a id="record-fc82d1d34462593b"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3B_PENDING_CYD.md:1`

# PERF-GAME-P3b — bounded 32-bit wall raster (pending CYD)

Base main `3e5164f9128633d71bd5072e5561ae7943996754`, PR #464 merged, issue #454 parent performance effort. Scope: actual sampleWallSpan in native first-frame renderer (also used in settled and preview gameplay renders). For forward spans of >=4 pixels prove monotonic endpoints inside the 2048B packed texture once using int64 arithmetic; then exact nibble/palette sampling with a uint32 cursor and batched pixel accounting. Short/reverse/boundary/malformed spans use the original code unchanged, including the successor-byte resolver and partial failure diagnostics. No new persistent owner, allocation, cache capacity, draw elision, timing policy, LCD changes or gameplay changes. Last cursor addition is unsigned and never sampled. No predicted timing gain claimed.

Extend existing CI-registered wall boundary C oracle with 6400 deterministic valid spans (1..80, strided full-buffer comparison against actual desktop Render_SpanMode0, fractional cursor, zero/negative step, endpoints) and two partial failure cases. Keep all existing legacy successor and PAK provenance assertions. Historical source inverse removes exactly the added block. No local firmware build or host result claimed at push; CI and physical classic CYD pending.

Hardware: normal esp32-cyd, fresh Entrance music then Sector1 slot05 same initial pose and repeat a few same-direction moves/turns, crowded and away-facing monster turns, door animation, exit. Compare matching RA2B hashes and wall/world timings (not aggregate unmatched route), P1 residual, audio/heap and invariant NULL witnesses. Do not reduce reserve or skip original animation. No merge before explicit authorization.

## CYD PASS — 27 November 2026

Candidate `d7abde65bef47cab9359e00865657eb024be29cb` (contextual attribution, SHA absent from serial), push CI 45911498671 and PR CI 45911529474 SUCCESS. Capture platformio-device-monitor-261127-003613.log, 320337 bytes, 2240 splitlines, SHA256 eb1cac2c8faef1eec06748207628fbd81fcb9be937442c164761f93bd80ec2e7. Sector1 slot05 V11 same pose1056,736/0 arena82d2ee25 player0656c75e, then fresh Entrance. Two READY with NULL invariants. Sector1 28/28 complete turns,159 delivered,25 complete Phantom chains and 50/50 continuation plans/commits,21 historical subtype10 defers,10 combat-input blocks. Entrance 16 empty-prefix turns (no COMPLETE by contract). Last nonempty P1 movement snapshot 131 calls/141 frames 13291384us frame /18721074us wall, residual5429690us; P2CLEAN160 renders/114 rejectedBoth/48 continuations/15 skips/unknown0, P2U11 ambient/1 crossleaf max original age249ms. All differential mismatch/failedBuilds counters zero, last Sector1 spatial checks3370/1340, trace2172/856, line1418/1956/1340. Four wall boundary resolver witnesses, no TURNFRAME DIAG or ENGINESESSION FAILED. Warm compose40289us (P3a41888), first midpoint83967us (85033), settled85888/81310us (87607/83681), uncontrolled timing/route, no isolated wall timing or direct fast-path counter. Cache18088B, preaudio Sector1 69668/Entrance68916, post-ring48892/48140 (Entrance+1036B vs47104 reserve), gameplay Sector1 48828->48788. Both music prestarts ready=1 failClosed=0, 27+6 SFX played, zero rejected/overflow/cursor gaps/dropped/underruns/recovery; max publish gaps439/496ms. Two clean exit/menu, saveWrite=no checkpoint unchanged. PASS bounded to exercised poses, original wall boundary and observed gameplay; no fresh save or controlled full replay. Continue same branch, no merge.



---

<a id="record-16b1a006c93e93e6"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3C_PENDING_CYD.md:1`

# PERF-GAME-P3c — partition resident range descriptors (pending CYD)

Same branch agent/esp32-perf-game-p3, PR #472; base tested P3b d7abde65bef47cab9359e00865657eb024be29cb, documentation-only a432d7962a8ac8ea5a1ed64f9e7fcbf831c954d8. Main remains 3e5164f9128633d71bd5072e5561ae7943996754.

Keep exact cache identity (absolute offset, length), owner18088B, payload15360B, slots256, admissions, counters, backing ownership and payload layout. Organize descriptors as small insertion-order prefix and large insertion-order suffix. Large reads now compare at most 7 descriptors rather than up to 256; small reads skip the large suffix. Last descriptor is the lowest large payload, evict directly; clear large by truncating suffix. Small insert shifts <=7 descriptors (56B) but no payloads. Preserve first-match within each size family and original eviction/recycle policy, no new allocation or permanent storage. This is a comparison-count bound, not measured wall time. No changes to readRangeCore, source probe or gameplay.

Expand existing PAK host oracle: exact independent full-scan lookup, physical read deltas, suffix ordering/offsets, same offset different sizes, explicit interleaved insert/evict/clear, repeated hits and check each live key after mixed mutations. Existing 3000 mixed cases, SD fallback and strict flash/source probe remain. CI pending, no local firmware build or host test claimed. Normal CYD same slot05 two forward moves then rotate, move, pass turn, leave crowded area; fresh Entrance audio and clean exit. Cache owner and NULL invariants, matching frame hashes, read counters, timings and audio. Do not infer speedup from unmatched route. No merge.

## CYD PASS — 2026-11-27

Candidate 31cafbbc39f05d2b3b85f6e7dd8e92e7e72fb817, CI 45912322856 and 45912318254 SUCCESS. Capture platformio-device-monitor-261127-005130.log, 219648 bytes, 1515 splitlines, SHA256 caec3c797f92df151f666766a96cbd920f0882b8eddf81259502e150d911da08. Slot05 Sector1 V11 same initial player0656c75e arena82d2ee25 position1056,736/0, 25/25 ordered turns,144 delivered,44/44 continuation plans/commits,23 chains (22 COMPLETE,1 early ATTACK-PROBE),17 known subtype10 defers,9 combat-input blocks. Last P1 movement 135 calls/149 frames, 14661572us frames /19709670us wall, residual5048098us; first planner878671us/135, continuation planner1169929us/42. Last P2CLEAN144 renders/110 rejectedBoth/42 continuations/12 skips/unknown0. Zero published mismatch and failedBuild counters. Cache18088B/15360B/256, shapeData/mediaTexels NULL, heap8 preaudio69668, ring48892, gameplay 48828 then48788. Sector1 audio prestart ready=1 failClosed=0, 31 SFX played zero rejects, zero underruns/recovery/overflow/drop, max publish gap430ms; 3 intentional handoff discards at exit, pending0. Clean exit unchanged checkpoint. No fresh Entrance session in this capture. Exact matching examples P3b -> P3c: full50609920 81310->81697us, bc31e258 80924->79901us, efa87f06 116515->115842us, b8aa9ba2 85269->84852us, 8fcf7dcd 113661->112819us, ecc68fad 102660->102695us. Warm frame variant differs by presentation phase; no isolated or controlled timing claim. Serial SHA absent, attribution contextual. PASS scoped to exercised cache/gameplay. Continue same branch, no merge.



---

<a id="record-791079314dd188de"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3D_PENDING_CYD.md:1`

# PERF-GAME-P3d — exact-tile spatial line index (pending CYD)

Base P3c 31cafbbc39f05d2b3b85f6e7dd8e92e7e72fb817 hardware PASS, documentation-only e43985ca1f5bb96ee897fa6a43616f9897d86b87. Same branch and PR #472, main unchanged.

P3c P1 profile: movement 14.662s frame /19.710s wall, 5.048s residual; first planner 0.879s/135, continuation planner 1.170s/42. Optimize query side of line index, not persistent cache or turn scheduling. P1j currently decodes projected line geometry and types for every closed candidate in a 4x4 bucket. P3d encodes its 4-bit exact local tile in unused bits of existing 16-bit next link (10-bit link, 1023 end, valid 0..511); public first/next return only exact tile candidates, descending original index order. All lines (including open, off-bucket) still validated by the same build, same per-goal lifetime, same projected public getter, no mutable owner changes. Callers still re-read open, geometry, definition and mask for matching candidates. Within the synchronous plan none of those owners mutate; skipping already validated off-tile lines cannot affect matching source-axis escape or blocker count. Original full scan unchanged for fallback and differential mode; no RAM increase, no extra allocation, no RNG/animation/audio policy changes. No claim of speedup until measured.

Extend existing CI C oracle to compare exact descending membership exhaustively for all 1024 tiles, including dynamic moved line, capacity512, 16 local positions/duplicates and end sentinel, getter/open/tile failure and scope expiry. Historical inverse already removes the complete P1j indexed wrapper blocks; original reference unchanged. CI and actual CYD pending, no local firmware build claimed. Normal esp32-cyd: Sector1 slot05 activate enemies, move/turn/pass turn around closed/open doors and retreat; inspect first/source/continuation trace counters, matching fingerprints and audio. Also fresh Entrance music if convenient. No merge.

## CYD PASS — 2026-11-27

Candidate 91a8c8909ead74095fdcc3be5def42f31233645b; CI 45913712741 and 45913708042 SUCCESS. Capture platformio-device-monitor-261127-010254.log, 353701 bytes, 2428 splitlines, SHA256 6c7222b068b01a8e91f1eb24f64dca5bdfa60eb6c0fa9d26b80f8dbca06e6fad. Slot05 Sector1 arena82d2ee25 then slot04 Entrance arenac3882516, 21+17=38 completed ordered turns,125+11=136 delivered,66/66 continuation plan/commit,34 arms/33 complete,15 known subtype10 defers,14 blocked combat inputs, no FATAL or REPLAY-MISMATCH. Last sampled Sector1 P1 movement84 calls/97 frames wall13599449us/frame9334789us/residual4264660us; first planner504354us/84, continuation1305739us/40; line builds124 failed0. Entrance last sampled movement9/15 wall2256508us/frame1618962us, line builds15 failed0. Published counters zero mismatch (fast mode, not live differential). Same frame examples P3c->P3d 50609920 81697->80871us, bc31e258 79901->79950us, efa87f06 115842->115066us; different workload no causal timing claim. Both cache18088B, payload15360,256 slots, NULL invariants. Audio ring heap48892/47320; prestart ready1 failClosed0 both, SFX25+33 played, zero rejection/overflow/drop/underrun/recovery, 4 intentional handoff discards, Entrance one 515ms gap, clean menu exit checkpoint unchanged. Entrance was resumed, not fresh Start Game. Sector1 barrel chain two blasts, sprite183 killed and death sound5095 queued. User reports premature detection behind broken door in last logs room Entrance; suspect witness lines2093–2112: door87 event50 tile473 opening, sprite286 subtype2 tile665 activated bsp-render-visible before animation complete; cry5080. Also earlier door102 event37 sprites272/279. Not proof of broken-door occlusion or legacy divergence, not a planner change; track separately, verify same slot04 on main and compare actual original visibility. PASS scoped to exercised P3d; activation issue unresolved. No merge.



---

<a id="record-fe6ab6c79657da8c"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3E_PENDING_CYD.md:1`

# PERF-GAME-P3e — exact-tile spatial sprite index (pending CYD)

Same branch agent/esp32-perf-game-p3, draft #472. Base P3d 91a8c8909ead74095fdcc3be5def42f31233645b CYD PASS, documentation-only d4c84e102457927622a2a97b527a810929ad5b88. Main 3e5164f9128633d71bd5072e5561ae7943996754.

Apply the P3d packed-link idea to sprite candidates: encode 4-bit local tile and 10-bit next (1023 end, max valid511) into existing uint16_t. Same 4x4 buckets, ascending sprite order, per-goal synchronous projected getter build and invalidation; no changes to owner size, allocation, topology publication, special trace planes, type/mask/order or RNG. Exact tile candidate filtering avoids repeated public projection reads on neighboring sprites; matching sprites still use the original public getter and all original checks. Full scalar reference and fail-closed fallback unchanged. No change to renderer activation/door visibility (separate #473). No gain claimed before hardware.

Host oracle checks all 1024 exact tiles at capacity, dense duplicates/all 16 local tiles, moved/unlinked/new sprites, index511, sentinel, scope expiry and getter failure. Historical P1 inverse removes complete indexed wrapper, no new historical changes needed. CI pending; local firmware not built. Test normal esp32-cyd slot05 and optionally slot04 Entrance around doors and crowded monster turns; compare exact world hashes where matched, order, continuation commits and audio/RAM. Fresh Entrance start still worth checking separately. No merge.


## CYD PASS — 2026-11-27

Candidate `6089cd38755e70614aab12b2b238cdaa9189902a` (contextual attribution, SHA absent from Serial); [PR CI 45914961545](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45914961545) SUCCESS, including normal classic firmware, sprite/line index host oracles and PAK host oracle. Capture platformio-device-monitor-261127-011823.log, 207455 bytes, 1417 splitlines, SHA256 01975e11268f9e1193cb3fd8095745cfd55998ef0c6567fa4320d6e66451e019. Sector1 slot05 V11 arena82d2ee25, player0656c75e initial pose1056,736/0. 23/23 ordered turns,105 delivered,37/37 Phantom continuation plans/commits,20 arms (18 COMPLETE,2 early attacks),14 historical subtype10 defers,15 combat-input blocks. Latest sampled movement 56 calls/68 frames, wall10016750us/frame7158752us/residual2857998us; first planner274200us/56, continuation707227us/23; line builds79 failed0. Fast-mode counters are not live differential evidence. Cache18088B/15360B/256, preaudio69668B, post-ring48892B, gameplay48828->48748B, shapeData/mediaTexels NULL. Sector1 music prestart ready1 failClosed0; 30 SFX played, zero rejected/overflow/cursor gap/drop/underruns/recovery, max publication gap431ms, three intentional handoff discards at exit. Barrel chain two blasts, sprite183 death and SFX5095; clean return to menu checkpoint unchanged saveWrite=no. No fatal/FAILED/REPLAY-MISMATCH. Entrance not exercised, no controlled timing claim, #473 unresolved. PASS scoped to observed non-regression. Same draft branch, no merge.



---

<a id="record-a89dcaf37cddf742"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3F_PENDING_CYD.md:1`

# PERF-GAME-P3f — bounded small PAK lookup (pending CYD)

Same draft PR #472 and branch agent/esp32-perf-game-p3. P3e hardware PASS candidate 6089cd38755e70614aab12b2b238cdaa9189902a, docs-only 6bb6d99f15ffb6ed9d3d9f4c1e944a288b4c065c. Main 3e5164f9128633d71bd5072e5561ae7943996754.

P3e trace shows 207–245 range hits on many early frames and 300+ on crowded poses, while small lookup still scans up to 256 descriptors. Sort the existing small descriptor prefix by exact (absoluteOffset,length), stable for equal keys; lower bound lookup <=9 binary iterations plus final equality check, large lookup still <=7. Upper bound insertion shifts up to 255 eight-byte descriptors on a miss instead of <=7; no payload movement, allocation, owner size, cache capacity, admission, eviction order, recycling, backing or counters change. This is a hit-path comparison bound, not an established speedup; churn may offset it. Existing independent full-scan host oracle now verifies sorted order, nonoverlapping payload offsets, reverse full capacity, exact misses, stable duplicate keys, same offset/different lengths and record-full recycle in addition to 3000 mixed operations, byte identity, physical read delta, large eviction and source probe isolation. No changes to gameplay, renderer visibility (#473), RNG, audio or LCD presentation.

CI pending at push; no local firmware build claimed. Consolidate hardware checks by meaningful batch where CI proves exactness. For next normal esp32-cyd test: slot05 crowded sector then move/rotate/attack, compare matching frame hashes and PAK read counters, audio and memory; fresh Entrance only at consolidation or if relevant. No merge.

## CYD PASS — 2026-11-27

Candidate e428d4830bf5d5c292ec099b4b0e3c7c13bbf4ce (contextual attribution, SHA absent in Serial), push CI 45916435933 and PR CI 45916441204 SUCCESS. Capture platformio-device-monitor-261127-013207.log, 185711 bytes, 1288 splitlines, SHA256 062e67b8e977bdac27c426bc33b55863ace9bde72ad9de6bd664d157c6fa2c50. Sector1 slot05 V11 initial arena82d2ee25 player0656c75e pose1056,736/0. 19/19 ordered turns including 3 delivered0, 112 delivered, 16 Phantom chains complete and 32/32 continuation plan/commit; 16 historical subtype10 defers, 10 combat input blocks. Latest sampled P1 movement91 calls/93 frames wall11456368us frame8208354us residual3248014us; first planner470807us/91, continuation645377us/26; aiGoalPlan316013us/91 and89768us/26, 117 line builds failed0. Fast counters not live differential. P2CLEAN112 renders/103 rejectedBoth/32 continuations/13 skips/unknown0. Cache18088B, payload15360,256 slots, preaudio69668B, ring48892B, in-game48828->48788B, NULL shapeData/mediaTexels. Sector1 audio ready1 failClosed0; 16 SFX played zero rejects/overflow/cursor gaps/drop/underrun/recovery; max publish gap426ms, three intentional handoff discards at exit. Barrel two blasts, killed sprites202 and183, both death cues5101/5095 played. Door311 4 frames committed. Clean menu exit saveWrite=no checkpoint unchanged; no FATAL/FAILED/REPLAY-MISMATCH. Five wall boundary witnesses. Warm frame 29013527 40300us, first midpoint82959us. No paired P3e timing corpus available here; no causal gain claim. Entrance not tested, #473 unresolved. PASS scoped to observed gameplay; no merge.



---

<a id="record-fa35ecd49c83abe7"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3G_PENDING_CYD.md:1`

# PERF-GAME-P3g — plane row last-slot reuse (pending CYD)

Same branch agent/esp32-perf-game-p3 draft #472; P3f CYD PASS e428d4830bf5d5c292ec099b4b0e3c7c13bbf4ce, docs-only 010b24fe981ba479ac48ded281d13f4c15e59f24. Main 3e5164f9128633d71bd5072e5561ae7943996754.

Every composed 160x80 viewport performs 12800 plane samples. Prior spanPlane calls descriptor lookup and up-to-six-slot LRU search for every pixel. Within a row, reuse the descriptor and exact acquired slot when consecutive pixels share the same logical ID; no other cache access intervenes. Every hit still advances the unsigned clock with original wrap-to-one, updates exact slot lastUse and cacheHits, samples identical coordinates/nibble/palette, and counts pixels. Different logical ID (including aliases of a payload with different palette) takes original lookup/acquire path. Only three row-local scalars/pointers, no persistent storage or allocation, no new lease or eviction policy, no render skipping, no game/RNG/audio/LCD changes. No measured speedup claim.

New CI host oracle extracts actual production span, descriptor lookup and acquire bodies and compares against frozen P3f scalar code. Covers 1..6 leases, homogeneous/striped/random plane maps, aliases, random positive/negative/wrapping fixed-point coordinates, clock overflow, partial failures, row-boundary invalidation; exact pixels including guard regions, reads and sequence, slot contents/identity/lastUse, and stats. CI pending at push; no local firmware build claimed. Normal esp32-cyd slot05: matching initial/warm world hashes and timings, rotation, crowded and away-facing turns; compare RA2B worldUs, PAK counters, audio/heap and NULL invariants. Fresh Entrance at consolidation. No merge.

## CYD PASS — 2026-11-27 (functional; CI gate repair separate)

Candidate 8d3e0fb68a58064765180442a56b9f8cd2223c5f (contextual attribution, no build SHA in Serial). Capture platformio-device-monitor-261127-014942.log 438724 bytes, 3206 splitlines, SHA256 3857fa2d7b14a1934d9f456734a6f51995ed969638afb067c19d4029e1fa74f7. Fresh Entrance then load slot05 Sector1 V11, identical checkpoint arena82d2ee25/player0656c75e/pose1056,736 angle0; final clean menu. Entrance 34 zero-active begin routes (no COMPLETE required), 21 nonzero completed turns/25 delivered; Sector1 21/21 complete/138 delivered; 33 Phantom chains, 32 COMPLETE and 1 early attack, 65/65 plans/commits. 17 historical subtype10 defers, 9 combat input blocks, 8 committed door animations, 143 latest sampled spatial line builds/0 failed. Fast counters not live differential. No fatal/FAILED/REPLAY-MISMATCH. Entrance 37 SFX, Sector1 22; zero rejects/overflow/cursor gap/drop/underrun/recovery, max publish gaps 469/425ms. Cache18088B unchanged, payload15360B,256 entries; Entrance preaudio68916B and ring48140B, gameplay47264->43652B after lazy dialog/topology/other owners; Sector1 preaudio69668B and ring48892B gameplay48828->48748B. shapeData/mediaTexels NULL. Entrance warm world16162us/full35312us; Sector1 warm world13617us/full31843us vs P3f 21268/40300us at same checkpoint, different cache reads (12/14404 vs14/14748B), ambient frame hash differs; not a controlled A/B. RA2B emission capped before second map, no direct second-map world hash witness. #473 sprite286 activation and door87/event50 absent; not resolved. Both CI runs 45917671145 and 45917678166 failed old SDL-F28 frozen-body guard before new P3g oracle; repair exact inverse while keeping original historical blob hashes, no production changes. CI validation remains pending until rerun. No merge.



---

<a id="record-f9f5034eca244b80"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3H_PENDING_CYD.md:1`

# PERF-GAME-P3h — exact plane descriptor collection and native row step (pending CYD)

Same branch agent/esp32-perf-game-p3 draft #472. P3g material candidate 8d3e0fb68a58064765180442a56b9f8cd2223c5f; CI historical F28 gate repair + hardware record 2ae5bf317edafb1f376ab13819291000a3bc2630; no firmware change in that repair. Main 3e5164f9128633d71bd5072e5561ae7943996754.

The plane renderer previously scanned up to 24 descriptors for each of 2048 map cells at every composition. Replace only membership checks with a 32-byte local bitset, preserving first appearance order, all 8-bit IDs, descriptor initialization and 24-entry capacity failure. No persistent RAM or new heap allocation; 32B transient stack plus row helper. At guaranteed native width160, nonnegative projected <= INT32_MAX/2, exact nested floor division simplifies to floor(projected*2/5); no 64-bit division for supported native inputs. All other inputs keep the original expression, and camera, sampler, palette, LRU/reads, row cadence, RNG/audio/LCD unchanged. No claimed hardware timing gain.

Existing real-body P3g host oracle extended with 512 collection cases (capacity/failure/order/all descriptors) and exhaustive 131073 positive row-step values, four overflow-boundary cases and widths1..320 fallback. Historical F28 inverse applied in reverse order, P3h then P3g, with original blob hashes untouched; exact full-file inverse verified before commit. Both P3g CI runs previously failed guard before host oracle; new CI required. No local firmware build or host execution claimed. Next test normal esp32-cyd, slot05 only, no need to replay fresh Entrance; compare warm worldUs and counters, rotations and one enemy turn. No merge.

## CYD PASS — 2026-11-27

Candidate 9740459896dc30a753c9322f2e109937139134a1 (contextual firmware attribution; Serial does not carry SHA). Capture platformio-device-monitor-261127-015948.log, 204609 bytes, 1399 splitlines, SHA256 cac8d7e823b1ee38d309fec9446009a152dee95e14918fcc12ad43eb791bc1b5. Both GitHub Actions runs 45919521866 and 45919516437 completed success, including P3g/h oracles and historical F28 guard. Sector1 slot05 V11, arena82d2ee25 player0656c75e pose1056,736/0. 20/20 completed ordered turns (5 zero-delivery),135 delivered; 30 Phantom arms,29 COMPLETE+1 early attack,58/58 continuation plans/commits;15 known subtype10 defers and15 intentional combat input blocks. Latest sampled 99 movement calls/114 frames wall13780720us frame9117344 residual4663376; first planner508885us/99, continuation1382829us/42 (32.92ms/plan), continuation aiGoalPlan247186us/42 (5.89ms/plan),141 line builds zero failures; fast counters not differential. P2CLEAN160 renders/133 rejectedBoth/58 continuations/17 skipped/unknown0. Cache18088B unchanged payload15360/256 entries, preaudio69668, postring48892, gameplay48828->48788. shapeData/mediaTexels NULL. 20 SFX played zero reject/overflow/gap/drop/underrun/recovery, max publication gap426ms,3 intentional handoff discards. Clean menu exit saveWrite=no; no FATAL/FAILED/REPLAY-MISMATCH. Three boundary-inline witnesses. Warm frame5be4ac6c world72b6ec8e worldUs13224 total31840 physical13/14740B; P3f warm world21268 total40300 same checkpoint but different cache and ambient. P3h first midpoint74623us. Worst frame254932us sprite166109us on activation8. No controlled A/B or new Entrance witness. Next focus residual continuation and synchronous UART diagnostic cost, preserving failure diagnostics and parity. No merge.



---

<a id="record-182e754674b7135f"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3I_PENDING_CYD.md:1`

# PERF-GAME-P3i — bounded continuation UART diagnostics (pending CYD)

Branch agent/esp32-perf-game-p3, draft #472. P3h material/CI PASS 9740459896dc30a753c9322f2e109937139134a1; docs-only 3791853ed34b1e50c587cec5b5e28cc1dcbc06af. Main 3e5164f9128633d71bd5072e5561ae7943996754.

At 115200 baud (8N1 ~11520 bytes/s), a 280-byte successful continuation PLAN log can occupy ~24ms of wire time. P3h measured 32.92ms/continuation planner, of which aiGoalPlan 5.89ms; UART buffering can move cost between phases, so no causal attribution or speedup claimed before CYD. Reduce routine PLAN and COMMIT text at INFO while keeping one line per transaction, sprite, ordinal, source/dest tile, RNG calls, all three position fingerprints, rollback witness. Keep original detailed lines verbatim at TRACE, route two source TRACE-BLOCK diagnostics to existing DRPG_LOGT. AI14PLANE summary and all DEFER/FATAL/RNG-boundary/attack/complete logs unchanged. No gameplay computation, transaction, ordering, RNG, render, LCD, audio, allocation or persistent owner changes. Normal build still INFO; trace/bringup full diagnostics. Exact source inverse checked against P3h before commit; SDL-F26 historical blob unchanged, inverse applied before earlier history. No local firmware build claimed; GitHub CI required. Normal esp32-cyd slot05 focus on several away-facing enemy turns, compare PERFGAMEP1D continuation-planner and publisher residual; check PLAN/COMMIT counts and FNV before=after, audio and heap. No merge.

## CYD gameplay/perf PASS, audio caveat — 2026-11-27

Capture platformio-device-monitor-261127-020601.log, 499766 bytes / 3812 splitlines, SHA256 9072bec6555ae9b6c628c5d2c38652c603da73f565d4852522485ff0ca16d01b; candidate b722fb6261781812808a373ba332437b22f46e12 contextual attribution corroborated by compact PLAN/COMMIT. Both CI runs 45920255933 and 45920251970 success. Same Sector1 slot05 V11 arena82d2ee25 player0656c75e pose1056,736/0. 73/73 complete ordered turns, 653 delivered, 137 Phantom arms (136 COMPLETE, 1 early attack), 273 plans/commits with all before/after FNV equal, 71 historical subtype10 defers, 60 combat blocks, nine boundary-inline witnesses. No FATAL/FAILED/REPLAY-MISMATCH. Latest periodic 643 movement calls/685 frames wall72250750us frame53877032 residual18373718; 269 continuation planners 3901803us (14.50ms vs P3h 32.92ms/42); aiGoalPlan1005304us/269 (3.74ms vs 5.89ms); continuation publisher residual1511298us/269 (5.62ms). 912 line builds zero failed, fast counters not differential. P2CLEAN688 renders/618 rejectedBoth/271 continuations/145 skipped/unknown0. Cache18088B payload15360/256 entries, preaudio69668/postring48892, gameplay48828->48788->46208->44244 after extended dialog/gameplay; stable 44244 at end, shapeData/mediaTexels NULL. Warm world72b6ec8e world13494us total31113us. Audio: zero music underruns/recoveries, max publish gap447ms, four >90us ISR gaps, 58 played, two rejected/audible drops, zero FIFO overflow/cursor gap, three handoff discards. Both SFXGEN reader-caught-up immediately after dialog resume (event67 id5108 22391/23814; event62 id5078 15971/21609), existing issue #382; no claim P3i caused it. Clean menu exit saveWrite=no. Long run not paired A/B; measured phase improvement consistent with UART cost reduction. No merge.



---

<a id="record-fca26b19eff4d519"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3J_PENDING_CYD.md:1`

# PERF-GAME-P3j — one canonical line-state admission per spatial build (pending CYD)

Same branch agent/esp32-perf-game-p3, draft #472. Main 3e5164f9128633d71bd5072e5561ae7943996754. P3i gameplay/perf pass b722fb6261781812808a373ba332437b22f46e12; docs-only da0b0c205e038dcb17e76db98de2071d1c918619; audio caveat tracked #382.

P3i long Sector1 run sampled 912 builds and 448 BSP lines. Old geometry index calls EspMapLineState_getOpen for every line even though it never uses the open bit. Real getter is pure: same EspMapLineState_isReady() guard, non-null output, index < lineStateView.lineCount, then a resident bitGet. On the synchronous immutable build scope, success at greatest index implies success at every smaller index. Move this admission to a single greatest-index call after the existing nonzero/capacity guard, retaining all public projected geometry reads, tile callback, link order, packed links, per-query current openness and failure fallback. No direct base geometry access, no cached stale state, no changes to RNG, collision semantics, frame/audio, RAM owners or allocation. Removes 447 redundant open reads per Sector1 build (~407664 over the 912 sampled builds); wall-time gain unmeasured. The real owner readiness and count invariants are unchanged. If geometry fails the index still remains inactive.

Extend existing host oracle to model real resident getter readiness/bounds, assert one open admission vs 448 geometry reads, no geometry reads on owner not ready/short count, singleton and empty maps, preserve exhaustive tile order/rebuild/projection/capacity checks. The previous artificial arbitrary-index getter error is replaced by the real bound failure. No firmware or host local execution claimed; CI required. Test normal esp32-cyd, slot05, activate enemies then move away; compare first/continuation planner phases and line builds, no new full replay required. No merge.

## CYD + CI PASS — 2026-11-27

Capture platformio-device-monitor-261127-021733.log, 240163 bytes / 1753 splitlines, SHA256 8bf8d17a01e74231dce954fe8b64f4d1acd08a972f2785958eed29df1f974672. Candidate 3bbfc0d0847a6df10224d8a428c058b69a14db8b attributed by test context, CI 45921156138 and 45921150618 both success. Different checkpoint: Sector1 slot10 V11 arena82d2ee25 player3d841e95 pose416,1312/0, topology restored 71 tracked exact, one transformed crate. 48/48 ordered turns complete, 86 delivered, 14 Phantom arms (13 COMPLETE, 1 early attack), 27 plans and commits, all 27 position FNV rollbacks exact. 10 historical subtype10 defers, 11 intentional combat input blocks, 9 door animations completed, 4 inline-boundary witnesses. Latest periodic 85 movement calls/89 frames wall9425861us frame7258545 residual2167316; first planner445632us/85, continuation286211us/27 (10.60ms vs P3i 14.50ms/269), aiGoalPlan91663us/27 (3.39ms), continuation publisher residual232185us/27. 112 index builds zero failed, fast counters not differential. P2CLEAN80 renders/55 rejectedBoth/25 continuations/10 skips/unknown0. Cache18088B payload15360/256 entries, preaudio69668, postring48892, gameplay48828->48748. shapeData/mediaTexels NULL. Warm frame3811ddde world605eb36f world12925us total24741us, not paired with slot05. Audio 41 played, zero rejected/overflow/cursor gap/drop/music underrun/recovery, max publish gap449ms, zero >90us ISR gaps, three handoff discards. Barrel89 blast killed sprite8 and played 5101; direct death sprite7 played5091. Clean menu exit saveWrite=no checkpoint unchanged. No FATAL/FAILED/REPLAY-MISMATCH. No paired speedup attribution. No merge.



---

<a id="record-14c3144540e341ba"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3K_PENDING_CYD.md:1`

# PERF-GAME-P3k — normal-profile chain and CROSS diagnostics (pending CYD)

Same branch agent/esp32-perf-game-p3, draft #472, main 3e5164f9128633d71bd5072e5561ae7943996754. P3j CYD/CI PASS 3bbfc0d0847a6df10224d8a428c058b69a14db8b; docs-only 9836282689af8605bbd6da4dcd0c84d92d8dce86.

P3i demonstrated reduced continuation UART overhead, P3j measured 10.60ms/continuation on a different checkpoint. P3k bounds routine successful chain ARM and full COMPLETE logs at normal embedded INFO: keep chain/sprite/subtype/first tile, completion goal/tile/distance/sameTurn/additionalRng; PLAN/COMMIT and rollback FNV unchanged. Early no-move completion, attack, failure, defer, and RNG-boundary witnesses unchanged. CROSS per-sprite/per-frame verbose accounting is TRACE-only on embedded builds: all four billboard raster calls, stats consolidation, pixels, draw/near/clip accounting unchanged. TRACE and host retain previous text exactly. P3j log had 14 ARM, 13 COMPLETE, 15 CROSS; earlier slot05 scenes had many more repeated CROSS records. No frame/AI/RNG/owner allocation or persistent RAM change. No measured gain claimed for P3k. Historical inverses checked against exact P3j file content, frozen original blob hashes unchanged; CI runs historical gates. Normal esp32-cyd test slot05 mass wake, turn away and advance; count chain arms/complete/attack/plan/commit and inspect audio/heap, same checkpoints optional. No local firmware build claimed. No merge.

## CYD + CI PASS — 2026-11-27

Capture platformio-device-monitor-261127-084414.log, 193716 bytes / 1428 splitlines SHA256 e49c7eed1f933a06bf7f2593065b77e6c58a7e3a6fdadcb3de98c6522c7e4a91. Candidate 11d739a06308323aa774613d22eacde0ebbf34bf, compact ARM/COMPLETE and zero CROSS match normal profile. CI 45922104604 and 45922098916 success. Sector1 slot05 V11 arena82d2ee25 player0656c75e pose1056,736/0. 19/19 ordered turns, 135 delivered, 30 Phantom arms (29 COMPLETE, one early attack), 59/59 plans and commits and exact position rollback FNV, 15 historical subtype10 defers, 12 intentional input blocks, two regular door completions, three boundary-inline witnesses. Latest periodic 108 movement calls/121 frames wall12391012us frame9167385 residual3223627; first planner565407us/108, continuation582330us/47 (12.39ms), continuation aiGoalPlan168846us/47, publisher residual443261us/47. 155 index builds zero failed, fast mode not differential. P2CLEAN144 renders/130 rejectedBoth/57 continuations/21 skips/unknown0. Warm frame5be4ac6c world72b6ec8e world13398us sprite6563us total26234us physical8/14344B; P3i total31113us, different cache/ambient, no paired speedup attribution. Cache18088B payload15360/256 slots, preaudio69668 postring48892, gameplay48828->48788, shapeData/mediaTexels NULL. 21 SFX played zero reject/overflow/gap/drop/music underrun/recovery/ISR gaps over90us; max publication433ms, three intentional handoff discards. Clean menu exit saveWrite=no checkpoint unchanged. No FATAL/FAILED/REPLAY-MISMATCH. No merge.



---

<a id="record-084d6b54a6525da6"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3L_PENDING_CYD.md:1`

# PERF-GAME-P3l — native topology refresh CPU (pending CYD)

Same branch agent/esp32-perf-game-p3 / draft #472. P3k hardware/CI PASS, docs-only d31252462bae7e53e2a5a017d2650a92b03a2abb. Last sampled P3k 108 movement calls, 121 frames, 3.22s non-frame residual; continuation publisher 443261us/47 residual. Topology refresh is called after every successful prepared relink and rollback and script show/hide/restore; Sector1 scans 278 sprite records and hashes 1946 bytes + two link-order bytes per refresh. P3l keeps full recomputation, but accumulates six counts in local scalars and publishes each once; stateHash uses eight exact FNV-1a byte steps per loop, scalar tail, identical seed/next-order suffix, no alignment assumption. No new persistent owner or allocation, no mutation order, projection, RNG, save layout, rendering or gameplay change. Full refresh remains even on malformed-but-accepted prepared data: no assumed constant flags or cached hash. Added real-source C differential oracle with frozen scalar reference, 0..7168 byte lengths, unaligned, null hash, 0..1024 sprites and repeated byte mutations, exact full view comparison. CI and hardware pending; no local ESP32 build claimed. Test slot05, mass wake, turn away, several moves; door/show/hide and save restore remain valid if encountered. No merge.

## CYD + CI PASS — 2026-11-28

Capture platformio-device-monitor-261128-085836.log, 251296 bytes / 1889 splitlines SHA256 ee501ca28870de70d471bf1a6cb6447f885a5392a0f728b9dd45bf42e3a837b1. Candidate 213d912337b019ff4fd1ea46ef2cb86f5aee3ae4, CI 45961975414 and 45961968962 success. Sector1 slot05 V11 arena82d2ee25 player0656c75e pose1056,736/0. 40/40 ordered turns (4 zero-delivery), 269 delivered; 45 Phantom arms and COMPLETE, 90/90 continuation plans/commits and exact position rollback FNV. 36 historical subtype10 defers, 16 combat input blocks, 4 regular door completions, 8 boundary-inline witnesses. Latest sampled movement 269 calls/287 frames wall29641232us frame23342676 residual6298556; first planner1375751us/269, continuation895409us/90 (9.95ms), continuation aiGoalPlan300023us/90, publisher residual745100us/90. 359 line builds zero failed, fast mode not differential. P2CLEAN272 renders/211 rejectedBoth/86 continuations/30 skips/unknown0. Warm frame29013527 world72b6ec8e world13153us total27623us physical14/14748B, same full hash as P3f warm but different binary/timing and ambient/route for other samples. Cache18088B payload15360/256 entries preaudio69668 postring48892 gameplay48828->48788 shapeData/mediaTexels NULL. 30 SFX played zero reject/overflow/gap/drop, zero music underrun/recovery, max publication410ms, one ISR gap over90us, three intentional handoff discards. Barrel two blasts and sprite183 death cue5095 played. Clean menu exit saveWrite=no checkpoint unchanged. No FATAL/FAILED/REPLAY-MISMATCH. No paired speedup attribution, no Entrance witness, no merge.



---

<a id="record-f786f30008ccf5d8"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3M_PENDING_CYD.md:1`

# PERF-GAME-P3m — sprite bounds-only scratch initialization (pending CYD)

Same agent/esp32-perf-game-p3, draft #472, P3l CYD+CI PASS docs-only 2901dd057046f0f4a71e6033b080746e6602689d. P3l 269 movement calls, 287 frames, 29.64s wall / 23.34s frame / 6.30s residual; frame phase remains dominant. Sprite decoder loadFrameBounds previously cleared all Frame bytes (palette 32, prefix 130, mask 512, texels 2048 plus scalar header/padding) even on bounds-only rejection. P3m clears only offsetof(Frame,palette), avoiding at least 2722 bytes of unnecessary writes per admitted bounds decode. Successful loadFramePayload overwrites full palette, prefix[0..width], maskBytes, packedBytes; consumers use these bounded ranges, failure never draws; CROSS retains same frame within group, no persistent cache. All PAK reads, checks, clip rules, pixels and stats unchanged; no allocation/owner size change. Oracle extracts actual bounds/payload and structs; compares frozen full-clear reference with poisoned scratch, 4096 width/height combinations, injected read failures, invalid dimensions, exact live bytes, stats and read counts. Frozen SDL-F28 hash unchanged via exact inverse. No local target build claimed. CI and hardware pending. Test normal esp32-cyd slot05, mass wake and turn away, fire/monster/barrel/pickup if convenient; inspect pixels/FNV and audio. No merge.


## CYD non-regression PASS — 2026-11-28; initial CI FAIL (host fixture)

Capture platformio-device-monitor-261128-090946.log, 235378 bytes / 1777 splitlines SHA256 766a9a04b3860179a4aa9e023474510c307bc2e1ea71c8ade2c78817e0c7bca7. Candidate 6c98e9be012c3ed11f57d642b6dac4c640aad9ed (contextual attribution; no firmware SHA printed). Sector1 slot05 V11 arena82d2ee25 player0656c75e pose1056,736/0. 31 begins, 30 normal COMPLETE (234 delivered), one intentional terminal player death. 53 Phantom arms, 52 COMPLETE and one early attack, 104/104 continuation plans/commits and exact FNV rollback; 26 historical subtype10 defers, 12 combat-input blocks, 2 door completions, 6 boundary-inline witnesses. Last periodic sample 180 movement calls/203 frames wall21803170us frame16583225us residual5219945us (76.06% frame); continuation planner957370us/78 (12.27ms), aiGoalPlan277304us/78, publisher residual744816us/78. 258 index builds zero failures, fast mode not differential. P2CLEAN256 renders/206 rejectedBoth/97 continuations/36 skips/unknown0. Warm frame29013527 world72b6ec8e world15139us sprite8037us total29563us physical20/22980B. Cache18088B preaudio69668 postring48892 gameplay48828->48788->48748 after combat. NULL invariants. 31 SFX played, zero rejected/overflow/gap/drop/underrun/recovery, zero ISR gaps >90us, max publication350ms, three intentional handoff discards. Lethal barrel commits, death menu MAIN exit, resident empty, saveWrite=no checkpoint unchanged, menu music resumes. No FATAL/FAILED/REPLAY-MISMATCH. No paired speedup attribution or Entrance witness.

Initial push CI 46124009380 and PR CI 46124013867 both failed. PR job 140914512881 failed FIRE-VIS-P1 extracted C fixture: missing <stddef.h> for offsetof introduced in P3m. This is a host harness compilation defect, not evidence of a target failure; the new P3m oracle was not reached in that run. No combined CYD+CI PASS yet. Post-test documentation only in this commit; fixture correction follows separately. No merge.



---

<a id="record-a92dd3f15a843544"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P3N_PENDING_CYD.md:1`

# PERF-GAME-P3n — bounded sprite mask run search (pending CYD)

Same agent/esp32-perf-game-p3, draft #472, main 3e5164f9128633d71bd5072e5561ae7943996754. P3m CYD non-regression PASS recorded at 3ad88e98a51e80022a5ba4c69745d81f089bee22; initial CI failed because extracted FIRE-VIS fixture omitted stddef.h. Harness-only fix 9766f46965ca7d5abe92bb937c017a15a1a25d1e. P3m historical inverse also needs to precede P2s exact decoder anchor, so move it into shared inverse entry rather than SDL-F28 after P2s; frozen hashes unchanged.

P3m periodic sample 180 movement calls / 203 frames, 21.80s wall, 16.58s frames (76%). P3n changes only EspNativeSpriteMask_runEnd: XOR byte with polarity, shift away already traversed bits, skip homogeneous remainder, otherwise locate first difference with immediate mismatch guard and bounded 4/2/1 search, clamp to height. No extra buffer/table, no next-byte prefetch, no change to payload, prefix, stats, projection, clip, palette/blend, visibility, gameplay, RNG, read policy or ownership. Existing exhaustive real-header mask oracle covers all 65536 two-byte patterns and heights 1..16 plus randomized and homogeneous columns up to 64, all rows and both polarities. Independent local C reproduction of exact new helper passed 29,802,496 comparisons against per-bit reference (not a repository checkout or target build). Existing FIRE-VIS raster oracle still required. Target CI and hardware pending, no speedup claim.

Test normal esp32-cyd, slot05 Sector1: face mass enemies and fire, rotate away and advance, pickup/dialog if encountered, then return menu. Inspect opaque/additive sprites for missing pixels, transparency or clipping; exact FNV rollback, audio and heap. No change in flash I/O this milestone; investigate redundant reads separately with lease/failure proofs. No merge.

## CYD + CI PASS — consolidation P3b–P3n, 2026-11-28

Candidate 31277b70e4cf29c1149aeef21ba9a6efc4f25e28 (contextual attribution; SHA absent from Serial), CI push 46124985875 and PR 46124991136 SUCCESS, including P3m fixture/history fixes. Log platformio-device-monitor-261128-091934.log, 381251 bytes / 2975 splitlines, SHA256 e1cea57eb46cd3ac05e8f80c054a8ed5240bd11bf2bc3652ccdcdb93204cd6e3. Sector1 slot05 V11 arena82d2ee25 player0656c75e: 34/34 ordered nonempty-prefix turns (4 zero deliveries), 270 delivered, 60 Phantom arms/complete, 120/120 plans/commits and exact FNV rollbacks, 30 historical subtype10 defers, 8 intentional combat blocks. Last periodic 252 movement calls/286 frames wall29021363us frame21903764us residual7117599us (75.47% frames); continuation planner1414710us/112 (12.63ms), continuation publisher residual966805us/112; 364 index builds zero failures (fast mode, not differential). P2CLEAN304 renders/278 rejectedBoth/118 continuations/51 skips/unknown0. SMALL-WARM frame29013527 world72b6ec8e total29634us sprite8287us, same hash as P3m, not controlled timing A/B. Sector1 48 FIREVIS presents all four phases; first crowded frame281273us sprite197423us, subsequent warm sprite13–38ms. Sector1 heap8 preaudio69668 postring48892 steady48828. Second session fresh Entrance 26 empty-prefix turns (no COMPLETE by contract), preaudio68916, minimum ALIVE heap8 43692, HEADROOM_OK. Both cache18088B and NULL invariants. Across both sessions 12 regular door completions, 10 pickups, 15 boundary-inline witnesses, 37 SFX played (26+11), zero rejects/overflow/gap/drop/underrun/recovery, zero ISR gaps >90us, max publication428ms, six cumulative intentional handoff discards. Two clean resident resets and menu exits saveWrite=no checkpoint unchanged. No FATAL/FAILED/panic/WDT/REPLAY-MISMATCH. User reports gameplay playable again and requests consolidation then continuation. No exhaustive legacy gameplay parity or new SAVE proof, no matched performance benchmark, #473 and #382 not closed. Post-test changes docs-only.



---

<a id="record-6a596702f73d473a"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4A_PENDING_CYD.md:1`

# PERF-GAME-P4a — sprite decode count and scratch writes (pending CYD)

Prepared from the exact P3b–P3n docs-only consolidation HEAD d67526a38f3202c9ef8ede02c19281f86bfd71d1 (PR #472 code 31277b70e4cf29c1149aeef21ba9a6efc4f25e28 CYD+CI PASS). If #472 is still awaiting required CI, this is a stacked experimental branch only; reconcile with actual main after merge before any P4 PR. No changes to #472 or main.

P4a groups two decoder-local CPU changes. Count complete groups of four mask bytes with 32-bit SWAR, explicit byte assembly, existing scalar remainder and padding mask; no read outside the validated column. All widths/heights and prefix semantics unchanged. Existing real-header exhaustive run/count oracle extended with 1,048,576 randomized unaligned/tail count comparisons. Separate local C reproduction of the same count algorithm passed 16,777,216 comparisons with UBSan, not a firmware build. Skip clearing the Frame member when allocating SpriteWorkspace; all other bytes cleared exactly as before. P3m live-payload poison oracle applies; draw paths consume Frame only after successful bounds/payload, CROSS reuse after successful first load, no retained frame. Frozen historical source fingerprints preserved via exact inverse before P2a. No new allocation or persistent memory, no changes to PAK reads, pixel rules, gameplay, audio, RNG, visibility or transactions. No speedup claim.

Sector1 cold crowded sprite phase 197423us vs warm 13–38ms; physical flash time 33259us in the entire cold frame, so physical read time alone cannot explain it. Next investigate the CPU/cache/activation split with targeted measurement rather than speculative broad cache changes. Normal esp32-cyd, slot05 crowded fire/monsters, turn away, pickup, return menu. CI and combined CYD pending. No merge of P4.

## CYD + CI PASS — 2026-11-28

Candidate 5118abe6a7ac68f402a6586e6664887c00e75370 (contextual SHA; Serial does not print firmware SHA), push CI 46125967490 SUCCESS. Capture platformio-device-monitor-261128-093529.log, 208863 bytes / 1594 splitlines SHA256 efc2d53b14cb232dee68a8ff06addbce305eda9b0b2598cf574ca5735a9ed1c6. Sector1 slot05 V11 arena82d2ee25 player0656c75e. 28/28 turns COMPLETE, 216 delivered, 48/48 three-goal chains, 96/96 plan/commit and exact position FNV rollback, 24 historical subtype10 defers, 11 combat input blocks, 5 pickups, 2 regular door completions, 4 boundary-inline witnesses, 48 fire presents. Last periodic movement sample 180 calls/212 frames wall23055418us frame17723380us residual5332038us; continuation planner965273us/80, aiGoalPlan282099us/80, publisher residual749192us/80. Index 260 builds failed0 (fast mode), P2CLEAN240 renders/190 rejectedBoth/90 continuations/31 skipped/unknown0. Warm world72b6ec8e, sprite7784us total29389us 17/22624B; cold crowded frame10 total281220us sprite197019us physical197/64969B flash35547us, 10 new activations. Cache18088B preaudio69668 postring48892 steady48828. 17 SFX played zero reject/overflow/gap/drop/underrun/recovery, zero ISR gaps >90us, max gameplay publication495ms, 3 intentional handoff discards. Clean exit resident empty saveWrite=no checkpoint unchanged. No FATAL/FAILED/panic/REPLAY-MISMATCH. No paired speed claim, no Entrance witness. PR #472 merged at 061669e1fd04558d108da9c773ab8c829f8152cd, verified tree identical to prior P3 docs head d67526a38f3202c9ef8ede02c19281f86bfd71d1. Replay P4a on exact main tree with identical firmware; docs-only evidence added separately. No P4 merge.



---

<a id="record-608655a44437051d"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4B_PENDING_CYD.md:1`

# PERF-GAME-P4b — compact activation witnesses (pending CYD)

Same agent/esp32-perf-game-p4, P4a CYD+CI PASS documented at abf88f88bfa1e86ad5eacf090eaa4752c29fe1a3; exact main 061669e1fd04558d108da9c773ab8c829f8152cd. P4a cold crowded frame10 total281220us, sprite197019us, flash35547us across all frame phases. Ten synchronous MONSTERACT ACTIVE log lines precede it; at 115200 8N1 the old verbose lines consume substantial UART wire time. This is a hypothesis, not measured blocking attribution. P4b shortens only INFO/DEBUG activation success records, retaining tag, sprite, subtype, tile, activeCount and activationOrder; TRACE retains full old text, failure witnesses unchanged. No change in mutation, ordered prefix, RNG, sound, visibility, cache, allocation or frame policies. Real gate host fixture verifies 64 ordered successful records (duplicate is silent), restore exactness, capacity and out-of-range fail-closed, final state FNV and equal failure witnesses across INFO/TRACE. Hooked into existing monster_log_policy_host.py. No target/local build claimed; CI and CYD pending. Test slot05, first mass activation from same pose, compare RA2B seq cold frame, audio, activeCount/order, subsequent turns and return menu. No merge.

## CYD + CI PASS — 2026-11-28

Candidate 2a270a2fe4731a9d2dcf149627d415580325c14d (contextual SHA; Serial does not emit it), push CI 46126849048 SUCCESS. Capture platformio-device-monitor-261128-094314.log 233927 bytes / 1792 splitlines SHA256 f7917c202ce04327b1f8facc33b1c4de4aaffa9f5990aa518f4f6e541dc3e919. Sector1 slot05 V11 arena82d2ee25 player0656c75e, cache18088B / preaudio69668 / postring48892 / steady48828. Ten compact ACTIVE records same sprite IDs, tiles and ordinals21..30 as P4a. Cold frame10 same camera1184,672 angle64 and fire phase3, different door state (13 walls vs12, 6726 vs6730 sprite pixels), sprite106115us vs197019us (-46.14%), total194114 vs281220us, physical233/69127B vs197/64969B, flash39924 vs35547us. Not paired pixel-identical benchmark; strong evidence compatible with UART reduction, not isolated causal measurement. 31/31 ordered turns, 235 delivered, 55/55 chains, 110/110 PLAN/COMMIT exact rollback FNV, 28 historical subtype10 defers, 13 combat input blocks, 5 pickups, 2 door completions, 48 fire presents, 5 boundary-inline witnesses; barrel chain exercised. Last sampled movement178 calls/208 frames wall23039303us frame17563793us residual5475510us, index260 builds zero failed (fast), P2CLEAN256 renders/201 rejectedBoth/102 continuations/33 skipped/unknown0. 26 SFX, zero reject/overflow/cursor gap/drop/underrun/recovery, max publication442ms, zero >500ms, 3 intentional handoff discards. NULL invariants, clean SYSEXIT menu resident empty saveWrite=no checkpoint unchanged, no FATAL/FAILED/panic/REPLAY-MISMATCH. No new save or Entrance witness. P4b retained, no merge.



---

<a id="record-04d440d7d480710d"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4C_PENDING_CYD.md:1`

# PERF-GAME-P4c — compact ordered turn boundary diagnostics (pending CYD)

P4b CYD+CI PASS at db3a77a4e28eddfbe81e6da7bcb6e138189cc3fc. Same branch, main unchanged 061669e1fd04558d108da9c773ab8c829f8152cd. P4c removes invariant prose from BEGIN and nonempty COMPLETE at INFO/DEBUG, preserving exact turn, reason, activeCount, delivered, sameMonsterTurn and ordered fields. TRACE retains original text including empty-prefix COMPLETE; error/DEFER paths unchanged. No gameplay, RNG, geometry, audio, scheduling, memory owner or allocation change. Existing host log-policy compile/preprocessor oracle extended; frozen P1 history restored by exact inverse before older checks. In P4b capture 31 begins and 31 completes; estimated 3875 bytes saved excluding line endings, not a measured latency improvement. Normal esp32-cyd, slot05, repeated pass-turn facing active monsters then away, attack and exit. CI and CYD pending, no merge.

## CYD + CI PASS — 2026-11-28

Candidate 6b6209c261dee59ae36507e6dbea471218e52c98 (contextual SHA, not emitted by Serial), push CI 46127418305 SUCCESS. Capture platformio-device-monitor-261128-095748.log 261191 bytes / 2094 splitlines SHA256 ffc0506d508511f287e320610634a46163bca73553d52e631a2fcef69e3f29be. Sector1 slot05 V11 arena82d2ee25 player0656c75e. 41/41 compact BEGIN/COMPLETE, 4 zero delivered, 305 delivered; 73 chains, 146/146 PLAN/COMMIT with exact position rollback FNV. 37 historical subtype10 defers, 16 combat input blocks, 5 pickups, 48 fire presents, 7 boundary-inline. Barrel chain with monster death/drop and secret door exercised. Cold frame10 same camera1184,672 angle64 and world61a2c603 as P4a; sprite104611us total189762us physical194/63890B flash35676us, 10 activations ordinals21..30. Different fire phase/timing/reads; no isolated P4c speedup claim. Last periodic movement297 calls/338 frames wall35140406us frame26728635us residual8411771us (76.06% frame share); index439 builds failed0 fast, P2CLEAN336 renders/307 rejectedBoth/140 continuations/64 skipped/unknown0. Cache18088B preaudio69668 postring48892 initial steady48828, 48788 after drop. 25 SFX no rejects/overflow/gap/drop/underrun/recovery; max publication426ms, zero gaps over500ms, intentional handoff discards3. NULL invariants, clean SYSEXIT resident empty saveWrite=no checkpoint unchanged. No FATAL/FAILED/panic/REPLAY-MISMATCH. No new save or Entrance witness. No merge.



---

<a id="record-5f127a613529fead"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4D_PENDING_CYD.md:1`

# PERF-GAME-P4d — branch-reduced sprite mask run scanning (pending CYD)

P4c CYD+CI PASS documented 8ed18c90f85aa0a391bf6c431c4ee4546296bc45; main 061669e1fd04558d108da9c773ab8c829f8152cd. Same experimental branch. P4d changes only EspNativeSpriteMask_runEnd: after the existing zero-mismatch byte skip and immediate-bit exit, use unsigned lowbit isolation and nonzero __builtin_clz on GCC-compatible 32-bit unsigned targets (candidate for Xtensa NSAU), with the exact prior 4/2/1 fallback otherwise. No extra reads, alignment/aliasing assumptions, tables, allocations, new retained state or changes to mask padding clamp, sprite order, projection, palette, RNG or gameplay. No speed claim until CYD; generated Xtensa assembly not inspected. Independent local C/UBSan reproduction of the new runEnd body passed 19,922,944 comparisons over all 65536 two-byte patterns, heights 1..16, start rows and both polarities. Existing CI host oracle compiles real header; expanded with 32,768 single-transition columns across alignments/heights/polarities (all start rows). Actual firmware build/CI pending. Test slot05 cold/warm scenes, fire, pickups, barrel/drop, repeated turns facing and away; compare world/viewport FNV only when phase/state identical, time distributions rather than single frame. No merge.

## CYD + CI PASS — 2026-11-28

Candidate f25b5e91ba97849de1e4013359b469a1894073c5 (contextual SHA; not emitted by Serial), CI 46128496175 SUCCESS. Capture platformio-device-monitor-261128-100943.log 232066 bytes / 1821 splitlines SHA256 1e1d404a43f2ea2157a09ab8b5dba3ff539a0e66797e28ba132534ab7efc170f. Sector1 slot05 V11 arena82d2ee25 player0656c75e. 35/35 BEGIN/COMPLETE, 4 zero delivered, 245 delivered, 47 chains, 94/94 PLAN/COMMIT with exact position rollback; 31 historical subtype10 defers, 13 input blocks, 7 pickups, 48 fire presents, 4 boundary-inline. Barrel chain2 and monster kill, later drop exercised. Cold frame10 same pose1184,672 angle64 and world61a2c603 as P4c, different fire phase; sprite105359us total190392us physical190/62879B flash35126us. Frames7/8/9 full and viewport FNV match P4c. No isolated speed gain. Last periodic movement224 calls/269 frames wall29676942us frame23539629us residual6137313us (79.32% frame share); index312 builds failed0, P2CLEAN288 renders/213 rejectedBoth/94 continuations/14 skipped/unknown0. Cache18088B preaudio69668 postring48892 initial steady48828. 29 SFX no rejects/overflow/cursor gap/drops/underrun/recovery; max publish455ms, zero gaps over500ms, 3 ISR gaps over90us (max22578 cycles), intentional handoff discards3. NULL invariants, clean SYSEXIT resident empty saveWrite=no checkpoint unchanged. No fatal errors or panic. No fresh Entrance witness. Main now d1f25ba03688364efba753604f59aa75eb2eaadc includes separate AI14 blast changes; keep tested P4 base for isolated experiment, no main merge.



---

<a id="record-4611b4e95cd715f6"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4E_PENDING_CYD.md:1`

# PERF-GAME-P4e — batch same-texture plane LRU touches (pending CYD)

P4d CYD+CI PASS documented 7f4175b44f617e935009be3cf6ded676359817d9. Keep P4 branch base 061669e1fd04558d108da9c773ab8c829f8152cd for isolated performance test; current main d1f25ba03688364efba753604f59aa75eb2eaadc has independent blast-source changes. P4e batches the per-pixel same-logical cache hits in spanPlane into one clock/slot/stat update before every new descriptor lookup, failure return or row end. A positive int count bounds the pending increment to less than UINT32_MAX; after a successful acquire the clock is nonzero, and overflow skips zero exactly as the scalar recurrence. No new allocations, persistent memory, texture reads, palette/coordinate changes, altered LRU eviction order or gameplay/RNG changes. One local uint32_t accumulator; compiler stack impact not measured. Existing real-body P3f comparison covers pixels, partial failures, read offsets, stats and cache metadata; extend it with 96 targeted wrap and failed lookup/read cases. Exact historical inverse inserted before P3g inverse; frozen hashes unchanged. CI and CYD pending. Slot05 facing and away from monsters, rotate and move over mixed floor/ceiling textures, barrel and return menu. Compare world FNV for equivalent camera/phase and timing distributions. No merge.

## CYD + CI PASS — 2026-11-28

Candidate d4fc2fc8896759252f1d0afb1374d81f8d051d40 (contextual SHA, not printed by Serial); CI 46129434424 SUCCESS. Capture platformio-device-monitor-261128-102117.log 192665 bytes / 1473 splitlines SHA256 8bdfff045a9b30497f1efd016664e55465233e1e85a904f2fca0f31ff6aa5436. Sector1 slot05 V11 arena82d2ee25 player0656c75e. 27/27 turns, 4 zero delivered, 177 delivered, 31 chains, 62/62 exact PLAN/COMMIT rollback, 23 historical subtype10 defers, 11 input blocks, 6 pickups, 48 fire presents, 3 boundary-inline. Barrel root186 seq16 chain2 killed202+183, drop materialized. World timings P4d->P4e cold 36519->34838, small-warm15336->14171, large-warm13655->12615us; world FNV339ca85f cold and72b6ec8e warm. Same full/viewport/world at pose1184,736 angle0 (50609920/20288e4d/2b66e2ce) world17295->16415us, physical10/18440B->11/18448B. Pose1184,672 angle0 fullbc31e258 viewport4de60dc8 world80b6eaf6 world17848->16849us identical10/20480B. Cold activation world27011->26002us, sprite105359->104459us; different fire phase and world FNV so not strict parity pair. Last periodic movement156 calls/166 frames wall18504447us frame13826504us residual4677943us (~74.72%); index212 builds failed0, P2CLEAN176 renders/140 rejectedBoth/59 continuations/21 skipped/unknown0. Cache18088B preaudio69668 postring48892 steady48828 after drop48788. 21 SFX zero rejected/overflow/cursor gap/drop/underrun/recovery, max publish423ms zero gaps>500ms and ISR gaps>90us, 3 intentional handoff discards. NULL invariants, clean EXIT resident empty saveWrite=no checkpoint unchanged. No fatal/panic. No fresh Entrance/save-write witness. Retain isolated P4 base, main unchanged d1f25ba03688364efba753604f59aa75eb2eaadc.



---

<a id="record-8d0fa1fc90fe2f44"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4F_PENDING_CYD.md:1`

# PERF-GAME-P4f — batch plane pixel accounting and branchless nibble (pending CYD)

P4e CYD+CI PASS documented b5663cdfd3de13b71edda011f0420aec85acd5b6. Same isolated P4 branch; main d1f25ba03688364efba753604f59aa75eb2eaadc. P4f adds pendingHits to pixelsRendered at the existing run flush, increments once on a successful new descriptor acquisition (no subsequent failure before pixel write), and uses a variable 0/4 bit shift instead of the conditional nibble extraction. Each successful pixel counted exactly once, including partial failures, unsigned counter wrap, and LRU clock wrap. No new persistent owner, allocation, cache read, projection, palette, gameplay, RNG or LCD policy changes. Existing real plane oracle vs frozen P3f expanded to near-UINT32_MAX stats in 96 wrap/failure cases and 64 rows covering all 4096 texel indices. Historical inverse inserted ahead of P4e/P3g, no frozen hash updates. CI and CYD pending; no full local firmware build or generated Xtensa assembly inspection. Test normal esp32-cyd slot05 same cold/warm pose, rotations, movement mixed planes, enemies, barrel and clean exit. No merge.

## CYD + CI PASS — 2026-11-28

Candidate 975d65c061f7092c52031543818de32176eefee4 (contextual SHA; Serial has no build SHA); CI 46130402198 SUCCESS. Capture platformio-device-monitor-261128-104202.log 206917 bytes / 1627 splitlines SHA256 f0a86a7e1b421a19a35989b5c5ed3d20fb6bb3083b3014b2a4e8caf4d0d57f70. Slot05 V11 Sector1 arena82d2ee25 player0656c75e; 32/32 BEGIN/COMPLETE, four empty deliveries, 208 delivered, 34 chains and 68/68 PLAN/COMMIT exact position rollback; 28 historical subtype10 defers, 19 blocked inputs, 5 pickups, 17 fire presents, 5 boundary-inline. Barrel seq18 root186 chain2 killed202+183, two drops. World FNV339ca85f cold and72b6ec8e warm; P4e->P4f world timings 34838->33429, 14171->14060, 12615->12554us; same pose1184,736 angle0 world2b66e2ce full50609920 world16415->15974us; pose1184,672 angle0 world80b6eaf6 fullbc31e258 world16849->16756us. Cold activation 26002->24805us, different fire phase/read mix. Not paired deterministic benchmark. Last periodic movement208 calls/211 frames wall21018606 frame16199989 residual4818617us (77.07% frame); index276 builds failed0; P2CLEAN208 renders/190 rejectedBoth/68 continuations/35 skipped/unknown0. 43 detailed gameplay frames median world18229 sprite15107 HUD1394 LCD40299 total81157us (separate medians, not additive). Ten repeated frames seq39..48 at x1120 y800 angle192 identical full9223d4f2 viewport827a8713 worldbb18ddae, zero sprite pixels, around 69ms each; investigate conservative presentation-only skip, never assume equal pixels from FNV alone. Cache18088B, preaudio69668 postring48892 steady48828 after drops48788. 24 SFX no rejects/overflow/cursor gaps/drops/underrun/recovery, max publish443ms no >500ms or ISR gaps>90us; 3 intentional handoff discards. NULL invariants clean EXIT resident empty saveWrite=no checkpoint unchanged. No fatal/panic. No fresh Entrance or save-write witness. User requested main rebase after test.



---

<a id="record-22180d1f036053dc"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4G_PENDING_CYD.md:1`

# PERF-GAME-P4g — identify remaining redundant composition cost (pending CYD)

P4f CYD + CI PASS documented at 87c7902fe8e9076a7e6aa27ee65cb21c446ddfca. Rebase consolidated P4a–P4f onto main d1f25ba03688364efba753604f59aa75eb2eaadc via 3f1f02109b82794012e7991459110df170d4013e; all 18 changed paths retained, independent main blast shake merged at disjoint sprite workspace anchor, old milestone evidence SHAs retained. P4g observes only successfully committed and physically presented move frames, distinguishes first goals/continuations, counts nonzero equal framebuffer FNV before/after, both endpoints BSP-rejected, quiet-before/after subset, and cumulative frame/LCD time for equal-FNV frames. 64 bytes counters (two 32-byte structs, target layout to verify); no heap, no extra frame hash, no new draw, no reuse authority; FNV equality is diagnostic, not exact pixel equality nor LCD continuity proof. Report two lines per existing 16-render interval. No admission, scheduling, RNG, visibility, audio or LCD policy changes. Real host visibility test extended; historical publisher inverse added. CI/CYD pending, no full local build. Test normal esp32-cyd slot05, stand facing away from enemies and pass several turns, then face enemies and pass turns, move and trigger barrel chain (main blast changes), exit and start Entrance fresh. Compare P4G first/continuation cost and blocker evidence. Next decision: only attempt safe broader redraw suppression if evidence warrants; otherwise consolidate P4 and leave LCD transport/192x144 as separate experiment.

## CYD + CI PASS — 2026-11-28

Candidate a32d5e80af00a67f5437c55ad155336e2690ed77, CI 46132045309 SUCCESS. Capture platformio-device-monitor-261128-105103.log 255448 bytes / 1976 splitlines SHA256 66cbbac347c5c60d6fbf4aa83b8445f3f6ba2c49fa41dd3ac650e86055754cfa. Sector1 slot05 V11 arena82d2ee25 player0656c75e; 38/38 ordered turns, seven initial empty deliveries, 252 delivered; 49 chains armed, 48 full goal3 completions, 96/96 plans/commits with exact position rollback (one chain not full; do not equate arms with full completions). Last P4G sample 272 presented: first216/119 equal/111 rejectedEqual/84 quietRejectedEqual, 8605166us equalFrame/4815766us equalLCD; continuation56/24/11/4,1742992us/995757us. Total143 equal (52.57%),122 rejectedEqual,88 quietRejectedEqual,10348158us frame/5811523us LCD; not proof of safe suppression. P2CLEAN272 renders/221 rejectedBoth/96 continuations/40 skipped/unknown0. Last P1C209 calls/234 frames wall24149220 frame18125370 residual6023850us. Spatial293 builds failed0. Cache18088B preaudio69596 postring48820 steady48756. Six pickups; 31 historical subtype10 defers, 48 fire presents. Barrel seq32 root186 chain2 interleaved commit, one monster hit; main blast source path exercised. 37 SFX zero rejects/overflow/cursor gaps/drops/underrun/recovery; max publish427ms zero gaps>500ms or ISR gaps>90us; three intentional handoff discards. Clean EXIT resident empty saveWrite=no checkpoint unchanged, NULL invariants, no fatal/panic. No fresh Entrance or save-write witness. P4g just measures; conservative next candidate exact bounded LCD row retention, not FNV-based reuse or broader gameplay witness.



---

<a id="record-e2a391386469d43e"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4H_PENDING_CYD.md:1`

# PERF-GAME-P4h — bounded exact LCD row retention (pending CYD)

P4g CYD+CI PASS, docs a8665f2a05167f002e74632edde51d7fdf975d10. P4g sampled 143/272 equal FNV movement frames, 5.811523s LCD within those frames. Do not use FNV as equality authority or skip composition/activation. P4h experiments at physical presenter only: exact RLE or raw RGB565 copies of selected 160-pixel rows in 1024 uint16_t words plus 120 offsets and ready flag (sizeof <=2300); no second framebuffer or heap. Compare exact pixels; uncached or changed rows always send. Only world + enemy-busy, normal diagnostics-off path. Prioritize bottom/top HUD then viewport, omit all lamp rows 2..7. Regional writes invalidate touched rows; nonworld/idle, UAC, rotation and init invalidate witness; full noneligible path unchanged. Adjacent dirty rows share address window, same x2 pixel order, no gameplay/owner/scheduler/RNG changes. Existing lamp overlay re-arms on every present; its rows always sent. Log every 32 eligible presents savedRows and physical bytes avoided, not latency promise. Host real cache oracle simulates 1000 frames, capacity pressure, random and run data, per-pixel mismatch, partial physical overwrite and invalidation. CI and hardware pending; no full local build. Test same slot05, visible/invisible enemy turns, attack and lamp, automap, dialog, hub, menu exit, new Entrance; look for stale rows, stripes, color errors and memory/audio regression. If savedRows or actual latency not worth ~2.3KB static RAM, revert rather than retain complexity. No main merge.

## CYD FAIL — audio headroom regression, 2026-11-28

Candidate eea4697b1932c1ca5af61d9a29a51e481c8a908f, CI run 46132718078 failed. Hardware capture platformio-device-monitor-261128-110838.log (129563 bytes, 941 splitlines, SHA256 cc40be4175198ba02d8e14954400dfd7bbaf8e02a1033d1cd47a261db47f8bd7). P4h static witness 2290B; actual boot heap8 delta -2296B (200784 -> 198488). Sector1 slot05 preaudio 69596 -> 67300; post ring 48820 -> 46524, below unchanged 47104 floor by 580B. HEAP-POST-REJECT, FAIL-HEAP, PRESTART ready=0 failClosed=1, no gameplay SFX mixer starts despite 16 published intents; menu track completed normally. Last P4H sample 64 frames / 444 saved logical rows / 568320 avoided physical bytes (5.78% of full transfer bytes), insufficient benefit for static memory cost; timing contaminated by missing audio, no valid performance comparison. 13 ordered turns completed, 22 continuation plans/commits; barrel chain committed, no exit in capture. Reject P4h. Restore entire exact P4g code/workflow tree a8665f2a05167f002e74632edde51d7fdf975d10, retain this failed milestone report only. No audio guard change, no new optimization, no main merge. Recovery CI and CYD pending: normal esp32-cyd boot/menu, slot05 music prestart and pickup/door/gun/barrel SFX, audio audit and clean exit; then consider consolidation. Do not claim recovery until hardware confirms.

## Rollback CYD + CI PASS — 2026-11-28

Recovery candidate cffc4a555d6cc80fe29cf5934fad7b75909dd8c1, CI 46133997072 SUCCESS. Capture platformio-device-monitor-261128-113804.log: 121382 B / 886 splitlines / SHA256 fcb3bdbc9908f0852a0acbc106f3ef4c9ac88687eb1308f174d10e02e3d00e5e. Sector1 slot05: boot heap8 200784 (+2296), preaudio 69596, post-ring 48820, steady 48756; PRESTART ready=1 failClosed=0, 8 SFX played, zero rejects/overflow/cursor gaps/drops/underruns/recoveries; one ISR gap >90us, max publish gap437ms, three handoff discards. 8/8 ordered turns (3 empty), 45 members, 20/20 exact continuation rollbacks/commits, 10 chains. P2CLEAN last 48 renders/32 rejectedBoth/16 continuations/1 skip/unknown0; P4G last 48 presented, zero equal FNV (visible fire throughout). Clean EXIT, music restarts, saveWrite=no, NULL invariants. No gun/barrel/new Entrance in this recovery capture, not needed to prove ring recovery; no claim of full regression suite. Runtime tree identical to P4g. Docs-only record; P4h rejected.



---

<a id="record-910150a79b108d31"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4I_PENDING_CYD.md:1`

# PERF-GAME-P4i — first-goal continuity shadow (candidate)

Rollback P4h CYD+CI PASS, docs fe9f6f3a0535c5cebe090dde653d3b9d276ee362. Main d1f25ba03688364efba753604f59aa75eb2eaadc unchanged. Last recovery sample 48 movement frames, 32 rejectedBoth, zero equal FNV while fire animated. Do not enable first-goal reuse across cooperative services without proof. P4i extends the normal CLEAN probe with a compact first-goal prediction: prior valid settled move, nonzero diagnostic prior frame FNV, hard owner blockers, original age <250ms, both endpoints rejected by prior BSP leaf set; split temporal blockers/phase boundary from strict. Never skip first goal; keep all P2 continuation admission unchanged. Full or regional C bridge present outside armed movement revokes diagnostic prior, region during armed render invalidates that candidate and prevents new diagnostic seed. This is not a complete owner/physical continuity proof (direct platform callers and framebuffer-only mutations need further audit). Compare actual before/after FNV and classification/quiet, never authorize reuse by hash. Log [PERFGAMEP4I] cumulative every16; 44B counters + 4B prior + two flags, no heap/row cache. Historical bridge inverse retained. Host test strict, phase, external full/region, armed full/region, no first skip; CI/CYD pending, no local full build. Normal esp32-cyd, same slot05, pass turns facing animated fire then away into quiet corridor, hub/automap, audio and clean exit. If strictSame is rare, target actual rendering costs instead of widening skip authority. No main/display changes.

## CYD PASS; experiment retired, host CI FAIL

Test 5e84ec433b381b458be24f0efda9b93e825d9b5e, log platformio-device-monitor-261128-114411.log 221756 B / 1728 splitlines / SHA256 88007cc14e999a70d1cc1d8e98457083d918a2d82d313914f6025cbee8a7b273. Sector1 slot05 30/30 ordered turns, 223 delivered, 54/54 chains, 108/108 exact rollback and commit; barrel chain2 one kill, four pickups or more, 20 SFX zero rejects/overflow/underruns/recovery, one >90us ISR gap, max publish428ms, exit saveWrite=no. Boot heap8 200728 (-56), preaudio69540 post-ring48764 steady48700 after drop48660. Last P4i 192 first, 98 noWitness, 11 leaf, 80 phase (29 same/51 other), 3 strict all same, continuityLost0; P4g 62/272 equal FNV, P2CLEAN 220 rejectedBoth, 106 continuations/26 skips/unknown0. First strict opportunity only 1.56%, no authority. CI 46136390805 FAIL P2b host assertion strict count (fixture not validated); no full CI build. Retire all P4i executable changes, bridge and oracle edits, retaining report only; no first-goal authority. P4j targets actual publication overhead instead.



---

<a id="record-b0716b595f62427b"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4J_PENDING_CYD.md:1`

# PERF-GAME-P4j — tile-only topology publication (candidate)

P4i CYD PASS but shadow experiment retired and CI failed; restore P4g executable baseline from fe9f6f3a0535c5cebe090dde653d3b9d276ee362. P4j changes only prepared topology relink commit/rollback: if no non-tile flag changes, population counters remain exactly the same and only full stateHash is recomputed; otherwise use existing complete refresh. No hash shortcut, no new persistent RAM, no change in link order, RNG, geometry, renderer, scheduling or public acceptance. Host real extracted helper checks full view equality against scalar refresh on 1..1024 sprites, tile/order and flag changes and reverse states. CI/CYD pending; no local full build. Test normal esp32-cyd slot05 multiple enemy turns, Phantom continuation, barrel/kill, pickup, exit; compare P1D publisher residual and audio. No main merge.

## CYD + CI PASS (28 November 2026)

Code cf56b049840742748eb520999a6fb2316d02852c, CI SUCCESS https://github.com/Kharn27/DoomRPG-RE/actions/runs/46136827936. Capture platformio-device-monitor-261128-115836.log, 244493 B, 1876 splitlines, SHA256 8f2071e18f08e40528eb0788a164f3c734e9237268b3ba295d8f916aad212d1a. Sector1 V11 slot05 arena82d2ee25 player0656c75e, 38/38 ordered turns, 245 deliveries, 43 chains (42 complete + one adjacent attack shortcut), 85/85 continuation plans/commits exact rollback; one triple attack drained and committed. Secret +5XP, two doors at secret, first Chaingun pickup/modal/audio, four pickups, barrel chain2 with two nonlethal impacts, direct kills 183 and 202. Turns before kills delivered9, then8, then7 throughout retreat; activeCount31 includes historical dead entries, not living work count. P2CLEAN last256 renders/205 rejectedBoth/84 continuations/28 skips/unknown0; P4g 63 equal FNV, 52 quiet rejected equal, not authority. Last P1C 203 calls/222 frames, wall23825031 frame18337625 residual5487406us (77% frame); P1D first203 residual2010142us, continuation73 residual754169us, spatial276 builds failed0. Different path, RNG and attack/pain mix from P4i: no controlled speedup attribution. Boot heap8 200784 (+56 vs P4i), preaudio69596 postring48820 steady48756, after pain48716. 32 SFX, zero rejects/overflow/cursor gaps/drops/underrun/recovery, max publish464ms zero >500ms or ISR >90us. Clean EXIT checkpoint unchanged, shapeData/mediaTexels NULL. No fresh start or new save, later maps not tested. P4j accepted; post-test evidence commit docs-only; no main merge.



---

<a id="record-47e18ed67b3e4802"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4K_PENDING_CYD.md:1`

# PERF-GAME-P4k — immutable topology FNV prefix (candidate)

P4j CYD+CI accepted, docs abf06983f25865f6f84273954219dc80c16fd68d. Topology storage is seven bytes per sprite in five consecutive arrays: type, subtype, visual, link state LE, link order LE. Only build writes types/subtypes; resetMutable, SHOW/HIDE, combat/checkpoint and relink only modify the suffix. Cache exact FNV state after first 2*N bytes at build, invalidate before storage replacement/reset, resume hash at visual bytes including all mutable suffix and nextLinkOrder. No hash identity/authority changes, no allocation, static uint32 + validity flag (alignment may cost 8 B). Same FNV seed and byte order, arbitrary tails and fallback preserved. This removes 2*N of 7*N storage hash steps per refresh (Sector1 556 of 1946, not 28.6% overall runtime). Extended real-C extracted oracle checks prefix reuse across random suffix edits and repeated same-address/count builds, old full scalar and relink parity tests retained. CI/CYD pending, no local full build. Normal esp32-cyd same branch; slot05, relinks, deaths, SHOW/HIDE if available, exit and reload (prefer different map or fresh start if feasible). Compare exact owner fingerprints, RAM/audio and publisher costs. No main/DISPLAY changes.

## CYD topology + CI evidence (28 November 2026)

Code ebba6a3a1f14ec385698e399885cbafcc5f092a2, CI SUCCESS https://github.com/Kharn27/DoomRPG-RE/actions/runs/46138035369. Capture platformio-device-monitor-261128-120728.log 373173 bytes, 2885 splitlines, SHA256 a667df07ece7cbf8cbc575c1eadc810494fbe45094c396ed514253b166c995f3. Sector1 slot05 -> death/menu -> Junction slot01 -> menu; exact restored topology fingerprints 8168a269 and 1edfd595, arenas 82d2ee25 and bc432a0f, both native sessions READY, NULL invariants. 65 BEGIN, 25 zero-active prefixes (Junction), 39 COMPLETE, one lethal interruption, 270 delivered, 123/123 continuation plans/commits exact position rollback. Last Sector1 P2CLEAN 320 renders/269 rejectedBoth/119 continuations/34 skips/unknown0. P1C 214 calls/258 frames wall26888588 frame20246664 residual6641924us; P1D first214 residual2420204us, continuation95 residual925947us; spatial309 builds failed0. No matched performance comparison. Boot heap8 200776 (-8 B), Sector1 preaudio69588 postring48812 steady48748. Audio Sector1 37 SFX zero reject/drop/overflow/underrun/recovery, one ISR interval above90us, max publish405ms; Junction music ready, zero underruns, max publish468ms. Two clean menu exits. P4k prefix accepted on two distinct map loads; no fresh save tested. User reports black lower HUD after STORE refusal (Junction event0 vendor0, purchases0); same STORE-CLOSE implementation on main and candidate, unrelated to P4k; separate targeted fix follows. Do not claim full visual regression PASS until retest.



---

<a id="record-84a4b4a4dd5bcc70"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4L_PENDING_CYD.md:1`

# PERF-GAME-P4l — dense sprite ordering (candidate)

Batch CYD validation with STORE-HUD on the existing perf branch. Preserve the exact descending sortZ and newest-index-first tie behavior of buildOrder. Cheap append/near-tail shifts remain scalar. For a shift of at least eight records, binary lower bound on the already ordered prefix followed by memmove of the exact overlapping range; all four fields and order FNV remain unchanged. No extra persistent or heap storage; no raster/AI/activation/geometry change. Real extracted C oracle compares each insertion and entire poisoned array against the old scalar recurrence in 4096 trials up to 255 entries, including ties and extreme depths. Historical inverse retains the frozen blob. Benefit expected on dense scenes; no measured hardware speedup yet. STORE-HUD CI 46138865814 failed SDL-F18 historical hash (not firmware); inverse committed 80db44870e80630dd79d973b242b9b0ad5d0964e. Next test combines vendor refusal/purchase and dense Sector1 play, preferably multiple maps; normal or inverted release, no separate flash required. CI and CYD pending; no local full build. Main and DISPLAY untouched.

## CYD + CI PASS (28 November 2026)

Candidate 605386277e97df2e85f3d4b9655e142f3e6e897c, CI SUCCESS https://github.com/Kharn27/DoomRPG-RE/actions/runs/46139759614 (all host gates and firmware builds). Capture platformio-device-monitor-261128-122847.log, 275668 bytes, 2088 splitlines, SHA256 7fd8452ea82d83fc167e9527ea7d421e5be7778914653b73746e97deaa72f995. Alternate/inverted panel, 160x120. Sector1 slot05 V11 arena82d2ee25 topology8168a269 player0656c75e; 22/22 turns completed (3 empty delivered, 19 nonempty), 169 delivered, 38/38 triple chains, 76/76 plans/commits exact position rollback, 19 existing subtype10 deferrals, 5 intentional combat input blocks, 5 pickups, direct hit sprite202, barrel seq27 root186 chain2 interleaved commit one monster hit/death sprite183 + drop. Delivered9 turns4..20 then8 turns21..22. Last P2CLEAN208 renders/169 rejectedBoth/74 continuations/9 skips/unknown0; P4G first143 equal69 quiet6, continuation65 equal28 quiet0 (97 equal; not authority). Last nonzero P1C 117 calls/151 frames wall16504361 frame12295500 residual4208861us, LCD6596301us (~74.5% frame, 40.0% LCD); first publisher117 residual1697736us, continuation52 residual814363us, spatial169 builds failed0. Not a matched benchmark, no isolated sort time, no claim of measured P4l speedup. Boot heap8 200776 unchanged, Sector1 preaudio69588 postring48812 steady48748 after drop48708; Junction slot01 arena bc432a0f topology1edfd595, 23 empty active-prefix turns, preaudio77600 steady56756. Both music prestarts ready1 failClosed0, 17+2 SFX no rejects/overflow/gaps/drops/underruns/recoveries, one Sector1 ISR interval >90us, max publish426ms Sector1/421ms Junction, 6 intentional handoff discards cumulative. Two clean EXITs checkpoint unchanged, shapeData/mediaTexels NULL. STORE-HUD refusal confirmed by tester and log, purchase not exercised. No fresh start or new save; no other map tested. Material acceptance for P4l + STORE refusal; docs-only posttest, no merge.



---

<a id="record-d84021f4a6857d1a"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P4M_PENDING_CYD.md:1`

# PERF-GAME-P4m — grouped immutable plane texture collection (candidate)

Rebased P4a–P4l + STORE-HUD without path overlap on MAPFLASH-V2 P1 main 07e1557050394fe84a7f029eb0ffd69a20d215a4, consolidated replay 4f7cf6ec1590a5adf3d464740f821a2487c24ff9. Do not change flash cache, display branch or gameplay rules.

Every plane render collects unique logical texture IDs from the immutable 2048-byte plane map (floor+ceiling). P4m reads four bytes via memcpy, skips a group exactly equal to the preceding accepted group, and admits a uniform group once; other groups use the original byte-order seen-bitset admission. Identical bytes cannot introduce any new ID. Exact first encounter order, full descriptor zeroing, capacity 24 and overflow partial state remain unchanged. No persistent RAM, no cache lifetime change, no additional heap allocation, no I/O changes. Four-byte comparison is endian independent and safe for unaligned storage. Worst case mixed groups add group bookkeeping; benefit expected in spatially coherent floor/ceiling data, not measured yet.

Extend real C collection parity oracle with 512 structured and unaligned cases, including overflow at every lane; keep existing scalar reference and row/pixel/LRU/read/failure tests. Exact historical inverse before P3h; frozen source hashes unchanged. CI and CYD pending, no local full firmware build. Next grouped test: Sector1 slot05 dense enemy turn, Junction via LOAD or transition, confirm MAPFLASHV2 HIT eraseBytes=0 writeBytes=0, audio and HUD after store, and if convenient fresh Entrance. No erase_flash or PAK change. Rebase itself requires integrated hardware validation.

## CYD + CI PASS — 28 November 2026

Candidate 305cc401b8986d73c474afb1f0e9205f9937bd25 (contextual SHA, not embedded in Serial), CI [46141792752](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46141792752) SUCCESS. Capture platformio-device-monitor-261128-125750.log, 188310 B, 1478 splitlines, SHA256 7f7a6d750f193519c42e75b18ea56566aa67e79d5f3fd71fe3e98d722f8c201c. POWERON_RESET alternate-panel 160x120 no PSRAM. Sector1 slot05 V11 restored arena82d2ee25 topology8168a269 player0656c75e. 24/24 completed ordered turns, four empty then twenty delivering nine each (180 total); 40/40 triple chains, 80/80 exact position rollback plans and commits; 20 historical subtype10 deferrals, 13 combat input blocks, three pickups, secret +5XP, RNG refill reservation committed. Spatial index 260 builds, zero failures/mismatches. P2CLEAN last snapshot208 renders/177 rejectedBoth/78 continuations/26 skips/unknown0. P4G first156 equal54 quietRejected49, continuation52 equal7 quietRejected3, combined 61 equal FNV/208 observations, equalFrame4317300us equalPresent2408578us; observational only, not skip authority. P1C movement180 calls/213 frames wall22458138 frame16637043 residual5821095us (74.08% frame); P1B nonempty20 turns service23264013us/217 frames16960148us/LCD8938349us (different scope); first-publisher180 residual2296822us, continuation80 residual853940us. No matched benchmark or isolated collection timing, no measured P4m gain claimed. Boot heap8 200912, preaudio69724 postring48948 steady48884; +136B over pre-rebase P4l is combined result, not attributed to P4m. MAPFLASHV2 HIT map2 verified2457374B, erase/write0, verify487746us, arm511466us; index3a51cc4d payload4eb90778, RELEASE3676ms. All 48 RA2B witnesses flash sdRangeUs=0. Music ready1 failClosed0, 14 SFX, zero underrun/recovery/drop/reject/overflow/cursor gap, two ISR gaps >90us, max publish432ms, three intentional handoff discards. Clean EXIT checkpoint unchanged, NULL legacy pointers. No Junction/transition/fresh start/new SAVE/store in this capture; prior P4l Junction refusal and CI PASS, MAPFLASH main's multi-map validation retained. P4m accepted for observed Sector1 integration; cross-map integration coverage remains limited. Code frozen for consolidation; no merge without user approval.



---

<a id="record-3293822d46b4bd83"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P5A_CYD.md:1`

# PERF-GAME P5a — CYD witness, 28 November 2026

Contextual tested commit defd79f3d304df661b151b8baaaba0d6669c6ff8; serial does not embed commit SHA. Capture `platformio-device-monitor-261128-152211.log`, 950984 bytes, 7325 splitlines, SHA256 b48e3aa1c72be5a924c7d7a95579fc0ac91d6080081a43fa7d1967dceca194f4. Push/PR CI 46145477052 / 46145490583 SUCCESS. Sector 1: final P1 pre+mass 264 turns (247+17), 224 delivered (71+153), zero aborts; 42 triple chains, 84/84 position rollback yes; 304 spatial builds zero failures and mismatches. Initial heap8 48788 (music), 177 SFX played zero rejected, overflow, dropped or consumer gaps; music zero underruns/recovery. Three MAPFLASHV2 HIT, zero writes/erases; Sector1 loading UI release 2006ms, no comparison benchmark. Clean menu exit, checkpoint unchanged, NULL invariants. 

Last P5a sample: 194 first, 132 noPrior, 23 gap, 29 leaf, 10 phase, 0 hard (classification priority hides busy), 0 candidates/checked, 81 seeded, 53 lampGap, 0 physicalRejected, gapKinds 0x1b7. Last P4g: 272 presented (194 first / 78 continuation), 74 equal FNV (51/23), 69 rejected equal (48/21), 3 quiet rejected equal (3/0); 5605489us total observed, 3237601us present. Not savings or byte-exact proof. Existing P2: 82 continuation attempts, 4 skipped; first skips zero. PASS for observed non-regression; strict opportunity remains unproven. P5a log literal backslash-n concatenates P4g line; correct in next diagnostic. No merge.

## P5b candidate (subsequently validated: see MILESTONE_PERF_GAME_P5B_CYD.md)

Replace count polling with mutation-latched events emitted by activation append/reset, automap reveal set/reset/restore, visited tile set/reset. No epoch wrap or count ABA; latch remains dirty even if values are reversed. Reset/restore conservatively invalidates even identical contents. Keep exact existing P2 admission and first-goal rendering. Separate before/after P2 blocker masks and counts from renderer-side unsafe/unknown classification, independently of first-goal classification priority. Semantic flags and render count observe mutations even when strict candidate count is zero. No new heap, save ABI, framebuffer, RNG or AI change; audit static <=104 bytes. Other owners not yet fully covered (geometry, HUD, overlays, direct framebuffer writes), no new reuse authority. Host test extends latch/ABA and blocker telemetry, historical publisher inverse preserved. Subsequently validated within diagnostic scope; see P5b report.



---

<a id="record-72bf97c69b8ef0c2"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P5B_CYD.md:1`

# PERF-GAME P5b — CYD PASS, diagnostic scope (28 November 2026)

PR #480. Tested firmware context SHA `81783c971822889a20feaacff015a099e99aace5` (not embedded in Serial). Push CI 46155284467 and PR CI 46155290762 SUCCESS. Capture `platformio-device-monitor-261128-155207.log`: 648356 bytes, 5160 splitlines, SHA256 `edeca952ffbbb9e81585c63bb36418f05e31098f7bd3d87eedf7672b2b2d85f3`.

Sector 1 V11 slot05: 102 COMPLETE turns, 801 delivered members (sum COMPLETE), 151 triple-goal chains, 302/302 exact planner position rollbacks. Last periodic P1J: 1067 spatial builds, zero failed builds/mismatches (9103 first-block, 12392 first-source, 8930 continuation-block). Initial gameplay heap8 48780, PSRAM 0, framebuffer 38400, shapeData/mediaTexels NULL. MAPFLASHV2 one HIT zero writes/erases, loading release 3723ms. Clean EXIT menu checkpoint unchanged. No paired benchmark.

Last periodic P5a: 707 first, noPrior267 gap78 hard0 leaf102 phase215 candidate45 checked45 notRejected0 changedFNV0 unsafeAfter0 semanticAfter0 physicalRejected0 seeded547 lampGap151 gapKinds=fb7. P5b masks before=after=70a0 (door, pain, feedback, FX, pickup), beforeBusy=afterBusy=285, unsafeQuiet=0, semanticFrames=0, semanticKinds=0e00 (activation/reveal/visited hooks seen outside sampled move frames). No first skipped. P2 existing continuation skips 172/297, max original age249ms, unknown0. P4g: 455/832 equal FNV, cost 36499136us incl 19076718us LCD; 283 quiet rejected equal. These are observed costs, not realized savings. Forty-five strict shadow predictions agree on observed invariants; not byte-exact proof nor permission to skip.

Audio: zero music underruns/recovery, no queue overflow/cursor gap; 114 SFX played, 5 rejected/dropped (four reader-caught-up: 5086 twice, 5108 twice; one three-voices-busy: 5123), 3 handoffDiscarded. Existing audio issue #382 receives evidence; no causal attribution to P5b. Scoped PASS for diagnostic change, not full audio PASS. No change to renderer/AI or reuse authority since tested candidate; post-test docs only. Consolidation authorized by user. Next: independent scene witness with precise owner boundaries, timing and physical commit; continue shadow-only until proof is complete.



---

<a id="record-7d1a0342a0290d49"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P5C_CYD.md:1`

# PERF-GAME P5c — CYD diagnostic PASS; broadened first-goal skip rejected

Tested context `94f7fe5666bb6774f65bd50d6ceb3aaf525bba2a` (not embedded in serial), push CI 46157581219 SUCCESS. Capture platformio-device-monitor-261128-173632.log, 597434 bytes, 4651 splitlines, SHA256 d8856882be10b7bcec4d5396d75314af9c3ddd0ed88f28dccdf90636bd9d31d5.

Sector1 V11 slot05: 94 COMPLETE turns, 681 delivered members, 140 triple-goal chains, 280 exact position rollback plans. Last periodic spatial 943 builds, zero failure/mismatch. Heap8 initial48708, minimum ALIVE47440. MAPFLASHV2 HIT, zero erase/write, release3690ms, shapeData/mediaTexels NULL, clean exit. Music 4578413 frames, zero underrun/recovery, one publication gap506ms. 103 SFX played, two three-voices-busy drops 5084/5090, three handoff discards; #382 remains open.

Last periodic P5a 585 first, 38 candidate/checked, changedFNV4, notRejected0, unsafeAfter0, semanticAfter0, physicalRejected0. P5b before/after70a0, busy296 each, unsafeQuiet0, semanticFrames0. P5c scheduler83 age2 deadline191, crossChecked2 mismatch1, dueChecked213 mismatch119, strictLate7, strictSampleUnknown0, detailAborted0, strictConfirmed29, observed frame2045982us/LCD1156981us. Counts overlap; no causal inference from FNV, no first skip, no new authority. P4g 350/752 equal FNV, 27061724us observed frame cost, 14858252us LCD; 157 quiet rejected equal. Existing P2 113/280 skips, max age249, unknown0. Strict same-leaf confirmed only 29/585 first; broad first skip rejected by actual mismatches and sample deadlines. No paired benchmark. Keep P2 behavior unchanged; pursue exact intra-frame renderer work instead. P5c hardware before integration of new AI14 main; integrated candidate needs CI and regression test. Software transfer commit is not physical readback. Duplicate renderer sample accounting remains a diagnostic follow-up.



---

<a id="record-453152b36cb2547b"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P6A_AI14_GROUPED_CYD.md:1`

# Grouped P5c/P6a + AI14 A4 P11/P12 — CYD regression PASS, targeted witnesses pending

PR #483 includes exact #481 head 72febd22fcaef06589aa340a0b90854ab973d269. Tested context ffc464db9940d94a85b2665644deb286d30aa586 (not embedded in Serial). Combined push CI 46179053395 and PR CI 46179058047 SUCCESS. Capture platformio-device-monitor-261128-201318.log: 3026731 bytes, 23165 splitlines, SHA256 e9862488bad001eb771d853448d29d85a8315f709e717d2052de139fad66a471.

Cold start, fresh game Entrance → Junction → Sector1 → clean menu (uptime 2818815ms). 795 explicit COMPLETE records (712 Entrance, 83 Sector1), 395 delivered members; 492 of these COMPLETE records have delivered=0; BEGIN without COMPLETE includes empty turns, not counted as failures. 38 ordinary retaliation COMMITs. 17 three-goal ARM, 13 full COMPLETE, four early attack probes, 26/26 continuation plans/commits, exact position rollback in plans. Last periodic spatial builds 343 Entrance + 46 Sector1, no failures or mismatches; cumulative snapshots, not exact end counts. 69 NAV lines. No direct AI14NOMOVE/AI14FALLBACK or new enemy-origin barrel attack witness; P11/P12 targeted hardware coverage remains open despite extensive regression PASS. Two SAVE-CLOSE successes, no reload in this capture. Store purchase 46→31 credits; final EXIT no save write, checkpoint unchanged.

MAPFLASH BOOT-HIT 1058217us, three map HITs, zero erase/write, release 2021/1526/1586ms (Entrance/Junction/Sector1). All three ENGINESESSION READY shapeData/mediaTexels NULL. Minimum periodic ALIVE heap8 41588 B Entrance, 55240 Junction, 47168 Sector1. Single framebuffer 38400 B, PSRAM zero. Audio final gameplay tracks 49428468 + 2505193 + 9139560 frames; zero underruns/recoveries, max publication gap497ms; 573+4+81=658 SFX played, zero rejected/dropped, zero queue overflow/cursor gap, 3 intro handoff discards. No crash/reset after cold boot.

Last periodic P5a 358 first, noPrior176 gap159 hard0 leaf22 phase1 candidate0 checked0 unsafeAfter0 semanticAfter0 physicalRejected0; P5b before/after70a0 busy190 each unsafeQuiet0 semanticFrames0; P5c dueChecked1 mismatch1 strictConfirmed0, no authority/first skip. P4g 172/384 equal FNV, observed equal frame time 13815999us, LCD6956304us; not realized savings. P2 continuation26 skipped0, unknown0; this route and cadence differ from earlier Sector1 mass-active fixture, no causal claim of regression/gain. P6a exact scalar/cardinal row host oracle passed in combined CI; RA2B 48 sampled Entrance frames median worldUs17110, not paired or isolated plane timing; speedup unproven. No new renderer skip enabled. Reported key/Troop transient means no blanket visual PASS.

Bugs: Junction tile558 event1 17 preflight defers opcode21 EV_INCSTAT (issue #484); store event0 tile527 succeeds. Entrance brief yellow key before Troop reported, candidate destruction seq863 line28 event68 and activation sprite290 subtype1, separate event74 SHOW6 at tile697 on move seq868, pickup succeeds; no per-sprite pixel witness. Evidence comment in existing #473, do not infer root cause. No firmware changes post-test. Preserve #481 and #483 until consolidation explicitly authorized; avoid duplicate integration. No standalone repeat flash requested.



---

<a id="record-9683e27aaf82a96d"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P6B_CYD.md:1`

# PERF-GAME P6b — CYD regression PASS (28 November 2026)

PR #485, contextual tested HEAD `97bae0840731402431738799c11f9479f7b318ee` (both CI success, runs 46186999665 / 46187005894). Serial does not embed Git SHA. Capture `platformio-device-monitor-261128-215801.log`, SHA256 `d724977bb682f7ce65aaf2a34624ce9afa1c0446d29e2c0a01dd52a1e155ac8a`. Last heartbeat 443791 ms; checkpoint slot05 Sector1 then fresh Entrance, two menu returns, checkpoint unchanged. 72 COMPLETE, 332 delivered, 20 empty, 122/122 continuation PLAN/COMMIT, no spatial mismatch, heap8 minimum ALIVE 43452, 85 SFX played (33+52), no drops/rejects or music underrun/recovery, max publish gap 489ms. Two full flash HIT, zero writes/erase; NULL invariants. Historic subtype10 fail-closed remains separate. Last periodic P2 368 rendered, 122 continuations, 22 skipped, unknown=0; P5c dueMismatch64/85 and strictLate3, no first skip authority. 

RA2B is globally capped at 48 samples, all Sector1; 43 with physical present (>1000us): medians world16258us, sprite20042us, HUD1373us, LCD39209us, total87983us. These are separate marginal medians, not additive. No paired P6a/P6b route or isolated projection timing, so no claimed causal gain. Mass cohort last periodic 40 turns, 282 delivered, max wall2459673us, combatBlocked23, inputBusy0. No visual assertion beyond the supplied Serial. No new policy. 

P6c candidate: hoist invariant depth division in native BSP visibility depthColumns only when integer dDepth==0 and depth>=4 and nonempty. Live columns unchanged, no cross-line cache, no skipped frame, fallback exact for other cases. Oracle extracts actual C and freezes P6b loop; SDL historical source inverse is byte-exact. P6c CI and CYD pending; do not claim hardware speedup.



---

<a id="record-22febe47718f44ee"></a>

**Retained source:** `ESP32/MILESTONE_PERF_GAME_P6C_CYD.md:1`

# PERF-GAME P6c — CYD regression PASS / campaign stopping point

Serial capture `platformio-device-monitor-261129-105641.log`, SHA256 `cb61728cd8868c7668ccf3944be54427c6c1042855ca593113d2caf7b996b42c`, contextual candidate `3f2a543925f4ce88f746317d35877488d00fe5f7` (Serial lacks Git SHA), CI push 46190206503 and PR 46190211564 SUCCESS. Last ALIVE 381103ms. Sector1 slot05 (1056,736 angle0), slot09 (1888,928 angle192), fresh Entrance; 3 resident READY with NULL shapeData/mediaTexels; 2 SYSEXIT MENU-READY checkpoint unchanged, no SAVE. Boot flash CRC PASS, 3 all-map HIT with erase/write zero. 48 COMPLETE records (7 empty), 237 delivered; 132 continuation PLAN/COMMIT exact counts, 27 AI14NOMOVE commits fallback=none (not fallback attack evidence); one MONSTERRETAL COMMIT nonlethal. Existing subtype10 special-ai-unowned remains fail closed. Zero spatial/trace mismatches in periodic counters. 16 COMBAT-INPUT-BLOCK lines. Last mass periodic 24 turns/153 delivered, wall max1965637us, 12 combatBlocked, inputBusy0; pre cohort last max2937750us (includes pause/attack). No new input policy. ALIVE heap8 min47064. Audio audits per track 26+21+3=50 SFX, no drops/rejects, zero underruns/recovery, max publication gap476ms, 6 cumulative handoff discards (not audible drop). No panic/reset observed.

RA2B 48 samples globally, all Sector1, 43 physical (presentUs>1000). Median world16354, sprite11466, HUD4753, LCD40172, total83874us, separate marginal medians, not additive. P6b physical medians 16258/20042/1373/39209/87983us. Distribution is not a paired benchmark.

Matched both raw logs by map,x,y,angle,full FNV,world FNV,walls,wallPixels,planes,sprites,glows; only physical presentation samples. Five distinct keys (6 P6b samples,5 P6c; median per key). All map2 angle0.

| x,y | full | world | P6b worldUs | P6c worldUs |
|---|---|---|---:|---:|
|1184,672|bc31e258|80b6eaf6|15942|15898|
|1184,736|50609920|2b66e2ce|15375|15270|
|1248,672|b8aa9ba2|c9e89e4e|14692|14537|
|1312,672|5b1bf46d|9ec872d7|14795|14827|
|1312,672|ecc68fad|d95169e2|27644|27702|

Eight less-strict world-only scene keys (24/22 samples); cache/phase and sample populations differ. No measured material causal speedup. P6c depthColumns constant integer recurrence exact host oracle 59363 spans and historical SDL-F24 guards; no allocation or new skip authority.

Last periodic P2 renders304 continuations128 skipped32 unknown0 (periodic, not final totals); P4g equalFNV 144/304, observed equalFrameUs10479912, equalPresentUs5931925 (not realized savings). P5c dueMismatch25/66 strictLate3 strictConfirmed8, no firstSkipped. Keep conservative existing continuation optimization; no broad first-goal expansion. Stop P6 micro-optimization campaign, recommend merging after integration CI; no authorization to merge main in this turn. Keep #447 deterministic replay/paired benchmark, #454/#455 conservative skip/budget, #459 core ownership measurement, #460 input policy separate. #458 exact renderer work implemented without causal speedup claim. #456/#457 previously closed not_planned. Independent gameplay/audio issues remain separate. No further standalone flash requested for documentation.




---

<a id="record-7bba7170978d7b80"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1B_PENDING_CYD.md:1`

# PERF-UI P1b — single read-only overlay lease (pending CI/CYD)

Main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, parent 6cfd6b731cbd98c4b706c9dcfb0504cfa16bd16f, #512. Combined baseline d8bc31788678c575fbc3bd0814361e810197dc11, pinned audio 59819ececed50b38a02a1de3d8f795786b40b697, exact normal firmware per embedded SHA. Log platformio-device-monitor-261205-114312.log SHA256 0c031e8cbd0e69dedb90b6bcd77e9ad99b8f1b64ffabc7bc8dcc8fd598e41e20, 255861 B. 45 draws + 2 pulses all PASS, BATCH, min sampled scratch heap45292 stack1964. MAIN ON/OFF medians 488.056/487.846 ms (title ended), SYS LOAD 538.236/487.853 (6/6), SYS SAVE 541.811/489.349 (5/6); not matched map/order. Open ~187ms full, pulse OFF median116.459ms/open88.223ms. Audio SYS LOAD ON45.129ms, SAVE46.534ms. Junction session 20 overflow, one short write, no DMA errors; not acoustic dropout count. Two clean menu exits saveWrite=no checkpoint=unchanged. Slot01 V12 CRC/core invalid, correctly rejected by historical V11 reader; do not weaken validation. Actual Entrance->Junction, title/Entrance/intermission/Junction PCM16 PDM. No local build.

P1b intentionally retains ONLY overlay file (read-only, one extra filesystem handle); base remains per-draw. No pixel cache, same CRCs, row/batch and pump boundaries. Explicit owner begin/release, close before main confirm, restore/save, fallback, HUB ownership changes and exit, scratch/retention floors. Draw-local cursor reset every time, fresh seek on first overlap. Cold draw unchanged in principle, warm full removes one open, pulse removes its only open; targets ~90ms reduction, not claimed measured. No concurrency with worker, no change to music owner or assets. Retain post-draw only if heap8>=40960 largest>=16384; below this close and subsequent draws draw-local. Log LOADUI-LEASE, LOADUI file=OVERLAY or NONE; no leaked handle allowed. Runner 8 cases extends read-only reopen/seek/CRC/close witness; original RGB tests unchanged, no user save I/O. Host test stubs verify selected release paths. Test normal and runner, compare warm versus cold; inspect heap recovery and audio. No merge authorization.



---

<a id="record-e5ee6c0db08973a8"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1C_CYD_PASS.md:1`

# PERF-UI P1c — CYD PASS for tested selector paths (5 December 2026)

#511/#512. Exact tested embedded SHA d8d5938725f1c746e961bee7fec762f7986ccc4d, independent d73ef44f5156aaa4c2c448a6de2be18524d78eb4, same renderer blob 94bd397a4a669c85e0ae958e98f90504d435fb6d. Push CI 47514408772 / 47514417890 SUCCESS. Main observed 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e.
- Production platformio-device-monitor-261205-123734.log, 334845 B, SHA256 3d514aec2423f8d3c1d628b93aba83ff5483bceff7c47cf3503ea61906eed4b1, esp-cyd-inverted: 58/58 full draws (MAIN 8, SYS LOAD 24, SYS SAVE 26), 29/29 pulses, all pages, zero fallback; scratch8080; min scratch heap39256/largest31732, stack2044. Two clean SYS exits, checkpoint unchanged, no SAVE write. Exact V11 slot09 Sector1 load; V12 slot01 correctly rejected by historical reader. Lease DRAW 72 local, 11 reused+retained, 4 cold retained. Two next-draw-floor and two retain-floor closures, no retry needed. No cumulative leak observed in repeated same-owner warm draws; local resident selector handbacks stable. Actual retry path not exercised.
- Runner platformio-device-monitor-261205-124121.log, 25232 B SHA256 3b81aa3bebb15ad53d3831ad52996c399e146102433b3b6fb55e2cf251bbf9e0, same SHA esp32-cyd-test-runner-inverted: two runs 8/8 each, 64 bytewise comparisons, 16 lease witnesses; 15 exact heap handbacks following first -444B, final heap108988 largest73716 stack5036. No user save I/O.
- Draw medians ON/OFF LOAD 537.222/470.269ms (20/12), SAVE 537.642/488.774ms (16/10); pulse LOAD 125.649/116.453ms (11/5), SAVE 127.326/116.635ms (10/3). Mixed pages, owners and lease states, not controlled A/B. First MAIN warm 437.704ms, cold 554.645ms, pulse29.303ms. Resident local path retains stability rather than speed. PDM title 1 overflow; Sector1 73 overflow/5 short writes, max gap602ms, 20 SFX, 0 DMA errors/rejections; not count of audible glitches; audio outside #512. Two clean exits, NULL invariants. No optical proof or merge authorization.



---

<a id="record-566ef95416455b07"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1D_CYD_PASS.md:1`

# PERF-UI P1d — CYD RGB/selector PASS, audio comparison pending (5 December 2026)

#511/#512, independent 82b9b6cd4fc19afed11679111bb46fdd170e5354, CI 47516930443 SUCCESS. Combined P1d 9f721373f118af655a41f8021992a07b120de748, CI 47516938996 SUCCESS, NOT the tested runner. Main observed 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e.
- Runner platformio-device-monitor-261205-232858.log 27567 B SHA256 8d30252e1e661cbecedfee025d38d03efbfda1bfd6e2dc4b7474d5a5914d8c43: embedded independent SHA 82b9b6cd4fc19afed11679111bb46fdd170e5354, 2x8/8 PASS, 64 original RGB +32 regional RGB +16 lease witnesses; heap113488->113044 first case, subsequent exact, largest73716 stack5036. No user save I/O.
- Normal capture platformio-device-monitor-261205-233302.log 331547 B SHA256 25637826d3445079b20e0c0e86e178136fc32f5306ff47f4ed5daf3ebf4cbfeb: independent-compatible P1d behavior, no exact production SHA banner; old /music/opl ADPCM files absent, title silent, Sector1 SFX-only timer-DAC2, SOUND ON is NOT actual music/PDM. 33 full +25 regional +12 pulses =70/70 PASS, no fallback; heap8 min44468 during scratch, largest30708, stack2188. Three V11 slot09 Sector1 loads and three clean exits checkpoint unchanged; no save write. User reports lag. No full audio validation.
- ON median LOAD full502.615ms (12), region396.338ms (8), pulse119.463ms (4); SAVE full503.731ms (4), region414.342ms (5), pulse120.873ms (4). OFF LOAD full403.042ms (15), region317.677ms (5), pulse28.081ms (2); SAVE full454.837ms (2), region309.855ms (7), pulse28.198ms (2). Mixed paths/pages/lease states; not matched A/B. SYS LOAD local pair opens ~191ms, selected arm8 bands 311.822ms, region18 bands414.821ms, full pages ~503ms. Metadata median MAIN62.348ms SYS LOAD50.899ms SYS SAVE75.522ms. No claim of meeting latency target.



---

<a id="record-c355a01cf065e7c5"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1D_PENDING_CYD.md:1`

# PERF-UI P1d — exact same-page dirty-band repaint (pending CI/CYD)

#511/#512, P1c evidence in MILESTONE_PERF_UI_P1C_CYD_PASS.md. Full draw on initial entry, page/mode or any row metadata change, loss of selector owner or failure. One prior successful report + two booleans, no pixel cache or hash authority. Same page and exact row fields: repaint whole 8-row bands covering old/new focus rows and dynamic right pane (64..169 on focus change; prompt160..169 otherwise). Other bands retain prior pixels. Existing pulses unchanged, prior bright state updated after successful pulse. Explicit begin/release invalidate; memory-pressure SD lease close alone does not invalidate LCD. All read base bands and overlay rows preserve original CRCs; base seeks only on gaps; no retry after partial draw. No change to touch, save validation, assets, scratch floors or audio pump within painted bands. Metadata re-read unchanged. No measured gain yet. Runner adds two bytewise old/new comparisons per case, checks omitted bands identical, arm/focus/reject and exact full fallback for row/page/mode change; uses actual base seek and CRC path. Test 8/8, 32 original RGB +16 REGION witnesses per run. Production verify REGION vs FULL, same-page focus changes both directions, pulse/rejection, BACK/reopen/actual load, SOUND ON/OFF; no fallback, inspect memory, audio and timing. Not built locally or validated yet.
 
Integration only: audio P7f pinned 9dcff7d57759fa44bb680815adc039af1b608485, ancestor ca2aa892e4e0dec11f696a0ec64984d5b15acb24 failed CI 47515139949 at test/cyd_test_live_lazy_owners_host.py (extracted suspend lacks EspSdAudioGate and abort declaration); combined fixture uses actual no-op guard extracted from header for inactive host guard only. No audio runtime edit. Preserve upstream report fixtures and SD tree. Independent UI branch never includes audio. Integration never merge to main. Main advanced separately (#510); no main rebase this step.



---

<a id="record-3f28ced1f7e94ba3"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1E_CYD_PASS.md:1`

# PERF-UI P1e — CYD metadata PASS, latency target NOT met (6 December 2026)
#511/#512 independent 4d8ee495e61a1675c156db9d4bdea3783bf9731e CI 47578226378 SUCCESS, combined 34ffbc7543744d253549beaf34033e146dc844e1 CI 47578257534 SUCCESS. Normal esp-cyd-inverted embedded exact combined SHA, capture platformio-device-monitor-261206-000116.log 152328 B SHA256 effa440304cc39c0bf72b7d47fbfc2cf20a12e530f194ec2f1461eb349327d22.
- True PCM/PDM title, intro and Entrance at 300%, no fallback. 16 full/region draws (10 full,6 region), 1 pulse, all PASS; 5 cache HIT 29..30us, 11 MISS 12840..128468us. HIT only SYS LOAD observed, SAVE arm not exercised. No write, no actual load, one clean exit unchanged checkpoint. Invalid V12 slot1 rejected by V11 reader. Minimum scratch heap8 36472, largest32756, stack1772. No runner in this capture; no sound-off A/B.
- SYS SAVE page2 total544380us: open191695, seek361, read234052, close1079, CRC25111, compose8302, LCD36202, audio46456. SD427187us (78.5%). Metadata77892us, presentUs597474 includes font cleanup/other wrapper work; do not double count draw. Same-page LOAD cache HIT still 414..451ms draw; pulse128ms. No retained overlay. 
- Entrance PDM final overflow41, shortWrites1, DMA errors0, maxPumpGap605ms, gapsOverReserve8, 16x480/22050 nominal348ms; title first session overflow2 max408ms, intro overflow0 max232ms. Not direct count of audible cuts. User reports menu microcuts, including software HUB, and persistent selector latency. PDM worker production not enabled. Keep audio work separate.



---

<a id="record-44957263cae30f49"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1E_PENDING_CYD.md:1`

# PERF-UI P1e — same-page presentation metadata reuse (pending CI/CYD)

#511/#512, P1d CYD evidence MILESTONE_PERF_UI_P1D_CYD_PASS.md. Existing successful artReport is the only snapshot; no additional static or dynamic cache. Reuse its rows on same page/mode during active graphical selector, only if not rejected and either SAVE or a LOAD selection armed by existing full validation with a previous HEADER preview. Page change, first paint, rejection, failed LOAD validation, failed SAVE write and reopening reread previews. No metadata reuse for unarmed LOAD; no change to readableSaveExists, confirmation, restore, CRC or write. SD card contents owned by the firmware during modal, not externally hot-edited. Existing pulse report reuse unchanged. LOADUI-META cache=HIT/MISS identifies actual reuse. Host fixture counts preview calls: arm hit, rejection/reopen miss, SAVE arm hit; preserves full validation counters. No hardware gain claimed yet. Draw-local opening cost remains ~191ms in P1d; later investigate alternate verified asset backing without increasing RAM or changing graphics. No new assets.

Combined branch refresh to pinned audio P7g 737e66a7cbdbb856c2c785ec50a9d0f60ba6429e (CI 47516717312 SUCCESS), preserve its runner-only generation pin, no audio runtime edits. Both P1d branches CI green. Test ONLY combined branch for PCM audio: verify git HEAD before build, runner boot SHA + PDM suites present, normal title and map OPEN /music/pcm and PDM-GAME PLAY. Test main LOAD and SYS SAVE/LOAD: same-page arm and slot changes, page change (MISS), rejection (MISS), back/reopen (MISS), SOUND ON/OFF. Runner 2x8/8 LOAD UI RGB, 64 original and 32 region RGB total; no user save I/O. Normal no fallback, compare metadata and total latency, exact load validation, clean owner handback. No local build or hardware result P1e. No main merge.



---

<a id="record-5bcf0f2165101fd5"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1F_CYD_PASS.md:1`

# PERF-UI P1f — CYD PASS and user acceptance (6 December 2026)
PR #512 / issue #511. Exact tested combined SHA 847584f2248bf6170a279404955abb20a2364512, independent candidate b44604a18d35d876e1d67670ada1a3b34380d8f7; CI 47580687577 and 47580679548 SUCCESS. Audio pin P7i c0b8259d2908f387d1f801a1e699f48e6a4ff230, production cooperative, PCM gain250%. User explicitly reports fluid menu navigation; residual microcuts on gameplay -> HUB, not a graphics acceptance failure.
## Physical evidence
- platformio-device-monitor-261206-001305.log 31324 B SHA256 b1a5be890ca9650b5684cb02a5ec207e4859d5bba7735d8f4ad2f847ca8063fe. Exact firmware SHA in boot, esp32-cyd-test-runner-inverted. Two 8/8 PASS, 64 bytewise RGB and 32 region comparisons ROM vs independent SD, 16 lease witnesses; 0 fail/skip/unsafe. First heap111048->110604 then exact for remaining15 cases, largest73716 stack5004, userIO=0.
- platformio-device-monitor-261206-001550.log 249961 B SHA256 b2ad28e0a2323bcce7288601f5d0943c3dc30ee401f34f1900a9078cce22a29d. Exact firmware SHA, esp-cyd-inverted. 22 full +34 regional +7 pulse=63/63 PASS, both modes all four pages, all ROM assetSdOpens=0 assetSdReads=0 residentRam=0, no fallback. Scratch8080; min during40796 largest31732 stack1932. 34 metadata HIT median33us (33..38), 22 MISS median81790us (13463..133527). Actual MAIN LOAD slot09 V11 Sector1 map2 exact 5604 B restore, fresh Entrance session, two clean exits checkpoint unchanged; no actual save write. SOUND ON only; no matched A/B or claim of write validation in this capture.
## Draw time (us, min / median / max, n)
LOAD full 102696 / 118396 / 134429 n14; region37976 / 77845 / 83910 n20; pulse11679 / 12541.5 / 17525 n4.
SAVE full104487 / 121872.5 / 133936 n8; region65565 / 70442 / 77177 n14; pulse12057 / 12135 / 17243 n3.
P1e SAVE page2 example544380us vs P1f SAVE full median121872.5us, indicative ~4.47x; not paired A/B. P1e example regional LOAD ~444ms vs median77.845ms, pulse128ms vs12.5415ms. Metadata and real save validation costs remain separate.
## Flash / audio
CI 47580687577 job145864188709: normal inverted1202601/1310720 B (91.75%,108119 remaining); normal standard1202585 B. Runner inverted1225493 B, bringup1225173 B. Static RAM normal99212 unchanged vs P1e; immutable art195120 B, baseSHA256 c266d60bc9089bed3d38300645bdd1b9e6490bc7acf7807cd75da2e5c9d49313 packSHA256 fc6e67466e46f3615f3f916302f303aef454505e49845787de82cdea903b5eaf. No partition/PAK change.
Entrance PDM final maxPumpGap464ms, overflow27, shortWrites2, gapsOverReserve7, DMA errors0, SFX2. Sector1 max462ms, overflow17, shortWrites0, gapsOverReserve4, DMA errors0, SFX2. Nominal reserve16*480/22050=348.3ms; not actual available headroom or audible glitch count. Title max393ms first and375ms second, intro231ms no overflow. At first HUB open: HUD repaint70 reads/6448B, inventory font10 reads/7030B, list probe and subsequent SYS readable-save validations; first stream interval max432ms, overflows10, not isolated per-operation attribution. Continue audio worker/transition instrumentation in #508, no further UI code changes proposed. No local build. Separate integration branch must never merge.



---

<a id="record-d94ca3eb5b88f0dc"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1F_PENDING_CYD.md:1`

# PERF-UI P1f — exact RGB565 in app flash (pending CI/CYD)
#511/#512, P1e measured metadata success but latency unacceptable. Combined P1e CI 47578257534 job 145856531451 normal inverted uses 1008781/1310720 app bytes; runner inverted 1029281/1310720, bringup 1031385. Exact existing base153600+pack41520=195120 bytes, theoretical inverted app remaining106819 before code/alignment delta; no partition change or raw PAK reservation. Build generator validates all existing band/row CRCs against checked-in tables; outputs const aligned uint8 arrays under build directory, not committed. Runtime reader copies bounded spans from memory-mapped app flash into existing 8080/5760 scratch, same CRCs, composition, LCD bands and audio pumps. No asset SD opens/read, no asset resident heap; font suspend and metadata/save SD remain, separate fontUs/flashUs timing. No alternate SD runtime art fallback; classic fallback on failure as before. Legacy SD lease exercised in runner only, full and regional oracle compares independent actual SD base and overlay bytes versus ROM, both scratch capacities, same 8 cases with 32 RGB +16 REGION witnesses per run, EOF bounds negative. Runner requires matching SD art, production does not. No assets, audio runtime, partition or save semantics changed in UI branch. Combined audio pin c0b8259d2908f387d1f801a1e699f48e6a4ff230 P7i (CI 47579211765 SUCCESS, 250% gain, runner-only concurrent turn experiment; production cooperative). No local build/hardware claim. 
Test combined branch ONLY: first load_ui_rgb twice esp32-cyd-test-runner-inverted (8/8 each, fastSource=ROM referenceSource=SD), then normal esp-cyd-inverted with MAIN LOAD and SYS SAVE/LOAD, all pages, selections, blink, back/actual safe load, sound ON/OFF. Expect [LOADUI-ROM] PASS assetSdOpens=0 assetSdReads=0 residentRam=0, compare draw/present/metadata and PDM gaps; no fallback, heap floors intact. Audio gap reduction not guaranteed. Main not synced or merged (same main observed 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e).



---

<a id="record-59d3012a761fb3c2"></a>

**Retained source:** `ESP32/MILESTONE_PERF_UI_P1_CYD_PASS.md:1`

# PERF-UI P1 — CYD RGB565 PASS; performance objective pending

Issue #511, draft #512. Main 54b9a05d6e71df8826cf6f5669539c637aa2fb37. Exact tested runner SHA bb32d4573c4f109f54e1a47f940854dc9a52907e; production same contextual head, no boot SHA in production capture. PR CI 47506128344 SUCCESS. No merge authorization.

## Evidence (5 December 2026)
- platformio-device-monitor-261205-105700.log, 16463 bytes, SHA256 e4c3aff1f866e89eafcacebf964169c09d1c406d44f2559ac2049689f60b5428. One inverted boot, 8/8 load_ui_rgb PASS, 32/32 RGB565 band comparison reports including both scratch paths and bright/dim pulses; zero FAIL/SKIP/UNSAFE. First case -444 B heap; remaining 7 exact handbacks. Final heap113076 largest73716 stack5036. No user save I/O; no optical proof.
- platformio-device-monitor-261205-110102.log, 221688 bytes, SHA256 13e4e55bbe8ce3aa3e57bb13cb1cc7cf69c234ee0c56efc05b0b173f51413a35. One production inverted boot; 24 MAIN LOAD, 13 SYS LOAD, 9 SYS SAVE draws and 29 pulses, all PASS, no fallback, BATCH scratch8080 throughout; sampled draw heap min43020 B, stack HWM min1852. Two clean SYSEXIT MENU-READY checkpoint unchanged/saveWrite=no. Native 38400 B framebuffer, PSRAM 0, NULL invariants. Legacy title/intro/game music files missing; SFX-only fallback, no PDM admission or acoustic proof. Two final SFX-only streams 716271/548598 frames, zero underruns/recoveries. Sound flag ON does not establish music playback.

| Page | Old reads | New reads | All-owner n | P1 median ms |
| --- | ---: | ---: | ---: | ---: |
| 1 | 190 | 53 | 13 | 511.712 |
| 2 | 162 | 49 | 19 | 500.925 |
| 3 | 162 | 49 | 11 | 500.374 |
| 4 | 102 | 40 | 3 | 464.167 |

Full draws median/p95/max 501.744/512.540/521.375 ms (nearest rank); SD423.781 median, 85.008% cumulative; open190.377, read231.634, seek0.534, close1.090, CRC24.890, compose10.908, LCD34.905, audio0.222 ms. Pulses median/p95/max120.080/120.992/121.042 ms, open89.886, read18.296, SD109.741 ms, CRC2.062 ms. MAIN/SYS LOAD/SYS SAVE metadata medians77.376/53.012/78.296ms. SYS LOAD page counts 1/5/6/1, medians 520.220/501.267/500.689/464.167 ms. Metadata and presentUs not additive with draw total; no end-to-end touch-to-photon. Historical P7a SOUND OFF was different checkpoint/backend/order and is not matched A/B. 2x target not achieved; CRC and read-count improvement proven, storage still dominates. No persistent pixel cache or art change.

## Audio integration (user request)
Pinned audio P7b 59819ececed50b38a02a1de3d8f795786b40b697 (production cooperative PDM, resident worker runner-only). Separate branch agent/esp32-perf-ui-p1-audio-test, replay d8bc31788678c575fbc3bd0814361e810197dc11, exact UI renderer blob from tested P1, registry union, existing P7a metadata and host timing stub retained. Diff vs audio parent exactly esp_load_save_ui.cpp and cyd_test_registry.cpp. Audio branch and main untouched. Never merge integration into main or audio; keep #512 independent. Do not copy sdroot saves/config from audio branch. Use existing PCM SD card. Test runner LOAD UI RGB and production same pages with real SOUND ON/OFF. CI/hardware on combined candidate pending.

## Next
P1b targets measured open latency, especially pulses; investigate explicitly owned read-only handles or alternative immutable asset backing, bounded lifetime and cleanup before modal exit/restore/save/fallback, max open file count, heap, future shared SD arbitration. Keep every CRC, no weakening of validation or user save I/O. Only then consider bounded preview cache/region redraw. No local firmware build claimed.



---

<a id="record-2f68b7f9173296ef"></a>

**Retained source:** `ESP32/MILESTONE_PR241_FEEDBACK_INPUT_LATENCY.md:1`

# PR #241 — input réactif et pickup blanc pulsé (CANDIDAT)

Base SHA exact : `c23d8925ab0b56f2752e23f9f6c344341d931f31` sur la PR #240 encore ouverte. PR empilée pour garder séparés le retrait de champs Render et le changement de rythme. Le log matériel `device-monitor-261031-021905.log` valide #240 (Render 1332, CORE 2300, 2 sorties propres) mais le ressenti Malwrath reste à améliorer. Le cadre blanc `blink=steady` n'interdisait pas à lui seul les mouvements pendant 500ms.

Ce jalon supprime **l'attente systématique de 120ms** avant dispatch d'un tap prêt : le service restaure et présente d'abord le journal tactile exact, puis consomme la commande sans cooldown. Un tap ultérieur admis remplace l'ancien snapshot. Si aucune commande n'attend, le feedback expire normalement à 120ms. Les gardes combat, script WAIT et modales restent strictes.

Le flash pickup 2px blanc partage les **trois pulses 105ms ON / 65ms OFF** du cadre rouge, sur l'horloge inchangée de 500ms. Le tint directionnel demeure rouge-only. Message de pickup topbar toujours 1200ms. Aucun nouveau timer, mémoire, RNG, mutation de monde, tweak de combat/projectile ou optimisation de PlatformVideo_present().

Tests : vrai compositeur dans `damage_cue_timing_host.c` étendu aux pulses blancs et exact restore, source guard `native_input_latency_host.py`, ancien host `hud_weapon_feedback_host.c`. Attendre CI push normal/bringup/trace/host, puis tester clean/flash normal `esp32-cyd` : pickups et FORWARD rapides, LOAD Malwrath 3 projectiles puis réaction, START intro/dialogue/EXIT et LOAD/EXIT, relever `VIEWFLASH BLINK`, `QUEUE/MOVE`, RAM, FNV et erreurs Serial.

**CANDIDAT — aucun PASS matériel ni promesse de FPS, et aucune fusion automatique.** Merger #240 avant de retargeter la PR empilée sur main.



---

<a id="record-488818f450398d72"></a>

**Retained source:** `ESP32/MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md:1`

# SDL-B4 — Retrait des deux hooks mémoire SDL dormants : PASS matériel classic CYD

**Addendum CI post-intégration :** merge de `main` incluant HELP #267 sur la branche B4 au commit `b848954d073597e36b1ad635ce6132ed6d2209d5`, préservant les huit fichiers B4 attendus et le garde HELP dans CI. [Push CI #42545789410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545789410) et [PR CI #42545793940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545793940) **SUCCESS** : SDL-B4 host PASS, ELF normaux / diagnostics PASS, **19 fonctions SDL liées, 1547 B**, comme baseline SDL-A. Le firmware **combiné** affiche pour `esp32-cyd` **+2384 B en sections chargées** et **+21384 B en RAM statique nommée** par rapport au baseline **SDL-A historique** : ces deltas reflètent le `main` concurrent et ne peuvent pas être attribués au nettoyage B4 seul. Aucun test matériel du build combiné ; uniquement du code SDL-B4 déjà testé matériellement et une CI combinée validée.

**9 novembre 2026.** [Issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [PR #278](https://github.com/Kharn27/DoomRPG-RE/pull/278). Base initiale exacte : **`main=ca1aa9aaef8fd7fe04763be0d9e0b15baaf8cff0`** (SDL-B3 fusionnée). **SHA de code fourni pour le flash : `8b09ea6515cb0efca8b2a3e375cef161aed3f4e1`**. Le Serial ne contient pas d'empreinte de firmware ; l'attribution repose sur le parcours de flash utilisateur.

## Frontière B4
Retrait de `SDL_SetMemoryFunctions()` (hook mémoire toujours OK mais sans effet) et `SDL_GetMemoryFunctions()` (miroir de pointeurs libc), ainsi que de leurs prototypes dans le seul header SDL ESP32. Aucune modification de l'ownership réellement utilisé : `SDL_RWFromMem`/`SDL_RWFromFile` continuent d'allouer leur structure avec `calloc`, `SDL_RWclose` ferme le flux FILE et `free` sa structure ; `SDL_LoadBMP_RW`, textures compactes indexées 1/4/8 bpp, transfert d'ownership sans copie, palette/colorkey, `SDL_RenderCopy`, `SDL_RenderPresent` → `PlatformVideo_present()`, framebuffer partagé 160×120 RGB565, PAK et gameplay sont inchangés. Typedefs mémoire SDL conservés tant que le header natif en a besoin.

Garde strict `ESP32/test/sdl_dead_memory_hooks_host.py` : 350 fichiers natifs C/C++/headers sans références aux deux symboles ; contrôle des opérations de possession RWops, textures et présentation. Audit ELF `ESP32/test/sdl_shim_build_ownership_host.py` : présence *interdite* des deux hooks supprimés aussi bien dans les trois ELF candidats que dans les ELF de référence **SDL-A historiques** ; contrôle de parité de l'ensemble de fonctions SDL liées. Tests SDL-A réels C++ et tests SDL-B1/B2/B3 conservés. CI [push #42544410670](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544410670) et [PR #42544454521](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544454521) **SUCCESS** avant la documentation. Firmware normal `esp32-cyd` compilé en CI ; bringup/trace testés logiciellement, pas matériellement. 19 symboles SDL liés, 1547 octets symboliques contre 1547 B du baseline SDL-A ; RAM statique nommée delta 0. Delta sections chargées **-332 B contre SDL-A ancien**, **ne représente pas un gain isolé SDL-B4** ; ne revendiquer aucune amélioration RAM/vitesse/flash.

## Preuve matérielle : `device-monitor-261109-022159.log`

**1 414 lignes, 171 405 octets**, le fichier commence par `[PRERENDER]` (boot ROM initial non capturé), se termine par `[ALIVE] uptime=91055ms`.

- Initialisation PAK, menu natif, partage framebuffer `38400 B`, chargements BMP 4-bpp → textures indexées compactes `[SDL] Adopt packed indexed texture` (8 occurrences). HELP 77 lignes, 7 pages suivantes jusqu'à scroll 49 puis retour MENU ; OPTIONS → VIDEO → BACK → MENU. Luminosité affichée 50 (pas de modification réglage mesurée).
- START, intro complète puis libération `[INTRODISP] recovered=34068`, `/intro.bsp` Entrance CRC32 `623f34e4`, arena compacte `14095 B`; mouvement/tours/strafes, casse caisse transformée en medkit, armures, clip, arme Fire Ext avec dialogue d'aide, porte275 ouverture et fermeture différée, message/dialogue entrée opcode26 event79 puis `EV_NEXTSTATE=19` en continuation, porte verrouillée non mutée ; premier EXIT sans sauvegarde automatique.
- LOAD slot04 : checkpoint **V11**, **5604 B**, état world restauré (ressources, événements/scripts, portes/lignes, caisses, automap, état/topologie/position/activation des monstres, drops). Malwrath sprite322/subtype6 activé à l'ouverture porte113, **trois** cycles de projectiles triples `MALWRATHPROJECTILE CLEAR`/ripostes `MONSTERRETAL COMMIT` avec HP joueur **34→28→21→16**. Changement vers arme0 (hache) puis **un coup critique** `hp=11→0`, `armor=7→0`, `xp=6`, `GIBFX PAINT/EXPIRE`, drop medkit spawn au tile285 et **pickup au même tile** `PLAYERRES COMMIT` ; ouverture porte secrète et suite d'exploration, deuxième EXIT propre.
- **2× `[RAMBUDGET] ... advisory=HEADROOM_OK`** avec marge heap8 `52040` / `51228`, largest8 `86004` en jeu ; **2× `[RESIDENTRESET] ... released=18008 ... empty=1`** ; **2× `[SYSEXIT] MENU-READY`** FNV `1945fafa`, après seconde sortie `heap8=154508` `largest8=110580`. `shapeData=0x0` et `mediaTexels=0x0` aux frontières contrôlées. Aucune panne panic, WDT, assert, abort ou allocation failure visible.
- **6× `[NATIVEFRAME] BOUNDARY-INLINE`** (1 occurrence logical15, 5 logical49) : diagnostic historique existant, non corrélé à un échec de session et **pas de parité pixel-perfect générale démontrée**. Aucun test de mort joueur ni écriture de sauvegarde pendant ce log.

## Verdict / intégration concurrente

**SDL-B4 PASS sur firmware `esp32-cyd` normal** pour la frontière retirée. Après code testé : rapport et mise à jour de `PORTING_STATUS.md` / `DOCUMENTATION.md`, initialement **docs-only**. Durant la validation, `main` a reçu **PR #267 (HELP natif/UI)** : main est passé de `ca1aa9aa...` à `a6f6f0ca05545141dc3eb90b64079647de34dd4a`. Cette fusion modifie les composants HELP et le workflow CI, **sans toucher au shim `esp32_sdl.cpp`, à `ESP32/include/SDL.h` ou à ses audits**. Toute fusion de `main` sur cette branche nécessite préserver les étapes de test de PR #267 et celle de SDL-B4, puis **réexécuter la CI**. Le test matériel utilisateur atteste le code SDL-B4 au SHA `8b09ea65...` avant la combinaison avec PR #267 ; ne pas prétendre avoir testé physiquement cette combinaison.

Suivant : relire `main` exact après fusion avant tout jalon SDL suivant.


---

<a id="record-5bcc64911a58fc5d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:80`

## PERF-UI P1 — RGB565 CYD PASS, SD bottleneck still open (5 December 2026)

PR [#512](https://github.com/Kharn27/DoomRPG-RE/pull/512), issue [#511](https://github.com/Kharn27/DoomRPG-RE/issues/511), [evidence](MILESTONE_PERF_UI_P1_CYD_PASS.md). Tested runner exact SHA `bb32d4573c4f109f54e1a47f940854dc9a52907e`, production capture contextual same candidate (no embedded SHA), PR CI 47506128344 SUCCESS. One runner boot 8/8 PASS, 32/32 bytewise RGB565 comparisons, zero FAIL/SKIP/UNSAFE; heap113520->113076 first case, exact thereafter, largest73716 stack5036. Production 46/46 full +29/29 pulse PASS, 53/49/49/40 reads vs190/162/162/102, no fallback, scratch8080 B, sampled min43020 B stack1852. Median full501.744ms, SD423.781ms (85.01% cumulative), open190.377ms, read231.634ms, CRC24.890ms, LCD34.905ms. Pulse median120.080ms, open89.886ms. Not a 2x improvement; P7a not matched A/B. Legacy music files absent; SFX-only, no PDM validation. Two clean menu exits checkpoint unchanged. No merge authorization. Separate disposable audio integration branch `agent/esp32-perf-ui-p1-audio-test`, pinned P7b `59819ececed50b38a02a1de3d8f795786b40b697`, replay `d8bc31788678c575fbc3bd0814361e810197dc11`; never merge integration into main. P1b target repeated asset open overhead with explicit ownership/close and heap/SD arbitration review; no asset or production audio change here.




---

<a id="record-af4c66f004a53cc2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:248`, `ESP32/DOCUMENTATION.md:244`

## PERF-DUALCORE P8a FINAL — CYD measurement PASS / worker REJECTED (1 décembre 2026)

PR [#493](https://github.com/Kharn27/DoomRPG-RE/pull/493), [audit et preuve P8a](MILESTONE_PERF_DUALCORE_P8A_PENDING_CYD.md). Base main `590fb760863f1130ed3baa76f3e535d659117333`, candidat contextual `49b7f33e580a4eb268e420e7bdb62c8d3944238e`. Sector1 slot05, 48/48 P8SPRITE (41 normal/7 preview), 278 sprites source, 0–34 candidats. Travail pur géométrie/tri/FNV médiane98,5us, max218us; 5 scènes >=20 candidats médiane167us, maximum >9x sous seuil2000us; total5001/134296us scan (3,72%). Aucun worker rentable démontré, pas de gain FPS apparié. CYD : heap8 boot202928/post-IRQ50868 largest38900, six tâches, IPC0 HWM404B, IRQ0 gameplay3548419 frames, 88 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publish488ms; 68 tours ordonnés/443 délivrances, 131/131 continuations, MAPFLASH HIT/48 RA2B flash SD=0, NULL, EXIT propre. CI du probe push46546392460/PR46546428447 **FAIL** SDL-F28 inverse historique P2l, test admission non exécuté. Retrait complet du probe et restauration exacte des trois blobs firmware/config/test du main P7, aucun oracle affaibli. Diff final documentaire uniquement, CI finale requise avant fusion, pas de merge automatique. Pas de nouveau flash requis pour la doc seule; couverture matérielle P8 limitée à Sector1. Ne pas relancer un worker permanent pour un gain sub-ms; DMA LCD relève d'un chantier séparé.

---




---

<a id="record-ab54af48ac534ed4"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:254`, `ESP32/DOCUMENTATION.md:250`

## PERF-DUALCORE P7a–P7g FINAL — CYD + CI PASS (1 décembre 2026)

PR [#488](https://github.com/Kharn27/DoomRPG-RE/pull/488), [bilan final P7g](MILESTONE_PERF_DUALCORE_P7G_PENDING_CYD.md), [P7f](MILESTONE_PERF_DUALCORE_P7F_PENDING_CYD.md), [P7d](MILESTONE_PERF_DUALCORE_P7D_PENDING_CYD.md). Firmware testé `4bee868ae15406d3fe89479dcbcfc4300b37101c`, base main `8eca2bd3ae931323c0fa215142fc33b843f5396f`; CI push 46540957076 / PR 46540964387 SUCCESS. CYD : Sector1 slot05 → menu → Junction → Entrance → M_INTER résumé → Junction → Sector2 → menu. Quatre cycles complets TG1T1 IRQ0 gameplay (3 219 896 frames, 1 195 537 133 cycles corps ISR modulo 32 bits par piste, ~4,98s CPU/146s audio), menu/intermission IRQ1, six tâches, IPC0 pile libre 404B, ring unique 16KiB, aucune tâche permanente ajoutée, 61 SFX sur pistes gameplay sans rejet/drop, zéro underrun/recovery/gapOver90us, M_INTER prêt 66ms avant présentation. P7g retire observateurs P7/P2J du build normal, conserve caches P1 et RA2B : heap8 boot 201860→202928 (+1068B), Sector1 même slot post-install 49904→50868 (+964B), largest34804→38900, min ALIVE global49296B. 62 tours ordonnés /44 délivrances, 12/12 continuations IA, NULL shapeData/mediaTexels, MAPFLASH reuse, deux sorties menu. P7c FNV et P7e ADPCM workers expérimentaux retirés (coût RAM/benefice insuffisant; CI historique en échec sur ces candidats, pas de waiver). P7d désactive uniquement stats P1, conserve caches; P7f conserve SD/mix/gameplay/rendu Core1, IRQ0 alloué/libéré via IPC synchrone existant aux frontières de piste, accès ring atomiques, garde mémoire intacte. Aucune accélération FPS appariée démontrée. Sector2 reste route audio inconnue/deferred, cinq attaques chaingun vs subtype4 refusées multi-loop-presentation-family (frontière existante à vérifier séparément); SOUND OFF/ON, EOF gameplay et faute d'IRQ non exercés. Firmware gelé, documentation seule post-test; PR prête à revue/fusion après CI du HEAD et vérification main. Pas de merge automatique. Suite éventuelle P8: audit ciblé du vrai travail indépendant et mesuré, aucun worker permanent sans gain net et budget démontré.

---




---

<a id="record-5f8682764e7a15cd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:302`, `ESP32/DOCUMENTATION.md:298`

## PERF-GAME P6c — CYD regression PASS; final candidate (29 novembre 2026)

[Evidence](MILESTONE_PERF_GAME_P6C_CYD.md), #485 Draft, contextual tested HEAD `3f2a543925f4ce88f746317d35877488d00fe5f7`, push 46190206503 / PR 46190211564 SUCCESS. 48 COMPLETE, 237 delivered, 132/132 continuations, 27 AI14NOMOVE (fallback attack not witnessed), min ALIVE heap8 47064, 50 SFX, no audio drops/rejects/underruns/recovery, max publish gap476ms, 3 flash HIT no writes, two menu exits, no save, NULL invariants. Five strict matched presented scene keys preserve full/world FNV and geometry; worldUs differences -155..+58us, no isolated or material gain proven. P2 last periodic 32 skips, unknown0; P5c dueMismatch25/66, strictLate3, no first skip authority. Stop speculative renderer micro-optimization; retain exact P6b/P6c, leave replay/budget/input/core scheduling separate. No firmware change after test on this candidate.

---




---

<a id="record-4d22afbfd7a72ff2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:308`, `ESP32/DOCUMENTATION.md:304`

## PERF-GAME P6b — CYD regression PASS (28 November 2026)

[Evidence](MILESTONE_PERF_GAME_P6B_CYD.md), #485 Draft, contextual tested HEAD `97bae0840731402431738799c11f9479f7b318ee`, both CI SUCCESS. Sector1 slot05 → menu → fresh Entrance → menu, 72 COMPLETE records, 332 delivered, 122/122 continuations, heap8 ALIVE min43452, 85 SFX, zero drops/rejects/underruns/recovery, max audio publish489ms, 2 flash HIT no writes, NULL invariants. Last periodic P2 22 skipped; P5c still rejects first-frame authority. Sector1 physical RA2B median world16258us (43 samples, no paired gain). P6c exact constant-depth visibility span candidate pending CI/CYD; #456/#457 closed not_planned; no new input/IA/audio/presentation policy. No new hardware claim.

---




---

<a id="record-cdbbbb7b919e170d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:320`, `ESP32/DOCUMENTATION.md:316`

## PERF-GAME P6a + AI14 A4 P11/P12 — test groupé CYD (28 novembre 2026)

[Rapport](MILESTONE_PERF_GAME_P6A_AI14_GROUPED_CYD.md), #483 + #481, candidat `ffc464db9940d94a85b2665644deb286d30aa586`, CI combinée SUCCESS. 46m58s, 795 COMPLETE, 395 membres, 26/26 continuations, heap8 min41588, 658 SFX sans drop, zéro underrun, trois flash HIT sans écriture, deux SAVE, sortie propre. Régression globale PASS; gain P6a non mesuré, P11 fallback/P12 nouvelles attaques non observés directement. #484 EV_INCSTAT scientifique Junction confirmé; #473 flash visuel carte jaune/Troop signalé, causalité non prouvée. Aucun changement firmware post-test.

---




---

<a id="record-de2ea833d89ddff2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:326`, `ESP32/DOCUMENTATION.md:322`

## PERF-GAME P5c — diagnostic CYD PASS; first-goal expansion rejected (28 November 2026)

[Evidence](MILESTONE_PERF_GAME_P5C_CYD.md), tested `94f7fe5666bb6774f65bd50d6ceb3aaf525bba2a`. 94 turns, 681 members, 280 exact rollbacks, 29 strict confirmations/585 first, four changed FNV, seven late, 119/213 phase-only mismatches, one of two cross-leaf mismatches. No new skip authority; P2 unchanged. Heap8 minimum47440, zero music underrun, two SFX drops (#382). Prioritize exact intra-frame renderer work instead of broad first-goal reuse. Integrated AI14 main needs regression validation.

---




---

<a id="record-d82e11f5fd528896"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:338`, `ESP32/DOCUMENTATION.md:334`

## PERF-GAME P5a–P5b — diagnostic CYD + CI PASS (28 novembre 2026)

PR [#480](https://github.com/Kharn27/DoomRPG-RE/pull/480), candidat `81783c971822889a20feaacff015a099e99aace5`, [P5a](MILESTONE_PERF_GAME_P5A_CYD.md), [P5b](MILESTONE_PERF_GAME_P5B_CYD.md), CI push 46155284467 / PR 46155290762 SUCCESS. Mutation réelle activation/révélation/visite, latch conservateur reset/restore, masque avant/après et oracle hôte des vrais propriétaires. P5b Sector1: 102 tours, 801 actions, 151 chaînes, 302/302 rollbacks, dernier relevé 1067 builds spatiaux sans échec; heap8 initial48780, HIT flash sans écriture, sortie propre. 45/45 candidats stricts concordants (707 premiers), 455/832 égalités FNV coût observé 36.499s dont 19.077s LCD; aucun premier rendu supprimé, aucun gain revendiqué. 114 SFX joués, 5 drops/rejets (#382), musique zéro underrun/recovery; pas de PASS audio intégral ni attribution à P5b. Consolidation diagnostique autorisée, code testé gelé. Priorité : témoin indépendant du dernier déplacement, propriétaires exhaustifs, commit LCD et phases; fail-closed, aucun skip fondé sur FNV seul.

---




---

<a id="record-e4b7c8cf06de1b22"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:356`, `ESP32/DOCUMENTATION.md:352`

## PERF-GAME P4a–P4m + STORE-HUD — consolidation CYD + CI PASS (28 novembre 2026)

Branche `agent/esp32-perf-game-p4`, candidat firmware `305cc401b8986d73c474afb1f0e9205f9937bd25`, CI [46141792752](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46141792752) SUCCESS, base MAPFLASH-V2 main `07e1557050394fe84a7f029eb0ffd69a20d215a4`. [P4m et preuve intégrée](MILESTONE_PERF_GAME_P4M_PENDING_CYD.md), [P4l](MILESTONE_PERF_GAME_P4L_PENDING_CYD.md), [STORE-HUD](MILESTONE_STORE_HUD_CLOSE_PENDING_CYD.md). Optimisations retenues : masques sprite SWAR/CLZ, logs activation compacts, runs plane LRU/pixels, topologie FNV préfixe immuable et recount évité pour relink tile-only, tri sprite dense exact, collecte plane par groupes. P4g mesure égalité FNV sans autorité de skip. P4h rejet RAM/audio et P4i rejet lease/oracle : changements expérimentaux retirés. Correction HUD store via repaint live avant world render, refus validé CYD, achat couvert hôte uniquement. Dernier test Sector1 V11 : 24/24 tours, 180 actions, 40 chaînes, 80/80 rollbacks, 260 builds spatiaux sans échec, MAPFLASH-V2 HIT 0 erase/write, 48 frames flash SD=0, heap8 en jeu48884, 14 SFX sans underrun, EXIT propre. Pas de gain P4m chiffré isolé, pas de transition/nouveau SAVE dans cette dernière capture. Priorité suivante : réduction de redraws prouvés, réutilisation bornée de travail renderer, analyse coûts publication; ne pas réintroduire cache de lignes P4h ni élargir les leases sur simple égalité FNV. Fusion proposée, non exécutée.

---




---

<a id="record-31d28509a70f9639"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:368`, `ESP32/DOCUMENTATION.md:364`

## PERF-GAME P3b–P3n — consolidation CYD + CI PASS (28 novembre 2026)

PR [#472](https://github.com/Kharn27/DoomRPG-RE/pull/472), candidat `31277b70e4cf29c1149aeef21ba9a6efc4f25e28`, double CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46124985875) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46124991136) SUCCESS. [Rapport P3n](MILESTONE_PERF_GAME_P3N_PENDING_CYD.md). Sector1 slot05 puis Entrance neuve: 34/34 tours non vides, 270 actions, 120/120 continuations Phantom exactes, 26 préfixes vides par contrat, 37 SFX sans rejet/underrun, 12 portes, 10 pickups, deux EXIT propres, NULL invariants. Optimisations cumulées P3b–P3n sans changement volontaire des règles gameplay, validation transactionnelle maintenue. Le renderer reste dominant (75.47% de la phase mouvement échantillonnée), pas de benchmark apparié. Limites #473/#382 et IA historiques ouvertes. Accord utilisateur de consolidation; candidat code gelé après test.

---




---

<a id="record-58b627ea83ec364f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:374`, `ESP32/DOCUMENTATION.md:370`

## PERF-GAME P2–P3a — PASS consolidation CYD (27 novembre 2026)

PR #464, candidat intégré `99326ee5f9cb08c1f46562b3a19305840deaecdc` (SHA contextuel, absent du Serial), CI push [45908410747](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908410747) et PR [45908419098](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908419098) SUCCESS. Optimisations conservées: reuse borné des continuations invisibles, coalescence cosmétique, sprite/wall/PAK, FNV byte-exact, lampe physique du tour ennemi, cache compact 18088B/15360B/256 entrées (1024B récupérés), frontière large O(1). Aucun changement gameplay volontaire ni relaxation des réserves audio.

Capture `platformio-device-monitor-261127-000417.log`, 1398363 B, 10171 splitlines, SHA256 `25b6d3d04937f45721b772d9b1d289cecf99ac9777566e26179bdd9b64d84deb`. Uptime final1062952ms; cinq sessions READY (Entrance neuve, Junction slot01, Sector1 transition, Sector1 slot05 et slot02), toutes shapeData/mediaTexels NULL et cache18088B. 253/253 tours non vides (192 membres délivrés), 44 tours préfixe vide sans COMPLETE par contrat, 25 chaînes Phantom, 47/47 plans/commits, 23 fins à trois goals + 2 attaques anticipées, 12 defers subtype10 historiques, 9 blocages input combat. Tous compteurs différentiels publiés à zéro mismatch/failedBuilds; P2CLEAN dernier snapshot192 renders/64 rejectedBoth/45 continuations/12 skips/unknown0 (cumul intersessions). Audio cinq prestarts ready=1 failClosed=0; Entrance post-ring47940B (836B au-dessus seuil47104), heap8 jeu minimum observé41968B après allocations paresseuses; Junction56628, Sector1 47308/48536/48616B. 268 SFX joués (207+4+34+23+0), zéro rejet/overflow/cursor gap/drop/underrun/recovery; 2 gaps publication >500ms (567/506ms), cinq handoff discards cumulés, pas de coupure observée par compteurs. Menu thème0->1 sauvegardé. Slot02 V11 5604B écrit atomiquement puis restauré (player e34d854d, arena82d2ee25, script b58c82cd, lines ed9a8949, textures46fe54be, resources31, removal2ce1b85f, automap056a8ee6, monsters c4a8a79f, topology77847780, positions b5857d03, activation264ba559); exit sans nouvelle écriture, menu et musique relancés. Aucun DIAG/FAILED/crash. Six TOUCHFEEDBACK SKIP overlay-unavailable en menus, inputQueued=yes fatal=no; pas de preuve visuelle directe de la lampe sur cette capture (P2V utilisateur confirmé). Aucun benchmark global apparié, replay #447 et limites IA subtype10/death restent ouverts. Autorisation utilisateur de fusion explicite après PASS; documentation seulement après test. Détails et historique: [milestone P2–P3a](MILESTONE_PERF_GAME_P2A_PENDING_CYD.md).

---




---

<a id="record-369efe61943bc9d7"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1294`

## PR #278 — SDL-B4, hooks mémoire SDL dormants retirés : PASS CYD normal (9 novembre 2026)

**Contrôle de l'intégration avec la PR HELP #267 (commit `b848954d...`) :** [CI push #42545789410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545789410) et [CI PR #42545793940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545793940) **SUCCESS**. Les 19 symboles SDL restent liés / 1547 B. Sur le **firmware combiné**, l'audit voit **`ram_named_bytes=+21384 B`** et **`loaded_sections_bytes=+2384 B`** sur `esp32-cyd` **par rapport à l'ancien baseline SDL-A**, du fait du nouveau `main` reçu en cours de B4 ; ces écarts **ne mesurent pas l'effet isolé SDL-B4** (qui était à delta RAM statique 0 avant intégration). La combinaison est couverte logiciellement mais **pas physiquement par ce log**.

**Code testé via procédure de flash utilisateur : `8b09ea6515cb0efca8b2a3e375cef161aed3f4e1`**, [PR #278](https://github.com/Kharn27/DoomRPG-RE/pull/278), base initiale `main=ca1aa9aaef8fd7fe04763be0d9e0b15baaf8cff0`. Suppression ESP32-only de `SDL_SetMemoryFunctions` et `SDL_GetMemoryFunctions` + prototypes, sans changement de `SDL_RWops` (`calloc/free/fclose`), BMP, textures indexées 1/4/8 bpp, palette, blit, framebuffer, présentation `PlatformVideo_present`, PAK, gameplay ni desktop. Garde natif fail-closed sur 350 fichiers et absence vérifiée dans les **ELF candidats ET baseline SDL-A** ; **19 symboles SDL liés / 1547 B symboliques**, RAM statique nommée delta 0 ; ne pas attribuer les **-332 B sections chargées vs ancien SDL-A** à B4. CI [push #42544410670](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544410670) et [PR #42544454521](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544454521) SUCCESS sur le code testé.

**Log `device-monitor-261109-022159.log` : 1414 lignes / 171405 octets** ; MENU, HELP 77 lignes (scroll 0→49), OPTIONS/VIDEO, START/intro, Entrance, caisse/objets/porte275/dialogue opcode26 repris en 19, EXIT ; LOAD V11 slot04 (5604 B), Malwrath sprite322 **trois ripostes triples** (HP joueur 34→28→21→16), **hache critique une attaque** (ennemi 11→0), GIBFX, butin medkit ramassé, porte secrète puis EXIT. **2× HEADROOM_OK** (marges8 52040/51228), **2× RESIDENTRESET empty=1** (`released=18008`), **2× SYSEXIT MENU-READY** (FNV `1945fafa`), largest8 86004 en session, `shapeData/mediaTexels=NULL` aux checkpoints, pas de crash/WDT. **Six** diagnostics `NATIVEFRAME BOUNDARY-INLINE` observés sans régression SDL-B4 attribuable. Pas de test matériel boot ROM complet ou death/retry. **PASS pour le périmètre**. [Rapport complet](MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md).

**Concurrence GitHub :** une PR HELP #267 a fusionné dans `main` pendant B4 (SHA observé `a6f6f0ca...` après fusion). La combinaison de ces deux branches exige une fusion contrôlée, conservation des tests des deux chantiers, et une CI verte après intégration ; **le log matériel prouve le firmware B4 avant cette combinaison**, pas le nouveau HELP sur le même build.

---




---

<a id="record-8b5ab33e458a5075"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1734`

## PR #236 — jalons A/B + cache immutable BSP : PASS matériel ciblé, performance récupérée (28 octobre 2026)

**État actuellement validé sur vrai classic CYD, profil normal `esp32-cyd` : code `b21b4c651f517749964fbedec316a8020d2f0a85`**, branche `agent/esp32-render-retire-desktop-handles`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236), base `main=3635b17fbab573ac67343034c1cdbb8408244623` (SHA attribué à la campagne de flash, pas de fingerprint binaire embarqué). **CI code testé** : [push #40609389808](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609389808), [PR #40609395639](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609395639), **SUCCESS 75 étapes chacun**, tests hôte, firmware normal, bringup, trace. Le texte plus bas sur « B lente / PR Draft » est **historique et désormais supplanté** par le présent état : la lenteur était réellement mesurée, puis le parcours BSP répété a été identifié et corrigé de façon bornée. Il n'est pas prouvé que le retrait des sept flags causait ce ralentissement.

**Changement natif permanent :** les 7 flags raster desktop restent inaccessibles depuis la build ESP32 ; `skipCull` et `spanMode` restent. Le renderer partage maintenant un index lazy en BSS `uint16_t[1024]` (2048 B) des **feuilles BSP du sprite source immutable** ; invalidation sur arène pointeur/FNV, compte de nœuds et de sprites ; pour cartes avec plus de 1024 sprites, parcours d'origine ; nœud invalide : fail-closed. Aucun `shapeData`, `mediaTexels`, ZIP runtime, mutation/ownership world/monster, ni allocation par image ajouté. Test hôte réel couvre hit cache, invalidation, état visible courant, fallback oversize et fail-closed. Les profils `[SPRITEORDER]`/`[SPRITEPHASE]`/`[SPRITEFLASH]` bornés (16 samples) restent temporairement dans **le code testé** : ne pas les retirer dans un commit post-PASS sans nouveau test CYD.

**Mesures comparables LOAD V11 slot04 sur CYD, code instrumenté avant cache `eab4252` → avec cache `b21b4c6`** (µs) : `LARGE-WARM leafUs 13405→460`, `postScanUs 17058→349`, `orderUs 54605→17469`, `spriteUs 75565→37950`, `totalUs 122638→85205`; `SMALL-WARM spriteUs 79188→41957`, `totalUs 140603→105151`. Premier `VIEWANIM MOVE` même slot `139697→91560 µs` ; scène post-combat `101153–122442 µs` selon le point de vue. **Ne pas confondre ces comparaisons instrumentées avec A sans trace**, et ne pas comparer deux armes différentes pour le coût des tirs. La phase `world` LOAD LARGE-WARM reste `~25 ms`, flashReads `~0,25 ms` ; le gain est CPU, pas SD. `frameFNV` warm courant `92d59b31` (déjà observé dans les précédentes campagnes lors d'un autre contexte d'animation), versus `6f93d442` dans le témoin immédiatement précédent : **pas de revendication de parité pixel déterministe entre sessions** ; les FNV internes `arena=c3882516`, restore `beaeaccc/50e16fe3/e2a9d90a`, menu `0f2c9fc3` restent cohérents, sans anomalie visuelle signalée.

**Fonctionnel matériel PASS ciblé** : LOAD slot04, snapshot 30 monstres exact, menu armes et changement d'arme, marche/rotation, porte113 en 4 frames, Malwrath322 (trois projectiles 204 par riposte, dénouement après animation), mort/loot du monstre, pickups, portes de secret112/111 (+5 XP), EXIT sans sauvegarde, `[RESIDENTRESET] 139900→157908 released=18008 empty=1`, MENU `0f2c9fc3`. Gameplay `heap8=111972 largest=86004` versus avant cache `114036 largest=86004` (2 Ko BSS + empreinte fixe supplémentaire), marge `RAMBUDGET HEADROOM_OK`. `shapeData=mediaTexels=NULL`. Pas de panne, fuite ou écriture de sauvegarde observée. **Limites** : pas de validation toutes cartes, de SAVE neuf, d'endurance prolongée, de fingerprint binaire ou de parité pixel par instant strict ; ne pas transformer le PASS ciblé en certification exhaustive. La PR est maintenant prête pour revue/merge par l'utilisateur, aucun merge automatique.

**Retest B après nouveau flash, puis deuxième LOAD slot04 sans reboot : ralentissement confirmé, répétable (27 octobre 2026).** LOAD 1 : SMALL-WARM sprites `71667 µs`, LARGE-WARM sprites `67636 µs`, premier MOVE `116594 µs`. LOAD 2 : `71698/67690/116798 µs`. Premier B avant reflash : `71700/67693/116296 µs`. Par comparaison, A affichait sprites `37952/34117 µs` (pas encore reflashé comme témoin contrôlé). Le coût world reste `~24.7–25.0 ms` LARGE-WARM et RAM `114044` ; les volumes physiques et frame de référence `6f93d442` se retrouvent sur le deuxième LOAD, le premier LOAD post-reflash produit `92d59b31` du fait du contexte d'animation. EXIT du premier LOAD propre (`RESIDENTRESET 141972→159980 released=18008 empty=1`). Le second LOAD a entraîné une mort normale en combat ; le menu de mort a refusé MAIN avec `DEATHMENU DEFER route-backend-unowned` : fonctionnalité différée connue, **pas une sortie validée** sur le second run. **Performance non validée, PR DRAFT jusqu'au témoin A/B**, même si B semble stable. Voir milestone PR236 B.




---

<a id="record-42f3dbc11b87320d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4153`

## PR #279 — Root-C, retrait du compteur desktop `memoryBeg` : PASS CYD (9 novembre 2026)

**Code testé sur le vrai CYD normal** : `86615771130812a7b92154eada6e712da3695490` ([PR #279](https://github.com/Kharn27/DoomRPG-RE/pull/279)), base initiale `main=0926d0f51713cc39af860d0568957a1568e2c9ad`. `DoomRPG_t::memoryBeg` était écrit une seule fois au boot natif et non lu dans les 350 sources/headers ESP32 ; il reste dans les ABI desktop/oracle mais est retiré de normal/bringup/trace, ainsi que son unique initialisation native. **`DoomRPG_t=196 B` vs 200 B**, somme structures au boot `Render=112 Game=0 Canvas=40 Total=844`, coût enregistré du root `[CORE] DoomRPG used=212` vs 216 auparavant (inclut frais d'allocation). **Gain de 4 B de structure confirmé, pas d'extrapolation de delta de heap général**, de FPS ou de flash. `imageMemory` conserve ses mutations actives dans `esp_doomrpg_image_resources.c` et `graphSetCliping` sa garde de sécurité intro ; pas de changement de PAK, framebuffer, gameplay ni fatal. Nouveau test hôte `native_root_memorybeg_retirement_host.py` : scan fail-closed et vraie ABI négative CYD / positive desktop/oracle ; contrat Root-B 196 B ajusté. [CI du SHA code #42546383792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42546383792) **SUCCESS** (trois profils et harnais hôte).

**Log réel `device-monitor-261109-224309.log` : 1617 lignes / 207681 octets**, contient le boot ROM complet : SD/PAK OK, PSRAM=0, `[CORE] DoomRPG used=212`, `Engine structs Total=844`. START, intro complète, Entrance, mouvements/rotations, porte275, dialogues 26→19, caisses et prises de ressources, premier HUB/EXIT ; LOAD V11 slot04, porte113, Malwrath322 **trois ripostes à trois tirs** et mort avec drop récupéré, ennemis suivants, secret et second HUB/EXIT. **2× `HEADROOM_OK`** (marges8 30792/29980 B), **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `largest8=61428` en sessions une fois cache MAPFLASH activé (`86004` pendant startup) et `shapeData/mediaTexels=NULL`. Pas de panic, WDT ou erreur fatale. Huit `NATIVEFRAME BOUNDARY-INLINE` observés, connus et non imputables à Root-C ; HELP et death/RETRY non testés. **PASS matériel ciblé ; code du SHA flashé figé**, commits post-test de cette PR docs-only jusqu'à intégration contrôlée du nouveau main, puis CI de combinaison obligatoire avant merge.

---




---

<a id="record-88de92fb4d4f6e06"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1199`

## SDL-B4 — Retrait des hooks mémoire SDL inutilisés : PASS CYD (9 novembre 2026)

**Après fusion contrôlée avec le `main` HELP #267**, les CI [push #42545789410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545789410) et [PR #42545793940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545793940) sont SUCCESS. `esp32-cyd` conserve 19 symboles SDL / 1547 octets symboliques. Comparé à **l'ancien baseline SDL-A** et non à la seule PR B4 : sections chargées **+2384 B**, RAM statique nommée **+21384 B**, correspondant à la combinaison d'un `main` HELP plus récent avec B4, **non attribuables à ce retrait SDL**. Pas de PASS matériel spécifique pour cette combinaison ; le log B4 couvre l'état antérieur de HELP.

[PR #278](https://github.com/Kharn27/DoomRPG-RE/pull/278), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Retrait strict des façades `SDL_SetMemoryFunctions` (no-op) et `SDL_GetMemoryFunctions` (retour des pointeurs malloc/calloc/realloc/free), avec leurs seuls prototypes ESP32 ; ownership réel `SDL_RWFromMem`, `SDL_RWFromFile`, `SDL_RWclose`, BMP PAK, textures indexées 1/4/8 bpp, framebuffer partagé et `PlatformVideo_present` inchangés. Garde `ESP32/test/sdl_dead_memory_hooks_host.py` sur **350** fichiers et audit `sdl_shim_build_ownership_host.py` attestant l'absence des deux symboles dans les ELF candidats **et** les ELF SDL-A historiques. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544410670)/[PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544454521) SUCCESS pour SHA code `8b09ea6515cb0efca8b2a3e375cef161aed3f4e1`, **19 fonctions SDL liées / 1547 B symboliques**, RAM statique delta 0, pas de gain isolé B4 prétendu.

**Test réel normal CYD** : `device-monitor-261109-022159.log`, 1414 lignes (171405 B), commence en PRERENDER, pas au boot ROM. HELP (7 page-down), OPTIONS/VIDEO, START+intro+Entrance, caisse/ressources/porte275/dialogue26→opcode19, retour menu, LOAD V11 slot04, Malwrath 3 ripostes triples, tué d'une hache critique 11→0, gib et medkit drop ramassé, porte secrète, second EXIT. **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, largest8=86004 jeu, `shapeData/mediaTexels=NULL`, pas de panne fatale. **6 diagnostics BOUNDARY-INLINE** à suivre séparément. [Rapport complet](MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md).

La PR HELP #267 s'est fusionnée sur `main` entre le code test B4 et la doc ; garder sa nouvelle étape CI et comparer après fusion contrôlée. Le log matériel concerne le code B4 **avant** la combinaison. Aucun chemin SDL actif n'est altéré par B4.

---




---

<a id="record-0d1492fae72424d3"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:3095`

## Root-C — suppression de `memoryBeg` desktop du root CYD : PASS matériel (9 novembre 2026)

[PR #279](https://github.com/Kharn27/DoomRPG-RE/pull/279), firmware normal SHA `86615771130812a7b92154eada6e712da3695490`. `DoomRPG_t::memoryBeg` (mémoire au démarrage du moteur desktop) n'avait aucun lecteur natif ; retrait de son unique initialisation et du champ uniquement sur ESP32 normal/bringup/trace, desktop/oracle inchangés. `DoomRPG_t` **200→196 B** ; boot `Render=112 Game=0 Canvas=40 Total=844`, `[CORE] DoomRPG used=212` contre 216 précédemment, sans prétendre à un gain net universel. `imageMemory` est réellement écrit par le chemin image natif et **doit rester** ; `graphSetCliping` reste nécessaire à la garde intro. CI [#42546383792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42546383792) SUCCESS : trois builds et ABI desktop/oracle + scan source fail-closed. `device-monitor-261109-224309.log` (1617 lignes) : boot, START/intro/Entrance, porte, dialogues/ressources, EXIT, LOAD V11 slot04, combat Malwrath triple projectile (trois ripostes), mort/drop, secret, second EXIT ; **2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT MENU-READY**, PAK prêt, `shapeData/mediaTexels=NULL`, zéro panic/WDT. Huit diagnostics `NATIVEFRAME BOUNDARY-INLINE` observés sans lien démontré ; HELP et death/RETRY non exercés. Test CYD normal uniquement, bringup/trace vérifiés logiciellement. **Le firmware testé reste inchangé après PASS**.

---



