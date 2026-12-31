# DOOM RPG — atelier graphique

Catalogue visuel des ressources du projet ESP32 CYD. Ouvrir une famille pour consulter ses masters, découpes, variantes et exports sur **une seule page GitHub**. Les images sont des ressources existantes, des maquettes identifiées ou des aperçus décodés de données réelles ; aucune capture matérielle simulée.

| Aperçu | Famille | Contenu |
|:---:|---|---|
| <img src="arsenal/preview.png" width="145" alt="Arsenal"> | [**Arsenal**](arsenal/README.md) | 3 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="end_mission/gallery/background.png" width="145" alt="Mission Complete"> | [**Mission Complete**](end_mission/README.md) | 62 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="fonts/gallery/bmp_01.png" width="145" alt="Polices Doom"> | [**Polices Doom**](fonts/README.md) | 5 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="inventory/source.png" width="145" alt="Inventaire"> | [**Inventaire**](inventory/README.md) | 1 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="notebook/preview_320x240.png" width="145" alt="Notebook"> | [**Notebook**](notebook/README.md) | Maquette originale et aperçu documentaire 320 × 240 ; intégration à venir. |
| <img src="load_save/gallery/base_p3.png" width="145" alt="Load / Save"> | [**Load / Save**](load_save/README.md) | 92 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="loading/loading_160_preview.png" width="145" alt="Loading"> | [**Loading**](loading/README.md) | 9 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="menu-uac/gallery/logo.png" width="145" alt="Menu principal UAC"> | [**Menu principal UAC**](menu-uac/README.md) | 26 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="player_death/gallery/background.png" width="145" alt="You Died"> | [**You Died**](player_death/README.md) | 34 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="player_up/gallery/base_p1.png" width="145" alt="Level Up"> | [**Level Up**](player_up/README.md) | 13 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="status/previews/body_p2c.png" width="145" alt="Status"> | [**Status**](status/README.md) | 0 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="system/previews/icons.png" width="145" alt="System"> | [**System**](system/README.md) | 0 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="wallpaper/c.png" width="145" alt="Wallpapers"> | [**Wallpapers**](wallpaper/README.md) | 2 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |
| <img src="credits/previews/credits.png" width="145" alt="Crédits"> | [**Crédits**](credits/README.md) | 0 images historiques dans artwork ; voir les variantes SD et aperçus dans la galerie. |

## Sprites du jeu

[Atelier de remasterisation](../bsp/atelier/README.md) · [202 formes uniques, galerie par famille](../bsp/atelier/sprites_uniques/README.md) · [Shotgun Guy, six poses](../bsp/atelier/variantes/shotgun_guy/README.md)

## Règles de classement

- **Master** : création originale à conserver, dans son format et ses dimensions d'origine, même après conversion en assets ROM.
- **Maquette d'écran** : composition complète proposée pour un écran du jeu, à conserver et à présenter dans sa galerie ; distinguer explicitement les propositions des rendus implémentés.
- **Capture du jeu** : image réellement produite par le moteur (ou photographie du CYD), à identifier avec son origine et, si connue, la révision testée. Ne jamais présenter une maquette ou une reconstruction comme une capture matérielle.
- **Source de compilation** : données consommées par les générateurs ROM ; ne pas supprimer parce que le gameplay ne lit plus la SD.
- **SD actif / oracle** : fichiers nécessaires au jeu ou aux tests matériels et host.
- **Variante / archive** : candidat éventuel au tri, pas une autorisation de suppression.
- **Aperçu documentaire** : image reconstruite des sources, jamais copiée sur SD ni compilée.

Les chemins historiques restent inchangés à ce stade. `a_doom.bmp` et `larger_font_doom_24bit.bmp` sont explicitement protégés par le choix du joueur. Aucun nettoyage de fichiers n'est inclus dans cette étape. Les galeries de BMP utilisent des planches PNG numérotées ; les fichiers originaux restent accessibles dans les tables.

Snapshot des ressources : [`9e899752bdae`](https://github.com/Kharn27/DoomRPG-RE/tree/9e899752bdae80ffe2c30511dbb5c9cf38f4b378). Les README techniques sont conservés sous les galeries. Les dimensions connues sont indiquées dans les légendes ou manifestes historiques ; la taille affichée est celle du blob source.

[Documentation SD UAC](UAC_SD_BACKGROUNDS.md)
