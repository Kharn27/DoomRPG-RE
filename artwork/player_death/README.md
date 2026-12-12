# Player death UI V2 — legibility and SD packaging

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Fond SD actuel — trois actions**

<img src="gallery/background.png" width="320" alt="background.png">

[background.png](gallery/background.png)

**Fond SD actuel — quatre actions**

<img src="gallery/four_actions.png" width="320" alt="four_actions.png">

[four_actions.png](gallery/four_actions.png)

**Référence approuvée**

<img src="reference_v2.png" width="500" alt="reference_v2.png">

[reference_v2.png](reference_v2.png) · 2276.3 Ko

**Source éditable 320 × 240**

<img src="source.png" width="320" alt="source.png">

[source.png](source.png) · 125.3 Ko

**Exemple historique avec textes dynamiques**

<img src="preview_runtime_example.png" width="320" alt="preview_runtime_example.png">

[preview_runtime_example.png](preview_runtime_example.png) · 125.9 Ko

### 31 tuiles BMP de référence

Planches PNG dérivées des vrais BMP. Les numéros suivent la table ; les pixels transparents sont présentés sur damier. Les vignettes ne remplacent pas les originaux.

<img src="gallery/bmp_01.png" width="560" alt="bmp_01.png">

<img src="gallery/bmp_02.png" width="560" alt="bmp_02.png">

| N° | BMP original | Taille | Rôle |
|---:|---|---:|---|
| 01 | [player_death_button_load.bmp](bmp/player_death_button_load.bmp) | 11.5 Ko | Oracle de composition hors cible |
| 02 | [player_death_button_menu.bmp](bmp/player_death_button_menu.bmp) | 10.2 Ko | Oracle de composition hors cible |
| 03 | [player_death_button_restart.bmp](bmp/player_death_button_restart.bmp) | 15.2 Ko | Oracle de composition hors cible |
| 04 | [player_death_footer_left.bmp](bmp/player_death_footer_left.bmp) | 3.8 Ko | Oracle de composition hors cible |
| 05 | [player_death_footer_right.bmp](bmp/player_death_footer_right.bmp) | 3.4 Ko | Oracle de composition hors cible |
| 06 | [player_death_frame_bottom.bmp](bmp/player_death_frame_bottom.bmp) | 15.5 Ko | Oracle de composition hors cible |
| 07 | [player_death_frame_panels_center.bmp](bmp/player_death_frame_panels_center.bmp) | 1.7 Ko | Oracle de composition hors cible |
| 08 | [player_death_frame_panels_left.bmp](bmp/player_death_frame_panels_left.bmp) | 3.8 Ko | Oracle de composition hors cible |
| 09 | [player_death_frame_panels_right.bmp](bmp/player_death_frame_panels_right.bmp) | 3.4 Ko | Oracle de composition hors cible |
| 10 | [player_death_frame_scene_left.bmp](bmp/player_death_frame_scene_left.bmp) | 1.0 Ko | Oracle de composition hors cible |
| 11 | [player_death_frame_scene_right.bmp](bmp/player_death_frame_scene_right.bmp) | 1.0 Ko | Oracle de composition hors cible |
| 12 | [player_death_header_mars.bmp](bmp/player_death_header_mars.bmp) | 12.9 Ko | Oracle de composition hors cible |
| 13 | [player_death_header_uac.bmp](bmp/player_death_header_uac.bmp) | 13.4 Ko | Oracle de composition hors cible |
| 14 | [player_death_report_cause.bmp](bmp/player_death_report_cause.bmp) | 10.4 Ko | Oracle de composition hors cible |
| 15 | [player_death_report_header.bmp](bmp/player_death_report_header.bmp) | 19.7 Ko | Oracle de composition hors cible |
| 16 | [player_death_report_location.bmp](bmp/player_death_report_location.bmp) | 10.4 Ko | Oracle de composition hors cible |
| 17 | [player_death_report_time.bmp](bmp/player_death_report_time.bmp) | 16.6 Ko | Oracle de composition hors cible |
| 18 | [player_death_report_uac_seal.bmp](bmp/player_death_report_uac_seal.bmp) | 11.6 Ko | Oracle de composition hors cible |
| 19 | [player_death_scene_helmet_demon.bmp](bmp/player_death_scene_helmet_demon.bmp) | 45.7 Ko | Oracle de composition hors cible |
| 20 | [player_death_stats_bottom.bmp](bmp/player_death_stats_bottom.bmp) | 8.4 Ko | Oracle de composition hors cible |
| 21 | [player_death_stats_enemies_icon.bmp](bmp/player_death_stats_enemies_icon.bmp) | 1.4 Ko | Oracle de composition hors cible |
| 22 | [player_death_stats_enemies_row.bmp](bmp/player_death_stats_enemies_row.bmp) | 6.2 Ko | Oracle de composition hors cible |
| 23 | [player_death_stats_header.bmp](bmp/player_death_stats_header.bmp) | 15.2 Ko | Oracle de composition hors cible |
| 24 | [player_death_stats_items_icon.bmp](bmp/player_death_stats_items_icon.bmp) | 1.4 Ko | Oracle de composition hors cible |
| 25 | [player_death_stats_items_row.bmp](bmp/player_death_stats_items_row.bmp) | 6.2 Ko | Oracle de composition hors cible |
| 26 | [player_death_stats_secrets_icon.bmp](bmp/player_death_stats_secrets_icon.bmp) | 1.4 Ko | Oracle de composition hors cible |
| 27 | [player_death_stats_secrets_row.bmp](bmp/player_death_stats_secrets_row.bmp) | 6.2 Ko | Oracle de composition hors cible |
| 28 | [player_death_stats_xp_icon.bmp](bmp/player_death_stats_xp_icon.bmp) | 1.4 Ko | Oracle de composition hors cible |
| 29 | [player_death_stats_xp_row.bmp](bmp/player_death_stats_xp_row.bmp) | 6.2 Ko | Oracle de composition hors cible |
| 30 | [player_death_title_mort_du_joueur.bmp](bmp/player_death_title_mort_du_joueur.bmp) | 24.0 Ko | Oracle de composition hors cible |
| 31 | [player_death_warning_transmission.bmp](bmp/player_death_warning_transmission.bmp) | 21.9 Ko | Oracle de composition hors cible |

