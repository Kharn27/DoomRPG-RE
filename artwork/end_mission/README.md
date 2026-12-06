# Doom RPG — UAC end-of-level assets

Pack graphique extrait de la maquette fournie, pour écran physique 320×240. 29 éléments indépendants, PNG RGBA.

- `png_320x240/` : sprites à leur taille LCD, sans redimensionnement runtime.
- `png_master_4x/` : variantes de travail à 4× la grille LCD (1280×960 recomposé), issues de la source 1448×1086.
- `rgb565le/` : données RGB565 LE sans en-tête, row-major ; masques binaires séparés, un bit par pixel, MSB d'abord, chaque ligne arrondie à l'octet. Un bit à 1 autorise le dessin. Aucun pixel transparent n'est destiné à être affiché.
- `rgb565_spans/` : variante compacte sans pixels transparents. Pour chaque ligne : u16 nombre de segments ; pour chaque segment : u16 x, u16 longueur, pixels RGB565 LE. Tous les entiers sont little-endian. Taille et coordonnées externes dans le manifest.
- `manifest.json` : positions, dimensions, ordre de composition, champs de texte et hitbox.
- `uac_layout.h` : rectangles C pour le placement.
- `preview_empty_320x240.png` : recomposition sans textes dynamiques.
- `preview_empty_master.png` : recomposition 4×.
- `preview_runtime_example.png` : exemple avec des textes rendus séparément ; ce n'est pas un asset runtime.

## Rendu

Dessiner les éléments dans l'ordre `draw_order`. Les 22 éléments statiques ont des masques complémentaires ; leur ordre relatif ne change pas le résultat. Les icônes se dessinent par-dessus les fonds reconstruits. Les décors correspondent aux pixels visibles de l'image aplatie ; aucune couche cachée d'origine n'existait dans le PNG. Les cadres ne constituent donc pas une texture complète derrière des éléments déplacés.

Titres FIN DE NIVEAU et MISSION ACCOMPLIE inclus dans leurs sprites. Le sigle UAC (branding) et XP (pictogramme) sont conservés comme éléments graphiques. Temps, Ennemis, Secrets, Objets, XP gagnée, Crédits, valeurs et Continuer sont à dessiner par le logiciel. Utiliser alignement droit pour les valeurs. Exemple de couleurs texte : 0xDCE6FA et 0xB9E8FF.

## Mémoire CYD

Les exports bruts représentent 300,752 octets au stockage (RGB565 + masques), hors index ; la variante par segments représente 165,286 octets. Ne pas tout charger en heap ; un blit par lignes peut travailler avec au plus 640 octets de pixels RGB565 et 40 octets de masque, sans compter les buffers du driver/PAK. Un framebuffer physique supplémentaire de 320×240 en RGB565 coûterait 153600 octets : ne pas l'allouer sur le classic CYD sans PSRAM. L'intégration doit choisir une route de présentation native adaptée et conserver les invariants mémoire du projet. Les données brutes ne sont pas un PAK compilé et ne présument pas du format de ressources existant.

## Vérifications

Couverture de tous les pixels de l'écran par les éléments statiques, absence de trous et de chevauchements statiques, composition exacte par rapport à la surface reconstruite, tailles de tous les exports bruts et masques vérifiées par script, décodage aller-retour exact de tous les segments. Pas de test matériel ni de modification firmware. Les zones de texte d'origine sont reconstruites par prélèvement de texture, pas récupérées depuis un fichier source à calques.

## Déploiement dans le dépôt

Les 29 BMP finaux sont dans `../../sdroot/doomrpg/img/`, sous les noms `end_mission_<id>.bmp`, au format BMP V4 32 bits BI_BITFIELDS, BGRA, masques RGBA identiques à ceux des images du menu UAC. Sur la carte SD, le dossier cible est `/doomrpg/img/`. Les PNG, variantes RGB565, manifestes, aperçus et outils restent exclusivement dans l'atelier. Le manifest décrit les coordonnées physiques 320×240, pas celles du framebuffer logique. Aucune intégration firmware n'est activée par cet import.

Vérifier depuis la racine du dépôt (Python 3 + Pillow) :

    python artwork/end_mission/tools/export_bmp.py

Régénérer les BMP et leurs SHA256 :

    python artwork/end_mission/tools/export_bmp.py --write

Le contrôle compare tous les pixels RGBA des BMP avec les PNG natifs et la composition des 29 BMP avec l'aperçu sans texte. Le format est conforme à celui des BMP de menu, sans prétendre que le moteur actuel sait déjà assembler cet écran. La validation sur CYD reste à faire lors de l'intégration.
