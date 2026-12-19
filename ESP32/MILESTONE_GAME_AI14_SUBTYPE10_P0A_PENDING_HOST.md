# GAME-AI-14 SUBTYPE10 P0a — original source oracle, pending CI
Base main `292d3f2cecd4c7c76ae4ce33ca51cf02ae616d96`. Issue #438 (open), epic #442, historical draft #440 retained. No production modification; P1 gated on original and native regression oracles, not on this isolated original harness alone.

## Recovery
- #438 body and both comments read: Sector1 sprite149 skipped 43 turns (357..399). Historical capture did not embed a firmware SHA.
- #440 open draft, 10 commits, 14 files, HEAD b1d1bd7b5115a81b4db7a0592237621ff679b17d; initial a41cf9f guarded fallback, subsequent CI/history inverses, a42999d removed missed movement and publisher guards; final two commits repaired historic inverses. No CYD PASS. All changed-file patches fetched; detailed review of policy, sequence, state, turn, movement/publisher and historical tests; full per-hunk history re-audit required before adapting code.
- PORTING_STATUS, DOCUMENTATION (large cumulative records fetched, focused latest/relevant entries reviewed, not exhaustive line-by-line), CYD_TEST_RUNNER, P12 navigation and actual platformio.ini/registry inspected.
- #425 remains open at 51399ab3f0da8383e70c0e2e2a15bbb0177f2cc4 (storage migration/topology, not imported). #520 merged at historical head 46266f3163a486c23600004d0a0c4fcfe10336bb (credits/title/intro PDM); #521 open at eb470786ee9aa6c0d168ca613668dfe84eda09a5 (final audio), no cross-merge. Re-read all refs before subsequent work.

## Source matrix
| ORIGINAL (source lines at base) | CURRENT NATIVE / gap | Owner | Oracle/TNR |
|---|---|---|---|
| Entity.c:734-761 stationary only, clear target and 0x1000000, one byte <84, toggle 0x800000 only on fallback | active_sequence.c:355-363 skips all; turn.c:687, movement.c:1066, movement_publish.c:252 further guards | ActiveSequence, MonsterState, ProcessRng | 256 values both with/without corpse, 83/84, continuation, initial alt, invalid/refill |
| Entity.c:744-757 distance squared nonzero <=0x4000, sprite bit 0x1000000, entity bit 0x2000000 clear, first inactive circular candidate | dead record + visual is not proof of all eligibility flags; no inactive-order owner | MonsterActivation/State/Position | radius, hidden/gib, reserved, first vs nearest |
| Game.c:537-559 mask 16263 includes player destination tile 0x100 sentinel and typed tile chain (including line/overlay entities where linked) | sprite-only scan in #440 cannot prove exact occupancy; current topology/line owners to audit | SpriteTopology, line, PlayerView | each bit, player, line, reservations |
| Entity.c:19-25 queue attack at combat-list head; Game.c:113-150,411-442 remove from old ring, append new ring tail | native active order retained for map session, skips dead records; native turn pauses per probe, not original collect-all | ActiveSequence, Activation, Retaliation | competing reservations, death/revive order, no double activation; explicitly establish observation order |
| Entity.c:763-819 ordinary attack/movement; CombatEntity.c:9, Combat.c:79-85 subtype10 both weapon15, rangeMin3 | four gates; current P12 barrel owner excludes subtype10 (weapon15 invisible projectile); native generic miss RNG and presentation not yet proven for Vile | Turn/Movement/Publisher/Retaliation/AttackVisual | 216/217, close 37/38, no-path, barrel, same weapon different pose/sound |
| DoomRPG.c:1104-1116 refill before index127 byte; current rng replay guard begin/end/commit reservations | #440 copies Random_t on rollback but hidden generator/refill lease persists; prefix committed before movement publication, invalid-only rollback insufficient | ProcessRng/RngReplayGuard | cursor126/127, reservation lifetime and exact next live byte, all failure exits |
| Combat.c:517-619 stage0 +250ms; one shot, attack frame +150ms, idle 10*50ms, SFX5124 (0,3) | existing cooperative visual/retaliation, no weapon18 route | AttackVisual, AudioIntent, Retaliation | exact stage/timing/source sound; no player damage/combat RNG on non-player target |
| Combat.c:638-658 final mask recheck, restore HP/armor max, clear corpse/target-reserved, alive, nextAttacker=NULL, activate, relink stored tile, HUD/facing | missing native transaction | MonsterCombat/State/Activation/Topology | successful and occupied final resolution, rollback |
| Combat.c:656-658 occupied final resolution only prints Raise failed!; no clear of reservation in this branch | apparent original sticky reservation; need full cleanup/cancel-path audit and PO arbitration if original remains sticky (mission forbids indefinite accidental reservation) | transaction owner | two casters, failure, reset, no orphan |
| Entity.c:163-193 XP, corpse/gib, deactivate, unlink, drop; 249+ special deaths and 1068+ corpse trimming | native death owners already functional; revived second death not audited | MonsterCombat/drop/stats | repeated death/drop/XP parity incl special families |
| Game.c:803+,1096+,2041+ original load rebuilds list from initial entity order and active flags; writes entity/sprite flags and stats, not list pointers | V12 native snapshots state/topology/position/first-activation; no inactive order field established | SAVE V12 | original save/load vs runtime order; potential conflict with PO same-candidate contract, no format change without approval |

