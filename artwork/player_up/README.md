# LEVEL UP artwork P1

User-selected concept, six static stat card labels/icons, title, portrait, CRT frame and CONTINUE. Original PNG crops are retained here. Runtime base and health restoration patch are in `sdroot/doomrpg/img/`. Base RGB565 LE 320x240 153600 bytes, overlay 127x11 2794 bytes at (96,179), top-down. Dynamic fields in `ESP32/src/esp_level_up_ui.c` (half-open rectangles). CRC32 base 9d133b7f, overlay eef0b64e. Native stat values are never baked into the base. Firmware P2 and CYD test protocol: `ESP32/MILESTONE_LEVEL_UP_UI_P2A_PENDING_CYD.md`.

P3: the same RGB565 sources are compiled into app flash by `ESP32/scripts/generate_level_up_rom.py`; the SD copies stay at the original flat paths, no runtime graphics SD dependency.
