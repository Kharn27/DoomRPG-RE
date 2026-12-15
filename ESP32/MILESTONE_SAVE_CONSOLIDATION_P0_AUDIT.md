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


## P0c — mutable owner and legacy-world crosswalk (14 December 2026)

Audit source: P0b `36ae2ad909186af48bc208242c63ff74f7c67a7e`, main `68428bf44fc93aea62e35dc6dd283117d5322de4`. P0b push 49041214483 / PR 49041217850 SUCCESS. Source review only: no production changes, no ABI decision, no physical SAVE or local compilation claimed. Evidence below refers to the pinned source, not a future subtype10 branch.

### Canonical state, reconstruction and missing semantics

The production writer (`src/esp_native_gameplay_save.cpp:2497–2630`, paths in this section relative to ESP32 unless prefixed legacy) captures player, level progress, consumed resources, scripts, lines, action removals, crate transforms, automap, logical monsters, topology, positions, activation and dynamic drops, then validates the composite. Do not equate an exact record CRC with a complete world checkpoint: omitted state can be lost while every stored byte verifies.

| Owner / responsibility | Current checkpoint | P0c disposition |
|---|---|---|
| Player stats, XP threshold, weapon and disabled mask, ammo, inventory, keys, credits, berserk, pose | Core V1+ (52 B player prefix) | Canonical; validate field and cross-owner constraints; do not save HUD duplicates |
| Map script state and removed commands | V3+ | Canonical; command consumption is not a replay log |
| Consumed resource and action-removed overlays | V2+/V5+ | Canonical separate reasons; do not infer one from the other |
| Crate replacement transforms | V6+ | Canonical overlay on immutable sprite identity; preserve transformed vs removed distinction |
| Open/locked lines and texture-10 override | V4+ | Canonical within supported native line family; other legacy geometry/texture changes need parity analysis, not a raw desktop line dump |
| Automap lines/sprites and visited tiles | V7+ | Canonical; map static block/entrance/event flags reconstructed from BSP |
| Logical monsters, positions and activation | V8/V9+ | Canonical ordered identity; capacity and cross-validation separate; movement projection derives from restored coordinates |
| Sprite topology | V9+ | Partial scope, capacity failure and nontracked SHOW risk; see below |
| Combat corpse/gib presentation | no dedicated persistent bits | Stable final corpse vs gib distinction lost by resume normalization; transient death animation itself need not persist |
| Dynamic drops + dog corpse fallback | V11/V12 | Canonical eight-record pool with serial, cursor, taken flags, pickup provenance; original dog corpse pool lifetime is a distinct parity question |
| Familiar HP/type/ownership | Core player | Existing native representation: weapons 9–11, ammo[5]; no duplicate familiar HP field; original captured entity identity not proven equivalent |
| Notebook | absent | Known persistence gap, P0b/P2 |
| Level moves, elapsed, XP baseline, completion | V10+ | Current level + completion marker; not a campaign-wide aggregate |
| Campaign total moves/time, kill/secret completion masks | not in audited capture | Original persistent semantics require owner mapping and unknown-history policy |
| Committed items-used | absent | #506; count successful consumption, not collected/taken objects |
| Process RNG, pending action, UI/render/audio state | not in audited capture | RNG continuity is a separate policy; pending transactions require quiescence, derived caches rebuilt |

### Sprite topology: capacity alone is not completeness

`src/esp_map_sprite_topology.c:327–449` allocates 7 B per BSP sprite (type/subtype, visual byte, two 16-bit link words), 3528 B at the 504-sprite Sector 5 maximum. Its V9+ snapshot at 582–623 includes only enemy, destructible and human types, regardless of current link/visibility. In contrast SHOW at 875–1019 resolves an arbitrary valid sprite index and writes its visual byte even when it has no entity, and may relink an entity and remove blockers. It has no equivalent three-type filter. Therefore the source API admits changes outside snapshot scope; authored target classes/reachability and production dispatch must be checked before declaring an actual campaign loss for each type. Restoring removed script commands does not restore the visual byte or replay side effects.

Keep human opcode-34 corpse marker validation (625–655), sorted stable BSP indices, visual byte, link tile, link order and nextLinkOrder. Any future sparse-delta encoding must compare against canonical fresh topology, cover nontracked mutations, preserve link-order semantics and reject unknown IDs before publication. Do not equate immutable classification with mutable visibility.

Separate confirmed ordinary-monster gib replay gap: `src/esp_native_gameplay_monster_combat.c:278–304` rebuilds combat corpse/gib bits from logical death, choosing hidden only for subtype 8, stable corpse for other dead enemies; log explicitly reports exactOrdinaryGibReplay=deferred. A normal enemy gibbed before SAVE can therefore become a visible corpse after restore. The overlay (`src/esp_native_gameplay_sprite_overlay.c:55–117`) already projects human corpse marker, committed moved-monster position and combat visuals independently. Preserve the final death disposition, not animation timers, particles or pending attack leases. This is especially important before future resurrection integration: do not make a gib eligible by normalizing it to a corpse. The subtype10 branch is not included in this audit.

`src/esp_native_gameplay_monster_movement_publish.c:143–183` reconstructs projectedBits from restored position vs raw BSP coordinate deltas; no additional disk bitset justified without a counterexample (including moved corpse and return-to-origin witnesses).

