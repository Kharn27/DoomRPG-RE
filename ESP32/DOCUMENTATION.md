# ESP32 — technical handbook

Current implementation checked against main `b0b293fc23e0f6c39609b1923384c04aff91015f` (29 December 2026).
This is the working specification/navigation, not a chronological journal. Read only the
section relevant to the task. Native headers, implementation and tests control exact contracts.
For status and hardware scope see [PORTING_STATUS.md](PORTING_STATUS.md).

**Knowledge capitalisation:** [reference/README.md](reference/README.md) indexes the retained
technical record by subsystem and former filenames. It is in this checkout, not in Git
history. Exact original layouts, decisions, negative results, fixture identities, validation
procedures, measurements and proof scopes remain searchable there. An old PASS, PENDING or
API name is not necessarily current.

## 1. Target, build, boot and source closure

- Classic ESP32-2432S028R, ESP32-D0WD-V3 dual core, 240 MHz, 4 MiB flash, no PSRAM.
- ILI9341 320×240, XPT2046, microSD. Production framebuffer is 160×120 RGB565 (38,400 B),
  nearest-neighbor ×2. Alternate panel profile changes physical panel configuration,
  not semantic pixels, engine, fixture or save format.
- PlatformIO Arduino/espressif32; [platformio.ini](platformio.ini) is the authoritative
  environment list. From ESP32/: `pio run -e esp32-cyd`; inverted `pio run -e esp-cyd-inverted`.
  Normal upload: append `-t upload`. Serial 115200 baud; `./monitorCyd.sh` records BOOT onward.
  Bringup and trace are diagnostic builds, not a production heap baseline.
- [partitions_cyd_raw_pak.csv](partitions_cyd_raw_pak.csv): app0 at 0x10000, size
  0x180000 (1,572,864 B); raw PAK partition labelled spiffs at 0x190000, size 0x260000
  (2,490,368 B); coredump 0x3F0000/0x10000. Never mount the raw partition as SPIFFS.
  Check firmware and complete-PAK capacity together before changing the partition.
- [scripts/build_engine.py](scripts/build_engine.py) admits native code; no desktop C,
  generated desktop C or SDL runtime TUs. Desktop and SDL headers/oracles may be
  retained for host comparison, not linked firmware. Do not reintroduce a desktop
  process Game allocation. Native process root/startup/render layouts retain some
  compatibility types; a legacy type name does not imply ownership or a linked legacy engine.
- Normal startup, menu, intro, world session, transition and exit are explicit
  native owners. Process startup is not replayed for every map. World presentation
  belongs to resident gameplay (including its initial present lease), not to menu
  or full-screen modal owners.

Source: [scripts/build_engine.py](scripts/build_engine.py), [src/engine_stubs.c](src/engine_stubs.c),
[src/main.cpp](src/main.cpp), [src/esp_native_startup.c](src/esp_native_startup.c),
[src/esp_native_resident_gameplay.c](src/esp_native_resident_gameplay.c).
Detailed architecture and historical boundaries:
[ARCHITECTURE.md](ARCHITECTURE.md), [build/ownership reference](reference/build-architecture.md).

## 2. PAK, raw flash and bounded asset access

Runtime path on SD is `/DoomRPG-ESP32.pak`; offline asset conversion is
[tools/build_asset_pack.py](tools/build_asset_pack.py), not ZIP access in firmware.
Never replace range reads with whole-map texel/shape allocations.
`shapeData == NULL` and `mediaTexels == NULL` remain explicit constraints.

| PAK v2 field | Format |
| --- | --- |
| Magic | DRPGESP2, 8 bytes |
| Header | 24 bytes, little-endian 8s + 4 u32: magic, version, entry count, index offset, data offset |
| Index entry | 20 bytes, 5 u32: nameHash, offset, size, crc32, flags |
| Count | bounded by 4096 |
| Directory flag | 0x1 |

