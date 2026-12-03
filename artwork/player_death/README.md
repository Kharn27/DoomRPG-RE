# Player death UI V2 — legibility and SD packaging

Editable source: `source.png` (clean physical 320x240, fixed English labels). `reference_v2.png` is the approved art reference. `preview_runtime_example.png` illustrates dynamic values only. The 31 canonical BMP V4 tiles live in `bmp/` for the independent offline composition oracle, not on the runtime SD. Derived per-tile PNG, 4x PNG and RGB565 copies are no longer tracked. The only death-screen file required on SD is `/doomrpg/img/player_death_background.rgb565` (153600 bytes).

Regenerate after editing source.png: `python artwork/player_death/tools/build_assets.py`. Verify with the same command plus `--verify`, then `python ESP32/scripts/export_uac_sd_backgrounds.py`. The source and SD RGB565 are byte-identical; firmware build generates CRC32 for each strip. A changed background requires firmware rebuild. The P3b four-button footer is painted into the existing strip at runtime, so no additional artwork or SD file is needed. Entrance retains the original three graphic buttons and hitboxes.

V2 RGB565 SHA256: a3ad14c30071b80d57a421835927357729b1197d656ae762137a1a0b8c595013.
