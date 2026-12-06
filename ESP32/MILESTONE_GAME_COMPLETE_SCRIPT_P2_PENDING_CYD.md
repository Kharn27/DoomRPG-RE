# GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS

Same branch agent/esp32-game-complete-script-p1, PR #496 draft.
P1 CYD 7/7 and CI 46642982991 SUCCESS. P2a final physical evidence below; the first P2 failure is preserved for history.
Original PAK identity: cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464.
No original assets added.

## Native closure scope

- EV_REQSTAT/EV_DECSTAT: resource 1 armor or 2 credits, exactly one matched debit, before OR after the first no-back modal. Gate refusal leaves player and script unchanged. Debit field is armor bits 16..23; preserve all other packed fields. Legacy signed credit domain. A second paid execution cannot replay an active continuation.
- Plain WAIT: bounded eligible closure starting after DIALOGNOBACK, optional supported health/credit grant, one WAIT of 1..10000 ms, optional NOTE or MESSAGE, second DIALOGNOBACK, supported state suffix. Existing journal and monotonic continuation timer; no delay() or new worker. Start timing only after successful prefix presentation, block normal input during WAIT. Failed subsequent modal publication retains the already-committed prefix and retries only the unpublished suffix. Existing Sector1 particle path retained.
- Real legacy Player_checkStatusItem/Player_addArmor/CombatEntity armor functions extracted for host oracle. Original PAK fixtures, not a synthetic new script. Historical SHA oracle inverses preserve older byte-level proofs.

| Original map | CRC32 | Event/tile/global | Closure |
|---|---|---|---|
| Sector 2 (3) | f39f0256 | 29/461/67 | state0: dialog0 WAIT1000 NOTE2 dialog3 NEXTSTATE4; state1: REQSTAT5 armor10 DECSTAT6, state targets 617 and 425, NOTE9, dialog10, NEXTSTATE11 |
| Sector 5 (6) | 58fbefae | 26/382/74 | state2: REQSTAT4 credits20, dialog5, DECSTAT6, NEXTSTATE7; state5: dialog12, INCSTAT13 credits20, WAIT500, dialog15, NEXTSTATE16 |
| Junction Destroyed (10) | 04cf8f8a | 44/839/155 | state1: dialog2, INCSTAT3 health100, WAIT300, MESSAGE5, dialog6, NEXTSTATE7 |

Host harness uses real native filter/journal/player, mock rendering/dialog/NOTE leaves and synthetic surrounding target-event positions with original target tiles. Run 46645849580: historical gates and host executable including original P2 fixtures passed; mutant wrong armor field survived because the exact-payment test left zero. Added 15→5 armor case to reject it; rerun required. Further mutants early timer and rejected late debit. No waiver.

## One-flash CYD campaign (validated by P2a retest)

Use the same copied SD and Junction slot01 as P1, from ESP32:
```bash
pio run -c platformio-script-test.ini -e esp32-cyd-script-test -t upload
pio device monitor -b 115200
```
After loading Junction once, existing P1 seven scenarios run, restore their original player/script snapshots, then diagnostic-only code loads Sector2, Sector5, Junction Destroyed directly from verified PAK using resident lifecycle, real spawn and session owners. It yields to the real coordinator during session priming. No exit/SAVE event, no save write, no new checkpoint required. Fresh diagnostic player for each subsequent BSP. No production code path for the test loader.

P2 cases: Sector2 introduction + NOTE/1000ms; armor refusal 9<10; armor15→5 + target-state and note mutations; Sector5 refusal19<20, late debit31→11, refund11→31 after 500ms; Junction Destroyed heal18→30 and 300ms. Compare full player/script snapshots, NOTE length, world/line/topology/automap fingerprints, RNG, audio intent count, PAK lease, framebuffer and NULL media pointers. Original fresh-map snapshots restored in RAM before next map and at terminal. The test is not a continuation of the player's saved campaign and does not restore the initial Junction resident world at the end; reboot required. No manual spatial movement, no byte-for-byte SD audit.

Expected terminal:
```
[GC-SCRIPT-TEST] SUMMARY PASS cases=7/7 ... next=P2
[GC-SCRIPT-P2-CYD] SUMMARY PASS cases=7/7 ... reboot-required
```
Any FAIL (including map-bootstrap or prime) is an unvalidated case; send full serial. Reflash production env to resume real play. The test-only map loader passed on all four maps in the P2a retest.

## Remaining boundaries