Index order, name hashing, range validation and CRC are defined by the pack builder
and loader; never silently equate filename variants. Validate against pinned source
identity rather than assuming two PAK editions share offsets or hashes. Assets remain
external to the firmware. Current resident asset cache constants in `esp_asset_pack.cpp`:
15 KiB range capacity, 256 range entries, 24 entry cache slots, ordinary cached range
up to 1024 B, large range 2048 B. Those are source constants, not measured free heap.

Raw map-flash uses DMF2 (0x32464d44), version 2, complete PAK backing; not the obsolete
compact V1 slot. Header and index start on separate 4096-B sectors, commit marker
0xa55a3cc3, 4096-B copy scratch, 64-KiB erase chunks. Validate header, source identity,
index and staged data before publication; erase/write/verify progress is not a successful
commit until complete. A verified matching slot can be reused. Preserve strict misses
and fail-closed bounds, and the explicit SD/audio gate; flash-backed reads should not
hold the SD mutex. Do not change raw layout based on a dated benchmark.

Source: [include/esp_asset_pack.h](include/esp_asset_pack.h),
[src/esp_asset_pack.cpp](src/esp_asset_pack.cpp).
Reference: [PAK/map-flash contracts and measurements](reference/assets-and-mapflash.md).

## 3. Native map model, owners and transactions

The permanent data flow is:

PAK/BSP → validated compact immutable EspMapRuntime → semantic readers →
explicit map/session mutable owners → native event/gameplay → native render/present.

`EspMapRuntimeView` is a borrowed view; do not retain its arena pointers across
release/map replacement. Source coordinates use decoded byte << 3; later runtime
nudges/relinks are explicit overlays, never writes to the immutable source.

Compact record widths from [include/esp_map_runtime.h](include/esp_map_runtime.h):

| Immutable record | Bytes |
| --- | ---: |
| Node | 10 |
| Line | 10 |
| Sprite | 5 |
| Event | 4 |
| Bytecode | 9 |
| String offset | 2 |

Block map 1024 cells, two 1024-cell plane maps. Semantic readers avoid heap allocation.
Resident admission owns map state, line and texture state, sprite topology, script
state, automap and associated entity/gameplay state. Player view/facing/position,
resources, monster logical state, positions, active order, drops, crates and
presentation are distinct owners. Do not use raster visibility as authoritative
gameplay state. Capture/validate/commit or restore each affected owner together;
a partially admitted transaction or failed rollback must not continue as normal.
Map changes require preflight and explicit handoff with teardown in dependency order.
World input/turns open only after the composed session and initial world publication.

Sources: [esp_map_runtime.h](include/esp_map_runtime.h),
[esp_map_resident_lifecycle.h](include/esp_map_resident_lifecycle.h),
[esp_map_state.h](include/esp_map_state.h), [esp_map_script_state.h](include/esp_map_script_state.h),
[esp_map_line_state.h](include/esp_map_line_state.h), [esp_map_topology_query.h](include/esp_map_topology_query.h),
[src/esp_native_gameplay_session.c](src/esp_native_gameplay_session.c).
Reference: [architecture and owners](reference/build-architecture.md),
[scripts/world](reference/scripts-and-world.md).

## 4. Event engine, UI intents and transitions

The native event index, descriptors and bytecode use immutable map identity.
The executor/filter, mutable script state, cursor, native control flow, key gate,
password, dialog owner, notebook, line state and transition preflight have distinct
responsibilities. Do not revive the desktop `Game_executeEvent` as a general fallback.
Unsupported/malformed paths must fail closed; source parsing, intent admission,
execution, physical presentation and completion are different witnesses.

WAIT/modal state must preserve command cursor/continuation, input gating, action
ownership and exactly-once resume. Script commands affecting world, player, line,
sprite or presentation must publish through their actual owners. Resume checkpoints
and map handoffs must not rerun an already committed event suffix. GIVEMAP/password,
dialog/notes, SHOWSTATS and map transitions need dedicated negative/rollback and
live route tests in addition to source-bytecode census. Keep optical confirmation
and real terminal behavior separate from host decoding.

