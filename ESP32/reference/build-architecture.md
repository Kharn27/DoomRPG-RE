# Build, architecture, native ownership and desktop retirement

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [ARCH-RC24 — FINISH HIM : zéro GNU wrapper DoomRPG production, PASS CYD borné](#record-cfe8bb8d81afb916) — `MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md:1`
- [PR #248 — orientation matérielle native configurable (PASS classic CYD, 3 novembre 2026)](#record-50c19be5291f8d05) — `MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md:1`
- [SDL-A — Shim SDL indexé permanent : PASS matériel classic CYD](#record-cc0d42d448a20549) — `MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md:1`
- [SDL-B1 — Retrait de huit stubs SDL fenêtre/manettes : PASS CYD normal](#record-38494940bf175e71) — `MILESTONE_PR271_SDL_B1_DEAD_CONTROL_STUBS_CYD_PASS.md:1`
- [SDL-B2 — Retrait du diagnostic plein écran SDL : PASS matériel classic CYD](#record-9a91381452039953) — `MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md:1`
- [SDL-B3 — Retrait des entrées SDL rectangle-contour et integer-scale : PASS CYD normal](#record-9be3df9915397096) — `MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md:1`
- [SDL-B5 — retrait des façades clavier / boîte simple : PASS matériel classic CYD](#record-e14a7fb983605925) — `MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md:1`
- [SDL-B6 — six façades utilitaires SDL dormantes : PASS classic CYD](#record-d9567093f452d000) — `MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md:1`
- [SDL-B7 — retrait du décodeur BMP SDL redondant : PASS matériel classic CYD](#record-ad17363b7bc736c6) — `MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md:1`
- [SDL-C1 — lecteur BMP indexé natif et adoption compacte : PASS matériel ciblé classic CYD](#record-ea3c48daab147648) — `MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md:1`
- [PR #288 — Root-F : services natifs et sentinelles desktop — PASS CYD](#record-ae64d252fbbfc312) — `MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md:1`
- [SDL-D1 — Texture/blit natifs : PASS matériel classic CYD (10 novembre 2026)](#record-b9079829dcf70c29) — `MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md:1`
- [SDL-F1 — services non graphiques natifs : PASS matériel classic CYD (11 novembre 2026)](#record-4a9b7910088f8654) — `MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md:1`
- [SDL-F2 — dernier symbole SDL lié retiré : PASS matériel classic CYD (11 novembre 2026)](#record-814a18aec28c8417) — `MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md:1`
- [SDL-F3 — shim SDL non compilé : PASS matériel classic CYD (11 novembre 2026)](#record-92c3f18e62e0edf8) — `MILESTONE_PR297_SDL_F3_UNCOMPILED_SHIM_CYD_PASS.md:1`
- [Root-I — retrait du back-pointer Canvas → DoomRPG : PASS classic CYD](#record-a9ded192cfe3fd7b) — `MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md:1`
- [SDL-F4 — locaux de dessin/images typés natifs : PASS hardware classic CYD](#record-47e4344dcfb783bd) — `MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md:1`
- [SDL-F10 — Trois headers SDL retirés des unités natives : PASS CYD (11 novembre 2026)](#record-fddbcfe101cfb90c) — `MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md:1`
- [Root-J5 — Layout startup explicit process owner (PR #312) — CYD PASS](#record-794a3715a6636d83) — `MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md:1`
- [SDL-F11 — Menu natif et mappings.bin sans alias mémoire SDL — PASS CYD (11 novembre 2026)](#record-0e165f3a5d47b596) — `MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md:1`
- [Root-J6 — Teardown fatal avec identité processus explicite — PASS CYD](#record-d49d79abaef3cdca) — `MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md:1`
- [SDL-F12 — propriétaires root/layout sans alias mémoire SDL — PASS CYD](#record-7e5c436a146d19f4) — `MILESTONE_PR315_SDL_F12_ENGINE_STUBS_LIBC_CYD_PASS.md:1`
- [SDL-F14 — miroir vidéo SDL inerte retiré — PASS sur classic CYD](#record-95c8711abd06d304) — `MILESTONE_PR318_SDL_F14_VIDEO_MIRROR_CYD_PASS.md:1`
- [SDL-F16 — fermeture SDL no-op retirée du chemin fatal — PASS classic CYD](#record-f4cd1713775e9b92) — `MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md:1`
- [SDL-F21 — ABI Z_Zone native détachée de SDL.h : PASS classic CYD](#record-595ffa122d522ba4) — `MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md:1`
- [SDL-F22 — sortie du vieux décodeur BMP SDL_RWops du graphe de build : PASS classic CYD](#record-a66d57cb7ddbd26a) — `MILESTONE_PR329_SDL_F22_BMP_TU_CYD_PASS.md:1`
- [SDL-F23 — Sound.h ne ramène plus SDL.h dans le firmware ESP32 : PASS classic CYD](#record-3563fa8f320833c7) — `MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md:1`
- [SDL-F27 — 10 unités C gameplay sans SDL.h direct natif : PASS CYD](#record-86d7002870024bc3) — `MILESTONE_PR335_SDL_F27_NATIVE_GAMEPLAY_CYD_PASS.md:1`
- [SDL-F30 — fermeture des dépendances GCC SDL + garde ZIP native : PASS classic CYD](#record-54a1143990c53b7a) — `MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md:1`
- [SDL-F31 — `Sound.h` opaque sans `SDL_mixer.h` natif : PASS sur classic CYD](#record-9918de2077bfd3cb) — `MILESTONE_PR339_SDL_F31_SOUND_OPAQUE_PENDING_CYD.md:1`
- [PR #341 / issue #340 — R-A2b : capture FNV 160×120 sur CYD, **EN ATTENTE TEST MATÉRIEL**](#record-b6e40885819a770d) — `MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md:1`
- [PR #341 / issue #340 — R-A2b PASS matériel ; nouveau profil LCD inversé EN ATTENTE](#record-1c494a4742ae3cf7) — `MILESTONE_PR341_ARCH_RA2B_CYD_PASS_AND_PANEL_VARIANT.md:1`
- [SDL-F33 — ancien shim SDL déplacé en oracle hôte, CI PASS](#record-48ca4b82fb7be191) — `MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md:1`
- [SDL-F34 — header d'attachement SDL sorti des includes de production, CI PASS](#record-36f77c05f1637d65) — `MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md:1`
- [SDL-F35 — SDL_mixer.h classé comme oracle hôte, CI PASS](#record-d75754b9692bdf49) — `MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md:1`
- [SDL-F36 — SDL.h seul dernier header SDL de compatibilité, oracle hôte CI PASS](#record-5ba9f1924fc8f924) — `MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md:1`
- [ARCH-RC0 — vraie cartographie des interpositions natives `--wrap` dans quatre ELF](#record-c2f9181c1cc76c1f) — `MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md:1`
- [ARCH-RC1 — retrait de deux interpositions bringup historiquement dormantes](#record-a5fd810d5bebb31e) — `MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md:1`
- [ARCH-RC3 — deuxième interposition active remplacée par hook natif de fermeture PAK — PASS CYD](#record-594349a81fbbf06b) — `MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md:1`
- [ARCH-RC4 — retrait de l'interposition readRange PAK, observation TRACE native explicite : PASS CYD](#record-053cff5757ddba49) — `MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md:1`
- [ARCH-RC7 — retrait des deux --wrap de lecture ActionEngine : PASS CYD borné](#record-ab2efd67ae7d97f3) — `MILESTONE_PR369_ARCH_RC7_PROJECTION_READ_BOUNDARY_CYD_PASS.md:1`
- [ARCH-RC9 — session coordinator sans linker interposition : PASS CYD borné](#record-5b71aee26c7a9fd6) — `MILESTONE_PR373_ARCH_RC9_SESSION_COORDINATOR_CYD_PASS.md:1`
- [ARCH-RC11 — retrait AMBIENT/COMPOSE des GNU `--wrap` : CI PASS + campagne CYD étendue PASS (frontière bornée)](#record-d2ee4157d8d14945) — `MILESTONE_PR379_ARCH_RC11_AMBIENT_COMPOSE_CYD_BROAD_PASS.md:1`
- [ARCH-RC13 — quatre wrappers SELECT/service/reset retirés : double CI SUCCESS et CYD PASS borné](#record-ad6596c9ca650b93) — `MILESTONE_PR385_ARCH_RC13_ACTION_PIPELINE_CYD_PASS.md:1`
- [ARCH-RC16 — transactions de mouvement : PASS matériel CYD borné](#record-a0108288c4c4d0e1) — `MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md:1`
- [ARCH-RC19 — getLine/view directs, test matériel CYD borné (19 novembre 2026)](#record-1277f61ce22bd2d3) — `MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md:1`
- [PR #219 — journal historique des lots A→D (18 octobre 2026)](#record-210f7171af860107) — `PR219_DESKTOP_RETIREMENT_MILESTONES.md:1`
- [ARCH-RC24 — smoke-test combiné après FIRE-VIS-P1 : **PASS CYD, fusion autorisée** (22 novembre 2026)](#record-959bc78305ba4de2) — `PORTING_STATUS.md:460`
- [ARCH-RC24 — zéro GNU wrapper DoomRPG production : **double CI code SUCCESS + PASS CYD borné** (22 novembre 2026)](#record-c0b79882655d2a0d) — `PORTING_STATUS.md:468`
- [ARCH-RC20 — topologie read chain sans deux GNU wrappers : **PASS CYD borné + double CI code SUCCESS** (19 novembre 2026)](#record-5bf62bd4dd8f81c1) — `PORTING_STATUS.md:524`
- [ARCH-RC19 — lectures dynamiques getLine/view sans wrappers : **PASS matériel CYD borné, CI finale à vérifier** (19 novembre 2026)](#record-c4f50230a7012a11) — `PORTING_STATUS.md:534`
- [ARCH-RC16 — transactions MOVE explicites : **double CI code + PASS matériel CYD borné** (19 novembre 2026)](#record-a5bdc6c9cc87819f) — `PORTING_STATUS.md:564`
- [ARCH-RC13 — 4 wrappers Action SELECT/service/reset retirés : **double CI + PASS matériel CYD borné** (18 novembre 2026)](#record-a66fcc4efa953402) — `PORTING_STATUS.md:604`, `DOCUMENTATION.md:581`
- [ARCH-RC11 — AMBIENT/COMPOSE wrappers retirés : **double CI PASS + campagne CYD étendue PASS borné** (18 novembre 2026)](#record-2347f074686eed17) — `PORTING_STATUS.md:622`, `DOCUMENTATION.md:599`
- [ARCH-RC9 — coordinateur session service/reset sans GNU ld --wrap : PASS CYD borné (18 novembre 2026)](#record-40676501723edaea) — `PORTING_STATUS.md:649`, `DOCUMENTATION.md:626`
- [ARCH-RC7 — deux projections ActionEngine sans linker --wrap : PASS CYD borné (17 novembre 2026)](#record-d8deae6cc4badd0c) — `PORTING_STATUS.md:671`, `DOCUMENTATION.md:648`
- [ARCH-RC2 — première interposition native active retirée : PASS CYD inverted (16 novembre 2026)](#record-d79c8fe27ad8ba4e) — `PORTING_STATUS.md:725`
- [ARCH-RC1 — suppression des deux derniers flags --wrap bringup non liés, double CI PASS (16 novembre 2026)](#record-e86c301c193ae793) — `PORTING_STATUS.md:731`
- [ARCH-RC0 — 45 frontières linker natives réellement liées sur quatre firmwares, double CI PASS (16 novembre 2026)](#record-dab5b1b1054f50df) — `PORTING_STATUS.md:737`
- [SDL-F36 — dernier header SDL de compatibilité sorti des includes firmware, double CI PASS (15 novembre 2026)](#record-2d83d36f96355ba0) — `PORTING_STATUS.md:749`
- [SDL-F35 — compatibilité SDL_mixer retirée des includes de production, double CI PASS (15 novembre 2026)](#record-4aa53cd34859edd3) — `PORTING_STATUS.md:775`
- [SDL-F34 — header d'attachement SDL devenu oracle hôte, CI PASS (15 novembre 2026)](#record-60ff4a285a07ca94) — `PORTING_STATUS.md:783`
- [SDL-F33 — le shim SDL est un oracle hôte, plus une source firmware : CI PASS (15 novembre 2026)](#record-9e2a4637e890df16) — `PORTING_STATUS.md:789`
- [SDL-F32 — ancien BMP SDL déplacé en oracle hôte : PASS CI, sans changement firmware (15 novembre 2026)](#record-a747f897b5423b3f) — `PORTING_STATUS.md:795`
- [Architecture #340 — R-A2b PASS classic CYD ; `esp-cyd-inverted` CI PASS/optique en attente (15 novembre 2026)](#record-749f20fcfbfc67cb) — `PORTING_STATUS.md:807`
- [Architecture #340 — PR #341 R-A1, oracle mural réel : PASS classic CYD (15 novembre 2026)](#record-39b45fc0cc4ed47e) — `PORTING_STATUS.md:830`
- [SDL-F31 — Sound.h natif opaque : PASS réel sur classic CYD (15 novembre 2026)](#record-cf534a3abcaa3116) — `PORTING_STATUS.md:838`, `DOCUMENTATION.md:813`
- [SDL-F30 — fermeture réelle des includes SDL.h : PASS matériel CYD (14 novembre 2026)](#record-e565312eb6f8f117) — `PORTING_STATUS.md:848`
- [SDL-F27 — dix unités C gameplay sans SDL.h natif : PASS matériel classic CYD (13 novembre 2026)](#record-674c9e3a68a64787) — `PORTING_STATUS.md:870`
- [SDL-F24 — trois sources C natives sans SDL.h direct : PASS matériel classic CYD (13 novembre 2026)](#record-559c3ff03ce8cc03) — `PORTING_STATUS.md:904`
- [SDL-F23 — Sound.h natif libéré de SDL.h transitif, PASS matériel classic CYD (12 novembre 2026)](#record-25a4a4430e2a9f95) — `PORTING_STATUS.md:912`
- [SDL-F21 — frontière Zone C native, PASS matériel classic CYD (12 novembre 2026)](#record-43674574292e4a9f) — `PORTING_STATUS.md:932`
- [SDL-F20 — 8 includes SDL.h réservés aux oracles hôte : PASS matériel classic CYD (12 novembre 2026)](#record-69aef9f7f5d30cba) — `PORTING_STATUS.md:944`
- [SDL-F19 — propriétaires de rectangles natifs + NOTE autonome : PASS matériel classic CYD (12 novembre 2026)](#record-23620d04d1e372b8) — `PORTING_STATUS.md:956`
- [SDL-F18 — alias SDL d'allocation et catalogue drop visible : PASS parcours matériel (12 novembre 2026)](#record-a79713f2bcf07a50) — `PORTING_STATUS.md:966`
- [SDL-F16 — dernières fermetures SDL factices retirées, PASS classic CYD (11 novembre 2026)](#record-c31ceb0148c376d5) — `PORTING_STATUS.md:1002`, `DOCUMENTATION.md:927`
- [SDL-F14 — miroir vidéo SDL inerte retiré, PASS CYD (11 novembre 2026)](#record-68f12e4703abbac1) — `PORTING_STATUS.md:1020`, `DOCUMENTATION.md:945`
- [SDL-F12 — libc des propriétaires root/layout, PASS sur vrai classic CYD (11 novembre 2026)](#record-2d7c6f9a25f19108) — `PORTING_STATUS.md:1036`, `DOCUMENTATION.md:961`
- [PR #314 — Root-J6 : teardown fatal avec identité processus contrôlée, PASS matériel (11 novembre 2026)](#record-96dce24b0b1b6ae5) — `PORTING_STATUS.md:1044`
- [PR #312 — Root-J5 : layout à token processus explicite, PASS CYD (11 novembre 2026)](#record-9bb52f53495aecc3) — `PORTING_STATUS.md:1064`
- [PR #311 — SDL-F10 : trois imports SDL supprimés des unités natives, PASS CYD (11 novembre 2026)](#record-34d45ab732166585) — `PORTING_STATUS.md:1074`
- [PR #304 — SDL-F6 : clavier/RWops desktop-only dans DoomRPG.h, PASS matériel (11 novembre 2026)](#record-75d2d70d7f2e06c4) — `PORTING_STATUS.md:1124`
- [PR #298 — Root-I : Canvas sans back-pointer DoomRPG, PASS matériel (11 novembre 2026)](#record-e74685534583cb7e) — `PORTING_STATUS.md:1140`
- [PR #299 — SDL-F4 : types natifs locaux, PASS matériel classic CYD (11 novembre 2026)](#record-eecf771854228261) — `PORTING_STATUS.md:1146`
- [PR #300 — SDL-F5 : Image_t texture native, PASS matériel ciblé (11 novembre 2026)](#record-9369e9c700b43a69) — `PORTING_STATUS.md:1154`
- [PR #297 — SDL-F3 : shim SDL non compilé, PASS matériel classic CYD (11 novembre 2026)](#record-52d0d2246de1d1b3) — `PORTING_STATUS.md:1162`
- [PR #296 — SDL-F2 : 0 fonctions SDL liées, PASS matériel classic CYD (11 novembre 2026)](#record-43f79303fadb3e09) — `PORTING_STATUS.md:1182`
- [PR #294 — SDL-F1 : trois derniers services non graphiques SDL natifs, PASS CYD (11 novembre 2026)](#record-f047477c3627e622) — `PORTING_STATUS.md:1190`
- [PR #290 — Root-G : dernier graphe d'owners desktop retiré, PASS CYD (11 novembre 2026)](#record-92ecd0e8d7e72104) — `PORTING_STATUS.md:1198`
- [PR #291 — SDL-E1, primitives de dessin RGB565 natives : PASS matériel classic CYD (10 novembre 2026)](#record-e0d477efeb663d78) — `PORTING_STATUS.md:1208`
- [PR #289 — SDL-D1, propriétaire texture/blit natif : PASS matériel classic CYD (10 novembre 2026)](#record-33ea8303b50575ad) — `PORTING_STATUS.md:1218`
- [PR #288 — Root-F, état natif et retrait des sentinelles : PASS matériel classic CYD (10 novembre 2026)](#record-3a185a4beb69df36) — `PORTING_STATUS.md:1230`
- [PR #287 — SDL-C1, propriétaire BMP indexé natif : PASS matériel ciblé classic CYD (10 novembre 2026)](#record-f75e9f10b2669edb) — `PORTING_STATUS.md:1238`
- [PR #284 — SDL-B7, décodeur BMP SDL 8-bit redondant retiré : PASS classic CYD normal (10 novembre 2026)](#record-b35465455a289744) — `PORTING_STATUS.md:1258`
- [PR #283 — SDL-B6 : six utilitaires SDL dormants retirés, PASS CYD normal (10 novembre 2026)](#record-9e417d58f1e1fe39) — `PORTING_STATUS.md:1266`
- [PR #281 — SDL-B5, façades clavier/simple message retirées : PASS CYD normal (9 novembre 2026)](#record-d39e458558acbab2) — `PORTING_STATUS.md:1276`
- [PR #276 — SDL-B3, contour de rectangle et integer-scale inutilisés retirés : PASS CYD (9 novembre 2026)](#record-d294df0353c78fe6) — `PORTING_STATUS.md:1306`
- [PR #274 — SDL-B2, retrait ancien pattern de démo SDL : PASS CYD normal (9 novembre 2026)](#record-95fe8cb1d4e0dfad) — `PORTING_STATUS.md:1314`
- [PR #273 — Canvas-D, drapeau de texture des plans desktop retiré : PASS CYD (9 novembre 2026)](#record-fe6fd011687ebf08) — `PORTING_STATUS.md:1322`
- [PR #270 — SDL-A, shim compact SDL permanent : PASS matériel normal (9 novembre 2026)](#record-0bb30b21cf7760cb) — `PORTING_STATUS.md:1346`
- [PR #248 — orientation TFT native et tactile INVERSE : PASS vrai classic CYD (3 novembre 2026)](#record-cf4da50db0080523) — `PORTING_STATUS.md:1530`
- [PR #240 — PASS structurel classic CYD (31 octobre 2026), retrait listes texels desktop](#record-3ba8fef76655a748) — `PORTING_STATUS.md:1641`
- [PR #239 — Jalon A PASS classic CYD (30 octobre 2026), retrait buffer BSP desktop](#record-4a8126a75f0873ba) — `PORTING_STATUS.md:1665`
- [PR #239 — Jalon A : code compilé, **validation CYD NON CONFIRMÉE** (29 octobre 2026)](#record-8c5f930e4441666c) — `PORTING_STATUS.md:1676`
- [PR #229 / Jalon H — transformation 2D native : PASS CYD (24 octobre 2026)](#record-7c74687bcaac623e) — `PORTING_STATUS.md:1916`
- [PR #226 — BSP/map ABI retired: CYD hardware PASS (22 octobre 2026)](#record-f88f50ff4dd7ced1) — `PORTING_STATUS.md:2016`
- [PR #222 — Canvas constructeur natif, ABI 2→1 : PASS matériel, prêt pour revue (20 octobre 2026)](#record-a1a0e2d24cda660d) — `PORTING_STATUS.md:2225`
- [PR #222 — retrait du startup Canvas, ABI 3→2 : PASS ciblé sur classic CYD (19 octobre 2026)](#record-8e6ae22c9ee180dd) — `PORTING_STATUS.md:2243`
- [PR #222 — retrait de l'ABI d'état Canvas : PASS ciblé sur classic CYD (19 octobre 2026)](#record-2657d1df69782fb3) — `PORTING_STATUS.md:2261`
- [PR #221 — retrait de l'ABI texte Canvas desktop : PASS CYD ciblé (19 octobre 2026)](#record-d0b0ff4480a0400f) — `PORTING_STATUS.md:2364`
- [PR #219 — désengagement desktop C/Game/Canvas : état courant (18 octobre 2026)](#record-de3cbfdf193cce2a) — `PORTING_STATUS.md:2422`
- [PR #216 — racine DoomRPG C native et retour d'impact coopératif : CI PASS, acceptation CYD ciblée (16 octobre 2026)](#record-6c112caa2174ca35) — `PORTING_STATUS.md:2826`
- [DoomRPG — extraction de 7 primitives SDL/clip de la TU générée : CYD PASS ciblé (15 octobre 2026)](#record-fe8352fe25f9d602) — `PORTING_STATUS.md:3268`
- [Consolidation : six primitives DoomRPG transférées en natif — CI PASS / CYD PASS ciblé (2026-10-15)](#record-9d3164a302e13088) — `PORTING_STATUS.md:3405`
- [Consolidation des diagnostics de mouvement — logiciel testé (2026-10-13)](#record-c4c36027d0f75393) — `PORTING_STATUS.md:3755`
- [Consolidation architecturale — lot post-load Junction (2026-10-13)](#record-1dfd54df1733dc40) — `PORTING_STATUS.md:3937`
- [Functional parity ledger — original Doom RPG vs native ESP32](#record-8f1535c290a46c7c) — `PORTING_STATUS.md:4126`
- [PR #277 — Root-B, `DoomRPG_t::errorStr(64)` retiré côté CYD : PASS matériel (9 novembre 2026)](#record-72b5b06a738d2203) — `PORTING_STATUS.md:4145`
- [PR #282 — Root-D/B : retrait groupé 36 B du root desktop — PASS CYD (10 novembre 2026)](#record-4ba84cba62ab43e8) — `PORTING_STATUS.md:4161`
- [PR #282 — Root-D/A : retrait `closeApplet` desktop — PASS CYD, extension groupée en cours (9 novembre 2026)](#record-63598832b2dbe22d) — `PORTING_STATUS.md:4173`
- [Frontières natives et propriétaires actuels](#record-ea1aca61a3a4bb44) — `PORTING_STATUS.md:4208`
- [ARCH-RC24 — « FINISH HIM » : 0 wrapper GNU DoomRPG production (22 novembre 2026, PASS CYD borné)](#record-5ac91f96e1d6f3be) — `DOCUMENTATION.md:453`
- [ARCH-RC19 — lectures BSP dynamiques sans GNU wrappers](#record-c1987f807d032b3a) — `DOCUMENTATION.md:513`
- [ARCH-RC16 — MOVE transaction native sans GNU --wrap, PASS CYD borné (PR #389)](#record-e086bf35654cd471) — `DOCUMENTATION.md:543`
- [ARCH-RC1 — retrait mesuré de deux déclarations bringup obsolètes (16 novembre 2026)](#record-7064a49125933d2d) — `DOCUMENTATION.md:708`
- [ARCH-RC0 — inventaire des interpositions du linker avant refactorisation (16 novembre 2026)](#record-06dfe5ef3d4be1a7) — `DOCUMENTATION.md:714`
- [Architecture post-SDL — fermeture officielle côté firmware et direction ESP32-native (16 novembre 2026)](#record-4c4abb00649695cf) — `DOCUMENTATION.md:720`
- [SDL-F36 — `SDL.h` rejoint les oracles : plus aucun header SDL dans les includes firmware (15 novembre 2026)](#record-c383addbf73b0e4d) — `DOCUMENTATION.md:728`
- [SDL-F35 — `SDL_mixer.h` est désormais uniquement une référence hôte (15 novembre 2026)](#record-05584745faa40804) — `DOCUMENTATION.md:752`
- [SDL-F34 — ancienne déclaration d'écran SDL rangée avec ses oracles (15 novembre 2026)](#record-454c80b78b41c5c8) — `DOCUMENTATION.md:758`
- [SDL-F33 — shim SDL historique classé comme oracle exécutable (15 novembre 2026)](#record-4e2aff9ffb48d827) — `DOCUMENTATION.md:764`
- [SDL-F32 — sources SDL BMP conservées uniquement comme oracles (15 novembre 2026)](#record-c9119c735cd170dd) — `DOCUMENTATION.md:770`
- [Architecture R-A2b — capture native des golden frames et séparation SD/flash (15 novembre 2026)](#record-fa4a8a04542efe4b) — `DOCUMENTATION.md:787`
- [SDL-F30 — dépendances GCC transitives SDL absentes : PASS réel (14 novembre 2026)](#record-b045047e5d824d63) — `DOCUMENTATION.md:823`
- [SDL-F24 — 3 TUs C natives sans include SDL.h direct : PASS CYD (13 novembre 2026)](#record-2e3877eddbbb3742) — `DOCUMENTATION.md:873`
- [SDL-F22 — décodeur BMP SDL_RWops hors compilation, PASS CYD (12 novembre 2026)](#record-43654ee70ed86367) — `DOCUMENTATION.md:889`
- [SDL-F21 — zone C native, PASS classic CYD (12 novembre 2026)](#record-66bea5751b681e18) — `DOCUMENTATION.md:897`
- [Root-J6 — teardown fatal à owner explicite, PASS CYD (11 novembre 2026)](#record-c904b90c25600bd8) — `DOCUMENTATION.md:969`
- [Root-J5 — layout sans lecture singleton : PASS hardware (11 novembre 2026)](#record-6f0419d813dea220) — `DOCUMENTATION.md:989`
- [SDL-F10 — sources natives sans includes SDL : PASS CYD (11 novembre 2026)](#record-e143cef206761511) — `DOCUMENTATION.md:999`
- [Root-J3 — pré-rendu à identité processus explicite : PASS CYD (11 novembre 2026)](#record-c2d309ec3478adb0) — `DOCUMENTATION.md:1025`
- [SDL-F6 — en-tête DoomRPG native sans prototypes SDL clavier/RWops (PASS CYD)](#record-3ca3652e606c581e) — `DOCUMENTATION.md:1049`
- [Root-I — suppression du back-pointer Canvas→DoomRPG : PASS CYD (11 novembre 2026)](#record-79efc49d42de5a5d) — `DOCUMENTATION.md:1065`
- [SDL-F4 — locaux d'adaptateurs natifs : PASS classic CYD (11 novembre 2026)](#record-16cd89005cf3ae77) — `DOCUMENTATION.md:1073`
- [SDL-F5 — `Image_t` sans nom SDL en firmware, PASS CYD (11 novembre 2026)](#record-c89746db09c73ec2) — `DOCUMENTATION.md:1081`
- [SDL-F2 — présentation native directe et zéro symbole SDL lié : PASS CYD (11 novembre 2026)](#record-5d5515b60e020d48) — `DOCUMENTATION.md:1107`
- [SDL-F1 — horloge et erreurs natives, PASS classic CYD (11 novembre 2026)](#record-1b1b2721c4266be6) — `DOCUMENTATION.md:1115`
- [SDL-E1 — primitives RGB565 natives : PASS CYD (10 novembre 2026)](#record-54d44c9f8474a1c8) — `DOCUMENTATION.md:1121`
- [SDL-D1 — propriétaire texture/blit natif : PASS matériel (10 novembre 2026)](#record-db64c333a7a49f64) — `DOCUMENTATION.md:1127`
- [Root-F — services natifs hors root, PASS classic CYD (10 novembre 2026)](#record-03b95950ba49fc31) — `DOCUMENTATION.md:1133`
- [SDL-B7 — retrait du deuxième décodeur BMP, PASS classic CYD (10 novembre 2026)](#record-e107c9cee092173d) — `DOCUMENTATION.md:1157`
- [SDL-B6 — six utilitaires SDL inactifs retirés : PASS classic CYD (10 novembre 2026)](#record-da9c1c670a00b108) — `DOCUMENTATION.md:1167`
- [SDL-B5 — Façades clavier et message simple retirées : PASS classic CYD (9 novembre 2026)](#record-26d7c5290bd734ae) — `DOCUMENTATION.md:1177`
- [SDL-B2 — Retrait du diagnostic SDL plein écran dormant : PASS CYD (9 novembre 2026)](#record-ef4d5cfcc434b339) — `DOCUMENTATION.md:1219`
- [PR #273 — Flag desktop de plans retiré du canvas CYD : PASS matériel (9 novembre 2026)](#record-8c55ec6a1397cd7d) — `DOCUMENTATION.md:1227`
- [SDL-A — Source compact SDL permanent : PASS CYD normal (9 novembre 2026)](#record-94e59daa3ad2f8a8) — `DOCUMENTATION.md:1251`
- [PR #268-A — Retrait du drapeau desktop skipCull : PASS matériel CYD (8 novembre 2026)](#record-582541eb610d3dd0) — `DOCUMENTATION.md:1271`
- [PR #244 — accélération BSP native, hardware PASS (1er novembre 2026)](#record-6fb7905079382cfe) — `DOCUMENTATION.md:1483`
- [PR #240 — PASS CYD du retrait des listes texels desktop (31 octobre 2026)](#record-2735792b9049153a) — `DOCUMENTATION.md:1491`
- [PR #235 — jalon B PASS classic CYD : palettes desktop span retirées (27 octobre 2026)](#record-69277a58c9554c00) — `DOCUMENTATION.md:1600`
- [PR #222 — Canvas init ABI 2→1 : PASS sur CYD / clôture (20 octobre 2026)](#record-d68e9c7e39123f40) — `DOCUMENTATION.md:1922`
- [PR #222 — ABI Canvas startup 3→2 : procédure et PASS CYD (19 octobre 2026)](#record-83bd64f4d33ff905) — `DOCUMENTATION.md:1934`
- [PR #222 — Canvas state ABI 4→3 : parcours utilisateur matériellement éprouvés (19 octobre 2026)](#record-224f4ae45891f9f7) — `DOCUMENTATION.md:1944`
- [PR #221 — retrait du texte Canvas desktop : validation réelle CYD (19 octobre 2026)](#record-c92c0bd44b179657) — `DOCUMENTATION.md:2008`
- [Animation d'ambiance native — PR #220, régression post-review validée sur CYD (19 octobre 2026)](#record-202b5b439a94ea74) — `DOCUMENTATION.md:2020`
- [Historique PR #218 — luminosité native et retrait du keybinding desktop (état daté du 18 octobre 2026)](#record-418ddb50bf7374af) — `DOCUMENTATION.md:2097`
- [Lecteurs RWops de Config — extraction native (15 octobre 2026)](#record-7609c508e336f838) — `DOCUMENTATION.md:2596`
- [Extraction DoomRPG — présentation SDL/clip native (CYD validé le 15 octobre 2026)](#record-bcde48850874cb37) — `DOCUMENTATION.md:2685`
- [Root-B — `errorStr(64)` desktop supprimé du root ESP32 : PASS matériel (9 novembre 2026)](#record-df1aa7cfb68964c8) — `DOCUMENTATION.md:3089`
- [Root-D/B — six propriétaires et deux scalaires desktop retirés en une fois : PASS CYD (10 novembre 2026)](#record-f8e7eb2948b4bbe0) — `DOCUMENTATION.md:3101`
- [Root-D/A — `closeApplet` desktop-only : PASS CYD, avant extension (9 novembre 2026)](#record-842f53e2c789849c) — `DOCUMENTATION.md:3111`

---

<a id="record-cfe8bb8d81afb916"></a>

**Retained source:** `ESP32/MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md:1`

> **ADDENDUM — test physique combiné post-FIRE du 22 novembre 2026.** **Smoke-test matériel combiné RC24 + FIRE-VIS-P1 #417 + AUDIO-LOAD-V11 #415 — PASS CYD borné (22 novembre 2026).** Nouveau log `platformio-device-monitor-261122-060222.log` : **4 090 lignes / 480 617 octets / SHA256 `00df45bcede2b747c51efee48fe4c12021ec27d95435d147ee20f57f041b728e`**. Test de la branche `agent/esp32-arch-rc24-zero-prod-wrap` après intégration de `main=3956064a3f553a4ef6d34f24830f7bc4247a166a`; aucun SHA firmware n'est imprimé par le Serial, donc attribution par le contexte de test, non preuve binaire indépendante. START/INTRO/Entrance puis **58 MOVE, 22 rotations, 7 DOORANIM COMPLETE (3 HOLD/RELEASE), 16 DIALOG CLOSE, 16 PLAYERRES COMMIT, 6 MONSTERCOMBAT COMMIT, 3 MONSTERRETAL COMMIT, 5 FIRE-COMMIT** ; des frames présentent **glows=922** (preuve d'exercice de la voie glow, sans comparaison pixel-à-pixel). HUB/System EXIT → menu → **LOAD V11 slot04 5604 B, restauration** → gameplay/combat → **mort joueur** et redémarrage d'Entrance → second EXIT/menu. **3 HEADROOM_OK** (margins heap8 13 264 / 12 000 / 12 820 B), **3 RESIDENTRESET empty=1**, **2 SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`. **3 PRESTART M_STALKS.wav ready=1 failClosed=0**, **6 FINAL musique underruns=0 recoveries=0**, **6 AUDIOINTENT AUDIT queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 sfxRejectedTrack=0**. Trois FINALS M_STALKS affichent `gapsOver90us=1` chacun, tous `gapsOver500Ms=0`; aucun panic/WDT/FAIL-HEAP. Aucun CHANGEMAP, WAIT_STATS, LEVEL UP ou test multi-cartes attesté. Les sujets #419 (SFX première arme différé) et #420 (latence/police) restent indépendants. **Cela clôt la condition de test physique combiné demandée par la PR #414**, sous réserve de la CI finale du HEAD documentaire et d'une fusion explicite.

---

> **Intégration post-test, 22 novembre 2026 :** la PR [#417 FIRE-VIS-P1](https://github.com/Kharn27/DoomRPG-RE/pull/417) a été fusionnée dans `main` après la capture RC24. La branche RC24 a incorporé le nouveau `main=3956064a3f553a4ef6d34f24830f7bc4247a166a` au commit **`92a513724c7275f074509dc8e2ef5690030b00f3`**. Les **preuves matérielles de ce rapport restent attribuées au candidat pré-FIRE `9c529dc9...`**, avec les deux correctifs audio inclus, et **ne valident pas la combinaison RC24 + feu additif**. Aucun code de façade RC24 modifié par cette intégration ; elle ajoute le rendu sprite FIRE et les nouveaux tests CI. **Refaire un smoke-test CYD sur ce HEAD combiné avant de fusionner #414**. Une nouvelle CI du HEAD combiné doit également passer. La PR reste draft.

# ARCH-RC24 — FINISH HIM : zéro GNU wrapper DoomRPG production, PASS CYD borné

**Date du test matériel :** 22 novembre 2026. **[PR #414](https://github.com/Kharn27/DoomRPG-RE/pull/414)**. **SHA code testé par contexte utilisateur :** `9c529dc9bdd95b07b298e7ee13e8ae26812ec9f6`. **Base `main` intégrée après merge [#415 AUDIO-LOAD-V11](https://github.com/Kharn27/DoomRPG-RE/pull/415) :** `826780ff72f43819945d5e1e8028935163a5cc1e`. Le Serial ne contient pas de SHA du firmware : attribution par le parcours de flash et la branche fournis dans cette conversation, pas par une empreinte binaire indépendante.

## Frontière de changement

La dernière interposition GNU production `-Wl,--wrap=Esp32PlatformVideo_present` est supprimée. `Esp32PlatformVideo_present` est désormais une **façade native publique C** (dans `esp_native_gameplay_present_gate.c`) qui protège dans cet ordre : suppression ponctuelle → loading actif → attente stats de CHANGEMAP → modal LEVEL UP → action/decorators → feuille physique. Le pont C++ `Esp32PlatformVideo_presentBase()` appelle directement `PlatformVideo_present()`, sans nouveau framebuffer, mémoire carte ni API desktop. Les propriétaires des écrans loading/LEVEL UP, action, HUB et effets conservent leurs voies Base explicites. **0 GNU wrappers DoomRPG en production/inverted/trace ; 3 interpositions uniquement dans bringup diagnostic** (distinctes des wrappers de logging du toolchain). Invariants natifs conservés, `shapeData/mediaTexels=NULL`, backing PAK et SD bornés.

L'intégration `main` contenant la réparation de musique LOAD V11 #415 est un commit de merge sur la branche RC24 ; 46 commits RC24 antérieurs conservés et seul fichier de résolution commun `.github/workflows/esp32-cyd.yml`. Les tests AUDIO-LOAD-V11 et ARCH-RC24 coexistent dans le workflow combiné.

## Double CI complète sur code candidat

- [Push **SUCCESS** #44983817913](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983817913).
- [PR **SUCCESS** #44983821696](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983821696).

Les deux sont `completed/success` au SHA `9c529dc9...` ; oracle `native_present_gate_boundary_host.py` utilisant les vrais corps C, **14 mutants** de suppression/owners/fail-closed ; oracle audio #415 utilisant le vrai C et 13 mutants ; compilation de quatre profils CYD et inventaire ELF des interpositions/retirements **SUCCESS** dans les deux workflows. Ne jamais confondre CI avec test physique.

## Vérité matérielle — firmware normal `esp32-cyd`

Log utilisateur : `platformio-device-monitor-261122-052553.log`, **4 150 lignes / 478 175 octets, SHA256 `71110bfef9c23bf3e5552ee07733028b22ad1237990f383b8288adfade4714bb`**. Chip ESP32-D0WD-V3 dual-core 240 MHz, 4 MiB flash, **0 PSRAM**. PAK natif 241 entrées, framebuffer logique 160×120 RGB565, 38 400 B, 2× vers ILI9341.

La capture montre **un START réel**, introduction puis Entrance, progression soutenue, dialogues, portes, pickups et combats, HUB/System → EXIT → menu → **LOAD réel slot04 V11 (5604 B, `restored-exact`)** → Entrance restauré, mouvements, combats/SFX, second EXIT → menu. Mesures vérifiées par comptage des événements log :
- **99 `VIEWANIM END` : 83 mouvements + 16 rotations**, **10 `DOORANIM COMPLETE`**, dont **5 HOLD/RELEASE différés**.
- **24 `PLAYERRES COMMIT`**, **24 miniatures START et END**, **3 dialogues d'aide de première arme**, **16 DIALOG OPEN et 16 CLOSE**, **5 `MONSTERCOMBAT COMMIT`**, **5 `MONSTERRETAL COMMIT`**, **51 `MONSTERACTIVESEQ COMPLETE`**.
- **Deux `RAMBUDGET RESERVE ... HEADROOM_OK`** : marge `heap8=12820 B` au START et `12000 B` au LOAD. `shapeData=0x0 mediaTexels=0x0` plusieurs fois.
- **Deux `RESIDENTRESET released=18008 empty=1`** et **deux `SYSEXIT MENU-READY`**, hash menu stable `7a70d304`. Aucune erreur `Guru Meditation`, `panic`, WDT, `FAIL-HEAP`, `HEAP-POST-REJECT`.
- **Régression sonore #415 vérifiée dans ce build combiné** : `M_STALKS.wav` `PRESTART ready=1 ... failClosed=0` au START puis au LOAD ; post-ring LOAD **`heap8=48568 largest8=31732`**, ring 16 384 B ; **les 5 arrêts de pistes `FINAL` ont `underruns=0 recoveries=0`**, aucun `audibleSfxDropped`, `queueOverflow` ou `sfxRejectedTrack`, et 2 EXIT propres. On relève sur les deux `M_STALKS` `gapsOver90us=1` chacun mais `gapsOver500Ms=0` et aucune rupture comptabilisée. Aucun résultat d'écoute humaine indépendant du retour utilisateur.

### Deux observations de finition, hors changement ARCH-RC24

**SFX première arme : [issue #419](https://github.com/Kharn27/DoomRPG-RE/issues/419).** Au ramassage Shotgun (tile659) : `WEAPON-HELP firstAcquire=yes` → `PUBLISH resource=5060` → `SFXP2 DEFER reason=pack-lease-open` ; son `SFXP1 MIX id=5060` **seulement après `DIALOG CLOSE ... packClosed=yes`**. Ce n'est pas un SFX perdu mais un SFX décalé par l'exclusivité de la ressource SD/PAK. Même schéma lors d'autres premiers pickups d'armes. Corriger en milestone audio séparé et sans relecture concurrente du SD.

**Réactivité/police : [issue #420](https://github.com/Kharn27/DoomRPG-RE/issues/420).** Retour utilisateur : légèrement moins réactif. Comparaison indicative des **48 `RA2B FRAME` instrumentées par log** : avant police SD active (RC23 `platformio-device-monitor-261121-122913.log`) médianes `totalUs=98,51ms`, `hudUs=1,27ms`, `presentUs=39,14ms` ; avec police déjà présente sur AUDIO #415 `platformio-device-monitor-261121-143238.log` : `102,20/2,42/39,49ms` ; RC24 : `101,71/2,40/39,51ms`. Appariement par poses x/y/angle : RC23→RC24 **+3,30ms** de médiane `totalUs` sur 20 poses ; #415 avec police→RC24 **+0,15ms** sur 19 poses. Indice d'un coût déjà présent avant RC24, **pas** A/B isolé et **pas** preuve que la police en est la seule cause ; rendus/cache/actions différents. **880 messages `FONTSD ACTIVE`** dans ce long log ne signifient pas 880 `SD.open` ; `esp_native_font_sd.cpp` garde un petit handle persistant hors suspension PAK et lit des ranges. Ne pas optimiser `PlatformVideo_present()` à l'aveugle.

### Périmètre non couvert

**Aucun CHANGEMAP / WAIT_STATS / LEVEL UP déclenché** dans cette capture ; les filtres de ces owners sont couverts par oracle C/mutants, pas par une preuve pixels matériels dans ce log. Pas de comparaison visuelle pixel-perfect originale, toutes cartes, LOAD répétés ou endurance multi-heures, ni test de faute/OOM forcée. Le dump ne contient pas l'identifiant SHA du binaire flashé. Les observations #419/#420 ne justifient pas de réinjecter un GNU wrapper ni de retoucher la façade RC24.

## Verdict et clôture

**ARCH-RC24 : PASS CYD borné de la suppression du dernier GNU wrapper DoomRPG production**, par scénario joueur vérifié ci-dessus, plus **double CI code combiné SUCCESS** et inventaire des quatre vrais ELF. Depuis ce test, **gel du code RC24** ; commits de clôture **documentation seulement**, diff post-hardware et double CI sur HEAD documentaire à confirmer. La PR #414 peut être marquée Ready for review après ces contrôles, mais **jamais fusionnée dans `main` sans accord explicite**. Les deux pistes #419/#420 suivront leur propre frontière.



---

<a id="record-50c19be5291f8d05"></a>

**Retained source:** `ESP32/MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md:1`

# PR #248 — orientation matérielle native configurable (PASS classic CYD, 3 novembre 2026)

## Lignée, frontière et gel

Repo `Kharn27/DoomRPG-RE`. Vrai `main` après merge #246 : `653cae0695bc0a9cabd6fa12cfa31cfde0147764`. **Une seule branche** `agent/esp32-native-display-orientation`, **une seule PR** [#248](https://github.com/Kharn27/DoomRPG-RE/pull/248), créée Draft. **HEAD code et fixtures soumis au test réel : `c2e4340acc5fd6aed071afe66dab835595beddf3`**. La présente clôture ne modifie **que la documentation**. L'utilisateur réalisera lui-même le merge ; aucune fusion automatique.

Objectif atteint pour le périmètre observé : retourner physiquement le classic CYD de 180° avec la même interface logique 160×120, sans faire connaître la rotation au renderer Doom RPG, aux événements, au gameplay ou aux sauvegardes.

- `ESP32/src/platform_video.cpp` est seul propriétaire de `TFT_eSPI::setRotation(1/3)` : NORMAL=1, INVERSE=3 ; validité des dimensions **320×240**, retour à l'ancienne rotation si dimensions erronées, reprovisionnement du gamma inversé ILI9341, RGB565 inchangé. Le framebuffer logique **unique** reste 160×120 RGB565 = **38 400 octets**, présentation nearest-neighbor ×2, aucune image de retournement supplémentaire.
- `ESP32/include/esp_native_orientation.h` expose un domaine borné (0 NORMAL / 1 INVERSE), l'état matériel est publié par le propriétaire vidéo, et le tactile n'a pas de copie indépendante. `ESP32/src/platform_input.cpp` calibre les valeurs XPT2046 comme en rotation 1 puis applique **une seule fois** `x=319-x`, `y=239-y` en INVERSE, en amont de toutes les zones tactiles normales. Les tests hôte couvrent les quatre coins et le centre.
- La configuration microSD existante `/DoomRPG-ESP32.cfg` garde la longueur **12 octets** et le magic `DRCF`. Le codec v2 réutilise l'octet 6 pour l'orientation, garde le checksum FNV-1a des huit premiers octets, refuse versions, réservés, valeurs, longueurs et checksums invalides. Les records **v1** valides sont chargés avec la luminosité d'origine et l'orientation NORMAL, sans écriture automatique au boot. Nouvelle écriture v2 seulement sur sauvegarde d'un réglage. Le propriétaire SD conserve fichier temporaire, backup, promotion et vérification de lecture. Le menu sauvegarde **avant** de changer le TFT, avec rollbacks en cas d'échec matériel/redraw.
- Dans Options, l'ancienne carte inactive INPUT devient **ORIENTATION**. Le sous-menu natif **BACK / NORMAL / INVERSE** est tactile, redessiné dans le rail droit protégé, sans BSP, PAK lu à nouveau, rendu desktop ni modification de la carte. LUMINOSITE et SOUND restent à leurs places fonctionnelles respectives.
- Hors périmètre et inchangés : BSP / `EspMapRuntime` / RNG, PAK, architecture native, combat, framebuffer, réglages de rendu du monde, SAVE V11, audio différé ; `shapeData==NULL` et `mediaTexels==NULL`.

## CI du code réellement testé

**Deux GitHub Actions SUCCESS**, chacune **78/78 étapes** sur le SHA `c2e4340acc5fd6aed071afe66dab835595beddf3` :
- [push run #41545911114](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545911114)
- [PR run #41545920057](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545920057)

Les tests hôte incluent codec v1/v2, corruption FNV/version/octet réservé, taille exacte, valeurs non supportées, coins/centre tactiles, SD simulée (incomplète, échec write/promote, backup, rollback, reboot), et contrats des menus. Les **trois** firmwares `esp32-cyd` normal / `esp32-cyd-bringup` / `esp32-cyd-trace` compilent. Aucun build local non exécuté n'est revendiqué.

## Retour hardware normal `esp32-cyd` — PASS ciblé

Le 3 novembre 2026, l'utilisateur a fourni trois extraits Serial du vrai **ESP32-2432S028R classic CYD sans PSRAM** : parcours START/EXIT dans la nouvelle orientation, reboot, puis chargement V11/combats/EXIT. Son verdict : **« Pour l'instant ça marche bien… Les commandes répondent toujours et au bon endroit »**, **« C'est bien conservé après le boot »**, puis **« Pour moi c'est ok »**.

Au **reboot**, témoin direct et fort de la persistance :
```text
[TFT] Ready, physical size=320x240 diagnostics=disabled
[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes
[ORIENTATION] SET NORMAL->INVERSE rotation=3 physical=320x240 framebuffer=untouched gamma=preserved
[BACKLIGHT] SET percent=100 duty=255/255 gpio=21 frame=untouched gameplayRng=untouched
[NATIVECONFIG] LOAD source=primary result=valid version=2 bytes=12 brightness=100 orientation=INVERSE primary=valid write=no
```
L'utilisateur confirme visuellement le retournement et la correspondance des touches. Les logs du parcours montrent que les commandes `FORWARD`, `TURN_LEFT/RIGHT`, `STRAFE_LEFT`, `SELECT`, `MENU`, les dialogues 8/26 avec avance/fermeture et reprise opcode19, les portes, le HUB et `EXIT` passent par les mêmes zones logiques. Ces résultats valident la correction tactile **en pratique** sur les scénarios parcourus ; ils ne constituent pas un relevé systématique pixel par pixel des quatre coins.

**START depuis l'intro** : `/intro.bsp` Entrance, CRC `623f34e4`, arène compacte `14095 B` / `c3882516`, première frame `71ca7465`. Caisses (dont **piège déclenché** : `CRATETRAP` 3 frames, blast 15, joueur HP 30→12 et armure 12→0), ressources avec flash blanc pulsé, dialogues events 88/89/79 et aide Fire Ext, porte275 (fermeture différée après tour), HUD et HUB/EXIT. Log `[RESIDENTRESET] ... released=18008 ... empty=1`, `[SYSEXIT] MENU-READY frame=0f2c9fc3`, sans sauvegarde de partie intempestive.

**LOAD V11 existant slot04** : fichier 5604 B ; reprise exacte des FNV monstres/topologie/positions/activation **`beaeaccc/50e16fe3/e2a9d90a/df419482`**, porte113, Malwrath sprite322 (HP 11→7→3→0) et trois ripostes triples projectile204 dont les animations se terminent avant les commits de dégâts ; drop puis pickup et secret event15 **+5XP** ; changement d'arme par HUB, interaction/retour, `[RESIDENTRESET] ... released=18008 ... empty=1` et second menu `frame=0f2c9fc3`. Pas de nouvelle écriture SAVE V11 dans ces extraits.

**RAM réelle** : boot `Render=1228 Game=0 Canvas=44 Total=2032 B`, `[CORE] used=2196 B`, `PSRAM=0`, PAK=241, framebuffer 38400 B. Menu au reboot `heap8=153264`, gameplay START après cache `heap8=112784 largest8=86004`, LOAD après cache `heap8=112172 largest8=86004`. Deux `[RAMBUDGET] ... advisory=HEADROOM_OK`; `shapeData=0x0`/`mediaTexels=0x0` aux frontières relevées. Retour menu propre sans fuite manifeste dans ces séquences. Pas de preuve de benchmark A/B de performance.

Les diagnostics `NATIVEFRAME BOUNDARY-INLINE` et le décalage x des traces du projectile204 `pos=1073743664` sont **antérieurs à #248** et restent hors périmètre, sans régression d'orientation établie. Aucun crash, WDT ou panic dans les extraits. Le son reste backend silent, non testé.

## Limites de preuve et clôture

**PASS hardware ciblé** sur rotation INVERSE + tactile en jeu + persistance reboot + compatibilité V11 + invariants natifs. Le retour de l'utilisateur confirme l'UX. **Pas d'affirmation** de test matériel séparé du retour INVERSE→NORMAL, de l'import d'un véritable ancien fichier v1, de corruption SD volontaire ni d'endurance ; ces cas disposent de tests hôte, pas de témoin CYD dédié dans ce retour. Ce PASS n'implique ni pixel parity exhaustive ni validation de toutes les cartes.

**Code gelé : `c2e4340acc5fd6aed071afe66dab835595beddf3`**. Après réception du PASS matériel, seules les trois sources de documentation `ESP32/PORTING_STATUS.md`, `ESP32/DOCUMENTATION.md` et le présent rapport doivent être modifiées. Contrôler que le diff de clôture est docs-only et que la CI du nouveau HEAD demeure verte avant de convertir **la même PR #248** de Draft en Ready for review. **Ne jamais merger dans main**.



---

<a id="record-cc0d42d448a20549"></a>

**Retained source:** `ESP32/MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md:1`

# SDL-A — Shim SDL indexé permanent : PASS matériel classic CYD

**Date : 9 novembre 2026.** Issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), PR [#270](https://github.com/Kharn27/DoomRPG-RE/pull/270). **Code et tests exécutés sur matériel : `16c6a00dda69ac6db1de4c585361576d87e18e8d`**, branch `agent/esp32-sdl-shim-permanent`, base originale `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`.

## Propriété et frontière

Le fichier permanent `ESP32/src/esp32_sdl.cpp` contient **exactement** le résultat effectif des cinq substitutions auparavant effectuées dans `ESP32/scripts/build_engine.py` : structure `SDL_Texture` indexée, adoption zero-copy `SDL_CreateTextureFromSurface`, `SDL_DestroyTexture` propriétaire des pixels/palettes, rejet des updates indexés dans `SDL_UpdateTexture`, décodage de pixels 1/4/8 bpp à l'échantillonnage dans `SDL_RenderCopy`. La comparaison complète entre ancien résultat généré et source permanent donne une **identité du texte des 26 047 caractères**. Ce n'est pas un retrait d'ABI SDL : les fonctions liées restent volontairement présentes.

PlatformIO compile le source permanent directement dans `ESP32/src` ; aucun `env.BuildSources` ou patch Python pour le shim ne subsiste. Le pré-script conserve les gardes desktop et supprime les copies/objets SDL périmés d'un build incrémental. Gameplay, PAK, natif 3D, input, présentateur et états de sauvegarde inchangés par SDL-A.

## Vérification logicielle

CI [GitHub Actions #42533716705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42533716705) **SUCCESS** pour `16c6a00d…` : test hôte compilant et exécutant la vraie source permanente, corpus 1/4/8 bpp, palettes et conversion RGB565, transparency magenta, modulation, clipping/scaling, transfert Surface→Texture, libérations comptées, OOM et refus des mises à jour indexées. Tests hôte préexistants conservés.

Les trois configurations ont compilé en CI (c'est une preuve logicielle, **seul `esp32-cyd` normal est validé matériellement**). L'audit `compiledb` n'admet que la source permanente ; absence de source/objet généré. Les trois ELF ont exactement **19 fonctions SDL liées / 1 547 octets symboliques**, comme la baseline `main`. Par rapport à cette baseline, RAM statique suivie **0 octet de différence** pour chaque profil, sections chargées **0 octet normal**, **0 octet bringup**, **+4 octets trace (.flash.text)**. Taille des fichiers .bin inchangée ; les fichiers ELF bruts diffèrent de −88 / −88 / −76 octets (normal / bringup / trace). Aucun gain RAM, latence ou fluidité revendiqué.

## Rapport Serial du vrai classic CYD

**Fichier : `device-monitor-261109-001903.log`**, **1 683 lignes**, 190 944 octets sur disque, capturé sur l'environnement **normal `esp32-cyd`**. Boot : ESP32-D0WD-V3 240 MHz, flash 4 Mo, PSRAM 0, `Render=144 Game=0 Canvas=44 Total=948` (preuve que le test couvre la baseline antérieure à #268, et non le nouveau `Render=120`). Le framebuffer unique est `160x120 RGB565, 38400 bytes`, présentation nearest x2 en 320x240. PAK natif de 241 entrées, textures adoptées 4 bpp compactes observées 9 fois.

Parcours observés : OPTIONS→VIDEO (orientation, luminosité, thème, retour), HELP (défilement complet 77 lignes, pages avant/arrière et retour), START→intro→Entrance, portes à 4 frames et fermeture différée, caisses/loot, dialogues 8 et 26 avec reprise opcode19, HUD et mouvement/tours. EXIT via HUB/SYSTEM retourne au menu ; LOAD V11 slot04 Entrance restaure carte/script/lignes/monstres/topologie/positions/activation. Combat Malwrath sprite322 : 3 attaques player (HP ennemi 11→7→3→0), 2 ripostes multi-projectiles et commits dégâts joueur, death/corpse. Deuxième EXIT retourne au menu.

**Contrats :**
- `HEADROOM_OK` **2 fois** ; `largest8=86004` en jeu ; marges 8-bit signalées 51 132 et 50 320 octets.
- `RESIDENTRESET empty=1` **2 fois**, chaque reset libérant 18 008 octets selon les logs ; `SYSEXIT MENU-READY` **2 fois** ; heap8 menu après EXIT = 153 600.
- `shapeData=0x0` et `mediaTexels=0x0` aux étapes de chargement et teardown ; pas de ZIP runtime ou de gros cache de textures introduit par SDL-A.
- Aucune panic, WDT, corruption déclarée ou échec de rendu dans le fichier. Les témoins `[NATIVEFRAME] BOUNDARY-INLINE` apparaissent 6 fois ; ils ne sont pas corrigés ni attribués à SDL-A.

**Verdict : PASS matériel ciblé SDL-A** pour le firmware normal testé, avec retour utilisateur : « Si c'est ok, tu peux documenter puis fusionner et continuer ». Le log ne démontre pas la fidélité pixel-perfect exhaustive, la latence comparative A/B, ni le fonctionnement combiné avec le `main` avancé par #268. Ne pas extrapoler au bringup/trace matériel.

## Clôture et suite

Après ce test, **aucune modification fonctionnelle SDL-A** : commits de clôture documentaires seulement ; l'intégration éventuelle de nouvelles évolutions `main` doit rester identifiée séparément du SHA flashé. Fusion de #270 explicitement autorisée par l'utilisateur. La prochaine étape est SDL-B (code dormant/stubs), **sur une nouvelle branche créée depuis le SHA exact du `main` réellement fusionné** ; pas de SDL-C et pas de retouches fonctionnelles SDL-A dans cette clôture.



---

<a id="record-38494940bf175e71"></a>

**Retained source:** `ESP32/MILESTONE_PR271_SDL_B1_DEAD_CONTROL_STUBS_CYD_PASS.md:1`

# SDL-B1 — Retrait de huit stubs SDL fenêtre/manettes : PASS CYD normal

**Date : 9 novembre 2026.** Suivi [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [PR #271](https://github.com/Kharn27/DoomRPG-RE/pull/271), base exacte **`main=c9dc7a289bd932492f9cfcf1d54241168c7e0849`** (SDL-A fusionné). **Firmware au SHA `a77a31af57a401cdc7fa7005e21d82c0ee73ad26` réellement testé sur le classic CYD**, profil normal `esp32-cyd`, sans PSRAM.

## Périmètre et justification

Suppression **uniquement** des définitions dans `ESP32/src/esp32_sdl.cpp` et déclarations ESP32 dans `ESP32/include/SDL.h` de huit API de compatibilité jamais liées dans les ELF : `SDL_SetHint`, `SDL_ShowCursor`, `SDL_SetWindowFullscreen`, `SDL_NumJoysticks`, `SDL_IsGameController`, `SDL_GameControllerRumble`, `SDL_HapticRumblePlay`, `SDL_HapticRumbleStop`. Pas de modification des 19 symboles SDL réellement liés, des pixels indexés 1/4/8 bpp, du format RGB565, du PAK, des overlays, du traitement vidéo, du gameplay, de l'audio intent, des sauvegardes ou du desktop/oracle.

Le nouveau garde `ESP32/test/sdl_dead_control_stubs_host.py` vérifie l'absence de ces huit appels/définitions dans **350** sources et headers ESP32, tout en vérifiant la présence des API image/texture/blit/present et le framebuffer natif. Le vrai test hôte compilé de SDL-A reste actif.

## Gate logicielle

[GitHub Actions #42535863933](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42535863933) : **SUCCESS**. Test `SDL-B PASS retired 8 never-linked control/window/haptic stubs, no users across 350 native C/C++/headers`; test réel du shim 1/4/8 bpp et de ses propriétaires PASS ; firmware **`esp32-cyd` SUCCESS**, plus builds auxiliaires en CI uniquement (pas de flash physique de bringup ni trace). Contrôles compiledb et ELF : **19 symboles SDL liés / 1 547 octets de corps symboliques**, identiques à la baseline SDL-A ; aucune régression de compilation. Ne pas attribuer à SDL-B seul les deltas des sections de la CI héritée, dont la baseline prédatant l'intégration de #268. Les huit stubs n'étaient déjà pas liés : **aucune économie de RAM/flash ni gain FPS revendiqués**.

## Gate matérielle — log utilisateur complet

**`device-monitor-261109-010645.log` : 1 787 lignes, 215 533 octets**, profil `esp32-cyd` normal. Boot ESP32-D0WD-V3 (240 MHz), **4 Mo de flash, PSRAM 0**, structures `Render=120 Game=0 Canvas=44 Total=924 B`, framebuffer partagé `160×120 RGB565 = 38 400 B`, présentation `320×240` nearest x2, PAK 241 entrées. Plusieurs `[SDL] Adopt packed indexed texture` 4 bpp sur écran menu/HELP et intro ; absence de `shapeData/mediaTexels` dans les chargements et après reset (`0x0` à chaque témoin).

Séquence réellement observée :
1. Menu→HELP (77 lignes, défilements et retour), puis START, intro native, carte Entrance, mouvements/rotations/strafe, caisses→armure, porte 275 avec fermeture différée, dialogues 8/26 et reprise d'event opcode 19, pickups, HUD ; HUB/SYSTEM→EXIT confirmé, retour au menu.
2. LOAD V11 **slot04 Entrance** : restauration exacte des états resources/script/lines/topology/position/activation et monstres ; porte113 quatre frames ; Malwrath sprite322, deux coups joueur `hp=11→7→3`, ripostes avec **4 séquences de trois projectiles** et résolution différée ; 4 drains `[MALWRATHPROJECTILE] CLEAR`. Dernier coup mortel du Malwrath : **mort du joueur**, `[PLAYERDEATH] READY`, menu de mort puis `[DEATHMENU] DISPATCH action=RETRY` → session neuve Entrance. Ce scénario **teste aussi la voie de mort et RETRY**, pas une troisième sortie menu.
3. Jeu après RETRY : armes, mouvements, HUD/HUB puis EXIT confirmé, retour au menu exact.

**Invariants stricts :** `HEADROOM_OK` **3×** (marges heap8 51 356, 50 540, 51 356 B par session), `largest8=86 004` en jeu, `RESIDENTRESET empty=1` **3×**, chaque `released=18 008 B`, `SYSEXIT MENU-READY` **2×**, menu FNV `e687f0c7` pour chaque EXIT, heap8 menu post-EXIT **153 824 B**, `shapeData=mediaTexels=NULL`, aucun `panic` / `Guru Meditation` / WDT / FAIL / ERROR détecté. Les rares `[NATIVEFRAME] BOUNDARY-INLINE` sont des témoins diagnostics déjà connus, sans conclusion de correction. Pas d'essai de pixel-perfect global ni de comparaison de latence A/B.

## Verdict / suites

**PASS matériel SDL-B1**, pour le **code effectivement flashé à `a77a31af…`**. Accord explicite utilisateur : « Si c'est ok tu fusionnes et tu continues ;) ». Aucun changement fonctionnel après ce PASS ; seules les documentations et métadonnées de clôture sont ajoutées avant fusion. **Ne pas cocher SDL-B entier dans l'issue #269 : ce n'est que le premier sous-jalon B1.** Suite : créer une nouvelle branche `agent/*` depuis le vrai SHA de `main` après fusion ; petit retrait SDL-B2, ciblé et fail-closed, puis CI et gate matériel normal indépendante.



---

<a id="record-9a91381452039953"></a>

**Retained source:** `ESP32/MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md:1`

# SDL-B2 — Retrait du diagnostic plein écran SDL : PASS matériel classic CYD

**Date : 9 novembre 2026.** Issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [PR #274](https://github.com/Kharn27/DoomRPG-RE/pull/274), base initiale exacte **`main=392173acc21878dfbbb45fa92100c4ae42d4c34d`** après SDL-B1. **SHA de code de la PR transmis pour le flash : `e0b19cd96bc2a053b86cf2a22cbf2889722bf9e2`.** Le journal matériel ne fournit pas de SHA logiciel embarqué : l'association du firmware flashé à ce commit repose sur le parcours de test utilisateur, pas sur une attestation cryptographique du log.

## Frontière et propriété

Retrait de **`Esp32Sdl_showTestPattern()`**, de ses deux helpers de cercle `SDL_RenderDrawCircle()` et `SDL_RenderDrawFillCircle()` dans `ESP32/src/esp32_sdl.cpp`, et de la déclaration dans `ESP32/include/esp32_sdl_platform.h`. Une référence dormant derrière `#if DOOMRPG_ESP32_SCREEN_DIAGNOSTICS` dans `ESP32/src/main.cpp` est aussi retirée ; ce macro vaut 0 sur le firmware normal. Le direct-TFT diagnostic restant n'est pas modifié. Les éléments supprimés étaient **absents de l'ELF normal**. Le patch de code retire **64 lignes** du TU SDL, ajoute de courts commentaires, et ne modifie aucune primitive SDL encore liée (blit 1/4/8 bpp, textures/palettes, rectangle/ligne, clip, present), le framebuffer RGB565, le PAK, le moteur native gameplay ou l'oracle desktop.

Le test fail-closed `ESP32/test/sdl_dead_demo_pattern_host.py` vérifie **350** sources C/C++ et en-têtes natifs, bloque les déclarations et appels résiduels aux trois symboles, et garde les fonctions SDL actives et les chemins de propriété indexée. Il a d'abord détecté l'appel dormant dans `main.cpp` puis a été conservé strict après correction, sans exception permissive.

## Gate logicielle

CI push [#42539941992](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539941992) **SUCCESS**, CI pull request [#42539946603](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539946603) **SUCCESS**. Test SDL-A réel en C++, garde SDL-B1, garde SDL-B2 et tests hôte natifs : PASS. Build normal `esp32-cyd` SUCCESS, compiledb et audits ELF PASS. Builds auxiliaires bringup/trace en CI seulement ; aucun test matériel exigé. **19 symboles SDL toujours liés**, corps symboliques **1548 octets** contre 1547 dans la référence SDL-A historique ; RAM statique suivie inchangée. Le delta `loaded_sections=-300 B` est mesuré contre un **ancien** baseline SDL-A, pas une preuve d'économie imputable à B2 ; pas de gain FPS/RAM/flash revendiqué.

## Gate matérielle — Serial utilisateur

**`device-monitor-261109-013402.log` : 1 432 lignes, 171 117 octets, normal `esp32-cyd`, sans PSRAM**. Démarrage ESP32-D0WD-V3 240 MHz ; **4 Mo flash** ; structures `Render=112 B Game=0 Canvas=44 Total=916 B` (incluant le retrait Render #272 sur `main`). Framebuffer logique `160×120 RGB565` 38 400 octets, affichage 320×240 nearest x2. Sept entrées `[SDL] Adopt packed indexed texture` 4 bpp, ownership compact actif.

Séquence réellement constatée :
1. Menu principal → OPTIONS → VIDEO → THEME et changement de thème `1→0` persisté `/DoomRPG-ESP32.cfg`, BACK → START → intro native complète (`FINAL-CONTINUE`), Entrance.
2. Déplacements/rotations/strafe, destructions de caisses et pickups, portes `275` ouvertes/fermées et animations bornées, dialogues **opcode 8** events 88 et 89 avec resume **opcode 19**, dialogue d'entrée **opcode 26** event79, aide de première obtention d'arme, HUB puis EXIT propre.
3. MENU → LOAD V11 `slot04` (5604 B) : ressources/états scripts/lignes/crates/monstres/position/topologie/activation restaurés, Entrance reprise, portes `113`, Malwrath `sprite=322`. Deux probes de riposte triple projectile `logical=204` terminés via `[MALWRATHPROJECTILE] CLEAR` et `[MONSTERRETAL] COMMIT`, trois coups joueur `hp=11→7→5→0`, mort ennemie/unlink, dégâts visuels. Exploration/loot et second HUB → EXIT propre.
4. Le log **ne montre ni ouverture HELP ni mort du joueur / RETRY** sur ce run : ne pas prétendre ces chemins testés sous SDL-B2.

**RAM et nettoyages :** **2× `[RAMBUDGET] ... advisory=HEADROOM_OK`**, marges heap8 **51 836 et 51 024 B** au-delà de `total8Target=57 344`; `largest8=86 004` en jeu ; **2× `[RESIDENTRESET] ... released=18008 ... empty=1`**, **2× `[SYSEXIT] MENU-READY ... resident=empty`**, frame FNV `1945fafa` à chaque sortie, heap8 menu **154 304 B**, dernier `[ALIVE]` stable à 122 243 ms. `shapeData=0x0`, `mediaTexels=0x0` sur tous les témoins ; aucune panic, WDT, abort, erreur ou OOM détectée. **Quatre `[NATIVEFRAME] BOUNDARY-INLINE`** diagnostiques connus dans le log ; aucune attribution à B2 ni validation globale pixel-perfect.

## Verdict

**PASS CYD normal SDL-B2.** Aucun changement du code exécutable après le test ; clôture uniquement documentaire. Utilisateur a donné l'autorisation explicite de documenter, fusionner puis continuer. Ce PASS prouve les séquences ci-dessus, **pas** un gain mémoire ni la parité de chaque pixel, et **pas** un test matériel bringup/trace. Le retrait SDL-B se poursuit par petits sous-jalons sur une branche neuve dérivée du SHA réel de `main` après fusion.



---

<a id="record-9be3df9915397096"></a>

**Retained source:** `ESP32/MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md:1`

# SDL-B3 — Retrait des entrées SDL rectangle-contour et integer-scale : PASS CYD normal

**Date : 9 novembre 2026.** [Issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [PR #276](https://github.com/Kharn27/DoomRPG-RE/pull/276), **base exacte `main=99179777b227c3738f3bc6f72359f81e621ec511`** (SDL-B2 fusionné). **Code transmis pour flash : `d7151e59fa6a02792aceb9a10aa17f89e60efde7`**. Le log Serial n'inclut pas d'empreinte firmware, donc le lien avec ce SHA est celui de la procédure de flash utilisateur, non une attestation cryptographique embarquée.

## Frontière technique

Suppression uniquement de deux entrées dormantes ESP32 : `SDL_RenderDrawRect` (contour calculé à partir de quatre appels à la primitive ligne) et `SDL_RenderSetIntegerScale` (no-op retournant 0), avec leurs prototypes dans `ESP32/include/SDL.h`. Les primitives réellement utilisées `SDL_RenderDrawLine`, `SDL_RenderFillRect`, `SDL_RenderCopy`, `SDL_RenderSetClipRect`, `SDL_RenderPresent`, gestion des textures indexées 1/4/8 bpp, palettes/colorkey et `PlatformVideo` nearest ×2 restent inchangées. Rien dans le PAK, BMP runtime, gameplay natif, allocations persistantes, scripts ou oracle desktop.

Le garde fail-closed `ESP32/test/sdl_dead_render_helpers_host.py` vérifie que **350** fichiers sources/headers natifs n'appellent ni ne déclarent les deux symboles, et que les primitives actives, l'ownership indexed texture et l'appel `PlatformVideo_present()` sont conservés. L'audit compilé `sdl_shim_build_ownership_host.py` a aussi été étendu : les deux fonctions doivent être **absentes de l'ELF candidat et du baseline historique SDL-A**, dans chacun des trois profils, sans variation des ensembles de symboles réellement liés.

## Gate logicielle

**Push CI [#42542096950](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542096950) SUCCESS et PR CI [#42542138823](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542138823) SUCCESS.** Guard SDL-B3 350 fichiers PASS, SDL-A réel C++/tests hôte/guards B1-B2 PASS, `esp32-cyd` normal compilé et audité. Auxiliaires bringup et trace compilés et audités en CI seulement ; aucun test hardware exigé. **19 fonctions SDL liées**, **1548 octets de corps symboliques** contre 1547 octets dans **l'ancien** baseline SDL-A, delta RAM statique suivi **0**. Delta sections chargées `-332 B` sur `esp32-cyd` **vs ce baseline historique SDL-A** : non attribuable à SDL-B3 isolément ; aucune économie flash/RAM ni accélération FPS revendiquée, fonctions déjà non liées.

## Gate matérielle : `device-monitor-261109-020247.log`

**1 432 lignes / 174 227 octets** (journal commence à `[ALIVE] uptime=15003ms`, **pas de boot initial capturé**). Cycle `esp32-cyd` normal sur classic CYD sans PSRAM, observé après mise sous tension.

- MENU → OPTIONS → VIDEO → BACK → MENU ; HELP natif 77 lignes, boutons PAGE-DOWN (0→7→14→21) et PAGE-UP (21→14→7→0), retour natif menu ; assets `[SDL] Adopt packed indexed texture` visibles sur HELP et intro, propriétaire PAK préservé.
- START → intro narrative native → `FINAL-CONTINUE` → libération complète de l'intro `recovered=34068` → carte `/intro.bsp` Entrance (CRC `623f34e4`, arena `14095 B`) ; mouvements/rotations/strafe, destruction de caisse, armures/medkit/munitions, arme `Fire Ext` avec aide autonome, porte 275 (ouverture/fermeture animées), dialogues `EV_DIALOG=8` events 88 et 60, `EV_DIALOGNOBACK=26` event79, `EV_NEXTSTATE=19` en reprise ; event60 `show=1`, petit snapshot de topologie `2408 B`.
- HUB et EXIT n°1 sans sauvegarde automatique → menu ; LOAD V11 slot04 **5604 B**, ressources + script/lignes/caisses/automap/monstres/topologie/positions/activation restaurés, reprise carte, changement d'arme, porte 113.
- Malwrath `sprite=322`, `subtype=6` : **trois** `MALWRATHPROJECTILE CLEAR` (probes 1, 2, 3), **trois** `MONSTERRETAL COMMIT` jusqu'à `HP 34→28→22→5`, dégâts visuels/pain sprite 184 et bordure rouge ; **quatre** tirs joueur `MONSTERCOMBAT COMMIT` `hp 11→8→6→4→0`, mort avec corps/unlink et `xp=6`. EXIT n°2 et menu stable.
- **2× `[RAMBUDGET] ... advisory=HEADROOM_OK`**, marges `heap8=52040` et `51228` au-dessus du target de `57344`. Bloc libre maximal pendant jeu `largest8=86004` ; **2× `[RESIDENTRESET] ... released=18008 ... empty=1`** ; **2× `[SYSEXIT] MENU-READY`** FNV `1945fafa` ; dernier `[ALIVE]` `uptime=118166ms heap8=154508 largest8=110580`. `shapeData=0x0` / `mediaTexels=0x0` sur les points de contrôle. Pas de panic/WDT/abort/corruption/erreur d'allocation observé.
- **Sept** `[NATIVEFRAME] BOUNDARY-INLINE` (deux `logical=15`, cinq `logical=49`) ; diagnostics existants et sans échec de session associé dans ce log. **Leurs causes et la parité pixel-perfect générale ne sont pas établies par SDL-B3.** Pas de test de mort du joueur ou de sauvegarde écrite pendant cette capture.

## Verdict / publication

**PASS matériel normal SDL-B3**, avec les limites ci-dessus. Suite au log utilisateur et à son autorisation explicite, documentation du jalon après test : ce rapport + `PORTING_STATUS.md` + `DOCUMENTATION.md` ; **les commits qui suivent le SHA matériel sont docs-only**. La fusion attend la vérification CI post-documentation et l'état `main` actuel. Le prochain jalon doit repartir du SHA GitHub de `main` après fusion, pas d'un ancien souvenir.


---

<a id="record-e14a7fb983605925"></a>

**Retained source:** `ESP32/MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md:1`

# SDL-B5 — retrait des façades clavier / boîte simple : PASS matériel classic CYD

**Date : 9 novembre 2026** · [PR #281](https://github.com/Kharn27/DoomRPG-RE/pull/281) · [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269)

## Périmètre code exactement validé

- Base originelle de la branche : `main=797406ad4d121b3bdf60e9513acc67d8ce9e36bd`.
- Code candidat avant clôture docs-only : `9e0c2d66243ff94e47efec97cfee31fdbb19c1f3`.
- Deux seules entrées retirées du shim et du header ESP32 : `SDL_GetScancodeName` (libellé factice `CYD input`) et `SDL_ShowSimpleMessageBox` (facade simple inutilisée). **`SDL_ShowMessageBox` reste présent**, appelé par `DoomRPG_Error` depuis `ESP32/src/engine_stubs.c`. Le premier essai à trois suppressions a été rejeté en CI, puis corrigé avant flash.
- Invariants de B5 : aucune modification des chemins SDL actifs `SDL_GetError`, `SDL_RWops`, BMP/indexed 1/4/8 bpp, palette, colorkey, textures compactes, framebuffer partagé, `PlatformVideo_present`, PAK, gameplay ou desktop/oracle. Le retrait ne prétend pas supprimer le reste de SDL.
- Garde `ESP32/test/sdl_dead_ui_stub_host.py` sur 350 fichiers natifs C/C++/headers et contrôle positif du chemin `DoomRPG_Error → SDL_ShowMessageBox`. Audit ELF des deux symboles retirés sur baseline SDL-A historique **et** trois profils candidats : mêmes 19 noms `SDL_*` liés. **1548 octets symboliques candidat vs 1547 octets baseline historique** ; ces chiffres ne donnent pas un gain B5. Les écarts de sections/RAM par rapport au vieux baseline SDL-A englobent des changements concurrents de main.
- [CI push #42547816894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547816894) et [CI PR #42547821100](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547821100) : **SUCCESS** au SHA candidat `9e0c2d66` (firmware normal et auxiliaires en CI, seuls les tests matériels normal sont revendiqués).

## Preuve Serial : `device-monitor-261109-233353.log`

Fichier joint par l'utilisateur, **1547 lignes / 188056 octets**, commence par deux `[ALIVE]` à uptime 150/155 s avant une **nouvelle séquence ROM complète** `POWERON_RESET`, `ESP32-D0WD-V3`, 240 MHz, flash 4 MB, **PSRAM=0**. Aucune empreinte SHA firmware dans le Serial : l'attribution au code B5 suit la procédure de flash utilisateur, pas une comparaison binaire du log.

**Démarrage et affichage.** Un framebuffer `160×120 RGB565 = 38400 B` partagé avec la couche SDL, sortie `320×240` nearest-neighbor ×2 ; `Render_t=112 B`, `Game=0 B`, `DoomCanvas=40 B`, `shapeData=0x0` et `mediaTexels=0x0` aux points de contrôle. Initialisation PAK (241 entrées), BMP 4-bpp adoptés en textures indexées compactes et rendu menu FNV `1945fafa`.

**Session 1 : NEW / intro / Entrance.** Prologue exécuté et nettoyé (`INTRODISP recovered=34068`). BSP `/intro.bsp` CRC32 `623f34e4`, runtime immutable `14095 B`. Le joueur se déplace, tourne et strafe ; plusieurs caisses sont transformées ou retirées, medkit/armor/ammo ramassés, porte 275 ouverte puis refermée en animation différée, dialogue `EV_DIALOGNOBACK=26` événement 79 ouvert/fermé et `EV_NEXTSTATE=19` repris. Dialogue standalone d'aide et sortie au HUB. Premier `[RESIDENTRESET] ... released=18008 ... empty=1`, puis `[SYSEXIT] MENU-READY frame=1945fafa`.

**Après premier retour menu.** L'utilisateur ouvre HELP : `112` lignes, `7` visibles, pagination jusqu'au scroll maximal `105` ; retour natif MENU réussi. Le rapport **ne démontre pas de visite du sous-menu OPTIONS/VIDEO** dans ce run. Chargement du slot 04 V11 : `5604 B`, map Entrance, scripts, ressources, états monstres/topologie/position/activation restaurés.

**Session 2 : LOAD / Malwrath.** Sprite `322`, subtype 6. Trois séries complètes de **3 projectiles** chacune, chacune terminée par `[MALWRATHPROJECTILE] CLEAR`, suivies de trois `[MONSTERRETAL] COMMIT` ; HP joueur **34→28→21→16**. Trois attaques du joueur réduisent les HP Malwrath **11→7→3→0**, mort `death4→corpse2`, `xp=6`, pas de GIBFX déclenché dans ce cas. Porte et retour HUB/EXIT : deuxième `[RESIDENTRESET] released=18008 empty=1`, deuxième `[SYSEXIT] MENU-READY frame=1945fafa`. Pas de nouvelle écriture de sauvegarde (deux EXIT `saveWrite=no`).

**Mémoire, absence de panne.** Deux `[RAMBUDGET] ... advisory=HEADROOM_OK` : `margin8=30788` et `29976`, `marginDMA=71748` et `70936`; plus grand bloc 8-bit `61428 B` pendant gameplay post-cache, `86004 B` au menu. **2× RESIDENTRESET empty=1, 2× SYSEXIT MENU-READY**, pas de panic, Guru Meditation, abort, assert ni WDT. Les marqueurs `[ALIVE]` ne suggèrent pas de panne en session.

**Diagnostics hors périmètre.** Six `[NATIVEFRAME] BOUNDARY-INLINE` (logical 15 deux fois près de la fin, une fois initialement ; logical 49 trois fois) demeurent visibles ; diagnostic connu d'autres jalons, aucune preuve d'une régression causée par B5 ni de parité pixel-perfect totale. Pas de test death/RETRY, pas de démonstration d'OPTIONS/VIDEO et pas de benchmark A/B sur ce code. Le Serial ne peut pas exercer la route d'erreur fatale `DoomRPG_Error` sans provoquer une panne ; cette route est **protégée par la preuve source / CI**, pas matériellement déclenchée.

## Verdict et intégration

**PASS matériel ciblé SDL-B5** sur profil normal `esp32-cyd`. Les commits post-test sur la branche B5 doivent être **strictement docs-only**. Entre le SHA de code B5 et la clôture, `main` a évolué par d'autres PR indépendantes ; une éventuelle CI sur la combinaison ne prouvera pas que cette combinaison est déjà testée matériellement. Ne pas attribuer à B5 un gain RAM/ROM/FPS.

**Suite après fusion de #281** : vérifier le SHA exact de `main` et démarrer un jalon SDL indépendant depuis ce SHA ; ne pas retirer `SDL_ShowMessageBox` sans un chantier spécifique pour le chemin d'erreur fatal.



---

<a id="record-d9567093f452d000"></a>

**Retained source:** `ESP32/MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md:1`

# SDL-B6 — six façades utilitaires SDL dormantes : PASS classic CYD

**Date du test : 10 novembre 2026** · [PR #283](https://github.com/Kharn27/DoomRPG-RE/pull/283) · [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269)

## Code validé et frontière

- `main` de départ de cette branche : `91cdacae0ffd1856b57dc0b91d097f90ef71e01f`, après fusion B5 #281.
- **SHA exact du code B6 testé sur matériel selon la procédure utilisateur : `240877d291615657c7d8e344ad514bce3fbd7ab1`.** Le rapport Serial ne contient pas de SHA firmware embarqué ; cette attribution dépend du flash indiqué par l'utilisateur.
- Six seules façades ESP32 supprimées de `ESP32/src/esp32_sdl.cpp` et `ESP32/include/SDL.h` : `SDL_SwapLE16`, `SDL_SwapLE32`, `SDL_RWwrite`, `SDL_LoadBMP` (wrapper de chemin), `SDL_SetRenderDrawBlendMode`, `SDL_RenderClear`. Rien dans les fonctions SDL réellement liées. Conserver `SDL_LoadBMP_RW`, `SDL_RWFromMem/File`, `SDL_RWread/seek/close`, textures indexées 1/4/8 bpp, palette/color-key/modulation, `SDL_CreateTexture` RGB565 et `SDL_UpdateTexture` (exercés par le test permanent), `SDL_RenderCopy/Present`, framebuffer et `SDL_ShowMessageBox` pour `DoomRPG_Error`.
- Garde `ESP32/test/sdl_dead_utility_facades_host.py` : **352** sources/headers natifs inspectés ; commentaires C/C++ exclus des faux appels, les véritables déclarations/appels bannis, assertions de survie des chemins actifs. Le fichier propriétaire `esp_doomrpg_image_resources.c` est inchangé octet pour octet : son ancien `//loadedSurface = SDL_LoadBMP(fileName);` n'était pas un appel vivant ; `doomrpg_image_resources_host.py` garantit l'owner exact.
- Audit ELF : six noms absents dans les trois profils candidats ET baseline SDL-A historique, **19 fonctions `SDL_*` liées dans chaque profil candidat**, **1586 B symboliques candidat**, contre **1547 B baseline historique**. Les deltas contre un ancien main incluent des fonctionnalités natives concurrentes, et **ne constituent pas un coût ni un gain isolé de B6**.
- [CI push #42717122248](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717122248) et [CI PR #42717130955](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717130955) : **SUCCESS** au code `240877d2`. Builds `esp32-cyd` normal et profils auxiliaires, plus tests hôte. Les deux premières tentatives CI B6 ont échoué sur un commentaire / owner exact, corrigées **avant** ce test matériel.

## Preuve Serial : `device-monitor-261110-003400.log`

**2802 lignes / 342014 octets.** Boot ROM `POWERON_RESET` complet, ESP32-D0WD-V3 dual core 240 MHz, flash 4194304 B, **PSRAM=0**. PAK 241 entrées et framebuffer logique partagé `160×120 RGB565=38400 B`, sortie nearest-neighbor `320×240`. `Render_t=112 B`, `Game=0 B`, `DoomCanvas=40 B`. Invariants `shapeData=0x0` / `mediaTexels=0x0` répétés aux checkpoints.

**Menu et prologue** : Options est ouvert puis Back natif (retour FNV `3721ecf7`), HELP natif 112 lignes avec huit PAGE-DOWN jusqu'à scroll 56, retour natif, START avec intro texte/animation complète, disposal récupère **34056 B**, transition loading et map Entrance `/intro.bsp` CRC `623f34e4`, arena immutable `14095 B`. **Ni VIDEO, ni page HELP jusqu'à scroll105** ne sont visités durant ce rapport.

**Gameplay session 1** : nombreux mouvements/strafe/rotations, portes normales et secrètes, secret découvert (+5 xp), dialogue événements 79 et 60 (opcodes 8 et 26, resume 19, show/hide/unlock), armes, armor, health, ammo, `PICKUPMINI` `24×24` non bloquant. Combats natifs : sprites 220 et 264 tués, effets hit/gib et drop natif observés, dégâts et changement HP validés. EXIT via SYSTEM : `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=3721ecf7`.

**Gameplay session 2** : LOAD via UI depuis slot **04 V11 (5604 B)**, reprise Entrance. Malwrath sprite 322 : **trois ripostes à trois tirs**, HP joueur **34→27→23→17**, puis mort du Malwrath avec gib ; deuxième série de combats contre sprites 279 et 272, drops et pickup associés. Deuxième EXIT correctement rendu au menu, deuxième release **18008 B** `empty=1`.

**Comptages exacts de ce log** : 163 `RESIDENTGAMEPLAY QUEUE`, 75 `RESIDENTGAMEPLAY MOVE`, 8 `DIALOG OPEN` et 8 `DIALOG CLOSE`, **22 `PICKUPMINI START` / 22 END**, 10 `MONSTERRETAL COMMIT`, 7 `MONSTERCOMBAT COMMIT`, 4 `MONSTERDROP COMMIT`, 3 `GIBFX PAINT`. Deux `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK` avec **margin8=28376/27564 B**, marginDMA=69336/68524 B, `largest8=61428 B` durant gameplay, **deux** `RESIDENTRESET ... empty=1` et **deux** `SYSEXIT ... MENU-READY`. Pas de panic, Guru Meditation, watchdog, abort ni erreur fatale.

**Diagnostics suivis hors B6** : **10 occurrences** de `[NATIVEFRAME] BOUNDARY-INLINE` (logical15×7, logical49×3), déjà constatées avec d'autres jalons ; aucune preuve que B6 les crée, ni garantie de parité pixel-perfect. Ce rapport n'exerce pas l'erreur fatale `DoomRPG_Error` ni la séquence PLAYERDEATH/RETRY. Aucun nouveau benchmark A/B ni gain RAM/flash/FPS B6 ne peut être déduit de ce log.

## Conclusion

**PASS matériel ciblé pour SDL-B6 sur firmware normal `esp32-cyd`**. Conserver le SHA code matériel cité et rendre **strictement docs-only** les commits de clôture qui suivent. Des changements indépendants (PR #282 Root-D) sont entrés dans `main` pendant le test : avant de fusionner, intégrer ce vrai `main` et vérifier deux CI de combinaison ; ne pas prétendre que cette combinaison est elle-même physiquement testée. Après fusion, relire le SHA exact de `main` avant tout B7.



---

<a id="record-ad17363b7bc736c6"></a>

**Retained source:** `ESP32/MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md:1`

# SDL-B7 — retrait du décodeur BMP SDL redondant : PASS matériel classic CYD

**Date : 10 novembre 2026** · [PR #284](https://github.com/Kharn27/DoomRPG-RE/pull/284) · [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269)

## Frontière du code testé

- Base exacte de la branche : `main=0828a245b36762ccb1797da615cf152ffabd5691`, après [B6 #283](https://github.com/Kharn27/DoomRPG-RE/pull/283).
- **Code candidat B7 testé sur le vrai CYD selon le flash utilisateur : `07578e7d2bd9fcd5b6638164c5775f1f50493f0d`.** Le log ne contient pas de SHA firmware embarqué ; cette attribution résulte du parcours de test indiqué par l'utilisateur.
- Retrait **ESP32-only** de l'ancien `SDL_LoadBMP_RW` limité aux BMP 8 bits et de ses trois helpers privés `rwSeek`, `readLe16`, `readLe32` : **4612 octets de texte source** supprimés de `ESP32/src/esp32_sdl.cpp`, plus déclaration morte retirée de `ESP32/include/SDL.h`. Aucun changement desktop.
- **Chemin actif conservé** : `Esp32Bmp_LoadRW` dans `ESP32/src/esp32_bmp.cpp`, décodeur indexé packed 1/4/8 bpp appelé par `ESP32/src/esp_doomrpg_image_resources.c`, puis `SDL_CreateTextureFromSurface`; ces deux fichiers propriétaires ne changent pas. Conserver SDL_Surface, SDL_RWops read/seek/close, SDL_FreeSurface, texture indexed/RGB565/update, palette/colorkey, blit/present, le framebuffer unique 160×120 RGB565 (38400 octets), `PlatformVideo_present`, et le chemin fatal `DoomRPG_Error → SDL_ShowMessageBox`.
- Garde `ESP32/test/sdl_dead_duplicate_bmp_host.py` : **352** fichiers sources/headers ESP32 inspectés, aucun appel effectif à `SDL_LoadBMP_RW`, helpers privés absents ; vérification positive du vrai lecteur indexé et des chemins SDL vivants. Gardes B5/B6 ajustées sans changer leurs protections actives.
- [CI push #42723462590](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723462590) et [CI PR #42723537286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723537286) : **SUCCESS**, trois profils `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, tests hôte et contrôle ELF. Ancien décodeur absent des ELF candidat et baseline historique SDL-A ; **19 fonctions SDL liées** sur chacun des trois profils candidats, **1608 octets symboliques** contre **1547 octets** de baseline SDL-A historique. Cet écart agrège d'autres PR : **aucune économie ROM/RAM/FPS B7 isolée prouvée**. La suppression de 4612 octets de source n'implique pas 4612 octets économisés dans le firmware.

## Rapport physique : `device-monitor-261110-005625.log`

**1942 lignes / 226829 octets**, une séquence de boot `POWERON_RESET` puis **deux sessions de jeu**. ESP32-D0WD-V3 dual core 240 MHz, flash 4194304 octets, **PSRAM=0**, PAK 241 entrées, écran 320×240 nearest-neighbor ×2 à partir du framebuffer partagé **160×120 RGB565 / 38400 B**. `Render=112`, `Game=0`, `Canvas=40`. Les checkpoints `shapeData=0x0 mediaTexels=0x0` sont répétés.

**Preuve directe du propriétaire BMP** : **7× `[BMP] decode`** et **7× `[SDL] Adopt packed indexed texture`**, portant sur 144×72, 108×74, 192×128 (2 fois), 128×128, 9×9 et 13×10, **tous 4-bpp packed**. Aucune erreur BMP. Cela valide physiquement la voie 4 bits réellement parcourue ; les formats 1 et 8 bits ne sont **pas** exercés par ce rapport, mais restent couverts par le code/les tests hôte.

**Session 1** : START, intro et progression complète jusqu'à Entrance `/intro.bsp` CRC `623f34e4`, arena immutable **14095 B**, texture/HUD natifs, mouvements et rotations, ouverture/fermeture de portes (dont fermeture différée après tour monstre), dialogues `opcode 8/26` et reprise `19`, objets/arme, feu, secret/ennemis non nécessaires au critère, miniatures de ramassage, menu HUB puis EXIT. **Premier `RESIDENTRESET empty=1` et `SYSEXIT MENU-READY`**.

**Session 2** : menu LOAD → sauvegarde **slot 04 V11 / 5604 B** valide ; restauration des ressources, scripts, lignes, topologie, positions et activations des monstres, automap et drops ; retour au gameplay Entrance sans rejouer le prologue. **Malwrath sprite322** : deux `MONSTERRETAL COMMIT` trois tirs, PV joueur **34→26→19**, puis coups joueur et mise à mort `hp=7→0`, **un `MONSTERDROP COMMIT`**. Déplacements, ramassages, menu HUB puis second EXIT propre vers menu.

**Comptages log** : `RESIDENTGAMEPLAY QUEUE` **144**, `MOVE` **54**, `DIALOG OPEN` **8** dont 1 standalone, `CLOSE` **8**, `PICKUPMINI START`/**END** **14/14**, `MONSTERRETAL COMMIT` **2**, `MONSTERCOMBAT COMMIT` **2**, `MONSTERDROP COMMIT` **1**, `DOORANIM COMPLETE` **7**. **2× `HEADROOM_OK`** : `margin8=28412/27600` et `marginDMA=69372/68560`; `largest8=61428` durant gameplay ; **2× `RESIDENTRESET released=18008 empty=1`** et **2× `SYSEXIT MENU-READY frame=3721ecf7`**, sans sauvegarde écrite. Aucune panic, Guru Meditation, WDT, abort, backtrace ni erreur BMP observée.

**Réserves** : **11× `[NATIVEFRAME] BOUNDARY-INLINE`** (logical15: 5, logical49: 3, logical48: 3), diagnostics de frontière visuelle à suivre sans attribuer automatiquement leur origine à B7. Le rapport n'exerce ni OPTIONS/HELP, ni le chemin d'erreur fatale volontaire `DoomRPG_Error`, ni la mort du joueur/RETRY. Le parcours matériel est un **PASS ciblé**, pas une preuve de couverture exhaustive de toutes les voies SDL/BMP, et ne permet aucune revendication de gain de performance.

## Clôture

**PASS matériel sur `esp32-cyd` normal** au code candidat `07578e7d`. Toute écriture GitHub post-test pour clôturer B7 est **docs-only**. Avant fusion : vérifier l'état actuel de `main`, les CI, la PR et la compatibilité. Après fusion, relever **le SHA exact de `main`** avant de créer la branche suivante. La prochaine direction doit cibler des **propriétaires SDL réellement liés**, avec petite API ESP32-native permanente, par frontière bornée, gardes et nouveau test matériel.



---

<a id="record-ea3c48daab147648"></a>

**Retained source:** `ESP32/MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md:1`

# SDL-C1 — lecteur BMP indexé natif et adoption compacte : PASS matériel ciblé classic CYD

**10 novembre 2026** · [PR #287](https://github.com/Kharn27/DoomRPG-RE/pull/287) · [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269)

## Frontière du code validé

- Base initiale vérifiée : `main=34949c182a445f50e2e075891bc997a77597e738` (SDL-B7 #284). Durant le développement, Root-E #286 et chatbox #285 ont avancé le main ; ils ont été intégrés à la branche via un commit de fusion à deux parents, **`8f6c210fa973eaf2c35245134e665060e3d8ae4f`**, avec `main=76d6bfbaa231a6bd725072d98e769c5e21635723`. Ce SHA est le **candidat matériel présumé** d'après le parcours de flash utilisateur ; **le log Serial ne contient pas de SHA firmware et ne prouve pas indépendamment cette identité**.
- Migration concrète de la production `DoomRPG_createImage` : `EspAssetPack_open/findEntry/readRange/close` → `EspNativeImage_loadPack/decode` → indices compactés 1/4/8 bpp + palette quantifiée (RGB565→RGB888) → `EspNativeTexture_adoptIndexed`. **Zéro copie** des pixels/palette à l'adoption. Le chemin de production n'alloue plus le BMP entier, ne crée plus RWops/Surface/format/palette SDL intermédiaires et n'emploie plus `SDL_CreateTextureFromSurface`. Les données persistantes restent bornées à l'image proprement dite. BMP top-down/bottom-up, pitch compact, palette, padding, magenta colorkey, modulation dans le renderer inchangé.
- Garde `imageMemory` hérité, `Image_t`, `DoomRPG_freeImage`, `SDL_RenderCopy`, `PlatformVideo_present`, framebuffer partagé 160×120 RGB565 **38 400 B**, `shapeData/mediaTexels=NULL`; **pas de ZIP runtime**, nouvelle surface RGB565, grosse allocation map-wide ni modification du desktop oracle. L'ancien `Esp32Bmp_LoadRW` reste source de référence, mais **n'est plus lié dans l'ELF**.
- Contrats OOM/rollback : le lecteur décode un payload indépendant, ferme la lease PAK sur chaque chemin ; sur échec d'adoption, allocations conservées puis explicitement libérées ; sur succès, transfert unique vers la texture et libération exacte par `SDL_DestroyTexture`. Les tests hôte inspectent ces frontières. Le décodeur fait une lecture bornée de palette ≤1 KiB, puis une lecture directe par ligne compacte sans tampon BMP complet.

## Preuves logicielles et audit avant flash

- CI du code final intégré [GitHub Actions #42729427684](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42729427684) : **SUCCESS**, tests hôte du vrai décodeur, palette, BMP 1/4/8 bpp, pack/padding/orientation, color key, pixels, OOM/rollback/adoption/libération, trois builds `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, compilation DB, carte ELF, audit des symboles et sections.
- **19→11 fonctions SDL liées** sur chacun des trois profils, **8 réellement absentes** : `SDL_RWFromMem`, `SDL_RWread`, `SDL_RWseek`, `SDL_RWclose`, `SDL_CreateTextureFromSurface`, `SDL_FreeSurface`, `SDL_MapRGB`, `SDL_SetColorKey`. Corps SDL symboliques 1608→1027 B (−581 B symboliques, **pas** un delta flash équivalent).
- Comparaison binaire PlatformIO contre le **main sans C1 `76d6bfbaa231a6bd725072d98e769c5e21635723`**, CI main [#42728028185](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42728028185), à conditions de build comparables : normal **859633→859085 B (−548 B)**, bringup **882173→881621 B (−552 B)**, trace **877709→877189 B (−520 B)**. RAM statique PlatformIO identique : normal **80768 B**, bringup **80920 B**, trace **80816 B** avant/après. Ces mesures sont **binaires**, pas preuve d'économie heap8 ni FPS.

## Preuve Serial sur le vrai classic CYD : deux extraits fournis

**Boot après reset (POWERON_RESET)** : ESP32-D0WD-V3 rev.3, 240MHz, flash 4Mo, **PSRAM=0**, 241 entrées PAK, écran 320×240 présenté depuis **un framebuffer logique 160×120 RGB565 / 38400 B**. `[NATIVEIMAGE] DECODE 144x72 4-bpp packed colors=3 bytes=5184 key=1` immédiatement suivi de `[NATIVEIMAGE] ADOPT 144x72 bpp=4 bytes=5184 palette=3` ; deuxième paire **108×74 / 4-bpp / 3996 B / palette 16 / key=1**. Pas d'erreur de lecture/adoption. `[MAINBOOT] READY`, `[ALIVE] uptime=5004 ms heap8=126028 largest8=86004`, panneau menu et démarrage native validés.

**Extrait gameplay antérieur de la même campagne** : actions MOVE/TURN et portes animées, SELECT, HUD, nombreux pickups avec `PICKUPMINI START/END`, combats réels (attaques ennemies, ripostes, mort de monstres, effets de sang/gibs), HUB, EXIT ; `[RESIDENTRESET] heap8=112864->130872 released=18008 ... empty=1`, `[SYSEXIT] MENU-READY frame=1945fafa session=off resident=empty` ; `[ALIVE]` final sur ~185 s, heap8 130872, largest8 86004 au menu, et pendant session ~84856/61428. `[MAINMENU] ... shapeData=0x0 mediaTexels=0x0`. Pas de panic/WDT dans les extraits. Les messages `[NATIVEFRAME] BOUNDARY-INLINE logical=15...` déjà connus restent à suivre **hors périmètre SDL-C1**.

## Limites et décision

**PASS matériel ciblé SDL-C1** : les deux adoptions natives **4-bpp** sur vrai CYD, la stabilité du gameplay observé et la restitution de menu sont cohérents avec la CI. Le log n'exerce **pas** physiquement les BMP 1/8 bpp, ni tous les cas d'erreur et OOM : **tests hôte uniquement**. Pas de mesure A/B de pic heap8/largest8 en phase de décodage, de FPS ni de comparaison visuelle exhaustive, et pas de preuve de SHA embarqué. Les logs matériels sont des extraits fournis dans la conversation, pas un fichier Serial intégral archivé ; ne pas leur inventer nom, nombre de lignes ou taille.

**Après PASS** : documenter uniquement, figer le code métier testé, vérifier CI finale sur commit docs-only, puis fusion **uniquement sur demande explicite de l'utilisateur**. Toute modification de code après ce PASS nécessiterait une nouvelle gate matérielle.



---

<a id="record-ae64d252fbbfc312"></a>

**Retained source:** `ESP32/MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md:1`

# PR #288 — Root-F : services natifs et sentinelles desktop — PASS CYD

**Date :** 10 novembre 2026. **Matériel :** ESP32-2432S028R classic CYD, ESP32-D0WD-V3, 240 MHz, 4 MB flash, **sans PSRAM**. Firmware normal `esp32-cyd`, monitor `device-monitor-261110-213725.log` (1612 lignes). **Attribution du code :** PR #288 [code Root-F initial intégré à l'ancien main `664b2614abd14c63903db838aadaf5aef57edbb2`](https://github.com/Kharn27/DoomRPG-RE/pull/288) ; le Serial ne contient pas de SHA firmware embarqué : l'attribution est basée sur le parcours utilisateur, les gardes ABI et les métriques de boot. **Intégration post-test de main SDL-C1 #287 :** `e32951b4141b1bf73af6f9614ef70a54daf82012` (merge à deux parents avec `01b4b82dfbecfdb1b857c34e4a6602a01d61c3f3`). Cette version combinée doit être validée par CI ; ce log seul n'établit pas son flash.

## Frontière de code

- ESP32 `DoomRPG_t` : **28 → 12 octets** (trois pointeurs réels conservés : `doomCanvas`, `render`, `menuSystem`), retrait groupé des deux pointeurs sentinelles `game`/`player` qui n'ont plus d'objet natif.
- `graphSetCliping` sort du root vers un état statique de présentation `nativeGraphClipSet` avec reset/accesseur ; `imageMemory` sort du root vers un compteur statique dans le propriétaire des images `nativeImageMemory`. **+8 octets d'état statique ; l'extraction ne prouve pas à elle seule un gain RAM global.**
- ABI desktop et oracle géométrique conservées. Pas de mutation du framebuffer partagé, du RNG, de l'accès PAK, du gameplay ni des trois pointeurs restant réellement propriétaires.
- Après fusion de SDL-C1 dans la branche : conserver le décodeur/indexeur PAK natif et le transfert de texture sans copie de SDL-C1 ; adapter seulement l'état de comptabilisation et la fixture différentielle correspondante. Aucun retour à ZIP ou ancien chemin `SDL_RWops/SDL_Surface` pour le chargement d'image.

## Témoins matériels sur le firmware Root-F

- Boot : POWERON_RESET, PSRAM=0, SD présente, PAK 241 entrées, framebuffer RGB565 **160×120/38 400 octets** ; `Engine structs: Render=112 Game=0 Canvas=40 Total=660 bytes` (Root-E : 676 B). `[CORE] DoomRPG used=28` est le **delta heap du root**, non le `sizeof` (12 B ; l'allocateur ajoute son coût).
- Prologue, Entrance, carte native `/intro.bsp` : arène **14095 B**, empreinte `c3882516`. Gameplay natif : dialogues événementiels 8/26, reprise opcode19, portes animées, caisses/loot, PICKUPMINI non bloquants, HUD, armes et HUB.
- Premier HUB→EXIT : `[RESIDENTRESET] ... released=18012 ... empty=1`, puis `[SYSEXIT] MENU-READY`. LOAD slot04 **V11, 5604 octets**, restauration exacte des états monstres/topologie/position/activation ; deuxième session active.
- Malwrath sprite322 : **4 ripostes** `MONSTERRETAL COMMIT`, **4× `MALWRATHPROJECTILE CLEAR`**, dégâts appliqués seulement après l'animation/projectiles ; trois `MONSTERCOMBAT COMMIT` (PV **11→7→3→0**) et mort + drop, puis nouveau HUB→EXIT.
- **2× `[RAMBUDGET] RESERVE ... HEADROOM_OK`**, marges heap8 **28412 et 27600 octets**, plus gros bloc 8-bit en jeu **61428 B**. Deux `[RESIDENTRESET] released=18012 ... empty=1`, deux `[SYSEXIT] MENU-READY`, heap8 menu final **130884 B**, `largest8=86004`. `shapeData=mediaTexels=0x0` aux frontières consignées ; aucun panic, WDT, fatal ou assertion dans les 1612 lignes ; `[ALIVE]` jusqu'à **162264 ms**.
- **3× `[NATIVEFRAME] BOUNDARY-INLINE`** (déjà connu), non fatal, à suivre distinctement ; coordonnées temporaires `MALWRATHPROJECTILE pos=1073743xxx` également présentes antérieurement et non corrigées dans ce jalon.

## Conclusion et portes de validation

**PASS matériel ciblé Root-F**, sur le chemin réellement observé. Le fichier n'établit ni tous les cas limites ni un benchmark A/B de RAM globale, et ne vérifie pas visuellement tous les BMP 1/4/8-bpp. Le **code Root-F flashé est gelé** après PASS ; seules les documentations ont été ajoutées, à l'exception de l'intégration indépendante de SDL-C1 depuis `main`, qui exige tests hôtes/Xtensa/ELF sur le SHA combiné. Ne pas déclarer un second PASS matériel de ce firmware combiné sans Serial correspondant.

**Prochain jalon Root-G :** démanteler ensemble les **trois derniers pointeurs réels** (`doomCanvas`, `render`, `menuSystem`) dans un propriétaire natif de durée de vie processus, sans allouer un second exemplaire ni libérer le framebuffer partagé, puis supprimer le root natif uniquement si le graphe d'initialisation/reset et tous les appelants le permettent. Maintenir l'ABI desktop/oracle et le fail-closed.



---

<a id="record-b9079829dcf70c29"></a>

**Retained source:** `ESP32/MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md:1`

# SDL-D1 — Texture/blit natifs : PASS matériel classic CYD (10 novembre 2026)

- **PR :** https://github.com/Kharn27/DoomRPG-RE/pull/289
- **Issue :** https://github.com/Kharn27/DoomRPG-RE/issues/269
- **Candidat D1 testé attribué :** `c4823b49831c58c12f7a7893a9719a7b03559d1b` (attribution parcours de flash, absence de SHA Serial)
- **CI avant flash :** https://github.com/Kharn27/DoomRPG-RE/actions/runs/42734310692 — SUCCESS
- **Serial matériel :** `device-monitor-261110-215526.log`, 1653 lignes / 193771 octets
- **Cible :** `esp32-cyd`, ESP32-2432S028R classic CYD, ESP32-D0WD-V3, 4MB flash, 0 PSRAM.

## Frontière et changements vérifiés

`ESP32/src/esp_native_texture.cpp` devient propriétaire du blit RGB565 nearest-neighbor, source/destination, clip, colorkey, modulation et destruction du payload indexed packed. `EspNativeTexture` conserve indices/palettes 1/4/8 bpp et adoption sans copie. Usage production migré (textes, menu, HELP, intro, image free) sans second framebuffer ni retour ZIP/shapeData/mediaTexels. `SDL_Texture` et `SDL_Rect` ne sont que des alias ABI ESP32 provisoires. Primitives rectangle/ligne/present, horloge et fatal SDL non touchées.

La CI D1 candidate validait trois profils et tests hôte 1/4/8-bpp, clip/scaling/colorkey/teinte, ressources et OOM, rollback, raster Canvas et gardes de 358 fichiers. **11→8 fonctions SDL liées** (disparition `SDL_RenderCopy`, `SDL_SetTextureColorMod`, `SDL_DestroyTexture`), corps de symboles SDL liés **1027→442 B**. vs main SDL-C1 : normal flash 859085→859321 (+236 B), statique RAM 80768→80784 (+16 B) ; bringup +296/+16, trace +288/+16. Aucune réduction mémoire/flash nette revendiquée.

## Preuves matériel observées

- Boot complet POWERON_RESET, 241 assets PAK, framebuffer 160×120×2, PSRAM=0.
- 9 décodages + 9 adoptions indexed **4-bpp** (menu, HELP, intro, fonts/hand), sans erreur ni pic OOM enregistré.
- OPTIONS → VIDEO → THEME 0→1 persistant, retour MAIN ; HELP 112 lignes, 9 pages observées, retour MAIN.
- START / prologue natif, disposal +34080 B heap8, Entrance `/intro.bsp` CRC `623f34e4`, arena immutable 14095 B ; gameplay natif prêt.
- 3 DIALOG OPEN et 3 CLOSE dont opcode 26→19 et opcode 8→19, quatre transitions portes complètes ; 12 miniatures pickups START et END.
- EXIT propre vers MAIN, LOAD V11 slot04 5604 B, restauration overlays/monstres/topologie/position/activation.
- Trois attaques Malwrath (sprite 322) trois coups chacune, 3× `MALWRATHPROJECTILE CLEAR rngExact=yes`, 3× `MONSTERRETAL COMMIT rollback=closed`. Trois tirs joueur : HP Malwrath 11→7→3→0, drop dynamique observé ; deuxième EXIT propre.
- 2× `HEADROOM_OK` marges heap8 28188 et 27376B, marges DMA 69148 et 68336B ; `largest8=61428` en jeu ; 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY`; menu final `heap8=130656 largest8=86004`.
- `shapeData=NULL` et `mediaTexels=NULL` aux frontières journalisées ; aucune panic/Guru/abort/WDT. **7 `NATIVEFRAME BOUNDARY-INLINE`** déjà connus, non fatals.

## Limites et intégration

**PASS matériel ciblé, pas une preuve exhaustive.** Seul le 4-bpp est exercé directement sur CYD ; 1/8-bpp, erreur fatale/OOM provoquée, joueur mort/RETRY, et métriques performance A/B restent non couverts. Les adresses `MALWRATHPROJECTILE pos=1073743xxx` sont des traces à surveiller indépendamment, sans affirmer une causalité D1.

Pendant le test, `main` a avancé via Root-F PR #288 jusqu'à `317ca310ca4a2f6738cf975e13aced1b64338349`. Le hardware valide D1 **avant cette recombinaison**. Pour merger #289, intégrer Root-F sur la branche D1 (préserver les propriétaires de chaque côté), réussir CI/hôte trois profils, et garder la clôture documentaire séparée du code validé. Ne pas assimiler la CI combinée à une seconde validation hardware.



---

<a id="record-4a9b7910088f8654"></a>

**Retained source:** `ESP32/MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md:1`

# SDL-F1 — services non graphiques natifs : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/294 ; **issue** https://github.com/Kharn27/DoomRPG-RE/issues/269
- **Base de départ** : `d22de91cf3372bc7a39366808d10fb1150d6c313` (SDL-E1 #291 déjà fusionnée).
- **Intégration concurrente Root-G #290** : `main=2a50651fc6d56e311925a5efc026881f0296db59`, conservé comme second parent dans le candidat **`bba5947094d24a6d3c880a12699e2ee3c06351a4`**. Le Serial n'imprime **pas** de SHA firmware : attribution de ce candidat au flash utilisateur, pas fingerprint embarqué.
- **CI finale du candidat combiné Root-G + F1** : https://github.com/Kharn27/DoomRPG-RE/actions/runs/43000674341 — **SUCCESS** (tous tests hôte, normal/bringup/trace, audit ELF). Le firmware normal occupe **860301 octets flash** et **80792 octets RAM statique** sur cette combinaison ; aucune comparaison A/B heap/runtime n'est établie.
- **Serial matériel** : `device-monitor-261111-111223.log` (**1771 lignes, 205956 octets**), préambule ALIVE d'une session antérieure puis **POWERON_RESET** complet, ESP32-D0WD-V3 à 240 MHz, flash 4 MB, **PSRAM=0**, PAK natif 241 entrées.

## Frontière de code SDL-F1

- `EspNativeProcessClock_ticks()` remplace l'appel lié à `SDL_GetTicks` pour les deux API `DoomRPG_GetTimeMS/GetUpTimeMS` et pour le chronométrage de préparation du `p.bmp` de l'intro. `esp_timer_get_time()/1000` conserve les ticks millisecondes modulo 32 bits, le `basetime=0` et la durée de vie processus. Tests hôte : parity CRC des corps legacy, boot tick=0, wrapping, 10 000 pas mixtes.
- La panne d'adoption d'image native ne consulte plus `SDL_GetError` : message explicite, conservation des libérations et rollback.
- `DoomRPG_Error` écrit `[DOOM ERROR] DoomRPG Error: ...` sur Serial sans `SDL_ShowMessageBox`, puis conserve les fermetures/sorties historiques ; chemin fatal non déclenché sur le vrai CYD.
- **Pas de changement de rendu, framebuffer ni cadence** ; `SDL_RenderPresent` reste le dernier symbole SDL lié, toujours pont vers `PlatformVideo_present()`. Les alias de types et fonctions dormantes du shim restent à nettoyer séparément.
- Audit ELF : **4 → 1 symbole SDL lié**, `85 → 40 octets` de corps symboliques SDL, résultat confirmé sur les **trois** profils. Ne pas assimiler cette baisse à un gain flash/RAM total ni à une preuve de fluidité. Le desktop/oracle et `DoomRPG-ESP32.pak` restent inchangés.

## Observations matérielles

- **Menu et options** : OPTIONS → VIDEO → luminosité **75→100%**, `NATIVECONFIG SAVE result=committed version=3`, retour VIDEO → OPTIONS → MAIN ; retour FNV `e687f0c7`. HELP `lines=112`, parcours paginé `0→7→14→21→28→35`, preview de mur PAK `ready=1`, retour MAIN avec touch réarmé. Pas de parcours intégral des 112 lignes.
- **Intro + démarrage** : neuf `NATIVEIMAGE DECODE` et neuf `ADOPT`, tous indexés 4-bpp, `INTROFIT PREPARE ... elapsedMs=40`, intro et destruction sans fuite, `/intro.bsp` Entrance CRC `623f34e4`, arena immutable `14095 B`.
- **Gameplay** : 7 `DIALOG OPEN` / 7 `CLOSE`, dont le dialogue d'aide d'arme autonome, **4 `DOORANIM COMPLETE`**, **3 `CRATE COMMIT`**, **14 `PLAYERRES COMMIT`**, **14 `PICKUPMINI START` / 14 END**, déplacements/strafe/rotations animés ; 2 `MONSTERRETAL COMMIT` (attaques multiples du sprite 322), pas de panic.
- **Cycle** : HUB → EXIT confirmé → `RESIDENTRESET released=18008 empty=1` → `SYSEXIT MENU-READY frame=e687f0c7` ; puis LOAD V11 `slot04` **5604 B**, restaurations script/ressources/lignes/automap/monstres/topologie/position/activation exactes annoncées ; reprise `RESUME-VISIBLE`. Le log s'arrête avec **l'armement** d'un deuxième EXIT ; ce deuxième EXIT n'est **pas** compté comme validé.
- **Mémoire** : deux `RAMBUDGET RESERVE ... HEADROOM_OK` avec marges heap8 **28204 / 27392 B** et DMA **69164 / 68352 B** ; `largest8=61428` en session, `shapeData=0x0` et `mediaTexels=0x0` à toutes les frontières observées. Pas de Guru, panic, WDT, abort ou erreur d'allocation dans le fichier.
- **Diagnostic existant** : 7 `NATIVEFRAME BOUNDARY-INLINE`, non fatal, déjà connu ; ce log ne permet pas d'établir de lien causal avec F1.

## Verdict / portée

**PASS matériel ciblé SDL-F1**, sur le firmware normal attribué au SHA `bba5947094d24a6d3c880a12699e2ee3c06351a4` après CI intégrée SUCCESS. Les scénarios clock/erreur fatale forcée/OOM et BMP 1/8-bpp sont prouvés seulement par tests hôte ou restent non injectés ; ni A/B runtime, ni exhaustivité niveau/monstres, ni second EXIT réussi ne sont revendiqués. **À partir de ce PASS, clôture docs-only ; ne plus modifier le code du candidat testé.** Prochaine étape sur nouveau `main` fusionné : migration de `SDL_RenderPresent` en propriétaire natif, sans optimiser `PlatformVideo_present()`.



---

<a id="record-814a18aec28c8417"></a>

**Retained source:** `ESP32/MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md:1`

# SDL-F2 — dernier symbole SDL lié retiré : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/296 ; **issue SDL** : https://github.com/Kharn27/DoomRPG-RE/issues/269
- **Base exacte** : `main=d11600e4caedbdb1f97c2196d3ae80f136cf8a3b`, après merge de #294 (SDL-F1).
- **Code candidat testé** : `f5e05d02fd937c9f100f069e1c34b9e7abc9803c` ; **attribution par parcours de flash de l'utilisateur**, car aucun SHA firmware n'est imprimé par le Serial.
- **CI finale avant flash** : https://github.com/Kharn27/DoomRPG-RE/actions/runs/43003863136 — **SUCCESS**, tests hôte et differential pixel/clip/présentation de 1600 opérations, 3 builds PlatformIO, compiledb et audits ELF. **Exactement 0 symbole `SDL_*` lié** dans les profils normal/bringup/trace ; dans SDL-F1, il en restait 1 (`SDL_RenderPresent`, 40 B). Pas de gain runtime déclaré.
- **Mesures compiler** : SDL-F2 normal **859921 B flash / 80768 B RAM statique**, comparé au firmware SDL-F1 combiné Root-G **860301 B / 80792 B**, soit **−380 B flash / −24 B RAM statique**. Bringup F2 **882657 / 80920 B** et trace **878057 / 80816 B**. Aucun benchmark A/B latence/heap dynamique sur matériel.
- **Log matériel** : `device-monitor-261111-120752.log` (**1680 lignes / 193538 B**) ; 2 lignes ALIVE préalables à un **POWERON_RESET** réel, ESP32-D0WD-V3 240 MHz, flash 4 MB, **PSRAM=0**, PAK natif 241 entrées.

## Frontière SDL-F2

Les **13 sites de présentation de production** dans six fichiers C (ABI `DoomRPG_flushGraphics`, menu principal, options/vidéo, touches, retour BACK, HELP) appellent désormais directement la passerelle **`Esp32PlatformVideo_present()`**, C-vers-C++ vers le même `PlatformVideo_present()`. Le contenu, la cadence, le garde de non-présentation et la sortie physique sont inchangés : **un framebuffer 160×120 RGB565 (38400 B), nearest-neighbor ×2 sur écran 320×240**. Le corps `PlatformVideo_present()` n'a pas été optimisé ni modifié ; pas de second framebuffer, de ZIP runtime, de mutation world/entity, ni d'allocation supplémentaire.

L'ancien symbole `SDL_RenderPresent` et d'autres fonctions SDL dormantes restent dans `esp32_sdl.cpp` comme oracle hôte ou code non lié. Les **noms/types SDL des sources et les headers** ne sont donc **pas encore éliminés** : le jalon démontre **zéro fonction SDL liée**, pas un code source entièrement SDL-free. Le boot produit encore `[SDL] CYD display attached` (fonction de raccord existante du shim), ce qui confirme qu'un nettoyage de source/propriétaire reste nécessaire.

## Tests matériels observés

- Boot et menu natifs complets, `PSRAM: 0 bytes`, log `[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes`. `[NATIVEIMAGE] DECODE/ADOPT` **9 fois chacun** pour des images indexed **4-bpp**. Pas de retours BMP map-wide/ZIP.
- **OPTIONS/VIDEO** : passage de `NORMAL→INVERSE` puis `INVERSE→NORMAL`, deux persistances SD V3 `[NATIVECONFIG] SAVE ... committed` ; cycle `INVERSE→INVERSE` sans changement ; thème `1→0` persisté. Retour MAIN et frame FNV **`1945fafa`** après changement de thème, touch réarmé.
- **HELP** : guide 112 lignes, pagination de **0 à 70** par pas de 7, preview mur depuis PAK, retour MAIN `1945fafa`, pas de parcours exhaustif jusqu'à 112.
- **INTRO/Entrance** : `INTROFIT PREPARE elapsedMs=41`, intro tap/reveal/page/continue, `INTRODISP READY`, chargement BSP `/intro.bsp` CRC `623f34e4`, arène `14095 B`, intro disposée, `ENGINESESSION FRESH-VISIBLE`, puis chargement de checkpoint **V11 slot04 5604 B** et `RESUME-VISIBLE` avec restaurations exactes annoncées.
- **Gameplay** : **8 `DIALOG OPEN` / 8 `CLOSE`** incluant `EV_DIALOG` (8), `EV_DIALOGNOBACK` (26) et help d'arme ; **4 `DOORANIM COMPLETE`** et présentation de fermeture différée ; **12 `PLAYERRES COMMIT`**, **12 `PICKUPMINI START/END`**, tirs sur caisses, mouvements et rotations `VIEWANIM` ; menus HUB inventaire/système et grille d'armes, sélection d'arme et reprise monde ; une riposte `MONSTERRETAL COMMIT` du Malwrath sprite322 avec 3 coups et un `MALWRATHPROJECTILE CLEAR ... rngExact=yes`.
- **Deux vrais retours menu complets** : 2× `[RESIDENTRESET] released=18008 empty=1` et 2× `[SYSEXIT] MENU-READY frame=1945fafa session=off resident=empty` ; menu final `heap8=130696 largest8=86004`, touch inactif, pas de session résidente.
- **Marges RAM** : 2× `HEADROOM_OK`, marges **heap8=28228/27416 B**, **DMA=69188/68376 B**. `largest8=61428` en jeu ; `shapeData=0x0` et `mediaTexels=0x0` à 13 frontières observées. Aucun `panic`/`Guru Meditation`/`WDT`/`abort` observé.
- **Diagnostics existants** : 10× `[NATIVEFRAME] BOUNDARY-INLINE` non fatals, sans causalité démontrée avec F2. Pas de test exhaustif erreurs provoquées/OOM, formats 1/8-bpp ni benchmark FPS/latence A/B.

## Verdict et suite

**PASS matériel ciblé SDL-F2** sur le vrai classic CYD. La CI et les logs apportent une validation cohérente de la nouvelle frontière de présentation, de l'orientation, du rendu menu/intro/gameplay, des sauvegardes et du nettoyage mémoire. Aucun code ne doit être modifié après ce test sur la branche #296 : **docs-only**, CI finale, puis fusion autorisée par l'utilisateur.

Sur le prochain `main` fusionné, auditer puis retirer **les derniers éléments de compatibilité SDL dans les sources** par familles cohérentes, sans toucher prématurément au code de transfert TFT.



---

<a id="record-92c3f18e62e0edf8"></a>

**Retained source:** `ESP32/MILESTONE_PR297_SDL_F3_UNCOMPILED_SHIM_CYD_PASS.md:1`

# SDL-F3 — shim SDL non compilé : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/297 ; **issue SDL** : https://github.com/Kharn27/DoomRPG-RE/issues/269
- **Base exacte** : `main=acdb4751963dc2cc68af457f776d895517b2fe0e` après fusion de SDL-F2 #296.
- **Code candidat testé** : `504973472a0ad3f51ae53f3c7450efa056284a73`. Le Serial **n'imprime aucun SHA firmware** ; attribution au candidat à partir du flash et du parcours matériel de l'utilisateur, pas un fingerprint embarqué.
- **CI du code avant flash** : https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011477981 **SUCCESS** après correction d'une assertion hôte obsolète (nouveau diagnostic « host-only SDL shim oracle »). Tests hôte et oracle de pixels, compilation `esp32-cyd`/`esp32-cyd-bringup`/`esp32-cyd-trace`, contrôle `compiledb` et audit ELF : **0 TU `esp32_sdl.cpp` compilé, 0 objet `src/esp32_sdl.cpp.o`, 0 symbole `Esp32Sdl_attachDisplay`, 0 symbole `SDL_*` lié**, pour les trois profils.
- **Tailles compilées** : normal **859445 B flash / 80768 B RAM statique**, bringup **882181/80912 B**, trace **877585/80808 B**. Versus SDL-F2 normal **859921/80768 B** : −476 B flash et RAM statique stable ; aucun benchmark de temps/heap réel A/B.
- **Serial** : `device-monitor-261111-123300.log` (**1766 lignes / 204235 octets**), POWERON_RESET complet, vrai ESP32-D0WD-V3 dual-core 240 MHz, flash 4 MB, **PSRAM=0**, PAK natif 241 entrées.

## Frontière de code

`ESP32/platformio.ini` exclut **explicitement** `esp32_sdl.cpp` de `build_src_filter`, transmis aux trois profils. `main.cpp` ne référence plus `esp32_sdl_platform.h` ou `Esp32Sdl_attachDisplay`. Le TFT est initialisé par `display.begin()` puis donné directement au propriétaire `PlatformVideo_begin(&display)` **inchangé** ; le framebuffer 160×120 RGB565 de **38400 B** et la présentation nearest-neighbor ×2 vers 320×240 restent inchangés. `PlatformVideo_present()` n'a pas été touché.

`esp32_sdl.cpp` reste présent **uniquement comme oracle source pour tests hôte** : pas de compilation ESP32 ; les alias `SDL_Texture` / `SDL_Rect`, `SDL.h` et certaines API de compatibilité de noms utilisées dans les autres fichiers **restent en source**. La suppression du TU ne signifie pas que tous les headers ou identifiants SDL sont retirés. Aucune lecture ZIP runtime, seconde image frame map-wide ou nouvelle allocation.

## Observations matérielles

- **Boot** : `[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes` puis sortie x2, `[TFT] Ready`, `[NATIVECONFIG] LOAD ... valid` (luminosité 100, orientation NORMAL, thème 0), 241 entrées PAK, objet Game desktop nul. **Aucun `[SDL] CYD display attached`** : effet direct attendu du retrait du raccord, distinct de l'absence de symboles liée prouvée par CI.
- **Menu et HELP** : OPTIONS puis retour direct MAIN, HELP **112 lignes** paginé `0→7→14→21→28→35→42→49`, fond/preview depuis PAK, retour `MAINOPAQUE finalFNV=1945fafa`, touch réarmé. Pas de changement d'orientation ou de sauvegarde de config pendant ce test (contrairement à SDL-F2).
- **Intro + première session** : neuf images `NATIVEIMAGE DECODE/ADOPT` indexées **4-bpp**, intro en 7 taps puis libération complète `INTRODISP ... recovered=34112` ; `/intro.bsp` CRC `623f34e4`, arène immutable `14095 B`, `ENGINESESSION FRESH-VISIBLE`, gameplay Entrance. Affichage, animations de déplacement/rotation, destruction/ramassage, source PAK maintenus.
- **Interaction** : **7 `[DIALOG] OPEN` (dont 1 OPEN-STANDALONE), 7 CLOSE**, 7 `DOORANIM COMPLETE` (incluant fermetures différées), **1 `CRATE COMMIT`**, **14 `PLAYERRES COMMIT`**, 14 miniatures START et 13 END pendant la capture : la dernière est déclenchée peu avant le dernier passage dans HUB/EXIT et ne génère pas de END observé. Ne pas prétendre 14/14 END ; sortie réussie via teardown. **1 `MONSTERRETAL COMMIT`** Malwrath sprite 322 à 3 coups.
- **Cycles** : HUB → EXIT confirmé, `RESIDENTRESET released=18008 empty=1` puis `SYSEXIT MENU-READY frame=1945fafa`, LOAD checkpoint **V11 slot04 5604 B** avec restaurations de script, lignes, overlays, automap, monstres, positions/activation, `ENGINESESSION RESUME-VISIBLE`, gameplay et deuxième EXIT confirmé → **2e reset vide et 2e menu ready**, dernier `ALIVE` sans perte d'état menu.
- **RAM** : 2× `RAMBUDGET RESERVE ... HEADROOM_OK` avec marges **heap8=28428/27616 B** et **DMA=69388/68576 B**. `largest8=61428` en session active, menu final `heap8=130896 largest8=86004`. Invariants `shapeData=0x0` et `mediaTexels=0x0` constatés **13 fois chacun** aux frontières.
- **Diagnostics / absence d'erreurs** : aucun `panic`, `Guru Meditation`, `WDT`, `abort` dans le log ; **7× `NATIVEFRAME BOUNDARY-INLINE`**, connus et non fatals, causalité F3 non établie. Pas de tests matériels déclenchés pour OOM/fatal, autres formats BMP 1/8-bpp, orientation inverse ou benchmark FPS A/B.

## Verdict et suite

**PASS matériel ciblé SDL-F3**, source-hôte SDL complètement hors de la compilation firmware, sans changement du présentateur, du contenu PAK, ni du comportement d'entrée / sortie observé. Test strict d'un candidat déjà certifié CI ; **après réception de ce Serial, uniquement clôture docs-only**. Autorisation explicite utilisateur de fusionner. Prochaine frontière : auditer puis retirer par petits lots les types/headers SDL encore référencés par les sources natives. Ne pas retirer l'oracle hôte tant que les tests de parité en dépendent.



---

<a id="record-a9ded192cfe3fd7b"></a>

**Retained source:** `ESP32/MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md:1`

# Root-I — retrait du back-pointer Canvas → DoomRPG : PASS classic CYD

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/298
- **Candidat Root-I testé** : `cd2d8c24d2c25dce2bd0ae7a623472fb9671fadc`, basé sur `main=5898ba058253965d2de45234051131a65e47b525` (SDL-F3). Attribution au flash utilisateur ; **aucun SHA firmware n'est imprimé dans le Serial**.
- **CI du candidat matériel** : [push #43017003705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017003705), [PR #43017011943](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017011943) — **SUCCESS**.
- **Log CYD** : `device-monitor-261111-150840.log`, **1704 lignes / 196811 octets** ; vrai `POWERON_RESET`, ESP32-D0WD-V3, 4 Mo de flash, **PSRAM=0**, PAK natif indexé **241 entrées**.
- **Intégration après SDL-F4 #299** : `main=2638820fdd1f4b8ea087690d5ffb450d90be63d4` ; branche Root-I reconstruite sur ce SHA en `0f2cec89b3345998375d39644aa727853e4ed481` avec les **20 blobs code/test Root-I identiques** au candidat testé et les **deux gardes CI** Root-I + SDL-F4 dans le workflow. **Le firmware combiné n'est pas retesté matériellement par ce log** ; exiger la CI d'intégration avant merge.

## Frontière technique

Sur les builds `esp32-cyd`, `esp32-cyd-bringup` et `esp32-cyd-trace`, `DoomCanvas_t::doomRpg` est retiré du layout. Le champ reste disponible uniquement desktop/oracle. Le constructeur natif de Canvas est sans root, tandis que le startup, la libération (story hand → intro → font → canvas), les transitions MENU/INTRO et `Esp32StoryFit_prepare/draw/release` reçoivent le `DoomRPG_t*` explicitement à la frontière de leur propriétaire. Le canvas ne mémorise plus un retour vers le processus.

Le vrai Serial confirme `Engine structs: Render=108 Game=0 Canvas=36 Total=641 bytes` contre **Canvas=40 B** avant Root-I, soit **−4 B par instance** ; aucune économie équivalente de RAM statique n'est déduite. La racine globale identitaire `DoomRPG_t` et `doomRpg` restent présentes. Aucun changement de `shapeData`, `mediaTexels`, framebuffer 160×120 RGB565/nearest ×2, `PlatformVideo_present()`, backing store PAK ou gameplay.

## Verrous CI du code testé

- `root_i_canvas_backref_host.py` : absence du champ sur **3 profils ESP32**, conservation desktop/oracle sur **2 profils**, scan de **360 sources**, vérification des chemins root explicites.
- Fixtures de constructeur/libération/teardown : **4096 cycles** chacun, allocation/OOM/fail-closed, ordre de destruction avec racine explicite, double root et idempotence. Fingerprints de constructeur, layout, Menu et StoryFit conservés sous normalisation documentée dans la PR.
- Builds PlatformIO normal/bringup/trace, tests hôte, audit compiledb/ELF, `esp32_sdl.cpp` non compilé et **0 symbole SDL lié**.
- Candidat Root-I+SDL-F3 : normal **859457 B flash / 80768 B RAM statique**, bringup **882161/80912 B**, trace **877577/80808 B**. Mesures de compilation, **pas** benchmark RAM dynamique ni A/B. Intégration SDL-F4 recontrôlée séparément en CI.

## Parcours matériel constaté

1. **Boot et layout** : `PSRAM: 0 bytes`, framebuffer 38400 B partagé, `Render=108 Game=0 Canvas=36 Total=641`, `DoomRPG used=0`, `CORE READY allocatedObjects=3 used=788`. Aucun legacy `Game_t` recréé.
2. **Menus et HELP** : carte OPTIONS, retour natif MENU, HELP 112 lignes et quatre PAGE-DOWN jusqu'au scroll 28, fond `c.bmp`, preview PAK, retour MENU_MAIN avec FNV **3721ecf7**, touch réarmé.
3. **INTRO native** : START, hand `p.bmp`, chargement images 4-bpp, animation clock 50 ms (56 frames rendues), texte `REVEAL/MORE`, progression des pages, `FINAL-CONTINUE`, puis `INTRODISP` récupère **34116 B** et laisse le monde legacy absent. Pas de régression observable dans les transitions du root explicite.
4. **Entrance** : `/intro.bsp` CRC32 **623f34e4**, arène immutable **14095 B**, `ENGINESESSION FRESH-VISIBLE`, framebuffer et HUD ; `9 NATIVEIMAGE DECODE` et `9 ADOPT` au total.
5. **Gameplay** : **6 `[DIALOG] OPEN` / 6 `CLOSE`**, script resume après dialogues, **4 `DOORANIM COMPLETE`**, 2 caisses transformées et pickups, **12 `PICKUPMINI START` / 12 `END`** sur les deux sessions (miniatures non bloquantes). Déplacements, armes, HELP standalone, HUB.
6. **Combat** : reprise sauvegarde V11 `slot04` **5604 B**, 3 ripostes du Malwrath sprite 322 (`MONSTERRETAL COMMIT`), chacune après animation et `MALWRATHPROJECTILE CLEAR`, HP/armor modifiés ; le gameplay continue.
7. **Cycle mémoire complet** : premier HUB→EXIT puis LOAD V11→deuxième HUB→EXIT. **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=3721ecf7`** ; aucune écriture de sauvegarde parasite, checkpoint inchangé.
8. **Budget** : **2× `HEADROOM_OK`** ; marges heap8 **28436 / 27624 B**, DMA **69396 / 68584 B** ; plus grand bloc heap8 gameplay **61428 B**. `shapeData=0x0 mediaTexels=0x0` à **13 frontières** relevées. **7 `NATIVEFRAME BOUNDARY-INLINE`** diagnostics connus non fatals. Aucun panic, Guru Meditation, watchdog, abort ni erreur d'allocation critique dans la capture.

## Verdict, limites et suite

**Root-I : PASS matériel ciblé** avec preuve directe de **Canvas=36 B** et exercice de ses principaux chemins de durée de vie (menu, intro/StoryFit, destruction et rechargement). Limites : pas de SHA firmware dans le Serial, pas de campagne OOM/fatal ni de test exhaustif de toutes les cartes, ni de benchmark A/B. La combinaison SDL-F4 #299 repose sur les deux PASS matériels séparés et nécessite **une CI d'intégration verte** avant fusion ; ne pas lui inventer de nouveau PASS matériel.

**Code Root-I gelé après test** : seul ajout documentaire autorisé. Après merge, repartir du SHA exact de `main` ; auditer séparément le singleton identitaire `DoomRPG_t`, le global `doomRpg` et les consommateurs ABI sans supprimer cette racine prématurément. Les branches SDL-F5 et AUDIO-A sont parallèles et ne doivent pas être écrasées.



---

<a id="record-47e4344dcfb783bd"></a>

**Retained source:** `ESP32/MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md:1`

# SDL-F4 — locaux de dessin/images typés natifs : PASS hardware classic CYD

- **PR** [#299](https://github.com/Kharn27/DoomRPG-RE/pull/299), **issue** [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269).
- **Base réelle** `main=5898ba058253965d2de45234051131a65e47b525` (fusion SDL-F3 + Root-H).
- **Candidat code testé** `54831f480ef5587f4be87823dbb81fc94b7d97be` (attribution par flash de l'utilisateur ; le log ne transporte pas de SHA de firmware). Premier essai CI F4 échoué sur la vraie dépendance `DoomRPG.h` aux types SDL : corrigé avant le test matériel, sans modifier le comportement.
- **CI** [#43015398875](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43015398875) **SUCCESS** : tests image create/adopt/free/OOM/rollback, oracle différentiel de présentation (7 corps legacy/1600 opérations RGB565), garde F4, garde SDL-F3, tests Root-H, 3 builds normal/bringup/trace, audit compiledb/ELF zéro symbole `SDL_*` lié et shim non compilé.
- **Tailles des trois builds** : normal **859361 B flash / 80768 B RAM statique**, bringup **882069/80912 B**, trace **877485/80808 B** ; *identiques* à la base combinée SDL-F3 + Root-H. Aucune revendication de gain performance/mémoire.

## Frontière pérenne du code

- `esp_doomrpg_presentation.c` : deux variables `SDL_Rect` locales sont devenues **`EspNativeRect`**, structure native 4× int et géométrie identique, transmis directement à `EspNativeTexture_setClipRect` et `EspNativeTexture_fillRect`. Aucun changement raster, ordre de présentation, cadence, framebuffer ni source des textures.
- `esp_doomrpg_image_resources.c` : `SDL_Texture* texture` locale devenue **`EspNativeTexture* texture`**, résultat de l'adoption native indexed 1/4/8-bpp. Même transfert de propriété, `imgBitmap` historique inchangé, même libération `EspNativeTexture_destroy` et accounting.
- Les deux adaptateurs n'incluent plus `SDL_Video.h`. Ils conservent **explicitement `<SDL.h>` comme déclaration de types transitoire**, car `DoomRPG.h` utilise encore `SDL_Texture`, `SDL_RWops` et `Uint8`. Aucun appel SDL actif ou shim compilé. La séparation de l'ABI d'en-tête constitue une prochaine frontière indépendante ; ne pas revendiquer « SDL.h entièrement retiré ».
- `DoomRPG.h`, `Image_t`, les tests legacy et les alias du header restent inchangés ; le backing store est le PAK natif, pas le ZIP runtime. `shapeData == NULL` et `mediaTexels == NULL` restent invariants.

## Serial matériel `device-monitor-261111-131641.log`

**1634 lignes / 190105 octets**, capture commence par deux `ALIVE` puis vrai `POWERON_RESET`. Chip **ESP32-D0WD-V3**, 240 MHz, flash 4 MB, **PSRAM 0**, écran 320×240, framebuffer logique unique **160×120 RGB565 / 38400 B**, sortie nearest-neighbor ×2, PAK **241 entrées**. Structure `Render=108` observée. Aucun message `[SDL] CYD display attached`.

- **Menu/paramètres** : OPTIONS → VIDEO → thème **CLASSIC 0 → PHOSPHORE 2**, transaction config v3 réussie en SD (orientation NORMAL), retour au MAIN FNV désormais `3721ecf7` en thème 2. HELP 112 lignes paginées 0→7→14→21→28→35→42→49→56 ; retour au même menu.
- **Intro** : 9 décodages et 9 adoptions `NATIVEIMAGE` indexed 4-bpp du démarrage, menu, aide et intro ; INTRO7 taps, libération **34080 B** ; BSP Entrance `/intro.bsp`, CRC `623f34e4`, arène immutable **14095 B**, 2 sessions : `ENGINESESSION FRESH-VISIBLE` puis `RESUME-VISIBLE`.
- **Jeu** : **9 `[DIALOG] OPEN` dont un `OPEN-STANDALONE` d'aide Fire Ext, et 9 CLOSE** ; vrais opcodes 8 et 26, continuation `EV_NEXTSTATE`; **3 `DOORANIM COMPLETE`**, dont fermeture différée après tour monstre ; 2 caisses cassées/transformées au total durant première session ; **8 `PLAYERRES COMMIT`**, **8 `PICKUPMINI START` et 8 END**, avec `input=unblocked` ; mouvements/rotations/strafe, affichage HUD.
- **Premier retour menu** : HUB → système → EXIT confirmé, **`RESIDENTRESET released=18008 ... empty=1`**, `SYSEXIT MENU-READY frame=3721ecf7`. Rechargement depuis `LOAD`, checkpoint **V11 slot04 5604 B**, restauration exacte ressources/scripts/lignes/automap/monstres/topologie/positions/activation/drops selon le log, puis affichage `RESUME-VISIBLE`.
- **Deuxième retour menu : chemin mort**, non deuxième EXIT utilisateur. Trois `[MONSTERRETAL] COMMIT` Malwrath (sprite 322, 3 coups par salve), puis `PLAYERDEATH ARM`, fall/fade et `DEATHMENU READY`, sélection **MAIN** depuis l'écran de mort. **Second `RESIDENTRESET released=18008 empty=1`** et second `SYSEXIT MENU-READY frame=3721ecf7`.
- **RAM** : `2× [RAMBUDGET] RESERVE ... HEADROOM_OK`, marges `heap8=28232/27420 B` et `DMA=69192/68380 B`; `largest8=61428` en jeu. `shapeData=0x0 mediaTexels=0x0` aux **13 frontières conjointes** observées. Menu final `heap8=130700`, `largest8=86004`, dernier `ALIVE` stable.
- **Anomalies connues** : **4× `[NATIVEFRAME] BOUNDARY-INLINE`**, non fatales sur ce parcours ; **aucune occurrence** panic/Guru/WDT/abort/Backtrace/heap corruption. Pas de mesure comparative FPS ni exercice matériel exhaustif des trois formats indexed 1/4/8-bpp (les oracles hôte les couvrent), orientation inverse non exercée.

## Verdict

**PASS matériel ciblé SDL-F4**, observation du vrai classic CYD conforme aux oracles. **Code gelé après test**, clôture **documentation seulement** ; fusion autorisée explicitement par l'utilisateur. Étape suivante à choisir après relecture de `main` : supprimer progressivement les *dépendances de types SDL résiduelles dans les prototypes natifs* ou une autre petite famille, sans modifier le legacy desktop ni élargir le runtime.



---

<a id="record-fddbcfe101cfb90c"></a>

**Retained source:** `ESP32/MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md:1`

# SDL-F10 — Trois headers SDL retirés des unités natives : PASS CYD (11 novembre 2026)

## Source et périmètre
- [PR #311](https://github.com/Kharn27/DoomRPG-RE/pull/311), famille [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269).
- **Code candidat testé** `6289dc9b7862f475ed635009820026a661f8bfc1`, initialement basé sur `main=1bae29431a1b88afbb21ef4d961e852fc9199dbb` (SDL-F9 #309 fusionnée). L'identité SHA n'est **pas** inscrite dans le Serial ; attribution du firmware au commit candidat flashé par l'utilisateur, non preuve binaire indépendante.
- Périmètre fonctionnel **trois lignes de source retirées et rien d'autre** : le `#include <SDL.h>` dans `esp_doomrpg_image_resources.c`, `esp_native_startup.c` et `native_first_frame_render_wrappers.c`. Aucun changement des fonctions de chargement d'image/texture, de lifecycle startup, de la première frame, du framebuffer, des objets root, ni du PAK. `esp32_sdl.cpp` reste hors builds.
- Test F10 `sdl_f10_native_header_only_units_host.py` : restauration inverse exacte des trois fichiers sources entiers, FNV pré-F10 `2ec88848 / f7991d5e / 303ff885`. Test legacy C1 `doomrpg_image_resources_host.py` corrigé pour compiler le vrai profil natif `-DDOOMRPG_ESP32=1` (les oracles desktop/géométrie restent séparés). F4/F6 adaptaient uniquement les assertions du retrait d'include.
- **CI initiale avant rebase** : [push #43063752695](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063752695) et [PR #43063761798](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063761798), **SUCCESS** host, normal/bringup/trace et ELF. Normal **859313 B flash / 80736 B RAM statique**, bringup 882037/80880, trace 877437/80776 : identiques à F9, aucun gain heap ni CPU annoncé.

## Preuve matérielle `device-monitor-261111-181543.log`
- Log intégral disponible : **1770 lignes / 206899 octets** (deux lignes ALIVE du contexte précédent avant le seul POWERON_RESET). ESP32-D0WD-V3 dual-core 240MHz, flash 4MB, **PSRAM=0**, SD montée **240MiB**, `DoomRPG-ESP32.pak` **241 entrées**. Config native v3 chargée, interface Options→Video→Theme **0→2** sauvegardé puis retour ; HELP scrolling **0→35** et BACK.
- `PRERENDER READY` assets PAK, `RENDERSTART READY`, framebuffer partagé **160×120 RGB565 = 38400 B**, pitch **320 B**, palettes **3280 entrées / 6560 B**, mappings payload 8376 B.
- START→introduction tactile 50 ms (7 taps jusqu'à `INTROCLK PARK`)→`INTRODISP READY` récupérant **34080 B**→lecteur compact `/intro.bsp` CRC vérifié→Entrance visible. Map immutable arena **14095 B**, gameplay natif, 30 monstres, PAK sans ZIP runtime.
- Premier cycle : mouvements et rotations animés, destruction/loot de caisses, portes, scripts, dialogues. Total du log **5 ouvertures de dialogue** (4 événements + 1 standalone aide arme) / **5 fermetures**, `DIALOGCHAIN RESUME` et `opcode=19` pour les événements. **5 DOORANIM COMPLETE** (ouvertures et fermetures différées), **17 PICKUPMINI START / 17 END**, y compris Fire Ext et ramassages, sans blocage d'input.
- Première sortie HUB → SYSTEM → EXIT, `RESIDENTRESET empty=1`, `SYSEXIT MENU-READY` ; LOAD natif **V11 slot04 5604 B** avec restauration complète player/ressources/script/lines/crate/automap/monster/topology/positions et gameplay `RESUME-VISIBLE`. Deuxième cycle : ramassages, portes, combat d'un **Malwrath** avec **1× MONSTERRETAL COMMIT**, **1× MALWRATHPROJECTILE CLEAR** (3 tirs), suivi de combats et mutations jouables, puis deuxième sortie au menu.
- **2× HEADROOM_OK** : marges heap8 **28268 / 27456 B**, marges DMA **69228 / 68416 B**, cible audio réservée 57344 B ; **2× RESIDENTRESET** libèrent chacun **18008 B**, `empty=1` ; **2× SYSEXIT MENU-READY frame=3721ecf7`** (thème 2) ; **13** vérifications `shapeData=0x0 mediaTexels=0x0`. Aucun `panic`, `Guru`, `WDT`, `abort` ou `ERROR`. Les 7 occurrences «fail» sont les mentions attendues `fail-closed` de fonctionnalités différées, non des échecs runtime. **12× NATIVEFRAME BOUNDARY-INLINE** : diagnostics anciens non fatals, la session continue jusqu'au dernier retour propre au menu.

## Rebase concurremment nécessaire et limites
- Après ce flash, `main` avait avancé par **Root-J4 #310** : vrai SHA `d41194ff2f3768d06269971dc5debeab512fd98f`. F10 a été **réintégré** au commit `6678913b735f85db614cc9b1338dacfb770f34d2` parent ce main, en conservant **octet-identiques les 7 blobs de code/tests F10**, et en ajoutant exclusivement la ligne de test SDL-F10 au workflow Root-J4 existant. **Nouveau firmware intégré non testé physiquement dans ce log** ; exiger CI combinée avant fusion, sans attribuer le PASS F10 à l'intégration Root-J4 elle-même.
- **Gel du code candidat testé après PASS ; documentation seulement**. Pas de preuve des erreurs OOM, des formats image exhaustifs, d'un benchmark A/B, ni du SHA physique. Après réussite des CI combinées et protections GitHub, fusion possible. La suite SDL doit suivre un audit concret des derniers includes/types du vrai main plutôt qu'une suppression globale de l'ABI.



---

<a id="record-794a3715a6636d83"></a>

**Retained source:** `ESP32/MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md:1`

# Root-J5 — Layout startup explicit process owner (PR #312) — CYD PASS

**Date :** 11 novembre 2026  
**Dépôt :** Kharn27/DoomRPG-RE  
**Branche :** `agent/esp32-root-j5-layout-explicit-owner`  
**Candidat flashé attribué :** `792c56f0d376010423aab1e3767efa7778926cc9`  
**Base pendant le test :** `d41194ff2f3768d06269971dc5debeab512fd98f`  
**Main vérifié après SDL-F10 #311 :** `64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5`  
**Premier commit d'intégration sur ce main :** `03c348af903d0f26c750eb632b67813cbf1276b6`

## Frontière permanente

`DoomRPG_startEngineLayout(DoomRPG_t* root, DoomRpgLayoutReport* report)` prend son propriétaire explicitement, refuse un root nul avant l'initialisation du Canvas, puis relaie exactement le pointeur vers `EspNativeEngineLayout_startupCanvas(canvas, root)`. `engine_metrics.h` expose une forward déclaration `struct DoomRPG_s`; `main.cpp` transmet le `doomRpg` de bootstrap. Suppression des **deux lectures globales** dans la fonction de LAYOUT, sans suppression de l'identité processus 1B ni de ses autres usages (teardown/fatal). Les corps des fonctions hors LAYOUT, la géométrie 160×120 / viewport 160×80, l'ordre Render_setup→startupMap→font a.bmp, les préconditions, l'idempotence, les buffers, le PAK et les mutations world sont inchangés.

## Vérifications avant hardware

- CI du candidat Root-J5 [run #43066936982](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43066936982) : SUCCESS. Tests host J2/J3/J4/J5, SDL-F9, builds PlatformIO normal/bringup/trace, audits de l'ELF.
- Test Root-J5 hôte : extraction et compilation C réelle avec `-Werror`, 4096 cycles, deux tokens roots, refus CORE/root/Canvas/Render et géométrie/colonne, cache single-attempt.
- Restauration inverse et empreintes Git exactes des blobs source `44b9f32c303b9beb5b1d48f0b3bc202ab34801c7`, header `98bf1ccd7577a38a1b0f6202fe297e04d7b26ccf` et `main.cpp` `1f510e2219aeefd1c38ac7be34627a3c7edd04a4`.
- Firmware normal : **859321 B flash / 80736 B RAM statique**, comparé au Root-J4 **859477 / 80768**. Pas d'économie runtime mesurée/affirmée.

## Test physique fourni

**Source** `device-monitor-261111-183021.log` : 1659 lignes / 192706 octets, un reset POWERON, ESP32-D0WD-V3 dual core 240MHz, flash 4 MB, **0 PSRAM**, SD 240 MiB, PAK 241 ressources.

Parcours observé : CORE (Render=108 B, Game=0 B, Canvas=36 B), LAYOUT, PRERENDER, RENDERSTART (FB 38400 B, palettes 3280), CONFIGMAP (mappings.bin), MENU ; OPTIONS/VIDEO, luminosité 100→25→100 et sauvegarde de config, retour natif ; HELP défilement, retour ; START/INTRO 50ms, `INTRODISP READY` avec **34080 B récupérés**, chargement `/intro.bsp` Entrance ; gameplay (déplacement/rotation, dialogs, portes, ramassages et miniatures) ; HUB→EXIT propre, LOAD V11 slot04 de **5604 B**, gameplay restauré avec trois ripostes Malwrath en séquences projectile et retour EXIT propre.

| Garde | Observation |
| --- | --- |
| Dialogues | 5 OPEN / 5 CLOSE (incluant standalone) |
| Portes | 4 DOORANIM COMPLETE |
| Miniatures PAK | 13 START / 13 END |
| Malwrath | 3 MONSTERRETAL COMMIT / 3 MALWRATHPROJECTILE CLEAR |
| RAM session fresh | HEADROOM_OK ; margin8 28268 B, marginDMA 69228 B |
| RAM session resume | HEADROOM_OK ; margin8 27456 B, marginDMA 68416 B |
| Teardown | 2 RESIDENTRESET released=18008 empty=1 |
| Menu après sortie | 2 SYSEXIT MENU-READY frame=3721ecf7 |
| Invariants map-wide | 13 mentions shapeData=0x0 mediaTexels=0x0 |
| Crashes | Aucun panic/Guru/WDT/abort recensé |
| Diagnostic connu | 8 NATIVEFRAME BOUNDARY-INLINE non fatals |

Les mentions `fail-closed` concernent les actions volontairement différées, non des erreurs. Ce test cible le chemin normal `esp32-cyd`, ne couvre pas les cas OOM ni tous les BSP ou assets. Le firmware n'imprime pas son SHA : la correspondance avec le candidat dépend du flash rapporté par l'utilisateur.

## Intégration après fusion parallèle SDL-F10

SDL-F10 [#311](https://github.com/Kharn27/DoomRPG-RE/pull/311) a été fusionnée à `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après la préparation de Root-J5. Le commit d'intégration `03c348af903d0f26c750eb632b67813cbf1276b6` reconstruit la branche **depuis ce main exact** : les **9 blobs J5** (code/tests) sont copiés bit-à-bit depuis le candidat `792c56f...`, et le workflow ne fait qu'ajouter l'étape J5 au workflow SDL-F10 existant. Les changements après le test ne modifient aucun de ces 9 fichiers ; ensuite, **seulement ces trois fichiers de documentation** sont ajoutés/modifiés.

La CI intégrée finale doit être vérifiée sur le SHA documentaire final avant fusion. **Aucun second PASS physique combiné SDL-F10 + Root-J5 n'est revendiqué.** Conserver `shapeData == NULL`, `mediaTexels == NULL`, et le singleton identitaire résiduel tant qu'une vraie dépendance l'utilise.

## Suite

Après merge et relecture du SHA de `main`, auditer les dernières lectures actives du singleton root dans les TU natifs. Préférer la prochaine API de propriétaire explicite **bornée**, avec harnais C réel et gel de code après PASS, sans débrancher d'un coup les chemins fatal, SDL ou audio.



---

<a id="record-0e165f3a5d47b596"></a>

**Retained source:** `ESP32/MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md:1`

# SDL-F11 — Menu natif et mappings.bin sans alias mémoire SDL — PASS CYD (11 novembre 2026)

## Périmètre et source
- [PR #313](https://github.com/Kharn27/DoomRPG-RE/pull/313), [audit SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269).
- **Code candidat matériel** `2ee383d106e28f454934457a275d82e598d3d404`, parti du `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après SDL-F10 #311. Le Serial n'affiche **aucun SHA du firmware** : attribution au candidat flashé par l'utilisateur, non preuve binaire autonome.
- Dans `ESP32/src/esp_native_menu_storage.c` : `SDL_calloc/memset/free` → `calloc/memset/free`, imports libc explicites. Dans `ESP32/src/esp_legacy_config_mappings_startup.c` : 4 `SDL_malloc` → `malloc`, 4 `SDL_free` → `free`, retrait des imports SDL.h et SDL_Video.h ; stockage des quatre tableaux identique, politique PAK/scratch-framebuffer/rollback/fail-closed et Root-J4 token inchangés. `ESP32/include/SDL.h` confirme que ces macro-aliasses sont exactement libc et reste oracle de compatibilité, hors code natif requis.
- Test `sdl_f11_native_menu_mappings_libc_host.py` : restitution inverse complète des deux sources C et FNV pré-F11 `6c8e1881` / `4c38ad34`, 0 alias SDL actif ; test historique de parseur FNV `4ab5b50f` conservé par restauration de l'orthographe des 4 malloc ; Root-J4 strict Git SHA et **4096 cycles C** préconditions/deux owners/fail-closed. CI sur candidat [push #43069096976](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069096976) et [PR #43069193193](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069193193) **SUCCESS**, normal **859313 B flash / 80736 B RAM statique**, bringup **882037/80880**, trace **877437/80776**, identiques F10.

## Preuve physique : `device-monitor-261111-184458.log`
- **1586 lignes / 181207 octets**, un `[ALIVE]` du cycle précédant avant le seul `POWERON_RESET`. CPU ESP32-D0WD-V3, 240MHz, flash 4MB, **PSRAM=0**, SD 240 MiB, PAK 241 entrées, config v3 (brightness 100, orientation INVERSE, theme 0) ; `MENUSTORAGE INIT` 496B, `STARTUP READY` logo j.bmp, `PRERENDER READY`, `RENDERSTART READY` framebuffer 160×120 RGB565 38400B/pitch320, palettes 3280 / 6560B.
- Mappings démarrés avec les 4 allocations natives : `mappings.bin=8392B`, **payload=8376B**, `texelOffsets=592`, `bitShapeOffsets=1300`, `textures=152`, `sprites=252`, `largestAlloc=5200B`, `CONFIGMAP READY`, heap8 après mapping=126092B. Scratch = framebuffer, pas de heap temporaire map-wide.
- OPTIONS→VIDEO→BRIGHTNESS 100→75, config sauvegardée ; retour BACK. HELP 112 lignes, défilement jusqu'à 105 puis BACK ; nouveau jeu, intro tactile, `INTRODISP READY` récupère **34080B**, `/intro.bsp` CRC 623f34e4 vérifié, carte Entrance, native runtime arena 14095B, gameplay jouable. Premier cycle : dialogues, armes, caisses, 2 portes, ramassages, HUD/HUB, système EXIT sans sauvegarde.
- MENU_MAIN → LOAD **V11 slot04 5604B** et restauration complète player/ressources/script/lines/crates/automap/monstres/topologie/positions/activation/drops ; `RESUME-VISIBLE` ; second cycle : porte, attaque Malwrath (3 tirs projectile 204) **1× `MALWRATHPROJECTILE CLEAR`**, **1× `MONSTERRETAL COMMIT`** et gain/perte HP/armure cohérents, mort du monstre + gibs et drop, pickups, EXIT propre.
- **5× `DIALOG OPEN` (dont une standalone) / 5× CLOSE**, **4× `DOORANIM COMPLETE`**, **16× `PICKUPMINI START` / 15× END** : la dernière animation de ramassage démarre juste avant l'ouverture HUB puis le retour volontaire au menu, sans blocage ni erreur ; ce log ne prouve pas la fin temporelle de la dernière miniature. **8× `NATIVEFRAME BOUNDARY-INLINE`** diagnostics non fatals.
- **2× `HEADROOM_OK`** : heap8 margins **28268/27456B**, DMA margins **69228/68416B**, réserve cible 57344B ; **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=1945fafa`**, **13× `shapeData=0x0 mediaTexels=0x0`**, 0 `ERROR`/`FAILED`/panic/Guru/WDT/abort. Résultat **PASS CYD ciblé**, pas de benchmark A/B runtime, format PAK extrême, OOM, ni preuve hardware du SHA.

## Rebase concurrent Root-J5 et limites
- Pendant le flash, **Root-J5 [#312](https://github.com/Kharn27/DoomRPG-RE/pull/312)** a avancé `main` au SHA réel `d819cf41884a8635253c24aa817ae2cf53b5854b`. Code F11 réintégré au commit `1ececac966314c8185ac66b17faf76847bb2f373` parent de ce `main`, avec **les deux blobs de sources C, le test F11 et l'oracle mappings identiques au candidat testé** ; le harnais Root-J4 combine l'inverse des alias F11 avec le nouveau nettoyage de l'appel layout Root-J5, le workflow combine F11 et Root-J5 sans perdre les tests.
- **Ce log physique prouve F11 testé isolément de Root-J5, pas le firmware conjoint post-rebase.** CI combinée finale requise avant merge ; ne pas déclarer hardware PASS pour la combinaison sans flash. **Après test, candidats code gelés ; modifications documentaires seulement**. Ne pas réintroduire SDL, ZIP runtime, `shapeData` ou `mediaTexels` globaux dans les jalons futurs.



---

<a id="record-d49d79abaef3cdca"></a>

**Retained source:** `ESP32/MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md:1`

# Root-J6 — Teardown fatal avec identité processus explicite — PASS CYD

**Date :** 11 novembre 2026  
**PR :** [#314](https://github.com/Kharn27/DoomRPG-RE/pull/314)  
**Issue :** [Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302)  
**Branche :** `agent/esp32-root-j6-fatal-teardown-explicit-owner`  
**Candidat attribué au firmware flashé :** `0d14cb81d502d7d659e31cc1a0327169716ab3e3`  
**Base exacte du candidat :** `d819cf41884a8635253c24aa817ae2cf53b5854b` (Root-J5 fusionné)  
**Main après fusion SDL-F11 #313 :** `077e1890e1b567ce8abd7ebbe48e3ca517fae1a2`  
**Intégration Root-J6 sur le nouveau main :** `9ec7a5470216fc198d09ef87d78b60536f8136e3`

## Périmètre

La fonction native `ESP32/src/engine_stubs.c::DoomRPG_FreeAppData(DoomRPG_t* doomrpg)` vérifie désormais `doomrpg != NULL && doomrpg == doomRpg` avant toute libération, au lieu de vérifier seulement le global `doomRpg`. Elle passe le **paramètre explicite** `doomrpg` au destructeur Canvas, au lieu de relire le global.

L'entrée fatale `DoomRPG_Error()` continue de transmettre la véritable identité du processus, et la durée de vie de l'objet identitaire de 1 octet reste intacte. L'ordre des libérations reste **menu → render → canvas**, et les pointeurs propriétaires sont remis à NULL. Aucune création d'allocation, de framebuffer, de cache, de ZIP runtime ou de mutation gameplay ; audio et SDL hors champ. L'objectif est de fermer un chemin dangereux de teardown sur un root étranger, **pas** de récupérer artificiellement 1 octet.

## Validation hôte et CI avant matériel

- Le test ajouté `ESP32/test/root_j6_fatal_teardown_owner_host.py` restitue le **blob Git entier** d'origine de `engine_stubs.c` (**`cb5105f498161d2ce4f4679f4edb84435e7cb68a`**) par inversion des deux changements de production seulement.
- Il extrait et compile le vrai corps C de `DoomRPG_FreeAppData` avec `cc -Werror` et exécute **4096 cas** incluant root live/étranger/nul, identity non initialisée, les huit masques des trois propriétaires, l'ordre menu/render/canvas et les doubles appels. Refus sans mutation pour root incorrect ; libération once-only correcte pour le root live.
- Gardes Root-I/J5 et `ESP32/scripts/build_engine.py` adaptés pour contrôler le passage explicite du root et sa vérification. Tests SDL-F10 et tous les autres oracles conservés.
- CI candidat [PR #43071720850](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071720850) et [push #43071710278](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071710278) : **SUCCESS** (host, builds normal/bringup/trace, audits ELF). Cela valide les trois configurations compilées ; pas de mesure de performance runtime isolée.

## Log du vrai classic CYD

Source : **`device-monitor-261111-190156.log`**, **1666 lignes / 194236 octets**, une ligne ALIVE provenant de la session précédente puis un seul `POWERON_RESET`.

- ESP32-D0WD-V3 dual core 240 MHz, flash 4 MB, **PSRAM=0** ; SD montée (240 MiB), PAK natif **241 ressources**.
- CORE prêt (Render=108 B, Game=0 B, Canvas=36 B) ; LAYOUT 160×120 / viewport 160×80 ; PRERENDER et RENDERSTART prêts, framebuffer **38400 B** partagé ; CONFIGMAP prêt, `mappings.bin` 8392 B, payload **8376 B**.
- HELP 112 lignes, défilement jusqu'à 35 puis BACK ; OPTIONS→VIDEO→LUMINOSITE **75→100** sauvegardée sur SD puis retour menu ; START→intro narrative de 50ms, `INTRODISP READY` libérant **34080 B** puis `/intro.bsp` Entrance et gameplay normal.
- Premier gameplay : `3 DIALOG OPEN` (dont 1 standalone) et `3 CLOSE`, `4 DOORANIM COMPLETE`, `11 PICKUPMINI START` et `11 END`, HUB→EXIT sans écriture de sauvegarde. LOAD V11 **slot04, 5604 B**, reprise du gameplay avec **4 MONSTERRETAL COMMIT** et **4 MALWRATHPROJECTILE CLEAR** (chaque attaque terminée) ; second HUB→EXIT ; HELP→BACK après retour.
- Deux réserves mémoire **HEADROOM_OK** : heap8 margin **28268 B / 27456 B**, DMA margin **69228 B / 68416 B**. Les deux `RESIDENTRESET` rendent **18008 B** avec `empty=1`. Les deux `SYSEXIT MENU-READY` retrouvent `frame=1945fafa` et `resident=empty`. **13 confirmations** `shapeData=0x0 mediaTexels=0x0`.
- Aucun panic, Guru Meditation, WDT, abort ni `FAIL` opérationnel. **5 `NATIVEFRAME BOUNDARY-INLINE`** non fatals, diagnostics préexistants. Les mentions `fail-closed` sont des limitations de gameplay différé et non un échec du boot.

**Limites de la preuve :** le firmware ne journalise pas son SHA. Le PASS est attribué au candidat d'après le flash utilisateur, sans authentification binaire indépendante. Le scénario `DoomRPG_Error`/OOM n'a **pas été déclenché sur matériel** : la fermeture des roots étrangers est couverte par le harnais C plutôt que par un crash délibéré sur le CYD. Pas de test de tous les BSP, pas de benchmark A/B.

## Fusion parallèle SDL-F11 et gel post-test

Après ce test, [SDL-F11 #313](https://github.com/Kharn27/DoomRPG-RE/pull/313) était déjà fusionnée, vrai `main=077e1890e1b567ce8abd7ebbe48e3ca517fae1a2`. La branche Root-J6 est reconstruite à partir de ce SHA par le commit `9ec7a5470216fc198d09ef87d78b60536f8136e3`. **Les cinq blobs J6** suivants sont repris octet pour octet du candidat testé : `ESP32/src/engine_stubs.c`, `ESP32/scripts/build_engine.py`, `ESP32/test/root_i_canvas_backref_host.py`, `ESP32/test/root_j5_layout_owner_host.py`, `ESP32/test/root_j6_fatal_teardown_owner_host.py`. Le workflow est composé sur la version SDL-F11 courante : tous les gardes F11 et J6 sont présents.

**Ce n'est pas un deuxième PASS physique conjoint SDL-F11+Root-J6.** Le code J6 est gelé : seul le rapport et les deux documents de statut sont ajoutés après intégration. La CI combinée sur le dernier SHA de documentation doit être **SUCCESS** avant la fusion. Aucun autre changement firmware ne doit être attribué au log J6.

## Suite

Après fusion, relire le **vrai `main`** et son SHA, `ESP32/PORTING_STATUS.md`, `ESP32/DOCUMENTATION.md` et ce milestone. Auditer les dépendances root global et SDL encore réellement utilisées avant de choisir un nouveau jalon borné. Conserver l'identité processus tant que `DoomRPG_Error` en dépend ; ne pas réécrire l'ABI desktop pour retirer 1B symbolique. Pour SDL, reprendre le fil SDL-F12 à partir du dernier main et ne pas chevaucher une PR déjà ouverte. Toujours tester `esp32-cyd` normal et préserver le backing store PAK et les invariants NULL.



---

<a id="record-7e5c436a146d19f4"></a>

**Retained source:** `ESP32/MILESTONE_PR315_SDL_F12_ENGINE_STUBS_LIBC_CYD_PASS.md:1`

# SDL-F12 — propriétaires root/layout sans alias mémoire SDL — PASS CYD

**Date :** 11 novembre 2026  
**PR :** [#315](https://github.com/Kharn27/DoomRPG-RE/pull/315)  
**Issue :** [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269)  
**Branche :** `agent/esp32-sdl-f12-engine-stubs-libc`  
**Commit firmware candidat flashé :** `8228cd503b693e01813c89d2fc408966e46ac574`  
**Base GitHub exacte :** `b46049fc15ccafd817abc5235e745dd07920acf0` (fusion Root-J6 #314)

## Périmètre de production

Dans **`ESP32/src/engine_stubs.c` uniquement**, 3 appels `SDL_malloc`, 6 appels `SDL_free` et 7 appels `SDL_memset` deviennent leurs appels libc directs `malloc/free/memset`. Ajout explicite de `<string.h>`. Les macros de `ESP32/include/SDL.h` étaient des alias directs des mêmes fonctions, sans heap SDL.

**Inchangés** : tailles/arguments et ordre des allocations, responsables de libération, réentrance/layout, gestion OOM/fatal, propriétaire de l'identité processus Root-J6, garde `doomrpg == NULL || doomrpg != doomRpg`, destructeurs menu→render→canvas, framebuffer partagé 160×120 RGB565, fichiers PAK/SD, géométrie/rendu, monde, état gameplay et rollback. Les types et fonctions ABI `SDL_Rect`, `SDLVideo_t`, `sdlVideo`, `SDL.h`, `SDL_Video.h`, `SDL_CloseAudio`, `SDL_Close` restent volontairement dans la frontière.

## Oracles et CI

- `ESP32/test/sdl_f12_engine_stubs_libc_host.py` reconstruit **octet par octet la totalité** de `engine_stubs.c` antérieur à F12 à partir des 16 substitutions (et de l'include) : **blob Git `47783298dfcc4824585ef6fbd733ade6a1d5402b`** sur la base Root-J6, vérifié aussi par GitHub `create_blob`.
- Les oracles historiques Root-J5 et Root-J6 inversent d'abord F12 pour garder les SHA historiques ; constructeur/teardown Canvas et Render continuent de compiler/exécuter le C réel, dont **4096 cycles**, OOM et ordre de libération. Les FNV d'origine ne sont pas affaiblis. SDL-F10/F11, Root-J2/J3/J4 et les autres gardes sont maintenus.
- CI du commit matériel : [push #43076366303](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43076366303) et [PR #43076378039](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43076378039) **SUCCESS**, trois builds PlatformIO, compiledb, comparateurs d'ELF. Normal **859321 B flash / 80736 B RAM statique**, bringup **882053/80880**, trace **877445/80776**. Aucune économie dynamique annoncée ni optimisation de présentation.

## Log Serial matériel normal `esp32-cyd`

**Source :** `device-monitor-261111-192453.log`, **1783 lignes, 205807 octets**, première ligne ALIVE de la session précédente, puis seul `POWERON_RESET`. Le SHA n'est pas affiché par le firmware ; le PASS est attribué au commit flashé d'après le contexte utilisateur, sans confirmation binaire indépendante.

- **Matériel/stockage :** ESP32-D0WD-V3 2 cœurs 240MHz, 4MiB flash, **PSRAM=0** ; SD 240MiB montée, `DoomRPG-ESP32.pak` indexé 241 entrées. CORE/PRERENDER/LAYOUT/RENDER/MAPPINGS/MENU READY ; `Render=108 Game=0 Canvas=36`, PAK `mappings.bin=8392 B`, payload **8376 B**, unique framebuffer RGB565 **38400 B**, affichage ×2 320×240.
- **UI pré-gameplay :** OPTIONS→VIDEO→THEME 0→1 écrit en config v3, BACK ; HELP 112 lignes, pagination descendante jusqu'à 56 puis remontée et BACK. START→intro avec texte/touch 50ms, `INTRODISP READY` récupérant **34080 B** ; Entrance `/intro.bsp`, CRC32 `623f34e4`, arena immutable **14095 B**, plusieurs scènes/dialogues/portes/loot.
- **Gameplay :** **5 `DIALOG OPEN` / 5 `CLOSE`**, dont 1 standalone, **4 `DOORANIM COMPLETE`**, **14 `PICKUPMINI START` / 14 `END`**. HUB→EXIT sans SAVE ; LOAD V11 `slot04` **5604 B** (restauration script/ressources/lignes/automap/monstres/topologie/position/activation/drops), reprise visible ; **3 `MONSTERRETAL COMMIT` et 3 `MALWRATHPROJECTILE CLEAR`** (triple tir 204). Second EXIT sans SAVE et menu retrouvé.
- **Mémoire / propreté :** 2×`HEADROOM_OK` avec margins heap8 **28268 et 27456 B** ; DMA **69228 et 68416 B** ; 2×`RESIDENTRESET` chacun **released=18008 empty=1**, 2×`SYSEXIT MENU-READY` `frame=e687f0c7`, 13×`shapeData=0x0 mediaTexels=0x0` ; aucune trace panic/Guru/WDT/abort/Backtrace. 11 diagnostics `NATIVEFRAME BOUNDARY-INLINE` préexistants non fatals, aucune preuve d'un défaut nouvelle migration.

**Interprétation :** **PASS matériel ciblé SDL-F12 + Root-J6 combinés**, supérieur à la simple CI du rebase. Le chemin `DoomRPG_Error` / OOM n'a pas été provoqué sur carte et reste prouvé par tests C hôte seulement ; ne pas revendiquer tous les niveaux, tous les événements ou un profil de performance A/B. Aucune PSRAM, aucune lecture ZIP runtime, aucun buffer map-wide ni doublon du framebuffer.

## Gel et suite

**Après ce test, seul ce rapport, `ESP32/PORTING_STATUS.md` et `ESP32/DOCUMENTATION.md` sont autorisés à changer sur F12.** La CI du SHA de documentation doit rester verte avant fusion, et `main` réel doit être relu juste après merge. La suite SDL doit commencer par l'inventaire du code compilé restant (types de compatibilité vidéo, stubs ABI et éventuels alias mémoire dans d'autres TUs), puis prendre une frontière F13 autonome, pas supprimer tous les headers/stubs en bloc. Le portage audio Bluetooth et les autres sujets sont indépendants de SDL-F12.



---

<a id="record-95c8711abd06d304"></a>

**Retained source:** `ESP32/MILESTONE_PR318_SDL_F14_VIDEO_MIRROR_CYD_PASS.md:1`

# SDL-F14 — miroir vidéo SDL inerte retiré — PASS sur classic CYD

**Date :** 11 novembre 2026  
**PR :** [#318](https://github.com/Kharn27/DoomRPG-RE/pull/318)  
**Issue :** [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269)  
**Branche :** `agent/esp32-sdl-f14-retire-video-mirror`  
**Base `main` exacte (après fusion F13) :** `7cd69d5ab4b14e955ed3748a1f93115f8c217c38`  
**Commit firmware candidat matériel :** `03e184c7aca5e9b37bc1fd79f346ef4289378513`

## Périmètre et non-régressions

Un seul TU de production modifié : `ESP32/src/engine_stubs.c`, retrait de `SDLVideo_t sdlVideo`, `SDL_GetVideo` et `SDL_InitVideo` no-op. Le faux `SDL_Renderer* = 1` de la façade n'est plus nécessaire : le véritable framebuffer 160×120 RGB565 et la présentation TFT sont possédés par `PlatformVideo`. Aucune mutation des chemins fatals `SDL_Close`/Root-J6, fermetures audio `SDL_CloseAudio`, `fluidSynth`, prototypes desktop dans `src/SDL_Video.h`, `SDL.h`, `SDL_Rect`, du PAK/SD, des cartes, du gameplay, des allocations ou de la logique écran.

L'oracle `ESP32/test/sdl_f14_video_mirror_host.py` reconstruit la **source C entière** d'avant ce jalon, blob Git **`de49f01a5883b6c3d8cc2616e0902fe28716b161`** (indépendamment vérifié via GitHub Git Blob), et scanne **359 sources natives** ; `xtensa-esp32-elf-nm` confirme les 3 symboles absents de chacun des trois ELF. Les tests F13 et F12 composent l'inversion F14, **tous les oracles Root-J2..J6 et SDL-F10..F13 sont préservés**.

CI candidat sur `03e184c7aca5e9b37bc1fd79f346ef4289378513` : [push #43082985063](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43082985063) et [PR #43083061290](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43083061290) : **SUCCESS**, tous les tests C/Python, trois PlatformIO, compiledb/ELF. Firmware normal **859321 B flash / 80736 B RAM statique**, bringup **882053/80880 B**, trace **877445/80776 B**. Flash normal/trace -8 B par rapport à F13 ; aucun gain de heap ni de performance inféré.

## Vraie preuve matérielle

**Source unique :** `device-monitor-261111-202334.log`, **1528 lignes / 180854 octets**. Une première ligne `[ALIVE]` est antérieure au redémarrage, puis une **unique** séquence `rst:0x1 (POWERON_RESET)`. Toutes les validations suivantes correspondent à la séquence complète après reboot ; pas d'autre reset ni trace de panic.

- **Démarrage :** classic CYD ESP32-D0WD-V3 dual-core 240MHz, 4MB flash, **PSRAM = 0 B** ; SD montée 240MiB, PAK **241 entrées**, framebuffer natif 160×120×16bits = **38400 B** à ×2 sur TFT 320×240. `Render=108 Game=0 Canvas=36`, CORE/LAYOUT/PRERENDER/RENDERSTART/MAPPINGS/MENU READY, mappings payload **8376 B**.
- **Options, retour et intro :** VIDEO→THEME **1→0**, LUMINOSITÉ **50→100%** avec deux commits SD-v3 et BACK to MENU_MAIN, FNV final **1945fafa** pour le thème choisi. START→ST_INTRO→FINAL-CONTINUE→`INTRODISP READY recovered=34080` ; `/intro.bsp` Entrance CRC32 **623f34e4**, immuable arena **14095B** ; bootstrap/gameplay natifs.
- **Gameplay réel :** **2 `[DIALOG] OPEN` et 2 CLOSE**, **4 DOORANIM COMPLETE**, **12 PICKUPMINI START / 12 END** non bloquants. Premier HUB EXIT→MENU ; LOAD fichier **`/DoomRPG-ESP32-slot04.sav` V11 5604 B** restauration ressources, scripts, lines, crates, automap, monstres/topologie/positions/activation/drops puis RESUME-VISIBLE. **3× `MONSTERRETAL COMMIT`** et **3× `MALWRATHPROJECTILE CLEAR`** des triple tirs 204, tirs `MONSTERCOMBAT COMMIT` jusqu'à mort du monstre ; second HUB EXIT→MENU.
- **Résilience et RAM :** 2× `advisory=HEADROOM_OK`, marges `heap8` **28268 / 27456B** et DMA **69228 / 68416B** ; 2× `RESIDENTRESET` libère **18008 B** avec `empty=1`; 2× `SYSEXIT MENU-READY frame=1945fafa session=off resident=empty`, checkpoint inchangé. **13 occurrences** `shapeData=0x0 mediaTexels=0x0`, et **0 crash / Guru / panic / WDT / abort / ERROR / FAILED**. Une ligne `NATIVEFRAME BOUNDARY-INLINE` : diagnostic préexistant non fatal, sans rapport causal avec F14 débranchant trois symboles inertes.

## Ce que ce PASS ne prouve pas

Le HELP/ABOUT **n'est pas parcouru** pendant cette session (les tests existants le couvrent par ailleurs, pas ce log). Aucun chemin fatal/OOM n'est volontairement forcé, pas de stress autres cartes, pas de benchmark A/B RAM/perfs. Serial n'imprime pas le SHA du firmware ; correspondance avec le commit candidat attribuée au flash utilisateur, non authentification du binaire.

**Décision :** PASS pour le périmètre F14 testé et non-régression des interfaces natives. Après ce test, **exclusivement commit documentaire** sur 3 fichiers (`MILESTONE_PR318_SDL_F14_VIDEO_MIRROR_CYD_PASS.md`, `PORTING_STATUS.md`, `DOCUMENTATION.md`), CI finale obligatoire avant fusion #318. Ensuite relire le vrai `main` GitHub et faire un inventaire des entrées `SDL_Close`, `SDL_CloseAudio`, `SDL.h` et fatal Root-J6 avant de toucher aux interfaces encore reliées.



---

<a id="record-f4cd1713775e9b92"></a>

**Retained source:** `ESP32/MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md:1`

# SDL-F16 — fermeture SDL no-op retirée du chemin fatal — PASS classic CYD

**Date :** 11 novembre 2026  
**PR :** [#320](https://github.com/Kharn27/DoomRPG-RE/pull/320)  
**Issue :** [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269)  
**Branche :** `agent/esp32-sdl-f16-retire-fatal-close-facade`  
**Base exacte `main` après fusion F15 #319 :** `e432ffa7ff09d8332a286896dcb4a138a62aa024`  
**Tête candidate testée sur CYD :** `0a19c57bb824aff644bd6c3c024d2d9662ae40d9`  
**Log matériel :** `device-monitor-261111-211704.log` (1471 lignes, 167370 octets)

## Frontière native (un seul TU de production)

`ESP32/src/engine_stubs.c` retire l'include `SDL_Video.h` et les derniers points d'entrée **vides** `SDL_CloseAudio` et `SDL_Close`, ainsi que leurs invocations dans `DoomRPG_Error`. L'original exécutait `DoomRPG_FreeAppData(doomRpg)`, deux no-op et `exit(0)` ; le nouveau effectue **la même libération** immédiatement suivie de `exit(0)`. Aucune ressource audio SDL ou vidéo matérielle n'était possédée par ces no-op. Préservation de la chaîne réelle menu→render→canvas, garde d'identité Root-J6, detach du framebuffer `PlatformVideo`, même formatage et logs de l'erreur fatale ; native audio intent reste `backend=silent`, sans I2S/BT. Les typedefs de compatibilité `SDL_Rect` dans `ESP32/include/SDL.h`, `src/SDL_Video.h` desktop et autres headers de référence ne sont pas supprimés. Aucun retour au ZIP runtime, aucun `shapeData` map-wide, aucun `mediaTexels`.

## Oracles + CI avant le test physique

- Reconstruction inverse de la **source entière** `engine_stubs.c` pré-F16, git blob **`d20b081200a75226d88a7b5279142eab178fd508`** confirmé séparément par GitHub. Chaîne historique F16→F15→F14→F13→F12 reconstruite sans changer les baselines.
- Test `ESP32/test/sdl_f16_fatal_close_facade_host.py` : compile **les vrais corps C avant/après `DoomRPG_Error`**, 5 entrées formatées (normale, format %, texte long tronqué, entier et texte borné), `cc -std=c11 -O2 -Wall -Wextra -Werror`, compare sorties octet pour octet, vérifie `DoomRPG_FreeAppData` une fois avant `exit(0)`, jamais de retour normal.
- `Root-J6` reste 4096 cas C compilés pour pointeurs et ordre de destruction ; **359 sources/headers** natives inventoriées hors `esp32_sdl.cpp` non compilé ; trois ELF sans `SDL_Close` ni `SDL_CloseAudio` ; test F12 corrigé pour exiger `SDL_Video.h` dans son **état historique reconstruit**, non dans le source actuel.
- CI tête `0a19c57bb824aff644bd6c3c024d2d9662ae40d9` : [push #43092970321](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092970321) et [PR #43092980150](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092980150) **SUCCESS / 150 étapes chacune**. Normal `esp32-cyd` flash **859317B**, RAM statique **80736B** ; bringup **882049/80880B**, trace **877441/80776B**. **−4B** flash par profil vs F15, RAM identique ; aucune revendication de gain heap dynamique/performance.

## Validation matérielle `esp32-cyd`

- Trois lignes `ALIVE` de la session précédant l'unique `POWERON_RESET` (flash utilisateur), puis démarrage normal et prolongé ; chip ESP32-D0WD-V3 rev3 dual-core 240MHz, flash 4194304 B, **PSRAM=0** ; microSD **240MiB**, `DoomRPG-ESP32.pak` indexé **241** entrées ; framebuffer logique **160×120 RGB565 = 38400B**, présentation x2.
- MENU_MAIN→Options→Video→Back→Options→BACK : retour opaque modèle **FNV=1945fafa**, touch réarmé. HELP `112` lignes, **six PAGE-DOWN** (0→7→14→21→28→35→42), puis BACK vers MENU_MAIN exact **FNV=1945fafa**.
- START→intro complète (7 TAP, pages/texte)→`INTRODISP READY recovered=34116B`→`BSPREAD /intro.bsp` map Entrance CRC32 **623f34e4**, arène runtime immutable **14095B**→`FRESH-VISIBLE` ; sans dépendance ZIP. Gameplay : actions MOVE/TURN/STRAFE, une caisse transformée et ramassée, dialogues scientifiques natifs script (`opcode=8`), dialogue déplacement `opcode=26`, une aide arme standalone : **4 `DIALOG OPEN` classiques + 1 `OPEN-STANDALONE`, 5 `CLOSE`**. **4 `DOORANIM COMPLETE`**, **12 miniatures `START` / 11 `END`** ; la dernière miniature démarre juste avant HUB→EXIT, le teardown arrête la session volontairement, donc pas de fin attendue dans cette trace. `NOTE APPEND` non observé.
- Premier HUB→SYSTEM→EXIT confirmé **sans écriture de sauvegarde**, `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=1945fafa`. MAIN→LOAD **slot04 V11 5604B**, `resources/script/lines/crates/action removals/automap/monsters/topology/position/activation/drops` restaurés, `RESUME-VISIBLE`. Sur checkpoint : Malwrath sprite 322 attaque, **trois tirs / un `MALWRATHPROJECTILE CLEAR`**, **un `MONSTERRETAL COMMIT`** (joueur 34→28 HP, armure 23→17), puis **un `MONSTERCOMBAT COMMIT`** (ennemi 11→0 HP), gore natif et loot ramassé. Deuxième HUB→SYSTEM→EXIT confirmé ; **deuxième retour MENU-READY** même FNV.
- **Deux `HEADROOM_OK`** : heap8 margins **28468B et 27656B**, DMA margins **69428B et 68616B** ; **deux `RESIDENTRESET released=18008 empty=1`**, **deux `SYSEXIT MENU-READY frame=1945fafa`**, 13 messages avec `shapeData=0x0 mediaTexels=0x0` ; 0 panics/Guru/WDT/watchdog/abort/ERROR/FAILED. Quatre messages `NATIVEFRAME BOUNDARY-INLINE` préexistants (pas de panne) ; aucun `DoomRPG_Error` volontaire, OOM ni test de toutes les maps. Pas de SHA firmware imprimé en Serial : l'attribution résulte du flash de la branche F16 par le testeur.
- **Verdict dans frontière F16 : PASS matériel.** Post-test : modifier uniquement ce rapport + `PORTING_STATUS.md` + `DOCUMENTATION.md`, faire CI finale **push + PR** avant merge. Aucune ligne C/CPP, header, script, tests ou workflow ne doit changer après le firmware flashé.

## Suite après fusion

Lire le **main GitHub réel et son SHA**, puis `PORTING_STATUS.md`, `DOCUMENTATION.md` et ce rapport. Auditer avant de modifier `ESP32/include/SDL.h` et les types/macros actifs (p.ex. `SDL_Rect`, `SDL_Texture`, `SDL_Color`), l'absence des unités SDL dans compiledb / ELF, et leur propriété ESP32-native. Créer un jalon F17 seulement avec une frontière sûre et des consommateurs prouvés, ne pas supprimer le header/ABI desktop `src/SDL_Video.h` de référence. Construire et tester le firmware normal sur le vrai CYD avant documentation et fusion. SDL peut être presque terminée, mais ne pas déclarer `SDL-free` sans preuve d'inventaire source et binaire.



---

<a id="record-595ffa122d522ba4"></a>

**Retained source:** `ESP32/MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md:1`

# SDL-F21 — ABI Z_Zone native détachée de SDL.h : PASS classic CYD

## Portée et provenance
- PR : https://github.com/Kharn27/DoomRPG-RE/pull/328, suivi https://github.com/Kharn27/DoomRPG-RE/issues/269
- Base exacte : `fcc79365fa278af013183031396181a46eede940` sur `main`.
- Tête **code/test** soumise sur CYD : `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee`. Le code C/H n'a pas changé depuis `abac0c91f1ae43295e69b8ec81bc9ebe7c4da8fe`.
- `engine_stubs.c` : garde SDL.h uniquement pour hôte/desktop/oracle geometry ; les définitions réelles des quatre fonctions `Z_{Malloc,Calloc,Realloc,Free}` utilisent `DOOMRPG_ZONE_CALL`.
- `src/Z_Zone.h` : `#include <stddef.h>` explicite ; `DOOMRPG_ZONE_CALL` vide en ESP32, alias `SDLCALL` en desktop. Corps des fonctions, appels libc, nombres d'allocations, tailles de propriétaires, RNG, PAK, framebuffer, sauvegardes et comportements inchangés.
- Nouveau test `ESP32/test/sdl_f21_zone_call_boundary_host.py` et inversions F12/F16/F19 : deux blobs Git antérieurs exacts (dont header CRLF) + compilation/exécution réelle des quatre wrappers old/new native/desktop. Oracles historiques conservés.

## CI du candidat matériel
- Push https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251295021 — SUCCESS, 156/156.
- PR https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251308717 — SUCCESS, 156/156.
- Trois builds PlatformIO, compiledb, ELF et tests hôte passent. Flash/RAM statique strictement équivalents à SDL-F20 : normal `859757/80736` B ; bringup `882541/80880` B ; trace `877909/80776` B. Ce ne sont pas des mesures heap dynamique.

## Vérité matérielle : Serial normal esp32-cyd
- Fichier : `platformio-device-monitor-261112-180431.log`, 1940 lignes / 240652 octets ; SHA256 `d9cbac1253a64f6e37f04f06020fe9dc53ec0855cc17db35d25879adf8e221a5`.
- Démarrage ROM complet, `rst:0x1 (POWERON_RESET)` unique, ESP32-D0WD-V3 240 MHz, flash 4 Mo, PSRAM=0, PAK=241 et écran 160×120×2 nearest-neighbor. Pas de panic ni reset secondaire.
- HELP avec défilement et BACK, OPTIONS/BACK, START et intro complète, map `/intro.bsp` Entrance, navigation, portes, caisse transformée et prises d'objets, dialogues natifs 8 et 26 avec reprise 19, HUB/EXIT, LOAD V11 slot04 5604 B depuis menu, reprise et deuxième HUB/EXIT.
- Comptes exacts du log : `[DIALOG] OPEN` 6 / `CLOSE` 6 ; `DOORANIM COMPLETE` 7 ; `PICKUPMINI START` 16 / `END` 16 ; `MONSTERCOMBAT COMMIT` 7 ; `MONSTERRETAL COMMIT` 5 ; `MONSTERDROP COMMIT` 2 (def=92, un cullé sur tile joueur).
- `[RAMBUDGET] RESERVE ... HEADROOM_OK` 2 fois, marges heap8 28092 B et 27280 B, `largest8=61428 B` ; `[RESIDENTRESET] released=18008 empty=1` 2 fois ; `[SYSEXIT] MENU-READY frame=4c01eb2b` 2 fois ; `[ENGINESESSION] READY` 2 fois, `shapeData=0x0 mediaTexels=0x0` dans les frontières observées.
- Absence de watchdog, OOM, Guru, `fail=SPRITES`, `SETTLE-FAILED`, `DEATH-REDRAW-FAILED`.
- Limites : `NATIVEFRAME BOUNDARY-INLINE` 9 fois et coordonnées projectiles avec bit haut persistantes (antérieurs au milestone SDL), mais pas d'échec visible ; ni NOTE, ni `CATALOG-PRIME` / defTile=100, ni SAVE neuf, ni audio matériel évalués.

## Décision
PASS ciblé sur vrai CYD confirmé après inspection du log. Aucun changement C/C++/H après le test. Seule documentation Markdown ajoutée, vérifier la CI finale avant fusion autorisée par l'utilisateur. Le jalon **ne signifie pas** retrait total des ABI historiques SDL.



---

<a id="record-a66d57cb7ddbd26a"></a>

**Retained source:** `ESP32/MILESTONE_PR329_SDL_F22_BMP_TU_CYD_PASS.md:1`

# SDL-F22 — sortie du vieux décodeur BMP SDL_RWops du graphe de build : PASS classic CYD

## Frontière et empreinte de provenance

- PR : https://github.com/Kharn27/DoomRPG-RE/pull/329 ; suivi : https://github.com/Kharn27/DoomRPG-RE/issues/269
- Base exacte après fusion F21 : `c848bfcfe6d75c20342450f8103984d50933eb62`.
- **Code/build effectivement soumis au CYD :** `5f238ae15b43278e9b215e3347fd5e1192b3f0af`. Premier commit F22 `e64ac6159d5c5cdde53e96cf42b7f3c8172d9433` puis correction strictement Python du test F3 pour accepter l'ajout de la deuxième exclusion.
- Preuve d'inutilité : CI SDL-F21 compilait réellement `esp32_bmp.cpp.o` trois fois, mais les ELFs n'incluaient pas `Esp32Bmp_LoadRW` ni `SDL_*`. Le lecteur de production est `EspNativeIndexedBmp_open` via `EspAssetPack_readRange`, puis `EspNativeImage_loadPack` et `EspNativeTexture_adoptIndexed`.
- **Seule frontière de compilation modifiée :** `ESP32/platformio.ini`, `-<esp32_bmp.cpp>` après `-<esp32_sdl.cpp>`. Les trois profils héritent du filtre. L'ancien `ESP32/src/esp32_bmp.cpp` et `ESP32/include/esp32_bmp.h` restent exacts pour les tests SDL historiques ; vrais Git blobs verrouillés `88a62dfdd3d4fbb2c991dba4d480d4596834563c` et `f896aa522c6c1cbf3d38852cadc086331f98405a`.
- Nouveau `sdl_f22_bmp_tu_retirement_host.py` : blobs Git exacts + zéro appel restant, implémentation native présente, puis `compile_commands.json`, fichier `.o` absent, `nm` ELF sur normal/bringup/trace. Test F3 source-filter ajusté strictement, pipeline inchangé, aucun code runtime C/C++ modifié.

## CI pré-matériel : les deux runs concluants

- https://github.com/Kharn27/DoomRPG-RE/actions/runs/43268208153 — **SUCCESS 157/157**.
- https://github.com/Kharn27/DoomRPG-RE/actions/runs/43268222532 — **SUCCESS 157/157**.
- Trois firmwares PlatformIO + 3 compiledb/ELF ; 0 objet `esp32_bmp.cpp.o`, 0 objet `esp32_sdl.cpp.o`, 0 `Esp32Bmp_LoadRW` lié, 0 fonction `SDL_*` liée, `EspNativeIndexedBmp_open` bien lié. Tests historiques C/host et F22 PASS.
- Flash CI : normal **859693 B**, bringup **882477 B**, trace **877845 B**, chaque profil **−64 B** vs F21. RAM statique respectivement **80736 B**, **80880 B**, **80776 B**, identique à F21 ; ne pas interpréter cela comme un gain de heap dynamique.

## Vérité matérielle — log Serial normal

- `platformio-device-monitor-261112-202701.log`, 1628 lignes, 191655 octets, SHA256 `835bfb8292bf9231335b904e9f912fa3e2fbd979287311451186108ce9daa31e`.
- Capture ROM `rst:0x1 POWERON_RESET` unique, ESP32-D0WD-V3 dual core 240 MHz, flash 4194304 B, PSRAM=0, SD et PAK prêts/241 entrées ; framebuffer 160×120×2 RGB565, physical 320×240. Aucun reboot secondaire.
- HELP 112 lignes, PAGE-DOWN×4 et BACK ; LOAD menu sélecteur page 2 et BACK ; START puis intro complète, `INTRODISP recovered=34116`, carte `/intro.bsp` Entrance (CRC `623f34e4`), mouvement et turn, 4 animations porte complètes, caisse transformée/pickups/arme extincteur, dialogues EV_DIALOG 8 et EV_DIALOGNOBACK 26 avec reprise NEXTSTATE 19, HUB SYSTEM EXIT sans SAVE, LOAD checkpoint V11 slot04 **5604 B** avec restauration des états map/players/scripts/lines/monsters/topology/position/activation/drops et second HUB EXIT.
- **4 DIALOG OPEN et 4 CLOSE**, dont un dialogue autonome ; **12 PICKUPMINI START/END** ; **4 DOORANIM COMPLETE** ; **3 MONSTERCOMBAT COMMIT** sur Malwrath sprite322 avec mort `hp=3->0`, **2 MONSTERRETAL COMMIT** avec animations projectiles, effets de douleur et RNG guards. **MONSTERDROP COMMIT** une fois `def=92 tile=284 visible=1` (état natif), suivi `RENDER-CULL reason=player-tile` ; **pas de preuve que ce drop ait été visible sur l'écran**.
- Mémoire : deux `HEADROOM_OK`, marge heap8 **28092 B** en nouvelle partie, **27280 B** après LOAD ; `largest8=61428 B` pendant gameplay. **2× `RESIDENTRESET heap8=112552->130560 released=18008 empty=1`** et **2× `SYSEXIT MENU-READY frame=4c01eb2b`** ; **2× `ENGINESESSION READY`** ; `shapeData=0x0 mediaTexels=0x0` à chacune des neuf frontières qui l'impriment. En fin de capture, `[ALIVE] uptime=329580 ms heap8=130560 largest8=86004`, menu stable.
- Aucune trace `panic`, Guru Meditation, watchdog, `OOM` en tant qu'erreur, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED`.
- **Diagnostics préexistants** hors périmètre SDL-F22 : 6× `[NATIVEFRAME] BOUNDARY-INLINE`, 18× `[MALWRATHPROJECTILE] FRAME` affichant des coordonnées x de type `1073743xxx` (bit haut), sans crash déduit.
- **Limites** : aucun passage OPTIONS, aucune NOTE exécutée, ni rare drop `defTile=100`/`CATALOG-PRIME`, ni SAVE neuf, ni audio validé dans ce log. Le comportement démontré couvre ces scènes et pas toutes les cartes.

## Décision

Le log sur le vrai matériel **valide la non-régression du retrait de TU BMP SDL RWops** pour les parcours observés. Le firmware code/build testé est gelé, seuls des fichiers Markdown sont ajoutés après PASS. Vérifier le nouveau CI post-doc ; fusion **autorisée explicitement** par l'utilisateur, puis prendre le SHA réel du `main` fusionné avant tout SDL-F23. SDL.h et typedefs historiques encore présents dans des entêtes ne sont pas automatiquement des dépendances SDL liées.



---

<a id="record-3563fa8f320833c7"></a>

**Retained source:** `ESP32/MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md:1`

# SDL-F23 — Sound.h ne ramène plus SDL.h dans le firmware ESP32 : PASS classic CYD

## Provenance du milestone

- PR https://github.com/Kharn27/DoomRPG-RE/pull/330 ; suivi https://github.com/Kharn27/DoomRPG-RE/issues/269
- Base **réelle** du main après fusion F22 : `b0690500662e3ec05e65eb16617efb374029a818`.
- **Firmware réellement testé sur classic CYD normal `esp32-cyd` :** `86f2f22ecf5ebe3f01cc054682b5a530951d5558`.
- Audio : toujours **intent natif silencieux** ; F23 **ne réintroduit pas** SDL mixer ni FluidSynth à l'exécution.
- Avant, `ESP32/src/engine_stubs.c` n'importait déjà `SDL.h` directement qu'en desktop/oracle F21, mais via `Sound.h -> SDL_mixer.h -> SDL.h`, le firmware récupérait quand même le gros header SDL en transitive. `ESP32/include/SDL_mixer.h` ne requiert réellement qu'une **déclaration opaque `Mix_Chunk`**. F23 conditionne son `#include <SDL.h>` à `!DOOMRPG_ESP32 || DOOMRPG_ESP32_GEOMETRY_ORACLE`.
- **Seul fichier produit changé** : `ESP32/include/SDL_mixer.h`. Historique `SDL_mixer.h` restituable bit-pour-bit sous le blob Git `0f41248cbbb6ecd27e7de86305bb51b479fcc76a`. Aucun changement `src/Sound.h`, `Sound_t`, `SoundChannel_t`, `engine_stubs.c`, canvas, map, RNG, asset, allocation, codec V11, entrée, son ou rendu.
- **Oracle C11 réel** `sdl_f23_opaque_mixer_header_host.py` reconstitue le header pré-F23 exact, compile et exécute les vrais `src/DoomRPG.h`, `src/Sound.h` et shims existants, **avant/après** en natif/geometry-oracle/host ; vérifie `SDL.h` absent après uniquement dans le cas natif et conservé dans les deux autres. Layouts C11 identiques : SoundChannel_t taille **24 B**, alignement **8**, offsets mediaAudioMusic 8, size 16, flags 20, Sound_t taille **304 B**, offset volume **280** (plateforme hôte 64 bits ; ne pas transposer comme mémoire CYD).
- CI pré-matériel [push #43293111129](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293111129) et [PR #43293193308](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293193308) **SUCCESS 158/158 chacune**. Builds normaux `esp32-cyd`, `-bringup`, `-trace`, compiledb et ELF ; 0 fonction SDL liée et moteur BMP natif PAK conservé. Tailles **identiques F22** : normal flash/RAM statique 859693/80736 B, bringup 882477/80880, trace 877845/80776. Aucun gain heap8 annoncé.

## Test matériel normal — vérité Serial

- Fichier `platformio-device-monitor-261112-210204.log` ; **1674 lignes, 189168 octets, SHA256 `e619fa7e12ca0acef4a8e2a597bac07906b91c75618d81139400c9e3f06abe3f`**.
- Boot ROM unique `rst:0x1 (POWERON_RESET)`, ESP32-D0WD-V3 rev3 240MHz, flash 4194304 octets, PSRAM 0, SD prête, DoomRPG-ESP32.pak 241 entrées, framebuffer 160x120 RGB565 38400B (320x240 x2). Aucun reboot ultérieur.
- Menu HELP/ABOUT : scroll des 112 lignes jusqu'à page finale, retour MENU_MAIN réussi. START GAME → intro complète → dispose + transition → carte `/intro.bsp` Entrance, source CRC `623f34e4`, map compact arena 14095B ; séquences move/turn, caisse subtype2 transformée en armor shard, dialogues EV_DIALOG (8), EV_DIALOGNOBACK (26), dialogue autonome de Fire Ext, 6 portes animées COMPLETE, 11 pickups miniature complets.
- Premier HUB SYSTEM→EXIT confirmé avec `saveWrite=no`, nettoyage `[RESIDENTRESET] heap8=112552->130560 released=18008 ... empty=1` et `[SYSEXIT] MENU-READY frame=4c01eb2b`.
- MENU_MAIN→LOAD GAME slot04 V11 `5604` octets, restauration map/player/scripts/line states/action-removals/crates/automap/monsters/topology/positions/activation/drops exacte (rapport `NATIVESAVE LOAD`), gameplay RESUME normal avec armement du cache, budget mémoire.
- Après LOAD : arme changée, porte, Malwrath sprite322 combattu à la hache `[MONSTERCOMBAT] COMMIT ... hp=11->0 ... alive=1->0` puis `DEATH-SETTLE` et `DEATH-FRAME`; pas de `MONSTERDROP COMMIT`, le jet est `dropMaterialize=none` dans cette capture. Second HUB SYSTEM ouvert ; **dernières lignes = `CONFIRM-ARM page=system row=EXIT`, pas de second `EXIT-CONFIRMED` ni `SYSEXIT`**.
- 2× `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`, marges heap8 **28092 B** et **27280 B**, largest8 en gameplay **61428 B** ; 2× `ENGINESESSION READY` avec `shapeData=0x0 mediaTexels=0x0`. `[ALIVE]` jusqu'à **154572 ms** avec `heap8=84624 largest8=61428` session active après LOAD.
- Comptage précis : **3× `[DIALOG] OPEN`, 3× `[DIALOG] CLOSE`, 6× `[DOORANIM] COMPLETE`, 11× `[PICKUPMINI] START` et 11× END, 1× `[MONSTERCOMBAT] COMMIT`**, 0× MONSTERRETAL COMMIT, 0× MONSTERDROP COMMIT.
- Aucun reset supplémentaire, Guru Meditation, `panic`, watchdog, `failed`, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED` dans le log. 10 messages `[NATIVEFRAME] BOUNDARY-INLINE` connus hors F23 et maintenus comme signal de diagnostic. Aucune visite OPTIONS, NOTE, rare drop defTile=100, SAVE neuf ni sortie finale du deuxième HUB ; audio matériel non testé.

## Conclusion / gate

PASS hardware sur les chemins effectivement empruntés et CI success pour F23 : frontière de préprocesseur SDL supprimée sans toucher au runtime. Ne pas confondre avec suppression des headers SDL historiques nécessaires au desktop et aux oracles ; ne pas affirmer tous chemins SDL-free. **Après PASS, seuls 3 Markdown de documentation sont ajoutés ; revalider CI puis fusion explicite.** Pour la suite, récupérer le SHA exact de `main` après merge avant toute nouvelle branche `agent/*`.



---

<a id="record-86d7002870024bc3"></a>

**Retained source:** `ESP32/MILESTONE_PR335_SDL_F27_NATIVE_GAMEPLAY_CYD_PASS.md:1`

# SDL-F27 — 10 unités C gameplay sans SDL.h direct natif : PASS CYD

## Contrat de production et origine

- [PR #335](https://github.com/Kharn27/DoomRPG-RE/pull/335), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Branche `agent/esp32-sdl-f27-native-gameplay-headers`.
- Main exact au départ de F27 `0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca` ; **firmware F27 testé sur classic CYD normal** correspond à la candidate `5644d7b06623bdb4a4b7fe53d4fd5e9a9ffcc857` de la PR. Le log n'imprime pas lui-même de SHA de firmware embarqué ; attribution par le parcours de test F27 déclaré par l'utilisateur.
- Lors de la validation, main a avancé par [PR #332 HELP](https://github.com/Kharn27/DoomRPG-RE/pull/332), maintenant `17e46f3f2f8bdfe40207c37560d8ba7ff73ac135`. Son code UI n'a modifié **aucune des dix TUs F27**. Commit code F27 rejoué sur ce main : `671853fc0b5ddc24e3c2734c964229e13eda83c7`, avec **blobs Git strictement identiques** aux dix TUs du firmware F27 testé. Le workflow initial plus les ajouts HELP sont combinés ; le script F18 historique / oracle F27 sont strictement identiques au candidat F27 validé par CI. L'intégration est compilée et auditée en CI après rebase, mais les nouvelles modifications HELP n'ont pas été testées dans le cadre matériel F27 seul.
- Production : dans dix TUs, remplacer seulement `#include <SDL.h>` par `#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE) ... #endif` ; corps C exact, allocation, RNG, bitmap, audio intent, world, V11, PAK, UI inchangés **par F27**.
- Les dix C : `ESP32/src/esp_native_gameplay_action_engine.c`, `ESP32/src/esp_native_gameplay_frame.c`, `ESP32/src/esp_native_gameplay_gib_fx.c`, `ESP32/src/esp_native_gameplay_hazard_touch.c`, `ESP32/src/esp_native_gameplay_pickup.c`, `ESP32/src/esp_native_gameplay_player_death.c`, `ESP32/src/esp_native_gameplay_player_resources.c`, `ESP32/src/esp_native_gameplay_session.c`, `ESP32/src/esp_native_gameplay_weapon.c`, `ESP32/src/esp_native_resident_gameplay.c`.
- Oracle `ESP32/test/sdl_f27_native_gameplay_header_host.py` vérifie les dix Git blob SHAs historiques, le corps sans types/symboles SDL, C11 des vrais `DoomRPG.h`/`Render.h` en natif/desktop/geometry, `Random_t==132`, `EspNativeRect` native ; compiledb 3 profils, ancien shim/BMP non compilés.
- Correction de l'ancien oracle F18 `ESP32/test/sdl_f18_native_alloc_libc_host.py` : reconstituer le préfixe historique initial pour `weapon` et `resident_gameplay` avant vérification SHA F18, sans toucher aux sources réelles.

## Preuve CI pré-rebase

- [Push #43335084464](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335084464) : **SUCCESS 162/162**.
- [PR #43335093544](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335093544) : **SUCCESS 162/162**.
- 3 builds ESP32 `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, F18 historique PASS, 10 sources Git exactes PASS, C11 native/desktop/geometry PASS, compiledb 10 unités et absence de `esp32_sdl.cpp` + `esp32_bmp.cpp`, tous les ELF **zéro fonction SDL liée**. Build candidat avant HELP #332 : RAM statique/flash `esp32-cyd=80736/859693B`, `bringup=80880/882477B`, `trace=80776/877845B` ; ne pas reporter ces tailles comme celles de la nouvelle intégration HELP.
- Contrôle CI post-rebase+docs **requis**, aucun merge basé seulement sur les CI d'avant HELP.

## Log hardware exact

- `platformio-device-monitor-261113-230223.log`, **283290 octets, 2290 lignes**, SHA256 `ce8e93a702b9721a7d9fec3df3df42ddb9b05ba06e26d7c00cfbdbf8b75636d8`.
- Un boot `rst:0x1 (POWERON_RESET)`, ESP32-D0WD-V3 240 MHz, flash 4194304 B, PSRAM 0. SD montée, PAK 241 entrées, framebuffer 160×120 RGB565 38400B et nearest x2.
- HELP scroll page-down, aperçu de grille 12 armes puis BACK exact `4c01eb2b`, START, intro complète avant disposal, `/intro.bsp` Entrance MAP arena14095B, 2 sessions gameplay.
- Première session : interactions, caisses transformées en loot, 7 ouvertures/fermetures de dialogue **sur tout log** (6 event avec opcodes 8/26 et 1 dialogue standalone), 8 portes animées sur tout log, 22 mini-pickups START et 22 END, ressources/pickups et gameplay sans régression.
- EXIT1 depuis HUB : `[RESIDENTRESET] released=18008 empty=1`, `[SYSEXIT] MENU-READY frame=4c01eb2b ... saveWrite=no`.
- LOAD V11 slot04 : **5604B**, `[NATIVESAVE] LOAD ... version=11`, ressources, scripts, line overlays, action removals, crate transforms, automap, monster state, topology, positions, activation, monsterDrops **restored exact**, nouveau session ready avec `shapeData=0x0 mediaTexels=0x0`.
- Combat : **45× `[MONSTERACTIVESEQ] COMPLETE`**, **6× `[MONSTERRETAL] COMMIT`**, **6× `[MONSTERCOMBAT] COMMIT`**, 3 morts sprite322 (Malwrath **HP11→8→4→0**), sprite279 (HP13→8→0), sprite272 (HP5→0). Projectiles Malwrath séquencés, pain flash, coordonnées et RNG journales conservées.
- **Vrai mouvement observable de la famille spéciale subtype4** : 3 chaînes `MONSTER3GOAL ARM`, **5 `MONSTER3GOAL COMMIT`** (continuités 2/3 et 3/3), `topologyRelink=committed`, `renderer=snap-destination`, rollback RNG avant chaque commit, un `MONSTER3GOAL ATTACK-PROBE`. Aucun `MONSTERMOVE COMMIT` générique : cela ne prouve pas le déplacement de tous les autres sous-types.
- Deux `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`, marges heap8 **28092B** et **27280B**, largest8 gameplay **61428B**. Deux `[RESIDENTRESET] ... released=18008 ... empty=1`, deux `[SYSEXIT] MENU-READY frame=4c01eb2b`, 32× ALIVE, dernier uptime **167978ms**, heap8 **130560B** largest8 **86004B**. Aucun panic, WDT, reboot spontané, défaut majeur de SD/PAK, ou invariant shape/media violé.
- Limites: un `MONSTERDROP COMMIT def=99` au tile joueur puis `RENDER-CULL reason=player-tile` : visuel pas prouvé. Indications `NATIVEFRAME BOUNDARY-INLINE` préexistantes. Aucun nouveau SAVE V11, OPTIONS/audio (backend silent) ni rare loot defTile100 démontré.

## Intégration et clôture

- Après **PASS matériel original**, la production F27 garde exactement les mêmes 10 blobs, réappliqués à la base HELP plus récente. Commit documentaire après replay contient **uniquement** `ESP32/PORTING_STATUS.md`, `ESP32/DOCUMENTATION.md` et ce milestone. Ce nouveau main a sa propre validation de la PR #332.
- Attendre CI push + PR finale (merge virtuel avec HELP #332), merge explicitement autorisé par l'utilisateur, vérifier SHA exact de main ensuite. Pas de changement matériel post-PASS imputé à F27.
- Audit direct initial : avant F27 **23 imports SDL.h non gardés parmi les 173 TU C/C++ ESP32/src** (**hors** ancien shim SDL non compilé) ; dix enlevés, restent **13** dont groupe rendu/intro et menu. Ce comptage ne couvre pas les headers transitifs/desktop ; ne pas déclarer SDL totalement éliminé tant que ces chemins ne sont pas audités.



---

<a id="record-54a1143990c53b7a"></a>

**Retained source:** `ESP32/MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md:1`

# SDL-F30 — fermeture des dépendances GCC SDL + garde ZIP native : PASS classic CYD

## Provenance

- PR [#339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), branche `agent/esp32-sdl-f30-compiler-header-closure`.
- Base de la branche F30 : **main exact `e74e53d1d7db0da5f09af1b72c085d7d4f0a7bf6`** (fusion F29). Candidat matériel testé : **`50f5356d2991ec703dd48d3381ffc3f28c8feb82`** ; la capture Serial ne porte pas le SHA du binaire, donc l'attribution au candidat repose sur la branche déclarée testée.
- Capture classic CYD **`platformio-device-monitor-261114-193843.log`** : **1998 lignes, 240652 octets, SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab`**. Test matériel réel communiqué le 14 novembre 2026.
- Après la création de F30, `main` a évolué indépendamment avec la PR #336 (palettes de thèmes), SHA `40a36643efec2a49f733377f02dc033c189ebba6`. **Ne pas attribuer le test F30 à cette version de main**. Toute intégration future devra être revalidée séparément.

## Changement logiciel et preuve

- Première CI [43597665630](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43597665630) **a échoué à bon escient** : `engine_stubs.c.d` contenait `include/SDL.h`. Chaîne exacte `engine_stubs.c → Z_Zip.h → SDL.h`.
- Seul changement de production : dans `ESP32/src/engine_stubs.c`, garde `!DOOMRPG_ESP32 || DOOMRPG_ESP32_GEOMETRY_ORACLE` autour de `#include "Z_Zip.h"`. `src/Z_Zip.h` et la référence desktop/oracle sont inchangés. Aucun corps de fonction C, branche d'exécution, PAK runtime, allocation, graphics ou mutation du monde modifié.
- Test `ESP32/test/sdl_f30_compiler_header_closure_host.py` : inversion exacte du garde et restauration du blob Git pré-F30 `fbec028fc332d4b1bd8bf516f1676757a74dd5ad`, cas adversariaux parsing make/GCC `.d` et chemins échappés, association `compile_commands.json` → objet GCC, contrôle de chaque dépendance réellement produite.
- Les anciennes empreintes des oracles F12/F13/F14/F16/F19/F21/Root-J restent vérifiées, grâce à inversion du garde F30 avant reconstruction des versions historiques.
- CI finale du candidat [43598246206](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43598246206) : **SUCCESS**. Les trois firmwares `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace` compilés. **171 sources ESP32/src et 171 fichiers GCC .d par profil, soit 513 fermetures contrôlées : 0 inclusion directe ou transitive de `SDL.h` ou `SDL_Video.h`; `esp32_sdl.cpp` et `esp32_bmp.cpp` exclus ; les oracles ELF maintiennent zéro fonction SDL liée**.
- Ressources CI : normal RAM statique **80736 B**, flash **860177 B** (F29: 80736 B / 860173 B) ; bringup **80880/882953 B**, trace **80776/878329 B**. Pas de mesure heap dynamique déduite du seul ELF.

## PASS matériel : scénario réellement observé

- Un `POWERON_RESET`, ESP32-D0WD-V3 240 MHz, flash 4 MB, **PSRAM=0**, SD montée, PAK indexé **241 entrées**, framebuffer **160×120×2 octets=38400 B** en 320×240 nearest ×2. Aucun nouveau boot, panic/Guru, exception, watchdog, Backtrace, erreur ou échec runtime décelé.
- MENU_MAIN → HELP/ABOUT, pages UP/DOWN, BACK retour `ed91dc73`; START → ST_INTRO, texte complet, 7 taps, `INTRODISP` libère **34116 B** ; `/intro.bsp` CRC32 `623f34e4`, runtime immuable `14095 B` FNV `c3882516`; frame jouable Entrance et HUD présentés.
- Gameplay frais : navigation et rotations/strafe, **7 `DOORANIM COMPLETE` sur la capture totale**, **5 dialogues OPEN/CLOSE** (dont one-shot arme), deux caisses cassées et plusieurs ramassages, 4 `MONSTERCOMBAT COMMIT`, 4 `MONSTERRETAL COMMIT`, deux séquences `MONSTER3GOAL` avec étapes 2/3 et 3/3 COMMIT et COMPLETE. Ces scènes prouvent la continuité réelle du jeu ; la capture n'est pas un inventaire exhaustif de tous les événements possibles.
- HUB/SYSTEM → EXIT (sans sauvegarde) → `RESIDENTRESET empty=1` libère **18008 B** et `SYSEXIT MENU-READY frame=ed91dc73`. Depuis MENU_MAIN, LOAD **slot 04, V11, 5604 B**, restore exact des ressources/script/lines/automap/monster state/topology/positions/activation/drop, `RESUME-VISIBLE` ; nouvelle exploration, combats et deuxième EXIT → mêmes `RESIDENTRESET` et `SYSEXIT`. **Aucune nouvelle écriture de sauvegarde V11 testée dans cette capture**, seulement lecture/restauration.
- OPTIONS/VIDEO/THEME puis `NATIVECONFIG SAVE result=committed` (config V3 12 B) et BACK au menu ; dernier `ALIVE uptime=220854 ms` soit 3 min 40,854 s depuis boot.
- Les deux `RAMBUDGET RESERVE` concluent `HEADROOM_OK`, marges heap8 **28092 B** puis **27280 B** ; plus gros bloc heap8 en jeu **61428 B** ; `shapeData=0x0` et `mediaTexels=0x0` restent visibles aux transitions. Aucun buffer ZIP map-wide, surface SDL ou texture map-wide n'a été introduit.
- **8 diagnostics `[NATIVEFRAME] BOUNDARY-INLINE`** : garde de lecture texture BSS borné connu et successful, pas un SDL-F30 FAIL. Capture sans drop monstre nouvellement généré visible (le V11 restauré annonce `MONSTERDROP visible=0`), donc aucune nouvelle preuve de rendu du drop dans ce log. Positions de projectile `1073743xxx` déjà signalées et non auditées ici.

## Périmètre de conclusion et suite

**PASS F30** pour l'élimination des dépendances transitives `SDL.h` / `SDL_Video.h` du code ESP32/src compilé ; CI compilateur et vrai appareil concordent. Les fichiers SDL historiques et leur ABI desktop restent dans le dépôt, sans être liés en fonctions SDL firmware. Cela **ne prouve pas** que `SDL_mixer.h` (header opaque) ou tous les vestiges SDL textuels sont absents des includes natifs : à auditer séparément, sans réintroduire le ZIP runtime.

L'utilisateur demande explicitement de **continuer sur la même branche** : ne pas fusionner la PR #339 dans main pour le moment. Si un prochain changement de production est ajouté, il aura son propre candidat CI et un nouveau PASS matériel avant merge.



---

<a id="record-9918de2077bfd3cb"></a>

**Retained source:** `ESP32/MILESTONE_PR339_SDL_F31_SOUND_OPAQUE_PENDING_CYD.md:1`

# SDL-F31 — `Sound.h` opaque sans `SDL_mixer.h` natif : PASS sur classic CYD

## Provenance et code

- Branche de validation, fusion expressément autorisée après ce test : `agent/esp32-sdl-f30-compiler-header-closure`, [PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Nouveau test matériel F31 PASS le 15 novembre 2026, fusion autorisée par l'utilisateur.**
- Milestone précédent [SDL-F30 : PASS CYD](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md), capture `platformio-device-monitor-261114-193843.log` de 1998 lignes et SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab`. Le matériel F30 atteste le garde `engine_stubs.c→Z_Zip.h`, **pas la présente modification F31 de `src/Sound.h`**.
- Un seul changement de production F31 : `src/Sound.h` remplace son inclusion directe inconditionnelle de `SDL_mixer.h` par une déclaration **`typedef struct Mix_Chunk Mix_Chunk;`** en profil `DOOMRPG_ESP32 && !DOOMRPG_ESP32_GEOMETRY_ORACLE`. Pour hôte et oracle géométrique, le header réel `SDL_mixer.h` reste inclus. Aucun corps de fonction, lecteur PAK, UI, buffers, ni backend audio modifié ; `AUDIOINTENT` demeure silencieux.
- Oracle `ESP32/test/sdl_f31_native_sound_opaque_header_host.py` : inverser exactement un guard et récupérer le blob Git CRLF pré-F31 `c66ec813e06e8cb37b682bd08f5749088113ddc7`. Compilation et exécution C11 des vrais `Sound_t` et `SoundChannel_t` avant/après, en native/desktop/geometry, taille/alignement/offsets identiques :
  - `SoundChannel_t` : taille 24, alignement 8, `mediaAudioMusic` offset 8, `size` offset 16, `flags` offset 20 (environnement hôte 64 bits).
  - `Sound_t` : taille 304, alignement 8, `volume` offset 280 (environnement hôte 64 bits). Ce ne sont **pas** des allocations dynamiques ESP32.
- CI du candidat après fusion contrôlée de main `40a36643efec2a49f733377f02dc033c189ebba6` (palettes PR #336) dans la branche, merge commit **`fbb949ca1b0733a998e9c2856494946bbe5dc1c3`**. PR redevenue `mergeable=true` et conservée en draft pendant le test physique.

## Vérités CI logiciel

- [Run PR #43629120395](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629120395) **SUCCESS : 166/166 étapes** et artefacts firmware produits. Test F31 C11 dans les trois configurations PASS, et tous les anciens tests/oracles encore vérifiés.
- Audit `ESP32/test/sdl_f30_compiler_header_closure_host.py` étendu : **171 vrais `ESP32/src` C/C++ compilés et 171 fichiers GCC `.d` par profil, soit 513 fermetures transitives**. Pour chacun des trois profils, `0 SDL.h`, `0 SDL_Video.h`, `0 SDL_mixer.h`, `0 Z_Zip.h`. Anciens `esp32_sdl.cpp` et `esp32_bmp.cpp` exclus, anciennes fonctions SDL absentes des trois ELF.
- CI compilation normale `esp32-cyd` : **RAM statique 80736 B**, **flash 860177 B** ; bringup : **80880/882953 B** ; trace : **80776/878329 B**. Ces chiffres sont les coûts statiques annoncés par PlatformIO, pas des mesures du heap à l'exécution. Normal identique à F30.

## Validation matérielle F31 — capture réelle du 15 novembre 2026

- **Candidat F31 testé** : branche `agent/esp32-sdl-f30-compiler-header-closure`, HEAD documenté `d007a2b8a5889299d980a58e6b4c8c76fda85288` (source compilée `fbb949ca1b0733a998e9c2856494946bbe5dc1c3`, trois commits additionnels Markdown). La capture Serial ne porte pas elle-même le SHA du firmware ; attribution établie à partir de la branche déclarée testée par l'utilisateur.
- **Log** : `platformio-device-monitor-261115-094251.log`, **1530 lignes, 176784 octets, SHA256 `c6a4a6bfac49c71d9deedaba34650af9f9edb7f0f4fb6f273f0616d24f98e6fa`**. Environnement normal `esp32-cyd`, carte ESP32-D0WD-V3 rev3, 240 MHz, flash 4 MB, PSRAM 0, SD 240 MiB montée, PAK 241 entrées, framebuffer 160×120 RGB565 (38400 B), présentation x2. Un `POWERON_RESET` au début, **aucun panic, Guru, WDT, Backtrace, Abort ou ERROR** détecté. Dernier heartbeat `[ALIVE] uptime=115631 ms` ; capture continue jusqu'à deuxième sortie au menu.
- **Thèmes intégrés main PR #336 testés en vrai** : Options → Video → Theme, sélections 0→2 (PHOSPHORE), 2→1 (INFERNO), 1→0 (CLASSIC), 0→1 (INFERNO), **quatre `NATIVECONFIG SAVE result=committed`** en SD V3 (12 octets). Orientation visitée mais non mutée ; retour Options→MENU_MAIN valide.
- **Jeu frais** : START → ST_INTRO, sept taps et `INTRODISP recovered=34080`, `/intro.bsp` CRC `623f34e4`, arena 14095 B / FNV `c3882516`, `FRESH-VISIBLE`, navigation/rotation/strafe, deux caisses transformées en Armor Shard, **six dialogues OPEN et six CLOSE** dont opcode 8, opcode 26 et aide standalone, quatre `DOORANIM COMPLETE`, sept pickups initiaux. Combat/animation audio toujours `AUDIOINTENT backend=silent`.
- **Sorties et LOAD** : HUB/SYSTEM EXIT confirmé sans SAVE → `RESIDENTRESET empty=1` avec **18008 B libérés**, `SYSEXIT MENU-READY`. MENU_MAIN → LOAD V11 **slot04, 5604 B**, source Entrance/CRC exacte, restauration resources/script/lines/automap/crate/monster topology+positions+activation+drop, `RESUME-VISIBLE`; 2e HUB/EXIT avec même `RESIDENTRESET empty=1` et MENU-READY. **Aucune nouvelle écriture SAVE V11 testée**.
- **Combats et drop réels après LOAD** : Malwrath sprite 322 subtype6 active, attaque 3 projectiles natifs et deux `MONSTERRETAL COMMIT` non létaux (HP **34→26→19**, armure **23→15→8**), deux `MONSTERCOMBAT COMMIT` (HP monstre **11→7→0**), `MONSTERDROP COMMIT` à tile 285, `Sm Medkit` type 4/subtype25; joueur passe sur tile 285, `MONSTERDROP RENDER-CULL reason=player-tile`, **`PLAYERRES COMMIT` inventaire 4→5**, `PICKUPMINI SOURCE origin=dynamic-drop`. Cela démontre la génération et le pickup effectif, **pas l'apparition visuelle du drop avant la case joueur**. Deux `MONSTERATKVIS COMPLETE`, pas d'échec attribuable à F31.
- **Budget** : deux `RAMBUDGET RESERVE ... advisory=HEADROOM_OK`, marge heap8 **27892 B** frais puis **27080 B** après LOAD, plus gros bloc heap8 en jeu **61428 B** ; `shapeData=0x0`, `mediaTexels=0x0` observés aux entrées/sorties. Quatre `[NATIVEFRAME] BOUNDARY-INLINE` : diagnostics BSS bornés connus, aucun FAIL, investigation texture dédiée si nécessaire, indépendamment de SDL-F31.
- **Conclusion** : **PASS CYD F31** pour le retrait de l'import `SDL_mixer.h` du vrai `Sound.h` natif, avec gameplay, SD/PAK, options thèmes, intro, sauvegarde V11 en lecture et sortie propre. CI source [#43629120395](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629120395) SUCCESS ; CI HEAD documenté [PR #43629546936](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629546936) et [push #43629542251](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629542251) SUCCESS (166/166). Le test utilisateur autorise expressément **merge PR #339 puis audit de ce qui reste de SDL**, sans inventer un nouveau changement de production pour retirer seulement des commentaires.

## Sens exact du résultat

Ce milestone établit la fermeture des **quatre headers de compatibilité/ZIP ciblés** pour les 171 unités de compilation natives du firmware. Les fichiers SDL historiques, oracles desktop et noms `SDL_` dans les anciens commentaires/fixtures continuent à exister dans le dépôt par conception ; ne pas prétendre que toute trace nominale a disparu.



---

<a id="record-b6e40885819a770d"></a>

**Retained source:** `ESP32/MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md:1`

# PR #341 / issue #340 — R-A2b : capture FNV 160×120 sur CYD, **EN ATTENTE TEST MATÉRIEL**

**15 novembre 2026 — candidat source** `f1e7e32ed0a8d7c1db5c28130281a041e63bfed6` sur `agent/esp32-arch-ra-real-span-oracle`, base GitHub `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`. Aucun merge. Suite bornée de [l'audit R-A2a des vrais fichiers](ARCH_RA2A_ORIGINAL_ASSETS_VALIDATION.md) : on crée un corpus de poses complètes vérifiable avant toute extraction de sampler (R-B). **Il s'agit de golden FNV de sortie native, pas d'une preuve de parité contre l'image du renderer desktop.**

## Modifications et invariants

- `ESP32/src/esp_native_gameplay_frame.c` : sonde `DOOMRPG_RA2B_CAPTURE=1`, **48 échantillons maximum par processus**, uniquement après **renderComposed réussi, publié, canonique, cardinal, non-preview, sans automap**. Une ligne `[RA2B] FRAME v=1` après le chronométrage de la frame et sa présentation physique. Aucun second framebuffer, aucune écriture de pixel, aucune lecture PAK supplémentaire, aucune mutation d'entité, script, RNG ou sauvegarde.
- `ESP32/src/esp_asset_pack.cpp`, `include/esp_asset_pack.h` : compteur diagnostic 32 bits de temps `sdRangeUs` mesuré autour de la paire **seek + read** sur les *cache misses* SD dans `EspAssetPack_readRange()`, si mode résident actif ; les hits de cache n'ajoutent pas de temps. Le compteur `flashReadUs` utilise la mesure existante autour de `esp_partition_read()` : **ne jamais appeler ces chiffres « temps microSD » quand `backing=flash`**. Les temps SD exclus : index, démarrage, ouverture, sourceProbe ; les temps flash exclus : overhead d'index et de dispatch.
- Le compositeur capture les deltas `physicalReads/physicalBytes/rangeHit/rangeMiss`, les durées monde/sprites/HUD/present/total et les FNV *déjà calculés* `full/viewport/world/hud` ; tous les champs sont visibles dans la même ligne. `full` désigne le framebuffer logique **160×120 RGB565 (38 400 octets)** en ordre machine ESP32, pas l'image TFT resamplée ni les overlays pouvant être ajoutés plus tard par d'autres propriétaires.
- `ESP32/platformio.ini` active temporairement la sonde dans le profil **normal `esp32-cyd`**, qui sert de référence matériel ; les profils trace/bringup héritent des flags mais ne servent pas de référence RAM. Code protégé par `#if` : désactivation ultérieure sans changement d'API gameplay.
- `ESP32/test/ra2b_frame_capture_host.py` : parseur hôte, exige `ENGINESESSION READY`, rejette les images de *priming* précédant READY, exige **au moins 3 poses distinctes**, ordre `seq` strict, format v1 strict, hashes non nuls, durées bornées, cohérence `backing=sd/flash`. Produit un JSON **métadonnées uniquement** après vérification SHA256 du PAK d'origine R-A2a ; `--compare` compare toutes les poses/FNV/comptages, **pas** les temps (non déterministes).
- L'oracle historique `sdl_f27_native_gameplay_header_host.py` restaure **exactement** le C avant F27 après avoir retiré les quatre blocs diagnostiques bien délimités ; aucun affaiblissement des neuf autres sources, aucune régression silencieuse du corps historique.

Le firmware conserve `shapeData==mediaTexels==NULL`, PAK natif uniquement sur SD/partition vérifiée, cache 3 × 2048 octets, framebuffer unique, zéro SDL/ZIP runtime, et les mêmes 45 `--wrap` normaux. Il n'y a **aucune optimisation fonctionnelle ni remplacement de sampler** dans ce commit.

## CI du code candidat (sans contrôle matériel inventé)

- [PR 43734342617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734342617) : **SUCCESS 168/168**.
- [push 43734337269](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734337269) : **SUCCESS 168/168**.
- Les trois firmwares PlatformIO compilent. Normal : **RAM statique 80736 B, flash 861089 B** (la référence F31 précédente était 860177 B ; **+912 B de flash diagnostic**, pas de gain RAM revendiqué).
- Test parseur hôte `--self-test` : 3 poses synthétiques, priming ignoré, hash falsifié détecté, timings variables admis, mauvais backing / séquences corrompues / trop peu de poses refusés. Test indépendant sur l'ancien vrai log `platformio-device-monitor-261115-103040.log` : **échec attendu**, car l'ancien firmware ne contient aucune ligne RA2B ; ce n'est pas un test de panne matérielle.
- Les fichiers privés `DoomRPG.zip` et `DoomRPG-ESP32.pak` **ne sont pas ajoutés à Git**. L'oracle C exact `--pak --zip --expect-original` de R-A2a sur ces uploads reste à exécuter par un poste avec le dépôt accessible.

## Recette stricte de test utilisateur — classic CYD, firmware normal

1. Sur la branche de la PR #341 : compiler/flasher **`pio run -e esp32-cyd -t upload`**. Repartir d'un vrai reboot (le script `ESP32/monitorCyd.sh` capture le boot et enregistre `ESP32/logs/`).
2. **Start Game → Entrance**, après le log `[ENGINESESSION] READY`, effectuer **4 rotations cardinales** et idéalement **1 déplacement/strafe suivi d'une rotation**, en gardant une zone de décor relativement stable, sans dialogue, feedback d'attaque ou automap en cours. Nous cherchons 3+ couples `map,x,y,angle` distincts post-READY. Les frames de préparation sont volontairement ignorées. Aucun scénario de gain RAM n'est revendiqué.
3. Capturer le Serial complet jusqu'à retour menu ; vérifier absence de `NATIVEFRAME FAILED`, panic, WDT, échec de garde, erreur PAK ou rupture de `shapeData/mediaTexels=NULL`. Relever `HEAP8`, `HEADROOM_OK`, nombre de RA2B frames après READY et comparaison backing/latence.
4. Depuis la racine du repo, après le test et avec la **copie locale privée** du PAK :

```sh
python ESP32/test/ra2b_frame_capture_host.py \
  --log ESP32/logs/platformio-device-monitor-XXXXXX.log \
  --pak /chemin/DoomRPG-ESP32.pak \
  --out /tmp/entrance-ra2b-golden.json
```

Pour comparer **plus tard**, sur même assets, même scénario, même thème / état du monde, relancer avec `--compare /tmp/entrance-ra2b-golden.json` et le nouveau log. Le parseur refuse d'ignorer des poses manquantes ou une divergence de hash ; il n'annonce **pas** une équivalence face à `src/Render.c` sur des frames de 160×120.

## Critères du prochain PASS / limites

**EN ATTENTE log Serial matériel.** Les CI prouvent la compilation, les oracles sur données synthétiques et la régression du corps C ; elles **ne prouvent pas** le fonctionnement sur vrai CYD, les mesures I/O réelles, la stabilité d'une animation temporelle, la parité desktop full-frame ni un gain de performances. Après les vraies captures, analyser les poses et coûts ; documenter les résultats uniquement après PASS. **R-B reste bloqué sur le corpus golden validé, la fermeture de l'oracle C original, et l'absence d'erreur sur la cible.**

Ne pas comparer des FNV de frames avec états de monstres, thème/HUD, animations ou effets différents : mêmes coordonnées ne garantissent pas un monde identique.



---

<a id="record-1c494a4742ae3cf7"></a>

**Retained source:** `ESP32/MILESTONE_PR341_ARCH_RA2B_CYD_PASS_AND_PANEL_VARIANT.md:1`

# PR #341 / issue #340 — R-A2b PASS matériel ; nouveau profil LCD inversé EN ATTENTE

**Date : 15 novembre 2026.** Candidat source `6b4360b76109c2d25f695df2cae73972c55731d3` ; base GitHub `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`, branche `agent/esp32-arch-ra-real-span-oracle`, PR non fusionnée. [Protocole précédent](MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md) désormais validé sur **firmware normal `esp32-cyd`**, et non sur le variant.

## Source primaire : vrai classic CYD et archives

- Capture utilisateur `platformio-device-monitor-261115-174641.log` : **1374 lignes, 178492 octets**, SHA-256 `2cbc5418077fa6f1a1e8b15b6459b36e4f7de0e8b8051a9bff59c67149e0c5ba` (octets bruts). Un seul POWERON_RESET au début, **15 ALIVE**, dernier uptime **78939 ms**, retour `SYSEXIT MENU-READY` propre après la deuxième session, sans panic, Backtrace, Guru, WDT, échec PAK/frame détecté. Ne pas substituer un test sur le firmware inversé à cette preuve.
- Ressources `intro.bsp` CRC `623f34e4`, catalogue **33 textures**, carte Entrance `arenaFNV=c3882516` ; PAK original 2457398 B / SHA-256 `cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464` re-vérifié localement. 48 lignes **`[RA2B] FRAME`** au maximum prévu : 5 captures de priming avant chaque `ENGINESESSION READY`, soit **10 ignorées**, **38 post-READY** et **19 poses (session, map, x, y, angle) distinctes** (18 dans la nouvelle partie, 1 dans le LOAD slot04).
- Correction du parseur host dans le même code candidat : révoque l'autorisation d'une session sur `[SYSEXIT] MENU-READY` et `[TRANSITIONLOAD] BEGIN`, de sorte que le pre-cache LOAD de la même carte ne devient jamais faussement un golden de la partie précédente. Son autotest couvre le cas deux sessions. Le JSON de référence généré hors repo possède 19 poses, SHA-256 `76661cf474c1d451d9df08f3d6d580e13694f8d76dacf4ef7733df72096c5ad0`, **12297 octets**, aucun texel propriétaire ni framebuffer ; conservé dans les artefacts de conversation, pas dans le Git du jeu.
- Quatre premières captures cardinales d'une même position `map=1, x=544, y=1824` : `angle=0 full=c002be5c` (seq6), `angle=192 full=bfb71230` (seq7), `angle=128 full=77e9aad5` (seq8), `angle=64 full=cc93479c` (seq9). Il s'agit de fingerprints natifs post-READY, **pas** de pixel-golden desktop indépendant.
- Médianes sur les **38 frames post-READY** : `totalUs=85954`, `presentUs=36664`, `flashReadUs=5321`, **17 lectures physiques**, **31584 octets** par frame. Les **38 frames** ont `backing=flash`, `sdRangeUs=0` : la partition raw PAK est utilisée pour les lectures actives ; **aucune mesure de latence microSD gameplay** n'est revendiquée. Les premières frames priming cachent volontairement les presents, donc elles ne sont pas incluses dans ces médianes. Marge `RAMBUDGET RESERVE margin8=28524` puis `27712`, `HEADROOM_OK`, largest8 gameplay `61428 B`, `shapeData=0x0 mediaTexels=0x0` aux frontières vérifiées. Aucun gain RAM/vitesse attribuable à la sonde.
- Les nibbles sources à frontière restent bornés : trois témoins `NATIVEFRAME BOUNDARY-INLINE logical15 actual40 source20480 successorActual68 source32768 byte11`, zéro échec.

## Signalement Malwrath : diagnostic clos pour CE tirage

- Dans la session LOAD, Malwrath sprite322/subtype6 reçoit trois impacts et meurt **`hp=5->0 alive=1->0 xp=6-applied`**, `MONSTERCOMBAT COMMIT seq=10 dropRoll=value/3803b605 dropMaterialize=none`. Le vrai `ESP32/src/esp_native_gameplay_monster_drop.c::resolveDrop` et `EspNativeGameplayMonsterDrop_prepare()` appliquent l'early-out d'origine si `(dropRoll & 0xffU) < 51`. Ici **`0x05 = 5 < 51`** : **absence de drop conforme au RNG**, aucun `MONSTERDROP COMMIT` attendu. Pas de correction gameplay, aucune preuve qu'un butin garanti manque ; d'autres tirages restent à éprouver pour la matérialisation positive.

## Variante écran `esp-cyd-inverted` — build OK, optique matérielle EN ATTENTE

- **Même code et tous les mêmes paramètres** que `esp32-cyd`, via `extends = env:esp32-cyd`. Le seul delta fonctionnel est `-D DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION=1`, appliqué dans `ESP32/src/platform_video.cpp::applyCydInvertedGammaProfile()` : normal `invertDisplay(true)` (INVON) ; variante **`invertDisplay(false)` (INVOFF)**. Re-appliqué après `setRotation`. `ILI9341_2_DRIVER`, `TFT_RGB_ORDER=TFT_BGR`, la LUT gamma 15+15, `setSwapBytes(true)`, SPI/pins, tactile, orientation, framebuffer RGB565 160×120, présentation nearest x2, cache/RNG/PAK/`--wrap` inchangés. Une ligne Serial `[VIDEO] ... alternate-panel inversion=off ...` distingue ce firmware.
- Inclut un seul chemin additionnel `-I.pio/libdeps/esp-cyd-inverted/TFT_eSPI` pour rendre le variant **autonome dès la première compilation** ; cela ne modifie pas la logique. Test hôte compile la **fonction réelle** deux fois avec faux contrôleur et compare quatre commandes, 32 valeurs gamma/contrôle, SWAP identique et INV opposé ; l'inventaire SDL/diagnostics inclut explicitement le quatrième profil. CI compile le variant **avant** `esp32-cyd` afin de prouver l'absence de dépendance au cache `.pio/libdeps` du normal.
- [CI PR code 43738809859](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738809859) et [CI push code 43738804223](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738804223) : **170/170 SUCCESS chacune**, incluant quatre builds PlatformIO et l'upload des deux firmwares. Normal RAM statique **80736 B**, flash **861089 B** ; variante RAM statique **80736 B**, flash **861121 B** (**+32 B**). Ce sont les tailles du linker, pas une nouvelle mesure de heap.
- Sur le nouveau CYD, tester `pio run -e esp-cyd-inverted -t upload` et `./monitorCyd.sh` (depuis `ESP32/`) ; noter la couleur réellement visible et la ligne `[VIDEO]`. **Aucune validation visuelle de l'INVOFF sur le deuxième écran n'a été fournie**. Une inversion rouge/bleu (ordre RGB/BGR) demanderait une autre preuve et ne doit pas être confondue avec INVON/INVOFF. Ne changer ni le framebuffer ni la conversion native dans l'espoir de « corriger » le panneau.

## Frontières et suite

**R-A2b capture native : PASS sur le CYD normal.** **Variante INVOFF : code/CI PASS, validation optique utilisateur EN ATTENTE.** La présence de signatures sur le CYD ne démontre toujours pas la parité full-frame contre `src/Render.c` desktop. L'exécution C host avec le vrai PAK via `--expect-original`, et une preuve desktop full-frame reproductible, restent distinctes avant R-B. Maintenir `shapeData/mediaTexels == NULL` et ne jamais ramener le ZIP runtime. **Aucun merge sans demande explicite.**



---

<a id="record-48ca4b82fb7be191"></a>

**Retained source:** `ESP32/MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md:1`

# SDL-F33 — ancien shim SDL déplacé en oracle hôte, CI PASS

**15 novembre 2026.** [PR #345](https://github.com/Kharn27/DoomRPG-RE/pull/345), branche `agent/esp32-sdl-f33-shim-host-oracle-isolation`. Point de départ GitHub réel : `main=c69844364118a56b30503065aeed95fbfea70a27`, fusion de la PR #344.

## Frontière de code immuable

- `ESP32/src/esp32_sdl.cpp` est déplacé vers `ESP32/test/oracles/esp32_sdl.cpp` ; Git détecte un **renommage pur (0 insertion / 0 suppression)**. Ancien et nouveau blob Git : `b8385250706b8b5396c3f3808e5084ad1f318425`.
- SDL-F3 avait déjà exclu ce shim des firmware ELF. Ici, on retire sa présence trompeuse dans `ESP32/src`, mais on **garde le code de référence byte-for-byte pour l'exécuter en hôte**.
- `ESP32/scripts/build_engine.py` exige dorénavant l'absence de `ESP32/src/esp32_sdl.cpp` et l'existence de `ESP32/test/oracles/esp32_sdl.cpp`. `doomrpg_oracle_retirement_host.py` vérifie les deux refus adversariaux (shim ressuscité dans `src`, oracle hôte manquant) via l'exécution du vrai pré-script SCons.
- Les tests SDL-A/B/C/D/E/F et `native_main_help_host.py` lisent désormais l'oracle dans son nouveau répertoire ; `sdl_shim_permanent_host.py` continue de **compiler et exécuter la vraie implémentation C++** avec les stubs Arduino/TFT. Le garde SDL-F3 épingle le Git blob exact et la localisation.
- `ESP32/platformio.ini` garde explicitement `-<esp32_sdl.cpp>` et `-<esp32_bmp.cpp>` comme barrières fail-closed. Les headers `ESP32/include/SDL.h` et `ESP32/include/esp32_sdl_platform.h` demeurent nécessaires aux anciens oracles hôte ; leur éventuel déplacement est un autre jalon.

## Preuves CI, pas de surinterprétation

**Code vérifié au SHA `713ee11b2224e0d2d5d086c0de162b722f5d3dd1`** par [GitHub Actions run 43758021712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43758021712) : **172 étapes SUCCESS / 172**, aucun échec. Cela inclut les vrais tests historiques SDL, l'oracle C++ shim, le test du pré-script SCons, quatre builds PlatformIO (`esp-cyd-inverted`, `esp32-cyd`, bringup et trace), la parité des unités/defines C/C++ du moteur commun, et les contrôles ELF/compiledb.

Cette modification touche **zéro corps de fonction d'une unité de production compilée**. Aucun changement gameplay, renderer, framebuffer 160×120 RGB565, écran, configuration LCD gamma, niveau PWM, input, SD/PAK, ZIP, audio, save ou RNG. Pas de nouveau `shapeData`, `mediaTexels`, allocation map-wide ou PSRAM. On ne revendique **aucun gain RAM/flash ni nouveau PASS hardware** : le shim était déjà absent des ELFs. Un nouveau flash du CYD est donc sans intérêt pour cette seule séparation de fichiers.

## Après la preuve

Commits suivants : documentation Markdown uniquement, sans mutation des fichiers de production ou des oracles hôte. CI du HEAD documentaire à confirmer avant clôture ; ne jamais présenter une vérification en cours comme PASS. PR à laisser non fusionnée, en attente de la décision utilisateur.

Prochaine direction : audit séparé des **headers SDL host-only** puis réduction bornée des reliquats desktop, en préservant les vrais tests comportementaux.



---

<a id="record-36f77c05f1637d65"></a>

**Retained source:** `ESP32/MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md:1`

# SDL-F34 — header d'attachement SDL sorti des includes de production, CI PASS

**15 novembre 2026.** [PR #346](https://github.com/Kharn27/DoomRPG-RE/pull/346) sur `agent/esp32-sdl-f34-platform-header-oracle`, depuis le vrai GitHub `main=84390da3937913db64ecc18876ac328c0f534765`, fusion vérifiée de #345.

## Frontière

- Déplacement **octet-pour-octet** `ESP32/include/esp32_sdl_platform.h` → `ESP32/test/oracles/esp32_sdl_platform.h` (Git rename **0 ligne modifiée**, blob `6d89897ebbcccaba4dd7e041520fc7776bae6142`).
- Ce header déclarait uniquement `Esp32Sdl_attachDisplay(TFT_eSPI*)`, fonction de l'ancien shim SDL-F33 `ESP32/test/oracles/esp32_sdl.cpp` ; ce shim demeure byte-identique, ne revient pas en production et est **encore compilé et exécuté** par `sdl_shim_permanent_host.py`.
- `ESP32/scripts/build_engine.py` refuse explicitement tout header de même nom sous `ESP32/include` et exige sa présence dans `ESP32/test/oracles` ; `doomrpg_oracle_retirement_host.py` exécute le vrai script sur un projet adversarial avec les deux fautes, chacune devant être rejetée.
- `sdl_f3_uncompiled_shim_host.py` vérifie désormais le blob complet inchangé, son absence des includes firmware et l'absence d'import de ce header dans toutes les sources `ESP32/src` et `ESP32/include`. `sdl_dead_demo_pattern_host.py` vérifie toujours la déclaration historique via l'oracle.
- Les headers `ESP32/include/SDL.h` et `ESP32/include/SDL_mixer.h` **restent** disponibles ; leurs tests de compatibilité desktop/geometry (`sdl_f23_opaque_mixer_header_host.py` et `sdl_f31_native_sound_opaque_header_host.py`) utilisent de vrais modes C11 et ne justifient pas une suppression prématurée. Pas de suppression SDL massive.

## Preuves exactes

**Commit de code `597798ac4e283d79fffb47d033167c06be8b0b0e`**. [GitHub Actions run 43759889292](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43759889292) : **172/172 étapes SUCCESS**, aucun échec : tests hôte SDL historiques, exécution réelle du shim C++, faux SCons adversarial, quatre builds PlatformIO (`esp32-cyd`, `esp-cyd-inverted`, bringup, trace), comparaison des deux moteurs C/C++/defines et audits compiledb/ELF.

**Aucun fichier source natif compilé n'a été modifié**, aucune logique de rendu, PAK/SD, gameplay, automap, audio, input, transition, save, RNG, gamma LCD, PWM ou allocations natives. Le framebuffer reste 160×120 RGB565, le moteur commun des deux CYD est préservé et les invariants `shapeData==NULL` / `mediaTexels==NULL` ne sont pas modifiés.

Ceci est une validation **CI-only** d'une frontière source. Aucun changement du binaire utile, gain RAM/flash, nouveau PASS colorimétrique ni test matériel revendiqué. Pas de flash nécessaire pour F34 seul.

## Clôture

Les commits **après** ce PASS code ne doivent modifier que les fichiers Markdown (ce milestone, `PORTING_STATUS.md`, `DOCUMENTATION.md`). Vérifier leur diff et le succès de la CI HEAD final avant de déclarer la PR merge-ready. Le merge sur `main` reste à la discrétion de l'utilisateur.

**Piste suivante, à auditer depuis le futur main :** les derniers include paths SDL.h/SDL_mixer.h et leur ABI en mode desktop/geometry. Ne jamais déplacer ces headers sans préserver les tests C11 exacts.



---

<a id="record-d75754b9692bdf49"></a>

**Retained source:** `ESP32/MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md:1`

# SDL-F35 — SDL_mixer.h classé comme oracle hôte, CI PASS

**15 novembre 2026 — PR [#348](https://github.com/Kharn27/DoomRPG-RE/pull/348)**, branche `agent/esp32-sdl-f35-mixer-oracle`, depuis le vrai GitHub `main=593631bc67c61a23c10acc04780fefa7966bf358` après fusion SDL-F34 (#346).

## Frontière architecturale

- Uniquement `ESP32/include/SDL_mixer.h` → `ESP32/test/oracles/SDL_mixer.h`, renommage byte-for-byte, **blob Git `59fe49318cb550277f999b5c6307c746eb7f6ad8`, 0 ligne modifiée**.
- `src/Sound.h` **strictement inchangé**. En mode ESP32 native, SDL-F31 a déjà fourni une déclaration opaque `Mix_Chunk`; le firmware n'importe aucun header SDL_mixer.h. En desktop et geometry, la vraie déclaration de test reste incluse avec `-I ESP32/test/oracles`, sans variante de contenu, ni changement de taille/offset du pointeur.
- F23 (`sdl_f23_opaque_mixer_header_host.py`) et F31 (`sdl_f31_native_sound_opaque_header_host.py`) continuent de reconstruire le blob historique avant évolution et compilent/exécutent le vrai C11 dans les trois modes. Le nouveau `sdl_f35_mixer_oracle_host.py` impose l'emplacement, le hash, l'absence d'import dans les sources/headers ESP32 de production et les mêmes layouts C11.
- `ESP32/scripts/build_engine.py` refuse le retour du header sous `ESP32/include` ainsi que la disparition de la copie oracle ; `doomrpg_oracle_retirement_host.py` vérifie ces deux refus avec le vrai pré-script SCons dans un faux projet.
- `ESP32/include/SDL.h` reste présent : plusieurs tests desktop/geometry en dépendent encore. Son éventuel déplacement exige un jalon propre, et n'est **pas** couvert par F35.

## Preuves GitHub

**Code validé : `0b9ab6d01407b86e43293d47ed20c0d886125f88`.**

- [GitHub Actions PR run 43762478877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762478877) : **173/173 SUCCESS**.
- [GitHub Actions push run 43762438757](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762438757) : **173/173 SUCCESS**.
- Suite hôte SDL historique, nouveaux cas de refus, quatre environnements PlatformIO (`esp32-cyd`, `esp-cyd-inverted`, `esp32-cyd-bringup`, `esp32-cyd-trace`), inventaires compiledb et ELF, zéro fonction SDL liée et parité des unités/flags moteur pour les deux builds de production.
- Diff source : aucun fichier `ESP32/src` ni `src/Sound.h` modifié ; `SDL_mixer.h` ne change aucun octet, seules les voies de test/CI/build-gate changent.

## Limites et suite

**CI-only.** Aucun nouveau test de la vraie carte n'est exigé pour ce changement d'organisation hôte. Ne pas inventer de nouveau PASS Serial, gain RAM/flash, modification gameplay/render/audio, de la dalle ou des données PAK. Le runtime ne réintroduit ni SDL ni ZIP. Documentation et milestone ajoutés **après** double CI du code ; seuls des fichiers Markdown changent dans le commit post-validation. Vérifier la CI du HEAD final avant fusion. La PR n'est **pas fusionnée** sans demande de l'utilisateur.

La frontière restante à auditer est `ESP32/include/SDL.h` et ses consommateurs desktop/geometry, sans suppression automatique.



---

<a id="record-5ba9f1924fc8f924"></a>

**Retained source:** `ESP32/MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md:1`

# SDL-F36 — SDL.h seul dernier header SDL de compatibilité, oracle hôte CI PASS

**15 novembre 2026 — [PR #349](https://github.com/Kharn27/DoomRPG-RE/pull/349)** sur `agent/esp32-sdl-f36-sdl-header-host-oracle`, base vérifiée après fusion #348 : `main=3fb287dc759cc6bd6d121b18a4a3f4d8fb8f9355`.

## Frontière et comportement inchangé

- Renommage Git **0 ligne modifiée** : `ESP32/include/SDL.h` → `ESP32/test/oracles/SDL.h`, Git blob strict `da1040d4fa36f70cafe1141f0d6e573741a3d575`.
- F35 avait déjà sorti `SDL_mixer.h` ; désormais aucun `SDL.h` / `SDL_mixer.h` ne reste dans `ESP32/include`.
- Aucune source `ESP32/src`, source desktop `src`, configuration `platformio.ini`, `Sound.h`, tableau de textures, framebuffer, gamma LCD, PAK, gameplay, audio, ni profil de dalle modifié.
- Pré-script `ESP32/scripts/build_engine.py` fail-closed pour retour `SDL.h` en production ou perte de l'oracle. `doomrpg_oracle_retirement_host.py` exécute les deux erreurs avec le vrai pré-script.
- Probes historiques SDL-A, F4-F31/F35, géométrie, Render/Root/RNG/Canvas gardent leurs tests d'ABI C/C++ exacts et chargent `test/oracles` explicitement. Les anciennes sources hôte peuvent encore importer `<SDL.h>` dans leurs modes non natifs : **le header n'a pas été supprimé comme référence**.
- Nouveau `sdl_f36_sdl_header_oracle_host.py` : blob entier exact et taille/compatibilité des types SDL_Rect, SDL_Texture, SDL_Color, SDL_Surface, SDL_PixelFormat et SDL_Palette en C11 desktop/geometry. Les tests de vrais fichiers `.d` F30 restent l'autorité sur l'absence d'import SDL lors de la compilation Xtensa.
- En CI, les commandes `cc` host-only ont un chemin `-IESP32/test/oracles`. Aucun ajout de ce chemin à la compilation firmware PlatformIO. Cette distinction évite qu'un import natif accidental soit masqué par un chemin d'oracle partagé.

## Preuves de validation du code

**Candidat final testé : `629c7562215319c88c5b17e7147b43c995cbd101`.**

- [Workflow PR 43765337965](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765337965) : **175/175 SUCCESS**.
- [Workflow push 43765333693](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765333693) : **174/174 SUCCESS**.
- Quatre profils : `esp32-cyd`, `esp-cyd-inverted`, `esp32-cyd-bringup`, `esp32-cyd-trace` ; parité stricte des moteurs release, compiledb/.d native SDL-free, audits ELF et oracles historiques.
- Premiers échecs CI F36 liés à la relocalisation de l'include dans des probes hôte de RNG, monstres et démarrage ; corrigés sur cette branche avant le double PASS. Aucun changement correctif firmware.

## Séparation matérielle et suites

Ce milestone isole une dépendance **de développement et de test seulement** : pas de nouveau flash ni PASS Serial matériel ; aucun bénéfice de RAM/flash ni changement de comportement natif revendiqué. Un test optique des panneaux/gammas n'est pas pertinent ici.

Après ce double PASS, seul un commit **Markdown-only** ajoute ce rapport, `PORTING_STATUS.md`, `DOCUMENTATION.md` et `test/oracles/README.md`. Revalider les deux CI au HEAD documentaire avant merge. **Ne pas fusionner sans approbation explicite**.

Le nettoyage SDL suivant ne doit pas effacer aveuglément des déclarations desktop : rechercher les frontières legacy restantes avec une preuve de consommateurs réels, ou clore l'effort SDL si seules des références de comportement subsistent.



---

<a id="record-c2f9181c1cc76c1f"></a>

**Retained source:** `ESP32/MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md:1`

# ARCH-RC0 — vraie cartographie des interpositions natives `--wrap` dans quatre ELF

**16 novembre 2026 — [PR #354](https://github.com/Kharn27/DoomRPG-RE/pull/354)**, [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340). Base `main` GitHub exactement vérifiée **après fusion de #351** : `4844d4da3c65e7b4fd9ea4117a76ac676d23e764`.

## Motivation et frontière

Le firmware n'embarque plus SDL et ne compile plus les 21 TUs desktop originaux ([audit post-SDL](ARCH_POST_SDL_AUDIT.md)). Son intégration native utilise pourtant de nombreuses interpositions GNU ld `-Wl,--wrap=...`. La suppression de ces flags sur la seule foi de leur présence textuelle dans `platformio.ini`, ou de la disparition d'un symbole, serait dangereuse.

La prochaine extraction du vrai sampler mural R-B nécessite toujours une preuve comportementale *full-frame* avec les ressources originales, distincte des témoins R-A2a/R-A2b déjà acquis. **ARCH-RC0 est donc un inventaire R-C préalable et indépendant, sans refactoring des appels.** Il permet de choisir de façon factuelle la première frontière de composition native à clarifier plus tard.

## Réalisation

- Nouveau test permanent `ESP32/test/native_wrap_linkage_inventory_host.py` : lit les sections réelles `ESP32/platformio.ini`, refuse une déclaration `--wrap` malformée, doublée ou inattendue ; protège quelques frontières essentielles comme le rendu, la lecture PAK et la RNG. Les extensions d'environnement sont inventoriées séparément.
- Pour **chacun des quatre firmwares réellement construits**, lit `xtensa-esp32-elf-nm -S --defined-only firmware.elf` et `xtensa-esp32-elf-objdump -d firmware.elf`. Rapproche les flags `--wrap` des corps `__wrap_*` **effectivement liés**, puis liste les *call/jump sites directs visibles* comme témoins supplémentaires.
- Un wrapper défini dans l'ELF **ne prouve pas qu'il s'exécute en gameplay** ; l'absence de call site direct visible **ne prouve pas qu'il est dormant** (indirection, optimisations). Les rapports font explicitement cette distinction. L'inventaire n'attribue aucun gain RAM/flash, aucun appel runtime ni aucune équivalence sémantique non mesurée.
- Le test `--compare-release` refuse une différence de frontières déclarées ou d'admission des symboles liés entre `esp32-cyd` et `esp-cyd-inverted`. Il ne compare pas artificiellement des compteurs de calls, qui peuvent dépendre du binaire de la dalle.
- Les trois wrappers système `__wrap_esp_log_write`, `__wrap_esp_log_writev`, `__wrap_log_printf` sont présents dans les **quatre ELF** et relèvent du toolchain ESP32 : ils ne font **pas** partie des 45 `--wrap` configurés pour Doom RPG. Ils sont explicitement reconnus ; **tout autre wrapper lié non déclaré** échoue fermé.
- La CI lance le self-test adversarial avant les builds et l'inventaire des quatre ELF après les audits desktop. Quatre rapports JSON `native_wrap_inventory.json` sont conservés dans les artefacts avec les firmwares : ce sont des **métadonnées de linkage**, sans assets privés ni capture de gameplay.

## Mesures effectives du code testé

| Firmware | Flags natifs déclarés | Wrappers liés | Frontières avec témoin call/jump direct | Diagnostics absents |
| --- | ---: | ---: | ---: | --- |
| `esp32-cyd` | 45 | 45 | 45 | 0 |
| `esp-cyd-inverted` | 45 | 45 | 45 | 0 |
| `esp32-cyd-bringup` | 50 | 48 | 48 | 2 |
| `esp32-cyd-trace` | 45 | 45 | 45 | 0 |

Les deux sondes bringup déclarées mais non liées sont `DoomRPG_probeNativeMenuSpriteFrame` et `DoomRPG_probeNativeMainMenuOverlay`, déjà commentées « dormant » dans `platformio.ini` ; c'est **une absence de définition finale**, pas une preuve d'un comportement retiré.

Le corpus normal prouve que **les 45 frontières ne sont pas de simples options mortes** : chaque wrapper métier est réellement lié et possède au moins un appel direct visible dans le désassemblage. Exemples de plusieurs consommateurs dans le rapport : `Esp32PlatformVideo_present`, `EspMapRuntime_getLine`, `EspAssetPack_readRange`. Cela justifie de ne **pas** les supprimer en groupe.

**Commit code final testé :** `74a3ab8531f6beb574f436fa5cc0ed7e7b6a519a`. Double CI :
- [PR run #43781252701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781252701) — **SUCCESS**, tests hôte, quatre builds et audits ELF ;
- [push run #43781245851](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781245851) — **SUCCESS**, mêmes garde-fous.

Les premiers runs du code avant renforcement de l'allowlist étaient également verts ([PR 43780626959](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43780626959), [push 43780597595](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43780597595)). Ils ont permis de constater indépendamment la présence des trois adaptateurs du toolchain. **Recontrôler la double CI après les commits purement documentaires avant toute fusion**.

## Suite de qualité native

- **R-B (sampler mural)** : obtenir d'abord une preuve originale full-frame reproductible, puis extraire le petit contrat de bloc 4-bpp/cache borné et de successeur sans modifier les pixels. Ne pas réintroduire `mediaTexels` map-wide ; les vrais 7/37 voisins PAK physiques divergents démontrent que l'adjacence naïve est incorrecte.
- **R-C1 (composition)** : choisir **une** frontière observée dans les JSON, examiner ses vrais consommateurs et l'ordre des effets, puis migrer vers un appel/interface directe si les oracles C et un test CYD prouvent strictement la parité. Un seul wrapper à la fois, avec rollback fail-closed ; aucune suppression « parce qu'il n'est plus SDL ».
- **R-D (headers historiques)** : retirer progressivement les dépendances aux structures desktop selon les consommateurs réels, sans détruire les oracles.

**Aucune source firmware `ESP32/src`, aucun `src` desktop, aucun flag dans `platformio.ini`, aucun pixel, audio R2e, cache PAK, SRAM ou profil LCD n'a été modifié.** ARCH-RC0 est un milestone **host/CI-only**. Pas de flash demandé, pas de PASS matériel inventé. Le vrai CYD devra tester la future PR modifiant un owner ou une interposition. **Ne pas merger #354 sans accord explicite.**



---

<a id="record-a5fd810d5bebb31e"></a>

**Retained source:** `ESP32/MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md:1`

# ARCH-RC1 — retrait de deux interpositions bringup historiquement dormantes

**16 novembre 2026 — [PR #355](https://github.com/Kharn27/DoomRPG-RE/pull/355)**. Départ vérifié du véritable `main` GitHub **après fusion de #354** : `34b9ddce42354fa65cbcf1e7b81aae1568a4ac6f`. Référence architecturale : [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340) et [ARCH-RC0](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md).

## Constat indépendant sur quatre vrais ELF (RC0)

L'inventaire préalable RC0 a obtenu, dans les quatre vrais `firmware.elf` Xtensa, **45 wrappers métiers liés et avec témoin d'appel direct** dans le normal, l'inverted et le trace ; pour le bringup : **50 flags déclarés, 48 corps `__wrap_*` liés, 48 témoins directs**. Deux flags bringup seulement n'avaient pas de propriétaire lié :

- `-Wl,--wrap=DoomRPG_probeNativeMenuSpriteFrame`
- `-Wl,--wrap=DoomRPG_probeNativeMainMenuOverlay`

Il s'agit de vieux ponts de sondage entre menu et dashboard. L'absence de corps `__wrap_*` lié est une **preuve de composition ELF**, pas à elle seule une preuve d'absence de toute exécution comportementale. La présente étape ne retire que les **flags linker inopérants** (pas les fonctions, pas les vrais propriétaires de compositing).

## Modification exactement bornée

1. Dans `ESP32/platformio.ini`, supprimer seulement ces deux lignes bringup et mettre à jour leur commentaire. Les trois flags bringup encore actifs restent : `EspNativeFirstFrame_route`, `EspNativeGameplayInteractionInventory_log`, `EspNativeResidentGameplay_service`.
2. Dans `ESP32/test/native_wrap_linkage_inventory_host.py`, passer de **45+5** à **45+3**, épingler la liste des trois survivants, **refuser l'ajout ultérieur** de chacun des deux anciens `--wrap` dans n'importe quel environnement, et **échouer fermé si un `__wrap_*` retiré apparaît dans un vrai ELF**.
3. Pour les **quatre vrais ELF**, renforcer l'invariant de cohérence : toute frontière `--wrap` encore déclarée doit avoir un propriétaire lié. Les trois wrappers `__wrap_esp_log_write`, `__wrap_esp_log_writev` et `__wrap_log_printf` restent identifiés à part comme appartenant au toolchain ESP32, non aux interpositions métier.
4. Renommer les deux étapes CI d'audit en ARCH-RC1, conserver les rapports `native_wrap_inventory.json` avec les artefacts des quatre firmwares. Les tests hôte adversariaux (doublons, malformations, ressuscitation, divergence normal/inverted) restent exécutés **avant** les builds.

## Résultats mesurés sur le vrai code candidat

| Environnement | Déclarations natives `--wrap` | Wrappers réellement liés | Avec témoin direct `call/j` | Résultat |
| --- | ---: | ---: | ---: | --- |
| `esp32-cyd` | 45 | 45 | 45 | PASS |
| `esp-cyd-inverted` | 45 | 45 | 45 | PASS |
| `esp32-cyd-bringup` | 48 | 48 | 48 | PASS |
| `esp32-cyd-trace` | 45 | 45 | 45 | PASS |

Code testé, immuable ensuite : `7c7e429c29e117840fbf6016d559ddb2d7b8210b`.

- [CI PR #43782887871](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782887871) — **SUCCESS**, quatre builds, parité du moteur release, tests historiques et audit ARCH-RC1.
- [CI push #43782850481](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782850481) — **SUCCESS**, mêmes étapes. Le log du push confirme `esp32-cyd-bringup declared=48 linked=48 directCallWitness=48` et `PASS ... common release engine wraps=45`.
- **Validation CI, pas validation matérielle :** aucun nouveau log Serial du CYD. Une définition wrapper liée et un appel direct statique ne signifient pas qu'une branche de gameplay l'exécute en pratique.
- La double CI **du HEAD documentaire final** doit de nouveau être verte avant fusion.

## Limites et suite

Aucune source `ESP32/src` ou `src` de l'ancien desktop n'est modifiée. Aucun `--wrap` de production ou inverted retiré ; aucun changement des 45 flags de la release, du toucher, du framebuffer, du rendu, de l'audio R2e, des maps, de la RNG, du PAK/ZIP ou de la RAM allouée. La modification est **limitée au bringup diagnostique et aux protections de CI**. Aucun gain de SRAM, flash, ni performance n'est revendiqué.

**R-C2** doit maintenant examiner la première **interposition liée réellement active** avec ses consommateurs (par exemple, l'inventaire RC0 signale `EspAssetPack_residentResetStats` avec un témoin direct : à étudier, pas à supprimer automatiquement). Conserver le contrat de l'appel, l'ordre des effets et les oracles avant migration de la composition linker vers une vraie interface native. Si le firmware runtime change, faire tester `esp32-cyd` sur le vrai CYD et ne documenter un PASS matériel que sur les logs exacts.

En parallèle, **R-B sampler mural** reste conditionné au vrai golden original full-frame, sans regrouper le desktop `mediaTexels` ni lire un faux voisin physique du PAK. Une famille, un milestone, un rollback clair. **PR non fusionnée sans consentement explicite.**



---

<a id="record-594349a81fbbf06b"></a>

**Retained source:** `ESP32/MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md:1`

# ARCH-RC3 — deuxième interposition active remplacée par hook natif de fermeture PAK — PASS CYD

**17 novembre 2026 (heure France), PR [#361](https://github.com/Kharn27/DoomRPG-RE/pull/361)**. Branche `agent/esp32-arch-rc3-resident-end-hook`, base exacte vérifiée du vrai `main` après fusion RC2 [#359](https://github.com/Kharn27/DoomRPG-RE/pull/359) : `661eae9721568cea1e322e8a16d102fc173a656b`. Issue architecturale [#340](https://github.com/Kharn27/DoomRPG-RE/issues/340) ; jalon précédent [ARCH-RC2](MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md).

## Contrat exact conservé

Ancien `__wrap_EspAssetPack_residentEnd()` lié en production : en TRACE seulement, `reportIoSample("resident-end")` puis `invalidatePhysicalBaseline()` **avant** `__real_EspAssetPack_residentEnd()`. Ce préambule devait s'exécuter même si la vraie API retournait `0` pour `openReady`. En INFO, le wrapper n'avait aucun effet observable hors appel du vrai propriétaire.

ARCH-RC3 retire uniquement le flag `-Wl,--wrap=EspAssetPack_residentEnd`, les alias `__wrap_`/`__real_` correspondants, et appelle désormais la petite interface native C permanente `EspAssetPackIoProbe_beforeResidentEnd(void)` depuis `EspAssetPack_residentEnd()`, **avant** le test `if (openReady)`. La fonction du propriétaire conserve tels quels le retour de refus, les drapeaux `residentLargeRangeEnabled`/`residentEnabled`, `resetPhysicalState()`, le `free(residentCache)` conditionnel et `clearMapFlashRuntime(true)`. Le hook TRACE vit dans `esp_asset_pack_perf_probe.cpp` et partage l'ABI de `esp_asset_pack_io_probe.h` introduite en RC2. Aucune allocation ajoutée, nouveau propriétaire, source ZIP, audio, gameplay, renderer, LCD ou framebuffer modifiés.

## Vérification hôte, CI et ELF

- `ESP32/test/native_resident_end_boundary_host.py` extrait les **vrais corps C++** du propriétaire et du hook, et les recompile en hôte : huit cas INFO/TRACE × PAK `openReady=0/1` × cache absent/présent, incluant refus d'une fermeture avec émission TRACE, et **12 fixtures négatives** qui rejettent suppression ou mauvais ordre du hook, des opérations d'état ou de nettoyage. Ce test est un oracle d'API limité, pas un émulateur complet du CYD.
- La garde d'inventaire `native_wrap_linkage_inventory_host.py` refuse maintenant une résurrection du `--wrap=EspAssetPack_residentEnd`, en plus du stats-reset RC2 et des deux anciens bringup RC1 ; parité de profils vérifiée.
- **Commit de code et de tests matériellement flashé : `04b9ff315f5714c7180301d734181acbbaf9e978`** ; les deux CI de ce HEAD sont **SUCCESS**, incluant hôte et quatre builds : [PR 43967112121](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967112121) et [push 43967102641](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967102641). Audit des véritables ELF : `esp32-cyd 43/43/43`, `esp-cyd-inverted 43/43/43`, `esp32-cyd-bringup 46/46/46`, `esp32-cyd-trace 43/43/43` (**déclaré / lié / témoin d'appel direct**). Les 3 adaptateurs de log du toolchain ne sont pas des wrappers métier.
- Les quatre profils partagent le même moteur en production pour normal/inverted ; seul le profil d'écran diffère.

## Validation sur le vrai ESP32 classic CYD — PASS RC3

Utilisateur : « LE test SI cest ok fusionne ... ». Log physique **`platformio-device-monitor-261116-235307.log`**, 2249 lignes, SHA-256 **`7d148e00a91acb7a4850e7ffbf2a9925c122b2098597163fcdfa6e46ed219343`** ; ESP32-D0WD-V3 240 MHz, 4 MB flash, aucune PSRAM, ILI9341 320×240 / framebuffer natif 160×120. Profil **`esp-cyd-inverted`**, témoin `[VIDEO] CYD display profile alternate-panel inversion=off gamma=ILI9341-driver-E0E1-trial BGR=unchanged resampling=nearest framebuffer=untouched`. Attention : `inversion=off` désigne ici la polarité LCD du profil **inverted**, et non l'environnement normal. Aucun identifiant SHA cryptographiquement imprimé dans la sortie Serial ; la correspondance code testé ↔ binaire repose sur la branche de test annoncée et les CI du code.

- Session 1 : `MENU_MAIN -> Start Game -> ST_INTRO -> Entrance /intro.bsp` ; PAK indexé à **241 entrées**, CRC BSP `623f34e4`, arena `14095 B`, `[MAPFLASH] REUSE HIT` puis `ARM resident=1`, `[TRANSITIONLOAD] RELEASE ... progress=100`, `[ENGINESESSION] READY map=1 ... shapeData=0x0 mediaTexels=0x0`.
- Gameplay et couches de contrôle : mouvements/rotations, dialogues opcodes 8 et 26 puis `19`, transformation et retrait de caisses, armure/medkit, animations ouverture/fermeture de porte, HUB/SYSTEM. Écran MENU_MAIN initial, Help/About et Options/Video également utilisés, sans anomalie fatale.
- Première sortie : `[SYS] EXIT-CONFIRMED`, `[RESIDENTRESET] heap8=88016->106024 released=18008 before=1/1/1/1/1/1/1 after=0/0/0/0/0/0/0 empty=1`, `[SYSEXIT] MENU-READY ... resident=empty saveWrite=no checkpoint=unchanged`.
- LOAD sauvegarde **V11**, slot `/DoomRPG-ESP32-slot04.sav` de **5604 B**, retour à Entrance avec `MAPFLASH REUSE HIT`, `ARM resident=1`, `TRANSITIONLOAD RELEASE progress=100` et `ENGINESESSION READY` ; progression et overlay de loading terminés proprement.
- Deuxième sortie : **exactement le même** `[RESIDENTRESET] heap8=88016->106024 released=18008 ... after=0/0/0/0/0/0/0 empty=1`, puis `[SYSEXIT] MENU-READY ... resident=empty`.
- Audio sur les deux cycles (observation complémentaire, non modifié par RC3) : `[ENTRANCEMUSIC] FINAL ... underruns=0 recoveries=0` ; premier `frames=1094149`, second `frames=690996` ; respectivement `gapsOver90us=1` et `2` (**non zéro**, sans underflow ni recovery) ; `timer=OFF dacPad=OFF file=CLOSED`. Heap8 après arrêt audio **`126876 B` les deux fois** ; `largest8=86004 B`. Heap8 minimum relevé dans les lignes `[ALIVE]` en gameplay : **`56520 B`** (première session) et **`60048 B`** (deuxième). La répétabilité des sorties ne montre pas de fuite dans ce scénario.
- Invariants `shapeData=0x0` et `mediaTexels=0x0` sur les points d'entrée, `ENGINESESSION READY` et cleanup menu ; pas de panic/Guru Meditation/WDT/assertion dans les 2249 lignes.

**Frontière matérielle : PASS limité mais suffisant pour RC3.** Le log couvre deux chemins de sortie/resume sur **Entrance uniquement**, deux réemplois flash `REUSE HIT` ; il ne prouve pas un changement de carte, un `MAPFLASH STAGE`, le cas négatif runtime `openReady=1`, ni l'observation TRACE sur vrai matériel (l'oracle host vérifie ces chemins). Les témoins `[NATIVEFRAME] BOUNDARY-INLINE` sont hors scope ; sampler R-B **reste bloqué** jusqu'au golden desktop full-frame. Ne jamais en déduire des mesures de gain RAM ou flash.

## Fermeture

Après validation CYD, **strictement docs-only** : ce rapport + entrées `PORTING_STATUS.md` et `DOCUMENTATION.md`. Vérifier que le diff post-PASS n'a aucun code/CI, attendre **double CI SUCCESS sur le HEAD documentaire exact** avant fusion explicite autorisée. Après fusion, récupérer SHA exact de `main` avant toute nouvelle branche agent. Le prochain milestone est à choisir par audit de l'ELF/du legacy, une seule famille ou frontière par étape, sans toucher audio ni R-B sans golden.



---

<a id="record-053cff5757ddba49"></a>

**Retained source:** `ESP32/MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md:1`

# ARCH-RC4 — retrait de l'interposition readRange PAK, observation TRACE native explicite : PASS CYD

**17 novembre 2026, PR [#363](https://github.com/Kharn27/DoomRPG-RE/pull/363)**. Base exacte du vrai `main` après fusion RC3 et #360 : `1e9c1268c30c1051836be6fb066e6d927064415e`. Branche `agent/esp32-arch-rc4-read-range-observer`. Issue [#340](https://github.com/Kharn27/DoomRPG-RE/issues/340), jalon précédent [RC3](MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md).

## Frontière et comportement

La sélection est issue de l'audit des propriétaires survivants : `EspAssetPack_residentBegin` contient la préparation de la flash et les chemins d'échec/présentation du chargement ; `Esp32PlatformVideo_present` compose plusieurs états modaux/rendu ; les risques sont plus élevés. RC4 retire **seulement** `-Wl,--wrap=EspAssetPack_readRange` et `__wrap_EspAssetPack_readRange` / `__real_EspAssetPack_readRange`. Le corps de lecture d'origine est déplacé, hormis son nom, **à l'identique** dans `static readRangeCore()` ; `EspAssetPack_readRange()` appelle explicitement `EspAssetPackIoProbe_beforeReadRange()` puis le core puis `EspAssetPackIoProbe_afterReadRange(start)`. Ces deux petits hooks C sont déclarés dans `esp_asset_pack_io_probe.h` et implémentés par l'observateur déjà propriétaire des compteurs. En TRACE : baseline physique avant lecture, chronométrage d'une requête logique complète (y compris erreurs, refus d'ouverture, zéro octet), compteur/somme/max et flush au seuil de 64. INFO : aucune mesure ni invocation chronométrique dans le chemin public, résultat PAK inchangé. Les propriétaires SD/source-probe/flash/cache/validation sont inchangés. Pas de nouveau buffer, allocation, lecture ZIP runtime, renderer, gameplay, LCD, audio ou modification de l'API de présentation.

## Vérification hôte, CI et quatre ELFs réels

**Commit définitif de code et de tests matériellement flashé : `912678056082d72bbd3291230b1f6427ad4a0221`** (les commits précédents de la branche ont corrigé des fixtures adversariales ; seul ce HEAD est retenu). L'oracle `ESP32/test/native_read_range_boundary_host.py` extrait le **vrai C++** des deux hooks, de l'API publique et du core, teste INFO et TRACE (17 chemins de lecture, vidage de seuil 64), et rejette **11 mutations adversariales**. Il ne simule pas un ESP32 réel. Le test d'inventaire empêche la réintroduction des interpositions retirées, et compare le moteur des deux builds release.

Double CI sur le **même HEAD de code** : [push 43984410493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984410493) **SUCCESS** et [PR 43984421724](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984421724) **SUCCESS**. Les journaux CI confirment chacun les véritables ELFs **déclarés / liés / témoins directs** :
- `esp32-cyd` : **42/42/42**
- `esp-cyd-inverted` : **42/42/42**
- `esp32-cyd-bringup` : **45/45/45**
- `esp32-cyd-trace` : **42/42/42**

Trois wrappers de logging toolchain dans chaque ELF, indépendants des interpositions Doom RPG. Témoin direct lié ne signifie pas preuve d'exécution matérielle.

## Test réel utilisateur — PASS RC4 (scope explicitement limité)

Le **vrai classic CYD ESP32-D0WD-V3 240 MHz / flash 4 MB / PSRAM 0 B** a démarré sur **`esp-cyd-inverted`** (ligne `[VIDEO] ... alternate-panel inversion=off`, qui désigne la polarité du profil alternatif). Capture `platformio-device-monitor-261117-014629.log`, **2043 lignes**, SHA-256 **`caf4e52784f66d02744422531d851156c5d044aeb5c7c8dcd6b79159ff0b687e`**. Le Serial n'imprime pas le SHA firmware cryptographique ; l'attribution au HEAD testé repose sur la branche/CI fournie et le scénario utilisateur.

- Démarrage `MENU_MAIN` -> nouvelle partie -> intro puis `Entrance /intro.bsp` ; PAK natif indexé à **241 entrées**, runtime compact `arenaBytes=14095`, carte `sourceCRC=623f34e4`. Transition avec `[MAPFLASH] REUSE HIT` et `ARM resident=1` ; `[TRANSITIONLOAD] RELEASE ... progress=100` ; `[ENGINESESSION] READY map=1 ... shapeData=0x0 mediaTexels=0x0`. Gestes réellement effectués : déplacements, rotations, un dialogue 8 et 26 (reprise opcode 19), destruction/transformation de caisses, acquisition d'armure/medkit/munitions/Fire Ext, animations de porte, HUB/SYSTEM puis EXIT sans sauvegarde.
- **1ère fermeture :** `[RESIDENTRESET] heap8=88228->106236 released=18008 before=1/1/1/1/1/1/1 after=0/0/0/0/0/0/0 empty=1` ; `[SYSEXIT] MENU-READY ... resident=empty saveWrite=no checkpoint=unchanged`.
- LOAD confirmé du slot `/DoomRPG-ESP32-slot04.sav`, **V11**, **5604 B**, restauré sur Entrance ; deuxième `[MAPFLASH] REUSE HIT`, nouveau `ARM resident=1`, transition `progress=100`, `[ENGINESESSION] READY ... shapeData=0x0 mediaTexels=0x0`. **2ème fermeture strictement identique** `[RESIDENTRESET] heap8=88228->106236 released=18008 ... empty=1`, puis second `[SYSEXIT] MENU-READY ... resident=empty`.
- Une seule carte physique et deux cycles sur Entrance : les logs ne démontrent ni changement de niveau, ni réécriture de slot map-flash, ni refus de lecture PAK en réel, ni instrumentation TRACE exécutée sur matériel. La nouvelle observation `readRange` étant TRACE-only, son exactitude/les échecs restent prouvés **par les tests hôte**, pas par ce log INFO.
- Audio **non modifié par RC4**, mais observation non régressive : intro `FINAL frames=255315 underruns=0 recoveries=0 gapsOver90us=0` ; Entrance sessions `FINAL frames=957170` puis `847596`, **0 underrun / 0 recovery / 0 gap>90µs** sur les deux, DAC/timer/fichier **OFF/OFF/CLOSED** à chaque fin. `heap8After=127076` et `largest8=86004` strictement identiques après les deux exits. Heap8 minimum parmi les lignes `[ALIVE]` en gameplay **59600 B** première session, **60260 B** deuxième (échantillonnage, non preuve de minimum absolu). Deux `[RAMBUDGET] RESERVE ... HEADROOM_OK`.
- Aucune occurrence de Guru Meditation, panic, assertion fatale, WDT ni shapeData/mediaTexels non NULL dans la capture. Le sampler R-B **n'est pas autorisé** sans golden desktop original full-frame.

## Clôture et merge

**PASS matériel RC4 dans le scope ci-dessus.** Après le HEAD testé, seuls ce milestone et des paragraphes de `PORTING_STATUS.md` / `DOCUMENTATION.md` doivent changer. Vérifier le diff post-test docs-only et la **double CI SUCCESS sur le HEAD documentaire** avant fusion autorisée (l'utilisateur a explicitement demandé « si c'est ok tu fusionnes et on continue »). Après fusion, relire le `main` GitHub et son SHA exact avant toute branche RC5.



---

<a id="record-ab2efd67ae7d97f3"></a>

**Retained source:** `ESP32/MILESTONE_PR369_ARCH_RC7_PROJECTION_READ_BOUNDARY_CYD_PASS.md:1`

# ARCH-RC7 — retrait des deux --wrap de lecture ActionEngine : PASS CYD borné

**17 novembre 2026 — [PR #369](https://github.com/Kharn27/DoomRPG-RE/pull/369).** Base exacte du vrai `main` au lancement : `9f005541314e6b69e31a93ad303bba2690a92c90`. Branche `agent/esp32-arch-rc7-projection-read-hooks`. **Code testé selon le scénario utilisateur : `be27cabc03d780075fce68fb9f5e6c0e775aa9cf`**, après cinq commits de code/test/CI ; les commits post-Serial sont **documentation uniquement**. Le Serial ne contient **pas** de SHA Git encodé dans le firmware : l'attribution relève de la branche communiquée et du test utilisateur, non d'une mesure cryptographique embarquée.

## Frontière architecturale

Deux interpositions GNU ld supprimées comme **lot homogène**, après audit de 40 wrappers actifs :
- `-Wl,--wrap=EspNativeGameplayActionEngine_getVisualState`
- `-Wl,--wrap=EspNativeGameplayActionEngine_getEntity`

Les anciens corps du propriétaire `esp_native_gameplay_projection_overlay.c` deviennent des points d'entrée **explicites** `EspNativeGameplayProjectionOverlay_getVisualState/getEntity`, composés directement dans `esp_native_gameplay_monster_combat.c` et `esp_native_gameplay_monster_trace.c`. La vue combat ajoute son overlay liveness/pain, la vue trace ne réinjecte pas le combat (pas de récursion). L'ordre legacy de masquage, caisses, ressources consommées, animation monstre, et les fail-closed sont conservés ; aucun nouvel owner persistant, grosse allocation ou changement du PAK/ZIP, framebuffer, RNG, audio ou présentateur.

**Ne pas retirer dans ce lot** les interpositions `EspMapSpriteTopology_getVisualState/getEntity`, ni `EspMapRuntime_getMapSprite` : elles servent plusieurs consommateurs (topologie, collisions, rendu, entités, save et lecture brute) et demandent un contrat de migration plus large.

## Logiciel et CI sur le code testé

Oracle hôte des **cinq corps C réels** : **17 cas** succès/échec + **13 mutants adversariaux** rejetés ; état de caisse sur deux passes et interruption avant/après chacune, suppression des entités consommées, null/out-of-range, pose attaque. Audit du véritable linker Xtensa avec 4 ELF et témoin de call direct :
- `esp32-cyd` **38/38/38** ; `esp-cyd-inverted` **38/38/38** ; `esp32-cyd-trace` **38/38/38**
- `esp32-cyd-bringup` **41/41/41** (trois wrappers de diagnostic propres au profil)

Deux workflows **SUCCESS** sur le code HEAD `be27cabc...` :
- [push 44002349374](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002349374)
- [PR 44002356702](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002356702)

Les trois wrappers de logging de l'outil ESP32 ne sont pas comptés dans ces frontières métier.

## Vrai test utilisateur CYD — PASS RC7 borné

Capture **`platformio-device-monitor-261117-192034.log`** : **2149 lignes, 283740 octets, SHA256 `f027aeb72fb9edd8ba3fa8c9e9424c5dde91e4dcab423f37cc1d67a5e6a8c482`**. Matériel ESP32-D0WD-V3, 240 MHz, flash 4MiB, **0 PSRAM**, 160×120 RGB565 = 38400B, TFT x2. Le Serial annonce `alternate-panel inversion=off` ; cela documente le profil d'écran observé, **pas la chaîne PlatformIO choisie lors du flash**. La parité firmware normal/inverted est démontrée en CI, non sur deux cartes dans ce log.

**Session 1 :** MENU_MAIN→OPTIONS/SOUND→OFF→START→intro complète→Entrance neuf. `MAPFLASH REUSE HIT`, `TRANSITIONLOAD RELEASE ... progress=100`, `ENGINESESSION READY map=1 angle=64 shapeData=0x0 mediaTexels=0x0`. Deux `CRATE COMMIT` (sprites **127** et **56**, transformés en resource tile92) et pickups subséquents de caisse ; trois dialogues fermés et reprises opcode19 (deux en session fraîche, troisième avant reprise de checkpoint selon lignes 604, 792, 883). Portes animées, déplacements/rotations, HUB inventory/system puis EXIT : `RESIDENTRESET heap8=109520->127528 released=18008 ... empty=1`, `SYSEXIT MENU-READY resident=empty`.

**Session 2 :** LOAD V11 **slot04 5604 B** Entrance, avec état monstres/topologie/positions/activation et 4 caisses transformées restaurés. `MAPFLASH REUSE HIT`, `TRANSITIONLOAD RELEASE progress=100`, `ENGINESESSION READY map=1 angle=0 shapeData=0x0 mediaTexels=0x0`. `MONSTERACT ACTIVE sprite=322` à l'ouverture de la porte; projectile Malwrath logique 204, plusieurs `MONSTERATKVIS ARM/COMPLETE`, **4 `MONSTERRETAL COMMIT`** sur le log, **2 `MONSTERCOMBAT COMMIT`** sprite322 : HP 11→7 puis 7→0 ; `MONSTERDROP COMMIT` slot2, pickup, suivi d'une progression ample (mouvement, portes, objets). En fin de scène : `MONSTER3GOAL COMMIT` deux goals additionnels sprite272, `MONSTERRETAL COMMIT` sprite279, puis HUB/EXIT : deuxième `RESIDENTRESET ... released=18008 ... empty=1` et `SYSEXIT MENU-READY resident=empty`.

Éléments transversaux : **2** `ENGINESESSION READY`, **2** `MAPFLASH REUSE HIT`, **2** `TRANSITIONLOAD RELEASE`, **2** `RAMBUDGET RESERVE ... HEADROOM_OK`, **2** `RESIDENTRESET empty=1`, **2** `SYSEXIT MENU-READY`, **19** `PLAYERRES COMMIT`, **3** `DIALOG CLOSE`, **2** `CRATE COMMIT`, **2** `MONSTERCOMBAT COMMIT`, **1** `MONSTERDROP COMMIT`. Heap8 `80448` dans la première session et `81512` au minimum des échantillons de la seconde ; `largest8=61428` en gameplay, `127528/86004` après les deux sorties. Pas de panic/Guru/WDT ni de marqueur `FAILED` détecté dans le Serial.

**Limites à ne pas extrapoler :** SON explicitement désactivé (`AUDIOSWITCH SET ON->OFF` ; `LOADAUDIO-L1 PRESTART ... SOUND_OFF` à chaque session), donc aucune preuve de qualité/mixage audio. Pas de nouvelle carte, de re-stage map-flash MISS, de golden full-frame, de refus PAK, ni de test d'échec owner en conditions réelles. Le Serial ne fournit pas le SHA de son binaire.

## Incident indépendant exclu de RC7

Un autre log `platformio-device-monitor-261117-144846.log` a montré un rollback d'une **chaîne létale de plusieurs tonneaux** après animations. Cause déjà présente sur `main` (limitation explicite `EspNativeGameplayBarrelRadius_terminalDeathOwned(count)==(count==1)`), **aucune modification de cette source sur RC7**. [Issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371), confiée à un autre développeur. La capture RC7 du présent rapport **ne teste aucun baril**, ne valide ni ne corrige cette issue.

## Sortie de milestone

Après PASS : commits uniquement `ESP32/*.md`, revue que le diff code depuis `be27cabc...` est vide et **double CI du HEAD documentaire** avant fusion #369 demandée explicitement par l'utilisateur. Après merge, relire le vrai `main` et son SHA. Pour RC8 : regrouper des frontières cohérentes par propriétaire / effet / preuve, pas un flash par wrapper ; garder `EspMapRuntime_getMapSprite` et les getters de topologie publics pour un audit dédié si trop transversal.



---

<a id="record-5b71aee26c7a9fd6"></a>

**Retained source:** `ESP32/MILESTONE_PR373_ARCH_RC9_SESSION_COORDINATOR_CYD_PASS.md:1`

# ARCH-RC9 — session coordinator sans linker interposition : PASS CYD borné

**18 novembre 2026 — [PR #373](https://github.com/Kharn27/DoomRPG-RE/pull/373)**. Branche `agent/esp32-arch-rc9-session-coordinator` ; base réelle GitHub `main=fd3917ef496061110dc965753a0f4379d7490a52` après fusion RC8. HEAD code `4172b2db1a0767314711c8f5d76a85be35c82574`, attribué au test par le contexte PR et le test utilisateur ; le log série ne transmet pas de SHA ni de nom d'environnement PlatformIO.

## Frontière architecturale

Deux interpositions d'une même famille retirées de `ESP32/platformio.ini` :
- `-Wl,--wrap=EspNativeGameplaySession_service`
- `-Wl,--wrap=EspNativeGameplaySession_reset`

Les corps de l'ancien wrapper externe dans `esp_native_gameplay_gib_fx.c` sont renommés `EspNativeGameplaySessionCoordinator_service/reset` sans modifier leur ordre d'appels ; seul ce coordinateur compose la chaîne publique. `main.cpp` conserve `EspNativeGameplaySession_canService()` avant l'appel direct au service. Les resets SAVE/LOAD, EXIT, changement de map, START et route death utilisent directement le coordinateur (cinq callsites de reset). La leaf `esp_native_gameplay_player_resources.c` appelle directement `EspNativeGameplaySession_service/reset` raw sans `__real_`, et conserve la composition PlayerResources/ActionEngine/MonsterTurn héritée de RC8. Les deux fonctions `__wrap_EspNativeGameplaySession_*` historiques de `esp_native_gameplay_pickup.c`, devenues dormantes, sont supprimées ; les fonctions pickup encore vivantes restent en place. Aucun nouvel ownership de mémoire, aucune mutation de gameplay, RNG, audio, moteur 3D ou barils introduite.

## Vérification hôte / CI code

- Le test `native_monster_turn_resource_chain_host.py` compile toujours trois **corps C réels** : 5 scénarios et 12 mutants de composition rejetés.
- L'audit `native_session_coordinator_boundary_host.py` scanne **178 modules C/C++** réellement présents ; contrôle un service main, les resets composés, les deux rôles leaf raw et 16/16 mutants (bypass, omission, doublon, récursion, retour de `--wrap`).
- Les oracles SDL-F10/F18/F27 et la chaîne audio adaptent leurs attentes sans changer les comportements historiques. Les quatre vrais ELFs Xtensa affichent **34/34/34** déclarations/liens/calls directs en normal, inverted, trace et **37/37/37** bringup ; trois autres wraps de logging toolchain hors périmètre.
- HEAD code `4172b2db1a0767314711c8f5d76a85be35c82574` : [CI push #44189183108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189183108) **SUCCESS** et [CI PR #44189192223](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189192223) **SUCCESS**.

## Test matériel — log exact

`platformio-device-monitor-261118-115143.log` : **1 933 lignes, 259 225 octets, SHA256 `ab91cf37b5df2ebb3f7221c6265d82e27969524ea53831214626fe58e2fd0f98`**. ESP32-D0WD-V3 rev3, 2 cœurs à 240MHz, flash 4 194 304B, **0 PSRAM**. Framebuffer logique 160×120 RGB565 (**38 400B**), présentation 320×240 x2. Profil LCD observé `inversion=off` ; on ne peut pas en déduire quel environnement a été flashé.

**Session 1 : START neuf / Entrance.** INTRO puis chargement complet ; flash map `REUSE HIT`. Caisses sprite127 et sprite56 transformées en armures, consommables, munitions, arme Fire Ext, dialogue scripts 8/26 avec reprise 19/11, ouverture et fermeture de porte, mouvements axial/strafe/rotations, HUB inventory/system et sortie sans sauvegarde. Turns `MONSTERTURN ORDERED-DISPATCH` avec `activeCount=0`, pas d'ennemi activé sur ce parcours. `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY`.

**Session 2 : LOAD V11 slot04 / Entrance.** Sauvegarde spatiale **5604B**, chaîne runtime restaurée, `MAPFLASH REUSE HIT`. Malwrath sprite322 activé derrière porte : deux ripostes `MONSTERRETAL COMMIT` non létales (HP joueur 34→25→17). Deux attaques directes joueur `MONSTERCOMBAT COMMIT` sur le même Malwrath : PV monstre **11→7→0** (mort et drop). Ordonnanceur à `activeCount=14`, attaques et animations séquencées ; portes et déplacements ensuite. HUB→SYSTEM→EXIT ; retour au menu sans checkpoint écrit. Pas de mort du joueur et donc **pas de retry death-menu** dans cette capture.

**Contrats communs :** deux `ENGINESESSION READY`, deux `TRANSITIONLOAD RELEASE progress=100`, deux `RAMBUDGET HEADROOM_OK`, deux `RESIDENTRESET released=18008 empty=1` et deux `SYSEXIT MENU-READY resident=empty`. `shapeData=0x0` et `mediaTexels=0x0` tout au long des témoins. Heap8 pendant jeu: `ALIVE` 59120–60264B en session 1 et 59772B en session 2, largest8 **45044B** ; ces échantillons ne sont pas une mesure d'un minimum absolu. Musique `M_STALKS.wav` 2 sessions, fins à **0 underrun, 0 recovery, 0 gap ISR >90µs**, maximum observé lecture SD 4231µs puis 4177µs. SFX stream **13 START, 13 END**, aucun `SFXGEN DROP` dans le log ; **21** traces `AUDIOINTENT OVERFLOW drop=oldest`, qui désignent l'éviction de messages d'intention, pas une observation perceptive de SFX manquants. Aucun Guru, abort, WDT, panic ou FAILED observé. Le retour MENU comporte `RESIDENTRESET empty=1` avant la relance musicale menu.

## Verdict et limites

**PASS CYD borné ARCH-RC9** pour START, LOAD, service actif, interruptions dialogues/portes/combat, reset EXIT et reprise de menu, cohérent avec la suppression de deux wrappers. Non validés : retry après mort (même si callsite et mutant hôte sont vérifiés), transition CHANGEMAP réelle, flash MISS, rendu golden, comparaison physique normal/inverted, rollback fautif forcé ou expérience audio subjective. Barils/issue [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) explicitement exclus.

Tous les commits réalisés **après ce test matériel** pour RC9 sont exclusivement documentaires. Le SHA testé reste celui du code ; toute validation CI documentaire doit être faite sur le HEAD documentaire avant merge. Aucune affirmation de test sur un firmware recompilé après ce HEAD documentaire.



---

<a id="record-d2ee4157d8d14945"></a>

**Retained source:** `ESP32/MILESTONE_PR379_ARCH_RC11_AMBIENT_COMPOSE_CYD_BROAD_PASS.md:1`

# ARCH-RC11 — retrait AMBIENT/COMPOSE des GNU `--wrap` : CI PASS + campagne CYD étendue PASS (frontière bornée)

**18 novembre 2026 — PR [#379](https://github.com/Kharn27/DoomRPG-RE/pull/379)**. Branche `agent/esp32-arch-rc11-ambient-compose-scope` basée sur le vrai `main` vérifié après merge RC10 : `ab79f2ece50ab297f49718a459e4744ee1c59768`. **HEAD de code testé par contexte : `faf79e68b13dda0742b79aa7037dde8ddea01881`.** Le journal Serial **n'intègre aucun SHA firmware ni identifiant exact PlatformIO**, donc cette association ne prouve pas de manière cryptographique quel ELF a été flashé.

## Frontière du code

- Supprimé des flags de linker `--wrap=EspNativeGameplayFrame_renderAmbient` et `--wrap=EspNativeGameplayFrame_composeTurn`. Inventaires firmware passant de **32→30** (normal, inverted, trace), et **35→33** (bringup), **sans changer** les interpositions `renderTurn`, `EspMapRuntime_getLine`, `EspMapLineState_view`.
- `esp_native_resident_gameplay.c` redirige l'appel unique de fond ambiant vers `EspNativeDynamicLineRender_renderAmbient` ; `esp_native_gameplay_event_chain.c` redirige l'unique capture WAIT script `composeTurn` vers `EspNativeDynamicLineRender_composeTurn`. Dans les deux cas `beginDynamicPreview → leaf canonique inchangée → endDynamicPreview`, sans mutation gameplay ni publication illégale. État/texture de porte ouvert et protection non-réentrante restent la responsabilité du propriétaire de lignes dynamiques.
- Le renderer cardinal, `shapeData` et `mediaTexels`, PAK, framebuffer 160×120, allocations, RNG, animation de portes, MONSTER et audio demeurent hors modification fonctionnelle.

**Double CI SUCCESS sur le code ci-dessus** : [push #44335784126](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335784126) et [pull_request #44335793288](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335793288), SHA identique. **178** véritables unités C/C++ inspectées, vrai code C de begin/end/ambient/compose compilé et exécuté, **14 mutants adversariaux** rejetés, oracles historiques F18/F24/F27/F28 sur blobs Git originaux exacts ; vrai test `paid_interaction_host.c` de WAIT + automap + présentation et test ambiant adaptés aux API explicites. **Quatre vrais ELF** : `esp32-cyd=30/30/30`, `esp-cyd-inverted=30/30/30`, `esp32-cyd-trace=30/30/30`, `esp32-cyd-bringup=33/33/33` (déclarés/liés/witness d'appel direct) ; 3 symboles toolchain logging séparés.

## Capture du vrai CYD

`platformio-device-monitor-261118-171645.log` : **3418 lignes, 449042 octets**, SHA256 **`4e53f3dc67d1e2d92842443af6c542892666e5b13337e76ba478ed01441c16cc`**. `ESP32-D0WD-V3` rev3, dual-core 240 MHz, flash 4194304 octets, **PSRAM=0**, ILI9341 320×240, framebuffer RGB565 logique 160×120 = 38400 B, inversion d'écran `off`. Une session NEW GAME Entrance depuis boot, puis HUB→EXIT→MENU_MAIN, ensuite LOAD V11 sauvegarde slot04 (5604 B, map1, positions/monster/automap topologie restaurés) puis deuxième HUB→EXIT→MENU_MAIN.

### Couverture matérielle vérifiée

| Famille | Observations du Serial |
|---|---|
| Frames de preview | **122 × `VIEWANIM END`**, **178 × `VIEWANIM FRAME`** : 39 ROTATE (78 frames), 66 MOVE axial (66), 17 STRAFE (34). **Toutes** `rendered=yes presented=1 gameplayStable=yes` ; `logicalCommit=once` et aucun `VIEWANIM FALLBACK` |
| Portes | **14 × `DOORANIM ARM`**, **14 × `COMPLETE transitions=1 frames=4 state=stable transaction=committed`** sur lines 275 (4), 352 (2), 113 (4), 102 (4) ; **7 × HOLD → RELEASE → POST-MONSTER-COMPLETE** avant fermeture visible, fermeture logique appliquée au bon moment. Aucun `DOORANIM GEOMETRY-FAULT` ni `DYNAMICLINES PREVIEW-DEFER` |
| Dialogues et scripts | **10 × DIALOG OPEN / 10 × CLOSE** dont opcode 8 et 26 puis resume opcode 19 ; `DIALOGCHAIN RESUME`, aucune erreur de reprise |
| Combat / assets | **6 × MONSTERCOMBAT COMMIT**, **5 × MONSTERRETAL COMMIT**, trois `MONSTERCOMBAT DEATH-SETTLE` observés, mouvements multiples `MONSTER3GOAL`, portes, crates, pickup, armes, SFX, HUD et HUB fonctionnels dans les logs |
| Chargement/teardown | **2 × ENGINESESSION READY**, **2 × TRANSITIONLOAD RELEASE progress=100**, **2 × RAMBUDGET RESERVE ... HEADROOM_OK** ; **2 × RESIDENTRESET released=18008 empty=1** (lignes 1734, 3385), **2 × SYSEXIT MENU-READY session=off resident=empty saveWrite=no** (1761, 3416) |
| Mémoire et stabilité | `shapeData=0x0 mediaTexels=0x0` à l'entrée et aux frontières ; `heap8` gameplay ≈ **56252–60264 B** aux ALIVE (largest8=45044), aucun Guru/panic/WDT/brownout identifié, pas de backlog de session après EXIT |

**Limite de preuve directe RC11** : 0 × `[AMBIENT] FAIL` ; 0 × `[AMBIENT] FRAME`, mais le succès utilise **`DRPG_LOGD`** supprimé au niveau de logs de ce firmware, donc absence de `FRAME` n'établit ni absence ni présence d'appels AMBIENT. 0 × `[SCRIPTWAIT] ARM/PRESENT` : **la branche WAIT et donc COMPOSE ne sont pas observées exécutées sur ce CYD**. Elles sont exercées dans le **test hôte de vraies fonctions C** et le test d'intégration réel WAIT. Le PASS matériel doit rester explicitement **non-régression étendue / aucun défaut de scope observé**, pas un PASS exhaustif du chemin WAIT hardware, ni un golden framebuffer. L'évolution de ses paths justifierait un test CYD ciblé à l'avenir s'ils deviennent accessibles.

## Anomalies hors scope : signalées avant fusion, sans correctif RC11

1. **[AUDIO #382](https://github.com/Kharn27/DoomRPG-RE/issues/382)** créée AVANT fusion : la **première session M_STALKS** termine à **0 underrun / 0 recovery** (ligne 1738) ; la **deuxième session LOAD V11** affiche à la fin **852 underruns / 1 recovery / maxSilentFrames 852 / maxPublishGap 594ms / gapsOver500ms=3** (ligne 3393), soit ~38,6ms d'échantillons perdus à 22050 Hz ; aucune lecture SD >20ms. Pendant le combat LOAD, **deux `SFXGEN DROP reader-caught-up`** (lignes 2273, 2274) : id5046 `mixed=11258/11466` et id5099 `mixed=10896/19404`; un `STREAM-FALLBACK loss=no` ligne 2266. Aucun lien de causalité audio/mutation RC11 prouvé.
2. **[AUDIO FIFO #377](https://github.com/Kharn27/DoomRPG-RE/issues/377)** existante et mise à jour AVANT fusion : **55 × `AUDIOINTENT OVERFLOW drop=oldest cap16`** dans cette capture (**2 NEW GAME, 53 LOAD V11**). Un FIFO overflow n'est pas à lui seul la preuve d'un dropout SFX ; les sorties de producteurs sont traitées dans #382.
3. [Tonneaux létaux #371](https://github.com/Kharn27/DoomRPG-RE/issues/371) déjà suivis, pas attribués à RC11 et non retouchés.

**Verdict matériel : PASS de non-régression étendue** et frontières RC11 conservées sur deux sessions CYD, sous la limite explicite de capture directe AMBIENT/WAIT ; double CI de l'implémentation et des deux callsites complets. **Aucun bug RC11 de rendu/portée observé.** Après ce PASS, seules des modifications **documentaires** à cette PR sont acceptées avant fusion. Vérifier que les pipelines CI sur HEAD docs restent SUCCESS.



---

<a id="record-ad6596c9ca650b93"></a>

**Retained source:** `ESP32/MILESTONE_PR385_ARCH_RC13_ACTION_PIPELINE_CYD_PASS.md:1`

# ARCH-RC13 — quatre wrappers SELECT/service/reset retirés : double CI SUCCESS et CYD PASS borné

**18 novembre 2026 — [PR #385](https://github.com/Kharn27/DoomRPG-RE/pull/385)**, branche `agent/esp32-arch-rc13-action-pipeline`, créée depuis le vrai `main=82c566488eb35edef6ee1339d29641ac4a920c46` (après la fusion d'ARCH-RC12 #383). HEAD **du code validé**, connu par contexte de l'envoi utilisateur : `7054abb33b0d3b2a0dcd173d0d3e0d507f785050`. **Le Serial n'embarque ni SHA Git du binaire flashé ni environnement PIO** : ne pas présenter l'association au code de la PR comme une attestation embarquée.

## Frontières et invariant d'exécution

- **4 GNU ld `--wrap` retirés ensemble** : `EspNativeGameplayAction_executeSelect`, `EspNativeGameplayActionEngine_executeSelect`, `EspNativeGameplayActionEngine_service`, `EspNativeGameplayActionEngine_reset`.
- **SELECT explicite** : `EspNativeResidentGameplay` → `EspNativeGameplayTransition_executeSelect` → `EspNativeGameplayMonsterCombat_executeSelect` → `EspNativeGameplayActionEngine_executeSelect` → `EspNativeGameplayAction_executeSelect` brut. Les événements et les transitions ont la priorité ; le fallback tracing entités/monstres garde l'ordre de décision. Aucun changement des calculs de dégâts, munitions ou mutations de monde.
- **Service explicite** : `PlayerResources_sessionService` → `MonsterCombat_actionService` → `HubActionGate_service` → `MonsterState_actionService` (admission zéro-ennemi sans allocation ou ensure) → `ActionEngine_service` brut ; puis combat en attente/redraw, avec les sorties anticipées originales. **Reset** : `MonsterCombat_actionReset` → `MonsterCombat_reset` → `MonsterState_actionReset` → `MonsterState_reset` → `ActionEngine_reset` brut. Les appelants session/menu sont dirigés vers cette composition explicite.
- Wraps `renderTurn/getLine/view` et autres frontières audio/PAK conservés. `shapeData == NULL`, `mediaTexels == NULL`, aucun ZIP runtime, aucune PSRAM, pas de grosse allocation map-wide réintroduite.

## Preuves CI exactes du HEAD de code

Double GitHub Actions **SUCCESS** au même HEAD `7054abb33b0d3b2a0dcd173d0d3e0d507f785050` :
- [push #44402023502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402023502)
- [pull_request #44402033326](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402033326)

Les 178+ TU de production C/C++ sont scannées pour l'absence de flags/alias réintroduits et le propriétaire exclusif des callsites. `native_action_owner_chain_host.py` compile et exécute **les vrais corps C** des deux couches MonsterCombat/MonsterState service/reset (admission HUB, fast path zéro-ennemi, ensure, refus ActionEngine, pending, présentation, ordre des trois resets), avec **11 mutants sémantiques rejetés**. Les anciennes empreintes Git SDL-F18/F25/F26/F27 restent immuables par des inverses strictes dans les oracles seulement, ainsi que les autres régressions.

Quatre **vrais ELF Xtensa** (déclarés / liés / témoins d'appels directs) : `esp32-cyd=23/23/23`, `esp-cyd-inverted=23/23/23`, `esp32-cyd-trace=23/23/23`, `esp32-cyd-bringup=26/26/26`. Bilan **27 → 23** production/inverted/trace et **30 → 26** bringup. Les trois wraps de logging toolchain ne sont pas des wrappers Doom RPG.

## Capture CYD réelle — PASS matériel borné

Fichier transmis **`platformio-device-monitor-261118-224036.log`** : **2333 lignes**, **311897 octets**, SHA256 **`e13fbe25bbf477166298a137853e097207ffdc6131f2a1e56dca7827f0dd16b4`**. Matériel : ESP32-D0WD-V3 / 240 MHz / 4 MiB flash / **0 PSRAM**, framebuffer partagé 160×120 RGB565. Preuve de fonctionnement sur vrai matériel, pas une simulation hôte.

**Scénario complet observé :** démarrage depuis MENU_MAIN → NEW GAME Entrance (`/intro.bsp`, CRC `623f34e4`, arène immuable 14095 B, 30 ennemis) → déplacements, rotations, deux caisses, dialogues, pickups, portes et fermetures différées → HUB/System/EXIT sans save → MENU_MAIN → LOAD V11 `/DoomRPG-ESP32-slot04.sav` (5604 B, carte 1, `backupRecovery=no`) → reprise du monde avec 30 monstres restaurés, porte, activation/animation du monstre 322, trois coups du joueur et trois ripostes, mort + drop + poursuite de la progression, porte secrète → HUB/System/EXIT → MENU_MAIN actif longtemps sans reboot.

**Témoins SELECT/event-first :**
- `ACTIONENGINE TRACE` sur les caisses `seq=3` et `22`, suivi de `ACTION SELECT status=NO_EVENT` et de **deux `CRATE COMMIT`** (BREAK_REMOVE puis TRANSFORM), sans rupture de la chaîne native ; `seq=33` : `NO_ELIGIBLE` sur ligne, retour à `NOTHING_TO_USE` avec `worldMutation=no`.
- **14 `[ACTION] SELECT`**, dont des portes réellement commitées, des scripts de dialogue et des cas NO_EVENT/NO_ELIGIBLE.
- **5 `[DIALOG] OPEN` scriptés** (opcode 8 en SELECT, opcode 26 sur MOVE), **1 OPEN-STANDALONE**, **6 CLOSE**, **4 DIALOGCHAIN RESUME** (opcode19), **1 BACK `mode=back-cancel`** avec `stateMutation=no`. L'événement 60 a une reprise à 3 commandes avec `show=1 state=2 removed=1 topologySnapshot=2408B`, puis un BACK cancel sur sa nouvelle branche.
- **6 `DOORANIM COMPLETE`**, **3 HOLD/RELEASE différés**, dont `collision=closed-now` avant restauration de l'animation, et **2 SNAP** pour des lignes non regular. Les `MONSTERTURN DOOR-REQUEST` restent déclenchées après commit. `61 VIEWANIM END`, `85 VIEWANIM FRAME`.
- LOAD : `MONSTERSTATE STAGE-RESTORE` puis `RESTORE rngCalls=0`; `MONSTERCOMBAT RESUME-DEAD normalized=13`; `MONSTERACTIVESEQ COMPLETE` **27** occurrences, y compris 3 livraisons avec une seule attaque en vol.
- Combat : `MONSTERCOMBAT` sprite 322 HP `11→7→3→0`, ammo `16→15→14→13`, `death4→corpse2`, `xp=6-applied` et `MONSTERDROP COMMIT visible=1` ; **3 `MONSTERRETAL COMMIT`**, après `WAIT` animation, dont HP joueur `34→28→19→13` dans la capture. Aucun indice d'un commit spéculatif pendant WAIT.
- HUB : `HUBACTIONGATE PAUSE` observé deux fois et `RESUME` à la reprise de session ; `worldDispatch=blocked`, `turnAdvance=no` pour les sélections des pages System.
- **2 × `RESIDENTRESET ... after=0/0/0/0/0/0/0 empty=1`** (18008 B libérés chacun), suivis de **2 × `SYSEXIT MENU-READY session=off resident=empty saveWrite=no checkpoint=unchanged`** ; deux chargements **`RAMBUDGET HEADROOM_OK`**, `shapeData=0x0 mediaTexels=0x0`, aucun panic/WDT/fatal/transaction cassée observé. Le Serial se termine au menu avec `[ALIVE] uptime=204617ms heap8=126600 largest8=86004`.
- Musique : `ENTRANCEMUSIC STREAM` avec `underflows=0 recoveries=0`, et `FINAL underruns=0` dans les deux sessions, **aucun `SFXGEN DROP`**. Ne pas confondre ce constat transport avec une preuve de continuité perceptuelle.

## Anomalie hors scope conservée

**30 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`**, **uniquement après LOAD V11**, dont deux au second EXIT (lignes 2287 et 2289). C'est **déjà le sujet de l'[issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377)**, enrichie par cette capture. Il s'agit d'évictions d'intentions dans la FIFO : pas de preuve de son audiblement perdu ; musique 0 underrun/recovery et aucun `SFXGEN DROP`. Aucun changement audio dans RC13 ni nouvelle issue redondante. Problèmes des tonneaux #371 et audio #382 restent parallèles, aucune causalité RC13 démontrée.

## Limites et clôture

**PASS matériel borné**, pas une couverture exhaustive du jeu. La sélection réelle `SAVEGAME→CHANGEMAP` avec `WAIT_STATS`, la voie zéro ennemi du HUB, les erreurs injectées et toutes les formes de rollback ne sont pas exercées dans cette capture ; elles restent strictement gardées par le code et les tests hôte. **Aucun contrôle visuel pixel à pixel contre la version desktop**, ni preuve acoustique subjective. Les décisions de l'architecture native reposent sur les vrais logs de cette campagne.

Post-PASS : ajouter ce rapport + références dans `PORTING_STATUS.md` et `DOCUMENTATION.md` **en commits docs-only** ; vérifier le diff à partir du SHA du code déjà validé, obtenir une nouvelle double CI **SUCCESS**, puis laisser la PR **ouverte** pour fusion explicite par l'utilisateur (ne jamais merger `main` sans autorisation).



---

<a id="record-a0108288c4c4d0e1"></a>

**Retained source:** `ESP32/MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md:1`

# ARCH-RC16 — transactions de mouvement : PASS matériel CYD borné

**PR #389**, 19 novembre 2026. Base initiale `71b912ffd98e3a11d9dd31a59153a1648e35be77`, base réintégrée avant test `73520c22afa0e849807cd75de3540d9a5f826d45`. Code validé par double CI `66702c1751fd0922c3a372adf5223610b3b64374` ; le Serial ne contient pas le SHA binaire ou l'environnement PIO, donc couplage au commit par contexte utilisateur.

## Frontière

Deux GNU `--wrap` retirés : `EspNativeGameplayDispatch_commitMove` et `EspNativeGameplayDispatch_rollbackMove`. Façades publiques dans `esp_native_gameplay_move_events.c` composant le préflight EXIT/ENTER, les effets, les feuilles position `commitMoveBase/rollbackMoveBase`, le rollback et les leases de dialogue/message. La mutation de position reste dans le dispatcher ; `EspPlayerView_commitPreparedMove` n'a pas été retiré (overlay ramassages). Aucune nouvelle allocation/map-wide, audio, RNG, ZIP runtime, renderer ou sauvegarde.

**Inventaire** : 16→14 wraps production/inverted/trace et 19→17 bringup. **Quatre ELF SUCCESS**, oracle 4 vraies fonctions C + 15 mutants adversariaux rejetés, anciens oracles SHA inchangés. **CI code push** [#44437515671](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437515671) **SUCCESS** ; **CI code PR** [#44437523419](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437523419) **SUCCESS**.

## Hardware physique

`platformio-device-monitor-261119-123629.log` : **3 701 lignes, 479 904 octets, SHA256 `a5d3e545f0bf33565d55dd94e25f6526eddda959a94b101e5ff3be6b1e8beaf1`**. ESP32-D0WD-V3 240 MHz, 4MB flash, PSRAM 0, framebuffer 160×120 RGB565 38400B, PAK natif.

NEW GAME Entrance → déplacements/portes/dialogues/ramassages → HUB System EXIT → LOAD V11 slot04 (5604B) → gameplay/combats → décès joueur réel → MAIN/menu. **83/83 MOVE committés** (FORWARD, BACK, STRAFE), 107 VIEWANIM END, 11 MOVEEVENT COMMIT dont 1 entrée dans un dialogue EV_DIALOGNOBACK opcode26 avec WORLD-READY, 14 DOORANIM ARM/COMPLETE, 7 HOLD/RELEASE/POST-MONSTER-COMPLETE, 26 PLAYERRES COMMIT, 10 DIALOG CLOSE, 2 HEADROOM_OK, 2 RESIDENTRESET empty=1 et 2 SYSEXIT MENU-READY resident=empty. `shapeData=0x0 mediaTexels=0x0`. Aucun panic, WDT, FAILED ou crash dans la capture. La mort combattue n'est pas une anomalie.

**Limites** : aucun rollback forcé/fautif injecté sur hardware (mutants validés host seulement), pas de CHANGEMAP ni d'inverted, ni nouvelle écriture SAVE. PASS de non-régression borné, pas preuve exhaustive.

**Audio hors périmètre :** 99 `[AUDIOINTENT] OVERFLOW` observés dans ce log RC16. L'issue [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377) préexistait ; PR audio #390 a ensuite été fusionnée sur main. Ce log antérieur ne valide ni n'invalide #390 ; ne pas prétendre absence de perte audible. Les autres questions audio/affichage restent dans leurs chantiers séparés.

Après test, cette mise à jour de rapport et d'index est **docs-only**, en attendant la double CI documentaire puis la fusion explicitement autorisée.



---

<a id="record-1277f61ce22bd2d3"></a>

**Retained source:** `ESP32/MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md:1`

# ARCH-RC19 — getLine/view directs, test matériel CYD borné (19 novembre 2026)

## Portée et provenance

- [PR #398](https://github.com/Kharn27/DoomRPG-RE/pull/398), branche `agent/esp32-arch-rc19-dynamic-line-reads`, base initiale `fedc80b3e66814f5d21c09008da781fbf6341f65`.
- HEAD firmware/code livré au testeur avant correctif du harnais host : `39ef6bc4b592a4ac5d14f504e120d868d377c269` (attribution par conversation, **le Serial ne contient ni SHA Git ni environnement PlatformIO**).
- Le retrait groupé de `--wrap=EspMapRuntime_getLine` et `--wrap=EspMapLineState_view` réduit le budget GNU **10→8** production et **13→11** bringup. `EspMapRuntime_getLineBase` lit la donnée BSP immuable ; `EspMapLineState_viewBase` rend l'overlay canonique ; les deux APIs publiques préservent l'adaptation dynamique seulement dans le scope rendu. **`--wrap=EspNativeGameplayFrame_renderTurn` est conservé** pour la transaction porte/frame.
- Host RC19 : compilation de six vrais corps C et douze mutants, avec oracles historiques inchangés. Le premier CI de cette PR a échoué sur un **harnais indépendant devenu périmé**, `paid_interaction_host.c`, qui définissait les noms publics et appelait toujours `__wrap_EspMapRuntime_getLine`/`__wrap_EspMapLineState_view` ; correctifs hors firmware dans le harnais + workflow (`3bafd105f8817c17bcb7e4e5ad6781b7d230e494`, `5347e93a2cbb96623772a47ae41673e2ee5d124b`). Ne pas présenter cet ancien run en échec comme un PASS. La validation finale dépend d'un nouveau double CI vert sur HEAD intégré.

## Capture hardware fournie par le testeur

`platformio-device-monitor-261119-230528.log` : **1 994 lignes, 265 803 octets**, SHA256 **`6bd26164941420518d1a3d63fa84dc912d07f5c457a8eaac7aafffad30d1aa82`**. Vrai `ESP32-D0WD-V3`, **4 Mo flash / 0 PSRAM**, framebuffer logique 160×120/38 400 B.

Scénarios directement observés :

1. BOOT → menu → **NEW GAME → INTRO → Entrance** ; `MAPRT READY` arena=14 095 B, carte = 223 nodes / 480 lines / 344 sprites / 93 events ; session native, caisses, pickups, dialogues SELECT 8 et MOVE 26, déplacement/rotation/strafe, HUB System EXIT.
2. **LOAD V11 slot04, 5 604 B**, restauration exacte du world overlay, monstres, topologie, positions, activation ; nouvelle session et gameplay incluant combats, déplacements, portes, HUB System EXIT.
3. **44 `VIEWANIM END`**, 4 `DOORANIM ARM` / **4 `COMPLETE`** (lignes 275 et 113, ouvertes et fermées), **2 HOLD→RELEASE→POST-MONSTER-COMPLETE**, 2 `DOORSFX OPEN-START` 5063 / 2 `CLOSE-START` 5064, **3 DIALOG CLOSE**, **23 MONSTERACTIVESEQ COMPLETE**, 3 MONSTERRETAL COMMIT.
4. Deux fois `HEADROOM_OK`, marges `heap8` annoncées **24 464 B** puis **23 204 B** et `largest8` demandé 16 384 B. **2 `RESIDENTRESET empty=1 released=18008`**, **2 `SYSEXIT MENU-READY resident=empty`**.
5. **5 audits AudioIntent** : `queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 pending=0`. Les cinq `ENTRANCEMUSIC FINAL` ont `underruns=0 recoveries=0 maxSilentFrames=0` ; **une mesure `gapsOver90us=1`** sur la deuxième fin M_STALKS, donc ne pas déclarer « aucun gap >90µs ». Aucune ligne `SFXGEN DROP`.
6. `shapeData=0x0 mediaTexels=0x0` aux frontières résidentes, aucun `VIEWANIM FALLBACK`, `DOORANIM FAILED`, `Guru Meditation`, panic, Backtrace ou WDT observé.

## Verdict et limites

**PASS matériel RC19 borné aux scénarios ci-dessus**, compatible avec le contrat de lecture dynamique et la persistance SD/flash. Cela ne prouve pas isolément le diff binaire, une campagne exhaustive, l'injection de faute dans les getters, les cas `WAIT_STATS`/CHANGEMAP, toutes les variantes EV_UNLOCK, ni le fonctionnement du panneau inversé. La preuve stricte des branches scope-only, raw immuable, fail-closed et mutants relève des tests host/CI. **Aucun nouveau firmware flashé après les corrections host-only.**

**Conditions de fusion** : harnais corrigé, nouveau double CI SUCCESS, main GitHub réévalué avant merge ; ensuite créer RC20 depuis le SHA exact du nouveau main.



---

<a id="record-210f7171af860107"></a>

**Retained source:** `ESP32/archive/PR219_DESKTOP_RETIREMENT_MILESTONES.md:1`

# PR #219 — journal historique des lots A→D (18 octobre 2026)

> Archive des preuves de chaque frontière et de leurs anciens statuts intermédiaires.
> Des remarques comme « prochain Game_init » ou « exports=6 » décrivent **leur
> état à ce moment-là**, pas l'état final. Pour l'état courant, voir
> [PORTING_STATUS](../PORTING_STATUS.md) et le [guide d'usage](../README.md).
> Le dernier lot E, postérieur aux preuves ci-dessous, est récapitulé
> dans PORTING_STATUS avec son témoin matériel.

## PR #219 — générateur C desktop retiré, SDL packed et parité préservés (18 octobre 2026)

### Quatrième frontière : blitter glyphes Canvas privé — PASS CYD (18 octobre 2026)

**Branche et PR conservées** :
`agent/esp32-retire-generated-doomrpg-oracle`,
[PR #219](https://github.com/Kharn27/DoomRPG-RE/pull/219)
ouverte en draft ; pas de merge dans `main`.
**SHA code du lot D testé sur la branche** :
`461d5d917a630b96cd08b34bf28713c65fd60d8f`.
[CI SUCCESS #39161846989](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39161846989)
(55 étapes, hôte + normal/bringup/trace, compiledb/ELF).

- `DoomCanvas_drawImageSpecial` n'a plus d'export ABI externe.
  Il est devenu `static EspDoomCanvas_drawImageSpecial` dans
  `esp_legacy_doomcanvas_bridge.c`, appelé exclusivement depuis
  `DoomCanvas_drawString1`. **Le corps entier de dessin/clipping/
  tiling est inchangé** et verrouillé par le test hôte
  `doomcanvas_private_blitter_host.py`
  (FNV-1a du corps `4c4a9a93`).
- **Cinq exports Canvas restent compilés** :
  `DoomCanvas_init/free/drawString1/setState/startup`.
  Les audits ELF des trois profils interdisent
  `DoomCanvas_drawImageSpecial` et les 21 TU desktop
  continuent d'être exclues.
- Mesures CI : normal RAM statique **49 488 B**, Flash
  **820 945 B** (−216 B par rapport au lot C) ; bringup
  **49 640 / 841 573 B**, trace **49 536 / 837 569 B**.
  Le build local de l'utilisateur donne
  **49 488 B RAM / 820 961 B Flash** ; écart de Flash **+16 B**
  par rapport à CI, non expliqué par la trace.
  Le firmware binaire installé représente **821 328 B**
  sur flash, ce qui ne correspond pas directement à la jauge
  PlatformIO des sections utilisées : ne pas confondre les métriques.

**PASS hardware ciblé sur le CYD normal, logs transmis par l'utilisateur :**

1. Upload `platformio ... -e esp32-cyd` réussi (hash flash vérifié),
   ESP32-D0WD-V3 240 MHz sans PSRAM, SD/PAK 241 ressources,
   configuration native restaurée à luminosité **75 %** ;
   `Engine structs: Render=1532 Game=0 Canvas=44 Total=2336`.
   `[CORE] Game used=0` et `bridge=absent exports=0`.
   L'init Canvas affiche encore `exports=6` :
   **diagnostic obsolète uniquement**, pas un sixième export
   ELF (audit CI : cinq).
2. `[MAINOPAQUE] DASHBOARD` FNV **`0f2c9fc3`**
   et `heap8=154908`, `largest8=110580` durant six
   `[ALIVE]` initiaux. Menu `Help/About` :
   83 lignes parsées, pages 0→8→16→8, fonds/panneaux
   `5f22cf6b`, `d0788359`, `9213df95`, puis
   BACK redessine exactement le menu FNV `0f2c9fc3`.
   Les textes sont exercés via le blitter interne.
3. `Options` : FNV **`0acffb35`**, cards Back/Video
   actives, Input/Sound explicitement différées, BACK
   retourne FNV `0f2c9fc3`, état et heap inchangés.
   Pas d'ouverture du sous-menu luminosité dans cet extrait.
4. `START` : nettoyage natif `154908→163348`, intro
   packed 4 images, première frame FNV **`ade0195d`** ;
   sept taps, `FINAL-TEXT-PRESENTED` et
   `FINAL-CONTINUE`, `[INTRODISP] READY`
   `heap8=129292→163348` (**34 056 B libérés**).
5. `/intro.bsp` CRC `623f34e4`, arena 14 095 B
   FNV `c3882516`, `[ENGINESESSION] FRESH-VISIBLE`,
   `[RESIDENTGAMEPLAY] READY`. Deux `[ALIVE]`
   consécutifs à **heap8=113816**, **largest8=86004** ;
   `shapeData=0x0 mediaTexels=0x0`.
   Aucune erreur/crash mémoire visible, mais cet extrait
   **ne contient ni LOAD, ni combat** sur le lot D.

**Dette repérée par ce test** : warning compilateur
`DoomCanvas_drawString1(char*)` appelé avec littéral
`"Loading..."` `const char*` ; la correction de
const-qualification et la chaîne de diagnostic
`[DOOMCANVASBRIDGE] INIT exports=6` doivent appartenir à
un **commit distinct**. Ne pas modifier rétroactivement
le lot D testé, ni lui attribuer un résultat hardware
d'un changement de code futur.

**Conclusion** : lot D **PASS CYD ciblé** sur les glyphes et
menus exercés, intro/Entrance et stabilité heap. Les invariants
mémoire restent tenus. Aucun SHA n'est imprimé dans le
runtime : l'empreinte flashée n'est pas indépendante du
workflow rapporté. Branche et PR restent ouvertes,
sans merge.

---

### Troisième frontière : retrait du dernier Game_init / Game_t alloué — PASS CYD (18 octobre 2026)

**Branche et PR inchangées** : `agent/esp32-retire-generated-doomrpg-oracle`,
[PR #219](https://github.com/Kharn27/DoomRPG-RE/pull/219) en cours, **aucun merge dans main**.
**Dernier SHA de code testé en CI** :
`33835b6dadef03aafe10bdb7874459c287cfeb09`.
[CI SUCCESS #39160572323](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39160572323)
(54 étapes : host, normal/bringup/trace, compiledb, garde des symboles ELF).

- `ESP32/src/esp_legacy_game_bridge.c` **supprimé**.
  Aucun export `Game_init`, `Game_activate`, `Game_unloadMapData` dans
  les ELF ; aucune unité `src/Game.c` desktop compilée.
- L'instance heap de `Game_t` a disparu. Le **champ structurel**
  `doomRpg->game` reste provisoirement compatible mais est
  **invariablement NULL**, y compris dans les gardes de session,
  intro, chargement, sortie et le teardown fatal.
  `DoomRPG_getEngineMetrics` annonce `game=0 B` ;
  l'étape `DOOMRPG_CORE_GAME` reste une étape de diagnostic de 0 B.
  Le démontage de la structure racine n'est **pas** entrepris ici.
- Test `game_inert_abi_retirement_host.py` : métriques extraites du vrai
  code natif, absence d'appels Game_* dans les sources ESP32, refus de
  tout pointeur Game non NULL. `doomrpg_root_owner_host.py` a exécuté
  **4096 cas de teardown simulé**, sans allocation Game.
- CI mémoire statique : normal **49 488 B**, bringup **49 640 B**,
  trace **49 536 B** (inchangé) ; Flash normal **821 161 B**,
  bringup **841 789 B**, trace **837 781 B**. Ces tailles ne sont
  pas une preuve de parité binaire ELF.

**PASS matériel ciblé, vrai CYD classic, normal `esp32-cyd`, logs utilisateur
du 18 octobre 2026** (l'extrait commence au tap START et ne contient pas
l'en-tête `[CORE]` ; aucun SHA embarqué n'est fourni : rattachement au
flash de la branche annoncé, pas fingerprint vérifié indépendamment) :

1. MENU_MAIN → **START** : `[MAINSTART] Begin` valide avec
   `shapeData=0 mediaTexels=0` et `heap8=154908` ; nettoyage
   `154908→163348` (**+8440 B**) sans structures legacy.
   Nouveau joueur niveau 1 HP30/30, `stateFNV=e745fce9`,
   quatre images d'intro adoptées en packed indexed.
2. **Intro** : frame initiale FNV `ade0195d`,
   sept taps acceptés, `FINAL-TEXT-PRESENTED`,
   `FINAL-CONTINUE`, `[INTRODISP] READY` :
   `heap8=129292→163348` (**34 056 B récupérés**),
   `largest8=98292→110580`, ressources NULL,
   chargement natif sans retour `DoomCanvas_loadMap`.
3. **Nouveau jeu Entrance** : `/intro.bsp`, CRC
   `623f34e4`, arena `14095 B` FNV `c3882516`,
   spawn `544,1824`, angle 64 ;
   `[ENGINESESSION] FRESH-VISIBLE` et
   `[RESIDENTGAMEPLAY] READY`, `shapeData/mediaTexels=0`.
   Après initialisation, `[ALIVE]` avec
   `heap8=113816`, `largest8=86004`.
4. **EXIT depuis le HUB/SYSTEM**, sans sauvegarde :
   `[SYS] EXIT-CONFIRMED` suivi de
   `[RESIDENTRESET]` before=1/1/1/1/1/1/1 →
   after=0/0/0/0/0/0/0, `empty=1`,
   libération résidente **18 008 B**.
   Menu opaque disponible (`[SYSEXIT] MENU-READY`),
   `heap8=159752`, `largest8=110580`.
5. **LOAD slot09 V11 5 604 B** depuis ce même menu :
   `[NATIVESAVE] LOAD` restaure ressources, scripts, lignes,
   automap, état/topologie/position/activation monstres et drops,
   `[ENGINESESSION] RESUME-VISIBLE`,
   `[RESIDENTGAMEPLAY] READY`. Trois `[ALIVE]` consécutifs
   à **heap8=113816**, **largest8=86004** :
   pas de fuite observée sur la durée de cet extrait.
   Aucune attaque n'est montrée après cette reprise dans **ce**
   log ; ne pas lui attribuer de PASS de combat nouveau.

**Comparaison matérielle sur le même parcours** :
le lot B affichait `heap8=154892` avant START et
`heap8=113800` en jeu ; le lot C affiche respectivement
**154908** et **113816**, soit **+16 octets libres**,
ce qui est cohérent avec la disparition de l'allocation heap
de la shell Game_t de 4 B et de son overhead allocateur.
Le `largest8` reste à 86004 B en jeu.
`shapeData==NULL`, `mediaTexels==NULL` sont préservés.
Ne pas extrapoler cette mesure à toutes les maps, aux tests de
défaillance SD ou à l'audio (backend silent).

**Bilan** : zéro unité C desktop liée, zéro `Game_*` lié,
zéro objet `Game_t` alloué ; champ historique du root
provisoirement NULL. **Frontière #219 lot C matériellement PASS**.
La PR reste ouverte sur cette même branche pour un éventuel
jalon suivant, séparément testé ; **ne pas merger dans main**.

---

### Deuxième frontière sur la même PR : retrait des deux Game_* inertes — PASS CYD (18 octobre 2026)

**Dernier SHA de code de ce lot** :
`e3b02d86963523c89824dc757ac3a8161d50776e`,
[CI SUCCESS #39145231343](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39145231343)
(host + trois builds `esp32-cyd`, bringup, trace + compiledb/ELF).
Ce lot suit le retrait du générateur C et a été testé **sur la même
branche #219**, sans merge.

- `esp_legacy_game_bridge.c` ne fournit plus que **`Game_init`**.
  Les exports `Game_activate` et `Game_unloadMapData` ont été retirés :
  ces anciens corps étaient des no-op sans mutation du monde ni
  libération de map. L'unique invocation résiduelle du second était
  dans `native_main_menu_start_action.c`, après `Render_freeRuntime()` ;
  elle est supprimée. Le vrai cleanup Render et les vérifications
  strictes NULL / cache inactif restent inchangés.
- Nouveau test hôte `game_inert_abi_retirement_host.py` : compile
  le vrai bridge, teste l'allocation et la réutilisation de `Game_init`,
  confirme l'absence des deux autres définitions, et qu'un appel
  réintroduit échoue au lien. Garde CI `--forbid-prefix` des
  deux symboles dans chaque ELF.
- Résultats CI du lot : RAM statique normal **49 488 B** (inchangée),
  Flash normal **821 273 B** (−12 B vs premier lot) ; bringup
  **49 640 / 841 901 B**, trace **49 536 / 837 893 B**.
  Aucun contrôle strict d'identité binaire ELF inter-commits revendiqué.

**Témoins matériels de l'utilisateur, firmware normal sur branche #219 :**

1. **START nouveau jeu** : `[MAINSTART]` preflight PAK réussi ;
   `[MAINMENU] Runtime cleanup` heap8 **154892→163332 (+8440 B)**
   avec `nodes/lines/mapSprites/mappings/shapeData/mediaTexels=NULL` ;
   `[PLAYERSTATE] READY` niveau 1, HP 30/30, arme 2,
   `[INTROSTATE] READY` images=4/texts=3 ; first frame FNV `ade0195d`.
2. **Intro réelle** : sept taps acceptés, texte révélé/continué,
   `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE` ; 50 ms clock
   parked ; `[INTRODISP] READY` récupère **34 056 B**
   (heap8 129276→163332, largest8 98292→110580), owner/images/texts
   libérés, pas de `DoomCanvas_loadMap` desktop.
3. **Chargement frais** : `/intro.bsp` CRC `623f34e4`, arena 14 095 B,
   FNV `c3882516`, spawn 544,1824 angle 64 ;
   `[ENGINESESSION] FRESH-VISIBLE` et `[RESIDENTGAMEPLAY] READY` ;
   heap8 **113800**, largest8 **86004** stables lors de plusieurs
   `[ALIVE]`. État immuable `shapeData=0 mediaTexels=0`.
4. **EXIT sans sauvegarde** : `[SYSEXIT] MENU-READY` et
   `[RESIDENTRESET]` before=1/1/1/1/1/1/1 → after=0/0/0/0/0/0/0,
   `empty=1`, released 18008 B. Cleanup menu ne réintroduit pas
   de structures desktop, saveWrite=no.
5. **LOAD depuis le même menu**, slot09 V11 **5604 B** :
   overlays, topologie et activation restaurés exactement, session
   `RESUME-VISIBLE` ; nouveau retour au gameplay avec
   heap8 **113800**, largest8 **86004**, rotation, strafe,
   changement d'armes, attaque sur sprite242, animation et riposte
   ratée `[MONSTERRETAL] MISS-COMMIT`, `rngRollback=yes` au
   préflight et `gameplayRngCommitted=yes` au commit.

**Évaluation** : PASS CYD ciblé pour cette deuxième frontière,
START/INTRO/DISPOSAL/EXIT/LOAD/gameplay. Pas de crash, fuite progressive,
réintroduction ZIP/desktop ou divergence RNG visible dans les traces fournies.
Le log ne contient pas d'identifiant SHA compilé ; l'empreinte du firmware
n'est donc pas indépendamment prouvée. Cette validation ne vaut pas
couverture exhaustive des autres maps ou des scripts.

**Branche #219 encore ouverte** ; ne pas merger dans `main`.
Prochaine frontière éventuelle : `Game_init` et la shell `Game_t` de
**4 B** (pointeur parent uniquement), avec audit de tous les consommateurs
lifecycle avant tout retrait. Ce prochain code ne bénéficie **pas**
automatiquement du PASS matériel décrit ci-dessus.

---

**Base `main` post-merge #218 vérifiée** :
`6390a6d42e50a058a05ebc0f4483cb02894f065f`.
**Branche** : `agent/esp32-retire-generated-doomrpg-oracle`,
[PR #219](https://github.com/Kharn27/DoomRPG-RE/pull/219).
**Dernier SHA de code vérifié par CI** :
`04b696ffbb6cfd76b7c2ef00c1260a202752e979`.
[CI PR SUCCESS #39130682162](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39130682162) :
tests hôte, trois builds `esp32-cyd` / bringup / trace et audits compiledb/ELF.

### Frontière exacte retirée

- Les **21 unités C desktop originales** restent strictement exclues.
  `src/DoomRPG.c` demeure une référence comportementale utilisée par
  les tests hôte, **sans copie C générée** ni compilation dans le firmware.
- `ESP32/scripts/build_engine.py` passe de **781 à 332 lignes**.
  Il ne réécrit plus `DoomRPG.c`, purge une éventuelle copie obsolète
  dans le répertoire de génération et conserve le contrôle fail-closed
  de l'inventaire des 21 sources desktop.
- Le **générateur SDL packed reste inchangé sur ses 8 017 caractères**
  depuis le `main` de base, ainsi que les chemins de génération,
  le sampler indexé 1/4/8 bpp, les palettes et le transfert d'ownership
  surface→texture. La copie C++ SDL adaptée demeure la seule source
  moteur générée admise au build ; elle **n'est pas** une TU desktop.
- Tests primitives/math/binary, images/PAK, présentation/clip,
  temps, RNG, config et keybindings lisent désormais directement la
  référence desktop et les propriétaires natifs, sans exiger les
  marqueurs du générateur supprimé. Les CRC, parités des corps et
  tests différentiels restent présents.
- Nouveau `doomrpg_oracle_retirement_host.py` : le vrai pré-script
  SCons est exécuté avec un `DoomRPG.c` volontairement invalide,
  contrôle la génération du seul SDL, l'effacement d'une ancienne
  copie C et l'échec explicite sur dérive d'inventaire/SDL.
  La CI vérifie également qu'aucun des trois builds ne produit la
  copie `doomrpg_patched_sources/DoomRPG.c`.

### Résultats et portée

| Profil | RAM statique | Flash |
| --- | ---: | ---: |
| `esp32-cyd` normal | 49 488 B | 821 285 B |
| `esp32-cyd-bringup` | 49 640 B | 841 901 B |
| `esp32-cyd-trace` | 49 536 B | 837 889 B |

Ces six valeurs sont **identiques** aux logs de la
[CI #39127502174](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127502174)
du code #218. Les audits confirment `compiledOriginal=0`,
`compiledPatchedC=0`, `linkedInput=0` et les propriétaires natifs
attendus. Les étapes CI post-correctif sont toutes vertes.
**Ce n'est pas un comparatif strict octet par octet des sections
ALLOC de deux ELF** : ne pas déclarer le firmware bit-identique.
**PASS CYD normal rapporté le 18 octobre 2026 pour ce nettoyage**, sur
le firmware flashé par l'utilisateur depuis la branche #219. La trace ne
contient **pas de SHA firmware embarqué** ; on ne lui attribue donc pas
une empreinte de code exacte ou une identité binaire non démontrée.

Parcours et témoins Serial réellement observés : boot classic ESP32-D0WD-V3
240 MHz, sans PSRAM ; SD 240 MiB et PAK 241 entrées ; restauration primaire
`/DoomRPG-ESP32.cfg` 12 B à **75 %** (LEDC GPIO21 duty=191) ; écran
160×120 RGB565 / présentation x2 ; menu opaque interactif ; LOAD slot09
version **V11 5 604 B** sur **Entrance MAP1 /intro.bsp** (source CRC
`623f34e4`, arena FNV `c3882516`), overlays/monstres/position/activation
restaurés. Reprise gameplay et première image visibles, rotations animées,
PASS_TURN, attaque de monstre et riposte commise avec `rngRollback=yes`,
`rngExact=yes` à la frontière visuelle, attaques au corps à corps et
à distance, mort de monstres et FX, LEVELUP **1→2**, fermeture de la carte
sans tour supplémentaire, déplacement, strafe, drop puis ramassage
`Got Bullet Clip` avec munitions 17→21. Le log affiche un
`MONSTERTURN SKIP` pendant LEVELUP, conformément à la sémantique déjà
identifiée, **pas une panne AI nouvellement découverte**.

En jeu, après reprise et cache primé : trois `[ALIVE]` successifs montrent
`heap8=113800` et `largest8=86004` stables ; avant LOAD, `heap8=154892`,
`largest8=110580`. Le `ENGINESESSION READY` atteste
`shapeData=0x0 mediaTexels=0x0`; aucun ZIP runtime ou backend desktop
réactivé. Aucune exception, erreur de transaction ou dérive RNG n'est
visible dans cet extrait. Ce PASS est **ciblé** ; il ne valide pas toutes
les maps, tous les scripts, les permutations SD, l'identité ELF ni
l'audio audible (toujours différé).

Le code gameplay, RNG, rendu, SD/PAK, sauvegarde et les structures
résidentes n'a pas été modifié dans le premier lot. **Clôture du lot
oracle uniquement** : les commits de documentation suivent le SHA code
`04b696ffbb6cfd76b7c2ef00c1260a202752e979` sans firmware modifié.
**La branche #219 reste ouverte pour un nouveau lot** de désengagement
`Game_t` ; chaque nouveau commit de code ouvre une nouvelle frontière
nécessitant ses propres tests et, si code chargé modifié, un PASS CYD
spécifique. Merge par l'utilisateur uniquement.

---



---

<a id="record-959bc78305ba4de2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:460`

## ARCH-RC24 — smoke-test combiné après FIRE-VIS-P1 : **PASS CYD, fusion autorisée** (22 novembre 2026)

**Smoke-test matériel combiné RC24 + FIRE-VIS-P1 #417 + AUDIO-LOAD-V11 #415 — PASS CYD borné (22 novembre 2026).** Nouveau log `platformio-device-monitor-261122-060222.log` : **4 090 lignes / 480 617 octets / SHA256 `00df45bcede2b747c51efee48fe4c12021ec27d95435d147ee20f57f041b728e`**. Test de la branche `agent/esp32-arch-rc24-zero-prod-wrap` après intégration de `main=3956064a3f553a4ef6d34f24830f7bc4247a166a`; aucun SHA firmware n'est imprimé par le Serial, donc attribution par le contexte de test, non preuve binaire indépendante. START/INTRO/Entrance puis **58 MOVE, 22 rotations, 7 DOORANIM COMPLETE (3 HOLD/RELEASE), 16 DIALOG CLOSE, 16 PLAYERRES COMMIT, 6 MONSTERCOMBAT COMMIT, 3 MONSTERRETAL COMMIT, 5 FIRE-COMMIT** ; des frames présentent **glows=922** (preuve d'exercice de la voie glow, sans comparaison pixel-à-pixel). HUB/System EXIT → menu → **LOAD V11 slot04 5604 B, restauration** → gameplay/combat → **mort joueur** et redémarrage d'Entrance → second EXIT/menu. **3 HEADROOM_OK** (margins heap8 13 264 / 12 000 / 12 820 B), **3 RESIDENTRESET empty=1**, **2 SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`. **3 PRESTART M_STALKS.wav ready=1 failClosed=0**, **6 FINAL musique underruns=0 recoveries=0**, **6 AUDIOINTENT AUDIT queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 sfxRejectedTrack=0**. Trois FINALS M_STALKS affichent `gapsOver90us=1` chacun, tous `gapsOver500Ms=0`; aucun panic/WDT/FAIL-HEAP. Aucun CHANGEMAP, WAIT_STATS, LEVEL UP ou test multi-cartes attesté. Les sujets #419 (SFX première arme différé) et #420 (latence/police) restent indépendants. **Cela clôt la condition de test physique combiné demandée par la PR #414**, sous réserve de la CI finale du HEAD documentaire et d'une fusion explicite.

---

> **ATTENTION — RC24 + FIRE-VIS-P1 intégration encore non testée sur le même firmware :** #417 a rejoint `main` au SHA `3956064a3f553a4ef6d34f24830f7bc4247a166a` après le log RC24. La branche #414 a maintenant fusionné ce `main` au HEAD `92a513724c7275f074509dc8e2ef5690030b00f3` ; les preuves RC24 ci-dessous s'appliquent **au candidat précédent `9c529dc9...` seulement**. Rendu feu additif conservé, façade RC24 inchangée. **CI finale + re-test CYD de la combinaison requis** ; aucune fusion automatique.




---

<a id="record-c0b79882655d2a0d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:468`

## ARCH-RC24 — zéro GNU wrapper DoomRPG production : **double CI code SUCCESS + PASS CYD borné** (22 novembre 2026)

[PR #414](https://github.com/Kharn27/DoomRPG-RE/pull/414), [rapport CYD, comparaison et limites](MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md). Base `main` combiné avec AUDIO #415 **`826780ff72f43819945d5e1e8028935163a5cc1e`**, candidat RC24 code `9c529dc9bdd95b07b298e7ee13e8ae26812ec9f6`. Façade native `Esp32PlatformVideo_present()` et feuille physique `Esp32PlatformVideo_presentBase()` ; retrait du **dernier GNU `--wrap` production** : **0 wrapper DoomRPG production/trace/inverted**, **3 bringup diagnostic**, 4 vrais ELF audités, tests vrais corps C/14 mutants. **CI code combiné push [SUCCESS #44983817913](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983817913) + PR [SUCCESS #44983821696](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983821696)**.

**Vrai classic CYD / `esp32-cyd`** : `platformio-device-monitor-261122-052553.log`, **4150 lignes / 478175 B / SHA256 `71110bfef9c23bf3e5552ee07733028b22ad1237990f383b8288adfade4714bb`**. START→INTRO→Entrance→jeu→HUB EXIT→MENU LOAD V11 slot04→jeu→EXIT. **99 VIEWANIM END** (83 MOVE/16 TURN), **10 DOORANIM COMPLETE** avec 5 HOLD/RELEASE, **24 pickups + miniatures terminées**, 16 DIALOG OPEN/CLOSE, 5 MONSTERCOMBAT et 5 MONSTERRETAL, 51 séquences de monstre finies. **2 HEADROOM_OK** (margin8 12820/12000), **2 RESIDENTRESET released=18008 empty=1**, 2 MENU-READY FNV `7a70d304`, `shapeData/mediaTexels=NULL`, absence panic/WDT. Musique LOAD #415 `M_STALKS.wav` **ready=1 failClosed=0**, `heap8 postring=48568`, et **5 FINAL audio underruns/recoveries=0**, aucun SFX perdu comptabilisé. `gapsOver90us=1` par session Entrance sans underrun, `gapsOver500Ms=0`.

**Réserves observées hors RC24** : premier Shotgun SFX `5060` **différé jusqu'à la fermeture de l'aide** (pack lease) : [issue #419](https://github.com/Kharn27/DoomRPG-RE/issues/419). Ressenti léger ralentissement, latence mesurée déjà présente avant RC24 avec police SD : [issue #420](https://github.com/Kharn27/DoomRPG-RE/issues/420), A/B à faire. CHANGEMAP/WAIT_STATS/LEVEL UP non exercés physiquement ; aucune empreinte SHA firmware dans Serial. **PASS matériel borné, pas une parité exhaustive.** **Code gelé après test** ; clôture **docs-only**, double CI finale HEAD documentaire à vérifier ; aucune fusion automatique.

---




---

<a id="record-5bf62bd4dd8f81c1"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:524`

## ARCH-RC20 — topologie read chain sans deux GNU wrappers : **PASS CYD borné + double CI code SUCCESS** (19 novembre 2026)

[PR #403](https://github.com/Kharn27/DoomRPG-RE/pull/403), [rapport CYD et diagnostic SFX](MILESTONE_ARCH_RC20_TOPOLOGY_READS.md). À partir de `main=f04f16ba73a8f9532f0bffdae8ed459f6711626a`, retrait de `--wrap=EspMapSpriteTopology_getEntity` / `--wrap=EspMapSpriteTopology_getVisualState` (**8→6 production, 11→9 bringup**), propriétaires `Base` bruts et composition ActionEngine→ProjectionOverlay→MonsterCombat publique ; CrateState désormais `getEntityBase` pour éviter une récursion, `renderTurn` conservé. Code testé `971adebd2797fb6a67f2fe886f2c00514fd83f6b`, double CI [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630600220) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630615163), 9 vraies fonctions C/14 mutants adversariaux et 4 ELF.

**Vrai classic CYD** : `platformio-device-monitor-261119-235308.log` (**2810 lignes, 368057 octets, SHA256 `716a9cb9f1b60b1a5bd75c46e31c38375ef35cf3ae650c8d8101bd3bba1ab050`**) ; NEW GAME/INTRO/Entrance → EXIT → LOAD V11 slot04 (5604 B) → gameplay → EXIT ; 79 VIEWANIM END, 10 DOORANIM COMPLETE, 5 HOLD/RELEASE, 8 DIALOG CLOSE, 40 MONSTERACTIVESEQ COMPLETE, 3 MONSTERRETAL COMMIT, 5 MONSTERCOMBAT COMMIT (2 décès), 2 MONSTERDROP COMMIT, **2 HEADROOM_OK** (marge8=24440/23180 B), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, aucun panic/WDT. 6 audits AudioIntent zéro overflow/gap/drop/pending, six finales musique sans underrun/recovery, mais **un `gapsOver500Ms=1` (maxPublishGapMs=514)** sans underrun. Les globals `shapeData/mediaTexels` restent NULL.

**Son zombie (signalement utilisateur) : conforme au Doom RPG original.** Sprite 220 `mType=0 alt=1 weapon=3`, attaque SFX **5047** (shotgun) ; le legacy `src/EntityMonster.c` définit `Attack1=5046` (pistolet) et `Attack2=5047`, `src/CombatEntity.c` armes 2/3, `src/Combat.c` choisit son selon bit alternatif. **Pas de correction audio à faire**, ni issue ouverte sur ce seul cas. Résultats Serial sans SHA firmware/env ; PASS borné, pas validation exhaustive. Après test docs-only, vérifier intégration de main avancé et double CI documentaire avant merge ; **pas de fusion sans ordre explicite**.

---




---

<a id="record-c4f50230a7012a11"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:534`

## ARCH-RC19 — lectures dynamiques getLine/view sans wrappers : **PASS matériel CYD borné, CI finale à vérifier** (19 novembre 2026)

[PR #398](https://github.com/Kharn27/DoomRPG-RE/pull/398), [rapport CYD](MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md). Suppression de `--wrap=EspMapRuntime_getLine` et `--wrap=EspMapLineState_view` (10→8 production, 13→11 bringup), remplacement par feuilles raw `Base` + façades publiques de composition scope-only ; transaction `renderTurn` conservée. Test du vrai classic CYD : `platformio-device-monitor-261119-230528.log`, **1 994 lignes / 265 803 B / SHA256 `6bd26164941420518d1a3d63fa84dc912d07f5c457a8eaac7aafffad30d1aa82`** : NEW GAME, HUB EXIT, LOAD V11 slot04, reprise + EXIT ; 44 previews, 4 portes animées complètes dont 2 HOLD/RELEASE, 3 dialogues, 23 séquences monstre, 2 HEADROOM_OK et 2 RESIDENTRESET/SYSEXIT, 5 audits FIFO propres, aucune underflow/recovery audio ni panic/WDT, une unique `gapsOver90us=1`, `shapeData/mediaTexels=NULL`. Ancien CI en échec à cause du harnais `paid_interaction_host` resté sur les aliases retirés ; correction host/workflow uniquement après hardware, **ne pas fusionner sans double CI final**. Serial sans SHA de firmware/env ; PASS strictement borné.

---




---

<a id="record-a5bdc6c9cc87819f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:564`

## ARCH-RC16 — transactions MOVE explicites : **double CI code + PASS matériel CYD borné** (19 novembre 2026)

[PR #389](https://github.com/Kharn27/DoomRPG-RE/pull/389), [rapport matériel](MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md). Base originale `71b912ffd98e3a11d9dd31a59153a1648e35be77`, intégration code `66702c1751fd0922c3a372adf5223610b3b64374` avec `main=73520c22afa0e849807cd75de3540d9a5f826d45`. **2 wrappers production retirés** (`EspNativeGameplayDispatch_commitMove/rollbackMove`) : MoveEvents publics → Dispatch Base → PlayerView, transactions EXIT/ENTER/rollback/leases conservées, `EspPlayerView_commitPreparedMove` reste interposé. **14 production, 17 bringup** ; 4 ELF, oracle réel 4 C/15 mutants, double CI code **SUCCESS** ([push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437515671) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437523419)).

**Capture réelle** `platformio-device-monitor-261119-123629.log`, **3701 lignes / 479904 B / SHA256 `a5d3e545f0bf33565d55dd94e25f6526eddda959a94b101e5ff3be6b1e8beaf1`** : NEW GAME Entrance → 83 MOVE commit, 107 VIEWANIM END, 11 MOVEEVENT COMMIT + 1 entrée dialogue opcode26, 14 portes ARM/COMPLETE + 7 HOLD/RELEASE, 26 pickups, 10 DIALOG CLOSE → EXIT → LOAD V11 slot04 (5604B) → gameplay/décès → MAIN ; **2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT** ; `shapeData/mediaTexels=NULL`, aucun panic/WDT/FAILED. **99 AUDIOINTENT OVERFLOW** présents dans ce log (antérieur à l'intégration audio #390), hors scope RC16, [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Pas de rollback fautif injecté sur hardware ni CHANGEMAP/inverted/SAVE neuve ; PASS borné. Serial sans SHA binaire. Post-test **docs-only**, double CI documentaire requise avant fusion autorisée.

---




---

<a id="record-a66fcc4efa953402"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:604`, `ESP32/DOCUMENTATION.md:581`

## ARCH-RC13 — 4 wrappers Action SELECT/service/reset retirés : **double CI + PASS matériel CYD borné** (18 novembre 2026)

[PR #385](https://github.com/Kharn27/DoomRPG-RE/pull/385) ; [milestone matériel détaillé](MILESTONE_PR385_ARCH_RC13_ACTION_PIPELINE_CYD_PASS.md). Branche créée depuis le `main` réel `82c566488eb35edef6ee1339d29641ac4a920c46` ; code HEAD testé selon contexte `7054abb33b0d3b2a0dcd173d0d3e0d507f785050` (**Serial sans SHA firmware ni env PIO**). Quatre GNU `--wrap` retirés : `EspNativeGameplayAction_executeSelect`, `EspNativeGameplayActionEngine_executeSelect/service/reset`. Composition permanente **Transition → MonsterCombat → ActionEngine → raw Action** pour SELECT ; **HUB/WAIT → MonsterState → ActionEngine → MonsterCombat** pour service ; reset **MonsterCombat → MonsterState → ActionEngine**. `renderTurn/getLine/view` conservés, pas de changement de comportement calcul combat/audio/PAK. Quatre ELF : **23/23/23** normal/inverted/trace, **26/26/26** bringup. Double CI code **SUCCESS** : [push #44402023502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402023502), [PR #44402033326](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402033326) ; 178+ TU, vrais corps service/reset C, **11 mutants rejetés**, anciens SHA oracles préservés.

**Capture CYD** `platformio-device-monitor-261118-224036.log` : **2333 lignes / 311897 octets / SHA256 `e13fbe25bbf477166298a137853e097207ffdc6131f2a1e56dca7827f0dd16b4`**. NEW GAME Entrance → caisses, dialogs, porte/HOLD, HUB/EXIT → LOAD V11 slot04 → monstre sprite322 (3 attaques `11→7→3→0`, 3 ripostes, mort/drop), porte secrète → HUB/EXIT/MENU ; **14 SELECT / 5 dialogues scriptés + 1 standalone / 6 CLOSE dont 1 BACK cancel / 4 reprises EventChain / 6 DOOR COMPLETE + 3 HOLD/RELEASE / 61 VIEWANIM END**. **2 × HEADROOM_OK**, **2 × RESIDENTRESET empty=1** et **2 × SYSEXIT MENU-READY**, `shapeData/mediaTexels=0x0`, pas de panic/WDT ni rupture de rollback relevée. **30 overflow AudioIntent FIFO après LOAD V11**, liés à l'[issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) déjà ouverte, sans preuve de dropout perceptible (`underflows/underruns/recoveries=0`, `SFXGEN DROP=0`). Aucun correctif hors scope ; les issues audio #382 et tonneaux #371 restent indépendantes. **PASS borné** : CHANGEMAP/WAIT_STATS, branche zéro ennemi, erreurs injectées non démontrées matériellement. Post-test : rapport/index **docs-only**, CI finale puis PR en attente du merge explicite.

---




---

<a id="record-2347f074686eed17"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:622`, `ESP32/DOCUMENTATION.md:599`

## ARCH-RC11 — AMBIENT/COMPOSE wrappers retirés : **double CI PASS + campagne CYD étendue PASS borné** (18 novembre 2026)

[PR #379](https://github.com/Kharn27/DoomRPG-RE/pull/379) ; [milestone CYD détaillé](MILESTONE_PR379_ARCH_RC11_AMBIENT_COMPOSE_CYD_BROAD_PASS.md). Basée sur `main=ab79f2ece50ab297f49718a459e4744ee1c59768`, code HEAD `faf79e68b13dda0742b79aa7037dde8ddea01881` (lien au firmware par contexte, **le Serial n'encode ni SHA Git ni env PIO**). Les deux GNU `--wrap=EspNativeGameplayFrame_renderAmbient` et `--wrap=EspNativeGameplayFrame_composeTurn` sont remplacés par les appels explicites `EspNativeDynamicLineRender_renderAmbient/composeTurn` : `beginDynamicPreview → vraie leaf inchangée → endDynamicPreview`, sans mutation world/RNG, tout autre wrapper `renderTurn/getLine/view` conservé. **CI code indépendante ×2 SUCCESS** ([push #44335784126](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335784126), [PR #44335793288](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335793288)), **178 TU C/C++**, 4 corps C compilés, 14 mutants rejetés, SHA historisés F18/F24/F27/F28 exacts, 4 ELF Xtensa `30/30/30` production/inverted/trace et `33/33/33` bringup (declared/linked/direct-call).

**Gros test CYD** `platformio-device-monitor-261118-171645.log` : **3418 lignes / 449042 octets / SHA256 `4e53f3dc67d1e2d92842443af6c542892666e5b13337e76ba478ed01441c16cc`**. **NEW GAME Entrance, HUB→EXIT→MENU, LOAD V11 slot04 5604 B, HUB→EXIT→MENU** ; **122 VIEWANIM END, 178 FRAME** toutes `rendered=yes presented=1 gameplayStable=yes` (**39 rotations/78 frames, 66 axiales/66 frames, 17 strafe/34 frames**) ; **14 portes ARM/COMPLETE**, **7 HOLD→RELEASE→POST-MONSTER-COMPLETE**, 10 dialogues ouverts/fermés, 6 attaques COMMIT, 5 ripostes COMMIT, 3 deaths, pickups/crates/monstres et topologie fonctionnels ; **2× ENGINESESSION READY, TRANSITIONLOAD RELEASE=100, RAMBUDGET HEADROOM_OK, RESIDENTRESET released=18008 empty=1, SYSEXIT MENU-READY resident=empty**. `shapeData=0x0 mediaTexels=0x0`, 0 `VIEWANIM FALLBACK`, 0 `DYNAMICLINES PREVIEW-DEFER`, 0 `DOORANIM GEOMETRY-FAULT`, aucun panic/WDT observé.

**Couverture spécifiquement RC11 limitée :** 0 `[AMBIENT] FAIL` ; les `[AMBIENT] FRAME` réussies sont `DRPG_LOGD` (non journalisées par le profil normal), donc **pas de preuve Serial directe d'appel ambiant** ; aucun `[SCRIPTWAIT] ARM/PRESENT` durant cette capture, donc **COMPOSE/WAIT non atteint matériellement**, mais les vraies fonctions C et la continuation WAIT sont exercées par oracles/CI. PASS **non-régression CYD étendue**, pas validation exhaustive des deux branches. Ne pas prétendre un test WAIT hardware.

**Hors scope consignés avant fusion** : nouvelle [issue AUDIO #382](https://github.com/Kharn27/DoomRPG-RE/issues/382) : deuxième session M_STALKS **852 underruns / 1 recovery / 852 maxSilentFrames** et **2 `SFXGEN DROP reader-caught-up`** id5046/id5099 ; première session musique 0/0. [Issue AUDIO FIFO #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) mise à jour : **55 × `AUDIOINTENT OVERFLOW`** (2 fresh + 53 LOAD), causalité avec la musique non prouvée. Tonneaux #371 inchangés. Aucun changement code audio dans RC11.

---




---

<a id="record-40676501723edaea"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:649`, `ESP32/DOCUMENTATION.md:626`

## ARCH-RC9 — coordinateur session service/reset sans GNU ld --wrap : PASS CYD borné (18 novembre 2026)

[PR #373](https://github.com/Kharn27/DoomRPG-RE/pull/373), [milestone complet](MILESTONE_PR373_ARCH_RC9_SESSION_COORDINATOR_CYD_PASS.md). Base GitHub réelle `main=fd3917ef496061110dc965753a0f4379d7490a52`, SHA code éprouvé d'après le scénario de validation `4172b2db1a0767314711c8f5d76a85be35c82574` (le Serial n'encode pas son SHA). **Deux `--wrap` retirés ensemble** : `EspNativeGameplaySession_service/reset` ; les corps externes deviennent `EspNativeGameplaySessionCoordinator_service/reset`. Un appel de boucle main et cinq resets runtime utilisent le coordinateur ; les deux feuilles raw restent confinées à PlayerResources et au module natif session. La composition, les effets de bord et l'ordre de remise à zéro RC8 sont inchangés. La vieille paire de wrappers pickup dormants est retirée. Tests hôte : 5 scénarios compilant 3 corps C réels + 12 mutants RC8, scan 178 TU C/C++ + 16 mutants RC9 ; inventaire ELF 34/34/34 normal/inverted/trace et 37/37/37 bringup. CI **SUCCESS** SHA code : [push #44189183108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189183108) et [PR #44189192223](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189192223).

Capture `platformio-device-monitor-261118-115143.log` : **1933 lignes, 259225 octets**, SHA256 `ab91cf37b5df2ebb3f7221c6265d82e27969524ea53831214626fe58e2fd0f98`. Vrai classic CYD ESP32-D0WD-V3, 4MiB flash, 0 PSRAM, 160×120 RGB565 / 38400 B ; écran `inversion=off` observé, **env PlatformIO non inscrit**. Nouvelle partie Entrance : intro, caisse→armure, pickups, dialogues scriptés, porte, HUB/EXIT. Puis LOAD V11 slot04 (5604B) : Malwrath sprite322, 2 ripostes `MONSTERRETAL COMMIT` (HP 34→25→17, pas létal), 2 coups joueur (Malwrath HP 11→7→0), mort/drop, déplacements et portes, HUB/EXIT. **2×** `ENGINESESSION READY`, `TRANSITIONLOAD RELEASE progress=100`, `RAMBUDGET HEADROOM_OK`, `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY resident=empty` ; `shapeData=mediaTexels=0x0`. Heap8 échantillonné en jeu ~**59120–60264B** (session1) et **59772B** (session2), largest8 45044B ; sortie et nettoyage de musique sans fuite manifeste. Musique `M_STALKS.wav` deux fois : 0 underrun/recovery/gap>90µs, SFX `13 START/13 END`, aucun DROP enregistré ; 21 `AUDIOINTENT OVERFLOW` sont des évictions de file, pas une preuve de perte sonore audible. Aucun panic/Guru/WDT/FAILED détecté. **PASS borné RC9**. Non validés ici : retry après mort, flash MISS, golden pixels, autre carte/environnement, rollback injecté ni qualité audio subjective ; les barils de [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) restent hors scope.

---




---

<a id="record-d8deae6cc4badd0c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:671`, `ESP32/DOCUMENTATION.md:648`

## ARCH-RC7 — deux projections ActionEngine sans linker --wrap : PASS CYD borné (17 novembre 2026)

[PR #369](https://github.com/Kharn27/DoomRPG-RE/pull/369), [milestone complet](MILESTONE_PR369_ARCH_RC7_PROJECTION_READ_BOUNDARY_CYD_PASS.md). Base réelle `main=9f005541314e6b69e31a93ad303bba2690a92c90`, code soumis au CYD `be27cabc03d780075fce68fb9f5e6c0e775aa9cf`. **Deux wrappers retirés ensemble**, `EspNativeGameplayActionEngine_getVisualState/getEntity` ; la composition terminale s'appelle désormais explicitement `EspNativeGameplayProjectionOverlay_getVisualState/getEntity` par combat et trace, avec ordre de masquage/ressource/caisses/double projection/animation préservé. Les getters `EspMapSpriteTopology_getVisualState/getEntity` et `EspMapRuntime_getMapSprite` restent interposés en raison de leur portée transversale. Oracle **5 corps C réels**, 17 cas + 13 mutants ; CI code [push 44002349374](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002349374) et [PR 44002356702](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002356702) SUCCESS ; 4 ELFs réels : **38/38/38** normal/inverted/trace, **41/41/41** bringup.

Capture matériel `platformio-device-monitor-261117-192034.log` **2149 lignes, SHA256 `f027aeb72fb9edd8ba3fa8c9e9424c5dde91e4dcab423f37cc1d67a5e6a8c482`** : classic CYD sans PSRAM, profil LCD observé `inversion=off` (le firmware n'annonce pas son env de compilation ni SHA Git) ; START/intro/Entrance et deux caisses transformées+picked up, dialogues, EXIT ; puis LOAD V11 slot04 5604 B, Malwrath visible/projectiles/combat/mort/drop, monstres mobiles, portes, pickups, HUB/EXIT. **Deux** `MAPFLASH REUSE HIT`, `TRANSITIONLOAD RELEASE progress=100`, `RAMBUDGET HEADROOM_OK`, `ENGINESESSION READY shapeData=mediaTexels=0x0`, `RESIDENTRESET released=18008 empty=1` et `SYSEXIT MENU-READY resident=empty`. Gameplay heap8 échantillonné min **80448/81512 B**, largest8 **61428 B**, retour **127528/86004 B**, aucun panic/WDT/FAILED. **SOUND_OFF** durant les deux parties : audio non validé par cette capture. Aucun baril testé : la chaîne létale fail-closed [issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371) est préexistante et traitée séparément. **PASS borné RC7**, sans prétention de preuve golden framebuffer, flash MISS ni test physique des deux profils LCD. Après Serial : **docs-only** et double CI HEAD documentaire avant merge, puis prochain lot architectural sur vrai main.

---




---

<a id="record-d79c8fe27ad8ba4e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:725`

## ARCH-RC2 — première interposition native active retirée : PASS CYD inverted (16 novembre 2026)

[PR #359](https://github.com/Kharn27/DoomRPG-RE/pull/359), [milestone complet](MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md). Base initiale réelle `main=721e3fe8759f443c30bd7ebcceb1220340e79871`. Remplacement d'une seule interposition **active et liée** `--wrap=EspAssetPack_residentResetStats` par deux hooks C explicites avant/après la vraie remise à zéro des compteurs PAK ; TRACE conserve `reportIoSample("resident-reset")` avant et `invalidatePhysicalBaseline()` après. Code `4856581dae98037c5cbf61f9ad30603783196c32`, quatre modes hôte + six négatifs PASS ; doubles CI code [PR 43951075947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43951075947) / [push 43950975480](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43950975480) SUCCESS. Vrais ELF : normal/inverted/trace **44/44/44** flags/owners/témoins directs, bringup **47/47/47**, parité release et interdiction de résurrection. **CYD réellement testé en `esp-cyd-inverted`** (le log « alternate-panel inversion=off » signifie bien profil LCD alternatif), `platformio-device-monitor-261116-223920.log` SHA256 `2d2bfe5d1e1e8b959acaa3a016bbdcde3dfed2124f07f9230c4f530e6666f0ad` : fresh Entrance + LOAD V11 Entrance, deux `MAPFLASH REUSE HIT`, deux `RESIDENTRESET ... empty=1`, deux exits menu, `shapeData=mediaTexels=0x0`, `heap8` min ALIVE **57180 B**, deux fins musique avec **0 underrun/0 recovery**, `heap8After=127080`, timer/DAC/fichier fermés, aucun panic/WDT. Aucun changement de carte ni profil normal physique testé dans ce log ; pas de preuve pixel R-B ou TRACE runtime. Le main a avancé en parallèle sur l'audio, laissé hors de cette PR. **Code figé après PASS : docs-only, revalider double CI HEAD documentaire avant merge ; ne pas merger sans accord.**

---




---

<a id="record-e86c301c193ae793"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:731`

## ARCH-RC1 — suppression des deux derniers flags --wrap bringup non liés, double CI PASS (16 novembre 2026)

[PR #355](https://github.com/Kharn27/DoomRPG-RE/pull/355), [milestone complet](MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md). Base vérifiée du `main` après fusion #354 : `34b9ddce42354fa65cbcf1e7b81aae1568a4ac6f`. Sur la base des vrais quatre ELF ARCH-RC0, seuls `DoomRPG_probeNativeMenuSpriteFrame` et `DoomRPG_probeNativeMainMenuOverlay` étaient déclarés comme `--wrap` en bringup **sans aucun corps `__wrap_*` lié**. Le commit code `7c7e429c29e117840fbf6016d559ddb2d7b8210b` retire **uniquement leurs deux flags bringup** : désormais normal/inverted/trace **45 déclarés/45 liés/45 témoins directs**, bringup **48/48/48** avec ses trois diagnostics conservés ; le test `native_wrap_linkage_inventory_host.py` refuse la résurrection de ces deux flags, un symbole lié résiduel ou toute frontière configurée sans propriétaire. Les trois wrappers logging ESP32 sont distincts des 45 métier. Double CI code [PR 43782887871](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782887871) / [push 43782850481](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782850481) **SUCCESS**, quatre builds et audits réels, parité release. **Aucun `ESP32/src`, `src`, option production, audio R2e, LCD, PAK ni framebuffer modifié ; aucun résultat hardware nouveau.** Le prochain R-C2 devra migrer **une** frontière active avec preuves de comportement et Serial CYD si firmware modifié. R-B attend toujours le golden original full-frame. Double CI finale post-doc et accord explicite avant fusion.

---




---

<a id="record-dab5b1b1054f50df"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:737`

## ARCH-RC0 — 45 frontières linker natives réellement liées sur quatre firmwares, double CI PASS (16 novembre 2026)

[PR #354](https://github.com/Kharn27/DoomRPG-RE/pull/354), [milestone et limites](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md), base réelle du `main` fusionné #351 : `4844d4da3c65e7b4fd9ea4117a76ac676d23e764`. **Aucune extraction renderer engagée prématurément** (R-B attend une preuve desktop originale full-frame). Nouveau test `native_wrap_linkage_inventory_host.py` : lit le vrai `platformio.ini`, vérifie fail-closed doublons/malformed, puis audite avec `nm -S` et `objdump -d` les **quatre ELF** compilés ; rapporte et archive quatre JSON métadonnées. Résultat code `74a3ab8531f6beb574f436fa5cc0ed7e7b6a519a` : **45/45** wrappers natifs du normal et inverted **liés et avec témoin direct call/jump**, idem trace ; bringup 48/50, deux anciennes sondes sans symboles. Trois wrappers `__wrap_esp_log_write`, `__wrap_esp_log_writev`, `__wrap_log_printf` viennent du toolchain, pas des flags métier, avec refus des propriétaires inconnus. Parité normal/inverted préservée. CI [PR 43781252701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781252701) et [push 43781245851](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781245851) **SUCCESS** sur le code et les quatre builds. **Linké ≠ exécuté au runtime ; absence de call direct ≠ absence de callers indirects.** Aucun `--wrap` supprimé, aucune source C/C++, audio R2e, LCD/FB, PAK, RAM/gameplay modifiés, aucun test CYD nouveau nécessaire. Suite : R-B avec preuve pixel originale, puis R-C1 par interface native et parité strictes sur **une** interposition. CI post-doc à revalider, pas de fusion sans accord.

---




---

<a id="record-2d83d36f96355ba0"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:749`

## SDL-F36 — dernier header SDL de compatibilité sorti des includes firmware, double CI PASS (15 novembre 2026)

[PR #349](https://github.com/Kharn27/DoomRPG-RE/pull/349), [milestone](MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md). Départ sur le vrai `main=3fb287dc759cc6bd6d121b18a4a3f4d8fb8f9355` après fusion vérifiée de #348. `ESP32/include/SDL.h` → `ESP32/test/oracles/SDL.h` **blob exact `da1040d4fa36f70cafe1141f0d6e573741a3d575` (renommage Git 0 ligne modifiée)**. Aucun autre header SDL ne reste dans `ESP32/include` (F35 avait sorti `SDL_mixer.h`). Les tests d'ABI desktop, geometry, SDL-A, Root/Render/RNG utilisent maintenant des includes **explicitement host-only** : adaptations ciblées des scripts Python et des commandes `cc` inline du workflow. Le script SCons refuse toute réintroduction du header dans `include` ou la disparition de l'oracle ; le vrai script est exercé en faux projet adversarial. Nouveau C11 F36 : blob Git, tailles et aliases `SDL_Rect/SDL_Texture/SDL_Color` inchangés. Des imports `<SDL.h>` peuvent encore apparaître **dans des branches host/geometry** des sources communes, mais le compilateur Xtensa réel ne les inclut pas (contrôle F30 `.d`), et aucun code firmware/flags/release LCD n'est modifié.

**Commit de code validé `629c7562215319c88c5b17e7147b43c995cbd101`** : CI [PR 43765337965](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765337965) **175/175 SUCCESS** et [push 43765333693](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765333693) **174/174 SUCCESS** ; tests hôte, quatre environnements PlatformIO, parité `esp32-cyd`/`esp-cyd-inverted`, audits compiledb/.d/ELF sans symboles SDL. Les premiers runs F36 ont échoué dans des probes hôte historiques utilisant encore l'ancien chemin, puis ces chemins ont été corrigés sur la branche avant le double PASS. **Milestone host-only : pas de nouveau flash matériel, PASS Serial, gain RAM/flash, changement audio/rendu/PAK/gameplay ou calibration LCD revendiqué.** Documentation ajoutée strictement après double PASS ; CI du HEAD documentaire à revérifier avant fusion.

---




---

<a id="record-4aa53cd34859edd3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:775`

## SDL-F35 — compatibilité SDL_mixer retirée des includes de production, double CI PASS (15 novembre 2026)

[PR #348](https://github.com/Kharn27/DoomRPG-RE/pull/348), [milestone](MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md). Départ depuis le vrai GitHub `main=593631bc67c61a23c10acc04780fefa7966bf358` (PR #346 fusionnée). `ESP32/include/SDL_mixer.h` a rejoint `ESP32/test/oracles/SDL_mixer.h`, **renommage strict de blob** `59fe49318cb550277f999b5c6307c746eb7f6ad8`, 0 ligne modifiée. `src/Sound.h` et toutes les sources firmware restent inchangés : `Mix_Chunk` est déjà opaque côté ESP32-native depuis SDL-F31 ; les modes desktop et geometry chargent toujours le véritable header via le chemin d'include test uniquement. F23 et F31 conservent leurs comparaisons C11 avant/après ; F35 vérifie le blob, l'absence de production et l'ABI dans trois modes. Le pré-script SCons refuse le retour du fichier en production et l'absence de l'oracle, avec deux cas adversariaux réels. `SDL.h` reste provisoirement sous `ESP32/include` pour les autres oracles, sans suppression forcée.

**Commit de code `0b9ab6d01407b86e43293d47ed20c0d886125f88`**, double CI [PR 43762478877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762478877) et [push 43762438757](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762438757) : **173/173 SUCCESS sur chacune**, tests hôte F23/F31/F35 et script adversarial, quatre builds PlatformIO, compiledb/ELF et parité du moteur commun entre `esp32-cyd` / `esp-cyd-inverted`. F35 est un changement **host-only**, aucun flash CYD nouveau nécessaire, aucun PASS hardware, gain de RAM/flash ni changement PAK/ZIP/gamma/FB/render/gameplay revendiqué. Après validation : documentation Markdown uniquement, CI finale post-doc à vérifier avant merge.

---




---

<a id="record-60ff4a285a07ca94"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:783`

## SDL-F34 — header d'attachement SDL devenu oracle hôte, CI PASS (15 novembre 2026)

[PR #346](https://github.com/Kharn27/DoomRPG-RE/pull/346), [milestone](MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md). Base GitHub `main=84390da3937913db64ecc18876ac328c0f534765` après fusion #345. Renommage **strict** de `ESP32/include/esp32_sdl_platform.h` vers `ESP32/test/oracles/esp32_sdl_platform.h` (Git blob identique `6d89897ebbcccaba4dd7e041520fc7776bae6142`, 0 ligne modifiée). Le header expose seulement `Esp32Sdl_attachDisplay(TFT_eSPI*)`, réservé au shim SDL déjà host-only F33. Le pré-script SCons refuse un header réintroduit en include firmware et exige l'oracle; le faux projet teste les deux refus. Le test SDL-F3 fixe le blob exact et vérifie les imports absents de `src/include`; le test C++ du shim reste exécutable. **CI commit code `597798ac4e283d79fffb47d033167c06be8b0b0e` : [run 43759889292](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43759889292) 172/172 SUCCESS**, tests hôte, quatre firmwares, double build, compiledb/ELF. `SDL.h` / `SDL_mixer.h` restent nécessaires aux oracles desktop/geometry et ne sont pas déplacés. Aucune TU de production compilée ni fonctionnalité modifiée; aucun gain RAM/flash ni **nouveau PASS CYD** revendiqué. Documentation seulement après ce PASS, CI HEAD final à vérifier avant fusion.

---




---

<a id="record-9e2a4637e890df16"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:789`

## SDL-F33 — le shim SDL est un oracle hôte, plus une source firmware : CI PASS (15 novembre 2026)

[PR #345](https://github.com/Kharn27/DoomRPG-RE/pull/345), [milestone](MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md). Base réelle `main=c69844364118a56b30503065aeed95fbfea70a27` après #344. `ESP32/src/esp32_sdl.cpp` déplacé **blob-identique** dans `ESP32/test/oracles/esp32_sdl.cpp` (Git SHA `b8385250706b8b5396c3f3808e5084ad1f318425`, renommage 0 ligne). Les tests SDL historiques exécutent encore le vrai shim C++ ; le pré-script SCons rejette à présent sa réapparition dans `src` et la disparition de l'oracle, deux erreurs testées par le faux projet adversarial. Les filtres PlatformIO restent fail-closed, les headers SDL hôte ne sont pas supprimés. **CI code `713ee11b2224e0d2d5d086c0de162b722f5d3dd1` : [run 43758021712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43758021712), 172/172 SUCCESS** dont quatre firmware, dual-build parité C/C++, ELF/compiledb. Aucune fonction de production compilée changée, aucun gain RAM/flash ni PASS matériel nouveau revendiqué. Commit(s) suivant(s) documentaire(s) seulement ; vérifier la CI finale avant fusion. Prochain audit séparé : headers SDL host-only.

---




---

<a id="record-a747f897b5423b3f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:795`

## SDL-F32 — ancien BMP SDL déplacé en oracle hôte : PASS CI, sans changement firmware (15 novembre 2026)

[PR #344](https://github.com/Kharn27/DoomRPG-RE/pull/344), depuis `main=cdf990cff2d94d5b70b7fbbc2d999cb46d15237a` après fusion LCD-C2 #343. Deux blobs Git historiques inchangés sont sortis des répertoires de production : `ESP32/src/esp32_bmp.cpp` → `ESP32/test/oracles/esp32_bmp.cpp` (`88a62dfdd3d4fbb2c991dba4d480d4596834563c`) et `ESP32/include/esp32_bmp.h` → `ESP32/test/oracles/esp32_bmp.h` (`f896aa522c6c1cbf3d38852cadc086331f98405a`). L'ancien décodeur SDL_RWops était **déjà exclu** depuis F22 ; les exclusions PlatformIO restent fail-closed. L'oracle F22 exige les deux fichiers hors src/include, les blobs exacts et le lecteur natif PAK. Le contrôle F-B7 est préservé. **CI source `da7cb3e6093f9bf71b275fb7990284fbe281270b` : [GitHub PR run 43755597549](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43755597549), 172/172 SUCCESS**, hôte + les quatre builds PlatformIO + dual-engine + ELF. Aucune TU native compilée ni propriétaire PAK modifié, aucune performance ou RAM gagnée revendiquée, **aucun PASS matériel nouveau**. Suite : déplacement séparé du shim SDL host-only, qui possède davantage de tests historiques. Détails : [oracles README](test/oracles/README.md).

---




---

<a id="record-749f20fcfbfc67cb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:807`

## Architecture #340 — R-A2b PASS classic CYD ; `esp-cyd-inverted` CI PASS/optique en attente (15 novembre 2026)

[Milestone vérifié](MILESTONE_PR341_ARCH_RA2B_CYD_PASS_AND_PANEL_VARIANT.md), [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Vrai Serial `platformio-device-monitor-261115-174641.log` **1374 lignes/178492 B**, SHA256 `2cbc5418077fa6f1a1e8b15b6459b36e4f7de0e8b8051a9bff59c67149e0c5ba` : 48 `[RA2B] FRAME`, **10 priming exclus**, **38 post-READY/19 poses distinctes** sur nouvelle partie + LOAD, pas de panic/WDT, heap8 margin **28524/27712** et `shapeData/mediaTexels=NULL`. `backing=flash` sur 38/38 ; médianes total **85954 us**, présent **36664 us**, raw flash **5321 us** ; **aucune latence SD gameplay mesurée**. Golden metadata-only 19 poses, SHA256 `76661cf474c1d451d9df08f3d6d580e13694f8d76dacf4ef7733df72096c5ad0`, hors Git. Malwrath sprite322 réellement tué et **`dropRoll=3803b605`, byte bas `05<51` : pas de drop légitime RNG**, pas d'objet perdu. Nouveau **`esp-cyd-inverted`** : `invertDisplay(false)` seulement vs normal `true`, gamma/TFT/BGR/FB/touch/PAK inchangés ; compile standalone, RAM statique **80736 B identique**, flash **+32 B**. Code candidat `6b4360b76109c2d25f695df2cae73972c55731d3`, double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738809859)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738804223) **170/170 SUCCESS**. **Optique second CYD à tester ; parité desktop full-frame et C original PAK encore en attente.** CI post-documentation à confirmer ; pas de merge.

---



---

<a id="record-39b45fc0cc4ed47e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:830`

## Architecture #340 — PR #341 R-A1, oracle mural réel : PASS classic CYD (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [audit du contrat](ARCH_RA1_WALL_SPAN_AUDIT.md), [milestone matériel](MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md). Base exacte `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`, candidat test/code `6a9f4b384649259674e99d3ec82ecc29699be217`. **Tests hôte seulement** (aucun changement du firmware) : vrai `Render_SpanMode0` legacy contre `sampleWallSpan` + resolver natif réels, 2000 cas préexistants + 4098 comparaisons nibble, FNV `ae456812`, traversée 9 pixels/unroll, source successeur non adjacente ; doubles CI candidat [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698457010) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698451658) **166/166 SUCCESS** chacune.

**PASS matériel normal** `platformio-device-monitor-261115-103040.log` : 1997 lignes/240825 octets/SHA256 `fdce8c8f1e85f6f104c619e1239da4f39b0f459e42a41830c7f0922cb8859d2d`, unique POWERON_RESET, PSRAM0, PAK241, START intro→Entrance, HELP/OPTIONS thème INFERNO→CLASSIC, 9 dialogues fermés, 7 portes, 18 miniatures pickup complètes, combat Malwrath HP11→8→0 avec 3 ripostes au total, un drop def99 (cullé player-tile), EXIT ×2 et LOAD V11 slot04 5604 B. RAM marge heap8 **27892/27080 B**, largest8 **61428 B** en gameplay, deux `RESIDENTRESET released=18008 empty=1`, `shapeData=mediaTexels=NULL`, 25 `ALIVE` jusqu'à 133962ms, aucun panic/WDT. **14 `BOUNDARY-INLINE` bornés** : 10× logical15/actual40→actual68 et 4× logical49/actual112→actual116 ; **0 `NATIVEFRAME FAILED`**. Ces 14 logs ne mesurent pas le nombre de pixels frontière ; pas de SAVE neuf ni validation visuelle du drop. Aucune parité full-frame avec vrais assets : R-A2 reste à faire avant R-B. Après PASS : Markdown uniquement et CI post-doc, **ne pas merger sans demande**.

---




---

<a id="record-cf534a3abcaa3116"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:838`, `ESP32/DOCUMENTATION.md:813`

## SDL-F31 — Sound.h natif opaque : PASS réel sur classic CYD (15 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [milestone F31](MILESTONE_PR339_SDL_F31_SOUND_OPAQUE_PENDING_CYD.md), [F30 matériel](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md). Candidat F31 source `fbb949ca1b0733a998e9c2856494946bbe5dc1c3` (HEAD doc testé `d007a2b8a5889299d980a58e6b4c8c76fda85288`), `src/Sound.h` déclare `Mix_Chunk` sans importer `SDL_mixer.h` sur ESP32 natif ; hôte/oracle conservent l'import legacy, corps C inchangés, ABI C11 exacte. [CI PR #43629546936](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629546936) et [push #43629542251](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629542251) **SUCCESS 166/166** ; 513 TUs réels via GCC `.d` : zéro `SDL.h`, `SDL_Video.h`, `SDL_mixer.h` et `Z_Zip.h`; 3 firmwares et ELF SDL-free. RAM statique normale 80736 B, flash 860177 B.

**PASS Serial normal `esp32-cyd`** `platformio-device-monitor-261115-094251.log` (**1530 lignes, 176784 octets, SHA256 `c6a4a6bfac49c71d9deedaba34650af9f9edb7f0f4fb6f273f0616d24f98e6fa`**). Boot unique, PSRAM 0, SD/PAK 241, Options thèmes CLASSIC/INFERNO/PHOSPHORE et 4 sauvegardes config V3, intro → Entrance, gameplay/2 caisses/portes/6 dialogues/7 pickups, EXIT propre, LOAD V11 slot04 5604 B exact, Malwrath attaquant puis tué, drop natif Sm Medkit tile285 ramassé (inventaire 4→5), deuxième EXIT, deux `RESIDENTRESET empty=1` (+18008 B), deux `HEADROOM_OK` (margin8 27892/27080), `shapeData=mediaTexels=0` et dernier ALIVE 115631ms sans panics/WDT. **4 `BOUNDARY-INLINE` diagnostics connus**, aucune preuve de drop visible avant pickup et **pas de nouvelle écriture SAVE V11**. L'utilisateur a autorisé la fusion et la poursuite de l'audit SDL. Note : l'ancien paragraphe pré-test F31, s'il est retrouvé dans l'historique, est remplacé par ce PASS.




---

<a id="record-e565312eb6f8f117"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:848`

## SDL-F30 — fermeture réelle des includes SDL.h : PASS matériel CYD (14 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [milestone](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat testé `50f5356d2991ec703dd48d3381ffc3f28c8feb82`, base main `e74e53d1d7db0da5f09af1b72c085d7d4f0a7bf6`. Audit compiler `.d` de **171 TUs native ESP32/src × 3 profils = 513**, **zéro SDL.h / SDL_Video.h** direct/transitif ; fuite trouvée `engine_stubs.c -> Z_Zip.h -> SDL.h`, garde host/geometry uniquement, aucun corps C modifié, blob pré-F30 restitué exactement. CI finale [43598246206](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43598246206) **SUCCESS**, normal RAM statique 80736 B, flash 860177 B (+4 B F29).

**PASS Serial** `platformio-device-monitor-261114-193843.log` : 1998 lignes, 240652 B, SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab`. 1 POWERON_RESET, PSRAM 0, SD/PAK 241, HELP/BACK, START intro et 34116 B libérés, Entrance CRC `623f34e4` arena 14095 B, jeu complet portes/dialogues/ramassages/combats/2 chaînes MONSTER3GOAL, deux EXIT `RESIDENTRESET empty=1` (18008 B) et `SYSEXIT MENU-READY`, LOAD V11 slot04 5604 B restauré, config THEME V3 sauvegardée, deux `HEADROOM_OK` marge8 28092/27280, largest8 jeu 61428, `shapeData=mediaTexels=NULL`, `ALIVE` jusqu'à 220854 ms sans panic/WDT. Aucun nouveau SAVE V11 effectué. 8 `BOUNDARY-INLINE` connus, sans erreur. **Sur demande, continuer sur la même branche PR #339, ne pas merger**. Depuis création de F30, main a avancé via PR #336 thèmes (`40a36643efec2a49f733377f02dc033c189ebba6`), hors candidat testé.




---

<a id="record-674c9e3a68a64787"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:870`

## SDL-F27 — dix unités C gameplay sans SDL.h natif : PASS matériel classic CYD (13 novembre 2026)

[PR #335](https://github.com/Kharn27/DoomRPG-RE/pull/335), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone](MILESTONE_PR335_SDL_F27_NATIVE_GAMEPLAY_CYD_PASS.md). Base initiale vérifiée `0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca`, candidat logiciel **testé par l'utilisateur** `5644d7b06623bdb4a4b7fe53d4fd5e9a9ffcc857` profil normal `esp32-cyd`. Après le test, `main` a avancé par la PR HELP [#332](https://github.com/Kharn27/DoomRPG-RE/pull/332) à `17e46f3f2f8bdfe40207c37560d8ba7ff73ac135`. F27 a été rejouée **bit-à-bit sur les mêmes 10 blobs C guardés** depuis ce main (commit de replay `671853fc0b5ddc24e3c2734c964229e13eda83c7`) ; les ajouts de test CI sont portés sans effacer ceux de #332, puis **uniquement trois Markdown** documentent le PASS. Firmware testé inchangé dans ses dix sources F27 ; l'intégration avec le HELP plus récent relève de la nouvelle CI PR, ne pas l'appeler hardware re-testé.

**PASS Serial** `platformio-device-monitor-261113-230223.log` : 283290 octets / 2290 lignes, SHA256 `ce8e93a702b9721a7d9fec3df3df42ddb9b05ba06e26d7c00cfbdbf8b75636d8`. Un `POWERON_RESET` (ESP32-D0WD-V3, 4Mo flash, 0 PSRAM, PAK 241 entrées), HELP pagination/BACK, START + intro entière, 2 sessions Entrance dont LOAD V11 slot04 (5604B), 6 dialogues event + 1 standalone ouverts/fermés, 8× DOORANIM COMPLETE, 22× PICKUPMINI START/END, transformations de caisses, HUB/EXIT 2 fois, fingerprint stable `4c01eb2b`. **45× MONSTERACTIVESEQ COMPLETE**, **6× MONSTERRETAL COMMIT**, **6× MONSTERCOMBAT COMMIT dont 3 morts** (Malwrath sprite322 HP11→8→4→0, sprites279 et272), **5× MONSTER3GOAL COMMIT** du subtype4 réellement publiés (mais **aucun** `MONSTERMOVE COMMIT` générique). **2× HEADROOM_OK** margin8 28092/27280 B, largest8 gameplay 61428 B, **2× RESIDENTRESET released=18008 empty=1** ; 32× ALIVE jusqu'à 167978ms, dernier heap8=130560B / largest8=86004B ; shapeData/mediaTexels toujours `0x0`. Aucune panne, watchdog, panique ni reboot parasite.

Contexte : F27 ne modifie **aucun corps C**, seulement des guards autour des includes `SDL.h` (10 TUs), avec restauration Git blob originale exacte et vérification ABI C11 native/desktop/geometry. CI candidat avant rebase [push #43335084464](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335084464) et [PR #43335093544](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335093544) : **SUCCESS 162/162 chacune** ; ELF 3 profils zéro fonction SDL liée. La CI post-rebase+documentation doit aussi réussir avant merge. Drop monstre `def=99` créé, mais rendu `player-tile` cullé : visibilité du drop non prouvée. `NATIVEFRAME BOUNDARY-INLINE` reste un diagnostic connu ; SAVE neuf, OPTIONS/audio matériel et loot rare non couverts. Les fichiers #332 HELP et les headers legacy restent leur propre frontière : pas de revendication SDL-free globale.

---




---

<a id="record-559c3ff03ce8cc03"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:904`

## SDL-F24 — trois sources C natives sans SDL.h direct : PASS matériel classic CYD (13 novembre 2026)

[PR #331](https://github.com/Kharn27/DoomRPG-RE/pull/331), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone détaillé](MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md). **Base réelle `main=3637922e7ca83147642d2db7c1a0c375b88515ac`**, **firmware flashé `bbe64b159b384722a503ac447dfc525391288130`** sur `esp32-cyd`. Trois **unités réellement compilées** `ESP32/src/esp_native_bsp_visibility.c`, `esp_native_first_frame.c`, `esp_native_gameplay_event_chain.c` n'importent `SDL.h` directement que pour host/desktop ou `DOOMRPG_ESP32_GEOMETRY_ORACLE` ; les corps C sont bit-à-bit **inchangés** (3 blobs Git source reconstruits exactement : `1ad4039d8bdf39afec5e9d502a4228a69201cafb`, `2cf08c3317336b95c947a71bb9823ba179b96f0e`, `3052b6bb4a1134252e4f75fe70e5902b1ca1276f`). Oracle F24 compile/exécute `DoomRPG.h`/`Render.h` natifs en C11 sans SDL.h ; l'oracle F18 historique reconstitue le pré-F24, **correction Python seulement**. CI firmware testé **[push #43298475911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298475911) et [PR #43298489473](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298489473) : SUCCESS 159/159 chacune**. Trois builds + compiledb confirment les trois TUs C compilées, vieux shim/BMP exclus, **zéro fonction SDL liée dans les trois ELF**. Flash/RAM statique **inchangés depuis F23** : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776 ; aucun gain dynamique attribué à F24.

**PASS matériel normal** : `platformio-device-monitor-261113-000408.log`, **1690 lignes / 195989 octets**, SHA256 `470b73fc89c38f34f8c3bfeaeda1e93f46923a933c040e107da723dfbc9488a7`. Un seul `POWERON_RESET` ; ESP32-D0WD-V3 rev3 240 MHz, 4 Mo flash, **0 PSRAM**, SD+PAK 241 entrées, framebuffer 160×120 RGB565 38400 B ; HELP scroll/BACK, START→intro complète→Entrance (`/intro.bsp`, CRC `623f34e4`), caisse transformée en armor shard, portes/dialogues/ramassages, premier **HUB EXIT confirmé et retour MENU_MAIN**, LOAD V11 slot04 **5604 B** avec restauration exacte map/player/scripts/lines/automap/topology/monster-state/positions/activation/drops, deuxième session, Malwrath sprite322 **hp 11→7→3→0** avec 2 ripostes et mort affichée, deuxième **HUB EXIT confirmé et MENU_MAIN**. **2× `HEADROOM_OK`** marges heap8 **28092/27280 B**, largest8 jeu **61428 B** ; **2× `RESIDENTRESET released=18008 empty=1`** et **2× `SYSEXIT MENU-READY`** ; **2× `ENGINESESSION READY`** avec `shapeData=0x0 mediaTexels=0x0`. **5 dialogues OPEN (dont un standalone) / 5 CLOSE**, **5× DOORANIM COMPLETE**, **16× PICKUPMINI START/END**, **3× MONSTERCOMBAT COMMIT**, **2× MONSTERRETAL COMMIT**, **1× MONSTERDROP COMMIT def92** ; la matérialisation graphique de ce drop est **cullée par la case joueur** (2× RENDER-CULL) : apparition à l'écran non prouvée. **17× ALIVE**, dernier gameplay uptime **89718 ms** (`heap8=84584 largest8=61428`). Aucune panique/WDT/reset secondaire/`fail=SPRITES`/`SETTLE-FAILED`/`DEATH-REDRAW-FAILED`. `NATIVEFRAME BOUNDARY-INLINE` 4× et coordonnées anormalement grandes du projectile Malwrath sont des diagnostics connus antérieurs et **ne sont pas corrigés par F24**. **OPTIONS, NOTE, SAVE neuf, drop rare defTile=100 et audio matériel non couverts**. Après hardware PASS, uniquement trois fichiers Markdown de documentation, aucun changement au firmware flashé ; revalider CI post-doc avant merge, puis repartir du SHA exact de `main` post-fusion pour auditer le SDL restant.

---




---

<a id="record-25a4a4430e2a9f95"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:912`

## SDL-F23 — Sound.h natif libéré de SDL.h transitif, PASS matériel classic CYD (12 novembre 2026)

[PR #330](https://github.com/Kharn27/DoomRPG-RE/pull/330), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone complet](MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md). Base exacte `main=b0690500662e3ec05e65eb16617efb374029a818`, **firmware testé `86f2f22ecf5ebe3f01cc054682b5a530951d5558`**. Le header **ESP32** `include/SDL_mixer.h` n'importe désormais `SDL.h` que pour les builds host/geometry-oracle, et non pour `DOOMRPG_ESP32` firmware normal/bringup/trace : il ne fournit que `typedef struct Mix_Chunk Mix_Chunk;`. `Sound.h`, `Sound_t`, `engine_stubs.c`, audio natif silencieux, RNG, V11, allocations, BSP, PAK, framebuffer et gameplay sont **inchangés** ; aucun impact sur l'ABI desktop. Test hôte F23 reconstruit le blob Git original du mixer `0f41248cbbb6ecd27e7de86305bb51b479fcc76a` et compile/exécute les **vrais** `Sound.h`/`DoomRPG.h` avant/après en C11 pour native, host, geometry : `SoundChannel_t=24B/align8`, `Sound_t=304B`, offset volume 280, autres offsets identiques. **CI firmware testé** [push #43293111129](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293111129) et [PR #43293193308](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293193308) **SUCCESS 158/158 chacun**, trois firmwares, compiledb, oracles historiques et ELF avec zéro fonction SDL liée. Flash / RAM statique **inchangés** vs F22 : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776, pas de gain heap8 imputable.

**PASS matériel normal** `platformio-device-monitor-261112-210204.log`, 1674 lignes / 189168 octets, SHA256 `e619fa7e12ca0acef4a8e2a597bac07906b91c75618d81139400c9e3f06abe3f`. ROM `POWERON_RESET` unique, ESP32-D0WD-V3 240 MHz / 4 Mo flash / 0 PSRAM, SD/PAK 241, framebuffer 160×120 RGB565 38400 B ; HELP scrolle jusqu'au bas puis BACK ; intro complète puis Entrance ; caisse transformée en armor shard, portes, dialogues opcode 8/26 + dialogue autonome, pickups et mini-animations ; premier HUB→EXIT→MENU_MAIN ; LOAD V11 slot04 5604 octets restores map/world/monster/topology/drops ; combat Malwrath sprite322 `hp=11->0`, mort visuelle et XP ; second HUB ouvert, EXIT **armé sans confirmation finale dans la capture**. **2× `HEADROOM_OK`** marges heap8 28092 / 27280 B et largest8 61428 B ; **1× `RESIDENTRESET released=18008 empty=1`**, **1× `SYSEXIT MENU-READY`**, 2× `ENGINESESSION READY` avec `shapeData=0x0 mediaTexels=0x0` ; **3× DIALOG OPEN/CLOSE**, **6× DOORANIM COMPLETE**, **11× PICKUPMINI START/END**, **1× MONSTERCOMBAT COMMIT**. `ALIVE` stable jusqu'à uptime **154572 ms** (`heap8=84624 largest8=61428`) en session LOAD. Aucune exception, reset secondaire, watchdog, erreur d'allocation, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED`. `NATIVEFRAME BOUNDARY-INLINE` 10× déjà connu hors F23. Pas de visite OPTIONS, pas de NOTE, rare drop `defTile=100`, aucun drop matérialisé dans cette capture (roll Malwrath sans drop), pas de SAVE neuf, ni audio matériel validé. **Ne pas affirmer deuxième EXIT complet**. Après ce PASS, code testé figé et **modification docs-only** ; CI post-doc puis fusion autorisée explicitement. Pour la suite, auditer les véritables includes SDL compilés à partir du SHA main post-merge plutôt que présumer SDL-free.

---




---

<a id="record-43674574292e4a9f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:932`

## SDL-F21 — frontière Zone C native, PASS matériel classic CYD (12 novembre 2026)

[PR #328](https://github.com/Kharn27/DoomRPG-RE/pull/328) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base exacte vérifiée `main=fcc79365fa278af013183031396181a46eede940`. **Firmware normal `esp32-cyd` validé sur le CYD : `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee`**, même C/H firmware que le commit initial `abac0c91f1ae43295e69b8ec81bc9ebe7c4da8fe` (correction intermédiaire uniquement oracle hôte F19). Dans `engine_stubs.c`, l'include direct `SDL.h` ne s'applique plus à `DOOMRPG_ESP32` hors oracle geometry ; quatre signatures `Z_Malloc/Z_Calloc/Z_Realloc/Z_Free` passent par `DOOMRPG_ZONE_CALL`, vide en natif et historiquement `SDLCALL` ailleurs via `src/Z_Zone.h`. Les **corps C libc, allocations, durée de vie, ordre de destruction, RNG, V11, framebuffer et PAK restent inchangés**. Les oracles F12/F16/F19 remontent exactement aux anciennes sources ; nouveau test F21 compare deux **blobs Git exacts** (`engine_stubs.c=b4c23e282db3a16f8afad3cb4c1170524cba2199`, `Z_Zone.h=4a78d541f8da06f226090c89b8f5e00516e15828`, CRLF) et exécute les vrais wrappers C natif et desktop. **CI firmware testé :** [push #43251295021](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251295021) et [PR #43251308717](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251308717), **SUCCESS 156/156 chacun** ; builds normal, bringup, trace, compiledb, ELF. Tailles identiques à F20 : normal flash 859757 B / RAM statique 80736 B, bringup 882541 / 80880, trace 877909 / 80776, **sans inférence sur la RAM dynamique**.

**PASS matériel réel** : `platformio-device-monitor-261112-180431.log` (**1940 lignes, 240652 octets, SHA256 `d9cbac1253a64f6e37f04f06020fe9dc53ec0855cc17db35d25879adf8e221a5`**). Capture ROM unique `POWERON_RESET`, ESP32-D0WD-V3 240 MHz, flash 4194304 B, PSRAM 0, SD et PAK 241 entrées, framebuffer logique RGB565 160×120 38400 B. HELP (scroll+BACK), OPTIONS→BACK, START→intro complète→`/intro.bsp` Entrance, mouvements/rotations et caisses/loot, dialogues EV_DIALOG 8 et EV_DIALOGNOBACK 26 avec reprise NEXTSTATE 19, portes animées, HUB→EXIT, puis LOAD V11 slot04 **5604 B** depuis MENU_MAIN→RESUME et second HUB→EXIT. Comptages : **6 DIALOG OPEN et 6 CLOSE**, **7 DOORANIM COMPLETE**, **16 PICKUPMINI START et 16 END**, **7 MONSTERCOMBAT COMMIT**, **5 MONSTERRETAL COMMIT** (dont Malwrath sprite322 et autres monstres). Deux drops dynamiques **def=92**, dont un `RENDER-CULL reason=player-tile`; aucun `CATALOG-PRIME`/defTile=100 rencontré.

**RAM et frontières de vie** : **2× `HEADROOM_OK`**, marges heap8 **28092/27280 B**, plus grand bloc heap8 **61428 B** en jeu ; **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=4c01eb2b`**, **2× `ENGINESESSION READY`** avec `shapeData=0x0 mediaTexels=0x0`, ainsi que toutes les transitions observées. Aucun panic, Guru, watchdog, OOM, `fail=SPRITES`, `SETTLE-FAILED` ni `DEATH-REDRAW-FAILED`. Diagnostics déjà connus, hors F21 : **9× `NATIVEFRAME BOUNDARY-INLINE`** et grandes coordonnées de projectiles `MALWRATHPROJECTILE` (bit haut), sans panne du parcours. Ce log ne valide pas NOTE, le rare drop defTile=100, la production d'une nouvelle sauvegarde ni l'audio (backend différé). Ne pas annoncer SDL-free : des ABI de transition subsistent et seront inventoriées sur le vrai main après fusion.

**Gel de validation :** C/H firmware identique au commit soumis au test `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee` ; **seuls fichiers Markdown autorisés après le PASS matériel**, puis CI finale et fusion demandée explicitement par l'utilisateur. [Milestone détaillé](MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md).

---




---

<a id="record-69aef9f7f5d30cba"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:944`

## SDL-F20 — 8 includes SDL.h réservés aux oracles hôte : PASS matériel classic CYD (12 novembre 2026)

[PR #327](https://github.com/Kharn27/DoomRPG-RE/pull/327), suivi [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base vérifiée : `main=fad993ad983c3b9cb337624021ae2a09ceade7d2` (SDL-F19 fusionné). **Firmware effectivement soumis au test : `1a7fd9d56b3bc045490088ec8df4ec7285c9f97e`**, branche `agent/esp32-sdl-f20-native-leaf-header-decoupling`. Huit fichiers C (`esp_doomrpg_process_rng.c`, `esp_native_gameplay_combat_math.c`, `esp_native_gameplay_player_state.c`, `esp_native_rng_replay_guard.c`, `esp_native_gameplay_monster_movement_probe.c`, `native_wall_lru_cache.c`, `native_sprite_lru_cache.c`, `esp_legacy_prerender_startup.c`) conservent désormais leur `#include <SDL.h>` **uniquement sous `#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)`**, pour les compilations historiques hôte/desktop/oracle ; l'include est absent des trois profils firmware ESP32. Aucune autre ligne des huit corps C, ABI, allocation, taille de propriétaire, rythme ou comportement n'a changé. Le test `sdl_f20_native_leaf_header_host.py` reconstruit exactement les 8 anciens blobs Git ; l'oracle historique `root_j3_prerender_owner_host.py` normalise seulement le nouveau préfixe avant comparaison. **[CI #43228759664](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43228759664) SUCCESS**, tests hôte et 3 environnements PlatformIO avec contrôles ELF et ressources.

**PASS matériel normal `esp32-cyd`**, log `platformio-device-monitor-261112-155525.log` (**2164 lignes ; SHA256 `1926fc6920234ea6b03a054dd65880a076692a84ef958c7de073caedac5a9d66`**). Capture ROM `POWERON_RESET`, ESP32-D0WD-V3 dual core / 4 Mo flash / PSRAM=0, PAK 241 entrées. HELP avec défilement puis BACK, OPTIONS→VIDEO et luminosité 100→75→25→100 persistée SD puis BACK, START→intro complète→`/intro.bsp` Entrance, mouvements+rotations fluides, portes animées, caisse transformée et ramassages d'armure/medkit/munitions/extincteur, dialogues EV_DIALOG 8 et EV_DIALOGNOBACK 26 avec reprise `EV_NEXTSTATE 19`, HUB puis EXIT. Deux chargements du checkpoint V11 **slot04 5604 B**, l'un depuis le menu principal et l'autre depuis HUB en session (nettoyage du résident avant la reconstruction). Malwrath sprite322 exécuté/abattu deux fois, dont une mort `hp=3->0` avec `[MONSTERDROP] COMMIT ... def=91 tile=284 visible=1`; ce drop `def=91` est **cullé au rendu car situé sur la case joueur** (`RENDER-CULL reason=player-tile`), donc **ne valide pas** l'apparition graphique d'un drop hors case joueur. Projectiles Malwrath et ripostes sans défaillance de rendu observée.

**RAM et nettoyage prouvés par Serial :** `[RAMBUDGET] ... HEADROOM_OK` **3 fois**, marges heap8 `27892/27080/27080 B`, `largest8=61428 B` en jeu ; `[RESIDENTRESET] released=18008 empty=1` **3 fois** (2 EXIT et 1 LOAD depuis HUB), `[SYSEXIT] MENU-READY frame=4c01eb2b` **2 fois**, no SAVE write ; `[ENGINESESSION] READY` **3 fois** avec `shapeData=0x0 mediaTexels=0x0`, idem aux transitions. Un seul `POWERON_RESET`, aucun panic, watchdog, OOM, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED` dans cette capture. Les diagnostics `NATIVEFRAME BOUNDARY-INLINE` et coordonnées projectile `1073743xxx` sont antérieurs à F20 ; ce milestone ne les modifie pas. Le log ne teste **ni EV_NOTE exécuté, ni drop rare `defTile=100` (pas de `CATALOG-PRIME`), ni SAVE neuf, ni l'audio**. Ne pas déduire de gain RAM ou de résolution du bug rare de ce retrait d'include ; seuls équivalence et non-régression des parcours testés sont établies.

**Politique de clôture :** code firmware testé gelé au commit cité ; après PASS, **documentation seulement** avant fusion. Poursuivre SDL-F21 exclusivement depuis le vrai SHA du `main` *post-fusion* et recenser d'abord les derniers consommateurs de l'ABI SDL dans les propriétaires natifs. Il faut préserver les oracles desktop et les invariants mémoire.

---




---

<a id="record-23620d04d1e372b8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:956`

## SDL-F19 — propriétaires de rectangles natifs + NOTE autonome : PASS matériel classic CYD (12 novembre 2026)

[PR #326](https://github.com/Kharn27/DoomRPG-RE/pull/326) / [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base vérifiée **`main=6da2f1932f482284cd38f9a7c4d0744ffca5328b`**, firmware validé sur CYD `08bd4280b797b1fb9681bd46b7bb8a5c31a390ff`. Dans quatre propriétaires C (`engine_stubs.c`, `native_main_menu_actions.c`, `native_main_menu_options_action.c`, `native_main_menu_touch_layout.c`), **8 mentions locales `SDL_Rect` → `EspNativeRect`**, type C strictement identique déjà défini par `typedef EspNativeRect SDL_Rect`, aucune mutation de layout ni d'ABI. `esp_native_gameplay_note_prefix.c` perd son `#include <SDL.h>` direct inutile (libc explicite). Les autres TUs gardent le shim SDL pour les types transitifs des headers legacy, sans suppression risquée. Oracles historiques F12–F18 recalés **uniquement en normalisant les noms de types pour reconstituer les anciens blobs et empreintes FNV**, test F19 dédié `sdl_f19_native_rect_types_host.py` vérifiant cinq blobs Git et parité C11 size/align/offset/pointeurs. **CI #43224974050 SUCCESS, 154 étapes / 3 profils PlatformIO** ; commits de réparation CI après premier jalon source : tests seulement, aucun changement supplémentaire au firmware C.

**PASS matériel environnement normal `esp32-cyd` :** `platformio-device-monitor-261112-141920.log` (1711 lignes), boot `POWERON_RESET`, ESP32-D0WD-V3 / 4 MB flash / PSRAM=0, PAK 241 entrées ; HELP (scroll et retour), OPTIONS (aller/retour), START→INTRO complète→/intro.bsp Entrance, dialogue EV_DIALOG 8 et EV_DIALOGNOBACK 26, script reprise NEXTSTATE 19, caisse+armure et autres pickups, porte animée et secret, nouvel extincteur (dialogue d'aide), HUB→EXIT puis LOAD V11 slot04 (5604 B), combats Malwrath sprite322 + autres monstres et retours gameplay/HUB→EXIT. **Deux `[RAMBUDGET] ... advisory=HEADROOM_OK`**, marges `heap8=28092/27280 B` ; `largest8=61428 B` en jeu ; **deux `[RESIDENTRESET] released=18008 empty=1`** et **deux `[SYSEXIT] MENU-READY frame=4c01eb2b`**. `[ENGINESESSION] READY` deux fois avec `shapeData=0x0 mediaTexels=0x0`, également NULL sur transitions menus ; aucun `fail=SPRITES`, `SETTLE-FAILED`, panic, watchdog, reset secondaire ni OOM dans le log. Source/structure/render gameplay propriétaires inchangés par F19, aucune baisse de RAM attribuée au renommage.

**Limites strictes :** le chemin `MONSTERDROP CATALOG-PRIME` introduit en SDL-F18 n'est toujours pas déclenché matériellement : zéro drop dynamique dans ce log, donc bug rare `defTile=100` **non prouvé résolu**. Aucune commande NOTE n'a été rencontrée (`[NOTE]` absent), le retrait d'include NOTE est couvert par CI/host et par régression des modules chargés, pas par une exécution NOTE réelle. Aucun test prétendu sur toutes cartes, audio, ni nouveau SAVE. Après ce log le code firmware est **gelé** ; ajout documentaire seulement avant fusion.

---




---

<a id="record-a79713f2bcf07a50"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:966`

## SDL-F18 — alias SDL d'allocation et catalogue drop visible : PASS parcours matériel (12 novembre 2026)

[PR #325](https://github.com/Kharn27/DoomRPG-RE/pull/325), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base `main=a806b1b8fd25a9ece520c7949f031fd52b896256`, **SHA du firmware testé `10c511afe378dba4e7491b5494bf066e2a4340f0`**. Dans six propriétaires natifs, **22 substitutions exactes** `SDL_malloc/calloc/realloc/free/strlen/memcpy` vers les fonctions libc identiques, sans modifier leurs paramètres ou les états possédés ; `SDL.h` retiré seulement de la source PAK autonome (les autres le gardent pour des types ABI). Oracle hôte `sdl_f18_native_alloc_libc_host.py` sur six blobs pré-F18 exacts, équivalence C11 chaînes intro et lecteur PAK, et CI trois firmwares **[SUCCESS #43215171928](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43215171928)**.

**Correction ciblée déclenchée par le log précédent** `platformio-device-monitor-261112-125434.log` : la mort du Malwrath créait un drop dynamique `defTile=100`, suivi de `[TURNFRAME] DIAG fail=SPRITES` et de redraws refusés, sans panic/reboot. Le renderer natif précharge maintenant dans le **catalogue compact** (depuis PAK, avant son ouverture par le rendu) la ressource d'un drop visible absente de l'inventaire BSP initial. Aucun `shapeData`, `mediaTexels`, ZIP runtime, atlas global, ou mutation RNG. Un test hôte indépendant `native_monster_drop_catalog_host.py` contrôle cache absent/existant, variante CROSS, échec/retry et absence de mutation propriétaire. **L'origine catalogue reste une hypothèse diagnostique non prouvée par ce premier log.**

**Test réel normal `esp32-cyd` :** `platformio-device-monitor-261112-134932.log` (2022 lignes), démarrage ROM `POWERON_RESET`, 4 Mo flash / PSRAM=0 / PAK=241 ; HELP→BACK, OPTIONS/VIDEO→BACK, START/intro complète/Entrance, plusieurs dialogues, portes, caisse et pickups puis HUB→EXIT, LOAD V11 slot04 (5604 B), Malwrath sprite322 11→7→3→0 et un autre monstre sprite279 abattu ; **deux drops dynamiques `defTile=92`** (slots 2 et 3), premier **ramassé** au tile285 avec `Got Armor Shard`, deuxième non ramassé avant EXIT. Mort du Malwrath : `[MONSTERCOMBAT] FRAME ... settle-idle ... presented=1`, `DEATH-FRAME presented=1`, expiration HITFX `presented=1`. **Aucun `fail=SPRITES`, `SETTLE-FAILED`, WDT, panic ni reboot en cours de session**. **2× `[RAMBUDGET] ... HEADROOM_OK`**, marges heap8 de **28092/27280 B** ; `largest8=61428` dans le jeu ; **2× `[RESIDENTRESET] released=18008 empty=1`**, **2× `[SYSEXIT] MENU-READY frame=4c01eb2b`** ; invariants `shapeData=0x0 mediaTexels=0x0` aux frontières observées.

**Limite critique :** le nouveau préchargement `CATALOG-PRIME` pour un sprite dynamique absent, notamment `defTile=100`, **n'a pas été exercé matériellement dans ce second log** : les deux drops 92 utilisaient une ressource déjà cataloguée. PASS de non-régression F18 sur le parcours joué et du traitement de drops 92 ; **pas de PASS du bug rare def100 ni d'assurance sur tous les niveaux**. Conserver une vérification ultérieure lors de l'apparition naturelle du cas, sans forcer les tirages RNG. Après ce log, le code firmware est gelé ; cette entrée est docs-only.

---




---

<a id="record-c31ceb0148c376d5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1002`, `ESP32/DOCUMENTATION.md:927`

## SDL-F16 — dernières fermetures SDL factices retirées, PASS classic CYD (11 novembre 2026)

[PR #320](https://github.com/Kharn27/DoomRPG-RE/pull/320), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base exacte `main` **`e432ffa7ff09d8332a286896dcb4a138a62aa024`**, tête firmware+tests validée **`0a19c57bb824aff644bd6c3c024d2d9662ae40d9`**. Production **un seul fichier** `ESP32/src/engine_stubs.c` : suppression du dernier `#include "SDL_Video.h"` desktop de cette TU, des deux appels no-op `SDL_CloseAudio(); SDL_Close();` après `DoomRPG_FreeAppData(doomRpg)` dans `DoomRPG_Error`, et de leurs deux fonctions vides. Log/formatage fatal, `DoomRPG_FreeAppData` (Root-J6 owner/menu→render→canvas), `exit(0)`, `SDL_Rect`/types réellement consommés, SD/PAK, renderer, GPIO/touch, game, audio intent silencieux et desktop `src/SDL_Video.h` **inchangés**. Aucune fermeture audio réelle supprimée (corps vides). Tests hôte : inverse **whole-file Git blob pré-F16 `d20b081200a75226d88a7b5279142eab178fd508`** indépendamment confirmé, **5 vrais corps C fatals old/new compilés `-Werror` : sortie strictement identique, teardown once-only avant `exit(0)`**, **4096 cas Root-J6**, oracles historiques F12–F15 chaînés, **359 sources natives** et les **3 ELF** sans fermetures no-op. CI de tête [push #43092970321](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092970321) et [PR #43092980150](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092980150) : **SUCCESS, 150 étapes chacun** ; builds normal **859317B flash / 80736B RAM statique**, bringup **882049/80880**, trace **877441/80776** ; flash **−4B** vs F15, RAM statique identique, aucun gain heap/performance runtime prétendu. Le premier run CI a révélé une assertion ancienne F12 sur l'include ; elle vérifie maintenant le passé via l'inverse F16, sans modifier de nouveau le firmware.

**Matériel CYD normal `esp32-cyd` PASS**, source Serial **`device-monitor-261111-211704.log` (1471 lignes, 167370B)** : trois `ALIVE` d'une séquence précédente puis **un POWERON_RESET** et un seul démarrage ; ESP32-D0WD-V3 240MHz dual-core, flash 4MB, **0 PSRAM**, SD 240MiB, PAK 241 entrées, framebuffer 160×120×2 **38400B** (présentation 320×240). Options→Video→Back→Options→menu, Help natif 112 lignes **six PAGE-DOWN**→menu exact **FNV 1945fafa**. Intro complète, `INTRODISP READY recovered=34116B`, `/intro.bsp` Entrance CRC `623f34e4`, arena compact **14095B**, `FRESH-VISIBLE` ; quatre dialogues scripts (`opcode=8/26`) + un dialogue standalone d'arme (**5 OPEN / 5 CLOSE**), notes non testées, **4 `DOORANIM COMPLETE`**, **12 `PICKUPMINI START` et 11 END**, dernière miniature démarrée juste avant HUB→EXIT, non terminée car sortie volontaire ; caisse transformée/loot, arsenal et axe, combat Malwrath **1 `MALWRATHPROJECTILE CLEAR`, 1 `MONSTERRETAL COMMIT`, puis 1 `MONSTERCOMBAT COMMIT` et drop loot**. **EXIT→MENU→LOAD V11 slot04 (5604B, tous états et coordonnées restaurés)→`RESUME-VISIBLE`→EXIT→MENU**. **2 `HEADROOM_OK`** : heap8 margins **28468 / 27656B** ; DMA **69428 / 68616B**. **2 `RESIDENTRESET released=18008 empty=1`**, **2 `SYSEXIT MENU-READY frame=1945fafa`** ; **13** mentions `shapeData=0x0 mediaTexels=0x0`, aucun panic/Guru/WDT/abort/ERROR/FAILED. Quatre messages `NATIVEFRAME BOUNDARY-INLINE` préexistants non fatals. Le test physique n'a **pas** forcé le chemin `DoomRPG_Error`, OOM ou toutes les cartes ; les 5 cas C donnent la preuve directe du chemin fatal, Serial ne contient pas de SHA de l'image (attribution par contexte flash).

**Statut : matériel PASS, firmware figé**, documents seulement post-test. Rapport : [`MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md`](MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md). Après CI finale et fusion explicite, repartir du vrai SHA de main, auditer `ESP32/include/SDL.h` et ses typedefs actifs/consommateurs sur les trois profils ; **ne pas annoncer “SDL-free” sans inventaire compilé complet**. ZIP runtime interdit, `shapeData/mediaTexels` NULL maintenus.

---




---

<a id="record-68f12e4703abbac1"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1020`, `ESP32/DOCUMENTATION.md:945`

## SDL-F14 — miroir vidéo SDL inerte retiré, PASS CYD (11 novembre 2026)

[PR #318](https://github.com/Kharn27/DoomRPG-RE/pull/318), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base main exacte **`7cd69d5ab4b14e955ed3748a1f93115f8c217c38`** après F13 #317, firmware candidat testé **`03e184c7aca5e9b37bc1fd79f346ef4289378513`**. Un seul fichier C de production `ESP32/src/engine_stubs.c` : retrait de **`SDLVideo_t sdlVideo`**, getter **`SDL_GetVideo`** et init vidéo vide **`SDL_InitVideo`**. Propriétaire natif `PlatformVideo` et framebuffer unique intacts ; **`SDL_Close`** du fatal, `SDL_InitAudio/CloseAudio`, `fluidSynth`, `SDL_Rect`, types/prototypes `src/SDL_Video.h`, `SDL.h`, PAK, gameplay et root inchangés. Oracle hôte exact `sdl_f14_video_mirror_host.py` restitue le **blob Git intégral pré-F14 `de49f01a5883b6c3d8cc2616e0902fe28716b161`**, indépendamment confirmé via GitHub ; **359 sources/headers** scannés et **3 ELF** sans les 3 symboles ; oracles F13/F12 inversent F14 avant l'historique. CI candidat [push #43082985063](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43082985063) et [PR #43083061290](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43083061290) **SUCCESS**, trois builds et compiledb/ELF : normal **859321B flash / 80736B RAM statique**, bringup **882053B / 80880B**, trace **877445B / 80776B**. Retrait -8B flash normal/trace vs F13, aucun gain RAM dynamique prétendu.

**PASS matériel normal `esp32-cyd`, log `device-monitor-261111-202334.log` (1528 lignes, 180854B)** : log commence par une ligne ALIVE précédant reset, puis **une séquence POWERON_RESET** complète sans autre reboot ; ESP32-D0WD-V3 240MHz dual-core / 4MB flash / **0 PSRAM**, SD **240MiB**, PAK **241** ; framebuffer **160×120×2 RGB565 / 38400B**, `Render=108 Game=0 Canvas=36`. Options→VIDEO→THEME **1→0**, luminosité **50→100%**, deux persistences SD-v3 et BACK ; START→INTRO→`INTRODISP READY` récupération **34080B**→Entrance `/intro.bsp` CRC32 **623f34e4**, arena **14095B** et session native ; **2 DIALOG OPEN / 2 CLOSE**, **4 DOORANIM COMPLETE**, **12 PICKUPMINI START / 12 END** ; MENU/EXIT→LOAD V11 **slot04 5604B**→RESUME-VISIBLE, **3 MONSTERRETAL COMMIT** + **3 MALWRATHPROJECTILE CLEAR** et MONSTERCOMBAT non-létal puis létal→MENU/EXIT. **2× HEADROOM_OK**, marges heap8 **28268/27456B**, DMA **69228/68416B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, **13× shapeData/mediaTexels NULL** ; **aucun panic, Guru, WDT, abort, [ERROR], [FAILED]**. Un `[NATIVEFRAME] BOUNDARY-INLINE` diagnostique préexistant, non fatal. **HELP non exercé dans ce log** ; le chemin fatal/OOM, d'autres maps et un benchmark A/B ne sont pas prouvés matériellement ; Serial ne contient pas d'empreinte SHA firmware, attribution du candidat par contexte de flash. **Après ce test, uniquement documentation**. [Rapport complet](MILESTONE_PR318_SDL_F14_VIDEO_MIRROR_CYD_PASS.md).

---




---

<a id="record-2d7c6f9a25f19108"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1036`, `ESP32/DOCUMENTATION.md:961`

## SDL-F12 — libc des propriétaires root/layout, PASS sur vrai classic CYD (11 novembre 2026)

[PR #315](https://github.com/Kharn27/DoomRPG-RE/pull/315), audit [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Candidat F12 hardware** `8228cd503b693e01813c89d2fc408966e46ac574` basé sur le vrai `main=b46049fc15ccafd817abc5235e745dd07920acf0` après Root-J6 #314. Un seul TU firmware modifié : `ESP32/src/engine_stubs.c`, 3 `SDL_malloc` → `malloc`, 6 `SDL_free` → `free`, 7 `SDL_memset` → `memset` et import `<string.h>`. La garde Root-J6 `doomrpg==NULL || doomrpg!=doomRpg` et l'ordre de libération Menu→Render→Canvas restent inchangés ; `SDL.h`, `SDL_Video.h`, `SDL_Rect`, `SDLVideo_t`, `sdlVideo` et ABI vidéo conservés. Même taille, heap, ressources PAK, rollback, framebuffer et gameplay. Oracle `sdl_f12_engine_stubs_libc_host.py` : **Git blob pré-F12 intégral** restauré `47783298dfcc4824585ef6fbd733ade6a1d5402b`, vérifié indépendamment ; empreintes historiques Root-J5/J6/Render/Canvas préservées, harnais C **4096 essais**. CI **push #43076366303 et PR #43076378039 SUCCESS** : host, normal/bringup/trace et ELF ; normal **859321 B flash / 80736 B RAM statique**, bringup **882053/80880**, trace **877445/80776**.

**PASS matériel** `device-monitor-261111-192453.log` (**1783 lignes / 205807 octets**, un `POWERON_RESET` avec une ligne ALIVE héritée au début) : ESP32-D0WD-V3 240 MHz 4 MB sans PSRAM, SD 240 MiB / PAK 241 entrées, `mappings.bin` 8392 B / payload 8376 B, framebuffer partagé 160×120 RGB565 38400 B. Options→VIDEO→THEME 0→1 persisté, Help 112 lignes avec pagination aller/retour puis BACK ; START→INTRO/INTRODISP libérant **34080 B**→/intro.bsp Entrance (CRC32 **623f34e4**, arena **14095 B**), gameplay avec **5 DIALOG OPEN/CLOSE** (une standalone), **4 DOORANIM COMPLETE**, **14 PICKUPMINI START/END** ; EXIT→LOAD **V11 slot04 5604 B**→reprise avec **3 MONSTERRETAL COMMIT et 3 MALWRATHPROJECTILE CLEAR**→EXIT. **2 HEADROOM_OK**, marges heap8 **28268/27456 B**, DMA **69228/68416 B** ; **2 RESIDENTRESET released=18008 empty=1** ; **2 SYSEXIT MENU-READY** frame `e687f0c7`; **13 observations `shapeData=0x0 mediaTexels=0x0`** ; zéro panic/Guru/WDT/abort. **11 `NATIVEFRAME BOUNDARY-INLINE` non fatals**, diagnostics anciens. SHA du binaire non imprimé ; attribution du PASS au commit flashé selon utilisateur, pas authentification cryptographique. Le scénario fatal/OOM et des cartes non parcourues restent hors champ, pas de mesure comparative runtime. **F12 + Root-J6 conjointement validés physiquement** pour ce parcours ; après le log, **documentation seulement**. [Milestone complet](MILESTONE_PR315_SDL_F12_ENGINE_STUBS_LIBC_CYD_PASS.md).

---




---

<a id="record-96dce24b0b1b6ae5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1044`

## PR #314 — Root-J6 : teardown fatal avec identité processus contrôlée, PASS matériel (11 novembre 2026)

[PR #314](https://github.com/Kharn27/DoomRPG-RE/pull/314), [audit Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat flashé attribué à **`0d14cb81d502d7d659e31cc1a0327169716ab3e3`** sur `main=d819cf41884a8635253c24aa817ae2cf53b5854b` (firmware SHA **non imprimé** dans Serial). `DoomRPG_FreeAppData(doomrpg)` refuse désormais `doomrpg==NULL` ou `doomrpg!=doomRpg` et relaie ce même pointeur à la libération native du Canvas plutôt que relire le global. Ordre fatal **Menu→Render→Canvas**, nettoyage des owners et identité 1 B préservés. Un seul fichier de production modifié : `ESP32/src/engine_stubs.c`, deux remplacements bornés ; pas de nouvelle allocation, de modification world, gameplay, SD/PAK, framebuffer, SDL ou audio. Harnais `root_j6_fatal_teardown_owner_host.py` : restitution stricte du blob Git précédent **`cb5105f498161d2ce4f4679f4edb84435e7cb68a`**, extraction/compilation C réel `cc -Werror`, **4096 cas** avec roots correct/étranger/nul/non initialisé, présence/absence des trois owners, ordre exact et pas de double-free. Gardes Root-I/J5 et build adaptés pour imposer la nouvelle identité. CI candidat [PR #43071720850](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071720850) et [push #43071710278](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071710278) **SUCCESS** (tests host, 3 PlatformIO, ELF).

**PASS matériel ciblé** `device-monitor-261111-190156.log` (**1666 lignes / 194236 octets**, une ligne ALIVE pré-reset, un POWERON_RESET) : ESP32-D0WD-V3 240MHz 4MB, PSRAM=0, SD 240MiB / PAK 241, CORE `Render=108 Game=0 Canvas=36`, LAYOUT / PRERENDER / RENDERSTART (FB 160×120 38400 B) / CONFIGMAP (mappings.bin 8392 B / payload 8376 B) / MENU prêts ; HELP 0→35/BACK, OPTIONS/VIDEO/LUMINOSITÉ 75→100 persistée/BACK, intro 50ms et `INTRODISP READY` +34080B, Entrance, gameplay/dialogues/portes/pickups, HUB→EXIT→LOAD **V11 slot04 5604 B**→gameplay avec 4 ripostes Malwrath→EXIT, puis HELP/BACK. **3 DIALOG OPEN/CLOSE** (dont 1 standalone), **4 DOORANIM COMPLETE**, **11 PICKUPMINI START/END**, **4 MONSTERRETAL COMMIT / 4 MALWRATHPROJECTILE CLEAR**. **2× HEADROOM_OK**, heap8 margins **28268/27456 B**, DMA margins **69228/68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, **13× shapeData=mediaTexels=NULL**, 0 Guru/panic/WDT/abort, **5 BOUNDARY-INLINE** connus non fatals. Le parcours fatal/OOM n'a **pas été déclenché sur la carte** ; le contrat fatal proprement dit est couvert par le test C hôte, pas ce log.

**Concurrence SDL-F11** [#313](https://github.com/Kharn27/DoomRPG-RE/pull/313) : le vrai `main` est désormais `077e1890e1b567ce8abd7ebbe48e3ca517fae1a2`. Root-J6 réintégré au commit **`9ec7a5470216fc198d09ef87d78b60536f8136e3`** avec **cinq blobs code/tests J6 byte-identiques** au candidat hardware et workflow combinant gardes SDL-F11 + Root-J6. **Pas de PASS physique combiné J6+F11 revendiqué** : CI du SHA documentaire final obligatoire. Après le PASS J6, documentation uniquement. [Milestone détaillé](MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md).

---




---

<a id="record-9bb52f53495aecc3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1064`

## PR #312 — Root-J5 : layout à token processus explicite, PASS CYD (11 novembre 2026)

[PR #312](https://github.com/Kharn27/DoomRPG-RE/pull/312), [audit root #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat **`792c56f0d376010423aab1e3767efa7778926cc9`** basé sur `main=d41194ff2f3768d06269971dc5debeab512fd98f`, testé physiquement selon le flash utilisateur (SHA firmware non imprimé). `DoomRPG_startEngineLayout(root, report)` reçoit désormais un `DoomRPG_t*` explicite, refuse `root == NULL` puis transmet ce même token à `EspNativeEngineLayout_startupCanvas(canvas, root)`. Disparition des deux lectures de `doomRpg` dans LAYOUT, sans supprimer l'identité processus de 1 octet requise par les autres propriétaires, ni modifier allocations, assets, framebuffer, ordre de boot ou politique fail-closed. Garde C compilé : **4096 cycles/deux roots**, préconditions et idempotence ; restitution Git octet exacte des trois fichiers de production. CI initiale sur candidat [#43066936982](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43066936982) **SUCCESS**, normal **859321 B flash / 80736 B RAM statique** (vs Root-J4 −156/−32 B, non assimilable à un gain heap runtime).

**PASS CYD** log `device-monitor-261111-183021.log` (**1659 lignes / 192706 octets**) : un POWERON_RESET, ESP32-D0WD-V3 0 PSRAM, SD 240 MiB / PAK 241, CORE `Render=108 Game=0 Canvas=36`, LAYOUT READY (160×120, viewport 160×80), PRERENDER, RENDERSTART, CONFIGMAP, MENU ; OPTIONS→VIDEO/LUMINOSITE 100→25→100 persistée, HELP défilé puis BACK, START→intro→`INTRODISP READY` (+34080 B)→Entrance→gameplay, dialogues, portes, loot, HUB→EXIT→LOAD V11 slot04 5604 B→gameplay/Malwrath→EXIT. **5 dialogues OPEN/CLOSE**, **4 DOORANIM COMPLETE**, **13 PICKUPMINI START/END**, **3 ripostes Malwrath COMMIT et 3 projectile CLEAR**. **2× HEADROOM_OK** marges heap8 **28268 / 27456 B**, DMA **69228 / 68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **13 confirmations `shapeData=mediaTexels=0x0`**, aucun Guru/Panic/WDT/abort. **8 `NATIVEFRAME BOUNDARY-INLINE` connus non fatals** ; `fail-closed` est descriptif des chemins différés. Ce test ne prouve ni OOM ni identité binaire du flash, ni un test hardware conjoint de SDL-F10.

Pendant le test, SDL-F10 [#311](https://github.com/Kharn27/DoomRPG-RE/pull/311) a avancé `main` à **`64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5`**. Root-J5 est réintégré au commit **`03c348af903d0f26c750eb632b67813cbf1276b6`** sur ce vrai main, avec les **neuf blobs code/tests J5 identiques** au candidat flashé et le workflow combinant Root-J5 + SDL-F10. Cette intégration est **une preuve de conservation des fichiers J5, pas un second PASS matériel combiné** ; exiger CI finale du HEAD documentaire. Après test, modifications Root-J5 limitées à la documentation. [Milestone détaillé](MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md).

---




---

<a id="record-34d45ab732166585"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1074`

## PR #311 — SDL-F10 : trois imports SDL supprimés des unités natives, PASS CYD (11 novembre 2026)

[PR #311](https://github.com/Kharn27/DoomRPG-RE/pull/311), [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat physiquement flashé **`6289dc9b7862f475ed635009820026a661f8bfc1`** depuis `main=1bae29431a1b88afbb21ef4d961e852fc9199dbb` après SDL-F9 ; le SHA du firmware **n'apparaît pas sur Serial**. Uniquement trois `#include <SDL.h>` supprimés de `esp_doomrpg_image_resources.c`, `esp_native_startup.c`, `native_first_frame_render_wrappers.c` : aucun changement de comportement/alloc/pixel/PAK. Test F10 de restitution complète source FNV **2ec88848/f7991d5e/303ff885**. Harnais image C1 corrigé pour compiler avec le vrai define natif ESP32 ; protection desktop/oracle F5/F6 maintenue. CI sur candidat [push #43063752695](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063752695) et [PR #43063761798](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063761798) **SUCCESS**, normal **859313 B flash / 80736 B RAM statique** (inchangés F9) ; bringup et trace OK.

**PASS matériel** `device-monitor-261111-181543.log` (**1770 lignes / 206899 octets**, deux ALIVE pré-reset), 1 POWERON_RESET ESP32-D0WD-V3 sans PSRAM, SD 240MiB, PAK 241, `RENDERSTART READY`, Options→Video→Theme 0→2 sauvegardé, HELP scroll jusqu'à 35→BACK, introduction 50ms puis `INTRODISP READY` +34080B, Entrance / gameplay. **5 dialogues OPEN/CLOSE** (dont 1 standalone), **5 DOORANIM COMPLETE**, **17 PICKUPMINI START/END**, **1 Malwrath riposte COMMIT et projectile CLEAR**, HUB→EXIT→LOAD **V11 slot04 5604B**→EXIT. **2× HEADROOM_OK** marges heap8 **28268/27456 B**, DMA **69228/68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **13× shapeData/mediaTexels=NULL**, zéro panic/Guru/WDT/abort ; 12 BOUNDARY-INLINE connus non fatals. Aucun FAIL opérationnel : mentions `fail-closed` documentent chemins deferred. **Gel code testé, post-test docs-only.** [Milestone détaillé](MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md).

**Concurrent Root-J4** #310 fusionné : vrai `main=d41194ff2f3768d06269971dc5debeab512fd98f`; F10 réintégré dessus via code commit `6678913b735f85db614cc9b1338dacfb770f34d2` en conservant les 7 fichiers de code/tests byte-identiques et en fusionnant le workflow Root-J4+F10. **Ce log ne démontre pas l'intégration conjointe physiquement** ; CI combinée indispensable. Suite SDL : audit des derniers imports actifs du vrai main en famille bornée, pas d'ABI globale.

---




---

<a id="record-75d2d70d7f2e06c4"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1124`

## PR #304 — SDL-F6 : clavier/RWops desktop-only dans DoomRPG.h, PASS matériel (11 novembre 2026)

[PR #304](https://github.com/Kharn27/DoomRPG-RE/pull/304), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat code `4df00a407967d57b816e8249c22544f9e1b1dfba` sur base exacte `main=5d92d2236ef00a6175a8bbdc40c986e16f87ceea` (SDL-F5 fusionnée). Prototypes legacy `DoomRPG_getEventKey` et `DoomRPG_setBind` avec `Uint8*` et famille `File_read*/File_write*` avec `SDL_RWops*` masqués sur ESP32 normal/bringup/trace ; desktop et géométrie-oracle conservent signatures exactes. `DoomRPG_setDefaultBinds` conservé ; `esp_doomrpg_process_clock.c` n'inclut plus `SDL.h`. Le lecteur `esp_doomrpg_image_resources.c` reste blob-identique au précédent `main`, après échec puis correction d'un test hôte comparant exactement le corps historique du lecteur. Nouveau test hôte C 3 profils ; CI finale [push #43044492017](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044492017) et [PR #43044479877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044479877) **SUCCESS** (oracles, compilations normal/bringup/trace, audit ELF/compiledb). Aucun gain mémoire ou flash runtime attribué.

**PASS matériel ciblé** log normal `device-monitor-261111-162601.log` (1603 lignes / 186272 octets ; SHA firmware absent du Serial) : vrai POWERON_RESET ESP32-D0WD-V3 sans PSRAM, PAK 241, `Render=108 Game=0 Canvas=36 Total=641`, OPTIONS/VIDEO→BACK, HELP 0→28/112→BACK, START/intro/Entrance, **9 NATIVEIMAGE DECODE/ADOPT**, **5 DIALOG OPEN/CLOSE**, **13 PICKUPMINI START/END**, **4 DOORANIM COMPLETE**, **2 MONSTERRETAL COMMIT et 2 MALWRATHPROJECTILE CLEAR**, HUB→EXIT→LOAD V11 slot04 5604 B→EXIT, **2× HEADROOM_OK** marges heap8 **28436/27624 B**, DMA **69396/68584 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, invariants `shapeData=mediaTexels=0x0` 13×, aucun panic/Guru/WDT/abort. Sept diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus non fatals. Pas de comparaison A/B ni test matériel d'erreur fatale/OOM ; **post-test code SDL-F6 gelé, docs-only**. Le `main` a ensuite avancé via Root-J1 #303 ; réintégration requiert CI combinée, sans nouveau PASS matériel inventé.

---




---

<a id="record-e74685534583cb7e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1140`

## PR #298 — Root-I : Canvas sans back-pointer DoomRPG, PASS matériel (11 novembre 2026)

[PR #298](https://github.com/Kharn27/DoomRPG-RE/pull/298) : `DoomCanvas_t::doomRpg` supprimé sur les 3 profils ESP32 (conservé desktop/oracle) ; root explicite dans constructeur/destroy/startup, transitions MENU/INTRO et `Esp32StoryFit`. **Code testé** `cd2d8c24d2c25dce2bd0ae7a623472fb9671fadc` sur base SDL-F3 `5898ba058253965d2de45234051131a65e47b525` ; [CI #43017011943](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017011943) SUCCESS (3 firmwares, host/ELF, 360 sources et 4096 cycles de durée de vie). **Log CYD `device-monitor-261111-150840.log` : 1704 lignes / 196811 octets**, POWERON_RESET, PSRAM=0, PAK 241, **Engine structs Render=108 Game=0 Canvas=36 Total=641 B** (Canvas 40→36 B). OPTIONS→HELP 0→28/112→START/INTRO avec hand/StoryFit/texte et dispose (+34116 B), Entrance, 9 images indexed, 6 dialogues OPEN/CLOSE, 4 portes COMPLETE, 12 miniatures START/END, 3 ripostes Malwrath avec 3 projectile CLEAR, HUB→EXIT→LOAD V11 slot04 5604 B→EXIT. **2× HEADROOM_OK** (marge heap8 **28436/27624 B**, DMA **69396/68584 B**), **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY FNV=3721ecf7**, `shapeData=mediaTexels=NULL` à 13 frontières, aucun panic/Guru/WDT/abort ; 7 BOUNDARY-INLINE connus non fatals. **PASS matériel ciblé**, SHA firmware absent du Serial, pas de benchmark A/B. Après fusion SDL-F4 #299, réintégration Root-I sur `main=2638820fdd1f4b8ea087690d5ffb450d90be63d4` au SHA `0f2cec89b3345998375d39644aa727853e4ed481` : **20 blobs Root-I inchangés**, workflow CI Root-I + SDL-F4 ; intégration à vérifier en CI, pas de nouveau PASS matériel revendiqué. **Post-test code Root-I gelé : docs-only.** [Rapport détaillé](MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md). Suite Root-J : audit du singleton identitaire `DoomRPG_t` / global `doomRpg`, sans suppression brusque de l'ABI.

---




---

<a id="record-eecf771854228261"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1146`

## PR #299 — SDL-F4 : types natifs locaux, PASS matériel classic CYD (11 novembre 2026)

[PR #299](https://github.com/Kharn27/DoomRPG-RE/pull/299), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), code testé `54831f480ef5587f4be87823dbb81fc94b7d97be`, base exacte `main=5898ba058253965d2de45234051131a65e47b525`. Les locaux `SDL_Rect` de présentation et `SDL_Texture*` de ressources deviennent `EspNativeRect` et `EspNativeTexture*` ; `SDL_Video.h` retiré de ces deux adaptateurs. **`SDL.h` est conservé volontairement pour les types de `DoomRPG.h` ; aucune migration globale ABI.** Aucun changement `PlatformVideo_present`, framebuffer 160×120 RGB565, entrée PAK, alloc map-wide ou cadence. [CI #43015398875](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43015398875) **SUCCESS** : 7 fonctions/1600 opérations RGB565, tests images/native owner, trois builds, zéro symbole SDL lié et shim non compilé. Normal **859361 B flash / 80768 B RAM statique**, *identique à F3+Root-H*.

**PASS matériel** `device-monitor-261111-131641.log` (**1634 lignes / 190105 B**, SHA firmware absent) : vrai reboot ESP32 sans PSRAM, PAK 241, thème CLASSIC→PHOSPHORE persisté, HELP jusqu'à 56/112, intro+Entrance, 9 NATIVEIMAGE DECODE/ADOPT, 9 dialogues OPEN/CLOSE dont standalone Fire Ext, 3 portes, **8 ramassages et 8 miniatures START/END**. Premier **EXIT via HUB**, puis **LOAD V11 slot04 5604 B**, 3 ripostes Malwrath et **mort du joueur → DEATHMENU MAIN** : deux chemins de sortie distincts, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**. **2× HEADROOM_OK** marges heap8 **28232/27420 B**, DMA **69192/68380 B**, `shapeData/mediaTexels=0x0` à 13 frontières, aucun panic/Guru/WDT/abort. 4× `BOUNDARY-INLINE` connus/non fatals ; pas de benchmark A/B ni test physique de tous formats BMP. **Post-test docs-only**. [Rapport détaillé](MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md). Prochaine frontière : audit headers/ABI transitoire SDL sans toucher aux propriétaires natifs.

---




---

<a id="record-9369e9c700b43a69"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1154`

## PR #300 — SDL-F5 : Image_t texture native, PASS matériel ciblé (11 novembre 2026)

[PR #300](https://github.com/Kharn27/DoomRPG-RE/pull/300), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat code `0c0d9b0bb4169e1c3e0da17525c1876fb436a45d` sur `main=2638820fdd1f4b8ea087690d5ffb450d90be63d4`. Sur ESP32 normal/bringup/trace, `Image_t::imgBitmap` est un `EspNativeTexture*`, desktop/oracle conservent `SDL_Texture*` ; header du bridge sans `SDL.h`, adoption des buffers indexed sans recopie, allocation/rollback et géométrie ABI inchangés. [CI push #43021707258](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021707258) et [CI PR #43021716978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021716978) SUCCESS : trois builds, tests véritables layouts C et images, 0 symbole SDL lié. Normal 859361 B flash / 80768 B RAM statique (identique SDL-F4 ; aucun gain revendiqué).

**PASS CYD ciblé** `device-monitor-261111-153931.log` (1623 lignes, 193787 octets, SHA firmware absent du Serial) : POWERON_RESET ESP32-D0WD-V3 sans PSRAM, PAK=241, `Render=108 Game=0 Canvas=40 Total=645 B`, OPTIONS→VIDEO→THEME→BACK, START/intro/Entrance, **7 `NATIVEIMAGE DECODE/ADOPT`**, **5 dialogues OPEN/CLOSE**, 16 miniatures START/15 END observés (dernière peut dépasser la capture), 3 ripostes Malwrath et 3 projectiles CLEAR, EXIT→LOAD V11 slot04 5604 B→EXIT, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, **2× HEADROOM_OK** (marges heap8 28232/27420 B, DMA 69192/68380 B), 13 vérifications `shapeData/mediaTexels=0x0`, aucun panic/Guru/WDT/abort ; 6 diagnostics `NATIVEFRAME BOUNDARY-INLINE` déjà connus, non fatals. **Réserve d'intégration :** le firmware du log précède Root-I #298 fusionné ultérieurement sur `main=7fc85592c0b8362d803a1b75884e9d7609d6c0a3` (Canvas 36 B) : ce log ne valide pas physiquement la combinaison. Après PASS, code SDL-F5 gelé, docs-only avant fusion ; intégration finale à vérifier par CI, sans nouveau PASS hardware inventé.

---




---

<a id="record-52d0d2246de1d1b3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1162`

## PR #297 — SDL-F3 : shim SDL non compilé, PASS matériel classic CYD (11 novembre 2026)

[PR #297](https://github.com/Kharn27/DoomRPG-RE/pull/297), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : candidat `504973472a0ad3f51ae53f3c7450efa056284a73` issu de `main=acdb4751963dc2cc68af457f776d895517b2fe0e`. Le TU `esp32_sdl.cpp` est exclu de `build_src_filter` (normal/bringup/trace), l'appel `Esp32Sdl_attachDisplay` est retiré du boot. L'ancien fichier reste uniquement oracle hôte ; les alias et headers SDL en source subsistent. Le chemin matériel `PlatformVideo_begin/present`, framebuffer 160×120 RGB565 et accès PAK restent inchangés. [CI #43011477981](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011477981) **SUCCESS** sur 3 profils, compiledb/ELF confirment aucun objet `esp32_sdl.cpp.o`, aucun symbole `Esp32Sdl_attachDisplay` ni `SDL_*` ; normal 859445 B flash / 80768 B RAM statique (vs F2 859921/80768 B, −476/0 B).

**PASS matériel ciblé** `device-monitor-261111-123300.log` (**1766 lignes / 204235 octets**, SHA firmware non imprimé) : vrai classic CYD sans PSRAM, **aucun `[SDL]` au boot**, PAK 241 entrées, OPTIONS→MAIN, HELP 0→49/112 et retour MAIN `1945fafa`, intro/Entrance, 9 DECODE/ADOPT indexed 4-bpp, **7 dialogues OPEN/CLOSE**, **7 portes COMPLETE**, 1 caisse, 14 pickups, miniatures **14 START/13 END dans le fichier**, riposte Malwrath 3 coups, EXIT→LOAD V11 slot04 **5604 B**→EXIT, **2× RESIDENTRESET released=18008 empty=1** et **2× SYSEXIT MENU-READY**. **2× HEADROOM_OK**, marges heap8 **28428/27616 B**, DMA **69388/68576 B**, `shapeData/mediaTexels=NULL` aux 13 frontières chacune, aucun panic/Guru/WDT/abort. 7× `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Pas de test d'orientation inverse, OOM/erreur fatale ni benchmark A/B ; après test **docs-only**. [Rapport détaillé](MILESTONE_PR297_SDL_F3_UNCOMPILED_SHIM_CYD_PASS.md). Suite : découpler les alias SDL restants de l'ABI source native.

---




---

<a id="record-43f79303fadb3e09"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1182`

## PR #296 — SDL-F2 : 0 fonctions SDL liées, PASS matériel classic CYD (11 novembre 2026)

[PR #296](https://github.com/Kharn27/DoomRPG-RE/pull/296), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `f5e05d02fd937c9f100f069e1c34b9e7abc9803c` basé sur `main=d11600e4caedbdb1f97c2196d3ae80f136cf8a3b`. Les 13 présentations de production passent directement par la passerelle native `Esp32PlatformVideo_present()` jusqu'au vrai `PlatformVideo_present()` inchangé, framebuffer 160×120 RGB565 unique et x2. [CI #43003863136](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43003863136) **SUCCESS** (3 profils + hôte + differential 1600 opérations) : **1→0 fonctions SDL liées**, 40→0 octets de corps symboliques SDL ; normal 859921 B flash / 80768 B RAM statique (vs F1+Root-G 860301/80792 B, deltas −380/−24 B de compilation, sans benchmark runtime). Le shim dormant, ses types et headers SDL restent à nettoyer dans un jalon suivant.

**PASS matériel** `device-monitor-261111-120752.log` (**1680 lignes / 193538 octets**, SHA firmware absent du Serial, attribution par parcours utilisateur) : ESP32-D0WD-V3 sans PSRAM, 241 entrées PAK, orientation NORMAL→INVERSE→NORMAL sauvegardée et thème 1→0, HELP jusqu'à la ligne 70/112 puis retour menu FNV `1945fafa`, intro et Entrance, 9 images indexed 4-bpp DECODE/ADOPT, 8 dialogues ouverts/fermés, 4 portes, 12 ramassages et miniatures équilibrées, 1 riposte Malwrath x3, HUB, EXIT → LOAD V11 slot04 (5604B) → EXIT ; **2× HEADROOM_OK** marges heap8 **28228 / 27416 B**, DMA **69188 / 68376 B**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY**, `shapeData/mediaTexels=NULL` aux frontières, aucun panic/Guru/WDT/abort. 10× `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Pas de test matériel exhaustif, ni preuve FPS/A/B. **Clôture docs-only**, code gelé après hardware PASS. [Milestone détaillé](MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md). Prochaine frontière : éliminer la compatibilité SDL en **source**, pas seulement les symboles liés.

---




---

<a id="record-f047477c3627e622"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1190`

## PR #294 — SDL-F1 : trois derniers services non graphiques SDL natifs, PASS CYD (11 novembre 2026)

[PR #294](https://github.com/Kharn27/DoomRPG-RE/pull/294) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat de code intégré avec Root-G #290 : `bba5947094d24a6d3c880a12699e2ee3c06351a4` (**SHA non imprimé dans Serial**), basé sur `main=2a50651fc6d56e311925a5efc026881f0296db59`. [CI intégrée #43000674341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43000674341) **SUCCESS**, normal/bringup/trace et ELF. **4→1 symbole SDL lié, 85→40 B**, ne reste que `SDL_RenderPresent`. `SDL_GetTicks` est remplacé par l'horloge ESP32 modulo 32 bits ; `SDL_GetError` par un diagnostic image natif ; `SDL_ShowMessageBox` par un diagnostic fatal Serial. Rendu/present/PAK/ZIP invariants préservés.

**PASS matériel ciblé** `device-monitor-261111-111223.log` (**1771 lignes, 205956 octets**) : vrai ESP32-D0WD-V3 PSRAM=0, 241 entrées PAK, OPTIONS/VIDEO luminosité **75→100%** persistée, HELP paginé 0→35/112 avec preview PAK, INTRO, Entrance, **9 DECODE/9 ADOPT indexed 4-bpp**, **7 dialogues ouverts/fermés**, **4 portes complétées**, **3 caisses**, **14 pickups** et **2 ripostes**, EXIT propre suivi d'un LOAD V11 slot04 **5604 B** et session reprise. **2× HEADROOM_OK**, marges heap8 **28204/27392 B**, DMA **69164/68352 B**, `largest8=61428` en session, **1× RESIDENTRESET released=18008 empty=1**, **1× SYSEXIT MENU-READY frame=e687f0c7** ; `shapeData=mediaTexels=NULL` aux frontières, aucun panic/Guru/WDT/abort. **7× NATIVEFRAME BOUNDARY-INLINE** connus/non fatals. Le deuxième EXIT n'est qu'armé à la fin du log ; aucun test d'erreur fatale/OOM matériel ni benchmark A/B. **Clôture docs-only**, après PASS aucune modification de code F1. [Rapport détaillé](MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md). Suite : retirer le dernier symbole lié `SDL_RenderPresent` avec présentations menu/intro/jeu et maintien strict du chemin `PlatformVideo_present()`.

---




---

<a id="record-92ecd0e8d7e72104"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1198`

## PR #290 — Root-G : dernier graphe d'owners desktop retiré, PASS CYD (11 novembre 2026)

[PR #290](https://github.com/Kharn27/DoomRPG-RE/pull/290) — code firmware normal attribué à `2c231a2f21e8557262bda65da369c6d1a94e287c` par parcours flash de l'utilisateur (**SHA non imprimé dans Serial**) après intégration du vrai `main=d22de91cf3372bc7a39366808d10fb1150d6c313` (SDL-D1/E1). CI push [#42915035756](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42915035756) + PR [#42915050802](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42915050802) **SUCCESS** avant test. Trois derniers pointeurs propriétaires `doomCanvas/render/menuSystem` déplacés de `DoomRPG_t` vers `EspNativeRootOwners_t` en BSS, racine native à identité statique (1 B) et **zéro allocation heap root**. Le déplacement d'owners n'est pas une économie équivalente de RAM globale ; framebuffer 160×120 RGB565 unique, pipeline `EspNativeTexture` et RNG native conservés ; ABI desktop/oracle préservée.

**Serial matériel** `device-monitor-261110-234935.log` (**2019 lignes**) : POWERON_RESET réel, ESP32-D0WD-V3, **PSRAM=0**, flash 4 MB, PAK 241 entrées ; `Engine structs: Render=112 Game=0 Canvas=40 Total=649 bytes`, `[CORE] DoomRPG used=0`, `[CORE] READY allocatedObjects=3 used=796`. START → intro → Entrance, **7 DECODE + 7 ADOPT** 4-bpp, mouvements/animations, 6 dialogues ouverts/fermés dont un weapon-help autonome, **4 portes animées COMPLETE**, **23 miniatures START/END**, tirs sur caisses/pickups, HUB → EXIT → LOAD V11 slot04 (5604 B) → session reprise, Malwrath avec **3× MEMBER-ATTACK-PROBE / 3× MALWRATHPROJECTILE CLEAR / 3× MONSTERRETAL COMMIT**, combat et second EXIT. **2× HEADROOM_OK**, marges heap8 **28404 / 27592 B**, DMA **69364 / 68552 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, menu final heap8=130872/largest8=86004. `shapeData=mediaTexels=NULL` aux checkpoints, aucun Guru/panic/WDT/abort ni erreur d'allocation observé. **9× NATIVEFRAME BOUNDARY-INLINE** connus, non fatals ; pas de lien causal Root-G établi.

**PASS matériel ciblé**, sans prétendre à un benchmark A/B ni à une couverture de HELP/OPTIONS, SAVE neuf, RETRY/PLAYERDEATH, erreurs/OOM ou formats 1/8-bpp sur ce log. Aucun changement de code autorisé après ce test sans nouveau flash ; clôture **docs-only**. Suite SDL : auditer les **quatre derniers exports SDL encore liés** (état SDL-E1 : 4 fonctions / 85 B) sur le vrai `main` post-merge et migrer une famille cohérente sans modifier `PlatformVideo_present()` prématurément.

---




---

<a id="record-e0d477efeb663d78"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1208`

## PR #291 — SDL-E1, primitives de dessin RGB565 natives : PASS matériel classic CYD (10 novembre 2026)

[PR #291](https://github.com/Kharn27/DoomRPG-RE/pull/291) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Le propriétaire `EspNativeTexture` reçoit couleur de dessin, clip partagé, rectangles pleins et lignes Bresenham ; 5 chemins DoomRPG de drawing passés en natif, tandis que `SDL_RenderPresent → PlatformVideo_present` reste inchangé. [CI finale #42905895343](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42905895343) **SUCCESS** (normal/bringup/trace, host pixel-oracle 320 cas + présentation 1600 cas, audits ELF) : **8→4 fonctions SDL liées, 442→85 octets symboliques** ; normal flash **859181→859145 B (−36)**, RAM statique **80792→80776 B (−16)** vs main après #289. Aucun gain heap8/latence/FPS revendiqué.

**Hardware** `device-monitor-261110-230846.log` (**2047 lignes / 243625 B**) : vrai classic CYD **PSRAM=0**, boot complet, intro + Entrance, 7 images packed 4-bpp DECODE/ADOPT, 9 dialogues ouverts/fermés, 8 portes animées complétées, 17 pickups mini START/END, 5 ripostes dont 3 triples attaques Malwrath (3× `MALWRATHPROJECTILE CLEAR`), deux morts de monstres, premier EXIT, LOAD V11 slot04 **5604 B**, second EXIT. 2× `HEADROOM_OK` marges heap8 **28416 / 27604 B**, DMA **69376 / 68564 B**, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY`, menu final heap8=130884/largest8=86004, `shapeData=mediaTexels=NULL` aux frontières, aucun panic/WDT. 8 diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals.

**OPTIONS/HELP** `device-monitor-261110-231208.log` (**168 lignes / 15463 B**) : Options→Video→Luminosité **50→75%** sauvée en config SD V3, retour Video/Options/main, HELP 112 lignes (pages testées de scroll 0 à 56, pas exhaustif), 2 images 4-bpp natives, preview PAK active, retour menu `frame=e687f0c7` / touch réarmé, heap8 stable avant/après HELP. **PASS matériel ciblé**, code testé attribué au parcours flash de #291 (pas de SHA firmware dans Serial). [Rapport complet](MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md). Après PASS : **docs-only**.

---




---

<a id="record-33ea8303b50575ad"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1218`

## PR #289 — SDL-D1, propriétaire texture/blit natif : PASS matériel classic CYD (10 novembre 2026)

[PR #289](https://github.com/Kharn27/DoomRPG-RE/pull/289) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Code testé attribué à `c4823b49831c58c12f7a7893a9719a7b03559d1b` par parcours utilisateur** (SHA non imprimé dans le Serial). D1 remplace le propriétaire SDL de texture, blit nearest-neighbor, modulation, clip et libération par `EspNativeTexture`, indices/palettes packed 1/4/8 bpp, adoption zéro copie, framebuffer unique 160×120 RGB565 ; `SDL_Texture`/`SDL_Rect` restent des alias ABI ESP32 provisoires. La CI [#42734310692](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42734310692) était **SUCCESS** sur la branche D1 avant flash : **11→8 fonctions SDL liées**, trois symboles `SDL_RenderCopy`/`SDL_SetTextureColorMod`/`SDL_DestroyTexture` retirés ; 1027→442 B de corps de symboles SDL liés. Firmware normal **859085→859321 B (+236)** et RAM statique **80768→80784 B (+16)** vs main SDL-C1 de départ ; pas d'économie RAM/ROM prétendue.

**Serial réel `device-monitor-261110-215526.log`** : 1653 lignes / 193771 octets, préambule de session antérieure suivi d'un POWERON_RESET complet ; ESP32-D0WD-V3, 4MB flash, **PSRAM=0**, PAK indexé 241 entrées ; **9 `NATIVEIMAGE DECODE` / 9 `ADOPT`**, images 4-bpp packed du menu, HELP, introduction et fonts. OPTIONS/VIDEO/THEME persistent (0→1), HELP paginé, START→intro→dispose→Entrance, 3 dialogues OPEN/CLOSE, 4 fins de porte animée, **12 `PICKUPMINI START` / 12 END**, HUB/EXIT, LOAD du checkpoint V11 slot04 **5604 B**, 3 attaques triples du Malwrath sprite322 avec `MALWRATHPROJECTILE CLEAR` 3× et `MONSTERRETAL COMMIT` 3×, `MONSTERCOMBAT COMMIT` 3× jusqu'à **11→7→3→0 PV**, drop dynamique, puis second HUB/EXIT.

**Invariants matériels** : 2× `RAMBUDGET RESERVE HEADROOM_OK` (marges heap8 **28188 / 27376 B** et DMA **69148 / 68336 B**) ; `largest8=61428` en jeu, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`**, menu final `heap8=130656 largest8=86004`, `shapeData=mediaTexels=NULL` aux frontières journalisées. Aucune ligne panic/Guru/abort/WDT. **7 `NATIVEFRAME BOUNDARY-INLINE`** non fatals déjà connus, à suivre séparément. Le cas 1/8-bpp, OOM, fatale modal et RETRY ne sont **pas** démontrés sur matériel, mais couverts partiellement en hôte. **PASS matériel ciblé D1**, sans preuve de performance A/B ni test exhaustif.

**Concurrence :** `main` a avancé avec Root-F #288 vers `317ca310ca4a2f6738cf975e13aced1b64338349` après le flash. Ce PASS couvre le code D1 testée, *pas automatiquement* la combinaison Root-F + D1 ; toute intégration doit conserver les propriétaires des deux jalons, passer CI recombinée avant fusion. [Milestone détaillé](MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md).

---




---

<a id="record-3a185a4beb69df36"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1230`

## PR #288 — Root-F, état natif et retrait des sentinelles : PASS matériel classic CYD (10 novembre 2026)

[PR #288](https://github.com/Kharn27/DoomRPG-RE/pull/288). **Code Root-F testé** `664b2614abd14c63903db838aadaf5aef57edbb2` (attribution par log, sans SHA imprimé) ; `DoomRPG_t` CYD **28→12 B**, les sentinelles `Game/Player` retirées et les états `graphSetCliping/imageMemory` déplacés vers propriétaires natifs **(+8 B BSS)** sans prétendre une économie nette de RAM. **Serial `device-monitor-261110-213725.log`** : 1612 lignes ; PSRAM=0, 241 fichiers PAK, `Engine structs ... Total=660`, `[CORE] DoomRPG used=28` (coût heap mesuré), START/intro/Entrance, dialogues/portes/caisses/loot, 2× EXIT, LOAD V11 slot04 5604B, 4 ripostes Malwrath avec projectile drainé, Malwrath éliminé 11→7→3→0 ; 2× `HEADROOM_OK` (marges8 28412/27600 B), 2× `RESIDENTRESET empty=1 released=18012`, 2× `SYSEXIT MENU-READY`, menu final heap8=130884 largest8=86004, `shapeData/mediaTexels=NULL`, aucun panic/WDT, 3 `NATIVEFRAME BOUNDARY-INLINE` non fatals connus. **PASS matériel ciblé**, sans test exhaustif, ni attribution automatique au firmware combiné.

Au cours de la validation, le vrai `main` a avancé via **SDL-C1 #287** à `01b4b82dfbecfdb1b857c34e4a6602a01d61c3f3`. Intégration en **`e32951b4141b1bf73af6f9614ef70a54daf82012`** avec adaptation bornée du compteur image dans le nouvel importer natif SDL-C1 et de sa fixture. Cette combinaison nécessite CI complète avant fusion ; le code Root-F hardware-testé ne doit pas changer hors cette intégration indépendante, tandis que les commits de clôture restent **docs-only**. [Rapport détaillé](MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md).

---




---

<a id="record-f75e9f10b2669edb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1238`

## PR #287 — SDL-C1, propriétaire BMP indexé natif : PASS matériel ciblé classic CYD (10 novembre 2026)

**Code intégré présumé flashé** `8f6c210fa973eaf2c35245134e665060e3d8ae4f`, basé sur le vrai `main=76d6bfbaa231a6bd725072d98e769c5e21635723` après intégration contrôlée des PR concurrentes #285/#286 (le Serial ne contient pas de SHA intégré, attribution suivant le parcours utilisateur). [PR #287](https://github.com/Kharn27/DoomRPG-RE/pull/287) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Migration de production réelle** : `DoomRPG_createImage` passe maintenant du PAK natif aux plages BMP indexées → indices packed 1/4/8 bpp + palette quantifiée → adoption **sans copie** dans le renderer compatibilité. Plus de BMP complet temporaire ni `SDL_RWops`, `SDL_Surface` ou `SDL_CreateTextureFromSurface` dans ce chemin ; framebuffer unique RGB565 160×120 inchangé, `shapeData/mediaTexels=NULL`, ZIP runtime interdit. Les tests hôte couvrent 1/4/8 bpp, orientations, pitch/padding, palette, magenta, OOM/rollback et pixels. **CI finale #42729427684 SUCCESS** : trois profils et audit ELF ; **19→11 fonctions SDL liées**, 8 sorties réellement du binaire, 1608→1027 octets de corps de symboles SDL. **Contre main exact sans C1** : taille binaire normal **859633→859085 o (−548)**, bringup **882173→881621 (−552)**, trace **877709→877189 (−520)** ; RAM statique PlatformIO **inchangée** sur les trois profils, pas de gains heap8/FPS prétendus.

**Serial réel** : nouveau POWERON_RESET ESP32-D0WD-V3, PSRAM=0, PAK 241 entrées, `[NATIVEIMAGE] DECODE/ADOPT` réussis sur **144×72 4-bpp 5184 o palette3** et **108×74 4-bpp 3996 o palette16** (tous deux key=1) ; `MAINBOOT READY`, heap8 menu=126028, largest8=86004. Extrait gameplay associé : déplacements, animations, combats, gibs, pickups, HUB/EXIT, `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY`, heap8 final menu=130872/largest8=86004 et invariants NULL, pas de panic/WDT observé. **PASS matériel ciblé 4-bpp et parcours observé** ; 1/8-bpp seulement testés sur hôte, pas de preuve exhaustive visuelle ou de pic heap. Les `NATIVEFRAME BOUNDARY-INLINE` déjà connus restent indépendants. Après ce PASS : **docs-only**, CI, fusion à la demande de l'utilisateur. [Milestone détaillé](MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md).

---




---

<a id="record-b35465455a289744"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1258`

## PR #284 — SDL-B7, décodeur BMP SDL 8-bit redondant retiré : PASS classic CYD normal (10 novembre 2026)

**Code candidat testé sur le matériel : `07578e7d2bd9fcd5b6638164c5775f1f50493f0d`**, base initiale `main=0828a245b36762ccb1797da615cf152ffabd5691`, [PR #284](https://github.com/Kharn27/DoomRPG-RE/pull/284), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Suppression ESP32-only de `SDL_LoadBMP_RW` 8-bpp et des helpers privés `rwSeek/readLe16/readLe32` (**4612 B de source shim**, pas de flash prouvé) ; `SDL.h` et gardes B5/B6 mis à jour. Le **vrai décodeur propriétaire `Esp32Bmp_LoadRW` packed 1/4/8 bpp** et `esp_doomrpg_image_resources.c` restent inchangés ; RWops, indexed textures, palette, blit/present, framebuffer et voie `DoomRPG_Error→SDL_ShowMessageBox` conservés. Nouveau garde sur **352 sources/headers** ; [CI push #42723462590](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723462590) et [CI PR #42723537286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723537286) **SUCCESS**, trois profils, **19 fonctions SDL liées**, **1608 B symboliques candidat** contre baseline SDL-A historique **1547 B** (diff global non imputable à B7).

**Serial `device-monitor-261110-005625.log` : 1942 lignes / 226829 octets, PSRAM=0, 7 décodages BMP + 7 adoptions de textures indexed packed 4-bpp ; START/introduction/Entrance, portes/dialogues/opcodes 8/26→19, ramassages/armes/HUB/EXIT ; LOAD V11 slot04 5604 B, Malwrath trois-tirs 2× avec PV joueur 34→26→19, deux attaques monstre dont mise à mort et drop, deuxième EXIT.** 144 actions QUEUE, 54 MOVE, 8× OPEN/8× CLOSE dialogue, **14× `PICKUPMINI START`/14 END**, **2× `HEADROOM_OK`** (marges8 28412/27600), `largest8=61428`, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** (FNV `3721ecf7`) ; `shapeData=mediaTexels=NULL` aux checkpoints, aucune panic/WDT. **11× `NATIVEFRAME BOUNDARY-INLINE`** (logical15×5/49×3/48×3), à suivre indépendamment sans causalité B7 prouvée. Aucun test du format BMP 1/8 bpp sur ce parcours (seul 4-bpp matériellement observé), ni OPTIONS/HELP/fatal volontaire/PLAYERDEATH-RETRY. **PASS matériel ciblé B7 ; commits post-test docs-only**, pas de gain ROM/RAM/FPS B7 revendiqué. [Milestone complet](MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md).

---




---

<a id="record-9e417d58f1e1fe39"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1266`

## PR #283 — SDL-B6 : six utilitaires SDL dormants retirés, PASS CYD normal (10 novembre 2026)

**Code candidat réellement testé** `240877d291615657c7d8e344ad514bce3fbd7ab1`, base initiale `main=91cdacae0ffd1856b57dc0b91d097f90ef71e01f`. [PR #283](https://github.com/Kharn27/DoomRPG-RE/pull/283) / issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Retrait seulement dans le shim/header ESP32 de **`SDL_SwapLE16`, `SDL_SwapLE32`, `SDL_RWwrite`, `SDL_LoadBMP` (wrapper chemin), `SDL_SetRenderDrawBlendMode`, `SDL_RenderClear`** : jamais liés aux ELF historiques/candidats. Les chemins actifs (BMP RW, RWops lecture, indexed 1/4/8bpp, textures/updates, rendering/present et le fatal `DoomRPG_Error → SDL_ShowMessageBox`) survivent ; le fichier propriétaire image n'est pas modifié. Test garde sur **352** fichiers natifs, **19 symboles SDL liés conservés**, baseline historique SDL-A 1547 B symboliques vs candidat 1586 B (comparaison globale, pas un delta B6). [CI push #42717122248](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717122248) et [CI PR #42717130955](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717130955) **SUCCESS** avant flash.

**Serial `device-monitor-261110-003400.log` : 2802 lignes / 342014 B, POWERON_RESET, `PSRAM=0`, framebuffer 38400 B, OPTIONS→BACK, HELP 112 lignes scroll 0→56 puis menu, START/intro/Entrance, portes, secret, dialogues, pickups, combats, EXIT, LOAD slot04 V11 5604 B, Malwrath trois ripostes triples et mort, autres combats/drop, deuxième EXIT.** 163 entrées input, 8 OPEN/8 CLOSE dialogue, 22× `PICKUPMINI START/END`, 10 ripostes COMMIT, 7 coups monstres COMMIT, 4 drops. **2× HEADROOM_OK** (marges8 28376/27564), **2× RESIDENTRESET empty=1** (18008 B libérés chacun), **2× SYSEXIT MENU-READY** (FNV `3721ecf7`), `shapeData/mediaTexels=NULL` aux checkpoints, aucun panic/WDT. **10 `NATIVEFRAME BOUNDARY-INLINE`** connus (logical15×7,49×3), à suivre distinctement. VIDEO, HELP scroll max105 et DEATH/RETRY non exercés dans ce rapport. **PASS matériel ciblé B6**, clôture docs-only ; **ne pas revendiquer de gain ROM/RAM/FPS**. [Rapport complet](MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md).

**Concurrence GitHub** : `main` a avancé avec Root-D #282 durant le test ; intégrer et valider logiciellement cette combinaison avant merge, sans l'assimiler à un nouveau test matériel.

---




---

<a id="record-d39e458558acbab2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1276`

## PR #281 — SDL-B5, façades clavier/simple message retirées : PASS CYD normal (9 novembre 2026)

**Code candidat testé selon parcours de flash utilisateur : `9e0c2d66243ff94e47efec97cfee31fdbb19c1f3`**, [PR #281](https://github.com/Kharn27/DoomRPG-RE/pull/281), base initiale `main=797406ad4d121b3bdf60e9513acc67d8ce9e36bd`. Retrait ESP32-only de **`SDL_GetScancodeName`** et **`SDL_ShowSimpleMessageBox`**, sans appel natif. **`SDL_ShowMessageBox` est conservé** : appel réel depuis `DoomRPG_Error` (`engine_stubs.c`), protégé par garde hôte. CI [push #42547816894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547816894) et [PR #42547821100](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547821100) **SUCCESS** ; garde 350 fichiers et audits ELF : même jeu de **19 symboles SDL liés** avant/après (1548 B candidat vs 1547 B ancien SDL-A) ; aucune économie RAM/ROM/FPS isolée attribuée.

**Log `device-monitor-261109-233353.log` (1547 lignes / 188056 B) : boot ROM complet, `PSRAM=0`, framebuffer 38400 B partagé, START/intro/Entrance, portes/caisses/pickups/dialogue opcode26→19, premier EXIT ; HELP 112 lignes jusqu'à scroll 105 et retour ; LOAD V11 slot04 (5604 B), Malwrath sprite322 trois ripostes triples HP 34→28→21→16, trois coups joueur HP ennemi 11→7→3→0, second EXIT. **2× `HEADROOM_OK`** (marges8 30788/29976), **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `shapeData/mediaTexels=NULL` aux checkpoints, aucune panic/WDT. **Six `NATIVEFRAME BOUNDARY-INLINE`** connus, sans régression B5 démontrée. Ni OPTIONS/VIDEO, ni death/RETRY, ni erreur fatale volontairement exercés ; la préservation de `DoomRPG_Error→SDL_ShowMessageBox` est prouvée statiquement. **PASS matériel ciblé B5** ; code figé, clôture uniquement documentation. [Rapport complet](MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md).

**Attention à l'intégration** : `main` a avancé pendant le test. La CI code historique et le PASS matériel ne suffisent pas à affirmer que les changements concurrents de `main` ont été testés physiquement ensemble. Une nouvelle CI de combinaison est nécessaire avant de déclarer un état logiciel intégré vert.

---




---

<a id="record-d294df0353c78fe6"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1306`

## PR #276 — SDL-B3, contour de rectangle et integer-scale inutilisés retirés : PASS CYD (9 novembre 2026)

**SHA du code flashé selon parcours utilisateur : `d7151e59fa6a02792aceb9a10aa17f89e60efde7`**, [PR #276](https://github.com/Kharn27/DoomRPG-RE/pull/276), base `main=99179777b227c3738f3bc6f72359f81e621ec511`. Retrait de deux entrées dormant dans le shim SDL ESP32 : `SDL_RenderDrawRect` et le no-op `SDL_RenderSetIntegerScale`, leurs prototypes, sans toucher au dessin actif, indexed 1/4/8 bpp, `PlatformVideo`, PAK, gameplay ou desktop. Garde strict **350** sources/headers + audit ELF qui prouve leur absence **dans le candidat comme dans l'ancien baseline SDL-A**, 19 symboles SDL liés inchangés, RAM statique suivie inchangée. [CI push #42542096950](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542096950) et [CI PR #42542138823](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542138823) **SUCCESS** ; pas de gain RAM/flash/FPS attribuable affirmé.

**Log matériel normal `device-monitor-261109-020247.log` : 1432 lignes, 174227 octets**, débute à uptime 15 s (boot initial non capturé). OPTIONS/VIDEO, HELP 77 lignes page ±, START/intro/Entrance, portes 275, dialogs 8/26 et resume 19 (dont event60 et snapshot topologie), crate/pickups/Fire Ext, EXIT, LOAD V11 slot04, Malwrath sprite322 et **3 ripostes triples drainées / 4 tirs du joueur → mort ennemi**, puis second EXIT. **2× `HEADROOM_OK`** (margins8 52040/51228), **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `largest8=86004` en jeu, dernier `heap8=154508` au menu, `shapeData=mediaTexels=NULL`, sans panic/WDT. **Sept diagnostics `NATIVEFRAME BOUNDARY-INLINE`** présents ; pas imputés au patch ni preuve de parité parfaite. **PASS matériel pour le périmètre**, commits post-test **docs-only**. [Rapport matériel détaillé](MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md).

---




---

<a id="record-95fe8cb1d4e0dfad"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1314`

## PR #274 — SDL-B2, retrait ancien pattern de démo SDL : PASS CYD normal (9 novembre 2026)

**Code de la PR envoyé au flash : `e0b19cd96bc2a053b86cf2a22cbf2889722bf9e2`**, [PR #274](https://github.com/Kharn27/DoomRPG-RE/pull/274), base `main=392173acc21878dfbbb45fa92100c4ae42d4c34d`. Retrait strict de `Esp32Sdl_showTestPattern`, `SDL_RenderDrawCircle`, `SDL_RenderDrawFillCircle`, du prototype et du dernier appel masqué derrière `DOOMRPG_ESP32_SCREEN_DIAGNOSTICS=0` ; **aucune opération active SDL (1/4/8 bpp, framebuffer, blit, clip ou present) modifiée**. Garde hôte sur **350** sources et headers ; CI [push #42539941992](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539941992) et [PR #42539946603](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539946603) **SUCCESS**, 19 fonctions SDL liées, RAM statique suivie inchangée. Ne pas inférer de gain RAM/flash : code de démo déjà non lié.

**CYD normal : `device-monitor-261109-013402.log` (1432 lignes, 171117 B)** ; OPTIONS/VIDEO/THEME persistant, START/intro/Entrance, dialogues 8/26 + resume19, caisses, pickups et portes 275, premier EXIT ; LOAD V11 slot04, Malwrath sprite322, deux ripostes à trois projectiles drainées, trois tirs joueur puis mort du Malwrath, second EXIT. **2× `HEADROOM_OK`**, **2× `RESIDENTRESET empty=1`** (`released=18008` chaque), **2× `SYSEXIT MENU-READY`** (FNV menu `1945fafa`), `largest8=86004` en jeu, `heap8=154304` au menu, `Render=112 Game=0 Canvas=44`, `shapeData=mediaTexels=NULL`, aucune panic/WDT. Quatre diagnostics `NATIVEFRAME BOUNDARY-INLINE` subsistent, non attribués à ce retrait. Pas de session HELP, de death/RETRY ni de parité pixel-perfect totale attestée dans ce log. **PASS** : clôture **docs-only** après code testé. [Rapport détaillé](MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md).

---




---

<a id="record-fe6fd011687ebf08"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1322`

## PR #273 — Canvas-D, drapeau de texture des plans desktop retiré : PASS CYD (9 novembre 2026)

**Code firmware candidat testé : `561be44c787ac28c770dc93e0b51429779cd29bf`**, [PR #273](https://github.com/Kharn27/DoomRPG-RE/pull/273), base `main=392173acc21878dfbbb45fa92100c4ae42d4c34d` (#271 SDL-B1 et #272 Render déjà fusionnées). `renderFloorCeilingTextures` n'avait qu'une écriture et zéro lecteur ESP32, mais restait lu deux fois dans le Render desktop : champ retiré des trois profils CYD, conservé desktop/oracle. `DoomCanvas_t` **44→40 B**, `Render_t=112 B`, total structure théorique **912 B** ; aucun changement raster/PAK/SDL, gain net heap non revendiqué. CI [push #42539767006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539767006) + [PR #42539808486](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539808486) **SUCCESS** : normal/bringup/trace, ABI desktop/oracle et tests C/OOM 4 096 cycles.

**Vrai CYD `esp32-cyd` normal, log `device-monitor-261109-012856.log` (1 734 lignes / 205 121 B)** : `DOOMCANVASBRIDGE bytes=40`, `RENDERCORE bytes=112`, `arrays=640B`; HELP 77 lignes, NEW/Entrance et intro, porte275, animations/loot/dialogues 8/26→19, HUB/EXIT ; LOAD V11 slot04 Entrance, porte113, Malwrath (trois attaques triples 204, mort/drop), second HUB/EXIT. **2× HEADROOM_OK** (marges 52 040/51 228 B), **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, `largest8=86004` en jeu / 110 580 au menu, `shapeData=mediaTexels=NULL`, zéro panic/WDT/erreur. **PASS matériel ciblé** ; 11 BOUNDARY-INLINE connus, pas de prétention de delta RAM net/pixel-perfect. Après test uniquement documentation ; fusion de #273 autorisée. [Rapport détaillé](MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md).

---




---

<a id="record-0bb30b21cf7760cb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1346`

## PR #270 — SDL-A, shim compact SDL permanent : PASS matériel normal (9 novembre 2026)

**SHA réellement flashé et matériellement testé : `16c6a00dda69ac6db1de4c585361576d87e18e8d`**, [PR #270](https://github.com/Kharn27/DoomRPG-RE/pull/270), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Le shim compact 1/4/8 bpp est désormais un **source permanent** `ESP32/src/esp32_sdl.cpp`, identique aux 26 047 caractères effectifs de l'ancien généré ; `build_engine.py` ne patche plus et ne `BuildSources` plus SDL, efface ses vieux artefacts incrémentaux. Aucune migration d'ABI SDL/rendering et aucune nouvelle allocation voulue. Tests hôte du véritable shim, CI [#42533716705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42533716705) **SUCCESS** (3 compilations, audit compiledb/ELF, 19 SDL liées / 1547 octets symboliques inchangés ; RAM statique suivie Δ=0, sections chargées normal Δ=0, bringup Δ=0, trace Δ=+4 o).

**Log vrai CYD normal `device-monitor-261109-001903.log` (1 683 lignes) :** OPTIONS/VIDEO, HELP complet, START+INTRO+Entrance, portes/dialogues 8/26→19, pickups/HUD, HUB+EXIT, LOAD V11 slot04, Malwrath (trois attaques, deux ripostes, mort), second EXIT ; **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004` en session, `shapeData=mediaTexels=NULL`, zéro panic/WDT. **PASS ciblé**, pas de preuve de pixel-perfect intégral ni de gain heap/performance ; aucun flash matériel bringup/trace demandé. **Important : le boot du SHA testé annonce `Render=144`** ; depuis, `main` a fusionné [#268](https://github.com/Kharn27/DoomRPG-RE/pull/268) et `Render=120`. Les deux jalons matériels sont indépendants ; la combinaison est contrôlée par CI, non par ce log SDL-A. L'intégration de `main` dans #270 conserve les deux suites de tests ; les modifications SDL-A post-test sont documentaires seulement. **Fusion explicitement autorisée**. [Rapport complet SDL-A](MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md). Suite indépendante : SDL-B sur nouveau `main` fusionné, sans retirer de fonction SDL encore liée.

---




---

<a id="record-cf4da50db0080523"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1530`

## PR #248 — orientation TFT native et tactile INVERSE : PASS vrai classic CYD (3 novembre 2026)

**Unique** [PR #248](https://github.com/Kharn27/DoomRPG-RE/pull/248) / branche `agent/esp32-native-display-orientation` depuis vrai main après merge #246 `653cae0695bc0a9cabd6fa12cfa31cfde0147764`. **Code + tests gelés au SHA `c2e4340acc5fd6aed071afe66dab835595beddf3`**. Firmware normal `esp32-cyd` réellement testé : utilisateur « Les commandes répondent toujours et au bon endroit », persistance après reboot confirmée et verdict final **« Pour moi c'est ok »**. CI de ce code : [push #41545911114](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545911114) / [PR #41545920057](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545920057) **SUCCESS 78/78 chacune**, incluant hôtes et trois builds normal/bringup/trace.

Frontière : `PlatformVideo` seul propriétaire de `TFT_eSPI::setRotation(1/3)` et du profil ILI9341 ; `PlatformInput` calibre les XPT2046 puis inverse **une seule fois** `319-x/239-y` en INVERSE, aucune modification logique 160×120. Options réaffecte INPUT → ORIENTATION (**BACK / NORMAL / INVERSE**) et reprend le rail Doom tactile ; luminosité continue de fonctionner. Config SD `DRCF` **v2 12 B** (octet6 orientation, FNV) à validation stricte, v1 chargé en NORMAL avec luminosité conservée, sauvegarde `tmp/backup/readback`, SD d'abord puis rotation, rollback en cas d'erreur. Zéro second framebuffer (toujours **38 400 B**), ZIP runtime, cache map-wide ou modification gameplay/RNG/SAVE V11.

Log reboot : `[ORIENTATION] SET NORMAL->INVERSE rotation=3 physical=320x240 framebuffer=untouched gamma=preserved` puis `[NATIVECONFIG] LOAD source=primary result=valid version=2 bytes=12 brightness=100 orientation=INVERSE ... write=no`. **START/EXIT**, déplacements/rotations/strafe, dialogues, portes, HUD/HUB, pickups et **caisse piégée déclenchée** ; **LOAD slot04 V11/EXIT** exact (monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, Malwrath322, drop, secret+5XP). Deux `RESIDENTRESET released=18008 empty=1`, deux menus `0f2c9fc3`, deux `HEADROOM_OK`. Boot `Render=1228`, `CORE used=2196`, PSRAM0, PAK241 ; heap8 START prime **112784** / LOAD prime **112172**, largest8 **86004** ; `shapeData/mediaTexels=NULL`.

**PASS ciblé**, pas une preuve CYD distincte du retour vers NORMAL, de migration depuis vraie ancienne cfg v1 ni de toutes cartes ; tests hôte couvrent ces chemins et la corruption/rollback. Diagnostics projectile x=0x40000000 et BOUNDARY-INLINE préexistants, audio deferred. **Post-test documentation seulement**, recontrôler CI et diff docs-only puis rendre #248 Ready for review, **merge utilisateur exclusivement**. Rapport : [MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md](MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md).

---




---

<a id="record-3ba8fef76655a748"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1641`

## PR #240 — PASS structurel classic CYD (31 octobre 2026), retrait listes texels desktop

**HEAD matériel code :** `c23d8925ab0b56f2752e23f9f6c344341d931f31` sur `agent/esp32-render-retire-map-texel-lists`, main base `37bf3546321572fb31c772d428ecf129c56b1eb3`. Le log `device-monitor-261031-021905.log` établit `Render=1332 Game=0 Canvas=44 Total=2136`, `RENDERCORE INIT bytes=1332`, `CORE READY used=2300`, PSRAM 0, mappings `textures=152 sprites=252`, payload 8376B ; `shapeData/mediaTexels=NULL`.

**Parcours matériels :** LOAD slot04 V11 : Malwrath sprite322, deux ripostes triple projectile204 suivies de COMMIT, mort et drop, pickups/secret et EXIT ; START intro Entrance `FIRST_FRAME=71ca7465`, caisse/pickups/portes/dialogues puis EXIT. Deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY frame=0f2c9fc3`, aucun panic/WDT connu. Heap8 versus #239B : menu `153144→153160`, LOAD prime `112052→112068`, START prime `112864→112880`, après EXIT `157988→158004`; largest8 inchangé `86004` in-game / `110580` au menu. Les quatre champs texel-map desktop-only retirent exactement 16B sans changer le renderer natif.

**Limite de validation :** l'utilisateur rapporte un ressenti moins nerveux autour du Malwrath et le flash pickup blanc fixe 500ms. Ce log démontre qu'on peut bouger avant l'expiration du flash mais n'établit aucune comparaison causale de temps #239B→#240. La lease de feedback tactile 120ms et la cadence des projectiles sont des propriétaires distincts. Un jalon indépendant de réactivité (branche empilée `agent/esp32-feedback-input-no-wait-pickup-blink`, PR #241) conserve #240 gelée. Les résultats de #241 ne doivent PAS être attribués à #240.

**Statut : PASS matériel ciblé de retrait ABI/Layout et non-régression fonctionnelle observée ; code #240 gelé, commits post-test docs-only ; merge réservé à l'utilisateur.** Pas de validation de nervosité subjective, audio, toutes cartes, armes ou comportements du desktop.




---

<a id="record-4a8126a75f0873ba"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1665`

## PR #239 — Jalon A PASS classic CYD (30 octobre 2026), retrait buffer BSP desktop

**PASS matériel confirmé sur le code `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`** après reconstruction/flash du firmware normal `esp32-cyd` sur la branche `agent/esp32-render-retire-legacy-bsp-buffer` ; main de base `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196`. L'écart précédent (boot `Render=1364`) est résolu : `device-monitor-261030-223628.log` affiche **`Render=1356`**, `RENDERCORE bytes=1356`, `CORE Render used=1372`, `CORE used=2324`, menu heap8 **153136** (+8B vs #238B), PSRAM zéro, PAK 241, framebuffer 160×120/38400B. Assertion compilation `sizeof(Render_t)==1356U` cohérente avec le Serial. Pas de SHA binaire embarqué.

**Validation gameplay `device-monitor-261030-234936.log` (1045 lignes)** : LOAD checkpoint slot04 V11/5604B, source `/intro.bsp` CRC `623f34e4`, arena 14095/`c3882516`, monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, Malwrath322 HP11→7→3→0 et deux ripostes x3 projectile204 drainées avant COMMIT ; porte113 et fermeture post-tour, drop/pickup et secret +5XP, HUB EXIT. START, intro `ade0195d`, première frame `71ca7465`, crate/Armor Shards, porte275, dialogue88 repris opcode19, dialogue89 annulé sans mutation ; second EXIT. **Deux `RESIDENTRESET released=18008 empty=1`, deux `menu=0f2c9fc3`, `saveWrite=no`**, `shapeData/mediaTexels=NULL`, HEADROOM_OK, aucune trace panic/WDT/assertion.

Heap8 prime LOAD `112044` (+16B vs #238B), START `112856` (+8B), dialogue START `110900` (+16B), EXIT **`157980`** (+8B), largest8 gameplay `86004`, menu `110580`. Timings mesurés, **pas d'interprétation causale**. Pas de SAVE neuf/endurance/pixel parity exhaustive. Anciennes captures affichant 1364 **restent historiquement non attribuables** et ne doivent pas être transformées en PASS #239. **Code A gelé, post-test docs-only** ; poursuivre un éventuel jalon B sur la même branche avant de marquer PR #239 prête. Voir `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---





---

<a id="record-8c5f930e4441666c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1676`

## PR #239 — Jalon A : code compilé, **validation CYD NON CONFIRMÉE** (29 octobre 2026)

**Source de vérité matérielle contradictoire avec le code #239** : branche `agent/esp32-render-retire-legacy-bsp-buffer`, base main `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196` après merge #238 ; candidat code `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`. Les deux champs `Render_t::ioBuffer` et `Render_t::ioBufferPos` sont desktop-only, taille **1356 B attendue et assertée** dans `render_startup_bridge.c`; tests hôte et CI code **SUCCESS 75/75** push [#40930116152](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930116152) et PR [#40930129599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930129599). La cible desktop/les parses PAK, BSP natif, RNG, gameplay, framebuffer, save et render restent inchangés.

**Le boot complet communiqué ensuite affiche pourtant `Engine structs: Render=1364 Game=0 Canvas=44 Total=2168`, `[RENDERCORE] INIT ... bytes=1364`, `CORE Render used=1380` et `CORE READY used=2332`** — c'est le layout #238B, incompatible avec l'assertion 1356 de la CI #239. Le fichier Serial de gameplay `device-monitor-261029-231601.log` (1047 lignes, sans boot) documente un parcours **fonctionnel** LOAD slot04 V11/5604B → Malwrath/projectiles204/porte113/secret → EXIT → START/intro/Entrance/event79/porte275 → EXIT, deux `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `shapeData/mediaTexels=NULL`, `heap8 LOAD=112028`, `menu EXIT=157972`. **Ce parcours ne valide pas PR #239**, l'identité du binaire exécuté n'étant pas établie. Les traces `BOUNDARY-INLINE` et abscisses projectile +0x40000000 restent préexistantes.

**Statut correctif : NON PASS PR #239 ; PR Draft.** Documentation antérieure indiquant « PASS CYD » rétractée. Garder le candidat code inchangé ; reconstruire proprement + reflasher le **normal `esp32-cyd` depuis la branche agent**, relever `RENDERCORE bytes=1356` puis refaire LOAD/EXIT et START/EXIT avant de documenter un PASS ou commencer le jalon B sur cette même branche. Détails : `ESP32/MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`. Aucun merge automatique.

---





---

<a id="record-7c74687bcaac623e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1916`

## PR #229 / Jalon H — transformation 2D native : PASS CYD (24 octobre 2026)

**SHA de code physique testé : `54b4f8db43c297a2e9b6a6c6d1fd9992c62842d6`** en environnement normal `esp32-cyd`, branche `agent/esp32-native-point-transform` sur main mergé `d249bb5ab6002e93b498bf12459162b4f502f7c5`. CI [push 40088929517](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088929517) et [PR 40088986033](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088986033) SUCCESS. `Render_transform2DVerts(Render_t*,Vertex_t*)` devient desktop-only ; nouvelle `EspNativeRenderGeometry_transformPoint` avec six scalaires caméra et pointeurs x/y explicites, calcul entier et ordre legacy identiques, z non muté. BSP, culling et sprites consommant la nouvelle API. Host: 10 000 cas contre corps desktop, quatre orientations et coefficients fractionnaires. **19 ABI retirées, quatre primitives Render géométriques restantes** ; PAK, framebuffer, RNG, gameplay, animations, sauvegardes et allocations inchangés.

**START → INTRO → Entrance → EXIT, vrai CYD :** INTRO premier FNV `ade0195d`, dispose `+34056B`, source `/intro.bsp` CRC `623f34e4`, arena `14095B FNV c3882516`, première scène `71ca7465` avec 8 murs. Déplacements, rotations, strafe, caisse127 `first=254 BREAK_REMOVE`, dialogue event88 opcode8 puis reprise opcode19 `stateMutation=1`, deux Armor Shards `0→4→8`, porte275 ouverte en quatre frames puis fermée HOLD/RELEASE après tour. EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159704 largest8=110580`; gameplay `113768/86004` puis journal dialogue `112624/86004`.

**LOAD V11 slot04 → combat → EXIT, vrai CYD :** checkpoint 5604B map1, 48 pickups consommés, 10 portes ouvertes, 30 monstres et états/topologie/positions exacts (`beaeaccc/50e16fe3/e2a9d90a`), 13→14 actifs, restaurés sans RNG. Porte113, sprite324 multi-copies 4, Malwrath sprite322 trois ripostes complètes à trois projectiles204 (attente/retaliation après animation), HP joueur `34→30→26→20`, armure `23→19→15→9`. Trois tirs de shotgun `hp monstre 11→8→5→0`, mort/corpse; **dropMaterialize=none** sur cet essai (ne pas prétendre un drop). Pickup santé, puis cartouches. EXIT sans SAVE, résident `empty=1`, retour menu `0f2c9fc3`, RAM gameplay `113768/86004` stable avant dialogue, puis `112624/86004`, menu `159704/110580`; `shapeData=mediaTexels=0`.

**Observations distinctes :** utilisateur ressent gameplay « redevenu plus nerveux » ; previews avance ~93–107 ms et rotations ~189–208 ms selon scène, **sans A/B contrôlé ni preuve de gain causal**. `MALWRATHPROJECTILE` affiche un x `10737436xx` là où `NATIVESPRITE TRANSIENT` affiche un x 16-bit normal, comme précédemment : audit de journal séparé ; pas d'attribution à H. `DAMAGECUE DONE delayed=yes` sur deux effets et `NATIVEFRAME BOUNDARY-INLINE` hérités. Aucun piège de caisse testé ; ne pas modifier sa probabilité legacy 2/256. Aucun crash, dérive de heap ou divergence RNG visible sur ces parcours ; pas de preuve toutes cartes/endurance/pixel parity. **Code H gelé** au SHA ci-dessus ; commits post-test docs-only avant nouveau jalon, sans merge automatique.

---




---

<a id="record-f88f50ff4dd7ced1"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2016`

## PR #226 — BSP/map ABI retired: CYD hardware PASS (22 octobre 2026)

Firmware normal `esp32-cyd` testé, code SHA `10ff0b4b7b75095f7e12fa1d0fc0bdf15c18d4df`, branche `agent/esp32-retire-legacy-plane-test-abi`. [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226). [CI push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688241930) et [CI PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688246727). Builds identiques au précédent code : normal RAM 49 536 B / flash 825 497 B, bringup 49 688 / 846 301 B, trace 49 584 / 842 265 B.

Sept anciennes entrées ESP32 supprimées : `Render_relinkSprite`, `Render_renderBSPNoclip`, `Render_findEventIndex`, `Render_beginLoadMap`, `Render_beginLoadMapData`, `Render_renderBSP`, `Render_walkNode`. Prototypes `Render.h` desktop-only, vrais corps desktop conservés ; CI `native_render_bsp_abi_retirement_host.py` PASS. Quatre stubs raster non concernés restent inchangés.

**Serial START/EXIT** : PSRAM 0, framebuffer 38400 B, PAK 241, MENU_MAIN `0f2c9fc3`, intro `ade0195d`, `INTRODISP recovered=34056`, /intro.bsp CRC `623f34e4`, arena 14095/FNV `c3882516`, FIRST_FRAME `71ca7465`. Deux Armor Shards armure 0→4→8, porte 275 ouverte et fermée en 4 frames, dialogue opcode8/event89 annulé sans mutation. EXIT `saveWrite=no`, `DIALOGCHAIN activeAtTeardown=0`, `RESIDENTRESET released=18008 empty=1`, retour MENU_MAIN `0f2c9fc3`, heap8 après EXIT `159704` largest `110580` stable.

**Serial LOAD/combat** : sauvegarde V11 slot 07, 5604 B, restauration map, overlays et états 30 monstres ; activations 22→24, porte 160, mouvement, deux ripostes après animation HP `30→27→24`, armure `10→8→6`. Extincteur `weapon=1` sans touche `No effect!`, ammo `12→11`. Heap8 `113768`, largest `86004` stable durant LOAD et combat jusqu'à 100s. `shapeData/mediaTexels=NULL`, `NATIVEFRAME BOUNDARY-INLINE` préexistant ; aucun crash ni divergence RNG visible.

**Périmètre** : PASS sur START/EXIT et LOAD/combat, mais second EXIT après LOAD, nouvelle SAVE, autres maps et fatal teardown non testés. SHA de code gelé ; seuls documents modifiés après PASS. Aucun merge dans main.

---




---

<a id="record-a1a0e2d24cda660d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2225`

## PR #222 — Canvas constructeur natif, ABI 2→1 : PASS matériel, prêt pour revue (20 octobre 2026)

**Dernier code matériellement validé sur le classic CYD** : `adb075773c8698fd2cd6fc8a913e07aa00412c21`, firmware **normal `esp32-cyd`**, branche `agent/esp32-retire-canvas-state-abi`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222) basée sur `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`. [CI push code SUCCESS #39332204874](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332204874) et [CI PR code SUCCESS #39332212609](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332212609) : host C/Python, builds normal/bringup/trace, audits ELF et retrait des TUs desktop. **RAM statique normal 49 536 B / flash 825 629 B**, contre 49 536 / 825 649 B sur le jalon 3→2 ; bringup **49 688 / 846 429 B**, trace **49 584 / 842 381 B**. Le SHA firmware n'est pas imprimé sur Serial ; lien au SHA fondé sur la version de branche flashée/testée par l'utilisateur. Les sections 3→2, 4→3 et #221 ci-dessous sont des preuves historiques de leurs SHAs, pas des évaluations de code postérieur.

**Frontière retirée** : `DoomCanvas_init` n'est plus un symbole lié pour ESP32. `EspNativeEngineRoot_initCanvas`, fonction `static` de `ESP32/src/engine_stubs.c`, conserve l'ordre `SDL_malloc` → `SDL_memset` → initialisation de `doomRpg`, `imgFont.imgBitmap=NULL`, `fontColor=0xffffffff`, `renderFloorCeilingTextures=true`. Corps normalisé par test hôte FNV **`b621a796`** (seuls nom du symbole et nombre d'exports dans le log changent). Constantes de layout 44 B et `_Static_assert` restent dans l'en-tête natif existant `engine_metrics.h`. Le bridge `esp_legacy_doomcanvas_bridge.c` conserve **un seul export de compatibilité Canvas : `DoomCanvas_free`** ; il garde également un raster texte natif privé, ce n'est pas encore un fichier entièrement retiré. Aucun nouveau TU, buffer persistant ou accès ZIP runtime ; `shapeData/mediaTexels` demeurent nuls.

**Preuves réelles fournies par Serial** :
- **Boot / allocation** ESP32-D0WD-V3 4 MB sans PSRAM : `[DOOMCANVASBRIDGE] INIT exports=1 ... bytes=44`, `[CORE] DoomCanvas used=60` (inclut overhead d'allocation), `[CORE] READY stages=5 allocatedObjects=4 heap used=2500`, `[LAYOUT] READY ... view=160x80@0,20` / 1 280 B tableaux Render. Menu FNV canonique **`0f2c9fc3`** ; `heap8=154860 largest8=110580` inchangés aux ALIVE 5/10/15 s.
- **START / intro / chargement natif** : `MAINSTART ... state=2 skipIntro=0 startupMap=1 shapeData=0x0 mediaTexels=0x0`, `PLAYERSTATE READY 52B`, intention audio STOP_ALL avant publication resource5039, première frame intro **`ade0195d`**, `heap8=129244 largest8=98292` stable durant l'intro, `INTROIN FINAL-CONTINUE` puis `INTRODISP READY recovered=34056`, pas de map load dans le disposer. `/intro.bsp` source CRC **`623f34e4`**, compact arena **14 095 B**, FNV **`c3882516`**, `NATIVEBOOT READY`, `ENGINESESSION FRESH-VISIBLE/READY`, `shapeData/mediaTexels=0x0`.
- **Gameplay neuf** : mouvements `904→872→840→839→838` avec 2 ramassages Armor Shard (`armor 0→4→8`), rotation sans tour, feedback HUD, `NATIVEFRAME BOUNDARY-INLINE` isolé connu (garde borné, pas d'échec). ALIVE `uptime=52664/57719/62721/72725 ms` : **`heap8=113768 largest8=86004`** constants.
- **EXIT / reprise V11 effective** : HUB SYS → EXIT confirmé, `saveWrite=no`, `RESIDENTRESET ... released=18008 ... empty=1` ; menu `0f2c9fc3` retrouvé ; `heap8=159704 largest8=110580`. MENU_MAIN LOAD page 2 → slot07, sauvegarde **V11 5 604 B** `result=valid` ; `NATIVESAVE LOAD ... world=...restored-exact` (ressources, script, lignes, entités, topologie, positions, activation, drops) ; `MAINLOAD READY intro=skipped state=3` ; `ENGINESESSION RESUME-VISIBLE/READY`, 30 monstres restaurés, 22 actifs, `rngCalls=0` durant RESTORE ; `shapeData/mediaTexels=0x0`. ALIVE `uptime=85973/90973/96487/101907/106908/112674 ms` : **`heap8=113768 largest8=86004`** constants.
- **Gameplay après LOAD et combat** : MOVE/STRAFE/ROTATE, arme changée, portes 152/160 ouvertes (152 ensuite refermée après tour et animation différée), activation des monstres **22→24** ; tir réel `sprite=7` `MONSTERCOMBAT COMMIT hp=6→3 armor=4→2 ammo=38→37`, sang `HITFX` et fermeture du tour ; riposte `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT hp joueur=30→27 armor=10→8 damageTotal=5` ; `DAMAGECUE DONE` et flash expiré, sans RNG modifié par le rendu. Ce log démontre une **attaque et une riposte réellement commitées** après reprise V11.
- **Limites** : ni SAVE d'un nouveau slot, ni mort, ni sortie après la reprise dans ces extraits ; pas de preuve générale d'absence de fuite ni comparaison exhaustive visuelle. Le `NATIVEFRAME BOUNDARY-INLINE` n'est pas une nouvelle régression. Aucun crash ni fail-closed non attendu observé dans le parcours transmis.

**Clôture / politique de merge** : le code **`adb075773c8698fd2cd6fc8a913e07aa00412c21` est gelé après PASS matériel**. Jusqu'à la fusion par l'utilisateur, **docs-only** (`PORTING_STATUS.md`, `DOCUMENTATION.md`, mise à jour description PR) et vérification CI. PR prête à être soumise à revue après CI documentaire verte, mais **ne jamais fusionner `main` par l'agent**. Le retrait du dernier export `DoomCanvas_free` est un jalon *futur* et n'appartient pas au code validé ici.

---




---

<a id="record-8e6ae22c9ee180dd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2243`

## PR #222 — retrait du startup Canvas, ABI 3→2 : PASS ciblé sur classic CYD (19 octobre 2026)

**Dernier SHA de code éprouvé par l'utilisateur sur le vrai classic CYD** : `5c76e7f73e019200c3296a5567891b21170093df`, branche `agent/esp32-retire-canvas-state-abi` ([PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222)), basée sur `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`. [CI push #39330881971 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330881971), [CI PR #39330886161 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330886161) avec tests hôtes, normal/bringup/trace et audits. **Normal RAM 49 536 B, Flash 825 649 B** (RAM inchangée, −4 B de flash contre le code 4→3 `ebba9c6`), bringup **49 688 / 846 457 B**, trace **49 584 / 842 401 B**. Le SHA firmware n'apparaît pas dans le Serial ; la corrélation est celle de la branche flashée/testée par l'utilisateur. Ce SHA est dorénavant la dernière preuve matérielle, les sections 4→3 et #221 ci-dessous restent historiques.

**Retrait native owner** : `DoomCanvas_startup` ne fait plus partie du lien/ABI CYD : `esp_legacy_doomcanvas_bridge.c` ne publie que `DoomCanvas_init/free` (3→2). La fonction interne `EspNativeEngineLayout_startupCanvas` du propriétaire existant `engine_stubs.c` conserve à sa place exacte `Render_setup`, `startupMap=1`, `skipIntro=false`, chargement `a.bmp`, logs de layout. Le test host fixe le corps complet normalisé FNV `9166e429` et refuse les appels à l'ancienne ABI ; FNV texte `b4296a8f`, blitter `4c4a9a93` inchangés. Aucun nouveau buffer, module, ZIP runtime ni mutation du monde.

**Témoins CYD fournis** :
- Boot ESP32-D0WD-V3 sans PSRAM : `INIT exports=2 nativeText=1 desktopTU=no bytes=44`, `Render=1532 Game=0 Canvas=44`, `[LAYOUT] Begin DoomCanvas_startup`, `[RENDERCORE] SETUP view=160x80@0,20 arrays=1280B`, `[DOOMCANVASBRIDGE] STARTUP ... startupMap=1`, `LAYOUT READY` avec `heap8 180632→174020` (allocation de police, comme auparavant). Menu FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580`. Réglage luminosité **25 %** relu depuis la configuration SD après redémarrage : `NATIVECONFIG LOAD ... brightness=25`.
- START direct : `MAINSTART` FNV attendu `fec57f30`, `state=2→9`, intention audio `STOP_ALL seq=2` puis musique `PUBLISH seq=3 resource=5039` (numéros de séquence dépendants du parcours, ordre préservé) ; première frame intro **`ade0195d`**, intro active stable `heap8=129244 largest8=98292` sur les échantillons 10/15 secondes ; histoire jusqu'au `FINAL-CONTINUE`. `INTRODISP READY` restitue exactement **34 056 B**, sans vieux chargement ZIP.
- `/intro.bsp` Entrance CRC **`623f34e4`**, compact arena **14 095 B** FNV **`c3882516`** ; `NATIVEBOOT READY`, `ENGINESESSION FRESH-VISIBLE/READY`. Les deux pointeurs `shapeData=0x0 mediaTexels=0x0` restent nuls. Jeu neuf `heap8=113768 largest8=86004` à **25 819 ms**, déplacements `904→872→840`, dialogue event **88** natif `EV_DIALOG(8)` suivi des reprises `EV_NEXTSTATE(19)` puis `EV_CHANGESTATE(11)` ; `DIALOGCHAIN RESUME` et mutations natives sans erreur.
- SYS → EXIT confirmé `saveWrite=no`, `RESIDENTRESET released=18008 empty=1` et menu **`0f2c9fc3`** ; chargement effectif slot **07**, V11 **5 604 B**, `world=...restored-exact`, état `3` / `ST_PLAYING`, sans intro. Reprise de 30 monstres, 22 actifs ; positions/topologie/activation restaurées, `MONSTERSTATE RESTORE rngCalls=0`. Frame/HUD chargés, `shapeData/mediaTexels=0x0`, `heap8=113568 largest8=86004` identiques à 168356, 173359, 178572, 184091 ms.
- Gameplay repris : MOVE/STRAFE/weapon SELECT/porte puis activation de **24** monstres. Une attaque réelle `sprite=7` a produit `MONSTERATKVIS ARM→COMPLETE` puis `MONSTERRETAL COMMIT playerHP=30→27 armor=10→8 damageTotal=5`, feedback visuel deux pulses `DAMAGECUE DONE`. Tir Pistol contre le même sprite : `MONSTERCOMBAT ROLL hitLoops=0` puis `COMMIT ammo 38→37 hp=6→6`, monstre turn livré. Vérifie l'ordonnancement combat effectif **après chargement**, et non seulement l'initialisation.
- **Limites** : aucune mort ni cycle SAVEnouveau observé sur ce SHA, pas de preuve d'absence de fuite universelle ; aucun nouveau screenshot indépendant. Le rapport `[ALIVE] heap8=112624` durant dialogue reflète un propriétaire paresseux temporaire, pas une baisse permanente démontrée. Aucun crash ou fatal dans les extraits. La séquence `MONSTERRETAL` est bien un COMMIT réel.

**Clôture du jalon 3→2** : code `5c76e7f73e019200c3296a5567891b21170093df` gelé après PASS matériel ; commit documentaire seulement, puis prochain jalon code séparé sur **la même branche**, avec un nouveau SHA et sa propre CI + validation physique. Ne jamais qualifier le nouveau code de PASS avant Serial CYD, ni fusionner `main` automatiquement.

---




---

<a id="record-2657d1df69782fb3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2261`

## PR #222 — retrait de l'ABI d'état Canvas : PASS ciblé sur classic CYD (19 octobre 2026)

**Dernier SHA de code éprouvé physiquement** : `ebba9c6586ecb8919937f8067442faac08e2a2f8`, branche `agent/esp32-retire-canvas-state-abi`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222) issue de `main 8b89a46151c1645ae77493b27e4f6925df6d99d1` après fusion #221. Firmware **normal `esp32-cyd`** : [CI push #39328930441 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328930441) et [CI PR #39328938740 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328938740), hôtes + 3 builds et audits. RAM statique normale **49 536 B** (identique #221), Flash **825 653 B** (**+8 B**), bringup **49 688 / 846 457 B**, trace **49 584 / 842 405 B**. Ce SHA remplace l'étiquette « dernier code matériellement testé » de #221 dans les sections plus anciennes ; leur preuve historique reste attachée à leurs propres SHAs. Le SHA firmware **n'est pas imprimé** par le journal Serial, l'association repose sur le flash de branche communiqué.

**Frontière supprimée** : le pont `esp_legacy_doomcanvas_bridge.c` ne publie désormais que `DoomCanvas_init/free/startup` (**Canvas exports 4→3**, `DoomCanvas_setState` retiré du build ESP32). La transition native `EspNativeMainMenu_transitionCanvasState` appartient à l'owner existant `native_main_menu_model.c`. Ses quatre appelants réels (activation MENU tactile, entrée modèle MENU, START → INTRO, LOAD → PLAYING) utilisent cette API ; les états hors MENU/INTRO/PLAYING restent rejetés. Le corps de transition + début d'intro est inchangé hors renommage, test hôte FNV source **`2f165f3f`** ; texte `b4296a8f`, blitter `4c4a9a93` inchangés. Pas de nouvelle TU source, pas de mémoire persistante, pas de conversion ZIP runtime, pas d'activation des états desktop hérités.

**Preuves matérielles sur ce code (extraits du 19 octobre)** :
- **Boot** classic ESP32-D0WD-V3, 4 MB, `PSRAM=0`; `[DOOMCANVASBRIDGE] INIT exports=3 nativeText=1 desktopTU=no bytes=44` ; `Render=1532 Game=0 Canvas=44` ; menu tactile état `0→2` / `ST_MENU`. Frame menu canonique **`0f2c9fc3`** ; `heap8=154860 largest8=110580` à 5 et 10 secondes.
- **HELP/OPTIONS** : Help parse 83 lignes, PAINT `0..7=5f22cf6b`, scroll `8..15=d0788359`, `16..23=9213df95`, `24..31=b0191189`, retour BACK canonique `0f2c9fc3`. Options `0acffb35`, luminosité persistée `100→25` via `NATIVECONFIG SAVE result=committed`, retour `OPTIONBACK FAST ... expected=0f2c9fc3 runtime=0f2c9fc3`. `shapeData/mediaTexels=0x0` sur Options et retour. Ne pas confondre le plateau temporaire `heap8=153436` observé pendant HELP avec une fuite après retour.
- **START → INTRO** : `MAINSTART` état `2→9` / `ST_INTRO`, séquence audio `STOP_ALL seq=6` puis `PUBLISH seq=7 resource=5039 flags=11` ; `INTROSTATE READY` (96 B), première frame `ade0195d`; taps/story/FINAL-CONTINUE puis disposer `INTRODISP READY ... recovered=34056` sans carte ZIP/legacy. Chargement Entrance `/intro.bsp` CRC `623f34e4`, compact arena **14 095 B** FNV **`c3882516`** ; `NATIVEBOOT READY`, `ENGINESESSION READY`, `shapeData=0x0 mediaTexels=0x0`.
- **Gameplay neuf + EXIT** : mouvements `904→872→840→839→838`, deux Armor Shards `armor 0→4→8`, porte 275 ouverte via quatre frames, tour SELECT_DOOR dispatché. Deux ALIVE gameplay `uptime=280112,285451` : **`heap8=113568 largest8=86004` identiques**. HUB SYS → EXIT confirmé, `saveWrite=no`, `RESIDENTRESET released=18008 empty=1`, menu FNV `0f2c9fc3`, `shapeData/mediaTexels=0x0`.
- **LOAD réel V11 + reprise** : après EXIT, MENU_MAIN LOAD → page 2 → slot07 armé/confirmé, fichier **5 604 B** `result=valid`, puis `NATIVESAVE LOAD ... version=11 map=1 pos=1440,608 angle=64 ... world=...restored-exact`. `MAINLOAD READY ... intro=skipped state=3` / `ST_PLAYING`, STOP_ALL audio `seq=8`. Restaurations de 30 monstres, dont **22 actifs**, position et topologie; `ENGINESESSION RESUME-VISIBLE`, `READY` ; MOVE/STRAFE et `MONSTERACTIVESEQ COMPLETE` réels, puis `AUTOMAP-OPEN`, mouvement en carte et `WORLD-COMPOSITOR` sans recouvrir la carte. ALIVE `uptime=316979,321983` : **`heap8=113568 largest8=86004` identiques**. Le journal établit l'avancement du séquenceur mais **pas** une attaque/dégât de monstre dans cet extrait.
- `[NATIVEFRAME] BOUNDARY-INLINE` isolé lors d'une rotation : récupération inline bornée déjà connue, sans `RETRY` fatal ni `CRASH` dans l'extrait. Pas de preuve générale d'absence de bug/fuite ni de test de mort dans ce nouvel extrait.

**Clôture** : PASS matériel **ciblé** sur les chemins concernés par l'ABI, confirmé par le log utilisateur (pas un SHA firmware Serial). Geler le code `ebba9c6586ecb8919937f8067442faac08e2a2f8` ; poursuivre uniquement par commits **docs-only** et CI documentaire, puis revue avant merge **humain**. `main` ne doit pas être fusionné par l'agent.

---




---

<a id="record-d0b0ff4480a0400f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2364`

## PR #221 — retrait de l'ABI texte Canvas desktop : PASS CYD ciblé (19 octobre 2026)

**Base `main` réelle** : `90cb0d054e9ec234690c27935e68a19cc805a464` (merge #220).
**Branche** : `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221).
**Dernier SHA de code testé sur CYD** : `f9d8061fd342e77d4c83271075c077a470b0207a` ; [CI push SUCCESS #39181089435](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181089435) et [CI PR SUCCESS #39181183706](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181183706).
**Jalon A clos sur le code cité** : `DoomCanvas_drawString1(char*)` est retiré de la surface ESP32 (Canvas **5 → 4 exports** : init/free/setState/startup). `EspNativeCanvas_drawText(const char*)` conserve le corps raster exact (FNV `b4296a8f`) et le blitter glyphes privé inchangé (FNV `4c4a9a93`). Les casts de chaînes constantes du menu disparaissent ; l'en-tête desktop garde son API hors ESP32. La CI rejette le symbole legacy et vérifie les trois builds (normal/bringup/trace) et audits ELF. RAM statique normal **49 520 B**, Flash **822 329 B** (−28 B par rapport au #220 en CI) ; diagnostics bringup **49 672 / 843 113 B**, trace **49 568 / 839 061 B**.

**Témoins matériels réels fournis par l'utilisateur**, firmware normal déclaré sur la branche :
- Help/About : **83 lignes**, FNV des offsets `0/8/16/24/32` = `5f22cf6b/d0788359/9213df95/b0191189/4c944ee5`; page 40 `943f0b77` puis retours 32 et 24 aux mêmes FNV ; BACK vers menu `0f2c9fc3`.
- Options : framebuffer `0acffb35` ; presets luminosité **75 → 100 → 25 → 100** sauvegardés nativement dans `/DoomRPG-ESP32.cfg`, BACK enfant et BACK parent ; retour exact au menu `0f2c9fc3`. `shapeData=0 mediaTexels=0` aux frontières.
- START : intro packed PAK, FNV première image `ade0195d`, progression complète de sept taps ; `INTRODISP` récupère **34 056 B** ; `/intro.bsp` CRC `623f34e4`, arena **14 095 B** FNV `c3882516`, `ENGINESESSION READY`, invariants `shapeData=0 mediaTexels=0`.
- Deux `[ALIVE]` en jeu aux uptimes **38 669 ms** et **43 714 ms** : `heap8=113584`, `largest8=86004`, stables sur cette fenêtre de ~5 s. Le log fourni commence au menu (pas d'en-tête boot), donc `exports=4` est prouvé côté code/CI, **pas indépendamment imprimé par le CYD** ; aucun SHA firmware embarqué.

**Limites** : PASS de navigation/texte/startup uniquement ; pas de LOAD, SAVE, combat, EXIT ou parcours multi-cartes à ce SHA. Les tests hôte et CI ne sont pas des mesures de pixels matérielles exhaustives. **Ce PASS ne valide aucun changement de code ultérieur** : le jalon UI armes dispose désormais de son propre PASS distinct, documenté en tête de ce fichier. Ne pas merger sans demande explicite.

---




---

<a id="record-de3cbfdf193cce2a"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2422`

## PR #219 — désengagement desktop C/Game/Canvas : état courant (18 octobre 2026)

**Branche** : `agent/esp32-retire-generated-doomrpg-oracle`, [PR #219](https://github.com/Kharn27/DoomRPG-RE/pull/219).
**Base main** : `6390a6d42e50a058a05ebc0f4483cb02894f065f`.
**Dernier SHA de code** : `a59554ed524502d02dbab69149777a94050b0a26`,
[CI SUCCESS #39162920720](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39162920720)
(**55 étapes**, tests host, builds normal/bringup/trace et audits ELF).
Les commits ultérieurs de clôture sont **documentation uniquement**.
Les témoins, FNV et métriques historiques des lots A-D sont préservés dans
[le journal #219 archivé](archive/PR219_DESKTOP_RETIREMENT_MILESTONES.md).

### Frontière de production actuellement retenue

- **21 unités C desktop exclues** ; aucune génération ni compilation de
  `DoomRPG.c` desktop. Le seul source adapté généré au build reste
  `esp32_sdl.cpp`, shim SDL packed indexed 1/4/8 bpp ; backing store natif
  **`/DoomRPG-ESP32.pak`**, et **aucun accès ZIP runtime**.
- **Game** : pas de `Game_t` alloué, ni de fournisseur/export `Game_init`,
  `Game_activate` ou `Game_unloadMapData`. Le champ `doomRpg->game`
  est encore présent pour compatibilité de layout, mais doit rester
  **NULL** sur les chemins boot/intro/maps/session/teardown. Métrique
  `Game=0` ; le journal de teardown confirme le reset des vrais owners.
- **Canvas** : cinq ABI externes seulement :
  `DoomCanvas_init`, `DoomCanvas_free`,
  `DoomCanvas_drawString1`, `DoomCanvas_setState`,
  `DoomCanvas_startup`. L'ancien
  `DoomCanvas_drawImageSpecial` est maintenant un blitter glyphes
  privé `static EspDoomCanvas_drawImageSpecial`, **corps inchangé**
  (FNV source `4c4a9a93`) ; la CI interdit l'ancien symbole ELF.
- **Diagnostics et const** : le boot annonce désormais
  `[DOOMCANVASBRIDGE] INIT exports=5` dans le source.
  Le libellé intro `Loading...` utilise un buffer local `char[]`
  pour respecter la signature `DoomCanvas_drawString1(char*)`.
  Trois warnings du même type subsistent historiquement sur les
  littéraux `BACK`, `UP`, `DOWN` dans
  `native_main_menu_actions.c` ; **ils ne bloquent pas** la CI et ne
  doivent pas être dissimulés par un cast. Prochain cleanup à traiter
  par API de texte const-correcte, dans un jalon distinct.
- **Taille CI dernier SHA code (normal)** : RAM statique **49 488 B**,
  Flash **820 997 B** ; bringup **49 640 / 841 617 B**, trace
  **49 536 / 837 613 B**. Aucune preuve d'identité ELF bit-à-bit
  n'est revendiquée, ni égalité obligatoire avec les jauges locales
  PlatformIO d'un autre environnement.

### Témoins matériels et limites, normal esp32-cyd

**PASS matériel des lots A–D**, puis **acceptation CYD ciblée du dernier
lot E** d'après les logs transmis par l'utilisateur le 18 octobre 2026.
Le dernier extrait **ne fournit pas l'en-tête boot**, donc ne prouve pas
directement la nouvelle ligne `exports=5` ; en revanche, la CI compile
le nouveau code et son test source confirme la chaîne.

- **MENU_MAIN et texte** : Help/About parse **83 lignes**, pages
  `0→8→16→24→32`, avec FNV `5f22cf6b`,
  `d0788359`, `9213df95`, `b0191189`, `4c944ee5`.
  BACK rétablit exactement le dashboard FNV **`0f2c9fc3`**.
- **Options** : modèle et panneau FNV **`0acffb35`**, bouton BACK
  fonctionnel, nouveau retour au dashboard `0f2c9fc3` ;
  brightness 75 % dans les anciens logs boot de la branche.
- **START / intro** : le nettoyage menu libère **8 440 B**,
  première image FNV **`ade0195d`**, texte de l'intro achevé puis
  navigation validée (six touches dans cet extrait : premier texte
  terminé naturellement, pas par tap). `[INTRODISP] READY`
  libère **34 056 B** (`heap8=129292→163348`) avec ressources
  relâchées exactement, sans moteur ZIP/desktop.
- **Entrance** : `/intro.bsp`, CRC **`623f34e4`**, arena
  **14 095 B** / FNV `c3882516`, `FIRST_FRAME`,
  `FRESH-VISIBLE`, `RESIDENTGAMEPLAY READY`, monstres
  natifs initialisés.
- **RAM stable dans les deux [ALIVE] finaux** (uptime ~211 s et
  ~216 s) : `heap8=113816`, `largest8=86004`,
  `shapeData=0x0`, `mediaTexels=0x0`.
  Le jeu a tourné normalement pendant l'observation.
- **Non exercés dans le dernier extrait E** : LOAD checkpoint,
  combat, retour EXIT, nouvelle sauvegarde, corruption SD,
  audio audible, autres cartes ; **ces scénarios ont des
  témoins distincts sur les lots antérieurs**, pas sur ce
  dernier code. Le log ne fournit pas de SHA firmware imprimé :
  on associe le PASS au flash déclaré de la branche,
  pas à un fingerprint binaire indépendant.

**Bilan de clôture** : lot E validé matériellement **sur les chemins
de texte/intro/Entrance observés** ; le firmware possède désormais
**Game=0** et **Canvas ABI=5**. Les invariants mémoire et
l'architecture native PAK sont tenus sur ce périmètre.
PR #219 préparée pour revue/merge **par l'utilisateur seulement**,
sans modification de code après le SHA validé.

---




---

<a id="record-6c112caa2174ca35"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2826`

## PR #216 — racine DoomRPG C native et retour d'impact coopératif : CI PASS, acceptation CYD ciblée (16 octobre 2026)

**Base GitHub réelle** : `main 0ca15d756c2c6a64a5b4bc6b3e2b0ec89d83b7bd` ;
branche `agent/esp32-own-config-keybinds`, [PR #216](https://github.com/Kharn27/DoomRPG-RE/pull/216).
**Dernier commit de code effectivement chargé et joué sur le classic CYD normal
`esp32-cyd` : `3361cdd1d4208f69c9d9eb12c41207b9016f1ac4`.**
Ce nouveau témoignage complète le lot Config (déjà clôturé ci-dessous).
La racine process native est validée pour le boot/reprise et ce parcours de combat
sur la vraie carte ; il ne contient **pas** de test d'EXIT jusqu'au menu,
de lecture positive de `Config`, ni de cycle nouveau SAVE→LOAD avec le firmware
présent. Ne pas attribuer ces preuves absentes à ce SHA.

**Ownership natif / retraite desktop :** `engine_stubs.c` détient désormais
`doomRpg`, `DoomRPG_freeMemory`, `DoomRPG_FreeAppData` et
`DoomRPG_Error`. L'outillage peut encore *générer* une copie C pour
vérification, mais elle n'est compilée ni liée dans aucun des trois profils :
`DoomRPG.c`, `Game.c`, `Render.c` et `DoomCanvas.c` desktop
sont tous exclus du firmware. Le test hôte de cleanup exerce
4 096 configurations et les gardes compiledb/ELF vérifient la propriété
native/process et l'absence de définitions en double. Cela ne retire
pas tous les adaptateurs historiques ni tous les comportements legacy.

**Symptôme et résolution des retours de dégâts :** sur l'Imp/monstre distant
`sprite=157 subtype=0`, le rectangle rouge apparaissait trop tôt, puis la
bande directionnelle clignotait tardivement. La première impulsion tenait
**784 ms** au lieu de 85 ms nominaux en présence d'un long traitement
synchrone. L'owner de feedback mesure maintenant les temps physiques
`onMs/gapMs`. Le `DAMAGE` non létal groupe le texte, le contour 2 px et
la première impulsion dans **une même présentation physique après COMMIT**,
avec début de lease mesuré au présent. Les ripostes létales et dommages
pièges/tonneaux conservent leurs chemins distincts ; échec de présent,
FIFO pleine, barrières tactiles/PAK, timeout et restauration bornée restent
testés. Aucun changement au calcul de dégâts/RNG/SAVE.

**Frontière d'animation native :** la pose finale immobile doit être
**présentée avec succès** avant le COMMIT, mais elle ne bloque plus 500 ms
de plus. `MONSTERATKVIS STEP phase=final-idle phaseMs=0`, puis
`COMPLETE finalIdleHoldMs=0` et `MONSTERRETAL COMMIT`. Pour les trois
tirs, les intervalles intermédiaires sont conservés ; le dernier projectile
204 doit être effacé physiquement, avec retry en cas d'échec, avant
résolution. Touch snapshot et RNG guard restent fail-closed.

**Séquenceur coopératif :** `EspNativeGameplayMonsterActiveSequence_service`
conserve préfixe d'activation, ordinal, compteur privé et pause sur probe
de riposte ; il traite au plus **un membre vivant complet par appel** puis
rend la main au service UI. La mutation d'un membre n'est jamais interrompue.
`EspNativeGameplayMonsterActiveSequence_isBusy()` ferme le toucher et
l'admission d'inputs en attente jusqu'à fin du tour. Pas de délai ajouté,
de nouvelle tâche FreeRTOS ou allocation. Les tests hôtes de budget
sont des tests de contrat/politique ; ils ne prouvent pas à eux seuls
l'ordonnancement réel. Le vrai CYD atteste néanmoins
`DAMAGECUE ON` **avant** `MONSTERACTIVESEQ COMPLETE` pour
`SELECT_DOOR` et `PASS_TURN`, contrairement à l'ancien blocage.

**Témoignage matériel utilisateur sur le code `3361cdd1` :**
boot gameplay et cache prêts, porte `line=396` ouverte par événement 22,
dix monstres actifs, sprite 157 armé et riposte réelle :
probe 1 `HP 30→26`, armure `20→17`, RNG
`2c65f990→1ceab6c3`, texte `7 damage!` ; probe 2
`HP 26→22`, armure `17→15`, texte `6 damage!`,
`rngRollback=yes` en préflight, `playerExact=yes`,
`rngExact=yes` lors de l'animation. Les `[ALIVE]` maintiennent
`heap8=112320`, `largest8=86004` avant/après, sans incident de
collision, RNG ou de présentation signalé. Retour visuel utilisateur :
« C'est vraiment pas mal là », **acceptation ciblée de l'amélioration**,
pas preuve d'une animation parfaitement régulière.

**Anomalie résiduelle ouverte — NE PAS masquer :** sous cette charge
coopérative, deux `[DAMAGECUE] DONE` donnent
`onMs=272/120 gapMs=281 delayed=yes` et
`onMs=321/120 gapMs=237 delayed=yes`, pour un nominal
`85/85` et `gap=45`. Les flashs expirent physiquement à
`675` et `681 ms` pour `targetMs=500` ; ce n'est ni
`delayed=no`, ni une stabilité de cadence validée. La
préemption cooperative entre **membres** n'offre pas de deadline UI
lorsqu'un membre, un rendu ou une présentation bloque la boucle ;
résoudre ce point dans un **jalon séparé de scheduling/presentation**,
sans toucher gratuitement à la parité RNG, aux tours ou aux visuels
déjà validés. Les tables `monsterPhaseMs` (200–500 ms),
cadences intermédiaires des trois tirs, lancement projectile 150 ms
et étapes 65 ms restent à auditer par famille, pas à remplacer par zéro.

**CI sur SHA code exact :**
[push 38822809348 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822809348),
[PR 38822814390 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822814390).
Tests de vrai compositeur `damage_cue_timing_host.c`,
machine d'états réelle `monster_attack_visual_timeline_host.c`,
contrat budget `monster_active_sequence_budget_host.c`,
config/root/clock/RNG et audits ELF ; build
**normal RAM statique 50 984 B / Flash 809 997 B**,
trace **51 032/826 605 B**, bringup **51 136/830 649 B**.
Ces chiffres statiques ne sont pas le heap mesuré sur le CYD.

**Décision de clôture :** ce lot fonctionnel est accepté par l'utilisateur
pour revue/merge **avec latence d'overlay connue et documentée**, non
comme correction exhaustive des timings. Les commits après ce témoin
matériel doivent être exclusivement **docs-only** ; nouvelle correction
du scheduler/timing, et éventuellement vérification dédiée d'EXIT/LOAD,
sur branche/milestone séparé avec nouveau PASS physique. Ne jamais merger
`main` automatiquement.

---





---

<a id="record-fe8352fe25f9d602"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3268`

## DoomRPG — extraction de 7 primitives SDL/clip de la TU générée : CYD PASS ciblé (15 octobre 2026)

Base exacte `main 3dde62507cee7cc335423617759502c217d67651`; branche
`agent/esp32-extract-doomrpg-presentation-sdl`; **dernier commit de code
testé `1840009295909088f97d94b806320585ef832e41`**.
Selon l'inventaire **des symboles réellement liés** du firmware, les
sept définitions `DoomRPG_setClipFalse`, `DoomRPG_setClipTrue`,
`DoomRPG_setColor`, `DoomRPG_setFontColor`,
`DoomRPG_fillRect`, `DoomRPG_drawLine` et
`DoomRPG_flushGraphics` sont sorties du `DoomRPG.c` généré
pour rejoindre `ESP32/src/esp_doomrpg_presentation.c`.
`drawRect` et `drawCircle` ne faisaient **pas** partie de ces
sept symboles liés et n'ont pas été extraits. Le générateur compare
CRC/corps adaptés et échoue sur dérive ; audit ELF : **7 définitions
natives, 0 dans DoomRPG.o généré, 0 unité desktop d'origine liée**.
SDL/clip/couleur/rendu et framebuffer logique partagé **160×120 RGB565**
conservés ; aucun framebuffer secondaire, retour ZIP, `shapeData` ni
`mediaTexels`. Le `DoomRPG.c` généré reste compilé pour le reste
de son périmètre : son retrait total **n'est pas** revendiqué.

**CI du code : SUCCESS**, [run 38693375415](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38693375415),
avec test hôte [`doomrpg_presentation_host.py`](test/doomrpg_presentation_host.py)
(1 600 opérations mixtes, équivalence des corps, raster/clip/RGB565
simulés, sentinelles, couleur/font/present) et trois profils
PlatformIO + audits compiledb/ELF. Mesures **RAM statique / Flash** :
normal `esp32-cyd` **50 976 / 809 565 B** ; trace **51 024 /
826 041 B** ; bringup **51 128 / 830 089 B**.
Ce sont des métriques CI, sans gain FPS/latence revendiqué ; le
raster hôte simulé n'est pas une mesure de la dalle physique.

**Validation utilisateur sur le vrai CYD, firmware normal : PASS ciblé
de non-régression visible**, avec mouvement et rotation animés,
dialogues paginés/continuation, portes animées et événement mixte
`event=74` (six SHOW), ramassage de la clé jaune, HUD/HUB,
combat chiens/zombies/Troop, attaques et ripostes multi-animations,
chaîne de trois barils `283→276+303` et SAVE/LOAD V11.
Après ouverture de la porte `line=87`, une activation
`[MONSTERACT] ACTIVE sprite=10 ... activeCount=21` est observée.
Sauvegarde `slot07` **dos au monstre**, `pos=1632,992 angle=192` :
`monsters=30/966ac091`,
`topology=43/14ce1a4e`, `positions=30/eb9553d2`,
`activation=21/aca2058f`. LOAD restitue ces **quatre FNV exactement**,
`[MONSTERACT] RESTORE activeCount=21 orderCount=21
stateFNV=aca2058f`, puis sans tourner la caméra,
premier `PASS_TURN` : `sprite=10` attaque depuis **BACK** ;
`HP 34→31, armure 20→18`, `DAMAGECUE side=BACK`.
La sauvegarde ne prouve pas à elle seule que `sprite=10` a été
**créé** par SHOW : la ligne d'activation indique
`source=bsp-render-visible`. Cet essai valide la persistance de
l'activation de **ce** monstre, sans résoudre le précédent incident
spécifique à des monstres effectivement apparus par trigger.
`shapeData=0x0 mediaTexels=0x0` après LOAD, `heap8=112128`
et `largest8=86004` stables pendant les tours montrés.

**Restent ouverts, hors périmètre** : cause des répétitions
`[NATIVEFRAME] LEGACY_GUARD → SPAN_OOB → RECOVERED`
(vues pendant ce playtest ; recovery bornée, pas correction) ;
investigation de l'ancienne activation post-trigger après LOAD ;
rendu, son et autres fonctions desktop encore différés ;
preuve de parité pixel-à-pixel sur TFT ou gain de performance non établie.
Les modifications post-PASS de ce jalon sont **documentation uniquement**.





---

<a id="record-9d3164a302e13088"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3405`

## Consolidation : six primitives DoomRPG transférées en natif — CI PASS / CYD PASS ciblé (2026-10-15)

Branche `agent/esp32-extract-doomrpg-pure-primitives` créée depuis le
**main exact `bb5b599fbc56c39bd5ddf4a48bc4bd2cfb7cad0c`** après
PR #211. Frontière de code `9fec89d17ab028062477421277422d448e810679`.
Premier lot P1 après le retrait de Render.c : six corps réellement liés
`DoomRPG_FixedMul`, `DoomRPG_FixedDiv`, `DoomRPG_shortAt`,
`DoomRPG_shortAtNext`, `DoomRPG_intAt`, `DoomRPG_intAtNext`
passent dans l'owner permanent sans état
`src/esp_doomrpg_primitives.c`. Le générateur supprime leurs six définitions
de la copie `DoomRPG.c` et contrôle leurs signatures, CRC de référence et
équivalence textuelle stricte de chaque corps. Le vrai `src/DoomRPG.c`
desktop reste intact/test-only. Aucun changement de comportement volontaire,
de RNG, horloge, PAK, framebuffer, SAVE V11, activation ou gameplay.

Test hôte ajouté au workflow : comparaison des vrais corps natifs contre
six corps desktop isolés, **60 000 vecteurs seeded**, encodage
little-endian/offsets et frontières de signes/saturation (sans couvrir
toutes les combinaisons 32 bits ni prouver un ELF bit-identique).
La **CI [38645127794](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38645127794)
est SUCCESS** sur le SHA de code, comprenant tests hôte, builds normal,
trace et bringup et gardes compiledb/ELF. Mesures du runner GitHub Actions
sur le SHA de code (RAM statique / Flash) : normal **50 976 / 809 569 B**,
trace **51 024 / 826 025 B**, bringup **51 128 / 830 073 B**.
Par rapport aux derniers nombres publiés avant ce lot
(50 976 / 809 593 ; 51 024 / 826 041 ; 51 128 / 830 089),
RAM statique inchangée, Flash -24/-16/-16 B. Ce n'est **pas**
une comparaison stricte de neuf sections ALLOC ni un gain FPS/heap revendiqué.

**Test matériel fourni par l'utilisateur (normal demandé, logs Serial sans
fingerprint SHA firmware) : PASS ciblé boot / LOAD / déplacement / combat.**
Boot : ESP32-D0WD-V3 240 MHz, 4 MB, **PSRAM=0**, TFT 320×240 /
framebuffer logique 160×120 RGB565 38 400 B, SD montée, PAK indexé
241 entrées, menu opaque READY. LOAD du slot 07, SAVE **V11**, map 1
`/intro.bsp` (CRC `623f34e4`), restauration annoncée exacte des
overlays ressources/scripts/lignes/topologie/positions/activation,
`ENGINESESSION READY` et `shapeData=0x0 mediaTexels=0x0`.
Un mouvement vers l'avant est présenté et commité une fois
(`tile=552->520`), une porte jammed-door est ouverte par attaque
(`line=413`), le sprite 106 est activé lors du rendu puis reçoit trois
COMMIT de combat (**HP 7→5→3→0**), mort/cadavre présentés.
La retaliation committée fait **HP joueur 27→23** et montre
`DAMAGECUE side=FRONT redBorder=visible`, `VIEWFLASH EXPIRE`
à 504 ms. Session prête : `heap8=112328 largest8=86004`,
`RAMBUDGET HEADROOM_OK`. Aucun fatal, rollback fermé signalant un
échec, ni divergence RNG dans la capture.

**Limites :** aucun checksum de binaire flashé, de comparaison hardware
avant/après, de parcours save *écrit* puis relu dans cette capture, ni de
parité complète du renderer/simulation. L'incident zombie invisible ou
activation post-LOAD reste **ouvert** : la capture atteste activation
du sprite 106 dans ce parcours, pas la résolution de l'autre reproduction.
Le commit de clôture suivant est **docs-only** ; aucun firmware différent
n'est introduit. PR [#212](https://github.com/Kharn27/DoomRPG-RE/pull/212)
présentable au merge après ce PASS ; jamais de merge automatique.

Suite : migrer de façon séparée images / PAK / adaptateurs SDL liés, puis
RNG, clocks, config et racines avec leurs lifetimes explicites. Ne pas
regrouper les 1 600 B d'états historiques de `DoomRPG.o` ni retirer
un wrapper gameplay sous prétexte de réduire le nombre de TU.






---

<a id="record-c4c36027d0f75393"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3755`

## Consolidation des diagnostics de mouvement — logiciel testé (2026-10-13)

Même branche, parent documentaire `e12abcd`. Premier lot performance borné :
**19 sites** de diagnostic dans les six owners mouvement/tour existants ;
16 détails succès/collision deviennent TRACE-only, 3 témoins mixtes restent
visibles en INFO sur échec (prepare refusé, rollback position/RNG non exact,
publication de membre échouée). DEFER/FATAL/ROLLBACK, réservations RNG et les
couples attaque-probe/retaliation du watcher restent visibles. BEGIN/COMPLETE
et ORDERED-DISPATCH conservent le résumé de tour. États, ordre, tirages, frames,
timers/cadences et formats save inchangés ; aucun owner fusionné/supprimé,
toujours 158/152.

Motivation chiffrée sur la capture Troop/zombie fournie : **37 lignes / 8 060 B
de succès** retirables sur 16 833 B (~47,9 %). Équivalent UART 115200 8N1 :
699,7 ms de ligne, **pas** un gain CPU/FPS mesuré ni une garantie d'autant de
latence gagnée (buffers/ordonnancement non mesurés). Le coût des redraws monde
par monstre et des animations demeure ; ne pas raccourcir l'idle final pour
accélérer. Trois redraws successifs affichent le même FNV `7aa4ab0f` dans
la trace : indice de pixels inchangés, pas une preuve d'invisibilité ni un
motif pour sauter un rendu d'après son hash. La géométrie doit être préflightée.

Builds normal/bringup locaux PASS ; RAM/Flash **47 680 / 805 649 B** et
**47 832 / 825 861 B** (normal **−2 692 B Flash**, RAM statique inchangée,
aucune nouvelle allocation gameplay).
Les **neuf sections allouées bringup sont byte-identiques** au parent avec le
même toolchain ; aucune identité binaire annoncée pour INFO. Tests : syntaxe
et préprocessing des six vrais TU aux niveaux INFO/TRACE, 16 sites exclus en
normal, trois guards conservés, capture/admission réelles à deux niveaux avec
leurs dépendances mockées ; ASan/UBSan du gate PASS local (LeakSanitizer désactivé
sous ptrace). **CI distante PASS** sur le code
`3910a7cc7e0cc48eeda848c49698463f6837b057` : les 16 étapes hôte, les deux
builds et la garde des exports retirés
([run 38437582969](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38437582969)).

Pas de nouvelle frontière gameplay dans ce lot ; pas de nouveau PASS matériel
attribué. Pour juger le gain ressenti, jouer avec **esp32-cyd normal**, pas
bringup qui conserve tout le texte. Si la latence reste forte, prioriser les
rendus hors champ après preuve d'activation/automap/overlay/rollback, puis la
réservation audio ; aucun backend sonore ni buffer audio ajouté ici.




---

<a id="record-1dfd54df1733dc40"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3937`

## Consolidation architecturale — lot post-load Junction (2026-10-13)

Base auditée exacte : `9d203e525a4b8736fadfd34aaf693423bff7f602`, après le merge
de la PR #208. Rapport et priorités :
[`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md), inventaire des 183 sources
de base dans le CSV associé. Le premier lot retire neuf sources et neuf headers
du ladder historique Junction, 1 691 lignes et 45 exports sans consommateur
extérieur ; aucune section allouée dans normal/bringup, déjà avant retrait.
Après : 174 sources / 165 headers include, sans nouveau propriétaire production.

Vérification locale : builds normal et bringup PASS ; les neuf sections non
vides `SHF_ALLOC` de chaque ELF sont strictement identiques avant/après,
adresses/flags/alignement/taille/octet par octet compris (NOBITS par layout).
RAM/flash utiles inchangées : normal 47 680 / 802 633 B, bringup 47 832 /
820 313 B. Pas de gain RAM revendiqué pour les 108 B de markers des objets
éliminés ; ils étaient déjà absents des ELF. Tests comparateur et garde CI
d'absence d'exports ajoutés. Frontière de code :
`1bd1120550040d0b7060f537bc13783b64af7a5b` sur
`agent/esp32-consolidate-postload-junction`. CI distante
[38385323228](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38385323228) :
**SUCCESS**, tests hôte, builds normal/bringup et garde des exports retirés.
La clôture suivante est docs-only ; aucun nouveau firmware n'est modifié.

À la frontière du lot 1, les tests C/outil du workflow passaient localement,
mais trois fixtures hors CI (SYS touch, level progress, death menu) étaient
désalignées avec les APIs de la base : mocks manquants, pas un PASS. Cette
dette est réparée dans le lot 2 ci-dessus, sans modifier le code firmware testé.

Aucun nouveau trajet exécuté ni PASS matériel revendiqué. Aucun octet chargé
ne change dans cette comparaison contrôlée : pas de reflash/PASS CYD exigé pour
ce lot. RNG, rollback, save V11, PAK et invariants renderer restent hors mutation.
Les preuves/limites matérielles de PR #208 et des autres jalons restent celles
ci-dessous ; ce retrait ne résout aucune de leurs anomalies ouvertes.




---

<a id="record-8f1535c290a46c7c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4126`

## Functional parity ledger — original Doom RPG vs native ESP32

Status vocabulary: **native-validated** = original behavior reproduced and exercised on hardware; **native-partial** = live behavior with recorded gaps; **disconnected/deferred** = legacy call removed/stubbed but user-visible behavior still to reproduce; **compat-only** = old ABI retired because a separate native owner replaces it; **unverified** = original function exists/migrated but runtime invocation not yet shown. Never use a linker/build PASS alone as behavior parity.

| Original family / behavior | Native state / owner | Remaining proof or missing feature |
| --- | --- | --- |
| World BSP visibility and rendering | native-partial: compact runtime + native wall/plane/sprite renderer | Packed-wall guard recovery and some VIEWANIM WORLD_RENDER fallbacks still occur; regression-path investigation pending |
| Screen floor/ceiling solid fill (`Render_renderFloorAndCeilingSolidBG`) | **unverified invocation**, implementation migrated unchanged | First-session regression PASS SHA `0503b08b`; direct-call witness not recorded |
| Framebuffer fade (`Render_fadeScreen`) | **compat-only, retired from production linkage**; no native ABI export | Death fade **native-validated** in SHA `2e541ab8`; prove whether this specific ABI is actually called |
| Player death fall + fade + death menu | native-partial: `PLAYERDEATH` | Fall/fade/death menu real-CYD PASS; legacy shake and death sound intentionally deferred; test LOAD/RETRY from death menu separately |
| Monster activation, movement, retaliation, attack animation | native-partial: `MONSTERACT/MOVELIVE/RETAL/ATKVIS` | **Imp ranged attacks: CYD PASS (2026-10-11)**; generic projectile/attack sound/message/pain face/shake and movement interpolation parity still open |
| Save/load original world semantics | native-partial: save V11 and read-compatible V1–V10 | LOAD animation fallbacks, loaded live-monster lifecycle and older save coverage remain |
| Original sound/music | disconnected/deferred: `AUDIOINTENT` silent backend | Implement native playback independently; don't revive legacy Sound object |
| Legacy plane-test functions / BSP traversal / map loads | compat-only: production `esp_legacy_render_reject.c`; normal owner native | Reject stubs are not validated positive invocations; any missing original effect must get a native owner, not a fallback |
| Legacy `Render_draw2DSprite` / `shapeData` decoding | **production legacy ABI retired**; native weapon/sprite assets read packed PAK | Weapon/HUB visuals are native; **remaining original overlay/effect parity OPEN**, do not restore map-wide `shapeData` |
| Legacy berserk postprocess (`Render_setBerserkColor`) | **disconnected/deferred**: desktop reference retained; ABI absent in both CYD profiles after generated Render retirement | **Berserk red-tint behavior parity remains OPEN**. Audit original trigger, timing and native HUD/framebuffer owner before claiming reproduction; never silently re-enable legacy SDL texture writes |

Update this ledger whenever a legacy function is unlinked or a corresponding native behavior becomes hardware-validated; historic milestones live in Git, not in 123 separate files.




---

<a id="record-72b5b06a738d2203"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4145`

## PR #277 — Root-B, `DoomRPG_t::errorStr[64]` retiré côté CYD : PASS matériel (9 novembre 2026)

**Code réellement soumis au test** : `cecab8f6d123e0330860398b8d676a823b09a79a`, [PR #277](https://github.com/Kharn27/DoomRPG-RE/pull/277), base de développement `main=99179777b227c3738f3bc6f72359f81e621ec511`. Le buffer d'erreur `errorStr[64]` n'a aucun lecteur natif ; `DoomRPG_Error` possède déjà `char errMsg[256]` local et `vsnprintf`. Retrait du seul `DoomRPG_t` ESP32 normal/bringup/trace ; desktop et oracle géométrique conservent le membre. `DoomRPG_t` **264→200 B** (−64 B structurels), `Render=112`, `Game=0`, `Canvas=40`, total structures affiché **848 B** ; aucune revendication de gain net heap. `graphSetCliping` et sa garde de sécurité intro, fatal/logging, rendu, SDL et PAK intacts. Test hôte `native_root_errorstr_retirement_host.py` : vraies ABI positives desktop/oracle, négatives trois CYD, scan natif fail-closed ; [CI push #42543097197](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42543097197) et [CI PR #42543136956](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42543136956) **SUCCESS**, trois firmwares compilés.

**Vrai CYD `esp32-cyd`, log `device-monitor-261109-021812.log` : 1385 lignes / 164150 octets**, boot inclus (`Engine structs: Render=112 Game=0 Canvas=40 Total=848`, `CORE DoomRPG used=216` avec coût allocation). OPTIONS/VIDEO/LUMINOSITÉ 100→50 persistée ; START, prologue, Entrance `c3882516`, portes/dialogue 26→19, ressources et caisse, premier EXIT ; LOAD V11 slot04, Malwrath sprite322 **3 ripostes triples projectile204 terminées**, mort par attaque hache, drop et pickup, second EXIT. **2× `HEADROOM_OK`** (marges heap8 51904/51092 B), `largest8=86004` en session ; **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (frame `1945fafa`) ; `shapeData=mediaTexels=NULL`, zéro panic/WDT observé. **Quatre diagnostics `NATIVEFRAME BOUNDARY-INLINE`** restent présents, non liés de manière démontrée à Root-B. HELP, death/RETRY, SAVE neuf et endurance ne sont pas couverts. **PASS ciblé, code testé figé, suite documentaire uniquement sur cette PR** ; aucun test matériel des profils bringup/trace.

---




---

<a id="record-4ba84cba62ab43e8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4161`

## PR #282 — Root-D/B : retrait groupé 36 B du root desktop — PASS CYD (10 novembre 2026)

**PASS matériel confirmé sur firmware normal `esp32-cyd`**, avant fusion, code vérifié `d1661f63bb062fbe721972032a9bfc39fd2d866c` ; [PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), [CI combinée #42716960340](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42716960340) **SUCCESS (2 checks)**. Ce commit inclut l'intégration à deux parents de `main=91cdacae0ffd1856b57dc0b91d097f90ef71e01f` ; ne pas confondre avec le premier SHA D/A `7af835d58b7e6b00a33e70a559ade69337fe4a36` déjà validé séparément.

**Retraits ESP32-only** : après D/A `closeApplet` (4 B), D/B protège désormais pour desktop/oracle seulement **6 pointeurs** `entityDef`, `combat`, `hud`, `menu`, `particleSystem`, `sound` (24 B), et **2 scalaires** `errorID` / `upTimeMs` (8 B). `DoomRPG_t` **196→160 B (-36 B)** au total ; structure agrégée `Render=112 Game=0 Canvas=40 Total=808` ; allocation physique de root `[CORE] DoomRPG used=176`, tout concorde. Ne PAS retirer `random` (cadence réelle), `imageMemory` (compteur modifié par les images natives), `graphSetCliping` (garde intro), `player/game` (sentinelles NULL utilisées), `menuSystem/render/doomCanvas` (propriétaires réels). `DoomRPG_FreeAppData` préserve l'ordre de libération des propriétaires vivants ; extraction/test hôte 4096 itérations, garde ABI négative CYD normale/bringup/trace et positive desktop/oracle, inventaire 352 fichiers natifs, et `_Static_assert` Xtensa 32 bits.

**Preuve Serial : `device-monitor-261110-002822.log` (2265 lignes / 283480 octets)** ; ouverture contenant 2 lignes `ALIVE` avant nouveau `POWERON_RESET`, vrai ESP32-D0WD-V3 240 MHz, flash 4MB, PSRAM=0, PAK=241 entrées, framebuffer 160×120 RGB565 et `shapeData/mediaTexels=0x0` sur toutes les frontières tracées. **START → prologue → Entrance**, rotations/mouvements, porte 275, dialogues opcode 26/8 avec reprises 19, caisses transformées et pickups ; icônes miniatures PAK 24×24 non bloquantes **20 SOURCE / 20 START / 20 END**, y compris `crate-loot`. Premier menu **EXIT** propre ; **LOAD V11 slot04 5604 B** avec états du monde restaurés ; porte 113, Malwrath322 avec 3 ripostes en 3 tirs, mort et drop, combat avec autres ennemis, second **EXIT** propre. **6× `MONSTERRETAL COMMIT`**, **6× `MONSTERCOMBAT COMMIT`**.

**2× `RAMBUDGET RESERVE advisory=HEADROOM_OK`** (marges8 **28404 / 27592 B**, DMA 69364 / 68552 B), **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=3721ecf7 session=off resident=empty`**, menu final `heap8=130872 largest8=86004`. **Aucun crash, panic, watchdog, failed ou error fatal**. **19× `NATIVEFRAME BOUNDARY-INLINE`** diagnostiques préexistants, non attribués au Root-D : sujet indépendant, pas une preuve de corruption de ce retrait. HELP et death/RETRY non testés. Le log n'inclut pas un hash de firmware : attribution au SHA conforme à la procédure de flash utilisateur. **PASS matériel ciblé D/B ; le SHA de code est figé**, tout commit restant avant la fusion doit être docs-only ; nouvelle combinaison sur `main` plus récent => CI obligatoire.

---




---

<a id="record-63598832b2dbe22d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4173`

## PR #282 — Root-D/A : retrait `closeApplet` desktop — PASS CYD, extension groupée en cours (9 novembre 2026)

**SHA code matériel vérifié** : `7af835d58b7e6b00a33e70a559ade69337fe4a36`, [PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), issue native root. `DoomRPG_t::closeApplet` conservé sur desktop et oracle géométrique, retiré uniquement de l'ABI CYD normal/bringup/trace ainsi que sa seule écriture native. **Structure DoomRPG 196→192 B** ; boot `Engine structs Render=112 Game=0 Canvas=40 Total=840` ; allocation Root `[CORE] DoomRPG used=208` contre 212. `imageMemory`, `graphSetCliping`, `errorID`, RNG, PAK, rendu, gameplay, SDL, fatal restent inchangés. Gardes ABI desktop+oracle/CYD et scan sources strict ; [CI #42707539803](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42707539803) SUCCESS, premier run rouge seulement à cause d'une assertion du nouveau test matchant la chaîne de commentaire de la `_Static_assert`, corrigée sans retouche du moteur.

**Log matériel `device-monitor-261109-234232.log` : 1409 lignes / 171218 octets** ; boot ROM complet, classic ESP32-D0WD-V3 4MB flash, PSRAM=0, `[CORE] DoomRPG used=208`. START→ST_INTRO→Entrance, déplacements, tirs sur caisse transformée, objets, porte 275, dialogue 26→19, dialogue 8, arme Fire Ext, HUB→EXIT ; LOAD V11 slot04 (5604 B), porte 113, Malwrath sprite322 : **trois ripostes à trois tirs**, trois attaques joueur, monstre mort 11→0, drop medkit, deuxième HUB→EXIT. **2× HEADROOM_OK (marge8 30796/29984 B), 2× RESIDENTRESET released=18008 empty=1, 2× SYSEXIT MENU-READY FNV=1945fafa**, largest8=61428 dans gameplay et 86004 au menu, `shapeData/mediaTexels=NULL`, aucun panic/WDT/fatal. **10× NATIVEFRAME BOUNDARY-INLINE**, préexistants et non attribuables à Root-D. HELP/death/RETRY non exercés. **PASS seulement pour Root-D/A et le SHA testé**. L'utilisateur demande d'**étendre le retrait sur la même PR/branche #282**, sans multiplier les PR de 4 B : toute modification code ultérieure nécessite un nouveau test du firmware normal avant fusion. Aucun merge Root-D demandé.

---




---

<a id="record-ea1aca61a3a4bb44"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4208`

## Frontières natives et propriétaires actuels

### Storage et cartes
- Backing PAK indexé et accès bornés SD/offsets ; catalogues natifs.
- `EspMapRuntime` compact immuable, accessors sémantiques sans allocations ; `EspMapState`, scripts, lignes/textures, automap et topologie sprite possédés explicitement.
- Identité carte via catalogue ; une nouvelle BSP **ne doit pas** nécessiter un renderer ou un moteur dédié par niveau.
- Les scripts/événements mutent des états explicites, avec rejet des cas non supportés et rollback là où requis.

### Gameplay et UI
- Intro et premier rendu, menu principal tactile, Help/Options, START new game, LOAD checkpoint natif, HUD/HUB, interactions, portes, pickups, armes, ennemis, mort joueur, changement de carte et checkpoint natif ont des chemins ESP32-native.
- Sauvegardes : le format V9 inclut la topologie et l'état spatial monstres/destructibles ; la compatibilité V8 est ciblée (ne rejoue pas arbitrairement les scripts).
- Les parties gameplay vivantes ont leurs propres propriétaires : actions joueur, mouvement/attaque des monstres, état du monde, rendu, feedback et save/load. Ne pas rétablir les structures desktop comme autorité.
- Détail des invariants de modules : [`ARCHITECTURE.md`](ARCHITECTURE.md).

### Menu de mort — candidat graphique, hardware à confirmer

- Refonte limitée à la présentation : palette industrielle et polices HUB
  partagées, titre rouge, quatre cartes alignées avec indications d'état.
- LOAD actif en ambre avec checkpoint ; sinon `NO SAVE`. Junction/Retry/Main
  restent fail-closed et affichent `NOT AVAILABLE`. Aucun nouveau backend.
- `MAIN MENU` du menu de mort est distinct du retour `SYS → EXIT TO MENU`
  fonctionnel du HUB. Ce dernier est inchangé par la refonte graphique.
- Chute, fondu, admission à 3000 ms et dispatch LOAD conservés ; pas de nouvel
  asset, framebuffer ou état permanent. Propriétaire de mort : toujours 28 B.
- Build local `esp32-cyd` : PASS, RAM statique 45056 B / flash 774713 B.
  Test host `test_death_menu.c` : PASS, timing, rendu, hitboxes, guards et routes
  avec backends mockés ; aperçu du vrai painter inspecté avec/sans sauvegarde.
- Validation CYD du nouvel aspect et du LOAD après mort encore à faire, selon
  le protocole de [`DOCUMENTATION.md`](DOCUMENTATION.md#présentation-du-menu-de-mort).

### Render — frontière de désengagement en cours
- `Render_t` 1532 B ; aucun retour des gros membres historiques.
- Le normal `esp32-cyd` a les propriétaires permanents `render_startup_bridge.c`, `esp_render_geometry_primitives.c` et `esp_legacy_render_reject.c` pour les familles déjà migrées.
- `Render_initColumnScale`, `Render_cullBoundingBox`, `Render_transform2DVerts`, `Render_clipLine`, `Render_clipVertex`, `Render_projectVertex`, `Render_occludeClippedLine` sont natifs ; calcul fixed-point `FIXED_VERSION=1` restauré pour la parité legacy.
- `Render_findEventIndex`, `Render_relinkSprite`, `Render_renderBSPNoclip` et trois fonctions plane-test sont retirés du production legacy, via des compatibilités **fail-closed** là où nécessaire. `Render_freeRuntime` a un propriétaire natif.
- Depuis le jalon b941048, Render.c n'est plus généré/compilé dans aucun profil CYD : la cartographie a prouvé zéro code lié en normal et seulement sept primitives géométriques bringup, désormais fournies par l'owner natif existant.
- Les références desktop restent hors firmware pour les tests différentiels ; les builds normal/bringup passent. Le normal chargé est strictement identique dans la comparaison locale ; le binaire bringup change, sans PASS matériel revendiqué.
- Les validations de retrait sans appel effectif sont des **PASS de non-régression**, pas des preuves que les stubs ont été invoqués.
- `SYS EXIT` éprouve le reset résident natif ; il ne prouve **pas** l'exécution directe de `Render_free` / `Render_freeRuntime`.




---

<a id="record-5ac91f96e1d6f3be"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:453`

## ARCH-RC24 — « FINISH HIM » : 0 wrapper GNU DoomRPG production (22 novembre 2026, PASS CYD borné)

[Rapport hardware / limites / suivi](MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md), [PR #414](https://github.com/Kharn27/DoomRPG-RE/pull/414). Depuis main intégrant AUDIO-LOAD-V11 #415 (`826780ff72f43819945d5e1e8028935163a5cc1e`), la dernière API sous GNU `--wrap`, `Esp32PlatformVideo_present`, est **une façade C native permanente** : suppression one-shot puis filtre loading/WAIT_STATS/LEVEL UP puis `EspNativeGameplayActionEngine_present()`; les owners directs emploient `Esp32PlatformVideo_presentBase()` / `EspNativeGameplayActionEngine_presentBase()` sans interposition. **0 GNU wrapper DoomRPG production/trace/inverted, 3 diagnostics bringup**, sans nouvel allocateur, ZIP, map-wide heap, copie du framebuffer ou changement du LCD. Candidate code `9c529dc9bdd95b07b298e7ee13e8ae26812ec9f6`; 14 mutants sur corps C réels et quatre ELF vérifiés ; double CI combinée [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983817913) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983821696).

Le vrai classic CYD `esp32-cyd` (capture `platformio-device-monitor-261122-052553.log`, 4150 lignes / 478175 B / SHA256 `71110bfef9c23bf3e5552ee07733028b22ad1237990f383b8288adfade4714bb`) : 99 animations finalisées, 10 portes (dont cinq fermetures différées HOLD/RELEASE), 24 pickups et miniatures, 16 dialogues, 5 combats et 5 ripostes, EXIT→LOAD V11 slot04→EXIT, deux HEADROOM_OK et reset `empty=1`, `shapeData/mediaTexels=NULL`, aucune panne. **Musique LOAD de #415** confirmée `ready=1 failClosed=0`, `M_STALKS.wav heap8=48568 après ring`, 0 underrun/recovery sur 5 terminaisons audio, SFX non perdus. **Limites :** `WAIT_STATS`, `LEVEL UP` et CHANGEMAP non joués ; pas de SHA firmware dans Serial, test matériel borné.

Deux constats d'amélioration indépendants de RC24 : [#419](https://github.com/Kharn27/DoomRPG-RE/issues/419) SFX premier Shotgun retardé après aide (pack lease), [#420](https://github.com/Kharn27/DoomRPG-RE/issues/420) petite latence ressentie et potentiel coût police Doom SD, déjà visible avant RC24 ; comparaison non contrôlée, besoin A/B. **Ne pas modifier RC24 pour ces pistes.** Gel du code après PASS ; clôture docs-only puis double CI finale, PR merge-ready sans merge automatique.

---




---

<a id="record-c1987f807d032b3a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:513`

## ARCH-RC19 — lectures BSP dynamiques sans GNU wrappers

[PR #398](https://github.com/Kharn27/DoomRPG-RE/pull/398) ; [preuve hardware et limites](MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md). Les getters publics `EspMapRuntime_getLine` / `EspMapLineState_view` conservent la composition scoped renderer ; les feuilles immuables/mutables `Base` remplacent les `__real_` sans refaire la mécanique `renderTurn`. **8 wrappers production, 11 bringup** ; vrai CYD : NEW GAME + LOAD V11, 44 previews, 4 portes complètes, 2 HOLD→RELEASE, 2 resets propres, 2 HEADROOM_OK, 5 audits FIFO sans overflow, zéro underrun/recovery, une seule mesure `gapsOver90us=1`. Premier CI échoué sur le harnais historique périmé et corrigé sans changer le firmware : final CI à confirmer avant merge. Attribution firmware par contexte seulement, pas SHA dans Serial.

---




---

<a id="record-e086bf35654cd471"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:543`

## ARCH-RC16 — MOVE transaction native sans GNU --wrap, PASS CYD borné (PR #389)

[Rapport RC16](MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md) : 2 wrappers `Dispatch_commitMove/rollbackMove` remplacés par façades `MoveEvents` appelant des feuilles `Base` du dispatcher ; `PlayerView_commitPreparedMove` reste wrap (ramassages différés). Inventaire 14 production/17 bringup, quatre builds CI code SUCCESS, 4 vraies fonctions C compilées + 15 mutants rejetés. Capture CYD 3701 lignes : 83 déplacements commit, dialogue MOVE opcode26, 14 portes complètes, 7 HOLD/RELEASE, EXIT → LOAD V11 → décès → MAIN, 2 nettoyages empty, RAM HEADROOM_OK. 99 overflows AudioIntent antérieurs à #390 hors scope, rollback fautif non injecté, Serial sans SHA firmware. **PASS matériel strictement borné**, rapport ajouté docs-only après test.

---




---

<a id="record-7064a49125933d2d"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:708`

## ARCH-RC1 — retrait mesuré de deux déclarations bringup obsolètes (16 novembre 2026)

La [PR #355](https://github.com/Kharn27/DoomRPG-RE/pull/355), créée sur le `main=34b9ddce42354fa65cbcf1e7b81aae1568a4ac6f` fusionné #354, élimine uniquement deux vieux flags `-Wl,--wrap=DoomRPG_probeNativeMenuSpriteFrame` et `-Wl,--wrap=DoomRPG_probeNativeMainMenuOverlay` du profil bringup. L'ARCH-RC0 avait prouvé **zéro symbole lié** pour ces deux sondes ; pas de suppression d'un owner firmware actif. Les vérifications [ARCH-RC1](MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md) imposent maintenant **45/45** flags/owners liés dans normal, inverted et trace, **48/48** bringup, avec témoin direct pour chacun, trois adaptateurs de logs du toolchain séparés et refus d'un flag retiré réintroduit. Les essais négatifs et quatre vrais ELF restent testés par CI. Double CI du code `7c7e429c29e117840fbf6016d559ddb2d7b8210b` **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782887871) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782850481). Aucun code source de jeu, moteur, écran, son R2e ou données modifié ; **pas de nouveau PASS matériel**, pas de gain SRAM revendiqué. Étape suivante R-C2 : étude du corps et consommateurs de la première véritable interposition native, puis changement strictement isolé et test CYD. R-B attend toujours une preuve pixel full-frame originale.

---




---

<a id="record-06dfe5ef3d4be1a7"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:714`

## ARCH-RC0 — inventaire des interpositions du linker avant refactorisation (16 novembre 2026)

Après fusion #351 sur `main=4844d4da3c65e7b4fd9ea4117a76ac676d23e764`, [PR #354](https://github.com/Kharn27/DoomRPG-RE/pull/354) ajoute un **audit hôte/ELF, sans toucher au firmware**, documenté dans [le milestone](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md). Le test `ESP32/test/native_wrap_linkage_inventory_host.py` lit les véritables déclarations `-Wl,--wrap` de `platformio.ini` et les preuves `nm -S`/`objdump -d` de chacun des quatre `firmware.elf`. Les deux releases utilisent **45 wrappers métier liés avec un témoin d'appel direct chacun** ; trace idem, bringup **48/50** (deux vieilles sondes sans symboles liés). Trois wrappers des logs ESP32 sont reconnus séparément comme toolchain ; tout autre wrapper lié non déclaré est refusé. Les JSON natifs sont publiés dans les artefacts CI, sans assets. Code `74a3ab8531f6beb574f436fa5cc0ed7e7b6a519a`, double CI **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781252701) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781245851). **Un appel direct désassemblé n'est pas une preuve de son exécution durant une partie** : cette cartographie n'autorise aucune suppression automatique des interpositions. Pas de changement rendu/audio R2e/PAK/SDL/FB/panneaux, aucun nouveau PASS matériel. Prochaines étapes : preuve full-frame desktop originale avant R-B, puis suppression **une frontière à la fois** en R-C avec parity et test CYD.

---




---

<a id="record-4c4abb00649695cf"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:720`

## Architecture post-SDL — fermeture officielle côté firmware et direction ESP32-native (16 novembre 2026)

Le [rapport d'audit post-SDL](ARCH_POST_SDL_AUDIT.md) / [PR #351](https://github.com/Kharn27/DoomRPG-RE/pull/351) part du vrai `main=c3be0e7b9bb1a5b521a3962bc0210065add8214f` après #349 : **aucun SDL réel ne subsiste dans le firmware**. Les 21 C desktop historiques sont des oracles, et les anciennes ABI/headers SDL de test restent volontairement sous `test/oracles`. La CI a désormais une preuve `.d` + ELF directe sur chacun des **quatre** firmwares (le profil inverted était auparavant couvert par parité des moteurs, sans scan F30 propre). Code `5c2e83a2bf8035927a1835b358d85d190395c03f`, deux runs **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778489195) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778458637). Cette PR est exclusivement CI/docs ; aucun changement firmware, LCD ou audio R2e, et aucun nouveau PASS hardware.

**Suite non-SDL** : [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340). Avant de découpler le vrai sampler mural de la résolution du successeur PAK (R-B), compléter les preuves pixels originales full-frame et les cas négatifs, puis une petite interface immutable/cache borné et des tests fail-closed ; poursuivre plus tard la réduction progressive des **45** `--wrap` du build normal (R-C) et les imports de headers legacy par consommateur (R-D). Garder `shapeData==NULL`, `mediaTexels==NULL`, le PAK natif, le framebuffer 160×120 RGB565 et un moteur partagé entre les deux dalles. **Le chantier SDL-F est clôturé, pas le travail de qualité architecturale.**

---




---

<a id="record-c383addbf73b0e4d"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:728`

## SDL-F36 — `SDL.h` rejoint les oracles : plus aucun header SDL dans les includes firmware (15 novembre 2026)

Après fusion de [#348](https://github.com/Kharn27/DoomRPG-RE/pull/348) et base GitHub exacte `3fb287dc759cc6bd6d121b18a4a3f4d8fb8f9355`, [PR #349](https://github.com/Kharn27/DoomRPG-RE/pull/349) déplace `ESP32/include/SDL.h` en `ESP32/test/oracles/SDL.h` sans modification du blob `da1040d4fa36f70cafe1141f0d6e573741a3d575`. Le header reste exécutable dans les probes de référence SDL-A, desktop et geometry, avec chemins d'includes hôte explicites dans les anciens tests et la CI. Le pré-script SCons rejette un SDL.h revenu sous `ESP32/include` ou manquant sous `test/oracles`, deux scénarios adversariaux réels. Le nouveau test F36 contrôle types C11/ABI et blob exact. Après F35 (`SDL_mixer.h`), **plus de header SDL dans `ESP32/include`**, sans effacer le comportement de référence. Les anciennes branches `#include <SDL.h>` host/geometry et leurs signatures SDL ne sont pas automatiquement supprimées : la véritable fermeture native est vérifiée par les fichiers GCC `.d` F30 et les ELF. Aucun changement `ESP32/src`, du moteur natif partagé, des deux écrans, gammas, framebuffer, PAK ou gameplay. Double CI code [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765337965) **175/175 SUCCESS** et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765333693) **174/174 SUCCESS**. **Pas de flash CYD requis** pour cette isolation hôte. [Rapport de milestone](MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md).

---




---

<a id="record-05584745faa40804"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:752`

## SDL-F35 — `SDL_mixer.h` est désormais uniquement une référence hôte (15 novembre 2026)

[PR #348](https://github.com/Kharn27/DoomRPG-RE/pull/348) : le shim `SDL_mixer.h` n'est plus proposé dans `ESP32/include`. Son blob Git historique `59fe49318cb550277f999b5c6307c746eb7f6ad8` réside sans aucune modification dans [`test/oracles/SDL_mixer.h`](test/oracles/SDL_mixer.h). Les tests hôte F23/F31 utilisent explicitement ce répertoire et continuent de compiler les vrais `Sound_t` / `SoundChannel_t` en C11 avec parité native/desktop/geometry ; F35 ajoute un probe direct du blob et des types. Le pré-script de compilation rejette la résurrection du fichier en production et la perte de l'oracle, les deux cas étant réellement exercés dans le faux projet SCons. Le vrai `src/Sound.h` garde son type pointeur `Mix_Chunk` opaque pour le firmware (F31). Le shim `SDL.h` demeure volontairement disponible pour les autres références historiques. **Double CI source [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762478877)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762438757) : 173/173 SUCCESS chacun**, quatre firmware dont le profil inversé, parité compiledb et audit ELF. Aucun moteur ou rendu modifié ; aucun test CYD supplémentaire nécessaire pour ce déplacement seul. [Compte rendu](MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md).

---




---

<a id="record-454c80b78b41c5c8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:758`

## SDL-F34 — ancienne déclaration d'écran SDL rangée avec ses oracles (15 novembre 2026)

Sur [PR #346](https://github.com/Kharn27/DoomRPG-RE/pull/346), `ESP32/include/esp32_sdl_platform.h` rejoint les sources de référence `ESP32/test/oracles/esp32_sdl_platform.h` sans modification du blob Git `6d89897ebbcccaba4dd7e041520fc7776bae6142`. Le véritable shim `esp32_sdl.cpp` archivé continue de l'inclure depuis le même dossier, et l'oracle SDL-A hôte continue de compiler et exécuter ce code original. Le script de build et son test adversarial refusent explicitement la réapparition du header dans les includes firmware ou la disparition de son oracle ; le test SDL-F3 vérifie le hash du header et les imports des sources natives. Les headers `ESP32/include/SDL.h` et `SDL_mixer.h` sont préservés car des probes ABI host/geometry les compilent encore. [Milestone complet](MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md), [code CI run 43759889292](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43759889292) **172/172 SUCCESS**. Aucun changement de TU compilée, du moteur partagé, des données PAK, du rendu, de la configuration LCD ou du gameplay. Cette séparation source est **CI-only** : aucun flash ni PASS matériel nouveau requis.

---




---

<a id="record-4e2aff9ffb48d827"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:764`

## SDL-F33 — shim SDL historique classé comme oracle exécutable (15 novembre 2026)

Après [#344](https://github.com/Kharn27/DoomRPG-RE/pull/344), [#345](https://github.com/Kharn27/DoomRPG-RE/pull/345) retire `esp32_sdl.cpp` de `ESP32/src` **sans modifier un octet** de son code : l'implémentation originale vit désormais dans [`test/oracles/esp32_sdl.cpp`](test/oracles/esp32_sdl.cpp), SHA Git `b8385250706b8b5396c3f3808e5084ad1f318425`. C'est une source de référence pour les tests, pas le moteur CYD. `sdl_shim_permanent_host.py` continue de compiler/exécuter le shim hôte ; `sdl_f3_uncompiled_shim_host.py` épingle le blob ; `doomrpg_oracle_retirement_host.py` valide les refus du script SCons si le shim revient dans `src` ou si l'oracle manque. Le filtre source continue d'exclure le shim, et les contrôles compiledb/ELF valident quatre environnements. [Milestone et preuve de CI](MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md) : [run 43758021712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43758021712), **172/172 SUCCESS** avant documentation. Aucun changement du firmware compilé, des données PAK, du framebuffer, des gammas/polarités LCD ou des états gameplay. Aucune validation sur CYD nécessaire pour ce simple déplacement. Les `SDL.h` et `esp32_sdl_platform.h` restants sont des matériaux hôte/oracle ; les traiter dans un autre jalon si leurs dépendances le permettent.

---




---

<a id="record-c9119c735cd170dd"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:770`

## SDL-F32 — sources SDL BMP conservées uniquement comme oracles (15 novembre 2026)

Le vieux décodeur `Esp32Bmp_LoadRW` (SDL_RWops/SDL_Surface) et son header ne vivent plus dans `ESP32/src` ou `ESP32/include`, mais dans [`test/oracles/`](test/oracles/README.md), avec **les blobs Git exacts** `88a62dfd` et `f896aa52`. Ils ne sont pas de nouvelles dépendances runtime : les exclusions fail-closed `-<esp32_bmp.cpp>` et `-<esp32_sdl.cpp>` restent dans PlatformIO. Le runtime lit toujours les BMP depuis `/DoomRPG-ESP32.pak` via `EspNativeIndexedBmp_open` puis `EspNativeImage_loadPack` et `EspNativeTexture_adoptIndexed`. Les tests SDL-F22 et SDL-B7 lisent maintenant les oracles sans changer leurs octets, et l'inventaire compiledb/ELF demeure obligatoire pour chaque build. [PR #344](https://github.com/Kharn27/DoomRPG-RE/pull/344) : [CI de code 172/172 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43755597549), déplacement seul **sans changement firmware ni validation CYD revendiquée**.

---




---

<a id="record-fa4a8a04542efe4b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:787`

## Architecture R-A2b — capture native des golden frames et séparation SD/flash (15 novembre 2026)

[Protocole de test matériel](MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md) sur [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Le firmware normal `esp32-cyd` inclut temporairement `DOOMRPG_RA2B_CAPTURE=1` : maximum 48 lignes `[RA2B] FRAME` après des compositions cardinales publiées, avec les quatre FNV déjà calculés, les poses, les temps de phases et les lectures physiques PAK, **SD seek+read** versus **flash brute**. Rien ne copie le framebuffer, ne réintroduit le ZIP ni `mediaTexels` et ne modifie le rendu. Parseur hôte `ESP32/test/ra2b_frame_capture_host.py --self-test`, mode `--log ... --pak ... --out ...` puis `--compare ...` avec SHA-256 R-A2a et au moins 3 poses uniques après `ENGINESESSION READY`. Candidat source `f1e7e32ed0a8d7c1db5c28130281a041e63bfed6`, double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734342617) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734337269) **168/168 SUCCESS**. Normal RAM statique 80736 B, flash 861089 B. Le log matériel et le golden résultant **sont encore attendus** ; des FNV natifs ne prouvent pas la parité contre des pixels desktop non capturés. R-B pas démarré.

---




---

<a id="record-b045047e5d824d63"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:823`

## SDL-F30 — dépendances GCC transitives SDL absentes : PASS réel (14 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [rapport matériel](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base F29 `e74e53d1d7db0da5f09af1b72c085d7d4f0a7bf6`, candidat CI+CYD `50f5356d2991ec703dd48d3381ffc3f28c8feb82`. GCC `.d` de 171 C/C++ compilés × trois profils prouve **0 SDL.h et 0 SDL_Video.h** directs et indirects, après découverte `engine_stubs.c → Z_Zip.h → SDL.h` puis garde host/geometry-only de l'unique include ZIP. Original Git blob C intégral restaurable par oracle, desktop intact, 3 builds/ELF vérifiés [43598246206](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43598246206) **SUCCESS**, normal RAM statique 80736 B, flash 860177 B. Serial `platformio-device-monitor-261114-193843.log`, SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab` : boot sain, 0 PSRAM, SD/PAK, intro → Entrance gameplay, loot, portes, dialogues, combats et MONSTER3GOAL, EXIT / LOAD V11 slot04 / second EXIT, config menu, deux `RESIDENTRESET empty=1`, deux `HEADROOM_OK`, `shapeData/mediaTexels=0`, dernier ALIVE 220854 ms. Aucun test de nouvelle écriture SAVE V11. Les 8 `BOUNDARY-INLINE` sont un garde texture connu. `SDL_mixer.h` opaque reste historiquement inclus par Sound.h : **reste à examiner**, ne pas extrapoler « zéro shim SDL résiduel ». L'utilisateur demande de poursuivre sur la même branche #339 sans fusion. Main a reçu séparément PR #336, hors test F30.




---

<a id="record-2e3877eddbbb3742"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:873`

## SDL-F24 — 3 TUs C natives sans include SDL.h direct : PASS CYD (13 novembre 2026)

[PR #331](https://github.com/Kharn27/DoomRPG-RE/pull/331), [milestone détaillé](MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base `main=3637922e7ca83147642d2db7c1a0c375b88515ac`, firmware testé `bbe64b159b384722a503ac447dfc525391288130`. Guards `SDL.h` dans `esp_native_bsp_visibility.c`, `esp_native_first_frame.c` et `esp_native_gameplay_event_chain.c` : seul host/geometry-oracle conserve cet include, **corps C identiques** (3 blobs Git pré-F24 exacts) ; oracle F18 reconstruit historiquement ce préfixe après F24 (changement de test Python uniquement), nouvel oracle C11 natif DoomRPG/Render et compiledb 3 profils. CI candidat push #43298475911 + PR #43298489473 : **SUCCESS 159/159 chacune** ; 3 builds/ELF, 0 fonction SDL liée. Flash/RAM statique **identiques F23** : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776 ; **aucun gain heap8 attribué**.

**PASS Serial** `platformio-device-monitor-261113-000408.log` (1690 lignes, 195989 B, SHA256 `470b73fc89c38f34f8c3bfeaeda1e93f46923a933c040e107da723dfbc9488a7`). Un POWERON_RESET, PSRAM 0, PAK 241, HELP/BACK, START→intro complète→Entrance, dialogues/portes/ramassages/caisse, HUB→EXIT→MENU_MAIN **deux fois**, LOAD V11 slot04 5604 B avec world/monster/topology/drops, Malwrath hp11→0 et 2 ripostes, 1 drop def92 logiquement créé mais **RENDER-CULL sur case du joueur** ; 5 DIALOG OPEN/CLOSE (dont standalone), 5 portes COMPLETE, 16 PICKUPMINI START/END, 3 attaques COMMIT, 2 ripostes COMMIT. 2 HEADROOM_OK marges **28092/27280 B**, largest8 **61428 B**, 2 RESIDENTRESET `released=18008 empty=1`, 2 SYSEXIT MENU-READY, 2 ENGINESESSION READY `shapeData=mediaTexels=NULL`, stable jusqu'à uptime 89718 ms. Aucun panic/WDT/OOM réel. **OPTIONS, NOTE, SAVE neuf, drop rare defTile100 et audio non testés** ; BOUNDARY-INLINE 4× et très grandes coordonnées projectile Malwrath préexistants. Après PASS, docs-only, aucune modification au firmware. Les headers SDL restants doivent être ré-audités à partir du nouveau main.

---




---

<a id="record-43654ee70ed86367"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:889`

## SDL-F22 — décodeur BMP SDL_RWops hors compilation, PASS CYD (12 novembre 2026)

[PR #329](https://github.com/Kharn27/DoomRPG-RE/pull/329), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone détaillé](MILESTONE_PR329_SDL_F22_BMP_TU_CYD_PASS.md). Depuis `main=c848bfcfe6d75c20342450f8103984d50933eb62`, firmware candidat `5f238ae15b43278e9b215e3347fd5e1192b3f0af` : exclusion de `esp32_bmp.cpp` du `build_src_filter` des trois profils ; le décodeur SDL_RWops précédemment compilé mais non lié reste physiquement en source/header comme oracle exact ; pipeline natif PAK `EspNativeIndexedBmp_open`/range inchangé. Deux CI finales du **firmware testé** push #43268208153 et PR #43268222532 **SUCCESS 157/157**, compiledb prouve aucun objet `esp32_bmp.cpp`/shim et ELF conserve parseur PAK natif, 0 fonction SDL liée. Flash CI −64 B par profil, RAM statique identique, aucun gain heap8 attribué.

**PASS matériel :** `platformio-device-monitor-261112-202701.log`, **1628 lignes / 191655 octets**, SHA256 `835bfb8292bf9231335b904e9f912fa3e2fbd979287311451186108ce9daa31e`. POWERON_RESET unique, PSRAM=0, PAK 241 ; HELP/BACK et LOAD selector/BACK, intro complète→Entrance, gameplay/portes/dialogues/caisse/12 pickups complets, combat Malwrath, HUB/EXIT→LOAD V11 slot04 5604 B→HUB/EXIT, menu `ALIVE` jusqu'à 329580 ms. **2 HEADROOM_OK** (marges heap8 28092 et 27280 B, largest8 61428 B en jeu), **2 RESIDENTRESET released=18008 empty=1**, **2 SYSEXIT MENU-READY**, **2 ENGINESESSION READY** avec shapeData/mediaTexels NULL. 4 dialogues OPEN/CLOSE, 4 doors COMPLETE, 3 combats et 2 ripostes ; 1 drop def92 validé logiquement, mais cullé sur case joueur (apparition graphique non prouvée). Aucun panic/WDT/OOM/fail=SPRITES/SETTLE-FAILED. **Pas de test OPTIONS, NOTE, rare drop defTile=100, SAVE neuf ni audio** ; BOUNDARY-INLINE et x projectile haut restent des diagnostics antérieurs hors F22. Après PASS, **docs-only** ; aucune modification du runtime. Reprendre depuis le SHA réel de main post-fusion pour auditer les dernières frontières SDL ; ne pas annoncer SDL-free sans contrôle headers/ELF.

---




---

<a id="record-66bea5751b681e18"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:897`

## SDL-F21 — zone C native, PASS classic CYD (12 novembre 2026)

[PR #328](https://github.com/Kharn27/DoomRPG-RE/pull/328), [milestone détaillé](MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Firmware CYD validé `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee` depuis main `fcc79365fa278af013183031396181a46eede940`. `engine_stubs.c` détaché de SDL.h sur ESP32 pour les quatre signatures Z_* ; `DOOMRPG_ZONE_CALL` est vide sur ESP32 et demeure `SDLCALL` ailleurs, corps libc strictement identiques. Oracles F12/F16/F19 + nouveau test réel old/new, 2 blobs exacts. CI push #43251295021 et PR #43251308717 **SUCCESS 156/156 chacune**, trois profils PlatformIO / compiledb / ELF. Log `platformio-device-monitor-261112-180431.log` (1940 lignes, SHA256 `d9cbac1253a64f6e37f04f06020fe9dc53ec0855cc17db35d25879adf8e221a5`) : 1 POWERON_RESET / 0 PSRAM, HELP/OPTIONS/intro/Entrance/combat/Malwrath/HUB/EXIT/LOAD V11 slot04 ; 2 HEADROOM_OK (marges heap8 28092/27280 B), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, 2 ENGINESESSION READY (shapeData/mediaTexels=NULL), aucun fail=SPRITES/panic/WDT. NOTE, rare drop defTile=100, SAVE neuf et audio non évalués ; BOUNDARY-INLINE connu hors SDL-F21. Firmware figé après PASS : **docs-only**, pas de suppression globale SDL. Après fusion, repartir du vrai main et contrôler sources compilées/headers/ELF.

---




---

<a id="record-c904b90c25600bd8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:969`

## Root-J6 — teardown fatal à owner explicite, PASS CYD (11 novembre 2026)

[PR #314](https://github.com/Kharn27/DoomRPG-RE/pull/314), audit [Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302), candidat `0d14cb81d502d7d659e31cc1a0327169716ab3e3` sur `main=d819cf41884a8635253c24aa817ae2cf53b5854b`. `DoomRPG_FreeAppData(doomrpg)` vérifie maintenant l'identité `doomrpg != NULL && doomrpg == doomRpg` avant libération, puis passe ce root au teardown du Canvas ; les autres owners, l'ordre Menu→Render→Canvas, la durée de vie du singleton 1 octet, les chemins SDL/audio et le gameplay sont inchangés. Test hôte : **4096 cas du vrai corps C**, deux identités et masques de propriétaires ; restitution exacte du Git blob source `cb5105f498161d2ce4f4679f4edb84435e7cb68a`, anciens gardes renforcés, 3 builds CI et audits ELF. Candidat CI [PR #43071720850](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071720850) / [push #43071710278](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071710278) SUCCESS.

**Serial réel** `device-monitor-261111-190156.log` (1666 lignes/194236 octets) : ESP32 sans PSRAM, SD 240MiB / PAK 241, framebuffer 160×120 RGB565 38400B, CORE/LAYOUT/PRERENDER/RENDERSTART/CONFIGMAP/MENU, Options luminosité 75→100 persistée et Help/BACK, INTRO→`INTRODISP READY` +34080B→Entrance, gameplay, HUB EXIT→LOAD V11 slot04 5604B→gameplay et quatre ripostes Malwrath→second EXIT→HELP/BACK. **3 dialogues OPEN/CLOSE** (1 standalone), **4 portes COMPLETE**, **11 miniatures START/END**, **4 MONSTERRETAL COMMIT + 4 MALWRATHPROJECTILE CLEAR** ; 2 HEADROOM_OK (heap8 margin 28268/27456 B, DMA 69228/68416 B), 2 RESIDENTRESET 18008 B empty=1, 2 SYSEXIT MENU-READY frame=1945fafa, 13 frontières shapeData/mediaTexels NULL ; 0 panic/WDT/abort, 5 BOUNDARY-INLINE non fatals préexistants. SHA firmware non affiché. **Le chemin fatal lui-même n'est pas déclenché physiquement** : validé seulement par harnais hôte.

Après fusion concurrente SDL-F11 #313, intégration sur vrai `main=077e1890e1b567ce8abd7ebbe48e3ca517fae1a2` par `9ec7a5470216fc198d09ef87d78b60536f8136e3`, **5 fichiers J6 byte-identiques** au candidat et workflow conjoint SDL-F11/J6. Aucun second PASS matériel de la combinaison : CI combinée finale à contrôler. Après hardware, **docs-only**. [Rapport complet](MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md).

---




---

<a id="record-6f0419d813dea220"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:989`

## Root-J5 — layout sans lecture singleton : PASS hardware (11 novembre 2026)

[PR #312](https://github.com/Kharn27/DoomRPG-RE/pull/312), audit [#302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat `792c56f0d376010423aab1e3767efa7778926cc9` (code Root-J5 gelé) : `DoomRPG_startEngineLayout(root, report)` reçoit le root explicitement depuis le bootstrap et le propage au Canvas ; deux lectures du global `doomRpg` supprimées du chemin layout, sans supprimer le token identitaire encore requis ailleurs. Garde hôte C réel : 4096 cycles, deux roots, refus fail-closed et parité stricte des trois blobs de production avant/après adaptation. CI candidat #43066936982 SUCCESS ; normal 859321 B flash / 80736 B RAM statique, pas de gain de heap mesuré.

**Log matériel** `device-monitor-261111-183021.log` (1659 lignes / 192706 octets) : SD 240 MiB / PAK 241, CORE/LAYOUT/PRERENDER/RENDERSTART/CONFIGMAP READY, OPTIONS et HELP/BACK, intro puis Entrance, dialogues/portes/pickups, HUB→EXIT→LOAD V11 slot04 5604 B→jeu/ripostes Malwrath→EXIT. **5 dialogues OPEN/CLOSE, 4 portes COMPLETE, 13 miniatures START/END, 3 attaques Malwrath COMMIT + 3 projectiles CLEAR** ; **2× HEADROOM_OK** heap8 margins 28268/27456 B et DMA 69228/68416 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY 3721ecf7**, 13 vérifications shapeData/mediaTexels=NULL, 0 panic/Guru/WDT. 8 BOUNDARY-INLINE connus non fatals. SHA firmware non affiché ; le PASS est attribué au candidat flashé selon l'utilisateur, sans preuve binaire indépendante.

Après fusion concurrente SDL-F10 #311, intégration Root-J5 sur vrai `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` au commit `03c348af903d0f26c750eb632b67813cbf1276b6` : 9 blobs production/tests J5 identiques ; workflow contient SDL-F10 et J5. **Pas de PASS matériel combiné revendiqué** ; CI finale du commit documentation indispensable. Aucun changement de code Root-J5 après le test. [Milestone détaillé](MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md).

---




---

<a id="record-e143cef206761511"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:999`

## SDL-F10 — sources natives sans includes SDL : PASS CYD (11 novembre 2026)

[PR #311](https://github.com/Kharn27/DoomRPG-RE/pull/311), candidat **`6289dc9b7862f475ed635009820026a661f8bfc1`** sur `main=1bae29431a1b88afbb21ef4d961e852fc9199dbb` avant Root-J4. Seuls les `#include <SDL.h>` de `esp_doomrpg_image_resources.c`, `esp_native_startup.c` et `native_first_frame_render_wrappers.c` ont été retirés. Leurs corps C, types natifs et chemins PAK sont inchangés, prouvés par reconstruction source intégrale avec FNV **2ec88848, f7991d5e, 303ff885**. Le harnais C1 image compile désormais réellement le mode `DOOMRPG_ESP32=1`, tandis que desktop/oracle restent contrôlés par F5/F6. CI originale [push #43063752695](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063752695) et [PR #43063761798](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063761798) **SUCCESS**, trois profils et ELF ; normal **859313 B flash / 80736 B RAM statique**, inchangés F9, aucun gain heap/CPU attribué.

**Log matériel** `device-monitor-261111-181543.log` (1770 lignes / 206899 octets, deux premières lignes ALIVE pré-reset, SHA binaire non imprimé) : ESP32-D0WD-V3 sans PSRAM, PAK 241, `RENDERSTART READY` FB partagé 160×120/38400 B/pitch 320, config thème 0→2 persistée, OPTIONS/HELP puis INTRO→`INTRODISP READY` (+34080 B)→Entrance. Premier cycle gameplay/portes/dialogues/pickups, sortie HUB, LOAD **V11 slot04 5604B**, second cycle avec riposte Malwrath complète et EXIT. **5 dialogues ouverts/fermés**, **5 portes COMPLETE**, **17 miniatures START/END**, **1 riposte Malwrath COMMIT/1 projectile CLEAR** ; **2× HEADROOM_OK** marges heap8 **28268/27456 B** (DMA 69228/68416), **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY `3721ecf7`**, 13 frontières `shapeData/mediaTexels=NULL`, 0 panic/Guru/WDT/abort, 12 BOUNDARY-INLINE non fatals. PASS ciblé et code gelé : modifications documentaires seulement. [Rapport détaillé](MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md).

Après test, `main` a intégré **Root-J4 #310** SHA `d41194ff2f3768d06269971dc5debeab512fd98f` : F10 a été réintégré au commit `6678913b735f85db614cc9b1338dacfb770f34d2` via les mêmes 7 blobs source/test et workflow CI combiné. **La preuve matérielle F10 ne vaut pas PASS matériel F10+Root-J4 combiné** ; vérifier les CI après réintégration, sans modifier le code. Les includes transitoires restants, l'ABI desktop et l'audio doivent rester des jalons distincts.

---




---

<a id="record-c2d309ec3478adb0"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1025`

## Root-J3 — pré-rendu à identité processus explicite : PASS CYD (11 novembre 2026)

[PR #307](https://github.com/Kharn27/DoomRPG-RE/pull/307) issue [#302](https://github.com/Kharn27/DoomRPG-RE/issues/302), code candidat `72f3e6024c5b9730078f182bdf2ea04374e7bb64` sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` (SDL-F7 #306). `EspLegacyPrerenderStartup_start` reçoit `DoomRPG_t* root` explicitement et relaie vers stockage MENU ; disparition de `extern doomRpg` dans le module pré-rendu. Préflight `layoutReady`, owner menu, assets PAK `j.bmp/p.bmp`, états `preRenderAttempted/preRenderReady` et refus fail-closed inchangés. Une seule modification à l'appel `main.cpp` (plus header), pas de nouvelle allocation, pas de changement rendu ni moteur desktop lié ; singleton processus 1B conservé. Garde host de **4096 cycles du vrai C** + parité exacte Git 3 blobs, garde Root-J2 indépendante normalisant J3, CI [PR #43053365993](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053365993) et [push #43053356031](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053356031) **SUCCESS**. Normal 859477 B flash / 80768 B RAM statique.

**Test matériel** `device-monitor-261111-170847.log` (1623 lignes) : SD montée et PAK 241, `PRERENDER READY` à 4156B et Render shared FB 160×120 38400B, OPTIONS/HELP/VIDEO/THEME 1→2 persisté, intro→Entrance, gameplay natif, 2 Malwrath résolus, HUB→EXIT→LOAD V11 slot04→EXIT. **2× HEADROOM_OK**, marges heap8 28236/27424B, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7** (FNV changé parce que thème 2), 17 vérifications NULL, 0 panic/WDT ; 5 BOUNDARY-INLINE non fatals. **PASS ciblé, code gelé docs-only** ; SHA firmware pas dans log. [Milestone détaillé](MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md).

---




---

<a id="record-3ca3652e606c581e"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1049`

## SDL-F6 — en-tête DoomRPG native sans prototypes SDL clavier/RWops (PASS CYD)

[PR #304](https://github.com/Kharn27/DoomRPG-RE/pull/304) retire de l'API source ESP32 les signatures historiques `Uint8*` de clavier et `SDL_RWops*` de fichier en les gardant exactement pour desktop/oracle. `DoomRPG.h` natif est inclus sans SDL pour cette famille, mais d'autres sources transitoires utilisent toujours SDL.h ; les headers desktop/oracle restent inchangés. `esp_doomrpg_process_clock.c` n'importe plus SDL.h ; le lecteur d'images reste entièrement gelé à cause de son oracle SDL-C1 octet-exact. Aucune modification de timing, d'allocations, de rendu ou de sauvegarde, aucun gain runtime annoncé. CI push/PR **SUCCESS** [#43044492017](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044492017) / [#43044479877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044479877), trois profils compilés et tests hôte C du header en trois modes.

**Test physique normal** `device-monitor-261111-162601.log` (1603 lignes, 186272 octets, SHA firmware absent) : vrai ESP32 sans PSRAM, Canvas=36, SD/PAK 241, OPTIONS/VIDEO, HELP→28/112, START/intro/Entrance, 9 images, 5 dialogues, 13 miniatures START/END, 4 portes, 2 ripostes Malwrath avec projectiles CLEAR, deux retours MENU encadrant LOAD V11 slot04 5604 B. **2× HEADROOM_OK** (marges heap8 28436/27624 B), **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY** frame `e687f0c7`, 13 frontières `shapeData/mediaTexels=NULL`, aucun panic/WDT ; 7 `BOUNDARY-INLINE` préexistants non fatals. Le test ne valide pas les chemins SDL legacy désactivés, OOM, ni la combinaison future avec Root-J1 #303. Après PASS, modifications SDL-F6 docs-only.

---




---

<a id="record-79efc49d42de5a5d"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1065`

## Root-I — suppression du back-pointer Canvas→DoomRPG : PASS CYD (11 novembre 2026)

[PR #298](https://github.com/Kharn27/DoomRPG-RE/pull/298) : `DoomCanvas_t` compact sur classic CYD **40→36 B** en retirant le champ `doomRpg` natif ; desktop/oracle conservés. Constructeur rootless et passage explicite de `DoomRPG_t*` pour startup, libération, menu/intro, `StoryFit` ; arène PAK, framebuffer 160×120 et propriétaire natif du rendu inchangés. CI du candidat matériel `cd2d8c24d2c25dce2bd0ae7a623472fb9671fadc` [push #43017003705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017003705) / [PR #43017011943](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017011943) **SUCCESS**, trois profils PlatformIO, 360 sources auditées, 4096 cycles constructeur/libération/teardown, 0 symbole SDL lié ; normal **859457 B flash / 80768 B RAM statique** (pas de gain runtime affirmé).

**Serial** `device-monitor-261111-150840.log` (1704 lignes) : vrai boot ESP32-D0WD-V3 sans PSRAM, `Render=108 Game=0 Canvas=36 Total=641`, HELP/OPTIONS, intro texte et hand `p.bmp`, 56 frames clock et disposal récupérant 34116 B, Entrance, 6 dialogues, 4 portes, 12 miniatures START/END, 3 ripostes Malwrath, EXIT→LOAD V11 slot04→EXIT. **2× HEADROOM_OK** marges heap8 **28436/27624 B**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7** et 13 invariants NULL ; aucune erreur fatale ni WDT, 7 BOUNDARY-INLINE connus/non fatals. **PASS ciblé ; SHA firmware non imprimé**. La branche est réintégrée sur `main` après SDL-F4 #299 (SHA `2638820fdd1f4b8ea087690d5ffb450d90be63d4`) avec **20 blobs de code/tests identiques** à ceux du flash, garde CI SDL-F4 + Root-I ; CI combinée indispensable, aucun PASS matériel combiné inventé. Après hardware : **docs-only**. [Milestone détaillé](MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md). Prochaine frontière root : auditer `DoomRPG_t`/global `doomRpg` sans retirer les signatures desktop d'un coup.

---




---

<a id="record-16cd89005cf3ae77"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1073`

## SDL-F4 — locaux d'adaptateurs natifs : PASS classic CYD (11 novembre 2026)

[PR #299](https://github.com/Kharn27/DoomRPG-RE/pull/299) : `SDL_Rect` locaux dans le dessin → `EspNativeRect`, `SDL_Texture*` local dans l'import image → `EspNativeTexture*`, `SDL_Video.h` supprimé des deux adaptateurs. **`<SDL.h>` conservé pour l'ABI de types `DoomRPG.h`**, non pour des appels SDL runtime. `PlatformVideo_present`, framebuffer 160×120 RGB565, SD/PAK, ownership des textures et rendu inchangés. Candidat `54831f480ef5587f4be87823dbb81fc94b7d97be`, [CI #43015398875](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43015398875) **SUCCESS** (7 corps différentiels/1600 opérations, image adopt/rollback, 3 builds et ELF sans SDL) ; normal **859361 B flash / 80768 B RAM statique**, identique à F3 intégré avec Root-H.

**PASS matériel ciblé** `device-monitor-261111-131641.log` (1634 lignes, ESP32 réel PSRAM=0, SHA firmware non imprimé) : menu/OPTIONS thème PHOSPHORE persisté ; HELP jusqu'à 56/112, intro/Entrance, 9 images décodées/adoptées, 9 dialogues fermés après ouverture, 3 portes, 8 pickups et 8 miniatures START/END. **EXIT classique puis LOAD V11 slot04 5604B puis mort/DEATHMENU MAIN**, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY` frame `3721ecf7`; 2× `HEADROOM_OK` marges heap8 28232/27420 B, invariants NULL aux 13 frontières, aucun panic/WDT. 4× `BOUNDARY-INLINE` connus, non fatals. **Après test : docs-only**, aucune revendication benchmark. [Rapport détaillé](MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md). Prochain audit des types/prototypes hérités SDL dans les en-têtes, par étapes.

---




---

<a id="record-c89746db09c73ec2"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1081`

## SDL-F5 — `Image_t` sans nom SDL en firmware, PASS CYD (11 novembre 2026)

[PR #300](https://github.com/Kharn27/DoomRPG-RE/pull/300) sur base SDL-F4 : `Image_t::imgBitmap` est `EspNativeTexture*` dans les 3 profils ESP32, `SDL_Texture*` seulement sur desktop/oracle ; `esp_native_texture_bridge.h` est sans include SDL et renvoie la texture native. Pointeur unique, offsets/taille inchangés, ownership indexed/erreurs inchangés. CI push/PR **SUCCESS** ([#43021707258](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021707258), [#43021716978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021716978)), 3 builds, vrai contrat C, 0 SDL dans l'ELF, flash/RAM statique normal 859361/80768 B identiques à F4.

**Test physique** `device-monitor-261111-153931.log` (1623 lignes, SHA firmware non imprimé) : classic CYD sans PSRAM, options/thème, intro et Entrance, 7 images DECODE+ADOPT, 5 dialogues complets, 16 miniatures démarrées/15 terminées observées, 3 ripostes triples Malwrath drainées, retour MENU par EXIT puis LOAD V11 slot04 et deuxième EXIT. 2 `HEADROOM_OK` (marges heap8 28232/27420 B), 2 `RESIDENTRESET empty=1`, 2 `SYSEXIT MENU-READY`, 13 frontières NULL, aucun panic/WDT. Six `BOUNDARY-INLINE` connus non fatals. Le log affiche Canvas=40 B : **ne prouve pas Root-I/SDL-F5 combinés** (Root-I fusionné sur main après la base du firmware). Aucune amélioration de mémoire ou de débit revendiquée. Post-test SDL-F5 : documents uniquement.

---




---

<a id="record-5d5515b60e020d48"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1107`

## SDL-F2 — présentation native directe et zéro symbole SDL lié : PASS CYD (11 novembre 2026)

[PR #296](https://github.com/Kharn27/DoomRPG-RE/pull/296), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `f5e05d02fd937c9f100f069e1c34b9e7abc9803c` basé sur `main=d11600e4caedbdb1f97c2196d3ae80f136cf8a3b`. Les 13 sites `SDL_RenderPresent` de production pointent maintenant sur `Esp32PlatformVideo_present()` puis `PlatformVideo_present()` **inchangé**, framebuffer 160×120 RGB565 sans second buffer ni cadence modifiée. [CI #43003863136](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43003863136) **SUCCESS** avec pixel-oracle et ELF 3 profils : **0 symbole `SDL_*` lié**, F1→F2 −380 B flash / −24 B RAM statique du build normal (860301→859921 B / 80792→80768 B), aucune revendication runtime.

Le log `device-monitor-261111-120752.log` (1680 lignes, PSRAM=0, SHA firmware non imprimé) valide matériellement orientation NORMAL↔INVERSE et thème persistés, HELP paginé 0→70/112, intro/Entrance, 8 dialogues, 4 portes, 12 ramassages, une riposte Malwrath, EXIT puis LOAD V11 slot04 et second EXIT avec **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, marges heap8 **28228/27416 B**, invariants shapeData/mediaTexels NULL et pas de panic/WDT. 10 diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals, pas de benchmark FPS. **PASS matériel ciblé ; après test uniquement docs-only**. [Rapport](MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md). **À distinguer** : suppression des symboles liés ≠ suppression du shim, types et headers SDL encore présents en source.

---




---

<a id="record-1b1b2721c4266be6"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1115`

## SDL-F1 — horloge et erreurs natives, PASS classic CYD (11 novembre 2026)

[PR #294](https://github.com/Kharn27/DoomRPG-RE/pull/294), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : `EspNativeProcessClock_ticks` (tick milliseconde ESP32 modulo 32 bits, `basetime=0` conservé), erreur d'adoption image explicitement native et diagnostic fatal Serial remplacent les derniers services non graphiques `SDL_GetTicks`, `SDL_GetError`, `SDL_ShowMessageBox`. `SDL_RenderPresent` et `PlatformVideo_present()` restent inchangés. L'intégration Root-G est au candidat `bba5947094d24a6d3c880a12699e2ee3c06351a4` ([CI #43000674341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43000674341) **SUCCESS**) ; **4→1 symbole SDL lié, 85→40 B**, normal intégré 860301 B flash / 80792 B RAM statique (aucun benchmark A/B). Le Serial du vrai CYD `device-monitor-261111-111223.log` (**1771 lignes**, SHA firmware non embarqué) montre OPTIONS luminosité 75→100 sauvegardée, HELP paginé, intro, Entrance, 7 dialogues, 4 portes, 14 pickups, EXIT puis LOAD V11 slot04 repris, 2× `HEADROOM_OK` marges heap8 28204/27392 B, 1× `RESIDENTRESET empty=1`, 1× `SYSEXIT MENU-READY`, invariants `shapeData/mediaTexels=NULL` et aucun panic/WDT. 7 alertes `NATIVEFRAME BOUNDARY-INLINE` existantes/non fatales ; deuxième EXIT seulement armé, test fatal/OOM et autres formats d'image non couverts matériellement. **PASS matériel ciblé, code gelé puis docs-only.** [Rapport](MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md). Prochaine étape : dernier `SDL_RenderPresent` lié, sans modification de cadence/pixel du vrai présentateur.

---




---

<a id="record-54d44c9f8474a1c8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1121`

## SDL-E1 — primitives RGB565 natives : PASS CYD (10 novembre 2026)

[PR #291](https://github.com/Kharn27/DoomRPG-RE/pull/291), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : les fonctions natives `EspNativeTexture_setDrawColor`, `EspNativeTexture_fillRect` et `EspNativeTexture_drawLine` portent désormais couleur, rectangle et ligne RGB565, en partageant le clip des textures indexées, sans allouer de second framebuffer. `PlatformVideo_present()` et la cadence ne changent pas. [CI finale #42905895343](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42905895343) **SUCCESS** sur 3 profils et tests hôte ; **8→4 symboles SDL liés, 442→85 B**, normal flash **−36 B**, RAM statique **−16 B** vs main après #289 (pas de gain runtime annoncé). **Tests matériels** `device-monitor-261110-230846.log` : 2 sessions gameplay (fresh+LOAD V11), 9 dialogues OPEN/CLOSE, 8 portes complétées, 17 miniatures START/END, 5 ripostes dont trois attaques triples Malwrath, 2 exits, `HEADROOM_OK` marges heap8 28416/27604B et deux `RESIDENTRESET empty=1`, invariants NULL, aucun panic/WDT ; `device-monitor-261110-231208.log` : OPTIONS/VIDEO/LUMINOSITE 50→75 sauvegardée, HELP scroll 0→56/112 lignes, fond/preview natifs, retour opaque menu FNV e687f0c7 avec touch réarmé. 8 `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. **PASS ciblé, pas benchmark A/B ni test des formats 1/8-bpp ou 112 lignes HELP.** [Rapport détaillé](MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md). Toute modification du code après ce PASS impose un nouveau test matériel.

---




---

<a id="record-db64c333a7a49f64"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1127`

## SDL-D1 — propriétaire texture/blit natif : PASS matériel (10 novembre 2026)

[PR #289](https://github.com/Kharn27/DoomRPG-RE/pull/289), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : les textures indexed packed 1/4/8-bpp, palette, clip, colorkey, modulation, blit nearest-neighbor et destruction ont maintenant un propriétaire permanent `EspNativeTexture` ; framebuffer 160×120 unique inchangé, aliases SDL ABI transitoires. [CI #42734310692](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42734310692) **SUCCESS** sur code D1 `c4823b49831c58c12f7a7893a9719a7b03559d1b`, 11→8 fonctions SDL liées (trois exports SDL sortis) et 1027→442 B de corps de symboles SDL ; flash normal +236 B, RAM statique +16 B vs ancien main, sans gain revendiqué. **Hardware `device-monitor-261110-215526.log` PASS ciblé** : classic CYD PSRAM=0, 241 PAK, 9 images indexed 4-bpp décodées/adoptées, OPTIONS/THEME/HELP, intro, Entrance, 3 dialogues, 4 portes, 12 miniatures, HUB/EXIT, LOAD V11 slot04, trois ripostes triples Malwrath (3 drain projectile et commits), sa mort 11→7→3→0, second EXIT ; 2× `HEADROOM_OK` marges8 28188/27376B, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, invariants NULL, aucun panic/WDT. 7 `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Ni formats 1/8-bpp ni OOM ni RETRY sur matériel, pas de prétention exhaustive. `main` a ensuite avancé via Root-F #288 (`317ca310ca4a2f6738cf975e13aced1b64338349`) : **intégration et CI combinée indispensables** avant merge. [Milestone détaillé](MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md).

---




---

<a id="record-03b95950ba49fc31"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1133`

## Root-F — services natifs hors root, PASS classic CYD (10 novembre 2026)

[PR #288](https://github.com/Kharn27/DoomRPG-RE/pull/288), code Root-F testé attribué à `664b2614abd14c63903db838aadaf5aef57edbb2`, **`DoomRPG_t` native 28→12 B** : seules subsistent les identités `doomCanvas/render/menuSystem`. Les sentinelles `game/player` disparaissent ; état de clip et métrique image déplacés dans leurs propriétaires natifs en BSS (+8 B sans gain total affirmé), ABI desktop/oracle maintenue. `device-monitor-261110-213725.log` (1612 lignes) : boot sans PSRAM, `Engine structs Total=660 B`, `[CORE] DoomRPG used=28` coût réel d'allocation, START→Entrance→EXIT→LOAD V11→Malwrath→EXIT, 4 ripostes avec projectile drainé, monstres tués et drops, `2× HEADROOM_OK` (28412/27600 B), `2× RESIDENTRESET empty=1`, `2× SYSEXIT MENU-READY`, invariants `shapeData/mediaTexels=NULL` ; pas de panic/WDT. 3 traces `NATIVEFRAME BOUNDARY-INLINE` connues. **PASS matériel ciblé Root-F, pas un test du code combiné SDL-C1**. Intégration ultérieure du vrai `main` SDL-C1 #287 au SHA `e32951b4141b1bf73af6f9614ef70a54daf82012`, conservation du pipeline indexed natif et adaptation test hôte, à confirmer en CI. [Milestone](MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md). Suite architecturale : retirer les trois propriétaires réels dans un jalon groupé, seulement après audit complet des durées de vie et alias du framebuffer.

---




---

<a id="record-e107c9cee092173d"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1157`

## SDL-B7 — retrait du deuxième décodeur BMP, PASS classic CYD (10 novembre 2026)

La [PR #284](https://github.com/Kharn27/DoomRPG-RE/pull/284) enlève **seulement** de `ESP32/src/esp32_sdl.cpp` la copie ancienne `SDL_LoadBMP_RW`, limitée au BMP 8-bpp, et ses helpers `rwSeek`, `readLe16`, `readLe32`, ainsi que sa déclaration SDL locale (moins **4612 octets de texte source shim**). Le **décodage réel reste dans `ESP32/src/esp32_bmp.cpp::Esp32Bmp_LoadRW`**, avec adoption compacte indexée packed **1/4/8 bits** via `ESP32/src/esp_doomrpg_image_resources.c`. Ces deux fichiers de production ne changent pas. Le shim conserve les 19 fonctions liées : RWops de lecture, textures/indexed, palettes, colorkey, RGB565, `SDL_CreateTextureFromSurface`, `SDL_RenderCopy`, `SDL_RenderPresent`, `PlatformVideo_present` et `SDL_ShowMessageBox` pour `DoomRPG_Error`. L'ancien décodeur était déjà absent des ELF de référence, donc **aucun gain binaire propre à B7** n'est prouvé. Gardes hôte sur **352 fichiers**, [CI push #42723462590](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723462590) et [CI PR #42723537286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723537286) **SUCCESS**, trois profils, 19 symboles liés / 1608 B symboliques vs vieux SDL-A 1547 B global.

**PASS matériel** du firmware normal `esp32-cyd` (code candidat `07578e7d2bd9fcd5b6638164c5775f1f50493f0d`) sur le log `device-monitor-261110-005625.log` : 1942 lignes/226829 B, PSRAM=0, 7 décodages BMP et 7 adoptions SDL indexed packed **4-bpp** sans erreur, START/prologue/Entrance, portes et dialogues, 14 miniatures de pickups complètes, première sortie propre, LOAD slot04 V11 5604 B, Malwrath vaincu avec deux ripostes triples et drop, seconde sortie propre. **2× `HEADROOM_OK`** (marges8 28412/27600), `largest8=61428`, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** FNV 3721ecf7 ; `shapeData/mediaTexels=NULL`, aucun crash/panic/WDT observé. Suivi distinct : **11× `NATIVEFRAME BOUNDARY-INLINE`**, repères 15/48/49, sans lien causal B7 démontré. Le rapport ne teste pas directement les formats 1/8-bpp ni OPTIONS/HELP, le chemin fatal ou PLAYERDEATH/RETRY. **PASS ciblé, pas preuve exhaustive ni benchmark A/B**. Les écritures post-test sur la PR sont docs-only. [Milestone détaillé](MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md).

**Suite** : partir du **nouveau SHA exact de `main` après fusion** et auditer les fonctions SDL **réellement liées** avant toute bascule vers API native : isoler un premier petit owner, préserver exactement la sémantique et la RAM sans PSRAM, poser gardes/fixtures hôte et fail-closed, faire flasher le firmware normal pour validation.

---




---

<a id="record-da9c1c670a00b108"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1167`

## SDL-B6 — six utilitaires SDL inactifs retirés : PASS classic CYD (10 novembre 2026)

La [PR #283](https://github.com/Kharn27/DoomRPG-RE/pull/283) ferme six fonctions *non liées* du shim/header ESP32 : `SDL_SwapLE16`, `SDL_SwapLE32`, `SDL_RWwrite`, `SDL_LoadBMP` wrapper chemin, `SDL_SetRenderDrawBlendMode`, `SDL_RenderClear`. **Conserver les vrais propriétaires actifs** : `SDL_RWops` lecture, `SDL_LoadBMP_RW`, bitmap indexé compact 1/4/8bpp, textures RGB565/update (fixture SDL-A), palette/blit, `SDL_RenderPresent` sur `PlatformVideo_present`, et `SDL_ShowMessageBox` (route fatale `DoomRPG_Error`). Le garde nouveau ignore les *commentaires* C/C++ mais interdit toutes les déclarations/appels réels, vérifie 352 fichiers et contrôle positivement les voies actives. Le propriétaire `DoomRPG_createImage` est **octet pour octet identique à main**. Les [CI push #42717122248](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717122248) et [PR #42717130955](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717130955) sont **SUCCESS** au SHA code testé `240877d291615657c7d8e344ad514bce3fbd7ab1`, pour les trois profils. Même ensemble de **19 fonctions SDL liées** ; 1586 B symboliques candidat contre 1547 B baseline SDL-A historique — **pas un changement de coût mesurable propre à B6**.

Sur le CYD réel (normal `esp32-cyd`), `device-monitor-261110-003400.log` **2802 lignes / 342014 octets** : Boot PSRAM=0, OPTIONS→BACK, HELP 112 lignes scroll jusqu'à 56, START/intro/Entrance, portes/dialogues/secret, 22 animations miniature 24×24 500 ms non bloquantes, combat des sprites 220/264, premier EXIT, LOAD V11 slot04 (5604 B), trois ripostes triples Malwrath sprite322, autres combats 279/272 et second EXIT. **2× `HEADROOM_OK`** marges8 28376/27564, plus grand bloc 8-bit gameplay 61428, **2× `RESIDENTRESET empty=1`** avec 18008 B libérés, **2× `SYSEXIT MENU-READY`** FNV 3721ecf7. `shapeData=mediaTexels=NULL` aux checkpoints. Aucun panic/WDT. **10× `NATIVEFRAME BOUNDARY-INLINE`** connus (logical15×7,49×3), sans régression B6 démontrée. Ce log ne teste ni VIDEO, ni HELP au scroll maximum 105, ni death/RETRY/fatal volontaire. **PASS matériel ciblé B6** ; commits post-test docs-only. [Rapport complet](MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md).

Le `main` de départ B6 était `91cdacae...` ; Root-D #282 est entré sur `main` pendant le test. Les deux CI de combinaison sont requises avant intégration, sans en revendiquer un test hardware.

---




---

<a id="record-26d7c5290bd734ae"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1177`

## SDL-B5 — Façades clavier et message simple retirées : PASS classic CYD (9 novembre 2026)

La [PR #281](https://github.com/Kharn27/DoomRPG-RE/pull/281), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), retire uniquement `SDL_GetScancodeName` et `SDL_ShowSimpleMessageBox` du shim et de l'en-tête ESP32. **`SDL_ShowMessageBox` reste actif** pour `DoomRPG_Error` depuis `engine_stubs.c` : le premier essai de retrait de cette troisième fonction a échoué en garde CI puis a été corrigé avant le test. Garde B5 sur 350 sources/headers, préservation positive de la route fatale, du framebuffer, de `SDL_GetError`, `RWops`, BMP/indexed 1/4/8 bpp, textures compactes, palette, colorkey, présentation `PlatformVideo_present` et moteur desktop. Les [CI push #42547816894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547816894) et [CI PR #42547821100](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547821100) ont réussi pour le SHA candidat `9e0c2d66243ff94e47efec97cfee31fdbb19c1f3`, **19 fonctions SDL liées inchangées**, aucune économie RAM/ROM/FPS isolée revendiquée.

**CYD normal, rapport `device-monitor-261109-233353.log`** : 1547 lignes / 188056 B. Boot complet, intro, Entrance, portes/caisses/ressources/dialogue26→19, EXIT ; HELP 112 lignes scroll 0→105 et retour MENU ; LOAD slot04 V11 5604 B, Malwrath sprite322, trois ripostes triples, 3 attaques joueur et mort ennemie ; deuxième EXIT. **2× `HEADROOM_OK`** (marges8 30788/29976), **2× `RESIDENTRESET empty=1`** (18008 B libérés chaque), **2× `SYSEXIT MENU-READY`** (FNV 1945fafa). `shapeData/mediaTexels=NULL` aux checkpoints, pas de panic/WDT. Six diagnostics `NATIVEFRAME BOUNDARY-INLINE` préexistants, pas de régression B5 démontrée. Ce log ne couvre pas OPTIONS/VIDEO, death/RETRY, ni l'invocation volontaire du chemin fatal. **PASS pour le périmètre de retrait**, clôture docs-only après test. [Rapport détaillé](MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md).

Les commits de B5 sont issus du `main` initial `797406ad...` ; `main` a avancé durant le test. Toute combinaison ultérieure doit passer sa propre CI et ne peut pas être présentée comme test matériel du code combiné.

---




---

<a id="record-ef4d5cfcc434b339"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1219`

## SDL-B2 — Retrait du diagnostic SDL plein écran dormant : PASS CYD (9 novembre 2026)

La [PR #274](https://github.com/Kharn27/DoomRPG-RE/pull/274), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), retire l'ancien `Esp32Sdl_showTestPattern()`, ses seuls helpers `SDL_RenderDrawCircle()`/`SDL_RenderDrawFillCircle()`, leur déclaration plateforme et l'appel dormant sous macro diagnostics désactivé dans `main.cpp`. Aucun moteur gameplay, rendu actif, `PlatformVideo_present()`, PAK, image/texture indexée 1/4/8 bpp ni desktop n'est modifié. Un test hôte **fail-closed** dans `ESP32/test/sdl_dead_demo_pattern_host.py` scrute 350 fichiers natifs et protège les API actives ; les deux CI [#42539941992](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539941992) et [#42539946603](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539946603) **SUCCESS**, 19 symboles SDL encore liés. Code déjà non lié avant retrait : aucun gain RAM/flash/FPS revendiqué.

**Matériel normal `esp32-cyd`**, SHA de code envoyé au test `e0b19cd96bc2a053b86cf2a22cbf2889722bf9e2`, log `device-monitor-261109-013402.log` : 1432 lignes, OPTIONS/VIDEO/THEME (persisté), NEW GAME et prologue, carte Entrance, dialogues 8/26, portes/loot, EXIT, LOAD V11 slot04, deux ripostes Malwrath à triples projectiles puis mort ennemie, second EXIT. Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`, `largest8=86004`, `shapeData/mediaTexels=NULL`, aucune panic/WDT. Quatre témoins `NATIVEFRAME BOUNDARY-INLINE` non imputables à B2. Pas de test HELP ni death/RETRY dans ce run, ni hardware bringup/trace requis. Code figé et documentation post-PASS. [Rapport détaillé](MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md).

---




---

<a id="record-8c55ec6a1397cd7d"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1227`

## PR #273 — Flag desktop de plans retiré du canvas CYD : PASS matériel (9 novembre 2026)

`DoomCanvas_t::renderFloorCeilingTextures` ne survit que dans le desktop et l'oracle géométrique. Sur le CYD, l'ancien booléen était initialisé à `true` et jamais lu ; les vrais plans raster viennent de `EspMapRuntime` et du PAK. Retrait du membre et de l'écriture de constructeur dans les 3 profils ESP32, `DoomCanvas_t=40 B` (44 auparavant), `Render_t=112 B` stable, total de structures théorique `912 B`. Framebuffer partagé, cache de ressources, textures/plan, cadence gameplay, contrats SDL-B1 et HELP inchangés. Tests hôte de l'en-tête réel en normal/bringup/trace (échec attendu) et desktop/oracle (succès attendu), et constructeur C réel 4 096 cycles avec fail OOM. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539767006) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539808486) **SUCCESS**, trois firmwares.

Log du CYD normal `device-monitor-261109-012856.log` (1 734 lignes) au SHA candidat `561be44c787ac28c770dc93e0b51429779cd29bf` : `DOOMCANVASBRIDGE bytes=40`, `RENDERCORE bytes=112` et `arrays=640B` ; HELP, NEW GAME/INTRO/Entrance (portes, dialogues, loot) et LOAD V11/Malwrath (3 projectiles par riposte, 3 ripostes, mort), **deux EXIT propres**, **2× HEADROOM_OK**, marges 52 040/51 228 octets, `largest8=86004` en jeu, `shapeData/mediaTexels=NULL`, aucune erreur fatale. Code gelé au SHA testé, rapport et indices ajoutés en docs-only post-PASS. Ce jalon ne mesure pas de gain net de mémoire ni la parité pixel-perfect. [Rapport complet](MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md).

---




---

<a id="record-94e59daa3ad2f8a8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1251`

## SDL-A — Source compact SDL permanent : PASS CYD normal (9 novembre 2026)

La [PR #270](https://github.com/Kharn27/DoomRPG-RE/pull/270), jalon A de l'issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), remplace l'ancienne génération textuelle de `esp32_sdl.cpp` par un **unique TU permanent** compilé directement par PlatformIO. Les cinq adaptations indexées sont transférées à l'identique (source effectif complet identique sur 26 047 caractères). Le builder garde les protections de désengagement desktop et nettoie tout reliquat généré. Les API SDL toujours liées, le framebuffer RGB565 `160×120` (38 400 B), le PAK, le rendu et le gameplay demeurent inchangés par SDL-A.

**Matériel** : `esp32-cyd` normal, SHA testé `16c6a00dda69ac6db1de4c585361576d87e18e8d`, log `device-monitor-261109-001903.log` (1683 lignes). OPTIONS→VIDEO, HELP, nouveau jeu et intro, Entrance, dialogues et portes, HUB/EXIT, LOAD V11 et combat/ripostes Malwrath puis second EXIT. Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, plus grand bloc 8-bit en jeu 86 004 B, `shapeData/mediaTexels=NULL`. Pas de panic/WDT. **PASS matériel ciblé** et CI [#42533716705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42533716705) verte : test du vrai shim et 3 builds/ELF/compiledb. 19 fonctions SDL liées / 1 547 octets, Δ RAM statique=0, Δ sections chargées normal=0. Aucun gain RAM ou FPS revendiqué. Le matériel testé avait `Render=144` ; le `main` courant a séparément fusionné #268 (`Render=120`), combinaison non vérifiée physiquement par ce log. Les autres profils compilent seulement : aucun flash bringup/trace demandé. [Détails et limites](MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md).

---




---

<a id="record-582541eb610d3dd0"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1271`

## PR #268-A — Retrait du drapeau desktop skipCull : PASS matériel CYD (8 novembre 2026)

Le firmware `esp32-cyd` normal au SHA `b985b94b4f0a8311c86469f13173e4008e059af9` a confirmé sur le vrai CYD `Render=140 Game=0 Canvas=44`, soit `Render_t 144→140 B` après suppression du flag `skipCull` persistant. Le menu développeur desktop et l'oracle géométrique restent intacts ; deux producteurs BSP natifs utilisent le culling standard constant, sans nouveau propriétaire ni allocation. CI [push #42523265828](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523265828) et [PR #42523269645](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523269645) **SUCCESS 100/100** chacune. `device-monitor-261108-224813.log` : NEW GAME + LOAD V11 Entrance, caisses/portes/dialogues/ramassages, Malwrath trois triples salves puis mort, secret, HUB, deux retours menu, deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, `largest8=86004`, `shapeData/mediaTexels=NULL`, aucun panic/WDT. **PASS ciblé A** ; pas de gain net heap ou de parité pixel-perfect mesurés. **Suite sur la même PR #268 autorisée ; aucune fusion demandée.** [Rapport matériel A](MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md).

---




---

<a id="record-6fb7905079382cfe"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1483`

## PR #244 — accélération BSP native, hardware PASS (1er novembre 2026)

Firmware normal `esp32-cyd` testé sur le vrai classic CYD, log `device-monitor-261101-101936.log`, code `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`, branche `agent/esp32-sprite-bsp-early-admission` depuis main après #241. CI [#41246087961](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246087961) **77/77 PASS**, incluant tests de parité C réel, normal, bringup, trace. Retour utilisateur positif (« Franchement ca marche plutot as mal »). L'admission lit d'abord état visuel/HIDDEN et visibilité de feuille BSP : seuls les sprites admis subissent ensuite les décodages sprite/entity ; tri, FNV, previews read-only, activation/automap, fail-closed, sprites transitoires, PAK et cadence gameplay restent inchangés. Le profil trace conserve ses accès diagnostiques complets.

Sur 16 scans instrumentés, 344 sources / 11 hidden / 333 BSP queries / 7–25 candidats, `SPRITEORDER.scanUs` médiane **3,082 ms** contre **~21,6 ms** pour #243 (~−85,7 % du scan), après une première frame froide à 16,67 ms. Les autres timings d'animation et combat baissent également dans les campagnes observées, sans A/B strict ; pas une preuve que la latence totale du toucher a diminué de 86 %. START intro/Entrance, pickups/clignotement, dialogues/automap/EXIT, puis LOAD slot04 V11, Malwrath triples projectiles deux fois, drop/secret/EXIT validés. Deux `RESIDENTRESET released=18008 empty=1`, deux menus `0f2c9fc3`, `HEADROOM_OK`, zéro PSRAM/crash observé, Render **1332** B, `CORE used=2300`, mémoire baseline #241 inchangée. **#243 indépendant n'est pas inclus** (Render 1308B) et conserve sa réserve UX ; ne pas mélanger les statuts. Code #244 gelé, post-test uniquement docs ; PR prête pour review, merge utilisateur. Voir `MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md`.

# Doom RPG ESP32 — guide de travail




---

<a id="record-2735792b9049153a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1491`

## PR #240 — PASS CYD du retrait des listes texels desktop (31 octobre 2026)

Code testé `c23d8925ab0b56f2752e23f9f6c344341d931f31`, `device-monitor-261031-021905.log` : `sizeof(Render_t)=1332` (−16B vs #239B), `CORE used=2300`, heap8 menu `153160`, LOAD prime `112068`, START prime `112880`, EXIT `158004`, largest8 gameplay `86004`/menu `110580`, `shapeData/mediaTexels=NULL`. Mappings 152/252, payload 8376B. Parcours LOAD/Malwrath triple projectile, drop/secret/EXIT puis START intro/caisse/dialogues/EXIT. Deux resets résident `released=18008 empty=1`, deux menus `0f2c9fc3`, première frame `71ca7465`, PSRAM 0. Statut layout/régression : **PASS ciblé** ; firmware normal `esp32-cyd`. CI push et PR code **SUCCESS** ; commits post-test strictement documentaires.

L'utilisateur a néanmoins identifié un déficit de nervosité perçu dans le combat Malwrath, ainsi qu'un flash blanc fixe pour les pickups. Cette appréciation ne prouve pas de ralentissement causé par −16B. Le jalon feedback/saisie distinct PR #241, empilé sur #240, traite le délai visuel de 120ms comme présentation et fait pulser le flash blanc ; son propre test matériel reste à réaliser. Ne pas considérer ce jalon graphique comme validation de l'audio ni de l'ensemble des familles gameplay.




---

<a id="record-69277a58c9554c00"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1600`

## PR #235 — jalon B PASS classic CYD : palettes desktop span retirées (27 octobre 2026)

**Code testé : `ff28238ad441fa6dafc307c326fdd59680f80332`**, branche `agent/esp32-render-retire-tmpline`, base `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`, [PR #235](https://github.com/Kharn27/DoomRPG-RE/pull/235). [CI code push #40560076246](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560076246) et [PR #40560086753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560086753) SUCCESS. `Render_t::spanPalettes` et `newSpanPalette[16]` réservés à `src/Render.c` desktop, exclus du build ESP32 : **`sizeof(Render_t)=1464`** (vs 1500 pour A) confirmé par le boot CYD, `Game=0 Canvas=44 Total=2268`. Garde hôte native ajoutée. Pas de changement de raster, PAK, RNG, gameplay ni sauvegarde.

**START→INTRO→Entrance→EXIT** : intro `ade0195d`, BSP CRC `623f34e4`, arène `14095/c3882516`, première frame **`71ca7465`**, déplacements/strafe/rotations, caisse127→Armor Shard, armure 0→4→8→12, dialogue88 opcode8→19 et annulation seconde boîte, porte275 animée ouverte puis refermée après monster turn, caisse56→Rocket ramassée. **LOAD slot04 V11→Malwrath→EXIT** : checkpoint 5604B, `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 copies4/draws4→2→0, deux ripostes de trois projectiles204 drainés avant dégâts, Malwrath HP11→6→2→0 (shotgun+shotgun+pistolet), drop Health Vial tile284, Bullet Clips sprite324 tile317, Flak Jacket tile253, secret portes112/111 +5XP. Deux `RESIDENTRESET 141928→159936 released=18008 empty=1` ; deux menus `0f2c9fc3`, sortie sans SAVE, `shapeData=mediaTexels=NULL`. Heap8 gameplay `113988/86004` (+16B vs A), menu `159936/110580` (+28B vs A), bloc max inchangé.

Aucun fatal/RNG fail visible, mais `BOUNDARY-INLINE` et décalage de coordonnées x des projectiles de `0x40000000` toujours présents. Ni SAVE neuf, ni endurance/toutes-cartes, ni A/B vitesse ou fingerprint du SHA embarqué. Détails dans `ESP32/MILESTONE_PR235_RENDER_SPAN_PALETTE.md`. **Geler code B `ff28238ad`, terminer uniquement par documentation + CI post-doc, puis PR merge-ready ; merge utilisateur uniquement.**

---




---

<a id="record-d68e9c7e39123f40"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1922`

## PR #222 — Canvas init ABI 2→1 : PASS sur CYD / clôture (20 octobre 2026)

**Dernier code firmware normal `esp32-cyd` réellement éprouvé** : `adb075773c8698fd2cd6fc8a913e07aa00412c21` sur [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222), [CI push #39332204874 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332204874), [CI PR #39332212609 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332212609). RAM **49 536 B**, flash **825 629 B** (−20 B face à 3→2). Sur ESP32, l'allocation du Canvas n'est plus une ABI desktop : `EspNativeEngineRoot_initCanvas` locale à `engine_stubs.c` garde l'allocation, le zéro, les champs par défaut et le diagnostic ; source normalisée verrouillée par FNV **`b621a796`**. `DoomCanvas_free` est **le seul export restant** du bridge Canvas (il contient encore les routines de raster natif privées). **Canvas vaut toujours 44 B**.

**Parcours matériel contrôlé** : `INIT exports=1 bytes=44`, `CORE READY used=2500` ; layout HUD `160x80@0,20`, framebuffer 160×120, MENU FNV `0f2c9fc3`; START → intro `ade0195d`, `FINAL-CONTINUE` puis `INTRODISP recovered=34056` ; Entrance CRC `623f34e4`, arena **14095 B/c3882516**, rendu frais et PlayerState. Deux Armor Shards donnent `armor 0→4→8`. HUB SYS → EXIT (`RESIDENTRESET ... empty=1 saveWrite=no`) → MENU FNV canonique → MENU_MAIN LOAD **slot07 V11/5604 B** réellement restauré (`state=3 intro=skipped`, monde `restored-exact`, 30 monstres / 22 actifs), puis mouvements/portes/activation à **24**. Tir réel sur `sprite7` `MONSTERCOMBAT hp6→3 armor4→2 ammo38→37`, et riposte **après l'animation** `MONSTERRETAL hp30→27 armor10→8 damageTotal=5`, cue de dégâts et feedback clos. `shapeData/mediaTexels=0x0` aux frontières chargement/menu/reprise.

**Mémoire constatée, sans inférence de fuite universelle** : boot MENU `heap8=154860 largest8=110580` aux 5/10/15 s ; intro `129244/98292`; gameplay neuf aux 52, 57, 62, 72 s et gameplay chargé aux 85, 90, 96, 101, 106, 112 s : **`heap8=113768 largest8=86004` constants**. `NATIVEFRAME BOUNDARY-INLINE` isolé est le fallback borné déjà connu ; pas de crash. Pas de SAVE neuf ni de mort sur ce SHA, ni SHA imprimé par le Serial. Les fingerprints et chiffres doivent rester attribués à ce seul code testé.

**Après PASS** : gel strict du code `adb075773c8698fd2cd6fc8a913e07aa00412c21`. Documentation exclusivement après test, CI doc puis revue/merge par l'utilisateur ; **ne pas retirer `DoomCanvas_free` dans cette PR**. Après fusion confirmée, relire le nouveau `main`/SHA et repartir sur une nouvelle branche dédiée au dernier cycle de vie Canvas.

---




---

<a id="record-83bd64f4d33ff905"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1934`

## PR #222 — ABI Canvas startup 3→2 : procédure et PASS CYD (19 octobre 2026)

**SHA matériel normal `esp32-cyd`** `5c76e7f73e019200c3296a5567891b21170093df`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222). [CI push SUCCESS #39330881971](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330881971), [CI PR SUCCESS #39330886161](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330886161), RAM **49 536 B** et Flash **825 649 B**. `DoomCanvas_startup` est maintenant une **fonction locale du stage `DoomRPG_startEngineLayout`** `EspNativeEngineLayout_startupCanvas`, plus un export du pont Canvas ; seulement **init/free** restent. `Render_setup`/police `a.bmp` et `startupMap/skipIntro` sont inchangés par contrat hôte (FNV `9166e429`).

**Séquence de test effectuée sur le classic CYD** : `INIT exports=2`, layout `160x80@0,20`, menu FNV `0f2c9fc3`; luminosité 25 % réellement restaurée depuis config SD ; START `state=9`, intro FNV `ade0195d`, disposition récupérant **34 056 B** ; Entrance `CRC=623f34e4`, arena 14095B / `c3882516`, gameplay (mouvements et dialogue event88 : `EV_DIALOG` puis `EV_NEXTSTATE`/`EV_CHANGESTATE` via `DIALOGCHAIN`); EXIT avec `RESIDENTRESET ... empty=1`; puis chargement réel slot07 V11/5604B → `ST_PLAYING=3` sans intro. La reprise conserve 30 monstres, 22 actifs initialement, mouvement/arme/porte ; activation à 24, `MONSTERRETAL COMMIT` réel de `sprite=7` (`HP30→27, armor10→8`, feedback), tir manqué consommant **1 munition**, tours livrés. `shapeData/mediaTexels=0` toujours confirmés. `heap8=113568 largest8=86004` identiques aux derniers `ALIVE` après reload.

**Interprétation** : ce PASS concerne la transition du startup et ses principales non-régressions ; pas de test de mort, nouveau SAVE ni absence universelle de fuite. Les valeurs de RNG peuvent varier lors du seed sans être une erreur ; l'ordre d'intention audio, pas son `seq` absolu, fait foi. La version testée `5c76e7f73e019200c3296a5567891b21170093df` est gelée ; les commits suivants forment un nouveau jalon et demandent une nouvelle validation hardware. Toujours branche agent, aucun merge automatisé.

---




---

<a id="record-224f4ae45891f9f7"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1944`

## PR #222 — Canvas state ABI 4→3 : parcours utilisateur matériellement éprouvés (19 octobre 2026)

**Code testé sur `esp32-cyd` : `ebba9c6586ecb8919937f8067442faac08e2a2f8`** ([PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222), base `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`), [CI push verte #39328930441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328930441), [CI PR verte #39328938740](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328938740). `DoomCanvas_setState` est retiré de l'ABI CYD : `INIT exports=3`, désormais init/free/startup uniquement ; MENU, intro START et PLAYING LOAD sont routés via `EspNativeMainMenu_transitionCanvasState` sur les quatre appelants natifs. Aucun nouvel owner lourd, aucune mutation du monde par cette refactorisation ; RAM statique **49 536 B**, Flash **825 653 B** (+8 B par rapport au dernier #221).

**Protocole exécuté sur le vrai classic CYD** : boot `exports=3` et menu FNV `0f2c9fc3`; Help/About 83 lignes (scroll bas/haut, retour), Options → Video → luminosité 100→25 persistée → retour avec FNV exact; START → `ST_INTRO=9`, audio STOP_ALL→5039, première frame `ade0195d` → dernier Continue → teardown **34 056 B** → Entrance `CRC=623f34e4`, arena `14095/c3882516`, jeu jouable. Déplacement, deux pickups Armor Shards, ouverture de porte. HUB SYS → EXIT sans SAVE, reset `released=18008 empty=1` et menu `0f2c9fc3` retrouvés. Enfin LOAD **effectif** du slot07 `V11/5604 B` → `ST_PLAYING=3` directement sans nouvelle intro : 30 monstres, 22 actifs, MOVE/STRAFE et automap opérationnels après reprise. Ce nouveau témoin valide **LOAD depuis MENU_MAIN** après EXIT ; il ne prouve pas un LOAD déclenché depuis le menu de mort.

**RAM / limites** : gameplay neuf à 280112/285451 ms et gameplay rechargé à 316979/321983 ms : `heap8=113568 largest8=86004` constants aux points fournis ; pas de garantie universelle sur toutes les cartes. `shapeData/mediaTexels=0x0` aux frontières START, EXIT et fin de LOAD. `NATIVEFRAME BOUNDARY-INLINE` attendu sur une rotation, sans échec dans ce segment. Aucune mort, aucun coup réellement porté par les 22 monstres, aucune capture visuelle indépendante ni SHA firmware Serial sur ce test. **Code gelé** au commit `ebba9c6586ecb8919937f8067442faac08e2a2f8`; clôture documentaire seulement jusqu'à revue/merge humain.

---




---

<a id="record-c92c0bd44b179657"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2008`

## PR #221 — retrait du texte Canvas desktop : validation réelle CYD (19 octobre 2026)

Base `main 90cb0d054e9ec234690c27935e68a19cc805a464`, branche `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221), **dernier SHA code texte validé** `f9d8061fd342e77d4c83271075c077a470b0207a`. [CI push #39181089435 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181089435) et [CI PR #39181183706 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181183706).

**Canvas desktop ABI désormais à 4** (`init/free/setState/startup`). Le rendu texte passe par `EspNativeCanvas_drawText(DoomCanvas_t*, const char*, x, y, flags)` ; corps du raster inchangé `b4296a8f`, blitter privé `4c4a9a93`. Le moteur desktop original n'est pas modifié pour les builds non ESP32. Tests hôte + symboles ELF empêchent la réintroduction de `DoomCanvas_drawString1` dans les trois profils.

**PASS ciblé sur le vrai CYD** : Help/About 83 lignes, navigation `0→8→16→24→32→40→32→24` et BACK ; FNV stables `5f22cf6b/d0788359/9213df95/b0191189/4c944ee5/943f0b77`, menu `0f2c9fc3`. Options `0acffb35`, luminosité 75→100→25→100 via SD native et retours OK. START→intro première image `ade0195d`→sortie (+34 056 B)→Entrance CRC `623f34e4`, arena `14095 B` FNV `c3882516`, resident ready. Deux `ALIVE` jeu `heap8=113584 largest8=86004` à ~38,7 et ~43,7 s ; `shapeData/mediaTexels=NULL`. L'extrait n'a ni header boot `exports=4` ni SHA embarqué, ni SAVE/LOAD, combat ou EXIT. **Ce témoin reste attaché au code texte `f9d8061`, pas à un firmware UI ultérieur.**

Le jalon B (grille d’armes depuis le HUD, retrait de WPN et fermeture après sélection) a un **premier PASS matériel** sur `0482f13`, puis un **PASS matériel post-review** sur `813987e` détaillé en tête du guide.

---




---

<a id="record-202b5b439a94ea74"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2020`

## Animation d'ambiance native — PR #220, régression post-review validée sur CYD (19 octobre 2026)

[PR #220](https://github.com/Kharn27/DoomRPG-RE/pull/220), base `main` `16155aec8e741151c5f057e95c7fe395a15521e8`.
**Dernier commit de code** : `5b0439f801532cf070d8dae57f13a7345d0eea29`, [CI SUCCESS #39179286818](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39179286818) (56 étapes). Les deux P2 de review sont corrigées ; **la session CYD post-review a été jugée OK par l'utilisateur**, avec limites ci-dessous. L'ancien PASS de respiration rouge était sur `3b8c2135bc2f4307eaa0deb633f7314c93ea1c27`. La PR peut être remise en Ready for review pour le merge humain.

La présentation **reste pilotée par les changements de phase, pas un FPS permanent**. Les sprites immobiles éligibles utilisent la politique `esp_native_ambient_sprite.h`, avec retraitement des animations fixes interdit. Pour les voyants, l'overlay natif des lignes doit être actif *également dans `renderAmbient`* : sinon une porte déverrouillée retombe visuellement sur la texture immutable rouge, ou un rendu sur porte ouverte échoue. Le wrapper `EspNativeGameplayFrame_renderAmbient` dans `esp_native_dynamic_line_render.c` préserve cette frontière.

**Cadences finales** (champs en `esp_native_wall_indicator_animation.h`) : rouge/verrouillé logique 9, `0,0,1,2,3,3,2,1` à 360 ms par phase, respiration **2,88 s** ; vert/déverrouillé logique 10, `0,1,2,3` à 144 ms par phase, **576 ms**. Ce sont des indices dans les quatre textures physiques PAK, sans création d'assets. Le masque de voyants visibles et l'heure d'échantillonnage sont publiés uniquement après le raster mural réussi ; la comparaison des phases absolues décide du prochain rendu. Une action de navigation ne rallonge donc pas le cycle. Jeu/RNG/world/activation jamais mutés par le simple redraw.

**Corrections P2 post-review, CI + régression hardware ciblée** : la famille monstre sous-type 4 anime les frames 0/3 en ~250 ms (les autres monstres en ~4 s) sans mutation de l'état ; les témoins `ambientCandidates` / `ambientFastCandidates` / `ambientRapidCandidates` sont désormais comptés **après écriture effective de pixels** dans `drawAt` et non à l'admission de BSP. Les copies CROSS et sprites glow utilisent leurs compteurs de pixels respectifs. En l'absence de sprites rasterisés et de voyant visible, aucune re-présentation idle ne doit être déclenchée ; les actions restent indépendantes de l'horloge. Ces chemins spécialisés sont prouvés par tests hôte/CI ; le dernier log CYD ne démontre pas individuellement chaque cas de culling ni la cadence Phantom.

**Playtest normal CYD sur le code antérieur** : armor shards et flamme visibles animés, vert durable après EV_UNLOCK dans un essai précédent ; utilisateur approuve le rouge ralenti sur la révision `3b8c2135`. Déplacements, dialogue, pickups et ouverture/fermeture dans le dernier journal ; `heap8` stable à `110216` sur les dernières mesures, plus grand bloc `86004`. `shapeData` / `mediaTexels` NULL, 21 TU desktop toujours exclues. Absence de FAIL limitée aux extraits fournis, pas de garantie sur toutes les cartes. Voir [PORTING_STATUS.md](PORTING_STATUS.md) pour les limites détaillées.

**Régression après corrections P2 sur le CYD** : « Ça m'a l'air ok :) ». Logs `esp32-cyd` avec MOVEs, TURN, dialogue opcode 26 et fermeture, pickups et flashes, sans `[AMBIENT] FAIL` visible dans l'extrait. Entre `[ALIVE] uptime=228293` et `268626 ms`, `heap8=112640 largest8=86004` constants (environ 40 secondes). Les tours de monstre observés ont `activeCount=0`, donc il **n'y a pas de test matériel de l'animation subtype 4** dans ce segment : ne jamais déclarer ce chemin matériellement éprouvé. La CI du code corrige le contrat et les tests hôte. Pas de nouvelle modification de code après ce PASS.

**Reprise après merge** : vérifier le SHA GitHub réel de `main`, et relire `PORTING_STATUS.md`, ce guide et les dernières notes avant tout nouveau `agent/*`. Ne pas modifier la mécanique de combat à l'occasion de ce jalon d'animation ; investiguer séparément le spam `[NATIVESPRITE] CROSS` en idle si un nettoyage des logs est choisi.

---




---

<a id="record-418ddb50bf7374af"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2097`

## Historique PR #218 — luminosité native et retrait du keybinding desktop (état daté du 18 octobre 2026)

> **Archive historique** : les nombres de fonctions Game et les états
> « à faire » de cette section étaient exacts au SHA #218 mais sont
> remplacés par le statut #219 ci-dessus. Ne pas les appliquer au
> firmware courant.


**Base `main`** :
`8a9c28940b03ab1ee10d5cdc720a26b6f08cbb4e` ;
branche `agent/esp32-native-backlight-options`,
[PR #218](https://github.com/Kharn27/DoomRPG-RE/pull/218).
**Dernier SHA de code validé sur le vrai CYD classic** :
`3c36f7544e537ec96f77c7fa077b66636cd6db0f`.
[CI SUCCESS #39127502174](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127502174)
et [#39127499576](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127499576)
(host, `esp32-cyd`, bringup, trace, ELF).
Le test matériel transmis couvre boot + Options/Luminosité + Load Game slot09
et déplacements/combats ; il valide cette frontière, pas tout Doom RPG.
L'utilisateur merge lui-même après review.

### Utiliser le réglage sur la carte

1. Flash normal : `cd ESP32 && pio run -e esp32-cyd -t upload -t monitor`.
   À l'initialisation, `PlatformVideo_begin` installe le PWM
   **GPIO21 actif HIGH**, 5 kHz/8 bits, canal 7, valeur initiale
   **100 %** ; puis `SD.begin` et
   `EspNativeConfig_loadAtBoot(sdReady ? 1 : 0)`.
2. Naviguer **MENU_MAIN → Options** (deux taps relâchés sur Options),
   puis **LUMINOSITE** (deux taps relâchés sur sa carte).
   Dans le sous-menu du rail droit, **un tap** choisit
   25, 50, 75 ou 100 %. La carte courante est soulignée
   par le focus rouge. BACK du sous-menu est à un tap ;
   Back d'Options demande deux taps et ramène au menu principal.
   INPUT et SOUND restent désactivés.
3. Le fichier persistant est exclusivement
   **`/DoomRPG-ESP32.cfg` à la racine de la microSD**,
   non `Config`, non `.sav`, non le `.pak` et non le ZIP.
   Format : **12 B**, `DRCF`, version 1, pourcentage (25/50/75/100),
   réservés zéro et checksum FNV-1a LE32.
   Aucune option PC, souris ou manette n'est migrée.
   **Premier boot sans fichier** : c'est valide, 100 %,
   aucun fichier créé automatiquement.
4. Une sélection différente commence par
   `[NATIVECONFIG] SAVE result=committed version=1 percent=75 ...`,
   puis `[BACKLIGHT] SET percent=75 duty=191/255`.
   Écriture : `.cfg.tmp` puis read-back + `.cfg.bak` puis
   renommage et relecture. Si SD en erreur, **pas de
   changement PWM** ; si primaire absente/invalide
   mais backup valide, chargement backup ; sinon
   défaut sûr 100 %. Le loader ne lit jamais une
   entrée desktop `Config` v23.
5. Débranchement/rebranchement réapplique le fichier
   au début du boot. Le **PASS de restauration réellement
   montré** est celui de 50 % sur la première révision du
   sous-menu : `LOAD source=primary ... brightness=50`.
   Le dernier SHA démarre aussi avec fichier valide à
   `brightness=100`, puis enregistre correctement 75 %.
   **Un redémarrage après le changement à 75 % n'a
   pas été fourni** ; ne pas lui attribuer un PASS fictif.

### Ce qui a été désengagé, et ce qui reste

- Le firmware ESP32 ne compile pas `src/Game.c`. Son pont
  `esp_legacy_game_bridge.c` ne possède plus que **3**
  fonctions de compatibilité :
  `Game_init`, `Game_unloadMapData`, `Game_activate`.
  `Game_loadConfig`, ainsi que les lecteurs desktop
  `File_readByte` et `File_readInt` sont retirés,
  anciens tests et audits positifs remplacés.
- Les trois tableaux de configuration clavier
  `keyMapping[12]`, `keyMappingTemp[12]`,
  `keyMappingDefault[12]`, plus leur fonction
  `DoomRPG_setDefaultBinds`, ne sont plus dans
  les TU ESP32. Leurs **1584 B** sont récupérés
  en stockage statique. Le décodage souris/clavier/manette
  de `src/DoomRPG.c` n'est pas lié et ce fichier reste
  référence du port desktop, intact.
- Le toucher sur classic CYD utilise
  `platform_input.cpp`, les dispatchers UI et
  `esp_native_gameplay_input.c`. Le lecteur
  natif de ressources PAK `Render_loadMappings` est
  **maintenu** ; ne pas confondre mappings de textures
  avec key bindings.
- L'audit ELF
  `--require-retired-doomrpg-keybinds` vérifie
  que les six symboles desktop sont absents des
  owners et du binaire final sur les trois profils.
  `desktop_keybind_retirement_host.py` couvre
  les frontières touch/mappings, et
  `native_config_host.py` valide stockage simulé,
  version, corruption, redémarrage et rollback.
  Ils ne remplacent pas les logs réels de la carte.

### Mesures et critères matériels clos

Le firmware normal passe de **51072 à 49488 B**
de RAM statique (**1584 B économisés**), et de
**821881 à 821285 B** en flash (**596 B économisés**).
`heap8` post-mappings progresse de `153308`
à `154892`, `largest8=110580`.
Après changement SD : `154692` (delta
de -200 B dû à l'utilisation SD, observé avant/après retrait).
Sur le gameplay restauré du slot09 :
`heap8=113592`, `largest8=86004` stables.

Trace du 18 octobre, même firmware :
`[NATIVECONFIG] LOAD source=primary ... brightness=100`,
`[OPTIONSBRIGHTNESS] SELECT percent=100->75`,
`[NATIVECONFIG] SAVE ... percent=75`,
`[BACKLIGHT] SET percent=75`,
BACK enfant puis parent, `[NATIVESAVE] LOAD ... version=11
bytes=5604 map=1`, `V9-SPATIAL-STAGE ... exact=yes`,
`[ENGINESESSION] RESUME-VISIBLE map=1`.
Les taps monde confirmés incluent `TURN_LEFT`,
`TURN_RIGHT`, `STRAFE_LEFT`, `STRAFE_RIGHT`,
`NEXT_WEAPON`, `SELECT`, `FORWARD`.
Attaques et ripostes commit, monté de niveau 1→2
avec popup/tap, gib et drop natifs présents.
`shapeData==NULL`, `mediaTexels==NULL`
sur les frontières contrôlées ; aucun avertissement
de divergence RNG dans ces logs.

**Statut : merge-ready sous réserve de la review**,
clôture post-hardware en commits **docs-only**.
Pas de nouveau code après les logs de PASS.
En cas de nouveau commentaire review impliquant un changement
de code, refaire la CI et un test ciblé sur le CYD :
la validation matérielle ne se transmet pas
automatiquement à une variante non flashée.
Ne pas merger dans `main` sans demande explicite.
Au prochain jalon après merge, lire le nouveau SHA de
`main` et ses deux documents de référence.

---




---

<a id="record-7609c508e336f838"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2596`

## Lecteurs RWops de Config — extraction native (15 octobre 2026)

Code testé `eaa915aacf5171dbd118758ab33bb402f9f9edee`;
[CI PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38717722550).
`src/esp_doomrpg_config_read.c` est maintenant propriétaire
des deux corps identiques au desktop `File_readByte` et
`File_readInt`. Suppression des corps du `DoomRPG.c` généré
avec garde d'empreinte/égalité du générateur et contrôle de
l'ELF (exactement 2 exports dans la TU native, zéro dans le généré).
Preserver `char` signé, `SDL_SwapLE32`, et la sémantique SDL_RWops :
**ne pas prétendre avoir corrigé les lectures courtes ou NULL**.

Tests locaux reproductibles :
```sh
python3 ESP32/test/doomrpg_config_read_host.py
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```
CI : parité hôte 4 096 appels, 8 194 octets, profils
normal/trace/bringup PASS. Vrai CYD normal : boot, absence
de Config traitée correctement, LOAD V11 slot07 via le HUB,
restauration exacte des overlays et activation, gameplay,
attaques et ripostes avec RNG probes intacts, RAM stable,
`shapeData/mediaTexels=NULL`. **La trace indique
`Config file present=no` : aucun fichier Config réel n'a
été lu physiquement.** Ce PASS couvre l'intégration et
l'absence de régression sur ce chemin, pas un parse physique
de Config présent. Si un futur test utilise un Config réel,
valider sa lecture sans modifier le fichier de sauvegarde.
Le renderer signale toujours `LEGACY_GUARD/SPAN_OOB/RECOVERED`,
hors périmètre du lecteur binaire. Pas d'autre changement
de firmware après cette validation.





---

<a id="record-bcde48850874cb37"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2685`

## Extraction DoomRPG — présentation SDL/clip native (CYD validé le 15 octobre 2026)

La famille de sept méthodes **réellement liées** de présentation
`DoomRPG_setClipFalse/True`, `DoomRPG_setColor`,
`DoomRPG_setFontColor`, `DoomRPG_fillRect`,
`DoomRPG_drawLine` et `DoomRPG_flushGraphics` a un propriétaire
permanent : [`src/esp_doomrpg_presentation.c`](src/esp_doomrpg_presentation.c).
Le script [`scripts/build_engine.py`](scripts/build_engine.py)
contrôle les corps adaptés (CRC + égalité exacte) et enlève ces sept
définitions de la **copie générée** de `DoomRPG.c`.
L'original desktop reste intact. Aucun framebuffer supplémentaire ;
le raster utilise le contexte SDL/CYD existant et le framebuffer
**160×120 RGB565**, avec son clip et les couleurs habituelles.
`drawRect` et `drawCircle` n'étaient pas parmi les exports liés
identifiés : **ne pas les compter comme migrés**.

Vérification hôte :

```sh
python3 ESP32/test/doomrpg_presentation_host.py
```

Le test compare les vraies définitions adaptées aux sources natives
et exerce **1 600 opérations déterministes** de clip, rectangles,
lignes, changement de couleur/font, flush et sentinelles dans un
simulateur SDL/RGB565. Pour le binaire, compiler les trois profils
`esp32-cyd`, `esp32-cyd-trace`, `esp32-cyd-bringup` et utiliser
l'audit `tools/audit_desktop_elf.py` avec
`--require-native-doomrpg-presentation` (intégré en CI).
Dernier code testé `1840009295909088f97d94b806320585ef832e41` ;
[CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38693375415).
Pour flasher le **profil RAM de référence** sur classic CYD sans PSRAM :

```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

La validation matérielle de l'utilisateur couvre les transitions
UI et MAP_INTRO, les dialogues et le monde, les déplacements/rotations,
l'attaque des monstres, le chain-blast de trois barils, les effets
visuels et SAVE V11 / LOAD. Test post-trigger utile à conserver :
après ouverture de porte `line=87`, activation
`sprite=10 activeCount=21` ; SAVE slot07 à `1632,992 / 192`
(dos au monstre) puis LOAD et un PASS_TURN **sans rotation**.
`activation FNV aca2058f` et `monster FNV 966ac091` sont
restaurés ; le monstre `sprite=10` attaque avec
`DAMAGECUE side=BACK`. `shapeData/mediaTexels` restent NULL et
`heap8=112128 largest8=86004` dans ce passage.

**Portée limitée** : une même activation après LOAD n'établit pas
que tous les monstres SHOW par trigger sont restaurés correctement.
Les protections `NATIVEFRAME LEGACY_GUARD/SPAN_OOB/RECOVERED`
restent un problème de renderer compact distinct. Tests hôte,
CI et playtest ne prouvent pas la parité absolue des pixels,
ni une accélération. La présentation ne doit pas être utilisée
pour réintroduire un framebuffer ou la dépendance ZIP runtime.





---

<a id="record-df1aa7cfb68964c8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:3089`

## Root-B — `errorStr[64]` desktop supprimé du root ESP32 : PASS matériel (9 novembre 2026)

[PR #277](https://github.com/Kharn27/DoomRPG-RE/pull/277) : le buffer `DoomRPG_t::errorStr[64]` est conservé pour le desktop/oracle mais absent de l'ABI CYD normal/bringup/trace. Le fatal natif continue d'utiliser `errMsg[256]` sur la pile ; `graphSetCliping` et le garde intro restent inchangés. Assertions ABI + garde du dépôt et builds CI valident la frontière logicielle. `DoomRPG_t` **264→200 B**, autres structs `Render=112, Game=0, Canvas=40` ; total structurel **848 B**, sans gain net de heap déduit. Firmware normal au SHA `cecab8f6d123e0330860398b8d676a823b09a79a`, `device-monitor-261109-021812.log` : boot complet, OPTIONS/VIDEO, START/intro/Entrance, portes/dialogues/loot, EXIT, LOAD V11 slot04, combat Malwrath avec trois ripostes triples, mort/drop et second EXIT. **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY** ; `largest8=86004`, `shapeData/mediaTexels=NULL`, aucune panic/WDT. Quatre diagnostics `BOUNDARY-INLINE` préexistants restent à surveiller. HELP et death/RETRY non testés dans ce log. Ce PASS ne garantit ni parité visuelle intégrale ni performance/gain heap mesurés.

---




---

<a id="record-f8e7eb2948b4bbe0"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:3101`

## Root-D/B — six propriétaires et deux scalaires desktop retirés en une fois : PASS CYD (10 novembre 2026)

**[PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282) : firmware validé `d1661f63bb062fbe721972032a9bfc39fd2d866c`; [CI #42716960340](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42716960340) 2 checks SUCCESS.** À la suite du premier PASS Root-D/A (champ `closeApplet` 4 B), Root-D/B retire d'un bloc sur CYD **24 B de pointeurs** (`entityDef`, `combat`, `hud`, `menu`, `particleSystem`, `sound`) et **8 B de scalaires inertes** (`errorID`, `upTimeMs`). Tous sont conservés dans le struct desktop/oracle, sans changer le comportement de référence ; `DoomRPG_t` **196→160 B**, total structures du boot **808 B**, root `SDL_calloc` mesuré **176 B**. Le destructeur libère uniquement les propriétaires restants `menuSystem`, `render`, `doomCanvas` et root. `player` et `game` restent des sentinelles NULL pour les gardes des autres composants, la RNG legacy reste vivante, `imageMemory` est modifié par les ressources natives et `graphSetCliping` garde l'intro.

**Serial réel `device-monitor-261110-002822.log` : 2265 lignes, 283480 B.** Nouveau boot ROM après 2 lignes `ALIVE` de la session antérieure ; classic CYD 4MB/0PSRAM, PAK, `shapeData/mediaTexels=NULL` dans les étapes contrôlées. START/intro/Entrance, porte275, dialogs opcode26/8→resume19, caisse loot transformée et 20 miniatures non bloquantes ; HUB/EXIT, LOAD V11 slot04, porte113, 3 ripostes Malwrath à 3 projectiles, combats, drop, puis second HUB/EXIT. **2× HEADROOM_OK** marge8=28404/27592 B, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, `heap8=130872` au menu final. Zéro panic/WDT/fatal. **19× `NATIVEFRAME BOUNDARY-INLINE`** connus, à traiter séparément ; HELP et death/RETRY non testés.

**Frontière** : ce PASS couvre seulement le SHA testé ; après le test, docs-only jusqu'au merge. L'ABI réelle Xtensa valide `sizeof(DoomRPG_t)==160`; le compilateur hôte LP64 valide la visibilité positive/négative des champs et la destruction 4096×, mais pas `sizeof` ESP32. Le runtime ne reprend ni la lecture ZIP directe ni les gros buffers desktop.

---




---

<a id="record-842f53e2c789849c"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:3111`

## Root-D/A — `closeApplet` desktop-only : PASS CYD, avant extension (9 novembre 2026)

[PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), firmware réellement flashé `7af835d58b7e6b00a33e70a559ade69337fe4a36`. Seul le flag `DoomRPG_t::closeApplet` et son init native (toujours `false`) sont retirés du CYD, tout en gardant la boucle originale desktop/oracle ; header ABI CYD négative et desktop/oracle positive testés sur tous les sources natifs. `DoomRPG_t` 196→192 B, boot total structures 840 B, root alloué 208 B versus 212 avant. [CI #42707539803](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42707539803) SUCCESS.

Test normal sur classic CYD : `device-monitor-261109-234232.log` (1409 lignes / 171218 B), boot + START/intro/Entrance, porte, dialogues, caisse et pickups, Fire Ext, deux sorties menu, LOAD V11 slot04, Malwrath triple projectile trois ripostes et mort/drop. **2× `HEADROOM_OK` marge8 30796/29984, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `shapeData/mediaTexels=NULL` et aucune panne fatale. Dix diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus, non expliqués par le retrait. HELP et death/RETRY non testés. **Ce PASS couvre uniquement le SHA testé**. Extension du retrait des vieux propriétaires root dans la même branche à la demande utilisateur : CI et nouveau PASS matériel obligatoires avant merge de la branche étendue.

---

### Protocole général

1. Lire le vrai SHA `main`, [`PORTING_STATUS.md`](PORTING_STATUS.md) et [`ARCHITECTURE.md`](ARCHITECTURE.md) ; examiner les fonctions legacy concernées dans le repo.
2. Partir **du SHA exact** après chaque merge ; créer une branche `agent/*`. Jamais de merge automatique dans `main`.
3. Choisir **une famille cohérente bornée** ; introduire uniquement le propriétaire natif durable et les guards de parité nécessaires. Les cas non couverts restent **fail-closed**.
4. CI sur `esp32-cyd` ; vérifier symboles, mémoire, allocations, signatures, flux d'appel, invariants. Les tests locals/CI ne sont pas présentés comme tests hardware.
5. Push de la branche, flash du firmware normal par l'utilisateur, collecte des **logs Serial réels**, comparaison avec le comportement attendu. Diagnostiquer, corriger, committer et push sans redemander.
6. Après PASS : geler la frontière du code testé ; commits suivants **docs-only** avant merge-ready. Toute nouvelle modification de code nécessite sa propre validation.
7. Actualiser **seulement** les faits du statut courant dans `PORTING_STATUS.md`. Pas de nouveau fichier `MILESTONE*.md` par micro-changement. Les commits et PR forment l'historique.

### Mini check-list runtime

- Boot normal, SD et PAK prêts, menu stable.
- Identité de la carte et FNV non contradictoires avec l'état attendu.
- `shapeData == NULL`, `mediaTexels == NULL` ; pas de source ZIP runtime.
- Allocations et cache bornés, pas de changement sournois d'owner mutable.
- Tester uniquement les trajets pertinents à la frontière (START, mouvements, rotations, portes, dialogue, HUD, LOAD, monstres, EXIT si concernés). **Ne jamais présenter les autres comme testés.**
- Sur Render, distinguer explicitement appel réel du chemin retiré et simple non-régression d'une session.
- Le résultat d'un test est documenté avec **SHA de code précis** et éventuelles réserves ; ne pas recopier tous les logs.



