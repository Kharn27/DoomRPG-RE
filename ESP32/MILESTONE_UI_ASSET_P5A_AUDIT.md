# UI-ASSET P5a — inventory at c759500e (8 December 2026)

PR #531 / issue #529. Main cb41cd963826117bfedead2eddfb2855624d9826, 10 ahead / 0 behind, mergeable Draft before P5. P4 physical scope and CI: [P4](MILESTONE_UI_ASSET_JPEG_P4_PENDING_CYD.md). App 1507328 B; normal inverted used 1304485/free 202843; runner used 1390373/free 116955. No local PlatformIO or hardware P5 claim.

## Actual ownership (not filenames or historical raw ROM generators)

| Asset / owner | Dimensions and source bytes | Current backing / linked artwork | Dynamic work / allocation |
|---|---|---|---|
| LEVEL UP / esp_level_up_ui_flash.cpp | 320x240 base 153600, health source 127x11 2794 recomposed 169x15 5070 | app INDEX8+LZ4 63738 incl palette/offset/CRC/health | 30x8 bands on entry; retained LCD, text/health unchanged, scratch5120 + palette512 stack; gameplay pump |
| MISSION COMPLETE / esp_end_mission_flash.cpp + esp_end_mission.c | 320x240 153600; 29 canonical V4 BMPs | SD RGB565, 120 B CRC only (not the old generate() raw ROM) | 30x8 bands, stats/CONTINUE composed, WAIT_STATS owner; scratch5120, intermission preview pump |
| YOU DIED / same owner | 320x240 153600 each, three/four-action variants | SD RGB565, 2x120 B CRC | same 5120 scratch; dynamic cause/stats/footer availability; death preview pump |
| LOAD and SAVE / esp_load_save_ui.cpp | shared 320x240 base_p3 153600 + overlays_p3 41520 | app RGB565 195120, CRC metadata additional | 30x8 full or dirty mask; pulse only focused row, no base read; overlay row strides 370/160; 8080 or 5760 scratch, no persistent artwork, audio pump |
| MAIN / OPTIONS / esp_uac_menu_preview.cpp | default 59x120 frame BMP 28442 + 55x20 generic BMP 4522; physical 320x240 composite | SD BMP V4, no baked full-screen ROM | cached source pixels 32720 B (28320+4400), menu-only; glyph cache, procedural metal/text, selected dark phase every 450ms; 1–2 plate regions, no SD during normal pulse |
| Legacy UAC 240 modes / same owner | 118x240 frame 113402, generic 110x40 17722; 8 state BMPs at each tier, each 4522/17722 | SD; not default path, no full-screen ROM | row batches; alpha mandatory; retain alternative modes until individually audited |
| HELP / ABOUT | logical text/painter, native menu/skin and indexed font | not an independent baked 320x240 screen | inspect font/skin and route individually; do not quantize procedural text |
| Arsenal / esp_native_gameplay_hub_weapon_grid.c | native logical grid and PAK icons on this SHA | no HD arsenal ROM on this branch | separate #528 P1c at 61f1a39d (not merged, not mergeable at audit), 69234 B ROM per historical issue; do not import |
| Loading / esp_loading_art.cpp | 160x120 38400, bar 100x10 2000 | SD RGB565; optional artwork/loading/optional_320 153600+6664 is not runtime | row CRC, logical framebuffer, transient bar 2000 B; optional HD not linked |
| Credits / esp_native_boot_credits.cpp | credits.bmp 614466 B, 4x320x240 RGB565 pages | SD | **excluded**; keep scroll/cache/music unchanged |

Legacy load_save base_320/frame (153600 each), overlays (37100), individual BMP/RGB565 pieces and preview are source/history, not additional linked images. LEVEL UP source is not the final recomposed or linked size. Death variants differ only in footer rectangle (existing host oracle: x16..303, y194..227); future common base + exact regional override, not two full copies. MAIN shares one generic plate across labels/states on default mode. No other baked HD owner identified from build_engine generators and source inventory; fonts, procedural panels, PAK sprites and optional art are not full-screen ROM. Exact per-symbol ELF attribution outside generated arrays remains a CI task.

