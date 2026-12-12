# INVENTORY HD P1a/P1b — artwork and host ROM candidates

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Master approuvé 1280 × 960**

<img src="source.png" width="500" alt="source.png">

[source.png](source.png) · 2020.3 Ko

Le master est la source de compilation ; l'affichage final comporte des éléments dynamiques. Aucun PNG statique du ROM final n'est suivi dans ce dossier au snapshot de référence.

---

## Documentation technique et historique

Branch agent/esp32-inventory-hd-p1, PR #534. Main base `99a568280d4d27a62377d366e735809f063dc9fe`.

The user-pushed `source.png` is the already recomposed 1280×960 master (2,020,287 B; blob `e24e807c17c07a6e895ef0114fb5e9500423581f`; SHA256 `5b36fe0ba281570cb3bb401f4fb087b056567758b3e7b6f4af197789843b9d47`). It is byte-identical to the chat-generated master, not the original 1448×1086 artwork. Do not crop it a second time. compose.py also accepts the exact historical original if separately supplied.

From repository root, with Pillow:

```sh
python artwork/inventory/compose.py
python artwork/inventory/rom_audit.py
```

Generated (host only): master, 320×240 preview, half-open layout JSON, two candidate ROM headers, RGB565 previews and ROM audit JSON. The audit uses the repository's existing deterministic P4 LZ4 and P6 exact hybrid encoder; an independent host block decoder verifies all 48 five-row bands per candidate. The exact candidate must reconstruct every RGB565 byte; INDEX8 uses a global 256-entry quantized palette and is intentionally lossy relative to RGB565. Candidate CRCs describe the actual reconstructed pixels. The headers are deliberately not included in the firmware yet. No source artwork is overwritten.

Fixed slots: five consumables (subtypes 25–29, 0–99 each), Notebook always available, four passive key bits Green/Yellow/Blue/Red. Weapons remain Arsenal; credits remain Status. No pagination or information strip. USE/READ, quantity, selection and ownership states remain runtime work. Keep existing gameplay transaction: HUB slots 0–2 only; Berserker and Dog Collar remain deferred. Keys must never select or consume a turn.

Next P1c: inspect candidate previews, choose actual budget based on current normal AND runner ELF headroom; design band-local grayscale/quantity/focus overlays (no duplicate full-screen art), dynamic USE/READ and disabled states. Reuse shared bounded decoder and audio pump, logical fallback, no extra permanent HD framebuffer or artwork SD IO if flash permits. Existing tab and notebook routes, save format and gameplay ownership unchanged. Test actual production decoder CRCs, fixed slot/empty/max counts, all key masks, touch edges, BACK, and audio continuity. No physical CYD PASS or merge readiness claimed.

## P1c — integration and common-shell contract (physical validation pending)

Arsenal uses the measured global INDEX8 base with twelve exact detail blocks (84969 B, reconstructed base CRC 516f9420); original source CRCs remain the generator's input witness. Inventory embeds only the 72097 B INDEX8 pack with 48 independent five-row bands and the existing shared RGB565 decoder. One temporary 3200 B scratch; full base on entry, old/new card plus USE region on selection, selected card only on a 500 ms pulse. No separate player owner. All item/key state is a read-only live snapshot. Empty/deferred items refuse USE; Notebook maps to the existing reader; valid consumable USE maps to the existing compact logical projection and unchanged transaction. Keys are inert. Logical fallback and existing runner's historical logical HUB remain available. No SD artwork, PAK or SAVE change.

The 3 top tabs and two footer buttons are a fixed 320x240 half-open geometry contract. STATUS and SYSTEM retain their prior logical screens/routes in P1c; their future HD versions must reuse the exact same top/footer artwork/positions and theme accents. Audit existing LEVEL UP plaque/font/gauge assets and reuse them or procedural primitives; do not embed a second full-screen artwork by default. Notebook reader stays logical in P1c. All three themes and regional/pulse composition have a host LCD-double oracle; physical color/audio, live input/transactions, memory and timing still need real CYD qualification. Run INVENTORY UI 4 cases and ARSENAL UI 4 cases in the existing inverted runner; no FULL or hardware PASS claimed.

## P2 — shared in-game shell, STATUS and SYSTEM HD (candidate)

P1c hardware witness: normal inverted SHA ed4d3d2f8019b41770f468d28141ea4bc58f3806, log 261210-001820. Two full inventory draws; full ~102 ms, pulse ~20–21 ms, 3200 B scratch recovered (54568 -> 54568), observed Notebook, tab navigation, exact HUD/player close, confirmed EXIT no save, audio Core0 counters zero overflow/DMA/short write/SD miss/reserve empty. Arsenal and actual consumable transaction not exercised in this capture; no complete P1c qualification claimed.

