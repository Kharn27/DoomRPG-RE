# UAC graphical backgrounds — offline SD export

Both original editable asset inventories remain in `artwork/end_mission` (29 BMPs)
and `artwork/player_death` (31 BMPs). The static backgrounds are now also
available in `sdroot/doomrpg/img`:

| File | Bytes | SHA256 |
| --- | ---: | --- |
| end_mission_background.rgb565 | 153600 | db3de98c5fa91f80165ddffade0de94e51feedefdafb80601e66b379db9091c7 |
| player_death_background.rgb565 | 153600 | a3ad14c30071b80d57a421835927357729b1197d656ae762137a1a0b8c595013 |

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

P2/P3 use the two SD RGB565 files through the shared bounded strip reader; firmware contains only CRC tables, not complete backgrounds. Death canonical BMP sources are now under `artwork/player_death/bmp` and must not be copied to SD. End-mission BMP inventory is still retained for the existing independent host compositor. The V2 death background bytes are unchanged by this relocation. See [`ESP32/MILESTONE_UAC_SD_P3B_PENDING_CYD.md`](../ESP32/reference/ui-and-artwork.md#record-66c736688115ad8e) for hardware scope and pending all-map integration.
