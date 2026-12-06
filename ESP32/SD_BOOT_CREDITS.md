# Crédits de démarrage — classic CYD (CREDITS-SCROLL P1, pending CYD)

Le nouveau propriétaire boot HD lit **/doomrpg/img/credits.bmp** sur la microSD.
Le fichier de remplacement est fourni dans la conversation de travail ; le BMP
128x640 encore présent dans sdroot/doomrpg/img/ est l'ancienne version, pas le
nouveau format. Copier manuellement le nouveau fichier au chemin exact ci-dessus
(sans préfixe sdroot/). Avant merge, intégrer ce même fichier binaire au dépôt.

Format strict : BMP 320x960, top-down (hauteur -960), DIB40, 16 bits
BI_BITFIELDS RGB565 (F800/07E0/001F), 614466 octets.
SHA256 dcee6b2046c0745e033ea413ea0bc9df73993b23567d6f8e20dfae1f4f809f8b.
Quatre pages physiques 320x240 ; pause de 3000ms après présentation complète,
transition verticale de 2000ms nominale (cadence selon SD/LCD), puis menu.
Un toucher passe toute la séquence HD. M_DOOM.wav PCM16 est lu via le worker
Core0 existant, SOUND ON uniquement, depuis /doomrpg/music/pcm/M_DOOM.wav.
Si musique absente/invalide, générique visuel silencieux.

Missing/invalid BMP or read failure: original four g.bmp PAK panels, timing
and touch behavior unchanged, no boot music on fallback. No ZIP runtime or
additional framebuffer. See MILESTONE_CREDITS_SCROLL_P1_PENDING_CYD.md.
