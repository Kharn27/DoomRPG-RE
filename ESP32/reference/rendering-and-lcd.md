# Renderer, caches, geometry, LCD and presentation

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [ARCH-RC21 — abandon conjoint des wrappers sprite projeté et admission BSP](#record-5dbfe3e60240f0ca) — `MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md:1`
- [ARCH-RC23 — façade native renderTurn, dernier wrapper cardinal éliminé — PASS CYD borné](#record-52832ce8e288c597) — `MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md:1`
- [PERF-LCD-DMA P1 — synchronous wire-order baseline and DMA admission (pending CYD/CI)](#record-1e9e58994253897f) — `MILESTONE_PERF_LCD_DMA_P1_PENDING_CYD.md:1`
- [PERF-LCD-DMA P2 — real SPI2 DMA boot lease (CI/CYD pending)](#record-ae2a03c44fae4da8) — `MILESTONE_PERF_LCD_DMA_P2_PENDING_CYD.md:1`
- [PERF-LCD-DMA P3 — scoped gameplay DMA and one useful music block (pending CYD/CI)](#record-97292902bf92dbe6) — `MILESTONE_PERF_LCD_DMA_P3_PENDING_CYD.md:1`
- [PERF-LCD-REGION P1 — observation only (CI/CYD pending)](#record-379818b922fd7dd9) — `MILESTONE_PERF_LCD_REGION_P1_PENDING_CYD.md:1`
- [PERF-LCD-REGION P2 — exact retained bottom HUD rows (CI/CYD pending)](#record-2ed8264c6da810c2) — `MILESTONE_PERF_LCD_REGION_P2_PENDING_CYD.md:1`
- [PERF-LCD-REGION P3 — same-budget exact local palettes (CI/CYD pending)](#record-b8462bc58a9ec077) — `MILESTONE_PERF_LCD_REGION_P3_PENDING_CYD.md:1`
- [PERF-LCD-REGION P4 — shared exact HUD pool / bounded retry (CI/CYD pending)](#record-b224dd0acd00f271) — `MILESTONE_PERF_LCD_REGION_P4_PENDING_CYD.md:1`
- [PERF-LCD-REGION P5 — shared transient indicator / full HUD candidates (CYD REJECTED — historical candidate)](#record-376b2ea1bd78c7f7) — `MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md:1`
- [PERF-LCD-REGION P6 — permanent exact transport, bounded telemetry (CI/CYD pending)](#record-2cb07eafabc96636) — `MILESTONE_PERF_LCD_REGION_P6_PENDING_CYD.md:1`
- [P7 — LCD endurance CYD + CI PASS](#record-d317115b0fc59798) — `MILESTONE_PERF_LCD_REGION_P7_CYD_PASS.md:1`
- [P8 — real Automap LCD ownership CYD + CI PASS / P9 final gameplay gate](#record-1d90cdbf5abe0812) — `MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md:1`
- [P8 — real Automap LCD ownership (pending CYD)](#record-a3dbc338a2316ca0) — `MILESTONE_PERF_LCD_REGION_P8_PENDING_CYD.md:1`
- [P9 — final production gameplay CYD PASS](#record-e03e0e8e906454a8) — `MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md:1`
- [PR #245B — retirer trois slots desktop de liste visible / comptages BSP (PASS réel classic CYD)](#record-1f145f751d1d284c) — `MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md:1`
- [Post-#244 — retrait des six pointeurs de monde desktop de Render_t (PASS CYD)](#record-69c65b48b9313e4a) — `MILESTONE_POST244_RENDER_WORLD_POINTERS.md:1`
- [PR #246B — quatre comptes BSP desktop hors Render_t natif (PASS matériel ciblé)](#record-73d54b537e06dacc) — `MILESTONE_POST245_RENDER_BSP_COUNTERS.md:1`
- [Post-#245 — retirer le miroir d'en-tête BSP du shell Render (CANDIDAT)](#record-8f440c8401cc9cee) — `MILESTONE_POST245_RENDER_MAP_HEADER.md:1`
- [PR #246C — retirer les ultimes résidus raster desktop évidents de Render_t (PASS MATÉRIEL — CODE GELÉ)](#record-9e8bda60d4192c32) — `MILESTONE_POST245_RENDER_RASTER_RESIDUE.md:1`
- [PR #235 — Jalon B : retrait des palettes de span desktop, PASS CYD](#record-2a05a3d517643eb8) — `MILESTONE_PR235_RENDER_SPAN_PALETTE.md:1`
- [PR #235 — jalon A : PASS CYD (27 octobre 2026)](#record-84f383d9178e3654) — `MILESTONE_PR235_RENDER_TMLINE.md:1`
- [PR #236 — Jalon A : retrait des handles Render desktop, PASS matériel classic CYD](#record-20da242f9a6962c8) — `MILESTONE_PR236_RENDER_DESKTOP_HANDLES.md:1`
- [PR #236 — Jalon B : 7 flags desktop retirés, cache leaf BSP natif, PASS CYD ciblé](#record-aad0a7ef239d3f3a) — `MILESTONE_PR236_RENDER_RASTER_FLAGS.md:1`
- [PR #237 — Retrait des compteurs mémoire desktop de Render_t, PASS classic CYD](#record-66ab516495645c22) — `MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md:1`
- [PR #238 — Jalon B : cinq champs Render opaques desktop retirés — PASS classic CYD](#record-7df7ae708e6317f3) — `MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md:1`
- [PR #238 — Retrait des trois timers raster desktop du shell Render_t — PASS classic CYD](#record-5f09ec38fe269f21) — `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md:1`
- [PR #239 — Jalon A : retrait buffer/curseur BSP desktop — PASS CYD (30 octobre 2026)](#record-53cb8bb557cd60cb) — `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md:1`
- [PR #239 — Jalon B : ownership natif des compteurs de mappings, PASS CYD (31 octobre 2026)](#record-b20442906d4bfc88) — `MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md:1`
- [PR #240 — retrait des listes de texels desktop dans Render_t (PASS CYD ciblé, code gelé)](#record-0b9b619588a34e89) — `MILESTONE_PR240_RENDER_MAP_TEXEL_LISTS.md:1`
- [PR #244 — bounded BSP sprite admission before immutable decode (CYD PASS)](#record-8ff21eefe0213486) — `MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md:1`
- [PR #247 — désengagement de 1 024 octets de Render_t vers EspNativeTrig (PASS matériel — code gelé)](#record-becf101603eb30d9) — `MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md:1`
- [PR #252 — Retrait des compteurs desktop du Render : PASS CYD](#record-6a81135321cc0b57) — `MILESTONE_PR252_RENDER_COUNTERS.md:1`
- [PR #255 — retrait des intermédiaires de géométrie desktop : PASS matériel CYD](#record-d91ce17a21843a49) — `MILESTONE_PR255_RENDER_HALF_SCREEN_GEOMETRY.md:1`
- [PR #260-C/D/E — Render_t=160 et frontière modal HUB : PASS matériel classic CYD](#record-db1f9c031c760ab6) — `MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md:1`
- [PR #260-B — retrait des compteurs de raster : PASS matériel ciblé classic CYD](#record-c95d6da3076c9e9c) — `MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md:1`
- [PR #260 — retrait de l'origine viewport desktop : PASS fonctionnel CYD ciblé](#record-7b7461fabf4c64eb) — `MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md:1`
- [PR #266-B — retrait des compteurs de parcours BSP de Render_t : PASS matériel CYD](#record-1765874a5d072e0e) — `MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md:1`
- [PR #266-C — retrait de Render_t::numLines : PASS matériel classic CYD](#record-78bd4f81d92add8b) — `MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md:1`
- [PR #266 — retrait de Render_t::fracHalfScreenWidth : PASS matériel classic CYD](#record-499de7ff0ba7e778) — `MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md:1`
- [PR #268-A — retrait de Render_t::skipCull : PASS matériel classic CYD](#record-c39b0a0fc016a76a) — `MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md:1`
- [PR #268-B — retrait de Render_t::halfScreenHeight : PASS matériel classic CYD](#record-dcc35b04f2b7222b) — `MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md:1`
- [PR #268-C — Render_t::clipRect retiré : PASS matériel classic CYD](#record-ca3cb2f996999e1d) — `MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md:1`
- [PR #272 — Retrait des tableaux floorColor/ceilingColor : PASS matériel classic CYD](#record-140da0a17dfa8404) — `MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md:1`
- [PR #273 — DoomCanvas renderFloorCeilingTextures desktop-only : PASS CYD](#record-3bfb1f17499ebe55) — `MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md:1`
- [SDL-E1 — raster RGB565 natif : PASS matériel classic CYD (10 novembre 2026)](#record-91bf4f6c9a7a38c6) — `MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md:1`
- [Root-H — retrait du pointeur retour Render → DoomRPG : PASS sur classic CYD](#record-3c41e1698424b071) — `MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md:1`
- [Root-J2 — Render startup à token processus explicite : PASS matériel classic CYD (11 novembre 2026)](#record-b23f5e97eed6a33a) — `MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md:1`
- [Root-J3 — Pré-rendu reçoit son token processus explicite : PASS matériel classic CYD (11 novembre 2026)](#record-de50a57a61e9dfea) — `MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md:1`
- [SDL-F9 — Render startup SDL-free, PASS matériel classic CYD — 11 novembre 2026](#record-dccb8e0155246ba7) — `MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md:1`
- [SDL-F28 — six unités rendu/intro sans SDL.h direct natif : PASS classic CYD](#record-08bec2ab22d8b860) — `MILESTONE_PR337_SDL_F28_NATIVE_RENDER_INTRO_CYD_PASS.md:1`
- [PR #341 / Issue #340 — R-A1 : oracle mural réel — PASS classic CYD (15 novembre 2026)](#record-436c116967dae345) — `MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md:1`
- [SPRITE-REMASTER P2c — physical CYD visual/runtime PASS, CI runner pending](#record-4ed93e9d122a6f9b) — `MILESTONE_SPRITE_REMASTER_P2C_CYD.md:1`
- [UAC-MENU-P2 — correction du cadre trop large, retour utilisateur (PENDING CYD)](#record-f0474200134790eb) — `MILESTONE_UAC_MENU_P2_GEOMETRY_PENDING_CYD.md:1`
- [WALL-SD-P1 — audio validé au deuxième test, correction visuelle PENDING CYD](#record-7ad7855e8b0ffe02) — `MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md:1`
- [PERF-LCD-REGION P9 — final production gameplay CYD PASS (3 December 2026)](#record-14f2b814db07e3b2) — `PORTING_STATUS.md:136`, `DOCUMENTATION.md:132`
- [PERF-LCD-REGION P7 — automated endurance CYD + CI PASS (2 December 2026)](#record-ffb69f75420b081d) — `PORTING_STATUS.md:144`, `DOCUMENTATION.md:140`
- [PERF-LCD-REGION P5b — CYD rollback transport PASS (2 décembre 2026)](#record-23c1da30f183d8d8) — `PORTING_STATUS.md:148`, `DOCUMENTATION.md:144`
- [PERF-LCD-REGION P5 — CYD visual REJECTED / P5b exact P4 rollback (2 décembre 2026)](#record-09a164f910c3c303) — `PORTING_STATUS.md:154`, `DOCUMENTATION.md:150`
- [PERF-LCD-REGION P4 — CYD transport PASS (2 décembre 2026)](#record-0053da3f0f56b3dd) — `PORTING_STATUS.md:160`, `DOCUMENTATION.md:156`
- [PERF-LCD-REGION P3 — CYD measurement PASS / codec REJECTED (2 décembre 2026)](#record-9a3366f539952449) — `PORTING_STATUS.md:166`, `DOCUMENTATION.md:162`
- [PERF-LCD-REGION P2 — CYD transport measurement PASS, visual acceptance pending (1 décembre 2026)](#record-01b2f2c7fa7ca3fc) — `PORTING_STATUS.md:172`, `DOCUMENTATION.md:168`
- [PERF-LCD-REGION P1 — CYD + CI observation PASS (1 décembre 2026)](#record-a0acafc5a8b76984) — `PORTING_STATUS.md:178`, `DOCUMENTATION.md:174`
- [PERF-LCD-DMA P3 FINAL — mesure CYD, lease DMA par image rejeté (1 décembre 2026)](#record-3e56186a69356cde) — `PORTING_STATUS.md:230`, `DOCUMENTATION.md:226`
- [ARCH-RC23 — renderTurn façade native : **1 GNU wrapper production restant, PASS CYD borné** (21 novembre 2026)](#record-586018068454c033) — `PORTING_STATUS.md:496`
- [ARCH-RC21 — projection de sprite et visibilité BSP sans deux wrappers : **PASS CYD borné + double CI code SUCCESS** (21 novembre 2026)](#record-751d12fd54845987) — `PORTING_STATUS.md:514`
- [PR #309 — SDL-F9 : Render startup sans SDLVideo ni alias SDL, PASS matériel CYD (11 novembre 2026)](#record-8449d4b731c981af) — `PORTING_STATUS.md:1092`
- [PR #307 — Root-J3 : PRERENDER sans lecture du processus global, PASS CYD (11 novembre 2026)](#record-3bcdcb0a29b39212) — `PORTING_STATUS.md:1100`
- [PR #305 — Root-J2 : démarrage Render sans lecture du singleton global, PASS CYD (11 novembre 2026)](#record-6a79ec6a0f626c19) — `PORTING_STATUS.md:1116`
- [PR #295 — Root-H : suppression de Render_t::doomRpg, PASS matériel CYD (11 novembre 2026)](#record-92cc1f860e93aaf6) — `PORTING_STATUS.md:1170`
- [PR #272 — Retrait des deux tableaux de couleur Render desktop : PASS CYD normal (9 novembre 2026)](#record-916cf95dcf995453) — `PORTING_STATUS.md:1338`
- [PR #268-C — Retrait du miroir clipRect Render_t : PASS CYD, fusion autorisée (9 novembre 2026)](#record-9798a4f8d39037c3) — `PORTING_STATUS.md:1354`
- [PR #268-B — Render_t::halfScreenHeight retiré : PASS matériel CYD, suite sur la même branche (8 novembre 2026)](#record-1f8c59274b7e9cb1) — `PORTING_STATUS.md:1362`
- [PR #268-A — Render_t::skipCull retiré : PASS CYD, suite autorisée sur la même branche (8 novembre 2026)](#record-5f75b2caaaf6411f) — `PORTING_STATUS.md:1370`
- [PR #266-C — Render_t diagnostic numLines retiré : PASS CYD, merge autorisé (8 novembre 2026)](#record-563a3cc9f18e7b8f) — `PORTING_STATUS.md:1378`
- [PR #266-B — Retrait des compteurs BSP Render_t : PASS matériel (8 novembre 2026)](#record-e6e341f7625f394d) — `PORTING_STATUS.md:1386`
- [PR #266 — Render fractional half-width délogé de Render_t : PASS matériel CYD (8 novembre 2026)](#record-eceee73b9edec37e) — `PORTING_STATUS.md:1394`
- [PR #260 — Render natif 184→160 octets + HUB/impact ownership : PASS matériel, merge autorisé (8 novembre 2026)](#record-dd427d1a37533474) — `PORTING_STATUS.md:1402`
- [PR #260-B — retrait de deux compteurs raster : PASS matériel ciblé CYD (8 novembre 2026)](#record-f162b66641a06b2d) — `PORTING_STATUS.md:1441`
- [PR #260 — retrait des coordonnées de viewport desktop : PASS fonctionnel CYD ciblé (8 novembre 2026)](#record-2f9f1bf6458f9b57) — `PORTING_STATUS.md:1447`
- [PR #246C — résidus desktop raster hors Render_t natif (candidat CI, 2 novembre 2026)](#record-e0105755f2a58deb) — `PORTING_STATUS.md:1553`
- [Post-#245 — retrait de la copie desktop d'en-tête BSP dans Render_t (candidat, 2 novembre 2026)](#record-db93db95e2f2d750) — `PORTING_STATUS.md:1585`, `DOCUMENTATION.md:1453`
- [PR #245B — PASS matériel classic CYD du retrait de trois champs Render (2 novembre 2026)](#record-524b289d492cc796) — `PORTING_STATUS.md:1591`
- [PR #245 — PASS matériel du retrait des six pointeurs Render desktop (2 novembre 2026)](#record-26302aaa97f38aa5) — `PORTING_STATUS.md:1603`
- [PR #244 — PASS matériel classic CYD : accélération admission sprites BSP (1er novembre 2026)](#record-7c0c0e581d09b409) — `PORTING_STATUS.md:1625`
- [PR #238 — jalon B, retrait des cinq champs opaques Render desktop, PASS CYD (29 octobre 2026)](#record-177a420a1c3b7a33) — `PORTING_STATUS.md:1687`
- [PR #238 — retrait des trois horodatages de phases raster desktop, PASS classic CYD (28 octobre 2026)](#record-190bed40223d378f) — `PORTING_STATUS.md:1703`
- [PR #237 — shell Render : dix compteurs desktop retirés, PASS matériel ciblé (28 octobre 2026)](#record-05b80c5b908264c3) — `PORTING_STATUS.md:1717`
- [PR #236 / jalon B — retrait 7 flags raster desktop : PASS fonctionnel CYD, performance NON VALIDÉE (27 octobre 2026)](#record-4144d64e4bcb6fb6) — `PORTING_STATUS.md:1746`
- [PR #236 / jalon A — retrait handles desktop `Render_t` : PASS CYD (27 octobre 2026)](#record-501294593eef3a98) — `PORTING_STATUS.md:1758`
- [PR #235 / jalon B — suppression du scratch palettes `Render_t` desktop : PASS CYD (27 octobre 2026)](#record-ebb9fe6d9223ca62) — `PORTING_STATUS.md:1768`
- [PR #235 — jalon A : retrait `Render_t::tmpLine`, PASS classic CYD (27 octobre 2026)](#record-984f5a88e248d7e5) — `PORTING_STATUS.md:1784`
- [PR #234 / jalon B — snapshot de visibilité sans `Render_t::tmpLine` : PASS CYD (27 octobre 2026)](#record-2dae92e8b09faecb) — `PORTING_STATUS.md:1790`
- [PR #231 / 2e jalon — culling BSP indépendant de Render_t, PASS CYD (26 octobre 2026)](#record-c449954ad3fda1b6) — `PORTING_STATUS.md:1836`
- [PR #231 — dernière ABI Render_clipLine retirée : PASS matériel CYD (25 octobre 2026)](#record-e8331a29023591c2) — `PORTING_STATUS.md:1848`
- [PR #230 — séparation pixel-exclusive des signaux de dégâts, PASS CYD ciblé (25 octobre 2026)](#record-2c808d4b792d8d18) — `PORTING_STATUS.md:1876`
- [PR #228 / Milestone F — occlusion colonnes projetées native, sans `Render_t` : PASS matériel ciblé (24 octobre 2026)](#record-d4f8cd341add03bb) — `PORTING_STATUS.md:1934`
- [PR #227 / Milestone E — 11 ABI desktop Render span-mode masquées sur ESP32 : PASS matériel CYD (24 octobre 2026)](#record-717846948ea80ea7) — `PORTING_STATUS.md:1950`
- [PR #227 / Milestone D — Retrait de Render_renderFloorAndCeilingSolidBG : PASS matériel classic CYD (23 octobre 2026)](#record-2366367f8e9d2ebc) — `PORTING_STATUS.md:1973`
- [PR #226 / Milestone C — Retrait final des 4 ABI raster Render et de leur TU : PASS matériel CYD (23 octobre 2026)](#record-13a8974873539216) — `PORTING_STATUS.md:1993`
- [PR #226 — Retrait des trois entrées Render planes *_Test : PASS matériel CYD (22 octobre 2026)](#record-3c9ebc4d9311e97d) — `PORTING_STATUS.md:2030`
- [PR #225 — Suppression ABI Render_setGrayPalettes : PASS matériel CYD (21 octobre 2026)](#record-92e0643e7ec30eaa) — `PORTING_STATUS.md:2064`
- [PR #225 — Retrait Render_loadPalettes ABI : PASS matériel BOOT → START → EXIT (21 octobre 2026)](#record-05dd49a74b2a0806) — `PORTING_STATUS.md:2081`
- [PR #225 — Render_freeRuntime 1→0 : PASS matériel CYD avec deux EXIT (21 octobre 2026)](#record-3ba1bd75402b4513) — `PORTING_STATUS.md:2098`
- [PR #224 — Render_startup privé + correctif HUD sur premier LOAD après EXIT : PASS CYD ciblé (20 octobre 2026)](#record-53ea66821b5b0660) — `PORTING_STATUS.md:2154`
- [PR #223 — retrait de Render_setup : PASS matériel CYD ciblé (20 octobre 2026)](#record-b58959fb89648cbe) — `PORTING_STATUS.md:2172`
- [PR #223 — retrait du constructeur Render_init : PASS CYD (20 octobre 2026)](#record-1b1987770204567f) — `PORTING_STATUS.md:2190`
- [Renderer mural compact : frontiere 2048 resolue inline — CI + PASS materiel cible (15 octobre 2026)](#record-1fa370afd558510e) — `PORTING_STATUS.md:3055`
- [Consolidation : retrait de Render.c généré — CI PASS (2026-10-14)](#record-9556fe4ed89ecbbb) — `PORTING_STATUS.md:3560`
- [Render solid background — REAL-CYD NON-REGRESSION PASS (2026-10-08)](#record-d877080b655d64ec) — `PORTING_STATUS.md:4062`
- [ShapeData Render_getSTexel helpers — pending CI/hardware (2026-10-08)](#record-e0789927e2a35ec3) — `PORTING_STATUS.md:4077`
- [Render_draw2DSprite ABI cut — CYD non-regression PASS (2026-10-08)](#record-119fe38ae967724e) — `PORTING_STATUS.md:4081`
- [Render Berserk ABI cut — CYD non-regression PASS (2026-10-08)](#record-c2933bc184d73129) — `PORTING_STATUS.md:4091`
- [Render Berserk desktop ABI retirement — pending CYD validation (2026-10-08)](#record-57d00c8436e50f8f) — `PORTING_STATUS.md:4095`
- [Render PR #205 — CYD PASS après correction des guards (2026-10-08)](#record-7cb664c4c823fba6) — `PORTING_STATUS.md:4099`
- [Render fade call witness — real-CYD death path (2026-10-08)](#record-66bdf07adceff927) — `PORTING_STATUS.md:4116`
- [Render fade — REAL-CYD death-sequence PASS (2026-10-08)](#record-caac9c09d03d0e7f) — `PORTING_STATUS.md:4122`
- [PR #247 — extraction de sinTable hors Render_t : PASS matériel (3 novembre 2026)](#record-a7949820cfdb67c2) — `PORTING_STATUS.md:4266`
- [ARCH-RC23 — transaction renderTurn directe, un dernier GNU wrapper (21 novembre 2026)](#record-ce7c9d02b38b2338) — `DOCUMENTATION.md:481`
- [ARCH-RC21 — lectures de sprites et admission BSP directes, 4 wrappers production](#record-1bf20f4564ae0c55) — `DOCUMENTATION.md:497`
- [Architecture R-A1 — original Render_SpanMode0 comparé au sampler natif : PASS CYD (15 novembre 2026)](#record-bc32d1114969c6de) — `DOCUMENTATION.md:805`
- [SDL-F9 — démarrage Render sans SDLVideo : PASS hardware (11 novembre 2026)](#record-226908d924e2c55f) — `DOCUMENTATION.md:1017`
- [Root-J2 — démarrage Render à token explicite : PASS CYD (11 novembre 2026)](#record-ffc1a5a54b76bf15) — `DOCUMENTATION.md:1041`
- [Root-H — retrait du back-pointer Render→DoomRPG : PASS matériel classic CYD (11 novembre 2026)](#record-cf75f83c0eaeae22) — `DOCUMENTATION.md:1097`
- [SDL-C1 — lecteur et pixels indexés natifs : PASS classic CYD (10 novembre 2026)](#record-b4f0c11259a6c18f) — `DOCUMENTATION.md:1139`
- [SDL-B3 — Retrait de SDL_RenderDrawRect et SDL_RenderSetIntegerScale inutilisés : PASS CYD (9 novembre 2026)](#record-08e73241b0bbe40b) — `DOCUMENTATION.md:1211`
- [PR #272 — `Render_t` plane-color arrays : retrait natif, PASS CYD (9 novembre 2026)](#record-9b0058d64df629c4) — `DOCUMENTATION.md:1243`
- [PR #268-C — Retrait du clip rect desktop dans le shell Render : PASS CYD (9 novembre 2026)](#record-8a34d0d605f9e107) — `DOCUMENTATION.md:1259`
- [PR #268-B — Demi-hauteur Render_t native dérivée, PASS matériel (8 novembre 2026)](#record-12fdd57f422eb846) — `DOCUMENTATION.md:1265`
- [PR #266-C — Retrait définitif du miroir Render_t::numLines ESP32 : PASS matériel (8 novembre 2026)](#record-5df3237ffd2ab00c) — `DOCUMENTATION.md:1277`
- [PR #266-B — Render_t n'héberge plus les compteurs de parcours BSP (PASS CYD, 8 novembre 2026)](#record-28698c50df635982) — `DOCUMENTATION.md:1283`
- [PR #260 — frontière de présentation HUB et retrait du Render desktop : PASS CYD (8 novembre 2026)](#record-d9ad163744a0969a) — `DOCUMENTATION.md:1299`
- [PR #260-B — retrait des compteurs de raster desktop, validé sur CYD (8 novembre 2026)](#record-f237fbcf3bccfd19) — `DOCUMENTATION.md:1330`
- [PR #260 — géométrie viewport : origine possédée par ESP32 (8 novembre 2026)](#record-ccd3d0ddc394542a) — `DOCUMENTATION.md:1336`
- [246 — C PASS hardware ; trois retraits Render prêts au merge (3 novembre 2026)](#record-f4400570e4cc6782) — `DOCUMENTATION.md:1428`
- [246C — nouveaux résidus Render desktop retirés, en attente du CYD (2 novembre 2026)](#record-4a723d2741a16a0a) — `DOCUMENTATION.md:1433`
- [PR #245B — trois slots Render desktop supplémentaires retirés, PASS vrai CYD (2 novembre 2026)](#record-7044e0937ea4487b) — `DOCUMENTATION.md:1459`
- [PR #245 — six pointeurs de monde Render retirés, PASS réel classic CYD (2 novembre 2026)](#record-0ac87145b4be0f1f) — `DOCUMENTATION.md:1469`
- [PR #238, jalon B — cinq champs opaques Render desktop retirés, PASS CYD (29 octobre 2026)](#record-4711f9f891de66a0) — `DOCUMENTATION.md:1529`
- [PR #238 — timers raster desktop retirés du Render_t CYD, PASS matériel (28 octobre 2026)](#record-7a21f25f999be08f) — `DOCUMENTATION.md:1543`
- [PR #237 — retrait des dix compteurs mémoire desktop du shell Render, PASS CYD (28 octobre 2026)](#record-08e0f8f17385bb24) — `DOCUMENTATION.md:1559`
- [PR #231 — BSP culling natif — PASS CYD 2026-10-26 (code efad8a2ffe018bb8319298e29b20065845c5360e)](#record-5edc8fa45b22c39c) — `DOCUMENTATION.md:1644`
- [PR #231 — clipping natif sans dernière ABI Render : PASS CYD (25 octobre 2026)](#record-2d29cf421da4cc7f) — `DOCUMENTATION.md:1650`
- [PR #230 — pixel ownership des dégâts FRONT/RIGHT, PASS CYD ciblé (25 octobre 2026)](#record-61d96eea6fdaa553) — `DOCUMENTATION.md:1674`
- [PR #229 / Jalon H — transformation caméra 2D sans Render_t : PASS CYD (24 octobre 2026)](#record-8d24de70e2383267) — `DOCUMENTATION.md:1708`
- [PR #228 / Milestone F — colonne d'occlusion native indépendante de Render_t : PASS CYD ciblé (24 octobre 2026)](#record-ee9a9d3d4d34d52f) — `DOCUMENTATION.md:1730`
- [PR #227 / Milestone E — ABI Render span-mode desktop-only : PASS classic CYD (24 octobre 2026)](#record-dca5981110454c9f) — `DOCUMENTATION.md:1744`
- [PR #227 / Milestone D — Solid BG Render inutilisée retirée : PASS CYD (23 octobre 2026)](#record-f75bd43e50944f7a) — `DOCUMENTATION.md:1758`
- [PR #226 / Milestone C — Derniers rejets raster Render retirés, PASS CYD (23 octobre 2026)](#record-e716ee20a6cce5c5) — `DOCUMENTATION.md:1772`
- [PR #226 — Entrées Render planes *_Test retirées : contrat et PASS CYD (22 octobre 2026)](#record-2f0c35bcde36c3b1) — `DOCUMENTATION.md:1798`
- [PR #225 — Render_setGrayPalettes retiré : PASS CYD ciblé (21 octobre 2026)](#record-cf6d79e09f70c20c) — `DOCUMENTATION.md:1822`
- [PR #225 — Palette Render native privée : PASS CYD (21 octobre 2026)](#record-4d4dba818ccfd722) — `DOCUMENTATION.md:1834`
- [PR #225 — Render_freeRuntime retiré, cleanup natif à deux appelants : PASS CYD (21 octobre 2026)](#record-e07b60642150153a) — `DOCUMENTATION.md:1844`
- [PR #224 — Render_startup 1→0 + premier LOAD après EXIT : PASS matériel ciblé (20 octobre 2026)](#record-04f8efcbc41bf038) — `DOCUMENTATION.md:1878`
- [PR #223 — Render_setup 1→0 : PASS CYD / observation réactivité (20 octobre 2026)](#record-067b312ac70695be) — `DOCUMENTATION.md:1890`
- [PR #223 — constructeur Render_init 1→0 : PASS matériel (20 octobre 2026)](#record-96251af697559f1b) — `DOCUMENTATION.md:1902`
- [Sprite mural en angle : règles du renderer legacy rétablies (15 octobre 2026)](#record-e84b0aa5bbcef5cc) — `DOCUMENTATION.md:2508`
- [Renderer natif : frontiere murale sans retry — hardware PASS (15 octobre 2026)](#record-dd8b3cce8240765e) — `DOCUMENTATION.md:2552`
- [247 PASS matériel — trigonométrie native hors Render_t (3 novembre 2026)](#record-a4effb9f9f2eb8a8) — `DOCUMENTATION.md:3199`

---

<a id="record-5dbfe3e60240f0ca"></a>

**Retained source:** `ESP32/MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md:1`

# ARCH-RC21 — abandon conjoint des wrappers sprite projeté et admission BSP

**Base GitHub exacte après fusion PR #403 :** `88c1e58d85001f6cbb26a7b7bee5fea43a37e7cf`. **Branche :** `agent/esp32-arch-rc21-sprite-visibility-reads`. **Statut : PASS matériel borné vrai classic CYD + double CI code SUCCESS. Fusion autorisée par le testeur le 21 novembre 2026.**

## Architecture et portée

Suppression groupée des deux GNU `--wrap` suivants : `EspMapRuntime_getMapSprite` et `EspNativeBspVisibility_mapSpriteVisible`. **Production 6→4 ; bringup 9→7**, les trois interpositions de diagnostic inchangées. Les quatre wrappers production restants couvrent `EspNativeGameplayFrame_renderTurn`, `EspNativeGameplayHud_view`, `EspPlayerView_commitPreparedMove`, `Esp32PlatformVideo_present`. Aucun changement au format BSP, V11, audio ou framebuffer.

La paire retirée forme une frontière d'appel cohérente :

1. `esp_map_access.c:EspMapRuntime_getMapSpriteBase` décode les **5 octets immuables** depuis l'arena, sans allocation ni overlays. C'est l'ancienne implémentation réelle.
2. `esp_native_gameplay_sprite_overlay.c:EspMapRuntime_getMapSprite` est la **façade publique directe** ; elle conserve **exactement** la transformation crate, le bit consumed, la topologie projetée et le positionnement du monstre vivant/déplacé/cadavre, puis les bits animation FIXED et sort bias pain/death/corpse. Le cas **monsterPosition.tile == topology.tile** est préservé même si le cadavre n'est plus LINKED. Erreur d'accès raw et erreur crate restent fail closed.
3. `esp_native_bsp_visibility.c:EspNativeBspVisibility_mapSpriteVisibleReadOnly` demeure l'admission pure et le cache 2 KiB des sprites immobiles, avec recalcul de feuille pour monstre dont la position publiée a bougé (bug Pinkie corrigé précédemment).
4. `esp_native_bsp_visibility.c:EspNativeBspVisibility_mapSpriteVisibleBase` est la feuille pure explicitement appelée par la nouvelle **façade publique** `esp_native_gameplay_monster_active_sequence.c:EspNativeBspVisibility_mapSpriteVisible`. Après admission uniquement, elle lit la topologie canonique **et le sprite raw Base**, refuse NOT-READY, indices invalides, non-enemy, unlink/dead, ou bit NO_ACTIVATE ; ensuite seulement `EspNativeGameplayMonsterActivation_observeVisible`. La **vue de preview** appelle `ReadOnly` et ne déclenche jamais d'activation.

Le point de couplage ancien était `__real_EspMapRuntime_getMapSprite` dans la fonction de visibilité, utilisé pour ne jamais voir le sprite projeté et ne pas réentrer via les overlays. RC21 remplace strictement ce bypass par `EspMapRuntime_getMapSpriteBase`. Les deux symboles publics restent inchangés pour leurs appelants.

## Protections logicielles

- `ESP32/test/native_sprite_visibility_reads_boundary_host.py` : compilation de **6 vrais corps C**, 14 mutations adversariales (getters raw, crate, consumed, move index/tile, pain/corpse sort, admission pure, activation), oracle des sorties et side effects ; inclut la vraie fonction utilitaire `readLe16` (aucun re-code de ce décodage) ; aucune création monde ni allocation.
- Inventaire `ESP32/test/native_wrap_linkage_inventory_host.py` : symbole GNU retiré à la fois de `platformio.ini` et des quatre vrais ELF, 4+3 attendus. Les oracles RC7 visibilité Pinkie, RC20 topologie et RC19 vues dynamiques restent exécutés dans le CI.
- **Deux workflows SUCCESS sur HEAD final** et quatre compilations `esp-cyd-inverted`, `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace` exigés avant essai.

## Protocole de test — vrai classic CYD sans PSRAM

Sur l'environnement normal `esp32-cyd` : BOOT → NEW GAME/INTRO → Entrance, vérifier sprites projetés après caisse détruite et pickups, ouverture/fermeture de porte, apparition et cri d'un zombie puis attaques (pistolet ou shotgun sont tous deux legacy), mort/cadavre, déplacement d'un monstre près d'une porte (Pinkie si disponible), rotation et strafes, HUD, HUB EXIT ; LOAD V11 slot04 et reproduire un combat puis EXIT. Une seconde passe avec `esp-cyd-inverted` est optionnelle, **non requise** pour la RAM normale.

Logs attendus : `MONSTERACTIVESEQ COMPLETE` / activation cohérente, `DOORANIM COMPLETE` et HOLD/RELEASE, pas de `VIEWANIM FALLBACK` ou `DOORANIM FAILED`, `HEADROOM_OK`, `shapeData=0x0 mediaTexels=0x0`, `RESIDENTRESET empty=1`, `SYSEXIT MENU-READY`, audits AudioIntent zéro overflow/drop et aucune panic/WDT. Les cas injection de faute et mutations host ne seront jamais présentés comme observés sur le CYD.

## Validation matérielle réelle — 21 novembre 2026

**Source :** `platformio-device-monitor-261121-100048.log` ; **2 180 lignes, 287 798 octets, SHA256 `6be1918aee22418e1f101b84bca0707efe49fee88c9b8a9d56bf0973a3cf945d`**. Cible observée : `ESP32-D0WD-V3`, 240 MHz, flash 4 Mo, PSRAM 0 ; framebuffer 160×120 RGB565 x2 sur ILI9341. La trace ne contient ni SHA de firmware ni nom d'environnement PlatformIO ; l'attribution à RC21 est établie **par contexte d'essai fourni**, pas par preuve binaire dans le Serial.

**Parcours réellement couvert :** menu Options/Video/Theme/Back → NEW GAME, ST_INTRO, Entrance (`/intro.bsp`) → caisses, pickups, dialogues, porte 275 animée (ouverture et fermeture différée), HUD/System EXIT sans sauvegarde → LOAD V11 `slot04` (5 604 B) avec restauration spatiale exacte `V9-SPATIAL-STAGE exact=yes` (monstres 30, topology 43, position et activation) → reprise Entrance → activation BSP du sprite ennemi 322 (`MONSTERACT ACTIVE`) → 3 commits de combat (HP 11→7→3→0), 2 ripostes complètes avec animation, `death4→corpse2` et `MONSTERDROP COMMIT` (slot 2) → retour propre au menu.

**Compteurs stricts de la capture :** 56 `VIEWANIM END` ; 6 `DOORANIM COMPLETE`, 3 `HOLD`, 3 `RELEASE` et 3 `POST-MONSTER-COMPLETE` ; 3 `DIALOG CLOSE` ; 33 `MONSTERACTIVESEQ COMPLETE` ; 3 `MONSTERCOMBAT COMMIT` (un décès), 2 `MONSTERRETAL COMMIT`, 1 `MONSTERDROP COMMIT` ; 2 `RESIDENTRESET empty=1` suivis de 2 `SYSEXIT MENU-READY`. Pas de `VIEWANIM FALLBACK` ni `DOORANIM FAILED`, crash, panic ou WDT dans la trace.

**Mémoire et audio :** 2 `RAMBUDGET RESERVE advisory=HEADROOM_OK` ; `margin8=17092` puis `16276` octets, `largest8Target=16384` satisfait ; `shapeData=0x0 mediaTexels=0x0` dans les frontières de startup, jeu, retour menu. Cinq `AUDIOINTENT AUDIT` : `queueOverflow=consumerCursorGap=audibleSfxDropped=pending=0`. Sur les flux et finales, `underruns=underflows=recoveries=recoveryStarts=maxSilentFrames=gapsOver500Ms=0`. **Une mesure cumulée `gapsOver90us=1`** sur le premier flux Entrance (sans underrun) ; la seconde session reste à 0.

**Portée et non-preuves :** l'activation par visibilité est observée pour l'ennemi 322, mais la trace ne montre **aucun `MONSTERMOVE COMMIT` / `MONSTERPOS COMMIT`** ; pas de test réel du Pinkie traversant une porte, ni de preuve visuelle image-par-image du corps/cadavre déplacé. Le cache de feuille BSP du monstre déplacé est protégé par l'oracle RC7, les accès raw/projection et leurs 14 mutants par RC21. Pas de campagne exhaustive, d'injection d'échec ou de contrôle SHA firmware dans Serial. Le résultat matériel est donc un **PASS borné sans anomalie RC21 bloquante démontrée**, et non une preuve de toutes les branches.

**CI code final avant hardware :** commit `d7ff4ce874f5bd00407f97695f651d19215d37be`, [push #44639511612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639511612) et [PR #44639515680](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639515680), tous deux **SUCCESS**, quatre ELF Xtensa, 4+3 wrappers, six corps C réels + 14 mutants et oracles SDL historiques. **Tous les changements après la capture matérielle doivent rester docs-only ; revérifier double CI sur HEAD final avant fusion.**

**Décision :** fusion autorisée par l'utilisateur le 21 novembre 2026, sous réserve de la vérification finale des deux CI documentaires et de la base actuelle de `main`.



---

<a id="record-52832ce8e288c597"></a>

**Retained source:** `ESP32/MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md:1`

# ARCH-RC23 — façade native renderTurn, dernier wrapper cardinal éliminé — PASS CYD borné

Date : 21 novembre 2026. PR [#410](https://github.com/Kharn27/DoomRPG-RE/pull/410). Base initiale : `main 6dc19d1c25f660cbacbd17046b196c2c9a2ff2b2`. HEAD code validé en double CI : `6c81d2b04033be3be35950f25373f20a74f5bcf6`.

## Frontière architecturale

L'ancienne interception GNU `--wrap=EspNativeGameplayFrame_renderTurn` a été retirée. L'ancien corps de rendu direct est la feuille explicite `EspNativeGameplayFrame_renderTurnBase`, appelée par le rendu scoped dynamique ; `EspNativeGameplayFrame_renderTurn` devient la façade publique de transaction (HOLD/RELEASE, portes, MOVE/ENTER, SFX et annulations). Aucun ajout de grosse allocation, de lecture ZIP, de chemin `shapeData` ni `mediaTexels`. **2→1 wrapper de production** : `Esp32PlatformVideo_present` reste à traiter en RC24 ; bringup = 4 (1 production + 3 diagnostics).

Oracle `native_frame_turn_boundary_host.py` : véritables corps C compilés, **20 mutants adversariaux rejetés**. Inventaire `native_wrap_linkage_inventory_host.py` : 4 vrais ELF, cardinal direct et symboles GNU résiduels attendus. Rétrocompatibilité SDL-F27/SDL-F28 assurée par transformation strictement inverse des seuls symboles d'entrée, empreintes historiques conservées.

Double CI code sur HEAD : [push SUCCESS #44899400332](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899400332) et [PR SUCCESS #44899406314](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899406314), incluant les profils PlatformIO normal/inverted/bringup/trace. Ces CI précèdent la documentation matérielle ci-dessous.

## Preuve hardware réelle bornée

`platformio-device-monitor-261121-122913.log` : **3296 lignes**, **428638 octets**, SHA256 `cd81e3d52d59e1bfdecd9824d1aabd6c14b263a707cbb78fe431975a23eea672`. Classic CYD `ESP32-D0WD-V3`, **4 Mo flash, 0 PSRAM**, logique RGB565 160x120 et écran 320x240 x2. Attribution de la branche firmware **par contexte de test uniquement** (pas de SHA binaire ni env sérialisés dans Serial).

Scénario : Options/Sound/Video + Back → NEW GAME / INTRO / Entrance → gameplay réel avec **118 `VIEWANIM END`**, **19 `DOORANIM COMPLETE`**, **10 `DOORANIM HOLD`** (9 `RELEASE` explicites), **14 `PLAYERRES COMMIT`**, **7 `DIALOG CLOSE`**, **4 `MONSTERCOMBAT COMMIT`**, **6 `MONSTERRETAL COMMIT`**, **5 `MONSTER3GOAL COMMIT`** → HUB/System EXIT → LOAD V11 slot04, 5604 octets, reprise → second EXIT. Pas de panic, Guru Meditation ni WDT dans ce log.

Deux `[RAMBUDGET] RESERVE ... HEADROOM_OK` avec `margin8=17736` et `16476`. Deux `[RESIDENTRESET] ... empty=1`, deux `[SYSEXIT] MENU-READY`. `shapeData=0x0 mediaTexels=0x0`. Les cinq `[AUDIOINTENT] AUDIT` indiquent zéro overflow, gap de curseur et SFX audible perdu ; cinq `[ENTRANCEMUSIC] FINAL` montrent `underruns=0 recoveries=0`. Une `gapsOver90us=1` apparaît lors de la dernière musique : préservée comme observation, **sans underrun**.

Limites : ce n'est pas une certification exhaustive de la campagne ni une preuve de chaque fault path ; pas de nouveau SAVE complet, d'épreuve hardware inverted, d'identité binaire cryptographique ni d'injection de panne. L'issue [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) reste distincte.

## Discipline de fusion

Après ce PASS, **commits documents uniquement** ; revérifier la double CI du HEAD final puis fusionner sur le `main` courant uniquement si GitHub juge la PR fusionnable. RC24 traitera séparément le dernier wrapper `Esp32PlatformVideo_present` et les transactions écran/menu/transition.



---

<a id="record-1e9e58994253897f"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_DMA_P1_PENDING_CYD.md:1`

# PERF-LCD-DMA P1 — synchronous wire-order baseline and DMA admission (pending CYD/CI)

Base main b23a8ae86968bd4f4ae17d8d6e81092b7ee1137d; branch agent/esp32-perf-lcd-dma; previous #488/#493 merged and issue #459 completed. New campaign separate from RES60 and audio/AI. Read PORTING_STATUS, DOCUMENTATION, P7g and P8a. No pre-existing DMA LCD issue found by open search. No merge authorization.

## Actual clock, baseline and source audit

Main normal/inverted inherit SPI_FREQUENCY=55000000, USE_HSPI_PORT, pins MOSI13 SCLK14 CS15 DC2, ILI9341_2 RGB565 320x240. Platform espressif32@6.12.0 Arduino 2.x; Arduino-ESP32 2.0.17 esp32-hal-spi.c spiFrequencyToClockDiv chooses realizable <= requested; 80MHz APB /2=40MHz expected, 55MHz not physically demonstrated. The 153600-byte ideal clock-only lower bound is 30.72ms at 40MHz, NOT 22.34ms. P7b 73 gameplay samples: 36.661ms average total, 35.961ms push, 0.498ms expansion, 98.09% push; unpaired, not isolated wire or CPU times. P1 reads actual SPI2 clock register inside LCD transaction, logs raw APB and decoded divider, not a scope measurement. No clock/pin changes.

Audited TFT_eSPI 2.5.43 source commit cbf06d7a214938d884b21d5aeb465241c25ce774, also current 2.5.44 upstream. Repo dependency ^2.5.43 is not a fixed resolved version; log TFT_ESPI_VERSION from actual firmware. On classic ESP32 16-bit SPI, pushPixels(swap=true) routes through pushSwapBytePixels (DAT8TO32 byte packing and 64B FIFO); swap=false accepts aligned packed raw data, uses direct 32-bit loads, waits SPI_USR to clear on return. Both paths use same FIFO chunks; halving API submissions does NOT halve hardware transactions. Endianness: native little-endian RGB565 e.g. F800 -> raw memory F8 00, two horizontally repeated pixels and two rows. Current renderer keeps swap=true outside this transaction.

DMA audit: TFT_eSPI initDMA(false) uses spi_bus_initialize with max_transfer_sz TFT_WIDTH*TFT_HEIGHT*2+8, then spi_bus_add_device and ESP_ERROR_CHECK (can abort/reset instead of gracefully falling back); queue size 1; pushPixelsDMA waits previous descriptor, mutates input in-place if swap=true, asserts queue result, dmaWait waits completion; endWrite DMA_BUSY_CHECK. Do NOT invoke this init in production without bounded/error-checked admission. IDF DMA config, SPI2 ownership with Arduino/TFT register path, descriptor overhead and cleanup/recovery must be designed separately; SD uses SPI global (VSPI), soft XPT2046 separate owner, verify actual pin/bus and DMA channel conflicts. Raw-pair prepares exactly the same wire order as planned future DMA; test whether synchronous fast path already captures available margin before adding driver overhead. No DMA enabled, no new task, no changed clock, no concurrent SPI access, no renderer/AI change.

## P1 candidate

Flag DOOMRPG_PERF_LCD_P1=1 in normal/inverted inherited profiles, flag=0 retains legacy. Only full classic framebuffer path after UAC override is selected. Region/turn lamp/UAC/direct menu/rotation unchanged. New helper uses 1280B aligned transient stack for 2 rows (baseline 640B), no persistent buffer or heap request, no writes to framebuffer. Exact original baseline code remains, now in noinline lambda when P1 enabled; P7 instrumentation unchanged. Raw pair uses 120 pushPixels calls vs 240, with temporary swap=false, restore true before endWrite, synchronous drain before return. Unexpected initial swap=false or null input rejects before touching LCD, caller uses existing baseline. No physical readback claim.

First two full non-world presents before worldSeen: same framebuffer twice, opposite order legacy/raw-pair then raw-pair/legacy. Extra two boot transfers only, identical pixels; no gameplay duplicates. Normal path uses raw-pair except first/every 16th eligible world present alternates baseline and candidate, cap48 reports, no extra present. Reports after endWrite, no Serial inside row loop. Pair timing same pixels, sample world timings different scenes (do not claim paired gameplay speedup). Logs [LCDP1] mode requested pairId sample world requestedHz apbHz clockReg actualHz us pushes bytes swap heap8 largest8 stackFreeB driver. Clock register read in transaction after setAddrWindow; sampled only. Stack witness is high-water mark, not current stack use. Need actual target stack headroom. Host test uses actual template, exhaustive colors, 153600 emitted wire bytes with independent pixel mapping, guards, exact calls/ordering, clock decoder, no FB mutation; mock not proof of panel or hardware register correctness.

## Test gate

Wait for CI. Normal esp-cyd-inverted or esp32-cyd. Keep same slot05 and PAK. Boot full legal screens, load Sector1, rotate/move/combat in quiet/dense/fire rooms for ~90s, open automap/inventory, return menu and reload Junction if convenient. Visually check both alternating legacy and raw-pair frames, no wrong color, duplicated/missing rows, flicker, corruption; partial HUD, turn lamp, menu/UAC, loading bar unchanged. Collect full Serial including boot. Expect 2 pairs (if at least 2 full nonworld frames), 120/240 pushes, 153600B, swap=1, actualHz expected40MHz, normal gameplay 48 bounded samples if sufficient frames, no repeat gameplay; verify stable audio IRQ0 gameplay / IRQ1 menu, ring, stack/heap guards, NULL, MAPFLASH, ordered turns and clean exit. Compare same-frame boot pair results, world sample distributions, not unpaired FPS claim. No new firmware build or hardware result claimed. If raw-pair gain negligible, retire or simplify; only after clock and stack/heap witness design bounded DMA initialization with explicit recovery and test on same branch. Do not weaken existing CI historical tests.


## CYD 2026-12-01 — measurement PASS, synchronous raw-pair REJECTED

Contextual firmware 5e6b31966db69897226aab4efea55cfe34a4d91b, alternate-panel inversion off. Capture platformio-device-monitor-261201-114345.log, 576443 bytes, 4273 decoded splitlines, SHA256 7f03b417d301014029451730dc914674d7ef4f15a433637f6919c0d25ed9583a. CI push 46620386336 and PR 46620396348 both SUCCESS (new real helper host test and complete CI). Power-on boot, legal A/B, new game intro 2208 frames, Entrance fresh, Sector1 V11 slot05 load, Entrance load, M_INTER, Junction, menu. 52/52 LCDP1 (4 boot, 48 gameplay, 24 each). All requested=55000000 APB=80000000 reg=00001001 decoded=40000000, TFT_eSPI 2.5.43, swap=1 after completion, correct API counts 240/120 and bytes=153600 as instrumented. Register-derived frequency, not scope waveform. No physical panel readback or explicit visual confirmation.

| Cohort | n | min us | mean us | median us | p95 nearest-rank us | max us |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| legacy gameplay | 24 | 34460 | 34545.04 | 34561 | 34582 | 34595 |
| raw-pair gameplay | 24 | 34584 | 34714 | 34742.5 | 34776 | 34782 |

Boot pair1 34545 legacy /34368 raw (-177us); pair2 34332 legacy /34437 raw (+105us), average raw advantage 36us across only two pairs. Gameplay raw median +181.5us (+0.525%), unpaired alternating frames, no speedup; observed raw-pair minimum exceeds legacy median. Original 34.561ms vs ideal 30.72ms: 88.89% of clock-only ceiling, only 3.841ms theoretical wall-time headroom (11.11% of baseline) before command/driver overhead. API calls halved but actual FIFO chunks not halved. Reject synchronous raw-pair and added stack cost. Do not equate time spent polling with useful recoverable CPU; actual DMA untested.

Heap8 boot202920, Sector1 post-install50836 largest8 observed36852 or later varied; no new persistent line allocation. Min LCDP1 heap8=49292, min sampled task stack HWM1532B (not instantaneous free stack), later main-task HWM1516B at IRQ1 handoff. No new task, six tasks, IPC0 HWM404B. Four completed gameplay IRQ0 lifetimes (328465+2691424+42739+268548=3331176 frames), 63 SFX played across gameplay tracks (5+57+1+0), all completed track FINALs zero underrun/recovery/gapsOver90us; max publish gap479ms in gameplay. 48/48 RA2B flash sdRangeUs=0, five MAPFLASH REUSE HIT, four ENGINESESSION READY NULL shapeData/mediaTexels, 98 BEGIN/73 nonempty COMPLETE witnesses (do not assume every empty or interrupted turn emits COMPLETE), clean SYSEXIT menu-ready resident empty saveWrite=no checkpoint unchanged; only initial reset, no Guru Meditation/Brownout observed. Menu/intro/intermission IRQ1, current menu audio still active at log end. No paired CPU-use, battery, FPS, fault injection, or physical readback claims.

Decision: retire P1 runtime/config/helper/test/CI modifications, preserve candidate and validated host oracle in Git history plus this report. Update branch to actual main fbd3fdd6ff22617cee10e927ca1fe585319ca0df, which contains separate audio/combat merges, preserve their exact blobs and CI. Final comparison for this intermediate retirement is report-only, no need to reflash for P1 documentation. P2 should test a genuinely bounded DMA design with checked IDF initialization/rollback and exclusive LCD ownership, measuring CPU availability separately from elapsed frame time. No unbounded TFT initDMA, no extra task, no framebuffer duplication, do not reduce audio guards. If only polling is replaced by waiting with no useful overlap or memory cost is unjustified, abandon. No merge authorization.



---

<a id="record-ae2a03c44fae4da8"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_DMA_P2_PENDING_CYD.md:1`

# PERF-LCD-DMA P2 — real SPI2 DMA boot lease (CI/CYD pending)

Parent P1 retirement 2473b9aafc7d14105260a63d4bfb4f49a9ba8aef, current verified main fbd3fdd6ff22617cee10e927ca1fe585319ca0df, same PR #494, same branch. P1 measured 40MHz, no synchronous raw-pair gain. No merge authorization. P2 is an actual DMA peripheral experiment but deliberately not a gameplay activation: first legal screen, no audio, no PAK or SD drawing in flight, stable existing 160x120 framebuffer. Nothing persists into gameplay except code and any SDK allocation residue (measure, do not assume zero). No new task, no framebuffer duplication, no altered audio admission.

## Driver and ownership audit

TFT_eSPI 2.5.43 commit cbf06d7a214938d884b21d5aeb465241c25ce774: initDMA has screen-size max transfer and ESP_ERROR_CHECK, pushPixelsDMA mutates swapped source and uses one static transaction; no safe admission. Arduino-ESP32 2.0.17 SPI.cpp SPIClass::end detaches pins and calls spiStopBus (clears APB callback and register state, retains existing HAL mutex), begin reattaches and restarts. TFT startWrite/endWrite balance lock/CS; setWindow clears address cache. ILI9341_2 classic write-only, landscape rotation1 or3, no CGRAM offset, 13/14/15/2 MOSI/CLK/CS/DC; SD global VSPI, soft touch separate, no calls during lease. ESP-IDF v4.4.7 spi_common.c and spi_master.c audit: max_transfer_sz drives TX/RX descriptor counts; queue size1; queue_trans/get_trans_result ownership, timeout does NOT cancel; bus_remove_device only after completion, then bus_free. Context7 v4.4 confirms internal DMA memory, aligned length, queue/reap. P2 does not mix Arduino register access with IDF transactions; explicitly end Arduino SPIClass before init, init SPI2_HOST with SPI_DMA_CH_AUTO, max_transfer_sz2560, half duplex no dummy 40MHz, one manual-CS device; IDF sends CASET/PASET/RAMWR then pixels. Manual CS low throughout each full frame; DC changes only after command completion. No TFT command while lease active. No reinitialization of panel, gamma, orientation or swap. On safe failure restore and repaint; unexpected ownership ambiguity is deliberate serial FATAL + halt (no restart loop, no buffer free, no other LCD owner). This does not claim SDK internals cannot assert in exceptional situations; no fault injection on hardware. IDF init INVALID_STATE treated as ambiguous ownership, not fallback. Queue errors NO_MEM/INVALID_ARG/TIMEOUT checked; get-result timeout retries 250ms after 100ms and only returns after correct descriptor completion. No raw GPIO routing outside the known pins. Driver release, Arduino begin, clock divider read and original framebuffer FNV checked before normal boot continues.

## Candidate

P2 explicit hook after successful first boot legal draw/present, before touch arm and initializeMainMenu. If missing legal, no probe. Three legacy synchronous baseline renders same pixels; one temporary 2560B internal DMA allocation, max transfer2560 (not 153600), queue depth1, 8KiB observed transient heap-delta gate, free8>=64KiB and largest8>=32KiB at preflight and after init. No lowering audio guard. Two modes each three same-frame samples alternating order: dma-batch2 60 submissions of 2560B, one buffer drained before rewrite; dma-pipe1 120 submissions of1280B using alternate halves, prepare next before draining previous, one outstanding descriptor only. Both same 153600 wire bytes, exact 2x nearest, RGB565 high-byte first. FNV of original 38400B before/after, no physical readback. Last DMA frame visible until next ordinary legal; successful release does not overwrite it. Boot overhead ~9 extra full-frame writes plus init/free; no gameplay replays. Original PlatformVideo_present loop unchanged. Flag0 removes experiment.

[LCDP2] BASE (3), LEASE, FRAME (6 expected; 3 each), RELEASE. Record actual SPI2 clock after window commands, require40MHz for comparison; baseline/scope register read not waveform. Log window, prepare, queue, wait, outstandingPrep, blocked count (poll missed result -> blocking API, not actual CPU idle duration), late, bytes/completed, total, heap/dma/stack. Outstanding preparation is not proof of actual wire overlap. Compare repeated same-frame elapsed and time spent in wait, not FPS or recovered CPU claim. Admission decision later: boot DMA may be faster or slower; persistent gameplay cost must fit real margins, not boot free RAM. If driver memory > reserve, do not force permanent activation. Actual useful audio service overlap requires separate proof (no concurrent PAK/SD lease, no renderer mutation).

Host test actual pure run template, exhaustive RGB565, exact full wire stream both modes, snapshots of outstanding buffer, guards, exact counts, all queue failure and recovered drain failure positions. Mock transport, not proof of IDF behavior. CI step added without altering historical oracles. No local firmware build claim.

## CYD protocol

Normal esp-cyd-inverted or esp32-cyd. Power on, leave first legal visible until next; check first image colors, all rows and no flicker/corruption. Collect full Serial from reset. Expect 3 BASE same hash/hz, LEASE init=0 add=0 used8<=8192, six FRAME ok=1 hz=40000000 bytes=153600 matching submitted/completed (60 or120), late=0, RELEASE ok=1 frames=6 restoreHz=40000000 fbUnchanged=1 swap=1 owner=arduino repaint=0. Heap/dma deltas after release must be compared; no forced recovery fault injection. If FATAL stop and send log; power off and restore main if necessary. If SKIP or RELEASE ok=0 normal boot continues only after known ownership. Load Sector1 slot05 directly (not New Game needed), rotate/move/combat ~60s, automap/inventory, menu exit, optional Junction reload. No DMA in gameplay: regression of restored TFT/SD/audio/heap, six tasks, IRQ0 gameplay/IRQ1 menu, NULL, MAPFLASH, ordered turns. No save mutation necessary. No hardware PASS until real log and visual witness. 


## CYD 2026-12-01 — actual DMA and clean handback PASS (visual readback not claimed)

Candidate 67a2dea485a5db68fc33870adba56837e0182695; CI push 46635295099 and PR 46635303363 SUCCESS. Capture platformio-device-monitor-261201-131201.log, 262514 bytes, 1987 decoded splitlines, SHA256 4a2a9e9f4ad346d55acf75996df2ab3a47aa36c90fd4cd99f6fef4f42583050b. Actual classic CYD alternate-panel inversion off. All 3 BASE and 6 FRAME same hash56e29bd5, 40MHz reg00001001. Init/add=0, heap8/DMA105448->101960, 3488B delta incl2560B payload (928B difference), largest86004, init1214us. Batch2 times34672/34217/34224us median34224, legacy34323/34344/34331 median34331 (-107us, -0.31%); Pipeline1 35471/35430/35440 median35440 (+1109us, +3.23%). Batch2 wait31579/31555/31576us median31576; all 60 blocked calls per frame; Pipeline1 120 blocked, ~1.04ms preparation with descriptor outstanding (not actual CPU recovered). 540/540 submissions completed, 921600 pixel bytes total, zero late/errors, release3135us, restore40MHz, swap1, unchanged FNV, heap8/DMA105420 (-28B), largest unchanged86004. Batch2 preferred, pipeline1 rejected on elapsed time. No meaningful raw frame speedup proven. No scope/physical readback, user gave no explicit color observation.

Boot legals -> menu, Help pages and real preview, Sector1 slot05 -> combat/pickups -> clean menu exit. Post IRQ0 heap8=50528, largest38900, IPC0 HWM404B, six tasks, gameplay sampled ALIVE min50488 largest34804, global sampled min47812 in help. One gameplay lifetime 1473852 samples, 548032829 ISR body cycles, 25 SFX played zero rejected/dropped/overflow/cursor gaps, 5 explicit final intent discards; zero underruns/recoveries/gapsOver90us, max publish gap458ms, 22024Hz calibration. Menu IRQ1 before/after, final menu track still active. 39 BEGIN/39 COMPLETE, 56/56 continuation PLAN/COMMIT, 48/48 RA2B no SD range reads, MAPFLASH BOOT-HIT and REUSE no writes, READY NULL shapeData/mediaTexels, MENU-READY resident empty checkpoint unchanged. One initial reset only, no unexpected reboot. Not a DMA gameplay proof. P3 tests scoped actual world-frame DMA with one useful existing ADPCM block and total ownership handoff cost; no persistent DMA, no second task or framebuffer.



---

<a id="record-97292902bf92dbe6"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_DMA_P3_PENDING_CYD.md:1`

# PERF-LCD-DMA P3 — scoped gameplay DMA and one useful music block (pending CYD/CI)

Parent 67a2dea485a5db68fc33870adba56837e0182695; verified main fbd3fdd6ff22617cee10e927ca1fe585319ca0df; same branch/PR #494. P2 actual DMA/handback passed, 3488 B transient heap cost, 28B observed residual, Batch2 median34224us vs34331 legacy, pipeline slower. No sustained DMA or useful-work speedup demonstrated. P3 intentionally uses only Batch2 and restores original boot legal path. Actual main gameplay world full scanout after UAC override and before full-commit/lamp repaint: every fourth eligible frame, 24 samples max, alternating legacy/DMA requests; all other frames original. No duplicate frames except error repaint after known handback. No persistent driver/buffer, no second framebuffer/task, no map/AI/RNG/renderer changes. Sampled legacy uses same pixel loop and then same single music refill helper. P7 LCD timing retired in release; original path untouched for unsampled frames.

Ownership: existing TFT address-window call clears cached coordinates before Arduino.end; no extra pixels. P2 audited SPI2/IDF checked init, queue1 max2560, manual CS/DC, 40MHz, exact 60x2560B. All descriptors drained, then remove/free, Arduino begin/clock/pins restored before returning to lamp/HUD. If safe rejected, fallback original synchronous, never rerun audio work if attempted; if ambiguous completion/owner halt with FATAL. No shared TFT/IDF register writes during lease. Full-frame elapsed includes init, allocation, scan, release and one audio work call, excludes FNV and diagnostic logging; audio error close after restoration excluded and must invalidate performance comparison. Different gameplay frames, compare distributions not paired FPS.

Audio: new flag-only helper on existing producer main task, no extra SD handle, no SFX/ambient dispatch or gameplay RNG. Eligibility active WAV gameplay (not menu/intro/intermission/deferred/SFXONLY), sound enabled, resident verified map flash and existing musicSdSafe policy (may have logical PAK open with no SD source-probe), healthy ring >=8192 and <=14843 before sample. Recheck exact capacity <=14343 at actual call; single existing refill block (up to2041 frames) and normal accounting. SD global VSPI separate from LCD HSPI, no parallel task. DMA calls work after last descriptor accepted, before drain; only 512us wire time can theoretically overlap, actual work may take longer and completion may already happen. No claim measured overlap/CPU idle duration from outstandingWorkUs; compare audioResult=1 cohort and overall elapsed, include handback. No audio close/IPC until after drain and release. Ordinary existing audio pump remains unchanged. This may shift music publication earlier and therefore SFX timing; test real audio. If no useful net gain, no persistent DMA justified by this result alone.

Guard: preflight heap8>=50000 largest>=24576 stack HWM>=1536; live delta<=4096, heap8>=46592 (unchanged existing audio floor46080 +512), largest>=16384. Work rechecks live reserve. These are sampled guards, not a proof of lifetime minimum. Cumulative observed positive heap loss on DMA-request samples >512 disables subsequent DMA, recovered scan error, failed admitted init/budget or audio error also disables. No lowered audio reserve. P2 measured gameplay heap50528 before P3, tight margin; skip if guard fails. Log sample requested/mode/reject, FNV, clock/restoration, total/init/release/scan/window/prepare/queue/wait/outstandingWork/audio times, audioResult (-1 fail/0 no work/1 block read), qBefore/After, submitted/completed/bytes, heap/dma before/live/after, largest, HWM, cumulative lost, disabled, repaint, owner/swap. FNV is source unchanged only. Hardware FATAL is deliberate fail-stop. Host tests extend actual wire/pipeline oracle with final accepted descriptor callback, all queue-failure positions, final late drain with work, no descriptor reuse. CI pending, no local firmware compile claim.

CYD: normal esp-cyd-inverted or esp32-cyd, boot (no P2 test), load Sector1 slot05 directly, move/rotate/fire and let active enemies fight for 60-90s, open automap/inventory then return menu. Keep sound ON. Expect up to24 [LCDP3] FRAME, 12 requests each if enough eligible frames; successful DMA 60/60 bytes153600 clock40MHz, restore40MHz owner=arduino swap1 fbUnchanged1, no late. Need several audioResult1 both cohorts, q within bounds, no FATAL, no lost>512, no reserve violations, stable music and SFX and visual colors/rows/partial HUD. Some samples may reject by design; no forced admission. Collect full Serial. If insufficient samples or guards prevent DMA, do not claim throughput. If overhead outweighs overlap, retire this approach rather than add RAM or permanent unsafe hybrid owner. No merge authorization.


## CYD 2026-12-01 — measurement complete; per-frame lease rejected, all probes retired

Contextual candidate 2735b6dc490b01a1e409e0915cea4f8ed050d899 (no embedded Git SHA in Serial), CI push 46645130314 and PR 46645143858 SUCCESS. Capture platformio-device-monitor-261201-141847.log, 493329 bytes, 3515 decoded splitlines, SHA256 3343507ab8609097b906b85e7d0544248ebaa30eeeab45a45433fa8cde46d3f9. One power-on classic CYD alternate-panel inversion off, Junction slot01 then hub LOAD Sector1 slot05, clean EXIT, new game intro/Entrance then clean EXIT, last ALIVE310934ms. No Guru Meditation/Brownout/unexpected reset or LCDP3 FATAL.

24/24 consecutive samples, 12 legacy requests and 12 DMA requests. Actual legacy23, actual DMA1 (#2 Junction), preflight rejects11 (#4..24 even, Sector1). All fbUnchanged1 hz40000000 restoreHz40000000 owner=arduino swap1 bytes153600 as instrumented, no errors/late/repaint/lost/disabled; 23 real refill results1 and one legacy fallback result0 (#22, no audio work). No physical panel readback or explicit visual confirmation; hashes indicate unchanged framebuffer not physical pixel identity. HWM is historical task stack free-water mark, not current free bytes. Sector1 preflight heap50428..50508 and largest30708..34804 satisfy those preconditions but HWM1484B is below1536B; no DMA attempted on this map. Do not lower guard or inflate stack to force admission. Entrance occurred after global sample cap, no DMA tested there.

| Cohort | n | total min/median/max us | scan min/median/max us | audio min/median/max us |
|---|---:|---|---|---|
| requested legacy | 12 | 36720/36818/40475 | 34407/34509/34531 | 2223/2244/5969 |
| all actual legacy incl fallback | 23 | 34765/36961/40694 | 34407/34505/34541 | 10/2245/5969 |
| actual legacy with real refill | 22 | 36720/36987.5/40694 | 34407/34506/34541 | 2219/2245/5969 |
| actual DMA Junction | 1 | 43690/43690/43690 | 40300/40300/40300 | 6022/6022/6022 |

DMA sample2: 60/60 submitted/completed, 153600 bytes, blocked59, init/add/err0, window587us prepare1020 queue1395 wait31044 outstandingWork6104 audio6022, init2150 release891 (3041us combined), total43690us. q13103→15013 (2041 samples published, consumer advanced concurrently). Heap/DMA58524→55068→58524 (3456B transient delta), largest40948 unchanged, HWM2332B vs Junction prior sampled2924B. No observed residual on that one lease. One different Junction baseline sample1 total36857 scan34529 audio2256us; not paired, SD duration varies materially. No causal 18% slowdown claim; measured single result slower and architecture unfavorable. The last 2560-byte descriptor can overlap at most512us ideal wire time at 40MHz, not all 6104us outstanding work. Handoff alone3041us in this sample, no demonstrated benefit. Repeated handoff, stack and heap costs not justified. Persistent hybrid owner or deeper queue not tested; would require separate ownership proof and clear payoff, not implied by P3.

Diagnostic overhead is NOT included in totalUs (hash and Serial before/after). E.g. RA2B seq13 present85027us around sample12 total37024us; not isolated measurement, do not claim a normal-frame performance regression from that difference. No production permission to change audio pump timing. Retire it completely.

Regression witnesses: menu IRQ1, Junction IRQ0 161111 frames, Sector1 IRQ0 4962958, Entrance IRQ0 590655 (5714724 gameplay total, ~259s at22025Hz); six tasks, IPC0 HWM404B, all completed gameplay tracks zero underrun/recovery/gapsOver90us, max publish474ms, 69+5=74 SFX played zero rejected/dropped/overflow/cursor gaps, cumulative handoffDiscarded6 not audible drops. Global ALIVE min heap8=47784 largest8=30708, boot heap8=202568, Junction post IRQ58524/40948, Sector1 post50508/34804, Entrance post49752; sampled not lifetime minima. 65 BEGIN/52 COMPLETE (empty or interrupted sequences not assumed complete), 95/95 continuation PLAN/COMMIT, 2 retaliation commits, 48/48 RA2B sdRangeUs=0 (38 physical presentUs>1000; mixed maps and probe timing), MAPFLASH BOOT-HIT and three REUSE, all-map HIT zero erase/write, 3 session READY NULL shapeData/mediaTexels, two menu-ready resident empty/saveWrite=no/checkpoint unchanged. Inventory exercised; no automap open/close witness. Last menu still active. P4g last periodic first280/equal141, continuation56/equal16, P5c due106/mismatch53, strictConfirmed14, firstSkipped0: no new broad skip authority.

## Final disposition

Preserve P1/P2/P3 reports and tested commits in Git history, but restore exact current main 9f49f46378ffc0c9b4e347013c08c1a66bd3567e tree (including the newly merged END-MISSION-UI artwork, code, build flags, CI and tests), with only these three milestone reports plus PORTING_STATUS and DOCUMENTATION changed. Merge main INTO agent branch via second parent, not agent into main. No DMA runtime, no sample-time audio helper, no new static/heap/stack reservation. No hardware regression claim for new firmware; code identical to current main, whose independent changes have their own tests. Final integration CI pending, no local compilation, no merge authorization. P1 raw pair rejected, P2 real transport viability proven on boot, P3 one real gameplay lease and guard refusals; overall campaign stops without a production optimization. Follow-up proposed on separate branch after merge: LCD region transmission audit, explicit physical owner/invalidations for lamp, direct TFT/UAC, end mission, modal, rotation, load and partial HUD; bounded per-row fingerprint observation may quantify candidate bytes, never authorize omission; permanent optimization must be exact or ownership-proven. No extra framebuffer, no speculative worker, no change to 40MHz, no cross into RES60 or script/AI work. Stop if no useful safe bandwidth savings.



---

<a id="record-379818b922fd7dd9"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P1_PENDING_CYD.md:1`

# PERF-LCD-REGION P1 — observation only (CI/CYD pending)

Base main 36501ca1f103b6321869b2eae2bdb327bea6490a, DMA #494 merged, no DMA runtime. UAC #497 retained. Context7 TFT_eSPI synchronous startWrite/setAddrWindow/pushPixels/endWrite verified. 40 MHz register-derived from DMA P1-P3, 153600 B classic full scan, 30.72ms ideal, measured ~34.5ms. P5/P6 no new render skip authority. Separate branch, no RES60 change.

Observe only classic full presents admitted by existing turnLampWorld predicate (excludes active automap/dialog/hub/store/password/death/level-up/transition/save selectors; initial map paint may be outside cohort). Not every gameplay render or turn is a physical present. No changes to transport, facade, render, audio, RNG, clock or buffers. 120 word-FNV-like signatures (not byte FNV), 4 validity words, bounded cumulative counters; sizeof observer <=752 B, no heap/task. Hashes never authorize skipping pixels, no physical readback. A synchronous full transfer always follows observation; unknown rows charged as dirty. Three bands 0..19,20..99,100..119; row runs and merged adjacent band runs are alternative hypothetical window counts, before command overhead. Equal signatures may collide. Count busy vs non-busy using existing lamp busy predicate, not a causal action taxonomy. Unknown counts distinguish invalidated rows from known changed rows. No equality claim for unsampled modal frames.

All actual classic full transfers remain 153600 payload bytes, sampled full count only. Region payload width*height*8, lamp 288; counters include all such calls before cap, not UAC payload or other full transfers. Partial region invalidates touched rows, physical-only lamp invalidates six rows even for restoration (conservative), rotation/init/debug/UAC/end mission/nonworld classic invalidate all. UAC failure also invalidates before fallback. Bringup direct display in main.cpp occurs in diagnostic-only routes; not a normal-env ownership proof. P1 not a permanent physical-validity API. Direct calls outside platform_video still require exhaustive audit before P2. No skip from hash equality. Existing LCD transport and underlay unchanged.

1024 full world samples max per boot, cumulative reports first and every32 plus modal boundaries, max48 report pairs. Timing scanUs cumulative and scanMax, lcdUs synchronous loop, totalUs includes scan + LCD + lamp/debug before reporting, not Serial cost; external logs can affect frame times. stackHwm raw port value (ESP-IDF FreeRTOS reports bytes); sampled heap/largest not lifetime minima. Compare against DMA baseline only as unpaired measurements. Host real observer tests seed/equality/changes, bands, windows, invalidation, cap and source unchanged sample; CI new test only, historical gates unchanged. No local full build or CYD claim.

Test normal esp-cyd-inverted or esp32-cyd with sound ON existing PAK, boot to menu, load Sector1 slot05 directly, rotate and move, shoot/receive damage, stand in animated room, open inventory/automap then close, return menu and reload (optional Entrance slot06 -> UAC -> Junction if convenient). No save required. Observe normal visuals, turn lamp and audio. No synthetic gameplay inputs, no deterministic paired action replay; existing in-firmware observer runs automatically. Full serial from boot. Prefer one grouped run ~1-2 minutes; may hit cap in dense combat. Expect LCDREG1 frames paired/dirty/unknown, actualBytes=frames*153600; rowSaved and bandSaved estimates, scanUs/max, actual LCD time, invalidation and payload counts. Require NULL/MAPFLASH/IRQ0 gameplay IRQ1 menu/no audio regression/ordered turns and clean exit. If >20% theoretical mean savings and mean scan <1ms consider P2; exact ownership proof or exact comparison still required. No merge authorization for region campaign.

## CYD 2026-12-01 — observation PASS, P2 justified

Contextual candidate `39b08dbb68ab53f8400bb1a8088997ed55097769` (no Git SHA embedded in Serial), CI push 46661782280 / PR 46661795283 SUCCESS. Capture platformio-device-monitor-261201-153334.log, 322600 B, 2357 decoded splitlines, SHA256 e2899a0b29989a4d2b336e7400e0f5a8b2bbdc8e59b05b5234ccf4a0f3794334. Classic alternate-panel inversion off, NORMAL. Sector1 V11 slot05 -> rotate/move/combat/pickup/door/flash/weapon help/dialog, fire, automap twice, inventory/status/system, clean menu. Last ALIVE 152612ms, only power-on reset; no explicit visual parity claim.

Last cumulative LCDREG1 report 732 sampled world full presents, 547 all rows known, 275 busy. Actual sampled payload112435200 B, rowSaved84014080 (74.7222%, hypothetical 22954.7us/frame at40MHz), bandSaved45696000 (40.6421%, hypothetical12485.2us/frame). Busy rowSaved38178560/42240000 (90.3848%), nonbusy 65.2972%. Dirty rows top1792/14640, viewport19976/58560, bottom436/14640; unknown1180/400/100 included. Changed-or-unknown band frames231/586/32, bottom apparently unchanged700/732 (95.6284%). 1024 hypothetical row windows /675 merged band windows; not measured window costs. Actual scan539067us mean736.43 max830us; LCD25268848us mean34520.28; total25907920us mean35393.33. State636B; no additional heap allocations; sampled heap8 min50132 largest34804 stack HWM1724B. 216 physical lamp writes62208B, 7 loading regions129024B, display1/UAC4/modal43/end0/debug0 (last cumulative report, final menu writes after report not counted). Last report before exit, not an exhaustive total of all LCD traffic. No physical equality proof or realized savings.

Audio gameplay IRQ0 2715622 samples (~123s), 42 SFX zero rejected/dropped/overflow/cursor gaps, three explicit handoff discards, zero underrun/recovery/gapsOver90us; max publish523ms one gap>500ms (not zero-gap; historical ring743ms). IRQ1 menu before/after, six tasks, IPC0 HWM404B. 39 BEGIN/39 COMPLETE, 86 PLAN/86 COMMIT, 48 RA2B all flash; MAPFLASH BOOT-HIT/reuse no erase/write, one READY NULL, no save, clean exit. ALIVE min50132. No rotation change, end mission, fault injection, other maps, paired performance or full hardware pixel proof. 

Decision: observation gates >20% and mean <1ms met. First actual optimization targets bottom HUD only, where exact compact representation of rows can justify omission. Retire active P1 hashes when P2 runs; preserve evidence and host test. No world skip, no second framebuffer, no DMA, no RES60 change. P2 must prove exact retained RGB565 pixels and invalidate conservatively. No merge authorization.



---

<a id="record-2ed8264c6da810c2"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P2_PENDING_CYD.md:1`

# PERF-LCD-REGION P2 — exact retained bottom HUD rows (CI/CYD pending)

Parent P1 docs PASS 77cc7209516ba363ffbd8bb3a19ee8cc72babd8d; main 36501ca1f103b6321869b2eae2bdb327bea6490a; same PR #498. P1 last report 732, bottom apparently unchanged700, 74.72% hypothetical row savings/40.64% bands; no hash authority. P2 deliberately targets bottom20 rows only. Top100 always transmitted including exact lamp underlay. No new renderer skips. P1 runtime flag0, host oracle retained; P2 flag1, compile-time mutual exclusion; disabled for direct TFT screen diagnostics / touch hitbox overlay. No DMA/clock/audio/gameplay/RES60 changes.

Exact cache 20 independently encoded rows, each 16 RGB565 palette entries and 160 packed 4-bit indices (112B), 20-bit validity, 2244B static; no heap, no framebuffer copy, no lossy colors. A 17th distinct color invalidates that row (never truncates/approximates); comparison decodes each RGB565 source pixel exactly, never compares hashes. Plan only omits valid/equal rows. Cache updated after synchronous endWrite for changed/unknown rows that were actually transferred; known equal rows remain exact. Source is the final decorated logical framebuffer, stable on existing synchronous main-task scanout; no callbacks into compositor during TFT transfer. Full prefix always drawn, merge contiguous dirty rows into windows inside same transaction; if <4 omitted rows or >4 windows, use full. Every 16th eligible frame force full for unpaired timing comparison. EndWrite before cache commit; existing lamp replacement, physical full-equivalent audit commit and logical return semantics retained. At most1024 eligible frames per boot, then invalidate and full fallback. No readback claim.

Ownership audit: platform_video private display pointer only passed to UAC preview and end mission, both invalidated BEFORE draw including failure; region calls invalidate all, rotation before change and rollback, attach/init invalidate, nonworld classic invalidates, debug profiles P2 disabled, direct main diagnostics compiled out in normal. Lamp writes only y2..7, outside cached y100..119. Backlight PWM no pixel write. Loading/automap/hub/dialog/death/transition excluded via turnLampWorld; if a modal closure presents while predicate has changed, bottom compares exact final source against last committed cache; any previous physical modal was invalidated before draw. No additional skip authorization in present gate or renderer. Scope bounded to normal synchronous owner; any newly introduced direct TFT owner MUST invalidate before writes. Existing region and UAC drawing routes untouched.

Host real Cache/Plan/runEnd oracle simulates physical panel with independent full expected bytes; palette overflow, full/partial, fragmentation, invalidation, forced full, exact RGB565 difference and logical mutation without present. New CI step, historical tests untouched. No local full build or CYD claim. Cumulative LCDREG2 sample count, actual payload bytes, saved, windows, equalRows, cachedRows, force, CPU plan/commit, LCD and total, partial/full total times, invalid, valid, stateB, heap/largest/HWM. Excludes unsampled modal, lamp, UAC, regional traffic; not physical readback. Timing excludes own Serial, includes lamp in total, baseline full cohort not paired. Max 4 windows, minimum 128000B/eligible frame (20 skipped), max saving25600B/5.12ms ideal per frame; no promise palette fits. Static increase ~1.7KiB vs P1, verify CI and real audio floor, no lowered guards. No permanent worker. If exact coverage or net benefit poor, retire rather than enlarge memory.

CYD normal esp-cyd-inverted or esp32-cyd after CI green; existing PAK, sound ON. Sector1 slot05 repeat P1 actions, fight and change weapon/health/ammo, pickups, fire room, automate observation; inspect bottom digits/face/weapon, touch, lamp and flash. Open/close automap, inventory/status, dialog and menu; ideally also change NORMAL/INVERSE, reload and Entrance slot06 -> UAC -> Junction in same boot before cap, check exact HUD restoration, no visual stale row. Send full Serial. Expect [LCDREG2], bytes+saved=frames*153600, partial/full sum frames, windows<=4/frame, saved<=25600/frame, cache <=2244B, no palette overflow admission, heap/audio stable, ordered turns, NULL, MAPFLASH, no reset, clean menu. P2 is the first actual regional transport; do not merge until CYD+CI. If visual issue revert to main and share log. User inputs manual, no synthetic replay; observed timing not deterministic paired. Further P3 only after measured safe net gain and visual acceptance.

## CYD 2026-12-01 — transport measurement PASS; visual acceptance pending

Contextual candidate `f3f571c92a3ffffe504a88fa369c8ace2db7e105` (no Git SHA in Serial), both CI SUCCESS (46670178924 / 46670195117). Capture `platformio-device-monitor-261201-213341.log`, 559720 B, SHA256 d92b0ff448c26aa340137164be33187908e4677777c58e975801b40a67a8d132. NORMAL alternate-panel, fresh Entrance then LOAD Sector1 slot05, movement, doors, pickup, combat, hub, dialog, exit to menu. Only power-on reset. Last LCDREG2 reached 1024 cap: partial952/full72/forced64, bytes148528640 + saved8757760 =157286400, saved5.568%, windows2326, equalRows7303, cachedRows7361, omitted6842, invalid2, final mask c0017. Mean plan133.047us, commit316.468us, LCD32675.278us, total33300.496us; partial31562718/952=33154.116us, full2536990/72=35235.972us, unpaired difference2081.856us. P2 cache2244B, state2304B, sampled heap8 min46988 largest30708 HWM1516B; ALIVE min45872 across whole run. Mean exact coverage7.188/20; final six rows valid, long stable eight-row cohort. Transport savings meaningful but far below 20-line potential; no physical readback. Two counted invalidations while cache valid (not total owner events); after cap full fallback, no later retained traffic measured. 70 ordered dispatch/BEGIN, 59 nonempty BEGIN/59 COMPLETE, 11 empty; two gameplay IRQ0 lifetimes 550446+18387760 frames, 4+148 SFX played zero rejected/dropped/overflow/cursor gaps, no underrun/recovery/gapOver90us, max publication449ms; 3 explicit intro handoff discards, six tasks, MAPFLASH reuse twice, READY NULL twice, clean menu. No explicit visual acceptance in user message, no orientation change or end mission in capture; legacy V11 human-state-gap is pre-existing. No paired speed claim. P3 remains experimental; keep exact transport ownership and bounded state, improve representability before increasing coverage. No merge authorization.



---

<a id="record-b8462bc58a9ec077"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P3_PENDING_CYD.md:1`

# PERF-LCD-REGION P3 — same-budget exact local palettes (CI/CYD pending)

Parent P2 docs d530e13131077230559764975a5091da89984006, PR #498. P2 1024 samples, 5.568% actual payload saving, 7.188/20 cached rows on average, 2.082ms unpaired partial/full difference, HWM1516B. No visual acceptance yet. P3 deliberately keeps bottom20 and existing physical ownership/invalidation, synchronous transfer, cap1024, full every16, max4 windows and min4 omitted rows. No changes to SPI/lamp/renderer/gameplay/audio/RES60.

Same 112B per row: first try proven P2 16-color full row; on overflow, four independent 40-pixel blocks, each exact RGB565 local palette (1..32 colors, 0..5-bit packed indices) or 80B raw block, one-byte header per block. Total must fit 112B, otherwise row invalid and retransmitted. Explicit little-endian byte encoding, no lossy conversion, no hash authority. No separate temporary palette/index arrays; encode directly into row storage after synchronous transfer; validity only published on complete success. One extra 32-bit mode mask, Cache2248B (+4B); one extra cumulative blockRows counter, expected total2312B (+8B). P2 fast path preserved. Block masks always subset of valid. No extra framebuffer, heap, worker or stack arrays. CPU may rise on unrepresentable rows; measure, not assume improvement. Host oracle retains old cases, adds >16 union/local palettes, raw block, exact bit mutation, mode transition, varied deterministic frames and full fallback. Existing CI gates unchanged.

Test normal esp-cyd-inverted or esp32-cyd with sound ON, start directly Sector1 slot05, move/rotate/fire and HUD mutations, open/close hub/dialog/automap, inspect health/armor/ammo/weapon/face/turn lamp; where possible test orientation change/exit/load and end mission BEFORE cap (cap can be reached quickly in continuous animations). Send full Serial plus explicit visual verdict. [LCDREG3] same counters plus blockRows cumulative and blockMask. Require bytes+saved=frames*153600, partial+full=frames, blockMask subset valid, state2312B expected, no corruption, audio/turns/NULL/MAPFLASH and safe HWM. Compare coverage/cost/savings against P2 only as unpaired cohorts. P3 succeeds if better exact coverage and useful net presentation time without memory/visual/audio regressions. If poor or high CPU, revert extra codec; do not enlarge cache blindly. No local full firmware build or hardware claim. No merge authorization.

## CYD 2026-12-02 — measured PASS, codec REJECTED

Capture platformio-device-monitor-261202-105530.log, 577027 B, 4251 decoded splitlines, SHA256 58dea526cf68daf83490fae5f319f9de57a060ffe1736f1e3a54855ea359f883. Contextual candidate 0e1a5e5a1b1fc6008daf035927498243cde2b450, push46743107467 and PR46743123589 SUCCESS. Entrance slot04 -> menu -> Sector1 -> menu -> completed Entrance -> UAC intermission -> Junction -> menu, last ALIVE245130ms, only power-on reset. All LCDREG3 cumulative reports blockRows=0/blockMask=0; last cap1024, partial944/full80/force64, bytes147932160+saved9354240=157286400, windows2063, equalRows7801 cachedRows7931 omitted7308, invalid2, final mask e001f. Mean coverage7.745/20 (all P2 format), saved5.947%, plan134.061us commit1335.583us LCD32513.052us total34149.537us, partial33972.626us full36237.088us (unpaired). No codec benefit, commit ~4.22x P2; differing playthroughs not matched. Cache2248B state2312B; sampled heap8 min46884 largest29684 HWM1596, ALIVE min46884. IRQ0 frames2112132+1389087+47140+95803=3644162, SFX70+29+1+0=100 zero rejects/drop/overflow/cursor gaps, nine explicit handoff discards, zero underrun/recovery/gapOver90us, max publish483ms. 66/66 +41/41 +1/1 ordered BEGIN/COMPLETE before Junction; Junction 3 BEGIN activeCount=0 no COMPLETE marker, no claim of full ordered completion there. 48 RA2B, 4 READY NULL, 5 MAPFLASH REUSE, 3 clean menu exits. END MISSION DRAW PASS 29 assets/30 bands, total72953us, scratch5120 released, heap46976->41840->46976; ACK, completion bit1, Junction ready; after cap, not evidence of retained-pixel handback. No visual acceptance explicit or physical orientation change. Reject P3 codec, retain P2 evidence and exact architecture. No merge.



---

<a id="record-b224dd0acd00f271"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P4_PENDING_CYD.md:1`

# PERF-LCD-REGION P4 — shared exact HUD pool / bounded retry (CI/CYD pending)

Parent P3 evidence 862ffe4b4512891b104465fdf1300bfcba065662, main 36501ca1f103b6321869b2eae2bdb327bea6490a, same draft #498. Reject P3 codec: blockRows=0/1024, commit1336us vs P2 316us. Restore exact P2 Row/Cache source and P2 host assertions (rejected codec tests retired with codec); add independent P4 pool oracle. No changes to historical unrelated gates.

P4: 20 physical row slots of 112B unchanged, shared among 32 candidates (bottom y100..119, upper y8..19). Row0..7 including lamp and whole viewport always transmitted. Bottom first on cold fill, no eviction, absent rows always transmitted, only attempt admission cold/after invalidation or every16th eligible frame; changed resident rows immediately attempt encode and release slot on failure. No hash authority. Slot metadata 32B + masks + primed, cache2284B, total expected2352B, no heap/worker/second framebuffer. Max20 skipped rows, max4 windows, full fallback if fragmentation or <4 skips; periodic forced full every16 unchanged. Existing synchronous endWrite-before-commit, all physical owner invalidations, lamp underlay and redraw gate unchanged. Top y8..19 does not intersect independent lamp y2..7. Every independent region invalidates whole pool. No change to SPI/DMA/audio/gameplay/RES60.

Host P2 original oracle preserved; P4 independent panel compares every frame, checks slot uniqueness and exact decoded rows, lamp restore, cold/periodic retry, overflow, capacity, external owner invalidation, deterministic varied frames. CI unchanged. No local full build/CYD claim. LCDREG4 adds topRows and topSkipped cumulative, valid mask bits0..19 bottom, bits20..31 upper, used mask physical slots. Counts capped at1024. Require bytes+saved=frames*153600, partial+full=frames, topSkipped<=saved/1280, windows<=4/frame, popcount(valid)==popcount(used)<=20, cachedRows<=20*frames; compare CPU and traffic only as unpaired measurements. Expect retry cost lower; top exact coverage not assumed. If no gain, return to simpler P2 with bounded retry only.

Test normal esp-cyd-inverted or esp32-cyd, existing PAK, sound ON. Prefer Entrance completed slot06 (or existing end-ready save), finish mission promptly -> Junction, open/close automap or inventory, rotate/weapon/combat, then menu/reload Sector1, perform a few actions; make transitions before cap if possible. Observe top text/compass/turn lamp and bottom HUD, UAC screen, restored gameplay, send full Serial and visual verdict. No requirement for long gameplay; stop after cap/clean exit. No merge authorization.

## CYD evidence — transport PASS

Serial `platformio-device-monitor-261202-113705.log`, 316812 B, 2322 splitlines, SHA256 `3e1804737d0224ae22c9eea3f6cc6cc359eedf2b8e3c40a1543e02053db8b309`. Contextual tested candidate 92c4e6e53690d47654a8eaede45574955c14781a (binary SHA not printed). Push/PR CI SUCCESS 46857209181/46857221441. 25 reports, all checked byte balance, full+partial, mask popcounts <=20, topSkipped bound. Final 750 samples (exit before cap): partial703 full47 force47 bytes97726720 saved17473280 windows2155 equal14531 cached14974 topRows8990 topSkipped8050 invalid1. Mean cached19.965/20 top11.987/12, 13651 omitted rows; upper alone 10304000 B. Mean plan284.093us commit60.316us LCD29415.691us total29951.775us; unpaired partial29601us/full35182us. State2352 B, sampled min heap8 48468 largest30708 HWM1708, ALIVE min48468. Sector1 slot05, 44/44 ordered BEGIN/COMPLETE, 6/6 pickup START/END (including overlap turn6/8/9), 37 SFX zero rejects/drops, 3 explicit handoff discards, IRQ0 1960287 frames no underrun/recovery/gapsOver90us, max publish500ms; one boot, no panic/WDT, READY NULL, MAPFLASH REUSE, HUB inventory/system, clean menu exit. User reports red square still upper HUD as expected in P4; no explicit exhaustive visual verdict. No end mission, physical rotation or automap coverage established. Retain P4 architecture, P5 candidate pending separately. No merge.



---

<a id="record-376b2ea1bd78c7f7"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md:1`

# PERF-LCD-REGION P5 — shared transient indicator / full HUD candidates (CYD REJECTED — historical candidate)

P4 material evidence: 750 frames, 15.168% saved, commit60us, pool nearly full; docs-only parent 89b391859289fcfdbdef3c8398e8e6d44536deea. Same branch/PR #498, no RES60 change. Move independent 6x6 red lamp to center of PICKUPMINI (22,81), preserve physical underlay 72B. Entire active/queued pickup lease suppresses lamp including OFF phases; after release a new visible blink starts only if enemy busy still true. No changes to pickup timings/FIFO/paint, no framebuffer mutation by lamp, no heap/worker. Same-world independent regional overlap restores lamp before transfer then discards baseline; rotation/display invalidates lamp snapshot. World/modal gates remain conservative.

Expand exact candidate mask to 40 bits (20 bottom/20 upper), unchanged 20 slots and 112B exact rows, cold bottom-first / no eviction / retry every16; upper0..19 eligible and viewport20..99 always transmitted. First LCD window starts at first non-omitted row, never zero-height. Four-window cap, force every16, cap1024 unchanged. Cache <=2296B; stats68B. No hash authority. P2 host retained, pool oracle updated for leading omitted rows, viewport lamp restore and full-slot turnover; lamp and actual pickup host cover OFF/queued ownership and release while busy/idle. CI and CYD pending; no local compile claimed.

Test esp-cyd-inverted: use Sector1 slot05 and repeat previous route. Check short pickup (no late red), pickup + long turn (no red in OFF phases, then red in same area if busy), busy-only red, restored world after blink, HUD top/compass, modal return, clean exit. [LCDREG5] topRows/topSkipped, 40-bit valid, 20-bit used; [LAMP5] deferred transitions. Aim 750-1024 presentations, compare unpaired to P4, no merge. 

## CYD result — REJECTED

Serial platformio-device-monitor-261202-120724.log, 154384 B, 1105 splitlines, SHA256 6b30d66d8868c14e522042427531bea3e7d0d8617613f97b0ccc08328ccc9297. Contextual candidate 5521da2b714394bfa224cf3444ad5947972335d0, binary SHA not printed. Final report on invalidation: frames198 partial185 full13 bytes25898240 saved4514560 windows383 equalRows3752 cachedRows3960 topRows2574 topSkipped2243 force13 invalid1 stateB2364; plan302.278us commit87.737us LCD29510.354us total30134.056us, saving14.844276%. Sampled min heap8 48452 largest30708 HWM1916. One boot, one READY NULL, 8/8 ordered turn begin/complete, 6/6 PICKUPMINI START/END, 5 deferral/release pairs. Gameplay audio IRQ0 725055 frames, 17 SFX played zero rejects/drops, 3 explicit handoff discards, zero underrun/recovery/gapsOver90us, max publication462ms. Clean return to menu. User reports pickup no longer blinks and rejects the relocated red square, prefers original top HUD. START/END are logical events, not physical pixel/phase evidence; exact cause of missing blink not established. P5 fails visual acceptance even though transport counters are coherent. CI push46863931130 and PR46863944092 failed; push failing step themed Doom a.bmp LOADING title and fallback, cause not established. No benefit demonstrated relative to P4 (unpaired routes).

## P5b — rollback, pending CYD confirmation

Restore the complete P4 runtime and host-test tree from 89b391859289fcfdbdef3c8398e8e6d44536deea, keeping this historical rejection and updated status/documentation only. No force push, no merge. No residual shared indicator/64-bit pool experiment. Retest original top HUD red square and pickup blink (short and long turns), [LCDREG4], clean exit. Do not trade visual behavior for traffic reduction. No local build claimed.

## P5b CYD evidence — rollback transport PASS, visual confirmation open

Serial platformio-device-monitor-261202-121540.log: 418601 B, 3057 splitlines, SHA256 227a5dfd2a715319244f92f5760879d7dc51c8734cf3b528c2304ce54c127960. Contextual candidate 7c5795ee1bad1d25810b62636dab56e2ce3976c3, binary SHA not printed. Both CI SUCCESS push46868602528 and PR46868613412. 24 LCDREG4 reports: all byte balances and partial/full totals checked. Final frames590 partial549 full41 bytes77765120 saved12858880 windows1871 equalRows10683 cachedRows11288 topRows6996 topSkipped6110 force37 invalid5 state2352B. Saving 14.1892655%; mean plan271.214us commit91.776us LCD29748.208us total30295.983us. Sampled heap8 min48428 largest min30708 HWM1740. 51/51 turn BEGIN/COMPLETE, 7/7 pickup START/END, 51 SFX zero rejects/drops, 3 explicit handoff discards, IRQ0 gameplay2692563 frames no underrun/recovery/gapOver90us, maxPublishGap547ms gapsOver500Ms2. One boot, READY NULL, MAPFLASH REUSE, HUB inventory/system incl consumable use, clean SYSEXIT MENU-READY. No LCDREG5/LAMP5. User provides test and asks continue, but does not explicitly confirm visual blink; do not infer visible phases from logical START/END. No end mission/physical rotation evidence. P6 may proceed transport-only without changing either indicator.



---

<a id="record-2cb07eafabc96636"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P6_PENDING_CYD.md:1`

# PERF-LCD-REGION P6 — permanent exact transport, bounded telemetry (CI/CYD pending)

Parent docs-only afd37648992d640c04946c59a80bbe5d4f5a45cf; P5b transport PASS 590 frames 14.189%, visual blink confirmation still open. Same branch agent/esp32-perf-lcd-region / draft #498. P4 runtime proved exact but the 1024-frame telemetry cap was also in the eligibility predicate, disabling all retention permanently after the first batch. P6 removes that coupling; physical eligibility remains world + swapBytes + exact 320x240 dimensions, all independent owner invalidation gates unchanged. P4 row geometry, palette, 20 slots, minimum four omitted rows, max four windows, every16 forced full/retry, nearest-neighbor and synchronous endWrite remain unchanged. No lamp/pickup/audio/gameplay/renderer changes. No PSRAM or heap allocation.

Stats now roll in 1024 eligible-frame batches after reporting the last frame. Same cadence since 1024 divisible by16; no cache invalidation/reset at telemetry rollover. New LCDREG6 batch=1,2,... (one-based presentation of unsigned zero-based index); all other counters are per batch, not lifetime cumulative. 72B stats + 2284B cache=2356B (+4B vs P4). Periodic reports remain every32 eligible frames plus first/invalidation; each full batch closes at1024. No telemetry cap controls authority; bounded arithmetic per batch, batch index may wrap after billions of batches. Existing independent physical writes invalidate the cache; cold next frame remains full. P2 oracle unchanged, real P4 pool oracle extended to 2051 consecutive presents with two rollovers, full RGB565 panel equality, physical lamp writes, independent invalidation after cap, stats reset and unchanged cache, forced cadence, partial after cap.

CYD protocol: esp-cyd-inverted, Sector1 slot05 or longer normal play. Reconfirm pickup blink and upper HUD lamp; no visual change expected. Play until LCDREG6 batch=1 frames=1024, then batch=2 frames>=32 (ideally >=128), with pickups, long turns and inventory/automap return after rollover; exit to menu. Send complete Serial log. Check batch1 full closure, batch2 first forced then partial retention, exact byte balances, bounded RAM, audio and clean handoff, no ghosts. Longer test is needed specifically to exercise the removed lifetime cap. No local build claimed. No merge.

## CYD interim evidence — transport PASS below rollover, lifetime gate still pending

Candidate context: 9a6e867cc6e47b56c45bcc3e44876d0573312ce4, binary SHA not printed. Both candidate CI runs SUCCESS (push46870348896 / PR46870359138, exact retained-row oracle and both release profiles). Main verified 36501ca1f103b6321869b2eae2bdb327bea6490a. No change to firmware after these runs.

- First capture platformio-device-monitor-261202-123605.log: 733 eligible presents, partial687/full46/force46, bytes95393280 saved17195520 (15.273%), windows2101, invalid1, state2356B, mean total29905us, sampled heap8 min48460 largest30708, 41/41 turns, 156/156 continuations, 6/6 pickup START/END, 30 SFX no drop/reject, 1981829 gameplay audio frames no underrun/recovery, clean exit. Reference main capture 261202-123935: 43 physical RA2B samples each, median 37992us main versus 32848us P6 (-13.54% unpaired), same starting checkpoint but different route/RNG. Do not equate RA2B with LCDREG6.
- Second capture platformio-device-monitor-261202-130605.log: 412161 B, 3162 splitlines, SHA256 0328683f727deba86c0dc83e01c75532a0a0a88aa5219d2c4b3725a326d78bef. 33 reports, ALL batch=1, final frames976 at line3091: partial914 full62 force61 bytes127176960 saved22736640 (15.166496%), windows2799 equalRows18932 cachedRows19496 topRows11704 topSkipped10506 invalid2 valid=used=0 state2356B. All reports satisfy byte/count/mask/window/cadence bounds. Mean plan280.281us commit56.023us LCD29404.306us total29932.274us. Sampled heap8 min45840 largest8 min30708 stackHwm min1564. 54/54 ordered turn BEGIN/COMPLETE, 200/200 continuation PLAN/COMMIT, 8/8 pickup START/END (503..574ms), 46 SFX played zero reject/drop, 3 explicit handoff discards, 2624855 gameplay audio frames IRQ0 zero underrun/recovery/gapsOver90us, max publication496ms, zero gapsOver500ms. One boot, REUSE and READY NULL, inventory/system and clean menu exit without save. Visual tester first reported irregular pickup blinking; second capture feedback improved and acceptable subjectively, not exhaustive phase parity. Pickup compositor and its host test byte-identical to main; pickup viewport y72..95 always transferred, lamp untouched.

Separate audio/activation observation: crate sprite43 tile802 transforms to def92 at line2912; armor shard pickup lines2952..2959 publishes 5060, turn54 completes line2988. Subsequent rotation seq78 angle192->0 lines2992..3002 newly activates sprite79 subtype6 tile774 and publishes/starts SIGHT5097 (Malwrath family, original EntityMonster.c table). Next ambient IDLE5108 sprite202 subtype4 lines3004..3007 is separate, shared idle sound. User reports room empty. No proof of erroneous occlusion/visibility admission yet; audit separately, no audio or gameplay fix within this PR.

Decision: no artificial P7; 20 slots and 1/16 refresh ceiling15.625%, observed ~97% of ceiling. Retain proven algorithm. Hardware rollover still OPEN: second capture stopped 48 frames short of first closure, cannot add totals from separate boots. Retest same firmware without reflash if still installed; after slot05 load, keep a visible animated fire in world view (not modal) to drive ambient presents without repeated touch; verify LCDREG6 counters actually advance, continue until batch2>=32 (prefer128), then modal return and clean exit. Host oracle PASS does not replace physical rollover. No merge authorization. Interim documentation only, not a final CYD PASS.



---

<a id="record-d317115b0fc59798"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P7_CYD_PASS.md:1`

# P7 — LCD endurance CYD + CI PASS

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P7 evidence](MILESTONE_PERF_LCD_REGION_P7_CYD_PASS.md). Tested SHA `37f48441a29162f5c8ccdc46db27c09b29fc9129`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`, sync `f674c609bc4668af450e4ea85769596f8918ed8b`. CI push46976827694 / PR46976840270 SUCCESS. One inverted boot, 1+51+51=103/103 PASS, zero FAIL/SKIP/UNSAFE. Three real 1155-present runs in Junction, 3465 frames, 3/3 rollover/invalidation/full recovery/partial resume. 451970560 B transmitted / 80253440 B saved (15.079%, excludes independent region write), 20/19/19 cached rows, batch1 mean29.199/29.480/29.480ms. 102 exact heap handbacks, one known first SD -200 B, nine lazy-owner +7024 B, final114016 B; sampled min65624 largest40948 stack2060. No user checkpoint, no physical audio service, no GRAM readback or dynamic visual parity claim. P6 manual evidence remains valid in scope. Next: bounded dynamic LCD owner/automap round-trip TNR, then final real gameplay; visibility and pickup cadence separate investigations. No merge authorization.


Capture platformio-device-monitor-261202-233039.log, 295813 B, 2358 splitlines, SHA256 3b75b5a3ef4da0f27e91576f206f6c423578a40b99a042981e047677a568fe1e. Exact BOOT SHA, inverted. Cases catalogue26/runtime26/resident22/save20/live_session4/live_turn2/lcd_endurance3. All 119 LCDREG6 reports satisfy count, byte, window, mask and refresh bounds. Each first batch 1024 frames, partial960/full64, windows2944; bytes132710400/133939200/133939200; saved24576000/23347200/23347200; first batch cache valid fffe001f/fffc001f/fffc001f. Each tail131 frames partial121/full10/force9/invalid1; bytes17024000/17178880/17178880. At tail129 invalidation valid=used=0, next full non-periodic and next partial verified on device. Total partial3243/full222. Case durations44690/45653/45653 ms. 10 MAPFLASH zero erase/write witnesses; four real Junction turn commits, pose stable, exact player, queue empty. All 103 CLEAN memory=1. Idle heap114216 ->114016 (one known SD allocation), nine weapon+2660/font+4364 reclaims. No unexpected reboot, panic or assertion failure. Diagnostic memory only, not production RAM comparison. P7 guard additions excluded by both release ELF checks. Source unchanged after physical test at documentation commit. Scope: repeated stable real framebuffer and physical synchronous driver calls, not panel readback, not dynamic rendering or audio. Do not mark the Malwrath or pickup defects resolved.




---

<a id="record-1d90cdbf5abe0812"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md:1`

# P8 — real Automap LCD ownership CYD + CI PASS / P9 final gameplay gate

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P8 evidence and P9 final validation gate](MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md). Tested SHA `e51172749082ebe02314d0d2a77d6ee32293f1a4`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. CI push46988940078 / PR46988950405 SUCCESS. One inverted boot, 1+52+52=105/105 PASS, zero FAIL/SKIP/UNSAFE. Three real Junction Automap owner round-trips: cache invalid, world queue rejected, one non-periodic full return then partial, exact player/pose/immutable runtime, empty queue. Two endurance runs 2310 presents, 302236160 B transmitted / 52579840 B saved (14.819%, excludes independent write); 2/2 rollover/recovery. State2356 B, 104 exact heap handbacks and one known first SD -200 B, eleven lazy-owner +7024 B, final113472 B; sampled min65080 largest40948 stack2124. No physical audio service, optical/GRAM readback, user checkpoint or exhaustive dynamic parity claim. Production transport P6 unchanged by P8. P9 is the final real gameplay acceptance gate, no new LCD code/adapter required on present evidence. Pickup cadence and monster visibility remain separate open TNR investigations; do not mark either fixed. No merge authorization.

## Material evidence

Capture `platformio-device-monitor-261203-001653.log`, raw 307351 B, 2497 splitlines, SHA256 `97a4d2f33b294481e931d751db5f1094dfbbf4ea4a016b4373d80d4e56823eb8`. BOOT exact candidate SHA, profile inverted. Runs 1/2/3: 1/52/52 PASS. Case totals: catalogue26/runtime26/resident22/save20/live_session4/live_turn2/lcd_endurance2/lcd_owners3. All 105 CLEAN memory=1. Idle heap113672 ->113472 once (first SD marker transaction), then exact handbacks. Eleven weapon+2660/font+4364 reclaims. Eleven MAPFLASH HIT zero erase/write witnesses; one boot; no panic/assertion/watchdog/reboot observed. READY and cleanup preserve NULL shapeData/mediaTexels. Sampled runner minima 65080/40948/2124 B (heap8/largest8/stackHWM), not continuous lows or production RAM.

LCD OWNERS three cases (4476/4332/4245 ms): LCD-OWNER-BEGIN map9 real-frame cold=1, LCD-OWNER-MODAL frames2 invalid1 valid0 world0 exact/stable, LCD-OWNER-RETURN frames4 fullReturn1 partialAfter1 forceUnchanged1 rejectedWorldTap1 immutable1 queue=empty. Real classifier/queue/coordinator opens and closes actual Automap; narrow diagnostic close adapter only. No turn advance, no user checkpoint, no physical audio service. Tests remain opt-in; P8 CI both release ELF symbol/report exclusion step and host runner/exact row oracles passed. No production transport code change in P8.

LCD ENDURANCE two cases (44535/44533 ms): each 1155 eligible presents. Batch1 frames1024 partial960/full64 bytes133939200 saved23347200 windows2944, cache fffc001f (19 rows). Batch2 tail131 partial121/full10 force9 invalid1 bytes17178880 saved2942720, coldFull1 partialAfter1. At frame129 invalidation valid=used=0. Total 2162 partial / 148 full, 302236160 B sent / 52579840 B saved vs 354816000 B full (14.818903%). Independent region write and other cases excluded. 86 LCDREG6 reports checked for frame/count/byte/window/cache capacity bounds; no claim that diagnostic arithmetic or driver return establishes optical parity. Manual audit of capture; repository Python report not executed locally for this acceptance.

## P9 — final production gameplay acceptance (pending)

Decision: freeze proven P6 transport, 20 exact slots, mandatory periodic refresh, current 2356B state, upper HUD lamp 6x6 at (152,2). P7 endurance and P8 modal boundary already exercise the outstanding transport-specific risks. No artificial extra adapter or change in production/test code for P9. Keep full 52-case permanent suite; do not weaken existing oracles. P8 docs-only acceptance does not require rerunning the same diagnostic firmware.

Build/upload the normal gameplay environment `esp-cyd-inverted` from this branch (not test runner/bringup). Existing SD PAK/assets, no new asset generation. Start a fresh game or dedicated disposable test checkpoint; never overwrite existing user saves for this protocol. Sound ON; ordinary movement, rotations, combat, pickups, Automap/HUB/inventory/dialog return, exit to menu without saving if available. Exercise a visibly animated world and more than 1024 eligible frames if practical (P7/P8 already prove rollover). Observe no stale HUD pixels, ghost rows or partial modal residue; top lamp unchanged. If available naturally, verify level-completion screen and next world entry; record not exercised rather than fabricate. Capture full Serial log and report visual/audio anomalies with map/pose/action. Audio physical playback/IRQ and owner cleanup assessed separately from intent publication. No fixed FPS requirement or mandatory new checkpoint. Final production acceptance and explicit user merge authorization still pending. If failure attributable to LCD transport, reopen only that boundary with permanent TNR.

## Independent investigations (not fixes in this PR)

PICKUP BLINK: original phase sampling may miss transitions during long service intervals. Read legacy and current native clock/compositor/service ownership first; host tests already cover coalescing/wrap, not actual presented phases. Design dedicated permanent TNR using a real pickup and successful presented phase witnesses (not merely START/END), nominal cadence, delayed service, expiry, wrap and modal/turn contention, no altered lamp or world state. Establish exact expected timeline from source before changes; no guarantee of physical optics from driver counters.

MONSTER VISIBILITY: P6 Sector1 report is an unconfirmed anomaly, not proof of occlusion regression. Crate sprite43 tile802 -> fragment; pickup 5060; turn54 ends; rotation seq78 angle192->0 activates sprite79 subtype6 tile774 and SIGHT5097; subsequent IDLE5108 sprite202 subtype4 separate. Read original BSP/render admission and native activation code before setting expectations. Independently validate real geometry fixtures for opaque wall, closed/open door, positive reveal, no double activation, previously active behaviour; never replace BSP admission by a central ray. Preserve activation/audio intention vs physical playback distinction. Separate branches/TNRs; no merge with RES60 or GAME-COMPLETE-SCRIPT.

## P9 verdict
Production gameplay LCD PASS; see [P9 final evidence](MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md). Historical pending protocol retained above. Separate latency/visibility/pickup investigations remain open.



---

<a id="record-a3dbc338a2316ca0"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P8_PENDING_CYD.md:1`

# P8 — real Automap LCD ownership (pending CYD)
P7 103/103 PASS documented at eb9b9b4acb3e619a3fd4e1952085af7ff77c0d35. See CYD_TEST_RUNNER.md P8 contract. New suite LCD OWNERS uses production action route and one narrowly gated diagnostic close API; no change to production code. FULL 52, selected LCD OWNERS + two FULL =105. CI and CYD pending. No user save or audio service. Do not equate transport acceptance with visual or monster activation correctness.

## Verdict
CYD and CI PASS, 105/105. See [final P8 evidence and P9 gate](MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md). Historical pending contract retained above.



---

<a id="record-e03e0e8e906454a8"></a>

**Retained source:** `ESP32/MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md:1`

# P9 — final production gameplay CYD PASS

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P9 final evidence](MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md). Tested production profile esp-cyd-inverted, contextual branch HEAD `20c7a0dd7ffb6f2c07d0ff495771a2b0cddbc752` (no boot SHA printed); main verified `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. P8 docs-only CI push46994573666 / PR46994582254 SUCCESS. Fresh Entrance, one boot, clean exit without checkpoint write. 3511 real eligible presents, 3257 partial/254 full, 3 rollovers, 36 invalidations, 149 consistent reports, 461278720 B sent / 78010880 B saved (14.4655%), mean total30.142ms, state2356B, sampled heap8 min41808 largest22516 stack1676. 286/286 nonempty monster turns, 68/68 pickup lifetimes, 30/30 dialogs, 239 SFX accepted, 34716959 gameplay IRQ0 frames zero underrun/recovery/gapsOver90us; max publish491ms. User reports good gameplay with latency on monster reveal; five SIGHT-HOLD guardMs350 witnesses, followed by attack wait/animation in first example; not a measured end-to-end delay or established LCD regression. Keep transport frozen; separate activation latency, visibility and pickup cadence TNR investigations. P9 PASS in exercised scope, final docs-only CI pending and explicit merge authorization required. No claim of complete optical parity, level completion or all maps.

## Capture and scope

`platformio-device-monitor-261203-105121.log`: 1236354 bytes, 9115 splitlines, SHA256 `bbd4b1ae6a2cb3c1260f09f183b3b27a714bef68be0dd8c9e326c28564ecea8c`. Production boot lacks commit stamp: attribution contextual, not a binary fingerprint. Alternate-panel inversion off, 160x120 RGB565 38400 B, 320x240 nearest 2x, no PSRAM. New-game intro -> Entrance -> menu; user reports good result except latency when entering a room and monsters activate. No explicit optical proof of every owner or pickup phase. No level completion or second map exercised. Prior P7/P8 diagnostic evidence remains complementary, not substituted for production audio.

## Accounting and lifecycle

Final report per batch (frames/partial/full/bytes/saved):
- 1: 1024/944/80/134842880/22443520 (line3616).
- 2: 1024/956/68/134219520/23066880 (line5801).
- 3: 1024/948/76/134609920/22676480 (line8053).
- 4: 439/409/30/57606400/9824000 (line9041, invalidated).
Total 3511 frames, 9997 windows, 220 periodic force, 36 invalidations. All 149 reports satisfy frames=partial+full, bytes+saved=153600*frames, saved divisible by1280 and omitted rows within 4..20 per partial. Full theoretical539289600 B. Total plan935855us, commit382043us, LCD104015510us, total105827745us. Mean LCD29.626ms, plan+commit0.375ms, total30.142ms. Excludes independent physical writes and noneligible screens. Sampled LCD and ALIVE heap8 minimum41808 B, LCD largest8 min22516 B, stack HWM1676 B. No reboot, panic or assertion failure observed. MAPFLASH reuse, READY NULL shapeData/mediaTexels. 372 ordered monster BEGIN, 86 zero-active, 286 nonempty exactly matching COMPLETE turn IDs. 68 pickup START/END and 30 dialog OPEN/CLOSE; these are lifetimes, not proof of optical timing. HUB and automap evidence present. Gameplay audio FINAL line9084: 34716959 frames, 5 loops, zero underruns/recoveries/gapsOver90us, maxPublishGapMs491, gapsOver500Ms0. AUDIT line9085: consumed239, played239, rejected0, queueOverflow0, cursorGap0, dropped0, pending0, explicit handoffDiscarded3 (not played). MENU-READY line9114 session off resident empty saveWrite=no checkpoint=unchanged.

## Monster reveal latency — separate open investigation

Five SIGHT-HOLD records (lines2377,5599,6879,7731,8209), guardMs350. Example Entrance door event71 seq190: two ACT records sprites220/264 (2353–2354), SIGHT5070 for sprite264 (2357), ordered turn87 active2 (2367–2368), sprite220 attack delivery and SIGHT-HOLD (2376–2377), WAIT worldInput blocked (2378), attack ARM phaseMs500 (2382), attack SFX timing pose+150ms (2386), final-idle and COMPLETE (2389–2390). 350+500ms nominal guards/animation, not a measured elapsed delay, may overlap with other work; no causal or regression proof against main. Investigate legacy timing, native guard/service and audible/visible timestamps before modifying. Keep MONSTER VISIBILITY and PICKUP BLINK open as independently scoped TNRs; no changes to lamp, gameplay, audio, other branches. No local build or official report script run for this production capture; manual scripted log accounting only. No need for another identical LCD test merely for docs-only commit. Merge-ready on final CI success and user authorization; no automatic main merge.



---

<a id="record-1f145f751d1d284c"></a>

**Retained source:** `ESP32/MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md:1`

# PR #245B — retirer trois slots desktop de liste visible / comptages BSP (PASS réel classic CYD)

## Validation réelle classic CYD — PASS du jalon B (2 novembre 2026)

**Code matériel testé :** `4f81d31665e671283181147a34c00ff13b2602a2` sur la même branche `agent/esp32-render-world-pointers-post244`, firmware **normal** `esp32-cyd` ; le SHA n'est pas embarqué dans les lignes Serial, l'attribution repose sur le commit candidat fourni au testeur. Source hardware `device-monitor-261102-022338.log` (**1519 lignes**), retour utilisateur : **« Nervosité inchangée pour moi pour l'instant »**. CI du code exact : [push #41371923424](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371923424) et [PR #41371928441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371928441) **SUCCESS 78/78 chacune** (tests hôte + firmwares normal/bringup/trace ; aucune compilation locale ou mesure A/B contrôlée revendiquée). Le jalon A reste un **PASS séparé** au SHA `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`.

**Boot observé :** `Engine structs: Render=1296 Game=0 Canvas=44 Total=2100 bytes`, `[RENDERCORE] INIT ... bytes=1296`, `[CORE] READY ... used=2264`, ESP32-D0WD-V3 à 240 MHz / flash 4 Mo / **PSRAM=0**, framebuffer logique 160×120 RGB565 38400 octets. B par rapport à A : **−12 B pour Render_t et CORE** ; cumul #244B→#245B **−36 B** (`1332→1296` et `2300→2264`). Native PAK : 241 entrées, mappings 152/252 et payload 8376 B ; `shapeData=mediaTexels=NULL` sur les frontières documentées. BSP `intro.bsp` CRC `623f34e4`, arène 14095 octets `c3882516`, première frame `71ca7465`.

**Heap8 matériel A→B :** menu après mappings **153184→153196** (+12 B), START prime **112904→112916** (+12 B), LOAD prime **112092→112104** (+12 B), EXIT après chacun des deux sessions **158028→158040** (+12 B). `largest8` gameplay 86004 et menu 110580 B restent **identiques**. Deux réserves `RAMBUDGET RESERVE ... HEADROOM_OK` : marges heap8 **55572** (START) et **54760** (LOAD). Les chiffres sont des snapshots hardware, pas une promesse générale d'allocation.

**Parcours START / Entrance :** prologue, porte 275 avec animation 4 frames et fermeture différée après monster-turn ; deux caisses `sprite127/56`, **7 pickups** (Armor Shards, Bullet Clip, Fire Ext et Sm Medkit), flash blanc **3 pulses 105 ms ON / 65 ms OFF** et extinction ; dialogues **88, 89, 79 (opcode 26), 60**, reprise opcode19 ; **event60** ouvre deux étapes de dialogue et `DIALOGCHAIN RESUME handled=3 show=1 removed=1 topologySnapshot=2408B` sans fail-open, puis deuxième étape. Animations move/turn/strafe, CROSS141/77 ; HUB et sortie sans écriture save. L'automap reçoit les publications de visibilité, mais **aucune ouverture de l'écran automap** n'est documentée par ce journal.

**Parcours LOAD slot04 V11 :** save 5604 B, restaures exacts des états `beaeaccc/50e16fe3/e2a9d90a/df419482` (monstre/topologie/positions/activation), porte113 ; Malwrath322 HP `11→7→3→0` et **3 ripostes triples projectile204**, chaque séquence entière `MALWRATHPROJECTILE CLEAR probe=1/2/3` **avant** `MONSTERRETAL COMMIT`, gameplay RNG préservé jusqu'à la résolution ; mort/drop Sm Medkit, pickup Flak Jacket et secret event15 `+5XP`, HUB et EXIT. **103** témoins `NATIVESPRITE CROSS copies=4 accounting=1` avec clipping/near cohérent. Le log n'établit pas lui-même le nombre réel de lectures PAK de chaque groupe CROSS.

**Teardown / sûreté :** **deux** `RESIDENTRESET heap8=140032→158040 released=18008 empty=1` ; **deux** `SYSEXIT MENU-READY frame=0f2c9fc3 ... saveWrite=no checkpoint=unchanged` ; aucune erreur fatale, panic, watchdog, positive `unsupported` ou écriture SAVE observée. Les **3** `NATIVEFRAME BOUNDARY-INLINE` et l'offset affiché `0x40000000` pour la coordonnée x projectile restent des diagnostics déjà présents sur le jalon A, ni attribués à B ni corrigés ici.

**Performance / ressenti :** 16 `SPRITEORDER.scanUs` médiane **3016,5 µs** (premier scan froid 12400 µs), 30 `VIEWANIM FRAME mode=move` médiane **85979,5 µs**, 20 frames `rotate` médiane **82252,5 µs**, 6 `MONSTERCOMBAT FRAME` moyenne **94997,8 µs**, 10 `PLAYERRES FRAME` médiane **92908 µs**. Sur A, scan médian 3066,5 µs, move médian 88145 µs, combat moyen 95854,5 µs ; **campagnes et scènes non identiques**, donc aucune attribution causale d'accélération à −12 octets. Le ressenti utilisateur reste inchangé.

**Décision : PASS CYD ciblé comportement + mémoire + ressenti pour B au SHA `4f81d31665e671283181147a34c00ff13b2602a2`. Source B gelée. Tout commit post-test DOIT modifier uniquement la documentation, suivi d'une CI post-doc verte et d'un contrôle du diff avant de rendre #245 Ready for review. Merge exclusivement utilisateur ; aucune nouvelle PR.**

## Relation exacte au PASS précédent

**Même branche :** `agent/esp32-render-world-pointers-post244` ; **même PR #245 (remise en Draft)**, aucun nouveau workflow de merge. Le jalon A, retrait des six pointeurs desktop, a été **PASS matériel** au code `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`, documenté au commit `24e60c1129ce5ac1f1c4327a7b369cf6d39c7c29` ; voir `ESP32/MILESTONE_POST244_RENDER_WORLD_POINTERS.md`. Le code B dispose désormais de **sa propre validation hardware indépendante**, décrite ci-dessus.

## Comportement legacy exact / propriétaires

Dans le moteur desktop `src/Render.c` : `Render_beginLoadMapData` fixe `render->numSprites = render->numMapSprites + MAX_CUSTOM_SPRITES + MAX_DROP_SPRITES` pour allouer son tableau monolithique de `Sprite_t`. Le parseur BSP garde `numTileEvents` comme cardinalité du tableau `tileEvents`. Le raster `Render_renderBSP` réinitialise puis reconstruit une linked-list triée `viewSprites` de `Sprite_t` afin de dessiner les sprites visibles.

Le vrai ESP32 exécute à la place `EspMapRuntime`, `EspMapSpriteTopology`, les overlays natifs et le pipeline d'admission BSP de #244A/#244B. Ces trois membres de `Render_t` ne sont lus ni par le moteur natif normal/trace, ni par ses caches, ni par sa séquence de restauration. **Aucune transposition des structures desktop et aucune nouvelle allocation.**

## Changement strict et contrat

Dans `src/Render.h`, placer **uniquement** `int numSprites`, `int numTileEvents`, `Sprite_t* viewSprites` derrière `#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_BRINGUP_PROBES)`. Desktop et bringup gardent l'ABI de référence. Les champs **actifs** `lineCount/lineRasterCount/nodeCount/nodeRasterCount/spriteCount/spriteRasterCount` ne sont PAS retirés : `esp_native_first_frame.c` et `esp_native_sprite_renderer.c` les mettent à jour et sauvegardent/restaurent les snapshots transactionnels. `numLines`, `spanMode`, `columnScale`, `skipCull` et tous les mappings/palette/live framebuffer restent aussi intacts.

Le guard hôte `native_render_raster_abi_retirement_host.py` valide les trois déclarations préprocesseur et leur usage desktop, scanne les sources et headers natifs pour rejeter toute réintroduction, et garde les assertions précédentes. L'assert ABI normal dans `render_startup_bridge.c` passe de **1308 à 1296 B** (−12 B confirmés sur vrai CYD). Ainsi `CORE used` passe de **2276 à 2264 B**, confirmé sur vrai boot. Pas de changement aux contrôleurs, aux timings, au sprite renderer, au gameplay ni à `PlatformVideo_present`.

## Protocole initial (historique, réalisé sauf ouverture de l'automap)

1. CI du **SHA code B** : tests hôte originaux et garde complétée, builds normal/bringup/trace, suivre 78/78 ; aucun test local prétendu.
2. Flash **normal** `esp32-cyd` depuis **cette branche** : boot `Render=1296 Game=0 Canvas=44 Total=2100`, `RENDERCORE bytes=1296`, `CORE used=2264`, `shapeData=mediaTexels=NULL`, PSRAM=0. Heap8 aux points de comparaison A menu/START/LOAD/EXIT `153184/112904/112092/158028` : observer et consigner les deltas réels, ne pas prédire l'arrondi allocateur.
3. START / Entrance intro, visible CROSS, déplacement/rotation, deux caisses/pickups et flash pulsé, dialogue, porte et HUB EXIT ; vérifier `c3882516`, première frame `71ca7465`, sortie `released=18008 empty=1` / menu `0f2c9fc3`. Fluidité **subjective** vs A et #244B.
4. LOAD slot04 V11 Malwrath : porte 113, copies CROSS `copies=4 accounting=1`, attaque triple projectile204, frappe joueur/mort/drop et EXIT ; vérifier `HEADROOM_OK`, pas de crash/WDT/unsupported.
5. Seulement après PASS : source B gelée, commits docs-only, CI post-doc, repasser la **même PR #245** en Ready for review ; **jamais merger main sans l'utilisateur**.

**Statut B : PASS matériel ciblé au SHA code B ci-dessus ; code gelé, clôture documentaire uniquement. Le PASS hardware A reste distinct et n'est pas utilisé pour revendiquer ce résultat B.**



---

<a id="record-69c65b48b9313e4a"></a>

**Retained source:** `ESP32/MILESTONE_POST244_RENDER_WORLD_POINTERS.md:1`

# Post-#244 — retrait des six pointeurs de monde desktop de Render_t (PASS CYD)

## Real classic CYD — 2 novembre 2026 : PASS fonctionnel, RAM et nervosité

**Code matériel attribué par campagne de flash/branche :** `4aa6eb643e68f81820da5f27dd46e6c9be1baff4` (firmware normal `esp32-cyd` ; le log Serial ne contient pas de SHA binaire embarqué). Source `device-monitor-261102-014011.log` : **1457 lignes** ; utilisateur après test : **« Le jeu est toujours impeccable pour moi :) »**. GitHub Actions du code, avant ce test : [push #41367931341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367931341) et [PR #41367989410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367989410), **SUCCESS 78/78 étapes chacune** (gardes source + tests hôte Render ctor/free, 4096 cycles, admission BSP/CROSS et builds normal/bringup/trace).

**Boot / ownership :** vrai ESP32-D0WD-V3 240 MHz, flash 4 Mo, **PSRAM=0** ; `Engine structs: Render=1308 Game=0 Canvas=44 Total=2112` ; `[RENDERCORE] INIT ... bytes=1308`, `[CORE] READY ... used=2276`. Le layout normal perd exactement **24 octets** par rapport à #244B (Render 1332→1308, core 2300→2276), sans modifier les données PAK (241 entrées), mappings (152 textures/252 sprites, payload 8376 B), framebuffer logique 160×120/38400 B, ni les véritables owners natifs. `shapeData/mediaTexels=0x0` aux frontières observées. La branche conserve #244A admission BSP avant décodage et #244B réutilisation Frame des CROSS.

**RAM matériel, #244B → #245 :** menu initial `heap8 153160→153184` (+24 B), START cache prime `112880→112904` (+24 B), LOAD prime `112068→112092` (+24 B), menu après chaque EXIT `158004→158028` (+24 B) ; largest8 jeu/menu `86004/110580` B, stable. Deux `RAMBUDGET RESERVE ... advisory=HEADROOM_OK` (marges heap8 55560/54748) ; les deltas heap sont des observations hardware, pas une règle d'allocation universelle.

**Parcours START :** prologue/Entrance, BSP source CRC `623f34e4`, arena `14095/c3882516`, première frame `71ca7465` ; caisses 127/56 → ressources, 7 pickups dont Armor Shards, Bullet Clip et Fire Ext, flash blanc 3 pulses avec expiry, dialogues 88/89/79 + reprises opcode19, porte275 quatre frames et fermeture différée, animations déplacement/rotation/strafe, sprites CROSS 141/77, HUB et EXIT sans SAVE. Le protocole mentionnait event60/automap, mais ce journal ne prouve **pas** le parcours event60 ni l'ouverture de l'automap ; ne pas élargir ce PASS.

**Parcours LOAD :** checkpoint slot04 V11/5604 B, restauration exacte `beaeaccc/50e16fe3/e2a9d90a/df419482` (monstres/topologie/positions/activation), `MAPFLASH REUSE HIT rebuild=no` ; porte113, Malwrath sprite322 HP `11→7→3→0`, **trois** ripostes de trois tirs projectile204 intégralement drainées (`MALWRATHPROJECTILE CLEAR` avant chaque `MONSTERRETAL COMMIT`), drop Sm Medkit pris sur tile285, Flak Jacket, secret event15 `+5XP`, EXIT. 101 traces `NATIVESPRITE CROSS copies=4 accounting=1` (index 141/77/324), clipping/near attendu ; le log ne mesure pas physiquement les lectures PAK par groupe CROSS. Trois `NATIVEFRAME BOUNDARY-INLINE` et l'abscisse des projectiles loggée avec l'offset `0x40000000` sont **préexistants/non résolus**, et n'ont pas été attribués au retrait.

**Teardown / sécurité :** **deux** `[RESIDENTRESET] ... released=18008 empty=1`, **deux** `[SYSEXIT] MENU-READY frame=0f2c9fc3 ... saveWrite=no` ; aucun panic, watchdog, overflow, unsupported positif ou save write dans ce fichier. Les comptes `unsupported=0` restent conformes. Pas de SAVE neuf, toutes-cartes, pixel parity exhaustive, audio ni endurance démontrés.

**Performances / ressenti :** 16 `SPRITEORDER.scanUs`, médiane **3066,5 µs** (une première frame froide à 16279 µs) ; 33 frames MOVE médiane **88145 µs**, 16 frames TURN médiane **83977 µs**, 6 frames combat moyenne **95854,5 µs**, 11 frames pickup médiane **93246 µs**. Pour contexte, #244B (autre session/échantillons) MOVE médiane 87670 µs, combat moyenne 96781 µs : **pas de preuve A/B d'accélération/ralentissement causal**. L'utilisateur confirme une nervosité inchangée et un jeu impeccable, levant la réserve UX historique de #243 **pour cette combinaison précise #244+#245**.

**Décision : PASS matériel ciblé fonctionnel+RAM+UX. Code gelé au SHA `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`. Après ce test, aucun changement source autorisé ; seulement documentation puis contrôle diff et CI post-doc avant Ready for review. Merge réservé exclusivement à l'utilisateur.**

## Base et provenance vérifiées

- Base : `main` GitHub après merge #244, SHA exact `2ec2353ddcbc83203a3012d854d25a7c2b6f539f`.
- Branche : `agent/esp32-render-world-pointers-post244`, indépendante de l'ancienne PR #243 fermée sans merge.
- Source du retrait : branche archivée `agent/esp32-render-retire-legacy-world-pointers` au SHA `e7ef6d8b549da2a34a8e9a6c3501285e519625a8` ; réintégration de **16 fichiers source/tests** à leurs blobs Git inchangés. Pour chacun, le blob du nouveau main était encore identique à celui de l'ancienne base `fe3bf6cf005d0f87d534b51daf938c3473b6cdb6` : aucun écrasement des modifications #244.
- L'optimisation #244A admission BSP précoce et #244B mutualisation des quatre frames CROSS reste dans le nouveau main ; **ce cumul est désormais validé sur le vrai CYD au SHA du code indiqué ci-dessus**.

## Frontière propriétaire

Les six pointeurs `Render_t::{nodes,lines,mapSprites,tileEvents,mapByteCode,mapStringsIDs}` sont désormais exclus du layout ESP32 **normal**, mais retenus pour le desktop et l'environnement de probes bringup. Le parser et le runtime natifs utilisent les arènes compactes, overlays et backing PAK ; les mirrors heap desktop n'y ont aucun propriétaire. `nodesLength`, `linesLength`, `numMapSprites`, `mapStringCount` et les réelles tables de mappings encore nécessaires restent. `shapeData` et `mediaTexels` doivent rester NULL ; pas d'allocation/copie carte entière ni nouveau cache.

Le constructeur racine cesse d'écrire ces pointeurs absents, les gardes init/intro/first-frame/release contrôlent le propriétaire effectif, et le cleanup ne libère les anciennes listes qu'en bringup. Le test hôte extrait les véritables fonctions C de construction et cleanup et vérifie l'ABI 32-bit, l'ownership du framebuffer partagé, les cycles de destruction, le comportement des guard et la taille. Aucune modification prévue du chemin sprite #244, des actions joueur, de la temporisation, de `PlatformVideo_present()`, du gameplay/RNG, du save ou de l'audio.

**Signature prévue (confirmée au boot matériel) :** `sizeof(Render_t)=1308` B (vs `1332` B sur #244), `CORE READY used=2276` B (vs 2300, sous les hypothèses de layout constant). Gain de heap8 **mesuré +24 B** aux quatre frontières comparées, détails ci-dessus. L'ancien jalon #243 avait confirmé +24 B de heap8 et fonctionnalité sur sa propre base **sans #244** ; cela ne constitue PAS une preuve pour ce cumul.

## Protocole de validation initial (historique, désormais exécuté)

1. CI : tests hôte d'ABI, ctor, cleanup 4096 cycles, raster, gameplay, ainsi que compilation des trois firmwares `esp32-cyd`, `esp32-cyd-bringup`, sprite-trace. Vérifier le vrai SHA des jobs avant toute revendication PASS.
2. Flasher l'environnement **normal** `esp32-cyd` de cette branche après clean build. Capturer le boot complet : `Render=1308 Game=0 Canvas=44 Total=2112`, `RENDERCORE ... bytes=1308`, `CORE READY used=2276`, PSRAM zéro, PAK 241, `shapeData/mediaTexels=NULL`. Baselines uniquement attendues, non encore observées.
3. START intro/Entrance, rendre des scènes CROSS (4 billboards / 1 accounting), caisses/pickups flash pulsé, dialogues 88/89/79 et event60, portes/automap puis EXIT. Première frame et arène attendues `71ca7465` / `c3882516`. Vérifier la fluidité ressentie **par rapport à #244B**, pas seulement le boot et la RAM.
4. LOAD slot04 V11/Malwrath : porte113, animations CROSS index324, deux ripostes triples projectile204 drainées avant commit, mort/drop/pickup/secret+5XP puis EXIT. Deux `RESIDENTRESET released=18008 empty=1`, menus `0f2c9fc3`, `HEADROOM_OK`, no panic/WDT/unsupported ; vérifier mémoire et absence d'écriture save inattendue.
5. En cas de baisse de nervosité, conserver la réserve UX et faire comparaison contrôlée : captures de `SPRITEORDER.scanUs`, `VIEWANIM FRAME.totalUs`, `MONSTERCOMBAT FRAME`, `PLAYERRES FRAME` dans scènes comparables. Le retrait de 24 B de pointeurs ne prouve à lui seul ni gain ni perte de performance. Après PASS réel et validation du ressenti : code gelé, commits post-test docs-only, puis review-ready. Merge **utilisateur uniquement**.

**État final : code CI 78/78 et hardware CYD PASS du cumul #244+#245 ; aucune compilation locale revendiquée, code gelé, sortie de Draft seulement après CI du commit documentaire.**



---

<a id="record-73d54b537e06dacc"></a>

**Retained source:** `ESP32/MILESTONE_POST245_RENDER_BSP_COUNTERS.md:1`

# PR #246B — quatre comptes BSP desktop hors Render_t natif (PASS matériel ciblé)

## Base et état de A

Base main GitHub vérifiée 3142432f5b6870c5a8579a5cd293f82e39f0fa8f, unique branche agent/esp32-render-retire-legacy-map-header et PR #246. A source 23f57b9758c47990abc1b5df4347ccc6ba0d7daa, préhardware 37539e5c98fca6f359906a9d7c47b4b4720a6495 ; CI [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41492050151) et [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41492107380). **A PASS réel classic CYD normal**, log utilisateur collé le 2 novembre 2026. Render=1256, CORE=2224 B, 0 PSRAM, shapeData/mediaTexels NULL ; heap8 menu/START prime/LOAD prime/EXIT=153236/112956/112144/158080 B, largest8 jeu/menu=86004/110580 B. PAK241, arena Entrance 14095/c3882516, FIRST_FRAME=71ca7465. START intro, caisses/pickups/dialogues88/89/79/reprises, portes/CROSS/HUB/EXIT ; LOAD slot04 V11 état exact FNV beaeaccc/50e16fe3/e2a9d90a/df419482, porte113, Malwrath322 11→7→3→0, deux ripostes triples projectile204 drainées avant dégâts, mort/drop, secret+5XP et EXIT. Deux RESIDENTRESET released=18008 empty=1, deux menus 0f2c9fc3 ; HEADROOM_OK, pas de panic/WDT. L'utilisateur indique une bonne nervosité, non une mesure A/B chronométrique causale. Le SHA n'est pas explicitement signé par le firmware mais la taille boot correspond à A.

## B : propriétaire natif et fail-closed

Les quatre champs Render_t nodesLength, linesLength, numMapSprites, mapStringCount viennent du chargeur/libérateur de graphes BSP desktop. Le runtime ESP32 utilise EspMapRuntime compact et ne leur confie plus les comptes de monde. Source B a6d3b621abc61022f70827fca7c5795362c64529 : déclarations conservées sur desktop/DOOMRPG_ESP32_BRINGUP_PROBES uniquement ; les derniers resets dans EspNativeRenderRuntime_releaseCompatibility et le constructeur sont gardés pour bringup. Tous les propriétaires live, géométrie, sprites CROSS #244, PAK, RNG, gameplay, audio, framebuffer et sauvegarde inchangés. Pas de nouveaux buffers ni de ZIP runtime.

Tests hôtes alignés d9719e4db855ab554f232797cbf81d14e281aeae et 8a3683b96fb798d2cd7afa1c857c910171d2a58f : empreinte constructeur C extrait e72704f0, release runtime C extrait 90894947 ; gardes des quatre champs, vrai destructeur et MENU_MAIN START mockés. Static assert sizeof(Render_t)==1240U ; **−16 B de structure et CORE=2208 B attendus**, mais aucune mesure hardware B et aucune promesse de gain de nervosité.

## Test B à réaliser avant PASS

1. Attendre les CI du **dernier HEAD** B (tests hôte, normal esp32-cyd, bringup, trace). Aucune compilation locale revendiquée.
2. Rester sur la branche agent/esp32-render-retire-legacy-map-header ; dans ESP32/ faire git pull --rebase, vérifier git rev-parse HEAD, puis pio run -e esp32-cyd -t clean et pio run -e esp32-cyd -t upload. Capturer le boot Serial complet et la partie.
3. Attendus non mesurés : Engine structs Render=1240 Game=0 Canvas=44 Total=2044, RENDERCORE INIT bytes=1240, CORE used=2208, shapeData/mediaTexels 0, PSRAM0, mappings152/252, PAK241.
4. START intro→Entrance : FNV 71ca7465, arena c3882516, caisse/pickup flash, dialogues, porte275, CROSS, HUB/EXIT. LOAD V11 slot04 : FNV restaurés beaeaccc/50e16fe3/e2a9d90a/df419482, porte113, Malwrath322 11→7→3→0, projectiles204 triple drainés, drop/pickup/secret+5XP et EXIT.
5. Deux RESIDENTRESET released=18008 empty=1, deux SYSEXIT MENU-READY frame=0f2c9fc3 saveWrite=no, HEADROOM_OK, zéro WDT/panic. Comparer heap8 et sensation de nervosité avec le vrai A, sans comparer causalement des timings de parcours différents.
6. Jusqu'au **PASS matériel B**, PR #246 reste Draft. Après PASS : geler le code, documentation seule, CI post-doc/diff contrôlé, Ready for review et merge par l'utilisateur uniquement.

NATIVEFRAME BOUNDARY-INLINE et positions x décalées dans les logs projectile sont préexistants. Audio, automap-open, SAVE neuf, toutes cartes, endurance et parité pixel exhaustive hors scope.


## Résultat matériel réel — PASS B (2 novembre 2026)

L'utilisateur a flashé le **normal esp32-cyd** à la suite du HEAD préhardware a4dd92552eee3121ab6c8d4277fc89e581fa3dfb, et partagé son log complet dans cette conversation avec le verdict « Visuellement RAS, on continue sur cette branche ! ». **Render_t=1240 B, CORE=2208 B, total structs=2044 B**, PSRAM0, PAK241, shapeData/mediaTexels 0. Heap8 B menu=153240, START prime=112960, LOAD prime=112148, EXIT=158084 (+4 B vs A malgré −16 B objet grâce à l'arrondi de tas) ; largest8 gameplay=86004, menu=110580 ; HEADROOM_OK. FIRST_FRAME 71ca7465, arène c3882516 ; START dialogue 88/89/79, caisses, ressources, porte275, CROSS, EXIT. LOAD slot04 V11 restauré exactement (monsters beaeaccc, topology 50e16fe3, pos e2a9d90a, activation df419482) ; trois séquences Malwrath triple projectile204 complètes avant COMMIT, HP 11→7→3→0, drop Sm Medkit et pickup, secret +5XP, EXIT. Deux RESIDENTRESET released=18008 empty=1, menus FNV 0f2c9fc3, aucun panic/WDT vu. RNG initial non identique à la session A, mais la restauration V11 et l'ordre runtime restent cohérents ; aucun déterminisme cross-boot de nouvelle partie revendiqué.

Le protocole ci-dessus était la **liste de gates préhardware** : il est satisfait pour les scénarios couverts par ce log, et son statut « candidat » historique n'est plus actuel. Aucune preuve sur audio, SAVE neuf, endurance ou parité complète. Le code B est gelé ; la PR **reste Draft uniquement parce que l'utilisateur demande de poursuivre un jalon C sur la même branche**. CI préhardware B : [push #41528336540](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41528336540) et [PR #41528344232](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41528344232), SUCCESS 78/78.



---

<a id="record-8f440c8401cc9cee"></a>

**Retained source:** `ESP32/MILESTONE_POST245_RENDER_MAP_HEADER.md:1`

# Post-#245 — retirer le miroir d'en-tête BSP du shell Render (CANDIDAT)

## Base et périmètre

**Source de vérité :** `main` GitHub après le merge de #245, SHA exact `3142432f5b6870c5a8579a5cd293f82e39f0fa8f`. **Branche :** `agent/esp32-render-retire-legacy-map-header`. **Premier code candidat :** `23f57b9758c47990abc1b5df4347ccc6ba0d7daa`. La PR #245 (code B `4f81d31665e671283181147a34c00ff13b2602a2`) reste le dernier **PASS CYD matériel** de référence avant ce jalon ; son boot `Render=1296`, `CORE used=2264`, PSRAM zéro et sa nervosité inchangée ne prouvent rien du nouveau code.

## Propriété / comportement desktop et runtime natif

`src/Render.c::Render_beginLoadMap` conservait depuis l'architecture desktop/J2ME les champs `Render_t::mapName[MAPNAMESTRLEN]` (16 octets), `mapNameID`, `loadMapID`, `introColor`, `mapSpawnIndex`, `mapSpawnDir` et `mapCameraSpawnIndex`. L'ancien `Render_init` écrivait `mapCameraSpawnIndex=0` et le chargement desktop utilisait `loadMapID` pour le contenu sprite. Aucun de ces membres ne porte le monde ESP32 actuel : le port a un reader `EspBspReader`, une arène compacte `EspMapRuntime` et l'état de spawn et de caméra du joueur natifs.

**Frontière choisie :** supprimer seulement leur duplication dans la structure `Render_t` **normale et trace** ESP32 ; garder tous les membres dans le desktop et `DOOMRPG_ESP32_BRINGUP_PROBES`, sans toucher au parseur original. `src/Render.h` pose deux guards de préprocesseur autour de `mapName` et du groupe de six scalaires, en respectant `unk1` desktop. Le constructeur natif ne référence plus `mapCameraSpawnIndex`. Aucun changement au gameplay/rendering, moteur sprite #244A/B, cache, SD/PAK, save, audio, `PlatformVideo_present()`, `shapeData/mediaTexels` ou pipeline d'allocations. Les compteurs raster natifs, le curseur, la palette et les buffers indispensables restent inchangés.

## Contrats logiciels vérifiables

- `_Static_assert(sizeof(Render_t) == 1256U)` sur firmware normal, soit **−40 B attendus** vs #245B, alignement 32 bits compris. `CORE READY used=2224` est une **prévision**, pas une mesure.
- Le guard `native_render_raster_abi_retirement_host.py` vérifie l'existence des anciens membres desktop et des nouveaux guards desktop/bringup, recherche tout accès `render/rootRender/r` depuis `ESP32/src` et `ESP32/include` et préserve les tests historiques.
- Le test réel extrait `EspNativeEngineRoot_initRender` (constructeur + 4096 cycles + allocation/OOM) et accepte son nouvel FNV **`1e6db3c5`** après retrait de l'affectation morte ; il refuse le retour du champ supprimé.
- Tout échec de tests ou de firmware est corrigé **sur la même branche**. Les trois builds `esp32-cyd`, `esp32-cyd-bringup` et trace doivent rester verts. N'affirmer aucune compilation locale ni PASS hardware tant que non prouvés.

## Protocole hardware — pas encore exécuté

1. Récupérer la branche `agent/esp32-render-retire-legacy-map-header`, effectuer `pio run -e esp32-cyd -t clean`, puis `pio run -e esp32-cyd -t upload` et monitor Serial complet. **Normal** uniquement pour les chiffres RAM ; le bringup modifie les allocations.
2. Au boot, vérifier `Engine structs: Render=1256 Game=0 Canvas=44 Total=2060`, `[RENDERCORE] INIT ... bytes=1256`, `[CORE] READY ... used=2224`, ESP32-D0WD-V3 240 MHz, 4 MB flash, PSRAM zéro, PAK 241, mappings 152 textures/252 sprites, et `shapeData=mediaTexels=0x0` au START/LOAD/EXIT.
3. START intro → Entrance : première frame FNV `71ca7465`, arène `14095/c3882516` ; caisses, pickups/flash pulsé, dialogues, porte275 animée, sprites CROSS avec `copies=4 accounting=1`, HUB et EXIT. Explorer event60 si accessible, sans l'exiger d'un parcours court.
4. LOAD slot04 V11 : exact monster/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 HP11→7→3→0, ripostes projectile204 **drainées avant COMMIT**, drop/pickup, secret +5XP, EXIT. Vérifier **2×** `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=0f2c9fc3 saveWrite=no`, deux `RAMBUDGET ... HEADROOM_OK`, pas de panic/WDT ni unsupported positif.
5. Comparer les heap8 aux références #245B menu **153196**, START prime **112916**, LOAD prime **112104**, EXIT **158040** et le largest8 gameplay **86004** / menu **110580** ; noter les valeurs réelles (pas de bénéfice déduit par simple différence `sizeof`). Ressenti **nervosité** prioritaire ; relever `SPRITEORDER.scanUs`, `VIEWANIM FRAME totalUs` et `MONSTERCOMBAT FRAME totalUs`, sans prétendre à un A/B causal entre parcours non identiques.
6. Si le vrai CYD confirme le code précis, **geler le code**, ajouter seulement les mesures et limites réelles à la documentation, vérifier diff docs-only et les CI post-doc, puis rendre l'unique PR Ready for review. **L'utilisateur merge lui-même.**

**Statut actuel : CANDIDAT, CI et test matériel non encore acquis.** Trois diagnostics `NATIVEFRAME BOUNDARY-INLINE` et l'offset x affiché des projectiles sont des témoins préexistants ; ne pas attribuer un éventuel diagnostic à ce retrait sans démonstration. Audio, ouverture automap, toute carte, SAVE neuf et endurance restent hors du PASS ciblé.



---

<a id="record-9e8bda60d4192c32"></a>

**Retained source:** `ESP32/MILESTONE_POST245_RENDER_RASTER_RESIDUE.md:1`

# PR #246C — retirer les ultimes résidus raster desktop évidents de Render_t (PASS MATÉRIEL — CODE GELÉ)

## Lignée et source de vérité

Repo Kharn27/DoomRPG-RE, **main exact** au début de #246 : \`3142432f5b6870c5a8579a5cd293f82e39f0fa8f\`. **Même** branche \`agent/esp32-render-retire-legacy-map-header\`, **même PR #246**. A (en-tête BSP) et B (quatre compteurs BSP desktop) ont passé le vrai classic CYD normal \`esp32-cyd\`. B code de départ à la fermeture : \`a4dd92552eee3121ab6c8d4277fc89e581fa3dfb\` ; commit de documentation PASS B \`c988ff2e0d4d90330a8435d0c7a9f11597ed644e\`. CI B [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41528336540) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41528344232) SUCCESS.

Le vrai log B du 2 novembre rapporte Render=1240, CORE used=2208, heap8 menu/START prime/LOAD prime/EXIT **153240/112960/112148/158084**, largest8 gameplay/menu **86004/110580**. START intro/Entrance, trois dialogues, portes/CROSS/ressources et EXIT. LOAD slot04 V11 exact, trois ripostes triple projectiles Malwrath204 avec ordonnancement intact avant dégâts, mort/drop/secret et EXIT ; deux RESIDENTRESET released=18008 empty=1, deux menus 0f2c9fc3, shapeData/mediaTexels NULL, HEADROOM_OK. Retour utilisateur « Visuellement RAS ». Aucune mesure causale de nervosité ou test audio/SAVE neuf/endurance.

## Frontière C

- \`src/Render.h\` : quatre membres de raster **uniquement desktop** derrière \`#ifndef DOOMRPG_ESP32\` : \`floorTex\`, \`ceilingTex\` (matériaux chargés par \`Render_beginLoadMapData\` desktop), \`damageBlend\` (effet de sprite/arme desktop), \`animFrameTime\` (horloge desktop BSP/sprites). Le champ inconnu \`unk3\` reste lui-même gardé desktop. Original \`src/Render.c\` et ses opérations gardés inchangés.
- \`ESP32/src/engine_stubs.c\` : constructeur \`EspNativeEngineRoot_initRender\` supprime les écritures \`ceilingTex/floorTex/animFrameTime\`, déjà redondantes avec le \`SDL_memset\`. \`damageBlend\` était sans écriture native. Process root, allocations, audio, palettes et autres initialisations ne bougent pas.
- Test source strict \`native_render_raster_abi_retirement_host.py\` : vérifie déclaration desktop, conservation des champs natifs réellement utilisés et absence de référence de ces quatre champs dans tous les fichiers natifs; l'ABI/guard \`unk3\` historique et les trois assertions de taille sont mis à jour. \`native_render_init_retirement_host.py\` exécute le constructeur exact 4096 fois ; fingerprint source C extrait \`c0b5cbfc\`, OOM, instance préallouée et allocation directe.
- \`_Static_assert(sizeof(Render_t)==1228U)\` sur CYD normal/trace : **−12 B de structure** vs B ; taille mémoire réellement allouée et heap8 à mesurer. \`CORE used=2196 B\` est un calcul attendu, **pas une observation**. Aucun nouveau cache, aucune lecture ZIP, aucune dépendance map-wide.

**Commits code/fixture** : \`272b6c0bb2f764b0938395250dbe865a94f7d730\` ; corrections test \`09631ff87a2a07a28808c9194292e7550c295bf0\`, \`7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b\`. CI push C [#41540422502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540422502) **SUCCESS 78/78**, incluant normal/bringup/trace + hôtes. CI après docs à vérifier aussi. Les échecs initiaux de deux CI C portaient sur deux anciennes assertions hôtes (guard \`unk3\` et taille \`1240U\`), corrigées avant ce PASS logiciel.

## Protocole de validation normal CYD

1. Rester sur \`agent/esp32-render-retire-legacy-map-header\`, aucune PR neuve. Vérifier \`git rev-parse HEAD\` et la CI du dernier HEAD C. Depuis \`ESP32/\` : \`pio run -e esp32-cyd -t clean\` puis \`pio run -e esp32-cyd -t upload\`, enregistrer log Serial complet à 115200.
2. Attendu boot : \`Engine structs: Render=1228 Game=0 Canvas=44 Total=2032\`, \`RENDERCORE INIT bytes=1228\`, \`CORE READY used=2196\`, PSRAM0, PAK241, mappings 152/252 et \`shapeData/mediaTexels=NULL\`. **Non encore mesuré.**
3. START intro/Entrance : \`MAPRT arena=14095 FNV=c3882516\`, \`FIRST_FRAME=71ca7465\`, caisse/pickups avec flash pulsé, dialogues88/89/79 et reprise opcode19, porte275 puis fermeture après tour, CROSS, HUB/EXIT.
4. LOAD slot04 V11 : monstres/topologie/position/activation \`beaeaccc/50e16fe3/e2a9d90a/df419482\`, porte113, Malwrath322 11→7→3→0, projectiles204 triples drainés **avant** dégâts, drop/pickup, secret +5XP, HUB/EXIT.
5. Deux \`RESIDENTRESET released=18008 empty=1\`, deux \`SYSEXIT MENU-READY frame=0f2c9fc3\`, HEADROOM_OK et aucun WDT/panic. Comparer heap8 réel et largest8 avec B ci-dessus, mais ne pas déduire un gain de vitesse à partir de trajets non identiques ; recueillir le ressenti visuel/rythme.
6. **C non PASS sans nouveau log sur CYD**. Après PASS, ne faire que la documentation de clôture, contrôler CI post-doc et diff code-free, mettre la même PR #246 review-ready, laisser le merge à l'utilisateur. Diagnostics NATIVEFRAME BOUNDARY-INLINE et x=0x40000000 du projectile persistent hors périmètre.

**Statut de ce protocole avant hardware : C CI PASS, matériel encore non testé. Résultat matériel après exécution : voir clôture ci-dessous.**

## Clôture après vrai classic CYD normal — PASS C (3 novembre 2026)

L'utilisateur a flashé le candidat C testé au HEAD `31503d6047f9b31ab1e381af29e2a84728c3a86d` (code depuis `7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b`) et fourni le long log Serial normal. Retour : **« Toujours impeccable !!! on va pouvoir merger si c'est ok pour toi »**. Aucun changement de code nécessaire suite au test.

Mesures prouvées : **Render=1228 Game=0 Canvas=44 Total=2032 B ; CORE used=2196 B**, contre B Render=1240, CORE=2208 (−12 B natifs). Heap8 C menu **153264**, START prime **112984**, LOAD prime **112172**, EXIT **158108** (+24 B à chaque point vs B **153240/112960/112148/158084**), largest8 game/menu **86004/110580** inchangé, **HEADROOM_OK** deux fois, PAK 241, PSRAM0, `shapeData/mediaTexels=NULL`. `FIRST_FRAME=71ca7465`, BSP arena **14095 B / c3882516**.

**START** : intro et disposer sans fuite, Entrance, caisses et drops de caisses dépendant du RNG, pickups avec flash blanc qui expire, dialogues événements **88, 89, 84, 79** avec reprise native **opcode19**, mouvement et rotation animés, porte275 fermeture différée après tour, CROSS `copies=4 accounting=1`, collecte Fire Ext avec dialogue d'aide standalone, HUB puis EXIT. **LOAD slot04 V11** : sauvegarde 5604 B lue, FNV monstre/topologie/position/activation **beaeaccc/50e16fe3/e2a9d90a/df419482** rétablis, porte113, Malwrath322 inflige trois séquences triples projectile204 terminées et drainées **avant les commits retaliation** ; HP monstre **11→7→3→0**, décès native et XP6. `MONSTERCOMBAT dropMaterialize=none` et pas de drop dans **cette** séquence RNG (le drop medkit B n'est pas attendu pour C). Secret event15 +5XP, HUB et EXIT.

**Deux** `RESIDENTRESET released=18008 before=1/1/1/1/1/1/1 after=0/0/0/0/0/0/0 empty=1`, **deux** `SYSEXIT MENU-READY frame=0f2c9fc3 session=off resident=empty saveWrite=no`, aucun panic/WDT. Aucun conflit de layout/rendu détecté sur les scénarios, user confirme l'excellent ressenti. `NATIVEFRAME BOUNDARY-INLINE` et trace x=1073743664 des projectiles sont des diagnostics préexistants, non nouveaux. Pas de test sonore (backend silent), SAVE neuf, toutes cartes ou endurance ; aucune accélération causale affirmée à partir de cette seule session.

**CI HEAD testé** : [push 41540821024](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540821024) et [PR 41540830861](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540830861), **SUCCESS 78/78** chacune. **Code C gelé** : les modifications post-hardware sont limitées à ce rapport, `ESP32/PORTING_STATUS.md` et `ESP32/DOCUMENTATION.md`. Vérifier les CI de clôture puis passer PR #246 **Ready for review**, ne pas merger (l'utilisateur merge lui-même).



---

<a id="record-2a05a3d517643eb8"></a>

**Retained source:** `ESP32/MILESTONE_PR235_RENDER_SPAN_PALETTE.md:1`

# PR #235 — Jalon B : retrait des palettes de span desktop, PASS CYD

Date de validation : 27 octobre 2026.
Branche : `agent/esp32-render-retire-tmpline`.
Base exacte : `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242` (PR #234 mergée).
[PR #235](https://github.com/Kharn27/DoomRPG-RE/pull/235).
**Code B matériellement éprouvé sur classic CYD, firmware normal `esp32-cyd` : `ff28238ad441fa6dafc307c326fdd59680f80332`.**
L'attribution au commit provient du workflow de flash/branche ; les logs Serial ne contiennent pas de SHA embarqué.
CI code B : [push #40560076246](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560076246) et [PR #40560086753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560086753) SUCCESS (gardes hôte, différentiel géométrique et trois variantes de firmware).

## Frontière B

Dans `src/Render.h`, `Render_t::spanPalettes` et `Render_t::newSpanPalette[16]` sont conservés par le moteur desktop, mais absents lorsque `DOOMRPG_ESP32` est défini. Les anciens `Render_SpanMode*` appartiennent au moteur desktop `src/Render.c` exclu de la cible CYD. Le renderer natif ne doit pas réintroduire ces champs ; garde hôte supplémentaire dans `ESP32/test/native_render_raster_abi_retirement_host.py`. `ESP32/src/render_startup_bridge.c` impose `sizeof(Render_t)==1464` pour le firmware normal, contre `1500` à l'issue du jalon A. Aucun changement de la logique de palettes native, des pixels volontaires, du framebuffer, du renderer sprites, du BSP, des assets PAK, de la SD, du gameplay, du RNG ou des SAVEs.

## Campagne matérielle : START → INTRO → Entrance → EXIT

Au boot : `ESP32-D0WD-V3`, flash 4 MB, **PSRAM=0**, `Engine structs: Render=1464 Game=0 Canvas=44 Total=2268`, `[RENDERCORE] INIT bytes=1464`. Frame menu initiale `0f2c9fc3`. Prologue `ade0195d`, `INTRODISP recovered=34056`, BSP `/intro.bsp` 21823 B CRC `623f34e4`, arène native `14095/c3882516`, première frame **`71ca7465`** (8 murs/4430 pixels). Déplacements, rotations et strafe testés ; caisse127 transformée en Armor Shard, armure `0→4→8→12`. Dialogue événement 88 (opcode8), continuation opcode19 `stateMutation=1`, second dialogue annulé sans mutation. Porte275 : ouverture en 4 frames, fermeture différée HOLD/RELEASE après tour monstre. Caisse56 transformée en Rocket récupérée tile867, `ammo3=1`. `DIALOGCHAIN OWNER-RELEASE recovered=1144`. EXIT sans SAVE : **`RESIDENTRESET 141928→159936 released=18008 empty=1`**, menu **`0f2c9fc3`**, `ALIVE heap8=159936 largest8=110580`.

## Campagne matérielle : LOAD V11 slot04 → Malwrath → EXIT

Slot04 `5604 B`, checkpoint complet/restauré : 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation 13→14 par porte113. Porte113 ouverte 4 frames puis fermée HOLD/RELEASE après tour monstre. Sprite324 : `copies=4`, `draws=4→2→0`, clipping et near-boundary observés. Malwrath322 HP **`11→6→2→0`** sous deux tirs shotgun et un tir pistolet, `death4→corpse2`. Deux ripostes de trois projectiles204 chacune, avec `MALWRATHPROJECTILE CLEAR` avant chaque `MONSTERRETAL COMMIT` ; joueur HP **`34→27→20`**, armure **`23→16→9`** avant récupération. Drop Health Vial tile284 (`20→24 HP`), Bullet Clips sprite324 tile317 (ammo pistolet `15→25`), Flak Jacket tile253 (armure `9→23`), portes secrètes112/111 `+5XP`. EXIT sans SAVE : **`RESIDENTRESET 141928→159936 released=18008 empty=1`**, menu `0f2c9fc3`, `ALIVE heap8=159936 largest8=110580`.

## RAM comparée à la campagne A, limites

Aux checkpoints comparables : `heap8` gameplay `113972→113988` (**+16 B**), menu post-EXIT `159908→159936` (**+28 B**), plus gros blocs inchangés à 86004 B en gameplay et 110580 B au menu. Au boot, `Heap8=249684`. La réduction structurelle est de 36 B, mais **ne pas attribuer automatiquement les variations d'allocateur 16/28 B aux seuls champs supprimés**. `shapeData=mediaTexels=NULL` à START, READY et cleanup. Aucun panic, `WORLD_POST fail` ni `RNG_REPLAY_DIVERGED` dans les extraits. `NATIVEFRAME BOUNDARY-INLINE` et `MALWRATHPROJECTILE.pos.x - NATIVESPRITE TRANSIENT.pos.x = 0x40000000` persistent, non diagnostiqués et hors scope. Pas de fingerprint SHA embarqué, SAVE neuf, test d'endurance, toutes cartes, équivalence pixels exhaustive ni mesure A/B contrôlée.

**Décision : PASS matériel ciblé du code B `ff28238ad...` ; code gelé. Après le PASS, seuls commits docs-only autorisés avant fusion ; vérifier le diff et la CI post-doc. Merge dans main uniquement par l'utilisateur.**



---

<a id="record-84f383d9178e3654"></a>

**Retained source:** `ESP32/MILESTONE_PR235_RENDER_TMLINE.md:1`

# PR #235 — jalon A : PASS CYD (27 octobre 2026)

Branche : agent/esp32-render-retire-tmpline
Base main : 47466adb879c2e4be0965fd0e62de0bf1b6fb242
Code A testé : 89f22d69a2e4e7d4f6b08bde14f8c8564357ff62
PR : https://github.com/Kharn27/DoomRPG-RE/pull/235

CI push #40547512112 et PR #40547636830 : SUCCESS (gardes hôte, géométrie différentielle 10 000 cas, builds normal/bringup/trace). Attribution du code testé par branche et flash ; les logs Serial ne contiennent pas de fingerprint de SHA.

Frontière : Render_t::tmpLine devient desktop-only, sauf fixture explicite de géométrie host. La transaction du renderer sprites n'en sauvegarde, restaure ou compare plus de copie ; segments de clipping/projection locaux inchangés. Render_t firmware normal : 1532 → 1500 octets (assert de compilation). Scratch sprites : -32 octets, borne <=740 octets. Aucune modification de Render.c desktop, PAK, RNG, SD, SAVE, moteur gameplay ou présentation.

START → INTRO → Entrance → EXIT : intro ade0195d, INTRODISP recovered=34056, BSP /intro.bsp CRC623f34e4, arena 14095/c3882516, FIRST_FRAME=71ca7465 (8 walls, 4430 pixels). MOVE, TURN, STRAFE, caisse127 transformée puis trois Armor Shards 0→4→8→12, dialogue88 EV_DIALOG(8) suivi de EV_NEXTSTATE(19) stateMutation=1, deuxième dialogue annulé sans mutation, porte275 quatre frames et fermeture différée HOLD/RELEASE. EXIT sans SAVE ; DIALOGCHAIN recovered=1144 ; RESIDENTRESET released=18008 empty=1 ; menu 0f2c9fc3.

LOAD slot04 V11 → Malwrath → EXIT : fichier 5604 B, 30 monstres beaeaccc, topologie 50e16fe3, positions e2a9d90a, activation 13→14 à la porte113. Sprite324 copies=4, draws 4→2→0, clipping cohérent à l'approche. Porte113 quatre frames et fermeture HOLD/RELEASE. Deux ripostes de trois projectiles 204 chacune, drainés avant MONSTERRETAL COMMIT ; joueur HP34→27→21 et armure23→16→10. Deux tirs shotgun Malwrath HP11→7→0, death4→corpse2, drop Armor Shard tile285 ramassé, Flak Jacket tile253, secret portes112/111 +5XP. EXIT sans SAVE ; RESIDENTRESET released=18008 empty=1 ; menu 0f2c9fc3.

Heap8 gameplay stable 113972 B, largest=86004 ; menu post-EXIT 159908 B, largest=110580, soit +36 B libres par rapport aux checkpoints comparables de PR #234. shapeData=mediaTexels=NULL aux frontières observées. Aucun panic, WORLD_POST fail ni divergence RNG visible.

Limites : BOUNDARY-INLINE et abscisses MALWRATHPROJECTILE supérieures de 0x40000000 à NATIVESPRITE TRANSIENT persistent, non diagnostiquées ici. Pas de test toutes cartes, endurance, SAVE neuf, parité pixels globale, A/B de performance ni SHA embarqué.

Décision : PASS matériel ciblé A, code gelé au 89f22d69. Documentation-only après PASS, vérification CI post-doc, puis jalon B distinct sur la même branche ; jamais de merge dans main par l'agent.



---

<a id="record-20da242f9a6962c8"></a>

**Retained source:** `ESP32/MILESTONE_PR236_RENDER_DESKTOP_HANDLES.md:1`

# PR #236 — Jalon A : retrait des handles Render desktop, PASS matériel classic CYD

Date : 27 octobre 2026. Branche : `agent/esp32-render-retire-desktop-handles`, PR [#236](https://github.com/Kharn27/DoomRPG-RE/pull/236). Base exacte : `main=3635b17fbab573ac67343034c1cdbb8408244623` après merge #235. **SHA final du code testé : `5a90de29184f0cf28ce88d2cdecc6618d6b886c3`**, attribution par branche et procédure de flash ; les logs Serial ne portent aucun SHA/fingerprint firmware. Commit A initial `035ced88d894e09a7cb935f837e6b4bf9dac7426`, suivi du correctif tests-only `5a90de29` (voir CI).

## Frontière retirée

`Render_t::spanFunction` (pointeur de callback du raster span desktop) et `Render_t::piDIB` (texture SDL de présentation desktop) sont **desktop-only**, masqués sous `DOOMRPG_ESP32` dans `src/Render.h`. L'ESP32 partage déjà l'unique framebuffer RGB565 `PlatformVideo` 160×120 (38 400 B). Le startup natif n'initialise/n'inspecte plus de `piDIB`, le destructor privé n'appelle plus `SDL_DestroyTexture(render->piDIB)`. La garde hôte `native_render_raster_abi_retirement_host.py` interdit l'accès natif à ces champs. Les tests des corps privés startup/free restent épinglés sur les nouvelles empreintes FNV (`0ca067c4` et `6ebb123a`), leurs fixtures n'allouent ni ne détruisent une fausse texture SDL. Le corps de cleanup runtime `Render_freeRuntime` n'a pas changé (`8042d34c`). **`Render_t: 1464→1456 B`**, statiquement vérifié et confirmé au boot réel : `Game=0 Canvas=44 Total=2260`, `[RENDERCORE] INIT bytes=1456`.

CI sur le commit initial `035ced88` en échec **avant build** : oracle hôte startup encore figé sur l'ancien corps `f6343a76` ; correction ciblée tests-only `5a90de29`, sans retoucher le code de production. Après correctif : [push #40566333068](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566333068) et [PR #40566344525](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566344525) **SUCCESS**, hôte et firmwares normal/bringup/trace.

## START → INTRO → Entrance → EXIT

Boot `ESP32-D0WD-V3`, flash 4 MB, PSRAM 0 ; `Render=1456 Game=0 Canvas=44 Total=2260`. Shared FB `160×120, pitch320, 38400 B`. Menu `0f2c9fc3`. Intro `ade0195d`, disposal `recovered=34056`. BSP `/intro.bsp`, CRC `623f34e4`, arène `14095/c3882516`, première frame `71ca7465` (8 murs / 4430 pixels). MOVE/strafe/rotation, caisse127→Armor Shard, armure `0→4→8→12`; dialogue88 et dialogue89 `EV_DIALOG(8)→EV_NEXTSTATE(19)` avec `stateMutation=1`. Porte275 ouverture 4 frames, fermeture différée `HOLD/RELEASE` après monster turn. Caisse56→Rocket et récupération ammo3 `0→1`. EXIT sans SAVE, journal dialogue `OWNER-RELEASE recovered=1144`, `RESIDENTRESET heap8=141944→159952 released=18008 empty=1`, menu `0f2c9fc3`, `ALIVE heap8=159952 largest8=110580`.

## LOAD slot04 V11 → Malwrath → EXIT

Checkpoint `5604 B` : 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `13→14` après porte113. Sprite324 quatre copies, `draws=4→2→0` en fonction du clipping/near. Malwrath322 `HP 11→6→2→0` (shotgun×2 puis pistolet) ; deux ripostes chacune de trois projectiles204, `MALWRATHPROJECTILE CLEAR` strictement avant `MONSTERRETAL COMMIT`. Joueur `HP 34→27→20`, armure `23→16→9`; drop Health Vial tile284 récupéré `20→24 HP`, Flak Jacket tile253 `9→23`, secret portes112/111 `+5XP`. Porte113 ouverte en 4 frames puis fermée `HOLD/RELEASE`. EXIT sans SAVE : `RESIDENTRESET 141944→159952 released=18008 empty=1`, `MAINOPAQUE finalFNV=0f2c9fc3`, `ALIVE heap8=159952 largest8=110580`.

## Comparaison / limites

Heap8 gameplay hors journal `113988→114004` (**+16 B libres** vs #235B), menu post-EXIT `159936→159952` (**+16 B**), plus gros blocs inchangés `86004/110580`. Réduction du sizeof de 8 B mais ne pas attribuer mécaniquement les écarts de malloc au seul champ. `shapeData=mediaTexels=NULL` aux frontières logguées ; aucun panic, `WORLD_POST fail` ni `RNG_REPLAY_DIVERGED` observé. Le fallback `NATIVEFRAME BOUNDARY-INLINE` et l'écart `MALWRATHPROJECTILE.pos.x - NATIVESPRITE TRANSIENT.pos.x = 0x40000000` persistent, **non diagnostiqués**. Pas de SAVE neuf, endurance, toutes cartes, parité pixels exhaustive, fingerprint du firmware, A/B vitesse ou test de fatal teardown matériel.

**Verdict : PASS ciblé du code A `5a90de291...`. Geler le code A ; présent commit de clôture documentation seule, vérifier diff et CI post-doc. Puis créer un jalon B *distinct* sur la même branche et demander une nouvelle validation CYD. PR #236 reste draft jusqu'au PASS B ; merge uniquement utilisateur.**



---

<a id="record-aad0a7ef239d3f3a"></a>

**Retained source:** `ESP32/MILESTONE_PR236_RENDER_RASTER_FLAGS.md:1`

# PR #236 — Jalon B : 7 flags desktop retirés, cache leaf BSP natif, PASS CYD ciblé

## Mise à jour finale — 28 octobre 2026 : performance restaurée, PASS ciblé

**Cette mise à jour supplante les anciennes conclusions « performance NON VALIDÉE / DRAFT » plus bas, qui décrivent les essais historiques avant correction.** Version de code réellement flashée et testée sur le classic CYD `esp32-cyd` : `b21b4c651f517749964fbedec316a8020d2f0a85` ; absence de SHA binaire embarqué (attribution par démarche de flash). Base main `3635b17fbab573ac67343034c1cdbb8408244623`. CI code : push [#40609389808](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609389808) et PR [#40609395639](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609395639), SUCCESS 75 étapes chacun.

### Diagnostic confirmé et modification permanente

Le probe `eab4252` décomposait `[SPRITEORDER]` : LOAD slot04 `records=344 hidden=76 queried=268`, `recordUs≈23500`, `leafUs≈13400`, `postScanUs≈17080` (deuxième scan automap), `orderUs≈54600`. Chaque frame recalculait par traversées de nœuds BSP les feuilles des **sprites source immuables** ; la lenteur n'était pas expliquée par les quelques lectures brutes flash (`~0,25 ms` après warm). Aucun lien causal direct n'a été démontré avec le retrait des sept flags `Render_t`.

Le code `f49194f` conserve la règle de visibilité existante mais introduit dans `esp_native_bsp_visibility.c` un petit sidecar BSS de 2048 B : un ID de feuille `uint16_t` par sprite source pour 1024 sprites max, initialisation lazy et invalidation sur arène/FNV, nombre de nœuds, nombre de sprites. Pour plus de 1024 sprites, l'ancien parcours est toujours utilisé ; données corrompues restent fail-closed. Les overlays world/monster, la pose, les bitsets BSP visibles et la publication automap sont **lus à chaque passage**, jamais figés dans le cache. `b21b4c6` ajoute un fixture hôte exécutant le vrai chemin BSP sur mini-arbre, contrôle visibilité, hit, invalidation, oversize, fail-closed. Pas de ZIP runtime, `shapeData/mediaTexels`, heap alloué par frame ni PSRAM. Le coût BSS fait diminuer la heap libre d'environ 2064 B au boot, plus gros bloc stable.

### Résultats sur CYD (même sauvegarde slot04)

| Phase/mesure | Avant cache, `eab4252` | Cache, `b21b4c6` | Lecture |
| --- | ---: | ---: | --- |
| `[SPRITEORDER] leafUs` warm | 13405 µs | 460 µs | −96,6 % |
| `postScanUs` warm | 17058 µs | 349 µs | −98,0 % |
| `orderUs` warm | 54605 µs | 17469 µs | −68,0 % |
| `ENGINECACHE SMALL-WARM spriteUs` | 79188 µs | 41957 µs | −47,0 % |
| `ENGINECACHE LARGE-WARM spriteUs` | 75565 µs | 37950 µs | −49,8 % |
| `ENGINECACHE LARGE-WARM totalUs` | 122638 µs | 85205 µs | −30,5 % |
| `VIEWANIM` première avance | 139697 µs | 91560 µs | −34,5 % |

Les deux binaires **ont le même type de sondes chronométrées** ; le chiffre absolu inclut la sérialisation de `[SPRITEORDER]` dans le chemin rendu, donc ne pas extrapoler ces mesures à une version sans diagnostics. Le vrai contraste est confirmé par le ressenti « pas l'air mal par contre là ». Les tirs n'emploient pas forcément la même arme entre les deux runs et ne constituent donc pas une comparaison contrôlée de vitesse combat. `worldUs≈25 ms` LARGE-WARM stable. `frameFNV=92d59b31` (warm de cette session, déjà observé sur une autre campagne de LOAD selon l'animation) n'est pas identique au warm `6f93d442` précédent ; `SMALL-COLD frame=f60b7166` contre `8c4fd719` : **ne pas revendiquer une égalité image pixel-à-pixel intersessions**, aucun artefact visuel signalé. `MAPRT arenaFNV=c3882516`, `monsters=beaeaccc`, `topology=50e16fe3`, `positions=e2a9d90a`, menu `0f2c9fc3` stables.

**Scénario matériel PASS ciblé :** LOAD V11 slot04 5604B, 344 sprites, 30 monstres et restore exact, cache SMALL/LARGE/final, changement d'arme via HUD, avance et rotation, ouverture/fermeture animée porte113 `HOLD/RELEASE`, Malwrath322 activé après ouverture, attaques triple projectile204 CLEAR avant COMMIT, tirs joueur, mort et loot dynamique, mouvement sur drop et pickup Health Vial, Flak Jacket, secret 112/111 +5 XP, HUB/inventaire, EXIT sans save, `RESIDENTRESET heap8=139900→157908 released=18008 empty=1`, `[SYSEXIT] MENU-READY frame=0f2c9fc3`. Heap8 gameplay `111972`, largest8 `86004`, `RAMBUDGET HEADROOM_OK`, menu post-reset `157908`, `shapeData/mediaTexels=0`. Pas de crash, fuite ou mutation anormale visible.

**Décision actualisée :** PASS fonctionnel + gain performance matériel contrôlé sur slot04, **merge-ready après commits docs-only et revue** ; aucun merge vers main par l'agent. Limites : tests d'autres maps, nouvelles sauvegardes, endurance prolongée, comparaison binaire FNV et parité pixel déterministe ne sont pas couverts. Garder les sondes bornées dans le code testé pour ce jalon ; leur retrait demande une nouvelle campagne CYD. Les anciennes recommandations B/A plus bas restent uniquement la trace historique du diagnostic.

---

Date : 27 octobre 2026. PR [#236](https://github.com/Kharn27/DoomRPG-RE/pull/236), branche `agent/esp32-render-retire-desktop-handles`; base `main=3635b17fbab573ac67343034c1cdbb8408244623`. Code B flashé par l'utilisateur : `5efbf3966f06d18ebdac761945e84e53e48131c6` selon la branche/version demandée, pas de SHA binaire dans les logs. Code A précédent testé : `5a90de29184f0cf28ce88d2cdecc6618d6b886c3`; documentation A : `9a11ae92b8583575b67282ca94f021d5bbff22a3`.

## Frontière du code B

Sept champs utilisés seulement par l'ancien moteur desktop passent sous `#ifndef DOOMRPG_ESP32` dans `src/Render.h` : `skipStretch`, `unk4`, `skipBSP`, `skipLines`, `unk5`, `skipSprites`, `skipViewNudge`. `skipCull` demeure dans `Render_t` natif, consommé par `ESP32/src/esp_native_first_frame.c`. `spanMode`, nécessaire à la visibilité BSP/sprites, est intact. Sept écritures à zéro dans le constructeur natif sont supprimées, sans altérer `SDL_memset(render,0,sizeof(Render_t))`. `sizeof(Render_t)` attendu 1428, vérifié en compilation et sur CYD, contre 1456 pour A ; `Game=0 Canvas=44 Total=2232`. Le desktop conserve sa structure. Garde hôte interdisant sept références natives, FNV du constructeur ré-épinglé à `09ca8937`. Diff du code B limité à `src/Render.h`, `ESP32/src/engine_stubs.c`, `ESP32/src/render_startup_bridge.c`, `ESP32/test/native_render_init_retirement_host.py` et `ESP32/test/native_render_raster_abi_retirement_host.py`. Ni `esp_native_sprite_renderer.c` ni `esp_native_gameplay_frame.c` modifiés.

CI code B [push #40576934369](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576934369) et [PR #40576943390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576943390) : **SUCCESS** (tests hôte, normal, bringup, trace).

## Témoignage matériel — fonctionnel PASS

Vrai classic CYD, 4 MB flash, PSRAM 0, profil `esp32-cyd` normal. Boot `Render=1428 Game=0 Canvas=44 Total=2232`, `[RENDERCORE] INIT bytes=1428`, framebuffer partagé 160×120×RGB565 38400 B, `shapeData/mediaTexels=NULL` aux frontières. Entrée START / intro `ade0195d`, disposal `recovered=34056`, BSP `crc=623f34e4`, arène `14095/c3882516`, première frame `71ca7465` (8 murs, 4430 pixels). Caisse127 : `BREAK_REMOVE`, non explosive ; tirage différent de A (`CORERNG tableFNV fbefe05e` vs `b3392759` dans le boot A), pas de raison d'exiger un Armor Shard. Dialogue88 `EV_DIALOG(8)` → `EV_NEXTSTATE(19)`, stateMutation=1 ; dialogue89 via BACK avec `stateMutation=no`. Déplacements/rotations/strafe, deux Armor Shards (tiles839/838), porte275 ouverture 4 frames, fermeture `HOLD/RELEASE` après monster turn, caisse56 → Armor Shard ramassée. EXIT sans save : `[DIALOGCHAIN] OWNER-RELEASE recovered=1144`, `[RESIDENTRESET] 141972→159980 released=18008 empty=1`, menu `0f2c9fc3` stable. Fermeture intermédiaire du HUB inventaire `exactHud=NO`, `worldRedraw=yes`, pas de panne observée mais noter comme limite.

LOAD V11 slot04 : 5604 B, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation13→14 à la porte113, sprite324 copies4, clipping draws4→2→0. Malwrath322 HP 11→8→4→0 ; deux ripostes de 3 projectiles204 chaque fois CLEAR avant `MONSTERRETAL COMMIT`, joueur HP34→30→25 armor23→19→14, drop Health Vial au tile284 puis HP25→29, Flak Jacket armor14→23 au tile253, secret 112/111 +5 XP. EXIT sans save : second `[RESIDENTRESET] 141972→159980 released=18008 empty=1`, `[SYSEXIT] MENU-READY frame=0f2c9fc3`. Heap8 `114044/largest86004` en gameplay, `159980/largest110580` au menu, +40/+28 B libres versus code A. Aucun crash, allocation map-wide, RNG replay mismatch ou reset partiel visible.

## Performance — NON VALIDÉE, alerte ouverte

L'utilisateur rapporte gameplay moins nerveux. Comparaison basée sur les logs CYD A (campagne précédente) et B (actuelle), **pas** sur un benchmark A/B alterné avec répétitions. Quelques témoins :

| Scène et phase | A (µs) | B (µs) | Note |
| --- | ---: | ---: | --- |
| START première translation | 111465 | 136046 | +22 % |
| START première rotation (2 intermédiaires) | 204088 | 252335 | +24 % |
| LOAD première translation | 93858 | 116296 | +24 % |
| LOAD `ENGINECACHE SMALL-WARM` world | 35132 | 35481 | stable |
| LOAD `ENGINECACHE SMALL-WARM` sprites | 37952 | 71700 | +89 % |
| LOAD `ENGINECACHE SMALL-WARM` total | 88177 | 122265 | +39 % |
| LOAD `ENGINECACHE LARGE-WARM` world | 24471 | 24939 | stable |
| LOAD `ENGINECACHE LARGE-WARM` sprites | 34117 | 67693 | +98 % |
| LOAD `ENGINECACHE LARGE-WARM` total | 70522 | 104583 | +48 % |
| LOAD premier tir Malwrath total | 133351 | 164771 | +24 % |
| LOAD premier tir Malwrath sprites | 45715 | 79133 | +73 % |

Parité témoins LOAD warm : `frame=6f93d442` dans A et B ; lecture LARGE-WARM `physical 18/30744B (A)` versus `19/30776B (B)`. `world`, `hud`, `present` similaires ; surcoût concentré sur `EspNativeSpriteRenderer_render()`, incluant lectures pack dans cette phase. `MAPFLASH REUSE HIT` : données utiles servies par **partition raw flash** et cache, non par SD directe à ce stade. La suppression des flags n'a aucune référence/lecture native dans les routines sprites ; aucun mécanisme direct démontré. Hypothèses à distinguer : variations du coût d'accès flash, disposition code/données et cache, environnement/logging ; **ne pas conclure à une cause sans mesure contrôlée**, ni optimiser la présentation. `BOUNDARY-INLINE` et l'écart de log `MALWRATHPROJECTILE.x=TRANSIENT.x+0x40000000` sont préexistants.

## Retest B — nouveau flash, deux LOAD du même slot04

Campagne matérielle postérieure à la première validation du code B, environnement normal, nouveau flash puis `LOAD slot04→EXIT→LOAD slot04→PLAYERDEATH`, sans nouveau code, sur la même branche B (absence de SHA binaire embarqué). Première sortie : `[RESIDENTRESET] heap8=141972->159980 released=18008 empty=1`, menu `0f2c9fc3`. Deuxième LOAD sans nouveau reboot : réinitialisation de la même arène `14095/c3882516`, checkpoint monstre/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, RAM `114044/largest86004`, porte113 et Malwrath, deux tirs supplémentaires, troisième riposte après déplacement, puis `[PLAYERDEATH] READY`. L'action MAIN dans le menu de mort affiche explicitement `[DEATHMENU] DEFER action=MAIN reason=route-backend-unowned`, **pas un EXIT** ; comportement actuellement fail-closed sans blocage/crash observé.

| Mesure | B initial | B reflash / LOAD #1 | B reflash / LOAD #2 |
| --- | ---: | ---: | ---: |
| SMALL-WARM sprites (µs) | 71700 | 71667 | 71698 |
| SMALL-WARM monde (µs) | 35481 | 35419 | 35503 |
| SMALL-WARM total (µs) | 122265 | 122182 | 122301 |
| LARGE-WARM sprites (µs) | 67693 | 67636 | 67690 |
| LARGE-WARM monde (µs) | 24939 | 24973 | 24744 |
| LARGE-WARM total (µs) | 104583 | 104553 | 104384 |
| Premier MOVE (µs) | 116296 | 116594 | 116798 |

Les écarts internes B sont inférieurs à 0,2 % pour le coût sprites ; après nouveau flash la lenteur ne disparaît pas. Le deuxième LOAD conserve `LARGE-WARM frame=6f93d442` ; le premier LOAD post-reflash affiche `92d59b31`, sans dérive des statistiques de sprites. Lecture `LARGE-WARM` B reflash #2 `17/30736B`, pratiquement équivalente au témoin A `18/30744B`. L'énorme différence avec A en phase sprites (`37952/34117 µs`) persiste comme **signal de régression potentielle entre binaires A/B**, mais n'a PAS encore été isolée par un retour matériel au SHA A `5a90de29...`. La causalité de la suppression des sept flags n'est pas établie ; ne ni optimiser ni merger sur cette seule corrélation. Procédure discriminante : recompiler/flasher exactement A, normal `esp32-cyd`, LOAD slot04, capturer SMALL-WARM/LARGE-WARM et premier MOVE, puis revenir B si besoin ; surveiller FNV et compte lectures. L'environnement build/test B doit rester inchangé.

## Décision historique avant cache (supplantée le 28 octobre)

**PASS fonctionnel B / performance à élucider**, PR #236 demeure DRAFT, pas merge-ready. Le commit de cette note ne change aucun code. Recommander un redémarrage à froid B identique puis un témoin A et un B à scène et cadence comparables, sans logs TRACE ; comparer `ENGINECACHE SMALL-WARM/LARGE-WARM time world/sprites/hud/present`, volumes/frames FNV, et `VIEWANIM totalUs`. Si le surcoût B persiste de manière reproductible, ouvrir un diagnostic borné des lectures de la partition raw flash / coût renderer avant de nouvelles suppressions de champs. Ne jamais prétendre que toutes cartes, endurance, nouveau SAVE, binaire SHA ou parité exhaustive sont validés.



---

<a id="record-66ab516495645c22"></a>

**Retained source:** `ESP32/MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md:1`

# PR #237 — Retrait des compteurs mémoire desktop de Render_t, PASS classic CYD

Date du témoin matériel : 28 octobre 2026.

## Identité, frontière et qualification

- Dépôt : `Kharn27/DoomRPG-RE` ; [PR #237](https://github.com/Kharn27/DoomRPG-RE/pull/237), branche `agent/esp32-render-shell-ownership-audit`.
- Base exacte du vrai `main` après merge #236 : `b90e9dc8b8cc169ba8440ac80d795ad7f0489f31`.
- **Code matériel testé : `ba1f713c620afc5a79b667da1b290c948125525e`** ; attribution par la campagne de flash de l'utilisateur, sans SHA imprimé par le firmware.
- CI pré-CYD du code : [push #40619473318](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619473318) et [PR #40619478493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619478493), SUCCESS **75 étapes chacune**, host et firmwares normal `esp32-cyd`, bringup et trace. Le bringup ne sert pas de témoin RAM.
- Modification unique : dix compteurs d'anciens loaders desktop dans `Render_t` deviennent `#ifndef DOOMRPG_ESP32` : `mapMemory`, `stringMem`, `eventMem`, `memory`, `bitShapeMemory`, `lineMem`, `spriteMem`, `nodeMem`, `texelMemory`, `mappingMemory`. `paletteMemory` est **conservé** et écrit dans `render_startup_bridge.c`. Garde hôte native et assertion `sizeof(Render_t)==1388`.
- Diff du code testé : `src/Render.h`, `ESP32/src/render_startup_bridge.c`, `ESP32/test/native_render_raster_abi_retirement_host.py`. Cache leaf BSP immutable BSS 2048 B (#236), PAK, map overlays, rendu, framebuffer, présentations vidéo, sauvegardes, RNG, gameplay et scratch natif inchangés.

## Matériel et boot

Classic CYD ESP32-2432S028R, ESP32-D0WD-V3 240 MHz, 4 MB flash, **0 PSRAM**, normal `esp32-cyd` ; display 320×240 depuis framebuffer logique 160×120×RGB565 (38400 B). Boot :
```text
Engine structs: Render=1388 Game=0 Canvas=44 Total=2192 bytes
[RENDERCORE] INIT owner=esp-native-bridge bytes=1388
[DATA] Native PAK indexed, entries=241
[MAINBOOT] READY ... frame=0f2c9fc3
```
`Render_t` baisse de 1428 à 1388 octets. `paletteMemory` n'est pas sacrifié. Les frontières observées conservent `shapeData=0x0`, `mediaTexels=0x0`.

## Parcours de validation sur le vrai CYD

**Premier passage :** boot → LOAD slot04 → Malwrath → loot/pickups, portes 113/112/111, secret+5XP, HUB → EXIT → START → intro → Entrance (première frame) → déplacements/dialogues/porte275/pickups → EXIT.

**Retests complémentaires :** après retour au menu, deux nouveaux LOAD successifs slot04 → NEXT_WEAPON → premier FORWARD → porte113 → combat Malwrath / projectiles → pickup → secret → HUB → EXIT ; **aucun reboot ou reflash entre les retests**, même firmware normal et même sauvegarde V11 (5604 B). Les différentes salves de monstres peuvent varier par RNG ; ce sont les invariants et la cadence qui sont comparés.

Observations :
- Carte `/intro.bsp` : CRC `623f34e4`, arène compacte 14095 B `c3882516`, sauvegarde 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, restauration exacte `legacyReplay=0/0/0 exact=yes`.
- Native flash : `MAPFLASH REUSE HIT`, `rebuild=no` à chaque LOAD ; aucune dépendance runtime ZIP.
- Porte113 quatre frames, deferred close `HOLD → RELEASE → POST-MONSTER-COMPLETE` ; sprite324 `copies=4`, `draws=4→2→0`, collision/clipping à proximité conservés. Secret lignes112/111 +5 XP.
- Malwrath322 : combats natifs, `MONSTERATKVIS` à 3 projectiles204 par riposte, `MALWRATHPROJECTILE CLEAR` avant chaque `MONSTERRETAL COMMIT` ; mort `death4→corpse2`, drop et pickup. Le deuxième retest comporte trois attaques monstres ; un `COMBAT-INPUT-BLOCK` pendant une animation est conforme à la sérialisation.
- START après EXIT : player fresh `e745fce9`, intro première frame `ade0195d`, `INTRODISP recovered=34060`, `ENGINESESSION FIRST_FRAME=71ca7465` (8 murs/4430 pixels), caisse127 transformée, Armor Shards, dialogue88 opcode8→19, dialogue79 opcode26→19, porte275 ouverte/refermée après monster-turn.
- EXIT à chaque session : `[RESIDENTRESET] released=18008 empty=1`, `[SYSEXIT] MENU-READY frame=0f2c9fc3`, `saveWrite=no` et invariants shell NULL.

## Mesures performance : conserver le statut de l'instrumentation

| Scène LOAD slot04 / mesure | Premier passage avec probes | Retest LOAD #1, probes silencieux | Retest LOAD #2, probes silencieux |
| --- | ---: | ---: | ---: |
| LARGE-WARM spriteUs | 37 736 µs | 19 814 µs | 19 920 µs |
| LARGE-WARM totalUs | 84 599 µs | 56 644 µs | 56 538 µs |
| Premier VIEWANIM MOVE, après NEXT_WEAPON | 117 793 µs | 90 042 µs | 89 920 µs |
| Heap8 gameplay | 112 012 B | 112 012 B | 112 012 B |
| Largest8 gameplay | 86 004 B | 86 004 B | 86 004 B |

Dans la session initiale, `[SPRITEORDER]` et `[SPRITEPHASE]` donnent `leafUs=398 µs`, `orderUs=17252 µs` à LARGE-WARM, contre témoin #236 instrumenté `~460/17469 µs`. Cache immutable 2048 B préservé. Le LARGE-WARM #236 **avec probes** : `spriteUs=37950 µs`, `totalUs=85205 µs` ; les valeurs initiales #237 sont similaires, sans régression observée de cette phase.

Le premier MOVE du premier passage (117793 µs) a déclenché un contrôle. Deux retests donnent 90042/89920 µs, soit écart **122 µs (~0,14 %)**, près du témoin #236 `91560 µs`. Les probes de phase, limités à 16 samples, n'impriment plus de lignes durant les deux retests, et leur coût est une explication **plausible mais non isolée** de la différence, y compris les ~18 ms de phase sprites. Ne pas considérer 19,8 ms comme un gain algorithmique prouvé sur #236, et ne pas comparer des campagnes avec instrumentation différente comme un benchmark A/B contrôlé. Les FNV LARGE-WARM des retests sont `6f93d442` puis `92d59b31` : dépendance au contexte d'animation, **pas de parité stricte pixel prouvée entre exécutions**. Le ralentissement initial du premier MOVE n'est **pas reproductible** dans les deux retests, et ne bloque plus #237.

## RAM, limites et décision

Heap8 gameplay LOAD `112012/largest86004`, contre #236 `111972/86004` ; menu post-EXIT `157948/largest110580` contre #236 `157908/110580`. **+40 B libres** aux deux frontières, cohérents avec le shell retiré. `RAMBUDGET HEADROOM_OK`, aucune fuite visible après les LOAD/EXIT. START frais avec journal dialogue a `heap8=110868/largest86004`, puis retourne au même menu `157948`.

Préexistants et hors périmètre : `NATIVEFRAME BOUNDARY-INLINE` et log de position x des projectiles `+0x40000000`, non corrigés ni déclarés inoffensifs. Pas de fingerprint binaire, SAVE neuf, all-maps, stress long, preuve pixel par pixel ni appréciation visuelle explicite issue de ces seuls logs.

**Décision : PASS fonctionnel, mémoire et cadence ciblés sur vrai CYD** ; **code gelé au SHA `ba1f713c620afc5a79b667da1b290c948125525e`**, clôture **docs-only**. Après contrôle du diff post-test et CI post-doc verte, PR Ready-for-review ; le merge reste exclusivement effectué par l'utilisateur.



---

<a id="record-7df7ae708e6317f3"></a>

**Retained source:** `ESP32/MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md:1`

# PR #238 — Jalon B : cinq champs Render opaques desktop retirés — PASS classic CYD

Date de la campagne : **29 octobre 2026**. Deuxième jalon sur la **même branche et la même PR #238**, à la demande explicite de l'utilisateur, après le PASS du jalon A.

## Identifiants et code figé

- Dépôt : `Kharn27/DoomRPG-RE` ; PR : https://github.com/Kharn27/DoomRPG-RE/pull/238 ; branche `agent/esp32-render-retire-desktop-frame-timers`.
- Base main exacte maintenue : `0883682baa32ae218a6369c2e43b5689060d10dc`; **ne pas merger main par l'agent**.
- Jalon A : SHA code flashé selon la campagne antérieure `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`, preuve dans `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`. Code A et preuve matérielle A restent inchangés.
- **Jalon B, SHA code matériel attribué par la campagne utilisateur : `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`**. Le fichier Serial ne contient pas de SHA du binaire ; ce lien dépend du contexte de flash.
- CI du code B : https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791105911 (push) et https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791111176 (PR), **SUCCESS 75/75 chacune**, tests hôtes et builds `esp32-cyd`, bringup et trace.
- Source matérielle : fichier utilisateur `device-monitor-261029-185143.log`, **1398 lignes / 167182 octets sur disque**, d'une seule session avec LOAD→EXIT→START→EXIT. Le fichier débute à `[SDL] CYD display attached`, donc n'inclut pas les premières lignes de boot (chip, PSRAM, `Engine structs`). Aucune mesure hardware non présente n'est fabriquée.

## Frontière logicielle permanente

- `src/Render.h` rend cinq champs de compatibilité desktop-only via `#ifndef DOOMRPG_ESP32` : `int unk0`, `int viewZOld`, `short unk1`, `int unk2`, `byte unk3`. Desktop garde les cinq membres et leur ABI.
- `ESP32/src/render_startup_bridge.c` : `_Static_assert(sizeof(Render_t) == 1364U, ...)` (vs 1376U pour A).
- `ESP32/test/native_render_raster_abi_retirement_host.py` : vérifie gardes desktop-only, absence d'accès natifs à ces membres via récepteurs Render, propriétés encore live (`animFrameTime`, `skipCull`, compteurs raster), et la taille native. La première tentative du test a fait un faux positif sur `EspPlayerView.viewZOld` dans `esp_native_gameplay_save.cpp` : correction de la détection **pour ne scanner que les récepteurs Render**. Le modèle `PlayerView` et ses snapshots restent intacts.
- Ne touche **ni** raster, palette, framebuffer logique RGB565 160×120 38400B, `PlatformVideo_present()`, asset PAK, map runtime immutable, cache BSP leaf 2048B, musique/audio, RNG, gameplay, save/checkpoint ni surfaces de mutation.
- Le retrait de cinq déclarations hétérogènes `int/short/byte` a diminué la structure de **12 B**, pas de la somme naïve de largeurs en raison de l'alignement. Les allocations réelles ont également leur propre arrondi.

## Résultats matériels vérifiés

### Boot / invariants / RAM

```text
[RENDERCORE] INIT owner=esp-native-bridge bytes=1364
[CORE] Render         used=1380 heap=179408 largest=110580
[CORE] READY stages=5 allocatedObjects=4 heap used=2332 remaining=178896 largest=110580
[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes
[DATA] Native PAK indexed, entries=241
```

Contre A : `Render_t 1376→1364` (−12 B) ; `[CORE] Render used=1392→1380`, `[CORE] used=2344→2332`. **Pas de preuve Serial de la ligne `Engine structs: ... Total=2168`** puisqu'elle précède le début du fichier (valeur attendue, pas observée).

| Frontière heap8 / largest8 | Jalon A | Jalon B | Delta heap8 libre |
| --- | ---: | ---: | ---: |
| Gameplay LOAD après cache prime | 112020 / 86004 | 112028 / 86004 | +8 |
| Menu après EXIT (2 fois identique B) | 157956 / 110580 | 157972 / 110580 | +16 |
| START après cache prime | 112832 / 86004 | 112848 / 86004 | +16 |
| START avec journal des dialogues | 110876 / 86004 | 110884 / 86004 | +8 |

Deux `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`. Plus grande allocation inchangée. Écarts heap8 et taille structure ne sont pas équivalents mécaniquement.

### LOAD slot04 checkpoint V11 → EXIT

- `/DoomRPG-ESP32-slot04.sav` V11 **5604 octets**, `READABLE-SPATIAL result=valid`, `V9-SPATIAL-STAGE ... exact=yes`; map `/intro.bsp` **21823 B CRC `623f34e4`**, 14095 B arena FNV `c3882516`, 223 nœuds, 480 lignes, 344 sprites, 93 événements.
- Monstres `30/beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, `legacyReplay=0/0/0`. `MAPFLASH REUSE HIT` et `rebuild=no`.
- NEXT_WEAPON 1→2 sans tour ; MOVE 281→282 ; Health Vial HP33→34, porte113 0→1 sur quatre frames puis fermeture `HOLD/RELEASE/POST-MONSTER-COMPLETE`.
- Malwrath sprite322, mType/subtype6, hp **11→7→3→0** sur trois coups de pistolet ; deux ripostes `loops=3` et trois projectiles204 chacune. Les **deux** `MALWRATHPROJECTILE CLEAR` et `MONSTERATKVIS COMPLETE` précèdent leur `MONSTERRETAL COMMIT`. Le joueur passe 34→29→22HP, armure 23→18→11 avant pickup. Un `COMBAT-INPUT-BLOCK` est conforme à l'animation encore active. `MONSTERDROP COMMIT` type3/20/def91 Health Vial tile284, ramassé `Got Health Vial`, puis Flak Jacket.
- Sprite324 `copies=4 draws=4→2→0` et cull/clip cohérents ; secret event15, portes112/111 `SNAP`, +5 XP. HUB → System → EXIT confirmé, **sans SAVE**.
- `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=0f2c9fc3`, heap8 `157972`, largest8 `110580`.

### START depuis le menu → EXIT

- START remplace le player checkpoint par un `PlayerState_resetFresh` FNV `e745fce9`. Intro t=0 FNV `ade0195d`, touch reveal/more/skip/final continue ; `INTRODISP recovered=34056` (varie de 4 B vs A selon allocation), aucune lecture ZIP runtime.
- BSP `/intro.bsp` même CRC / arena ; `ENGINESESSION FIRST_FRAME map=1 angle=64 frame=71ca7465 walls=8 pixels=4430`.
- MOVE initial tile904→872, crate127 transformée en Armor Shard ; dialogue88 SELECT opcode8→RESUME opcode19 ; dialogues89 SELECT opcode8→19,79 MOVE opcode26→19 ; dialogue84 fermé par MENU en `back-cancel` (aucune mutation). Porte275 4 frames à l'ouverture et `HOLD/RELEASE` de fermeture, autres caisses, pickups, déplacements jusqu'au-delà de tile738, ensuite HUB EXIT.
- `DIALOGCHAIN OWNER-RELEASE recovered=1144`, `RESIDENTRESET released=18008 empty=1`, menu final `0f2c9fc3`, `saveWrite=no`.
- `shapeData=0x0` et `mediaTexels=0x0` aux transitions et `ENGINESESSION READY` : invariants préservés aux frontières de mesure.

## Chronométrie normal `esp32-cyd`, probes actifs

La campagne A avait 16 premières traces `SPRITEORDER/SPRITEPHASE/SPRITEFLASH` activées ; la B a la même instrumentation bornée à 16 échantillons. Témoin de LOAD : **même slot04**, angle0, `NEXT_WEAPON` puis premier FORWARD 281→282. Une seule comparaison par firmware, donc pas un benchmark statistique ni un test causal.

| Temps en microsecondes | A | B | Écart B−A |
| --- | ---: | ---: | ---: |
| `LARGE-WARM spriteUs` | 37775 | 33910 | −3865 |
| `LARGE-WARM totalUs` | 84756 | 81621 | −3135 |
| Premier `VIEWANIM MOVE` après NEXT_WEAPON | 117796 | 115111 | −2685 |
| `SPRITEORDER recordUs` en LARGE-WARM | 15947 | 12255 | −3692 |

START : première MOVE `99869→96049 µs` ; à interpréter comme témoin de non-régression uniquement. Les phases plus tardives sont non instrumentées : **ne pas** comparer A/B aux ~90ms des retests A silencieux. Les améliorations apparentes ne prouvent aucune optimisation imputable au retrait des champs.

## Limites et décision

- `NATIVEFRAME BOUNDARY-INLINE` présent **5 fois**, abscisses `MALWRATHPROJECTILE` avec offset loggé `0x40000000` : phénomènes préexistants, pas attribués ni déclarés résolus ici.
- Aucune ligne `[HUB] CLOSE` dans cette campagne : passages HUB suivis de EXIT. Le `exactHud=NO` connu de campagnes antérieures n'est donc **pas revalidé** ici.
- Aucune ligne d'assert, panic, WDT ou corruption dans le fichier. Le comportement visuel ressenti sur écran, la parité pixel exhaustive, les autres cartes, SAVE neuf et endurance multi-heures ne sont pas attestés.
- **PASS CYD ciblé**, code B figé `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`. Toute suite de la PR jusqu'à Ready-for-review = **docs-only**, contrôlée par diff B→doc, CI post-doc. Merge à l'utilisateur.
- Les captures suivantes peuvent utiliser le filtre PlatformIO `log2file` ; un seul fichier joint, plus de copier-coller interrompant le gameplay.



---

<a id="record-5f09ec38fe269f21"></a>

**Retained source:** `ESP32/MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md:1`

# PR #238 — Retrait des trois timers raster desktop du shell Render_t — PASS classic CYD

Date des logs matériels : 28 octobre 2026.

## Identité et frontière

- Dépôt : `Kharn27/DoomRPG-RE` ; PR #238 : https://github.com/Kharn27/DoomRPG-RE/pull/238 ; branche `agent/esp32-render-retire-desktop-frame-timers`.
- Base exacte du vrai main après merge #237 : `0883682baa32ae218a6369c2e43b5689060d10dc`.
- **Code matériel attribué à la campagne de flash : `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`**, firmware normal `esp32-cyd`. Pas de fingerprint SHA embarqué dans Serial.
- CI code : https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777521640 (push) et https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777530334 (PR) ; **SUCCESS, 75 étapes chacune**, tests hôte, firmware normal, bringup et trace.
- Deux commits de code avant test : retrait conditionnel des trois timestamps puis correction d'un commentaire qui faisait matcher à tort `Render_render` dans un garde hôte de l'ABI desktop. La correction est validée par les deux CI ci-dessus.
- Modifications code : `src/Render.h`, `ESP32/src/render_startup_bridge.c` (assertion 1376), `ESP32/test/native_render_raster_abi_retirement_host.py` (analyse déclarations et absence d'accès natif aux champs).
- `currentFrameTime`, `horizonFrameTime`, `frameTime` proviennent des phases de `Render_render()` desktop, non compilé dans la cible native. Conservation de `animFrameTime`, trigonométrie, culling, scratch et compteurs live. Aucun changement du framebuffer, palette, plans, BSP/cache leaf immutable 2048B, gameplay, RNG, sauvegarde, audio, assets ou `PlatformVideo_present()`.

## Matériel : boot réel

Classic ESP32-2432S028R ESP32-D0WD-V3 240 MHz, 4 MB flash, **PSRAM=0**, ILI9341 320×240 depuis framebuffer logique 160×120 RGB565 **38400 B**, microSD et PAK natif indexé **241 entrées**.

```text
Engine structs: Render=1376 Game=0 Canvas=44 Total=2180 bytes
[RENDERCORE] INIT owner=esp-native-bridge bytes=1376
[MAINBOOT] READY ... frame=0f2c9fc3
```

Mesure contre #237 : `Render_t 1388→1376` (−12 B). Le **Total 2192→2180** est la ligne agrégée du boot, pas juste la somme de Render/Game/Canvas.

## Chemin réel LOAD slot04 → EXIT

- Slot04 `/DoomRPG-ESP32-slot04.sav` V11 **5604 B**, lecture `READABLE-SPATIAL valid` et restauration `exact=yes`.
- `/intro.bsp` 21823 B CRC `623f34e4`, map arena native 14095 B FNV `c3882516`, 223 nodes / 480 lines / 344 sprites / 93 events / 265 byteCodes / 94 strings.
- 30 monsters `beaeaccc`, topology `50e16fe3`, positions `e2a9d90a`, activation `df419482`, `legacyReplay=0/0/0 exact=yes`.
- Cache current map flash : `MAPFLASH REUSE HIT`, `rebuild=no` et `backing=raw-partition` (aucun ZIP runtime).
- `NEXT_WEAPON` sans tour ; premier FORWARD tile281→282, Health Vial ; porte113 en 4 frames ; Malwrath322 active au rendu.
- Deux ripostes Malwrath : chacune **3 tirs** de projectile204, avec `MALWRATHPROJECTILE CLEAR` puis `MONSTERATKVIS COMPLETE` **avant** `MONSTERRETAL COMMIT`. Dégâts appliqués ensuite, pas de mutation prospective avant finalisation. HP joueur 34→28→15, armure 23→17→4 (RNG de la campagne, non comparé à #237).
- Deux tirs Pistol sur Malwrath : HP monstre 11→7→0, mort `death4→corpse2`, drop `Sm Medkit`, ramassage ; porte fermée HOLD pendant monster-turn puis RELEASE/COMPLETE, sprite324 `copies=4 draws=4→2→0`.
- Flak Jacket, secret event15, portes112/111, +5 XP, HUB system EXIT confirmé sans sauvegarde ; `RESIDENTRESET ... released=18008 empty=1`, menu `0f2c9fc3`.

## Chemin START après EXIT

- Fresh `PlayerState_resetFresh` FNV `e745fce9` ; intro t=0 `ade0195d`, reveal/more/skip/final continue natifs ; `INTRODISP recovered=34060` avec aucune mutation de map avant la relève.
- BSP initialisé à la même arène `c3882516`, `ENGINESESSION FIRST_FRAME frame=71ca7465 walls=8 pixels=4430`, puis cache normal.
- Premier MOVE tile904→872 ; caisse127 `TRANSFORM` vers Armor Shard, pickup ; dialogue88 opcode8 suivi `DIALOGCHAIN RESUME` état 1 opcode19 ; déplacement, autres Armor Shards ; porte275 quatre frames puis HOLD/RELEASE à la fermeture.
- HUB system EXIT double sélection, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, `RESIDENTRESET ... released=18008 empty=1`, menu `0f2c9fc3`, `saveWrite=no`. Le `shapeData` et `mediaTexels` sont NULL aux frontières.

## Performance, mémoire et comparabilité

| Même checkpoint slot04, probes actifs, µs | #237 | #238 | Écart |
| --- | ---: | ---: | ---: |
| LARGE-WARM spriteUs | 37736 | 37775 | +39 |
| LARGE-WARM totalUs | 84599 | 84756 | +157 |
| Premier VIEWANIM MOVE après NEXT_WEAPON | 117793 | 117796 | +3 |

#238 `SMALL-WARM 41418/102678 µs`, #238 START premier MOVE `99869 µs`, en regard du #237 START `99269 µs`. La cadence n'accuse aucune régression reproductible dans ces traces. Le cache BSP leaf reste opérationnel ; #238 LARGE-WARM `leafUs=364`, `orderUs=17250`, `postScanUs=361 µs`. Les sondes `SPRITEORDER/SPRITEPHASE/SPRITEFLASH` sont actives sur les 16 premiers échantillons, puis silencieuses : les retests #237 sans sondes à ~90ms de MOVE constituent **un autre régime d'instrumentation**, pas un témoin interchangeable. Ne pas affirmer une parité pixel frame-by-frame entre sessions ou une cause prouvée pour les écarts microscopiques.

| Frontière heap8/largest8 | #237 | #238 |
| --- | ---: | ---: |
| Gameplay LOAD | 112012/86004 | 112020/86004 |
| Menu après EXIT | 157948/110580 | 157956/110580 |
| Gameplay START avec dialogue journal | 110868/86004 | 110876/86004 |

**+8 B heap8 réel** aux trois frontières, malgré −12 B du `Render_t`. `RAMBUDGET HEADROOM_OK`, deuxième EXIT propre, pas de fuite apparente sur ce parcours.

## Observations non résolues et clôture

- `NATIVEFRAME BOUNDARY-INLINE` (transition 20480/32768), positions x des projectiles de Malwrath loggées avec un offset `0x40000000`, et `HUB CLOSE ... exactHud=NO` ont été observés précédemment ; hors frontière et **pas déclarés corrigés ni innocents**.
- Pas de SAVE neuf, toutes cartes, endurance multi-heures, fingerprint SHA binaire, parité pixel stricte, ou évaluation visuelle indépendante des logs. PASS limité au parcours matériel observé.
- **Décision : PASS ciblé réel, code gelé à `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`**. Tout commit ultérieur de la PR doit être **docs-only** ; vérifier diff et CI après doc, puis Ready-for-review. Le merge reste réservé à l'utilisateur.
- Pour éviter de découper/coller de longs logs pendant le gameplay, capturer le Serial par `pio device monitor --port /dev/ttyUSB0 --baud 115200 --filter default --filter log2file`, jouer toute la séquence, joindre un unique `.log` ensuite. Voir `ESP32/DOCUMENTATION.md` et la doc PlatformIO officielle.



---

<a id="record-53cb8bb557cd60cb"></a>

**Retained source:** `ESP32/MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md:1`

# PR #239 — Jalon A : retrait buffer/curseur BSP desktop — PASS CYD (30 octobre 2026)

## Validation finale matérielle (30 octobre 2026) — PASS ciblé

**Source exacte du changement de code** : `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f` sur `agent/esp32-render-retire-legacy-bsp-buffer`, base main `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196` ; les commits suivants de documentation et de script de monitoring n'affectent pas les moteurs ESP32. **Profil firmware** normal `esp32-cyd`, classic ESP32-D0WD-V3 sans PSRAM. Attribution par assertion vérifiée localement, disposition et retour Serial (pas de SHA binaire embarqué).

**Preuve boot** `device-monitor-261030-223628.log` (30 octobre) : `Engine structs: Render=1356 Game=0 Canvas=44 Total=2160 bytes`, `[RENDERCORE] INIT ... bytes=1356`, `[CORE] Render used=1372`, `[CORE] READY ... used=2324`. Ancien #238B : respectivement 1364, 1364, 1380, 2332. **−8 B** de structure et −8 B de root alloué, `heap8 MENU_MAIN 153128→153136` (+8 B disponibles), `PSRAM=0`, framebuffer 160×120×2 = 38400B, PAK 241 entrées, menu `frame=0f2c9fc3`.

**Preuve gameplay** `device-monitor-261030-234936.log` (1045 lignes), dans la même campagne / boot, sans reboot signalé (uptime initial 4 385 000 ms) : deux séquences **LOAD slot04 → EXIT → START → EXIT**, aucune trace panic, WDT, assertion. LOAD V11 5604B exact : `/intro.bsp` 21823B/CRC `623f34e4`, arène 14095B/`c3882516`, monstre `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a`, activation `df419482`; MAPFLASH REUSE HIT et HEADROOM_OK. NEXT_WEAPON, porte113 quatre frames, animation/collision HOLD→RELEASE→POST-MONSTER-COMPLETE, Malwrath322 HP `11→7→3→0` avec deux ripostes x3 projectile204, CLEAR avant COMMIT, drop Health Vial et pickup, Flak Jacket, secret +5 XP (deux portes). Le premier EXIT retourne `RESIDENTRESET heap8=139972→157980 released=18008 empty=1`, `SYSEXIT menu=0f2c9fc3 saveWrite=no`.

Après START : nouveau player `e745fce9`, intro première frame `ade0195d`, libération `INTRODISP recovered=34056`, BSP/arena identiques, `FIRST_FRAME 71ca7465` (8 murs, 4430 pixels), caisses et Armor Shards, porte275 ouverture/fermeture différée, dialogue88 opcode8 avec continuation opcode19, dialogue89 opcode8 annulé en `back-cancel` sans mutation. Propriétaire `DIALOGCHAIN` libéré à la sortie (1144B récupérés). Deuxième EXIT : **même** `RESIDENTRESET heap8=139972→157980 released=18008 empty=1`, menu `0f2c9fc3`, aucun saveWrite. `shapeData=0x0` et `mediaTexels=0x0` aux frontières.

**Comparaison RAM #238B→#239A** (même profil normal, sessions de gameplay voisines) : heap8 LOAD prime `112028→112044` (+16B libres), START prime `112848→112856` (+8B), START dialogue `110884→110900` (+16B), EXIT `157972→157980` (+8B) ; largest8 gameplay `86004`, menu `110580` constants. Différences de blocs alloués non strictement égales aux −8B du shell. LOAD LARGE-WARM mesure ponctuelle `spriteUs=37858 µs, total=85195 µs`, premier MOVE `119420 µs`, contre le précédent log #238B `34577/82370` et `114742` : **ne pas attribuer causalement ces variations au retrait de deux champs** ; cache/charge/instrumentation diffèrent.

**Limites conservées** : `NATIVEFRAME BOUNDARY-INLINE` observé une fois, abscisses projectile journalisées avec décalage `+0x40000000` déjà présent, pas de SAVE neuf, ni endurance exhaustive, ni parité pixel toutes cartes, ni validation indépendante de la sensation écran. Ce PASS porte sur la frontière Render layout et les régressions couvertes, non sur tout le moteur. **Code A gelé à `11d0ec6…` ; clôture après test docs-only.** La PR #239 reste Draft tant que les éventuels jalons suivants sur cette branche ne sont pas validés.

---

## Historique de l'attribution erronée (29 octobre 2026, résolu par le boot + test du 30 octobre)


Campagne matérielle : **29 octobre 2026**. Branche `agent/esp32-render-retire-legacy-bsp-buffer`, PR https://github.com/Kharn27/DoomRPG-RE/pull/239. Base **main** `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196` (merge #238). **Code candidat pour test : `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`** ; **non validé matériellement** au 29 octobre : le boot complet transmis après la session montre la disposition #238B (Render 1364 B), pas le layout compilé #239 (1356 B). Le binaire ne publie aucun fingerprint SHA.

## Périmètre code A

- `src/Render.h` : `Render_t::ioBuffer` (pointeur) et `Render_t::ioBufferPos` (curseur) deviennent **desktop-only** via `#ifndef DOOMRPG_ESP32`. L'original `src/Render.c` et son format BSP restent inchangés.
- `ESP32/src/engine_stubs.c` : initialisation du curseur désormais exclu ; `ESP32/src/esp_native_startup.c` : test `ioBuffer == NULL` devenu structurellement sans objet, sans retirer les autres protections des ressources legacy ni les gardes du PAK.
- `ESP32/src/render_startup_bridge.c` : assertion statique `sizeof(Render_t)==1356U`, **−8 B attendus** par rapport au 1364 de #238B. Cette taille est **prouvée par compilation CI**, pas par la partie de boot capturée ici.
- `ESP32/test/native_render_raster_abi_retirement_host.py` : garde d'absence de ces champs et de leurs accès dans les propriétaires ESP32. `ESP32/test/native_render_init_retirement_host.py` : mock constructeur synchronisé, fingerprint `33583415` calculé sur le constructeur réel sans ancien curseur.
- Aucun changement intentionnel : BSP compact immuable, `DoomRPG-ESP32.pak`, raster natif / BSP leaf cache, framebuffer 160×120 RGB565, RNG, entités, gameplay, save, animation, audio et `PlatformVideo_present()`.

La première CI du commit `0e9e663fe58a49c951e8c866b1ee676f10c5e835` échouait sur le **fingerprint historique** du constructeur hôte ; correction ciblée de ce fixture puis code final `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`. **CI code final SUCCESS, 75/75 étapes chacune** : [push #40930116152](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930116152) et [PR #40930129599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930129599), tests hôtes et builds normal, bringup, trace.

## Observations fonctionnelles — attribution à #239 non confirmée

Source gameplay : `device-monitor-261029-231601.log`, **1047 lignes** (capture depuis `[ALIVE] uptime=30004`, sans le boot initial). Deux sessions consécutives **LOAD slot04 → EXIT → START → EXIT**, fonctionnelles. **Boot complet transmis ensuite par l'utilisateur** : `Engine structs: Render=1364 Game=0 Canvas=44 Total=2168 bytes`, `[RENDERCORE] INIT ... bytes=1364`, `[CORE] Render used=1380`, `[CORE] READY ... used=2332`, `PSRAM: 0 bytes`, flash `827312 bytes`, hash vérifié. **Écart bloquant** : le code candidat #239 contient `_Static_assert(sizeof(Render_t)==1356U)` dans le build normal, tandis que le boot montre **1364 B, exactement la taille de #238B**. Impossible d'attribuer cette session gameplay au code #239 ; source binaire/branche locale ou artefact de flash à vérifier. La CI prouve seulement la compilation #239, pas l'identité du firmware physique.

### LOAD V11 slot04 → combat/secret → EXIT

- `/DoomRPG-ESP32-slot04.sav` V11, **5604 B**, restauration spatiale `exact=yes`. BSP `/intro.bsp` **21823 B**, CRC `623f34e4`, arène **14095 B**, FNV `c3882516`, 223 nœuds, 480 lignes, 344 sprites, 93 événements. Monstres `30/beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activations `df419482`; `MAPFLASH REUSE HIT rebuild=no`.
- Cache LOAD `LARGE-WARM` frame `92d59b31`, `spriteUs=33760 µs`, `total=81256 µs` **avec instrumentation** `SPRITEORDER/PHASE/FLASH` sur les 16 premiers échantillons. Premier MOVE après NEXT_WEAPON `114702 µs` ; ce sont **des observations**, pas une preuve de gain induit par −8 B. Le code #238B mesurait en séance distincte `spriteUs=33910`, `total=81621`, MOVE `115111` ; contexte non rigoureusement contrôlé.
- Porte113 ouverture **4 frames** ; sprite324 `copies4 draws4→2→0` suivant distance/clip ; Malwrath322 HP **11→7→3→0** en trois attaques, deux ripostes triple projectile204 (chaque `CLEAR` avant le `MONSTERRETAL COMMIT`). Drop Health Vial `tile284` rendu et ramassé, Flak Jacket, secret event15 portes112/111 avec +5XP. Fermeture différée porte113 `HOLD→RELEASE→POST-MONSTER-COMPLETE`.
- HUB System EXIT double-confirm, `saveWrite=no`, `RESIDENTRESET heap8=139964→157972 released=18008 empty=1`, menu `0f2c9fc3`.

### START intro/Entrance → EXIT

- Nouvelle partie reset player `e745fce9`, intro première image `ade0195d`, progression et libération `INTRODISP recovered=34056`.
- `NATIVEBOOT RESIDENT` / `MAPRT READY` même CRC/arène, première frame `ENGINESESSION FIRST_FRAME frame=71ca7465 walls=8 pixels=4430`.
- Mouvement, strafe, rotations, caisse127 transformée en Armor Shard, trois Armor Shards ramassées, porte275 ouverture 4 frames puis fermeture différée `HOLD→RELEASE`, dialogue **event79 opcode26** ouvert/fermé avec `DIALOGCHAIN RESUME ... state=1` (opcode19) et prise du Sm Medkit. **Les dialogues 88/89 ne figurent pas dans cette capture**.
- HUB EXIT, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, second `RESIDENTRESET heap8=139964→157972 released=18008 empty=1`, même menu `0f2c9fc3`, `saveWrite=no`. Les transitions observées conservent `shapeData=0x0 mediaTexels=0x0`.

### RAM / signaux non résolus

- Heap8 en gameplay LOAD après cache `112028/largest8=86004`, en START après prime `112848/86004`, START avec journal dialogue `110884/86004`, menu après chacun des EXIT `157972/110580`. **Valeurs identiques aux frontières relevées #238B**, cohérentes avec le layout 1364 du boot. Aucune mesure RAM #239 attribuable ; ne pas réclamer +8B de heap effectif. Deux `RAMBUDGET ... advisory=HEADROOM_OK`.
- Zéro `ERROR`, `FAILED`, panic, WDT ou fallback dans le fichier ; deux `NATIVEFRAME BOUNDARY-INLINE` (préexistant) et abscisses projetiles `+0x40000000` (préexistant), non corrigées. Le `HUB CLOSE exactHud=NO` n'est pas exploré (EXIT seulement).
- Pas de boot complet / empreinte binaire, autre carte, SAVE neuf, endurance, pixel parity exhaustive ni ressenti visuel indépendant. **Parcours fonctionnel observé sur firmware dont l'identité est incompatible avec le code #239 ; aucun PASS #239.**

## Décision

**Code A candidat inchangé `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`. STATUT : NON VALIDÉ sur matériel.** Les commits qui suivent ce constat ne doivent corriger que les documents, sans altérer le candidat. Prochaine étape obligatoire : se placer sur `agent/esp32-render-retire-legacy-bsp-buffer`, reconstruire proprement le profil normal `esp32-cyd`, flasher, vérifier **`Engine structs: Render=1356` et `[RENDERCORE] INIT bytes=1356`** dans un nouveau boot, puis refaire un parcours matériel ciblé (au minimum LOAD/EXIT et START/EXIT). Comparer heap/timings uniquement sur ce firmware identifié. Ne pas engager le jalon B ni mettre la PR ready-for-review avant ce PASS. Branche/PR conservées ; merge à l'utilisateur.

## Second log complet — device-monitor-261029-233308.log (29 octobre 2026)

L'utilisateur transmet une seconde capture CYD de 1342 lignes, avec ROM/boot complet et LOAD slot04 → EXIT → START → EXIT. Le boot donne à nouveau `Engine structs: Render=1364 Game=0 Canvas=44 Total=2168`, `[RENDERCORE] INIT ... bytes=1364`, `[CORE] Render used=1380`, `[CORE] READY ... used=2332`, `PSRAM: 0`, PAK `entries=241` et framebuffer 160x120 RGB565 38400B. C'est **le layout #238B**, et non celui attendu du code #239 (`sizeof(Render_t)==1356U`). Cause de l'écart non établie : il manque l'identité de la branche et du SHA utilisés par le build local. Ne pas inférer un défaut PlatformIO ou un flash incorrect sans preuve.

Fonctionnellement, LOAD slot04 V11/5604B restaure `MAPRT=c3882516`, monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, 2 ripostes triple projectile204 finies avant dégâts, Malwrath322 HP `11→7→3→0`, porte113/fermeture différée, drop Health Vial, secret +5XP. Cache LARGE-WARM instrumenté `spriteUs=34577`, `total=82370 µs`, premier MOVE `114742 µs`. START retrouve FIRST_FRAME `71ca7465`, dialogs 88/89 opcode8 puis 79 opcode26 avec continuation opcode19, et une aide d'arme standalone sur Fire Ext, caisse, porte275/fermeture. Deux EXIT `RESIDENTRESET released=18008 empty=1` et menu `0f2c9fc3`, `saveWrite=no`, pas de panic/WDT détecté.

Heap8 gameplay LOAD `112028`, START `112848`, avec journal dialogue `110884`, EXIT `157972` : identique à la capture précédente, et **aucun gain #239 attribuable**. `NATIVEFRAME BOUNDARY-INLINE` (5 traces) et abscisses projectile avec +0x40000000 persistent.

CI code candidat initial 75/75 push + PR ; CI sur le HEAD documentaire `71da79cd4b1a56ff8d8c94a0b46a2b1ee7f78f2f` terminées SUCCESS push/PR. **Jalon A reste NON PASS matériel**. Pour attribuer le prochain test, vérifier branche/SHA et `_Static_assert(sizeof(Render_t)==1356U)` du vrai arbre local avant flash, puis observer `Render=1356` sur le boot. PR #239 toujours Draft, pas de jalon B ni merge à ce stade.



---

<a id="record-b20442906d4bfc88"></a>

**Retained source:** `ESP32/MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md:1`

# PR #239 — Jalon B : ownership natif des compteurs de mappings, PASS CYD (31 octobre 2026)

## Décision et provenance

**PASS matériel ciblé du jalon B** sur classic CYD ESP32-2432S028R, ESP32-D0WD-V3, 4 MB flash, **0 PSRAM**, firmware **normal** `esp32-cyd`. Candidat de code **figé avant test** : `f901938c70338bd782364b78e2e8a7845adbc022`, branche `agent/esp32-render-retire-legacy-bsp-buffer`, PR [#239](https://github.com/Kharn27/DoomRPG-RE/pull/239), base `main=f605f855f4d9f9e3b1b6edf47072bb8a3cea6196`. Le développeur a vérifié localement `git rev-parse HEAD=f901938…`, `_Static_assert(sizeof(Render_t)==1348U)` et branche synchronisée. La première capture du 31/10 `device-monitor-261031-000547.log` identifiait encore A (`Render=1356`) ; elle **ne valide pas B**. Un nouveau clean/flash a précédé le fichier B.

**Source matérielle B** : `device-monitor-261031-004416.log`, **1727 lignes de contenu**, boot complet puis deux sessions consécutives `LOAD slot04 → gameplay → EXIT → START → gameplay → EXIT`. Aucune empreinte SHA binaire embarquée : attribution à la campagne utilisateur, au HEAD local contrôlé et à l'assertion/taille réellement journalisées, pas à un SHA extrait du Serial.

## Frontière code B

- `src/Render.h` : les deux champs `Render_t::textureCnt` et `Render_t::spriteCnt` deviennent **desktop-only** (`#ifndef DOOMRPG_ESP32`). Ils restent indispensables dans `src/Render.c` desktop ; ce TU/son ABI ne sont pas modifiés.
- Ils étaient **encore actifs** côté ESP32 dans `ESP32/src/esp_legacy_config_mappings_startup.c`, contrairement à l'hypothèse de départ. La première CI B a justement échoué sur ces références : faux de les qualifier de morts. Correction permanente : garder les comptes dans `MappingPlan_t installedPlan`, propriétaire déjà existant, utiliser ses bornes dans la réutilisation/diagnostic et vérifier les quatre tableaux non-NULL après installation. Pas de nouveau gros owner, pas d'allocation supplémentaire.
- `ESP32/src/render_startup_bridge.c` impose `_Static_assert(sizeof(Render_t)==1348U)`; le garde `ESP32/test/native_render_raster_abi_retirement_host.py` interdit les champs retirés et les accès natifs ; `ESP32/test/native_render_mappings_retirement_host.py` vérifie les comptes du plan natif, témoin de source `4ab5b50f` et la réutilisation sur 4096 cycles hôte.
- **Inchangés intentionnellement** : backing store `/DoomRPG-ESP32.pak`, BSP/arena natifs, géométrie framebuffer 160×120 RGB565 / 38400 B et sortie 320×240 x2, raster et cache, RNG gameplay, gameplay, scripts, sauvegarde, audio, `PlatformVideo_present()`, invariants `shapeData=mediaTexels=NULL`.

**CI code B** verte, avant test : [push #41141371978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141371978) et [PR #41141377102](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141377102), host tests et builds `esp32-cyd`, bringup et trace. Les changements post-PASS sont exclusivement documentaires.

## Preuves boot et mappings

Le boot matériel B affiche explicitement :
```text
Engine structs: Render=1348 Game=0 Canvas=44 Total=2152 bytes
[RENDERCORE] INIT owner=esp-native-bridge bytes=1348
[CORE] Render         used=1364 heap=179424 largest=110580
[CORE] READY stages=5 allocatedObjects=4 heap used=2316 remaining=178912 largest=110580 clip=160x120
[MAPPINGS] Header texelOffsets=592 bitShapeOffsets=1300 textures=152 sprites=252
[MAPPINGS] INSTALLED payload=8376 heap8=153144 largest8=110580 scratch=framebuffer noInflatedHeap=yes
[CONFIGMAP] READY native config handoff and mappings resident
```
Comparaison avec #239A matériel `Render=1356`, `CORE Render used=1372`, `CORE used=2324` : **−8 B** dans le layout Render et dans le root alloué. Le parser utilise toujours 152 textures / 252 sprites et son payload de 8376 B ; aucune régression de chargement mappings n'apparaît dans le test.

## Parcours hardware, ordre et bornes

**Session 1, LOAD V11 slot04 (5604 B) sur Entrance.** `/intro.bsp` CRC `623f34e4`, arène 14095 B FNV `c3882516`, état monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, `MAPFLASH REUSE HIT rebuild=no`. NEXT_WEAPON, collision d'une porte bloquée puis SELECT porte113 4 frames, activation Malwrath322 et trois ripostes projetiles204 **chacune `CLEAR` avant `MONSTERRETAL COMMIT`**. Joueur HP `34→28→23→18`; Malwrath HP `11→7→3→0`, drop Health Vial puis pickup; fermeture différée porte113 avec `HOLD→RELEASE→POST-MONSTER-COMPLETE`. Flak Jacket, secret event15/portes112-111 +5XP, crédits et HUB EXIT. Première sortie :
```text
[RESIDENTRESET] heap8=139980->157988 released=18008 ... empty=1
[SYSEXIT] MENU-READY frame=0f2c9fc3 session=off resident=empty saveWrite=no checkpoint=unchanged
```

**Session 2, START après EXIT.** Player reset, intro `INTRO1 frameFNV=ade0195d`, `INTRODISP recovered=34056` ; BSP et arène identiques, `[ENGINESESSION] FIRST_FRAME map=1 angle=64 frame=71ca7465 walls=8 pixels=4430`. Caisse127 transformée en `Shell Clip` et ramassée ; porte275 ouverture et fermeture post-tour ; dialogues events88/89 opcode8, event79 opcode26, tous repris par opcode19 ; Sm Medkit, munitions et Fire Ext avec message autonome ; **chaîne event60** : dialogs successifs, continuations op19, `DIALOGCHAIN RESUME` mutations `show=1` puis `hide=1 unlock=1` (snapshot topology borné 2408 B). Journal `DIALOGCHAIN OWNER-RELEASE recovered=3568` à EXIT. Deuxième sortie reproduit **exactement le même** `RESIDENTRESET heap8=139980→157988 released=18008 empty=1` et `SYSEXIT MENU-READY frame=0f2c9fc3`.

Les **deux** sessions publient `[ENGINESESSION] READY ... shapeData=0x0 mediaTexels=0x0` et `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`. Aucun `Guru Meditation`, panic, assert failed, watchdog ou corruption heap observé dans les 1727 lignes. Les traces `[NATIVEFRAME] BOUNDARY-INLINE` sont au nombre de **6** (parcours plus large que A), signal préexistant à suivre séparément, pas une preuve de nouveau défaut mapping ; les positions x des projectiles avec `+0x40000000` sont également préexistantes. Ne pas prétendre qu'elles sont corrigées.

## RAM observée (firmware normal, pas bringup)

| Frontière | #239A | #239B | Différence libre |
| --- | ---: | ---: | ---: |
| `sizeof(Render_t)` | 1356 | 1348 | −8 B de struct |
| `CORE READY used` | 2324 | 2316 | −8 B alloués |
| MENU initial heap8 | 153136 | 153144 | +8 B |
| LOAD cache primé heap8 | 112044 | 112052 | +8 B |
| START cache primé heap8 | 112856 | 112864 | +8 B |
| START avec journal dialogue heap8 | 110900 | 110908 | +8 B |
| EXIT menu heap8 | 157980 | 157988 | +8 B |
| Largest8 gameplay / menu | 86004 / 110580 | 86004 / 110580 | constant |

Les +8 B sont **observés**, ne pas généraliser à toutes les frontières ou inférer un gain de vitesse. Dans B, le warm cache LOAD `spriteUs=46172 µs`, `total=93194 µs`, premier MOVE `127595 µs` ; A mesure une autre exécution, dont les timings ne prouvent ni accélération ni ralentissement imputable au layout. Le gameplay de START B est plus long et exerce davantage de scripts.

## Limites, statut de clôture

PASS **ciblé** pour l'ownership des compteurs de mappings, le boot, chargement natif et ces deux sessions de non-régression. Aucun SAVE neuf/roundtrip, endurance longue, toutes cartes ni parité pixel exhaustive ; aucune validation audio. Aucune refonte renderer/buffer et **aucune modification de code après PASS**. Les preuves et limites A restent dans `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`. Étape de clôture : mise à jour **docs-only** `PORTING_STATUS.md`, `DOCUMENTATION.md`, corps PR, contrôle du diff, CI post-doc, puis Ready-for-review ; **merge exclusivement utilisateur**.



---

<a id="record-0b9b619588a34e89"></a>

**Retained source:** `ESP32/MILESTONE_PR240_RENDER_MAP_TEXEL_LISTS.md:1`

# PR #240 — retrait des listes de texels desktop dans Render_t (PASS CYD ciblé, code gelé)

## Base et frontière

Base GitHub `main=37bf3546321572fb31c772d428ecf129c56b1eb3` (merge #239), branche `agent/esp32-render-retire-map-texel-lists`. Ce document réunit le candidat et les preuves du **PASS matériel ciblé après test normal sur CYD**.

Les quatre champs `mapTextureTexels`, `mapTextureTexelsCount`, `mapSpriteTexels`, `mapSpriteTexelsCount` deviennent desktop-only sous `#ifndef DOOMRPG_ESP32`. Le chemin natif ne les alloue ni ne les peuple ; la libération et les vérifications NULL associées sont retirées des gardes de démarrage, première frame et MENU_MAIN START, sans modifier les véritables invariants `shapeData=mediaTexels=NULL`. Le desktop `src/Render.c` et son ABI restent inchangés.

Ne **pas** confondre avec les tableaux vivants `mediaTexelOffsets`, `mediaBitShapeOffsets`, `mediaTexturesIds` et `mediaSpriteIds`, installés par `esp_legacy_config_mappings_startup.c`, ni avec `MappingPlan_t installedPlan`. Les parcours, colonnes, compteurs raster, palettes, BSP immuable, sprite topology, framebuffer et caches restent inchangés.

## Mémoire théorique et validation

Sur ESP32 32 bits, deux pointeurs et deux entiers de quatre octets : `Render_t 1348 → 1332 B` (**−16 B**), assertion de compilation ajustée. Taille `CORE READY used` théorique : `2316 → 2300 B` ; impact heap8 réellement alloué à déterminer sur CYD (granularité malloc). Aucun changement prévu sur les allocations maps/cache/PAK et aucune revendication de gain de temps.

Gardes hôtes modifiés : `native_render_raster_abi_retirement_host.py`, `native_render_runtime_start_host.py` et `native_render_free_retirement_host.py`. Les tests de teardown conservent leurs cycles et contraintes de possession, avec la nouvelle empreinte de corps `Render_freeRuntime=795212f8`. Les chemins desktop et bringup gardent leur propre compilation de référence.

## Validation matérielle et limites

Le candidat doit passer CI host et builds `esp32-cyd`, bringup, trace. L'utilisateur doit vérifier HEAD de branche et assertion `1332U`, effectuer un clean/rebuild/flash du firmware normal, relever au boot `Engine structs: Render=1332`, `RENDERCORE bytes=1332`, `CORE READY used=2300`, PSRAM=0, mappings 152 textures/252 sprites (8376 B), puis LOAD checkpoint slot04 → combat/projectiles/porte/EXIT → START intro/Entrance/dialogues/EXIT. Relever les fingerprints, heap8/largest8, deux `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=0f2c9fc3`, `shapeData=mediaTexels=NULL`, absence panic/WDT. `NATIVEFRAME BOUNDARY-INLINE` et positions x projectile +0x40000000 sont préexistants, à ne pas imputer d'office au retrait.

**Résultat CYD : PASS ciblé sur le code c23d8925...** — `device-monitor-261031-021905.log`, normal `esp32-cyd`. Observations : `Engine structs Render=1332`, `RENDERCORE bytes=1332`, `CORE READY used=2300`, mappings 152/252, 8376B. Heap8 initial menu 153160, LOAD prime 112068, START prime 112880, après EXIT 158004 ; largest8 gameplay 86004 et menu 110580. LOAD slot04 V11 : Malwrath 322, triple projectile204, mort/drop, pickups, secret, EXIT ; START intro/Entrance première frame 71ca7465, caisse, pickups, portes/dialogues, EXIT. Deux resets `released=18008 empty=1`, deux `SYSEXIT MENU-READY frame=0f2c9fc3`, aucune panic/WDT. `shapeData/mediaTexels=NULL`, PSRAM 0.

**Réserve UX :** l'utilisateur constate moins de nervosité dans la zone Malwrath et le flash blanc fixe des pickups. Le flash de 500ms ne bloque pas les mouvements jusqu'à son expiration ; une lease tactile distincte de 120ms retarde le dispatch. La PR #241 distincte vise l'UX sans toucher au retrait Render. Pas de comparaison causale de performance #239B/#240 et pas de PASS de la PR #241. **Code #240 gelé ; ce commit est docs-only. Aucun merge automatique.**



---

<a id="record-8ff21eefe0213486"></a>

**Retained source:** `ESP32/MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md:1`

# PR #244 — bounded BSP sprite admission before immutable decode (CYD PASS)

## Source of truth and separation

GitHub `main=fe3bf6cf005d0f87d534b51daf938c3473b6cdb6` (merged #241); branch `agent/esp32-sprite-bsp-early-admission`, new independent draft PR #244. The tested draft PR #243 remains unchanged and must not be silently merged or folded into this branch. PR #243 reduced `Render_t` by 24 B without modifying sprite rendering; its user reported a slight loss of subjective Doom-like responsiveness. That perception is a genuine **UX reservation**, not a demonstrated #243 timing regression.

The full `device-monitor-261031-201843.log` on #243 measured 344 map sprites, 11 hidden, 333 BSP leaf queries and 9–25 visible candidates; the first 16 instrumented `SPRITEORDER` passes took median 21.6 ms (source record portion ~18–21 ms). Separate presentation frames: MOVE preview median 104.651 ms (25 samples), ROTATE preview median 104.288 ms (20), pickup redraw median 108.607 ms (9), monster combat frame mean 119.980 ms (6). The first 16 scan samples are instrumented; they must not be treated as a representative overall frame rate. No paired #241 timing log is currently available for controlled A/B.

## Precise permanent boundary

`ESP32/src/esp_native_sprite_renderer.c::buildOrder()` first reads the mutable visual byte (including HIDDEN bit 0x80 -> info 0x10000) and runs exactly the original BSP leaf acceptance callback, `mapSpriteVisibleReadOnly()` for previews or `mapSpriteVisible()` for committed renders. A hidden sprite is still skipped before any BSP query, and an invalid leaf (`UINT32_MAX`) still fails closed. **Only when BSP-admitted** does production call `EspMapRuntime_getMapSprite()` and `EspMapSpriteTopology_getEntity()`, merge the original immutable info and visual mask, do resource checks, and insert into the same sorted `Order[64]` with the same sort depth, stats and FNV.

The `DOOMRPG_ESP32_TRACE_SPRITE` profile retains original per-record immutable/entity reads and original state/acceptance logging. No allocation, expanded sprite array, map-wide dynamic pointer graph, extra PAK/SD path, RNG call, gameplay step, projectile cadence, number of animation samples, `PlatformVideo_present()` or shared 38,400 B framebuffer change. Renderer/source compile is covered by normal/bringup/trace CI.

`ESP32/test/native_sprite_bsp_early_admission_host.py` extracts the **actual C function** from the source tree, builds an old-call-order reference from the same function (not a separately written algorithm) and checks normal/preview/trace paths with 344 synthetic sprites, hidden and BSP rejects, identical candidate order/sort/hash/stats, and fail-closed malformed leaf. For healthy frames, expected source/entity decode requests drop from 344 to the BSP candidate count; real duration/subjective improvement **must be confirmed by hardware**, not estimated from host calls.

## Real classic CYD hardware result — PASS targeted, 1 November 2026

**Hardware user feedback:** “Franchement ca marche plutot as mal” (clearly positive, though not a claim of perfect smoothness). The complete log `device-monitor-261101-101936.log` (1303 lines) is the hardware evidence for this milestone; the firmware's boot signature `Render=1332 Game=0 Canvas=44 Total=2136`, `[RENDERCORE] bytes=1332`, `[CORE] READY used=2300`, normal SD/PAK startup and PSRAM=0 all match the **#241 / #244 branch**, not the unmerged #243 1308-byte variant. Github Actions for the tested code `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1` was 77/77 SUCCESS (run #41246087961), and the pre-hardware docs-only `8677d094980f5076d0c22eefe03989ccaa90a53a` CI was also SUCCESS (#41246281612). There is no boot-embedded commit SHA: source attribution is from the user’s selected branch/build procedure together with the hardware layout signature.

**Observed sprite order cost (first 16 instrumented samples):** 344 records per pass, 11 hidden, 333 leaf queries, 7–25 admitted candidates. Median `SPRITEORDER.scanUs=3,082 µs` (**vs #243 median ~21,600 µs, −85.7%**), warm samples clustered 2,834–3,644 µs, first cold sample 16,670 µs. This proves the _measured order-phase reduction in the sampled runs_, not a whole-frame 7× speedup. `recordUs` now measures the cheap mutable visual read in normal builds, so cannot be directly paired with old `recordUs` that included immutable sprite/entity decoding.

**Observed frame timings vs earlier #243 trace (different run and pose distribution; suggestive, not controlled A/B):** move preview frames n=25 median **87,721 µs** vs 104,651 µs (~−16%); rotate completed previews n=8 mean **176,335 µs** vs ~219,000 µs (~−19%); resource-pickup redraws n=8 median **89,152 µs** vs 108,607 µs (~−18%); combat frames n=6 mean **96,150 µs** vs 119,980 µs (~−20%). The actions show no new gameplay wait or extra render samples; these are not latency-from-touch measurements, and the runtime scan only consumes part of each frame.

**Exact gameplay and resources:** START new-game Intro -> Entrance first frame `71ca7465`, native arena `c3882516`, move/rotate/strafe, crate, 5 resource pickups with white blinking 500 ms feedback, doors, dialogue events 88/89/79, automap and HUB then EXIT. LOAD slot04 V11 / `/intro.bsp` restores monsters `beaeaccc`, topology `50e16fe3`, positions `e2a9d90a`, activation `df419482`; door113, Malwrath sprite322 HP 11->7->3->0, **two** three-shot projectile204 retaliation sequences completed and cleared before `MONSTERRETAL COMMIT`, monster drop/health vial, Flak Jacket and secret +5XP, then EXIT. One source `NATIVEFRAME BOUNDARY-INLINE` witness and high-bit projectile x positions are pre-existing known observations; not silently “fixed” by this perf change.

**Memory and teardown:** heap8 menu 153160, START prime 112880, LOAD prime 112068, after both EXIT 158004, largest8 gameplay 86004 / menu 110580, same #241 baseline (and **24 B less free than the independent unmerged #243**, as expected). Two `[RESIDENTRESET] ... released=18008 ... empty=1`; two `[SYSEXIT] MENU-READY frame=0f2c9fc3`, zero save writes. `shapeData=mediaTexels=NULL`, `HEADROOM_OK` twice, no panic/WDT/UNSUPPORTED/fatal in supplied log. No observed loss of activation, automap reveal, dialog/script continuation, or combat ordering.

**Conclusion:** Targeted **CYD hardware PASS, software PASS, measured order-phase acceleration, positive user UX feedback**. Code is frozen at `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`; later commits are documentation only. PR #244 can be marked ready for review/merge by user; **never auto-merge**. PR #243 remains an independent draft with its own subjective-responsiveness reservation. Not validated: all maps/monsters/weapons, sound, exhaustive pixel parity, thermal/endurance, or precise causal touch-to-pixel A/B.

## Original hardware itinerary (historical pre-test plan)

1. GitHub Actions host parity (normal+trace), original host suite, normal `esp32-cyd`, bringup, trace and audits pass before asking for CYD run. Build locally only if actually available; don't pretend a host build occurred otherwise.
2. On the classic CYD, clean upload firmware normal `esp32-cyd` from the exact head of this branch. Boot should reflect **main/#241 layout `Render=1332`**, not the unmerged #243 layout 1308. PSRAM=0 and `shapeData=mediaTexels=NULL` must remain. Explicitly avoid conflating #243 and #244.
3. Compare a same-route Entrance traversal with quick FORWARD/STRAFE/TURN inputs plus pickups and dialogues. Then LOAD V11 slot04: door113, Malwrath sprite322, three projectiles 204 per counterattack, kill/drop/pickup/secret and EXIT. Include `SPRITEORDER`, `SPRITEPHASE`, `VIEWANIM`, `PLAYERRES`, `MONSTERATKVIS`, `MALWRATHPROJECTILE`, `MONSTERRETAL`, heap8/largest8 and exact reset/fingerprint witnesses. Confirm image continuity and subjective fluidity.
4. Look for non-regression of monster activation, automap reveal, preview-only world mutation, native input immediacy, FNV, cache/PAK, two `RESIDENTRESET released=18008 empty=1` and two `SYSEXIT MENU-READY frame=0f2c9fc3`. Runtime no crash/watchdog. **Record subjective response separately** from numeric timings.
5. No hardware PASS, measured speedup or merge-ready declaration before actual Serial + user feedback. If software/hardware fails, correct code on this branch and rerun. After hardware PASS freeze code, docs-only closing commits, then user decides merges.

Status before the 1 November test: **software CI SUCCESS (77/77), real CYD pending, PR draft**. The authoritative result is the hardware PASS section above. Code/test head `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`; [GitHub Actions 41246087961](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246087961) validated host tests, normal `esp32-cyd`, bringup, trace, source audits and artifact upload. No local firmware build or hardware test claimed.

**Profiling comparability:** `SPRITEORDER.scanUs` measures the complete ordering pass and is the proper before/after metric for this milestone; `recordUs` becomes visual-only on normal frames and full-record on trace builds, so do **not** compare its new sub-breakdown directly with #243 as if the boundary stayed fixed. The first 16 instrumented renders remain a sample, not an FPS assertion.



---

<a id="record-becf101603eb30d9"></a>

**Retained source:** `ESP32/MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md:1`

# PR #247 — désengagement de 1 024 octets de Render_t vers EspNativeTrig (PASS matériel — code gelé)

## Source de vérité, lignée et portée

- Dépôt : `Kharn27/DoomRPG-RE`. Branche unique `agent/esp32-render-extract-native-sintable`, PR [#247](https://github.com/Kharn27/DoomRPG-RE/pull/247), basée sur le **main initial** `653cae0695bc0a9cabd6fa12cfa31cfde0147764` (merge PR #246). **Firmware matériel testé** sur le commit de code `ebf893280db1f91dc81584894b1b41145fa97809`. Aucun merge de #247 effectué par l'agent.
- Durant le test, **main a évolué** vers `b9c49239857309308051196d7ad95f1b02140a99` (merge indépendant de la PR #248 orientation). Ne pas présenter le code combiné après un éventuel merge comme ayant été revalidé par ce log ; il faudra un smoke test ciblé si nécessaire. Pas de rebase du code testé pour cette clôture.
- Frontière : `src/Render.h` met `sinTable[256]` derrière `#ifndef DOOMRPG_ESP32`, préservant la référence desktop et supprimant le champ du Render_t CYD (normal, bringup, trace). `ESP32/src/esp_native_trig.c` possède l'unique table de 256 × int32 en BSS, chargée depuis les **mêmes 1 024 octets little-endian de `/sintable.bin` PAK**. `EspNativeTrig_view()` est NULL avant installation et les trois consommateurs first-frame, BSP visibility et sprite renderer refusent l'absence de table (fail-closed). Pas de calcul trigonométrique substitutif, pas de ZIP runtime ni de miroir map-wide.
- Taille `Render_t` compilée sous assertion statique : **1228 → 204 octets (−1024, −83,39 %)**. La table est transférée en BSS ; **ne pas prétendre un gain net de RAM de 1024 octets**. Le log utilisateur commence après le boot : il **ne montre pas** la ligne `Engine structs: Render=204` ni `CORE used`, bien que le build ait passé l'assertion de taille. `Game=0` et `Canvas=44` sont des références au dernier boot antérieur, pas des valeurs directement relues dans cet extrait.

## CI du candidat de code

- [Push #41545296838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545296838) : SUCCESS.
- [PR #41545347712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545347712) : SUCCESS.
- Builds normal `esp32-cyd`, bringup, trace ; tests hôte d'intégrité `EspNativeTrig` (4096 cycles exacts, données little-endian, invalides fail-closed), startup Render, ABI native et audits des exports legacy tous passés. Cela n'est pas une validation de performance hardware.

## Test sur vrai classic CYD, firmware normal — PASS (3 novembre 2026)

L'utilisateur a flashé le candidat et fourni le log Serial START + LOAD slot04 V11, puis déclaré : « wow 83% !!! Et bah on le sent meme pas !!! Trop bien ». **Pas de perte perceptible de nervosité** ; aucune comparaison instrumentée de latence de rendu ne doit être prétendue.

- Menu : `heap8=153264 largest8=110580`. `MAINSTART` valide `framebufferFNV=fec57f30` et `shapeData=mediaTexels=NULL`. Intro complète, libération de l'état transitoire `33884 B`, passage à Entrance ; `MAPRT arenaBytes=14095 arenaFNV=c3882516` et **`ENGINESESSION FIRST_FRAME frame=71ca7465`** inchangés.
- **START** : caisses et pickups (bullet clip, armor shards, Fire Ext + aide), flash blanc pulsé et expiry, mouvement axial et strafe, rotations 2 frames, dialogues événements **88, 89 et 79** avec `DIALOGCHAIN RESUME opcode=19`, porte275 ouverture puis fermeture différée après tour, CROSS `copies=4 accounting=1`, HUB/SYS/EXIT. Aucun événement 84 n'apparaît dans **ce** log : ne pas l'inventer.
- **LOAD slot04** : lecture V11 `5604 B`, BSP `c3882516`, état monstre/topologie/position/activation restauré exactement **`beaeaccc / 50e16fe3 / e2a9d90a / df419482`**. Porte113, Malwrath sprite322 (subtype6) reçoit **11→7→3→0 HP**. **Deux** ripostes observées, chacune trois tirs projectile204 avec `MALWRATHPROJECTILE CLEAR` avant `MONSTERRETAL COMMIT`; dégâts joueur et RNG commit après animation. Mort + XP6, **drop medkit effectivement visible puis ramassé**, secret event15 +5XP, HUB/EXIT.
- **Mémoire observée** : `heap8 menu/START prime/LOAD prime/EXIT = 153264 / 112976 / 112160 / 158108 B`, contre #246C `153264 / 112984 / 112172 / 158108 B` : delta **0 / −8 / −12 / 0 B**. Largest8 jeu `86004`, menu `110580` inchangés. `RAMBUDGET ... HEADROOM_OK` aux deux démarrages de session. Pas d'inférence de gain/perte de FPS à partir de trajets différents.
- **Cycle propre** : **deux** `RESIDENTRESET released=18016 empty=1`, **deux** `SYSEXIT MENU-READY frame=0f2c9fc3 session=off resident=empty saveWrite=no`. Absence de WDT/panic dans les lignes fournies, shapeData/mediaTexels NULL au START/ENGINESESSION/EXIT. Pas de nouveau SAVE écrit ; backend audio encore silent.
- `NATIVEFRAME BOUNDARY-INLINE` et les coordonnées `1073743xxx` du projectile204 restent des diagnostics déjà connus ; ce jalon ne les corrige pas. Aucun test de toutes les cartes, endurance, orientation #248 après merge, ni SAVE neuf.

## Clôture et garde de merge

**PASS matériel du seul commit de code `ebf893280db1f91dc81584894b1b41145fa97809`** ; aucun correctif firmware après test. Ce rapport, `ESP32/PORTING_STATUS.md` et `ESP32/DOCUMENTATION.md` forment une clôture **docs-only**. Recontrôler push/PR CI du SHA de docs et vérifier diff `ebf893280db1f91dc81584894b1b41145fa97809..HEAD` limité à ces trois chemins ; alors marquer #247 prête pour revue, **sans merger**. Vérifier la mergeabilité avec le main #248 (pas de rebase silencieux), et refaire un smoke test après combinaison si souhaité.



---

<a id="record-6a81135321cc0b57"></a>

**Retained source:** `ESP32/MILESTONE_PR252_RENDER_COUNTERS.md:1`

# PR #252 — Retrait des compteurs desktop du Render : PASS CYD

6 novembre 2026. [PR #252](https://github.com/Kharn27/DoomRPG-RE/pull/252), branche `agent/esp32-retire-render-palette-ledger`.

**Code matériel testé :** `00145d2db104607b7127a8c51cb6ce4b7432fa1e`. **Rebase code équivalent :** `64a84be127a016b01a71210f65490a2ff42dced7` sur `main=b2f4878f9f08fcc3a4eced553061b8884319b6fb`. Trois commits rejoués sans modification des sept fichiers de code/tests, sans chevauchement avec #251 LOADING. **Pas de flash distinct du firmware combiné post-rebase.**

`Render_t::paletteMemory`, `spriteCount`, `spriteRasterCount` sont maintenant desktop-only ; `Render_t` ESP32 **204→200→192 B**. Seuls calculs de ledger, resets et snapshots inutilisés disparaissent ; palettes bin/RGB565 et alloc/OOM, vrai cache `spriteLeafCache.spriteCount`, compteurs lignes/nœuds, renderer, PAK, RNG, frame 38400 B, save V11 et gameplay restent inchangés. Aucun gros buffer ou ZIP runtime. CI code testé : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41934796321) et [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41934803513) : hôte + normal/bringup/trace.

**Vrai classic CYD, firmware normal :** `device-monitor-261106-001102.log` (1693 lignes). POWERON, ESP32-D0WD-V3/240 MHz, 4 MB flash, PSRAM 0 ; PAK 241 ; `Engine structs: Render=192 Game=0 Canvas=44 Total=996`, `RENDERCORE INIT bytes=192`, CORE Render used=208, palettes READY 3280 entrées/6560 B, framebuffer partagé 38400 B. START→intro→Entrance, arène 14095/c3882516, first frame 71ca7465 ; déplacements/rotations/strafe, pickups, dialogue 26 avec continuation 19, portes, HUB et EXIT. LOAD V11 slot01 Junction arène 8867/bc432a0f ; porte et transition Junction→Sector1 `NATIVECHANGEMAP COMMIT sourceMap=9 targetMap=2`, puis session READY et combats. LOAD V11 slot09 Entrance, autre combat. Neuf `MONSTERRETAL COMMIT` avec fin de l'animation puis résolution, rollback des RNG probes. Quatre `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY frame=13074b1a`, `saveWrite=no`, `shapeData/mediaTexels=NULL` aux frontières observées. Pas de panic/Guru Meditation/FAILED/ERROR dans ce log.

**RAM8 observée (ne pas prétendre gain heap causal de 12 B) :** menu initial 153252 ; Entrance 112156 avant dialogue ; Junction 121736 ; Sector1 115008 au cache ; retour MENU_MAIN 158096. Largest8 jeu 86004, menu 110580 ; `HEADROOM_OK`, `ALIVE` stable.

**Limites :** aucun SAVE nouveau, audio audible, INVERSE, tous BSP, crash recovery, parité pixel TFT ou A/B de cadence. `BOUNDARY-INLINE` et `COMBAT-INPUT-BLOCK queued=no` sont observés, non attribuables ici. Pas de commentaire séparé sur le ressenti visuel. **PASS matériel ciblé, code gelé, clôture documentaire seulement**. Rebase + merge demandés explicitement par l'utilisateur, sous réserve des CI du HEAD rebasé et des règles GitHub.

CI rebase code : [push #42128868800](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42128868800) et [PR #42128875700](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42128875700), **SUCCESS**. Toute CI de clôture documentaire reste un témoin distinct du test CYD physique.



---

<a id="record-d91ce17a21843a49"></a>

**Retained source:** `ESP32/MILESTONE_PR255_RENDER_HALF_SCREEN_GEOMETRY.md:1`

# PR #255 — retrait des intermédiaires de géométrie desktop : PASS matériel CYD

Date : 6 novembre 2026. [PR #255](https://github.com/Kharn27/DoomRPG-RE/pull/255) ; branche `agent/esp32-retire-render-halfwidth-fracheight` ; main initial exact `fca4118f5efc595519380eadb06bcc18541306ec`.

## Portée validée

Le code natif supprime seulement `Render_t::halfScreenWidth` et `Render_t::fracHalfScreenHeight`, inutilisés par les renderers ESP32 ; champs desktop et desktop `Render_setup` inchangés. `halfScreenHeight` et **`fracHalfScreenWidth = ((screenWidth / 2) << FRACBITS) - 0x8000`** restent présents et conservent le résultat arithmétique antérieur. Aucune altération voulue de projection murs/sprites, cadrage, ordonnanceur, animation, gameplay, RNG, PAK, framebuffer ou save. `sizeof(Render_t)` : **192 → 184 octets**, retrait de huit octets de structure et non benchmark de heap. Source/ABI tests sur `src/Render.h`, `ESP32/src/engine_stubs.c`, `ESP32/src/render_startup_bridge.c`, `ESP32/test/native_render_setup_retirement_host.py` et `ESP32/test/native_render_raster_abi_retirement_host.py`.

Code testé sur CYD : **`334dadd333ffc7f9e6dd4c1e7a70ecb47784704e`**. Premier commit `8a273045e705902cac0bce211bbd2893b22ad41c`, puis correction strictement host-only de l'ordre d'assertions (aucune variation du firmware). Garde setup FNV `dfb8ef59`, 4096 cycles normal/pair/impair/réentrée et trois OOM, scans d'absence de lecteurs natifs, ABI desktop préservée. CI finale avant test matériel [push #42131517844](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42131517844) et [PR #42131524196](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42131524196) : **SUCCESS**, tests hôte + builds `esp32-cyd` normal, diagnostic et trace. L'échec CI antérieur était un test Python faisant référence à `body` avant son initialisation, corrigé avant les deux SUCCESS.

## PASS sur le vrai classic CYD (firmware normal)

Log utilisateur **`device-monitor-261106-005000.log`**, **1 503 lignes** et appréciation directe **« Impeccable... »**. POWERON, ESP32-D0WD-V3/240 MHz, 4 MB flash, PSRAM zéro, PAK 241, framebuffer 160×120 RGB565/38400 B. `Engine structs: Render=184 Game=0 Canvas=44 Total=988 bytes`, `[RENDERCORE] INIT owner=esp-native-bridge bytes=184`, `[CORE] Render used=200`, `[RENDERSTART] READY`, `palettes loaded: entries=3280 bytes=6560`.

START → intro/Entrance `14095 B / c3882516`, première frame `71ca7465`, mouvements/rotation/strafe, pickup, porte275 avec fermeture différée, HUB puis EXIT. LOAD V11 slot06 → Entrance, porte459 → **MISSION COMPLETE** écran `LEVELSTATS PRESENT` et ACK → **Junction `NATIVECHANGEMAP COMMIT sourceMap=1 targetMap=9`** `8867 B / bc432a0f`, déplacements, dialogue, HUB. LOAD V11 slot04 → Entrance, combats contre Malwrath322, projectiles 204 drainés avant les **deux `MONSTERRETAL COMMIT`** sur le joueur, animations et hit-feedback, puis EXIT. **Deux `SYSEXIT MENU-READY frame=13074b1a`** et **quatre `RESIDENTRESET ... empty=1`**. **Quatre `HEADROOM_OK`** ; `shapeData=0x0 mediaTexels=0x0` vérifié aux frontières (11 occurrences). Aucun `Guru Meditation`, `panic`, `WDT`, `FAILED` ni `ERROR` dans ce log.

Heap8 stable : menu initial **153260**, Entrance actif **112156**, après LOAD V11 **112152**, Junction **121776**, retour menu **158104 B** ; largest8 gameplay **86004**, menu **110580**. Aucun nouveau SAVE écrit (EXIT `saveWrite=no`), aucune preuve comparative A/B chiffrée de fréquence de rendu, ni exercice de toutes cartes, dog-familiar, orientation INVERSE ou audio.

## Décision

**PASS matériel ciblé et ressenti utilisateur positifs.** Le code est gelé après le test. Ce rapport est **docs-only**, à faire suivre de CI de clôture avant merge de #255 expressément demandé par l'utilisateur. Ne pas confondre les impacts sur les monstres déjà présents (`HITFX`) avec les impacts des monstres sur le joueur : prochain jalon autonome, inventaire exhaustif des visuels desktop et parité hôte de toutes les branches, sans exiger une session CYD par catégorie de dégâts.



---

<a id="record-db1f9c031c760ab6"></a>

**Retained source:** `ESP32/MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md:1`

# PR #260-C/D/E — Render_t=160 et frontière modal HUB : PASS matériel classic CYD

**8 novembre 2026**, branche unique `agent/esp32-render-retire-desktop-screen-origin`, [PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260). **Dernier commit de code éprouvé sur le CYD : `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`** ; précédé du correctif async `e4c17cc1b9be8263e3f8ae0fa8dc81aa3199c70b` et du retrait ABI `a5eb604d5f285fc9a8f74a5bcbc4ea033b0d54b8`. Suite de la synchronisation avec `main=fcdce5cdef9bea63dbd52059fe4d66affccdbe83` (PR #262, changements LOAD GAME indépendants), les commits ultérieurs ne modifient pas le code propre à cette PR.

## Frontière source et invariants

Le retirement natif-only de `Render_t::viewAngle` et `Render_t::spanMode` conserve les champs de l'oracle desktop/géométrie et le **vrai angle** de `EspPlayerViewState`. `Render_t` est passé de **168 à 160 octets** (et **184 à 160** sur l'ensemble de la PR #260), sans affecter la structure logique 160×120 RGB565, le viewport 160×80 à (0,20), le PAK natif, les mécanismes de combat ni l'allocateur. `shapeData == NULL` et `mediaTexels == NULL` restent des invariants.

L'incident remonté en combat Malwrath à l'ouverture de la grille était un conflit de propriétaire d'affichage, **pas un panic CPU démontré** par le Serial. Après `[HUB] OPEN page=weapons`, `servicePlayerPainExpiry()` pouvait rendre le monde pendant que le HUB détenait le framebuffer. Le correctif `e4c17cc` garde le HUB comme barrière pour les cinq rendus asynchrones `serviceHitExpiry`, `servicePlayerPainShake`, `servicePlayerPainExpiry`, `serviceGibAnimation`, `serviceExpiry`. Les expirations restent dues jusqu'à reprise du monde ; aucune mutation gameplay n'est supprimée.

Le test matériel suivant (`device-monitor-261108-024933.log`) a révélé une seconde fuite : `[HUBWGRID] FRAME` puis `[PLAYERIMPACT] PAINT probe=1 sprite=184 frame=2/2` avant `[HUB] FRAME`. Le correctif `ab1c51fd` emprunte **`__real_Esp32PlatformVideo_present()`** dès que le HUB possède l'écran, avant les décorateurs impact/HIT/GIB/sang et le feedback monde. Ce chemin ne rajoute aucun framebuffer, allocations, temporisation de saisie, accès ZIP ou mutation RNG.

## Validation CI

Pour `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`, [CI push #42436230988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436230988) et [CI PR #42436234682](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436234682) : **SUCCESS**, 98 étapes réussies chacune, y compris compilation `esp32-cyd` normale, bringup, trace et tests hôte de la présentation modal→monde→modal avec les fonctions de production. Ces CI ne remplacent pas un test visuel sur le CYD.

## Validation matérielle sur le véritable CYD

**Confirmation explicite utilisateur : « Impeccable tu vas pouvoir merger ces belles modifs ».** Le Serial collé avec cette acceptation contient un LOAD de `/DoomRPG-ESP32-slot04.sav` vers Entrance, le combat réel face au Malwrath, trois salves de projectiles, impacts natifs `sprite=184` et ouvertures/fermetures de la grille pendant et après la fenêtre de dégâts.

- **Premier parcours :** `[PLAYERPAINFX] EXPIRE ... frame=15807524`, `[HUBWGRID] FRAME weapons=12/12`, `[HUB] FRAME paint=1 page=weapons frame=7c1aa8ce`, `[HUB] CLOSE n=1 ... exact=yes exactHud=yes exactBottom=yes`. Aucun `PLAYERIMPACT PAINT` entre `HUBWGRID FRAME` et `HUB FRAME`.
- **Parcours pendant l'effet de dégâts :** après `[PLAYERIMPACT] PAINT probe=2 ... frame=0/2`, `[PLAYERPAINFX] FIRST-PRESENT ... visibleWindowMs=500`, `[RESIDENTGAMEPLAY] QUEUE ... action=WEAPON_MENU`, `[HUBWGRID] FRAME weapons=12/12`, `[HUB] FRAME paint=2 page=weapons frame=dbc44f56`, `[HUB] OPEN n=2`. Pas de `[PLAYERIMPACT] PAINT` entre la grille et son `HUB FRAME`; validation visuelle déclarée par l'utilisateur. `[HUB] CLOSE n=2 ... exact=yes exactHud=yes exactBottom=yes`, suivi de `[PLAYERPAINFX] EXPIRE ... frame=de4b0bad` après reprise du monde.
- **Autres mutations :** `[WEAPONCONTROL] COMMIT ... weapon=1->2` sans tour avancé, coups sur Malwrath et dégâts reçus, puis menu inventory→system→EXIT : `[RESIDENTRESET] ... empty=1`, `[SYSEXIT] MENU-READY ... session=off resident=empty`. Les préconditions d'impact n'interfèrent plus avec le HUB.
- **Mémoire :** `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`, `heap8=109780` à l'initialisation puis `heap8=109740` / `largest8=86004` stable pendant le combat, `shapeData=0x0`, `mediaTexels=0x0` sur `ENGINESESSION READY`. Aucune séquence panic/WDT n'est montrée dans cet extrait de Serial.

**Limites de preuve :** la capture finale est un extrait collé, et non un log série intégral ni un contrôle d'endurance exhaustif. La disparition de la trace est validée par l'acceptation visuelle de l'utilisateur, appuyée par les marqueurs de composition ; les autres cartes, types d'impact et thèmes restent hors périmètre de ce test. Les lignes de mesures RAM viennent du firmware normal `esp32-cyd` déclaré par le testeur ; les builds CI ne prouvent pas la RAM physique.

## Clôture

Milestone fonctionnel matériellement **PASS**, prêt à merger après commits **docs-only** et dernière vérification CI du HEAD réconcilié. La branche a été synchronisée avec le `main` actuel par commit à deux parents `2de4519da6d2ebb798ddcbdfcf67fafcade492f6` sans forcer ni écraser le travail concurrent. Aucune fusion vers `main` ne doit être prétendue avant retour explicite de l'API GitHub.



---

<a id="record-c95d6da3076c9e9c"></a>

**Retained source:** `ESP32/MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md:1`

# PR #260-B — retrait des compteurs de raster : PASS matériel ciblé classic CYD

**8 novembre 2026** ; branche unique `agent/esp32-render-retire-desktop-screen-origin`, [PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260). **Commit code éprouvé :** `b323fee6213f7195370a66bd68ebbd591df0e593`, parent `09e4f2f9b3394173259ae2df219d818c203e612e`. CI hôte et firmwares normal/bringup/trace : [#42430844225](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42430844225), **SUCCESS** (97/97 étapes du job, aucun échec).

## Frontière

Les compteurs desktop `Render_t::lineRasterCount` et `nodeRasterCount` sont retirés des trois profils ESP32 et des snapshots privés de `esp_native_first_frame.c`, `esp_native_bsp_visibility.c`, `esp_native_sprite_renderer.c`. Ils restent déclarés sous garde desktop/oracle `DOOMRPG_ESP32_GEOMETRY_ORACLE`. `lineCount` et `nodeCount`, les opérateurs de projection et le clipping demeurent inchangés. `sizeof(Render_t)` **176 → 168 octets** ; gain de **8 octets de structure**, pas preuve d'un gain équivalent de heap. Pas de modification du PAK, des buffers média, du gameplay, des sprites, du RNG ni des animations.

## Capture et preuve

Fichier fourni `device-monitor-261108-014743.log` : **1 765 lignes / 215 163 octets**, démarrage normal `POWERON_RESET` (le log commence par un `[ALIVE]` antérieur), ESP32-D0WD-V3 / 240 MHz, 4 MB flash, aucune PSRAM. `Engine structs: Render=168 Game=0 Canvas=44 Total=972 bytes`; `[RENDERCORE] INIT ... bytes=168` ; `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=1280B`; framebuffer unique `160x120 RGB565 / 38400 B`, PAK 241 entrées.

**START neuf** → intro/Entrance : première frame `71ca7465` identique au précédent témoin #260-A ; mouvements, rotations/strafe, une porte animée 275 et fermeture différée, caisses/ressources, dialogues 26 et 8, reprise de script avec mutation d'état, HUB puis EXIT. **LOAD V11 slot04** → Entrance, restitution checkpoint de ressources/script/topologie et monstres ; première interaction, HUB/SYSTEM/LOAD puis retour HUB avec `[HUB] CLOSE n=1 exactHud=yes exactBottom=yes menuUnderlayRestore=exact` ; porte113, Malwrath sprite322, trois ripostes complètes avec animation/projectile et commits non létaux (HP 34→30→23→17), trois `PLAYERPAINFX FIRST-PRESENT` puis trois `EXPIRE`, trois `MONSTERCOMBAT COMMIT` (dernier létal hp11→7→3→0), DROP et exploration, second `[HUB] CLOSE n=2 exactHud=yes exactBottom=yes`. Deux `RESIDENTRESET empty=1` et deux `SYSEXIT MENU-READY frame=6221bb63`. 

**Mémoire :** les deux `[RAMBUDGET] RESERVE` = `HEADROOM_OK`, avec `margin8=53248` et `52432` ; gameplay `[ALIVE] heap8=109780` puis `109776` et `109736`, `largest8=86004`; retour menu `heap8=155720 largest8=110580`. `shapeData=0x0 mediaTexels=0x0` aux deux entrées gameplay et teardown ; `PSRAM=0`. Aucun `Guru Meditation`, panic, WDT, `FAILED` ou `ERROR` dans la capture. L'intention audio demeure `backend=silent`.

**Décision : PASS matériel fonctionnel ciblé pour `b323fee6213f7195370a66bd68ebbd591df0e593`** et clôture de la sous-frontière #260-B. Pas de photographie TFT ni comparaison pixel-à-pixel complète, pas d'A/B de performance, pas de preuve d'un SHA embarqué dans le fichier Serial, pas de validation de tous les BSP/monstres/audio. Premier reset `POWERON_RESET` non attribué à un watchdog.

**Suite demandée par l'utilisateur :** poursuivre un nouveau retrait borné **sur la même branche #260**, avec son propre commit de code, sa propre CI et son propre essai CYD. Le présent PASS ne vaut pas validation automatique du code suivant. Aucune fusion dans `main` par l'agent.



---

<a id="record-7b7461fabf4c64eb"></a>

**Retained source:** `ESP32/MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md:1`

# PR #260 — retrait de l'origine viewport desktop : PASS fonctionnel CYD ciblé

**Date :** 8 novembre 2026. **PR :** https://github.com/Kharn27/DoomRPG-RE/pull/260. **Branche :** `agent/esp32-render-retire-desktop-screen-origin`. **Base exacte :** `ab27bb23d3881bf95e354bef03df55089350f0f7`. **Code observé/testé dans le contexte de la PR :** `995ff6aead71dbf9fd441494e37fbe1c9c591675`. Le fichier Serial ne porte pas lui-même de SHA firmware embarqué : attribution par la session de test et l'ABI `Render_t=176`, pas par une signature binaire indépendante.

## Frontière et régression de code

Retrait de `Render_t::screenX` et `screenY` sur les profils ESP32 normal/bringup/trace. Ces champs restent présents pour le desktop et l'oracle hôte `DOOMRPG_ESP32_GEOMETRY_ORACLE`. Le `SDL_Rect` de setup conserve l'origine pour le message `[RENDERCORE] SETUP`, et les consommateurs natifs BSP, première frame, sprite, gameplay, arme et COLORSTATS/BMP lisent les constantes `DOOMRPG_VIEWPORT_X/Y` de `platform_video_config.h`. Aucune autre allocation, duplication de framebuffer, décompression ZIP runtime, modification gameplay ou RNG introduite.

ABI souhaitée **184 → 176 octets** (gain de 8 octets **par structure**, pas un gain mesuré de heap), `sizeof(Render_t)==176U`, FNV test de setup `14bba767` ; tests hôtes 4096 cycles, parité pair/impair, réentrance, trois OOM et gardes de présence de lecteurs natifs. CI du commit code [#42429005622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429005622) : **SUCCESS** (tests hôte, `esp32-cyd` normal, `esp32-cyd-bringup`, `esp32-cyd-trace`). Les échecs intermédiaires ayant révélé des consommateurs oubliés ont été corrigés sur la même PR avant cette CI.

## Preuve Serial sur classic CYD

**Capture utilisateur :** `device-monitor-261108-012736.log` ; 1 447 lignes, 171 529 octets. La capture débute par cinq `[ALIVE]` puis contient un `POWERON_RESET` et un boot complet ; le log ne permet pas d'attribuer la cause du redémarrage initial. ESP32-D0WD-V3 à 240 MHz, flash 4 MB, **PSRAM=0**, PAK natif 241 entrées et framebuffer logique **160×120 RGB565 / 38 400 B**.

- `[RENDERCORE] INIT ... bytes=176` ; `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=1280B` ; `Engine structs: Render=176 Game=0 Canvas=44 Total=980 bytes`. Le rendu natif initialise le framebuffer et les palettes sans échec.
- **START neuf** → intro → Entrance : `[MAPRT] READY arenaBytes=14095 arenaFNV=c3882516` ; `[ENGINESESSION] FIRST_FRAME ... frame=71ca7465` (même FNV de première frame que le témoin PR #255) ; mouvements, rotations, strafe, porte 275 et fermeture différée, pickups, dialogues 8/26 et reprises `EV_NEXTSTATE`, HUB puis EXIT sans écriture de sauvegarde.
- **LOAD V11 slot04** → Entrance : restauration d'état spatial et des monstres, `[ENGINESESSION] RESUME-VISIBLE`, arme suivante, porte 113, Malwrath sprite 322 : deux `[MONSTERRETAL] COMMIT` non létaux, deux `[PLAYERPAINFX] FIRST-PRESENT` suivis de deux expirations, 18 frames `[MALWRATHPROJECTILE] FRAME`, trois `[MONSTERCOMBAT] COMMIT` (dernier létal, cadavre), puis déplacement, porte et second HUB/EXIT.
- **Deux** `[ENGINESESSION] READY`, **deux** `[TRANSITIONLOAD] RELEASE`, **deux** `[RESIDENTRESET] ... empty=1` et **deux** `[SYSEXIT] MENU-READY frame=13074b1a`. `shapeData=0x0` et `mediaTexels=0x0` aux deux entrées gameplay et au teardown.
- **RAM :** session neuve `[ALIVE] heap8=109776 largest8=86004` ; session rechargée `heap8=109732 largest8=86004` stable sur plusieurs messages. Deux `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK` avec `margin8=53244` et `52428`. Retour menu après le second EXIT : `heap8=155712 largest8=110580`.
- Aucune ligne `Guru Meditation`, panic, WDT, `[... ] FAILED` ou erreur fatale de gameplay dans cette capture. Les sept `[NATIVEFRAME] BOUNDARY-INLINE` et les nombreux `[NATIVESPRITE] CROSS` sont des diagnostics présents hors de ce changement ; aucun lien de régression établi.

## Décision et limites

**PASS matériel fonctionnel ciblé de l'ABI et des parcours rendus observés**, corroboré par la CI complète. **Pas de PASS visuel pixel-perfect** : pas de capture TFT ou de comparaison A/B de tous les pixels/framerate avec le firmware précédent. Les 8 octets sont une économie de structure, pas une mesure de diminution de heap libre. Pas de validation de tous les BSP, orientation INVERSE, sauvegarde nouvelle, audio audible, familiar/gib, ni fermeture `[HUB] CLOSE` (deux HUB quittés par EXIT). Le premier reset `POWERON_RESET` n'est pas une preuve de watchdog. La preuve de log n'embarque pas le SHA firmware.

**Geler le code `995ff6aead71dbf9fd441494e37fbe1c9c591675`** ; post-test, seulement ce commit de documentation. Vérifier la CI documentaire puis sortir de Draft pour laisser à l'utilisateur le merge éventuel. Ne jamais merger automatiquement dans `main`.



---

<a id="record-1765874a5d072e0e"></a>

**Retained source:** `ESP32/MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md:1`

# PR #266-B — retrait des compteurs de parcours BSP de Render_t : PASS matériel CYD

**8 novembre 2026.** Repo `Kharn27/DoomRPG-RE`, PR [#266](https://github.com/Kharn27/DoomRPG-RE/pull/266), **même branche** `agent/esp32-render-retire-frac-half-width` et `main=bb3c03fde1bcafd83656f40893de142c094e3416`. **Code B testé et gelé : `9899d2af07429dd00923cc73a3cf6ce604a29002`**. Capture réelle `device-monitor-261108-040005.log`, **1568 lignes / 187372 octets**. L'utilisateur a demandé « Si c'est good on conitnu sur cette branche », en soumettant cette capture : acceptation conditionnée au verdict matériel, sans demande de merge.

## Frontière B

- **`Render_t` ESP32 : 156 → 148 octets** (-8 octets de structure), `Engine structs: Render=148 Game=0 Canvas=44 Total=952 bytes`, `[RENDERCORE] INIT owner=esp-native-bridge bytes=148` constatés au démarrage réel.
- Les vieux miroirs `Render_t::lineCount` / `Render_t::nodeCount` restent en **desktop et oracle géométrique** seulement ; ils sont absents des trois profils ESP32. Retrait des snapshots et mutations sans propriétaire dans `esp_native_bsp_visibility.c`, `esp_native_first_frame.c`, `esp_native_sprite_renderer.c`.
- Le parcours de première frame conserve son diagnostic de nœuds `FirstFrameWork.nodesTraversed` dans son scratch **heap-transient**, et le compte de lignes candidates `work->lineCandidates`. Le propriétaire de visibilité BSP conserve `state->nodes` ; les inventaires immuables `EspMapRuntime.nodeCount/lineCount` et les comptages de sprites restent inchangés.
- Aucun nouveau framebuffer, atlas, ressource PAK, allocations résidentes, sprite/monstre/entity hérités, ZIP runtime, RNG ni intervention sur input, tour ou présentation.

## CI logicielle

Code B initial `0cbd7d9060af6953a28cf61cda12ced7c40ceb7b`, correction uniquement du nom de pointeur `r->numLines` d'une assertion de test au commit `9899d2af07429dd00923cc73a3cf6ce604a29002`. Sur le dernier SHA, [CI push #42440393287](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440393287) **SUCCESS (99 étapes / 0 échec)** et [CI PR #42440396940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440396940) **SUCCESS**. Tests hôte renforcés pour l'ABI (148), la conservation du diagnostic de première frame, la sémantique native BSP ; les trois firmwares `esp32-cyd`, bringup et trace compilés.

## Validation du vrai CYD — `device-monitor-261108-040005.log`

- ESP32-D0WD-V3 / 240 MHz / flash 4194304 B, PSRAM 0, logique 160×120 RGB565 (38400 B) sur TFT 320×240 x2, SD et PAK 241 entrées.
- NEW GAME intro/Entrance `/intro.bsp`, CRC `623f34e4`, arène `14095` B / FNV `c3882516`, première frame `71ca7465`, collisions, mouvements/strafe/rotations, sprites CROSS, caisses (y compris TRAPPED_REMOVE avec animation 180x3), ramassages, dialogues événement 88 opcode8 et 79 opcode26 suivis d'opcode19, porte 275 et fermeture différée, HUD/HUB ; retour MENU_MAIN avec `RESIDENTRESET empty=1`.
- LOAD V11 slot04 sur Entrance : restauration spatiale `exact=yes` (monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`), porte 113 / fermeture différée, Malwrath sprite322 : séquence 3× projectile204, 9 frames de trajectoire avant commit `playerHP=34→29`, armure 23→18 ; `PLAYERIMPACT` sprite184 frames0/2→2/2 ; contre-attaque au corps à corps `hp=11→0`, drop et gib FX, ramassage et HUB. Aucun acteur desktop.
- Dans ce même HUB : **LOAD V11 slot02 → Sector 1** `/level01.bsp` (map ID2, header legacy loadMapId3), arène `12476` B / FNV `82d2ee25`, 187 nœuds / 448 lignes / 278 sprites ; `NATIVESAVE` V11 restaure les overlays/monstres et la session se réarme, `[ENGINESESSION] RESUME-VISIBLE map=2` puis `READY ... shapeData=0x0 mediaTexels=0x0`. Retour menu final avec `RESIDENTRESET empty=1` et `SYSEXIT MENU-READY`.
- **RAM** : 3 fois `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`, marges `margin8=53440/52624/54180`, `largest8=86004` en jeu ; heap8 alives Entrance `109972`, puis `108788` en gameplay, après LOAD V11 `109968`, après changement de carte `108948`. Trois `RESIDENTRESET` finissent `empty=1`, deux `SYSEXIT MENU-READY` avec `saveWrite=no`, dernier `[ALIVE] heap8=155908 largest8=110580`.
- Toutes les frontières instrumentées `shapeData` / `mediaTexels` restent `0x0` ; aucune chaîne `panic`, `Guru Meditation`, `WDT`, `watchdog`, `abort` ou `[NATIVEFRAME] FAILED` dans les 1568 lignes.

## Portée de l'acceptation et suite

**PASS matériel ciblé du jalon B** : le Serial atteste les frontières observées, pas une signature SHA embarquée, une preuve de parité pixel-perfect, de vitesse A/B, d'endurance, de son audible ni du fonctionnement de toutes les cartes. Les -8 octets sont mesurés sur la taille de structure, **sans promettre -8 octets nets de heap**.

**Frontière B gelée au commit `9899d2af07429dd00923cc73a3cf6ce604a29002`.** Le présent rapport et ses entrées dans la documentation sont un commit docs-only relativement à B. L'utilisateur demande un **jalon C sur la même branche**, qui sera un nouveau code après ce PASS, avec **nouvelle CI et nouveau test CYD**. PR #266 maintenue Draft ; aucun merge vers main.



---

<a id="record-78bd4f81d92add8b"></a>

**Retained source:** `ESP32/MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md:1`

# PR #266-C — retrait de Render_t::numLines : PASS matériel classic CYD

**Date : 8 novembre 2026.** Dépôt `Kharn27/DoomRPG-RE`, [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266), branche `agent/esp32-render-retire-frac-half-width`. **Dernier SHA de code C réellement testé : `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a`** (implémentation `4aa33449be5a473be0959ff2c3f26cd7fb41b219`, harnais corrigé `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a`). Log réel `device-monitor-261108-210342.log` : **1 279 lignes / 153 664 octets**. Validation utilisateur « Ca marche niquel si c'est ok tu peux fusionner » ; fusion expressément autorisée après contrôle des invariants.

## Changement de frontière, permanent et borné

- `Render_t` en production ESP32 **148 → 144 octets** (-4), observés dans `Engine structs: Render=144 Game=0 Canvas=44 Total=948 bytes` et `[RENDERCORE] INIT owner=esp-native-bridge bytes=144`. Depuis le début de PR #266, total **160 → 144 octets** pour les jalons A/B/C.
- Le champ desktop/oracle `Render_t::numLines` sort des builds ESP32 normal, bringup et trace. L'identifiant **de ligne BSP source**, nécessaire pour les erreurs murales/span (`FIRST_FRAME_FAIL_SPAN_SCREEN/NEGATIVE/OOB/WALL_DEPTH/WALL_RASTER`), est transporté dans `FirstFrameWork.diagnosticLineIndex` : mémoire transitoire de première frame, pas un état Render persistant.
- Snapshots `RenderScratch` et `Scratch` BSP/sprite dépouillés de copies du compteur sans propriétaire. Desktop et oracle géométrique préservent leurs champs et le comportement historique. Aucun changement intentionnel de projection, ordre BSP/sprite, PAK, RNG, input, tours, HUD ou combats ; pas de nouveau framebuffer, ZIP runtime ni allocations persistantes.
- Le test hôte de texels muraux `native_wall_boundary_inline_host.c` utilise la vraie fonction extraite `sampleWallSpan()` et vérifie désormais explicitement le diagnostic de ligne `161` lors de quatre erreurs fail-closed. La correction est pré-test matériel.

## CI pré-matérielle de C

- [CI push #42441414866](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441414866) **SUCCESS, 99/99 étapes**.
- [CI PR #42441419274](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441419274) **SUCCESS, 99/99 étapes**.
- Hôte et firmwares `esp32-cyd` normal, `esp32-cyd-bringup`, trace compris. Aucun nouveau changement de code sur la branche depuis le SHA testé jusqu'au présent commit **docs-only**.

## Preuve sur le véritable CYD (firmware normal)

- ESP32-D0WD-V3, 240 MHz, 4 Mo flash, **PSRAM 0**, PAK indexé **241 entrées**, framebuffer logique **160×120 RGB565 / 38 400 B**, écran 320×240 ×2 ; `[RENDERCORE] SETUP view=160x80@0,20 arrays=1280B`. Scratch `[NATIVEFRAME] SCRATCH owner=heap-transient bytes=2996 stackRender=696 lifetime=one-render` au START et au LOAD.
- NEW GAME Entrance : prologue, `/intro.bsp` CRC `623f34e4`, runtime arena `14095` B / FNV `c3882516`, première frame `71ca7465` ; déplacements/strafe/tours, caisses transformées, pick-ups, dialogues (événement 88 annulé, événement 89 opcode8→19, événement79 opcode26→19), porte275 ouverte puis fermée après tour des monstres, arme ramassée et dialogue d'aide.
- Première sortie vers MENU_MAIN : `RESIDENTRESET empty=1` et `SYSEXIT MENU-READY frame=1945fafa session=off resident=empty saveWrite=no`.
- LOAD V11 slot04 `/DoomRPG-ESP32-slot04.sav` : **5604 B**, map Entrance ; reprise exacte du scope checkpoint ressources/script/lignes/caisses/automap/monstres/topologie/positions/activation/drops, signatures `beaeaccc/50e16fe3/e2a9d90a/df419482`. `[ENGINESESSION] RESUME-VISIBLE map=1` puis `READY shapeData=0x0 mediaTexels=0x0`.
- Porte113 et CROSS sprite324 ; Malwrath sprite322 deux attaques de **trois projectiles 204** avec 9 frames de projectile par probe, dégâts commit seulement après animation : `playerHP=34→30` et `30→22`, armure `23→19` et `19→11`, impact sprite184 frames0/2–2/2 et red flash. Trois attaques joueur `hp=11→7→5→0`, XP et death settle/corpse. Porte113 et fermeture différée ; secret event15, **deux lignes 112/111** ouvertes et `[SECRET] FOUND ... xp=5` ; deuxième EXIT propre.
- Deux réserves RAM `advisory=HEADROOM_OK` (`margin8=53444` et `52628`), `largest8=86004` en jeu ; deux `RESIDENTRESET ... released=18008 ... empty=1`, deux `SYSEXIT MENU-READY` ; état final `heap8=155912 largest8=110580`.
- Toutes les frontières instrumentées `shapeData=0x0` et `mediaTexels=0x0`, zéro `[NATIVEFRAME] FAILED`, panic, Guru, WDT, watchdog, abort ni backtrace dans les 1 279 lignes.

## Limites et publication

**PASS matériel du jalon C** pour ce parcours précis. Le gain `-4 B` est celui de la **structure**, pas une démonstration de `+4 B` heap. Cette capture ne couvre pas Sector 1, une parité image pixel-perfect exhaustive, un benchmark A/B, l'audio, ni un stress test de plusieurs heures. Les jalons A et B ont leurs propres rapports matériels distincts.

**Le code C reste gelé au SHA `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a`.** Le présent rapport et les deux entrées docs sont le commit docs-only post-test. Au moment de préparer le merge, `main` avait avancé par PR #265 jusqu'à `1bb06f2112e624442430cf920f3a26647256d366` (aide native, fichiers sans conflit avec #266). Si une intégration de `main` est requise, la considérer comme *apport extérieur* distinct de C, revalider le combiné par CI ; ne pas inventer de nouvelle validation matérielle. Le SHA final `main` après merge doit être relevé sur GitHub.



---

<a id="record-499de7ff0ba7e778"></a>

**Retained source:** `ESP32/MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md:1`

# PR #266 — retrait de Render_t::fracHalfScreenWidth : PASS matériel classic CYD

**Date : 8 novembre 2026.** Branche `agent/esp32-render-retire-frac-half-width`, [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266) dérivée de `main=bb3c03fde1bcafd83656f40893de142c094e3416`. **Dernier SHA de code testé : `03bd64d70fa20104c80eed29cdecdbeb98361bea`**. Capture matérielle fournie : `device-monitor-261108-033922.log` (1213 lignes), accompagnée de l'acceptation utilisateur **« niquel ! »**. Les commits postérieurs à ce SHA doivent rester **exclusivement documentaires**.

## Frontière native réalisée

- `Render_t` en production ESP32 : **160 → 156 octets** (gain structurel 4 octets), `Engine structs: Render=156 Game=0 Canvas=44 Total=960 bytes` et `[RENDERCORE] INIT owner=esp-native-bridge bytes=156` mesurés au boot.
- Retrait du champ hérité `fracHalfScreenWidth` du `Render_t` ESP32 normal, bringup et trace, conservé uniquement pour le **desktop et l'oracle géométrique**. Son calcul `((screenWidth / 2) << 16) - 0x8000` est reconstruit exactement depuis la largeur à l'aide de la fonction pure `EspNativeRenderGeometry_fracHalfScreenWidth`.
- Les **12 lecteurs natifs réels** ont été migrés : visibilité BSP (3), première frame (3) et sprites (6). L'API de projection native reçoit toujours le même scalaire ; pas d'arrondi inventé, de nouveau cache, de framebuffer ou d'allocation.
- Les tests différentiels (oracle desktop), les largeurs paires/impaires 0..160, le corps du setup et les fixtures CROSS exploitent la primitive native réelle, sans modifier la sémantique du rendu ou le contrat de présentation. Les effets visuels, la logique tour par tour, PAK et RNG ne changent pas intentionnellement.
- **Limite de mesure :** 4 octets de taille d'objet ne prouvent pas un gain net de 4 octets de heap libre : allocations, fragmentation et bruit de boot peuvent masquer la différence.

## Validation CI sur le code éprouvé

- [CI push #42438971302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438971302) et [CI PR #42438975212](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438975212) : **SUCCESS**, 99 étapes par job, **zéro échec**, y compris tests hôte et builds `esp32-cyd` normal, `esp32-cyd-bringup` et trace.
- Les échecs intermédiaires ont permis de repérer les usages de géométrie native, les fixtures de comparaison et une substitution BSP incorrecte ; ils ont été corrigés sur cette même branche **avant le SHA de test**. Aucun code n'a été modifié depuis ce SHA.

## Validation du véritable classic CYD (firmware normal demandé)

- **Matériel :** ESP32-D0WD-V3 dual core 240 MHz, flash 4 MiB, sans PSRAM ; framebuffer logique partagé **160×120 RGB565 / 38400 octets**, écran physique 320×240 nearest-neighbor ×2, PAK indexé 241 entrées depuis SD. `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=1280B`.
- **Démarrage NEW GAME :** intro → Entrance `/intro.bsp`, BSP CRC `623f34e4`, arena native `14095` octets / FNV `c3882516`, première frame `71ca7465` ; `[ENGINESESSION] READY ... shapeData=0x0 mediaTexels=0x0`. Déplacements, rotations, tirs de caisses, pickups, ouverture puis fermeture différée de porte 275, automap et dialogue event 89 avec deux reprises de script `EV_NEXTSTATE` opcode 19.
- **HUB et sortie :** fermeture inventaire `exact=yes exactHud=yes exactBottom=yes`, puis `[RESIDENTRESET] ... released=18008 ... empty=1`, `[SYSEXIT] MENU-READY ... session=off resident=empty` (parcours répété deux fois dans la capture).
- **LOAD V11 :** sauvegarde `/DoomRPG-ESP32-slot04.sav` (5604 B) restaurée avec script, lignes, automap, monstres, positions, activation et topology `exact=yes`, `[ENGINESESSION] RESUME-VISIBLE` ; porte 113 ouverte puis refermée, sprite CROSS index 324 (4 copies), combat contre Malwrath sprite 322, trois salves de projectile 204 (9 frames), riposte séquencée puis commit `playerHP=34->29` / `armor=23->18`, `PLAYERIMPACT` frames 0/2→2/2, puis monstre tué `hp=6->0`. HUB inventaire et grille 12 armes : sorties `exact=yes exactHud=yes exactBottom=yes`.
- **Budget RAM normal :** au NEW GAME après armement résident `heap8=110776`, puis échantillons ALIVE `heap8=109964` / `largest8=86004` ; après LOAD `heap8=109960` puis `109920` / `largest8=86004` pendant combat ; après dialogue du premier parcours `108820` (journal de 1128 B). Les deux `[RAMBUDGET] RESERVE` sont **`advisory=HEADROOM_OK`** : marge `margin8=53432` au START et `52616` au LOAD.
- **Fiabilité :** au terme de cette capture, aucune trace Guru Meditation, panic, WDT ni échec d'assertion ; `shapeData` et `mediaTexels` sont NULL à toutes les frontières instrumentées. Retour testeur **« niquel ! »** après avoir été invité à flasher le profil normal `esp32-cyd`.

## Limites et clôture

Le Serial ne contient pas de SHA Git embarqué ; l'association au commit `03bd64d70fa20104c80eed29cdecdbeb98361bea` découle de la demande de flash de cette révision et du retour de test correspondant. Ce PASS est **fonctionnel et matériel pour les parcours observés**, pas une preuve de parité pixel-perfect absolue, de performance A/B, de consommation mémoire sur toutes les cartes, d'endurance ni de son (backend toujours silent).

**Jalon matériel PASS, code gelé au SHA indiqué.** Suites : commits docs-only, CI finale et vérification que la PR ne contient aucun code post-test ; passage en merge-ready si vert, **aucun merge de `main` sans demande explicite**.



---

<a id="record-c39b0a0fc016a76a"></a>

**Retained source:** `ESP32/MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md:1`

# PR #268-A — retrait de Render_t::skipCull : PASS matériel classic CYD

**Date : 8 novembre 2026.** Dépôt `Kharn27/DoomRPG-RE`, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state` basée sur `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2` (#266 fusionnée). **SHA de code/test hardware : `b985b94b4f0a8311c86469f13173e4008e059af9`**. Log utilisateur réel : `device-monitor-261108-224813.log`, 1 373 lignes (163 542 octets sur disque). Retour : « si c'est ok on continue sur cette branche » ; validation ciblée du jalon A, autorisation de poursuivre sur **la même branche**, **aucune autorisation de merge**.

## Responsabilité retirée

Le toggle `r_skipCull` est une variable du menu développeur desktop (`src/Menu.c`) qui court-circuite le culling de bounds dans `src/Render.c`. La construction ESP32 `EspNativeEngineRoot_initRender` écrivait une seule fois `skipCull=0` ; les deux producteurs de `EspNativeRenderCullView` (première frame et visibilité BSP) lisaient cet état jamais modifié. Le culling standard est maintenant explicite et immuable (`ESP_NATIVE_BSP_CULL_STANDARD=0`) aux deux frontières natives. Aucun nouvel état mutable/heap/copie, géométrie de cull identique. `Render_t::skipCull` absent des firmwares normal/bringup/trace, conservé dans desktop/oracle pour le toggle historique et les tests différentiels avec valeurs 0 et 1.

**Taille** : `Render_t` ESP32 **144 → 140 octets**, mesuré par `Engine structs: Render=140 Game=0 Canvas=44 Total=944 bytes` et `[RENDERCORE] INIT owner=esp-native-bridge bytes=140`. Ce gain est la taille du struct, pas une preuve du gain net heap.

## CI et gardes avant flash

- [Push #42523265828](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523265828) **SUCCESS 100/100**.
- [PR #42523269645](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523269645) **SUCCESS 100/100**.
- Builds `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`; `render_geometry_host.py` différentiel 10 000 cas × configurations ; nouveau `native_render_skipcull_retirement_host.py` : champ inaccessible dans les 3 profils, présent desktop/oracle, références natives éteintes. Les corrections des harnais et assertions ont toutes précédé le flash.

## Résultat sur le vrai ESP32-D0WD-V3

- Boot classic CYD dual-core 240 MHz, flash 4 Mo, **PSRAM 0** ; PAK 241 entrées, framebuffer **160×120 RGB565 38 400 octets** affiché en ×2 ; `[RENDERCORE] SETUP view=160x80@0,20 arrays=1280B`.
- NEW GAME `/intro.bsp` Entrance (CRC `623f34e4`, arène compacte 14 095 B FNV `c3882516`, première frame `71ca7465`) : mouvements/tours/strafes, transformation de caisse, pickups avec flash, dialogues événement88/op8 puis événement79/op26, reprise opcode19, porte 275 ouverture/fermeture différée après tour, HUD et HUB.
- EXIT #1 : `[RESIDENTRESET] ... released=18008 ... empty=1` et `[SYSEXIT] MENU-READY frame=1945fafa session=off resident=empty saveWrite=no`.
- LOAD V11 slot04 Entrance (5604 B), restauration ressources/scripts/portes/caisses/automap/monstres/topologie/positions/activation/drops : `[ENGINESESSION] RESUME-VISIBLE`, `READY shapeData=0x0 mediaTexels=0x0`. Porte 113, CROSS sprite324, Malwrath sprite322 : **trois probes d'attaque, chacune à trois projectiles 204**, effets de douleur/impact sprite184 et trois `MALWRATHPROJECTILE CLEAR`. Dernière attaque fatale du joueur : `[MONSTERCOMBAT] DEATH-SETTLE sprite=322 visual=4->corpse2`. Secret event15 : lignes 112/111 ouvertes, `[SECRET] FOUND ... xp=5`. EXIT #2 propre, HUB et menu exacts.
- **2× `[RAMBUDGET] ... advisory=HEADROOM_OK`**, `largest8=86004` en session ; **2× `[RESIDENTRESET] ... empty=1`**, **2× `[SYSEXIT] MENU-READY`**, `shapeData=0x0 mediaTexels=0x0` à toutes les frontières instrumentées. Aucune trace panic/Guru/WDT/abort/backtrace, ni erreur renderer dans la capture.

## Portée du PASS et continuation

**PASS matériel ciblé de A** : le firmware normal exécute les routes ci-dessus sans régression constatée dans les logs ; pas de preuve d'une parité pixel-perfect, d'une amélioration A/B de vitesse, d'un gain net heap de 4 B ni d'endurance multi-heures. **Le code A reste figé exactement au SHA testé.** Ce rapport et les deux entrées d'index sont un commit **documentation-only post-test**, avant tout futur jalon B sur **la même PR #268**. Le B aura son SHA, ses CI et son nouveau log de validation séparés. **Pas de merge main sans instruction explicite.**



---

<a id="record-dcc35b04f2b7222b"></a>

**Retained source:** `ESP32/MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md:1`

# PR #268-B — retrait de Render_t::halfScreenHeight : PASS matériel classic CYD

**Date : 8 novembre 2026.** Dépôt `Kharn27/DoomRPG-RE` ; [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268) (Draft), branche `agent/esp32-render-retire-skipcull-state`, `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. **SHA exact du code et des tests B flashé : `7aa475e9a9206e43efa235194409043eb20e76f0`**. Testeur : « Si c'est ok on continue sur la branche ». Capture réelle `device-monitor-261108-234151.log` : **1 328 lignes, 157 400 octets**.

## Frontière technique permanente

- Avant B, `Render_t` ESP32 vaut **140 octets** (PASS A, `skipCull` retiré). Après B, la structure vaut **136 octets** ; diagnostic boot `Engine structs: Render=136 Game=0 Canvas=44 Total=940 bytes` et `[RENDERCORE] INIT owner=esp-native-bridge bytes=136`.
- Le stockage de `halfScreenHeight` n'existe plus en firmware normal, bringup ni trace. `Render_setup` desktop calcule historiquement `screenHeight/2` après normalisation des hauteurs impaires. L'ESP32 utilisait cette valeur constante dans trois modules : raster mural (`esp_native_first_frame.c`), sprites (`esp_native_sprite_renderer.c`) et plans (`esp_native_plane_renderer.c`). Les trois utilisent dorénavant la petite primitive inline allocation-free `EspNativeRenderGeometry_halfScreenHeight(render->screenHeight)`. Le legacy et l'oracle conservent le champ et la routine d'origine.
- Audit des **178 sources native ESP32** : unique écriture dans le setup, trois consommateurs actifs, aucune mutation en session. Pas de changement voulu de culling, perspective, topologie, caches PAK, animations, affichage, combat, RNG ni framebuffer.
- Nouveau `native_render_half_height_retirement_host.py` : profil négatif pour les trois firmwares, profil positif desktop/oracle, trois lecteurs exacts, 513 hauteurs normalisées et leurs translations verticales ; `render_geometry_host.c` étendu. Garde ABI `sizeof(Render_t)==136`, anciens tests setup/raster adaptés. Les deux correctifs de garde historique et d'un commentaire d'en-tête ont précédé le flash.

## CI de B (avant capture matérielle)

- [Push #42528141591](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528141591) : **SUCCESS, 101/101 étapes**.
- [PR #42528150108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528150108) : **SUCCESS, 101/101 étapes**.
- Compilations `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, tests hôte géométriques, audit de symboles et artefacts ELF.

## Preuves matérielles du log du firmware normal

- Chip `ESP32-D0WD-V3`, deux cœurs 240 MHz, 4 Mo flash, **PSRAM 0**. PAK 241 entrées ; framebuffer logique **160×120 RGB565 / 38400 B** (sortie 320×240 ×2), viewport render **160×80@0,20**, tableaux `1280B`.
- NEW GAME /intro.bsp, Entrance, CRC `623f34e4`, arène native `14095B` FNV `c3882516`, première frame `71ca7465`. Déplacements/tours intermédiaires avec `[VIEWANIM] ... gameplayStable=yes`, collecte de deux armor shards puis medkit, porte275 ouverte et refermée 4 frames après tour, entrée dialogue `event=79 opcode26`, séquence FASTFORWARD/PAGE/CLOSE et reprise `opcode19`. Retour HUB puis EXIT : `[RESIDENTRESET] ... released=18008 ... empty=1`, `[SYSEXIT] MENU-READY frame=1945fafa`.
- Navigation Options→Video→Theme puis choix **PHOSPHORE (index2)** et sauvegarde `[NATIVECONFIG] SAVE result=committed version=3 brightness=25 orientation=NORMAL theme=2`. Retour MENU_MAIN rapide et cohérent (FNV `3721ecf7`).
- LOAD V11 `/DoomRPG-ESP32-slot04.sav`, 5604 octets, même map Entrance, restauration ressources/scripts/lignes/caisses/automap/monstres/topologie/positions/activation/drops, `[ENGINESESSION] RESUME-VISIBLE`, `shapeData=0x0 mediaTexels=0x0`. Deux changements d'arme sans tour, pickup, porte113 ouverture/fermeture à quatre frames, rendu CROSS sprite324. Malwrath sprite322 **3 attaques successives, chacune 3 projectiles204/9 frames de trajectoire**, **3 `[MONSTERRETAL] COMMIT`** après animation ; impact PAK sprite184, pain/flash/border, dégâts et critique, 3 attaques joueur au shotgun ; `[MONSTERCOMBAT] DEATH-SETTLE sprite=322`, drop medkit ramassé. Secret `[SECRET] FOUND event=15 doors=2 xp=5`. Deuxième EXIT : `[RESIDENTRESET] ... empty=1` et `[SYSEXIT] MENU-READY frame=3721ecf7`.
- RAM **2× `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`** (marges `margin8=51340` et `50328`), plus gros bloc 8 bits en jeu **86004 B**. **2× `[RESIDENTRESET] empty=1`**, **2× `[SYSEXIT] MENU-READY`**. `shapeData=0x0 mediaTexels=0x0` observés aux frontières instrumentées ; aucune `[NATIVEFRAME] FAILED`, panic/Guru/WDT/backtrace/abort dans les 1328 lignes.

## Portée et continuation

**PASS matériel ciblé de B** sur cette capture ; aucune conclusion de performance A/B, d'économie heap nette strictement égale à 4 octets, de parité pixel-perfect ou de stabilité multi-heures. Le code C/CPP/h du jalon B reste **gelé au SHA `7aa475e9a9206e43efa235194409043eb20e76f0`**. Le présent document, et les deux entrées d'index, sont un **commit exclusivement docs après test**. La demande utilisateur autorise **une suite C sur la même branche**, mais **pas de fusion de PR #268 dans `main`**. C nécessitera sa propre CI et son propre log réel.



---

<a id="record-ca3cb2f996999e1d"></a>

**Retained source:** `ESP32/MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md:1`

# PR #268-C — Render_t::clipRect retiré : PASS matériel classic CYD

**Date du test : 9 novembre 2026.** Dépôt `Kharn27/DoomRPG-RE`, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`. **Firmware et tests C effectivement flashés au SHA `22cdb04a7a8eca1b756ebb580ca2a175e395d55a`**, base de travail `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. Source de vérité du test : `device-monitor-261109-000624.log`, **1 449 lignes, 175 244 octets**. Accord utilisateur : « Si c'est OK tu peux fusionner et me donner le prompt pour continuer de désengager doomDesktop ».

## Frontière du jalon C

- `Render_t::clipRect` (`SDL_Rect` de 16 octets) a été supprimé des trois profils ESP32 normal, bringup et trace ; conservé pour le desktop/oracle. Aucun changement des appels de clipping en jeu : le rectangle historique était uniquement initialisé dans `EspNativeRenderStartup_initialize()` puis comparé aux mêmes constantes dans le contrôle de startup. L'audit des 178 TU ESP32 natifs n'a trouvé aucun lecteur gameplay/raster du champ.
- Le startup contrôle désormais la **dimension réelle du SDL renderer `sdlVideo.rendererW/H`** contre `DOOMRPG_CANVAS_WIDTH/HEIGHT`, avant toute I/O `sintable.bin`. Il refuse explicitement 159×120 et 160×119 dans le harnais hôte ; l'adresse framebuffer partagée, la taille réellement disponible et le pitch restent vérifiés. Pas de nouvel état ni allocation et aucun relâchement des gardes fail-closed.
- Taille `Render_t` attendue `136→120 B` avec `_Static_assert(sizeof(Render_t) == 120U)` en production ; l'oracle et le desktop préservent leur ABI. La chaîne complète PR #268 (A `skipCull`, B `halfScreenHeight`, C `clipRect`) réduit le shell `144→120 B`, sans prétendre à un gain net de 24 B de heap.
- Nouveau test `native_render_clip_rect_retirement_host.py` et assertions dans `native_render_startup_retirement_host.py` (4 096 démarrages et dimensions invalides), plus mises à jour des tests ABI et du hash FNV startup.

## CI du SHA C, avant le flash

- [Push GitHub Actions #42532684123](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532684123) : **SUCCESS, 102/102 étapes**.
- [PR GitHub Actions #42532686674](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532686674) : **SUCCESS, 102/102 étapes**.
- Les trois builds ESP32 (normal `esp32-cyd`, bringup, trace) et les gardes hôte/ELF ont réussi. Ce ne sont pas des preuves hardware à eux seuls.

## Preuves du vrai firmware normal, log 9 novembre

- Hardware `ESP32-D0WD-V3`, 240 MHz dual-core, 4 MB flash, **0 PSRAM** ; `[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes`, présentation 2× vers 320×240. Au boot : **`Engine structs: Render=120 Game=0 Canvas=44 Total=924 bytes`** ; `[RENDERCORE] INIT ... bytes=120`. Startup réel `[RENDERSTART] READY shared framebuffer, sintable and palettes initialized`, framebuffer partagé 160×120, pitch=320, 3280 palettes, PAK 241 entrées.
- **NEW GAME, Entrance `/intro.bsp`**, PAK CRC `623f34e4`, runtime compact `arenaBytes=14095`, FNV `c3882516`, première frame `71ca7465`. Intro chargée/relâchée, directions et rotations avec interpolation et `gameplayStable=yes`, caisse transformée/loot, pickups armor shard/medkit/bullets/Fire Ext et aide à la première acquisition, porte275 animée 4 frames puis fermeture différée, dialogue opcode8 event88 et opcode26 event79 puis reprise opcode19, HUB système/EXIT. `[ENGINESESSION] FRESH-VISIBLE`, `[RESIDENTRESET] ... released=18008 ... empty=1`, premier `[SYSEXIT] MENU-READY frame=3721ecf7`.
- **LOAD V11 slot04 Entrance**, 5604 octets : restauration des ressources 48 consommés, états scripts/lines/texture, caisses, automap, monstres (30), topologie (43 tracked), positions, ordre d'activation, drops ; `[ENGINESESSION] RESUME-VISIBLE`. Deux changements d'arme sans tour ; pickup health, porte113 quatre frames ; Malwrath sprite322 attaque **4 fois**, chaque séquence de **3 projectiles 204** visualisés, `[MALWRATHPROJECTILE] CLEAR` ×4, `[MONSTERRETAL] COMMIT` ×4, impact original sprite184, red border/flash ; joueur riposte au shotgun, `[MONSTERCOMBAT] DEATH-SETTLE sprite=322`, drop armor shard commit, puis secret event15 deux portes et +5 XP. Deuxième HUB système/EXIT : second `[RESIDENTRESET] ... empty=1`, second `[SYSEXIT] MENU-READY frame=3721ecf7`.
- **RAM** : deux `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK` ; `largest8=86004` en jeu, `largest8=110580` menu. Deux resets complets `after=0/0/0/0/0/0/0 empty=1`, deux sorties au menu, `shapeData=0x0 mediaTexels=0x0` aux bornes journalisées. **Aucune occurrence `ERROR`, `FAILED`, `panic`, `Guru Meditation`, `WDT` ou `abort` dans les 1 449 lignes**.
- Le journal prouve le **PASS matériel ciblé C**, pas la parité pixel-perfect exhaustive, la stabilité longue durée ou un gain net heap 16 B.

## Contrat post-test et fusion

Le code réellement flashé reste **figé au SHA C `22cdb04a7a8eca1b756ebb580ca2a175e395d55a`**. Ce rapport et les deux entrées d'index `PORTING_STATUS.md` et `DOCUMENTATION.md` sont un **commit docs-only après test**. L'utilisateur a explicitement demandé de **fusionner la PR #268 si PASS** et d'enchaîner avec un prompt pour la suite du désengagement du desktop. Vérifier CI du commit de documentation, dernier état PR/main, puis fusionner ; relire le SHA exact de `main` fusionné avant le prochain jalon. Ne jamais réutiliser le SHA de branche pré-merge comme base d'une nouvelle branche.



---

<a id="record-140da0a17dfa8404"></a>

**Retained source:** `ESP32/MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md:1`

# PR #272 — Retrait des tableaux floorColor/ceilingColor : PASS matériel classic CYD

**Date : 9 novembre 2026.** [PR #272](https://github.com/Kharn27/DoomRPG-RE/pull/272), branche `agent/esp32-render-retire-plane-color-arrays`. **SHA exact du firmware validé : `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`**. Base `main=c9dc7a289bd932492f9cfcf1d54241168c7e0849` (PR #268 et #270 déjà fusionnées). Source primaire : `device-monitor-261109-010129.log`, **1 408 lignes**, session d'environ 101 secondes, vrai `esp32-cyd` normal. Accord utilisateur pour fusion si conforme et poursuite.

## Frontière retirée

- `Render_t::ceilingColor` et `Render_t::floorColor` étaient deux tableaux desktop de `short[screenWidth]` dont les seules manipulations en production étaient init, setup, vérification et destruction, sans consommateur de rendu natif. Le rendu natif lit les couleurs et textures des plans depuis `EspMapRuntime`/PAK et ses petits propriétaires.
- **`Render_t=120→112 B`** en normal, bringup et trace ; les membres desktop restent dans `src/Render.h` pour l'oracle historique. Suppression de deux `SDL_malloc(160 * sizeof(short))` et de leur destruction : **640 B de charge utile d'allocations évitées** au setup. `columnScale` (640 B) reste alloué avec garde OOM. La géométrie, les 4 frames de porte, caméra/sprites, palette, trig, plan native, framebuffer partagé 160×120 RGB565, pitch et chemins de présentation ne changent pas.
- `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=640B` et `[LAYOUT] ... arrays=640B` confirmés. Ne pas confondre le payload supprimé avec un gain heap net chiffré : allocations et overhead/fragmentation changent, et aucun comparatif A/B hardware strict n'a été réalisé.

## Tests et CI avant flash

- **Code figé au SHA `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`** après un commit initial de retrait `f614b0fbf27298e581ed1d55e9f9d05595238878` et un second commit de **trois libellés de probes FNV seulement**. Aucun changement source runtime après cette validation.
- GitHub Actions push [#42537287617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537287617) et PR [#42537291171](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537291171) : **SUCCESS** ; compilations `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, tests hôte, ABI négative normal/bringup/trace/oracle, présence desktop, OOM, 4 096 cycles setup/teardown, audits compiledb/ELF et SDL-A. Seul le firmware normal a été flashé et éprouvé physiquement.

## Preuves Serial, log réel

- Chip ESP32-D0WD-V3 dual-core 240 MHz, 4 Mo flash, **0 PSRAM**, PAK 241 entrées ; boot `Engine structs: Render=112 Game=0 Canvas=44 Total=916 bytes`, `[RENDERCORE] INIT ... bytes=112`, `[VIDEO] Logical framebuffer 160x120 RGB565, 38400 bytes`, `[RENDER] Shared framebuffer 160x120 pitch=320`.
- **NEW GAME Entrance** : intro, transition `/intro.bsp` CRC32 `623f34e4`, immutable `arenaBytes=14095` FNV `c3882516`, première frame `71ca7465`, animations `gameplayStable=yes`, caisse→pickup, armures/munitions/Fire Ext et aide d'arme, porte275 ouverte/fermée en 4 frames, dialogues opcode8 event88 et opcode26 event79 avec reprise opcode19, HUB puis premier EXIT. `[RESIDENTRESET] ... released=18008 ... empty=1`, `[SYSEXIT] MENU-READY frame=e687f0c7`.
- **LOAD V11 slot04 Entrance** (5 604 octets, sauvegarde validée, restore complet ressources/script/lignes/caisses/monstres/topologie/position/activation/drops) : `[ENGINESESSION] RESUME-VISIBLE`, porte113 4 frames, Malwrath sprite322 **trois séquences de triple projectile204** avec `[MALWRATHPROJECTILE] CLEAR` ×3, `[MONSTERRETAL] COMMIT` ×3, impacts originaux sprite184, bordure rouge, shake/tint, tirs et mort Malwrath 11→7→3→0, drop ramassé, exploration puis second HUB/EXIT. Deuxième `[RESIDENTRESET] ... empty=1` et `[SYSEXIT] MENU-READY frame=e687f0c7`.
- Réserves : **deux** `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK`. NEW : `heap8=109380` au prime, `margin8=52036`; LOAD : `heap8=108568`, `margin8=51224`, `largest8=86004` en jeu. Après second EXIT : `[ALIVE] uptime=101401 ms heap8=154504 largest8=110580`. `shapeData=0x0 mediaTexels=0x0` aux bornes des deux sessions ; aucun `ERROR`, `FAILED`, `panic`, `WDT`, `Guru Meditation`, `abort` dans ce log.
- **PASS matériel ciblé**, pas une preuve de pixel-perfect exhaustive, de FPS comparés, d'endurance long terme ni de gain net heap chiffré. Les marqueurs `[NATIVEFRAME] BOUNDARY-INLINE` et les coordonnées de projectile `1073743xxx` ne sont pas nouveaux et ne sont pas traités ici.

## Fermeture du jalon

Après le PASS du firmware `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`, **seulement** ce rapport et les index `PORTING_STATUS.md`/`DOCUMENTATION.md` sont modifiés (commit docs-only). PR #267 HELP non modifiée, shim SDL-A #270 non modifié. Le code validé reste gelé. Fusion de #272 explicitement autorisée par l'utilisateur sous condition de PASS ; **vérifier la CI du commit documentaire et le nouveau SHA exact de main après fusion avant tout nouveau agent/***.



---

<a id="record-3bfb1f17499ebe55"></a>

**Retained source:** `ESP32/MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md:1`

# PR #273 — DoomCanvas renderFloorCeilingTextures desktop-only : PASS CYD

**Date : 9 novembre 2026.** [PR #273](https://github.com/Kharn27/DoomRPG-RE/pull/273), branche `agent/esp32-canvas-retire-floor-ceiling-gate`. **Code candidat flashé et confirmé par son empreinte de structure : `561be44c787ac28c770dc93e0b51429779cd29bf`**, base réelle `main=392173acc21878dfbbb45fa92100c4ae42d4c34d`, après fusion #271 (SDL-B1) et #272 (Render arrays). **Source primaire : `device-monitor-261109-012856.log`, 1 734 lignes / 205 121 octets**, firmware normal `esp32-cyd` classic CYD. Le log n'imprime pas directement un SHA Git ; celui-ci est le SHA fourni pour le test, tandis que `[DOOMCANVASBRIDGE] ... bytes=40` et les effets constatés sont des empreintes comportementales. L'utilisateur autorise explicitement la fusion si PASS.

## Frontière fonctionnelle

- `DoomCanvas_t::renderFloorCeilingTextures` était un booléen desktop initialisé à `true`, lu deux fois dans `src/Render.c` pour le choix de l'ancien rendu de plans. Aucun lecteur raster/gameplay ESP32 dans les TU natifs ; une seule écriture d'initialisation dans `EspNativeEngineRoot_initCanvas`.
- Champ conservé hors ESP32 et dans l'oracle géométrique ; supprimé en normal, bringup, trace. Suppression de la seule écriture native. `DoomCanvas_t: 44→40 B`, `Render_t:112 B`, somme des structures moteur attendue `916→912 B`, sans attribuer 4 B nets de heap : taille structurale seulement. Les données de plans natifs restent lues du BSP/PAK. Aucun changement runtime de la vidéo, framebuffer RGB565 `160×120=38400 B`, palettes, textures, animation, gameplay, SDL-B1 ni HELP.
- `ESP32_DOOMCANVAS_RETIRED_PLANE_GATE_BYTES=4U` comptabilise la suppression dans les empreintes de layout. Le test ABI compile réellement `src/DoomCanvas.h` en normal/bringup/trace pour démontrer l'absence et en desktop/oracle pour démontrer la conservation. Le corps C réel du constructeur est exécuté 4 096 fois pour les deux chemins d'initialisation, plus injection de malloc OOM ; FNV du corps ajustée, autres tests inchangés.
- Branche #273 sans modification des sources de la PR #267 HELP draft.

## CI pré-flash

- [Push #42539767006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539767006) et [PR #42539808486](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539808486) : **SUCCESS** au SHA `561be44c787ac28c770dc93e0b51429779cd29bf`, plus de 100 étapes par pipeline, tests hôte/probes/ABI/ELF/SDL et trois builds `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`. Seul le firmware **normal** a été testé physiquement.

## Preuves du log matériel

- Boot `[DOOMCANVASBRIDGE] INIT ... bytes=40`, `[RENDERCORE] INIT ... bytes=112`, `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=640B`, framebuffer partagé 160×120 RGB565 38 400 B, pitch=320, SD et PAK 241 entrées opérationnels.
- Menu principal et **HELP ROM 77 lignes** avec pagination jusqu'à 70/70, retour au menu, réouverture et retour ; interface native. **NEW GAME / Entrance** : histoire/introduction, `/intro.bsp` CRC `623f34e4`, arena 14 095 octets `c3882516`, frame `71ca7465`, mouvements/rotations `gameplayStable=yes`, caisses, pickups d'armure/medkit/munitions/Fire Ext, dialogues opcode8 (events 82, 89) et opcode26 (event79), reprise opcode19, porte275 animée en 4 étapes et fermeture différée, HUB/EXIT sans save.
- **LOAD V11 slot04**, 5 604 B : restaure ressources/script/lignes/état de caisse/automap/monstres/topologie/positions/activation/drops (FNV `beaeaccc/50e16fe3/e2a9d90a/df419482`), `[ENGINESESSION] RESUME-VISIBLE`, porte113 en 4 frames, Malwrath sprite322 **3 ripostes triples avec projectile204**, trois `[MALWRATHPROJECTILE] CLEAR`, trois `[MONSTERRETAL] COMMIT`, trois attaques joueur puis `[MONSTERCOMBAT] DEATH-SETTLE sprite=322`, impact visuel, loot/jeu/HUB et deuxième EXIT.
- **Deux** `[RAMBUDGET] RESERVE ... advisory=HEADROOM_OK` : NEW `margin8=52040`, LOAD `margin8=51228`; pendant gameplay `largest8=86004` ; après second menu `heap8=154508 largest8=110580`. **Deux** `[RESIDENTRESET] released=18008 ... empty=1` et **deux** `[SYSEXIT] MENU-READY frame=e687f0c7`. `shapeData=0x0 mediaTexels=0x0` aux bornes visibles, aucune ligne `ERROR`, `FAILED`, `panic`, `Guru Meditation`, `WDT` ou `abort`.
- Onze `[NATIVEFRAME] BOUNDARY-INLINE` correspondent au diagnostic de frontière déjà connu. Le PASS est **ciblé** ; il ne prouve ni identité pixel par pixel sur toutes les cartes, ni stabilité longue durée, ni gain net de heap ou de FPS.

## Clôture

Le code firmware matériellement testé reste figé à `561be44c787ac28c770dc93e0b51429779cd29bf`. Après PASS, seuls ce rapport et les index `PORTING_STATUS.md` et `DOCUMENTATION.md` sont ajoutés au commit documentaire. La fusion est autorisée explicitement par l'utilisateur ; vérifier CI de ce commit, fusionner #273, puis récupérer le **nouveau SHA exact de main** avant toute nouvelle branche `agent/*`.



---

<a id="record-91bf4f6c9a7a38c6"></a>

**Retained source:** `ESP32/MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md:1`

# SDL-E1 — raster RGB565 natif : PASS matériel classic CYD (10 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/291
- **Issue SDL** : https://github.com/Kharn27/DoomRPG-RE/issues/269
- **Base exacte main** : `2d697dbafe6ba5498efcb3140bccf229676c8b81` (merge #289).
- **Candidat de code production** : `6e7451a93890ebdfbd3ee148e69e3a46a7db3d0c` ; le dernier commit de garde `5ebe8d1d9ba16a0cb88eeb7d73164a231c6070e2` ne modifie **que le rapport/test ELF**. Le Serial n'imprime pas de SHA de firmware : attribution par le parcours PR/flash, non fingerprint embarqué.
- **CI finale avant test** : https://github.com/Kharn27/DoomRPG-RE/actions/runs/42905895343 — **SUCCESS** ; normal `esp32-cyd`, bringup, trace, tests hôte/compilation/ELF.
- **Rapports Serial du vrai classic CYD** : `device-monitor-261110-230846.log` (**2047 lignes, 243625 octets**) pour gameplay/LOAD/EXIT et `device-monitor-261110-231208.log` (**168 lignes, 15463 octets**) pour OPTIONS/HELP. Le log principal commence par une ligne ALIVE d'une session précédente, puis contient un `POWERON_RESET` complet. Classic ESP32-D0WD-V3, CPU 240 MHz, flash 4 MB, **PSRAM 0** ; PAK 241 entrées.

## Frontière de code

Le propriétaire permanent `EspNativeTexture` assure désormais aussi `EspNativeTexture_setDrawColor`, `EspNativeTexture_fillRect`, `EspNativeTexture_drawLine` et le clip unique partagé avec les blits indexés. Les cinq fonctions de l'ABI DoomRPG `setClipFalse`, `setClipTrue`, `setColor`, `fillRect`, `drawLine` sont migrées vers ce propriétaire sans nouvel allocation/framebuffer, sans dépendance ZIP runtime, sans modification des états monde, et sans changer la cadence `DoomRPG_flushGraphics → SDL_RenderPresent → PlatformVideo_present`. Le rendu logical demeure **160×120 RGB565 (38400 B), sortie nearest-neighbor ×2**. Les définitions SDL inutilisées peuvent subsister en source ou en hôte ; l'audit se fonde sur les **symboles réellement liés**.

Le différentiel hôte exerce 320 séquences seedées **sur les véritables corps SDL et natifs** et compare intégralement les pixels RGB565, rectangles, lignes Bresenham, couleurs et clipping. L'oracle de présentation teste également les sept corps DoomRPG sur 1600 opérations mixtes. Le dernier ELF CI observe **8→4 fonctions SDL liées, 442→85 B de corps SDL liés**, dans les **trois profils** ; les quatre exports déliés sont `SDL_RenderSetClipRect`, `SDL_SetRenderDrawColor`, `SDL_RenderFillRect`, `SDL_RenderDrawLine`.

### Mesures compilateur, strictement comparables

| Profil | Avant #291 (main après #289) | Après SDL-E1 | Delta |
|---|---:|---:|---:|
| normal flash | 859181 B | 859145 B | **−36 B** |
| normal RAM statique | 80792 B | 80776 B | **−16 B** |
| bringup flash | 881793 B | 881785 B | −8 B |
| bringup RAM statique | 80944 B | 80920 B | −24 B |
| trace flash | 877321 B | 877313 B | −8 B |
| trace RAM statique | 80840 B | 80816 B | −24 B |

Ces deltas ne démontrent ni gain heap8 à l'exécution, ni vitesse de rendu, ni amélioration de fluidité. Ne pas additionner les octets de corps symboliques SDL au gain flash net.

## PASS matériel — gameplay (`230846`)

- Boot depuis `POWERON_RESET`, lancement de la partie depuis le menu, intro/touch, `/intro.bsp` Entrance CRC `623f34e4`, arena immutable `14095 B`, gameplay générique READY, `shapeData=0x0` / `mediaTexels=0x0` aux frontières observées.
- 7 `NATIVEIMAGE DECODE` et 7 `ADOPT` indexed **4-bpp** (menu, fonts, intro/hand) sans retour à l'ancienne texture SDL.
- Déplacement, strafe, rotation avec frames présentées, 8 `DOORANIM COMPLETE` dont fermetures différées, collision, 17 `PICKUPMINI START` et 17 `END`, 9 `DIALOG OPEN` et 9 `CLOSE` y compris opcodes 8/26 et textes longue durée (19 lignes), flash/pain/retaliation.
- Deux monstres tués (sprite 220 et Malwrath 322). **5 `MONSTERRETAL COMMIT`**, dont 3 attaques Malwrath ×3 coups ; 3× `MALWRATHPROJECTILE CLEAR` `rngExact=yes` ; `MONSTERCOMBAT COMMIT` pour Malwrath `hp=11→0` et drop.
- Premier EXIT menu propre, `NATIVESAVE LOAD` checkpoint V11 **slot04, 5604 B**, map/ressources/scripts/lignes/crates/automap/monstres/topologie/positions/activation restaurés, nouvelle session native et second EXIT propre.
- Deux `RAMBUDGET RESERVE advisory=HEADROOM_OK` : marges `heap8=28416/27604 B`, DMA `69376/68564 B`. `largest8=61428` en partie. Deux `RESIDENTRESET heap8=112876→130884 released=18008 empty=1`. Deux `SYSEXIT MENU-READY frame=e687f0c7 session=off resident=empty`. Menu final `heap8=130884 largest8=86004`. Aucun panic/Guru/abort/WDT observé.
- **8 `NATIVEFRAME BOUNDARY-INLINE`** : diagnostics déjà connus, non fatals ; à conserver dans le suivi, sans les attribuer arbitrairement à SDL-E1.

## PASS matériel — OPTIONS/HELP (`231208`)

- Depuis MENU_MAIN, carte OPTIONS armée puis confirmée : BACK/VIDEO (SOUND encore désactivé). VIDEO→LUMINOSITE, réglage **50→75 %** avec `NATIVECONFIG SAVE result=committed version=3`, `BACKLIGHT SET percent=75` ; retour VIDEO, retour OPTIONS puis retour menu via `MAINBACK READY` et `OPTIONBACK FAST ... runtimeFNV=e687f0c7`.
- HELP : `MAINMODEL HELP-NATIVE lines=112`, textures `c.bmp` et `k.bmp` indexed 4-bpp décodées/adoptées ; scène preview originale PAK `ready=1` (map1, texture59), pages de 7 lignes. Parcours **scroll=0→7→14→21→28→35→42→49→56** (les 112 lignes ne sont **pas toutes parcourues**). `MAINBACK READY source=help`, menu restauré `frame=e687f0c7`, touch réarmé. `heap8=130684` et `largest8=86004` identiques avant/après HELP. Aucun panic/WDT observé.

## Verdict et limites

**PASS matériel ciblé SDL-E1** ; les scénarios principaux du rendu natif et du menu sont exercés sur le vrai CYD, en complément des tests hôte exacts. Aucune preuve de perfection visuelle à partir du log seul, et pas d'A/B performance matérielle. Seul le format image 4-bpp a été observé sur CYD ; les formats 1/8-bpp et les échecs forcés OOM restent des validations hôte. Pas de test intégral des 112 lignes HELP ni de tous les niveaux/monstres. **Après PASS : uniquement changements de documentation ; toute modification du code E1 impose un nouveau gate hardware.**



---

<a id="record-3c41e1698424b071"></a>

**Retained source:** `ESP32/MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md:1`

# Root-H — retrait du pointeur retour Render → DoomRPG : PASS sur classic CYD

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/295
- **Candidat code testé** : `07b2e055894ecd6ecec4e831ba22f6325cca594c` (attribution par parcours de flash utilisateur ; SHA firmware non imprimé dans ce log).
- **Base exacte** après fusion SDL-F2 #296 : `acdb4751963dc2cc68af457f776d895517b2fe0e`.
- **CI** : https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011962445 (push) et https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011970302 (PR) — **SUCCESS** tous deux.
- **Serial réel** : `device-monitor-261111-122807.log`, 1668 lignes, 200775 octets. Capture débutant dans OPTIONS à `uptime=10006 ms`, sans début de boot.
- **Environnement** : `esp32-cyd`, classic CYD sans PSRAM (cible du jalon ; ce log partiel n'inclut pas la ligne PSRAM).

## Frontière de code

`src/Render.h` conserve `Render_t::doomRpg` uniquement dans les builds desktop/oracle ; les profils ESP32 normaux, bringup et trace le suppriment. `EspNativeEngineRoot_initRender(Render_t* render)` initialise désormais le shell sans paramètre DoomRPG, sans retour vers la racine. Dans `render_startup_bridge.c`, l'initialiseur exige un canvas propriétaire vivant via `EspNativeRootOwners_live()`, conserve le framebuffer partagé 160×120 et lit les deux fichiers PAK `sintable.bin` / `palettes.bin` via `EspLegacyAssetSource_readAlloc` (ancien `DoomRPG_fileOpenRead` supprimé de ces deux chemins). Aucun runtime ZIP, nouveau framebuffer, backing buffer de carte ou mutation gameplay.

La taille Xtensa du `Render_t` est assertée à **108 B**, contre **112 B** avant Root-H : −4 B par instance, pas un gain RAM statique garanti. L'identité `DoomRPG_t` demeure active pour le canvas et des services de processus ; aucune suppression globale de `doomRpg` n'est encore autorisée.

## Validation CI et fingerprints

- `root_h_render_backref_host.py` : champs absents sur normal/bringup/trace, préservés sur desktop/oracle, scan **360 sources**.
- `native_render_init_retirement_host.py` : **4096 cycles** constructeur/OOM ; fingerprint legacy normalisé `d5805374` conservé.
- `native_render_setup_retirement_host.py` : **4096 cycles** layout/OOM ; fingerprint `67b0fc80` conservé.
- `native_render_startup_retirement_host.py` : **4096 cycles** framebuffer/sinus/palettes plus **six chemins fail-closed** ; fingerprint `1ca3268b` conservé.
- `native_render_palette_retirement_host.py` : **4096 cycles** conversions RGB565/allocation/libération ; fingerprint de la palette desktop `3573ad2c` conservé.
- Plateforme : builds `esp32-cyd` (859817 B flash / 80768 B RAM statique), `esp32-cyd-bringup` (882541 B / 80920 B), `esp32-cyd-trace` (877957 B / 80816 B), **0 symbole SDL lié / 0 octet de symbole SDL dans les 3 ELF**.
- Comparaison compile normale SDL-F2 seul : **859921 B / 80768 B** → Root-H + SDL-F2 **859817 B / 80768 B** : −104 B flash, RAM statique identique. Aucune conclusion sur la RAM dynamique sans A/B matériel.

## Validation matérielle ciblée

Le Serial démarre dans OPTIONS : il **ne contient pas** le reset/PSRAM, `Engine structs Render=108`, le log de lecture initiale `sintable.bin` ni le chargement `palettes.bin`. Le démarrage effectif et le bon usage en jeu des données sont validés indirectement par les images et sessions affichées ; la taille et les chemins directs sont validés par CI, pas par une ligne Serial du début.

Parcours vérifié :

1. **MENU_MAIN → OPTIONS/VIDEO** : luminosité **100→75→100**, deux `NATIVECONFIG SAVE result=committed` version 3 ; BACK sans reload, FNV menu `1945fafa`.
2. **HELP** : 112 lignes totales, navigation réelle pages `0→7→14→21→28→35→42→49→56→63` (pas jusqu'au bout), retour au même FNV menu.
3. **START → INTRO → Entrance** : intro texte/animation/hand validés, puis `/intro.bsp` CRC `623f34e4`, arène map **14095 B**, `ENGINESESSION FRESH-VISIBLE`, rendu 160×120 et HUD après chargement.
4. **Jeu** : **8 DIALOG OPEN / 8 CLOSE**, événements 8/26, scripts `EV_NEXTSTATE/EV_CHANGESTATE` repris ; **4 DOORANIM COMPLETE** ; **13 PLAYERRES COMMIT**, **13 PICKUPMINI START/END**, cases loot, Fire Ext, grenades de feedback ; aucun pickup mini laissé en attente.
5. **Combat** : Malwrath sprite322 attaque 3 fois avec projectiles 204, chaque effet drainé, **3 MONSTERRETAL COMMIT** ; impact, bordure directionnelle, flash, 3 tirs/animation et HP/armor commits. Le joueur riposte (monster combat/hit) et le gameplay continue.
6. **Deux cycles mémoire** : HUB/EXIT puis LOAD V11 slot04 (**5604 B**) et second HUB/EXIT. `2× [RESIDENTRESET] released=18008 ... empty=1` ; `2× [SYSEXIT] MENU-READY frame=1945fafa ... resident=empty`.
7. **RAM** : `2× [RAMBUDGET] RESERVE ... advisory=HEADROOM_OK` avec marges heap8 **28232 / 27420 B** et DMA **69192 / 68380 B** ; `shapeData=0x0 mediaTexels=0x0` simultanément à **13 frontières** observées.
8. **Diagnostics** : **13 `[NATIVEFRAME] BOUNDARY-INLINE`** (connus/non fatals dans ce parcours), aucun panic, Guru Meditation, WDT, abort ou `[ERROR]` fatal dans le log.

## Verdict et suite

**PASS matériel ciblé de Root-H** sur le vrai CYD pour le chargement et l'usage continu des palettes/sinus natifs, rendu/menus/jeu/combats, lecture V11 et libération RAM. Les limites sont explicitement conservées : capture sans boot ni preuves de taille `Render_t` dans le Serial ; pas de mesure A/B de performance ou de heap dynamique, pas de couverture exhaustive de toutes les cartes. Les tests CI portent précisément sur le layout et les lectures initiales.

**Gel du code après ce PASS.** Toute modification sur la PR #295 après test est strictement **documentaire**. Une fois les CI docs-only vertes, la fusion sur `main` est autorisée par l'utilisateur.

**Frontière suivante à auditer** : le pointeur retour `DoomCanvas_t::doomRpg` est encore fonctionnel dans le code natif ; il faut identifier ses véritables lecteurs (libération d'intro, images, menu) et les remplacer sans briser les paths PAK ou le fatal teardown. Ne pas retirer l'identité statique `DoomRPG_t` et le global `doomRpg` avant un jalon dédié.



---

<a id="record-b23f5e97eed6a33a"></a>

**Retained source:** `ESP32/MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md:1`

# Root-J2 — Render startup à token processus explicite : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/305 ; issue audit : https://github.com/Kharn27/DoomRPG-RE/issues/302
- **Code candidat testé par l'utilisateur** : `98ec2079254b9918c904767cff5b5772766ec23d`, basé sur `main=ae6b78e5fc3773da0ae269f69a90e75a6baed0e2` (après fusion Root-J1 #303). **Le SHA de firmware n'est pas imprimé dans le Serial** ; attribution au flash par l'utilisateur.
- **CI du candidat** : [PR #43046914423](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046914423) et [push #43046765948](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046765948) **SUCCESS**, trois profils PlatformIO, host guards Root-I / Root-J1 / Root-J2 / SDL-F5, code C extrait et exécuté 4096 cycles/2 identités/10 modes de refus, checks compiledb/ELF, C desktop non embarqué. **Normal : 859481 B flash / 80768 B RAM statique**, bringup 882185/80912 B, trace 877601/80808 B, identiques à Root-J1 ; aucune économie RAM dynamique déduite.
- **Log CYD** : `device-monitor-261111-163023.log` (**1502 lignes / 174952 octets**), vrai boot `POWERON_RESET`, puce ESP32-D0WD-V3, 4 MB flash, **PSRAM=0**, taille `Render=108 Game=0 Canvas=36 Total=641 B`.

## Frontière modifiée

`EspRenderStartupBridge_start(DoomRPG_t* root, int preRenderReady)` vérifie le token processus **explicitement transmis** par `ESP32/src/main.cpp`, et conserve les contrôles préalables : `preRenderReady`, Render et Canvas existants, PAK preflight, framebuffer PlatformVideo partagé, pitch et palettes valides. `render_startup_bridge.c` n'utilise plus `extern doomRpg` ; `esp_render_startup_bridge.h` forward déclare le type, sans allocation de mémoire. Le singleton processus `DoomRPG_t` de 1 B et les autres contrats fatal/teardown demeurent intentionnellement, comme SDL et compatibilité ; pas de changement rendu/PI/O, shapeData ou mediaTexels. Le test `root_j2_render_startup_token_host.py` remet exactement les **trois fichiers modifiés** sur leurs blob Git du main de départ puis exerce le corps C réel, fail-closed, état de tentative unique.

## Observations matérielles

- **SD montée au premier boot** `240 MiB`, PAK **241 entrées**, données HUD disponibles, `CORE/LAYOUT/PRERENDER` READY. `[RENDERSTART] Resource preflight OK`, sintable **1024 B**, palette **3280 entrées / 6560 B**, framebuffer **160×120 ×2 pitch 320, 38400 B**, pointeur partagé `0x3ffd1a10`, `Render_startup result=1 used=6576` et `RENDERSTART READY`. Mappings et MENU_MAIN READY. L'erreur SD au premier boot de Root-J1 **n'est pas reproduite** ; ce jalon n'implémente pas de retry SD.
- **MENU** : OPTIONS → VIDEO → BACK → OPTIONS BACK, luminosité 50 % déjà conservée ; HELP 112 lignes, scroll 0→28 → BACK ; MENU_MAIN recomposé sur `e687f0c7` et touch réarmé.
- **START** : 4 images intro, hand `p.bmp`, reveal/continue, 42 frames affichées et 21 ticks sautés, disposition `34116 B` libérés ; carte `/intro.bsp` CRC32 `623f34e4`, arène compacte **14095 B**, Entrance rendu et visible.
- **Gameplay réel** : déplacements/strafe/rotation, deux dialogues complets OPEN/CLOSE et reprise opcode 19, caisses transformées et loot, portes animées. **4 `DOORANIM COMPLETE`**, **9 miniatures `PICKUPMINI START` / 8 `END`** visibles (dernière peut être interrompue par EXIT ; nettoyage résident démontré), plusieurs combats. **3 `MALWRATHPROJECTILE CLEAR`** et **3 `MONSTERRETAL COMMIT`** avec dégâts, visuels et RNG respectée ; 1 `NATIVEFRAME BOUNDARY-INLINE` connu/non fatal.
- **HUB→EXIT→LOAD V11→EXIT** : slot04 `5604 B`, état de carte/scripts/topologie/monstres et position restauré ; `ENGINESESSION RESUME-VISIBLE` et nouveau combat. **2× `HEADROOM_OK`** (marges heap8 **28436/27624 B**, DMA **69396/68584 B**), **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=e687f0c7`**. **13 frontières `shapeData=0x0 mediaTexels=0x0`**, 17 messages ALIVE et aucun panic/Guru/WDT/abort. La capture se termine par un tap manqué sur MENU_MAIN réarmé (`MISS` sans crash). Pas de campagne OOM et pas de SHA firmware dans le log ; pas de benchmark A/B.

**Verdict : PASS matériel ciblé de Root-J2**. Après le test, **aucun code, aucun test et aucun workflow modifié ; documentation uniquement** avant merge. Après fusion, lire le vrai `main` et poursuivre l'audit de ce qui reste de DoomDesktop hors SDL, sans retirer arbitrairement le token processus 1B ni contourner les vérifications de durée de vie. AUDIO-A #301 demeure parallèle ; éviter ses fichiers de modification.



---

<a id="record-de50a57a61e9dfea"></a>

**Retained source:** `ESP32/MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md:1`

# Root-J3 — Pré-rendu reçoit son token processus explicite : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/307 ; audit hors SDL : https://github.com/Kharn27/DoomRPG-RE/issues/302
- **Candidat combiné matériel testé par l'utilisateur** : `72f3e6024c5b9730078f182bdf2ea04374e7bb64` sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` (SDL-F7 #306 fusionnée). Le Serial **n'imprime pas le SHA du firmware** ; correspondance fondée sur la branche indiquée et testée par l'utilisateur.
- **Log** : `device-monitor-261111-170847.log`, **1623 lignes / 187469 octets**, `POWERON_RESET`, puce ESP32-D0WD-V3 240 MHz, 4MB flash, **PSRAM=0**, `Render=108 Game=0 Canvas=36 Total=641 B`.
- **CI du candidat** : [PR run #43053365993](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053365993) et [push run #43053356031](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053356031) **SUCCESS** : 3 profils PlatformIO, audits ELF et absence C desktop lié, gardes SDL-F7 / Root-J1 / J2, corps C réel Root-J3 extrait, compilé et exécuté **4096 cycles** avec 2 identités, contrôle strict des blobs source d'origine. Statique normal `esp32-cyd` **80768 B RAM**, flash **859477 B** ; bringup **80912 / 882181 B**, trace **80808 / 877597 B**.

## Frontière supprimée

Le firmware avait déjà un propriétaire processus explicite `doomRpg` dans `ESP32/src/main.cpp`, mais `ESP32/src/esp_legacy_prerender_startup.c` utilisait encore `extern DoomRPG_t* doomRpg`. Désormais `EspLegacyPrerenderStartup_start(DoomRPG_t* root, int layoutReady)` prend ce token en argument et le transmet à `EspNativeMenuStorage_startup(..., root)`, sans lire le singleton global. Le header déclare le type `struct DoomRPG_s` de façon anticipée. Préconditions `layoutReady`, root, `menuSystem`, assets PAK `j.bmp`/`p.bmp`, et `preRenderAttempted` / `preRenderReady` restent inchangées et fail-closed. **Aucune allocation, world mutation, framebuffer, layout, PAK ou fonction SDL modifiée** pour J3 ; le processus identitaire 1 B et les contrats de teardown sont conservés. La garde Root-J2 inverse maintenant, à part et exactement, la modification du même `main.cpp` introduite par J3 avant de revérifier son blob d'origine ; elle ne change aucun code runtime.

## Observations hardware réelles

- **Un boot POWERON_RESET sain** : SD montée `240 MiB`, PAK indexé `241` entrées ; `CORE READY`, `LAYOUT READY`, `PRERENDER` preflight `j.bmp=4264 B`, `p.bmp=156 B`, `MENUSTORAGE STARTUP READY` logo `108x74` `3996 B`, `PRERENDER READY` **4156 B** utilisés (heap8 `141076`, largest8 `86004`). `RENDERSTART READY` textures sintable 1024 B / palette 3280 entrées et framebuffer partagé **160×120 × 2 = 38400 B**, `platformFB=0x3ffd1a10`, pitch 320. Mappings et `MENU_MAIN` READY ; aucune erreur SD.
- **UI normale** : MENU → OPTIONS → BACK ; HELP 112 lignes avec pages descendantes et remontantes → BACK. OPTIONS → VIDEO → THEME `1→2` persisté dans `/DoomRPG-ESP32.cfg` v3, luminosité 75 % / orientation inverse conservées. FRAME MENU initial `e687f0c7`, nouveau thème revenu `3721ecf7`; cette différence est **attendue après le changement de thème**, pas une régression.
- **START** : intro avec quatre images de PAK, story hand, 178 frames / 85 skipped, dispose `34080 B` libérés. `/intro.bsp` Entrance CRC32 `623f34e4`, arène native compacte `14095 B`, spawn `904`, gameplay `FRESH-VISIBLE`, collisions/actions.
- **Gameplay complet couvert** : caisses / loot, dialogues `EV_DIALOG 8` et `EV_DIALOGNOBACK 26` avec continuation opcode 19, animations porte (4 `DOORANIM COMPLETE`), `PICKUPMINI START` **14** / `END` **13** dans log (une miniature en cours ou interrompue à une frontière ; cleanup résident confirmé), objets/armes, mouvements, HUB. **2 ripostes Malwrath réellement commitées**, avec animations complètes, **2 `MALWRATHPROJECTILE CLEAR`**, dégâts, feedback et hitFX ; aucun faux claim de benchmark.
- **HUB → EXIT → LOAD V11 → EXIT** : chargement depuis `DoomRPG-ESP32-slot04.sav`, **5604 B**, état native map 1 + inventaire/script/lines/automap/topologie/monstres repris exactement ; `ENGINESESSION RESUME-VISIBLE`, combat après reprise. **2× `HEADROOM_OK`** : marges heap8 **28236 / 27424 B**, DMA **69196 / 68384 B** ; **2× `RESIDENTRESET released=18008 empty=1`** ; **2× `SYSEXIT MENU-READY frame=3721ecf7 session=off resident=empty`**. **17 vérifications `shapeData=0x0 mediaTexels=0x0`** à la frontière. `ALIVE` 30 messages. Aucun Guru Meditation, abort, assertion, stack smash, WDT, erreur fatale.
- **Diagnostics connus** : **5 `NATIVEFRAME BOUNDARY-INLINE`**, non fatals (owner BSS 16 B) sur transitions/sprites, pas d'erreur runtime. Ne pas confondre avec un problème nouveau de Root-J3.

**Verdict : PASS matériel ciblé Root-J3**, par comparaison avec le contrat de la PR et le log réel. **Après test, seules la documentation `PORTING_STATUS.md`, `DOCUMENTATION.md` et ce milestone sont modifiées avant fusion** ; aucun correctif runtime ou tests post-hardware. Puis vérifier CI du nouveau SHA docs-only et merge, uniquement avec autorisation utilisateur. Après merge, lire le **vrai main GitHub et SHA**, auditer les dépendances non-SDL restantes ; ne pas retirer le singleton identitaire de 1 B juste pour un faux gain RAM. Audio #301 parallèle, aucun test audio supposé.



---

<a id="record-dccb8e0155246ba7"></a>

**Retained source:** `ESP32/MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md:1`

# SDL-F9 — Render startup SDL-free, PASS matériel classic CYD — 11 novembre 2026

## Provenance
- PR [#309](https://github.com/Kharn27/DoomRPG-RE/pull/309), famille SDL [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269).
- Base de code intégrée testée (déclarée par le flash utilisateur) : `761b52aa24483bdc137d3cf0ca34f80bb782ecdd`, issue du vrai `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` après fusion Root-J3 #307. **Le firmware ne diffuse pas son SHA en Serial** : attribution au candidat flashé, pas d'identification binaire indépendante.
- CI exacte après réintégration : [push #43058624052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058624052) SUCCESS et [PR #43058636937](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058636937) SUCCESS ; 3 profils PlatformIO, hôtes et audits ELF.
- Firmware normal de CI : **859313 B flash / 80736 B RAM statique** (−168 / −32 B vs F8 859481/80768), pas de mesure runtime/A-B ni de gain CPU ou heap8 attribué.
- Matériel : `device-monitor-261111-174631.log`, **1684 lignes / 189980 octets**, un boot POWERON_RESET du classic CYD ESP32-D0WD-V3 240MHz, 4MB flash, **PSRAM=0**, `env:esp32-cyd`.

## Modifications vérifiées
- `ESP32/src/render_startup_bridge.c` : plus d'import `<SDL.h>` / `SDL_Video.h` ni de lecture `sdlVideo.rendererW/H`. Géométrie fixe issue de `platform_video_config.h` 160×120 ; contrôle statique de la cohérence du canvas.
- Retrait des alias `SDL_malloc/free` de ce seul TU au profit des routines libc identiques ; aucune ressource/owner/framebuffer supplémentaire.
- Vérification des gardes du vrai framebuffer partagé : pointeur, capacité **38400 B**, pitch **320 B**, table trigonométrique **1024 B**, palette **3280 entrées / 6560 B**. Le test SDL-F9 restaure précisément le corps avant modification : FNV `bd5d5bed`. Les oracles historiques Root-J2/J3/Render restent actifs.

## Observations Serial réelles
- SD montée **240MiB**, PAK indexé **241 entrées**, `PRERENDER READY` (4156B), `RENDERSTART READY`, `RENDERSTART result=1`, écran physique 320×240 / logique 160×120 RGB565.
- OPTIONS→VIDEO→THEME (2→0 persisté), BRIGHTNESS (75→100 persisté), retour MENU ; START→INTRO (50ms, 7 touches final continue) → `INTRODISP READY` récupérant **34080 B** → /intro.bsp / Entrance → gameplay. Boucle normale de mouvement/tour/dialogue, deux caisses transformées, ramassages, ouverture et fermeture différée des portes.
- **6 dialogues OPEN (dont 1 standalone) / 6 CLOSE**, **4 DOORANIM COMPLETE**, **11 PICKUPMINI START / 10 END observés** ; la miniature restante est suivie d'un démontage de session, sa complétion individuelle n'est pas visible.
- **2× MONSTERRETAL COMMIT** et **2× MALWRATHPROJECTILE CLEAR** après animation, gameplay restauré ; chargement du checkpoint **V11 slot04, 5604 B**, session `RESUME-VISIBLE` puis EXIT.
- **2× `HEADROOM_OK`** : marges heap8 **28268 puis 27456 B**, marges DMA **69228 puis 68416 B**. **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=1945fafa`**, **13×** invariants `shapeData=0x0 mediaTexels=0x0`. Menu HELP retesté après deuxième sortie (scroll jusqu'à 42 puis Back).
- **0** panic/Guru/abort/WDT observé ; **8 `NATIVEFRAME BOUNDARY-INLINE`**, diagnostic déjà connu et non fatal. Aucun signe de régression de démarrage Render ni de retour menu.

## Limites et suite
PASS matériel **ciblé** ; pas de test OOM, de tous les actifs d'images, de longue endurance ou de preuve binaire SHA. Après ce PASS, **geler le code testé** : commits PR post-test uniquement de documentation. Fusionner une fois CI du commit documentaire réussie et protections de branche respectées.

Suite SDL : auditer sur **le vrai `main` après fusion**, choisir une nouvelle frontière réellement compilée et bornée, sans retirer `SDL.h` ou l'ABI desktop/oracle en masse et sans toucher au firmware audio en cours d'expérimentation.



---

<a id="record-08bec2ab22d8b860"></a>

**Retained source:** `ESP32/MILESTONE_PR337_SDL_F28_NATIVE_RENDER_INTRO_CYD_PASS.md:1`

# SDL-F28 — six unités rendu/intro sans SDL.h direct natif : PASS classic CYD

## Périmètre et provenance

- PR [#337](https://github.com/Kharn27/DoomRPG-RE/pull/337), suivi [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), branche `agent/esp32-sdl-f28-native-render-intro-headers`, base du vrai `main` `2c6a96964b70ec3bc3c1a15e2b21941eb91babb4`.
- Firmware candidat associé au test utilisateur : `300e286a0a8d2cb3c283e6fc2a390e8e2b26886e` (`esp32-cyd`, **classic CYD sans PSRAM**). Le log n'imprime pas de SHA compilé dans le boot ; c'est la branche/firmware F28 que l'utilisateur déclare avoir flashée et testée.
- Source matérielle exacte `platformio-device-monitor-261114-130441.log` : **235856 octets, 1916 lignes** (nombre de lignes physiques dans l'upload), SHA256 **`0baec4673fc62e37551bdd041e8c77e14e938d94008678898edceee9aeae7e6f`**.
- Frontière de code : exactement six TUs C qui passent d'un `#include <SDL.h>` natif inconditionnel à un include conditionnel **seulement host/desktop ou `DOOMRPG_ESP32_GEOMETRY_ORACLE`** ; aucun corps C ni aucune logique de rendu/introduction, monde, RNG, assets, menu, sauvegarde ou ownership mutée. Sources : `ESP32/src/esp_native_dynamic_line_render.c`, `ESP32/src/esp_native_intro_state.c`, `ESP32/src/esp_native_plane_renderer.c`, `ESP32/src/esp_native_sprite_renderer.c`, `ESP32/src/esp_render_geometry_primitives.c`, `ESP32/src/native_first_frame_color_probe_wrappers.c`. `esp_render_geometry_primitives.c` conserve l'emplacement initial de cet include après `stdint.h`.
- `ESP32/test/sdl_f28_native_render_intro_header_host.py` restaure exactement les **6 blobs Git sources pré-F28**, garde l'ABI `DoomRPG.h`/`Render.h` C11 natif/desktop/geometry, vérifie compiledb des 3 environnements et absence d'ancien shim SDL/BMP. `sdl_f18_native_alloc_libc_host.py` reconstitue l'ancien include `SDL.h` de l'intro dans **l'oracle seulement**, sans changer le C. La correction finale du libellé du test ne touche aucune source C.
- CI firmware candidat : [push #43519205006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519205006) et [PR #43519213997](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519213997) **SUCCESS 163/163 chacune** ; 3 builds `esp32-cyd`, `esp32-cyd-bringup`, `esp32-cyd-trace`, ABI et SHA exacts PASS, compiledb et ELF **zéro fonction SDL liée, zéro octet symbolique**. Tailles statiques de la CI normale : `RAM=80736B`, `flash=860173B`; bringup `80880/882949B`, trace `80776/878325B`. Aucune économie heap dynamique imputable aux simples guards.

## Validation matérielle exacte (14 novembre 2026)

- Boot **1× `POWERON_RESET`**, ESP32-D0WD-V3 240MHz, flash 4194304B, **PSRAM=0**. FB partagé **160×120 RGB565=38400B** vers ILI9341 320×240 nearest x2. SD montée, PAK **241 entrées**, pas de runtime ZIP.
- Main HELP 4 pages down / BACK, **OPTIONS → VIDEO → THEME**, choix de thème **1→0 (CLASSIC)**, `NATIVECONFIG SAVE result=committed` format v3 sur SD ; retour OPTIONS/MAIN correct. Le FNV du menu **initial `4c01eb2b`** (thème=1 chargé au boot) devient **`27aec59e`** après changement de thème; **deux retours SYSEXIT identiques à `27aec59e`**, cohérents avec le thème choisi et non une régression.
- START nouvelle partie, intro toutes pages/animations puis `INTRODISP READY` récupère **34080B** et `/intro.bsp` Entrance CRC `623f34e4`, `EspMapRuntime arena=14095B` FNV `c3882516` ; état natif, graphique murs/plans, sprites, HUD, automap activés.
- **2 sessions gameplay** : première fraîche et une reprise `NATIVESAVE LOAD` slot04 **V11 5604B**, restauration `resources/script/lines/actions/crates/automap/monsters/topology/positions/activation/drops` ; 2× `ENGINESESSION READY`, FB/HUD présentés. Les chemins de rendu/intro touchés par F28 ont été parcourus. Nouveau SAVE **non** exercé (EXIT `saveWrite=no`).
- **5× `DIALOG OPEN` et 5× `DIALOG CLOSE`** (4 events + 1 standalone selon log), **7× `DOORANIM COMPLETE`**, **17× `PICKUPMINI START` / 17× END**, miniatures et transitions. Plusieurs caisses transformées et objets ramassés.
- **6× `MONSTERCOMBAT COMMIT`** : trois kills (Malwrath sprite322 HP **11→7→3→0**, sprite279 **13→4→0**, sprite272 **5→0**) ; **4× `MONSTERRETAL COMMIT`** après animations et projectiles, dont Malwrath triple-projectile via `MALWRATHPROJECTILE`. `MONSTERACTIVESEQ COMPLETE` **37 fois** ; **6× `MONSTER3GOAL COMMIT`** du subtype4 (trois chaînes avec continuation 2/3 et 3/3, topologyRelink committed), **aucun `MONSTERMOVE COMMIT` générique**, ne pas extrapoler.
- `MONSTERDROP COMMIT` : loot type3 subtype21 def92 tile377 `visible=1` publié logiquement ; visibilité physique à l'écran **non démontrée** par le Serial. `GIBFX PAINT/REPAINT/EXPIRE` sur sprite279, visu joueur `PLAYERIMPACT` et `VIEWFLASH` observées.
- **2× `RAMBUDGET ... advisory=HEADROOM_OK`** : margin8 **27892B** puis **27080B**, largest8 gameplay **61428B**. **2× `RESIDENTRESET` released=18008, empty=1**, et **2× `SYSEXIT MENU-READY frame=27aec59e`** ; `shapeData=0x0 mediaTexels=0x0` réaffirmés dans chaque session et teardown. 26× `ALIVE` dont dernier uptime **137355ms**, heap8=84344B largest8=61428B en gameplay ; fin de log au deuxième menu prêt.
- Aucun Guru Meditation, panic, WDT, redémarrage imprévu ou corruption signalée. **12× `NATIVEFRAME BOUNDARY-INLINE`** existent dans les traces ; ce témoin de vérification visuelle est déjà connu et **ne doit pas être traité comme PASS d'absence de tous phénomènes visuels**. Le log est la preuve du périmètre de régression, non une certification de tous les assets.
- Périmètre non démontré : SAVE neuf, affichage effectif du drop, audio matériel (AUDIOINTENT backend silent), rare drop def100, familles de mouvement monstre hors subtype4, tests de tous les niveaux.

## Clôture / suite

- Suite au **PASS matériel utilisateur**, la seule modification ultérieure de F28 est documentaire : `ESP32/PORTING_STATUS.md`, `ESP32/DOCUMENTATION.md`, ce milestone Markdown. Confirmer le diff docs-only et les CI push+PR **post-documentation** avant fusion, puis vérifier SHA réel de `main`.
- Après F28 restent **7 imports SDL.h directs non gardés de modules menu** (sans compter l'ancien shim SDL non compilé) et un audit séparé des headers transitifs / oracles desktop. Ne pas déclarer SDL globalement absent au niveau headers simplement sur la base des ELF.



---

<a id="record-436c116967dae345"></a>

**Retained source:** `ESP32/MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md:1`

# PR #341 / Issue #340 — R-A1 : oracle mural réel — PASS classic CYD (15 novembre 2026)

## Provenance et périmètre

- Base GitHub `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`. Branche `agent/esp32-arch-ra-real-span-oracle`, PR [#341](https://github.com/Kharn27/DoomRPG-RE/pull/341).
- Candidat **source testé** `6a9f4b384649259674e99d3ec82ecc29699be217` : deux tests hôte (`native_wall_boundary_inline_host.c/.py`) + `ARCH_RA1_WALL_SPAN_AUDIT.md`. **Aucune modification du firmware de production** depuis `main`. La capture Serial n'embarque pas un identifiant SHA firmware ; attribution au candidat d'après la branche annoncée testée par l'utilisateur.
- Nouvel oracle : extraction de la **vraie fonction historique `src/Render.c::Render_SpanMode0`**, compilation avec `sampleWallSpan` et `prepareLegacyWallGuard` réels de `ESP32/src/esp_native_first_frame.c`, atlas logical 4-bpp synthétique dans le seul test host (interdit dans firmware).
- `2000` prélèvements préexistants + **4098 comparaisons nibble/pixel** host, golden FNV32 `ae456812` vérifié, span 9 pixels franchissant 2048 et exerçant boucle legacy déroulée par huit ; double PAK non adjacent `logical15 actual40 source20480 → actual68 source32768`, refus des sources manquantes/corrompues, garde 4 entrées BSS, reuse sans nouvelle lecture. Mesure **fixture hôte uniquement** : 12 lectures/85 octets jusqu'au premier garde, puis zéro lecture additionnelle à sa réutilisation. Ne pas interpréter comme mesure SD sur CYD.
- [CI PR #43698457010](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698457010) et [CI push #43698451658](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698451658) **SUCCESS 166/166 chacune** sur le candidat, trois profils firmware compilés et contrôles hôte. CI post-documentation à revalider.

## Capture matérielle vérifiée — firmware normal `esp32-cyd`

- Fichier fourni par l'utilisateur `platformio-device-monitor-261115-103040.log` : **1997 lignes, 240825 octets**, SHA256 `fdce8c8f1e85f6f104c619e1239da4f39b0f459e42a41830c7f0922cb8859d2d`.
- 1 boot `POWERON_RESET`, ESP32-D0WD-V3 révision 3, 240 MHz, **4 Mo flash, PSRAM 0**, SD 240 MiB, **PAK 241 entrées**, framebuffer logique 160×120 RGB565 38400 B, sortie 320×240 nearest x2. **25 `ALIVE`** jusqu'à uptime **133962 ms**, dernière sortie menu effectuée ensuite ; aucun deuxième reset, panic, Guru, abort, Backtrace, WDT ou échec de rendu détecté.
- Options → Video → Theme : **INFERNO(1)→CLASSIC(0)**, `NATIVECONFIG SAVE result=committed` V3 (12 B), HELP scrolling/back, retour MENU_MAIN stable à FNV `9b2f0032` après changement de thème. Ne pas comparer ce FNV à un ancien thème différent.
- START → intro entière et disposal **+34080 B**, `/intro.bsp` Entrance CRC `623f34e4`, map native arena **14095 B**, FNV `c3882516`, `FRESH-VISIBLE`, parcours gameplay avec rotations, strafes, caisses, portes, pickups et dialogue.
- Deux sessions (new game + LOAD V11 slot04 **5604 B**), restauration exacte déclarée resources/script/line states/textures/automap/crates/monster states/topology/positions/activation/drops, `RESUME-VISIBLE`. **9 dialogues OPEN/CLOSE** (8 event 8/26 + 1 standalone), **7 `DOORANIM COMPLETE`**, **18 `PICKUPMINI START` et 18 END**, deux `CRATE COMMIT`, 33 `MONSTERACTIVESEQ COMPLETE`; deux `MONSTER3GOAL COMMIT`, aucun `MONSTERMOVE COMMIT` générique.
- Malwrath sprite322 **2 `MONSTERCOMBAT COMMIT`, HP 11→8→0**, 3 `MONSTERRETAL COMMIT` au total (dont une autre créature), projectile natif ; `MONSTERDROP COMMIT` def99/small medkit tile285 et deux `RENDER-CULL reason=player-tile`. Ne pas prétendre drop visuellement affiché avant pickup, ni nouvelle sauvegarde V11 (aucune écriture SAVE V11 dans ce log). Coordonnées de projectile Malwrath avec bit haut déjà connues ; hors périmètre R-A1.
- 2× `RAMBUDGET RESERVE advisory=HEADROOM_OK`, `margin8=27892` en session fraîche, `27080` en LOAD, largest8 gameplay **61428 B** ; concorde avec F31 et ne prouve **aucun gain RAM** attribuable aux tests host.
- 2 `RESIDENTRESET` libèrent **18008 B** chacun, `empty=1`, suivis de deux `SYSEXIT MENU-READY`, fin stable `frame=9b2f0032`. Aux frontières inspectées `shapeData=0x0 mediaTexels=0x0`.
- **14 `[NATIVEFRAME] BOUNDARY-INLINE`**, tous des résolutions bornées : **10** × `logical15 actual40 source20480 → successorActual68 successorSource32768 byte11`, **4** × `logical49 actual112 source65536 → successorActual116 successorSource69632 bytea7`; 2 couples de texture distincts, garde BSS de 16 B/entrée, **0 `NATIVEFRAME FAILED` / `SPAN_OOB`**. Le nombre de lignes de diagnostics **n'est pas le nombre de pixels en frontière**, ni une mesure de fréquence des `packedIndex==2048` en production.

## Conclusion et limites

**PASS CYD R-A1** pour le jalon borné d'oracle hôte + non-régression firmware normal. Le rendu, la topologie mémoire, les RNG, le PAK et les wraps **n'ont pas changé**. Aucune preuve de parité pixel réelle acquise sur les assets originaux : l'oracle utilise des données synthétiques, les golden FNV de frames complètes, différentes phases animées et la latence/coût I/O microSD restent à construire avant le refactoring R-B. `packedIndex>2048` n'a pas été instrumenté en fréquence au-delà du fail-closed de l'oracle.

**Discipline post-test :** aucune modification C/C++/Python firmware ou test après le PASS. Les seuls commits post-PASS sont Markdown, CI post-doc à vérifier, PR sans merge automatique. L'utilisateur a déclaré le test « Ca m'a l'air niquel » mais **n'a pas demandé explicitement de fusion dans ce tour**.



---

<a id="record-4ed93e9d122a6f9b"></a>

**Retained source:** `ESP32/MILESTONE_SPRITE_REMASTER_P2C_CYD.md:1`

# SPRITE-REMASTER P2c — physical CYD visual/runtime PASS, CI runner pending

## Qualification

- Date: 2026-12-12. Physical classic ESP32-2432S028R, ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM.
- Tested embedded SHA: `3c96d7c27049685b9c075efdf779a47f08c41ff6`, normal alternate-panel environment `esp-cyd-inverted`.
- Serial evidence: `platformio-device-monitor-261212-030854.log` (user-supplied; 15,480 split lines). User reports “impec!” after the ready-to-copy PAK correction.
- The P1b artwork README/manifest describe historical offline authoring; P2c is the runtime qualification.
- Boot PAK: 242 entries, index FNV `f3354d5d`, payload FNV `8c750b5b`, payload 2,457,573 B, full PAK 2,462,437 B. Flash CRC PASS and BOOT-HIT, no erase/write at this boot.

## Raster witnesses

All 12 explicit SPRITEVARIANT RASTER records have logical=17, positive rasterized pixels and rngConsumed=0.

| Log line | Sprite | Weapon | Alt | Anim | Alive | Variant | Pixels |
|---:|---:|---:|---:|---:|---:|---|---:|
| 1354 | 241 | 3 | 1 | 2 | 0 | shotgun_guy | 213 |
| 1426 | 243 | 2 | 0 | 0 | 1 | original | 82 |
| 1442 | 243 | 2 | 0 | 1 | 1 | original | 170 |
| 1513 | 243 | 2 | 0 | 3 | 1 | original | 194 |
| 1529 | 243 | 2 | 0 | 6 | 1 | original | 181 |
| 1560 | 243 | 2 | 0 | 4 | 0 | original | 445 |
| 1571 | 243 | 2 | 0 | 2 | 0 | original | 240 |
| 3156 | 82 | 3 | 1 | 3 | 1 | shotgun_guy | 90 |
| 3222 | 82 | 3 | 1 | 0 | 1 | shotgun_guy | 83 |
| 3367 | 82 | 3 | 1 | 6 | 1 | shotgun_guy | 189 |
| 3399 | 82 | 3 | 1 | 4 | 0 | shotgun_guy | 187 |
| 3499 | 84 | 3 | 1 | 5 | 1 | shotgun_guy | 1472 |

Entrance: loaded dead shotgun zombie and live original pistol zombie. Sector 1 (/level01.bsp): shotgun variant idle, movement, pain, death and attack raster witnesses. Variant animation 5 uses the same authored PNG as animation 1 (manifest alias); animation 1 itself has no explicit shotgun raster witness in this log. Animation 5 coincides with MONSTERATKVIS ARM sprite 84, presented=1, rngExact=yes, immutableSprite=yes. Pain/death witnesses for sprite 82 accompany its combat rolls. Six distinct authored poses represented; no separate optical judgement per pose. No additional monster logical IDs or BSP rewrite needed for this distinction.

## Session observations

13 ENGINESESSION READY records across five map IDs (1, 2, 3, 4, 9); 13 RESIDENTRESET empty=1 records; 26 explicit shapeData=0x0/mediaTexels=0x0 pairs. No panic/assert/watchdog marker found. Last uptime 27,817,761 ms, heap8=87,452 B, largest8=55,284 B; extended idle is not equivalent to extended active gameplay. These are observational checks, not a complete regression or heap-delta proof. No physical test-runner qualification claimed.

## CI / release gate

Tested SHA push workflow [48912850071](https://github.com/Kharn27/DoomRPG-RE/actions/runs/48912850071): overall FAILURE; inventory/Arsenal audit and GC-SCRIPT P3 original PAK witness extraction jobs SUCCESS.
PlatformIO job 150432370292:
- esp-cyd-inverted SUCCESS, RAM 99,716 / 327,680 B, flash 1,427,749 / 1,507,328 B (79,579 B free).
- esp32-cyd SUCCESS, RAM 99,716 B, flash 1,427,733 B (79,595 B free).
- esp32-cyd-test-runner FAILED size check, 1,508,569 / 1,507,328 B, over by 1,241 B. Inverted runner not qualified by this run.

The normal runtime/visual milestone is PASS, but the branch is **not merge-ready** until the opt-in runner flash overflow is fixed and CI revalidated without removing coverage. Keep the approved artwork and ready-to-copy `sdroot/DoomRPG-ESP32.pak` intact. Preserve original fixture. Do not expand remaster scope until the CI gate is resolved. No merge authorized. This qualification commit is documentation only; no local build claimed.

## P2d/P2e — runner-only image-size correction (CI pending)

P2d `f92d95df4259b23566ca2e7c7d2603faa08fe548` removed temporary RA2B/FIREVIS normal-play telemetry from both runner profiles only. Push [48962747449](https://github.com/Kharn27/DoomRPG-RE/actions/runs/48962747449) passed all four PlatformIO builds, including normal/inverted runners at 1,507,225 / 1,507,257 B reported flash (1,344 B recovered in normal runner vs P2c). Actual normal runner boot image 1,507,584 B exceeds 1,507,328 B by 256 B; strict image gate still FAIL, inverted image size not reported by that run. Normal production reported sizes unchanged.

P2e additionally compiles out six exact blocks of optional normal-play sprite raster/transient Serial instrumentation in the runner only (variant witness declaration/call, transient pixel-before sample and three transient reports). No change to sprite payload selection, frame/pose, transient raster or counters, failure paths, gameplay, assets, PAK, partitions, registered cases, deadlines, assertions or structured CYDTEST report. Original/normal/trace/host code retains the instrumentation; historical source inverse removes only the six guard pairs, then applies the unchanged P2b inverse. Actual image-size gates remain mandatory for both runners. No local Xtensa build or fresh physical test claimed. Prior production CYD evidence retained for its tested SHA. P7 consolidation stays separate (#538). No merge yet.



---

<a id="record-f0474200134790eb"></a>

**Retained source:** `ESP32/MILESTONE_UAC_MENU_P2_GEOMETRY_PENDING_CYD.md:1`

# UAC-MENU-P2 — correction du cadre trop large, retour utilisateur (PENDING CYD)

Base de compilation : **agent/uac-menu-preview**, HEAD `3c6c61ec5a8f311ce39aade3b472db17559a4ce8` (P1 audio SD music pump + repaint partiel conservé). Branche de test : `agent/uac-menu-balance-128` / PR #402, titre historique. `main` GitHub vérifié `b1c6660d55f39623c4e24d874b049cd9b452ad47`. PR #400 toujours ouverte et en draft.

## Défaut constaté
La première tentative P2 rétrécissait les boutons de 110 à 100 **en même temps** que le cadre de 158 à 128. Il subsistait 14 px de marge de chaque côté. Retour utilisateur : « le cadre est encore plus large que les bouton ». Cette réduction conjointe était une erreur de géométrie.

## Correction
- **16 boutons strictement identiques aux BMP du main #399**, 55×20 en 120 et 110×40 en 240 ; aucune compression de typo, pictogramme, alpha, hauteur ou logique de sélection.
- Seuls **les deux BMP de cadres** sont reconstruits : 79×120→**59×120**, 158×240→**118×240**. Les découpes centrales locales `x12..66` (120), `x24..133` (240) sont copiées **octet pour octet** aux nouveaux `x2..56` et `x4..113`. Les bords latéraux d'origine (12 ou 24 px) sont rabattus par échantillonnage horizontal BOX alpha prémultiplié (2 ou 4 px). Les détails du panneau situés au centre ne sont pas déformés.
- Sur écran 320×240 : zone logo **202 px** (au lieu de 162), panneau **118 px**, boutons tactiles **x206..315** avec 4 px de bord de chaque côté. Le logo logique occupe 102 px : largeur à l'écran presque 204 px idéale (écart ~0,98 %).
- Même mode 120 nearest ×2 / mode 240 natif, mêmes 4 actions, même double-tap, y=[20,74,128,182] et hauteur 40. Les zones mortes restent entre les boutons, pas de contact logo.
- Le budget de buffers image est statiquement **6680 B BSS** (outRows 2560 + frameRows 1888 + buttonRows 1760 + pixels 472). Maximum deux BMP ouverts simultanément, pas de PSRAM, aucun changement au framebuffer gameplay 160×120 ni au backing PAK/ZIP.
- `esp_uac_menu_preview.cpp` est basé sur **la dernière P1**, donc `EspEntranceMusic_pumpMenuPreview()`, le repaint partiel des boutons et son instrumentation sont préservés. Le patch de selection est déplacé x206, la découpe du cadre relative devient -4.
- 18 empreintes SHA256 du firmware / manifeste mises en cohérence (16 empreintes d'origine + deux cadres nouveaux). Préflight refuse les anciennes images de cadre. 20 PNG de preuve actualisés dans `artwork/menu-uac/previews`, jamais dans sdroot.

## Retest physique requis
1. Copier les **deux cadres BMP modifiés** de la branche et conserver/restaurer les 16 BMP bouton originaux de #399 dans `/doomrpg/img/` sur la SD ; garder `credits.bmp` et le `/DoomRPG-ESP32.pak`.
2. Compiler/flasher `agent/uac-menu-balance-128`, environnement **esp32-cyd normal**. Photos CLASSIC → 120 ×2 → 240 natif, juger le cadre, logo non aplati, lisibilité de OPTIONS et contours sans découpe.
3. Tester double-tap de START/LOAD/OPTIONS/HELP et retour, zones mortes, conservation du son et absence de FD error.
4. Fournir logs Serial complets : MODE, PRESENT, sdMs/lcdMs/paint, audio, heap8 et éventuels panic/WDT.

**PENDING : ce correctif n'a pas été testé sur le vrai CYD, ne pas fusionner avant preuve hardware.**

## Réconciliation avec P1 final (avant fusion)

La PR #400 a ajouté depuis la base P2 un quatrième choix `240→120` (BMP 240 échantillonné à 120 puis doublé), avec tests de parité d'échantillonnage et optimisation du scanout audio. **Ces fonctions sont conservées** : le mode se déroule maintenant CLASSIC → 120×2 → 240→120×2 → 240 direct → CLASSIC. La géométrie 202/118 et les boutons 110px sont identiques dans les trois aperçus.

Le code P1 actuel a volontairement `kStrictSha256=false` pour accepter des BMP d'artiste conformes au format V4 ; le préflight vérifie toujours les en-têtes/masques/dimensions/tailles et les 18 empreintes compilées correspondent aux livrables. Ne pas revendiquer de contrôle SHA actif à l'exécution. Le rendu `240→120`, le moteur audio et les tests host de décimation P1 sont maintenus par cette réconciliation. Retour utilisateur « Pour moi c'est ok ;) tu peux fusionner :) » : **acceptation visuelle**, non preuve Serial d'une nouvelle build fusionnée. La validation matérielle technique reste bornée aux retours/photos réellement fournis.



---

<a id="record-7ad7855e8b0ffe02"></a>

**Retained source:** `ESP32/MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md:1`

# WALL-SD-P1 — audio validé au deuxième test, correction visuelle PENDING CYD

**Branche :** `agent/esp32-wallpaper-sd-overrides`, [PR #434](https://github.com/Kharn27/DoomRPG-RE/pull/434) (DRAFT).
**Base main vérifiée :** `a40d96eceb94844551a3a3fcd8036d0497d79d93`.
**Source matérielle :** `platformio-device-monitor-261122-175956.log`,
544 lignes, SHA256 `b9d1ba5ca3fa98b0a8d96dc702b7fb993d700e7bcc9ee3c2d54cb3d36f912cac`.
Le candidat testé était la première version `c8/e8`, HEAD
`56979e6d9b061ecb834012bc521f811e26a08ff8` **par contexte**
(le Serial ne transporte pas de SHA firmware).

## Premier essai : échec matériel, cause vérifiée

- `[WALLSD] ACTIVE` pour les deux fichiers BMP8.
- Menu `M_DM2TTL.wav` : `PLAY` et lecture DAC confirmée.
- Intro `M_IN_CIT.wav` : `WAV_OK` suivi de `HEAP-POST-REJECT
  before=66540 after=45764 minAfter=47104` puis `FAIL-HEAP`.
- Entrée map1 `M_STALKS.wav` : `WAV_OK`, puis
  `HEAP-POST-REJECT before=65596 after=44820 minAfter=47104`,
  `FAIL-HEAP`. Ce ne sont pas des WAV absents ou mal encodés.
- Image `e.bmp` : fond rose non uniforme d'après le testeur ;
  audit exact de la palette BMP : 7 527 pixels `#FF00FF`, mais
  3 077 pixels `(255,4,255)` et d'autres nuances proches
  non reconnues par la clé exacte du renderer.

## Correctif candidat (non encore matériellement validé)

1. `c.bmp` passe de BMP8 25 654 B à **BMP4 12 406 B** avec
   palette quantifiée RGB565 16 entrées. Coût RAM de c désormais
   identique au c BMP4 du PAK (hors structures), soit **13 248 B
   récupérés** par rapport au précédent test.
2. `e.bmp` conserve le BMP8, mais **12 022 pixels** sont maintenant
   uniformément indexés à 0 / `#FF00FF`, y compris les 4 495 pixels
   roses parasites détectés par classification couleur.
   Il conserve 4 362 pixels opaques ; le masque normal du moteur
   n'est pas modifié.
3. Le cache de ranges PAK *en gameplay* passe de 19 à 15 KiB et
   de 288 à 256 entrées, soit **4 480 B de capacité/metadata**
   retranchés de l'owner. Lectures flash bornées en cas de miss,
   sans changement de format ni du framebuffer.
4. Les gardes audio restent exactement à **61 440 B avant ring** et
   **47 104 B / largest16 384 B après ring**. Aucun faux
   `PLAY` ni baisse du seuil de sécurité.
5. Projection illustrative sur les mesures de ce premier log,
   en supposant le reste invariant : intro `45764+13248=59012`
   B post-ring, gameplay `44820+4480=49300` B.
   **Ce n'est pas une mesure du correctif ni une garantie de PASS**.

Les override SD restent individuels, les PAK BMP4 inchangés comme
replis, `shapeData=NULL`, `mediaTexels=NULL`; pas de PSRAM, ZIP
runtime, buffer image pleine taille ou second reader.

## Retest impératif du firmware normal esp32-cyd

1. Recopier les **deux fichiers corrigés** `c.bmp` et `e.bmp`
   sous `/doomrpg/img/` de la microSD et recompiler/reflasher le
   HEAD corrigé (pour obtenir le nouveau cache L1).
2. Contrôler `[WALLSD] ACTIVE c.bmp indexed=4`,
   `e.bmp indexed=8`, les planètes, la disparition des confettis roses.
3. Contrôler `[ENTRANCEMUSIC] PRIMING` puis `PLAY` pour
   `M_IN_CIT.wav` et `M_STALKS.wav`, puis
   `[INTROMUSIC] PRESTART ready=1`,
   `[LOADAUDIO-L1] PRESTART ... ready=1`. Aucun
   `HEAP-POST-REJECT`, aucune coupure, pas de WDT/panic.
4. Relever `heap8`, `largest8`, `[RAMBUDGET]`, cache hit/miss
   et fluidité tactile en gameplay. Tester ensuite LOAD si possible.
5. Conserver la PR DRAFT jusqu'au nouveau log matériel :
   un CI vert ne vaut pas un PASS CYD.

**Statut : première version FAIL matériel ; correctif à retester.**

## Deuxième vrai test — AUDIO PASS, fond loading MIXTE

`platformio-device-monitor-261122-182021.log`, 537 lignes,
SHA256 `080dbe1e2765bd43a93bda64b19bc6f3f35e5ad7c3168cc635e690fb33c4ad9a`.
Le firmware est identifié par le contexte du test, sans SHA série :
- menu M_DM2TTL.wav PLAY / FINAL underruns=0 recoveries=0 ;
- intro M_IN_CIT.wav PRIMING heap8=59032 largest8=27636 /
  PLAY / PRESTART ready=1 / FINAL underruns=0 ;
- Entrance M_STALKS.wav PRIMING heap8=49300 largest8=34804 /
  PLAY / PRESTART ready=1 failClosed=0 ;
- RAMBUDGET HEADROOM_OK margin8=12732B, cache 15360B / 256 entrées,
  shapeData=mediaTexels=NULL, aucun panic observé sur la capture.
- MAIN UAC deux mises à jour de sélection 17 et 18 ms,
  sdMs=0, sans underrun : manque de réactivité ressenti mais non
  expliqué par ces deux temps de dessin. Contrat de double-tap inchangé.
- Le chargeur affichait les étoiles PAK dans BEGIN/BSP/RUNTIME/RESTORE,
  puis étoiles SD dès FLASH-READY : bascule visible signalée par le testeur.

## Nouveau candidat visuel (non reflashé)

La version initiale `e.bmp` SD est rétablie bit-à-bit (blob Git
`16fe8cd8ddff2b18e040d69134bfb355fe2bb32b`) pour comparaison
visuelle. Les nuances rose proche-magenta pourront réapparaître.
Une entrée C-only SD standalone permet au premier écran de loading de
lire la source microSD **avant** l'ouverture du PAK ; libération du
handle après blit ligne par ligne, puis éventuel repli PAK. Source du
premier écran verrouillée aux checkpoints ; callback PAK incompatible
reporté plutôt que d'afficher un autre ciel.
Fusion logique sur `main=c1a8c2820e5f7a75d8097e873905ec8e11fb53f7`
préservant le LOADING a.bmp thématisé de #433 et son cache 420 B.
Pas d'allocation de nouveau framebuffer ni modification audio.
**Retest nécessaire du nouvel écran et des animations, PR reste DRAFT.**

## Rectification de la demande : e.bmp du PAK, fichier SD corrigé intact

La restauration du `e.bmp` SD d'origine dans le candidat intermédiaire
`06237aa79c826c30a17bce12c82a1839e99b122a` était une **erreur
d'interprétation**, corrigée **avant tout test physique de ce candidat**.

- L'asset `sdroot/doomrpg/img/e.bmp` reprend exactement le BMP8 corrigé
  (`0768ffd1d1bb45a3206c347c8022f36689591f3c`, 17 462 B,
  12 022 pixels clé), sans perte de la correction des nuances roses.
- Pour le comparatif visuel demandé, le runtime désactive expressément
  **l'override e.bmp SD**, qui charge donc le BMP4 du **PAK natif**.
  Aucune opération sur la microSD nécessaire pour e.bmp.
- Le ciel `c.bmp` reste SD/BMP4 actif, et le premier cadre de LOADING
  ainsi que son parcours restent sur la même source. Le titre LOADING
  `a.bmp` thématisé fusionné de `main` est préservé.
- Le test host garantit simultanément `c.bmp` SD,
  `e.bmp` PAK malgré la présence du `e.bmp` SD, et le fichier E8
  corrigé exact conservé dans le dépôt. Aucun seuil audio modifié.

**Ce candidat corrigé reste PENDING TEST CYD.** Les résultats audio PASS
du deuxième test concernent la version précédente `e1007bd...`, pas
ce mélange C4 SD / E4 PAK. Aucun merge automatique.


## Troisième test réel — C4 SD stable dès BEGIN, E4 PAK, PASS CYD / MERGE-READY

**Log :** `platformio-device-monitor-261122-185034.log`, 1 578 lignes, SHA256 `b758888db044859d4e03d47fee55d392927dc710c450f89519a3c188a39e5df9`.
Candidat de référence par contexte GitHub : `fef1c4c525c67d9709f41f676bd9950b0fd38457` (le log ne contient pas le SHA binaire).
- `e.bmp` : source SD volontairement désactivée ; `[MAINSTART] INTRO-ASSET e.bmp ... backing=pak` et `[NATIVEIMAGE] DECODE 128x128 4-bpp ...` ; **aucun** `[WALLSD] ACTIVE name=e.bmp`. Le fichier SD corrigé reste exactement au blob `0768ffd1d1bb45a3206c347c8022f36689591f3c` (12 022 pixels clé magenta).
- `c.bmp` : `[WALLSD] ACTIVE name=c.bmp source=SD indexed=4 bytes=12406` puis `[TRANSITIONLOAD] BEGIN ... backgroundSource=SD font=a.bmp-themed theme=2`. Les frames n=2..8 restent toutes `backgroundSource=SD`, `overall=7..100` : pas de bascule vers le ciel PAK.
- LOADING font native : `[LOADFONT] READY name=a.bmp backing=SD glyphs=7 inkBytes=420 theme=2`.
- Audio intro `M_IN_CIT.wav` : `PLAY`, `PRESTART ready=1`, `FINAL underruns=0 recoveries=0` ; Entrance `M_STALKS.wav` : `PLAY`, `PRESTART ready=1 beforeWorldPresent=1`, et `STREAM` jusqu'à 50 s avec `underflows=0 recoveries=0`.
- RAM : `[RAMBUDGET] RESERVE ... margin8=16444 ... advisory=HEADROOM_OK`, `shapeData=mediaTexels=NULL`, aucune erreur fatale observée dans ce log.
- Point **distinct à suivre** : pendant la navigation dans l'aide du menu, le titre `M_DM2TTL.wav` subit un manque d'alimentation (`FINAL underruns=13633, recoveries=1`, `maxPublishGapMs=1214`). Cela ne touche pas le chemin de chargement C4 SD/E4 PAK ni l'intro/Entrance (0 underrun) ; ne pas prétendre audio menu parfait.
- Validation utilisateur : conserver exactement cette combinaison et autorisation explicite de fusion. Double CI sur le HEAD code `fef1c4c` : SUCCESS (push et PR). Les modifications post-PASS ci-présentes sont **documentation uniquement**.

**Statut : WALL-SD-P1 matériellement validé, merge-ready pour la combinaison c.bmp SD + e.bmp PAK, e.bmp SD corrigé préservé.**



---

<a id="record-14f2b814db07e3b2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:136`, `ESP32/DOCUMENTATION.md:132`

## PERF-LCD-REGION P9 — final production gameplay CYD PASS (3 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P9 final evidence](MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md). Tested production profile esp-cyd-inverted, contextual branch HEAD `20c7a0dd7ffb6f2c07d0ff495771a2b0cddbc752` (no boot SHA printed); main verified `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. P8 docs-only CI push46994573666 / PR46994582254 SUCCESS. Fresh Entrance, one boot, clean exit without checkpoint write. 3511 real eligible presents, 3257 partial/254 full, 3 rollovers, 36 invalidations, 149 consistent reports, 461278720 B sent / 78010880 B saved (14.4655%), mean total30.142ms, state2356B, sampled heap8 min41808 largest22516 stack1676. 286/286 nonempty monster turns, 68/68 pickup lifetimes, 30/30 dialogs, 239 SFX accepted, 34716959 gameplay IRQ0 frames zero underrun/recovery/gapsOver90us; max publish491ms. User reports good gameplay with latency on monster reveal; five SIGHT-HOLD guardMs350 witnesses, followed by attack wait/animation in first example; not a measured end-to-end delay or established LCD regression. Keep transport frozen; separate activation latency, visibility and pickup cadence TNR investigations. P9 PASS in exercised scope, final docs-only CI pending and explicit merge authorization required. No claim of complete optical parity, level completion or all maps.




---

<a id="record-ffb69f75420b081d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:144`, `ESP32/DOCUMENTATION.md:140`

## PERF-LCD-REGION P7 — automated endurance CYD + CI PASS (2 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P7 evidence](MILESTONE_PERF_LCD_REGION_P7_CYD_PASS.md). Tested SHA `37f48441a29162f5c8ccdc46db27c09b29fc9129`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`, sync `f674c609bc4668af450e4ea85769596f8918ed8b`. CI push46976827694 / PR46976840270 SUCCESS. One inverted boot, 1+51+51=103/103 PASS, zero FAIL/SKIP/UNSAFE. Three real 1155-present runs in Junction, 3465 frames, 3/3 rollover/invalidation/full recovery/partial resume. 451970560 B transmitted / 80253440 B saved (15.079%, excludes independent region write), 20/19/19 cached rows, batch1 mean29.199/29.480/29.480ms. 102 exact heap handbacks, one known first SD -200 B, nine lazy-owner +7024 B, final114016 B; sampled min65624 largest40948 stack2060. No user checkpoint, no physical audio service, no GRAM readback or dynamic visual parity claim. P6 manual evidence remains valid in scope. Next: bounded dynamic LCD owner/automap round-trip TNR, then final real gameplay; visibility and pickup cadence separate investigations. No merge authorization.




---

<a id="record-23c1da30f183d8d8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:148`, `ESP32/DOCUMENTATION.md:144`

## PERF-LCD-REGION P5b — CYD rollback transport PASS (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P5b](MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md). Candidat contextuel `7c5795ee1bad1d25810b62636dab56e2ce3976c3`, CI push46868602528 / PR46868613412 SUCCESS. Sector1 slot05 -> menu, 590 présentations, 549 partielles/41 complètes, 37 forcées, 77765120 B transmis / 12858880 B économisés (14,189%), 1871 fenêtres, cache11288/topRows6996/topSkipped6110, 5 invalidations. Plan271us, commit92us, LCD29748us, total30296us, état2352B, heap8 min48428 largest min30708 HWM1740. 51/51 tours, 7/7 PICKUPMINI START/END, 51 SFX sans rejet/drop, IRQ0 2692563 frames sans underrun/recovery/gapOver90us; publication max547ms, 2 gapsOver500ms (sans underrun). READY NULL, MAPFLASH REUSE, HUB et sortie menu propre. LCDREG4 seul, aucun LAMP5/LCDREG5. Confirmation visuelle clignotement non explicitement donnée; ne pas prétendre PASS visuel. P6: dissocier la limite de télémétrie 1024 de l'autorité du cache, maintenir politique P4 et invariants physiques à l'identique, lots de mesures bornés. Lampe HUD et pickup strictement indépendants et inchangés.

---




---

<a id="record-09a164f910c3c303"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:154`, `ESP32/DOCUMENTATION.md:150`

## PERF-LCD-REGION P5 — CYD visual REJECTED / P5b exact P4 rollback (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P5](MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md). Candidat contextuel `5521da2b714394bfa224cf3444ad5947972335d0`. Sector1 slot05 -> menu: 198 présentations, 185 partielles/13 complètes, 13 forcées, 25898240 B transmis / 4514560 B économisés (14,844%), 383 fenêtres, topRows2574/topSkipped2243, cache3960 lignes cumulées; plan302us, commit88us, LCD29510us, total30134us, état2364B, heap8 min48452 largest30708 HWM1916. 8/8 tours, 6/6 pickup START/END (ne prouvent pas les phases visibles), 5 paires LAMP5 deferred, 17 SFX sans rejet/drop, 725055 frames audio gameplay sans underrun/recovery/gapOver90us, retour menu propre. Utilisateur: « l'objet rammassé ne clignote plus », préfère carré rouge dans HUD supérieur. Rejet fonctionnel/esthétique; aucun gain mesuré vs P4 (parcours non appariés). CI P5 push46863931130 / PR46863944092 FAILURE, étape push themed Doom a.bmp LOADING title and fallback; cause non établie. P5b restaure l'intégralité des blobs non documentaires de P4 (parent docs-only `89b391859289fcfdbdef3c8398e8e6d44536deea`): lampe (152,2), pickup indépendant, pool 32 candidats/20 slots, y0..7 toujours transmis. Aucun prototype résiduel, aucun changement main/RES60. Nouveau test visuel ciblé, CI et CYD P5b à confirmer. Ne pas réintroduire la mutualisation; poursuivre éventuellement avec transport seulement après restauration validée.

---




---

<a id="record-0053da3f0f56b3dd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:160`, `ESP32/DOCUMENTATION.md:156`

## PERF-LCD-REGION P4 — CYD transport PASS (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P4](MILESTONE_PERF_LCD_REGION_P4_PENDING_CYD.md). Candidat contextuel `92c4e6e53690d47654a8eaede45574955c14781a`, CI push46857209181 / PR46857221441 SUCCESS. Sector1 slot05 -> menu, 750 présentations (rapport final sur invalidation, cap non atteint), 703 partielles/47 complètes, 47 forcées, 97726720 B transmis / 17473280 économisés (15,168%), 2155 fenêtres, topRows8990/topSkipped8050, cache14974 lignes cumulées; plan284us, commit60us, LCD29416us, total29952us. Etat2352B, heap8 min48468 largest30708 HWM1708; 44/44 tours, 6/6 PICKUPMINI, 37 SFX sans rejet/drop, IRQ0 1960287 frames sans underrun/recovery/gapOver90us, max publication500ms, 1 MAPFLASH REUSE, READY NULL, sortie menu propre. Carré rouge toujours en haut confirmé (attendu); aucune validation visuelle exhaustive, fin mission/rotation physique non exercées. Comparaisons non appariées. P5: déplacer lampe dans viewport avec priorité pickup et ouvrir les 40 lignes HUD au même budget de 20 slots. Draft conservée.

---




---

<a id="record-9a3366f539952449"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:166`, `ESP32/DOCUMENTATION.md:162`

## PERF-LCD-REGION P3 — CYD measurement PASS / codec REJECTED (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P3](MILESTONE_PERF_LCD_REGION_P3_PENDING_CYD.md). Candidat contextuel `0e1a5e5a1b1fc6008daf035927498243cde2b450`, CI push46743107467 / PR46743123589 SUCCESS. 1024 échantillons, 944 partiels/80 complets, 64 forcés, 147932160 B transmis/9354240 économisés (5,947%), 2063 fenêtres, 7931 lignes cache, 7308 omises, **blockRows=0** sur toute observation. Plan134us, commit1336us (P2 316us), LCD32513us, total34150us; partiels33973us/complets36237us non appariés. Codec local rejeté: aucune couverture supplémentaire attribuable, coût CPU élevé. Heap8 LCD min46884 largest29684 HWM1596, ALIVE min46884; quatre sessions IRQ0 3644162 frames, 100 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publication483ms; 108 BEGIN/COMPLETE avant Junction, 3 BEGIN actifs=0 sans COMPLETE explicite à Junction (ne pas présenter comme 111/111). 4 READY NULL, 5 REUSE, 3 sorties menu, UAC end mission DRAW PASS 72953us après cap, pas de preuve de rétention pendant cette transition. Pas de confirmation visuelle explicite ni rotation physique. P4: retirer codec P3, partager budget exact entre HUD haut/bas, exclure lignes lamp, réduire retries des lignes non représentables. Draft conservée.

---




---

<a id="record-01b2f2c7fa7ca3fc"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:172`, `ESP32/DOCUMENTATION.md:168`

## PERF-LCD-REGION P2 — CYD transport measurement PASS, visual acceptance pending (1 décembre 2026)

[PR #498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P2 preuve](MILESTONE_PERF_LCD_REGION_P2_PENDING_CYD.md). Candidat contextuel `f3f571c92a3ffffe504a88fa369c8ace2db7e105`; CI push 46670178924 / PR 46670195117 SUCCESS. 1024 échantillons (cap), 952 partiels/72 complets, 64 forcés, 148528640 B transmis/8757760 B économisés (5,568%), 2326 fenêtres, 6842 lignes omises, 7361 lignes représentables cumulées (7,188/20). Plan133us, commit316us, LCD32675us, total33300us; cohortes partielles33154us/completes35236us non appariées. Cache2244B/état2304B, 2 invalidations comptées avant cap; heap8 échantillonné46988/largest30708/HWM1516B, ALIVE min45872. Entrance puis Sector1 slot05, 59/59 tours non vides (11 vides), 152 SFX sans rejet/drop, IRQ0 18938206 frames sans underrun/recovery, max publication449ms, MAPFLASH HIT/NULL, sortie menu propre. Pas de confirmation visuelle explicite, rotation/fin mission non exercées, observations après cap non attribuables à la rétention. P3 expérimental: améliorer couverture exacte à budget quasi constant; aucune autorité hash, aucun changement gameplay/RES60/DMA. Draft conservée.

---




---

<a id="record-a0acafc5a8b76984"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:178`, `ESP32/DOCUMENTATION.md:174`

## PERF-LCD-REGION P1 — CYD + CI observation PASS (1 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P1](MILESTONE_PERF_LCD_REGION_P1_PENDING_CYD.md). Candidat contextuel `39b08dbb68ab53f8400bb1a8088997ed55097769`, CI push 46661782280 / PR 46661795283 SUCCESS. Sector1 slot05 -> menu, 732 full gameplay (547 all known), 112435200 B réels; hypothèse lignes 84014080 B (74,72%), bandes45696000 B (40,64%), bas stable apparent700/732. Moyenne scan736us max830us, LCD34520us, total35393us, état636B, heap8 min50132 largest34804 HWM1724B. 39/39 tours, 86/86 continuations, 42 SFX zéro drop/rejet, IRQ0 2715622 frames zéro underrun/recovery/gapOver90us, un gap publication523ms; NULL, MAPFLASH HIT, retour menu sans save. Automap/hub/dialog exercés, fin mission/rotation non exercées. Aucune économie réalisée ni identité physique prouvée par hash. P2 autorisé expérimentalement: uniquement bas HUD avec comparaison RGB565 exacte, fallback complet, invalider tous propriétaires incertains; aucune nouvelle autorité de suppression de rendu. PR reste Draft.

---




---

<a id="record-3e56186a69356cde"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:230`, `ESP32/DOCUMENTATION.md:226`

## PERF-LCD-DMA P3 FINAL — mesure CYD, lease DMA par image rejeté (1 décembre 2026)

PR [#494](https://github.com/Kharn27/DoomRPG-RE/pull/494), [P1](MILESTONE_PERF_LCD_DMA_P1_PENDING_CYD.md), [P2](MILESTONE_PERF_LCD_DMA_P2_PENDING_CYD.md), [P3 et verdict final](MILESTONE_PERF_LCD_DMA_P3_PENDING_CYD.md). Candidat P3 `2735b6dc490b01a1e409e0915cea4f8ed050d899`, CI push 46645130314 / PR 46645143858 SUCCESS. Classic CYD, TFT_eSPI 2.5.43, HSPI SPI2 demandé 55MHz mais registre 40MHz, plancher 30,72ms/153600B (pas de mesure oscilloscope). P1 raw-pair synchrone rejeté (+181,5us médiane gameplay). P2 DMA boot 540/540 lots, médiane Batch2 34,224ms vs legacy34,331ms, Pipeline1 35,440ms, heap transitoire3488B, -28B après handback. P3 Junction→Sector1→Entrance: 24/24 mesures, 12 demandes DMA, 1 DMA réel Junction 43,690ms (60/60 lots, audio réel 6022us, init2150us/release891us, heap58524→55068→58524, HWM2332B), 11 refus preflight Sector1 (HWM1484B sous garde1536). Legacy réel 23 mesures médiane36,961ms incluant une sans refill; 22 avec refill médiane36,9875ms. Toutes FNV framebuffer inchangées, 40MHz restitués, 23 blocs audio réels, zéro erreur/late/repaint/loss. Pas de preuve d'accélération ni DMA Sector1. 3 lifetimes IRQ0, 5714724 frames, 74 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publish474ms; six tâches, IPC0 HWM404B; ALIVE min47784/30708, 95/95 continuations, 48 RA2B SD=0, 3 REUSE, 3 READY NULL, 2 MENU-READY checkpoint inchangé, pas de reboot imprévu. Le coût et les contraintes mémoire/stack ne justifient pas le lease par image; pas de généralisation à toutes architectures DMA. Retrait intégral des prototypes P1–P3, restauration exacte du tree main `9f49f46378ffc0c9b4e347013c08c1a66bd3567e` (incluant END-MISSION-UI) hors cinq fichiers markdown. Aucun nouveau test hardware spécifique nécessaire pour la seule documentation; CI intégration finale à vérifier. Prochaine piste distincte proposée: réduire octets LCD par régions sous preuve d'ownership explicite (pas de hash comme autorité), audit observationnel avant toute suppression de pixels, indépendant RES60. Ne pas rouvrir les skips IA P5c sans nouveau témoin.

---




---

<a id="record-586018068454c033"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:496`

## ARCH-RC23 — renderTurn façade native : **1 GNU wrapper production restant, PASS CYD borné** (21 novembre 2026)

[PR #410](https://github.com/Kharn27/DoomRPG-RE/pull/410) et [rapport CYD](MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md). Depuis `main 6dc19d1c25f660cbacbd17046b196c2c9a2ff2b2`, `EspNativeGameplayFrame_renderTurn` devient une façade C explicite, avec feuille `renderTurnBase`; retrait du GNU `--wrap` cardinal : **2→1 production**, **5→4 bringup**. Oracle 20 mutants sur vrais corps C, 4 ELF audités. Code HEAD `6c81d2b04033be3be35950f25373f20a74f5bcf6`, CI push [SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899400332) et PR [SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899406314).

**CYD réel :** `platformio-device-monitor-261121-122913.log`, 3296 lignes / 428638 B, SHA256 `cd81e3d52d59e1bfdecd9824d1aabd6c14b263a707cbb78fe431975a23eea672`. 118 animations MOVE/TURN, 19 portes complètes dont fermetures différées, 14 pickups, 7 dialogues, 4 combats, 6 ripostes, 5 déplacements de monstre, EXIT → LOAD V11 → EXIT ; 2 HEADROOM_OK (margin8 17736/16476), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, 5 audits SFX sans perte et 5 fins musique sans underrun/recovery ; une occurrence `gapsOver90us=1`, aucun panic/WDT. `shapeData/mediaTexels=NULL`. Firmware exact non fingerprinté dans Serial ; validation bornée. **Après test : docs-only ; double CI finale à revérifier avant merge.** Dernier wrapper production : `Esp32PlatformVideo_present` (RC24).

---




---

<a id="record-751d12fd54845987"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:514`

## ARCH-RC21 — projection de sprite et visibilité BSP sans deux wrappers : **PASS CYD borné + double CI code SUCCESS** (21 novembre 2026)

[PR #405](https://github.com/Kharn27/DoomRPG-RE/pull/405), [milestone et preuve matérielle](MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md). Depuis `main=88c1e58d85001f6cbb26a7b7bee5fea43a37e7cf` (RC20 fusionnée) : retrait de `--wrap=EspMapRuntime_getMapSprite` / `--wrap=EspNativeBspVisibility_mapSpriteVisible` (**6→4 wrappers production, 9→7 bringup**). `EspMapRuntime_getMapSpriteBase` est une feuille source BSP immuable ; la façade publique compose crate, consumed, positions projetées, pain/death/corpses, tandis que `EspNativeBspVisibility_mapSpriteVisibleBase` reste pur et que sa façade publique n'active les monstres qu'après admission. Préviews sans activation, transactions `renderTurn` conservées. Anciens `__real_` remplacés dans ActionEngine, PlayerResources, CrateState et Pickup. Six vrais corps C/14 mutants adversariaux + inventaire quatre ELF et oracles historiques SDL. **Code testé `d7ff4ce874f5bd00407f97695f651d19215d37be` ; double CI SUCCESS : [push 44639511612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639511612) / [PR 44639515680](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639515680).**

**Vrai classic CYD** : `platformio-device-monitor-261121-100048.log` (**2 180 lignes, 287 798 octets, SHA256 `6be1918aee22418e1f101b84bca0707efe49fee88c9b8a9d56bf0973a3cf945d`**). Options/Back → NEW GAME/INTRO/Entrance → caisse, pickups, portes et dialogues → EXIT → LOAD V11 slot04 5604B (`V9-SPATIAL-STAGE exact=yes`) → activation BSP sprite 322, 3 combats dont décès + cadavre + drop, 2 ripostes → deuxième EXIT propre. **56 VIEWANIM END, 6 DOORANIM COMPLETE (3 HOLD/RELEASE), 3 DIALOG CLOSE, 33 MONSTERACTIVESEQ COMPLETE, 3 MONSTERCOMBAT COMMIT, 2 MONSTERRETAL COMMIT, 1 MONSTERDROP COMMIT, 2 RAM HEADROOM_OK** (marges heap8 17092/16276 octets), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY ; 5 audits AudioIntent sans overflow/gap/drop, 0 underrun/recovery et aucun panic/WDT. **Une mesure `gapsOver90us=1`**, sans underrun, explicitement conservée. `shapeData/mediaTexels=NULL`.

**PASS matériel borné :** aucun déplacement `MONSTERMOVE COMMIT` de Pinkie observé dans cette trace, donc ce chemin relève des tests host et non d'une preuve physique RC21 ; absence de SHA firmware/env dans Serial. **Après capture : docs-only, double CI finale à vérifier, fusion avec autorisation explicite de l'utilisateur.**

---




---

<a id="record-8449d4b731c981af"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1092`

## PR #309 — SDL-F9 : Render startup sans SDLVideo ni alias SDL, PASS matériel CYD (11 novembre 2026)

[PR #309](https://github.com/Kharn27/DoomRPG-RE/pull/309), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Code candidat **`761b52aa24483bdc137d3cf0ca34f80bb782ecdd`**, réintégré sur **`main=ed45aae1c0617af7b81cc2cb31da820edb2334cb`** après Root-J3 #307 ; le firmware ne diffuse pas son SHA, attribution au candidat flashé selon l'utilisateur. `render_startup_bridge.c` sans `SDL.h`/`SDL_Video.h` ni `sdlVideo.rendererW/H`, utilise la configuration native 160×120 et `malloc/free` au lieu des alias SDL identiques ; garde framebuffer partagé, taille 38400 B, pitch 320, 3280 palettes et refus fail-closed. Test source inverse FNV exact `bd5d5bed` et anciens oracles préservés. CI combinée [push #43058624052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058624052) / [PR #43058636937](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058636937) **SUCCESS**, trois firmwares/host/ELF. Normal **859313 B flash / 80736 B RAM statique** (−168/−32 vs F8), **pas** de gain runtime revendiqué.

**PASS matériel ciblé** `device-monitor-261111-174631.log` (**1684 lignes / 189980 B**), POWERON_RESET, ESP32-D0WD-V3 sans PSRAM, SD 240MiB / PAK 241, `PRERENDER READY`, `RENDERSTART READY`, menu OPTIONS/VIDEO/THEME/BRIGHTNESS/BACK, intro 50ms et `INTRODISP READY` (+34080 B), Entrance, gameplay et LOAD V11 slot04 **5604 B**. **6 dialogues OPEN/CLOSE**, **4 portes COMPLETE**, **11 miniatures START / 10 END observés** (dernière suivie du teardown), **2 ripostes Malwrath complètes avec 2 projectile CLEAR**. HUB→EXIT→LOAD→EXIT puis HELP/BACK ; **2× HEADROOM_OK** marges heap8 **28268/27456 B** (DMA **69228/68416 B**), **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, 13 invariants `shapeData=mediaTexels=NULL`, aucun panic/Guru/WDT/abort, **8 BOUNDARY-INLINE connus non fatals**. **Gel du code testé, commits post-test docs-only**. [Rapport détaillé](MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md). Suite : audit des dernières dépendances SDL encore compilées sur le vrai main après fusion, par frontière native bornée.

---




---

<a id="record-3bcdcb0a29b39212"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1100`

## PR #307 — Root-J3 : PRERENDER sans lecture du processus global, PASS CYD (11 novembre 2026)

[PR #307](https://github.com/Kharn27/DoomRPG-RE/pull/307), [audit #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). **Candidat sur CYD** `72f3e6024c5b9730078f182bdf2ea04374e7bb64` basé sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` après SDL-F7 #306 ; SHA firmware non imprimé dans le Serial. Le boot transmet `doomRpg` explicitement à `EspLegacyPrerenderStartup_start(root,layoutReady)` ; `esp_legacy_prerender_startup.c` ne lit plus `extern doomRpg` et relaie le token vers `EspNativeMenuStorage_startup` ; mêmes préconditions fail-closed et une seule tentative. Aucun malloc ou propriétaire world/Render/Canvas changé. Test code C de production **4096 cycles/2 roots** avec parité stricte des 3 blobs source ; garde Root-J2 composée en réversant d'abord la ligne Root-J3 du même fichier main.cpp. **CI combinée** [PR #43053365993](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053365993) / [push #43053356031](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053356031) **SUCCESS** pour 3 profils, garde SDL-F7, audits ELF. Normal : **859477 B flash / 80768 B RAM statique**.

**PASS matériel** `device-monitor-261111-170847.log` (**1623 lignes / 187469 B**), POWERON_RESET, ESP32-D0WD-V3 sans PSRAM, SD=240MiB/PAK=241, `PRERENDER READY` assets `j.bmp/p.bmp` (4156B), `RENDERSTART READY` FB partagé 38400B, OPTIONS/HELP/BACK et THEME **1→2 persisté** (d'où MENU_MAIN FNV `3721ecf7`), START→intro→Entrance natif, dialogues, portes, pickup et 2 ripostes Malwrath complètes, HUB→EXIT→LOAD V11 slot04 5604B→EXIT. **2× HEADROOM_OK** marges heap8 **28236/27424 B**, DMA **69196/68384 B** ; **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **17 frontières `shapeData=mediaTexels=NULL`**, aucun panic/Guru/WDT/abort ; 5 BOUNDARY-INLINE connus non fatals. **PASS ciblé, code et tests gelés : docs-only**. [Rapport détaillé](MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md). Suite : audit restant hors SDL sur vrai main après fusion, conserver processus identité 1B si nécessaire.

---




---

<a id="record-6a79ec6a0f626c19"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1116`

## PR #305 — Root-J2 : démarrage Render sans lecture du singleton global, PASS CYD (11 novembre 2026)

[PR #305](https://github.com/Kharn27/DoomRPG-RE/pull/305), [Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). **Candidat testé** `98ec2079254b9918c904767cff5b5772766ec23d` sur `main=ae6b78e5fc3773da0ae269f69a90e75a6baed0e2` (Root-J1 fusionnée). `render_startup_bridge.c` ne lit plus `extern doomRpg`, reçoit le root explicite depuis `main.cpp`, conserve preRenderReady/Render/Canvas/PAK/framebuffer/palettes fail-closed. **Singleton 1 B conservé**, pas d'allocation ajoutée. [CI #43046914423](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046914423) + [push #43046765948](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046765948) **SUCCESS**, 4096 cycles C réel/2 roots, 3 builds, ELF ; normal **859481 flash / 80768 RAM statique** (inchangé).

**PASS matériel** `device-monitor-261111-163023.log` (**1502 lignes / 174952 octets**) : un boot POWERON_RESET, SD=240 MiB/PAK=241, `RENDERSTART READY` palette 3280, FB 38400B partagé, Canvas=36 Render=108 Game=0 Total=641. OPTIONS→VIDEO/BACK, HELP 0→28/BACK, START→intro/Entrance, dialogues, portes, ramassages, 3 ripostes Malwrath. HUB→EXIT→LOAD V11 slot04 5604 B→EXIT ; **2× HEADROOM_OK** marges heap8 **28436/27624 B**, DMA **69396/68584 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, 13 invariants `shapeData=mediaTexels=NULL`, aucun panic/Guru/WDT/abort ; 1 `BOUNDARY-INLINE` connu non fatal. 9 `PICKUPMINI START` / 8 `END` visibles (dernier suivi de teardown); pas de code post-test, **docs-only**. SHA firmware non imprimé. [Rapport détaillé](MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md). Suite : audit indépendant des dernières dépendances DoomDesktop hors SDL et vérification du vrai main.

---




---

<a id="record-92cc1f860e93aaf6"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1170`

## PR #295 — Root-H : suppression de Render_t::doomRpg, PASS matériel CYD (11 novembre 2026)

[PR #295](https://github.com/Kharn27/DoomRPG-RE/pull/295) ; branche `agent/esp32-root-h-retire-render-backref` ; candidat code **`07b2e055894ecd6ecec4e831ba22f6325cca594c`**, parent exact `main=acdb4751963dc2cc68af457f776d895517b2fe0e` après SDL-F2 #296 fusionnée. Le `Render_t` natif n'a plus de `doomRpg` back-pointer (112→108 B attendu Xtensa), ni le constructeur de paramètre racine. Les chargements `sintable.bin` et `palettes.bin` utilisent directement `EspLegacyAssetSource_readAlloc` adossé au PAK ; compatibilité desktop/oracle conservée. Aucun changement framebuffer, gameplay, cadence ou SDL-F2.

**CI intégrée PASS** : [push #43011962445](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011962445), [PR #43011970302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011970302) — tests constructeur / startup / palettes (4096 cycles chacun), 360 sources auditées, 3 builds PlatformIO, 0 symbole SDL lié par ELF normal/bringup/trace. Build normal : **859817 B flash / 80768 B RAM statique** (contre 859921/80768 B SDL-F2 seul ; -104 B flash, BSS identique). Aucune mesure runtime A/B déduite.

**PASS matériel ciblé** `device-monitor-261111-122807.log` (**1668 lignes / 200775 octets** ; capture débutant dans OPTIONS, sans boot ni SHA firmware imprimé). OPTIONS/VIDEO luminosité 100→75→100 avec 2 sauvegardes SD ; HELP 0→63/112 puis retour MENU_MAIN FNV `1945fafa` ; START→intro→Entrance, `/intro.bsp` CRC `623f34e4`, PAK natif ; 8 dialogues OPEN/CLOSE, 4 `DOORANIM COMPLETE`, 13 `PLAYERRES COMMIT` et 13 miniatures START/END, ripostes Malwrath (3 COMMIT, projectile/drain/feedback), HUB/EXIT puis LOAD V11 slot04 (5604B)→EXIT. **2× HEADROOM_OK** marges heap8 **28232 / 27420 B**, DMA **69192 / 68380 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa** ; `shapeData=0x0 mediaTexels=0x0` à 13 frontières, aucun panic/Guru/WDT/abort. **13× BOUNDARY-INLINE** diagnostics connus non fatals. **Limite** : absence des logs boot/`Render_t`/initialisation palettes-sinus dans cette capture ; leur garde/ABI et l'accès PAK sont couverts par CI, le parcours utilisateur valide le fonctionnement après démarrage. [Rapport détaillé](MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md).

**Post-test : documentation seulement**, sans modification de code. Prochain audit racine : `DoomCanvas_t::doomRpg` encore actif et identité globale `DoomRPG_t` / `doomRpg` ; ne pas les retirer sans audit des lecteurs et test propre.

---




---

<a id="record-916cf95dcf995453"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1338`

## PR #272 — Retrait des deux tableaux de couleur Render desktop : PASS CYD normal (9 novembre 2026)

**SHA firmware matériellement validé : `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`**, [PR #272](https://github.com/Kharn27/DoomRPG-RE/pull/272), base `main=c9dc7a289bd932492f9cfcf1d54241168c7e0849`. `Render_t` **120→112 B** (`Render=112 Game=0 Canvas=44 Total=916`), tableaux legacy `floorColor`/`ceilingColor` **2×320 B supprimés** au setup native ; seul `columnScale` reste : `arrays=640B`. Desktop/oracle conservés, source SDL-A et menu HELP intacts. CI [push #42537287617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537287617) et [PR #42537291171](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537291171) **SUCCESS** : trois compilations normal/bringup/trace et tests hôte/ABI/ELF.

**Log CYD vrai `device-monitor-261109-010129.log` (1 408 lignes)** : NEW GAME + Entrance + intro, collisions/animations/pickups/porte275/dialogues 8/26→19, premier EXIT ; LOAD V11 slot04, porte113, Malwrath (3 ripostes triples 204, impact184, mort/drop), exploration, second EXIT. **Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`**, `largest8=86004` en jeu, `shapeData=mediaTexels=NULL`, aucune erreur/panic/WDT. Marge 8-bit 52 036 puis 51 224 o. **PASS ciblé** ; pas de revendication de FPS, pixel-perfect ou delta heap A/B. Code figé au SHA testé, seul commit de documentation après ce PASS ; utilisateur autorise fusion si conforme. [Rapport #272](MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md).

---




---

<a id="record-9798a4f8d39037c3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1354`

## PR #268-C — Retrait du miroir clipRect Render_t : PASS CYD, fusion autorisée (9 novembre 2026)

**Code C validé sur le vrai CYD : `22cdb04a7a8eca1b756ebb580ca2a175e395d55a`**, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`. `Render_t` ESP32 **136→120 B** (`Render=120 Game=0 Canvas=44 Total=924`) ; `clipRect` supprimé des trois profils native et conservé desktop/oracle, contrôle startup remplacé par vérification des **dimensions réelles du renderer** et framebuffer partagé, sans allocation ni modification des chemins raster. CI [push #42532684123](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532684123) et [PR #42532686674](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532686674) : **SUCCESS, 102/102** chacune, trois firmwares et tests fail-closed.

**Log `device-monitor-261109-000624.log` (1 449 lignes, 175 244 B)** : NEW GAME Entrance, animations tours/mouvements, dialogues 8/26→19, caisse, loot, porte275 4 frames et sortie ; LOAD V11 slot04 Entrance, porte113, Malwrath **4 attaques à triple projectile204**, impacts184, mort/drop, secret event15, deuxième sortie. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData/mediaTexels=NULL`, zéro erreur/panic/WDT. **PASS ciblé**, pas de mesure nette de heap/parité pixels. [Rapport C](MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md). Le code C reste figé au SHA flashé ; commit post-test docs-only. **Utilisateur autorise explicitement la fusion de PR #268 si PASS**, puis une nouvelle branche depuis le `main` fusionné pour continuer le désengagement desktop.

---




---

<a id="record-1f8c59274b7e9cb1"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1362`

## PR #268-B — Render_t::halfScreenHeight retiré : PASS matériel CYD, suite sur la même branche (8 novembre 2026)

**SHA du firmware et des tests hardware : `7aa475e9a9206e43efa235194409043eb20e76f0`**, sur [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`, base `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. Le midpoint `halfScreenHeight` a quitté `Render_t` en normal/bringup/trace : les rendus mur, sprite et plans calculent désormais exactement `screenHeight/2` après la normalisation de hauteur paire. Desktop/oracle inchangés. **Taille mesurée : 140→136 B** (`Render=136 Game=0 Canvas=44 Total=940`). CI [push #42528141591](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528141591) et [PR #42528150108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528150108) **SUCCESS 101/101** chacune, trois firmwares et corpus hôte.

**Log matériel `device-monitor-261108-234151.log` (1328 lignes, 157400 B)** : NEW GAME Entrance, déplacement/tours avec interpolation, portes275/113 sur quatre frames et fermeture différée, dialogue26→19, pickups, EXIT ; Options → Video → Theme `CLASSIC→PHOSPHORE` enregistré en config v3 et retour menu ; LOAD V11 slot04 Entrance, trois attaques Malwrath chacune triple projectile204, impacts sprite184, combat et mort sprite322 avec drop, secret event15 deux portes, second EXIT. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, `largest8=86004`, `shapeData=mediaTexels=NULL`, zéro panic/WDT/échec renderer.** PASS matériel ciblé de B : pas de preuve de gain heap net, parité pixel-perfect, comparaison de fluidité A/B ou endurance. [Rapport B](MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md). Code B figé au SHA réellement flashé ; commit post-test docs-only ; continuer sur la **même branche** à la demande utilisateur, sans merge.

---




---

<a id="record-5f75b2caaaf6411f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1370`

## PR #268-A — Render_t::skipCull retiré : PASS CYD, suite autorisée sur la même branche (8 novembre 2026)

**Code et tests validés sur le vrai CYD : `b985b94b4f0a8311c86469f13173e4008e059af9`**, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`, base `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. `Render_t` **144→140 B** : `skipCull` desktop developer menu retiré des trois firmwares ESP32, culling natif normal explicitement constant dans les deux appels BSP, desktop/oracle intacts. CI [push #42523265828](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523265828) et [PR #42523269645](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523269645) **SUCCESS 100/100 chacun**, 3 firmwares + différentiel géométrique.

**Test `device-monitor-261108-224813.log` (1 373 lignes)** : NEW GAME Entrance, pickup/caisses, dialogue8/26→19, porte275, EXIT ; LOAD V11 slot04 Entrance, porte113, Malwrath 3 triples salves projectile204/impacts184 puis mort, secret event15, HUB, deuxième EXIT. **2× `HEADROOM_OK`**, `largest8=86004`, **2× `RESIDENTRESET empty=1`**, **2× `SYSEXIT MENU-READY`**, `shapeData/mediaTexels=NULL`, zéro panic/WDT. **PASS ciblé A**, pas de gain heap net démontré. Retour utilisateur « si c'est ok on continue sur cette branche » : autorisation de poursuivre **sur cette même branche** avec un **nouveau jalon B distinct**, après commit docs-only A ; **aucune autorisation de merge**. [Rapport A](MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md). Code A figé au SHA testé.

---




---

<a id="record-563a3cc9f18e7b8f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1378`

## PR #266-C — Render_t diagnostic numLines retiré : PASS CYD, merge autorisé (8 novembre 2026)

**Code C testé `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a`** sur [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266). `Render_t` ESP32 **148→144 octets** (`Render=144 Game=0 Canvas=44 Total=948`), `numLines` retiré du shell natif ; l'identifiant exact de ligne BSP pour les cinq erreurs murales/span réside uniquement dans `FirstFrameWork.diagnosticLineIndex` transitoire. Desktop/oracle inchangés. CI [push #42441414866](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441414866) et [PR #42441419274](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441419274) **SUCCESS 99/99** chacun, harnais fail-closed ligne161, trois firmwares.

**Test matériel `device-monitor-261108-210342.log` (1279 lignes)**, retour « Ca marche niquel » et **fusion explicitement demandée** : NEW GAME Entrance, portes/caisses/dialogues/loot, EXIT propre, LOAD V11 slot04 Entrance, Malwrath deux triples salves et impacts, mort et XP, secret deux portes, deuxième EXIT propre ; 2× `HEADROOM_OK`, `largest8=86004`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, `shapeData=mediaTexels=NULL`, zéro panic/WDT/échec renderer. **PASS ciblé, gain de taille de structure seulement**. [Rapport détaillé](MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md). Code C figé ; documentation post-test strictement docs-only ; intégrer `main` #265 et vérifier la CI avant fusion effective.

---




---

<a id="record-e6e341f7625f394d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1386`

## PR #266-B — Retrait des compteurs BSP Render_t : PASS matériel (8 novembre 2026)

**Code B validé : `9899d2af07429dd00923cc73a3cf6ce604a29002`**, même [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266), `Render_t 156→148 B` mesurés sur classic CYD, deux compteurs de parcours hérités `lineCount/nodeCount` retirés du shell normal/bringup/trace mais conservés desktop/oracle. Le diagnostic de nœuds passe en `FirstFrameWork.nodesTraversed` temporaire, visibilité `state->nodes` maintenue et inventaires map inchangés. CI [push #42440393287](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440393287) / [PR #42440396940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440396940) : SUCCESS, 99 étapes, trois firmwares.

**Log matériel `device-monitor-261108-040005.log`** (1568 lignes, 187372 B) : NEW GAME Entrance, dialogues et fermeture porte275, caisses et effets, LOAD V11 slot04 Entrance, Malwrath triple projectile204 puis dégâts/impact/gibs/drop, LOAD V11 slot02 Sector 1 en session HUB, 3 `RESIDENTRESET empty=1`, 2 `SYSEXIT MENU-READY`, 3 `HEADROOM_OK` et `largest8=86004`. `shapeData=0x0 mediaTexels=0x0`, aucun panic/WDT/échec renderer relevé. **PASS ciblé B** ; pas de preuve d'un gain net heap, de parité pixels ou d'endurance. Rapport [`MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md`](MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md). **Après B : docs-only puis nouveau jalon C autorisé sur cette branche ; PR Draft, pas de merge.**

---




---

<a id="record-eceee73b9edec37e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1394`

## PR #266 — Render fractional half-width délogé de Render_t : PASS matériel CYD (8 novembre 2026)

**Code figé validé : `03bd64d70fa20104c80eed29cdecdbeb98361bea`** sur [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266), base `main=bb3c03fde1bcafd83656f40893de142c094e3416`. `Render_t` ESP32 **160→156 B** ; le champ fractionnaire de demi-largeur est désormais purement calculé par `EspNativeRenderGeometry_fracHalfScreenWidth` dans les 12 lecteurs BSP/première frame/sprites ; desktop et oracle conservent leur ABI. CI [push #42438971302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438971302) + [PR #42438975212](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438975212) : SUCCESS, 99 étapes chacune et les trois firmwares compilés.

**Matériel :** `device-monitor-261108-033922.log` (1213 lignes) et retour testeur « niquel ! ». Boot `Render=156 Game=0 Canvas=44`, framebuffer 160×120×RGB565, `shapeData=0x0` / `mediaTexels=0x0`, NEW GAME et LOAD V11 slot04, HUD, caisses, portes 275/113 avec fermetures différées, dialogue opcode 8 puis 19, automap, HUB, grille d'armes, combat réel Malwrath avec trois salves projectile204 et impact 184, deux EXIT propres `RESIDENTRESET empty=1` / `SYSEXIT MENU-READY`. `heap8=109960` au LOAD, `largest8=86004`, deux `HEADROOM_OK`, aucun panic/WDT relevé. **Ne pas inférer de gain heap net de 4 B, de parité pixel-perfect ni d'endurance**. Rapport : [`MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md`](MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md). **Après PASS : docs-only ; pas de merge automatique.**

---




---

<a id="record-dd427d1a37533474"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1402`

## PR #260 — Render natif 184→160 octets + HUB/impact ownership : PASS matériel, merge autorisé (8 novembre 2026)

**Accord explicite utilisateur :** « Impeccable tu vas pouvoir merger ces belles modifs », après reflash du firmware `esp32-cyd` contenant le code `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`. La capture Serial jointe au retour montre Malwrath, deux ouvertures de grille d'armes, deux fermetures `exact=yes exactHud=yes exactBottom=yes`, aucune peinture `PLAYERIMPACT` pendant `HUBWGRID FRAME → HUB FRAME`, expiration `PLAYERPAINFX` après reprise du monde, `heap8=109740 largest8=86004`, `HEADROOM_OK`, `shapeData=0x0` et `mediaTexels=0x0`, sortie `RESIDENTRESET empty=1` puis `SYSEXIT MENU-READY`. Validation visuelle déclarée ; aucun panic/WDT montré dans l'extrait, sans présumer un test de longévité complet. **Référence précise :** [`MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md`](MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md).

**Portée :** `Render_t` natif-only 184→160 B, oracle desktop intact ; collisions entre feedback asynchrone et propriétaire HUB éliminées dans les cinq services de rendu différé ; `EspNativeGameplayActionEngine_present` passe directement au TFT pour le HUB afin de ne jamais dessiner la griffure/impact sur la grille. Aucun nouveau framebuffer, gros buffer, ZIP runtime, mutation joueur ni RNG. [CI push #42436230988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436230988) et [PR #42436234682](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436234682) **SUCCESS** (98 étapes chacune). Branche synchronisée avec le dernier `main` (#262) avant ce commit de preuve docs-only, puis fusion explicitement demandée.

---




---

<a id="record-f162b66641a06b2d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1441`

## PR #260-B — retrait de deux compteurs raster : PASS matériel ciblé CYD (8 novembre 2026)

Code testé `b323fee6213f7195370a66bd68ebbd591df0e593` sur [PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260), CI [#42430844225](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42430844225) **SUCCESS** (hôte et firmwares normal/bringup/trace, 97 étapes). `Render_t::lineRasterCount/nodeRasterCount` retirés de l'ESP32 et des 3 snapshots de rendu, conservés desktop/oracle : **176 → 168 octets**, `[RENDERCORE] SETUP ...160x80@0,20` inchangé. Log `device-monitor-261108-014743.log` (1765 lignes) : START→Entrance première frame **`71ca7465`**, portes, dialogues, loot, HUB/EXIT ; LOAD V11 slot04 → Entrance, trois ripostes Malwrath avec `FIRST-PRESENT/EXPIRE` et trois attaques du joueur jusqu'à mort du monstre, deux `HUB CLOSE exactHud=yes exactBottom=yes`, deux `RESIDENTRESET empty=1`, deux retours menu `6221bb63`. `shapeData=mediaTexels=NULL`, PSRAM=0, heap8 gameplay ~109736–109780 B, largest8=86004, deux `HEADROOM_OK` ; aucun panic/WDT/FAILED observé. **PASS fonctionnel ciblé**, pas preuve pixel-perfect ni A/B mémoire. [Rapport #260-B](MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md). L'utilisateur demande de poursuivre sur **la même branche**, avec jalon et validation suivants indépendants ; pas de merge agent.

---




---

<a id="record-2f9f1bf6458f9b57"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1447`

## PR #260 — retrait des coordonnées de viewport desktop : PASS fonctionnel CYD ciblé (8 novembre 2026)

[PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260), branche `agent/esp32-render-retire-desktop-screen-origin` depuis `main=ab27bb23d3881bf95e354bef03df55089350f0f7`. Code testé dans le contexte PR : **`995ff6aead71dbf9fd441494e37fbe1c9c591675`** ; CI complète [#42429005622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429005622) **SUCCESS** (tests hôtes et trois firmwares). Sur ESP32, `Render_t::screenX/Y` sont retirés, desktop/oracle préservés, origine framebuffer confiée à `SDL_Rect` (setup) et `DOOMRPG_VIEWPORT_X/Y` (rendu). **Render_t 184 → 176 octets**, `[RENDERCORE] SETUP ... view=160x80@0,20`, test setup FNV `14bba767`.

Log matériel `device-monitor-261108-012736.log` (1 447 lignes) : START neuf → intro/Entrance, déplacements/portes/dialogues/HUB/EXIT ; LOAD V11 slot04 → Entrance, Malwrath projectiles/retaliations/impacts/combat jusqu'au décès du monstre, second EXIT. Deux `ENGINESESSION READY`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`; première frame `71ca7465` (égale témoin PR #255), menu `13074b1a`. `PSRAM=0`, `shapeData/mediaTexels=0x0` aux frontières, heap8 de jeu ~109 732–109 776 B, largest8 86 004 B, deux `HEADROOM_OK`, pas de panic/WDT/FAILED constatés. **PASS fonctionnel matériel ciblé, pas preuve pixel-perfect ou comparaison A/B** ; le log ne contient pas de SHA firmware autonome. Après l'essai, **commits docs-only**, aucune mutation code et aucun merge automatique. Rapport : [MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md](MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md).

---




---

<a id="record-e0105755f2a58deb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1553`

## PR #246C — résidus desktop raster hors Render_t natif (candidat CI, 2 novembre 2026)

**On reste sur la même PR #246** / branche \`agent/esp32-render-retire-legacy-map-header\`, base main \`3142432f5b6870c5a8579a5cd293f82e39f0fa8f\` ; A et B ont déjà **PASS matériel** sur classic CYD normal. **B gelé** au code et aux tests du HEAD \`a4dd92552eee3121ab6c8d4277fc89e581fa3dfb\`, fermeture PASS docs-only \`c988ff2e0d4d90330a8435d0c7a9f11597ed644e\`.

**C logiciel candidat** : code \`272b6c0bb2f764b0938395250dbe865a94f7d730\`, corrections **tests/layout uniquement** \`09631ff87a2a07a28808c9194292e7550c295bf0\` et \`7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b\`. Retire des profils ESP32 normaux/bringup/trace quatre champs desktop \`Render_t::{floorTex,ceilingTex,damageBlend,animFrameTime}\`, conservés dans \`src/Render.c\` et le layout desktop ; le constructeur natif ne remet plus à zéro trois valeurs inutiles. Lecture BSP native, planes, animations, feedback, palette, renderer sprite CROSS, gameplay, RNG, UI, PAK, save, framebuffer, timing et caches **inchangés**. Les membres \`spanMode\`, \`numLines\`, \`skipCull\`, statistiques, clipping, caméra et \`sinTable\` restent vivants. \`_Static_assert(sizeof(Render_t)==1228U)\` (−12 B vs B) **compilé, pas encore mesuré sur hardware** ; CORE used attendu **2196 B**, mémoire réelle non prédite.

CI C [push #41540422502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540422502) **SUCCESS 78/78** (hôtes + esp32-cyd/bringup/trace), CI PR/finale après documentation à contrôler. **La PR #246 reste Draft jusqu'au PASS C matériel**, aucune deuxième branche ni fusion. Contrat et tests : [MILESTONE_POST245_RENDER_RASTER_RESIDUE.md](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md).

---




---

<a id="record-db93db95e2f2d750"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1585`, `ESP32/DOCUMENTATION.md:1453`

## Post-#245 — retrait de la copie desktop d'en-tête BSP dans Render_t (candidat, 2 novembre 2026)

Merge #245 vérifié : **main exact `3142432f5b6870c5a8579a5cd293f82e39f0fa8f`** ; nouvelle et unique branche `agent/esp32-render-retire-legacy-map-header` ; code candidat `23f57b9758c47990abc1b5df4347ccc6ba0d7daa`. `Render_t::{mapName[16],mapNameID,loadMapID,introColor,mapSpawnIndex,mapSpawnDir,mapCameraSpawnIndex}` devient desktop/bringup-only. Le reader BSP, la session native et les données de spawn possèdent déjà ces métadonnées ; **aucun changement BSP runtime, gameplay, sprite/CROSS, preview, présentation, RNG, save ou PAK**. `EspNativeEngineRoot_initRender` ne peut plus écrire le slot `mapCameraSpawnIndex` retiré. Garde C ABI et tests hôte renouvelés. **Attendu, non encore mesuré sur CYD : Render_t 1296→1256 B (−40 B) et CORE used 2264→2224 B** ; baseline #245B normal menu/START prime/LOAD prime/EXIT `153196/112916/112104/158040` heap8, largest8 jeu/menu `86004/110580`. Source de vérité `ESP32/MILESTONE_POST245_RENDER_MAP_HEADER.md`. CI + test utilisateur firmware normal `esp32-cyd` requis avant PASS ; une PR Draft, merge exclusivement utilisateur.

---




---

<a id="record-524b289d492cc796"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1591`

## PR #245B — PASS matériel classic CYD du retrait de trois champs Render (2 novembre 2026)

**Même** `agent/esp32-render-world-pointers-post244` / **même PR #245** après le PASS A, code B testé `4f81d31665e671283181147a34c00ff13b2602a2` ; CI code [push #41371923424](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371923424) et [PR #41371928441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371928441) **SUCCESS 78/78 chacune**. Les champs desktop `Render_t::viewSprites`, `numSprites` et `numTileEvents` restent uniquement desktop/bringup ; tous les compteurs raster natifs, les caches, #244A/B et la logique gameplay sont conservés. **Log normal CYD `device-monitor-261102-022338.log` (1519 lignes)** ; retour utilisateur **« Nervosité inchangée pour moi pour l'instant »**.

Boot **Render=1296**, **CORE used=2264** (**−12 B** vs #245A ; **−36 B** depuis #244B), PSRAM 0, `shapeData/mediaTexels=NULL`. Heap8 A→B **menu 153184→153196, START prime 112904→112916, LOAD prime 112092→112104, EXIT 158028→158040** (+12 B partout), largest8 gameplay/menu **86004/110580** stable, **2 HEADROOM_OK**. PAK241, BSP Arena `14095/c3882516`, première frame `71ca7465`.

START Entrance : caisses127/56, **7 pickups**, flash pulsé, dialogues88/89/79/**60** avec `DIALOGCHAIN` show et mutation topologique, portes et CROSS, HUB/EXIT. LOAD slot04 V11 : monstres/topologie/positions/activation exactement restaurés `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 HP11→7→3→0, **3 ripostes triples projectile204 complètement drainées avant commit**, drop/Flak Jacket/secret+5XP et EXIT. **103** traces CROSS `copies=4 accounting=1`. **2 RESIDENTRESET released=18008 empty=1**, **2 menus `0f2c9fc3`**, `saveWrite=no`, aucun panic/WDT observé. Les 3 diagnostics `BOUNDARY-INLINE` et offset x de projectile préexistent ; automap-open, audio et endurance non validés.

Timings B : scan sprites médian **3016,5 µs** (16), MOVE médian **85979,5 µs** (30), combat moyen **94997,8 µs** (6) ; sessions non comparables strictement avec A. **PASS hardware ciblé code B**, source gelée au SHA ci-dessus ; commits après ce test **docs-only** + CI puis PR #245 review-ready, **merge utilisateur uniquement**. Rapport : `ESP32/MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md`.

---




---

<a id="record-26302aaa97f38aa5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1603`

## PR #245 — PASS matériel du retrait des six pointeurs Render desktop (2 novembre 2026)

Branche `agent/esp32-render-world-pointers-post244` depuis **main fusionné #244** SHA `2ec2353ddcbc83203a3012d854d25a7c2b6f539f`, code testé `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`, **78/78 SUCCESS** sur les CI [push #41367931341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367931341) et [PR #41367989410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367989410). Les six pointeurs `Render_t::{nodes,lines,mapSprites,tileEvents,mapByteCode,mapStringsIDs}` sont desktop/bringup-only ; #244A admission BSP et #244B optimisation CROSS restent inchangées. Fermeture de #243 sans merge maintenue ; #245 est le seul jalon actif.

**Vrai CYD normal** : `device-monitor-261102-014011.log` (1457 lignes), utilisateur : **« Le jeu est toujours impeccable pour moi :) »**. Boot `Render=1308` (−24 B), `CORE used=2276` (−24 B), 0 PSRAM, `shapeData/mediaTexels=NULL`. Heap8 menu initial/START prime/LOAD prime/EXIT **153184/112904/112092/158028** (gain mesuré +24 B à chaque frontière vs #244B), largest8 `86004/110580`, `HEADROOM_OK` 2 fois. PAK 241, arène `14095/c3882516`, première frame `71ca7465`.

START Entrance : caisses, 7 pickups, flash blanc pulsé, dialogues88/89/79 avec reprise opcode19, porte275/fermeture différée, CROSS/HUB/EXIT. LOAD slot04 V11 : restauration exacte monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 HP11→7→3→0, **trois ripostes de trois projectiles204** entièrement drainées avant dégâts, drop/Flak Jacket/secret +5XP, EXIT. **101 témoins CROSS** `copies=4 accounting=1`. **Deux** `RESIDENTRESET released=18008 empty=1`, **deux** menus `0f2c9fc3`, `saveWrite=no` ; pas de panic/WDT, unsupported positif ou régression UX rapportée. Scan sprite médian `3066,5 µs`, MOVE médian `88145 µs`, combat moyen `95854,5 µs` (sessions différentes de #244B, **pas** d'A/B causal). `NATIVEFRAME BOUNDARY-INLINE` (3) et offset x projectile `0x40000000` restent préexistants/non résolus. Pas de preuve audio, toutes cartes, SAVE neuf, endurance, pixel parity exhaustive ou ouverture automap/event60 dans ce log.

**PASS ciblé hardware fonctionnel+mémoire+ressenti, code gelé `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`. Fermeture post-test documentation seule, CI post-doc puis review-ready ; merge utilisateur uniquement.** Voir [rapport #245](MILESTONE_POST244_RENDER_WORLD_POINTERS.md).

---




---

<a id="record-7c0c0e581d09b409"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1625`

## PR #244 — PASS matériel classic CYD : accélération admission sprites BSP (1er novembre 2026)

Sur `agent/esp32-sprite-bsp-early-admission` depuis le vrai `main=fe3bf6cf005d0f87d534b51daf938c3473b6cdb6` (après #241), code testé `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`, CI code [#41246087961](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246087961) **SUCCESS 77/77** (tests hôte, parité C réelle normal/trace, normal/bringup/trace), CI docs [#41246281612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246281612) **SUCCESS**. Log réel `device-monitor-261101-101936.log` (1303 lignes), utilisateur : « Franchement ca marche plutot as mal » — retour positif de fluidité, sans affirmation de perfection.

**Technique :** `buildOrder()` saute le décodage immutable `EspMapRuntime_getMapSprite` et le détail `EspMapSpriteTopology_getEntity` pour les sprites cachés ou rejetés par BSP ; garde identiques recherche de feuille, activation/side effects du mode normal, preview read-only, tri, FNV, fail-closed, pixels/PAK et nombre d'images d'animation. `DOOMRPG_ESP32_TRACE_SPRITE` conserve le parcours historique. Aucun nouveau buffer/alloc résident. 344 sprites source, 11 hidden, 333 feuilles interrogées, seulement 7–25 candidats visibles. Les **16 `SPRITEORDER.scanUs`** donnent médiane `3 082 µs` vs médiane #243 `~21 600 µs` (**−85,7 % du scan**), première frame froide `16 670 µs`, suivantes `2 834–3 644 µs`. Pas de revendication « FPS ×7 » ; `recordUs` n'a plus le même périmètre.

**Timings observés vs log #243 (campagnes différentes, comparaison indicative) :** 25 frames MOVE median `87 721 µs` vs `104 651 µs` ; 8 rotations complètes moyenne `176 335 µs` vs `~219 000 µs` ; 8 redraws pickups median `89 152 µs` vs `108 607 µs` ; 6 frames combat moyenne `96 150 µs` vs `119 980 µs`. Ce sont des durées de présentation et non un protocole A/B doigt→pixel contrôlé.

**Parcours :** START intro/Entrance première frame `71ca7465`, caisse, pickups blancs pulsés, portes, dialogues 88/89/79, automap, HUB EXIT ; LOAD slot04 V11, état arène `c3882516`, restore monstres `beaeaccc`, topology `50e16fe3`, positions `e2a9d90a`, activation `df419482`, porte113, Malwrath322 HP 11→7→3→0, **deux ripostes triples projectile204** terminées avant COMMIT, drop, pickup, secret +5XP, EXIT. Deux `RESIDENTRESET released=18008 empty=1` et deux `SYSEXIT MENU-READY frame=0f2c9fc3` ; pas de panic/WDT/UNSUPPORTED. Boot `Render=1332 Game=0 Canvas=44 Total=2136`, `CORE used=2300`, PSRAM=0, `shapeData/mediaTexels=NULL`. Heap8 menu `153160`, START prime `112880`, LOAD prime `112068`, EXIT `158004`, largest8 jeu/menu `86004/110580`, `HEADROOM_OK` deux fois. Les témoins inline et abscisses projectile décalées préexistants ne sont pas revendiqués corrigés.

**Statut : PASS matériel ciblé, code gelé, clôture docs-only, PR #244 merge-ready sous validation de l'utilisateur.** Aucune fusion automatique. La PR #243 reste indépendante et non mergée (Render=1308, tests de disposition mémoire PASS mais réserve UX) ; ne pas attribuer à #244 les 24 B de retrait Render de #243. Détails `ESP32/MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md`. Audio, toutes cartes/armes/monstres, endurance et parité pixel exhaustive non validés.

---

# Doom RPG ESP32 — état actuel du port




---

<a id="record-177a420a1c3b7a33"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1687`

## PR #238 — jalon B, retrait des cinq champs opaques Render desktop, PASS CYD (29 octobre 2026)

**Code B testé sur le CYD avec firmware normal `esp32-cyd` selon la campagne utilisateur : `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`**, sur la **même PR #238 / branche** `agent/esp32-render-retire-desktop-frame-timers` ; base `main=0883682baa32ae218a6369c2e43b5689060d10dc`. Code du jalon A, déjà validé sur matériel et conservé historiquement : `5fc43a920dcd9c9f7124d9f199d70bc980efb03d` ; documentation A : `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`. CI code B : [push #40791105911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791105911), [PR #40791111176](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791111176), **SUCCESS 75/75 étapes chacune**, tests hôte et firmwares normal / bringup / trace. Aucun SHA embarqué ni nouvelle mesure PSRAM dans le fichier Serial (capture commence après les premières lignes boot).

**Frontière code B** : `src/Render.h` rend desktop-only cinq membres `unk0`, `viewZOld`, `unk1`, `unk2`, `unk3` ; `Render_t` CYD **1376→1364 B (−12 B)**, assertion `sizeof(Render_t)==1364U` dans `ESP32/src/render_startup_bridge.c` et garde hôte `native_render_raster_abi_retirement_host.py`. L'ABI desktop, `EspPlayerView.viewZOld` (snapshot sauvegarde indépendant), `animFrameTime`, `skipCull`, raster/compteurs live, cache leaf BSP immutable 2048 B et données PAK restent inchangés. Un faux positif hôte sur `viewZOld` de PlayerView a été **corrigé par restriction du garde aux récepteurs Render**, pas en supprimant l'état player/spawn.

**PASS matériel observé dans un seul fichier Serial (`device-monitor-261029-185143.log`, 1398 lignes)** : `[RENDERCORE] INIT ... bytes=1364`, `[CORE] Render used=1380`, `[CORE] READY used=2332` (vs A 1392 et 2344). Le log commence à `[SDL]`, **donc pas de ligne imprimée `Engine structs: ... Total=2168`** ; ce Total est attendu par calcul/build, non confirmé par le Serial capturé. LOAD slot04 V11/5604B, `/intro.bsp` CRC `623f34e4`, arène 14095B FNV `c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, restauration spatiale `exact=yes`, `MAPFLASH REUSE HIT rebuild=no`. NEXT_WEAPON, porte113 quatre frames, sprite324 draws4→2→0, Malwrath322 hp11→7→3→0, deux ripostes x3 projectile204 `CLEAR` avant `MONSTERRETAL COMMIT`, drop Health Vial live + pickup, Flak Jacket, secret +5XP. Premier EXIT : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `saveWrite=no`. Puis START : intro `ade0195d`, FIRST_FRAME Entrance `71ca7465`, crate127→Armor Shard, dialogues88/89 opcode8 et79 opcode26 avec reprise opcode19, event84 annulé par MENU sans reprise, fermeture différée porte275, autres pickups, HUB EXIT : **deuxième `RESIDENTRESET released=18008 empty=1`** et même menu `0f2c9fc3`. `shapeData/mediaTexels=0x0` aux frontières, sans dépendance ZIP runtime.

**RAM observée vs jalon A :** `Render_t 1376→1364` (−12), `CORE used 2344→2332` (−12), mais heap8 LOAD `112020→112028` (+8B libres), menu post-EXIT `157956→157972` (+16B), START cache `112832→112848` (+16B) et START avec journal de dialogue `110876→110884` (+8B). Largest8 stable `86004` gameplay et `110580` menu ; deux réserves `HEADROOM_OK`. Ne pas identifier naïvement −12 B du shell à +12 B heap libre : tailles effectives d'allocations / alignement diffèrent selon frontière.

**Performances comparables LOAD slot04 avec probes actifs (A→B) :** LARGE-WARM `spriteUs 37775→33910 µs` (−3865), total `84756→81621 µs` (−3135), premier MOVE après NEXT_WEAPON `117796→115111 µs` (−2685). Le scan de sprite par frame warm `recordUs 15947→12255 µs` est inférieur ici, sans prouver une causalité due au retrait de champs (bruit, compilation, cache et chemins variables). Première MOVE START `99869→96049 µs`, scènes différentes après initialisation RNG. Comparer sondes activées à sondes activées, pas aux retests silencieux.

**Limites** : aucun SAVE neuf, fingerprint SHA, test toutes cartes, parité pixel stricte, endurance longue ou évaluation du ressenti écran n'est établi. `NATIVEFRAME BOUNDARY-INLINE` (5 traces) et abscisses x projectile `+0x40000000` persistent, préexistants et non corrigés ; `HUB CLOSE exactHud=NO` n'a pas été retesté ici (HUB utilisé pour EXIT). Aucune assertion/panic/WDT observée dans le fichier. **B PASS ciblé ; code gelé `fd39dee47205b5cd50fe6be7d0353f92773eb0fc` ; clôture docs-only**, vérifier diff post-test et CI post-doc puis Ready-for-review ; merge uniquement par l'utilisateur. Détails : `ESP32/MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md`.

---




---

<a id="record-190bed40223d378f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1703`

## PR #238 — retrait des trois horodatages de phases raster desktop, PASS classic CYD (28 octobre 2026)

**Code testé sur le vrai CYD normal `esp32-cyd` : `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`**, [PR #238](https://github.com/Kharn27/DoomRPG-RE/pull/238), branche `agent/esp32-render-retire-desktop-frame-timers`, base exacte après merge #237 `main=0883682baa32ae218a6369c2e43b5689060d10dc`. CI du code : [push #40777521640](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777521640) et [PR #40777530334](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777530334), **SUCCESS, 75 étapes chacune** (tests hôte, `esp32-cyd`, bringup et trace). Attribution du SHA par campagne de flash utilisateur, non par empreinte du firmware dans le Serial.

**Frontière :** trois horodatages exclusivement écrits dans `Render_render()` desktop (`currentFrameTime`, `horizonFrameTime`, `frameTime`) deviennent desktop-only dans `src/Render.h`. `animFrameTime`, géométrie, compteurs raster effectivement utilisés par les propriétaires natifs, cache BSP immutable 2048 B, renderer, PAK, gameplay, save et `PlatformVideo_present()` inchangés. **Boot matériel : `Render=1376 Game=0 Canvas=44 Total=2180`, `RENDERCORE INIT bytes=1376`, soit −12 B dans `Render_t` vs #237.** Le gain de heap8 réellement observé est **+8 B**, pas +12 B : gameplay LOAD `112020/largest86004` (vs #237 `112012/86004`), menu post-EXIT `157956/largest110580` (vs `157948/110580`), dialogue START `110876/86004` (vs `110868/86004`). `RAMBUDGET HEADROOM_OK`.

**PASS matériel ciblé — LOAD slot04 V11/5604 B → Malwrath/porte113/secret → HUB EXIT → START intro/Entrance/dialogue/porte275 → HUB EXIT**, même session CYD. PAK=241, écran logique 160×120 RGB565 38400 B, 0 PSRAM. LOAD : `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, restore `exact=yes`, `MAPFLASH REUSE HIT rebuild=no`. Porte113 quatre frames, fermeture HOLD/RELEASE, sprite324 `copies4 draws4→2→0`. Malwrath322 `hp11→7→0`, deux ripostes à trois tirs projectile204 chacune intégralement drainés avant dégâts joueurs, drop Sm Medkit/pickup, Flak Jacket et secret portes112/111 +5XP. START : intro `ade0195d`, disposal `recovered=34060`, FIRST_FRAME `71ca7465`, caisse127 transformée en Armor Shard, dialogue88 opcode8→19 repris avec mutation d'état, ramassages, porte275 ouverte puis refermée en différé. Deux sorties : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `saveWrite=no` ; `shapeData=mediaTexels=NULL` aux frontières.

**Cadence avec probes actifs, LOAD même slot et même séquence NEXT_WEAPON → premier MOVE :** #237 LARGE-WARM sprites/total `37736/84599 µs` et premier MOVE `117793 µs` ; #238 `37775/84756 µs`, premier MOVE `117796 µs` : **3 µs d'écart sur le MOVE** (sans prétention de précision absolue ni causalité) et phases stables. #238 LOAD SMALL-WARM `41418/102678 µs` ; START premier MOVE `99869 µs` (témoin #237 ~`99269 µs`). Les probes de #236/#237 restent bornés à 16 échantillons ; **ne pas comparer aux ~90 ms des LOAD ultérieurs silencieux comme si le protocole était identique**.

**Hors périmètre / limites :** `NATIVEFRAME BOUNDARY-INLINE`, abscisses loggées projectiles `+0x40000000`, et `HUB CLOSE exactHud=NO` sont des observations antérieures, pas des régressions attribuées à #238 ; leur cause et portée ne sont pas déclarées résolues. Aucun SAVE neuf, toutes cartes, endurance longue, parité pixel stricte entre sessions ou fingerprint SHA embarqué. Le ressenti visuel n'est pas établi par les seuls logs. **Code gelé à `5fc43a920dcd9c9f7124d9f199d70bc980efb03d` ; clôture uniquement docs**, contrôle diff post-test et CI post-doc avant Ready-for-review. Merge uniquement par l'utilisateur. Voir `ESP32/MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`.

---




---

<a id="record-05b80c5b908264c3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1717`

## PR #237 — shell Render : dix compteurs desktop retirés, PASS matériel ciblé (28 octobre 2026)

**Code testé : `ba1f713c620afc5a79b667da1b290c948125525e`**, branche `agent/esp32-render-shell-ownership-audit`, [PR #237](https://github.com/Kharn27/DoomRPG-RE/pull/237), base exacte `main=b90e9dc8b8cc169ba8440ac80d795ad7f0489f31` (après merge #236). **CI du code** : [push #40619473318](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619473318) et [PR #40619478493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619478493), **SUCCESS, 75 étapes chacun** ; firmwares normal `esp32-cyd`, bringup, trace et tests hôte. L'attribution du code au flash dépend de la campagne utilisateur, **pas d'un fingerprint SHA embarqué dans Serial**.

**Frontière :** dix compteurs de mémoire des loaders desktop (`mapMemory`, `stringMem`, `eventMem`, `memory`, `bitShapeMemory`, `lineMem`, `spriteMem`, `nodeMem`, `texelMemory`, `mappingMemory`) sont desktop-only ; **`paletteMemory` reste natif** car encore écrit par le chargeur de palettes. Le vrai boot CYD confirme `Render=1388 Game=0 Canvas=44 Total=2192` et `RENDERCORE INIT bytes=1388` (**−40 octets** par rapport à #236). Aucun changement de raster, sprite, cache BSP immutable 2048B, save, PAK, gameplay ou `PlatformVideo_present()`.

**CYD normal, PASS fonctionnel :** trois LOAD successifs du même checkpoint slot04 V11/5604B dans une session longue (dont deux retests), puis un START/INTRO/Entrance après EXIT. Pour chaque LOAD : arène `14095/c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, `MAPFLASH REUSE HIT` sans rebuild, armes, porte113 quatre frames, sprite324 `copies=4 draws=4→2→0`, Malwrath322 mort après attaques et ripostes à trois projectiles204 drainés **avant** COMMIT, drop/pickup, Flak Jacket, secret portes112/111 +5XP, HUB et EXIT sans SAVE. Second retest : une troisième riposte complète, `COMBAT-INPUT-BLOCK` conforme à la séquence en cours. START après premier EXIT : intro `ade0195d`, BSP CRC `623f34e4`, arène `c3882516`, FIRST_FRAME `71ca7465` (8 murs, 4430 px), caisse127, dialogues88/opcode8→19 et 79/opcode26→19, porte275, ramassages, EXIT. Tous les EXIT observés : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3` ; heap8 menu `157948`, largest8 `110580` stable, `shapeData=mediaTexels=NULL` aux frontières.

**Performance — retest résolvant l'alerte :** initial LOAD instrumenté (échantillons `SPRITEORDER/SPRITEPHASE/SPRITEFLASH`) : LARGE-WARM `spriteUs=37736 µs, totalUs=84599 µs` contre #236 instrumenté `37950/85205 µs` ; cache de feuilles `leafUs=398 µs`, `orderUs=17252 µs`. Son premier MOVE `117793 µs` était suspect. Deux LOAD répétés sans reboot, **même firmware et checkpoint**, avec les probes bornés à 16 échantillons désormais silencieux : LARGE-WARM `spriteUs=19814/19920 µs`, `totalUs=56644/56538 µs`, premier MOVE après `NEXT_WEAPON` `90042/89920 µs` (écart interne de 122 µs ; baseline #236 premier MOVE `91560 µs`). L'arrêt des probes peut expliquer une partie importante du différentiel mais n'est pas causalement isolé ; ne pas mélanger performances avec/sans diagnostics dans un benchmark. Les frames LARGE-WARM des retests `6f93d442` puis `92d59b31` dépendent du contexte : **pas de preuve de parité pixel stricte entre sessions**. Pas de ralentissement reproductible du code #237 démontré.

**Mémoire :** `heap8=112012/largest8=86004` en gameplay LOAD contre #236 `111972/86004`, `heap8=157948/largest8=110580` au menu contre `157908/110580` : **+40 B libres aux deux frontières**, sans fuite au fil des LOAD/EXIT, `RAMBUDGET HEADROOM_OK`. `NATIVEFRAME BOUNDARY-INLINE` et l'abscisse loggée des projectiles décalée de `0x40000000` demeurent des observations préexistantes, non élucidées et hors-scope.

**Limites :** pas de SAVE neuf, toutes cartes, endurance multi-heures, FNV firmware embarqué, A/B parfaitement contrôlé à instrumentation égale ni validation visuelle/pixel exhaustive. **Code gelé à `ba1f713c`; cette clôture est strictement documentation seule** (les probes sont conservés). Vérifier diff post-test et CI post-doc avant Ready-for-review ; aucun merge sans l'utilisateur. Voir `ESP32/MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md`.

---





---

<a id="record-4144d64e4bcb6fb6"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1746`

## PR #236 / jalon B — retrait 7 flags raster desktop : PASS fonctionnel CYD, performance NON VALIDÉE (27 octobre 2026)

**Code B matériel : `5efbf3966f06d18ebdac761945e84e53e48131c6`**, sur la même branche `agent/esp32-render-retire-desktop-handles`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236). SHA identifié par procédure/branche de flash, non fingerprinté dans Serial. Suppression native des flags desktop `skipStretch/unk4/skipBSP/skipLines/unk5/skipSprites/skipViewNudge`, conservation de `skipCull` et `spanMode` réellement utilisés. **Render_t 1456→1428 B** au vrai boot, `Game=0 Canvas=44 Total=2232`. CI B code : [push #40576934369](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576934369) et [PR #40576943390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576943390), **SUCCESS**.

**Fonctionnel : PASS ciblé** : START→INTRO `ade0195d`→Entrance arène `14095/c3882516`, FIRST_FRAME `71ca7465`, caisse127 `BREAK_REMOVE` non explosive (RNG différent, `CORERNG tableFNV=fbefe05e` vs A `b3392759`, ne pas exiger mêmes drops), dialogue88 opcode8→19, dialogue89 annulé, porte275 animée avec HOLD/RELEASE, caisse56→Armor Shard, HUD/armes/mouvements, EXIT. LOAD V11 slot04 restore `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 copies4/draws4→2→0, Malwrath322 `HP11→8→4→0`, deux ripostes de trois projectiles204 avec CLEAR avant COMMIT, drop Health Vial, Flak Jacket, secret +5XP, EXIT. Deux `RESIDENTRESET 141972→159980 released=18008 empty=1` ; deux menus `0f2c9fc3` ; `shapeData=mediaTexels=NULL`. Heap8 gameplay `114044/largest86004`, menu `159980/largest110580` : **+40/+28 B libres** versus code A. Pas de panic ni d'échec RNG visible. État HUD à l'EXIT depuis HUB conforme ; fermeture intermédiaire de HUB inventaire a néanmoins loggué `hudBands exactHud=NO` suivi de `worldRedraw=yes` : ne pas surinterpréter sans témoin.

**Alerte performances : VALIDATION SUSPENDUE**, ressenti utilisateur moins nerveux et télémétrie convergente : START premier MOVE `111465→136046 us`, première rotation `204088→252335 us` ; LOAD premier MOVE `93858→116296 us`, premier tir `133351→164771 us`. START `ENGINECACHE SMALL-WARM` `world=37263→37501`, `sprites=40292→52166` ; LOAD `SMALL-WARM` `world=35132→35481`, `sprites=37952→71700`, `total=88177→122265` ; LOAD `LARGE-WARM` `world=24471→24939`, `sprites=34117→67693`, `total=70522→104583`, même `frameFNV=6f93d442` et lectures quasi égales `18/30744B→19/30776B`. Premier combat `spriteUs=45715→79133`, mais monde et présentation presque constants. Aucun changement de fonction sprite dans diff B ; délai possiblement I/O raw-flash ou disposition/cache binaire, **cause indéterminée**. `MAPFLASH REUSE HIT` : backing gameplay partition raw flash, pas la microSD. Sans A/B contrôlé alterné dans les mêmes conditions, ne pas attribuer B comme cause ni classer les temps PASS. `BOUNDARY-INLINE` et abscisses projectiles +`0x40000000` préexistants et persistants.

Voir `ESP32/MILESTONE_PR236_RENDER_RASTER_FLAGS.md`. **Ne pas marquer #236 merge-ready ni avancer vers jalon C tant que la nervosité n'est pas élucidée.** Refaire au minimum une session répétée B et un témoin A comparable (même alimentation, CPU, scène, carte/PAK, logs normaux) ; conserver timings de phase et CRC/FNV. Ni toutes cartes, ni SAVE neuf, ni endurance, ni fingerprint binaire vérifiés.

---




---

<a id="record-501294593eef3a98"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1758`

## PR #236 / jalon A — retrait handles desktop `Render_t` : PASS CYD (27 octobre 2026)

**Code A flashé (attribution par branche, pas de SHA embarqué) : `5a90de29184f0cf28ce88d2cdecc6618d6b886c3`** sur `agent/esp32-render-retire-desktop-handles` depuis le vrai `main=3635b17fbab573ac67343034c1cdbb8408244623`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236). [CI push #40566333068](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566333068) et [PR #40566344525](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566344525) **SUCCESS**, après mise à jour tests-only des oracles de lifecycle sur une première CI en échec. `Render_t::spanFunction` et `piDIB` desktop-only, aucun texel/shape map-wide ; **Render=1456 B (−8 B), Game=0 Canvas=44 Total=2260** confirmé par boot réel. Shared framebuffer 38400 B intact ; autres propriétaires natifs inchangés.

**START→INTRO→Entrance→EXIT** : intro `ade0195d`, BSP `623f34e4`, arène `14095/c3882516`, première frame `71ca7465`, déplacements/rotations/strafe, Armor Shards `0→4→8→12`, dialogues88/89→opcode19, porte275 4 frames+HOLD/RELEASE, caisse56→Rocket, retour menu `0f2c9fc3`. **LOAD slot04 V11→Malwrath→EXIT** : monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 draws `4→2→0`, Malwrath HP `11→6→2→0`, deux ripostes de 3 projectiles204 drainées avant dégâts, drop Health Vial, Flak Jacket, secret +5XP. Deux `RESIDENTRESET 141944→159952 released=18008 empty=1` ; SAVE non écrit ; `shapeData=mediaTexels=NULL`.

Heap8 gameplay `114004/largest86004` et menu `159952/largest110580` (vs #235B : +16/+16 B libres) ; aucun crash ou divergence RNG visible. `BOUNDARY-INLINE` et décalage x `0x40000000` des logs projectile préexistants, non corrigés. Pas de SAVE neuf, toutes cartes, endurance, fingerprint ni parité pixel exhaustive. Voir `ESP32/MILESTONE_PR236_RENDER_DESKTOP_HANDLES.md`. **Code A gelé au SHA ci-dessus ; clôture docs-only et CI post-doc, puis jalon B distinct sur cette même branche. Aucune fusion sans utilisateur.**

---




---

<a id="record-ebb9fe6d9223ca62"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1768`

## PR #235 / jalon B — suppression du scratch palettes `Render_t` desktop : PASS CYD (27 octobre 2026)

**Code B testé sur le vrai classic CYD sans PSRAM, environnement normal `esp32-cyd` : `ff28238ad441fa6dafc307c326fdd59680f80332`**, branche `agent/esp32-render-retire-tmpline`, [PR #235](https://github.com/Kharn27/DoomRPG-RE/pull/235), base `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`. SHA attribué par campagne/branche flash (pas de fingerprint de binaire dans les logs). [CI code B push #40560076246](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560076246) et [PR #40560086753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560086753) **SUCCESS** (tests hôte et builds normal/bringup/trace). Jalon A PASS gelé à `89f22d69`, docs-only `15bb6e4f3a504dbb8ef3469d03b11827c170ed30`, CI docs push #40559669053/PR #40559679524 SUCCESS.

**Frontière B :** champs `Render_t::spanPalettes` et `newSpanPalette[16]` conditionnés desktop-only dans `src/Render.h` ; fonctions legacy `Render_SpanMode*` de `src/Render.c` non compilées sur CYD. Garde hôte interdisant leur lecture/écriture en natif. `sizeof(Render_t)` **1500→1464 B** statiquement vérifié au build et confirmé par le vrai boot (`Render=1464 Game=0 Canvas=44 Total=2268`, `RENDERCORE INIT bytes=1464`). Palette native `palettes.bin` 6560 B, raster, framebuffer, BSP, sprites, PAK, RNG, SAVE, gameplay inchangés.

**START→INTRO→Entrance→EXIT :** menu `0f2c9fc3`, intro première frame `ade0195d`, `INTRODISP recovered=34056`, BSP `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, **FIRST_FRAME `71ca7465` (8 murs/4430 pixels)**. Déplacements, rotations, strafe ; caisse127 `TRANSFORM` en Armor Shard, armure `0→4→8→12`, dialogue88 EV_DIALOG(8) repris EV_NEXTSTATE(19) `stateMutation=1`, dialogue suivant annulé `stateMutation=no`. Porte275 ouverture 4 frames et fermeture différée HOLD/RELEASE après tour monstre. Caisse56 transformée en Rocket ramassée (ammo3 `0→1`). EXIT sans SAVE, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, **`RESIDENTRESET heap8=141928→159936 released=18008 empty=1`**, menu `0f2c9fc3`, `ALIVE heap8=159936 largest8=110580`.

**LOAD V11 slot04→Malwrath→EXIT :** checkpoint `5604 B`, 30 monstres `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a` restaurés exacts ; activation `13→14` par porte113 ouverte en 4 frames puis refermée HOLD/RELEASE. Sprite324 `copies=4` et `draws=4→2→0` suivant proximité/clipping. Malwrath322 HP **`11→6→2→0`** (2 shotgun puis pistolet), mort `death4→corpse2`, deux ripostes de **3 projectiles204 chacune** avec `MALWRATHPROJECTILE CLEAR` avant chaque `MONSTERRETAL COMMIT`, joueur HP **`34→27→20`**, armure **`23→16→9`**. Drop Health Vial tile284 (HP `20→24`), Bullet Clips sprite324 tile317 (ammo1 `15→25`), Flak Jacket tile253 (armure `9→23`), secret portes112/111 `+5XP`. EXIT sans SAVE : **`RESIDENTRESET 141928→159936 released=18008 empty=1`**, menu `0f2c9fc3`, `ALIVE heap8=159936 largest8=110580`.

**RAM :** gameplay `ALIVE heap8=113988 largest8=86004` contre A `113972/86004` (**+16 B libres**), menu post-EXIT `159936/110580` contre A `159908/110580` (**+28 B libres**). `Render_t` -36 B ; écarts allocator 16/28 non attribués mécaniquement à la seule structure. `shapeData=mediaTexels=NULL` aux frontières. Aucun `panic`, `WORLD_POST fail` ou divergence RNG apparent dans les extraits.

**Limites :** `NATIVEFRAME BOUNDARY-INLINE` et abscisse `MALWRATHPROJECTILE.pos.x` décalée de `0x40000000` relativement à `NATIVESPRITE TRANSIENT.pos.x` persistent, hors-scope et non justifiées. Pas de nouveau SAVE, tests toutes-cartes, endurance, fingerprint embarqué, ni parité pixel à pixel intégrale ou A/B performance. **Geler code B au `ff28238ad` ; clôture docs-only, vérifier diff et CI post-doc puis PR merge-ready. Merge réservé à l'utilisateur.** Détails dans `ESP32/MILESTONE_PR235_RENDER_SPAN_PALETTE.md`.

---




---

<a id="record-984f5a88e248d7e5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1784`

## PR #235 — jalon A : retrait `Render_t::tmpLine`, PASS classic CYD (27 octobre 2026)

**Code A testé `89f22d69a2e4e7d4f6b08bde14f8c8564357ff62`**, branche `agent/esp32-render-retire-tmpline`, base exacte du `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`. CI code push #40547512112 / PR #40547636830 SUCCESS (host et trois firmwares). `Render_t` ESP32 sans `tmpLine` : 1532→1500 octets (assertion de compilation), transaction sprites -32 B ; oracle desktop/fixture géométrie hôte préservé. START→INTRO→Entrance→EXIT : intro `ade0195d`, première frame `71ca7465`, BSP `623f34e4`, arène `14095/c3882516`, caisse127 puis Armor Shard, dialogue88/EV_NEXTSTATE19 et annulation seconde boîte, porte275 ouverture/fermeture différée, EXIT propre. LOAD slot04 V11→Malwrath→EXIT : 5604 B, monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, sprite324 quatre copies et draws 4→2→0, porte113, deux ripostes de 3 projectiles204 drainés avant dégâts, Malwrath HP11→7→0, drop Armor Shard, Flak Jacket et secret +5XP. Les deux EXIT donnent `RESIDENTRESET released=18008 empty=1` et menu `0f2c9fc3`. Heap8 gameplay `113972` et menu `159908` (+36 B libres vs PR #234), plus gros blocs 86004/110580 inchangés, `shapeData=mediaTexels=NULL`. Aucun fatal/RNG fail observé. Traces BOUNDARY-INLINE et décalage x projectile +0x40000000 préexistants et non résolus. Pas de toutes-cartes/endurance/SAVE neuf/pixel parity exhaustive/performance A/B. Les logs ne prouvent pas le SHA du binaire : attribution par branche/flash. Voir le dossier `ESP32/MILESTONE_PR235_RENDER_TMLINE.md`. **Code A gelé ; commits post-PASS docs-only, CI post-doc, puis jalon B distinct sur la même branche ; merge uniquement utilisateur.**

---




---

<a id="record-2dae92e8b09faecb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1790`

## PR #234 / jalon B — snapshot de visibilité sans `Render_t::tmpLine` : PASS CYD (27 octobre 2026)

**Code B éprouvé sur le vrai classic CYD sans PSRAM, environnement normal `esp32-cyd` : `675611bb274e89dc39bee12698274dc2d0f033b2`** (attribution par branche et campagne matérielle ; les logs n'impriment pas le SHA du firmware). Même branche `agent/esp32-bsp-cull-private-scratch` et [PR #234](https://github.com/Kharn27/DoomRPG-RE/pull/234) que le jalon A ; base `main=47d30a74f830720590527b6edc6459d97cf66f6d`. [CI du code B #40470486448](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40470486448) **SUCCESS** (gardes hôte, tests différentiels et builds normal/bringup/trace). Le jalon A est déjà documenté/figé au `6f278e4f`, clôture docs-only `33b07408684852937c6668d5f9f616f3e024d95a`, [CI post-doc A #40470052349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40470052349) SUCCESS.

**Contrat de changement B :** `esp_native_bsp_visibility.c` ne contient plus `Line_t tmpLine` dans les deux snapshots `Scratch before/after` et ne lit/restaure plus `r->tmpLine` dans `saveScratch/restoreScratch`. Le culler dispose déjà de son `Line_t` local (jalon A) et les lignes de profondeur sont locales ; transaction et comparaison des autres champs `Render_t` inchangées. `_Static_assert(sizeof(Scratch) <= 740U)` sur hôte 64 bits comme sur CYD 32 bits ; pas de nouveau buffer ou allocation. La garde hôte interdit la réintroduction des accès à `tmpLine` dans ce fichier. BSP immutable, columns live, z des portes, renderer, sprites, RNG, PA K, sauvegarde, HUD, framebuffer, `shapeData=mediaTexels=NULL` restent préservés. Le seul code B est `esp_native_bsp_visibility.c` et sa garde hôte ; cette clôture post-PASS ne doit modifier que les deux documents.

**Campagne matérielle B START → INTRO → Entrance → EXIT :** au boot `Render=1532B`, `Game=0B`, aucun objet `Player` legacy ; menu initial `0f2c9fc3`, intro `ade0195d`, libération `INTRODISP recovered=34056`, `/intro.bsp` `21823B` CRC `623f34e4`, arène `14095/c3882516`. **FIRST_FRAME `71ca7465`, 8 murs et 4430 px**. Déplacements, strafe et rotations, caisse127 `TRANSFORM` puis Armor Shard, armor `0→4→8→12`, dialogue88 `EV_DIALOG(8)` puis `EV_NEXTSTATE(19)` `stateMutation=1`, porte275 ouverte/fermée en quatre frames avec HOLD/RELEASE, caisse56 `TRANSFORM` en Rocket ramassée (`ammo3=1`), dialogue89 annulé sans mutation. EXIT sans SAVE, journal dialogue libéré `recovered=1144`, `RESIDENTRESET 141864→159872 released=18008 empty=1`, menu `0f2c9fc3` ; `ALIVE` ultérieurs `heap8=159872 largest8=110580`.

**Campagne matérielle B LOAD slot04 V11 → Malwrath → EXIT :** fichier `5604B`, 30 monstres restaurés `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a`, activation initiale 13 puis 14 après porte113. Porte113 4 frames puis fermeture différée HOLD/RELEASE, sprite324 `copies=4` et `draws=4→2→0`. Malwrath322 HP `11→6→2→0` sous trois attaques shotgun ; **deux ripostes de trois projectiles204** chacune drainées (`MALWRATHPROJECTILE CLEAR` avant `MONSTERRETAL COMMIT`) ; HP joueur `34→27→20`, armure `23→16→9`, attaque/missile avec `rngExact=yes`. Drop Health Vial au tile284 matérialisé et ramassé (HP `20→24`), Flak Jacket tile253 (armure `9→23`), secret portes112/111 `+5 XP`. EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, deux `ALIVE` post-exit `heap8=159872 largest8=110580`. Heap8 gameplay stable `113936/86004`, après allocation journal START `112792/86004` (caisse56 peut laisser `112752`).

**Limites :** absence de `WORLD_POST fail`, panic et divergence RNG dans les extraits, mais ni toutes-cartes, ni endurance, ni SAVE neuf, ni fingerprint embarqué, ni équivalence pixel à pixel de toutes les vues. `NATIVEFRAME BOUNDARY-INLINE` préexistant et décalage `MALWRATHPROJECTILE.pos.x - NATIVESPRITE TRANSIENT.pos.x = 0x40000000` toujours visibles, non corrigés et non qualifiés. L'utilisateur perçoit une meilleure nervosité ; préviews `MOVE~95–109ms`, `TURN~198–209ms` sur les séquences observées, mais **aucun A/B contrôlé et aucune attribution causale** au retrait du snapshot. Ne pas modifier `PlatformVideo_present()` sans milestone séparé. **Geler le SHA de code B à `675611bb` ; après ce PASS, documentation seulement, comparer le diff, CI post-doc obligatoire, PR ready-for-review si verte ; merge exclusivement par l'utilisateur.**

---





---

<a id="record-c449954ad3fda1b6"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1836`

## PR #231 / 2e jalon — culling BSP indépendant de Render_t, PASS CYD (26 octobre 2026)

**Code exact testé matériellement en `esp32-cyd` : `efad8a2ffe018bb8319298e29b20065845c5360e`**, branche `agent/esp32-retire-last-render-clip-abi`, base `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6`. CI [push #40236074792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40236074792) et [PR #40236078052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40236078052) **SUCCESS**, différentiel hôte 10 000 cas, 23 ABI Render et builds normal/bringup/trace. Ce PASS est **postérieur et distinct** du premier PASS clipping `1c1a715e8c23f562f53f301b02449e8ada8b09ce` documenté ci-dessous.

**API native validée :** `EspNativeRenderGeometry_cullBounds` ne reçoit plus `Render_t` ni `Node_t` : vue `EspNativeRenderCullView` capturée une fois par traversal, colonne d'occlusion `const int*` consultée en direct et scratch de ligne local (copié depuis `render->tmpLine` avant chaque cull). Le culler ne touche plus le vrai `tmpLine`. Deux consommateurs : `esp_native_first_frame.c` et `esp_native_bsp_visibility.c`, les deux ordres récursifs couverts. Clipping interne pur, adaptation de z des portes animées seulement via l'adaptateur explicite. Les autres usages du graphe Render n'ont pas été retirés.

**START / INTRO / Entrance / EXIT :** `FIRST_FRAME=71ca7465`, BSP CRC `623f34e4`, arène `14095/c3882516`, MOVE/TURN/STRAFE, caisse127, pickups armure 0→4→8→12, dialogue88 BACK-cancel, porte275 4 frames et HOLD/RELEASE différé ; EXIT `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`. **LOAD slot04 / Malwrath / EXIT :** monstres30 `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a` restaurés ; porte113 4 frames, activation monstre322 13→14, clipping sprite324 `draws 4→2→0`, quatre ripostes Malwrath à trois projectiles204 chacune résolues après animation, shotgun HP monstre `11→8→5→0`, drop ramassé, secret +5XP, sortie `empty=1`, même MENU FNV. Utilisateur : « pas vu de glitch ou autre ».

**RAM / limites :** `shapeData=mediaTexels=NULL`, `heap8=113936/largest8=86004` en gameplay, MENU `159872/110580` après EXIT, sans erreur `WORLD_POST`, panique ou anomalie RNG visible. Fluidité jugée encore peu nerveuse : previews MOVE ~102–128ms, TURN ~219–234ms, LARGE-WARM START 117.846ms / LOAD 81.884ms (sans A/B contrôlé). `NATIVEFRAME BOUNDARY-INLINE` et abscisse loggée des projectiles restent à auditer séparément. Ne pas inférer all-maps, pixel parity exhaustive, SAVE neuf ou gain de performance. **Code hardware figé au SHA `efad8a2f` ; commits suivants docs-only, CI post-doc, merge exclusivement par l'utilisateur.**

---




---

<a id="record-e8331a29023591c2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1848`

## PR #231 — dernière ABI Render_clipLine retirée : PASS matériel CYD (25 octobre 2026)

**Code exact testé en firmware normal `esp32-cyd` : `1c1a715e8c23f562f53f301b02449e8ada8b09ce`**, branche `agent/esp32-retire-last-render-clip-abi` créée à partir du vrai `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6` (merge #230). [PR #231](https://github.com/Kharn27/DoomRPG-RE/pull/231). CI **SUCCESS** sur ce même code, [push #40215912165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215912165) et [PR #40215950660](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215950660) : tests hôte, différentiel géométrique sur 10 000 cas, garde des **23 ABI Render retirées**, builds PlatformIO normal/bringup/trace. Les SHAs intermédiaires en échec CI, avant correctifs du comparateur de types et du garde header, ne sont **pas** des firmwares validés.

**Frontière native permanente :** `Render_clipLine(Render_t*,Line_t*)` ne fait plus partie de l'ABI ESP32 et son ancien `--wrap=Render_clipLine` est retiré ; le prototype reste uniquement desktop, et le corps de `src/Render.c` reste oracle inchangé. `EspNativeRenderGeometry_clipLine(struct Line_s*)` effectue en place les six chemins de clipping frustum 16.16 avec interpolation x/y/z, ordre/aliasing des sommets hérités, sans `Render_t` en argument. `EspNativeDynamicLineRender_clipLine` préserve **explicitement** le traitement `z` transitoire des portes animées, les comparaisons de `builtZ/desiredZ`, et le diagnostic fail-closed de géométrie ; tous les points de clipping murs, profondeur BSP et sprites y passent. À l'inverse, le clipping de culling bounds, appelé à l'intérieur du même fichier C et jamais intercepté par le wrapper linker historique, reste **pur**. Ne jamais déplacer l'adaptation de porte dans le clipper pur ou modifier son ordre d'appel sans nouveau jalon. Aucune réintroduction de graphes legacy/ZIP runtime/`shapeData`/`mediaTexels`, framebuffer, allocation, RNG ou mutation gameplay.

**Preuve physique START → INTRO → Entrance → EXIT :** menu Start armé `fec57f30`, PlayerState fresh `e745fce9`, premier écran intro `ade0195d`, dispose `recovered=34056`. `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516` ; `ENGINESESSION FIRST_FRAME=71ca7465` (8 murs, 4430 pixels) puis `RESIDENTGAMEPLAY READY`. PASS_TURN, mouvements/rotations/strafes y compris preview, caisse127 retirée puis caisse56 transformée, deux Armor Shards armure `0→4→8`, dialogue88 opcode8 affiché et continuation opcode19 `stateMutation=1`, porte275 ouverte en **4 frames**, fermée après HOLD/RELEASE à la fin du tour monstre. Aucun `WORLD_POST fail`, panic ou divergence RNG signalés. EXIT sans SAVE : journal dialogue libéré `recovered=1144`, `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 menu `159872`, largest8 `110580`.

**Preuve physique LOAD V11 slot04 → Malwrath → EXIT :** checkpoint `5604 B`, mêmes CRC/arène ; restauration exacte des **30 monstres** `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `13→14` après ouverture porte113. `NATIVESPRITE CROSS` sprite324 quatre copies avec `draws=4→2→0` et clipping explicite, selon proximité ; porte113 ouverture **4 frames**, fermeture HOLD/RELEASE **4 frames** post-monster-turn. Shotgun trois attaques sur Malwrath322 : HP monstre `11→8→4→0`, mort `death4→corpse2`, drop Health Vial matérialisé/ramassé, trois projectiles204 par riposte sur deux ripostes complètes, résolution `MONSTERRETAL COMMIT` après vidage projectile : HP joueur `34→30→25`, armure `23→19→14`; preflight `rngRollback=yes`, commit RNG seulement au bon moment. Secret portes112/111 +5 XP, autres pickups et mouvements, EXIT sans SAVE `RESIDENTRESET released=18008 empty=1` puis MENU `0f2c9fc3`. Heap8 en gameplay `113936/largest8 86004` stable sur les `ALIVE` sans journal ; START descend temporairement à `112792` avec propriétaire dialogue. `shapeData=mediaTexels=NULL` aux frontières instrumentées.

**Limites / suivi :** verdict utilisateur **« visuellement c'est ok, pas de régression »** sur ces deux parcours, pas une parité de pixels prouvée pour toute la carte ou toutes les maps, ni SAVE neuf, ni test exhaustif des variations des portes. `NATIVEFRAME BOUNDARY-INLINE` est préexistant et observé pendant START sans fail. Décalage préexistant des abscisses `MALWRATHPROJECTILE` de `0x40000000` par rapport à `NATIVESPRITE TRANSIENT` encore visible, **non corrigé** et ne démontre pas un bug de trajectoire. **Nervosité :** l'utilisateur juge le jeu jouable mais pas encore assez nerveux ; MOVE preview `~103–116ms`, TURN total `~216–232ms`, LARGE-WARM `92.299ms` (START) / `83.002ms` (LOAD), chiffres par parcours non contrôlés, sans établir de gain/perte causal par ce jalon. Optimisation uniquement après profilage séparé PAK/cache/sprite/input ; ne pas toucher `PlatformVideo_present()` ou au flash dégâts par intuition. **Code de `1c1a715e` gelé après PASS, commits suivants documentation seulement ; CI post-doc requise ; merge par l'utilisateur, jamais automatique.**

---




---

<a id="record-2c808d4b792d8d18"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1876`

## PR #230 — séparation pixel-exclusive des signaux de dégâts, PASS CYD ciblé (25 octobre 2026)

**Code firmware normal `esp32-cyd` validé visuellement par l'utilisateur sur le vrai classic CYD sans PSRAM : `b1e7733ca81e0dbdf8e40d4586071243426c8a75`.** Branche `agent/esp32-damage-cue-border-independence`, base du vrai `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457` (merge #229), [PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230). CI du SHA de code : [push #40139413687](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139413687) et [PR #40139418203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139418203) **SUCCESS** (tests host et builds normal/bringup/trace). Le tout premier essai au SHA `f2a3c35c83f6d2af0f48526cdc9119d61c0cb708` était **FAIL visuel matériel** : un fragment du cadre rouge restait après son extinction. La correction du mélange des couleurs ne suffisait pas : la bande et le cadre possédaient encore des pixels communs. **Ne pas considérer ce premier SHA comme validé.**

**Frontière finale :** dans `esp_native_gameplay_action_engine.c`, le cadre rouge conserve ses deux pixels de périmètre du viewport logique 160×80 (944 pixels) et la bande directionnelle conserve 10 pixels d'épaisseur mais occupe seulement l'intérieur : FRONT y22..31 / x2..157, BACK y88..97 / x2..157, LEFT x2..11 / y22..97, RIGHT x148..157 / y22..97. Leurs ensembles de pixels sont disjoints, y compris aux coins. Suppression de la compensation précédente par lecture du snapshot du cadre ; chaque bande continue de restaurer uniquement ses propres pixels. Le flash du périmètre peut maintenant expirer indépendamment d'une bande encore allumée ou de la file des dégâts. Pas de nouveau framebuffer, de BSS ajouté, d'allocation, de lecture PAK, de modification RNG/monster turn/HP/SAVE ni de retard de gameplay. Les tests hôte gardent FRONT/RIGHT/BACK/LEFT, deux impulsions, coexistence de plusieurs impacts, les deux ordres de restauration, et surtout **extinction du cadre alors que la bande frontale est toujours allumée** avec restauration exacte sans résidu.

**Serial matériel utilisateur — LOAD V11 slot04 → Entrance → Malwrath (FRONT puis RIGHT) :** checkpoint `5604 B`, carte1 `/intro.bsp`, BSP CRC `623f34e4`, arène `14095 B / c3882516` ; restauration des 30 monstres et positions `beaeaccc/e2a9d90a`, topologie `50e16fe3`, activation 13→14, session visible. Health Vial 33→34/34, sélection shotgun depuis HUB, porte113 ouverte en quatre frames, Malwrath sprite322 et animation à trois tirs projectile204, puis deux `MONSTERRETAL COMMIT` : **HP joueur 34→29 puis 29→23, armure 23→18 puis 18→12**. Première direction `[DAMAGECUE] QUEUE/ON side=FRONT probe=1 redBorder=visible`, `DONE onMs=122/143 gapMs=79 delayed=no`, `[VIEWFLASH] EXPIRE elapsedMs=503 targetMs=500`. Deuxième direction `RIGHT probe=2`, `DONE onMs=123/148 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE elapsedMs=504 targetMs=500`. Les périodes observées sont supérieures aux 85/45 ms nominaux du fait de la cadence de service ; **ne pas les présenter comme des 85/45 ms exacts**. L'utilisateur confirme « Pour moi c'est ok visuellement ». Le cadre de 500 ms et les bandes finissent proprement dans ce parcours, **sans fragment rouge restant constaté**.

**Invariants et limites :** `heap8=113768` / `largest8=86004` sur les `ALIVE` pendant gameplay avant/après les impacts, `shapeData=mediaTexels=0` à `ENGINESESSION READY`; aucun crash, faute d'invariant ou divergence RNG apparente dans l'extrait. Le log projectile x `10737436xx` face aux transients x `18xx/17xx` reste une anomalie de représentation **préexistante et non corrigée**, sans preuve de trajectoire incorrecte. Le test présent couvre visuellement **FRONT et RIGHT uniquement**, pas LEFT/BACK sur hardware, pas de SAVE/EXIT dans l'extrait, pas de preuve toutes cartes/pixels/endurance. **Geler le code à `b1e7733c` ; après ce PASS, seulement commits docs et CI post-doc. PR merge-ready après vérification, merge par l'utilisateur uniquement.**

---




---

<a id="record-d4f8cd341add03bb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1934`

## PR #228 / Milestone F — occlusion colonnes projetées native, sans `Render_t` : PASS matériel ciblé (24 octobre 2026)

**Code firmware testé en environnement normal `esp32-cyd` sur le vrai classic CYD sans PSRAM : `bd34c15e2e9c290deaebe5219ac27660b36ac512`.** Branche `agent/esp32-native-column-occlusion`, [PR #228](https://github.com/Kharn27/DoomRPG-RE/pull/228) issue du vrai `main=c2e3198d1574e411d99066c80258b5fc3e0ea709` après merge #227. CI de ce code [push #40082658226](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082658226) et [PR #40082706235](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082706235) **SUCCESS** : différentiel hôte, gardes d'ABI, firmwares normal/bringup/trace compilés. Le test physique ci-dessous provient **exclusivement des deux logs Serial utilisateur** ; aucun build ou flash local n'est prétendu.

**Frontière désengagée / contrat permanent :** l'ancien `Render_occludeClippedLine(Render_t*, Line_t*)` devient desktop-only dans `src/Render.h` ; son corps `src/Render.c` reste l'oracle original inchangé. Les deux consommateurs BSP natifs (`esp_native_first_frame.c`, `esp_native_bsp_visibility.c`) appellent `EspNativeRenderGeometry_occludeProjectedSpan(int* columnScale, int x1, int x2)`. Seul le tableau de colonnes fourni par l'appelant est muté ; bornes projetées 16.16, arrondi `(x+0xffff)>>16` et segment semi-ouvert conservés, aucune allocation ou nouvelle carte/buffer. `esp_render_geometry_primitives.c` héberge l'opération permanente ; `render_geometry_host.py/.c` vérifie la parité hôte contre la vraie fonction desktop (10 000 cas, quatre directions, segments projetés fractionnaires/bornés) et `native_render_raster_abi_retirement_host.py` surveille maintenant **17 ABI Render retirées**, laissant **six** primitives `Render_*` actives (clipping, projection, transform, culling, initialisation). **Aucun changement à `Render_t`, framebuffer, raster PAK, événements, gameplay, RNG, caches ou animations.**

**Serial 1 — START → INTRO → Entrance → interactions → EXIT :** menu initial armé `fec57f30`, nouvelle partie `PlayerState=52 B/FNV e745fce9`, INTRO initiale `ade0195d`, disposal `recovered=34056`, fichier `/intro.bsp` `21823 B/CRC 623f34e4`, arène `14095 B/FNV c3882516`, première frame du monde `71ca7465`, `FRESH-VISIBLE`, `shapeData=mediaTexels=NULL`. `heap8=113768/largest8=86004` au début de partie ; déplacements et animations, deux Armor Shards `0→4→8`, porte 275 `DOORANIM COMPLETE frames=4`. Dialogue event88/opcode8 ouvert puis **annulé**, `resume=no stateMutation=no turnAdvance=no` (pas de continuation opcode19 testée ici). Après allocation de journal dialogue `1128 B`, `heap8=112624` observé, puis libération `DIALOGCHAIN OWNER-RELEASE recovered=1144 activeAtTeardown=0`; `RESIDENTRESET released=18008 empty=1`. Retour menu `0f2c9fc3`, `heap8=159704/largest8=110580` stable sur deux `ALIVE` ; `saveWrite=no`.

**Serial 2 — LOAD V11 slot07 → porte → deux tirs/attaque ennemie → EXIT :** sauvegarde V11 `5604 B` carte1, restauration `81` ressources consommées, `20` portes ouvertes/`1` verrouillée, `4` caisses transformées, `30` monstres état `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` (22 actifs), sans replay legacy et `MONSTERSTATE RESTORE rngCalls=0`. `RESUME-VISIBLE` et `heap8=113768/largest8=86004` stables sur plusieurs `ALIVE`. Porte ligne160 `DOORANIM COMPLETE frames=4`, activation sprites6/7 `22→24`. Riposte sprite7 après `MONSTERATKVIS COMPLETE` : joueur HP `30→27`, armure `10→8`, probe en rollback exact puis RNG commis. Tir pistolet 1 : sprite7 HP `6→3`/armure `4→2`/munitions `38→37`; tir 2 : sprite6 HP `8→2`/armure `2→0`/munitions `37→36`, `MONSTERCOMBAT COMMIT rollback=closed`, HITFX `gameplayRng=untouched`. Attaque ultérieure du sprite6 **manquée** : `MONSTERRETAL MISS-COMMIT`, HP/armure joueur inchangés, RNG de gameplay engagé. Second EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159704/largest8=110580`, pas de SAVE écrit.

**Performance perçue / point à auditer séparément :** l'utilisateur signale un gameplay « un peu moins nerveux ». Les `VIEWANIM` transmis mesurent ~102–132 ms par preview d'avance, ~201–218 ms pour deux frames de strafe, ~220–225 ms pour deux previews de rotation ; les animations d'attaque monstre conservent `phaseMs=500`. Un `COMBAT-INPUT-BLOCK tap=5 queued=no` est visible pendant un tour monstre. Ces mesures ne sont **pas** un A/B contrôlé avant/après ; aucune régression causale de cette extraction pure d'occlusion n'est établie. Ne pas changer la cadence ou le contrat d'input dans la clôture docs-only de ce jalon : audit distinct si poursuivi.

**Verdict : PASS matériel ciblé de l'occlusion native et non-régression fonctionnelle observée** sur ces parcours. Aucun panic, reset, divergence RNG ou dérive heap visible dans les fenêtres fournies. `NATIVEFRAME BOUNDARY-INLINE` reste le fallback BSS antérieur. Pas de nouveau SAVE, autres cartes, longue endurance, parité pixel exhaustive, ni benchmark comparatif contrôlé. Code `bd34c15e2e9c290deaebe5219ac27660b36ac512` **gelé**, modifications ultérieures exclusivement documentaires et CI post-doc à vérifier avant merge-ready ; ne pas merger `main` automatiquement.

---




---

<a id="record-717846948ea80ea7"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1950`

## PR #227 / Milestone E — 11 ABI desktop Render span-mode masquées sur ESP32 : PASS matériel CYD (24 octobre 2026)

**Firmware normal `esp32-cyd` réellement vérifié sur classic CYD sans PSRAM, SHA de code exact : `40e2d2c2a74a0362617d15daf2d49526e9f54cf2`.** Même branche `agent/esp32-retire-solid-bg-render-abi`, même [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), base main `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`. Ce SHA succède au **PASS matériel du Milestone D** sur `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`, déjà documenté ci-dessous, sans repartir de main. CI du nouveau code : [push #40022218390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022218390) et [PR #40022225349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022225349) **SUCCESS**, tests host d'ABI/différentiel et trois firmwares `esp32-cyd`, bringup, trace compilés. Les deux essais ci-dessous proviennent des **logs Serial du vrai CYD transmis par l'utilisateur**, non d'un test local supposé.

**Retrait exact / contrat permanent :** `Render_getSpanMode` et les dix `Render_SpanMode0..9` ne sont plus des prototypes visibles sous `DOOMRPG_ESP32` dans `src/Render.h` (garde `#ifndef DOOMRPG_ESP32`). Leurs implémentations originales **restent intactes dans `src/Render.c` desktop** pour référence/oracle ; aucun nouveau reject/provider natif, aucun changement aux calculs ni au propriétaire du rendu PAK. `ESP32/test/native_render_raster_abi_retirement_host.py` protège désormais **16 ABI retirées** : les 5 anciennes raster/background et ces 11 span-mode (desktop oracle conservé, absence de référence dans tous les `ESP32/src` et `ESP32/include`). `render_geometry_host.py/.c` garde les **7 primitives de géométrie réellement actives**, différentiel 10 000 cas seedés/quatre orientations. `Render_t`, géométrie BSP, framebuffer, plans natifs, caches, gameplay, RNG et allocations sont inchangés. **Ce jalon n'est PAS encore la suppression des 7 API de géométrie Render_t actives.**

**Scénario CYD 1 — MENU_MAIN → START → INTRO → Entrance → porte/dialogues → EXIT :**
- Menu première sélection `fec57f30`, heap8 `154860/largest 110580` ; nettoyage main `+8440 B` ; joueur fresh `PlayerState` FNV `e745fce9`, 52 B, `legacyPlayer=NULL`. Premier frame INTRO `ade0195d`, heap8 `129244/largest 98292` sans allocation par frame. Taps REVEAL/MORE/CONTINUE/SKIP-ANIM/FINAL-CONTINUE, `INTRODISP recovered=34056` et framebuffer préservé pendant dispose ; `shapeData=mediaTexels=NULL`. Les FNV de frames intermédiaires et la durée de l'intro varient selon l'input/clock, **pas des invariants du test**.
- `/intro.bsp` 21823 B CRC `623f34e4`, 223 nodes/480 lines/344 sprites/93 events, arena `14095 B` FNV `c3882516`, première frame monde `71ca7465`, `FRESH-VISIBLE`, `RAMBUDGET advisory=HEADROOM_OK`. Gameplay `heap8=113768/largest8=86004` stable aux `ALIVE` 17, 23, 28 s. Déplacements 904→872→840→839→838, **deux** Armor Shards (`0→4→8`) ; porte 275 ouverte par SELECT, puis fermeture mouvement `HOLD` (collision immédiatement fermée), `RELEASE after-monster-turn`, `POST-MONSTER-COMPLETE`, pas de corruption de rendu visible dans le log.
- `DIALOG` event82/opcode8 string52 : ouverture, pages, fermeture et `DIALOGCHAIN RESUME` offset1/opcode19 `stateMutation=1`. Nouvelle sélection event82 string53/offset3 puis MENU `DIALOG-CANCEL resume=no stateMutation=no turnAdvance=no`. HUB SYSTEM puis EXIT à double confirmation, `saveWrite=no`. Journal dialogue `activeAtTeardown=1` mais `OWNER-RELEASE recovered=1144` et `owner=none` ; `RESIDENTRESET released=18008 empty=1`. Menu `0f2c9fc3`, heap8 `159704/largest8=110580` stable aux `ALIVE` 38 et 43 s.

**Scénario CYD 2 — LOAD V11 → porte/2 tirs/2 ripostes → EXIT :**
- Slot07, `5604 B`, version11, carte1 position `1440,608` angle64, source CRC `623f34e4`, arène `c3882516`. Restaurations exactes rapportées : `81` ressources consommées, lines `open20/locked1`, `4` caisses transformées, `30` monstres FNV `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` avec **22** actifs, drops serial5/next5. `legacyReplay=0/0/0`, restore monster RNG `rngCalls=0`; `RESUME-VISIBLE`, `shapeData=mediaTexels=NULL`. Gameplay `heap8=113768/largest8=86004` stable aux `ALIVE` 79, 85, 90, 95 et 100 s, avec `HEADROOM_OK`.
- Arme `1→2` sans tour ; porte ligne160 ouverte avec 4 frames. Déplacements/visibilité déclenchent les sprites6/7, activation **22→24**, séquence ordonnée active, `MONSTERMOVERNG COMMIT rngCalls=1` exactement quand le déplacement est commis. Les inputs durant les turns/animations sont bloqués (`COMBAT-INPUT-BLOCK`, pas de queue différée).
- **Monstre sprite7** : `MONSTERTURN MEMBER-ATTACK-PROBE` ne mute ni player ni RNG (`rngRollback=yes playerExact=yes`), `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT` ; joueur `HP 30→27`, armure `10→8`, RNG engagé `5705f48f→6681375c`, feedback LEFT, flash rouge.
- **Tir 1** pistolet → sprite7 : `MONSTERCOMBAT COMMIT` `HP 6→3`, armure `4→2`, munitions `38→37`, `rollback=closed`, `HITFX gameplayRng=untouched`, `monsterFNV 8acca67c→ee10e72b`.
- **Tir 2** pistolet → sprite6 : `MONSTERCOMBAT COMMIT` `HP 8→1`, armure `2→0`, munitions `37→36`, `rollback=closed`, `monsterFNV ee10e72b→54f20ae8`. Après mouvement déjà commis, `MONSTERPOSTMOVE ATTACK-PROBE` est en rollback exact ; animation puis `MONSTERRETAL COMMIT` : joueur `HP 27→25`, armure `8→6`, `rng a1aa5180→0415c46e`, feedback FRONT / flash rouge, `sameTurn=yes`.
- EXIT double confirmation sans sauvegarde, `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 `159704/largest8=110580` stable aux `ALIVE` 105 et 110 s.

**Verdict Milestone E : PASS matériel ciblé sur SHA `40e2d2c2`** ; aucune erreur, panic/reboot, divergence RNG ou fuite heap8 visible dans les deux fenêtres. `NATIVEFRAME BOUNDARY-INLINE` est un fallback BSS déjà connu, pas une nouveauté. Écarts de frames de cache et d'animations intermédiaires selon la session ne signifient pas divergence. **Non testé :** nouveau SAVE, progression sur une autre carte, teardown fatal, endurance longue, parité pixel exhaustive. **Gel du code validé ; commits suivants exclusivement documentaires ; vérifier CI post-docs et passage en Ready for review avant merge par l'utilisateur.**

---




---

<a id="record-2366367f8e9d2ebc"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1973`

## PR #227 / Milestone D — Retrait de Render_renderFloorAndCeilingSolidBG : PASS matériel classic CYD (23 octobre 2026)

**SHA de code exact vérifié sur la branche et flashé pour les deux parcours Serial transmis : `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`** (normal `esp32-cyd`), [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227) sur `agent/esp32-retire-solid-bg-render-abi`, issue du **main mergé `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`**. [CI push #40020264072](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020264072) **SUCCESS**, [CI PR #40020315456](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020315456) **SUCCESS** ; tests host de géométrie différentielle et d'ABI raster verts et trois firmwares (normal, bringup, trace) compilés. **Aucun build local ou test autre que les logs Serial fournis n'est revendiqué.**

**Frontière retirée :** `Render_renderFloorAndCeilingSolidBG(Render_t*)`, fonction de remplissage framebuffer par bandes qui restait présente mais **non appelée** dans le propriétaire ESP32 `ESP32/src/esp_render_geometry_primitives.c`, n'est plus définie sur CYD ni exposée via `src/Render.h` sous `DOOMRPG_ESP32`. La déclaration reste desktop-only et `src/Render.c` garde son corps original. Le test `ESP32/test/native_render_raster_abi_retirement_host.py` surveille désormais cette cinquième ABI raster/background retirée, toutes les sources/headers ESP32 et le desktop oracle ; `render_geometry_host.py/.c` continuent de comparer **les sept fonctions de géométrie réellement actives** au desktop sur 10 000 cas seedés et quatre orientations. Les calculs de clipping/culling/projection/occlusion et leurs appels restent inchangés, tout comme `Render_t`, le pipeline plans PAK, BSP, caches, RNG, UI, gameplay et framebuffer. **Ce jalon n'est pas encore une migration des sept ABI géométriques actives hors de `Render_t`.**

**Parcours matériel START → INTRO → Entrance → dialogue → EXIT :**
- Menu initial sélection armée `fec57f30` ; START heap8 `154860`, largest8 `110580`, cleanup mappings récupère `8440 B`, PlayerState fresh FNV `e745fce9`. Intro initiale `ade0195d`, final Continue, `INTRODISP recovered=34056`, FNV framebuffer préservée durant dispose ; `shapeData=mediaTexels=NULL`.
- BSP `/intro.bsp` `21823 B` CRC `623f34e4`, arène native `14095 B` FNV `c3882516`, 223 nodes / 480 lines / 344 sprites / 93 events, première frame monde `71ca7465`, `FRESH-VISIBLE`, `RAMBUDGET HEADROOM_OK`. Heap8 gameplay `113768` / largest8 `86004`, stable aux `ALIVE` 24 et 29 secondes environ ; déplacements 904→872→840→839 et Armor Shard armure `0→4`.
- Dialogue `SELECT event82/opcode8` depuis tile807 : ouverture, 2 pages, fermeture, `DIALOGCHAIN RESUME event82 opcode19 stateMutation=1` ; état et rendu natifs. HUB System EXIT double confirmation, `saveWrite=no`. Le journal `DIALOGCHAIN` `1128 B` peut rester actif au teardown (`activeAtTeardown=1`) : `recovered=1144` et owner libéré, pas une preuve de fuite ou de rollback fatal exact. `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704` / largest8 `110580` à `ALIVE` 44 s.

**Parcours matériel LOAD V11 → porte → déplacement/combat → EXIT :**
- Slot07 `5604 B` V11 : restauration map1 pos `1440,608` angle64 ; arène toujours `c3882516`, `81` consommés, portes `open20/locked1`, `4` caisses transformées, `30` monstres `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` avec `22` actifs, drops `serial5 next5`, zéro replay legacy/RNG ; `RESUME-VISIBLE` et `shapeData/mediaTexels=NULL`.
- Heap8 gameplay `113768`, largest8 `86004` stable aux `ALIVE` 92, 98, 103, 108 et 113 s. Porte ligne160 `DOOR_OK`, animation 4 frames ; activations 22→24 (sprites 6/7), ordre des turns préservé et mouvement RNG `COMMIT rngCalls=1`. Riposte du monstre sprite7 seulement après `MONSTERATKVIS COMPLETE` : joueur HP `30→27`, armure `10→8`, feedback rouge/directionnel. Attaque pistolet `weapon=2`, cible sprite7 : mob HP `6→3`, armure `4→2`, balles `38→37`, `MONSTERCOMBAT COMMIT rollback=closed` ; HITFX `gameplayRng=untouched`.
- Second EXIT depuis le LOAD, toujours `saveWrite=no` ; `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 `159704` / largest8 `110580` stables aux `ALIVE` 118 et 123 s.

**Verdict : PASS matériel ciblé des deux parcours sur le SHA de code `1c480682`** ; aucune erreur, panic, reboot, dérive de heap8 visible, divergence RNG ni retour de géométrie desktop observés. `NATIVEFRAME BOUNDARY-INLINE` reste le fallback BSS préexistant ; les FNV de frames chaudes et la cadence tactile de fin d'intro ne sont pas des invariants entre essais. **Ne couvre pas** un nouvel enregistrement SAVE, autres cartes, reboot prolongé, fatal teardown ou une preuve exhaustive de parité pixel par pixel. **Code hardware gelé : clôture docs-only, vérifier CI docs-only avant merge-ready ; merge laissé à l'utilisateur.**

---




---

<a id="record-13a8974873539216"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1993`

## PR #226 / Milestone C — Retrait final des 4 ABI raster Render et de leur TU : PASS matériel CYD (23 octobre 2026)

**SHA exact du firmware normal `esp32-cyd` testé sur vrai ESP32-2432S028R : `71244d1ca94a56c1eb01cecf75c192de95a9c9dc`**, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226) sur `agent/esp32-retire-legacy-plane-test-abi`, base de la PR `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. Ce SHA **succède** aux deux PASS de la même PR : `ba758095` (3 plane `*_Test`) et `10ff0b4b` (7 BSP/map/event ABI). CI du code C : [push #39844070050 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844070050), [PR #39844080187 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844080187), les trois tests host de retrait ABI PASS, trois firmwares compilés. Budgets flash/RAM statiques inchangés : **normal 825 497/49 536 B**, bringup **846 301/49 688 B**, trace **842 265/49 584 B**. Ne pas confondre avec le heap8 runtime.

**Frontière effectivement retirée** : `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` n'ont plus de déclaration ESP32 ni de provider/reject. L'unité source **`ESP32/src/esp_legacy_render_reject.c` est supprimée** (réduction réelle du nombre de TUs). Leurs prototypes dans `src/Render.h` sont protégés par `#ifndef DOOMRPG_ESP32`, les corps d'origine dans `src/Render.c` restent l'oracle desktop non compilé sur le CYD. Le script `ESP32/scripts/build_engine.py` interdit désormais le retour de l'unité supprimée ; `ESP32/test/native_render_raster_abi_retirement_host.py` contrôle déclarations desktop-only, absence d'appels/références natives et maintien des vraies primitives géométriques `esp_render_geometry_primitives.c` et des plans PAK `esp_native_plane_renderer.c`. Les deux anciens tests ABI ont été adaptés. **Aucune modification du BSP/PAK propriétaire, des caches, du moteur natif, du gameplay ni du framebuffer.**

**Témoins BOOT→START→INTRO→Entrance→EXIT sur le vrai CYD** :
- Boot ESP32-D0WD-V3 240 MHz, flash **4 MB**, **PSRAM 0**, SD 240 MiB, PAK **241 entrées** ; logical framebuffer **160×120 RGB565/38 400 B**, physique 320×240 ×2 ; CORE **Render=1532, Game=0, Canvas=44**, `DOOMCANVASBRIDGE exports=0`, mappings `8392` dont payload `8376`. MENU_MAIN FNV **`0f2c9fc3`**, heap8 **154860 / largest 110580**, START arm `fec57f30`.
- Nouvelle partie PlayerState `e745fce9`, première intro FNV **`ade0195d`**, interactions finales correctes, `INTRODISP recovered=34056` et FNV fin `b93d13d3→b93d13d3` (la valeur de fin varie avec la cadence des taps, ce n'est **pas** un invariant). Intro libérée avant la carte ; `shapeData=mediaTexels=NULL`.
- `/intro.bsp` **21823 B** CRC **`623f34e4`**, MAPRT **14095 B / FNV `c3882516`**, 223 nodes/480 lines/344 sprites/93 events, frame monde initiale **`71ca7465`**, `FRESH-VISIBLE` et `RAMBUDGET HEADROOM_OK`. Heap8 gameplay **113768 / largest 86004** stable aux `ALIVE` 72, 77, 82 s.
- Deux Armor Shards tiles 839 puis 838, armure **0→4→8**, Player FNV `e745fce9→548397a5→363261d1`; porte **275** SELECT `DOOR_OK`, animation **4 frames**, déplacement et fermeture `HOLD→RELEASE→POST-MONSTER-COMPLETE`. Rotations et strafe/marche natifs ; `NATIVEFRAME BOUNDARY-INLINE` est le même fallback BSS connu des jalons antérieurs.
- Déplacement vers tile 738 et dialogue **opcode26/event79/cmd0** : `DIALOG OPEN back=0`, pages, `CLOSE mode=resume`, puis `DIALOGCHAIN RESUME` **opcode19** `stateMutation=1`, `rollbackLease=closed`, et pickup `Got Sm Medkit` (`totalConsumed=3`). HUB System EXIT sans SAVE (`saveWrite=no`). `DIALOGCHAIN OWNER-RELEASE journal=1128 activeAtTeardown=1 recovered=1144` : journal de continuation encore marqué actif au reset, mais bien libéré ; ce log à lui seul **ne démontre ni fuite ni rollback exact lors d'un fatal teardown**. `RESIDENTRESET heap8=141696→159704 released=18008 empty=1` ; MENU FNV **`0f2c9fc3`**, heap8 **159704/largest 110580** stable aux `ALIVE` 97 et 102 s.

**Témoins second parcours : vrai LOAD V11, combat, puis second EXIT depuis la session chargée** :
- Slot07 sauvegarde spatiale **5604 B**, `NATIVESAVE LOAD version=11` map1 pos **1440,608 angle64**, CRC/arène inchangés, **81 consommés**, lines `open20/locked1`, **4 crates transformées**, script et automap restaurés, **30 monstres** `monsterFNV=8acca67c`, topology `ebca87dd`, positions `24bbd504`, activation `6698ed80` (activeCount **22**), drops `serial5 next5` ; reprise `RESUME-VISIBLE`, `shapeData=mediaTexels=NULL`, aucun replay legacy/RNG.
- Heap8 **113768/largest 86004** après reprise, puis `ALIVE` 143, 148, 153, 158, 163, 168, 173, 178, 183 s : stable y compris pendant mouvement, combat et HUB. Strafe/marche, porte **160** `DOOR_OK` animée 4 frames ; activation sprites 6/7 **22→24**, tours ordonnés, `MONSTERMOVERNG COMMIT rngCalls=1` ; `COMBAT-INPUT-BLOCK` pendant l'action monster-turn sans action indue.
- Weapon switch `1→2→3→2` sans tour, pistol `weapon=2`, attaque sur sprite7 : `hitLoops=1 totalDamage=3 armorDamage=2`, mob HP **6→3**, armor **4→2**, ammo **38→37**, `MONSTERCOMBAT COMMIT rollback=closed`, HITFX sang en overlay RNG visuel local, aucun RNG gameplay du HITFX. Riposte du monstre sprite7 après animation `MONSTERATKVIS COMPLETE` puis `MONSTERRETAL COMMIT` : joueur HP **30→27**, armure **10→8**, RNG du probe restauré avant engagement, feedback rouge/directionnel.
- Deuxième HUB EXIT `saveWrite=no` : `RESIDENTRESET released=18008 empty=1`, FNV MENU **`0f2c9fc3`**, heap8 **159704/largest 110580** encore à `ALIVE` 188 s. **Le second EXIT après LOAD était hors périmètre du précédent jalon B et est maintenant matériellement observé PASS.**

**Verdict** : **PASS matériel ciblé pour le SHA `71244d1c`**, aucun panic/reboot, FAIL, divergence RNG ou retour du rendu desktop observé. Les variations FNV de frames chaudes ou le `NATIVEFRAME BOUNDARY-INLINE` préexistant ne sont pas une régression prouvée. Cette preuve ne valide pas l'écriture d'un nouveau SAVE ni les autres cartes ou fatal teardown. **Geler le code testé, enchaîner seulement des commits docs-only puis CI ; l'utilisateur effectuera le merge.**

---




---

<a id="record-3c9ebc4d9311e97d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2030`

## PR #226 — Retrait des trois entrées Render planes *_Test : PASS matériel CYD (22 octobre 2026)

**Code exactement présenté au test matériel, firmware normal `esp32-cyd` : `ba758095e82e594c232c410f737e005ccae518fc`**, branche `agent/esp32-retire-legacy-plane-test-abi`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), créée depuis le **main mergé** `a7bfffca4f13abd4cbdf5844615ab5559930fb30` (merge PR #225). [CI push #39686642437 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686642437) et [CI PR #39686742624 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686742624), trois builds/contrôles d'exports verts. Budgets statiques inchangés : **normal RAM 49 536 B / flash 825 497 B**, **bringup 49 688 / 846 301 B**, **trace 49 584 / 842 265 B**. Ces nombres ne sont pas les mesures du heap pendant le jeu.

**Frontière retirée sans remplacer le rendu** : `Render_renderFloorAndCeilingBG_Test`, `Render_drawPlane_Test`, `Render_spanPlane_Test`, auparavant de simples stubs de refus côté production `ESP32/src/esp_legacy_render_reject.c`, n'ont désormais **ni provider ni déclaration ESP32**. Leurs prototypes dans `src/Render.h` sont sous `#ifndef DOOMRPG_ESP32` ; leurs vrais corps dans `src/Render.c` restent l'oracle desktop non compilé sur CYD. L'ancien pipeline `mediaTexels` monolithique est interdit ; le rendu natif des plans BSP, son PAK, les géométries/événements, le framebuffer partagé, le RNG, les inputs et le gameplay n'ont pas été modifiés. Nouveau test `ESP32/test/native_render_plane_test_retirement_host.py`, intégré à la CI : absence de ces trois noms dans tous les sources/headers natifs (commentaires et chaînes ignorés), préservation des corps desktop et prototypes conditionnels. **Ce test host a PASS** ; la validation du comportement provient des logs Serial ci-dessous.

**Témoins matériel transmis pour ce jalon** :
- **BOOT/PAK** : vrai classic CYD ESP32-D0WD-V3, 4 MB flash, **PSRAM=0**, écran physique 320×240, logique **160×120 RGB565 / 38 400 B** partagé, SD **240 MiB**, PAK **241 entrées**. `Render=1532 / Game=0 / Canvas=44`, `DOOMCANVASBRIDGE exports=0`. Palette **3280 entrées / 6560 B**, `RENDERSTART result=1 used=6576 heap8=163300`. Mappings directs `mappings.bin=8392`, payload **8376 B**, `EspLegacyMappings_load result=1`, `heap8=154860 largest8=110580`, scratch=framebuffer.
- **MENU/INTRO** : MENU_MAIN `frame=0f2c9fc3`, carte START armée `fec57f30`, `MAINMENU Runtime cleanup gained=8440` et champs `shapeData/mediaTexels/nodes/lines/mapSprites=NULL`. Player fresh `FNV=e745fce9`. Première frame intro `ade0195d`; séquence tactile jusqu'à `FINAL-CONTINUE` ; `INTRODISP recovered=34056`, FNV du framebuffer conservé `c0700aa8->c0700aa8`.
- **Entrance** : `/intro.bsp` **21823 B / CRC `623f34e4`**, `MAPRT arenaBytes=14095 arenaFNV=c3882516`, première frame `71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`. `RAMBUDGET HEADROOM_OK`, `shapeData=0 mediaTexels=0`. Navigation, rotations `64→128→64→0→64`, trajet `904→872→840→839→838→837→836` et après la porte jusqu'à `738`. Deux Armor Shards ramassés `armor 0→4→8`, porte **ligne 275**, `DOOR_OK`, animation d'ouverture **4 frames** puis fermeture différée `HOLD→RELEASE→POST-MONSTER-COMPLETE` sans échec visible.
- **Dialogue natif** : déplacement `770→738`, `MOVEEVENT WORLD-READY opcode26/event79`, `DIALOG OPEN` (113 octets / 7 lignes / no-back) ; touch `FASTFORWARD→PAGE→FASTFORWARD→CLOSE`, `packClosed=yes`, reprise `DIALOGCHAIN RESUME state=1 mutation=1` puis ramassage Sm Medkit. **Cela augmente le périmètre observé au-delà du parcours minimum**, sans constituer un test des autres familles de scripts.
- **Mémoire/EXIT** : relevés `ALIVE` gameplay **heap8=113768 largest8=86004** à 13, 18 et 23 s (dialogue ensuite : `112624` durant l'owner lazy). HUB Inventory → System → EXIT double confirmation, `saveWrite=no`; `DIALOGCHAIN OWNER-RELEASE journal=1128 ... activeAtTeardown=1 ... recovered=1144 owner=none` ; `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, puis `MAINMENU Runtime cleanup gained=0`. `SYSEXIT MENU-READY frame=0f2c9fc3 session=off resident=empty`; `ALIVE heap8=159704 largest8=110580` identique à 33, 38, 43, 48 s.

**Interprétation stricte** : `activeAtTeardown=1` est le marqueur du journal de rollback encore actif au moment de `EspNativeGameplayEventChain_reset()`, **pas** celui d'une fenêtre dialog toujours ouverte ; la destruction de session l'abandonne et libère l'owner, conformément au code. Pas de preuve de fuite dans les fenêtres fournies, mais pas de certification des branches de rollback après échec de présentation. `NATIVEFRAME BOUNDARY-INLINE` est un fallback préexistant ; RNG/FNV des frames de cache non canoniques ne sont pas des invariants cross-boot. **PASS matériel ciblé BOOT→START→INTRO→Entrance→pickups/porte/dialogue→EXIT**, pas de LOAD V11, SAVE écrit, combat, reboot, plusieurs sessions, ni fatal `DoomRPG_FreeAppData`. **Le SHA de code `ba758095` est gelé ; clôture uniquement docs-only après PASS, pas de merge automatique.**

---




---

<a id="record-92e0643e7ec30eaa"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2064`

## PR #225 — Suppression ABI Render_setGrayPalettes : PASS matériel CYD (21 octobre 2026)

**Code normal `esp32-cyd` exactement testé : `3acd358e15a13430e8aa991f2797da73d75ac91f`**, sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225) ; base main inchangée `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39677462114 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677462114), [CI PR #39677472767 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677472767). Budgets statiques : **normal RAM 49 536 B / flash 825 509 B**, bringup **49 688 / 846 317 B**, trace **49 584 / 842 261 B**.

**Retrait** : `Render_setGrayPalettes(Render_t*)` n'est plus défini ni déclaré côté ESP32 ; la fonction desktop de référence subsiste sous `#ifndef DOOMRPG_ESP32`. Aucun appelant natif dans `ESP32/src` ni `ESP32/include` selon test de régression dédié (sources C/C++ et headers, commentaires/chaînes exclus). Fonction legacy supprimée sans remplacement : elle mutait directement palettes et, côté desktop, plans de texture, contraire à l'ownership compact du port. FNV du corps legacy de référence **`6ff4291e`** préservé dans le test ; aucun nouveau chemin grayscale, allocations natives, map-wide textures, ZIP runtime, RNG ou gameplay.

**Serial exact reçu pour ce SHA** :
- **BOOT normal** ESP32-D0WD-V3, 4 MB flash, **PSRAM 0**, SD 240 MiB, PAK **241 entrées**, `palettes.bin` **6564 B**, palette `entries=3280 bytes=6560`, framebuffer partagé `160x120 RGB565` **38 400 B**, `RENDERSTART result=1 used=6576 heap8=169876->163300`, mappings PAK **8376 B** ; `Game=0`, `DOOMCANVASBRIDGE exports=0`.
- **MENU_MAIN** `frame=0f2c9fc3`, `ALIVE heap8=154860 largest8=110580` constant aux relevés 5–45 s puis 180 s ; `MAINSTART` armé `fec57f30`, `[MAINMENU] Runtime cleanup heap8=154860->163300 gained=8440`, `shapeData/mediaTexels/nodes/lines/mapSprites/mappings=NULL`.
- **INTRO** FNV première frame **`ade0195d`** ; touche semantic reveal/more/continue, `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE` ; `INTRODISP recovered=34056`, framebuffer inchangé pendant dispose.
- **MAP_INTRO** `/intro.bsp` CRC **`623f34e4`**, arena **14 095 B / FNV `c3882516`**, `FIRST_FRAME=71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY` ; déplacement `904→872→840`, rotation `64→128`, MOVE `840→839→838` ; `PLAYERRES` armure **0→4→8**. `ACTIONENGINE` SELECT `NOTHING_TO_USE` fail-closed sans mutation, puis porte **ligne 275** `DOORANIM frames=4`, `DOOR_OK`. Les `ALIVE` gameplay transmis donnent `heap8=113768 largest8=86004`, invariant `shapeData=0 mediaTexels=0` aux frontières.
- **EXIT** HUB System double confirmation, `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, cleanup MENU `gained=0`, FNV menu final **`0f2c9fc3`** ; `ALIVE heap8=159704 largest8=110580` répétées après EXIT.

**Interprétation prudente** : le `LARGE-LEARN-HOT` durant la préparation du cache et les FNV variables des frames cache intermédiaires ne démontrent pas de régression : le chargement et la présentation finaux aboutissent ; la première frame de référence et MENU_MAIN gardent leurs FNV historiques. Le `NATIVEFRAME BOUNDARY-INLINE` est un fallback préexistant. Le FNV RNG change naturellement selon la graine de boot ; pas de preuve de divergence. **PASS de non-régression BOOT→START→intro→Entrée→pickups/porte→SYS EXIT**, pas de nouveau LOAD/SAVE, combat, fatal `DoomRPG_FreeAppData`, ni garantie générale sur toutes les cartes/couleurs. Le SHA `3acd358e` est gelé comme frontière hardware ; documentation post-test **docs-only**, tout changement code ultérieur doit repasser CI et CYD. Pas de merge dans main.

---




---

<a id="record-05dd49a74b2a0806"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2081`

## PR #225 — Retrait Render_loadPalettes ABI : PASS matériel BOOT → START → EXIT (21 octobre 2026)

**Code exactement flashé/testé sur classic CYD, `esp32-cyd` normal : `2080e250a0c60d81d3304988d8c89ea9fd328f7b`** ; branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), main de base `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39675709558 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675709558), [CI PR #39675715983 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675715983). Builds normal **49 536 B RAM / 825 517 B flash**, bringup **49 688 / 846 321 B**, trace **49 584 / 842 269 B**. 4 096 cycles du vrai C loader palettes avec remplacement, couleur RGB565 et delta mémoire, corps historique normalisé FNV **`3573ad2c`** ; test initialiseur Render préservé FNV **`f6343a76`**.

**Frontière retirée** : `Render_loadPalettes(Render_t*)` n'est plus exposé côté ESP32. Son corps exact est devenu `static EspNativeRenderStartup_loadPalettes(Render_t*)` dans `render_startup_bridge.c`, et `EspNativeRenderStartup_initialize` appelle ce propriétaire privé. Déclaration desktop gardée sous `#ifndef DOOMRPG_ESP32` ; conversion via `Render_make565RGB` inchangée. Pas de modification de la source native PAK, du `PlatformVideo` partagé, des arènes, du RNG ou du gameplay.

**Preuves Serial sur le vrai CYD** : 
- **Boot complet** : ESP32-D0WD-V3, 4MB flash, **PSRAM=0** ; SD 240MiB, PAK indexé **241 entrées**, `/sintable.bin=1024 B`, `/palettes.bin=6564 B` par PAK ; `[RENDER] palettes loaded: entries=3280 bytes=6560`. Shared framebuffer **160×120 RGB565 / 38 400 B**, `ptr=0x3ffca054`, pitch=320 ; `RENDERSTART result=1 used=6576 heap8=169876->163300` ; mappings **8376 B** puis `heap8=154860`. `DOOMCANVASBRIDGE exports=0`, `Game=0`, objets desktop lourds absents.
- **Menu stable** : `MAINBOOT READY`, FNV final **`0f2c9fc3`**, `[ALIVE] heap8=154860 largest8=110580` à 5s, 10s, 120s, 125s, sans dérive observée. L'armement du bouton START préserve la frame attendue `fec57f30`.
- **START / intro** : `[MAINMENU] Runtime cleanup heap8=154860->163300 gained=8440`, tous les champs legacy `shapeData/mediaTexels/nodes/lines/mapSprites/mappings=NULL` ; player FNV `e745fce9`; intro première frame FNV **`ade0195d`**, `FINAL-TEXT-PRESENTED` → `FINAL-CONTINUE`, `INTRODISP recovered=34056` et FNV inchangé entre début et fin de disposal (la valeur de frame avant disposal dépend de l'horloge et des taps).
- **MAP_INTRO Entrance** : `/intro.bsp` CRC **`623f34e4`**, arena **14095 B / `c3882516`**, `ENGINESESSION FIRST_FRAME frame=71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`. MOVE **904→872→840**, TURN **64→128**, MOVE **840→839→838**, `PLAYERRES COMMIT` armure **0→4→8** ; HUD 30/30 ; `shapeData=mediaTexels=0` aux frontières. `NATIVEFRAME BOUNDARY-INLINE` ponctuel déjà connu, pas un incident créé par ce jalon.
- **SYS EXIT** : HUB System, confirmation double `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, `[MAINMENU] Runtime cleanup gained=0` (slots déjà libérés) ; frame MENU_MAIN identique **`0f2c9fc3`** ; `[ALIVE] heap8=159704 largest8=110580` après retour. Pendant gameplay, `ALIVE heap8=113768 largest8=86004` ; stabilité sur les relevés fournis.

**Limites de la preuve** : PASS matériel de non-régression **palette startup + affichage menu/intro/monde + pickups + EXIT**. Le test n'inclut **pas de LOAD après EXIT**, de SAVE écrit, de combat, de reboot après sauvegarde ni d'appel du destructeur fatal `DoomRPG_FreeAppData`. Ne pas extrapoler cette validation aux autres jalons de code. SHA `2080e250` **gelé après PASS** ; seuls des commits documentaires sont permis pour sa clôture, un nouveau changement de code nécessitera sa propre CI et son test matériel. Pas de merge automatique.

---




---

<a id="record-3ba1bd75402b4513"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2098`

## PR #225 — Render_freeRuntime 1→0 : PASS matériel CYD avec deux EXIT (21 octobre 2026)

**Dernier code effectivement validé sur le classic CYD, environnement normal `esp32-cyd` : `3b551a6d0c17f28b392fe04675f5f428b4d545a8`**, sur [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), branche `agent/esp32-retire-render-free-abi` issue de main `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39650761704 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650761704), [CI PR #39650771777 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650771777). Budgets statiques inchangés : **normal 49 536 B RAM / 825 529 B flash**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**.

**Frontière native et correction d'ownership** : l'ancienne ABI `Render_freeRuntime` ne doit plus être liée côté ESP32 ; le corps de cleanup des seuls champs compatibilité `Render` (ordre des frees/NULL inchangé) est désormais `EspNativeRenderRuntime_releaseCompatibility(Render_t*)` dans `render_startup_bridge.c`, déclarée côté ESP32 dans `esp_render_startup_bridge.h`. Deux appelants **réels** sont conservés : `DoomRPG_esp32ReleaseMainMenuMemory` à START et `EspNativeEngineRoot_releaseRender` au teardown fatal. La première tentative strict-root (`4b6c93d`) a été rejetée par CI parce qu'elle ignorait START, puis corrigée. Tests C : **4096 cycles du vrai nettoyage START** et gardes d'échec, **4096 cycles du vrai destructeur** (framebuffers shared/owned, full/partial, freePtr), empreintes normalisées `Render_freeRuntime=8042d34c` et `Render_free=7e988863`. Les allocations natives de map, le framebuffer PlatformVideo et les overlays restent indépendants. Aucun retour aux ZIP, gros `shapeData` ou `mediaTexels`.

**Preuves Serial de ce nouveau SHA (ne pas confondre avec le PASS antérieur de `dfd77e6`)** :
- **START** : MENU_MAIN sélectionné `fec57f30`; `[MAINMENU] Runtime cleanup ... heap8=154860->163300 gained=8440 largest8=110580->110580`, `nodes/lines/mapSprites/mappings/shapeData/mediaTexels=0x0`. L'intro `ST_INTRO` présente FNV `ade0195d`, séquence complète jusqu'à `FINAL-CONTINUE`; `INTRODISP recovered=34056` sans modifier le framebuffer retenu.
- **Entrée nouvelle partie** : `/intro.bsp` CRC `623f34e4`; `MAPRT arenaBytes=14095 arenaFNV=c3882516`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`, `shapeData=0 mediaTexels=0`. MOVE `904→872→840`, TURN `64→128`, MOVE `840→839→838`; Armor Shards `0→4→8` avec mutations et messages locaux bornés.
- **Premier EXIT** : HUB System EXIT double-confirmé `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, cleanup MAINMENU `gained=0`, retour MENU_MAIN FNV `0f2c9fc3`; `ALIVE heap8=159704 largest8=110580`.
- **LOAD réel après EXIT** : `SAVESLOTS MAIN-OPEN`, page 2, slot07 confirmé, SAVE **V11 5604 B** ; `NATIVESAVE LOAD world=...restored-exact` (resources, scripts, lignes, transformations, automap, 30 monstres, topology, position, activation, drops), `MONSTERSTATE RESTORE rngCalls=0`, `MONSTERACT RESTORE activeCount=22`, `MAPFLASH REUSE HIT`, `RESUME-VISIBLE/READY`. Un relevé `ALIVE heap8=138888` intervient **pendant** la reprise, avant la réallocation du cache ; ne pas le comparer à un heap steady-state.
- **Gameplay sauvegardé** : PASS_TURN, MOVE `310→278→246`, strafe `246→245`, SELECT porte160 (`DOORANIM` 4 frames, `DOOR_OK`) ; MOVE `245→213→181`, activation sprites6/7 **22→24**. `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT sprite7` : joueur HP **30→27**, armure **10→8**, RNG rollback pendant probe puis commit, `DAMAGECUE DONE delayed=no` et `VIEWFLASH EXPIRE`. Pas de tir du joueur dans ces **nouveaux** logs (ce tir était vérifié sur le SHA antérieur).
- **Deuxième EXIT** : HUB System EXIT double-confirmé sans écriture SAVE, `RESIDENTRESET released=18008 empty=1`, `[MAINMENU] Runtime cleanup ... gained=0`, retour FNV `0f2c9fc3`; `ALIVE heap8=159704 largest8=110580`. Durant jeu frais et LOAD : `ALIVE heap=179012 heap8=113768 largest8=86004` répété, sans dérive observée sur les fenêtres transmises.

**Portée de validation** : **PASS matériel de non-régression des deux appelants en pratique pour START** et des transitions normal START/EXIT/LOAD/EXIT, plus combat ; l'appel à la fonction de cleanup depuis le **teardown fatal** n'est pas exécuté matériellement, seulement testé en vrai C hôte. `SYS EXIT` correspond au reset de session et au cleanup des slots, pas à `DoomRPG_FreeAppData`. Pas de SAVE neuf, reboot, mort joueur, fatal teardown, mesure de fuite hors fenêtres, ni vérification visuelle pixel indépendante. Le code `3b551a6` est **gelé après hardware PASS** ; commits de clôture documentaire **docs-only**. Aucune modification du code ne peut hériter automatiquement de ce PASS.

---




---

<a id="record-53ea66821b5b0660"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2154`

## PR #224 — Render_startup privé + correctif HUD sur premier LOAD après EXIT : PASS CYD ciblé (20 octobre 2026)

**Code normal `esp32-cyd` testé sur classic CYD : `0686740c1361068f3c96d05eab95e4713b37aa49`** ([PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), `agent/esp32-retire-render-startup-abi`, base exacte main fusionné `6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`). [CI push #39343404155 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343404155), [CI PR #39343408609 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343408609), tests hôte C (4096 cycles startup + cinq chemins d'échec, 4096 cycles non-world EXIT/LOAD/BACK avec échec physical present, vrai compositeur de dégâts avec cas facing.dirty), trois builds normal/bringup/trace et audits ELF. **RAM statique normale 49 536 B / flash utilisé CI 825 537 B**, bringup **49 688/846 333 B**, trace **49 584/842 281 B**. Le log de flash local indique `Wrote 825920 bytes ... Hash ... verified` : longueur du firmware écrit distincte de l'occupation `Flash used` calculée par PlatformIO.

**Frontière Render native permanente** : `Render_startup` ne reste plus exporté ni déclaré pour ESP32 ; son unique implémentation native devient `static EspNativeRenderStartup_initialize` dans `esp_native_render_startup` propriétaire (fichier `render_startup_bridge.c`), appelée exclusivement par `EspRenderStartupBridge_start`. Le corps C est conservé à l'identique hors nom/static, FNV normalisé **`f6343a76`** ; lecture PAK de `sintable.bin`, `palettes.bin`, pitch 320, framebuffer unique RGB565 **38 400 B**, erreurs fail-closed et allocations sont inchangés. Les lignes Serial `[RENDERSTART] OWNER api=Render_startup` / `Render_startup result=1` restent des **libellés historiques**, pas des symboles ABI.

**Bug UI reproduit avant ce correctif, puis résolu sur le CYD :** après `SYS EXIT`, le **premier** affichage du sélecteur MENU_MAIN `Load Game` montrait la barre supérieure grise du gameplay ; BACK puis LOAD supprimait le défaut. Cause vérifiée dans le code : `EspNativeResidentGameplay_reset` réinitialise `EspNativeGameplayFacingLabel` avec `facing.dirty=1`. Le sélecteur efface pourtant les **160×120** pixels, mais le wrapper ActionEngine présentait ensuite `paintFeedback(NONE)` et retuilait `k.bmp` sur les 20 pixels supérieurs (et consommait `dirty`). Le correctif final `98f748b0`, suivi de commits **test-only** `39d075ac` et `0686740c`, fait court-circuiter la composition HUD à `__real_Esp32PlatformVideo_present()` tant que `EspNativeResidentGameplay_isActive()==0`. Les écrans MENU_MAIN, INTRO, SAVESLOTS et transition ne sont plus possédés par le feedback gameplay ; monde actif, animations, RNG et tours ne changent pas. **Le propriétaire d'un écran, non le peintre LOAD, porte la correction.**

**Preuves utilisateur sur le firmware normal final (code gelé `0686740c`) :**
- **Boot** : ESP32-D0WD-V3 240 MHz, flash 4 MB, PSRAM=0 ; Canvas 44 B, Game=0, Render 1532 B, `[RENDERCORE] SETUP ...160x80@0,20 arrays=1280B`, `[RENDERSTART] Render_startup result=1 used=6576`, palettes 3280 entrées, mappings 8376 B, `[LAYOUT] READY`; MENU_MAIN FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580` répétables à 5/10/15 s.
- **START → Entrance** : intro premier framebuffer **`ade0195d`**, `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE`, `INTRODISP recovered=34056` ; `/intro.bsp` CRC **`623f34e4`**, runtime compact **14 095 B / FNV `c3882516`**, `shapeData=0` et `mediaTexels=0`. Première exécution FLASH MAP `REUSE MISS cachedMap=2` puis copie interne complète **`buildUs=14665621`** (~14,67 s), empreintes index/payload vérifiées ; c'est une reconstruction ponctuelle du cache flash, pas une latence par action du gameplay. Entrée gameplay `[ENGINESESSION] FRESH-VISIBLE/READY`. RAM en gameplay `heap=179012 heap8=113768 largest8=86004` stable sur plusieurs `ALIVE`.
- **World / EXIT** : mouvements `904→872→840→839`, rotation `64→128`, ramassage Armor Shard `0→4`, HUB→System→EXIT confirmé `saveWrite=no`. `[RESIDENTRESET] ... released=18008 ... empty=1` et retour MENU_MAIN FNV canonique **`0f2c9fc3`**, `heap8=159704 largest8=110580`.
- **Scénario régression exactement défaillant précédemment** : *sur le premier* MENU_MAIN LOAD, `[MENUTOUCH] CONFIRM-PASS item=1` → `[SAVESLOTS] MAIN-OPEN slots=10 pages=2`, le testeur confirme **« plus de barre grise supérieur.. niquel »**, heap menu constant `heap8=159704 largest8=110580` aux relevés ~89/94 s. **PASS matériel visuel ciblé.**

**Précision de portée** : ce **nouveau** SHA n'a pas encore de trace BACK→LOAD, OPTIONS, chargement effectif d'un slot V11 ni combats ; ces trajets ont été éprouvés **sur le premier code `82b08e4d2faeab01f6289b2906ea3bd09c4e8fa1` avant la correction de composition**, pas sur `0686740c`. Ne pas fusionner les observations de SHA. Pas de SAVE nouveau, mort joueur, reboot ni fatal teardown. `NATIVEFRAME BOUNDARY-INLINE` sur rotation est un fallback borné déjà connu. L'utilisateur perçoit toujours ~300–400 ms de temps mort hors combat depuis les animations : **ce jalon ne résout pas la réactivité**, suivi distinct d'input/service. Le SHA n'est pas imprimé dans les logs ; l'identité du firmware repose sur le flash communiqué et le HEAD de branche. **Code gelé après PASS, clôture documentaire exclusivement ; pas de merge automatique.**

---




---

<a id="record-b58959fb89648cbe"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2172`

## PR #223 — retrait de Render_setup : PASS matériel CYD ciblé (20 octobre 2026)

**Nouveau dernier code matériellement éprouvé sur `esp32-cyd` normal : `eb93bf2fefe3aa48cd87b933648d3a84c78f9743`**, branche `agent/esp32-retire-final-canvas-free-abi`, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base main exacte `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. [CI push #39338723652 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338723652), [CI PR #39338727944 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338727944) : tests host C/Python, builds normal/bringup/trace et audits ELF. Budget statique firmware normal **49 536 B RAM / 825 525 B flash** (−56 B contre `Render_init` déjà retiré), bringup **49 688/846 333 B**, trace **49 584/842 285 B**. Le log de flash local indique une écriture vérifiée de 825 904 B (taille du binaire chargé, distincte de l'attribution `Flash used` CI).

**Changement uniquement de frontière** : l'appel et le symbole ESP32 `Render_setup` ont disparu ; son corps fonctionnel, conservé sans modification hors `static` + nouveau nom, vit dans `engine_stubs.c` en `EspNativeEngineLayout_setupRender`, appelé une fois par `EspNativeEngineLayout_startupCanvas`. Fingerprint corps normalisé **`ec9d1151`** ; test du vrai C hôte sur **4096** cycles dimensions 160×80 paires/impaires, réinitialisation et **trois** échecs d'allocation. Les trois tableaux largeur160 (`ceilingColor`, `floorColor`, `columnScale`) conservent **1280 B** utiles ; hauteur impaire arrondie comme avant, frees/erreurs préservés. Le fingerprint source Canvas layout normalisé reste **`9166e429`**. Aucun changement `Render_startup`, palettes, mappings, RAM du framebuffer, PAK, RNG, gameplay, sauvegardes, moteur de rendu.

**Preuves Serial sur classic CYD ESP32-D0WD-V3, 4 MB flash / PSRAM 0 :**
- **Boot/layout** : `[RENDERCORE] INIT ... bytes=1532`, `[CORE] Render used=1548`, Canvas `exports=0/nativeText=1/bytes=44`, `Game used=0`, `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=1280B`, `[LAYOUT] READY ...`, `[RENDERSTART] Render_startup result=1`, framebuffer logique `160x120 RGB565/38400B` ; menu FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580` identiques à 5, 10, 15 et 40 secondes.
- **START/intro/fresh** : première frame intro FNV **`ade0195d`**, FINAL-CONTINUE, disposer **34 056 B**, `/intro.bsp` CRC **`623f34e4`** ; arena compact **14 095 B, FNV `c3882516`** ; `ENGINESESSION FRESH-VISIBLE/READY`, zéro `shapeData/mediaTexels`. Mouvements `904→872→840→839→838`, pickup Armor Shard `0→4→8`, porte275 ouverte/animée, HUD/HUB OK. `ALIVE heap8=113768 largest8=86004` à 53, 59, 64 s.
- **EXIT** : HUB SYS confirme `saveWrite=no`, `[RESIDENTRESET] ... released=18008 ... empty=1` ; retour menu frame **`0f2c9fc3`**, `heap8=159704 largest8=110580` aux relevés à 69/74 s.
- **LOAD réel** : page2, slot07 **V11 / 5 604 B** ; `NATIVESAVE LOAD ... world=...restored-exact` (ressources, scripts, lignes/textures, suppressions, crates, automap, 30 monstres, topo/positions/activation/drops). `MONSTERSTATE RESTORE rngCalls=0` ; `RESUME-VISIBLE`, `shapeData/mediaTexels=0`. `MONSTERACT` **22→24** après porte160 ; déambulation, STRAFE, porte held-closed pendant le tour monstre, puis `DOORANIM POST-MONSTER-COMPLETE`.
- **Combats réels** : sprite7 `MONSTERRETAL COMMIT HP30→27 armor10→8` ; sprite6 plusieurs ripostes `MISS-COMMIT` avec RNG avancé ; Pistol sprite6 **hp8→2→0**, munitions 38→37→36 et GIBFX ; Pistol sprite7 **hp6→3**, puis Axe `weapon=0` **hp3→0**, `MONSTERDROP COMMIT slot5 type6 subtype1 visible=1`, GIBFX. Sprite7 riposte ensuite `HP27→24 armor12→10`. `ALIVE heap=179012 heap8=113768 largest8=86004` stables sur les échantillons 104, 109, 114, 119, 124, 129, 134, 139 et 144 s après la reprise.
- **Observation utilisateur / fluidité (non causée ni corrigée par ce retrait d'ABI)** : sensation de perte de nervosité depuis les animations, taps répétés. Les logs attestent `[RESIDENTGAMEPLAY] COMBAT-INPUT-BLOCK tap=8/9 ... queued=no` pendant une animation d'attaque monstre, `[MONSTERATKVIS] phaseMs=500`, frames de déplacement axial ~104–127 ms et rotations ×2 ~220–252 ms ; `[DAMAGECUE] DONE ... delayed=yes` avec gap 608 ms puis 349 ms sur certaines cues. Les taps bloqués en combat sont **explicitement abandonnés**, pas conservés pour exécution. Un `MENUTOUCH MISS hit=-1` est un toucher hors carte, à distinguer. La stabilité des ressources ne garantit pas la réactivité. **Suivi requis ultérieur** : analyser la politique d'admission pendant les animations/retaliations et définir, si sémantiquement sûr, un éventuel petit tampon borné (pas de double-tour/replay de tir, pas de mutation ni de RNG avant la clôture du tour). Ne pas masquer ces pertes en supprimant les logs ni optimiser `PlatformVideo_present` prématurément.

**Couverture/limites** : ces logs ne testent ni SAVE nouveau, ni mort joueur, ni reboot, ni teardown fatal du root, ni EXIT après LOAD ; pas de preuve universelle d'absence de fuite. Le SHA n'est pas imprimé en Serial ; attribution par le firmware utilisateur testé. `NATIVEFRAME BOUNDARY-INLINE` deux fois pendant START est un fallback borné déjà antérieur, non échec du setup. **Clôture du code `eb93bf2` = PASS matériel ciblé, code gelé, documentation seulement ; ne pas propager ce PASS à un code ultérieur.** Aucun merge automatique.

---




---

<a id="record-1b1987770204567f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2190`

## PR #223 — retrait du constructeur Render_init : PASS CYD (20 octobre 2026)

**Dernier code réellement validé sur le classic CYD, profil normal `esp32-cyd`** : `19f52749b18cf60cc14ecbacd2a32e4756aac2b1`, sur `agent/esp32-retire-final-canvas-free-abi`, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base exacte de `main` `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. Commit initial code `f97d16eac8895b95f84c5096529cfe6d7071ca8f`, correctif **uniquement de borne du test Canvas** `19f52749`. [CI push #39336850874 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336850874) et [CI PR #39336855926 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336855926) : host C/Python, trois builds, audit ELF et compilations. **RAM statique normal 49 536 B / flash 825 581 B** (−28 B par rapport au jalon Canvas-only 825 609 B) ; bringup **49 688/846 393 B**, trace **49 584/842 333 B**.

**Frontière et parité** : `Render_init` n'est plus un appel/export ESP32 ; son corps exact, initialisation incluant NULL/stockage fourni/OOM et zéro complet du `Render_t`, est déplacé sous le root natif `EspNativeEngineRoot_initRender` (`static` dans `engine_stubs.c`). FNV source normalisée **`884791fe`** ; vrai corps compilé en test host 4096 cycles d'allocation et de stockage fourni et simulation OOM. Le constructeur Canvas conserve le FNV **`b621a796`**. Les fonctions `Render_setup`, `Render_startup`, `Render_free`, le framebuffer partagé, palettes, mappings et rendu n'ont pas changé. `Render_t=1532 B` normal, `Game=0`, `DoomCanvas=44 B`.

**Preuves Serial du nouveau SHA** :
- **Boot et menu** : `[DOOMCANVASBRIDGE] INIT exports=0 nativeText=1 desktopTU=no bytes=44`, `Render_init` reste une **chaîne diagnostique**, pas un appel au symbole retiré ; `[RENDERCORE] INIT ... bytes=1532` / `[CORE] Render used=1548`; `CORE READY ... heap used=2500`, HUD `160x80@0,20`, framebuffer logique `160x120`, `Render_startup result=1`. Menu FNV **`0f2c9fc3`** et `heap8=154860 largest8=110580` stables aux ALIVE 5/10/55/60 secondes.
- **START→intro→Entrance** : `MAINSTART shapeData=0x0 mediaTexels=0x0`, PlayerState neuf 52 B, intro première frame **`ade0195d`**, `FINAL-TEXT-PRESENTED`/`FINAL-CONTINUE`, `INTRODISP recovered=34056` avec intro `heap8=129244 largest8=98292` ; `/intro.bsp` CRC **`623f34e4`**, native arena **14 095 B / FNV `c3882516`** ; `ENGINESESSION FRESH-VISIBLE/READY`, `shapeData/mediaTexels=0`. Moves `904→872→840→839→838`, deux Armor Shards `armor=0→4→8`, rotation et HUB. ALIVE fresh 71 530/76 533/81 536 ms : **`heap8=113768 largest8=86004`** constants.
- **EXIT / LOAD exact** : HUB SYS → EXIT confirmé `saveWrite=no`, `RESIDENTRESET released=18008 empty=1` ; menu FNV restauré **`0f2c9fc3`**, `heap8=159704 largest8=110580`. MENU_MAIN Load page 2 → slot07, **V11 / 5 604 B** valide ; `NATIVESAVE LOAD ... world=...restored-exact` avec ressources/scripts/lignes/crates/automap/états monstres/topologie/positions/activation/drops ; `MAINLOAD state=3 intro=skipped`, 30 monstres, 22 actifs, `MONSTERSTATE RESTORE rngCalls=0`, `ENGINESESSION RESUME-VISIBLE/READY`, `shapeData/mediaTexels=0`. ALIVE à 128 087, 133 091, 138 129, 143 131, 148 736, 153 810, 160 009, 165 105 et 170 204 ms : **`heap=179012 heap8=113768 largest8=86004`** invariants.
- **Gameplay repris réel** : MOVE `310→278→246`, STRAFE `246→245`, ouverture porte160 (`DOORANIM COMPLETE`), activation ennemis **22→24**, mouvement `245→213→181→180`, fermeture de porte tenue durant riposte puis `DOORANIM POST-MONSTER-COMPLETE`. Player pickup Armor Shard `10→14`. Monstre sprite7 `MONSTERRETAL MISS-COMMIT` (RNG validé, joueur inchangé), sprite6 `MONSTERRETAL COMMIT` deux fois `HP30→28→26`, `armor14→12→10`, `DAMAGECUE DONE`. Deux tirs Pistol contre sprite6 : `hp8→2→0`, `ammo38→37→36`, mort et `GIBFX` peint puis expiré ; tir contre sprite7 `hp6→3`, `ammo36→35` puis riposte esquivée. `MONSTERACTIVESEQ COMPLETE` jusqu'au tour 10, pas d'échec gameplay.
- **Limites** : le `[NATIVEFRAME] BOUNDARY-INLINE` ponctuel après une rotation est un fallback borné antérieur, pas une panne liée au constructeur. Ce test n'a pas exercé SAVE neuf, mort joueur, fatal root cleanup, reboot ni sortie après LOAD ; heap stable sur les fenêtres observées, pas preuve d'absence universelle de fuite ; aucun SHA inscrit dans Serial, attribution fondée sur le firmware flashé déclaré.

**Clôture** : **PASS physique ciblé du code `19f52749b18cf60cc14ecbacd2a32e4756aac2b1`** ; ce SHA doit rester gelé, clôture documentaire uniquement. La poursuite sur cette branche est autorisée mais constitue un **nouveau jalon de code**, avec sa propre CI puis un nouveau PASS matériel obligatoire. Ne pas merger main automatiquement.

---




---

<a id="record-1fa370afd558510e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3055`

## Renderer mural compact : frontiere 2048 resolue inline — CI + PASS materiel cible (15 octobre 2026)

**Base post-merge PR #214 :** `main c5384c7664f062a64b0e7ed3c928b2dcde8cd89b`.
Branche `agent/esp32-wall-boundary-inline` ; **firmware reel teste :
`a71ed3c4cb0b12e2a0ad6ab2e06292637bbb39d5`** ; [PR #215](https://github.com/Kharn27/DoomRPG-RE/pull/215).
Le sampler d'`esp_native_first_frame.c` peut encore produire un indice
2048 pour une texture murale 64x64 / 2048 B. La lecture contigue
historique utilisait un octet de la texture successeur, pas un clamp
sur 2047. Avant : `SPAN_OOB -> LEGACY_GUARD -> RETRY -> RECOVERED`,
avec abandon puis second rendu complet. Maintenant, quand
`packedIndex == 2048`, `prepareLegacyWallGuard(work, source)`
retrouve **le meme octet exact** dans mappings.bin/wtexels.bin
pendant la lease PAK deja ouverte, puis le span continue **sans
relancer le rendu**. Ownership BSS strict : 4 gardes au maximum,
16 B chacun, soit 64 B ; indice >2048, mapping absent/incoherent,
PACK ferme ou gardes epuisees : `SPAN_OOB` fail-closed. La fonction
de rendu n'a plus sa boucle de retry. Aucun `mediaTexels` / gros
buffer monolithique reinstalle.

**CI hote + compilations :** [push #38728936980 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38728936980),
[PR #38729192919 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38729192919).
`ESP32/test/native_wall_boundary_inline_host.py` extrait et compile
les vraies fonctions `prepareLegacyWallGuard` et
`sampleWallSpan` ; 2000 cas deterministes de nibble/pixel,
octet successeur reference 68 depuis offset 32768, source actual40
offset 20480 ; reuse sans lecture PAK supplementaire, violations
>=2049, garde pleine, mapping invalide et PACK ferme restent
bloquees sans peindre. Profil normal statique RAM **50976 B**,
Flash **809333 B** ; bringup **51120 / 829809 B** ; trace
**51016 / 825773 B**. Il s'agit d'un test de span, non de
parite de l'image complete.

**Preuve materielle utilisateur, firmware normal CYD :
PASS cible pour le cas reproduit.** Menu Load Game, slot07
V11 5604 B ; `/intro.bsp` CRC `623f34e4` et arena
`c3882516` ; restore exact monstres `8acca67c`,
topologie `ebca87dd`, positions `24bbd504`,
activation `6698ed80` (22 actifs). Trajet
`STRAFE_LEFT tile=310->309`, puis second passage
`STRAFE_RIGHT tile=308->309` : marqueurs recurrents
`[NATIVEFRAME] BOUNDARY-INLINE logical=15 actual=40
source=20480 successorActual=68 successorSource=32768 byte=11
owner=BSS bytes=16`. Aucun `RETRY`, `RECOVERED`,
`SPAN_OOB` non recupere ni `NATIVEFRAME FAILED` dans
les logs communiques. Animation porte line160 ouverte/fermee
(y compris fermeture differee apres tour), mouvement/rotation,
combat ennemis sprites6/7, riposte differee,
`rngRollback=yes`, `rngExact=yes`, critiques/gib,
drop `MONSTERDROP COMMIT`, pickup et PASS_TURN fonctionnels.
`[ALIVE] heap8=112328 largest8=86004` stables pendant
la session ; `shapeData=0x0 mediaTexels=0x0`.
Scratch rendu transitoire observe 2980 B contre 2960 B dans
le jalon precedent, sans baisse de la RAM libre residente observee.

**Limites :** le PASS concerne la frontiere effective index2048,
pas une preuve de parite pixel pour toutes les vues/textures,
ni un benchmark permettant d'affirmer un gain de FPS ou de temps.
Les incidents historiques figurant dans les milestones precedents
restent de vrais temoins du probleme *avant ce correctif* ;
ne pas les requalifier retrospectivement. Post-test : commits
documentation uniquement ; aucune nouvelle modification firmware
sans revalidation CYD. Jalon pret pour revue et merge manuel.






---

<a id="record-9556fe4ed89ecbbb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3560`

## Consolidation : retrait de Render.c généré — CI PASS (2026-10-14)

Nouvelle branche `agent/esp32-retire-generated-render` depuis main exact
`b9410482b67af3158c2095aa7eefaa26c3d0980d`. Audit **ELF renouvelé** dans
[`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md), avec CSV symboles de cette
base : Render.o normal **0 B lié**, bringup **7 fonctions / 776 B** ;
DoomRPG.o conserve **27 fonctions / 7 données nommées**, dont RNG et temps.
Ne pas supprimer celui-ci ni regrouper ses globals sans leurs contrats.

Premier lot : Render.c n'est plus généré/compilé dans aucun des deux profils ;
les sept géométries bringup passent au fichier natif existant. Build script
1 190→568 lignes ; 158 sources/152 headers conservés, aucun nouvel owner
production. SCons 215→214 commandes, 160→159 unités moteur, trois→deux copies
générées (DoomRPG.c et shim SDL packed). Desktop original src/Render.c intact,
référence des tests hôte seulement. Les ABI/helpers natifs et wraps
transactionnels restent ; les features desktop non possédées restent deferred.

Normal **50 976 B RAM / 809 573 B Flash**, neuf sections allouées **strictement
identiques** au main de cette base, bytes/adresses/flags/alignement/layout,
app descriptor compris. Ce n'est pas une identité de tout le .bin/digest ELF.
Bringup **51 128 / 830 061 B**, RAM inchangée,
−44 B Flash par rapport aux 830 105 B du main reconstruit. Pas de gain de
fluidité ni RAM production inventé ; pas d'identité du binaire bringup annoncée.

Tests nouveaux PASS local : attribution ELF/map/homonymes ; différentiel des
sept primitives contre référence, 10 000 cas seeded/quatre cardinaux, guards
colonnes et solid BG aux deux profils ; ASan/UBSan (LSan off sous ptrace).
La garde compiledb/map rejette l'ancienne base et accepte le retrait : elle
distingue les artefacts .pio résiduels des véritables sources admises.
Builds normal/bringup, **20 étapes hôte**, garde des exports retirés et garde
source/admission Render PASS local (Python local = python3). **CI distante
PASS** sur le code `0a1dd49e171760f61aaf01cd9e340525da75971c` :
[push 38541821965](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38541821965)
et [PR 38542095599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38542095599),
suite hôte, les deux builds et les deux gardes, dont compiledb/map régénérés
aux deux profils. [PR #211](https://github.com/Kharn27/DoomRPG-RE/pull/211)
ouverte, pas mergée. Clôture suivante docs-only. La comparaison des neuf
sections avec le main est locale, distincte de cette CI.
Les références desktop ne sont pas des inputs
firmware ; quatre tests parser/admission couvrent aussi l'objet résiduel et
la compilation database vide refusée.

Pas de reflash/PASS CYD demandé pour le normal chargé bit-identique. Aucun
nouveau PASS physique bringup, Render ABI, SD, RNG ou parité globale attribué.
Les anomalies post-LOAD/AI/feedback décrites ci-dessous restent ouvertes,
shapeData/mediaTexels NULL et backing `/DoomRPG-ESP32.pak` préservés. Aucune
modification du gameplay, de ses RNG/timers/journaux ou du format SAVE V11.
Suite : retirer DoomRPG.c par familles/lifetimes (utilitaires, assets/SDL, puis
clock/RNG/config/core), pas copier son monolithe dans un autre fichier.




---

<a id="record-d877080b655d64ec"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4062`

## Render solid background — REAL-CYD NON-REGRESSION PASS (2026-10-08)

Tested code SHA `0503b08b7bd89a7a50706f9d18cda51fd75679e0`; normal esp32-cyd CI [37790502396](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37790502396) **SUCCESS**. `Render_renderFloorAndCeilingSolidBG` is now defined by the permanent `esp_render_geometry_primitives.c`; generator keeps desktop/bringup source and checks exact legacy function parity. No extra allocator, backing store, or mutable world ownership.

Real classic CYD boot: Render/Game/Canvas = 1532/4/44 B; `shapeData=0x0 mediaTexels=0x0`, MAPRT `c3882516`, first gameplay frame `71ca7465`, cache SMALL-COLD `a9b263f5` and SMALL/LARGE-WARM `20c09fe4`. FORWARD midpoint, both TURN previews, crate transform and Armor Shard pickup, event 88 dialogue/opcode-19 resume, HUB pages and double-confirm SYS EXIT all worked. `[RESIDENTRESET] released=18008 ... empty=1`; final MENU_MAIN `522dc605`, heap8 `164184`, largest8 `110580`, `saveWrite=no checkpoint=unchanged`. These traces prove the **session non-regression only**; no direct invocation of the migrated solid BG function was instrumented, no LOAD or live-monster test, and no pixel-level equivalence proof beyond reported FNVs. Future Render changes need a separate CI and CYD PASS.


> Source de vérité : **main GitHub + code + logs Serial du vrai classic CYD**. État de référence au 8 octobre 2026, `main` : [`60d34d174bed0d4d4e13137f306070b5018c0fa9`](https://github.com/Kharn27/DoomRPG-RE/commit/60d34d174bed0d4d4e13137f306070b5018c0fa9). Les SHA ci-dessous décrivent des frontières testées, pas nécessairement des mesures du commit documentaire courant.




---

<a id="record-e0789927e2a35ec3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4077`

## ShapeData Render_getSTexel helpers — pending CI/hardware (2026-10-08)

Legacy `Render_getSTexelOffsets` and `Render_getSTexelBufferSize` read `render->shapeData` directly. Their known legacy consumer is `Render_loadTexels`, which allocates map-wide `mediaTexels` and is incompatible with native PAK / compact cache ownership. Generator now retains exact originals for desktop and bringup but excludes both helper definitions from normal ESP32; unexpected linked dependencies fail closed. This removal does NOT certify original texture/sprite feature parity; those remain the responsibility of native decoders. New hardware test and CI required.




---

<a id="record-119fe38ae967724e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4081`

## Render_draw2DSprite ABI cut — CYD non-regression PASS (2026-10-08)

Code `580fac411ec3ba19514c112e080f12d7308f4664` (followed by docs-only `90659246638b070ad6a6a91e541a12562020dad7`), normal/PR CI [37805150632](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37805150632) and [37805154165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37805154165) **SUCCESS**. Real ESP32-2432S028R hardware: 160x120 RGB565 38400B, no PSRAM; `shapeData=0x0 mediaTexels=0x0` at entry, map handoff, and EXIT. MENU_MAIN `522dc605`, MAPRT `c3882516`, first gameplay frame `71ca7465`, cold `a9b263f5`, warm `20c09fe4`. MOVE/TURN, blocked BACK, crate transform, armor pickup, dialog event 88 opcode 8→19, HUB system double-confirm EXIT all work; `[RESIDENTRESET] released=18008 empty=1`, menu heap8 164184 / largest8 110580, `saveWrite=no checkpoint=unchanged`. No crash or abnormal heap decline in this scenario.

**Scope**: real-CYD *non-regression* PASS for excluding legacy `Render_draw2DSprite` and preserving native visuals. Does **not** establish full feature parity of all weapon/overlay flash effects; their parity remains OPEN. No SAVE/LOAD, death, or monster-combat test here. Following documentation commit is docs-only.




---

<a id="record-c2933bc184d73129"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4091`

## Render Berserk ABI cut — CYD non-regression PASS (2026-10-08)

Hardware test of code `b57b0d910c2ca05058bc70387e0306e66e15b2f7` (with subsequent docs-only `6d2026617666c04f495ef54c5b13f748801c75e0`). Normal/PR CI [37803814898](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37803814898), [37803820112](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37803820112): **SUCCESS**. Real classic CYD: intro disposal recovers 34056 B; `shapeData=0x0 mediaTexels=0x0`; MAPRT `c3882516`; FIRST_FRAME `71ca7465`; cache COLD `a9b263f5`, WARM `20c09fe4`. MOVE/TURN, crate, dialog 82 with opcode 19 resume, HUB→SYSTEM→double-confirm EXIT completed. Resident cleanup `released=18008 empty=1`; menu FNV `522dc605`, heap8 `164184`, largest8 `110580`, `saveWrite=no`. **PASS is non-regression only**: Berserk item/effect was not tested, and its red-tint behavioral parity remains OPEN. No LOAD, monsters, or death exercised in this run.




---

<a id="record-57d00c8436e50f8f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4095`

## Render Berserk desktop ABI retirement — pending CYD validation (2026-10-08)

Source audit: `Render_setBerserkColor` reads/modifies framebuffer pixels and drives legacy `SDL_UpdateTexture` / `SDL_RenderCopy`; known original call sites are in `src/DoomCanvas.c`, a retired production TU. The normal firmware must not retain this desktop presentation API: generator now guards the original body as desktop/bringup-only and checks body drift, so any remaining production caller would be a linker error rather than silent reactivation. **This does not implement or certify original Berserk behavior.** The red-tint behavior remains a functional parity item (deferred) until native ownership, trigger and CYD visual proof are established. No gameplay, death fade, framebuffer size, or sprite renderer is changed by this cut.




---

<a id="record-7cb664c4c823fba6"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4099`

## Render PR #205 — CYD PASS après correction des guards (2026-10-08)

**Firmware testé** : code `291f99fcdf2e46536d5f941f13e033b16338639c` (suivi du commit documentaire `a70a5835e3f02a64cb60893fd1c8497ccaa95d2d`, aucun changement code). CI du head pré-test : [37801938309](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37801938309) et [37801946460](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37801946460), **SUCCESS**. La correction P2 rend désormais `Render_renderFloorAndCeilingSolidBG` compilable sous le guard de production ; l'algorithme n'a pas changé. La nouvelle compilation et le parcours matériel passent, **sans preuve d'appel direct à cet ABI**.

Log Serial sur classic CYD : Render/Game/Canvas `1532/4/44 B`, framebuffer partagé `38400 B`, `shapeData=0x0` et `mediaTexels=0x0`. Menu initial et final `522dc605`; MAPRT `c3882516`; première frame `71ca7465`; cache SMALL-COLD `a9b263f5`, SMALL-WARM/LARGE-WARM `20c09fe4`. Parcours réel : START → intro → Entrance → MOVE/TURN → caisse transformée, pickup armor, dialogue événement 88 avec opcode 19, HUB → SYS EXIT double confirmation → menu. `[RESIDENTRESET] released=18008 empty=1` ; menu final `heap8=164184 largest8=110580`, `saveWrite=no checkpoint=unchanged`. Aucune régression sur ce parcours. Non couvert par ce test : LOAD, monstres actifs et mort, appel positif de la fonction solid BG. La compatibilité fade legacy reste retirée, son comportement de mort est possédé par `fadeViewport()`.

**Conclusion :** PASS de compilation normale/PR et PASS matériel de non-régression, sur le code ci-dessus ; documenté sans nouvelle modification de firmware. Une preuve fonctionnelle du solid BG exigerait un appel explicite distinct ; ne pas confondre linkage et utilisation.




---

<a id="record-66bdf07adceff927"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4116`

## Render fade call witness — real-CYD death path (2026-10-08)

Tested firmware head `d145acf45601aa2d35050fc8f82b798fd250f5fb`, normal esp32-cyd CI [37796616566](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37796616566) and PR job [37796635096](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37796635096) both **SUCCESS**. The one-shot `[RENDERFADE] ENTRY` witness is present in the native ABI implementation; **no such entry appears in the provided death-session Serial excerpt**. The trace does show `[PLAYERDEATH] ARM`, `PHASE elapsedMs=807 fade=begin`, `READY elapsedMs=3027 fade=0 frames=51 input=death-menu`, after ordered monster attack and lethal player state commit. Therefore the **native death fade is hardware-exercised**, but no positive runtime call to legacy-named `Render_fadeScreen` is established. Do not claim that its migrated body is functionally exercised; assess whether the ABI can be retired after confirming its complete caller census.

This run also covers monster crit/hit/miss, active move, hazard touch/pass, door close held across monster turn, and stable observed idle heap8=118288 B / largest8=86004 B. `[TURNFRAME] DIAG fail=WORLD_RENDER` preview fallbacks recur, including moves around 1376,384/448 and strafe at 1397,480; this known gap remains **OPEN**, not a Render fade regression attribution. No full LOAD-after-death coverage in supplied excerpt. Hardware results apply to this exact code SHA; following commit is documentary only.




---

<a id="record-caac9c09d03d0e7f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4122`

## Render fade — REAL-CYD death-sequence PASS (2026-10-08)

Hardware-tested firmware code SHA `2e541ab86824099fe2e6e9b73095826154cd9aa1`; normal CI [37793287250](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37793287250) **SUCCESS**. Real CYD: boot / MAPRT `c3882516`, first frame `71ca7465`, cache `a9b263f5` / `20c09fe4`, MOVE/TURN, crate, pickups, dialogs 88+79, door 275, active monster movement and attack, and lethal PASS_TURN all proceed. Player death logs `[PLAYERDEATH] ARM ... fadeMs=750..3000`, `PHASE elapsedMs=804 ... fade=begin`, then `READY elapsedMs=3013 phase=death-menu-ready fade=0 frames=51`. During initial stable gameplay, heap8 remains 118288 B and largest8 86004 B; death-menu heap8 114828 B, largest8 86004 B. No crash observed. **This proves the native death fade path, NOT direct invocation or pixel parity of the newly owned legacy-named `Render_fadeScreen`**. The exact call path still requires an invocation witness. The old `[TURNFRAME] ... fail=WORLD_RENDER` midpoint fallbacks, `[NATIVEFRAME] LEGACY_GUARD→RETRY→RECOVERED` and lack of LOAD testing are not silently cleared by this PASS.




---

<a id="record-a7949820cfdb67c2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4266`

## PR #247 — extraction de sinTable hors Render_t : PASS matériel (3 novembre 2026)

Branche unique `agent/esp32-render-extract-native-sintable`, commit firmware testé `ebf893280db1f91dc81584894b1b41145fa97809`, base initiale main `653cae0695bc0a9cabd6fa12cfa31cfde0147764` ; PR [#247](https://github.com/Kharn27/DoomRPG-RE/pull/247) (non mergée). Le main a ensuite avancé indépendamment à `b9c49239857309308051196d7ad95f1b02140a99` via #248 orientation ; ne pas rebaser le firmware testé pendant clôture. `Render_t` **1228→204 B (−1024 B, −83,39 %)** via transfert exact de `sinTable[256]` à `EspNativeTrig` BSS, toujours chargé depuis `/sintable.bin` PAK, aucun gain RAM net de 1 Ko affirmé. CI du code [push 41545296838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545296838) et [PR 41545347712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545347712) SUCCESS (normal/bringup/trace+hôte). Test CYD `esp32-cyd` START/intro/Entrance et LOAD slot04 V11 : `FIRST_FRAME=71ca7465`, `MAPRT=14095/c3882516`, dialogues88/89/79 avec opcode19, porte275+fermeture différée, pickups/flash, CROSS ; LOAD FNV monstres/topologie/position/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 11→7→3→0, **2 ripostes triples projectile204 totalement drainées avant commit**, medkit droppé puis ramassé, secret +5XP, deux retours menu propres. Heap8 menu/START prime/LOAD prime/EXIT **153264/112976/112160/158108 B** (delta 0/−8/−12/0 vs #246C), largest8 **86004/110580**, 2 HEADROOM_OK, **2× RESIDENTRESET released=18016 empty=1**, **2× SYSEXIT MENU-READY 0f2c9fc3**. Invariants shapeData/mediaTexels=NULL. Retour utilisateur « wow 83% !!! Et bah on le sent meme pas !!! Trop bien ». Boot omis de l'extrait : Render=204 garanti par assertion/CI mais non lu sur Serial, aucun CORE used mesuré dans ce log. Aucun SAVE neuf, audio, endurance, toutes cartes, ni smoke test de combinaison avec #248. Diagnostics BOUNDARY-INLINE et x marqueur projectile204 préexistants. **Code gelé après ce PASS ; commits suivants docs-only ; pas de merge automatique**. Rapport [MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md](MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md).





---

<a id="record-ce7c9d02b38b2338"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:481`

## ARCH-RC23 — transaction renderTurn directe, un dernier GNU wrapper (21 novembre 2026)

[Rapport et limites](MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md), [PR #410](https://github.com/Kharn27/DoomRPG-RE/pull/410). La feuille `EspNativeGameplayFrame_renderTurnBase` rend sans orchestration de portes ; la façade native `EspNativeGameplayFrame_renderTurn` reprend le comportement transactionnel de l'ancien `__wrap_` avec HOLD/RELEASE différé, gestion d'échec/rollback, présentation des frames, publication d'événements et SFX. Aucun alias `__real_` pour cette API, ni modification du présentateur LCD. **1 wrapper production** `Esp32PlatformVideo_present` reste, plus 3 diagnostics bringup. Oracle 20 mutants, audits quatre ELF, double CI SUCCESS sur code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899400332) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899406314).

**Preuve CYD bornée** `platformio-device-monitor-261121-122913.log`, 3296 lignes, 118 animations, 19 portes, pickups, dialogues, combats, EXIT/LOAD V11/EXIT, 2 HEADROOM_OK, 2 RESET empty=1, 2 retours menu, son sans underrun ; `shapeData/mediaTexels=NULL`. Une latence audio `gapsOver90us=1` est observée sans underrun ; aucune identité firmware exacte dans Serial. Après test docs-only. Prochain objectif **RC24 zéro wrapper production** en préservant l'ownership de `Esp32PlatformVideo_present` et les inhibitions de présentation de chargement/transition/menu.

---




---

<a id="record-1bf20f4564ae0c55"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:497`

## ARCH-RC21 — lectures de sprites et admission BSP directes, 4 wrappers production

[PR #405](https://github.com/Kharn27/DoomRPG-RE/pull/405) ; [milestone avec test vrai classic CYD](MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md). `EspMapRuntime_getMapSpriteBase` restitue le sprite BSP immuable (5 octets) ; `EspMapRuntime_getMapSprite` expose sa composition native crate/consumed/monster-position/pain/death/corpse. `EspNativeBspVisibility_mapSpriteVisibleBase` fait uniquement l'admission pure via `ReadOnly`, et `EspNativeBspVisibility_mapSpriteVisible` ajoute l'activation après vérification raw/topologie. Les previews n'activent jamais les monstres. Retrait de **2 interpositions supplémentaires (6→4 production, 9→7 bringup)** ; les 4 restantes protègent `renderTurn`, `Hud_view`, `PlayerView_commitPreparedMove` et `PlatformVideo_present`. Six vrais corps C et 14 mutants adversariaux ; double CI du code final [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639511612) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639515680), quatre ELF et tests historiques SDL.

**Hardware réel 21 novembre 2026 :** 2 180 lignes / 287 798 octets de Serial `platformio-device-monitor-261121-100048.log` (SHA256 `6be1918aee22418e1f101b84bca0707efe49fee88c9b8a9d56bf0973a3cf945d`). NEW GAME/Entrance puis LOAD V11 slot04 ; 56 previews, 6 portes complètes dont 3 fermetures différées, 3 dialogues, 33 tours de monstres, activation BSP du monstre 322, trois attaques dont une mort/cadavre/drop, deux ripostes, deux retours menu avec reset complet. **2 HEADROOM_OK (marges8 17092/16276 B), 5 AudioIntent audits zéro perte, zéro underrun/recovery, aucun panic/WDT**, mais un cumul `gapsOver90us=1`. **Limite :** le test physique n'a pas montré de `MONSTERMOVE COMMIT` de Pinkie ; la vérification du déplacement BSP et du cadavre déplacé repose sur les oracles hôtes, pas sur une observation matérielle directe. Pas de SHA firmware dans Serial. Après test : documentation seulement et double CI de la documentation avant fusion.

---




---

<a id="record-bc32d1114969c6de"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:805`

## Architecture R-A1 — original Render_SpanMode0 comparé au sampler natif : PASS CYD (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [rapport matériel](MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md), [audit/limites](ARCH_RA1_WALL_SPAN_AUDIT.md), [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340). Base `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`, candidat `6a9f4b384649259674e99d3ec82ecc29699be217`. Oracle host réel legacy `src/Render.c::Render_SpanMode0` + fonctions natives extraites, 4098 pixels et FNV golden `ae456812`, ancien corpus fail-closed conservé. Les deux CI 166/166 [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698457010)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698451658) SUCCESS sur le candidat. **Aucun changement du firmware/PAK/mémoire/wrap/RNG**.

Log CYD `platformio-device-monitor-261115-103040.log` SHA256 `fdce8c8f1e85f6f104c619e1239da4f39b0f459e42a41830c7f0922cb8859d2d` : 1997 lignes, 240825 B, 2 sessions Entrance, 9 dialogues, 7 portes, 18 mini-pickups, Malwrath vaincu, EXIT ×2, LOAD V11, marge heap8 27892/27080 B, largest8 61428 B, deux resident resets `empty=1`, 25 ALIVE jusqu'à 133962ms, aucune panne. **14 `BOUNDARY-INLINE`** sur deux vrais couples (10× actual40→68, 4× actual112→116), sans `SPAN_OOB` ni échec de frame. Pas de lecture des vrais `mappings.bin/wtexels.bin` dans l'oracle host, pas de golden complet ni métriques I/O/latence SD et pas de SAVE V11 neuf : ce sont des tâches R-A2, ne pas commencer R-B sur la seule base de R-A1. Post-PASS documents seuls, CI post-doc exigée.

---




---

<a id="record-226908d924e2c55f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1017`

## SDL-F9 — démarrage Render sans SDLVideo : PASS hardware (11 novembre 2026)

[PR #309](https://github.com/Kharn27/DoomRPG-RE/pull/309), candidat code `761b52aa24483bdc137d3cf0ca34f80bb782ecdd` sur vrai `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` (Root-J3 inclus). L'unité `render_startup_bridge.c` n'inclut plus `SDL.h` ni `SDL_Video.h`, et n'utilise plus le miroir mutable `sdlVideo` : `platform_video_config.h` impose 160×120, framebuffer 38400 B/pitch 320 avec vérification capacité et cohérence native. Les alias `SDL_malloc/SDL_free` deviennent `malloc/free` identiques ; PAK/trigo/palettes, root explicit et owners inchangés. Oracle inverse FNV `bd5d5bed`, oracles historiques stricts conservés. CI intégrée push/PR **SUCCESS** [#43058624052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058624052) / [#43058636937](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058636937), 3 profils et ELF. Normal **859313 B flash / 80736 B RAM statique**, gain CI F8 −168/−32 B, aucune preuve de gain runtime.

Log réel normal `device-monitor-261111-174631.log` (**1684 lignes**, firmware SHA absent) : boot sans PSRAM, PAK 241, `PRERENDER READY` et `RENDERSTART READY` (320 pitch/3280 palettes), OPTIONS/VIDEO/THEME 2→0 et luminosité 75→100 sauvegardés, START→intro complète→`INTRODISP READY` (+34080 B)→Entrance ; mouvements/dialogues/portes/pickups, EXIT, LOAD V11 slot04 **5604B**, deuxième EXIT, HELP/BACK. **6× dialogue OPEN/CLOSE**, **4× porte COMPLETE**, **11× miniature START/10× END visibles** (teardown après la dernière), **2× Malwrath COMMIT/projectile CLEAR**. **2× HEADROOM_OK** heap8 margins **28268/27456**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY `1945fafa`**, 13 frontières map-wide NULL, 0 panic/Guru/WDT ; huit `BOUNDARY-INLINE` non fatals préexistants. **PASS ciblé : code gelé, uniquement docs post-test**. Voir [rapport détaillé](MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md). Ni test OOM, ni preuve SHA firmware, ni benchmark A/B.

---




---

<a id="record-ffc1a5a54b76bf15"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1041`

## Root-J2 — démarrage Render à token explicite : PASS CYD (11 novembre 2026)

[PR #305](https://github.com/Kharn27/DoomRPG-RE/pull/305) sur `main=ae6b78e5fc3773da0ae269f69a90e75a6baed0e2` après Root-J1. Le boot transmet `DoomRPG_t* root` à `EspRenderStartupBridge_start(root, preRenderReady)` ; Render startup ne consulte plus le global `doomRpg` et garde les refus précoces (root NULL, pré-rendu absent, Render/Canvas manquants, assets indisponibles, FB/pitch/palette invalides). Aucune nouvelle allocation ni changement du framebuffer, du PAK ou du gameplay ; singleton 1 B toujours nécessaire aux autres chemins. CI [#43046914423](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046914423) **SUCCESS**, extraction réelle C exécutée 4096 cycles/2 identités, invariance inverse de 3 fichiers sur blobs du main de départ, 3 builds et ELF. Normal **859481 flash / 80768 RAM statique** inchangés.

**Serial `device-monitor-261111-163023.log`** : 1502 lignes, vrai boot SD immédiat PAK 241, **RENDERSTART READY** (FB partagé 38400 B, 3280 palettes), OPTIONS/VIDEO/BACK, HELP/BACK, START/intro/Entrance, dialogues et gameplay, 3 attaques Malwrath complètes, HUB→EXIT→LOAD V11 slot04→EXIT. 2× **HEADROOM_OK** (marges heap8 28436/27624B), 2× **RESIDENTRESET empty=1**, 2× **SYSEXIT MENU-READY** frame e687f0c7, 13 invariants NULL et 0 panic/WDT. Un BOUNDARY-INLINE connu/non fatal ; erreur SD précédente non reproduite, pas d'auto-retry ajouté. **PASS matériel ciblé** et **code gelé : docs-only** ; SHA firmware non imprimé. [Rapport détaillé](MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md).

---




---

<a id="record-cf75f83c0eaeae22"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1097`

## Root-H — retrait du back-pointer Render→DoomRPG : PASS matériel classic CYD (11 novembre 2026)

[PR #295](https://github.com/Kharn27/DoomRPG-RE/pull/295) après rebase exact sur SDL-F2 #296 (`main=acdb4751963dc2cc68af457f776d895517b2fe0e`, candidat `07b2e055894ecd6ecec4e831ba22f6325cca594c`) : `Render_t::doomRpg` retiré des builds natifs normal/bringup/trace, conservé desktop/oracle ; taille attendue Xtensa **112→108 B**. `EspNativeEngineRoot_initRender` ne stocke plus de racine ; `sintable.bin` et `palettes.bin` lisent directement via `EspLegacyAssetSource_readAlloc`, source PAK uniquement. Rendu 160×120 RGB565, palette RGB565 et table sinus inchangés ; SDL-F2 reste à **zéro symbole SDL lié**.

**CI** [push #43011962445](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011962445) et [PR #43011970302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011970302) : **SUCCESS**, 4096 cycles chacun constructeur/startup/palettes, audits 360 sources, 3 firmwares ; normal **859817 B flash, 80768 B RAM statique** (vs SDL-F2 seul : −104 B flash, RAM statique stable).

**Serial matériel** `device-monitor-261111-122807.log` (1668 lignes, capture commençant dans OPTIONS après boot) : luminosité 100→75→100 persistée, HELP 0→63/112, intro→Entrance, 8 dialogues, 4 portes, 13 ramassages avec miniatures équilibrées, 3 ripostes Malwrath, LOAD V11 slot04 puis deuxième EXIT ; deux `HEADROOM_OK` marges heap8 28232/27420 B, deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY` frame `1945fafa`, 13 invariants `shapeData/mediaTexels=NULL`, aucun panic/WDT. 13 diagnostics `BOUNDARY-INLINE` existants non fatals. **PASS ciblé, pas de preuve directe boot/Render struct ni benchmark A/B**. [Milestone détaillé](MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md). Après PASS : **docs-only**.

---




---

<a id="record-b4f0c11259a6c18f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1139`

## SDL-C1 — lecteur et pixels indexés natifs : PASS classic CYD (10 novembre 2026)

[PR #287](https://github.com/Kharn27/DoomRPG-RE/pull/287) · [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). À partir du main B7, puis intégration de `main=76d6bfbaa231a6bd725072d98e769c5e21635723`, **SHA code testé déclaré `8f6c210fa973eaf2c35245134e665060e3d8ae4f`** (attribution par le parcours utilisateur, pas de SHA dans Serial). Le pipeline `PAK → SDL_RWops → Esp32Bmp_LoadRW → SDL_Surface → SDL_CreateTextureFromSurface` est remplacé **en production** par `EspNativeImage_loadPack/decode` : lectures par plages PAK, pixels indexed 1/4/8-bpp compacts et palette quantifiée, puis `EspNativeTexture_adoptIndexed` sans copie vers la texture compatibilité. L'ancien lecteur BMP reste comme source de référence hors ELF ; la présentation, la modulation, `SDL_RenderCopy`, `Image_t`, le colorkey magenta, l'unique framebuffer RGB565 38 400 B et `DoomRPG_freeImage` sont préservés. Tests réels des propriétaires avec fixtures hôte : 1/4/8, packing, pitch, orientation, palette, padding, transparence, erreurs/OOM et rollback. [CI intégrée #42729427684](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42729427684) **SUCCESS** : trois builds, compiledb et audits ELF, **19→11 SDL liés** ; taille firmware normal **−548 B** comparée au main exact sans C1, RAM statique **inchangée** ; ni gain heap8 ni FPS mesuré.

**Preuves CYD** : boot POWERON_RESET, ESP32 sans PSRAM, 241 assets PAK, deux `[NATIVEIMAGE] DECODE/ADOPT` 4-bpp (144×72 5184 o palette3 et 108×74 3996 o palette16), menu READY, heap8=126028 largest8=86004 ; extrait de session montrant animations, armes/combats, pickups, portes, HUB, EXIT `RESIDENTRESET empty=1` et `SYSEXIT MENU-READY`, invariant `shapeData/mediaTexels=0x0`. Pas de panic dans ces extraits. Les BMP 1/8 bpp et OOM sont validés hôte, pas matériellement ; les `NATIVEFRAME BOUNDARY-INLINE` sont préexistants. **PASS matériel ciblé SDL-C1, sans prétendre démontrer tous les cas ni mesurer la mémoire au pic de décodage**. Code figé après test, clôture docs-only. [Rapport détaillé](MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md).

---




---

<a id="record-08e73241b0bbe40b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1211`

## SDL-B3 — Retrait de SDL_RenderDrawRect et SDL_RenderSetIntegerScale inutilisés : PASS CYD (9 novembre 2026)

La [PR #276](https://github.com/Kharn27/DoomRPG-RE/pull/276) de l'[issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) supprime uniquement le wrapper de contours `SDL_RenderDrawRect`, le no-op `SDL_RenderSetIntegerScale`, et leurs prototypes du shim ESP32. Les chemins **vivants** `SDL_RenderDrawLine`, `SDL_RenderFillRect`, `SDL_RenderCopy`, `SDL_RenderSetClipRect`, `SDL_RenderPresent`, BMP/palette/indexed 1/4/8 bpp, `PlatformVideo_present`, PAK, gameplay et moteur desktop restent inchangés. Le garde `ESP32/test/sdl_dead_render_helpers_host.py` vérifie 350 sources/headers et l'audit `sdl_shim_build_ownership_host.py` exige l'absence des symboles retirés dans **les ELF candidat et baseline SDL-A**. CI [push #42542096950](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542096950) et [PR #42542138823](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542138823) **SUCCESS**, 19 symboles SDL liés, RAM statique suivie delta 0 ; aucun gain flash ou vitesse revendiqué.

**CYD normal, SHA code `d7151e59fa6a02792aceb9a10aa17f89e60efde7`**, log `device-monitor-261109-020247.log` : 1432 lignes (démarre uptime 15 s), OPTIONS, HELP 77 lignes défilement, START/intro/Entrance, caisses/ressources/dialogues 8/26/19/portes, sortie propre, LOAD V11 slot04, Malwrath avec **trois ripostes triples** et **quatre tirs joueur** jusqu'à mort, seconde sortie. **2 `HEADROOM_OK`**, **2 `RESIDENTRESET empty=1`**, **2 `SYSEXIT MENU-READY`**, `largest8=86004` en jeu, `shapeData/mediaTexels=NULL`, pas d'erreur fatale. Sept lignes `NATIVEFRAME BOUNDARY-INLINE` présentes sans régression attribuable démontrée. Pas de boot initial complet ni de test death/RETRY. Documentation post-test **sans code modifié**. [Rapport détaillé](MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md).

---




---

<a id="record-9b0058d64df629c4"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1243`

## PR #272 — `Render_t` plane-color arrays : retrait natif, PASS CYD (9 novembre 2026)

Le `Render_t` compact sur ESP32 ne conserve plus `floorColor` ni `ceilingColor` (deux pointeurs desktop sans lecteur raster natif) ; `Render_t=112 B`, au lieu de 120 B, et `EspNativeEngineLayout_setupRender()` ne réserve désormais que `columnScale=160×4=640 B`, contre 1 280 B précédemment. Contrats de caméra, culling, viewport, dessin des plans depuis le BSP/PAK, pitch et unique framebuffer 38 400 B inchangés. Les membres subsistent côté desktop ; les trois profils ESP32 doivent les rejeter. Les tests hôte réalisent 4 096 cycles setup/reentry, OOM fail-closed, destructor, guards ABI et audits des trois ELF. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537287617) + [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537291171) **SUCCESS**.

Test réel : firmware normal `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`, `device-monitor-261109-010129.log` (1 408 lignes). NEW GAME/Entrance, portes, animations, dialogues, pickups puis EXIT ; LOAD V11 slot04, combat Malwrath (3 triples salves), effets d'impact, mort/drop puis deuxième EXIT. `Render=112 Game=0 Canvas=44 Total=916`, `arrays=640B`, **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, `largest8=86004` en jeu et `shapeData/mediaTexels=NULL`. **PASS ciblé** : allocations de payload 640 B évitées, sans attribuer un gain heap net ni un changement mesuré de fluidité. Le code testé ne change pas après ce PASS ; seules les docs de clôture changent. [Rapport complet](MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md).

---




---

<a id="record-8a34d0d605f9e107"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1259`

## PR #268-C — Retrait du clip rect desktop dans le shell Render : PASS CYD (9 novembre 2026)

Le firmware normal au SHA `22cdb04a7a8eca1b756ebb580ca2a175e395d55a` a confirmé `Render_t=120 B` (contre 136 avant C et 144 avant #268) sur le vrai classic CYD. `Render_t::clipRect` n'était écrit puis relu que dans le startup natif : champ SDL_Rect 16B supprimé pour normal/bringup/trace, conservé desktop/oracle ; contrôle remplacé par gardes explicites `sdlVideo.rendererW/H` contre 160×120 et le framebuffer partagé. CI [push #42532684123](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532684123) / [PR #42532686674](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532686674) **SUCCESS 102/102**. Matériel `device-monitor-261109-000624.log` (1449 lignes) : NEW Entrance (animations, dialogues/portes/loot) puis LOAD V11 Entrance (4 triples salves Malwrath, impacts et mort/drop, secret), deux EXIT exacts. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData=mediaTexels=NULL`, aucune erreur/panic/WDT. PASS ciblé ; code figé au SHA testé, docs-only après PASS. **Fusion PR #268 autorisée explicitement par l'utilisateur**. [Rapport C](MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md).

---




---

<a id="record-12fdd57f422eb846"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1265`

## PR #268-B — Demi-hauteur Render_t native dérivée, PASS matériel (8 novembre 2026)

Au SHA `7aa475e9a9206e43efa235194409043eb20e76f0` le vrai CYD a validé `Render_t` ESP32 **140→136 B** : `halfScreenHeight` désormais gardé uniquement desktop/oracle, midpoint `screenHeight / 2` reconstruit sans allocation par les trois consommateurs natifs mur/sprite/plan. Hauteur de la fenêtre de jeu `160×80`, normalisation paire conservée. CI [push #42528141591](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528141591) et [PR #42528150108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528150108) **SUCCESS 101/101** (trois firmwares, gardes ABI et parity corpus). `device-monitor-261108-234151.log` (1328 lignes) : deux sessions Entrance NEW/LOAD V11, mouvements animés/rotations, deux portes 4 frames, dialog26→19, pickups, trois salves Malwrath et impacts puis mort/drop, secret, Options→Video→Theme enregistré, deux retours menu exacts. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData/mediaTexels=NULL` ; aucun panic/WDT. **PASS ciblé**, pas de comparaison A/B heap ni parité pixels absolue. [Rapport B](MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md). Code figé au SHA validé ; nouvelle étape sur la même branche autorisée, sans fusion.

---




---

<a id="record-5df3237ffd2ab00c"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1277`

## PR #266-C — Retrait définitif du miroir Render_t::numLines ESP32 : PASS matériel (8 novembre 2026)

Code C `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a` testé sur le classic CYD ; `Render_t 148→144 B` mesurés, `numLines` déplacé vers `FirstFrameWork.diagnosticLineIndex` transitoire pour conserver les diagnostics du BSP mural, oracle desktop intact. [CI push #42441414866](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441414866) et [PR #42441419274](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441419274) **SUCCESS 99/99**. Le log `device-monitor-261108-210342.log` montre START/LOAD V11 Entrance, dialogues, caisses et ramassages, porte et animation, Malwrath 2 triples salves puis mort, secret, 2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, retour menu exact sans panic/WDT, invariants `shapeData/mediaTexels=NULL`. [Rapport C](MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md). Accord utilisateur pour fusion après PASS et CI ; code C figé, doc-only post-test.

---




---

<a id="record-28698c50df635982"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1283`

## PR #266-B — Render_t n'héberge plus les compteurs de parcours BSP (PASS CYD, 8 novembre 2026)

Le jalon B, code `9899d2af07429dd00923cc73a3cf6ce604a29002`, retire `Render_t::lineCount` et `Render_t::nodeCount` des trois firmwares ESP32 (**156→148 B** mesurés). Desktop/oracle conservent l'ABI ; le décompte d'échec BSP garde `FirstFrameWork.nodesTraversed` sur heap temporaire, `state->nodes` existe toujours dans le culler, et les inventaires `EspMapRuntime` restent inchangés. Les deux CI GitHub push/PR **#42440393287 / #42440396940 SUCCESS**, 99 étapes sur le push.

Test réel normal `device-monitor-261108-040005.log` : START Entrance, portes, dialogues, caisses, CROSS, Malwrath et projectiles/impacts puis LOAD V11 slot02 Sector 1 depuis le HUB ; PAK 241, deux retours menu, trois resets résidents `empty=1`, trois réserves `HEADROOM_OK`, `largest8=86004`, invariants `shapeData/mediaTexels=NULL`, aucune trace panic/WDT. **PASS B**, pas de mesure A/B heap nette ni endurance. Voir [rapport matériel PR266-B](MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md). Code B figé ; nouveau C sur la même branche à tester séparément, aucune fusion `main`.

---




---

<a id="record-d9ad163744a0969a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1299`

## PR #260 — frontière de présentation HUB et retrait du Render desktop : PASS CYD (8 novembre 2026)

La PR #260 conserve seulement `Render_t=160` octets côté ESP32 au lieu de 184 initialement, avec `viewAngle/spanMode`, compteurs de raster et coordonnées desktop retirés des propriétaires natifs et maintenus dans l'oracle desktop. Le monde continue de lire `EspPlayerViewState`. Les expirations de douleur et les autres effets du monde n'ont plus droit de redessiner sous la grille d'armes. Plus important, `EspNativeGameplayActionEngine_present()` emprunte directement le physical-present quand `EspNativeGameplayHub_isActive()`, avant `decoratePlayerImpact` et les autres décorateurs. La fermeture HUB reste un redraw complet et l'expiration de douleur est reprise ensuite. Pas de deuxième framebuffer, de nouvelle ressource PAK ni de changement d'input/monstres.

**Preuve :** correctif code `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`, CI push [#42436230988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436230988) + PR [#42436234682](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436234682) SUCCESS (98 étapes chacune). Essai réel sur le CYD avec Malwrath, grille pendant `PLAYERPAINFX FIRST-PRESENT`, aucune `PLAYERIMPACT` insérée entre `HUBWGRID FRAME` et `HUB FRAME`, deux sorties exactes `exactHud=yes exactBottom=yes`, `heap8=109740 largest8=86004`, `HEADROOM_OK`, retour menu propre. Validation utilisateur « Impeccable tu vas pouvoir merger ces belles modifs ». Rapport détaillé : [`MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md`](MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md).

---




---

<a id="record-f237fbcf3bccfd19"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1330`

## PR #260-B — retrait des compteurs de raster desktop, validé sur CYD (8 novembre 2026)

`Render_t::lineRasterCount` et `Render_t::nodeRasterCount` sont absents de l'ABI ESP32 normal/bringup/trace, mais conservés côté desktop/oracle. Les trois propriétaires de rendu ont cessé de les sauvegarder, restaurer ou incrémenter. `Render_t` **176→168 B**, aucune refonte de projection. Code testé `b323fee6213f7195370a66bd68ebbd591df0e593`, [CI #42430844225](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42430844225) SUCCESS. Capture `device-monitor-261108-014743.log` : premières frames et setup identiques, START et LOAD, portes/dialogues/caisse/HUD/HUB, ripostes Malwrath et impacts, deux fermetures HUB exactes, deux EXIT sans échec, `HEADROOM_OK`, PSRAM zéro, `shapeData/mediaTexels==NULL`. **Ce PASS n'autorise pas de déduire la parité pixel-perfect ou un gain de heap mesuré**. Poursuite sur la même PR explicitement demandée, mais nouveau commit de code = nouveau gate matériel. [Rapport #260-B](MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md).

---




---

<a id="record-ccd3d0ddc394542a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1336`

## PR #260 — géométrie viewport : origine possédée par ESP32 (8 novembre 2026)

Sur `agent/esp32-render-retire-desktop-screen-origin` (code `995ff6aead71dbf9fd441494e37fbe1c9c591675`), suppression côté firmware de `Render_t::screenX/Y`, conservés pour desktop et oracle géométrique. Les offsets de raster du BSP, de la première frame, des sprites, du compositeur, de l'arme et des diagnostics viennent de `DOOMRPG_VIEWPORT_X=0`, `DOOMRPG_VIEWPORT_Y=20` dans `platform_video_config.h`; le message de setup lit directement `SDL_Rect.x/y`. `Render_t` **184 → 176 B**, sans nouvelle allocation/cache ni changement intentionnel des images, du PAK ou du RNG.

CI code [#42429005622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429005622) **SUCCESS** ; log physique `device-monitor-261108-012736.log` : `[RENDERCORE] INIT bytes=176`, setup `160x80@0,20`, première frame Entrance `71ca7465`, START neuf et LOAD V11 slot04, rendu murs/sprites/arme, Malwrath et impacts, portes, HUD/HUB, deux sorties sans fuite visible, `HEADROOM_OK` et `shapeData/mediaTexels=NULL`. **Validation fonctionnelle, pas parité visuelle absolue** ; aucun SHA embarqué dans la capture, aucune mesure heap A/B attribuable aux seuls huit octets. Code gelé au SHA testé ; clôture docs-only. [Rapport matériel #260](MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md).

---




---

<a id="record-f4400570e4cc6782"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1428`

## #246 — C PASS hardware ; trois retraits Render prêts au merge (3 novembre 2026)

Même `agent/esp32-render-retire-legacy-map-header` / PR #246 : A puis B et maintenant **C PASS CYD normal**, confirmé par log complet utilisateur et retour « Toujours impeccable !!! ». C : Render=**1228 B**, CORE=**2196 B**, 0 PSRAM, heap8 menu/START prime/LOAD prime/EXIT **153264/112984/112172/158108 B** (+24 B vs B), largest8 jeu/menu **86004/110580**, 2 HEADROOM_OK, shapeData/mediaTexels NULL, arène c3882516, first frame 71ca7465. START Intro/Entrance, dialogues 88/89/84/79, portes, pickups, CROSS, Fire Ext + aide et EXIT. LOAD slot04 V11 exact : Malwrath 11→7→3→0 et trois ripostes triples, **pas de drop dans ce tirage**, secret +5 XP, EXIT. **2× RESIDENTRESET released=18008 empty=1**, 2 menus 0f2c9fc3. CI pré-test et pré-clôture : [push 41540821024](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540821024) et [PR 41540830861](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540830861) **SUCCESS 78/78**. Code C gelé ; commit de clôture **docs-only**, CI de ce commit encore à vérifier avant Ready for review. Aucun merge automatique. [Rapport C](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md).

---



---

<a id="record-4a723d2741a16a0a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1433`

## #246C — nouveaux résidus Render desktop retirés, en attente du CYD (2 novembre 2026)

Sur la même PR #246, A et B **PASS matériel** (voir rapports map-header et BSP-counters). B code gelé, documentation PASS c988ff2e0d4d90330a8435d0c7a9f11597ed644e. Code C 272b6c0bb2f764b0938395250dbe865a94f7d730 : \`floorTex\`, \`ceilingTex\`, \`damageBlend\`, \`animFrameTime\` desktop-only ; références natives supprimées du constructeur, ABI desktop préservée, pas d'autre code fonctionnel changé. Fixtures et assertions ajustées 09631ff87a2a07a28808c9194292e7550c295bf0 / 7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b ; CI push 78/78 SUCCESS. Nouveau \`sizeof(Render_t)=1228U\` compilé ; **CORE used 2196 B attendu et heap8/latence inconnus** jusqu'au vrai normal CYD. Aucun effet voulu sur les animations natives, bruit, RNG, géométrie, CROSS, PAK ou save. Nouveau protocole [MILESTONE_POST245_RENDER_RASTER_RESIDUE.md](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md). PR Draft ; pas de merge par l'agent.

---




---

<a id="record-7044e0937ea4487b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1459`

## PR #245B — trois slots Render desktop supplémentaires retirés, PASS vrai CYD (2 novembre 2026)

Même branche `agent/esp32-render-world-pointers-post244`, même PR #245, nouveau code `4f81d31665e671283181147a34c00ff13b2602a2`. CI logicielle [push #41371923424](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371923424) et [PR #41371928441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371928441) **SUCCESS 78/78 chacune**. Les pointeurs de liste visible `viewSprites` et les comptes desktop `numSprites/numTileEvents` sont exclus du layout ESP32 normal/trace ; ABI desktop/bringup et tous les compteurs raster actifs sont préservés. Pas de retouche de la boucle sprite #244A/B ni de l'input.

Log matériel normal `device-monitor-261102-022338.log` (1519 lignes), ressenti utilisateur **« Nervosité inchangée pour moi pour l'instant »**. `Render=1296`, `CORE used=2264`, PSRAM zéro, `shapeData/mediaTexels=NULL`, **+12 B** heap8 vs A à chaque frontière menu/START/LOAD/EXIT, largest8 **86004/110580** et `HEADROOM_OK` deux fois. START : Intro/Entrance `c3882516/71ca7465`, caisses, 7 pickups et flash pulsé, dialogues 88/89/79/**60** avec modification de topologie, porte275 et sortie. LOAD slot04 : état exact des monstres/topologie/positions/activation, Malwrath 11→7→3→0, **trois attaques triples projectile204** drainées avant mutation joueur, drop/Flak Jacket/secret +5XP puis EXIT. **103** témoins CROSS `copies=4 accounting=1`, **2** teardown `released=18008 empty=1`, **2** menus `0f2c9fc3`, pas de panic/WDT, `saveWrite=no`. 3 `NATIVEFRAME BOUNDARY-INLINE` et offset projectile x préexistants. Médians : scan **3016,5 µs**, MOVE **85979,5 µs** ; combat moyen **94997,8 µs**, sans protocole A/B causal.

**PASS hardware ciblé code B / code gelé / clôture docs-only puis CI post-doc / PR #245 review-ready à rendre après CI / merge utilisateur uniquement.** Rapport détaillé `ESP32/MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md`.

---




---

<a id="record-0ac87145b4be0f1f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1469`

## PR #245 — six pointeurs de monde Render retirés, PASS réel classic CYD (2 novembre 2026)

Après merge #244, `main=2ec2353ddcbc83203a3012d854d25a7c2b6f539f`, branche `agent/esp32-render-world-pointers-post244`, code `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`. Les six pointeurs BSP/world desktop restent seulement dans l'ABI desktop et bringup, sans changer l'admission BSP et la mutualisation CROSS #244. CI code : [push #41367931341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367931341) et [PR #41367989410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367989410), 78/78 SUCCESS chacune.

Firmware normal vrai CYD `device-monitor-261102-014011.log` (1457 lignes), retour **« Le jeu est toujours impeccable pour moi :) »**. Boot `Render=1308`, `CORE used=2276`, PSRAM 0, `shapeData/mediaTexels=NULL`; heap8 +24 B aux frontières menu/START/LOAD/EXIT vs #244B, largest8 stable, 2 `HEADROOM_OK`. START/Entrance intro, caisses/pickups, dialogues/porte275/HUB/EXIT et LOAD slot04 Malwrath 11→7→3→0, trois ripostes triples projectile204 correctement drainées, drop/secret +5XP/EXIT. 101 traces CROSS `copies=4 accounting=1` ; 2 resets `released=18008 empty=1`, 2 menus `0f2c9fc3`, aucun panic/WDT. Timings MOVE et combat proches de #244B sans comparaison A/B strictement contrôlée ; utilisateur confirme ressenti impeccable. `BOUNDARY-INLINE` et positions x projectile décalées restent préexistantes. Le log ne teste pas toute l'automap/event60 ni l'audio.

**PASS matériel ciblé, code gelé au SHA ci-dessus, clôture docs-only puis CI post-doc ; PR #245 review-ready et merge exclusivement utilisateur.** Rapport : `ESP32/MILESTONE_POST244_RENDER_WORLD_POINTERS.md`.




---

<a id="record-4711f9f891de66a0"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1529`

## PR #238, jalon B — cinq champs opaques Render desktop retirés, PASS CYD (29 octobre 2026)

**Statut :** même branche/PR que le jalon A, sans merge intermédiaire, base `main=0883682baa32ae218a6369c2e43b5689060d10dc` ; **code matériel B attribué à la campagne de flash `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`** (jalon A matériel antérieur `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`). CI code B [push #40791105911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791105911) et [PR #40791111176](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791111176) : **SUCCESS 75/75 chacune**.

`Render_t` CYD ne porte plus `unk0`, `viewZOld`, `unk1`, `unk2`, `unk3`, réservés desktop dans `src/Render.h` ; **1364 B** compilés et `[RENDERCORE] INIT ... bytes=1364` relevés sur le CYD (−12 B vs A), `CORE used=2332`. L'ABI desktop et **le véritable `EspPlayerView.viewZOld` sauvegardé** sont conservés. Le premier échec CI de garde hôte était un faux positif `PlayerView.viewZOld` ; correctif de portée sans changer le gameplay. Aucun changement de renderer, SD/PAK, carte, RNG, sauvegarde, caches, framebuffer ou `PlatformVideo_present()`.

**Fichier de test complet :** `device-monitor-261029-185143.log` (1398 lignes), commence après les premières lignes de boot ; la ligne `Engine structs ... Total=2168` attendue n'a donc **pas été capturée**. LOAD slot04 V11/5604 B, arène `14095/c3882516`, FNV monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, exact restore, cache `MAPFLASH REUSE HIT rebuild=no`. Porte113 quatre frames, Malwrath322 trois coups mort, deux attaques triple-projectile `CLEAR` avant dégâts, drop et pickup, secret+5XP, EXIT. START après EXIT, intro `ade0195d`, première frame `71ca7465`, crate127 et pickups, dialogues événements88/89/79 puis 84 cancel sans reprise, porte275, EXIT. **Deux sorties** `RESIDENTRESET released=18008 empty=1`, `menuFNV=0f2c9fc3`, `saveWrite=no`; `shapeData/mediaTexels=NULL`.

**Mémoire (A→B) :** Render 1376→1364 (−12B), heap8 LOAD 112020→112028 (+8 B libre), menu EXIT 157956→157972 (+16B), START cache 112832→112848 (+16B), START dialog journal 110876→110884 (+8B). Largest8 gameplay 86004, menu 110580 ; `RAMBUDGET HEADROOM_OK`. **Chronométrie probe-on comparable :** LOAD LARGE-WARM sprite 37775→33910 µs et total 84756→81621 µs ; premier MOVE après NEXT_WEAPON 117796→115111 µs. Échantillons ponctuels, pas de causalité d'optimisation établie ; surtout ne pas comparer aux retests silencieux. Observations `BOUNDARY-INLINE` (cinq traces), x projectile loggé avec offset restent préexistantes ; pas de HUB CLOSE sur cette campagne, seulement EXIT. Pas de SAVE neuf, full-map, parité pixel exhaustive ou endurance testée.

**Conclusion :** PASS CYD ciblé, code B gelé au SHA ci-dessus ; seuls commits de clôture documentaires après ce test, vérification du diff et de la CI post-doc avant Ready-for-review. Merge à la main par l'utilisateur. Détails : `MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md`. Pour les futurs tests, `pio device monitor --port /dev/ttyUSB0 --baud 115200 --filter default --filter log2file` permet de joindre un seul journal complet.

---




---

<a id="record-7a21f25f999be08f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1543`

## PR #238 — timers raster desktop retirés du Render_t CYD, PASS matériel (28 octobre 2026)

**Base :** `main=0883682baa32ae218a6369c2e43b5689060d10dc` ; **SHA du code flashé selon campagne utilisateur :** `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`. [PR #238](https://github.com/Kharn27/DoomRPG-RE/pull/238), CI code [push #40777521640](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777521640) et [PR #40777530334](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777530334), SUCCESS 75/75 chacune. Aucun SHA binaire sérialisé par le firmware.

Trois horodatages de `Render_render()` desktop (`currentFrameTime`, `horizonFrameTime`, `frameTime`) sont maintenant desktop-only sous `#ifndef DOOMRPG_ESP32`. Le champ `animFrameTime`, les compteurs live de parcours BSP/sprites, l'ABI desktop, la géométrie et le raster natif restent inchangés. Garde hôte `native_render_raster_abi_retirement_host.py` : pas de référence aux champs retirés dans les owners ESP32, assertions `Render_t==1376`, desktop toujours présent. Sur vrai CYD normal, boot `Render=1376 Game=0 Canvas=44 Total=2180`, `RENDERCORE INIT bytes=1376`, soit −12 B de structure ; `heap8=112020` en LOAD et `157956` au menu après EXIT, soit **+8 B libres vs #237**, largest8 `86004/110580`. Ne pas confondre taille de structure et delta heap effectif.

**Parcours matériel validé :** LOAD checkpoint V11 slot04/5604 B arène `c3882516`, monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, flash `REUSE HIT rebuild=no` ; porte113, Malwrath322 et deux ripostes projectile204 triple et drainées avant COMMIT, sprite324 draws4→2→0, pickup, secret +5 XP, HUB EXIT. START après EXIT : intro `ade0195d`, FIRST_FRAME Entrance `71ca7465`, caisse127, Armor Shard, dialogue88 reprenant opcode19, porte275, EXIT. Deux `RESIDENTRESET released=18008 empty=1` ; menu `0f2c9fc3`, sans SAVE, `shapeData/mediaTexels=NULL`.

**Cadence comparable avec probes actifs :** #237 LARGE-WARM sprite/total `37736/84599 µs`, premier MOVE `117793 µs` ; #238 `37775/84756 µs`, MOVE `117796 µs`. START premier MOVE `99869 µs`, pas de ralentissement répété détecté dans ce parcours. Les traces de phase s'arrêtent après 16 échantillons ; ne pas mêler aux LOAD retest de #237 sans probes (MOVE ~90 ms). `BOUNDARY-INLINE`, positions x de projectiles offset et `HUB CLOSE exactHud=NO` demeurent des observations préexistantes et non résolues. Aucune preuve de parité pixel exhaustive, de SAVE neuf, de all-maps ou d'endurance. Détails : `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`.

**Captures Serial moins pénibles, sans modifier le firmware validé :** depuis `ESP32/`, utiliser `pio device monitor --port /dev/ttyUSB0 --baud 115200 --filter default --filter log2file` (ou ajouter le filtre `log2file` dans son moniteur PlatformIO). Le filtre intégré sauvegarde un `platformio-device-monitor-*.log` dans le répertoire de travail / dossier de logs selon la version. Flasher d'abord, lancer l'enregistrement, puis faire **toute** la session de test ; joindre **un seul fichier .log** à la conversation, avec au plus une phrase indiquant le parcours et les anomalies visuelles ressenties. Ne plus interrompre le gameplay pour copier-coller des blocs. Référence : https://docs.platformio.org/en/latest/core/userguide/device/cmd_monitor.html.

**Décision : code gelé au SHA ci-dessus, clôture docs-only**, CI post-doc et Ready-for-review après contrôle ; merge réservé à l'utilisateur.

---




---

<a id="record-08e0f8f17385bb24"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1559`

## PR #237 — retrait des dix compteurs mémoire desktop du shell Render, PASS CYD (28 octobre 2026)

**Version code hardware `ba1f713c620afc5a79b667da1b290c948125525e`**, [PR #237](https://github.com/Kharn27/DoomRPG-RE/pull/237), `main=b90e9dc8b8cc169ba8440ac80d795ad7f0489f31`. CI code push [#40619473318](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619473318) et PR [#40619478493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619478493) **SUCCESS 75/75 étapes**. Aucun fingerprint embarqué du SHA ; attribution par la procédure de flash.

Les dix compteurs des loaders desktop (`mapMemory`, `stringMem`, `eventMem`, `memory`, `bitShapeMemory`, `lineMem`, `spriteMem`, `nodeMem`, `texelMemory`, `mappingMemory`) ne figurent plus dans `Render_t` ESP32, mais restent dans l'ABI desktop. **`paletteMemory` reste** utilisé par le chargeur palette natif. `Render_t=1388` au boot vrai CYD (−40 B), `Game=0 Canvas=44 Total=2192`, framebuffer 38400 B, PSRAM=0. Cache leaf BSP immutable 2048 B de #236 intact ; pas de changement gameplay/raster/sauvegarde/PAK/`PlatformVideo_present()`.

**Preuves sur le normal `esp32-cyd` :** trois LOAD slot04 V11/5604B et EXIT sans SAVE ; restore exact 30 monstres `beaeaccc`, topo `50e16fe3`, pos `e2a9d90a`, arène `c3882516` ; `MAPFLASH REUSE HIT`, porte113, sprite324 4→2→0 draws, combats/ripostes Malwrath (projectiles drainés avant dégâts), drops, pickups, secret +5XP, HUB. START après EXIT : intro `ade0195d`, première frame Entrance `71ca7465`, dialogues88 et79, porte275, caisse et collectibles. À chaque EXIT : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`. `shapeData/mediaTexels=NULL`. Heap8 gameplay `112012/largest86004`, menu `157948/largest110580` : +40 B libre vs #236 à chaque frontière, stable entre LOADs.

**Performances :** initial LOAD avec traces de sprites : LARGE-WARM `37736 µs` sprites / `84599 µs` total, conforme à #236 instrumenté `37950/85205 µs`. Premier MOVE initial `117793 µs` : alerte vérifiée par **deux retests même firmware et même sauvegarde** après épuisement du quota de 16 échantillons ; LARGE-WARM sprites `19814/19920 µs`, total `56644/56538 µs`, premier MOVE `90042/89920 µs`. Ralentissement non reproductible dans cette configuration ; différence probes actifs/inactifs plausible, non isolée causalement, donc ne jamais mélanger ces métriques en A/B strict. FNV frame warm `6f93d442` et `92d59b31` selon contexte : aucune parité pixel exhaustive revendiquée. Les traces `BOUNDARY-INLINE` / décalage de position projectile sont préexistantes, non réglées.

**Décision : PASS matériel ciblé, code figé au SHA ci-dessus, clôture post-test docs-only**, CI post-doc obligatoire puis PR Ready-for-review ; l'utilisateur fera le merge. Pas de test all-maps, endurance ou SAVE neuf. Voir `MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md`.

---





---

<a id="record-5edc8fa45b22c39c"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1644`

## PR #231 — BSP culling natif — PASS CYD 2026-10-26 (code efad8a2ffe018bb8319298e29b20065845c5360e)

`EspNativeRenderGeometry_cullBounds` utilise une `EspNativeRenderCullView` scalaire et des colonnes d'occlusion live, avec scratch local sans mutation de `render->tmpLine`. Test matériel normal START/EXIT, LOAD slot04/Malwrath/EXIT : FIRST_FRAME=71ca7465, portes275/113 OK, sprite324 clip OK, RAM gameplay 113936/86004, menu 159872/110580, nettoyage exact. CI push 40236074792 / PR 40236078052 SUCCESS. Fluidité encore peu nerveuse, mesures non contrôlées ; performance hors scope. Aucun changement de code après le PASS.

---




---

<a id="record-2d29cf421da4cc7f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1650`

## PR #231 — clipping natif sans dernière ABI Render : PASS CYD (25 octobre 2026)

**SHA firmware réellement testé `esp32-cyd` : `1c1a715e8c23f562f53f301b02449e8ada8b09ce`** ; [PR #231](https://github.com/Kharn27/DoomRPG-RE/pull/231), branche `agent/esp32-retire-last-render-clip-abi`, base exacte `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6`. CI du code testé : [push #40215912165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215912165) et [PR #40215950660](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215950660), **SUCCESS** (host différentiel 10 000 cas, garde 23 anciennes ABI Render, builds normal/bringup/trace). Le code testé est gelé, les commits post-PASS doivent rester docs-only.

**API et règle de non-régression :** remplacer les appels ESP32 `Render_clipLine(Render_t*,Line_t*)` par `EspNativeDynamicLineRender_clipLine(Line_s*)`, qui applique la retouche `z` de porte régulière (contexte temporaire `AnimatedClipContext`, match avant/après y compris inversion de sommet, `GEOMETRY-FAULT` si discordance), puis délègue au clip mathématique pur `EspNativeRenderGeometry_clipLine(Line_s*)`. Les trois consommateurs de clipping murs/BSP profondeur/sprites suivent cet ordre. **Exception volontaire :** le clipping géométrique interne de `EspNativeRenderGeometry_cullBounds` reste pur car l'appel historique same-TU ne passait pas par `--wrap=Render_clipLine`. Éviter toute dépendance cachée ou l'extension au culling sans une nouvelle preuve. `src/Render.c` n'est pas modifié ; `src/Render.h` déclare l'ancienne fonction uniquement desktop ; `ESP32/platformio.ini` ne wrap plus ce symbole. Ni gestion de PAK, ni map mutable, ni framebuffer supplémentaire, ni moteur graph desktop restauré.

**Checkpoints matériels reçus :** START/intro `ade0195d`, `INTRODISP recovered=34056`, Entrance `CRC 623f34e4`, arène `14095/c3882516`, `FIRST_FRAME 71ca7465`, PREVIEW MOVE et TURN, dialogue88 opcode8→19, crates127/56, armure `0→8`, porte275 ouverte en quatre frames puis refermée après HOLD/RELEASE ; HUB EXIT sans SAVE, résident vide. LOAD slot04 V11 `5604B`, 30 monstres/topologie/positions restaurés `beaeaccc/50e16fe3/e2a9d90a`, sprite324 `copies=4`, `draws 4→2→0`, porte113 quatre frames + fermeture différée, Malwrath322 deux ripostes animées complètes de trois projectiles204 chacune, deux COMMIT joueur HP `34→30→25` / armure `23→19→14`, shotgun `hp11→8→4→0`, mort/loot, secret +5 XP, puis EXIT sans SAVE et même MENU `0f2c9fc3`. `RESIDENTRESET released=18008 empty=1` sur deux EXIT ; heap8 gameplay sans journal `113936/largest8 86004`, menu `159872/largest8 110580` ; `shapeData`/`mediaTexels` toujours NULL aux frontières tracées. Aucun `WORLD_POST fail`, crash ou divergence RNG constatés.

**Observations hors de #231 :** `NATIVEFRAME BOUNDARY-INLINE` ancien et écart des coordonnées projectile `0x40000000` réapparaissent sans preuve de corruption. Pas de pixel parity exhaustive, SAVE neuf, all-maps/endurance ou preuve A/B de performance. L'utilisateur confirme **« visuellement c'est ok pour moi, pas de régression »** et juge la fluidité acceptable mais peu nerveuse ; previews ~103–116ms MOVE et ~216–232ms TURN, LARGE-WARM ~83–92ms selon parcours, sans causalité attribuée au clipping. L'amélioration de fluidité doit rester un jalon autonome mesuré ; ne pas modifier `PlatformVideo_present()` ou le flash rouge validé sans preuve. Après CI post-doc verte, PR prête pour review/merge **par l'utilisateur exclusivement**.

---




---

<a id="record-61d96eea6fdaa553"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1674`

## PR #230 — pixel ownership des dégâts FRONT/RIGHT, PASS CYD ciblé (25 octobre 2026)

**Firmware normal `esp32-cyd` physiquement validé : code `b1e7733ca81e0dbdf8e40d4586071243426c8a75`**, branche `agent/esp32-damage-cue-border-independence` issue de `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457`, [PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230). CI sur code testé : [push 40139413687](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139413687) + [PR 40139418203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139418203) SUCCESS. **L'essai `f2a3c35c` était FAIL visuel** (fragment de contour rouge restant après extinction du cadre complet), malgré sa CI verte : il ne séparait que la couleur du mélange, sans supprimer le chevauchement des pixels. Le correctif final attribue les 2px du contour (944 pixels) exclusivement au flash, et les bandes directionnelles de 10px à l'intérieur (FRONT 22..31, BACK 88..97, LEFT 2..11, RIGHT 148..157 en coordonnées logiques). Les snapshots/restaurations ont des zones disjointes ; le cadre expire à 500ms indépendamment de la bande (même encore ON). Tests hôte dans `damage_cue_timing_host.c` et `directional_damage_side_host.c` : quatre côtés/corners, chevauchement de hits, ordres inversés d'extinction, bande FRONT encore ON lorsque périmètre déjà éteint, restauration intégrale. Aucun changement gameplay, RNG, PAK, SAVE, allocation ou render world.

**Preuve Serial et visuelle :** LOAD V11 slot04 / Entrance (arène `c3882516`, 30 monstres restaurés), Health Vial, sélection shotgun, porte113, Malwrath sprite322 (trois tirs projectile204 par riposte). `MONSTERRETAL COMMIT` FRONT probe1 : HP 34→29, armure23→18, `DAMAGECUE DONE onMs=122/143 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE 503/500ms`. Puis rotation et PASS_TURN, RIGHT probe2 : HP 29→23, armure18→12, `DAMAGECUE DONE onMs=123/148 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE 504/500ms`. L'utilisateur : « Pour moi c'est ok visuellement ». Heap8 `113768` et largest8 `86004` stables pendant le test, `shapeData/mediaTexels=NULL` au ready. **PASS ciblé FRONT/RIGHT**, sans preuve matérielle LEFT/BACK ou des autres cartes/EXIT/SAVE. Durées des pulses réelles plus longues que leur nominal 85/45ms, et représentation x étrange des logs `MALWRATHPROJECTILE` toujours **hors périmètre**. Code gelé après le test ; seules les docs peuvent changer avant la vérification CI et mise à disposition pour merge utilisateur (jamais merger automatiquement).

---




---

<a id="record-8d24de70e2383267"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1708`

## PR #229 / Jalon H — transformation caméra 2D sans Render_t : PASS CYD (24 octobre 2026)

**Code matériel testé `54b4f8db43c297a2e9b6a6c6d1fd9992c62842d6`**, `esp32-cyd`; base main `d249bb5ab6002e93b498bf12459162b4f502f7c5`, branche `agent/esp32-native-point-transform`, [PR #229](https://github.com/Kharn27/DoomRPG-RE/pull/229). CI push [40088929517](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088929517) et PR [40088986033](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088986033) SUCCESS. `Render_transform2DVerts` desktop-only ; `EspNativeRenderGeometry_transformPoint` à six coefficients 2D scalaires + pointeurs x/y, calcul legacy conservé, z inchangé. Host différentiel 10 000 cas/four cardinals/matrices fractionnaires, guard **19 ABI retirées, 4 actives**.

**Serial START/EXIT :** INTRO `ade0195d`, Entrance CRC `623f34e4`, arena `14095/c3882516`, FIRST_FRAME `71ca7465`, mouvements/rotations/strafe, crate `first254 BREAK_REMOVE`, dialogue event88 opcode8→19 stateMutation1, armure 0→8, porte275 fermeture différée, EXIT `RESIDENTRESET released18008 empty=1`, menu `0f2c9fc3`.

**Serial LOAD/EXIT :** slot04 V11 5604B, état exact 30 monstres/positions/topologie, activation13→14, porte113, sprite324 multi-copies, Malwrath sprite322 attaque triple projectiles204 à trois reprises ; HP joueur 34→30→26→20 / armor23→19→15→9, shotgun HP monstre 11→8→5→0, mort ; aucun drop sur cet essai, pickup santé et cartouches. EXIT `empty=1`, menu `0f2c9fc3`, heap8 stable gameplay `113768` avant journal et menu `159704`, `shapeData/mediaTexels=NULL`.

**À suivre sans modifier ce jalon :** ressenti d'un gameplay plus nerveux (les previews restent ~93–107ms MOVE et 189–208ms TURN, pas de causalité A/B), différence de représentation de x dans le log projectile, délais `DAMAGECUE` et rareté des caisses piégées (2/256 dans le legacy). Aucun changement de cadence, RNG, PAK, gameplay, SAVE ou cache. Le test sur vrai CYD porte seulement sur ces deux parcours. Gel code H, docs-only après PASS avant nouvel extrait.

---




---

<a id="record-ee9a9d3d4d34d52f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1730`

## PR #228 / Milestone F — colonne d'occlusion native indépendante de Render_t : PASS CYD ciblé (24 octobre 2026)

**SHA de code réellement testé en firmware normal `esp32-cyd` : `bd34c15e2e9c290deaebe5219ac27660b36ac512`** sur [PR #228](https://github.com/Kharn27/DoomRPG-RE/pull/228), branche `agent/esp32-native-column-occlusion`, issue de `main=c2e3198d1574e411d99066c80258b5fc3e0ea709` (#227 mergée). CI de ce SHA : [push #40082658226](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082658226) et [PR #40082706235](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082706235) **SUCCESS** (test différentiel 10 000 cas/four cardinals, garde des ABI, trois builds normal/bringup/trace). Aucun test local ou hardware non fourni n'est revendiqué.

**Contrat permanent :** l'ABI `Render_occludeClippedLine(Render_t*, Line_t*)` devient uniquement desktop, corps original conservé dans `src/Render.c`. La nouvelle `EspNativeRenderGeometry_occludeProjectedSpan(int*, int, int)` accepte le tableau de colonnes explicitement possédé par le caller et deux extrémités projetées 16.16, avec arrondi/intervalle semi-ouvert identiques ; elle est appelée par les deux consommateurs BSP natifs. Le test host compare les colonnes et leur sentinelle face au desktop, incluant segments fractionnaires, et `native_render_raster_abi_retirement_host.py` protège les **17 symboles** Render retirés. Six primitives de géométrie historiques restent actives (transform, clip, projection, cull, column reset) ; aucun changement à leurs signatures. Aucune allocation supplémentaire, aucun changement à `Render_t`, aux textures PAK, aux états mutables, à l'input, aux animations ou aux RNG.

**Deux preuves Serial du vrai classic CYD :** (1) START/INTRO `ade0195d` → dispose `34056 B` → `/intro.bsp` `CRC 623f34e4`/arena `14095/c3882516` → première frame `71ca7465`, déplacements, Armor Shards `0→4→8`, porte275 quatre frames, dialogue opcode8 annulé sans état muté, EXIT sans SAVE. Journal dialogue libéré `recovered=1144 activeAtTeardown=0`, résident `released=18008 empty=1`. (2) LOAD V11 slot07/5604 B, 30 monstres et topologie/positions restaurés exactement, activation 22→24, porte160, attaque du sprite7 après animation `HP joueur 30→27/armor 10→8`, tirs pistolet sur sprite7 `HP6→3/ammo38→37` puis sprite6 `HP8→2/ammo37→36`, dernier monster attack `MISS-COMMIT` sans dégâts avec RNG engagé, EXIT sans SAVE. Sur les deux parcours : `shapeData=mediaTexels=NULL`, heap8 gameplay `113768/largest8 86004` avant journal et menu final `159704/largest8 110580` stable, FNV menu `0f2c9fc3`.

**Réactivité signalée :** l'utilisateur ressent un gameplay « un peu moins nerveux ». Previews MOVE ~102–132 ms, rotations ~220–225 ms/2 frames, strafe ~201–218 ms/2 frames ; attaque ennemie `phaseMs=500`, et un tap pendant le tour monstre explicitement rejeté `COMBAT-INPUT-BLOCK queued=no`. Aucun benchmark A/B ni élément suffisant pour attribuer une baisse de réactivité à l'extraction de l'occlusion ; audit distinct, sans retoucher le code hardware testé.

**Clôture :** PASS fonctionnel **ciblé**, non preuve de vitesse identique, de pixels exhaustifs, de SAVE neuf ou de toutes cartes ; `NATIVEFRAME BOUNDARY-INLINE` connu, sans nouvelle anomalie. Code gelé au SHA `bd34c15e2e9c290deaebe5219ac27660b36ac512` ; commits suivants docs-only, vérifier la CI post-doc avant Ready for review, merge réservé à l'utilisateur.

---




---

<a id="record-dca5981110454c9f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1744`

## PR #227 / Milestone E — ABI Render span-mode desktop-only : PASS classic CYD (24 octobre 2026)

**SHA de code testé sur vrai classic CYD par logs Serial, environnement normal `esp32-cyd` : `40e2d2c2a74a0362617d15daf2d49526e9f54cf2`**, même [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), même branche `agent/esp32-retire-solid-bg-render-abi` ; `main` de base `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`. **CI du SHA** : [push #40022218390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022218390) SUCCESS, [PR #40022225349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022225349) SUCCESS. Tests host, dont garde des ABI raster et test différentiel des primitives géométriques, plus builds normal, bringup et trace PASS. Aucun test matériel non transmis ni build local revendiqué.

**Contrat permanent / frontière retirée :** `Render_getSpanMode` et `Render_SpanMode0..9` ne doivent plus apparaître dans l'ABI ESP32. Leurs 11 prototypes dans `src/Render.h` restent sous `#ifndef DOOMRPG_ESP32`; les 11 corps desktop et le dispatch `spanFunction` sont conservés inchangés dans `src/Render.c` comme oracle. `ESP32/test/native_render_raster_abi_retirement_host.py` interdit maintenant **16 anciens symboles** raster/background/span aux sources et headers CYD, incluant les 5 du précédent milestone. Le host différentiel de géométrie compare toujours 10 000 cas seedés/quatre orientations sur **7 primitives actives** du propriétaire natif `ESP32/src/esp_render_geometry_primitives.c`. Rien n'a été remplacé par des pixels pleins legacy, décompression ZIP runtime, `shapeData`, `mediaTexels`, ni création d'allocation map-wide ; BSP natif, renderer PAK et `Render_t` conservés. **Ne pas désactiver les 7 primitives géométriques actives sans milestone dédié et nouveau contrat de scratch/per-frame.**

**Régression matériel START→EXIT vérifiée :** MENU armée `fec57f30`, INTRO première frame `ade0195d`, dispose `recovered=34056`, Entrance CRC `623f34e4`, arena `14095 B / c3882516`, première scène monde `71ca7465`, gameplay `heap8=113768/largest8=86004` stable. Deux Armor Shards `0→4→8` ; porte275 `DOORANIM` ouverture puis fermeture HOLD/RELEASE post-monster-turn ; dialogue event82 `opcode8→opcode19 stateMutation=1`, deuxième dialogue puis `DIALOG-CANCEL resume=no mutation=no`. Sortie sans SAVE, journal dialogue `recovered=1144 owner=none`, `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest8=110580` stable (deux `ALIVE`).

**Régression matériel LOAD V11→EXIT vérifiée :** slot07 V11 `5604 B`, carte1, 30 monstres restaurés, `22→24` actifs, topologie et positions exactes avec `legacyReplay=0/0/0`, porte160 quatre frames. Après `MONSTERATKVIS COMPLETE`, sprite7 inflige `HP 30→27 / armor 10→8`; tir pistolet sur sprite7 : `HP 6→3/armor 4→2/ammo 38→37`. Tir suivant sur sprite6 : `HP 8→1/armor 2→0/ammo 37→36`, puis riposte `MONSTERPOSTMOVE` animée et commise `HP joueur 27→25/armor 8→6`. `MONSTERCOMBAT COMMIT rollback=closed`, probe en rollback sans gameplay mutation, `HITFX gameplayRng=untouched`. Gameplay `heap8=113768/largest8=86004` constant sur plusieurs `ALIVE`, second EXIT `released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest8=110580` constant sur deux `ALIVE` ; aucun SAVE écrit. `shapeData/mediaTexels=NULL` aux frontières contrôlées.

**Limites et suite :** PASS pour ces parcours, pas parité générale de toutes les cartes, nouveau SAVE ou test d'endurance. `NATIVEFRAME BOUNDARY-INLINE` demeure le fallback BSS connu et `DIALOGCHAIN activeAtTeardown=1` possède une libération explicitement loggée ; ils ne signalent pas de régression constatée. Variabilité des frames de cache/intro due aux timings et chemins d'accès : ne pas prétendre une divergence de pixels sur ces seuls FNV. **SHA `40e2d2c2` du C validé gelé**, modifications ultérieures docs-only, CI post-docs obligatoire, PR à rendre merge-ready sans merger `main`. Le PASS précédent du Milestone D sur `1c480682` reste documenté séparément ci-dessous.

---




---

<a id="record-f75bd43e50944f7a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1758`

## PR #227 / Milestone D — Solid BG Render inutilisée retirée : PASS CYD (23 octobre 2026)

**Code firmware normal `esp32-cyd` matériellement testé : `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`**, branche `agent/esp32-retire-solid-bg-render-abi`, [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), à partir de `main=89b7fa27732cababdbe83f8d89ba1ccf649bae4a` (merge PR #226). [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020264072) et [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020315456) **SUCCESS**, tests différentiels et des ABI retirées PASS, trois firmwares compilés. Le code testé est gelé ; seules les docs peuvent changer avant la clôture.

**Contrat permanent :** `Render_renderFloorAndCeilingSolidBG` était une fonction non liée au firmware malgré sa définition ESP32 dans `esp_render_geometry_primitives.c`. Son corps natif a été retiré, son prototype `src/Render.h` est à présent desktop-only, son vrai corps `src/Render.c` est préservé comme oracle. Le gardien `native_render_raster_abi_retirement_host.py` interdit sa résurrection aux côtés des quatre raster ABI retirées par #226. Le host différentiel `render_geometry_host.py/.c` exerce toujours les **sept primitives géométriques encore actives** sur 10 000 cas seedés et les quatre orientations. **Ne pas retirer ni changer directement ces sept fonctions :** les renderers world/BSP/sprite utilisent encore leurs ABI `Render_t` ; leur désengagement exigera un nouveau contrat de frame-scratch et des tests exacts. Les couches compactes PAK, `EspMapRuntime`, plans natifs, rendu, monster-turn, dialogue, framebuffer 38 400 B, RNG et mémoire ne changent pas dans cette PR.

**Témoins Serial fournis, vrai classic CYD :** START depuis `MENU_MAIN` armée `fec57f30`, PlayerState fresh `e745fce9`, première intro `ade0195d`, `INTRODISP recovered=34056` ; Entrance `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, première world frame `71ca7465`. Déplacements jusqu'à tile839, Armor Shard 0→4, dialogue `event82 opcode8` et continuation `opcode19 stateMutation=1`. EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, MENU final `0f2c9fc3`, heap8 `159704/largest 110580`.

Deuxième parcours LOAD réel V11 slot07 (5604 B), `81` ressources consommées et 30 monstres restaurés, activation `22→24`, porte160 animée 4 frames, riposte après animation HP joueur `30→27` / armure `10→8` ; tir au pistolet sprite7 HP `6→3` / armure `4→2`, balles `38→37`, `gameplayRng=untouched` pour HITFX ; heap8 gameplay `113768/largest 86004` stable sur cinq `ALIVE`. Second EXIT : `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest 110580` stable sur deux `ALIVE`, toujours sans SAVE. `shapeData=mediaTexels=NULL` à toutes les frontières observées.

**Interprétation et limites :** PASS ciblé sans panic/reboot ni anomalie RNG observée. `NATIVEFRAME BOUNDARY-INLINE` est connu. `DIALOGCHAIN activeAtTeardown=1` marque un journal de reprise encore actif au reset, **libéré avec `recovered=1144`**, et ne démontre ni fuite ni rollback fatal exact. Les FNV des frames de cache ou de fin d'animation ne sont pas garanties cross-boot. Pas de SAVE nouvellement écrit, autres cartes ou fatal teardown testés. Après PASS, **aucune modification au C testé** ; commits docs-only, CI verte, PR merge-ready, merge par l'utilisateur.

---




---

<a id="record-e716ee20a6cce5c5"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1772`

## PR #226 / Milestone C — Derniers rejets raster Render retirés, PASS CYD (23 octobre 2026)

**SHA du code réellement testé sur classic CYD, firmware normal `esp32-cyd` : `71244d1ca94a56c1eb01cecf75c192de95a9c9dc`**, branche `agent/esp32-retire-legacy-plane-test-abi`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), base PR `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. CI de ce SHA [push #39844070050](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844070050) et [PR #39844080187](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844080187) **SUCCESS**, incluant tests host et trois builds. Budgets RAM/flash inchangés : normal **49536/825497 B**, bringup **49688/846301 B**, trace **49584/842265 B**. Aucun build local ni test matériel non fourni par l'utilisateur n'est revendiqué.

**Contrat permanent** : `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` sont des API desktop de référence **absentes de l'ABI ESP32**. Leurs prototypes restent sous `#ifndef DOOMRPG_ESP32` dans `src/Render.h` ; les implémentations d'origine demeurent dans `src/Render.c` uniquement desktop. Le fichier **`ESP32/src/esp_legacy_render_reject.c` n'existe plus** et ne doit jamais revenir : `ESP32/scripts/build_engine.py` bloque sa résurrection pour tout profil. Le test `ESP32/test/native_render_raster_abi_retirement_host.py`, lancé par `.github/workflows/esp32-cyd.yml`, vérifie desktop oracle, gardes des prototypes, absence de références dans toutes les sources et headers natifs, vrai propriétaire `esp_render_geometry_primitives.c` intact. Les anciens tests plane-`*_Test` et BSP/map vérifient eux aussi l'absence du TU. **Ne pas rebrancher les chemins de rendu legacy ni leurs allocations map-wide ; `EspMapRuntime`, planes PAK-native, framebuffer partagé, états mutables compacts restent les propriétaires.** Les véritables primitives géométriques `Render_initColumnScale`, `Render_cullBoundingBox`, projection et clipping n'ont pas été retirées par ce milestone. Le prochain chantier éventuel est de remplacer leurs dépendances résiduelles à `Render_t`, sous un nouveau contrat testable, pas de les supprimer aveuglément.

**Serial physique START→EXIT** : boot sans PSRAM, PAK 241, framebuffer 160×120/38400 B, Render 1532/Game 0/Canvas 44, MENU `0f2c9fc3`, START `fec57f30`, intro première frame `ade0195d`, dispose +34056 B ; Entrance CRC `623f34e4`, arena **14095/`c3882516`**, FIRST_FRAME `71ca7465`. Deux Armor Shards `0→4→8`, porte275 animée quatre frames puis fermeture différée, dialogue **event79 opcode26** puis `DIALOGCHAIN RESUME opcode19` et medkit. `DIALOGCHAIN OWNER-RELEASE activeAtTeardown=1 recovered=1144` signale journal de continuation encore actif au reset mais mémoire récupérée, `RESIDENTRESET released=18008 empty=1`, menu final `0f2c9fc3`, heap8 **159704/largest 110580** stable. `NATIVEFRAME BOUNDARY-INLINE` est un fallback connu, pas une nouvelle assertion de corruption.

**Serial LOAD→combat→EXIT** : slot07 V11 5604 B, 30 monstres/topologie/position/activation/drops exacts restaurés et **22→24** actifs après apparition, porte160, mouvement/strafe, contrôles armes `1→2→3→2`. Monstre sprite7 attaque, rendu d'attaque terminé avant riposte `MONSTERRETAL COMMIT`, HP joueur **30→27** et armure **10→8** ; riposte au pistolet `weapon=2` avec coup réussi sur monstre HP **6→3**, armure **4→2**, ammo **38→37**, `HITFX gameplayRng=untouched`. Heap8 gameplay **113768/largest 86004** stable sur plusieurs `ALIVE` jusqu'à 183 s. **Second EXIT après LOAD confirmé**, `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 menu **159704/largest 110580** jusqu'à 188 s, `saveWrite=no`.

**Frontière de preuve** : PASS du retrait raster et des deux retours menu ; aucune nouvelle écriture SAVE, aucune autre BSP, aucun fatal teardown testés. Ne pas comparer la FNV de la dernière frame animée de l'intro entre deux cadences tactiles différentes. Après ce PASS, **code `71244d1c` gelé, commits docs-only et CI verte avant merge-ready** ; ne jamais merger automatiquement dans main.

---




---

<a id="record-2f0c35bcde36c3b1"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1798`

## PR #226 — Entrées Render planes *_Test retirées : contrat et PASS CYD (22 octobre 2026)

**Code testé sur firmware normal `esp32-cyd` : `ba758095e82e594c232c410f737e005ccae518fc`**, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226) sur `agent/esp32-retire-legacy-plane-test-abi`, base `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. [CI push #39686642437](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686642437) et [PR #39686742624](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686742624) **SUCCESS**, budgets statiques inchangés **49 536/825 497 B** (normal), **49 688/846 301 B** (bringup), **49 584/842 265 B** (trace).

**Contrat permanent** : les trois fonctions de test desktop `Render_renderFloorAndCeilingBG_Test`, `Render_drawPlane_Test`, `Render_spanPlane_Test` ne doivent plus être des ABI ESP32 : ni stub `esp_legacy_render_reject.c`, ni prototype visible sous `DOOMRPG_ESP32`, ni référence dans les sources natives. `Render.h` garde les prototypes desktop seulement et `src/Render.c` garde les implémentations d'origine comme oracle. Les plans du monde sont toujours rendus via les propriétaires natifs compacts et le PAK ; **ne pas réintroduire `mediaTexels` map-wide ni utiliser les entrées *_Test comme raccourci**. La CI exécute `native_render_plane_test_retirement_host.py` pour bloquer toute réapparition. Aucun remplacement fonctionnel, changement gameplay, allocation framebuffer, RNG, asset source, cadence de `present()` ou mutation World.

**Preuve Serial reçue** : CYD réel sans PSRAM, PAK 241 entrées, framebuffer 160×120 RGB565 / 38 400 B partagé ; `Game=0`, `Canvas exports=0`, `Render=1532`. MENU_MAIN `0f2c9fc3`, START `fec57f30`, INTRO initial `ade0195d`, dispose `34056 B` sans changer le framebuffer ; Entrance CRC `623f34e4`, arena **14095 / `c3882516`**, `FIRST_FRAME=71ca7465`, `FRESH-VISIBLE` ; deux Armor Shards (0→4→8), porte 275 animée, déplacement jusqu'au dialogue opcode26 événement79, continuation native et Sm Medkit. `ALIVE heap8=113768 largest8=86004` stable avant dialogue ; `DIALOGCHAIN` journal de **1128 B** libéré à EXIT (`activeAtTeardown=1` = journal transactionnel encore actif, détruit au reset), `RESIDENTRESET released=18008 empty=1`, retour MENU_MAIN FNV `0f2c9fc3`, puis quatre `ALIVE heap8=159704 largest8=110580` sans dérive observée.

**Limites du PASS** : pas de test nouveau des LOAD/SAVE V11, combat, mort joueur, reboot, fatal root teardown, rollback sur échec de rendu, ni preuve exhaustive multi-session ou pixel par pixel. `BOUNDARY-INLINE` déjà connu et variation des états RNG/cache ne sont pas des régressions attribuables ici. Le **SHA de code hardware est gelé** ; seuls les documents sont modifiés après les logs, et la PR ne devient merge-ready qu'après CI docs-only verte. L'utilisateur effectue lui-même le merge.

---




---

<a id="record-cf6d79e09f70c20c"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1822`

## PR #225 — Render_setGrayPalettes retiré : PASS CYD ciblé (21 octobre 2026)

**SHA de code firmware normal testé sur classic CYD : `3acd358e15a13430e8aa991f2797da73d75ac91f`**, branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225). [CI push #39677462114](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677462114) et [PR #39677472767](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677472767) **SUCCESS**. Statique normal **49 536 B RAM / 825 509 B flash**, bringup **49 688 / 846 317 B**, trace **49 584 / 842 261 B**.

**Contrat permanent** : suppression de la fonction desktop `Render_setGrayPalettes` du bridge natif ESP32. Son ancien comportement mutait `mediaPalettes` et les couleurs floor/ceiling (et les `mediaPlanes` desktop), donc ne doit jamais être réintroduit comme mutation implicite des buffers carte. Aucun usage dans les sources/headers ESP32 d'après le test `native_render_gray_retirement_host.py` qui inspecte les références non commentées ; l'API desktop dans `src/Render.h` reste disponible uniquement côté non-ESP32 et le vrai corps `src/Render.c` est inchangé, FNV **`6ff4291e`**. Tout nouvel effet grayscale natif doit être un autre jalon, avec propriétaire explicite et buffers bornés.

**Serial normal, ce SHA** : BOOT `PSRAM=0`, PAK **241 entrées**, palette `3280/6560 B`, RGB565 framebuffer partagé **38 400 B** ; `RENDERSTART used=6576 heap8=163300`; MENU_MAIN FNV **`0f2c9fc3`**, `ALIVE heap8=154860 largest8=110580` sans dérive sur échantillons jusqu'à 180 s. START `fec57f30`, `[MAINMENU] Runtime cleanup gained=8440`; première frame INTRO **`ade0195d`**, `INTRODISP recovered=34056`; `/intro.bsp` CRC `623f34e4` arena **14095/c3882516**, `FIRST_FRAME=71ca7465` ; session `FRESH-VISIBLE/READY`, MOVE `904→872→840`, TURN `64→128`, MOVE `840→839→838` ; armure ramassée `0→4→8`, porte **275** ouverte par SELECT avec 4 frames d'animation. Gameplay `ALIVE heap8=113768 largest8=86004`, `shapeData/mediaTexels=0`; HUB System EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, cleanup `gained=0`, menu FNV **`0f2c9fc3`**, `ALIVE heap8=159704 largest8=110580` après retour.

**Ne pas surinterpréter** : `LARGE-LEARN-HOT` durant warm cache, frames d'entraînement cache non constantes et `BOUNDARY-INLINE` déjà connu n'invalident pas ces checkpoints ; absence de perte mémoire observée uniquement sur fenêtres transmises. Pas de LOAD V11, SAVE neuf, combat, teardown fatal du root ni preuve photo des couleurs dans ces logs. **PASS de non-régression hardware de ce périmètre seulement**. Le SHA `3acd358e` reste gelé ; docs-only après PASS ; pour continuer sur cette branche, nouveau SHA de code, CI complète puis test matériel nouveau. Aucun merge automatique.

---




---

<a id="record-4d4dba818ccfd722"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1834`

## PR #225 — Palette Render native privée : PASS CYD (21 octobre 2026)

**SHA firmware normal réellement testé : `2080e250a0c60d81d3304988d8c89ea9fd328f7b`**, sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225). [CI push #39675709558](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675709558) et [CI PR #39675715983](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675715983) **SUCCESS**. Normal `esp32-cyd` **49 536 B RAM / 825 517 B flash**, bringup **49 688 / 846 321 B**, trace **49 584 / 842 269 B**. Nouvelle API privée `static EspNativeRenderStartup_loadPalettes` appelée uniquement par `EspNativeRenderStartup_initialize`, ancienne ABI `Render_loadPalettes` exclue côté ESP32 ; fonction source originale conservée à l'octet près hormis déclaration, FNV normalisé **`3573ad2c`**, tests C **4096 cycles** avec pixels RGB565/replacement et `paletteMemory`, startup FNV normalisé **`f6343a76`**. Le loader reste PAK, pas de réouverture du ZIP.

**Hardware logs de ce SHA** : classic CYD ESP32-D0WD-V3 **sans PSRAM**, `PAK entries=241`, `/palettes.bin=6564`, `[RENDER] palettes loaded entries=3280 bytes=6560`, framebuffer `160x120 RGB565 38400` partagé, `RENDERSTART result=1 used=6576 heap8=163300`. MENU_MAIN FNV **`0f2c9fc3`** et `ALIVE heap8=154860 largest8=110580` répété jusqu'à 125s. START initial `fec57f30`, `[MAINMENU] Runtime cleanup gained=8440` sans champs legacy ; intro `ade0195d` puis disposition `recovered=34056` ; `/intro.bsp` CRC `623f34e4` arena `14095/c3882516`, première frame mondiale **`71ca7465`**, HUD 30/30 ; mouvements `904→872→840`, rotation `64→128`, déplacements `840→839→838`, pickup armure **0→4→8** ; gameplay `heap8=113768 largest8=86004`. HUB/SYS EXIT sans SAVE : `RESIDENTRESET released=18008 empty=1`, cleanup `gained=0`, menu FNV **`0f2c9fc3`**, heap après EXIT **159704**, largest8 **110580**. `shapeData/mediaTexels=0` aux frontières.

**Portée exacte** : PASS de non-régression boot, palettes, menu, intro, première scène, gameplay pickups et EXIT. Non couverts sur ce code : LOAD après EXIT, SAVE neuf, combat, teardown fatal root, preuve photographique de pixels ou recherche exhaustive de fuites. La diversité des graines RNG entre boots ne prouve pas une divergence. Code matériel `2080e250` gelé, clôture docs-only ; un jalon ultérieur sur la même branche impose CI et nouveau test CYD. Pas de merge automatique.

---




---

<a id="record-e07b60642150153a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1844`

## PR #225 — Render_freeRuntime retiré, cleanup natif à deux appelants : PASS CYD (21 octobre 2026)

**Nouveau SHA réellement testé en firmware normal `esp32-cyd` : `3b551a6d0c17f28b392fe04675f5f428b4d545a8`**, branche `agent/esp32-retire-render-free-abi` ([PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), base main `61bf1519730af5d81aeef5faeeba31bed210bfac`). [Push CI #39650761704](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650761704) et [PR CI #39650771777](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650771777) **SUCCESS**, trois environnements : RAM/flash normal **49 536/825 529 B**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**.

**API retenue** : `Render_freeRuntime` n'est plus un export ESP32, remplacé par `EspNativeRenderRuntime_releaseCompatibility(Render_t*)` pour **deux cycles de vie** : `DoomRPG_esp32ReleaseMainMenuMemory` (START) et `EspNativeEngineRoot_releaseRender` (teardown fatal). Son nettoyage des slots compatibilité `Render` conserve strictement l'ordre de `SDL_free` et des affectations NULL, sans gérer les compact immutable map arenas ni le framebuffer partagé. La première tentative strictement privée du root (`4b6c93d`) a été corrigée après échec CI : START est un appelant indispensable. FNV de parité `8042d34c` (`Render_freeRuntime`) et `7e988863` (`Render_free`) ; tests C sur les vrais corps **4096 cycles START**, **4096 cycles destructeur**, plus failure guards, partiel/complet/shared/owned/freePtr.

**Serial CYD exact du nouveau code** : MENU `fec57f30`, `[MAINMENU] Runtime cleanup ... gained=8440 heap8=154860->163300`, puis intro `ade0195d` et `INTRODISP recovered=34056` ; Entrance `CRC 623f34e4`, arena `14095/c3882516`, `FRESH-VISIBLE/READY`, ramassage Armor Shards `armor 0→4→8`; premier HUB/System/EXIT `RESIDENTRESET released=18008 empty=1`, `[MAINMENU] ... gained=0`, MENU `0f2c9fc3` ; premier LOAD slot07 V11/5604 B `world=...restored-exact`, `MONSTERSTATE RESTORE rngCalls=0`, 22 monstres activés, `RESUME-VISIBLE/READY` ; PASS_TURN, porte160 quatre frames, activation 22→24, attaque du sprite7 avec `MONSTERATKVIS COMPLETE` puis `MONSTERRETAL COMMIT HP30→27 armor10→8` et `DAMAGECUE DONE delayed=no` ; second HUB/System/EXIT, `released=18008`, `gained=0` et menu FNV `0f2c9fc3`. Heap de gameplay **113 768 B**, largest8 **86 004 B** stable dans les `ALIVE` transmis ; après chaque EXIT **159 704 B**, largest8 **110 580 B**. `shapeData/mediaTexels=0` aux frontières.

**Limites / prochain milestone** : il s'agit d'un **PASS de régression sur matériel**, pas d'un test du teardown fatal `DoomRPG_FreeAppData` sur CYD (preuve hôte seulement) ; pas de nouveau SAVE, reboot, mort joueur, ni garantie de fuite universelle. Le SHA testé `3b551a6` doit rester immuable ; même branche possible pour un futur jalon, mais **nouveau SHA = nouvelle CI + nouveau hardware test**. Le PASS précédent de `Render_free` concernait `dfd77e6` et est conservé ci-dessous. Clôture uniquement documentaire, pas de merge automatique.

---




---

<a id="record-04f8efcbc41bf038"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1878`

## PR #224 — Render_startup 1→0 + premier LOAD après EXIT : PASS matériel ciblé (20 octobre 2026)

**Dernier code CYD normal testé** : `0686740c1361068f3c96d05eab95e4713b37aa49`, [PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), base main `6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`. [CI push #39343404155](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343404155) et [PR #39343408609](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343408609) **SUCCESS**, trois profils et audits ELF. Normal : RAM statique **49 536 B**, flash **825 537 B**. `Render_startup` retiré de l'ABI ESP32, corps privé `EspNativeRenderStartup_initialize` dans `render_startup_bridge.c`, FNV de parité C **`f6343a76`**, hôte 4096 succès et 5 échecs fail-closed. L'ancienne chaîne de log `Render_startup result=1` ne signifie pas un export.

**Correction écran LOAD** : état `facing.dirty` réarmé par reset de session après SYS EXIT provoquait, sur le premier `Esp32PlatformVideo_present` du sélecteur LOAD, un repaint `k.bmp` gris sur les 20 premiers pixels de hauteur via l'ActionEngine gameplay, malgré l'effacement complet 160×120 par SAVESLOTS. La composition gameplay est désormais autorisée seulement quand `EspNativeResidentGameplay_isActive()`, les menus et transitions se présentant directement. Host C vérifie 4096 passages + test réel du wrapper/compositeur de dégâts, sans modifier gameplay/PAK/RNG. Code final `0686740c` = correctif de comportement `98f748b0` et deux commits tests seulement.

**PASS visuel réel** : boot normal (Canvas44, Render1532, Game0), framebuffer 160×120 / palette3280, MENU FNV **`0f2c9fc3`** ; START intro **`ade0195d`**, `INTRODISP recovered=34056`, map Entrance CRC **`623f34e4`**, arena **`14095/c3882516`**, `shapeData=mediaTexels=NULL`, gameplay READY et `heap8=113768 largest8=86004` stable. Mouvements/rotation, Armor Shard `0→4` ; SYS EXIT `released=18008 empty=1`, MENU FNV canonique, `heap8=159704`; **première ouverture LOAD directement après EXIT** `SAVESLOTS MAIN-OPEN` et confirmation utilisateur : **plus de barre grise**. `MAPFLASH REUSE MISS cachedMap=2` explique le chargement initial de 14,67 s dû à une recopie ponctuelle de partition ; ne pas le confondre avec la latence de gameplay à chaque action.

**Non revérifié sur ce SHA** : BACK→LOAD, OPTIONS, LOAD effectif V11 et combats (présents sur le code précédent `82b08e4d`), nouveau SAVE, mort joueur, reboot, teardown fatal. Le retard ressenti **300–400 ms entre actions hors combat** demeure un sujet séparé ; aucun changement de cadence ni de touches ici. Clôture post-PASS **docs-only** ; ne pas merger automatiquement.

---




---

<a id="record-067b312ac70695be"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1890`

## PR #223 — Render_setup 1→0 : PASS CYD / observation réactivité (20 octobre 2026)

**Référence matérielle la plus récente** : code `esp32-cyd` **`eb93bf2fefe3aa48cd87b933648d3a84c78f9743`**, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base main `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. [CI push #39338723652](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338723652) et [PR #39338727944](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338727944) **SUCCESS** : normal **49 536 B RAM / 825 525 B flash** ; bringup/trace compilent et passent audits. `Render_setup` n'est plus une ABI ESP32 et son corps est privé au layout natif `EspNativeEngineLayout_setupRender`, FNV source `ec9d1151`. Test vrai C hôte **4096** cycles dimensions paires/impaires + reset allocations + trois OOM. Dimensions CYD `160x80@0,20` et trois tableaux 1280 B inchangés, ainsi que Canvas layout FNV `9166e429`.

**Serial normal confirmé** : `[RENDERCORE] SETUP ... arrays=1280B`, `[LAYOUT] READY`, `Render_startup result=1`, menu FNV `0f2c9fc3` ; START → intro `ade0195d` → libération 34056 B → Entrance CRC `623f34e4` / arena `14095/c3882516`, jeu neuf, deux Armor Shards, porte275 ; EXIT sans SAVE → `RESIDENTRESET released=18008 empty=1` → menu original ; LOAD slot07 V11 / 5604 B, 30 monstres, 22 actifs puis 24, `world=...restored-exact`, porte160 animée, ripostes réelles et esquives, Pistol tue sprite6 `hp8→2→0`, Pistol puis Axe tuent sprite7 `hp6→3→0` avec drop `type6 subtype1` et GIBFX. `shapeData/mediaTexels=0` aux frontières. `heap8=113768 largest8=86004` stable pendant jeu neuf et LOAD/combat jusqu'à 144 s observés. Le `NATIVEFRAME BOUNDARY-INLINE` est un fallback historique borné.

**Point de suivi gameplay input/animations** : utilisateur ressent une perte de nervosité et doit retapoter depuis l'ajout des animations ; confirmation concrète `COMBAT-INPUT-BLOCK tap=8/9 queued=no` pendant `MONSTERATKVIS` 500 ms, `DAMAGECUE delayed=yes` sur certains overlays, mouvements ~100–125 ms et rotations ×2. Les événements tactiles en combat bloqué ne sont pas bufferisés : **pas une panne de touch matériel établie**, mais une politique d'input qui peut rendre les commandes perdues perceptibles. Traiter comme jalon ergonomie distinct : audit input ownership et tour/animations avant tout tampon borné, sémantique fail-closed, pas de mutation anticipée ou de RNG déplacé, pas de boucle FPS aveugle. `MENUTOUCH MISS` isolé hors carte ≠ blocage combat.

**Portée** : pas de nouveau SAVE, mort joueur, reboot, fatal teardown ou EXIT après LOAD. Aucun changement de code après PASS : uniquement documentation de ce SHA ; tout milestone suivant demande CI et nouveau test CYD. Pas de merge dans main.

---




---

<a id="record-96251af697559f1b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1902`

## PR #223 — constructeur Render_init 1→0 : PASS matériel (20 octobre 2026)

**Référence matérielle la plus récente** : code normal `esp32-cyd` **`19f52749b18cf60cc14ecbacd2a32e4756aac2b1`**, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223) sur branche `agent/esp32-retire-final-canvas-free-abi` ; [CI push #39336850874](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336850874) / [PR #39336855926](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336855926) **SUCCESS**. RAM statique **49 536 B**, flash **825 581 B**. `Render_init` (constructeur initialement lié dans `render_startup_bridge.c`) appartient maintenant comme `static EspNativeEngineRoot_initRender` à `engine_stubs.c`; corps conservé, FNV source `884791fe`, test C réel ×4096 allocation / pointeur préexistant / échec d'allocation. `Render_t` reste **1532 B**. `Render_init` imprimé sur Serial est une chaîne de compatibilité et ne signifie pas qu'une ABI legacy est revenue.

**CYD observé** : boot `Canvas exports=0`, `Render used=1548`, `Render_startup result=1`, menu `0f2c9fc3`; START intro `ade0195d`, `FINAL-CONTINUE`, récupération **34 056 B** ; Entrance `CRC 623f34e4`, arena `14095/c3882516`, jeu neuf + deux Armor Shards (`0→4→8`). SYS EXIT sans SAVE, reset `released=18008 empty=1`, menu FNV d'origine ; LOAD slot07 V11 5604 B et reprise effective (30 monstres, 22 actifs puis 24) ; mouvements, STRAFE, porte animée/fermée après tour monstre, attaque ennemie esquivée, ripostes `HP30→28→26`, tirs réels et mort sprite6 `hp8→2→0` avec GIBFX, sprite7 blessé. `shapeData/mediaTexels=0` aux frontières, `heap8=113768 largest8=86004` identiques durant jeu neuf et chargement/combat (ALIVE 128–170 s). `NATIVEFRAME BOUNDARY-INLINE` ponctuel = fallback antérieur et borné.

**Portée** : pas de SAVE neuf, mort joueur, reboot, fatal teardown Render/Canvas ni sortie après LOAD dans ces logs ; pas de preuve universelle de non-fuite. Le SHA n'est pas imprimé par firmware. **Code `19f52749` gelé après PASS**. Commits de clôture docs-only puis, si on poursuit sur la même branche, chaque nouveau SHA de code demandera build/CI et preuve CYD indépendants. Pas de merge automatique.

---




---

<a id="record-e84b0aa5bbcef5cc"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2508`

## Sprite mural en angle : règles du renderer legacy rétablies (15 octobre 2026)

Code CYD validé `a088b485f3891d515537ae2961a27e0d0a40e5eb` ;
[PR #215](https://github.com/Kharn27/DoomRPG-RE/pull/215).
Après suppression du retry mural, les motifs d'un mur rouge
d'Entrance étaient absents en angle oblique et présents de face.
La comparaison avec `src/Render.c` a révélé des règles visuelles
non encore portées : les sprites avec le flag
`0x00800000` sont décalés d'une unité suivant leur direction
et ont une priorité de tri `INT32_MAX`. Les sprites 184..190
reçoivent la profondeur spéciale `0`, quand le test de flags
précédent ne s'applique pas. Le helper purement visuel
`esp_native_sprite_visual_legacy.h` rétablit ces règles pour
`esp_native_sprite_renderer.c` (projection/tri) et
`esp_native_bsp_visibility.c` (BSP leaf) ; il **ne modifie pas
la carte immutable ni les positions persistantes**.

```sh
python3 ESP32/test/wall_sprite_visual_host.py
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

Host **25 920** comparaisons/compilation native, CI
[push PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38734975334)
et [PR PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38734982820).
Sur CYD normal, l'utilisateur constate que les motifs restent
dessinés face au mur et de biais dans la pièce auparavant
défectueuse. Log de non-régression : mouvement/rotation,
porte160 animée, monstres6/7 et combat/riposte/FX/drop/pickup
opérationnels ; RNG des probes rollback exact,
`heap8=112328 largest8=86004` stables. Pas de nouveau
problème de rendu remonté.

Conserver le correctif `BOUNDARY-INLINE` précédent, ses tests
et ses propres preuves matérielles. Ce PASS est celui de
**`a088b485f3891d515537ae2961a27e0d0a40e5eb`**, pas une validation pixel parfaite de
tous les sprites du jeu. Ne pas déplacer ces décalages vers
le runtime map immutable ou la sauvegarde. Après les logs
de validation, seuls des changements documentaires sont
autorisés avant le merge utilisateur.






---

<a id="record-dd8b3cce8240765e"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2552`

## Renderer natif : frontiere murale sans retry — hardware PASS (15 octobre 2026)

Depuis `main c5384c7664f062a64b0e7ed3c928b2dcde8cd89b`, code
`a71ed3c4cb0b12e2a0ad6ab2e06292637bbb39d5` sur
`agent/esp32-wall-boundary-inline`. [PR #215](https://github.com/Kharn27/DoomRPG-RE/pull/215),
[CI push PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38728936980),
[CI PR PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38729192919).
Le renderer conserve la semantique historique du sampler des murs :
2048 octets de texels packed pour un mur 64x64, avec possibilite
d'un octet provenant de la texture successeur aux limites. La
resolution inline `BOUNDARY-INLINE` utilise mappings.bin et
wtexels.bin via la lease PAK existante, reutilise le garde sur
le meme rendu, et ne refait plus l'image. Quatre gardes BSS
de 16 B max, `SPAN_OOB` fail-closed si indice >2048,
successeur/PAK invalide ou limite depassee. Pas de tableau
`mediaTexels`, pas de changement des objets gameplay/sauvegarde/RNG.

Test de preuve hote (vraies fonctions sampler/resolver compilees) :
```sh
python3 ESP32/test/native_wall_boundary_inline_host.py
```
2 000 cas deterministes, nibble/pixel, garde reutilisee,
octet exact du successeur, refus borne et pixels sentinelles
preserves sur les erreurs. Pour reproduire sur classic CYD :
```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```
LOAD slot07 -> Entrance -> STRAFE_LEFT 310->309. Le CYD a emis
`BOUNDARY-INLINE logical=15 actual=40 source=20480
successorActual=68 successorSource=32768 byte=11` ;
meme temoignage au retour STRAFE_RIGHT 308->309. Aucun
`RETRY/RECOVERED` et pas de `NATIVEFRAME FAILED` visibles.
LOAD V11 identique, portes et combats actifs, RNG guard intact,
RAM residente `heap8=112328 largest8=86004`,
`shapeData/mediaTexels=NULL`. Le test n'etablit pas un hash
de frame identique a la reference desktop ni un delta FPS
mesure. L'ancien probleme SPAN_OOB dans les autres sections
de documentation est historique, pas une anomalie ouverte
observee sur ce cas depuis le correctif. Apres le PASS,
**ne modifier que la documentation**. Merge par l'utilisateur.






---

<a id="record-a4effb9f9f2eb8a8"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:3199`

## #247 PASS matériel — trigonométrie native hors Render_t (3 novembre 2026)

Candidat firmware unique `ebf893280db1f91dc81584894b1b41145fa97809`, PR [#247](https://github.com/Kharn27/DoomRPG-RE/pull/247). `sinTable[256]` desktop-only ; propriétaire natif `EspNativeTrig` chargé depuis PAK, 3 lecteurs (first-frame / BSP visibility / sprites) utilisent la table exacte. `sizeof(Render_t)` **1228→204 B (−83,39 %)** sous assertion CI, transfert BSS sans 1 Ko de gain net de RAM prouvé. L'extrait matériel ne contient pas le boot. CI code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545296838) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545347712) SUCCESS ; vrai CYD normal START + LOAD slot04 V11, FIRST_FRAME `71ca7465`, runtime `14095/c3882516`, Malwrath 11→7→3→0 et **2 ripostes triples drainées avant dégâts**, medkit drop/pickup, secret, dialogues et portes, deux EXIT `0f2c9fc3`, `RESIDENTRESET released=18016 empty=1`, HEADROOM_OK. Heap8 menu/START/LOAD/EXIT `153264/112976/112160/158108` ; largest8 jeu/menu `86004/110580`; aucune régression visuelle/rythme ressentie. NATIVEFRAME BOUNDARY-INLINE et x=1073743xxx préexistants, non corrigés. Après test, aucune modification code ; clôture docs-only. Pendant le test, main a avancé à `b9c49239857309308051196d7ad95f1b02140a99` avec la PR #248 orientation ; le firmware combiné n'a pas été testé par ce log. **Ne pas merger automatiquement**. Détails et limitations dans [MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md](MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md).




