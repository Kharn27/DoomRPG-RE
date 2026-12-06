# CREDITS-SCROLL P1 — CYD PASS (P1f final)

## Exact tested candidate and CI

- Firmware: `59004d80eb0c389303cdd2410c6e943fdf12b63a`, clean, esp-cyd-inverted, classic ESP32-D0WD-V3, 240MHz, PSRAM=0.
- Base main: `85ae0ac16c2f86da479253cb07af3ddd53525d6a`; PR #516.
- Physical log: platformio-device-monitor-261206-184630.log, two POWERON_RESET boots, user acceptance « J'adore :) On va pouvoir fusionner ».
- [Push CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47680997703) and [PR CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47681003550): SUCCESS on tested head.
- Development history: [P1–P1f](MILESTONE_CREDITS_SCROLL_P1_PENDING_CYD.md).

## Repeatability

| Metric | Boot 1 | Boot 2 |
|---|---:|---:|
| Physical page offsets | 0/240/480/720 | 0/240/480/720 |
| Page timestamps ms | 1116/6159/11199/16238 | 1116/6159/11199/16235 |
| Frames per move | 45/45/46 | 45/45/45 |
| Total frames | 137 | 136 |
| Pixel bytes SD | 614400 | 614400 |
| SD reads | 167 | 165 |
| Hold prefetch bytes | 28800 | 28800 |
| SD time during draws us | 863202 | 863633 |
| LCD time us | 4683942 | 4649803 |
| Worst frame us (includes initial load) | 299043 | 299056 |
| Heap8 before/during/after | 133044/23784/132572 | 133044/23784/132572 |
| EXEC before/after | 163428/163428 | 163428/163428 |
| Owned image blocks after | 0 | 0 |
| Core0 submitted PCM frames | 406560 | 406560 |
| Reserve bytes | 3840 | 3840 |
| Audio errors: overflow/dmaErrors/shortWrites/sdWaitMiss/reserveEmpty/clipped | 0/0/0/0/0/0 | 0/0/0/0/0/0 |

Cache admission: 17 x 9600B, 255 rows, 5 EXEC blocks, 15 lookahead rows, 3 borrowed blocks and 1 borrowed DRAM staging strip. No direct SD/LCD access to EXEC storage. Audio first, image second; if full cache cannot coexist, stop worker and retry silent cache. No new flags. After timer completion worker JOINED, file CLOSED, gate OFF, all image blocks released, engine startup largest8=86004. Heap8 residual 472B in both runs; cause not isolated, no claim of exact byte-heap restoration or proven leak. Main menu FNV 92344142, title prestart ready=1, title END_ONCE, idle heap8=72420 largest8=32756 stable through uptime 2227807ms on second boot. Menu track separately reports overflow=1 and gapsOverReserve=1, maxPumpGapMs=393; not present on credits Core0 track. No proof whether menu event is a regression. Follow up in audio polish if necessary.

## Validation scope

Accepted visual/audio normal boot twice. Silent P1e validated earlier; P1d admission failure exercised original g.bmp fallback. P1f final log does not exercise touch skip, SOUND OFF, missing/corrupt source, gameplay launch, or physical CYD Test Runner. Host/CI fixture and runner compilation are not a physical runner PASS. The seven WAV assets added by user commit ddb1017 remain included but are not individually validated or routed by this milestone. Original fallback remains intact, no ZIP dependency. User authorized merge. Post-test commit docs only.
