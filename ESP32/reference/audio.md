# Audio transport, mixer, sound and SD arbitration

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [AUDIO #377 — AudioIntent FIFO consumer ACK (pre-hardware design)](#record-fd0f0d0ddc8ab890) — `MILESTONE_AUDIO_377_INTENT_CONSUMER_ACK_PENDING.md:1`
- [AUDIO-382-P1 — SFX génériques: mixer toute la fenêtre publiée (CYD LOG PASS / AUDIBLE PENDING)](#record-ea6b3cb9683eb3b7) — `MILESTONE_AUDIO_382_SFX_PUBLISHED_WINDOW_PENDING_CYD.md:1`
- [AUDIO-427 — SFX without a soundtrack (P1 pending CYD)](#record-b3f3def3a09833e3) — `MILESTONE_AUDIO_427_SFX_ONLY_PENDING_CYD.md:1`
- [AUDIO-INTER — MISSION COMPLETE music (CYD + CI PASS R3)](#record-74db8690a47209cd) — `MILESTONE_AUDIO_INTER_PENDING_CYD.md:1`
- [AUDIO-JUNCTION-M1 — correction du BSP loadMapId distinct du catalogue (PENDING CYD)](#record-8bd4e2822554c9b7) — `MILESTONE_AUDIO_JUNCTION_M1_PENDING_CYD.md:1`
- [AUDIO-LOAD-L0 — Route native par niveau + probe de cadence loading (PENDING CYD)](#record-a658f1f20b080cd9) — `MILESTONE_AUDIO_LOADING_L0_PENDING_CYD.md:1`
- [AUDIO-LOAD-L1 — Musique au READY du loading, AVANT première image gameplay (PASS CYD borné : Entrance/HIT)](#record-f3f4f578b47033ca) — `MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md:1`
- [AUDIO-LOAD-V11 — musique rétablie après LOAD sauvegarde sur classic CYD (PASS matériel borné)](#record-96c05e1666ae7a8d) — `MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md:1`
- [AUDIO-MENU-M1 — titre avant premier menu, sans boucle ni redémarrage (PASS CYD borné)](#record-3ce5914c626f6aa0) — `MILESTONE_AUDIO_MENU_M0_PENDING_CYD.md:1`
- [AUDIO-MONSTER-SFX-ALL + dialogue music — PASS CYD borné](#record-f8b322e4340c9135) — `MILESTONE_AUDIO_MONSTER_SFX_ALL_PENDING_CYD.md:1`
- [AUDIO-NATIVE-MUSIC — P1 audit / offline P2 preparation (not CYD validated)](#record-8855d4bb24eb5e2a) — `MILESTONE_AUDIO_NATIVE_MUSIC_P1_AUDIT.md:1`
- [AUDIO-NATIVE-MUSIC P3 — initial gameplay A/B candidate, pending CI/CYD](#record-908c17e1ffab5992) — `MILESTONE_AUDIO_NATIVE_MUSIC_P3_PENDING_CYD.md:1`
- [AUDIO-PDM P10 — combined runner qualification (physical CYD PASS)](#record-7bbe8bf6f0f9244f) — `MILESTONE_AUDIO_PDM_P10_COMBINED_QUALIFICATION_PENDING_CYD.md:1`
- [AUDIO-PDM P1 — standalone hardware PCM-to-PDM feasibility (pending CI/CYD)](#record-5eeeb23e4ead5ac4) — `MILESTONE_AUDIO_PDM_P1_PENDING_CYD.md:1`
- [AUDIO-PDM P2 — real gameplay transport (pending CI/CYD)](#record-ce2d6c62c9da693e) — `MILESTONE_AUDIO_PDM_P2_PENDING_CYD.md:1`
- [AUDIO-PDM P3 — mono DMA and bounded catch-up (pending CI/CYD)](#record-1c6d9b4eb7d3508e) — `MILESTONE_AUDIO_PDM_P3_PENDING_CYD.md:1`
- [AUDIO-PDM P4 — adaptive reserve and critical catch-up (pending CI/CYD)](#record-f64671bc67464b60) — `MILESTONE_AUDIO_PDM_P4_PENDING_CYD.md:1`
- [AUDIO-PDM P5 — isolated dual-core transport feasibility (pending CI/CYD)](#record-24298942373439b8) — `MILESTONE_AUDIO_PDM_P5_PENDING_CYD.md:1`
- [AUDIO-PDM P6b — remaining assigned PCM routes and gameplay level diagnostics (pending CI/CYD)](#record-0248efabf2b52219) — `MILESTONE_AUDIO_PDM_P6B_PENDING_CYD.md:1`
- [AUDIO-PDM P6c — recover LOAD admission and protect stats LCD; bounded listening trial](#record-8bdcc0cf69a155a2) — `MILESTONE_AUDIO_PDM_P6C_PENDING_CYD.md:1`
- [AUDIO-PDM P6 — immutable flash SFX transport and mailbox (pending CI/CYD)](#record-6c78bf811783ff51) — `MILESTONE_AUDIO_PDM_P6_PENDING_CYD.md:1`
- [AUDIO-PDM P7a — menu A/B before production worker (pending CI/CYD)](#record-962350bbe0f14909) — `MILESTONE_AUDIO_PDM_P7A_PENDING_CYD.md:1`
- [AUDIO-PDM P7b — real resident worker admission (pending CI/CYD)](#record-2e61c9605614723f) — `MILESTONE_AUDIO_PDM_P7B_PENDING_CYD.md:1`
- [AUDIO-PDM P7c — Junction resident admission, no guard relaxation (pending CI/CYD)](#record-37f1ec9e92a27300) — `MILESTONE_AUDIO_PDM_P7C_PENDING_CYD.md:1`
- [AUDIO-PDM P7d — compact DMA resident comparison (pending CI/CYD)](#record-b398c3b29efb577b) — `MILESTONE_AUDIO_PDM_P7D_PENDING_CYD.md:1`
- [AUDIO-PDM P7e — compact Entrance admission with unchanged guards (pending CI/CYD)](#record-5ada042f5fbc811a) — `MILESTONE_AUDIO_PDM_P7E_PENDING_CYD.md:1`
- [AUDIO-PDM P7f — music boost + first real shared SD owner (pending CI/CYD)](#record-9e79e390d5ca02be) — `MILESTONE_AUDIO_PDM_P7F_PENDING_CYD.md:1`
- [AUDIO-PDM P7g — pin resident flash independently of logical PAK lease (pending CI/CYD)](#record-0cfcdcc690528e6f) — `MILESTONE_AUDIO_PDM_P7G_PENDING_CYD.md:1`
- [AUDIO-PDM P7h — listening adjustment to 250% (pending CI/CYD)](#record-136a07010f159150) — `MILESTONE_AUDIO_PDM_P7H_PENDING_CYD.md:1`
- [AUDIO-PDM P7i — first actual concurrent rotations (pending CI/CYD)](#record-09e2c5af5a459dec) — `MILESTONE_AUDIO_PDM_P7I_PENDING_CYD.md:1`
- [AUDIO-PDM P7j — concurrent rotations in Entrance with resident monsters (pending CI/CYD)](#record-a74c635aab212422) — `MILESTONE_AUDIO_PDM_P7J_PENDING_CYD.md:1`
- [AUDIO-PDM P7k — actual event-free movement with resident PDM (pending CI/CYD)](#record-23d7b8456351655e) — `MILESTONE_AUDIO_PDM_P7K_PENDING_CYD.md:1`
- [AUDIO-PDM P7l — real pre-worker Entrance fixture (pending CI/CYD)](#record-f12151c36d712a49) — `MILESTONE_AUDIO_PDM_P7L_PENDING_CYD.md:1`
- [AUDIO-PDM P7m — runner stack isolation (pending CI/CYD)](#record-9e90173eaebadb85) — `MILESTONE_AUDIO_PDM_P7M_PENDING_CYD.md:1`
- [AUDIO-PDM P7n — first active monster turn (pending CI/CYD)](#record-1d996fcfcec1912d) — `MILESTONE_AUDIO_PDM_P7N_PENDING_CYD.md:1`
- [AUDIO-PDM P7o — source-bound active fixture (pending CI/CYD)](#record-44f9b3dc70e81fa8) — `MILESTONE_AUDIO_PDM_P7O_PENDING_CYD.md:1`
- [AUDIO-PDM P7p-SYNC — combined main integration (pending CI/CYD)](#record-46a461f4af261c12) — `MILESTONE_AUDIO_PDM_P7P_SYNC_PENDING_CYD.md:1`
- [AUDIO-PDM P7q — lazy CYD runner case ownership (pending CI/CYD)](#record-aa34c016e38fea4c) — `MILESTONE_AUDIO_PDM_P7Q_PENDING_CYD.md:1`
- [AUDIO-PDM P8a — actual resident Core0 PCM producer (pending CI/CYD)](#record-1583c532cbb58469) — `MILESTONE_AUDIO_PDM_P8A_PENDING_CYD.md:1`
- [AUDIO-PDM P8b — PICKUP-BLINK integration (pending combined CI/CYD)](#record-4ccc9a328b3c29aa) — `MILESTONE_AUDIO_PDM_P8B_PICKUP_BLINK_PENDING_CYD.md:1`
- [AUDIO-PDM P8c — bounded raw PCM reserve + SD transaction checkpoints (pending CI/CYD)](#record-d6e8b5268b7c3871) — `MILESTONE_AUDIO_PDM_P8C_SD_RESERVE_PENDING_CYD.md:1`
- [AUDIO-PDM P8d — WAIT_STATS compact worker, urgent SD handoff, crate sound (pending CI/CYD)](#record-321452a2e96eadd5) — `MILESTONE_AUDIO_PDM_P8D_INTERMISSION_SD_GATE_PENDING_CYD.md:1`
- [AUDIO-PDM P8e — pre-write PCM high-water + FAT latency attribution (pending CI/CYD)](#record-c01c3f6296eae0b2) — `MILESTONE_AUDIO_PDM_P8E_SAVE_PREFILL_PENDING_CYD.md:1`
- [AUDIO-PDM P8f — Sector 2 production route (pending CI/CYD)](#record-a84699cbb00d8b3f) — `MILESTONE_AUDIO_PDM_P8F_SECTOR2_ROUTE_PENDING_CYD.md:1`
- [AUDIO-PDM P9b0 — source audit and credits integration (pending CYD)](#record-85c255e990453a5f) — `MILESTONE_AUDIO_PDM_P9B0_CREDITS_SYNC_PENDING_CYD.md:1`
- [AUDIO-PDM P9c — bounded adaptive PCM reserve for SAVE (pending CI/CYD)](#record-ad86dcd9badb555e) — `MILESTONE_AUDIO_PDM_P9C_ADAPTIVE_RESERVE_PENDING_CYD.md:1`
- [P9c-SYNC — focused audio runner / boot image budget (pending CI and CYD)](#record-9711c75cfc8e77f8) — `MILESTONE_AUDIO_PDM_P9C_FOCUSED_RUNNER_PENDING_CYD.md:1`
- [AUDIO-PDM P9d1 — intermission heap retry (pending CYD)](#record-04bc23e6211a3afb) — `MILESTONE_AUDIO_PDM_P9D1_INTERMISSION_HEAP_RETRY_PENDING_CYD.md:1`
- [AUDIO-PDM P9d2 — Sector 3 route (pending CI/CYD)](#record-49020f8a14799ee7) — `MILESTONE_AUDIO_PDM_P9D2_SECTOR3_PENDING_CYD.md:1`
- [AUDIO-PDM P9d — wide in-place mix and final limiter (pending CI/CYD)](#record-239e32888afe60d4) — `MILESTONE_AUDIO_PDM_P9D_WIDE_MIX_PENDING_CYD.md:1`
- [AUDIO-PDM P9f — SFX rejection attribution (pending CI / CYD)](#record-02277c73474e91ad) — `MILESTONE_AUDIO_PDM_P9F_SFX_ATTRIBUTION_PENDING_CYD.md:1`
- [AUDIO-PDM P9h — axe route audit (normal CYD PASS in exercised scope)](#record-8019a624195aa0aa) — `MILESTONE_AUDIO_PDM_P9H_AXE_ROUTES_PENDING_CYD.md:1`
- [AUDIO-PICKUP #419 — SFX d'arme original 5057 avant dialogue (PASS CYD borné)](#record-25ceafbbd613c985) — `MILESTONE_AUDIO_PICKUP_419_PENDING_CYD.md:1`
- [AUDIO-R1 — DAC GPIO26 : R1l, PASS transport et gameplay concurrent sur CYD (musique PENDING)](#record-c664240a229027e0) — `MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md:1`
- [AUDIO-R2a — M_STALKS.wav 22,05 kHz IMA-ADPCM, test CYD en attente](#record-5e0c1b6cd30097a3) — `MILESTONE_AUDIO_R2A_M_STALKS_PENDING_CYD.md:1`
- [AUDIO-R2d — transport SD/ADPCM/DAC2 : PASS matériel, qualité finale à parfaire](#record-9c0e141086723ba7) — `MILESTONE_AUDIO_R2D_CYD_STREAMING_PASS.md:1`
- [AUDIO-R2e — réglage fin du volume musical (+1,16 dB), PASS CYD limité](#record-94b8358deec2220a) — `MILESTONE_AUDIO_R2E_FINE_GAIN_PENDING_CYD.md:1`
- [AUDIO-R2f — horloge de préflight robuste aux actions gameplay (CYD PENDING)](#record-310a6f83c372c9ae) — `MILESTONE_AUDIO_R2F_CLOCK_GAMEPLAY_PENDING_CYD.md:1`
- [AUDIO-S1-P1 — Sector 1 M_E1M3 et bruitages natifs (PASS matériel borné)](#record-cbf0f08747ee7176) — `MILESTONE_AUDIO_S1_P1_SECTOR1_CYD_PASS.md:1`
- [AUDIO-S1/I1 — SOUND ON/OFF, DAC idle dès MENU et musique M_IN_CIT pendant ST_INTRO (CYD PENDING)](#record-680aec6bfc1a602c) — `MILESTONE_AUDIO_S1_SOUND_MENU_INTRO_PENDING_CYD.md:1`
- [AUDIO-SFX-G1 — légère hausse du volume SFX relatif (CYD PENDING)](#record-853a8de90e1ae79c) — `MILESTONE_AUDIO_SFX_G1_GAIN_PENDING_CYD.md:1`
- [AUDIO-SFX-P0 — Inventaire natif des SFX du PAK (CYD en attente)](#record-2fb931007aa9f57b) — `MILESTONE_AUDIO_SFX_P0_PAK_FORMAT_PENDING_CYD.md:1`
- [AUDIO-SFX-P1 — premiers SFX PAK PCM16 audibles mélangés dans R2e (CYD PENDING)](#record-728d5ef6c787dfef) — `MILESTONE_AUDIO_SFX_P1_FIRST_AUDIBLE_PENDING_CYD.md:1`
- [AUDIO-SFX-P2 — Extincteur complet et gain SFX par famille (PASS CYD)](#record-648baa9f0626af1a) — `MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md:1`
- [AUDIO-SFX-P3 — inventaire complet des WAV originaux et des sons ennemis (PASS CYD pour le catalogue)](#record-7610dd9ff4fd5ac2) — `MILESTONE_AUDIO_SFX_P3_NATIVE_CATALOG_PENDING_CYD.md:1`
- [AUDIO-SIGHT-COHORT — first detection cry holds all same-frame attackers (CYD PASS, bounded)](#record-5a3bff693c46dce0) — `MILESTONE_AUDIO_SIGHT_COHORT_PENDING_CYD.md:1`
- [CREDITS-AUDIO P1 — gain and quiet title handoff (pending CYD)](#record-8fcf77a68d4b1bf9) — `MILESTONE_CREDITS_AUDIO_P1_PENDING_CYD.md:1`
- [CREDITS-AUDIO P2 — unified Core0 boot/title/intro (pending CI/CYD)](#record-526b0b5dd0083e80) — `MILESTONE_CREDITS_AUDIO_P2_PENDING_CYD.md:1`
- [CREDITS-AUDIO P3 — credits gain and intro owner continuity (pending CI/CYD)](#record-3b819b4b99dc21c2) — `MILESTONE_CREDITS_AUDIO_P3_PENDING_CYD.md:1`
- [CREDITS-AUDIO P4 — physical partial acceptance, 7 December 2026](#record-fc34e4ea5f6215a9) — `MILESTONE_CREDITS_AUDIO_P4_CYD_PARTIAL.md:1`
- [CREDITS-AUDIO P4 — menu storage parity with gameplay (pending CI/CYD)](#record-1372d10ca2133e22) — `MILESTONE_CREDITS_AUDIO_P4_PENDING_CYD.md:1`
- [CREDITS-AUDIO P5 — integration with AUDIO-PDM P9 (pending CI/CYD)](#record-e78364b0748b0b89) — `MILESTONE_CREDITS_AUDIO_P5_PENDING_CYD.md:1`
- [CREDITS-AUDIO P6 — scoped physical CYD PASS](#record-343efe130a51e636) — `MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md:1`
- [SDL-F15 — bootstrap audio SDL et FluidSynth factices retirés — PASS sur classic CYD](#record-9bad61f51133118b) — `MILESTONE_PR319_SDL_F15_INERT_AUDIO_BOOT_CYD_PASS.md:1`
- [AUDIO-DOOR — SFX 5063 ouverture au premier frame, fermeture 5064 conservée : PASS matériel CYD borné](#record-0c79352e711c57b4) — `MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md:1`
- [AUDIO #377 — FIFO AudioIntent avec ACK consommateur : PASS matériel CYD borné](#record-61b724fc4636b280) — `MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md:1`
- [PR #391 — Pinkie BSP mobile visible et fermeture 5064 après premier frame : PASS CYD borné](#record-609f44abdd086059) — `MILESTONE_PR391_MOVING_PINKIE_DOOR_CLOSE_SFX_CYD_PASS.md:1`
- [AUDIO-PDM P10a — combined CYD runner PASS (7 December 2026)](#record-0c635aa718ac23e8) — `PORTING_STATUS.md:27`, `DOCUMENTATION.md:27`
- [CREDITS-AUDIO P6 — title-to-intro transport, scoped normal CYD PASS (7 December 2026)](#record-6155e3fcee03478a) — `PORTING_STATUS.md:31`, `DOCUMENTATION.md:31`
- [LEVEL-UP-UI P3a — normal CYD visual/audio PASS (7 December 2026)](#record-33e88507e3c80433) — `PORTING_STATUS.md:39`, `DOCUMENTATION.md:39`
- [AUDIO-PDM P9c — normal CYD adaptive SAVE reserve acceptance (6 December 2026)](#record-a260d226eb66b336) — `PORTING_STATUS.md:47`, `DOCUMENTATION.md:47`
- [AUDIO-PDM P9b0 — FULL99 three times CYD PASS (6 December 2026)](#record-2ac9f88133105bfa) — `PORTING_STATUS.md:51`, `DOCUMENTATION.md:51`
- [AUDIO-PDM P9a5 — FULL97 twice CYD PASS (6 December 2026)](#record-842bcec02d58edea) — `PORTING_STATUS.md:56`, `DOCUMENTATION.md:56`
- [AUDIO-PDM P8f — delivered to main, CYD acoustic acceptance (6 December 2026)](#record-126b39ec80fd757f) — `PORTING_STATUS.md:60`, `DOCUMENTATION.md:60`
- [CREDITS-SCROLL P1f — visual/audio CYD + CI PASS (6 December 2026)](#record-c74f6d9daf65ddcd) — `PORTING_STATUS.md:64`, `DOCUMENTATION.md:64`
- [AUDIO-427 P1 — SFX indépendants de la musique : CYD PASS fonctionnel (1 décembre 2026)](#record-1afd7b9dbc6248cd) — `PORTING_STATUS.md:242`, `DOCUMENTATION.md:238`
- [AUDIO-INTER R3 — CYD + CI PASS (30 novembre 2026)](#record-fda0dcf9159304ab) — `PORTING_STATUS.md:284`, `DOCUMENTATION.md:280`
- [AUDIO-S1-P1 — Sector 1 natif : PASS matériel CYD borné (22 novembre 2026)](#record-0e72a57055017f66) — `PORTING_STATUS.md:412`
- [AUDIO-PICKUP #419 — Shotgun 5057 original, pré-modale : **PASS CYD borné** (22 novembre 2026)](#record-ea39020860fea8f4) — `PORTING_STATUS.md:418`
- [FIRE-VIS-P1 — restitution additive des feux : **PASS visuel CYD borné, audio corrigé par #415** (22 novembre 2026)](#record-f1fec336a4c64e05) — `PORTING_STATUS.md:478`
- [AUDIO-LOAD-V11 — musique après LOAD V11 : **PASS CYD borné, double CI code SUCCESS** (21 novembre 2026)](#record-17bf40932bc9aff4) — `PORTING_STATUS.md:488`
- [AUDIO #377 — FIFO AudioIntent acquittée par le consommateur : **double CI code + PASS matériel CYD borné** (19 novembre 2026)](#record-0584537f09a14c50) — `PORTING_STATUS.md:572`
- [AUDIO-DOOR — PR #387 : original 5063 ouverture au premier frame, fermeture 5064 inchangée — **PASS matériel CYD borné** (19 novembre 2026)](#record-40576773d63c03bb) — `PORTING_STATUS.md:596`
- [AUDIO-MENU-M1 + MONSTER-SFX-ALL — PR #365 : PASS CYD borné, 17 novembre 2026](#record-23c766e783d181bb) — `PORTING_STATUS.md:665`, `DOCUMENTATION.md:642`
- [AUDIO-LOAD-L1 — musique après loading, avant première image gameplay : PASS CYD borné (17 novembre 2026)](#record-e32aaefe8644ca8d) — `PORTING_STATUS.md:697`
- [AUDIO-SFX-P3 — catalogue complet des 92 WAV : PASS CYD (16 novembre 2026)](#record-fbfddc8ab16545a2) — `PORTING_STATUS.md:703`, `DOCUMENTATION.md:680`
- [AUDIO-SFX-P2 — extincteur et volume SFX : PASS CYD sur #357 (16 novembre 2026)](#record-2c03ff4a1f51eb14) — `PORTING_STATUS.md:709`
- [AUDIO-SFX-P0 — inventaire original PAK PCM16 mono 8kHz : PASS CYD (16 novembre 2026)](#record-082dfadd48d2f4c7) — `PORTING_STATUS.md:715`, `DOCUMENTATION.md:692`
- [AUDIO-R2e — volume musical final retenu, PASS matériel CYD (15 novembre 2026)](#record-14385a9e1959234f) — `PORTING_STATUS.md:757`, `DOCUMENTATION.md:734`
- [AUDIO-R2d — musique Entrance fluide sur vrai CYD, niveau/bruit à peaufiner (15 novembre 2026)](#record-a8cb108344ed81b3) — `PORTING_STATUS.md:761`, `DOCUMENTATION.md:738`
- [AUDIO-R1l — timer PCM propre à froid, maintenant en gameplay actif : PASS matériel limité (15 novembre 2026)](#record-0d98022656a0b9d8) — `PORTING_STATUS.md:765`, `DOCUMENTATION.md:742`
- [AUDIO-R1k — PCM direct au DAC : PASS acoustique à froid, gameplay encore non validé (15 novembre 2026)](#record-52636f05b505ce34) — `PORTING_STATUS.md:771`, `DOCUMENTATION.md:748`
- [SDL-F15 — bootstrap audio/FluidSynth factice retiré, PASS CYD (11 novembre 2026)](#record-11c5cdaa2b33505f) — `PORTING_STATUS.md:1012`, `DOCUMENTATION.md:937`
- [PR #217 — clôture de branche : audio-intent natif + interfaces DOOM (16 octobre 2026)](#record-7e753e2b71f627f7) — `PORTING_STATUS.md:2683`
- [PR #217 — Canvas se désengage de l'ABI audio desktop : CI PASS, CYD PASS ciblé (16 octobre 2026)](#record-f8d189045a22a1b8) — `PORTING_STATUS.md:2767`
- [AUDIO-S1-P1 — Sector 1 natif : PASS matériel CYD borné (22 novembre 2026)](#record-71a9933da95e208b) — `DOCUMENTATION.md:408`
- [AUDIO-LOAD-V11 — musique native conservée après restauration V11 (21 novembre 2026, CYD PASS borné)](#record-db1dbb0709becc0a) — `DOCUMENTATION.md:473`
- [ARCH-RC20 — lectures topologiques directes et confirmation SFX legacy](#record-5a3e74bcfb679d80) — `DOCUMENTATION.md:505`
- [PR #391 — correctifs BSP Pinkie mobile / SFX fermeture différée, PASS CYD borné](#record-8f005d67f410ec95) — `DOCUMENTATION.md:527`
- [AUDIO #377 — FIFO d'intentions réellement consommée : **PASS CYD borné** (19 novembre 2026)](#record-6f6b9d53d3fb6697) — `DOCUMENTATION.md:549`
- [AUDIO-DOOR — PR #387 : bruit de porte au premier frame visible — **PASS matériel CYD borné**](#record-e22df29e086022bf) — `DOCUMENTATION.md:573`
- [AUDIO-LOAD-L1 — audio juste avant gameplay visible : première preuve CYD (17 novembre 2026)](#record-66f6049afe2d4c7b) — `DOCUMENTATION.md:674`
- [AUDIO-SFX-P2 — extincteur natif audible, reprise après dialogue et musique stable (16 novembre 2026)](#record-84e9e20207198c13) — `DOCUMENTATION.md:686`
- [SDL-F23 — rupture de l'include audio SDL transitif, PASS CYD (12 novembre 2026)](#record-e69b17d944d7a862) — `DOCUMENTATION.md:881`
- [PR #217 — handoff audio natif depuis l'intro, test CYD (16 octobre 2026)](#record-85437e5b10290c57) — `DOCUMENTATION.md:2337`

---

<a id="record-fd0f0d0ddc8ab890"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_377_INTENT_CONSUMER_ACK_PENDING.md:1`

# AUDIO #377 — AudioIntent FIFO consumer ACK (pre-hardware design)

**STATUS: CYD SERIAL PASS — superseded by the actual hardware report**
[MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md](MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md),
test `platformio-device-monitor-261119-111849.log`. Original acceptance
checklist below is kept as the immutable **pre-test plan**, not as current
pending status. The tested code HEAD is `81a93de01c755491f26f6a1346d6f33e9fca17a0`;
this file is modified documentation-only after the hardware test.

## Evidence and baseline (real hardware, not this code)

The user capture `platformio-device-monitor-261119-020828.log` is **1986
lines / 257251 bytes**, SHA256
`570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`.
It contains **29** `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`
(lines 1305..1958), all after `LOAD V11 slot04`. Its first overflow is
`PUBLISH seq=17` and its last is `PUBLISH seq=45`. There are 26
`SFXGEN START`, 26 `SFXGEN END`, zero `SFXGEN DROP`, and music
`underruns=0 / recoveries=0`. This is a real queue eviction, **not
evidence of 29 audible SFX losses**.

The main baseline is exact SHA
`73520c22afa0e849807cd75de3540d9a5f826d45` (PR #387 merged;
PR #388 included), before these edits.

## Root cause and permanent fix

`esp_native_audio_intent.c` was retaining the 16 newest intent records
even when the sole real consumer in `esp_audio_entrance_music.cpp`
(`mixPendingSfxOne` via `nextAfter(sfxSeenSequence)`) had already
processed them. Every publish beyond sequence 16 thus evicted the oldest
historical entry and emitted a false-positive `OVERFLOW` warning even
while SFX successfully mixed.

Now:
- `nextAfter` remains a **non-consuming peek**. Three playback
  paths ACK only after a record was handled: STOP_ALL, generic PCM, and
  specialized 5045/5046/5060. On a PAK lease deferral, no ACK occurs.
- Explicit track/session `discardThrough` on music close and at the
  next track's initialization prevents stale effects/STOP_ALL replay.
  This is counted separately from playback ACK and error.
- Saturating, allocation-free counters are independent:
  `queueOverflow` (genuinely unprocessed record evicted on full ring),
  `consumerCursorGap` (missed IDs on an actual consumer advance),
  `audibleSfxDropped` (existing confirmed SFX PCM rejection/partial
  mix paths; **not** proof of audible DAC dropout);
  `consumed`, `handoffDiscarded` and `pending`.
- Final music teardown emits `[AUDIOINTENT] AUDIT ...`.
  A **real** >16 burst with stalled consumer continues to print
  `OVERFLOW`; it is not silently suppressed or hidden by adding RAM.
- Same 16 x 8-byte queue, unchanged resource IDs, priority metadata,
  call ordering, STOP_ALL, sound volume and master SOUND state. No new
  thread/ISR, second SD reader, heap/PSRAM buffer, ZIP, RNG or game turn.

## Tests / scope

`ESP32/test/audio_monster_sfx_queue_host.c` is compiled by the
already-wired `audio_monster_sfx_all_host.py` CI test. It covers
64 continuous ACKed crate/pickup/door publishes with **zero overflow**,
deferred non-consuming peeks, priority order, STOP_ALL then post-STOP
play, EXIT/MENU/LOAD V11 discard and monotonic sequence, a deliberately
stalled 20-event burst yielding exactly four true overflows and
four cursor skips, known PCM rejection counters, and reset.

Static checks in the same CI runner ensure ACK/discard integration at
the actual music consumer sites. Native CYD builds and all existing host
tests must be checked in GitHub CI; do **not** claim a local PlatformIO
build or physical validation before it happens.

## Real CYD acceptance (normal `esp32-cyd`)

1. Start new Entrance game; crate attack, pistol, pickup, open/close door
   (5063/5064), monster attack/damage, dialogue and HUB EXIT.
2. LOAD V11 slot04; repeat extended monster fights, pickups,
   opening/closing doors, then EXIT to MENU.
3. Collect full Serial including `[AUDIOINTENT] AUDIT`,
   `[SFXGEN] START/END/DROP`, `[SFXP1]`,
   `[ENTRANCEMUSIC] STREAM/FINAL`, heap and resident cleanup.
4. Expected if playback consumer keeps up:
   `queueOverflow=0`, `consumerCursorGap=0`,
   `audibleSfxDropped=0`, no `SFXGEN DROP`,
   and no music underruns; audio is perceptually checked by tester.
   A confirmed genuine burst/PCM loss must still be reported, not
   ignored. STOP_ALL and EXIT must not replay previous session effects.
5. Keep #377 **open** until CYD PASS and post-test documentation-only
   follow-up. No cross-issue audio timing claim (#382).

This milestone neither fixes nor claims to fix the separate music/ring
underflow case in #382.



---

<a id="record-ea6b3cb9683eb3b7"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_382_SFX_PUBLISHED_WINDOW_PENDING_CYD.md:1`

# AUDIO-382-P1 — SFX génériques: mixer toute la fenêtre publiée (CYD LOG PASS / AUDIBLE PENDING)

22 novembre 2026. Issue [#382](https://github.com/Kharn27/DoomRPG-RE/issues/382), notamment le témoin [5069 Sector 1](https://github.com/Kharn27/DoomRPG-RE/issues/382#issuecomment-7084247185). Branche `agent/audio-382-sfx-published-window`, base exacte `main=d9896fcf5f07ab8d41935565002792b608a41333`. Aucun résultat matériel inventé.

## Observation et mécanisme ciblé

Sur le vrai CYD, Sector 1: `[SFXGEN] DROP id=5069 reason=reader-caught-up mixed=17058/20286`: **3228 frames non mixées (~146ms)** alors que `M_E1M3.wav` termine avec **0 underrun et 0 recovery**. RC11/RC12 ont aussi vu des drops 5046/5099 et, séparément, des underruns musicaux. Ne pas attribuer ces défauts à une même cause sans mesure.

Le producteur générique mixait au plus **8192 frames** par appel, même si une plus grande plage de PCM musical futur était *déjà publiée* dans le ring partagé de **16384 frames**. Une longue animation pouvait ensuite laisser une tranche non mixée sous la tête de lecture DAC. Le garde `reader-caught-up` rejetait correctement le reste, mais un plafond logiciel arbitraire contribuait à cette fenêtre de risque.

## Correction P1: minimale, à vérifier sur CYD

`EspNativeSfxPcm_publishedSpan()` calcule `min(writer-first, framesRestantes)` sans plafond artificiel de 8192, refuse tout dépassement de la capacité physique du ring, et laisse intact le **garde vivant de 128 frames** avant écriture PCM. Appel réel dans `mixGenericSfx()`. Aucune allocation, seconde queue, tâche, lecteur SD/PAK, copie SFX map-wide, ISR ou cadence modifiée. Ring 16KiB constant, décodeur PCM PAK flash par tranches 512 octets, musique ADPCM prioritaire conservée.

**Risque à mesurer**: mixer davantage de samples PCM lors d'un même passage peut augmenter le temps du producteur et retarder le service musical. Ce P1 ne garantit pas 0 DROP sous toute charge et ne corrige pas les 852/513 underruns musicaux historiques.

## Validation matérielle du 23/11/2026 — PASS des témoins SFX observés

L'utilisateur a confirmé **le 24/11/2026** être sur `agent/audio-382-sfx-published-window` (tracking `origin/agent/audio-382-sfx-published-window`) lors de ce run. Le Serial ne donne **ni SHA ELF ni identifiant de branche** : l'association au code candidat `348bc71ea54a1881d8ddeed78c0b575766d45962` repose sur cette confirmation, et non sur un fingerprint compilé. Environnement revendiqué comme profil normal `esp32-cyd` lors du contrôle de test.

Capture `platformio-device-monitor-261123-235648.log`, **9223 lignes / 1138450 octets**, SHA256 `e74ff1c1c134ca9c9ea510939dc504d1d26cbe8cb58190686d9552157c2558f4`. LOAD V11 slot01 -> Junction -> Sector 1.

- **SFX:** `[SFXGEN] 130 START / 130 END / 0 DROP`. Témoins `5069: 12/12 END (20286 frames)`, `5099: 2/2 END (19404 frames)`, `5046: 2/2 END (11466 frames)` via mix générique. Aucun `SFXP1/SFXP2 DROP/PARTIAL`, ni `AUDIOINTENT OVERFLOW` dans la capture. Les deux `5046 STREAM-FALLBACK` sont suivis d'un `SFXGEN END`, et ne comptent pas comme pertes.
- **Musique:** `M_DM2TTL.wav` et `M_DEAD.wav` ont tous deux `FINAL underruns=0 recoveries=0` (lignes 179, 1724). Dernier rapport `M_E1M3.wav` ligne **9188**, à **651137 ms / 14338656 frames / 2 loops**, `underflows=0 recoveries=0 maxSilentFrames=0 minQueued=12728`; `maxPublishGapMs=534 gapsOver500Ms=2 maxSdReadUs=4351 slowReadsOver20ms=0`. La musique ne décroche pas dans cette capture malgré quelques longs intervalles de publication.
- **RAM:** `HEADROOM_OK margin8=18680` au budget Sector 1 (ligne 2927), dernier `ALIVE heap8=50576 largest8=32756` ligne 9202. Aucun panic, WDT ni erreur d'allocation relevé.
- **Limites:** capture arrêtée pendant gameplay (ligne 9223). **Pas de FINAL ni AUDIT de Sector 1**, pas de sortie EXIT->MENU et **aucun retour auditif/latence explicite** du testeur à ce stade. La réussite observée ne prouve pas que *tout* scénario chargé passera, ni ne clôt les anciens underruns #382.

**Statut matériel:** `PASS` pour les critères mesurés dans cette session (SFX 5046/5099/5069 complets, musique sans sous-alimentation observée, RAM saine). **PENDING** pour l'appréciation auditive/tactile et le cycle EXIT. Le correctif est candidat au merge une fois ces points confirmés; garder la PR DRAFT et ne pas fusionner sans décision utilisateur. Les deux CI initiales sur le SHA code `348bc71` sont `SUCCESS` (push et pull_request).

## Oracle et critères matériel

`python ESP32/test/audio_sfx_382_published_window_host.py` compile le **helper de production C**, simule les trois tailles réelles 5046=11466, 5099=19404, 5069=20286 frames, un ring de 16384, un initial `queued=12500`, une latence illustrative **420ms**, trois voix concurrentes et le refill musical borné existant. L'ancien cap conduisait à une collision avec le lecteur après la pause; les trois voix atteignent leur dernière frame avec la nouvelle politique. Test de fenêtre invalide/non publiée et wrap uint32. Ce n'est pas un oracle du mix complet PAK, du CPU ni du CYD.

**Test matériel demandé (environnement normal `esp32-cyd`, sans modifier SD/PAK):** trajet de combat Sector 1 reproduisant le SFX **5069**; laisser `M_E1M3.wav` jouer, conserver Serial complet, noter la perception auditive. Chercher `[SFXGEN] START/END/DROP id=5069`, progression totale `20286/20286`, `[AUDIOINTENT] AUDIT audibleSfxDropped=0 sfxRejectedTrack=0`, `[ENTRANCEMUSIC] STREAM/FINAL underruns=0 recoveries=0`, `HEADROOM_OK`, aucune panique/WDT; comparer impression de latence et fluidité tactile. Vérifier également EXIT et retour menu. Si une autre cause apparaît, conserver le témoin dans #382 et ouvrir P2 ciblé plutôt que de masquer le DROP.

**État**: CYD LOG PASS sur 130/130 SFX et musique sans underflow observé; appréciation auditive et EXIT PENDING. Fusion uniquement après décision utilisateur. Ne pas confondre avec résolution totale de #382.



---

<a id="record-b3f3def3a09833e3"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_427_SFX_ONLY_PENDING_CYD.md:1`

# AUDIO-427 — SFX without a soundtrack (P1 pending CYD)

Issue #427. Base main `b23a8ae86968bd4f4ae17d8d6e81092b7ee1137d`. Reuse the single 16KiB INTERNAL/8BIT ring, existing bounded PCM mixer and DAC2 timer/IRQ0 gameplay affinity. SFX-only uses midpoint 128 samples via the same release-published writer; no SD music File or ADPCM decode. Enter at existing loading-ready prestart, retain 1800ms timeout and real clock guard. Deferred map route, missing/invalid music WAV for gameplay only fall back to midpoint. Intro/menu/stats keep original semantics. No fake music resource, new allocation, task, ISR, PAK format or route assignments. Exact existing heap guard. Pump and pre-modal pickup allow valid SFX-only owner; closed PAK/flash/resident gates, FIFO/ACK and source gain unchanged. STOP_ALL cancels voices and clears future SFX-only ring outside ISR lead guard (already imminent samples not rewound). SOUND OFF gate on service and pump. Read/decode failure mid-stream remains fail-closed, not a hot switch. No new flash assets. Existing historical SFX diagnostic catalog scan remains conditional (not a mixer prerequisite).

Host real refill + existing PCM/clock/IRQ/heap/FIFO/pickup tests. Prestart READY on unassigned Sector2 should show [SFXONLY] ROUTE, [SFXONLY] PLAY file=CLOSED, [LOADAUDIO-L1] PRESTART ready=1, SFXGEN START/END or SFXP1 MIX. Verify actual acoustic sound, doors, pickup, combat and modal, SOUND OFF/ON if accessible, return menu and LOAD configured map. Then temporarily move both primary and fallback M_E1M3.wav out of SD paths, LOAD Sector1: same SFX-only fallback, restore files and confirm normal music. No sound if heap guard fails; never weaken guard without CYD evidence. CI and hardware pending.

## Validation CYD — PASS fonctionnel borné, 1 décembre 2026

Capture `platformio-device-monitor-261201-111416.log`, 187566 octets, 1367 lignes physiques, SHA256 `3fff17f1960e8c6de1079e98e56bec277b1b2939271af359983128ab2f1013e2`. Candidat attribué par contexte `d55f10f1ee7a940e7e20abc5719cee5dc27fee23` (le Serial ne contient pas SHA firmware), ESP32-D0WD-V3, 240MHz, 4MiB flash, PSRAM 0, profil alternate-panel inversion off; ne pas prétendre avoir testé les deux profils. CI push 46620829741 / PR 46620837407 SUCCESS. L'utilisateur confirme à l'écoute et autorise explicitement le merge.

- L151–219 : menu M_DM2TTL, IRQ1, zéro underrun. L428–595 : LOAD V11 slot01 Junction map9/BSP2, M_DEAD, IRQ0, deux 5063 complets, fermeture avant changement BSP, zéro underrun. L600–682 : Sector2 map3/BSP4 route none, flash HIT, SFXONLY ROUTE/PLAY file=CLOSED, ring16384 primed16328, heap8 70000 avant allocation, 53524 post-IRQ, clock22024Hz, PRESTART ready1 elapsed1042ms avant world present, NULL. L700–795 : audit 9+83 PCM valides après prestart (diagnostic seulement).
- L797–1329 : 20 PUBLISH seq4..23; 18 SFX mixés = 14 START/END + 4 MIX. 5046 x3, 5060 pickup, 5063 porte, sight/idle/attaque/pain/mort et autres armes; 2 derniers intents seq22–23 au moment EXIT écartés par handoff. L1336 : sfxPlayedTrack18 rejected0, consumed20 cumul incluant 2 Junction, handoffDiscarded3 cumul incluant STOP_ALL initial, queueOverflow0 consumerCursorGap0 audibleSfxDropped0 pending0. Aucun rejet ou perte silencieuse attestée. DAC consommé non128=181568, min/max16..224, producteur midpoint exclusivement; sdReads0, pumpCalls137 pumpReads0, 6 tasks, heap8 52256 en gameplay largest36852. L1333–1367 : retrait IRQ0, fermeture timer/DAC/ring et menu restauré IRQ1, musique réelle, signal à3s sans underrun.
- Réserve matérielle réelle L803, 919, 1054, 1164, 1267, 1335 : 25520 underrun frames, une recovery, maxSilentFrames25520 (~1.157s); compteur déjà atteint au premier SIGNAL 3s, stable jusqu'à FINAL frames1037534 (~47s). L700–795 scan des 92 WAV après lancement est l'hypothèse principale (route connue scan avant lancement), pas une mesure causale isolée. Zéro gapsOver90us, maxPublishGapMs417 après démarrage; aucune panne ou WDT, utilisateur satisfait. Ne pas écrire zéro-underrun global. Amélioration possible séparée: placer l'audit avant prestart pour toutes routes ou le retirer après validation, sans changer l'ISR.
- Missing/invalid WAV sur une route configurée, SOUND OFF/ON, pickup pré-modal et STOP_ALL en cours de voix non attestés matériellement dans cette capture; tests host couvrent notamment refill, pickup 5057/5060, IRQ, garde RAM et FIFO. Erreur SD/ADPCM mid-stream reste fail-closed. Pas de nouveau test exigé pour la clôture du symptôme route none; pas de modification firmware post-test. 



---

<a id="record-74db8690a47209cd"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_INTER_PENDING_CYD.md:1`

# AUDIO-INTER — MISSION COMPLETE music (CYD + CI PASS R3)

## R1 — proposition historique (supersédée par R3)

Base main `d4ae409d0cb4f214fb160d741ca60013d1bc4879`. One existing SD reader/ring/DAC timer; `M_INTER.wav` primary `/doomrpg/music/opl/M_INTER.wav`, root fallback `/M_INTER.wav`, same 22.05 kHz mono IMA ADPCM format, conservative menu gain /33, master MUSIC volume unchanged. Loop until ACK. Route only while successful physical stats present and callback armed; no SFX/ambience service during stats. Cooperative service starts after present (existing clock guard ~1s, no synchronous wait in painter). On ACK close INTER before BSP inventories, existing loading stop remains authoritative for other tracks. Missing/invalid file or memory/clock guard: silence, no retry within same stats visit. Direct transitions and map routes unchanged. No asset embedded. Tests: exhaustive map/BSP route overlay and owner checks in AUDIO-S1 host oracle. Pending CI and real CYD: finish level, wait through summary, ACK, verify next level music, also quick ACK and missing-file if convenient.

## R2 — first CYD capture 2026-11-30

`platformio-device-monitor-261130-120048.log`: menu PLAY, slot06 LOAD Entrance WAV_OK but HEAP-POST-REJECT ring=1 before67884 after47096 minAfter47104 largest32756, just 8 B below former floor. INTER route after actual LEVELSTATS present succeeds, both SD paths missing, silent fallback and ACK priorActive=0 before BSP probes. Junction M_DEAD PLAY ready=1. No acoustic INTER proof. R2 lowers only total post-ring free floor to 46080 B (45 KiB = 32+13 KiB), leaving preflight 61440/24576 and contiguous post 16384 unchanged; no ring size change. Host policy tests add exact observed rejection case and update mutation boundaries. CI R1 failed old SFX source oracle; R2 updates source witness and pickup host stub/negative case. Loading remains silent by design. User must install own WAV; no asset in Git.

## R3 — sync prestart before stats presentation

CYD R2 log `platformio-device-monitor-261130-121334.log`: slot06 Entrance priming heap8=47096 largest32756, PLAY ready=1, FINAL underruns/recoveries=0, door SFX5063 emitted. M_INTER WAV_OK 4400396 frames, 199564ms, post-ring47084 largest32756, CLOCK elapsedUs=1006120 measured22013Hz, PLAY and 3s SIGNAL underruns/recovery=0. Stats PRESENT preceded clock check; user heard ~1s delay. No ACK/Junction in this capture. R3 moves existing bounded preflight to validated WAIT_STATS handoff before first stats present, after source door completed. Same one reader, same 22kHz guard, no second ring, no SFX/ambience during prestart, no late restart on ordinary failure. Stats failure aborts prepared track. `[INTERMUSIC] PRESENT readyToPresentMs` measures return-to-display latency (not acoustic onset). Approximately 1s preparation remains before screen, rather than after. R2 CI failed wallpaper historical guard literal; adapt it to R2 45KiB floor while retaining old historical projections. Pending R3 CI/CYD.

## Validation finale R3 — PASS CYD et CI (30 novembre 2026)

Candidat firmware `3cd596d5b2f87488051c2b8eca6bd526630632bf`, base `d4ae409d0cb4f214fb160d741ca60013d1bc4879`. CI push [46407956275](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46407956275) et PR [46407966749](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46407966749) SUCCESS. Log `platformio-device-monitor-261130-144831.log`, 84745 octets, 639 fins de ligne, SHA256 `e478add0e58a07eba84aae243d878d9148cb5e01f57b3642951ff8f488181fb9`. ESP32-D0WD-V3, 240MHz, 4MiB flash, PSRAM 0. Attribution du SHA au contexte du test, pas d'empreinte binaire dans le Serial.

- Menu M_DM2TTL PLAY puis FINAL zéro underrun/recovery; LOAD V11 slot06, M_STALKS WAV_OK, ring16384, heap8=47096 largest32756, PRESTART ready=1 elapsedMs=1106. SFX porte 5063 joué; FINAL INTERMISSION_ENTRY_REPLACE_PRIOR 51599 frames, zéro underrun/recovery, heap8 restauré67872.
- WAIT_STATS après animation porte, INTER ROUTE prepresent, WAV_OK 4400396 frames / 199564ms, ring16384, heap8=47084 largest32756, CLOCK 22013Hz /1002351us. PLAY précède PRESTART ready=1 elapsedMs=1106 queued15695 puis LEVELSTATS PRESENT. readyToPresentMs=66 (temps logiciel entre retour de préstart et fin de présentation, pas mesure acoustique). Utilisateur confirme « impeccable ».
- INTER FINAL 95998 frames (environ 4,36s), underruns=0 recoveries=0 gapsOver90us=0 maxSilentFrames=0, 55 lectures max3738us, maxPublishGapMs=102; heap8Before=heap8After=67872. ACK priorActive=1 sdFile=CLOSED ring=FREE timer=OFF avant premier BSP probe. Pas de SFX mélangé pendant INTER. Junction COMMIT et LEVEL-EXIT appliqués, M_DEAD WAV_OK PLAY, PRESTART ready=1 1095ms, FRESH-VISIBLE, heap8 final56640 largest40948, shapeData/mediaTexels NULL.

Pas de HEAP-POST-REJECT, panic ou WDT dans cette capture. PASS matériel borné d'un cycle Entrance→Junction; boucle EOF, tap immédiat, SOUND OFF et échec d'affichage non exercés sur matériel. R1 avait observé le fallback fichier absent, pas le préstart R3 sur fichier absent. Garde 45KiB validée pour ce LOAD, pas garantie pour toutes les cartes/sauvegardes. Aucun build local revendiqué. R3 conserve environ une seconde de préparation avant affichage, sans second lecteur. Fusion explicitement autorisée par utilisateur. Ce commit de clôture est documentaire uniquement.



---

<a id="record-8bd4e2822554c9b7"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_JUNCTION_M1_PENDING_CYD.md:1`

# AUDIO-JUNCTION-M1 — correction du BSP loadMapId distinct du catalogue (PENDING CYD)

**Dépôt** : Kharn27/DoomRPG-RE. **PR** : #378, branche `agent/audio-junction-m-dead-20261118`. Base après synchronisation ARCH-RC10 : `main=ab79f2ece50ab297f49718a459e4744ee1c59768`.

## Échec réel observé et diagnostic

Extrait Serial communiqué par l'utilisateur le **18 novembre 2026** après LOAD V11 vers Junction (map catalogue 9) ; capture fournie inline, **aucun fichier source/log complet ni SHA firmware dans l'extrait**. Séquence :

- Ancienne piste Entrance `M_STALKS.wav` terminée avant staging : `FINAL reason=LOAD_START_BEFORE_BSP ... underruns=0 ... timer=OFF ... file=CLOSED`.
- BSP : `[BSPREAD] HEADER name='Junction' loadMapId=2` ; `[NATIVESAVE] REPRIME-HUD map=9 gameplayLoadMapId=2`, puis `LOAD ... map=9 gameplayLoadMapId=2`.
- Flash : `MAPFLASH READY map=9 ... verified=yes` ; `RAMBUDGET HEADROOM_OK` ; `SFXP3 END ... invalid=0`.
- **Échec avant SD.open** : `[LOADAUDIO-L1] PRESTART map=9 route=M_DEAD.wav ready=0 reason=owner_or_map_not_ready pakOpen=0 resident=1 flash=1 beforeWorldPresent=1`.
- La session Junction atteint tout de même `RESUME-VISIBLE map=9` et `ENGINESESSION READY map=9 ... shapeData=0x0 mediaTexels=0x0`. L'audio n'est pas lancé.

Cause dans le code précédent : le préstart exigeait `view->gameplayLoadMapId==targetMapId`, et le service principal exigeait `view->targetMapId==view->gameplayLoadMapId`. Ce sont deux identifiants **distincts** : carte catalogue native `/junction.bsp = 9` contre discriminateur interne du header BSP `loadMapId=2`. L'ancienne condition fonctionne fortuitement sur Entrance (1/1) et bloque Junction (9/2). Le log ne prouve **pas** que le fichier WAV est présent ni que son format est valide : aucune ouverture SD n'a eu lieu.

## Correctif minimal et tests

- Sélection explicite des paires `(catalog=1,bsp=1) -> M_STALKS.wav`, `(catalog=9,bsp=2) -> M_DEAD.wav` via `EspAudioLoadingRoute_forView`, sans allocation, sans élargir la sélection des autres maps.
- Le préstart **et** le service normal utilisent le même prédicat. Les mauvais couples, y compris `(9,9)`, `(1,2)` et `(10,2)`, restent fail-closed. Le log de refus expose maintenant `viewMap` et `bspLoadMapId` pour les futurs diagnostics.
- Oracle hôte C11 : matrice exhaustive de 256 IDs catalogue × 256 IDs BSP = **65 536 couples**, plus les tests L1 et les oracles historiques, CI normale/inverted/trace/bringup. Aucun rendu, RNG, map mutation, PAK, SDL, buffer, ISR ni wrapper ne doit changer.
- Piste SD externe `/doomrpg/music/opl/M_DEAD.wav` (fallback `/M_DEAD.wav`) : WAV **IMA-ADPCM mono 22 050 Hz**, blocs compressés au plus 1 024 octets.

## Prochain contrôle matériel obligatoire

En `esp32-cyd` ou `esp-cyd-inverted` suivant la carte utilisée, LOAD du slot V11 Junction (map=9, bsp=2) :
1. `[LOADAUDIO-L1] PRESTART map=9 route=M_DEAD.wav ready=1 ... beforeWorldPresent=1`, précédé de `[ENTRANCEMUSIC] OPEN ... M_DEAD.wav` et `WAV_OK` si la carte SD contient un fichier conforme ;
2. `[ENTRANCEMUSIC] PLAY ... track=JUNCTION` **avant** `RESUME-VISIBLE map=9` ;
3. absence d'underruns/recoveries anormaux et écoute humaine ; relance via LOAD/EXIT avec `file=CLOSED ring=FREE timer=OFF` avant BSP.

**État** : correction code et preuves CI à consigner avant **test réel** ; **pas de PASS CYD** tant que le Serial et l'écoute ne sont pas confirmés. Ne pas fusionner sans accord utilisateur.



---

<a id="record-a658f1f20b080cd9"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_LOADING_L0_PENDING_CYD.md:1`

# AUDIO-LOAD-L0 — Route native par niveau + probe de cadence loading (PENDING CYD)

Base exacte de ce milestone : `main=1e9c1268c30c1051836be6fb066e6d927064415e`, fusion [#360](https://github.com/Kharn27/DoomRPG-RE/pull/360), après #361. Branche `agent/audio-loading-l0-route-gap-probe`. Issue audio globale [#261](https://github.com/Kharn27/DoomRPG-RE/issues/261).

## Pourquoi un L0 avant la diffusion musicale

Lors du vrai test CYD `platformio-device-monitor-261117-000639.log` :
- `M_IN_CIT.wav` : `PRESTART ready=1 elapsedMs=1092 firstFrame=NOT_PRESENTED`, zéro underrun, fermeture avant BSP.
- Le loading d'Entrance commence APRÈS fermeture intro (`TRANSITIONLOAD BEGIN`) et se termine après **5 402 ms** avec 8 frames ; `MAPFLASH REUSE HIT`. Les opérations BSP, flash et cache priming interviennent pendant ce délai. La musique Entrance démarre ensuite avec son propre préflight d'environ une seconde.
- Le ring de `16384` codes 8 bits à `22050 Hz` = ~743 ms, pas 5,4 s. Le propriétaire `EspNativeGameplaySession_service()` enchaîne plusieurs étapes synchrones dans un seul appel ; le `loop()` peut donc rester bloqué loin de `EspEntranceMusic_service()`, même lorsque la carte est déjà présente en flash.
- Lors d'une flash MISS, les callbacks de copie arrivent alors que les propriétaires PAK/SD/flash peuvent être actifs. Un callback de progression **n'est PAS** automatiquement un point sûr pour lire la musique sur la SD. Aucune deuxième tâche audio ni grand buffer ne doivent être introduits.

La demande est de commencer la musique du niveau dès l'écran de chargement **si la piste est connue**, sinon l'ancien mode **deferred**. Pour le faire sans faux bruit, nous devons connaître les longues périodes sans ravitaillement ainsi que les routes vérifiées.

## Changement L0 borné

- `ESP32/include/esp_audio_loading_route.h` définit une sélection native pure et allocation-free : **map ID 1 / ENTRANCE → `M_STALKS.wav`** ; **toutes les autres maps et tous les IDs invalides → deferred**. Ce n'est **pas** une autodétection du contenu SD, ni le moteur audio complet multi-cartes. Aucune carte ne reçoit par erreur la piste Entrance.
- `esp_native_transition_presentation.c` conserve le rendu et le flux de progression exacts. Il publie seulement :
  - `[LOADAUDIO-L0] ROUTE map=<id> track=M_STALKS.wav|none choice=explicit|unconfigured transport=deferred ... ringBudgetMs=743`.
  - `[LOADAUDIO-L0] BUDGET map=<id> route=... boundary=RELEASE|END|ABORT elapsedMs=... frames=... maxVisibleGapMs=... ringBudgetMs=743 flashCallbacks=... maxFlashCallbackGapMs=... checkpoints=... pakClosedCheckpoints=... playback=deferred`.
- La mesure `maxVisibleGapMs` décrit **l'intervalle maximal entre présentations physiques de loading** (inclut le dernier intervalle jusqu'à RELEASE/END). C'est une borne de diagnostic sur ce que la seule UI voit, **pas** un vrai relevé de famine DAC. `maxFlashCallbackGapMs` mesure les délais entre callbacks flash (sans effectuer de lecture SD dans les callbacks), et `pakClosedCheckpoints` compte les checkpoints où le pack est explicitement fermé ; ce ne sont pas des autorisations globales de SPI.
- **Aucune lecture de musique pendant loading** dans L0 : la route est identifiée mais `transport=deferred` pour toutes. Aucun nouvel audio ring, heap, tâche, ISR, timer ou gestionnaire de SD. Le préstart intro, les SFX et la sortie gameplay sont inchangés. Le code de présentation n'effectue que quelques appels à l'horloge et petits compteurs statiques.

## Tests et conditions d'acceptation

- `ESP32/test/audio_loading_l0_route_gap_host.py` compile en C11 la route : ID 1 choisi, les 255 autres IDs refusés, et contrôle les contrats de mesure/deferred dans le propriétaire loading, sans appel audio ou SD.
- CI `esp32-cyd` et `esp32-cyd-inverted` + oracles habituels.
- **Test matériel normal `esp32-cyd` :** (1) START, intro sonore puis loading Entrance déjà en flash (REUSE HIT), (2) si possible un LOAD/transition vers une carte différente qui provoque `MAPFLASH` MISS et copie SD→flash ; (3) comparer `[LOADAUDIO-L0] ROUTE/BUDGET`, `TRANSITIONLOAD RELEASE`, `MAPFLASH REUSE` / stade flash, `heap8` et changement visuel. La musique doit **rester deferred pendant loading** sur ce jalon ; vérification du niveau précédent/suivant et des contrôles SOUND.
- Ne jamais affirmer la sécurité d'une pompe audio uniquement sur des gaps de progress visibles. Le prochain jalon sera un **protocole réel de coopération avec le propriétaire PAK/flash**, music-start only if selected et si les tests HIT/MISS prouvent que le ring peut être rempli assez souvent.

## Retour matériel — 17 novembre 2026, premier essai (cache HIT)

L'utilisateur a fourni le log console complet de compilation, upload et session, sur la cible **`esp-cyd-inverted`** (et non le firmware normal `esp32-cyd`). Build réussi : RAM statique `84200/327680` (25,7 %), flash `889229/1310720` (67,8 %), flash vérifiée et démarrage CYD. Le message `alternate-panel inversion=off` est attendu par le profil inverted, qui ajuste volontairement l'inversion LCD. Le warning TFT_eSPI `TOUCH_CS pin not defined` n'affecte pas le tactile soft XPT2046 utilisé par le port ; `native_main_menu_options_back.c` émet encore un warning C `implicit declaration of function Esp32PlatformVideo_present` car `platform_video_c_bridge.h` n'est inclus que sous `DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY` ; **dette préexistante, hors L0**, non bloquante pour cet essai, à corriger dans une PR dédiée.

**Observations du test :**
- `[ENTRANCEMUSIC] PLAY ... M_IN_CIT.wav ... gainDiv=33`, `[INTROMUSIC] PRESTART ready=1 ... firstFrame=NOT_PRESENTED`, `underruns=0` et `softKneeFrames=0` jusqu'au `FINAL`; fermeture `INTRO_EXIT_BEFORE_MAP` avant `TRANSITIONLOAD BEGIN`, `timer=OFF dacPad=OFF file=CLOSED`.
- `[LOADAUDIO-L0] ROUTE map=1 track=M_STALKS.wav choice=explicit transport=deferred ... ringBudgetMs=743`.
- `[MAPFLASH] REUSE HIT ... rebuild=no`. Aucune copie SD→flash pendant ce cas.
- `[LOADAUDIO-L0] BUDGET map=1 route=M_STALKS.wav boundary=RELEASE elapsedMs=5496 frames=8 maxVisibleGapMs=3508 ringBudgetMs=743 flashCallbacks=0 maxFlashCallbackGapMs=0 checkpoints=7 pakClosedCheckpoints=7 playback=deferred`. `[TRANSITIONLOAD] RELEASE ... elapsedMs=5518 progress=100`. **Attention : 3508 ms est le maximum entre présentations du loading, pas une famine audio directement mesurée**, mais > 743 ms ; aucun fondement pour un simple start avant loading avec le ring actuel.
- `[ENGINESESSION] READY`, `shapeData=0x0 mediaTexels=0x0`, `[RAMBUDGET] ... margin8=25028 ... HEADROOM_OK`. Entrée audio gameplay `M_STALKS.wav` avec `gainDiv=15` : `SIGNAL at=3s ... softKneeFrames=31 underruns=0 recoveryStarts=0 maxSilentFrames=0` et `heap8≈60720 largest8=45044`.

**Conclusion bornée :** PASS matériel **inverted / Entrance / flash REUSE HIT** pour le routage explicitement deferred et les diagnostics sans panne visible. Pas de preuve hardware normale `esp32-cyd`, pas de flash MISS/copier SD→flash, et pas de PASS d'audio pendant le loading puisque ce code ne l'essaie pas. Avis utilisateur : éviter de dégrader l'existant ; **ne pas forcer le démarrage anticipé sans modèle coopératif sûr**. Cet essai ne justifie ni nouveau ring, ni lecture SD depuis les callbacks flash.

**Statut : CI SUCCESS + essai CYD inverted/HIT validé ; les autres chemins restent non éprouvés. PR en draft tant que la portée matérielle voulue n'est pas arrêtée.**



---

<a id="record-f3f4f578b47033ca"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md:1`

# AUDIO-LOAD-L1 — Musique au READY du loading, AVANT première image gameplay (PASS CYD borné : Entrance/HIT)

**Base** : [PR #362](https://github.com/Kharn27/DoomRPG-RE/pull/362), branche `agent/audio-loading-l0-route-gap-probe`, fork du vrai `main=1e9c1268c30c1051836be6fb066e6d927064415e`. Ce jalon prolonge les mesures L0 de `MILESTONE_AUDIO_LOADING_L0_PENDING_CYD.md` sans remettre en cause la frontière BSP/flash.

## Contrat

Objectif utilisateur, clarifié après le vrai test L0 (inverted, Entrance, MAPFLASH REUSE HIT) : **ne PAS jouer pendant le chargement**, mais débuter **immédiatement à la fin du chargement, juste avant que le gameplay apparaisse**. Les mesures L0 `maxVisibleGapMs=3508` contre ring `743 ms` suffisent à déconseiller une simple lecture précoce qui manquerait de refill (ce ne sont pas des mesures directes d'underrun).

La transition native possède exactement cette frontière dans `EspNativeGameplaySession_service()` :
1. `SESSION_STAGE_ACTIVE` n'est atteint qu'après BSP, activation du cache, `SMALL-COLD/WARM`, `LARGE-LEARN/WARM`, `RESIDENTGAMEPLAY` et `HEADROOM_OK`.
2. En présence d'un loading actif, `checkpointProgress(100, "READY")` affiche physiquement la carte loading à 100 %, puis `renderCacheWitness("FINAL-READY")` reconstruit hors-écran le framebuffer final.
3. `EspNativeTransitionPresentation_releaseLoading()` rend l'ownership ; `EspNativeGameplayHud_repaint()` restaure le HUD complet dans le framebuffer logique. **L'écran physique montre toujours READY**.
4. **L1** exécute une seule fois `EspNativeSfxProbe_service(true)` **si une piste est sélectionnée et SOUND ON**, avant l'audio, pour terminer les lectures PAK de catalogue 92 WAV (évite que cette opération perturbe les premiers 743 ms de la piste). En SOUND OFF, le scan conserve son déclenchement d'origine après la présentation du jeu : pas de délai ajouté au premier frame.
5. **L1** exécute `EspEntranceMusic_prestartGameplayBeforeFirstFrame(view->targetMapId)`. Map ID=1 ENTRANCE et SOUND ON seulement : le même `EspEntranceMusic_service(true,true)` ouvre `M_STALKS.wav`, alloue l'unique ring 16 KiB, décode et mesure l'horloge DAC/Timer1 dans **la même tâche Arduino**, avec un délai plafonné à 1800 ms, en restant sur l'écran READY. DAC active le flux uniquement après préflight 20900..23200 Hz.
6. Immédiatement ensuite, `Esp32PlatformVideo_present()` présente la première image jouable ; aucun nouveau rendu et aucun pipeline SDL. Si musique absente/WAV invalide, SOUND OFF, map non configurée, mémoire basse, PAK encore ouvert ou timer invalide : **l'image est quand même présentée**. Aucun start tardif si tentative audio échouée.
7. `EspEntranceMusic_stopBeforeLoading()` ferme systématiquement la piste du niveau précédent, y compris son ring/SD/timer, après validation du nouvel écran loading mais **avant** toute lecture BSP, copie SD→flash ou ouverture de PAK. La transition ST_INTRO maintient son propre `INTRO_EXIT_BEFORE_MAP`, appel idempotent en L1.

**Routing :** map ID 1 ENTRANCE → M_STALKS ; toutes les autres maps → `deferred`, pas de musique Entrance jouée accidentellement sur Junction/LOAD. Cela ne généralise pas encore le catalogue musical.

## Budget et intégrité

- **Pas de ring supplémentaire**, pas de PSRAM, de ZIP, de buffer PCM map-wide, d'ISR modifiée, de tâche audio concurrente ni d'appel à `SD.open` depuis callback flash.
- Allocation mémoire de 16 KiB identique à la musique gameplay actuelle, mais **~1,1 seconde plus tôt** ; vérifier les stats de heap au nouveau point de démarrage sur vrai CYD.
- Le loading est terminé avant le préstart : un court **palier 100 %** d'environ une seconde est volontaire. Ce n'est pas un blocage pendant la copie ; l'utilisateur décidera s'il est visuellement acceptable.
- En cas de lecture impossible ou de manque de RAM : fail-closed, image continue normalement, pas de deadlock attendu ; le test physique doit le confirmer.
- Le code L0 continue de logguer `transport=deferred` pendant toute la phase de loading, jusqu'au RELEASE. L1 loggue ensuite `[LOADAUDIO-L1] PRESTART map=1 route=M_STALKS.wav ready=1 elapsedMs=... beforeWorldPresent=1`, puis `[ENGINESESSION] FRESH-VISIBLE ...`.
- L'API est déclenchée uniquement sur les chemins `sessionState.stage==ACTIVE` **avec un écran de loading encore actif** : START et checkpoint LOAD avec owner retenu. Sur un CHANGEMAP qui appelle `EspNativeTransitionPresentation_endLoading()` plus tôt, les cartes non configurées restent différées ; pas de supposition que l'écran est encore caché. Un éventuel future L2 traitera le catalogue par carte et les timings de ces transitions.
- L'inventaire P0/P3 de SFX se fait avant l'audio et reste one-shot. Le service normal dans `main.cpp` reste inchangé et ne doit pas rescanner.

## Protocole CYD strict — `esp32-cyd`, plus `esp-cyd-inverted` facultatif

1. **START avec SOUND ON** : vérifier que le WAV intro /33 se lance avant `INTRO1` et se ferme avant `TRANSITIONLOAD BEGIN`.
2. Pendant le chargement Entrance : `LOADAUDIO-L0 ROUTE ... transport=deferred`, `TRANSITIONLOAD FRAME ... READY 100 %`, `ENGINECACHE FINAL-READY`, `LOADAUDIO-L0 BUDGET ... RELEASE`, `SFXP0 END`, `SFXP3 END`.
3. **Avant le tout premier gameplay visible** : `ENTRANCEMUSIC PLAY ... track=ENTRANCE gainDiv=15`, puis `[LOADAUDIO-L1] PRESTART ... ready=1 beforeWorldPresent=1`, enfin `[ENGINESESSION] FRESH-VISIBLE` et `READY`. Vérifier subjectivement musique synchronisée et maintien READY 100 % acceptable.
4. Après jeu pendant au moins 3 secondes : `underruns=0`, `recoveries=0`, `maxSilentFrames=0`, `SFX` mixés, `shapeData=0x0`, `mediaTexels=0x0`, `heap8` et `largest8` compatibles baseline.
5. **SOUND OFF** : `LOADAUDIO-L1 PRESTART ... ready=0 reason=SOUND_OFF`, premier frame immédiat sans attente de ~1 seconde, pas de timer.
6. Si possible **LOAD depuis menu** vers ENTRANCE, et LOAD/CHANGEMAP vers carte non configurée : vérification `deferred`, aucune piste M_STALKS sur une autre map, et aucune lecture musicale pendant SD→flash.
7. Régression de la barre de progression et du rendu : strictement identique, pas de skip FRAME ou flash de framebuffer.

CI : `ESP32/test/audio_loading_l1_ready_prestart_host.py` valide l'ordre EXACT depuis READY/HUD/SFX/lecteur jusqu'au premier present ; `audio_loading_l0_route_gap_host.py` conserve le routage C11 256 identifiants. Normal, inverted, bringup/trace et tests historiques des TU. **Pas de PASS matériel L1 avant ces logs.**

**Statut initial ci-dessus : protocole avant la capture. Le résultat CYD L1 est détaillé ci-dessous ; ne pas fusionner sans autorisation explicite.**


## Retour matériel du 17 novembre 2026 — PASS borné pour START / Entrance / flash HIT

**Source testée :** commit `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655`, deux CI complets SUCCESS (pull_request `43984597205` et push `43984589319`). Capture utilisateur `platformio-device-monitor-261117-013031.log`, SHA256 `952d8df08dd923eb806a2be66baed926041e29b43cbcdf3fdfcbbcc8bd679008`, 614 lignes Serial, démarrage ESP32-D0WD-V3 4Mo sans PSRAM. Le log n'inclut pas la ligne PlatformIO d'environnement ; `alternate-panel inversion=off` est cohérent avec `esp-cyd-inverted`, **sans prouver formellement quel environnement a été flashé**.

- Intro : `M_IN_CIT.wav` démarre AVANT le premier frame intro (`INTROMUSIC PRESTART firstFrame=NOT_PRESENTED`), finit par `INTRO_EXIT_BEFORE_MAP` avec `underruns=0 recoveries=0 timer=OFF file=CLOSED`. En loading, `LOADAUDIO-L1 STOP_FOR_LOADING priorActive=0` confirme un état déjà fermé (ne prouve pas l'arrêt d'une musique active pendant CHANGEMAP).
- L0 : `ROUTE map=1 track=M_STALKS.wav transport=deferred`; `MAPFLASH REUSE HIT rebuild=no`; `BUDGET elapsedMs=5424 frames=8 maxVisibleGapMs=3493 ringBudgetMs=743 flashCallbacks=0 checkpoints=7 pakClosedCheckpoints=7 playback=deferred`, et `TRANSITIONLOAD RELEASE elapsedMs=5446 progress=100`. `3493ms` mesure des présentations d'UI, **pas** une famine DAC.
- Frontière L1 : `FRAME n=8 stage=READY overall=100` → `ENGINECACHE FINAL-READY` → `TRANSITIONLOAD RELEASE` → `SFXP0 END scanned=9 pcm=9` → `SFXP3 END scanned=83 pcm=83 totalOriginalWav=92` → `ENTRANCEMUSIC PLAY M_STALKS.wav gainDiv=15` → `LOADAUDIO-L1 PRESTART ready=1 elapsedMs=1092 beforeWorldPresent=1 queued=15784 ringBytes=16384 failClosed=0` → `ENGINESESSION FRESH-VISIBLE finalWorldPresent=yes` → `ENGINESESSION READY`. L'ordre est observé sur Serial ; l'absence de perception du palier 100 % reste subjective, non déclarée.
- Audio après entrée : jusqu'à `STREAM elapsedMs=90289 frames=1988289`, `minQueued=11928`, `underflows=0`, `recoveries=0`, `maxSilentFrames=0`, `gapsOver90us=0`, `maxReadUs=4279`; `SFXP1 MIX 5060` deux fois pour deux pickups. Pas de panic, WDT ou backtrace dans la capture.
- RAM : `RAMBUDGET HEADROOM_OK margin8=25028` avant préstart, puis `ALIVE heap8=60708 largest8=45044` constants pendant gameplay, et `shapeData=0x0 mediaTexels=0x0` au boot/résident. Aucun ZIP runtime ni nouvelle tâche audio témoigné.

**Limites strictes :** seul chemin testé = nouveau jeu, SOUND ON, Entrance, flash REUSE HIT. Ni SOUND OFF, ni LOAD depuis sauvegarde, ni passage à une autre carte, ni flash MISS/SD→flash, ni fermeture de la musique du niveau au teardown ne sont enregistrés. La capture finit au bout de 118334ms uptime **en plein gameplay** ; aucun `ENTRANCEMUSIC FINAL` de la piste Entrance à revendiquer. Aucune comparaison visuelle de progression sur l'écran n'a été jointe. Le statut **PASS CYD borné** signifie que le comportement principal L1 et la continuité audio observée fonctionnent sur ce parcours, pas que toute la matrice du protocole est validée. Commit post-test strictement documentaire ; **pas de changement de code sans nouveau test CYD**.



---

<a id="record-96c05e1666ae7a8d"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md:1`

# AUDIO-LOAD-V11 — musique rétablie après LOAD sauvegarde sur classic CYD (PASS matériel borné)

Date : 21 novembre 2026. PR [#415](https://github.com/Kharn27/DoomRPG-RE/pull/415), branche `agent/esp32-audio-load-v11-heap-guard`.

## Symptôme et diagnostic

Sur `platformio-device-monitor-261121-131040.log` (ancien firmware), START→Entrance lançait correctement `M_STALKS.wav`, mais deux reprises LOAD V11 slot04 avaient `[ENTRANCEMUSIC] FINAL reason=FAIL-HEAP`, puis `[LOADAUDIO-L1] PRESTART ... ready=0 failClosed=1`. L'ouverture du WAV réussissait ; `FAIL-HEAP` pouvait désigner l'allocation du ring ou le garde *post-ring*, sans les distinguer. Le modèle à partir du chemin START prédisait **48 568 B** disponibles après le ring de 16 384 B au LOAD, contre une ancienne limite de **49 152 B**.

La correction native conserve le ring `MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT` de 16 384 B et les gardes de pré-allocation inchangés ; elle ramène uniquement le garde de RAM libre *après ring* de 49 152 à **47 104 B (46 KiB)**, maintient le minimum de bloc contigu de 16 384 B, et expose `HEAP-POST-REJECT` en cas de rejet. Aucune PSRAM, taille de ring réduite, décompression ZIP runtime ou nouveau lecteur SD. Fonctions pures dans `esp_audio_entrance_heap_guard.h` testées avec le vrai C, cas bornes et 13 mutants adversariaux par `audio_load_v11_heap_guard_host.py`.

## Validation matérielle réelle

Capture utilisateur : `platformio-device-monitor-261121-143238.log`, **2 565 lignes, 308 501 octets, SHA256 `2b91d882d0eafb1093d1b5c7c4769ffe6e13dc5b6a624d7fd6ceda1a8eeef309`**. Environnement de référence : `esp32-cyd` sur ESP32-D0WD-V3 240 MHz, flash 4 MiB, **PSRAM 0 B**. Les logs ne contiennent pas de SHA du firmware flashé : attribution à la branche de correctif basée sur le contexte du test utilisateur, pas sur une empreinte binaire indépendante.

Séquence observée :
1. START → intro → Entrance : `[ENTRANCEMUSIC] PRIMING ... heap8=49388 largest8=31732` (ligne 492), `PLAY` (496), `[LOADAUDIO-L1] PRESTART ... ready=1 failClosed=0` (497). Gameplay réel, porte, dialogues, ramassages et SFX.
2. HUB EXIT : `[RESIDENTRESET] ... released=18008 ... empty=1` (1193), arrêt propre de `M_STALKS.wav` avec `underruns=0 recoveries=0` (1197), musique menu `PLAY` (1206), `[SYSEXIT] MENU-READY` (1221).
3. MENU LOAD, slot **04** confirmé (1239). `[NATIVESAVE] LOAD ... version=11 bytes=5604 map=1 ... world=...restored-exact` (1286). `[RAMBUDGET] RESERVE ... margin8=12000 advisory=HEADROOM_OK` (1337) ; heap8 avant lancement audio **69 344 B** (1335, 1442).
4. Reprise : `WAV_OK M_STALKS.wav` (1445), **`[ENTRANCEMUSIC] PRIMING ringBytes=16384 ... heap8=48568 largest8=31732`** (1446), `PLAY track=ENTRANCE` (1450), `[LOADAUDIO-L1] PRESTART map=1 ... ready=1 ... ringBytes=16384 failClosed=0` (1451), `RESUME-VISIBLE` (1453). **48 568 B est cette fois mesuré par le matériel et correspond exactement à la valeur initialement modélisée.**
5. Gameplay poursuivi pendant ~44,5 s de consommation de frames audio : STREAM à ~10/20/30/40 s avec `underflows=0 recoveries=0` (1662, 1857, 2198, 2435). La clôture (2540) indique **`underruns=0 recoveries=0 maxSilentFrames=0`**, `gapsOver90us=2`, `maxPublishGapMs=513 gapsOver500Ms=1` : latence publication présente mais *aucune rupture audio comptabilisée*. Audit à la sortie : `queueOverflow=0 audibleSfxDropped=0 sfxPlayedTrack=34 sfxRejectedTrack=0` (2541).
6. Deuxième HUB EXIT : `[RESIDENTRESET] released=18008 ... empty=1` (2534), `M_STALKS.wav` fermé, musique menu lancée (2549-2550), `[SYSEXIT] MENU-READY` (2564). État final `[ALIVE] ... heap8=94428 largest8=65524` (2565).

**Contrôles négatifs** : aucun `FAIL-HEAP` / `HEAP-POST-REJECT`, aucun Guru/panic/WDT/abort, aucune perte de musique d'après les compteurs ; `shapeData=0x0 mediaTexels=0x0` répétés. La capture atteste **un** vrai LOAD depuis le menu après START/EXIT, suivi de jeu et EXIT ; **elle ne valide pas deux LOAD successifs** ni toutes les cartes, toutes les tailles de sauvegarde, ni un cycle d'endurance indéfini. Le Serial prouve l'activation et la continuité de la sortie DAC (et ses compteurs), pas à lui seul une écoute subjective.

## CI et clôture

Code candidat matériel (avant commits documentaires) : **`d8e81d3315f023beccf49dcafbf70dde5857af8f`**, main de base **`b6a910d699a69688d94f75d02f55a0ec8f0d7499`**. Double CI complète **SUCCESS** : [push #44904289067](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904289067) et [PR #44904292214](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904292214). Le test hôte audio dédié est SUCCESS sur les deux, incluant le vrai C, bornes, cas aléatoires et 13 mutants. Aucun build local matériel revendiqué.

**Verdict : PASS CYD borné du correctif AUDIO-LOAD-V11**, avec maintien des invariants mémoires et du comportement fail-closed. Les commits post-PASS sont **documentation seulement**, sans changement de logique, et nécessitent une ultime double CI du HEAD documentaire avant merge. **Ne pas fusionner sans permission explicite.** La PR architecture RC24 #414 (retrait du dernier GNU wrapper production) reste indépendante et n'est pas validée par ce log audio.



---

<a id="record-3ce5914c626f6aa0"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_MENU_M0_PENDING_CYD.md:1`

# AUDIO-MENU-M1 — titre avant premier menu, sans boucle ni redémarrage (PASS CYD borné)

Base officielle : `main=174a22fed5a5d254fdeb6a9f576be8fd8d955953` après PR #363. Même branche PR #365 : `agent/audio-menu-m0-dm2ttl`. Corrige le prototype M0 d'après retour utilisateur sur vrai `esp-cyd-inverted`.

## Symptômes M0 observés et source matérielle

Le log Serial fourni par l'utilisateur démontre que MENU_MAIN était présenté et prêt avant `[MENUMUSIC] ROUTE` et `PLAY track=MENU`. Le WAV existant a été reconnu : `frames=355134 durationMs=16105 blockAlign=1024 samplesPerBlock=2041`. À ~5.4 s de lecture, HELP confirmait `FINAL reason=MENU_ACTION_BEFORE_PAK`, puis le retour HELP relançait le morceau ; idem sur LOAD/retour sélecteur. Tous les segments de titre visibles ont `underruns=0 recoveries=0` ; absence de preuve de lecture intégrale puisqu'interrompue avant 16s. Le retour utilisateur demande explicitement le comportement opposé sur ces trois points.

## Contrat M1 corrigé

- `M_DM2TTL.wav` : un seul lancement pendant la création du menu d'accueil, **avant le premier present physique**. Préstart synchrone borné 1800ms sous SOUND ON/SD, guard de clock R2f conservé (22050Hz), un lecteur SD, un ring 16384 octets, Timer TG1T1 DAC2 inchangés.
- Rejoue **une fois seulement** sur chaque visite fraîche du titre (boot ou retour effectif depuis gameplay). Pas de boucle : à la fin des 355134 frames, pas de `seek(dataOffset)`, stop à ≤256 frames restantes (~11ms de marge de service avant underrun) : `[MENUMUSIC] END_ONCE`, `FINAL reason=MENU_END_ONCE`. Tentative enregistrée jusqu'à sortie du titre, donc pas de redémarrage à la fin de la musique.
- HELP, OPTIONS, sous-menu SOUND/VIDEO, écran LOAD, choix et BACK des slots : **même flux et position musicale**, aucune fermeture et aucune remise à zéro. Ne pas la relancer en revenant sur MENU_MAIN, même si le morceau s'est terminé.
- START réellement confirmé : fermer et libérer le lecteur **avant** le lancement de l'intro M_IN_CIT et ses accès PAK. LOAD : ne fermer **qu'après** confirmation d'un slot sauvegardé valide et **avant** libération du menu/lecture du checkpoint, jamais lors du simple clic sur LOAD ou sur BACK du sélecteur.
- SOUND OFF coupe toujours le son et libère le lecteur. Si l'utilisateur remet SOUND ON, il demande explicitement la reprise du morceau depuis le début ; ce n'est pas un redémarrage automatique lié au sous-menu.
- Fichier SD : `/doomrpg/music/opl/M_DM2TTL.wav`, fallback `/M_DM2TTL.wav`. Format IMA-ADPCM mono 22050 Hz, bloc ≤1024 bytes, confirmé par log utilisateur. Aucun WAV dans Git/PAK. PAK ouvert : le service principal saute toutes les lectures SD et aucune lecture n'est faite depuis ISR. Missing/invalid WAV/heap : fail closed sans late-start.
- Stabilité des autres parcours : intro avant ST_INTRO, fin intro avant map, Entrance M_STALKS seulement après READY avant premier gameplay. Aucune allocation persistante en plus du ring existant, aucun buffer/PSRAM/world/SDL.
- Historique SDL : restauration stricte des insertions M1 dans les oracles F17/F19/F29, puis même SHA Git historique immuable. CI du code et vrais ELF à valider.

## Test matériel requis

Flasher le firmware normal `esp32-cyd` ou inverted (mentionner explicitement). Sur boot : `[MENUMUSIC] PRESTART ready=1 beforeMenuPresent=1` doit apparaître AVANT `[MAINOPAQUE] READY`. Écouter **au moins 20 secondes sans toucher**, vérifier **une seule** occurrence `ROUTE / PLAY track=MENU` et `END_ONCE`, sans `loops>0`. Ensuite HELP/BACK, OPTIONS/BACK, LOAD/slot/BACK : pas de `FINAL` ni nouveau `ROUTE` en changeant de page avant fin de piste. Confirmer START : titre fermé avant intro, puis Entrance après loading READY. Si sauvegarde valide, vérifier LOAD confirmé et fermeture avant restore; SOUND OFF doit rester silencieux. Surveiller heap8/largest8, underflows/recoveries, CPU watchdog/panic. Faire un retour sur absence de clic/pause lors des accès SD des sous-menus.

**PENDING CI et PENDING validation CYD de M1.** Ne pas fusionner sur le seul test M0 ni sur CI ; fusion sur accord explicite.


## Retour matériel final 17/11/2026 — PASS borné avec AUDIO-SFX-ALL

Log CYD `platformio-device-monitor-261117-221926.log` (SHA256 `b0892983d52d6fba51f4fe455fad883fd2ae8c1a02b9f6465d14ca70fbf8ab83`) : `[MENUMUSIC] ROUTE track=M_DM2TTL.wav`, `[ENTRANCEMUSIC] PLAY track=MENU`, `[MENUMUSIC] PRESTART ready=1 ... beforeMenuPresent=1`, puis menu physique prêt. LOAD slot04 valide termine proprement `M_DM2TTL.wav` (`FINAL reason=MENU_ACTION_BEFORE_PAK frames=121734 loops=0 underruns=0 recoveries=0 timer=OFF file=CLOSED`), avant `M_STALKS.wav` puis retour menu. Re-test d'écoute positif par l'utilisateur. Ce log **n'atteste pas la fin naturelle des 16s de titre** ni HELP/BACK/OPTIONS/BACK, qui restent hors scénario observé. Logiciel audio testé sur `033617a3691b9384c1ec20acedf092783c9b644a`, rebasé sur BOOT-LEGALS en `30dd0f4f68bd79cd5ae16be78fe7b0795b460390` sans second test physique ; CI du rebase requise avant merge. Les PENDING historiques ci-dessus restent le compte rendu des étapes passées.



---

<a id="record-f8b322e4340c9135"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_MONSTER_SFX_ALL_PENDING_CYD.md:1`

# AUDIO-MONSTER-SFX-ALL + dialogue music — PASS CYD borné

Base de travail : PR #365 en draft, branche `agent/audio-menu-m0-dm2ttl`. Le vrai main GitHub a avancé indépendamment après ARCH-RC5 : aucun merge automatique de cette branche.

## Défauts matériels identifiés

Capture CYD `platformio-device-monitor-261117-022205.log` :
- Musique Entrance pendant dialogues : `underflows=192871 recoveries=3 maxSilentFrames=133242` (~6.0 s de silence). Le dialogue garde un bail logique PAK pour sa police ; le producteur SD était bloqué malgré la présence du PAK en flash interne.
- Avant LOAD, un tir sur caisse lance `[SFXP1] MIX id=5046`. Après LOAD, deux tirs sur le Malwrath de mType 6 publient `attackSound=5046-deferred`, sans mélange SFX. Trois salves du Malwrath portent `sound=deferred`.
- La musique d'accueil préstart avant le premier `MAINOPAQUE READY` est, elle, confirmée sur M1 ; cette preuve n'est pas une validation de l'ensemble audio.

## Correctif technique proposé dans la PR

- **Pas de cas monstre individuel** : le tableau des 14 familles × 12 événements sonores est transcrit **à l'identique** depuis `src/EntityMonster.c` (168 IDs, 0 = silence légitime). Un oracle compare chaque valeur au legacy.
- Attaque de chaque famille : `mType + alternateAttack`, émission sur le rythme de présentation `pose+150ms`, après frame réussie, aucune nouvelle consommation RNG gameplay. Les 3 tirs d'un Malwrath passent le même mécanisme que les autres.
- Tir du joueur sur monstre, douleur et mort : publication après **commit** sans son en cas de rollback ; les effets de douleur/mort utilisent les choix déjà calculés par le moteur natif, avec cadence RNG conservée.
- Le propriétaire `EspNativeAudioIntent` conserve une FIFO statique de **16 événements** pour que tir+douleur, ou plusieurs tirs de monstres, ne s'écrasent pas. Overflow explicite ; aucun malloc, taille de l'ancien dernier-intent inchangée.
- Lecteur **3 voix PCM16 génériques** conservées en BSS. Toute piste PAK mono 8k PCM16 valide (famille 5042..5138) est resamplée vers le ring DAC 22050 par morceaux ≤8192 frames, même si son WAV dure plus que les 16K frames du ring musical. Lecture PAK en flash, pas d'ISR I/O, pas de buffer wave map-wide.
- Le producteur musical SD n'est plus arrêté simplement parce qu'un dialogue garde une **lease logique PAK flash** : il vérifie le backing réel `physicalUsesMapFlash` et l'absence de source probe SD. Les prêts sur PAK SD continuent de bloquer le producteur. Aucune double tâche SD ou accès ZIP.
- Pas de modification des combats et projectiles : hooks exclusivement audio post-commit/post-presentation. Les déclencheurs sight/idle gardent la sémantique native existante ; aucune nouvelle mutation RNG n'est fabriquée pour ces événements.

## Test CYD obligatoire

Environnement normal `esp-cyd-inverted` ou `esp32-cyd`. Vérifier SOUND ON, M_DM2TTL avant premier affichage et une fois seulement, puis :
1. Entrance, dialogue scientifique de plusieurs secondes : la musique **ne doit pas couper**, et les prochains STREAM doivent afficher `underflows=0 recoveries=0` si le backing est bien flash. Tester un dialogue long, sans cliquer immédiatement.
2. Flingue contre caisse puis Malwrath : les deux doivent produire le son 5046, avec une éventuelle douleur 5099.
3. Charger la sauvegarde Malwrath, observer ses trois coups : `[MONSTERSFX] ATTACK ... id=5072` et `[SFXGEN] START id=5072`. Attaquer à son tour ; vérifier les sons `SFXP1` et `SFXGEN` sur la même session.
4. Quitter/revenir : aucune fuite de ring/PAK/SD/Timer, `shapeData=0x0 mediaTexels=0x0`. Surveiller `SFXGEN DROP`, `FAIL-TIMER`, panic/WDT et heap8.
5. D'autres monstres sont servis par les **mêmes 14 familles**, sans code ajouté au fil des rencontres ; validation statique du corpus ne remplace pas une écoute matérielle représentative.

**PENDING CI et PENDING nouveau test CYD. Ne pas fusionner sur le test précédent de MENU-M1.**


## Validation finale CYD — 17/11/2026 (PASS borné)

Log réel `platformio-device-monitor-261117-221926.log` : 1683 lignes, 238313 octets, SHA256 `b0892983d52d6fba51f4fe455fad883fd2ae8c1a02b9f6465d14ca70fbf8ab83`. Branche audio effectivement testée `033617a3691b9384c1ec20acedf092783c9b644a`, issue du rebase ARCH-RC7 ; puis intégration sans perte sur BOOT-LEGALS main `51208686828b5887db54c00d2cc378010b1ad1ac` dans `30dd0f4f68bd79cd5ae16be78fe7b0795b460390`. Cette dernière combinaison nécessite CI (pas de second test physique spécifique du rebase).

Scénario : menu titre avec `M_DM2TTL.wav` (préstart avant première présentation), LOAD valide slot04, Entrance, Malwrath/Pinky/monstres supplémentaires, tirs, ripostes, effets de douleur/mort, retour menu. Sous `M_STALKS.wav` : FINAL 2454411 frames, ~111,3s, `underruns=0 recoveries=0 gapsOver90us=0 maxSilentFrames=0`, max SD read 4328µs, `catchUpBursts=12 maxPublishGapMs=530 gapsOver500Ms=1`, ring minimum STREAM 12589 frames. Contraste avec test 19:13 sur ancien code : `underflows=21159 recoveries=3` ; nouveau rattrapage validé en charge dans ce scénario.

Effets : **34** `[SFXGEN] START`, **34** `[SFXGEN] END`, **0** `[SFXGEN] DROP` ; un `[SFXP1] STREAM-FALLBACK id=5046 ... loss=no`. Malwrath `SIGHT id=5097`, Pinky `SIGHT id=5093`, 1 `SIGHT-HOLD`, six `MONSTERCOMBAT COMMIT` incluant plusieurs douleurs et morts. **0 `PAIN-HOLD` constaté**, donc sa garde 250ms n'est pas matériellement prouvée malgré les dommages non létaux. **35 `AUDIOINTENT OVERFLOW`**, sans DROP générique correspondant ; garder le diagnostic FIFO distinct de l'audio effectivement joué. L'utilisateur reteste à l'oreille et indique que tous les sons semblent présents et le résultat est satisfaisant.

Mémoire/teardown : `shapeData=0x0 mediaTexels=0x0`, `RAMBUDGET HEADROOM_OK`, heap8 observé ~59808B en gameplay, `SYSEXIT MENU-READY resident=empty`, `ENTRANCEMUSIC FINAL timer=OFF file=CLOSED`, aucun crash/panic/WDT. **PASS matériel borné** de la continuité musique + SFX de ce parcours. Non couvert : tous les monstres/cartes, écoute des 16 secondes du menu jusqu'à `END_ONCE`, pause prolongée en dialogue, PAIN-HOLD effectif ou nouveau firmware combiné BOOT-LEGALS. Les mentions PENDING précédentes décrivent les essais antérieurs et sont remplacées, pour ce scénario, par le PASS ci-dessus.



---

<a id="record-8855d4bb24eb5e2a"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_NATIVE_MUSIC_P1_AUDIT.md:1`

# AUDIO-NATIVE-MUSIC — P1 audit / offline P2 preparation (not CYD validated)

Issue #507. Verified main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a; push CI 47103088255 SUCCESS. Isolated branch only. Read PORTING_STATUS, DOCUMENTATION, AUDIO-427 SFX-only, AUDIO-LOAD-V11 heap guard and CYD_TEST_RUNNER. No production changes in this commit.

## Actual ownership on main
- esp_audio_entrance_music.cpp: main-task synchronous SD File; static raw[1024] + decoded[2041] = 3065 B of static scratch, shared even for SFX-only; one 16384-byte INTERNAL|8BIT ring allocated on session begin, timer/IRQ consumer acquires wr, advances rd with release. Producer publishes wr once after gain. SFX independently overlay already published future samples with existing lead guards. No SD in ISR.
- begin() guards before 61440/24576, after 46080/16384; no change. closeMusic() disables phase, stops/removes timer then frees SD/ring; retain same cleanup and intent semantics.
- refill() uses fact count to trim ADPCM padding, loops gameplay/intro/intermission, finite title. Prime 8192, recovery 4096, normal 2 / catch-up 4 blocks, 200 ms initial fade only (4410 frames).
- Legacy gain is PCM16 /15 gameplay, /33 intro/title/intermission, integer soft knee above 96, max magnitude 111, then initial fade and dynamic volume. Junction trim actual header 75%, not stale comment 85%. PCM candidate already represents pre-fade/pre-user-volume DAC codes; never apply divisor or knee twice.
- Main route table: Entrance M_STALKS, Sector1 M_E1M3, Junction M_DEAD; Sector2 is still deferred. Menu M_DM2TTL, intro M_IN_CIT, stats M_INTER. No permanent Sector2 assignment before route decisions. Candidate AB uses an explicit isolated diagnostic route, not a production route change.
- Main Test Runner 52 registered cases (8 descriptors), live session does not itself service physical audio. #496 head fb7dd0ae0f16b7a29eef2130599e55a64324a1ca has dynamic MusicDecodeWorkspace and private admission diagnostic; CI 47105072525 FAILURE, do not import P2. P1 reported 3084 B dynamic allocation only on that branch; main scratch is static. P1 log figures in #507 are not main measurements. #364/#496 untouched.
- PCM 22050 B/s (1,323,000 B/min); approximately 2x IMA SD payload. Removing scratch requires eventual removal or ADPCM-only lifetime ownership, including removing SFX-only dependence on decoded[] without changing SFX. No gain yet.

## Offline AB preparation
Use Python 3 and FFmpeg on PATH, from repo root. Keep original ADPCM on SD at /doomrpg/music/opl/M_E2M2.wav. Candidate at /doomrpg/music/pcm/M_E2M2.wav. Do not copy music to Git. These paths are preparation only; current firmware does not select either Sector2 asset.

```sh
python ESP32/scripts/prepare_native_music.py --reference M_E2M2-IMA.wav --master M_E2M2-master.wav --output sd-test/doomrpg/music/pcm/M_E2M2.wav
```
Master must be same recording, alignment and sample count after resampling. Explicit --trim-to-reference only for confirmed excess tail, never pad. Alternative --from-reference instead of --master creates control from the existing ADPCM decoder, not a quality improvement. Separate output path and no overwrite. Use reference divisor 15 for Sector2. FFmpeg resamples master to PCM16 mono; offline exact legacy integer gain/soft knee, gain matching to native decoded reference RMS (within 0.1 dB, before initial fade and user volume), RIFF PCM format 1 U8, data length excluding odd pad. RMS equality is not a perceptual loudness guarantee. Preserve headroom/soft knee; no independent peak normalization. No dither in baseline to preserve codec-path control; evaluate deterministic triangular dither as separate matched candidate later. Report frames, gain, RMS delta, peak codes and SHA. No source recordings provided to agent.

## Next implementation gates
P3: strict bounded RIFF parser; validate PCM format/rate/byteRate/align/data bounds/padding; reject missing/duplicate/invalid chunks and short reads. Use same producer task; snapshot rd/wr, reserve free range, split at physical wrap, read both spans before publishing, apply initial fade once and dynamic track/master volume in-place; update metrics only after success, wr release once. No consumer access before publish. Keep ADPCM path, original SFX mixer, all timer/guard policies. Fail closed on IO, do not hot-switch after partial read. Explicit diagnostic AB selection of one path at a time; ordinary route mapping unchanged. Need prove historical source/hash checks rather than weaken.
P4: host actual parser/refill tests and mutants for odd/even data, wrap, invalid file, short second read, volume/fade, loops/finite title, cleanup and SFX overlay. Runner separate guarded suite uses real session and equal setup, baseline and PCM on same map, reports pre/post SD/ring/scratch heap/largest, read bytes/us/max, producer us, DAC consumed frames/FNV, underruns/recoveries, SFX and cleanup. No skipped or guard-rejected audio PASS. If Sector2 can't admit audio under unchanged guards, report rejection and run both formats in separate admitted diagnostic context (e.g. Junction), not an artificial memory relaxation. Then manual acoustic AB, normal gameplay and all-map expansion.

Status: local synthetic offline smoke test (one valid IMA block, 9 frames, odd padding; ffprobe pcm_u8/mono/22050/9, RMS delta 0). No actual M_E2M2, no firmware compilation, no CYD evidence, no production reader or runner yet. Not merge-ready.

## P2a — explicit final IMA block padding (user report)
M_E2M2 master resampled 3352576 frames, reference 3353363 = 1643 × 2041 frames, excess 787 (~35.69 ms). Consistent with full final IMA block declared by fact; actual user files not available for inspection. Use `--pad-master-to-reference` only for an already aligned recording: requires reference fact equal to encoded capacity and 0 < excess < one block. Appends PCM16 zero (output U8 128) only; does not truncate original content or rewrite reference. Full playback RMS match includes the padded tail. Strict default and explicit master trim remain unchanged; options mutually exclusive. Report master/reference/padded frames. FFmpeg versions can differ in fact count: local 4500-frame synthetic input encoded as three blocks with fact=4500, so test full-block fact explicitly as a separate fixture. No firmware changes.

## P2b — master is authoritative (supersedes P2a)
User explicitly rejects inheriting a potentially padded/lossy reference duration. Master mode never adds or removes samples after resampling. For a full final IMA block with excess less than one block, trim only the decoded reference for RMS comparison; report ignoredReferenceFrames. M_E2M2 expected output 3352576 frames, ignoredReferenceFrames=787. Other length mismatches fail closed. Remove both former alignment options (including --pad-master-to-reference); regenerate the padded experimental asset under a new filename and replace only the PCM SD copy. Optional --reference matches common-interval RMS for A/B only; --master alone uses fixed legacy divisor and knee, gain=1, no dependency on ADPCM, no RMS comparison. --from-reference remains an explicit codec-path control requiring --reference. No claims of content alignment or master integrity from frame counts alone. Updated host test covers exact master length, optional reference, codec control and mismatch refusals; test execution pending. No firmware changes.



---

<a id="record-908c17e1ffab5992"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_NATIVE_MUSIC_P3_PENDING_CYD.md:1`

# AUDIO-NATIVE-MUSIC P3 — initial gameplay A/B candidate, pending CI/CYD

Issue #507 / draft #508. Main still 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. User prepared M_E2M2 master-duration PCM. Two opt-in profiles, same production alternate-panel flags, no bringup or runner. Sector2 catalog 3 / BSP loadMapId 4 only, mode 1 ADPCM /doomrpg/music/opl/M_E2M2.wav, mode 2 PCM /doomrpg/music/pcm/M_E2M2.wav. No permanent route assignment; no cross-format fallback; missing/invalid asset uses existing SFX-only policy, not a music PASS. Same pre/post heap guards, clock, ISR, SFX and ring. Both profiles retain original static ADPCM scratch (3065B), so this is not yet a RAM-saving claim. Existing SD parser remains intact. PCM parser accepts terminal data, canonical PCM fmt16, bounded metadata, rejects fact, wrong format, missing/duplicate fmt, truncated RIFF and padding. Reads up to 2041 frames straight into two free ring spans; after complete read, fade and dynamic volume applied in place; one release writer publication. Failure closes existing owner. Loop exact data frames; no inherited IMA padding. PCM16 stats unavailable for PCM. AB final telemetry includes payload bytes, aggregate read/refill times (wall time, not pure CPU), max refill, heap/largest, DAC consumption/underrun/recovery/SFX. Existing signal/IRQ logs still present. No automatic test runner adapter yet.

Build/flash each profile separately, load same Sector2 checkpoint, verify route OPEN/WAV_OK/PLAY, listen and play same actions for >=30s, return menu for FINAL, save separate complete logs. Do not overwrite checkpoint. If heap guard rejects either, report (no guard reduction). Run longer than one track duration to verify loop if practical. No local Xtensa build or CYD test; CI pending. Host test source added, no host execution claimed. Further work: runner registration with real admission/cleanup, host actual publication oracle, scratch ownership, all routes.



---

<a id="record-7bbe8bf6f0f9244f"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P10_COMBINED_QUALIFICATION_PENDING_CYD.md:1`

# AUDIO-PDM P10 — combined runner qualification (physical CYD PASS)

Base main verified after PR #521 merge: `019b35d07e12f5d3038b451facf5ecf01dc54a96`. PR #520 credits/title/intro and PR #521 axe/SFX attribution both merged. Combined #521 head eb470786ee9aa6c0d168ca613668dfe84eda09a5, push 47854834499 / PR 47854850941 SUCCESS. Prior normal CYD evidence: MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md and MILESTONE_AUDIO_PDM_P9H_AXE_ROUTES_PENDING_CYD.md. Individual acoustic acceptance is not combined physical certification.

## P10a — freeze and qualify existing runner

No firmware, assets, guards, partition, runner registry, profile or expected witness changes. No separate audio profile. Original SD PAK and current PCM assets, existing inverted panel environment `esp32-cyd-test-runner-inverted`, Serial 115200. Capture from cold reset including embedded SHA. Same flash and boot:
1. AUDIO SD GATE (1): require blocked=1 granted=1 outerHeld=1 depthRestored=1 joined=1 gateIdle=1 prefill=1; no unsafe teardown.
2. AUDIO NATIVE (4): real header-spawn Junction (M_DEAD), Entrance (M_STALKS), Sector2 (M_E2M2), Sector1 (M_E1M3), in that order. Require actual route admission, stream, exactly one mixed SFX/no rejected, memory and owner handback, cold replay where applicable. No relaxed guards or skipped case.
3. FULL REGRESSION (102): only if targeted cases pass; expected 107/107 total, no FAIL/SKIP/UNSAFE. If any failure, capture Serial and diagnose exact cause before changing production or test. FULL covers registered cases only, not all gameplay.

Existing runner isolates test persistence; no user save edits. No local build or physical result asserted. Combined normal gameplay smoke (fresh START/HELP/LOAD, SOUND OFF, SAVE/reload, combat, transitions and assigned/unassigned map route verification) is a distinct later gate. Remaining maps' soundtrack selection and actual heap admission are not yet certified; issue #507 and #261 stay open. Loading music remains deliberately deferred; do not broaden this qualification into continuous-loading audio or arbitrary buffer/voice changes.

Next decision from actual Serial. No new code until baseline warrants it. No merge authorization for this new PR.

## P10a physical acceptance — 7 December 2026

Exact firmware `26874f91f528e7816744b539f068b1ac8ef8767e`, esp32-cyd-test-runner-inverted, capture platformio-device-monitor-261207-170718.log, 709657 bytes, SHA256 50b6d8957684ce9505e5a7fbd35e06d55af323d5a9e53bd5c567e2c092de2b66. One POWERON_RESET, 30 registered suites, 102 FULL cases. Main still 019b35d07e12f5d3038b451facf5ecf01dc54a96; PR #522 tested head push [47857612053](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47857612053) and PR [47857626668](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47857626668) SUCCESS.

| Run | PASS | FAIL/SKIP/UNSAFE | Sampled min heap8 / largest / runner stack (B) |
| --- | --- | --- | --- |
| 1 AUDIO SD GATE | 1/1 | 0/0/0 | 110392 / 73716 / 5068 |
| 2 AUDIO NATIVE | 4/4 | 0/0/0 | 47120 / 38900 / 2460 |
| 3 FULL | 102/102 | 0/0/0 | 46948 / 36852 / 1276 |

107 actual CASE results PASS. Both SD gate witnesses all seven flags=1. AUDIO NATIVE four actual routes twice plus cold Junction replay: nine production Core0 FINALs, 3973920 submitted samples / 8279 TX (~180.22 s), zero overflow, DMA errors, short writes, SD wait misses, final clipping, all four SFX rejection reasons and reserve empties. All nine route streams mixed=1/rejected=0, immutable=1/player=exact, cleanup task JOINED, pin RELEASED, file CLOSED, gate OFF. Minimum production worker stack 1892 B. Maximum gap 41065 us, maximum read 5426 us. Junction reserve7680 B, Sector1 3840 B, Entrance/Sector2 reserve0 in this runner: direct path passed the exercised steady stream, not proof of buffered SAVE or stress resilience with zero reserve. PDM standalone PASS, separate diagnostic worker and all four resident cases PASS; five diagnostic workers each completed both cues and exact heap handback; their min stack1124 B distinct from production runtime. Junction Destroyed resident worker uses test M_STALKS, not proof of a production soundtrack assignment.

Cold baseline 112816 B -> 112344 B (-472, exact replay and subsequent route releases), save_isolation first case -200 B, standalone PDM -36 B, final 112108 B. All other 104 case clean witnesses exact heap before/after, memory=1 for all 107. These are bounded first-use retentions observed on this boot, not a proof of permanent allocation or general absence of leaks. No reset or unsafe cleanup. FULL ends COVERAGE scope=registered-only. Original PAK 241 entries, boot flash HIT no writes. No change to firmware, test or guards after test.

P10a PASS for combined registered runner. No need to repeat FULL102 for documentation-only commit. Remaining actual normal gameplay qualification and soundtrack routing/admission on Sector3 and the six unassigned maps (Sector4-7, Junction Destroyed, Reactor) are separate. Do not equate PDM resident test track override or SD gate synthetic stress with all-map production music and SAVE proof. No acoustic conclusion solely from runner log. Issues #507/#261 remain open; no merge without explicit authorization.



---

<a id="record-5eeeb23e4ead5ac4"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P1_PENDING_CYD.md:1`

# AUDIO-PDM P1 — standalone hardware PCM-to-PDM feasibility (pending CI/CYD)

Branch agent/esp32-audio-native-music-p1, PR #508, parent 736d6b5dbc4e6a1c6dd03721c625da6145146f5d. Main unchanged 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. P4b CI 47243919582 SUCCESS. User reports all musical restitution poor despite clean PC PCM16. Last CYD capture platformio-device-monitor-261204-023033.log: intro and Entrance zero observed underflow/recovery and zero clipped music in the shown 25s/40s windows. No evidence that transport discontinuities explain sound. User explicitly approves experimental PDM.

References: https://github.com/Witali/yoRadio/blob/main/docs/ESP32-2432S028-CYD2USB.md (different CYD revision, modern driver; not proof for classic board); https://docs.espressif.com/projects/esp-idf/en/v4.4.4/esp32/api-reference/peripherals/i2s.html ; IDF v4.4.7 components/driver/i2s.c and components/hal/i2s_hal.c inspected. Legacy i2s_set_pdm_tx_up_sample gives rx->mux after taking tx->mux: do NOT invoke it in TX-only. Use driver default fp=960 fs=sample_rate/100. I2S0 only, digital GPIO26 only, clock pins unassigned, DAC2 disabled. Driver uninstall internally disables both DAC channels; GPIO25 never configured as DAC output by this test. Verify touch after test. Existing on-board analog filtering not verified; PDM is experimental, not a proven replacement; stop/reset if strong noise, heat or discomfort. Startup and tail fade of signed PCM, not a physical bias ramp.

Existing esp32-cyd-test-runner-inverted or normal. Select AUDIO PDM (1) on final page. No gameplay or SFX, no new profile, no normal build code change, no SD assets change. Source /doomrpg/music/pcm/M_STALKS.wav exact 4390302 mono PCM16 frames as previously observed. First 264704 samples (~12 s), gain 75% of PCM16 full-scale (not level-matched to P4b), 100 ms music fades, duplicate mono into stereo slots to avoid classic mono packing ambiguity. DMA 4*256 stereo PCM16 frames =4096B payload plus driver overhead. Fixed 1024B in-place expansion workspace in diagnostic context. No DAC8 ring. Prime signed zero before attaching GPIO, drain five zero blocks, bounded 40ms write timeout, main task synchronous driver copies. Audio output only during selected case; report source FNV, exact submitted count, DMA completion event counts/bytes, queue overflows and DMA errors, wall time, SD read/prepare/write timings (write includes waiting, not CPU utilization), heap/DMA before open/install/cleanup. Driver events prove DMA activity, not analog quality nor exact consumed samples. Teardown disconnects GPIO26 to input/floating, uninstalls driver, closes file, checks world and DAC owner idle. Common runner guard unchanged (512B per case), report exact deltas. FULL count 57; prior audio_native remains 4 cases and unresolved Sector2. This first PDM-only probe compares informally to previously heard DAC; no claim matched-volume A/B. No local build or material test. 

## P1b — full-scale listening (pending CYD)
User reports a markedly better audible result on P1 and requests louder output. No Serial capture yet; no formal hardware PASS claimed. Increase PCM gain from 75% to 100% (+2.50 dB digital amplitude), keeping the exact same source interval, duration, fades, DMA, GPIO, driver and cleanup. No digital gain above unity and no new buffer. Report oracle and negative fixture updated. Analog overload remains possible; stop on severe distortion or unusual heating. No gameplay integration, no main merge. No local build performed.

## P1b — CYD material PASS (2026-12-04)
Capture platformio-device-monitor-261204-024852.log, exact SHA 55a8a6b37b953d495eb53ad78eb01800e9d2bb90, inverted runner. AUDIO PDM 1/1 PASS, unsafe=0. 264704 submitted frames, source FNV 26dd7e8b, 1039 TX_DONE events /1063936 DMA bytes, 12076ms, zero overflow/DMA errors, min/max -15323/12888, nonzero 263375. Heap before 111696, after SD 107308, driver 102256 (5052B driver allocation), cleanup 111660 (-36B); largestDMA 73716, stack min4956. Read 389634us, prepare58532us, write6207421us inclusive wait, maxRead3877us, maxWrite6854us. User reports good sound, slightly low volume but requests unity gain unchanged. No formal full-regression or long gameplay result. P2 uses same PDM mode with longer DMA reserve and normal gameplay, pending validation.



---

<a id="record-ce2d6c62c9da693e"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P2_PENDING_CYD.md:1`

# AUDIO-PDM P2 — real gameplay transport (pending CI/CYD)
Parent 55a8a6b37b953d495eb53ad78eb01800e9d2bb90; main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a unchanged; PR #508. P1b hardware PASS and user reports substantially improved sound, requests gameplay and unity gain. See P1 milestone for measured values.

Normal/inverted firmware only: existing Intro, Entrance, Sector1 PCM16 routes use I2S0 hardware PDM at GPIO26, 22050Hz signed stereo duplicate as in proven isolated test, unity volume gain, 100ms startup fade. No second SD File, no DAC8 ring or timer for those routes. Other routes, fallback SFX-only, menu/intermission and runner audio_native remain legacy. Keep original heap admission thresholds, one SD owner, no task/ISR reads. Driver 8*480*4=15360B payload (~174ms nominal, ~152ms usable free queue); this is a deliberate latency/heap compromise, NOT proven savings. Reuse decoded[] and raw[] (no new PCM buffers). Only startup priming may wait (8 bounded writes), gameplay writes use zero ticks and event credits, maximum four blocks per service, partial write retains exact pending bytes. Auto-clear underrun; report TX_Q_OVF (lower bound, not exact underrun count), DMA errors, short writes, max pump gap and cost; stop on driver/SD errors. No claim DMA completion proves analog playback. Existing render pump, main service, death preview, pickup handoff route to exclusive PDM; all stop paths retain phase/file owner checks. PDM cleanup detach pin, uninstall driver, close shared File, log actual heap. 
SFX: existing three voice structs, validated original PCM16 8k flash PAK, same nearest neighbor phase and gain divisors mapped to PCM16, per-voice saturating mix, no allocation. Borrow an existing verified flash PAK lease for active voices only, never close borrowed lease; admission defers FIFO while PAK open. STOP_ALL clears future voice generation, cannot retract already submitted DMA. Pickup modal handoff admits progressive cue but does not claim whole effect mixed; returns DEFER. SFX latency and parity not yet validated. No change to SD assets/PAK/gameplay/render or existing envs. Keep analog caution, monitor touch, temperature, sound. No local build performed; host quantizer test added to CI. P2 candidate is not merge-ready. 



---

<a id="record-1c6d9b4eb7d3508e"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P3_PENDING_CYD.md:1`

# AUDIO-PDM P3 — mono DMA and bounded catch-up (pending CI/CYD)

Rebase base 54b9a05d6e71df8826cf6f5669539c637aa2fb37; prior tested branch f372e0bd05a09366a4ab8bfe63bef48090621f9c; exact pre-rebase history preserved on agent/esp32-audio-native-music-p1-pre-rebase-20261204. Aggregate replay commit bd4551159a8d8729ac15a3d2bd4208846bcb008b carries all prior assets and audio work and both CI changes; no main merge.

P2 actual capture platformio-device-monitor-261204-025949.log: intro 9414ms 204480 submitted, 430 TX_DONE, 4 TX queue overflows, max pump gap232ms, driver16532B, heap release -28B. Entrance 25519ms 528000 submitted, 1156 TX_DONE, 58 overflows, max gap432ms, max pump10808us, max read4148us, 7 SFX prepared zero rejected, zero clipped mix/DMA errors, heap 68296 before/63920 open/47396 driver, observed min steady43012 after dialog topology. Driver+SD 20900B. Sector1 restored checkpoint, 11204ms 213600 submitted, 503 TX_DONE, 59 overflows, max gap425ms, 2 SFX, zero clipped mix/DMA errors; heap 69048/64672/48164. Exit/menu successful. User confirms markedly improved sound but audible breaks. TX overflow is a queue witness, not exact acoustic underruns; legacy DAC FINAL zeros are not PDM continuity proof. P2 CI 47247763016 failed in extracted pickup host fixture (undefined pdmLive/pdmPump); select legacy compile guard in that fixture without weakening its existing assertions.

User asks to preserve engine rather than add renderer checkpoints. 2KiB mono PCM16 is only 46.4ms; isolated P1b 9440B dynamic was not gameplay P2 budget. P3 tests hardware mono mode I2S_CHANNEL_FMT_ONLY_LEFT, as supported by ESP-IDF v4.4.7 i2s_hal_tx_set_channel_style and i2s_hal_tx_set_pdm_mode_default. Adjacent 16-bit sample pairs swapped in software for classic TX FIFO. Mono packing and acoustics are not validated on this hardware yet; isolated PDM test remains stereo. 16*480*2=15360B same DMA payload as P2; nominal 348ms vs174ms, effective free queue 15*480/22050=326.5ms. Extra driver descriptors and event queue cost some RAM; measure, existing admission floor unchanged. Event queue 40, service drains <=32 per poll; max 8 descriptor writes per pump, soft 12ms budget checked between blocks, zero DMA wait in normal gameplay. Source and gains unchanged, no new PCM buffer, no new task, no SD ownership changes, no renderer, input, gameplay or LCD timing changes. Added maxCredits/catchUps/gapsOverReserve telemetry. Remaining 432ms gaps still exceed this reserve; cannot claim zero cuts. If persistent, design a dedicated producer with explicit storage ownership rather than modify world renderer. Existing menu title file missing in capture, unrelated to PDM. New main load/save assets must be synced to SD. Local PlatformIO unavailable; new candidate CI and material test pending. Normal profile esp-cyd-inverted.



---

<a id="record-f64671bc67464b60"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P4_PENDING_CYD.md:1`

# AUDIO-PDM P4 — adaptive reserve and critical catch-up (pending CI/CYD)

Branch agent/esp32-audio-native-music-p1, PR #508. Parent P3 b472131adc5498b77746e39d9c00c24f04b518eb; main verified 54b9a05d6e71df8826cf6f5669539c637aa2fb37. No renderer, gameplay, LCD, route, assets, gains or SD ownership change. No extra task.

## P3 CYD evidence
Capture platformio-device-monitor-261204-084420.log, normal inverted firmware; log confirms slots=1 pairSwap=1 dmaFrames=480 dmaCount=16 but does not print exact firmware SHA. Intro: 7843ms, 171360 submitted frames, zero overflow, max gap231ms, max pump8870us, heap77336/72960/55828, close77308 (-28B). Entrance: 37887ms, 827520 submitted, 9 overflows, 2 gaps over reserve, max gap459ms, max pump14073us, max read4688us, 7 prepared SFX, no rejects/clipping/DMA errors, heap68184/63808/46692. Sector1: 77316ms, 1688640 submitted, 28 overflows, 1 gap over reserve, max gap364ms, max pump16071us, max read4698us, 57 prepared SFX, 0 rejects/DMA errors, 68 clipped mix samples, heap70188/65812/48708. User reports better but remaining cuts. Real save UI navigation, restore Junction and Sector1, exit/menu success. No PDM generalization yet. PDM driver delta ~17104..17132B; Entrance headroom above admission floor only612B. TX_Q_OVF is not an exact underrun counter. Old DAC FINAL zeros are not PDM proof. P3 CI 47249304135 failed legacy exact-source SFX lifetime assertion; P4 preserves legacy expectations and checks extra PDM lifetime/ACK explicitly, isolates guard order per backend.

## P4 bounded experiment
16 descriptors as before, optionally 18 when heap after source open >=65536B. Extra payload 1920B plus driver overhead; 392ms nominal, 370ms usable vs 348/326ms baseline. Actual guard 46080 heap8 and 16384 largest8 unchanged. If expanded install succeeds but post guard rejects it, uninstall before retrying base once; base failure fail-closed. No new PCM scratch. Based on P3 budgets expect intro and Sector1 eligible; Entrance stays16, actual measurements decide. Prime unchanged. TX overflow saturates software credit witness to driver free queue capacity; normal 8 descriptors/12ms soft budget unchanged; urgent (>=half descriptors free) up to count-1 descriptors/24ms soft budget with zero DMA wait, checked between blocks. Can add latency to a busy game tick; measure maxPumpUs and user responsiveness. Additional telemetry dmaCount/urgentPumps/budgetHits/maxDebtAfter/fullRefills. Tests cover budget threshold, cap, overflow recovery and urgent limits. Cannot cover 459ms gap with even expanded reserve; no claim that cuts vanish. If remaining, audit independent producer feasibility and explicit SD arbitration (no uncontrolled cross-core File/PAK/intent access) before implementation. Preserve 22050 mono PDM unity gain. Existing test runner unchanged. Local firmware build not performed. P4 CI and hardware pending.



---

<a id="record-24298942373439b8"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P5_PENDING_CYD.md:1`

# AUDIO-PDM P5 — isolated dual-core transport feasibility (pending CI/CYD)

Branch agent/esp32-audio-native-music-p1; draft #508. Parent ec773f2a784ab4238c609367ae1d6d2e54a5bac7; main verified 54b9a05d6e71df8826cf6f5669539c637aa2fb37. P4 CI 47292931503 success. No main merge.

P4 material capture platformio-device-monitor-261204-113450.log (2648 lines; no embedded SHA). Intro 23880ms/525120 frames, 18 descriptors, zero overflow, max gap231ms, max pump12238us, admission heap77312->72936->53784, cleanup77284. Entrance 102353ms/2247360 frames, 16 descriptors, 8 overflows (all by 20s, subsequent long SAVE/LOAD selector idle), 2 gaps over effective reserve, max gap430ms, max pump15952us, max read4693us, 8 SFX prepared zero rejected, no DMA error/short write, heap68160->63784->46668. Sector1 80239ms/1761600 frames, 16 descriptors, 5 overflows only in last 10s window, 1 gap over effective reserve, max gap438ms, max pump26608us, max read4776us, 44 SFX prepared zero rejected, 37 clipped mix samples, 15 budget hits, max debt3, heap68912->64536->47452. No matched trajectory or exact acoustic dropout count; user reports improved but strained. Load and menu return succeed, missing legacy title file still unrelated. P4 reserve increase never admitted in gameplay; cannot fund new worker on top of current 16 descriptors at Entrance (588B margin). Sector1 measured read+prepare+write 4.462s /80.239s (~5.6% elapsed, not exact CPU use); scheduling gaps dominate.

## Source audit and ownership
Arduino ESP32 2.0.17: libraries/SD/src/sd_diskio.cpp AcquireSPI calls beginTransaction/endTransaction; libraries/SPI/src/SPI.cpp SPI_PARAM_LOCK uses mutex unless CONFIG_DISABLE_HAL_LOCKS; tools/sdk/esp32/sdkconfig leaves that flag unset, CONFIG_FATFS_FS_LOCK=0 and CONFIG_FATFS_TIMEOUT_MS=10000. libraries/FS/src/vfs_api.cpp uses fopen/fread/fseek/fclose, no shared File/cursor ownership guarantee. ESP-IDF v4.4.7 components/fatfs/src/ffconf.h FF_FS_REENTRANT=1, timeout from config; this is volume operation reentrancy, not same File or lifecycle protection. SPI master docs require single task or mutex for same device: https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32/api-reference/peripherals/spi_master.html. Arduino SPI implementation is separate, not a proof of whole project thread safety. Verify actual installed SDK config from CI/build before production adoption. Global EspAssetPack open/close, cache/metadata/stats/flash leases and native audio intent FIFO are mutable main-task owners, not safe to access from worker. Previous PERF-DUALCORE P7e measured 2424B for a 2048B pure decode task, retired due poor benefit; SD/I2S task needs its own measured stack.

P5 is deliberately a runner-only isolated test. Core0 owns its own music File, I2S install/write/uninstall, mono pair swap and PCM workspace. Core1 owns a separate short-lived read-only SD File on the source PAK (raw first 512B, not EspAssetPack), both serialized by one explicit mutex, no shared File, mount/erase/write or gameplay. Core1 runs 450ms CPU bursts with interrupts enabled and yield between bursts, longer than the worst P4 gap. Test uses 10x480 mono DMA =9600B, nominal217.7ms/effective195.9ms, 4096B worker stack (IDF bytes), dynamic mutex/task, bounded 960B runner-only PCM workspace. Reduced payload saves 5760B versus P4; actual allocation and projected gameplay admission must be measured, not assumed. No production guard relaxation. Blocking I2S writes with 40ms wait only on worker; no wait on main except explicit diagnostic SD transaction. 12s source interval, unity gain and short fades, no fixed master length beyond minimum 264000 frames. Main waits for terminal release/acquire state AND suspended task before deletion, no forced deletion of active owner; bounded failed join aborts rather than release live resources. Heap/contiguity guard unchanged; cleanup tolerates <=512B existing runner threshold, repeat to detect retention. Existing P1 test unchanged. No SFX, real render, actual save/load, concurrent PAK cache or production SD arbitration yet.

Next if P5 passes: separate immutable flash SFX descriptor/range reader, bounded by-value synchronized command mailbox, no worker call into native intents or global PAK. Define a shared SD gate covering all production SD paths including save/config/UI/font and raw files, and stop/join before map/flash transitions. Measure stack and admission with real resident map (45KiB /16KiB floor unchanged); only then experiment on production gameplay. No new WAV conversion or gameplay/renderer/LCD changes in P5. Local build not performed; CI and material results pending.

Test existing esp32-cyd-test-runner-inverted, AUDIO PDM CORE0 (1) twice, not FULL. Require both PASS, zero overflow/DMA errors/short writes, worker core0, >=15 main 450ms bursts with matching read hashes, stack HWM>=512B, actual task/SD/DMA heap costs, no reset, clean heap return. Listen for continuity, verify touch menu after each run. Stop/reset on severe noise or heat. No acoustic guarantee from counters alone.

## P5a — refreshed music masters / runner compatibility (pending CI/CYD)
User asset commit `5002308e1d893f5b289153037648b11f74d315fd` changes PCM masters. Capture `platformio-device-monitor-261204-115815.log` boots P5 `5ea88fb88a646443342359eeef3194d9aaba611c` but runs selection 9 AUDIO PDM twice, not CORE0: old observed M_STALKS length 4390302, FNV 26dd7e8b both times, 264704 frames, 12075ms, no overflow/DMA errors, heap return -36B then exact. This does not establish that the refreshed file was on SD or that the worker passes. New M_STALKS Git blob size 12910636 bytes (6455296 frames if canonical 44-byte header); actual RIFF parser is authoritative. Remove fixed PCM lengths in standalone PDM and older AUDIO NATIVE mode 2 (M_E2M2), maintain strict parser and minimum frame counts 264704/457384, keep IMA exact length; CORE0 minimum 264000 unchanged. Report parser and boundary/short-source host fixtures agree. No new audio assets or gameplay changes in this fix; user asset commit preserved. Still require CORE0 twice with actual updated SD files. P5a not material-validated.

## P5a — CYD material transport PASS, refreshed master level unresolved (2026-12-04)
Capture `platformio-device-monitor-261204-130004.log`, boot SHA `46c166f1fa6a3e995087ff6404ddf6a7860a3afc`, inverted profile; PR CI 47325888592 SUCCESS. New M_STALKS RIFF reports 6455296 frames. Baseline AUDIO PDM run1 PASS: 264704 submitted, source FNV 6d4ddde2, 1039 TX events, 12075ms, no overflow/DMA error, heap 110576 -> 110540. At unity gain post-fade min/max -1666/+2264 vs historical -15323/+12888 in old master (different source), peak ratio 0.148 or -16.6dB on tested excerpt, not full-track loudness. User reports barely audible; no acoustic quality PASS. Do not infer driver attenuation from this comparison or amplify blindly; measure entire master and normalize offline if appropriate.
CORE0 runs 2 and 3 PASS, unsafe=0, 264000 frames, 561 TX_DONE /538560B, 12210ms each, 0 overflow/DMA error/short writes, 27 core1 450001us busy bursts and 27 SD reads each, source FNV 3242d2db and raw PAK FNV 5fc17866 identical across both. Max producer gap 21794/21793us, max read 4308/4329us, worker lock wait 4011/3543us, main lock wait 2124/2320us, stack HWM 1840B of 4096B. Heap before/task/open/driver 110540/105968/101592/90564 and 110068/105496/101120/90112; task+mutex 4572B, SD 4376B, driver 11028/11008B. First cleanup 110068 (-472B within existing 512B guard), second exact 110068; cause not identified, no repeated loss observed in two runs. Minimum runner heap 90120/89872, largest 73716. No production resident map or real render/SFX/save concurrency proven. P4 Entrance pre-open heap 68160 minus measured isolated worker+SD+driver ~19976 leaves ~48184B, only ~2104B above 46080 floor before any additional owners or arbitration; projection only, not admission proof. P5 transport criterion satisfied, no main merge. Next milestone must preserve guards and establish production ownership before enabling worker in gameplay. Documentation-only follow-up; WAVs and firmware unchanged.



---

<a id="record-0248efabf2b52219"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P6B_PENDING_CYD.md:1`

# AUDIO-PDM P6b — remaining assigned PCM routes and gameplay level diagnostics (pending CI/CYD)
Parent 06fe4f5f4c26470f93a3ba5bedf1fa6264a877f4; user SD assets/saves commit retained, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, draft #508. P6 runner first hardware PASS recorded separately, second run pending. Gameplay log platformio-device-monitor-261204-153912.log (no embedded SHA, contextual P4 production path): intro PCM 6227200 frames, 19025ms/418080 submitted, zero overflow/errors, heap 77312->72936->53784->77284; Entrance PCM 6455296 frames, 14468ms/304800 submitted, 19 overflows, 4 reserve gaps, max485ms, zero DMA errors/short writes, SD max5853us. LOAD V11 slot01 restores Junction map9 exactly, READY and actual moves/turns/doors, then CHANGEMAP Sector1 map2 commits. Junction music and title missing because old OPL paths still selected, SFX-only fallback works (2 SFX in Junction, no underrun). Sector1 PCM 6060288 frames, first 10005ms 220320 submitted, 0 overflows/errors, 2 SFX; capture incomplete for final cleanup. User reports quiet intro/Entrance, no Junction music. Not an SD or BSP failure proof.
Production-only PCM16 routes for M_DM2TTL, M_DEAD, M_INTER, all present in Git tree; existing three routes, unassigned maps, historical runner comparison, legacy fallback for unassigned, guard and track trim (Junction 75%) unchanged. Title never loops: last block zero padded, then complete DMA reserve of silent submitted blocks before close and idle pad restoration. Drain is a bounded transport policy, not proof of no loss under overflow. Intermission loops as before. No new asset mutation, no new task, no buffer; + bounded scalar counters. PDM-GAME logs raw peak, post-volume/fade peak (before SFX), effectiveVolume, raw first up to 264000 source frames FNV (for long files matches worker prefix length). Peak is session cumulative, not RMS; no blind gain boost. New pure host tests for signed abs and finite title tail arithmetic. No local firmware build or CYD validation; CI pending. Test normal inverted gameplay, title one-shot, intro, Entrance, LOAD Junction, Sector1; verify updated SD Git blob and first 12s peak, no additional decoder changes. P6 production worker integration remains separate; no main merge.



---

<a id="record-8bdcc0cf69a155a2"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P6C_PENDING_CYD.md:1`

# AUDIO-PDM P6c — recover LOAD admission and protect stats LCD; bounded listening trial
Parent dbbac801d875ef5a7736fb5625dde8f9657a74fd; draft #508; main 54b9a05d6e71df8826cf6f5669539c637aa2fb37. P6b hardware capture platformio-device-monitor-261204-160037.log (contextual SHA, not embedded) FAIL: title raw/music peak23075 at unity, intro raw6046 music5604 after fade, Entrance raw/music12158 at unity (56.385s, 35 overflows, 3 short writes, 0 DMA errors, 7 SFX, 8 reserve gaps, max594ms). First 264000 raw samples FNV4b5c6fd3 (worker FNV is not a comparable raw hash without auditing its transform). Fresh Entrance heap68136->63760->46656 admitted. Slot06 restore and INTER both heap67124->45668, below unchanged 46080 guard by412; PDM rejected before routing, both clean return67124. Loaded world READY. Endmission DRAW PASS 29/29, 30/30, 153600 bytes, heap67124->61988->71488; then ACTIONFEEDBACK EXPIRE kind4 after STATS-PRESENTATION, overwriting physical stats via old logical framebuffer. User reports partial old screen and lower HUD glitch. Continue touch hit at y216, ACK and actual Junction READY; M_DEAD PCM PDM admitted, two moves; Sector1 not reached. No panic or BSP failure.
P6c keeps current assets, save format, track routes, cooperative pump, existing post-driver heap/contiguity floor. On measured reserve refusal, retry smaller 18->16->14->12, uninstall each rejected driver before retry. Fail closed at12; no speculative smaller floor. This is a containment fix, NOT underrun resolution; reserve decreases, later CORE0 integration remains separate. Init timestamp now valid even on admission failure. Production-only soft knee track gain trial: intro300%, Entrance200%, unity elsewhere, SFX unchanged, knee24576, asymptotic32767, master volume/fade after knee, musicLimited measured separately. No offline WAV changes. Not a calibrated analog output or integrated loudness measure. Action engine service and presentBase now no-op while actual stats owner armed; prevents source-world feedback expiration and logical framebuffer repaint over direct physical LCD. Guards are ESP32-only to avoid desktop/standalone ABI changes. Static ownership assertions and pure arithmetic host test additions, no local firmware build/CI or hardware PASS yet. Recheck fresh/LOAD slot06, intermission held several seconds and ACK, Junction and Sector1, gain/limiter/overflows, no world present while stats. Main untouched.

## CI recovery
P6b CI run 47357152273 job 145124620873 failed before firmware build: artwork/player_death/tools/build_assets.py:78 assert not list(SD.glob('player_death_*.bmp')). The user SD copy reintroduced 31 retired player_death_*.bmp; each confirmed absent both current main 54b9a05d6e71df8826cf6f5669539c637aa2fb37 and prior audio head 3e1a47ce126f04110aaf5b11659b1e4c83eefe10. Remove only those retired BMP paths, leave all active RGB565, WAV, save/config and PAK/ZIP files as committed. No CI check weakened. Re-run pending.

## P6d recovery
Capture platformio-device-monitor-261204-161354.log contains zero PDM-GAME lines, legacy OPL paths for menu/intro/Entrance/INTER/Junction, timer-DAC2 SFX-only, no SHA; therefore NOT a P6c PDM validation. User reports stats visual fixed, capture DRAW PASS and ACK to Junction, no observed overwrite; no death event captured. SYS LOAD page1->2 and slot06 confirm are functional in this capture. Static source audit found death LOAD forwarding logical coordinates to legacy 5-row selector instead of shared physical API; use exact physical coordinates on ESP32 (fallback inside shared selector), retain host classic route, report SLOT-TOUCH. No asset/save format change. Add boot SHA+dirty marker and env, plus explicit profile marker on this branch to prevent cross-branch ambiguity. CI run47361708748 failed frozen SDL-F27 action engine Git identity after P6c; strict inverse of three exact guarded blocks, and exact death selector inverse, original historical hashes unchanged. Static route regression witness added. No local firmware build or hardware validation, no merge. P6c audio gain/heap fixes retained unchanged.

## P6d — actual CYD capture, partial acceptance / latency FAIL (4 December 2026)
Capture platformio-device-monitor-261204-171549.log, embedded SHA 326434a58e470126c86b852cd5618bd6804f8274, env esp-cyd-inverted, PCM16=PDM. Menu M_DM2TTL 10609ms overflow1 gap387ms; intro M_IN_CIT 87680ms overflow0 gap232ms, 1054/1749 frames (695 skipped), heap77248->53740->77248; fresh Entrance M_STALKS 52783ms overflow15 gap471ms SFX7 rejected0; restored Entrance 23576ms overflow5 gap399ms; INTER 4787ms overflow6 gap414ms; Junction M_DEAD 41060ms overflow9 gap472ms SFX3 rejected0. All six FINAL records zero DMA errors and short writes, total36 overflow counter increments (not a calibrated acoustic dropout count). Fresh Entrance overflow3 at 40s then15 at 50s, during HUB LOAD page changes. LOADUI four full DRAW PASS (584840/562858/563617/585573us, 162..190 reads each, 30/30 bands, scratch5760 freed, minimum observed transient heap36488), not equivalent to measured touch-to-photon. First open audioPumps30 audioBlocks0; do not infer zero audio work from legacy ring block counter. PDM readUs/prepareUs/writeUs fresh Entrance 2803841/646097/44591, max single pump22701us; no controlled SOUND OFF comparison yet. User reports menu lag, dense monster level not tested. No death menu event, no hardware confirmation of P6d death route fix.
Fresh Entrance count16 heap68128->63752->46648; after LOAD slot06 count16 refused heap45860 then count14 accepted heap47892; INTER count16 refused heap45836 then count14 accepted47868, unchanged post-driver floor46080. Slot06 restore V11 valid, exact native session READY. Endmission DRAW PASS 29/29 assets, 30/30 bands, 153600B, total271366us, ACK and Junction READY. Stats time41:47 enemies30/30 secrets6/6 XP+213, items unavailable. User previously accepted visual fix; no claim of all-map stat parity. Junction track effective volume75%; title100%, intro gain300% (peak31088, 8005 limited samples), Entrance gain200% peak24316. Map3 (Sector 2) reached via LOAD with route=none and SFX-only timer-DAC2, NOT a dense PDM workload. No panic in capture. shapeData/mediaTexels remain NULL.
Main verified 54b9a05d6e71df8826cf6f5669539c637aa2fb37, already merge-base/ancestor of tested branch (0 main commits to replay); no artificial rebase/merge. CI 47363648583 failed Root-J2 frozen main.cpp blob after new boot provenance; exact inverse added to shared audio_r1_main_parity.py, verified removing block recovers current main.cpp byte-for-byte, historical hashes unchanged. No production changes in follow-up; no local build or CI PASS claimed.
Next P7: controlled identical menu A/B SOUND ON/OFF (touch dispatch, draw SD/read/compose/LCD and PDM service time, heap), isolate 0.56s selector latency and source-world modal handoffs; no speculative renderer changes. Then design production-safe core0 ownership using P5 material proof: single worker owns music file/I2S/mixer, bounded by-value intents, immutable verified flash SFX range access, SD arbitration across ALL producers, stop/join before transitions, real resident heap/stack guards; start with bounded runner test then real game. Preserve P6c admission and stats guard, P6d death selector, PCM masters, save format. Inventory track routes against original before extending music (map3 unconfigured); avoid claiming complete soundtrack. No main merge.



---

<a id="record-6c78bf811783ff51"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P6_PENDING_CYD.md:1`

# AUDIO-PDM P6 — immutable flash SFX transport and mailbox (pending CI/CYD)
Parent 2fa5b9fa88db2f1e5175c6a2826abf120bb1e7eb includes user-normalized WAV commit; main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, draft #508. P5a material pass recorded in previous milestone, CI 47325888592 success. No main merge.

Runner-only extension of AUDIO PDM CORE0. Before worker launch main prepares verified raw flash slot for map1 and opens one logical PAK lease (no resident cache allocation). It resolves real 5063.wav and 5045.wav with bounded PCM parser (mono 8k PCM16, max 32000 frames), hashes complete source PCM from normal PAK reads and exports only immutable partition pointer/offset/length. Export validates name, exact range, active verified lease and partition bounds. Worker never calls EspAssetPack, global intent or SD for SFX. Main keeps lease until worker has parked and been deleted; no stage/deactivation during worker life. Runner-only API, not a general production lifetime contract.

Two by-value commands through depth-2 FreeRTOS queue at main burst 1 and 12; one worker voice, 512B persistent scratch, nearest-neighbor 8k->22050, existing PDM gain and saturation, independent full PCM FNV equality for each cue, two completions, nonzero changed samples. Main reads same flash PAK header via logical API each burst (stable hash) and raw SD PAK header via existing mutex. 450ms busy bursts, 10x480 mono DMA, 4096B stack, 12s interval, unchanged memory floors and cleanup. New worker musicPeak reports post-fade unity peak, not full-track loudness. No production audio, game, assets or SD gate changes. No local build performed; CI must validate. No actual gameplay, overlapping voices, saves or transition concurrency proven. Full regression count unchanged. Run AUDIO PDM CORE0 twice on updated SD and require PDM-WORKER-SFX PASS (2/2 matched), PDM-WORKER-STREAM PASS, zero overflows/errors/short writes, cleanup and stable repeat. Listen for normalized level and both cues. If fails, preserve fail-closed and diagnose exact log.

## P6 first CYD run — transport/mix PASS, repeat and listening pending
Capture `platformio-device-monitor-261204-151257.log`, exact runner SHA `417982fb6f2616311836913e662d929f00ff1374`, inverted profile; PR CI 47350399289 SUCCESS. One CORE0 run PASS, unsafe=0, 264000 frames, 561 TX events, 12209ms, 0 overflow/DMA errors/short writes. 2 sent/started/completed/matched real cues, 25564 changed samples, 0 clipped, 37 worker flash reads, 27 main flash reads, 27 raw SD reads and 450001us core1 bursts. Main flash FNV 2b309fe7, raw SD FNV 5fc17866. Max gap 21825us, stack HWM 1760B; heap 109952->105232->100856->89832, cleanup 109480 (-472B, within unchanged guard), largest 73716, min heap89388. PAK reuse HIT no writes. First-run P6 functionality verified; repeat cleanup still pending. Music peak 2264 at unity after fade; source 6455296 frames and FNV 3242d2db exactly match P5a pre-normalization excerpt. User reports still very quiet. This does not distinguish stale SD copy from unchanged excerpt of a replaced master; compare repo/SD hashes and excerpt levels. User wants normal gameplay listening comparison; production path remains P4 cooperative PDM for intro/Entrance/Sector1, not CORE0, and runner-only changes do not activate worker in game. Normal build esp32-cyd, alternate panel esp-cyd-inverted. No firmware or asset changes for this record; no merge.

## P6 repeat closed — P7b hardware evidence
2026-12-05 capture platformio-device-monitor-261205-110821.log SHA 59819ececed50b38a02a1de3d8f795786b40b697, esp32-cyd-test-runner-inverted: 2/2 consecutive isolated CORE0 selections PASS. Each264000 frames, 561 TX events, 2/2 exact SFX, 0 overflow/DMA errors/shortWrites, 26 main bursts450001us; max gap22584/21791us, HWM1728/1696. First cleanup -472B then exact109016. Source excerpt FNV4b5c6fd3 peak12158 (previous3242d2db peak2264), confirms different normalized excerpt on SD. See P7b milestone for exact memory and separate Entrance admission failure. Hardware transport repeat gate PASS; not proof of production or resident worker. No claim of separate subjective listening in this capture.



---

<a id="record-962350bbe0f14909"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7A_PENDING_CYD.md:1`

# AUDIO-PDM P7a — menu A/B before production worker (pending CI/CYD)

Parent 0ca4c4cf7b3a356f4984742f31322e64b9a05db0, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, draft #508. Main is ancestor (0 behind). Recovery: P5/P6/P6b/P6c read; P6d actual log verdict in P6c. P6a worker first test passed, production still cooperative. Previous CI 47375433738 failed release compile-database parity solely on DOOMRPG_FIRMWARE_ENV: accept exact normal/inverted labels only, keep SHA and every other engine flag compared, forbid metadata macro use outside boot owner; negative self-tests added. No historical hash or threshold deliberately changed.

## Scope
Observation only: LOAD/SAVE graphics draw measures separate elapsed phases SD open/seek/read/close, CRC, overlay copy/paint, LCD, both existing audio calls and max per-band audio, residual. Keep the existing CRC/length checks, every read, audio pump and display operation in order. Existing LOADUI line retained; totalUs excludes Serial output as before. LOADUI-META reports slot header preview/report construction and present call wall time; presentUs includes draw logging and wrapper, not additive with draw total. No touch-to-photon or full touch dispatch measurement yet; use existing PAGE/SELECT logs for route ordering. No extra persistent buffer/task, no asset/save format/track/gain/admission changes. Timings are wall clock including scheduler effects, not isolated CPU cycles; timing and Serial instrumentation may perturb results. Test runner production audio is not enabled; do not treat runner P5/P6 as production A/B. Sound flag is sampled at draw start, not a proof of PDM admission; verify PDM-GAME PLAY and SOUND_OFF evidence.

## Reproducible CYD A/B
Use esp-cyd-inverted, same exact firmware, card, saves and panel. Read-only navigation, never confirm second slot tap or write save. Cold boot each A/B session; use existing SOUND option, wait for real admission/stop. Prefer same Entrance slot06 for each session (or same MAIN LOAD title session while title remains active), enter SYS LOAD, navigate pages 1->2->3->4->3->2->1 three times, back, return to menu for FINAL. Repeat SOUND OFF then ON (ABBA if possible), same route and same populated slots. Capture full Serial including FIRMWARE, LOADUI-META, LOADUI-PERF, PDM-GAME PLAY/FINAL. Compare matching owner/mode/page/slot/armed/bright/bands/read counts; separate PULSE from DRAW, use median and range, compare SD/CRC/LCD/audio/metadata independently. Require PASS, 30/30 full bands, no fallback, correct page/back, unchanged save content, NULL invariants, no panic. Audio overflow is observed, not waived. Repeat existing AUDIO PDM CORE0 runner selection independently to complete P6 repeat if needed; use same normalized SD files.

## Worker boundary
P5 real Core0 10x480 DMA/4096 B stack plus queue/lock in P6, 27 artificial 450 ms Core1 bursts, no overflow in tested runs. P6 immutable flash range and by-value cue proof; not proof of complete engine concurrency. P7b must inventory SD callers including raw PAK, assets, fonts, UI, config, saves, music and flash staging; design lock around bounded file operations rather than all drawing or gameplay. Worker owns PCM reader/decoder/mixer/I2S; main resolves immutable SFX descriptors, bounded mailbox with explicit overflow policy and lease generation, stop/join before releasing map/flash lease or SD shutdown; retain P6c memory floor. Do not start production worker until real resident admission and cleanup tests pass. No main merge. No local firmware build or hardware result claimed.

## P7a CYD — menu cost isolated, audio transport still FAIL (2026-12-05)
Capture platformio-device-monitor-261205-095558.log; boot SHA bf820e9fc29de1585d50c3f66522c83930cfcd2a, esp-cyd-inverted; one boot, ON then OFF (not cold/randomized). Same Entrance slot06, two exact checkpoint restores, both 30 monsters dead (alive=0), two clean SYS exits no save writes. 53/53 full art draws PASS, zero fallback; MAIN 3 ON/3 OFF, SYS_LOAD 28 ON/19 OFF, no pulse. All 30/30 bands, 102..190 reads, scratch5760B. SYS_LOAD medians ms ON/OFF by page (n ON/OFF): p1 582.601/527.882 (5/4), p2 561.591/509.199 (9/6), p3 563.335/509.338 (9/6), p4 517.619/469.82 (5/3). Overall SYS medians SD421.740/418.010, CRC46.078/46.062, LCD36.406/35.751, compose9.861/8.019, audio47.072/0.343, draw562.753/509.301 (page composition differs, prefer per-page comparisons). Aggregate SD share ON74.56% OFF82.16%, audio9.02%/0.07%; metadata range 12.327..97.349ms outside draw, not full touch-to-photon. No inference of CPU utilization from elapsed phase durations. UI work delegated to #511, separate main-based branch; no new UI optimization in audio PR.
PDM FINAL title17.762s overflow2, Entrance44.662s overflow31/shortWrites3/gapsOverReserve15/maxGap473ms, title6.050s overflow2 on SOUND_OFF. All three FINAL zero DMA errors; exact track cleanup at SOUND_OFF, next Entrance PRESTART skipped. Entrance count16 refused heap45828 then count14 accepted heap47864, unchanged 46080 guard. At count14 existing gap threshold is floor(13*480*1000/22050)=282ms, observed473ms exceeds it. Draw audio max54.796ms measured outer wrapper vs PDM maxPump22.994ms; not the same counter (includes caller/other overhead). No dense battle, SFX=0 for Entrance; do not infer combat performance from this. No death/INTER transition in capture.
CI 47496969733 (and push47496963825) failed host extracted selector fixture: micros not declared. Add deterministic monotonic stub alongside millis, no existing assertion weakened. Test/docs only follow-up, production source unchanged. No local firmware build or new CYD result claimed.
Next gate: real live-monster combat with SOUND ON then OFF from the same existing live checkpoint or repeatable fresh Sector1 (map2 /level01.bsp, track M_E1M3), same route/weapon, no save changes; Entrance slot06 is unsuitable (all dead). Capture full Serial with PDM PLAY/STREAM/FINAL, actual MONSTERTURN/attack visuals, LCDREG6, ALIVE, verify no panic and NULL invariants. Include multiple visible monsters, door, projectile, movement, repeated attacks; compare ordered workloads and real overflow/short-write/SD/pump gaps, not just perceived speed. Repeat existing AUDIO PDM CORE0 runner for P6 repeat separately. Continue ownership design and resident-worker admission after this; do not switch UI or gameplay to Core0. No merge.



---

<a id="record-2e61c9605614723f"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7B_PENDING_CYD.md:1`

# AUDIO-PDM P7b — real resident worker admission (pending CI/CYD)

Parent 2aa4b4f797f3a20780a1267ed53e441de6d29d88, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, draft #508. Previous push CI 47502160041 and PR CI 47502167746 SUCCESS.

## Actual gameplay baseline (2026-12-05)
Capture platformio-device-monitor-261205-104551.log, exact embedded parent SHA, esp-cyd-inverted. User reports good sound and gameplay already, residual HUB open latency, no SOUND OFF repeat. Five Sector1 PDM sessions, count16 throughout, durations 62.454/26.240/6.806/36.700/99.467 s; final overflow 1/14/15/14/6, shortWrites 0/0/0/1/0, SFX 33/2/0/4/48, no DMA error or rejected SFX. 87 starts and 87 ends, no queue overflow, 73 ordered COMPLETE sequences, maximum logged activeCount 31 (not simultaneous visible/live count). First session 40.123 s/29 SFX zero overflow before death LOAD, 50.115 s still zero; last 90.562 s/48 SFX zero overflow maxGap291ms, after HUB final 6 maxGap446ms. One title overflow before one-shot end; final title restarted not observed to completion. No panic. All 20 LOADUI DRAW and 27 PULSE PASS. No audio comparison for combat. PDM counter overflows not acoustic dropout count.
HUB inventory opening includes HUD repaint 71–72 reads, font 27 reads/21718B, 5 further PAK reads/272B, real full present, ownership exact. At third and final session menu timing evidence correlates with overflow; no touch-to-photon timing or proof of particular call causing gaps. Report to PERF-UI #511, no UI changes here. MAIN LOAD after title ended (sound flag ON but no PDM active) 509–528ms, audio only ~0.4ms; PULSE ~118ms mostly SD. Prior UI A/B conclusion upheld.

## P7b scope
New runner-only PDM RESIDENT suite, distinct from historical AUDIO PDM CORE0. Use actual CydTestLive fresh Entrance (map1, existing proven header spawn, no user save), real immutable arena, actual graphics/HUD/cache owners. Wait until live active, then freeze world service; no taps, transitions, gameplay or rendering serviced while worker active. Open verified logical flash lease, validate immutable cue ranges before task launch. Same P6 music M_STALKS.wav, 2 by-value cues, raw SD and logical flash reads on Core1 under existing isolated SD lock, 450ms synthetic bursts, Core0 10x480 DMA, 4096B stack. Measure actual resident heap (not simulated allocation); keep 61440/24576 pre-admission and 46080/16384 post-admission floors, 512B cleanup tolerance, no weakening. Stop/join/delete, release logical lease, verify resident arena/player fingerprint, then release actual CydTestLive lease. No new production allocations, no production worker. Existing P6 case remains selectable. Report parser requires both transport and real resident readiness/handback witnesses, with negative fixtures. FULL REGRESSION grows by one case.
This is NOT the whole SD arbitration design, real concurrent gameplay or overlapping SFX proof. All main SD operations during worker lifetime are the isolated locked runner reads; no general engine call can run in parallel yet. If heap admission fails, report exact measurements; do not lower floors. Next: inventory real SD access call sites, shared bounded arbitration and stop/join boundaries; only then run service during worker. No main merge, no local firmware build or CYD validation claimed.

## Test
Build/upload esp32-cyd-test-runner-inverted. Select AUDIO PDM CORE0 twice (P6 repeat) and PDM RESIDENT twice. Need exact embedded SHA, PDM-RESIDENT-READY PASS, PDM-WORKER-BEGIN/SFX/STREAM PASS, zero overflow/errors/shortWrites, PDM-WORKER-CLEAN idle=1, PDM-RESIDENT-CLEAN workerIdle=1 worldIdle=1 immutable=1, RUN PASS unsafe=0. Check heap/task/SD/driver deltas and root restoration; retain both full logs. If any FAIL, stop campaign and send Serial. Normal gameplay remains P7a cooperative.

## P7b CYD 2026-12-05 — isolated repeat PASS, resident Entrance admission FAIL
Capture platformio-device-monitor-261205-110821.log, tested SHA 59819ececed50b38a02a1de3d8f795786b40b697, esp32-cyd-test-runner-inverted. 4 selections, 2 PASS / 2 FAIL, no reset/panic, unsafe=0 all. CORE0 twice 264000 frames, 561 TX / 538560B, 12209/12210ms, 0 overflow/errors/shortWrites, 2/2 SFX matched each, mixed25564, clipped0, worker flashReads37, main flash/raw SD reads26, 26 busy bursts450001us, max gaps22584/21791us, stack1728/1696. Heap109488->104768->100392->89368->109016 and109016->104296->99920->88916->109016; worker+lock+queue4720, SD4376, driver11024/11004; cold retained472 then exact. Source6455296 frames, FNV4b5c6fd3, musicPeak12158 vs old P6 3242d2db/2264; both exact across repeat, new normalized excerpt. Main flash FNV2b309fe7 and SD5fc17866 exact.
Entrance resident real arena c3882516, cache18088B, lazy pre/post61436, then actual pre-worker60620/60876 (largest40948), below unchanged61440 floor by820/564. No READY/BEGIN, no task/driver install. Root109016 restored exactly both, workerIdle=1 worldIdle=1, immutable=0 because baseline was not yet taken (not evidence of changed arena/player). Projected count10 worker cost20100..20120 would leave40500..40776, below46080 by5304..5580; no actual post-driver measurement. Production and runner have different RAM footprints. Do not lower guard or claim Entrance passed. CI push47507103006 and PR47507110877 FAIL in report host fixture (global mode replacement also changed historical baseline registry lines); fix in P7c.


---

<a id="record-37f1ec9e92a27300"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7C_PENDING_CYD.md:1`

# AUDIO-PDM P7c — Junction resident admission, no guard relaxation (pending CI/CYD)

Parent 59819ececed50b38a02a1de3d8f795786b40b697, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, draft #508. P6 isolated repeat PASS, P7b Entrance admission FAIL before worker. Full physical evidence in P6/P7b records. CI failure in new Python fixture corrected: preserve the first three lines (BOOT and two mandatory historical registry records), alter only the new selected suite. No existing parser criteria relaxed.

## Scope
Choose Junction map9 (existing real header spawn tile943 angle64, arena8867B/FNVbc432a0f) as the next resident admission witness, 5228B smaller immutable arena than Entrance. Do not claim this fixes Entrance or proves every map. Same resident cache size, no owner removed, no simulated memory, no production changes. Retain the same 10x480 DMA, 4096B worker stack, same M_STALKS.wav test excerpt and SFX and 26-ish synthetic busy bursts, same SD arbitration in isolated test. Actual heap needed approximately66200B given previous worker allocations; actual Junction budget is not known until tested. Unchanged pre61440/24576 and post46080/16384 guards. 
Capture player/arena baseline before preheap refusal so an admission rejection can still demonstrate exact immutability. Explicit REFUSED reason and heap/largest telemetry. Check baseline on every teardown where captured, even after failure. The runner must release worker/lease before resident session; partial pre-active setup must not mark an absent worker as unsafe merely because the resident lease is still being unwound. Report parser requires exact Junction identity, largest8/DMA and baseline on successful cleanup; adversarial negative tests updated. No gameplay coordinator service during worker lifetime. No real SD shared engine arbitration or production audio migration yet.
 
## Test
Same PDM RESIDENT menu entry, now Junction. Run twice on same boot with esp32-cyd-test-runner-inverted. No need to repeat P6 isolated selection again for this milestone. Exact SHA, READY map9, BEGIN/SFX/STREAM PASS, zero transport errors, CLEAN workerIdle=1 worldIdle=1 baseline=1 immutable=1 and RUN PASS unsafe=0. If admission refuses, send exact log; do not lower floors. Note no local firmware build or hardware result claimed. Next gate: actual SD caller inventory/worker lifetime plus reduction of audio overhead for heavy maps, before concurrent live gameplay. Never merge main without explicit authorization.

## P7c physical PASS — 2026-12-05
Capture platformio-device-monitor-261205-115007.log, exact tested SHA c075fcd2a40c41527cc7cfb6f71fb16564434531, esp32-cyd-test-runner-inverted. Push CI47508533576 and PR CI47508539477 SUCCESS. Three selections 3/3 PASS unsafe=0. Standalone PDM4x256 264704 frames, 1039 TX/1063936B, 12077ms, zero overflow/DMA errors, FNVb342544a, peak12158, heap109488->105100->100048->109452. Junction resident twice, map9 arena bc432a0f player e745fce9 epoch4/6, logical lease and cache18088B intact. 264000 frames each, 561TX/538560B, 12209ms, zero overflow/errors/shortWrites, 2/2 SFX matched each, mixed25564 clipped0, flashReads37 mainFlashReads26, sourceFNV4b5c6fd3 mainFNV5fc17866 mainFlashFNV2b309fe7. 26 raw SD reads and busy bursts450001/450000us, max gap21796/21793us, worker HWM1752/1720, main HWM2684, max SD lock18091/18154us. Heap70640->65920->61100->50076->70168 and70172->65452->61076->50076->70172. Worker+lock+queue4720B both, SD4820/4376B, driver11024/11000B. Sampled minimum49840 both, largest47092, margin3760 over46080 floor. Root109452->108980 (-472B known first worker lifecycle), then108980->108980 exact. workerIdle/worldIdle/baseline/immutable=1 both. No user save touched, no unexpected reboot. Production unchanged, no actual gameplay service (Junction has zero monsters), no general SD arbitration. Entrance P7b remains refused. Next P7d compare 4x480 vs validated 10x480 on same Junction fixture before considering heavier maps.



---

<a id="record-b398c3b29efb577b"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7D_PENDING_CYD.md:1`

# AUDIO-PDM P7d — compact DMA resident comparison (pending CI/CYD)
Parent c075fcd2a40c41527cc7cfb6f71fb16564434531, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, PR #508 draft. P7c 3/3 PASS, two real Junction resident lifetimes documented in P7C milestone, CI green. Existing 10x480 worker consumes 20.1–20.6KB, driver ~11KB. Entrance P7b preheap60620/60876 refused against61440 and projected postheap below46080. Need approximately 5.3–5.6KB reduction for post guard alone, plus a separate solution for pre guard in Entrance.
## Experiment
Runner-only PDM RESIDENT now two cases: id1 unchanged 10x480 Junction baseline; id2 4x480 Junction compact. Both use same fresh real map9, intact cache, PCM16 mono22050 M_STALKS.wav, 264000 frames, same 2 immutable SFX, same Core0 stack4096, 450ms main busy bursts, same queue and SD mutex, identical volume/mix and block size. Only driver buffer count, prime/drain count and count-derived strict max service gap differ. 10x480 limit195918us, 4x480 limit65306us. Target save approx5760B DMA payload plus descriptor overhead, not a measured result; 65ms reserve is acceptable only if no actual transport errors in probe. Preserve pre61440/24576, post46080/16384 and stack512, cleanup tolerance512. No production changes, no cache reduction, no general SD ownership, no actual world service; no claim that Entrance fits. Report parser requires exact count per id and both cases, compact gap bound, same transport/ownership witnesses. Historical isolated CORE0 suite stays unchanged.
## Test
esp32-cyd-test-runner-inverted: select PDM RESIDENT twice on same boot. Each selection runs two cases automatically, baseline then compact. Need 4/4 PASS, zero overflow/errors/shortWrites, compare heapBefore/Task/Open/Driver deltas (do not compare absolute heap alone), maxGap, min heap, stack, exact SFX and root cleanup. If compact fails, retain baseline, inspect logs. No local firmware build or hardware result claimed. Next: audit SD access/ownership across engine (file open/read/seek/close/config/save/UI/font/PAK/runner), design one shared bounded lock and prove stop/join before staging/transition; reduce further only as justified. No main merge.

## P7d physical PASS — 2026-12-05
Capture platformio-device-monitor-261205-120913.log, exact firmware f8bc103323a457b9097ad0e631dc488726905a8c, esp32-cyd-test-runner-inverted. Push CI47512002441 and PR CI47512008443 SUCCESS. Two selections on one boot, 4/4 PASS, zero fail/skip/unsafe. Junction map9 arena bc432a0f, player e745fce9, epochs4/6/8/10, cache owner18088B payload15360B retained, world service paused, zero monsters, no checkpoint.

| Run/case | DMA | heapBefore | heapTask | heapOpen | heapDriver | Task delta | Open delta | Driver delta | Total delta | maxGapUs | stackHwm |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1/1 | 10x480 | 70668 | 65948 | 61128 | 50084 | 4720 | 4820 | 11044 | 20584 | 23759 | 1712 |
| 1/2 | 4x480 | 70164 | 65444 | 61068 | 56180 | 4720 | 4376 | 4888 | 13984 | 22966 | 1712 |
| 2/1 | 10x480 | 70164 | 65444 | 61068 | 50072 | 4720 | 4376 | 10996 | 20092 | 21800 | 1680 |
| 2/2 | 4x480 | 70164 | 65444 | 61068 | 56180 | 4720 | 4376 | 4888 | 13984 | 21798 | 1728 |

Paired warm driver saving6108B (cold comparison6156B), vs theoretical5760B payload; warm total audio cost20092->13984B (-30.4%). Cold open overhead444B separate. Compact worst gap22966us vs strict65306us (42340us remaining); baseline23759us vs195918us. All four 264000 frames, 2/2 SFX matched each, mixed25564 clipped0, flashReads37 mainFlashReads26, peak12158, sourceFNV4b5c6fd3 mainFNV5fc17866 mainFlashFNV2b309fe7, 26 synthetic bursts450001us, zero overflow/DMA errors/short writes. Baseline 561 TX/538560B elapsed12209ms; compact 555 TX/532800B elapsed12078/12079ms (different silence drain, not faster music). Max SD lock wait18163/18143/18023/17701us, max read5435/5433/5424/5440us. Run-wide sampled min49848/49836, largest47092, main stack2668; not isolated compact or continuous minimum. Root109480->109008 (-472B first lifecycle) then exact three times, worker heap70668->70196 then70164 exact three times. workerIdle/worldIdle/baseline/immutable=1 all, no panic, legacy shapeData/mediaTexels NULL. No production transport change or acoustic proof beyond user feedback; no actual concurrent gameplay.

P7b Entrance preheap60620/60876 still below61440 by820/564. Warm compact projected postheap46636/46892, margins556/812 only, cold open may consume444B more; projections not hardware evidence. Do not waive pre/post floors or remove caches. Next gate: reclaim inactive runner-only workspace and reduce duplicate worker scratch footprint, then compact Entrance admission with unchanged guards. General SD arbitration and live gameplay still blocked. Main moved to 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e (loading UI); branch 22 ahead/1 behind before this evidence, no implicit sync or merge.



---

<a id="record-5ada042f5fbc811a"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7E_PENDING_CYD.md:1`

# AUDIO-PDM P7e — compact Entrance admission with unchanged guards (pending CI/CYD)

Parent 28df8fb1304567e21d1281662dc64f82301bec41 (P7d evidence only); tested P7d f8bc103323a457b9097ad0e631dc488726905a8c, main verified 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, draft #508. No implicit sync: main added loading UI and is one commit ahead of branch ancestry. P7d 4/4 PASS with 6108B warm measured driver saving; see P7D record.

## Candidate
The P7b pre-admission shortfall is 820/564B. Do not change any threshold. Reclaim inactive diagnostic BSS: standalone AUDIO PDM context (includes 1024B PCM block) now allocated only during its own serial case, released after safe teardown, never while resident worker runs. Its original PDM before/after counters are measured inside workspace ownership; the global runner additionally measures before allocation and after deletion. Allocation failure fails closed; unsafe I2S/pin handback retains context and parks runner. No production code change. Also move the 512B worker-only SFX scratch from global Context into the already allocated 4096B worker stack, explicitly passed to mixer; block size, hash, gain, cue range, PCM format, mailbox and SD mutex unchanged. Lowest P7d worker HWM1680B; projected ~1168B after scratch move, not measured, guard512B unchanged. Expected inactive static reduction >1536B, actual linker/heap gain to measure. This is diagnostic overhead reclamation plus scratch placement, not proof of production admission or identical absolute heap. No renderer cache owner removed.

PDM RESIDENT now three cases: 1 Junction DMA10x480 reference, 2 Junction DMA4x480, 3 Entrance map1 DMA4x480. Exact same paused world service and synthetic main workload, 264000 frames, two SFX, same track. Preserve pre61440/24576 post46080/16384, stack512, cleanup512, gap (count-1)*480/rate. Report parser requires Entrance c3882516 only for id3, compact DMA for id2/3, and ordered cleanup; historic P7d two-case reports remain parseable. Detailed failure line includes allocation deltas. No general engine concurrency, no actual gameplay input, no flash writes, no user save. If pre/post refuses, preserve refusal and immutable cleanup; no guard waiver.

## Test
Build esp32-cyd-test-runner-inverted. On one boot select AUDIO PDM once (lazy standalone workspace lifecycle and cleanup), then PDM RESIDENT twice (3 cases each). Need 1+3+3 PASS, exact embedded SHA, PDM-WORKSPACE log, standalone PDM-CLEAN and global CLEAN, Junction and Entrance identities, exact player/arena, zero errors/overflow/shortWrites, stack>=512, compact gap<65306us, 2/2 SFX per worker, exact cleanup within512B and unsafe=0. Compare cold/warm root and per-stage deltas with P7d; run-wide heap minima are sampled, not per-case continuous minima. Stop on failure and send complete Serial. No local build/hardware claim. Next: if Entrance passes, audit all SD access paths and lifecycle, common bounded arbitration, then actual service with worker on Junction and progressively monsters. Do not switch production or touch PERF-UI.

## P7e physical PASS — 2026-12-05
Capture platformio-device-monitor-261205-122349.log, exact SHA 270780a522b9a61f29d1332c46e3a0202952fd71, esp32-cyd-test-runner-inverted. One boot, AUDIO PDM 1/1 and PDM RESIDENT twice 3/3 each, total7/7 PASS, no fail/skip/unsafe. Boot heap8 193368->195032 (+1664B vs P7d), root109480->111144 (+1664B). Standalone workspace1152B, heap111144->109976 (1168B allocation), open105588 driver100536, cleanup109940 then global111108 (-36B). 264704 frames, no overflow/DMA errors, FNVb342544a. First worker cold retention472B, global root111108->110636 then exact five resident handbacks.

| Run/id | map/DMA | before | task | open | driver | maxGapUs | stackHwm |
|---|---|---:|---:|---:|---:|---:|---:|
|2/1|9/10|72296|67576|62756|51732|21809|1216|
|2/2|9/4|71828|67108|62732|57844|23494|1136|
|2/3|1/4|62244|57524|53148|48236|21805|1200|
|3/1|9/10|71828|67108|62732|51732|23587|1200|
|3/2|9/4|71828|67108|62732|57844|23757|1200|
|3/3|1/4|62244|57524|53148|48236|21806|1200|

Junction warm delta task4720/open4376/driver10996 vs4884, compact saves6112B; Entrance task4720/open4376/driver4912, total14008B. Entrance pre guard margin804B, post2156B, sampled run min48000 (1920B margin), largest40948, main HWM2476, worker1200 (688B above floor). Both real Entrance map1 arena c3882516, player e745fce9, 30 resident enemies, cache18088B owner/15360B payload, no gameplay service. Junction map9 bc432a0f. All six 264000 frames, matched 2/2 SFX, mixed25564 clipped0, peak12158, 26 synthetic bursts450001us, zero errors/overflow/shortWrites, FNV4b5c6fd3/5fc17866/2b309fe7, exact owner/immutable checks, no save. Warm compact peak gap23757 vs65306us. User reports music still too quiet vs SFX; next increase music gain independently, preserve SFX and monitor mix clipping. CI push47514027308 and PR47514033450 FAIL at shared runner report host: final lifecycle check still hardcodes registry count2, P7e count3 rejected; no hardware failure. Fix exact registry version support in next code/test commit. Main remains0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e; no main merge.



---

<a id="record-9e79e390d5ca02be"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7F_PENDING_CYD.md:1`

# AUDIO-PDM P7f — music boost + first real shared SD owner (pending CI/CYD)
Parent 962e41656f1c44434d952564a316bc7815694a4e (P7e evidence only), tested P7e 270780a522b9a61f29d1332c46e3a0202952fd71, main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, draft #508. P7e physical7/7 PASS, +1664B, Entrance 62244->48236, min48000. CI failed on stale report registry count2; accept exactly historical2 or current3, preserve per-case transport/ownership gates.
## Gain
User hears music too quiet vs SFX. Production all PCM music tracks use existing max300% gain with monotonic soft knee (intro already300%, Entrance previously200%, other tracks100%). SFX table, format, user volume, ramp, DMA, assets unchanged. This is +3.52dB pre-knee relative to 200% and +9.54dB vs unity, not guaranteed acoustic loudness. Compact resident cases2/3 now300%, reference case1 and historical standalone/isolated worker stay100% for listening reference. Worker logs rawPeak/musicPeak/musicLimited and existing clipped mix count. Saturation is bounded, but mixed clipping may occur and must be inspected; not a promise of zero distortion. No asset rewrite.
## Shared SD gate: narrow first real engine owner
Replace probe-private mutex with one runner-activated gate (same mutex allocation, lifetime before worker launch to after verified stop/join). Worker owns File/I2S, existing raw SD probe and real font owner share gate; scoped font seek/read, open/size/close; no lock held during hash/render/flash/Serial. Timeout40ms, close fail-closed, no recursive lock, production gate no-op (no concurrent worker). Junction compact case2 only: prevalidate actual a.bmp header 54B through EspNativeFontSd, measure extra heap before pre-admission; repeat read+exact FNV during each synthetic burst, require one per burst. Case3 Entrance does not open extra font handle under worker. No live service or mutation yet; no new cache/saves. Require actual font on SD for case2. Do not start production worker.
## SD inventory (partial source audit, not a complete concurrency proof)
Verified source owners: esp_asset_pack.cpp physical pack/sourceProbe/sourceFile, index/read/seek/close and flash staging (must stop/join before physical source fallback, staging, deactivate; do not hold SD mutex while flash erase/write/hash/render); esp_native_font_sd.cpp optional font/wallpaper handles (first integrated); esp_native_config.cpp exists/open/read/write/flush/rename/remove (stop/join for atomic write sequence until audited); esp_native_gameplay_save.cpp versioned file reads, validation and atomic write/flush/rename paths (stop/join for writes and transition); esp_load_save_ui.cpp base/preview open/seek/read/close (per bounded band, never across composition/CRC/LCD; coordinate PERF-UI #511); esp_end_mission_flash.cpp art band open/read/close; esp_native_boot_legals_sd.cpp credits open/seek/read/close; esp_audio_entrance_music.cpp music open/seek/read/close; runner raw PAK and standalone PDM. Audit remaining callers including SD init/shutdown, loading, test storage/history, all File destructor lifetimes and fallback/error paths before real gameplay. Gate is not yet a general production SD abstraction. Next gate: move lifetime to a dedicated owner when additional callers are admitted; prove real gameplay service only after lease/transition and SD call graph is safe.
## Test
esp32-cyd-test-runner-inverted: PDM RESIDENT(3) twice, same boot. Case1 unity Junction; case2 boosted Junction plus actual font reads; case3 boosted Entrance. 6/6 PASS, no overflow/DMA errors/shortWrites, unchanged guards, exact root and worker cleanup, 2/2 SFX; report fontReads==mainFlashReads case2, fontFNV exact, rawPeak/musicPeak/musicLimited/clipped, audible balance. Then optional separate normal esp-cyd-inverted test with title/Entrance/Sector1 for actual production gain (still cooperative, do not mix the two evidence sets). No local firmware build or hardware result claimed. No merge.

## P7f physical PASS (single selection) — 2026-12-05
Capture platformio-device-monitor-261205-124646.log, exact SHA ca2aa892e4e0dec11f696a0ec64984d5b15acb24, esp32-cyd-test-runner-inverted. One boot, one PDM RESIDENT selection, 3/3 PASS unsafe=0 (second requested repeat not present). User accepts 300% audible balance. Map9 unity, map9 boosted with font, map1 boosted; all 264000 frames, matched2/2 SFX each, mixed25564, clipped0, overflow0/errors0/shortWrites0, FNV4b5c6fd3/5fc17866/2b309fe7, 26 synthetic bursts450001us. Font baseline source1 bytes54 FNV052ca731 heap71804->71804, 26 identical real font reads, no extra allocation. Raw peak12158, musicPeak12158/29427/29427, limiter0/124/124 samples (0.047% of each boosted excerpt), not full-track acoustic/clip evidence. Heap stages 72308->67588->62768->51724; 71804->67084->62708->57820; 62256->57536->53156->48256. Stack HWM1240/1224/1220, maxGap22983/21791/23354us, max SD lock17790/17175/17736us. Run sampled min48020, largest40948, main HWM2444. Root111120->110648 (-472 first worker), subsequent exact twice; workerIdle/worldIdle/baseline/immutable=1 all. Cache18088B retained, Entrance30 resident enemies, service paused, no save. No production gain test in this capture.
CI push47515139949 and PR47515145294 FAIL: shared runner host extracted font suspend fixture lacks EspSdAudioGate and cstdlib; report host P7e/P7f assertions passed. Correct fixture includes real inactive gate header and cstdlib, preserve 100 handback iterations. Next prove pinned verified flash lifetime independent of logical opens, before enabling actual gameplay; no main merge. Main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e.



---

<a id="record-0cfcdcc690528e6f"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7G_PENDING_CYD.md:1`

# AUDIO-PDM P7g — pin resident flash independently of logical PAK lease (pending CI/CYD)
Parent 9dcff7d57759fa44bb680815adc039af1b608485 (P7f docs-only), tested P7f ca2aa892e4e0dec11f696a0ec64984d5b15acb24, main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, draft #508. P7f single selection 3/3 physical PASS, accepted gain300%, no clipping, font26/26, no production session in capture. P7f CI report fixture passed; extracted font lazy-owner C++ fixture lacked new gate and cstdlib. Include actual inactive gate branch in extracted fixture (no RTOS on host), retain all assertions.
## Scope
Runner-only Core1-owned verified generation pin. Case2 Junction compact with font retains actual immutable partition generation across short logical default open/read/close windows; resolve descriptors while verified logical lease is open, acquire pin, close logical lease BEFORE starting worker. Worker continues to consume only raw immutable flash ranges by value, no pin state/PAK owner access. Main opens/reads/closes its logical lease once per synthetic burst, requires unchanged epoch, exact flash FNV and no open lease between bursts. Pin guards reject non-default/nested or nonresident open, physical SD source probe, prepare, stage, resident end and deactivation while held. Exercise six negative operations during Playing (deactivate void checked by preserved epoch/state), no actual stage/write. Join/delete worker before unpin and releasing resident owner. Pin is runner-only; not a general production lifetime system or a complete audit of all SD callers. No actual gameplay service yet. Case1/3 retain historical logical lease, DMA and gain; no production changes from P7f, no asset/cache/save changes.
## Test
esp32-cyd-test-runner-inverted, PDM RESIDENT(3) twice same boot. Case2 must print PDM-LEASE PASS epoch matching READY, cycles==mainReads, refusals=6 closed=1 valid=1. Both boosted cases keep 300% and existing transport/heap/stack/ownership gates. Need 6/6 PASS, no unexpected reboot, exact cleanup. Historical P7f report remains valid. Then test normal esp-cyd-inverted separately for actual gain and cooperative transport, title, Entrance and Sector1, menu navigation, transition/death, SOUND OFF/ON. Do not merge yet; production worker not enabled, complete SD call graph and narrow actual game action test remain pending. No local firmware build or hardware result claimed.

## Physical P7g PASS — 2026-12-05
Capture platformio-device-monitor-261205-233844.log, exact SHA 737e66a7cbdbb856c2c785ec50a9d0f60ba6429e, esp32-cyd-test-runner-inverted. One full selection 3/3 PASS unsafe=0 (second repeat absent). Junction compact epoch6, 26 open/read/close cycles, 6 refused destructive/foreign operations, closed=1 valid=1; font26/26 FNV052ca731; all 3 cases 264000 frames, matched2/2 SFX, clipped0, overflow0/errors0/shortWrites0, sourceFNV4b5c6fd3 mainFNV5fc17866 flashFNV2b309fe7. Heap stages 72292/67572/62752/51708, 71788/67068/62692/57804, 62240/57520/53140/48240. Stack HWM1176/1224/1220; gap23548/21792/23217us. Root111104->110632 first (-472), subsequent exact; all workerIdle/worldIdle/baseline/immutable=1. Run min48004 largest40948 stack2412. Cache owner18088 payload15360 retained. CI push47516717312 and PR47516722131 SUCCESS. User hears slight distortion at300%, asks250%; clipped0 does not exclude analog/limiter distortion. Next isolated gain adjustment, keep maximum supported gain300 for historical tests. No production concurrent worker or full SD audit yet. No merge.



---

<a id="record-136a07010f159150"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7H_PENDING_CYD.md:1`

# AUDIO-PDM P7h — listening adjustment to 250% (pending CI/CYD)
Parent f018a5e9479ffc1d407f21da3dcba247313548fa (P7g physical evidence only), tested P7g 737e66a7cbdbb856c2c785ec50a9d0f60ba6429e. Main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, draft #508. Physical P7g 3/3 single selection PASS, pin26 cycles/six refusals, exact cleanup after first known -472B, no digital mix clipping. User hears slight distortion at300 and requests250. Set shared production and compact resident music gain250; unity references, SFX gain table, volume/fade, soft knee, supported ceiling300, DMA and buffers unchanged. Host exhaustive monotonic test includes250; report accepts historical100/300 and new250 with unchanged boost/font/pin gates. Gain change -1.58 dB pre-knee. No guarantee of analog distortion removal. No asset rewrite. Keep this adjustment isolated before admitting real gameplay actions; full SD call graph remains incomplete. No merge or local firmware build claimed.
## Test
esp32-cyd-test-runner-inverted PDM RESIDENT(3) twice, verify correct SHA, gains100/250/250, pin26 cycles approximately (actual cycles must equal mainReads), six refusals, no transport errors, exact cleanup and audible balance. Compare raw/music peaks, limited count and mixed clipping. Then normal esp-cyd-inverted for title/Entrance/Sector1 listening and actual cooperative production behavior; real concurrent gameplay remains future milestone.

## Physical P7h PASS — 2026-12-05
Exact SHA a9b3d3efc75f1e961b1cee904328949d84828b88, capture platformio-device-monitor-261205-234539.log; one selection 3/3 PASS unsafe0. Gain100/250/250, boosted peak27978 raw12158 limited45 (formerly124 at300), clipped0, all 264000 frames, matched2 SFX per case, no overflow/DMA errors/short writes. Pinned Junction epoch6 cycles26 refusals6 closed1 valid1, font26 FNV052ca731; same source/main/flash fingerprints as P7g. Heap stages unchanged from P7g, min48004 largest40948 stack2572, worker HWM1224/1256/1236, gaps22728/21790/23528us; first cold -472 root then exact110632. No cache loss. User requests move on to performance, freeze gain. No second selection in this capture; no production gameplay or audio concurrency validation yet.



---

<a id="record-09e2c5af5a459dec"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7I_PENDING_CYD.md:1`

# AUDIO-PDM P7i — first actual concurrent rotations (pending CI/CYD)
Parent 704525bc96dc7610dea6649c468581b30ded4fd9 P7h docs-only; tested P7h a9b3d3efc75f1e961b1cee904328949d84828b88, main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, PR #508 draft. P7h physical3/3 PASS,250% frozen. Case2 only: pinned Junction, zero monsters, no physical input/audio service. Use existing CydTestLive_queueWorldTap and CydTestLive_service, exactly two rotations at main burst indices3 and14, 64->128->64. Active session service calls resident gameplay; actual serviceTurn commits cardinal dispatch, renders two intermediate frames (fallback permitted) then mandatory final frame. No idle service or other input admitted; no movement/menu/save/transition, no monster turn. Validate sequence, angle, unchanged position and byte-exact player snapshot, changed framebuffer FNV, immutable BSP, closed PAK/valid pin, audio backend idle, worker Playing before/after, post-action heap>=46080 largestDMA>=16384. Count action within existing 450ms synthetic burst; keep raw SD/flash/font hash probes, two SFX, same DMA4, 12s transport and cleanup gates. Report action duration and post-action heap; not yet a controlled throughput benchmark, no guarantee every intermediate frame presents. Case1/3 unchanged. No general production concurrent worker, remaining SD call graph still incomplete. No main sync in this isolated experiment; no local build claimed.
## CYD
esp32-cyd-test-runner-inverted PDM RESIDENT(3), twice if practical. Case2 READY workload=turn-pair then two PDM-LIVE-TURN PASS step1/2 angle128/64, PDM-LEASE PASS, stream PASS and clean. Observe actual VIEWANIM and frame timing, audio continuity; no altered assets. Next extend to real gameplay with monsters only after proof and bounded owner audit. Production cooperative unchanged.

## Physical P7i PASS — 2026-12-06
Exact SHA c0b8259d2908f387d1f801a1e699f48e6a4ff230, platformio-device-monitor-261206-000432.log, one boot two selections 6/6 PASS unsafe0. Four actual rotations, eight intermediate frames presented and four final cardinal frames; durations276134/221353 and276442/225958us, post-turn heap57804 every time. Player exact, position stable, immutable1, queue empty, closed logical PAK, pinned epochs6/12. Both pinned streams264000 frames, maxGap21790/21801us, maxRead8710/8840us, guard65306us; SFX2/2 each, no clipping/overflow/errors/short writes. 52 pin cycles,12 refusals,52 font reads, exact hashes. All six streams1584000 frames, matched12 SFX, same source/main/flash FNV, worker HWM min1160, max compact gap23102us. Run sampled heapMin48004 largest40948 stack1392 (main stack deeper under actual render). Root111104->110632 first cold -472, subsequent exact five handbacks; cache18088/15360 intact. CI push47579211765 PR47579218092 SUCCESS. No measured A/B speedup; no actual combat or production concurrency. Next extend same bounded rotations to Entrance with30 resident enemies, without pre-opening a new font lease or reducing memory gates. No merge.



---

<a id="record-a74c635aab212422"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7J_PENDING_CYD.md:1`

# AUDIO-PDM P7j — concurrent rotations in Entrance with resident monsters (pending CI/CYD)
Parent ff3ab4dec54cf14822a8976fa4d9f34e776b4e4d P7i evidence only, tested P7i c0b8259d2908f387d1f801a1e699f48e6a4ff230, main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, PR #508 draft. P7i two selections6/6 PASS, four rotations,12 presented images, no digital transport errors; CI both SUCCESS.
Extend the same bounded left/right pair to compact Entrance case3. Pin generation independent of optional synthetic font witness; keep case2 font probe, no new pre-open for Entrance. Font actual reads use the existing shared gate. Keep raw SD and flash hash probes, two SFX, same DMA4, guards and burst schedule. Core1 checks actual Entrance monster record hash and position fingerprint unchanged, expected count30; render-derived activation may grow but not exceed count, no turn advancement allowed. Junction retains zero-enemy fixture and checks activation0. No direct mutation, no movement, combat service, UI, physical input or transition. If actual gameplay busy, memory admission or ownership fails, fail closed. Report map, count, activation before/after, post-action heap, frame hash, action duration. No extra monster snapshot allocation. Historical parser accepts P7i and earlier; pinned Entrance requires two turn witnesses and monster invariants.
Entrance prior driver heap48240 vs post-action floor46080 (2160B margin); transient render scratch previously2996B and actual transient heap minimum is not guaranteed by sampled/post-action measurements. Do not lower existing guards or shrink cache. Main stack prior min1392 with Junction renderer; observe. No production concurrent worker or full SD callgraph audit. No main sync, local build or merge.
## Test
esp32-cyd-test-runner-inverted PDM RESIDENT(3) twice. Case1 unchanged; cases2/3 workload=turn-pair and two PDM-LIVE-TURN PASS lines each, map9 monsters0 / map1 monsters30 monsterStable1, six pin refusals each, all transport/cleanup gates. Capture actual VIEWANIM and frame timings; inspect any activation before admitting combat. Audio volume frozen250.

## Physical P7j PASS — 2026-12-06
Capture platformio-device-monitor-261206-002029.log exact SHA 5d1f37987171a568f2ae77d2a4d70884d57ea665. Two complete selections 6/6 PASS unsafe0, eight rotations, all16 intermediate and8 final frames presented. Junction turns276577/222070 and276135/222555us, heap57804; Entrance293053/254009 and293373/253788us, heap48240. 30 resident enemies unchanged records/positions, activation0->0 for all Entrance turns (no actual combat). Both maps pinned:104 lease cycles,24 refusals,52 synthetic font reads. All six streams264000 frames each,12/12 SFX, same source/main/flash FNV, no clipping/overflow/DMA errors/short writes. Max compact gap22822us (Junction22073), worker HWM min1172, run sampled heap48004 largest40948 main stack1088 (P7i1392). Cold root -472 then five exact root110632 handbacks; cache18088/15360 intact. CI push47581117276 PR47581124387 SUCCESS. Actual transient heap minimum not measured; no A/B speedup, production concurrency or combat proof. User requests main sync and next milestone. No merge to main.



---

<a id="record-23d7b8456351655e"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7K_PENDING_CYD.md:1`

# AUDIO-PDM P7k — actual event-free movement with resident PDM (pending CI/CYD)
Main synchronized e78fcb0bc292cf1982a798a1bb5e8dacfe21d759, incorporates main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e (loading UI) without rewriting tested commits. P7j 5d1f37987171a568f2ae77d2a4d70884d57ea665 physical 6/6 PASS, 8 rotations,24 presents, Entrance30 resident but activation0. P7j CI push47581117276 PR47581124387 both SUCCESS. 
Keep Junction reference and both P7j rotations; Entrance only adds two actual moves at burst6 and9, between rotations (angle128). Pure dispatch prepare selects deterministic collision-clear forward/back/strafe candidate with no events and no linked entities on either tile. Inverse revalidated and returns header spawn x544 y1824. If no eligible route, emit REFUSED and fail; actual geometry not assumed. Queue actual classifier and coordinator, which includes resources and monster turn service; no active monsters admitted before or after and no player/consumed/monster record/position mutation accepted. No idle, menu, transition, save or audio service. Verify expected committed pose, player/resources/monsters unchanged, no busy/modal/pending, PAK closed and pin valid, worker Playing, existing post-action memory gates. No extra snapshots, no cache cuts, no new gain change. Report actual sequence, action, tiles, coordinates, duration, heap and ownership. Historical parser preserved; new workload requires pair in between turns with exact inverse and tile adjacency.
This is a bounded movement probe, not proof of actual combat or full SD audit; no eligible tile may exist, in which case use the refusal to choose a reviewed deterministic fixture. P7j main stack min1088B, sampled heap48004, Entrance post-action48240; watch deeper coordinator stack and transient allocations. No local compile, no main merge. 
## Test
esp32-cyd-test-runner-inverted PDM RESIDENT(3) twice. Case3 workload=turn-move-pair, PDM-LIVE-TURN step1, two PDM-LIVE-MOVE PASS, PDM-LIVE-TURN step2, pin/stream/cleanup PASS. Case1/2 unchanged. If REFUSED or fail, capture full log; no memory gate reductions. Next audit real activation/monster turn path, then native worker production integration with stop/join boundaries and controlled performance A/B.

## Physical P7k FAIL — 2026-12-06
Exact SHA 1c1c24dd4ec9e3a1e2ea15af4afacc84cd552fdd, capture platformio-device-monitor-261206-003508.log. Two selections 4/6 PASS, both Entrance refused before movement at tile904, line258 blocking 936 and no event-free source. Junction four full streams 1056000 frames and 8 matched SFX, zero transport errors; Entrance aborted, not a stream PASS. Six rotations, post-turn heap57788/48224, min sampled47988, main HWM992, worker completed min1176. Cold -472 then exact110616, cache unchanged, unsafe0. CI both SUCCESS. See P7l for reviewed BSP fixture; not a material validation of concurrent moves.



---

<a id="record-f12151c36d712a49"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7L_PENDING_CYD.md:1`

# AUDIO-PDM P7l — real pre-worker Entrance fixture (pending CI/CYD)
Parent 1c1c24dd4ec9e3a1e2ea15af4afacc84cd552fdd, P7k CI push 47582697689 / PR 47582703758 SUCCESS; tested exact parent on CYD (platformio-device-monitor-261206-003508.log): 4/6 PASS, both case3 refused at step1, no unsafe cases. Six rotations passed, four complete streams 1056000 frames, eight matched SFX; no transport errors recorded, Entrance streams aborted, not validated. Sampled heap 47988 B, main stack HWM 992 B, complete worker HWM min1176 B. Junction post-turn57788, Entrance48224. Cache 18088/15360 B; cold root -472 then exact110616, including failures. Do not mark P7k PASS.
## Root cause and reviewed fixture
Read actual branch PAK, /intro.bsp offset1945016 size21823 CRC623f34e4. Header spawn904 angle64 has event value0x000c1b88: command262 opcode16 CLOSELINE arg1=258 arg2=176. Neighbors903/905 wall, 936 blocked line258, 872 open. 872/840 both block0, event-free, no linked sprites after applying native entity-def and topology rules; raw sprite113 tile840 uses resource137 with no entity definition. 873 crate127, 871 lamp100, 839 armor shard99. Native move history in PORTING_STATUS confirms 904->872->840. No direct pose mutation, no BSP rewrite and no new gameplay exception.
Before worker/pin, use real classified forward MOVE 904->872, exact known event/closed line validation, require unchanged line fingerprint, player, consumed count, monster records/positions, activation0, empty queue, immutable runtime and closed PAK; preflight 872->840 through native dispatch. Measure heap after setup before existing admission. During worker, maintain prior rotations and exact strafe right 872->840 / left 840->872 at angle128, both tiles event-free and no linked entities; revalidate each via native prepareMove. Return to fixture872, not header904. Preserve player/line/monster and worker/pin/heap gates, no additional snapshots, split planning from deep coordinator stack frame. Case1/2 unchanged except optional fixture field. Production untouched, no gain/DMA/cache changes. Historical report parser support retained; new marker, order, exact fixture edge and negative fixtures.
Main observed b5ba77ff99155f4533a83b0d6ae4273f594960cb (PERF-UI), branch isolated from this new main commit; no sync in this correction. No local firmware compile or hardware PASS claimed.
## CYD
esp32-cyd-test-runner-inverted, PDM RESIDENT(3) twice same boot. Case3 PDM-FIXTURE PASS before PDM-RESIDENT-READY and worker BEGIN, followed by two turns and two exact moves, lease/stream/cleanup PASS. Inspect minimum stack, actual movement animation/transport, all guards. If prep or actual action refuses capture full log; do not lower guards. No production worker yet, no merge.

## Physical P7l PASS — 2026-12-06
Exact firmware f2bb7c8575e96b78a1915f936208e1d4309b3c4c, esp32-cyd-test-runner-inverted, platformio-device-monitor-261206-010921.log. Push CI 47584096980 SUCCESS (PlatformIO esp32-cyd check SUCCESS); no separate PR-trigger run returned. Two PDM RESIDENT selections in same boot, 6/6 PASS, 0 FAIL/SKIP/UNSAFE. Both pre-worker native fixtures 904->872 PASS, then 8/8 rotations total and 4/4 strafe moves (872->840->872 at angle128), exact player, stable lines/monster records/positions, closed PAK, immutable BSP. Entrance 30 resident monsters, active=0 throughout, no combat claim. All 6 streams submitted 1584000 frames, 12/12 matched SFX, zero DMA overflow/errors/short writes/mix clipping. Pinned 104 lease cycles, 24 expected refusal checks, max compact gap 22076 us, max compact lock 17805 us, max compact read 10105 us. 250% gain, 45 limited music samples per compact stream, no clipping. Entrance post-action heap48224, sampled min47988, largest min40948; worker HWM min1172, runner HWM min684 (lifetime, not isolated call stack). First cold -472 then exact root110616, no subsequent drift. Cache18088/15360 B; shapeData/mediaTexels NULL. No production worker or acoustic/active-monster claim. Next P7m: separate runner I/O scratch from deep gameplay call frames, measure stack margin before active monster witness; keep audio/heap guards and production unchanged. Main observed b5ba77ff99155f4533a83b0d6ae4273f594960cb, branch 38 ahead/1 behind before documentation. No main merge.



---

<a id="record-9e90173eaebadb85"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7M_PENDING_CYD.md:1`

# AUDIO-PDM P7m — runner stack isolation (pending CI/CYD)
P7l exact firmware f2bb7c8575e96b78a1915f936208e1d4309b3c4c: [physical PASS](MILESTONE_AUDIO_PDM_P7L_PENDING_CYD.md), 6/6 in one boot; runner lifetime stack low-water 684 B, worker 1172 B. No active monsters. P7l evidence commit d6a1660229d4c7d3ce2bc21e7adc5d32b59d45e4 is documentation only.
## Change
Isolate 512 B SD/flash/font scratch and File ownership in noinline mainReadWitnesses before gameplay; make step/liveTurn noinline; separate residentLaunch (font/cue admission) from pre-worker fixture move. No new heap allocation, static scratch, task stack resize, audio/renderer/asset/cache/lease changes, or guard relaxation. Preserve workload, gains, timing, 2 SFX, DMA, fixture and lifecycle. Measure runner lifetime HWM at prelaunch, turn and move and after worker stream. Pinned stream PASS requires runner HWM >=1024 B, report parser also checks cleanup HWM >=1024 B under stackPolicy=split-v1; historical log compatibility retained. The source of the low watermark is not yet isolated and improvement is a hypothesis, not a measured result. ESP-IDF 4.4 HWM is in bytes. No local firmware/host compile or CYD claim.
## CYD gate
Build esp32-cyd-test-runner-inverted, select PDM RESIDENT(3) twice in same boot. Expect 6/6, identical guard and cleanup evidence, pinned PDM-WORKER-STREAM runnerHwm>=1024 and CLEAN stackHWM>=1024, no drift. If stack refusal, provide complete log including phase markers; do not lower guard or resize stack blindly. Next real active monster fixture only after adequate measured stack. Main b5ba77ff99155f4533a83b0d6ae4273f594960cb is one commit ahead of branch base (PERF-UI), overlapping owners; not synchronized in this isolated runner change. No merge.

## P7m-SYNC — 2026-12-06
Synchronize exact main b5ba77ff99155f4533a83b0d6ae4273f594960cb into P7m a7fa6670aab106bfc321eda903b16571146e1b5c with a non-rewriting two-parent merge on the agent branch only. All 17 other changed main paths taken byte-for-byte, including ROM LOAD/SAVE, metadata caching, build generator and host regression; earlier P7a timing is superseded by PERF-UI instrumentation. Registry combines both sides, appending LOAD UI after PDM RESIDENT (index11 unchanged). No audio, PDM runner, source music, PAK or save fixture changes. Same two PDM RESIDENT runs; fresh CI and hardware pending. No main merge authorization.

## Physical P7m-SYNC PASS — 2026-12-06
Exact firmware 135db96cb394210ce2d222425f7b52542035dce2, platformio-device-monitor-261206-013950.log, inverted runner, one boot, two PDM RESIDENT selections: 6/6 PASS, 0 FAIL/SKIP/UNSAFE. Push CI 47587399973 SUCCESS. Runner HWM run1 1516 B, run2 1452 B vs P7l 684 B (+768 B minimum), pinned gates >=1024 all PASS. Worker HWM min1120 B; sampled heap47932, largest40948, Entrance post-action48168 (56 B below P7l; combined build not isolated A/B). Root111032->110560 first cold -472, then exact five handbacks. 1584000 frames submitted, 12 matched SFX, zero DMA errors/overflow/short writes/mix clipping, 104 pinned lease cycles/24 expected refusals. Compact maxGap22080us, maxRead10093us, maxLock18868us, 250% gain 45 limited samples/stream. Two pre-worker fixtures, 8 real turns, 4 real strafe moves, 30 resident monsters with active=0, cache18088/15360 B and NULL invariants. No active combat or production worker claim. Main b5ba77ff99155f4533a83b0d6ae4273f594960cb verified, 41 ahead/0 behind before docs. Next P7n bounded real active-monster fixture/turn; preserve P7m cases and all guards.



---

<a id="record-1d996fcfcec1912d"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7N_PENDING_CYD.md:1`

# AUDIO-PDM P7n — first active monster turn (pending CI/CYD)
P7m-SYNC 135db96cb394210ce2d222425f7b52542035dce2 physical PASS documented in 211a3366ec4705a87b3341d24b2bdbcd2e8bb086; min runner1452 B, worker1120 B, heap47932. Main b5ba77ff99155f4533a83b0d6ae4273f594960cb already integrated. Preserve cases 1–3 exactly, add fourth compact Entrance case. No production changes.
## Route and contract
Previously documented real Entrance route 904->872->840->839->838 (two armor shards), SELECT line275, then 837->836->835. Attempt a bounded prefix through actual classifier/dispatch/coordinator, validate each exact move and door front event, stop at FIRST real renderer activation. No direct state writes, saves, RNG injection or forced activation. Door/event or route refusal is FAIL, no assumption activation occurs by tile835. Settle existing pickup/monster animation owners before admission; verify first living supported ordered monster, immutable map, original 61440/24576 admission, 46080/16384 live heap and 1024 stack. Capture new player baseline after intentional native prep. Under existing core0 PDM worker, perform one real PASS_TURN (reason4) at burst3; service normal coordinator until settled, require one scheduled turn and either changed monster position FNV or new attack probe (not proof every attack hit); stable pose/line, living player, valid pin and closed PAK. No direct audio-intent consumption by worker; existing two diagnostic cues, not native monster SFX proof. After intentional gameplay mutations, cleanup checks immutable BSP/owners/heap rather than pre-route player equality for case4 only; cases1–3 unchanged. Historical parser compatible; strict new active witnesses and negative fixtures. No local firmware/host build claimed.
## Test
esp32-cyd-test-runner-inverted, PDM RESIDENT(4) twice same boot. Expect 8/8 PASS; case4 PDM-ACTIVE-FIXTURE before worker, PDM-ACTIVE-TURN before lease/stream/cleanup. If refused, full Serial including PDM-ACTIVE-PATH, native events and monster sequence. Keep all guards. No merge.

Post-push review: require pinned worker before entering active case branch (avoid stale resident context when selecting standalone CORE0); parser checks exact route prefix. Latest main observed 8b35d7b7e14e041c0227014b030912ca502c4b83, branch now 111 commits behind by GitHub compare; this changed during work and is not included in this candidate. No merge or rebase in this milestone.

## Physical P7n — 2026-12-06: partial PASS, active fixture FAIL
Exact 6b688547fbce68b3223d6a8dc3e7c0d2ef111d0f, platformio-device-monitor-261206-015440.log, CI push 47589786926 SUCCESS. Two runs 3/4 each; cases1–3 6/6 PASS, 1584000 submitted frames, zero DMA errors/overflow/shortWrites/mix clipping, 12 matched cues, 104 pin cycles/24 refusals. Compact maxGap22033us, min worker1176 B, runner1308 B, heap47924 B, largest40948 B. Root111024->110552 first cold -472 then exact seven cleanups; 0 unsafe. Both case4 paths commit all nine actions, armor0->4->8, line275 OPEN then deferred CLOSE, heap62160, active=0 at tile835/angle128. Both refuse before worker start; no PDM active-turn evidence. No audio regression established. Historical repo Serial ESP32/platformio-device-monitor-261112-114500.log first activation after tile656 SELECT event71 lines68/67, after long dialog chain with lazy journal. P7o uses smaller map10 original spawn route instead of expanding that expensive fixture.



---

<a id="record-44f9b3dc70e81fa8"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7O_PENDING_CYD.md:1`

# AUDIO-PDM P7o — source-bound active fixture (pending CI/CYD)
P7n exact 6b688547fbce68b3223d6a8dc3e7c0d2ef111d0f: 6/8 PASS, both active cases refused before worker start at 835. See P7n physical report. Keep cases1–3 unchanged. P7o case4 replaces Entrance route only with original Junction destroyed (map10, CRC04cf8f8a, arena12342/FNVce8d49c7, 215 sprites, 44 monsters). Diagnostic track M_STALKS and two diagnostic SFX unchanged, not map-specific production music routing.
## Source audit
Read actual sdroot/DoomRPG-ESP32.pak at P7n HEAD, decoded map10 entry offset1995448 size15496 and entity definitions offset1894297 size2762 (115 entries); sprite179 raw info0x1f at tile503, enemy subtype4, nonhidden. Spawn665 angle128, straight segment to sprite179 has no intersection with source line segments (geometric candidate only, not a proof of BSP visibility). Source tile665 event21 command104 CLOSELINE42 arg2=208; tiles633/601 no event. Historical Entrance activation witnessed only much later (tile656 SELECT event71) with costly dialogue journal; avoid that in audio fixture.
## Gate
Capture real initial renderer activation if present, else right turn at665 to64, then actual native forward665->633 and633->601 only if exact dispatch, source line42 already closed and empty destination/event gates. Stop at first real activation, validate living supported first ordered monster, exact source monster count44, original heap/DMA/stack guards. No synthetic placement, direct activation, save or RNG injection. Real PASS_TURN under compact pinned worker, require scheduled turn +1, stable pose/line/immutable runtime, either monster position change or new attack probe; new probe must resolve and complete visual, player alive. Same audio metrics, no production changes. Parser preserves historical P7n shape and requires map10 route prefix and resolved probe. New path not physically proven; hardware may refuse due to visibility, heap or stack; no guard lowered. Main 8b35d7b7e14e041c0227014b030912ca502c4b83 verified, 111 behind before change, intentionally isolated to same P7n base; no merge. No local compile or host execution claimed.
## CYD test
esp32-cyd-test-runner-inverted, PDM RESIDENT(4) twice same boot. Expect 8/8 PASS; case4 map10 PDM-ACTIVE-FIXTURE route=spawn-north-v1, PDM-ACTIVE-TURN, same SFX/STREAM/cleanup. Full log on refusal.

## Physical P7o — 2026-12-06: one complete PASS, repeat outstanding
Exact firmware f0fd84ebae1cac6a119021a4fd79c8182776d871, Serial platformio-device-monitor-261206-021056.log, push CI 47591239119 SUCCESS. One cold inverted runner boot and one PDM RESIDENT run: 4/4 PASS, zero FAIL/SKIP/UNSAFE. Requested second same-boot run not present. Case4 map10 original spawn665 angle128, active2/44, sprite179 subtype4 native three-goal chain503->535->567->568, ordered delivery2/2; positionFNV3da8d943->0e396249, hp30 unchanged, no attack probe (movement witness only), real PASS_TURN settled, 631381us. Compact cases2–4: 792000 submitted frames, zero overflow/DMA errors/short writes/mix clipping, 6 matched diagnostic SFX; max gap22818us, main busy max674096us, 77 pin cycles/18 refusals, exact worker handbacks. All cases total1056000 frames, 8 matched cues, max gap22888us, min worker1176 B, runner1420 B, heap47924 B, largest40948 B. Root111024->110552 first cold (-472 B), exact thereafter. NULL shapeData/mediaTexels, immutable BSP, no user save. No acoustic, production lifecycle, actual monster cue or attack-resolution proof. Main 8b35d7b7e14e041c0227014b030912ca502c4b83, branch 45 ahead/111 behind before documentation. Integrate main before production handoff; preserve combined SCRIPT/STATS suites, do not overwrite registry/report or audio fixes. No merge into main.



---

<a id="record-46a461f4af261c12"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7P_SYNC_PENDING_CYD.md:1`

# AUDIO-PDM P7p-SYNC — combined main integration (pending CI/CYD)

P7o exact f0fd84ebae1cac6a119021a4fd79c8182776d871: one PDM RESIDENT run 4/4 PASS, push CI 47591239119 SUCCESS, physical evidence in MILESTONE_AUDIO_PDM_P7O_PENDING_CYD.md (docs a8d188afadccb4cecd74df9fbf2c9617fa6a78bc). Second same-boot run not supplied. Active map10 actual native monster movement during core0 PDM is proven; attack, native SFX intent routing and production lifecycle are not.

Integrate actual main 8b35d7b7e14e041c0227014b030912ca502c4b83 into existing agent branch with a two-parent merge (not a merge into main, no history rewrite). Use exact main tree plus all branch changes, explicitly reconcile ten overlapping text files, retain both sets of strict report and historical hash witnesses, union registry (81 main + 10 audio = 91). Preserve branch assets already committed by user; audit delivery asset scope separately before eventual merge. No new audio algorithm, gain, DMA geometry or guard change. Combined normal and runner build and actual hardware not yet validated. No local compile or host execution: container cannot access GitHub remote, integration performed via Git objects.

## Next test
After CI SUCCESS, flash esp32-cyd-test-runner-inverted. Select PDM RESIDENT (4) twice on same cold boot; expected 8/8 PASS, map10 active fixture and active turn both times, no overflow/DMA errors/shortWrites, stack>=1024 B, pinned lease closed, exact repeated heap handback. Keep full Serial. Then validate other combined suites; FULL now 91; historical audio_native/standalone PDM may have independent asset/admission constraints: no false PASS and no threshold changes. Production worker wiring is a separate next milestone after sync proof, not present here. No merge authorization.

## SYNC2
Main advanced to 1829c74a3212d7a0ef4c231ce64d510edce9f0c2 (HELP delivery, 16 commits, nine changed files, zero overlaps with audio). Retain their exact blobs and integrate into audio branch after initial sync cacae205ee7187e6449ab0d9155bca9cca3cc750. Registry remains FULL 91. Only integration changed; CI and CYD pending.



---

<a id="record-aa34c016e38fea4c"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P7Q_PENDING_CYD.md:1`

# AUDIO-PDM P7q — lazy CYD runner case ownership (pending CI/CYD)

## P7p-SYNC physical FAIL
Exact 34485781f8f14fe0e2794b442d62ab07e5c415fd, log platformio-device-monitor-261206-022538.log, CI push 47592600149 SUCCESS. Cold inverted runner PDM RESIDENT 1/4, FULL 84/91 twice, total169/186, 17 FAIL, zero SKIP/UNSAFE. All 162 non-audio FULL cases PASS. Both FULL runs fail only four historical AUDIO NATIVE cases and PDM RESIDENT ids1/3/4. Main 1829c74a3212d7a0ef4c231ce64d510edce9f0c2 verified, zero behind. No production hardware evidence.

P7o to P7p exact boot heap8 194912->187540 and root111024->103652 (-7372 B). CI job logs 145897856869 vs145902246430: runner static RAM104260->111700 (+7440 B), normal99220 unchanged. Junction compact worker pre64336 post50352 PASS, gap23575us, exact handback; legacy DMA case post44256<46080, Entrance pre54788<61440 deficit6652, map10 pre57076<61440 deficit4364. Same refusals after both FULL passes (Entrance54560, map1056848). No DMA failure on admitted compact cases. Historical AUDIO NATIVE: PCM admissions and one source_or_play failure, not all attributable to this sync. Keep failures visible.

## Implementation
Move inactive diagnostic context structs to per-case lazy typed heap ownership. C calloc / C++ nothrow value-init, bounded <=2048B per context, actual setup/step/teardown unchanged, only allocate after runner beforeCase sample, free after successful teardown before afterCase. Failed allocation -> setup FAIL, no underlying callback. Failed teardown retains context and common runner parks. Persist existing small per-boot plateau flags; do not touch runtime replay's cross-case PAK identity. Mission stats/storage/reload/pickup/crate/monster/secret, script entry/sprite/cursor/pose/preview/dialog, live session/turn, LCD endurance/owners, resident rollback and historical audio-native adapters converted. Preserve 91 registry cases, unchanged PDM worker/DMA/stack/guards, normal source behavior, no new profile or flag. New C and C++ host adapter tests in CI. RAM gain predicted, not measured until CI/CYD. No local Xtensa compile or host execution claimed at commit time.

## Test
After CI SUCCESS, cold inverted PDM RESIDENT (4) twice on one boot, expect 8/8. Compare actual root heap to P7o (111024); compact Entrance/map10 pre>=61440 and post>=46080, original largest/stack guards. Then FULL once to validate lazy fixture cleanup across all 91 cases; report independent historical AUDIO NATIVE asset/admission failures explicitly. No threshold relaxation or main merge. Production PDM integration remains next after RAM proof.

## Physical P7q acceptance — 2026-12-06

Exact firmware 4845f46ed9a0460236323f6d3896da8dcc837e2b, env esp32-cyd-test-runner-inverted, one cold boot, platformio-device-monitor-261206-031255.log. Push CI 47595668074 SUCCESS. Main 1829c74a3212d7a0ef4c231ce64d510edce9f0c2 unchanged, zero behind. Two PDM RESIDENT runs 4/4 each; FULL 88/91 (three historical audio_native failures), overall 96/99, no skip or unsafe. All 81 non-audio FULL cases and six PDM cases PASS. Historical audio_native id1 PASS, id2/id4 source_or_play (mode1), id3 audio_admission (mode2); no false PASS. The lazy context migration is physically accepted for the exercised non-audio suites and PDM. FULL as a whole is not green.

Boot heap8 197064 (P7p 187540, +9524 B); root113176 (P7p103652, +9524 B; P7o111024, +2152 B). Cold PDM -472 B then exact112704 B root throughout second PDM run. Compact Junction pre73860/post59876, Entrance64312/50312, destroyed Junction66600/52592, all exact repeated handbacks. FULL PDM still passes after other cold owner costs, map10 post52352. Both PDM RESIDENT runs min heap50076 largest40948 runner stack1516, worker min1124 B, max gap23751us. 13 worker streams total (8 resident + 1 standalone worker + 4 FULL resident; 3432000 submitted frames), no overflow/DMA errors/short writes. 26 diagnostic cues matched. FULL min heap46160 largest24564 runner stack1516. Three active map10 turns settle ordered 2/2, sprite179 chain503->535->567->568, positionFNV3da8d943->0e396249, player HP30 unchanged, 626848/540915/541158us, no attack resolution or actual gameplay SFX routing proof. All observed pin leases closed. Normal gameplay not tested at P7q; P8 production lifecycle separate. No merge authorization.



---

<a id="record-1583c532cbb58469"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8A_PENDING_CYD.md:1`

# AUDIO-PDM P8a — actual resident Core0 PCM producer (pending CI/CYD)

## Base and scope
Exact P7q 4845f46ed9a0460236323f6d3896da8dcc837e2b physical PDM RESIDENT 8/8 + FULL 88/91, CI 47595668074 SUCCESS, docs-only ac2532d010cfa9e0b33cbae23696023a09060ee9. Main 1829c74a3212d7a0ef4c231ce64d510edce9f0c2. FULL's three historical DAC8 audio_native failures remain visible; no changed tests/thresholds for them.

P8a enables the real normal firmware resident PCM routes (assigned music only; Entrance/Junction/Sector1), without a new flag. Existing title/intro/intermission cooperative PDM and IMA/midpoint DAC fallback retained; runner continues to execute prior probes. Core1 validates PCM header, owns intent FIFO and prepares bounded immutable SFX flash ranges, publishes a 4-command queue and effective volume. Core0 owns I2S0 installation, 4x480 mono DMA, 4096B task stack, existing PCM scratch and handed-off SD File, 3 bounded SFX voices, loop cursor and telemetry. No native world/PAK/intent access on worker. Existing 60KiB pre/45KiB post and 24/16KiB contiguity guards unchanged, gain250. No additional PCM ring. Stop/join terminal parked worker before queue/gate/pin/file release, before session reset or loading. Production PAK generation pin shares the existing tested mechanism; allow authoritative SD exact-entry preflight on Core1 under shared SD mutex while pinned, retain runner refusal semantics. No backing erase/stage/end allowed under pin.

SD boundary covers font (existing Guard), exact source probes, checkpoint read/write/atomic rename and preview helpers, native config save, death/end-mission background reads/close, optional selector handle close; LOAD/SAVE art itself remains ROM-backed. Core1 nested storage transactions are serialized, worker uses timed Guard and logs sdWaitMiss (explicit silence if a real storage transaction exhausts the lock budget, no skipped source frames). No claim of uninterrupted save or of other unassigned-map PCM routes. Main task can publish actual sight/idle cues and worker mixes verified raw ranges; queue full leaves FIFO pending, explicit invalid/drop audit. Structural host test checks the actual ownership boundaries and mutation witnesses; it is not a hardware test. No local Xtensa build claimed.

## Next real CYD test
After CI success, flash normal esp-cyd-inverted (or esp32-cyd for classic panel), not runner. SOUND ON, PCM masters on SD unchanged. Start/load Entrance, rotate/move/fire, pick up a weapon/modal, open/close gameplay HUB repeatedly, open SAVE/LOAD lists and optionally save to spare slot, then return to gameplay; exercise Sector1/Junction if available, one actual map transition or confirmed load and clean exit to main menu. Keep full Serial and note audible cuts/SFX, especially during HUB transitions. Expected [PDM-CORE0] PLAY core=0 dmaCount=4 stackBytes=4096, STREAM maxGapUs ideally below 65306us, overflow/dmaErrors/shortWrites/sdWaitMiss=0 in ordinary gameplay, stackHwm>=1024, true CUEs from native intent, [PDM-CORE0] CLEAN task=JOINED pin=RELEASED file=CLOSED gate=OFF before backing switch. Do not waive storage/audio failure or visual regression. Existing three historical AUDIO NATIVE failures unresolved; normal worker acceptance and subsequent FULL rerun are required before merge. No main merge.

## P8a physical normal-firmware result — 2026-12-06

Exact SHA 19b1dc456d5e5ef9d4ce6f31398c2a8b987076d2, env esp-cyd-inverted, physical log platformio-device-monitor-261206-115117.log (1245 lines). User acoustic acceptance: "a l'oreille sincerement c'est carré !!". Cold boot, title once, intro, new game Entrance, gameplay, repeated HUB/SAVE/LOAD previews, automap, dialog, pickup, confirmed exit to title. No crash/reset observed. Core0 PLAY line594, rate22050 gain250 DMA4x480 stack4096 heapDriver53824 largestDMA45044, prestart126ms before world present. Final line1210: 926880 submitted frames (~42.03s), 1931 TX events, overflow/dmaErrors/shortWrites/clipped=0, maxGap40400us (<65306us conservative reserve), maxRead8010us, maxLock39542us, maxWrite21834us, stackHwm2048, 5 sdWaitMiss (2400 frames of zero music input, ~108.84ms cumulative; SFX may still mix). Ordinary first 10s zero misses, 3 then 4 during selector browsing, final fifth at exit. No acoustic discontinuity reported. Seven real FIFO cues (5060 x5, 5063, 5064), final audit 7 played, zero rejected, zero queue overflow/cursor gap/audible drop/pending. Music limiter counter=141, not mix clipping. Three HUB opens, two exact normal HUB closes plus final exit, ten LOADUI DRAW PASS, max audio hook295us. No actual checkpoint write/load, no active-monster attack, no map transition or second resident-worker admission observed. Fifteen normal MOVE and one MOVE-DIALOG (16 moves total), four rotations, 15 ordered monster-turn dispatches with activeCount=0. Exit joins worker, releases pin/file/gate, resident reset empty, returns to title and restarts music, checkpoint unchanged. Audio heap67888->66612 (-1276, exactly consistent with new dialog owner allocation plus allocator overhead, not proof of an audio leak); dialog owner released subsequently (1272 B); full reset heap107468. Cold title cooperative backend has one overflow and maxPumpGap386ms; intro cooperative backend zero overflow maxPumpGap231ms. Not a controlled comparison of identical scenes.

Conclusion: genuine Entrance production worker and acoustic acceptance achieved, with five storage-contention witnesses and remaining coverage (Junction/Sector1, combat, actual SAVE/LOAD, sound toggle and repeated handbacks). Not merge-ready. CI push 47601748601 failed at native config host compilation because P8a removed the non-RTOS branch of the SD gate header; hardware build/behavior confirmed by exact log, not by CI. Next correction restores host-only compatibility with real ESP32 gate unchanged. Historical FULL 88/91 still unresolved.



---

<a id="record-4ccc9a328b3c29aa"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8B_PICKUP_BLINK_PENDING_CYD.md:1`

# AUDIO-PDM P8b — PICKUP-BLINK integration (pending combined CI/CYD)

Main 1829c74a3212d7a0ef4c231ce64d510edce9f0c2. Audio parent 277daeb908ea7d70827178a051fc6815b742d331: P8a physical normal Entrance acoustic acceptance documented; host gate fix push CI 47641259285 SUCCESS. Source parent 2ca748a324580f49cd97e9954a4be7261c43d5e9, PR #514 / issue #504, push CI 47596209100 and PR CI 47596214269 SUCCESS. Source PR reports isolated PICKUP BLINK 5 + FULL 86 twice = 177/177, no FAIL/SKIP/UNSAFE; source production delta +8 B RAM/+216 B flash is NOT a combined-build measurement. Source PR visual and active-combat acceptance still pending.

Integrate only into audio agent branch, with both exact parents, no main merge. Source 16 paths: 10 exact blobs; five overlapping paths combined from common base (workflow, registry, Python report and fixtures, gameplay action engine); sixth adjusted runner-only pickup context uses existing P7q lazy case owner rather than permanent <=2048 B BSS. All five original pickup case bodies and thresholds preserved, no audio source changes, no new flag/task/timer/buffer. Registry appends PICKUP BLINK before existing audio suites: 27 suites, FULL 96 expected (81 main + 5 blink + 10 audio). ELF exclusions and positive/negative report fixtures from both branches retained. Production audio still uses 250% gain, 4x480 DMA, Core0 worker, same pin/SD gate/join. Historical three AUDIO NATIVE failures remain unresolved.

## Combined acceptance

After green combined CI, run inverted CYD Test Runner: PICKUP BLINK (5), PDM RESIDENT (4), FULL (96), preferably repeat FULL for heap plateau. Keep full serial with exact SHA. PICKUP BLINK requires all ordered LCD acknowledgements, delayed/coalesced, modal replay, FIFO, actual credit MOVE, exact gameplay/turn/RNG, empty FIFO and clean handback. Existing PDM resident regression unchanged. Original pickup case5 explicitly disables sound to isolate the fixture; these TNR are independent, not proof of simultaneous combat/audio.

Normal firmware esp-cyd-inverted / esp32-cyd: SOUND ON, assigned music map Entrance/Junction/Sector1, collect isolated item then successive pickups and a real monster drop while multiple monsters active, fire and move during icon animation, check all visible on/off phases (backlog intentionally shortens), no stale overlay on HUD/menu/automap, no tap loss or busy-lamp regression. Check [PICKUPMINI] QUEUE/START/END, actual pickup COMMIT and monster turn/attack, [AUDIOINTENT] publish and [PDM-CORE0] CUE/STREAM/FINAL/CLEAN. Target no overflow/dmaErrors/shortWrites/rejected/clipped/sdWaitMiss in ordinary combat; maxGapUs below 65306, stack >=1024. Distinguish genuine storage contention during actual save/load. Exercise confirmed SAVE/LOAD, sound toggle and clean exit as P8a follow-up. No acoustic/optical or combined hardware pass claimed until real log and user feedback. No local PlatformIO build claimed. No merge to main.



---

<a id="record-d6e8b5268b7c3871"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8C_SD_RESERVE_PENDING_CYD.md:1`

# AUDIO-PDM P8c — bounded raw PCM reserve + SD transaction checkpoints (pending CI/CYD)

## Exact P8b physical evidence

Normal esp-cyd-inverted SHA 8523a7b527468e476f8994aa187d56156f1a80c5, platformio-device-monitor-261206-121128.log (4566 splitlines), push CI 47642164732 SUCCESS. User reports residual audible short cuts. Seven completed Core0 sessions, 4527840 submitted frames (~205.34s), 35 explicit lock-timeout silent music blocks (16800 frames, 761.90ms), 6 TX overflow events, zero DMA errors and zero short writes, 413 hard mix clipping events (408 in Sector1). 51 CUE lines, seven clean worker joins; no claim that every accepted cue finished before transition. P8b pickup: two actual armor pickups with 5060 CUE, first queued during movement, second completes after HUB roundtrip (572ms backlog and 1483ms normal with modal dwell), input unblocked, no optical proof or simultaneous combat pickup. Real LOAD V12, level completion and Junction entry, real slot08 SAVE success, Sector1 combat and death. Sector1 first ~40s zero lock misses despite active monsters, then 10 cumulative misses around death/menu/LOAD. Junction second session 1->11 misses and 0->6 TX overflow between first SAVE browsing stream and stream after confirmed slot08 write; exact individual FAT operation latency not yet isolated. Title cooperative 1 overflow max pump gap388ms; intermission cooperative 7 and 6 overflows, max gaps440/409ms. These are separate routes. Combined runner FULL96 not yet captured.

## Implementation

Preserve current P8b visuals, all TNR, Core0 ownership, PCM16 mono 22050Hz, gain250, DMA4x480, SFX late mix, immutable pinned flash range, file/gate/worker handback. No new task or flag or asset format. Four raw source blocks (3840B, 87.07ms) allocated only for admitted resident playback if unchanged 46080B heap / 16384B contiguous floors still pass after allocation. Explicit zero-reserve fallback under memory pressure; no extra buffer retained after worker shutdown. Source cursor independent of consumed cursor, prefill before DMA start; per tick at most two refill blocks, nonblocking gate attempt while reserve has data, max5ms requested wait when empty (tick granularity), no silent music until queue actually depletes. No skipped source samples. Existing DMA queue complements raw lookahead but SFX are not pre-mixed 87ms ahead. Logs reserveBytes, reserveDeferred, reserveEmpty, reserveRefills, maxRefillUs. Allocation and startup read failures remain fail-closed. Not a guarantee against arbitrary card stalls.

MainGuard checkpoint releases/reacquires physical mutex only between complete SD operations, including nested save helpers; Core1 remains the sole checkpoint writer, Core0 reads a separate WAV, no world mutation or save format change. Add checkpoints during current write/flush/close, byte-exact verification every <=512B within segments, commit stages and slot candidate existence checks. Preserve full temp/backup promotion and exact verification. No change to other branch/save paths or failure recovery policy. Actual individual SD calls can still exceed reserve, so observe before further changes. No change to cooperative title/intermission or clipping in this milestone.

Host test extracts actual runtime reserve/source reader and exercises 4 blocked blocks, depletion/zero without cursor advance, wrap/order, refill and memory fallback. Existing ownership mutation checks retained. No local PlatformIO or real hardware result claimed. Main unchanged; no merge.

## Next CYD normal firmware

Repeat confirmed SAVE slot08 or spare slot in Junction while music audible, browse all SAVE/LOAD pages, actual reload, Sector1 combat and death selector, HUB roundtrip and pickup. Compare exact worker FINAL per map, especially reserveBytes=3840 (otherwise explicit low-memory fallback), reserveDeferred may be nonzero but reserveEmpty/sdWaitMiss/overflow/dmaErrors/shortWrites ideally zero, maxGapUs<65306, heapDriver>=46080 largestDMA>=16384, stack>=1024, cue audit and clean joins. Keep separate cooperative route and clipping observations. Run combined PICKUP BLINK5, PDM RESIDENT4, FULL96 after normal acceptance; three historic AUDIO NATIVE failures still outstanding. 



---

<a id="record-321452a2e96eadd5"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8D_INTERMISSION_SD_GATE_PENDING_CYD.md:1`

# AUDIO-PDM P8d — WAIT_STATS compact worker, urgent SD handoff, crate sound (pending CI/CYD)

## P8c real hardware witness

Normal esp-cyd-inverted SHA 05e384e68789dbf81869e2ca8e021ba598ae1035, platformio-device-monitor-261206-122808.log, 14856 lines, push CI 47643773685 SUCCESS. Entrance completion: 837116ms, moves679, monsters30/30, secrets6/6, objects100 (91 BSP +9 dynamic), xp214, credits47; no claim of every map pickup or overall 100% completion. Entrance worker submitted18405600 (~834.72s), txEvents38345, overflow/dmaErrors/shortWrites=0, reserveBytes3840, reserveDeferred1430, reserveEmpty=sdWaitMiss47, maxGap57600us, maxRead12399us, maxLock4998us, maxWrite21855us, stackHwm1924, clipped707, loops2. 453 finished SFX, 8 rejected, 462 consumed incl non-effect commands/possible unfinished; no complete accounting claim. First 3 silence blocks around selector activity; 22 more between streams around first slot10 SAVE, 1 around second selector, 21 more after second slot10 SAVE before exit: 43 attributable to intervals including confirmed writes, four to selector intervals (not exact individual operation). SAVE slot10 V12 5604B succeeds twice. Junction short worker126240 frames, reserveDeferred7, reserveEmpty0, zero DMA errors/overflows/shortWrites. All worker joins clean. Title cooperative overflow1; intro overflow0. P8c physical gain clear but not all gaps fixed. User reports rare short cuts, ordinary axe crate no SFX, silent end mission, then successful intermission audio after reloading near the exit (no second log). 

End mission admission at line14624 onward: actual M_INTER valid4412416 frames. Prior music joins, heapBefore61488 (vs67856 original Entrance prestart); old cooperative DMA count16 ->39988, count14 ->42040, count12 ->44072, fails 46080 guard. Memory state dependent, save causality not established; user confirms reload restores sound. Do not lower guards. Ordinary crates identify weapon0/resource5044 but only pistol5046 was published. Ten axe transforms committed in this run; pickup animation concurrent with music and SFX demonstrated by real gameplay, optical assessment user. No combined FULL96 log yet.

## P8d

Intermission (resident flash, closed lease) uses same compact Core0 production worker as gameplay, no new task owner or flag. WAIT_STATS service/pump calls runtimePoll(false), excludes world ambience and SFX; worker joins and pin releases before ACK/BSP. Title and intro unchanged. Existing 61440 pre/46080 post/16384 contiguous admission guards retained, four-block optional reserve unchanged. No guarantee that every low-heap state admits, especially after allocation of stats art; report actual results.

Storage: worker publishes atomic urgency when reserve<=2, requests 5ms rather than zero at low water. MainGuard checkpoint releases mutex, permits worker to refill while urgent with bounded 30ms rounded-up cooperative delay, then reacquires. No format/save implementation changes, no new ring or physical SD bus. Existing single reader/writer arbitration remains. One noninterruptible SD call may still exceed reserve. No change to music gain or clipping in this milestone.

Ordinary non-trapped crate committed outcome publishes actual weapon resource (5044 axe,5046 pistol, etc), immediate pump; invalid/null/mute/trap excluded, original visible barrel cue remains sole trap sound. No world/RNG/turn mutation added. 

TNR: new AUDIO SD GATE runtime-only case exercises actual dual-core FreeRTOS mutex, nested MainGuard release/reacquire, urgent request, exclusive outer after inner destruction, cleanup/join. Report parser requires unique complete witness, rejects missing/negative fields. Production excludes suite by ELF checks. FULL expected97, 28 suites. Host tests exercise real PCM reserve under forced contention/low-water request, intermission source ownership/order, actual crate cue clause positive/negative, and parser mutants. Historical old audio_native failures unresolved. No local PlatformIO or hardware validation claimed.

## Next normal test

Load near end Entrance, confirm SAVE spare slot10 (or spare of user's choice), finish immediately, leave WAIT_STATS displayed >=12s, hear M_INTER, ACK to Junction. Repeat from reload without save. Confirm [PDM-CORE0] PLAY path=M_INTER with compact DMA4, [INTERMUSIC] PRESTART ready1/PRESENT ready1, no world cues in stats, normal [PDM-CORE0] FINAL/CLEAN before ACK/new map; no art fallback. Compare ordinary axe/pistol crate commit and corresponding CUE5044/5046 exactly once. Browse selectors, real save, combat/pickup. Measure reserveEmpty/SD misses, maxGap and heap; remaining rare cuts/clipping and SFX voice rejection not asserted fixed. Runner AUDIO SD GATE1, PICKUP BLINK5, PDM RESIDENT4, FULL97 preferably twice. No main merge.



---

<a id="record-c01c3f6296eae0b2"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8E_SAVE_PREFILL_PENDING_CYD.md:1`

# AUDIO-PDM P8e — pre-write PCM high-water + FAT latency attribution (pending CI/CYD)

## P8d physical result

platformio-device-monitor-261206-130635.log, 1463 splitlines, exact normal esp-cyd-inverted SHA 1eb76272d280e86dcaa9a728954eaec95c7d146c. User: "Impecc.. juste micro coupure de son lors de la sauvegarde." Three confirmed V12 5604B saves, two slot10 Entrance and one slot08 Junction. Three complete Core0 sessions: Entrance 473760 frames, 14 misses, 68 deferred; intermission 325440 frames, zero misses, 6 deferred; Junction 672480 frames, 6 misses, 74 deferred. Total1471680 frames (~66.74s), 20 silence blocks (435.37ms cumulative, not one contiguous gap), zero overflow/DMA errors/short writes/clipped, maxGap27326us, stack min2060B, all reserve3840. Entrance stream at 220800 frames zero misses before both saves, next 441600 frames 14; Junction 441600 frames zero before save, 662400 frames six afterward. No further increment at final. Exact FAT call still unknown. Intermission M_INTER starts in134ms, driver heap48924 largestDMA32756, draw PASS 29/29 assets30/30 bands, no fallback, PRESENT ready1, 14.76s clean audio, joins/releases before ACK and next BSP. All three worker clean lines joined/pin released/file closed/gate off. Title cooperative still one overflow. No actual axe crate/combat/pickup fixture in this short run; no combined TNR yet. No reset/crash in captured interval; final load starts but capture ends before new session. P8d CI 47646308326 FAILED SDL-F27 frozen oracle at A2-P1f crate gate inverse. This is host parity failure, not claimed hardware failure. 

## Changes
Keep P8d 4x480 DMA, 3840B raw PCM reserve, PCM16 mono22050, gain250, all memory guards and game semantics. Publish worker reserve count atomically (0 sentinel unavailable, 1..5 actual+1), reset at start/stop. Before normal V12 mutation, main owner releases physical mutex only if reserve below three blocks, allows worker to refill up to a bounded 80ms rounded to tick, reacquires and proceeds regardless of timeout. No lock-free SD access or new buffer/task/flag. Does not guarantee three blocks if deadline exceeded or another owner delayed. Instrument duration and before/after reserve for slow operations (>=20ms or depleted), UART outside mutex, normal path 14 spans: temp open, six segment writes, flush/close, stale temp/backup removal, backup/promote rename, final backup removal. Existing rollback branches and both byte-exact verifications unchanged. No promise of zero cuts for an indivisible long SD write; use [AUDIO-SD-WRITE] op/prefillUs/ioUs/reserveBefore/reserveAfter to locate next bottleneck. Retain normal checkpoint policy for reads. No changes to save format, paths or commit order. 

TNR: extend existing AUDIO SD GATE case to exercise actual cross-core high-water handoff with synthetic published reserve count; parser requires prefill=1; fixture mutants reject missing evidence. Actual PCM queue host extraction verifies count publication on depletion; structural checks normal V12 write boundary count. Historical crate sound oracle exact inverse added before A2-P1f, frozen SHAs unchanged. No local PlatformIO or hardware validation claimed. FULL97 unchanged.

## Next
Normal esp-cyd-inverted: repeat 3 confirmed saves (spare slots), include one overwrite, one empty slot if available, then reload and verify correct checkpoint. Record complete logs; compare per-op FAT timings and reserveEmpty/sdWaitMiss, no DMA errors, no short writes, no unsafe owner handback. Recheck intermission immediately after save, actual axe crate5044 and pickup/combat. Runner AUDIO SD GATE1, PICKUP BLINK5, PDM RESIDENT4, FULL97 twice; historical AUDIO NATIVE failures remain to diagnose, no false PASS. Later address clipping/voice rejection and cooperative title separately if useful. No main merge.



---

<a id="record-a84699cbb00d8b3f"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P8F_SECTOR2_ROUTE_PENDING_CYD.md:1`

# AUDIO-PDM P8f — Sector 2 production route (pending CI/CYD)

Parent f99774456e8d09488ff1f06089ea51d9d35f5b92; main 1829c74a3212d7a0ef4c231ce64d510edce9f0c2; PR #508 draft. P8e push job SDL-F27 passed; frozen oracle not relaxed. User reports Sector 2 music missing. Source route only selected Entrance, Sector 1 and Junction; P3 audit explicitly deferred Sector 2 except experimental A/B. P3 records /level02.bsp catalog3/BSP header4; existing sdroot/doomrpg/music/pcm/M_E2M2.wav blob 352c2bbb72d45ee210d1c27f27269cb313d9e328 size6807596. SD installed file not verified. Add explicit map3/header4 route, same PCM16 path, no new owner/flag/buffer, gain unchanged, no cross-codec fallback, diagnostic A/B override preserved. Extend exhaustive C route matrices and exact PCM source assertion; other unknown maps remain deferred. No local build or hardware claim.

P8e log platformio-device-monitor-261206-131716.log: two complete Entrance sessions 372480+187680 frames, 5+6 reserve misses, 239.46ms cumulative silence, zero overflow/DMA errors/short writes/clipped, maxGap24789us for Entrance, stack min2064B. Both V12 slot10 writes and actual reload pass. Intermission active at log end (883200 frames, zero misses/errors, maxGap24941us), not yet joined in this capture; total observed 1443360 frames incl live intermission. Both Entrance workers joined/released. Both saves show reserveBefore3 for every measured mutation; backup rename 101597/103370us, final backup remove155197/155940us, reserveAfter0 both. FAT latency remains; no change to atomic commit, reserve or memory floors in P8f. Title cooperative overflow1 separate. Axe crate not tested. No FULL97 claim.

Next normal esp-cyd-inverted: load Sector 2 checkpoint or enter from Junction, require [LOADAUDIO-L0] ROUTE map=3 track=M_E2M2.wav, BSP header loadMapId=4, PCM16 WAV_OK, PDM-CORE0 PLAY and PRESTART ready=1, listen/play >=30s, return or reload for FINAL/CLEAN. Missing WAV, admission or invalid PCM must remain visible as failure; if heap guard rejects do not relax it. Confirm existing tracks and SFX. Runner AUDIO SD GATE1, PICKUP BLINK5, PDM RESIDENT4 and FULL97 twice; historical AUDIO NATIVE failures remain open. No main merge.

## Physical P8f — delivery acceptance

Exact firmware 989c613825172cc96dfc50f0cf40bc690f973db1 normal esp-cyd-inverted, platformio-device-monitor-261206-132859.log. Push CI 47649249386 and PR CI 47649255654 SUCCESS. PR #508 merged with explicit user approval; actual main 85ae0ac16c2f86da479253cb07af3ddd53525d6a, tree d94d1efce94211fc2510831ae0ee64db8e54a8b0 identical to tested candidate. User confirms axe-on-crate SFX acoustically outside captured log and accepts milestone for parallel development.

Junction slot08 V12 LOAD 5604B, actual map9->map3 transition, BSP name Sector 2 loadMapId4 CRC f39f0256. SD M_E2M2 WAV_OK 3403776 frames, dataBytes6807552 offset44, Core0 PLAY gain250 DMA4x480 reserve3840 heapDriver48944 largestDMA40948, PRESTART ready1 elapsed125ms. Actual monster activation and combat, real slot07 V12 SAVE5604B CRC21a26bfe, then exit to main menu without additional save. No Sector2 reload in this capture. Junction FINAL472800 frames, Sector2 FINAL1179840 frames, total1652640 (~74.95s), zero overflow/DMA errors/shortWrites, 3 reserveEmpty/SD misses all in Sector2 after SAVE (~65.31ms total), 158 clipped mix counter increments. Max gap33812us Junction/29444us Sector2, stack min2012B, 2020B Sector2 FINAL. Both CLEAN task JOINED pin RELEASED file CLOSED gate OFF. Sector2 heapBefore66836->66544 at whole-session handback (not isolated allocation leak proof); STREAM heap8 42108 after save is below admission floor but not a new admission; do not increase resident allocation from this sample. Junction handback 76604->80940. Title cooperative overflow1 separate. No reset/crash in captured interval. No runner FULL97 twice or resolution of older AUDIO NATIVE failures claimed.

FAT measured temp-open30560us, write-prefix45383us, backup-rename72744us, promote-rename31805us (prefill29996us), final-backup-remove118488us; reserveBefore3 for each, reserveAfter0 at backup rename and final removal. Retain atomic save and verification. Three silence blocks are not necessarily contiguous. P8e measured longer FAT operations on Entrance; no universal guarantee.

Follow-up P9: baseline real CYD Test Runner on merged source (AUDIO SD GATE1, PICKUP BLINK5, PDM RESIDENT4, FULL97 twice). Diagnose historical AUDIO NATIVE cases from actual logs before declaring TNR green. Audit all original soundtrack routes, then bounded FAT optimization only after memory and latency evidence; live Sector2 heap warns against indiscriminate reserve growth. No new runtime change in this documentation commit.



---

<a id="record-85c255e990453a5f"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9B0_CREDITS_SYNC_PENDING_CYD.md:1`

# AUDIO-PDM P9b0 — source audit and credits integration (pending CYD)

P9a5 physical acceptance recorded separately at eddc8b9b81885d7a93013a1f5a5db49715f80c17 (docs-only after tested 1c0ecf8ce4673a3dee0a1c88f13ba91c4fb21369). Synchronize exact main 5e1860d38c0309ad5a2512a3dd0ef14d3f7af739 from credits PR #516, keep both parent histories and all new assets/credits cases. The new registry adds 2 cases, FULL99; combined runner not yet physically tested. Preserve boot-only worker without world pin/effects, P9 actual resident route adapters, exact replay, no extra buffers/flags/partition/floor changes. Main is not modified.

## Soundtrack provenance

Issue #261 explicitly describes the custom Doom II Entrance assignment M_STALKS (not original 5039.mid); historical original inventory is three MIDI resources 5039/5040/5043. Legacy src/DoomCanvas.c lines249 (5040),786 (5043 monster cast),2259/2276 (5039 epilogue/prologue), src/Menu.c calls 5040/5043, src/Game.c/Render.c have no direct music route table; src/Sound.c dispatches the resource ID and music flags. The historical MIDI inventory is documentary, not a fresh binary extraction. There is no recovered per-sector original MIDI-to-custom-PCM correspondence. Existing four choices are deliberate native assignments, not original Doom RPG routes. Do not select additional tracks by numerical coincidence. Endgame monster cast has an original 5043 presentation cue, not ordinary gameplay; Items is a technical map. Catalog/BSP pairs from exact P9a5 physical inventory: 4/5 Sector3, 5/6 Sector4, 6/7 Sector5, 7/8 Sector6, 8/9 Sector7, 10/10 Junction Destroyed, 11/0 Items, 12/11 Reactor, 13/0 Monster Cast. Keep deferred routes until explicit soundtrack choices; no forced admission. Main #516 includes seven new masters M_E1M2, M_E1M4, M_E1M7, M_E1M8, M_E3M1, M_ROMERO, M_RUNNIN; availability in Git tree is not WAV header validation or SD presence. Existing M_DDTBL/M_DDTBL3/M_DOOM/M_DOOM2/M_E1M5/M_E3M5/M_E3M6/M_SHAWN/M_SHAWN2 also exist; M_DOOM now used by boot credits. No additional mapping assumed. Need verify real PCM headers/frame counts before enabling selected paths; connector binary size limitations prevent treating blob length alone as a WAV parser. No asset modification.

Next: combined FULL99 twice on esp32-cyd-test-runner-inverted (198/198, zero skips/unsafe, exact second root), production normal esp-cyd-inverted cold credits scroll+music then menu and existing gameplay music with SFX and clean exit. Obtain custom soundtrack choices and measure actual PCM data before implementing new routes. P9c save microcuts, P9d clipping, P9e transitions, P9f final SFX remain separate. No local PlatformIO or hardware proof of integrated candidate.

## Physical acceptance (6 December 2026)

PR #515, exact runner `879b736490402fe0c3070ae14c442db96b2d5df6`, inverted, main 5e1860d38c0309ad5a2512a3dd0ef14d3f7af739. Log platformio-device-monitor-261206-202924.log: one POWERON_RESET, three FULL99 = 297/297 PASS, no FAIL/SKIP/UNSAFE. 293 exact root handbacks; cold SAVE -200B, LOAD UI -444B, route -28B, historical PDM -36B; root112904->112196, all 198 warm cases exact. Junction replay72960->72932->72932; context-held root111764->111736. 13 complete production sessions, 5740800 frames/11960 TX, 13 SFX5063 mixed, zero overflow/DMA/short writes/SD misses/reserve empties/clipping; maxGap28074us, min worker stack1892B. Runner min heap46976 largest36852 stack1452. Credits fixture 6/6 PASS (header/clock, not actual normal boot). Push CI 47690724726 and PR 47690730875 SUCCESS. No new normal/acoustic log, no all-map admission claim. Route choices pending; continue independent save latency improvement, preserving V12 atomicity. No merge authorization.



---

<a id="record-ad86dcd9badb555e"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9C_ADAPTIVE_RESERVE_PENDING_CYD.md:1`

# AUDIO-PDM P9c — bounded adaptive PCM reserve for SAVE (pending CI/CYD)

P9b0 exact tested 879b736490402fe0c3070ae14c442db96b2d5df6; docs-only 48b312dcb7b43fb66011fabe94c934b4101119c8. Physical FULL99 x3 = 297/297, no failures or warm loss, push/PR CI SUCCESS. P9b soundtrack selection still pending. Proceed independently with SAVE. Prior P8e/P8f real FAT backup rename 72–103ms and final backup removal 118–156ms, current 3 queued blocks ~65.3ms (4 capacity ~87ms), observed silence during SAVE. No file format/order/path/rollback change.

At existing worker admission only, if not boot credits and pre-reserve driver heap >=57984B, attempt 8 blocks/7680B instead of 4/3840B. Keep an additional 4096B beyond existing 46080B post floor in expanded mode, existing 128B allocation allowance and 16384B largest8/DMA checks. On failure retry 4, then existing zero-reserve path. No new allocation during SAVE, unchanged DMA4x480/4096 stack/gain and boot credits four-block budget. Worker publishes actual count and capacity separately; main prefill targets capacity-1 (7 or 3 actual blocks) using same bounded 80ms wait, no promise of reaching target. Source PCM only, no SFX ring; no world pin, SD or FAT transaction changes. 7 blocks ~152ms, potential reduction not guaranteed. Low-memory maps unchanged; live allocations can still reduce heap after admission. Host exact selector and 8-block queue depletion/wrap fixtures, SD gate TNR extended to 7 queued blocks, same registry99. No build or hardware result claimed.

Next normal esp-cyd-inverted: cold credits/menu; Junction load, 30s music, three V12 saves (empty spare slot, overwrite twice), reload same slot, verify state, exit; Entrance/Sector2 repeat one save and exit for low-memory comparison. Capture reserveBytes, per-operation prefillUs/ioUs/reserveBefore/After, FINAL sdWaitMiss/reserveEmpty/overflow/DMA/shortWrites/clipped, heap and handback, listening observation. Compare P8e/P8f, do not claim zero cuts without evidence. Runner AUDIO SD GATE1 and AUDIO NATIVE4 targeted first, then FULL99 repeat after production acceptance. No main merge.

## Physical acceptance (6 December 2026)

PR #515, exact normal inverted firmware `0f92f1e7747c0dc01cad805d1180e9c614429e0f`, main `5e1860d38c0309ad5a2512a3dd0ef14d3f7af739`, log `platformio-device-monitor-261206-212428.log`. User acoustic acceptance: « Impeccable !! Wow t'es un magicien !!! ». Push CI 47696874988 / PR CI 47696880087 SUCCESS. Two Junction V12 slot08 overwrites and reload succeed, both expanded 7680B sessions; Sector1 uses 3840B, credits stay 3840B. Four Core0 FINALs: 2848320 frames / 5934 TX, zero overflow/DMA errors/short writes/SD wait misses/reserve empties; maxGap46900us, worker min stack2020B. FAT final backup removal 158287/156727us, reserve 7->0 both, no effective reserve miss. Eleven mix clips in Sector1; cooperative title overflow1 and gapsOverReserve remain, distinct from Core0. Credits 134 frames, 614400 pixel bytes, all blocks released, EXEC exact, heap8 133044->132572. All four Core0 task/pin/file/gate handbacks complete; heap equality not asserted. No empty-slot or low-memory SAVE exercised, no all-map admission claim. [Detailed evidence and pending targeted runner gate](MILESTONE_AUDIO_PDM_P9C_ADAPTIVE_RESERVE_PENDING_CYD.md#physical-acceptance-6-december-2026). Preserve tested production code; AUDIO SD GATE1 and AUDIO NATIVE4 next before P9d. No merge authorization.

Junction first session heapDriver54600 largestDMA42996, second54388/42996. Sector1 heapDriver50208/42996. First Junction FINAL1592640 frames/3318 TX, second358080/746; credits408000/850; Sector1 489600/1020. All zero reserveEmpty and sdWaitMiss; clipping 0/0/0/11 respectively. Per-operation first overwrite: temp-open 30721us 7->6, prefix47173us 7->5, crate173us 7->7, close285us 7->7, backup rename104394us 7->3, promote29167us 7->6, final remove158287us 7->0. Second overwrite: backup rename103746us 7->2, promote29123us 6->4 after prefill80996us, final remove156727us 7->0. Target not always reached, 80ms wait remains bounded at polling granularity; no hard real-time claim. SAVE V12 record CRCs ae2683ec then 55f46b9f; reload restores second pose672,1504 angle192 and automap6bba84a6, player c869426d, arena bc432a0f, topology9ec7ee40, backupRecovery=no. Credits cache ownedBlocks=0 and SD closed. Core0 CLEAN heap8 before/after 128672/41656 (credits cache still owned), 76312/76428, 76108/76432, 68088/69248; non-identical sampled heap due to concurrent owners, not proof of leak or equality. Title cooperative M_DM2TTL first final overflow1, maxPumpGap395ms, gap over reserve1, later gaps at371ms, no DMA errors/short writes. Sector1 two SFX played, no rejected, 11 final clips. No gain change justified; sequential saturated PCM16 addition is a separate P9d audit target. No new firmware code in acceptance commit. Next inverted runner cold boot AUDIO SD GATE then AUDIO NATIVE; keep exact guards, compare actual capacities, replay and root handback. Full99 on final integrated candidate. No merge.



---

<a id="record-9711c75cfc8e77f8"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9C_FOCUSED_RUNNER_PENDING_CYD.md:1`

# P9c-SYNC — focused audio runner / boot image budget (pending CI and CYD)

Serial platformio-device-monitor-261207-105523.log: 1 POWERON, 20 SW_RESET, ROM bootloader entry 0x400805e4 repeated; no application or embedded SHA. Exact failing firmware not established by log. Prior local FULL runner ELF program size 1311009 > 1310720 B; condensed 1cb168a8b2371c51d0d787e07b7b9cff7b7cad5b runner builds passed CI steps but this does not prove boot image integrity or actual bootability. No established causal link between size and SW_RESET.

Add opt-in esp32-cyd-test-runner-audio-inverted, scope audio-inverted, exactly AUDIO SD GATE1 and AUDIO NATIVE4. Same real callbacks, durations, admission, heap/replay and handback gates, panel and runner owners. No production flag or production behavior change. FULL99 remains registered in both existing runner profiles; this is a scoped physical test, not FULL99 acceptance. CI links scoped profile, checks selected/absent suite symbols and requires actual firmware.bin at least 32768 B below 0x140000 app partition; full runner CI checks actual firmware.bin fits partition too. No partition change, raw cache and SD saves untouched. Existing historical schema-2 report validator expects normal/inverted baseline suites and old AUDIO-NATIVE witnesses: do not claim focused report parser certification; use actual Serial and manual witness review pending a separately tested parser update. If focused image also reboots, investigate upload/image/partition and bootloader diagnostics; do not infer memory corruption from ROM reset reason alone.

Next: clean-build/upload focused inverted profile, confirm BOOT SHA and two registry entries, run AUDIO REGRESSION 5/5, full Serial from reset. No repeated FULL99 requested. CI and physical acceptance pending; no merge.

## Superseded — P9e unified runner (7 December 2026)

User explicitly rejects a separate audio test profile. The main synchronization `24eeda162903f936730a7d831f542ffd4a799a3c` incorporates LEVEL-UP's 0x170000 app partition and three LEVEL UP UI cases. Push CI 47829953677 succeeded, including both full runner builds and production ELF isolation. Actual full inverted firmware.bin 1475632/1507328 B, margin 31696 B; normal 1475600 B, margin 31728 B. These are CI measurements before removal of the temporary profile, not hardware results. Remove the focus environment, registry switch, menu label, associated profile inventory exceptions and scoped build step. Keep the full image size check against the actual partition CSV and all test callbacks. Use existing esp32-cyd-test-runner or esp32-cyd-test-runner-inverted only: select AUDIO SD GATE (1), AUDIO NATIVE (4), then FULL REGRESSION (102) for final qualification. No production audio changes, no partition changes, no physical PASS claimed. Earlier bootloop cause remains unknown.



---

<a id="record-04bc23e6211a3afb"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9D1_INTERMISSION_HEAP_RETRY_PENDING_CYD.md:1`

# AUDIO-PDM P9d1 — intermission heap retry (pending CYD)

Real P9d hardware: platformio-device-monitor-261207-132608.log, SHA dc14bd2067505d0e30f0edb7839d50bd72f71059, esp-cyd-inverted. Entrance M_STALKS FINAL submitted=19319520 (~876.17s), txEvents=40249, overflow=dmaErrors=shortWrites=0, clipped=0, mixLimited=805, mixOverRange=584, reserveBytes=3840, reserveEmpty=sdWaitMiss=11, maxGapUs=54246, stackHwm=2016. Audio intent audit queueOverflow=consumerCursorGap=0, sfxPlayedTrack=465, sfxRejectedTrack=6. Join/pin/file/gate clean; heapBefore=67532 heapAfter=61192 includes other resident gameplay owners. Junction M_DEAD FINAL submitted=978720, txEvents=2039, all transport failures/empty/clipping=0, reserveBytes=7680. Credits M_DOOM and intro M_IN_CIT clean transport; title M_DM2TTL overflow=1 maxPumpGapMs=394, shortWrites=0. Mix witness PASS for no final clipping, not overall audio acceptance. User reports silent intermission.

At lines 14617–14640: prior worker joins, pin released, gate off. M_INTER route preflight refused heap8=61192 largest8=28660 (248 B below existing 61440 pre-floor), before any WAV open; stats physical draw PASS returns heap8=65556 largest8=28660 (scratch freed and net heap recovery). Original attempted latch prevents any retry. P9d1: arm one retry only for pre-open heap guard during intermission prestart; next ordinary service visit with successfully presented WAIT_STATS and idle reader/worker/PAK lease may consume the retry and use unchanged begin path. Sound off, abort, ACK, loading and incompatible owner clear retry; no retry on invalid WAV, post-allocation rejection or worker failure. No threshold reduction, no renderer changes, no SD/cache ownership changes, no new audio allocation beyond normal admission. New RETRY/RETRY-RESULT diagnostics. Original successful prestart remains before display; fallback starts after display only. Host structural guards added; actual hardware still required.

P9d CI failed at diagnostic_profiles_host.py exact env inventory, after earlier host tests. Admit focused runner explicitly with exact parent and flags; preserve original profile and trace constraints. CI rerun pending. No local PlatformIO claim.

Test: load slot10 saved near exit from Entrance (user's existing save), complete level, wait on stats 5–10 seconds, hear M_INTER, ACK then Junction M_DEAD. If original prestart succeeds, no retry needed; if low heap persists, expect RETRY once then ready=1, PDM-CORE0 PLAY M_INTER, clean ACK before BSP; if refused again, log reason and leave silent. Preserve full stats and original save. Separate follow-ups: 4-block Entrance reserve starvation, six SFX rejects, title pump gap, runner boot/size. No merge.



---

<a id="record-49020f8a14799ee7"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9D2_SECTOR3_PENDING_CYD.md:1`

# AUDIO-PDM P9d2 — Sector 3 route (pending CI/CYD)

Hardware P9d1 9d6b3c5d2b25ef839335c31444c69f19400af4c8, esp-cyd-inverted, platformio-device-monitor-261207-134914.log. User confirms intermission audible. M_INTER prestart ready=1, heap before 66720; 226080 frames, 471 TX, zero overflow/DMA errors/short writes/sdWaitMiss/reserveEmpty/clipped, clean ACK before BSP. Heap-refusal retry not exercised; do not certify its specific path. Junction two M_DEAD sessions 870240+318720 frames, both zero transport errors and clipping, reserve 7680 B. Sector 3 original header loadMapId=5 with catalog=4, /level03.bsp. Existing route none -> SFX-only DAC; user explicitly selects M_E1M2.wav.

Assign enum value 6 (existing IDs untouched), map 4 and exact view pair 4/5, PCM16 path /doomrpg/music/pcm/M_E1M2.wav using existing worker and gain policy, no new buffer, no other map assignment. Repo asset exists (6883884 bytes); actual WAV format/frame count not independently read here, validate runtime WAV_OK and physical playback. Extend existing exhaustive map/view and volume host oracles, no extra runner case in this milestone. Barrel refusal is a separate gameplay bug, documented in https://github.com/Kharn27/DoomRPG-RE/issues/519; no gameplay changes in this audio commit. Main is 7fa63d798b3e1f1addfe59f13e2737d328e4a35f, audio branch still not synchronized with LEVEL-UP partition changes. CI/real hardware pending, no merge.



---

<a id="record-239e32888afe60d4"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9D_WIDE_MIX_PENDING_CYD.md:1`

# AUDIO-PDM P9d — wide in-place mix and final limiter (pending CI/CYD)

User-supplied summary (7 Dec 2026; no raw gameplay Serial or firmware SHA supplied): Entrance M_STALKS 8993280 submitted frames (~407.86s), zero overflow/DMA errors/short writes/intent overflow, 14 reserveEmpty, 2 SFX rejected, 449 old mix clipping events. Two V12 saves succeed, backup removal ~158ms twice; title cooperative overflow2, shortWrites1; gameplay owner heap delta 1000 B not established leak. Old clipping counts intermediate saturation events, not necessarily distinct samples. ReserveEmpty corresponds to 480 silent source frames per event in current worker (SFX may still play); cannot attribute all misses to SAVE without full log.

P9d only: both real production PDM mixers widen the 480 PCM16 frames backwards into the already-owned decoded[2041] scratch (1920 B wide, 121 B spare) and compact forwards once after all voices. Align scratch to int32, use memcpy for alias/alignment safety. Same SFX gains, order, admission, source cache/read calls, phases and completion/rejection behavior; no new allocation or larger buffer, no extra flash reads. No active voice -> unchanged fast path. Standalone music at 250% has peak <=31743, final symmetric stateless knee 31744 and span1023, rational monotone saturation-free compression to +/-32766, exact sums in [-31744,31744]. Near-full-scale mixed samples above knee intentionally change; no gain reduction or dynamic pumping. mixLimited counts intentional final knee events; mixOverRange counts distinct pre-limiter out-of-PCM16-range frames; clipped/clippedMix now count unexpected final hard saturation (legacy intermediate semantics no longer directly comparable). Old diagnostic mix primitive retained for historical worker/host oracles. Host tests exercise full in-place block, sentinel tail, cancellation, all voice permutations, exact low sums, exhaustive standalone 250% gain, monotonic symmetry and extreme int32 input. Real-route structural assertions ensure one final limiter, no per-voice saturation. No local PlatformIO or hardware validation claimed.

Focused runner previous CI failed exact SDL-F3 profile inventory before build; corrected explicit parent allowlist, no exclusion/host oracle relaxation. Existing full runner retained. P9d normal esp-cyd-inverted: cold credits/menu, load Entrance before fight, 3-5 min mixed combat including overlapping SFX and two spare-slot V12 saves/reload, exit to menu. Record complete boot SHA, PDM-CORE0 FINAL mixLimited/mixOverRange/clipped plus musicLimited, reserveBytes/Empty/sdWaitMiss, maxGapUs, worker stack and owner handbacks. Expect no unexpected clipping, no gain change, no extra transport errors. AUDIO FOCUS 5-case runner still pending boot and CI; no FULL99 acceptance. P9e follow-up reserve timing/admission, SFX rejection reasons and menu short writes independently; no changes to 350ms SIGHT, DMA, partitions or reserve policy. No merge.



---

<a id="record-02277c73474e91ad"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9F_SFX_ATTRIBUTION_PENDING_CYD.md:1`

# AUDIO-PDM P9f — SFX rejection attribution (pending CI / CYD)

Base main and initial branch: 06d5562b6c83f400306922c38246d75869efb771, merge #515. P9d1 records six Entrance SFX rejects in 19,319,520 submitted frames, zero transport/final clipping errors and 11 reserve empties. The historical Core0 worker only published an aggregate atomic reject counter; causes of those six are not established. Do not equate aggregate drops to voice saturation.

Add worker-owned cumulative counts and last resource ID for busy voices, invalid output length, source bounds and flash read failure. Extend existing STREAM/FINAL line (no new per-block or per-rejection UART on Core0). Core1 reports the first actual cue admission failure (ID, PAK open, entry, header read, PCM validation, immutable range). Preserve short-circuit order, PAK close, FIFO acknowledgment, atomic rejection accounting, voice count, STOP_ALL, playback gain and timing policy. No allocation, no DMA, reserve, save transaction, partition, renderer or runner profile changes. Existing host runtime test compiles actual mixer with a bounded fake mailbox/flash reader to exercise four distinct rejections and a successful completion. Physical verification pending.

Parallel #520 already migrates title/intro to the existing Core0 worker and addresses HELP/credits handoff; do not duplicate or merge that branch here. Its partial CYD capture has zero transport failures across credits/title/story; post-gameplay EXIT/HELP/LOAD and integrated CI still pending. Synchronize after #520 integration and revalidate the combined tree. P9c SAVE final backup removal ~157–158ms exceeds a four-block source reserve; attribution of the eleven P9d1 misses remains unproven, no guard relaxation or V12 transactional change. P8d existing host verifies ordinary axe crate publishes resource 5044; legacy Combat.c selects attackerWeaponId+5044 for ordinary player attacks. Do not infer the reported missing sound is publication or playback without a real witness.

Normal inverted CYD: cold credits/title; LOAD Entrance; use axe on ordinary crate, then mixed combat; two overwrites of a spare V12 slot, reload and verify, EXIT. Capture full Serial with embedded SHA, PDM-CORE0 STREAM/FINAL reason counters/last IDs, PDM-SFX DROP, AUDIOINTENT AUDIT and AUDIO-SD-WRITE. Reconcile worker reasons with aggregate (Core1 admission failures logged separately). No request to rerun FULL102 now: existing AUDIO SD GATE (1), AUDIO NATIVE (4) targeted first, then one final FULL after combined acceptance. No hardware or local PlatformIO result claimed. Issues #507/#261 remain open; #519 remains separate. No merge.



---

<a id="record-8019a624195aa0aa"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PDM_P9H_AXE_ROUTES_PENDING_CYD.md:1`

# AUDIO-PDM P9h — axe route audit (normal CYD PASS in exercised scope)

Base main 06d5562b6c83f400306922c38246d75869efb771. P9f normal inverted log platformio-device-monitor-261207-155312.log, embedded SHA 93add15475bda4354f9ed76d852c6313af70a585: 1,547,520 gameplay frames, 3224 TX, zero DMA overflow/errors/short writes/SD wait misses/reserve empty and all four worker drop reasons zero. Two mix limiter interventions, zero final clipped samples. Axe vs enemy resource 5136 published and admitted twice (intent 27 and 30, 3840 source frames each); jammed door action 113 line201 event72 commits without publishing 5044. Title cooperative overflow1 remains separate PR #520.

Desktop Combat_playerSeq: axe vs type1 enemy = 5136, otherwise 5044, priority5 even when damage/hit fails. DoomCanvas SELECT with no usable target = 5065 priority2. Native enemy normal and death-blast routes already correct; native barrel/trapped-crate cue already uses weapon resource at visible attack frame priority5. P9g adds jammed door 5044 after successful transaction, before settle. P9h makes ordinary crate axe audible even on committed no-effect, priority5, excludes already sounded trapped crates; other weapon crate policies unchanged. Restores generic no-use cue only after successful feedback present. No RNG/world/turn/memory ownership, mixer, asset or profile change. No new test profile: extend existing audio_pdm_runtime_host.py. P9g push CI 47848158422 failed frozen SDL-F27 action-body hash after earlier host tests; exact inverse added for P9g/h source deltas before older inverses, immutable historical hashes preserved.

One normal inverted CYD pass: Entrance axe vs monster, ordinary crate (including range miss if practical), jammed door, barrel/trapped crate if encountered, empty/wall SELECT; confirm 5136/5044/5065 respective cues, no duplication, door opens, clean exit. Do not claim physical acceptance until log. Existing targeted AUDIO NATIVE / AUDIO SD GATE and final FULL remain planned after parallel credits integration. No local PlatformIO claim, no merge.

## Physical acceptance — 7 December 2026

Exact embedded firmware `4e8ed66a4724eab3c3bb52056e2858a1533d023a`, normal esp-cyd-inverted, log `platformio-device-monitor-261207-161406.log` (3193 lines in local capture). User acoustic acceptance: “Ca m'a l'air clean tout ca :)”. Push CI [47850370156](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47850370156) and PR CI [47850381747](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47850381747) SUCCESS on tested SHA; SDL-F27 immutable-body oracle restored. Main verified unchanged at 06d5562b6c83f400306922c38246d75869efb771; PR #521 remains draft, no merge authorization.

Fresh Entrance after full credits/story, one POWERON_RESET, SOUND ON. Exact action / audio intent pairs:

| Route | Action seq | Intent seq | Resource / priority |
|---|---|---|---|
| Enemy hit | 84, 151 | 27, 70 | 5136 / 5 |
| Jammed door (lines 201, 413, 449) | 102, 148, 175 | 38, 63, 91 | 5044 / 5 |
| Ordinary crate BREAK_REMOVE (sprites 82, 11) | 187, 215 | 94, 102 | 5044 / 5 |
| NOTHING_TO_USE | 162, 163, 164, 165, 213 | 85, 86, 87, 88, 101 | 5065 / 2 |

All 12 have exactly one matching PDM-CORE0 CUE witness (source frames 3840/4480/2880 respectively); no duplicate publication observed. All gameplay CUE records match the published resource and sequence, but CUE is mailbox admission, not proof of worker mixing or optical/acoustic measurement of every individual sound. User listening acceptance plus Serial supports the exercised corrections. No ordinary-crate NO_EFFECT, barrel/trap or enemy miss in this capture; no physical claim for those paths. Existing host and CI coverage retained.

Gameplay FINAL: 3,281,760 submitted frames / 6837 TX, 148.83s at 22050 Hz, zero overflow/DMA errors/short writes/SD wait misses/reserve empties/final clipped samples. 99 admitted/consumed SFX, 97 played and 2 rejected; both worker busy-voice drops, last resource 5088 (first ID unknown); zero output/bounds/flash drops, zero queue overflow/cursor gaps, pending0. MixLimited13, mixOverRange5, maxGap64531us, min worker stack1984B, 3840B reserve, maxRead10513us. No voice count or policy change on this evidence. Credits FINAL 408000 frames/850 TX, zero transport/SD/drop errors and no final clipping; 135 frames, all cache blocks released, EXEC exact. Intro cooperative 216480 frames with zero overflow; title cooperative overflow1 remains separate PR #520. Both Core0 owners joined, pin released, file closed, gate OFF. Gameplay clean EXIT to MENU-READY, session off/resident empty/saveWrite=no/checkpoint unchanged. No SAVE transaction or level transition tested in this capture.

No firmware change after physical test. Scope PASS for axe route correction, remaining combined audio qualification after #520 integration: sync main, retain exact TNRs, existing AUDIO SD GATE and AUDIO NATIVE targeted runner cases then final FULL. No new flash request for axe-only scope. Issues #507/#261 not closed by this scoped acceptance.



---

<a id="record-25ceafbbd613c985"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_PICKUP_419_PENDING_CYD.md:1`

# AUDIO-PICKUP #419 — SFX d'arme original 5057 avant dialogue (PASS CYD borné)

**Issue :** [#419](https://github.com/Kharn27/DoomRPG-RE/issues/419).
**PR :** [#422](https://github.com/Kharn27/DoomRPG-RE/pull/422).
**Branche :** `agent/audio-pickup-419-modal-handoff`.
**Base exacte de main :** `d6c47f5a2906355b82329ecd21dff5ff44d09abc` (ARCH-RC24 et FIRE-VIS-P2 inclus).
**Statut : PASS CYD borné sur la version 5057 du 22 novembre 2026 ; voir l'addendum en tête.**
Le premier candidat 5060 (SHA `733d2c17fb4304fd9bc97c635b6ab97a35005861`) a passé la double CI et une lecture de log CYD, mais est **fonctionnellement incorrect** pour les armes à feu.

## Clôture matérielle de la version 5057 — **PASS CYD borné** (22 novembre 2026)

- **Vrai classic CYD**, firmware normal `esp32-cyd` candidat logiciel
  `c73081f391aea2c7392ba76db7491187b5dde9f2`; attribution fondée sur
  la branche/HEAD indiqué et le log utilisateur, aucun SHA binaire émis sur
  le port série. Log `platformio-device-monitor-261122-084424.log` :
  **1 209 lignes / 149 083 octets**, SHA256
  `bf62f2f473b360416ad74d720f40a6a5049689f5e07ffd31f12c7e84de14ec27`.
  Retour utilisateur : **« impeccable tu peux fusionner si il n'ya pas de defaut »**.
- **Axe (tile655, subtype0)** : `[PLAYERRES] COMMIT` →
  `[AUDIOINTENT] PUBLISH seq=9 resource=5060` →
  `[SFXP1] MIX id=5060 outputFrames=9702 mixed=9702` →
  `[AUDIOPICKUP] HANDOFF seq=9 id=5060 status=MIXED
  mixedBeforeModal=1 ack=1 frames=9702 refills=0 packClosed=1` →
  `[DIALOG] OPEN-STANDALONE`. Aucun nouvel allocateur SFX
  (`heapAlloc=0`).
- **Shotgun (tile659, subtype3)** : `[PLAYERRES] COMMIT
  ... action=weapon rollback=closed` →
  `[AUDIOINTENT] PUBLISH seq=17 resource=5057` →
  `[SFXP1] MIX id=5057 name=5057.wav sampleFrames=4320
  outputFrames=11907 mixed=11907 leadFrames=1024 ... heapAlloc=0` →
  `[SFXGAIN] clippedLow=0 clippedHigh=0` →
  `[AUDIOPICKUP] HANDOFF seq=17 id=5057 status=MIXED
  mixedBeforeModal=1 ack=1 frames=11907 refills=0 packClosed=1` →
  `[DIALOG] OPEN-STANDALONE`. Une seule acquisition et un seul mix
  enregistré ; **pas de 5060** sur ce pickup Shotgun. Le logger utilise
  maintenant un vrai saut de ligne ; plus de `\\n` textuel.
- **Munitions** (tiles657 et 627) : `resource=5060`, mix
  `mixed=9702/9702` sur la voie audio habituelle.
- **Contexte combiné** : MENU → LOAD V11 slot09
  `version=11 ... restored-exact` → musique `M_STALKS.wav`
  `PRESTART ready=1 failClosed=0` → 18 MOVE, 2 TURN, 4
  `DOORANIM COMPLETE`, 2 `MONSTERCOMBAT COMMIT`, 4 pickups
  (deux premières armes et deux munitions) et 2 `DIALOG CLOSE`.
  Un `[RAMBUDGET] ... advisory=HEADROOM_OK` avec
  `margin8=11976`, après ring audio `heap8=48480
  largest8=31732`, `shapeData=0x0 mediaTexels=0x0`.
  Trois témoins musicaux `[ENTRANCEMUSIC] STREAM` à environ
  10/21/31 secondes : `underflows=0`, `recoveries=0`,
  `maxSilentFrames=0` et aucun `[SFXP1/SFXP2] DROP`.
  Aucun panic, WDT ou `FAIL-HEAP` observé.
- **Limites strictes** : le log s'interrompt en jeu après ~54 secondes
  d'uptime et **ne contient pas de `[ENTRANCEMUSIC] FINAL` de cette
  dernière session ni d'`[AUDIOINTENT] AUDIT` post-LOAD** ;
  impossible d'en déduire un audit final de session ou un test de
  sortie/reset. La première Fire Ext, un doublon d'arme à feu, une
  FIFO `DEFER` et un scénario PAK absent ne sont pas exercés
  physiquement dans cette capture ; les cas de garde sont
  couverts par le test hôte. Les 0 underrun sont des témoins
  STREAM, pas un `FINAL` complet. Pas de preuve acoustique
  enregistrée indépendante du retour positif utilisateur.

### Gates, code gelé et merge

Le dernier HEAD **de code** est
`c73081f391aea2c7392ba76db7491187b5dde9f2`.
Double CI sur ce SHA : [push **SUCCESS** #44998917701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998917701)
et [PR **SUCCESS** #44998922207](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998922207),
233 étapes sans erreur chacun, quatre profils ELF.
**Après validation matérielle, seuls les fichiers documentaires changent**.
Ce PASS est **borné à la fidélité 5057/5060, la ponctualité
pré-modale et l'absence d'anomalie dans les témoins observés**.
L'utilisateur autorise explicitement la fusion ; vérifier la CI du
HEAD documentaire avant fusion, puis fermer #419 si la PR est
effectivement fusionnée.

---

## Cause réelle documentée (CYD avant #419)

Ramassage de première arme : `[PLAYERRES] WEAPON-HELP ... status=OPEN` ouvrait un
`EspNativeGameplayDialog_beginStandalone` qui maintenait le bail PAK.
L'intention `5060` était publiée **après** ce début de dialogue ; le mixeur
faisait `[SFXP2] DEFER ... pack-lease-open` jusqu'à `[DIALOG] CLOSE`.
La FIFO fonctionnait : aucun SFX perdu comptablement, mais un décalage audible
du moment du pickup.

### Validation matérielle intermédiaire et découverte (22 novembre 2026)

Log exact `platformio-device-monitor-261122-082805.log` fourni par
l'utilisateur sur la PR #422 : LOAD V11 Entrance, première Axe **tile 655**,
premier Shotgun **tile 659**. Les deux sont `[AUDIOPICKUP] HANDOFF
status=MIXED mixedBeforeModal=1 ack=1` avant `[DIALOG] OPEN-STANDALONE` ;
`SFXP1 MIX id=5060 outputFrames=9702 mixed=9702` dans les deux cas,
`underruns=0`, `AUDIOINTENT AUDIT queueOverflow=0
consumerCursorGap=0 audibleSfxDropped=0`. La latence est donc corrigée
dans ce parcours, et le joueur confirme l'entendre avant le dialogue.

**Mais la fidélité de l'identité sonore est incorrecte.** La fonction
historique `src/Entity.c::Entity_touched` (`eType=5`) fixe `sound=5060`
uniquement pour Axe (subtype 0) et Fire Extinguisher (1) ; pour les armes
à feu Shotgun (3), Chaingun (4), Super Shotgun (5), Plasma (6),
Rocket Launcher (7), BFG (8), elle fixe **`sound=5057`**, y compris
les prises de doublon. Le premier candidat #422 avait publié 5060 pour
toutes les ressources ; les 5060 du Shotgun sont une **preuve de régression
de fidélité** malgré le PASS technique de handoff.

Le correctif suivant ajoute le choix original `EspAudioPickupCue_weapon`
et ouvre le chemin PCM borné 5057 **avant** la modale, sans revenir
au SFX générique ou à la lecture PAK pendant le bail. Une nouvelle
validation complète CI + CYD est impérative.

## Changement borné

1. La transaction de pickup et son rendu de confirmation réussissent **avant**
   toute publication audio de ce nouvel embranchement. Le rollback reste
   strictement silencieux.
2. Le pickup publie **une seule intention**, choisie par le type d'objet et
   le sous-type d'arme, après succès de la transaction. `5060` reste
   le cue des objets ordinaires, munitions, Axe et Fire Ext ; `5057` est
   la sonorité originale des armes à feu, **même en doublon**. Uniquement
   si un dialogue de **première acquisition** doit s'ouvrir, le propriétaire
   reçoit `EspEntranceMusic_handoffPickupBeforeModal(sequence)`.
3. Le propriétaire audio valide la **prochaine** intention FIFO exacte
   (pas de saut ni de réordonnancement), la disponibilité PAK/flash et de la
   piste, puis l'en-tête `5057.wav` **ou** `5060.wav` (PCM16 mono 8 kHz).
   La ressource originale 5060 contient 3 520 frames source, soit **9 702**
   frames DAC à 22 050 Hz, **10 726** avec garde. La ressource originale
   5057 contient 4 320 frames source, soit **11 907** frames DAC,
   **12 931** avec garde 1 024. Les deux tiennent dans le ring
   **16 384 octets**. Les seuils réels sont **recalculés depuis le PAK**
   et non figés dans la logique.
4. Si nécessaire, au maximum **quatre** blocs de musique ADPCM sont publiés
   via le lecteur SD et ring **existants**, dans la même tâche Arduino. Puis
   `mixPendingSfxOne` mélange une seule intention, l'ACKant par son propriétaire
   habituel. Le dialogue ouvre le bail PAK **seulement ensuite**.
5. En cas de bail PAK déjà ouvert, musique absente, FIFO plus ancienne, voix
   occupée, WAV invalide, ring insuffisant ou échec SD, le handoff ne force
   aucun nouvel accès concurrent ni aucune lecture illégitime : la FIFO est
   laissée au propriétaire ordinaire après la fermeture de la modale (sauf
   fermeture complète de piste, qui applique son contrat existant de discard).
   Une lecture partielle reste un échec comptabilisé, jamais rejouée deux fois.

**Aucun** second framebuffer, cache PCM, nouveau `File`, allocation heap,
nouveau thread/timer/ISR, SDL ou runtime ZIP. `shapeData` et
`mediaTexels` doivent demeurer NULL. La cadence ambiante FIRE-VIS-P2
375 ms est hors périmètre.

## Oracle hôte et CI

`ESP32/test/audio_pickup_modal_handoff_host.py` extrait et compile **le
véritable corps C++** du handoff, plus le propriétaire FIFO
`ESP32/src/esp_native_audio_intent.c`, les vrais parsers WAV/PCM et la garde
native. Les périphériques PAK/SD/ring et le corps du mixeur préexistant sont
remplacés par de petits témoins déterministes (le mixeur normal reste couvert
par ses tests historiques). Le test vérifie la distinction exacte du
`src/Entity.c` original, la fonction C pure `EspAudioPickupCue_weapon`
(0/1 → 5060, 2..11 → 5057), les deux WAV avant modale, FIFO ancienne,
bail occupé, sons désactivés, musique absente, voix occupées, WAV corrompu,
refills bornés, les budgets **10726 / 12931**, ACK unique et non-rejeu.
La restauration inverse stricte des changements #419 est appliquée **uniquement
pour l'oracle Git historique SDL-F27**, sans réécrire ses hashes d'origine.

### Protocole vrai classic CYD / env normal `esp32-cyd`

Après **double CI SUCCESS** sur le HEAD de la PR, flasher ce HEAD normal
sur le CYD 4 MiB sans PSRAM, même microSD et PAK que les essais précédents.

- START → NEW GAME **ou** LOAD V11 Entrance avec arme encore à prendre ;
  ramasser le **Shotgun première fois** (tile observée **659**).
  À l'oreille : le cue mécanique d'arme original, immédiatement et
  **avant la fermeture du dialogue**. Logs attendus :
  `[PLAYERRES] COMMIT ...action=weapon` →
  `[AUDIOINTENT] PUBLISH ...resource=5057` →
  `[SFXP1] MIX id=5057 ...sampleFrames=4320 outputFrames=11907 mixed=11907` →
  `[AUDIOPICKUP] HANDOFF ...id=5057 status=MIXED mixedBeforeModal=1 ack=1` →
  `[DIALOG] OPEN-STANDALONE`. **Aucun 5060** pour ce pickup Shotgun.
- Vérifier le premier ramassage de la **Hache** (observée tile **655**)
  et du **Fire Ext** (tile **643** si parcours identique) : cue **5060**
  toujours pré-modal. Tester un pickup de munitions : cue **5060**.
  Si possible essayer une acquisition d'arme à feu déjà possédée :
  **5057** sans nouveau dialogue. Vérifier zéro doublon sonore,
  dialogues lisibles, mutation de pickup unique.
- Tester l'absence/le refus d'un WAV ou de musique en regardant le statut
  `DEFER` ; aucune lecture PAK concurrente ni crash. Une cible volontairement
  indisponible est hors du PASS acoustique principal.
- Faire un gameplay/combat/portes, EXIT → MENU → LOAD V11 si accessible.
  Consigner `AUDIOINTENT AUDIT queueOverflow/consumerCursorGap/
  audibleSfxDropped`, `ENTRANCEMUSIC FINAL underruns/recoveries`,
  `RAMBUDGET HEADROOM_OK`, `RESIDENTRESET empty=1`,
  `shapeData=0x0 mediaTexels=0x0`, absence WDT/panic.
- Fournir le **log Serial complet et le ressenti audio**. Le SHA firmware
  n'étant pas historiquement sérialisé, l'attribution reste fondée sur la
  branche/HEAD annoncés et non sur une preuve cryptographique du binaire.

**Gates de fusion :** double CI finale + PASS du vrai CYD + code gelé
post-test + addendum documentaire (docs-only) + accord explicite de merge.



---

<a id="record-c664240a229027e0"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md:1`

# AUDIO-R1 — DAC GPIO26 : R1l, PASS transport et gameplay concurrent sur CYD (musique PENDING)

**Issue :** [#261](https://github.com/Kharn27/DoomRPG-RE/issues/261). **Base exacte :** `839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1` (vrai main du 15 novembre 2026). Branche : `agent/esp32-audio-r1-gpio26-pcm-analog`.

## Frontière

- Un probe one-shot **sur le firmware normal `esp32-cyd`**, après activation effective de la première session de gameplay ; l'intro/menu et `EspNativeAudioIntent` restent silencieux et inchangés.
- I2S0 master/DAC intégré : PCM 16 kHz, transport **deux slots 16 bits par frame**, APLL obligatoire. **Seul le DAC2 GPIO26** est activé (le nom IDF est `I2S_DAC_CHANNEL_LEFT_EN`), **aucun appel `i2s_set_pin(NULL)`** pour éviter DAC1/GPIO25, qui pilote l'horloge tactile logicielle XPT2046.
- Buffers bornés : 4 × 160 frames DMA dans le pilote, 160 × 2 × 16 bits = **640 octets** sur la pile de la tâche audio core0 de 3072 octets. Table sinus 256 octets read-only. Aucune lecture SD/PAK, aucun mutex concurrent ou bloc WAV pendant R1 ; **le futur streaming SD n'est pas testé**.
- Le DAC reste coupé pendant 8 blocs de warm-up + 80 blocs de mesure de la **cadence réelle de vidange DMA**. Garde [15000, 17000] Hz, échec **fail-closed** ; évite la régression de cadence ~5,5× du précédent prototype.
- Séquence actuelle **R1c**, en reprenant la calibration de **la nouvelle carte** plutôt que les minimas hérités du CYD à réseau de résistances incorrect : **3 s DAC OFF**, **3 s DAC midpoint 0x8000**, **3 s 440 Hz ±8**, **1 s midpoint**, **3 s ±32**, **1 s midpoint**, **3 s ±80**, **2 s midpoint**, **3 s DAC OFF** tout en maintenant le DMA actif puis shutdown. Fondus 200 ms, plafond 80/127 (~63 %) du DAC pleine échelle pour ce jalon seulement ; aucun gain analogique ou réglage persistant. Les premières expériences R1/R1b (±4/8 puis ±4/12/24) avaient un niveau de sécurité très bas et **ne constituent pas la référence de volume optimale du nouveau circuit**.
- Probe limité à la **première session** du boot. Quitter gameplay demande un arrêt audio asynchrone (la tâche coupe le DAC). Pas d'option persistante ou nouveau fichier sur SD.
- Préflight avant installation : heap8 ≥61440B, largest8 ≥24576B, DMA ≥32768B, largestDMA ≥16384B. Après installation et avant création tâche : heap8 ≥49152B, largest8 ≥16384B, DMA ≥16384B, largestDMA ≥8192B. Le probe saute au lieu d'amoindrir le moteur de jeu si l'une des marges manque.

## Tests attendus

1. `cd ESP32 && pio run -e esp32-cyd -t upload -t monitor` sur la **nouvelle CYD** avec HP 8 Ω, **volume prudent, haut-parleur éloigné de l'oreille**. Rien à copier dans `/doomrpg/music/` : les fichiers musicaux ne sont pas utilisés pour R1.
2. Démarrer START/intro/Entrance. Le probe démarre seulement quand `ENGINESESSION` est réellement actif. Pendant les 15 secondes de mesure/écoute, bouger, tourner et utiliser le tactile pour vérifier l'absence d'interférence.
3. Envoyer le log Serial depuis boot et le ressenti séparé sur les étapes `DAC-OFF` initial, `MIDPOINT-GPIO26`, `SINE-440Hz-PEAK8`, `MIDPOINT-GAP-8-32`, `SINE-440Hz-PEAK32`, `MIDPOINT-GAP-32-80`, `SINE-440Hz-PEAK80`, `MIDPOINT-TAIL`, `DAC-OFF-TAIL` : **le grésillement existe-t-il DAC OFF, DAC au point neutre, ou seulement pendant la sinusoïde ?** Arrêter le test si le son est agressif ou saturé.
4. Vérifier les lignes `[AUDIOR1] PREFLIGHT/START/STAGE/PULSE`, cadence réelle proche de 16000, `errors=0`, `DONE` final, `[ALIVE]`, pas de reboot/WDT/panic, puis gameplay, EXIT et retour menu, maintien shapeData/mediaTexels NULL.

**PASS logiciel n'implique pas PASS analogique.** Aucun résultat acoustique ni budget final n'est encore déclaré. Ne pas fusionner cette branche avant retour utilisateur et permission explicite. En cas de PASS, documenter les preuves matérielles ensuite (Markdown only).

## Retour CYD initial R1 (15 novembre 2026) — PASS numérique seulement

- Serial fourni directement par l'utilisateur : `measuredHz=16001` (16 kHz attendu), `writes=1388`, `errors=0`, `code=0`, `STAGE DONE` ; gameplay Entrance actif, pas de WDT/panic dans l'extrait et `shapeData=mediaTexels=0` au ready.
- RAM `[AUDIOR1]` : avant 84976 B heap8 / 61428 B largest8 ; tâche démarrée 78292 B ; après shutdown 84936 B : **40 B en dessous du préflight**, delta observé, pas une affirmation de fuite permanente.
- Retour d'écoute réel : tonalité entendue ; **légers grésillements parasites entre phases** et **contraste subjectif faible entre ±4 et ±8**. L'origine du grésillement **reste inconnue** (DAC gate/transitoires/quantification/ampli), ne pas l'attribuer au DMA avec le seul log.
- Conclusion stricte : transport numérique I²S + DAC GPIO26 **validé**, qualité analogique / volume / absence de parasites **non validés**. La version R1b revoit uniquement les paliers et les fondus pour distinguer cause et comportement ; nouveau retour matériel requis. **Ne pas merger.**

## Retour réel HP 8 Ω sur R1b / décision R1c (15 novembre 2026)

- L'utilisateur confirme que les parasites enregistrés dans sa vidéo **proviennent réellement du haut-parleur** et non du micro du téléphone. Le premier petit HP ovale livré avec ESP32-S3 n'a pas d'impédance connue.
- Remplacement par le **HP connu 8 Ω** sur R1b : tonalité **beaucoup plus faible**, grésillements à **niveau similaire** ; parasites donc relativement plus saillants. **Pas de mesure instrumentée du bruit** et **aucune preuve d'identité de niveau absolu** ; ne pas conclure trop vite à une cause électrique unique.
- Point important de l'utilisateur : les niveaux DAC ±4/8 puis ±4/12/24 avaient été choisis par prudence pour **l'ancien CYD avec mauvais réseau R7/R8 à 0 Ω** ; ce paramétrage ne doit pas être reconduit par inertie pour le **nouveau CYD au réseau apparent 47k/22k/47k/4.7k**. La R1c réévalue l'amplitude et isole DAC-OFF/midpoint : traitement **diagnostique** et non preuve de qualité analogique.
- Pour interpréter R1c : bruit en DAC OFF et midpoint suggère amplification/bruit/power hors signal utile mais ne prouve pas l'origine ; bruit uniquement en mode DAC ON ou corrélé aux touches implique une autre piste. Un test acoustique en aveugle du log n'est pas suffisant. Périmètre CI **software seulement**, **test réel R1c à venir** ; ne pas fusionner.

## AUDIO-R1d : bruit présent uniquement pendant les sinusoïdes (15 novembre 2026)

- **Observation discriminante R1c fournie par l'utilisateur** : les grésillements sont **audibles uniquement pendant les tonalités 440 Hz** ; les périodes DAC OFF et MIDPOINT (DAC ON à 0x8000) n'ont pas de parasite audible comparable. Ceci exclut l'hypothèse d'un simple bruit de fond permanent dans ces conditions, **mais ne distingue pas encore** quantification 8 bits, non-linéarité analogique, I²S underrun non observé, saturation ou autres phénomènes corrélés au signal. R1c à ±8/32/80 est légèrement plus fort, mais toujours grésillant avec HP 8 Ω.
- **R1d** : contrôle strict même DAC2/GPIO26, I²S0+APLL 16 kHz, gains/ram/gpio25 identiques ; premier A/B 440 Hz à ±64 codes DAC, ancien générateur LUT+troncature **BASE** 3 s, séparé par 1 s midpoint, puis **SHAPED** 3 s au **même niveau et fréquence**, interpolation linéaire Q16 de la table 256 + rétroaction d'erreur de quantification 1er ordre, aucun flottant/dither pseudo-aléatoire. Second A/B identique à 220 Hz pour contrôler l'effet de la fréquence. Fondus 200 ms. Fenêtres DAC-OFF 3 s initiale/finale, DAC midpoint 2 s en début/fin ; indépendamment de la musique, pas de lecture SD/PAK.
- **Limite** : ce générateur ne change pas la résolution physique du DAC 8 bits et peut ne pas améliorer les grésillements. S'il ne change rien, rechercher principalement autre défaut analogique/synchronisation ; un rendu audible amélioré suggérerait une composante due à la forme/quantification du signal, **sans prouver** que la cause est unique. Les 16 kHz sont la cadence de production, pas une mesure de qualité analogique. **CI et nouveau test réel R1d requis. Ne pas fusionner.**

## AUDIO-R1e — retour subjectif déterministe R1d, sans test numérique inventé

- **Observation utilisateur :** les grésillements sont perçus comme *intégrés au son* et se reproduisent **au même moment relatif à chaque tonalité de trois secondes**, typiquement vers **1 seconde**, plutôt qu'aléatoires. Ceci reste une mesure à l'oreille, pas encore une analyse spectrale horodatée.
- **Relecture code R1d :** aucun branchement spécifique ni mutation du signal à 1 seconde dans `playStage` : uniquement fondus 200 ms en début/fin, incrément de phase et 160 frames par bloc. Le pilote utilisait `i2s_write` en boucle sans queue d'événements. Le témoin `errors=0` ne pouvait pas prouver l'absence de tous les underruns, et les `AUDIOR1 STAGE/PULSE` étaient imprimés pendant la lecture.
- **R1e** conserve sans modification la sinusoïde, les amplitudes ±64, les 4 séquences 440/220 Hz BASE/SHAPED de 3 secondes, les silences, le profil 16kHz APLL GPIO26, les fondus 200 ms et les gardes RAM. **Seuls les diagnostics évoluent** : aucune impression AUDIOR1 pendant le streaming (sauf START avant tâche), **queue I²S de 8 événements** observant DMA_ERROR / TX_Q_OVF / TX_DONE (TX_Q_OVF est un **débordement de la queue d'événements, pas un underrun PCM**), horodatage au début de chaque phase, max durée de génération bloc 160 frames, max pause producteur entre écritures, position frame correspondante, compte de pauses >15ms. Le compte rendu est imprimé **une fois après l'arrêt du DAC**, afin de réduire les interventions concurrentes pendant le son. Aucun accès SD, nouvel asset, allocation mutable map-wide, ou tâche supplémentaire.
- **Interprétation** : si disparition du défaut sans modification PCM, la télémétrie série concurrente devient suspecte. Si persistance, lire les maxFill/maxProducerGap et indices de frame autour de 16000 (≈1s), puis distinguer synthèse et analogique. Une queue DMA sans erreur et aucun gap anormal ne prouvent pas que le DAC analogique est parfait. **Test acoustique R1e réel et nouveau Serial requis ; aucun PASS analogique, ne pas fusionner.**

## Retour CYD R1e réel et suite R1f (15 novembre 2026)

- Serial normal `platformio-device-monitor-261115-173849.log` : une entrée Entrance `shapeData=mediaTexels=0`, `[AUDIOR1] FINAL stage=DONE measuredHz=16000 writes=2588 errors=0 frames=400000 code=0 dmaErrorEvents=0 txQueueOverflowEvents=0 txDoneEvents=2588`. Les 11 phases ont `gapsOver15ms=0`. Max `maxProducerGapUs` **5 µs** (DAC OFF), **1 µs** dans tous les tons ; pire `maxFillUs=653` µs (440Hz SHAPED, `fillAtFrame=1440` soit **90 ms** après le début, pas 1 s) ; `maxWriteUs` de l'ordre de **10 ms**, correspondant au bloc de 160 frames à 16 kHz. RAM heap8 avant tâche 84512 B, pendant 77664 B, après 84472 B (**delta -40 B**) ; `largest8=61428` B et `HEADROOM_OK`. Aucune longue pause observée ; une défaillance analogique ou une anomalie audio plus subtile reste possible.
- Retour d'écoute réel HP 8 Ω : **grésillement au début et environ 1 seconde après** sur les premiers clips de 3 s, probablement répétitif ; dernier clip (220Hz SHAPED) **plus faible et moins grésillant**. Les variations fréquence+quantizer rendent cette dernière comparaison non isolée. On ne dispose pas d'une prise de son instrumentée, ni d'un décompte exact des intervalles.
- **R1f** garde `i2s_write` et APLL 16kHz, DMA4x160, GPIO26-only, GPIO25 tactile, telemetry différée, toutes les marges RAM et fondus de 200 ms. Remplace les quatre clips courts BASE/SHAPED par **440 Hz BASE pendant 8 s** + **2 s midpoint** + **220 Hz BASE pendant 8 s**, mêmes amplitude ±64 codes, générateur `EspAudioR1Pcm_word` identique et aucune musique SD ; DAC-OFF 3 s au début/à la fin, midpoint 2 s autour, total nominal **28 s après calibration d'horloge**. Ne change ni amplification analogique ni fréquence de DAC 16 kHz. Les logs R1f `TIMING` gardent les maxima par clip et ne constituent pas une mesure du nombre de clics acoustiques.
- **But du test** : sur chaque clip 8 s, écouter s'il y a des grésillements à 0,1,2,3... secondes et s'ils persistent de la même manière sur 220 Hz, à génération et niveau numériques inchangés. La répétition éventuelle oriente le diagnostic mais ne désigne pas seule le matériel. **CI puis test réel requis, analogique non validé, pas de fusion.**

## AUDIO-R1f — retour CYD 15 novembre 2026 / discrimination périodique

- Log **`platformio-device-monitor-261115-175243.log`**, normal `esp32-cyd`, nouveau CYD avec HP 8 Ω : `[AUDIOR1] FINAL stage=DONE measuredHz=16002 writes=2888 errors=0 frames=448000 code=0 dmaErrorEvents=0 txQueueOverflowEvents=0 txDoneEvents=2888`. Pour 440Hz-BASE-HOLD8S : `startMs=17367 maxFillUs=345 fillAtFrame=84800 maxProducerGapUs=1 gapAtFrame=160 gapsOver15ms=0 maxWriteUs=10240` ; pour 220Hz-BASE-HOLD8S : `startMs=27367 maxFillUs=342 fillAtFrame=62880 maxProducerGapUs=2 gapAtFrame=4160 gapsOver15ms=0 maxWriteUs=10207`. Le premier plus gros fill 440 est à 84800/16000 = **5,30 s**, pas à 1,5 s. Pas de reboot ni WDT dans le log, 1 START/1 DONE. Heap8 84624→77776→84584 B (delta -40 B), largest8 61428 B constant, shapeData/mediaTexels NULL.
- **Observation de l'utilisateur à l'oreille :** grésillement **parfaitement régulier**, environ toutes les **1,5 secondes**, donne l'impression d'un « réarmement » du son. Cette périodicité n'est pas mesurée électroniquement. **Le code R1f ne redéclenche pas le son** : `state.attempted` reste vrai, `playStage` déroule 8s sans point de mutation périodique, `printHeartbeat` du main à 5s, pas 1,5s. I²S écrit sans interruption longue mesurée. On ne peut cependant pas exclure une perturbation analogique liée aux activités concurrents ni une protection/amplification cyclique.

## AUDIO-R1g — prochaine frontière : avant tout jeu (non validée matériellement)

- **Même firmware normal `esp32-cyd`**, mais **probe temporairement déplacé en tout début de `setup()` après Serial et info SoC, avant `input.begin()`, TFT, SD, PAK et moteurs Doom**. Le démarrage du jeu est donc volontairement retardé d'environ **19 s + préflight DMA** ; l'écran reste noir pendant le test. Le vrai menu/jeu se lance ensuite normalement, sans second test audio grâce au one-shot.
- **Signal de référence inchangé** : `I2S0/APLL` 16000 Hz, DAC2 GPIO26 seul, 4×160 buffers, `EspAudioR1Pcm_word` BASE, amplitude ±64, 8s **440 Hz** avec fade 200ms ; mêmes séquences 3s DAC OFF, 2s midpoint avant, 2s midpoint et 3s DAC OFF après ; pas de lecture de la musique SD, pas de jeu en arrière-plan. La 220Hz R1f est supprimée uniquement dans ce probe boot isolé.
- Tâche audio core0 terminée et pilote **désinstallé** avant initialisation du jeu ; attente seulement sur le chemin boot (main Arduino core1, yield 10ms), publication des logs audio `FINAL/TIMING` après libération. Aucune attente/polling nouveau dans le chemin du rendu/gameplay. Même préflight mémoire fail-closed. `START trigger=COLD-BOOT`, `COLD_BOOT BEGIN/END`, et normalement `[READY]` plus tard prouveront l'ordre réel.
- **Interprétation** : si grésillement 1,5s existe même en `COLD-BOOT`, ce n'est pas une boucle du moteur ou des services SD/TFT. Cela **ne prouve pas** si la cause restante est le DAC interne, le pilote I²S, le circuit d'amplification ou l'alimentation. Si absent, investiguer les tâches et charges présentes uniquement après démarrage du jeu. Le prochain test matériel **R1g** décidera ; aucune fusion/PASS analogique.

## AUDIO-R1g — retour CYD / décision R1h (15 novembre 2026)

- **L'utilisateur confirme « oui pareil »** après le test R1g du 440 Hz **avant TFT, SD et Doom** : le grésillement périodique (~1,5 s ressenti sur R1f) est **toujours présent**. Aucune capture Serial R1g n'a été fournie à ce stade : ne **pas inventer** cadence, RAM, erreurs ou `DONE` spécifiques à R1g. Le retour acoustique constitue une preuve que le défaut ne dépend pas directement des services TFT/SD/gameplay démarrés plus tard.
- Relecture ESP-IDF 4.4 : le DAC2 GPIO26 supporte un **générateur de cosinus matériel** indépendant du producteur PCM/I²S/DMA : `dac_cw_generator_config`, `dac_cw_generator_enable/disable`, `DAC_CHANNEL_2`. API : https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32/api-reference/peripherals/dac.html. Cela permet une comparaison de la **même fréquence** sans la chaîne I²S/DMA ; la puissance réelle ne sera pas mesurée et pourra différer légèrement, même si `DAC_CW_SCALE_2` devrait produire une amplitude d'ordre ±64 codes de DAC.
- **R1h expérimental**, toujours firmware normal : deux phases distinctes au **cold boot**. D'abord le précédent test R1g 440 Hz BASE **8 secondes via I²S/APLL/DMA**, avec son `COLD_BOOT END` après libération totale du pilote ; ensuite **2 s midpoint DAC direct → 8 s cosinus matériel 440 Hz `DAC_CW_SCALE_2` / phase0 / offset0 → 2 s midpoint / DAC OFF**, puis reprise du démarrage TFT/SD/Doom. Pas de génération de PCM, I²S, tâche audio, DMA ou IRQ dans la seconde phase ; **DAC2 GPIO26 uniquement, GPIO25 tactile jamais activé**, nettoyage fail-closed.
- **Prévoir écran noir** durant les deux diagnostics (≈30 secondes ou plus) : c'est volontaire, pas une panne TFT. Les débuts/fins des tons peuvent avoir un clic de commutation : **écouter surtout si les parasites continuent périodiquement au milieu des 8 secondes**. Ne pas confondre `[AUDIOCW] END result=PASS-TRANSPORT` avec un PASS de qualité analogique.
- **Interprétation** : si R1g I²S grésille et R1h cosinus matériel est propre, investiguer en priorité pilotage I²S/DAC, transport des slots, table/quantification et alimentation DMA ; si les deux grésillent de façon semblable, investiguer DAC analogique, circuit ampli SC8002B, HP et alimentation, sans conclure formellement à une cause unique. Ce test ne mesure pas l'impédance, la tension ou le courant. Pas d'accès musique/SD. **CI puis test CYD encore requis**, ne pas merger.

## AUDIO-R1h — PASS acoustique cosinus matériel / nouveau diagnostic R1i (15 novembre 2026)

- **Retour utilisateur du vrai CYD avec HP 8 Ω** : le **premier son 440 Hz I²S/APLL reste grésillant périodiquement**, tandis que le **second 440 Hz cosinus matériel** est **propre pendant toute la lecture** ; seul un léger grésillement à l'amorçage est audible. Le caractère intermittent pendant la lecture est donc **spécifique au chemin I²S/PCM/horloge/commande DAC** dans les conditions de l'essai, pas à un bruit de fond permanent du HP ou à l'impossibilité de reproduire une tonalité propre sur le même DAC GPIO26. La fréquence/amplitude exactes CW ne sont pas instrumentées ; aucune cause unique encore prouvée.
- **Log réel R1h fourni** : `[AUDIOR1] FINAL stage=DONE measuredHz=16000 writes=1888 errors=0 frames=288000 code=0 heap8=217872 largest8=110580 dma=217872 dmaErrorEvents=0 txQueueOverflowEvents=0 txDoneEvents=1888`. Écriture 16 kHz stable, `gapsOver15ms=0` à toutes les étapes ; 440 Hz 8 s `maxFillUs=35 fillAtFrame=124800 maxProducerGapUs=0 maxWriteUs=9968`. `[AUDIOCW] END result=PASS-TRANSPORT code=0 failAt=none oscillator=OFF dacPad=OFF`. SD, PAK et gameplay démarrent normalement après le probe ; PSRAM 0, heap initial 218000 B.
- **R1i (une variable seulement)** : conserve la séquence R1h avant écran/SD/jeu, le même PCM 440Hz BASE 8 s à ±64, le même I²S0 stéréo 2×16, le même DMA 4×160, 200 ms de fades, DAC2/GPIO26-only, GPIO25 tactile intact, et cosinus matériel témoin ensuite. **Seule différence du premier segment : `i2s_config_t.use_apll = false` au lieu de `true`**, choisissant l'horloge normale PLL_D2 au lieu de l'APLL. Le témoin de cadence vérifie toujours 15–17 kHz **avant d'activer le DAC** et fail-closed sinon. Pas de musique SD ni travail gameplay pendant les sons. Écran noir pendant les deux tests au démarrage, attendu.
- **Décision** : si 440Hz I²S PLL_D2 devient propre, soupçonner l'horloge APLL/configuration I²S, sans déclarer automatiquement la sortie musicale prête ; si l'I²S grésille toujours et CW reste propre, tester séparément le chemin format/DMA/DAC. **CI et test R1i matériel requis. Aucune fusion, pas encore de PASS PCM analogique.**

## AUDIO-R1i — retour matériel réel et décision R1j (15 novembre 2026)

- **Log utilisateur `platformio-device-monitor-261115-192942.log` (R1i)**, carte classic CYD et HP 8 Ω, boot unique : `[AUDIOR1] START ... apll=0 clock=PLL_D2 ... calibration=R1i`, puis `[AUDIOR1] FINAL stage=FAIL-CLOSED measuredHz=88494 writes=88 errors=1 frames=0 code=4 dmaErrorEvents=0 txDoneEvents=88`. La **cadence de vidange DMA** est de **88494 Hz pour 16000 Hz demandés** ; le témoin fail-closed a **empêché toute tonalité PCM**, correctement avant activation DAC. Cette mesure n'est pas un test négatif de *qualité sonore* à 16 kHz en PLL_D2 puisque le son n'a pas été joué.
- Ensuite `[AUDIOCW] ... TONE-ARM freq=440Hz ... END result=PASS-TRANSPORT code=0`, puis menu Doom, SD montée et PAK 241 ressources. **Observation utilisateur : « J'ai entendu qu'un seul son et il ne grésillait pas »**. Interprétation confirmée : il a entendu uniquement le cosinus matériel de référence ; **pas de preuve** d'une amélioration du transport PCM. La marge heap8 avant audio est 217900 B, post-I2S 217872 B ; PSRAM 0. Le FAIL-CLOSED ne représente pas un échec de démarrage du jeu.
- **R1j expérimental** : utiliser l'API ESP-IDF 4.4 documentée `i2s_set_clk(I2S_NUM_0, 16000, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_STEREO)` **après** installation du driver I²S0 avec `use_apll=false`, et relever `i2s_get_clk` avant/après sans considérer ce getter comme preuve de débit réel. **Garde indépendante inchangée** : 80 blocs de 160 frames après warmup, mesure physique de vidange DMA entre 15 et 17 kHz **avant toute activation du DAC2** ; sinon `FAIL-CLOSED`. Si `i2s_set_clk` échoue, désinstallation I²S et erreur spécifique `kErrorClockConfigure=9`. Même 440Hz BASE 8 s ±64, GPIO26 seul, GPIO25 touch intact, même DMA 4×160, enveloppe 200 ms, puis référence cosinus matériel propre pendant 8s ; toujours avant TFT/SD/gameplay. Pas de relecture WAV ni de streaming SD.
- **But R1j** : déterminer si le reclocking explicite corrige la cadence anormale sous PLL_D2 ; **seulement si oui**, juger à l'oreille si les crépitements I²S 1,5 s subsistent. Si encore 88kHz, poursuivre recherche des diviseurs I²S sans supprimer la garde cadence. **CI et CYD R1j à tester ; aucun PASS PCM analogique ni fusion.**

## AUDIO-R1j — deuxième rejet de l'horloge PLL_D2 / nouveau protocole R1k (15 novembre 2026)

- **Log réel utilisateur R1j** : `[AUDIOR1] RECLOCK result=OK source=PLL_D2 requestedHz=16000 beforeHz=16000 afterHz=16000` ; `[AUDIOR1] FINAL stage=FAIL-CLOSED measuredHz=88495 writes=88 errors=1 frames=0 code=4 dmaErrorEvents=0 txQueueOverflowEvents=3 txDoneEvents=90`. Le getter IDF indique la fréquence programmée, **pas la véritable vidange des DMA** ; l'appel explicite `i2s_set_clk` n'a pas corrigé la cadence PLL_D2 erronée dans ce mode. **Aucun son PCM émis**, seul `AUDIOCW TONE-ARM 440Hz` a été audible, propre. Les 3 `TX_Q_OVF` signifient seulement débordement de **queue de diagnostic**, ne sont pas des preuves d'underrun PCM. R1j est **numériquement FAIL-CLOSED**, le comportement analogique sous PLL_D2 reste inconnu.
- **Décision** : ne plus flasher de variantes PLL_D2 hypothétiques. **Restaurer APLL** : APLL donne exactement 16000 Hz en R1h, mais le son PCM I²S a les grésillements 1,5s. Son témoin CW matériel, sans I²S, reste acoustiquement propre sur le même GPIO26+SC8002B+HP8Ω.
- **R1k, probe de séparation I²S / PCM** : au coldboot, **trois témoins successifs** de même fréquence nominale 440 Hz. (1) 8s PCM I²S/APLL à ±64, connu grésillant ; (2) 8s **PCM timer group 1/timer 1** sur **DAC2 direct GPIO26** sans I²S ni DMA (sinus 400 octets précomputés en **DRAM** depuis le même `EspAudioR1Pcm_dacCode`, timer APB/2=40MHz / 2500=16000Hz, écriture RTC PAD DAC2 dans ISR **IRAM**, aucune allocation audio/map-wide ni lecture Flash dans ISR), ±64, fade200ms ; (3) 8s cosinus matériel CW déjà propre. Aucun de ces probes ne se déroule en même temps, lancement après un seul coldboot avant TFT/SD/gameplay ; écran noir prolongé **~45 secondes** (préflight et gaps inclus) puis jeu normal. Séquence one-shot et nettoyage complet, HP8Ω inchangé.
- **Sécurité R1k** : **préflight timer ISR de 1s avec DAC OFF** en mesurant les interruptions, refus si hors 15–17kHz ; pour PCM timer, 128000 échantillons exactement, arrêt de timer et DAC avant le témoin CW, dernière enveloppe ramène le signal au midpoint. GPIO25/tactile jamais activé. Les logs `[AUDIOTIMER] CLOCK/TONE-ARM/END` prouvent cadence comptée + état transport, **pas la qualité audio ni toute la distribution des jitters ISR**. L'usage futur en gameplay exigera une analyse RAM/CPU/IRQ et de la robustesse flash/SD distincte. Si timer est propre pendant 8s contrairement à I²S, un pipeline PCM sans I²S est une piste viable ; s'il craque aussi tandis que CW est propre, cela désigne plutôt la mise à jour échantillon par échantillon ou la chaîne DAC et ne prouve pas une cause unique. **R1k CI et écoute matérielle requises, aucune fusion.**

## AUDIO-R1k — validation réelle CYD : PASS acoustique **seulement au coldboot** (15 novembre 2026)

- **Firmware normal `esp32-cyd`**, 4 MB flash, PSRAM **0**, HP connu 8 Ω. Compilation PlatformIO : RAM statique **81616 B** (24,9 % de 327680), flash **887609 B** (67,7 % de la partition 1310720). Le log du boot utilisateur couvre les trois probes R1k et le menu de démarrage, et se termine à `[ALIVE] uptime=42414` sans panic, crash ou WDT visible. Cette preuve n'est **pas** un test d'endurance.
- **Écoute utilisateur, décisive** : « Le premiere crache toute les X secondes, les deux autres pas de probleme ». **Premier** son 440Hz I²S/APLL : grésillement périodique inchangé. **Deuxième** son 440Hz PCM direct timer → DAC2 GPIO26 : **son propre pendant les 8 secondes**. **Troisième** son 440Hz générateur cosinus DAC matériel : son propre. Même HP/carte/amplification durant les trois séquences ; pas de jugement sur la qualité d'une musique complète.
- **I²S/APLL diagnostic** : `[AUDIOR1] FINAL stage=DONE measuredHz=16000 writes=1888 errors=0 frames=288000 code=0 heap8=217432 largest8=110580 dma=217432 dmaErrorEvents=0 txQueueOverflowEvents=0 txDoneEvents=1888`. Le clip 440Hz indique `maxFillUs=35 maxProducerGapUs=1 gapsOver15ms=0 maxWriteUs=9968`. Pas de preuve de underrun DMA classique malgré les défauts auditifs ; ce chemin **n'a pas** le PASS acoustique.
- **Timer PCM indépendant d'I²S** : `[AUDIOTIMER] CLOCK measuredHz=15838 frames=16000 elapsedUs=1010168 bounds=15000..17000 dac=OFF` puis `[AUDIOTIMER] END result=PASS-TRANSPORT reason=none code=0 measuredHz=15838 playedFrames=128000 toneElapsedUs=8009889 timer=OFF dacPad=OFF`. La mesure `CLOCK` repose sur un polling FreeRTOS toutes les 10 ms, qui **surestime le temps écoulé** ; les 128000 frames en 8,009889s donnent ≈**15980 Hz observés côté tâche**. Ni l'une ni l'autre n'est une mesure de jitter/latence **par ISR**. Son PCM **propre matériellement pour cette séquence isolée**, avec amortissement 200 ms.
- **Cosinus matériel indépendant** : `[AUDIOCW] TONE-ARM freq=440Hz ... durationMs=8000` ; `[AUDIOCW] END result=PASS-TRANSPORT code=0 failAt=none oscillator=OFF dacPad=OFF` ; **propre à l'écoute**.
- **Mémoire et reprise du jeu** : préflight R1k `heap8=217460 largest8=110580`, après arrêt I²S `heap8=217432` (delta −28 B observé dans le chemin isolé, **pas** preuve d'une fuite persistante), autres probes libérés puis `[TFT] Ready`, `[SD] Mounted, size=240 MiB`, `[DATA] Native PAK indexed, entries=241`, `[MAINBOOT] READY`, `[ALIVE] ... heap8=125240 largest8=86004`. Touch et gameplay **non testés pendant la lecture timer** puisqu'elle précède volontairement leur initialisation.
- **Bilan sans surinterprétation** : le DAC2 GPIO26 + ampli + HP reproduit **de vrais échantillons PCM propres sans I²S**, via écriture DAC directe déclenchée par timer matériel. Cela isole un comportement dégradé dans le chemin I²S utilisé, et **ne prouve pas à lui seul l'origine exacte** (framing, registres DAC, bus DMA, ISR, etc.). **PASS R1k = transport timer 8 s et acoustique coldboot uniquement**. Ce firmware temporaire lance encore trois essais avant l'écran : **non merge-ready**. Prochaine frontière : essais de cadence ISR/jitter, charge CPU/RAM et réactivité gameplay/SD en parallèle d'un backend timer borné, puis seulement une future lecture SD/WAV/ADPCM. Conserver GPIO25 tactile, garder `shapeData`/`mediaTexels` sans allocations map-wide, audio fail-closed, aucune fusion sans approbation.

## AUDIO-R1l — plan du test gameplay (test réel PASS, voir résultats ci-dessous)

- **Suite exacte du PASS R1k en coldboot**, sur la même PR expérimentale. **Supprime les trois appels sonores avant TFT/SD** dans le `main.cpp` du firmware, et supprime l'activation I²S au premier gameplay. Le jeu démarre désormais à vitesse normale ; uniquement **à la première vraie session gameplay** (Entrance, `EspNativeGameplaySession_isActive()`), démarrer **sans bloquer la boucle** un timer TG1/T1 DAC2/GPIO26.
- **Préflight fail-closed en gameplay** : heap8 ≥61440, largest8 ≥24576 avant init ; ≥49152/16384 après init ; 1 s d'interruptions timer **DAC OFF**, compteur physique à cadence nominale 16kHz, garde 15–17 kHz. Ensuite **440 Hz BASE × 8 secondes, ±64 codes, fondu 200 ms**, par la même table 400 octets DRAM et ISR IRAM que R1k, sans musique, I²S, DMA, SD ou backend WAV.
- **Découplage permanent** : `EspAudioR1_timerTryStartInGameplay()` retourne immédiatement au gameplay après démarrage ; `EspAudioR1_timerService(gameplayActive)` est appelée à chaque boucle (~5 ms). Aucun `vTaskDelay` ni attente du son dans ces deux fonctions. Sortie de session → STOPPED + nettoyage timer/DAC, jamais de rejouage du probe. Timer ne touche ni GPIO25 horloge XPT2046, ni SPI/TFT ou SD ; vérifier que l'IRQ 16kHz pendant écran/SD reste réellement supportable.
- **Nouveaux témoins ISR** (core courant à 240 MHz) : plus long écart entre ISR en cycles, frame, nombre d'écarts >30000 cycles (125 µs = deux périodes 16kHz), plus long coût ISR, consommation heap8 avant/après et `PASS-TRANSPORT` ou `FAIL-CLOSED`. Ces métriques n'impliquent **pas** une audition propre. À tester en bougeant/tournant, ouvrant menus et sollicitant le tactile pendant les 8 s, puis EXIT vers menu ; vérifier les logs `[AUDIOR1L]` ainsi que reset mémoire/rendu/UI et absence WDT. **Pas de WAV/ADPCM/music/SD à ce stade**, aucune fusion avant PASS CYD.

## AUDIO-R1l — retour matériel : **PASS transport + réactivité gameplay concurrente** (15 novembre 2026)

- **Firmware vraiment testé** : branche `agent/esp32-audio-r1-gpio26-pcm-analog`, commit source+tests `9bdb8593427e0f788d7af2708616b69f9a40edf3`, firmware normal `esp32-cyd` sur classic CYD **sans PSRAM**, HP **8 Ω**. CI [push #43756187066](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43756187066) **SUCCESS 167/167**. L'utilisateur rapporte : **« Ca marche pas mal, pas vu d ralentissement »**. Son appréciation du son est favorable, sans affirmation explicite d'absence absolue de tout crépitement pour R1l ; ne pas améliorer artificiellement son témoignage. Pas de ligne Serial de panic ou WDT dans l'extrait fourni.
- **Préflight en session active Entrance** : `[AUDIOR1L] PREFLIGHT trigger=gameplay sampleHz=16000 heap8=84544 largest8=61428 minimum=61440/24576`, `START phase=clock dac=OFF timer=TG1T1 noI2S=yes noDMA=yes noSD=yes nonblocking=yes`, puis `CLOCK measuredHz=15970 frames=16000 elapsedUs=1001845 bounds=15000..17000 dac=OFF`. Cette valeur préflight inclut le délai de polling de la boucle. **Aucune interruption/tâche de rendu bloquée délibérément pour attendre le son**.
- **Exécution PCM en parallèle du monde** : `[AUDIOR1L] TONE-ARM freq=440Hz source=PCM-timer-DAC2 durationMs=8000 peak64 fadeMs=200 touchAndRender=running`, puis `FINAL status=PASS-TRANSPORT reason=none code=0 measuredHz=15970 playedFrames=128000 toneElapsedUs=8016122 maxGapCycles=22977 gapAtFrame=101321 gapsOver125us=0 maxIsrCycles=326 cpuMHz=240 heap8Before=84544 heap8After=84516 largest8=61428 timer=OFF dacPad=OFF`. **22977 cycles / 240MHz ≈95,74 µs** de pire espacement observé entre deux interruptions (période nominale 62,5 µs) ; **0 gap >30000 cycles/125 µs**. **326 cycles / 240MHz ≈1,36 µs** de durée maximale de corps ISR instrumentée ; **cela n'est pas une mesure exhaustive du coût d'interruption CPU**. `toneElapsedUs=8016122` est le temps vu par la tâche de service, pas un compteur exact de jitter de l'horloge.
- **Interactions réellement visibles pendant le son** : plusieurs `[RESIDENTGAMEPLAY] MOVE` avec `[VIEWANIM]` présentées, rotations `TURN_LEFT`, `PLAYERRES COMMIT` de deux Armor Shards, `DOORANIM ARM/COMPLETE` et `SELECT DOOR_OK`, `[TOUCH]` actifs et `[ALIVE] uptime=18547 heap8=84452 largest8=61428 touchIRQ=active`. Le jeu poursuit ses déplacements après `FINAL`, avec dialogues et HUB **plus tard** : ne **pas** compter ces deux interfaces comme testées *simultanément* avec le son. L'utilisateur n'a perçu aucun ralentissement pendant la lecture.
- **Mémoire** : 84544 B au préflight gameplay → 84516 B après arrêt timer (différence observée **−28 B**), bloc libre maximal 61428 B ; la réserve `[RAMBUDGET] ... HEADROOM_OK` est présente juste avant activation. L'expérience fait preuve d'une marge satisfaisante **à cet instant**, ni d'une preuve anti-fuite en cycles répétés, ni d'une marge pour deux sources musicales superposées.
- **Périmètre définitivement acquis pour R1l** : **one-shot 440 Hz PCM direct timer→DAC2 GPIO26 sans I²S/DMA, huit secondes, pendant jeu actif**, sans ralentissement perceptible et avec les métriques ISR susmentionnées ; fail-closed préflight, restitution timer=OFF/dacPad=OFF. **Non encore validés** : sortie anticipée EXIT pendant lecture (la preuve visible `FINAL=PASS-TRANSPORT` correspond à la fin normale), SAVE/LOAD, SD/music streaming, audio dynamique, autres cartes, endurance >8 s, synchronisation de buffer DMA-less. L'ancien I²S reste expérimental et grésillant. **PR #342 toujours draft/non merge-ready** tant qu'un propriétaire natif PCM permanent et le nettoyage des probes historiques ne sont pas traités ; ne pas fusionner.



---

<a id="record-5e0c1b6cd30097a3"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_R2A_M_STALKS_PENDING_CYD.md:1`

# AUDIO-R2a — M_STALKS.wav 22,05 kHz IMA-ADPCM, test CYD en attente

**15 novembre 2026 — nouvelle branche expérimentale :** 
`agent/esp32-audio-r2a-entrance-sd-pcm`

**Base exacte :** AUDIO-R1l validé sur hardware, `1f5cb1fa8f7128c83748b296aaca9f50f59503dc`
(PR #342 toujours draft). Ce travail est une **PR empilée** sur la branche audio
et non un merge dans `main` ; le main GitHub observé au départ
est `c69844364118a56b30503065aeed95fbfea70a27` et a pu évoluer.

## Correction impérative du choix musical

**Dernière précision utilisateur, prioritaire sur l'ancien plan :**
le fichier destiné à Entrance **s'appelle exactement `M_STALKS.wav`**,
et c'est **la version 22**, c.-à-d. le **WAV IMA-ADPCM mono 22,05 kHz**
mentionné dans l'issue #261 (pas le PCM16 mono 16 kHz,
pas `entrance.wav`). Ce fichier est un dérivé d'une composition de
Doom II, fourni par l'utilisateur ; **ne pas committer le WAV ni son MIDI**.

Copier le fichier **tel quel** sur la carte microSD, soit :
- `/doomrpg/music/opl/M_STALKS.wav` (emplacement prioritaire) ;
- `/M_STALKS.wav` (fallback racine pour essais).

Aucun renommage, export vers 16 kHz ou synthèse MIDI embarquée.
Le lecteur vérifie l'en-tête du WAV réel au runtime ; **le fichier original
n'a pas été fourni aux outils de compilation**, donc il ne peut pas être
déclaré préalablement compatible sans son véritable en-tête.

## Frontière technique

- À la première session **Entrance uniquement** (`EspPlayerView` map ID 1),
  et à condition que SD et PAK aient déjà démarré, ouvrir un seul fichier
  WAV séparé de `DoomRPG-ESP32.pak`.
- Parser RIFF strict jusqu'à 512 octets, `fmt=0x11`,
  mono 22050 Hz 4 bits, extension `samplesPerBlock`, bloc
  ≤1024 octets, `fact` valide et `data` borné.
  Refuser PCM16 16 kHz, stéréo, format extensible et fichiers malformés.
- Un propriétaire SD sur la boucle jeu : lire **un seul bloc compressé par
  service** (≤1024 octets), décoder dans un scratch statique
  ≤2041 échantillons et publier dans un ring de **8192 octets** de RAM
  interne. Pas de morceau chargé intégralement en RAM, aucune musique dans
  le PAK ou le map-flash staging.
- Convertir PCM16 décodé en DAC8 à **amplitude initiale prudente ±64 codes**,
  fondu d'entrée 200 ms ; échantillons émis par **timer matériel TG1/T1**,
  APB/2 puis alarme 1814 ticks (~22050,7 Hz), vers DAC2/GPIO26.
  ISR IRAM, seulement accès RAM/registre DAC, **aucune lecture SD/I²S/DMA**.
- Préflight cadence **DAC OFF** ~1 s puis fail-closed hors [20900,23200] Hz ;
  sous-alimentation ring=son 128 et arrêt immédiat au service suivant,
  lecture courte=arrêt, manque mémoire=arrêt. Aucune réinitialisation après
  erreur dans la même session ; arrêt + libération intégrale à la sortie
  du gameplay ou du niveau.
- Une musique bouclée ; **pas de SFX mixés, volume options, GM, ADPCM multicanal,
  Bluetooth, ZIP, AUDIO-R1l 440 Hz ni lecture sur Intro**.
  Interactions jeu/tactile/rendu restent prioritaires.
- Mémoire au premier essai : garde heap8 >= 61440 et plus grand bloc >=24576
  avant lecture ; après ring heap8 >=57344 et plus grand >=16384.
  Mesures `[ENTRANCEMUSIC]` : OPEN/WAV_OK/PRIMING/PREFLIGHT/CLOCK/PLAY/STREAM/FINAL,
  heap8, appels SD, durée max de lecture, underruns, gaps ISR et boucles.
- **À vérifier sur CYD réel avant PASS :** compatibilité de l'en-tête du
  WAV personnel, lecture audible sans crépitement ni lenteur, tête de RAM
  pendant Entrance, beaucoup de déplacements/porte/tactile, stop menu
  pendant lecture, éventuels désaccords SPI entre PAK et SD, et endurance
  au-delà de huit secondes. Aucune validation acoustique ni de streaming
  réel anticipée à partir de la CI.

**État initial R2a : implémentation et CI alors validées, écoute matérielle encore en attente. Les observations et la suite supersèdent cet état initial ci-dessous.**

## AUDIO-R2a — premier retour CYD et preuve différentielle (15 novembre 2026)

- Log réel `platformio-device-monitor-261115-221553.log` : `WAV_OK` pour le fichier **personnel inchangé** `/doomrpg/music/opl/M_STALKS.wav`, mono IMA-ADPCM 22050 Hz, 3238912 octets ADPCM, 6455296 échantillons, 292757 ms ; `CLOCK measuredHz=21906`, `PLAY` atteint.
- `SIGNAL at=3s` : témoin synthétique **440 Hz 2 s** écrit en ISR, `witness=44100`, DAC envoyé sur une plage 64..192 ; les premiers 4096 octets DAC8 produits/consommés ont un FNV identique `cbd79e2b`.
- `STREAM` vers 20 s : `frames=440552`, `ringConsumed=396625`, `underflows=0`, `gapsOver90us=0`, `maxSdReadUs=3839`, `heap8=68644`. Pour la musique **avant tout correctif de gain**, `pcm16MinMax=-1689..2252`, `isrRingMinMax=125..132` et **aucun** code à plus de ±8 du neutre. Le ring et l'ISR sont donc fonctionnels, mais le signal music DAC8 est trop faible.
- Retour acoustique utilisateur, distinct de la CI : après débrancher/rebrancher complètement USB, la **branche R1l a retrouvé son bip**, puis sur R2a le **bip de 2 s est audible et la musique est « HYPER faible »**. Ne pas attribuer la réinitialisation requise au seul logiciel sans nouvelle preuve électrique. Le bip audible exclut une panne DAC2 permanente dans ces conditions.

## AUDIO-R2b — correctif de niveau, en attente de reflash réel

- **Changement ciblé de quantification** : `pcm16/512` → `pcm16/64` (**gain fixe ×8**, ~18 dB), et **limiteur** ±64 codes DAC avant fondu 200 ms. Aucune modification du WAV, du décodeur nibble/step, du ring 8192 B, du timer 22050 Hz, du DAC2 GPIO26, des API SD, de la musique de Doom II ou de l'I²S.
- Ajout `gainLimited` : nombre de PCM16 ayant dépassé le seuil correspondant au limiteur, dans les logs `BLOCK0`/`SIGNAL`. C'est un essai prudent et mesurable, **pas** une normalisation de tout le morceau ni une preuve de non-saturation sur 292 s.
- Branches : **#342 fusionnée** dans `main` au SHA `a0a730306987806ff03b1a8730a29f1fe5f9e557`, #347 **rebasée sur ce SHA**, toujours draft. Relecture complète de la CI du HEAD R2b obligatoire avant flash.
- **À tester** sur firmware normal `esp32-cyd` : bip 2 s, volume réel de `M_STALKS.wav`, distorsion éventuelle, `gainLimited`, sous-alimentation, RAM/tactile et sortie menu. Le code/CI ne remplacent pas le PASS acoustique.



---

<a id="record-9c0e141086723ba7"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_R2D_CYD_STREAMING_PASS.md:1`

# AUDIO-R2d — transport SD/ADPCM/DAC2 : PASS matériel, qualité finale à parfaire

**Date :** 15 novembre 2026 — classic CYD ESP32-2432S028R sans PSRAM, firmware normal `esp32-cyd`.
**Branche :** `agent/esp32-audio-r2a-entrance-sd-pcm`, [PR #347](https://github.com/Kharn27/DoomRPG-RE/pull/347) (draft, pas de fusion automatique).
**Commit source matériellement testé :** `efae363b8a9c9b2976a4dd5f1f353b699c92c3f3`.
**CI source :** [push 43769305837](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43769305837) **175/175 SUCCESS** et [PR 43769309516](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43769309516) **SUCCESS**.

## Preuve CYD

Log original **hors Git** : `platformio-device-monitor-261115-233102.log`, **1657 lignes**, SHA-256 `d16afa4a15ec1d8c2ccfbd963b4f9142cc5488ba22dcba52634669b7ca1e818c`.

- **Deux** lectures du WAV utilisateur inchangé `/doomrpg/music/opl/M_STALKS.wav` (nouvelle partie Entrance, puis sauvegarde V11 chargée et gameplay). `WAV_OK` : IMA-ADPCM mono 22050 Hz, blockAlign 1024, samplesPerBlock 2041, 6455296 frames, durée totale théorique 292757 ms.
- **Témoin bip 440 Hz supprimé** : `PLAY witness=none source=SD-ring` lors des deux lectures. Le préflight horloge DAC OFF est conservé, avec `CLOCK measuredHz=21941` puis `21929` (mesures de polling de préflight).
- **AUDIO-R2d élimine les sous-alimentations observées en R2c** : première session `frames=1564383` (environ 70,95 s à 22050 Hz), deuxième `frames=800251` (environ 36,29 s), **0 underrun, 0 recovery, 0 maxSilentFrames, 0 gapsOver90us** pour chacune. `maxGapCycles=20961` / `21642` (≈87,34 / 90,18 µs à 240 MHz), `maxIsrCycles=475` / `469` (≈1,98 / 1,95 µs). Légère réserve : le compteur gap `>22000` ne signifie pas « absence de toute irrégularité sous 90µs ».
- Le transport entre images a réellement servi : `pumpCalls=195` / `148`, `pumpReads=301` / `222`. Ring 16384B, minimum publié en STREAM `minQueued=11378` première session (≈516ms), `14154` deuxième (≈642ms). Ce sont les minima observés par la boucle service, pas une mesure ISR à chaque tick.
- Flux SD : `reads=770` / `396`, `maxSdReadUs=4256` / `4153`, `slowReadsOver20ms=0`. Environ 10.8–10.9 kB/s compressés théoriques, puis DAC à ~22 kHz. Le préfixe musique 4096 codes est identique producteur ↔ ISR `ffec5814` dans les deux sessions.
- **Sorties propres** : deux `[SYSEXIT] MENU-READY`, deux `[ENTRANCEMUSIC] FINAL reason=SESSION_EXIT ... timer=OFF dacPad=OFF file=CLOSED`, et `[RESIDENTRESET] ... empty=1`. Le retour menu final montre `heap8=127152 largest8=86004`, identique après les deux arrêts audio. Pas de panic/WDT dans les 1657 lignes.
- **RAM** : avant allocation musique, `[RAMBUDGET] LAZY_POST heap8=82508` / `81212` et `largest8=61428`; après `[ENTRANCEMUSIC] PRIMING heap8=60920` / `60432`, `largest8=45044`; en STREAM minimum `heap8=56808`, à l'ALIVE minimum `heap8=57252`. Les 16Kio du ring sont bornés et internes. Les anciens libellés `audioI2SDMA` dans RAMBUDGET sont des cibles estimatives héritées et **ne prouvent pas qu'I2S/DMA soit utilisé** : R2d utilise le timer DAC2 direct.
- **Gameplay physique** : déplacements, rotations, porte animée, ramassages, dialogues, HUD/HUB, save/exit/reload ; séquence d'attaque Malwrath et projectiles présente dans la deuxième session. Pas de slowdown ressenti. `shapeData=mediaTexels=NULL` conservés et PAK natif intact.

## Retour acoustique utilisateur (distinct des compteurs)

« Pour 100% il manque encore un poil » ; « pas de saturation ou autre mais toujours un petit bruit de moirage, très léger par rapport à la musique mais perceptible » ; « bien fluid », gameplay « carré ».

**Statut strict : PASS CYD transport / absence d'underruns / cohabitation gameplay / 2 × session exit / RAM raisonnable ; qualité sonore subjective non finalisée.** Le DAC8 a transmis `isrRingMinMax=27..235`, `pcm16MinMax=-1689..2252`, `softKneeFrames=844` sur ~1,57M samples produits en première session, donc la source originale reste faible mais le digital atteint déjà un haut de plage. Le log ne prouve **ni absence de bruit analogique, ni origine** du léger moirage, ni saturation sur la totalité de la piste (292,76s), ni endurance sur toutes les cartes.

## Décision de conservation / piste AUDIO-R2e

1. **Ne pas modifier R2d au sein de son verdict de référence** : gain PCM16/16, soft knee ±96→±112, volume session 100%, ring 16Kio et pompe inter-images validés sur matériel.
2. Une **petite** majoration de niveau en prochain jalon ne doit pas se confondre avec un gain libre/rail DAC : marge de pic observée jusqu'à code 235/255. Vérifier le bruit et l'absence de saturation avec une comparaison A/B sur CYD avant de conserver un nouveau gain (envisager ~+1dB seulement, avec soft knee borné).
3. **Identifier le bruit** par observation acoustique distinguant signal, SD/écran/USB/alimentation, sans supposer la cause. Le DAC 8 bits, la quantification et le WAV ADPCM sont des hypothèses, pas des conclusions tirées du Serial. Ne pas introduire de dither ou de gros filtre sans témoignage A/B qui le justifie. Pour une qualité source meilleure, une nouvelle conversion offline à partir du PCM original demanderait un milestone distinct, sans publier les assets musicaux protégés.
4. Pas de PSRAM, de lecture ZIP runtime, de mix SFX ni de tâches SD concurrentes ; préserver GPIO25 tactile. Pas de merge sans instruction explicite.



---

<a id="record-94b8358deec2220a"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_R2E_FINE_GAIN_PENDING_CYD.md:1`

# AUDIO-R2e — réglage fin du volume musical (+1,16 dB), PASS CYD limité

**15 novembre 2026.** Branche `agent/esp32-audio-r2e-gain-trim`, basée exactement sur
`56b5bb1d1f87bc456f14d2d57226b0c6d3fd58a9` : AUDIO-R2d avec son compte rendu
[matériel PASS transport](MILESTONE_AUDIO_R2D_CYD_STREAMING_PASS.md). PR empilée sur
`agent/esp32-audio-r2a-entrance-sd-pcm` / #347, sans toucher à `main`.

## Pourquoi ce micro-jalon

Sur le vrai CYD, R2d a exécuté deux lectures Entrance et le gameplay de manière
fluide (0 underrun, 0 recovery, son continu) mais l'utilisateur trouve que le niveau
`100%` manque « encore un poil », sans saturation audible. Il entend un très léger
bruit de « moirage » sous la musique. **L'origine du bruit n'est pas connue** :
aucun enregistrement analogique, aucune mesure électrique, ni comparaison objective
du PCM fourni n'ont été effectués. Il est interdit de prétendre que R2e répare ce bruit.

## Diff borné

- Dans `esp_audio_entrance_adpcm.h`, convertir le PCM16 via **division par 14**
  au lieu de **16** (≈20 log10(16/14) = **+1,16 dB** seulement dans la portion
  linéaire). Le soft knee à **±96**, l'asymptote à **±112 codes DAC8**
  et le fade de **200ms** sont strictement conservés.
- Les valeurs extrêmes restent dans **[16,240]**. Pour le pic PCM16 `2252`
  précédemment observé, le DAC passe seulement **235 → 236** ; un PCM16
  plus représentatif de `700` donne **171 → 178**. La présence de ces
  calculs ne prouve pas l'absence de saturation de l'amplificateur analogique.
- Le compteur `softKneeFrames` observe désormais **exactement** la
  même division entière `pcm/14` et le même seuil `>|96|` que la
  conversion ; l'instrumentation est hors ISR.
- **Aucun autre changement** de ring 16Kio, ISR 22,05kHz, SD, PAK, TFT,
  framebuffer, tactile GPIO25, DAC2 GPIO26, timer TG1/T1, volume Options,
  gestion des sorties de session, son bip (reste retiré) ou des deux
  environnements normal/inverted. Pas de nouvelle tâche ni de RAM supplémentaire.
- `gainDiv=14` annoncé dans `BLOCK0` et `PLAY` pour différencier
  matériellement R2e de R2d.

## Protocole de validation matérielle

Firmware **normal `esp32-cyd`**, WAV **identique** sur
`/doomrpg/music/opl/M_STALKS.wav`, volume Sound à **100%**.
Écouter les mêmes 30–60 secondes que R2d, en bougeant/tournant/ouvrant une porte,
puis EXIT ; facultativement comparer Sound à 50% ou 75% pour voir si le
léger bruit change proportionnellement au niveau musical. Relever
`[ENTRANCEMUSIC] BLOCK0/PLAY/SIGNAL/STREAM/FINAL`, les `underruns`,
`recoveries`, `pumpCalls`, la RAM, et surtout le retour acoustique
(distortion/saturation, niveau perçu, bruit).

**R2e = PENDING CYD** jusqu'au reflash réel. R2d demeure le fallback PASS
transport prouvé, conservé sur sa propre branche. Le WAV propriétaire ne va pas
dans Git. Pas de fusion de PR sans demande explicite. Toute hypothèse bruit
analogique/dither/filtre/source requiert un milestone spécifique après A/B.

## Validation CYD réelle — AUDIO-R2e PASS (15 novembre 2026)

**Hardware testé :** classic CYD ESP32-2432S028R sans PSRAM, environnement normal `esp32-cyd` ; **firmware testé, SHA exact** `63281d7aff25e549aaa5e6963d406d51b5fc3e2b`. Retour utilisateur : « On va dire que c'est pas mal », demande explicite de fusionner dans l'état actuel. Léger bruit de fond (« moirage ») précédemment signalé : **amélioration ouverte**, pas de preuve de cause ni de traitement dans R2e. Aucun clipping/saturation audible rapporté sur la variante R2d, et l'utilisateur accepte subjectivement R2e pour le merge.

**Log CYD de R2e, conservé hors Git :** `platformio-device-monitor-261115-234914.log`, SHA-256 `8c736921f987077c84efc250ef65d1b6993e703257b99df1ce51ca4faeda36d0` (871 lignes).

- `BLOCK0 gainDiv=14 softKneeFrames=18`; `PLAY ... gainDiv=14 masterVolume=100 witness=none ring=16384`. Son direct depuis `/doomrpg/music/opl/M_STALKS.wav`, identique au fichier R2d, pas de bip synthétique ; lecture PCM à fréquence cible 22050Hz, préflight `CLOCK measuredHz=21885`.
- `FINAL frames=1080177` ≈ **49,0 s** audio ; **underruns=0**, **recoveries=0**, **maxSilentFrames=0**, **gapsOver90us=0**, **maxIsrCycles=475**, `maxGapCycles=21351`. Producteur/ISR préfixe FNV identique `a69b262c` ; DAC codes observés **23..236** ; `softKneeFrames=1320`, pas de rail numérique 0/255.
- `pumpCalls=134`, `pumpReads=187`, ring minimum publiquement observé en STREAM **14343** échantillons ; `reads=533`, `maxSdReadUs=4165`µs, `slowReadsOver20ms=0`. Déplacements, rotations, porte animée, interactions, dialogues et GUI hub réels couverts, aucune interruption remontée.
- RAM : `[ENTRANCEMUSIC] PRIMING heap8=60920 largest8=45044`, `[ALIVE] heap8` minimum **59676**, `[INTROCLK] PARK heap8=59232` près de la sortie ; `FINAL heap8After=127152 largest8=86004`, `timer=OFF dacPad=OFF file=CLOSED`. `[RESIDENTRESET] ... empty=1`, `[SYSEXIT] MENU-READY`. Aucun crash/WDT dans ce log.

**Verdict : PASS CYD pour le réglage sonore actuel et le transport audio pendant gameplay, en scope testé** ; ni preuve d'écoute du WAV sur les 292,8 secondes, ni de pureté analogique. Aucun code modifié après ce log : ce commit est **docs-only**. À préserver : ring 16Kio, alimentation inter-frame, DAC2/GPIO26, GPIO25 réservé au tactile, `shapeData/mediaTexels == NULL`, WAV exclusivement SD, aucune PSRAM.



---

<a id="record-310a6f83c372c9ae"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_R2F_CLOCK_GAMEPLAY_PENDING_CYD.md:1`

# AUDIO-R2f — horloge de préflight robuste aux actions gameplay (CYD PENDING)

**16 novembre 2026.** Branche `agent/audio-r2f-clock-preflight-gameplay-safe` enchaînée **explicitement** sur [AUDIO-SFX-P0 PR #352](https://github.com/Kharn27/DoomRPG-RE/pull/352), commit source P0 validé `c7562863470f44fc040850b949fca2d6f429bfea` (la branche P0 reste NON fusionnée). Base de branche et contrat P0 intacts.

## Nouveau défaut matériel reproductible

Log exact `platformio-device-monitor-261116-015104.log` (deux parties sans redémarrage) :
- Première partie : l'utilisateur déplace le joueur pendant le préflight audio. Après `[ENTRANCEMUSIC] PREFLIGHT ... ringQueued=12246`, mouvement rendu (`[VIEWANIM] FRAME`, `[RA2B] FRAME`), puis `CLOCK measuredHz=18332 ticks=22050 elapsedUs=1202801 guard=20900..23200` et `FINAL reason=FAIL-CLOCK frames=0 timer=OFF dacPad=OFF file=CLOSED`. Le comportement *fail-closed* de R2e est correct pour une vraie horloge hors plage, **mais cette mesure est fausse** : le compteur ISR était plafonné à `kRate=22050` et la boucle principale n'a lu l'horloge que 202801µs plus tard. Le **dénominateur évoluait**, pas le numérateur.
- Deuxième partie : l'utilisateur attend pendant le préflight et trouve `CLOCK measuredHz=21950 ticks=22050 elapsedUs=1004531` puis `PLAY`, `STREAM ... underruns=0`, `FINAL ... frames=385506 (~17,5s) underruns=0 ... file=CLOSED timer=OFF`. Le WAV IMA n'est pas en cause.
- À P0 `[SFXP0] ... playback=no` signifie **aucun SFX audible, par conception**, même si les neuf WAV originaux PCM16 mono 8 kHz sont disponibles dans le PAK. Les marqueurs gameplay `sound=5046-deferred`, `sound=door-deferred`, `sound=deferred` sont attendus ; AUDIO-SFX-P1 activera le premier effet réel APRÈS correction de la musique.

## Correction minimale, sans autre changement d'audio

- L'ISR IRAM `onAudioTick` compte **chaque** tick de calibration, sans s'arrêter à 22050 : une seule incrémentation 32 bits bornée à UINT32_MAX, **sans lire d'horloge ni de SPI dans l'ISR**.
- Le service Arduino met en pause le timer, prend le **compteur de ticks ET le temps écoulé sur la même fenêtre**, et calcule `hz=ticks*1000000/elapsedUs` via `esp_audio_clock_guard.h` (C11 pur, pas d'allocation). Après déplacement pendant 200ms la calibration reste ~22,05kHz si le timer est sain. Une vraie horloge lente/rapide reste refusée sur **20900..23200Hz** ; timer pause erreur, zéro, overflow et timeout 1500ms restent fail-closed.
- **Aucune modification** à PCM, gainDiv14, soft-knee, ring16KiB, DAC2 GPIO26, IMA-ADPCM SD, allocations, autre profil CYD, ISR kPlay, ou rendu/gameplay. Aucun SFX encore audible à R2f ; le jalon suivant P1 est le mixage depuis PAK.
- Test host C11 `ESP32/test/audio_r2f_clock_preflight_host.py` (contrefactuel 18332 vs vraie mesure 22050, retard 200ms, fréquences hors plage, zéro/overflow), plus CI de tous les profils.

## Test réel nécessaire avant merge

Sur le CYD classic sans PSRAM, firmware normal `esp32-cyd`, démarrer Entrance et **avancer/tourner immédiatement** pendant la seconde de calibration. Attendu `[ENTRANCEMUSIC] CLOCK ... sampleMode=uncapped-interval` ~22050 avec `ticks` possiblement >22050, **puis** `PLAY` et des `STREAM/SIGNAL` avec `underruns=0`. Quitter HUB/EXIT, tester un deuxième Start Game sans attendre ; PAK/SFXP0 restent intacts, la musique devrait toujours démarrer. Envoyer le log Serial complet. Aucun PASS matériel n'est présumé.

**GATE : CYD PENDING ; CI à vérifier.** Après PASS, documenter strictement puis demander la fusion de P0 et R2f dans l'ordre ; ne jamais fusionner main automatiquement sans ordre.



---

<a id="record-cbf0f08747ee7176"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_S1_P1_SECTOR1_CYD_PASS.md:1`

# AUDIO-S1-P1 — Sector 1 M_E1M3 et bruitages natifs (PASS matériel borné)

Date : **22 novembre 2026**. [Issue #427](https://github.com/Kharn27/DoomRPG-RE/issues/427), [PR code-only #428](https://github.com/Kharn27/DoomRPG-RE/pull/428). Base GitHub main `1588b6983cc5724f7028ac0d2c18f96688aba990`. Dernier HEAD **code** attribué au test par le contexte utilisateur : `319b340024e03c1d568350342569205a474174d2`. Le Serial n'imprime pas l'empreinte du binaire : aucune preuve indépendante de SHA firmware.

## Frontière de code P1

Le map catalogue **2** est `/level01.bsp`, avec **BSP loadMapId 3**. `EspAudioLoadingRoute_forView(2,3)` choisit `M_E1M3.wav` ; mauvais couples fail-closed. Chemin SD primaire `/doomrpg/music/opl/M_E1M3.wav` et fallback `/M_E1M3.wav` si le primaire manque. Contrôle IMA-ADPCM mono 22 050 Hz à l'ouverture. Routes Entrance (1,1)/M_STALKS, Junction (9,2)/M_DEAD, intro et menu intactes.

Réutilisation du lecteur SD unique, du ring de **16 384 B INTERNAL/8BIT**, du DAC2/GPIO26 et du mixeur FIFO/SFX existants. Pas de deuxième producteur, moteur/thread, buffer audio, lecture ZIP runtime ou changement du rendu. Tests C11 avec **65 536 paires catalogue/BSP**, fixtures WAV invalides et tests audio historiques. CI originale code-only [push SUCCESS #45011325457](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45011325457) : **234 étapes**, builds `esp32-cyd` et `esp-cyd-inverted`. Double CI après ajout temporaire des WAV [push SUCCESS #45011748790](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45011748790) / [PR SUCCESS #45011755012](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45011755012) (234 étapes chacune). CI finale après cette documentation à vérifier séparément.

## Logs matériels utilisateur

- **Principal** : `platformio-device-monitor-261122-111340.log` — **1 570 lignes, 193 618 octets, SHA256 `8532cc2abc4a2abe0f524bf24ff480b644065e56e98b1ad09d0875b067dcb7ae`**. Véritable classic CYD ESP32-D0WD-V3 240 MHz, 4 MB flash, PSRAM 0 ; profil normal `esp32-cyd` selon protocole du test.
- **Secondaire** : `platformio-device-monitor-261122-112136.log` — **167 lignes, 12 855 octets, SHA256 `e00e0d3432a6a454bee43572fd532df938e20de567c6bd264cfd888fb5f84529`** ; uniquement boot/menu, pas de LOAD Sector 1.
- Menu : `M_DM2TTL.wav` WAV_OK/PLAY. LOAD V11 slot02 (5 604 B) : map catalogue **2**, `/level01.bsp` header `loadMapId=3`.
- Sector 1 : `OPEN M_E1M3.wav` ligne 398, `WAV_OK` 399, `PRIMING ringBytes=16384 heap8=50116 largest8=32756` 400, `PLAY track=SECTOR1` 404 et **`PRESTART ready=1 beforeWorldPresent=1 failClosed=0 elapsedMs=1106`** 405 ; avant la première image jouable (407).
- Déplacement, portes OPEN **5063** / CLOSE **5064**, ramassage **5060**, arme **5057**, tirs/monstres : **12 SFXGEN START + 12 END**, **10 SFXP1 MIX**. Clôture FIFO ligne 1547 : **`consumed=23 sfxPlayedTrack=23 sfxRejectedTrack=0 queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 handoffDiscarded=3 pending=0`**. Trois intentions de transition purgées intentionnellement, sans événement audible comptabilisé perdu.
- Cinq `STREAM` (10/20/30/40/50 s) : **`underflows=0 recoveries=0 maxSilentFrames=0`**. `FINAL` Sector 1 ligne 1546 : **1 162 305 frames (~52,7 s)**, `underruns=0 recoveries=0 gapsOver90us=0 maxPublishGapMs=447 gapsOver500Ms=0 maxSdReadUs=4295 slowReadsOver20ms=0`, fichier `CLOSED`, timer et DAC arrêtés.
- Budget mémoire : `HEADROOM_OK margin8=13548` ligne 290 ; environ 50 Ko heap8 libre pendant la musique ; `shapeData=0x0 mediaTexels=0x0` ; `RESIDENTRESET ... empty=1` ligne 1540, musique menu relancée ligne 1555 et `SYSEXIT MENU-READY` ligne 1570. Aucun panic/WDT dans la capture. L'utilisateur confirme l'écoute satisfaisante de la musique originale ; test acoustique limité aux actions jouées.

## Actifs externes et limites

L'utilisateur a ajouté **15 WAV**, soit **36 054 402 octets / 34,38 MiB**, après le test. Ils sont conservés sur **`agent/esp32-audio-s1-wav-assets`**, commit `2eac3ad75c4abff91a523762c791ef6b3ba89c81`, et **exclus de la PR #428 code-only** (pas d'ajout au PAK). Audit de format et décodage complet [GitHub Actions SUCCESS #45012162032](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45012162032) : **15/15** compatibles IMA-ADPCM mono 22 050 Hz ; aucune preuve acoustique de l'absence de souffle DAC. Les fichiers originaux ne doivent pas être diffusés via main sans vérification des droits.

**P1 ne corrige pas le mode SFX-only.** Lorsque SOUND OFF, piste absente, invalide ou désactivée, les bruitages peuvent encore être silencieux : **AUDIO-S1-P2 est explicitement reporté** à la demande utilisateur, sans test matériel artificiel ni retouche du firmware. Aucun essai de panne SD, SOUND OFF ou multi-map endurance sur CYD revendiqué ; comportement négatif couvert en host.

**Verdict : PASS matériel borné de P1**, aucune anomalie dans les mesures audio/ROM/RAM/EXIT observées. Après ce PASS, commits **documentaires uniquement**. Fusion autorisée par l'utilisateur après isolation des WAV, sous réserve CI finale et contrôles de contenu de PR.



---

<a id="record-680aec6bfc1a602c"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_S1_SOUND_MENU_INTRO_PENDING_CYD.md:1`

# AUDIO-S1/I1 — SOUND ON/OFF, DAC idle dès MENU et musique M_IN_CIT pendant ST_INTRO (CYD PENDING)

**16 novembre 2026**, [issue audio #261](https://github.com/Kharn27/DoomRPG-RE/issues/261). Après fusion autorisée de [PR #358](https://github.com/Kharn27/DoomRPG-RE/pull/358) (main exact `d51afd5b72b98ecd549ffd9908b2f2e62c011bf4`), une seule branche nouvelle `agent/audio-sound-menu-toggle-idle-dac`, préparée pour le **firmware normal esp32-cyd**, **aucun PASS matériel sur cette branche à ce stade**.

## Frontière S1 : vrai sous-menu SOUND

Avant : Options -> SOUND ouvrait directement les 5 cartes de volume (BACK/25/50/75/100), runtime uniquement. Après : **Options -> SOUND -> BACK / ON (ou OFF selon état actuel) / VOLUME -> BACK / 25 / 50 / 75 / 100**.

- La carte ON/OFF affiche l'**état courant**, avec la même sélection en **deux taps relâchés** que la page Options ; sa confirmation bascule ON ↔ OFF. BACK retourne à Options. La carte VOLUME ouvre **le vrai écran 5 cartes préexistant**, avec les mêmes 25/50/75/100 et deux taps ; son BACK et sa confirmation retournent désormais à **SOUND**, non directement à Options.
- UI bornée à la colonne de droite, même framebuffer 160x120, même modèle natif `MENU_MAIN_OPTIONS`, aucun nouvel objet desktop, aucun framebuffer ni texture.
- Nouveau `EspNativeAudioIntent_isSoundEnabled/setSoundEnabled` : **ON par défaut au boot**, **OFF coupe complètement le lecteur de musique**, indépendant de `musicVolumePercent` qui garde sa valeur sélectionnée. Ces deux réglages sont **session-only** ; la config native SD V3 (12 B) ne change pas, le prochain reboot remet SOUND ON et music 100 %.
- Laisser DAC2/GPIO26 **ON au point numérique 128** dès `setup()`, sans timer ni ring ni lecture SD : `[AUDIOIDLE] ON dacPad=ON code=128 timer=OFF buffer=0`. Quand SOUND OFF, passer au milieu puis désactiver DAC2 : `[AUDIOIDLE] OFF dacPad=OFF`. Ce maintien de pad ne fait **pas** démarrer plus tôt la musique ; il évite seulement d'activer tardivement l'étage de sortie. Pendant la lecture, l'ISR 22050Hz reste seule propriétaire du DAC.

## Frontière I1 : morceau d'intro natif

- Lorsque la vraie clock `ST_INTRO` est active, le lecteur 22.05kHz choisit `/doomrpg/music/opl/M_IN_CIT.wav` (fallback `/M_IN_CIT.wav`) au lieu de `/doomrpg/music/opl/M_STALKS.wav` (fallback `/M_STALKS.wav`).
- **Le fichier M_IN_CIT n'est PAS dans Git/PAK** : le placer sur la microSD à `/doomrpg/music/opl/M_IN_CIT.wav`. Format exigé exactement **WAV IMA-ADPCM mono 22050Hz**, RIFF+fmt+fact+data, blockAlign <=1024 (généralement 1024) et samplesPerBlock correspondants, vérifié par le même parseur natif fail-closed que M_STALKS. S'il manque ou a un format inconnu : `[ENTRANCEMUSIC] SILENT reason=missing_file|invalid_wav`, **pas** de crash, pas de lecture ZIP.
- Le lecteur réutilise **strictement le même** ring 16384B, les mêmes buffers bornés, la même ISR DAC2, les mêmes garde-mémoire et clock/preflight mesurée. Il n'y a **qu'une seule piste à la fois**. Les intentions SFX PAK sont désactivées pendant le morceau de l'intro.
- **Important frontière SPI/RAM** : après le tap `[INTROIN] FINAL-CONTINUE` (clock déjà parkée), en tout début de l'itération suivante **avant** `Esp32IntroClock_service()`, `EspEntranceMusic_stopIntroAtHandoff()` libère le timer, la SD `File` et les 16KiB avant `Esp32IntroClock_park("intro-exit-ready")`, et donc **avant** le chargement de `/intro.bsp`, la préparation de la flash map, le cache et la transition. Log `[INTROMUSIC] HANDOFF musicClosed=yes mapLoaderMayStart=yes`.
- Après l'intro, un vrai `M_STALKS.wav` distinct est rouvert à l'entrée dans Entrance, avec le même preflight timer 1s. **La musique ne démarre pas encore pendant l'écran de chargement** : cette option serait un jalon distinct nécessitant une preuve de budget RAM et d'ownership du lecteur lors des phases flash / BSP. Ne pas la mélanger avec S1/I1.
- Le DAC maintenu ON ne retire pas les ~1-2 s de startup musical post-load : clock calibration, priming SD, et scheduling sont conservés.

## Non-régressions et validation

- Aucun changement de jeu, géométrie, rendu/animation, ZIP runtime, native config V3, musique R2e gainDiv=14, gain SFX G1, compteur `SFXGAIN`, ring 16KiB, timer, ISR, occupation SD/PAK pendant gameplay ni deux builds normal/inverted (même code).
- Tests hôtes C11 : SOUND 0/1, invalid-state fail-closed, volume retenu OFF puis ON, reset d'intentions indépendant. Tests statiques : UI SOUND 3 cartes + 5 cartes, peinture de rail, pas de nouveau menu legacy, DAC point silencieux sans timer, WAV intro exact, libération pré-BSP, séparation SFX/intro, API existante de M_STALKS inchangée. CI sur 4 profils.
- **Test CYD normal à effectuer** : depuis MENU_MAIN, Options -> SOUND -> vérifier état ON -> double-tap OFF -> revenir en arrière -> double-tap ON ; ouvrir VOLUME -> choisir 50 % -> vérifier retour à SOUND puis Options, EXIT ; vérifier `[AUDIOSWITCH]`, `[AUDIOIDLE]`, `[OPTIONSSOUND]` et cohérence volume au démarrage du jeu. Avec `M_IN_CIT.wav` conforme sur SD, Start Game : morceau en ST_INTRO, `[ENTRANCEMUSIC] PLAY ... M_IN_CIT.wav`, `FINAL reason=INTRO_EXIT_BEFORE_MAP`, `[INTROMUSIC] HANDOFF`, puis `[BSPREAD]`, `[MAPFLASH]` et enfin `PLAY ... M_STALKS.wav`. Vérifier `underruns=0`, heap8/largest8 et le gameplay normal avec SFX. Faire aussi une séquence Sound OFF -> Start Game -> intro silencieuse -> Entrance silencieuse. Sur `esp32-cyd-inverted`, même logique audio doit compiler/être identique.
- Si la musique de l'intro est absente : le test des gardes/menu reste possible, mais l'audio I1 n'est pas matériellement validé. Si le démarrage pendant les animations de l'intro perd des frames ou la RAM, rollback et isoler un milestone de service.

**Statut : PENDING test réel sur CYD. Ne PAS fusionner avant le retour matériel.**

### Audit architectural SDL-F8 préservé

Le vrai `native_intro_input.c` et les autres unités `native_intro_*.c` sont restés byte-exacts à leur SHA d'avant ce milestone. Le premier essai d'appel direct depuis `native_intro_input.c` a été **retiré** après détection du garde `sdl_f8_native_intro_no_sdl_host.py`. Le raccord définitif est uniquement dans `ESP32/src/main.cpp` : `EspEntranceMusic_stopIntroAtHandoff()` **avant** `Esp32IntroClock_service()`. Le nettoyage ne s'exécute que si la piste intro a réellement été sélectionnée **et** `Esp32IntroClock_isActive()==0`; donc jamais pendant la narration encore active. La clock parkée autorise ensuite le début de la procédure d'initialisation BSP sans musique ni ring. L'audit SDL-F2 des 14 appels `present()` est préservé via `presentSoundUiFrame()` partagé entre les deux écrans SOUND.

## AUDIO-I2 — volume spécifique de M_IN_CIT, après retour CYD (PENDING)

Retour matériel du 16 novembre 2026 : `platformio-device-monitor-261116-231505.log` contient le premier vrai démarrage `M_IN_CIT.wav` sous ST_INTRO, WAV IMA-ADPCM mono 22050 Hz, `frames=6176066`, `dataBytes=3098624`, `PLAY gainDiv=14`. Après ~19.1 s de lecture, `SIGNAL at=FINAL` relève `pcm16MinMax=-2915..7443`, `softKneeFrames=124957` pour `producerFrames=436774` (≈28,6 % des frames produites ; ratio indicatif car premier bloc peut être partiellement ignoré par le flux), `dacWrittenMinMax=18..239`, **underruns=0**, **gapsOver90us=0**, `recoveries=0`. Le ressenti sur le CYD est **une forte saturation de l'intro**, tandis que la piste Entrance `M_STALKS` utilise également `/14` mais présente `pcm16MinMax=-1668..1584`, `softKneeFrames=138`, `dacWrittenMinMax=23..232`, **underruns=0**. Cela n'indique pas un hard-clip du DAC 8 bits ; le limiteur soft-knee est simplement beaucoup plus sollicité et le niveau peut dépasser la tenue de l'étage de sortie.

**Correctif ciblé I2 sur cette même branche PR #360 :**
- `M_IN_CIT.wav` est maintenant décodé avec `kIntroGainDiv=32` en lieu de 14 : facteur linéaire `14/32=0,4375`, soit environ **−7,2 dB** **avant le soft knee**, ce qui réduit les échantillons comprimés, au lieu d'atténuer un signal déjà écrasé. Un éventuel écrêtage *à l'intérieur du fichier WAV* ne peut pas être réparé par ce gain.
- **`M_STALKS.wav` reste exactement `kEntranceGainDiv=14`**, ainsi que son ABI d'appel `EspEntranceAdpcm_decodeBlockObserved`, son fade 200 ms, son amplitude max DAC et sa plage 16..240 ; le menu SOUND/volume reste indépendant ; le gain SFX P2/G1 reste inchangé. L'ISR ne change pas.
- Les lignes `BLOCK0` et `PLAY` exposent maintenant `track=INTRO|ENTRANCE gainDiv=32|14`. Le compteur `softKneeFrames` mesure le seuil réellement appliqué pour chaque piste (et non systématiquement /14).
- Test C11 `audio_i2_intro_only_gain_host.py` : PCM16 synthétique de valeur 3000, sortie ancienne /14 = 238, nouvelle intro /32 = 221, soft-knee 9 -> 0, min/max PCM toujours 3000 et comportement d'ancienne API bit-identique. CI sur les deux builds et hôtes.

**À revalider sur le vrai CYD :** écouter `M_IN_CIT` au volume SOUND=100 %, lire `[ENTRANCEMUSIC] PLAY ... track=INTRO gainDiv=32`, comparer `softKneeFrames` et plages DAC de `SIGNAL at=STREAM/FINAL`, confirmer sortie pré-BSP, musique Entrance `track=ENTRANCE gainDiv=14`, SFX inchangés et 0 underruns. **Le fonctionnement de l'intro et son handoff a été observé matériellement ; le correctif de saturation I2 lui-même est PENDING CYD.**


## Retour matériel I2 : gain d'intro /32 amélioré, transport PASS (16 novembre 2026)

Le log normal CYD `platformio-device-monitor-261116-234711.log` démontre :
- `[AUDIOIDLE] ON dacPad=ON code=128` au démarrage ; `[INTRO1] READY` avant `[ENTRANCEMUSIC] OPEN` : **retard visuel encore observé**, c'est la raison du nouveau jalon I3.
- `[ENTRANCEMUSIC] PLAY ... M_IN_CIT.wav gainDiv=32 track=INTRO`, `pcm16MinMax=-2915..7443`, `softKneeFrames=26847` sur `producerFrames=624546` (~4,3 %, contre ~28,6 % à /14 lors d'un précédent parcours de durée différente), `dacWrittenMinMax=37..238` ; `underruns=0`, `maxSilentFrames=0`, `gapsOver90us=0`, `recoveries=0`. Retour auditif utilisateur : « L'intro c'est mieux » — amélioration **confirmée**, pas de déclaration de correction parfaite de toute saturation analogique.
- `[ENTRANCEMUSIC] FINAL reason=INTRO_EXIT_BEFORE_MAP` avec `timer=OFF`, `file=CLOSED`, `[INTROMUSIC] HANDOFF` **avant** `INTRODISP`, `TRANSITIONLOAD BEGIN`, `BSPREAD`.
- `[ENTRANCEMUSIC] PLAY ... M_STALKS.wav gainDiv=14 track=ENTRANCE`, `underruns=0`, `heap8=60744`, `largest8=45044`, `shapeData=0x0`, `mediaTexels=0x0` ; écran de transition huit frames et cache normal, mais **la musique Entrance commence encore APRÈS le début du loading**. Ce changement de timing n'était pas dans I2.
- Le log ne teste pas les cartes SOUND ON/OFF/VOLUME. **S1 reste PENDING** même si l'initialisation DAC au boot apparaît.

## AUDIO-I3 — départ de la piste avant la première image d'intro (CYD PENDING)

Le nouvel appel `EspEntranceMusic_prestartIntroBeforeFirstFrame()` est situé dans le propriétaire natif `DoomRPG_esp32ActivateMainMenuStart()` **après** `Esp32StoryFit_prepare()` mais **avant** `DoomRPG_esp32RenderFirstIntroFrame()` et son `DoomRPG_flushGraphics()`. L'audio utilise toujours le WAV IMA mono22.05, seul ring 16 KiB, timer/DAC2 préflight matériel inchangé, `/32` spécifique intro. Le flux est amorcé dans la même tâche Arduino pendant une fenêtre bornée à 1800 ms, par `EspEntranceMusic_service(false,true)` et `delay(1)` ; l'ISR ne change pas. Une seule `File` SD ; garde `EspAssetPack_isOpen()==0`, aucun usage du ZIP, pas d'autre propriétaire de SPI réentrant. La fenêtre `introPrestartWindow` identifie explicitement ST_INTRO avant que sa clock visuelle ne soit armée. `[INTROMUSIC] PRESTART ready=1 ... firstFrame=NOT_PRESENTED` doit désormais précéder `[INTRO1] Begin/READY` et `[INTROCLK] ARMED`.

Si SOUND est OFF, si le PAK est ouvert, si mémoire/WAV absent ou invalide, ou si la calibration dépasse le timeout : **l'image s'affiche quand même**, aucun démarrage tardif non voulu n'est initié dans ST_INTRO (latch fail-closed). Sur le vrai CYD, écouter si le passage menu → écran intro semble plus naturel ; vérifier 0 underruns/FRAME allocation 0 et `heap8` vs la baseline I2.

Conséquence explicite : jusqu'à ~1,8 s de préflight peuvent maintenant s'écouler **avant** la première image de l'intro, pendant que le menu reste affiché. C'est un échange intentionnel à valider à l'oreille et à l'œil ; si gênant, choisir ensuite une transition visuelle dédiée sans démarrer de deuxième ring ni altérer le scheduler natif.

Les fichiers `native_intro_input.c`, `native_intro_first_frame.c` et autres F8 restent bit-identiques ; `native_main_menu_start_action.c` conserve son oracle historique F29 via inversion exacte de **l'unique include et appel I3**. Nouveau test `audio_i3_intro_prestart_host.py` et CI multi-profils.

## Pourquoi la musique pendant loading n'est pas activée avec I3

Le loading/transition **n'est pas** ST_INTRO : il peut exécuter des accès SD→flash, effacer/copier/valider la map flash, lire du PAK et primer le cache. Le ring de 16 384 échantillons représente seulement ~743 ms à 22050 Hz. Le vrai chargement Entrance a duré ~5,48 s avec `TRANSITIONLOAD`, `BSPREAD`, `MAPFLASH` et `ENGINECACHE`. Précharger M_STALKS puis démarrer son ISR *avant le loading* sans service producteur sûr pendant les opérations SD/flash provoquerait des underruns et/ou de la contention SPI. Allouer un buffer de 5,5 s (~121 KiB) violerait les contraintes sans PSRAM. Ne PAS maquiller ça par un ring augmenté, ni accepter des sous-alimentations.

**Jalon séparé à concevoir :** musique par map explicitement choisie, les autres **deferred** ; identification de la route START/LOAD/MAP-TRANSITION et préflight source, petites phases de chargement bornées avec SD owner unique et service de refill uniquement quand le PAK/flash a relâché SPI, débit/horizons prouvés sur flash REUSE et MISS. En cas d'absence de piste sélectionnée, d'ON/OFF OFF, de budget insuffisant ou de longue phase non coopérative : comportement actuel deferred, sans underrun. Aucun `M_STALKS` pendant loading activé dans I3.

**Statut I3 : PENDING CYD ; ne pas fusionner PR #360 avant essai matériel du préstart et du sous-menu SOUND.**

## Validation matérielle S1/I3 et I4 préliminaire (17 novembre 2026)

**CYD normal**, deux logs utilisateurs transmis le 17/11 :
- `platformio-device-monitor-261117-000639.log` : `[INTROMUSIC] PRESTART ready=1 elapsedMs=1092 firstFrame=NOT_PRESENTED phase=3 queued=15790` vient **avant** `[INTRO1] Begin` et `[INTRO1] READY`. `M_IN_CIT.wav` garde `gainDiv=32` dans le firmware testé, `softKneeFrames=934/185731` au FINAL (~0,50 %), `underruns=0`, `gapsOver90us=0`, `maxSilentFrames=0`, `FINAL reason=INTRO_EXIT_BEFORE_MAP ... file=CLOSED` avant `TRANSITIONLOAD BEGIN` ; `M_STALKS.wav` commence après le loading, `gainDiv=14`, `softKneeFrames=169/234715` en STREAM (~0,072 %), `underruns=0`, `underflows=0`, `gapsOver90us=1`, `heap8=59600`, `largest8=45044`. Le SFX `5046` : 8 valeurs clampées sur 11466 (0,07 %), deux SFX `5060` : 0, tous dans la boucle producteur avec heapAlloc=0. Cache flash Entrance REUSE HIT, progression 8 frames en ~5,4 s. Aucun log de teardown final du jeu dans cette première capture.
- `platformio-device-monitor-261117-000756.log` : Options→SOUND ON/OFF bien utilisé, `[AUDIOSWITCH] SET ON->OFF`, `[AUDIOIDLE] OFF dacPad=OFF`, `[INTROMUSIC] PRESTART skipped reason=SOUND_OFF firstFrame=allowed`, aucun `[ENTRANCEMUSIC] PLAY` en jeu, `TRANSITIONLOAD` et FIRST_FRAME OK, puis `[RESIDENTRESET] empty=1` et `[SYSEXIT] MENU-READY`. Il n'y a pas de test matériel prouvé du **retour ON et de l'écran VOLUME** dans ce log ; ne pas déclarer cette partie validée.
- Retour utilisateur : « Ça marche pas mal », demande minime de réduction sur les pistes si limitation et autorisation explicite de fusionner.

**AUDIO-I4 — faible marge additionnelle non encore retestée sur CYD :**
- Intro `gainDiv=32→33` (facteur 32/33, ≈−0,27 dB), Entrance `gainDiv=14→15` (facteur 14/15, ≈−0,60 dB). L'ancienne fonction pure /14 et la référence /32 continuent d'exister, le sélecteur réel ne modifie ni SFX, ni menu SOUND, ni fade, ni buffers, ni timer/ISR.
- `audio_i4_music_headroom_host.py` compare C11 sortie ancienne et nouvelle et contrôle les gardes, et les tests I2/R2a/G1/I3 ont été adaptés aux constantes des pistes sans modifier les oracles audio d'origine. Le passage hardware présent utilise encore /32 et /14 ; **aucun PASS physique revendiqué pour le mini-ajustement I4**. L'utilisateur a explicitement demandé de fusionner puis de passer au prochain jalon loading.

**Statut :** I3 préstart audio avant rendu et SOUND OFF **PASS réel CYD**, synchronisation et fermeture SD pré-BSP aussi. I4 **CI seulement** en attente d'un essai CYD ultérieur. Une route SOUND ON→VOLUME depuis la nouvelle sous-page n'a pas encore de preuve matérielle dans ces captures. Jalon musique avant loading **non implémenté dans la PR #360** : futur jalon après fusion sur le SHA réel de main.



---

<a id="record-853a8de90e1ae79c"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SFX_G1_GAIN_PENDING_CYD.md:1`

# AUDIO-SFX-G1 — légère hausse du volume SFX relatif (CYD PENDING)

**16 novembre 2026 — issue [#261](https://github.com/Kharn27/DoomRPG-RE/issues/261).** Demande utilisateur après validation P3 sur le vrai classic CYD : « J'augmenterai bien encore un peu le volume SFX par rapport à la musique ». Toujours **une seule branche / PR active**, [#358](https://github.com/Kharn27/DoomRPG-RE/pull/358), `agent/audio-sfx-p3-original-wav-catalog`.

## Baseline matérielle confirmée

Le probe P3 exécuté sur `esp32-cyd`, source `45668f16804126632ff89f81ac572cc0a2414ff5`, log `platformio-device-monitor-261116-211513.log`, confirme les **92/92 WAV PCM16 mono 8000 Hz**, aucun invalid, delta heap8=0. Les six `MIX` 5046/5060 fonctionnent avec une musique ayant 0 underrun/0 recovery sur les 51 secondes observées. La capture s'arrête pendant le gameplay : pas de test de sortie. Le PASS matériel concerne **P3 uniquement**, pas G1.

## Modification G1, bornée

Les trois seuls effets jouables sont augmentés nominalement de **8/7 (14,3 % d'amplitude, ≈1,16 dB)** en multipliant leurs diviseurs P2 par 7/8 :

| Son | Avant P2 | Nouveau G1 | Effet |
|---|---:|---:|---|
| `5046` pistolet / caisse | 320 | **280** | ×8/7 |
| `5060` ramassage | 128 | **112** | ×8/7 |
| `5045` extincteur | 256 | **224** | ×8/7 |

Le gain est **seulement dans `EspNativeSfxPcm_gainDiv()`**, calculé lors de l'injection SFX en main task ; le PCM musical, le volume musique, le soft-knee, le timer DAC2, l'ISR, le ring 16 KiB, les sources WAV/PAK/SD et le gameplay sont **inchangés**. Le clamp sécurité DAC **16..240** reste actif ; davantage d'échantillons peuvent atteindre le rail. Les IDs non jouables (`5081` dégâts joueur, autres monstres) restent exclus de la whitelist et gardent leur diviseur de repli **512** ; G1 **ne les rend pas audibles**.

### Validations

- Tests host C11 P2 remis aux diviseurs actuels ; test G1 supplémentaire contrôlant les rapports 7/8, le clamp sur des milliers de combinaisons PCM et l'absence d'appel au mixer depuis l'ISR, intégré au workflow CI.
- Builds et audits multi-profils `esp32-cyd`, `esp32-cyd-inverted`, trace et bringup via GitHub CI ; ne déclarer PASS qu'après résultats.
- **Test utilisateur restant** : flasher l'env normal `esp32-cyd`, écouter pistolet/ramassage/extincteur à volume musique identique ; vérifier que c'est mieux équilibré **sans son écrêté désagréable**, et les diagnostics `[SFXP1] MIX`, `[SFXP2] MIX id=5045 totalMixed=17640`, `[ENTRANCEMUSIC] STREAM underruns=0`, `[SFXP2] PARTIAL` absent. Une sortie-menu avec `FINAL reason=SESSION_EXIT` est utile si possible.

**Statut G1 : CYD PENDING**. Le P4 des sons ennemis est un jalon séparé après l'intégration validée : 68/83 nouveaux WAV durent >697ms, nécessitant le même modèle de streamer segmenté que l'extincteur.

## Audit du niveau numérique et instrumentation avant nouveau PASS

La musique à `masterVolume=100` n'est pas un DAC à pleine amplitude non limitée : l'IMA PCM16 est divisé par 14, puis une **soft-knee au-delà de ±96** tend vers la borne de **±112**. Le log P3 montre `publishedDacMinMax=23..236` pour la musique seule et `isrRingMinMax=23..240` après ajout des SFX. Quelques passages atteignent donc déjà les rails de notre mixeur. `softKneeFrames=1369` pour 1 140 919 frames produites à 51 s (**~0,12 %**), ce n'est pas une preuve d'overdrive massif ; ce n'est pas non plus une preuve que les crêtes du mix n'écrêtent pas.

Pour lever l'ambiguïté sans instrument de mesure analogique, le producteur ajoute, **après le réglage G1**, un témoin `EspNativeSfxPcm_unclampedCode` et des compteurs de saturation exactement `code<16` et `code>240` pour 5045 segmenté et 5046/5060 monobloc. La sortie reste exactement `EspNativeSfxPcm_mixGain()`, avec le même clamp 16..240 : nouveau log `[SFXGAIN] id=... mixed=... clippedLow=... clippedHigh=... limits=16..240 source=producer-precise`. Aucune allocation audio supplémentaire, aucun changement de musique, ISR, SD ni timer. **Ce compteur mesure la saturation numérique en amont du DAC ; il ne diagnostique pas l'amplificateur physique.** Tester l'équilibre à l'oreille et vérifier ces valeurs avant tout nouvel incrément de volume.

**Buffer / RAM observée** : ring de 16 384 octets à 22 050 Hz = 743ms ; lead SFX de 1024 frames = 46ms. En vrai jeu avec animations, `minQueued=13933` frames = **632ms** de marge, 0 underrun, max SD read 4417µs. Après music ring et pendant jeu, `heap8=59604`, `largest8=45044`, aucune PSRAM. Passer à 32KiB coûterait **16KiB** et abaisserait grossièrement `heap8` après ouverture à **44464B**, sous la garde actuelle `heap8>=49152`. Un SFX de 3780ms exigerait **83349 frames** pour tenir en entier en DAC8 : agrandir le ring est donc la mauvaise direction ; généraliser la voix incrémentale P2 est le choix natif P4.

**Important** : la source réellement testée P3 était `45668f16804126632ff89f81ac572cc0a2414ff5`. Toute modification G1 et ces nouveaux compteurs sont **CYD PENDING**. 



---

<a id="record-2fb931007aa9f57b"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SFX_P0_PAK_FORMAT_PENDING_CYD.md:1`

# AUDIO-SFX-P0 — Inventaire natif des SFX du PAK (CYD en attente)

**16 novembre 2026 — hardware PASS SFX-P0.** Branche `agent/esp32-audio-sfx-p0-pak-wav-inventory` créée depuis le **main exact** `c3be0e7b9bb1a5b521a3962bc0210065add8214f` (SDL-F36 et AUDIO-R2e déjà fusionnés). Milestone borné et temporaire, sans playback.

## Source de vérité : desktop = oracle, pas moteur ESP32

Le vrai `src/Sound.c` contient une table de **95** IDs. Le chargement desktop utilise `Mix_LoadWAV_RW` pour les WAV et FluidSynth pour les index 0, 1, 3 de la table (`5039.mid`, `5040.mid`, `5043.mid`). `Sound_playSound` reçoit ID, flags et priorité ; le desktop prévoit jusqu'à dix canaux, STOP_ALL, LOOP, NOFORCESTOP. Il chargeait les assets depuis un ZIP, pratique interdite dans notre runtime.

Effets concrets du legacy : `5042.wav` (validation/back de menu), `5046.wav` (menu), `5060.wav` (pickup et touches de code), `5061.wav` (explosion), `5062.wav` (certains objets ramassés), `5065.wav` (refus de clé), `5134.wav` (événements spéciaux). Leurs vrais codecs, fréquences et durées ne sont pas déduits du lecteur SDL_mixer : **ils doivent être observés dans le PAK réel**.

## Implémentation P0

- `esp_native_sfx_wav.h` : petit parseur C11 autonome, sans allocation, limité à **512 octets de header et 24 chunks RIFF**, contrôles de dépassement des limites d'entrée, et classes `pcm-candidate` (PCM 8/16 bits, mono/stéréo, 8–48kHz), `ima-candidate` (IMA ADPCM mono 4 bits borné), `unsupported`, `invalid`, `header-too-far`. **Une classification favorable n'autorise pas encore la lecture audio.**
- `esp_native_sfx_probe.cpp` + `.h` : une seule inspection par session active, uniquement avec `EspAssetPack_isMapFlashActive()`, `EspAssetPack_isResident()` et aucun bail PAK déjà ouvert ; PAK indexé et stocké **en flash brut**, jamais accès ZIP/SD pour les SFX. Ressources inspectées : `5042, 5044, 5045, 5046, 5060, 5061, 5062, 5065, 5134`. Ne lit jamais le payload audio complet : 512 octets au maximum par effet. Une seule zone de lecture sur la pile, aucun buffer de lecture SFX permanent.
- `main.cpp` lance le probe après service gameplay et avant `EspEntranceMusic_service()`. `EspAssetPack_close()` ferme proprement le bail. Logs `[SFXP0] BEGIN/ENTRY/END`, format numérique RIFF, sample rate, canaux, bits, alignement de blocs, dataOffset, présence et heap8 avant/après.
- **Aucun changement** à la musique R2e, au ring 16Kio, au DAC2 GPIO26, à son ISR, au tactile GPIO25, à la configuration V3 ou à la mémoire gameplay. Aucun son SFX encore entendu sur P0 ; ne jamais l'annoncer comme un backend terminé.
- Test `ESP32/test/audio_sfx_p0_pak_inventory_host.py` sur fixtures RIFF (PCM8, PCM16 stéréo, IMA mono, chunk trop long, format inconnu, bounds invalides), et test de la frontière PAK-only. CI incluse.

## Test réel nécessaire

Sur le CYD classic sans PSRAM avec le firmware **normal `esp32-cyd`**, conserver `/DoomRPG-ESP32.pak` et tous les WAV musicaux déjà copiés sur microSD. Démarrer Entrance ; relever les neuf `[SFXP0] ENTRY` et le `[SFXP0] END` (absence de `pak-read-failed`, pas d'allocation et `packLease=closed`). Jouer avec déplacements/portes puis vérifier `[ENTRANCEMUSIC] PLAY/STREAM/FINAL` et `underruns=0`, sortie HUB/EXIT, `shapeData/mediaTexels=NULL`. Le Serial réel déterminera les formats supportés **avant** SFX-P1.

**État P0 : CYD PASS (sur le scope ci-dessous), SFX playback toujours deferred.** Après vérification des vrais formats, concevoir SFX-P1 : petit lecteur/mixeur natif sur les vrais bytes du PAK, effets progressivement raccordés à leurs événements propriétaires, priorité/volume/STOP_ALL fail-closed. Ne pas compiler Sound.c / SDL_mixer dans le firmware, ne pas présumer dix canaux ni allouer un WAV entier. Ne pas merger P0 avant retour CYD et autorisation expresse.

## Validation CYD matérielle : PASS — 16 novembre 2026

**Firmware réellement testé :** `c7562863470f44fc040850b949fca2d6f429bfea`, `esp32-cyd` (classic CYD ESP32-D0WD-V3, flash 4 Mo, **PSRAM=0**). **Capture Serial authentique :** `platformio-device-monitor-261116-012759.log`, **758 lignes / 93 489 octets**, SHA256 `69fbc83544a4285c2ad9e6b1ce8b0b5c14cd5c26147361b98db3640410a7ce70`. La capture porte un `POWERON_RESET`, un Start Game/Intro, Entrance, déplacements, prises d'objets, dialogues, porte, HUB/EXIT et retour au menu ; aucun Guru/panic/WDT relevé. Le log ne contient aucun SHA firmware intégré : attribution par la branche testée dans la conversation.

**Résultat exact de la sonde :** `[SFXP0] BEGIN` avec `heap8=81696`, `source=verified-map-flash-pak`, `pakLease=closed`. Les **neuf** entrées existent, `RIFF/WAVE` format `0x0001` = **PCM signé 16 bits**, **1 canal**, **8000 Hz**, `blockAlign=2`, `dataOffset=44`, `fact=0` ; toutes `status=pcm-candidate`. Aucune entrée ADPCM ni inconnue dans cet *échantillon* de neuf, sans généraliser aux autres effets du PAK.

| Ressource | Taille WAV | Data PCM | Échantillons | Durée calculée |
|---|---:|---:|---:|---:|
| 5042.wav | 5164 B | 5120 B | 2560 | 320 ms |
| 5044.wav | 9004 B | 8960 B | 4480 | 560 ms |
| 5045.wav | 12844 B | 12800 B | 6400 | 800 ms |
| 5046.wav | 8364 B | 8320 B | 4160 | 520 ms |
| 5060.wav | 7084 B | 7040 B | 3520 | 440 ms |
| 5061.wav | 27244 B | 27200 B | 13600 | 1700 ms |
| 5062.wav | 11564 B | 11520 B | 5760 | 720 ms |
| 5065.wav | 5804 B | 5760 B | 2880 | 360 ms |
| 5134.wav | 8364 B | 8320 B | 4160 | 520 ms |

`[SFXP0] END scanned=9 present=9 pcm=9 ima=0 unsupported=0 invalid=0 packLease=closed music=untouched playback=no heap8=81696->81696 delta=0`. **Aucune heap supplémentaire observée** pour la sonde, aucun fichier WAV entier chargé en RAM, et pas d'effet sonore audible attendu à P0.

**Non-régression audio/gameplay :** `[MAPFLASH] ARM active=1 verified=1 reused=1`, RAMBUDGET `HEADROOM_OK` ; musique R2e `gainDiv=14`, `witness=none`, WAV SD `M_STALKS`, `ring=16384`. `[ENTRANCEMUSIC] FINAL frames=579956` = **26,30 secondes** de samples joués, **underruns=0 recoveries=0 gapsOver90us=0**, `pumpCalls=82 pumpReads=134`, `maxSdReadUs=4124` et aucune lecture >20ms, `maxIsrCycles=475`. Flux producer/ISR FNV `48a2c808` égal ; DAC `23..236`. Heap8 `81696` juste avant la sonde, `59676` en jeu, `59232` juste avant sortie ; `[RESIDENTRESET] empty=1`, `[SYSEXIT] MENU-READY`, `[ENTRANCEMUSIC] FINAL ... heap8After=127152 largest8=86004 timer=OFF dacPad=OFF file=CLOSED`. Invariants `shapeData=0x0 mediaTexels=0x0` à l'entrée/sortie.

**Verdict : AUDIO-SFX-P0 PASS matériel pour le catalogue de neuf SFX et absence de perturbation observée du flux R2e pendant 26 secondes.** Pas de playback SFX validé, pas d'inventaire exhaustif des ~92 WAV du PAK, ni test du WAV musical de 292,8s. La source firmware testée reste exactement `c7562863470f44fc040850b949fca2d6f429bfea`; après le test, commits **strictement docs-only**, puis intégration d'éventuels changements déjà fusionnés dans `main` seulement après vérification d'absence de changement des sources firmware P0.

**Direction P1 :** lire un PCM16/8000 mono à partir des offsets de `EspAssetPackEntry`, conversion/resampling **dans le producteur uniquement**, et mixer de façon saturée/bornée avec la trame musicale à 22050Hz vers le **même DAC2** ; commencer par un effet/canal, petite réserve bornée, pas de blocage SD ni de mutation SDL, aucune tâche audio concurrente. Activer graduellement les premiers `EspNativeAudioIntent` après preuve sur CYD. Compatibilité future des formats reste fail-closed.



---

<a id="record-728d5ef6c787dfef"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SFX_P1_FIRST_AUDIBLE_PENDING_CYD.md:1`

# AUDIO-SFX-P1 — premiers SFX PAK PCM16 audibles mélangés dans R2e (CYD PENDING)

**16 novembre 2026.** Branche `agent/audio-sfx-p1-first-pak-mixed-sfx` **strictement empilée** sur [AUDIO-R2f #356](https://github.com/Kharn27/DoomRPG-RE/pull/356), lui-même sur [AUDIO-SFX-P0 #352](https://github.com/Kharn27/DoomRPG-RE/pull/352). **Pas de merge dans main** avant décision utilisateur. Deux résultats matériels déjà établis : neuf sondages PCM16 mono 8kHz PAK P0 et race d'horloge R2e (résolue en code R2f, non encore testée sur CYD).

## Une frontière très bornée

Premier effet natif **réel** depuis le backing store immuable `/DoomRPG-ESP32.pak` :

- **5046.wav** — son de tir/impact caisse depuis **commit réussi** de l'attaque native/crate (uniquement `crateWeapon->resourceId==5046` et outcome valide).
- **5060.wav** — son générique pickup après **commit** de la collecte native des ressources.
- Leurs formats/tailles exacts viennent du test P0 sur CYD : RIFF PCM mono 16 bits **8000Hz**, données à l'offset 44 ; 5046 = 4160 frames (~520ms), 5060 = 3520 frames (~440ms).
- Le gameplay publie un petit `EspNativeAudioIntent` **sans ouvrir le PAK** ; le service musique le lit ensuite dans la même tâche Arduino **après les ressources/rendus**.
- Le service n'accède aux sons que si `phase==kPlay`, PAK *vérifié dans le flash*, résident, et aucun bail déjà ouvert ; lit le RIFF puis le PCM par segments de **512 octets**, jamais les fichiers WAV complets, aucune lecture ZIP/SD pour les SFX.
- Resampling **nearest-neighbor 8000→22050Hz** entier dans la **tâche principale**, mélange saturé du PCM16 réduit (SFX/512) dans les **échantillons musicaux 8 bits déjà préparés**. La source music de R2e reste inchangée, ring 16 384B, horloge 22,05kHz, soft-knee et gainDiv14, DAC2 GPIO26 et le **code ISR ne sont pas modifiés**.
- Un effet doit tenir entièrement dans le ring en attente ; départ à **rd+1024 frames (~46ms)** au lieu de `wr` (ancienne latence 743ms), marge de collision ISR >=128 frames vérifiée régulièrement. Aucun second canal, aucun changement de sample rate matériel, aucune tâche, timer, heap ou buffer WAV plein. Une seule voix sonore : si un effet précédent est encore en cours, drop journalisé.
- **Fail-closed** pour formats autres que PCM16/mono/8k, IDs hors `{5046,5060}`, son trop long, buffer insuffisant, lecture flash impossible, pack indisponible ; jamais tenter les MIDI de musique legacy.
- Deux entrées SFX supplémentaires peuvent être sautées si rapprochées sous une voix occupée. Les autres effets legacy (portes, explosions 5061 de 1,7s, monstres, armes plus complexes) sont délibérément hors P1.
- Logs `[SFXP1] MIX/PARTIAL/DROP` enregistrent l'ID, format, nombre de samples, sources, latence, lectures, volume implicite et profil d'erreur.
- Host test C11 `audio_sfx_p1_pcm_overlay_host.py` montre la taille exacte et resampling pour 5046/5060, les refus pour explosion 5061, saturation DAC 16..240, original PAK, ordre commit→intention et absence de modification de l'ISR.

**Risques bornés et diagnostiquables :** le mixage réécrit des DAC8 déjà préparés juste devant le consommateur. Une image gameplay très lente peut rattraper la marge de 46ms ; le service interrompt alors le mixage avec `PARTIAL reason=reader-caught-up`, sans bloquer la musique. Les tests host prouvent les calculs/invariants, mais **la qualité audible, le délai exact et l'absence de glitches simultanés doivent être validés sur le CYD**. SFX P1 ne joue qu'avec la musique R2e déjà en phase PLAY (pas d'effets en menu/prologue, ni si fichier musical manquant).

## Test sur vrai CYD normal

Flasher la branche P1 via `esp32-cyd` (pas bringup), garder PAK et WAV SD intacts. Démarrer vite et **bouger pendant la calibration** pour valider R2f `CLOCK ... sampleMode=uncapped-interval` suivi de `PLAY`. Depuis Entrance, **tirer sur une caisse avec le pistolet**, puis ramasser l'objet obtenu, attendre environ une seconde entre les deux pour permettre d'entendre séparément 5046 et 5060. Chercher `[AUDIOINTENT] PUBLISH resource=5046/5060` et `[SFXP1] MIX id=...` (ou `DROP/PARTIAL` pour diagnostic). Vérifier le ressenti SFX, musique simultanée, `[ENTRANCEMUSIC] STREAM underruns=0`, RAM, `FINAL timer=OFF dacPad=OFF file=CLOSED`, re-Start Game après EXIT. Envoyer log complet et constat auditif (niveau des FX par rapport à musique, bruit/latence).

**CYD PENDING :** pas de PASS hardware inventé, pas de fusion sans ordre explicite ; prochain P2 étendra le catalogue seulement après mesure des vrais SFX.



---

<a id="record-648baa9f0626af1a"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md:1`

# AUDIO-SFX-P2 — Extincteur complet et gain SFX par famille (PASS CYD)

**16 novembre 2026.** En réponse au test matériel de P1 sur classic CYD, log `platformio-device-monitor-261116-121845.log` : dix SFX P1 audibles 5046/5060, zéro underrun musical, un DROP 5060 lors d'un dialogue, mais deux FIRE-COMMIT sans intention 5045. Le volume SFX restait faible à l'oreille.

- Le gameplay publie 5045 uniquement après un vrai FIRE-COMMIT ; aucun PAK ouvert dans le moteur gameplay.
- 5045.wav original : PCM16 mono 8000Hz, 6400 échantillons, 800ms. Le resampling 22050Hz produit **17640** échantillons, soit plus qu'un ring DAC 16384B. Une voix bornée continue donc le mixage par segments au fil des avancées du writer, sans charger le WAV entier ni modifier DAC2, timer, ISR ou source musicale SD. Test P2 C11 et CI intégrés, et **validation matérielle P2 PASS** sur `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0` avec le log Serial utilisateur décrit ci-dessous.
- Le diviseur de gain PCM SFX devient **320 pour 5046 (pistolet), 128 pour 5060 (pickup), 256 pour 5045 (extincteur)**, clamp DAC 16..240. Musique R2e inchangée. Comparaison auditive et saturation à vérifier.
- Une intention bloquée par un PAK temporairement ouvert (dialogue d'aide à la première acquisition d'arme) est reportée à la fermeture, avec `[SFXP2] DEFER`, plutôt que jetée immédiatement. Une seule intention récente, toujours fail-closed si source non validée.
- Exclusion des effets longs non supportés (dont 5061), sans allouer de heap, ring supplémentaire, tâche, SD SFX ni runtime ZIP.

**Test CYD requis sur `esp32-cyd`** : vérifier pistolet, ramassages et 2 feux à l'extincteur. Pour 5045 chercher `[SFXP2] CHUNK` puis `[SFXP2] MIX id=5045 totalMixed=17640`, sans `PARTIAL`; écouter l'équilibre et la saturation. Vérifier `[ENTRANCEMUSIC] STREAM underruns=0` et `FINAL reason=SESSION_EXIT`. Contrôler la fermeture du dialogue Fire Ext après un `DEFER id=5060` et la reprise `MIX id=5060`.

## Retour matériel réel — PASS P2, limites explicites

Firmware normal `esp32-cyd`, source exacte `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0`; double CI code **SUCCESS** : [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860394116) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860383855). Log Serial intégral collé par l'utilisateur dans la conversation le **16/11/2026**, retour auditif explicite : « J'ai le son de l'extincteur ».

- `[ACTIONENGINE] FIRE-COMMIT seq=91/95/99` suivi de `[AUDIOINTENT] PUBLISH ... resource=5045` pour les trois feux ; trois `[SFXP2] MIX id=5045 outputFrames=17640 totalMixed=17640 gainDiv=256`, mixage incrémental via plusieurs `CHUNK` sans `PARTIAL` observé. Borne flash peak par chunk `mixUs` ~9 936 µs initial.
- Ramassages `Got Fire Ext` et `Got Axe` : `[SFXP2] DEFER id=5060 reason=pack-lease-open` pendant dialogues PAK puis `[DIALOG] CLOSE ... packClosed=yes` et `[SFXP1] MIX id=5060` ; ordre rétabli et pas de `DROP` dans la séquence fournie.
- Musique jouée concurremment, `[ENTRANCEMUSIC] FINAL reason=SESSION_EXIT frames=1829217 underruns=0 recoveries=0 gapsOver90us=0 maxSdReadUs=4298` ; `timer=OFF dacPad=OFF file=CLOSED`. Durant partie, `heap8` min 57180 B, `largest8=45044`; après session `heap8After=127080`. Invariants legacy `shapeData=0x0 mediaTexels=0x0` maintenus lors du teardown.
- Encore **non validés** : le niveau subjectif final de chaque effet par rapport à la musique, les effets des ennemis, le son `5081` des attaques encaissées, plusieurs voix simultanées et les longs effets. `5081` est déjà publié par la couche gameplay, mais reste rejeté implicitement par la liste fermée P2. Ce n'est pas un défaut DAC/horloge.

**Conclusion : PASS hardware P2 pour extincteur complet, PAK defer→pickup et transport musique coexistants.** Cette mise à jour est uniquement documentaire après validation, aucun changement du firmware code testé. Après fusion, repartir du SHA réel de `main` sur la seule branche de travail de [l'issue audio globale #261](https://github.com/Kharn27/DoomRPG-RE/issues/261).



---

<a id="record-7610dd9ff4fd5ac2"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SFX_P3_NATIVE_CATALOG_PENDING_CYD.md:1`

# AUDIO-SFX-P3 — inventaire complet des WAV originaux et des sons ennemis (PASS CYD pour le catalogue)

**16 novembre 2026 — [issue audio globale #261](https://github.com/Kharn27/DoomRPG-RE/issues/261).** Nouvelle branche unique `agent/audio-sfx-p3-original-wav-catalog` créée à partir du **vrai `main` GitHub** après fusion matérielle [#357](https://github.com/Kharn27/DoomRPG-RE/pull/357), SHA `721e3fe8759f443c30bd7ebcceb1220340e79871`.

## Diagnostic

Le log P2 valide trois sons `5045` complets, les pickups `5060` différés après dialogue, 0 underrun et une sortie propre. En revanche, `5081` publié après les dégâts reçus est encore hors de la liste de lecture `{5045,5046,5060}`. Le combat natif possède aussi les tables `painSounds` et `deathSounds` (p. ex. `5085/5089/5090/5099/5110/5138`) mais ne publie pas encore tous ces sons. Il faut connaître les vraies durées et formats du PAK avant une extension sûre du mixeur.

## Portée strictement bornée

- Les 9 WAV déjà inventoriés par P0 conservent leurs identifiants et logs. P3 ajoute les **83 autres WAV** de la **table desktop exacte de 95 IDs** (`src/Sound.c` : 3 MIDI exclus + 92 WAV au total). Aucune plage artificielle ni duplication.
- Un seul probe **passif** dans la même tâche principale, uniquement si flash PAK actif/vérifié et aucun bail concurrent, ouvre/ferme le PAK par l'API native. Lit des en-têtes RIFF au maximum 512 octets par fichier, sans WAV entier, sans heap, ZIP runtime, musique SD SFX, ISR ni nouvelle tâche.
- Logs `[SFXP3] BEGIN/ENTRY/END` pour les 83 nouveaux IDs : format, fréquence, bits, frames, durée en millisecondes, résultat PCM/IMA/autre/invalid. Ancienne couverture P0 et musique préservées.
- Test host exact de partition 95 = 3 MIDI + 9 P0 + 83 P3 sans doublons, références de douleur/mort des monstres présentes, `5081` distinct (dégâts du joueur), gardes de provenance PAK, liste d'admission du mixeur inchangée. Quatre compilations CI avant test matériel.

## Test CYD normal demandé

Flasher cette seule branche avec l'environnement `esp32-cyd` ; Start Game sur Entrance et enregistrer tout le boot. Vérifier `[SFXP3] END scanned=83 ...`, les lignes `ENTRY id=5081`, `5085`, `5089`, `5090`, `5099`, `5110`, `5138`. Relever les durées/formats réels et `heap8 delta`. Vérifier encore musique `underruns=0` et gameplay normal.

**Pas de son ennemi nouveau dans P3 :** le prochain jalon utilisera les durées mesurées pour étendre le mixeur par familles d'opcodes/intentions, fail-closed, en respectant les 16 KiB de ring, les buffers bornés et la priorité musicale. Aucun PASS matériel inventé.

## Retour CYD du 16 novembre 2026 — PASS du catalogue P3

Firmware `esp32-cyd`, test de la source P3 `45668f16804126632ff89f81ac572cc0a2414ff5`, capture réelle `platformio-device-monitor-261116-211513.log`. `[SFXP0] END`: 9/9 PCM. `[SFXP3] END`: **83/83 PCM, aucun IMA/autre/invalid, delta heap8 = 0** (81624->81624). Toutes les entrées de la table native sont présentes : **92 WAV mono PCM16 8000Hz**. Durée min 220ms (5114), max 3780ms (5138) ; 68/83 durent >697ms et doivent être abordées avec un streamer segmenté, pas une copie ring monobloc. Références clés : `5081=1380ms`, `5085=800ms`, `5089=840ms`, `5090=740ms`, `5099=880ms`, `5110=740ms`, `5138=3780ms`.

Pendant le scan et le gameplay : **6 sons P1 MIX (5046/5060)**, aucun SFX DROP/PARTIAL observé ; musique IMA-ADPCM 22050Hz stable jusqu'à `STREAM elapsedMs=51125 frames=1125807 underruns=0 recoveries=0 gapsOver90us=0`, SD max 4417µs, heap8 min 59604B. Capture interrompue pendant gameplay : **aucun test de sortie session dans ce log**. Double CI du code P3 [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871839966)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871783941) **SUCCESS**.

**Verdict : PASS matériel pour l'inventaire P3 seulement.** Aucune lecture des sons ennemis, aucune polyphonie et aucun équilibrage acoustique supplémentaire validés dans P3. La demande utilisateur de léger boost des SFX appartient à une modification firmware distincte, à tester ensuite sur CYD avant fusion.



---

<a id="record-5a3bff693c46dce0"></a>

**Retained source:** `ESP32/MILESTONE_AUDIO_SIGHT_COHORT_PENDING_CYD.md:1`

# AUDIO-SIGHT-COHORT — first detection cry holds all same-frame attackers (CYD PASS, bounded)

**Repository:** Kharn27/DoomRPG-RE; **base main exact SHA** `9c1d17b522fc9f6be0983581ce035fb05cf74f62` (19 November 2026, PR #390 already merged). Working branch `agent/audio-monster-sight-cohort`. Hardware validation achieved on the **exact bounded scenario** below; code CI success, no claimed proof of all families or injected failures.

## Field witness

`platformio-device-monitor-261119-123629.log`, classic CYD boot, 3701 lines / 479904 bytes. Source file does not include the Git firmware SHA nor PlatformIO environment, so log-to-branch attribution cannot be asserted from Serial alone.

- Lines 1397–1403: same rendered frame activates `sprite=220 subtype=0 mType=0` (zombie) and `sprite=264 subtype=3 mType=3` (imp). The native ambience emits the **one original highest-subtype winner** sight cry `5071` belonging to sprite264 (`newlyActive=2`). The next monster turn immediately attacks with zombie sprite220: lines 1417–1429 `MONSTERATKVIS ARM` and `MONSTERSFX ATTACK id=5047`. **No SIGHT-HOLD for sprite220**.
- Lines 2433–2460: Malwrath `sprite=322 subtype=6` activates alone, sound `5097`, and its first attack correctly observes `[MONSTERSFX] SIGHT-HOLD probe=1 sprite=322 guardMs=350`.
- Lines 3289–3322: same-frame activation of sprite272 subtype4 (no sight in original SFX matrix) and Pinky sprite279 subtype5 (sight `5093`); only one original cry, the Pinky attack occurs after door presentation. Other monster types have different original sight/no-sight entries.

**Important separate firmware provenance check:** 99 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16` and **zero** `[AUDIOINTENT] AUDIT` lines in this capture. It does **not** have the `ACK/AUDIT` signatures verified with PR #390 and therefore is **not valid evidence of a FIFO regression on the merged #390 firmware**. This sound timing fix does not change FIFO ownership; user must flash the new branch's normal `esp32-cyd` build for the next test.

## Root cause

The native `EspNativeMonsterAmbience_service` intentionally chooses exactly one highest-subtype new monster in a rendered activation group for sound, matching the original game. However its `sightSprite` / `sightHoldUntilMs` guard tracks **only that sound winner**. `EspNativeGameplayMonsterAttackVisual_service` calls `EspNativeMonsterAmbience_sightSettling(attackerSprite)`, so an concurrently newly activated zombie has no guard although it is still covered by that one detection cry.

## Fix / preserved invariants

- Preserve **one and only one highest-subtype sight sound per render activation batch**, same original 14×12 sound ID matrix, RNG private to audio, and 350ms presentation guard.
- Store four bounded, short-lived activation-ordinal ranges, not one winner sprite. When a sound is published, its entire newly activated ordinal cohort becomes eligible for sight settling. The existing AttackVisual guard now delays *any* attacking member of that cohort; attack probe and player turn remain pending, gameplay RNG untouched.
- Independent overlapping groups keep distinct deadlines. At bounded capacity, a fifth simultaneous group extends the most recently activated range (conservative hold instead of losing a live guard). Expired slots are reused. Zero heap allocations, no new threads, no audio file reads, no SD/PAK/ZIP work, no changes to monster world, render sprites or save ABI. SOUND OFF and restored activation prefix do not create sight holds; families with no sight cry do not gain artificial delay.
- Host `audio_monster_ambience_host.c` now checks the exact Zombie+Imp case (one Imp cry, two guarded monsters), same-frame Imp+Pinky, 350ms expiry, independent overlapping batch deadlines, capacity coalescing, SOUND OFF, SAVE/LOAD restored prefix, map reset. Existing `audio_monster_sfx_all_host.py` still asserts original sound IDs and unchanged animation sound timing.

## Validation contract

1. CI **push + PR** builds normal/inverted/trace/bringup and host suites.
2. Flash actual branch's **normal `esp32-cyd`** firmware. In Entrance, open the room with Zombie subtype0 and Imp subtype3 (the previous log's same-frame activation), listen for one detection cry clearly before the first Zombie attack animation; expect `[MONSTERAMBIENT] SIGHT sprite=264 ... newlyActive=2 guardOrdinals=0..1 guardMs=350` (ordinal positions are scenario-dependent), followed by `[MONSTERSFX] SIGHT-HOLD probe=... sprite=220 ...`, and only then `MONSTERATKVIS ARM sprite=220`.
3. Repeat Malwrath alone and Pinky plus other same-frame monsters. No extra sight cries on subsequent frames, no attack/retaliation duplication, no lag when no sight cry.
4. Watch `[AUDIOINTENT] AUDIT` and confirm no FIFO-overflow regression; `[SFXGEN] DROP`, music `underruns/recoveries`, heap8, reset, `shapeData=mediaTexels=NULL`. Do not treat old log with 99 overflows as a post-#390 test.
5. Post-test documentary commits **only after material PASS**. Do not merge automatically.

The user-reported sprite rendering anomaly remains outside this strictly audio-presentational milestone.

## Hardware validation — 19 November 2026 (bounded CYD PASS)

User feedback: “Cool t'as meme corrigé le son du tir du zombie !! … pas entendu le cri du imp … pas sûr qu'il y ait un cri par monstre … c'est carré l'enchaînement cri et combat.” This is a **positive subjective pass of the ordering**, not a requirement to create per-monster additional cries. The attack sound WAV and its pose+150ms emission are **unchanged** by this patch: delaying the previously unguarded zombie first attack makes the existing sound distinct from the detection.

Capture: `platformio-device-monitor-261119-134918.log`; **1,630 lines / 203,315 bytes / SHA256 `1542312bd402fc70274ac1a9382c496883527abfc21585f82f0c7c755c31afa6`**. True classic CYD: ESP32-D0WD-V3 / 4 MiB flash / zero PSRAM (boot lines 12–18); displayed alternate panel inversion=off. The Serial has **no embedded git SHA or PIO environment**, so code HEAD attribution follows the user test context, not a firmware-build attestation.

### Exact source-to-playback route

1. L1304–1312: selecting the secret room snaps open two nonregular lines 68 and 67; `[MONSTERACT] ACTIVE sprite=220 subtype=0` (Zombie, ordinal0) and `sprite=264 subtype=3` (Imp, ordinal1) arrive **in the same render batch**. **Exactly one** `[MONSTERAMBIENT] SIGHT sprite=264 mType=3 id=5070 newlyActive=2 guardOrdinals=0..1 guardMs=350`. This is intentionally Imp's sample and not a missing separately scheduled Zombie cry; original one-highest-subtype selection unchanged.
2. L1313 and 1334: `[SFXGEN] START id=5070` then `END id=5070`, 27,342 output frames, no playback drop. At L1317–1330 **two doors each publish and play SFX 5063**, overlapping the sight interval. This is a plausible audible reason for not distinguishing the Imp cry; the log **proves the pipeline played the sample but cannot prove perceived audibility**.
3. L1331–1336: Zombie probe1 delivered, `[MONSTERSFX] SIGHT-HOLD probe=1 sprite=220 guardMs=350` before `[MONSTERATKVIS] ARM probe=1 sprite=220`; the Imp's cry also reaches `SFXGEN END` before Zombie pose ARM. This is the regression's core pre/post witness.
4. L1338–1344: Zombie emits **unchanged** attack `id=5046` `timing=pose+150ms`; `[SFXP1] MIX id=5046` covers all 11,466 output frames; then final-idle and probe complete. A second Zombie attack follows at L1381–1390, also `id=5046`, with no *second* sight cry (correct once-only behavior). L1348/1394 two successful native retaliation commits. L1406–1428 Zombie killed; L1603–1624 player attacks the Imp later, `5047 + 5085` START/END, but Imp itself does not attack in this capture.
5. Overall log: **one SIGHT batch / one SIGHT-HOLD / two ATTACK id5046**, 17 `SFXGEN START` and 17 matching `END`, **zero** `SFXGEN DROP`; 11 SFXP1 MIX and 3 SFXP2 MIX. `[AUDIOINTENT] OVERFLOW=0`, `CURSOR-GAP=0` occurrences, two handoff `AUDIT` both queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 pending=0 (menu/intro, **not** final gameplay teardown); 33 `PUBLISH` plus one `STOP_ALL`. All nine ENTRANCEMUSIC STREAM probes `underflows=0 recoveries=0 maxSilentFrames=0 gapsOver500Ms=0`; two MENU/INTRO FINAL `underruns=0 recoveries=0`. `RAMBUDGET RESERVE ... HEADROOM_OK`; heap8 gameplay stable at 56,576 B over later sampled period; no panic/WDT/monster visual rollback marker found.
6. Coverage limitations: capture ends **in gameplay** after the Imp is hit, not at MENU/EXIT; no `[AUDIOINTENT] AUDIT` at gameplay track close, no teardown/memory-release proof. Only this **Zombie+Imp** cohort validates the new hardware guard; multiple later simultaneous cohorts/saturation, a solo Malwrath/Pinky on this firmware, SOUND OFF, LOAD restore and independent hardware attacks by each member are **host-tested or previous-firmware-only**, not proven by this one log. Serial can't instrument acoustic masking. Rendering anomalies outside this PR.

### Merge boundary

Code HEAD tested by user context: `0a9403a1b9399b03029e196802d86750063f5a92`. CI success at that HEAD:
- push [#44518564458](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44518564458)
- pull request [#44518631598](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44518631598).

After user test, **Markdown-only** report edit(s); no source changes. The repository's `main` advanced independently after PR creation (last observed `2e8f070cddbd4409c222e9d9c6f4fad4ec7e7193`); reconcile any actual GitHub PR mergeability/conflict before merging, retaining this exact-code hardware evidence distinct from newly integrated changes. **Do not merge without explicit user request.**



---

<a id="record-8fcf77a68d4b1bf9"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P1_PENDING_CYD.md:1`

# CREDITS-AUDIO P1 — gain and quiet title handoff (pending CYD)

Base main 7fa63d798b3e1f1addfe59f13e2737d328e4a35f, includes LEVEL-UP-UI #517 and credits #516. User reports M_DOOM quieter than other tracks and audible output off/on between credits and title. Prior final credits log and P4b startup capture show Core0 worker joined, GPIO26 detached, DAC pad off before engine initialization, then separate cooperative title PDM startup. Physical cause of pop not yet proven.

Scope: credits-only gain 250->300%, using existing monotonic limiter and master volume; gameplay/title/SFX remain unchanged. On requested credits stop, Core0 produces two PCM blocks (960 samples, 43.5ms) with linear fade to zero and queues four silence blocks (87ms of audio); every write/event is bounded, no second file or worker. Failure still joins and releases. Reassert existing idle DAC midpoint after join when SOUND ON, before engine startup and file cleanup. For cooperative title startup with an active idle bias, keep DAC through I2S install/zero-prime and release immediately before GPIO routing. Other cooperative routes unchanged. This is a muted handoff, NOT continuous music or a retained I2S driver; brief electrical reconfiguration still occurs. No new RAM audio buffer, partition, asset or SD layout change. Keep graphics cache priority, join-before-close, gate off, no PAK pin for credits. Test host mix gain/fade and production source ordering; no local firmware or hardware claim.

Test esp-cyd-inverted: cold boot SOUND ON, listen to volume, scrolling and transition; expect Core0 PLAY gain=300, DRAIN PASS fadeBlocks=2/2 zeroBlocks=4/4, HANDOFF bias=ON, CREDITS_SCROLL cleanup, title route primed and title PLAY gain=250; no audible pop, no scrolling regression. Touch skip also, SOUND OFF boot silent, title navigation/LOAD and ordinary gameplay audio unchanged. Inspect Core0 error counters, heap floors and cleanup. No merge authorization.



---

<a id="record-526b0b5dd0083e80"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P2_PENDING_CYD.md:1`

# CREDITS-AUDIO P2 — unified Core0 boot/title/intro (pending CI/CYD)
P1 real log 261207-141303, SHA 24863a972a0d9d4147e4c95552fd307b426d9027: 300% audible change not accepted. Credits 410880 frames, rawPeak12609 musicPeak29637 limited9171, no overflow/DMA/SD errors. Title cooperative PDM still overflow2 gap402ms, separate driver install, user requests single engine. P1 bias workaround insufficient.
P2 credits-only gain 400%, existing soft-knee limiter with bounded 400% ceiling; others 250%. Normal credits completion/touch requests fade+zero drain then retains installed I2S and GPIO26 on Core0; driver auto-clears TX descriptors to silence during boot initialization. Core0 task joined, File closed, SD gate off, raw reserve/cache released. Main starts title using same Core0 runtime and adopts existing queue/driver; no DAC disable/RTC deinit/pin reroute/install on reuse. Failed startup releases parked driver on original core via IPC; fallback/corrupt credits do not park. Actual electrical continuity requires CYD. Title is one-shot: no rewind, final partial block zero padded and full DMA reserve drained; EOF joins worker, existing idle policy remains. Story M_IN_CIT also uses Core0, loops as before. No world pin or SFX for all non-world routes. Production PCM16 gameplay path unchanged; legacy diagnostic paths retained. Added SD gate coverage for UAC BMP open/read/close and PAK SD open/entry/range/close; no gate held across LCD or join. No new asset or partition changes. No local build or hardware result claimed. Test normal boot full/skip, SOUND OFF, title one-shot, HELP/OPTIONS/LOAD, new game story, gameplay. Expect PARK/REUSE, no PDM-GAME PLAY for title/story, zero audio errors, no unexpected loop or pop. No merge authorization.



---

<a id="record-3b819b4b99dc21c2"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P3_PENDING_CYD.md:1`

# CREDITS-AUDIO P3 — credits gain and intro owner continuity (pending CI/CYD)

Hardware P2 witness platformio-device-monitor-261207-142418.log, firmware 9bf7ed1a622697bea085ae2a27b6fe9d6fcd4026, esp-cyd-inverted. Credits 400% rejected by user as too loud. PARK/REUSE observed (lines 52–62,157–162), same PDM driver across boot. Credits zero overflow/DMA/short writes/SD misses, musicLimited35515/410880. Title Core0 one-shot no loops, zero overflow/DMA/short writes but three reserveEmpty/SD misses (line248), no physical silence guarantee. Story prestart plays 2880 samples then stops LOAD_START_BEFORE_BSP before INTROCLK ARMED, opens same file again (lines474–505); no SD misses or DMA errors. Actual user heard one microcut. Intro final explicit handoff joins normally (542–560); gameplay starts Core0 with pinEpoch6 (778).

P3: credits-only gain350%, existing limiter, other routes250%. Resident reset stops only runtimeTask with nonzero runtimePin, preserving the unpinned intro prestart across Startup_reset; no new state/flag, unchanged explicit stopIntroAtHandoff before map loading and pinned-worker join-before-residentEnd. Add actual leaf host fixture with pinned/unpinned/no-worker cases. Keep credits PARK/REUSE unchanged. As secondary preventive improvement, UAC BMP reads are split into <=4096-byte transactions with existing checkpoint between chunks; targets observed title reserve depletion, exact cause not proven. No new buffers. P2 push CI failed ARCH-RC4 extracted range fixture missing EspSdAudioGate declaration; include actual host gate header and src include path, preserve all parity and adverse cases. No local build/hardware result claimed.

Test full credits volume, transition title, quick START while title playing and slow START after title EOF, advance all story pages, then Entrance. Expect one M_IN_CIT PLAY, INTROMUSIC RETAIN resident-reset, no LOAD_START_BEFORE_BSP during intro arm, explicit INTRO_EXIT_BEFORE_MAP at final Continue. Recheck title reserveEmpty/SD misses and gameplay. No merge authorization.



---

<a id="record-fc34e4ea5f6215a9"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P4_CYD_PARTIAL.md:1`

# CREDITS-AUDIO P4 — physical partial acceptance, 7 December 2026

Exact normal inverted firmware 20ee50ea344c607b54fbb888d91e5226a003a249; log platformio-device-monitor-261207-145533.log (719 lines). User: "Ca m'a l'air propre !" One cold boot, full four credits pages and title, HELP pages 0/7/14/21, return, OPTIONS root and return, title natural EOF, complete story, fresh Entrance. Three complete Core0 streams: credits 410880, title 410880, story 242400 = 1064160 submitted frames; all overflow/dmaErrors/shortWrites/sdWaitMiss/reserveEmpty/clipped zero. Credits gain350, others250. PARK/REUSE observed (52–60,164–165); title one shot loops0 (378–385); story single PLAY and RETAIN (428–436), explicit INTRO_EXIT_BEFORE_MAP (484–491). Menu read-only flash fast path elapsedMs0 (160); HELP opens no SD PAK index in observed interval, still SD wallpaper/font override. Boot flash verified 241 entries, payload2452554, FNV4eb90778, no erase/write. HELP back main FNV4f35a6a4, Options back same. Entrance runtime arena c3882516, shapeData/mediaTexels NULL, first visible world, Core0 pinned epoch3, heap8 48844 at last heartbeat; no gameplay stream report yet. No actual LOAD selector, save, combat or EXIT after gameplay in this capture; specifically the new post-EXIT read-only re-admission slow path remains untested. P3's 27 reserve misses were after EXIT, not an identical A/B route. No claim of complete acceptance.

P4 push/PR CI 47835275940/47835290477 failed historical PERF-GAME-P2Z extracted readRangeCore fixture missing EspSdAudioGate declaration. Add real host gate include and src include path only, no production or asset changes. Main advanced to 06d5562b6c83f400306922c38246d75869efb771 (24 commits behind, overlapping audio P9). Do not merge until integrated with current main and final EXIT->HELP/LOAD test and CI pass. No merge authorization.



---

<a id="record-1372d10ca2133e22"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P4_PENDING_CYD.md:1`

# CREDITS-AUDIO P4 — menu storage parity with gameplay (pending CI/CYD)

P3 hardware log platformio-device-monitor-261207-144540.log, SHA 1ea1ee141e616d1220cea4330e789fbf49a684b9, esp-cyd-inverted. Credits350%, PARK/REUSE confirmed, 0 DMA/SD misses, intro single PLAY with RETAIN, 108480 submitted, 0 misses. Gameplay including HUB/system before EXIT 440640 submitted, 0 overflow/errors/short writes/SD misses/reserveEmpty (595). User reports HELP microcuts. After EXIT resident teardown clears mapFlash runtime, title starts Core0, HELP uses SD c.bmp and PAK SD index opens (646–651,699–701). Title after EXIT 11 reserveEmpty/SD misses at 220800 submitted, 27 by 410880, zero DMA errors and overflow. 27*480/22050=587.8ms inserted PCM silence in aggregate, not a measured continuous cut nor attribution of every miss to HELP. Core0 remains running.

P4: after old audio joined and before new title starts, if active verified flash already available return immediately. Otherwise read committed header, build fresh authoritative SD index plan and reuse existing full flash verification (no stage, writes, or erase). Clear boot/target handoff proof bits; preserve no resident world, no pin, no retained gameplay cache. Bad header/index/payload or insufficient memory fails closed to existing SD path. Extra verification latency measured as MENU-PAK READONLY elapsedMs; expected no repeated scan for HELP opens. Keep SD overrides, split font/wall reads into <=2048-byte seek/read pairs and bounded urgent refill yield at unlocked main transaction boundaries; existing MainGuard checkpoint unchanged, no new buffer or driver. No changes to gameplay mixer, credits gain, partition or graphics. Add real existing fake-NOR recovery cases for menu admission/corruption/owner rejection and structural tests. P3 CI failed Root-J2 historical main.cpp parity due P2 orphan-output cleanup line; exact inverse added, historical SHA unchanged. No local build/hardware claim.

Test: from cold boot open HELP promptly with title active, return and repeat after EXIT from Entrance, scroll and return, exercise OPTIONS and LOAD selection. Expect MENU-PAK READONLY backing=flash writes=0, no PAK SD index opens during HELP if verified flash available; reserveEmpty=0 and sdWaitMiss=0 on the complete title trace, no audible cuts, same scene. Intro one PLAY/RETAIN, credits350%, gameplay SAVE/LOAD unchanged. Track exit latency separately. No merge authorization.



---

<a id="record-e78364b0748b0b89"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P5_PENDING_CYD.md:1`

# CREDITS-AUDIO P5 — integration with AUDIO-PDM P9 (pending CI/CYD)

Main 06d5562b6c83f400306922c38246d75869efb771, previously tested P4 20ee50ea344c607b54fbb888d91e5226a003a249; P4a 3bb98cb11fa84481919d8cd5f486107afb36c333. User explicitly authorized synchronization and merge. Merge main into the existing agent branch, preserving both histories. All nonoverlapping P4a paths retained. Seven overlapping audio/test paths integrated by base-relative edits; preserve P9 wide mix/final limiter, adaptive 4/8 source reserve and capacity-aware SAVE prefill, route runner and intermission retry; retain P4 credits gain350%, park/reuse, finite title and intro owner, menu read-only flash and bounded SD access. P9 adaptive reserve applies to newly unified title/intro as well when the existing heap guard admits it (credits remain four blocks). Both host test sets retained. No production hardware evidence on the combined tree yet. Prior P4 cold boot HELP and intro accepted, EXIT->HELP remains untested. Final combined CI required before merge; no bypass.



---

<a id="record-343efe130a51e636"></a>

**Retained source:** `ESP32/MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md:1`

# CREDITS-AUDIO P6 — scoped physical CYD PASS

- PR [#520](https://github.com/Kharn27/DoomRPG-RE/pull/520); branch `agent/esp32-credits-audio-polish-p1`; tested code `fa65f08cf4c7a939cbc1ec21f99508dd267c3b30`.
- Main base `06d5562b6c83f400306922c38246d75869efb771`. Normal hardware environment `esp-cyd-inverted`; classic ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM.
- Serial capture `platformio-device-monitor-261207-160929.log`, 126887 bytes, SHA256 `809f8c16c68e2a0c066c4d08123560a1f5e4af3d6d0c532cd1f740cd56fa933a`. User listening report: clean, except music stops during loading and starts again in Entrance.

## Material observations

| Scenario | Evidence |
| --- | --- |
| Cold credits -> title | full four pages, fade 2/2 and zeros 4/4, PDM PARK then REUSE, title ready in 72 ms |
| Natural title EOF -> START | 408576 source frames, 410880 submitted, loops=0, PARK; reader closed, worker joined; later START active=0, intro REUSE and ready in 72 ms |
| EXIT -> HELP -> BACK -> START during title | clean resident teardown, menu ready, HELP flash preview and back; title drain 2/2 + 4/4, PARK, REUSE and intro ready in 69 ms |
| Intro lifetime | both resident resets retain unpinned worker; first frame FNV c2918c77; both final Continues dispose transient assets |
| Entrance twice | MAPRT 14095 B / c3882516; flash HIT, no erase/write; load presentation lifetimes 1399/1669 ms; M_STALKS prestart ready before first visible world, 127/128 ms |

Six completed Core0 tracks (credits, two titles, two intros, first Entrance) total 1,203,360 submitted frames; each final reports overflow=0, dmaErrors=0, shortWrites=0, sdWaitMiss=0, reserveEmpty=0. Second Entrance still live at capture end; not a completed final witness. Credits gain 350%, title/intro/gameplay 250% as logged. Music limiter activity is not a DMA error. Three PDM PARK and three REUSE, no intervening detach during those specific handoffs.

## RAM / boundaries

Both Entrance loads: LAZY_POST 65536 B, HEADROOM_OK, before audio 67552 B, after audio startup 49640 B. Alive in first/second Entrance 48828/49084 B. shapeData/mediaTexels=NULL; map ownership native. Credits scratch freed; title and intro reserve 7680 B, Entrance reserve 3840 B. No new heap floor relaxation.

## Known limitation (not a P6 regression)

INTRO_EXIT_BEFORE_MAP explicitly joins worker, closes WAV and releases PDM output; idle DAC midpoint resumes. L0 defers target music throughout loading for exclusive SD/BSP ownership; L1 opens M_STALKS at READY. This explains the user's remaining audible silence. A parked silent driver alone would not maintain music. The 1399/1669 ms loading screen lifetimes are not exact silence durations. Continuous loading music would need a separate bounded SD arbitration and RAM qualification across cache HIT/MISS, fresh START, LOAD and map changes. Do not silently relax the existing loading contract.

## Qualification limits

P6 PASS limited to the two observed title-to-intro paths and cold credits, with SOUND ON. HELP after EXIT functionally exercised; no independent acoustic HELP measurement. No physical SOUND OFF, early credits skip, confirmed LOAD, flash MISS, runner or full game regression in this log. Push/PR CI for tested code were still in progress at review (runs 47849518078 / 47849538547); recheck before merge. No firmware changes in this evidence commit; no new merge authorization inferred.



---

<a id="record-9bad61f51133118b"></a>

**Retained source:** `ESP32/MILESTONE_PR319_SDL_F15_INERT_AUDIO_BOOT_CYD_PASS.md:1`

# SDL-F15 — bootstrap audio SDL et FluidSynth factices retirés — PASS sur classic CYD

**Date :** 11 novembre 2026  
**PR :** [#319](https://github.com/Kharn27/DoomRPG-RE/pull/319)  
**Issue :** [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269)  
**Branche :** `agent/esp32-sdl-f15-inert-audio-boot-retirement`  
**Base `main` exacte (après fusion F14 #318) :** `d7d62425a8c8bc91361d18e5519b303370187bc8`  
**Commit firmware candidat CYD :** `ae2c0fd81516284045e77ebf0a9ee518ec1b77eb`

## Périmètre et propriété des systèmes

Un seul TU C productif modifié : `ESP32/src/engine_stubs.c`, suppression de la **variable globale `FluidSynth_t fluidSynth = {NULL, NULL, NULL};`**, simple façade desktop non consommée, et de l'init audio SDL **`SDL_InitAudio(void) {}`** vide. Les **`SDL_CloseAudio()`** et **`SDL_Close()`**, leur ordre d'appel depuis `DoomRPG_Error`, `DoomRPG_FreeAppData` et `exit(0)` **restent exactement inchangés** pour préserver Root-J6. Source et ABI desktop `src/SDL_Video.h` conservent la spécification de comportement. Audio natif en `AUDIOINTENT backend=silent` ; pas de pipeline I2S, BLE/A2DP, charge audio ou fermeture runtime ZIP réintroduits. Les chemins PAK/SD, cartes, joueur, gameplay, rendu et framebuffer unique `PlatformVideo` ne changent pas.

## Vérification automatisée du code testé

L'oracle `ESP32/test/sdl_f15_inert_audio_boot_host.py` inverse exactement les deux retraits dans la **source intégrale** puis vérifie le blob Git original **`8cf67bc7c31c5982e1f343b30663df9dba1dd594`**, indépendamment confirmé par l'API GitHub Git Blob. Il rejette les deux anciens symboles `fluidSynth` et `SDL_InitAudio` dans **359 fichiers C/C++/headers natifs** et dans chacun des trois ELF Xtensa. F14 doit inverser F15 avant son propre SHA historique ; F13 et F12 inversent F14 en chaîne. Les tests Root-J6 (4096 cas C réels de teardown), tous les autres oracles natifs et les trois builds sont conservés.

CI du candidat `ae2c0fd81516284045e77ebf0a9ee518ec1b77eb` : [push #43088387854](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088387854), [PR #43088464166](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088464166), **SUCCESS / 148 étapes chacun**. Résultats : normal `esp32-cyd` **859321B flash / 80736B RAM statique**, bringup **882053/80880B**, trace **877445/80776B**. Tailles **inchangées vs F14** : l'éditeur de liens excluait les symboles inertes ; aucun gain de RAM dynamique, latence ou son revendiqué.

## Véritable preuve matérielle — Serial normal `esp32-cyd`

**Source :** `device-monitor-261111-204308.log`, **1816 lignes / 208236 octets**. Trois premières `[ALIVE]` précèdent `rst:0x1 POWERON_RESET` et le nouveau démarrage complet ; **une seule séquence reboot**, aucune relance ou erreur fatale après.

1. **CYD, PAK et rendu :** ESP32-D0WD-V3 rev3, 2×240 MHz, 4MB flash, **0 PSRAM** ; SD 240MiB, PAK **241 entrées**, rendu 160×120 RGB565 = **38400 octets** et nearest-neighbour x2 320×240. `Render_t 108B`, `Game_t 0B`, `DoomCanvas_t 36B`; CORE/LAYOUT/PRERENDER/RENDERSTART/MAPPINGS/MENU READY. `AUDIOINTENT` reste `backend=silent`.
2. **Navigation et démarrage :** Options→VIDEO→BACK→Options→BACK, aucune modification durable des réglages dans ce parcours. HELP natif **112 lignes**, six `PAGE-DOWN`, assets `c.bmp` + aperçu PAK, BACK vers menu **FNV=1945fafa**. START→introduction entière→`INTRODISP READY recovered=34116B`→chargement natif Entrance `/intro.bsp` CRC32 **623f34e4**, arène immutable **14095B**. `shapeData/mediaTexels=NULL` avant/après.
3. **Gameplay complet :** **9 ouvertures de dialogue (8 `[DIALOG] OPEN`, 1 `OPEN-STANDALONE`), 9 fermetures** ; un dialogue de déplacement `opcode=26`, des reprises d'événements et **2 `[NOTE] APPEND`**. **4 `DOORANIM COMPLETE`**, **12 `PICKUPMINI START` et 11 `END`** ; la 12e miniature `logical=96` commence ligne 1735, puis HUB/EXIT est déclenché ligne 1740, teardown natif ensuite : absence du END liée à sortie sans attente, non erreur. Armes, objets, dialogues scientifiques, notes, portes et déplacements utilisés. SAVE/LOAD : **EXIT HUB** (sans écriture)→menu→**LOAD `/DoomRPG-ESP32-slot04.sav` V11 5604 B**, ressources, script, lignes, crates, automap, monstres/topologie/positions/activation/drops restaurés exactement, RESUME-VISIBLE. Combat Malwrath: **3 `MONSTERRETAL COMMIT`, 3 `MALWRATHPROJECTILE CLEAR`** avec animations 3-shot complètes ; second **EXIT HUB**→menu sans écriture.
4. **RAM et résilience :** **2× `HEADROOM_OK`**, marges `heap8` **28468B / 27656B**, `DMA` **69428B / 68616B** ; **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=1945fafa`**, checkpoint inchangé. **13** mentions `shapeData=0x0 mediaTexels=0x0` ; **0 panic, Guru, WDT, abort, [ERROR], [FAILED]**. Des messages `[NATIVEFRAME] BOUNDARY-INLINE` sont des diagnostics existants non fatals, sans changement démontré ici.

## Limites / décision

Ce test ne force pas `DoomRPG_Error`, OOM ou tout autre chemin fatal ; aucune comparaison A/B heap/performance ni visite exhaustive d'autres cartes. Le log Serial **n'imprime pas de SHA** du firmware, donc attribution au candidat via contexte de flash CYD utilisateur, non authentification du binaire.

**Décision : PASS matériel dans la frontière F15**. Ne changer **aucune ligne du firmware testé** après le log : seulement `MILESTONE_PR319_SDL_F15_INERT_AUDIO_BOOT_CYD_PASS.md`, `PORTING_STATUS.md`, `DOCUMENTATION.md`. Exiger CI finale push + PR success avant fusion #319. Après fusion, vérifier le SHA du **vrai main GitHub** puis auditer les consommateurs compilés `SDL.h`/`SDL_Video.h`/`SDL_Close`/`SDL_CloseAudio` et la frontière fatale Root-J6. Ne pas considérer SDL totalement retiré sans inventaire du binaire et des includes.



---

<a id="record-0c79352e711c57b4"></a>

**Retained source:** `ESP32/MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md:1`

# AUDIO-DOOR — SFX 5063 ouverture au premier frame, fermeture 5064 conservée : PASS matériel CYD borné

**PR :** [#387](https://github.com/Kharn27/DoomRPG-RE/pull/387) — 19 novembre 2026.  
**Code testé (HEAD branche d'après séquence de développement, non attesté dans le Serial) :** `30484489fe5d028a130dc7d2e1b466acc75fdfee`, base initiale `5712961c0c9355ab1196d88d8f4a1791b17a7681`. Le log ne contient **ni SHA Git firmware, ni environnement PIO** : la corrélation tient au contexte du test utilisateur. Le normal de production est `esp32-cyd`, pas le bringup.

## Contrat / cause / correctif

Le desktop `src/Game.c::Game_performDoorEvent` utilise le WAV natif `5063` lors d'un `OPEN 0→1` et `5064` lors d'un `CLOSE 1→0`, flags=0, priorité=2. La première implémentation PR #387 publiait `5063` à la fin des quatre frames d'ouverture ; la capture antérieure `platformio-device-monitor-261119-014401.log` montrait 4 frames totalisant **415 816 µs** avant `[AUDIOINTENT] PUBLISH resource=5063` et `[SFXGEN] START id=5063`. L'utilisateur constatait une forte latence d'ouverture, mais pas de fermeture.

La correction sur le même HEAD code utilise le petit `esp_native_door_sfx.c` : état **BSS borné à 8 lignes**, staging SELECT des **ouvertures admissibles seulement**, aucune publication speculative. Le propriétaire d'animation `esp_native_dynamic_line_render.c` publie `5063` **uniquement après le premier frame réellement présenté avec succès**, puis appelle le service audio coopératif `EspEntranceMusic_pumpGameplay()` sur le même task, PAK fermé. Après le frame 4, `finishSelect` évite toute seconde publication ; une ouverture non animée `SNAP` suit le fallback post-commit habituel. **La fermeture 5064 sur MOVE et HOLD/release reste au point de commit préexistant.** Pas de nouvelle allocation, buffer ring/ISR, fichier SD, boucle parallèle, mutation BSP, RNG, cadence monstre ou accès ZIP runtime.

## CI sur le code matériel testé

- [CI PR `44433054831` — SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433054831).
- [CI push `44433047532` — SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433047532).
- Le test C11 `ESP32/test/audio_door_sfx_host.py` compile le vrai propriétaire : staging sans audio, annulation premier frame échoué, deux ouvertures, unicité, fermeture tardive inchangée, fallback non animé ; les oracles historiques SDL-F18/F27/F28 reconstruisent exactement les anciens blobs par inverse mémoire limité. Ce sont des tests host, **pas** des injections d'échec réalisées sur CYD.

## Preuve matérielle — classic CYD ESP32-D0WD-V3 sans PSRAM

Fichier utilisateur `platformio-device-monitor-261119-020828.log` : **1 986 lignes, 257 251 octets, SHA256 `570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`**. Boot normal 4 Mo flash, PSRAM=0, écran RGB565 logique 160×120/38 400 B, affichage ×2 ; `shapeData=0x0`, `mediaTexels=0x0`.

**Première session NEW GAME / Entrance :** trois ouvertures régulières de la ligne 275 ; respectivement quatre frames RA2B avec première frame `totalUs=114090`, `90255`, `90879`. Dans **chaque** séquence : `[RA2B] FRAME` du frame 1 → `[AUDIOINTENT] PUBLISH resource=5063` → `[DOORSFX] OPEN-START ... phase=first-visible-frame` → `[SFXGEN] START id=5063` et `END` → frames RA2B 2, 3, 4 → `[DOORANIM] COMPLETE`. Un `5063` unique par ouverture, zéro replay en fin d'animation. Trois fermetures ligne 275 : `HOLD` → `[DOORSFX] COMMIT ... 5064` → `RELEASE` → `SFXGEN START/END` → animation complète. Aucun changement de cadence monstre ou de porte observé.

**Seconde session LOAD V11 slot04 :** quatrième ouverture animée (ligne 113), avec `OPEN-START 5063` et `SFXGEN START/END` avant `DOORANIM COMPLETE` ; une quatrième fermeture régulière `5064` (ligne 113), encore `HOLD→COMMIT→RELEASE→START/END→COMPLETE`. Deux `SNAP` non régulières lignes 112 et 111 publient chacun leur propre `5063` post-commit (deux `SFXGEN START/END`, pas un doublement). La capture RA2B s'arrête à 48 images et ne montre donc pas le premier frame de la quatrième ouverture ; l'ordre du hook est attesté par `OPEN-START phase=first-visible-frame` et les logs de l'animation.

**Compteurs globaux exacts :** `DOORANIM ARM=8`, `COMPLETE=8`, `HOLD=4`, `RELEASE=4`, `POST-MONSTER-COMPLETE=4`, `SNAP=2`. `DOORSFX OPEN-START=4` (animé), `DOORSFX COMMIT=6` (4 closes + 2 opens SNAP), `SFXGEN START=26` et `END=26`, `DROP=0`. `RAMBUDGET RESERVE HEADROOM_OK=2` ; en session heap8 `59072` B et plus grand bloc `45044` B sur observations régulières. `RESIDENTRESET empty=1=2` et `SYSEXIT MENU-READY=2` ; sauvegarde V11 **lue**, aucune écriture SAVE neuve démontrée. Aucun panic/Guru Meditation/WDT, `DOORANIM FAILED`, `MOVEEVENT FAILED`, `SFXGEN DROP`.

**Audio hors scope :** 6 STREAM `underflows=0`, cinq FINAL `underruns=0 recoveries=0 gapsOver90us=0`. **29 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`** dans la deuxième session après LOAD, comportement indépendant déjà suivi [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377). L'absence de sous-alimentation DAC ne prouve pas l'absence d'effets audio perdus par FIFO ; ce correctif de porte n'essaie pas de résoudre #377.

## Frontière du PASS / suite

**PASS matériel borné sur 5063/5064 et absence de duplication**, avec amélioration audible confirmée par l'utilisateur (« C'st mieux :) »). Le log ne valide pas l'échec injecté de première frame, la transaction CHANGEMAP, toutes les maps ou l'identité du firmware compilé. En particulier un son déjà joué après un premier frame réellement visible ne peut pas être annulé acoustiquement si un frame suivant échoue : c'est un choix local de UX, non une garantie d'atomicité sonore totale.

**Politique après PASS :** gel du code testé, commits suivants **uniquement documentation** ; intégration d'ARCH-RC15 PR #388 (déjà fusionnée indépendamment dans main) à valider en CI avant toute fusion. Le test matériel présent précède cette intégration logicielle ; aucune preuve CYD du firmware combiné n'est revendiquée.



---

<a id="record-61b724fc4636b280"></a>

**Retained source:** `ESP32/MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md:1`

# AUDIO #377 — FIFO AudioIntent avec ACK consommateur : PASS matériel CYD borné

**PR :** [#390](https://github.com/Kharn27/DoomRPG-RE/pull/390), issue [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). **Date :** 19 novembre 2026.

**Main de départ exact :** `73520c22afa0e849807cd75de3540d9a5f826d45`.
**HEAD CODE inchangé après le test :** `81a93de01c755491f26f6a1346d6f33e9fca17a0`. Il s'agit du code de la branche fourni à tester ; **le moniteur Serial ne contient ni SHA du firmware ni environnement PlatformIO**. La corrélation au binaire relève donc du contexte de la validation utilisateur, non d'un fingerprint inscrit dans le log. Le firmware attendu est le normal `esp32-cyd`.

## Preuve utilisateur : true classic CYD ESP32-D0WD-V3 sans PSRAM

Capture : `platformio-device-monitor-261119-111849.log` — **2 580 lignes, 341 990 octets**, SHA256 `60798a294eb57b2bbec0140bc1eb0851a2e1ab3bb46d9e0988a0222fbf11ec92`.

Scénario observé : démarrage, menu et intro, **NEW GAME Entrance**, destruction de caisses et tir 5046, ramassages 5060, dialogues avec PAK, portes animées 5063/5064, déplacements ; HUB/System EXIT → menu ; **LOAD V11 /DoomRPG-ESP32-slot04.sav** (5604 B, map 1) ; combats de monstres, audio ambiant/sight/idle, pickups, portes, HUB/System EXIT → menu. **2 RESIDENTRESET empty=1**, **2 SYSEXIT MENU-READY**, **2 RAMBUDGET HEADROOM_OK**. L'anomalie de rendu rapportée par l'utilisateur est explicitement **hors périmètre** et transmise à un autre développeur.

## Preuve FIFO : faux positifs éliminés, événements conservés

La capture antérieure `platformio-device-monitor-261119-020828.log` avait **29 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`** pour des intentions anciennes déjà consommées.

Nouvelle capture :
- **63 `[AUDIOINTENT] PUBLISH` + 2 `STOP_ALL` = 65 intentions** cumulées, sans reset de séquence ; **0 OVERFLOW**, **0 CURSOR-GAP** dans tout le log.
- Les **5 `[AUDIOINTENT] AUDIT`** affichent tous `queueOverflow=0`, `consumerCursorGap=0`, `audibleSfxDropped=0`, `pending=0`.
- **Audit final** (ligne 2555) : `consumed=59 handoffDiscarded=6 pending=0 sfxPlayedTrack=47 sfxRejectedTrack=0`. La conservation est exacte : **59+6=65** ; les six discards sont explicites aux frontières de sessions, pas des évictions silencieuses. La première session se termine `consumed=12 handoffDiscarded=3` (ligne 1281) ; le LOAD ajoute les 47 mixages SFX de la seconde session et 3 autres intentions hors gameplay.
- Un `[SFXP2] DEFER id=5060 reason=pack-lease-open` (ligne 923) est suivi par **`[SFXP1] MIX id=5060`** (ligne 937), après fermeture du dialogue. Le peek n'ACK pas prématurément l'intent différé.

## Preuve mixeur et musique (borne réelle)

- **39 `[SFXGEN] START` / 39 `[SFXGEN] END` / 0 `[SFXGEN] DROP`**, avec 7 démarrages/achèvements 5063 et 4 de 5064, ainsi que SFX monstres (5072, 5081, 5099, 5094, 5108 etc.).
- **19 `[SFXP1] MIX` complets** : 5 × 5046 et 14 × 5060 ; **0 `[SFXP1] DROP` et 0 `[SFXP1] PARTIAL`**. Le long effet 5045 est intégralement publié en 3 étapes `[SFXP2] CHUNK/CHUNK/MIX` : `17640/17640` output frames (lignes 1209, 1213–1214).
- `[DOORSFX] OPEN-START` 5 fois (première image confirmée des ouvertures régulières) ; total 7 × 5063 avec deux ouvertures SNAP ; 4 × 5064 fermeture, chacun `SFXGEN START/END`.
- **5 finales de musique** (`MENU_END_ONCE`, `INTRO_EXIT_BEFORE_MAP`, `MENU_ENTRY_REPLACE_PRIOR` deux fois, `MENU_ACTION_BEFORE_PAK`) : toutes `underruns=0 recoveries=0 maxSilentFrames=0 gapsOver90us=0 gapsOver500Ms=0`. **12 STREAM** avec `underflows=0`. Six clocks mesurées `22013 Hz`, dans le guard `20900..23200`.
- Dernières sessions Entrance : `M_STALKS.wav`, `maxPublishGapMs=466` puis `482`, **aucun gap >500 ms**, `maxSdReadUs <=4336`, `slowReadsOver20ms=0`. Le `M_DM2TTL.wav` de menu redémarre à chaque retour, sans lecteur SD concurrent ni ISR/ring supplémentaire.
- Le compte `audibleSfxDropped` mesure les rejets/partiels connus du mixeur : **0 ici**, mais cela ne constitue pas un enregistrement acoustique, et les logs seuls ne prouvent pas l'absence de toute anomalie subjective subtile.

## Portée et limites

**PASS matériel borné** pour la correction #377 : les fausses alertes de FIFO ne se reproduisent pas même après LOAD V11, aucun vrai burst non consommé ni perte PCM n'est observé, la consommation et les discards se réconcilient exactement, STOP_ALL/transition ne rejouent pas de sons périmés, musique stable. Aucune correction du rendu n'est faite. Pas de preuve d'un burst matériel volontairement >16 événements simultanés non traités : ce chemin **fail-open visible** n'a été exercé que par l'oracle host.

**Validation code initiale** : double CI SUCCESS sur le HEAD matériel `81a93de01c755491f26f6a1346d6f33e9fca17a0` :
- [CI PR #44439421061](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439421061)
- [CI push #44439414707](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439414707)

Après le test, seuls ce rapport, les index et les liens documentaires peuvent être modifiés. Il faudra relever la double CI documentaire **sur le SHA final** avant de déclarer la PR merge-ready. **Ne pas fusionner `main` sans demande explicite.** La clôture #377 est appropriée après fusion du correctif et conservation de ce rapport. La problématique séparée de sous-alimentation audio #382 reste hors scope.



---

<a id="record-609f44abdd086059"></a>

**Retained source:** `ESP32/MILESTONE_PR391_MOVING_PINKIE_DOOR_CLOSE_SFX_CYD_PASS.md:1`

# PR #391 — Pinkie BSP mobile visible et fermeture 5064 après premier frame : PASS CYD borné

**PR :** https://github.com/Kharn27/DoomRPG-RE/pull/391  
**Date :** 19 novembre 2026.  
**Branche agent :** `agent/fix-moving-monster-bsp-leaf-visibility`. **HEAD code testé attribué par contexte :** `78525ce7e5ae2032d054b09a2d7ab8fda678dd8c` (inclut l'intégration de ARCH-RC16 `main=2e8f070cddbd4409c222e9d9c6f4fad4ec7e7193`). Le Serial ne contient pas de SHA binaire ni le nom de l'environnement PlatformIO ; ne pas transformer la corrélation contextuelle en attestation du firmware.

## Défaut et contrat des corrections

Le Pinkie (map sprite 279, subtype 5) franchissait la porte 102 de Entrance et devenait invisible alors que sa position mutée restait attaquable. Le cache natif de feuilles BSP conservait la feuille de spawn ; `EspNativeGameplayMonsterMovementPublish_isProjected` permet au lecteur de visibilité de recalculer la feuille à partir des coordonnées projetées réellement possédées par le runtime, **sans enregistrer la valeur dynamique dans le cache de 2 Ko**. Les sprites immobiles conservent le chemin caché. Cartes de plus de 1024 sprites : lecture et calcul live bornés ; invalides : fail-closed. Aucun `shapeData`, `mediaTexels` ou cache map-wide réintroduit.

Lors d'un MOVE BACK sur la porte régulière 102, la collision logique était déjà fermée, mais `DOORANIM HOLD` préservait l'ouverture visuelle pendant le tour du monstre. Le 5064 publié au commit était donc audible trop tôt. Désormais le commit **stage** le 5064 uniquement dans `reserved[1]` du slot animateur existant de 8 octets, sans nouveau heap ; `RELEASE` suit toujours le tour du monstre ; le premier frame de fermeture correctement présenté consomme le cue une seule fois puis déclenche la pompe audio coopérative à PAK fermé. Le 5063 d'ouverture reste au premier frame réussi et les CLOSE sans HOLD gardent l'ancien commit. Aucune modification de collision, IA, ordre des tours, cadence RNG ni déplacement de monstres.

## Validation automatisée

- [CI push code intégrée #44530795604 — SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530795604).
- [CI pull request code intégrée #44530808665 — SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530808665).
- `ESP32/test/native_bsp_moving_sprite_visibility_host.py` : extraction des vrais corps C et oracle de déplacement multi-feuilles, rollback, sprites statiques, reset, capacité et mutant négatif.
- `ESP32/test/native_door_held_close_sfx_host.c` : vrais propriétaires C animateur/SFX, HOLD/RELEASE, premier frame, unicité même avec double commit, deux fermetures, échec frame, rollback et close direct.
- Les oracles historiques SDL-F24/F28 et l'ancienne fixture audio sont conservés par inverses exacts/stand-ins stricts pour leurs instantanés de source.

## Preuve matérielle — ESP32-2432S028R classic CYD sans PSRAM

**Capture utilisateur :** `platformio-device-monitor-261119-144824.log`, **839 lignes, 123 815 octets, SHA256 `3bdbfd3e96d69e33fe805457b1c129e97ed2ec6c1e5e55c1f3434f491e92290c`**. Boot ESP32-D0WD-V3 240 MHz, 4 Mo flash, PSRAM 0, framebuffer natif 160×120 RGB565 (38 400 B) / nearest ×2. MENU → LOAD V11 slot04 (5604B) Entrance `/intro.bsp` → action sur porte 102 et combat → HUB System EXIT → MENU.

1. **Ouverture saine** : `[DOORANIM] ARM line=102 open=0->1` ligne 431, `[DOORSFX] OPEN-START ... sound=5063 ... first-visible-frame` ligne 440, `[DOORANIM] COMPLETE` ligne 447.
2. **Pinkie en mouvement** : sprite 279 subtype5 `tile=377->345` attaque lors du SELECT_DOOR (ligne 465), puis `345->313` après BACK (ligne 531). La cible reste visible selon l'utilisateur (« Impeccable ») et sélectionnable en tile 313 après fermeture ; trois `MONSTERCOMBAT COMMIT` lignes 592, 670 et 723 : PV `13->9->4->0`, mort et unlink final. Cette capture n'est pas une preuve de toutes les positions/map BSP.
3. **Synchronisation critique de fermeture** : ligne 493 `ARM line=102 open=1->0`, 494 `HOLD ... visual=open`, 500 `MOVEEVENT COMMIT`, 501 `DOORSFX CLOSE-STAGED ... queued=no`, 502 et 509–548 `HELD-FRAME` au cours du tour et de l'attaque du Pinkie. Ligne 553 `RELEASE after-monster-turn`, **ligne 556 premier `RA2B FRAME` de fermeture présenté**, ligne 557 `AUDIOINTENT PUBLISH resource=5064`, ligne 559 `DOORSFX CLOSE-START ... phase=first-visible-frame`, ligne 560 `SFXGEN START id=5064`, ligne 561 `END`, ligne 565 `DOORANIM COMPLETE`, ligne 566 `POST-MONSTER-COMPLETE ... visual=closed`. **Une seule publication 5064** pour ce CLOSE ; aucun 5064 avant RELEASE/présentation. L'utilisateur confirme explicitement « Impeccable tu vas pouvoir fusionner ».
4. **Robustesse** : `RAMBUDGET ... HEADROOM_OK` ligne 287 avec marge heap8 23 252B. Heap8 59 752B puis 59 712B durant la session, largest8 45 044B. `RESIDENTRESET ... released=18008 ... empty=1` ligne 806, `SYSEXIT MENU-READY` ligne 836. `shapeData=0x0`, `mediaTexels=0x0` en entrée session et en sortie. `AUDIOINTENT AUDIT` ligne 813 : `queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 consumed=19 handoffDiscarded=3 pending=0`; STREAM et FINAL `underruns=0 recoveries=0`. Aucun panic, WDT, DOORANIM FAILED, SFXGEN DROP observé.

## Portée du PASS et règle d'intégration

**PASS matériel borné** : un scénario réel de fermeture avec Pinkie en mouvement/attaque, combat jusqu'à la mort, nettoyage et retour au menu. Pas de test CYD d'échec forcé de premier frame/rollback, de batch multi-portes, de plus de 1024 sprites, de toutes les cartes, ni de validation instrumentée acoustique ou d'identification SHA binaire. Ces frontières sont couvertes seulement en host lorsqu'indiqué.

Après ce test : **code gelé ; commits propres uniquement documentation**, puis intégration de l'évolution courante du `main` et double CI finale avant fusion demandée par l'utilisateur. Cette validation ne prouve pas un nouveau run CYD des commits intervenus parallèlement dans `main`.



---

<a id="record-0c635aa718ac23e8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:27`, `ESP32/DOCUMENTATION.md:27`

## AUDIO-PDM P10a — combined CYD runner PASS (7 December 2026)

[PR #522](https://github.com/Kharn27/DoomRPG-RE/pull/522), [physical evidence](MILESTONE_AUDIO_PDM_P10_COMBINED_QUALIFICATION_PENDING_CYD.md). Exact embedded SHA `26874f91f528e7816744b539f068b1ac8ef8767e`, esp32-cyd-test-runner-inverted, merged main base 019b35d07e12f5d3038b451facf5ecf01dc54a96 (#520/#521). Cold log 261207-170718: AUDIO SD GATE 1/1, AUDIO NATIVE 4/4, FULL 102/102, total 107/107, fail/skip/unsafe0. Nine production Core0 finals 3973920 frames/8279 TX, zero DMA/overflow/short writes/SD wait misses/final clips/SFX rejects; nine exact mixed cues and complete owner handbacks. Junction cold retention472 B, exact replay; other first-use retentions save200 B/PDM36 B, 104/107 exact case heap releases. FULL sampled min heap46948 largest36852 runner stack1276 B; production worker min1892 B. Entrance/Sector2 reserve0 in runner, steady playback only; no SAVE stress claim. CI push 47857612053 / PR 47857626668 SUCCESS. Docs-only after test. Remaining normal gameplay qualification and unassigned soundtrack routes not certified. No new runner profile or guard changes; issues #507/#261 remain open.




---

<a id="record-6155e3fcee03478a"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:31`, `ESP32/DOCUMENTATION.md:31`

## CREDITS-AUDIO P6 — title-to-intro transport, scoped normal CYD PASS (7 December 2026)

[PR #520](https://github.com/Kharn27/DoomRPG-RE/pull/520), [physical evidence](MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md). Tested embedded SHA `fa65f08cf4c7a939cbc1ec21f99508dd267c3b30`, `esp-cyd-inverted`, base `06d5562b6c83f400306922c38246d75869efb771`. Cold credits complete, title natural EOF and confirmed START, then EXIT -> HELP -> BACK -> START while title is playing. Three PDM PARK/REUSE pairs; title early-stop drain 2/2 fade + 4/4 zero blocks; both intro prestarts ready, resident reset retains unpinned worker. Both Entrance starts ready before world present, flash HIT, 0 erases/writes, 67552 B pre-audio / 49640 B after audio, 48828/49084 B observed alive. All six completed Core0 tracks report zero DMA errors, overflow, short writes, SD wait misses, reserve empty; final gameplay track still running at capture end. User reports clean transition except expected silence while loading. L0/L1 loading playback remains deferred (1399/1669 ms presentation lifetimes), old intro worker and driver released before BSP; no continuous music during loading or crack-free intro-to-world/EXIT transport claim. SOUND OFF, touch-skipped credits, LOAD and flash MISS not exercised. P6 code frozen; documentation-only follow-up; CI and merge authorization remain separate.




---

<a id="record-33e88507e3c80433"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:39`, `ESP32/DOCUMENTATION.md:39`

## LEVEL-UP-UI P3a — normal CYD visual/audio PASS (7 December 2026)

PR [#517](https://github.com/Kharn27/DoomRPG-RE/pull/517), [physical evidence](MILESTONE_LEVEL_UP_UI_P3A_CYD_PASS.md). Tested embedded SHA `497bf17d3d74f79f0d0832edaaab67231f9703e2`, esp-cyd-inverted, main base `7c53bc73f881f3c606e3b211c21d53e15886c5b2` includes PR #513. Native level 2->3 +7 XP; one app-flash physical draw 88613 us, 30/30 bands, 11/11 health rows, FNV 936899a1; two retained logical repaints with zero LCD writes/asset SD reads. P2a three physical draws totaled 1225166 us. User confirms no more microcuts. Scratch 5120 B freed; zero extra resident artwork RAM. CONTINUE accepted at logical 82,108, world/HUD restored without turn; no outside-button tap observed in this capture (host hit-boundary fixture passed). Core0 PDM second gameplay session through modal and close: zero overflow/DMA errors/short writes/SD wait misses/reserve empty. App partition enlarged 0x140000->0x170000, raw PAK moved 0x150000->0x180000 and reduced to 0x270000; one expected rebuild after layout migration, second load reuses verified PAK with zero writes/erases, 90112 B raw headroom. Normal inverted 1389141/1507328 B and inverted runner 1467373/1507328 B flash, CI push and PR jobs green. No physical runner/full regression claimed. Post-test change docs only; no merge authorization.




---

<a id="record-a260d226eb66b336"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:47`, `ESP32/DOCUMENTATION.md:47`

## AUDIO-PDM P9c — normal CYD adaptive SAVE reserve acceptance (6 December 2026)

PR #515, exact normal inverted firmware `0f92f1e7747c0dc01cad805d1180e9c614429e0f`, main `5e1860d38c0309ad5a2512a3dd0ef14d3f7af739`, log `platformio-device-monitor-261206-212428.log`. User acoustic acceptance: « Impeccable !! Wow t'es un magicien !!! ». Push CI 47696874988 / PR CI 47696880087 SUCCESS. Two Junction V12 slot08 overwrites and reload succeed, both expanded 7680B sessions; Sector1 uses 3840B, credits stay 3840B. Four Core0 FINALs: 2848320 frames / 5934 TX, zero overflow/DMA errors/short writes/SD wait misses/reserve empties; maxGap46900us, worker min stack2020B. FAT final backup removal 158287/156727us, reserve 7->0 both, no effective reserve miss. Eleven mix clips in Sector1; cooperative title overflow1 and gapsOverReserve remain, distinct from Core0. Credits 134 frames, 614400 pixel bytes, all blocks released, EXEC exact, heap8 133044->132572. All four Core0 task/pin/file/gate handbacks complete; heap equality not asserted. No empty-slot or low-memory SAVE exercised, no all-map admission claim. [Detailed evidence and pending targeted runner gate](MILESTONE_AUDIO_PDM_P9C_ADAPTIVE_RESERVE_PENDING_CYD.md#physical-acceptance-6-december-2026). Preserve tested production code; AUDIO SD GATE1 and AUDIO NATIVE4 next before P9d. No merge authorization.




---

<a id="record-2ac9f88133105bfa"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:51`, `ESP32/DOCUMENTATION.md:51`

## AUDIO-PDM P9b0 — FULL99 three times CYD PASS (6 December 2026)

PR #515, exact runner `879b736490402fe0c3070ae14c442db96b2d5df6`, inverted, main 5e1860d38c0309ad5a2512a3dd0ef14d3f7af739. Log platformio-device-monitor-261206-202924.log: one POWERON_RESET, three FULL99 = 297/297 PASS, no FAIL/SKIP/UNSAFE. 293 exact root handbacks; cold SAVE -200B, LOAD UI -444B, route -28B, historical PDM -36B; root112904->112196, all 198 warm cases exact. Junction replay72960->72932->72932; context-held root111764->111736. 13 complete production sessions, 5740800 frames/11960 TX, 13 SFX5063 mixed, zero overflow/DMA/short writes/SD misses/reserve empties/clipping; maxGap28074us, min worker stack1892B. Runner min heap46976 largest36852 stack1452. Credits fixture 6/6 PASS (header/clock, not actual normal boot). Push CI 47690724726 and PR 47690730875 SUCCESS. No new normal/acoustic log, no all-map admission claim. Route choices pending; continue independent save latency improvement, preserving V12 atomicity. No merge authorization.





---

<a id="record-842bcec02d58edea"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:56`, `ESP32/DOCUMENTATION.md:56`

## AUDIO-PDM P9a5 — FULL97 twice CYD PASS (6 December 2026)

PR #515, exact runner `1c0ecf8ce4673a3dee0a1c88f13ba91c4fb21369`, inverted, log platformio-device-monitor-261206-194641.log. CI push 47672261695 and PR 47672269486 SUCCESS. One POWERON_RESET, FULL97 twice = 194/194 PASS, 0 FAIL/SKIP/UNSAFE. 190 exact root handbacks; cold SAVE -200B, LOAD UI -444B, production route -28B, historical PDM probe -36B; root112936->112228, all 97 second-run handbacks exact. Junction audio replay72992->72964->72964; context-held root111796->111768, all other route cleanup exact. Nine production 20s sessions, 3974400 frames/8280 TX, nine SFX5063 mixed, zero overflow/DMA/short/SD miss/reserve empty/clipping, maxGap27995us, worker stack2032B. Full heapMin47008 largestMin36852 stackMin1420. No new acoustic verdict from user, no claim of allocation origin, no all-map admission claim. Main has since advanced to credits-scroll integration; combined runner must be revalidated. No merge authorization.




---

<a id="record-126b39ec80fd757f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:60`, `ESP32/DOCUMENTATION.md:60`

## AUDIO-PDM P8f — delivered to main, CYD acoustic acceptance (6 December 2026)

PR [#508](https://github.com/Kharn27/DoomRPG-RE/pull/508) merged at `85ae0ac16c2f86da479253cb07af3ddd53525d6a`, exact tested tree of `989c613825172cc96dfc50f0cf40bc690f973db1`. Push 47649249386 and PR 47649255654 SUCCESS, historical SDL-F27 unchanged oracle PASS. [Physical evidence and remaining gates](MILESTONE_AUDIO_PDM_P8F_SECTOR2_ROUTE_PENDING_CYD.md#physical-p8f--delivery-acceptance). Normal inverted CYD: Junction slot08 V12 LOAD, real transition 9->3 (BSP4), Sector2 M_E2M2 PCM16/22050/250%, PRESTART125ms, combat, slot07 V12 SAVE, clean menu exit. Two Core0 FINALs total1652640 frames, zero overflow/DMA errors/short writes, three reserve misses (~65.31ms cumulative) around SAVE, 158 mix clips, min stack2012B; both complete owner handbacks. Axe crate sound accepted by user, not traced in this log. Title cooperative overflow1, combined FULL97 twice and historical AUDIO NATIVE failures remain outstanding; no full audio closure. Next branch `agent/esp32-audio-pdm-polish-p9` from actual merged main: retain guards and save transaction, baseline TNR before tuning; do not merge follow-up without authorization.




---

<a id="record-c74f6d9daf65ddcd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:64`, `ESP32/DOCUMENTATION.md:64`

## CREDITS-SCROLL P1f — visual/audio CYD + CI PASS (6 December 2026)

PR [#516](https://github.com/Kharn27/DoomRPG-RE/pull/516), [final physical evidence](MILESTONE_CREDITS_SCROLL_P1_CYD_PASS.md), [SD contract](SD_BOOT_CREDITS.md). Exact clean firmware `59004d80eb0c389303cdd2410c6e943fdf12b63a`, base main `85ae0ac16c2f86da479253cb07af3ddd53525d6a`, env esp-cyd-inverted. User accepts visual/audio result and authorizes merge (« J'adore :) On va pouvoir fusionner »). Two cold boots: 4 x 320x240 RGB565 pages, four 3000ms holds and three ~2040ms vertical moves, 45–46 frames/move (~22.2 FPS), 136–137 total frames; 614400 pixel bytes read once per sequence; 17 cache blocks / 255 rows (5 word-only EXEC blocks), 15 rows prefetched per hold. M_DOOM PCM16 on existing Core0 PDM worker, 406560 submitted frames per boot, zero overflow/dmaErrors/shortWrites/sdWaitMiss/reserveEmpty/clipped, joined and SD gate OFF before engine startup. Heap8 133044 -> 23784 -> 132572 (472B residual difference, not established leak); EXEC 163428 -> 163428, ownedBlocks=0, largest8 at engine startup 86004. Normal title starts, stable idle >37 minutes, title route reports one overflow/gap over reserve (not a credits worker error; attribution unverified). Silent P1e visual PASS previously; original PAK fallback physically exercised on P1d; P1f touch/SOUND OFF/invalid BMP/gameplay launch and physical runner not exercised in final log. Push CI 47680997703 and PR CI 47681003550 SUCCESS on exact P1f. Final post-test changes documentation only; user-supplied BMP and seven WAV assets included, no claim of routing/validation for those seven tracks. No runtime ZIP or added persistent image cache.




---

<a id="record-1afd7b9dbc6248cd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:242`, `ESP32/DOCUMENTATION.md:238`

## AUDIO-427 P1 — SFX indépendants de la musique : CYD PASS fonctionnel (1 décembre 2026)

PR [#495](https://github.com/Kharn27/DoomRPG-RE/pull/495), [preuve et limites](MILESTONE_AUDIO_427_SFX_ONLY_PENDING_CYD.md). Candidat `d55f10f1ee7a940e7e20abc5719cee5dc27fee23`, main intégré `9d9b1fc58d22e4f747b7ff18fb88ec90a02f27a0`, CI push 46620829741 / PR 46620837407 SUCCESS. Classic CYD profil alternate-panel inversion off, Junction LOAD V11 slot01 → Sector2 fresh → menu. SFXONLY midpoint, ring 16384, file CLOSED, zero music SD reads, IRQ0 gameplay, 22024Hz, prestart1042ms, heap8 53524 après IRQ puis 52256 en jeu/largest36852, six tâches. 18 SFX mixés (14 START/END, 4 MIX), zéro rejet/drop/overflow/gap FIFO, 2 intents finaux non joués explicitement écartés au retour menu. DAC non128=181568, producteur non128=0. Réserve : 25520 underrun frames au démarrage (1 recovery, ~1.16s), compteur stable ensuite sur ~47s; cause probable scan diagnostic SFXP0/P3 après prestart en route none, à confirmer. Pas de WDT; cleanup IRQ0 puis menu IRQ1, shapeData/mediaTexels NULL. PASS fonctionnel accepté par utilisateur, pas de claim zéro-underrun; WAV manquant/invalide, SOUND OFF/ON et pickup modal non exercés sur ce log; host gates PASS. Ne pas modifier le firmware après test pour cette fusion. Issue #427 résolue pour silence sur carte sans musique, réserve startup et mid-stream I/O restent distinctes.

---




---

<a id="record-fda0dcf9159304ab"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:284`, `ESP32/DOCUMENTATION.md:280`

## AUDIO-INTER R3 — CYD + CI PASS (30 novembre 2026)

PR [#489](https://github.com/Kharn27/DoomRPG-RE/pull/489), [milestone et preuves](MILESTONE_AUDIO_INTER_PENDING_CYD.md). Candidat firmware `3cd596d5b2f87488051c2b8eca6bd526630632bf`, CI push 46407956275 / PR 46407966749 SUCCESS. Menu → LOAD slot06 Entrance → M_INTER avant présentation du résumé → ACK avant BSP → Junction M_DEAD : PASS CYD et accord visuel utilisateur. Préstart INTER 1106ms, readyToPresentMs=66, 95998 frames consommées, zéro underrun/recovery/gapOver90us, ring16KiB unique, heap8 post-ring 47084 / largest32756, retour67872 à ACK, Junction ready=1. Garde post-ring 45KiB (46080), préflight et contiguïté inchangés. Chargement silencieux par design. Test borné à une transition, pas de boucle EOF, SOUND OFF ou faute de présentation matériellement exercés. Aucun changement de code post-test.

---




---

<a id="record-0e72a57055017f66"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:412`

## AUDIO-S1-P1 — Sector 1 natif : PASS matériel CYD borné (22 novembre 2026)

[PR #428](https://github.com/Kharn27/DoomRPG-RE/pull/428) / [issue #427](https://github.com/Kharn27/DoomRPG-RE/issues/427) / [rapport](MILESTONE_AUDIO_S1_P1_SECTOR1_CYD_PASS.md). Le routage **map catalogue 2 / BSP loadMapId 3** lance `M_E1M3.wav` depuis la microSD, via un seul lecteur SD / ring 16 KiB / DAC2 / mixeur FIFO existants. Le log matériel `platformio-device-monitor-261122-111340.log` (SHA256 `8532cc2abc4a2abe0f524bf24ff480b644065e56e98b1ad09d0875b067dcb7ae`) démontre `WAV_OK → PLAY → PRESTART ready=1 beforeWorldPresent=1`, **23 SFX joués**, porte 5063/5064, pickups 5060/5057, `0 underrun/recovery`, zéro overflow/gap/drop FIFO, `HEADROOM_OK`, EXIT propre et retour musique menu ; `shapeData/mediaTexels=NULL`. Code testé par contexte `319b340024e03c1d568350342569205a474174d2` (SHA binaire absent du Serial). Les **15 WAV** restent sur `agent/esp32-audio-s1-wav-assets` (commit `2eac3ad75c4abff91a523762c791ef6b3ba89c81`), **hors PR code-only**, audit format 15/15 SUCCESS. P2 SFX-only sans musique **reporté** ; pas de test artificiel de piste invalide demandé. Après PASS : changements docs-only, CI finale requise.

---




---

<a id="record-ea39020860fea8f4"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:418`

## AUDIO-PICKUP #419 — Shotgun 5057 original, pré-modale : **PASS CYD borné** (22 novembre 2026)

[PR #422](https://github.com/Kharn27/DoomRPG-RE/pull/422),
[issue #419](https://github.com/Kharn27/DoomRPG-RE/issues/419),
[preuve et limites](MILESTONE_AUDIO_PICKUP_419_PENDING_CYD.md).
Le moteur natif publie désormais après commit **5060** pour objets,
munitions, Axe et Fire Ext, **5057** pour les armes à feu (Shotgun,
Chaingun, Super Shotgun, Plasma, Rocket, BFG, doublons), conformément
à `src/Entity.c::Entity_touched`. Le même propriétaire audio PCM/FIFO
garantit le handoff avant bail PAK du dialogue standalone, sans
nouveau thread, buffer ou lecteur SD. Oracle C/C++ réel et tests
historiques préservés ; **double CI code SUCCESS** sur
`c73081f391aea2c7392ba76db7491187b5dde9f2`,
[push #44998917701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998917701),
[PR #44998922207](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998922207).

**Log matériel** `platformio-device-monitor-261122-084424.log`,
**1 209 lignes / 149 083 B**, SHA256
`bf62f2f473b360416ad74d720f40a6a5049689f5e07ffd31f12c7e84de14ec27` :
LOAD V11 slot09 Entrance, Axe tile655 `5060` 9 702/9 702
frames, `HANDOFF id=5060 MIXED ack=1` avant dialogue ;
**Shotgun tile659 `5057` 11 907/11 907 frames,
`HANDOFF id=5057 MIXED ack=1` avant dialogue** ;
munitions toujours `5060`. 18 MOVE, 2 TURN, 4 portes finies,
2 combats et 4 pickups, pas de crash/WDT, `HEADROOM_OK
margin8=11976`, `shapeData/mediaTexels=NULL`, 3 STREAM musicaux
avec `underflows=0 recoveries=0`, `heapAlloc=0` SFX.
Retour utilisateur « impeccable » et autorisation de merge.
**Limite :** capture s'arrêtant en gameplay : aucun FINAL/AUDIT
audio post-LOAD ni EXIT/reset, Fire Ext et doublons non couverts
physiquement ; ne pas inventer ces validations. Code gelé post-CYD :
**docs-only** avant merge. Le bilan ancien #419 dans RC24 reste une
observation historique, pas l'état actuel.

---




---

<a id="record-f1fec336a4c64e05"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:478`

## FIRE-VIS-P1 — restitution additive des feux : **PASS visuel CYD borné, audio corrigé par #415** (22 novembre 2026)

[PR #417](https://github.com/Kharn27/DoomRPG-RE/pull/417), [campagne #416](https://github.com/Kharn27/DoomRPG-RE/issues/416). Code candidat testé par contexte de branche **`99fed594f62d8f20d368eea4991228b4dca34d3c`** (aucun SHA de firmware sérialisé). `Entity_initspawn()` legacy attribue `renderMode=7` aux vrais `eType==10`; le natif ne sélectionnait que les IDs 136/137/144. `EspNativeFireVisual_mapMode` force désormais l'additif **sur les feux BSP non-CROSS seulement**, sans modifier les autres sprites, le mode RGB565 existant, les compagnons glow, la profondeur, les masques, les interactions ou la cadence. Aucun nouvel état retenu, framebuffer, décodeur ZIP ou allocation runtime. Les tests hôte compilent les fonctions de lecture PAK/raster réellement utilisées ; BSP/CROSS/SDL-F28 restent PASS. Double CI du code : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44907139324) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44907144744), avec builds normal/inverted/bringup/trace.

**Vrai classic CYD, firmware normal par protocole utilisateur :** log `platformio-device-monitor-261122-044800.log` (**1115 lignes, 140037 octets, SHA256 `4c877e17827ef928c17abde0ff499fc8b0a53020dbe8a1b27e2594c6695b4709`**). Retour direct utilisateur : « Ça rend mieux c'est clair ». LOAD V11 slot09 → Entrance, 48 frames RA2B, 15 MOVE validés + 1 MOVE bloqué, 4 portes terminées, 4 `FIRE-COMMIT`, 2 `HAZARD COMMIT` + 1 `HAZARDPASS COMMIT`, retour SYS EXIT propre. Une réserve `HEADROOM_OK` (margin8 **12444 B**, heap8 **69788 B**, largest8 **47092 B** au préflight), `shapeData=0x0 mediaTexels=0x0`; aucune trace de panic/WDT. **PASS visuel limité aux flammes observées et interactions associées**, pas une preuve de comparaison pixel à pixel avec le legacy : les 48 frames signalent `glows=0`, donc aucun halo de lampe prouvé dans ce parcours. Empreintes réelles des quatre phases feu toujours indisponibles sans lecture du PAK original ; cadence réservée à FIRE-VIS-P2.

**Audio : incident historique observé avant le merge #415, résolu sur le vrai CYD par AUDIO-LOAD-V11.** Notre log FIRE-VIS-P1 sur ancienne base voyait `M_STALKS.wav` trouvé, puis `FAIL-HEAP` après LOAD ; la PR #415 désormais fusionnée a abaissé **uniquement** la réserve post-ring de 49 152 à 47 104 B, maintenu le ring de 16 384 B et démontré `PRIMING heap8=48568 → PLAY → PRESTART ready=1` sur vrai classic CYD (`platformio-device-monitor-261121-143238.log`). Ce sont deux PASS matériels **indépendants** ; la combinaison après rebase nécessite la CI intégrée et aucun PASS matériel combiné n'est revendiqué. Après notre test FIRE, le code propre à FIRE-VIS-P1 est inchangé, seuls les commits documentaires ont suivi. Ne pas confondre preuve visuelle FIRE, validation audio #415 et intégration CI.

---




---

<a id="record-17bf40932bc9aff4"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:488`

## AUDIO-LOAD-V11 — musique après LOAD V11 : **PASS CYD borné, double CI code SUCCESS** (21 novembre 2026)

[PR #415](https://github.com/Kharn27/DoomRPG-RE/pull/415), [rapport hardware et limites](MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md). Depuis main `b6a910d699a69688d94f75d02f55a0ec8f0d7499`, le garde heap8 **post-allocation** du ring audio 16 KiB baisse de **49 152 → 47 104 B**, sans changer préflight, contiguïté, SD, DAC ni allocations. Candidat code `d8e81d3315f023beccf49dcafbf70dde5857af8f` ; vrai C testé avec bornes et 13 mutants. Double CI complète code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904289067) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904292214).

**CYD réel** : `platformio-device-monitor-261121-143238.log`, 2565 lignes / 308501 B / SHA256 `2b91d882d0eafb1093d1b5c7c4769ffe6e13dc5b6a624d7fd6ceda1a8eeef309`. START/Entrance `ready=1` ; EXIT propre ; LOAD V11 **slot04** / 5604 B `restored-exact` ; `M_STALKS.wav PRIMING` avec **heap8 mesuré=48568** et `largest8=31732` ; `PLAY`, `PRESTART ready=1 failClosed=0` ; ~44 s de jeu avec **0 underrun / 0 recovery**, 34 SFX mixés après LOAD, puis EXIT propre, musique menu prête. Deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY`, `shapeData/mediaTexels=NULL`, aucun panic/WDT ni `FAIL-HEAP`. **Attention** : `gapsOver90us=2`, `maxPublishGapMs=513 gapsOver500Ms=1` sans underrun ; un seul LOAD réellement exercé dans cette capture, pas deux LOAD consécutifs ni toutes cartes. Firmware sans SHA Serial ; attribution au HEAD candidat par contexte. **Post-test docs-only**, double CI documentaire finale à revérifier, pas de merge automatique. RC24 PR #414, indépendant.

---




---

<a id="record-0584537f09a14c50"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:572`

## AUDIO #377 — FIFO AudioIntent acquittée par le consommateur : **double CI code + PASS matériel CYD borné** (19 novembre 2026)

[PR #390](https://github.com/Kharn27/DoomRPG-RE/pull/390), [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) ; [rapport CYD détaillé](MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md). Base réelle `main=73520c22afa0e849807cd75de3540d9a5f826d45`, code HEAD testé selon contexte utilisateur `81a93de01c755491f26f6a1346d6f33e9fca17a0` (**Serial sans SHA firmware ni environnement PIO**). La FIFO bornée 16×8B conserve le peek non destructeur ; le consommateur acquitte seulement après traitement de STOP_ALL / SFX, et le changement de track purge explicitement les intentions de session. Vrai overflow d'un burst non lu reste visible, distinct de `consumerCursorGap` et des rejets PCM. Double CI de code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439414707) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439421061), avec host FIFO 64 événements / burst 20 / STOP / LOAD et compilations natives.

**CYD :** `platformio-device-monitor-261119-111849.log`, **2580 lignes / 341990 octets, SHA256 `60798a294eb57b2bbec0140bc1eb0851a2e1ab3bb46d9e0988a0222fbf11ec92`**. NEW GAME Entrance → SFX caisses/ramassages/dialogue/portes → EXIT/MENU → LOAD V11 slot04 5604B → SFX monstres, portes, pickups → EXIT/MENU ; **63 PUBLISH + 2 STOP_ALL = 65 intentions, 59 ACK + 6 handoff-discard, pending=0, overflow=0, cursorGap=0, PCM-drop=0** sur 5 AUDIT ; **39 SFXGEN START/END sans DROP, 19 SFXP1 MIX, 5045 long SFXP2 complet, 7× 5063 et 4× 5064**, defer 5060 PAK puis MIX réalisé. Six clocks 22013Hz ; 12 STREAM `underflows=0`, cinq FINAL `underruns=0 recoveries=0`, deux RESIDENTRESET `empty=1` et deux SYSEXIT ; `HEADROOM_OK` deux fois. L'anomalie de rendu indiquée par l'utilisateur est **hors scope**, traitée par un autre dev. PASS borné par les logs de pipeline et le retour du testeur, pas une preuve acoustique instrumentée ; burst matériel >16 non consommé seulement testé en host. Après test **docs-only** ; vérifier double CI finale avant merge explicite, ne pas merger `main` automatiquement.

---




---

<a id="record-40576773d63c03bb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:596`

## AUDIO-DOOR — PR #387 : original 5063 ouverture au premier frame, fermeture 5064 inchangée — **PASS matériel CYD borné** (19 novembre 2026)

[PR #387](https://github.com/Kharn27/DoomRPG-RE/pull/387) ; [rapport détaillé](MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md). Code testé selon le contexte utilisateur `30484489fe5d028a130dc7d2e1b466acc75fdfee` (**SHA binaire non présent dans Serial**), double CI code **SUCCESS** [push 44433047532](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433047532) / [PR 44433054831](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433054831). Publication du `5063` après le **premier frame d'ouverture régulier physiquement présenté**, avec service immédiat du mixeur coopératif au point sûr PAK fermé : plus d'attente des quatre frames ; stage SELECT strict, déduplication au commit, fallback post-commit des lignes non régulières. `5064` conserve ses points de publication de fermeture.

**Capture CYD** `platformio-device-monitor-261119-020828.log`, **1986 lignes / 257251 octets / SHA256 `570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`** : **3 ouvertures ligne 275**, chacune `RA2B frame1 → OPEN-START 5063 → SFXGEN START/END → frames2..4 → COMPLETE`, **3 fermetures** HOLD/COMMIT 5064/RELEASE/COMPLETE ; après LOAD V11 slot04, **ouverture/fermeture ligne 113** et 2 SNAP non régulières (chacune 5063 post-commit). **8 ARM/COMPLETE, 4 HOLD/RELEASE, 4 OPEN-START, 6 DOORSFX COMMIT (4 close + 2 SNAP), 26 SFXGEN START/END et 0 DROP, 2× HEADROOM_OK, 2× RESIDENTRESET empty=1 et SYSEXIT MENU-READY**. Heap8 gameplay ~59 Ko, `shapeData/mediaTexels=0x0`, aucun panic/WDT ; STREAM `underflows=0` et FINAL `underruns=0 recoveries=0`. **29 AUDIOINTENT OVERFLOW après LOAD** : hors périmètre, [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377), pas preuve d'un jeu audio sans perte d'intents. Utilisateur « C'st mieux :) ». PASS limité : ni erreurs de frame injectées ni fusion ARCH-RC15 prouvées sur hardware ; CI d'intégration après mise à jour avec main requise.

---




---

<a id="record-23c766e783d181bb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:665`, `ESP32/DOCUMENTATION.md:642`

## AUDIO-MENU-M1 + MONSTER-SFX-ALL — PR #365 : PASS CYD borné, 17 novembre 2026

[PR #365](https://github.com/Kharn27/DoomRPG-RE/pull/365), [rapport audio matériel](MILESTONE_AUDIO_MONSTER_SFX_ALL_PENDING_CYD.md), [rapport menu](MILESTONE_AUDIO_MENU_M0_PENDING_CYD.md). Firmware audio effectivement observé : `033617a3691b9384c1ec20acedf092783c9b644a`, rebasé ensuite sur le vrai main `51208686828b5887db54c00d2cc378010b1ad1ac` (PR #370 BOOT-LEGALS) par `30dd0f4f68bd79cd5ae16be78fe7b0795b460390`, en préservant 43 chemins audio et les ajouts BOOT-LEGALS dans trois fichiers communs. Rebase non testé physiquement séparément ; CI du nouveau HEAD à contrôler avant merge. Capture `platformio-device-monitor-261117-221926.log`, 1683 lignes, SHA256 `b0892983d52d6fba51f4fe455fad883fd2ae8c1a02b9f6465d14ca70fbf8ab83` : LOAD V11 slot04 Entrance, Malwrath/Pinky, sons de détection, tirs, douleurs, morts et retour menu. `M_STALKS.wav` : FINAL 2 454 411 frames (~111,3 s), **0 underrun, 0 recovery, 0 ISR gap >90µs**, ring minimum observé 12 589, 12 catch-up bursts, un intervalle de publication de 530ms absorbé sans underrun, lecture SD max 4328µs. **34 SFXGEN START, 34 END, 0 DROP**, dont effet 5046 via STREAM-FALLBACK sans perte. Les 35 traces AUDIOINTENT OVERFLOW signifient des évictions FIFO (pas une preuve de SFX audible manquant) ; **PAIN-HOLD absent dans ce parcours** (ne pas revendiquer sa validation), SIGHT-HOLD présent une fois. `RAMBUDGET HEADROOM_OK`, shapeData/mediaTexels NULL, heap8 gameplay min échantillonné 59 808B, sortie propre (ring/SD/timer fermés), aucun panic/WDT. L'utilisateur a refait une écoute et confirme l'impression d'avoir tous les sons, résultat satisfaisant. **PASS borné pour ce scénario** ; pas une preuve exhaustive des 14 familles, de tout Sector 1, de la fin naturelle du morceau menu ni de toutes les séquences de dialogue et de pixels. Aucune mutation gameplay/monde ajoutée au titre de cette validation.

---




---

<a id="record-e32aaefe8644ca8d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:697`

## AUDIO-LOAD-L1 — musique après loading, avant première image gameplay : PASS CYD borné (17 novembre 2026)

[PR #362](https://github.com/Kharn27/DoomRPG-RE/pull/362), code testé `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655`, log CYD `platformio-device-monitor-261117-013031.log` (SHA256 `952d8df08dd923eb806a2be66baed926041e29b43cbcdf3fdfcbbcc8bd679008`). En profil TFT `alternate-panel inversion=off` (compatible inverted, la capture ne fournit pas l'entête de compilation) : `TRANSITIONLOAD READY overall=100` puis `RELEASE elapsedMs=5446 frames=8` ; avant l'unique première présentation gameplay, catalogue SFX `P0=9/9`, `P3=83/83`, `ENTRANCEMUSIC PLAY M_STALKS gainDiv=15`, `LOADAUDIO-L1 PRESTART ready=1 elapsedMs=1092 beforeWorldPresent=1 queued=15784/16384`, et enfin `ENGINESESSION FRESH-VISIBLE`. Flash **REUSE HIT**, aucun transfert MISS. L0 : `maxVisibleGapMs=3493` contre ring `743ms`, `playback=deferred` pendant le loading ; ce gap **n'est pas** une preuve d'underrun DAC. Musique stable pendant au moins **90,289 s** : `underflows=0`, `recoveries=0`, `maxSilentFrames=0`, `gapsOver90us=0`, `minQueued=11928`, `maxReadUs=4279` ; deux pickups `5060` mixés, `heap8=60708 largest8=45044` stables en jeu, `shapeData=mediaTexels=0x0`. **PASS limité à START → intro → Entrance/REUSE HIT avec SOUND ON**. Non éprouvés dans ce log : SOUND OFF, LOAD, autre carte, flash MISS/copier SD→flash, teardown en fin de session et rendu comparatif physique ; capture arrêtée en gameplay. Le palier visuel à 100 % et la synchronisation subjective restent à confirmer par l'utilisateur. [Rapport détaillé L1](MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md). Deux CI code SUCCESS sur `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655` ; CI documentaire à revérifier après ce commit. **Pas de merge implicite.**

---




---

<a id="record-fbfddc8ab16545a2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:703`, `ESP32/DOCUMENTATION.md:680`

## AUDIO-SFX-P3 — catalogue complet des 92 WAV : PASS CYD (16 novembre 2026)

[PR #358](https://github.com/Kharn27/DoomRPG-RE/pull/358), [milestone P3](MILESTONE_AUDIO_SFX_P3_NATIVE_CATALOG_PENDING_CYD.md), code `45668f16804126632ff89f81ac572cc0a2414ff5` sur classic CYD `esp32-cyd`, log utilisateur `platformio-device-monitor-261116-211513.log` (16 novembre 2026). `[SFXP3] END scanned=83 p0=9 totalOriginalWav=92 present=83 pcm=83 ima=0 other=0 invalid=0 heap8=81624->81624 delta=0`. Les 9 WAV P0 sont aussi présents/PCM (9/9), soit **92/92 originaux PCM16 mono 8 kHz**, inventaire complet via PAK flash vérifiée, accès en-têtes ≤512B, sans heap/ZIP/SD SFX. 83 nouveaux WAV de 220 à 3780 ms ; **68/83 >697ms**, durée maximale approximative de lecture monobloc sous ring 16KiB avec lead 1024 frames à 22050Hz : P4 doit donc étendre la **voix segmentée** P2 (5045). Témoin dégâts joueur `5081` =1380ms, douleur monstre `5085` =800ms, `5089` =840ms, mort `5090` =740ms et `5138` =3780ms, sans activation sonore à ce jalon. Six `[SFXP1] MIX` 5046/5060, aucun drop/partial dans la capture. `[ENTRANCEMUSIC] STREAM` jusqu'à 51125ms, 1125807 frames, **0 underflow, 0 recovery, 0 gapsOver90us**, `minQueued=13933`, `maxReadUs=4417`, `heap8=59604` min en activité observée. Le log s'arrête **pendant le gameplay**, donc aucun `FINAL` ni teardown à revendiquer ici. Double CI du code P3 `SUCCESS` [PR 43871839966](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871839966)/[push 43871783941](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871783941). **PASS CYD P3 strictement pour le scan ; les sons ennemis restent à implémenter.** Demande utilisateur suivante : renforcer légèrement le volume relatif SFX ; ajustement distinct après cette preuve, avec un nouveau test CYD requis.

---




---

<a id="record-2c03ff4a1f51eb14"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:709`

## AUDIO-SFX-P2 — extincteur et volume SFX : PASS CYD sur #357 (16 novembre 2026)

[PR #357](https://github.com/Kharn27/DoomRPG-RE/pull/357), [milestone P2](MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md), **source testée sur classic CYD normal `esp32-cyd`** : `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0` (double CI du code SUCCESS [PR 43860394116](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860394116)/[push 43860383855](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860383855)). Retour Serial utilisateur du 16/11/2026 : **trois** `FIRE-COMMIT` (seq 91/95/99), chacun publie `5045`, mixage segmenté terminé `[SFXP2] MIX id=5045 totalMixed=17640` (0,8 s) sans `PARTIAL` dans les traces fournies ; l'utilisateur confirme entendre l'extincteur. Lors des acquisitions Fire Ext et Axe : `[SFXP2] DEFER id=5060` quand la page d'aide détient le PAK, puis `[SFXP1] MIX id=5060` après fermeture du dialogue. Musique simultanée jusqu'à `FINAL frames=1829217` (~83 s), **0 underrun / 0 recovery / 0 gap>90 µs**, lectures SD max **4298 µs**, RAM gameplay `heap8` min **57180 B**, `largest8=45044`, teardown `heap8After=127080`, `timer=OFF dacPad=OFF file=CLOSED`. `shapeData=mediaTexels=0x0` à la sortie. Aucun nouveau test de volume étalonné, de polyphonie ou de SFX ennemis ; intention `5081` publiée lors d'une attaque de monstre mais hors IDs jouables `{5045,5046,5060}`. **Prochaine étape : [issue audio globale #261](https://github.com/Kharn27/DoomRPG-RE/issues/261), sur une seule branche issue du vrai main après fusion #357.** Aucune mutation gameplay ni du volume musical à cette étape post-test documentaire.

---




---

<a id="record-082dfadd48d2f4c7"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:715`, `ESP32/DOCUMENTATION.md:692`

## AUDIO-SFX-P0 — inventaire original PAK PCM16 mono 8kHz : PASS CYD (16 novembre 2026)

[PR #352](https://github.com/Kharn27/DoomRPG-RE/pull/352) ; [milestone matériel](MILESTONE_AUDIO_SFX_P0_PAK_FORMAT_PENDING_CYD.md). Source testée `c7562863470f44fc040850b949fca2d6f429bfea`, log `platformio-device-monitor-261116-012759.log` (SHA256 `69fbc83544a4285c2ad9e6b1ce8b0b5c14cd5c26147361b98db3640410a7ce70`). Classic CYD 4Mo, sans PSRAM, firmware normal `esp32-cyd`. Les neuf WAV `5042/5044/5045/5046/5060/5061/5062/5065/5134.wav` ont tous un en-tête RIFF **PCM 16 bits, mono 8000Hz**, `dataOffset=44`, durées 320–1700ms. `[SFXP0] END present=9 pcm=9 ima=0 unsupported=0 invalid=0 heap8=81696->81696 delta=0` depuis flash PAK vérifiée, aucun playback SFX. La musique R2e indépendante reste fluide : **579956 samples (~26,3s), 0 underrun, 0 recovery, 0 ISR gap>90µs**, SD max 4124µs, heap8 min observé 59232B, retour 127152B, DAC/timer/file arrêtés, exit-to-menu propre. PASS P0 pour cet inventaire **partiel de 9 SFX**, pas encore SFX audibles ni preuve pour tous les sons du PAK. P1 : lire PCM16/8k via offsets PAK, mixer borné au producteur 22050Hz DAC2 avec musique sans allouer de fichiers entiers.




---

<a id="record-14385a9e1959234f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:757`, `ESP32/DOCUMENTATION.md:734`

## AUDIO-R2e — volume musical final retenu, PASS matériel CYD (15 novembre 2026)

[PR #350](https://github.com/Kharn27/DoomRPG-RE/pull/350) au-dessus de [PR #347 R2d](https://github.com/Kharn27/DoomRPG-RE/pull/347) ; [milestone R2e](MILESTONE_AUDIO_R2E_FINE_GAIN_PENDING_CYD.md), **firmware réellement testé** `63281d7aff25e549aaa5e6963d406d51b5fc3e2b`, log `platformio-device-monitor-261115-234914.log`. Gain mono PCM16 `/14` (+1,16 dB linéaire sur R2d), limitation douce ±96→±112 DAC, `witness=none`. Audio Entrance ~**49 secondes, 0 underrun, 0 recovery**, `pumpCalls=134`, `pumpReads=187`, SD lecture max **4165µs**, préfixe produit/consommé FNV `a69b262c`, DAC codes 23..236. RAM gameplay min observé **59232 octets** près de sortie, `largest8=45044` ; `FINAL` coupe timer/DAC, ferme SD et restaure `heap8=127152`. Gameplay déplacements, porte, dialogues, HUB OK. Utilisateur trouve le son « pas mal » et demande la fusion **des deux PR dans l'ordre**. *PASS fluide + volume accepté* ; « moirage » analogique léger pas éliminé ni diagnostiqué, pas de preuve sur WAV complet ~293s. Ne pas perdre le jalon R2d (pompe/ring/diagnostics). Ajouts post-PASS docs-only.




---

<a id="record-a8cb108344ed81b3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:761`, `ESP32/DOCUMENTATION.md:738`

## AUDIO-R2d — musique Entrance fluide sur vrai CYD, niveau/bruit à peaufiner (15 novembre 2026)

[PR #347](https://github.com/Kharn27/DoomRPG-RE/pull/347), [milestone matériel détaillé](MILESTONE_AUDIO_R2D_CYD_STREAMING_PASS.md), source testée `efae363b8a9c9b2976a4dd5f1f353b699c92c3f3`. Deux sessions réelles `M_STALKS.wav` Entrance (fresh puis LOAD V11), **1 564 383 + 800 251 ticks DAC** (~71 s + 36 s), **0 underrun, 0 reprise, 0 gap>90us**, pump inter-images vérifiée (**195/148 appels**), SD lecture max **4256 µs**. Deux `FINAL reason=SESSION_EXIT` avec DAC et timer arrêtés, fichier fermé, heap8 retour à **127152 B**. `heap8` gameplay minimum publié **56808 B**, `largest8` **45044 B**. Gameplay, dialogue, porte, attaque Malwrath stables, **aucun WDT/panic dans le log**. Retour utilisateur : mouvement fluide et aucun défaut de saturation, mais volume à 100 % encore un peu faible, léger bruit de « moirage » audible. **PASS transport, non PASS qualité finale ni piste 293 s intégrale**. Garder l'empreinte source R2d ; tout ajustement tonal/gain séparé, sans accuser DAC/WAV/backlight sans A/B. Pas de merge automatique.




---

<a id="record-0d98022656a0b9d8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:765`, `ESP32/DOCUMENTATION.md:742`

## AUDIO-R1l — timer PCM propre à froid, maintenant en gameplay actif : PASS matériel limité (15 novembre 2026)

[PR #342](https://github.com/Kharn27/DoomRPG-RE/pull/342) en draft, firmware normal `esp32-cyd`, vrai classic CYD sans PSRAM, HP 8 Ω ; code testé `9bdb8593427e0f788d7af2708616b69f9a40edf3`, [CI push 167/167 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43756187066), [milestone R1l](MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md). **Retour utilisateur : « Ca marche pas mal, pas vu d ralentissement »**. Le probe **n'est plus au boot** : premier gameplay Entrance, préflight 1 s DAC OFF, 8 s PCM 440Hz par timer TG1/T1 ISR IRAM → DAC2/GPIO26 sans I²S, sans DMA, sans lecture SD. `[AUDIOR1L] CLOCK measuredHz=15970 frames=16000` ; `FINAL status=PASS-TRANSPORT playedFrames=128000 toneElapsedUs=8016122 maxGapCycles=22977 gapsOver125us=0 maxIsrCycles=326 cpuMHz=240 heap8Before=84544 heap8After=84516 largest8=61428 timer=OFF dacPad=OFF`. À 240 MHz, **pire intervalle ≈95,74 µs** et **pire corps ISR ≈1,36 µs**, sans gap >125 µs. Déplacements et rotations, deux ramassages Armor Shard, porte et touche simultanés visibles dans le log ; pas de ralentissement signalé. Les dialogues et HUB apparaissent **après** la fin du son, pas comme tests simultanés.

**Statut strict : PASS transport + interactions gameplay concurrentes pour la tonalité bornée, appréciation auditive favorable ; pas de validation WAV/ADPCM, lecteur musique, endurance, sortie anticipée, ni de preuve de nettoyage après EXIT en cours de lecture.** L'ancien I²S/APLL grésillait malgré débit nominal 16kHz. Préserver GPIO25 tactile et les invariants `shapeData=mediaTexels=NULL`. La PR ne doit pas être fusionnée telle quelle (probes I²S/CW historiques encore dans l'arbre et API timer exploratoire) ; prochain jalon : ownership audio permanent, teardown/EXIT et buffers PCM bornés avant streaming SD.




---

<a id="record-52636f05b505ce34"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:771`, `ESP32/DOCUMENTATION.md:748`

## AUDIO-R1k — PCM direct au DAC : PASS acoustique à froid, gameplay encore non validé (15 novembre 2026)

[PR #342](https://github.com/Kharn27/DoomRPG-RE/pull/342) (draft, non fusionnée), [milestone R1k](MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md), firmware normal `esp32-cyd`, nouveau classic CYD HP 8 Ω sans PSRAM. **Résultat réel** : 440Hz I²S/APLL 16kHz `DONE` mais toujours grésillant périodiquement ; 440Hz **PCM généré par timer TG1/T1 → DAC2 GPIO26 sans I²S ni DMA**, **128000 échantillons en 8,009889s**, `PASS-TRANSPORT`, **propre à l'oreille** ; cosinus matériel 440Hz également propre. R1k utilise 400 octets de table sinus DRAM en ISR IRAM, pas de SD/ZIP/PSRAM, GPIO25 non touché. CADENCE préflight affichée 15838Hz biaisée par polling 10ms ; la régularité ISR/charge CPU n'est **pas encore** établie. I²S `measuredHz=16000 errors=0 dmaErrorEvents=0` et pourtant mauvais son. Boot suivant les tests : TFT, SD 240MiB, PAK 241, MENU_MAIN et ALIVE présents sans WDT dans l'extrait. **Validation limitée au coldboot : backend PCM durant gameplay, coexistence tactile/SD, buffers bornés et streaming musique restent PENDING ; PR non merge-ready.**




---

<a id="record-11c5cdaa2b33505f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1012`, `ESP32/DOCUMENTATION.md:937`

## SDL-F15 — bootstrap audio/FluidSynth factice retiré, PASS CYD (11 novembre 2026)

[PR #319](https://github.com/Kharn27/DoomRPG-RE/pull/319), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base réelle après fusion F14 **`d7d62425a8c8bc91361d18e5519b303370187bc8`**, firmware candidat matériel **`ae2c0fd81516284045e77ebf0a9ee518ec1b77eb`**. Un seul TU de production `ESP32/src/engine_stubs.c` : retrait du global **`FluidSynth_t fluidSynth = {NULL, NULL, NULL}`** factice et de l'initialisation **`SDL_InitAudio(void) {}`** no-op. Le moteur `native audio intent` demeure silencieux/différé ; **`SDL_CloseAudio()`**, son appel depuis `DoomRPG_Error`, **`SDL_Close()`**, Root-J6/ordre de destruction, `src/SDL_Video.h` desktop/oracle, `PlatformVideo`, framebuffer, PAK, jeu et audio expérimental #261/#301 inchangés. Oracle hôte F15 reconstruit le **Git blob C intégral pré-F15 `8cf67bc7c31c5982e1f343b30663df9dba1dd594`** indépendamment vérifié via GitHub ; **359 sources/headers** inventoriés et **3 ELF** sans les deux symboles ; inverse F14 appliqué avant ses propres oracles historiques F13/F12, et 4096 cycles Root-J6 réels conservés. CI initiales [push #43088387854](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088387854) et [PR #43088464166](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088464166) **SUCCESS / 148 étapes**, trois builds PlatformIO : normal **859321B flash / 80736B RAM statique**, bringup **882053/80880**, trace **877445/80776** ; **strictement identiques à F14**, aucun gain heap/performance prétendu.

**PASS matériel `esp32-cyd`**, Serial **`device-monitor-261111-204308.log` (1816 lignes / 208236B)**. Trois ALIVE du lancement antérieur précèdent une **unique séquence POWERON_RESET complète**, pas de reboot inattendu ; classic CYD ESP32-D0WD-V3 240MHz dual-core / 4MB flash / **0 PSRAM** ; SD **240MiB**, PAK **241** entrées, framebuffer **160×120×2=38400B**, `Render=108 Game=0 Canvas=36`. Options→VIDEO→BACK→Options→BACK puis HELP **112 lignes** avec **six PAGE-DOWN** et retour, MENU_MAIN FNV `1945fafa`. START→introduction complète→`INTRODISP READY recovered=34116B`→Entrance `/intro.bsp` CRC `623f34e4`, arena compacte **14095B**. **9 DIALOG OPEN (dont 1 OPEN-STANDALONE) / 9 CLOSE**, dont dialogue forcé opcode26 ; **2 NOTE APPEND**, **4 DOORANIM COMPLETE**, **12 PICKUPMINI START / 11 END** : 12e miniature (logique 96) débute juste avant sortie volontaire via HUB, pas de END à attendre après teardown ; combat Malwrath **3 MONSTERRETAL COMMIT et 3 MALWRATHPROJECTILE CLEAR**. HUB EXIT confirmé→`RESIDENTRESET empty=1`→menu→**LOAD V11 slot04 5604B** ressources/script/lignes/automap/monstres/topologie/positions/activation/drops restaurés→RESUME-VISIBLE→HUB EXIT confirmé→menu. **2 `HEADROOM_OK`**, marges heap8 **28468/27656B**, DMA **69428/68616B** ; **2 `RESIDENTRESET released=18008 empty=1`** ; **2 `SYSEXIT MENU-READY frame=1945fafa`** ; **13 observations** `shapeData=0x0 mediaTexels=0x0`, **0 panic/Guru/WDT/abort/ERROR/FAILED**. Les quelques `NATIVEFRAME BOUNDARY-INLINE` préexistants restent non fatals. Chemin fatal/OOM non forcé, pas de preuve de jeu sur toutes les cartes ni d'A/B temporel ; Serial ne présente pas SHA firmware, attribution par contexte du flash utilisateur. **Après PASS : documentation uniquement**, rapport [ici](MILESTONE_PR319_SDL_F15_INERT_AUDIO_BOOT_CYD_PASS.md).

---




---

<a id="record-7e753e2b71f627f7"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2683`

## PR #217 — clôture de branche : audio-intent natif + interfaces DOOM (16 octobre 2026)

**Source GitHub** : `main 4434e47a36b70826c401fc17a8b24d371789098c`,
branche `agent/esp32-retire-canvas-sound-abi`,
[PR #217](https://github.com/Kharn27/DoomRPG-RE/pull/217).
**Dernier SHA de code (firmware à merger)** :
`7c866696f4ce1d263b4a514544d7f83c06146d27`.
[CI de ce SHA : SUCCESS, 51 étapes](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38877111031)
(test hôte, builds `esp32-cyd` normal, bringup et trace, compiledb/ELF).
Ce SHA **n'est pas** le SHA du premier PASS audio :
`b6711e666965dfa7efb2017d18d6cff3ab68b5fc`.

**Couture audio initiale**, conservée depuis le premier PASS CYD :
`esp_legacy_doomcanvas_bridge.c` n'appelle plus `Sound_playSound`
ou `Sound_stopSounds` lors de l'entrée/sortie d'intro ;
`EspNativeAudioIntent_publish(5039, 11, 5)` et
`EspNativeAudioIntent_stopAll()` utilisent l'owner natif existant
de **8 B**. `STOP_ALL` est `resourceId=0, flags=0x80`.
Le backend reste **silencieux**, sans file FIFO garantissant
plusieurs intentions. L'audio audible, le stop à la sortie gameplay
et la politique d'interruption restent **hors périmètre**.

**Reprise UI native sur cette même branche, validée en revue
fonctionnelle par l'utilisateur et autorisée à merger :**

- **MENU_MAIN** : logo PAK original, peint par le chemin SDL natif
  existant, maintenant **étiré volontairement** de la source 108×74
  vers le rectangle logique `x=0, y=0, w=102, h=120` :
  bord haut à zéro, pleine hauteur 160×120, proportions non conservées,
  **aucun cadre** sur la zone gauche. Il ne faut ni réactiver le
  cadre des itérations précédentes ni rétablir l'ajustement proportionnel.
  La zone boutons reste seulement à droite : rail `x=102..159`,
  quatre cartes `x=104..157`, chacune 54×20 logiques,
  premières positions `y=13,38,63,88`, pas de 25.
  Focus/armement rouge DOOM, état initial visuellement neutre,
  **premier tap pour armer, second tap après relâchement pour confirmer**.
  `native_main_menu_160x120_layout.h` centralise les rectangles
  pour painter, hitboxes, Options→Back et retour LOAD `NO SAVE`.
  Repaint des cartes borné au rail ; même dispatch/actions.
- **PASSWORD / terminal** : habillage industriel RGB565 plutôt que
  monochrome, header à deux lignes nettes, suppression des deux
  fragments rouges décoratifs dans le champ de code, touches
  en relief et DEL/VALID différenciés. Seuls les glyphes **DEL**
  et **VALID** sont descendus de 3 px ; les zones 3×4 restent
  identiques. Curseur rectangulaire 5×9 à la prochaine position
  de saisie, clignotement modal toutes les **450 ms**, changement
  de 5×9 pixels du framebuffer sans relire la police/PAK ni
  exécuter de tour ; l'appel à `present()` reste un présent
  normal, **ne pas prétendre à un transfert SPI partiel**.
- Gardes dans `ESP32/test/native_ui_doom_polish_host.py` :
  vraie géométrie C et non-recouvrement logo/rail, dessin sans
  cadre, états menu, chemins NO SAVE et Options Back, en-tête
  terminal, DEL/VALID, curseur et retry cosmétique. CI sans
  régression sur les 3 profils firmware.

**Preuves et limites** : le **premier PASS CYD audio** est établi
par les logs de la section historique ci-dessous (intro → Entrance
→ EXIT, `shapeData=mediaTexels=NULL`). Les captures/retours
CYD des itérations UI antérieures ont motivé les changements ;
le dernier accord utilisateur clôt le choix visuel. **Aucun
nouveau log Serial ni capture explicitement rattaché au SHA
`7c866696` n'est fourni ici** : le rendu pleine hauteur final
n'a pas de mesure matérielle indépendante à déclarer. La CI
atteste compilation/tests, pas pixels physiques ni audio audible.
L'anomalie supposée « zombie sans tour » correspond, dans le
scénario fourni, à un `LEVELUP` après mort du chien :
`MONSTERTURN SKIP levelup=active`, comportement expliqué par
`Player_nextLevel` → dialogue legacy et par le retour à
`ST_PLAYING` sans nouvel `Game_advanceTurn`. Aucun correctif
AI/RNG n'a été introduit ; les cas sans LEVELUP restent à
diagnostiquer séparément.

**Frontières permanentes préservées :** écran 160×120 RGB565 ×2,
pas de nouveau framebuffer ni de cache de texels global, données
runtime depuis PAK, `shapeData == NULL`,
`mediaTexels == NULL`, pas de nouveau code desktop lié,
aucune modification des sauvegardes, RNG ou combats dans cette
passe UI. **À partir du code `7c866696`, clôture docs-only** ;
tout changement de firmware ultérieur exigerait un autre test CYD.
PR prête pour décision de merge par l'utilisateur,
**aucun merge de `main` par l'agent**.

---




---

<a id="record-f8d189045a22a1b8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2767`

## PR #217 — Canvas se désengage de l'ABI audio desktop : CI PASS, CYD PASS ciblé (16 octobre 2026)

**Base main GitHub post-merge #216 :** `4434e47a36b70826c401fc17a8b24d371789098c`.
Branche `agent/esp32-retire-canvas-sound-abi`,
[PR #217](https://github.com/Kharn27/DoomRPG-RE/pull/217).
**SHA exact du code testé par l'utilisateur en firmware normal `esp32-cyd` :**
`b6711e666965dfa7efb2017d18d6cff3ab68b5fc`.
La [CI push #38824713309](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38824713309)
est **SUCCESS** (test hôte, build normal/bringup/trace, gardes
compiledb/ELF). Il s'agit d'un nouveau jalon autonome, et non d'un
retest du scheduler de combat #216.

**Frontière retirée :** dans `esp_legacy_doomcanvas_bridge.c`,
l'entrée `ST_INTRO` publie maintenant l'intention native
`EspNativeAudioIntent_publish(5039, LOOP|STOPSOUNDS|ISMUSIC, 5)`
sans `Sound_playSound`. Les deux sites de l'ancien `Sound_stopSounds`
(transition quittant le menu et rollback d'intro) publient une
commande `EspNativeAudioIntent_stopAll()`. Cette commande emploie
le record 8 B préexistant, avec `resourceId=0` et flag
`ESP_NATIVE_AUDIO_STOP_ALL_FLAG=0x80` ; la séquence reste ordonnée.
Le test `ESP32/test/native_audio_handoff_host.py` compile/exécute
le vrai owner, prouve le layout de 8 B, PLAY→STOP→PLAY, reset et refus
d'un PLAY de ressource zéro ; il interdit statiquement les appels
Sound depuis le pont. **Il n'y a toujours ni backend sonore physique
ni file garantissant de conserver plusieurs intentions : `lastIntent`
est un seul enregistrement.** Les stubs `Sound_*` résiduels ne sont
pas retirés dans cette PR.

**Preuve CYD sur les logs utilisateur :** `START GAME`, préparation
de l'intro PAK (4 BMP, 33 236 B de source), `[AUDIOINTENT] STOP_ALL
seq=5` puis `PUBLISH seq=6 resource=5039 flags=11 priority=5
backend=silent`. Sept taps conduisent de l'intro à `FINAL-CONTINUE`,
puis `INTRODISP READY` libère 34 056 B depuis `heap8=124200`
jusqu'à `158256`, sans mutation du framebuffer conservé.
`/intro.bsp` est chargé avec `sourceCRC=623f34e4` et
`arenaFNV=c3882516`, `ENGINESESSION FRESH-VISIBLE` et
`RESIDENTGAMEPLAY READY` atteints, `shapeData=mediaTexels=NULL`.
En jeu, les témoins `[ALIVE]` donnent `heap8=112576,
largest8=86004` constants. HUB→SYS→EXIT à double sélection :
`saveWrite=no`, `[RESIDENTRESET] released=18008 empty=1`,
retour MENU_MAIN avec `heap8=158256 largest8=110580`
et frame `522dc605`, sans échec signalé. Le menu HUB et l'EXIT
n'avancent pas le tour. Ces chiffres sont les mesures de ce
parcours, pas un benchmark comparatif avec #216.

**Limites matérielles/observations ouvertes :** aucun événement
`STOP_ALL` n'est visible **au retour gameplay→menu** dans cette
trace ; ce chemin natif n'atteste donc pas l'appel à
`DoomCanvas_setState(ST_MENU)`. Ne pas déclarer l'arrêt audio EXIT
physiquement validé. Aucune lecture audio, conservation FIFO des
plusieurs intents, parité auditive, SAVE→LOAD avec ce firmware,
combat/RNG ou validation visuelle pixel à pixel ne sont prouvés par
ces logs. La dette de cadence DAMAGECUE de #216 reste indépendante.
**Après ce premier SHA audio testé, trois commits de documentation audio étaient docs-only ; les itérations visuelles ultérieures constituent un second lot de code explicitement borné et tracé ci-dessus.**
Ne pas merger dans `main` automatiquement ; nouveau code = nouveau
jalon + nouveau flash CYD.

---




---

<a id="record-71a9933da95e208b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:408`

## AUDIO-S1-P1 — Sector 1 natif : PASS matériel CYD borné (22 novembre 2026)

[PR #428](https://github.com/Kharn27/DoomRPG-RE/pull/428) / [issue #427](https://github.com/Kharn27/DoomRPG-RE/issues/427) / [rapport](MILESTONE_AUDIO_S1_P1_SECTOR1_CYD_PASS.md). Le routage **map catalogue 2 / BSP loadMapId 3** lance `M_E1M3.wav` depuis la microSD, via un seul lecteur SD / ring 16 KiB / DAC2 / mixeur FIFO existants. Le log matériel `platformio-device-monitor-261122-111340.log` (SHA256 `8532cc2abc4a2abe0f524bf24ff480b644065e56e98b1ad09d0875b067dcb7ae`) démontre `WAV_OK → PLAY → PRESTART ready=1 beforeWorldPresent=1`, **23 SFX joués**, porte 5063/5064, pickups 5060/5057, `0 underrun/recovery`, zéro overflow/gap/drop FIFO, `HEADROOM_OK`, EXIT propre et retour musique menu ; `shapeData/mediaTexels=NULL`. Code testé par contexte `319b340024e03c1d568350342569205a474174d2` (SHA binaire absent du Serial). Les **15 WAV** restent sur `agent/esp32-audio-s1-wav-assets` (commit `2eac3ad75c4abff91a523762c791ef6b3ba89c81`), **hors PR code-only**, audit format 15/15 SUCCESS. P2 SFX-only sans musique **reporté** ; pas de test artificiel de piste invalide demandé. Après PASS : changements docs-only, CI finale requise.

---

> **AUDIO-PICKUP #419 — fidélité du Shotgun restaurée, PASS CYD borné (22 novembre 2026).**
> [PR #422](https://github.com/Kharn27/DoomRPG-RE/pull/422),
> [issue #419](https://github.com/Kharn27/DoomRPG-RE/issues/419),
> [rapport exact](MILESTONE_AUDIO_PICKUP_419_PENDING_CYD.md).
> Le code original `src/Entity.c::Entity_touched` utilise **5057.wav**
> pour Shotgun/armes à feu, **5060.wav** pour Axe/Fire Ext et objets.
> Le natif a retrouvé ce choix et publie le SFX **après commit de pickup
> et avant `EspNativeGameplayDialog_beginStandalone`**, dans l'unique
> ring/FIFO et propriétaire PAK déjà présents. Le test matériel
> `platformio-device-monitor-261122-084424.log`
> (SHA256 `bf62f2f473b360416ad74d720f40a6a5049689f5e07ffd31f12c7e84de14ec27`)
> atteste `[AUDIOINTENT] resource=5057` →
> `[SFXP1] MIX id=5057 mixed=11907/11907` →
> `[AUDIOPICKUP] HANDOFF id=5057 status=MIXED ack=1` →
> `[DIALOG] OPEN-STANDALONE` pour le Shotgun tile659.
> Hache tile655 → 5060/9702, deux pickups ammo → 5060,
> `HEADROOM_OK`, `shapeData/mediaTexels=NULL`, musique
> `STREAM underflows=0 recoveries=0` sur 31 s.
> Double CI code SUCCESS [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998917701) /
> [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44998922207) sur
> `c73081f391aea2c7392ba76db7491187b5dde9f2`. Aucun nouveau
> PCM buffer, thread, lecteur PAK/SD, ZIP runtime ni accès audio ISR.
> **Limites** : log terminé avant EXIT et sans FINAL/AUDIT audio post-LOAD ;
> Fire Ext, doublon firearm, contention et fail-closed non testés
> physiquement ici (testés côté hôte pour les gardes). L'ancien
> constat #419 de retard/5060 Shotgun demeure historique.

---

> **FIRE-VIS-P2 / priorité gameplay — 22 novembre 2026.** [PR #421](https://github.com/Kharn27/DoomRPG-RE/pull/421), [issue #416](https://github.com/Kharn27/DoomRPG-RE/issues/416), [rapport CYD](MILESTONE_FIRE_VIS_P2_CYD_PASS.md). Les feux réels `eType=10` utilisent le rendu **mode 7 additif** natif de P1 ; les quatre formes du PAK `logical=129` / `actual=382,383,384,385` sont distinctes et affichées par le renderer. Les phases de ressource continuent d'être choisies toutes les **250 ms** (plus décalage par index), mais l'**ordonnanceur idle**, limité aux sprites réellement rasterisés, reste à **375 ms** : des phases sont volontairement sautées pour préserver les entrées et le caractère *turn-based*. Retrait de l'horloge FIRE-only 250 ms après régression tactile observée. Preuve CYD normale `platformio-device-monitor-261122-072543.log` (SHA256 `b0f5c3cdd961a815ff49586f8cb6655b5778154d185f532e638fd8cbdbf46488`) : 48 témoins feu LCD, 12 MOVE, 4 TURN, 5 FIRE-COMMIT, EXIT propre, LOAD V11 et musique 0 underrun, `HEADROOM_OK`, `shapeData/mediaTexels=NULL`. Accord visuel et ressenti utilisateur (« Ça m'a l'air ok »). Tests C/CI double SUCCESS sur le candidat `018acd... `. Un merge technique avec ARCH-RC24 sur branche suit le test physique ; **pas de preuve de flash CYD du HEAD combiné**, sa CI finale est une étape distincte. Pas d'alpha 50 % obligatoire, de framebuffer supplémentaire, de ZIP runtime ni de garantie d'afficher chaque phase. Détails et limites dans le rapport.

---

> **Clôture post-FIRE RC24 : test combiné sur vrai CYD.** **Smoke-test matériel combiné RC24 + FIRE-VIS-P1 #417 + AUDIO-LOAD-V11 #415 — PASS CYD borné (22 novembre 2026).** Nouveau log `platformio-device-monitor-261122-060222.log` : **4 090 lignes / 480 617 octets / SHA256 `00df45bcede2b747c51efee48fe4c12021ec27d95435d147ee20f57f041b728e`**. Test de la branche `agent/esp32-arch-rc24-zero-prod-wrap` après intégration de `main=3956064a3f553a4ef6d34f24830f7bc4247a166a`; aucun SHA firmware n'est imprimé par le Serial, donc attribution par le contexte de test, non preuve binaire indépendante. START/INTRO/Entrance puis **58 MOVE, 22 rotations, 7 DOORANIM COMPLETE (3 HOLD/RELEASE), 16 DIALOG CLOSE, 16 PLAYERRES COMMIT, 6 MONSTERCOMBAT COMMIT, 3 MONSTERRETAL COMMIT, 5 FIRE-COMMIT** ; des frames présentent **glows=922** (preuve d'exercice de la voie glow, sans comparaison pixel-à-pixel). HUB/System EXIT → menu → **LOAD V11 slot04 5604 B, restauration** → gameplay/combat → **mort joueur** et redémarrage d'Entrance → second EXIT/menu. **3 HEADROOM_OK** (margins heap8 13 264 / 12 000 / 12 820 B), **3 RESIDENTRESET empty=1**, **2 SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`. **3 PRESTART M_STALKS.wav ready=1 failClosed=0**, **6 FINAL musique underruns=0 recoveries=0**, **6 AUDIOINTENT AUDIT queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 sfxRejectedTrack=0**. Trois FINALS M_STALKS affichent `gapsOver90us=1` chacun, tous `gapsOver500Ms=0`; aucun panic/WDT/FAIL-HEAP. Aucun CHANGEMAP, WAIT_STATS, LEVEL UP ou test multi-cartes attesté. Les sujets #419 (SFX première arme différé) et #420 (latence/police) restent indépendants. **Cela clôt la condition de test physique combiné demandée par la PR #414**, sous réserve de la CI finale du HEAD documentaire et d'une fusion explicite.

---

> **Synchronisation post-test FIRE-VIS-P1 (#417) :** `main=3956064a3f553a4ef6d34f24830f7bc4247a166a` est intégré à la PR #414 au commit `92a513724c7275f074509dc8e2ef5690030b00f3`. Le matériel RC24 du 22/11 validait `9c529dc9...`, **pas** la combinaison FIRE + zéro-wrapper actuelle ; tests physiques combinés et double CI encore nécessaires, sans retoucher la façade native RC24. La PR reste draft, non fusionnée.




---

<a id="record-db1dbb0709becc0a"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:473`

## AUDIO-LOAD-V11 — musique native conservée après restauration V11 (21 novembre 2026, CYD PASS borné)

[Rapport matériel complet](MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md), [PR #415](https://github.com/Kharn27/DoomRPG-RE/pull/415). La régression précédente de `M_STALKS.wav` sur MENU LOAD V11 provenait vraisemblablement du garde **post-ring** : l'ancienne limite de **49 152 B** rejetait un budget de **48 568 B**, désormais **mesuré** en hardware. Le seul seuil abaissé est la réserve libre après ring à **47 104 B (46 KiB)** ; ring audio INTERNAL/8BIT de **16 384 B** constant, seuil de bloc libre contigu de 16 KiB inchangé, préflight original et fail-closed conservés. `esp_audio_entrance_heap_guard.h` contient la politique C pure (pas de nouveau runtime audio ni d'accès ZIP) ; `audio_load_v11_heap_guard_host.py` la compile et teste bornes/aléas/**13 mutants**. Code testé `d8e81d3315f023beccf49dcafbf70dde5857af8f` ; double CI code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904289067) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904292214).

Sur le vrai CYD sans PSRAM, capture `platformio-device-monitor-261121-143238.log` (2565 lignes, 308501 B, SHA256 `2b91d882d0eafb1093d1b5c7c4769ffe6e13dc5b6a624d7fd6ceda1a8eeef309`) : START→Entrance musique OK ; EXIT→MENU LOAD slot04 V11 `restored-exact` ; `WAV_OK → PRIMING heap8=48568 largest8=31732 → PLAY → PRESTART ready=1 failClosed=0`, puis STREAM actif ~44 s avec `underruns=0 recoveries=0`, 34 SFX mixés, deuxième EXIT et menu music OK. 2 resets `empty=1`, `shapeData/mediaTexels=NULL`, pas de panic/WDT/FAIL-HEAP. Deux dépassements `gapsOver90us` et un `maxPublishGapMs=513` sans underrun : surveiller, ne pas assimiler à une coupure. Une seule reprise LOAD attestée par la capture ; ni test de LOAD consécutifs, ni SHA exact du binaire dans Serial. Après PASS, **modifications docs-only**, CI finale du HEAD documentaire à valider. RC24 dewrap #414 reste distinct. Pas de fusion automatique.

---




---

<a id="record-5a3e74bcfb679d80"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:505`

## ARCH-RC20 — lectures topologiques directes et confirmation SFX legacy

[PR #403](https://github.com/Kharn27/DoomRPG-RE/pull/403) ; [rapport et trace CYD](MILESTONE_ARCH_RC20_TOPOLOGY_READS.md). Les getters canoniques `EspMapSpriteTopology_getEntityBase/getVisualStateBase` n'appellent jamais les projections ; ActionEngine applique la suppression et les caisses, ProjectionOverlay applique les ressources/consommés et l'attaque, puis MonsterCombat exporte les noms publics inchangés avec mort/cadavre/gib/pain. **6 wrappers production, 9 bringup**. CrateState doit lire `getEntityBase` pour éviter la récursion ; `renderTurn` et ses transactions restent protégés. Double CI code SUCCESS (push #44630600220, PR #44630615163), 9 corps C réels/14 mutants + 4 ELFs.

Test vrai classic CYD `platformio-device-monitor-261119-235308.log` : 79 previews, 10 portes complètes dont 5 différées, 8 dialogues clos, 40 séquences monstres, combats/morts/drops, chargement V11, 2 resets/menu propres et RAM HEADROOM_OK, AUDIOINTENT audits zéro overflow/drop, aucune musique underrun/recovery. **Zombie `alt=1 weapon=3` → SFX 5047** : correct dans `EntityMonster.c` (`Attack2`) et `Combat.c` (son associé au bit d'attaque alternative), pistolet `Attack1=5046` seulement si `alt=0`. Aucun changement audio, aucun bug RC20. Une mesure `gapsOver500Ms=1` sans underrun ; ne pas la masquer. Après capture : modifications docs-only, attribution du SHA code par contexte, intégration/CI final à vérifier avant mise en revue.

---




---

<a id="record-8f005d67f410ec95"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:527`

## PR #391 — correctifs BSP Pinkie mobile / SFX fermeture différée, PASS CYD borné

[Rapport PR #391](MILESTONE_PR391_MOVING_PINKIE_DOOR_CLOSE_SFX_CYD_PASS.md), [PR](https://github.com/Kharn27/DoomRPG-RE/pull/391). L'accès visibilité BSP lit et recalcule sans allocation la feuille actuelle des map sprites projetés/mutés ; le cache de spawn BSP 2 Ko reste réservé aux sprites statiques et ne rejette plus le Pinkie mobile après porte 102. Pour CLOSE 1→0 sur MOVE régulier en HOLD, le commit validé stage le son 5064 (bit `reserved[1]` déjà présent dans le slot de 8B), la porte reste visuellement ouverte pendant la séquence monstre, puis le premier frame de fermeture présenté consomme la cue et publie `5064` avec pompe audio immédiate ; OPEN 5063 et fermetures non différées inchangés. Tests host vrais propriétaires + mutants, double CI code [push #44530795604](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530795604) / [PR #44530808665](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530808665) SUCCESS.

**Test utilisateur** `platformio-device-monitor-261119-144824.log` : 839 lignes / 123 815 octets / SHA256 `3bdbfd3e96d69e33fe805457b1c129e97ed2ec6c1e5e55c1f3434f491e92290c` ; Pinkie 279 `377→345→313`, ciblé puis tué ; CLOSE-STAGED ligne 501, RELEASE après l'attaque ligne 553, premier frame visible ligne 556, PUBLISH 5064 ligne 557, fin fermeture ligne 565 ; heap8 ~59,7 Ko, HEADROOM_OK, AUDIOINTENT overflow/gap/drop=0, RESIDENTRESET empty et retour MENU. Utilisateur : « Impeccable tu vas pouvoir fusionner ». Code testé attribué au HEAD `78525ce7e5ae2032d054b09a2d7ab8fda678dd8c` par contexte seulement : Serial sans SHA/env. **Validation physique bornée** à cette séquence ; après test propres commits docs-only, main intégré pour CI d'intégration avant fusion.

---




---

<a id="record-6f6b9d53d3fb6697"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:549`

## AUDIO #377 — FIFO d'intentions réellement consommée : **PASS CYD borné** (19 novembre 2026)

[PR #390](https://github.com/Kharn27/DoomRPG-RE/pull/390), [rapport de validation](MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md), [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Le propriétaire unique `EspEntranceMusic` traite `EspNativeAudioIntent_nextAfter`, puis ACK l'intent réellement consommé ; un defer PAK n'ACK pas et les transitions MENU/INTRO/LOAD écartent distinctement les anciens intents. FIFO 16×8B inchangée, vrai overflow non masqué, compteurs séparés overflow / cursor-gap / rejet PCM et trace finale `[AUDIOINTENT] AUDIT`. Code matériel `81a93de01c755491f26f6a1346d6f33e9fca17a0`, double CI initiale [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439414707) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439421061) SUCCESS.

**Classic CYD :** `platformio-device-monitor-261119-111849.log` (2580 lignes, 341990 octets, SHA256 `60798a294eb57b2bbec0140bc1eb0851a2e1ab3bb46d9e0988a0222fbf11ec92`) — NEW GAME / EXIT / LOAD V11 slot04 / combat monstre + portes / EXIT : 65 intents publiés (63 PUBLISH, 2 STOP_ALL), **59 consumed + 6 handoffDiscarded**, zéro `queueOverflow` / `consumerCursorGap` / `audibleSfxDropped` / `pending` dans 5 AUDIT. **39 SFXGEN START/END, 19 SFXP1 MIX, SFXP2 5045 complet, zéro SFX DROP, 0 underrun/recovery, 6 clocks valides 22013 Hz**, 2× RESIDENTRESET empty=1, 2× HEADROOM_OK. Les 29 anciens overflow ne se reproduisent pas. Le Serial ne donne pas le SHA/env PIO : attribution code par contexte ; aucune mesure acoustique instrumentée, pas de burst matériel >16 forcé. Anomalie de rendu rapportée hors scope, pas de correction graphique dans la PR. Après test commits exclusivement docs ; double CI finale à revérifier avant merge.

---




---

<a id="record-e22df29e086022bf"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:573`

## AUDIO-DOOR — PR #387 : bruit de porte au premier frame visible — **PASS matériel CYD borné**

[PR #387](https://github.com/Kharn27/DoomRPG-RE/pull/387) ; [rapport CYD](MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md). `EspNativeDoorSfx_publishCommitted` garde la correspondance source originale `5063 OPEN` / `5064 CLOSE` et la priorité 2. Pour `SELECT OPEN` régulier, une petite lease BSS de 8 entrées met les intentions en attente sans émettre avant rendu ; après succès de la **première** image physique, `EspNativeDoorSfx_onFirstPresentedOpeningFrame` publie, `EspEntranceMusic_pumpGameplay` mixe au bord de frame déjà fermé au PAK ; le commit final évite les doublons. Un `SNAP` non régulier et les `CLOSE 5064` conservent l'ancien commit audio. Le frame initial refusé n'émet rien ; aucune allocation supplémentaire ni nouveau propriétaire SD/ISR.

Vrai classic CYD : capture `platformio-device-monitor-261119-020828.log` (1986 lignes, 257251 octets, SHA256 `570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`) — trois `5063` à l'issue des premières images de la ligne 275 avant fin des quatre images ; quatre ouvertures et quatre fermetures animées au total avec ligne 113 après LOAD V11 ; deux SNAP/5063 tardifs par ligne, **26 SFXGEN START/END sans DROP**, deux EXIT nets, musique 0 underflow/underrun/recovery, RAM stable et invariants `shapeData/mediaTexels=NULL`. **29 AUDIOINTENT OVERFLOW** après LOAD toujours présents, suivis dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Double CI sur HEAD code `30484489fe5d028a130dc7d2e1b466acc75fdfee` : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433047532) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433054831). Serial sans SHA d'exécutable, tests adverses uniquement host, intégration avec RC15 en CI à contrôler ; aucun PASS combiné CYD revendiqué.

---




---

<a id="record-66f6049afe2d4c7b"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:674`

## AUDIO-LOAD-L1 — audio juste avant gameplay visible : première preuve CYD (17 novembre 2026)

[PR #362](https://github.com/Kharn27/DoomRPG-RE/pull/362) : log matériel `platformio-device-monitor-261117-013031.log` (SHA256 `952d8df08dd923eb806a2be66baed926041e29b43cbcdf3fdfcbbcc8bd679008`), code `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655`. Chargement Entrance flash `REUSE HIT`, écran à `READY 100` puis `RELEASE` à 5446 ms ; inventaire SFX 9+83 ; `ENTRANCEMUSIC PLAY M_STALKS` avant `LOADAUDIO-L1 PRESTART ready=1 beforeWorldPresent=1 elapsedMs=1092` puis `ENGINESESSION FRESH-VISIBLE`. Aucun lancement musical pendant BSP/flash (`LOADAUDIO-L0 transport=deferred`). Après 90,289 s d'audio : 0 underrun/recovery/longue période silencieuse, minimum ring 11928, heap8 stable 60708 B, largest8 45044 B, deux SFX pickups 5060 mixés. **Validation bornée uniquement pour START/SOUND ON/Entrance/cache HIT** ; pas de SOUND OFF, LOAD/CHANGEMAP, flash MISS, ni teardown dans cette trace. Profil TFT `inversion=off` sans entête de build ; ne pas assimiler à preuve normale+inverted. Voir [milestone L1](MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md). Aucun résultat subjectif de palier 100 % fourni ; ne pas présumer une fluidité visuelle validée. Documentation post-test uniquement ; CI documentaire à confirmer, fusion sur demande expresse.

---




---

<a id="record-84e9e20207198c13"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:686`

## AUDIO-SFX-P2 — extincteur natif audible, reprise après dialogue et musique stable (16 novembre 2026)

[PR #357](https://github.com/Kharn27/DoomRPG-RE/pull/357), [validation complète](MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md), code CYD normal réellement testé `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0` : trois extincteurs `5045.wav` entièrement resamplés/mixés (**17640 frames**, 800ms chacun), les deux pickups `5060` après `DEFER` temporaire lors des dialogues Fire Ext/Axe, aucun `PARTIAL` 5045 dans les traces fournies ; l'utilisateur entend l'extincteur. Musique Entrance après ~83s : `FINAL frames=1829217 underruns=0 recoveries=0`, DAC et fichier arrêtés, `heap8After=127080`. RAM min pendant test `57180`, `largest8=45044`. La musique R2e n'a pas été amplifiée : les diviseurs SFX 5046/5060/5045 sont 320/128/256 et le ring partagé reste 16KiB, flash PAK par offsets, sans WAV complet/PSRAM/ZIP. Les ennemis restent volontairement muets dans le backend P2 : exemple `AUDIOINTENT PUBLISH resource=5081` déjà actif côté gameplay, mais `5081` n'est pas admis par le mixeur. Étendre le catalogue/longues durées/voix/priority et identifier les références desktop dans [issue #261](https://github.com/Kharn27/DoomRPG-RE/issues/261) avant toute nouvelle activation. **PASS matériel de P2 limité aux SFX joués, pas à l'équilibrage acoustique final ni aux SFX ennemis.** Double CI du code [PR 43860394116](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860394116) / [push 43860383855](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860383855) SUCCESS.

---




---

<a id="record-e69b17d944d7a862"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:881`

## SDL-F23 — rupture de l'include audio SDL transitif, PASS CYD (12 novembre 2026)

[PR #330](https://github.com/Kharn27/DoomRPG-RE/pull/330), [milestone détaillé](MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base main `b0690500662e3ec05e65eb16617efb374029a818`, firmware testé `86f2f22ecf5ebe3f01cc054682b5a530951d5558`. `ESP32/include/SDL_mixer.h` conserve la déclaration opaque `Mix_Chunk`, mais n'inclut `SDL.h` que pour desktop et `DOOMRPG_ESP32_GEOMETRY_ORACLE` ; plus d'import transitive de `SDL.h` via `Sound.h` en natif. Code C/C++ gameplay/audio/rendu/RNG/PAK/V11 et layouts inchangés ; ancien blob exact, hôte C11 3 variantes, tailles et offsets `Sound_t` identiques. CI push #43293111129 et PR #43293193308 **SUCCESS 158/158 chacune**, 3 builds/compiledb/ELF, 0 fonction SDL liée ; normal 859693B flash / 80736B RAM statique, bringup 882477/80880, trace 877845/80776, identiques F22.

**PASS matériel** `platformio-device-monitor-261112-210204.log` (1674 lignes, 189168 B, SHA256 `e619fa7e12ca0acef4a8e2a597bac07906b91c75618d81139400c9e3f06abe3f`). POWERON_RESET unique, PSRAM 0, HELP scroll/BACK, START→intro→Entrance, dialogues/portes/11 pickups complets, HUB EXIT→MENU_MAIN, LOAD V11 slot04 5604 B et deuxième session dont Malwrath mort `hp=11->0`. **2 HEADROOM_OK** (28092/27280B), largest8 61428B, **1 RESIDENTRESET empty=1**, **1 SYSEXIT MENU-READY**, 2 ENGINESESSION READY avec `shapeData/mediaTexels=NULL`, stabilité ALIVE jusqu'à 154572 ms. 3 dialogues OPEN/CLOSE, 6 portes COMPLETE, 11 mini START/END, 1 combat COMMIT, aucun panic/WDT/OOM. **La capture s'arrête sur l'armement du deuxième EXIT, pas sa confirmation**, OPTIONS/NOTE/rare drop defTile100/SAVE neuf/audio non validés, BOUNDARY-INLINE préexistant. Après PASS : docs-only, code firmware du candidat inchangé.

---




---

<a id="record-85437e5b10290c57"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2337`

## PR #217 — handoff audio natif depuis l'intro, test CYD (16 octobre 2026)

Depuis le `main 4434e47a36b70826c401fc17a8b24d371789098c`,
branche `agent/esp32-retire-canvas-sound-abi`,
[PR #217](https://github.com/Kharn27/DoomRPG-RE/pull/217).
Le dernier code firmware normal flashé et observé :
`b6711e666965dfa7efb2017d18d6cff3ab68b5fc`.
[CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38824713309),
avec nouveau test hôte `python3 ESP32/test/native_audio_handoff_host.py`,
trois builds et gardes ELF.

L'intro ne passe plus par `Sound_playSound`; le pont Canvas émet
une commande native PLAY `5039 flags=11 priority=5`.
Deux anciens sites `Sound_stopSounds` utilisent désormais
`EspNativeAudioIntent_stopAll()` : `resourceId=0 flags=0x80`,
dans le même record borné à 8 octets. Le backend reste **silent**
et `lastIntent` conserve uniquement la dernière intention ; ne
pas prétendre que les sons successifs ou la musique jouent déjà.
Les autres stubs `Sound_*` sont hors de ce jalon.

Pour la preuve physique, flasher **uniquement le profil normal** :

```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

Chemin validé par les logs utilisateurs : Start Game → intro complète
→ dispose → Entrance → HUB SYSTEM → EXIT confirmé → menu principal.
On observe `[AUDIOINTENT] STOP_ALL seq=5` puis
`PUBLISH seq=6 resource=5039 flags=11 priority=5`, les 7 taps
d'intro, `INTRODISP READY` récupérant 34 056 octets,
`ENGINESESSION FRESH-VISIBLE` et `RESIDENTGAMEPLAY READY`.
Deux `ALIVE` en session à `heap8=112576 largest8=86004`.
Le reset EXIT vide les owners (`released=18008 empty=1`) et
retrouve le menu de FNV `522dc605`, `heap8=158256`,
`saveWrite=no`, avec `shapeData/mediaTexels=NULL`.

**Ne pas extrapoler :** aucun STOP_ALL observé **pendant EXIT**,
aucune sortie sonore réelle, aucun combat ni nouveau SAVE→LOAD sur
ce code, et pas de comparaison pixel exhaustive. Toute mutation firmware ultérieure exige un nouveau test matériel ;
les commits documentaires qui suivirent ce premier témoin audio
étaient docs-only, puis une passe UI distincte fut conduite sur
cette même PR, clôturée avec son propre code SHA ci-dessus. La cadence UI sous charge
est une dette distincte et reste documentée dans PORTING_STATUS.

---