Not a general implementation of all 126 WAIT occurrences, GOTO/TRIGGER, XP, arbitrary debit or arbitrary modal flow. Failure dialog uses original map string; legacy separate transient refusal HUD and exact visual ordering of queued messages are not yet fully reproduced. Busy feedback queue may skip cosmetic messages. No actual spatial SELECT route, save roundtrip after mutations, or general CHANGEMAP progression is claimed. No merge before final CI and physical evidence.

## P2 first CYD result — 2026-12-01 14:01 CET (FAIL 6/7, P1 PASS 7/7)

Serial platformio-device-monitor-261201-140125.log SHA256 a42fa05aba9f81d41d6886f8c7056c084d3951802052cc6c7b468124093d1a88. Requested candidate 45b9fedbbc5fd2b72f7e5c25cbf3c4477fe760eb (no embedded Git SHA). All four map bootstraps succeeded, actual sector2 intro 1159ms, sector5 grant 632ms, destroyed heal 472ms; all three exceed requested WAIT minima. Sector2 armor 15→5 and note bytes 53→80, Sector5 credits31→11→31, refused gates intact. P1 exact 7/7. Journal 1256 B, actual released 1272 B on all four maps. No panic or reboot; heartbeat continues through 65s. Final failure: event44 cmd6 opens with PAK lease retained, MESSAGE feedback queued after open, subsequent typewriter present attempts world feedback and fails (ACTIONFEEDBACK FAILED kind5), then probe parks. No final P2 PASS. Sector5 separate audio guard rejects 16 KiB ring (45132 after vs 46080 minimum, 948 B short), no allocator failure. Do not lower reserve on basis of instrumented build.

P2a: modal paint uses direct physical Base like other exclusive modal owners; retains ActionEngine queue until world redraw after dialog close, avoids world decorators during PAK lease. Real dialog C host regression models pending feedback arriving after initial paint, SELECT/close, physical failure propagation. RC12 census now admits exactly two guarded diagnostic NOTE/CHAIN resume calls. Probe logs close status and attempts restored world redraw on failure. No player/stat arithmetic changed. Retested below with the same 14 cases.

## P2a final CYD evidence — 2026-12-01 14:49 CET

Requested test SHA `9f44d5dcc938f225224c913153c127f71e99ef5e` (not embedded in serial); CI [46653046601](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46653046601) SUCCESS, including RC12 census, compiled real dialog touch regression, script host oracle/mutants, four existing firmware profiles and isolated opt-in profile, ELF audits. Serial platformio-device-monitor-261201-144921.log SHA256 cdadb813526a63c66394d3a03f48b82e3ff397f1015f4e8348dcfe0cc7914b79.

| Map | Cases | Witness | Journal release heap8 |
|---|---:|---|---|
| Junction (9) | 7/7 | HP28→40, rollback exact, states0→1→2→3→0, full heal no overflow, STORE, SFX5134 twice | 55364→56636 |
| Sector2 (3) | 3/3 | WAIT1000 elapsed1180ms, armor9 refused, armor15→5, notebook53→80 | 47360→48632 |
| Sector5 (6) | 3/3 | credits19 refused, 31→11→31, WAIT500 elapsed631ms | 60260→61532 |
| Junction Destroyed (10) | 1/1 | HP18→30, WAIT300 elapsed471ms, MESSAGE queued during second modal, FASTFORWARD, CLOSE input3 packOpen0, suffix state2 | 52452→53724 |

Every release recovered 1272 B for 1256 B journal (16 B allocator overhead), no active transaction or topology allocation at teardown. Exact RNG checked per case. Final summary PASS 7/7 after initial P1 PASS 7/7, input intentionally parked; heartbeat continued through 57255ms, heap8 53724 / largest34804 stable. No ACTIONFEEDBACK FAILED, panic or watchdog in log. 160x120 RGB565 38400 B, shapeData/mediaTexels NULL, no PSRAM. All three waits include scheduling/render overhead, not precision timing benchmarks. Queue survived sufficiently for successful dialog close/world redraw; no separate visual text-integrity witness. Sector5 SFX-only ring rejected again (61532→45132 vs required46080, deficit948 B; cleanup back to61532). No reserve lowered; this is a separate audio issue to test in normal build, not a script failure. Zero underruns reported by active audio streams, but Sector5 playback not established. No actual spatial SELECT, save-file hash comparison, V11 disk roundtrip or whole-campaign completion claimed. Diagnostic restores per-map RAM snapshots, not the initial Junction world; reboot/reflash normal required.

Post-test validation commit is docs-only. Main observed at 9f49f46378ffc0c9b4e347013c08c1a66bd3567e (END-MISSION-UI merged); a separate integration commit, if made, is not the identical tested firmware and needs its own CI and grouped regression. No merge to main authorized.