## P0a executable original fixture
`python ESP32/test/monster_subtype10_original_host.py` extracts and compiles actual legacy Entity_aiThink, Entity_attack, Game list/link/occupancy functions, byte RNG, stat getters/setters and the weapon18 resolution branch in a host-only controlled fixture. Original weapon table and rangeMin entries extracted from source. 512 gate fixtures plus geometry, mask, order, reservation, continuation, refill indices, ordinary 217 branch and real extracted success/failure resolution. Stubbed trace/path service outcomes, deterministic refill table, HUD/sight sound and facing; no native, real renderer, audio, original hidden generator, complete combat sequencer or save execution claim. CI adds one step; all existing assertions retained. No CYD runner registration yet.

## P1 gates / specific old patch defects
1. #440 applies special prefix unconditionally at active member dispatch, before proving stationary vs continuation; no reuse until this boundary is explicit.
2. #440 preflight scans sprite topology instead of actual occupancy domain (player sentinel, line entities) and scans dead record order. For interim P1 may conservatively defer any plausible corpse, but must never assert exact no-candidate from incomplete flags. No new gameplay changes in P0a.
3. #440 rollback only handles invalid member probe; current movement publisher can fail after that branch. Need a transaction covering RNG, alternate state, publication and guard reservation, not just Random_t copy.
4. Subtype10 weapon15 has special no-sprite204 launch (Combat.c:314-317), special impact animation9 (1381-1386), and missile height30. No generic projectile substitution. Audit direct, no-path/barrel, miss RNG and animation before widening gates.
5. Native activation is first-ever activation (64 slots, 1024 sprite bitset), not actual removal/reappend. Two histories can have distinct live inactive order even with same first activation history; V12 state fields alone do not prove order. Legacy LOAD rebuilds, may not preserve live order; verify exact reconstruction and reconcile same-candidate requirement before proposing format extension.
6. Establish native before/after state fingerprints for all 13 other subtypes, host and CYD lazy fixture; do not lower existing guards or change production until proven. Existing registry inspected, count still to derive from all descriptors, no FULL claim.

## Baseline main CI
Push run 47854534266 SUCCESS, job 146751832272. Flash limit 1507328 B:
| Profile | static RAM B | flash B | free B |
|---|---:|---:|---:|
| esp32-cyd | 99668 | 1396285 | 111043 |
| esp-cyd-inverted | 99668 | 1396301 | 111027 |
| esp32-cyd-test-runner | 102444 | 1477609 | 29719 |
| esp32-cyd-test-runner-inverted | 102444 | 1477625 | 29703 |

Normal .dram0.bss 82264 B, .dram0.data 17404 B. Diagnostic headroom only 29703 B inverted. No runtime heap, p95, stack, DMA or matched turn metrics measured at this SHA. No local full checkout (network unavailable), no PlatformIO local executable; new oracle/CI pending. P0a only; no P1 code, no physical test requested yet. No SAVE, audio, partitions, production source, flags or diagnostic registry modified. P0 is not complete.