### Lines and automap: compact native representation

`src/esp_map_line_state.c:93–129` uses 2*ceil(lineCount/8) bytes; texture owner (`src/esp_map_line_texture_state.c:102–113`) uses one such bitset. Maximum 676 lines gives 170+85=255 B payload. V4 404 B contains three fixed bitsets and identity/fingerprints. `src/esp_map_line_checkpoint.c:130–192` validates source and texture applicability before mutating, then verifies fingerprints after writing. Its standalone restore is not a transactional rollback guarantee if a late check fails; P0d must verify the composite recovery boundary.

`src/esp_map_automap_state.c:161–201,314–384` stores line/sprite reveal in variable-sized allocations and snapshots visited bits by querying EspMapState; restore copies reveals and applies visited flags. `src/esp_map_state.c:110–228,253–267` rebuilds a 32x32 tile map from BSP and exposes visited mutation; avoid duplicate tile-map serialization. Maximum conservative reveal storage bound 85+63=148 B (maxima from different maps), plus existing 1024 B tile owner, excluding views/allocator overhead. Existing restore ordering and derived caches need semantic verification; raw historical record lengths remain frozen.

Legacy `src/Game.c:2041–2125` stores entity info/linkIndex, sprite flags/coordinates/animation/definition, mutable line flags and (for flags 0x1c) texture and endpoints, then automap line/sprite/tile flags. Native door animation should be quiescent at checkpoint, with stable geometry derivable from supported open state. Do not claim original arbitrary texture/geometry parity from three bits alone. Prove supported command coverage against the authored corpus, and distinguish implemented native state from unsupported legacy feature families.

### Dynamic drops and familiar

`src/esp_native_gameplay_monster_drop.c:10–33,248–350,406–508` owns eight 16 B records, snapshot 144 B, with nextSlot=spawnSerial mod 8, stable spawnOrder, position, type/subtype, active/taken. The 24-bit pickupCode is zero for unknown, otherwise count+1; this is pickup provenance, not item consumption. The snapshot includes even overwritten/taken slot semantics and dog-corpse record validation. Keep exact cursor/order and unknown provenance; do not append a second pool of ordinary drops for V13. Existing eight-slot ring and snapshot size are proven by source; peak resident owner size and transient restore scratch require measured accounting.

`src/esp_native_gameplay_dog_familiar.c:5–70` has no independent mutable HP owner: selected weapon 9–11 and nonzero ammo[5] determine active familiar; death removes all three dog weapon bits, clears HP and chooses the next valid standard weapon. `src/esp_native_gameplay_monster_retaliation.c:474–499,786–826` prepares a non-pickup dog corpse in the existing drop ring, snapshots it and commits/rolls it back with player state. This is already serialized by V11/V12, not an entirely missing SAVE family. Verify living, stowed and dead familiar round trips, replacement/eviction and no extra turn. Do not invent a captured native entity index. Legacy Game_savePlayerState writes dogFamiliar entity index, and Game_saveWorldState writes persistent gsprite index-3 records separately from the eight item-drop entities (legacy Game.c:1992–1994,2073–2082,2133–2158). Native dog corpse shares the item-drop ring; exact original lifetime/eviction equivalence is not proven. Investigate before changing ring capacity or introducing a separate bounded owner.

### Progress and unimplemented-or-unmapped original world fields

`src/esp_player_fresh_map_state.c:30–85` persists current moves, accumulated elapsed time (not raw clock epoch), XP baseline, map and statsComplete, and packs completion checkpoint in reserved[0..1]. Legacy Game_savePlayerState (1954–2013) also writes totalTime, totalMoves, killedMonstersLevels, foundSecretsLevels, previous colors and dogFamiliar index. These are not present in the audited native core/progress fields. Keep completion known/unknown marker and avoid awarding historical credit from missing fields. Campaign aggregate/mask owner and once-only completion commit need explicit design, coordinated with #381; no synthetic endgame implementation here.

`src/esp_native_gameplay_hub.c:934–1000` decrements inventory only on the prepared after-state, restores on verification or HUB-close failure and publishes HUBITEM COMMIT before requesting a turn. #506 must instrument committed consumption at the canonical boundary, including the separate collar path if implemented; never count a refused/rolled-back use or a pickup. Audit full-health/armor use and collar parity separately before defining the counter. Old versions missing the counter mean unknown history, not zero.

Original Game_saveWorldState (legacy Game.c:2126–2163) explicitly saves powerCouplingHealth/deaths/index, activePortal, spawnCount/spawnMonster, dropIndex, kronosTeleporterDest, persistent gsprite records and floor/ceiling colors. Except drop cursor and the native dog corpse fallback already mapped, the audited writer has no named section for these. This is an unresolved implementation/owner mapping, not proof all these features are currently native or all are missing at runtime. Determine actual native dispatch and feature availability before assigning bytes. Config totalDeaths and save route/Player2 semantics remain P0d. Do not import desktop pointers, map-wide mutable copies or arbitrary GSprite animations.

### Admission, verification and next audit

