# Shotgun Guy — variante graphique P1b (atelier uniquement)

Cinq poses de la première planche approuvée, tir au bassin de la deuxième planche (frames 1/5). Six PNG indexés, sept frames logiques, palette commune inchangée de 16 couleurs opaques + index 16 transparent. Dimensions et ancrages d'origine conservés. Cadavre retourné pour suivre l'orientation originale ; ombres originales conservées. Les nouveaux masques ne sont pas identiques aux anciens : conserver les formes et palettes partagées originales de 17/18/19, et importer cette variante comme de nouvelles formes. Aucun ID runtime affecté ici. Ne pas remplacer les fichiers dans sprites_uniques/ ni modifier mappings.json.

Contrôle local : 6/6 PNG indexés, dimensions, indices 0..16, transparence, nombres de pixels opaques. Estimation de payload : 1825 B de masques, 3030 B de texels, 32 B de palette BGR565, soit 4887 B hors métadonnées, alignement, entrées et overhead PAK. Ancrages non validés sur écran CYD.

Prochaine étape : auditer la sélection de l'arme réelle des zombies et construire l'importateur additif, avec fallback original. Aucun PAK ni firmware produit, aucun test CYD ou build revendiqué. Ne pas flasher pour ce commit atelier.
