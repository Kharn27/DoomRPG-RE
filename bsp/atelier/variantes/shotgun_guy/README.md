# Shotgun Guy — variante graphique P1a (atelier uniquement)

Six PNG indexés, sept frames logiques (1 et 5 partagent la pose de tir), palette commune de 16 couleurs opaques + index 16 transparent. Dimensions et ancrages du Zombie Pvt d'origine. Le tir et le cadavre ont été retournés pour suivre leur orientation originale. Les nouveaux masques ne sont pas identiques aux anciens : conserver les formes et palettes partagées originales de 17/18/19, et importer cette variante comme de nouvelles formes. Aucun ID runtime affecté ici. Ne pas remplacer les fichiers dans sprites_uniques/ ni modifier mappings.json.

Contrôle local : 6/6 PNG indexés, dimensions, indices 0..16, transparence, nombres de pixels opaques. Les ancrages sont copiés du manifeste original, non validés sur écran CYD. Estimation de payload : 1825 B de masques (largeur x ceil(hauteur/8)), 3039 B de texels (ceil(opaque/2)), 32 B de palette BGR565, soit 4896 B hors métadonnées, alignement, entrées et overhead PAK. Le choix de silhouette est artistique; aucun comportement de jeu n'est modifié.

Prochaine étape : auditer la sélection de l'arme réelle des zombies et construire l'importateur additif, avec fallback original. Aucun PAK ni firmware produit, aucun test CYD ou build revendiqué. Ne pas flasher pour ce commit atelier.