Proposed P1 acceptance criteria (not a frozen V13 format):
- Checkpoint only at a stable turn boundary, with no pending transaction, dialog suffix, death presentation or door interpolation that can publish later; reject or finish via existing owner protocol, never serialize a half-commit.
- Independent canonical equality of player, resource/removal, crate, notebook, automap, script, lines, full semantic topology, logical monster/position/activation, final death disposition and drops; compare derived render/occupancy separately. Include nontracked SHOW and moved corpse, corpse-vs-gib, hidden vs unlinked, dynamic dog corpse after ring wrap, unknown old-history fixture and repeated SAVE/LOAD/SAVE. Do not use record CRC alone as the oracle.
- Source arithmetic above excludes allocator overhead, views, call stacks, transient tails and shared leases. Measure simultaneous heap/largest block and stack in real normal CYD; do not add persistent duplicate state or widen V1–V12. Existing P0a/P0b C and PAK host gates remain unchanged.

P0c source crosswalk delivered, not exhaustive P0 sign-off. Outstanding: authored nontracked SHOW targets and other script mutation coverage, full memory/lease accounting, legacy drop/gsprite lifetime and special-world feature mapping, exact itemsUsed/collar semantics, historical fixture and transaction review. P0d must cover failure injection for both disk and live LOAD/RETRY, route ownership and last-good recovery; close remaining inventory gaps before P1 ABI freeze. No CYD flash requested for this docs-only change.


## P0d — transaction and historical-reader baseline (14 December 2026)

P0c `9042e887fe9424e4726c6e71fe2a18f27f1eb5e6`: push 49269545890 / PR 49269558009 SUCCESS; main unchanged `68428bf44fc93aea62e35dc6dd283117d5322de4`. No local build or CYD claim.

### Parallel ownership boundary

PR #523 on `agent/esp32-ai14-subtype10-complete` at verified `90d79ee761b99d2534c5013ce61076b95f8eb745` is the authoritative ongoing corpse/resurrection semantic design (b4f-b5e). Its b5c candidate explicitly uses UNKNOWN/AVAILABLE/SPENT drop entitlement with immutable roster identity; b5d covers inactive order and corpse trim/gib predicates. These are not admitted production owners on main. SAVE must consume the eventual canonical owner snapshots, including inactive order, final corpse/gib/reservation semantics and drop-once provenance as applicable, not duplicate them. No cherry-pick or ABI freeze before agreement on that interface. Unknown history must remain unknown; never grant a second drop or reconstruct eligibility from a visual alone. PR #538 runner consolidation stays independent.

### Disk transaction: actual V12 control flow

`esp_native_gameplay_save.cpp:1901–1968`: stale temp removal, stale backup removal, write six segments (1356/176/404/3508/16/144 B), flush/close, exact 64-byte-chunk readback, rename old primary to backup, promote temp, exact primary readback, delete backup. File transport functions at 1781–1900. Legacy V8 writer at 1735–1780 shares early backup deletion. `saveNow:2631–2675` gates IO on successful complete capture. **Counterexample**: primary absent or unreadable, backup valid; next save deletes backup before temp verification, then write/open/readback fails. No readable checkpoint remains. The recovery reader (1635–1658) ignores temp and tries primary, backup, then legacy primary/backup only for slot 1. Ignored remove/rollback rename results can leave recoverable or ambiguous disk state; an existing primary is not necessarily a valid primary.

Add host baseline `test/save_consolidation_p0_transaction_host.py`: compile the actual readBestRecord, writeExactCurrent, readExactCurrentMatches and commitRecordAtomicCurrent bodies with controlled in-memory SD and guard leaves. Historical sizes but opaque payload bytes; validity leaf is deliberately not actual CRC/codec. Cases: fresh/overwrite success; eight single failures with valid primary; failed promotion plus failed rollback rename (backup still readable); six expected last-good-loss witnesses (missing or corrupt primary, valid backup, open/write/read temp failures); stale temp/append rejection and slot/legacy precedence. It asserts the **known current bug**, not the desired final guarantee. Replace the six expected-loss assertions with preservation assertions when correcting the writer. No physical FAT, power-cut, actual parser, SD audio or world mutation claims. CI added to existing host step, no runner growth. Pending execution.

### Proposed bounded recovery contract (pre-P1, not implementation)

Classify each primary/backup as valid, invalid, absent or indeterminate (read/alloc/transport failure); never equate IO failure with invalid data. Use existing historical validation with bounded workspace; do not overwrite or discard the only verified good candidate. Capture new record and verify temp before any destructive cleanup. For a valid primary, replace stale backup only while primary is confirmed good; rename primary to backup before publishing temp. For backup-only recovery, retain backup throughout, remove invalid primary only after its invalidity is established and temp verified; do not rename a corrupt primary over the last good backup. On indeterminate state refuse safely. Check every remove/rename and postcondition; do not require rollback rename to succeed if good backup remains readable. Final cleanup only after primary verifies. Return distinct committed / refused-preserved / recovery-required results, including cleanup failures. Preserve slot1 legacy source and never write it implicitly. Temp must not become a LOAD candidate simply because it has bytes. Do not promise FAT power-fail atomicity; test interruption between each operation separately from return failures. Preserve SD MainGuard reserve cadence and measured latency, avoid full duplicate record allocation.

### Historical and semantic LOAD

