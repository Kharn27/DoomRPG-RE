# GAME-COMPLETE-SCRIPT P1 — pending validation

Base: `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`. Issue #484 remains open. PR #496 draft.

## Implemented boundary
- EV_INCSTAT (21) / resource 2 only: original signed credit arithmetic, 8-bit amount, high operand bits ignored.
- Whole eligible suffix preflight, cumulative signed overflow guard, existing lazy player snapshot, removal flag, rollback and explicit journal closure at dialog commit.
- Non-credit operands remain fail-closed with exact operand diagnostic. No assumption about Junction event 1's actual operand. Health, armor and XP need their distinct feedback, level-up and RNG contracts; DECSTAT/REQSTAT remain restricted to prior native paid interactions.
- No save schema, renderer, audio, PAK or permanent owner expansion.

## Host / corpus
The existing paid-interaction harness now links the real PlayerState and compiles the original credit dispatch/status/arithmetic from src/Game.c and src/Player.c. Synthetic continuation tests cover exact player state, amounts, high bits, repeat/remove, mask restoration, failed remove and rollback, unsupported suffix and overflow. No BSP fixture is fabricated as original.

A0 (#376, head a43345fd6c92d409d24b1866b7f4a9da1138d4dd) previously verified 13 catalogue BSPs, 906 events, 3102 bytecodes and 36 opcode IDs. Raw assets and per-command A0 JSON were not available during this session. Generate the complete worklist locally (from repository root, adjust PAK path):
```bash
git fetch origin pull/376/head
git show a43345fd6c92d409d24b1866b7f4a9da1138d4dd:ESP32/tools/game_complete_a0_inventory.py > /tmp/gc-a0.py
python3 /tmp/gc-a0.py --pak /path/to/DoomRPG-ESP32.pak --catalog ESP32/src/esp_map_catalog.c --output /tmp/gc-a0.json --strict
python3 ESP32/tools/game_complete_script_inventory.py --a0 /tmp/gc-a0.json --output /tmp/gc-script-matrix.json
```
The matrix records raw operands and occurrence contexts, not reachability. Native status/host/CYD evidence remains unknown where not audited. Junction witness includes events 0 and 1. Do not commit commercial assets.

## Validation
No local full firmware build or hardware test performed. CI and CYD pending. No new flash requested before confirming the actual resource and full eligible closure. The automated physical scenario, save roundtrip and audio checks are not yet implemented. Existing hardware evidence is in MILESTONE_PERF_GAME_P6A_AI14_GROUPED_CYD.md.

Priority: resolve actual 21 operands; review 22/23 and pause/WAIT closure; GOTO/TRIGGER and ACTIVE_PORTAL/Endgame. A0 Sector 5 save capacity is tracked separately in #425; avoid duplicate modifications.
