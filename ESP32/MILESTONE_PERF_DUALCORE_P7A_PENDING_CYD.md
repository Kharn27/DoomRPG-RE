# PERF-DUALCORE P7a — PENDING CI / CYD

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
