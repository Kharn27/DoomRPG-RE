# LOADING-UI P1 — industrial SD art (pending CYD)

Branch: `agent/esp32-loading-ui`; base main `54b9a05d6e71df8826cf6f5669539c637aa2fb37`, artwork commit `f72318cb24ac5de46e4ba2b4f1a91706e44dbff8`. No changes to the supplied binary assets.

Keep c.bmp and existing ENTERING/map label, stage scaling and music route. Read frame once into the existing 160x120 FB (320 B stack row); validate the CRC of both files. A temporary 2000 B internal heap strip survives only until loading teardown. LCD retains the dark suffix and whole frame; progress copies/presents the opaque lit prefix only, never reads SD or relies on shared FB retention. Monotonic clamping remains unchanged. Missing/unavailable/invalid art or heap guard -> existing software path; partial read/CRC failure restores wallpaper before any LCD present. If even wallpaper recovery fails, existing loading failure path applies. Caller-owned PAK is not closed.

## CYD gate
Copy both files from sdroot/doomrpg/img/ onto SD. Build the production esp-cyd-inverted or esp32-cyd profile for the physical panel. Test START/LOAD and at least one mission transition; verify correct map label, fixed art/c.bmp and all 21 cells at READY. Logs: LOADART ACTIVE rows=120 bytes=40400 scratch=320 retained=2000; TRANSITIONLOAD BEGIN font=asset; FRAME region varies up to 100x10 with assetReads=0; original READY/release/music handoff and heap guards. Separately remove one asset and verify clean software fallback. No additional framebuffer, no PSRAM, no gameplay/audio changes. CI/real CYD acceptance pending.
