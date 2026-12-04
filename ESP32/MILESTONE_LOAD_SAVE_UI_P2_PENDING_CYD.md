# LOAD-SAVE-UI P2 — pending CYD

P1 logs 234219/235131: real 30/30 draw, page and slot10 checkpoint restore; user requests same GUI in SYS SAVE/LOAD, no action button, two taps, neutral initial state and pulse. P2 reuses existing base and overlay binaries without SD change, expands nav on strip, replaces unused preview with truthful slot metadata; authentic screenshots and duration deferred. Existing SYS select owns all commits; first tap arms, second confirms. Partial pulse uses only intersecting strips, 500ms cadence; no world render or save mutation. Classic fallback remains. CI/hardware pending.

P2a: 5760-byte scratch (5120 band + 640 scanline), CRC checked per original row, pulse writes only 185x35 = 12950 bytes to LCD; 500ms clock uses the same absolute tick as millis. Existing SD files unchanged. Pulse is not a full-screen presentation. SAVE overwrite prompt explicitly shown for occupied slots.
