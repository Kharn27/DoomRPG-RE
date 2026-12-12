# SPRITE-REMASTER — atelier sans doublons

## Galerie visuelle

[← Catalogue graphique général](../../artwork/README.md)

- [202 PNG uniques, groupés par famille sur une page](sprites_uniques/README.md)
- [Shotgun Guy — six PNG, sept frames logiques](variantes/shotgun_guy/README.md)

Les sources originales restent dans `bsp/original/` sans changement.

---

## Documentation technique et historique

Sources originales : `../original/` (ne pas modifier). Atelier établi depuis le commit `1611397a1bad596069c93dce22ad830df43674b8`.

- **202 PNG** : une forme par offset physique dans bitshapes.bin, pas une image par entrée logique.
- **650 alias** : toutes les entrées physiques de mappings.bin sont conservées dans mappings.json.
- **134 palettes** : 16 mots source par palette, dans palettes/palettes.json.
- **14 index BSP** : références vers les formes uniques, sans recopier les PNG. Les dépendances dynamiques exhaustives ne sont pas garanties.

## Éditer un sprite

Ouvrir les PNG dans sprites_uniques/ à leur résolution réelle. Garder le nom, les dimensions, le masque de transparence pixel pour pixel et les indices opaques 0–15. L'index 16 est réservé à la transparence dans le PNG (il n'est pas stocké dans les texels 4 bits du jeu). Pas de lissage, pas de changement de résolution, pas d'ajout de fond. Les ancrages x_min/y_min restent dans le manifeste.

Le PNG de référence est la première entrée par offset, sauf les formes subtype10 où l'Archvile (ID 48) est préféré. La couleur affichée n'est qu'une palette représentative : tous les alias partagent les mêmes indices de pixels. Les palettes sont partagées entre plusieurs formes ; une recoloration ne doit pas être dupliquée dans chaque PNG. Ne pas modifier le manifeste. La sémantique des groupes de frames est celle de l'extraction par bornes de mappings, non une table d'animations exhaustive.

## Limites de P1

Les PNG sont des blobs Git identiques à ceux de l'extraction originale. Aucun fichier de jeu, PAK ou firmware n'est modifié. L'importateur strict (P2) devra vérifier les masques, la palette, les dimensions, les offsets, le padding et la taille exacte des ressources reconstruites, puis régénérer le PAK avec le pipeline existant. Ne pas copier les PNG directement sur la SD en espérant modifier le jeu.

Les couleurs des palettes sont exprimées en mots source hexadécimaux (BGR565 lu little-endian ; le renderer sprite échange rouge et bleu). Le masque est stocké séparément et la palette n'inclut pas l'index transparent du PNG.

