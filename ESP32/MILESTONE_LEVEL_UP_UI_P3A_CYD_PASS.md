# LEVEL-UP-UI P3a — normal CYD visual/audio PASS

Historical implementation and P2a comparison: [P3/P3a design](MILESTONE_LEVEL_UP_UI_P3_PENDING_CYD.md).

## Exact evidence

- Serial: platformio-device-monitor-261207-101709.log, 169836 bytes, 1205 Python splitlines, SHA256 31137e37689d4796c831242c27bf59d4ffa56af924c739deb7f73e78d243d416.
- Firmware: 497bf17d3d74f79f0d0832edaaab67231f9703e2; env esp-cyd-inverted, one POWERON_RESET. Main base 7c53bc73f881f3c606e3b211c21d53e15886c5b2. User: "Impecable plus de miciro coupure.. Juste quand j'ai chargé la premiere fois il du recopier les ressources du pak sur la flash... bizarre ... mais bon ..."
- Initial slot04 V11 Entrance load, monster sight sprite322 guard start64460 due64810 check64946 presented65043 held=0; attack completes. Second load slot01 V12, Entrance, pos800,544 angle128, playerFNV 0ee16ca9, runtimeFNV c3882516, no backup recovery.

## Expected one-time partition migration (lines 54, 299–340, 768–775)

App starts 0x10000 unchanged, grows to 0x170000; raw PAK starts 0x180000 (old 0x150000), capacity 2555904. Old header not found at new address: BOOT-MISS and REUSE MISS header-invalid. All 241 entries / 13 maps fit, no exclusion. Source PAK 2457398 B, payload 2452554 B, metadata 12288 B. SD pre-erase CRC and flash CRC both PASS; erase 2465792 B, write 2457438 B, verified 2457374 B, indexFNV 3a51cc4d, payloadFNV 4eb90778, buildUs 34002229, prepareUs 34188495, headroom 90112 B. Second load REUSE HIT, verified same bytes, eraseBytes=0 writeBytes=0 buildUs=0 prepareUs=491116. Migration is expected after a full partition-table upload; no repeated rebuild in this session. A subsequent cold-boot reuse with unchanged partition table was not captured. Do not erase full flash. SD layout and saves unchanged.

## Physical modal (lines 1154–1205)

Shotgun kill seq15 sprite4, +7 XP, level 2->3 once; gains HP+5 ARM+3 DEF+2 STR+2 AGI+2 ACC+1; health restored. DRAW PASS source=app-flash reason=none 30/30 bands 11/11 health rows, physicalFNV 936899a1, logical FNV d83cb741, scratch5120 rowScratch0, heap8 48848->48084->53220 largest8 36852->36852, file NONE scratch FREE. Font release affects heap snapshot; do not infer a 4372-byte permanent RAM optimization. Steady modal heap8 48856 largest8 32756. Total 88613 us, flash20172 crc21736 compose8229 lcd35888 audio2223, 30 audio pumps, zero asset SD opens/reads and resident art RAM. Exactly two RETAIN requests (hit expiry / death settle), zero physical writes or asset reads. Native monster turn skipped while active, no timer. CONTINUE logical82,108 accepted, HUD HP39/39 ARM11/26, full world redraw, no turn advance, owner released. No outside touch rejection in log; host rectangle fixture is not physical negative test. No fallback/multi-level/capped gain on hardware in this capture.

P2a sum 412246+409552+403368=1225166 us, P3a 88613 us; cumulative physical renderer reduction 92.77%, 13.83x; single draw improvement relative to P2a first draw 4.65x. Different XP rolls/FNV are not a pixel parity proof. User confirms disappearance of acoustic microcuts; Core0 second gameplay session stream through closure submitted1104000 txEvents2300, overflow0 dmaErrors0 shortWrites0 sdWaitMiss0 reserveEmpty0 clipped0 maxGapUs29438 stackHwm2016. Music limiting remains distinct from clipping. Separate cooperative main menu counters overflow2 shortWrites1 are not claimed fixed by this milestone.

## CI / scope

Push 47787634526 and PR 47787643589: both jobs completed success at review. Build CRC byte parity and actual PAK capacity pass; SDL-F18 historical hash oracle passes. Inverted normal 1389141/1507328 B flash (118187 free), 99644/327680 B static RAM; normal esp32-cyd 1389125 B flash; inverted runner 1467373/1507328 B (39955 free), 102348/327680 B static RAM; runner normal 1467357 B. Host tests and CI builds are not physical runner results. Targeted LEVEL UP UI and FULL REGRESSION on CYD not captured; outside-button tap not witnessed. Normal visual/audio/positive close accepted, no code changes post-test. Keep PR draft until reviewer accepts outstanding physical coverage; no merge authorization.
