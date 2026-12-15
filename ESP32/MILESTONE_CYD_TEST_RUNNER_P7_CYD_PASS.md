# CYD-TEST-RUNNER P7 — consolidation by family, physical acceptance evidence

Date: 2026-12-15. [PR #538](https://github.com/Kharn27/DoomRPG-RE/pull/538), [issue #500](https://github.com/Kharn27/DoomRPG-RE/issues/500).

## Scope and evidence

Tested code SHA: `98931c38d2cdc4677c3bf5fe4e74ad0aa4160a78`. Exact compared main: `68428bf44fc93aea62e35dc6dd283117d5322de4`. The user supplied `platformio-device-monitor-261215-001035.log`, 1531191 raw bytes, 12199 split lines, SHA256 `6006c2df692c313d8d32d12068636a7154231c3c90112e6a360a6bbeef3ffcde`. Physical ESP32-D0WD-V3 classic CYD, 240 MHz, 4 MiB flash, zero PSRAM, alternate-panel Inverted runner. Single POWERON_RESET; exact boot SHA/profile; two FULL selections 255. No additional reboot, panic, watchdog fault or unsafe park observed.

| Physical measure | FULL 1 | FULL 2 |
| --- | ---: | ---: |
| Registered cases passed | 122/122 | 122/122 |
| Fail / skip / unsafe | 0/0/0 | 0/0/0 |
| Sum of case durations (ms) | 884733 | 861986 |
| Sampled heap minimum (B) | 46876 | 46832 |
| Sampled largest-block minimum (B) | 36852 | 36852 |
| Stack HWM minimum (B) | 1516 | 1516 |
| CLEAN memory=1 | 122 | 122 |
| Exact case heap handbacks | 118 | 122 |
| End-case heap (B) | 112052 | 112052 |
| W1 records | 593 | 588 |

Initial heap 112760 B. Four cold first-run handback deltas: save_isolation/1 -200 B; load_ui_rgb/1 -444 B; audio_native/1 -28 B; audio_pdm/1 -36 B. Total -708 B, within the historical per-case 512 B and cumulative 1024 B guards; all second-run handbacks exact. No claim about unmeasured transient minima. All 244 case durations within registered deadlines. Two complete ordered registries of 122 cases, one immutable boot registry of 32 suites, matching the exact P7 manifest. 1181 W1 records validated structurally against the 104-format schema (100 distinct IDs observed; unused 1028, 1031, 1032, 1033). The second FULL has one fewer variable monster-shot witness and no four cold-audio witnesses. Twenty save isolation slot tests; real V12/V11 diagnostic checkpoint reload and secret-line monster restore repeated, namespace CYDTEST, removed=1 userIO=0, exact player/drop witnesses. No positive eraseBytes/writeBytes or userIO observed. LOAD UI: 16 cases, seven W1 RGB/region/lease records per case. Inventory/HUB/Arsenal/Level Up completion witnesses present. The firmware itself reports all 244 PASS.

Verification method: direct independent Python inspection of the full uploaded capture using the exact registry metadata and W1 field schemas fetched from the tested repository, ordered cases, reason=0, deadlines, memory guards, scope-specific storage/UI records and run summaries. The exact repository `cyd_test_report.py` was retrieved/read through GitHub but could not be transferred into the log execution sandbox; **its complete semantic parser was not executed**. Do not equate the independent inspection with a successful invocation of that CLI. Reproduce the full official semantic check on a checkout containing the tested code:

```sh
python ESP32/scripts/cyd_test_report.py platformio-device-monitor-261215-001035.log --sha 98931c38d2cdc4677c3bf5fe4e74ad0aa4160a78 --profile inverted --min-full 2 --manifest ESP32/test/cyd_test_p7_baseline.json
```

## CI and linked footprint

Tested SHA: [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/49408875416), [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/49408885886), [linked audit](https://github.com/Kharn27/DoomRPG-RE/actions/runs/49408875658) all SUCCESS (11/11 jobs). P7h5c-b R2 passed the exact historical oracle (2646 outcomes, 300 refusals, 24 transient controls, 10 compiled negative mutants). P7h5d host-only fault matrix: 256 admissions, 64 cleanup outcomes, 8 compiled negative mutants, exact source inverse; both CI jobs passed. P7h5d shares only diagnostic slot-10 acquisition and removal, preserving independent marker isolation and all gameplay/selector guards. No SAVE consolidation cross-merge.

| Runner profile | Main BIN B | Candidate BIN B | Saved B | Partition remaining B | Static RAM delta B |
| --- | ---: | ---: | ---: | ---: | ---: |
| Classic | 1506896 | 1494576 | 12320 | 12752 | 0 |
| Inverted | 1506912 | 1494608 | 12304 | 12720 | 0 |

Partition 1507328 B. Normal production Classic BIN 1443200 B, Inverted 1443216 B, both unchanged against main; production static RAM 99716 B unchanged, runner 102524 B unchanged (net +2808 B). Comparison artifact 16816072610: errors=[], production allocated section layouts identical, only verified SHA identity change in .flash.rodata. P7h5d saves a further 272 B per profile over R2. Identified witness strings 20226 -> 10285 B (9941 B reduction), not an additive BIN estimate. 104 W1 formats retained. No PAK, asset, partition or user-save format change in the tested consolidation.

## P7h6 map of linked executors

From linked-executors.tsv in candidate audit artifacts 16817251652 (Classic) and 16815134777 (Inverted), largest actual diagnostic symbols: script dialog 3276 B, PDM core0 worker 2845 B, pickup blink 2711 B, LOAD UI 1668 B, mission secret 1180 B, live 1165 B, script preview 1081 B, LCD 997 B, native audio 978 B, mission crate 960 B. These are symbol sizes, not directly additive possible BIN savings; leave larger redesign for a future scoped milestone if needed. Target 10 KiB exceeded; stretch 20–30 KiB not reached. Both runner panel profiles built and audited; only Inverted physically exercised in this capture. Registered regression only, no unregistered gameplay/optical/audio-acoustic/full-save-parity claim.

Only Markdown changes following the tested SHA. User explicitly authorized merge if physical results acceptable. Direct physical evidence and CI pass; formal CLI reproducibility limitation above retained, not silently waived or claimed.