### Sources binaires

| Fichier | Taille | Rôle |
|---|---:|---|
| [background_320x240.rgb565](background_320x240.rgb565) | 153.6 Ko | Référence de l'oracle |
| [player_death_background.rgb565](../../sdroot/doomrpg/img/player_death_background.rgb565) | 153.6 Ko | Fond SD actif |
| [player_death_four_actions.rgb565](../../sdroot/doomrpg/img/player_death_four_actions.rgb565) | 153.6 Ko | Fond SD actif |

---

## Documentation technique et historique

Editable source: `source.png` (clean physical 320x240, fixed English labels). `reference_v2.png` is the approved art reference. `preview_runtime_example.png` illustrates dynamic values only. The 31 canonical BMP V4 tiles live in `bmp/` for the independent offline composition oracle, not on the runtime SD. Derived per-tile PNG, 4x PNG and RGB565 copies are no longer tracked. The only death-screen file required on SD is `/doomrpg/img/player_death_background.rgb565` (153600 bytes).

Regenerate after editing source.png: `python artwork/player_death/tools/build_assets.py`. Verify with the same command plus `--verify`, then `python ESP32/scripts/export_uac_sd_backgrounds.py`. The source and SD RGB565 are byte-identical; firmware build generates CRC32 for each strip. A changed background requires firmware rebuild. The P3b four-button footer is painted into the existing strip at runtime, so no additional artwork or SD file is needed. Entrance retains the original three graphic buttons and hitboxes.

V2 RGB565 SHA256: a3ad14c30071b80d57a421835927357729b1197d656ae762137a1a0b8c595013.
