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
