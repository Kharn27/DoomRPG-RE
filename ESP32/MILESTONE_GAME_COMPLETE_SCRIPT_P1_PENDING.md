# GAME-COMPLETE-SCRIPT P1 — pending validation

Base `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`. PR #496 draft, #484 open.
The original PAK uploaded on 2026-12-01 is byte-identical to A0:
SHA256 `cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464`,
2,457,398 B. All 241 entry CRCs verified, all 13 BSP CRCs verified, 906 events,
3102 uniquely linked commands; 36 opcode IDs. No original archive committed.

## Exact Junction witness (BSP CRC32 4a2c5800)

Event 1, tile 558 (14,17), initial state 0, 11 bytecodes:
```
offset id arg1     arg2
0      26 0000002a 00000100
1      21 00006400 00000100
2      42 0000140e 00000100
3       4 0000002b 00000100
4      19 0000110e 00000100
5       8 0000002c 00010100
6      19 0000110e 00010100
7       8 0000002d 00020100
8      19 0000110e 00020100
9       8 0000002e 00040100
10     11 0000110e 00040100
```
First closure heals 100 capped at max HP, publishes SFX 5134 and map message,
then advances event state to 1. Subsequent visits advance 1→2→3→0.
The neighbor STORE is event 0 tile 527, sole opcode 33 arg1=0 arg2=0x100.

All 4 EV_INCSTAT occurrences:
- Sector 1 event 1 tile 80 offset 1: resource 0 amount 10.
- Sector 5 event 26 tile 382 offset 13: resource 2 amount 20; WAIT and another dialog follow.
- Junction event 1 tile 558 offset 1: resource 0 amount 100.
- Junction Destroyed event 44 tile 839 offset 3: resource 0 amount 100; WAIT, MESSAGE and another dialog follow.

EV_DECSTAT/REQSTAT: three each, Sector 1 credits 10, Sector 2 armor 10,
Sector 5 credits 20. Prior paid interaction route admits only the bounded
credit/particle WAIT closure. Other variants remain P2 work.

## Implementation and evidence
- Real PlayerState positive health saturation, full health is a successful no-op;
  credit amount remains low 8-bit, original upper bits ignored. Existing journal
  owns player and script rollback. Bounded message staging uses existing FIFO,
  no pickup flash. Audio and message publication after successful world frame.
- Actual Junction witness and full-health / injured / rollback / commit tests
  compiled with real EventChain and PlayerState; original credit dispatch
  extracted from Game.c/Player.c. Run 46633229074 step 246 PASS including 3 mutants.
  Full run superseded, not a complete firmware CI PASS.
- Cosmetic legacy 500ms face-only damage timer on positive health is not yet
  implemented; do not activate the existing pain/shake/weapon tint lease for healing.
  Busy feedback queue may skip cosmetic messages (same policy as existing pickup).
- General WAIT, armor debit, XP and generic flow control still fail closed.
- The script inventory tool consumes the A0 report for all occurrences/operands.
  A0 input is generated from local PAK; do not commit commercial assets.

## Opt-in CYD profile (not hardware validated)

From repo root:
```bash
git fetch origin
git switch agent/esp32-game-complete-script-p1
git pull --ff-only
cd ESP32
pio run -c platformio-script-test.ini -e esp32-cyd-script-test
pio run -c platformio-script-test.ini -e esp32-cyd-script-test -t upload
pio device monitor -b 115200
```

Use a spare or copied SD card with a known Junction checkpoint. Choose LOAD
and that checkpoint. The probe takes ownership after resident activation,
disables touch and parks gameplay after seven cases. Non-Junction load reports
FAIL and parks. It restores player/script snapshots in RAM; no SAVE API called.
It checks exact full player and script bytes, world/line/topology/automap
fingerprints, visible process RNG table, audio intent count and ID, 38400-byte
framebuffer and null legacy media pointers. Actual audio playback and V11
disk serialization are separate validation boundaries. No new gameplay or
save dispatch after probe activation. Reflash normal esp32-cyd after capture.
No full CI or CYD PASS claimed yet.
