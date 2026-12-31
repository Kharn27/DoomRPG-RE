# Crédits de démarrage — classic CYD (CREDITS-SCROLL P1f, CYD PASS)

Source microSD : `/doomrpg/img/credits.bmp` (fourni dans `sdroot/doomrpg/img/credits.bmp`).
Format strict : BMP 320x960, top-down (hauteur -960), DIB40, 16 bits BI_BITFIELDS RGB565 (F800/07E0/001F), 614466 octets.
SHA256 dcee6b2046c0745e033ea413ea0bc9df73993b23567d6f8e20dfae1f4f809f8b.

Quatre pages physiques 320x240 ; pause de 3000ms après présentation complète, transition verticale smoothstep de 2000ms nominale. Un nouvel appui tactile permet de passer la séquence HD. M_DOOM.wav PCM16 mono 22050 Hz dans `/doomrpg/music/pcm/M_DOOM.wav`, worker Core0 existant avec SOUND ON. Sans musique disponible/admissible ou SOUND OFF, générique silencieux.

Avant allocations moteur : cache circulaire adaptatif 240–300 lignes en blocs 9600B, framebuffer logique emprunté, mémoire EXEC à accès 32 bits uniquement via transit DRAM. Préchargement pendant les pauses, lecture des seules lignes entrantes pendant mouvement. Aucun accès SD sous transaction LCD. Audio et cache intégralement relâchés comme propriétaires avant PAK/moteur, sans nouveau flag. Admission audio en premier ; si cache complet impossible, arrêter audio et réessayer silencieux. Si cache silencieux refusé, conserver BMP HD en bandes. Source absente/invalide ou erreur de lecture : quatre panneaux originaux g.bmp du PAK, sans musique de générique. Aucun ZIP runtime.

Validation réelle P1f : deux démarrages, 45–46 images/transition, 255 lignes cache, 15 préchargées, 614400 octets pixels au total, audio Core0 sans erreur, sortie propre. Écart heap8 472B non attribué. Voir [preuves et limites](reference/ui-and-artwork.md#record-b21ab4f223546823).
