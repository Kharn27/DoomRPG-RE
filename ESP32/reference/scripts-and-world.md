# Scripts, event continuation, map state and transitions

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [ARCH-RC20 — lectures topologiques publiques sans GNU --wrap — PASS CYD borné](#record-4eedca9e8191f8d6) — `MILESTONE_ARCH_RC20_TOPOLOGY_READS.md:1`
- [GAME-COMPLETE-SCRIPT FINAL-SYNC — delivery, CI/CYD pending](#record-f79315deb2ae4a8c) — `MILESTONE_GAME_COMPLETE_SCRIPT_FINAL_SYNC.md:1`
- [GAME-COMPLETE-SCRIPT P1 — CYD PASS 7/7 + final CI PASS](#record-7b4cb5337cee55dc) — `MILESTONE_GAME_COMPLETE_SCRIPT_P1_PENDING.md:1`
- [GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS](#record-9dd2fe6e874fa2aa) — `MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md:1`
- [P1/P2-R — original modal and resource transactions in common runner (CI/CYD pending)](#record-6117ef4db1ea74d1) — `MILESTONE_GAME_COMPLETE_SCRIPT_P2_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3a — control-flow corpus admission (host-only, pending original PAK)](#record-cb4b76e721834811) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3A_PENDING.md:1`
- [GAME-COMPLETE-SCRIPT P3c — CYD PASS (2026-12-02)](#record-e10aed054786d5d6) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3C_CYD_PASS.md:1`
- [P3c-R — original script cursor migration (pending CI/CYD)](#record-de611ed5cc8bfc2f) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3C_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3d — settled GOTO pose: CYD PASS (2026-12-02)](#record-91bec6e7eed9c345) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3D_CYD_PASS.md:1`
- [P3d-R — settled GOTO transactions in common runner (pending CI/CYD)](#record-4e81dcad8f86da54) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3D_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3e — resident GOTO LCD witness (candidate)](#record-01d65dd52f41e8ff) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3E_PENDING_CYD.md:1`
- [P3e-R — common live LCD preview runner (CI/CYD pending)](#record-ef346fc8bb53131d) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3E_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3f — first-sight audio transport startup ordering (candidate)](#record-ff6eeceabcc823d0) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3F_PENDING_CYD.md:1`
- [P3f-R — common runner, bounded physical audio owner (candidate)](#record-7ca8738051b6d431) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3F_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3g — original human corpse replacement and live Sector7 entry (candidate)](#record-2d76812dd9dd9cf0) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3G_PENDING_CYD.md:1`
- [P3g-R — Sector7 common runner migration (pending CYD)](#record-1cb5a779b33870f3) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3G_RUNNER_PENDING_CYD.md:1`
- [GAME-COMPLETE-SCRIPT P3h — real Reactor bootstrap (pending CYD)](#record-f344167d28cf226b) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3H_PENDING_CYD.md:1`
- [P3h-R — common runner adoption, pending CI/CYD](#record-e621f92c688edc4c) — `MILESTONE_GAME_COMPLETE_SCRIPT_P3H_RUNNER_PENDING_CYD.md:1`
- [GAME-GIVEMAP P1 — runner PASS, normal gameplay pending (#525)](#record-115a909ab883fb1d) — `MILESTONE_GAME_GIVEMAP_P1_PENDING_CYD.md:1`
- [SDL-F24 — trois includes SDL.h directs retirés du firmware natif : PASS CYD](#record-e35f6468b86adc2b) — `MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md:1`
- [ARCH-RC10 — MOVE/ROTATE scoped dynamic previews : PASS CYD portes + strafe + LOAD V11 + teardown](#record-d71262bd77379ec3) — `MILESTONE_PR375_ARCH_RC10_DYNAMIC_PREVIEW_CYD_DOOR_PASS.md:1`
- [ARCH-RC12 — retrait des trois wrappers Dialog/NOTE/EventChain : double CI SUCCESS + test matériel CYD PASS borné](#record-d1ec362915578f6c) — `MILESTONE_PR383_ARCH_RC12_DIALOG_TRANSACTION_CYD_PASS.md:1`
- [ARCH-RC15 — transactions OPENLINE + destructibles : PASS matériel CYD borné](#record-f7cfc1c2b3908cf3) — `MILESTONE_PR388_ARCH_RC15_LINE_DOOR_TRANSACTIONS_CYD_PASS.md:1`
- [ARCH-RC18 — handoffs PAK/flash et callback tactile sans GNU --wrap : PASS CYD borné](#record-9155574f296d861f) — `MILESTONE_PR395_ARCH_RC18_TRANSITION_HANDOFFS_CYD_PASS.md:1`
- [GAME-GIVEMAP P1 — nine terminal runner PASS, normal gameplay pending (8 December 2026)](#record-43824fd83483906f) — `PORTING_STATUS.md:23`, `DOCUMENTATION.md:23`
- [GAME-COMPLETE-SCRIPT FINAL-SYNC — delivery scope, CI/CYD pending (6 December 2026)](#record-10dda154485998d1) — `PORTING_STATUS.md:120`, `DOCUMENTATION.md:116`
- [PERF-LCD-REGION P8 — real Automap ownership CYD + CI PASS (3 December 2026)](#record-0fbe2ec482da01fb) — `PORTING_STATUS.md:140`, `DOCUMENTATION.md:136`
- [GAME-COMPLETE-SCRIPT P1/P2-R — common modal runner CYD PASS (3 December 2026)](#record-9dafdeb43e2f2d4d) — `PORTING_STATUS.md:184`, `DOCUMENTATION.md:180`
- [GAME-COMPLETE-SCRIPT P3e-R — common live LCD preview CYD PASS (3 December 2026)](#record-ecc328c2ad29c158) — `PORTING_STATUS.md:188`, `DOCUMENTATION.md:184`
- [GAME-COMPLETE-SCRIPT P3d-R — common GOTO pose runner CYD PASS (2 December 2026)](#record-f711988edf539780) — `PORTING_STATUS.md:192`, `DOCUMENTATION.md:188`
- [GAME-COMPLETE-SCRIPT P3c-R — common cursor runner CYD PASS (2 December 2026)](#record-2ff4ff1d4487f0a9) — `PORTING_STATUS.md:196`, `DOCUMENTATION.md:192`
- [GAME-COMPLETE-SCRIPT P3g-R — common runner Sector7 CYD PASS (2 December 2026)](#record-616ab8de86960ff5) — `PORTING_STATUS.md:200`, `DOCUMENTATION.md:196`
- [GAME-COMPLETE-SCRIPT P3h-R1 — common runner cold-first CYD PASS (2 December 2026)](#record-2179eca73152cd4d) — `PORTING_STATUS.md:204`, `DOCUMENTATION.md:200`
- [GAME-COMPLETE-SCRIPT P3g — Sector7 original entry: CYD + CI PASS (2 December 2026)](#record-d2fa298da164f4b7) — `PORTING_STATUS.md:212`, `DOCUMENTATION.md:208`
- [GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS (1 décembre 2026)](#record-21871e75c68019ac) — `PORTING_STATUS.md:218`, `DOCUMENTATION.md:214`
- [GAME-COMPLETE-SCRIPT P1 — Junction doctor : CYD PASS 7/7 + CI PASS (1 décembre 2026)](#record-c41bc70b6a3a2f66) — `PORTING_STATUS.md:224`, `DOCUMENTATION.md:220`
- [ARCH-RC12 — Dialog/NOTE/EventChain : **3 wrappers retirés, double CI + PASS matériel CYD borné** (18 novembre 2026)](#record-be99ae9cfed240d3) — `PORTING_STATUS.md:612`, `DOCUMENTATION.md:589`
- [ARCH-RC10 — paire de wrappers previews ROTATE/MOVE retirée : **PASS CYD double session, portes + strafe + LOAD V11 + EXIT** (18 novembre 2026)](#record-d39f66b512568120) — `PORTING_STATUS.md:634`, `DOCUMENTATION.md:611`
- [ARCH-RC6 — reset d'input transition-first sans linker --wrap : PASS CYD (17 novembre 2026)](#record-51ef0e948ea82527) — `PORTING_STATUS.md:679`
- [PR #221 — PASS_TURN sur automap et mort depuis la carte : PASS CYD ciblé (19 octobre 2026)](#record-eeca5e2ba745a66d) — `PORTING_STATUS.md:2279`
- [PR #221 — automap, rendu exclusif et dégâts visibles : PASS CYD (19 octobre 2026)](#record-1c34df1d407cab3c) — `PORTING_STATUS.md:2296`
- [PR #220 — animation native des sprites et des voyants de porte (19 octobre 2026)](#record-9f77f39518955d49) — `PORTING_STATUS.md:2381`
- [Revue PR #210 : rollback du démarrage script depuis automap (2026-10-13)](#record-1516b2d5abe58e72) — `PORTING_STATUS.md:3688`
- [Correction WAIT + Back tactile — PASS CYD ciblé (2026-10-13)](#record-ae07ab3d37755804) — `PORTING_STATUS.md:3795`
- [Interaction payante REQSTAT/WAIT — logiciel testé, CYD pending (2026-10-13)](#record-30b47b671562f78b) — `PORTING_STATUS.md:3850`
- [Legacy Render_draw2DSprite retirement — awaiting CI and hardware (2026-10-08)](#record-cfeafbd81ca6b117) — `PORTING_STATUS.md:4087`
- [Render fade ABI retirement — implementation awaiting new hardware test](#record-8d7b91655f98aab4) — `PORTING_STATUS.md:4112`
- [PR #226 — Retrait des ABI Render BSP/map/event : contrat et PASS CYD (22 octobre 2026)](#record-268a1cbbc1d2d975) — `DOCUMENTATION.md:1786`
- [PR #221 — PASS_TURN sur automap : PASS matériel et clôture (19 octobre 2026)](#record-3514a6975c5120e3) — `DOCUMENTATION.md:1954`
- [PR #221 — automap, feedback de dégâts natif : PASS visuel CYD (19 octobre 2026)](#record-ee99c061ab26ee05) — `DOCUMENTATION.md:1966`

---

<a id="record-4eedca9e8191f8d6"></a>

**Retained source:** `ESP32/MILESTONE_ARCH_RC20_TOPOLOGY_READS.md:1`

# ARCH-RC20 — lectures topologiques publiques sans GNU --wrap — PASS CYD borné

**Branche :** `agent/esp32-arch-rc20-topology-reads` — **base `main` vérifiée après PR #398 : `f04f16ba73a8f9532f0bffdae8ed459f6711626a`**. Date : 19 novembre 2026. **Statut : PASS matériel borné sur HEAD code `971adebd2797fb6a67f2fe886f2c00514fd83f6b`, double CI de code SUCCESS ; revalidation de l'intégration main + CI documentaire requise avant merge-ready.**

## Périmètre

Retrait groupé de deux interpositions production :

- `-Wl,--wrap=EspMapSpriteTopology_getEntity` ;
- `-Wl,--wrap=EspMapSpriteTopology_getVisualState`.

Inventaire **8 → 6** wrappers de production, **11 → 9** bringup (3 extras inchangés). `EspNativeGameplayFrame_renderTurn` reste le propriétaire transactionnel des vues dynamiques/portes. Les interpositions `EspMapRuntime_getMapSprite`, `EspNativeGameplayHud_view`, `EspPlayerView_commitPreparedMove`, `EspNativeBspVisibility_mapSpriteVisible` et `Esp32PlatformVideo_present` restent présentes.

**Pipeline de lecture garanti** :

1. `EspMapSpriteTopology_getEntityBase/getVisualStateBase` : exactes données canoniques compactes de l'overlay topologique, sans allocation ni mutation.
2. `EspNativeGameplayActionEngine_getEntity/getVisualState` : mêmes effets de removal + crate que le précédent `__wrap` privé, sans double `__real`.
3. `EspNativeGameplayProjectionOverlay_getEntity/getVisualState` : mêmes deux applications de crate (dont une répétition héritée/contractuelle), consommés/masqués et animation attaque.
4. `EspMapSpriteTopology_getEntity/getVisualState` : façade publique détenue par MonsterCombat ; mêmes corps que les deux anciens `__wrap` publics, y compris absent/not-ready, gib/corpse/pain, `syncOwner()`, vivant/mort, lien et ordre.

Le rendu sprites, les traces de combat et les autres consommateurs appellent les **noms publics inchangés**. Le raw ne doit jamais traverser la chaîne publique, afin de ne pas récursiver via ActionEngine. Aucune mutation BSP, aucune adaptation monde nouvelle, aucune structure supplémentaire dans la session.

## Oracles logiciels

- `ESP32/test/native_topology_reads_boundary_host.py` : compose **9 vrais corps C** (2 raw, 3 ActionEngine, 2 ProjectionOverlay, 2 MonsterCombat), couvre les états visuels/entités, ordre d'application, deux crates, suppression, pickup, douleur, cadavre, gib, source malformée, index hors plage, NULL et arrêt sur erreur ; **14 mutants adversariaux**, qui doivent tous échouer. Nécessite un compilateur hôte `cc`.
- `ESP32/test/native_projection_read_boundary_host.py` : oracle RC7 précédent inchangé sur le comportement (17 vérifications / 13 mutants) mais branché sur les feuilles `Base` et les noms privés directs.
- `ESP32/test/arch_rc20_history.py` : inverse stricte RC20 **seulement** pour les empreintes historiques SDL-F25/F27, sans restauration d'alias GNU dans le firmware.
- `ESP32/test/native_wrap_linkage_inventory_host.py` et 6 oracles de frontières antérieurs : nouvel inventaire exact 6+3. Quatre ELF natifs à prouver, et deux workflows GitHub SUCCESS sur le HEAD final.

## Contrat de test CYD

Après double CI vert, flasher **`esp32-cyd` normal** sur le classic CYD sans PSRAM. Parcours conseillé : BOOT → NEW GAME (INTRO) → Entrance, ouvrir puis refermer porte avec HOLD/RELEASE, pickup, dialogue SELECT et ENTER, action caisse, combattre un zombie/imp, observer mort/cadavre/animation, HUB EXIT → LOAD slot V11 → gameplay/monstres restaurés → EXIT. Inclure si possible un monstre mobile dans une porte (regression Pinkie). Ne pas utiliser `esp32-cyd-bringup` comme mesure RAM de production.

Contrôler `HEADROOM_OK`, `shapeData=NULL`, `mediaTexels=NULL`, absence de WDT/panic, `RESIDENTRESET empty=1`, `AUDIOINTENT AUDIT`, porte COMPLETE et `SYSEXIT MENU-READY`. Les résultats matériel/visuels appartiennent au Serial + observations du testeur, jamais extrapolés des tests host. En cas de CI rouge, corriger sur cette branche avant test.

## Double validation logicielle du code (avant test CYD)

- Code/firmware HEAD `971adebd2797fb6a67f2fe886f2c00514fd83f6b`.
- [CI push #44630600220](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630600220) et [CI PR #44630615163](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630615163) : **SUCCESS** chacun ; 4 profils (esp-cyd-inverted, esp32-cyd, esp32-cyd-bringup, esp32-cyd-trace), inventaire ELF 6 normal + 3 supplémentaires bringup ; oracles 9 vrais corps C/14 mutants et anciennes empreintes historiques valides.
- Premier CI rouge : `esp_native_gameplay_crate_state.c` consommait encore `__real_EspMapSpriteTopology_getEntity`. Migration **exclusive** de `CrateState_ensure()` vers `EspMapSpriteTopology_getEntityBase`, donc jamais de récursion crate → public projeté → crate ; test de non-régression ajouté. Le double CI final sur le HEAD ci-dessus est vert.

## Capture réelle classic CYD — 19 novembre 2026

**Source matérielle :** `platformio-device-monitor-261119-235308.log`, **2810 lignes / 368057 octets**, SHA256 **`716a9cb9f1b60b1a5bd75c46e31c38375ef35cf3ae650c8d8101bd3bba1ab050`**. ESP32-D0WD-V3, 240 MHz, 4 Mo flash, **0 PSRAM** et framebuffer 160×120 RGB565 (38400 B), écran 320×240. Attribution au HEAD code ci-dessus par contexte de test : **le Serial ne donne ni SHA Git ni identifiant d'environnement PlatformIO**. Environnement demandé au testeur : `esp32-cyd` normal.

**Parcours observé :** BOOT → NEW GAME / ST_INTRO → Entrance, caisse détruite, actions de gameplay, pickups, dialogues SELECT et MOVE, événement state + mutations SHOW/HIDE/UNLOCK, portes, zombie et combat → sortie HUB → LOAD V11 `/DoomRPG-ESP32-slot04.sav` 5604 B → restauration ressources/overlay/topologie/monstres/positions/activation/V11 et combattant Malwrath (3 tirs par rafale), drops, pickup → HUB EXIT → MENU.

- **79 `VIEWANIM END`**, **10 `DOORANIM COMPLETE`**, **5 paires `HOLD/RELEASE`** + 5 `POST-MONSTER-COMPLETE`, sons 5063/5064 diffusés après première présentation de porte. Aucun `DOORANIM FAILED`, `VIEWANIM FALLBACK`.
- **8 `DIALOG CLOSE`**, **40 `MONSTERACTIVESEQ COMPLETE`**, **3 `MONSTERRETAL COMMIT`**, **5 `MONSTERCOMBAT COMMIT`**, dont 2 décès avec traitements gib/cadavre, et **2 `MONSTERDROP COMMIT`**.
- **2 `HEADROOM_OK`** : `margin8=24440 B` puis `23180 B`; `largest8Target=16384 B`; **2 `RESIDENTRESET empty=1 released=18008`**, puis **2 `SYSEXIT MENU-READY resident=empty`**. `shapeData=0x0 mediaTexels=0x0` à plusieurs frontières. Aucune ligne Guru Meditation, panic, WDT, stack corruption ou erreur FAILED observée.
- **6 `AUDIOINTENT AUDIT`** : `queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 pending=0`; en fin de deuxième session `consumed=65 handoffDiscarded=6`. Les 6 `ENTRANCEMUSIC FINAL` : `underruns=0 recoveries=0 maxSilentFrames=0 gapsOver90us=0`. **Une mesure `gapsOver500Ms=1`** sur le second handoff M_STALKS (`maxPublishGapMs=514`) ; ne pas la masquer en affirmant que tous les gaps étaient nuls. Aucun sous-débordement effectif.

## Diagnostic sonore du zombie : exact legacy, pas un bug RC20

L'utilisateur a signalé un son de fusil à pompe, différent de celui du pistolet qu'il s'attendait à entendre. Le log prouve **sprite 220 / subtype=0 / mType=0 / alternateAttack=1 / weapon=3**, puis **3 `MONSTERSFX ATTACK` id=5047**, et les `SFXGEN START/END id=5047`. Ceci correspond **exactement** à la référence du dépôt :

- `src/EntityMonster.c` : famille Zombie Pvt/Lt/Cpt, colonne `Attack1=5046`, colonne `Attack2=5047` ;
- `src/CombatEntity.c` : `monsterAttacks[0]=2` (pistolet), `monsterAttacks[1]=3` (fusil à pompe) ;
- `src/Entity.c` : sélection initiale par tirage RNG bit `0x800000` ; `src/Combat.c` utilise ce bit pour choisir l'arme, puis colonne sonore 4 ou 5. `esp_native_gameplay_monster_state.c` stocke le bit alternatif et `esp_native_gameplay_monster_attack_visual.c` lit le tableau natif copié du legacy.

**Verdict : comportement original volontaire** ; aucun correctif audio, aucune issue de régression créée sur cette seule observation. Ceci ne démontre pas les autres cas sonores/monstres non joués.

## Verdict

**PASS matériel borné RC20.** Le test étaye la continuité de gameplay, rendu, topologie projetée, combats, chargement V11, effets visuels, flux audio, portes et libération mémoire sur la carte réelle. L'utilisateur confirme un jeu apparemment correct, mais le test ne prouve pas les 14 mutants sur matériel, les entrées invalides forcées, toutes les cartes ou les variantes de panneau. Le firmware testé précède l'intégration des travaux parallèles UAC si `main` évolue ; ne pas attribuer cette capture à un binaire ultérieur. Après cette capture, les changements RC20 sont **documentation uniquement**. Procéder à la vérification du vrai main, intégration non destructive et double CI avant de déclarer merge-ready. **Ne pas merger sur main sans demande explicite.**



---

<a id="record-f79315deb2ae4a8c"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_FINAL_SYNC.md:1`

# GAME-COMPLETE-SCRIPT FINAL-SYNC — delivery, CI/CYD pending

PR #496, issue #484. User requested integration after normal END-MISSION-STATS Serial platformio-device-monitor-261205-235155.log reproduced Junction event1 tile558 opcode21 UNSUPPORTED_RESUME. Main 0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e, old head fb7dd0ae0f16b7a29eef2130599e55a64324a1ca, accepted non-audio runner checkpoint 9fdf264baa12e81363990f43ac6fb328feb758db (193/193 on f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c). The previous fix was never on main; do not rewrite it.

Delivery scope:
- Exact existing native script implementation (INCSTAT, bounded WAIT, payment, dialog, cursor/GOTO, entry, corpse replacement) and historical assertions. No new opcode or save format.
- Use pre-experiment audio production source plus main death-preview refill; retain the earlier validated first-sight ordering fix (c58eedb40192892efffc51036977516c0d5c594e). No Sector2 route, lazy workspace, direct-ring decoder, or audio reserve changes from later experiments. Archive branch archive/gc-script-audio-p2-20261203 holds exact fb7dd0ae0f16b7a29eef2130599e55a64324a1ca; failed audio experiments and their strict firmware/host suite coverage are preserved there, not waived. Report parser/TNR for historical audio captures remains intact.
- Active FULL = 65: main 52 + accepted scripts 13. Real scripts_dialog four map cases (14 subcases), all earlier script and LCD suites preserved. No audio service claim for this runner. Original source PAK (user supplied in 465333b0753462dfb36438e8a45e19a2450d6d24) removed from delivery tree; CI retrieves pinned original fixture, verifies SHA256 cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464 and executes original corpus oracles on every applicable run. No runtime ZIP/PAK changes. Historical fixture remains in archive history. No new assets.
- Preserve main loading/save/death UI and LCD. Main not modified by branch sync. No host or Xtensa local execution claimed. Combined CI must pass.

## Acceptance

1. Cold inverted runner esp32-cyd-test-runner-inverted: SCRIPTS DIALOG first, then FULL twice. Expected 134/134, zero FAIL/SKIP/UNSAFE. Use python ESP32/scripts/cyd_test_report.py capture.log --sha <exact clean firmware SHA> --profile inverted --first-suite scripts_dialog --require-suite scripts_dialog --require-suite scripts_entry --require-suite scripts_sprite --require-suite scripts_cursor --require-suite scripts_pose --require-suite scripts_preview --require-suite lcd_endurance --require-suite lcd_owners --min-full 2. Verify actual 42 modal subcases across three sweeps, exact rollback/cleanup and three WAIT minima. All active cases in FULL mandatory.
2. Normal esp-cyd-inverted on alternate panel (esp32-cyd on normal panel), existing compatible Junction checkpoint or natural Entrance transition. Backup SD first: this branch alone has the current main save version (V11); do not load/overwrite an incompatible V12 END-MISSION-STATS slot. Prefer spare slot/card. Talk to doctor at tile558 event1, dismiss dialog, see health saturation and state advance; repeat through remaining state cycle, verify STORE and normal menu exit with no save write. No need for exhaustive campaign.
3. CI production/runner/legacy gates and original corpus green; record actual physical log before final merge, no claim of current candidate PASS from historical captures. Issue #484 closes only after main receives correction. #499 END-MISSION-STATS remains separate until combined integration, no new P6.

Known audio archive blockers: final head CI 47105072525 failed AUDIO-R2a; earlier real runner audio cases rejected reserves on maps 3/8. No general audio memory success. Audio work belongs to the existing dedicated audio effort, not a blocker for script delivery; no new audio PR opened here.



---

<a id="record-7b4cb5337cee55dc"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P1_PENDING.md:1`

# GAME-COMPLETE-SCRIPT P1 — CYD PASS 7/7 + final CI PASS

Base `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`. PR #496 draft, #484 open.
The original PAK uploaded on 2026-12-01 is byte-identical to A0:
SHA256 `cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464`,
2,457,398 B. All 241 entry CRCs verified, all 13 BSP CRCs verified, 906 events,
3102 uniquely linked commands; 36 opcode IDs. No original archive committed.

## Exact Junction witness (BSP CRC32 4a2c5800)

Event 1, tile 558 (14,17), initial state 0, 11 bytecodes:
```
offset id arg1     arg2
0      26 0000002a 00000100
1      21 00006400 00000100
2      42 0000140e 00000100
3       4 0000002b 00000100
4      19 0000110e 00000100
5       8 0000002c 00010100
6      19 0000110e 00010100
7       8 0000002d 00020100
8      19 0000110e 00020100
9       8 0000002e 00040100
10     11 0000110e 00040100
```
First closure heals 100 capped at max HP, publishes SFX 5134 and map message,
then advances event state to 1. Subsequent visits advance 1→2→3→0.
The neighbor STORE is event 0 tile 527, sole opcode 33 arg1=0 arg2=0x100.

All 4 EV_INCSTAT occurrences:
- Sector 1 event 1 tile 80 offset 1: resource 0 amount 10.
- Sector 5 event 26 tile 382 offset 13: resource 2 amount 20; WAIT and another dialog follow.
- Junction event 1 tile 558 offset 1: resource 0 amount 100.
- Junction Destroyed event 44 tile 839 offset 3: resource 0 amount 100; WAIT, MESSAGE and another dialog follow.

EV_DECSTAT/REQSTAT: three each, Sector 1 credits 10, Sector 2 armor 10,
Sector 5 credits 20. Prior paid interaction route admits only the bounded
credit/particle WAIT closure. Other variants remain P2 work.

## Implementation and evidence
- Real PlayerState positive health saturation, full health is a successful no-op;
  credit amount remains low 8-bit, original upper bits ignored. Existing journal
  owns player and script rollback. Bounded message staging uses existing FIFO,
  no pickup flash. Audio and message publication after successful world frame.
- Actual Junction witness and full-health / injured / rollback / commit tests
  compiled with real EventChain and PlayerState; original credit dispatch
  extracted from Game.c/Player.c. Run 46633229074 step 246 PASS including 3 mutants.
  Full run superseded, not a complete firmware CI PASS.
- Cosmetic legacy 500ms face-only damage timer on positive health is not yet
  implemented; do not activate the existing pain/shake/weapon tint lease for healing.
  Busy feedback queue may skip cosmetic messages (same policy as existing pickup).
- General WAIT, armor debit, XP and generic flow control still fail closed.
- The script inventory tool consumes the A0 report for all occurrences/operands.
  A0 input is generated from local PAK; do not commit commercial assets.

## Opt-in CYD profile (hardware validated)

From repo root:
```bash
git fetch origin
git switch agent/esp32-game-complete-script-p1
git pull --ff-only
cd ESP32
pio run -c platformio-script-test.ini -e esp32-cyd-script-test
pio run -c platformio-script-test.ini -e esp32-cyd-script-test -t upload
pio device monitor -b 115200
```

Use a spare or copied SD card with a known Junction checkpoint. Choose LOAD
and that checkpoint. The probe takes ownership after resident activation,
disables touch and parks gameplay after seven cases. Non-Junction load reports
FAIL and parks. It restores player/script snapshots in RAM; no SAVE API called.
It checks exact full player and script bytes, world/line/topology/automap
fingerprints, visible process RNG table, audio intent count and ID, 38400-byte
framebuffer and null legacy media pointers. Actual audio playback and V11
disk serialization are separate validation boundaries. No new gameplay or
save dispatch after probe activation. Reflash normal esp32-cyd after capture.
Hardware PASS below; final P1 CI 46642982991 SUCCESS. The P2 revision of the opt-in profile continues to three further BSPs after the P1 suite; see P2 pending protocol.

## Physical evidence — 2026-12-01 13:03 CET

Serial file `platformio-device-monitor-261201-130334.log`, SHA256
`bf8c21827f95d357437ae7a4628d1fe4995c75749c285c99ab347a6b872af5c1`.
Candidate associated with requested flash: `8bd6cfa4b16f946b57fa73eaa94076d6e97b18f2`; Serial does not
embed the Git SHA. Actual CYD ESP32-D0WD-V3, 240 MHz, 4 MiB flash, no PSRAM,
classic inversion on, framebuffer 38400 B. Junction checkpoint V11 slot01
5604 B loaded, CRC 4a2c5800, runtime arena bc432a0f; original HP 40/40,
armor 28/28, credits 12, script storage 73 B. Probe seeds HP 28 and state 0.

| Case | Physical result |
| --- | --- |
| rollback-injured | HP 28→40 provisional, 4 commands, exact rollback, no audio |
| commit-injured | HP 28→40, state 1, two HUD messages, one audio intent |
| dialog-state1 | state 2, HP unchanged, audio delta 0 |
| dialog-state2 | state 3, HP unchanged, audio delta 0 |
| dialog-state3 | state 0, HP unchanged, audio delta 0 |
| heal-at-full | HP 40→40, actual 0, one message, one audio intent, state 1 |
| store | vendor 0, 11 entries, zero purchases, close and world redraw |

```text
[DIALOGCHAIN] ROLLBACK event=1 firstGlobal=2 exact=yes
[SCRIPTSTAT] HEALTH event=1 cmd=1 hp=28->40/40 amount=100 actual=12 provisional=yes rng=untouched
[SCRIPTSTAT] COMMIT event=1 hp=40 credits=12 messages=2 sounds=1
[SCRIPTSTAT] HEALTH event=1 cmd=1 hp=40->40/40 amount=100 actual=0 provisional=yes rng=untouched
[SCRIPTSTAT] COMMIT event=1 hp=40 credits=12 messages=1 sounds=1
[DIALOGCHAIN] OWNER-RELEASE journal=1252 topologyCapacity=0 activeAtTeardown=0 heap8=55816->57084 recovered=1268 owner=none
[GC-SCRIPT-TEST] PASS reason=seven-cases-plus-original-snapshot-restore restored=yes
[GC-SCRIPT-TEST] SUMMARY PASS cases=7/7 map=9 saveFileIO=none rngTable=checked input=parked reboot-required
```

Two SFXGEN START/END for 5134 (4160 source frames, 11466 output frames,
17 reads, heapAlloc=0); user confirms hearing healing. Music M_DEAD.wav
IRQ0 gameplay, measured 22025 Hz; no underruns in observed stream.
Heap8 before journal 57084 B, after release 57084 B; largest 40948 B.
No reset/panic or save write in the supplied capture. Probe asserts the
listed player/script/world/RNG/PAK invariants. This is not an independent
SD byte-for-byte before/after comparison. Fast-forward bypasses normal
human input timing by design. STORE test verifies no-purchase open/close,
not actual purchases. World frame hashes need not be equal (ambient animation).

## CI evidence and post-test scope

Run [46635010406](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46635010406):
step 246 PASS original stat oracle, Junction witness and all five mutants
(wrong credit direction, reject legacy upper bits, lose rollback, skip healing,
lose map message). Steps 254–259 PASS four original profiles and opt-in
probe (96244 B static RAM / 961693 B flash normal; probe 98044 / 963965 B).
Step 260 FAIL missing normal firmware.elf, after switching project config
cleaned common build folder. Fix isolates the diagnostic build directory
in workflow only; no source, PlatformIO config, asset, or oracle changes.
Full ELF audits and final CI passed in [46642982991](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46642982991), commit a0e48e5a1bb5e8b5d7e559a87b2b3ade0508ae13. No new flash required for that P1 docs/CI-only change. User requested continuation in the same branch; P2 changes require their own physical evidence. Issue #484 remains open until merge.



---

<a id="record-9dd2fe6e874fa2aa"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md:1`

# GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS

Same branch agent/esp32-game-complete-script-p1, PR #496 draft.
P1 CYD 7/7 and CI 46642982991 SUCCESS. P2a final physical evidence below; the first P2 failure is preserved for history.
Original PAK identity: cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464.
No original assets added.

## Native closure scope

- EV_REQSTAT/EV_DECSTAT: resource 1 armor or 2 credits, exactly one matched debit, before OR after the first no-back modal. Gate refusal leaves player and script unchanged. Debit field is armor bits 16..23; preserve all other packed fields. Legacy signed credit domain. A second paid execution cannot replay an active continuation.
- Plain WAIT: bounded eligible closure starting after DIALOGNOBACK, optional supported health/credit grant, one WAIT of 1..10000 ms, optional NOTE or MESSAGE, second DIALOGNOBACK, supported state suffix. Existing journal and monotonic continuation timer; no delay() or new worker. Start timing only after successful prefix presentation, block normal input during WAIT. Failed subsequent modal publication retains the already-committed prefix and retries only the unpublished suffix. Existing Sector1 particle path retained.
- Real legacy Player_checkStatusItem/Player_addArmor/CombatEntity armor functions extracted for host oracle. Original PAK fixtures, not a synthetic new script. Historical SHA oracle inverses preserve older byte-level proofs.

| Original map | CRC32 | Event/tile/global | Closure |
|---|---|---|---|
| Sector 2 (3) | f39f0256 | 29/461/67 | state0: dialog0 WAIT1000 NOTE2 dialog3 NEXTSTATE4; state1: REQSTAT5 armor10 DECSTAT6, state targets 617 and 425, NOTE9, dialog10, NEXTSTATE11 |
| Sector 5 (6) | 58fbefae | 26/382/74 | state2: REQSTAT4 credits20, dialog5, DECSTAT6, NEXTSTATE7; state5: dialog12, INCSTAT13 credits20, WAIT500, dialog15, NEXTSTATE16 |
| Junction Destroyed (10) | 04cf8f8a | 44/839/155 | state1: dialog2, INCSTAT3 health100, WAIT300, MESSAGE5, dialog6, NEXTSTATE7 |

Host harness uses real native filter/journal/player, mock rendering/dialog/NOTE leaves and synthetic surrounding target-event positions with original target tiles. Run 46645849580: historical gates and host executable including original P2 fixtures passed; mutant wrong armor field survived because the exact-payment test left zero. Added 15→5 armor case to reject it; rerun required. Further mutants early timer and rejected late debit. No waiver.

## One-flash CYD campaign (validated by P2a retest)

Use the same copied SD and Junction slot01 as P1, from ESP32:
```bash
pio run -c platformio-script-test.ini -e esp32-cyd-script-test -t upload
pio device monitor -b 115200
```
After loading Junction once, existing P1 seven scenarios run, restore their original player/script snapshots, then diagnostic-only code loads Sector2, Sector5, Junction Destroyed directly from verified PAK using resident lifecycle, real spawn and session owners. It yields to the real coordinator during session priming. No exit/SAVE event, no save write, no new checkpoint required. Fresh diagnostic player for each subsequent BSP. No production code path for the test loader.

P2 cases: Sector2 introduction + NOTE/1000ms; armor refusal 9<10; armor15→5 + target-state and note mutations; Sector5 refusal19<20, late debit31→11, refund11→31 after 500ms; Junction Destroyed heal18→30 and 300ms. Compare full player/script snapshots, NOTE length, world/line/topology/automap fingerprints, RNG, audio intent count, PAK lease, framebuffer and NULL media pointers. Original fresh-map snapshots restored in RAM before next map and at terminal. The test is not a continuation of the player's saved campaign and does not restore the initial Junction resident world at the end; reboot required. No manual spatial movement, no byte-for-byte SD audit.

Expected terminal:
```
[GC-SCRIPT-TEST] SUMMARY PASS cases=7/7 ... next=P2
[GC-SCRIPT-P2-CYD] SUMMARY PASS cases=7/7 ... reboot-required
```
Any FAIL (including map-bootstrap or prime) is an unvalidated case; send full serial. Reflash production env to resume real play. The test-only map loader passed on all four maps in the P2a retest.

## Remaining boundaries

Not a general implementation of all 126 WAIT occurrences, GOTO/TRIGGER, XP, arbitrary debit or arbitrary modal flow. Failure dialog uses original map string; legacy separate transient refusal HUD and exact visual ordering of queued messages are not yet fully reproduced. Busy feedback queue may skip cosmetic messages. No actual spatial SELECT route, save roundtrip after mutations, or general CHANGEMAP progression is claimed. No merge before final CI and physical evidence.

## P2 first CYD result — 2026-12-01 14:01 CET (FAIL 6/7, P1 PASS 7/7)

Serial platformio-device-monitor-261201-140125.log SHA256 a42fa05aba9f81d41d6886f8c7056c084d3951802052cc6c7b468124093d1a88. Requested candidate 45b9fedbbc5fd2b72f7e5c25cbf3c4477fe760eb (no embedded Git SHA). All four map bootstraps succeeded, actual sector2 intro 1159ms, sector5 grant 632ms, destroyed heal 472ms; all three exceed requested WAIT minima. Sector2 armor 15→5 and note bytes 53→80, Sector5 credits31→11→31, refused gates intact. P1 exact 7/7. Journal 1256 B, actual released 1272 B on all four maps. No panic or reboot; heartbeat continues through 65s. Final failure: event44 cmd6 opens with PAK lease retained, MESSAGE feedback queued after open, subsequent typewriter present attempts world feedback and fails (ACTIONFEEDBACK FAILED kind5), then probe parks. No final P2 PASS. Sector5 separate audio guard rejects 16 KiB ring (45132 after vs 46080 minimum, 948 B short), no allocator failure. Do not lower reserve on basis of instrumented build.

P2a: modal paint uses direct physical Base like other exclusive modal owners; retains ActionEngine queue until world redraw after dialog close, avoids world decorators during PAK lease. Real dialog C host regression models pending feedback arriving after initial paint, SELECT/close, physical failure propagation. RC12 census now admits exactly two guarded diagnostic NOTE/CHAIN resume calls. Probe logs close status and attempts restored world redraw on failure. No player/stat arithmetic changed. Retested below with the same 14 cases.

## P2a final CYD evidence — 2026-12-01 14:49 CET

Requested test SHA `9f44d5dcc938f225224c913153c127f71e99ef5e` (not embedded in serial); CI [46653046601](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46653046601) SUCCESS, including RC12 census, compiled real dialog touch regression, script host oracle/mutants, four existing firmware profiles and isolated opt-in profile, ELF audits. Serial platformio-device-monitor-261201-144921.log SHA256 cdadb813526a63c66394d3a03f48b82e3ff397f1015f4e8348dcfe0cc7914b79.

| Map | Cases | Witness | Journal release heap8 |
|---|---:|---|---|
| Junction (9) | 7/7 | HP28→40, rollback exact, states0→1→2→3→0, full heal no overflow, STORE, SFX5134 twice | 55364→56636 |
| Sector2 (3) | 3/3 | WAIT1000 elapsed1180ms, armor9 refused, armor15→5, notebook53→80 | 47360→48632 |
| Sector5 (6) | 3/3 | credits19 refused, 31→11→31, WAIT500 elapsed631ms | 60260→61532 |
| Junction Destroyed (10) | 1/1 | HP18→30, WAIT300 elapsed471ms, MESSAGE queued during second modal, FASTFORWARD, CLOSE input3 packOpen0, suffix state2 | 52452→53724 |

Every release recovered 1272 B for 1256 B journal (16 B allocator overhead), no active transaction or topology allocation at teardown. Exact RNG checked per case. Final summary PASS 7/7 after initial P1 PASS 7/7, input intentionally parked; heartbeat continued through 57255ms, heap8 53724 / largest34804 stable. No ACTIONFEEDBACK FAILED, panic or watchdog in log. 160x120 RGB565 38400 B, shapeData/mediaTexels NULL, no PSRAM. All three waits include scheduling/render overhead, not precision timing benchmarks. Queue survived sufficiently for successful dialog close/world redraw; no separate visual text-integrity witness. Sector5 SFX-only ring rejected again (61532→45132 vs required46080, deficit948 B; cleanup back to61532). No reserve lowered; this is a separate audio issue to test in normal build, not a script failure. Zero underruns reported by active audio streams, but Sector5 playback not established. No actual spatial SELECT, save-file hash comparison, V11 disk roundtrip or whole-campaign completion claimed. Diagnostic restores per-map RAM snapshots, not the initial Junction world; reboot/reflash normal required.

Post-test validation commit is docs-only. Main observed at 9f49f46378ffc0c9b4e347013c08c1a66bd3567e (END-MISSION-UI merged); a separate integration commit, if made, is not the identical tested firmware and needs its own CI and grouped regression. No merge to main authorized.



---

<a id="record-6117ef4db1ea74d1"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P2_RUNNER_PENDING_CYD.md:1`

# P1/P2-R — original modal and resource transactions in common runner (CI/CYD pending)

PR #496, branch agent/esp32-game-complete-script-p1, main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29. P3e-R accepted 922c721b9305c3f5a5bfd638f891fd1deb39ddae. Four independent fresh resident map leases (Junction9, Sector2 map3, Sector5 map6, destroyed Junction10), fourteen original sequential subcases, grouped to retain the notebook/state dependencies. Reuse P1/P2 original doctor/store and gate/WAIT oracles, fresh 30 HP rather than user checkpoint, seed 18 HP only in RAM, real modal SELECT/close, real WAIT service and real world redraw, original descriptor/packed mutation checks, exact player/script/world/RNG rollback and owner handback. No spatial SELECT, real audio consumer, save, portal or general script execution. Audio intents verified, not playback; P3f-R remains separate. Temporary heap snapshot, no duplicate large BSS, RC12 adds only two test-only callsites per NOTE/resume/rollback, production raw leaves unchanged. Strict report and synthetic mutants. No local Xtensa compile.

Test profile esp32-cyd-test-runner-inverted: POWERON_RESET, SCRIPTS DIALOG isolated first (4 map cases, 14 subcases), FULL twice (63 each), expected130/130. --first-suite scripts_dialog --require-suite scripts_dialog --min-full 2. Inspect 42 subcases, three real WAIT minima per sweep 1000/500/300ms, and owner handback. No merge.

## Physical PASS — 2026-12-03

Candidate `f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c`, CI [46993019317](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46993019317) SUCCESS. Serial `platformio-device-monitor-261203-004450.log`: 816996 bytes, 6731 split lines, SHA256 d3891271f02d34b603c60881a2fc7613084b8aa0c800423fc3e85ea59be7733b. One POWERON_RESET, inverted profile and exact embedded SHA; isolated SCRIPTS DIALOG 4/4, FULL 63/63 three times (193/193, 0 FAIL/SKIP/UNSAFE). 56 modal subcases: Junction28, Sector2 12, Sector5 12, destroyed Junction4. Sixteen modal snapshots1864B transient and journal releases1272B each. Every modal suite reports exact player/script/world/RNG and immutable=1. WAIT durations 1155/1155/1154/1154 ms (minimum1000), 638/636/637/635 (minimum500), 462/460/461/460 (minimum300). Sampled run minima heap56408/56216/56216/56216, largest36852 each, stack2396/2124/2076/2012. Idle114328->114128 after first SD transaction (192 exact cleanups, one 200B delta), no cumulative loss. MAPFLASH erase/write zero, no hardware panic/reboot. Audio intents silent only, not a consumer or DAC witness. No spatial SELECT, no user checkpoint or bytewise save proof. Evidence independently counted from full Serial capture; repository Python report not executed locally in this environment. Docs-only acceptance; next P3f-R requires separate bounded audio ownership. Main unchanged.



---

<a id="record-cb4b76e721834811"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3A_PENDING.md:1`

# GAME-COMPLETE-SCRIPT P3a — control-flow corpus admission (host-only, pending original PAK)

PR #496, same agent branch; integrated main 36501ca1f103b6321869b2eae2bdb327bea6490a, starting head a430d89d42bf551202120165e916c6fa50345247. P2a 14/14 physical PASS on previous candidate, integration CI 46661388251 SUCCESS. No new firmware test or production opcode admission here.

## Verified baseline

Historical [A0 original corpus](https://github.com/Kharn27/DoomRPG-RE/blob/a43345fd6c92d409d24b1866b7f4a9da1138d4dd/ESP32/GAME_COMPLETE_A0_VERIFIED_CORPUS.md): 241 entries, 13 BSP, 906 events, 3102 commands. Sector7 15 GOTO, Reactor 45 GOTO and one ACTIVE_PORTAL; Sector6 two TRIGGER, also present in Sector7 (exact count pending). Reactor event23 CHANGEMAP/OPENLINE is separately tracked by #381. The previous PAK attachment was not available to the current session; do not infer missing operands or claim runtime reachability from the report.

## Legacy contracts (src/Game.c, src/DoomCanvas.c)

* GOTO(1) decodes x/y/angle bytes and sets tile-center destination, both angles, and view offset using the existing sin/cos (not the new angle). Marks isUpdateView and sets movement flags EXIT=240/ENTER=15. DoomCanvas_updateView subsequently completes movement; finishMovement executes destination tile using 15|0x400|facing, refreshes facing, uncovers automap, touches destination and advances turn. Because GOTO writes both angles immediately, finishRotation is not automatically induced solely by GOTO. Native view + dispatch basis + movement/turn ownership need an explicit proof; do not model as an ordinary cardinal input or manufacture a source EXIT. The source event filter is frozen for the current pass. Verify the actual GOTO/WAIT chains and pause ordering before admission.
* TRIGGER(3) calls Game_executeTile at x*64,y*64, flags=0x100, from offset zero, with the current state/key filter of the target; no walk or collision. Missing/no-eligible target logs warning but the outer opcode returns true. Nested state and removal updates can affect subsequent calls; an outer filter remains frozen. Nested modal/WAIT uses shared legacy saveTileEvent fields and must be traced, not guessed. Require bounded total work/depth, cycle rejection, preflight of all effects and exact reverse rollback; no unrestricted recursive dispatcher.
* ACTIVE_PORTAL(38) sets active, clears spawnMonster, consumes one randNextInt low-byte modulo 3 and marks up to two type12/subtype4 entities (info bit 0x40000) in source entity order. Game_monsterAI calls Game_updateSpawnPortals before active monster iteration. It checks living spawned monster, decrements countdown, chooses from eligible inactive monsters using (rand &4095)%count, attempts original placement/visibility, then sets countdown 1+(rand&3). Actual topology, RNG, persistence, combat/turn and rendering ownership need separate witnesses. Activation alone is not functional parity. Existing V11 layout must not silently lose live portal state.

## Reproducible extraction

From repository root, no flash:

    python ESP32/tools/game_complete_script_p3_inventory.py --self-test
    python ESP32/tools/game_complete_script_p3_inventory.py --pak /path/to/DoomRPG-ESP32.pak --output p3-witnesses.json

The tool requires the exact original SHA256, validates every PAK entry CRC, the thirteen original BSP CRC/count tuples, sorted tile events and complete unique command linkage. Output includes each source event and complete command window, destination event and static filter matrix (states 0..15 and representative highest-priority keys), GOTO coordinates/angles and initial portal definition candidates in sprite-then-line order. No string payloads copied, output file must not already exist. Static matrices ignore removed bits and mutations and do not simulate actual event continuation. The report stays local; no original assets committed.

Local Python synthetic tests PASS; CI gate added. Original PAK report and production implementation pending. No firmware modification, no new CYD flash requested for this preparation.

## P3a actual original corpus verified — 1 December 2026

User supplied the PAK at the branch root, immutable source commit `465333b0753462dfb36438e8a45e19a2450d6d24`, blob `c82d8549127ff56c65573852133f7357b0358b57`, 2457398 B. The connector cannot decode binary blobs directly; isolated GitHub Actions job [142764390947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46681613220/job/142764390947) on `dfc93c230c6fd69789abd953d0114ddb23d51aff` verified the exact SHA256 and all 241 CRCs, all 13 BSPs and exact opcode witnesses. No further user upload needed. Preserve original commit for recovery; **remove the PAK from the PR tree before any merge**, keep any original asset distribution separate from main. Job logs contain numeric witness metadata only.

| Map | GOTO | TRIGGER | ACTIVE_PORTAL | Real source events |
|---|---:|---:|---:|---|
| Sector6 | 0 | 2 | 0 | 36/292 cmd24 and 37/293 cmd0 both target event4/tile116 (20 commands, dialogs/WAIT/shake/particles/audio/sprite changes/state) |
| Sector7 | 15 | 1 | 0 | GOTO event1/tile53 (14), event62/tile882 (1); TRIGGER event15/tile207 cmd19 -> event0/tile41 (60 commands, SHOW/HIDE and state) |
| Reactor | 45 | 0 | 1 | GOTO events1/tile143 (22),30/tile688 (1),37/tile958 (22); ACTIVE_PORTAL event18/tile622 cmd18, original portal sprites89 and164, definition131 |

All GOTO angles cardinal: Sector7 128, Reactor 64. Most GOTO destinations have no tile event; the final destinations can have substantial continuations. Sector7 event1 cmd26 and cmd27 are adjacent without a WAIT: last destination supersedes prior unpublished destination. Reactor event18 portal is preceded by multiple WAIT/sound/shake/HIDE commands and followed by another modal then NEXTSTATE. It is not safe to activate only one isolated opcode and claim campaign parity.

P3b introduces pure operand intent leaves and a compiled host oracle extracting actual legacy cases plus movement flags/facing helpers. Actual 60/3/1 operands sourced on CI from verified PAK, four old cardinal bases per GOTO, original adjacent pair, nested call success/no-event, 256 RNG byte variants for activation and first-two entity marker ordering. No stateful executor/dispatch admission yet. CI result pending at commit creation; no new firmware flash. The native leaf is deliberately not a gameplay implementation; portal persistence and spawn loop still absent, TRIGGER shared pause ownership and long transaction budget still open.



---

<a id="record-e10aed054786d5d6"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3C_CYD_PASS.md:1`

# GAME-COMPLETE-SCRIPT P3c — CYD PASS (2026-12-02)

Candidate `71e290827c2b46095032aa99ff20a874f48e6a76`, branch `agent/esp32-game-complete-script-p1`, draft PR #496; base main `36501ca1f103b6321869b2eae2bdb327bea6490a`.
User log `platformio-device-monitor-261202-105207.log`, SHA256 `3ab998a05dfff4fd1bd81bca77ccced1e1ddd7a243e1125073b4480c6cf65466`.
Explicit esp32-cyd-script-test profile, slot01 Junction V11, classic CYD 240 MHz/4 MB/no PSRAM. All three terminal summaries PASS: P1 7/7, P2 7/7, P3c 3/3 maps (9 scenarios).

| Map | CRC | Arena bytes / FNV | Commands | Pauses |
|---|---|---|---:|---:|
| Sector6 | 867c5466 | see serial MAPRT | 23+22 | 7+7 |
| Sector7 | 2ab2d682 | 17400 / cec370dd | 81+29+12 | 1+13+4 |
| Reactor | 982c391d | 13179 / 1dfcf8c7 | 55+10+46+21 | 25+2+22+7 |

299 commands, 88 pause/resume boundaries, 236 B caller-owned cursor on Xtensa, 67 actual packed removed bits in Sector7, exact script snapshot restoration for every scenario, 60 GOTO/3 TRIGGER/1 ACTIVE_PORTAL operands verified. No actual gameplay effects dispatched by P3c. P1/P2 real effects retain exact rollback and RNG. Journal 1256 B, heap recovery 1272 B on all four releases. Sector5 audio guard unchanged: 45124 B after tentative ring vs 46080 B minimum, deficit 956 B, freed. Final parked heap8 112688 B / largest86004 B stable at 38681 and 43682 ms; no panic/reset after initial power-on, shapeData/mediaTexels NULL in active sessions. Save test does not write checkpoint.

Host original-corpus oracle job 142799897385 PASS, full CI 46691499414 FAIL at RC9 source-wide coordinator census because the diagnostic TU acquired a second reset callsite. This is not a hardware failure; correct the probe through a shared reset helper without relaxing RC9. P3c is hardware-pass, not merge-ready. PAK stays on branch; final merge must exclude binary ancestry. Next: actual settled player view/dispatch orientation GOTO transaction, then publication/arrival and script routing, portal spawn/persistence remain open.



---

<a id="record-de611ed5cc8bfc2f"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3C_RUNNER_PENDING_CYD.md:1`

# P3c-R — original script cursor migration (pending CI/CYD)

Same draft PR #496 / agent/esp32-game-complete-script-p1, main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29. P3g-R physical acceptance documented at dc280757639b0c1eca93c19fa18982634129f91e. Add scripts_cursor three runtime-only cases maps7/8/12, common SD fixture original CRC/arena, exclusive mutable script owner, share actual P3c nested/cinematic oracle with historical standalone campaign. Real cursor/filter/remove bits, nine scenarios: three nested, six cinematic. 60 GOTO, three TRIGGER, one portal in original census. Modeled outcomes only, no real dialogue/WAIT duration/teleport/portal, no gameplay session, no SAVE. Exact snapshot rollback per scenario plus fingerprint/arena check and clean owner release. Strict report validates ordered corpus, nested and cinematic records and summary; adversarial report TNR. No production changes. P3d actual pose and P3e LCD preview remain separate, not claimed by this suite. No local Xtensa compile.

Test profile esp32-cyd-test-runner-inverted: cold SCRIPTS CURSOR first, then FULL twice. Registry 55 cases, expected 113/113 (3+55+55), --first-suite scripts_cursor --require-suite scripts_cursor --min-full 2. CI/CYD pending. Monitor stack HWM, no relaxation of memory guards. No merge.

## Physical PASS — 2026-12-02

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3C_RUNNER_PENDING_CYD.md). Tested 78842bb5578104a97f0bdcdb05227401995bcfb2, CI [46975765867](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46975765867) SUCCESS. Single inverted boot: two isolated cursor 3/3, two FULL 55/55 = 116/116 PASS, 0 FAIL/SKIP/UNSAFE. Four exact repetitions of nine original scenarios, cursor236B, census60 GOTO/3 TRIGGER/1 PORTAL; nested67 removed bits, exact rollback. Cold cursor heap97200 largest65524 stack5228, full sampled min62300 largest49140 stack1836. Idle115256->115056 (one SD transaction200B), 115 exact cleanups. Runner idle delta -432B vs P3g-R; no cumulative loss. Effects modeled, no real arrivals/WAIT duration/portal/audio claim. No MAPFLASH writes. Main unchanged.

Serial platformio-device-monitor-261202-225715.log, 305951 bytes, 2633 splitlines, SHA256 6a111e6b2644977cfea266ed9429786e616ec3d17569af536a1b5d0124a7d366. Each pass: nested commands23/22/81, pauses7/7/1, removed0/0/67. Flow tiles53/882/143/688/958/622: commands29/12/55/10/46/21, pauses13/4/25/2/22/7, replacements1/0/0/0/0/0. Total299 commands and88 pauses per sweep. 36 scenarios, 12 case cleanups exact, no legacy shapeData/mediaTexels in live sessions. Catalogue26 runtime26 rollback22 save20 session4 turn2 entry2 sprite2 cursor12. Documentation only after test.



---

<a id="record-91bec6e7eed9c345"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3D_CYD_PASS.md:1`

# GAME-COMPLETE-SCRIPT P3d — settled GOTO pose: CYD PASS (2026-12-02)

PR #496 (draft), branch agent/esp32-game-complete-script-p1, base main 36501ca1f103b6321869b2eae2bdb327bea6490a. Tested candidate 26a6eadb11be4a696b269e6d9940bc02a73e2fae; push CI 46855982593 and PR CI 46855994030 both SUCCESS, including RC9 coordinator census. Original PAK oracle and cursor/pose host job PASS. No local build claimed.

Physical classic CYD, ESP32-D0WD-V3, 240MHz, 4MiB flash, PSRAM 0, logical framebuffer 160x120/38400 B, profile esp32-cyd-script-test (platformio-script-test.ini). Serial platformio-device-monitor-261202-112956.log SHA256 da645d4163d6bc470005c5e4e4575dff7a6272765080bc5fac500c92a046f9e3. Junction slot01 read, test campaign saveFileIO=none. P1 7/7, P2 7/7, P3c 9/9 on maps 7/8/12 (299 cursor commands, 88 pause boundaries, 67 removed bits, exact packed rollback). P3d:
```
[GC-SCRIPT-P3D] PASS map=8 goto=15 rollback=15 rejected=75 txBytes=176 script=exact settledPose=real render=no arrival=no
[GC-SCRIPT-P3D] PASS map=12 goto=45 rollback=45 rejected=225 txBytes=176 script=exact settledPose=real render=no arrival=no
[GC-SCRIPT-P3D] SUMMARY PASS maps=2/2 pose=real effects=arrival-deferred saveFileIO=none
```
60 actual operands, 60 exact pose/turn owner rollbacks, 300 rejection checks; adjacent replacement also asserted. No world session or actual rendering/arrival in P3d; explicit header fixture, not general GOTO execution. No claim of same-map ABA protection. Sector7/Reactor runtime identity verified; Reactor CRC982c391d arena13179 FNV1dfcf8c7. Four journal releases recover 1272 B each, P2 final heap8 53716. Sector5 audio guard remains intact (61524 before, 45124 tentative, minimum46080, deficit956 B). Final teardown heap8 112688 largest86004 stable on five ALIVE lines from 44761 to 64765 ms. Single power-on reset, no panic/backtrace, shapeData/mediaTexels NULL in resident sessions. MAPFLASH reuse without erase/write. Menu audio one gapOver90us; Sector2 midpoint ring max publish gap551ms with zero underrun; no blanket audio timing PASS. No save mutation reported; no bytewise file comparison claimed.

Next: real resident GOTO presentation, then destination ENTER/automap/facing/touch/turn ownership and actual WAIT cadence, without ordinary MOVE/source EXIT. Keep unsupported chains fail closed. TRIGGER and portal effects not yet integrated. Issue #500 common runner separate. Original PAK dev-only on branch, remove from final PR tree and keep original binary out of main ancestry (squash/clean integration). No merge.



---

<a id="record-4e81dcad8f86da54"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3D_RUNNER_PENDING_CYD.md:1`

# P3d-R — settled GOTO transactions in common runner (pending CI/CYD)

Same draft PR #496 / agent/esp32-game-complete-script-p1, main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29. P3c-R physical acceptance f4ed4e041ff89e890e53297451eff1a3709e94bf. Share cursor runtime/script fixture context (no duplicate static fixture), two new runtime-only cases scripts_pose maps8/12. Reuse P3d original oracle: header-derived explicit player view and orientation fixture, 15+45 source GOTO operands, exact before/after commit and rollback, five reject checks per operand (300 total), adjacent replacement Sector7, unchanged script snapshot, immutable arena, clean owners. No gameplay session, rendering, destination arrival, WAIT timing, SAVE or audio. Do not claim general GOTO execution or same-map ABA protection. Strict host report and negative mutants; strengthen cursor report to exact physical pauses13/4/25/2/22/7 and cursor236B. Production ELF forbidden test symbols extended. No local Xtensa compile.

Test profile esp32-cyd-test-runner-inverted: POWERON_RESET, SCRIPTS POSE first, then FULL twice. Registry 57 cases; expected 116/116=2+57+57, --first-suite scripts_pose --require-suite scripts_pose --require-suite scripts_cursor --min-full 2. CI/CYD pending. Monitor stack minimum (previous1836B) and runner idle RAM; no guards relaxed. No merge.

## Physical PASS — 2026-12-02

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3D_RUNNER_PENDING_CYD.md). Tested 04ad6e529f06eee4d8422e42393266985f4d1fba, CI [46982614711](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46982614711) SUCCESS. One inverted boot, isolated pose 2/2 twice and FULL57/57 twice = 118/118 PASS, 0 FAIL/SKIP/UNSAFE. 240 actual GOTO operand transactions/rollbacks, 1200 rejection checks, 4 adjacent replacement checks. Transaction176B. Cold pose heap97700 largest65524 stack5212; full sampled min62252 largest49140 stack2124. Idle115208->115008, 117 exact cleanups and one first SD transaction200B; idle delta -48B vs P3c-R. No arrival/render/WAIT/audio proof from pose suite. No cumulative loss, main unchanged.

Serial platformio-device-monitor-261202-232336.log, 307998 bytes, 2649 splitlines, SHA256 52c03582d9fdd2c703dfa98bb03e0270e87b027bb0435dc10409e0c55ab78e07. Sector7 15/15/75 and Reactor45/45/225 per sweep, all immutable/script exact, viewIdle=1 turnIdle=1. Cold cases226/196 ms. Catalogue26 runtime26 rollback22 save20 session4 turn2 entry2 sprite2 cursor6 pose8. One power-on reset, no panic. No code change in acceptance commit.



---

<a id="record-01d65dd52f41e8ff"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3E_PENDING_CYD.md:1`

# GAME-COMPLETE-SCRIPT P3e — resident GOTO LCD witness (candidate)

P3d hardware PASS in MILESTONE_GAME_COMPLETE_SCRIPT_P3D_CYD_PASS.md. Same branch/PR #496; main unchanged. Preserve all earlier campaigns. P3e is a bounded real-session renderer integration probe, not general script execution: reuse P2 resident lifecycle and session prime for Sector7 and Reactor. No synthetic spawn override on fresh-map admission failure.

After P3d PASS, independently stage original GOTO operands on the real settled player/dispatcher, render actual LCD using the dynamic-line ambient facade, classify target ENTER with tile event gate/current script state/actual player keys/frozen native filter, roll back pose, render the original pose again. The sole adjacent source pair Sector7 global86/87 is coalesced before publication (no frame for canceled destination). Expect 60 raw operands, 59 presented destinations (14/45), three target event descriptors per map, at least one changed viewport per map. Each case takes three actual LCD presentations (before/destination/restored). Snapshot player/script and check world FNVs/RNG unchanged; ambient preview intentionally suppresses automap/activation publication. Compare exact pose and orientation owners, not unconditional time-dependent pixel parity. No turn, pickup, arrival execution, source EXIT, normal MOVE or synthetic effects. Real GOTO interpreter routing, WAIT choreography, arrival side effects and portal remain pending.

Use same test config, Junction slot01 spare SD, automatic P1/P2/P3c/P3d/P3e. Input blocked during test; one case per loop; 20s session-prime deadline; failure parks after best-effort reset. No save writes. Terminal cleanup and stable ALIVE heap required. Expected:
[GC-SCRIPT-P3E] PASS map=8 raw=15 destinations=14 replaced=1 targetEvents=3 ...
[GC-SCRIPT-P3E] PASS map=12 raw=45 destinations=45 replaced=0 targetEvents=3 ...
[GC-SCRIPT-P3E] SUMMARY PASS maps=2/2 reason=all-original-destinations ...
CI and CYD pending; no local build claimed. Fresh admission, original destination geometry, real LCD/owner invariants must be proven, not assumed.

Exact target event IDs from the independent original corpus: Sector7 0/65/1, Reactor 30/37/2, every other destination no descriptor. Arrival masks 0x8000040f/0x1000040f respectively. Fail summary includes scan cursor and completed counts. This checks native filtering against the real current fresh fixture state, not the dynamically evolving source cutscene.

## P3e physical attempt 1 — FAIL, 2026-12-02

Candidate `f2175e6f18a5adb73fd01bbc647e72ebee332af2`. Serial `platformio-device-monitor-261202-114059.log`: P1 7/7, P2 7/7, P3c 3/3 maps and P3d 2/2 maps (60 GOTO, 300 rejection checks) all PASS again. Sector7 BSP CRC 2ab2d682, immutable arena 17400 B/FNV cec370dd loaded. Fresh spawn admission stops on original EV_CHANGESPRITE (34) offset 3; P3e 0/2, cursor/raw/destinations=0. No preview render was tested. Teardown heap8 112664 largest86004 stable on two ALIVE; one initial boot, no panic. Sector5 audio guard unchanged (45100 tentative / 46080 minimum, deficit 980 B, released). No SAVE called. Push CI 46862839931 and PR CI 46862852221 FAIL; original PAK witness job on push SUCCESS; RC11 source-wide census rejected the new diagnostic ambient caller.

## P3e retry — explicit pre-entry header fixture (pending)

Correction is diagnostic-only: fresh production spawn admission remains fail-closed. P2 uses the unchanged real initial/rotation/facing routes. P3e explicitly uses the original header pose (no override), real resident lifecycle and real native session; does not execute initial/rotation events on either map. Requires Sector7 pure admission to report the exact original rejection 34/3 before settling only view/HUD semantics, and verifies packed scripts and world fingerprints remain unchanged across fixture setup. Reactor pure admission must be valid or opcode-deferred. This is intentionally a pre-entry world, not a post-entry gameplay snapshot: it supersedes the earlier requirement to reuse full fresh-map event admission for this isolated LCD proof. No skipped event is marked executed or removed, and no production guard is bypassed. Native EV_CHANGESPRITE effects, topology/visual replacement and persistence remain a separate required gameplay boundary before live GOTO. RC11 preserves the exact raw and production census, adding one explicitly guard-checked test-only p3ePaint caller. Same 60/59/6 target witnesses and P1/P2/P3c/P3d regression campaign. New CI and hardware pending; no local firmware compile.

## P3e-b physical PASS — 2026-12-02

Candidate associated with `1a0d349ec584904701ef2e4424fb3c1857bc26ad`, push CI [46864568233](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46864568233) and PR [46864578606](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46864578606) both SUCCESS (including original PAK witness, RC11). Serial platformio-device-monitor-261202-121143.log, 270309 B, 1875 splitlines, SHA256 603c3c8324c8e43c258db0dfcc68e1f83c9a3fa6497cf081aa17970f45ae1780. P1/P2 7/7 each; P3c 3/3 maps and P3d 2/2 (60 raw, 300 reject) PASS. Sector7 header tile764 angle0 admission6 opcode34 offset3; Reactor header tile229 angle192 admission10 opcode0 offset0. Both explicitly pre-entry, original spawn/rotation scripts not executed. Sector7 15 raw / 14 presentations / 1 replacement / 3 arrival classifications / 14 changed views; Reactor 45/45/0/3/45. Per-map exact rollback and owner/RNG checks; 177 total LCD presentations in triples. Final SUMMARY PASS maps=2/2 reports only last-map counters (raw45 destinations45), not aggregate; per-map rows are authoritative. No real ENTER/turn/trigger/portal effects or full cutscene parity. No SAVE called; no source EXIT manufactured. Main unchanged. RES60 P65b shared static BSP evidence reviewed in PR #496 comment 7343153131, no need to re-explore all maps.

Audio user reports only Junction music and healing SFX. Serial confirms two 5134 START/END (11466 output frames each), while sight intents seq4/5/6 (5071/5125/5087) are published without matching SFXGEN START, handoffDiscarded increases from 1 to 4, sfxPlayedTrack=0 on the unassigned SFX-only tracks; Sector2 midpoint-only final 21797 samples all128. No queue overflow or playback drop counters, because intents were discarded at owner startup/handoff. Sector5 separate post-ring guard refuses 45100 B vs 46080 B minimum, deficit980 B, ring released. Cursor-only GOTO test deliberately does not dispatch scripted PLAYSOUND. Neither silence nor sight sound correctness is a P3e assertion. Treat first-sight startup loss as a distinct next boundary, no relaxing RAM guard. Post-test documentation only in this commit.



---

<a id="record-ef346fc8bb53131d"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3E_RUNNER_PENDING_CYD.md:1`

# P3e-R — common live LCD preview runner (CI/CYD pending)

PR #496, branch agent/esp32-game-complete-script-p1, main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29. P3d-R accepted 15ac71f4bff72f58f4574bc0dd4340cd5e2d5676. Two cases maps8/12 use common CydTestLive true header entry, unlike old pre-entry P3e-b (P3g/P3h now validated). Reuse original P3e arrival classifier, exact pose and ambient paint checks; one destination per cooperative step, coalesce Sector7 original global86/87, three LCD presentations per destination; real player/turn rollback, exact player/script snapshots and four world FNVs plus process RNG, immutable runtime, no legacy arrays. Bounded transient heap snapshot to avoid extra large stack/static baseline; release before common session cleanup. No audio service, WAIT timing, arrival execution, source EXIT, movement, portal, save, full cutscene claim. RC11 source census extends exactly one guarded diagnostic owner, production/raw leaves unchanged; ELF exclusion extended. Strict report validates per-frame target, tile, masks, order, replacement, counts, presentation witnesses and negative mutants. No local Xtensa compile.

Test esp32-cyd-test-runner-inverted: POWERON_RESET, SCRIPTS PREVIEW isolated first (2 cases), FULL twice (59 each), expected120/120; 177 LCD presentations per preview suite, 531 total. --first-suite scripts_preview --require-suite scripts_preview --min-full 2. Watch stack/heap; no relaxed guards. No merge.

## Physical PASS — 2026-12-03

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3E_RUNNER_PENDING_CYD.md). Tested 05aea29f7edafc9adcbaf32f0d40a9a8b13b0116, CI [46985628200](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46985628200) SUCCESS. One inverted boot, isolated preview2/2 then FULL59/59 twice =120/120 PASS, 0 FAIL/SKIP/UNSAFE. Real header entry Sector7/Reactor, 180 raw GOTO,177 destinations,531 LCD presentations,18 classified arrival descriptors,177 exact pose rollbacks. Each map all destination views changed; no arrival executed. Snapshot1316B transient. Heap initial114760 final114560, sampled min60676 largest49140 stack2124;119 exact cleanups and first SD transaction200B. Idle delta -448B vs P3d-R. MAPFLASH erase/write zero. No audio service or save proof beyond isolated save suite. Main unchanged.

Serial platformio-device-monitor-261203-000839.log, 435631 bytes, 3511 splitlines, SHA256 acee0378bf04586f4f892fbcecda9d7cd88394f50fe2bf9e3fba9799df346952. Map8 15/14/1 replacement/3 targets/42 LCD each; map12 45/45/0/3/135. Target eligibility map8 0/12/29 and map12 0/46/14 on real entry baseline. Cold cases8779/14634ms, warm8579/14653 and8467/14591ms. Cold min60676 stack2492; full min60952 stack2172/2124. No pixel equality required for animated Reactor restoration. Catalogue26 runtime26 rollback22 save20 session4 turn2 entry2 sprite2 cursor6 pose4 preview6. No panic or reboot. Post-test commit docs only.



---

<a id="record-ff6eeceabcc823d0"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3F_PENDING_CYD.md:1`

# GAME-COMPLETE-SCRIPT P3f — first-sight audio transport startup ordering (candidate)

P3e-b physical PASS recorded in MILESTONE_GAME_COMPLETE_SCRIPT_P3E_PENDING_CYD.md; docs-only commit 5ae29bbe54908100319f45268ff280aaa9710c70. Same #496 branch, no merge. User hears Junction music and only two heal cues. Root cause verified by code and serial: service publishes first sight before begin() purges old-track FIFO; later kPlay cannot consume those records. Junction Destroyed test may also finish before clock preflight completes. Fix only ambience producer order: inactive reset and muted ordinal adoption preserved; audible sight/idle runs at kPlay immediately before mixPendingSfx; post-frame pump already kPlay-gated. Keep existing queue purge, clock, SD ownership, ring and heap guard, no new production BSS, no main.cpp change. Separate Sector5 reserve rejection remains; not an audio PASS there.

Test-only P3f gate on original map3,10,8 initial activation: allow 4000ms of ordinary cooperative main-loop service (no blocking delay, no fake intent, input blocked); audit positive ACK delta and zero discard/drop/gap/overflow with empty pending FIFO before baseline of existing script case. Require SOUND ON. Inspect actual SFXGEN START/END and DAC non-midpoint evidence for each sight from Serial, user listening is the physical check; ACK alone is not playback completion. Variant IDs may differ due to private audio RNG. No gate on maps6/12, no guard reduction. P3e final aggregate corrected to raw60/destinations59/targetEvents6/presentations177, preserve per-map guards. Existing P1/P2/P3c/P3d/P3e cases remain. Run same config, Junction slot01, automatic park; no SAVE. Host source-order guard in existing audio_sfx_only_host.py. CI/CYD pending; no local Xtensa build claimed. Scope: actual first-sight audio production bug and diagnostic scheduling, not EV_CHANGESPRITE or live GOTO arrival/WAIT cutscene. Those remain next script milestones.

## Physical PASS — 2026-12-02

Candidate `c58eedb40192892efffc51036977516c0d5c594e`, Serial platformio-device-monitor-261202-124738.log (274521 B / 1895 lines / SHA256 1d4c565ecf731e8297579caa50741dde8a6b44cf2c1747e10a47447773dc0207). P1/P2 7/7 each; P3c 3/3, P3d 2/2; P3e aggregate 60/59/6/177 exact. P3f audio ACK gates 3/3 (4001/4000/4003 ms), real SFXGEN START/END map3 5071 32193 output frames and DAC non128 25454; map10 5125 27783 / 25887; map8 5087 14112 / 10126. Two 5134 heal cues still mix. Final consumed=5, handoffDiscarded=1 (initial LOAD STOP_ALL only), overflow/gap/drop/pending=0; all actual audio streams zero underruns/recoveries. Sector5 heap guard 45068/46080 deficit1012 B (32 B test BSS relative to P3e-b), ring released; its FAIL-HEAP report repeats the previous track's counters and is not new DAC evidence. Four terminal ALIVE heap8=108268 largest86004, no crash, save writes absent, shapeData/mediaTexels=NULL in session READY. No claim of speaker-level listening result (user supplied log only). P3f material scope PASS. Both CI runs [push 46869724873](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46869724873) and [PR 46869734734](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46869734734) failed at stale exact-source mixer guard in audio_sfx_p1_pcm_overlay_host.py line32; P3f source order oracle and original PAK witness job passed. No CI build reached. Correct the existing host guard without changing tested audio firmware. This commit is documentation-only; main unchanged.



---

<a id="record-7ca8738051b6d431"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3F_RUNNER_PENDING_CYD.md:1`

# P3f-R — common runner, bounded physical audio owner (candidate)

PR #496, branch agent/esp32-game-complete-script-p1; P1/P2-R material acceptance 9fdf264baa12e81363990f43ac6fb328feb758db. Separate SCRIPTS AUDIO suite: Sector2, destroyed Junction, Sector7 historical sight cues (5070/5071,5125,5087), Junction real seven doctor/store cases and both committed 5134 cues, Sector5 actual reserve admission decision. Reuse existing single main-task SD/ADPCM/midpoint ring, timer and remote IRQ; no background audio task/duplicate ring. Diagnostic-only view samples actual mixer completions, intent ACK/drop/gap/overflow/handoff, ISR read/write cursors/non-midpoint, underruns/recoveries and exact original pre/post admission thresholds. Completion fence waits for ISR to consume published window after final mix. On music track non-midpoint evidence includes music; it does not isolate a cue on the analog speaker. On SFX-only map the non-midpoint evidence is not music. No claim of listening or exhaustive audio gameplay. Teardown invokes existing close/IRQ handback before releasing resident map, verifies idle including DAC disabled, and global idle guard. Snapshot reuse only on doctor map, no modal baseline on sight maps. Actual admission may expose a new Sector7 reserve failure on runner; do not lower any guard or report silent admission as sight PASS. Sector5 only proves correct admission/refusal, not playback of a real cue; never waive 61440/24576 pre or 46080/16384 post. Host report mutants check false ACK-only, missing drain, missing ownership, wrong cue, loss, reserve. Production diagnostics compiled out and CI ELF symbols checked. No local Xtensa compile.

Protocol: inverted profile, POWERON_RESET, SCRIPTS AUDIO isolated first 5/5, FULL 68/68 twice, 141/141 expected. Keep user SD saves isolated. Capture full Serial; use cyd_test_report.py --first-suite scripts_audio --require-suite scripts_audio --require-suite scripts_dialog --min-full 2. Listen for actual sight/doctor sounds if possible; raw log SFXGEN START/END and ENTRANCEMUSIC SIGNAL/FINAL separately checked. CI and CYD pending. Main unchanged.

Review: reader fence is re-captured on every new published sequence even when a short cue mixes completely within one service visit. Final teardown rechecks transport counters and reports session-local heap before/after releasing audio and temporary doctor snapshot; global runner memory guard remains unchanged. Exact deltas must be reviewed from physical captures, not inferred from owner flags.

## Physical failure analysis and P3f-Ra candidate — 2026-12-03

Serial platformio-device-monitor-261203-103007.log (410925 bytes, 3260 split lines, SHA256 b6d902cf3376fc7df5c198bcc2daccfc533b6860e1b3fb2bb3c3e4e1062816df) embeds 9bf526f177e57c33c09145b159fa48712c22a8fc, unavailable via GitHub commit lookup at analysis time (422). Do not certify it as the PR HEAD. Inverted cold 4/5 then FULL 67/68, 71/73, 2 FAIL solely Sector7 audio preflight, 0 SKIP/UNSAFE. Sector7 preHeap 61356/60708 vs required 61440; Sector5 58892/58704 correctly refused. Sector2 5071/5070, destroyed Junction 5125 twice, doctor 5134 twice per run all fully mixed and reader fence crossed, zero observed losses/underruns. Minimum heap 47232, largest 24564, stack 2156. Cleanup 70 exact, one -28, one -444, one -200; idle 114136->113464. Need repeated runs to characterize retained deltas; no leak conclusion. No final acceptance.

P3f-Ra starts from verified PR HEAD d8a6879d65c83d651a8c0fce4840514f7add5b4a, main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29. Move 3065 bytes of ADPCM-only static scratch to a single internal heap workspace, allocated only once for a real WAV after the SFX-only fallback decision. Midpoint refill directly publishes 128 without scratch; original ring size, timing, mixing, guards and resident cache unchanged. All allocations measured before post guard; allocation failure closes via existing teardown, all closes release scratch after timer/IRQ handback. No per-block allocation. Host refill/ownership test exercises actual source, absent scratch, failed acquisition, duplicate acquisition, idempotent release and SFX-only after music. Projected Sector7 full pre ~63700/post ~47300, not measured; Sector5 may still legitimately reject post guard. Retest same 5 + 68 + 68 with exact new embedded SHA; monitor music memory and repeated cleanup deltas. Production change, so also recommend normal gameplay music transition smoke after runner pass. CI/CYD pending.

## P3f-Rb — actual Sector 2 music, production target clarified

User requirement 2026-12-03: all levels will eventually have music; Sector 2 uses M_E2M2.wav. SFX-only must not be used as evidence of sufficient full gameplay audio RAM. P3f-Ra lazy workspace is a lifetime improvement only, NOT a net 3065B saving during music playback. Assign exact catalogue 3/BSP loadMapId 4, primary /doomrpg/music/opl/M_E2M2.wav, root fallback /M_E2M2.wav, same 22050 Hz mono IMA-ADPCM reader/ring/gain as Sector1, no new music asset in Git. Other unassigned maps remain deferred until user assigns their tracks. Strict runner requires actual SD file, music read count and non-midpoint music producer evidence in addition to original sight cue mix/reader witness; missing/invalid file or insufficient memory cannot be certified by SFX-only. Existing reserve guards unchanged. No renderer cache change. A full music admission failure remains possible (previous Sector2 SFX-only post reserve margin small, WAV File consumes extra heap); characterize it rather than lowering reserve. No all-map music RAM acceptance from this suite. P3f-Ra CI 47080288661 both jobs SUCCESS; P3f-Rb CI/CYD pending. Same 5+68+68 protocol with actual M_E2M2.wav installed. Main unchanged.

## P3f-Rb — two physical captures, scope-limited result, 2026-12-03

- Normal gameplay capture platformio-device-monitor-261203-123713.log: 194560 B, SHA256 2f73eae2ef6ff9493ca2f017eb0c50a50a67fee9c4204c07ce54a6a0dc3ab7df. No boot commit SHA in this profile. Cold boot, LOAD V11 Junction, real door/dialog and CHANGEMAP to catalogue 3/BSP4; M_E2M2 valid (3353363 frames, 152079 ms, IMA mono 22050, block1024/sample2041), prestart ready before first visible world, preHeap72936 post49076 largest36852, sampled active heap47776, 958628 DAC frames (~43.5 s), 475 reads max4139us, max publication gap458ms, zero underruns/recoveries/queue overflow/cursor gap/audible drop, 11 effects fully mixed (9 generic + two pickup), 3 handoff-discarded intents cumulative, pending0, rejected0. Exit to title releases prior timer/file/ring and reports checkpoint unchanged/no save write. Not a bytewise save proof, whole-track loop, all maps, or certified exact commit. Gameplay functionality witnessed, not global acceptance.
- Runner capture platformio-device-monitor-261203-123933.log: 415652 B, SHA256 c3732295d2c9b931fa9b46e91d69759a32bd2315e4a381db3579e10b8bee1b4d. Embedded a7a85faf15c106790355f69fb423e878fd89d263 unavailable through commit lookup (422); do not certify as PR HEAD. Inverted POWERON_RESET, isolated4/5 then one FULL67/68, 71/73 PASS, 2 FAIL solely Sector2 post admission, 0 SKIP/UNSAFE. Valid M_E2M2 both attempts, pre67436/66764 post43132/42904, short2948/3176 B, largest32756/28660 passes. Sector7 SFX-only post47576/47372; destroyed Junction post54252/54024; Junction real music and two heals post54056/53864; Sector5 SFX-only post45560/45368 correctly denied, not playback PASS. Eight actual SFX across successful cases, zero underruns/recoveries/loss counters. 70 exact cleanups, deltas -444 first WAV attempt, -28 first SFX timer, -200 first save isolation; idle117200->116528, sampled min47308 (does not include rejected post-allocation transient), largest32756, stack2092. Repetition needed to establish stabilization. No final acceptance.
- Normal vs runner: normal map3 pre72936 vs full runner66764 (+6172 B); boot heap8 differs by4776 B, and normal prestart is before later lazy owners. Do not equate profiles or attribute entire gap to one cause. Real WAV allocation delta23860 B in normal and full runner; cold runner24304 B. Projected full-music post heap on unassigned map8/6 at actual full runner pre63772/61768 minus23860 ->39912/37908 B, NOT hardware playback results. With music everywhere, optimize real concurrent memory first, not SFX-only scratch. Latest main verified 061b1a410a5bcc3a1854bb8dd96108313189a28f now includes LCD region campaign (2356 B state documented on main); integrate before final budget acceptance, preserve both registries/report coverage and production LCD. Proposed next: measure all map owners and matched audio admission on integrated branch; for as-yet unassigned maps test real WAV using a strictly test-only route without assigning production soundtrack. Keep original audio guards, ring and renderer fidelity; audit SD File/font ownership and actual concurrent buffers, then choose a bounded production saving with host and CYD proof. No arbitrary cache cut or guard lowering.
- CI 47095471634 failed old Junction C11 route oracle (map3 still treated as deferred). Update exact 65536-pair expectation, preserve all original checks and add Sector2 route/volume. No firmware change in this follow-up. Full CI and rebase/integration pending; no merge.



---

<a id="record-2d76812dd9dd9cf0"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3G_PENDING_CYD.md:1`

# GAME-COMPLETE-SCRIPT P3g — original human corpse replacement and live Sector7 entry (candidate)

P3f hardware PASS documented in commit b5f5231ff0eb75f6def97e6041c8951a36071eef; CI had a stale mixer source-order assertion, corrected in this candidate without changing tested audio C++. Same branch/PR #496, main 36501ca1f103b6321869b2eae2bdb327bea6490a. No merge.

Original PAK verified blob c82d8549127ff56c65573852133f7357b0358b57 (original SHA256 cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464). Exactly 17 EV_CHANGESPRITE across map3 (1), map7 (2), map8 (12), map10 (2). All target human subtype0; replacement logical 17/18/19, animation 2. Map7 targets initially hidden; their real SHOW commands global117/323 must run first. Sector7 header tile764 event53 first219 count17, eligible at angle0: force message offset1, corpse offsets3..14, NEXTSTATE offset15 to same event. State0->1; finishRotation has no remaining eligible corpse. No other opcode family admitted. Legacy Game_executeEvent replaces sprite lower graphic/anim fields, sets fixed bit and unlinks non-enemy sprite entity; corpse remains visible, cannot collide/interact as NPC. Single target per original command; empty tile succeeds; enemy skipped; unsupported non-human/multi-target fails closed. Native transaction checks canonical descriptor, before/after topology FNV, reverse-order undo; no immutable arena write, heap allocation, new production BSS, or duplicate entity store.

Two formerly unused bits in existing 16-bit topology linkState encode the three original corpse variants. 7B/sprite unchanged, checkpoint 816B unchanged, FNV includes marker. New reader accepts prior V11 zero-bit records; old readers reject new marked records (explicit semantic extension, NOT a new on-disk size). Snapshot validator requires unlinked nonalive visible anim2; restore additionally checks canonical human and matching actual source opcode/tile before write. Re-SHOW marked corpse fails closed (not in corpus). Actual SD save/load of new markers is not yet material-tested; test never writes SAVE. RC21 real projection host check, original PAK host tests all 17 via real topology + actual two SHOW commands and exact rollback/snapshot round-trip. No local Xtensa compile.

Fresh startup now admits 34 only through its bounded transaction, with at most 12 changes and complete reverse rollback on script/view failure. Diagnostic P3e Sector7 loads real original header initial/rotation/facing route (not synthetic pre-entry) and checks 14 commands, 12 exact original sprite IDs and fixed graphic projection, link count -12, event53 state1, checkpoint85 records/12 marker bits. Reactor remains explicitly pre-entry fixture. Keep P1/P2/P3c/P3d/P3f, 60/59/6/177 P3e counts and no live GOTO arrival claim. P3e viewport hashes may legitimately change on Sector7 from actual entry effects. Physical expected [GC-SCRIPT-P3G] CORPSE PASS x12 and SPAWN PASS map=8, all older summaries PASS. Same test profile, Junction slot01, SOUND ON, no SAVE. Live GOTO/WAIT, nested TRIGGER, later Sector6/Junction/sector2 opcode34 routes and Reactor portal remain deferred; no unrelated engine changes. Sector5 audio reserve remains unchanged.

## Physical PASS — 2026-12-02

Candidate associated with `0761bf7fce5c3c2a9ec0580a927b5b60343f8486`, CI [46877676365](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46877676365) both jobs SUCCESS (original PAK witness extraction and PlatformIO esp32-cyd). Serial `platformio-device-monitor-261202-145852.log`, 274667 B / 1902 splitlines / SHA256 `ba012232f0e2a276b9ed9ec1d9e97166ed4982370dfd715be612c07708ca1fc5`. P1/P2 7/7 each; P3c 3/3 maps; P3d 2/2 (60 operands, 300 rejection checks); P3g 12/12 real corpse projections at globals222..233, map8 event53 executed14 state0->1 linked214->202 topology FNV19f40a1b, checkpoint12 markers/816 B. P3e 2/2 maps, 60 raw/59 destinations/6 target descriptors/177 LCD preview presentations, exact owner/pose rollback. Sector7 real entry, Reactor pre-entry (tile229 angle192 initial admission10 OK); arrival classified only. P3f ACK 3/3 maps3/10/8 at4001/4001/4003ms, real SFXGEN START/END ids5070/5125/5087 plus two heals5134; final consumed5 handoffDiscarded1 (initial LOAD STOP_ALL), overflow/gap/drop/pending0. Zero observed underruns/recoveries on actual streams. Sector5 post-ring reserve rejection unchanged: 45068 vs46080 B, deficit1012 B; ring freed, no audio PASS there. Final two ALIVE at83684/88685ms heap8=108268 largest86004, resident reset empty=1; minimum sampled ALIVE heap8=47004. No unexpected reboot, shapeData/mediaTexels=NULL in session READY. No speaker-level confirmation from this log, no actual SD checkpoint roundtrip for corpse markers, no live GOTO arrival/WAIT/portal or general runtime opcode34 claim. No SAVE API called by probe. P3g code frozen at tested SHA; documentation-only evidence commit. Main unchanged; PR stays draft.



---

<a id="record-1cb5a779b33870f3"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3G_RUNNER_PENDING_CYD.md:1`

# P3g-R — Sector7 common runner migration (pending CYD)

Base main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29, same agent branch/PR #496. Prior P3h-R1 308/308 physical acceptance docs a976d6cf0692373c1f594be994ea3b544968f4e4. New independent scripts_sprite suite, case1 map8 original header tile764 angle0. No new production gameplay. Share original P3g projection/checkpoint witness with standalone campaign, retaining old diagnostic prefix there. Capture state0/link214 before entry; actual initial event53 executes14 commands including twelve opcode34, state1, link202 and exact topology19f40a1b. Check finish rotation sees state1 with no removed commands and unchanged expected corpse topology, real facing/HUD clear, original arena cec370dd. Verify each source sprite and projection, twelve marker bits in RAM checkpoint snapshot (816B,85 records), real session active, exact fixture handback. No actual checkpoint write/restore, no physical audio, no general live opcode34 coverage. Report requires before, all 12 ordered records, exact summary, spawn, active and cleanup; missing/changed records rejected. No main merge or local Xtensa compile.

Test profile esp32-cyd-test-runner-inverted: POWERON_RESET, select SCRIPTS SPRITE first, then FULL twice. Expected 105/105 = 1+52+52. Report --first-suite scripts_sprite --require-suite scripts_sprite --require-suite scripts_entry --min-full 2. CI and CYD pending. Monitor stack HWM versus prior 1900 B.

## Physical PASS — 2026-12-02

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3G_RUNNER_PENDING_CYD.md). Tested `7733a8a941a534d2bc2f5df13a6df29d0181b2d0`, CI [46957806845](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46957806845) SUCCESS. Single inverted boot: isolated Sector7 cold, Reactor, Sector7 warm, three FULL 52/52: 159/159 PASS, 0 FAIL/SKIP/UNSAFE. Five Sector7 entries, 60 original corpse projections, each state0->1 linked214->202 topology19f40a1b, RAM checkpoint12 markers/816B. Four Reactor entries. Sampled heap min62732 largest49140 stack1900; idle115688->115488 after initial SD transaction then stable, 158 exact cleanups. MAPFLASH erase/write zero; no user SAVE, disk checkpoint restore, audio or live GOTO arrival claim. Main unchanged.

Serial platformio-device-monitor-261202-222551.log: 448388 bytes, 3779 splitlines, SHA256 3337c34fc4e3a16bc31eec3886ace4340411a3fb5af7fb8d55195d3965248e1c. Sector7 durations 5791/5682/5681/5564/5563ms, cold heap62936 largest49140 stack2832; all 12 ordered source records repeat exactly (tiles155,156,190,220,221,251,252,284,285,62,61,440). Suite totals catalogue39 runtime39 rollback33 save30 session6 turn3 entry4 sprite5. Full run minimum stack1900 unchanged from previous candidate. Save isolation reports userIO=0, no bytewise audit of user files. Documentation only after test.



---

<a id="record-f344167d28cf226b"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3H_PENDING_CYD.md:1`

# GAME-COMPLETE-SCRIPT P3h — real Reactor bootstrap (pending CYD)

P3g CYD+CI evidence frozen in c22526619312fefa7e1d96e64202228edcd2bbc0 (docs-only). Same draft PR #496 and agent branch. No merge.

Read original PAK blob c82d8549127ff56c65573852133f7357b0358b57, reactor.bsp CRC982c391d, 38 events, 270 bytecodes. Header tile229 angle192 (352,480). Event4 first82 count3 state0 flags0: opcode24 arg1/arg2 1/10000000, 2/e0000000, 2/000000f0. Both original Game_spawnPlayer flags4000040f and DoomCanvas_finishRotation flags40000400 select only offset1/global83. String2 length0; original EV_FORCEMESSAGE clears statBarMessage. Added original corpus assertions in existing P3 inventory tool. No new runtime opcode.

Test-only removal of the Reactor pre-entry fixture; both maps now use actual initial tile, orientation, finishRotation tile, facing and HUD-clear routes. Assert the real entry/rotation witnesses (one eligible and executed each, no remove), exact original pose, empty status, event state0, unchanged script/world fingerprints, closed PAK and settled view. No fabricated view bits, override, production source changes or new static storage. No reset of status before the Reactor witness. Existing P3g Sector7 and P1/P2/P3c/P3d/P3f plus 60/59/6/177 P3e preview guards retained. Expected [GC-SCRIPT-P3H] ENTRY PASS and final fixture=sector7-live-entry/reactor-live-entry. Actual GOTO ENTER effects, WAIT choreography and portal still not dispatched. Sector5 audio reserve unchanged. No SAVE, no disk checkpoint roundtrip; park and reboot/reflash normal firmware afterward. Same explicit esp32-cyd-script-test profile and Junction slot01. No local Xtensa compile, CI and physical pending.



---

<a id="record-e621f92c688edc4c"></a>

**Retained source:** `ESP32/MILESTONE_GAME_COMPLETE_SCRIPT_P3H_RUNNER_PENDING_CYD.md:1`

# P3h-R — common runner adoption, pending CI/CYD

Base main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29, integrated on PR #496 with historical P3g/P3h commits preserved. No main merge. P3h original standalone candidate was not tested on hardware; no PASS transferred to this integration.

First migration only: scripts_entry case 1 = original Reactor fresh header entry, exact P3h witness shared with historical standalone probe. Common CydTestLive exclusive session owns capture before and validation after real entry/rotation/facing/HUD routes, then actual coordinator activation and common release. Original script snapshot, four world fingerprints, source descriptor, state, status, pose and flags unchanged from P3h witness. Common runtime fixture validates original arena; no checkpoint or physical audio. Dedicated save namespace; no SAVE. Diagnostic-only source/symbols and strict report TNR (missing/changed witness rejected). Both runner profiles share registry, 50 baseline + 1 migrated = 51. Existing standalone cases retained until equivalent migration, not claimed by FULL. No local Xtensa compile.

Test profile esp32-cyd-test-runner-inverted: select SCRIPTS ENTRY, then FULL twice if the isolated case passes. Capture one boot. Report: python ESP32/scripts/cyd_test_report.py capture.log --sha <full-clean-commit> --profile inverted --min-full 2 --require-suite scripts_entry. Expected 103 cases if all pass (1+51+51). No GOTO arrival/WAIT/audio/modal/portal claim; those need separate bounded adapters. Keep old evidence and TNRs; no merge.

## P3h-R physical FAIL / P3h-R1 correction — 2026-12-02

Tested SHA 93672ba90a12ba690ebc1a55923d7a71511678b6, CI push 46950180186 SUCCESS. Capture platformio-device-monitor-261202-203109.log 254688 bytes / 2221 splitlines / SHA256 b2fde510f6536025d0d9ade77366aebcf62852950c2d8cf9fb2088cd49c042a9. Isolated scripts_entry first after POWERON_RESET FAIL setup (map12 opcode0 offset0, 323ms), safe exact handback 116128->116128. Two subsequent FULL runs 51/51 each; actual Reactor P3h witness + native session + exact cleanup both times. Total 102/103, no SKIP/UNSAFE, sampled min67536 largest53236 stack2176, stable idle115928 after initial 200B SD transaction. No acceptance: cold failure cannot be hidden by warm success.

Source diagnosis: status owner starts zeroed/unready; real FORCE_MESSAGE apply rejects !owner.ready. Ordinary session reset initializes the owner, explaining first failure then success. This is the identified missing fixture prerequisite, not a directly logged status enum in the old capture. P3h-R1 initializes the genuine status owner at each exclusive lease acquisition before resident/spawn routes, with explicit ready/inactive witness and exact stage/enum failure logs; no opcode, witness, production owner, or save behavior changed. Host TNR extracts real reset/view/helper bodies, cold BSS and 100 stale states; rejects missing/late setup. Report requires status witness for scripts_entry and supports --first-suite scripts_entry; no changed baseline hashes. No new coverage until this cold regression passes.

Next hardware: reboot/flash clean candidate, SCRIPTS ENTRY first, then FULL twice on same boot. Expected 103/103, no prior warm-up. Report --first-suite scripts_entry --require-suite scripts_entry --min-full 2. CI and CYD pending; no local Xtensa compile, no main merge.

## P3h-R1 physical PASS — 2026-12-02

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3H_RUNNER_PENDING_CYD.md). Tested `868065ffc7bf481c72eb850d5abc586cf8751a2f`, CI push [46954626037](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46954626037) SUCCESS. Inverted CYD, single POWERON_RESET, isolated Reactor first, six FULL 51/51 and another isolated Reactor: 308/308 PASS, 0 FAIL/SKIP/UNSAFE. Eight real Reactor entries/session/reclaims, exact script/world, empty string2, original event4 global83, no spawn override. Heap sampled min67536 largest53236, stack HWM min1900; idle116128 before first SD save-isolation transaction then115928 stable. No user SAVE, no physical audio, no checkpoint restore/transition proof. 51 registered cases, not exhaustive gameplay. No main merge.

Capture platformio-device-monitor-261202-204534.log, 736621 bytes / 6400 splitlines, SHA256 05c82870acab171b15f5b08558ecc0d57c29cf3c6913834735680b7bebc1988c. Run order isolated1, FULL51, isolated1, FULL51 x5. First cold case 5931ms, ENTRY-STATUS ready1 active0 before entry, original SCRIPT-ENTRY and SCRIPT-ACTIVE PASS, heap116128->116128. Six full passes each, final idle115928, all clean. Counts catalogue78 runtime78 rollback66 save60 session12 turn6 entry8. Stack margin fell to1900 late; monitor future suites. Evidence commit documentation-only, next adapter independent.



---

<a id="record-115a909ab883fb1d"></a>

**Retained source:** `ESP32/MILESTONE_GAME_GIVEMAP_P1_PENDING_CYD.md:1`

# GAME-GIVEMAP P1 — runner PASS, normal gameplay pending (#525)

Base main: `2af0d96f4686d1440038120236934fd447f8487e`. Branch `agent/esp32-givemap-all-terminals-p1`, draft PR #526. Historical first-test protocol below; physical runner acceptance follows.

## Original behavior

The pinned original PAK census checks all 13 maps / 3102 commands and identifies exactly nine terminal closures. See `test/game_givemap_corpus.py` and `include/cyd_test_givemap_cases.h`. Production has no map/event exception table. The original Game_givemap reveals all lines except flag 0x20, all sprites, and visits entrance tiles. The native automap owner already implements these effects.

Sector 1 (map id 2, tile 296, event 25) begins with GIVEMAP + CHANGESTATE, followed by ordinary DIALOG, NEXTSTATE and a state-1 DIALOG. The previous synchronous planner rejected the modal boundary. The prefix now journals before presentation; only a published first modal commits it. Cancel leaves the published prefix and does not execute the suffix. A failed modal open restores the unpublished prefix. Existing modal-first terminals use the existing resume owner. Sector 5 (map id 6, event 29) targets two missing tiles (217/248); legacy handles them without mutation. The native planner proves absence against the immutable sorted event table before treating them as handled; corrupt or unavailable owners and malformed operands fail closed. Sector 5 remains in state 0 and repeat reveals nothing new.

## First physical test

Use the existing esp32-cyd-test-runner-inverted (or matching normal-panel profile) and original PAK on SD. Select SCRIPTS DIALOG: expected 13 cases (4 prior modal cases unchanged + 9 terminals). Each new case checks original identity and raw bytecodes, exact independent automap and script snapshots, BACK/no-BACK, rollback before presentation, commit, repeat, RNG/player and owner return. No save file I/O, no spatial SELECT, no audio service in these diagnostic cases. FULL expected 111 cases, 30 suites, only after targeted PASS. No new profile or flags. Capture full Serial, including suite start/end and cleanup.

Then use the normal gameplay profile esp-cyd-inverted on the same board. In Sector 1, use the actual terminal at tile 296 from the reproduction. Check the first dialog, BACK and retained map reveal, reselect, finish the dialog, then reselect for the second text. Inspect automap and verify save/reload using a separate test slot if desired. Runner RAM is not normal gameplay RAM. Actual physical results and SAVE/LOAD verification remain pending. No new assets, runtime ZIP, rendering or audio backend changes.

## Physical runner acceptance — 8 December 2026

Exact embedded firmware SHA `a0c9415b3631da878ad37eebfe1f949741e0644b`, profile esp32-cyd-test-runner-inverted, real ESP32-D0WD-V3 rev3 at 240 MHz, 4 MiB flash, no PSRAM. One cold boot; log `platformio-device-monitor-261208-004035.log`, SHA256 `167259c9372c6d9a494343c87f834c89c46d8a18a4cd826a0681b40661249ae5`. CI push 47941965668 and PR 47941974051 both SUCCESS on the exact tested head.

| Campaign | PASS | Fail/skip/unsafe | Min heap | Min largest | Min stack HWM |
|---|---:|---|---:|---:|---:|
| SCRIPTS DIALOG | 13/13 | 0/0/0 | 53320 | 36852 | 2348 |
| FULL (30 suites) | 111/111 | 0/0/0 | 46932 | 36852 | 1388 |

All nine original terminal fixtures pass twice (18/18); the four historical modal cases also pass twice. All 26 scripts_dialog cases reclaim exact entry heap (112816 B targeted, 112616 B FULL). Each new case uses a 3016 B lazy test baseline, 1256 B existing journal with 404 B automap snapshot. All witness flags reveal/script/player/rng/rollback exact, immutable=1, saveFileIO=none. Every case cleanup memory=1; FULL 107/111 exact heap handbacks. Four non-dialog first-use deltas are save_isolation/1 -200 B, load_ui_rgb/1 -444 B, audio_native/1 -28 B, audio_pdm/1 -36 B, total -708 B; not a global leak-free claim. No new runtime assets or MAPFLASH writes observed for these terminal cases.

Sector 1 event25: 410/413 lines, 272/278 sprites and 3/4 entrances newly revealed on first grant per campaign; BACK retains prefix, event remains state0 until resume. Three PREFIX-PAUSE records per campaign, subsequent grants all zero deltas; suffix rollback exact, commit state1, repeat dialog offset4. Sector 5 event29: two absent tiles 217/248 handled without mutation on each of three grants per campaign, six STATE-NOOP records per campaign; state0, repeat offset0, third grant adds zero lines/sprites/entrances. Other seven terminals finish state1 and repeat their final original dialogue. No production spatial SELECT or terminal-specific persistence exercised by this runner. Normal gameplay smoke and SAVE/LOAD still pending; issue #525 remains open and PR #526 draft. Do not merge without explicit maintainer approval.

## Next gate — actual gameplay

No code change or new runner flash required after this runner PASS. Build the exact tested SHA (or the docs-only descendant on the same branch) using production `esp-cyd-inverted` for the tested panel, `esp32-cyd` for classic normal panel. SOUND ON for ordinary gameplay. Load a separate disposable Sector 1 slot before the terminal, interact with actual tile296 via touch SELECT, BACK before finishing, inspect automap, reselect, finish first dialog, reselect for state1 text, save in a separate test slot and reload, verify map reveal and repeat text survive. Capture full Serial including firmware SHA, SELECT, GIVEMAP prefix, dialogue close/resume, automap and save/load, and any audio issues. Do not require a separate flash for each terminal; the nine semantic closures are already material-proven. If no pre-terminal save exists, a fresh gameplay route is sufficient. No normal gameplay PASS claimed until the log is received.



---

<a id="record-e35f6468b86adc2b"></a>

**Retained source:** `ESP32/MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md:1`

# SDL-F24 — trois includes SDL.h directs retirés du firmware natif : PASS CYD

## Provenance et frontière

- [PR #331](https://github.com/Kharn27/DoomRPG-RE/pull/331), suivi [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), branche `agent/esp32-sdl-f24-geometry-event-sdl-include-boundary`.
- Base `main=3637922e7ca83147642d2db7c1a0c375b88515ac` vérifiée après merge F23 ; **firmware candidat effectivement testé `bbe64b159b384722a503ac447dfc525391288130`**, profil normal `esp32-cyd`.
- Les fichiers C ESP32 **effectivement compilés** `src/esp_native_bsp_visibility.c`, `src/esp_native_first_frame.c` et `src/esp_native_gameplay_event_chain.c` importaient `<SDL.h>` inconditionnellement sans appeler `SDL_*` ni requérir ses types dans leurs corps.
- Le **seul changement de production** est le même préfixe conditionnel sur leurs premiers includes : `#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)` / `#include <SDL.h>` / `#endif`. La compilation host et geometry-oracle conserve SDL.h. Aucun autre changement de corps C, fonction, structure, gameplay, BSP, rendu, événement, allocation, RNG, sauvegarde V11, PAK, audio, entrée ou framebuffer.
- Oracle `ESP32/test/sdl_f24_native_geometry_event_header_host.py` reconstitue bit-pour-bit les sources pré-F24 et en vérifie les **Git blob SHA** : BSP `1ad4039d8bdf39afec5e9d502a4228a69201cafb`, first frame `2cf08c3317336b95c947a71bb9823ba179b96f0e`, event chain `3052b6bb4a1134252e4f75fe70e5902b1ca1276f`. L'oracle teste les vrais `DoomRPG.h`/`Render.h` en C11, sans SDL.h natif, et les 3 bases de compilation PlatformIO. Un oracle ancien `sdl_f18_native_alloc_libc_host.py` a dû être adapté **seulement en Python** pour annuler ce préfixe récent avant reconstruction du blob F18 originel ; la logique historique et ses 22 substitutions restent validées.
- CI du firmware testé **[push #43298475911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298475911)** et **[PR #43298489473](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298489473)** : **SUCCESS 159/159 chacune**. Trois builds PlatformIO, compiledb atteste les 3 TUs C, shim `esp32_sdl.cpp` et vieux BMP `esp32_bmp.cpp` exclus, audits ELF SDL existants **zéro fonction SDL liée**. Tailles statiques inchangées : normal flash **859693 B**, RAM **80736 B** ; bringup **882477/80880 B**, trace **877845/80776 B**. Pas de gain heap dynamique imputable.

## Test matériel — log complet du classic CYD

- `platformio-device-monitor-261113-000408.log` ; **1690 lignes, 195989 octets, SHA256 `470b73fc89c38f34f8c3bfeaeda1e93f46923a933c040e107da723dfbc9488a7`**. Machine ESP32-D0WD-V3 rev3 dual-core 240 MHz, flash 4194304 B, **PSRAM 0**, LCD 320×240 / framebuffer natif 160×120×RGB565 = 38400 B / scale ×2, SD montée / PAK natif 241 entrées. Un seul boot `rst:0x1 (POWERON_RESET)` et aucun reset secondaire.
- MENU_MAIN→HELP/ABOUT, plusieurs pages up/down, BACK menu restauré. START GAME→intro complète (7 touch / final Continue)→nettoyage intro `recovered=34116`→`/intro.bsp` Entrance CRC `623f34e4`, arena compacte **14095 B**, world native. First frame, HUD, sprites, cache, turn/movement/strafe, caisse subtype2 transformée en Armor Shard, pickups, opcodes dialogues EV_DIALOG=8 et EV_DIALOGNOBACK=26 + dialogue standalone, portes animées et delayed close.
- Premier HUB→SYSTEM→EXIT **confirmé** `[SYS] EXIT-CONFIRMED` puis `[RESIDENTRESET] empty=1`, `[SYSEXIT] MENU-READY` et MENU_MAIN. Retour LOAD GAME slot04, `[NATIVESAVE] LOAD` V11 **5604 B** : player, map runtime, ressources consommées, script, lignes/tex, actionRemoved, crateTransforms, automap, monstres 30, topology 43, positions, activation, monsterDrops restaurés explicitement. Nouveau RESUME frame/HUD/caches et game.
- Malwrath sprite322 subtype6 : 3× `[MONSTERCOMBAT] COMMIT`, HP **11→7→3→0**, mort visible `[MONSTERCOMBAT] DEATH-FRAME`, XP+6 ; 2× `[MONSTERRETAL] COMMIT` avec cycles animation/projectile complet (3 tirs) et dommages joueur 10 puis 12. Un `[MONSTERDROP] COMMIT` `def=92` à la case 284, `visible=1` logiquement, mais **2× `[MONSTERDROP] RENDER-CULL` pour `reason=player-tile`** ; ne pas déclarer apparition graphique ni ramassage physique de ce drop. Le projectile Malwrath affiche un x debug ~10737436xx bien qu'un transient natif soit peint à une coordonnée plausible ; diagnostic préexistant non corrigé.
- Poursuite gameplay et second HUB SYSTEM→EXIT **confirmé et entièrement nettoyé** ; dernières lignes : `[RESIDENTRESET] released=18008 ... empty=1` puis `[SYSEXIT] MENU-READY ... session=off resident=empty`. **Deux cycles complets**.
- Statistiques exactes : **2× ENGINESESSION READY** avec `shapeData=0x0 mediaTexels=0x0` ; **2× RAMBUDGET RESERVE HEADROOM_OK** (margin8 **28092 / 27280 B**, largest8 **61428 B** en gameplay) ; **2× RESIDENTRESET** `released=18008 empty=1` ; **2× SYSEXIT MENU-READY** ; **5× DIALOG OPEN** (4 script + 1 standalone), **5× DIALOG CLOSE**, **5× DOORANIM COMPLETE**, **16× PICKUPMINI START et 16× END**, **3× MONSTERCOMBAT COMMIT**, **2× MONSTERRETAL COMMIT**, **1× MONSTERDROP COMMIT** ; **17× ALIVE**, dernier `uptime=89718 ms` `heap8=84584 largest8=61428`.
- Aucun Guru Meditation/panic, watchdog, second reboot, erreur d'allocation, `fail=SPRITES`, `SETTLE-FAILED`, `DEATH-REDRAW-FAILED` observé. **4× `[NATIVEFRAME] BOUNDARY-INLINE`** connus et non fatals. **Non testés** : OPTIONS, NOTE, sauvegarde neuve (seulement LOAD V11), rare drop defTile=100, validation audio réelle, apparence visuelle du drop cullé.

## Gate / conclusion

**PASS matériel F24** : frontière de préprocesseur supprimée sans régression visible dans le parcours testé, preuves historiques C Git exactes, CI du firmware testé verte. Après ce log, n'ajouter **que trois Markdown** (`PORTING_STATUS.md`, `DOCUMENTATION.md`, ce milestone) ; vérifier diff docs-only et CI finale avant fusion demandée explicitement. Pour continuer SDL, **repartir du SHA réel main post-fusion**, relire docs/status/dernier milestone et auditer les headers/dépendances restantes (ne pas prétendre SDL totalement absent ni supprimer les oracles desktop).



---

<a id="record-d71262bd77379ec3"></a>

**Retained source:** `ESP32/MILESTONE_PR375_ARCH_RC10_DYNAMIC_PREVIEW_CYD_DOOR_PASS.md:1`

# ARCH-RC10 — MOVE/ROTATE scoped dynamic previews : PASS CYD portes + strafe + LOAD V11 + teardown

**18 novembre 2026 — [PR #375](https://github.com/Kharn27/DoomRPG-RE/pull/375)**. Branche `agent/esp32-arch-rc10-visual-preview-scope`, basée à l'ouverture sur le main GitHub réel `7edfee78dee979382dda9c3816152634b7e12e78`. Code HEAD testé selon la séquence communiquée par l'utilisateur : `4d9483dd084f4a3929817afe6ded896674c240bf`. **Le Serial n'embarque ni SHA Git ni env PlatformIO, donc cette association est contextuelle et non une attestation embarquée.** Aucun code post-test ne doit changer sans nouvelle validation.

## Frontière RC10

Les deux interpositions `-Wl,--wrap=EspNativeGameplayFrame_renderVisualPose` et `-Wl,--wrap=EspNativeGameplayFrame_renderVisualMove` sont remplacées par des appels explicites de `EspNativeDynamicLineRender_renderVisualPose/Move`, leur propriétaire d'adaptation dynamique des lignes. `beginDynamicPreview` puis leaf brute puis `endDynamicPreview` conservent la protection anti-réentrance, la diffusion de state pour portes/textures ouvertes et la fermeture du scope même après échec, sans mutation du gameplay. Les previews de position et d'angle, le cardinal final, les animations 4 frames, le RNG, l'audio, le PAK, la topologie, les effets et les autres wraps restent hors changement.

**CI code** sur `4d9483dd084f4a3929817afe6ded896674c240bf` : [push #44292648334](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44292648334) **SUCCESS** et [PR #44292656849](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44292656849) **SUCCESS**. Scan réel **178** TU C/C++ ; compilation de quatre vraies fonctions C (begin/end/rotate/move), **11 mutants rejetés** ; SHA historiques F18/F27/F28 conservés par inversion strictement bornée des nouveautés RC10. Quatre ELF : normal/inverted/trace **32/32/32** wraps déclarés/liés/appels directs, bringup **35/35/35** ; trois adaptateurs logging toolchain hors inventaire natif.

## Test matériel réel, capture bornée

`platformio-device-monitor-261118-154229.log` : **858 lignes, 117 532 octets, SHA256 `b772e042053cacd5ff7b1fc1bfde056655e70b117c6a4051abb573e6ba985fb9`**. ESP32-D0WD-V3 rev3, 240 MHz dual-core, **4 MB flash, aucune PSRAM**, framebuffer 160×120 RGB565 (38 400 B) et nearest-neighbor 2x. Profil LCD observé `inversion=off`, pas de preuve d'env PlatformIO par le log. Une seule session : NEW GAME puis Entrance, `MAPFLASH REUSE HIT`, `ENGINESESSION READY`, `RAMBUDGET HEADROOM_OK`, `shapeData=mediaTexels=0x0` à ses témoins.

- **Porte réelle line 275 / événement 86 : 6 transitions ARM/COMPLETE** : trois ouvertures `0->1`, trois fermetures `1->0`. Chaque `COMPLETE` déclare `frames=4`, stable/committed. Trois fermetures auto sur mouvement BACK ont `HOLD logical=closed visual=open` puis `HELD-FRAME render=ok` puis `RELEASE phase=after-monster-turn` puis `POST-MONSTER-COMPLETE ... logical=closed visual=closed`, sans fuite apparente de scope.
- **Previews** : **11** rotations avec `intermediates=2` chacune (22 frames), **14** mouvements `axial-midpoint` avec `intermediates=1` chacun (14 frames) et **1** `strafe-thirds` avec `intermediates=2` (2 frames) : **26 END / 38 FRAME**, toutes `rendered=yes presented=1 gameplayStable=yes`. `logicalCommit=once` à chaque END ; rotations sans tour de monstre et MOVE avec tour une fois. Plusieurs rotations et déplacements axiaux **après ouverture** de porte exercés ; un seul strafe exécuté **avant** la première ouverture, donc pas d'attestation strafe autour d'une porte déjà ouverte.
- **Défauts** : 0 `VIEWANIM FALLBACK`, 0 `DYNAMICLINES PREVIEW-DEFER`, 0 `DOORANIM GEOMETRY-FAULT`, 0 Guru/panic/WDT/abort détecté dans les lignes collectées ; aucun `RENDER-FAILED` explicite.
- **RAM** : gameplay `[ALIVE]` échantillonné `heap8=59120 B largest8=45044 B`, stable de ~65s à 95s ; `RAMBUDGET RESERVE ... advisory=HEADROOM_OK`. Pas de mesure du minimum absolu.
- **Audio** : jeu `M_STALKS.wav` 4 échantillons `STREAM` (10, 20, 30, 40 s) : `underflows=0 recoveries=0 gapsOver90us=0`, dernier sample `minQueued=13695`, lecture SD max observée **4194µs**, pas de `FINAL` gameplay. Menu et intro possèdent `FINAL underruns=0 recoveries=0`; perception sonore non démontrée.

## Verdict exact et suite

**PASS CYD borné sur la chaîne de previews et les portes exercées** : comportement cohérent avec la suppression RC10 des deux wrappers. Cela **n'est pas** un PASS de teardown : le Serial se termine sur `[ALIVE] uptime=95008 ms` **en pleine partie**. Aucune trace `RESIDENTRESET empty=1`, `SYSEXIT MENU-READY`, ni scénario LOAD V11, CHANGEMAP, sortie HUB, rollback injecté, golden framebuffer, flash MISS, comparaison de LCD et barils de [l'issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371). Aucun strafe après ouverture. Un mini complément matériel (strafe près de la porte ouverte + HUB→EXIT) serait utile avant de déclarer le milestone entièrement couvert.

**Convergence GitHub** : pendant le test, le vrai `main` a avancé à `b648b33b27dbefe28c7691ac4752456dc4f2e7b2` (six commits depuis la base RC10, notamment sur `ESP32/platformio.ini` et le workflow CI). GitHub a d'abord répondu `mergeable=false`, puis `mergeable=true / mergeable_state=behind` sur sa base PR toujours figée à l'ancien SHA : **ne pas interpréter ce booléen comme une validation de la combinaison avec le nouveau `main`**. Faire converger les fichiers communs, obtenir une double CI sur le HEAD combiné et distinguer clairement la validation matérielle de `4d9483dd084f4a3929817afe6ded896674c240bf` de toute future combinaison non testée physiquement. Les commits **après ce test RC10** ici sont **exclusivement documentaires**.


## Complément matériel — deuxième capture **PASS RC10 complet sur scénarios demandés** (18 novembre 2026)

`platformio-device-monitor-261118-155514.log` = **1642 lignes / 221611 octets**, SHA256 `adce62869d08271ede1e2df2a39f8485f7505eb73d4788b0722c3d2c254bae19`. Classic ESP32-D0WD-V3 rev3, 4MB flash, 0 PSRAM, 160×120 RGB565. Même code RC10 par contexte utilisateur `4d9483dd084f4a3929817afe6ded896674c240bf` (le Serial n'intègre aucun SHA firmware ni env PlatformIO). Contrairement au test initial borné, cette capture **couvre les deux sorties HUB/EXIT et le strafe après ouverture d'une porte**, puis une reprise LOAD V11.

- **Previews : 33× `[VIEWANIM] END`, 48× `FRAME`**, dont 8 rotations à 2 frames = 16, 18 déplacements axiaux à 1 frame = 18, 7 strafe à 2 frames = 14. Chaque frame annonce `rendered=yes presented=1 gameplayStable=yes` ; `logicalCommit=once`; aucun `VIEWANIM FALLBACK` / `DYNAMICLINES PREVIEW-DEFER`.
- **Portes** : lines **275** (deux OPEN et deux CLOSE) et **113** (un OPEN et un CLOSE), **6 ARM et 6 COMPLETE** avec `frames=4 state=stable transaction=committed`. Trois fermetures sur mouvement `HOLD logical=closed visual=open` → `HELD-FRAME render=ok` → `RELEASE after-monster-turn` → `POST-MONSTER-COMPLETE ... logical=closed visual=closed`. Strafe après OPEN dès seq9 ; deux collisions `LINECOLLISION BLOCK source=836 dest=837 line=275` avec `MOVE-BLOCKED legacyAdvance=no`, puis réouverture et strafe passage à travers la porte. **Deux lines 112/111 SNAP** non regular door sur événement 15, conforme au motif explicite `reason=non-regular-door` ; pas une anomalie RC10.
- **Sessions** : `ENGINESESSION READY` x2, `TRANSITIONLOAD RELEASE targetMap=1 progress=100` x2, NEW GAME puis `NATIVESAVE LOAD ... version=11 bytes=5604 ... world=...restored-exact` sur `/intro.bsp`. Combat observable après LOAD : une `MONSTERRETAL COMMIT`, deux `MONSTERCOMBAT DEATH`, événements pickups/portes actifs, sans régression visible du scope preview. Pas de promesse de jeu complet.
- **Teardown** : `SYS EXIT-CONFIRMED saveWrite=no` deux fois, `RESIDENTRESET ... released=18008 ... empty=1` deux fois (lignes 778 et 1610), `SYSEXIT MENU-READY ... session=off resident=empty saveWrite=no` deux fois (805 et 1641), retour MENU_MAIN, musique remplacée après `FINAL underruns=0 recoveries=0`. `shapeData=0x0 mediaTexels=0x0` confirmés aux points d'entrée et de cleanup ; aucun reset restant et 0 panic/WDT/Guru détecté.
- **RAM/audio** : `RAMBUDGET RESERVE advisory=HEADROOM_OK` x2 ; `ALIVE heap8=60264/largest8=45044` première session ; deuxième 59812 puis 59772/largest8=45044 ; M_STALKS `STREAM underflows=0 recoveries=0` aux 10–30s et `FINAL underruns=0 recoveries=0` x2. **12 `AUDIOINTENT OVERFLOW drop=oldest capacity=16`** aux lignes 1255/1257/1299/1353/1385/1438/1459/1479/1519/1541/1612/1614 : **[issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) créée avant toute fusion**, audit de FIFO audio ; aucune preuve de son effectivement perdu ni de décrochage musique. Barils multi-chaînes létaux restent [issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371), hors scope.

**Verdict mis à jour** : le premier test demeure un PASS portes borné ; le second complète **PASS matériel RC10 sur les scénarios demandés** (porte ouverte, strafe 2 frames, mouvement axial, rotation, collision porte fermée, HOLD post-turn, HUB→EXIT x2, LOAD V11). Reste à intégrer et tester en CI la branche BUILD-C1 fusionnée entre-temps sur `main` ; même après double CI, ne pas prétendre que le firmware combiné a été refalshé sur CYD sans nouveau log. Modifications documentaires uniquement après les tests, avant convergence de branches.



---

<a id="record-d1ec362915578f6c"></a>

**Retained source:** `ESP32/MILESTONE_PR383_ARCH_RC12_DIALOG_TRANSACTION_CYD_PASS.md:1`

# ARCH-RC12 — retrait des trois wrappers Dialog/NOTE/EventChain : double CI SUCCESS + test matériel CYD PASS borné

**18 novembre 2026 — [PR #383](https://github.com/Kharn27/DoomRPG-RE/pull/383)**, branche `agent/esp32-arch-rc12-dialog-chain-transaction` issue du vrai `main=35b45f570fe570ae4b1c75153a1b900cc2213f2d`. HEAD du **code testé par contexte de la validation utilisateur** : `cf8c3f520b6b2b2e74b614071a44e2174b6e723f`. Le Serial ne transporte **ni SHA Git du firmware réellement chargé ni environnement PlatformIO** ; ne pas confondre association contextuelle et attestation de binaire.

## Frontière de propriété conservée

- **3 GNU ld `--wrap` retirés ensemble** : `EspNativeGameplayDialog_begin`, `EspNativeGameplayDialog_resume`, `EspNativeGameplayDialog_rollbackResume`. Inventaire firmware : **30 → 27** normal/inverted/trace et **33 → 30** bringup (à chaque profil, déclarés = liés = témoins directs).
- **Ouverture** : `EspNativeGameplayNotePrefix_beginDialog` garde le préfixe NOTE et son mécanisme de validation, candidature, commit/rollback ; il appelle `EspNativeGameplayEventChain_beginDialogCommand`, qui conserve preflight intégral, masque temporaire de continuation, ouverture du propriétaire Dialog puis restitution du masque. `EspNativeGameplayDialog_begin` demeure la feuille brute inchangée ; chemins PASSWORD toujours via EventChain.
- **Fermeture et rollback** : `EspNativeGameplayEventChain_resumeDialog` / `EspNativeGameplayEventChain_rollbackDialogResume` restent propriétaires des commandes enchaînées, journal de mutations, pauses WAIT et restauration ; l'affichage reste possédé par Dialog. Pas de nouveau `--wrap`, pas de nouvelle allocation permanente, comportement C de l'ancien journal conservé.
- Sont **volontairement conservés** les wrappers `EspNativeGameplayFrame_renderTurn`, `EspMapRuntime_getLine`, `EspMapLineState_view`. Aucun code audio, RNG, entités, renderer, portes ou PAK modifié pour RC12. `shapeData` et `mediaTexels` restent NULL ; flash PAK native, pas de lecture ZIP runtime.

## Preuves CI du code

Sur le HEAD de code `cf8c3f520b6b2b2e74b614071a44e2174b6e723f`, **double GitHub Actions SUCCESS** : [push #44385792838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385792838) et [pull_request #44385807550](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385807550).

- Scan strict de **178+ fichiers de production C/C++**, signatures et callsites exacts, interdiction de réintroduire les 3 flags/alias GNU.
- Compilation/exécution du **vrai corps C NOTE begin** avec succès, échec PAK, allocation, préflight, rollback, non-réentrance ; **11 mutants adversariaux rejetés**.
- `paid_interaction_host.c` compilant le **vrai EventChain C** : reprise de scripts, WAIT, gate de présentation, gestion de trames et refus des continuations falsifiées ; `script_startup_automap_host.c` mock réaligné aux API permanentes.
- Empreintes SHA historisées SDL-F18, F19, F24, F27 et régressions antérieures préservées par inverses `arch_rc12_history.py` appliqués uniquement aux oracles, jamais au firmware.
- Quatre vrais ELF Xtensa : **esp32-cyd 27/27/27 ; esp-cyd-inverted 27/27/27 ; esp32-cyd-trace 27/27/27 ; esp32-cyd-bringup 30/30/30** (flags/liens/direct-call). Les 3 alias du logging toolchain sont hors inventaire des wrappers Doom RPG.

## Capture matérielle — 18 novembre 2026

Fichier utilisateur **`platformio-device-monitor-261118-212921.log`**, **2 507 lignes**, **340 277 octets**, SHA256 **`469273ee2983d6282fab6631c3e395524c720fefae31353d478ea19fae4aac95`**. Identité observée : ESP32-D0WD-V3 révision 3, dual-core 240 MHz, flash 4 194 304 octets, **PSRAM=0**, RGB565 logique **160×120 / 38 400 octets**, sortie physique 320×240. Configuration écran `inversion=off`. Deux sessions : **NEW GAME Entrance**, EXIT vers MENU, **LOAD V11 slot04 (5604 B) Entrance** avec restauration exacte des états script/lines/resources/topologie/monstres, puis combat jusqu'à la mort et retour **DEATHMENU → MAIN**.

| Domaine vérifié | Preuves et lignes de capture |
|---|---|
| Ouverture Dialog | **4** dialogues scriptés : 3 `EV_DIALOG opcode8` via SELECT (events 88,60,33) et 1 `EV_DIALOGNOBACK opcode26` sur MOVE (event79), plus **1** standalone après pickup Fire Ext. **5 fermetures correspondantes** ; leases PAK `packClosed=yes`. |
| Annulation | Event88 : `CLOSE mode=back-cancel` ligne **611**, `DIALOG-CANCEL ... resume=no stateMutation=no turnAdvance=no` ligne **613**. Le contrat BACK n'est pas celui du dialogue opcode26 (back=0). |
| Reprise & mutations | **3× DIALOGCHAIN RESUME** : ligne **943** event79 state=1 ; **1065** event60 `handled=3 show=1 state=2 removed=1 topologySnapshot=2408B` ; **1481** event33 state=1. `DIALOG-RESUME` lignes **944, 1066, 1482**, opcodes de continuation **19,19,11** ; pas d'échec ni d'erreur de rollback observés. |
| Images & portes | **70 `VIEWANIM END`, 98 `FRAME`** (18 rotations/36 frames ; 52 moves/62 frames), toutes les `FRAME` `rendered=yes presented=1 gameplayStable=yes`, aucun fallback. **10× DOORANIM ARM et COMPLETE**, **5× HOLD → RELEASE → POST-MONSTER-COMPLETE** ; aucun `DYNAMICLINES PREVIEW-DEFER` ou `DOORANIM GEOMETRY-FAULT`. |
| Entrée, monde, gameplay | Pickup/caisses, déplacements et combats, LOAD V11 `version=11 bytes=5604` ligne **1229**, état script et topologie restaurés ; mort réelle suivie de `PLAYERDEATH READY` puis MAIN ; aucune désynchronisation dialogue/world observée. |
| RAM / teardown | **2× ENGINESESSION READY**, **2× TRANSITIONLOAD RELEASE progress=100**, **2× RAMBUDGET HEADROOM_OK** (marges 8-bit **24584 et 23324 octets**), **2× DIALOGCHAIN OWNER-RELEASE** (dont topologyCapacity 2408B) suivis de **2× RESIDENTRESET released=18008 empty=1** (lignes **1137, 2476**), **2× SYSEXIT MENU-READY resident=empty** (lignes **1164, 2507**). |
| Invariants | `shapeData=0x0 mediaTexels=0x0` sur les frontières imprimées ; aucun panic/Guru/WDT, fatal renderer ou heap corruption dans cette capture. |

**Important sur `activeAtTeardown=1`** : les logs `DIALOGCHAIN OWNER-RELEASE` indiquent un journal encore alloué/armé juste avant teardown, **puis libéré** (récupérations 3568B et 1144B) ; `RESIDENTRESET empty=1` est le témoin final. Ce drapeau n'est pas à lui seul un rollback manqué ou une fuite.

### Limites strictes de la preuve

**Aucun `[NOTE]` réel** dans ce test : les chemins NOTE+dialogue restent couverts par test C/mutants mais **non démontrés sur le CYD**. Aucune faute forcée de rendu, réentrance volontaire, ni rollback d'échec injecté matériellement. Aucun `[SCRIPTWAIT]` détecté : WAIT validé par test C hôte, non traversé matériellement. Un Serial ne prouve ni les empreintes golden de pixels, ni le SHA exact du firmware chargé. Il n'y a pas de comparaison de son subjectif.

### Anomalies audio hors scope, suivies avant fusion

1. **[#377](https://github.com/Kharn27/DoomRPG-RE/issues/377)** : **38× `AUDIOINTENT OVERFLOW drop=oldest capacity=16`**, toutes dans la session LOAD, première ligne **1536**, dernière **2480** ; aucune dans NEW GAME. Mise à jour de l'issue existante ; **ne pas créer un doublon** ni assimiler FIFO à preuve de son perdu.
2. **[#382](https://github.com/Kharn27/DoomRPG-RE/issues/382)** : NEW GAME `M_STALKS` terminé à **0 underrun / 0 recovery** (ligne 1141). Après LOAD, `STREAM underflows=513 recoveries=1 maxSilentFrames=513 maxPublishGapMs=590 gapsOver500Ms=3` (ligne **2433**) et `FINAL underruns=513 recoveries=1` (ligne **2484**) ; **1× `SFXGEN DROP` id5099 `reader-caught-up mixed=10847/19404` ligne **2372**. Problème déjà consigné, sans relation causale démontrée avec RC12 ni les 38 FIFO overflows.
3. **[#371](https://github.com/Kharn27/DoomRPG-RE/issues/371)** : incident tonneaux conservé hors scope, non reproduit ici.

**Verdict : PASS CYD borné, aucune régression RC12 attribuable observée.** Les issues audio sont maintenues séparément ; seuls commits post-test **docs-only** autorisés sur la PR. Vérifier les deux CI de ce HEAD documentaire avant fusion, puis ne merger qu'après autorisation utilisateur (donnée dans la demande de validation).



---

<a id="record-f7cfc1c2b3908cf3"></a>

**Retained source:** `ESP32/MILESTONE_PR388_ARCH_RC15_LINE_DOOR_TRANSACTIONS_CYD_PASS.md:1`

# ARCH-RC15 — transactions OPENLINE + destructibles : PASS matériel CYD borné

**PR :** [#388](https://github.com/Kharn27/DoomRPG-RE/pull/388) — 19 novembre 2026.
**Base GitHub réelle après RC14 :** `main=5712961c0c9355ab1196d88d8f4a1791b17a7681`.
**HEAD code éprouvé selon contexte du test utilisateur :** `cbee916a7d3b643a556dabb8c9eb9125259e2f53`. Le moniteur Serial **ne contient ni SHA firmware ni environnement PlatformIO** : ne pas présenter le couplage capture/commit comme une attestation binaire.

## Frontière du milestone

Trois GNU ld `--wrap` retirés, remplacés par des façades natives publiques et des feuilles explicites :

| Ancienne interposition | Composition native permanente |
| --- | --- |
| `EspMapLineState_applyDoorCommand` | `EspMapLineState_applyDoorCommandBase` dans `esp_map_line_state.c` écrit uniquement l'état de ligne ; la façade publique `EspMapLineState_applyDoorCommand` dans `esp_native_door_animator.c` planifie l'animation des portes régulières après mutation réussie, conserve le retour fail-closed et le rollback en cas de refus. |
| `EspNativeGameplayDestructible_executeLineDeath` | `EspNativeGameplayDestructible_executeLineDeathBase` dans `esp_native_gameplay_destructible.c` effectue la transaction ; `EspNativeGameplayDestructible_executeLineDeath` dans `esp_native_gameplay_destructible_turn_bridge.c` arme l'intent monstre seulement si `status=OK`, mutation effective et rollback disponible. La porte bloquée appelle la **Base OPENLINE**, sans animation de porte régulière. |
| `EspNativeGameplayDestructible_rollbackLineDeath` | `EspNativeGameplayDestructible_rollbackLineDeathBase` fait le rollback de ligne, puis façade publique `rollbackLineDeath` annule uniquement un intent pending de ligne correspondante et rollback réussi. `EspNativeGameplayDestructibleTurn_flush` reste différé, avec retry fail-closed si le producteur de tour est occupé. |

Ordre invariant : **mutation → animation OU rollback**, et pour la porte bloquée **mutation → lease rollback → commit attaque → flush du tour monstre**. Aucun changement volontaire PAK/ZIP, framebuffer, audio, RNG, calcul de combat, sauvegarde ou état BSP. `shapeData == mediaTexels == NULL`.

L'inventaire ELF vérifié en CI passe de **19 à 16 wraps** en normal/inverted/trace, et de **22 à 19** en bringup ; `EspNativeGameplayFrame_renderTurn`, `EspMapRuntime_getLine` et `EspMapLineState_view` restent inchangés.

## Validation logicielle sur HEAD code

- [CI push SUCCESS #44421742410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421742410)
- [CI pull_request SUCCESS #44421812716](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421812716)
- Oracle `ESP32/test/native_line_door_transaction_boundary_host.py` : cinq **corps de fonctions C réels** extraits des sources firmware, y compris mutation de ligne brute, façade d'animation, armement de mort, rollback et flush du tour. Scénarios nominal/inactif/fail-closed, refus d'animation + rollback réussi/échoué, contournement animation pour la porte bloquée, armement et annulation ciblés, requête différée occupée + retry. **12 mutants adversariaux rejetés**, scan 178+ TU, inventaire réel sur quatre ELF Xtensa ; suites historiques conservées. Ce n'est pas un test hardware des erreurs injectées.

## Validation matérielle reçue : vrai classic CYD

**Fichier :** `platformio-device-monitor-261119-014948.log`. **3 124 lignes / 402 864 octets / SHA256 `a1e9fb42518a938f40011468107eace8fb8c6d2b7e0f18adc9bfd67361f0b13b`**.

Le moniteur confirme un **ESP32-D0WD-V3 / dual-core 240 MHz, flash 4 194 304 B, 0 PSRAM**, logique 160×120 RGB565 (**38 400 B**) et TFT 320×240 en nearest-neighbor ×2, SD montée et PAK indexé 241 entrées.

Parcours réellement exercé :

1. Démarrage MENU → NEW GAME → prologue → **Entrance** `/intro.bsp`, gameplay natif complet, caisses, ramassages clignotants, dialogues scriptés/standalone et rotations/mouvements.
2. Quatre paires de portes animées en tout : **8 `DOORANIM ARM` et 8 `DOORANIM COMPLETE`**, avec **4 `HOLD` + 4 `RELEASE` + 4 `POST-MONSTER-COMPLETE`**, fermeture logique et collision dès le HOLD puis publication visuelle après le tour. Quatre `DOORANIM SNAP` non régulières hors animation normale. Ligne 275, 352 et 234 (avant EXIT) ; ligne 113 (après LOAD).
3. **Porte bloquée réellement détruite à la hache :** `[ACTIONENGINE] TRACE seq=140 weapon=0 distance=1 tile=686 ... line=201 type=12 subtype=3 route=JAMMED_DOOR_CLEARED` ; `[DESTRUCTIBLETURN] ARM n=1 line=201 eventTile=686` ; `[DESTRUCTIBLE] HIT ... open=0->1 rngConsumed=1`, `[DESTRUCTIBLE] COMMIT ... message="Door cleared!" xp=1-deferred ... rollback=closed` ; `[DESTRUCTIBLETURN] REQUEST n=1 ... taggedSeq=d00000c9 rollbackWindow=closed` puis `[MONSTERTURN] ORDERED-DISPATCH reason=PASS_TURN turnToken=59` et `[MONSTERACTIVESEQ] COMPLETE turn=59 ... delivered=1`. Aucun double armement/double request de cet événement.
4. Première session → System HUB **EXIT double sélection** → `RESIDENTRESET empty=1` → menu. Carte principale **LOAD V11 slot04** (checkpoint 5 604 B), état map+monstres+topologie+overlay repris exactement, `REPRIME-HUD refresh=pending clear=ready`, `ENGINESESSION RESUME checkpoint=restored` ; gameplay/portes/combats continuent, puis deuxième System EXIT double sélection, nouveau nettoyage complet et retour menu.

**Compteurs exacts :** `VIEWANIM END=91`, `VIEWANIM FRAME=117`, `PLAYERRES COMMIT=24`, `DIALOG OPEN=12`, `DIALOG CLOSE=12`, `DIALOGCHAIN RESUME=7`, `SFXGEN START=34`, `SFXGEN END=34`, `SFXGEN DROP=0`, **2× RAMBUDGET RESERVE HEADROOM_OK**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY resident=empty**, **2× ENGINESESSION READY shapeData=0x0 mediaTexels=0x0**. Aucun `panic`, `Guru Meditation`, WDT, `DOORANIM FAILED`, `MOVEEVENT FAILED` ou `ACTIONENGINE FAILED` relevé.

**Audio observé, hors scope :** **54 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`** : 26 pendant NEW GAME (première occurrence ligne 1473), 28 pendant/reprise et sortie de la deuxième session, **contrairement aux précédentes captures où les overflow étaient seulement après LOAD**. Cela relève du problème déjà suivi dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377) ; **34 SFXGEN START/END et 0 DROP**, 16 lignes STREAM avec `underflows=0`, cinq `ENTRANCEMUSIC FINAL` avec `underruns=0`, `recoveries=0`, `gapsOver90us=0`. Ne pas en conclure un dropout audible, ni introduire un correctif audio dans RC15. [#382](https://github.com/Kharn27/DoomRPG-RE/issues/382) et [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) demeurent hors périmètre.

## Limites, conclusion, politique de fusion

**PASS matériel borné RC15** : chemins nominaux des façades OPENLINE, animation et HOLD/RELEASE, destruction à la hache et **exactement une demande différée de tour**, LOAD V11 et nettoyage sont prouvés sur CYD. **Non prouvés par ce log :** refus de programmation d'animation/rollback forcé, annulation du pending destructible, saturation du service de tour et retry, écriture SAVE nouvelle ou LOAD directement depuis System HUB, CHANGEMAP/WAIT_STATS, panneau inversé et comparaison pixel-golden. Les comportements d'échec sont testés en C host, sans les attribuer au CYD. L'absence de `DESTRUCTIBLETURN CANCEL` ne constitue pas une régression, car aucune transaction de destruction n'a échoué pendant ce parcours.

**Après test :** exclusivement ce rapport et la mise à jour des deux index `PORTING_STATUS.md` et `DOCUMENTATION.md` ; aucun changement au code firmware déjà testé. Exiger double CI documentaire finale SUCCESS, vérifier HEAD/main/mergeabilité, fusionner #388 seulement sur autorisation explicite de l'utilisateur (présente dans la demande du 19 novembre). Puis relire le SHA réel du nouveau `main`.



---

<a id="record-9155574f296d861f"></a>

**Retained source:** `ESP32/MILESTONE_PR395_ARCH_RC18_TRANSITION_HANDOFFS_CYD_PASS.md:1`

# ARCH-RC18 — handoffs PAK/flash et callback tactile sans GNU --wrap : PASS CYD borné

- PR : [#395](https://github.com/Kharn27/DoomRPG-RE/pull/395)
- Base exacte d'origine : `main=95ba27cfd486639f8a03e324aedd380956b21388` (après #393). Code HEAD testé par contexte : `69158c99ce63c24f95de940641bc88b4f81e52ca`.
- Double CI **sur ce code** : [push 44533381922](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533381922) et [PR 44533391533](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533391533), **SUCCESS**, 218/218 étapes chacune, quatre firmwares, oracles/ELF.
- Matériel : **classic CYD ESP32-2432S028R**, ESP32-D0WD-V3, 4 MB flash, **sans PSRAM**.
- Capture : `platformio-device-monitor-261119-145206.log`, **2957 lignes, 389231 octets**, SHA-256 `a0a54972b34acf643123a21f37a861995c5fd0d83ff004cbc684d72b72d84ab2`.
- Verdict : **PASS matériel fonctionnel strictement borné**. Le Serial n'imprime ni SHA du firmware ni env PIO exact : attribution au code de #395 par contexte et CI, pas identification binaire indépendante.

## Frontière RC18

Deux GNU `--wrap` supprimés, **12 → 10 en production/normal/inverted/trace ; 15 → 13 en bringup**.

1. `EspAssetPack_residentBegin` : façade publique sous propriétaire de préflight flash `esp_asset_pack_perf_probe.cpp`, et corps de transaction PAK renommé `EspAssetPack_residentBeginBase` dans `esp_asset_pack.cpp` ; maintien de l'ARM map-flash, du teardown cache sur erreur, de la progression et du fail-closed.
2. `PlatformInput_setTapCallback` : façade publique de l'adaptateur menu natif, `PlatformInput_setTapCallbackBase` au pilote XPT2046 ; priorité WAIT_STATS/NULL, release et double-tap MENU_MAIN conservés.

Tests host RC18 compilant les vrais corps C++ de transactions PAK, callback et menu ; branches refus/rollback/gate/passthrough/NULL WAIT_STATS et inventaire ELF 10+3. Aucune modification du PAK, assets, renderer, RNG, entités, framebuffer, sampling tactile, audio ou allocations.

## Témoins matériels observés

1. Boot normal : `PSRAM: 0`, écran logique 160×120, PAK indexé, menu peint. Choix Options/VIDEO/THEME, retour Options puis MENU_MAIN via deux taps ; `MAINBACK READY`, puis NEW GAME/INTRO.
2. INTRO, chargement natif Entrance `/intro.bsp` : `MAPFLASH ARM map=1 active=1 verified=1 reused=1` ; session fraîche visible, chargement terminé, `HEADROOM_OK`.
3. Gameplay puis System HUB EXIT → `RESIDENTRESET ... released=18008 ... empty=1` → `SYSEXIT MENU-READY`. Retour menu opaque puis **LOAD V11** `/sd/DoomRPG-ESP32-slot04.sav`, **5604 octets** ; états ressources/bytecode/lignes/topologie/positions/monstres restaurés, `ENGINESESSION RESUME-VISIBLE`, deuxième `MAPFLASH ARM ... verified=1 reused=1` et deuxième `HEADROOM_OK`. La capture finit en session restaurée active ; aucun deuxième EXIT montré.
4. Sur les deux sessions : **83 `VIEWANIM END`**, **12 `DOORANIM ARM/COMPLETE`**, 6 `HOLD` + 6 `RELEASE` + 6 `POST-MONSTER-COMPLETE`, 4 `SNAP` non réguliers, **7 `DIALOG CLOSE`**, **20 `PLAYERRES COMMIT`**, **60 `MONSTERACTIVESEQ COMPLETE`**, 10 `MOVEEVENT COMMIT`. Les séquences de fermeture différée sont visibles sur le vrai jeu.
5. Audio : **50 `SFXGEN START` et 50 `SFXGEN END`**, 25 `SFXP1 MIX`, **4 `AUDIOINTENT AUDIT`** : `queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 pending=0`. Aucun `SFXGEN DROP`, aucun underrun/underflow/recovery non nul détecté.
6. RAM : **2 `RAMBUDGET RESERVE ... advisory=HEADROOM_OK`**, heap8 de jeu ~55–60 KiB observé, plus grand bloc ~40–45 KiB selon phase ; plusieurs `shapeData=0x0 mediaTexels=0x0`. Pas de panic, WDT, assertion fatale, corruption heap ni `DOORANIM FAILED` dans la capture.

## Limites et discipline

- **Aucun `WAIT_STATS` ou `CHANGEMAP` démontré** par cette capture ; la branche NULL WAIT_STATS, le refus/rollback artificiel PAK/flash et la fidélité exacte des callbacks en cas d'erreur relèvent des tests hôtes/CI.
- La capture ne démontre pas une écriture SAVE V11 neuve, une autre carte, un firmware inverted, une panne SD injectée ou une mesure acoustique. Pas de certification universelle du runtime.
- Pendant l'analyse, `main` a avancé avec des commits parallèles audio à partir de la base originale ; vérifier la comparaison/merge GitHub actuel avant fusion, ne pas écraser le travail concurrent.
- **Après PASS matériel, ne committer sur #395 que documentation**. Re-vérifier les CI finales et le contenu de la PR. Après fusion, relire `main` et repartir de son SHA réel pour RC19.




---

<a id="record-43824fd83483906f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:23`, `ESP32/DOCUMENTATION.md:23`

## GAME-GIVEMAP P1 — nine terminal runner PASS, normal gameplay pending (8 December 2026)

[PR #526](https://github.com/Kharn27/DoomRPG-RE/pull/526), [physical evidence](MILESTONE_GAME_GIVEMAP_P1_PENDING_CYD.md), issue #525. Embedded SHA `a0c9415b3631da878ad37eebfe1f949741e0644b`, inverted runner, one cold boot 261208-004035. SCRIPTS DIALOG 13/13 + FULL 111/111 (30 suites), 124/124, zero fail/skip/unsafe. All nine original GIVEMAP closures 18/18; Sector1 prefix committed on dialog publication, BACK retains reveal and suffix rolls back exactly; Sector5 missing targets217/248 handled no-op and state0 repeat. All 26 modal cases exact heap reclaim; FULL107/111 exact, four other cold deltas total708 B. Targeted min heap53320/largest36852/stack2348; FULL46932/36852/1388. Original PAK oracle and both CI runs 47941965668/47941974051 SUCCESS. No new profile, PAK or SAVE format change. Normal spatial SELECT and persistence pending; not production acceptance or merge-ready.




---

<a id="record-10dda154485998d1"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:120`, `ESP32/DOCUMENTATION.md:116`

## GAME-COMPLETE-SCRIPT FINAL-SYNC — delivery scope, CI/CYD pending (6 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), issue [#484](https://github.com/Kharn27/DoomRPG-RE/issues/484), [integration protocol](MILESTONE_GAME_COMPLETE_SCRIPT_FINAL_SYNC.md). Main `0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e`; historical script head `fb7dd0ae0f16b7a29eef2130599e55a64324a1ca`, physical modal baseline `9fdf264baa12e81363990f43ac6fb328feb758db` (193/193 on firmware f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c, CI 46993019317). Preserve all accepted script production and 63 runner cases plus 2 main LCD cases (FULL 65). Keep validated first-sight publication fix and main death-preview pump; separate later WAV route, lazy/direct-ring scratch, scripts_audio and audio_memory into archive/gc-script-audio-p2-20261203, no weakened audio thresholds or historical evidence. Corpus CI fetches the exact already supplied PAK at its pinned historical commit with SHA256 verification; PAK not in delivery tree. Historical report audio witnesses retained for archived captures. New integrated binary and CI not yet certified. Do not start new script milestone before delivery. No main merge in this operation.




---

<a id="record-0fbe2ec482da01fb"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:140`, `ESP32/DOCUMENTATION.md:136`

## PERF-LCD-REGION P8 — real Automap ownership CYD + CI PASS (3 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P8 evidence and P9 final validation gate](MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md). Tested SHA `e51172749082ebe02314d0d2a77d6ee32293f1a4`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. CI push46988940078 / PR46988950405 SUCCESS. One inverted boot, 1+52+52=105/105 PASS, zero FAIL/SKIP/UNSAFE. Three real Junction Automap owner round-trips: cache invalid, world queue rejected, one non-periodic full return then partial, exact player/pose/immutable runtime, empty queue. Two endurance runs 2310 presents, 302236160 B transmitted / 52579840 B saved (14.819%, excludes independent write); 2/2 rollover/recovery. State2356 B, 104 exact heap handbacks and one known first SD -200 B, eleven lazy-owner +7024 B, final113472 B; sampled min65080 largest40948 stack2124. No physical audio service, optical/GRAM readback, user checkpoint or exhaustive dynamic parity claim. Production transport P6 unchanged by P8. P9 is the final real gameplay acceptance gate, no new LCD code/adapter required on present evidence. Pickup cadence and monster visibility remain separate open TNR investigations; do not mark either fixed. No merge authorization.




---

<a id="record-9dafdeb43e2f2d4d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:184`, `ESP32/DOCUMENTATION.md:180`

## GAME-COMPLETE-SCRIPT P1/P2-R — common modal runner CYD PASS (3 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P2_RUNNER_PENDING_CYD.md). Tested f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c, CI [46993019317](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46993019317) SUCCESS. One inverted POWERON_RESET, isolated dialogs4/4 then FULL63/63 three times =193/193 PASS, 0 FAIL/SKIP/UNSAFE. 56 original modal subcases across 16 real resident leases, exact player/script/world/RNG rollback, 12 WAIT minima met, journal1272B reclaimed 16 times. Baseline1864B transient. Heap initial114328 final114128, sampled min56216 largest36852 stack2012;192 exact cleanups, first SD transaction200B; idle delta -432B vs P3e-R. MAPFLASH erase/write zero. Audio intents only; no spatial SELECT, physical playback or save bytewise proof. Main unchanged.




---

<a id="record-ecc328c2ad29c158"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:188`, `ESP32/DOCUMENTATION.md:184`

## GAME-COMPLETE-SCRIPT P3e-R — common live LCD preview CYD PASS (3 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3E_RUNNER_PENDING_CYD.md). Tested 05aea29f7edafc9adcbaf32f0d40a9a8b13b0116, CI [46985628200](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46985628200) SUCCESS. One inverted boot, isolated preview2/2 then FULL59/59 twice =120/120 PASS, 0 FAIL/SKIP/UNSAFE. Real header entry Sector7/Reactor, 180 raw GOTO,177 destinations,531 LCD presentations,18 classified arrival descriptors,177 exact pose rollbacks. Each map all destination views changed; no arrival executed. Snapshot1316B transient. Heap initial114760 final114560, sampled min60676 largest49140 stack2124;119 exact cleanups and first SD transaction200B. Idle delta -448B vs P3d-R. MAPFLASH erase/write zero. No audio service or save proof beyond isolated save suite. Main unchanged.




---

<a id="record-f711988edf539780"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:192`, `ESP32/DOCUMENTATION.md:188`

## GAME-COMPLETE-SCRIPT P3d-R — common GOTO pose runner CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3D_RUNNER_PENDING_CYD.md). Tested 04ad6e529f06eee4d8422e42393266985f4d1fba, CI [46982614711](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46982614711) SUCCESS. One inverted boot, isolated pose 2/2 twice and FULL57/57 twice = 118/118 PASS, 0 FAIL/SKIP/UNSAFE. 240 actual GOTO operand transactions/rollbacks, 1200 rejection checks, 4 adjacent replacement checks. Transaction176B. Cold pose heap97700 largest65524 stack5212; full sampled min62252 largest49140 stack2124. Idle115208->115008, 117 exact cleanups and one first SD transaction200B; idle delta -48B vs P3c-R. No arrival/render/WAIT/audio proof from pose suite. No cumulative loss, main unchanged.




---

<a id="record-2ff4ff1d4487f0a9"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:196`, `ESP32/DOCUMENTATION.md:192`

## GAME-COMPLETE-SCRIPT P3c-R — common cursor runner CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3C_RUNNER_PENDING_CYD.md). Tested 78842bb5578104a97f0bdcdb05227401995bcfb2, CI [46975765867](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46975765867) SUCCESS. Single inverted boot: two isolated cursor 3/3, two FULL 55/55 = 116/116 PASS, 0 FAIL/SKIP/UNSAFE. Four exact repetitions of nine original scenarios, cursor236B, census60 GOTO/3 TRIGGER/1 PORTAL; nested67 removed bits, exact rollback. Cold cursor heap97200 largest65524 stack5228, full sampled min62300 largest49140 stack1836. Idle115256->115056 (one SD transaction200B), 115 exact cleanups. Runner idle delta -432B vs P3g-R; no cumulative loss. Effects modeled, no real arrivals/WAIT duration/portal/audio claim. No MAPFLASH writes. Main unchanged.




---

<a id="record-616ab8de86960ff5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:200`, `ESP32/DOCUMENTATION.md:196`

## GAME-COMPLETE-SCRIPT P3g-R — common runner Sector7 CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3G_RUNNER_PENDING_CYD.md). Tested `7733a8a941a534d2bc2f5df13a6df29d0181b2d0`, CI [46957806845](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46957806845) SUCCESS. Single inverted boot: isolated Sector7 cold, Reactor, Sector7 warm, three FULL 52/52: 159/159 PASS, 0 FAIL/SKIP/UNSAFE. Five Sector7 entries, 60 original corpse projections, each state0->1 linked214->202 topology19f40a1b, RAM checkpoint12 markers/816B. Four Reactor entries. Sampled heap min62732 largest49140 stack1900; idle115688->115488 after initial SD transaction then stable, 158 exact cleanups. MAPFLASH erase/write zero; no user SAVE, disk checkpoint restore, audio or live GOTO arrival claim. Main unchanged.




---

<a id="record-2179eca73152cd4d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:204`, `ESP32/DOCUMENTATION.md:200`

## GAME-COMPLETE-SCRIPT P3h-R1 — common runner cold-first CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3H_RUNNER_PENDING_CYD.md). Tested `868065ffc7bf481c72eb850d5abc586cf8751a2f`, CI push [46954626037](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46954626037) SUCCESS. Inverted CYD, single POWERON_RESET, isolated Reactor first, six FULL 51/51 and another isolated Reactor: 308/308 PASS, 0 FAIL/SKIP/UNSAFE. Eight real Reactor entries/session/reclaims, exact script/world, empty string2, original event4 global83, no spawn override. Heap sampled min67536 largest53236, stack HWM min1900; idle116128 before first SD save-isolation transaction then115928 stable. No user SAVE, no physical audio, no checkpoint restore/transition proof. 51 registered cases, not exhaustive gameplay. No main merge.




---

<a id="record-d2fa298da164f4b7"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:212`, `ESP32/DOCUMENTATION.md:208`

## GAME-COMPLETE-SCRIPT P3g — Sector7 original entry: CYD + CI PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence and scope](MILESTONE_GAME_COMPLETE_SCRIPT_P3G_PENDING_CYD.md). Tested candidate `0761bf7fce5c3c2a9ec0580a927b5b60343f8486`, CI 46877676365 both jobs SUCCESS. Original Sector7 event53 14 commands / 12 corpse replacements, state0→1, linked214→202, topology19f40a1b, 12 checkpoint markers/816B. P1/P2 7/7 each, P3c 3/3, P3d 2/2, P3e 60/59/6/177 exact, P3f ACK 3/3. Final heap8 108268 largest86004 stable. Sector5 audio reserve still rejected (45068/46080), unchanged guard. Reactor pre-entry only, arrivals classified only, no SAVE/SD roundtrip or general live opcode34 claim. Main unchanged; draft campaign continues.

---




---

<a id="record-21871e75c68019ac"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:218`, `ESP32/DOCUMENTATION.md:214`

## GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS (1 décembre 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [preuve et limites](MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md). Candidat associé au test `9f44d5dcc938f225224c913153c127f71e99ef5e`, CI 46653046601 SUCCESS. Serial 261201-144921 SHA256 cdadb813526a63c66394d3a03f48b82e3ff397f1015f4e8348dcfe0cc7914b79. P1 7/7 + P2 7/7, quatre BSP réels (9,3,6,10), armure9 refusée/15→5, crédits19 refusés/31→11→31, notebook53→80, soin18→30, WAIT minima1000/500/300 observés1180/631/471ms. Dialogue final event44 cmd6 FASTFORWARD/CLOSE input3 packOpen0 après MESSAGE en attente, suffixe state2, plus aucun ACTIONFEEDBACK FAILED. Journal1256 B, libération1272 B exacte quatre fois, heap8 final53724 largest34804 stable, RNG exact, framebuffer38400 B, NULL shapeData/mediaTexels. P2 premier essai 6/7 conservé dans le milestone. Sector5 SFX-only ring refusé de nouveau (45132 vs46080, déficit948 B), réserve maintenue; pas de claim audio fonctionnel sur cette carte. Test direct des scripts, pas de SELECT spatial ni roundtrip V11 / hash SD; entrée verrouillée volontairement à la fin, reboot et profil normal requis. Portée WAIT bornée, pas de généralisation de toutes les commandes. CI et CYD valides pour ce SHA, intégration main courant distincte, pas de merge automatique.

---




---

<a id="record-c41bc70b6a3a2f66"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:224`, `ESP32/DOCUMENTATION.md:220`

## GAME-COMPLETE-SCRIPT P1 — Junction doctor : CYD PASS 7/7 + CI PASS (1 décembre 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), issue #484, [preuve et limites](MILESTONE_GAME_COMPLETE_SCRIPT_P1_PENDING.md). Candidat associé au test `8bd6cfa4b16f946b57fa73eaa94076d6e97b18f2`, base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`. PAK 13 BSP/906 événements/3102 commandes/36 IDs. Junction V11 slot01, CRC 4a2c5800, arena bc432a0f. Probe dédié : 7/7, santé 28→40/40 (+12 sur demande 100), rollback exact, cycle 0→1→2→3→0, soin à 40/40 sans dépassement, STORE ouvert/fermé sans achat, snapshots restaurés, RNG exact, aucun SAVE appelé. SFX 5134 mixé 2 fois, 11466 samples chacun, confirmé audible par utilisateur; zéro underrun observé. Journal 1252 B, heap8 55816→57084 libération exacte 1268 B avec overhead, largest40948, NULL shapeData/mediaTexels, framebuffer 38400 B. CI 46635010406 : tests hôtes + 5/5 mutants PASS, cinq builds SUCCESS, audit ELF FAIL car configuration dédiée nettoie répertoire commun; correction CI par build_dir séparé, aucun fichier firmware modifié après test. CI finale push 46642982991 SUCCESS (P1 seul). P2 en cours sur la même branche, [P2 validé ensuite](MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md). Pas de preuve de parcours spatial SELECT ni de roundtrip V11 après mutation; timer visage legacy, file messages occupée, WAIT général et DECSTAT/REQSTAT armure restent distincts. Pas de merge automatique.

---




---

<a id="record-be99ae9cfed240d3"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:612`, `ESP32/DOCUMENTATION.md:589`

## ARCH-RC12 — Dialog/NOTE/EventChain : **3 wrappers retirés, double CI + PASS matériel CYD borné** (18 novembre 2026)

[PR #383](https://github.com/Kharn27/DoomRPG-RE/pull/383), [rapport matériel détaillé](MILESTONE_PR383_ARCH_RC12_DIALOG_TRANSACTION_CYD_PASS.md). Base exacte `main=35b45f570fe570ae4b1c75153a1b900cc2213f2d`, code HEAD validé selon le contexte du test `cf8c3f520b6b2b2e74b614071a44e2174b6e723f` (**le Serial ne donne ni SHA Git ni env PlatformIO**). Suppression groupée des 3 GNU `--wrap=EspNativeGameplayDialog_begin/resume/rollbackResume` au profit de `EspNativeGameplayNotePrefix_beginDialog` et `EspNativeGameplayEventChain_resumeDialog/rollbackDialogResume`, en conservant l'admission NOTE, preflight, masque et journal transactionnel + les leaf Dialog brutes inchangées. `renderTurn/getLine/view` conservés. Inventaires quatre ELF **27/27/27** normal/inverted/trace, **30/30/30** bringup. Double CI de code [push #44385792838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385792838) / [PR #44385807550](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385807550) **SUCCESS** : 178+ TU, vrai corps NOTE C + 11 mutants rejetés, vrai EventChain + WAIT et refus de métadonnées falsifiées, empreintes SHA historiques F18/F19/F24/F27 inchangées.

**Capture CYD** `platformio-device-monitor-261118-212921.log` **2507 lignes / 340277 octets / SHA256 `469273ee2983d6282fab6631c3e395524c720fefae31353d478ea19fae4aac95`**. NEW GAME Entrance → EXIT/MENU puis LOAD V11 slot04 (5604 B) → combat/mort → MAIN : **4 ouvertures scriptées** (3× opcode8 SELECT, 1× opcode26 MOVE), **1 standalone**, **5 CLOSE**, **1 BACK cancel sans mutation**, **3 DIALOGCHAIN RESUME** (2× opcode19, 1× opcode11), dont **event60 : 3 commandes, SHOW=1, state=2, removed=1, snapshot topologie 2408 B**. **70 VIEWANIM END / 98 FRAME** toutes présentées/stables ; **10 DOORANIM COMPLETE**, **5 fermetures différées**, **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1 et SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`, aucun panic/WDT/preview fallback. **NOTE, WAIT et rollback sur faute injectée non exercés physiquement**, gardés côté CI ; PASS borné, non exhaustif.

**Hors scope documentés dans les issues existantes** : [#377 AudioIntent](https://github.com/Kharn27/DoomRPG-RE/issues/377) **38 overflows FIFO** (uniquement après LOAD) ; [#382 audio](https://github.com/Kharn27/DoomRPG-RE/issues/382) **513 underflows musicaux / 1 recovery / un `SFXGEN DROP id5099`** pendant LOAD (NEW GAME 0/0), aucune causalité RC12 démontrée ; [#371 tonneaux](https://github.com/Kharn27/DoomRPG-RE/issues/371) inchangée. Aucun correctif hors scope, pas de nouvelle issue redondante. **Après PASS matériel, rapport et index uniquement docs-only**, puis double CI avant merge.

---




---

<a id="record-d39f66b512568120"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:634`, `ESP32/DOCUMENTATION.md:611`

## ARCH-RC10 — paire de wrappers previews ROTATE/MOVE retirée : **PASS CYD double session, portes + strafe + LOAD V11 + EXIT** (18 novembre 2026)

[PR #375](https://github.com/Kharn27/DoomRPG-RE/pull/375), [rapport matériel détaillé](MILESTONE_PR375_ARCH_RC10_DYNAMIC_PREVIEW_CYD_DOOR_PASS.md). Basée sur `main=7edfee78dee979382dda9c3816152634b7e12e78` ; HEAD code testé selon la séquence utilisateur `4d9483dd084f4a3929817afe6ded896674c240bf` (le Serial n'encode pas son SHA ni l'environnement PlatformIO). Deux `--wrap` (`EspNativeGameplayFrame_renderVisualPose/Move`) retirés, désormais appels explicites `EspNativeDynamicLineRender_renderVisualPose/Move`, avec scope dynamique begin/end préservé, `shapeData/mediaTexels==NULL`. Double CI code SUCCESS (push #44292648334, PR #44292656849), 178 TU réelles, 4 vrais corps C, 11 mutants rejetés, 4 ELF Xtensa, inventaire de wrappers normal/inverted/trace=32/32/32, bringup=35/35/35.

**CYD test 1 —** `platformio-device-monitor-261118-154229.log` (858 lignes, 117532 B, SHA256 `b772e042053cacd5ff7b1fc1bfde056655e70b117c6a4051abb573e6ba985fb9`) : Entrance NEW GAME, porte 275 ouverte 3 fois / fermée 3 fois, trois HOLD→RELEASE différés, 38 frames VIEWANIM présentées sans fallback ; fin en pleine partie, pas de HUB/EXIT ni de strafe après ouverture.

**CYD test 2 —** `platformio-device-monitor-261118-155514.log` (**1642 lignes, 221611 B, SHA256 `adce62869d08271ede1e2df2a39f8485f7505eb73d4788b0722c3d2c254bae19`**) : deux sessions Entrance (NEW GAME puis LOAD V11 slot04, 5604 B / 30 monstres / topologie & position exactes). **33 END / 48 FRAME de previews toutes `rendered=yes presented=1 gameplayStable=yes`** : 8 rotations/16 frames, 18 axiales/18 frames, **7 strafe/14 frames**, y compris strafe après ouverture des portes et à travers la porte ouverte. Deux portes régulières (lines 275, 113), **3 ouvertures + 3 fermetures à 4 frames** avec 3 fermetures différées après tour monstre ; deux bloqueurs collision pour porte 275 fermée, sans turn advance. Deux portes non régulières 111/112 `SNAP` volontaire, sans animation 4 frames. **2× `RESIDENTRESET ... released=18008 empty=1`, 2× `SYSEXIT MENU-READY ... resident=empty`**, sans écriture sauvegarde ; **2× `ENGINESESSION READY`**, **2× `TRANSITIONLOAD RELEASE progress=100`**, **2× `RAMBUDGET HEADROOM_OK`** ; jeu heap8 ~59772–60264 B / largest8=45044 B en captures `ALIVE`, zéro `VIEWANIM FALLBACK`, `DYNAMICLINES PREVIEW-DEFER`, Guru/panic/WDT, zéro underrun/recovery des streams audio et FINAL.

**Anomalie hors scope isolée AVANT fusion :** 12 × `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16` pendant le LOAD V11 et l'EXIT ; file d'intentions historique, **pas une preuve de son audible perdu**, suivie dans [issue #377 AUDIO](https://github.com/Kharn27/DoomRPG-RE/issues/377). [Issue #371 tonneaux](https://github.com/Kharn27/DoomRPG-RE/issues/371) sans rapport et non modifiée.

**Frontière du PASS :** les scénarios matériels constatés sont validés, pas une campagne exhaustive, ni une empreinte framebuffer golden, ni la correction des bugs audio/tonneaux. En parallèle, `main` a avancé à `b648b33b27dbefe28c7691ac4752456dc4f2e7b2` via BUILD-C1 PR #374 ; les nouveautés BUILD-C1 du workflow/PlatformIO doivent être combinées **sans supprimer leurs fixes**, avec nouvelle double CI sur le HEAD intégré avant merge. Le hardware ne certifie pas automatiquement cette combinaison de branches.

---





---

<a id="record-51ef0e948ea82527"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:679`

## ARCH-RC6 — reset d'input transition-first sans linker --wrap : PASS CYD (17 novembre 2026)

[PR #367](https://github.com/Kharn27/DoomRPG-RE/pull/367), [milestone complet](MILESTONE_PR367_ARCH_RC6_INPUT_RESET_BOUNDARY_CYD_PASS.md). Départ vrai `main=70de375aa7cacb0650ff5bb8001f904b8a053e27`, code testé `6a2c7a2a477cd9255ba17f1dd5ee09e44dd14089`. Suppression unique de `--wrap=EspNativeGameplayInput_reset` : appel direct de `EspNativeGameplayTransition_reset` avant remise à zéro de l'intention input ; lien **fort en firmware**, faible seulement dans tests hôte autonomes. Oracle C de source réelle : 3 modes de liaison/3 resets chacun + 7 mutants négatifs. Double CI sur code [push 43995807158](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995807158) / [PR 43995814330](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995814330) SUCCESS. Vrais ELFs Xtensa déclaration/liaison/appel-témoin **40/40/40** normal/inverted/trace, **43/43/43** bringup. Capture CYD TFT alternatif `platformio-device-monitor-261117-025241.log`, 1481 lignes SHA256 `10c25dab4a494307119ce3fe17171131bbd66aadb68c87612474030a3199852a` : nouvelle partie Entrance avec dialogue+HUB+EXIT, puis LOAD V11 slot04 5604 B avec portes/Malwrath/combat+HUB+EXIT ; 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× `MAPFLASH REUSE HIT`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RAMBUDGET HEADROOM_OK`, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY resident=empty`. Audio final 0 underrun/recovery/gap>90us et `heap8After=127052` identique à deux reprises ; aucun panic/WDT ni REFRESH-FAILED. **PASS matériel borné** : pas de WAIT_STATS/CHANGEMAP exercé ni de PIXEL golden/re-stage flash. Après PASS, docs-only, CI HEAD documentaire avant fusion. **Nouvelle cadence souhaitée : lots de plusieurs wrappers cohérents par PR/test CYD, jamais 40 flashes successifs.**

---




---

<a id="record-eeca5e2ba745a66d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2279`

## PR #221 — PASS_TURN sur automap et mort depuis la carte : PASS CYD ciblé (19 octobre 2026)

**Dernier SHA de code éprouvé sur le vrai classic CYD, firmware normal `esp32-cyd` :** `c7faa293a702d2a259e51faa8a17b174fe896e32`, branche `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221). Base GitHub `main 90cb0d054e9ec234690c27935e68a19cc805a464`, non modifiée. **CI du même code :** [push #39324723379 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324723379) et [PR #39324731800 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324731800) ; tests C du vrai exécuteur `pass_turn_automap_host`, contrôle de routage, autres hosts, builds `esp32-cyd`, bringup/trace et audits ELF. **Statique normal : RAM 49 536 B, Flash 825 645 B** ; bringup 49 688 / 846 469 B, trace 49 584 / 842 409 B.

**Cause et frontière native validée :** avant ce correctif, `PASS_TURN` sur la carte était routé vers `AUTOMAP-IGNORE` : aucune avance de tour malgré les taps. Le `switch` résident partage maintenant le même exécuteur `EspNativeGameplayPassTurn_execute` qu'en vue `WORLD` : traitement de la case courante type 10/11, puis **une** demande de tour au propriétaire `MonsterTurn`, sans quitter l'automap. La présentation reste exclusivement à la carte ; `Turn passed.`, HUD 3D et flash 3D ne peuvent repeindre son écran. Un danger de sol non létal sur `PASS_TURN` peut publier son intention `AUTOMAPDAMAGE` uniquement **après** acceptation du tour ; si celui-ci échoue, rollback de PlayerState et aucune alerte. Le danger létal délègue à `PlayerDeath`. Les branches hazard et rollback sont couvertes côté host ; la session matérielle ci-dessous n'a touché aucun type 10/11.

**Témoins CYD du code `c7faa29` :**
- Séquence `AUTOMAP-OPEN` puis `PASS_TURN` **seq=14, 20, 21, 22, 23, 26, 27, 28, 29** : `[PASSTURN] REQUEST ... monsterTurn=requested`, `[RESIDENTGAMEPLAY] AUTOMAP-PASS status=0 turn=requested-or-lethal map=retained`, `[MONSTERTURN] ORDERED-DISPATCH reason=PASS_TURN` ; `activeCount=24`, `MONSTERACTIVESEQ BEGIN/COMPLETE`. Le joueur confirme « Pour moi c'est clean ». Les `PASS_TURN` n'étaient donc pas des actions UI décoratives ; les ennemis agissent réellement sur l'automap.
- Coups réels en `PASS_TURN` : `sprite=6`, attaques réussies et esquives (`MISS-COMMIT`), final idle visuel avant `COMMIT`. Exemple `seq=20` / `probe=5` : `HP 23→21`, armure `8→6`, `damageTotal=4`, `AUTOMAPDAMAGE ARM`; les phases rouge/noir puis `DONE` redonnent la carte canonique `ccdb8916`. Les probes suivants portent `damageTotal=4/6`, sans contamination de HUD 3D rapportée. La présentation `WORLD-COMPOSITOR` garde le FNV de carte en dehors des impulsions.
- Non-régressions annexes visibles : déplacement en automap `tile 181→180` avec fermeture de porte `DOORANIM AUTOMAP-COMPLETE` ; prise d'un `Armor Shard` `armor 8→12`, `PLAYERRES COMMIT` puis tour monstre normal ; fermeture `AUTOMAP-CLOSE` et `GAMEPLAYHUD REPAINT health=25/34 armor=10/23 weapon=2 ammo=38`, sans avancée de tour au seul changement d'écran.
- Coup **létal en automap** : `PASS_TURN seq=29`, `probe=12`, `HP 3→0`, `[PLAYERDEATH] ARM ... hudPixels=0` (aucun HUD 3D à peindre pendant la carte), puis `[MONSTERRETAL] LETHAL-COMMIT ... deathOwner=armed`, `[MONSTERACTIVESEQ] TERMINAL ... remaining=discarded`. `[PLAYERDEATH] PHASE elapsedMs=869 fall=complete`, puis `[PLAYERDEATH] READY elapsedMs=3010 phase=death-menu-ready frames=50 input=death-menu load=available`. `[NATIVESAVE] READABLE-SPATIAL ... slot01 ... result=valid` prouve la lisibilité du slot, **pas** l'exécution d'un chargement. Les frames de chute ne sont pas observées une par une.
- Plusieurs `[ALIVE]` entre `uptime=31909` et `82531 ms`, incluant attaques, changements de contexte et mort : `heap=179012 heap8=113768 largest8=86004` constants sur **50,622 secondes** ; SD/PAK/VIDEO/CORE/LAYOUT/PRERENDER/RENDER/MAPPINGS/MENU `ready`. C'est une stabilité observée, pas une preuve universelle d'absence de fuite.

**Limites :** aucun `HAZARDPASS` matériel puisque chaque `PASS_TURN` indique `tileTouch=none type10/11=absent` ; rollback et danger létal dans le nouveau test C, pas ce log. Aucun CRIT ni SAVE/LOAD effectif après la mort, pas de capture pixel indépendante ou impression du SHA dans les logs. Les invariants `shapeData == NULL` / `mediaTexels == NULL` ne sont pas réimprimés par cet extrait. **Code `c7faa29` gelé après PASS** : seules des éditions documentaires sont permises avant fusion par l'utilisateur. La section `bb4668b` ci-dessous reste un PASS matériel antérieur, **pas** le dernier SHA testé.

---




---

<a id="record-1c34df1d407cab3c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2296`

## PR #221 — automap, rendu exclusif et dégâts visibles : PASS CYD (19 octobre 2026)

**Code réellement testé sur classic CYD, firmware normal `esp32-cyd` :** `bb4668b25be487aa80b85f8f3ac5f3871a006acc`, branche `agent/esp32-retire-desktop-canvas-text-abi` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)). Base `main 90cb0d054e9ec234690c27935e68a19cc805a464` non modifiée. **CI du même code verte** : [push #39301322358](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301322358), [PR #39301350182](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301350182) ; tests host dont `automap_damage_host`, `damage_cue_timing_host` et `script_startup_automap_host`, builds normaux/bringup/trace et audits ELF. RAM statique **49 536 B** (soit +16 B contre `7b5a6e3`), Flash **825 129 B** ; bringup RAM/Flash **49 688 / 845 949 B**, trace **49 584 / 841 897 B**.

**Contrat natif figé :** AUTOMAP possède seule la présentation sur l'écran 160×120 ; les rendus 3D de déplacements/attaques/animation de monstre sont calculés mais ne se publient pas par-dessus la carte. L'ouverture/fermeture bascule le propriétaire d'écran au bon moment ; à la fermeture, HUD complet live (arme/munitions/HP/armure) puis world redraw ; rollback vers carte si ce redraw échoue. Les feedbacks 3D (barre haut, border/flash, indicateur de direction) restent interdits sur l'automap et leurs snapshots ne sont pas restaurés sur un autre propriétaire. Une **nouvelle intention visuelle AUTOMAP**, publiée seulement après `MONSTERRETAL COMMIT` réellement non létal, fait deux impulsions du fond noir en rouge sombre puis revient au noir, avec texte `N DAMAGE!` ou `CRIT N DAMAGE!` en haut, **N = santé + armure** selon le texte legacy. Durée maximale **900 ms**, expiration par repaint de carte sans `uncover` ni mutation gameplay, petit état borné (+16 B), aucun framebuffer/texel map-wide supplémentaire ; PAK reste backing store.

**Témoins matériels du nouveau code `bb4668b` :**
- La session suit `AUTOMAP-OPEN seq=7` puis `STRAFE_RIGHT` en contexte `AUTOMAP`, `MONSTERACTIVESEQ` avec `activeCount=24`, et `AUTOMAP-FRAME reason=WORLD-COMPOSITOR`, sans bascule 3D rapportée par l'utilisateur.
- Premier coup réel : `MONSTERTURN MEMBER-ATTACK-PROBE` puis `[MONSTERRETAL] COMMIT probe=1 playerHP=30->27 armor=10->8 message="5 damage!" damageTotal=5`. `[AUTOMAPDAMAGE] ARM total=5 critical=0 durationMs=900`; le vrai CYD présente les **phases 0, 1, 2, 3** avec FNV **`e4e48586` rouge → `dbed1196` noir → `e4e48586` rouge → `dbed1196` noir**, puis `[AUTOMAPDAMAGE] DONE` suivi du framebuffer canonique `7c0cfbc6`. Le message et le clignotement ont été expressément acceptés visuellement par l'utilisateur (« c'est nickel… j'adore »).
- Deuxième coup après `AUTOMAP-OPEN seq=11`, `STRAFE_RIGHT` et animation de porte : `MONSTERRETAL COMMIT probe=2 playerHP=27->25 armor=8->6 damageTotal=4` ; `ARM total=4`, les phases **2 et 3** sont publiées dans ce log (FNV `e1986f76` / `c1166ae6`) puis `DONE` et carte de base `ed365836`. Les phases 0/1 ne sont pas attestées pour le deuxième coup : le premier repaint après la COMMIT survient à une phase ultérieure.
- `AUTOMAP-CLOSE hudPixels=7522 worldRedraw=yes mode=world`, `REPAINT health=27/34 armor=8/23 weapon=1 ammo=12 angle=128` ; aucune `AUTOMAP-FRAME WORLD-COMPOSITOR` intermédiaire après le repaint HUD. Le joueur confirme que la transition écran/carte et l'arme conservée fonctionnent. Le feedback visuel de monstre en 3D reste supprimé **uniquement** tant que l'automap possède l'écran.
- `[ALIVE]` **27 477, 32 495, 37 498, 42 560, 47 561 ms** : `heap=179012 heap8=113768 largest8=86004` constants dans la fenêtre d'environ 20 s, SD/PAK et autres services `ready`. Ce n'est pas une mesure de fuite sur toutes les cartes.

**Portée/limites** : ce PASS couvre deux coups non létaux, les pulses/texte, l'expiration, les mouvements et la fermeture d'automap, portes et HUD. Il ne démontre pas un coup critique, deux dégâts arrivant avant expiration, un hit létal avec animation de mort *sur ce dernier SHA*, ni un screenshot/fingerprint indépendant de chaque pixel affiché. Le host vérifie aussi CRIT, le wrap d'horloge et les bornes. Les protections `shapeData == NULL` / `mediaTexels == NULL` restent invariants du moteur ; leur impression n'apparaît pas dans ces extraits. Les tests antérieurs sur la mort/LOAD restent attachés à leurs SHAs précis. Aucun résultat hardware inventé.

**Statut** : plus de correction de code nécessaire d'après ce PASS ; commit de clôture **docs-only** puis CI, et PR `Ready for review` (merge uniquement par l'utilisateur). La section historique ci-dessous décrit `813987e`, correctif post-review antérieur, **qui n'est plus le dernier SHA testé**.

---




---

<a id="record-9f77f39518955d49"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2381`

## PR #220 — animation native des sprites et des voyants de porte (19 octobre 2026)

**Branche** : `agent/esp32-native-ambient-sprite-animation`, [PR #220](https://github.com/Kharn27/DoomRPG-RE/pull/220).
**Base main vérifiée** : `16155aec8e741151c5f057e95c7fe395a15521e8`.
**Dernier SHA de code (post-review, CYD à revalider)** : `5b0439f801532cf070d8dae57f13a7345d0eea29`.
**CI du dernier code** : [SUCCESS #39179286818](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39179286818), **56 étapes** (tests hôte, builds normal/bringup/trace, audits compilés/ELF). Le commit docs-only post-correctifs `f05214e6f05a377f1131da1392a9567ce6c2f3b4` a également passé la [CI #39179545535](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39179545535).
**Statique CI normal** : RAM **49 520 B** ; Flash **822 357 B**.
Bringup : **49 672 / 843 141 B** ; trace : **49 568 / 839 109 B**.
Le **PASS matériel ciblé antérieur** porte sur le code `3b8c2135bc2f4307eaa0deb633f7314c93ea1c27` ([CI verte #39176840460](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39176840460)).
Le commit initial de clôture `09125e4706343c377c1094dd4bb7cf0da0e86e16` était docs-only ; les **deux findings P2 apparus ensuite** ont exigé le correctif de code `5b0439f8` et une nouvelle validation. Celle-ci a été reçue sous forme d'un **PASS de régression ciblé** sur le vrai CYD (voir ci-dessous). Les commits suivants sont docs-only. La branche peut revenir en revue, le merge restant du ressort de l'utilisateur.

### Périmètre livré et ownership

- Sprites natifs non-fixes animés depuis les frames du PAK sans état mutable de carte ni random gameplay : éléments de décor/armor shards 4 phases / 250 ms ; humains 2 phases / 6 s ; monstres ordinaires au repos 0/3 / 4 s ; **sous-type 4 (Phantom / Lost Soul / Nightmare) au repos 0/3 / 250 ms** conformément à `src/Render.c`. Les animations explicites d'attaque, douleur et mort gardent leur propriétaire et leur `FIXED_ANIM`.
- Les previews d'ambiance passent par le même adaptateur natif des lignes dynamiques que MOVE/TURN. Cela respecte les portes ouvertes et le remplacement de texture 9 (rouge/verrouillée) par 10 (verte/déverrouillée), sans jamais réécrire l'état d'unlock à la présentation. Cette correction a éliminé la cause du retour visuel au rouge et de l'échec `[AMBIENT] FAIL` après ouverture relevés sur une révision précédente.
- Les voyants de porte 9/10 utilisent uniquement les **quatre frames physiques PAK** de leur texture, indexées par l'horloge monotone absolue, sans réinitialisation au déplacement. Rouge : `0,0,1,2,3,3,2,1` à **360 ms/pas**, cycle de respiration **2 880 ms** ; vert : `0,1,2,3` à **144 ms/pas**, cycle **576 ms**. Le dernier raster expose masque de voyants réellement dessinés et horloge échantillonnée ; l'idle ne redessine que lorsque la phase affichée diffère, indépendamment des rafraîchissements MOVE/TURN. Aucun timer ou texel map-wide.
- Rendu seulement si besoin en phase idle, sans tour de monstre, sans activation, sans nouvelle lecture ZIP, `/DoomRPG-ESP32.pak` restant l'unique backing store ; `shapeData==NULL`, `mediaTexels==NULL` préservés. **P2 corrigée :** les candidats d'animation ne sont armés qu'après des pixels réellement écrits par le raster de sprites (y compris les copies CROSS et les glows), jamais simplement à l'admission BSP. Les sprites cachés/culled/entièrement masqués par les murs ne doivent pas entretenir des redessins idle. Cadence supplémentaire à 250 ms uniquement pour les sous-types 4 visibles. Le RNG est gardé exact, rollback et suspension d'ambiance en cas d'échec, sans masquer un échec de rendu normal.
- **21 unités C desktop exclues**, Game/Canvas/Render natifs du jalon précédent inchangés. Le legacy reste oracle de format/comportement, et non nouveau fournisseur runtime.

### Témoins CYD réels du 19 octobre 2026 — PASS ciblé

L'utilisateur a confirmé des **armor shards qui clignotent** et une **flamme animée derrière une grille à distance** au début du jalon ; puis la **conservation effective du vert après EV_UNLOCK** sur les révisions correctives ; finalement, sur la révision de code **`3b8c2135bc2f4307eaa0deb633f7314c93ea1c27`**, **« Pour moi le rouge c'est ok »** valide subjectivement la respiration lente. Il n'a pas encore donné un verdict visuel explicite détaillé sur la nouvelle cadence verte *dans ce dernier extrait* (cadence verte laissée identique à la révision antérieure).

Le dernier extrait normal `esp32-cyd` contient `[ENGINESESSION] READY map=1`, `shapeData=0x0 mediaTexels=0x0`, les `[PLAYERRES]` armor shards / medkit / bullet clip, `[VIEWANIM]` MOVE et TURN, les événements/défilements de dialogue, `[DOORANIM] ARM/HOLD/RELEASE/COMPLETE` sur la ligne 275, sans échec de rendu ni `[AMBIENT] FAIL` **dans la portion fournie**. Les trois mesures au cours de la session évoluent avec des propriétaires légitimes :
`heap8=113784` (147 s, début du segment), `112640` (~162 s), puis `110216` (fin de dialogues et ~177–182 s), `largest8=86004` constant. Cela prouve la stabilité sur ces fenêtres observées, **pas** une absence universelle de fuite.
Le firmware ne journalise pas son SHA, les logs n'en prouvent pas directement l'identité binaire indépendante. Le test n'est ni un run complet du jeu, ni une revalidation SAVE/LOAD/combats/EXIT à ce SHA. La visualisation de la cadence rouge et les chemins listés sont seuls acceptés matériellement ici.

**Observation non bloquante à isoler plus tard** : `[NATIVESPRITE] CROSS index=77 ...` est très répétitif lors des rafraîchissements idle (aucune dégradation mémoire visible ici). Envisager un lot distinct de réduction de bruit des logs sans modifier le gameplay ni le code de ce jalon après PASS.
La rencontre « zombie shotgun » sur l'essai précédent avait une attaque alternative `weapon=3` et les coups du joueur `weapon=0` (hache) ; les tirages critique/manqués sont compatibles avec les calculs legacy dans les logs. Aucun nerf ni correctif RNG engagé dans la présente PR.

### Régression CYD du correctif post-review — PASS ciblé

**Retour utilisateur** : « Ça m'a l'air ok :) », après flash et navigation sur la branche corrigée (dernier code `5b0439f8`). Extrait du firmware normal : mouvements `FORWARD` et `STRAFE_RIGHT`, `TURN_RIGHT`, entrée en dialogue opcode 26, pages et fermeture du dialogue, ramassages medkit/munitions/Fire Ext, HUD/animations de flash. Aucun `[AMBIENT] FAIL` ni incident rendu rapporté dans cet extrait ; pas de lecture abusive ZIP ni d'indicateur rouge régressé signalés. Les mesures `[ALIVE]` de `uptime=228293` à `268626 ms` sont toutes `heap8=112640 largest8=86004`, stabilité observée sur environ 40 s.

**Limites du PASS** : les tours `[MONSTERACTIVESEQ]` montrent `activeCount=0` dans l'extrait ; aucune rencontre Phantom/Lost Soul/Nightmare et aucune mesure de fréquence idle ne prouve directement le nouveau chemin rapide du sous-type 4 ou l'absence de toute recomposition invisible. Leur correction s'appuie sur l'implémentation revue + tests hôte + CI, pas sur une observation physique spécifique de cette famille. Le dernier log n'établit pas non plus le SHA exact du binaire, ni une couverture SAVE/LOAD/tous niveaux.

**Statut** : **PASS de régression matériel ciblé + CI complète verte**, deux P2 corrigées et commentées dans leurs discussions GitHub. **PR #220 prête pour revue / merge par l'utilisateur**, sans extrapolation aux familles non exposées. Aucun correctif de code postérieur à ce dernier PASS.
 Les journaux historiques du désengagement desktop restent plus bas, datés de la PR #219.

---




---

<a id="record-1516b2d5abe58e72"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3688`

## Revue PR #210 : rollback du démarrage script depuis automap (2026-10-13)

P2 confirmé : SELECT opcode 23 ferme l'automap avant d'exécuter l'interaction.
Si le démarrage retourne EXEC_FAILED/INVALID (par exemple ouverture/premier
present du dialogue refusé), le journal script restaure son segment mais le
resident redessinait seulement le monde, perdant le contexte automap.
Le resident rétablit maintenant son bit RESIDENT_MODE_AUTOMAP puis appelle
`renderAutomapCurrent`, comme les chemins dialogue/password/store adjacents.
Depuis WORLD, le rollback conserve son redraw monde. Si cette restauration
échoue, `disableGameplay` reste la frontière fail-closed ; un démarrage PAUSED
réussi garde la présentation modale, sans rouvrir l'automap prématurément.
Aucun owner/TU/header production ajouté, ni changement de crédit, RNG, WAIT,
sauvegarde ou cadence ; backing PAK et invariants NULL inchangés par ce lot.

Test hôte `script_startup_automap_host.c` : vrai resident SELECT, closeAutomap,
mode et routage de restauration ; script/action, HUD, visibilité, raster et
present sont mockés. EXEC_FAILED/INVALID depuis automap et WORLD, bits voisins,
échec de restauration/fermeture et pause réussie couverts. **Contre-épreuve :**
l'ancien code échoue sur la première assertion de conservation d'automap.
Fixture corrigé et ASan/UBSan PASS local (LeakSanitizer désactivé sous ptrace).
Les **17 étapes hôte** et la garde des exports retirés PASS local ; sur ce
poste, commandes Python exécutées avec `python3` (la CI configure `python`).
Builds normal/bringup PASS : RAM/Flash **47 680 / 805 717 B** et
**47 832 / 825 905 B** (+68 / +44 B Flash, RAM statique inchangée).
Le redraw automap réutilise son scratch de visibilité transitoire existant ;
aucune nouvelle réserve persistante. **CI distante PASS** sur le code
`363828a50557f77f8e47c164c80154b0cc193aba` : 17 étapes hôte, les deux builds
et garde des exports retirés
([push 38446227208](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38446227208),
[PR 38446235549](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38446235549)).
La clôture documentaire suivante ne modifie pas le firmware.
Les preuves CYD ci-dessous précèdent ce changement de code :
aucun PASS matériel de l'échec font/PAK/present n'est attribué à ce correctif.
Ne pas corrompre le PAK pour provoquer l'échec ; un smoke depuis automap peut
vérifier l'ouverture normale du dialogue sans valider l'injection d'erreur.




---

<a id="record-ae07ab3d37755804"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3795`

## Correction WAIT + Back tactile — PASS CYD ciblé (2026-10-13)

Retour matériel sur `fca7d04` : débit 20→10 et dialogue 26 ouverts, puis
`SCRIPTWAIT ARM` sans aucun `PRESENT/COMPLETE` pendant plus de 30 s. Le CYD
reste vivant (`ALIVE`, touch), entrée monde fermée ; **pas de PASS matériel**.
Le suffixe HIDE/SHOW qui remplace le civil n'a pas encore été exécuté dans
cette trace : ce n'est pas une preuve d'un crash de monster spawn.

Cause : le WAIT armait PresentGate avant renderTurn(), alors que le vrai
compositor refuse une gate pré-armée. Le mock de frame hôte précédent avait
masqué cette incompatibilité. Correction dans les owners existants :
`Frame_composeTurn()` compose une pose cardinale sans present, activation
monstre/automap ni fresh-frame publication ; la même adaptation des lignes
dynamiques est scoped comme les previews, sans consommer d'animation/move event.
Le WAIT ajoute les particules puis publie une seule frame physique. La garde
de renderTurn reste intacte ; timer/retry/rollback/note/débit inchangés.

Pas de YES/NO dans ce script original : REQSTAT vérifie, DECSTAT débite.
Le dialogue EV_DIALOG précédent autorise toutefois **Back**, devenu
inaccessible lorsque tous les taps natifs étaient convertis en SELECT.
Une carte BACK visible (viewport x=16..59, y=22..42, hors HUD et texte) rétablit
MENU/cancel ; tous les autres taps gardent SELECT. EV_DIALOGNOBACK après
paiement reste non annulable. Pas de branche de script inventée ni de refund.

Tests hôte : vrai Frame/PresentGate/dynamic-line adapter intégrés au replay
payant ; l'ancien WAIT échoue effectivement dans ce fixture, le nouveau passe.
Quatre angles cardinaux, portes ouvertes/texture déverrouillée, absence de
publish intermédiaire/activation, échec render/present et retries couverts.
Un troisième test exerce le vrai dialog paint/tap/cancel et la fonte HUB ;
PAK/font-atlas et physical present restent mockés. Suite locale : **13 tests C
et 2 tests Python PASS**, ASan/UBSan PASS pour les fixtures WAIT et BACK
(LeakSanitizer désactivé sous ptrace). Builds normal/bringup et garde des
exports retirés PASS. RAM/Flash **47 680 / 808 341 B** et **47 832 / 825 861 B** :
RAM statique/journal lazy inchangés, Flash +248 / +268 B depuis `fca7d04`.
**CI distante PASS** sur le code
`7220f17f97bd334f5348c3eb79cbcf97a61e6249` : suite hôte, les deux builds et
garde des exports retirés
([run 38407334363](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38407334363)).
Retour CYD fourni après `e12abcd` (frontière code correspondante `7220f17`,
SHA de boot absent de l'extrait) : **PASS ciblé** paiement 19→9, dialogue
opcode26 `back=0`, `SCRIPTWAIT PRESENT`, HIDE/SHOW/NOTE, activation sprite9
subtype3 puis COMPLETE et retour WORLD. L'interaction suivante a `NO_ELIGIBLE`
pour le script, sans second débit ; le combat natif tue ce monstre (HP9→0,
armure5→0), consomme une munition et applique 7 XP/drop. MOVE/TURN et une porte
fermée après le tour continuent. NOTE staged 71→104 et commit annoncé par
COMPLETE ; consultation visuelle du notebook non prouvée. BACK généralisé aux
EV_DIALOG est accepté par l'utilisateur ; cancellation et stabilité des
crédits/states non tracées dans cet extrait.

**Non couverts par cette preuve** : refus <10 crédits, SAVE/LOAD, SHA/invariants
NULL du boot et parité visuelle/RNG globale. Garder le test fonds insuffisants
et le smoke SAVE/LOAD pour compléter la frontière. Les SPAN_OOB intermédiaires
sont récupérés (`RECOVERED`), pas assimilés à un crash ni déclarés corrigés.
Aucun flash/merge effectué par l'agent.




---

<a id="record-30b47b671562f78b"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3850`

## Interaction payante REQSTAT/WAIT — logiciel testé, CYD pending (2026-10-13)

Même branche `agent/esp32-consolidate-postload-junction`, parent `0423fde`.
Trace fournie : event 67/tile 675, SELECT refusé avec `unsupported=23`, après
les dialogues et la progression d'état normaux. `001d0a02` demande 10 crédits,
`00000a02` les débite, puis la fermeture inclut HIDE/state/dialogue 26, effet
capture 35, son 42, WAIT 350 ms et SHOW/HIDE/REFRESH/NOTE/state. Le filtre
`00080000` est le masque **état 4**, pas un numéro d'état 8.

Correction native bornée : préflight de la fermeture avant débit ; rollback
PlayerState/topologie/states/removed si l'ouverture du dialogue échoue ; commit
au dialogue visible. Après clôture, WAIT non bloquant avec entrée monde fermée,
particules orange RGB565 via un painter stateless/local visual RNG, son comme
intent **silencieux**, reprise du suffixe après 350 ms depuis sa première frame
réussie. Note staged dans l'owner existant, commit après rendu final ; failure
I/O/rendu = rollback et retry du suffixe sans rejouer le paiement. Unsupported
stats, autres particules, dialogues cancelables et formes de scripts hors ce
contrat restent fail-closed. SHOW est préflighté conservativement contre la
topologie courante, sans writes ni tirage RNG.

Les tests hôte rejouent les 23 commandes de la trace avec les vrais filtre,
event walker, opcode-state executor, journal/continuation et capture painter.
Player, dialog, PAK, notebook et topology sont mockés dans ce test ; un second
test exerce le vrai kernel SHOW preview/commit/rollback. Cas couverts : <10
crédits, erreur d'ouverture puis retry, double SELECT sans double débit,
attente depuis première frame publiée, échec rendu et note I/O, restauration
exacte du suffixe, NOTE unique, wrap uptime et guards framebuffer/HUD.
ASan/UBSan PASS local (LeakSanitizer incompatible avec ptrace, désactivé).
CI ajoute ces deux tests aux dix tests C existants. **CI distante PASS** sur
`99c9f6153bbbcb2f7259f842ff02f3cbdbe34e48` : les douze tests C, les deux
tests Python, les deux builds et la garde des exports retirés passent
([run 38403169340](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38403169340)).
**Aucun PASS matériel attribué.**

RAM statique cible inchangée ; journal lazy **1 020 → 1 128 B (+108 B heap)**,
mesuré par le type DWARF de l'ELF Xtensa. Le propriétaire NOTE/scratch existe
déjà et reste lazy ; cette route peut l'acquérir. Aucun nouveau fichier moteur
ou header production (158/152), ni source desktop/shapeData/mediaTexels rétabli.
Builds locaux normal/bringup PASS : RAM/Flash **47 680 / 808 093 B** et
**47 832 / 825 593 B**. Flash +5 460 / +5 280 B par rapport au parent ; ce
n'est pas un retrait no-op.

**PASS CYD demandé avant merge** : interaction avec ≥10 crédits → dialogue
→ effet/WAIT → gameplay/note ; crédit débité une fois, état avancé, retap sans
nouvelle facture. Autre essai avec <10 crédits → refus sans mutation. Capturer
`SCRIPTSTAT CHECK/DEBIT/PAUSE/COMPLETE`, `SCRIPTWAIT ARM/PRESENT` et l'état des
crédits/note après reprise. Smoke-test dialogue habituel et HUB/SAVE/LOAD.
PAK, NULL shapes/texels et sauvegarde V11 doivent rester invariants. La parité
pixel-perfect des particules, tous les scripts/stats et l'audio audible restent
hors de cette validation. Aucun flash ni merge main effectué par l'agent.




---

<a id="record-cfeafbd81ca6b117"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4087`

## Legacy Render_draw2DSprite retirement — awaiting CI and hardware (2026-10-08)

The old Render 2D sprite path indexes `render->shapeData` and is incompatible with the ESP32 `shapeData == NULL` invariant. Audit found its source definition in `src/Render.c`, no other reference in that file, and production desktop DoomCanvas is already retired. The generator now keeps original desktop/bringup source but excludes the legacy routine from normal production compilation; native sprite and weapon rendering remain unchanged. This only retires an unsafe compatibility ABI, **not** a statement that every original weapon flash/overlay behavior has parity. Require fresh CI and CYD normal-env non-regression before closing the increment.




---

<a id="record-8d7b91655f98aab4"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4112`

## Render fade ABI retirement — implementation awaiting new hardware test

Legacy call census: `src/DoomCanvas.c` invokes `Render_fadeScreen` in its desktop animation paths (lines 824, 1556); the production ESP32 `DoomCanvas.c` translation unit is retired and its live death animation calls `fadeViewport()` in `ESP32/src/esp_native_gameplay_player_death.c`. Source and the previous real-CYD death log confirm native death fade, but not ABI invocation. The latest increment **removes the production `Render_fadeScreen` export entirely**. Desktop/bringup retain original code; a newly introduced normal firmware caller must fail at link time, not silently revive legacy framebuffer semantics. The preceding native fade implementation was a temporary migration, not needed for equivalent game behavior. Pending CI and real-CYD non-regression of this *new* commit, do **not** call it tested.




---

<a id="record-268a1cbbc1d2d975"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1786`

## PR #226 — Retrait des ABI Render BSP/map/event : contrat et PASS CYD (22 octobre 2026)

**Code exact testé** : `10ff0b4b7b75095f7e12fa1d0fc0bdf15c18d4df`, normal `esp32-cyd`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), branch `agent/esp32-retire-legacy-plane-test-abi`. CI [push #39688241930](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688241930), [PR #39688246727](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688246727) SUCCESS. Statique normal RAM/flash 49536/825497 B, bringup 49688/846301 B, trace 49584/842265 B.

**Contrat** : `Render_relinkSprite`, `Render_renderBSPNoclip`, `Render_findEventIndex`, `Render_beginLoadMap`, `Render_beginLoadMapData`, `Render_renderBSP`, `Render_walkNode` ne sont plus des ABI ESP32 : ni stub de rejet ni prototype natif visible. `src/Render.c` reste l'oracle desktop, `Render.h` garde ses prototypes uniquement desktop. Gardien CI `ESP32/test/native_render_bsp_abi_retirement_host.py`. Les 4 stubs de rendu `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` restent inchangés, à auditer dans un prochain jalon. Les cartes, événements, rendu et PAK demeurent natifs compacts sans `shapeData` ni `mediaTexels`.

**Preuves matérielles** : BOOT/MENU/START/INTRO, 2 Armor Shards, porte 275 et dialogue op8 annulé, puis HUB EXIT sans SAVE, résident vide. FNV MENU `0f2c9fc3`, intro `ade0195d`, Entrance CRC `623f34e4`, arena `c3882516`, premier monde `71ca7465`, dispose 34056 B, resident reset 18008 B, heap menu final 159704/110580 stable. LOAD V11 slot07 5604 B, 30 monstres restaurés, 22→24 activations, porte 160, séquence riposte animée + commit HP 30→27→24, armure 10→8→6. Tir arme1 extincteur sans touche, `No effect!`, ammo 12→11. Heap8 pendant combat 113768/largest 86004 stable sur cinq ALIVE. Aucune erreur visible. `NATIVEFRAME BOUNDARY-INLINE` déjà présent auparavant.

**Limites du PASS** : pas de second EXIT depuis la session LOAD, pas de SAVE nouvelle écrite, autres maps, ni fatal teardown. Le code `10ff0b4b` est gelé après cette preuve ; commits post-test docs-only, CI à valider avant merge-ready, merge réservé à l'utilisateur.

---




---

<a id="record-3514a6975c5120e3"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1954`

## PR #221 — PASS_TURN sur automap : PASS matériel et clôture (19 octobre 2026)

**Firmware normal `esp32-cyd` éprouvé :** code `c7faa293a702d2a259e51faa8a17b174fe896e32` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)), base `main 90cb0d054e9ec234690c27935e68a19cc805a464` intacte. [CI push #39324723379 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324723379), [PR #39324731800 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324731800), incluant le nouveau test hôte `pass_turn_automap_host` (turn, hazard, rollback, lethal, WORLD) et le guard de routage. RAM statique normal **49 536 B**, flash **825 645 B**. Ce SHA remplace l'étiquette « dernier code testé » du précédent `bb4668b` décrit ci-dessous ; ses preuves historiques restent valides.

**Comportement utilisateur :** en automap, le bouton `PASS_TURN` **fait réellement jouer les ennemis** et laisse la carte à l'écran ; auparavant, il était ignoré. La route réutilise exactement le même `PassTurn_execute` natif que le gameplay `WORLD`, y compris l'interaction sur danger de sol type10/11 et son rollback. La présentation 3D reste filtrée pendant la carte. Les dégâts ennemis non létaux continuent de faire clignoter le fond rouge/noir avec `N DAMAGE!` ; la fermeture restaure HUD, arme, HP et armure depuis les propriétaires actuels. Un danger de sol lors de `PASS_TURN` ne repeint pas le HUD 3D : sa notification `AUTOMAPDAMAGE` ne peut être armée qu'après acceptation du tour. Aucune nouvelle allocation permanente ni boucle FPS fixe.

**PASS du vrai CYD** : `PASS_TURN` en mode carte aux séquences **14, 20–23, 26–29** ; pour chaque appui `AUTOMAP-PASS status=0`, `MONSTERTURN ORDERED-DISPATCH reason=PASS_TURN` avec `activeCount=24`. Le monstre `sprite=6` frappe et rate selon le RNG ; des `AUTOMAPDAMAGE ARM total=4/6`, `FRAME`, `DONE` puis retour au FNV canonique `ccdb8916` attestent le feedback. Pick-up Armor Shard `8→12` sous carte puis `AUTOMAP-CLOSE` suivi du HUD live `health=25/34 armor=10/23 weapon=2 ammo=38`. En restant dans l'automap, le joueur a également testé la **mort réelle** : `PASS_TURN seq=29` → `PLAYERDEATH ARM hp=0 hudPixels=0` → `LETHAL-COMMIT` → `PLAYERDEATH READY phase=death-menu-ready input=death-menu load=available` après **3010 ms** ; slot01 reconnu lisible. Mémoire stable `heap=179012 heap8=113768 largest8=86004` de 31,909 à 82,531 s. L'utilisateur conclut « Pour moi c'est clean ».

**À ne pas surinterpréter :** les `PASS_TURN` matériels étaient sur `tileTouch=none`, donc ni hazard type10/11 ni rollback n'ont été rejoués sur le CYD (seulement host/CI). Le menu LOAD est disponible et le slot lisible, sans preuve d'un chargement effectif. Pas de CRIT, pas de pixels individuels filmés, pas de SHA imprimé par le firmware. Après cette validation, **aucun changement de code avant merge**, seulement documentation puis CI du commit documentaire. `main` ne doit pas être mergé par l'agent.

---




---

<a id="record-ee99c061ab26ee05"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1966`

## PR #221 — automap, feedback de dégâts natif : PASS visuel CYD (19 octobre 2026)

**Dernier code firmware normal effectivement éprouvé par l'utilisateur :** `bb4668b25be487aa80b85f8f3ac5f3871a006acc` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)). [CI push #39301322358 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301322358) et [PR #39301350182 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301350182). Statique normal **49 536 B**, Flash **825 129 B** ; +16 B de petite mémoire de feedback automap, sans framebuffer supplémentaire. Ce jalon supplante **uniquement l'étiquette « dernier code testé »** des sections historiques P1/P2 ci-dessous.

**Usage / propriété** : ouvrir l'automap via zone tactile supérieure droite, utiliser les mouvements/rotations/select ; les tours et dégâts continuent. L'automap couvre entièrement le framebuffer : les rendus 3D des monstres, leurs topbars, bordures rouges et overlays de direction ne doivent jamais la recouvrir. Lorsqu'un monstre touche réellement le joueur, **après le COMMIT**, la carte affiche une alerte dédiée : le **fond noir pulse deux fois en rouge sombre** (0–120 ms et 220–350 ms depuis l'armement) ; un bandeau supérieur affiche `N DAMAGE!` ou `CRIT N DAMAGE!`, N étant le total santé+armure annoncé par le moteur. Après 900 ms, elle redevient noire, avec FNV de carte canonical. Une phase de pulse peut être déjà écoulée lors du premier repaint si un tour de monstre dure longtemps ; ne pas promettre deux frames visibles à chaque attaque. Les couleurs des éléments du plan sont conservées, aucune mutation de monde ni de tour n'est ajoutée par l'effet. La fermeture de la carte redessine le HUD/arme live et la vue monde ; si elle échoue, la propriété revient à la carte.

**Protocole de validation ciblé** : sur `esp32-cyd`, entrer en automap avant une riposte et capturer `[MONSTERRETAL] COMMIT ... damageTotal=N`, `[AUTOMAPDAMAGE] ARM total=N`, les `FRAME phase=0..3` qui ont pu être présentées, puis `DONE`; confirmer à l'œil l'absence de barre HUD 3D durant la carte. Après fermeture, vérifier `GAMEPLAYHUD REPAINT`, `AUTOMAP-CLOSE` puis arme/munitions conservées. **PASS réel du 19 octobre** : probe=1 `damageTotal=5`, phases `0/1/2/3`, FNV rouge `e4e48586`, noir `dbed1196`, retour `7c0cfbc6`. Probe=2 `damageTotal=4` après animation de porte, phases 2/3 et retour `ed365836` ; normal. `AUTOMAP-CLOSE hudPixels=7522` avec `REPAINT health=27 armor=8 weapon=1 ammo=12`. Confirmation utilisateur explicite de l'effet, non déduite du seul host. `[ALIVE]` à 27–47 s : `heap=179012 heap8=113768 largest8=86004` constants.

**Limites** : coups non létaux seulement sur ce SHA, cas CRIT et wrap horloge couverts côté test host, pas de test CYD simultané ni létal. Le micro-état de feedback appartient au renderer automap, pas au moteur de combat ; les fichiers de sauvegarde et le cycle RNG ne changent pas. Le diagnostic `NATIVEFRAME BOUNDARY-INLINE` observé lors de la session antérieure provient d'un garde borné de textures murales et n'est pas modifié ici. Clôture docs-only après PASS ; pas de merge automatique dans `main`.

---



