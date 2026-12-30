# Asset formats, PAK, SD and raw map-flash

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [MAPFLASH-V2 — P0 audit de capacité flash, PASS CYD](#record-aa549d1bac6ab2f8) — `MILESTONE_MAPFLASH_V2_P0_PENDING_CYD.md:1`
- [MAPFLASH-V2 P1 — complete immutable PAK cache (CYD PASS)](#record-abf47e18675a1be9) — `MILESTONE_MAPFLASH_V2_P1_PENDING_CYD.md:1`
- [MAPFLASH-V2 P2 — one-shot same-target payload proof (CYD PASS)](#record-9b3482d7ba344a6d) — `MILESTONE_MAPFLASH_V2_P2_PENDING_CYD.md:1`
- [MAPFLASH-V2 P3 — exact BSP preflight payload from verified flash (CYD PASS, CI repair required)](#record-9c7ea4063164ea78) — `MILESTONE_MAPFLASH_V2_P3_PENDING_CYD.md:1`
- [MAPFLASH-V2 P4a — per-entry CRC integrity (CYD PASS, CI pending)](#record-e0e487fb16dedd52) — `MILESTONE_MAPFLASH_V2_P4A_PENDING_CYD.md:1`
- [MAPFLASH-V2 P4b — real stage recovery oracle (CI pending)](#record-4ef7f61a60cbf5a3) — `MILESTONE_MAPFLASH_V2_P4B_PENDING_CYD.md:1`
- [MAPFLASH-V2 P5a — read-only early activation (CYD PASS, integrated CI pending)](#record-db3c1b8b9d7d60cc) — `MILESTONE_MAPFLASH_V2_P5A_PENDING_CYD.md:1`
- [MAPFLASH-V2 P6a — one-shot boot proof adoption (CYD + CI PASS)](#record-95d45e8dcabcfb65) — `MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md:1`
- [MAPFLASH-V2 P6b — bounded flash open index validation (CYD + CI PASS)](#record-253fb0cba0d0a82d) — `MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md:1`
- [MAPFLASH-V2 P6c — authoritative SD plan/probe index batching (CYD + CI PASS)](#record-df293a8c3265626a) — `MILESTONE_MAPFLASH_V2_P6C_PENDING_CYD.md:1`
- [MAPFLASH-V2 P7ab — CYD + CI PASS](#record-87926059fb37d7b7) — `MILESTONE_MAPFLASH_V2_P7AB_PENDING_CYD.md:1`
- [MAPFLASH-V2 P7b2 — CYD + CI functional PASS / performance REJECTED](#record-5a542009af3b5eef) — `MILESTONE_MAPFLASH_V2_P7B2_PENDING_CYD.md:1`
- [MAPFLASH-V2 P7c / FINAL — CYD + CI PASS](#record-aa045f1d99ddea9e) — `MILESTONE_MAPFLASH_V2_P7C_PENDING_CYD.md:1`
- [Root-J4 — Démarrage mappings sans lecture du singleton global : PASS matériel classic CYD (11 novembre 2026)](#record-2ac930b9a83095d5) — `MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md:1`
- [MAPFLASH-V2 P7 FINAL — CYD + CI PASS / merge-ready (1 décembre 2026)](#record-f67eb575f1f24911) — `PORTING_STATUS.md:260`, `DOCUMENTATION.md:256`
- [MAPFLASH-V2 P7b2 — CYD + CI functional PASS, performance REJECTED (30 novembre 2026)](#record-a7d9ba48e10ee3f2) — `PORTING_STATUS.md:272`, `DOCUMENTATION.md:268`
- [MAPFLASH-V2 P7ab — CYD + CI PASS (30 novembre 2026)](#record-02946d2e7fb95c4f) — `PORTING_STATUS.md:278`, `DOCUMENTATION.md:274`
- [MAPFLASH-V2 P6a–P6c — CYD + CI PASS (29 novembre 2026)](#record-25dca01db8f7f87f) — `PORTING_STATUS.md:290`, `DOCUMENTATION.md:286`
- [MAPFLASH-V2 P6a–P6b — CYD + CI PASS (29 novembre 2026)](#record-2a82553c19fd0a65) — `PORTING_STATUS.md:296`, `DOCUMENTATION.md:292`
- [MAPFLASH-V2 P2–P5a — CYD + CI PASS (28 novembre 2026)](#record-44440c037fd4cebb) — `PORTING_STATUS.md:344`, `DOCUMENTATION.md:340`
- [MAPFLASH-V2 P1 — cache PAK intégral, PASS CYD (28 novembre 2026)](#record-123482a9f823f69b) — `PORTING_STATUS.md:362`, `DOCUMENTATION.md:358`
- [WALL-SD-P1 — Ciel SD cohérent, planète PAK, PASS CYD (22 novembre 2026)](#record-e792dfff9e60d725) — `PORTING_STATUS.md:406`
- [ARCH-RC18 — PAK/flash et callback tactile sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)](#record-40468fd526ec09b8) — `PORTING_STATUS.md:540`, `DOCUMENTATION.md:519`
- [ARCH-RC4 — observation des lectures PAK sans GNU ld --wrap : PASS CYD inverted (17 novembre 2026)](#record-59ea1c05ae04093e) — `PORTING_STATUS.md:691`
- [ARCH-RC3 — seconde interposition PAK active retirée : PASS CYD inverted (17 novembre 2026)](#record-cdbfe8bd26a4f151) — `PORTING_STATUS.md:719`
- [Architecture #340 — R-A2b : candidat golden frames + mesures PAK, **CYD en attente** (15 novembre 2026)](#record-e6a46ae38c06b929) — `PORTING_STATUS.md:812`
- [Architecture #340 — R-A2a, PAK + ZIP originaux vérifiés : empreintes et preuves de frontières (15 novembre 2026)](#record-18bf843e8018f2d2) — `PORTING_STATUS.md:818`
- [Architecture #340 — R-A2a, PAK-v2 / atlas mural compact : CI PASS hôte, données originales en attente (15 novembre 2026)](#record-d001f70704ae92e9) — `PORTING_STATUS.md:824`
- [PR #313 — SDL-F11 : menu et mappings.bin sans alias mémoire SDL, PASS CYD (11 novembre 2026)](#record-e269e2f5d162eb31) — `PORTING_STATUS.md:1054`
- [PR #310 — Root-J4 : mappings natifs sans singleton processus, PASS CYD (11 novembre 2026)](#record-1c19a67fdb053473) — `PORTING_STATUS.md:1084`
- [PR #280 — miniature de ramassage PAK 24×24 : PASS visuel utilisateur (9 novembre 2026)](#record-41929a6107a5423c) — `PORTING_STATUS.md:1286`
- [PR #239 — Jalon B PASS classic CYD (31 octobre 2026), compteurs de mappings natifs](#record-e3b9853cde730c92) — `PORTING_STATUS.md:1651`
- [PR #225 — Direct PAK mappings : PASS matériel CYD (22 octobre 2026)](#record-2f34f486ea0f9a86) — `PORTING_STATUS.md:2047`
- [Consolidation DoomRPG : propriétaire natif images / PAK — CI et CYD PASS ciblé (15 octobre 2026)](#record-ddfafbda24dad22e) — `PORTING_STATUS.md:3331`
- [Consolidation — lot 2 graphique ZIP + fixtures hôte (2026-10-13)](#record-d9ec5d36bb349559) — `PORTING_STATUS.md:3901`
- [WALL-SD-P1 — c.bmp SD au LOADING, e.bmp PAK, PASS CYD (22 novembre 2026)](#record-4d9bf2eb91d742e2) — `DOCUMENTATION.md:402`
- [ARCH-RC4 — fin du wrapper de lecture PAK, mesures TRACE en hooks natifs : PASS CYD (17 novembre 2026)](#record-73e7a76ace060c6e) — `DOCUMENTATION.md:668`
- [ARCH-RC3 — fermeture PAK native observable sans interposition : PASS CYD (17 novembre 2026)](#record-931ce728fdb6aca0) — `DOCUMENTATION.md:696`
- [ARCH-RC2 — interposition de reset des stats PAK remplacée par hooks natifs : PASS matériel (16 novembre 2026)](#record-84f7da770dff4f93) — `DOCUMENTATION.md:702`
- [R-A2a — PAK et ZIP originaux : catalogue mural compact reconstitué et goldens (15 novembre 2026)](#record-85f22f8db08dd7f5) — `DOCUMENTATION.md:793`
- [Architecture R-A2a — format PAK-v2 et atlas mural compact, oracle hôte validé (15 novembre 2026)](#record-c181430ba139b8d2) — `DOCUMENTATION.md:799`
- [SDL-F11 — mémoire menu/mappings native sans alias SDL : PASS CYD (11 novembre 2026)](#record-9915b826412fc6cf) — `DOCUMENTATION.md:979`
- [Root-J4 — startup mappings.bin avec root explicite : PASS CYD (11 novembre 2026)](#record-20063ef997a6e10f) — `DOCUMENTATION.md:1009`
- [Miniature native au ramassage — PAK RGB565 24×24 (PR #280, PASS visuel CYD)](#record-c284916719e76a46) — `DOCUMENTATION.md:1187`
- [PR #239B — PASS matériel des compteurs natifs de mappings (31 octobre 2026)](#record-1bb9a85f6c7c62ac) — `DOCUMENTATION.md:1497`
- [PR #225 — Direct mappings PAK natifs : validation CYD et contrat permanent (22 octobre 2026)](#record-1f3228c6d0b1ea2e) — `DOCUMENTATION.md:1810`
- [Deuxième extraction DoomRPG — images/PAK (CYD accepté le 15 octobre 2026)](#record-8613c43fcf7a6094) — `DOCUMENTATION.md:2744`

---

<a id="record-aa549d1bac6ab2f8"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P0_PENDING_CYD.md:1`

# MAPFLASH-V2 — P0 audit de capacité flash, PASS CYD

Issue [#476](https://github.com/Kharn27/DoomRPG-RE/issues/476). Branche unique `agent/esp32-mapflash-v2`, basée sur `main=d1f25ba03688364efba753604f59aa75eb2eaadc` au démarrage. **Statut : P0 PASS matériel, log `platformio-device-monitor-261128-121317.log`. P0 était read-only ; P1 est traité séparément.**

## Source exacte relue

- `ESP32/PORTING_STATUS.md`, `ESP32/DOCUMENTATION.md`, `ESP32/MILESTONE_LOADING_PROGRESS_DEFERRED_FLASH_PENDING_CYD.md`.
- `ESP32/src/esp_asset_pack.cpp`, `ESP32/include/esp_asset_pack.h`, `ESP32/src/esp_map_catalog.c`, `ESP32/tools/build_asset_pack.py`, `ESP32/partitions_cyd_raw_pak.csv`.
- `main` source : cache legacy `DMF2` version 1, secteur 0 commité en dernier ; index source copié à `0x1000`, payload compact sans les 12 autres BSP, FNV1a de l'index et payload vérifiés en flash sur HIT. Un changement d'ID map invalide le HIT ; stage efface toute la partition.
- Partition : app0 `0x10000..0x150000` (0x140000 B), cache brut `0x150000..0x3F0000` (0x2A0000 = **2 752 512 B**, 672 secteurs de 4 KiB), coredump `0x3F0000..0x400000` (0x10000 B). **Aucun changement de partition n'est nécessaire pour P0**.
- Index PAK v2 : header 24 B ; entrée 20 B `nameHash,offset,size,crc32,flags` ; hash trié ; payload non compressé, offsets absolus. Les 13 noms BSP sont dans `esp_map_catalog.c`. L'index est global, de même que les fichiers graphiques/audio non-BSP : **ne surtout pas supposer une nomenclature de textures locale par BSP**. Conserver tous les octets non-BSP comme ressources communes jusqu'à un audit de dépendances prouvant une autre sélection.
- Le cache L1 résident de 15 KiB et les fonctionnalités audio et Save/Load restent inchangés.

## Audit MAPFLASHV2 ajouté au firmware normal

Dans `mapFlashBuildSourcePlan()`, le scan existant en lecture seule enregistre pour chacun des 13 BSP du catalogue : présence, sourceOffset, size ; contrôle les overlaps ; calcule `allBspBytes`, `maxBspBytes` et `commonBytes = (packBytes - dataOffset) - allBspBytes`. **Aucune lecture additionnelle de payload SD**, aucune allocation heap, aucune écriture flash supplémentaire et aucune modification de la translation V1.

Au premier plan de PAK (puis à chaque changement pack/index FNV), nouvelles lignes :

- `[MAPFLASHV2] AUDIT scope=plan-only ... common=... allBsp=... maxBsp=... commonOffset=... bspOffset=... slotReserve=... headroom=... singleFits=... allFitsLowerBound=...`
- `[MAPFLASHV2] BSP id=1..13 name=... source=... bytes=... present=...`

Proposition **théorique**, non activée : secteur 0 header A (common), secteur 1 header B (BSP), index dès `0x2000`, payload commun dès `align4096(0x2000 + indexBytes)`, slot BSP dès `align4096(commonOffset + commonBytes)`, réserve `align4096(maxBspBytes)`. Chaque header devrait être validé/commité séparément. `singleFits` doit être vrai pour que cette organisation simple soit possible **dans la partition existante**. `allFitsLowerBound` suppose au mieux un stockage contigu de tous les BSP sans overhead de manifest/transactions : FALSE exclut cette variante sans compression/réduction ; TRUE **ne prouve pas** que la variante est sûre.

Le PAK et les 13 tailles réelles ne sont pas versionnés dans le dépôt : ils doivent provenir du véritable log ou d'un pack local. `python ESP32/test/mapflash_v2_audit_host.py --pak /chemin/DoomRPG-ESP32.pak --check-crc` donne aussi le bilan détaillé, CRC inclus, sur PC. Le script sans argument exécute seulement les cas synthétiques. Le code P0 **ne réalise pas la migration V1→V2** : ce contrat sera abordé au jalon d'écriture, pour éviter un flash partiellement valide.

## Hypothèses et limites de sécurité à résoudre avant activation V2

1. Zone A : invalidation **avant toute réécriture** et publication du header commun **après** readback intégral index + payload ; aucune conservation de l'ancien cache en cas de changement de PAK.
2. Zone B : invalider **son** header avant effacement BSP, ne jamais toucher aux secteurs A sur BSP MISS, puis publier seulement après CRC/FNV complet et readback. Interruption sur B => A conservée, B fail-closed/reconstruite au prochain prepare. Activer le lease runtime **uniquement après double validation**.
3. Traduction : index par ordinal original, non-BSP = offset source compact corrigé de tous les BSP précédents, BSP courant = slot BSP et delta source, autres BSP = strict miss sans SD. Tout range traversant une frontière de segment doit être refusé.
4. Coût : vérifier si la validation complète de A sur chaque transition est dominante. Ne jamais accepter le simple header/identité à la place d'un check d'intégrité sans un autre mécanisme démontré.
5. Journaliser SD bytes, flash bytes, secteurs effacés, prepare/common verify/BSP stage, heap8/minHeap8/largest8 ; ces compteurs seront conçus avec la transaction V2, pas simulés en P0.

## Ancien étalon matériel (non comparable directement)

`MILESTONE_LOADING_PROGRESS_DEFERRED_FLASH_PENDING_CYD.md` : transition Entrance→Junction `staged=2 247 971 B`, `buildUs=18 942 433`, transition totale `19 143 ms` ; LOAD Junction→Entrance `20 453 ms`. Ce sont des observations de l'ancien code/ancien firmware, **pas** des mesures V2 ni un benchmark apparié.

## Validation P0 demandée

Firmware **normal** `esp32-cyd`, source code du HEAD communiqué après CI. Démarrer avec la vraie SD et `/DoomRPG-ESP32.pak` actuel, New Game→Entrance : capturer une ligne AUDIT et les 13 lignes BSP, ainsi que `[MAPFLASH] PLAN/REUSE/READY`, `ENGINESESSION READY`, `shapeData/mediaTexels`, `RAMBUDGET` et audio. Changer Entrance→Junction→Sector1 si accessible ; vérifier que les transitions V1 restent identiques, puis retour/LOAD si possible. Ne **pas** provoquer de corruption ou de coupure d'alimentation pour P0 : aucun protocole transactionnel V2 n'est actif. Aucune revendication de PASS matériel avant réception des logs.

`ESP32/test/mapflash_v2_audit_host.py` : fixture synthétique couvrant la géométrie des 13 BSP, les bornes, l'ordre de hash, les chevauchements, le CRC et la troncature. L'exécution est ajoutée à `.github/workflows/esp32-cyd.yml`.

**Suite après les tailles réelles :** décision documentée entre slot BSP et cache multi-BSP, puis seulement écrire V2 et tests de coupure/transactions avant un nouveau firmware.

## Verdict P0 — CYD alternate-panel (2026-11-28)

Log matériel `platformio-device-monitor-261128-121317.log`, PAK index FNV `3a51cc4d`, 241 entrées, 13/13 BSP, pack 2 457 398 B, index 4 820 B, payload 2 452 554 B, commun 2 226 920 B, BSP cumulés 225 634 B, maximum 25 706 B. Tous les BSP tiennent simultanément. Le cache intégral avec header sector 0, index à 4096 et payload à 12288 termine à 2 464 842 B, ou 2 465 792 B aligné secteur (602 secteurs), laissant **286 720 B** non effacés sur 2 752 512 B. Pas besoin de séparation physique common/BSP ni de deuxième header transactionnel.

V1 baseline (ms, transition UI jusqu'à RELEASE) : Load Sector1 16133 ; New Game Entrance 17126 ; Load Entrance HIT 3707 ; Entrance→Junction 14443 ; Junction→Sector1 14307. Build 12743640..12865370 us ; vérification HIT 355729..357899 us. ARM active=verified=1 ; frame backing=flash sdRangeUs=0 ; sauvegardes chargées, SFX flash et musique SD, shapeData/mediaTexels=0. P0 ne changeait pas la logique de staging. P1 : voir `MILESTONE_MAPFLASH_V2_P1_PENDING_CYD.md`.



---

<a id="record-abf47e18675a1be9"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P1_PENDING_CYD.md:1`

# MAPFLASH-V2 P1 — complete immutable PAK cache (CYD PASS)

Issue #476, draft PR #477, branch `agent/esp32-mapflash-v2`. Base main verified `d1f25ba03688364efba753604f59aa75eb2eaadc`. P0 hardware PASS in `MILESTONE_MAPFLASH_V2_P0_PENDING_CYD.md`. Runtime code `ae018566e25c8ab75c5bfa29ae11a6672d8eebef`.

## Contract

- DMF2 version 2 deliberately rejects V1. One immutable cache for all maps; source PAK header fields represented by the cache header, unchanged complete index and contiguous entire data payload (all entries including all 13 BSPs). Direct translation `payloadFlashOffset + sourceOffset - sourceDataOffset`. No runtime ZIP, no partition changes, no new heap buffer; existing 4096 B transient scratch and 15 KiB L1 retained. No exclusions.
- Current target BSP existence/identity is checked against SD index each prepare. PAK structural identity/index FNV and full flash index/payload FNV required for every HIT; map ID is no longer a cache identity. Runtime target map changes in RAM only. A cache header's persisted map ID is the map that built it, not the most recent visited map; HELP hint may reflect this after deactivation/reboot. No save format change.
- Full capacity checked before erase. Erase header sector first, then only occupied aligned sectors. Index and payload copied with existing callback-safe source seek; verify flash bytes against copy FNV and index FNV against plan. Write header with erased marker, commit marker separately last, read back full header before publishing lease. Failure stays closed. No gameplay fallback to SD.
- P1 preserves V1 integrity semantics (source structural index identity, FNV of copied payload and full flash readback); independent per-entry source CRC validation of every non-BSP asset is not yet added. BSP loader continues existing CRC validation, source probes and preflight unchanged. A modified PAK must be generated with updated CRC/index; arbitrary in-place SD payload corruption with unchanged index is not detected by comparing the index alone.
- No speculative performance claim; full verification on every prepare retained, even where transition and resident arm both call prepare. P2 can investigate duplicated verification/preflight only after P1 hardware PASS.

## Geometry for P0 real pack

Partition 2 752 512 B, source PAK 2 457 398 B, 241 entries, index 4 820 B at flash 4096, payload 2 452 554 B at flash 12288. End 2 464 842 B, aligned erase 2 465 792 B (602 sectors), free aligned 286 720 B (70 sectors). Header 60 B. Index + payload verify 2 457 374 B. First build migrates V1; next transitions should write/erase zero bytes.

## CYD acceptance

Use existing SD and same partition CSV, no erase_flash, normal esp32-cyd or esp32-cyd-inverted if matching panel. Do not alter PAK or saves. First load/start expects V1 MISS and one `[MAPFLASHV2] BUILD` (eraseBytes=2465792, verifiedBytes=2457374, headroom=286720). All subsequent maps and reboot with unchanged PAK expect `[MAPFLASHV2] HIT map=N eraseBytes=0 writeBytes=0 verifiedBytes=2457374 scope=all-maps`, and ARM active=1 verified=1 reused=1 buildUs=0. If two prepare calls occur in transition, both HIT. No additional ERASE/COPY/BUILD. Capture loading RELEASE timings, READY, flash frames sdRangeUs=0, music/SFX, memory and null legacy pointers.

Suggested route: load Sector1 save → exit to menu → New Game Entrance → Junction → Sector1 (or LOAD between distinct map saves if quicker), play/move/shoot/open doors, save to unused slot and reload; power off after a completed build, reboot and load different map to verify persistent HIT. Do not deliberately interrupt a build or corrupt data until dedicated recovery validation. Host model covers direct offsets, all catalog maps, capacity, uncommitted/legacy header and corrupted index/payload rejection; it does not execute actual flash primitives. Hardware PASS below; full CI must be green before merge.

## Verdict CYD — 28 novembre 2026

Candidat testé par contexte `447f7076d538d025feabaeeb760e814dcf3240f4` (Serial sans SHA). Deux captures `platformio-device-monitor-261128-123302.log` (3151 lignes) et `platformio-device-monitor-261128-123829.log` (1433 lignes), POWERON_RESET, profil alternate-panel, 160x120, 0 PSRAM. 1 BUILD, 6 HIT (4 avant reboot, 2 après), aucun strict MISS/FAILED/panic. BUILD 2465792 B effacés, 2457438 B écrits, 2457374 B vérifiés, marge 286720 B. FNV index 3a51cc4d / payload 4eb90778 identiques sur chaque activation. HIT verify 387392..487782 us, eraseBytes=writeBytes=0. 6 sessions READY, NULL shapeData/mediaTexels. 96 frames RA2B journalisées, backing=flash sdRangeUs=0 toutes. 71 lignes SFXP1 MIX/SFXGEN START, musique SD, chargements de sauvegardes V11. 
RELEASE (ms) migration Sector1 18546, New Game Entrance 4539, LOAD Junction 2747, Junction→Sector1 1859, reboot LOAD Sector1 3664, LOAD Junction 2747. V1 Junction→Sector1 14307 ms: 7.70x sur les captures non appariées. Pas de coupure pendant build ni injection corruption sur CYD; pas de validation individuelle des 13 maps en jeu. HELP hint et CRC source non-BSP restent limites documentées. Accord utilisateur explicite pour fusion après PASS. CI initiale a échoué sur un ancien ancrage de test P2Z `struct MapFlashExcludedSpan` supprimé; correction test-only `5136f556b3a53a910ec3c97882c3d63e64290e27`, aucun changement firmware après capture.



---

<a id="record-9b3482d7ba344a6d"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P2_PENDING_CYD.md:1`

# MAPFLASH-V2 P2 — one-shot same-target payload proof (CYD PASS)

Base main verified `07e1557050394fe84a7f029eb0ffd69a20d215a4` (merged P1 #477); branch `agent/esp32-mapflash-v2-p2`; follow-up to #476. P1 already hardware PASS.

## Exact boundary

CHANGEMAP releases the source L1 in EspMapCommittedTransition_commit, prepares the target cache (full verify), resets/loads compact target runtime, then EspAssetPack_residentBegin calls prepare again. The V2 raw cache is immutable within this interval. P2 permits a single adoption of the immediately preceding verified payload, on the same active target. Fresh SD source plan/target existence, committed flash header/geometry, partition identity and flash index FNV are still verified. Prior RAM header must match the new plan and payload FNV from the persisted header. The runtime epoch continues to advance at prepare boundaries. No handoff across boot, deactivation, residentEnd, stage, rejected boundary, failed plan, different map or epoch saturation. Source probe must be closed before prepare/stage. Any mismatch returns to full verification or existing fail-closed rebuild path. A successful handoff consumes eligibility; no chain of skips. All raw partition writers remain inside the existing single-owner stage path; external concurrent flash writers are unsupported. Payload damage *between* two prepares without a header/index change cannot be detected by a handoff: this is a deliberately narrow optimization under the immutable single-writer contract, not general trust across the boot.

No DMF2 format migration, no partition changes, no heap increase (existing 4096-byte verify scratch); one byte of flag in MapFlashState tail padding on Xtensa, local header snapshot 60 B and pointer on stack. No renderer, audio, BSP source probe or save changes. Independent non-BSP CRC and power-loss hardware injection deferred.

## Tests

Existing P1 geometry/model and real L1 oracle retained. New mapflash_v2_handoff_host.py extracts actual prepare/header/FNV/invalidation C++ bodies; mock SD plan and flash memory, count actual index/payload reads; negative cases cover one-shot consumption, wrong map/partition, deactivate, saturation, changed source index, corrupt flash index/header/payload (cold), read errors, rejected active leases, missing source plan. Rebuild mocked fail-closed; not a hardware test.

## Acceptance

Use normal `esp32-cyd` or `esp-cyd-inverted` for the alternate panel. Keep the P1 raw cache and SD PAK unchanged; do not erase_flash. Cold LOAD Junction save: full HIT, verifiedBytes=2457374, no BUILD. Enter Sector 1 through actual CHANGEMAP (not merely LOAD); ideally also Entrance→Junction in same test. Expect first full HIT on target, then one `[MAPFLASHV2] HANDOFF map=2 eraseBytes=0 writeBytes=0 verifiedBytes=4820 priorPayloadBytes=2452554 payloadFNV=4eb90778 once=1 scope=same-target` (map=9 for Junction). ARM active=1 verified=1 reused=1, buildUs=0; no duplicate payload verification. Compare prepareUs and RELEASE time against P1 (Junction→Sector1 1859ms, nonpaired); expected saving roughly one payload scan ~0.4s, not yet measured. Play/open door/shoot; return menu and LOAD again; must see full HIT, not HANDOFF. Optional power cycle then LOAD different save for cold full verification. READY shapeData/mediaTexels NULL, flash render ranges sdRangeUs=0, normal SFX/music. No deliberate power cut/corruption in this round. Hardware PASS pending.

## CYD verdict — 28 November 2026

Candidate a52f9cf86fd25e1de86a8eb833c80f5d171764a1 (contextual SHA), CI push 46142964412 / PR 46142969761 SUCCESS. Log platformio-device-monitor-261128-132240.log: 4049 split lines, SHA256 5c0afc193ef36d1df5ccd4d8641ab692bc64d4ae66647cb160f1189c2a0f804d. POWERON_RESET, alternate-panel, 160x120, no PSRAM. Four full HIT, one same-map HANDOFF, zero BUILD/MISS; index 3a51cc4d payload 4eb90778. Junction cold verify 487874 us; target full 387642 us then HANDOFF 18897 us (4820 bytes vs 2457374, 368745 us saved on scan), ARM prepare 32961 us. RELEASE 1669 ms vs P1 1859 ms / V1 14307 ms (nonpaired). Subsequent menu LOAD map2/1 full verify 387539/387586 us. Four sessions READY NULL shapeData/mediaTexels, 48/48 RA2B flash sdRangeUs=0, three V11 LOADs, no nonzero underrun/underflow/recovery/queueOverflow/sfxRejectedTrack in log. One true CHANGEMAP tested; no second power cycle or corruption injection. P2 PASS, retain same branch for P3.



---

<a id="record-9c7ea4063164ea78"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P3_PENDING_CYD.md:1`

# MAPFLASH-V2 P3 — exact BSP preflight payload from verified flash (CYD PASS, CI repair required)

Same branch agent/esp32-mapflash-v2-p2 / PR #479 / issue #476. P2 hardware PASS recorded in MILESTONE_MAPFLASH_V2_P2_PENDING_CYD.md (candidate a52f9cf86fd25e1de86a8eb833c80f5d171764a1, dual CI green). Main observed 62234324ca6d0667fed59704d93f674d799c294b at P3 start; branch stays on P1 base 07e1557050394fe84a7f029eb0ffd69a20d215a4 for isolated attribution; integrate latest main before final merge.

## Boundary

P2 Serial showed three authoritative SD BSP probes during Junction→Sector1: target 16521 bytes twice, source 21051 bytes once = 54093 bytes of BSP stream payload. V2 already has those bytes verified in raw flash. P3 retains the SD file/header/full sorted index scan and exact entry ownership; hashes the existing SD index scan, requires active verified cache with identical geometry/index FNV, catalog BSP name, exact flash entry metadata at matching index ordinal (hash, offset, size, CRC, flags). Direct bounded translation uses the existing verified flash read helper without L1 pollution or gameplay counters. Snapshot of verifiedFlashEpoch prevents stale proof; flash read/identity failure after selecting flash is fail-closed, never retries SD. Source probe still closes at existing boundary; normal BSP stream CRC/FNV and parser checks unchanged. Inactive or changed SD source identity retains original explicit SD preflight path, not gameplay fallback. No change to PAK format, partitions, L1, audio, save schema or source-file lifecycle. One uint32_t static epoch and bounded locals, no new heap. SD source payload corruption without changed index is not re-read in this path; the previously verified flash copy is authoritative for that lease and the BSP reader checks its CRC. Cold LOAD/START still use SD before first prepare. Non-BSP CRC installation and interrupted-stage recovery remain separate.

## Host oracle

mapflash_v2_bsp_probe_host.py extracts real probe selection, header/translation and payload read functions with mock SD and flash. Tests zero SD payload reads on matching active lease, stale epoch, flash failure without fallback, corrupt flash entry rejection, no active cache, changed SD identity, non-BSP path and invalid boundary. Existing P2 and P1 oracles remain. No local PlatformIO build claimed.

## CYD test

Keep existing PAK/cache/saves, no erase_flash. Normal esp32-cyd or esp-cyd-inverted for alternate panel (verify actual platformio env names). Cold LOAD Junction slot01, enter Sector1 by door, play/shoot/open door, return menu and load Entrance or Sector1. Expect three [MAPFLASHV3] BSP-PROBE lines for maps 2/9/2 (bytes=16521/21051/16521 indexFNV=3a51cc4d crc32=f60dfb2b/4a2c5800/f60dfb2b backing=verified-flash sdPayloadBytes=0 scope=exact-entry), corresponding [PAKSOURCE] PROBE-READ backing=verified-flash cachePollution=no, all BSP STREAM verified=yes with unchanged CRC/FNV. P2 full target HIT plus one HANDOFF, zero BUILD/erase/write. Cold menu LOAD full HIT, no stale HANDOFF. READY NULL shapeData/mediaTexels; RA2B flash sdRangeUs=0, audio no underrun, no strict miss or failed handoff. P3 optimization occurs partly before loading UI, compare actual transition preflight if instrumented; no numerical performance claim yet. Test only after normal/inverted CI passes. No deliberate power cut yet.

## CYD verdict — 28 November 2026

Contextual candidate 20ea023b301b41d27672fe2874e538f1942fb52d; log platformio-device-monitor-261128-133626.log, 278726 B, 1956 splitlines, SHA256 3b726d243d1b0d8898c94a64547d49ed687f7f8aa1848593251ab3d7df0b9d79. Three exact probes map 2/9/2, 54093 BSP payload bytes from verified flash, zero SD payload; CRC/FNV unchanged (f60dfb2b/0716155f, 4a2c5800/fefaf5ca). Four full HIT, one HANDOFF 18717 us (target full 387704 us), no BUILD; RELEASE 1660 ms vs P2 1669 ms (nonpaired, excludes early probes). Four READY, 48/48 RA2B flash sdRangeUs=0, NULL invariants, no nonzero underrun/recovery/overflow/rejected SFX, clean EXIT. No injected corruption or interrupted build. Both final CI runs failed at historical RC4 oracle because sourceProbeFile.read moved to helper; P3 oracle passed before failure. P4a updates RC4 to execute actual helper, preserving INFO/TRACE observer contract. Hardware PASS does not imply CI PASS.



---

<a id="record-e0e487fb16dedd52"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P4A_PENDING_CYD.md:1`

# MAPFLASH-V2 P4a — per-entry CRC integrity (CYD PASS, CI pending)

Same branch / PR #479; P3 hardware PASS, RC4 test repaired. Integrate main 62234324ca6d0667fed59704d93f674d799c294b without changing main.

- Existing DMF2 v2 cache: after full header/index/payload FNV verification, independently validate every PAK file CRC against its index (including non-BSP); directory entries must be empty with zero CRC. Uses existing 4096 B scratch; 16-entry read-only CRC nibble table, 24 B boot-local identity on Xtensa. Subsequent full FNV HITs with same partition/geometry/index/payload FNV reuse CRC proof; P2 handoff inherits prior proof. No persisted format change or rewrite for healthy cache.
- New installs: SD per-entry CRC preflight before header erase, invalidate CRC proof before writer, verify actual flash entry CRCs after existing index/payload FNV and before commit marker. Source failure before erase preserves old physical cache; single-slot installation cannot retain old payload after erase. Reboot recovery uses existing header/marker rejection and source rebuild. No concurrent writers supported; source mutation mid-install rejected when it changes copied entry CRC/index. Existing full FNV scans retained, no CRC per gameplay range; SD payload with unchanged index is intentionally not scanned on healthy cache HIT. No cryptographic authenticity claim.
- Host scanner tests real extracted functions, chunking, CRC known vector, directory, corruption, read error, range rejection and proof reuse; transactional ordering source assertions, not power-cut simulation. P2 oracle stubs CRC helper to retain independent I/O-count contract. RC4 uses real P3 helper and checks selected flash failure without SD fallback.

CYD: keep original PAK/cache, no erase_flash. Power cycle, LOAD Junction slot01: expect CRC-PASS backing=flash entries=241 before first HIT, no BUILD or writes. CHANGEMAP Sector1: CRC-REUSE then HANDOFF, three P3 probes; play, reload slot05, exit, reboot and LOAD: CRC-PASS again, no BUILD. Record CRC scan us, heap, audio, transition; no intentional corruption or interruption in P4a. P4b recovery fault injection remains pending. Normal/inverted CI required before hardware test.

## 28 November — two reboot captures: baseline only, NOT P4a validation

Both 15:37:42 and 15:40:19 captures have zero MAPFLASHV3/V4 and HANDOFF witnesses; all three transition BSP probes are SD-authoritative. Exact binary SHA absent; consistent with P1 behavior, not the P4a candidate. 5 full HIT, zero BUILD, 96/96 RA2B frames flash sdRangeUs=0, four READY with NULL legacy pointers, zero observed nonzero audio error counters, two POWERON_RESET. Index/payload FNV unchanged. RELEASE Junction 2917 ms, Sector1 transition 2006 ms, Sector1 LOAD 3540 ms, Entrance LOAD 3674 ms (nonpaired). Logs: platformio-device-monitor-261128-153742.log (312313 B, SHA256 326f96e2e3c2fbff410d72e844709eac9cbb13174bbd47d3138743644c4d6da9), platformio-device-monitor-261128-154019.log (130513 B, SHA256 c729b41d3adb750ccb1abed05d88bb8018d68d375694496991782b9d3677cfb9).

Candidate 2e477e68b58cf2f612c8b74a57e703d9ed7a1001 double CI failed (push 46145890227 / PR 46145894107) at historical P2Z extracted read core missing P3 helper/epoch; P4a, P3, P2 and RC4 passed; firmware build skipped. r2 adds real P3 helper to P2Z oracle with cache bypass, selected flash failure and stale epoch checks. Only firmware change relative to candidate is boot witness [MAPFLASH-BUILD] milestone=P4a-r2 features=handoff+bsp-flash+entry-crc format=DMF2-v2 (feature label, not commit SHA). P4a remains pending CYD. Verify both CI and the boot witness before replaying test; no erase_flash.

## CYD verdict — 28 November 2026, P4a-r2

Candidate f478e9a6cc1667b8e0f770738e4886972d6434ec (feature banner confirmed both boots). Captures platformio-device-monitor-261128-164025.log, 203027 B, 1344 splitlines, SHA256 fe992cad5928fbcb6ab24d4adeff9c71bbd8a4b2a7d4cdfdf7f549c21bc73b7a; platformio-device-monitor-261128-164442.log, 76701 B, 632 splitlines, SHA256 42b46be36a684409505747cc0cc916cc7fe72ef2182b94894b97c3657cd66709. Cold CRC-PASS 241/241 files, 2452554 B, 635135/634804 us; two CRC-REUSE; four full HIT, one HANDOFF 18845 us, three P3 BSP probes (54093 B flash, SD payload zero). Four gameplay READY, 53/53 RA2B flash sdRangeUs=0, NULL invariants, no nonzero observed underrun/underflow/recovery/overflow/rejected SFX, two clean exit requests; no BUILD or writes. RELEASE LOAD Sector1 4380 ms, Junction 2929 ms, transition Sector1 1708 ms, fresh Entrance 5460 ms. Cold CRC cost real; no paired speed claim. No new SAVE or intentional power-cut. P4a healthy reuse PASS, write-side remains host evidence only. CI r2 push 46156121582 / PR 46156125680 failed at Root-J2 golden main.cpp blob (boot banner), before P2Z and builds. P4b restores main.cpp byte-for-byte and moves banner to default PAK successful open, avoiding weakening historical golden oracle.



---

<a id="record-4ef7f61a60cbf5a3"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P4B_PENDING_CYD.md:1`

# MAPFLASH-V2 P4b — real stage recovery oracle (CI pending)

Same branch / PR #479. P4a healthy cache hardware PASS documented separately. No storage algorithm change in P4b. Boot witness relocated from main.cpp (restored exact main blob) to first successful default SD PAK open: milestone=P4b. No new persistent state beyond one bool, no format/partition changes.

New host C++ oracle extracts production stage, prepare, copy, FNV readback, CRC scanner, proof and header validators. Fake NOR enforces 1→0 writes, erase alignment, failures before/half/after each mutating call, cold RAM reset, all stage readback failures, corruption and source preflight preservation. Mock authoritative source plan and file-open/index lookup only; progress callback deliberately moves source cursor. Assert no active lease after failed stage, valid marker only before first destructive write or after complete final marker, reboot rebuilds interrupted cache and exact index/payload. Synthetic two-entry PAK, not physical power-cut certification; source plan parser is covered separately. Single-slot cache cannot preserve previous payload once destructive erase starts. CI must pass before next firmware test. No intentional hardware corruption requested. Next P5 early read-only activation remains separate.

Host oracle success observed in push run 46161693569 step 16 for candidate 6c9500539ae68b26964593f3b80c75d9c3caac3f. P4b has no storage behavior change; no separate CYD flash requested. P5a extends the oracle and retains the same branch. Full CI not yet confirmed at this checkpoint.

P5a exact candidate CI 46161820112 and 46161824059 complete SUCCESS, including extended P4b host oracle and classic/inverted builds. P4b host validation complete; physical interruption remains untested by design.



---

<a id="record-db3c1b8b9d7d60cc"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P5A_PENDING_CYD.md:1`

# MAPFLASH-V2 P5a — read-only early activation (CYD PASS, integrated CI pending)

At the first successful default SD PAK open (boot asset validation), hash the existing validated index scan. Read and validate the committed raw header against that exact SD geometry/index FNV, hash the flash index and payload and run P4a CRCs before publishing a verified read-only active flash owner. No second SD open, no new persistent allocation, 4096 B transient scratch, no new format or partition. On success close SD File and switch this physical open to flash; subsequent default opens route through existing flash path. No target-map handoff proof is granted. Later gameplay prepare still performs its full verification and reuses CRC proof if identity matches; no relaxation of P2. If cache absent/corrupt/SD identity changed/flash read or allocation fails, continue existing SD startup open without erase/write, and defer rebuild to normal gameplay prepare. Attempt once per boot. Custom SD assets, saves, music untouched. No claim of total boot speedup: full FNV scan moved earlier and may be repeated; first load no longer performs first CRC scan on a healthy boot.

Host test extends P4b production extraction with healthy boot proof, mismatched index, corrupt payload, flash read failure and erased cache; assert zero writes and no target handoff. Source ordering checks verify validated SD index precedes boot route. Physical File close and startup call graph remain CYD validation.

CYD: keep PAK and flash, normal/inverted env as appropriate, no erase_flash. Expect P5a marker and CRC-PASS then BOOT-HIT before [DATA] Native PAK indexed; no erase/write, same menu frame hash if same theme; play music, open Options/Help, START or LOAD slot05, then actual Junction→Sector1, EXIT and reboot. Gameplay full HIT and CRC-REUSE, P2 HANDOFF and P3 zero SD payload remain. Log actual startup and loading times, RAM, audio; no intentional corruption. Cold no-cache path is host-tested only.

## CYD PASS — 28 November 2026

Tested candidate 0b2884056d6e7c7b5c24d7573bbe7d45200a5d67 (P5a banner, SHA contextual). 171023.log: 332863 B / 2389 splitlines / SHA256 0c41ef869b39a87ab5f14f4605e0927cb2397e944657ff3eb1046b7f47411fab; 172123.log: 134442 B / 931 splitlines / SHA256 ebc35d38d7c8f21910ad9660a59ba661987ab587f38838b314f40447386010eb. Both POWERON, 2 BOOT-HIT before DATA, 1057932/1057985us; CRC-PASS 634603/634655us, 241 files, 2452554 B, index/payload 3a51cc4d/4eb90778. Five CRC-REUSE, five full HIT 540728/439333/439393/439131/540677us, one HANDOFF 18857us, three P3 probes 54093B flash SD payload zero. Zero cache writes/erase/build. 96/96 RA2B flash SD=0, five READY NULL, four EXIT, Options and Help pages, no nonzero observed audio error counters. RELEASE 2015 fresh Entrance, 2183 LOAD Entrance, 2861 LOAD Junction, 1724 transition Sector1, 3630 LOAD Sector1 ms. No paired total boot benchmark. First map BSP source not instrumented as P3 flash after teardown; retain as follow-up, not claim. Startup transient heap8 104188 vs prior 108552 after mappings, recovers before gameplay; minimum reserve 10772B. No new save or interrupted build. Both exact candidate CI runs 46161820112/46161824059 green. P4b recovery, Root-J2 and P2Z passed, normal/inverted firmware built in CI. No local build claim. User authorized merge. GitHub 405 required status check PlatformIO esp32-cyd for current base; integrate main edff65dcfcdc0765a45f6f79e946a243a040a2ef (37 changed paths disjoint from 14 candidate paths), docs only beyond combined trees. No bypass.



---

<a id="record-95d45e8dcabcfb65"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md:1`

# MAPFLASH-V2 P6a — one-shot boot proof adoption (CYD + CI PASS)

Base main 7ac080687f25cecdc73a52d59fca90f09e335d61, P2–P5a merged PR #479. P5a material boot verified all 241 files; first prepare redundantly read 2452554 payload bytes again (~540 ms including plan on the first map). P6a adds a single byte in MapFlashState (expected existing tail padding; no heap allocation or on-disk change), not a second owner. Only successful full boot FNV + per-entry CRC activation can arm this flag. First prepare consumes it before reading fresh authoritative SD plan and committed raw header, checks exact prior header bytes, partition pointer, layout/index identity, non-saturated epoch and fresh flash index FNV. If all match, adopt payload once, no new P2 handoff from that adopted proof. Otherwise existing full verification/rebuild path. No persistent boot proof, no skip across actual residentEnd/deactivation/stage, bad boundary, failed runtime flash read, invalid index open or BSP probe mismatch. P2 behavior unchanged. Source payload stays immutable under the same raw partition writer contract as P2. As with P2, a spontaneous bit flip after full verification and before adoption is not independently detected by a skipped payload scan; no guarantee against that hardware fault. 

First-map BSP inventory uses regular EspAssetPack_open; P3 exact-entry source probe is for transitions/death. Missing P3 marker in P5a first map was not proof of SD I/O. No speculative lifecycle changes or new BSP API in P6a; separate measured witness if needed. SD overrides, music and saves unchanged.

Host: existing P4b production body harness extends full boot -> different target first prepare with header+index reads only, subsequent full scan, clear/deactivate, bad boundary, epoch saturation, altered map hint (exact raw header mismatch) and corrupt index recovery. P2/P3/CRC oracles remain. CI + CYD pending. No local build claimed.

CYD: normal or inverted env, preserve flash and SD. Reboot, Start Game or LOAD, enter gameplay then EXIT and LOAD another slot without reboot. Expect P6a banner, CRC-PASS and BOOT-HIT; exactly one [MAPFLASHV6] BOOT-ADOPT (verifiedBytes=4820, priorPayloadBytes=2452554, nextHandoff=0) for first healthy prepare, subsequent full HIT and existing inter-map HANDOFF unchanged; no erase/write, NULL invariants, unchanged BSP CRC/FNV, audio and RAM. Compare RELEASE with P5a 2015 fresh Entrance / 2183 checkpoint Entrance, not paired benchmark. If boot proof is revoked by an actual lifecycle boundary, full HIT is intentional; inspect logs before widening scope.


## CYD PASS — 28 November 2026

Candidate ad4b11a53551e0f176e9da4306a7edd807d88ad4 (P6a signature; SHA contextual). Serial platformio-device-monitor-261128-191308.log: 208576 bytes, 1434 splitlines, SHA256 0976fbd1cd1f7219651805fd387b49cdbd35f6103fcbc0745b156b0adc362677. POWERON; CRC 634780us, BOOT-HIT 1058107us. First LOAD slot05 Sector1: exactly one BOOT-ADOPT, verifyUs119244, 4820B fresh index / 2452554B prior payload, nextHandoff=0; RELEASE1829ms. In-session LOAD slot01 Junction: full HIT 439237us RELEASE2966ms; actual Junction->Sector1: full HIT439333us + HANDOFF18912us, RELEASE1550ms. Three P3 probes 54093B, same BSP CRC/FNV, 48/48 RA2B flash sdRangeUs=0; three READY NULL; min reserve12328B. Zero erase/write/rebuild, no nonzero observed audio underrun/underflow/recovery/queueOverflow/sfxRejectedTrack. Clean SYS EXIT / MENU-READY, checkpoint unchanged. No new save, fresh Start Game or physical corruption tested. First verification ~421ms shorter than P5a first full HIT 540728us (unpaired). No attribution of whole RELEASE difference to this change.

CI push 46172661517 and PR 46172674857 failed at RC3 host extraction: missing mapFlash.bootProofEligible mock. P2/P3/P4a/P4b including extended P6a assertions passed; real NOR matrix 24 write/erase cuts and 10 read failures. Fix test-only RC3 mock and assert boot proof revoked on accepted and rejected residentEnd; add negative mutation. No production code changes after CYD. Full CI required before authorized merge.

Follow-up: RC3 fix CI push 46174917731 / PR 46174921711 SUCCESS, integrated P6a push 46179222571 / PR 46179226508 SUCCESS. P6b consolidated on original branch; see P6b evidence.



---

<a id="record-253fb0cba0d0a82d"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md:1`

# MAPFLASH-V2 P6b — bounded flash open index validation (CYD + CI PASS)

Consolidated P6a/P6b in original agent/esp32-mapflash-v2-p6, single draft PR #482. Base integrated P6a 1e150c450dd66b68aa864ad242b05fe46310c0c9. Only physical default PAK opens with active flash are changed: read the full sorted index in blocks of 25 x 20 bytes, validate each entry's original nonzero hash, bounds and global strict ordering across blocks; additionally compare FNV against the verified header. On any error reject the open, revoke boot adoption proof, reset physical owner, no SD fallback. Ordinary SD opens, sourceProbeBegin, logical resident reuse, lookup, P2/P6a proof rules, and gameplay reads unchanged. 500 B temporary stack (no heap or persistent cache), 241 -> 10 raw reads / 4820 B, including 320 B tail; physicalReads counts actual transactions. Four nonresident success logs maximum per boot plus one per resident physical open. No change to DMF2, partition or SD overrides.

Host extracts production helper, entry validator, decoder and FNV; test 1/24/25/26/50/241/4096 entries, exact read totals, failure at each of ten reads, zero/duplicate/descending hash across blocks, last entry bounds/overflow, structurally valid index corruption. Source contract checks fail-closed reset and no lookup path. CI and CYD pending, no local build claimed.

CYD: preserve flash and SD; normal esp32-cyd or inverted as appropriate. Reboot; navigate menu Options/Help if desired, LOAD Sector1, play, LOAD Junction or return menu, cross Junction->Sector1. Expect P6b banner, BOOT-HIT then one BOOT-ADOPT, INDEX-BATCH entries=241 bytes=4820 calls=10 oldCalls=241 fnv=3a51cc4d scratch=500 backing=flash; both resident and nonresident witnesses, no cache writes, unchanged CRCs, P2 handoff and RA2B backing=flash sdRangeUs=0. Observe heap and elapsed times; no claim of measured speedup until logs.

## CYD PASS — 29 November 2026

Candidate bdf50752439e2b3c3689b06bc4c5b580085693e4 (P6b feature banner, contextual SHA). Serial platformio-device-monitor-261129-111839.log, 477468 bytes, 3315 splitlines, SHA256 95d45b62d8d7294378343f99945f80edc538ddfb9588122e5291266edaff2f16. POWERON, CRC-PASS 634673us, BOOT-HIT 1058002us, BOOT-ADOPT exactly once 119067us. INDEX-BATCH seven witnesses (4 nonresident/3 resident): 1923,1846,1862,1851,1930,1933,1921us; 241 entries, 4820B, 10 calls vs 241, FNV3a51cc4d, scratch500. Two full HIT 439111/439310us, one handoff18795us; three P3 BSP probes 54093B flash, 48/48 RA2B flash sdRangeUs=0, three READY NULL, reserve minimum12016B. RELEASE LOAD Sector1 1693ms, LOAD Junction2778ms, actual transition1369ms (P6a1829/2966/1550, nonpaired, no attribution of total delta). Options/theme save and Help paging/return OK, clean SYS EXIT saveWrite=no, no observed nonzero audio underruns/underflows/recovery/overflow/drop/reject. Zero MAPFLASH erase/write/rebuild. No fresh Start, new game SAVE, forced corruption or power cut tested. Host P6b batch fault matrix and normal/inverted builds PASS in CI push 46179982789 / PR 46179986501; original temporary ref push 46179319236 also SUCCESS. No local build. Next: group authoritative SD index reads while preserving every per-entry check and source identity; never skip SD preflight based on cached identity alone.



---

<a id="record-df293a8c3265626a"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P6C_PENDING_CYD.md:1`

# MAPFLASH-V2 P6c — authoritative SD plan/probe index batching (CYD + CI PASS)

Same branch agent/esp32-mapflash-v2-p6, PR #482. P6b CYD evidence committed separately ef55c22a1e82bb911e43b60f057a928c5e183590, docs-only. Integrate latest main 4330ee099291bf3014454acd3c1754b4f12c6d04; overlapping status/docs/workflow reconciled on main, no other overlap. P6c batches sequential SD index reads for mapFlashBuildSourcePlan and sourceProbeBegin only, 25 records / 500B stack each, no heap/cache, no new ownership. Original per-entry validation, strict order across windows, FNV byte order, BSP catalog inventory/overlap and exact-entry flash comparison retained. No change to ordinary SD open, sourceProbe lease lifetime, flash CRC, DMF2 or gameplay. On any short read fail closed; no fallback after flash failure. Timed SD-INDEX logs count File.read calls (not physical card SPI transactions), excluding header/seek and payload. Existing P3 host extracts real plan/probe, with 241-entry corpus and ten short-read injection points in each, order/bounds corruption, exact FNV and target entry past five windows; original P3 tests retained. Candidate CI and CYD PASS below; no local firmware build claimed.

CYD: preserve cache, reboot, fresh Start Game (previous P6b tested LOAD only), play Entrance, transition to Junction and Sector1 if available or LOAD Junction then cross to Sector1. Expect P6c feature banner, SD-INDEX scope=plan/probe entries=241 bytes=4820 calls=10 oldCalls=241 fnv=3a51cc4d scratch=500; P6b INDEX-BATCH and P6a/P2 proofs unchanged, zero cache erase/write, all gameplay reads flash, CRC and NULL invariants, clean exit. Compare plan/prepare and transition times, no measured improvement claimed until CYD. 

## CYD + CI PASS — 29 November 2026

Candidate f9b7ef7b7e2c2dba49649bc8eccff715eaa2d17c, signature P6c (SHA contextual, not embedded). Serial platformio-device-monitor-261129-121240.log, 438740 bytes, 3278 splitlines, SHA256 58d416f4be6ccf0ed27d70c88b7b822b8888c933c6a3b4ad07383b2d2e5b521e. One POWERON; CRC-PASS634962us and BOOT-HIT1058306us. Seven flash index scans (2055,1973,1973,1974,2085,2084,2010us). SD plan scans 7253,7222,7260,7250us; probes 7464,7467,7400us; all 241 entries /4820B /10 calls /FNV3a51cc4d, 1617 fewer File.read calls vs per-entry scan. BOOT-ADOPT once map1 with cachedMap2, verify125691us, prepare163948us; full HIT map9 437468us prepare465734us and map2 437668us, same-map next HIT17042us prepare38091us. P3 probes map2/9/2, 54093B, zero SD payload; CRCs f60dfb2b/4a2c5800. 48/48 RA2B frames backing flash sdRangeUs=0. All three READY shapeData/mediaTexels NULL; reserve11364/20136/13400B. RELEASE fresh Entrance1427ms, LOAD Junction2789ms, actual Junction->Sector1 1383ms. No paired timing comparison; SD batching witness counts calls, not SPI physical transactions. Options back, HELP real Entrance preview, intro/new game, doors/dialog/pickup and gameplay exercised; clean SYSEXIT MENU-READY e0289b39, checkpoint unchanged. No observed nonzero underruns/underflows/recovery/queueOverflow/audibleSfxDropped/sfxRejectedTrack, no MAPFLASH writes/erase/rebuild. No new SAVE, forced corruption or power-loss injection on hardware. Both CI runs SUCCESS: push 46252847406, PR 46252851519. Freeze candidate, documentation-only follow-up. User authorizes merge before next milestone.



---

<a id="record-87926059fb37d7b7"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P7AB_PENDING_CYD.md:1`

# MAPFLASH-V2 P7ab — CYD + CI PASS

Tested candidate contextual SHA `7e56343d1e1a7f7e9344b231fc0f30eea65e01b0`, PR #490. Both CI runs SUCCESS (push 46405368461, PR 46405403048). Production ordinary SD index batches 25 entries/500B, optional boot FNV; immutable CRC32 byte table exact against independent bitwise oracle; FNV timing. No local firmware build claimed.

Serial `platformio-device-monitor-261130-225713.log`: 310364 B, 2250 splitlines, SHA256 `58eee1970ee95f707ea11fdaed4d8e3f6ca6eb27742180ef0d485b5914bace6a`. Alternate-panel profile, one POWERON. Four ordinary SD opens 6905/6670/6641/6637us, 10 calls vs 241 /4820B; boot FNV3a51cc4d, other opens fnvComputed=0 by design. CRC-PASS 241 files/2452554B 552549us vs P6c634962us; BOOT-HIT977017us vs1058306us. Three FNV scans each 599 reads/2452554B, readUs308699/308665/308665 hashUs113690/113620/113627, payload4eb90778. BOOT-ADOPT125804us once; two full HIT441085/441469us, HANDOFF17225us, two CRC-REUSE. Three BSP flash probes 16521+21051+16521=54093B, 48/48 RA2B flash sdRangeUs=0. Fresh Entrance, LOAD Junction, actual Sector1 transition RELEASE1397/2727/1376ms (nonpaired). Three READY NULL; reserve11364/20136/13400B. Two clean SYS EXIT, no save, zero observed underruns/underflows/recoveries/queueOverflow/drop/reject, no flash erase/write. No new SAVE or physical interruption/fault injection. Firmware candidate evidence frozen; subsequent code belongs to P7b mmap. Main integration separate.



---

<a id="record-5a542009af3b5eef"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P7B2_PENDING_CYD.md:1`

# MAPFLASH-V2 P7b2 — CYD + CI functional PASS / performance REJECTED

Serial platformio-device-monitor-261130-234743.log, 415870 bytes, 3084 splitlines, SHA256 182f8e616ccebacf54b34bbe5062116249d0983018fe5de0247837f0b33c1756. Contextual candidate 10a26a06826bf51bbea0989d9b5480d098e9d648. Push CI 46524103560 and PR CI 46524113993 SUCCESS. One POWERON, alternate panel. Three FNV-MAPPED:
| scope | mapUs | scanUs | unmapUs | sumUs |
|---|---:|---:|---:|---:|
| boot |7550|431002|6290|444842|
| Junction |7579|431031|6300|444910|
| Sector1 |7593|431015|6299|444907|

All 2452554B, 38 windows, FNV4eb90778, liveHandles=0. No mmap unavailable/bypass. P7ab boot raw 308699+113690=422389us; mmap +22453us (+5.3%). CRC-PASS552423us/241 files unchanged, BOOT-HIT1000544 vs977017us. BOOT-ADOPT125948us, full HIT467260/467532us, HANDOFF17381us, 2 CRC-REUSE. SD open 6835/6663/6638/6666us, 10/241. 3 BSP probes 16521+21051+16521=54093B, exact CRC f60dfb2b/4a2c5800/f60dfb2b. 48/48 RA2B flash sdRangeUs=0, three READY NULL, reserve11364/20136/13400, RELEASE1383/2752/1409ms (nonpaired). Two EXIT-CONFIRMED saveWrite=no, no observed erase/write/underrun/underflow/recovery/queueOverflow/drop/rejected SFX. No physical fault injection or new SAVE. Functional success but slower; do not retain production mmap. Restore exact P7ab raw scanner and recovery harness; no proof or format change. P7c separate boundary.




---

<a id="record-aa045f1d99ddea9e"></a>

**Retained source:** `ESP32/MILESTONE_MAPFLASH_V2_P7C_PENDING_CYD.md:1`

# MAPFLASH-V2 P7c / FINAL — CYD + CI PASS

## Candidat et preuves
Firmware contextual `113f5910e25afadf7a4b2ce4a5e7b784cfbd15d5` (main `8eca2bd3ae931323c0fa215142fc33b843f5396f`), PR #490. CI push 46531685375 and PR 46531696970 completed SUCCESS; PR job PlatformIO esp32-cyd includes all six MAPFLASH host suites, classic/alternate release, diagnostic bringup and production trace builds. No local build claimed.

Serial `platformio-device-monitor-261201-004529.log`: 268307 bytes, 1963 splitlines, SHA256 `70ff9e01462b0d28bb10cb61d1538cebff5c3e59ac5ce66abb8180f021e27ff3`. One POWERON, ESP32-D0WD-V3 rev3, 240MHz, 4MiB flash, no PSRAM, alternate-panel, P7c banner. Last line truncated during menu music SIGNAL after second successful EXIT; no inference from truncated suffix.

## P7c hardware
Three authoritative source probes, all 241 entries/4820B/10 calls, FNV3a51cc4d, times 7487/7483/7443us. At lines 1395–1400, 1422–1427, 1434–1439: map2/map9/map2; 16521/21051/16521B, CRC f60dfb2b/4a2c5800/f60dfb2b; all PROBE-LEASE backing=verified-flash sdFile=CLOSED logical=1 epoch=5 followed by PROBE-READ verified-flash, no cache pollution. Total 54093B BSP payload, zero SD payload. CHANGEMAP source9 target2 COMMIT and READY. Logical lease still prohibits general verifiedFlashLeaseEpoch and duplicate begin; revocation/read error fail closed; explicit SD route retains SD file. Host tests witness closure, idempotent end, duplicate begin, epoch/read failures, unchanged audio policy. No hardware negative fault injection in this run.

## Timings and invariants
| witness | us |
|---|---:|
| boot raw FNV (308077+113663) | 421740 |
| Junction raw FNV (308066+113659) | 421725 |
| Sector1 raw FNV (308068+113665) | 421733 |
| CRC-PASS | 552438 |
| BOOT-HIT | 976359 |
| BOOT-ADOPT | 125861 |
| Junction full HIT | 440611 |
| Sector1 full HIT | 440933 |
| same-target HANDOFF | 17253 |

All FNV scans 599 calls/2452554B, FNV4eb90778, scratch4096. CRC 241 files, 0 directories, 2452554B; two CRC-REUSE scope boot-identity, no changes to proof criteria. Four ordinary SD open scans 6948/6724/6674/6707us, 10 vs 241 calls, boot only FNV. Four SD plan scans 7219/7194/7233/7219us. Seven flash INDEX-BATCH 1858–1956us. Cache geometry unchanged: PAK2457398B, index4820B, staged payload2452554B, metadata12288B, partition2752512B, 13/13 BSP, common2226920B + all BSP225634B; max BSP25706B. Plan-only headroom479232B is lower-bound planning geometry, not free space in all-maps layout. Physical partition minus metadata minus staged payload = 287670B, not claim of allocatable firmware flash.

Fresh Entrance, LOAD Junction, actual Sector1 transition RELEASE1401/2866/1397ms (nonpaired, not proof of total loading speedup). Three ENGINESESSION READY shapeData=0x0 mediaTexels=0x0; reserve11364/20136/13400B. 48/48 RA2B frames flash sdRangeUs=0. Five reported eraseBytes/writeBytes both zero; no observed strict miss or probe failure. Audio counters: 23 underruns=0 witnesses, 5 underflows=0, 11 recoveries=0, 17 recoveryStarts=0, 6 queueOverflow=0/drop=0/sfxRejectedTrack=0. Two SYS EXIT and SYSEXIT MENU-READY, saveWrite=no, resident empty. Existing LOAD exercised, no new SAVE. No changed PAK, fresh rebuild or physical interrupted-write test this session; host recovery and corruption matrices passed.

## Final campaign audit
- P7a: SD open index batching 25 records/500B, preserves per-entry bounds/order validation and boot FNV; 241->10 calls (-95.85%).
- P7b1: byte CRC32 table preserves reflected IEEE CRC and initial/final XOR. P6c634962us -> P7c552438us (-13.0%); BOOT-HIT1058306->976359us (-7.7%). No claim of faster whole loading or more RAM. Table adds 960 constant bytes vs nibble table, no persistent heap owner.
- P7b2: mmap functionally passed but +5.3% boot FNV time; removed, exact raw FNV and recovery harness restored before P7c. No runtime mmap or SDK header additions retained.
- P7b3: combined CRC/FNV scan not implemented; hash-sorted index does not prove physical non-overlap/coverage; retain independent validations. Future optimization requires actual PAK layout evidence, bounded scratch and corruption oracle.
- P7c: SD file released after authoritative index and exact entry match, logical ownership and epoch checks retained. No permission change for audio, no concurrent SD, no ZIP, no new explicit owner, unchanged PAK/partition/DMF2-v2.
- Final diff restricted to PAK source/header, four existing MAPFLASH host tests and docs. No renderer/gameplay/audio/save/partition changes in P7 delta from current main. CI full host and firmware green. This post-test commit is docs-only. No further firmware flash required for this campaign provided main stays compatible; maintainer decides merge. Issue #476 broader historical recovery/format scope not automatically closed.




---

<a id="record-2ac930b9a83095d5"></a>

**Retained source:** `ESP32/MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md:1`

# Root-J4 — Démarrage mappings sans lecture du singleton global : PASS matériel classic CYD (11 novembre 2026)

- **PR** : https://github.com/Kharn27/DoomRPG-RE/pull/310 ; [issue audit Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302).
- **Candidat testé** : `3b7f209a341d5d70a145e617d78a561cd0377ade` basé sur `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` après fusion Root-J3 #307. Le SHA firmware **n'est pas imprimé** dans le Serial ; attribution à la branche et au candidat flashé selon le contexte fourni par l'utilisateur.
- **Log CYD réel** : `device-monitor-261111-175021.log`, **1626 lignes / 188731 octets**, ESP32-D0WD-V3 dual core 240 MHz, flash 4194304 B, **PSRAM=0** ; une séquence `POWERON_RESET` visible, SD 240 MiB et `DoomRPG-ESP32.pak` 241 entrées.
- **CI du candidat** : [pull request #43058391427](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058391427) et [push #43058381041](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058381041) **SUCCESS**. Garde Root-J4 C réellement extraite 4096 cycles avec deux identités distinctes et cas fail-closed ; garde ancienne native Render/mappings 4096 cycles + parité FNV du chargeur ; gardes J2/J3 strictes, SDL-F8, 3 firmwares et rejets ELF du desktop. `esp32-cyd` RAM statique **80768 B**, flash **859477 B** (inchangés). Bringup **80912 / 882181 B**, trace **80808 / 877597 B** (RAM / flash). Pas de claim de gain heap dynamique.
 
## Frontière Root-J4

`ESP32/src/esp_legacy_config_mappings_startup.c` n'a plus `extern DoomRPG_t* doomRpg`. Le seul test du processus global dans `EspLegacyConfigMappingsStartup_start(int renderStartupReady)` devient `root == NULL` avec l'API permanente `EspLegacyConfigMappingsStartup_start(DoomRPG_t* root, int renderStartupReady)`. `ESP32/src/main.cpp` transmet son root processus, le header déclare `struct DoomRPG_s`. Le parser existant `EspLegacyMappings_load(render)` et les quatre tableaux persistants ne changent pas, tout comme le backing PAK, la lecture bornée en utilisant le framebuffer partagé comme scratch, les allocations, les refus préalables `renderStartupReady`, root, Render, mappings absentes et idempotence `configMappingsAttempted/configMappingsReady`. **Aucune suppression du token processus 1 B, aucun changement aux owners native world, renderer ou framebuffer.**

Le premier CI du code candidat `d381b055219b9ae19baf21a44e8cf32c99c7b7c0` échouait uniquement parce que le **test de régression historique** `native_render_mappings_retirement_host.py` cherchait encore l'ancienne signature. Correction **tests-only** `3b7f209a341d5d70a145e617d78a561cd0377ade` pour appeler le root explicite et préserver ses 4096 cycles et son FNV ; le blob de production n'a pas été modifié. Les tests Root-J2/J3 réversent explicitement le changement J4 du même `main.cpp` pour maintenir la comparaison octet pour octet contre leur véritable blob Git d'origine.

## Observations sur la carte

- **Boot jusqu'au menu** : CORE `READY`, LAYOUT `READY` (160x120 et viewport 160x80), PRERENDER `READY` (`j.bmp` 4264 B, `p.bmp` 156 B ; storage j 4156 B), RENDERSTART `READY` (sintable 1024 B, palette 3280 entrées, framebuffer 38400 B), et enfin `[CONFIGMAP] READY`. `mappings.bin` **8392 B**, `texelOffsets=592`, `bitShapeOffsets=1300`, `textures=152`, `sprites=252`, payload **8376 B**, plus grosse allocation **5200 B**, `INSTALLED` heap8 **126060 B**, `largest8=86004`. Aucun ZIP runtime ni `mediaTexels` map-wide.
- **MENU_MAIN / HELP / OPTIONS** : page HELP 112 lignes, scroll et retour BACK ; OPTIONS→VIDEO→BACK→MENU, frame du menu déterministe `1945fafa`, thème = 0 configuré et orientation INVERSE. La différence avec le FNV du jalon J3 (thème changé) est attendue et non une régression.
- **Nouveau jeu / gameplay** : intro chargée depuis les quatre assets PAK (total planifié 33236 B, pics par fichier) avec input/clock natifs, `INTRODISP READY recovered=34116`, `/intro.bsp` `Entrance` `sourceCRC=623f34e4`, arène immutable **14095 B**, reprise de map 1, `ENGINESESSION FRESH-VISIBLE`, HUD, déplacements et rotation, caisses, portes et fermeture différée après tour, dialogue sélection 8, dialogue d'entrée 26, pickup dont Fire Ext et armure, `HUB`/sortie.
- **Checkpoint V11 / combat** : sortie puis LOAD depuis `/DoomRPG-ESP32-slot04.sav` **5604 B**, `NATIVESAVE LOAD version=11` avec ressources/script/lines/transformations/automap/monstres/positions/activation restaurés. `ENGINESESSION RESUME-VISIBLE`, déplacements, portes, projectile Malwrath : **2 `MALWRATHPROJECTILE CLEAR`**, **2 `MONSTERRETAL COMMIT`** après animation, et combat du joueur, puis seconde sortie. **4 `DOORANIM COMPLETE`**, **15 `PICKUPMINI START` / 14 `END`** dans le fichier (une miniature non vue en END ; pas une erreur fatale).
- **RAM et teardown** : **2× `HEADROOM_OK`** avec `margin8=28436 / 27624 B`, `marginDMA=69396 / 68584 B` ; **2× `RESIDENTRESET released=18008 empty=1`**, `before=1/1/1/1/1/1/1`, `after=0/0/0/0/0/0/0` ; **2× `SYSEXIT MENU-READY frame=1945fafa`**, session OFF, resident empty, saveWrite=no. **13 occurrences** de `shapeData=0x0 mediaTexels=0x0`, **27 `ALIVE`**.
- **Diagnostics / réserves** : **6× `NATIVEFRAME BOUNDARY-INLINE`**, diagnostic connu et non fatal ; **0** Guru Meditation, watchdog, stack fault, backtrace, abort et erreur `[ERROR]` dans le Serial. Le log n'exerce pas les branches erreur `root=NULL` ou PAK absente sur matériel : leur fail-closed est vérifié dans les tests hôte, pas revendiqué comme hardware-pass.

**Verdict : PASS matériel ciblé Root-J4 sur classic CYD.** Après validation, produire uniquement le rapport Markdown et les deux ajouts en tête des documents de référence ; comparer le SHA candidat → docs commit pour garantir **docs-only**. Vérifier CI du commit docs-only, readiness et fusion **uniquement sur autorisation explicite**, puis repartir du vrai main et de son SHA. Root-J4 ne signifie pas que tous les alias desktop ou SDL sont retirés : poursuivre par audit précis des propriétaires restants, et ne pas supprimer un token d'identité utilisé pour teardown juste pour économiser 1 octet.



---

<a id="record-f67eb575f1f24911"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:260`, `ESP32/DOCUMENTATION.md:256`

## MAPFLASH-V2 P7 FINAL — CYD + CI PASS / merge-ready (1 décembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [P7c et audit final](MILESTONE_MAPFLASH_V2_P7C_PENDING_CYD.md). Candidat contextual `113f5910e25afadf7a4b2ce4a5e7b784cfbd15d5`, main `8eca2bd3ae931323c0fa215142fc33b843f5396f`; CI push 46531685375 / PR 46531696970 SUCCESS. P7c: 3/3 probes flash sdFile=CLOSED logical=1 epoch=5, 54093B exact BSP, aucun fallback SD; politique audio inchangée. FNV brut restauré 421725–421740us, CRC552438us, BOOT-HIT976359us vs P6c1058306us, BOOT-ADOPT125861us unique, full HIT440611/440933us, HANDOFF17253us, 2 CRC-REUSE. SD index open/plan/probe 241->10 appels, 500B scratch; CRC/FNV scratch4096B. 48/48 RA2B flash SD=0, 3 READY NULL, réserve min11364B, deux EXIT propres, zéro erase/write/underrun/recovery/drop/reject observé. RELEASE1401/2866/1397ms non apparié. P7ab retenu, P7b2 mmap retiré (mesuré plus lent), P7b3 fusion des scans différée, P7c validé. Aucun changement de code post-test. Couverture matérielle warm-cache: pas de nouvelle SAVE, rebuild, PAK modifié ni coupure pendant écriture sur ce log; matrices hôtes CI intactes. PR prête pour revue/fusion par mainteneur; ne pas fusionner automatiquement.

---




---

<a id="record-a7d9ba48e10ee3f2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:272`, `ESP32/DOCUMENTATION.md:268`

## MAPFLASH-V2 P7b2 — CYD + CI functional PASS, performance REJECTED (30 novembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [P7b2 evidence](MILESTONE_MAPFLASH_V2_P7B2_PENDING_CYD.md). Tested candidate contextual SHA `10a26a06826bf51bbea0989d9b5480d098e9d648`, CI push 46524103560 / PR 46524113993 SUCCESS. Three full mmap FNV 444842/444910/444907us vs raw P7ab422389us boot (+5.3%); same payload4eb90778 and index3a51cc4d, 38 windows per scan, liveHandles=0. CRC552423us, BOOT-HIT1000544us, BOOT-ADOPT125948us, full HIT467260/467532us, handoff17381us. RELEASE1383/2752/1409ms nonpaired. Three READY NULL, reserve min11364B, 48/48 RA2B flash SD=0, BSP probes54093B, no erase/write/underrun/recovery/rejected SFX observed, two EXIT no save. Reject mmap for performance; restore P7ab raw FNV and remove experimental test/SDK includes. P7c next: close physical SD probe file after verified flash entry match, retain logical lease, unchanged audio policy; combined validation pending.

---




---

<a id="record-02946d2e7fb95c4f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:278`, `ESP32/DOCUMENTATION.md:274`

## MAPFLASH-V2 P7ab — CYD + CI PASS (30 novembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [preuve P7ab](MILESTONE_MAPFLASH_V2_P7AB_PENDING_CYD.md). Candidat contextual `7e56343d1e1a7f7e9344b231fc0f30eea65e01b0`, CI push 46405368461 / PR 46405403048 SUCCESS. Boot SD open 10/241 appels, CRC-PASS552549us (P6c634962), BOOT-HIT977017us (1058306), FNV read308665–308699us/hash113620–113690us sur 599 lectures/2452554B. BOOT-ADOPT125804us, full HIT441085/441469us, HANDOFF17225us. Trois READY NULL, réserve min11364B, 48/48 RA2B flash SD=0, 3 BSP probes54093B, zéro erase/write/underrun, deux EXIT propres. RELEASE1397/2727/1376ms non apparié. P7b suite: accès mmap borné pour le FNV de lecture seule, CRC et proofs inchangés. Main audio `8eca2bd3ae931323c0fa215142fc33b843f5396f` intégré séparément, validation combinée requise.

---




---

<a id="record-25dca01db8f7f87f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:290`, `ESP32/DOCUMENTATION.md:286`

## MAPFLASH-V2 P6a–P6c — CYD + CI PASS (29 novembre 2026)

PR [#482](https://github.com/Kharn27/DoomRPG-RE/pull/482), [P6a](MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md), [P6b](MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md), [P6c](MILESTONE_MAPFLASH_V2_P6C_PENDING_CYD.md). Candidat P6c f9b7ef7b7e2c2dba49649bc8eccff715eaa2d17c, CI push 46252847406 / PR 46252851519 SUCCESS. CYD: fresh Entrance, LOAD Junction, transition Sector1; 4 SD plan scans 7222–7260us et 3 probes 7400–7467us, tous 241->10 appels File.read /4820B FNV3a51cc4d; 7 flash INDEX-BATCH 1973–2085us, BOOT-ADOPT inter-map125691us unique, 2 full HIT437468/437668us + handoff17042us, BSP flash54093B, 48/48 RA2B flash SD=0, trois READY NULL, réserve min11364B, zéro erase/write, audio sans underrun/recovery/drop observé, sortie propre. RELEASE1427/2789/1383ms. Pas de nouvelle sauvegarde ni fault injection matérielle. P6c firmware gelé; fusion autorisée, CI intégrée au main courant requise si avancé. Suite: audit des ouvertures SD ordinaires et coût de vérification payload, sans affaiblir CRC/FNV.

---




---

<a id="record-2a82553c19fd0a65"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:296`, `ESP32/DOCUMENTATION.md:292`

## MAPFLASH-V2 P6a–P6b — CYD + CI PASS (29 novembre 2026)

PR [#482](https://github.com/Kharn27/DoomRPG-RE/pull/482), [P6a](MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md), [P6b](MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md). Candidat bdf50752439e2b3c3689b06bc4c5b580085693e4 (signature P6b), CI 46179982789/46179986501 SUCCESS. Sept INDEX-BATCH 1846–1933us, 241->10 lectures de 4820B FNV3a51cc4d, BOOT-ADOPT119067us unique, deux HIT intégraux, HANDOFF18795us, trois probes BSP flash54093B, 48/48 RA2B flash SD=0, trois READY NULL, réserve min12016B, zéro erase/write, sortie propre. RELEASE 1693/2778/1369ms (non apparié). P6c (historique du lancement): lectures groupées index SD plan/probe, aucun skip de validation ni changement format. Main 4330ee099291bf3014454acd3c1754b4f12c6d04 intégré, CI et CYD combinés désormais PASS (voir P6c ci-dessus).

---




---

<a id="record-44440c037fd4cebb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:344`, `ESP32/DOCUMENTATION.md:340`

## MAPFLASH-V2 P2–P5a — CYD + CI PASS (28 novembre 2026)

PR [#479](https://github.com/Kharn27/DoomRPG-RE/pull/479), issue #476. Candidat matériel `0b2884056d6e7c7b5c24d7573bbe7d45200a5d67` (signature P5a, SHA contextuel). [P5a verdict](MILESTONE_MAPFLASH_V2_P5A_PENDING_CYD.md), [P4b recovery](MILESTONE_MAPFLASH_V2_P4B_PENDING_CYD.md), [P4a CRC](MILESTONE_MAPFLASH_V2_P4A_PENDING_CYD.md), [P3 BSP](MILESTONE_MAPFLASH_V2_P3_PENDING_CYD.md), [P2 handoff](MILESTONE_MAPFLASH_V2_P2_PENDING_CYD.md). Deux BOOT-HIT avant DATA en 1057932/1057985 us, CRC 241 fichiers/2452554 B, 5 CRC-REUSE, 5 HIT + 1 HANDOFF 18857 us, 3 probes BSP flash 54093 B, 0 erase/write, 96/96 RA2B flash sdRangeUs=0, 5 sessions NULL, 4 EXIT, Options/Help, audio sans erreur observée. RELEASE Entrance fresh 2015 ms, LOAD Entrance 2183 ms, Junction 2861 ms, transition Sector1 1724 ms, LOAD Sector1 3630 ms (captures non appariées). Marge RAM minimum 10772 B; surcoût temporaire startup ~4364 B résorbé avant gameplay. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46161820112) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46161824059) SUCCESS, builds normal/inverted. P4b fault matrix hôte PASS; pas de coupure physique ni nouveau SAVE testé. Main edff65dcfcdc0765a45f6f79e946a243a040a2ef intégré sans collision de fichiers, CI combinée requise par protection. Pas de changement firmware MAPFLASH post-test. Suite proposée: audit de la durée de vie de la preuve boot et de la fermeture File SD, première lecture BSP après menu cleanup et répétition FNV; pas de suppression de vérification sur simple égalité de hash, aucun changement des overrides SD.

---




---

<a id="record-123482a9f823f69b"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:362`, `ESP32/DOCUMENTATION.md:358`

## MAPFLASH-V2 P1 — cache PAK intégral, PASS CYD (28 novembre 2026)

PR [#477](https://github.com/Kharn27/DoomRPG-RE/pull/477), issue #476, [milestone](MILESTONE_MAPFLASH_V2_P1_PENDING_CYD.md). Candidat matériel `447f7076d538d025feabaeeb760e814dcf3240f4` (SHA contextuel). DMF2 v2 : index + payload complet, 13 BSP, aucun changement partitions, offset direct, invalidation header avant erase puis marker de commit dernier. 2 465 792 / 2 752 512 B alignés, marge 280 Kio, L1 15 Kio inchangé. 1 BUILD + 6 HIT (2 après reboot), FNV index 3a51cc4d/payload 4eb90778 stables, chaque HIT 2 457 374 B vérifiés, zéro erase/write; 96 RA2B frames flash sdRangeUs=0, six sessions NULL invariants, musique/SFX et LOAD V11. Junction→Sector1 1859ms contre V1 14307ms (captures non appariées). Pas de nouveau SAVE confirmé ni coupure en cours de build; CRC source individuel non-BSP et HELP hint restent limites. Après test correction test hôte extraction P2Z uniquement et docs, aucun changement code firmware. Fusion autorisée par utilisateur; CI finale requise.

---




---

<a id="record-e792dfff9e60d725"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:406`

## WALL-SD-P1 — Ciel SD cohérent, planète PAK, PASS CYD (22 novembre 2026)

[PR #434](https://github.com/Kharn27/DoomRPG-RE/pull/434) / [rapport matériel](MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md). Le ciel `c.bmp` BMP4 est lu depuis SD au premier écran de LOADING et à toutes ses étapes, y compris avec la police `a.bmp` thématisée. Le `e.bmp` du jeu reste le BMP4 du PAK, **sans modifier le `e.bmp` SD corrigé** (`0768ffd1d1bb45a3206c347c8022f36689591f3c`). Le log CYD `platformio-device-monitor-261122-185034.log` (SHA256 `b758888db044859d4e03d47fee55d392927dc710c450f89519a3c188a39e5df9`) valide les 8 frames source SD et le chargement Entrance. M_IN_CIT et M_STALKS `PLAY`/`PRESTART`, 0 underrun ; `HEADROOM_OK`, `shapeData/mediaTexels=NULL`. Note séparée : musique du menu en navigation Aide `underruns=13633`, à suivre indépendamment. Code HEAD validé `fef1c4c525c67d9709f41f676bd9950b0fd38457`, double CI vert ; commits post-test docs-only.

---




---

<a id="record-40468fd526ec09b8"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:540`, `ESP32/DOCUMENTATION.md:519`

## ARCH-RC18 — PAK/flash et callback tactile sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #395](https://github.com/Kharn27/DoomRPG-RE/pull/395), [rapport CYD](MILESTONE_PR395_ARCH_RC18_TRANSITION_HANDOFFS_CYD_PASS.md). Base initiale `95ba27cfd486639f8a03e324aedd380956b21388`, HEAD code `69158c99ce63c24f95de940641bc88b4f81e52ca` ; retrait de `--wrap=EspAssetPack_residentBegin` et `--wrap=PlatformInput_setTapCallback` : **12→10 production, 15→13 bringup**. Façades propriétaires explicites → feuilles `Base`, oracle host vrais corps C++, branche refus/rollback PAK et gate WAIT_STATS ; double CI code [push 44533381922](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533381922) / [PR 44533391533](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533391533), **SUCCESS 218/218 chacune**.

**CYD réel :** `platformio-device-monitor-261119-145206.log` (**2957 lignes, 389231 B, SHA256 `a0a54972b34acf643123a21f37a861995c5fd0d83ff004cbc684d72b72d84ab2`**). Options/Back double tap → NEW GAME/INTRO/Entrance, flash `MAPFLASH ARM` validé → HUB EXIT / `RESIDENTRESET empty=1` / `SYSEXIT MENU-READY` → LOAD V11 slot04 5604B → reprise gameplay, deuxième `MAPFLASH ARM`. **83 VIEWANIM END, 12 DOORANIM COMPLETE (6 HOLD/RELEASE), 7 DIALOG CLOSE, 20 pickups, 60 MONSTERACTIVESEQ COMPLETE, 50 SFXGEN START/END**, 2× `HEADROOM_OK`, 4 audits AudioIntent sans overflow/gap/drop, 0 underrun/recovery non nul, aucun panic/WDT ; `shapeData/mediaTexels=NULL`. **PASS strictement borné :** aucun `WAIT_STATS`/CHANGEMAP ni refus PAK injecté sur hardware ; Serial sans SHA firmware/env. Après test **docs-only**, revérifier CI documentaire et absence de conflit avec main audio parallèle avant fusion.

---




---

<a id="record-59ea1c05ae04093e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:691`

## ARCH-RC4 — observation des lectures PAK sans GNU ld --wrap : PASS CYD inverted (17 novembre 2026)

[PR #363](https://github.com/Kharn27/DoomRPG-RE/pull/363), [rapport matériel](MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md), base exacte `main=1e9c1268c30c1051836be6fb066e6d927064415e`. Une seule interposition active retirée : `--wrap=EspAssetPack_readRange` -> paire de hooks C explicites `EspAssetPackIoProbe_beforeReadRange/afterReadRange` autour du cœur PAK inchangé (SD/source-probe/raw-flash/cache/échecs/zéro octet) ; TRACE conserve baseline, chronométrage et flush à 64, INFO ne chronomètre pas. **Code flashé `912678056082d72bbd3291230b1f6427ad4a0221`**, oracle C++ vrai corps : INFO/TRACE, 17 chemins, 64-call threshold + 11 négatifs ; double CI code [push 43984410493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984410493) / [PR 43984421724](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984421724) SUCCESS ; vrais ELF déclaré/lié/témoin **42/42/42** normal/inverted/trace, **45/45/45** bringup. Vrai CYD inverted : log `platformio-device-monitor-261117-014629.log` (2043 lignes, SHA256 `caf4e52784f66d02744422531d851156c5d044aeb5c7c8dcd6b79159ff0b687e`) : fresh Entrance + LOAD V11 slot04 (5604 B) Entrance, deux `MAPFLASH REUSE HIT`, 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RESIDENTRESET heap8=88228->106236 released=18008 ... empty=1`, deux `SYSEXIT MENU-READY resident=empty`. Audio non modifié : 0 underrun/recovery/gap>90µs sur les deux sessions ; `heap8After=127076` les deux fois, `[ALIVE]` min gameplay 59600/60260 B, pas de panic/WDT. **PASS limité aux chemins INFO exercés** : pas de TRACE ni de lecture refusée sur matériel, changement de niveau, re-stage flash ou golden R-B. Après test **docs-only**, double CI HEAD documentaire avant merge, repartir de vrai `main` après fusion.

---




---

<a id="record-cdbfe8bd26a4f151"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:719`

## ARCH-RC3 — seconde interposition PAK active retirée : PASS CYD inverted (17 novembre 2026)

[PR #361](https://github.com/Kharn27/DoomRPG-RE/pull/361), [milestone](MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md), base GitHub réelle `main=661eae9721568cea1e322e8a16d102fc173a656b`. Migration bornée `--wrap=EspAssetPack_residentEnd` → `EspAssetPackIoProbe_beforeResidentEnd()` explicite dans le propriétaire PAK, avant le test `openReady` (flush TRACE `resident-end`, puis invalidation baseline, **même fermeture refusée**). Contrat PAK/cache/flash inchangé ; aucun changement audio, gameplay, LCD, framebuffer, renderer. Code réellement testé `04b9ff315f5714c7180301d734181acbbaf9e978` : oracle hôte vrai C++ **8 parités + 12 négatifs**, double CI [PR 43967112121](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967112121) / [push 43967102641](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967102641) **SUCCESS**, vrais ELF déclaré/lié/témoin `esp32-cyd 43/43/43`, `esp-cyd-inverted 43/43/43`, `esp32-cyd-bringup 46/46/46`, `esp32-cyd-trace 43/43/43`. Vrai CYD **inverted** (`platformio-device-monitor-261116-235307.log`, SHA256 `7d148e00a91acb7a4850e7ffbf2a9925c122b2098597163fcdfa6e46ed219343`, 2249 lignes) : fresh Entrance + LOAD slot04 V11 (5604 B) Entrance, 2× `MAPFLASH REUSE HIT`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RESIDENTRESET ... released=18008 ... empty=1`, 2× `SYSEXIT MENU-READY resident=empty` ; `shapeData=mediaTexels=NULL`, audio 0 underrun/0 recovery sur chaque session, `gapsOver90us=1/2`, `heap8After=126876` deux fois, heap8 min ALIVE gameplay `56520 B`, aucune panne fatale. Cas TRACE et refus `openReady` couverts hôte, pas sur le matériel ; une seule carte flash réemployée, aucune preuve R-B full-frame. **PASS RC3 ; post-test docs-only, double CI documentaire à valider avant merge**.

---




---

<a id="record-e6a46ae38c06b929"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:812`

## Architecture #340 — R-A2b : candidat golden frames + mesures PAK, **CYD en attente** (15 novembre 2026)

Même branche [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [protocole R-A2b](MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md). **Code testé `f1e7e32ed0a8d7c1db5c28130281a041e63bfed6`** : instrumentation temporaire et bornée **48 frames cardinales réussies maximum**, FNV 160×120/viewport/monde/HUD + pose, compteurs physiques PAK et chronos SD seek+read versus `esp_partition_read` brut. Aucun second framebuffer, aucune texture map-wide, aucune lecture ajoutée, aucun changement gameplay ou --wrap. Parseur hôte strict `ESP32/test/ra2b_frame_capture_host.py`, capture seulement après READY 3 poses distinctes minimum, JSON empreintes sans assets. [CI PR 43734342617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734342617) et [push 43734337269](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734337269) **SUCCESS 168/168** chacune. Normal RAM statique 80736 B, flash 861089 B (diagnostic +912 B). **Aucun test nouveau sur CYD ; aucune image golden issue du nouveau firmware ; pas de parité desktop full-frame.** Le log normal utilisateur doit valider les mesures/poses, puis permettre un corpus golden avant R-B. Les fichiers originaux privés ne sont pas publiés. CI post-documentation à vérifier ; pas de fusion.

---




---

<a id="record-18bf843e8018f2d2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:818`

## Architecture #340 — R-A2a, PAK + ZIP originaux vérifiés : empreintes et preuves de frontières (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [rapport origine + goldens](ARCH_RA2A_ORIGINAL_ASSETS_VALIDATION.md), [empreintes reproductibles](test/ra2_original_asset_fingerprints.json). Les fichiers privés fournis par l'utilisateur, PAK v2 **2 457 398 B** SHA256 `cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464` et ZIP **1 940 320 B** SHA256 `9e783fd6fae7185c2fd62f5578f3a8e58e7ca775e99780cd738a1030eac7baed`, contiennent **241 ressources toutes identiques octet pour octet**. Entrance réel : **33 textures logiques / 132 phases / 38 blocs compacts distincts**, atlas hôte 77824 B, FNV `76568395`, **7 divergences voisin brut PAK vs prochain bloc compact sur 37 frontières**. Preuve CYD logical15/actual40→actual68 : **PAK brut `b5` vs vrai compact `11`**, pixels différents ; logical49/actual112→actual116 : `a7` dans les deux. Golden 4096 pixels RGB565 de chaque source : `2d6445f1` / `a57dc6c1`. Aucune donnée de texture originale ajoutée au repo, seulement hashes. Le runner PAK-v2 hôte accepte désormais `--pak ... --zip ... --expect-original` ; **ce binaire C n'a pas été lancé localement sur les uploads**, alors que la validation PAK/ZIP/palettes/offsets et les golden Python originaux l'a été. [CI code PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708950493) + [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708945976) **167/167 SUCCESS** sur fixtures synthétiques ; CI post-doc à vérifier. Aucun firmware changé, ni RAM/ZIP runtime/--wrap ; pas de PASS full-frame ni mesure SD. Ne pas merger sans demande.

---




---

<a id="record-d001f70704ae92e9"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:824`

## Architecture #340 — R-A2a, PAK-v2 / atlas mural compact : CI PASS hôte, données originales en attente (15 novembre 2026)

Suite de [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), même branche `agent/esp32-arch-ra-real-span-oracle`, base main inchangée `839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`. [Audit R-A2a](ARCH_RA2A_PACK_WALL_ATLAS_AUDIT.md). Le vrai `src/Render.c::Render_loadTexels` trie les textures de la carte par source et les **compacte** : le voisin de l'atlas desktop est le prochain bloc **sélectionné**, pas forcément le prochain octet brut dans `wtexels.bin`. L'oracle host R-A2a reconstruit le catalogue depuis `intro.bsp` (lines/companions, sprites-texture, floor/ceiling, planes), les quatre phases depuis `mappings.bin` et les couleurs BGR565→RGB565 depuis `palettes.bin`. Il compare les véritables `Render_SpanMode0` et `sampleWallSpan` sur 8192 pixels + quatre nibbles frontière. Les tests synthétiques PAK-v2 vérifient CRC/bornes, divergence avec raw PAK admise, désaccord avec atlas compact rejeté. Source/code test `358aeb05adf3e078859e039cf7e3606dfd39034b`, CI [PR #43701781214](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701781214) + [push #43701777718](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701777718) **SUCCESS 167/167** chacun ; la CI du HEAD documentaire final reste à valider. Aucun fichier firmware/PAK/wrap/owner RAM modifié, **aucun test du véritable PAK original** faute d'asset fourni et donc aucun PASS parité réelle/full-frame ni mesure SD. Mode local opt-in `python ESP32/test/native_wall_pak_provenance_host.py --pak /chemin/DoomRPG-ESP32.pak`. R-B reste bloqué sur la vraie preuve d'assets et les frames golden ; aucune fusion autorisée.

---




---

<a id="record-e269e2f5d162eb31"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1054`

## PR #313 — SDL-F11 : menu et mappings.bin sans alias mémoire SDL, PASS CYD (11 novembre 2026)

[PR #313](https://github.com/Kharn27/DoomRPG-RE/pull/313), [audit SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat code flashé **`2ee383d106e28f454934457a275d82e598d3d404`**, basé sur `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après SDL-F10 ; le Serial ne contient pas de SHA binaire. **Menu storage** : 1 `SDL_calloc`, 1 `SDL_memset`, 1 `SDL_free` → libc ; **mappings startup** : 4 `SDL_malloc` / 4 `SDL_free` → libc, imports SDL retirés ; fonctions, tailles, ordre des quatre allocations, PAK `mappings.bin`, scratch framebuffer, guards/rollback et root token Root-J4 inchangés. F11 restitue entièrement les deux sources initiales aux FNV `6c8e1881`/`4c38ad34`, préserve parseur FNV `4ab5b50f` et Root-J4 strict Git parity 4096 essais. CI candidate [push #43069096976](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069096976) et [PR #43069193193](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069193193) **SUCCESS**, normal **859313B flash / 80736B RAM statique**, bringup/trace OK (identique F10).

**PASS physique** `device-monitor-261111-184458.log` (**1586 lignes / 181207 octets**, 1 ALIVE ancien avant unique POWERON_RESET) : ESP32-D0WD-V3 PSRAM 0, SD 240MiB / PAK 241, `MENUSTORAGE INIT 496B`, `STARTUP READY`, `RENDERSTART READY` FB 38400B, `CONFIGMAP READY` mappings.bin 8392B / payload **8376B**, 592/1300 offsets et 152/252 IDs. Options→luminosité **100→75** persistée, HELP jusqu'à 105→BACK, intro→`INTRODISP READY` +34080B→Entrance/gameplay, **5 dialogues OPEN/CLOSE** (un standalone), **4 portes COMPLETE**, **16 miniatures START / 15 END** (dernière encore active lors du HUB→EXIT, teardown sans incident), riposte **1 Malwrath COMMIT et projectile CLEAR**, HUB→EXIT→LOAD **V11 slot04 5604B**→gameplay→EXIT. **2× HEADROOM_OK** marges heap8 **28268/27456B** et DMA **69228/68416B**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY 1945fafa**, **13× shapeData=mediaTexels=NULL**, zéro ERROR/Guru/WDT/abort ; huit `BOUNDARY-INLINE` diagnostics non fatals. **Gel code flashé ; post-test docs-only.** [Milestone détaillé](MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md).

**Concurrence Root-J5 #312** : vrai `main=d819cf41884a8635253c24aa817ae2cf53b5854b`, F11 réintégré au commit `1ececac966314c8185ac66b17faf76847bb2f373`, sources C et oracles F11 octet-identiques, Root-J4 test combiné aux modifications de Root-J5 et workflow inclusif. CI combinée requise, **le log ne prouve pas le firmware conjoint Root-J5+F11 physiquement**. Suite : lire vrai main et auditer les derniers TU SDL encore actifs, aborder par petits owners testables, sans changement de gameplay ni retour ZIP runtime.

---




---

<a id="record-1c19a67fdb053473"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1084`

## PR #310 — Root-J4 : mappings natifs sans singleton processus, PASS CYD (11 novembre 2026)

[PR #310](https://github.com/Kharn27/DoomRPG-RE/pull/310), [audit #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat CYD `3b7f209a341d5d70a145e617d78a561cd0377ade` sur `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` après Root-J3, SHA firmware absent du Serial. `EspLegacyConfigMappingsStartup_start(root,renderStartupReady)` reçoit le token processus explicite depuis `main.cpp`, retire `extern doomRpg` du TU mappings et conserve **intacts** `EspLegacyMappings_load`, le lecteur PAK, framebuffer scratch, 4 allocations persistantes, gardes fail-closed et cache single-attempt. Garde C réel 4096 cycles / deux roots + refus, strict parity des blobs Git production et tests J2/J3 ; ancien test mappings 4096 cycles corrigé pour nouvelle ABI, FNV du parseur conservé. CI [PR #43058391427](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058391427) / [push #43058381041](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058381041) **SUCCESS** (3 profils + audits ELF). Normal 859477 B flash / 80768 B RAM statique, inchangé.

**PASS matériel** `device-monitor-261111-175021.log` **1626 lignes / 188731 octets** : ESP32-D0WD-V3, PSRAM=0, SD 240MiB, PAK 241, `PRERENDER READY`, `RENDERSTART READY`, `CONFIGMAP READY` `mappings.bin=8392B`, 592 texel offsets, 1300 bit-shape offsets, 152 textures, 252 sprites, payload=8376 B heap8 126060B, MENU / HELP / OPTIONS / VIDEO / BACK, intro→Entrance et gameplay, dialogues, 4 portes animées, pickups, HUB→EXIT→LOAD V11 slot04 5604B→gameplay/Malwrath→EXIT. **2× HEADROOM_OK** heap8 margin=28436/27624 B DMA=69396/68584 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa** (theme 0), **13 frontières shapeData=mediaTexels=NULL**, 0 panic/WDT/abort. Six diagnostics BOUNDARY-INLINE non fatals. **Gel du candidat code après ce PASS : docs-only.** [Milestone détaillé](MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md).

---




---

<a id="record-41929a6107a5423c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1286`

## PR #280 — miniature de ramassage PAK 24×24 : PASS visuel utilisateur (9 novembre 2026)

**PR [#280](https://github.com/Kharn27/DoomRPG-RE/pull/280)**, branche `agent/esp32-pickup-mini-icon-nonblocking`, dernier **commit de code testé selon le retour utilisateur** `813abea2d31d3ca6e364e10bca8acbd7141e5edc`. CI de ce SHA : [push #42711128560](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711128560) et [PR #42711137829](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711137829) **SUCCESS** (hôte et firmwares CYD). Après essais réels, retour final utilisateur **« C'est parfait, tu peux fusionner ;) »** : **PASS visuel/fonctionnel déclaré par l'utilisateur**. Aucun log Serial de ce dernier essai n'a été fourni : pas de mesures de RAM, de timings ou de fingerprints matériels attribuées à cette révision.

Remplacement du contour blanc de pickup par une miniature du **vrai sprite PAK**, **24×24 RGB565**, pixels logiques `x=13..36,y=72..95` au-dessus du HUD `y>=100`, agrandissement/réduction nearest-neighbor selon l'asset source, proportions conservées et luminosité RGB565 relevée (~50 % par canal, saturation). Trois allumages de **105 ms sur 500 ms**, sans attente d'entrée ; file bornée à **16** sprites en attente, sans mutation de gameplay. Sauvegarde/restauration locale exacte du fond, invalidation sur nouvelle frame et séparation des effets de dégâts. Les caisses détruites utilisent le **`effectiveDefTile`** du butin transformé plutôt que le sprite BSP immuable de la caisse ; autres items et drops dynamiques gardent leur chemin d'origine, CROSS pris en charge. Le texte « Got … » indisponible ne bloque plus un second ramassage. Les tableaux natifs `colors` + `background` font chacun **1152 octets**, masque alpha **72 octets** ; pas de framebuffer supplémentaire, ni PSRAM, ni retour au ZIP runtime. Les tests hôte contrôlent taille/rééchantillonnage, teinte, FIFO, PAK occupé, restitution exacte de l'underlay, bornes HUD et sélection crate-loot. **Gel du code après ce PASS ; clôture docs-only avant fusion.**

---




---

<a id="record-e3b9853cde730c92"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:1651`

## PR #239 — Jalon B PASS classic CYD (31 octobre 2026), compteurs de mappings natifs

**PASS matériel après reflash du firmware normal `esp32-cyd`**, code B **`f901938c70338bd782364b78e2e8a7845adbc022`**, branche `agent/esp32-render-retire-legacy-bsp-buffer`, base `main=f605f855f4d9f9e3b1b6edf47072bb8a3cea6196`. L'utilisateur a confirmé HEAD local exact, branche non détachée et `_Static_assert(sizeof(Render_t)==1348U)`. **Le premier log du 31/10 (`device-monitor-261031-000547.log`) était encore A à 1356 B et ne prouve pas B ; le nouveau log complet `device-monitor-261031-004416.log` (1727 lignes) établit B à 1348 B.** Pas de SHA de firmware embarqué ; attribution par campagne locale et signature de structure au boot.

**Frontière permanente :** `Render_t::textureCnt` et `spriteCnt` restent desktop-only (le desktop `src/Render.c` continue de les utiliser), et le chargeur ESP32 des mappings natifs stocke désormais les comptes dans `MappingPlan_t installedPlan` **déjà existant**, pas dans Render. La première CI avait légitimement identifié l'accès encore actif dans le loader ; il a été corrigé, pas masqué. Tests hôtes/normal/bringup/trace : CI B [push #41141371978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141371978) et [PR #41141377102](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141377102) **SUCCESS**. Boot CYD B : `Engine structs: Render=1348 Game=0 Canvas=44 Total=2152`, `RENDERCORE bytes=1348`, `CORE Render used=1364`, `CORE READY used=2316` (−8B vs A) ; `[MAPPINGS] Header texelOffsets=592 bitShapeOffsets=1300 textures=152 sprites=252`, `INSTALLED payload=8376`, `CONFIGMAP READY`.

**Deux sessions validées dans le même log** : LOAD slot04 V11/5604 B, `/intro.bsp` CRC `623f34e4`/arène `c3882516`, restauration monstres/topologie/positions/activation exactes, porte113 et Malwrath322 HP 11→7→3→0, trois ripostes x3 projectile204 avec `CLEAR` avant dégât, drop/pickup, Flak Jacket/secret+5XP/EXIT ; START avec intro, `FIRST_FRAME 71ca7465`, caisse127→Shell Clip, portes et pickups, dialogues 88/89/79 et longue chaîne event60 avec `DIALOGCHAIN RESUME` show/hide/unlock, puis EXIT. **Deux `RESIDENTRESET heap8=139980→157988 released=18008 empty=1` et deux `SYSEXIT MENU-READY frame=0f2c9fc3`**, pas d'écriture save ; `shapeData=mediaTexels=NULL`, deux `RAMBUDGET HEADROOM_OK`, pas de panic/WDT/assertion.

**Mémoire #239A→B :** `Render_t 1356→1348` (−8 B), `CORE used 2324→2316` (−8 B), heap8 MENU `153136→153144`, LOAD prime `112044→112052`, START prime `112856→112864`, START journal `110900→110908`, EXIT `157980→157988` (**+8 B libres** aux frontières mesurées). Largest8 gameplay/menu inchangé `86004/110580`. Six traces `NATIVEFRAME BOUNDARY-INLINE` et positions x des projectiles `+0x40000000` préexistantes à suivre séparément, sans attribution au layout ; timings non causalement comparables. Pas de SAVE neuf, endurance, toutes cartes, pixel parity exhaustive ou test audio. **Code B gelé ; clôture post-test uniquement docs**, voir `ESP32/MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md` et jalon A `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---






---

<a id="record-2f34f486ea0f9a86"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2047`

## PR #225 — Direct PAK mappings : PASS matériel CYD (22 octobre 2026)

**SHA de code exactement flashé et validé sur le classic CYD, environnement normal `esp32-cyd` : `d284329b937204452ceb9d5f2d7b26a37fc99f72`**, branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225) ; base `main` vérifiée `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39682532690 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682532690), [CI PR #39682540173 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682540173). Builds : **`esp32-cyd` 49 536 B RAM statique / 825 497 B flash**, `esp32-cyd-bringup` **49 688 / 846 301 B**, `esp32-cyd-trace` **49 584 / 842 265 B**. Les chiffres build ne sont pas les mesures du heap en exécution.

**Frontière technique retirée** : `Render_loadMappings(Render_t*)` était seulement un adaptateur booléen vers le chargeur déjà natif `EspLegacyMappings_load(struct Render_s*)`. CONFIGMAP appelle désormais directement `EspLegacyMappings_load(render) ? true : false`. ABI `Render_loadMappings` déclarée uniquement côté desktop (`#ifndef DOOMRPG_ESP32`), sans provider ni appel native. **Le corps du parseur natif n'a pas changé**, FNV source **`da45ea1f`**, quatre tableaux persistants, vérification de l'en-tête, lecture PAK bornée dans le framebuffer partagé comme scratch, échec fail-closed et contrat de démarrage inchangés. Nouveau test `ESP32/test/native_render_mappings_retirement_host.py` : **4096 cycles** du véritable corps C du CONFIGMAP startup avec succès/idempotence et branches invalides, plus absence de l'ABI dans les sources ESP32. Tests existants keybind et mocks build adaptés aux nouveaux symboles sans modifier le gameplay. Deux runs CI intermédiaires rouges étaient causés par assertions historiques et faux `project_src_dir` du host ; la **CI finale pour ce SHA est verte**.

**Preuves série reçues sur ce SHA, firmware normal** :
- **BOOT** : RGB565 logique `160x120`, framebuffer partagé **38 400 B**, `PSRAM=0` sur classic CYD ; carte SD montée **240 MiB**, PAK natif **241 entrées**, palette `3280` entrées / **6560 B**, `RENDERSTART used=6576 heap8=163300`. CORE `Game=0`, `DOOMCANVASBRIDGE exports=0`.
- **Mappings directs** : `[MAPPINGS] -> EspLegacyMappings_load() heap8=163300 largest8=110580` ; `mappings.bin bytes=8392 backing=pak`, en-tête **592 / 1300 / 152 / 252**, `Plan payload=8376B largestAlloc=5200B` ; `[MAPPINGS] INSTALLED payload=8376 heap8=154860 largest8=110580 scratch=framebuffer noInflatedHeap=yes` ; `EspLegacyMappings_load result=1 used=8440` puis `CONFIGMAP READY mappingPayload=8376`. Ainsi ni payload ni allocations des mappings n'ont changé.
- **MENU/START/INTRO** : MENU_MAIN `frame=0f2c9fc3`, initial `ALIVE heap8=154860 largest8=110580` stable à 5 et 10 s ; `MAINSTART framebufferFNV=fec57f30`, `shapeData/mediaTexels=NULL`; nettoyage mappings `154860->163300 gained=8440`; `PLAYERSTATE FNV=e745fce9`; première intro `ade0195d`, progression tactile `REVEAL→MORE→CONTINUE→SKIP-ANIM→REVEAL→FINAL-CONTINUE`, `INTRODISP recovered=34056` et FNV de framebuffer inchangé pendant le dispose.
- **Entrance** : `/intro.bsp` **21823 B**, CRC `623f34e4`, `MAPRT arenaBytes=14095 arenaFNV=c3882516` ; `FIRST_FRAME=71ca7465` ; `FRESH-VISIBLE/READY` avec `shapeData=0 mediaTexels=0`, `RAMBUDGET advisory=HEADROOM_OK`. Navigation `904→872→840`, rotation `64→128`, avance `840→839→838`, ramassage des deux Armor Shards (`armor 0→4→8`), porte **ligne 275** `DOOR_OK` et `DOORANIM frames=4`, puis franchissement `838→837→836`. `ALIVE` en jeu `heap8=113768 largest8=86004` aux échantillons transmis.
- **HUB/EXIT** : navigation Inventory puis System, entrée AUTOMAP en HUB `IGNORED` sans mutation/turn, EXIT à double confirmation sans écriture (`saveWrite=no`) ; `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, `MAINMENU cleanup gained=0`, retour MENU_MAIN `finalFNV=0f2c9fc3`, `ALIVE heap8=159704 largest8=110580`.

**Limites du PASS** : chemin ciblé **BOOT→START→INTRO→FRESH GAMEPLAY→PICKUPS/DOOR→EXIT**. Pas de LOAD/SAVE nouveau, combat, fatal `DoomRPG_FreeAppData`, ni preuve exhaustive d'absence de fuite sur sessions multiples. Les fingerprints des cadres de warm cache et l'état de RNG varient normalement avec contexte/graine ; ne pas leur attribuer des invariants non définis. `NATIVEFRAME BOUNDARY-INLINE` est un fallback déjà connu. **Code `d284329b` gelé après test ; clôture exclusivement docs-only, PR merge-ready après CI de documentation ; aucun merge automatique.**

---




---

<a id="record-ddfafbda24dad22e"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3331`

## Consolidation DoomRPG : propriétaire natif images / PAK — CI et CYD PASS ciblé (15 octobre 2026)

Suite **sur la même branche** `agent/esp32-extract-doomrpg-pure-primitives`,
depuis le `main bb5b599fbc56c39bd5ddf4a48bc4bd2cfb7cad0c` ;
lot 1 déjà accepté (six primitives mathématiques/binaires), lot 2
code **`2d09b91b8eedfd9083da08eede01d5399cdf88d3`**, correction de la
fixture hôte **`e648f2fc89c9047f3d73d47122c7bd963a63db2e`**.
Les trois fonctions **réellement liées**
`DoomRPG_createImage`, `DoomRPG_freeImage` et
`DoomRPG_fileOpenRead` résident maintenant dans
`src/esp_doomrpg_image_resources.c` ; le générateur élimine
**leurs trois définitions** du `DoomRPG.c` hérité. Il impose des CRC
des corps après adaptation ZIP→PAK / BMP→indexed et l'égalité textuelle
exacte des méthodes de l'owner permanent. `src/DoomRPG.c` desktop reste
une spécification intacte ; **le runtime n'utilise pas le ZIP**.
Aucune modification intentionnelle de comportement ou de lifetime :
palette quantifiée RGB565, transparence, ownership texture/surface,
`imageMemory`, allocations bornées par asset, lecture alloc PAK et
retour de buffer restent les mêmes. Berserk, dessin/clip SDL, RNG,
horloges, structs et restauration du monde non concernés.

La suite CI du **HEAD `e648f2fc`** est **SUCCESS** :
[push 38648524728](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38648524728),
[PR 38648529981](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38648529981).
Le premier run de la nouvelle fixture échouait **au lien hôte** faute
de stub `SDL_GetError` ; correction dans la fixture seule, aucune
correction firmware nécessaire. Le test hôte valide l'owner réel avec
I/O PAK, BMP et SDL **mockés** (palette, masque, conversion, dimensions,
`imageMemory`, libération et path slash). Les tests existants,
les trois builds et les gardes ELF/compiledb PASS. Mesures CI
**RAM statique / Flash** : normal **50 976 / 809 565 B**, trace
**51 024 / 826 041 B**, bringup **51 128 / 830 089 B**.
Par rapport au lot 1 : RAM statique inchangée, Flash normale -4 B ;
ne pas extrapoler à un gain FPS, une parité ELF globale ou un gain heap.
Le message `Wrote 809936 bytes` d'esptool mesure l'image écrite,
**pas** la colonne Flash utilisée de PlatformIO.

**Test matériel de l'utilisateur — PASS ciblé sur la nouvelle tête de
branche (sans SHA binaire imprimé par le firmware).**
Boot : CYD ESP32-D0WD-V3, **PSRAM 0**, framebuffer logique
160×120 RGB565/38 400 B, ILI9341 ×2, SD montée, **PAK 241 entrées** ;
`[BMP] decode 144x72 4-bpp ... out=5184` puis
`[SDL] Adopt packed indexed texture`, et image `j.bmp`
`108x74 4-bpp out=3996` avec
`[MENUSTORAGE] STARTUP READY`.
`[MAINOPAQUE] READY`, `logoFNV=0ac1f9c6` (conforme à la capture
précédente). Tactile MAIN→LOAD, slot 07 confirmé :
`[NATIVESAVE] LOAD ... version=11 bytes=5604 map=1`,
`/intro.bsp` CRC `623f34e4`, états native scripts/lignes,
topologie, positions et activation annoncés restaurés ;
`[ENGINESESSION] RESUME-VISIBLE` puis READY,
`shapeData=0x0 mediaTexels=0x0`. Déplacement affiché
`tile=552->520` (commit unique), porte jammed `line=413`
ouverte ; monstre `sprite=106` activé depuis rendu BSP, frappé
au pistolet jusqu'à **HP 7→5→3→0**, death settle, drop, corpse,
contre-attaques **joueur 27→23→18→13**, avec direction
`FRONT` et `redBorder=visible`, fermeture des probes/RNG.
À session stable : `heap8=112328 largest8=86004`,
`HEADROOM_OK`. Aucune anomalie fatale signalée.

**Limites d'acceptation :** la capture ne prouve pas
`DoomRPG_freeImage` sur sortie/teardown, ni un SAVE écrit puis relu,
ni le comportement de tous les assets, ni un benchmark de fluidité.
La variation `[CORERNG] tableFNV` entre boots provient de seeds
différents ; ce lot n'a pas modifié la cadence RNG.
L'incident historique du monstre invisible ou dormant après LOAD
reste **ouvert**. Le présent commit de clôture est **docs-only** :
aucun binaire changé depuis le PASS matériel. Après cette preuve,
la PR #212 peut passer **ready for review** ; merge effectué par
l'utilisateur seulement. La suite exige de relire `main` après merge
avant toute nouvelle branche.






---

<a id="record-d9ec5d36bb349559"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3901`

## Consolidation — lot 2 graphique ZIP + fixtures hôte (2026-10-13)

Même branche `agent/esp32-consolidate-postload-junction`, parent `9cde9d5`,
base main inchangée `9d203e525a4b8736fadfd34aaf693423bff7f602`.
Retrait du renderer/diagnostic de menu ZIP : **16 sources / 13 headers**,
6 455 lignes, 31 exports déjà absents des deux ELF ; diagnostic fermé ramené
de 238 à 11 lignes, quatre directives de wrap sans endpoint chargé retirées.
Après les deux lots : **158 sources C/C++, 152 headers include**, 157 unités
du dossier compilées + 3 copies générées ; aucun original desktop compilé.
Détail, fermeture et suites : [`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md).

Builds locaux normal/bringup PASS, neuf sections allouées strictement identiques
à `9cde9d5` dans chaque profil, mêmes ensembles de symboles. RAM/flash : normal
47 680 / 802 633 B, bringup 47 832 / 820 313 B. `.bin` de même taille, seuls
SHA ELF/checksum/digest image diffèrent, digests vérifiés. Pas de gain RAM
revendiqué. Les deux gardes LRU et leurs 488 B BSS restent conservés.

Les deux bridges scène→dashboard du fichier painter sont **différés** : leur
retrait tentatif changeait l'inlining de deux fonctions actives et 24 B de
Flash. Comparateur strict en échec, tentative annulée ; painter final inchangé.
La suite ZIP n'était déjà pas accessible en bringup (stub RETIRED retourne 0,
`MENU BSP FAIL` conservé). Pas de suppression des vrais diagnostics actifs.

Les trois fixtures hôte SYS touch / level progress / death menu sont réalignées
sur les APIs slot/completion et intégrées à la CI. Les dix tests C, watcher,
comparateur Python et garde des exports passent localement. Slot picker,
restore SD et validateur completion demeurent mockés dans ces fixtures : pas
de PASS matériel/SD/parité globale inventé. Frontière de code du lot :
`8dfd82e00e20305132977b324f8314f83bc6939f`. [CI 38390131286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38390131286)
**SUCCESS** : tests hôte, deux builds et garde des exports retirés. Le comparatif
ELF avec le parent est local, distinct de cette CI. Clôture suivante docs-only.

Pas de reflash/PASS CYD exigé pour ce lot final : code/data/layout chargés
inchangés. RNG, rollback, save V11, rendu natif et backing PAK sont conservés.
Aucune nouvelle correction des anomalies de gameplay documentées ci-dessous.




---

<a id="record-4d9bf2eb91d742e2"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:402`

## WALL-SD-P1 — c.bmp SD au LOADING, e.bmp PAK, PASS CYD (22 novembre 2026)

[PR #434](https://github.com/Kharn27/DoomRPG-RE/pull/434) / [rapport](MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md). Le log matériel `platformio-device-monitor-261122-185034.log` (SHA256 `b758888db044859d4e03d47fee55d392927dc710c450f89519a3c188a39e5df9`) confirme `c.bmp` depuis la SD au premier cadre et sur toutes les frames de LOADING, `e.bmp` BMP4 du PAK à l'intro, police `a.bmp` thématisée, `M_IN_CIT` et `M_STALKS` 0 underrun et `RAMBUDGET HEADROOM_OK`. Le fichier `e.bmp` SD 8bpp à transparence réparée est conservé bit à bit ; il est seulement désactivé à l'exécution pour ce comparatif. Un incident audio indépendant survient dans l'aide du menu (`M_DM2TTL` 13633 underruns), à surveiller. PASS code HEAD `fef1c4c525c67d9709f41f676bd9950b0fd38457`, deux workflows SUCCESS ; modifications post-PASS docs-only.

---




---

<a id="record-73e7a76ace060c6e"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:668`

## ARCH-RC4 — fin du wrapper de lecture PAK, mesures TRACE en hooks natifs : PASS CYD (17 novembre 2026)

[PR #363](https://github.com/Kharn27/DoomRPG-RE/pull/363), [milestone complet](MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md). Base `main=1e9c1268c30c1051836be6fb066e6d927064415e`. Retrait exclusif de l'interposition `--wrap=EspAssetPack_readRange` : ancien corps de lecture conservé sans changement (hormis son nom privé `readRangeCore`), et paire d'observation C explicite autour de chaque appel public, y compris échecs/zéro octet. TRACE préserve la baseline et les compteurs/timings de toutes les requêtes, INFO sans chronométrage supplémentaire. Code CYD testé **`912678056082d72bbd3291230b1f6427ad4a0221`**, tests hôte réel C++ INFO/TRACE 17 chemins + seuil 64 + 11 négatifs, double CI [push 43984410493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984410493) / [PR 43984421724](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984421724) SUCCESS ; quatre vrais ELF **42/42/42** normal/inverted/trace, **45/45/45** bringup (déclaré/lié/témoin). Sur classic CYD **inverted**, `platformio-device-monitor-261117-014629.log`, SHA256 `caf4e52784f66d02744422531d851156c5d044aeb5c7c8dcd6b79159ff0b687e`, 2043 lignes : new game Entrance puis LOAD V11 slot04, 2× `REUSE HIT`, 2× `ENGINESESSION READY` avec `shapeData=mediaTexels=NULL`, 2× sortie propre menu et `RESIDENTRESET empty=1/released=18008`; `heap8After=127076` à chaque sortie, audio sans underrun/recovery ni gap>90µs. **PASS matériel INFO** pour ce scénario, pas de TRACE sur CYD, de nouvelle carte ni de validation des échecs PAK runtime ; aucun changement audio, LCD, gameplay ou sampler R-B. Après test : documentation seule et double CI du HEAD documentaire avant fusion.

---




---

<a id="record-931ce728fdb6aca0"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:696`

## ARCH-RC3 — fermeture PAK native observable sans interposition : PASS CYD (17 novembre 2026)

[PR #361](https://github.com/Kharn27/DoomRPG-RE/pull/361), [rapport matériel complet](MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md). Depuis `main=661eae9721568cea1e322e8a16d102fc173a656b`, suppression de `--wrap=EspAssetPack_residentEnd` et des alias linker ; `EspAssetPackIoProbe_beforeResidentEnd()` C natif est appelé **avant toute vérification `openReady` ou mutation du PAK**, conservant l'ordre TRACE de publication `reportIoSample("resident-end")` puis baseline invalidée, même en échec. La fonction réelle de fermeture (reset physique, libération bornée du cache, désactivation map-flash) reste inchangée. Aucun ajout de heap, ZIP runtime, audio, gameplay, texture ni SDL. Code flashé `04b9ff315f5714c7180301d734181acbbaf9e978` : double CI [PR 43967112121](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967112121) / [push 43967102641](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967102641) SUCCESS, 8 cas C++ réels + 12 négatifs, inventaire 43 wrappers métier normal/inverted/trace et 46 bringup (tous liés / appel direct). CYD physique `esp-cyd-inverted` test utilisateur du 16/11 23:53, log `platformio-device-monitor-261116-235307.log` SHA256 `7d148e00a91acb7a4850e7ffbf2a9925c122b2098597163fcdfa6e46ed219343` : fresh Entrance + LOAD slot04 V11 Entrance, 2× `RESIDENTRESET empty=1` (`released=18008 B`), deux retours menu, heap8 126876 B après chaque teardown audio, `shapeData=mediaTexels=NULL`, 0 underflow/recovery, gaps de seuil >90µs 1 et 2. Aucun passage nouvelle carte, TRACE matériel ou preuve des pixels desktop R-B. **Code figé après PASS**, CI finale documentation puis merger selon autorisation utilisateur.

---




---

<a id="record-84f7da770dff4f93"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:702`

## ARCH-RC2 — interposition de reset des stats PAK remplacée par hooks natifs : PASS matériel (16 novembre 2026)

La [PR #359](https://github.com/Kharn27/DoomRPG-RE/pull/359), documentée dans [ARCH-RC2](MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md), retire la première interposition `--wrap` **active**, `EspAssetPack_residentResetStats`, et remplace sa séquence TRACE avant/reset/après par une petite ABI C permanente détenue par `esp_asset_pack_io_probe.h`. **Aucune nouvelle allocation, PAK source, cache, rendu, son, framebuffer ou SDL**. Double CI code sur `4856581dae98037c5cbf61f9ad30603783196c32` [PR 43951075947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43951075947) / [push 43950975480](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43950975480) SUCCESS : 44/44 wrappers normal/inverted/trace et 47/47 bringup dans quatre ELF, 4 variantes oracle C++ et 6 cas négatifs. Retour CYD **inverted** du 16/11 (`platformio-device-monitor-261116-223920.log`, SHA256 `2d2bfe5d1e1e8b959acaa3a016bbdcde3dfed2124f07f9230c4f530e6666f0ad`) : 2 sessions Entrance (fresh + LOAD V11), 2× `RESIDENTRESET empty=1`, `shapeData=mediaTexels=NULL`, musique 0 underrun/0 recovery, heap8 min ALIVE 57180 B, retour 127080 B deux fois, sortie menu propre. La ligne `alternate-panel inversion=off` correspond à la polarité INV OFF du profil `esp-cyd-inverted`. **R-B reste bloqué jusqu'à la preuve pixel desktop full-frame** ; les tests n'incluent pas d'autre carte ni les hooks TRACE instrumentés sur matériel. Code figé après PASS ; documentation seule et CI HEAD documentaire à confirmer, PR non fusionnée sans accord.

---




---

<a id="record-85f22f8db08dd7f5"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:793`

## R-A2a — PAK et ZIP originaux : catalogue mural compact reconstitué et goldens (15 novembre 2026)

[Rapport de validation des originaux](ARCH_RA2A_ORIGINAL_ASSETS_VALIDATION.md), [référence de hashes sans contenu propriétaire](test/ra2_original_asset_fingerprints.json), [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Les uploads ont été inspectés localement : **241/241 fichiers ZIP↔PAK identiques**, BSP Entrance valide, **33 IDs logiques/132 phases/38 blocs uniques**. Atlas legacy *hôte* compact (77824 B) FNV `76568395`; 7 des 37 frontières ne peuvent pas être remplacées par l'octet physiquement suivant du PAK. Frontières CYD vérifiées sur vrais assets : actual40 source20480 → actual68/source32768 : **brut `b5` vs compact `11`**, pixel color différent ; actual112/source65536 → actual116/source69632 : `a7`. Golden FNV pixel RGB565 sur deux murs : `2d6445f1` et `a57dc6c1`. Code runner hôte `--pak ... --zip ... --expect-original` avec SHA256 et comparaisons complètes, sans inscrire les fichiers en GitHub. CI du code [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708950493) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708945976) **SUCCESS 167/167**, fixtures CI **synthétiques**. Le test C sur les deux uploads réels reste à exécuter en hôte ; pas de golden full-frame, pas de mesure SD ou de nouveau PASS CYD. Aucun changement du firmware/PAK runtime/cache/--wrap.

---




---

<a id="record-c181430ba139b8d2"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:799`

## Architecture R-A2a — format PAK-v2 et atlas mural compact, oracle hôte validé (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341) et [audit technique](ARCH_RA2A_PACK_WALL_ATLAS_AUDIT.md). `src/Render.c::Render_loadTexels` trie puis compacte les textures utilisées de la carte. Le test indépendant utilise `intro.bsp`, `mappings.bin`, `wtexels.bin`, `palettes.bin` et les fonctions réelles `Render_SpanMode0` / `sampleWallSpan`. Double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701781214) + [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701777718) **SUCCESS 167/167** au HEAD code `358aeb05adf3e078859e039cf7e3606dfd39034b`. Mini-PAK CI synthétique, **pas le PAK original** : mode `--pak <fichier>` disponible pour comparer les vraies ressources sur hôte. R-A1 PASS CYD inchangé ; R-A2a reste à valider avec le vrai PAK avant R-B et une éventuelle parité full frame. Aucun changement firmware, SRAM, runtime ZIP, renderer ou liens `--wrap`.

---




---

<a id="record-9915b826412fc6cf"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:979`

## SDL-F11 — mémoire menu/mappings native sans alias SDL : PASS CYD (11 novembre 2026)

[PR #313](https://github.com/Kharn27/DoomRPG-RE/pull/313), [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `2ee383d106e28f454934457a275d82e598d3d404` basé sur `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après F10. Les trois appels SDL mémoire du `esp_native_menu_storage.c` deviennent `calloc/memset/free`, les huit `SDL_malloc/free` de `esp_legacy_config_mappings_startup.c` deviennent `malloc/free` ; deux imports SDL retirés de mappings. Les macros SDL.h avaient exactement la même implémentation libc. **Aucune modification d'ordre/taille des allocations, initialisation logo, logique PAK, scratch framebuffer, parsing, libération, rollback ni token root Root-J4**. Oracle F11 source intégrale inverse **6c8e1881 / 4c38ad34**, FNV historique parseur 4ab5b50f et hash Git Root-J4 (4096 cycles C) conservés. CI originale push #43069096976 et PR #43069193193 **SUCCESS**, normal **859313B flash/80736B statique** et profils bringup/trace OK.

**Test CYD** `device-monitor-261111-184458.log` (**1586 lignes / 181207 octets**) : SD 240MiB/PAK 241, classic ESP32-D0WD-V3 **PSRAM=0**, `MENUSTORAGE INIT/STARTUP READY`, `CONFIGMAP READY` PAK mappings.bin **8392B / 8376B payload**, texelOffsets 592, bitShapeOffsets 1300, textures 152, sprites 252 ; `RENDERSTART READY`, framebuffer 160×120 RGB565 38400B pitch 320. Options brightness **100→75** persistée, HELP 112 lignes scroll 0→105 puis BACK ; intro 50ms et +34080B à dispose, Entrance gameplay, dialogues/portes/loot, EXIT→LOAD **V11 slot04 5604B**→combat Malwrath et projectile→EXIT. **5 DIALOG OPEN/CLOSE (un standalone)**, **4 DOORANIM COMPLETE**, **16 PICKUPMINI START / 15 END** (le dernier START suivi du HUB/EXIT avant expiry), **1 MONSTERRETAL COMMIT et 1 MALWRATHPROJECTILE CLEAR**. **2 HEADROOM_OK** heap8 margins **28268/27456B**, DMA **69228/68416B**, **2 RESIDENTRESET 18008B empty=1**, **2 SYSEXIT MENU-READY frame=1945fafa**, 13 frontières shapeData/mediaTexels NULL, 0 panic/Guru/WDT/abort/ERROR ; 8 `BOUNDARY-INLINE` non fatals. **PASS ciblé ; SHA firmware non affiché dans le Serial, aucune perf A/B annoncée.** [Milestone détaillé](MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md).

Après le test, Root-J5 [#312](https://github.com/Kharn27/DoomRPG-RE/pull/312) était fusionné sur vrai `main=d819cf41884a8635253c24aa817ae2cf53b5854b`. F11 réintégré au code commit `1ececac966314c8185ac66b17faf76847bb2f373` avec blobs de production F11 identiques et adaptations **uniquement des tests Root-J4/F11 et workflow** pour préserver Root-J5. Le log ne teste pas physiquement cette combinaison ; CI intégration requise. Aucune modification de code post-PASS du candidat. La suite SDL doit auditer les derniers propriétaires et interfaces réellement linkés avant sélection d'un jalon.

---




---

<a id="record-20063ef997a6e10f"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1009`

## Root-J4 — startup mappings.bin avec root explicite : PASS CYD (11 novembre 2026)

[PR #310](https://github.com/Kharn27/DoomRPG-RE/pull/310) et [issue #302](https://github.com/Kharn27/DoomRPG-RE/issues/302), candidat `3b7f209a341d5d70a145e617d78a561cd0377ade` fondé sur `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb`. `EspLegacyConfigMappingsStartup_start(root,renderStartupReady)` ne lit plus le singleton global `doomRpg` ; `main.cpp` transmet son token au préflight Render/PAK et au chargement natif des mappings. Le blob de `EspLegacyMappings_load()` est inchangé : `mappings.bin` dans le PAK, framebuffer partagé comme scratch, quatre tableaux persistants bornés, idempotence `configMappingsAttempted/configMappingsReady`, fail-closed. Tests hôtes C de production **4096 cycles / deux owners**, plus ancien test mappings et les gardes Root-J2/J3 en parité octet exacte ; CI PR #43058391427 et push #43058381041 **SUCCESS**, normal statique 80768 B RAM / 859477 B flash.

**CYD réel** `device-monitor-261111-175021.log` (1626 lignes) : SD 240MiB, PAK 241, LAYOUT/PRERENDER/RENDERSTART READY, `CONFIGMAP READY`, mappings source 8392 B / payload 8376 B (592/1300 offsets, 152/252 IDs), UI HELP/OPTIONS, intro→Entrance, jeu avec dialogue/portes/loot, HUB→EXIT, LOAD V11 slot04 5604 B et combat Malwrath, seconde EXIT. **2× HEADROOM_OK** margin8=28436/27624 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, 13 frontières NULL, 0 panic/Guru/WDT/abort ; six BOUNDARY-INLINE connus et non fatals. **PASS ciblé, post-test docs-only**, SHA firmware non imprimé dans le Serial. [Milestone complet](MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md).

---




---

<a id="record-c284916719e76a46"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1187`

## Miniature native au ramassage — PAK RGB565 24×24 (PR #280, PASS visuel CYD)

L'effet cosmétique de ramassage est implémenté par `EspPickupMini` (`esp_native_gameplay_pickup_miniature.c/.h`) et appelé après un COMMIT de ressources avec redessin réussi. `EspNativeSpriteRenderer_decodePickupMini()` charge la **vraie bitshape PAK** à la demande via `loadFrame()`, l'adapte en nearest-neighbor au carré borné de 24 pixels **en agrandissant également les petits assets**, et éclaircit sa palette RGB565 (~50 % par canal, saturation sans blanchir le noir). Les sources ne sont pas recopiées en texture map-wide et `DoomRPG.zip` n'est jamais ouvert au runtime.

Le compositeur réserve uniquement deux carrés RGB565 de 576 pixels (**1152 B chacun**) et un masque opaque de **72 B** ; la FIFO logique contient au plus **16** identifiants, sans second framebuffer ni PSRAM. L'icône est rendue dans la zone 3D en `(13,72)`, taille `24×24`, bord bas `y=95`, en dehors du HUD `y=100..119`. Les cycles ON sont **3 × 105 ms** (période 165 ms, fin à 500 ms), gérés par le service d'affichage sans blocage des commandes. Capture locale et restitution du fond sont exactes entre les pulses ; une frame 3D fraîche invalide l'ancien fond. Automap, dialogues et propriétaires d'autres scènes ne doivent pas recevoir de restitution de pixels anciens. L'effet blanc de ramassage a été retiré sans altérer le flash rouge des dégâts.

Pour un objet immuable de carte, la source visuelle vient de `sprite.info & 511` ; pour une **caisse détruite**, l'overlay `EspNativeGameplayCrateState_effectiveDefTile` remplace cette source par la véritable définition du **butin**, car le sprite immuable d'origine reste celui de la caisse ; un drop dynamique utilise directement son `defTile`. Les CROSS pairs `82..90` résolvent l'identifiant graphique à `logical-1`. Aucun échec de miniature, saturation de FIFO ou attente de message « Got … » ne doit annuler un ramassage déjà commité.

**Protocole :** compiler l'environnement normal `esp32-cyd`, ramasser deux ressources rapidement, détruire une caisse puis prendre son contenu, ramasser un drop de monstre, bouger pendant le clignotement, ouvrir une modale et revenir en jeu ; contrôler visuellement la fidélité du sprite, les bords du HUD, la nervosité et les logs `[PICKUPMINI] SOURCE/QUEUE/START/END/SKIP`. Test hôte `ESP32/test/pickup_miniature_host.c` (24 px, fitting, alpha, teinte, FIFO, restauration, masque, garde HUD), exécuté par CI. [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711128560) et [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711137829) **SUCCESS** au SHA `813abea2d31d3ca6e364e10bca8acbd7141e5edc`. **PASS visuel utilisateur sur le vrai CYD** (« C'est parfait, tu peux fusionner ;) ») ; **pas de log Serial fourni pour la révision finale**, donc pas de métrique RAM/latence matérielle revendiquée. Après ce PASS : seulement des commits documentaires. Détails de statut : [PORTING_STATUS.md](PORTING_STATUS.md).

---




---

<a id="record-1bb9a85f6c7c62ac"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1497`

## PR #239B — PASS matériel des compteurs natifs de mappings (31 octobre 2026)

Après le **jalon A PASS** (Render 1356 B), le code B **`f901938c70338bd782364b78e2e8a7845adbc022`** sur la même branche `agent/esp32-render-retire-legacy-bsp-buffer` réserve `Render_t::textureCnt` et `spriteCnt` au desktop. Attention : ces compteurs étaient **encore utilisés** côté ESP32 ! La première CI a exposé les références, puis `ESP32/src/esp_legacy_config_mappings_startup.c` a été corrigé pour lire les comptes de l'owner natif existant `MappingPlan_t installedPlan`. Assertion compilée `sizeof(Render_t)==1348U`, garde hôte, CI [push #41141371978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141371978) et [PR #41141377102](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141377102) **SUCCESS**.

**Boot réel normal `esp32-cyd`**, `device-monitor-261031-004416.log` : `Render=1348 Game=0 Canvas=44 Total=2152`, `RENDERCORE bytes=1348`, `CORE used=2316`, mappings `textures=152 sprites=252` / payload `8376 B` et `CONFIGMAP READY`, PSRAM 0. Attribution via HEAD local vérifié et reflash ; **le log antérieur `device-monitor-261031-000547.log` affichait encore A (1356) et ne doit pas être compté comme B**.

**Parcours B hardware (1727 lignes)** : LOAD slot04 V11 → porte113, Malwrath322 et trois ripostes triple projectile204 correctement drainées, mort/drop, secret +5XP, EXIT ; START intro/Entrance `FIRST_FRAME 71ca7465`, caisse→Shell Clip, porte275, dialogues88/89/79, longue chaîne event60 avec transitions natives show/hide/unlock, EXIT. Deux reset résident `released=18008 empty=1` et menu `0f2c9fc3` ; journal dialogue libéré, `shapeData/mediaTexels=NULL`, `HEADROOM_OK`, pas de crash/WDT/assertion. **Heap8 vs A :** menu initial 153136→153144, LOAD prime 112044→112052, START prime 112856→112864, START avec journal 110900→110908, EXIT 157980→157988 ; largest8 `86004/110580` constant. Les six `NATIVEFRAME BOUNDARY-INLINE` et x projectile décalés sont préexistants ; les durées de rendu ne démontrent pas de lien causal avec −8 B.

**Conclusion : PASS ciblé A+B, code B gelé, post-test docs-only, merge réservé à l'utilisateur**. Pas de preuve de SAVE neuf, endurance, toutes cartes, pixel parity, audio ou équivalence exacte de chaque frame. Référence détaillée : `MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md`, et pour A : `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---






---

<a id="record-1f3228c6d0b1ea2e"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1810`

## PR #225 — Direct mappings PAK natifs : validation CYD et contrat permanent (22 octobre 2026)

**Code gelé réellement testé, normal `esp32-cyd` : `d284329b937204452ceb9d5f2d7b26a37fc99f72`** sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), base main `61bf1519730af5d81aeef5faeeba31bed210bfac`. CI pour ce SHA : [push #39682532690 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682532690), [PR #39682540173 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682540173). Budgets : normal `RAM=49536 / flash=825497`, bringup `49688 / 846301`, trace `49584 / 842265` octets.

**Contrat logiciel permanent** : `Render_loadMappings(Render_t*)` est retiré de l'ABI ESP32. Son adaptateur ne faisait que transmettre à `EspLegacyMappings_load`. CONFIGMAP appelle directement le vrai chargeur natif : `mappingsResult = EspLegacyMappings_load(render) ? true : false;` ; `src/Render.h` déclare `Render_loadMappings` uniquement sur desktop. Les tableaux persistants `mediaTexelOffsets`, `mediaBitShapeOffsets`, `mediaTexturesIds` et `mediaSpriteIds` conservent leurs plans de mémoire et données. Aucun `mediaTexels` monolithique, `shapeData`, backing ZIP runtime ou décompression carte globale. Source du parseur `EspLegacyMappings_load` **FNV `da45ea1f`** préservée, test host de **4096 cycles** du vrai C startup (succès/réutilisation/fail-closed), guard native ABI du build, audit du test desktop-keybinding recentré sur le propriétaire natif. La source desktop reste l'oracle de comportement, pas un moteur compilé ESP32.

**Témoins matériel Serial `d284329b`** : SD 240 MiB, PAK 241 entrées ; palette 3280 entrées / 6560 B, framebuffer logique partagé 38400 B ; `[MAPPINGS] -> EspLegacyMappings_load()` et `result=1`, `mappings.bin=8392`, `INSTALLED payload=8376`, en-tête `592/1300/152/252`, heap8 `163300→154860` (`used=8440`), `scratch=framebuffer noInflatedHeap=yes`. MENU_MAIN FNV **`0f2c9fc3`**, START armed **`fec57f30`** ; first INTRO **`ade0195d`**, `INTRODISP recovered=34056`; carte Entrance source CRC **`623f34e4`** et arena **14095/c3882516**, `FIRST_FRAME=71ca7465`, `FRESH-VISIBLE/READY` ; navigation/rotation, deux pickups armure **0→4→8**, porte **275** ouverte en 4 frames et franchie ; `ALIVE heap8=113768 largest8=86004` en gameplay ; HUB System EXIT `saveWrite=no`, `RESIDENTRESET released=18008 empty=1`, menu final FNV **`0f2c9fc3`**, heap8 **159704 largest8=110580**.

**Limites explicites** : ce jalon valide uniquement BOOT/START/INTRO/gameplay/EXIT, pas LOAD V11, SAVE, combats, ni le teardown fatal de `DoomRPG_FreeAppData`. Les trames warm-cache peuvent avoir des FNV distincts sans altérer les témoins fixés. Le retrait du wrapper ne modifie pas le corps du parseur PAK ni le gameplay/RNG. Les commits suivant le PASS sont **docs-only** ; PR à rendre prête au merge une fois CI docs-only verte, sans merge dans `main` par l'agent.

---




---

<a id="record-8613c43fcf7a6094"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:2744`

## Deuxième extraction DoomRPG — images/PAK (CYD accepté le 15 octobre 2026)

Sur la même branche que l'extraction math/binary,
`esp_doomrpg_image_resources.c` possède maintenant
`DoomRPG_createImage`, `DoomRPG_freeImage` et
`DoomRPG_fileOpenRead`, retirés de la **copie C générée**. Il
préserve strictement les corps **déjà adaptés** pour PAK et
`Esp32Bmp_LoadRW`, sans lecture ZIP runtime ni map-wide
`mediaTexels`/`shapeData`. La source `src/DoomRPG.c` est toujours
une référence, pas une unité compilée telle quelle.

Test hôte depuis la racine :

```sh
python3 ESP32/test/doomrpg_image_resources_host.py
```

Il épingle les CRC des corps d'origine/adaptés et vérifie
l'owner concret : lecture allouée PAK, nom slash, RGB565,
color key, tailles, passage surface→texture, imageMemory,
free et double-free sans texture ; les interfaces BMP/PAK/SDL
sont **mockées**, pas des lectures SD physiques.
Le générateur refuse une différence de corps.
CI commit `e648f2fc` :
[push PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38648524728)
et [PR PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38648529981)
sur normal/trace/bringup et vérifications compiledb/ELF.

Le boot utilisateur confirme BMP indexés 144×72 / 108×74,
logo et menu natif, READ du slot V11 07 depuis MENU_MAIN,
entrée /intro.bsp CRC `623f34e4`, viewport, HUD, PAK,
mouvement 552→520, porte ouverte et combat du sprite 106
jusqu'à corpse/drop, avec feedback FRONT et
`heap8=112328 largest8=86004`, `shapeData/mediaTexels=NULL`.
**PASS ciblé du chargement et de la session**, sans test direct de
teardown et sans preuve d'accélération sur le même scénario.
Ne pas interpréter la différence entre `Wrote 809936 bytes`
(esptool, image écrite) et `809565 B Flash` (mesure CI PlatformIO)
comme une incohérence de taille : ce sont deux métriques distinctes.

L'incident dormant/invisible après LOAD reste à reproduire séparément.
Pour toute future migration d'un provider lié, build/test CI puis
flash du profil **normal** et logs réels avant doc de clôture.
Le commit documentaire ne touche pas aux fichiers de firmware.



### Clôture matérielle du lot DoomRPG math/binary — 15 octobre 2026

Depuis `main bb5b599f`, la PR [#212](https://github.com/Kharn27/DoomRPG-RE/pull/212)
sort six helpers stateless de la copie générée `DoomRPG.c` sans déplacer
les RNG, clocks, images ou états persistants. Owner source :
`src/esp_doomrpg_primitives.c`. Test reproductible depuis la racine :

```sh
python3 ESP32/test/doomrpg_pure_primitives_host.py
```

Il compare les corps C desktop pinés et natifs (60 000 vecteurs seeded,
endian, offsets et quelques limites) ; le générateur rejette un drift CRC
ou une divergence exacte de corps. CI sur `9fec89d1` :
[38645127794 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38645127794),
trois firmwares + tests + gardes compiledb/ELF.

**Log CYD utilisateur sur le firmware normal demandé** : boot/menu PAK
READY ; LOAD V11 slot 07 /intro.bsp ; monde visible après session prime ;
mouvement `552->520` ; porte ouverte, sprite 106 frappé trois fois
(7→5→3→0 HP), retaliation 27→23 HP, feedback directionnel FRONT
superposé au cadre rouge. `shapeData` et `mediaTexels` restent NULL,
`heap8=112328` et `largest8=86004` à la session. Pas de SHA flash
imprimé dans la capture ; tests qualitatifs ciblés, pas tous les états du
jeu ni preuve d'égalité binaire. Les anomalies post-LOAD préexistantes
restent indépendantes et ouvertes.

**Procédure pour le lot suivant :** construire les trois profils, comparer
les références source + ABI, et tester uniquement `esp32-cyd` sur le vrai
CYD avec boot, LOAD, mouvement, combat et Serial. Tant que le provider
lié change, ne pas réutiliser une preuve d'identité ELF du jalon Render.c
pour éviter un reflash. La documentation après PASS est docs-only.



Documentation **opérationnelle** du port classic CYD. Pour l'état exact et les limites hardware : [`PORTING_STATUS.md`](PORTING_STATUS.md). Pour le design de long terme : [`ARCHITECTURE.md`](ARCHITECTURE.md).



