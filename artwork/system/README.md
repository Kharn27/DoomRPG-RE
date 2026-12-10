# SYSTEM HD P3 — artwork contract (awaiting master)

Base verified main: `12391896552e7b6da4ef8b7147f511be0e801e70` (merged PR #534). No firmware change in this milestone preparation.

## Post-merge P2c physical witness

User log platformio-device-monitor-261210-092227.log, firmware c16e9d28ca3071766e22c0c17aedf1e017548b6b, esp-cyd-inverted. Inventory full 104040/103962 us, pulse 20866 us. STATUS 95477/95580 us, FNV a5d7b517, 13644 B ROM, 5120 B scratch freed. Procedural SYSTEM 73582/73615 us, FNV 3baf4cf8, 3200 B scratch freed. All draws heap8 48792->48792, art SD reads zero. Player d17395e1 exact, no turn, HUD and bottom exact on close; live M_STALKS PDM stream overflow/DMA/shortWrite/SD miss/reserve empty all zero. Main-menu LOAD V11 slot06 exercised. No HUB SAVE/LOAD/EXIT transaction or targeted runner in this capture; scoped normal presentation/navigation PASS only. See PR #534 post-merge comment.

## Artwork

Use the approved inventory/status master as strict shared shell reference, 1280x960 master, target 320x240. Do not duplicate shell in firmware. Body physical y40..189 inclusive; three existing half-open hit rectangles x20..300, y48..88 /96..136 /144..184. Three gunmetal horizontal action plates, icons left (save medium, restore arrow, exit door), blank central flat caption fields wide enough for runtime labels, restrained red exit motif. Tabs and BACK reused pixel-identically; right footer inert, no extra action. No extra title, info strip, new button, baked status text, shadow or perspective. Reserve two lines in exit plate for runtime warning. Keep large bold icons, limited colors and flat dark surfaces.

## Native integration after source arrives

Existing EspHubHd_systemRect and EspHubHdSystemView / save owner remain authoritative. Dynamic captions SAVE, SAVE?, SAVED, FAILED; LOAD, LOAD?, NO SAVE, FAILED; EXIT TO MENU, EXIT TO MENU?, EXIT FAILED; UNSAVED CHANGES LOST. Keep colors and confirmation semantics, existing slot picker, no additional world mutation. Use shared existing shell and bounded band compositor; prefer reusable plate with three small independently indexed icons, INDEX4+LZ4 or procedural fallback; measure candidate size and both normal and runner ELF, not nominal image size. Last qualified runner margin only 7936 B; do not assume entire margin available. No SD artwork, extra resident framebuffer or new permanent RAM. Keep logical fallback. Target no scratch growth over existing 3200 B if feasible. No changes to SAVE format, gameplay, audio, PAK, or other HD pages. Existing host compositor and touch oracles + targeted INVENTORY UI/ARSENAL UI runner; test normal inverted live navigation, disabled/confirmation states, safe SAVE to disposable slot, LOAD and confirmed EXIT without implicit save, audio and heap. No physical or CI qualification claimed for P3 until evidence received.
