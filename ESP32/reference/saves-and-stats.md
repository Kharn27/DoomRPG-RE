# Save/LOAD, checkpoints, progression and mission statistics

Technical capitalisation — retained source records, not a current-state specification. Each record is searchable by its original filename/title. Old PASS/PENDING, file paths, sizes, branch names and implementation decisions are scoped to their original date; use current code and active documentation to establish current behavior. Original text is preserved verbatim; historical intra-record references may name retired files, which are indexed in this directory. Read only the relevant record.

## Record index

- [END-MISSION-STATS — FINAL-SYNC (integration validation pending)](#record-2b8a098877b3b523) — `MILESTONE_END_MISSION_STATS_FINAL_SYNC.md:1`
- [END-MISSION-STATS P1-R — CYD PASS (3 December 2026)](#record-b7f7bf036709614d) — `MILESTONE_END_MISSION_STATS_P1R_CYD_PASS.md:1`
- [END-MISSION-STATS P1-R — opt-in runner migration (pending CI / CYD)](#record-9a17ee909e928eaf) — `MILESTONE_END_MISSION_STATS_P1R_PENDING_CYD.md:1`
- [END-MISSION-STATS P1 — committed pickup history (pending CI / CYD)](#record-3b45c43483fba25e) — `MILESTONE_END_MISSION_STATS_P1_PENDING_CYD.md:1`
- [END-MISSION-STATS P2a-R1 — CYD PASS (2026-12-03)](#record-4d0519696ee8fe51) — `MILESTONE_END_MISSION_STATS_P2A_CYD_PASS.md:1`
- [END-MISSION-STATS P2a — real isolated SD transport (pending CI / CYD)](#record-469a80e52f7bb861) — `MILESTONE_END_MISSION_STATS_P2A_PENDING_CYD.md:1`
- [END-MISSION-STATS P2a-R1 — retained heap diagnostic](#record-3f9d5361665be0ee) — `MILESTONE_END_MISSION_STATS_P2A_R1_PENDING_CYD.md:1`
- [END-MISSION-STATS P2b-R2 — CYD PASS (2026-12-03)](#record-23ebffb461ee11ce) — `MILESTONE_END_MISSION_STATS_P2B_CYD_PASS.md:1`
- [END-MISSION-STATS P2b — actual V12 session replacement (pending CI / CYD)](#record-f7f489cc038e6bd9) — `MILESTONE_END_MISSION_STATS_P2B_PENDING_CYD.md:1`
- [END-MISSION-STATS P2b-R1 — fix invalid dirty pickup fixture](#record-72b762e57516d2e5) — `MILESTONE_END_MISSION_STATS_P2B_R1_PENDING_CYD.md:1`
- [END-MISSION-STATS P2b-R2 — distinguish checkpoint reprime and isolate audio](#record-01d32413a4c6685e) — `MILESTONE_END_MISSION_STATS_P2B_R2_PENDING_CYD.md:1`
- [END-MISSION-STATS P2c — CYD PASS (2026-12-03)](#record-95b3aa99f6c8ffe8) — `MILESTONE_END_MISSION_STATS_P2C_CYD_PASS.md:1`
- [END-MISSION-STATS P2c — full V11 checkpoint reload](#record-b7f9c34f4f34c6b9) — `MILESTONE_END_MISSION_STATS_P2C_PENDING_CYD.md:1`
- [END-MISSION-STATS P2d1-R1 — CYD PASS](#record-1919fc35813c0ed7) — `MILESTONE_END_MISSION_STATS_P2D1_CYD_PASS.md:1`
- [END-MISSION-STATS P2d1 — real movement pickup](#record-4d9adea2ee60587f) — `MILESTONE_END_MISSION_STATS_P2D1_PENDING_CYD.md:1`
- [END-MISSION-STATS P2d1-R1 — isolated real map pair](#record-6a173f0dfff99183) — `MILESTONE_END_MISSION_STATS_P2D1_R1_PENDING_CYD.md:1`
- [END-MISSION-STATS P2d2 — real BSP crate CYD PASS](#record-3fd06e95d0cc8212) — `MILESTONE_END_MISSION_STATS_P2D2_CYD_PASS.md:1`
- [END-MISSION-STATS P2d2 — real BSP crate, combat and pickup](#record-0c0628f394f1e0a0) — `MILESTONE_END_MISSION_STATS_P2D2_PENDING_CYD.md:1`
- [END-MISSION-STATS P2d2-SYNC — CYD PASS](#record-7cf22c442a8b9c97) — `MILESTONE_END_MISSION_STATS_P2D2_SYNC_CYD_PASS.md:1`
- [END-MISSION-STATS P2d2-SYNC — LOAD/SAVE UI integration gate](#record-62b853530778b42f) — `MILESTONE_END_MISSION_STATS_P2D2_SYNC_PENDING_CYD.md:1`
- [END-MISSION-STATS P3a — CYD PASS](#record-8887469b20ccb6ad) — `MILESTONE_END_MISSION_STATS_P3A_CYD_PASS.md:1`
- [END-MISSION-STATS P3a — real ordinary monster combat (pending CI/CYD)](#record-ce837cc9ef66cdeb) — `MILESTONE_END_MISSION_STATS_P3A_PENDING_CYD.md:1`
- [END-MISSION-STATS P3b-R — CYD PASS](#record-f01ef3fd5fa47a10) — `MILESTONE_END_MISSION_STATS_P3B_CYD_PASS.md:1`
- [END-MISSION-STATS P3b — real killed monster checkpoint (pending CI/CYD)](#record-9a131683aeed259f) — `MILESTONE_END_MISSION_STATS_P3B_PENDING_CYD.md:1`
- [END-MISSION-STATS P3c1 — CYD PASS](#record-eb3d32899ae945aa) — `MILESTONE_END_MISSION_STATS_P3C1_CYD_PASS.md:1`
- [END-MISSION-STATS P3c — liveness versus visibility (pending CI/CYD)](#record-0f2b41e28ed7acfb) — `MILESTONE_END_MISSION_STATS_P3C_PENDING_CYD.md:1`
- [END-MISSION-STATS P4a — CYD PASS](#record-58e0b11d3013c43e) — `MILESTONE_END_MISSION_STATS_P4A_CYD_PASS.md:1`
- [END-MISSION-STATS P4a — legacy secret line semantics (pending CI/CYD)](#record-0562305c73359f3b) — `MILESTONE_END_MISSION_STATS_P4A_PENDING_CYD.md:1`
- [END-MISSION-STATS P4b — CYD PASS](#record-07ed3563680e97d9) — `MILESTONE_END_MISSION_STATS_P4B_CYD_PASS.md:1`
- [END-MISSION-STATS P4b — canonical secret command and V12 persistence (pending CI/CYD)](#record-ea921d9794fe42cd) — `MILESTONE_END_MISSION_STATS_P4B_PENDING_CYD.md:1`
- [END-MISSION-STATS P4c — CYD PASS](#record-68bf9580759e8079) — `MILESTONE_END_MISSION_STATS_P4C_CYD_PASS.md:1`
- [END-MISSION-STATS P4c — real SELECT secret reward (pending CI/CYD)](#record-f87dd14e92dbd82d) — `MILESTONE_END_MISSION_STATS_P4C_PENDING_CYD.md:1`
- [END-MISSION-STATS P5 — integrated source report and actual handoff (CYD PASS: fresh and V12 resume)](#record-542e9c7c3e2c0096) — `MILESTONE_END_MISSION_STATS_P5_PENDING_CYD.md:1`
- [END-MISSION-UI P1 — pending host CI and classic CYD](#record-a7cf5a5c4a4b1a42) — `MILESTONE_END_MISSION_UI_P1_PENDING_CYD.md:1`
- [END-MISSION-UI P2 — build-time flash background, CYD + CI PASS](#record-72df2dfb760478c0) — `MILESTONE_END_MISSION_UI_P2_PENDING_CYD.md:1`
- [LOAD-SAVE-UI P1 — pending CYD](#record-f03b77cc0c2cc80b) — `MILESTONE_LOAD_SAVE_UI_P1_PENDING_CYD.md:1`
- [LOAD-SAVE-UI P2 — pending CYD](#record-6c9df9b965b75cf2) — `MILESTONE_LOAD_SAVE_UI_P2_PENDING_CYD.md:1`
- [LOAD-SAVE-UI P3a — CYD PASS in exercised scope](#record-9a22a8b6a1270fc5) — `MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md:1`
- [LOAD-SAVE-UI P3 — pending CYD](#record-212f39773a231d3c) — `MILESTONE_LOAD_SAVE_UI_P3_PENDING_CYD.md:1`
- [ARCH-RC2 — première interposition active remplacée par deux hooks natifs explicites](#record-7db40b0b6089cbb7) — `MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md:1`
- [ARCH-RC14 — Retrait SAVE/System HUB/Input/Session — PASS CYD borné](#record-a54a98986479e035) — `MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md:1`
- [SCRIPT + END-MISSION-STATS — delivery sync](#record-2404bb221b8c1637) — `MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md:1`
- [SCRIPT + END-MISSION-STATS — combined delivery CYD + CI PASS (6 December 2026)](#record-83f5330299a0db19) — `PORTING_STATUS.md:72`, `DOCUMENTATION.md:72`
- [PERF-UI P1f — CYD validated ROM-backed LOAD/SAVE (6 December 2026)](#record-cbb6b73f9dfbd779) — `PORTING_STATUS.md:76`, `DOCUMENTATION.md:76`
- [SCRIPT + END-MISSION-STATS — combined delivery gate (6 December 2026)](#record-defcae747b625fcd) — `PORTING_STATUS.md:84`, `DOCUMENTATION.md:80`
- [END-MISSION-STATS P5 — fresh and V12 resume CYD PASS (5 December 2026)](#record-144ab43c8f181700) — `PORTING_STATUS.md:88`, `DOCUMENTATION.md:84`
- [END-MISSION-STATS P4c — CYD PASS (5 December 2026)](#record-90d9d60091cad18f) — `PORTING_STATUS.md:93`, `DOCUMENTATION.md:89`
- [END-MISSION-STATS P4b — CYD PASS (4 December 2026)](#record-98f34f271ee4d12a) — `PORTING_STATUS.md:96`, `DOCUMENTATION.md:92`
- [END-MISSION-STATS P4a — CYD PASS (4 December 2026)](#record-ec4e71be88601b83) — `PORTING_STATUS.md:100`, `DOCUMENTATION.md:96`
- [END-MISSION-STATS P3c1 — CYD PASS (4 December 2026)](#record-24fa170db3f39e12) — `PORTING_STATUS.md:104`, `DOCUMENTATION.md:100`
- [END-MISSION-STATS P3b-R — CYD PASS (4 December 2026)](#record-0344e57efe8a885d) — `PORTING_STATUS.md:108`, `DOCUMENTATION.md:104`
- [END-MISSION-STATS P3a — CYD PASS (4 December 2026)](#record-6aa38e7fdf8ebf8f) — `PORTING_STATUS.md:112`, `DOCUMENTATION.md:108`
- [END-MISSION-STATS P2d2-SYNC — CYD PASS (4 December 2026)](#record-0c5435df73fffb0d) — `PORTING_STATUS.md:116`, `DOCUMENTATION.md:112`
- [LOAD-SAVE-UI P3a — CYD visual acceptance (4 December 2026)](#record-ebf21c3b2b1f9a48) — `PORTING_STATUS.md:128`, `DOCUMENTATION.md:124`
- [END-MISSION-UI P2 FINAL — CYD + CI PASS (1 décembre 2026)](#record-5b5e37822ad931b2) — `PORTING_STATUS.md:236`, `DOCUMENTATION.md:232`
- [GAME-S1 P1 — #444 humains SHOW/HIDE persistants, PASS CYD (24 novembre 2026)](#record-37fa331f34c879e5) — `PORTING_STATUS.md:394`, `DOCUMENTATION.md:390`
- [ARCH-RC14 — 4 wrappers SAVE/System HUB/input/session retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)](#record-f0450fd100dcaf1a) — `PORTING_STATUS.md:588`, `DOCUMENTATION.md:565`
- [PR #218 — clôture matérielle : luminosité persistante, Config v23 et keybindings desktop retirés (18 octobre 2026)](#record-5b5d57094f0bdb31) — `PORTING_STATUS.md:2512`
- [Dernier playtest CYD : sauvegarde et limites persistantes (2026-10-13)](#record-24badee3186fde96) — `PORTING_STATUS.md:3724`
- [Multi-save PR #207 — P1 death-menu CYD PASS, P2 accepted (2026-10-10)](#record-d77ab750c426fa5b) — `PORTING_STATUS.md:4029`
- [Native SD multi-save — CYD gameplay PASS, navigation accepted (2026-10-08)](#record-96ae9281e529b315) — `PORTING_STATUS.md:4039`
- [Prochain jalon — multi-save SD : 10 slots, AUTO conditionnel (2026-10-08)](#record-fb9b87d58cf2af9c) — `PORTING_STATUS.md:4057`
- [Render shapeData helpers — real-CYD PASS, merge checkpoint (2026-10-08)](#record-ffecbfb7a7ac5f38) — `PORTING_STATUS.md:4071`
- [PR #266 — projection géométrique native sans demi-largeur persistante : PASS CYD (8 novembre 2026)](#record-263cb7b6771571ab) — `DOCUMENTATION.md:1291`

---

<a id="record-2b8a098877b3b523"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_FINAL_SYNC.md:1`

# END-MISSION-STATS — FINAL-SYNC (integration validation pending)

PR #499; merge parents: stats docs `20b4616b4c049385ec642ba231c758dd11d6d803`, main `0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e`; common base `54b9a05d6e71df8826cf6f5669539c637aa2fb37`. P5 validated firmware 8f350b95889fbdd188f7af88a5a8c548968c9dcb, CI 47504737744 SUCCESS. Stats docs CI 47512436642 and main CI 47512348479 SUCCESS. No new functional milestone.

Integration: start from exact main tree, preserve all LOADING-UI files/assets and host tests, apply the exact stats-only presentation and CI hunks (verified that the same hunks reproduce the former stats files byte-for-byte from the common base). Both historical document prefixes retained. All remaining stats paths copied by their original blob SHA, except two stale diagnostic strings in save/transition handoff, now V12 / V1..V11 compatible. No save layout, CRC, reader/writer, threshold, gameplay or art change relative to validated P5 and merged main. Existing historical V11 topology labels remain truthful and unchanged. No force push or merge into main.

Additional pre-sync CYD capture `platformio-device-monitor-261205-123100.log`, 274351 bytes, SHA256 042c7442dbf1b4249f28ed3cfedb5266b6613ce0b8ddd180d76b0ae5695c0f98: one power-on, two slot01 V12 loads 5604B, player a7d19024, exact runtime/monster/drop fingerprints, two 74-object reports (68 BSP +6 dynamic), enemies 25/30 ->29/30, secrets4/6, XP169 ->194, credits22, elapsed616748/641095ms. Both physical DRAW PASS 29/29 assets, 30/30 bands, scratch5120 freed; SOURCE/PAINT/ACK fingerprints 58c391d5 and 4895a5c6, completion8000 until ACK, target8001 fresh baseline169/194. Second report outside touch rejected. Final MENU-READY checkpoint unchanged, no save write, sampled ALIVE heap8 minimum51032B. Old loading presentation, no binary SHA in log, not evidence for the combined firmware. Missing ADPCM assets, SFX-only, no music playback claim.

Final gates: combined CI host suite, both production and runner builds, ELF isolation, unchanged safety guards. On normal matching CYD profile with existing loading RGB565 files, preserve slot01 (backup first, no SAVE): LOAD slot01, confirm new loading art and READY, finish Entrance, verify report/physical owner and outside-touch rejection, ACK once, new loading art to Junction and TARGET/READY, return to menu without saving. Repeat runner only if CI or integration diff exposes a runner regression; P4c 134/134 and P5 evidence retained. Do not mark hardware or CI PASS until observed. No merge without explicit user permission.



---

<a id="record-b7f7bf036709614d"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P1R_CYD_PASS.md:1`

# END-MISSION-STATS P1-R — CYD PASS (3 December 2026)

Tested exact clean SHA 4ae9d793cbe7978de17aa5988f3664b01a15789b, inverted classic CYD, single POWERON_RESET. CI push 47103338358 SUCCESS; no separate PR workflow observed. Capture platformio-device-monitor-261203-132405.log: 1+1+53+53 = 108/108 PASS, zero FAIL/SKIP/UNSAFE. Four resource/dynamic owner fixtures: 8 accepted/4 refused, duplicate weapon/key, five credits one object, two-item rollback to six; 12 spawns/11 accepted/eight slots, legacy unknown and exact rollback/restore. Four exact player/drop/immutable/queue witnesses. 107 exact heap handbacks, known one-time SD -200 B (113232 -> 113032 B), final 113032 B; sampled heap8 min64640 largest40948 stack1980. NULL shapeData/mediaTexels, no unexpected reset or MAPFLASH writes observed. No actual checkpoint transport or physical audio tested. Production boot probes removed; do not infer real pickup/crate gameplay or V11/V12 on-disk parity from this test. Next P2a: real isolated checkpoint capture/write/read/drop-section restore, then full session reload and gameplay/report integration. Draft remains open.



---

<a id="record-9a17ee909e928eaf"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P1R_PENDING_CYD.md:1`

# END-MISSION-STATS P1-R — opt-in runner migration (pending CI / CYD)

Main 061b1a410a5bcc3a1854bb8dd96108313189a28f; sync 6ab0ecab99fb279c5658417ccd9f3713dd80706b. Preserve PR #499 and both existing exact fixture assertion matrices. Main synchronization is a non-force two-parent integration. Historical P1 document describes the former boot probe, not the current workflow.

MISSION STATS: one live-gameplay case in fresh Junction, no user checkpoint, no physical audio, no save transport. Both original owner fixtures execute only after real session admission; resource fixture restores player and resource owner, dynamic fixture restores drop owner, external player/drop snapshot and immutable runtime equality, pose and empty queue checked. A fixture failure parks after cleanup (conservative unsafe), no false PASS. Production Arduino build excludes both probes and registry; host dog oracle still executes its fixture. Exact frozen SDL-F27 inverse retained, session source restored to main, no new historical hash. Main test runner save namespace retained in merged V12 save owner.

Test esp32-cyd-test-runner-inverted: select MISSION STATS, then FULL twice (53 registered cases per full run), capture one boot. Require mission_stats via cyd_test_report.py, clean SHA, profile inverted, min-full 2. CI must pass first. No CYD or local firmware build claimed.

Remaining: real V12 save/load roundtrip in isolated namespace, legacy V11 compatibility on actual storage, actual crate transformation and gameplay pickup/report integration, all remaining stats families. Do not overwrite personal V11 saves; old firmware cannot read V12. No merge authorization.



---

<a id="record-3b45c43483fba25e"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P1_PENDING_CYD.md:1`

# END-MISSION-STATS P1 — committed pickup history (pending CI / CYD)

Base main 36501ca1f103b6321869b2eae2bdb327bea6490a; #497 merged, DMA #494 integration docs-only.
Scope: exact physical report item count, not the remaining campaign/credit/XP audit.

## Legacy and native evidence
- src/Entity.c Entity_touched types 3/4/5/6/16: a pickup is an accepted world item removed by the touch transaction, not a resource-unit delta. Health/armor/ammo/inventory refusal leaves the item. Duplicate weapons and already-held keys can be accepted without resource gain. Player_addCredits in the original always returns true; do not invent a cap.
- esp_native_gameplay_player_resources.c applyCandidate -> markCandidateTaken -> rollbackAppliedWorld; setConsumed is private and used only on the accepted static pickup and rollback. Crate-transformed loot retains its BSP index. Script removal has separate ownership; not a pickup. Count one per accepted candidate, not per ammo/credit unit. Dynamic drop slots are separate and cyclic; taken slot bits cannot recover overwritten history.
- No meaningful fixed denominator for all pickups (scripts/crates/dynamic slots). OBJETS is an absolute BSP-origin + dynamic count. OBJETS CARTE is the BSP-only count when full static history is known but dynamic history is not. -- for unknown static history. Do not equate 94/121 with global item completion.
- Native time and XP use progress baseline; legacy Player_setup resets moves/xp and starts wall-clock timer. Player_addLevelStats accumulates time/moves and three completion masks; native exit currently commits only completedLevels. Legacy Player_fillSecretStats uses line flags 8 and 64 (current open), Player_fillMonsterStats tests monster pointer and sprite hidden/death flags; native parity of unusual script/respawn cases remains P2+.
- Credits remain explicitly CREDITS SOLDE. Original addCredits is unconditional addition. Need audit income/spending, rewards and EV_INCSTAT (#484) separately. #380 save topology capacity and #381 endgame route remain separate.

## Checkpoint contract
V12 explicit magic/version, same 5604-byte record; reuse the 3 previously-zero bytes in the 144-byte dynamic snapshot for little-endian count+1 (0=unknown, max exact 16777214; overflow => unknown). No extra save bytes/heap/bitset. The record CRC covers the entire section and nonzero codes participate in the drop FNV; zero code retains V11 fingerprints. V11 accepts only zero old padding; all V1..V11 dynamic histories remain unknown, including after saving again. Fresh maps start with exact zero. Count only after sync redraw success or normal immediate commit; provisional taken flags and rollback do not increment the ledger. Runtime snapshots used by combat also preserve the new code. Old firmware cannot read V12; use a spare slot and back up SD saves before testing; do not overwrite personal V11 slots.

## Automated proof requested
Production dynamic owner fixture runs once at first native session before first frame. 12 synthetic spawns in 8 slots, 11 accepted, one refused, rollback before commit, overwrite taken and visible slots, snapshot/restore, corrupted history rejection, V11 unknown, reset to zero, exact restoration of the real owner. No RNG, SD file or gameplay mutation remains. Host dog-corpse oracle extended with same production fixture, previous tests retained. This is not a full pickup/resource/SD integration matrix; real serial witnesses and additional host gates needed before merge.

Normal esp32-cyd test after CI SUCCESS: open a V11 Entrance checkpoint; look for [MISSIONSTATS] FINAL PASS scope=dynamic-pickup fixtureRestored=1. Finish it, expect OBJETS CARTE only when static full history is known (not total). Continue -> Junction. Start a fresh mission, pick items including a drop, save in a NEW spare slot, return menu and reload; check PICKUP/SNAPSHOT/RESTORE/REPORT, actual V12 save 5604 B, and new-map count reset. Preserve normal DRAW 320x240 P2 / 5120 B scratch / zero SD graphics, M_INTER, heap/largest and NULL invariants. No material PASS or local firmware build claimed. No merge before CYD proof.

Remaining campaign scope: deterministic resource-family/rollback fixtures, credits income/spend, XP/script gains, enemies/secrets special cases, time/moves and campaign masks. Do not imply P1 solves those.

P1b: second production CYD fixture now exercises actual native player resource primitives, applyCandidate, markCandidateTaken and rollbackAppliedWorld. 12 candidates, 8 accepted, 4 capacity refusals, duplicate axe/key, alternate ammo, 5 credits counted as one object, two-item rollback -> six, real owner/player byte restoration. This does not pretend to exercise crate conversion itself or the SD file transport; those remain live integration witnesses. Both fixtures execute once before first frame, sequentially, not in the compositor.



---

<a id="record-4d0519696ee8fe51"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2A_CYD_PASS.md:1`

# END-MISSION-STATS P2a-R1 — CYD PASS (2026-12-03)

Exact clean SHA e69b242e8915c40a933e277b880fa66f0377e747, main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a, push CI 47108165900 SUCCESS. Inverted CYD, platformio-device-monitor-261203-135610.log, one POWERON_RESET, 10+1+1+54+54=120/120 PASS, zero FAIL/SKIP/UNSAFE. Four actual V12 save/read/drop-section restore, malformed V11 padding and bad V12 CRC rejects, generated V11 unknown restoration, V12 unknown migration, exact player/drop/pose/runtime/queue and owned file deletion. Two P1-R fixture pairs. No user save IO, no full session reload or actual movement pickup proven.

118 exact heap handbacks; first SAVE ISOLATION -200 B (112648->112448); first atomic save -444 B (capture tail live 70120 -> atomic tail live 69676, tail allocation 3524 including overhead; after free 73200, stable through read/restore/delete), world release 112448->112004. Three repeat storage cases exact 112004->112004, both full passes all handbacks exact. First complete atomic transaction retains 444 B once in tested boot; allocation identity not established, no evidence of cumulative leak, no threshold change. Sampled min heap8 63612, largest 40948, stack2012. P2a-R1 passes original common guards and additional exact repeat guard. Keep diagnostic phase samples. Next P2b actual loadCheckpoint/reprime; generated V11 is not independent historical user file. No production policy or format changes implied by this acceptance. Draft only.



---

<a id="record-469a80e52f7bb861"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2A_PENDING_CYD.md:1`

# END-MISSION-STATS P2a — real isolated SD transport (pending CI / CYD)

P1-R CYD 108/108 + push CI PASS documented separately. Main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a integrated at 0e6a4ca7c8a9ee7c816c8150e871a66ab7ee5af7. Keep PR #499.

New MISSION STORAGE suite uses fresh Junction, actual owner capture, saveNow and atomic write/readback, real record parser/preview, drop-section reset/restore and exact drop snapshot. Seed one accepted drop using production pool APIs (not a real movement pickup). V12 code=2, count=1, 5604 bytes. Two negative records written using actual serializer: V11 with nonzero reserved history and recomputed CRC; V12 with damaged record CRC. Both must fail production full record validation. Generate compatible V11 using actual capture, old magic/version and zero code/legacy FNV, recompute CRC. Read/restore unknown history; save as V12 and prove still unknown. V11 generated fixture is not a historical user file. No full loadNow, real gameplay pickup or UI claim. Diagnostic slot10 only; refuse any preexisting file; delete only three acquired paths; verify cleanup and restore slot1. Production paths remain guarded. Exact player/drop/pose/immutable/queue handback; unsafe park if restore/cleanup uncertain. All test code excluded from production, parser TNRs and ELF checks extended. No new production algorithm or persistent format change in P2a.

After CI passes: esp32-cyd-test-runner-inverted, MISSION STORAGE once, FULL REGRESSION twice (54 each, 109 total). Require mission_storage and mission_stats using clean SHA and profile inverted. No personal saves. If occupied, inspect only /CYDTEST-slot10.sav, .tmp and .bak; do not delete user saves. Full real reload remains P2b.



---

<a id="record-3f9d5361665be0ee"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2A_R1_PENDING_CYD.md:1`

# END-MISSION-STATS P2a-R1 — retained heap diagnostic

P2a candidate 498d9cd9e73623fda46ca647c1ae960181e06835, push CI 47106719455 SUCCESS; main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a unchanged at diagnosis. Hardware log platformio-device-monitor-261203-133717.log: all five mission storage witnesses PASS, real slot10 V12 5604B code2, V11 padding rejected with valid CRC, V12 bad CRC rejected, generated V11 unknown preserved across V12 upgrade, exact player/drop/pose/immutable/queue and three paths removed. But CLEAN before112656 after112012 (-644B), memory0, case FAIL reason4, unsafe1. No reboot/panic. Sampled min73200 largest55284 stack2940. No PASS declaration. Known first SD retention 200B is precedent, not established explanation of this entire delta. Residual 444B is hypothesis only.

R1 adds diagnostic phase heap/contiguous-block samples around seed, capture, atomic write, tail free, preview, record parse, section restore, file cleanup and world release. Save capture/commit short-circuit semantics preserved; diagnostic logs compiled out of production. Shared per-case 512 and run 1024 guards unchanged; no rebaseline or allowance increase. From second successful MISSION STORAGE execution on same boot, exact heap handback required by both firmware and report, with adversarial repeat test. No production save format or owner policy change. If further failure, use stage samples to locate owner; do not normalize unexplained loss.

Next inverted CYD: boot once; run SAVE ISOLATION (10) first to separate existing first-SD transaction cost; MISSION STORAGE twice (1+1); FULL REGRESSION twice (54+54), total120. Capture all from boot. Require all five mission witnesses each of four storage cases and exact heap handback on repeats, no FAIL/SKIP/UNSAFE. If parked send log immediately, no reset mid-capture. Do not touch personal saves. Full session reload P2b remains pending.



---

<a id="record-23ebffb461ee11ce"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2B_CYD_PASS.md:1`

# END-MISSION-STATS P2b-R2 — CYD PASS (2026-12-03)

Tested SHA 8ab9547d7e3502ce87eba2f3274d08bb5f3996cb, push CI 47116375202 SUCCESS. Main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. Serial platformio-device-monitor-261203-143953.log, one POWERON, inverted runner, 68/68 PASS, no fail/skip/unsafe. Runs 10+1+1+1+55, one full regression (second requested full not captured). All three real V12 checkpoint reloads passed SAVE/LOAD/ACTIVE and returned exact 111348B. Saved serial1 picked1, dirty serial2 picked2 credits+9, restored player FNV86f27cce drops b2cda7aa, arena bc432a0f, pose992,1888 angle64, BSP0. Loading released at 100%, fresh-frame skipped, final world visible, queue empty, SOUND OFF scoped and prior ON restored. Test file slot10 removed, userIO0. 66/68 exact case handbacks; first SD -200 (111992->111792), first atomic -444 (111792->111348); allocation identity not proved. Minimum sampled heap62956 largest40948 stack2176. No flash erase/write. This closes V12 full-reload fixture boundary; generated V11 section restore already tested but full V11 reload and actual movement pickup/UI parity remain. Audio-on teardown outside scope. No claim of second full regression or all-map checkpoint coverage.



---

<a id="record-f7f489cc038e6bd9"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2B_PENDING_CYD.md:1`

# END-MISSION-STATS P2b — actual V12 session replacement (pending CI / CYD)

P2a-R1 120/120 documented in P2A_CYD_PASS, docs-only 18cf12467bcf12a7f93ccff0d91e88444f1c278d. Main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. PR #499.

MISSION RELOAD: fresh real Junction (map9), acquire absent isolated slot10 only; seed one committed dynamic pickup via pool API and +7 credits, capture exact expected player/drop snapshots, real saveNow V12; dirty live state +9 credits and pickup count 2; select explicit slot10 through the production loadCheckpoint API (never scan other slots), restore expected count1/player/drops. Verify resume pending before normal coordinator service, delete only acquired three paths, reset diagnostic selection, then re-service the replacement session on the same live lease. Require active world, loading released, exact player/drop/pose, dynamic count1 BSP0, immutable runtime and empty input; normal release and common memory guard, exact repeat heap gate in firmware and strict report. No production save change. All diagnostic symbols excluded from production. Generated V11 section compatibility already validated; full V11 session load, real movement pickup/crate conversion and report integration remain separate. No user save needed.

Test after green CI: esp32-cyd-test-runner-inverted, one boot, SAVE ISOLATION once (10), MISSION STORAGE once (1), MISSION RELOAD twice (2), FULL REGRESSION twice (55+55), total123. All three reload witnesses each time (four reloads). Existing first SD and first atomic transaction separated. If unsafe park, send log; do not reset during capture. No local build or hardware result claimed for P2b.



---

<a id="record-72b762e57516d2e5"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2B_R1_PENDING_CYD.md:1`

# END-MISSION-STATS P2b-R1 — fix invalid dirty pickup fixture

P2b 409fba80a1a916a6fb5e3cd9ab4898c4aaa76017, push CI 47112467058 SUCCESS, main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. CYD log platformio-device-monitor-261203-141757.log: SAVE ISOLATION 10/10 PASS; MISSION STORAGE 1/1 PASS; MISSION RELOAD failed before loadCheckpoint (no MISSION-RELOAD-SAVE or LOAD witness). V12 actual save 5604B dynamicCode2 serial1 next1, playerFNV86f27cce. The fixture called recordCommittedPickups(1) with already-counted 1, spawnSerial1, so the existing overflow/serial bound correctly invalidated history (pickupCode0). This is a fixture defect, not evidence of a load defect. Teardown heap exact 111356->111356, memory1, idle=0 from explicit unsafe flag; reason4 unsafe1. No panic or reboot. Known first SD -200 and atomic -444 reproduced.

R1 uses native pool commit + setTaken + committed count for a second drop, verifies savedSerial1 dirtySerial2 next2 both taken and known count2, exact credits delta9. Shared helper retains P2a initial spawn semantics. Strict host parser requires both serial witnesses and rejects invalid substitutions. Stage-specific failure diagnostics added. No production change, no relaxation of the pickup-history invariant, no memory guard change, no full reload PASS claim.

Same test after green CI: esp32-cyd-test-runner-inverted, one boot, SAVE ISOLATION once (10), MISSION STORAGE once (1), MISSION RELOAD twice (2), FULL REGRESSION twice (55+55), total123. On park send log. No personal save IO. Draft only.



---

<a id="record-01d32413a4c6685e"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2B_R2_PENDING_CYD.md:1`

# END-MISSION-STATS P2b-R2 — distinguish checkpoint reprime and isolate audio

P2b-R1 fa0632b307692331197387d01248899e56ad0bb1, log 261203-142629: isolation 10/10 and storage 1/1 PASS, actual V12 save and full load witnesses PASS. Saved serial1 picked1, dirty serial2 picked2, exact player/drop restore, arena bc432a0f, pose992,1888 angle64, production RESUME-VISIBLE and READY, loading release100. Active witness absent: shared CydTestLive_poll requires EspNativeFirstFrame_isReady, deliberately skipped on resume. Real load also starts M_DEAD.wav audio: 72552->51664 (-20888), teardown 111356->90468 (-20888), no close witness. 16384-byte ring plus other allocations, remainder identity unproven. No crash, unsafe park. Not evidence of production menu-exit leak.

R2 adds dedicated resume poll requiring absence of fresh frame, retaining all other lease/root/PAK/runtime/HUD/dispatch gates and loading released. Fresh poll remains strict. Scoped real SOUND OFF during diagnostic load/reprime, restore previous runtime setting on teardown, close audio before map release, no config writes or production changes. No real audio consumer as other gameplay diagnostics; actual checkpoint loading, presentation and service retained. Strict report requires freshFrame=skipped sound=off soundRestored=1. Audio-on resume observed but audio teardown not independently validated by this suite. Common guard and exact repeat unchanged. Test inverted runner after CI green, one boot, isolation10 storage1 reload2 full110 total123. No merge.



---

<a id="record-95b3aa99f6c8ffe8"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2C_CYD_PASS.md:1`

# END-MISSION-STATS P2c — CYD PASS (2026-12-03)
Exact tested 91be99be2a4f2e7fd787bbd642172486165f928b, push CI 47134975112 SUCCESS, main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. Serial platformio-device-monitor-261203-162928.log, one POWERON, inverted runner, all six runs 10+1+2+2+56+56=127/127 PASS, zero fail/skip/unsafe. Four actual V12 and four generated V11 checkpoint reloads. V12 count1 restored from dirty count2, V11 unknown before and after production reprime (not known zero); player/drop/pose exact, arena bc432a0f, BSP0, loading released, queue empty, SOUND restored, userIO0. All eight reloads exact heap111348B. 125/127 case handbacks exact; first SD -200 and first atomic -444 B, identity unproved, no subsequent retention. Minimum runner-sampled heap62956 largest40948 stack2108. No archival original V11 fixture or audio-on teardown claim. P2c closes persistence fixtures, next real MOVE pickup, then crate and report parity; no merge.



---

<a id="record-b7f9c34f4f34c6b9"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2C_PENDING_CYD.md:1`

# END-MISSION-STATS P2c — full V11 checkpoint reload
P2b-R2 CYD PASS 68/68 (one full regression) docs-only 2b02cabea1e5ee6feed615992d1760c3b6e93a3b. P2c extends existing mission_reload suite case1 V12 unchanged, case2 generated V11 5604B, old magic and zero history padding, historical FNV and recomputed CRC via existing P2a helper. Known RAM restored before second synthetic pool commit, so dirty history=2, credits+9; actual load must restore exact old pool/player and report unknown both before and after production reprime. No personal saves; slot10 acquired/removed, same strict sound/owner/heap guards. Not an original archival V11 save. No production code change; report keeps historical single-case schema compatibility, new two-case logs require V11 witnesses in case2. Test inverted runner after green CI: one boot isolation10 storage1 mission reload twice (2+2) full regression twice (56+56), 127 total. Actual movement pickup/crate/UI and other mission statistics remain. No merge.



---

<a id="record-1919fc35813c0ed7"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D1_CYD_PASS.md:1`

# END-MISSION-STATS P2d1-R1 — CYD PASS
2026-12-04. Tested exact firmware c053af44478403f6488f6ddc9146cde5704a53c6, esp32-cyd-test-runner-inverted, CI push 47218479320 SUCCESS. Main verified 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. Serial platformio-device-monitor-261204-001559.log, one POWERON_RESET, six complete runs 10+1+1+1+57+57=127/127 PASS, zero fail/skip/unsafe.
Four independent live Junction leases selected identical pair 879->847 (992,1760->992,1696), arena bc432a0f. Diagnostic initial pose and synthetic visible credit drop only; production queue/dispatch/move/resource transaction owns all consumption and counter changes. Each run: seed serial1 picked0; FORWARD seq1 committed, PLAYERRES credits5, MISSIONSTATS batch1 bsp0 dynamic1 known1 rollback closed; BACK seq2 then FORWARD seq3 preserve picked1, creditDelta5, taken1, serial1, BSP0, script fingerprint and immutable runtime exact, queue empty. Sound scoped off and restored. Four pickups and twelve real movements, no double count. No claim of actual crate destruction/BSP pickup or sound playback yet.
125/127 exact heap handbacks; only first isolation -200 and first atomic storage -444 (111504->111304->110860); every subsequent case including all four pickup leases exact 110860. Sampled minimum heap8 62468, largest40948, reported stack HWM minimum1580 (watch stack in next milestone). Pickup minima72016/47092. No unexpected reset. Prior full V12/generated V11 reload and mission storage regressions pass. Normal runtime shapeData/mediaTexels null; no user save IO; no flash writes observed in cache-hit routes.
P2d1 accepted, no merge. Next P2d2: actual BSP crate combat/consequence then collection, separate scope, fail closed; avoid enlarging live stack. This commit documents hardware only.



---

<a id="record-4d9adea2ee60587f"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D1_PENDING_CYD.md:1`

# END-MISSION-STATS P2d1 — real movement pickup
P2c accepted 127/127, docs-only 58f6f7ccc0c869cbcd8b4d29400eeaa7d993136c. New mission_pickup diagnostic suite index11, total57. Junction header spawn, select first collision-clear non-event/non-entrance neighbor by pure dispatcher plan, seed one visible type3/subtype23 credit drop (metadata parm5), then real classifier/queue/coordinator move, return and reenter. No direct take/count calls; assert one object vs five credits, exact position, drop consumed, no duplication, BSP0, immutable arena, empty queue. Strict owner handback and exact repeat, host negative witnesses and production ELF exclusion. Synthetic drop only, not actual monster death or crate; those and UI parity remain. No production code change. Test inverted runner one boot: MISSION PICKUP twice and FULL REGRESSION twice (2+114=116); if starting cold run SAVE ISOLATION10 and MISSION STORAGE1 first, total127. CI and CYD pending; no merge.



---

<a id="record-6a173f0dfff99183"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D1_R1_PENDING_CYD.md:1`

# END-MISSION-STATS P2d1-R1 — isolated real map pair
2026-12-03, actual cafad908973bbd0bf1b87dd2c8461da9b5094932, CI 47140859957 SUCCESS, main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. Serial platformio-device-monitor-261203-231538.log, 123/127 PASS (10+1+0+0+56+56), four mission_pickup FAIL reason2 check=pickup_neighbor, zero skip/unsafe, no spawn or input, exact heap cleanup 110876 for all four. Overall 125 exact, first -200 SD/-444 atomic only, sampled min heap62484 largest40948 stack1980. One poweron. No regression in prior suites.
R1 uses a diagnostic-only initial placement override in the existing live lease, after verifying the real resident Junction identity. Search all 1024 cells deterministically for nearest pair of empty non-event/non-entrance/non-secret cells, both directions collision-clear, no linked sprites; no modification to map, collision, scripts or production spawn policy. The regular header spawn remains unchanged for all other cases. Fresh entry routes still execute, then normal dispatcher preflight confirms the chosen target. Three real queued moves with one visible synthetic credit drop, one pickup, credit+5, BSP0, unchanged script fingerprint/arena, sound scoped off and restored, exact repeat heap. Parser validates cardinal pair, sequence, origin/target and negative fixtures; no production code changes. Candidate pending CI/CYD. First run SAVE ISOLATION10, MISSION STORAGE1, MISSION PICKUP twice; only if both PASS run FULL REGRESSION twice (127 total). No merge.



---

<a id="record-3fd06e95d0cc8212"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D2_CYD_PASS.md:1`

# END-MISSION-STATS P2d2 — real BSP crate CYD PASS
2026-12-04. Exact tested firmware f50dab1c6c9ec161eac6217c3626b6cadd9f9da0, esp32-cyd-test-runner-inverted, CI push 47232230077 SUCCESS. Main now verified 54b9a05d6e71df8826cf6f5669539c637aa2fb37; tested branch predates that LOAD-SAVE-UI merge. Serial platformio-device-monitor-261204-114544.log. One POWERON_RESET; 1+1+58=60/60 PASS, zero fail/skip/unsafe. One complete regression rather than two originally planned; targeted scenario executed three times. No independent standalone storage/isolation runs in this boot; both passed inside full regression.
Three genuine Junction BSP crate sessions: origin646 (416,1312), east angle0, target647 (480,1312), sprite10, def162 parm0xfff. SELECT seq1 pistol weapon2, ammo8->7, actual combat damage11 armorDamage7, RNG combat2/consequence1, transform def96 (type3/subtype23), no explosion, rollback closed. Before pickup BSP0 dynamic0 credits0. FORWARD seq2 committed BSP1 dynamic0 credits5; BACK seq3 and FORWARD seq4 preserve same totals, consumed1. Exact full player snapshot, immutable arena bc432a0f, script unchanged, empty queue. Sound scoped off and restored, exact RNG table restoration, no refill admitted. Three actual shots and nine actual moves, no double count. Deterministic RNG fixture, not statistical coverage; no empty/trap or monster-kill coverage claimed.
Heap runner boot110840, stable110196 after first isolation -200 and atomic storage -444; 58/60 exact handbacks. Crate targeted runs exact110840, full regression exact110196; targeted min71988 largest47092 stack2032; all runs sampled min62248 largest40948 stack1836. No unexpected reset. Test-only static footprint increased versus prior firmware; no production memory claim. V12/V11/storage regressions pass within full. No user save IO, shapeData/mediaTexels null. P2d2 accepted in exercised scope, no merge. Next synchronize latest main (save UI changed shared save source), retest integration before new gameplay milestone. Documentation only.



---

<a id="record-0c0628f394f1e0a0"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D2_PENDING_CYD.md:1`

# END-MISSION-STATS P2d2 — real BSP crate, combat and pickup
2026-12-04. P2d1 CYD PASS 127/127, docs-only da3837b234fc23a2b3c7699e5e0f352c1f395627. Main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a. New diagnostic-only suite mission_crate index12 (58 total cases). Select real linked pistol-breakable Junction crate on a non-event tile with no other linked entity, adjacent empty event-free source, exact sole collision blocker. Explicit diagnostic spawn override faces crate; no topology/world change. Actual SELECT through queue + action service. Scoped Random_t fixture table bytes=2 and next=0, no refill, exact 3-byte combat/consequence consumption, restore original process table after release; fail closed if table changed. No hidden generator changes intended. Expected transform into 5-credit BSP loot, ammo-1, count still 0 until real MOVE; three actual forward/back/forward moves, BSP count1/dynamic0, exact player state incl credit+5, no double count, immutable runtime and scripts unchanged, sound off/restored, exact repeat heap. RNG fixture deliberate, no statistical/random outcome coverage. No actual crate-pair identity or hardware availability claimed before test. Parser strict, host positive and negative witnesses, ELF exclusion. No production code change; no merge.
Test inverted runner SAVE ISOLATION10, MISSION STORAGE1, MISSION CRATE twice, then FULL REGRESSION twice only if targeted tests pass (129 total). Watch stack low-watermark (P2d1 1580). CI and CYD pending.

Build correction: original c87d250 report syntax failed CI 47228108031; 0a6ed9f fixed parser and host witnesses passed in CI 47231525241 but both local inverted and CI normal runner failed at legacy DoomRPG.h enum false/true included from the C++ crate suite. Move the diagnostic RNG lease into a C translation unit with a C++-safe narrow header; retain original no-refill/exact-restore contract and ELF exclusions. No production change. New CI pending.



---

<a id="record-7cf22c442a8b9c97"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D2_SYNC_CYD_PASS.md:1`

# END-MISSION-STATS P2d2-SYNC — CYD PASS
2026-12-04. Exact tested SHA 437b77b438eaba25ae1ea2d366adf9b894d6ecfe, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, CI 47320025029 SUCCESS (PlatformIO esp32-cyd). Serial platformio-device-monitor-261204-123156.log, SHA256 1a3a1c276b3ce0c990fe0b3d55834c00dffb625eda69e506b4663749c8ce712c. One POWERON_RESET, eight complete runs 10+1+1+1+1+1+58+58=131/131 PASS, zero fail/skip/unsafe. Three standalone storage runs rather than two, two standalone crate runs, two full regressions. Fifteen real slot10 MISSION-PREVIEW PASS witnesses: five each known V12, generated V11, upgraded V12 with unknown dynamic history. All 5604 B, header/suffix exact, timeStatus=1 (complete); five negative CRC/padding cases pass, five storage cases clean, four real crate shots and twelve moves, four full checkpoint reloads. No user save IO, no optical/UI paint claim, no audio playback validation. Heap runner baseline110840 ->110640 ->110196, 129/131 exact handbacks, known first SD -200 and atomic -444 only, no subsequent drift. Sampled min61804 largest40948 stack1788. Runtime immutable and NULL legacy assets preserved. P2d2-SYNC accepted in exercised scope, no merge. P3 starts with ordinary real monster combat and exit projection; secrets, special deaths and save provenance remain separate.



---

<a id="record-62b853530778b42f"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P2D2_SYNC_PENDING_CYD.md:1`

# END-MISSION-STATS P2d2-SYNC — LOAD/SAVE UI integration gate
2026-12-04. P2d2 exact f50dab1 CYD 60/60 and CI 47232230077 SUCCESS, documented separately in b9d059fcaae3775a7b45ce6799cfff9055f27878. New main 54b9a05d6e71df8826cf6f5669539c637aa2fb37 includes LOAD-SAVE-UI PR509. Non-force two-parent sync 0066a947f03e6f6ad92dac355a65abfe10e18a15; both sides touched workflow and save.cpp, combined patches preserving all branch changes, retained V12 preview case, extended main elapsed suffix read from V10/V11 to V10..V12 (same offset kRecordBytesV9). New opt-in storage fixture uses actual previewSlotCore slot10 rather than direct core read and compares exact header, elapsedMs and complete/partial status against the fully CRC-validated record for known V12, generated V11, and unknown-history upgraded V12. Three [MISSION-PREVIEW] PASS witnesses per storage case; no user save access, no art paint in runner. No new suite: 58 registered. Actual graphics acceptance on normal gameplay remains separate, require updated SD assets from main for normal UI use. No new gameplay or format size change. CI and CYD integration pending. Suggested run isolation10, storage twice, crate twice, full regression twice (130 cases). Next P3 after integration PASS: audit monster kills and secrets numerator/denominator and provenance, then one bounded actual gameplay test (not synthetic counters). Do not merge main.



---

<a id="record-8887469b20ccb6ad"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3A_CYD_PASS.md:1`

# END-MISSION-STATS P3a — CYD PASS

Firmware b58cc33a4a9f5e2548c047c2389616c3a8599369; main 54b9a05d6e71df8826cf6f5669539c637aa2fb37; CI push 47328389525 completed success. Serial platformio-device-monitor-261204-150534.log: 565481 bytes, 4398 splitlines, SHA256 b53fb00e679ed46d0f3cb0ad08f9d7497a7ea4fb427502541b228424543d71d9. One POWERON, inverted profile, four completed runs (1+1+59+59=120), no fail/skip/unsafe.

All four actual SELECT pistol attacks targeted BSP sprite89, subtype1, tile263 from tile231 angle192, Entrance arena c3882516. Initial HP7/8/6/8, final HP0, ammo8->7, one shot each, scoped RNG7/7/7/6 bytes, 0/30->1/30 logical dead and production exit projection, exact scripts and immutable arena. Stable subsequent service after death settle; queue empty, owner/sound/RNG restored. No synthetic health or kill mutation. Two dedicated and two full regression witnesses.

Heap initially110328, 118/120 exact clean handbacks, first save isolation -200, cold -444, stable109684; sampled min61292 largest40948 stack1868. No unplanned reset. Audio not validated; separate sound branch not merged per user. No optical validation, special deaths, hidden enemy semantics, dead-monster checkpoint persistence or secrets claimed. P3b next. Documentation only after hardware PASS.



---

<a id="record-ce837cc9ef66cdeb"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3A_PENDING_CYD.md:1`

# END-MISSION-STATS P3a — real ordinary monster combat (pending CI/CYD)
P2d2-SYNC accepted in docs-only 70d10ecf6d664d905e88481237070d62279c3b9c. P3a is deliberately a runner-only witness, no production format or logic change. The existing production EspMapLevelExitStats_collect traverses topology through the composed getEntity projection; MonsterCombat masks ALIVE/LINKED for a dead logical monster; MonsterState holds all BSP enemy records (Entrance: 30, verified in previous log), checkpoint V8+ stores that owner, not the transient combat view kills. Legacy Player_fillMonsterStats counts monster entities and hidden/dead bits, while native EV_HIDE skips enemies; ordinary combat and script removal/visibility must not be conflated. Legacy Player_fillSecretStats counts flag8 and flag64; current native collect uses line OPEN, still needs audit for permanent discovery vs closing. P3a checks fresh zero, real SELECT pistol hits (bounded four), exact 30 denominator, logical death HP0, real exit collector 1, stable repeated read, unchanged secrets/script/runtime and diagnostic sound/RNG handback. No synthetic monster health/count changes. Deterministic scoped attack RNG only, real initialization consumes normal RNG before fixture. No claims on save/load of dead monsters, special deaths, hidden enemy semantics, all maps or secret discovery until dedicated later tests. Test runner 59 cases; target MISSION MONSTER x2 and FULL REGRESSION x2 =120. CI/physical pending. No merge.



---

<a id="record-f01ef3fd5fa47a10"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3B_CYD_PASS.md:1`

# END-MISSION-STATS P3b-R — CYD PASS
Exact tested 4cbb7cdcca0a033840694181f586626bc8a5dc2e, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, CI 47352152494 SUCCESS. First capture 261204-154350: functional save/load/resume PASS, cold cleanup -644 (109800->109156), shared 512 B guard FAIL reason4 unsafe1; no full run. Same binary retest platformio-device-monitor-261204-160552.log, 383427 B, 2899 splitlines, SHA256 818e8330b0fa75564e855008efc93acb4e00a575cd1a7cbd9702d1a3b24a6ded. One POWERON, four runs 10+1+1+59=71/71 PASS, zero fail/skip/unsafe; only one full regression, not planned two. Accept exercised scope after two standalone and one full repeat.
Three Entrance real sprite89 kills from tile231 angle192: HP9->1->0, 8->1->0, 7->0; ammo8->6/6/7; genuine retaliations first two (player HP24/22), two gib-hidden settles and one corpse2. 0/30 then 1/30, no count for nonlethal hits. Three real atomic slot10 V12 5604 B writes, dirty credits+7, public load and real resume, 30 logical records byte-exact, FNV dec04378/c0730c63/0fc9f39b exact on restoration; script/pose/player/BSP exact, fresh frame skipped, no user IO, owned files removed, RNG/sound restored. Exact ordinary gib appearance replay deferred by production (normalizes corpse), not claimed here.
Cold first SD isolation -200, first atomic write -444 (57644->57200 while tail live); repeat atomic 57200->57200; final plateau109156 B, 69/71 exact handbacks, sampled min60724 largest40948 stack1724. No threshold change, no recurring loss observed; no allocation-owner attribution beyond observed stages. No audio/optical validation. P3c next, no merge.



---

<a id="record-9a131683aeed259f"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3B_PENDING_CYD.md:1`

# END-MISSION-STATS P3b — real killed monster checkpoint (pending CI/CYD)

P3a hardware PASS docs-only 2ef01b4e52929f339b94079818e2871f6bdb68f5. Extend the same MISSION MONSTER case, count unchanged (59 full). After real lethal SELECT and stable 1/30, copy the exact 30 logical records (480 B runner-only), player, script and pose. Restore attack fixture RNG before save. Real atomic V12 5604 B save in absent CYDTEST slot10, real public checkpoint load after dirtying credits +7 (no monster mutation), remove owned paths only, verify player restored before coordinator reprime. Same lease polls real resume, verifies all 30 records byte-exact, target still dead, collector 1/30, secrets unchanged, player/pose/script/BSP exact, queue empty, no fresh frame, repeat after service, audio gate restored and heap plateau. No V12 format or production behavior changes; test-only helper and parser. No legacy V11 death reload, special death or secret claim yet. Test MISSION MONSTER twice and FULL REGRESSION twice =120. New mandatory SAVE/LOAD/RESUME markers. CI and CYD pending; no merge.



---

<a id="record-eb3d32899ae945aa"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3C1_CYD_PASS.md:1`

# END-MISSION-STATS P3c1 — CYD PASS
Exact firmware 23a669d8eea7c1ed796af3ec0b94281b3a363fb1, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, CI 47374185078 SUCCESS. Serial platformio-device-monitor-261204-172239.log, 694446 B, 5290 splitlines, SHA256 10ccca5375b9f7e270b860337d95a3ab5b0e7ca7f642ffaafc84a4a275ea71f6. One POWERON, seven completed runs (10+10+1+1+1+59+59) =141/141 PASS, no fail/skip/unsafe. Prior P3c failed before ARM; P3c1 corrects hash callable naming conflict and validates canonical FNV/shape before mutation.
Five Entrance sprite89 fixture transactions: canonical topology snapshot (58 records) FNV e6dc74f5 -> ea4510c5 (alive=1, hidden=1, linked=0) -> e6dc74f5 exact. Collector 0/30 throughout, all 30 logical records, player/script/BSP exact. Five actual pistol kills (three gib-hidden, two corpse), five actual V12 slot10 5604 B saves/loads, 1/30 stable, all 30 records exact, normalized corpse with alive/link flags clear, no user IO, owned files removed, RNG/sound restored. Fixture is not actual EV_HIDE; no exact gib appearance replay, special death or resurrection parity claim.
139/141 exact heap handbacks; -200 first SD isolation and -444 first atomic only, plateau109156 B; runner sampled min60724 B largest40948 B stack1612 B. No guard change, no recurring loss observed. No audio/optical validation. P4 secret semantics next; no merge.



---

<a id="record-0f2b41e28ed7acfb"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P3C_PENDING_CYD.md:1`

# END-MISSION-STATS P3c — liveness versus visibility (pending CI/CYD)

P3b-R accepted docs-only ae137c1b8d02fd06624ab8b8861128dc96824466. Legacy Player_fillMonsterStats tests sprite 0x1000000 or entity 0x20000, NOT ordinary sprite hide 0x10000. Game_loadMapEntities excludes/clears the former initial marker, creates unlinked entities for 0x10000, EV_HIDE skips enemies; Entity_died sets corpse flag or special/gib death flag. Legacy special spawn-denied flags, resurrection and SHOW blocker deaths remain separate semantic paths; no claim of full parity for them. P3b exercised real ordinary gib and corpse deaths; resumed ordinary gibs normalize to corpse, presentation gap distinct from count.
Extend existing MISSION MONSTER, no production changes. After real fresh Entrance init, use existing topology snapshot restore API with one controlled diagnostic record (sprite89 selected by existing fixture), set ordinary hidden and unlink while preserving ALIVE and all logical monster records. No coordinator/input/render service during mutation. Require actual composed projection exists/alive/hidden/unlinked and production exit 0/30, then restore exact 58-record topology snapshot and topology fingerprint, all 30 logical records, player/script/runtime, linked visible target and 0/30 before combat. Temporary 2x816 B heap freed; no permanent growth. Explicit fixture, not real EV_HIDE, no synthetic kill. Actual lethal SELECT then require composed EXISTS, dead/unlinked, ordinary corpse2 or gib-hidden; after actual V12 load require normalized corpse2 and same 1/30. Parser requires visibility marker and real death projection, rejects missing/forged witnesses. Production ELF isolation. 59 full cases. Retest SAVE ISOLATION first then MISSION MONSTER x2 and FULL REGRESSION x2 =130, one boot. CI/CYD pending. No merge.

## P3c1 — fixture hash correction (pending CI/CYD)
P3c firmware 2ce415977d1f2ad0f5ec625021b141db974258b0, CI 47364293243 SUCCESS, real Serial 261204-171341 SHA256 0a76743db6f4a17390ad07760e8352585617631be2f0b1fd8a09175cbbe1aa7c. SAVE ISOLATION 10/10; first MISSION MONSTER failed before ARM, only original topology RESTORE logged (e6dc74f5), heap exact 109600->109600, reason4 unsafe1; no reboot or panic. Likely cause: Arduino function-like word(...) macro expands calls to makeWord instead of invoking local lambda, dropping six LE16 bytes per record and nextLinkOrder from FNV. Rename hash helpers, verify original hash against canonical snapshot, call real shape validator before mutation and log transaction subchecks on failure. Host CI compiles extracted real hash helper with the Arduino macro and independent reference FNV. No guard relaxation or production code change; P3c still pending. Same test sequence 10+1+1+59+59=130 on one boot.



---

<a id="record-58e0b11d3013c43e"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4A_CYD_PASS.md:1`

# END-MISSION-STATS P4a — CYD PASS
Firmware a9b56ea44306f982dfa2497c4fc347f19685b2c3, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, CI 47423389134 SUCCESS. Serial platformio-device-monitor-261204-221710.log: 657621 B, 5012 splitlines, SHA256 b0788e4ef6d8dc449fe046d2f0750a708ee2fe953f2dd3ba37ff58d67d1f4d55. One POWERON, five completed runs 10+1+1+59+59=130/130 PASS; zero fail/skip/unsafe.
Four MISSION-SECRET PASS witnesses: actual Entrance arena c3882516, 480 lines, six flag8 lines, first39, ordinary0. Initial0, ordinaryOnly0, opened1, duplicate1, closed0, reopened1, all6, markAll1, suppressed1, exact rollback to initial open and locked bitsets/FNV, player/script/topology/BSP exact. Legacy current-open semantics proven at line-owner/collector boundary; not a live input/door animation or nonzero secret checkpoint test.
Four real monster kills (one corpse, three gib-hidden), four V12 5604 B loads resumed as corpse1/30, visibility rollback intact. 128/130 exact heap handbacks, first SD -200 and atomic -444 only, plateau109156 B, sampled minimum60724 B largest40948 B stack1724 B. No guard changes, no audio/optical validation. P4b canonical command and checkpoint next. No merge.



---

<a id="record-0562305c73359f3b"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4A_PENDING_CYD.md:1`

# END-MISSION-STATS P4a — legacy secret line semantics (pending CI/CYD)
P3c1 accepted docs-only a804b2a7f39d93c2c764cd60f47aaa33421ceb31. Legacy Player_fillSecretStats counts line.flags&8 and line.flags&64 at collection; Game_performDoorEvent toggles 64 and allows closing secret lines (ordinary opened door SELECT exception excludes flag8). Therefore current-open, not ever-opened, is the parity rule. Do not introduce a persistent discovered bitset or new SAVE version. Current EspMapLevelExitStats_collect already implements the formula.
Bounded runner-only fixture in the existing MISSION MONSTER case, real resident Entrance arena c3882516, 480 lines, canonical 60 B open + 60 B lock overlay initially openCount0. Independently scan immutable BSP flag8 for denominator (not hard-coded). Exercise real EspMapLineState_setOpen and actual exit collector: ordinary non-secret open stays0, first secret open1, repeated open1, close0, reopen1, all secret lines open total/total and markAllSecrets, SHOWSTATS0 suppresses completion/achievement recommendation without changing counts. Restore all original bits, exact line FNV/open/lock bytes, topology/player/script/BSP, initial count0 before visibility and combat. No render, input or bytecode execution during fixture; not a live door interaction. No production changes or additional persistent RAM, 120 B local copy only. Existing 59-case regression unchanged; parser requires ordered MISSION-SECRET witness and negatives, production ELF excludes marker. P4b actual canonical door command/interaction and checkpoint persistence remains next. Test SAVE ISOLATION first, MISSION MONSTER twice, FULL REGRESSION twice =130 on one boot. CI/CYD pending; no merge.



---

<a id="record-07ed3563680e97d9"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4B_CYD_PASS.md:1`

# END-MISSION-STATS P4b — CYD PASS
Exact firmware da7d66583108c68edd4199d33c0df8f8fe5fd5d7, main 54b9a05d6e71df8826cf6f5669539c637aa2fb37, CI 47431607855 SUCCESS. Serial platformio-device-monitor-261204-225033.log, 659042 B, 5018 splitlines, SHA256 cd7af6bd251cf2a37b59a15baaf2f65eae5b378e01d4d338c55572bcc8a793b8. One POWERON, five completed runs 10+1+1+59+59=130/130 PASS, zero fail/skip/unsafe.
Four actual canonical BSP command-base opens: Entrance arena c3882516, line471/event10/command36/opcode15 EV_OPENLINE, 0->1; collector 1/6, player/script/locks/immutable exact. Initial line FNV e5e74861, saved/restored f442b4e1; all 120 bytes open/locked bitsets exact on resume twice. Actual V12 atomic SAVE 5604 B, dirty credits+7 and deliberately closed line yields0/6, real public load and session resume restore 1/6 with 1/30 monster count and exact player/pose/script/records. Four real kills (one corpse, three hidden), all normalize corpse on reload. No user save IO, sound/RNG restored. 128/130 exact heap handbacks, cold -200/-444 only, initial109672 stable109028, sampled min60596 largest40948 stack1612; baseline -128 B versus P4a consistent with runner-only context. No claim of transient absolute heap minimum, full SELECT/XP interaction, audio or optical validation. No production changes or format changes. No merge.



---

<a id="record-ea921d9794fe42cd"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4B_PENDING_CYD.md:1`

# END-MISSION-STATS P4b — canonical secret command and V12 persistence (pending CI/CYD)
P4a docs-only accepted 8ed621d57f79f6da6aaf279674e100029fe4e94e. Entrance has six secret lines, real arena c3882516. Extend same mission_monster case after actual lethal combat: scan immutable canonical events for an unlocked flag8 target, preview supported opcode6/15/17 opening from closed, then apply actual EspMapLineState_applyDoorCommandBase (no fake descriptor). Require precisely one open bit and real collector1/6, player/script/topology and locks unchanged, record exact 120 B open/locked bitsets and FNV. Save with existing isolated V12 slot10 5604 B transaction, dirty credits+7 and deliberately close selected line in RAM, require0/6 before load. Real public checkpoint load restores selected OPEN; real resumed coordinator twice verifies exact line bitsets/FNV, count1/6, existing exact monster records/player/pose/script/BSP and cleanup. No additional checkpoint cycle, no production or save format changes, runner-only context +128 B approximately. Parser requires ordered command/dirty/load/resume witnesses and matching line identity/FNV. Fail closed if no suitable actual command; runtime selection not yet proven on CYD. This is canonical door-command BASE execution, NOT full SELECT event/animation/secret XP path; actual interaction remains a separate follow-up. Test isolation first, mission monster twice, full twice =130 on one boot. CI/CYD pending, no merge.



---

<a id="record-68bf9580759e8079"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4C_CYD_PASS.md:1`

# END-MISSION-STATS P4c — CYD PASS

Firmware `93edf035b5af87f824688a8f5d155395ae1f77fc`, CI 47496568113 SUCCESS. Serial 261205-100345: 134/134 PASS (10+1+1+1+1+60+60), zero fail/skip/unsafe. Five real SELECT event71 tile657 from656 angle0, two EV_OPENLINE commands lines68/67, 1/6 and +5 XP once, exact open/lock FNV d2410829, expected script suppression, pose/ammo/credits/keys preserved, living player, settled turn/animation and empty input, immutable BSP. Real monster retaliation permitted. 132/134 exact heap handbacks, cold -200/-444 only, stable108260, sampled min59828 largest40948 stack1420. No production/save-format changes, no optical/audio claim. P5 actual end-mission transition remains pending; no merge.

Exact main 54b9a05d6e71df8826cf6f5669539c637aa2fb37. Capture `platformio-device-monitor-261205-100345.log`, 703206 B, SHA256 `728c170ffb4a9016e4de6e862c3e3bf92d17ee04f5bf9cb652d88dffda17bb82`. One POWERON, seven completed runs; three standalone secret cases rather than two. Initial runner heap108904, after isolation108704, after first monster108260, stable thereafter. Relative to P4b stable heap -768 B, sampled stack -192 B; runner build only, not a production RAM measurement. The real SELECT opened two nonregular lines, exactly one secret; actual post-door rendering activates sprites220/264 and resolves monster turns. No synthetic line mutation in the SELECT witness. `repeat=exact` is a repeated collector observation, not a second SELECT. P4b command-base V12 secret persistence remains covered by mission_monster. No claim of animated regular door frames, all-map coverage, or optical/audio validation.



---

<a id="record-f87dd14e92dbd82d"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P4C_PENDING_CYD.md:1`

# END-MISSION-STATS P4c — real SELECT secret reward (pending CI/CYD)
P4b accepted in docs-only 3449d0351f83ee138ab2926b1ec971d52b36304c. Add separate MISSION SECRET suite (index14, one case, full60), preserving previously validated mission_monster route. Discover actual Entrance event using canonical SELECT filter flags0x500, current state/removal/key bits and preview: pure 1..8 unique unlocked opening commands, at least one flag8 secret and nonregular line (production reward classification). Choose adjacent empty event-free source tile and face event; only diagnostic spawn, no direct mutation. Recheck plan after actual session startup. Queue actual SELECT, service real coordinator until world/turn/door animation idle; assert all expected open/locked and script removal bytes, collector count from actual batch, +5 XP once, ammo/credits/keys/pose unchanged, player alive, no monster deaths, immutable BSP, exact repeat, clean lease. HP may legitimately change through monster retaliation; no audio service/optical assertion. Selection is fail-closed and not yet demonstrated on hardware; no synthetic fallback. Secret lines may be unanimated by production; animation settled does not assert four frames for secret-only batches. Production unchanged. Test isolation10, mission monster1 (warm atomic), mission secret twice, full60 twice =133. No merge.



---

<a id="record-542e9c7c3e2c0096"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_STATS_P5_PENDING_CYD.md:1`

# END-MISSION-STATS P5 — integrated source report and actual handoff (CYD PASS: fresh and V12 resume)

P4c hardware accepted: 134/134, docs-only 24e837bf50fded92ef343f5aeecd7240431d61b2. P5 uses normal production gameplay rather than adding a forced transition fixture. Actual CHANGEMAP latches a pending request in legacy Game.c; Game_changeMap calls Player_addLevelStats after the event. Native transition previously collected before the door suffix. Retain the initial nonmutating readiness check and recapture after the successful suffix, still inside its rollback boundary, before publishing the immutable source counters. No claim that an existing exit actually changes a secret until witnessed. Host ordering guard and existing completion/present-owner tests. No changes to SAVE format, artwork, audio, renderer or loading behavior.

Add once-per-exit SOURCE/PAINT/ACK/TARGET observations: source map and sequence, arena, player fingerprint, encoded completion/provenance, elapsed and XP baseline/total, credits; verify identical player/completion through physical report and accepted ACK. Target marker after successful session configure/completion shows destination fresh progress and no lingering end-mission display owner. Existing REPORT, ENDMISSION STATS, DRAW, LEVELSTATS PRESENT, LEVELCOMPLETION MARK, TRANSITIONLOAD RELEASE, ENGINESESSION READY remain authoritative. FNV is a diagnostic fingerprint, not byte-exact proof or physical-pixel verification. No extra permanent owner or explicit heap allocation; actual RAM/stack pending.

Hardware protocol: normal matching panel env (esp-cyd-inverted for alternate profile, esp32-cyd otherwise; not runner). Back up user saves. Fresh Entrance with known pickups, combat and a secret, SAVE in a spare slot, reload V12 and finish the real level. Photograph the report, reject a touch outside CONTINUER then accept once; capture source and target including gameplay READY and return to menu. Repeat from a preserved genuine V11 checkpoint if available, never downgrade or overwrite it: full level progress can still be known, dynamic pickup history is unknown so OBJETS CARTE when BSP known. Test another level or repeated route for no duplicated completion, and a SHOWSTATS=0 exit if practical. V12 upgraded from unknown V11 must not invent dynamic history. Check exact displayed values against Serial, source counters before map destruction, target baseline, completion OR bit (not a second accumulation), LCD owner release, no user-save interference beyond explicitly chosen slots. P4c runner evidence retained; repeat full runner only if necessary to resolve integration regression. No merge without user permission. Campaign-wide accumulated time/all-secrets/all-monsters masks and special death parity are not claimed by this per-level report.

## CYD witness 1 — fresh Entrance, 5 December 2026

Contextual firmware `8f350b95889fbdd188f7af88a5a8c548968c9dcb` (normal gameplay Serial has no binary SHA), CI 47504737744 SUCCESS. Serial 261205-111539: fresh Entrance -> Junction -> main menu, one POWERON, no crash. 72 committed pickup batches independently sum 68 BSP +6 dynamic =74, report exact; 25/30 monsters, 4/6 secrets, XP+169, credits22, 613505ms (10:13), 444 moves, full-level. V12 slot01 atomic SAVE 5604B before exit, BSP68 dynamicCode7, elapsed606070 moves436 baseline0 complete1; no LOAD in this capture. Event1 tile69 seq727, line459 regular door suffix, 4 frames, SHOWSTATS1. Physical DRAW PASS 29/29 assets 30/30 bands, 153600B, scratch5120 freed, 271413us. SOURCE/PAINT/ACK player FNV58c391d5 and completion8000 exact; outside tap rejected then one ACK, target9 completion8001, fresh full moves0 XP baseline=total169 credits22 displayed0, READY NULL, MENU-READY checkpoint unchanged. P5 fresh gameplay PASS; same-binary V12 resume with additional pickups next, genuine V11 if available; optical confirmation and music playback not proven. No merge.

Capture `platformio-device-monitor-261205-111539.log`, 1359148 bytes, 10498 splitlines, SHA256 `dc302fdf2e4728c76560324141db7e47590fbd96c779cbe294a65cd421252b67`. Source arena c3882516; slot01 SAVE pos544,480 angle64, playerFNV a7d19024, recordCRC5ceb4add, lineFNV c4e8bf57. 74 objects unchanged between SAVE and exit; post-save gameplay legitimately changes player fingerprint. Heap8 ALIVE sampled minimum45748 B; DRAW heap8 62212->57076->66576, largest30708 throughout, no local loss claim beyond scratch/file released (other lazy owner changes not attributed). Stack HWM1548 at nearby LCDREG6 sample, not absolute minimum. Missing ADPCM music assets on SD, SFX-only fallback, no audio/music parity claim. Actual exit line459 is not a secret, so no direct secret-changing suffix witness. No rebuild needed for this Markdown-only evidence. Next: preserve slot01, load it, collect additional objects, finish Entrance with report exactly equal to 74 + committed new pickups; do not overwrite the baseline. Verify elapsed >=606070, full provenance, XP/credits, source/paint/ack, completion reset from checkpoint and one new mark, target and menu. V11 only if genuine preserved save available. No all-map or campaign-wide parity claim.

## CYD witness 2 — V12 reload twice and additional pickups, 5 December 2026

Serial `platformio-device-monitor-261205-115820.log`, 337988 bytes, 2486 splitlines, SHA256 `5417a5b9c3845921043958bc1b8c8321778ecc3dac08d5677571882e0141adbd`; contextual same P5 binary 8f350b95889fbdd188f7af88a5a8c548968c9dcb, CI 47504737744 SUCCESS; prior docs CI 47509637012 SUCCESS. One POWERON, no panic/reset. Two exact V12 slot01 loads (main menu then in-game Junction), 5604B, player a7d19024, arena c3882516, consumed68, line c4e8bf57, monster67ebc586, topology68b47ff3, position8ee235dd, activationf04d10e6, drops7cb54451, full level and dynamic checkpoint provenance, completion restored 0000 each time. First real exit seq12: 620212ms/444 moves, 25/30, 4/6, 68+6=74, XP169 credits22. Second exit seq63: eight real committed BSP pickups increment 69..76, dynamic6 retained, 675121ms/482 moves, 27/30, 5/6, 76+6=82, XP186 credits32. Both SOURCE/PAINT/ACK FNVs stable (58c391d5 and b5e3dc80), completion8000 until ACK, each MARK once ->8001, TARGET9 fresh full moves0 baseline=total169/186, displayed0; both gameplay READY, final SYSEXIT MENU-READY resident empty saveWrite=no checkpoint unchanged. Both physical DRAW PASS 29/29 assets 30/30 bands, scratch5120 freed, 271454/271390us, largest53236/32756 before and after, theme1. ALIVE heap8 min51072. P5 production fresh+resume accepted; no new firmware required. Genuine V11 normal gameplay, other map exits and SHOWSTATS0 not witnessed in P5; V11/V12 unknown-upgrade preview and runner compatibility already witnessed P2d2-SYNC; SHOWSTATS0 collector fixture P4a. No forced downgrade, no claim of campaign-wide parity or optical pixel verification. Missing ADPCM music assets outside scope. Stale diagnostic strings `saveVersion=11` / `checkpoint=V11-native` do not identify serialized format (actual LOAD version12); cosmetic diagnostic debt only. In-game LOAD took 8522ms (not END MISSION); performance outside this US. No merge authorization; keep draft until final integration review.

Acceptance: bounded per-level statistics US complete on tested base, pending final PR integration/merge permission. No additional feature milestone needed. Preserve original slot01. Retain the original protocol above as historical test plan; unexercised optional cases are not claimed.



---

<a id="record-a7cf5a5c4a4b1a42"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_UI_P1_PENDING_CYD.md:1`

# END-MISSION-UI P1 — pending host CI and classic CYD
Base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`; asset head `170ce4709e677145666d321af06ae3f789b29674`.
The 29 existing BMPs are the only runtime graphics format. A generated static table is checked against manifest/SHA256SUMS by the host. SHA256 + BMP V4 geometry preflight is one file at a time, before INTER admission; previous track is closed via the existing audio owner. Preflight scratch 5120 B freed before audio ring admission. Physical compositor owns eight RGB565 scanlines and one BGRA source row (6400 B transient); BMPs close before each bounded music pump or TFT transaction. Descending source rows within each strip preserve contiguous bottom-up BMP reads. No extra physical framebuffer, resident asset cache, new task, ZIP or save version. Existing no-I/O classic logical framebuffer remains ready for a complete fallback repaint even after a later short read. A stable SD between preflight/draw is assumed; second pass checks header, range and short reads, not a second full SHA.
The report uses native source-map enemies/secrets and existing saved elapsed time/XP baseline; timestamp sampled before the new graphics/audio work. OBJETS "--" (unknown); CREDITS SOLDE is the real current balance, not level income. Legacy incomplete time/XP show REPRISE. No new saved statistics. Shared unchanged HUB crisp5x7 masks, native physical text scaling, no font SD reads. Physical hitbox [69,251)x[202,239), existing orientation-calibrated callback and fresh-release barrier; fallback retains legacy any-tap ACK. Completion commit remains after destination configuration.
Host test compiles production C compositor/decoder, compares 29 assets and empty preview pixel-exact RGB565, tests SHA/header/missing, mid-strip faults, text bounds, hitbox, and generates a synthetic fixture PNG (not actual gameplay statistics). Firmware/CI and CYD are not yet verified.
CYD grouped test: install all 29 BMP files under /doomrpg/img, use esp32-cyd. Entrance finish -> summary; observe picture/text and M_INTER onset vs first/full screen; tap outside, hold/release, then tap Continue, observe Junction load and music; repeat in inverse orientation; verify sound OFF, and rename one BMP then repeat fallback (restore file). Capture complete Serial including [ENDMISSION] PREFLIGHT/DRAW/STATS/TOUCH, [INTERMUSIC] PRESTART/PRESENT/ACK, [ENTRANCEMUSIC] FINAL underruns/recoveries, native completion/NULL/heap. No new flash requested until CI build is verified. P1 must measure readyToPresentMs and actual acoustic/visual sync; no claim that SD composition is already fast enough. If too slow, optimize measured bottleneck rather than add a second framebuffer.

## P1 real CYD result — 2026-12-01
Serial platformio-device-monitor-261201-133202.log, source Entrance -> Junction:
PREFLIGHT 29/29, 1195784 us; DRAW 29/29, 30/30, 154 opens,
589900 bytes, SD 4741265 us, LCD 39266 us, total 5057168 us.
49168 -> 42752 -> 49168 heap8, largest 36852 -> 30708 -> 36852.
User confirms visual beauty; visible slow scanout is a performance FAIL.
Full-level 41:27, enemies 30/30, secrets 6/6, XP +213, credits balance 46.
Seven out-of-hitbox presses rejected, one Continue accepted. M_INTER zero
underruns/recoveries, ACK closed file/ring/timer before BSP, completion bit
0x1 committed, Junction READY shapeData/mediaTexels NULL. Inverse rotation,
sound-off and missing-BMP fallback not tested by this capture.



---

<a id="record-72df2dfb760478c0"></a>

**Retained source:** `ESP32/MILESTONE_END_MISSION_UI_P2_PENDING_CYD.md:1`

# END-MISSION-UI P2 — build-time flash background, CYD + CI PASS
P1 real CYD functional PASS, performance FAIL (5.057 s; SD 4.741 s, LCD 39 ms).
P1 normal CI app usage 969033/1310720 B, 341687 B headroom.
P2 precomposes canonical 29 SHA-verified BMPs offline at every real PlatformIO
build into 76800 immutable uint16_t pixels in app flash (+153600 B before
code/link savings). No PAK partition change, no SD graphic I/O, no runtime
preflight, no physical RAM framebuffer. 5120 B transient eight-line strip.
The original P1 C BMP compositor remains the independent host reference;
P2 shares its precise font, positions and text painting. On device only
the flash renderer is called. No SD asset deployment required. Missing
or invalid source BMP now refuses the firmware build, not a running game;
a runtime allocation/present/report failure still paints the classic modal.
No dynamic asset replacement from SD: edit source BMPs/manifests and rebuild.
Retain existing INTER prestart, bounded music pump between finished TFT
strips, touch/ACK, stat snapshot, save/transition. Remove P1 runtime SHA and
early prior-track teardown; normal INTER prestart owns track replacement.
Host tests compare generated image, P1/P2 full pixels, dynamic report,
zero SD opens and invalid length/LCD faults, all original tests retained.
Goal: full visible frame <150 ms after audio ready (target, not measured).
Test same Entrance checkpoint, check image identical, near-instant paint,
M_INTER, outside/Continue, Junction. Serial [ENDMISSION] DRAW source=app-flash
opens=0 bytes=0 sdUs=0 flashBytes=153600 scratch=5120, firstBandUs and totalUs,
[INTERMUSIC] PRESENT readyToPresentMs and FINAL underruns.
No hardware validation until new Serial capture.

## CYD FINAL — 2026-12-01
Contextual firmware 62f898b378ae2d0b2145aa1425c07adafa98c112; main fbd3fdd6ff22617cee10e927ca1fe585319ca0df.
Serial platformio-device-monitor-261201-135051.log (1382 lines).
Two complete slot06 Entrance -> Junction cycles in a single boot. First
INVERSE (rotation 3), then return menu, change NORMAL (rotation 1), reload.

| Witness | INVERSE | NORMAL |
|---|---:|---:|
| DRAW total us | 73386 | 73372 |
| LCD us | 38540 | 38543 |
| first band us | 2588 | 2585 |
| Heap8 before/during/after | 49276/44140/49276 | 49088/43952/49088 |
| Largest before/during/after | 36852/31732/36852 | 36852/31732/36852 |
| INTER prestart ms | 1112 | 1112 |
| INTER ready-to-present ms | 138 | 138 |
| INTER frames consumed | 49505 | 193535 |
| INTER underruns/recoveries | 0/0 | 0/0 |
| Heap8 before audio/after ACK | 70128/70128 | 69928/69928 |

Both DRAW PASS mask 1fffffff, 29/29 source layers, 30/30 bands, zero SD
opens/bytes/us, 153600 flash bytes, 5120 scratch, 30 audio pumps/1 block,
file NONE scratch FREE. Actual allocator charge 5136 B; all restored,
largest restored exactly; 188 B variation across sessions already exists
before draw, not attributed to compositor. P1 DRAW 5057168us -> mean
73379us (68.92x, 98.55% less). Goal <150ms met including ready-to-present
138ms; audio clock preflight ~1.1s remains independent. User confirms
visual quality and fast appearance. Three misses in INVERSE, two valid
Continue across cycles. Full history stats: 41:42 and 41:27, enemies
30/30, secrets 6/6, moves704, XP+213, credit balance46, item count unavailable.
Two ACK before BSP with file/ring/timer released, two completion marks
bit1, map9 READY and M_DEAD, unchanged shapeData/mediaTexels NULL.
No panic/reset observed beyond initial boot. No assertion that all
possible long-run leaks are excluded.

CI push 46648045160 and PR 46648052421 SUCCESS on tested head.
P2 generated background SHA256 db3de98c5fa91f80165ddffade0de94e51feedefdafb80601e66b379db9091c7.
Normal esp32-cyd app 1117369/1310720 B, 193351 B left, +148336 B vs
P1 969033; static RAM 96252 vs 96260 B. Alternate inverted app1117385,
bringup1141977, trace1138405, all fit. MAPFLASH partition unchanged.
Remaining caveats: sound OFF, missing music, forced low heap/present
failure and heavier maps not tested on CYD; host invalid-size/present
and pixel/text parity tested. For future maps the existing 32768 free
heap/16384 largest post-allocation guard returns classic fallback.
Do not grow app artwork blindly: monitor remaining app partition
alongside experimental renderer and other work. No compression or
further runtime tuning justified by current measurements.
Firmware frozen; docs-only final commit, no reflash required.



---

<a id="record-f03b77cc0c2cc80b"></a>

**Retained source:** `ESP32/MILESTONE_LOAD_SAVE_UI_P1_PENDING_CYD.md:1`

# LOAD-SAVE-UI P1 — pending CYD
Base main 7f830b2fcc274e96eb8ae52878aa4c63ca30632a; artwork parent fe10bdea141b6ea617cf99c976b4ab427d56d42b.

Scope: MENU_MAIN -> LOAD only, no HUB/death selector or checkpoint format changes. Four rows per page, 10 slots, 3 pages; 11/12 cannot be selected. Physical hitboxes follow the layout. Row tap selects only; LOAD performs existing full validation and existing dispatch; BACK recovers MENU_MAIN. A preview is the bounded V1..V11 header, not proof of full CRC validity. Map, level, HP/max, armor/max and credits are from that header. No fake screenshot or invented time/name. Header-invalid files are indicated separately. Duration and authentic thumbnails deferred.

SD: deploy sdroot/doomrpg/img/load_save/base_320.rgb565 and overlays.rgb565. Both little-endian; base bands and overlay rows checked against generated CRC32. 8-row strip + overlay scratch = 8080 bytes, freed on each draw; two handles closed; no 320x240 allocation or new resident cache. Menu audio service after each TFT band. Existing display-owner invalidation and swap convention. Failed open/read/CRC/heap latches classic for this modal, including touch geometry; next entry retries. Test-runner build retains classic until a dedicated asset fixture is registered.

Regenerate/check: python3 ESP32/scripts/generate_load_save_overlays.py [--check].
CYD: two taps MAIN LOAD; verify 3 pages and slots 1..10, disabled edges, blank slots 11/12, row selection does not restore, explicit Charger valid/empty/corrupt, Retour, re-entry and normal gameplay; test absent/truncated asset with fallback and restore original files. Use copies for fault tests, not valuable saves. Serial [LOADUI] DRAW PASS 30/30, scratch=FREE/file=NONE, heap and audio counters, [SAVESLOTS] MAIN-CONFIRM only on explicit LOAD, [MAINLOAD] READY and normal invariants. No hardware or firmware-build result claimed.



---

<a id="record-6c9df9b965b75cf2"></a>

**Retained source:** `ESP32/MILESTONE_LOAD_SAVE_UI_P2_PENDING_CYD.md:1`

# LOAD-SAVE-UI P2 — pending CYD

P1 logs 234219/235131: real 30/30 draw, page and slot10 checkpoint restore; user requests same GUI in SYS SAVE/LOAD, no action button, two taps, neutral initial state and pulse. P2 reuses existing base and overlay binaries without SD change, expands nav on strip, replaces unused preview with truthful slot metadata; authentic screenshots and duration deferred. Existing SYS select owns all commits; first tap arms, second confirms. Partial pulse uses only intersecting strips, 500ms cadence; no world render or save mutation. Classic fallback remains. CI/hardware pending.

P2a: 5760-byte scratch (5120 band + 640 scanline), CRC checked per original row, pulse writes only 185x35 = 12950 bytes to LCD; 500ms clock uses the same absolute tick as millis. Existing SD files unchanged. Pulse is not a full-screen presentation. SAVE overwrite prompt explicitly shown for occupied slots.



---

<a id="record-9a22a8b6a1270fc5"></a>

**Retained source:** `ESP32/MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md:1`

# LOAD-SAVE-UI P3a — CYD PASS in exercised scope

PR [#509](https://github.com/Kharn27/DoomRPG-RE/pull/509), [P3a evidence](MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md). Contextual tested head `bf3421556b4d7ecd531d284dbf3cf7fbb48fd6c6` (Serial has no firmware SHA), main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. User accepts graphics and authorizes merge. One inverted-profile boot, 22/22 full draws (13 MAIN LOAD, 5 SYS SAVE, 4 SYS LOAD), 8/8 pulses, all four pages, no graphics fallback. Slot10 Entrance V11 5604 B atomic SAVE, elapsed29050ms complete=1; two exact HUD/player restores, selector BACK to MAIN and SYS, clean exit without additional write. Scratch5760 B, sampled min heap8 41572 B. Missing music files, SFX-only 968426 frames zero underruns/recoveries. No actual LOAD in final capture (P2 slot10 restore evidence retained). V10/V11 duration replaces duplicate map name in right panel; no image changes after P3. P3a CI 47243536764 failed frozen HELP history include relocation, exact inverse fix `256d7aea7319677dbba3e995571e90a88f79077f` test-only; final CI pending. No claim of musical streaming or exhaustive save compatibility validation.


## Evidence

- Serial: `platformio-device-monitor-261204-024051.log`, 1183 lines, one boot, PSRAM 0, logical framebuffer 38400 B, alternate-panel inversion off.
- MAIN LOAD: lines 194–241, all ten slots displayed, slots 1–9 armed independently without restoring; four pages and MAINRECOVER back at line 260.
- SYS SAVE: lines 1007–1042, four pages and double tap slot10. LEVELPROGRESS elapsedMs=29050 moves=16 complete=1 suffixBytes=16. Atomic temp+backup+rename V11, 5604 B, recordCRC=21f177fd, playerFNV=414270ae. HUD exact and no turn.
- SYS LOAD: lines 1065–1101, four pages, BACK to SYS then HUB close with exact HUD/player. No confirmed restore in this capture; see P2 evidence in MILESTONE_LOAD_SAVE_UI_P3_PENDING_CYD.md.
- 22 full draws 325002..369634us; 8 pulses 85298..86802us (6 or 7 bands, 44 overlay row reads). All file=NONE scratch=FREE; scratch5760, minimum draw heap8=41572, minimum draw largest8=28660. Main selector restores exact heap; first SYS draw may release shared font/cache ownership (positive net heap), no persistent scratch.
- Missing title/intro/gameplay music files: SFX-only ring FINAL 968426 frames, zero underruns/recoveries, 8 accepted SFX, no rejects or audible drops; not music playback proof.
- Final SYSEXIT MENU-READY resident=empty saveWrite=no checkpoint=unchanged.
- Visual acceptance is the user's report, not optical readback. Duration text not printed by renderer in Serial; the saved suffix is confirmed, exact visual content is user acceptance.

## Final implementation

Three rows / four pages, shared physical renderer, double tap, no dedicated action button. V10/V11 progress suffix read from same candidate at offset kRecordBytesV9, 16 bytes, structural check only; complete duration HH:MM:SS, partial +, unavailable --:--:--. Real restore still validates whole record. P3 assets unchanged: /doomrpg/img/load_save/base_p3.rgb565 and overlays_p3.rgb565. No new framebuffer, no save ABI changes.

P3a CI failure was an exact-source historical fixture mismatch from moving the save UI header before use. The test-only inverse restores the previously green P3 source byte-for-byte; frozen blob expectations unchanged. Final CI must pass before merge. No firmware or asset changes after tested head.



---

<a id="record-212f39773a231d3c"></a>

**Retained source:** `ESP32/MILESTONE_LOAD_SAVE_UI_P3_PENDING_CYD.md:1`

# LOAD-SAVE-UI P3 — pending CYD

P2 contextual tested head `73aca5fd99cb1573618e616de33f612c04c70967` (Serial has no binary SHA), main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`, CI 47224756197 SUCCESS. Log platformio-device-monitor-261204-005955.log: 15/15 full draws (11 LOAD, 4 SAVE), 36/36 pulses (32 LOAD, 4 SAVE), 330146..417942us full, 84534..99500us pulse, 5760-byte scratch, minimum during draw heap8 40900. Slot10 Entrance V11 5604 bytes LOAD then SAVE atomic temp+backup+rename; HUD exact, no turn, title/gameplay audio sampled zero underruns/recoveries. SYS LOAD and Back not exercised. User rejects stretched bevels and requests three rows, stats upper, confirmation/page lower. P3: 3+3+3+1, 185x44 rows pitch46, precomposed native 14px button caps + unchanged glyph, 80/136/80 widths, true metadata in upper panel, no repeated map in confirmation panel. No fictional timestamp or miniature. Same renderer all three routes; classic fallback unchanged. New base_p3.rgb565 and overlays_p3.rgb565 must both be copied to SD; P1/P2 art remains generator input. Scratch unchanged; pulse 16280 LCD bytes. Hardware/CI pending; no merge.



---

<a id="record-7db40b0b6089cbb7"></a>

**Retained source:** `ESP32/MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md:1`

# ARCH-RC2 — première interposition active remplacée par deux hooks natifs explicites

**16 novembre 2026 — PR [#359](https://github.com/Kharn27/DoomRPG-RE/pull/359)**. Base initiale contrôlée sur GitHub : `main=721e3fe8759f443c30bd7ebcceb1220340e79871` (fusion #357). Branche `agent/esp32-arch-rc2-resident-stats-hook`. Issue [#340](https://github.com/Kharn27/DoomRPG-RE/issues/340), audit [ARCH-RC0](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md), garde [ARCH-RC1](MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md).

## Frontière remplacée, comportement préservé

ARCH-RC1 prouvait la liaison ELF et un témoin d'appel direct de `__wrap_EspAssetPack_residentResetStats`. L'interposition dans `ESP32/src/esp_asset_pack_perf_probe.cpp` encapsulait la vraie API PAK, avec cet ordre strict :

1. En TRACE uniquement, `reportIoSample("resident-reset")` ; aucune émission si aucun appel de lecture logique échantillonné.
2. `EspAssetPack_residentResetStats()` : zéro de `residentStats`, `mapFlashRuntimeReadMicros` et, lorsque `DOOMRPG_RA2B_CAPTURE`, `ra2bSdRangeMicros`.
3. En TRACE uniquement, `invalidatePhysicalBaseline()`.

Cette PR ajoute le petit header permanent `ESP32/include/esp_asset_pack_io_probe.h` et deux hooks **C explicites** `EspAssetPackIoProbe_beforeResidentStatsReset` et `EspAssetPackIoProbe_afterResidentStatsReset`, appelés par le vrai propriétaire `esp_asset_pack.cpp` autour de l'opération inchangée. L'implémentation d'observation reste dans `esp_asset_pack_perf_probe.cpp`. Un seul `-Wl,--wrap=EspAssetPack_residentResetStats` disparaît de `platformio.ini` ; les deux noms de linkage `__wrap_`/`__real_` correspondants disparaissent aussi. Aucune nouvelle allocation, cache, copie PAK, lecture ZIP, mutation gameplay, texture atlas ni changement LCD/audio.

## Preuves hôte, ELF et CI

- `ESP32/test/native_resident_stats_reset_boundary_host.py` compile des corps C++ **extraits des sources réelles** : 4 cas positifs INFO/TRACE × RA2b 0/1, ordre avant/zéro/après vérifié, 6 négatifs d'omission/réordonnancement. Ces fixtures sont ciblées : elles ne simulent pas tout le PAK ni un appareil physique.
- `native_wrap_linkage_inventory_host.py` interdit désormais la restauration du flag `--wrap=EspAssetPack_residentResetStats` dans tout profil et échoue si un symbole `__wrap_` retraité est à nouveau lié. Les deux anciennes sondes bringup retirées en RC1 restent interdites.
- Dans les **quatre vrais ELF compilés**, inventaire déclaré / owner lié / témoin direct : `esp32-cyd 44/44/44`, `esp-cyd-inverted 44/44/44`, `esp32-cyd-bringup 47/47/47`, `esp32-cyd-trace 44/44/44`. Les 3 wrappers de logs du toolchain sont reconnus séparément. L'ELF normal/inverted garde un inventaire identique ; un appel direct statique ne prouve pas une invocation runtime.
- **Code testé** : `4856581dae98037c5cbf61f9ad30603783196c32`. Double CI code `SUCCESS`, tous les tests et quatre builds : [PR #43951075947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43951075947) et [push #43950975480](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43950975480). Recontrôler la double CI de la tête documentaire avant merge.

## Retour du vrai CYD — PASS de la frontière RC2

Utilisateur : « Ca marche pas mal :)))) » ; fichier Serial `platformio-device-monitor-261116-223920.log`, **SHA-256 `2d2bfe5d1e1e8b959acaa3a016bbdcde3dfed2124f07f9230c4f530e6666f0ad`**, 1 403 lignes. Test sur classic CYD ESP32-D0WD-V3, 4 MB flash, **PSRAM=0**, profil déclaré dans le log :

`[VIDEO] CYD display profile alternate-panel inversion=off gamma=ILI9341-driver-E0E1-trial BGR=unchanged resampling=nearest framebuffer=untouched`

C'est **le profil `esp-cyd-inverted`**, dont la polarité physique LCD INV est *off*, à ne pas confondre avec un profil normal : `platform_video.cpp` associe cette chaîne uniquement au define `DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION=1`. Le log ne grave pas explicitement le SHA de firmware ; le lien au commit testé repose sur la branche annoncée pour le flash et sur la double CI du code, sans prétendre à une attestation cryptographique de l'image flashée.

- SD montée et PAK indexé avec **241 entrées**, BSP `/intro.bsp` CRC32 `623f34e4`, arena de `14 095 B`, FNV `c3882516`. Deux sessions Entrance : nouvelle partie puis LOAD V11 depuis `/DoomRPG-ESP32-slot04.sav` (`5604 B`), restauration de joueur, monstres, topology, positions, script et overlays ; deux `[ENGINESESSION] READY`.
- Deux `[MAPFLASH] REUSE HIT` pour la même carte vérifiée, `rebuild=no` ; deux `ARM ... resident=1`, cache résident `owner=23592 B` / `payload=19456 B` ; les deux chargements atteignent `[TRANSITIONLOAD] RELEASE ... progress=100`.
- Actions visibles : marche/rotation, caisse transformée, collectibles, porte animée, dialogues opcode 26 et 8 avec continuation opcode 19, HUB/SYSTEM, exit-to-menu confirmé deux fois, LOAD avec sprite/monster state. Les sorties sont `[RESIDENTRESET] ... released=18008 ... after=0/0/0/0/0/0/0 empty=1` **deux fois**, et `[SYSEXIT] MENU-READY ... resident=empty` deux fois.
- `shapeData=0x0` et `mediaTexels=0x0` au démarrage du jeu, chargement natif, `ENGINESESSION READY` fresh et resume, et retour au menu. Aucun panic/Guru Meditation/WDT/assertion signalé dans les 1403 lignes.
- Heap8 min **57 180 B** dans les lignes `[ALIVE]`, `largest8=45 044 B` pendant gameplay, `heap8After=127080` sur **les deux** fins d'audio. Pas de fuite évidente sur les deux cycles observés. Ce n'est pas un benchmark de gain RAM/flash.
- Musique IMA-ADPCM : `FINAL` fresh `frames=846121`, resume `frames=536835`, **0 underrun, 0 recovery, 0 gap>90 µs** sur les deux, `timer=OFF dacPad=OFF file=CLOSED`. Douze `[SFXP1] MIX` observés (`5046` ×1, `5060` ×11) ; deferred pickup `5060` repris après fermeture du dialogue.
- Les captures `[NATIVEFRAME] BOUNDARY-INLINE` montrent des successeurs logiques de l'atlas compact : ce test **ne prouve pas** la parité desktop full-frame et ne débloque **pas** le chantier sampler R-B.
- **Limites** : les deux sessions concernent **Entrance** et une carte déjà présente en flash (`REUSE HIT`). Aucun `MAPFLASH STAGE` d'une autre carte, aucun A/B pixel desktop full-frame, aucun matériel normal `esp32-cyd` pour *ce commit précis*, aucun échantillon TRACE de `reportIoSample` (le binaire inverted est INFO), aucune preuve d'exécution runtime exhaustive. Le passage C++ hôte teste explicitement les effets TRACE. Une anomalie éventuelle propre à l'audio ou aux projectiles relève d'un autre milestone, sans changement ici.

**Verdict : PASS matériel limité mais suffisant pour ARCH-RC2**, parité fonctionnelle observée sur l'ESP-CYD inverted, en complément de la double CI sur quatre profils. Commit(s) post-PASS **docs-only**. Ne pas fusionner dans main sans autorisation explicite ; vérifier CI finale et possibilité de merge avec le main courant, qui a avancé sur la branche audio.




---

<a id="record-a54a98986479e035"></a>

**Retained source:** `ESP32/MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md:1`

# ARCH-RC14 — Retrait SAVE/System HUB/Input/Session — PASS CYD borné

**PR :** [#386](https://github.com/Kharn27/DoomRPG-RE/pull/386) — 19 novembre 2026.  
**Base originale :** main post-RC13 `5d0e3fd8d2479e7310521f7573e6b8ebe62eb807`.  
**Base GitHub effectivement intégrée avant test :** main `fe85909babd686bb2041cc74dadf69c514edb519` (inclut GAME-PICKUP #384).  
**HEAD code de la PR au moment de la capture :** `1af71efebfebacefafbba89ff5f14b14a0debc05`. Le Serial ne contient **ni SHA Git embarqué ni env PlatformIO** ; le lien matériel/HEAD est établi uniquement par le contexte du test utilisateur, et non cryptographiquement.

## Périmètre et propriété native

Retrait groupé de 4 interpositions GNU ld, sans modifier la logique de monde/PAK/rendu/audio :

| Ancien `--wrap` | Nouvelle API publique de composition / leaf brute |
| --- | --- |
| `EspNativeGameplayHub_handleAction` | `EspNativeGameplayHub_handleAction` dans `esp_native_gameplay_save.cpp` → `EspNativeGameplayHub_handleActionBase` dans `hub.c`. Les deux fermetures HUB internes appellent explicitement **Base**, évitant une réentrance SAVE. |
| `EspNativeGameplayHubTouchUi_classify` | `EspNativeGameplayHubTouchUi_classify` dans `save_touch.c` → `classifyBase` dans `hub_touch_ui.c`, préservant les zones System, slots, onglets et Back. |
| `EspNativeGameplayInput_consume` | `EspNativeGameplayInput_consume` dans `save_touch.c` → `consumeBase` dans `input.c`, consommant l'intention une fois puis appliquant la sémantique SYS/slot, fail-closed. |
| `EspNativeGameplaySession_configure` | `EspNativeGameplaySession_configure` dans `save_reprime.c` → `configureBase` dans `session.c`, avec la préparation HUD de reprise préservée avant la configuration brute. |

Inventaire ELF revendiqué et contrôlé en CI : **23 → 19** wrappers normaux/inverted/trace ; bringup **26 → 22**. `EspNativeGameplayFrame_renderTurn`, `EspMapRuntime_getLine`, `EspMapLineState_view` sont conservés.

## Validation logicielle

Deux workflows GitHub **SUCCESS** sur le HEAD code intégré :
- [push #44412808159](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412808159)
- [pull_request #44412820257](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412820257)

Scan 178+ unités de compilation réelles ; tests hôte SYS/slots compilant le vrai `esp_native_gameplay_save_touch.c` (géométrie, neuf routes, fail-closed), **11 mutants sémantiques adversariaux rejetés** ; suites antérieures et oracles SHA historiques conservés. La validation de firmware sur poste local n'est pas revendiquée : les ELF et oracles passent dans GitHub Actions.

## Validation matérielle reçue

**Log :** `platformio-device-monitor-261119-000640.log` — **2618 lignes / 346835 octets / SHA256 `906a0a354d054e746632082082e874edc4dc2ba59617f404194c28d315350332`**. Classic CYD ESP32-D0WD-V3 à 240 MHz, 4 Mio flash, **0 PSRAM**, écran logique 160×120 RGB565 (38400 B), physique 320×240. Le test n'imprime ni SHA de firmware ni environnement PlatformIO.

Parcours réel :
1. Nouvelle partie Entrance `/intro.bsp`, intro, déplacements, caisses/pickups, scripts/dialogues, portes ; ouverture HUB System directe, appui tactile sur EXIT, **ARM puis CONFIRM**, sortie propre vers MENU.
2. Depuis MENU, **LOAD V11 via la carte Load Game**, panneau des dix slots, `MAIN-ARM slot=4`, `MAIN-CONFIRM slot=4` ; lecture du checkpoint `/DoomRPG-ESP32-slot04.sav` de **5604 B**, état restauré (monstres 30, topologie/positions/activation, ressources et overlays), `[NATIVESAVE] REPRIME-HUD refresh=pending clear=ready`, `ENGINESESSION RESUME checkpoint=restored` puis session visible.
3. Combat post-reprise (notamment monstre sprite322 de HP 11→7→3→0, décès et loot), portes, dialogues, déplacements, ramassages ; nouveau HUB System direct, EXIT ARM/CONFIRM, retour menu propre.

**Compteurs vérifiés :** 65 `VIEWANIM END` / 86 `VIEWANIM FRAME`, 8 `DOORANIM COMPLETE`, 3 HOLD et 3 RELEASE, 8 dialogues ouverts et 8 fermés, 7 `DIALOGCHAIN RESUME`, 20 `PLAYERRES COMMIT` ; **2 × `ENGINESESSION READY`**, **2 × `RAMBUDGET ... HEADROOM_OK`**, **2 × `RESIDENTRESET ... released=18008 ... empty=1`**, **2 × `SYSEXIT MENU-READY ... resident=empty`**. Invariants `shapeData=0x0`, `mediaTexels=0x0`, aucun panic/Guru/WDT/FAILED, pas de fallback de prévisualisation ou faute de géométrie détectée.

**Audio dans cette capture :** 44 `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16`, **tous en seconde session après LOAD** ; 28 `SFXGEN START` et 28 `SFXGEN END`, 0 `SFXGEN DROP`. Tous les `ENTRANCEMUSIC FINAL` reportent `underruns=0`, `recoveries=0`, `gapsOver90us=0` ; les STREAM intermédiaires ont `underflows=0`. Le débordement de file audio est **préexistant / hors périmètre**, suivi par [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377) ; ceci n'établit pas de perte sonore audible. Les sujets audio [#382](https://github.com/Kharn27/DoomRPG-RE/issues/382) et barils [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) restent séparés.

## Frontière du PASS et décision

**PASS matériel borné pour le retrait des quatre wrappers et la non-régression du parcours exercé.** Les routes directes System EXIT, main-menu LOAD V11, HUD reprime, input/slot et retour MENU sont prouvées. **Non exercés dans ce log :** nouvelle écriture System SAVE, LOAD depuis le panneau System du HUB, changement de carte, retour par bouton Back du HUB, échec d'écriture/injection d'erreurs, et comparaisons pixels golden ou affichage sur le panneau inverted. Ne pas les présenter comme validés matériellement. Le code d'écriture SAVE lui-même n'est pas modifié par RC14 ; le refactoring étant restreint et la CI intégrée doublement verte, cette limite n'est pas considérée comme bloquante pour cette PR, sous réserve de l'accord explicite de l'utilisateur.

**Post-test :** présent document et index `PORTING_STATUS.md` / `DOCUMENTATION.md` uniquement, aucun changement firmware après la capture. Revérifier double CI sur le HEAD documentaire avant fusion.



---

<a id="record-2404bb221b8c1637"></a>

**Retained source:** `ESP32/MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md:1`

# SCRIPT + END-MISSION-STATS — delivery sync

Pending combined CI and CYD validation, 6 December 2026.

- Main baseline: `b5ba77ff99155f4533a83b0d6ae4273f594960cb`
- Stats parent (#499): `114f39c9755f2aab5c9009c9d7c2d98c40b9edfc` (V12, independent CI green).
- Script parent (#496): `9edd4da48b658162786c92a3b754f40041232cc8` (clean validated script scope, separate audio experiment archive).
- All non-overlapping production source blobs retained exactly from their parent. Shared runner lifecycle and registry, host report/TNR and CI wiring combined; no new gameplay feature or intentional save layout change.
- Original PAK fixture fetched by CI from pinned historical commit with SHA256 verification; not present in delivery tree.
- Combined runner: 81 FULL; isolated SCRIPTS DIALOG 4 + FULL twice = 166 expected PASS. Real hardware pending.
- Normal firmware: back up existing saves, load V12 slot01, finish Entrance if necessary, speak to Junction scientist (tile 558 / event 1), verify dialog continuation, health cap and event state, repeat dialog and visit STORE. Check mission stats and normal exit without saving over slot01. No forced replay of unrelated levels.
- Existing normal stats log `platformio-device-monitor-261205-235155.log` establishes the previous missing opcode 21 regression, not combined PASS.
- Do not merge until combined CI and physical acceptance. No P6 or additional scope. Preserve archive and close #484 only after main contains the correction.

Latest main PERF-UI (#512) integrated: eight LOAD UI cases and ROM-backed presentation; save UI-only hunks applied exactly with original-main reconstruction verified. Combined runner 81 FULL, isolated 4 + 2 x 81 = 166. No downgrade of V12 serialization.

## Final combined physical acceptance — 6 December 2026

Tested runner exact SHA `95154edb0dcaca3039dfba4d88202bfea6c09e09`, inverted profile, one cold boot. Normal capture contextual same candidate; normal Serial has no embedded build SHA. Main verified unchanged at `b5ba77ff99155f4533a83b0d6ae4273f594960cb`; no further main sync required. CI push [47583693419](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47583693419) and PR [47583699753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47583699753) both SUCCESS, including host, original PAK corpus, both normal and runner builds and production ELF isolation.

### Runner

Capture `platformio-device-monitor-261206-011643.log`: 982464 bytes, 7583 splitlines, SHA256 4d30f8bcbc457e5360698e95de1ef27a60bfb25aeaec0b131732672e8b98353b. Registered 22 suites, 81 FULL cases. Run1 scripts_dialog 4/4; run2 FULL 81/81; run3 FULL 81/81. Exact repeated case set, 166 PASS, no FAIL/SKIP/UNSAFE; one power-on, no panic. All 12 SCRIPT-MODAL PASS (42 subcases), 9 WAIT minima, 64 LOADUI-RGB, 32 REGION, 16 LEASE. Two complete mission sweeps include real V12/V11 fixture reload, dynamic pickup, crate, monster/secret and storage witnesses. Minimum aggregate heap8 47528 B, largest36852 B, stack HWM1728 B. Of 166 CLEAN witnesses 164 exact; first save_isolation -200 B and first load_ui_rgb -444 B, all second FULL handbacks exact at settled 105448 B. No shapeData/mediaTexels non-null witness. All saves in diagnostic namespace; user saves untouched. Independent direct Serial enumeration used for this review; repository Python report not executed locally.

### Normal production smoke

Capture `platformio-device-monitor-261206-013324.log`: 156370 bytes, 1141 splitlines, SHA256 c9bc5dfced998b37a76bed93a3c7bf7280de819706a83919e47ed6af4831dfb7. One power-on, no panic. ROM-backed load UI two PASS, assetSdOpens/Reads=0, metadata hit29us. Slot01 V12 5604 B exact restore (player a7d19024, arena c3882516, consumed68, topology68b47ff3, monster67ebc586, position8ee235dd, activationf04d10e6, drops7cb54451). New loading art release Entrance1742ms/Junction1584ms. Real exit seq11, 445 moves, 670760ms, 74 objects=68 BSP+6 dynamic, 25/30 monsters, 4/6 secrets, XP169 credits22. Physical draw PASS assets29/29 bands30/30 scratch5120 freed, 271786us. SOURCE/PAINT/ACK FNV2cf2818e stable completion8000; one accepted ACK, MARK8001, target fresh baseline169. Both gameplay READY NULL shapeData/mediaTexels.

Real Junction doctor SELECT seq14 tile558 event1 unsupported=0, DIALOGNOBACK close -> HEALTH20->33/33 amount100 actual13 -> RESUME handled4 -> COMMIT hp33 credits22. Follow-up SELECT seq17/19 opens offsets5/7 and resumes6/8. No UNSUPPORTED_RESUME. Full cycle, rollback, heal-at-full and STORE covered three times in runner, not all repeated in normal capture. Final SYSEXIT MENU-READY resident empty saveWrite=no checkpoint=unchanged. Sampled ALIVE heap8 minimum50980 B. Missing music files, SFX-only fallback; no music/PDM parity claim. Outside-touch rejection not repeated here; earlier P5 evidence retained. No all-campaign parity claim.

Combined acceptance PASS in exercised scope. No new firmware needed for this Markdown-only record; final documentation CI pending. No merge of main performed. #496 ancestry and #484 disposition must be verified after #499 merge; do not merge standalone #496 independently.



---

<a id="record-83f5330299a0db19"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:72`, `ESP32/DOCUMENTATION.md:72`

## SCRIPT + END-MISSION-STATS — combined delivery CYD + CI PASS (6 December 2026)

PR [#499](https://github.com/Kharn27/DoomRPG-RE/pull/499), including cleaned [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496) and merged PERF-UI #512. [Final physical evidence](MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md). Exact runner SHA `95154edb0dcaca3039dfba4d88202bfea6c09e09`, normal firmware contextual same candidate (no embedded SHA), main `b5ba77ff99155f4533a83b0d6ae4273f594960cb` unchanged, 109 ahead/0 behind at tested head. CI push 47583693419 and PR 47583699753 SUCCESS, both production/runner profiles, host, corpus and ELF isolation. One cold runner boot: 4+81+81=166/166 PASS, zero FAIL/SKIP/UNSAFE; all 42 modal subcases, 9 WAIT minima, 64 RGB/32 region/16 lease witnesses; heapMin47528 largestMin36852 stackMin1728; 164 exact heap handbacks, cold SAVE -200 B and LOAD UI -444 B only, second FULL exact. Normal slot01 V12 5604B exact restore, Entrance report 74 objects (68+6), 25/30 monsters, 4/6 secrets, XP169 credits22 elapsed670760ms, 29/29 assets 30/30 bands, source/paint/ack FNV2cf2818e, completion8000->8001, new loading art both maps. Junction real SELECT event1 tile558: HEALTH20->33/33 actual13, commit and two later dialog continuations, no UNSUPPORTED_RESUME. Clean menu exit saveWrite=no checkpoint=unchanged. STORE and full doctor cycle exercised by runner, not normal capture. Missing ADPCM assets, SFX-only, no native PDM claim. No new milestone or runtime modification. Final docs-only CI pending; merge only on explicit authorization.




---

<a id="record-cbb6b73f9dfbd779"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:76`, `ESP32/DOCUMENTATION.md:76`

## PERF-UI P1f — CYD validated ROM-backed LOAD/SAVE (6 December 2026)

PR [#512](https://github.com/Kharn27/DoomRPG-RE/pull/512), issue [#511](https://github.com/Kharn27/DoomRPG-RE/issues/511), [physical evidence](MILESTONE_PERF_UI_P1F_CYD_PASS.md). Tested exact combined SHA `847584f2248bf6170a279404955abb20a2364512`, independent firmware `b44604a18d35d876e1d67670ada1a3b34380d8f7`, CI 47580687577/47580679548 SUCCESS. Immutable 195120 B app flash artwork, CRC-verified build, bounded 8080/5760 B scratch, same regional/row CRC and paint. 2x8/8 runner, 64 RGB and 32 region SD-vs-ROM comparisons, 16 lease witnesses; normal 63/63 draws/pulses, no asset SD opens/read, no fallback, both modes four pages. LOAD full/region/pulse median118.396/77.845/12.542ms, SAVE121.873/70.442/12.135ms; 34 metadata HIT median33us; min draw heap40796 largest31732 stack1932. V11 slot09 Sector1 actual restore and two clean exits checkpoint unchanged; no save write, SOUND ON only. CI combined normal inverted flash1202601/1310720 B, static RAM99212 unchanged. User accepts fluid UI; residual gameplay-to-HUB microcuts (Entrance max gap464ms, Sector1 462ms) remain audio issue #508, no per-operation attribution. No partition/PAK changes, no audio runtime changes in independent branch. Separate combined branch never merge. Main sync based on `0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e`; no authorization to merge main.




---

<a id="record-defcae747b625fcd"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:84`, `ESP32/DOCUMENTATION.md:80`

## SCRIPT + END-MISSION-STATS — combined delivery gate (6 December 2026)

PR #499 integrates clean PR #496 (`9edd4da48b658162786c92a3b754f40041232cc8`) over stats FINAL-SYNC (`114f39c9755f2aab5c9009c9d7c2d98c40b9edfc`). Main baseline `b5ba77ff99155f4533a83b0d6ae4273f594960cb`. All validated production script and stats implementations retained; shared diagnostic runner unions 60 baseline + 13 script + 8 mission cases (81 FULL). Combined CI and physical acceptance pending; no merge into main. See `MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md`. This delivery gate supersedes the earlier separate integration plans below.




---

<a id="record-144ab43c8f181700"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:88`, `ESP32/DOCUMENTATION.md:84`

## END-MISSION-STATS P5 — fresh and V12 resume CYD PASS (5 December 2026)
[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P5_PENDING_CYD.md). Contextual firmware `8f350b95889fbdd188f7af88a5a8c548968c9dcb` (normal gameplay Serial has no binary SHA), CI 47504737744 SUCCESS. Serial 261205-111539: fresh Entrance -> Junction -> main menu, one POWERON, no crash. 72 committed pickup batches independently sum 68 BSP +6 dynamic =74, report exact; 25/30 monsters, 4/6 secrets, XP+169, credits22, 613505ms (10:13), 444 moves, full-level. V12 slot01 atomic SAVE 5604B before exit, BSP68 dynamicCode7, elapsed606070 moves436 baseline0 complete1; no LOAD in this capture. Event1 tile69 seq727, line459 regular door suffix, 4 frames, SHOWSTATS1. Physical DRAW PASS 29/29 assets 30/30 bands, 153600B, scratch5120 freed, 271413us. SOURCE/PAINT/ACK player FNV58c391d5 and completion8000 exact; outside tap rejected then one ACK, target9 completion8001, fresh full moves0 XP baseline=total169 credits22 displayed0, READY NULL, MENU-READY checkpoint unchanged. P5 fresh gameplay PASS; same-binary V12 resume with additional pickups next, genuine V11 if available; optical confirmation and music playback not proven. No merge.

Serial `platformio-device-monitor-261205-115820.log`, 337988 bytes, 2486 splitlines, SHA256 `5417a5b9c3845921043958bc1b8c8321778ecc3dac08d5677571882e0141adbd`; contextual same P5 binary 8f350b95889fbdd188f7af88a5a8c548968c9dcb, CI 47504737744 SUCCESS; prior docs CI 47509637012 SUCCESS. One POWERON, no panic/reset. Two exact V12 slot01 loads (main menu then in-game Junction), 5604B, player a7d19024, arena c3882516, consumed68, line c4e8bf57, monster67ebc586, topology68b47ff3, position8ee235dd, activationf04d10e6, drops7cb54451, full level and dynamic checkpoint provenance, completion restored 0000 each time. First real exit seq12: 620212ms/444 moves, 25/30, 4/6, 68+6=74, XP169 credits22. Second exit seq63: eight real committed BSP pickups increment 69..76, dynamic6 retained, 675121ms/482 moves, 27/30, 5/6, 76+6=82, XP186 credits32. Both SOURCE/PAINT/ACK FNVs stable (58c391d5 and b5e3dc80), completion8000 until ACK, each MARK once ->8001, TARGET9 fresh full moves0 baseline=total169/186, displayed0; both gameplay READY, final SYSEXIT MENU-READY resident empty saveWrite=no checkpoint unchanged. Both physical DRAW PASS 29/29 assets 30/30 bands, scratch5120 freed, 271454/271390us, largest53236/32756 before and after, theme1. ALIVE heap8 min51072. P5 production fresh+resume accepted; no new firmware required. Genuine V11 normal gameplay, other map exits and SHOWSTATS0 not witnessed in P5; V11/V12 unknown-upgrade preview and runner compatibility already witnessed P2d2-SYNC; SHOWSTATS0 collector fixture P4a. No forced downgrade, no claim of campaign-wide parity or optical pixel verification. Missing ADPCM music assets outside scope. Stale diagnostic strings `saveVersion=11` / `checkpoint=V11-native` do not identify serialized format (actual LOAD version12); cosmetic diagnostic debt only. In-game LOAD took 8522ms (not END MISSION); performance outside this US. No merge authorization; keep draft until final integration review.




---

<a id="record-90d9d60091cad18f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:93`, `ESP32/DOCUMENTATION.md:89`

## END-MISSION-STATS P4c — CYD PASS (5 December 2026)
[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4C_CYD_PASS.md). Firmware `93edf035b5af87f824688a8f5d155395ae1f77fc`, CI 47496568113 SUCCESS. Serial 261205-100345: 134/134 PASS (10+1+1+1+1+60+60), zero fail/skip/unsafe. Five real SELECT event71 tile657 from656 angle0, two EV_OPENLINE commands lines68/67, 1/6 and +5 XP once, exact open/lock FNV d2410829, expected script suppression, pose/ammo/credits/keys preserved, living player, settled turn/animation and empty input, immutable BSP. Real monster retaliation permitted. 132/134 exact heap handbacks, cold -200/-444 only, stable108260, sampled min59828 largest40948 stack1420. No production/save-format changes, no optical/audio claim. P5 actual end-mission transition remains pending; no merge.




---

<a id="record-98f34f271ee4d12a"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:96`, `ESP32/DOCUMENTATION.md:92`

## END-MISSION-STATS P4b — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4B_CYD_PASS.md). Firmware `da7d66583108c68edd4199d33c0df8f8fe5fd5d7`, CI 47431607855 SUCCESS. Serial 261204-225033: 130/130 PASS (10+1+1+59+59), zero fail/skip/unsafe. Four actual BSP command-base opens of secret line471/event10/command36/opcode15, 1/6, V12 5604 B atomic SAVE, deliberate dirty close to0/6, real LOAD and resume exact 120 B line overlay/FNV f442b4e1, 1/6 and 1/30 restored. 128/130 exact heap handbacks, cold -200/-444 only, stable109028 B, sampled min60596 largest40948 stack1612. Runner context costs 128 B relative to P4a; production unchanged. Full SELECT/XP interaction not yet covered by this test; no merge.




---

<a id="record-ec4e71be88601b83"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:100`, `ESP32/DOCUMENTATION.md:96`

## END-MISSION-STATS P4a — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4A_CYD_PASS.md). Exact firmware `a9b56ea44306f982dfa2497c4fc347f19685b2c3`, CI 47423389134 SUCCESS. Serial 261204-221710: 130/130 PASS (10+1+1+59+59), zero fail/skip/unsafe. Four exact real Entrance line-overlay fixtures: 6 BSP secret lines, witness39, ordinary0; counts 0/0/1/1/0/1/6 then exact rollback0, SHOWSTATS0 suppresses marks, locks/player/script/topology/BSP exact. Four actual monster kills and V12 reloads unchanged. 128/130 exact heap handbacks, cold -200/-444 only, stable109156 B, sampled min60724 largest40948 stack1724. No live secret interaction or nonzero secret checkpoint yet; P4b next; no merge.




---

<a id="record-24fa170db3f39e12"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:104`, `ESP32/DOCUMENTATION.md:100`

## END-MISSION-STATS P3c1 — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3C1_CYD_PASS.md). Exact firmware `23a669d8eea7c1ed796af3ec0b94281b3a363fb1`, CI 47374185078 SUCCESS. 141/141 PASS (10+10+1+1+1+59+59), zero fail/skip/unsafe. Five real Entrance visibility fixtures (58 topology records restored exactly; 30 logical records unchanged), hidden/unlinked ALIVE remains 0/30, five real kills (three gib-hidden, two corpse), V12 5604 B reloads 1/30 with normalized corpse, all records/player/pose/script/BSP exact. 139/141 exact heap handbacks, cold -200/-444 only, stable109156 B, sampled min60724 largest40948 stack1612. P4 secret line semantics next; no audio/optical or special-death parity claim, no merge.




---

<a id="record-0344e57efe8a885d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:108`, `ESP32/DOCUMENTATION.md:104`

## END-MISSION-STATS P3b-R — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3B_CYD_PASS.md). Exact firmware `4cbb7cdcca0a033840694181f586626bc8a5dc2e`, CI 47352152494 SUCCESS. First cold direct monster case functional PASS / cleanup FAIL (-644 B >512). Same binary retest isolation first: 71/71 PASS (10+1+1+59), one rather than two full regressions; zero fail/skip/unsafe. Three real kills and atomic V12 5604 B checkpoint reloads (two ordinary gib-hidden deaths, one corpse), all 30 logical records byte-exact, dead1/30, player/pose/script/BSP exact. Cold costs -200 then -444, 69/71 exact handbacks, stable109156 B, sampled min60724 largest40948 stack1724. No guard change, no exact gib visual replay claim. P3c visibility/liveness distinction next; no merge.




---

<a id="record-6aa38e7fdf8ebf8f"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:112`, `ESP32/DOCUMENTATION.md:108`

## END-MISSION-STATS P3a — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3A_CYD_PASS.md). Exact firmware `b58cc33a4a9f5e2548c047c2389616c3a8599369`, CI 47328389525 SUCCESS. 120/120 PASS (1+1+59+59), zero fail/skip/unsafe. Four actual Entrance pistol kills sprite89 tile263 from231 angle192, HP7/8/6/8 ->0, ammo8->7, logical and exit projection 0/30->1/30, stable after death animation, BSP/script exact, scoped RNG/sound restored. 118/120 exact heap handbacks, cold -200/-444 only, stable109684 B, sampled min61292 largest40948 stack1868. P3b checkpoint persistence next; no audio/optical validation or main merge.




---

<a id="record-0c5435df73fffb0d"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:116`, `ESP32/DOCUMENTATION.md:112`

## END-MISSION-STATS P2d2-SYNC — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P2D2_SYNC_CYD_PASS.md). Exact firmware `437b77b438eaba25ae1ea2d366adf9b894d6ecfe`, CI 47320025029 SUCCESS, 131/131 PASS, 15/15 real V11/V12 previews, 5604 B unchanged, four real BSP crate attacks/transforms and pickups, two full regressions. 129/131 exact heap handbacks, stable110196 B, sampled min61804 largest40948 stack1788. No audio/optical validation or user save IO. P3 monster/secret provenance next; no merge.




---

<a id="record-ebf21c3b2b1f9a48"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:128`, `ESP32/DOCUMENTATION.md:124`

## LOAD-SAVE-UI P3a — CYD visual acceptance (4 December 2026)

PR [#509](https://github.com/Kharn27/DoomRPG-RE/pull/509), [P3a evidence](MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md). Contextual tested head `bf3421556b4d7ecd531d284dbf3cf7fbb48fd6c6` (Serial has no firmware SHA), main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. User accepts graphics and authorizes merge. One inverted-profile boot, 22/22 full draws (13 MAIN LOAD, 5 SYS SAVE, 4 SYS LOAD), 8/8 pulses, all four pages, no graphics fallback. Slot10 Entrance V11 5604 B atomic SAVE, elapsed29050ms complete=1; two exact HUD/player restores, selector BACK to MAIN and SYS, clean exit without additional write. Scratch5760 B, sampled min heap8 41572 B. Missing music files, SFX-only 968426 frames zero underruns/recoveries. No actual LOAD in final capture (P2 slot10 restore evidence retained). V10/V11 duration replaces duplicate map name in right panel; no image changes after P3. P3a CI 47243536764 failed frozen HELP history include relocation, exact inverse fix `256d7aea7319677dbba3e995571e90a88f79077f` test-only; final CI pending. No claim of musical streaming or exhaustive save compatibility validation.




---

<a id="record-5b5e37822ad931b2"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:236`, `ESP32/DOCUMENTATION.md:232`

## END-MISSION-UI P2 FINAL — CYD + CI PASS (1 décembre 2026)

PR [#497](https://github.com/Kharn27/DoomRPG-RE/pull/497), [preuve et contrat P2](MILESTONE_END_MISSION_UI_P2_PENDING_CYD.md). Firmware testé contextuel `62f898b378ae2d0b2145aa1425c07adafa98c112`, base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`, CI push 46648045160 / PR 46648052421 SUCCESS. Deux transitions Entrance slot06 → Junction sans reboot, INVERSE puis NORMAL. Décor 320×240 RGB565 précomposé des 29 BMP vérifiés SHA à la compilation, 153600 B flash applicative, aucun asset SD au runtime, 30 bandes/5120 B scratch; DRAW 73386/73372us vs P1 5057168us (~68.9x), LCD38540/38543us, première bande2588/2585us, INTER ready-to-present138ms deux fois. Heap8 49276→44140→49276 et 49088→43952→49088, largest36852→31732→36852 deux fois, aucune perte locale; réserve minimale observée après allocation43952 B. App normal 1117369/1310720 B (85.2%, reste193351 B), statique RAM96252 B vs P1 96260 B; partition MAPFLASH inchangée. 3 touches hors bouton rejetées, 2/2 Continue, M_INTER zéro underrun/recovery/gapOver90us, ACK ferme SD/ring/timer, 2/2 completion bit1 et Junction READY NULL shapeData/mediaTexels. Stats réelles 30/30,6/6,XP+213,solde46, objets indisponibles explicites. Aucune modification du firmware après test. SOUND OFF, faute d'allocation réelle, autres niveaux non exercés CYD; host parity/fault matrix PASS. Ne pas modifier le décor sur SD : sources BMP + rebuild. Sur niveaux futurs plus lourds, garde 32768 heap8/16384 largest et fallback classique; surveiller marge flash avec branches concurrentes. Pas de nouvelle optimisation ni flash requis pour la doc seule.

---




---

<a id="record-37fa331f34c879e5"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:394`, `ESP32/DOCUMENTATION.md:390`

## GAME-S1 P1 — #444 humains SHOW/HIDE persistants, PASS CYD (24 novembre 2026)

[PR #463](https://github.com/Kharn27/DoomRPG-RE/pull/463) / [issue #444](https://github.com/Kharn27/DoomRPG-RE/issues/444). Code candidat `59bb22b5ca335ead1b70c93dd1b12ae2a831e6a2` (attribution contextuelle, SHA absent du Serial), double CI code SUCCESS. Capture `platformio-device-monitor-261124-225956.log`, 997947 octets, SHA256 `2f79d12e80d126f7153e79b3c1166be44a7b871a289c56737fad021ba4e8050b`. Anciens V11 Sector1 slot05 et Junction slot01 lisibles avec LEGACY-HUMAN-GAP. Nouveau parcours depuis Junction : event24 RESUME show=2 hide=1 state=2 removed=3 (l.6376). Slot10 SAVE l.6746 puis RESTORE l.6886–6892 : 71=50 ennemis+15 destructibles+6 humains, topology FNV 18480139, script 75146bda, monsters 587abced, positions 8eee31f0, activation 9b1760b0, player 3d841e95 identiques, exact=yes. MOVE 646->647 committed=yes l.7064, utilisateur confirme absence de duplication après LOAD. HEADROOM_OK, NULL invariants, retour menu propre. PASS borné Sector1 ; pas de second SAVE post-LOAD dans cette capture, identité exacte des sprites non décodée du PAK. Layout V11 5604 B / topology 816 B inchangé, lecture ascendante uniquement : anciens firmwares ne restaurent pas le nouveau scope. Capacité 100 et audit autres cartes restent #380. Aucun changement code après test.

---




---

<a id="record-f0450fd100dcaf1a"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:588`, `ESP32/DOCUMENTATION.md:565`

## ARCH-RC14 — 4 wrappers SAVE/System HUB/input/session retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #386](https://github.com/Kharn27/DoomRPG-RE/pull/386) ; [rapport matériel et limites](MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md). Base intégrée `main=fe85909babd686bb2041cc74dadf69c514edb519` (inclut #384), code HEAD éprouvé d'après le contexte utilisateur `1af71efebfebacefafbba89ff5f14b14a0debc05` (**SHA firmware / env PIO absents du Serial**). Quatre `--wrap` GNU remplacés par la composition publique explicite **SAVE → HUB raw Base**, **SAVE SYS → classifier raw**, **SAVE SYS → input consume raw**, **SAVE reprime-HUD → session configure raw** ; les deux fermetures internes du HUB contournent SAVE pour éviter une réentrance. Inventaire ELF **23→19** normal/inverted/trace, **26→22** bringup, portes `renderTurn/getLine/view` conservées ; scan 178+ TU, vrai `save_touch.c`, 11 mutants rejetés. Double CI code **SUCCESS** : [push #44412808159](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412808159) / [PR #44412820257](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412820257).

**Capture CYD** `platformio-device-monitor-261119-000640.log` : **2618 lignes / 346835 octets / SHA256 `906a0a354d054e746632082082e874edc4dc2ba59617f404194c28d315350332`**. NEW GAME Entrance → HUB/System EXIT direct ARM/CONFIRM → MENU ; **LOAD V11 slot04 5604B via la carte du menu principal** → `REPRIME-HUD refresh=pending clear=ready`, `ENGINESESSION RESUME`, combats/portes/dialogues/pickups → HUB/System EXIT direct ARM/CONFIRM → MENU. **65 VIEWANIM END, 8 DOOR COMPLETE + 3 HOLD/RELEASE, 8 dialogues CLOSE, 20 PLAYERRES COMMIT, 28 SFXGEN START/END sans DROP**, **2× HEADROOM_OK**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY resident=empty**. `shapeData/mediaTexels=0x0`, aucun panic/WDT/FAILED ; toutes les fins de musique `underruns/recoveries/gapsOver90us=0`. **44 `AUDIOINTENT OVERFLOW` après LOAD** : comportement antérieur suivi dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377), pas preuve de dropout audible ; issues audio #382 et barils #371 hors scope. **Couverture limitée : pas d'écriture SAVE nouvelle, pas de LOAD depuis System HUB, ni Back/échec injecté/CHANGEMAP sur cette capture** ; CI teste le compositor et les routes, pas la persistance SD. Après test, uniquement rapport/index docs-only ; double CI documentaire à revérifier avant merge.

---




---

<a id="record-5b5d57094f0bdb31"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:2512`

## PR #218 — clôture matérielle : luminosité persistante, Config v23 et keybindings desktop retirés (18 octobre 2026)

**Base GitHub vérifiée** : `main 8a9c28940b03ab1ee10d5cdc720a26b6f08cbb4e`.
**Branche** : `agent/esp32-native-backlight-options`,
[PR #218](https://github.com/Kharn27/DoomRPG-RE/pull/218).
**Dernier SHA de code validé matériellement** :
`3c36f7544e537ec96f77c7fa077b66636cd6db0f`.
CI de ce SHA : [SUCCESS #39127502174](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127502174)
et [SUCCESS #39127499576](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127499576) ;
tests hôte, builds normaux `esp32-cyd` + bringup + trace, audit ELF/compiledb sur les trois profils.
**Validation CYD normal du 18 octobre 2026** : l'utilisateur a flashé et exécuté
ce SHA, fourni les traces de boot, Options/Luminosité, LOAD slot09
puis déplacements/armes/combats/montée de niveau. **PASS sur le périmètre
observé, sans prétendre à une couverture exhaustive du jeu**.
Seul l'utilisateur effectue le merge.

### Frontière de code native / desktop

- `src/Game.c`, `src/Render.c`, `src/DoomCanvas.c` et le
  `src/DoomRPG.c` desktop ne sont pas des TU compilées par le CYD ;
  les adaptateurs permanents nécessaires restent bornés.
- Le pont `esp_legacy_game_bridge.c` possède **3** exports
  (`Game_init`, `Game_unloadMapData`, `Game_activate`) ;
  **`Game_loadConfig` est retiré**, comme les lecteurs historiques
  `File_readByte`/`File_readInt` (ancien TU `esp_doomrpg_config_read.c`
  supprimé). `[CONFIGMAP]` n'ouvre plus `Config` v23.
- `keyMapping`, `keyMappingTemp`, `keyMappingDefault`
  (**12 × 44 = 528 octets chacun**) et
  `DoomRPG_setDefaultBinds` ont été supprimés de
  `esp_legacy_config_mappings_startup.c` et de l'init core. Leur
  ancien décodage PC clavier/souris/manette
  `DoomRPG_getEventKey`/`DoomRPG_setBind` n'est pas lié :
  la surface `src/DoomRPG.c/.h` reste **référence desktop intacte**.
  `EspLegacyConfigMappingsStartup_start` et
  `Render_loadMappings` continuent à charger `mappings.bin`
  depuis le PAK natif ; aucune dépendance keybinding n'a été
  réintroduite. L'audit
  `--require-retired-doomrpg-keybinds` vérifie l'absence des 6
  symboles et la présence de l'owner PAK mappings dans les ELF.
  Tests : `desktop_keybind_retirement_host.py` remplace le
  test de parité d'un état désormais inexistant.
- **Gain démontré**, profil `esp32-cyd` :
  RAM statique `51072 -> 49488` octets (**1584 libérés**),
  flash `821881 -> 821285` octets (**596 libérés**).
  La preuve hardware correspond aussi :
  après mappings, heap8 `153308 -> 154892` ;
  après une écriture SD, `153108 -> 154692` ;
  `largest8=110580` avant/après. Les allocations ponctuelles SD
  de 200 B sont observées séparément, **pas attribuées au
  retrait keybinding ni qualifiées de fuite**.

### Configuration native et sous-menu vidéo

- Backlight classic CYD GPIO21 actif haut, LEDC 5000 Hz/8 bits,
  canal 7, valeurs **25/50/75/100 %** (jamais 0 %).
- Dans Options, carte `LUMINOSITE` ; deux taps relâchés pour
  ouvrir le sous-menu, puis **un tap** sur un preset, BACK
  enfant vers Options et Back parent vers MENU_MAIN.
  Logo PAK étiré **102 × 120** à `x=0` intact, rail droit repeint
  sans rerender du monde, Input et Sound encore différés.
- Nouveau fichier SD `/DoomRPG-ESP32.cfg`, **12 octets**,
  magic `DRCF`, version 1, pourcentage, réservés zéro et
  FNV-1a LE32. Pas de conversion de `Config` v23 ni de
  dépendance aux `.sav` ou au ZIP runtime. Ouverture
  **après montage SD et avant affichage du menu**.
  Premier boot sans fichier = défaut 100 %, aucune création
  de fichier avant changement. Écriture vérifiée dans `.tmp`,
  sauvegarde `.bak`, promotion puis relecture ; backup valide
  récupérable après primaire invalide. Échec d'écriture
  **avant PWM**, pas de faux commit visuel.
- Hardware initial de la sous-fonction avant retrait keybindings :
  `[NATIVECONFIG] LOAD ... first-run-missing percent=100 write=no`,
  `[NATIVECONFIG] SAVE ... percent=50 bytes=12`,
  `[BACKLIGHT] SET percent=50 duty=128/255`, **débranchement
  et rebranchement**, `LOAD source=primary result=valid ...
  brightness=50` ; valeur conservée visuellement.
- Hardware du SHA final : boot
  `[NATIVECONFIG] LOAD source=primary result=valid
  version=1 bytes=12 brightness=100 write=no`, puis
  `SAVE result=committed percent=75 bytes=12`,
  `[BACKLIGHT] SET percent=75 duty=191/255`,
  `[OPTIONSBRIGHTNESS] SELECT percent=100->75 changed=yes`,
  navigation enfant/parent correcte. `heap8=154692` après
  écriture, puis stable durant la session observée.
- Tests `native_config_host.py` + `native_config_codec_host.c` :
  magic/version/checksum, tailles tronquées, quatre valeurs,
  refus d'SD absente, premier démarrage sans fichier,
  relances, corruption, backup et rollback avec mocks SD
  (ces tests ne remplacent pas le test matériel).

### Preuve gameplay après désengagement

- `[CORE] ... exports=3`, `[CONFIGMAP] Native CYD config
  restored earlier; legacy Config v23 skipped`,
  `[MAPPINGS] INSTALLED payload=8376 heap8=154892`,
  menu `framebufferFNV=0f2c9fc3`, logo
  `05aa37e1`, `shapeData=mediaTexels=0x0`.
- LOAD `/DoomRPG-ESP32-slot09.sav` : **v11, 5604 B**,
  `/intro.bsp`/Entrance, `arenaFNV=c3882516`.
  Ressources, états scripts/lignes/caisses, topologie,
  positions et activation restaurés depuis le checkpoint ;
  `MONSTERSTATE ... enemies=30`,
  `MONSTERACT ... activeCount=12`,
  `V9-SPATIAL-STAGE ... exact=yes`,
  `[ENGINESESSION] RESUME-VISIBLE` puis `READY`.
  Aucun moteur desktop Entity n'a été instancié.
- Touch réel : `TURN_LEFT` `128->192`, `TURN_RIGHT`
  `192->128`, `STRAFE_LEFT` `209->241`, `STRAFE_RIGHT`
  `241->242`, `NEXT_WEAPON` `0->1->2`.
  Tour de monstres ordonné sur mouvements.
  `SELECT` sur sprite 242 : `MONSTERCOMBAT` commit
  `hp=6->1`, attaque monstre et
  `[MONSTERRETAL] COMMIT ... playerHP=30->28 armor=20->18`
  après animation ; deuxième attaque tue ce sprite,
  déclenche `[LEVELUP] PRESENT/CLOSE level=1->2`
  avec fermeture par tap. Sprite 241 ensuite tué
  (critical, drop visible, XP), puis `FORWARD 241->209`.
  Cela démontre la continuité des touch actions natives,
  pas une nouvelle validation exhaustive de l'IA.
- **RAM en jeu observée** : `[ALIVE] heap8=113592
  largest8=86004` stable à travers les commandes
  envoyées ; `[RAMBUDGET] ... HEADROOM_OK` ;
  `shapeData==NULL`, `mediaTexels==NULL`.
  Aucun crash, assert, RNG replay diverged ou
  rollback fail relevé **dans cette trace fournie**.
- Les logs de probes qui impriment encore
  `Game_loadConfig still NOT executed` sont une
  **mention textuelle historique** d'une API désormais
  non liée, pas une invocation de la fonction. Leur
  nettoyage est cosmétique, hors de ce checkpoint docs-only.

**État** : jalon **merge-ready** pour la partie native
config/backlight + retrait keybinding, à condition que la
review GitHub n'ouvre pas de nouveau problème de code.
Aucun commit de production nécessaire après ce PASS ;
les commits suivants de clôture sont **docs-only**.
Ne pas merger dans `main` sans demande explicite.
Au prochain jalon, après confirmation du merge,
relire le **vrai main** et repartir de son SHA exact.

---




---

<a id="record-24badee3186fde96"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:3724`

## Dernier playtest CYD : sauvegarde et limites persistantes (2026-10-13)

Extrait utilisateur après le lot de diagnostics `3910a7c` / doc `5959de5`,
sans SHA de boot : parcours continu jusqu'au SAVE slot 3 puis retour WORLD,
sans crash visible dans l'extrait. Deux explosions interleavées sont commises
(`seq=116`, `blasts=2`, `monsterHits=2`, `rollback=closed`), avec 12 XP et
consommation de munition ; level-up 4→5, extinction d'un feu et MOVE/TURN
continuent. Ce sont les scénarios observés, pas une parité globale du moteur.

`NATIVESAVE SAVE` : `/sd/DoomRPG-ESP32-slot03.sav`, V11, 5 604 B,
`atomic=temp+backup+rename`, `playerFNV=916e606d` conservé à la fermeture du
HUB ; `SAVE-CLOSE result=success feedback="Game saved"`, expiration après
1 203 ms avec `restored=topbar-only`. **SAVE exercé ; LOAD non exercé** dans
cette trace, ni restauration visuelle d'un label d'objet démontrée.

**Limite AI ouverte, pas une régression du lot :** sprite 202/subtype 4
diffère neuf fois le goal 2/3 (`calcPath-special-plane-corpus-needed`, mask
f387). Le premier mouvement reste commis, la continuation n'est pas publiée
(`priorMovesRemainCommitted=yes`), avec alternance des tiles 242/274.
`esp_native_gameplay_monster_three_goal_turn.c` est inchangé depuis la base
main `9d203e525a4b8736fadfd34aaf693423bff7f602`. Ce fail-closed n'est pas une
validation du comportement complet de cette famille ; correction à isoler
dans un futur jalon géométrie/AI, sans élargir le nettoyage actuel.

**Performance :** l'utilisateur ne constate pas d'accélération particulière.
Les frames intermédiaires tracées restent de l'ordre de 100 ms ; ce n'est pas
une comparaison contrôlée avant/après. Le lot réduit les logs/Flash, pas le
nombre de rendus. Aucun gain FPS/latence matériel revendiqué, aucun son ajouté.
Les SPAN_OOB récupérés et les diagnostics sprite restants ne sont pas déclarés
corrigés par cette consolidation.




---

<a id="record-d77ab750c426fa5b"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4029`

## Multi-save PR #207 — P1 death-menu CYD PASS, P2 accepted (2026-10-10)

Code head testé : `0824b4c4adc84e0604e9a0ca74075def23f4f91d`; CI GitHub Actions du head : **SUCCESS**. Le code est inchangé après cette validation, les commits ultérieurs de clôture sont documentaires uniquement.

**P1 (death-menu LOAD)** — **PASS sur CYD normal** : attaque létale après `PASS_TURN`, `[PLAYERDEATH] READY ... load=available`, tap LOAD, `[SAVESLOTS] MAIN-OPEN slots=10 pages=2` puis `[DEATHMENU] SLOT-OPEN ... choice=required`. Pagination `MAIN-PAGE page=2` puis `page=1`, retour `[DEATHMENU] SLOT-BACK`, réouverture LOAD, `MAIN-ARM slot=1`, `MAIN-CONFIRM slot=1`, enfin `[DEATHMENU] DISPATCH ... slot=confirmed`. Le checkpoint V11 du slot 1 est restauré à `pos=1184,352 angle=0`, joueur `34/34`, armure `11/23`, `RESIDENTRESET released=18008 empty=1`, `ENGINESESSION RESUME-VISIBLE`, `shapeData/mediaTexels` inchangés. Aucun chargement automatique du premier slot n'a eu lieu à la première pression LOAD.

**P2 (hidden main selector on restore failure)** — correction défensive revue et **acceptée par l'utilisateur sans reproduction matérielle du cas d'échec tardif**. Le chemin de récupération réussie `MENU_MAIN` appelle `EspNativeGameplaySave_mainSelectorFinish()`; pas de test hardware d'injection d'erreur et aucun checkpoint SD n'a été altéré artificiellement.

**Réserves hors périmètre** : polish final des menus, autres slots et coupure électrique non exhaustivement testés, fallbacks de rendu `WORLD_RENDER`, anomalie `exactHud=NO`, tours monstres différés. Pas de slot AUTO.




---

<a id="record-96ae9281e529b315"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4039`

## Native SD multi-save — CYD gameplay PASS, navigation accepted (2026-10-08)

**Baseline:** `main` `4554ccd68f7928bd8918ffaf8711d82179f5e587`; branch `agent/esp32-native-save-multislot`, code head `c4f1322509237031bd048c57bb7798036271e06c`. [CI 37835789142](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37835789142): **SUCCESS**. Firmware normal `esp32-cyd`, classic CYD sans PSRAM.

**Hardware evidence:** manual SAVE slot 2 `/DoomRPG-ESP32-slot02.sav` V11 5604 bytes, position 544,1760; after moving and collecting two armor shards, LOAD slot 2 restored exactly position 544,1760, armor 0/20, consumed resources 0, monster state/topology/position/activation. LOAD slot 1 also restored a **different earlier checkpoint** position 1184,352, 36 consumed resources, 12 dead monsters, HP 34/34, armor 11/23; legacy single-save file `/DoomRPG-ESP32.sav` was detected as readable at selection entry. MAPRT `c3882516`, `shapeData=0x0`, `mediaTexels=0x0`, heap8 resident after load 117880/largest8 86004. Session reset logged `released=18008 empty=1`. No save version change, no legacy deletion.

**UI review:** MENU_MAIN LOAD now opens its own ten-slot picker; HUB SAVE/LOAD uses five rows per page. Latest revision separates **previous** (upper) and **next** (lower) chevrons on a right-side column, with disabled states, page number in header, and removes the decorative red vertical stripe. User reviewed the display and called it *better*, accepting it for this milestone with additional Doom-style visual polish **deferred**. This is a visual/acceptance report, **not** a complete new serial trace of both page directions or slots 6..10.

### Complément CYD : slot 8, deuxième page et restauration (2026-10-08)

Traces du firmware normal, après le code `c4f13225` : HUB → SYSTEM → SAVE → `[SAVESLOTS] PAGE page=2 via=right-column` → `ARM slot=8` → `CONFIRM slot=8`. `[NATIVESAVE] SAVE path=/sd/DoomRPG-ESP32-slot08.sav version=11 bytes=5604 pos=1248,352 angle=0 resources=37/43B ... atomic=temp+backup+rename`. Après déplacement supplémentaire et ramassage d'armure, HUB → SYSTEM → LOAD → page 2 → `ARM slot=8` → `CONFIRM slot=8` ; `LOAD path=/sd/DoomRPG-ESP32-slot08.sav version=11 bytes=5604 pos=1248,352 angle=0 playerFNV=eeda091c`, `RESTORE consumed=37`, armor `15/23`, monsters/topology/positions/activation restaurés. La progression plus tardive avait atteint armor `19/23` et n'a donc pas remplacé le slot 8. `[RESIDENTRESET] released=18008 empty=1`, `[ENGINESESSION] RESUME-VISIBLE`, `heap8=117880 largest8=86004`. Ceci valide sur hardware le chemin **page 1→2**, le SAVE/LOAD du slot 8 et l'indépendance temporelle du checkpoint. Le chemin de retour page 2→1 n'est pas attesté par ces traces.

**Anomalies ouvertes, indépendantes du multi-save :** en haut de carte Entrance chargée depuis la progression avancée, `[TURNFRAME] DIAG fail=WORLD_RENDER` et `[VIEWANIM] FALLBACK` se répètent (mouvement et rotations) ; le mouvement logique est commité une fois et le rendu cardinal final continue, mais l'animation intermédiaire est perdue. À analyser dans un jalon render dédié, sans masquer ces fallbacks. Un `[HUB] CLOSE ... exactHud=NO` est aussi observé juste après SAVE slot 8, alors que `hudBottom ... exactBottom=yes` et le gameplay reprend. Investiguer ce décalage du témoin HUD séparément ; ne pas le déclarer PASS visuel exact. `[MONSTERMOVE] DEFER cause=active-order-not-owned` avec 12 actifs reste une dette de gameplay connue, non causée ici par le système de slots.

**Still to test separately:** page 1→2→1 on both selectors with actual hardware logs, slots 6, 7, 9, 10, overwrite confirmation, empty-slot fail-closed, MENU_MAIN BACK, and power-loss atomicity. `AUTO` remains explicitly out of scope pending a genuine original-game trigger audit. No merge has yet been reported for this branch.

# Doom RPG ESP32 — état actuel du port




---

<a id="record-fb9b87d58cf2af9c"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4057`

## Prochain jalon — multi-save SD : 10 slots, AUTO conditionnel (2026-10-08)

Branche `agent/esp32-native-save-multislot`, base `main` `4554ccd68f7928bd8918ffaf8711d82179f5e587`. **Périmètre corrigé avec l'utilisateur : exactement 10 slots manuels au maximum, et pas 20.** AUTO est **conditionnel**, non promis tant que les déclencheurs et la sémantique originaux n'ont pas été audités. Legacy `Game.c` possède `EV_SAVEGAME` (27), qui capture un itinéraire/point d'arrivée, ainsi que `Game_saveState` avec fichiers `Player`/`Player2`; cela ne prouve pas un slot AUTO supplémentaire dans l'interface originale. Ne pas transformer EV_SAVEGAME en autosave arbitraire. Le runtime actuel écrit un unique V11 5604 B sous `/DoomRPG-ESP32.sav` sur la microSD, avec `.tmp`/`.bak` ; partition flash interne raw PAK n'est pas le lieu de stockage. V1..V10 restent lisibles. Préserver l'ancien checkpoint et conserver la compatibilité en lecture. Toute écriture doit être atomique par slot et ne jamais toucher à un autre fichier ; pas de cache des dix sauvegardes en RAM. HUB SAVE/LOAD et MENU_MAIN LOAD doivent sélectionner la même source explicite, avec pagination tactile 160x120 et confirmation d'écrasement. Séparer le stockage borné et l'UI en jalons hardware-testables, et vérifier les chemins LOAD/death/changement de carte avant implémentation d'AUTO.





---

<a id="record-ffecbfb7a7ac5f38"></a>

**Retained source:** `ESP32/PORTING_STATUS.md:4071`

## Render shapeData helpers — real-CYD PASS, merge checkpoint (2026-10-08)

Firmware code `f013172b4164b488b4a46a9dd9af72a22e64e232`, followed by documentation-only `4692f2b781272ba21b430e37c7bf1d8d3da0154d`. GitHub normal/PR CI [37809328500](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37809328500) and [37809337192](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37809337192) **SUCCESS**. Normal `esp32-cyd` on physical classic CYD: 4 MB flash, no PSRAM; Render/Game/Canvas = 1532/4/44 B; framebuffer 160x120 RGB565 = 38400 B. Idle main menu `heap8=159340 largest8=110580`, displayed `522dc605`. Full START→intro→Entrance→MOVE/TURN→crate transform→armor pickup→dialogue event 88 with opcode-19 continuation→HUB SYSTEM→double-confirm EXIT→menu. MAPRT arena `c3882516`; first frame `71ca7465`; cache SMALL-COLD `a9b263f5`, SMALL-WARM/LARGE-WARM `20c09fe4`; runtime gameplay idle `heap8=118288 largest8=86004`. Intro disposal reclaimed 34056 B. Exit `[RESIDENTRESET] released=18008 empty=1`; menu `heap8=164184 largest8=110580`, `[SYSEXIT] session=off resident=empty saveWrite=no checkpoint=unchanged`. `shapeData=0x0 mediaTexels=0x0` remain invariant. No crash or divergence observed.

**Scope:** validates non-regression after normal-production exclusion of legacy `Render_getSTexelOffsets` and `Render_getSTexelBufferSize`, **not** execution of those helpers or exhaustive native texture/sprite parity. No save/load cycle, combat with active monsters, or death was exercised in this final test. The ledger's Berserk tint, deferred visuals and earlier WORLD_RENDER preview fallback issues remain OPEN. Post-test change is documentation-only; branch can be merged by the user after checks.




---

<a id="record-263cb7b6771571ab"></a>

**Retained source:** `ESP32/DOCUMENTATION.md:1291`

## PR #266 — projection géométrique native sans demi-largeur persistante : PASS CYD (8 novembre 2026)

La branche [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266) a figé le code fonctionnel au SHA `03bd64d70fa20104c80eed29cdecdbeb98361bea`. `Render_t` ESP32 passe de **160 à 156 octets** en supprimant `fracHalfScreenWidth` de l'objet natif, conservé en desktop/oracle. La primitive pure `EspNativeRenderGeometry_fracHalfScreenWidth(width)` reconstruit l'exacte demi-largeur 16.16 avec biais d'un demi-pixel aux **12 points de lecture** BSP, première frame et sprites. Aucun nouveau framebuffer, allocation ou changement d'entrée/gameplay ; builds normal, bringup et trace, tests différentiels et host : **CI push #42438971302 et PR #42438975212 SUCCESS (99 étapes chacun)**.

Test sur le vrai CYD `device-monitor-261108-033922.log` avec acceptation « niquel ! » : boot `Render=156`, entrée et LOAD V11 Entrance, deux ouvertures/fermetures de porte, dialogues 8→19, HUD/HUB exact, Malwrath (3 salves + impacts), automap, pickups, deux retours menu libérant l'état résident, `shapeData/mediaTexels=NULL`, deux `HEADROOM_OK`, `largest8=86004`, aucune trace panic/WDT. Ce test ne démontre pas un gain de heap A/B ou une parité pixel-perfect exhaustive. [Rapport complet #266](MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md). **Les modifications post-test sont uniquement documentaires ; fusion main réservée à l'utilisateur.**

---