`readRecordPath:1328–1634` dispatches by exact historical length, validates actual version/magic, CRC and section shapes; V11/V12 share 5604 B. V9+ reader closes size-probe handle, allocates 3508 B tail, reopens and checks size. It frees tail after validation, so later section restoration rereads selectedPath; do not assume immutable bytes between passes. `loadedV9Valid:1231–1300` checks resource/script/line/removal/crate/automap/spatial/drop constraints and requires V11 provenance bytes zero. V12 keeps historical layout with explicit provenance. Preview (3341–3460) only reads core and optional elapsed suffix; header status is not full CRC or semantic admission and may pick a different candidate from LOAD. Keep preview bounded, distinguish header-present/unknown/unreadable and validate selected candidate at confirmation. Freeze V1–V12 and their intentionally lossy compatibility paths. Build actual parser fixtures for each version, length +/-1, wrong magic/version, CRC flip, invalid counts/indices, wrong arena, legacy unknown markers and V11/V12 discriminator. Existing runner isolation uses six-byte markers, not codec; mission tests exercise V11/V12 drop transport/restore, not all-version complete LOAD.

`loadNow:2950–3340` validates record and map ID, then resets session + resident/spawn owners **before** inventoryForRecord validates actual PAK CRC/source length. Resident mismatch, later owner failure or subsequent session prime/render failure can discard the live game; resetFailedLoad only clears resident/spawn owners, not a byte-exact rollback. The HUB wrapper returns NOT_READY on failure; initial read failure may precede reset, so one generic log cannot establish cleanup. loadCheckpoint clears transition route only on successful loadNow. The actual success boundary is later first active session frame, not loadNow return or CRC verification.

Proposed phased replacement: read/validate candidate and PAK inventory without destructive teardown; prove preflight read closure and quiescence. Then prepare bounded recoverability (one compact independent checkpoint of the current committed session or another explicitly authorized recoverable route; no two resident maps, no silent overwrite of personal slot). Only after admission release old owners; restore all target state and publish after full session activation. On early refusal keep old state exact. On late failure release target leases and restore previous committed state when possible; if recovery cannot be guaranteed, explicit safe menu with recoverable files and clear failure reason, not a partially playable world. Never label this full rollback without evidence. Design requires proof of bounded heap/largest block and SD latency on no-PSRAM CYD; do not commit a large rollback allocation now.

### LOAD vs RETRY vs JUNCTION

Legacy Game.c:1954–2037 saves Player2 and World, then optionally Player return destination; Game_loadState:1067–1094 chooses Player2 for type1, Player otherwise, recalculates nextLevelXP. Config totalDeaths is separate. Native transition handoff adopts EV_SAVEGAME's process-resident route and it survives session reset; manual disk LOAD deliberately clears it (3964–4043). Native RETRY (esp_native_gameplay_player_death.c:358–378,591–600) captures one RAM-only player entry snapshot per activated session; after manual LOAD it is the loaded player, but RETRY rebuilds fresh PAK, not exact resumed world. JUNCTION (603–629) uses pre-death recovered player with full HP and late-sector confirm, not manual SAVE. Do not silently equate these paths or add an autosave. Define intended original-compatible entry/checkpoint scope and route provenance; prove notebook, progress, drops and owner reset semantics separately for fresh RETRY, RETRY after manual LOAD, JUNCTION, EXIT/LOAD and death LOAD. No synthetic Player2/World files, no config format change at P0d.

P0d is a baseline and proposed contract, not repaired transport. Remaining P0 blockers: actual parser fixture matrix, live replacement/fault oracle, nontracked SHOW authored corpus, special-world semantics and complete RAM/lease budget, agreement on eventual Archvile owner boundary. Continue with a bounded P0e last-good repair design/host qualification or inventory closure before P1; do not freeze V13 or claim power-fail/physical PASS. No firmware/PAK/runner changes in this commit.


## P0e — bounded last-good publication policy candidate

P0d HEAD `8bde3dba0d52def64b5d79abbf111a297f789348`, main `68428bf44fc93aea62e35dc6dd283117d5322de4`; push 49285183627 and PR 49285192549 still in progress at authoring. Do not claim P0d CI PASS. Preserve its actual-transport baseline (including the expected-loss witnesses) unchanged until production wiring.

Add `include/esp_save_publication.h`: small stateless template policy with explicit file classifications Absent/Valid/Invalid/Indeterminate and result RefusedPreserved/RecoveryRequired/Committed/CommittedCleanupPending. No firmware caller, new allocation, disk record, slot or owner. Classification must be complete historical validation, not preview; any ambiguous read/allocation/IO refuses without touching old files. Clear temp, write and exact-verify it before deleting any old path. If primary valid, clear backup while primary remains good, then move primary to backup. If primary proven invalid, remove it without replacing the valid backup. If primary absent, retain backup. Promote temp without overwrite and exact-verify primary. Only then authorize backup cleanup. Ambiguous promotion/readback leaves backup in place; do not perform an unnecessary compensating rename or delete possibly valid primary. Cleanup failure is distinct from commit failure. Temp never becomes a LOAD candidate. The existing read order remains unchanged.