Entry points: [src/esp_map_opcode_executor.c](src/esp_map_opcode_executor.c),
[src/esp_map_event_filter.c](src/esp_map_event_filter.c),
[src/esp_map_script_cursor.c](src/esp_map_script_cursor.c),
[src/esp_map_control_flow.c](src/esp_map_control_flow.c),
[src/esp_native_gameplay_event_chain.c](src/esp_native_gameplay_event_chain.c),
[src/esp_map_dialog_owner.c](src/esp_map_dialog_owner.c),
[src/esp_map_transition_preflight.c](src/esp_map_transition_preflight.c).
Reference: [script/world technical records](reference/scripts-and-world.md).

## 5. Gameplay, combat and monster lifecycle

Turns, action admission, input, visible feedback and present servicing are separate.
Do not mutate world or consume RNG for a rejected action. Distinguish logical death,
corpse visibility, spatial occupancy, active/inactive order, permanent provenance
and temporary attack/animation intents. A view, frame or visual corpse is not a
substitute for a logical owner. Preserve semantics of shared radial-damage, drop,
movement, activation, retaliation and death paths; do not add a map-specific patch
to a generic owner. Replay, rollback and checkpoint tests must exercise the actual
owner rather than mocking the final result.

Current subtype10 world owner (`EspNativeSubtype10World`) combines lifecycle and
reservations because they depend on each other. DeathOrigins belongs to MonsterCombat;
pending cast, pause, sight and UI intents are transient separate owners. Candidate
composition must validate against staged views (monsters, positions, origins and
observed order), then publish atomically; pure candidate staging is not resident
commit or RNG admission. V13 records persistent history, not transient presentation.
Do not infer missing history from HP. Use shared movement/rotation and frame
collection interfaces and preserve authentic resident-world admission.

Entry points: [include/esp_native_subtype10_world.h](include/esp_native_subtype10_world.h),
[include/esp_native_monster_lifecycle.h](include/esp_native_monster_lifecycle.h),
[include/esp_native_monster_turn_roster.h](include/esp_native_monster_turn_roster.h),
[src/esp_native_gameplay_monster_combat.c](src/esp_native_gameplay_monster_combat.c),
[src/esp_native_gameplay_monster_turn.c](src/esp_native_gameplay_monster_turn.c),
[src/esp_native_gameplay_destructible.c](src/esp_native_gameplay_destructible.c),
[src/esp_native_gameplay_action_engine.c](src/esp_native_gameplay_action_engine.c).
Reference: [AI/gameplay](reference/gameplay-ai.md),
[scripts/world](reference/scripts-and-world.md).

## 6. SAVE/LOAD, binary compatibility and statistics

Authoritative codec: [src/esp_native_gameplay_save.cpp](src/esp_native_gameplay_save.cpp).
Production supports twenty manual slots `/DoomRPG-ESP32-slot01.sav` through
`slot20.sav` at SD root, adjacent `.tmp` and `.bak`, plus legacy
`/DoomRPG-ESP32.sav` and backup paths. Do not assume a proposed future directory
is already implemented. Diagnostic builds use only `/CYDTEST-slot01..20.sav`
and their temp/backup paths, with no legacy fallback. Never use player saves in tests.
Graphical selectors use seven pages of three rows (two on the final page);
classic fallback uses four pages of five rows. Physical CYD validation is pending.

Current writer on death-recovery selects V15 (DRPGSV15); V1–V15 decode paths exist, but presence of
a decoder does not establish every old physical save migration tested.
Preserve the 132-B NativeSaveCore prefix: magic[8], uint16 version and recordBytes,
uint32 CRC/source bytes/source CRC/runtime FNV/player FNV, map/load fields, view
and player. Validate exact sizes, version/magic, CRC, source and semantic identities
before making the target world active.

