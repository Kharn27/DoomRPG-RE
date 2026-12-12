# SPRITE-REMASTER P2c — physical CYD visual/runtime PASS, CI runner pending

## Qualification

- Date: 2026-12-12. Physical classic ESP32-2432S028R, ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM.
- Tested embedded SHA: `3c96d7c27049685b9c075efdf779a47f08c41ff6`, normal alternate-panel environment `esp-cyd-inverted`.
- Serial evidence: `platformio-device-monitor-261212-030854.log` (user-supplied; 15,480 split lines). User reports “impec!” after the ready-to-copy PAK correction.
- The P1b artwork README/manifest describe historical offline authoring; P2c is the runtime qualification.
- Boot PAK: 242 entries, index FNV `f3354d5d`, payload FNV `8c750b5b`, payload 2,457,573 B, full PAK 2,462,437 B. Flash CRC PASS and BOOT-HIT, no erase/write at this boot.

## Raster witnesses

All 12 explicit SPRITEVARIANT RASTER records have logical=17, positive rasterized pixels and rngConsumed=0.

| Log line | Sprite | Weapon | Alt | Anim | Alive | Variant | Pixels |
|---:|---:|---:|---:|---:|---:|---|---:|
| 1354 | 241 | 3 | 1 | 2 | 0 | shotgun_guy | 213 |
| 1426 | 243 | 2 | 0 | 0 | 1 | original | 82 |
| 1442 | 243 | 2 | 0 | 1 | 1 | original | 170 |
| 1513 | 243 | 2 | 0 | 3 | 1 | original | 194 |
| 1529 | 243 | 2 | 0 | 6 | 1 | original | 181 |
| 1560 | 243 | 2 | 0 | 4 | 0 | original | 445 |
| 1571 | 243 | 2 | 0 | 2 | 0 | original | 240 |
| 3156 | 82 | 3 | 1 | 3 | 1 | shotgun_guy | 90 |
| 3222 | 82 | 3 | 1 | 0 | 1 | shotgun_guy | 83 |
| 3367 | 82 | 3 | 1 | 6 | 1 | shotgun_guy | 189 |
| 3399 | 82 | 3 | 1 | 4 | 0 | shotgun_guy | 187 |
| 3499 | 84 | 3 | 1 | 5 | 1 | shotgun_guy | 1472 |

Entrance: loaded dead shotgun zombie and live original pistol zombie. Sector 1 (/level01.bsp): shotgun variant idle, movement, pain, death and attack raster witnesses. Variant animation 5 uses the same authored PNG as animation 1 (manifest alias); animation 1 itself has no explicit shotgun raster witness in this log. Animation 5 coincides with MONSTERATKVIS ARM sprite 84, presented=1, rngExact=yes, immutableSprite=yes. Pain/death witnesses for sprite 82 accompany its combat rolls. Six distinct authored poses represented; no separate optical judgement per pose. No additional monster logical IDs or BSP rewrite needed for this distinction.

## Session observations

13 ENGINESESSION READY records across five map IDs (1, 2, 3, 4, 9); 13 RESIDENTRESET empty=1 records; 26 explicit shapeData=0x0/mediaTexels=0x0 pairs. No panic/assert/watchdog marker found. Last uptime 27,817,761 ms, heap8=87,452 B, largest8=55,284 B; extended idle is not equivalent to extended active gameplay. These are observational checks, not a complete regression or heap-delta proof. No physical test-runner qualification claimed.

## CI / release gate

Tested SHA push workflow [48912850071](https://github.com/Kharn27/DoomRPG-RE/actions/runs/48912850071): overall FAILURE; inventory/Arsenal audit and GC-SCRIPT P3 original PAK witness extraction jobs SUCCESS.
PlatformIO job 150432370292:
- esp-cyd-inverted SUCCESS, RAM 99,716 / 327,680 B, flash 1,427,749 / 1,507,328 B (79,579 B free).
- esp32-cyd SUCCESS, RAM 99,716 B, flash 1,427,733 B (79,595 B free).
- esp32-cyd-test-runner FAILED size check, 1,508,569 / 1,507,328 B, over by 1,241 B. Inverted runner not qualified by this run.

The normal runtime/visual milestone is PASS, but the branch is **not merge-ready** until the opt-in runner flash overflow is fixed and CI revalidated without removing coverage. Keep the approved artwork and ready-to-copy `sdroot/DoomRPG-ESP32.pak` intact. Preserve original fixture. Do not expand remaster scope until the CI gate is resolved. No merge authorized. This qualification commit is documentation only; no local build claimed.

## P2d/P2e — runner-only image-size correction (CI pending)

P2d `f92d95df4259b23566ca2e7c7d2603faa08fe548` removed temporary RA2B/FIREVIS normal-play telemetry from both runner profiles only. Push [48962747449](https://github.com/Kharn27/DoomRPG-RE/actions/runs/48962747449) passed all four PlatformIO builds, including normal/inverted runners at 1,507,225 / 1,507,257 B reported flash (1,344 B recovered in normal runner vs P2c). Actual normal runner boot image 1,507,584 B exceeds 1,507,328 B by 256 B; strict image gate still FAIL, inverted image size not reported by that run. Normal production reported sizes unchanged.

P2e additionally compiles out six exact blocks of optional normal-play sprite raster/transient Serial instrumentation in the runner only (variant witness declaration/call, transient pixel-before sample and three transient reports). No change to sprite payload selection, frame/pose, transient raster or counters, failure paths, gameplay, assets, PAK, partitions, registered cases, deadlines, assertions or structured CYDTEST report. Original/normal/trace/host code retains the instrumentation; historical source inverse removes only the six guard pairs, then applies the unchanged P2b inverse. Actual image-size gates remain mandatory for both runners. No local Xtensa build or fresh physical test claimed. Prior production CYD evidence retained for its tested SHA. P7 consolidation stays separate (#538). No merge yet.
