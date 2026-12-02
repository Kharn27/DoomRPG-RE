# UAC graphical backgrounds — offline SD export

Both original editable asset inventories remain in `artwork/end_mission` (29 BMPs)
and `artwork/player_death` (31 BMPs). The static backgrounds are now also
available in `sdroot/doomrpg/img`:

| File | Bytes | SHA256 |
| --- | ---: | --- |
| end_mission_background.rgb565 | 153600 | db3de98c5fa91f80165ddffade0de94e51feedefdafb80601e66b379db9091c7 |
| player_death_background.rgb565 | 153600 | beaf184d5c3b7bd930a04d93a2d8707126c4a4bd72e7be609b239e01cf8c649d |

Format: 320x240 physical pixels, top-left origin, row-major, little-endian
RGB565, 640 bytes/row, no header or padding. Dynamic text is not baked in.
The end-mission export matches the exact SHA256 of the hardware-validated P2
app-flash background. The player-death export matches its canonical artwork
manifest and existing precomposed binary. No new artistic generation.

From the repository root, using Python 3 (stdlib only):

    python ESP32/scripts/export_uac_sd_backgrounds.py
    python ESP32/scripts/export_uac_sd_backgrounds.py --write

The exporter uses the existing end-mission build-time compositor and validates
the death BMP inventory, SHA256, header, alpha, bounds and exactly-once pixel
coverage. After an intentional death artwork change, regenerate its canonical
pack first; the SD exporter checks the canonical binary and manifest rather
than silently accepting a stale master.

## Runtime integration boundary

This commit only adds SD-ready assets and an offline exporter; production
still presents end-mission from app flash. No firmware behavior, PAK, partition
table, test runner or existing asset source has been changed. No claim of
SD latency or real-CYD validation. The next milestone should benchmark the
SD route first for end-mission using the existing pixel/text oracle, 8-line
(5120-byte) scratch, closed-file ownership, audio refill and fallback.
Remove the app-flash background only after the SD implementation passes
hardware and CI, not as part of this asset-only commit. Integrate death
report snapshot and input separately, preserving existing semantics.
