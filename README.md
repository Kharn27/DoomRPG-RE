# Doom RPG ESP32 CYD

[English](#english) · [Français](#francais)

[![ESP32 CYD Build](https://github.com/Kharn27/DoomRPG-RE/actions/workflows/esp32-cyd.yml/badge.svg)](https://github.com/Kharn27/DoomRPG-RE/actions/workflows/esp32-cyd.yml)

> [🎨 Voir les boutons UAC et les montages cadres 120 / 240 px](artwork/menu-uac/README.md)
>
> Active work in progress, developed and validated on a real classic CYD. This
> repository does not contain the original Doom RPG game data.
> Current technical contracts and status: [ESP32 handbook](ESP32/DOCUMENTATION.md) ·
> [status](ESP32/PORTING_STATUS.md) · [Test Runner](ESP32/CYD_TEST_RUNNER.md).
> The detailed playtest descriptions below are historical where dated; the handbook
> supersedes older implementation/qualification statements.

---

<a id="english"></a>

## English

### About

This project is a purpose-built Doom RPG engine for the classic
**ESP32-2432S028R Cheap Yellow Display (CYD)** with 4 MB of flash and no PSRAM.

It is not a blind rebuild of the desktop engine. The reverse-engineered
DoomRPG-RE code remains an executable reference for the original game behavior
and file formats, while the permanent ESP32 runtime is compact, data-driven and
designed around explicit memory ownership.

```text
original Doom RPG data and behavior
 -> ESP32-native parsers and catalogs
 -> compact immutable map runtime
 -> small explicit mutable state owners
 -> native event and gameplay engine
 -> native renderer, HUD, dialog and touch input
 -> 160x120 RGB565 framebuffer
 -> exact nearest-neighbor 2x presentation on the 320x240 display
```

The central design rule is: **a new BSP is data, not a new engine**. Supporting
another map must not require a map-specific renderer, allocator or gameplay
implementation.

### Current status

As of **18 October 2026 / PR #219**: no desktop C translation unit is
linked, the generated desktop DoomRPG.c oracle is retired, the separate
Game_t allocation and all Game_* runtime exports are gone, and the Canvas
compatibility surface is reduced to five exports. Real-CYD Help/About,
Options, Start/intro and Entrance checks retain stable PAK-backed native
rendering. The current firmware guide is
[ESP32/README.md](ESP32/README.md); historical intro milestones have
been filed under [ESP32/archive/](ESP32/archive/).
The native PCM16/PDM audio backend is active; see the ESP32 handbook for current transport and ownership.

The current hardware-validated native path includes:

- PAK-backed map loading, compact immutable map state and raw internal-flash
  backing for the requested map;
- native wall, floor/ceiling and sprite rendering with bounded caches;
- calibrated touch controls, movement, strafing, turning, selection and a
  four-page `INV / WPN / STAT / SYS` in-game HUB;
- collision, events, dialogs, dynamic doors and mutable line state;
- player resources, pickups, hazards, weapons and direct combat;
- player attack damage text, blood feedback and gib visual preservation;
- native monster state, activation, retaliation, movement and bounded attack
  families;
- destructible subtype-2 crates, including their exact RNG-driven conversion
  into pickups;
- native checkpoint save/load **V13** (ten slots), retaining
  player/resources, scripts/lines, transformed crates, Automap, exact monster
  state/topology/positions/activation and persistent drops; V1–V10
  remain read-compatible;
- a full-height compact industrial HUB that temporarily reclaims the lower
  gameplay strip, uses crisp native 5x7 tab labels, presents Notebook, carried
  items and owned keys in a four-row scrolling inventory, and restores the
  gameplay HUD exactly on close;
- a 3x3 normal-weapon grid with source-palette color correction and a dedicated
  two-step SAVE/LOAD page;
- successful in-game SAVE confirmation closes the HUB immediately, displays
  `Game saved` for about 1.2 seconds, then restores the permanent status or
  current facing-entity label;
- a CYD-specific main menu ordered as `Start Game`, `Load Game`, `Options`,
  `Help/About`; `Load Game` restores the native checkpoint directly without
  replaying the intro, while a missing or invalid save leaves the menu active
  and displays `No Save`;
- an `Options` child that reuses the same 2x2 finger-first dashboard; `Back` is
  active with two-tap confirmation while deferred settings remain subdued;
- native SD brightness configuration (25/50/75/100%) and independent
  PAK/SD ownership; no runtime ZIP reads and no desktop Game allocation.

The hardware-tested `SYS` menu stacks `SAVE`, `LOAD`, `EXIT TO MENU`, replacing
the fixed `CHECKPOINT 1` caption. Exit requires a second tap after an unsaved
progress warning, then returns to the existing main menu without autosaving or
changing the checkpoint on SD. Build/host checks and real-CYD `LOAD -> gameplay -> EXIT` cycles show native
resident owners fully released and no unexpected save write. Options, Help and
fresh START are also exercised in later hardware milestones; cancellation,
corrupted/missing-save recovery and longer progression need separate tests.

The V7 Automap state remains preserved by the current native V13 checkpoint. The HUB
redesign, its touch-feedback coexistence fixes and the successful SAVE return
flow have been exercised on the real CYD; broader gameplay progression remains
to be exercised. The exact boundaries, memory figures, fingerprints and
remaining limitations are
recorded in
[`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md).

This is not yet a complete gameplay-parity release. In particular, the complete
`CHANGEMAP` level-exit route still awaits its dedicated hardware validation.
Audio, some advanced weapons and monster behaviors, the player-death path and
several HUB features also remain intentionally incomplete or fail-closed.

### Death menu — presentation candidate

The death screen now uses the HUB/mission-report industrial style, shared crisp
fonts and four aligned cards. `LOAD SAVED GAME` is highlighted when a checkpoint
exists, otherwise shows `NO SAVE`. Junction/Retry/Main Menu remain unavailable;
death-menu Main Menu is distinct from the working in-game `SYS → EXIT TO MENU`.
Only presentation changes: fall, fade and existing actions are preserved.
Local build/tests pass; visual and LOAD acceptance on the CYD remain pending.

### Mission report — historical V10 milestone

Historical V10 milestone — mission report: a compact HUB-style full-screen report
now shows Secrets, Monsters, elapsed time, original-style Moves (player turns)
and XP earned in the current map visit. Time uses a monotonic ESP32 counter,
without an RTC or network. The V10 milestone introduced these metrics; current checkpoint format is
**V13**, with the prior V1–V12 read-compatibility boundaries documented
in the ESP32 guide. Older incomplete histories can display `SINCE LOAD`.
These are historical V10 build/acceptance observations, not the current
checkpoint status or a claim that every legacy migration has been tested. See
[`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md).

### Target hardware

| Component | Target |
| --- | --- |
| Board | ESP32-2432S028R classic CYD |
| MCU | ESP32-D0WD-V3, dual core at 240 MHz |
| Flash | 4 MB |
| PSRAM | None |
| Display | ILI9341, 320×240 |
| Touch | XPT2046 |
| Storage | microSD |
| Logical framebuffer | 160×120 RGB565, 38,400 bytes |
| Presentation | Nearest-neighbor 2× |

The current board pinout and touch calibration live in
[`ESP32/src/board_config.h`](ESP32/src/board_config.h). The firmware is built for
the classic CYD; ESP32-S3 CYD-like boards are different targets.

### Required game data

You must legally supply the original Doom RPG data. Game assets are not bundled
and must not be committed to this repository.

The current firmware needs the native PAK at the root of a FAT32 microSD card:

```text
/DoomRPG-ESP32.pak
```

`DoomRPG.zip` is generated from the original `doomrpg.bar` with the upstream
`BarToZip` tool. Do not merely rename the BAR file. The ZIP is an offline conversion input only; the firmware does not read it at runtime.

Generate the native PAK from that ZIP at the repository root:

```bash
python3 ESP32/tools/build_asset_pack.py \
    /path/to/DoomRPG.zip \
    /path/to/DoomRPG-ESP32.pak
```

Copy the generated PAK to the root of the microSD card. Production slots use
`/DoomRPG-ESP32-slot01.sav` through `slot10.sav` (+ temp/backup).

### Build and flash

Install [PlatformIO Core](https://platformio.org/install/cli) or use the
PlatformIO extension for Visual Studio Code, then run:

```bash
cd ESP32
pio run -e esp32-cyd
```

To flash and open the serial monitor:

```bash
pio run -e esp32-cyd -t upload
pio device monitor -e esp32-cyd
```

The repository configuration currently defaults to `/dev/ttyUSB0` at 921600
baud for upload and 115200 baud for monitoring. Change `upload_port` and
`monitor_port` in [`ESP32/platformio.ini`](ESP32/platformio.ini) or pass the
appropriate port explicitly if your CYD appears elsewhere.

For additional bring-up probes and touch overlays:

```bash
pio run -e esp32-cyd-bringup -t upload
pio device monitor -e esp32-cyd-bringup
```

Use the normal `esp32-cyd` environment for canonical RAM measurements and
hardware validation: diagnostic instrumentation can change the memory layout.
A successful CI build proves compilation only; real-CYD serial logs and visual
behavior remain the runtime authority.

### Documentation

- [`ESP32/README.md`](ESP32/README.md) — ESP32 build and engine overview
- [`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md) — authoritative tested
  boundary and current limitations
- [`ESP32/NATIVE_ENGINE_RECOVERY.md`](ESP32/NATIVE_ENGINE_RECOVERY.md) — short
  development-session recovery checklist
- [`ESP32/DOCUMENTATION.md`](ESP32/DOCUMENTATION.md) — documentation and
  milestone index
- [`ESP32/ARCHITECTURE.md`](ESP32/ARCHITECTURE.md) — permanent native engine
  rules and ownership model

### Lineage, legal notice and license

This project would not exist without the DoomRPG-RE reverse-engineering work by
Erick Vásquez García / [GEC] and its contributors:

- [Erick194/DoomRPG-RE](https://github.com/Erick194/DoomRPG-RE)
- [Doomworld: Doom RPG Reverse Engineering](https://www.doomworld.com/forum/topic/129997)

Their work recovered Doom RPG behavior and formats and provides the desktop
reference used during this port. This repository does not claim authorship of
that inherited work. The new work here is the ESP32-native CYD runtime,
including its embedded storage, memory ownership, rendering, input, gameplay
and persistence architecture.

DOOM and Doom RPG are trademarks or properties of their respective owners.
This independent community project is not affiliated with or endorsed by id
Software, Bethesda or ZeniMax.

The repository is distributed under the existing [GNU GPL v3](LICENSE). See
the repository history and upstream project for detailed authorship of inherited
source material.

---

<a id="francais"></a>

## Français

### Présentation

Ce projet développe un moteur Doom RPG conçu spécifiquement pour le
**Cheap Yellow Display ESP32-2432S028R classique (CYD)**, équipé de 4 Mo de
flash et dépourvu de PSRAM.

Il ne s'agit pas d'une simple recompilation forcée du moteur de bureau. Le code
issu de la rétro-ingénierie de DoomRPG-RE reste une référence exécutable pour
reproduire le comportement et les formats du jeu original, tandis que le moteur
ESP32 définit sa propre architecture compacte, pilotée par les données et adaptée aux fortes
contraintes mémoire de la carte.

```text
données et comportement du Doom RPG original
 -> parseurs et catalogues natifs ESP32
 -> représentation compacte et immuable de la carte
 -> petits owners d'état mutable explicitement délimités
 -> moteur natif d'événements et de gameplay
 -> rendu, HUD, dialogues et commandes tactiles natifs
 -> framebuffer RGB565 en 160x120
 -> agrandissement exact x2 sur l'écran 320x240
```

La règle centrale est : **un nouveau BSP est une donnée, pas un nouveau
moteur**. La prise en charge d'une autre carte ne doit pas nécessiter un rendu,
un allocateur ou une implémentation de gameplay propre à ce niveau.

### État actuel

**18 octobre 2026 / PR #219** : plus aucune unité C desktop dans le
firmware, plus de génération de DoomRPG.c desktop, plus d'allocation
Game_t ni d'export Game_* lié. Canvas conserve cinq ABI externes.
Les tests réels Help/About, Options, START/intro puis Entrance
restent stables avec les données PAK et le moteur natif.
Le [guide d'usage actuel](ESP32/README.md) remplace les
anciens jalons, désormais rangés dans
[ESP32/archive/](ESP32/archive/).
L'audio est encore muet.

Le chemin natif actuellement validé sur le vrai CYD comprend notamment :

- le chargement des cartes depuis le PAK, un runtime de carte compact et
  immuable, ainsi qu'une copie de la carte demandée dans la flash interne brute ;
- le rendu natif des murs, sols/plafonds et sprites avec des caches bornés ;
- les commandes tactiles calibrées, déplacements, pas latéraux, rotations,
  sélection et interface HUB à quatre pages `INV / WPN / STAT / SYS` ;
- les collisions, événements, dialogues, portes animées et états de lignes
  mutables ;
- les ressources du joueur, pickups, dangers, armes et combats directs ;
- le texte des dégâts infligés, les effets de sang et la préservation visuelle
  des gibs ;
- l'état, l'activation, la riposte, les déplacements et plusieurs familles
  d'attaques des monstres ;
- les caisses destructibles de sous-type 2, y compris leur transformation en
  pickups déterminée par le RNG original ;
- les sauvegardes natives **V13** (dix slots), couvrant
  joueur/ressources, scripts, lignes, caisses, Automap, monstres,
  topologie/positions/activation et drops persistants ; lecture compatible
  des anciennes versions V1 à V10 ;
- une présentation HUB industrielle en pleine hauteur qui récupère
  temporairement la bande inférieure du gameplay, emploie des onglets natifs
  5x7 nets, affiche le Notebook, les objets transportés et les cartes d'accès
  dans un inventaire défilant sur quatre lignes, puis restaure exactement le
  HUD en se fermant ;
- une grille d'armes 3x3 avec correction des palettes sources et une page
  SAVE/LOAD dédiée avec confirmation en deux temps ;
- après confirmation d'une sauvegarde en jeu, la fermeture immédiate du HUB,
  l'affichage de `Game saved` pendant environ 1,2 seconde, puis le retour du
  message permanent ou du label de l'entité visée ;
- un menu principal propre au CYD, ordonné ainsi : `Start Game`, `Load Game`,
  `Options`, `Help/About` ; `Load Game` restaure directement le checkpoint natif
  sans rejouer l'introduction, tandis qu'une sauvegarde absente ou invalide
  laisse le menu actif et affiche `No Save` ;
- un sous-menu `Options` qui réutilise la même grille tactile 2x2 ; `Back` reste
  actif avec confirmation en deux pressions, tandis que les réglages différés
  sont affichés en retrait ;
- la configuration native de luminosité SD (25/50/75/100 %) ; aucun ZIP
  utilisé en runtime et aucun objet desktop Game alloué.

Le menu `SYS` validé sur le vrai CYD propose `SAVE`, `LOAD`, `EXIT TO MENU`, à
la place du titre fixe `CHECKPOINT 1`. Quitter exige une seconde pression après
l'avertissement de perte des changements non sauvegardés, puis revient au menu
principal existant sans sauvegarde automatique ni modification du fichier SD.
Compilations et tests logiciels OK ; des cycles réels
`LOAD -> gameplay -> EXIT` ont confirmé la libération des propriétaires de
carte et l'absence d'écriture de sauvegarde. Options, Help et START frais
ont également été exercés dans les jalons matériels suivants ;
les cas d'annulation, sauvegarde corrompue/absente et la progression prolongée
nécessitent des tests séparés.

L'état Automap hérité de V7 reste conservé dans les sauvegardes natives V13. La refonte du
HUB, les corrections de coexistence des retours tactiles et le retour en jeu
après SAVE ont été testés sur le vrai CYD ; la progression plus loin dans le
jeu reste à exercer. Les frontières exactes, mesures mémoire, empreintes et
limites restantes sont consignées dans
[`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md).

Le projet n'est pas encore une version complète avec parité totale du gameplay.
En particulier, la transition de fin de niveau `CHANGEMAP` attend encore sa
validation matérielle dédiée. L'audio, certaines armes et IA avancées, la mort
du joueur et plusieurs fonctions du HUB restent également incomplets ou
volontairement bloqués lorsqu'ils ne sont pas encore sûrs.

### Menu de mort — présentation à valider

L'écran de mort reprend le style industriel du HUB/bilan de mission, ses
polices nettes et quatre cartes alignées. `LOAD SAVED GAME` ressort lorsqu'une
sauvegarde existe, sinon affiche `NO SAVE`. Junction/Retry/Main Menu restent
indisponibles ; ce Main Menu est distinct du retour fonctionnel en jeu
`SYS → EXIT TO MENU`. Seule la présentation change : chute, fondu et actions
existantes sont conservés. Compilation/tests locaux OK ; aspect et LOAD sur
CYD encore à valider.

### Bilan de mission — jalon historique V10

Jalon historique V10 — bilan de mission : un écran compact dans le style du HUB
affiche désormais les secrets, monstres, le temps écoulé, les Moves (tours de jeu,
comme dans l'original) et l'XP gagnée pendant la visite du niveau. Le chronomètre
ESP32 fonctionne sans horloge RTC ni réseau. Le jalon V10 introduisait ces compteurs ; le format courant est
**V13** avec compatibilité des V1–V12 documentée dans le guide ESP32.
Les historiques anciens incomplets peuvent afficher `SINCE LOAD`. Ces observations et réserves sont celles du jalon V10 historique, et non
une description du firmware V13 actuel ou une preuve de migration exhaustive. Détails dans
[`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md).

### Matériel cible

| Composant | Cible |
| --- | --- |
| Carte | ESP32-2432S028R CYD classique |
| Microcontrôleur | ESP32-D0WD-V3, double cœur à 240 MHz |
| Flash | 4 Mo |
| PSRAM | Aucune |
| Écran | ILI9341, 320×240 |
| Tactile | XPT2046 |
| Stockage | microSD |
| Framebuffer logique | RGB565 160×120, 38 400 octets |
| Affichage | Agrandissement x2 au plus proche voisin |

Le brochage actuel et la calibration tactile se trouvent dans
[`ESP32/src/board_config.h`](ESP32/src/board_config.h). Le firmware cible le CYD
classique ; les cartes similaires basées sur un ESP32-S3 constituent des cibles
différentes.

### Données de jeu nécessaires

Vous devez fournir légalement les données du Doom RPG original. Elles ne sont
pas incluses dans ce dépôt et ne doivent pas y être ajoutées.

Le firmware actuel nécessite le PAK natif à la racine d'une carte microSD en
FAT32 :

```text
/DoomRPG-ESP32.pak
```

`DoomRPG.zip` doit être généré depuis le fichier original `doomrpg.bar` avec
l'outil `BarToZip` du projet amont. Renommer simplement le BAR en ZIP ne
fonctionne pas. Le ZIP sert uniquement à la conversion hors carte ; aucune lecture ZIP runtime.

Depuis la racine du dépôt, générez ensuite le PAK natif :

```bash
python3 ESP32/tools/build_asset_pack.py \
    /chemin/vers/DoomRPG.zip \
    /chemin/vers/DoomRPG-ESP32.pak
```

Copiez le PAK généré à la racine de la microSD. Les slots utilisent
`/DoomRPG-ESP32-slot01.sav` à `slot10.sav` (+ temporaire/sauvegarde).

### Compilation et flash

Installez [PlatformIO Core](https://platformio.org/install/cli) ou utilisez
l'extension PlatformIO pour Visual Studio Code, puis exécutez :

```bash
cd ESP32
pio run -e esp32-cyd
```

Pour flasher la carte et ouvrir le moniteur série :

```bash
pio run -e esp32-cyd -t upload
pio device monitor -e esp32-cyd
```

La configuration du dépôt utilise actuellement `/dev/ttyUSB0` par défaut, avec
un débit de 921600 bauds pour le flash et 115200 bauds pour le moniteur série.
Modifiez `upload_port` et `monitor_port` dans
[`ESP32/platformio.ini`](ESP32/platformio.ini), ou indiquez explicitement le bon
port, si votre CYD est détecté ailleurs.

Pour activer les probes de mise au point et les overlays tactiles :

```bash
pio run -e esp32-cyd-bringup -t upload
pio device monitor -e esp32-cyd-bringup
```

Utilisez l'environnement normal `esp32-cyd` pour les mesures de RAM et les
validations canoniques : l'instrumentation de diagnostic peut modifier
l'organisation mémoire. Une CI verte garantit uniquement que le firmware
compile ; les logs série et le comportement observé sur le vrai CYD restent
l'autorité finale à l'exécution.

### Documentation

- [`ESP32/README.md`](ESP32/README.md) — compilation et vue d'ensemble ESP32
- [`ESP32/PORTING_STATUS.md`](ESP32/PORTING_STATUS.md) — frontière réellement
  testée et limites actuelles
- [`ESP32/NATIVE_ENGINE_RECOVERY.md`](ESP32/NATIVE_ENGINE_RECOVERY.md) — courte
  checklist pour reprendre une session de développement
- [`ESP32/DOCUMENTATION.md`](ESP32/DOCUMENTATION.md) — index de la documentation
  et des jalons
- [`ESP32/ARCHITECTURE.md`](ESP32/ARCHITECTURE.md) — règles permanentes et modèle
  de propriété du moteur natif

### Origine, mentions légales et licence

Ce projet n'existerait pas sans le travail de rétro-ingénierie de DoomRPG-RE
réalisé par Erick Vásquez García / [GEC] et ses contributeurs :

- [Erick194/DoomRPG-RE](https://github.com/Erick194/DoomRPG-RE)
- [Doomworld : Doom RPG Reverse Engineering](https://www.doomworld.com/forum/topic/129997)

Ce travail a permis de retrouver le comportement et les formats de Doom RPG et
sert de référence de bureau pendant ce portage. Ce dépôt ne revendique pas la
paternité de ce code hérité. Le nouveau travail développé ici est le moteur
natif ESP32 pour CYD : stockage embarqué, propriété mémoire, rendu, commandes,
gameplay et architecture de sauvegarde.

DOOM et Doom RPG sont des marques ou propriétés de leurs détenteurs respectifs.
Ce projet communautaire indépendant n'est ni affilié à, ni approuvé par id
Software, Bethesda ou ZeniMax.

Le dépôt est distribué sous la [GNU GPL v3](LICENSE) existante. Consultez
l'historique du dépôt et le projet amont pour le détail des auteurs du code
hérité issu de la rétro-ingénierie.
