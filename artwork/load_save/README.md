# UAC — Charger une sauvegarde / CYD 320×240

Kit de découpe de la maquette fournie, sans code firmware. Référence GitHub lue : main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`, documentation UAC SD P3d. Ne constitue pas un test matériel.

## Arborescence
- `reference.png` : maquette source 1448×1086.
- `masters/` : composants extraits/reconstitués en haute définition, PNG (alpha pour les icônes).
- `native_png/` : mêmes composants dimensionnés pour le LCD physique 320×240.
- `base_320.png` : assemblage de base, aucun nom, numéro, heure, statistique ou screenshot de sauvegarde.
- `preview_320.png` : exemple fictif avec textes dessinés (font de démonstration, pas la police du firmware).
- `contact_sheet.png` : catalogue des composants.
- `layout.json` : tailles, positions et formats; source de vérité pour le placement proposé.
- `sdroot/doomrpg/img/load_save/` : composants binaires et sources de génération ROM actuels. Les exports BMP24 alternatifs sont retirés de l'arbre courant ; ils restent dans le [snapshot historique](https://github.com/Kharn27/DoomRPG-RE/tree/84fc7db07c0c208f7815ff682bd62716e8d69339/artwork/load_save/bmp24). Les chemins `bmp` du layout historique documentent ces exports, pas une dépendance active.

## Format SD proposé
Les `.rgb565` sont des pixels RGB565 little-endian, lignes haut vers bas, sans en-tête ni padding. L'ancien export alternatif BMP 24 bits non compressé a été abandonné au profit des sources RGB565. Les masters PNG restent disponibles. Les icônes masquées ont un `.rgb565` et un `.mask` (1 bit par pixel, MSB-first, continu sur les lignes, 1=afficher, zéro de padding en fin). Ne pas les afficher comme rectangles opaques. Les PNG restent les masters; pas besoin d'un décodeur PNG sur CYD. Le format brut et les masques sont proposés, à valider avec le lecteur existant (ne pas supposer que celui-ci reconnaît ces fichiers). Conversion ordre LCD / inversion de dalle à la charge du pipeline existant.

## Montage conseillé
1. Précomposer hors cible `base_320.rgb565` : fond, en-tête UAC, titre, quatre lignes normales sans texte, encadrements, légendes fixes et boutons. Les mêmes éléments sont également disponibles séparément.
2. Pour la sélection, remplacer uniquement la ligne concernée par `slot_selected` et dessiner `floppy_selected`, `cursor`, et les textes/icônes. Les autres lignes utilisent `slot_normal` et `floppy_normal`. Une ligne vide utilise la même base sans métadonnées et le texte logiciel « Vide ».
3. Afficher les données réelles : numéro de slot, nom, carte/lieu, durée si stockée, mission/secteur, santé/max, armure/max, crédits. Ne pas inventer de valeurs quand la sauvegarde ne les contient pas. Utiliser `—` ou un libellé équivalent. La version UAC fictive a été retirée du header; afficher le numéro réel uniquement si utile.
4. Cadre aperçu indépendant; `preview_example` est une illustration de la maquette et **pas** un aperçu de sauvegarde réelle. En absence de miniature authentique, laisser l'intérieur vide ou afficher « Aperçu indisponible ». Ne pas charger une carte pour fabriquer une miniature dans le menu.
5. Boutons normal, pressé et, pour Charger et les flèches, désactivé. Les états pressés/désactivés sont dérivés graphiquement et restent à valider visuellement. Les rectangles des boutons dans `layout.json` peuvent servir de départ pour les hitboxes (bord droit/bas exclus).

## Lisibilité et mémoire
Coordonnées LCD physiques, pas framebuffer logique 160×120 ni RES60. Quatre lignes (185×35), textes 8–10 px de haut dans la démonstration. Mesurer les glyphes de la police existante avant rendu : nom de slot max 135 px; lieu/durée max 120 px; mission/secteur dans le panneau droit max 84 px; valeurs numériques à droite max 38 px. Rogner avec ellipse ou employer des abréviations, pas de défilement obligatoire. Garder les textes dynamiques hors des bitmaps.

Le fond brut complet pèse 153 600 octets sur SD; ne jamais allouer cette taille en RAM. Lecture par bandes de 8 lignes : 320×8×2 = 5120 octets, comme le principe des écrans UAC SD existants. Composer overlays dans la bande en cours ou via le renderer modal existant; prévoir une stratégie bornée et un fallback software si asset absent/corrompu. Les assets unitaires bruts ne doivent pas être tous chargés simultanément. Les masques ne nécessitent pas d'alpha blend. Déclencher le redraw sur changement d'état, pas une boucle aveugle.

Ce kit est obtenu par découpe et nettoyage de la maquette aplatie, pas par récupération des calques originaux. Les zones de fond masquées par le texte sont reconstituées; quelques différences de texture sont possibles. Pas de modification GitHub ni de firmware dans ce lot, pas de test sur CYD. Le format exact d'intégration et le regroupement éventuel en fichier d'art unique sont à décider lors du chantier firmware.
