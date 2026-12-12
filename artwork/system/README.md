# SYSTEM HD P3 — artwork contract (awaiting master)

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Trois icônes du pack SYSTEM : SAVE, LOAD, EXIT (56 × 32 chacune)**

<img src="previews/icons.png" width="336" alt="icons.png">

[icons.png](previews/icons.png)

Les 24 strips du [pack JSON](pack.json) ont été décodés et leurs CRC RGB565 vérifiés. Les plaques, textes et états de sélection sont dessinés par le firmware ; ce n'est pas une capture du menu complet. Le master original n'est pas présent dans le dépôt.

---

## Documentation technique et historique

Base verified main: `12391896552e7b6da4ef8b7147f511be0e801e70` (merged PR #534). No firmware change in this milestone preparation.

## Post-merge P2c physical witness

User log platformio-device-monitor-261210-092227.log, firmware c16e9d28ca3071766e22c0c17aedf1e017548b6b, esp-cyd-inverted. Inventory full 104040/103962 us, pulse 20866 us. STATUS 95477/95580 us, FNV a5d7b517, 13644 B ROM, 5120 B scratch freed. Procedural SYSTEM 73582/73615 us, FNV 3baf4cf8, 3200 B scratch freed. All draws heap8 48792->48792, art SD reads zero. Player d17395e1 exact, no turn, HUD and bottom exact on close; live M_STALKS PDM stream overflow/DMA/shortWrite/SD miss/reserve empty all zero. Main-menu LOAD V11 slot06 exercised. No HUB SAVE/LOAD/EXIT transaction or targeted runner in this capture; scoped normal presentation/navigation PASS only. See PR #534 post-merge comment.

## Artwork

Use the approved inventory/status master as strict shared shell reference, 1280x960 master, target 320x240. Do not duplicate shell in firmware. Body physical y40..189 inclusive; three existing half-open hit rectangles x20..300, y48..88 /96..136 /144..184. Three gunmetal horizontal action plates, icons left (save medium, restore arrow, exit door), blank central flat caption fields wide enough for runtime labels, restrained red exit motif. Tabs and BACK reused pixel-identically; right footer inert, no extra action. No extra title, info strip, new button, baked status text, shadow or perspective. Reserve two lines in exit plate for runtime warning. Keep large bold icons, limited colors and flat dark surfaces.

## Native integration after source arrives

Existing EspHubHd_systemRect and EspHubHdSystemView / save owner remain authoritative. Dynamic captions SAVE, SAVE?, SAVED, FAILED; LOAD, LOAD?, NO SAVE, FAILED; EXIT TO MENU, EXIT TO MENU?, EXIT FAILED; UNSAVED CHANGES LOST. Keep colors and confirmation semantics, existing slot picker, no additional world mutation. Use shared existing shell and bounded band compositor; prefer reusable plate with three small independently indexed icons, INDEX4+LZ4 or procedural fallback; measure candidate size and both normal and runner ELF, not nominal image size. Last qualified runner margin only 7936 B; do not assume entire margin available. No SD artwork, extra resident framebuffer or new permanent RAM. Keep logical fallback. Target no scratch growth over existing 3200 B if feasible. No changes to SAVE format, gameplay, audio, PAK, or other HD pages. Existing host compositor and touch oracles + targeted INVENTORY UI/ARSENAL UI runner; test normal inverted live navigation, disabled/confirmation states, safe SAVE to disposable slot, LOAD and confirmed EXIT without implicit save, audio and heap. No physical or CI qualification claimed for P3 until evidence received.

## P3 candidate integration

Source supplied in chat: 1448x1086 PNG SHA256 15a9bacd48902e0a88c0907e359adb4ad4d8c11101338d5c6daeee5023747830. Crop rectangles in normalized 1408x1056 coordinates: (130,215,421,389), (126,431,423,615), (118,651,439,838); scale to source dimensions, resize to 56x32 Lanczos, Pillow MEDIANCUT 16 colors no dithering. Frozen pack.json contains 24 independent 56x4 high-nibble-first strips, three RGB565 palettes, 2665 payload bytes; 3145 B including descriptors/palettes. Each strip independently decoded and expanded CRC32 verified before upload. Static checked-in header mirrors frozen pack; no runtime source PNG or SD dependency. Shared procedural chamfered plates, three original icons, dynamic owner captions, small theme selection marker. Footer right flattened to a passive dark panel; exact BACK and tabs retained. Heap scratch unchanged 3200 B, additional bounded 448 B stack strip. Host assertions extended for icons, dynamic labels, themes, footer; CI and normal CYD tests still required. No SAVE transaction or touch geometry changes.

## P3a — CYD witness and final visual polish candidate

Log 261210-114921, firmware 2be33807962ec3632e36a917ed61f65daa9a5fff, esp-cyd-inverted: 9/9 SYSTEM full draws 85550..85884 us, exact heap per draw (50356 or 54732 B), 3145 B art, SD reads zero. SAVE selector opened once; LOAD twice; cancellation returned to SYSTEM; EXIT armed then switched to LOAD. Two HUB closes (SYSTEM/INVENTORY), player b07a0d0f exact, HUD bottom exact, no turn. PDM music live transport errors zero. No actual SAVE write, HUB load commit or confirmed EXIT in this capture. Both P3 workflows 48514735822/48514744689 SUCCESS. P3a adds beveled metallic rails and gold/red hazard dividers, theme underline for selected system action. No new ROM artwork. BACK feedback decodes only existing 10 footer bands, writes 13072 B, frees same 3200 B scratch, holds 200 ms after successful presentation with cooperative audio pump and 5 ms task yields. No delay on fallback, internal item/weapon/save close, slot selector or logical notebook. Host checks 3 pages x 3 themes, pixel isolation and allocation refusal. Timing, optical result and final CI pending.

## P3b — masked BACK illumination and SYSTEM polish

User visual feedback on P3a: tint across whole BACK touch rectangle looked like a green rectangular outline. The approved INVENTORY source was re-inspected (1280x960 master, blob e24e807c17c07a6e895ef0114fb5e9500423581f). Keep every pixel outside the inner chamfered face x13..148 / y204..225 identical to idle art; chamfer 4 px and feather 4 steps inside, never recolor external bevel/frame. Original arrow and glyph silhouettes preserved; dark metal softly tinted, bright ink more strongly tinted by current theme. Same 13072 B regional transfer, scratch and 200 ms post-presentation hold. No changes to timing/dispatch, save owner or other pages. SYSTEM: brighter warm/red rails, restrained depth shading and tiny steel fasteners on procedural action plates only, identical 3145 B art. Host oracle now independently asserts exact exterior pixels, changed inner metal and glyph pixels on all three pages/themes, allocation refusal retained. P3a double CI SUCCESS; P3b CI and physical visual acceptance pending.
