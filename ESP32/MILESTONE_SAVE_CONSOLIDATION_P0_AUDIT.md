# SAVE-CONSOLIDATION P0 — audit and delivery gates

Base main: `68428bf44fc93aea62e35dc6dd283117d5322de4` (merged #541). Primary issues #380 (topology capacity), #542 (EV_NOTE persistence). Related #506 (itemsUsed provenance); #381 (endgame transition) remains a separate gameplay boundary, not a reason to synthesize SAVEGAME.

## Verified baseline, 12 December 2026

- Current writer: V12; V11 and V12 share 5604-byte record length. The 816-byte topology snapshot contains a fixed 100-record array (8 bytes each plus 16-byte header). Static assertions bind the historical disk layout.
- Current production EspMapSpriteTopology_snapshotMonsters enumerates enemies, destructibles AND humans, rejects at entry 101 before completing capture. The historical #380 corpus witness /level05.bsp had 85 enemies + 48 destructibles = 133 before humans were included. Recompute current totals across all original maps using actual native classification; do not assume 133 is the new upper bound.
- Logical monster capacity is distinct. Do not globally increase unrelated capacities.
- Native notebook state has a 512-byte buffer (511 payload + NUL) and 16-bit length. Legacy Game.c saves/restores NotebookString; current native SAVE writer has no notebook section. #541 physically validated fresh live notes 45+32 bytes and multipage reading, not persistence.
- V12 mission-stat provenance and existing audio SD transaction guards must be preserved. Prior hardware witnesses in MILESTONE_END_MISSION_STATS_P5_PENDING_CYD.md and MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md remain regressions, not new qualification.

## Ordered milestones

P0: inventory all mutable owners, exact historical record layouts/readers/preview paths and current real PAK map counts; enumerate all mandatory fixed capacities. Build an oracle against the actual C topology owner, not a Python-only simulation. Reproduce cap refusal with unchanged world and no published save. Identify existing save suites and coordinate with #500 / #538 runner consolidation. P0 is not a firmware candidate.

P1: design bounded native topology capture/restore, preserve link order, hidden/dead/destructible/human corpse state and immutable BSP identity. Freeze old V1–V12 on-disk layouts and preserve each supported legacy read path. Evaluate a single new version (tentatively V13), compact variable-count sections or streamed encoding, explicit lengths/checksums and upper bounds measured from corpus. Do not enlarge old structs or infer a new ABI before audit.

P2: exact map-local notebook persistence in the same versioned format. Snapshot canonical length and text, validate NUL and bounds, preserve order and duplicates, restore transactionally after map identity validation. Legacy saves have unknown historical notes; no replay of scripts or guessed reconstruction. Include fresh, empty, maximum-length, repeated-note and cross-map cases.

P3: audit itemsUsed against original behavior, committed consumption and mission baseline, RETRY/LOAD semantics. Persist only proven counters with explicit unknown provenance for old saves; do not replace unknown with zero. Audit other mutable owner omissions as part of P0, with new milestones for demonstrated gaps.

P4: integrated host and targeted runner checks, actual production read/write paths, corrupt/truncated/duplicate/out-of-range/wrong-map sections, transaction rollback, temp/backup/rename, metadata/slot previews, old fixtures, repeated SAVE/LOAD/SAVE. Prove no silent truncation or revived entities. Compare flash, transient heap, largest block, stack and audio gate behavior; no new framebuffer, PSRAM, ZIP runtime or unbounded allocation. Preserve PAK.

P5: normal CYD qualification using spare slots only, existing saves backed up, SOUND ON. Sector 5 and Entrance primary witnesses; Junction and other high-count maps as audit determines. Compare exact state before SAVE, after EXIT/LOAD, after second SAVE and following gameplay. Real serial is final authority; no full hardware PASS until witnessed. Docs-only final qualification.

#381 remains linked for progression/overall stats and Monster Cast (loadMapId 0) per original Game_changeMap; no implicit save or relaxation of normal map admission.

## Status

P0 kickoff only. No runtime, save format, assets, tests or PAK modified yet. No CI or physical qualification claimed. Keep one dedicated agent branch and avoid merges without user authorization.

## P0a — current PAK census and first real-owner oracle (13 December 2026)

Source main `68428bf44fc93aea62e35dc6dd283117d5322de4`, `sdroot/DoomRPG-ESP32.pak` blob `da185e95b1d31d1714297754cd0a0d392a6a6b92`, 2,462,437 bytes, 242 indexed entries, all payload CRC32 checked, entities.db 115 definitions. Current BSP identities match all 13 original CRCs. Census below decoded from actual PAK bytes, first-wins topology classification (skip 0x01000000, tile &511 plus 305 when 0x40000, types 1/2/12; crate type12 subtype2). Items and Endgame are corpus scenes, not normal SAVE admission claims.

| BSP | CRC32 | Sprites | Enemy | Destruct | Human | Topology | Crates | Lines | Events | Cmd |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| intro | 623f34e4 |344|30|13|15|58|10|480|93|265|
| level01 | f60dfb2b |278|50|15|6|71|3|448|84|210|
| level02 | f39f0256 |377|47|17|3|67|11|500|75|232|
| level03 | 08b56a9e |342|52|27|5|84|0|524|97|254|
| level04 | 14e47619 |408|37|54|10|**101**|16|572|84|265|
| level05 | 58fbefae |504|85|48|7|**140**|12|592|99|364|
| level06 | 867c5466 |336|43|22|30|95|6|638|134|388|
| level07 | 2ab2d682 |354|58|12|15|85|12|676|73|290|
| junction | 4a2c5800 |48|0|3|12|15|3|207|66|319|
| junction_destroyed | 04cf8f8a |215|44|0|7|51|0|474|63|245|
| items | 548142ea |179|0|13|0|13|8|4|0|0|
| reactor | 982c391d |251|50|5|2|57|2|527|38|270|
| endgame | 39999137 |49|44|2|0|46|0|28|0|0|

#380 expands to **Sector 4 (101) and Sector 5 (140)**. Sector 5: 85+48+7, not 133. Sector 6 only 5 records below cap. Maximum topology payload at same historical encoding would be 16+140*8=1136 B (320 B more than historical); variable-count encoding avoids paying maximum on every map. This is sizing, not a format decision. Runtime topology already costs 7 B per sprite (max 3528 B), no need to enlarge that owner for disk capture. Definition-build scratch includes two 817-byte arrays plus 24-byte record; exact stack HWM not inferred.

### Historical disk contract (source static asserts / layout arithmetic)

V1 core 132; V2 +144 consumed resources =276; V3 +532 script =808; V4 +404 lines =1212; V5 +144 action-removed =1356; V6 +176 crates =1532; V7 +404 automap =1936; V8 +1612 logical monsters =3548; V9 instead extends V7 with 3508-byte tail (1612 logical, 816 topology, 812 positions, 268 activation) =5444; V10 +16 progress =5460; V11 +144 drops =5604; V12 same 5604 with changed progress provenance. Freeze all versions, prefix magic/version/recordBytes/CRC/sourceBytes/sourceCRC/arenaFNV/playerFNV/map IDs/view/player. V2–V5 sizes are arithmetic from declared fixed arrays, not a new binary test. V8 legacy one-shot topology recovery is an existing compatibility path; preserve its contract, do not generalize to missing notes.

| Owner / section | Disk bytes | Fixed capacity | Observed maximum / margin |
|---|---:|---|---|
| player and pose |132 incl identity| fixed fields | field-level audit pending |
| consumed resource |144|1024 sprite bits|504 / +520|
| event state + removed commands |532|512 payload bytes|116 (134/388) / +396|
| lines open/locked/texture10 |404|1024 lines|676 / +348|
| action removed |144|1024 sprites|504 / +520|
| crates |176|1024 sprites, 64 transforms|504, 16 crates / +48 transforms|
| automap |404|1024 lines, sprites, visited tiles|676, 504, fixed 32x32 visited|
| logical monsters |1612|100|85 / +15|
| topology |816|100|140 / **-40**|
| monster positions |812|100|85 / +15|
| activation |268|1024 sprite bits, 64 order|85 potential enemies / **-21** vs order; actual order demand not proven|
| progress |16|fixed| elapsed, moves, XP baseline, provenance|
| dynamic drops |144|8 slots| original/native lifetime policy audit pending|
| notebook |absent|511 payload + NUL|exact authored corpus/sequence maxima pending|

The activation gate defers when order count reaches 64, without mutation or RNG; this is a runtime admission limit, not a distinct V12 overflow. Trace removal/reuse and reachable peak before changing. Script size uses ceil(events/2)+ceil(commands/8); zero-event scenes are not asserted saveable. Fixed record sizes are not permanent RAM costs. saveWorkspace union <=1536 B BSS; saveNow allocates a 3508 B tail and automatic 176+404+16+144=740 B section payloads plus scalars/frames, with other transient reader/verification allocations still to measure. No new firmware owner in P0a.

### Initial persistence crosswalk and findings (not exhaustive P0 sign-off)

- Player HP/armor/base stats (param1/2), XP/level, keys, weapons/disabled weapons, ammo/inventory, credits, berserker and pose are core fields; level completion checkpoint and current level progress have existing provenance. Check player derived XP thresholds, familiar identity (legacy saves entity index; native ammo/config alone is not proof), and baseline restore.
- Map resident rebuild precedes player/view/progress, HUD reprime, resources, scripts, line family, removals, crate, automap, logical/topology/positions/activation, drops, session configure. Snapshot reconcile can adjust logical death to topology death in scratch only. Caches, HUD pixels, modal UI, animation/audio queues are not automatically persistent. Need inventory of non-enemy/destructible/human mutable topology (SHOW/HIDE/CHANGESPRITE), full original dynamic line texture/geometry vs current three bitsets, and special effects.
- Notebook native notePrefix owns live and candidate notebook plus scratch, reset on teardown; absent from capture. Legacy Game_savePlayerState/Game_loadPlayerState stores length INCLUDING NUL then bytes, map reset behavior needs separate oracle. Preserve unknown history on legacy saves, never infer from removed commands.
- Legacy Player_useItem only decrements nonempty inventory, collar subtype29 only on success, others decrement and advance turn (including health item at full health; compare native admission). No itemsUsed serialized by Game_savePlayerState; a new committed-consumption provenance metric must not be conflated with pickups. Native commit/rollback and baseline audit pending.
- Original player persists totalTime/totalMoves, killedMonstersLevels/foundSecretsLevels, previous ceiling/floor colors, dogFamiliar index, and totalDeaths in Config. Current progress is per-sector; campaign totals/masks and config scope need explicit owner mapping. Original Game_saveWorldState also persists powerCouplingHealth/deaths/index, activePortal, spawnCount/spawnMonster, dropIndex, kronosTeleporterDest, dynamic game sprites and floor/ceiling colors. Determine implemented/native equivalents vs feature gaps, not automatically add empty sections. Original writer does not serialize RNG stream in these paths; native RNG persistence is a separate parity/determinism decision, do not reseed or replay during restore.
- transitionSaveRoute is explicitly process-resident across session reset and not in disk record. Audit Player/Player2/World vs native RETRY/JUNCTION, do not synthesize routes. #381 remains separate.
- Current write: allocate/capture all sections -> captured && commitRecordAtomicCurrent -> temp write/read verify -> old primary renamed backup -> temp promoted -> reread compare -> backup removal. Topology refusal occurs before commit entry (source control-flow evidence only, not a full SAVE IO test). readBestRecord prefers primary, then backup, then legacy primary/backup in slot1; preview intentionally only core and optional elapsed suffix, not full CRC. P4 risk: stale backup removed before temp verification, including potential sole valid recovered backup if primary missing/invalid. Several remove/rollback rename returns ignored; failed promotion/readback can leave recovery state. Need fault injection and preservation of last known good record; not guaranteed power-loss atomicity. loadNow resets current session BEFORE inventoryForRecord / resident semantic restore, so current fail-closed is not full live-session rollback. Need preflight and explicitly bounded recovery strategy.
- Audio SD MainGuard, slot namespaces and ten-slot preview behavior stay unchanged. Historical #386 and end-mission P5 hardware evidence applies only to their tested commits. No new hardware run.

### Reproducible oracle

Existing `ESP32/test/game_s1_human_topology_host.c` extended with optional classification vector, linked/hidden witnesses, full owner byte and view equality around actual production C snapshot call, exact first 100 records, and invalid partial scratch on overflow. Python `ESP32/test/save_consolidation_p0_corpus_host.py` reads current PAK, checks original BSP proof and census, invokes existing C executable for every map and both 100/101 boundaries on Sector 4/5. It does NOT run the actual topology builder or full SD writer; fixture preserves original classified sprite indices but uses controlled link/visual states. CI extends the existing host step, no new runner binary. Local git/network unavailable; census independently decoded via GitHub binary content, C/orchestrator execution pending CI. No PASS claimed until logs. Host guard checks capture/publication source ordering only; actual transport fault testing remains P4.

P0 remains OPEN: all-owner RAM and lifetime inventory, original world parity and route/RETRY, exact activation reachability, notebook corpus max, exhaustive historical fixture validation and production-path IO oracle still outstanding. P1 must not start by widening the historical snapshot. No production code, PAK, old saves or runner branch modified. No CYD flash requested.

## P0b — notebook corpus and cumulative activation gate (13 December 2026)

P0a HEAD `eeb1386b91a5ccd441473d70d9bbad1ecab58bf1`, unchanged main `68428bf44fc93aea62e35dc6dd283117d5322de4`: push 49039325677 and PR 49039330023 both SUCCESS. The P0a CI covers the historical topology capture boundary, not a physical SAVE.

### Notebook authored capacity

Independently decoded the current PAK blob named above: all 13 BSPs, actual opcode 40 arg1 string reference and arg2 remove-if-handled flag 0x200; counted C-string bytes (before first NUL) plus two separator bytes for each command. No commercial string contents copied. All 50 authored NOTE commands have the remove flag. These sums are **upper bounds for a single execution of each authored command**, not reachability proofs; mutually exclusive paths or other script behavior may reduce reachable totals. The Python CI oracle now pins these values and checks raw string + NUL fits the current 384-byte read scratch.

| BSP | NOTE commands | One-shot payload upper bound | Max raw string |
|---|---:|---:|---:|
| intro |7|270|54|
| level01 |6|259|61|
| level02 |3|133|51|
| level03 |8|300|50|
| level04 |3|88|38|
| level05 |13|522|71|
| level06 |2|56|38|
| level07 |3|110|47|
| junction |0|0|0|
| junction_destroyed |4|175|46|
| items |0|0|0|
| reactor |1|54|52|
| endgame |0|0|0|

Sector 5 upper bound exceeds the historical 511-byte payload by 11 B. The native `EspMapNotebook_apply` copies until 511, appends each separator only if room remains, NUL-terminates and returns OK. The original `Game.c:1761` uses bounded snprintf with the same 512-byte buffer (see `esp_map_notebook.h`); original `Player_setup` clears the notebook, and `Game_savePlayerState` / `Game_loadPlayerState` serialize length including NUL and text. This is a gameplay capacity/parity question distinct from the missing SAVE section. P2 should persist exact committed notebook bytes, including a partial final note/separator if present; never reconstruct from the command set. Do not silently enlarge the original notebook or claim all Sector 5 notes can coexist without a reachable-route proof. Old saves have unknown past notebook text; empty and unknown are not interchangeable. The live owner contains two 514-byte states, 384-byte scratch, four one-byte fields (1416 B, source layout arithmetic) and a pointer in BSS; note owner is lazy and modal scratch aliases the candidate + scratch (898 B). The UI accessor returns empty both for absent and busy/wrong-map state; it is not sufficient as a SAVE capture authority. A dedicated canonical, identity-aware snapshot/restore interface must distinguish unavailable from genuinely empty and reject a busy owner.

### Activation cumulative limit

`esp_native_gameplay_monster_activation_gate.c` only appends in setActivated; duplicates return success without an append. No per-monster removal/recycling path in this owner. Reset, arena change and restore replace the entire owner. Death does not free an order slot in this implementation. The fixed bitset can cover 1024 sprite indices, but the order array caps the cumulative distinct visible admissions at 64; a refusal increments diagnostic deferredCount while leaving persisted membership/order/count unchanged. V9–V12 encode the 64-order limit in the 268 B snapshot; do not widen that historical ABI. Sector 5 has 85 classified enemies, so an all-enemy admission sequence would reject 21. Whether normal visibility can exercise all 85 before a session reset is not proven. Preserve activation ordering, duplicate behavior, dead membership semantics and exact restore; audit original active/inactive lists separately before deciding new owner capacity.

Extend the existing real C activation host harness with a corpus mode, using the same PAK classification vectors as topology P0a. Submit every classified enemy in BSP index order, check each acceptance/refusal, exact unchanged snapshot on rejection, exact ordered restore and duplicate idempotence; zero-enemy scenes exercise empty snapshot/restore. This is controlled admission, not a renderer visibility oracle or a physical SAVE. The existing no-argument test remains unchanged. CI builds the same production gate source separately from the topology owner; no firmware runner growth.

P0b does not change production code, assets, PAK, disk formats, slot files, activation capacity or notebook behavior. Local compile unavailable; new host CI pending. Remaining P0 work: original world/line/sprite/drop and route semantics, complete owner inventory, historical read/preview fixtures and production transaction fault oracle. No CYD flash requested.