## Prospective measurements on actual repository bytes

RGB565 unique words counted from fetched binary assets. Raw LZ4 payload sizes measured with a JS length-only port of P4 deterministic greedy encoder, independent 8-row blocks, raw passthrough. INDEX8+LZ4 column is a **screening estimate** using weighted median-cut RGB565 histogram, not Pillow P3 quantizer and not a production byte witness. Metadata estimated as 4-byte offsets + CRC per block, plus 512 palette per indexed asset. INDEX8 raw totals include palette and CRC/offset allowance for comparison. No optical or hardware result implied.

| Asset | Unique RGB565 | RGB565 raw | RGB565+LZ4 total | INDEX8 raw total | INDEX8+LZ4 estimate |
|---|---:|---:|---:|---:|---:|
| Mission | 4615 | 153600 | 104381 | 77556 | 56304 |
| Death three | 2880 | 153600 | 91466 | 77556 | 52676 |
| Death four | 2817 | 153600 | 89044 | 77556 | 51656 |
| LOAD/SAVE base | 1461 | 153600 | 53271 | 77556 | 32434 |
| LOAD/SAVE overlays (row blocks) | 682 | 41520 | 19535 | 22440 | 12958 |
| Loading logical frame | 781 | 38400 | 15224 | 19836 | 10030 |
| Loading logical bar | 399 | 2000 | 1933 | 1524 | 1524 |

LOAD/SAVE overlays measured at existing part boundaries 0/16280/32560/37040/41520 and row sizes 370/370/160/160. Prefer lossless base LZ4 and raw overlays initially: ~94791 B combined (before existing CRC accounting), ~100329 B saved against 195120; preserves existing bytewise oracle and pulse path. Full lossless row-block overlay option ~72806 B, but pulse latency must be measured independently. INDEX8 base might save further, requires visual approval. Mission estimated +56184 B over existing 120 B CRC, not flash saving. Death shared base later, no sum of two independent images as final design.

UAC source colors (ignoring alpha only for count): frame120 624, generic120 214, frame240 1196, generic240 396. Transparent/nonopaque pixels respectively 6098/290/22430/1013; RGB565 alone cannot preserve alpha, so no claimed prospective ROM savings until alpha plane and regional composition measured. Preserve pulse cadence and only affected plate(s). No forced full-screen decode. HELP and Arsenal prospective bytes not asserted; latter is a parallel draft.

P4 timings: MAIN 58ms / BUTTONS 12ms; LOAD 103258us / region 31465us (8/30). PERF-UI P1f medians LOAD full118396/region77845/pulse12541.5us; SAVE121872.5/70442/12135us. Historical P1f audio is cooperative, not current Core0 baseline. Existing P4 normal post-close samples no new transport faults; physical runner still pending.

## Revised scope — explicit user decision

Mission Complete and You Died already work on SD: leave them there, including both death variants, all compositors, audio and artwork. Credits BMP also excluded. P5b generic bounded primitives remain; next production consumer LOAD/SAVE static RGB565 base lossless LZ4 only, raw overlays preserve pulse. No quantization or visual change. P8 Arsenal after #528; menu/HELP separately audited, no automatic move from working SD. No merge authorization.

Additional source measurements: LEVEL UP source 4411 RGB565 colors, recomposed 4063, health source 294. Death variants share 25/30 identical bands, differences 24–28 only (not a migration plan). UAC nonbinary alpha: 143/75 levels frame/generic 120, 177/129 levels 240. HELP is logical procedural animated: c.bmp 192x128 4bpp 12406 B SD/PAK, k.bmp HUD, miniatures BSS 4096+17280 B; star cadence157ms, weapon sweep320ms. No full HD background to quantize.
