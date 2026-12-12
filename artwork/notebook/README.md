# NOTEBOOK HD P1 — maquette et intégration à venir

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
