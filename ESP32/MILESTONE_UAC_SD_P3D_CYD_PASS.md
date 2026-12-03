# UAC SD P3d — final hardware evidence

PR [#502](https://github.com/Kharn27/DoomRPG-RE/pull/502), [P3d final evidence](MILESTONE_UAC_SD_P3D_CYD_PASS.md). Contextual tested head `d5692b9cd5819ba803a9d688c2c46bfd066da167` (no binary SHA in Serial), main `061b1a410a5bcc3a1854bb8dd96108313189a28f`, PR CI 47098161566 SUCCESS. Sector 1, alternate-panel inversion off, one boot, two confirmed PHANTOM lethal hits and one barrel lethal hit, three art-four presentations PASS (30/30 bands, 153600 B, one open/30 reads, 5120 B scratch freed, 120 B CRC, 222053..226122 us). Heap8 48260->43124->52624 every draw; largest8 minimum 24564. Two RETRY fresh-map routes restore HP40/40; MAIN exits clean, checkpoint unchanged. Three gameplay music sessions zero underruns/recoveries. Earlier end-mission SD migration and death graphic acceptance retained. User accepts fusion; follow-ups [#505](https://github.com/Kharn27/DoomRPG-RE/issues/505) Junction route and [#506](https://github.com/Kharn27/DoomRPG-RE/issues/506) items-used provenance remain open; LOAD not exercised in final capture. No all-map or exhaustive cause parity claim. Final docs-only commit CI pending.

## Capture and scope

`platformio-device-monitor-261203-125631.log`: 358045 bytes, 2433 splitlines, SHA256 `3b476d61872286448fbf9fa97807152c9df50faf8834186fb5a862a2e5006d0a`. One power-on reset; Sector 1 map 2, checkpoint slot09, alternate panel inversion off, logical 160x120/38400 B, physical 320x240, no PSRAM, shapeData/mediaTexels NULL. No unexpected reset/panic in capture. Build attribution contextual, not a binary stamp.

| Death | Lethal commit / cause | Draw us | First band us | Heap8 before/during/after | Largest8 |
|---|---|---:|---:|---|---:|
| 1 | probe3 HP4->0 sprite1 defTile29 PHANTOM (924,926) | 226122 | 52961 | 48260/43124/52624 | 30708 |
| 2 | probe4 HP4->0 sprite1 defTile29 PHANTOM (1603,1608) | 222053 | 52974 | 48260/43124/52624 | 24564 |
| 3 | seq18 root271 BARREL EXPLOSION (2364,2370) | 225295 | 52202 | 48260/43124/52624 | 24564 |

Draw lines 932,1615,2378; footer art-four PASS; each 31/31 assets, mask 7fffffff, 30/30 bands, 153600 B, opens1 reads30, scratch5120, audioPumps30 audioBlocks3, error0 file NONE scratch FREE. Mean 224490 us. All reports have itemsUsed=--; enemies 0/1/0, secrets 0/5, XP +0/+6/+0. No claim independent oracle for every report field. READY elapsed 3006/3020/3001 ms.

RETRY lines948,1626 dispatch target2 player entry snapshot saveWrite=no, sessions999,1677 HP40/40 fresh, entry FNV690f9d9a. MAIN lines2391-2392 and 2431 clean exit resident empty checkpoint unchanged. Final gameplay audio lines964,1642,2401: 736028+687585+902379=2325992 frames, zero underruns/recoveries/gapsOver90us; max publish331ms. Menu track natural EOF line230 separately reports 812 underruns/1 recovery, not attributed to death renderer. No claim that all audio across the boot has zero underruns.

Earlier P2/P3a/P3b/P3c evidence retained in respective milestone files. No runtime edits after tested P3d. Residual Junction route and unknown item-use count are tracked independently; LOAD not exercised here, no new claim. Unknown or other unexercised death producers remain fail-closed. No fresh SD assets for P3d.

## Acceptance

P3d hardware PASS in exercised scope, user accepts fusion. PR CI for tested code success; documentation-only follow-up required before merge. No further firmware modification under this PR.