| Version | Size (bytes) | Persisted addition / wire distinction |
| --- | ---: | --- |
| V1 | 132 | Core |
| V2 | source sizeof | Player resources |
| V3 | source sizeof | Script snapshot |
| V4 | source sizeof | Line checkpoint |
| V5 | 1356 | Action-removal snapshot (V6 minus 176) |
| V6 | 1532 | 176-B crate transforms |
| V7 | 1936 | 404-B automap |
| V8 | 3548 | 1612-B monster state |
| V9 | 5444 | V7 + 3508-B spatial tail: state 1612 + topology 816 + position 812 + activation 268 |
| V10 | 5460 | 16-B level progress |
| V11 | 5604 | 144-B dynamic monster drops |
| V12 | 5604 | Same byte count, different version and mission provenance interpretation |
| V13 | 6036 | 432-B pointer-free monster history suffix (world, death origins, zero reserved) |
| V14 | 6550 | 514-B map-local Notebook suffix (uint16 length, 512-B NUL-terminated text) |
| V15 | 6610 | 60-B recovery suffix: 52-B entry player, uint32 deaths, map identity, known flag, uint16 entry pose |

V13 CRC covers the suffix. All-zero unknown history is explicit, never synthesized
from HP; known history must pass world/checkpoint validation. An old version must
not acquire invented provenance. Preserve exact V11/V12 distinction even with
identical size. Do not rely on stale Serial labels to identify the actual format.

V14 retains V13 byte layout up to offset 6036. Its suffix is canonical: length
0–511, exactly that many non-NUL bytes, then NUL and zero padding through the
512-byte text field. CRC covers the entire record; atomic temp verification and
promotion include the suffix. LOAD restores the owning map's exact text, order
and duplicates without replaying EV_NOTE, script mutation or RNG. V1–V13 do not
contain the Notebook: restore empty with `history=unknown`, never infer text or
order from removed-command bits. Map transitions release the map-local owner.
The V14 514-B scratch (576 B for V15, including alignment) is leased only within serialized SAVE/LOAD or diagnostic
operations, including full-record readability probes; allocation failure is
fail-closed, nested leases reuse it and the outer lease releases it. Do not reserve
the suffix in cold boot BSS: a 512-B effective heap loss crossed the credits DMA
floor (8192 B), forcing audio off.

V15 retains the V14 bytes, adding a fixed 60-B CRC-covered suffix at offset
6550. The entry pose (offset 58 in the suffix) packs tile 0–1023 and cardinal
quarter-turn in bits 0–11, bits 12–14 zero, bit 15 present; zero remains
unknown (including the earlier P2 draft V15). The entry player baseline is captured once at a genuine map entry and
kept separate from manual mid-level progress. RETRY/JUNCTION restore that
baseline instead of carrying rewards from a discarded world. A validated V15
LOAD reinstates the baseline and exact entry pose; V1–V14 cannot reconstruct
it and disable fresh-world death recovery until a genuine fresh entry. The
earlier P2 draft V15 with a known player but zero pose permits JUNCTION only.
RETRY projects the exact captured tile/cardinal, not the BSP header; JUNCTION
uses the target header. Destination inventory/CRC and spawn are preflighted
without target residency, while the dying sector remains intact. After explicit
teardown the target must match its immutable inventory and the projected spawn
must match the preflight byte-for-byte before applying it. Pre-teardown refusals
return to the death menu; post-teardown failures stop startup fail-closed. The count saturates at
UINT32_MAX, increments only at successful terminal death arm, survives map
transitions and fresh-world recovery, resets on START, and is stored in each
slot. Ordinary LOAD selects the saved timeline. LOAD from the death menu
retains the larger of the live death count and the slot count (no campaign ID
exists to distinguish slots). Old saves have no recorded death history.
STATUS displays the count in its existing footer; access cards stay in
INVENTORY. No new artwork, framebuffer or SD asset is required, and STATUS
scratch decreases from 5120 to 3200 B. P2/P3 host witnesses pass (including actual startup transaction with SD/flash
and presentation mocks, all 4096 poses, exact loaded-baseline RETRY); P2 CI
passed. Current P3 firmware and physical CYD qualification remain pending in PR #550. The V15 suffix is a
manual-slot checkpoint, not a separate automatic SD save at every entry.