P2 shares the existing Inventory top/footer ROM bands, identical tab and BACK hitboxes, selected theme accent, inactive tabs dimmed. STATUS uses actual LEVEL UP INDEX8 artwork blocks 10..21 (rows 80..175) with live player numbers, HP/armor gauges, XP, level, credits and passive keys. No level-up event, no duplicate image/palette, one temporary 5120 B scratch. SYSTEM paints three procedural steel plates inside same shell (SAVE/LOAD/EXIT TO MENU); exact captions/colors/confirmation come from existing save owner. The right footer is disabled/blank in STATUS/SYSTEM. Existing slot selectors, two-touch confirmation for exit, save/load transactions, fallback and world restoration unchanged. P2 initially performs full redraws on page changes and system actions; no new SD artwork or full-screen buffer. Hardware visual alignment/quality, real SAVE/LOAD/EXIT, timing and audio pending.

The existing INVENTORY UI runner grows from four to six targeted cases: two additional dry STATUS/SYSTEM cases exercise shared tabs/footer, inert footer action, system rows, extreme live values, exit confirmation display and scratch release. No separate suite or runner infrastructure. P2 suppresses the intermediate logical SYSTEM placeholder when entering from an HD page; the public save owner always paints the final system page or the logical fallback.

Artwork inspection confirmed the baked MAX HP/MAX ARM labels. Current HP/armor ratios and gauges therefore live in the header panel alongside level/XP; the six actual LEVEL UP cards show maximum HP, maximum armor and DEF/STR/AGI/ACC. Empty level-up delta sockets are replaced by adjacent dark interior pixels from the same decoded row. No simulated stat gain. The strict host warning about enum/unsigned scratch selection is corrected with an explicit cast.

P2 adds a second compile of the existing SYS touch fixture with native HD enabled, preserving the original logical RC14 oracle and its eleven mutants. The actual SAVE touch wrapper is exercised for every HD touch coordinate, all nine cursor/target combinations, navigation refusal and slot-selector priority. The final raw classify fallthrough remains a single callsite, preserving RC14 source ownership.

P2a visual adjustment: the active top tab preserves the original INDEX8 artwork pixel-for-pixel, without the theme-colored rectangular outline (including green). Inactive tabs retain dimming; item focus, SYSTEM card confirmation and gameplay semantics unchanged. The production compositor host oracle additionally checks all active-tab pixels against decoded immutable source bands for all three themes.


## P2b — dedicated STATUS artwork, footer keys (candidate)
User-provided 1448x1086 RGBA artwork SHA256 e04e0aa16a18699977bab6d3a739f9d81e6716767b0ac95a273b1b9ed1b03405. Recompose only 320x150 body and four 34x20 footer sprites; reuse exact existing inventory tabs/BACK and steel footer, no full-screen duplicate. Credits panel widened using three slices. Body dark texture selectively flattened for compression; one 16-color body palette and independent 16-color palettes for each key. Frozen authoring pack artwork/status/pack.json SHA256 c8ab25a23cebb5458d975baef76f88c23ddf00bf3d74895a58d7bb6a10e0befd, 15425 B payload, 544 B descriptors, 160 B palettes = 16129 B. Python independently verifies all 34 decoded CRCs and geometry. C++ expands nibble indices in-place after shared bounded LZ4 decoder and CRC-verifies each block. One 5120 B temporary scratch, 3200 B band and 1360 B key sprite, no additional resident buffer. Runtime values and gauges from player state, compact ratio digits, all six real characteristics, passive grey/colored keys. No change to touch routing or transactions. CI and real CYD required; runner margin at parent 22667 B, not claimed for P2b. Original LEVEL UP untouched.
## P2c — common illuminated tabs and four STATUS cards (candidate)
The P2b artwork is retained byte-exact. All three top tabs now share the original illuminated INVENTORY plate; only the original label glyph pixels in the inset can change between selected theme accent and muted steel. No added rectangular border and no whole-tab dimming. Selection is stable, independent of the existing 500 ms inventory-item focus pulse. The generator verifies the original frozen STATUS pack, then repacks only rows 80..169 into a 2x2 grid of DEFENSE/STRENGTH/AGILITY/ACCURACY, with wider empty numeric fields. Existing icons and raster labels are not scaled. HP/max HP and armor/max ARM remain visible in the untouched upper ratios with XP/HEALTH/ARMOR gauges; credits and footer keys are unchanged. Reconstructed CRC checks, same 34 blocks and bounded scratch, asset cap no larger than P2b 16129 B. Host oracle enforces unchanged lit tab backgrounds, only selected label ink differences for all three themes, four independent param2 fields and existing touch/key invariants. Hardware and complete CI pending.
