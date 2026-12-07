# LEVEL-UP-UI P4b — intermediate stat font, pending CI/CYD

P4 912510d3d1140f9ecc3930ad6172ba0244f9a4c5: both push 47790642227 and PR 47790656282 CI success. User reports better legibility on CYD and asks for slightly smaller text; no new Serial trace supplied. Base main 7c53bc73f881f3c606e3b211c21d53e15886c5b2, same branch and PR #517.

Change only dynamic six stat values/gains: original 4x7 bitmaps sampled to 7x12 pixels, advance 9 instead of 10, centered in unchanged P4 rectangles. Height 14->12 (-14.3%), widest five-glyph old>new 48->43, gain 18->16 pixels. Header, labels, portrait, HEALTH RESTORED, CONTINUE art and touch rectangle unchanged. No asset rebuild recipe, CRC, partitions, audio, storage, state semantics or physical presentation changes. Existing 5120-byte band scratch and app-flash asset ownership unchanged. Fixture checks exactly 12 rows and two clear rows above/below each of the 12 value/gain fields, normal and capped samples, existing guard checks retained. No local firmware build or hardware result claimed for P4b.

Retest same normal esp-cyd-inverted save with music on, six values/gains legibility and fresh CONTINUE, ignored outside tap; one DRAW PASS, healthRows=15/15, zero graphic asset SD reads, RETAIN no LCD writes. Test Runner LEVEL UP UI and FULL REGRESSION still requested. No merge authorization.

## Final acceptance
See [P4b CYD PASS](MILESTONE_LEVEL_UP_UI_P4B_CYD_PASS.md). The user authorized merge on the tested normal firmware and green CI.