CYD qualification (31 Dec 2026, [PR #548](https://github.com/Kharn27/DoomRPG-RE/pull/548),
`ba0d2c443ce3967154110e563b6d71d535544e81`, `esp-cyd-inverted`,
`platformio-device-monitor-261231-033526.log`): Entrance two notes / 77 bytes,
slot15 V14 6550 bytes, exact SAVE/LOAD; notebook page FNVs c6c6ff83 and cc177de7
match before/after, as do player, runtime, script, lines, automap and monster
projections. Credits audio on, 16 blocks / 240 rows, largest8=8692, clean touch
handoff. Eleven PDM summaries report zero overflow, DMA errors, short writes,
SD misses, reserve-empty, SFX drops and clipping. The log proves intra-session
reload and tactile credits exit; it does not prove a power-cycle reload, every
legacy version, or a full uninterrupted credits scroll.

Atomic saves: preserve the old valid checkpoint until temp/write/verification and
rename/backup transaction are safe. Confirm user save and its backup are never
touched in runner. LOAD must validate before publishing, re-prime the world owners,
and restore appropriate player/map/line/script/monster/drops/history state. Keep
preview reads separate from load commits. Unknown legacy mission history must stay
unknown, not zero or guessed. Mission statistics need committed pickup, kill and
secret provenance; hidden alive monsters are not dead, and UI preview/transition
ACK does not itself create a second completion. Time/XP baseline and full-level
provenance must respect fresh vs resumed sessions.

Reference: [save layouts, compatibility, statistics and qualification](reference/saves-and-stats.md).

## 7. Audio and shared SD

Native audio is not silent. The current gameplay producer is a PCM16/PDM backend:
22,050 Hz, 480 mono frames / 960 bytes per source block, I2S0. Runtime worker
`pdm_game` pinned Core0, 4096-B stack, priority 2; gameplay remains Core1.
The source PCM queue is not pre-mixed audio: mix sound intents when consuming,
so SD delays do not force SFX to wait behind old mixed blocks. Track real DMA
errors, overflow, short writes, reserve exhaustion, clipping and dropped intents
separately. Do not hide underruns behind a transport PASS.

Normal reserve is 4 or 8 blocks; scoped SAVE boost supports 12, subject to heap
admission and worker ownership. Never lower post-admission heap floor as a shortcut.
One SD transaction gate: main owns creation/destruction outside worker lifetime,
worker owns its read-only file and PCM storage, main may yield at complete File/SD
operation boundaries. No mutex across LCD transfer, raw PAK flash reads or worker
join. SAVE prefill wait is bounded; low RAM/SD issues must not forbid saving.
Transition/menu/credits/loading and SFX-only routes require coherent transport
ownership and real stop/handoff. A runner transport assertion is not physical
acoustic acceptance.

Source: [src/esp_audio_entrance_music.cpp](src/esp_audio_entrance_music.cpp),
[src/esp_audio_pdm_gameplay.h](src/esp_audio_pdm_gameplay.h),
[src/esp_audio_pdm_runtime.h](src/esp_audio_pdm_runtime.h),
[src/esp_sd_audio_gate.h](src/esp_sd_audio_gate.h),
[src/esp_native_audio_intent.c](src/esp_native_audio_intent.c).
Reference: [audio design, rejected experiments, reserve/route evidence](reference/audio.md).

## 8. Rendering, display and performance

Bounded native wall/sprite caches and range reads; do not recreate desktop
`mediaTexels` or `shapeData`. Wall payload 2048 B, at the exact boundary
`packedIndex==2048` the logical successor may be another map-selected texture,
not physical next PAK byte; strict failure beyond 2048. See the [wall span audit](ARCH_RA1_WALL_SPAN_AUDIT.md)
for the actual parity counterexample and guard. Preserve native RGB565 semantics,
panel-specific configuration, occlusion, viewport and existing pixel witnesses.

Turn-based gameplay does not need blind continuous present. Invalidate/redraw
at real owner boundaries; avoid repeated full LCD updates for small overlays,
but retain correct restore/rollback and modal ownership. LCD region transport
qualification is distinct from optical parity; DMA and dual-core rendering
experiments have both accepted and rejected results, do not resurrect a rejected
worker or codec solely from an old benchmark. Measure legal owner handoff,
actual input latency and heap/stack alongside times, normal profile first.
Never optimize unrelated hot paths without evidence.

Source: [src/native_wall_lru_cache.c](src/native_wall_lru_cache.c),
[src/esp_native_sprite_renderer.c](src/esp_native_sprite_renderer.c),
[src/platform_video.cpp](src/platform_video.cpp), [src/esp_redraw_audit.c](src/esp_redraw_audit.c).
References: [rendering/LCD](reference/rendering-and-lcd.md),
[performance and rejected approaches](reference/performance.md).

## 9. UI, artwork and config

Native menu/HUB/HELP/LOAD/SAVE/level-up/end-mission/credits and other modal
presentation each own their active state and touch geometry. Do not let world
input leak into a modal; preserve exact touch selection/back semantics and
separate presentation state from gameplay state. Use existing asset delivery
contracts and bounded scratch; avoid gratuitous full-resolution world buffers.
SD-backed art reads must follow shared I/O arbitration. Native brightness/config
persistence is separate from checkpoint storage. Use source and artwork-specific
guides for exact naming and delivery constraints.

HD inventory uses two discrete touch edges: first tap selects and arms an
eligible item, second tap on the same slot confirms via the shared HUB
transaction. USE/READ remains explicit confirmation; change of target, page
redraw or confirmation clears the previous admission. Passive keys and empty
slots cannot consume objects. The healing eligibility predicate is shared by
touch admission, USE rendering and the final transaction, including logical
fallback. Small/large medkits require HP below maximum; the soul sphere requires
HP or armor below maximum. A refused action consumes neither quantity nor turn.
The four unavailable access cards reuse one 506-B monochrome ROM sprite derived
from approved inventory art; owned variants retain their colors.

CYD qualification (1 Jan 2027, [PR #548](https://github.com/Kharn27/DoomRPG-RE/pull/548)):
ed7c584 double tap and uniform cards accepted by user; 7d565b4
(`platformio-device-monitor-270101-134131.log`, inverted Classic) ten refused
taps on slot0 with three medkits, player FNV 1831b969 unchanged at HUB close
and reopen. Credits completed by timer with audio on, 16 blocks / 240 rows,
eight PDM summaries with no reported errors, drops or clipping. V13 slot1
loaded with Notebook history unknown. The final log qualifies the full-health
refusal, not a damaged-player or soul-sphere hardware use; those eligibility
combinations are covered by the host tests.

References: [UI/artwork](reference/ui-and-artwork.md),
[SD credits guide](SD_BOOT_CREDITS.md), [artwork index](../artwork/README.md).

## 10. Verification and development workflow

See the dedicated [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md) for running, extending,
interpreting and isolating the runner. Register new TNR cases in the same runner;
actual menu/registry and reporter are the source of truth. Host, CI, diagnostic
runner, normal production gameplay and physical optical/acoustic evidence are
different scopes. Record exact SHA/profile and original logs; no simulated or
invented hardware acceptance. Do not weaken assertions, change RAM boundaries,
or claim full campaign from finite suite coverage.

Before removing/refactoring an owner: identify real callers and source identity,
keep negative/rollback tests, confirm production closure, inspect memory impact
and test normal hardware when behavior changes. For a documentation-only change,
prove non-documentation blobs unchanged; CI still establishes pipeline health.
New milestones belong in PR/issue history, with **permanent findings added to
the relevant active section**. Do not discard format details, invariants, negative
results or test witnesses just because a PR is merged. The in-tree reference
directory is for precise supporting records, not mandatory startup context.
