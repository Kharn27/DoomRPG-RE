# GAME-COMPLETE-SCRIPT P1 — CYD PASS 7/7 + final CI PASS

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

## Opt-in CYD profile (hardware validated)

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
Hardware PASS below; final P1 CI 46642982991 SUCCESS. The P2 revision of the opt-in profile continues to three further BSPs after the P1 suite; see P2 pending protocol.

## Physical evidence — 2026-12-01 13:03 CET

Serial file `platformio-device-monitor-261201-130334.log`, SHA256
`bf8c21827f95d357437ae7a4628d1fe4995c75749c285c99ab347a6b872af5c1`.
Candidate associated with requested flash: `8bd6cfa4b16f946b57fa73eaa94076d6e97b18f2`; Serial does not
embed the Git SHA. Actual CYD ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM,
classic inversion on, framebuffer 38400 B. Junction checkpoint V11 slot01
5604 B loaded, CRC 4a2c5800, runtime arena bc432a0f; original HP 40/40,
armor 28/28, credits 12, script storage 73 B. Probe seeds HP 28 and state 0.

| Case | Physical result |
| --- | --- |
| rollback-injured | HP 28→40 provisional, 4 commands, exact rollback, no audio |
| commit-injured | HP 28→40, state 1, two HUD messages, one audio intent |
| dialog-state1 | state 2, HP unchanged, audio delta 0 |
| dialog-state2 | state 3, HP unchanged, audio delta 0 |
| dialog-state3 | state 0, HP unchanged, audio delta 0 |
| heal-at-full | HP 40→40, actual 0, one message, one audio intent, state 1 |
| store | vendor 0, 11 entries, zero purchases, close and world redraw |

```text
[DIALOGCHAIN] ROLLBACK event=1 firstGlobal=2 exact=yes
[SCRIPTSTAT] HEALTH event=1 cmd=1 hp=28->40/40 amount=100 actual=12 provisional=yes rng=untouched
[SCRIPTSTAT] COMMIT event=1 hp=40 credits=12 messages=2 sounds=1
[SCRIPTSTAT] HEALTH event=1 cmd=1 hp=40->40/40 amount=100 actual=0 provisional=yes rng=untouched
[SCRIPTSTAT] COMMIT event=1 hp=40 credits=12 messages=1 sounds=1
[DIALOGCHAIN] OWNER-RELEASE journal=1252 topologyCapacity=0 activeAtTeardown=0 heap8=55816->57084 recovered=1268 owner=none
[GC-SCRIPT-TEST] PASS reason=seven-cases-plus-original-snapshot-restore restored=yes
[GC-SCRIPT-TEST] SUMMARY PASS cases=7/7 map=9 saveFileIO=none rngTable=checked input=parked reboot-required
```

Two SFXGEN START/END for 5134 (4160 source frames, 11466 output frames,
17 reads, heapAlloc=0); user confirms hearing healing. Music M_DEAD.wav
IRQ0 gameplay, measured 22025 Hz; no underruns in observed stream.
Heap8 before journal 57084 B, after release 57084 B; largest 40948 B.
No reset/panic or save write in the supplied capture. Probe asserts the
listed player/script/world/RNG/PAK invariants. This is not an independent
SD byte-for-byte before/after comparison. Fast-forward bypasses normal
human input timing by design. STORE test verifies no-purchase open/close,
not actual purchases. World frame hashes need not be equal (ambient animation).

## CI evidence and post-test scope

Run [46635010406](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46635010406):
step 246 PASS original stat oracle, Junction witness and all five mutants
(wrong credit direction, reject legacy upper bits, lose rollback, skip healing,
lose map message). Steps 254–259 PASS four original profiles and opt-in
probe (96244 B static RAM / 961693 B flash normal; probe 98044 / 963965 B).
Step 260 FAIL missing normal firmware.elf, after switching project config
cleaned common build folder. Fix isolates the diagnostic build directory
in workflow only; no source, PlatformIO config, asset, or oracle changes.
Full ELF audits and final CI passed in [46642982991](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46642982991), commit a0e48e5a1bb5e8b5d7e559a87b2b3ade0508ae13. No new flash required for that P1 docs/CI-only change. User requested continuation in the same branch; P2 changes require their own physical evidence. Issue #484 remains open until merge.
