# LOADING-UI P1 — industrial SD art (pending CYD)

Branch: `agent/esp32-loading-ui`; base main `54b9a05d6e71df8826cf6f5669539c637aa2fb37`, artwork commit `f72318cb24ac5de46e4ba2b4f1a91706e44dbff8`. No changes to the supplied binary assets.

Keep c.bmp and existing ENTERING/map label, stage scaling and music route. Read frame once into the existing 160x120 FB (320 B stack row); validate the CRC of both files. A temporary 2000 B internal heap strip survives only until loading teardown. LCD retains the dark suffix and whole frame; progress copies/presents the opaque lit prefix only, never reads SD or relies on shared FB retention. Monotonic clamping remains unchanged. Missing/unavailable/invalid art or heap guard -> existing software path; partial read/CRC failure restores wallpaper before any LCD present. If even wallpaper recovery fails, existing loading failure path applies. Caller-owned PAK is not closed.

## CYD gate
Copy both files from sdroot/doomrpg/img/ onto SD. Build the production esp-cyd-inverted or esp32-cyd profile for the physical panel. Test START/LOAD and at least one mission transition; verify correct map label, fixed art/c.bmp and all 21 cells at READY. Logs: LOADART ACTIVE rows=120 bytes=40400 scratch=320 retained=2000; TRANSITIONLOAD BEGIN font=asset; FRAME region varies up to 100x10 with assetReads=0; original READY/release/music handoff and heap guards. Separately remove one asset and verify clean software fallback. No additional framebuffer, no PSRAM, no gameplay/audio changes. CI/real CYD acceptance pending.


## P1 CYD evidence — 5 December 2026

Capture `platformio-device-monitor-261205-090303.log` SHA256 `e88d002fb17d97bf73f5a8fc0cf3515efe9a0349f4f38dddfdfa1aca751f389f`, 311770 bytes. Contextual firmware `5decc118e108932f725130721f8ed0947eb5dd5b` (Serial does not identify commit). PR CI run 47364498517 SUCCESS. One boot, six art lifetimes (Sector 1 twice, Entrance twice, Junction twice), six READY 100 / RELEASE / visible session handoffs, 34 region updates, all assetReads=0 and final 100x10 FNV 37ffac11. Every art read rows=120 bytes=40400 scratch=320 retained=2000, observed heap delta 2016 B each; six HEADROOM_OK, minimum sampled ALIVE heap8 51108 B. Missing music files, SFX-only, no musical playback claim. No observed reboot or abort. User accepts art but requests larger dynamic text. No missing-asset fallback hardware witness or all-map proof. Log ends in gameplay, not menu exit.

## P2 candidate — text only, pending CYD

ENTERING at y42 scale2, target y55 scale2 when width <=106 logical pixels, otherwise y58 scale1. Real mini-font width and layout helper exercised by added host fixture, CI pending. Same artwork, bar, allocation, SD ownership and gameplay. New LOADART TEXT logs scales and target width. Retest short labels and JUNCTION RUINS (or other >13 character label); fallback art missing still pending. No merge authorization.

## P2 CYD / P3 candidate

Capture platformio-device-monitor-261205-091751.log: two completed loading lifetimes (Entrance checkpoint, Entrance -> Junction fresh transition), both targetScale=2 targetWidth=62, READY 100 FNV 37ffac11, RELEASE and visible gameplay, HEADROOM_OK. User requests the HELP font instead of mini-font. P3 uses read-only sampling of the process-owned a.bmp atlas, HELP's 9x12 cells/7px advance and 3-band theme stops 1/4/7 for ENTERING; neutral white/gray for destination. JUNCTION RUINS fits (100 logical pixels). Existing mini fallback for invalid/unavailable atlas or oversized text. No SD/progress/asset changes, no new buffer or clip/modulation mutation. Pending CI and CYD visual acceptance.
