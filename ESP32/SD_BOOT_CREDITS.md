# Crédits de démarrage — classic CYD (CREDITS-SCROLL P1b, pending CYD)

Le nouveau propriétaire boot HD lit **/doomrpg/img/credits.bmp** sur la microSD.
Le fichier de remplacement est désormais dans `sdroot/doomrpg/img/credits.bmp` (commit utilisateur ddb1017). Copier au chemin exact ci-dessus (sans préfixe sdroot/).

Format strict : BMP 320x960, top-down (hauteur -960), DIB40, 16 bits
BI_BITFIELDS RGB565 (F800/07E0/001F), 614466 octets.
SHA256 dcee6b2046c0745e033ea413ea0bc9df73993b23567d6f8e20dfae1f4f809f8b.
Quatre pages physiques 320x240 ; pause de 3000ms après présentation complète,
transition verticale de 2000ms nominale (cadence selon SD/LCD), puis menu.
Un toucher passe toute la séquence HD. P1b : générique silencieux, indépendamment de SOUND ON/OFF. La musique normale du menu et du gameplay est inchangée.

Missing/invalid BMP or read failure: original four g.bmp PAK panels, timing
and touch behavior unchanged, no boot music on fallback. No ZIP runtime or
additional framebuffer. See MILESTONE_CREDITS_SCROLL_P1_PENDING_CYD.md.

P1c : lecture séquentielle en quatre bandes de 60 lignes, emprunt des 38 400 octets du framebuffer logique au démarrage, aucun buffer image supplémentaire. Générique toujours silencieux. Les compteurs `sdReads`, `sdUs`, `lcdUs` et `frames` permettent de comparer avec P1b.

P1d : générique HD avant les allocations du moteur, cache circulaire RGB565 de 153 600 octets (38 400 empruntés + 115 200 temporaires). Lecture des seules nouvelles lignes, libération intégrale avant l'initialisation PAK/moteur. En cas d'admission RAM refusée, fallback original g.bmp. BMP et timings inchangés.

P1e : cache adaptatif 240 à 300 lignes (si admission possible), IRAM temporaire exclusivement par mots 32 bits et bande DRAM de transit. Préchargement jusqu'à 60 lignes suivantes durant les pauses. Si le cache complet ne tient pas, conserve le nouveau BMP en rendu par bandes HD ; g.bmp seulement si source absente/invalide ou lecture impossible. Aucune modification du BMP ou du moteur audio.

P1f : réintroduit M_DOOM.wav avec SOUND ON sur le worker Core0 existant. Réserve audio admise avant le cache graphique. Si le cache complet ne peut coexister, musique arrêtée et cache silencieux réessayé. Priorité au scrolling, aucune modification du BMP. Restitution cache/worker avant PAK/moteur.
