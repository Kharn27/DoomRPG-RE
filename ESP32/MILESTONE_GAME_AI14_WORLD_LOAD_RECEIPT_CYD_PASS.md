# GAME-AI-14 — WORLD receipt et LOAD V12, qualification CYD

## Témoin matériel

- Firmware exact : `982b65fed17a0ec3d537ee7a944ed5db09eb3bfe`
- Environnement : `esp-cyd-inverted`, ESP32-D0WD-V3, 240 MHz, 4 Mo flash, 0 PSRAM.
- Serial : `platformio-device-monitor-261226-023719.log`, SHA256 `ea21e7b2c5e75944d3491568380c12b0fc4680eb96ffa3f7012383ac083b027a`.
- CI push 51871052204 et PR 51871057417 : 6/6 SUCCESS.

## Observations

- LOAD depuis le menu principal, slot 10, V12, 5604 octets, map 2 (Sector 1). Confirmation à la ligne 250, restauration à la ligne 306, 50 monstres, state FNV `61cd75b3`, position FNV `68af0ea2`, zéro RNG pendant la restauration du roster.
- Admission de l'historique UNKNOWN (legacy-load), puis RESUME-VISIBLE et READY. `shapeData=mediaTexels=NULL`, marge heap8 annoncée +8388 B, HEADROOM_OK.
- 32 receipts WORLD full-transfer : HIT et GIB effectivement présents, deux morts directes (sprite 179 gib, sprite 167 corpse), séquences 13 et 17.
- RETIRE exact de l'arène `82d2ee25`, retour au menu et heartbeat jusqu'à 113487 ms. Pas de FAILED, panic ou assertion dans cette capture.

## Périmètre

PASS pour le LOAD menu principal, le gameplay de reprise et les receipts HIT/GIB observés. Le trajet HUB/SYSTEM/LOAD qui échouait dans le log du 23 décembre n'est pas exercé dans cette capture. Pas d'inférence de l'historique manquant des sauvegardes V12, pas de qualification de résurrection, pas de merge implicite.
