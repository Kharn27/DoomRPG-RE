# Player death UI V2 — legibility

Source: reference_v2.png (approved revised mock), source.png (clean 320×240 production composite, fixed labels in English). Dynamic fields are blank. Existing 31 asset IDs, field coordinates and physical half-open touch rectangles unchanged. The decorative scene is now 308×37 instead of 308×54; the panel area starts at y=93 instead of y=106.

`python artwork/player_death/tools/build_assets.py --verify` verifies the canonical assets. To regenerate after editing source.png, run the same command without --verify, then copy artwork/player_death/background_320x240.rgb565 to sdroot/doomrpg/img/player_death_background.rgb565. Both source and SD files must be synchronized; the firmware build generates the strip CRC table from the new RGB565 background. Do not copy only to SD with an older firmware: the reader will reject the changed CRC.

Preview values are illustrative; runtime remains unchanged. No ESP32 code changes, build or CYD validation performed in this asset package.

Validated offline: 31 BMP V4, exact coverage 76800 pixels, canonical/SD RGB565 identical, 30 strips of 5120 bytes.

RGB565 SHA256: a3ad14c30071b80d57a421835927357729b1197d656ae762137a1a0b8c595013