`test/save_publication_policy_host.cpp` directly instantiates the candidate with a controlled in-memory file adapter, 27 combinations of primary/backup/temp, individual before/after-effect return failures and abstract interruption before/after every nominal operation, a partial-write witness. Assert preservation of at least one valid primary/backup after every operation boundary whenever one initially existed; no old-path mutation on indeterminate classification; no backup deletion if sole good copy; no successful result before exact primary verification. These are abstract operation-boundary tests, not real FAT power-cut, codec or physical SD tests. CI added next to P0d; no new runner binary. Results pending.

Production adapter remains gated: readRecordPath currently returns bool, conflating invalid and unreadable; its LoadedSaveRecord workspace aliases the capture prefix in saveWorkspace, so calling it during publication would overwrite the new record. Need explicit classifier/read status, bounded non-aliasing scratch (prefer streaming or preflight before capture, with lease identity and no stale classification), checked mutation postconditions and SD/audio reserve cadence. Arduino SD.exists false alone cannot certify absence on transport failure; document actual storage-layer limitations. Keep old and new file identity across validation/reopen, no two resident maps, no speculative second 3508 B tail allocation. The V8 historical writer and actual V12 transaction remain unchanged at this step. No local compile, CYD test, repair or merge-ready claim. Next P0e-b: qualify the actual classifier/adapter and integrate only after host baseline and candidate are green; then normal CYD spare-slot SAVE/LOAD with backed-up SD.


## P0e-b1 — actual historical reader transport classification (pending CI)

P0d full runs 49285183627/49285192549 cancelled during PlatformIO, not failed. Exact P0e-a `e43dc30ed3eea7a0746ec8ed5a61d77be3c832a9` replacement push 49285799757 / PR 49285812010: host GAME-S1 step independently SUCCESS in jobs 151640171691 and 151640211113, including actual old-writer loss oracle and candidate publication test; full workflows still running at authoring. Main unchanged `68428bf44fc93aea62e35dc6dd283117d5322de4`.

Refactor the real readRecordPath dispatcher into readRecordPathState plus the original bool compatibility facade. For all V1–V12, exact complete reads followed by rejection from the existing record validators mean Invalid; short read, failed open/reopen, allocation failure, size mismatch on reopen, missing/denied SD.exists or unknown length mean Indeterminate. This layer never emits Absent: the SD wrapper cannot distinguish not-found from a transport error. Unknown lengths are deliberately preserved, even if they look truncated, until a trusted metadata/explicit replacement policy exists. Validators/CRC, record definitions, current writer, reader precedence, preview, slots and format untouched. The bool facade accepts only Valid. No current publication caller.

V6–V12 previously advanced based on the last read byte count alone, so a short prefix of exactly 176 B or 404 B could be mistaken for a successful later section and advance the reader. Each section now has a separate short-circuited exact count before any validation. V8/V9+ still close the initial File before allocating the original 1612/3508 B workspace and free it after validation. No second workspace or new persistent allocation. Runtime LOAD change is restricted to stricter failure rejection; do not claim new successful save behavior.

Host `test/save_read_classification_host.py` extracts the actual dispatcher/facade and real ABI structs/static asserts, compiles against project headers with controlled storage, allocator and validator leaves. All 12 historical versions (including V11/V12 same size), 12 validator rejects, 35 section short reads, 13 short-prefix size collisions, 39 existence/open/allocation/reopen/size-mismatch faults, two unsupported sizes, 36 bool facade checks, exact metadata flags and handle/allocation closure. This is a transport dispatcher oracle, **not** actual CRC/semantic fixture validation. No SD power-cut, physical audio, local build or CYD claim. CI pending. Preserve P0d and P0e-a tests.

Next: actual CRC/shape fixtures, then trusted absence/regular-file metadata and namespace-safe storage adapter. Runner's CydTestStorage exact allowlist must not be bypassed by direct POSIX stat/open; any new metadata operation needs the same guarded path and audio MainGuard lease. Preflight old files before activating capture union, keep main-loop exclusive slot lease across capture/write; prove no extra live tail and no stale slot identity. Unknown length/indeterminate refuses without deleting files. P0e-c writer wiring remains gated, no V13 freeze or merge.


## P0e-b2 — historical codec and semantic file-shape fixtures (pending CI)

Exact P0e-b1 `637ad70a3bc7ae6929173759f89f111a6042c7ba`: push 49287065528 / PR 49287076081 both SUCCESS; earlier runs cancelled by replacement. Main unchanged `68428bf44fc93aea62e35dc6dd283117d5322de4`. No material PASS.

Add host `save_historical_codec_host.py`: real historical dispatcher, actual ABI and magic constants, actual CRC V1–V9 stream bodies, all read-side SAVE-local shape validators, extracted real line/crate/monster/topology/position/activation/drop file-shape bodies and map ID predicate, separate C objects (catalog target lookup aborts if erroneously used in file-only validation). Synthetic canonical little-endian records, independent table-driven CRC and FNV fixture construction, V1–V12, empty monster cohort with nonempty resource/script/removal/crate/automap examples. Flip one bit at every payload byte, independent re-seal of wrong magic/version/length/core reserved and selected section mutants, zero CRC, length +/-1, known V12 pickup provenance vs V11 rejection. UBSan. No real historical file supplied by user, no claim of actual game-state round trip, populated spatial cohort or resident/catalog restore. The P0e-b1 controlled transport oracle is retained unchanged.

