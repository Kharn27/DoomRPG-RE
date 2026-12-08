# GAME-GIVEMAP P1 — runner PASS, normal gameplay pending (#525)

Base main: `2af0d96f4686d1440038120236934fd447f8487e`. Branch `agent/esp32-givemap-all-terminals-p1`, draft PR #526. Historical first-test protocol below; physical runner acceptance follows.

## Original behavior

The pinned original PAK census checks all 13 maps / 3102 commands and identifies exactly nine terminal closures. See `test/game_givemap_corpus.py` and `include/cyd_test_givemap_cases.h`. Production has no map/event exception table. The original Game_givemap reveals all lines except flag 0x20, all sprites, and visits entrance tiles. The native automap owner already implements these effects.

Sector 1 (map id 2, tile 296, event 25) begins with GIVEMAP + CHANGESTATE, followed by ordinary DIALOG, NEXTSTATE and a state-1 DIALOG. The previous synchronous planner rejected the modal boundary. The prefix now journals before presentation; only a published first modal commits it. Cancel leaves the published prefix and does not execute the suffix. A failed modal open restores the unpublished prefix. Existing modal-first terminals use the existing resume owner. Sector 5 (map id 6, event 29) targets two missing tiles (217/248); legacy handles them without mutation. The native planner proves absence against the immutable sorted event table before treating them as handled; corrupt or unavailable owners and malformed operands fail closed. Sector 5 remains in state 0 and repeat reveals nothing new.

## First physical test

Use the existing esp32-cyd-test-runner-inverted (or matching normal-panel profile) and original PAK on SD. Select SCRIPTS DIALOG: expected 13 cases (4 prior modal cases unchanged + 9 terminals). Each new case checks original identity and raw bytecodes, exact independent automap and script snapshots, BACK/no-BACK, rollback before presentation, commit, repeat, RNG/player and owner return. No save file I/O, no spatial SELECT, no audio service in these diagnostic cases. FULL expected 111 cases, 30 suites, only after targeted PASS. No new profile or flags. Capture full Serial, including suite start/end and cleanup.

Then use the normal gameplay profile esp-cyd-inverted on the same board. In Sector 1, use the actual terminal at tile 296 from the reproduction. Check the first dialog, BACK and retained map reveal, reselect, finish the dialog, then reselect for the second text. Inspect automap and verify save/reload using a separate test slot if desired. Runner RAM is not normal gameplay RAM. Actual physical results and SAVE/LOAD verification remain pending. No new assets, runtime ZIP, rendering or audio backend changes.

## Physical runner acceptance — 8 December 2026

Exact embedded firmware SHA `a0c9415b3631da878ad37eebfe1f949741e0644b`, profile esp32-cyd-test-runner-inverted, real ESP32-D0WD-V3 rev3 at 240 MHz, 4 MiB flash, no PSRAM. One cold boot; log `platformio-device-monitor-261208-004035.log`, SHA256 `167259c9372c6d9a494343c87f834c89c46d8a18a4cd826a0681b40661249ae5`. CI push 47941965668 and PR 47941974051 both SUCCESS on the exact tested head.

| Campaign | PASS | Fail/skip/unsafe | Min heap | Min largest | Min stack HWM |
|---|---:|---|---:|---:|---:|
| SCRIPTS DIALOG | 13/13 | 0/0/0 | 53320 | 36852 | 2348 |
| FULL (30 suites) | 111/111 | 0/0/0 | 46932 | 36852 | 1388 |

All nine original terminal fixtures pass twice (18/18); the four historical modal cases also pass twice. All 26 scripts_dialog cases reclaim exact entry heap (112816 B targeted, 112616 B FULL). Each new case uses a 3016 B lazy test baseline, 1256 B existing journal with 404 B automap snapshot. All witness flags reveal/script/player/rng/rollback exact, immutable=1, saveFileIO=none. Every case cleanup memory=1; FULL 107/111 exact heap handbacks. Four non-dialog first-use deltas are save_isolation/1 -200 B, load_ui_rgb/1 -444 B, audio_native/1 -28 B, audio_pdm/1 -36 B, total -708 B; not a global leak-free claim. No new runtime assets or MAPFLASH writes observed for these terminal cases.

Sector 1 event25: 410/413 lines, 272/278 sprites and 3/4 entrances newly revealed on first grant per campaign; BACK retains prefix, event remains state0 until resume. Three PREFIX-PAUSE records per campaign, subsequent grants all zero deltas; suffix rollback exact, commit state1, repeat dialog offset4. Sector 5 event29: two absent tiles 217/248 handled without mutation on each of three grants per campaign, six STATE-NOOP records per campaign; state0, repeat offset0, third grant adds zero lines/sprites/entrances. Other seven terminals finish state1 and repeat their final original dialogue. No production spatial SELECT or terminal-specific persistence exercised by this runner. Normal gameplay smoke and SAVE/LOAD still pending; issue #525 remains open and PR #526 draft. Do not merge without explicit maintainer approval.

## Next gate — actual gameplay

No code change or new runner flash required after this runner PASS. Build the exact tested SHA (or the docs-only descendant on the same branch) using production `esp-cyd-inverted` for the tested panel, `esp32-cyd` for classic normal panel. SOUND ON for ordinary gameplay. Load a separate disposable Sector 1 slot before the terminal, interact with actual tile296 via touch SELECT, BACK before finishing, inspect automap, reselect, finish first dialog, reselect for state1 text, save in a separate test slot and reload, verify map reveal and repeat text survive. Capture full Serial including firmware SHA, SELECT, GIVEMAP prefix, dialogue close/resume, automap and save/load, and any audio issues. Do not require a separate flash for each terminal; the nine semantic closures are already material-proven. If no pre-terminal save exists, a fresh gameplay route is sufficient. No normal gameplay PASS claimed until the log is received.
