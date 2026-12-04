# LOAD-SAVE-UI P3a — CYD PASS in exercised scope

PR [#509](https://github.com/Kharn27/DoomRPG-RE/pull/509), [P3a evidence](MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md). Contextual tested head `bf3421556b4d7ecd531d284dbf3cf7fbb48fd6c6` (Serial has no firmware SHA), main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. User accepts graphics and authorizes merge. One inverted-profile boot, 22/22 full draws (13 MAIN LOAD, 5 SYS SAVE, 4 SYS LOAD), 8/8 pulses, all four pages, no graphics fallback. Slot10 Entrance V11 5604 B atomic SAVE, elapsed29050ms complete=1; two exact HUD/player restores, selector BACK to MAIN and SYS, clean exit without additional write. Scratch5760 B, sampled min heap8 41572 B. Missing music files, SFX-only 968426 frames zero underruns/recoveries. No actual LOAD in final capture (P2 slot10 restore evidence retained). V10/V11 duration replaces duplicate map name in right panel; no image changes after P3. P3a CI 47243536764 failed frozen HELP history include relocation, exact inverse fix `256d7aea7319677dbba3e995571e90a88f79077f` test-only; final CI pending. No claim of musical streaming or exhaustive save compatibility validation.


## Evidence

- Serial: `platformio-device-monitor-261204-024051.log`, 1183 lines, one boot, PSRAM 0, logical framebuffer 38400 B, alternate-panel inversion off.
- MAIN LOAD: lines 194–241, all ten slots displayed, slots 1–9 armed independently without restoring; four pages and MAINRECOVER back at line 260.
- SYS SAVE: lines 1007–1042, four pages and double tap slot10. LEVELPROGRESS elapsedMs=29050 moves=16 complete=1 suffixBytes=16. Atomic temp+backup+rename V11, 5604 B, recordCRC=21f177fd, playerFNV=414270ae. HUD exact and no turn.
- SYS LOAD: lines 1065–1101, four pages, BACK to SYS then HUB close with exact HUD/player. No confirmed restore in this capture; see P2 evidence in MILESTONE_LOAD_SAVE_UI_P3_PENDING_CYD.md.
- 22 full draws 325002..369634us; 8 pulses 85298..86802us (6 or 7 bands, 44 overlay row reads). All file=NONE scratch=FREE; scratch5760, minimum draw heap8=41572, minimum draw largest8=28660. Main selector restores exact heap; first SYS draw may release shared font/cache ownership (positive net heap), no persistent scratch.
- Missing title/intro/gameplay music files: SFX-only ring FINAL 968426 frames, zero underruns/recoveries, 8 accepted SFX, no rejects or audible drops; not music playback proof.
- Final SYSEXIT MENU-READY resident=empty saveWrite=no checkpoint=unchanged.
- Visual acceptance is the user's report, not optical readback. Duration text not printed by renderer in Serial; the saved suffix is confirmed, exact visual content is user acceptance.

## Final implementation

Three rows / four pages, shared physical renderer, double tap, no dedicated action button. V10/V11 progress suffix read from same candidate at offset kRecordBytesV9, 16 bytes, structural check only; complete duration HH:MM:SS, partial +, unavailable --:--:--. Real restore still validates whole record. P3 assets unchanged: /doomrpg/img/load_save/base_p3.rgb565 and overlays_p3.rgb565. No new framebuffer, no save ABI changes.

P3a CI failure was an exact-source historical fixture mismatch from moving the save UI header before use. The test-only inverse restores the previously green P3 source byte-for-byte; frozen blob expectations unchanged. Final CI must pass before merge. No firmware or asset changes after tested head.
