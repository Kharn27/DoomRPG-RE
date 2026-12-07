# CREDITS-AUDIO P6 — scoped physical CYD PASS

- PR [#520](https://github.com/Kharn27/DoomRPG-RE/pull/520); branch `agent/esp32-credits-audio-polish-p1`; tested code `fa65f08cf4c7a939cbc1ec21f99508dd267c3b30`.
- Main base `06d5562b6c83f400306922c38246d75869efb771`. Normal hardware environment `esp-cyd-inverted`; classic ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM.
- Serial capture `platformio-device-monitor-261207-160929.log`, 126887 bytes, SHA256 `809f8c16c68e2a0c066c4d08123560a1f5e4af3d6d0c532cd1f740cd56fa933a`. User listening report: clean, except music stops during loading and starts again in Entrance.

## Material observations

| Scenario | Evidence |
| --- | --- |
| Cold credits -> title | full four pages, fade 2/2 and zeros 4/4, PDM PARK then REUSE, title ready in 72 ms |
| Natural title EOF -> START | 408576 source frames, 410880 submitted, loops=0, PARK; reader closed, worker joined; later START active=0, intro REUSE and ready in 72 ms |
| EXIT -> HELP -> BACK -> START during title | clean resident teardown, menu ready, HELP flash preview and back; title drain 2/2 + 4/4, PARK, REUSE and intro ready in 69 ms |
| Intro lifetime | both resident resets retain unpinned worker; first frame FNV c2918c77; both final Continues dispose transient assets |
| Entrance twice | MAPRT 14095 B / c3882516; flash HIT, no erase/write; load presentation lifetimes 1399/1669 ms; M_STALKS prestart ready before first visible world, 127/128 ms |

Six completed Core0 tracks (credits, two titles, two intros, first Entrance) total 1,203,360 submitted frames; each final reports overflow=0, dmaErrors=0, shortWrites=0, sdWaitMiss=0, reserveEmpty=0. Second Entrance still live at capture end; not a completed final witness. Credits gain 350%, title/intro/gameplay 250% as logged. Music limiter activity is not a DMA error. Three PDM PARK and three REUSE, no intervening detach during those specific handoffs.

## RAM / boundaries

Both Entrance loads: LAZY_POST 65536 B, HEADROOM_OK, before audio 67552 B, after audio startup 49640 B. Alive in first/second Entrance 48828/49084 B. shapeData/mediaTexels=NULL; map ownership native. Credits scratch freed; title and intro reserve 7680 B, Entrance reserve 3840 B. No new heap floor relaxation.

## Known limitation (not a P6 regression)

INTRO_EXIT_BEFORE_MAP explicitly joins worker, closes WAV and releases PDM output; idle DAC midpoint resumes. L0 defers target music throughout loading for exclusive SD/BSP ownership; L1 opens M_STALKS at READY. This explains the user's remaining audible silence. A parked silent driver alone would not maintain music. The 1399/1669 ms loading screen lifetimes are not exact silence durations. Continuous loading music would need a separate bounded SD arbitration and RAM qualification across cache HIT/MISS, fresh START, LOAD and map changes. Do not silently relax the existing loading contract.

## Qualification limits

P6 PASS limited to the two observed title-to-intro paths and cold credits, with SOUND ON. HELP after EXIT functionally exercised; no independent acoustic HELP measurement. No physical SOUND OFF, early credits skip, confirmed LOAD, flash MISS, runner or full game regression in this log. Push/PR CI for tested code were still in progress at review (runs 47849518078 / 47849538547); recheck before merge. No firmware changes in this evidence commit; no new merge authorization inferred.
