# PERF-UI P1 — CYD RGB565 PASS; performance objective pending

Issue #511, draft #512. Main 54b9a05d6e71df8826cf6f5669539c637aa2fb37. Exact tested runner SHA bb32d4573c4f109f54e1a47f940854dc9a52907e; production same contextual head, no boot SHA in production capture. PR CI 47506128344 SUCCESS. No merge authorization.

## Evidence (5 December 2026)
- platformio-device-monitor-261205-105700.log, 16463 bytes, SHA256 e4c3aff1f866e89eafcacebf964169c09d1c406d44f2559ac2049689f60b5428. One inverted boot, 8/8 load_ui_rgb PASS, 32/32 RGB565 band comparison reports including both scratch paths and bright/dim pulses; zero FAIL/SKIP/UNSAFE. First case -444 B heap; remaining 7 exact handbacks. Final heap113076 largest73716 stack5036. No user save I/O; no optical proof.
- platformio-device-monitor-261205-110102.log, 221688 bytes, SHA256 13e4e55bbe8ce3aa3e57bb13cb1cc7cf69c234ee0c56efc05b0b173f51413a35. One production inverted boot; 24 MAIN LOAD, 13 SYS LOAD, 9 SYS SAVE draws and 29 pulses, all PASS, no fallback, BATCH scratch8080 throughout; sampled draw heap min43020 B, stack HWM min1852. Two clean SYSEXIT MENU-READY checkpoint unchanged/saveWrite=no. Native 38400 B framebuffer, PSRAM 0, NULL invariants. Legacy title/intro/game music files missing; SFX-only fallback, no PDM admission or acoustic proof. Two final SFX-only streams 716271/548598 frames, zero underruns/recoveries. Sound flag ON does not establish music playback.

| Page | Old reads | New reads | All-owner n | P1 median ms |
| --- | ---: | ---: | ---: | ---: |
| 1 | 190 | 53 | 13 | 511.712 |
| 2 | 162 | 49 | 19 | 500.925 |
| 3 | 162 | 49 | 11 | 500.374 |
| 4 | 102 | 40 | 3 | 464.167 |

Full draws median/p95/max 501.744/512.540/521.375 ms (nearest rank); SD423.781 median, 85.008% cumulative; open190.377, read231.634, seek0.534, close1.090, CRC24.890, compose10.908, LCD34.905, audio0.222 ms. Pulses median/p95/max120.080/120.992/121.042 ms, open89.886, read18.296, SD109.741 ms, CRC2.062 ms. MAIN/SYS LOAD/SYS SAVE metadata medians77.376/53.012/78.296ms. SYS LOAD page counts 1/5/6/1, medians 520.220/501.267/500.689/464.167 ms. Metadata and presentUs not additive with draw total; no end-to-end touch-to-photon. Historical P7a SOUND OFF was different checkpoint/backend/order and is not matched A/B. 2x target not achieved; CRC and read-count improvement proven, storage still dominates. No persistent pixel cache or art change.

## Audio integration (user request)
Pinned audio P7b 59819ececed50b38a02a1de3d8f795786b40b697 (production cooperative PDM, resident worker runner-only). Separate branch agent/esp32-perf-ui-p1-audio-test, replay d8bc31788678c575fbc3bd0814361e810197dc11, exact UI renderer blob from tested P1, registry union, existing P7a metadata and host timing stub retained. Diff vs audio parent exactly esp_load_save_ui.cpp and cyd_test_registry.cpp. Audio branch and main untouched. Never merge integration into main or audio; keep #512 independent. Do not copy sdroot saves/config from audio branch. Use existing PCM SD card. Test runner LOAD UI RGB and production same pages with real SOUND ON/OFF. CI/hardware on combined candidate pending.

## Next
P1b targets measured open latency, especially pulses; investigate explicitly owned read-only handles or alternative immutable asset backing, bounded lifetime and cleanup before modal exit/restore/save/fallback, max open file count, heap, future shared SD arbitration. Keep every CRC, no weakening of validation or user save I/O. Only then consider bounded preview cache/region redraw. No local firmware build claimed.
