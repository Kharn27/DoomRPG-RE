# Shotgun Guy — variante graphique P1b (atelier uniquement)

[← Atelier sprites](../../README.md) · [Catalogue graphique](../../../../artwork/README.md)

## Six poses physiques — sept frames logiques

| Image | Image | Image |
| :---: | :---: | :---: |
| <img src="frame_00.png" width="150" alt="frame_00.png"><br>[frame_00.png](frame_00.png)<br>0.7 Ko · PNG | <img src="frame_01.png" width="150" alt="frame_01.png"><br>[frame_01.png](frame_01.png)<br>0.7 Ko · PNG | <img src="frame_02.png" width="150" alt="frame_02.png"><br>[frame_02.png](frame_02.png)<br>0.5 Ko · PNG |
| <img src="frame_03.png" width="150" alt="frame_03.png"><br>[frame_03.png](frame_03.png)<br>0.7 Ko · PNG | <img src="frame_04.png" width="150" alt="frame_04.png"><br>[frame_04.png](frame_04.png)<br>0.9 Ko · PNG | <img src="frame_06.png" width="150" alt="frame_06.png"><br>[frame_06.png](frame_06.png)<br>0.8 Ko · PNG |

Frame 05 réutilise le PNG de la frame 01. Voir [manifest.json](manifest.json) pour les dimensions, ancrages, palette et empreintes d'origine. Le texte technique historique ci-dessous est conservé.

---

## Documentation technique et historique

Cinq poses de la première planche approuvée, tir au bassin de la deuxième planche (frames 1/5). Six PNG indexés, sept frames logiques, palette commune inchangée de 16 couleurs opaques + index 16 transparent. Dimensions et ancrages d'origine conservés. Cadavre retourné pour suivre l'orientation originale ; ombres originales conservées. Les nouveaux masques ne sont pas identiques aux anciens : conserver les formes et palettes partagées originales de 17/18/19, et importer cette variante comme de nouvelles formes. Aucun ID runtime affecté ici. Ne pas remplacer les fichiers dans sprites_uniques/ ni modifier mappings.json.

Contrôle local : 6/6 PNG indexés, dimensions, indices 0..16, transparence, nombres de pixels opaques. Estimation de payload : 1825 B de masques, 3030 B de texels, 32 B de palette BGR565, soit 4887 B hors métadonnées, alignement, entrées et overhead PAK. Ancrages non validés sur écran CYD.

Prochaine étape : auditer la sélection de l'arme réelle des zombies et construire l'importateur additif, avec fallback original. Aucun PAK ni firmware produit, aucun test CYD ou build revendiqué. Ne pas flasher pour ce commit atelier.
