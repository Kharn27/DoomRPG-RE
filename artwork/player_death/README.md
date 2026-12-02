# PLAYER-DEATH-UI — atelier graphique UAC

Maquette fournie 1448×1086, extraite et adaptée à la grille **physique** du classic CYD (320×240). Ce pack ne modifie aucun fichier du firmware et ne définit pas la sémantique du décès ou des boutons.

## Livrables

- `source.png` : maquette originale fournie, non modifiée.
- `png_master_4x/` : 31 tuiles graphiques sur une grille de travail 1280×960.
- `png_320x240/` : les mêmes 31 tuiles à taille physique LCD, sans redimensionnement runtime.
- `rgb565le/` : les 31 tuiles RGB565 LE row-major, opaques, sans en-tête.
- `background_320x240.rgb565` : décor précomposé sans valeurs dynamiques, 153600 octets exactement, LE row-major. Copie de travail, non installée sur la SD par défaut.
- `manifest.json` : positions physiques, champs dynamiques, ordre de composition, rectangles de hit-test, hash du décor et de la source.
- `player_death_layout.h` : rectangles C pour le futur intégrateur.
- `preview_empty_320x240.png`, `preview_empty_master.png` : décor vide.
- `preview_runtime_example.png`, `preview_runtime_example_3x.png` : exemple fictif avec glyphes 5×7 reproduisant la police native actuelle; jamais utilisés comme assets runtime.
- `SHA256SUMS_BMP.txt` : empreintes de contrôle.
- `../../sdroot/doomrpg/img/player_death_*.bmp` : les 31 BMP V4 BGRA 32 bits BI_BITFIELDS, alpha 255, convention end_mission. Chemin sur carte : `/doomrpg/img/`.

Les tuiles sont des rectangles opaques complémentaires, pas des calques originaux : la maquette fournie est une image aplatie. Les zones de valeurs sont reconstruites par prélèvement de texture sombre de la même maquette. Hors des huit rectangles documentés, le résultat 320×240 est pixel-identique à la référence redimensionnée par la même chaîne. Aucun décor n'est régénéré. Le titre, la scène, le bandeau, les logos, les bordures, les pictogrammes, les libellés et les trois boutons restent issus de la maquette. Seule la version fictive `v1.4` est enlevée en plus des sept valeurs de démonstration; la marque DOOM RPG reste en place. Les petits libellés graphiques sont fins sur un LCD de 320×240 : à valider visuellement sur CYD. Les états de boutons livrés sont exactement ceux de la maquette (recommencer rouge, charger/menu neutres); aucun autre état graphique n'est inventé.

## Champs dynamiques

Coordonnées `x,y,w,h` en pixels physiques; alignement à droite pour les nombres, à gauche pour le rapport. Police cible native crisp 5×7, avance 6, interligne 8; caractères ASCII majuscules, prévoir la translittération des accents si la police existante est utilisée. Ne jamais dépasser le rectangle. Aucune valeur fictive ne doit être affichée par le jeu.

| Champ | Rectangle | Capacité | Source souhaitée (à vérifier dans le moteur) |
|---|---|---|---|
| cause | 60,123,75,16 | 2×12 caractères | cause fatale réelle, type/nom de l'ennemi si disponible |
| location | 60,143,75,16 | 2×12 caractères | nom réel de la map / zone connue |
| elapsed | 60,165,75,10 | 12 caractères | durée du périmètre de mission choisi |
| enemies | 263,125,43,9 | 7 caractères | compteur de mission |
| secrets | 263,138,43,10 | 7 caractères | trouvés/total si tous deux fiables |
| items_used | 263,152,43,10 | 7 caractères | objets utilisés, distinct des objets ramassés |
| xp_gained | 263,166,43,10 | 7 caractères | delta XP de mission, pas XP totale |

Le futur intégrateur doit capturer le rapport avant la destruction/reset de la session; sémantique exacte à auditer dans le runtime. Pour les données absentes afficher `?` ou `--` plutôt qu'un faux zéro. Pour les chaînes longues, retour à la ligne et abréviation bornée; nombres hors capacité, afficher un marqueur explicite, pas de troncature silencieuse. Les exemples n'impliquent pas que ces données existent déjà en production. La version n'est pas réaffichée dynamiquement dans cette première proposition graphique.

## Touch et mémoire

Hitboxes physiques demi-ouvertes : restart (32,200,103,23), load (140,200,80,23), menu (224,200,69,23). La conversion touch et la rotation sont à traiter par le chemin natif existant. Ne pas présumer que restart ou load possèdent déjà la sémantique attendue. Aucune activation automatique de bouton.

31 BMP = 310982 octets (307200 octets de pixels BGRA + 31×122 octets d'en-tête). Les tuiles RGB565 totalisent 153600 octets, sans masque nécessaire. Ne jamais allouer un deuxième framebuffer 320×240 en heap. Une bande de 8 lignes = 5120 octets, comme END-MISSION-UI P2; une ligne = 640 octets. Le choix du backing store (flash applicative, flux SD borné, autre backing compatible) reste à décider après audit de la taille de l'app et mesures, notamment avec les branches parallèles. Une seconde image complète non compressée en flash coûte 153600 octets supplémentaires; ce n'est pas un engagement d'intégration. Aucun accès ZIP runtime, aucune modification du PAK, aucune PSRAM.

## Vérification hors ligne

Depuis la racine du dépôt ou du ZIP extrait, avec Python 3 et Pillow :

    python artwork/player_death/tools/build_assets.py --verify

Pour régénérer les exports à partir de la maquette :

    python artwork/player_death/tools/build_assets.py

Contrôles : 31 BMP V4 aller-retour RGBA exact, 76800 pixels couverts exactement une fois, recomposition égale au décor sans valeurs, vérification des PNG, RGB565, hashes, manifest et header, absence de modification LCD hors rectangles de reconstruction. Aucun test firmware ni CYD n'a été exécuté. Les BMP sur SD sont des sources graphiques comme pour end_mission; le firmware actuel ne connaît pas ces fichiers.

Référence de contrat GitHub : Kharn27/DoomRPG-RE main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`, `artwork/end_mission/README.md`, `artwork/end_mission/tools/export_bmp.py`, `ESP32/MILESTONE_END_MISSION_UI_P2_PENDING_CYD.md`.
