# GAME-GIVEMAP P1 — pending physical qualification (#525)

Base main: `2af0d96f4686d1440038120236934fd447f8487e`. Branch `agent/esp32-givemap-all-terminals-p1`, draft PR #526. This is a pre-test protocol, not a physical PASS.

## Original behavior

The pinned original PAK census checks all 13 maps / 3102 commands and identifies exactly nine terminal closures. See `test/game_givemap_corpus.py` and `include/cyd_test_givemap_cases.h`. Production has no map/event exception table. The original Game_givemap reveals all lines except flag 0x20, all sprites, and visits entrance tiles. The native automap owner already implements these effects.

Sector 1 (map id 2, tile 296, event 25) begins with GIVEMAP + CHANGESTATE, followed by ordinary DIALOG, NEXTSTATE and a state-1 DIALOG. The previous synchronous planner rejected the modal boundary. The prefix now journals before presentation; only a published first modal commits it. Cancel leaves the published prefix and does not execute the suffix. A failed modal open restores the unpublished prefix. Existing modal-first terminals use the existing resume owner. Sector 5 (map id 6, event 29) targets two missing tiles (217/248); legacy handles them without mutation. The native planner proves absence against the immutable sorted event table before treating them as handled; corrupt or unavailable owners and malformed operands fail closed. Sector 5 remains in state 0 and repeat reveals nothing new.

## First physical test

Use the existing esp32-cyd-test-runner-inverted (or matching normal-panel profile) and original PAK on SD. Select SCRIPTS DIALOG: expected 13 cases (4 prior modal cases unchanged + 9 terminals). Each new case checks original identity and raw bytecodes, exact independent automap and script snapshots, BACK/no-BACK, rollback before presentation, commit, repeat, RNG/player and owner return. No save file I/O, no spatial SELECT, no audio service in these diagnostic cases. FULL expected 111 cases, 30 suites, only after targeted PASS. No new profile or flags. Capture full Serial, including suite start/end and cleanup.

Then use the normal gameplay profile esp-cyd-inverted on the same board. In Sector 1, use the actual terminal at tile 296 from the reproduction. Check the first dialog, BACK and retained map reveal, reselect, finish the dialog, then reselect for the second text. Inspect automap and verify save/reload using a separate test slot if desired. Runner RAM is not normal gameplay RAM. Actual physical results and SAVE/LOAD verification remain pending. No new assets, runtime ZIP, rendering or audio backend changes.
