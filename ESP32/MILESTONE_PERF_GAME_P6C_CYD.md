# PERF-GAME P6c — CYD regression PASS / campaign stopping point

Serial capture `platformio-device-monitor-261129-105641.log`, SHA256 `cb61728cd8868c7668ccf3944be54427c6c1042855ca593113d2caf7b996b42c`, contextual candidate `3f2a543925f4ce88f746317d35877488d00fe5f7` (Serial lacks Git SHA), CI push 46190206503 and PR 46190211564 SUCCESS. Last ALIVE 381103ms. Sector1 slot05 (1056,736 angle0), slot09 (1888,928 angle192), fresh Entrance; 3 resident READY with NULL shapeData/mediaTexels; 2 SYSEXIT MENU-READY checkpoint unchanged, no SAVE. Boot flash CRC PASS, 3 all-map HIT with erase/write zero. 48 COMPLETE records (7 empty), 237 delivered; 132 continuation PLAN/COMMIT exact counts, 27 AI14NOMOVE commits fallback=none (not fallback attack evidence); one MONSTERRETAL COMMIT nonlethal. Existing subtype10 special-ai-unowned remains fail closed. Zero spatial/trace mismatches in periodic counters. 16 COMBAT-INPUT-BLOCK lines. Last mass periodic 24 turns/153 delivered, wall max1965637us, 12 combatBlocked, inputBusy0; pre cohort last max2937750us (includes pause/attack). No new input policy. ALIVE heap8 min47064. Audio audits per track 26+21+3=50 SFX, no drops/rejects, zero underruns/recovery, max publication gap476ms, 6 cumulative handoff discards (not audible drop). No panic/reset observed.

RA2B 48 samples globally, all Sector1, 43 physical (presentUs>1000). Median world16354, sprite11466, HUD4753, LCD40172, total83874us, separate marginal medians, not additive. P6b physical medians 16258/20042/1373/39209/87983us. Distribution is not a paired benchmark.

Matched both raw logs by map,x,y,angle,full FNV,world FNV,walls,wallPixels,planes,sprites,glows; only physical presentation samples. Five distinct keys (6 P6b samples,5 P6c; median per key). All map2 angle0.

| x,y | full | world | P6b worldUs | P6c worldUs |
|---|---|---|---:|---:|
|1184,672|bc31e258|80b6eaf6|15942|15898|
|1184,736|50609920|2b66e2ce|15375|15270|
|1248,672|b8aa9ba2|c9e89e4e|14692|14537|
|1312,672|5b1bf46d|9ec872d7|14795|14827|
|1312,672|ecc68fad|d95169e2|27644|27702|

Eight less-strict world-only scene keys (24/22 samples); cache/phase and sample populations differ. No measured material causal speedup. P6c depthColumns constant integer recurrence exact host oracle 59363 spans and historical SDL-F24 guards; no allocation or new skip authority.

Last periodic P2 renders304 continuations128 skipped32 unknown0 (periodic, not final totals); P4g equalFNV 144/304, observed equalFrameUs10479912, equalPresentUs5931925 (not realized savings). P5c dueMismatch25/66 strictLate3 strictConfirmed8, no firstSkipped. Keep conservative existing continuation optimization; no broad first-goal expansion. Stop P6 micro-optimization campaign, recommend merging after integration CI; no authorization to merge main in this turn. Keep #447 deterministic replay/paired benchmark, #454/#455 conservative skip/budget, #459 core ownership measurement, #460 input policy separate. #458 exact renderer work implemented without causal speedup claim. #456/#457 previously closed not_planned. Independent gameplay/audio issues remain separate. No further standalone flash requested for documentation.