Production fix limited to crateTransformsDisjoint: V8/V9 validators evaluate this predicate even when preceding independent shape checks fail. Equal forged uint16 removedBytes/transformedBytes could drive the cross-check past both fixed bitsets. Bound both byte counts by actual array sizes before iteration; fixture re-seals a record with both lengths 65535. No on-disk ABI, writer, or allocation change. Further audit bounded arithmetic and each owner validator before calling corrupt data fully safe. CI pending, no local compilation or hardware test claimed.

Next P0e-b2b: qualify populated monster topology/position/activation and drop records, exact historical compatibility and all cross-owner constraints; P0e-b3 trusted SD metadata and workspace lease. No firmware flash requested, no V13 freeze or merge.


## P0e-b2b — populated historical spatial and rotating-drop fixtures (pending CI)

Exact P0e-b2 `55a5e176754ff5306483eff78e43fda46fd81593`: push 49289329113 SUCCESS, PR 49289342858 still running at authoring, host GAME-S1 step SUCCESS in both 151652298912/151652347347. Push log confirms 32720 CRC-byte rejects, 57 semantic rejects, 12 zero CRC, 24 length mismatches and known V12 fixture. P0d baseline and P0e policy confirmed (480 return faults, 480 abstract cuts). Main unchanged `68428bf44fc93aea62e35dc6dd283117d5322de4`.

Extend the existing historical codec oracle, not the hardware runner. 20 populated V8–V12 acceptance cases (three logical monsters including moved, dead and hidden; legacy topology without human and human-inclusive topology, raw ALIVE on logical dead allowed as existing contract, cumulative activation ordered independently of sprite order). 20 spatial cross-owner negative cases across V9–V12: individual real shape predicates must pass, independently recomputed owner FNV and file CRC, but composed validator must reject mismatched position identity, moved tile, alive bit, activation membership and position count. 20 local malformed row tests plus six rotating drop rejects. 24 accepted V11/V12 rotating-pool cases (serial 0/1/7/8/9/16/19/65535, taken slot, dog corpse, unknown/known pickup provenance as applicable); one additional V11 known-provenance cross-section rejection. No new firmware code, owner, save layout, workflow step or PAK. Same UBSan harness. Synthetic file-level fixtures only; no full resident restore, genuine resurrection, drop-once, or physical test. No local compilation claimed. Parallel PR #523 remains authoritative for future corpse/resurrection/drop entitlement semantics.

Next P0e-b3: qualify trusted metadata and namespace-safe storage adapter, with pre-capture workspace/slot lease. Writer integration still gated. No hardware flash requested for this host-only milestone.


## P0e-b3a — slot metadata and pre-capture adapter candidate (pending CI)

Exact P0e-b2b `1b9c5077c22eb1e45ceeceac26c53c49f1c0a424`: push 49291247932 / PR 49291261290 both SUCCESS; push log confirms populated=20 cross-owner=21 local=26 rotating=24. Main unchanged `68428bf44fc93aea62e35dc6dd283117d5322de4`.

Storage audit: main.cpp mounts SD with default mountpoint; actual CI uses espressif32 6.12.0, framework-arduinoespressif32 3.20017.241212+sha.dcc1105b. Upstream Arduino 2.0.17 SD.h default /sd; ESP-IDF v4.4.7 fatfs/vfs/vfs_fat.c maps FR_NO_FILE/FR_NO_PATH to ENOENT, FR_DISK_ERR/FR_INT_ERR to EIO, FR_NOT_READY to ENODEV, memory/timeout/denied to distinct errno. The FAT VFS root stat is synthetic, so a successful stat of /sd/ is not sufficient mount evidence. References: https://github.com/espressif/arduino-esp32/blob/2.0.17/libraries/SD/src/SD.h and https://github.com/espressif/esp-idf/blob/v4.4.7/components/fatfs/vfs/vfs_fat.c . Actual bundled VFS version/mount and error behavior must still be verified on CYD.

Add `esp_save_slot_adapter.h`: bounded generated slot paths (1..10, primary/backup/temp, explicit gameplay or diagnostic namespace; /sd only for metadata), typed regular/missing/unknown metadata with immediate errno contract and mount-lifecycle predicate, preflight old files before capture, then cached classifications passed into existing publication policy. A second metadata read checks regular/size stability; no claim of detecting same-size external writers. No caller path, no legacy/config path, no direct production SD or POSIX call yet. Mutation pre/postconditions require regular source, absent destination, expected post-rename size, and confirmed absence after remove; ambiguous outcomes preserve last-good according to policy. Backend capture/verification and IO are synchronous and must hold an exclusive main-loop slot lease (audio worker read-only); no new persistent workspace. Backend must explicitly bind namespace at compile time in diagnostic build, honor CydTestStorage allowlist for relative and VFS paths, use real MainGuard/checkpoints/prepareWrite/finishWrite, retain trusted mount evidence; adapter is NOT yet the production backend. Mount lost or uncertain refuses. Unsupported-length file remains Indeterminate. No second 3508 B capture tail while validating old files.

