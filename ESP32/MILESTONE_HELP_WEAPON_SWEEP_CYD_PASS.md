# HELP-WEAPON-SWEEP — physical visual PASS

- PR #436, branch `agent/esp32-help-weapon-sweep-p1`.
- Base main `8b35d7b7e14e041c0227014b030912ca502c4b83`; contextual firmware `3c90d35e53916a1b868cd84b542aa33c3fc18b48` (Serial does not embed SHA).
- User on 6 December 2026: « C'est impeccable.. Bon j'ai pas les musiques sur le main menu mais .. t'as du rebaser ».
- Serial `platformio-device-monitor-261206-020626.log`, 27585 bytes, 314 LF, SHA256 `e109eabd95e859cbff2ade1bdc2bf7163d74d136b4f747b6a5f8e88be131731e`.

## Evidence and scope

- Normal classic CYD, POWERON_RESET, no PSRAM, 160x120 framebuffer, PAK 241 entries, boot flash hit without erase/write.
- HELP 119 lines, 7 visible, maxScroll112; 12 PAGE-NEXT through scroll84, including WEAPON SELECT scroll77 (12/17). True Entrance preview CRC623f34e4, 480 lines, 144 columns, cache19584 bytes.
- WEAPON-PREVIEW ready=1, 144x60 cache17280 bytes, packClosed=1, world=no, playerMutation=no. HUBWGRID 12/12 slots, 9 icons ready and 3 familiar icons missing (pre-existing, out of scope).
- Visual acceptance of sweep; 320ms nominal time calculation, 12 slots and complete 2px borders implemented in painter with existing cadence. No independent frame-by-frame measurements or timestamps in Serial.
- X on scroll84 returned to MENU_MAIN, MAINBACK READY elapsed377ms, frame92344142 equals initial menu FNV. Sampled heap8 in HELP 66308/65372 B, largest38900 B; after back heap8 72224 B, largest40948 B. No panic/WDT/reboot observed.
- No backward navigation/re-entry, START/gameplay, audio playback, or all 17 pages in capture. Not an exhaustive acceptance.

## Audio observation

Sound ON, route M_DM2TTL.wav, expected WAV-IMA-ADPCM-mono-22050. Both `/doomrpg/music/opl/M_DM2TTL.wav` and `/M_DM2TTL.wav` absent; SILENT reason=missing_file. No change to music owner or paths in #436. Separate unmerged PDM PR #508. Do not mix audio changes into HELP.

## CI and release

Candidate push [47590962767](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47590962767) and PR [47590966597](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47590966597) in progress at review. Require final combined CI green; no local compile claimed. Documentation-only follow-up; no firmware edits, no main merge without user authorization.
