# GAME-COMPLETE-SCRIPT P3a — control-flow corpus admission (host-only, pending original PAK)

PR #496, same agent branch; integrated main 36501ca1f103b6321869b2eae2bdb327bea6490a, starting head a430d89d42bf551202120165e916c6fa50345247. P2a 14/14 physical PASS on previous candidate, integration CI 46661388251 SUCCESS. No new firmware test or production opcode admission here.

## Verified baseline

Historical [A0 original corpus](https://github.com/Kharn27/DoomRPG-RE/blob/a43345fd6c92d409d24b1866b7f4a9da1138d4dd/ESP32/GAME_COMPLETE_A0_VERIFIED_CORPUS.md): 241 entries, 13 BSP, 906 events, 3102 commands. Sector7 15 GOTO, Reactor 45 GOTO and one ACTIVE_PORTAL; Sector6 two TRIGGER, also present in Sector7 (exact count pending). Reactor event23 CHANGEMAP/OPENLINE is separately tracked by #381. The previous PAK attachment was not available to the current session; do not infer missing operands or claim runtime reachability from the report.

## Legacy contracts (src/Game.c, src/DoomCanvas.c)

* GOTO(1) decodes x/y/angle bytes and sets tile-center destination, both angles, and view offset using the existing sin/cos (not the new angle). Marks isUpdateView and sets movement flags EXIT=240/ENTER=15. DoomCanvas_updateView subsequently completes movement; finishMovement executes destination tile using 15|0x400|facing, refreshes facing, uncovers automap, touches destination and advances turn. Because GOTO writes both angles immediately, finishRotation is not automatically induced solely by GOTO. Native view + dispatch basis + movement/turn ownership need an explicit proof; do not model as an ordinary cardinal input or manufacture a source EXIT. The source event filter is frozen for the current pass. Verify the actual GOTO/WAIT chains and pause ordering before admission.
* TRIGGER(3) calls Game_executeTile at x*64,y*64, flags=0x100, from offset zero, with the current state/key filter of the target; no walk or collision. Missing/no-eligible target logs warning but the outer opcode returns true. Nested state and removal updates can affect subsequent calls; an outer filter remains frozen. Nested modal/WAIT uses shared legacy saveTileEvent fields and must be traced, not guessed. Require bounded total work/depth, cycle rejection, preflight of all effects and exact reverse rollback; no unrestricted recursive dispatcher.
* ACTIVE_PORTAL(38) sets active, clears spawnMonster, consumes one randNextInt low-byte modulo 3 and marks up to two type12/subtype4 entities (info bit 0x40000) in source entity order. Game_monsterAI calls Game_updateSpawnPortals before active monster iteration. It checks living spawned monster, decrements countdown, chooses from eligible inactive monsters using (rand &4095)%count, attempts original placement/visibility, then sets countdown 1+(rand&3). Actual topology, RNG, persistence, combat/turn and rendering ownership need separate witnesses. Activation alone is not functional parity. Existing V11 layout must not silently lose live portal state.

## Reproducible extraction

From repository root, no flash:

    python ESP32/tools/game_complete_script_p3_inventory.py --self-test
    python ESP32/tools/game_complete_script_p3_inventory.py --pak /path/to/DoomRPG-ESP32.pak --output p3-witnesses.json

The tool requires the exact original SHA256, validates every PAK entry CRC, the thirteen original BSP CRC/count tuples, sorted tile events and complete unique command linkage. Output includes each source event and complete command window, destination event and static filter matrix (states 0..15 and representative highest-priority keys), GOTO coordinates/angles and initial portal definition candidates in sprite-then-line order. No string payloads copied, output file must not already exist. Static matrices ignore removed bits and mutations and do not simulate actual event continuation. The report stays local; no original assets committed.

Local Python synthetic tests PASS; CI gate added. Original PAK report and production implementation pending. No firmware modification, no new CYD flash requested for this preparation.

## P3a actual original corpus verified — 1 December 2026

User supplied the PAK at the branch root, immutable source commit `465333b0753462dfb36438e8a45e19a2450d6d24`, blob `c82d8549127ff56c65573852133f7357b0358b57`, 2457398 B. The connector cannot decode binary blobs directly; isolated GitHub Actions job [142764390947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46681613220/job/142764390947) on `dfc93c230c6fd69789abd953d0114ddb23d51aff` verified the exact SHA256 and all 241 CRCs, all 13 BSPs and exact opcode witnesses. No further user upload needed. Preserve original commit for recovery; **remove the PAK from the PR tree before any merge**, keep any original asset distribution separate from main. Job logs contain numeric witness metadata only.

| Map | GOTO | TRIGGER | ACTIVE_PORTAL | Real source events |
|---|---:|---:|---:|---|
| Sector6 | 0 | 2 | 0 | 36/292 cmd24 and 37/293 cmd0 both target event4/tile116 (20 commands, dialogs/WAIT/shake/particles/audio/sprite changes/state) |
| Sector7 | 15 | 1 | 0 | GOTO event1/tile53 (14), event62/tile882 (1); TRIGGER event15/tile207 cmd19 -> event0/tile41 (60 commands, SHOW/HIDE and state) |
| Reactor | 45 | 0 | 1 | GOTO events1/tile143 (22),30/tile688 (1),37/tile958 (22); ACTIVE_PORTAL event18/tile622 cmd18, original portal sprites89 and164, definition131 |

All GOTO angles cardinal: Sector7 128, Reactor 64. Most GOTO destinations have no tile event; the final destinations can have substantial continuations. Sector7 event1 cmd26 and cmd27 are adjacent without a WAIT: last destination supersedes prior unpublished destination. Reactor event18 portal is preceded by multiple WAIT/sound/shake/HIDE commands and followed by another modal then NEXTSTATE. It is not safe to activate only one isolated opcode and claim campaign parity.

P3b introduces pure operand intent leaves and a compiled host oracle extracting actual legacy cases plus movement flags/facing helpers. Actual 60/3/1 operands sourced on CI from verified PAK, four old cardinal bases per GOTO, original adjacent pair, nested call success/no-event, 256 RNG byte variants for activation and first-two entity marker ordering. No stateful executor/dispatch admission yet. CI result pending at commit creation; no new firmware flash. The native leaf is deliberately not a gameplay implementation; portal persistence and spawn loop still absent, TRIGGER shared pause ownership and long transaction budget still open.