Host `save_slot_adapter_host.cpp`: actual candidate with counted fake metadata and storage, 60 generated paths (two namespaces × ten slots × three roles), 80 publication scenarios, 16 refusals (errors, mount, directory, uncertain read, size changes, capture refusal, invalid slot), 3 publication fault witnesses, two metadata checks. Capture must follow old-record reads; no reads of old records after capture. No actual stat/SD/ESP32 adapter or runtime changes; no local compile claimed. Next P0e-b3b: wire actual storage leaves, mount evidence, exclusive slot lease, preserve runner exact allowlist and real audio cadence; qualify host then P0e-c writer. Before production use, review policy when unrecognized length or future format prevents overwrite, and return meaningful UI failure instead of silent destructive cleanup. No flash, merge or V13 freeze.


## P0e-b3b — real SD mount/lease and namespace transport (pending CI)

Exact P0e-b3a 8814c0c2d74d24185c08d545ba37053f72fc253a: push 49296132717 / PR 49296141620 SUCCESS. Actual push GAME-S1 log: PASS P0e-b3a paths=60 published=80 refused=16 fault=3 metadata=2. Build log pins framework-arduinoespressif32 3.20017.241212+sha.dcc1105b; platformio.ini espressif32@6.12.0. Main unchanged 68428bf44fc93aea62e35dc6dd283117d5322de4.

Reviewed Arduino ESP32 2.0.17 libraries/SD/src/SD.cpp and SD.h (begin early-returns if _pdrv is set; successful mount installs supplied mountpoint; end clears it; cardType NONE when uninitialized), ESP-IDF v4.4.7 components/fatfs/vfs/vfs_fat.c (FR_NO_FILE/FR_NO_PATH -> ENOENT; disk/internal -> EIO; not ready -> ENODEV; root stat fabricated). Upstream sources and actual package version confirmed, not a byte-for-byte audit of packaged IDF binary. No stat of the root or SD.exists proof. Mount owner now calls explicit /sd via EspSaveSdMount::begin in main.cpp, refuses adoption of a pre-mounted SD; no other known mount/end path. Main-task identity and one noncopyable synchronous lease protect slot transaction; orderly end refuses while leased. Future unmount must first stop/join audio, and use this owner. cardType is cached mount evidence, not proof of physical insertion or hot-swap detection; removable media replacement during a transaction is unsupported. Real IO errors remain Unknown.

Add src/esp_save_sd_backend.h: immutable exact generated slot paths, compile-time namespace, actual stat with immediate errno capture, actual guarded SD remove/rename with MainGuard prepareWrite/finishWrite/checkpoint. Runner stat goes through added CydTestStorage::Guard::statPath with the same exact allowlist; no POSIX bypass or cfg/legacy access via slot adapter. Record leaves are injected only for codec/capture/write/verify and not yet connected to production SAVE. Backend forbids read after any capture attempt, even failed. Existing writer leaves must bracket their actual FAT writes and exact verification; no extra record workspace. The adapter checks mutation metadata before and after; backend is synchronous under the main-only lease, not an external concurrent-writer protocol.

Replacement policy: primary/backup of unknown size, magic, version or declared-length combination are Indeterminate, including a future version sharing 5604 B. The future SAVE-local knownHistoricalEnvelope leaf must enforce this before the real historical validator is called; a complete known envelope with bad CRC or semantics may be Invalid. This gate is a required record-leaf contract, not yet implemented in the production codec. TMP is reserved disposable scratch of this exact slot (including partial writes of arbitrary size); only a proven regular TMP may be cleared, never selected by LOAD or promoted without new capture and exact readback. Unknown metadata or directory blocks its removal. User backups and legacy slot1 source are not scratch. No physical FAT atomicity, hot-swap or power-cut claim.

Host test/save_sd_backend_host.py builds the real backend and slot adapter twice against fake Arduino SD and wrapped stat, both compile-time namespaces: mount failure/adoption/reacquire/exclusion, path rejection incl. direct diagnostic stat, errno classification, directory and unknown-envelope rejection, failed capture phase, four publication cases and cached card loss. Record leaves in this test are controlled fakes; actual codec is qualified separately in b2/b2b. Host MainGuard is the real no-op host variant, not a timing or mutex oracle. CI wired beside b3a. Pending execution. No V1–V12 ABI change, no production writer change, no runner probe, no local/physical PASS. P0e-c must wire real envelope/codec/capture leaves and writer, invert P0d loss witnesses, and test actual slot publication on backed-up CYD SD.


## P0e-c1 — publication envelope and historical boot parity (pending CI)

Exact P0e-b3b 75b4227eacba669910731b91c64ed416d629fe5c, push 49304299592 / PR 49304316314 FAILED globally: push GAME-S1 log confirms PASS P0e-b3b namespace=0 paths=30 published=4 refused=11 and namespace=1 paths=30 published=4 refused=11; Root-J2 inverse-blob test stopped on the deliberate main.cpp mount hook (restored digest 1734fe1a7ee3feccdff14e438f315605b37a0d1d vs historical 2875f048bbde9a38c7782ddcb27632a4fb4c878a). Add exact inverse for the new include and mount call in shared audio_r1_main_parity.py, retaining historical golden SHA and all assertions. No firmware compile reached on b3b, no hardware claim.

