# NOTEBOOK HD P1 — maquette et intégration native

Le lecteur natif existant utilise le corpus EV_NOTE et les commandes BACK/PREV/NEXT. Ce chantier est graphique uniquement à ce stade.

## Maquette originale

Maquette fournie par le joueur : PNG RGBA 1448 × 1086, 2 545 812 octets, SHA256 `ec0e1bc1a589c1151d590e465577e99d851a521d1820d3f3551ac08a436cffff`. Le fichier [`source.png`](source.png) est conservé sans modification. L'aperçu 320 × 240 est documentaire et ne sera pas compilé.

[![Maquette originale Notebook](preview_320x240.png)](source.png)

*Aperçu documentaire à 320 × 240, issu du redimensionnement de la maquette ; pas une capture du jeu.*

## Contrat d'intégration

Réutiliser le shell HD commun INVENTORY/STATUS/SYSTEM, le propriétaire EV_NOTE et la navigation existante. INVENTORY reste l'onglet actif lors de la consultation, indépendamment du SYSTEM allumé sur la maquette. Préserver la zone de lecture vide, les commandes BACK/PREV/NEXT et les états désactivés. Aucune nouvelle allocation résidente, aucun changement de gameplay, sauvegarde ou PAK. Mesurer les coûts ROM et scratch avant intégration. Aucune capture réelle ni validation matérielle pour cette maquette.

## P1a — candidat firmware HD (validation en attente)

- Le générateur `rom.py` est appelé automatiquement par le build Inventory existant. Source SHA256 verrouillée, 30 bandes de corps 320×5, 10 bandes de footer 152×5, deux palettes INDEX4, compression LZ4/raw bornée, CRC RGB565 par bande, budget maximal 14 000 octets.
- Les onglets et BACK sont directement réutilisés depuis le shell Inventory. Les deux boutons PREV/NEXT sont issus de la maquette. La zone noire de lecture seule est aplanie pour limiter la ROM.
- Le texte original, la casse et les signes proviennent du rendu logique EV_NOTE existant, sans nouveau corpus ni copie du propriétaire. La zone de quatre lignes est échantillonnée en 213×96 px et intégrée au panneau HD ; le compteur est dynamique. Le shell reste actif sans pulse d'inventaire.
- Un seul scratch temporaire de 4 720 B, avec garde heap identique au HUB HD. Décodage et CRC de 40 bandes ; 48 bandes LCD, pump audio entre bandes. Aucun framebuffer additionnel, aucun asset SD supplémentaire, aucun changement PAK/SAVE. Fallback logique conservé. BACK utilise le feedback commun ; PREV/NEXT hors limites sont ignorés, texte et espace entre boutons inertes.
- Oracle host Inventory étendu aux trois thèmes, aux hitboxes exhaustives, au transfert de glyphes, à la pagination et à la restitution du scratch. Le code HD n'est pas ajouté au runner matériel actuel afin de préserver son budget flash ; le lecteur logique historique reste disponible. Pas de nouvelle suite runner.
- CI, mesures ELF normal et runner, comportement visuel/audio et logs CYD restent à valider. Aucun PASS matériel ni autorisation de merge.

Test normal : ouvrir un Notebook vide, puis une partie avec plusieurs pages, vérifier PREV/NEXT et leurs limites, BACK et les trois onglets, revenir en jeu avec SOUND ON. Relever [NOTEBOOK-HD], [HUBNOTE], [HUB-BACK] et les compteurs audio.

## P1b — retour physique partiel et correctif visuel (12 décembre 2026)

Log `platformio-device-monitor-261212-151321.log`, SHA embarqué `23d44e1efabf0b86ec5862443bf5a0dd0be83490`, normal inverted : deux NOTEBOOK-HD PASS, 48/48 bandes LCD et 40/40 bandes art, FNV fed13f08 identique, 88543/88766 us, scratch4720 libéré, heap48784->48784, ROM12761 B. BACK deux fois (200/201 ms), PREV/NEXT refusés sur page unique, joueur d17395e1 exact. Audio Core0 observé en STREAM, zéro overflow/DMA/shortWrites/SD wait miss/reserve empty. Pas de retour monde dans la capture, pas de notes non vides ni de navigation multipage qualifiées.

Le slot06 V11 chargé contient un état de scripts restauré, mais les deux HUBNOTE PAGE indiquent textBytes=0. L'original Game.c lit/écrit NotebookString; le SAVE natif actuel n'enregistre pas ce propriétaire et l'API NotePrefix_reset documente explicitement sa remise à zéro au LOAD. Ne pas inventer les notes historiques ni réexécuter des scripts. Persistance exacte et compatibilité V11/V12 constituent une frontière SAVE distincte.

P1b affiche explicitement NO NOTES YET avec le glyph renderer HD si la longueur est nulle. Le bouton USE désactivé est grisé uniquement dans l'enveloppe chanfreinée commune, décalée de 158 px depuis BACK, et non dans toute sa hitbox. Oracle host : pixels de châssis inchangés aux trois thèmes, message vide explicite, ancien transfert de glyphes préservé. Masque à confirmer visuellement sur CYD. Aucun changement de SAVE/PAK; CI et nouveau test physique en attente.

## P1b — qualification finale sur CYD

PR [#541](https://github.com/Kharn27/DoomRPG-RE/pull/541), [artwork and qualification](../artwork/notebook/README.md). Tested embedded SHA `61262158f027fe0b8f599b8a1cfe7b187c524000`, `esp-cyd-inverted`, log 261212-165857. Fresh Entrance: two empty and seven nonempty HD draws 9/9 PASS; EV_NOTE event69 commands0/3 appended 45+32=77 B, page1/2 FNV c6c6ff83 / cc177de7 stable across six successful navigation actions; 87788..89078 us, scratch4720 freed every draw, heap47508 or43652 unchanged, 48 LCD bands and40 art CRCs, artwork12761 B, no artwork SD. Six BACK holds201 ms; three exact HUB closes and world resumes; NOTE owner released at exit, main menu ready. PDM gameplay final 3476160 frames/7242 TX, overflow/DMA/short writes/SD wait misses/reserve empty/SFX drops zero (mixLimited6, mixOverRange3); no acoustic claim beyond user acceptance. User accepts result; latest log does not independently exercise use=0; chamfer mask host oracle PASS. Tested push/PR CI 48984868564/48984874542 SUCCESS. No FULL runner or actual save write in this session. SAVE notebook persistence remains existing gap tracked in [#542](https://github.com/Kharn27/DoomRPG-RE/issues/542); no SAVE/PAK change. Scoped graphical qualification merge-ready.

The original and 320×240 preview are documentary mockups, not hardware screenshots. User visual acceptance is recorded separately from serial evidence; no new capture supplied. No production changes after tested SHA.
