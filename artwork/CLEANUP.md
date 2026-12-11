# Artwork cleanup P1 — scoped repository hygiene

Base: `84fc7db07c0c208f7815ff682bd62716e8d69339`. Removed 108 files (3654374 bytes of tracked file contents), only under artwork/. No history rewrite, no SD deployment, no production or test source changes. The exact originals remain in the base commit.

| Removed family | Files | Bytes | Reason |
|---|---:|---:|---|
| artwork/end_mission/rgb565le/ | 51 | 300752 | Retired alternate export, canonical PNG/RGB565 inputs preserved |
| artwork/end_mission/rgb565_spans/ | 29 | 165286 | Retired alternate export, canonical PNG/RGB565 inputs preserved |
| artwork/load_save/bmp24/ | 20 | 675800 | Retired alternate export, canonical PNG/RGB565 inputs preserved |
| artwork/loading/ | 8 | 2512536 | Regenerable PNG output of build_assets.py |

Reviewed current build_engine.py, UI asset milestone P5/P6, esp32-cyd workflow, relevant generators (load/save ROM and overlays, loading, Arsenal, Level Up, end mission, death export), font and UI tests and per-family readmes. The end mission export/oracle consumes png_320x240, preview_empty_320x240 and SD BMPs, not the retired span/raw files. Load/save ROM consumes base_p3 and overlays_p3 RGB565; historical layout fields are retained for provenance (including identical SD layout). Loading script writes removed PNGs from reference.png, runtime host fixture reads the 160 RGB565 + manifest. Preserve high-resolution masters, all canonical SD data including build/runner inputs, visual oracle previews, status/system packs, optional 320 RGB565, and historical comparison assets still checked by CI. No claim of whole-repository dead-asset proof; code search returned no matches even for known references and was not treated as proof. Local clone unavailable; CI required. No local build or hardware result. Next P2 audit SD aliases, old menu modes, optional packages and source dependencies before removal.