Implement actual SAVE-local knownHistoricalEnvelope(path): bounded 12-byte read, exact magic/version/declared length/actual length against real historical ABI sizes V1–V12. Null/open/short/unknown/mismatch fail closed. Same-length future version is not replaceable. Recognized envelope is NOT proof of validity; real full historical reader must still reject CRC/semantic corruption and distinguish transport failures. No LOAD behavior change. The gate uses the existing MainGuard and compile-time SD facade; no allocation or saveWorkspace access. Extend actual historical codec oracle (not a fake classifier) with 12 known versions, 12 known-but-corrupt records, 62 envelope refusals and 25 transport/null refusals; preserve b2/b2b fixtures. Counts are planned, CI pending.

Split P0e-c at this boundary because global CI has not yet compiled the b3b mount change. Next P0e-c2 must wire this gate, preflight then capture, true V12 writer and exact verifier; retain only one live 3508-byte tail, update production fault oracle to preserve all six last-good witnesses, and ensure diagnostic fixture writers do not bypass the namespace. Existing writer remains unchanged and vulnerable until c2. No V13, no PAK or runner growth, no local/physical PASS.


## P0e-c2 — production V12 transaction wiring (pending CI; runner flash dependency)

Exact c1 7a11ba7ecef87f4a9c1c73e574d30124c42a7790: push 49305288797 / PR 49305304517 failed globally. Push log confirms real P0e-c1 envelope known=12 corrupt=12 refused=62 transport=25, both b3b namespaces PASS, Root-J2 exact inverse parity PASS and both normal panel firmware builds SUCCESS (PlatformIO flash 1443345/1443329 B). Runner ELF checks passed but actual image 1507472 > 1507328 B by 144 B; keep actual image gate and partitions unchanged. Parallel #538 head 225eb5ba5bb5b3cb1830956047ecff23a0f92e5e draft, not merged. No cross-merge, no runner coverage removal. Integration may increase footprint; full CI remains dependent on runner consolidation and measured margin.

Remove vulnerable commitRecordAtomicCurrent. SaveCurrentRecords owns the existing capture prefix reference, existing stack sections, nullable tail and immutable selected slot. Backend and adapter preflight primary/backup with actual envelope + reader (read scratch freed before capture); only then allocate single 3508 B capture tail. Capture uses actual captureRecord; write/verify use actual segmented writer and 64-byte exact comparison. RAII releases tail on all returns, and explicit release preserves original diagnostic heap boundary. CommittedCleanupPending counts as successful SAVE, recovery/refusal do not; print numeric publication result. Diagnostic mission fixture variants use the same transaction, with V11/corrupt-CRC controlled variants behind runner define, slot10 only. Legacy V8 writer unchanged; no LOAD or format change.

Replace P0d actual transport oracle with same real readBestRecord, writeExactCurrent, readExactCurrentMatches plus real SaveCurrentRecords, backend and adapter. Controlled opaque record validity/capture leaves and fake SD/stat; inject eight single failures, no compensating rollback rename, invert six last-good-loss witnesses, preserve slot/legacy/temp/append checks, add cleanup pending, unknown envelope, failed capture and stat refusal. Planned tests, not PASS; real codec fixture oracle remains separate. No extra record allocation, physical FAT or power-cut claim. No local build or CYD validation. Full CI and physical qualification remain required; do not merge.


## P0e-c3 — audio mutation boundary and ambiguous FAT returns (pending CI)

Exact c2 d3dd95bdfb051626a2389d33797d1269c21359e4: push 49331382116 / PR 49331405704 FAILED at the early P8a production PDM ownership step (audio_pdm_runtime_host.py line310 still extracts retired commitRecordAtomicCurrent). Corpus and Inventory/Arsenal jobs SUCCESS; GAME-S1 and firmware compile not reached, so no c2 transaction PASS yet. Main unchanged 68428bf44fc93aea62e35dc6dd283117d5322de4; parallel runner PR #538 still draft at ebb4cac73cbf75cc0edf199788e30a3cb91412fa.

Update P8e structural oracle to follow actual production ownership: retain all nine measured writer windows, match exact operation names and leaves, assert both normal and diagnostic remove/rename leaves are within MainGuard prepareWrite/finishWrite/checkpoint, retain exact readback buffer/checkpoint witness, follow SaveCurrentRecords -> backend/adapter and both gameplay/fixture publication callers, retain 80ms reserve bound. No firmware change, no old SHA rebaseline or weakened timing gate.

Extend real c2 transport oracle with a counted fake FAT mutation window: each writable open, write, flush, writable close, remove and rename must occur inside exactly one measured window, including failed returns; read-only close is not a mutation. Check cumulative equality and each transaction. Four before/after-effect ambiguity witnesses added: backup removal applied but false with good primary; primary->backup applied but false; TMP->primary applied but false with retained backup; final backup cleanup applied but false with exact committed primary. Conservative RecoveryRequired / CommittedCleanupPending are intentional even if metadata suggests operation took effect. Preserve the six last-good witnesses, earlier policy/codec tests and all runner gates. Host fakes are not physical FAT or audio timing proof.

No firmware/PAK/partition change, no local/physical PASS. Full CI still gated by runner budget, previously -144 B at c1; no new c2/c3 linked image measurement yet. Next inspect exact CI results and correct any further stale source oracle; do not merge. Qualify transaction on spare slot only once build and flash budget permit; P0f is separate LOAD resident preservation work.
