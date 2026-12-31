# LEVEL UP artwork P1

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Fond RGB565 source P1 (avant recomposition et quantification ROM P4)**

<img src="gallery/base_p1.png" width="320" alt="base_p1.png">

[base_p1.png](gallery/base_p1.png)

### Éléments PNG originaux

| Image | Image | Image |
| :---: | :---: | :---: |
| <img src="accuracy.png" width="160" alt="accuracy.png"><br>[accuracy.png](accuracy.png)<br>77.7 Ko · PNG | <img src="agility.png" width="160" alt="agility.png"><br>[agility.png](agility.png)<br>76.6 Ko · PNG | <img src="continue.png" width="160" alt="continue.png"><br>[continue.png](continue.png)<br>114.3 Ko · PNG |
| <img src="defense.png" width="160" alt="defense.png"><br>[defense.png](defense.png)<br>78.4 Ko · PNG | <img src="health_panel.png" width="160" alt="health_panel.png"><br>[health_panel.png](health_panel.png)<br>124.7 Ko · PNG | <img src="level_panel.png" width="160" alt="level_panel.png"><br>[level_panel.png](level_panel.png)<br>199.7 Ko · PNG |
| <img src="max_arm.png" width="160" alt="max_arm.png"><br>[max_arm.png](max_arm.png)<br>79.9 Ko · PNG | <img src="max_hp.png" width="160" alt="max_hp.png"><br>[max_hp.png](max_hp.png)<br>77.2 Ko · PNG | <img src="portrait.png" width="160" alt="portrait.png"><br>[portrait.png](portrait.png)<br>160.5 Ko · PNG |
| <img src="stats_frame.png" width="160" alt="stats_frame.png"><br>[stats_frame.png](stats_frame.png)<br>852.4 Ko · PNG | <img src="strength.png" width="160" alt="strength.png"><br>[strength.png](strength.png)<br>78.4 Ko · PNG | <img src="subtitle.png" width="160" alt="subtitle.png"><br>[subtitle.png](subtitle.png)<br>99.7 Ko · PNG |
| <img src="title.png" width="160" alt="title.png"><br>[title.png](title.png)<br>224.5 Ko · PNG |   |   |

### Sources de compilation

| Fichier | Taille | Rôle |
|---|---:|---|
| [base_p1.rgb565](../../sdroot/doomrpg/img/base_p1.rgb565) | 153.6 Ko | Entrée du générateur ROM Level Up |
| [health_restored_p1.rgb565](../../sdroot/doomrpg/img/health_restored_p1.rgb565) | 2.8 Ko | Entrée du générateur ROM Level Up |

---

## Documentation technique et historique

User-selected concept, six static stat card labels/icons, title, portrait, CRT frame and CONTINUE. Original PNG crops are retained here. Runtime base and health restoration patch are in `sdroot/doomrpg/img/`. Base RGB565 LE 320x240 153600 bytes, overlay 127x11 2794 bytes at (96,179), top-down. Dynamic fields in `ESP32/src/esp_level_up_ui.c` (half-open rectangles). CRC32 base 9d133b7f, overlay eef0b64e. Native stat values are never baked into the base. Firmware P2 and CYD test protocol: [`ESP32/MILESTONE_LEVEL_UP_UI_P2A_PENDING_CYD.md`](../../ESP32/reference/ui-and-artwork.md#record-5adaa3cfafd53f8e).

P3: the same RGB565 sources are compiled into app flash by `ESP32/scripts/generate_level_up_rom.py`; the SD copies stay at the original flat paths, no runtime graphics SD dependency.
