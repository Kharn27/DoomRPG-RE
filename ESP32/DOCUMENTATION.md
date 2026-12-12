## NOTEBOOK HD P1b — normal CYD PASS (12 December 2026)

PR [#541](https://github.com/Kharn27/DoomRPG-RE/pull/541), [artwork and qualification](../artwork/notebook/README.md). Tested embedded SHA `61262158f027fe0b8f599b8a1cfe7b187c524000`, `esp-cyd-inverted`, log 261212-165857. Fresh Entrance: two empty and seven nonempty HD draws 9/9 PASS; EV_NOTE event69 commands0/3 appended 45+32=77 B, page1/2 FNV c6c6ff83 / cc177de7 stable across six successful navigation actions; 87788..89078 us, scratch4720 freed every draw, heap47508 or43652 unchanged, 48 LCD bands and40 art CRCs, artwork12761 B, no artwork SD. Six BACK holds201 ms; three exact HUB closes and world resumes; NOTE owner released at exit, main menu ready. PDM gameplay final 3476160 frames/7242 TX, overflow/DMA/short writes/SD wait misses/reserve empty/SFX drops zero (mixLimited6, mixOverRange3); no acoustic claim beyond user acceptance. User accepts result; latest log does not independently exercise use=0; chamfer mask host oracle PASS. Tested push/PR CI 48984868564/48984874542 SUCCESS. No FULL runner or actual save write in this session. SAVE notebook persistence remains existing gap tracked in [#542](https://github.com/Kharn27/DoomRPG-RE/issues/542); no SAVE/PAK change. Scoped graphical qualification merge-ready.

## UI-ASSET P6 — Arsenal HD normal and targeted runner CYD PASS (9 December 2026)

PR [#528](https://github.com/Kharn27/DoomRPG-RE/pull/528), refs #529, [qualification](MILESTONE_UI_ASSET_P6_ARSENAL_PENDING_CYD.md). Same tested embedded SHA `b4c5f0a2e5048fbf4edb7ade7fc73a5f6e507461` in normal inverted log 261209-101634 and runner inverted log 261209-102426. Normal 20/20 ROM-lossless renders, user accepts visual/audio, two exact owned equip commits, five unowned SELECT refusals, no turn, zero artwork SD/fallback, heap50384->50384. Targeted ARSENAL UI 4/4 PASS, fail/skip/unsafe0; 48/48 dry draws (24 full,24 regional), all 12 IDs both owned/unowned, 48 CRC/band/IO checks, all 60 source blocks covered, scratch5100 freed, heap112784->112784 every case/draw, largest73716 stack5084. Full dry median106181.5us (102254..110290), regional70869us (64930..77758); 12 regional draws31 bands and12 regional draws35 bands. Player byte comparison PASS, no LCD writes in dry mode, no save mutation. Firmware CI 48268217924/48268229554 and normal docs-only CI 48269709949/48269721497 SUCCESS. Normal inverted flash1338809/1507328 (168519 free), runner1424573 (82755 free), exact artwork127482B. Normal missing explicit extinguisher preview, third open, BACK without equip and owned-dog live witness remain documented; runner covers owned/unowned composition and hitboxes, not live equip/BACK transaction. No FULL run, no save write. Scoped qualification merge-ready; user authorizes #528 merge. Working SD screens and raw pulse overlays deliberately retained; no further UI asset migration planned without measured need.

## UI-ASSET P5 — normal CYD and targeted runner PASS (9 December 2026)

PR [#531](https://github.com/Kharn27/DoomRPG-RE/pull/531), issue #529, [audit](MILESTONE_UI_ASSET_P5A_AUDIT.md), [qualification](MILESTONE_UI_ASSET_P5BC_PENDING_CYD.md). Tested embedded SHA `30cf50d974c1262ff59ac1ee6f92722a6af5b147`: normal log 261208-230921, 35/35 LOAD/SAVE draws, exact lossless base 53027B +124 offsets +41520 raw overlays =94671B vs195120B, -100449B assets. Normal inverted1204453/1507328 (302875 free); runner1290861 (216467 free); firmware.bin -100016B vs P4. Full LOAD median94589us, SAVE95921us, LOAD pulse10893us (zero base decode). LEVEL UP63738B/85914us. Artwork SD0, persistent image RAM0. Core0 transport counters zero, one busy SFX; no actual SAVE write or explicit separate optical/acoustic judgement. Runner log 261209-004910, LOAD UI RGB8/8 + LEVEL UP UI3/3, 32 RGB comparisons incl16 pulses,16 regions,8 lease closures, fail/skip/unsafe0. Heap112816->112372 first use then stable, largest73716 stack5100. LEVEL UP verify FNV e1a15f5b, 30/30 bands,15/15 health,48094us without LCD/audio. Both tested CI 48170449996/48170460565 SUCCESS; predecessor docs CI 48174965395/48174974903 SUCCESS. Targeted qualification only, no FULL run or save write. Mission/death/credits SD unchanged; no forced migration. Next audit Arsenal after separate #528 and P5 merge, no merge authorization.

## GAME-BARREL P1 — CYD runner and normal gameplay PASS (8 December 2026)

[PR #527](https://github.com/Kharn27/DoomRPG-RE/pull/527), [physical evidence](MILESTONE_GAME_BARREL_P1_PENDING_CYD.md), issue #519. Embedded SHA `efa67efe398fca188055f0a10df0dc6d06fb6a1b`, inverted runner, cold log 261208-085813. LIVE SESSION 3/3 and FULL 112/112 (30 suites), zero fail/skip/unsafe. Sector3 barrel166→182 diagonal chain and inert lamp156 exact twice; player/topology/scripts/removal bits/immutable arena exact, 8 RNG bytes and fixture RNG/sound restored, no extra turn/ammo. Targeted min heap63300/largest40948/stack2508; FULL46932/36852/1612. Push/PR CI 47959585714/47959600779 SUCCESS. Diagnostic enemy-origin route, followed by normal gameplay evidence below. No new runtime changes after test.

Normal gameplay PASS for #519: log `platformio-device-monitor-261208-110028.log`, embedded SHA `760606026cb8be8b1d5021a5e051b0f1f73cf5c2`, `esp-cyd-inverted`. Six player barrel commits (root/chain count: 147/1, 320/2, 327/1, 301/3, 267/3, 166/2), 12 removals, nine monster-cell hits, no unsupported-radius-family refusal. Original Sector3 seq164 shotgun: exact two-word RNG preflight (110→118), ammo 10→9, 166→182 diagonal, DECOR-NOOP lamp156 tile780 parm0 mutation=no, both blast waves presented, rollback closed. Core0 accepted explosion cue 5061; acoustic fidelity not measured by Serial. Pistol-specific barrel replay and post-blast save/reload not explicitly exercised; no save format changes. Sector3 PDM final reports five busy SFX drops (last 5046), zero DMA errors/overflow/short writes; audio tuning is outside #519. CI push 48017939978 and PR 48017951348 SUCCESS on tested head. Final review found no blocking production defect. Scope of #519 accepted, no new firmware changes.

## GAME-GIVEMAP P1 — nine terminal runner PASS, normal gameplay pending (8 December 2026)

[PR #526](https://github.com/Kharn27/DoomRPG-RE/pull/526), [physical evidence](MILESTONE_GAME_GIVEMAP_P1_PENDING_CYD.md), issue #525. Embedded SHA `a0c9415b3631da878ad37eebfe1f949741e0644b`, inverted runner, one cold boot 261208-004035. SCRIPTS DIALOG 13/13 + FULL 111/111 (30 suites), 124/124, zero fail/skip/unsafe. All nine original GIVEMAP closures 18/18; Sector1 prefix committed on dialog publication, BACK retains reveal and suffix rolls back exactly; Sector5 missing targets217/248 handled no-op and state0 repeat. All 26 modal cases exact heap reclaim; FULL107/111 exact, four other cold deltas total708 B. Targeted min heap53320/largest36852/stack2348; FULL46932/36852/1388. Original PAK oracle and both CI runs 47941965668/47941974051 SUCCESS. No new profile, PAK or SAVE format change. Normal spatial SELECT and persistence pending; not production acceptance or merge-ready.

## AUDIO-PDM P10a — combined CYD runner PASS (7 December 2026)

[PR #522](https://github.com/Kharn27/DoomRPG-RE/pull/522), [physical evidence](MILESTONE_AUDIO_PDM_P10_COMBINED_QUALIFICATION_PENDING_CYD.md). Exact embedded SHA `26874f91f528e7816744b539f068b1ac8ef8767e`, esp32-cyd-test-runner-inverted, merged main base 019b35d07e12f5d3038b451facf5ecf01dc54a96 (#520/#521). Cold log 261207-170718: AUDIO SD GATE 1/1, AUDIO NATIVE 4/4, FULL 102/102, total 107/107, fail/skip/unsafe0. Nine production Core0 finals 3973920 frames/8279 TX, zero DMA/overflow/short writes/SD wait misses/final clips/SFX rejects; nine exact mixed cues and complete owner handbacks. Junction cold retention472 B, exact replay; other first-use retentions save200 B/PDM36 B, 104/107 exact case heap releases. FULL sampled min heap46948 largest36852 runner stack1276 B; production worker min1892 B. Entrance/Sector2 reserve0 in runner, steady playback only; no SAVE stress claim. CI push 47857612053 / PR 47857626668 SUCCESS. Docs-only after test. Remaining normal gameplay qualification and unassigned soundtrack routes not certified. No new runner profile or guard changes; issues #507/#261 remain open.

## CREDITS-AUDIO P6 — title-to-intro transport, scoped normal CYD PASS (7 December 2026)

[PR #520](https://github.com/Kharn27/DoomRPG-RE/pull/520), [physical evidence](MILESTONE_CREDITS_AUDIO_P6_CYD_PASS.md). Tested embedded SHA `fa65f08cf4c7a939cbc1ec21f99508dd267c3b30`, `esp-cyd-inverted`, base `06d5562b6c83f400306922c38246d75869efb771`. Cold credits complete, title natural EOF and confirmed START, then EXIT -> HELP -> BACK -> START while title is playing. Three PDM PARK/REUSE pairs; title early-stop drain 2/2 fade + 4/4 zero blocks; both intro prestarts ready, resident reset retains unpinned worker. Both Entrance starts ready before world present, flash HIT, 0 erases/writes, 67552 B pre-audio / 49640 B after audio, 48828/49084 B observed alive. All six completed Core0 tracks report zero DMA errors, overflow, short writes, SD wait misses, reserve empty; final gameplay track still running at capture end. User reports clean transition except expected silence while loading. L0/L1 loading playback remains deferred (1399/1669 ms presentation lifetimes), old intro worker and driver released before BSP; no continuous music during loading or crack-free intro-to-world/EXIT transport claim. SOUND OFF, touch-skipped credits, LOAD and flash MISS not exercised. P6 code frozen; documentation-only follow-up; CI and merge authorization remain separate.

## LEVEL-UP-UI P4b — final typography, normal CYD PASS (7 December 2026)

PR [#517](https://github.com/Kharn27/DoomRPG-RE/pull/517), [final physical evidence](MILESTONE_LEVEL_UP_UI_P4B_CYD_PASS.md). Tested embedded SHA `6c5d83ffe03bc9caa10baaab75fb5cf9933834a7`, esp-cyd-inverted; main base 7c53bc73f881f3c606e3b211c21d53e15886c5b2. User accepted final 12px stat/gain typography and explicitly authorized merge. P4 expanded three-by-two cards and health artwork, P4b centers 7x12 digits in same rectangles. One physical app-flash draw 89744 us, FNV db226c53, 30/30 bands, healthRows15/15, scratch5120 freed, rowScratch0, resident artwork RAM0, graphic asset SD opens/reads0, two RETAIN requests with no LCD writes. Native level 2->3 +7 XP; gains hp3/arm4/def1/str1/agi1/acc1; restored health37/37, armor15/27; continue logical81,107, world+HUD restored, no turn. Host compositor, assets and partition checks pass; push 47795176937 and PR 47795188472 green. Maximum reported application usage 1470281/1507328 B (37047 free) for runner builds; raw PAK headroom90112 B. Another header-invalid PAK rebuild on first load after upload despite unchanged P4b partition layout; cause not established, second load/cold reuse not witnessed in this log. No physical runner or negative outside-touch test claimed; positive normal acceptance and explicit merge authorization. No code change after test.

## LEVEL-UP-UI P3a — normal CYD visual/audio PASS (7 December 2026)

PR [#517](https://github.com/Kharn27/DoomRPG-RE/pull/517), [physical evidence](MILESTONE_LEVEL_UP_UI_P3A_CYD_PASS.md). Tested embedded SHA `497bf17d3d74f79f0d0832edaaab67231f9703e2`, esp-cyd-inverted, main base `7c53bc73f881f3c606e3b211c21d53e15886c5b2` includes PR #513. Native level 2->3 +7 XP; one app-flash physical draw 88613 us, 30/30 bands, 11/11 health rows, FNV 936899a1; two retained logical repaints with zero LCD writes/asset SD reads. P2a three physical draws totaled 1225166 us. User confirms no more microcuts. Scratch 5120 B freed; zero extra resident artwork RAM. CONTINUE accepted at logical 82,108, world/HUD restored without turn; no outside-button tap observed in this capture (host hit-boundary fixture passed). Core0 PDM second gameplay session through modal and close: zero overflow/DMA errors/short writes/SD wait misses/reserve empty. App partition enlarged 0x140000->0x170000, raw PAK moved 0x150000->0x180000 and reduced to 0x270000; one expected rebuild after layout migration, second load reuses verified PAK with zero writes/erases, 90112 B raw headroom. Normal inverted 1389141/1507328 B and inverted runner 1467373/1507328 B flash, CI push and PR jobs green. No physical runner/full regression claimed. Post-test change docs only; no merge authorization.

## MONSTER-ACTIVATION-LATENCY P2 — mixed clock epoch fix, CYD PASS (7 December 2026)

PR [#513](https://github.com/Kharn27/DoomRPG-RE/pull/513), issue #503, [evidence](MILESTONE_MONSTER_ACTIVATION_LATENCY_P1A_PENDING.md). Exact embedded normal firmware `b3dec06a5362f0ac2903b7ea31eeb82369dc3569`, esp-cyd-inverted; base main `5e1860d38c0309ad5a2512a3dd0ef14d3f7af739`. Audio SIGHT guard installs boot-relative millis()+350; attack now checks DoomRPG_GetTimeMS (same epoch), not engine-relative uptime. No change to combat cadence, RNG, saves, memory owners or audio mixing. Real CYD cold boot, full animated credits, SOUND ON, V11 slot04 Entrance: sprite322 guard 41937->42287, check42446, first pose42541 (604ms from sight, no extra hold); sprite279 cohort272/279 guard51135->51485, check51901, pose51973 (838ms including movement). Three completed attacks/commits, zero SIGHT-HOLD, normal input resumes, clean menu exit no save write. Core0 credits and gameplay zero overflow/DMA errors/short writes/SD wait misses/reserve empty; 13 gameplay mix clips remain separate audio work. Host clock/guard, F25/F27 source parity, original PAK witness, both normal firmware and runner builds green on push CI 47784274626; other jobs still running at documentation time. No physical runner or SOUND OFF paired capture in P2; prior P1c targeted runner PASS, historical FULL audio failure not waived. User explicitly authorizes urgent merge to unblock parallel branches. Post-test commit docs only.

## AUDIO-PDM P9c — normal CYD adaptive SAVE reserve acceptance (6 December 2026)

PR #515, exact normal inverted firmware `0f92f1e7747c0dc01cad805d1180e9c614429e0f`, main `5e1860d38c0309ad5a2512a3dd0ef14d3f7af739`, log `platformio-device-monitor-261206-212428.log`. User acoustic acceptance: « Impeccable !! Wow t'es un magicien !!! ». Push CI 47696874988 / PR CI 47696880087 SUCCESS. Two Junction V12 slot08 overwrites and reload succeed, both expanded 7680B sessions; Sector1 uses 3840B, credits stay 3840B. Four Core0 FINALs: 2848320 frames / 5934 TX, zero overflow/DMA errors/short writes/SD wait misses/reserve empties; maxGap46900us, worker min stack2020B. FAT final backup removal 158287/156727us, reserve 7->0 both, no effective reserve miss. Eleven mix clips in Sector1; cooperative title overflow1 and gapsOverReserve remain, distinct from Core0. Credits 134 frames, 614400 pixel bytes, all blocks released, EXEC exact, heap8 133044->132572. All four Core0 task/pin/file/gate handbacks complete; heap equality not asserted. No empty-slot or low-memory SAVE exercised, no all-map admission claim. [Detailed evidence and pending targeted runner gate](MILESTONE_AUDIO_PDM_P9C_ADAPTIVE_RESERVE_PENDING_CYD.md#physical-acceptance-6-december-2026). Preserve tested production code; AUDIO SD GATE1 and AUDIO NATIVE4 next before P9d. No merge authorization.

## AUDIO-PDM P9b0 — FULL99 three times CYD PASS (6 December 2026)

PR #515, exact runner `879b736490402fe0c3070ae14c442db96b2d5df6`, inverted, main 5e1860d38c0309ad5a2512a3dd0ef14d3f7af739. Log platformio-device-monitor-261206-202924.log: one POWERON_RESET, three FULL99 = 297/297 PASS, no FAIL/SKIP/UNSAFE. 293 exact root handbacks; cold SAVE -200B, LOAD UI -444B, route -28B, historical PDM -36B; root112904->112196, all 198 warm cases exact. Junction replay72960->72932->72932; context-held root111764->111736. 13 complete production sessions, 5740800 frames/11960 TX, 13 SFX5063 mixed, zero overflow/DMA/short writes/SD misses/reserve empties/clipping; maxGap28074us, min worker stack1892B. Runner min heap46976 largest36852 stack1452. Credits fixture 6/6 PASS (header/clock, not actual normal boot). Push CI 47690724726 and PR 47690730875 SUCCESS. No new normal/acoustic log, no all-map admission claim. Route choices pending; continue independent save latency improvement, preserving V12 atomicity. No merge authorization.


## AUDIO-PDM P9a5 — FULL97 twice CYD PASS (6 December 2026)

PR #515, exact runner `1c0ecf8ce4673a3dee0a1c88f13ba91c4fb21369`, inverted, log platformio-device-monitor-261206-194641.log. CI push 47672261695 and PR 47672269486 SUCCESS. One POWERON_RESET, FULL97 twice = 194/194 PASS, 0 FAIL/SKIP/UNSAFE. 190 exact root handbacks; cold SAVE -200B, LOAD UI -444B, production route -28B, historical PDM probe -36B; root112936->112228, all 97 second-run handbacks exact. Junction audio replay72992->72964->72964; context-held root111796->111768, all other route cleanup exact. Nine production 20s sessions, 3974400 frames/8280 TX, nine SFX5063 mixed, zero overflow/DMA/short/SD miss/reserve empty/clipping, maxGap27995us, worker stack2032B. Full heapMin47008 largestMin36852 stackMin1420. No new acoustic verdict from user, no claim of allocation origin, no all-map admission claim. Main has since advanced to credits-scroll integration; combined runner must be revalidated. No merge authorization.

## AUDIO-PDM P8f — delivered to main, CYD acoustic acceptance (6 December 2026)

PR [#508](https://github.com/Kharn27/DoomRPG-RE/pull/508) merged at `85ae0ac16c2f86da479253cb07af3ddd53525d6a`, exact tested tree of `989c613825172cc96dfc50f0cf40bc690f973db1`. Push 47649249386 and PR 47649255654 SUCCESS, historical SDL-F27 unchanged oracle PASS. [Physical evidence and remaining gates](MILESTONE_AUDIO_PDM_P8F_SECTOR2_ROUTE_PENDING_CYD.md#physical-p8f--delivery-acceptance). Normal inverted CYD: Junction slot08 V12 LOAD, real transition 9->3 (BSP4), Sector2 M_E2M2 PCM16/22050/250%, PRESTART125ms, combat, slot07 V12 SAVE, clean menu exit. Two Core0 FINALs total1652640 frames, zero overflow/DMA errors/short writes, three reserve misses (~65.31ms cumulative) around SAVE, 158 mix clips, min stack2012B; both complete owner handbacks. Axe crate sound accepted by user, not traced in this log. Title cooperative overflow1, combined FULL97 twice and historical AUDIO NATIVE failures remain outstanding; no full audio closure. Next branch `agent/esp32-audio-pdm-polish-p9` from actual merged main: retain guards and save transaction, baseline TNR before tuning; do not merge follow-up without authorization.

## CREDITS-SCROLL P1f — visual/audio CYD + CI PASS (6 December 2026)

PR [#516](https://github.com/Kharn27/DoomRPG-RE/pull/516), [final physical evidence](MILESTONE_CREDITS_SCROLL_P1_CYD_PASS.md), [SD contract](SD_BOOT_CREDITS.md). Exact clean firmware `59004d80eb0c389303cdd2410c6e943fdf12b63a`, base main `85ae0ac16c2f86da479253cb07af3ddd53525d6a`, env esp-cyd-inverted. User accepts visual/audio result and authorizes merge (« J'adore :) On va pouvoir fusionner »). Two cold boots: 4 x 320x240 RGB565 pages, four 3000ms holds and three ~2040ms vertical moves, 45–46 frames/move (~22.2 FPS), 136–137 total frames; 614400 pixel bytes read once per sequence; 17 cache blocks / 255 rows (5 word-only EXEC blocks), 15 rows prefetched per hold. M_DOOM PCM16 on existing Core0 PDM worker, 406560 submitted frames per boot, zero overflow/dmaErrors/shortWrites/sdWaitMiss/reserveEmpty/clipped, joined and SD gate OFF before engine startup. Heap8 133044 -> 23784 -> 132572 (472B residual difference, not established leak); EXEC 163428 -> 163428, ownedBlocks=0, largest8 at engine startup 86004. Normal title starts, stable idle >37 minutes, title route reports one overflow/gap over reserve (not a credits worker error; attribution unverified). Silent P1e visual PASS previously; original PAK fallback physically exercised on P1d; P1f touch/SOUND OFF/invalid BMP/gameplay launch and physical runner not exercised in final log. Push CI 47680997703 and PR CI 47681003550 SUCCESS on exact P1f. Final post-test changes documentation only; user-supplied BMP and seven WAV assets included, no claim of routing/validation for those seven tracks. No runtime ZIP or added persistent image cache.

## HELP-WEAPON-SWEEP — CYD visual PASS (6 December 2026)

PR [#436](https://github.com/Kharn27/DoomRPG-RE/pull/436), [physical evidence](MILESTONE_HELP_WEAPON_SWEEP_CYD_PASS.md). Contextual tested candidate `3c90d35e53916a1b868cd84b542aa33c3fc18b48` on main `8b35d7b7e14e041c0227014b030912ca502c4b83`. User visual acceptance: « C'est impeccable ». Current 17-page guide, WEAPON SELECT page 12 (scroll77), PAK 4x3 cache 144x60 / 17280 B, one 2px green border, 320ms nominal per slot, no new heap owner or presentation call. Serial confirms 12 forward page transitions through scroll84, Entrance BSP preview, 12 weapon slots (9 icons ready, 3 known missing familiars), packClosed=1, no player mutation, native X/back and identical menu FNV 92344142. Sampled HELP heap8 minimum 65372 B; post-back 72224 B. Music sound=ON but old ADPCM WAV absent on SD, unrelated to HELP; AUDIO-PDM PR #508 still separate. No reverse-page/re-entry or gameplay start in this capture; individual animation frames supported by user's visual acceptance, not Serial. CI push 47590962767 and PR 47590966597 pending at review. No firmware changes after test; no merge without explicit authorization.

## RES60-P92b — CYD geometry PASS, locomotion latency remains (7 December 2026)

Exact boot SHA `0c35edd35af820b50e73a8873cf791a3a97ae269`, push CI [47798768143](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47798768143) both jobs SUCCESS. Serial platformio-device-monitor-261207-141703.log, 108013 bytes, 1077 splitlines, SHA256 6779d22d91a4bb896f36b56cce314e61ba79a5a10e564f518fdfb9a50263b807. Six forward moves and nine turns, all 15 intermediate frames presented with gameplayStable=yes, no fallback. Two armor pickups, door275 four-frame committed open, activeCount=0 throughout, menu heap119036->119036 largest86004 exact; shapeData/mediaTexels NULL. 39 ray reports: 42581 actual vs 1078464 candidate-column pairs (96.05% rejected), raysUs median2125 range751..15653. First two forward world FNVs ff093d39/15333f39/eac65260/68067cdd exact. Prime raw8dad14a5/world3d3c7da5/weaponc883cc79/top40324299/bottom5cc21aa8/final1d25fbb0, LARGE-WARM180283us heap70824 largest53236. No standalone CASE/FULL1. Six move preview median202232us, nine rotate median213388us, 79 LCD presents median37019us, 39 HUD repaints 72 reads each. User still reports lag; do not claim UX PASS. Main verified 7fa63d798b3e1f1addfe59f13e2737d328e4a35f, defer sync for A/B. Audio silent.

## RES60-P91d — native animated HD rotations CYD PASS (7 December 2026)

Exact firmware `772444d3c0fa1aed165c0ebe2bc188a04d1863c4`, Serial `platformio-device-monitor-261207-101234.log`, 486746 bytes, 4865 splitlines, SHA256 `db156dcc1cdc50a0a89ed71717d9de9baf393faa2ccbabfeaf7f19632687b450`. Push CI [47699322415](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47699322415) both jobs SUCCESS, including P91a/b/c geometry/wall/plane/oriented raster UBSan. No PR-triggered run found at review.

Real active Entrance HD gameplay: 19 committed quarter-turns (6 left/13 right), 19 actual presented 45-degree midpoints (angles32/96/160/224: 4/5/6/4); 40 committed moves incl. event79 ENTER (35 forward incl. dialog/2 back/1 left strafe/2 right strafe), 43 presented move previews (37 axial+6 thirds); all 62 previews rendered=yes presented=1 gameplayStable=yes, zero camera fallback, no fail-closed or crash found. All rotate END report one logical commit, no monster turn; final cardinal frame and TURN committed. Rotate min/median/max 197943/232537/277298 us (mean233851), move 182770/206478/230573 us (mean206454). 80 WORLD/60 DIALOG queue records, 13 dialog closes, event79 opcode26 then 19 resume, 10 pickup commits, 2 monster combat COMMITs with kills220/264, XP6+7, final HP29/30 armor1/20. Audio silent. No standalone res60_prime CASE PASS or FULL1 captured: live four prime phases succeeded with exact raw8dad14a5/world3d3c7da5/weaponc883cc79/top40324299/bottom5cc21aa8/final1d25fbb0, LARGE-WARM183137us. One 55296B framebuffer, prime heap70824 largest53236, menu exact119036->119036 largest86004, shapeData/mediaTexels NULL. No optical parity or all-maps claim. Main checked `7c53bc73f881f3c606e3b211c21d53e15886c5b2`, intentionally not synchronized for isolated performance comparison; no merge. Next P92 exact CPU optimization, then repeat the same route.

## RES60-P90 — CYD translation previews + CI PASS (6 December 2026)

Tested exact `57f26f013eb801eb2dded1ef1e1e9ac8e471f0b3`, Serial `platformio-device-monitor-261206-211744.log`, 489812 bytes, 4821 splitlines, SHA256 ccfec85137d922dc3e02323e532388e813acb1f190e8feeb4cfaf9598734bce0. 42 committed moves (38 forward incl. one ENTER, 1 back, 3 right strafe), 45 real presented HD previews (39 midpoint +6 thirds), no move fallback, all gameplayStable=yes. 12 committed rotations, 12 expected rotation fallbacks; left strafe not sampled. Preview min/median/max 184252/205757/226812us incl. present; two-preview strafe totals 410488/401732/427616us before final frame. 76 WORLD /41 DIALOG queue entries, 8 closed dialogs, event79 opcode26 then 19 resume, 10 pickup transactions, 4 combat commits, 2 kills (220/264), 13 XP, final HP25/30 armor0/20. Prime 1/1 PASS, FNV1d25fbb0 unchanged, LARGE-WARM182796/182749us, heap70824 largest53236, exact menu heap119036->119036 largest86004, shapeData/mediaTexels NULL. No crash observed, no post-session FULL1, audio silent. CI [47668632142](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47668632142) SUCCESS both jobs, ELF isolation fixed. No optical parity claim. [P91a evidence](MILESTONE_RES60_P91A_ANGLE_GEOMETRY_PENDING_HOST.md); P91a geometry UBSan step SUCCESS on 47697500439. Main observed 5e1860d38c0309ad5a2512a3dd0ef14d3f7af739, no sync/merge.

## RES60-P89 — CYD touch admission and extended gameplay PASS (6 December 2026)

Tested `e87acac96fa7200fc8a0c69ea2b0d08acc4f81e3`, Serial `platformio-device-monitor-261206-163603.log`, 413419 bytes, 4061 splitlines, SHA256 f93e4e50a32d3fcd03674013d7b4de3569f8d5d1bf595a7432b2b8ec9db06025. 81 WORLD and 40 DIALOG admitted taps; zero TOUCHFEEDBACK SKIP, normal world feedback present path, no explicit visual observation supplied. 44 committed moves including event79 ENTER, seven turns, eight closed dialogs (five scripted and three standalone), five monster combat commits, three kills (220/264/179), XP5+7+6, final HP24/30 armor6/20. Exact root return heap119036->119036 largest86004, shapeData/mediaTexels NULL. Prime FNV1d25fbb0 LARGE-WARM184387us, heap70824 largest53236. 51 camera fallback, no FULL1 captured. Silent audio intent overflow 22 (backend=silent), not audio validation. CI 47667187966 host job SUCCESS; PlatformIO compiled native default and rootless inverted plus Classic profiles but final ELF isolation failed missing Classic ELF after switching PlatformIO project configuration. Do not equate build success with complete CI PASS.

## RES60-P88a — CYD dialog and real combat PASS (6 December 2026)

Tested `622d9bd167b0ccd312c46c0e205bf192a5621dfd`, Serial `platformio-device-monitor-261206-162323.log`, 368547 bytes, 3608 splitlines, SHA256 d0445237c0ec952d823c803c8bf072b3ef783e3448910b403793a67cd4954c39. Nine modal opens/closes (six scripted including event88, mandatory event79 opcode26 and four event60 pages/chains; three standalone). No dialog IO_FAILED. MOVE 770->738 committed, EV_NEXTSTATE resumes, 44 moves including ENTER, 17 turns, 11 resource commits. Monster activation sprite220/264, two retaliation commits HP30->27->23, two enemy death commits with XP5+7 and live loot. Exact menu cleanup heap119036->119036, largest86004, shapeData/mediaTexels NULL. Prime frame1d25fbb0, LARGE-WARM184876us, heap70824 largest53236. No FULL1 captured. 61 camera preview fallbacks, 84 touch-feedback skips, silent audio remain. Physical visual parity is not inferred from committed gameplay. Push CI 47596975921 failed native_nonworld_present_owner_host.py source regex (P87 first-world HD dispatch); earlier SDL-F18/F28 gates progressed. No merge.

## RES60-P86c — interactive navigation + real static pickups CYD and CI PASS (6 December 2026)

Tested `0d169c2800c19ee68d6e59a53ef7bb231c73455d`, Serial `platformio-device-monitor-261206-020253.log`, 68011 bytes, 734 splitlines, SHA256 f59d3f6b02f623baad1306843f54a0ff7f4d67d077e28d4e1c0554e2df9d3fc8. [Push CI 47583278164](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47583278164) SUCCESS (includes actual HD admission host oracle). Real-root PLAY HD: 27 semantic taps = 10 MOVE + 13 TURN + 3 wall collision refusals + MENU; two SELECT deferrals, no MOVE-DEFER or rollback. Route 904/872/840/839/838/839/840/872/904/872/840. Three real EVENT-NOOP: event90 line258 LOCKED twice and event87 line275 ALREADY_TARGET once. Armor pickup sprite99 at839 0->4 state548397a5 and sprite86 at838 4->8 state363261d1; hidden=1/2, revisits no duplicate, HUD armor8 persists until reset. MOVE 186572..220222us mean202168us, TURN190600..225554us mean204786us, physical present included. Prime large warm187072us (no present), heap74568 largest63476; MENU exact122780->122780, shapeData/mediaTexels NULL, no crash. One 55296B framebuffer. Scope only HD navigation, static resource contact and no-op events; not ACTIVE/ST_PLAYING, no SELECT/combat/modal/turn scheduling, no physical rollback injection, no full suite run in this capture. User explicitly requests ending manual flag-based progression and reconnecting normal gameplay. Do not extend parallel PLAY HD into a second game.

## RES60-P86b — CYD movement admission FAIL, exact culprit EV_CLOSELINE (6 December 2026)

Tested `3807e2def096c9773eb862c0c7d1c05eb5dff3b9`, Serial `platformio-device-monitor-261206-002958.log`, 40243 bytes, 453 splitlines, SHA256 8068b132e92767ea6018e15e1f391d11c27dcc855dd2d2b0fa6a99e657f17ee1. Push CI [47580263260](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47580263260) SUCCESS. PLAY HD real root prime succeeds, final1d25fbb0, heap74568 largest63476, LARGE-WARM181325us. 26 semantic taps: 6 TURN (cardinal fingerprints unchanged), 8 collision refusals, 12 identical EVENT-DEFER (tile904, event90, opcode16 EV_CLOSELINE, flags00000410), no MOVE or pickup. No MENU exit captured, so no new heap handback claim. Initial MAPLINESTATE open=0 locked=7; all lines closed, so single eligible CLOSELINE is semantically already-target or locked, not an actual door transition. P83a already exercised this exact MOVE via the public native dispatcher with event transaction quiet. P86b incorrectly rejected eligibility rather than effect. Next: admit validated single regular door semantic no-ops; native dispatcher still runs actual EXIT/ENTER, active door transitions and other effects remain deferred. No new profile, no main merge.

## RES60-P86a — real physical TURN / collision / exit CYD PASS; MOVE admission blocked (5 December 2026)

Tested `8d67d761b571b5442649c4f009e1ce478f01f09e`, Serial `platformio-device-monitor-261205-235719.log`, 70255 bytes, 739 splitlines, SHA256 a32fb92a39fcef4d0bbd7105e51bda780a1531f88380e389d639a43a8b22860c. [Push CI 47515961296](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47515961296) SUCCESS, including corrected Classic ARCH-RC8. FULL1 1/1 PASS, eight prime phases across regression and PLAY HD; 30 accepted semantic taps, 15 actual TURN commits in both directions, 8 collision refusals, 6 effect-admission refusals (all 904->872), 6 unsupported input deferrals, 0 MOVE commits, 17 LCD presents total. Four cardinal final FNVs repeat exactly: 64=1d25fbb0, 128=c2c25d65, 192=9b8c63c4, 0=2b32ae09. TURN total188338..231280us mean204251us includes LCD; prime warm197590..197594us. Prime sampled heap74568 largest63476 stack3804; interactive MENU NAV-END result2 idle1 exact1 heap122780->122780. No runtime failure or Classic fallback in log. Rootless P83a already exercised 904->872->904, but P86a refuses before commit; generic reason does not identify which guard. Do not mark full navigation PASS. Next: classify actual touch effects rather than all linked sprites, retain native filter and collision, give each admission failure a concrete reason. PR #364 remains draft; no new env, no main merge.

## RES60-P85b — real-root HD priming CYD PASS / CI correction pending (5 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P85 report](MILESTONE_RES60_P85_SESSION_PRIME_PENDING_CYD.md). Hardware SHA `a9994edf9eff7314a2927dee09c5a842cca26325`, Serial `platformio-device-monitor-261205-123505.log` (57589 bytes, 567 splitlines, SHA256 666134132890827ef0a7fa8fae5f03744b1de353af8b53e787d9cd0567cc9e52). One selected PRIME and two FULL1, 3/3 PASS, 0 FAIL/SKIP/UNSAFE, 12 ordered cache phases and exactly three LCD presents. Root retained throughout; heap 123188->123188 per case, sampled heapMin74976 largestMin63476 stackMin3756. Wall catalog borrowed 33 textures, epochs 2/4/6, copyBytes=0; raw8dad14a5 world3d3c7da5 weaponc883cc79 top40324299 bottom5cc21aa8 final1d25fbb0 (actual SD font) identical in all twelve compositions. Cold244042..244430us, small warm191459..191483us, learn191458..191508us, large warm191368..191383us, LCD36923..36932us; warm physical reads18, range hits177, cache owner18088B. No physical pack opens or validations during composition. Session HD_PRIMED, NOT_STARTED gameplay; no Classic frame or user input. Push CI [47513487609](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47513487609) failed ARCH-RC8 observer-before-resources mutation anchor after the new compile-guard; earlier SDL-F27/F28 passed. CI not accepted, PR stays draft and never merge into main. Next bounded integration: real touch plus native TURN/MOVE with exact rollback, retained flash/catalog. Same runner environment with source flag, no new profile.

## RES60-P84c — production flash/cache HD CYD + CI PASS (5 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P84 evidence](MILESTONE_RES60_P84_FLASH_CACHE_PENDING_CYD.md). Tested `1557862aa745cd5bde606af282187da561c26994`, main `54b9a05d6e71df8826cf6f5669539c637aa2fb37`. ENTRY twice + FULL53 55/55 PASS, zero FAIL/SKIP/UNSAFE, 63 presents, 12/12 cache phases, three native MOVE/CACHE/ENTRY witnesses. ENTRY 62820/62716/62728ms under 90000ms budget. Flash cold 209853..210220us, small warm173891..173947us, large learn173715..173791us, large warm173765..173801us; reads170/20/20/17, hits87/175/175/178, stores88/0/3/0. Exact source-aware fingerprints and PAK restore7ecd9ced; SD a.bmp final1d25fbb0 (specific tested asset). Owner18088B, allocation18104B, SD font4364B, minimum explicit font-live96944B, all cache and ENTRY handbacks exact. Runner heapMin119308 largestMin65524 stackMin1900; first save isolation -200B only. [Push CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47501127654) and [PR CI](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47501131158) SUCCESS. P84 complete; still rootless, no active session or real touch callback. P85 must bridge real session/render ownership without granting Classic 160x120 presentation paths an HD framebuffer. No merge to main.

## RES60-P83a — native full-frame MOVE CYD + push CI PASS (4 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P83 evidence](MILESTONE_RES60_P83_NATIVE_FULL_MOVE_PENDING_CYD.md). Tested `0dda7f7c4a43e1242d1a22012a9c2afab36f95a4`, branch base main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`, current main `54b9a05d6e71df8826cf6f5669539c637aa2fb37`. Inverted 192x144 runner ENTRY twice + FULL53 55/55 PASS, zero FAIL/SKIP/UNSAFE, 63 presents. Three identical native MOVE seq4 tile904/872/904 camera544,1776, panel160,66 canonical80,32, raw 8dad14a5/dbd82939/8dad14a5, world 3d3c7da5/15333f39/3d3c7da5, weapon world c883cc79/a374253d/c883cc79, full 7ecd9ced/94556239/7ecd9ced, HUD top40324299 bottomfad33665, exact owners lease1/0 negative4 present2. Move1268787..1271747us SD including LCD, ENTRY18299..18342ms. Heap143488->143288 (first save -200), ENTRY exact cleanup, min119316 largestMin65524 stackHWM2092. Push [CI 47294293396](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47294293396) SUCCESS, no PR run returned for this SHA. Rootless still; no live session, actual touch callback, pickup finalization or monster/crate dynamic projection. Reactor TILE 14/16 and Classic HELP visual check remain open.

## RES60-P82 — physical panel coordinate mapping CYD + CI PASS (3 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P82 evidence](MILESTONE_RES60_P82_PANEL_INPUT_PENDING_CYD.md). Tested `35c87dc65f490afd358026a7d66e85e78b87ab09`, main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. Inverted 192x144 runner ENTRY twice + FULL53 55/55 PASS, zero FAIL/SKIP/UNSAFE, 57 presents. Three identical hdInput=panel-mapped panel54,119 canonical26,59 zones13 samples28 negative7 busy1; P81 turn goldens exact, owners exact, two presents per turn, turn 675949..677280us. Heap 143488->143288 (first save -200), ENTRY clean exact, runner min119316 largestMin65524 stackHWM2204 (P81 2300). ENTRY 15205..15257ms. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47117443432) and [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47117471391) SUCCESS. Synthetic panel coordinates only, no physical gameplay callback or active session. Reactor TILE 14/16 and Classic HELP visual check remain open.

## RES60-P81 — native full-frame turn CYD PASS (3 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P81 evidence](MILESTONE_RES60_P81_NATIVE_FULL_TURN_PENDING_CYD.md). Tested `a62ed6fa32a4824880e7d946246a702b086f1097`, main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. Inverted 192x144 runner ENTRY twice + FULL53 55/55 PASS, zero FAIL/SKIP/UNSAFE, 57 presents. Three identical native turn witnesses seq3 angle64/128/64, raw 8dad14a5/4700f9f3/8dad14a5, world 3d3c7da5/e48151f3/3d3c7da5, weapon world c883cc79/f8121d4f/c883cc79, HUD bottom fad33665/6475d944/fad33665, top 40324299, full 7ecd9ced/990bf59e/7ecd9ced, owners exact, two presents. Turn 680535..680684us including LCD, SD backing. Heap 143488->143288, 54/55 exact CLEAN, first save -200, runner min119316 largestMin65524 stackHWM2300 (P80 2332). ENTRY 15471..15483ms. CI push47113701316 and PR47113710717 SUCCESS, including P80 history repair. Still rootless, not interactive gameplay. Reactor TILE 14/16 and Classic HELP visual check remain open.

## RES60-P80 — consumed-resource projection CYD PASS (3 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P80 evidence](MILESTONE_RES60_P80_RESOURCE_PROJECTION_PENDING_CYD.md). Tested `7b0212644079c62c3affc17bec38a67a3af71d7e`, main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`, inverted 192x144 runner. ENTRY twice + FULL53 55/55 PASS, zero FAIL/SKIP/UNSAFE, 51 presents. Three identical real sprite 99/type3/133 raster pixels witnesses: hidden 0/1/0, raw 8dad14a5/d22b3f57/8dad14a5, world 3d3c7da5/e0243a57/3d3c7da5, full 7ecd9ced/f92ebb33/7ecd9ced; HUD/owners exact, two native presents, one foreign identity rejection. Draws 15/14/15, pixels 5986/5853/5986, reads 115/109/115. Heap 143488->143288, 54/55 exact CLEAN, first save -200, runner min119316, historical min79268, largestMin65524, stackHWM2332 (P79 2908; monitor). Entry 13053ms each; compose 1455809..1456022us, present 38621..38637us. Actual hardware PASS; both CI 47109760498/47109772450 FAIL FIRE-VIS-P1 historical source inverse, separate repair required. Rootless consumed-checkpoint projection, not real pickup action/session. Reactor TILE 14/16 and Classic HELP visual check remain open.

## RES60-P79a — native HD frame publication CYD PASS (3 December 2026)

PR [#364](https://github.com/Kharn27/DoomRPG-RE/pull/364), [P79 evidence](MILESTONE_RES60_P79_NATIVE_FRAME_PUBLICATION_PENDING_CYD.md). Tested SHA `6bcaf4673b1d7ae98c040f51b1490af1e0af136b`, main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`, inverted 192x144 runner. ENTRY twice + FULL53 = 55/55 PASS, zero FAIL/SKIP/UNSAFE, 45 presents. Three native composition/publication witnesses exact: raw `8dad14a5`, world `3d3c7da5`, weapon world `c883cc79`, final `7ecd9ced`, compose-only zero present, one public present, two rejected calls, zero suppression, retained HUD/dirty/clear exact. Compose 1446135..1446386us, publish 1488293..1488305us, facade present 38604..38618us. Heap 143488->143288 (first save isolation -200 only), 54/55 exact CLEAN, runner min119316, historical min79268, largestMin65524, stackHWM2908. P79a actual Xtensa and hardware PASS; CI push47106870871/PR47106882329 in progress at review, no failure observed yet. Rootless only; active session, mutable sprite projection and physical HD input remain pending. Reactor TILE 14/16 and Classic HELP visual check remain open.

## SCRIPT + END-MISSION-STATS — combined delivery CYD + CI PASS (6 December 2026)

PR [#499](https://github.com/Kharn27/DoomRPG-RE/pull/499), including cleaned [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496) and merged PERF-UI #512. [Final physical evidence](MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md). Exact runner SHA `95154edb0dcaca3039dfba4d88202bfea6c09e09`, normal firmware contextual same candidate (no embedded SHA), main `b5ba77ff99155f4533a83b0d6ae4273f594960cb` unchanged, 109 ahead/0 behind at tested head. CI push 47583693419 and PR 47583699753 SUCCESS, both production/runner profiles, host, corpus and ELF isolation. One cold runner boot: 4+81+81=166/166 PASS, zero FAIL/SKIP/UNSAFE; all 42 modal subcases, 9 WAIT minima, 64 RGB/32 region/16 lease witnesses; heapMin47528 largestMin36852 stackMin1728; 164 exact heap handbacks, cold SAVE -200 B and LOAD UI -444 B only, second FULL exact. Normal slot01 V12 5604B exact restore, Entrance report 74 objects (68+6), 25/30 monsters, 4/6 secrets, XP169 credits22 elapsed670760ms, 29/29 assets 30/30 bands, source/paint/ack FNV2cf2818e, completion8000->8001, new loading art both maps. Junction real SELECT event1 tile558: HEALTH20->33/33 actual13, commit and two later dialog continuations, no UNSUPPORTED_RESUME. Clean menu exit saveWrite=no checkpoint=unchanged. STORE and full doctor cycle exercised by runner, not normal capture. Missing ADPCM assets, SFX-only, no native PDM claim. No new milestone or runtime modification. Final docs-only CI pending; merge only on explicit authorization.

## PERF-UI P1f — CYD validated ROM-backed LOAD/SAVE (6 December 2026)

PR [#512](https://github.com/Kharn27/DoomRPG-RE/pull/512), issue [#511](https://github.com/Kharn27/DoomRPG-RE/issues/511), [physical evidence](MILESTONE_PERF_UI_P1F_CYD_PASS.md). Tested exact combined SHA `847584f2248bf6170a279404955abb20a2364512`, independent firmware `b44604a18d35d876e1d67670ada1a3b34380d8f7`, CI 47580687577/47580679548 SUCCESS. Immutable 195120 B app flash artwork, CRC-verified build, bounded 8080/5760 B scratch, same regional/row CRC and paint. 2x8/8 runner, 64 RGB and 32 region SD-vs-ROM comparisons, 16 lease witnesses; normal 63/63 draws/pulses, no asset SD opens/read, no fallback, both modes four pages. LOAD full/region/pulse median118.396/77.845/12.542ms, SAVE121.873/70.442/12.135ms; 34 metadata HIT median33us; min draw heap40796 largest31732 stack1932. V11 slot09 Sector1 actual restore and two clean exits checkpoint unchanged; no save write, SOUND ON only. CI combined normal inverted flash1202601/1310720 B, static RAM99212 unchanged. User accepts fluid UI; residual gameplay-to-HUB microcuts (Entrance max gap464ms, Sector1 462ms) remain audio issue #508, no per-operation attribution. No partition/PAK changes, no audio runtime changes in independent branch. Separate combined branch never merge. Main sync based on `0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e`; no authorization to merge main.

## SCRIPT + END-MISSION-STATS — combined delivery gate (6 December 2026)

PR #499 integrates clean PR #496 (`9edd4da48b658162786c92a3b754f40041232cc8`) over stats FINAL-SYNC (`114f39c9755f2aab5c9009c9d7c2d98c40b9edfc`). Main baseline `b5ba77ff99155f4533a83b0d6ae4273f594960cb`. All validated production script and stats implementations retained; shared diagnostic runner unions 60 baseline + 13 script + 8 mission cases (81 FULL). Combined CI and physical acceptance pending; no merge into main. See `MILESTONE_SCRIPT_STATS_DELIVERY_SYNC.md`. This delivery gate supersedes the earlier separate integration plans below.

## END-MISSION-STATS P5 — fresh and V12 resume CYD PASS (5 December 2026)
[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P5_PENDING_CYD.md). Contextual firmware `8f350b95889fbdd188f7af88a5a8c548968c9dcb` (normal gameplay Serial has no binary SHA), CI 47504737744 SUCCESS. Serial 261205-111539: fresh Entrance -> Junction -> main menu, one POWERON, no crash. 72 committed pickup batches independently sum 68 BSP +6 dynamic =74, report exact; 25/30 monsters, 4/6 secrets, XP+169, credits22, 613505ms (10:13), 444 moves, full-level. V12 slot01 atomic SAVE 5604B before exit, BSP68 dynamicCode7, elapsed606070 moves436 baseline0 complete1; no LOAD in this capture. Event1 tile69 seq727, line459 regular door suffix, 4 frames, SHOWSTATS1. Physical DRAW PASS 29/29 assets 30/30 bands, 153600B, scratch5120 freed, 271413us. SOURCE/PAINT/ACK player FNV58c391d5 and completion8000 exact; outside tap rejected then one ACK, target9 completion8001, fresh full moves0 XP baseline=total169 credits22 displayed0, READY NULL, MENU-READY checkpoint unchanged. P5 fresh gameplay PASS; same-binary V12 resume with additional pickups next, genuine V11 if available; optical confirmation and music playback not proven. No merge.

Serial `platformio-device-monitor-261205-115820.log`, 337988 bytes, 2486 splitlines, SHA256 `5417a5b9c3845921043958bc1b8c8321778ecc3dac08d5677571882e0141adbd`; contextual same P5 binary 8f350b95889fbdd188f7af88a5a8c548968c9dcb, CI 47504737744 SUCCESS; prior docs CI 47509637012 SUCCESS. One POWERON, no panic/reset. Two exact V12 slot01 loads (main menu then in-game Junction), 5604B, player a7d19024, arena c3882516, consumed68, line c4e8bf57, monster67ebc586, topology68b47ff3, position8ee235dd, activationf04d10e6, drops7cb54451, full level and dynamic checkpoint provenance, completion restored 0000 each time. First real exit seq12: 620212ms/444 moves, 25/30, 4/6, 68+6=74, XP169 credits22. Second exit seq63: eight real committed BSP pickups increment 69..76, dynamic6 retained, 675121ms/482 moves, 27/30, 5/6, 76+6=82, XP186 credits32. Both SOURCE/PAINT/ACK FNVs stable (58c391d5 and b5e3dc80), completion8000 until ACK, each MARK once ->8001, TARGET9 fresh full moves0 baseline=total169/186, displayed0; both gameplay READY, final SYSEXIT MENU-READY resident empty saveWrite=no checkpoint unchanged. Both physical DRAW PASS 29/29 assets 30/30 bands, scratch5120 freed, 271454/271390us, largest53236/32756 before and after, theme1. ALIVE heap8 min51072. P5 production fresh+resume accepted; no new firmware required. Genuine V11 normal gameplay, other map exits and SHOWSTATS0 not witnessed in P5; V11/V12 unknown-upgrade preview and runner compatibility already witnessed P2d2-SYNC; SHOWSTATS0 collector fixture P4a. No forced downgrade, no claim of campaign-wide parity or optical pixel verification. Missing ADPCM music assets outside scope. Stale diagnostic strings `saveVersion=11` / `checkpoint=V11-native` do not identify serialized format (actual LOAD version12); cosmetic diagnostic debt only. In-game LOAD took 8522ms (not END MISSION); performance outside this US. No merge authorization; keep draft until final integration review.

## END-MISSION-STATS P4c — CYD PASS (5 December 2026)
[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4C_CYD_PASS.md). Firmware `93edf035b5af87f824688a8f5d155395ae1f77fc`, CI 47496568113 SUCCESS. Serial 261205-100345: 134/134 PASS (10+1+1+1+1+60+60), zero fail/skip/unsafe. Five real SELECT event71 tile657 from656 angle0, two EV_OPENLINE commands lines68/67, 1/6 and +5 XP once, exact open/lock FNV d2410829, expected script suppression, pose/ammo/credits/keys preserved, living player, settled turn/animation and empty input, immutable BSP. Real monster retaliation permitted. 132/134 exact heap handbacks, cold -200/-444 only, stable108260, sampled min59828 largest40948 stack1420. No production/save-format changes, no optical/audio claim. P5 actual end-mission transition remains pending; no merge.

## END-MISSION-STATS P4b — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4B_CYD_PASS.md). Firmware `da7d66583108c68edd4199d33c0df8f8fe5fd5d7`, CI 47431607855 SUCCESS. Serial 261204-225033: 130/130 PASS (10+1+1+59+59), zero fail/skip/unsafe. Four actual BSP command-base opens of secret line471/event10/command36/opcode15, 1/6, V12 5604 B atomic SAVE, deliberate dirty close to0/6, real LOAD and resume exact 120 B line overlay/FNV f442b4e1, 1/6 and 1/30 restored. 128/130 exact heap handbacks, cold -200/-444 only, stable109028 B, sampled min60596 largest40948 stack1612. Runner context costs 128 B relative to P4a; production unchanged. Full SELECT/XP interaction not yet covered by this test; no merge.

## END-MISSION-STATS P4a — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P4A_CYD_PASS.md). Exact firmware `a9b56ea44306f982dfa2497c4fc347f19685b2c3`, CI 47423389134 SUCCESS. Serial 261204-221710: 130/130 PASS (10+1+1+59+59), zero fail/skip/unsafe. Four exact real Entrance line-overlay fixtures: 6 BSP secret lines, witness39, ordinary0; counts 0/0/1/1/0/1/6 then exact rollback0, SHOWSTATS0 suppresses marks, locks/player/script/topology/BSP exact. Four actual monster kills and V12 reloads unchanged. 128/130 exact heap handbacks, cold -200/-444 only, stable109156 B, sampled min60724 largest40948 stack1724. No live secret interaction or nonzero secret checkpoint yet; P4b next; no merge.

## END-MISSION-STATS P3c1 — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3C1_CYD_PASS.md). Exact firmware `23a669d8eea7c1ed796af3ec0b94281b3a363fb1`, CI 47374185078 SUCCESS. 141/141 PASS (10+10+1+1+1+59+59), zero fail/skip/unsafe. Five real Entrance visibility fixtures (58 topology records restored exactly; 30 logical records unchanged), hidden/unlinked ALIVE remains 0/30, five real kills (three gib-hidden, two corpse), V12 5604 B reloads 1/30 with normalized corpse, all records/player/pose/script/BSP exact. 139/141 exact heap handbacks, cold -200/-444 only, stable109156 B, sampled min60724 largest40948 stack1612. P4 secret line semantics next; no audio/optical or special-death parity claim, no merge.

## END-MISSION-STATS P3b-R — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3B_CYD_PASS.md). Exact firmware `4cbb7cdcca0a033840694181f586626bc8a5dc2e`, CI 47352152494 SUCCESS. First cold direct monster case functional PASS / cleanup FAIL (-644 B >512). Same binary retest isolation first: 71/71 PASS (10+1+1+59), one rather than two full regressions; zero fail/skip/unsafe. Three real kills and atomic V12 5604 B checkpoint reloads (two ordinary gib-hidden deaths, one corpse), all 30 logical records byte-exact, dead1/30, player/pose/script/BSP exact. Cold costs -200 then -444, 69/71 exact handbacks, stable109156 B, sampled min60724 largest40948 stack1724. No guard change, no exact gib visual replay claim. P3c visibility/liveness distinction next; no merge.

## END-MISSION-STATS P3a — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P3A_CYD_PASS.md). Exact firmware `b58cc33a4a9f5e2548c047c2389616c3a8599369`, CI 47328389525 SUCCESS. 120/120 PASS (1+1+59+59), zero fail/skip/unsafe. Four actual Entrance pistol kills sprite89 tile263 from231 angle192, HP7/8/6/8 ->0, ammo8->7, logical and exit projection 0/30->1/30, stable after death animation, BSP/script exact, scoped RNG/sound restored. 118/120 exact heap handbacks, cold -200/-444 only, stable109684 B, sampled min61292 largest40948 stack1868. P3b checkpoint persistence next; no audio/optical validation or main merge.

## END-MISSION-STATS P2d2-SYNC — CYD PASS (4 December 2026)

[PR #499](https://github.com/Kharn27/DoomRPG-RE/pull/499), [evidence](MILESTONE_END_MISSION_STATS_P2D2_SYNC_CYD_PASS.md). Exact firmware `437b77b438eaba25ae1ea2d366adf9b894d6ecfe`, CI 47320025029 SUCCESS, 131/131 PASS, 15/15 real V11/V12 previews, 5604 B unchanged, four real BSP crate attacks/transforms and pickups, two full regressions. 129/131 exact heap handbacks, stable110196 B, sampled min61804 largest40948 stack1788. No audio/optical validation or user save IO. P3 monster/secret provenance next; no merge.

## GAME-COMPLETE-SCRIPT FINAL-SYNC — delivery scope, CI/CYD pending (6 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), issue [#484](https://github.com/Kharn27/DoomRPG-RE/issues/484), [integration protocol](MILESTONE_GAME_COMPLETE_SCRIPT_FINAL_SYNC.md). Main `0fd6223c761e9a7b76c37445e07d2ceedeeb4a2e`; historical script head `fb7dd0ae0f16b7a29eef2130599e55a64324a1ca`, physical modal baseline `9fdf264baa12e81363990f43ac6fb328feb758db` (193/193 on firmware f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c, CI 46993019317). Preserve all accepted script production and 63 runner cases plus 2 main LCD cases (FULL 65). Keep validated first-sight publication fix and main death-preview pump; separate later WAV route, lazy/direct-ring scratch, scripts_audio and audio_memory into archive/gc-script-audio-p2-20261203, no weakened audio thresholds or historical evidence. Corpus CI fetches the exact already supplied PAK at its pinned historical commit with SHA256 verification; PAK not in delivery tree. Historical report audio witnesses retained for archived captures. New integrated binary and CI not yet certified. Do not start new script milestone before delivery. No main merge in this operation.

## LOADING-UI P3a — CYD visual acceptance (5 December 2026)

PR [#510](https://github.com/Kharn27/DoomRPG-RE/pull/510), [P1–P3a evidence](MILESTONE_LOADING_UI_P1_PENDING_CYD.md). Contextual tested head `49cfd3889902e8184c1e04350154d97eb73483ce` (Serial has no firmware SHA), base main `54b9a05d6e71df8826cf6f5669539c637aa2fb37`. User accepts final appearance and authorizes merge. Two fresh Entrance sessions in CLASSIC/INFERNO, both real a.bmp glyphs 9x12 advance7, themed ENTERING and neutral destination, first-frame FNV 40126b8b/94ddcb19; two READY100 and RELEASE, 14 region updates all assetReads=0, final FNV 37ffac11. Two clean menu exits. SD art 40400 B, 320 B row, temporary 2000 B strip (2016 B observed heap delta), no extra framebuffer or font allocation. Two HEADROOM_OK, sampled ALIVE minimum heap8 50888 B. P3a CI 47510460834 both production profiles SUCCESS; remaining CI gates not yet confirmed at documentation time. Second loading elapsed 13460ms vs first 1411ms, long visible gap 11778ms unexplained, no causality assigned; performance follow-up separate. Missing music files/SFX-only; slot01 invalid CRC rejected, slot02 readable (no LOAD in this capture). Earlier P1/P2 map transitions and checkpoint evidence retained. PHOSPHORE, long labels and missing-asset fallback not witnessed on final hardware; host fixture covers fallback and bounds. No gameplay/audio changes.

## LOAD-SAVE-UI P3a — CYD visual acceptance (4 December 2026)

PR [#509](https://github.com/Kharn27/DoomRPG-RE/pull/509), [P3a evidence](MILESTONE_LOAD_SAVE_UI_P3A_CYD_PASS.md). Contextual tested head `bf3421556b4d7ecd531d284dbf3cf7fbb48fd6c6` (Serial has no firmware SHA), main `7f830b2fcc274e96eb8ae52878aa4c63ca30632a`. User accepts graphics and authorizes merge. One inverted-profile boot, 22/22 full draws (13 MAIN LOAD, 5 SYS SAVE, 4 SYS LOAD), 8/8 pulses, all four pages, no graphics fallback. Slot10 Entrance V11 5604 B atomic SAVE, elapsed29050ms complete=1; two exact HUD/player restores, selector BACK to MAIN and SYS, clean exit without additional write. Scratch5760 B, sampled min heap8 41572 B. Missing music files, SFX-only 968426 frames zero underruns/recoveries. No actual LOAD in final capture (P2 slot10 restore evidence retained). V10/V11 duration replaces duplicate map name in right panel; no image changes after P3. P3a CI 47243536764 failed frozen HELP history include relocation, exact inverse fix `256d7aea7319677dbba3e995571e90a88f79077f` test-only; final CI pending. No claim of musical streaming or exhaustive save compatibility validation.

## UAC SD P3d — player death graphics and truthful cause CYD PASS (3 December 2026)

PR [#502](https://github.com/Kharn27/DoomRPG-RE/pull/502), [P3d final evidence](MILESTONE_UAC_SD_P3D_CYD_PASS.md). Contextual tested head `d5692b9cd5819ba803a9d688c2c46bfd066da167` (no binary SHA in Serial), main `061b1a410a5bcc3a1854bb8dd96108313189a28f`, PR CI 47098161566 SUCCESS. Sector 1, alternate-panel inversion off, one boot, two confirmed PHANTOM lethal hits and one barrel lethal hit, three art-four presentations PASS (30/30 bands, 153600 B, one open/30 reads, 5120 B scratch freed, 120 B CRC, 222053..226122 us). Heap8 48260->43124->52624 every draw; largest8 minimum 24564. Two RETRY fresh-map routes restore HP40/40; MAIN exits clean, checkpoint unchanged. Three gameplay music sessions zero underruns/recoveries. Earlier end-mission SD migration and death graphic acceptance retained. User accepts fusion; follow-ups [#505](https://github.com/Kharn27/DoomRPG-RE/issues/505) Junction route and [#506](https://github.com/Kharn27/DoomRPG-RE/issues/506) items-used provenance remain open; LOAD not exercised in final capture. No all-map or exhaustive cause parity claim. Final docs-only commit CI pending.

## PERF-LCD-REGION P9 — final production gameplay CYD PASS (3 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P9 final evidence](MILESTONE_PERF_LCD_REGION_P9_CYD_PASS.md). Tested production profile esp-cyd-inverted, contextual branch HEAD `20c7a0dd7ffb6f2c07d0ff495771a2b0cddbc752` (no boot SHA printed); main verified `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. P8 docs-only CI push46994573666 / PR46994582254 SUCCESS. Fresh Entrance, one boot, clean exit without checkpoint write. 3511 real eligible presents, 3257 partial/254 full, 3 rollovers, 36 invalidations, 149 consistent reports, 461278720 B sent / 78010880 B saved (14.4655%), mean total30.142ms, state2356B, sampled heap8 min41808 largest22516 stack1676. 286/286 nonempty monster turns, 68/68 pickup lifetimes, 30/30 dialogs, 239 SFX accepted, 34716959 gameplay IRQ0 frames zero underrun/recovery/gapsOver90us; max publish491ms. User reports good gameplay with latency on monster reveal; five SIGHT-HOLD guardMs350 witnesses, followed by attack wait/animation in first example; not a measured end-to-end delay or established LCD regression. Keep transport frozen; separate activation latency, visibility and pickup cadence TNR investigations. P9 PASS in exercised scope, final docs-only CI pending and explicit merge authorization required. No claim of complete optical parity, level completion or all maps.

## PERF-LCD-REGION P8 — real Automap ownership CYD + CI PASS (3 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P8 evidence and P9 final validation gate](MILESTONE_PERF_LCD_REGION_P8_CYD_PASS.md). Tested SHA `e51172749082ebe02314d0d2a77d6ee32293f1a4`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`. CI push46988940078 / PR46988950405 SUCCESS. One inverted boot, 1+52+52=105/105 PASS, zero FAIL/SKIP/UNSAFE. Three real Junction Automap owner round-trips: cache invalid, world queue rejected, one non-periodic full return then partial, exact player/pose/immutable runtime, empty queue. Two endurance runs 2310 presents, 302236160 B transmitted / 52579840 B saved (14.819%, excludes independent write); 2/2 rollover/recovery. State2356 B, 104 exact heap handbacks and one known first SD -200 B, eleven lazy-owner +7024 B, final113472 B; sampled min65080 largest40948 stack2124. No physical audio service, optical/GRAM readback, user checkpoint or exhaustive dynamic parity claim. Production transport P6 unchanged by P8. P9 is the final real gameplay acceptance gate, no new LCD code/adapter required on present evidence. Pickup cadence and monster visibility remain separate open TNR investigations; do not mark either fixed. No merge authorization.

## PERF-LCD-REGION P7 — automated endurance CYD + CI PASS (2 December 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P7 evidence](MILESTONE_PERF_LCD_REGION_P7_CYD_PASS.md). Tested SHA `37f48441a29162f5c8ccdc46db27c09b29fc9129`, main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`, sync `f674c609bc4668af450e4ea85769596f8918ed8b`. CI push46976827694 / PR46976840270 SUCCESS. One inverted boot, 1+51+51=103/103 PASS, zero FAIL/SKIP/UNSAFE. Three real 1155-present runs in Junction, 3465 frames, 3/3 rollover/invalidation/full recovery/partial resume. 451970560 B transmitted / 80253440 B saved (15.079%, excludes independent region write), 20/19/19 cached rows, batch1 mean29.199/29.480/29.480ms. 102 exact heap handbacks, one known first SD -200 B, nine lazy-owner +7024 B, final114016 B; sampled min65624 largest40948 stack2060. No user checkpoint, no physical audio service, no GRAM readback or dynamic visual parity claim. P6 manual evidence remains valid in scope. Next: bounded dynamic LCD owner/automap round-trip TNR, then final real gameplay; visibility and pickup cadence separate investigations. No merge authorization.

## PERF-LCD-REGION P5b — CYD rollback transport PASS (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P5b](MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md). Candidat contextuel `7c5795ee1bad1d25810b62636dab56e2ce3976c3`, CI push46868602528 / PR46868613412 SUCCESS. Sector1 slot05 -> menu, 590 présentations, 549 partielles/41 complètes, 37 forcées, 77765120 B transmis / 12858880 B économisés (14,189%), 1871 fenêtres, cache11288/topRows6996/topSkipped6110, 5 invalidations. Plan271us, commit92us, LCD29748us, total30296us, état2352B, heap8 min48428 largest min30708 HWM1740. 51/51 tours, 7/7 PICKUPMINI START/END, 51 SFX sans rejet/drop, IRQ0 2692563 frames sans underrun/recovery/gapOver90us; publication max547ms, 2 gapsOver500ms (sans underrun). READY NULL, MAPFLASH REUSE, HUB et sortie menu propre. LCDREG4 seul, aucun LAMP5/LCDREG5. Confirmation visuelle clignotement non explicitement donnée; ne pas prétendre PASS visuel. P6: dissocier la limite de télémétrie 1024 de l'autorité du cache, maintenir politique P4 et invariants physiques à l'identique, lots de mesures bornés. Lampe HUD et pickup strictement indépendants et inchangés.

---

## PERF-LCD-REGION P5 — CYD visual REJECTED / P5b exact P4 rollback (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P5](MILESTONE_PERF_LCD_REGION_P5_PENDING_CYD.md). Candidat contextuel `5521da2b714394bfa224cf3444ad5947972335d0`. Sector1 slot05 -> menu: 198 présentations, 185 partielles/13 complètes, 13 forcées, 25898240 B transmis / 4514560 B économisés (14,844%), 383 fenêtres, topRows2574/topSkipped2243, cache3960 lignes cumulées; plan302us, commit88us, LCD29510us, total30134us, état2364B, heap8 min48452 largest30708 HWM1916. 8/8 tours, 6/6 pickup START/END (ne prouvent pas les phases visibles), 5 paires LAMP5 deferred, 17 SFX sans rejet/drop, 725055 frames audio gameplay sans underrun/recovery/gapOver90us, retour menu propre. Utilisateur: « l'objet rammassé ne clignote plus », préfère carré rouge dans HUD supérieur. Rejet fonctionnel/esthétique; aucun gain mesuré vs P4 (parcours non appariés). CI P5 push46863931130 / PR46863944092 FAILURE, étape push themed Doom a.bmp LOADING title and fallback; cause non établie. P5b restaure l'intégralité des blobs non documentaires de P4 (parent docs-only `89b391859289fcfdbdef3c8398e8e6d44536deea`): lampe (152,2), pickup indépendant, pool 32 candidats/20 slots, y0..7 toujours transmis. Aucun prototype résiduel, aucun changement main/RES60. Nouveau test visuel ciblé, CI et CYD P5b à confirmer. Ne pas réintroduire la mutualisation; poursuivre éventuellement avec transport seulement après restauration validée.

---

## PERF-LCD-REGION P4 — CYD transport PASS (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P4](MILESTONE_PERF_LCD_REGION_P4_PENDING_CYD.md). Candidat contextuel `92c4e6e53690d47654a8eaede45574955c14781a`, CI push46857209181 / PR46857221441 SUCCESS. Sector1 slot05 -> menu, 750 présentations (rapport final sur invalidation, cap non atteint), 703 partielles/47 complètes, 47 forcées, 97726720 B transmis / 17473280 économisés (15,168%), 2155 fenêtres, topRows8990/topSkipped8050, cache14974 lignes cumulées; plan284us, commit60us, LCD29416us, total29952us. Etat2352B, heap8 min48468 largest30708 HWM1708; 44/44 tours, 6/6 PICKUPMINI, 37 SFX sans rejet/drop, IRQ0 1960287 frames sans underrun/recovery/gapOver90us, max publication500ms, 1 MAPFLASH REUSE, READY NULL, sortie menu propre. Carré rouge toujours en haut confirmé (attendu); aucune validation visuelle exhaustive, fin mission/rotation physique non exercées. Comparaisons non appariées. P5: déplacer lampe dans viewport avec priorité pickup et ouvrir les 40 lignes HUD au même budget de 20 slots. Draft conservée.

---

## PERF-LCD-REGION P3 — CYD measurement PASS / codec REJECTED (2 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P3](MILESTONE_PERF_LCD_REGION_P3_PENDING_CYD.md). Candidat contextuel `0e1a5e5a1b1fc6008daf035927498243cde2b450`, CI push46743107467 / PR46743123589 SUCCESS. 1024 échantillons, 944 partiels/80 complets, 64 forcés, 147932160 B transmis/9354240 économisés (5,947%), 2063 fenêtres, 7931 lignes cache, 7308 omises, **blockRows=0** sur toute observation. Plan134us, commit1336us (P2 316us), LCD32513us, total34150us; partiels33973us/complets36237us non appariés. Codec local rejeté: aucune couverture supplémentaire attribuable, coût CPU élevé. Heap8 LCD min46884 largest29684 HWM1596, ALIVE min46884; quatre sessions IRQ0 3644162 frames, 100 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publication483ms; 108 BEGIN/COMPLETE avant Junction, 3 BEGIN actifs=0 sans COMPLETE explicite à Junction (ne pas présenter comme 111/111). 4 READY NULL, 5 REUSE, 3 sorties menu, UAC end mission DRAW PASS 72953us après cap, pas de preuve de rétention pendant cette transition. Pas de confirmation visuelle explicite ni rotation physique. P4: retirer codec P3, partager budget exact entre HUD haut/bas, exclure lignes lamp, réduire retries des lignes non représentables. Draft conservée.

---

## PERF-LCD-REGION P2 — CYD transport measurement PASS, visual acceptance pending (1 décembre 2026)

[PR #498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [P2 preuve](MILESTONE_PERF_LCD_REGION_P2_PENDING_CYD.md). Candidat contextuel `f3f571c92a3ffffe504a88fa369c8ace2db7e105`; CI push 46670178924 / PR 46670195117 SUCCESS. 1024 échantillons (cap), 952 partiels/72 complets, 64 forcés, 148528640 B transmis/8757760 B économisés (5,568%), 2326 fenêtres, 6842 lignes omises, 7361 lignes représentables cumulées (7,188/20). Plan133us, commit316us, LCD32675us, total33300us; cohortes partielles33154us/completes35236us non appariées. Cache2244B/état2304B, 2 invalidations comptées avant cap; heap8 échantillonné46988/largest30708/HWM1516B, ALIVE min45872. Entrance puis Sector1 slot05, 59/59 tours non vides (11 vides), 152 SFX sans rejet/drop, IRQ0 18938206 frames sans underrun/recovery, max publication449ms, MAPFLASH HIT/NULL, sortie menu propre. Pas de confirmation visuelle explicite, rotation/fin mission non exercées, observations après cap non attribuables à la rétention. P3 expérimental: améliorer couverture exacte à budget quasi constant; aucune autorité hash, aucun changement gameplay/RES60/DMA. Draft conservée.

---

## PERF-LCD-REGION P1 — CYD + CI observation PASS (1 décembre 2026)

PR [#498](https://github.com/Kharn27/DoomRPG-RE/pull/498), [preuve P1](MILESTONE_PERF_LCD_REGION_P1_PENDING_CYD.md). Candidat contextuel `39b08dbb68ab53f8400bb1a8088997ed55097769`, CI push 46661782280 / PR 46661795283 SUCCESS. Sector1 slot05 -> menu, 732 full gameplay (547 all known), 112435200 B réels; hypothèse lignes 84014080 B (74,72%), bandes45696000 B (40,64%), bas stable apparent700/732. Moyenne scan736us max830us, LCD34520us, total35393us, état636B, heap8 min50132 largest34804 HWM1724B. 39/39 tours, 86/86 continuations, 42 SFX zéro drop/rejet, IRQ0 2715622 frames zéro underrun/recovery/gapOver90us, un gap publication523ms; NULL, MAPFLASH HIT, retour menu sans save. Automap/hub/dialog exercés, fin mission/rotation non exercées. Aucune économie réalisée ni identité physique prouvée par hash. P2 autorisé expérimentalement: uniquement bas HUD avec comparaison RGB565 exacte, fallback complet, invalider tous propriétaires incertains; aucune nouvelle autorité de suppression de rendu. PR reste Draft.

---

## RES60-P78 — native weapon CYD PASS, CI history repair pending (3 December 2026)
[Evidence](MILESTONE_RES60_P78_NATIVE_WEAPON_PENDING_CYD.md). Firmware `3818402622966f81316c1544f5e4a2b652803f59`, log `platformio-device-monitor-261203-130810.log` (178449 B, 1675 splitlines, SHA256 `dfbdc287d1ded0a3fa3bd8e3e5b9274f69d93fbcf8390b7479c113f0e4f4146c`). Inverted 192x144, 2 ENTRY + FULL53: 55/55 PASS, zero FAIL/SKIP/UNSAFE, 45 presents. Three identical native weapon witnesses logical242 actual610 anchor48,22 pixels213 reads10/0 worldc883cc79 frame7ecd9ced, HUD exact, two rejected admissions, PAK closed, weaponIdle=1, lazy workspace2644 B. P74/P76/P77 goldens unchanged. All ENTRY handbacks exact; 54/55 CLEAN exact, first save slot -200 B only; heap143608->143408, runner min119436, historical79388 (-2064 vs P77), boundary largest65524, stack2892. ENTRY standalone 8541ms each (multiple renders), not a live latency benchmark. Push47101264920 / PR47101279579 FAILURE at SDL-F18 historical C blob check; firmware compiled/flashed on CYD but CI build gate not reached. Repair exact P78 inverse in test-only history, no historical hash change. Main `061b1a410a5bcc3a1854bb8dd96108313189a28f`, zero behind; no session activation; Reactor TILE 14/16 and Classic HELP visual remain open.

## RES60-P77 — retained HUD CYD and double CI PASS (3 December 2026)
[Evidence](MILESTONE_RES60_P77_HUD_OWNER_PENDING_CYD.md). Firmware `a8c91365d29f7942fbbd4e22dba49bf840c75288`, inverted 192x144, log `platformio-device-monitor-261203-124854.log` (172429 B, 1620 lines, SHA256 `98bcdd03d1f0f2807268b2baba408f0e32d2d2b4365ca410cf47483921326043`). Two ENTRY + FULL53: 55/55 PASS, zero FAIL/SKIP/UNSAFE, 39 presents. Three identical P77 witnesses `hudOwner=retained hudPaint=consumed hudRepaint=exact hudOwnerNegative=2`; P74 and P76 frozen goldens exact, HUD reads72, PAK closed. All ENTRY heap handbacks exact; 54/55 CLEAN exact, first save slot -200 B only. Heap143608->143408, runner min119436, historical min81452, boundary largest65524, stack2956. CI push47097466803 / PR47097478819 SUCCESS (PlatformIO esp32-cyd job). Main `061b1a410a5bcc3a1854bb8dd96108313189a28f`, HD zero behind. No live session, no gameplay activation; Reactor static TILE 14/16 and Classic HELP visual check remain open. Next P78 actual native weapon overlay, preserving P74/P76/P77 goldens.

## RES60-P76 — base HUD HD CYD 109/109 and CI PASS (3 December 2026)

[Evidence](MILESTONE_RES60_P76_BASE_HUD_PENDING_CYD.md), firmware `1a94ba65694e2de279bb138377ebde04501bf549`, push47074604500 / PR47074614873 SUCCESS. Three ENTRY-only plus two FULL53, 109/109, 66 presents, five identical base HUD witnesses world3d3c7da5 unchanged, top40324299 bottomfad33665 frame23cbc781, 72 reads, dirty pending, PAK closed. Old P74 frame sequence and door witnesses unchanged. 108/109 exact CLEAN, only first save slot -200 B. Heap143608->143408, runner min119236 (second full after save retention), historical81440, largest65524, stack3084. P75 history repair validated by P76 CI; Classic HELP visual check still open. No gameplay/session activation. Next sync main (LCD region P9), freeze P76 HUD hashes and progress towards native HD gameplay composition.

## RES60-P75 — HD CYD 55/55 PASS, +21292 B heap; CI history repair confirmed by P76 (3 December 2026)

[Evidence](MILESTONE_RES60_P75_HELP_LIFETIME_PENDING_CYD.md), firmware `a1141181890775fd1fadbc8e53eeb17d79ec47c5`. Two entry-only 1/1 plus full53/53, 33 presents, exact three entry frame sequences, four door triples, resident pair, 54/55 exact CLEAN (only first save slot -200 B). Heap143608->143408 (+21292 vs P74b), runner min119436, historical min81452, boundary largest65524, stack3212. Push46995657013 / PR46995665818 FAILED at SDL-F17 historical pre-blob reconstruction; firmware compiled/flashed on CYD, CI build/ELF gate not reached. Repair exact inverse of P75 in shared history helper without altering historic hashes or firmware. Classic HELP navigation physical validation remains open; HD runner never activates HELP or session. Main unchanged.

## RES60-P74b — CYD 55/55 PASS, exact crate handback, static DRAM attribution (3 December 2026)

[Evidence](MILESTONE_RES60_P74B_RAM_ATTRIBUTION_PENDING_CYD.md), firmware `3c71aaeabc3592eb02860e22fe4e7b50561f525f`, push 46989885026 / PR 46989893581 SUCCESS. Two entry-only plus full53, 33 presents, exact P74 goldens and all three crateIdle=1/entry heap handbacks. 54/55 exact CLEAN, only first save slot -200 B. Heap122316->122116, runner min98144, historical min79436, largest57332, stack3180. CI ELF static DRAM33184->87316 (+54132); HELP miniatures alone 21376 B (weapon17280, HUD4096), directionCueSnapshot3120, workspace2690, feedback2584, state2420, material2084, decoded2041, viewportBorderSnapshot1888. P74b accepted; static DRAM recovery remains open. Next P75: HELP-only miniatures owned by HELP lifetime, lazy/fail-closed, unchanged raster; no session activation. Main unchanged.

## RES60-P74 — real native entry/dispatch CYD 55/55 PASS; RAM regression OPEN (2 December 2026)

[Evidence](MILESTONE_RES60_P74_ENTRY_DISPATCH_PENDING_CYD.md), firmware `9f96a7656090a2a6ea72bbafe7d2712130d6498a`, push 46978332348 / PR 46978347549 SUCCESS. Two entry-only 1/1 plus full 53/53, 33 presents, three exact five-frame sequences `8dad14a5/4700f9f3/8dad14a5/dbd82939/8dad14a5`, six rollback operations, four historical door witnesses exact. No FAIL/SKIP/UNSAFE. Four spawn obligations genuinely settled; no session activation/finalized turn. Heap initial122324 final121832, first crate lazy owner retention292 B, first save slot200 B, 53/55 exact boundaries. Runner min97860, historical min79444, boundary largest57332, stack3180. P73 initial176384: -54060 B; CI HD static RAM33184->87308 (+54124), flash459649->864345 (+404696), linked gameplay dependency graph, detailed attribution pending. P74 functionally accepted, RAM gate not accepted; P74b must release crate owner and audit ELF symbols before session expansion. Main unchanged; Reactor TILE 14/16 limitation unchanged.

## RES60-P73 — CYD resident/player 55/55 PASS, double CI SUCCESS (2 December 2026)

[Evidence](MILESTONE_RES60_P73_RESIDENT_PLAYER_PENDING_CYD.md), firmware `d212dc545df4d835fcb7960dd8d75eb1c07cc52e`, push 46973730876 and PR 46973751662 SUCCESS. Inverted CYD, three resident-only 1/1 plus full 52/52: 55 PASS, zero FAIL/SKIP/UNSAFE, 24 presents, four exact historical door triples and eight resident HD frames `8dad14a5` at canonical Entrance tile904/camera544,1840, immutable arena `c3882516`. Four exact resident handbacks; 54/55 exact heap boundaries, first save slot -200 B only; 176384→176184 B, runner min152212 B, renderer historical min133624 B, boundary largest110580 B, stack3308 B. Rootless runtime-only, four pending spawn obligations, immutable sprites, no session or gameplay. SD sprite phase ~987 ms, not a flash gameplay benchmark. Reactor static parent 14/16 limitation unchanged. Next: actual fresh-entry/dispatch composition boundary, then real coordinator HD session; no fake activation. PR #364 remains draft; main unchanged.

## RES60-P72 — CYD HD runner 110/110 PASS, double CI SUCCESS (2 December 2026)

[Evidence](MILESTONE_RES60_P72_SHARED_RUNNER_PENDING_CYD.md), tested firmware `ce194a64e95548e5b016a994f1dbd9db1ee85281`, CI 46963944944/46963957445 SUCCESS. Inverted CYD, two door-only 4/4 and two full 51/51, total 110 PASS, 0 FAIL/SKIP/UNSAFE, 64 presented frames, 16 exact frozen door triples. Single framebuffer 55296 B and scratch 6144 B. Boundary heap 176960→176760 (one 200 B delta first save isolation slot, stable thereafter), renderer historical minimum 136332 B, sampled runner min 152588 B, largest boundary 110580 B, stack HWM 3324. Rootless runtime-only; no live HD gameplay, no static Reactor parent coverage promotion. Next: borrow the actual resident lifecycle arena and canonical player camera without transferring ownership; prove exact handback before session integration. Main `1a9779c73c9fd1a2e012ab642ad27a0f7db89f29`, PR #364 remains draft.

## CYD-TEST-RUNNER P6a — socle commun accepté (2 décembre 2026)

PR [#501](https://github.com/Kharn27/DoomRPG-RE/pull/501), issue [#500](https://github.com/Kharn27/DoomRPG-RE/issues/500), [contrat d'intégration](CYD_TEST_RUNNER.md), [preuve P6/P6a](MILESTONE_CYD_TEST_RUNNER_P6_PENDING_CYD.md). P6 inverted `98bc1e05b88ac33850693f418978643ebc4e061f` 101/101, P6a normal `b30404be88a9f0e0a9dcb7fc27c2534ed45f1f13` 100/100, même classic CYD à dalle alternate (couleurs normal inversées attendues). 50 cas enregistrés: catalogue13, runtime13, rollback11, save isolation10, session2, rotation1. 0 FAIL/SKIP/UNSAFE; heap stabilisé116912, min68520, largest53236, stack min2124 normal/2176 inverted, restitution lazy owners7024 B exacte, zéro écritures MAPFLASH sur captures finales. CI push46917381457/PR46917411100 SUCCESS; ELF production exclut le runner, +48 B flash uniquement correction BSP sans chaînes, 0 B RAM/flash runner vs main corrigé. Socle opt-in, pas de régression exhaustive du jeu. Adapters #364/#496 après merge autorisé/rebase séparé; RNG, audio, modal, transitions, checkpoint valide et audit bytewise sauvegardes encore hors preuve. #500 reste ouverte. Aucun code post-test.

## RES60-P70 — CYD settled doors 4/4 PASS, static TILE partial, CI FAIL (2 December 2026)

[Evidence](MILESTONE_RES60_P70_SETTLED_DOORS_PENDING_CYD.md): contextual candidate 6bf3bb572da4624408e9dfe0f645f5ee8fe6613b; 1632 3D frames, 1633 presents, 13/13 maps, 14/14 frozen parent goldens; dynamic true EV_OPENLINE on four maps exact depth/frame rollback and 120–170 B owner restitution, heap min82968 largest57332 Entrance105732/bff71bd5. Reactor 510/560 blocked sampled rays, 28/27 regular door rays, adjacent block flags2; static parent14/16 and SWEEP-REJECT retained. No final menu return in capture. CI46917875373/46917906604 FAILURE RC19 source-count guard (P43 corrected PASS); preserve exact historical inverse. Main now 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29 (#501 merged); proposed sync and shared runner adoption before next gameplay milestone; no new runtime code in this documentation commit.

## RES60-P69 — double CI SUCCESS, CYD partial PASS (2 December 2026)

[Evidence](MILESTONE_RES60_P69_TILE_RAY_WITNESSES_PENDING_CYD.md): 1620 3D frames; historical and 14/14 P68 goldens exact, ALL-MAPS-PASS 13/13. Reactor index155/156 clear220 blocked804 projected205/219 occluded205/219 openOnly0 qualified0 selected0. PARENT-SWEEP-FAIL parents14/16 maps3/4 prior1 entranceExact1. No raster failure demonstrated, sampled occlusion not exhaustive invisibility. Heap8 min82968 largest57332 Entrance105732, Entrance bff71bd5 MENU20b23b34 restored; CI46897251517/46897263709 SUCCESS. Next settled native line-state bridge plus Reactor source-blocker audit, no fake static pass. Gameplay/audio NOT_STARTED.

## RES60-P68 — double CI SUCCESS, CYD partial PASS (2 December 2026)

[Evidence](MILESTONE_RES60_P68_TILE_WITNESSES_PENDING_CYD.md): 1620 presented frames, historical goldens and 13/13 baseline PASS; 14/16 individual TILE parent on/off/on proofs, all 14 first candidate and 12288 target pixels each. Sector2 4/4, Sector7 8/8, Destroyed 2/2; Reactor index155 attempted0/0, index156 attempted1/1 (camera1040,608 angle0, admitted0). All four generic repeats exact/released, TILE-SWEEP-FAIL maps3/4, PARENT-SWEEP-FAIL parents14/16 prior1 entranceExact1. Min82968 (-8B), largest57332 unchanged, Entrance105732, MENU20b23b34 returned. CI46880650287/46880659393 SUCCESS. P69 freezes 14 positive triples and expands geometric camera preflight, no renderer relaxation or gameplay claim.

## RES60-P67b — double CI SUCCESS, CYD partial PASS (2 December 2026)

[Evidence](MILESTONE_RES60_P67_TILE_RASTER_PENDING_CYD.md): 1577 presented frames, all historical goldens and 13/13 baseline PASS; TILE enabled 73 exact/released frames on each of four maps. Pixels Sector2 27278, Sector7 3994, Destroyed 3834, Reactor 0 (zero admitted candidates; not raster failure). TILE-SWEEP-FAIL maps3/4 prior1 entranceExact1; all 16 source parents admitted by pose contract, zero deferred on enabled passes, unique parent draw coverage not established. Min82976 (-8B), largest57332, Entrance105740, MENU20b23b34 returned. CI46876911418/46876921550 SUCCESS. Next targeted per-parent witnesses; gameplay NOT_STARTED.

## RES60-P66 — CYD and double CI PASS, all TILE owners audited (2 December 2026)

[Evidence](MILESTONE_RES60_P66_TILE_AUDIT_PENDING_CYD.md): 1285 frames, all historical and P65 goldens PASS (144 new comparisons), TILE-AUDIT-PASS 13/13, 16 active/16 mapped, no CROSS conflicts; IDs17/48/49/62/63/71, four physical texture offsets. All oriented, two-sided, normal, unfixed pose, no flip. Min82984 largest57332 unchanged; Entrance105748, MENU20b23b34 returned. CI46866088871/46866099017 SUCCESS. P67 bounded static TILE raster next; no gameplay or legacy pixel parity claim.

## RES60-P65c — CYD PASS 13/13 static BSPs, double CI SUCCESS (2 December 2026)

[Evidence](MILESTONE_RES60_P65_ALL_MAPS_PENDING_CYD.md): 1285 presented 3D frames, historical and P64 goldens PASS; Items/Endgame each 8 spawn +64 tile views exact/released, ALL-MAPS-PASS prior1 entranceExact1. 32 dense batch frames, max273 candidates/5 batches in same 64-slot queue. Min82984 largest57332 unchanged vs P65b; Entrance105748 restored; boot-hit erase/write0. Capture ends at ALL-MAPS-PASS before final MENU action; initial MENU20b23b34 verified. CI46862336597/46862348028 SUCCESS. Remaining fully enabled static deferral: TILE (Sector2=4, Sector7=8, Destroyed=2, Reactor=2); other categories zero in sampled full-feature frames. All thirteen bounded static previews validated, not full original parity or gameplay. P66 will freeze new goldens and audit TILE owners before raster admission.

## RES60-P65b — double CI PASS, CYD partial PASS (2 December 2026)

[Evidence](MILESTONE_RES60_P65_ALL_MAPS_PENDING_CYD.md): 1150 presented 3D frames, all historical and P64 golden PASS, catalog13/13. Zero-string table correction materially verified on Items and Endgame (arena3345/892f55eb and 3095/303e28b1). Items 3/8 spawn views then sprite rejection (134 center-front, queue cap64; stage edge-bounds is ambiguous); Endgame 8/8 spawn with 4 exact replay matches then first planned tile766 rejected (zero wall columns). Both released=1; ALL-MAPS-FAIL prior1 entranceExact1. Min82984 largest57332, Entrance105748 and MENU restored. CI46858815482/46858831704 SUCCESS. Eleven static maps validated; P66 not yet admitted.

## RES60-P65 — double CI PASS, CYD partial PASS (2 December 2026)
[Evidence](MILESTONE_RES60_P65_ALL_MAPS_PENDING_CYD.md): 1139 frames, all prior golden PASS incl P64 144 comparisons, catalog13/13. Items/Endgame inventory CRC PASS then runtime plan rejection before render; both released=1, ALL-MAPS-FAIL prior1 entranceExact1. Min83092 largest57332, Entrance105748 and MENU restored. CI46855446045/46855457053 SUCCESS. Eleven static maps remain validated. P65b fixes zero-count string table admission, CYD pending.

## RES60-P64 — CYD and double CI PASS (2 December 2026)
[Evidence](MILESTONE_RES60_P64_LATE_MULTIMAP_PENDING_CYD.md): 1148 presented 3D frames, all historical and P63 golden PASS; catalog13/13, Junction Destroyed and Reactor each 73 frames exact/released. Eleven static maps validated. Heap8 107340/106384, min83092 cumulative, largest57332, Entrance105748 restored. Reactor WIDE 527 readerCalls/1503B candidates. Both new maps report 2 deferred sprites per frame and zero unsupported warm wall columns. CI 46852929396/46852941002 SUCCESS. No independent legacy parity or gameplay.

## RES60-P63 — CYD and double CI PASS (2 December 2026)
[Evidence](MILESTONE_RES60_P63_NUMBERED_MULTIMAP_PENDING_CYD.md): 1001 presented 3D frames, all historical and P62 golden PASS, catalog13/13, sectors4/5/6 each 73 frames and exact release/restore. Nine static maps validated. Sector5 largest arena18110B FNV3626820d heap8 101612 min83092; largest57332 stable, Entrance105748 restored. No deferred sprites on new maps, no unsupported warm wall columns. CI 46840641459/46840650437 SUCCESS. No independent legacy parity or gameplay.

## RES60-P62 — CYD and double CI PASS (2 December 2026)
[Evidence](MILESTONE_RES60_P62_WIDE_SNAPSHOT_PENDING_CYD.md): 778 committed 3D views, all historical/P61 golden PASS, 13/13 geometry eligible, Sector3 and Sector7 each 8/4 spawn +64/32 tiles exact/released, wide cold 524/676 readerCalls, 6144B unchanged scratch. Heap8 Sector3 105624/Sector7 102084/Entrance105748, largest57332/min85948. Both CI 46691498807/46691522445 SUCCESS. Six static maps validated; Sector7 8 and Sector2 4 deferred sprites remain. No independent legacy parity or gameplay.

## RES60-P61 — double CI PASS, CYD partial PASS / capacity rejection (1 December 2026)

[Evidence](MILESTONE_RES60_P61_MULTIMAP_PENDING_CYD.md): 639 committed 3D frames, historical and P60 golden 8/8 +64/64 PASS. All 13 original BSP inventories CRC/complete PASS, 7/13 fit old 512 lines, max676 Sector7, maxArena18110 Sector5, zero resource-ID overflow; Sector2 8/4 spawn +64/32 tiles, exact/released=1, BSP18777 CRC f39f0256 arena14619 FNV e1cc1826 lines500 nodes283 sprites377, heap8 105264 largest57332 min87144. Sector3 524 lines rejected before load, released1, exact Entrance restored, MENU, MULTIMAP-FAIL (not overall PASS). CI push46682292103/PR46682308209 SUCCESS. Four maps materially validated. Next bounded snapshot capacity; no independent legacy parity.

---

## GAME-COMPLETE-SCRIPT P1/P2-R — common modal runner CYD PASS (3 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P2_RUNNER_PENDING_CYD.md). Tested f7626b1b5a07f35f7b96cb0d08a48d69d82abd7c, CI [46993019317](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46993019317) SUCCESS. One inverted POWERON_RESET, isolated dialogs4/4 then FULL63/63 three times =193/193 PASS, 0 FAIL/SKIP/UNSAFE. 56 original modal subcases across 16 real resident leases, exact player/script/world/RNG rollback, 12 WAIT minima met, journal1272B reclaimed 16 times. Baseline1864B transient. Heap initial114328 final114128, sampled min56216 largest36852 stack2012;192 exact cleanups, first SD transaction200B; idle delta -432B vs P3e-R. MAPFLASH erase/write zero. Audio intents only; no spatial SELECT, physical playback or save bytewise proof. Main unchanged.

## GAME-COMPLETE-SCRIPT P3e-R — common live LCD preview CYD PASS (3 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3E_RUNNER_PENDING_CYD.md). Tested 05aea29f7edafc9adcbaf32f0d40a9a8b13b0116, CI [46985628200](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46985628200) SUCCESS. One inverted boot, isolated preview2/2 then FULL59/59 twice =120/120 PASS, 0 FAIL/SKIP/UNSAFE. Real header entry Sector7/Reactor, 180 raw GOTO,177 destinations,531 LCD presentations,18 classified arrival descriptors,177 exact pose rollbacks. Each map all destination views changed; no arrival executed. Snapshot1316B transient. Heap initial114760 final114560, sampled min60676 largest49140 stack2124;119 exact cleanups and first SD transaction200B. Idle delta -448B vs P3d-R. MAPFLASH erase/write zero. No audio service or save proof beyond isolated save suite. Main unchanged.

## GAME-COMPLETE-SCRIPT P3d-R — common GOTO pose runner CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3D_RUNNER_PENDING_CYD.md). Tested 04ad6e529f06eee4d8422e42393266985f4d1fba, CI [46982614711](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46982614711) SUCCESS. One inverted boot, isolated pose 2/2 twice and FULL57/57 twice = 118/118 PASS, 0 FAIL/SKIP/UNSAFE. 240 actual GOTO operand transactions/rollbacks, 1200 rejection checks, 4 adjacent replacement checks. Transaction176B. Cold pose heap97700 largest65524 stack5212; full sampled min62252 largest49140 stack2124. Idle115208->115008, 117 exact cleanups and one first SD transaction200B; idle delta -48B vs P3c-R. No arrival/render/WAIT/audio proof from pose suite. No cumulative loss, main unchanged.

## GAME-COMPLETE-SCRIPT P3c-R — common cursor runner CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3C_RUNNER_PENDING_CYD.md). Tested 78842bb5578104a97f0bdcdb05227401995bcfb2, CI [46975765867](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46975765867) SUCCESS. Single inverted boot: two isolated cursor 3/3, two FULL 55/55 = 116/116 PASS, 0 FAIL/SKIP/UNSAFE. Four exact repetitions of nine original scenarios, cursor236B, census60 GOTO/3 TRIGGER/1 PORTAL; nested67 removed bits, exact rollback. Cold cursor heap97200 largest65524 stack5228, full sampled min62300 largest49140 stack1836. Idle115256->115056 (one SD transaction200B), 115 exact cleanups. Runner idle delta -432B vs P3g-R; no cumulative loss. Effects modeled, no real arrivals/WAIT duration/portal/audio claim. No MAPFLASH writes. Main unchanged.

## GAME-COMPLETE-SCRIPT P3g-R — common runner Sector7 CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3G_RUNNER_PENDING_CYD.md). Tested `7733a8a941a534d2bc2f5df13a6df29d0181b2d0`, CI [46957806845](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46957806845) SUCCESS. Single inverted boot: isolated Sector7 cold, Reactor, Sector7 warm, three FULL 52/52: 159/159 PASS, 0 FAIL/SKIP/UNSAFE. Five Sector7 entries, 60 original corpse projections, each state0->1 linked214->202 topology19f40a1b, RAM checkpoint12 markers/816B. Four Reactor entries. Sampled heap min62732 largest49140 stack1900; idle115688->115488 after initial SD transaction then stable, 158 exact cleanups. MAPFLASH erase/write zero; no user SAVE, disk checkpoint restore, audio or live GOTO arrival claim. Main unchanged.

## GAME-COMPLETE-SCRIPT P3h-R1 — common runner cold-first CYD PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence](MILESTONE_GAME_COMPLETE_SCRIPT_P3H_RUNNER_PENDING_CYD.md). Tested `868065ffc7bf481c72eb850d5abc586cf8751a2f`, CI push [46954626037](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46954626037) SUCCESS. Inverted CYD, single POWERON_RESET, isolated Reactor first, six FULL 51/51 and another isolated Reactor: 308/308 PASS, 0 FAIL/SKIP/UNSAFE. Eight real Reactor entries/session/reclaims, exact script/world, empty string2, original event4 global83, no spawn override. Heap sampled min67536 largest53236, stack HWM min1900; idle116128 before first SD save-isolation transaction then115928 stable. No user SAVE, no physical audio, no checkpoint restore/transition proof. 51 registered cases, not exhaustive gameplay. No main merge.

## CYD-TEST-RUNNER P6a — socle commun accepté (2 décembre 2026)

PR [#501](https://github.com/Kharn27/DoomRPG-RE/pull/501), issue [#500](https://github.com/Kharn27/DoomRPG-RE/issues/500), [contrat d'intégration](CYD_TEST_RUNNER.md), [preuve P6/P6a](MILESTONE_CYD_TEST_RUNNER_P6_PENDING_CYD.md). P6 inverted `98bc1e05b88ac33850693f418978643ebc4e061f` 101/101, P6a normal `b30404be88a9f0e0a9dcb7fc27c2534ed45f1f13` 100/100, même classic CYD à dalle alternate (couleurs normal inversées attendues). 50 cas enregistrés: catalogue13, runtime13, rollback11, save isolation10, session2, rotation1. 0 FAIL/SKIP/UNSAFE; heap stabilisé116912, min68520, largest53236, stack min2124 normal/2176 inverted, restitution lazy owners7024 B exacte, zéro écritures MAPFLASH sur captures finales. CI push46917381457/PR46917411100 SUCCESS; ELF production exclut le runner, +48 B flash uniquement correction BSP sans chaînes, 0 B RAM/flash runner vs main corrigé. Socle opt-in, pas de régression exhaustive du jeu. Adapters #364/#496 après merge autorisé/rebase séparé; RNG, audio, modal, transitions, checkpoint valide et audit bytewise sauvegardes encore hors preuve. #500 reste ouverte. Aucun code post-test.

## GAME-COMPLETE-SCRIPT P3g — Sector7 original entry: CYD + CI PASS (2 December 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [evidence and scope](MILESTONE_GAME_COMPLETE_SCRIPT_P3G_PENDING_CYD.md). Tested candidate `0761bf7fce5c3c2a9ec0580a927b5b60343f8486`, CI 46877676365 both jobs SUCCESS. Original Sector7 event53 14 commands / 12 corpse replacements, state0→1, linked214→202, topology19f40a1b, 12 checkpoint markers/816B. P1/P2 7/7 each, P3c 3/3, P3d 2/2, P3e 60/59/6/177 exact, P3f ACK 3/3. Final heap8 108268 largest86004 stable. Sector5 audio reserve still rejected (45068/46080), unchanged guard. Reactor pre-entry only, arrivals classified only, no SAVE/SD roundtrip or general live opcode34 claim. Main unchanged; draft campaign continues.

---

## GAME-COMPLETE-SCRIPT P2a — CYD PASS 14/14 + CI PASS (1 décembre 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), [preuve et limites](MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md). Candidat associé au test `9f44d5dcc938f225224c913153c127f71e99ef5e`, CI 46653046601 SUCCESS. Serial 261201-144921 SHA256 cdadb813526a63c66394d3a03f48b82e3ff397f1015f4e8348dcfe0cc7914b79. P1 7/7 + P2 7/7, quatre BSP réels (9,3,6,10), armure9 refusée/15→5, crédits19 refusés/31→11→31, notebook53→80, soin18→30, WAIT minima1000/500/300 observés1180/631/471ms. Dialogue final event44 cmd6 FASTFORWARD/CLOSE input3 packOpen0 après MESSAGE en attente, suffixe state2, plus aucun ACTIONFEEDBACK FAILED. Journal1256 B, libération1272 B exacte quatre fois, heap8 final53724 largest34804 stable, RNG exact, framebuffer38400 B, NULL shapeData/mediaTexels. P2 premier essai 6/7 conservé dans le milestone. Sector5 SFX-only ring refusé de nouveau (45132 vs46080, déficit948 B), réserve maintenue; pas de claim audio fonctionnel sur cette carte. Test direct des scripts, pas de SELECT spatial ni roundtrip V11 / hash SD; entrée verrouillée volontairement à la fin, reboot et profil normal requis. Portée WAIT bornée, pas de généralisation de toutes les commandes. CI et CYD valides pour ce SHA, intégration main courant distincte, pas de merge automatique.

---

## GAME-COMPLETE-SCRIPT P1 — Junction doctor : CYD PASS 7/7 + CI PASS (1 décembre 2026)

PR [#496](https://github.com/Kharn27/DoomRPG-RE/pull/496), issue #484, [preuve et limites](MILESTONE_GAME_COMPLETE_SCRIPT_P1_PENDING.md). Candidat associé au test `8bd6cfa4b16f946b57fa73eaa94076d6e97b18f2`, base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`. PAK 13 BSP/906 événements/3102 commandes/36 IDs. Junction V11 slot01, CRC 4a2c5800, arena bc432a0f. Probe dédié : 7/7, santé 28→40/40 (+12 sur demande 100), rollback exact, cycle 0→1→2→3→0, soin à 40/40 sans dépassement, STORE ouvert/fermé sans achat, snapshots restaurés, RNG exact, aucun SAVE appelé. SFX 5134 mixé 2 fois, 11466 samples chacun, confirmé audible par utilisateur; zéro underrun observé. Journal 1252 B, heap8 55816→57084 libération exacte 1268 B avec overhead, largest40948, NULL shapeData/mediaTexels, framebuffer 38400 B. CI 46635010406 : tests hôtes + 5/5 mutants PASS, cinq builds SUCCESS, audit ELF FAIL car configuration dédiée nettoie répertoire commun; correction CI par build_dir séparé, aucun fichier firmware modifié après test. CI finale push 46642982991 SUCCESS (P1 seul). P2 en cours sur la même branche, [P2 validé ensuite](MILESTONE_GAME_COMPLETE_SCRIPT_P2_PENDING_CYD.md). Pas de preuve de parcours spatial SELECT ni de roundtrip V11 après mutation; timer visage legacy, file messages occupée, WAIT général et DECSTAT/REQSTAT armure restent distincts. Pas de merge automatique.

---

## PERF-LCD-DMA P3 FINAL — mesure CYD, lease DMA par image rejeté (1 décembre 2026)

PR [#494](https://github.com/Kharn27/DoomRPG-RE/pull/494), [P1](MILESTONE_PERF_LCD_DMA_P1_PENDING_CYD.md), [P2](MILESTONE_PERF_LCD_DMA_P2_PENDING_CYD.md), [P3 et verdict final](MILESTONE_PERF_LCD_DMA_P3_PENDING_CYD.md). Candidat P3 `2735b6dc490b01a1e409e0915cea4f8ed050d899`, CI push 46645130314 / PR 46645143858 SUCCESS. Classic CYD, TFT_eSPI 2.5.43, HSPI SPI2 demandé 55MHz mais registre 40MHz, plancher 30,72ms/153600B (pas de mesure oscilloscope). P1 raw-pair synchrone rejeté (+181,5us médiane gameplay). P2 DMA boot 540/540 lots, médiane Batch2 34,224ms vs legacy34,331ms, Pipeline1 35,440ms, heap transitoire3488B, -28B après handback. P3 Junction→Sector1→Entrance: 24/24 mesures, 12 demandes DMA, 1 DMA réel Junction 43,690ms (60/60 lots, audio réel 6022us, init2150us/release891us, heap58524→55068→58524, HWM2332B), 11 refus preflight Sector1 (HWM1484B sous garde1536). Legacy réel 23 mesures médiane36,961ms incluant une sans refill; 22 avec refill médiane36,9875ms. Toutes FNV framebuffer inchangées, 40MHz restitués, 23 blocs audio réels, zéro erreur/late/repaint/loss. Pas de preuve d'accélération ni DMA Sector1. 3 lifetimes IRQ0, 5714724 frames, 74 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publish474ms; six tâches, IPC0 HWM404B; ALIVE min47784/30708, 95/95 continuations, 48 RA2B SD=0, 3 REUSE, 3 READY NULL, 2 MENU-READY checkpoint inchangé, pas de reboot imprévu. Le coût et les contraintes mémoire/stack ne justifient pas le lease par image; pas de généralisation à toutes architectures DMA. Retrait intégral des prototypes P1–P3, restauration exacte du tree main `9f49f46378ffc0c9b4e347013c08c1a66bd3567e` (incluant END-MISSION-UI) hors cinq fichiers markdown. Aucun nouveau test hardware spécifique nécessaire pour la seule documentation; CI intégration finale à vérifier. Prochaine piste distincte proposée: réduire octets LCD par régions sous preuve d'ownership explicite (pas de hash comme autorité), audit observationnel avant toute suppression de pixels, indépendant RES60. Ne pas rouvrir les skips IA P5c sans nouveau témoin.

---

## END-MISSION-UI P2 FINAL — CYD + CI PASS (1 décembre 2026)

PR [#497](https://github.com/Kharn27/DoomRPG-RE/pull/497), [preuve et contrat P2](MILESTONE_END_MISSION_UI_P2_PENDING_CYD.md). Firmware testé contextuel `62f898b378ae2d0b2145aa1425c07adafa98c112`, base main `fbd3fdd6ff22617cee10e927ca1fe585319ca0df`, CI push 46648045160 / PR 46648052421 SUCCESS. Deux transitions Entrance slot06 → Junction sans reboot, INVERSE puis NORMAL. Décor 320×240 RGB565 précomposé des 29 BMP vérifiés SHA à la compilation, 153600 B flash applicative, aucun asset SD au runtime, 30 bandes/5120 B scratch; DRAW 73386/73372us vs P1 5057168us (~68.9x), LCD38540/38543us, première bande2588/2585us, INTER ready-to-present138ms deux fois. Heap8 49276→44140→49276 et 49088→43952→49088, largest36852→31732→36852 deux fois, aucune perte locale; réserve minimale observée après allocation43952 B. App normal 1117369/1310720 B (85.2%, reste193351 B), statique RAM96252 B vs P1 96260 B; partition MAPFLASH inchangée. 3 touches hors bouton rejetées, 2/2 Continue, M_INTER zéro underrun/recovery/gapOver90us, ACK ferme SD/ring/timer, 2/2 completion bit1 et Junction READY NULL shapeData/mediaTexels. Stats réelles 30/30,6/6,XP+213,solde46, objets indisponibles explicites. Aucune modification du firmware après test. SOUND OFF, faute d'allocation réelle, autres niveaux non exercés CYD; host parity/fault matrix PASS. Ne pas modifier le décor sur SD : sources BMP + rebuild. Sur niveaux futurs plus lourds, garde 32768 heap8/16384 largest et fallback classique; surveiller marge flash avec branches concurrentes. Pas de nouvelle optimisation ni flash requis pour la doc seule.

---

## RES60-P60 — CYD and double CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P60_SECTOR1_PENDING_CYD.md): 576 committed 3D frames, all historical checks and P59 golden 64/64 PASS; Sector1 8/4 spawn + 64/32 tile replay, exact Sector1/Entrance restore. BSP /level01.bsp 16521B CRC f60dfb2b, arena12476/FNV82d2ee25, 448 lines/187 nodes/278 sprites. Heap8 Sector1 107576, Junction111344, Entrance105756, largest57332/min87836. Sector1 312 sprite draws/248111 writes, CROSS46/8394, ADD36/15906, ORIENT94/144159, final deferred0. CI push 46652674061 / PR 46652684450 SUCCESS. No gameplay or independent legacy pixel parity.

---

## RES60-P59 — CYD and double CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P59_JUNCTION_COVERAGE_PENDING_CYD.md): 491 3D frames, all historical checks PASS, P58 golden 8/8, Junction tile 64/32 exact replay and both spawn restorations exact. Tiles 578,604,558,757,838,682,631,719; 32 new camera FNVs frozen as evidence. Heap8 Junction111344/Entrance105756, largest57332/min87836 unchanged; no fail closed, flash BOOT-HIT no writes. CI push 46645647502 / PR 46645657660 SUCCESS. Static preview only; no independent legacy pixel parity.

---

## RES60-P58 — CYD and double CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P58_JUNCTION_PENDING_CYD.md): 430 3D frames, all historical and P57 golden PASS (64/64), Junction 8/4 exact replay and Entrance restore bff71bd5. Junction CRC 4a2c5800, arena 8867/FNV bc432a0f, 207 lines, 77 nodes, 30 wall records and 316B plane metadata. Junction spawn FNVs a11ae323/83726e9e/32f61c54/10334845; 28 draws/8184 pixel writes, additive 10/950, deferred=0. Heap8 Entrance 105756 -> Junction 111344 -> Entrance 105756; largest57332/min87836 unchanged. CI push 46643560403 and PR 46643582696 success. Static preview only, no gameplay or independent legacy pixel parity.

---

## RES60-P57 — CYD and double CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P57_COVERAGE_PENDING_CYD.md): 415 3D views, all historical golden checks PASS, coverage 64/32 exact restore, eight new cells (110,226,369,424,182,833,234,440). New sweep ORIENT 66/66 draws 93474 writes and ADD 54/54 draws 27630 writes; CROSS zero in new cells (older sweep positive). Heap8 105756/min87836/largest57332 unchanged; flash BOOT-HIT no writes. CI push 46633008719 / PR 46633018585 success. 100 distinct camera witnesses across the three position sets, no legacy overlap parity claim.

---

## AUDIO-427 P1 — SFX indépendants de la musique : CYD PASS fonctionnel (1 décembre 2026)

PR [#495](https://github.com/Kharn27/DoomRPG-RE/pull/495), [preuve et limites](MILESTONE_AUDIO_427_SFX_ONLY_PENDING_CYD.md). Candidat `d55f10f1ee7a940e7e20abc5719cee5dc27fee23`, main intégré `9d9b1fc58d22e4f747b7ff18fb88ec90a02f27a0`, CI push 46620829741 / PR 46620837407 SUCCESS. Classic CYD profil alternate-panel inversion off, Junction LOAD V11 slot01 → Sector2 fresh → menu. SFXONLY midpoint, ring 16384, file CLOSED, zero music SD reads, IRQ0 gameplay, 22024Hz, prestart1042ms, heap8 53524 après IRQ puis 52256 en jeu/largest36852, six tâches. 18 SFX mixés (14 START/END, 4 MIX), zéro rejet/drop/overflow/gap FIFO, 2 intents finaux non joués explicitement écartés au retour menu. DAC non128=181568, producteur non128=0. Réserve : 25520 underrun frames au démarrage (1 recovery, ~1.16s), compteur stable ensuite sur ~47s; cause probable scan diagnostic SFXP0/P3 après prestart en route none, à confirmer. Pas de WDT; cleanup IRQ0 puis menu IRQ1, shapeData/mediaTexels NULL. PASS fonctionnel accepté par utilisateur, pas de claim zéro-underrun; WAV manquant/invalide, SOUND OFF/ON et pickup modal non exercés sur ce log; host gates PASS. Ne pas modifier le firmware après test pour cette fusion. Issue #427 résolue pour silence sur carte sans musique, réserve startup et mid-stream I/O restent distinctes.

---

## RES60-P56 — CYD and double CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P56_ORIENT_RANGE_PENDING_CYD.md): 355 3D frames; P56 P55-GOLDEN-PASS 64/64; all earlier sweeps/goldens PASS, exact restore, spawn bff71bd5. Matched 64-view sprite mean 28291.8 -> 27010.47 us (-4.53%), frame 207392.4 -> 206140.97 us (-0.60%); no cold/manual/restore samples. Heap8 105756/min87836/largest57332 unchanged. CI push 46624641690 / PR 46624652508 success. All static families enabled, legacy overlap parity and additional BSPs not validated.

---

## RES60-P55 — CYD and CI PASS / all Entrance static sprite families admitted (1 December 2026)

[Evidence](MILESTONE_RES60_P55_ORIENT_PENDING_CYD.md): 353 3D views, all historical and P54 golden passed; orientation 64/32 changed19 exact restore; 120/120 draws, 139913 writes, 48 positive frames, spawn bff71bd5 and deferred=0. Heap8 105756/min87836/largest57332 unchanged. CI 46605043230/46605050061 success. Matched P54/P55 sprite phase mean 19.30/28.29ms, frame 198.27/207.39ms; new work not a pure performance comparison. P56 freezes 32 P55 fingerprints and conservatively clips orientation column loops, no extra sweep. Main 9d9b1fc58d22e4f747b7ff18fb88ec90a02f27a0 synced via non-rewriting merge (combat multiloop). P56 pending CI/CYD.

---

## RES60-P54 — double CYD PASS and CI PASS (1 December 2026)

[Evidence](MILESTONE_RES60_P54_ADD_PENDING_CYD.md): 553 committed views, two full sweeps each P50 72/72, P53 golden 64/64, ADD 64/32 changed=12 exact restoration. 78/78 additive draws, 36328 writes, 55 positive frames; spawn 21901f2f. Heap8 105756/min87836/largest57332 unchanged; no crash or MAPFLASH writes. CI 46547272234 and 46547278414 success. Main b23a8ae86968bd4f4ae17d8d6e81092b7ee1137d synced with non-rewriting merge, upstream docs-only P8a. P55 oriented cardinal plane geometry and P54 frozen oracle pending CYD.

---

## RES60-P53 — CYD PASS / first real CROSS and edge-only pixels (1 December 2026)

[Evidence](MILESTONE_RES60_P53_CROSS_TILES_PENDING_CYD.md): 212 committed views, P49 72/72 golden, P52 72/36 and P53 64/32 repeatability with 8 clear tiles, all exact restorations. CROSS 46/60 drawn copies 8062 pixel writes; edge-only 22/32 draws 794 pixel writes. Heap8 105756/min87836/largest57332, +2056 B following upstream sync; MAPFLASH P7c BOOT-HIT no writes. No gameplay or audio started. P54 introduces ID-specific additive mode7 and freezes P53 golden.

---

## RES60-P52 — CYD nonregression and CI PASS / CROSS visibility pending (1 December 2026)

[Evidence](MILESTONE_RES60_P52_CROSS_PENDING_CYD.md): 161 committed views, 72/72 historical golden, 72/72 reverse pair matches across two sweeps, exact restoration, four CROSS parents but no admitted or drawn copies, eight edge admissions with zero pixels. Heap8 103700/min85780/largest57332 unchanged; flash BOOT-HIT no writes. CI 46543613217 success. Main MAPFLASH P7c 6b37623908a45da6310779bb1083278bb450ba08 integrated by non-rewriting two-parent sync; P26/P32 16-entry SD capture retained in RES60, classic P7a 25-entry helper used outside it. Combined CI/CYD pending.

---

## RES60-P51 — CYD and CI correctness PASS / sprite timing regression (1 December 2026)

CYD P51 8ef97cd5d6a905a7db4f744020c6eb2ebe44bd4e log 261201-005725: 74 committed views (cold + 72 sweep + restoration), 36 unique views, SWEEP-PASS completed=72 matched=36 restored=1 exact=1, GOLDEN-PASS matched=72/72. All 72 sweep views match P50 camera, full and world FNV, candidates/deferred/draws/pixels/occluded columns/loads/reads exactly. 156 draws, 82560 sprite pixel writes, 170 loads, 1386 reads across 72 views. One START/MENU/RELEASE; heap8 103700, warm min85780, largest57332, p33Mask f 73/e 1; flash BOOT-HIT entries241 index3a51cc4d payload4eb90778 zero erase/write. Edge admissions P5 angle0 and P7 angle64 repeated twice, drawn=0 pixels=0. No fail-closed or crash. CI 46539379757 success.

Matched 72-view comparison excluding cold start/restoration, recomputed from logs 261201-004027 (P50) and 261201-005725 (P51): sprite phase mean 5264.736 -> 5422.931 us (+3.00%); full frame mean 182590.472 -> 177985.528 us (-2.52%). Sprite phase mean by native angle 0/64/128/192 P50 5113.50/11316.72/4253.44/375.28 us, P51 5227.61/11569.22/4501.39/393.50 us. Full frame means P50 182124/193084/178673/176482 us, P51 177844/189007/173664/171427 us. This strict matched comparison supersedes the earlier mixed-sample timing summary. P51 is correctness/CI PASS, not sprite performance PASS. Reduced serial output is a confounder for overall timing; no isolated causal attribution. Recommend restoring P50 raster hot loop while retaining positive-only edge logs and expanded host tests, then prioritizing missing sprite families and wider read-only camera coverage rather than further speculative micro-optimization. No positive edge pixels yet; 134 deferred sprites remain a per-frame filter count, not all necessarily visible. No gameplay or audio started.

P52 not implemented: resume on the same isolated branch/PR, audit deferred families against legacy, keep P49 golden oracle and isolate intentional visual changes from unchanged billboard parity. No main merge.

---

## RES60-P50 — CYD and CI PASS (1 December 2026)

CYD P50 4255dd0655b464d4959dde01e5ba5b90a7460066 log 261201-004027: 87 committed frames, 72/72 frozen P49 fingerprints, 36/36 repeat pairs, exact restore, 11 manual turns, one START/MENU/RELEASE. All frames heap8 103700/largest57332, warm min85780, p33Mask f 86/e 1, no fail-closed, flash BOOT-HIT no erase/write. Edge P5 angle0 and P7 angle64 each repeated twice: admitted=1 drawn=0 pixels=0. No positive edge pixels yet. Sweep sprite mean us by angle 0/64/128/192 = 5113.5/11336.1/4253.4/375.3; sweep full frame mean 182729.7us (includes restoration). Additional serial instrumentation may affect total time; no overall speedup claim. CI 46532026101 success.

[P51 candidate](MILESTONE_RES60_P51_MASK_RANK_PENDING_CYD.md): incremental mask rank, repeated source sample reuse and positive-only edge logging; CI/CYD pending.

---

## RES60-P49 — CYD and CI PASS (30 November 2026)

CYD P49 450c0c02f12a00512ccdb844253ddc95f022dd4e log 261130-235330: SWEEP-PASS completed=72 matched=36 restored=1 exact=1; 74 committed views total, 36 distinct camera/angle FNVs, 73 warm p33Mask=f / 1 cold e. Heap8 103700, min85780, largest57332; one START/MENU/RELEASE, zero flash erase/write. Edge added=1 at P5 angle0 and P7 angle64, twice each; P5 total draws=0, P7 total draws=5, per-edge painted pixels not yet witnessed. CI 46528194801 success. P48 coverage completed by P49.

[P50 candidate](MILESTONE_RES60_P50_VERTICAL_CLIP_GOLDEN_PENDING_CYD.md): exact row clipping, separate edge-pixel evidence and frozen 36-view oracle; CI/CYD pending.

---

## RES60-P48 — CYD stability / partial coverage (30 November 2026)

CYD P48 e0dcb0129a892498c3638e98ff94d85b4dce033a log 261130-232728: 86 successful views, 70 turns, 10 position changes, 6 START/MENU/RELEASE, 14/20 combinations (P0/P1/P2 all angles, P3/P4 angle64 only). Same camera and full FNV per repeated pair; P0 matches P47, wrap and menu reset observed. All 86 frames heap8 103700/min85780 after first warm/largest57332, p33Mask e 6/f 80, edge added=0 all, no fail closed, no flash erase/write. CI 46489421502 failed Root-J2 historical P7 state inverse (P48 scalar), prior classic wall sprite count passed. P48 partial coverage, not complete material or CI PASS.

[P49 candidate](MILESTONE_RES60_P49_VIEW_SWEEP_PENDING_CYD.md): four diagonal camera offsets and opt-in deterministic two-pass 36-view sweep; CI/CYD pending.

---

## RES60-P47 — CYD PASS / CI pending (30 November 2026)

CYD P47 `2b05e4fcb84dd69f41a56d65beca484f074e5aae`, platformio-device-monitor-261130-195010.log: 50 frames, 47 committed turns, 3 START/MENU/RELEASE, p33Mask=e cold 3/3 and f warm 47/47; one flash BOOT-HIT 241 entries, no erase/write. Heap8 103700/min85780/largest57332; no FAIL CLOSED or TURN-REJECT. P46 world/full FNV and sprite draws/pixels exact for all four angles. Sprite us 5134–5162 / 11780–11887 warm (cold up to13995) / 4277–4320 / 373–389. Edge added=0 still. CI 46447006174 failed classic wall_sprite_visual_host coordinate count after prior classic decoder failure resolved; not CI PASS.

[P48 candidate](MILESTONE_RES60_P48_CAMERA_POSITION_PENDING_CYD.md): five bounded preview eye positions, top plate cycling, no gameplay movement. CI/CYD pending.

---

## RES60-P46 — CYD stability PASS / edge coverage pending (30 November 2026)

CYD P46 (`a647f8b37473919a0350501bd7fc1e83edafa53b`, log 261130-121726): 77 world frames, 74 committed turns, 3 START/MENU/RELEASE, zero fail-closed/crash; heap8 103700/min85780/largest57332, flash BOOT-HIT 241 entries, index 3a51cc4d payload 4eb90778, zero write/erase. Per angle 0/64/128/192: draws 1/7/2/0, pixels 1265/3119/696/0, full FNV f36ff356/f152bb4c/61e5f810/98bc0a05, world FNV 9c596d57/3f0792b0/88cd9a6b/ae64dd0d. All added=0 and p33Mask=0; no positive new edge admission proven. CI 46405166324 failed classic decoder extractor; SDL-F28 previous blocker passed. P46 stability/no-regression only.

[P47 candidate](MILESTONE_RES60_P47_FLASH_INDEX_COLUMN_RANGE_PENDING_CYD.md): validated flash lookup gate, exact raster column clipping, classic decoder host extraction repair; CI/CYD pending. Camera translation deferred.

---

## RES60-P45 — CYD stability PASS / full-frame FNV changed (30 November 2026)

[Evidence](MILESTONE_RES60_P45_ROW_PROJECTION_PENDING_CYD.md), contextual tested HEAD `de5f38014dbe50cc0fc31da058ad88a8703f76ef`. Two power cycles, 64 world frames, 56 warm rotations, eight START/MENU/RELEASE, two flash BOOT-HIT, zero erase/write; heap8 103700/min85780/largest57332. Exact prior sprite draws/pixels 1/1265, 7/3119, 2/696, 0/0; geometry/depth/stream witnesses stable. Full FNV changed to f36ff356/f152bb4c/61e5f810/98bc0a05, including zero-sprite view; cause not proven. MAPFLASH P6c integrated, P33 mask=0 (flash batch missing capture). CI PR 46403745707 failed SDL-F28 P2r inverse; not full CI or pixel parity PASS. [P46 candidate](MILESTONE_RES60_P46_EDGE_BOUNDS_PENDING_CYD.md): exact edge/center-occluded admission, world-only FNV, repair flash index capture and historical inverse order. CI/CYD pending.

---

## RES60-P44 — CYD PASS / CI failure (30 November 2026)

[Report](MILESTONE_RES60_P44_SHARED_SPRITES_PENDING_CYD.md). Context candidate `d818ac96663f392c0e612f168d848c4485e7fa96`: 26 world frames, 23 warm, 3 START/MENU/RELEASE, identical P43 final FNV a2b41a04/9b430cac/fa185740/9a7cb9dd and draws 1/7/2/0. All warm sharedPak=1, cold=0, catalogRebuild=0, directBSP=1, closed at world boundary; heap8 103700/min85780/largest57332. Flash boot HIT 241 entries, zero erase/write. CI PR 46194282617 failed native_fire_visual_host brace extraction at loadFrameBounds; not CI PASS. No gameplay or audio. [P45 candidate](MILESTONE_RES60_P45_ROW_PROJECTION_PENDING_CYD.md): exact per-sprite row projection reuse, pending CI/CYD.

---

## RES60-P43 — CYD PASS / flash boot HIT (28 November 2026)

[Report](MILESTONE_RES60_P43_BILLBOARDS_PENDING_CYD.md). Context candidate c7ecf0137a41458c683c7ba043da97fe6ce9d21a: 24/24 frames, 20 warm, 4 START/MENU/RELEASE; draws 1/7/2/0, pixels 1265/3119/696/0, final FNV a2b41a04/9b430cac/fa185740/9a7cb9dd; unchanged P42 depth and raw wall/stream witnesses. Flash BOOT-HIT 241 entries, 2452554 payload bytes verified, indexFNV3a51cc4d payloadFNV4eb90778, zero erase/write; all sprite plans flash. Heap8 103804/min85884/largest57332. Warm preparation means172466/189570/168331/114509us; sprite phase ~62–70ms on nonempty views. CI push46175999315/PR46176006018 failed SDL-F28 historical P30 inverse after new raster and P26 tests; no double CI pass. Main 4330ee099291bf3014454acd3c1754b4f12c6d04 synced via cd9afba12d49fa58d5638502c09e6365748d2f18; 41 incoming paths, classic audit not enabled for RES60. PR #364 draft.

---

## RES60-P42 — CYD PASS, CI integration failure (28 November 2026)

[Report](MILESTONE_RES60_P42_SPRITE_DEPTH_PENDING_CYD.md). Candidate 664486aace290fcc274221ad67a340cff8450ec2 (context SHA). 30/30 frames, 27 warm, 3 START/MENU; every plan 344 base records, 192 depth columns, 11 hidden, 68 deferred, center front 1/9/3/0; plan 909–981us. P41 raw/final/stream FNV unchanged, heap8 108272/min86332/largest57332, -304B net combined vs P41. SD boot MISS source-identity. Both CI runs 46174079116/46174084400 failed P26 extracted loop after P42 host passed; batch loop also omitted boot index FNV update (actual source mismatch), correct both next. Main ef5bb2c44757f8dfd57964bcea6cfb30987046a8 integrated via 903a07b68672b5f0f85433a835c7b20c08470206; no forced rebase. PR #364 draft.

---

## RES60-P41 — CYD + double CI PASS (28 November 2026)

[Report](MILESTONE_RES60_P41_SHARED_WALL_PAK_PENDING_CYD.md). Context candidate 15ce406d6085d59457d72fef843c21dadb079b7a; push46137541747/PR46137545117 SUCCESS. 29/29 world frames, 26/26 warm borrowed PAK/deferred close, 3 START/MENU/RELEASE, exact P40 raw/final/stream FNV and bytes; heap8 108576/min86636/largest57332 unchanged. Warm preparation means173326/213439/169113/182913us (0/64/128/192), ~9–10ms less than P40; total frame time not reduced (non-paired capture, added serial). Main 7ac080687f25cecdc73a52d59fca90f09e335d61 synced by merge c12cd6ce3bfcf66a437c15f5cd90a06978faa436 (91 paths, preserve P30 plus main P4 plane changes); combined firmware pending CYD/CI. PR #364 DRAFT.

---

## RES60-P40 — CYD PASS / CI profile inventory mismatch (28 November 2026)

[Report](MILESTONE_RES60_P40_FULL_WALLS_PENDING_CYD.md). Context candidate ac92e6924a216db0b700bee0776f6670b228ef7a; 30/30 frames, 27 warm, 3 START/MENU/RELEASE; full 192-column coverage, 15810/6349/15060/16636 pixels, inset=0, admitted 3/5/5/3, final FNV a64649f5/40201f89/01b399ba/9a7cb9dd. Heap8 108576/min86636/largest57332 (+2160/+2504/0 vs P39). Cold mean686067us; raw P3/catalog unchanged. Push46133538103/PR46133543156 failed late diagnostic_profiles_host exact pilot flag list; actual P40 target-profile host passed. Not double CI PASS. Main d1f25ba03688364efba753604f59aa75eb2eaadc unchanged ancestor. PR #364 DRAFT.

---

## RES60-P39 — CYD PASS / CI marker regression (28 November 2026)

[Report](MILESTONE_RES60_P39_WALL_STREAM_PENDING_CYD.md). Context firmware f8d07e2fccbef07b5e790372a9f166d574bae908; 34/34 frames, 31 warm, 3 START/MENU/RELEASE; exact full wall coverage outside inset 13506/5359/14265/14353 pixels. Final FNV c4d8d1e5/81a92d8c/c8cdaac1/7dfb06f1, raw P3/P8/P10 witnesses unchanged. Heap8 106416/min84132/largest57332, metadata1320B. Cold mean729507us; warm 238838/278545/235455/248204us. CI push46129722694/PR46129727620 failed P11 historical stdout marker after all P39 C11 variants passed; restore exact marker next, not a double CI PASS. Main d1f25ba03688364efba753604f59aa75eb2eaadc still ancestor; no new upstream changes. PR #364 DRAFT.

---

## RES60-P38 — CYD + double CI PASS (28 November 2026)

[Report](MILESTONE_RES60_P38_WALL_ADMISSION_PENDING_CYD.md). Context candidate 200b62bc4e87da0f6fe2363835746e4b5fc61c85; push 46127868030 and PR 46127872249 SUCCESS. 26/26 frames, 23 warm, 3 START/MENU/RELEASE, admitted=wallIds 3/5/5/3, unsupportedCols=0, exact P37 FNV. Heap8 107800/min86588/largest57332; exactly 32B less free, no fragmentation regression. Cold mean 693489.67us, warm means 192476.57/231333.20/180138.40/209497.67us (0/64/128/192); SD/plane timings also increased, no isolated attribution. No failures. Main d1f25ba03688364efba753604f59aa75eb2eaadc integrated after test by two-parent sync 273a87cf3a8c484605ee1772bc33311a012c7f2e; combined firmware not physically tested. PR #364 DRAFT.

---

## RES60-P37 — CYD functional PASS / original CI failed (28 November 2026)

[Detailed report](MILESTONE_RES60_P37_WALL_COVERAGE_PENDING_CYD.md). Context candidate cfd6084208d062799e8484543b5aca888d547b10; 31/31 frames, 28 warm, 3 START/MENU/RELEASE, all P36 fingerprints unchanged, heap8 107832 largest57332 min86620. All 192 columns per view, 3/5/5/3 wall IDs, 15810/6349/15060/16636 pixels, unsupportedCols=0. Cold mean 672791us; warm median 189766/227842/177697.5/205985us, ~10ms above P36 with both upstream and telemetry changed. Original push 46127162477 and PR 46127166568 failed strict C11 signedness in P37 clipping ternary; correction 74939992ac342e975f384a67d8439f5be61e8802, CI pending. Not double CI PASS. Main 061669e1fd04558d108da9c773ab8c829f8152cd verified ancestor. PR #364 DRAFT.

---

## PERF-DUALCORE P8a FINAL — CYD measurement PASS / worker REJECTED (1 décembre 2026)

PR [#493](https://github.com/Kharn27/DoomRPG-RE/pull/493), [audit et preuve P8a](MILESTONE_PERF_DUALCORE_P8A_PENDING_CYD.md). Base main `590fb760863f1130ed3baa76f3e535d659117333`, candidat contextual `49b7f33e580a4eb268e420e7bdb62c8d3944238e`. Sector1 slot05, 48/48 P8SPRITE (41 normal/7 preview), 278 sprites source, 0–34 candidats. Travail pur géométrie/tri/FNV médiane98,5us, max218us; 5 scènes >=20 candidats médiane167us, maximum >9x sous seuil2000us; total5001/134296us scan (3,72%). Aucun worker rentable démontré, pas de gain FPS apparié. CYD : heap8 boot202928/post-IRQ50868 largest38900, six tâches, IPC0 HWM404B, IRQ0 gameplay3548419 frames, 88 SFX sans rejet/drop, zéro underrun/recovery/gapOver90us, max publish488ms; 68 tours ordonnés/443 délivrances, 131/131 continuations, MAPFLASH HIT/48 RA2B flash SD=0, NULL, EXIT propre. CI du probe push46546392460/PR46546428447 **FAIL** SDL-F28 inverse historique P2l, test admission non exécuté. Retrait complet du probe et restauration exacte des trois blobs firmware/config/test du main P7, aucun oracle affaibli. Diff final documentaire uniquement, CI finale requise avant fusion, pas de merge automatique. Pas de nouveau flash requis pour la doc seule; couverture matérielle P8 limitée à Sector1. Ne pas relancer un worker permanent pour un gain sub-ms; DMA LCD relève d'un chantier séparé.

---

## PERF-DUALCORE P7a–P7g FINAL — CYD + CI PASS (1 décembre 2026)

PR [#488](https://github.com/Kharn27/DoomRPG-RE/pull/488), [bilan final P7g](MILESTONE_PERF_DUALCORE_P7G_PENDING_CYD.md), [P7f](MILESTONE_PERF_DUALCORE_P7F_PENDING_CYD.md), [P7d](MILESTONE_PERF_DUALCORE_P7D_PENDING_CYD.md). Firmware testé `4bee868ae15406d3fe89479dcbcfc4300b37101c`, base main `8eca2bd3ae931323c0fa215142fc33b843f5396f`; CI push 46540957076 / PR 46540964387 SUCCESS. CYD : Sector1 slot05 → menu → Junction → Entrance → M_INTER résumé → Junction → Sector2 → menu. Quatre cycles complets TG1T1 IRQ0 gameplay (3 219 896 frames, 1 195 537 133 cycles corps ISR modulo 32 bits par piste, ~4,98s CPU/146s audio), menu/intermission IRQ1, six tâches, IPC0 pile libre 404B, ring unique 16KiB, aucune tâche permanente ajoutée, 61 SFX sur pistes gameplay sans rejet/drop, zéro underrun/recovery/gapOver90us, M_INTER prêt 66ms avant présentation. P7g retire observateurs P7/P2J du build normal, conserve caches P1 et RA2B : heap8 boot 201860→202928 (+1068B), Sector1 même slot post-install 49904→50868 (+964B), largest34804→38900, min ALIVE global49296B. 62 tours ordonnés /44 délivrances, 12/12 continuations IA, NULL shapeData/mediaTexels, MAPFLASH reuse, deux sorties menu. P7c FNV et P7e ADPCM workers expérimentaux retirés (coût RAM/benefice insuffisant; CI historique en échec sur ces candidats, pas de waiver). P7d désactive uniquement stats P1, conserve caches; P7f conserve SD/mix/gameplay/rendu Core1, IRQ0 alloué/libéré via IPC synchrone existant aux frontières de piste, accès ring atomiques, garde mémoire intacte. Aucune accélération FPS appariée démontrée. Sector2 reste route audio inconnue/deferred, cinq attaques chaingun vs subtype4 refusées multi-loop-presentation-family (frontière existante à vérifier séparément); SOUND OFF/ON, EOF gameplay et faute d'IRQ non exercés. Firmware gelé, documentation seule post-test; PR prête à revue/fusion après CI du HEAD et vérification main. Pas de merge automatique. Suite éventuelle P8: audit ciblé du vrai travail indépendant et mesuré, aucun worker permanent sans gain net et budget démontré.

---

## MAPFLASH-V2 P7 FINAL — CYD + CI PASS / merge-ready (1 décembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [P7c et audit final](MILESTONE_MAPFLASH_V2_P7C_PENDING_CYD.md). Candidat contextual `113f5910e25afadf7a4b2ce4a5e7b784cfbd15d5`, main `8eca2bd3ae931323c0fa215142fc33b843f5396f`; CI push 46531685375 / PR 46531696970 SUCCESS. P7c: 3/3 probes flash sdFile=CLOSED logical=1 epoch=5, 54093B exact BSP, aucun fallback SD; politique audio inchangée. FNV brut restauré 421725–421740us, CRC552438us, BOOT-HIT976359us vs P6c1058306us, BOOT-ADOPT125861us unique, full HIT440611/440933us, HANDOFF17253us, 2 CRC-REUSE. SD index open/plan/probe 241->10 appels, 500B scratch; CRC/FNV scratch4096B. 48/48 RA2B flash SD=0, 3 READY NULL, réserve min11364B, deux EXIT propres, zéro erase/write/underrun/recovery/drop/reject observé. RELEASE1401/2866/1397ms non apparié. P7ab retenu, P7b2 mmap retiré (mesuré plus lent), P7b3 fusion des scans différée, P7c validé. Aucun changement de code post-test. Couverture matérielle warm-cache: pas de nouvelle SAVE, rebuild, PAK modifié ni coupure pendant écriture sur ce log; matrices hôtes CI intactes. PR prête pour revue/fusion par mainteneur; ne pas fusionner automatiquement.

---

## COMBAT-MULTILOOP P1b — CYD PASS / CI correction pending (1 décembre 2026)

PR [#492](https://github.com/Kharn27/DoomRPG-RE/pull/492), issue #491, [milestone](MILESTONE_COMBAT_MULTILOOP_P1_PENDING_CYD.md). Firmware contextuel `b4e918d3919f0ee8cd3ecf97ff18edaea15534d6`. Sector 1 slot05: 6/6 rafales weapon4 seq74/75/76/77/78/81, subtypes4/0/5/5/0/3, distances2..5, 18/18 tirs présentés et SFX5048 START/END, 5 morts directes, 1 survie/pain, 4 drops live, 6 tours PLAYER_ATTACK (57..61,64), ammo70→52 (3/rafale); baril seq19 ammo73→70 et 2 morts rayon, shotgun/hache non-régression. Aucun rollback CHAINGUN ou TURNFRAME DIAG, aucun underrun/recovery/drop/reject audio, menu retour propre, shapeData/mediaTexels NULL. RC11 CI 46602986079/46602978676 échoue uniquement au scan des deux nouveaux appelants de la façade dynamique avant les gates suivants; correction test-only autorise exactement deux appels dans chaingunPresentLead et conserve l'exclusivité des feuilles brutes. Aucun changement firmware après ce log. CI complète encore requise; pas de fusion automatique. Plasma, Kronos teleport, zéro hit/munitions insuffisantes non exercés CYD; #427 audio SFX-only séparée.

---

## MAPFLASH-V2 P7b2 — CYD + CI functional PASS, performance REJECTED (30 novembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [P7b2 evidence](MILESTONE_MAPFLASH_V2_P7B2_PENDING_CYD.md). Tested candidate contextual SHA `10a26a06826bf51bbea0989d9b5480d098e9d648`, CI push 46524103560 / PR 46524113993 SUCCESS. Three full mmap FNV 444842/444910/444907us vs raw P7ab422389us boot (+5.3%); same payload4eb90778 and index3a51cc4d, 38 windows per scan, liveHandles=0. CRC552423us, BOOT-HIT1000544us, BOOT-ADOPT125948us, full HIT467260/467532us, handoff17381us. RELEASE1383/2752/1409ms nonpaired. Three READY NULL, reserve min11364B, 48/48 RA2B flash SD=0, BSP probes54093B, no erase/write/underrun/recovery/rejected SFX observed, two EXIT no save. Reject mmap for performance; restore P7ab raw FNV and remove experimental test/SDK includes. P7c next: close physical SD probe file after verified flash entry match, retain logical lease, unchanged audio policy; combined validation pending.

---

## MAPFLASH-V2 P7ab — CYD + CI PASS (30 novembre 2026)

PR [#490](https://github.com/Kharn27/DoomRPG-RE/pull/490), [preuve P7ab](MILESTONE_MAPFLASH_V2_P7AB_PENDING_CYD.md). Candidat contextual `7e56343d1e1a7f7e9344b231fc0f30eea65e01b0`, CI push 46405368461 / PR 46405403048 SUCCESS. Boot SD open 10/241 appels, CRC-PASS552549us (P6c634962), BOOT-HIT977017us (1058306), FNV read308665–308699us/hash113620–113690us sur 599 lectures/2452554B. BOOT-ADOPT125804us, full HIT441085/441469us, HANDOFF17225us. Trois READY NULL, réserve min11364B, 48/48 RA2B flash SD=0, 3 BSP probes54093B, zéro erase/write/underrun, deux EXIT propres. RELEASE1397/2727/1376ms non apparié. P7b suite: accès mmap borné pour le FNV de lecture seule, CRC et proofs inchangés. Main audio `8eca2bd3ae931323c0fa215142fc33b843f5396f` intégré séparément, validation combinée requise.

---

## AUDIO-INTER R3 — CYD + CI PASS (30 novembre 2026)

PR [#489](https://github.com/Kharn27/DoomRPG-RE/pull/489), [milestone et preuves](MILESTONE_AUDIO_INTER_PENDING_CYD.md). Candidat firmware `3cd596d5b2f87488051c2b8eca6bd526630632bf`, CI push 46407956275 / PR 46407966749 SUCCESS. Menu → LOAD slot06 Entrance → M_INTER avant présentation du résumé → ACK avant BSP → Junction M_DEAD : PASS CYD et accord visuel utilisateur. Préstart INTER 1106ms, readyToPresentMs=66, 95998 frames consommées, zéro underrun/recovery/gapOver90us, ring16KiB unique, heap8 post-ring 47084 / largest32756, retour67872 à ACK, Junction ready=1. Garde post-ring 45KiB (46080), préflight et contiguïté inchangés. Chargement silencieux par design. Test borné à une transition, pas de boucle EOF, SOUND OFF ou faute de présentation matériellement exercés. Aucun changement de code post-test.

---

## MAPFLASH-V2 P6a–P6c — CYD + CI PASS (29 novembre 2026)

PR [#482](https://github.com/Kharn27/DoomRPG-RE/pull/482), [P6a](MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md), [P6b](MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md), [P6c](MILESTONE_MAPFLASH_V2_P6C_PENDING_CYD.md). Candidat P6c f9b7ef7b7e2c2dba49649bc8eccff715eaa2d17c, CI push 46252847406 / PR 46252851519 SUCCESS. CYD: fresh Entrance, LOAD Junction, transition Sector1; 4 SD plan scans 7222–7260us et 3 probes 7400–7467us, tous 241->10 appels File.read /4820B FNV3a51cc4d; 7 flash INDEX-BATCH 1973–2085us, BOOT-ADOPT inter-map125691us unique, 2 full HIT437468/437668us + handoff17042us, BSP flash54093B, 48/48 RA2B flash SD=0, trois READY NULL, réserve min11364B, zéro erase/write, audio sans underrun/recovery/drop observé, sortie propre. RELEASE1427/2789/1383ms. Pas de nouvelle sauvegarde ni fault injection matérielle. P6c firmware gelé; fusion autorisée, CI intégrée au main courant requise si avancé. Suite: audit des ouvertures SD ordinaires et coût de vérification payload, sans affaiblir CRC/FNV.

---

## MAPFLASH-V2 P6a–P6b — CYD + CI PASS (29 novembre 2026)

PR [#482](https://github.com/Kharn27/DoomRPG-RE/pull/482), [P6a](MILESTONE_MAPFLASH_V2_P6A_PENDING_CYD.md), [P6b](MILESTONE_MAPFLASH_V2_P6B_PENDING_CYD.md). Candidat bdf50752439e2b3c3689b06bc4c5b580085693e4 (signature P6b), CI 46179982789/46179986501 SUCCESS. Sept INDEX-BATCH 1846–1933us, 241->10 lectures de 4820B FNV3a51cc4d, BOOT-ADOPT119067us unique, deux HIT intégraux, HANDOFF18795us, trois probes BSP flash54093B, 48/48 RA2B flash SD=0, trois READY NULL, réserve min12016B, zéro erase/write, sortie propre. RELEASE 1693/2778/1369ms (non apparié). P6c (historique du lancement): lectures groupées index SD plan/probe, aucun skip de validation ni changement format. Main 4330ee099291bf3014454acd3c1754b4f12c6d04 intégré, CI et CYD combinés désormais PASS (voir P6c ci-dessus).

---

## PERF-GAME P6c — CYD regression PASS; final candidate (29 novembre 2026)

[Evidence](MILESTONE_PERF_GAME_P6C_CYD.md), #485 Draft, contextual tested HEAD `3f2a543925f4ce88f746317d35877488d00fe5f7`, push 46190206503 / PR 46190211564 SUCCESS. 48 COMPLETE, 237 delivered, 132/132 continuations, 27 AI14NOMOVE (fallback attack not witnessed), min ALIVE heap8 47064, 50 SFX, no audio drops/rejects/underruns/recovery, max publish gap476ms, 3 flash HIT no writes, two menu exits, no save, NULL invariants. Five strict matched presented scene keys preserve full/world FNV and geometry; worldUs differences -155..+58us, no isolated or material gain proven. P2 last periodic 32 skips, unknown0; P5c dueMismatch25/66, strictLate3, no first skip authority. Stop speculative renderer micro-optimization; retain exact P6b/P6c, leave replay/budget/input/core scheduling separate. No firmware change after test on this candidate.

---

## PERF-GAME P6b — CYD regression PASS (28 November 2026)

[Evidence](MILESTONE_PERF_GAME_P6B_CYD.md), #485 Draft, contextual tested HEAD `97bae0840731402431738799c11f9479f7b318ee`, both CI SUCCESS. Sector1 slot05 → menu → fresh Entrance → menu, 72 COMPLETE records, 332 delivered, 122/122 continuations, heap8 ALIVE min43452, 85 SFX, zero drops/rejects/underruns/recovery, max audio publish489ms, 2 flash HIT no writes, NULL invariants. Last periodic P2 22 skipped; P5c still rejects first-frame authority. Sector1 physical RA2B median world16258us (43 samples, no paired gain). P6c exact constant-depth visibility span candidate pending CI/CYD; #456/#457 closed not_planned; no new input/IA/audio/presentation policy. No new hardware claim.

---

## HELP-SCENE-R1 + starfield — CYD PASS (28 novembre 2026)

[Rapport](MILESTONE_HELP_SCENE_R1_PENDING_CYD.md), PR #486, candidat `97c41a8a47158f74c443a7318e54871e03cea50b`, CI push 46188498675 et PR 46188502706 SUCCESS. HELP pages 5/7 : véritable Entrance BSP CRC623f34e4, 480 segments, 144/144 colonnes, 8 matériaux, 3589 pixels murs + 6203 plans = 9792 pixels. Une miniature 19584 B, scratch transitoire9776 B, aucun owner gameplay. Les 17 pages atteintes, 3 taps à la dernière page bornés, zéro fallback/panic/underrun/recovery. Heap8 observé min45892 en HELP avec musique, 65796 stable après arrêt pendant 50s, largest19444. Cadence étoilée 188/189ms validée visuellement par utilisateur sur le candidat précédent; R1 accepté visuellement et fusion autorisée. Sortie/réouverture et START non capturés; libération test hôte uniquement. Les 3 icônes familiers manquantes restent hors périmètre. Aucun code firmware post-test.

---

## PERF-GAME P6a + AI14 A4 P11/P12 — test groupé CYD (28 novembre 2026)

[Rapport](MILESTONE_PERF_GAME_P6A_AI14_GROUPED_CYD.md), #483 + #481, candidat `ffc464db9940d94a85b2665644deb286d30aa586`, CI combinée SUCCESS. 46m58s, 795 COMPLETE, 395 membres, 26/26 continuations, heap8 min41588, 658 SFX sans drop, zéro underrun, trois flash HIT sans écriture, deux SAVE, sortie propre. Régression globale PASS; gain P6a non mesuré, P11 fallback/P12 nouvelles attaques non observés directement. #484 EV_INCSTAT scientifique Junction confirmé; #473 flash visuel carte jaune/Troop signalé, causalité non prouvée. Aucun changement firmware post-test.

---

## PERF-GAME P5c — diagnostic CYD PASS; first-goal expansion rejected (28 November 2026)

[Evidence](MILESTONE_PERF_GAME_P5C_CYD.md), tested `94f7fe5666bb6774f65bd50d6ceb3aaf525bba2a`. 94 turns, 681 members, 280 exact rollbacks, 29 strict confirmations/585 first, four changed FNV, seven late, 119/213 phase-only mismatches, one of two cross-leaf mismatches. No new skip authority; P2 unchanged. Heap8 minimum47440, zero music underrun, two SFX drops (#382). Prioritize exact intra-frame renderer work instead of broad first-goal reuse. Integrated AI14 main needs regression validation.

---

## GAME-AI-14 A4 P11–P12 — CI PASS, validation matérielle progressive (28 novembre 2026)

PR [#481](https://github.com/Kharn27/DoomRPG-RE/pull/481), issue #474. [P11 résultat CYD](MILESTONE_GAME_AI14_A4_NAV_P11_PENDING_CYD.md), [P12](MILESTONE_GAME_AI14_A4_NAV_P12_PENDING_CYD.md). P11 `e3afd4165f5bcf428c5a0e920cc5892c1c1787a8`: log 172725, 73 tours non vides terminés, 12/12 continuations, 41 NAV, six attaques ordinaires, Imp218→baril271 dégâts34 joueur 29/17→12/0 et attaquant touché par rayon, 3 flash HIT sans écriture, zéro underrun/recovery, heap8 min47488, menu sans sauvegarde. Aucun témoin direct AI14NOMOVE/FALLBACK. P12 `cd50a30309e572385053d3e148cd00afea707f97`: admission des armes 2/3/4/12/13/14 et projectile204 Imp/Malwrath, transaction de baril partagée, oracle 28 variantes, CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46165836330) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46165840477) SUCCESS. Fusion autorisée explicitement avant le long gameplay P12; **P12 CYD reste à confirmer**, pas de changement de politique d'IA (y compris auto-dégâts par explosion). Projectiles non possédés, autres destructibles, traversée de refill pendant planification et #473 restent ouverts. Intégration du main MAPFLASH P5a `7ac080687f25cecdc73a52d59fca90f09e335d61` sans collision de fichiers, CI combinée requise avant fusion.

---

## PERF-GAME P5a–P5b — diagnostic CYD + CI PASS (28 novembre 2026)

PR [#480](https://github.com/Kharn27/DoomRPG-RE/pull/480), candidat `81783c971822889a20feaacff015a099e99aace5`, [P5a](MILESTONE_PERF_GAME_P5A_CYD.md), [P5b](MILESTONE_PERF_GAME_P5B_CYD.md), CI push 46155284467 / PR 46155290762 SUCCESS. Mutation réelle activation/révélation/visite, latch conservateur reset/restore, masque avant/après et oracle hôte des vrais propriétaires. P5b Sector1: 102 tours, 801 actions, 151 chaînes, 302/302 rollbacks, dernier relevé 1067 builds spatiaux sans échec; heap8 initial48780, HIT flash sans écriture, sortie propre. 45/45 candidats stricts concordants (707 premiers), 455/832 égalités FNV coût observé 36.499s dont 19.077s LCD; aucun premier rendu supprimé, aucun gain revendiqué. 114 SFX joués, 5 drops/rejets (#382), musique zéro underrun/recovery; pas de PASS audio intégral ni attribution à P5b. Consolidation diagnostique autorisée, code testé gelé. Priorité : témoin indépendant du dernier déplacement, propriétaires exhaustifs, commit LCD et phases; fail-closed, aucun skip fondé sur FNV seul.

---

## MAPFLASH-V2 P2–P5a — CYD + CI PASS (28 novembre 2026)

PR [#479](https://github.com/Kharn27/DoomRPG-RE/pull/479), issue #476. Candidat matériel `0b2884056d6e7c7b5c24d7573bbe7d45200a5d67` (signature P5a, SHA contextuel). [P5a verdict](MILESTONE_MAPFLASH_V2_P5A_PENDING_CYD.md), [P4b recovery](MILESTONE_MAPFLASH_V2_P4B_PENDING_CYD.md), [P4a CRC](MILESTONE_MAPFLASH_V2_P4A_PENDING_CYD.md), [P3 BSP](MILESTONE_MAPFLASH_V2_P3_PENDING_CYD.md), [P2 handoff](MILESTONE_MAPFLASH_V2_P2_PENDING_CYD.md). Deux BOOT-HIT avant DATA en 1057932/1057985 us, CRC 241 fichiers/2452554 B, 5 CRC-REUSE, 5 HIT + 1 HANDOFF 18857 us, 3 probes BSP flash 54093 B, 0 erase/write, 96/96 RA2B flash sdRangeUs=0, 5 sessions NULL, 4 EXIT, Options/Help, audio sans erreur observée. RELEASE Entrance fresh 2015 ms, LOAD Entrance 2183 ms, Junction 2861 ms, transition Sector1 1724 ms, LOAD Sector1 3630 ms (captures non appariées). Marge RAM minimum 10772 B; surcoût temporaire startup ~4364 B résorbé avant gameplay. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46161820112) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46161824059) SUCCESS, builds normal/inverted. P4b fault matrix hôte PASS; pas de coupure physique ni nouveau SAVE testé. Main edff65dcfcdc0765a45f6f79e946a243a040a2ef intégré sans collision de fichiers, CI combinée requise par protection. Pas de changement firmware MAPFLASH post-test. Suite proposée: audit de la durée de vie de la preuve boot et de la fermeture File SD, première lecture BSP après menu cleanup et répétition FNV; pas de suppression de vérification sur simple égalité de hash, aucun changement des overrides SD.

---

## GAME-AI-14 A4 navigation P1–P10 — CYD PASS (28 novembre 2026)

PR [#475](https://github.com/Kharn27/DoomRPG-RE/pull/475), issue #474. [P10 matériel](MILESTONE_GAME_AI14_A4_NAV_P10_PASS.md). Candidat testé `265b5d2a3cf6f9db688c53deaa115910234f7d5e` (SHA contextuel, non embarqué). Premier Imp projectile weapon15 → baril type12/sub1 : cible, projectile, explosion native, rayon ordonné, décès, aucun tour supplémentaire ni consommation ammo. Log 164723 : Imp218→baril271 tile570, joueur602, 25 HP + 25 armure théoriques, 27/19→0/0, death arm, RESOLVED probe4. 27/27 continuations, 92 NAV, quatre HIT flash sans écriture, zéro underrun/recovery, retour menu sans sauvegarde. Navigation: oracles C du legacy sur géométrie capturée, corrections source sentinel, lignes type9, coordonnées planes et exception LOS; oscillations originales observées, pas de politique anti-retour introduite. Autres destructibles, fallback attaque sans mouvement et #473 restent ouverts. CI intégrée requise; aucun flash supplémentaire pour les corrections de tests seuls.

---

## PERF-GAME P4a–P4m + STORE-HUD — consolidation CYD + CI PASS (28 novembre 2026)

Branche `agent/esp32-perf-game-p4`, candidat firmware `305cc401b8986d73c474afb1f0e9205f9937bd25`, CI [46141792752](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46141792752) SUCCESS, base MAPFLASH-V2 main `07e1557050394fe84a7f029eb0ffd69a20d215a4`. [P4m et preuve intégrée](MILESTONE_PERF_GAME_P4M_PENDING_CYD.md), [P4l](MILESTONE_PERF_GAME_P4L_PENDING_CYD.md), [STORE-HUD](MILESTONE_STORE_HUD_CLOSE_PENDING_CYD.md). Optimisations retenues : masques sprite SWAR/CLZ, logs activation compacts, runs plane LRU/pixels, topologie FNV préfixe immuable et recount évité pour relink tile-only, tri sprite dense exact, collecte plane par groupes. P4g mesure égalité FNV sans autorité de skip. P4h rejet RAM/audio et P4i rejet lease/oracle : changements expérimentaux retirés. Correction HUD store via repaint live avant world render, refus validé CYD, achat couvert hôte uniquement. Dernier test Sector1 V11 : 24/24 tours, 180 actions, 40 chaînes, 80/80 rollbacks, 260 builds spatiaux sans échec, MAPFLASH-V2 HIT 0 erase/write, 48 frames flash SD=0, heap8 en jeu48884, 14 SFX sans underrun, EXIT propre. Pas de gain P4m chiffré isolé, pas de transition/nouveau SAVE dans cette dernière capture. Priorité suivante : réduction de redraws prouvés, réutilisation bornée de travail renderer, analyse coûts publication; ne pas réintroduire cache de lignes P4h ni élargir les leases sur simple égalité FNV. Fusion proposée, non exécutée.

---

## MAPFLASH-V2 P1 — cache PAK intégral, PASS CYD (28 novembre 2026)

PR [#477](https://github.com/Kharn27/DoomRPG-RE/pull/477), issue #476, [milestone](MILESTONE_MAPFLASH_V2_P1_PENDING_CYD.md). Candidat matériel `447f7076d538d025feabaeeb760e814dcf3240f4` (SHA contextuel). DMF2 v2 : index + payload complet, 13 BSP, aucun changement partitions, offset direct, invalidation header avant erase puis marker de commit dernier. 2 465 792 / 2 752 512 B alignés, marge 280 Kio, L1 15 Kio inchangé. 1 BUILD + 6 HIT (2 après reboot), FNV index 3a51cc4d/payload 4eb90778 stables, chaque HIT 2 457 374 B vérifiés, zéro erase/write; 96 RA2B frames flash sdRangeUs=0, six sessions NULL invariants, musique/SFX et LOAD V11. Junction→Sector1 1859ms contre V1 14307ms (captures non appariées). Pas de nouveau SAVE confirmé ni coupure en cours de build; CRC source individuel non-BSP et HELP hint restent limites. Après test correction test hôte extraction P2Z uniquement et docs, aucun changement code firmware. Fusion autorisée par utilisateur; CI finale requise.

---

## PERF-GAME P3b–P3n — consolidation CYD + CI PASS (28 novembre 2026)

PR [#472](https://github.com/Kharn27/DoomRPG-RE/pull/472), candidat `31277b70e4cf29c1149aeef21ba9a6efc4f25e28`, double CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46124985875) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/46124991136) SUCCESS. [Rapport P3n](MILESTONE_PERF_GAME_P3N_PENDING_CYD.md). Sector1 slot05 puis Entrance neuve: 34/34 tours non vides, 270 actions, 120/120 continuations Phantom exactes, 26 préfixes vides par contrat, 37 SFX sans rejet/underrun, 12 portes, 10 pickups, deux EXIT propres, NULL invariants. Optimisations cumulées P3b–P3n sans changement volontaire des règles gameplay, validation transactionnelle maintenue. Le renderer reste dominant (75.47% de la phase mouvement échantillonnée), pas de benchmark apparié. Limites #473/#382 et IA historiques ouvertes. Accord utilisateur de consolidation; candidat code gelé après test.

---

## PERF-GAME P2–P3a — PASS consolidation CYD (27 novembre 2026)

PR #464, candidat intégré `99326ee5f9cb08c1f46562b3a19305840deaecdc` (SHA contextuel, absent du Serial), CI push [45908410747](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908410747) et PR [45908419098](https://github.com/Kharn27/DoomRPG-RE/actions/runs/45908419098) SUCCESS. Optimisations conservées: reuse borné des continuations invisibles, coalescence cosmétique, sprite/wall/PAK, FNV byte-exact, lampe physique du tour ennemi, cache compact 18088B/15360B/256 entrées (1024B récupérés), frontière large O(1). Aucun changement gameplay volontaire ni relaxation des réserves audio.

Capture `platformio-device-monitor-261127-000417.log`, 1398363 B, 10171 splitlines, SHA256 `25b6d3d04937f45721b772d9b1d289cecf99ac9777566e26179bdd9b64d84deb`. Uptime final1062952ms; cinq sessions READY (Entrance neuve, Junction slot01, Sector1 transition, Sector1 slot05 et slot02), toutes shapeData/mediaTexels NULL et cache18088B. 253/253 tours non vides (192 membres délivrés), 44 tours préfixe vide sans COMPLETE par contrat, 25 chaînes Phantom, 47/47 plans/commits, 23 fins à trois goals + 2 attaques anticipées, 12 defers subtype10 historiques, 9 blocages input combat. Tous compteurs différentiels publiés à zéro mismatch/failedBuilds; P2CLEAN dernier snapshot192 renders/64 rejectedBoth/45 continuations/12 skips/unknown0 (cumul intersessions). Audio cinq prestarts ready=1 failClosed=0; Entrance post-ring47940B (836B au-dessus seuil47104), heap8 jeu minimum observé41968B après allocations paresseuses; Junction56628, Sector1 47308/48536/48616B. 268 SFX joués (207+4+34+23+0), zéro rejet/overflow/cursor gap/drop/underrun/recovery; 2 gaps publication >500ms (567/506ms), cinq handoff discards cumulés, pas de coupure observée par compteurs. Menu thème0->1 sauvegardé. Slot02 V11 5604B écrit atomiquement puis restauré (player e34d854d, arena82d2ee25, script b58c82cd, lines ed9a8949, textures46fe54be, resources31, removal2ce1b85f, automap056a8ee6, monsters c4a8a79f, topology77847780, positions b5857d03, activation264ba559); exit sans nouvelle écriture, menu et musique relancés. Aucun DIAG/FAILED/crash. Six TOUCHFEEDBACK SKIP overlay-unavailable en menus, inputQueued=yes fatal=no; pas de preuve visuelle directe de la lampe sur cette capture (P2V utilisateur confirmé). Aucun benchmark global apparié, replay #447 et limites IA subtype10/death restent ouverts. Autorisation utilisateur de fusion explicite après PASS; documentation seulement après test. Détails et historique: [milestone P2–P3a](MILESTONE_PERF_GAME_P2A_PENDING_CYD.md).

---

## GAME-AI-14 A4-P3 — continuation player sentinel, PASS CYD non-régression (26 novembre 2026)

PR #469, candidat `6407ae825a828b2f344653ab1e1bb62def49a5f8` (attribution contextuelle, SHA absent du Serial), oracle 4480 plane cases + 48 sentinel Game_trace differential + 3 failClosed + 1 maskExcluded PASS, build classic CYD PASS in both jobs; push CI 45898504525 SUCCESS, PR CI 45898507499 in_progress/pending. Capture `platformio-device-monitor-261126-223127.log`, 237614 B, SHA256 `afac90dc7a99e4771d09684aa51195e231351f6c3c0000a5069258d8823b853b`. Sector1 slot05 V11: 26/26 tours, 173 membres délivrés, 26 chaînes (21 sprite83, 5 sprite202), 50/50 continuation plans/commits, 25 fins à trois goals + 1 attaque anticipée (l.921–955, 3 shots, RNG rollback/commit), zéro DEFER continuation. 0/50 destTile égale tile du joueur calculée depuis target= du PLAN. 28 AI14PLANE, 244 clear/13 blocked (sprite183 16, sprite202 12). Pas de compteur sentinel spécifique : preuve de la protection par oracle, CYD non-régression et absence d'overlap observé seulement. 20 NO-MOVE et 21 subtype10 defer historiques. Heap8 preaudio 68988, marge 11644, NULL invariants, 0 underruns/queueOverflow/audibleSfxDropped, 3 handoffDiscarded menu, saveWrite=no. Aucun nouveau SAVE, subtype13 non testé. Aucun changement code après test.

---

## GAME-AI-14 A4-P2 — #439 special planes, PASS CYD ciblé (26 novembre 2026)

PR #468, candidat `b8d7ba274f7714ac3604c55d340d7b4f3a2120a0` (attribution contextuelle, SHA absent du Serial), double CI SUCCESS 45874041089 / 45874035578. Capture `platformio-device-monitor-261126-191704.log`, 220154 B, SHA256 `df83286d390a8ad1107dea3ec55d658638c023d70857e0163eb3d8a5b8a74888`. Sector1 V11 slot05, 20/20 tours, 135 membres délivrés, 30 chaînes (15 sprite83 / 15 sprite202), 55 plans et 55 commits, 27 fins à trois goals + 3 raccourcis attaque, 0 defer continuation. 39 AI14PLANE tous sprite202 : first 14 plans / 135 clear / 6 blocked ; continuation 25 plans / 234 clear / 18 blocked ; tous status=1. Exemple l.745–758 : 305→306→305→306, deux consultations bloquantes et deux commits, l.654–664 : 274→306→305 puis attaque anticipée. Compteurs de consultations, pas d'entités distinctes. Legacy Entity_aiMoveToGoal l.576 : 3 goals pour 4/13, sinon 1 ; interpolation native encore différée. RAM preaudio 68988 B, marge 11644 B, 8 B statiques P2, NULL invariants, audio underruns/overflow/dropped=0, retour menu saveWrite=no. PASS borné au défaut #439, pas validation globale des lignes, du subtype13, ni nouveau SAVE/LOAD. Aucun changement code après test.

---

## GAME-S1 P1 — #444 humains SHOW/HIDE persistants, PASS CYD (24 novembre 2026)

[PR #463](https://github.com/Kharn27/DoomRPG-RE/pull/463) / [issue #444](https://github.com/Kharn27/DoomRPG-RE/issues/444). Code candidat `59bb22b5ca335ead1b70c93dd1b12ae2a831e6a2` (attribution contextuelle, SHA absent du Serial), double CI code SUCCESS. Capture `platformio-device-monitor-261124-225956.log`, 997947 octets, SHA256 `2f79d12e80d126f7153e79b3c1166be44a7b871a289c56737fad021ba4e8050b`. Anciens V11 Sector1 slot05 et Junction slot01 lisibles avec LEGACY-HUMAN-GAP. Nouveau parcours depuis Junction : event24 RESUME show=2 hide=1 state=2 removed=3 (l.6376). Slot10 SAVE l.6746 puis RESTORE l.6886–6892 : 71=50 ennemis+15 destructibles+6 humains, topology FNV 18480139, script 75146bda, monsters 587abced, positions 8eee31f0, activation 9b1760b0, player 3d841e95 identiques, exact=yes. MOVE 646->647 committed=yes l.7064, utilisateur confirme absence de duplication après LOAD. HEADROOM_OK, NULL invariants, retour menu propre. PASS borné Sector1 ; pas de second SAVE post-LOAD dans cette capture, identité exacte des sprites non décodée du PAK. Layout V11 5604 B / topology 816 B inchangé, lecture ascendante uniquement : anciens firmwares ne restaurent pas le nouveau scope. Capacité 100 et audit autres cartes restent #380. Aucun changement code après test.

---

## MONSTER-DEATH-P1 — conséquences de mort natives partagées, PASS CYD borné (24 novembre 2026)

[PR #452](https://github.com/Kharn27/DoomRPG-RE/pull/452) / [rapport matériel](MILESTONE_MONSTER_DEATH_P1_CYD_PASS.md). Direct et radius baril partagent `prepareDeathAfterXp` : choix sonore puis un mot RNG drop, transactions existantes conservées ; douleur P2, mort P5, gib 5091 P3. Code candidat `a4bcaf247fe8f5ecf76c9ba2fb9674c0755c1a58`, double CI code SUCCESS. Capture CYD `platformio-device-monitor-261124-094612.log` : deux barils (5099 P2, 5076 P5 après commit), trois gibs 5091, drop live, HEADROOM_OK, NULL invariants, retour menu propre et zéro overflow/gap/audibleSfxDropped. Retour auditif positif. 5095, chaîne multi-barils et familles spéciales non validés dans cette capture. Post-test docs-only.

---

## WALL-SD-P1 — c.bmp SD au LOADING, e.bmp PAK, PASS CYD (22 novembre 2026)

[PR #434](https://github.com/Kharn27/DoomRPG-RE/pull/434) / [rapport](MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md). Le log matériel `platformio-device-monitor-261122-185034.log` (SHA256 `b758888db044859d4e03d47fee55d392927dc710c450f89519a3c188a39e5df9`) confirme `c.bmp` depuis la SD au premier cadre et sur toutes les frames de LOADING, `e.bmp` BMP4 du PAK à l'intro, police `a.bmp` thématisée, `M_IN_CIT` et `M_STALKS` 0 underrun et `RAMBUDGET HEADROOM_OK`. Le fichier `e.bmp` SD 8bpp à transparence réparée est conservé bit à bit ; il est seulement désactivé à l'exécution pour ce comparatif. Un incident audio indépendant survient dans l'aide du menu (`M_DM2TTL` 13633 underruns), à surveiller. PASS code HEAD `fef1c4c525c67d9709f41f676bd9950b0fd38457`, deux workflows SUCCESS ; modifications post-PASS docs-only.

---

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

## ARCH-RC24 — « FINISH HIM » : 0 wrapper GNU DoomRPG production (22 novembre 2026, PASS CYD borné)

[Rapport hardware / limites / suivi](MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md), [PR #414](https://github.com/Kharn27/DoomRPG-RE/pull/414). Depuis main intégrant AUDIO-LOAD-V11 #415 (`826780ff72f43819945d5e1e8028935163a5cc1e`), la dernière API sous GNU `--wrap`, `Esp32PlatformVideo_present`, est **une façade C native permanente** : suppression one-shot puis filtre loading/WAIT_STATS/LEVEL UP puis `EspNativeGameplayActionEngine_present()`; les owners directs emploient `Esp32PlatformVideo_presentBase()` / `EspNativeGameplayActionEngine_presentBase()` sans interposition. **0 GNU wrapper DoomRPG production/trace/inverted, 3 diagnostics bringup**, sans nouvel allocateur, ZIP, map-wide heap, copie du framebuffer ou changement du LCD. Candidate code `9c529dc9bdd95b07b298e7ee13e8ae26812ec9f6`; 14 mutants sur corps C réels et quatre ELF vérifiés ; double CI combinée [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983817913) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983821696).

Le vrai classic CYD `esp32-cyd` (capture `platformio-device-monitor-261122-052553.log`, 4150 lignes / 478175 B / SHA256 `71110bfef9c23bf3e5552ee07733028b22ad1237990f383b8288adfade4714bb`) : 99 animations finalisées, 10 portes (dont cinq fermetures différées HOLD/RELEASE), 24 pickups et miniatures, 16 dialogues, 5 combats et 5 ripostes, EXIT→LOAD V11 slot04→EXIT, deux HEADROOM_OK et reset `empty=1`, `shapeData/mediaTexels=NULL`, aucune panne. **Musique LOAD de #415** confirmée `ready=1 failClosed=0`, `M_STALKS.wav heap8=48568 après ring`, 0 underrun/recovery sur 5 terminaisons audio, SFX non perdus. **Limites :** `WAIT_STATS`, `LEVEL UP` et CHANGEMAP non joués ; pas de SHA firmware dans Serial, test matériel borné.

Deux constats d'amélioration indépendants de RC24 : [#419](https://github.com/Kharn27/DoomRPG-RE/issues/419) SFX premier Shotgun retardé après aide (pack lease), [#420](https://github.com/Kharn27/DoomRPG-RE/issues/420) petite latence ressentie et potentiel coût police Doom SD, déjà visible avant RC24 ; comparaison non contrôlée, besoin A/B. **Ne pas modifier RC24 pour ces pistes.** Gel du code après PASS ; clôture docs-only puis double CI finale, PR merge-ready sans merge automatique.

---

## FIRE-VIS-P1 — feux additifs et limites de validation (22 novembre 2026)

Le premier correctif de fidélité visuelle ([PR #417](https://github.com/Kharn27/DoomRPG-RE/pull/417), [issue #416](https://github.com/Kharn27/DoomRPG-RE/issues/416)) conserve les chemins BSP, les masques et la composition native existants : les entités **eType 10 non-CROSS** utilisent le mode **7 additif**, tandis que tous les autres modes restent inchangés. La lumière est un *sprite additif* sur le framebuffer, **pas** un éclairage dynamique des murs. Les lampes legacy 131 → 144 et 135/140 → 136 ont déjà leur compagnon glow natif ; l'ID 137 est intrinsèquement additif. La preuve d'exécution des halos nécessite un parcours où les compteurs `glows` sont non nuls : le test CYD du 22/11/2026 n'en contient aucun. Ne pas conclure à leur absence ni à leur validation.

**Validation CYD bornée :** `platformio-device-monitor-261122-044800.log` (SHA256 `4c877e17827ef928c17abde0ff499fc8b0a53020dbe8a1b27e2594c6695b4709`) + retour visuel utilisateur positif, quatre feux supprimés, deux contacts de danger, un passage de tour dangereux, transitions/porte et EXIT opérationnels, `HEADROOM_OK` et ressources `shapeData/mediaTexels=NULL`. **Audio (historique avant fusion #415) :** cette ancienne session avait LOAD → `M_STALKS.wav` → `FAIL-HEAP`, `PRESTART ready=0`. La PR #415, maintenant fusionnée dans `main`, a corrigé ce garde et validé séparément la musique sur CYD (`PRIMING heap8=48568`, `PLAY`, `PRESTART ready=1`). Le firmware combiné FIRE-VIS-P1 + AUDIO-LOAD-V11 n'a pas été testé sur CYD par ce log. Aucun fingerprint du firmware dans Serial. Le PAK source des phases 0..3 n'a pas été inspecté ; FIRE-VIS-P2 reste dédié à leur distinction et leur présentation, sans changement du rythme dans P1.

Pour tester les plafonniers : identifier dans une map un sprite ID 131, 135, 137 ou 140 visible, obtenir `glowPixels > 0` / `glows > 0` si applicable, confirmer l'occlusion et le masque contre différents fonds et mesurer heap8/largest8 sur `esp32-cyd` normal. Ne pas généraliser un effet lumineux nouveau hors des règles du legacy.

---

## AUDIO-LOAD-V11 — musique native conservée après restauration V11 (21 novembre 2026, CYD PASS borné)

[Rapport matériel complet](MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md), [PR #415](https://github.com/Kharn27/DoomRPG-RE/pull/415). La régression précédente de `M_STALKS.wav` sur MENU LOAD V11 provenait vraisemblablement du garde **post-ring** : l'ancienne limite de **49 152 B** rejetait un budget de **48 568 B**, désormais **mesuré** en hardware. Le seul seuil abaissé est la réserve libre après ring à **47 104 B (46 KiB)** ; ring audio INTERNAL/8BIT de **16 384 B** constant, seuil de bloc libre contigu de 16 KiB inchangé, préflight original et fail-closed conservés. `esp_audio_entrance_heap_guard.h` contient la politique C pure (pas de nouveau runtime audio ni d'accès ZIP) ; `audio_load_v11_heap_guard_host.py` la compile et teste bornes/aléas/**13 mutants**. Code testé `d8e81d3315f023beccf49dcafbf70dde5857af8f` ; double CI code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904289067) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904292214).

Sur le vrai CYD sans PSRAM, capture `platformio-device-monitor-261121-143238.log` (2565 lignes, 308501 B, SHA256 `2b91d882d0eafb1093d1b5c7c4769ffe6e13dc5b6a624d7fd6ceda1a8eeef309`) : START→Entrance musique OK ; EXIT→MENU LOAD slot04 V11 `restored-exact` ; `WAV_OK → PRIMING heap8=48568 largest8=31732 → PLAY → PRESTART ready=1 failClosed=0`, puis STREAM actif ~44 s avec `underruns=0 recoveries=0`, 34 SFX mixés, deuxième EXIT et menu music OK. 2 resets `empty=1`, `shapeData/mediaTexels=NULL`, pas de panic/WDT/FAIL-HEAP. Deux dépassements `gapsOver90us` et un `maxPublishGapMs=513` sans underrun : surveiller, ne pas assimiler à une coupure. Une seule reprise LOAD attestée par la capture ; ni test de LOAD consécutifs, ni SHA exact du binaire dans Serial. Après PASS, **modifications docs-only**, CI finale du HEAD documentaire à valider. RC24 dewrap #414 reste distinct. Pas de fusion automatique.

---

## ARCH-RC23 — transaction renderTurn directe, un dernier GNU wrapper (21 novembre 2026)

[Rapport et limites](MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md), [PR #410](https://github.com/Kharn27/DoomRPG-RE/pull/410). La feuille `EspNativeGameplayFrame_renderTurnBase` rend sans orchestration de portes ; la façade native `EspNativeGameplayFrame_renderTurn` reprend le comportement transactionnel de l'ancien `__wrap_` avec HOLD/RELEASE différé, gestion d'échec/rollback, présentation des frames, publication d'événements et SFX. Aucun alias `__real_` pour cette API, ni modification du présentateur LCD. **1 wrapper production** `Esp32PlatformVideo_present` reste, plus 3 diagnostics bringup. Oracle 20 mutants, audits quatre ELF, double CI SUCCESS sur code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899400332) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899406314).

**Preuve CYD bornée** `platformio-device-monitor-261121-122913.log`, 3296 lignes, 118 animations, 19 portes, pickups, dialogues, combats, EXIT/LOAD V11/EXIT, 2 HEADROOM_OK, 2 RESET empty=1, 2 retours menu, son sans underrun ; `shapeData/mediaTexels=NULL`. Une latence audio `gapsOver90us=1` est observée sans underrun ; aucune identité firmware exacte dans Serial. Après test docs-only. Prochain objectif **RC24 zéro wrapper production** en préservant l'ownership de `Esp32PlatformVideo_present` et les inhibitions de présentation de chargement/transition/menu.

---

## ARCH-RC22 — façade explicite MOVE/HUD (21 novembre 2026, PASS CYD borné)

[Rapport matériel / limites](MILESTONE_ARCH_RC22_PLAYER_HUD_FACADES.md), [PR #409](https://github.com/Kharn27/DoomRPG-RE/pull/409). La sémantique de commit de mouvement provient désormais explicitement de `EspPlayerView_commitPreparedMoveBase()`, puis de `EspPlayerView_commitPreparedMove()` dans PlayerResources : la lease pending de pickup n'est armée qu'après succès, annulée lors du commit inverse exact ; le dispatcher conserve les barrières EXIT/ENTER/rollback. Le HUD retenu brut est `EspNativeGameplayHud_viewBase()`; `EspNativeGameplayHud_view()` dans PlayerResources superpose depuis le PlayerState vivant, dans l'overlay BSS déjà présent, HP/armure/arme/munitions et retourne la base sans modifier le retained si indisponible. Aucun alias GNU `__wrap_/__real_` pour ces deux APIs, les anciens aliases pickup sont supprimés. Les seuls wraps DoomRPG production sont `EspNativeGameplayFrame_renderTurn` et `Esp32PlatformVideo_present` ; le bringup en conserve en plus 3 de diagnostic. Pas de retouche de la présentation physique ni de la stratégie de redraw.

Oracle hôte : 12 vrais corps C / 15 mutants rejetés ; quatre ELF compilés, symboles et appels directs audités, double CI de code SUCCESS [push #44892241255](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44892241255) et [PR #44892246962](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44892246962). CYD normal : log `platformio-device-monitor-261121-111456.log`, 3864 lignes, 107 previews MOVE/TURN, 30 pickups, 16 portes dont 8 HOLD/RELEASE, 8 combats, 5 drops, reprise LOAD V11, 2 sorties SYS propres, 2 HEADROOM_OK, FIFO musique sans drop/underrun. SHA firmware non sérialisé ; pas de SAVE neuve ou franchissement Pinkie de porte prouvé. Deux annulations de chaîne létale tonneaux `BARRELRADIUS` **préexistantes** restent documentées en [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371). Poursuivre les wrappers `renderTurn` et `present` dans un milestone distinct, avec tests de transactions et priorité à la sûreté des probes.

---

## ARCH-RC21 — lectures de sprites et admission BSP directes, 4 wrappers production

[PR #405](https://github.com/Kharn27/DoomRPG-RE/pull/405) ; [milestone avec test vrai classic CYD](MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md). `EspMapRuntime_getMapSpriteBase` restitue le sprite BSP immuable (5 octets) ; `EspMapRuntime_getMapSprite` expose sa composition native crate/consumed/monster-position/pain/death/corpse. `EspNativeBspVisibility_mapSpriteVisibleBase` fait uniquement l'admission pure via `ReadOnly`, et `EspNativeBspVisibility_mapSpriteVisible` ajoute l'activation après vérification raw/topologie. Les previews n'activent jamais les monstres. Retrait de **2 interpositions supplémentaires (6→4 production, 9→7 bringup)** ; les 4 restantes protègent `renderTurn`, `Hud_view`, `PlayerView_commitPreparedMove` et `PlatformVideo_present`. Six vrais corps C et 14 mutants adversariaux ; double CI du code final [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639511612) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639515680), quatre ELF et tests historiques SDL.

**Hardware réel 21 novembre 2026 :** 2 180 lignes / 287 798 octets de Serial `platformio-device-monitor-261121-100048.log` (SHA256 `6be1918aee22418e1f101b84bca0707efe49fee88c9b8a9d56bf0973a3cf945d`). NEW GAME/Entrance puis LOAD V11 slot04 ; 56 previews, 6 portes complètes dont 3 fermetures différées, 3 dialogues, 33 tours de monstres, activation BSP du monstre 322, trois attaques dont une mort/cadavre/drop, deux ripostes, deux retours menu avec reset complet. **2 HEADROOM_OK (marges8 17092/16276 B), 5 AudioIntent audits zéro perte, zéro underrun/recovery, aucun panic/WDT**, mais un cumul `gapsOver90us=1`. **Limite :** le test physique n'a pas montré de `MONSTERMOVE COMMIT` de Pinkie ; la vérification du déplacement BSP et du cadavre déplacé repose sur les oracles hôtes, pas sur une observation matérielle directe. Pas de SHA firmware dans Serial. Après test : documentation seulement et double CI de la documentation avant fusion.

---

## ARCH-RC20 — lectures topologiques directes et confirmation SFX legacy

[PR #403](https://github.com/Kharn27/DoomRPG-RE/pull/403) ; [rapport et trace CYD](MILESTONE_ARCH_RC20_TOPOLOGY_READS.md). Les getters canoniques `EspMapSpriteTopology_getEntityBase/getVisualStateBase` n'appellent jamais les projections ; ActionEngine applique la suppression et les caisses, ProjectionOverlay applique les ressources/consommés et l'attaque, puis MonsterCombat exporte les noms publics inchangés avec mort/cadavre/gib/pain. **6 wrappers production, 9 bringup**. CrateState doit lire `getEntityBase` pour éviter la récursion ; `renderTurn` et ses transactions restent protégés. Double CI code SUCCESS (push #44630600220, PR #44630615163), 9 corps C réels/14 mutants + 4 ELFs.

Test vrai classic CYD `platformio-device-monitor-261119-235308.log` : 79 previews, 10 portes complètes dont 5 différées, 8 dialogues clos, 40 séquences monstres, combats/morts/drops, chargement V11, 2 resets/menu propres et RAM HEADROOM_OK, AUDIOINTENT audits zéro overflow/drop, aucune musique underrun/recovery. **Zombie `alt=1 weapon=3` → SFX 5047** : correct dans `EntityMonster.c` (`Attack2`) et `Combat.c` (son associé au bit d'attaque alternative), pistolet `Attack1=5046` seulement si `alt=0`. Aucun changement audio, aucun bug RC20. Une mesure `gapsOver500Ms=1` sans underrun ; ne pas la masquer. Après capture : modifications docs-only, attribution du SHA code par contexte, intégration/CI final à vérifier avant mise en revue.

---

## ARCH-RC19 — lectures BSP dynamiques sans GNU wrappers

[PR #398](https://github.com/Kharn27/DoomRPG-RE/pull/398) ; [preuve hardware et limites](MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md). Les getters publics `EspMapRuntime_getLine` / `EspMapLineState_view` conservent la composition scoped renderer ; les feuilles immuables/mutables `Base` remplacent les `__real_` sans refaire la mécanique `renderTurn`. **8 wrappers production, 11 bringup** ; vrai CYD : NEW GAME + LOAD V11, 44 previews, 4 portes complètes, 2 HOLD→RELEASE, 2 resets propres, 2 HEADROOM_OK, 5 audits FIFO sans overflow, zéro underrun/recovery, une seule mesure `gapsOver90us=1`. Premier CI échoué sur le harnais historique périmé et corrigé sans changer le firmware : final CI à confirmer avant merge. Attribution firmware par contexte seulement, pas SHA dans Serial.

---

## ARCH-RC18 — PAK/flash et callback tactile sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #395](https://github.com/Kharn27/DoomRPG-RE/pull/395), [rapport CYD](MILESTONE_PR395_ARCH_RC18_TRANSITION_HANDOFFS_CYD_PASS.md). Base initiale `95ba27cfd486639f8a03e324aedd380956b21388`, HEAD code `69158c99ce63c24f95de940641bc88b4f81e52ca` ; retrait de `--wrap=EspAssetPack_residentBegin` et `--wrap=PlatformInput_setTapCallback` : **12→10 production, 15→13 bringup**. Façades propriétaires explicites → feuilles `Base`, oracle host vrais corps C++, branche refus/rollback PAK et gate WAIT_STATS ; double CI code [push 44533381922](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533381922) / [PR 44533391533](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533391533), **SUCCESS 218/218 chacune**.

**CYD réel :** `platformio-device-monitor-261119-145206.log` (**2957 lignes, 389231 B, SHA256 `a0a54972b34acf643123a21f37a861995c5fd0d83ff004cbc684d72b72d84ab2`**). Options/Back double tap → NEW GAME/INTRO/Entrance, flash `MAPFLASH ARM` validé → HUB EXIT / `RESIDENTRESET empty=1` / `SYSEXIT MENU-READY` → LOAD V11 slot04 5604B → reprise gameplay, deuxième `MAPFLASH ARM`. **83 VIEWANIM END, 12 DOORANIM COMPLETE (6 HOLD/RELEASE), 7 DIALOG CLOSE, 20 pickups, 60 MONSTERACTIVESEQ COMPLETE, 50 SFXGEN START/END**, 2× `HEADROOM_OK`, 4 audits AudioIntent sans overflow/gap/drop, 0 underrun/recovery non nul, aucun panic/WDT ; `shapeData/mediaTexels=NULL`. **PASS strictement borné :** aucun `WAIT_STATS`/CHANGEMAP ni refus PAK injecté sur hardware ; Serial sans SHA firmware/env. Après test **docs-only**, revérifier CI documentaire et absence de conflit avec main audio parallèle avant fusion.

---

## PR #391 — correctifs BSP Pinkie mobile / SFX fermeture différée, PASS CYD borné

[Rapport PR #391](MILESTONE_PR391_MOVING_PINKIE_DOOR_CLOSE_SFX_CYD_PASS.md), [PR](https://github.com/Kharn27/DoomRPG-RE/pull/391). L'accès visibilité BSP lit et recalcule sans allocation la feuille actuelle des map sprites projetés/mutés ; le cache de spawn BSP 2 Ko reste réservé aux sprites statiques et ne rejette plus le Pinkie mobile après porte 102. Pour CLOSE 1→0 sur MOVE régulier en HOLD, le commit validé stage le son 5064 (bit `reserved[1]` déjà présent dans le slot de 8B), la porte reste visuellement ouverte pendant la séquence monstre, puis le premier frame de fermeture présenté consomme la cue et publie `5064` avec pompe audio immédiate ; OPEN 5063 et fermetures non différées inchangés. Tests host vrais propriétaires + mutants, double CI code [push #44530795604](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530795604) / [PR #44530808665](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530808665) SUCCESS.

**Test utilisateur** `platformio-device-monitor-261119-144824.log` : 839 lignes / 123 815 octets / SHA256 `3bdbfd3e96d69e33fe805457b1c129e97ed2ec6c1e5e55c1f3434f491e92290c` ; Pinkie 279 `377→345→313`, ciblé puis tué ; CLOSE-STAGED ligne 501, RELEASE après l'attaque ligne 553, premier frame visible ligne 556, PUBLISH 5064 ligne 557, fin fermeture ligne 565 ; heap8 ~59,7 Ko, HEADROOM_OK, AUDIOINTENT overflow/gap/drop=0, RESIDENTRESET empty et retour MENU. Utilisateur : « Impeccable tu vas pouvoir fusionner ». Code testé attribué au HEAD `78525ce7e5ae2032d054b09a2d7ab8fda678dd8c` par contexte seulement : Serial sans SHA/env. **Validation physique bornée** à cette séquence ; après test propres commits docs-only, main intégré pour CI d'intégration avant fusion.

---

## ARCH-RC17 — RNG public byte/word sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #393](https://github.com/Kharn27/DoomRPG-RE/pull/393), [rapport CYD détaillé](MILESTONE_PR393_ARCH_RC17_RNG_PUBLIC_CYD_PASS.md). Sur base exacte `main=2e8f070cddbd4409c222e9d9c6f4fad4ec7e7193`, code `cc66779aa6856de3a57534d6f4ef2e2d4294ad80`, retrait groupé des `--wrap=DoomRPG_randNextByte` et `DoomRPG_randNextInt` : **14→12 wrappers production, 17→15 bringup**. Corps publics C réels transférés au propriétaire `esp_native_rng_replay_guard.c`, ABI `Random_t` 132B conservée et générateur legacy maintenu comme oracle host, pas comme moteur firmware. Test C de **12 000 opérations + 1 024 tirages mixtes byte/word**, lease mot 126→0, **12 mutants adversariaux rejetés**. Double CI sur le code : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44521012191) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44521021999).

**Capture vraie CYD** : `platformio-device-monitor-261119-140017.log` — **2 169 lignes / 285 191 B / SHA256 `cc1d3296f9ce75b5cc33e2554ba98f07222e4b8b7be0cf96cc53b3705d6db480`**. NEW GAME Entrance → HUB EXIT → LOAD V11 slot04 (5 604B) → combat, 7 ripostes + mort joueur → MAIN. **31 VIEWANIM END, 20 MOVE, 10 TURN, 5 DOORANIM COMPLETE avec 2 HOLD/RELEASE, 16 DIALOG CLOSE, 7 pickups, 30 SFXGEN START/END**, 2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT MENU-READY, tous 5 audits FIFO sans overflow/gap/drop, aucun underrun/recovery ni panic/WDT constaté, `shapeData/mediaTexels=NULL`. **PASS borné** : Serial sans SHA firmware/env ; pas de preuve instrumentée sur CYD du replay RNG word ni de faute injectée, mais contrôles adversariaux host/CI verts. Après test, documentation uniquement ; revérifier double CI documentaire avant merge.

---

## ARCH-RC16 — MOVE transaction native sans GNU --wrap, PASS CYD borné (PR #389)

[Rapport RC16](MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md) : 2 wrappers `Dispatch_commitMove/rollbackMove` remplacés par façades `MoveEvents` appelant des feuilles `Base` du dispatcher ; `PlayerView_commitPreparedMove` reste wrap (ramassages différés). Inventaire 14 production/17 bringup, quatre builds CI code SUCCESS, 4 vraies fonctions C compilées + 15 mutants rejetés. Capture CYD 3701 lignes : 83 déplacements commit, dialogue MOVE opcode26, 14 portes complètes, 7 HOLD/RELEASE, EXIT → LOAD V11 → décès → MAIN, 2 nettoyages empty, RAM HEADROOM_OK. 99 overflows AudioIntent antérieurs à #390 hors scope, rollback fautif non injecté, Serial sans SHA firmware. **PASS matériel strictement borné**, rapport ajouté docs-only après test.

---

## AUDIO #377 — FIFO d'intentions réellement consommée : **PASS CYD borné** (19 novembre 2026)

[PR #390](https://github.com/Kharn27/DoomRPG-RE/pull/390), [rapport de validation](MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md), [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Le propriétaire unique `EspEntranceMusic` traite `EspNativeAudioIntent_nextAfter`, puis ACK l'intent réellement consommé ; un defer PAK n'ACK pas et les transitions MENU/INTRO/LOAD écartent distinctement les anciens intents. FIFO 16×8B inchangée, vrai overflow non masqué, compteurs séparés overflow / cursor-gap / rejet PCM et trace finale `[AUDIOINTENT] AUDIT`. Code matériel `81a93de01c755491f26f6a1346d6f33e9fca17a0`, double CI initiale [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439414707) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439421061) SUCCESS.

**Classic CYD :** `platformio-device-monitor-261119-111849.log` (2580 lignes, 341990 octets, SHA256 `60798a294eb57b2bbec0140bc1eb0851a2e1ab3bb46d9e0988a0222fbf11ec92`) — NEW GAME / EXIT / LOAD V11 slot04 / combat monstre + portes / EXIT : 65 intents publiés (63 PUBLISH, 2 STOP_ALL), **59 consumed + 6 handoffDiscarded**, zéro `queueOverflow` / `consumerCursorGap` / `audibleSfxDropped` / `pending` dans 5 AUDIT. **39 SFXGEN START/END, 19 SFXP1 MIX, SFXP2 5045 complet, zéro SFX DROP, 0 underrun/recovery, 6 clocks valides 22013 Hz**, 2× RESIDENTRESET empty=1, 2× HEADROOM_OK. Les 29 anciens overflow ne se reproduisent pas. Le Serial ne donne pas le SHA/env PIO : attribution code par contexte ; aucune mesure acoustique instrumentée, pas de burst matériel >16 forcé. Anomalie de rendu rapportée hors scope, pas de correction graphique dans la PR. Après test commits exclusivement docs ; double CI finale à revérifier avant merge.

---

## ARCH-RC15 — 3 wrappers des transactions OPENLINE/destructibles retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #388](https://github.com/Kharn27/DoomRPG-RE/pull/388) ; [rapport matériel détaillé](MILESTONE_PR388_ARCH_RC15_LINE_DOOR_TRANSACTIONS_CYD_PASS.md). Branche repartie du `main=5712961c0c9355ab1196d88d8f4a1791b17a7681`, code HEAD testé d'après contexte `cbee916a7d3b643a556dabb8c9eb9125259e2f53` (**Serial sans SHA firmware ni env PIO**). Suppression de `--wrap=EspMapLineState_applyDoorCommand`, `--wrap=EspNativeGameplayDestructible_executeLineDeath`, `--wrap=EspNativeGameplayDestructible_rollbackLineDeath` ; composition publique portes par `EspMapLineState_applyDoorCommandBase` → animation ou rollback, décès porte bloquée via **Base OPENLINE** sans animation régulière, puis **DESTRUCTIBLETURN ARM → REQUEST** différé (rollback annule l'intent uniquement s'il réussit et correspond à la ligne). Inventaire ELF **19→16** production/inverted/trace et **22→19** bringup ; `renderTurn/getLine/view` conservés ; tests C de **5 corps réels** + **12 mutants rejetés**, scan 178+ TU, quatre profils builds ; double CI code **SUCCESS** [push #44421742410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421742410), [PR #44421812716](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421812716).

**Capture CYD :** `platformio-device-monitor-261119-014948.log` — **3 124 lignes / 402 864 octets / SHA256 `a1e9fb42518a938f40011468107eace8fb8c6d2b7e0f18adc9bfd67361f0b13b`**. NEW GAME Entrance → **8 DOORANIM ARM / 8 COMPLETE / 4 HOLD–RELEASE–POST-MONSTER-COMPLETE**, **4 SNAP non régulières** ; **porte bloquée ligne 201 détruite à la hache** `DESTRUCTIBLETURN ARM n=1`, `DESTRUCTIBLE COMMIT ... Door cleared! ... open=0->1`, `DESTRUCTIBLETURN REQUEST n=1`, **tour monstre #59 délivré exactement une fois**. HUB/System EXIT → menu → LOAD V11 slot04 (5604B, reprise des overlays/monstres) → nouvelles portes et gameplay → deuxième EXIT/menu. **91 VIEWANIM END, 24 PLAYERRES COMMIT, 12 DIALOG CLOSE, 34 SFXGEN START/END sans DROP, 2× HEADROOM_OK, 2× RESIDENTRESET released=18008 empty=1, 2× SYSEXIT MENU-READY**, shapeData/mediaTexels NULL, aucun panic/WDT/DOORANIM FAILED. **54 AUDIOINTENT OVERFLOW** (26 première session + 28 seconde) : hors scope, [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377), musique sous-débordement/underruns/recoveries à zéro dans les mesures ; ne pas prétendre qu'il n'y a eu aucune perturbation audible. **PASS borné :** pas de rollback/échec d'animation injecté, `DESTRUCTIBLETURN CANCEL` non exercé, pas de SAVE nouvelle ni LOAD dans System HUB, ni CHANGEMAP/inverted. Après test docs-only, double CI documentaire à vérifier avant merge.

---

## ARCH-RC14 — 4 wrappers SAVE/System HUB/input/session retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #386](https://github.com/Kharn27/DoomRPG-RE/pull/386) ; [rapport matériel et limites](MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md). Base intégrée `main=fe85909babd686bb2041cc74dadf69c514edb519` (inclut #384), code HEAD éprouvé d'après le contexte utilisateur `1af71efebfebacefafbba89ff5f14b14a0debc05` (**SHA firmware / env PIO absents du Serial**). Quatre `--wrap` GNU remplacés par la composition publique explicite **SAVE → HUB raw Base**, **SAVE SYS → classifier raw**, **SAVE SYS → input consume raw**, **SAVE reprime-HUD → session configure raw** ; les deux fermetures internes du HUB contournent SAVE pour éviter une réentrance. Inventaire ELF **23→19** normal/inverted/trace, **26→22** bringup, portes `renderTurn/getLine/view` conservées ; scan 178+ TU, vrai `save_touch.c`, 11 mutants rejetés. Double CI code **SUCCESS** : [push #44412808159](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412808159) / [PR #44412820257](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412820257).

**Capture CYD** `platformio-device-monitor-261119-000640.log` : **2618 lignes / 346835 octets / SHA256 `906a0a354d054e746632082082e874edc4dc2ba59617f404194c28d315350332`**. NEW GAME Entrance → HUB/System EXIT direct ARM/CONFIRM → MENU ; **LOAD V11 slot04 5604B via la carte du menu principal** → `REPRIME-HUD refresh=pending clear=ready`, `ENGINESESSION RESUME`, combats/portes/dialogues/pickups → HUB/System EXIT direct ARM/CONFIRM → MENU. **65 VIEWANIM END, 8 DOOR COMPLETE + 3 HOLD/RELEASE, 8 dialogues CLOSE, 20 PLAYERRES COMMIT, 28 SFXGEN START/END sans DROP**, **2× HEADROOM_OK**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY resident=empty**. `shapeData/mediaTexels=0x0`, aucun panic/WDT/FAILED ; toutes les fins de musique `underruns/recoveries/gapsOver90us=0`. **44 `AUDIOINTENT OVERFLOW` après LOAD** : comportement antérieur suivi dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377), pas preuve de dropout audible ; issues audio #382 et barils #371 hors scope. **Couverture limitée : pas d'écriture SAVE nouvelle, pas de LOAD depuis System HUB, ni Back/échec injecté/CHANGEMAP sur cette capture** ; CI teste le compositor et les routes, pas la persistance SD. Après test, uniquement rapport/index docs-only ; double CI documentaire à revérifier avant merge.

---

## AUDIO-DOOR — PR #387 : bruit de porte au premier frame visible — **PASS matériel CYD borné**

[PR #387](https://github.com/Kharn27/DoomRPG-RE/pull/387) ; [rapport CYD](MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md). `EspNativeDoorSfx_publishCommitted` garde la correspondance source originale `5063 OPEN` / `5064 CLOSE` et la priorité 2. Pour `SELECT OPEN` régulier, une petite lease BSS de 8 entrées met les intentions en attente sans émettre avant rendu ; après succès de la **première** image physique, `EspNativeDoorSfx_onFirstPresentedOpeningFrame` publie, `EspEntranceMusic_pumpGameplay` mixe au bord de frame déjà fermé au PAK ; le commit final évite les doublons. Un `SNAP` non régulier et les `CLOSE 5064` conservent l'ancien commit audio. Le frame initial refusé n'émet rien ; aucune allocation supplémentaire ni nouveau propriétaire SD/ISR.

Vrai classic CYD : capture `platformio-device-monitor-261119-020828.log` (1986 lignes, 257251 octets, SHA256 `570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`) — trois `5063` à l'issue des premières images de la ligne 275 avant fin des quatre images ; quatre ouvertures et quatre fermetures animées au total avec ligne 113 après LOAD V11 ; deux SNAP/5063 tardifs par ligne, **26 SFXGEN START/END sans DROP**, deux EXIT nets, musique 0 underflow/underrun/recovery, RAM stable et invariants `shapeData/mediaTexels=NULL`. **29 AUDIOINTENT OVERFLOW** après LOAD toujours présents, suivis dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Double CI sur HEAD code `30484489fe5d028a130dc7d2e1b466acc75fdfee` : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433047532) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433054831). Serial sans SHA d'exécutable, tests adverses uniquement host, intégration avec RC15 en CI à contrôler ; aucun PASS combiné CYD revendiqué.

---

## ARCH-RC13 — 4 wrappers Action SELECT/service/reset retirés : **double CI + PASS matériel CYD borné** (18 novembre 2026)

[PR #385](https://github.com/Kharn27/DoomRPG-RE/pull/385) ; [milestone matériel détaillé](MILESTONE_PR385_ARCH_RC13_ACTION_PIPELINE_CYD_PASS.md). Branche créée depuis le `main` réel `82c566488eb35edef6ee1339d29641ac4a920c46` ; code HEAD testé selon contexte `7054abb33b0d3b2a0dcd173d0d3e0d507f785050` (**Serial sans SHA firmware ni env PIO**). Quatre GNU `--wrap` retirés : `EspNativeGameplayAction_executeSelect`, `EspNativeGameplayActionEngine_executeSelect/service/reset`. Composition permanente **Transition → MonsterCombat → ActionEngine → raw Action** pour SELECT ; **HUB/WAIT → MonsterState → ActionEngine → MonsterCombat** pour service ; reset **MonsterCombat → MonsterState → ActionEngine**. `renderTurn/getLine/view` conservés, pas de changement de comportement calcul combat/audio/PAK. Quatre ELF : **23/23/23** normal/inverted/trace, **26/26/26** bringup. Double CI code **SUCCESS** : [push #44402023502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402023502), [PR #44402033326](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44402033326) ; 178+ TU, vrais corps service/reset C, **11 mutants rejetés**, anciens SHA oracles préservés.

**Capture CYD** `platformio-device-monitor-261118-224036.log` : **2333 lignes / 311897 octets / SHA256 `e13fbe25bbf477166298a137853e097207ffdc6131f2a1e56dca7827f0dd16b4`**. NEW GAME Entrance → caisses, dialogs, porte/HOLD, HUB/EXIT → LOAD V11 slot04 → monstre sprite322 (3 attaques `11→7→3→0`, 3 ripostes, mort/drop), porte secrète → HUB/EXIT/MENU ; **14 SELECT / 5 dialogues scriptés + 1 standalone / 6 CLOSE dont 1 BACK cancel / 4 reprises EventChain / 6 DOOR COMPLETE + 3 HOLD/RELEASE / 61 VIEWANIM END**. **2 × HEADROOM_OK**, **2 × RESIDENTRESET empty=1** et **2 × SYSEXIT MENU-READY**, `shapeData/mediaTexels=0x0`, pas de panic/WDT ni rupture de rollback relevée. **30 overflow AudioIntent FIFO après LOAD V11**, liés à l'[issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) déjà ouverte, sans preuve de dropout perceptible (`underflows/underruns/recoveries=0`, `SFXGEN DROP=0`). Aucun correctif hors scope ; les issues audio #382 et tonneaux #371 restent indépendantes. **PASS borné** : CHANGEMAP/WAIT_STATS, branche zéro ennemi, erreurs injectées non démontrées matériellement. Post-test : rapport/index **docs-only**, CI finale puis PR en attente du merge explicite.

---

## ARCH-RC12 — Dialog/NOTE/EventChain : **3 wrappers retirés, double CI + PASS matériel CYD borné** (18 novembre 2026)

[PR #383](https://github.com/Kharn27/DoomRPG-RE/pull/383), [rapport matériel détaillé](MILESTONE_PR383_ARCH_RC12_DIALOG_TRANSACTION_CYD_PASS.md). Base exacte `main=35b45f570fe570ae4b1c75153a1b900cc2213f2d`, code HEAD validé selon le contexte du test `cf8c3f520b6b2b2e74b614071a44e2174b6e723f` (**le Serial ne donne ni SHA Git ni env PlatformIO**). Suppression groupée des 3 GNU `--wrap=EspNativeGameplayDialog_begin/resume/rollbackResume` au profit de `EspNativeGameplayNotePrefix_beginDialog` et `EspNativeGameplayEventChain_resumeDialog/rollbackDialogResume`, en conservant l'admission NOTE, preflight, masque et journal transactionnel + les leaf Dialog brutes inchangées. `renderTurn/getLine/view` conservés. Inventaires quatre ELF **27/27/27** normal/inverted/trace, **30/30/30** bringup. Double CI de code [push #44385792838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385792838) / [PR #44385807550](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44385807550) **SUCCESS** : 178+ TU, vrai corps NOTE C + 11 mutants rejetés, vrai EventChain + WAIT et refus de métadonnées falsifiées, empreintes SHA historiques F18/F19/F24/F27 inchangées.

**Capture CYD** `platformio-device-monitor-261118-212921.log` **2507 lignes / 340277 octets / SHA256 `469273ee2983d6282fab6631c3e395524c720fefae31353d478ea19fae4aac95`**. NEW GAME Entrance → EXIT/MENU puis LOAD V11 slot04 (5604 B) → combat/mort → MAIN : **4 ouvertures scriptées** (3× opcode8 SELECT, 1× opcode26 MOVE), **1 standalone**, **5 CLOSE**, **1 BACK cancel sans mutation**, **3 DIALOGCHAIN RESUME** (2× opcode19, 1× opcode11), dont **event60 : 3 commandes, SHOW=1, state=2, removed=1, snapshot topologie 2408 B**. **70 VIEWANIM END / 98 FRAME** toutes présentées/stables ; **10 DOORANIM COMPLETE**, **5 fermetures différées**, **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1 et SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`, aucun panic/WDT/preview fallback. **NOTE, WAIT et rollback sur faute injectée non exercés physiquement**, gardés côté CI ; PASS borné, non exhaustif.

**Hors scope documentés dans les issues existantes** : [#377 AudioIntent](https://github.com/Kharn27/DoomRPG-RE/issues/377) **38 overflows FIFO** (uniquement après LOAD) ; [#382 audio](https://github.com/Kharn27/DoomRPG-RE/issues/382) **513 underflows musicaux / 1 recovery / un `SFXGEN DROP id5099`** pendant LOAD (NEW GAME 0/0), aucune causalité RC12 démontrée ; [#371 tonneaux](https://github.com/Kharn27/DoomRPG-RE/issues/371) inchangée. Aucun correctif hors scope, pas de nouvelle issue redondante. **Après PASS matériel, rapport et index uniquement docs-only**, puis double CI avant merge.

---

## ARCH-RC11 — AMBIENT/COMPOSE wrappers retirés : **double CI PASS + campagne CYD étendue PASS borné** (18 novembre 2026)

[PR #379](https://github.com/Kharn27/DoomRPG-RE/pull/379) ; [milestone CYD détaillé](MILESTONE_PR379_ARCH_RC11_AMBIENT_COMPOSE_CYD_BROAD_PASS.md). Basée sur `main=ab79f2ece50ab297f49718a459e4744ee1c59768`, code HEAD `faf79e68b13dda0742b79aa7037dde8ddea01881` (lien au firmware par contexte, **le Serial n'encode ni SHA Git ni env PIO**). Les deux GNU `--wrap=EspNativeGameplayFrame_renderAmbient` et `--wrap=EspNativeGameplayFrame_composeTurn` sont remplacés par les appels explicites `EspNativeDynamicLineRender_renderAmbient/composeTurn` : `beginDynamicPreview → vraie leaf inchangée → endDynamicPreview`, sans mutation world/RNG, tout autre wrapper `renderTurn/getLine/view` conservé. **CI code indépendante ×2 SUCCESS** ([push #44335784126](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335784126), [PR #44335793288](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44335793288)), **178 TU C/C++**, 4 corps C compilés, 14 mutants rejetés, SHA historisés F18/F24/F27/F28 exacts, 4 ELF Xtensa `30/30/30` production/inverted/trace et `33/33/33` bringup (declared/linked/direct-call).

**Gros test CYD** `platformio-device-monitor-261118-171645.log` : **3418 lignes / 449042 octets / SHA256 `4e53f3dc67d1e2d92842443af6c542892666e5b13337e76ba478ed01441c16cc`**. **NEW GAME Entrance, HUB→EXIT→MENU, LOAD V11 slot04 5604 B, HUB→EXIT→MENU** ; **122 VIEWANIM END, 178 FRAME** toutes `rendered=yes presented=1 gameplayStable=yes` (**39 rotations/78 frames, 66 axiales/66 frames, 17 strafe/34 frames**) ; **14 portes ARM/COMPLETE**, **7 HOLD→RELEASE→POST-MONSTER-COMPLETE**, 10 dialogues ouverts/fermés, 6 attaques COMMIT, 5 ripostes COMMIT, 3 deaths, pickups/crates/monstres et topologie fonctionnels ; **2× ENGINESESSION READY, TRANSITIONLOAD RELEASE=100, RAMBUDGET HEADROOM_OK, RESIDENTRESET released=18008 empty=1, SYSEXIT MENU-READY resident=empty**. `shapeData=0x0 mediaTexels=0x0`, 0 `VIEWANIM FALLBACK`, 0 `DYNAMICLINES PREVIEW-DEFER`, 0 `DOORANIM GEOMETRY-FAULT`, aucun panic/WDT observé.

**Couverture spécifiquement RC11 limitée :** 0 `[AMBIENT] FAIL` ; les `[AMBIENT] FRAME` réussies sont `DRPG_LOGD` (non journalisées par le profil normal), donc **pas de preuve Serial directe d'appel ambiant** ; aucun `[SCRIPTWAIT] ARM/PRESENT` durant cette capture, donc **COMPOSE/WAIT non atteint matériellement**, mais les vraies fonctions C et la continuation WAIT sont exercées par oracles/CI. PASS **non-régression CYD étendue**, pas validation exhaustive des deux branches. Ne pas prétendre un test WAIT hardware.

**Hors scope consignés avant fusion** : nouvelle [issue AUDIO #382](https://github.com/Kharn27/DoomRPG-RE/issues/382) : deuxième session M_STALKS **852 underruns / 1 recovery / 852 maxSilentFrames** et **2 `SFXGEN DROP reader-caught-up`** id5046/id5099 ; première session musique 0/0. [Issue AUDIO FIFO #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) mise à jour : **55 × `AUDIOINTENT OVERFLOW`** (2 fresh + 53 LOAD), causalité avec la musique non prouvée. Tonneaux #371 inchangés. Aucun changement code audio dans RC11.

---

## ARCH-RC10 — paire de wrappers previews ROTATE/MOVE retirée : **PASS CYD double session, portes + strafe + LOAD V11 + EXIT** (18 novembre 2026)

[PR #375](https://github.com/Kharn27/DoomRPG-RE/pull/375), [rapport matériel détaillé](MILESTONE_PR375_ARCH_RC10_DYNAMIC_PREVIEW_CYD_DOOR_PASS.md). Basée sur `main=7edfee78dee979382dda9c3816152634b7e12e78` ; HEAD code testé selon la séquence utilisateur `4d9483dd084f4a3929817afe6ded896674c240bf` (le Serial n'encode pas son SHA ni l'environnement PlatformIO). Deux `--wrap` (`EspNativeGameplayFrame_renderVisualPose/Move`) retirés, désormais appels explicites `EspNativeDynamicLineRender_renderVisualPose/Move`, avec scope dynamique begin/end préservé, `shapeData/mediaTexels==NULL`. Double CI code SUCCESS (push #44292648334, PR #44292656849), 178 TU réelles, 4 vrais corps C, 11 mutants rejetés, 4 ELF Xtensa, inventaire de wrappers normal/inverted/trace=32/32/32, bringup=35/35/35.

**CYD test 1 —** `platformio-device-monitor-261118-154229.log` (858 lignes, 117532 B, SHA256 `b772e042053cacd5ff7b1fc1bfde056655e70b117c6a4051abb573e6ba985fb9`) : Entrance NEW GAME, porte 275 ouverte 3 fois / fermée 3 fois, trois HOLD→RELEASE différés, 38 frames VIEWANIM présentées sans fallback ; fin en pleine partie, pas de HUB/EXIT ni de strafe après ouverture.

**CYD test 2 —** `platformio-device-monitor-261118-155514.log` (**1642 lignes, 221611 B, SHA256 `adce62869d08271ede1e2df2a39f8485f7505eb73d4788b0722c3d2c254bae19`**) : deux sessions Entrance (NEW GAME puis LOAD V11 slot04, 5604 B / 30 monstres / topologie & position exactes). **33 END / 48 FRAME de previews toutes `rendered=yes presented=1 gameplayStable=yes`** : 8 rotations/16 frames, 18 axiales/18 frames, **7 strafe/14 frames**, y compris strafe après ouverture des portes et à travers la porte ouverte. Deux portes régulières (lines 275, 113), **3 ouvertures + 3 fermetures à 4 frames** avec 3 fermetures différées après tour monstre ; deux bloqueurs collision pour porte 275 fermée, sans turn advance. Deux portes non régulières 111/112 `SNAP` volontaire, sans animation 4 frames. **2× `RESIDENTRESET ... released=18008 empty=1`, 2× `SYSEXIT MENU-READY ... resident=empty`**, sans écriture sauvegarde ; **2× `ENGINESESSION READY`**, **2× `TRANSITIONLOAD RELEASE progress=100`**, **2× `RAMBUDGET HEADROOM_OK`** ; jeu heap8 ~59772–60264 B / largest8=45044 B en captures `ALIVE`, zéro `VIEWANIM FALLBACK`, `DYNAMICLINES PREVIEW-DEFER`, Guru/panic/WDT, zéro underrun/recovery des streams audio et FINAL.

**Anomalie hors scope isolée AVANT fusion :** 12 × `[AUDIOINTENT] OVERFLOW drop=oldest capacity=16` pendant le LOAD V11 et l'EXIT ; file d'intentions historique, **pas une preuve de son audible perdu**, suivie dans [issue #377 AUDIO](https://github.com/Kharn27/DoomRPG-RE/issues/377). [Issue #371 tonneaux](https://github.com/Kharn27/DoomRPG-RE/issues/371) sans rapport et non modifiée.

**Frontière du PASS :** les scénarios matériels constatés sont validés, pas une campagne exhaustive, ni une empreinte framebuffer golden, ni la correction des bugs audio/tonneaux. En parallèle, `main` a avancé à `b648b33b27dbefe28c7691ac4752456dc4f2e7b2` via BUILD-C1 PR #374 ; les nouveautés BUILD-C1 du workflow/PlatformIO doivent être combinées **sans supprimer leurs fixes**, avec nouvelle double CI sur le HEAD intégré avant merge. Le hardware ne certifie pas automatiquement cette combinaison de branches.

---


## ARCH-RC9 — coordinateur session service/reset sans GNU ld --wrap : PASS CYD borné (18 novembre 2026)

[PR #373](https://github.com/Kharn27/DoomRPG-RE/pull/373), [milestone complet](MILESTONE_PR373_ARCH_RC9_SESSION_COORDINATOR_CYD_PASS.md). Base GitHub réelle `main=fd3917ef496061110dc965753a0f4379d7490a52`, SHA code éprouvé d'après le scénario de validation `4172b2db1a0767314711c8f5d76a85be35c82574` (le Serial n'encode pas son SHA). **Deux `--wrap` retirés ensemble** : `EspNativeGameplaySession_service/reset` ; les corps externes deviennent `EspNativeGameplaySessionCoordinator_service/reset`. Un appel de boucle main et cinq resets runtime utilisent le coordinateur ; les deux feuilles raw restent confinées à PlayerResources et au module natif session. La composition, les effets de bord et l'ordre de remise à zéro RC8 sont inchangés. La vieille paire de wrappers pickup dormants est retirée. Tests hôte : 5 scénarios compilant 3 corps C réels + 12 mutants RC8, scan 178 TU C/C++ + 16 mutants RC9 ; inventaire ELF 34/34/34 normal/inverted/trace et 37/37/37 bringup. CI **SUCCESS** SHA code : [push #44189183108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189183108) et [PR #44189192223](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44189192223).

Capture `platformio-device-monitor-261118-115143.log` : **1933 lignes, 259225 octets**, SHA256 `ab91cf37b5df2ebb3f7221c6265d82e27969524ea53831214626fe58e2fd0f98`. Vrai classic CYD ESP32-D0WD-V3, 4MiB flash, 0 PSRAM, 160×120 RGB565 / 38400 B ; écran `inversion=off` observé, **env PlatformIO non inscrit**. Nouvelle partie Entrance : intro, caisse→armure, pickups, dialogues scriptés, porte, HUB/EXIT. Puis LOAD V11 slot04 (5604B) : Malwrath sprite322, 2 ripostes `MONSTERRETAL COMMIT` (HP 34→25→17, pas létal), 2 coups joueur (Malwrath HP 11→7→0), mort/drop, déplacements et portes, HUB/EXIT. **2×** `ENGINESESSION READY`, `TRANSITIONLOAD RELEASE progress=100`, `RAMBUDGET HEADROOM_OK`, `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY resident=empty` ; `shapeData=mediaTexels=0x0`. Heap8 échantillonné en jeu ~**59120–60264B** (session1) et **59772B** (session2), largest8 45044B ; sortie et nettoyage de musique sans fuite manifeste. Musique `M_STALKS.wav` deux fois : 0 underrun/recovery/gap>90µs, SFX `13 START/13 END`, aucun DROP enregistré ; 21 `AUDIOINTENT OVERFLOW` sont des évictions de file, pas une preuve de perte sonore audible. Aucun panic/Guru/WDT/FAILED détecté. **PASS borné RC9**. Non validés ici : retry après mort, flash MISS, golden pixels, autre carte/environnement, rollback injecté ni qualité audio subjective ; les barils de [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) restent hors scope.

---

## ARCH-RC8 — paire de wrappers PlayerResources → MonsterTurn retirée : PASS CYD borné (17 novembre 2026)

[PR #372](https://github.com/Kharn27/DoomRPG-RE/pull/372), [milestone complet](MILESTONE_PR372_ARCH_RC8_MONSTER_TURN_SESSION_CYD_PASS.md). Base réelle `main=9e892bbfbc01dd57e3dca0a5e7033ad463546464`, HEAD code testé selon scénario utilisateur `20946aa9ea9cfc8cd118d48b62b557dce94087ed`. Deux `--wrap` retirés ensemble : `EspNativeGameplayPlayerResources_sessionService/sessionReset`. L'ancien wrapper MonsterTurn devient le hook explicite `EspNativeGameplayMonsterTurn_afterPlayerResourcesService` appelé après les ressources, même après un retour anticipé de leur service ; `EspNativeGameplayMonsterTurn_reset` est appelé avant leur reset. Aucun changement de logique combat/RNG/mutations/barils. Oracle compilant trois vrais corps C : 5 scénarios, 12 mutants rejetés ; SHA historiques SDL-F26/F27 retrouvés par restauration exacte. ELF Xtensa : **36/36/36** normal/inverted/trace et **39/39/39** bringup ; CI code [push #44176234035](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44176234035) et [PR #44176445485](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44176445485) **SUCCESS**.

Capture `platformio-device-monitor-261117-224224.log` **1613 lignes, 224710 octets, SHA256 `f15b1fb8f5fd54af5c0d76f816abe9624bbdad8e861763aebd896cc8a6762563`**. Vrai classic CYD ESP32-D0WD-V3, 4MiB, **0 PSRAM**, framebuffer 160×120 RGB565 ; profil écran visible `inversion=off` (ne prouve pas l'environnement flashé). Fresh Entrance (caisses, pickups, portes, 3 dialogues, EXIT) puis LOAD V11 slot04 **5604 B**, monster activation sprite322, 4 probes et 4 résolutions de riposte (3 COMMIT + 1 **LETHAL-COMMIT**), deux hits sur Malwrath (11→7→3), PLAYERDEATH READY puis EXIT depuis menu de mort. **2×** ENGINESESSION READY, RAMBUDGET HEADROOM_OK, RESIDENTRESET `released=18008 empty=1` et SYSEXIT MENU-READY ; shapeData/mediaTexels `0x0`. Gameplay heap8 échantillonné ~**59.1–60.2 KiB** avec musique et SFX actifs, largest8 **45044 B** ; retour menu **127052 / 86004 B**. Musique `M_STALKS.wav` jouée dans les deux sessions, **underruns=0** dans les compteurs ; pas de validation perceptive audio. Aucun panic/Guru/WDT/`FAILED` détecté. **PASS borné RC8**, pas de test de golden framebuffer, autre carte, map-flash MISS, rollback matériel forcé, ou comparaison matérielle des deux configurations LCD. Barils/issue [#371](https://github.com/Kharn27/DoomRPG-RE/issues/371) exclus. Après Serial, commits RC8 **docs-only** ; une autre PR (#370, BOOT-LEGALS) a indépendamment avancé `main`, donc la convergence de branche et double CI finale doivent être vérifiées avant fusion.

---

## AUDIO-MENU-M1 + MONSTER-SFX-ALL — PR #365 : PASS CYD borné, 17 novembre 2026

[PR #365](https://github.com/Kharn27/DoomRPG-RE/pull/365), [rapport audio matériel](MILESTONE_AUDIO_MONSTER_SFX_ALL_PENDING_CYD.md), [rapport menu](MILESTONE_AUDIO_MENU_M0_PENDING_CYD.md). Firmware audio effectivement observé : `033617a3691b9384c1ec20acedf092783c9b644a`, rebasé ensuite sur le vrai main `51208686828b5887db54c00d2cc378010b1ad1ac` (PR #370 BOOT-LEGALS) par `30dd0f4f68bd79cd5ae16be78fe7b0795b460390`, en préservant 43 chemins audio et les ajouts BOOT-LEGALS dans trois fichiers communs. Rebase non testé physiquement séparément ; CI du nouveau HEAD à contrôler avant merge. Capture `platformio-device-monitor-261117-221926.log`, 1683 lignes, SHA256 `b0892983d52d6fba51f4fe455fad883fd2ae8c1a02b9f6465d14ca70fbf8ab83` : LOAD V11 slot04 Entrance, Malwrath/Pinky, sons de détection, tirs, douleurs, morts et retour menu. `M_STALKS.wav` : FINAL 2 454 411 frames (~111,3 s), **0 underrun, 0 recovery, 0 ISR gap >90µs**, ring minimum observé 12 589, 12 catch-up bursts, un intervalle de publication de 530ms absorbé sans underrun, lecture SD max 4328µs. **34 SFXGEN START, 34 END, 0 DROP**, dont effet 5046 via STREAM-FALLBACK sans perte. Les 35 traces AUDIOINTENT OVERFLOW signifient des évictions FIFO (pas une preuve de SFX audible manquant) ; **PAIN-HOLD absent dans ce parcours** (ne pas revendiquer sa validation), SIGHT-HOLD présent une fois. `RAMBUDGET HEADROOM_OK`, shapeData/mediaTexels NULL, heap8 gameplay min échantillonné 59 808B, sortie propre (ring/SD/timer fermés), aucun panic/WDT. L'utilisateur a refait une écoute et confirme l'impression d'avoir tous les sons, résultat satisfaisant. **PASS borné pour ce scénario** ; pas une preuve exhaustive des 14 familles, de tout Sector 1, de la fin naturelle du morceau menu ni de toutes les séquences de dialogue et de pixels. Aucune mutation gameplay/monde ajoutée au titre de cette validation.

---

## ARCH-RC7 — deux projections ActionEngine sans linker --wrap : PASS CYD borné (17 novembre 2026)

[PR #369](https://github.com/Kharn27/DoomRPG-RE/pull/369), [milestone complet](MILESTONE_PR369_ARCH_RC7_PROJECTION_READ_BOUNDARY_CYD_PASS.md). Base réelle `main=9f005541314e6b69e31a93ad303bba2690a92c90`, code soumis au CYD `be27cabc03d780075fce68fb9f5e6c0e775aa9cf`. **Deux wrappers retirés ensemble**, `EspNativeGameplayActionEngine_getVisualState/getEntity` ; la composition terminale s'appelle désormais explicitement `EspNativeGameplayProjectionOverlay_getVisualState/getEntity` par combat et trace, avec ordre de masquage/ressource/caisses/double projection/animation préservé. Les getters `EspMapSpriteTopology_getVisualState/getEntity` et `EspMapRuntime_getMapSprite` restent interposés en raison de leur portée transversale. Oracle **5 corps C réels**, 17 cas + 13 mutants ; CI code [push 44002349374](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002349374) et [PR 44002356702](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44002356702) SUCCESS ; 4 ELFs réels : **38/38/38** normal/inverted/trace, **41/41/41** bringup.

Capture matériel `platformio-device-monitor-261117-192034.log` **2149 lignes, SHA256 `f027aeb72fb9edd8ba3fa8c9e9424c5dde91e4dcab423f37cc1d67a5e6a8c482`** : classic CYD sans PSRAM, profil LCD observé `inversion=off` (le firmware n'annonce pas son env de compilation ni SHA Git) ; START/intro/Entrance et deux caisses transformées+picked up, dialogues, EXIT ; puis LOAD V11 slot04 5604 B, Malwrath visible/projectiles/combat/mort/drop, monstres mobiles, portes, pickups, HUB/EXIT. **Deux** `MAPFLASH REUSE HIT`, `TRANSITIONLOAD RELEASE progress=100`, `RAMBUDGET HEADROOM_OK`, `ENGINESESSION READY shapeData=mediaTexels=0x0`, `RESIDENTRESET released=18008 empty=1` et `SYSEXIT MENU-READY resident=empty`. Gameplay heap8 échantillonné min **80448/81512 B**, largest8 **61428 B**, retour **127528/86004 B**, aucun panic/WDT/FAILED. **SOUND_OFF** durant les deux parties : audio non validé par cette capture. Aucun baril testé : la chaîne létale fail-closed [issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371) est préexistante et traitée séparément. **PASS borné RC7**, sans prétention de preuve golden framebuffer, flash MISS ni test physique des deux profils LCD. Après Serial : **docs-only** et double CI HEAD documentaire avant merge, puis prochain lot architectural sur vrai main.

---

## ARCH-RC6 — frontière input-reset à propriétaire explicite : PASS CYD (17 novembre 2026)

[PR #367](https://github.com/Kharn27/DoomRPG-RE/pull/367), [milestone complet](MILESTONE_PR367_ARCH_RC6_INPUT_RESET_BOUNDARY_CYD_PASS.md). Départ vrai `main=70de375aa7cacb0650ff5bb8001f904b8a053e27`, code testé `6a2c7a2a477cd9255ba17f1dd5ee09e44dd14089`. Suppression unique de `--wrap=EspNativeGameplayInput_reset` : appel direct de `EspNativeGameplayTransition_reset` avant remise à zéro de l'intention input ; lien **fort en firmware**, faible seulement dans tests hôte autonomes. Oracle C de source réelle : 3 modes de liaison/3 resets chacun + 7 mutants négatifs. Double CI sur code [push 43995807158](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995807158) / [PR 43995814330](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995814330) SUCCESS. Vrais ELFs Xtensa déclaration/liaison/appel-témoin **40/40/40** normal/inverted/trace, **43/43/43** bringup. Capture CYD TFT alternatif `platformio-device-monitor-261117-025241.log`, 1481 lignes SHA256 `10c25dab4a494307119ce3fe17171131bbd66aadb68c87612474030a3199852a` : nouvelle partie Entrance avec dialogue+HUB+EXIT, puis LOAD V11 slot04 5604 B avec portes/Malwrath/combat+HUB+EXIT ; 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× `MAPFLASH REUSE HIT`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RAMBUDGET HEADROOM_OK`, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY resident=empty`. Audio final 0 underrun/recovery/gap>90us et `heap8After=127052` identique à deux reprises ; aucun panic/WDT ni REFRESH-FAILED. **PASS matériel borné** : pas de WAIT_STATS/CHANGEMAP exercé ni de PIXEL golden/re-stage flash. Après PASS, docs-only, CI HEAD documentaire avant fusion. **Nouvelle cadence souhaitée : lots de plusieurs wrappers cohérents par PR/test CYD, jamais 40 flashes successifs.**

---

## ARCH-RC5 — hook natif explicite de projection après direction HUD : PASS CYD (17 novembre 2026)

[PR #366](https://github.com/Kharn27/DoomRPG-RE/pull/366), [rapport PASS](MILESTONE_PR366_ARCH_RC5_HUD_DIRECTION_POSTHOOK_CYD_PASS.md). Base réelle `main=174a22fed5a5d254fdeb6a9f576be8fd8d955953`, code/test éprouvé `4390537a0d6802cee80b4e23a3c8ecac28dbef7c`. Suppression de l'unique `--wrap=EspNativeGameplayHudDirection_render`; `EspNativeGameplayProjectionOverlay_afterHudDirectionRender` conserve le refresh du HUD joueur après la fermeture du PAK et `free(scratch)`, fail-closed en cas de rendu/post-traitement impossible. C++ hôte vrai corps 12 chemins + 12 mutants ; CI [push 43992997441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43992997441) et [PR 43993006010](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43993006010) SUCCESS ; 4 ELFs réel 41/41/41 normal/inverted/trace et 44/44/44 bringup (déclaré/lié/témoin). Matériel classic CYD TFT alternatif `platformio-device-monitor-261117-021636.log`, SHA256 `036ba6168c57dc1984ece9d3a31046a154a401f68d2c5dbedaf42cc18f321af0`, 1762 lignes : fresh Entrance, 5 rotations 64↔0↔128, actions, dialogues et HUD, EXIT, LOAD slot04 V11, une autre rotation, portes/combat/SFX/pickups/HUB, deuxième EXIT. 2× `RESIDENTRESET empty=1 released=18008`, 2× `SYSEXIT MENU-READY resident=empty`, 2× `shapeData=mediaTexels=NULL`, 2× `HEADROOM_OK`, 0 `PLAYERHUD REFRESH-FAILED`, WDT/panic, underrun/recovery/gap>90µs. `heap8After=127052` après les deux arrêts audio. **PASS matériel ciblé**, pas de référence full-frame desktop/golden R-B ni de chemin flash MISS ; aucune modification audio, 3D, LCD ou pixel sampling. Après test : commits docs-only et double CI HEAD documentaire avant merge.

---

## ARCH-RC4 — fin du wrapper de lecture PAK, mesures TRACE en hooks natifs : PASS CYD (17 novembre 2026)

[PR #363](https://github.com/Kharn27/DoomRPG-RE/pull/363), [milestone complet](MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md). Base `main=1e9c1268c30c1051836be6fb066e6d927064415e`. Retrait exclusif de l'interposition `--wrap=EspAssetPack_readRange` : ancien corps de lecture conservé sans changement (hormis son nom privé `readRangeCore`), et paire d'observation C explicite autour de chaque appel public, y compris échecs/zéro octet. TRACE préserve la baseline et les compteurs/timings de toutes les requêtes, INFO sans chronométrage supplémentaire. Code CYD testé **`912678056082d72bbd3291230b1f6427ad4a0221`**, tests hôte réel C++ INFO/TRACE 17 chemins + seuil 64 + 11 négatifs, double CI [push 43984410493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984410493) / [PR 43984421724](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984421724) SUCCESS ; quatre vrais ELF **42/42/42** normal/inverted/trace, **45/45/45** bringup (déclaré/lié/témoin). Sur classic CYD **inverted**, `platformio-device-monitor-261117-014629.log`, SHA256 `caf4e52784f66d02744422531d851156c5d044aeb5c7c8dcd6b79159ff0b687e`, 2043 lignes : new game Entrance puis LOAD V11 slot04, 2× `REUSE HIT`, 2× `ENGINESESSION READY` avec `shapeData=mediaTexels=NULL`, 2× sortie propre menu et `RESIDENTRESET empty=1/released=18008`; `heap8After=127076` à chaque sortie, audio sans underrun/recovery ni gap>90µs. **PASS matériel INFO** pour ce scénario, pas de TRACE sur CYD, de nouvelle carte ni de validation des échecs PAK runtime ; aucun changement audio, LCD, gameplay ou sampler R-B. Après test : documentation seule et double CI du HEAD documentaire avant fusion.

---

## AUDIO-LOAD-L1 — audio juste avant gameplay visible : première preuve CYD (17 novembre 2026)

[PR #362](https://github.com/Kharn27/DoomRPG-RE/pull/362) : log matériel `platformio-device-monitor-261117-013031.log` (SHA256 `952d8df08dd923eb806a2be66baed926041e29b43cbcdf3fdfcbbcc8bd679008`), code `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655`. Chargement Entrance flash `REUSE HIT`, écran à `READY 100` puis `RELEASE` à 5446 ms ; inventaire SFX 9+83 ; `ENTRANCEMUSIC PLAY M_STALKS` avant `LOADAUDIO-L1 PRESTART ready=1 beforeWorldPresent=1 elapsedMs=1092` puis `ENGINESESSION FRESH-VISIBLE`. Aucun lancement musical pendant BSP/flash (`LOADAUDIO-L0 transport=deferred`). Après 90,289 s d'audio : 0 underrun/recovery/longue période silencieuse, minimum ring 11928, heap8 stable 60708 B, largest8 45044 B, deux SFX pickups 5060 mixés. **Validation bornée uniquement pour START/SOUND ON/Entrance/cache HIT** ; pas de SOUND OFF, LOAD/CHANGEMAP, flash MISS, ni teardown dans cette trace. Profil TFT `inversion=off` sans entête de build ; ne pas assimiler à preuve normale+inverted. Voir [milestone L1](MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md). Aucun résultat subjectif de palier 100 % fourni ; ne pas présumer une fluidité visuelle validée. Documentation post-test uniquement ; CI documentaire à confirmer, fusion sur demande expresse.

---

## AUDIO-SFX-P3 — catalogue complet des 92 WAV : PASS CYD (16 novembre 2026)

[PR #358](https://github.com/Kharn27/DoomRPG-RE/pull/358), [milestone P3](MILESTONE_AUDIO_SFX_P3_NATIVE_CATALOG_PENDING_CYD.md), code `45668f16804126632ff89f81ac572cc0a2414ff5` sur classic CYD `esp32-cyd`, log utilisateur `platformio-device-monitor-261116-211513.log` (16 novembre 2026). `[SFXP3] END scanned=83 p0=9 totalOriginalWav=92 present=83 pcm=83 ima=0 other=0 invalid=0 heap8=81624->81624 delta=0`. Les 9 WAV P0 sont aussi présents/PCM (9/9), soit **92/92 originaux PCM16 mono 8 kHz**, inventaire complet via PAK flash vérifiée, accès en-têtes ≤512B, sans heap/ZIP/SD SFX. 83 nouveaux WAV de 220 à 3780 ms ; **68/83 >697ms**, durée maximale approximative de lecture monobloc sous ring 16KiB avec lead 1024 frames à 22050Hz : P4 doit donc étendre la **voix segmentée** P2 (5045). Témoin dégâts joueur `5081` =1380ms, douleur monstre `5085` =800ms, `5089` =840ms, mort `5090` =740ms et `5138` =3780ms, sans activation sonore à ce jalon. Six `[SFXP1] MIX` 5046/5060, aucun drop/partial dans la capture. `[ENTRANCEMUSIC] STREAM` jusqu'à 51125ms, 1125807 frames, **0 underflow, 0 recovery, 0 gapsOver90us**, `minQueued=13933`, `maxReadUs=4417`, `heap8=59604` min en activité observée. Le log s'arrête **pendant le gameplay**, donc aucun `FINAL` ni teardown à revendiquer ici. Double CI du code P3 `SUCCESS` [PR 43871839966](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871839966)/[push 43871783941](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871783941). **PASS CYD P3 strictement pour le scan ; les sons ennemis restent à implémenter.** Demande utilisateur suivante : renforcer légèrement le volume relatif SFX ; ajustement distinct après cette preuve, avec un nouveau test CYD requis.

---

## AUDIO-SFX-P2 — extincteur natif audible, reprise après dialogue et musique stable (16 novembre 2026)

[PR #357](https://github.com/Kharn27/DoomRPG-RE/pull/357), [validation complète](MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md), code CYD normal réellement testé `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0` : trois extincteurs `5045.wav` entièrement resamplés/mixés (**17640 frames**, 800ms chacun), les deux pickups `5060` après `DEFER` temporaire lors des dialogues Fire Ext/Axe, aucun `PARTIAL` 5045 dans les traces fournies ; l'utilisateur entend l'extincteur. Musique Entrance après ~83s : `FINAL frames=1829217 underruns=0 recoveries=0`, DAC et fichier arrêtés, `heap8After=127080`. RAM min pendant test `57180`, `largest8=45044`. La musique R2e n'a pas été amplifiée : les diviseurs SFX 5046/5060/5045 sont 320/128/256 et le ring partagé reste 16KiB, flash PAK par offsets, sans WAV complet/PSRAM/ZIP. Les ennemis restent volontairement muets dans le backend P2 : exemple `AUDIOINTENT PUBLISH resource=5081` déjà actif côté gameplay, mais `5081` n'est pas admis par le mixeur. Étendre le catalogue/longues durées/voix/priority et identifier les références desktop dans [issue #261](https://github.com/Kharn27/DoomRPG-RE/issues/261) avant toute nouvelle activation. **PASS matériel de P2 limité aux SFX joués, pas à l'équilibrage acoustique final ni aux SFX ennemis.** Double CI du code [PR 43860394116](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860394116) / [push 43860383855](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860383855) SUCCESS.

---

## AUDIO-SFX-P0 — inventaire original PAK PCM16 mono 8kHz : PASS CYD (16 novembre 2026)

[PR #352](https://github.com/Kharn27/DoomRPG-RE/pull/352) ; [milestone matériel](MILESTONE_AUDIO_SFX_P0_PAK_FORMAT_PENDING_CYD.md). Source testée `c7562863470f44fc040850b949fca2d6f429bfea`, log `platformio-device-monitor-261116-012759.log` (SHA256 `69fbc83544a4285c2ad9e6b1ce8b0b5c14cd5c26147361b98db3640410a7ce70`). Classic CYD 4Mo, sans PSRAM, firmware normal `esp32-cyd`. Les neuf WAV `5042/5044/5045/5046/5060/5061/5062/5065/5134.wav` ont tous un en-tête RIFF **PCM 16 bits, mono 8000Hz**, `dataOffset=44`, durées 320–1700ms. `[SFXP0] END present=9 pcm=9 ima=0 unsupported=0 invalid=0 heap8=81696->81696 delta=0` depuis flash PAK vérifiée, aucun playback SFX. La musique R2e indépendante reste fluide : **579956 samples (~26,3s), 0 underrun, 0 recovery, 0 ISR gap>90µs**, SD max 4124µs, heap8 min observé 59232B, retour 127152B, DAC/timer/file arrêtés, exit-to-menu propre. PASS P0 pour cet inventaire **partiel de 9 SFX**, pas encore SFX audibles ni preuve pour tous les sons du PAK. P1 : lire PCM16/8k via offsets PAK, mixer borné au producteur 22050Hz DAC2 avec musique sans allouer de fichiers entiers.

## ARCH-RC3 — fermeture PAK native observable sans interposition : PASS CYD (17 novembre 2026)

[PR #361](https://github.com/Kharn27/DoomRPG-RE/pull/361), [rapport matériel complet](MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md). Depuis `main=661eae9721568cea1e322e8a16d102fc173a656b`, suppression de `--wrap=EspAssetPack_residentEnd` et des alias linker ; `EspAssetPackIoProbe_beforeResidentEnd()` C natif est appelé **avant toute vérification `openReady` ou mutation du PAK**, conservant l'ordre TRACE de publication `reportIoSample("resident-end")` puis baseline invalidée, même en échec. La fonction réelle de fermeture (reset physique, libération bornée du cache, désactivation map-flash) reste inchangée. Aucun ajout de heap, ZIP runtime, audio, gameplay, texture ni SDL. Code flashé `04b9ff315f5714c7180301d734181acbbaf9e978` : double CI [PR 43967112121](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967112121) / [push 43967102641](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967102641) SUCCESS, 8 cas C++ réels + 12 négatifs, inventaire 43 wrappers métier normal/inverted/trace et 46 bringup (tous liés / appel direct). CYD physique `esp-cyd-inverted` test utilisateur du 16/11 23:53, log `platformio-device-monitor-261116-235307.log` SHA256 `7d148e00a91acb7a4850e7ffbf2a9925c122b2098597163fcdfa6e46ed219343` : fresh Entrance + LOAD slot04 V11 Entrance, 2× `RESIDENTRESET empty=1` (`released=18008 B`), deux retours menu, heap8 126876 B après chaque teardown audio, `shapeData=mediaTexels=NULL`, 0 underflow/recovery, gaps de seuil >90µs 1 et 2. Aucun passage nouvelle carte, TRACE matériel ou preuve des pixels desktop R-B. **Code figé après PASS**, CI finale documentation puis merger selon autorisation utilisateur.

---

## ARCH-RC2 — interposition de reset des stats PAK remplacée par hooks natifs : PASS matériel (16 novembre 2026)

La [PR #359](https://github.com/Kharn27/DoomRPG-RE/pull/359), documentée dans [ARCH-RC2](MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md), retire la première interposition `--wrap` **active**, `EspAssetPack_residentResetStats`, et remplace sa séquence TRACE avant/reset/après par une petite ABI C permanente détenue par `esp_asset_pack_io_probe.h`. **Aucune nouvelle allocation, PAK source, cache, rendu, son, framebuffer ou SDL**. Double CI code sur `4856581dae98037c5cbf61f9ad30603783196c32` [PR 43951075947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43951075947) / [push 43950975480](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43950975480) SUCCESS : 44/44 wrappers normal/inverted/trace et 47/47 bringup dans quatre ELF, 4 variantes oracle C++ et 6 cas négatifs. Retour CYD **inverted** du 16/11 (`platformio-device-monitor-261116-223920.log`, SHA256 `2d2bfe5d1e1e8b959acaa3a016bbdcde3dfed2124f07f9230c4f530e6666f0ad`) : 2 sessions Entrance (fresh + LOAD V11), 2× `RESIDENTRESET empty=1`, `shapeData=mediaTexels=NULL`, musique 0 underrun/0 recovery, heap8 min ALIVE 57180 B, retour 127080 B deux fois, sortie menu propre. La ligne `alternate-panel inversion=off` correspond à la polarité INV OFF du profil `esp-cyd-inverted`. **R-B reste bloqué jusqu'à la preuve pixel desktop full-frame** ; les tests n'incluent pas d'autre carte ni les hooks TRACE instrumentés sur matériel. Code figé après PASS ; documentation seule et CI HEAD documentaire à confirmer, PR non fusionnée sans accord.

---

## ARCH-RC1 — retrait mesuré de deux déclarations bringup obsolètes (16 novembre 2026)

La [PR #355](https://github.com/Kharn27/DoomRPG-RE/pull/355), créée sur le `main=34b9ddce42354fa65cbcf1e7b81aae1568a4ac6f` fusionné #354, élimine uniquement deux vieux flags `-Wl,--wrap=DoomRPG_probeNativeMenuSpriteFrame` et `-Wl,--wrap=DoomRPG_probeNativeMainMenuOverlay` du profil bringup. L'ARCH-RC0 avait prouvé **zéro symbole lié** pour ces deux sondes ; pas de suppression d'un owner firmware actif. Les vérifications [ARCH-RC1](MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md) imposent maintenant **45/45** flags/owners liés dans normal, inverted et trace, **48/48** bringup, avec témoin direct pour chacun, trois adaptateurs de logs du toolchain séparés et refus d'un flag retiré réintroduit. Les essais négatifs et quatre vrais ELF restent testés par CI. Double CI du code `7c7e429c29e117840fbf6016d559ddb2d7b8210b` **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782887871) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782850481). Aucun code source de jeu, moteur, écran, son R2e ou données modifié ; **pas de nouveau PASS matériel**, pas de gain SRAM revendiqué. Étape suivante R-C2 : étude du corps et consommateurs de la première véritable interposition native, puis changement strictement isolé et test CYD. R-B attend toujours une preuve pixel full-frame originale.

---

## ARCH-RC0 — inventaire des interpositions du linker avant refactorisation (16 novembre 2026)

Après fusion #351 sur `main=4844d4da3c65e7b4fd9ea4117a76ac676d23e764`, [PR #354](https://github.com/Kharn27/DoomRPG-RE/pull/354) ajoute un **audit hôte/ELF, sans toucher au firmware**, documenté dans [le milestone](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md). Le test `ESP32/test/native_wrap_linkage_inventory_host.py` lit les véritables déclarations `-Wl,--wrap` de `platformio.ini` et les preuves `nm -S`/`objdump -d` de chacun des quatre `firmware.elf`. Les deux releases utilisent **45 wrappers métier liés avec un témoin d'appel direct chacun** ; trace idem, bringup **48/50** (deux vieilles sondes sans symboles liés). Trois wrappers des logs ESP32 sont reconnus séparément comme toolchain ; tout autre wrapper lié non déclaré est refusé. Les JSON natifs sont publiés dans les artefacts CI, sans assets. Code `74a3ab8531f6beb574f436fa5cc0ed7e7b6a519a`, double CI **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781252701) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781245851). **Un appel direct désassemblé n'est pas une preuve de son exécution durant une partie** : cette cartographie n'autorise aucune suppression automatique des interpositions. Pas de changement rendu/audio R2e/PAK/SDL/FB/panneaux, aucun nouveau PASS matériel. Prochaines étapes : preuve full-frame desktop originale avant R-B, puis suppression **une frontière à la fois** en R-C avec parity et test CYD.

---

## Architecture post-SDL — fermeture officielle côté firmware et direction ESP32-native (16 novembre 2026)

Le [rapport d'audit post-SDL](ARCH_POST_SDL_AUDIT.md) / [PR #351](https://github.com/Kharn27/DoomRPG-RE/pull/351) part du vrai `main=c3be0e7b9bb1a5b521a3962bc0210065add8214f` après #349 : **aucun SDL réel ne subsiste dans le firmware**. Les 21 C desktop historiques sont des oracles, et les anciennes ABI/headers SDL de test restent volontairement sous `test/oracles`. La CI a désormais une preuve `.d` + ELF directe sur chacun des **quatre** firmwares (le profil inverted était auparavant couvert par parité des moteurs, sans scan F30 propre). Code `5c2e83a2bf8035927a1835b358d85d190395c03f`, deux runs **SUCCESS** [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778489195) / [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778458637). Cette PR est exclusivement CI/docs ; aucun changement firmware, LCD ou audio R2e, et aucun nouveau PASS hardware.

**Suite non-SDL** : [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340). Avant de découpler le vrai sampler mural de la résolution du successeur PAK (R-B), compléter les preuves pixels originales full-frame et les cas négatifs, puis une petite interface immutable/cache borné et des tests fail-closed ; poursuivre plus tard la réduction progressive des **45** `--wrap` du build normal (R-C) et les imports de headers legacy par consommateur (R-D). Garder `shapeData==NULL`, `mediaTexels==NULL`, le PAK natif, le framebuffer 160×120 RGB565 et un moteur partagé entre les deux dalles. **Le chantier SDL-F est clôturé, pas le travail de qualité architecturale.**

---

## SDL-F36 — `SDL.h` rejoint les oracles : plus aucun header SDL dans les includes firmware (15 novembre 2026)

Après fusion de [#348](https://github.com/Kharn27/DoomRPG-RE/pull/348) et base GitHub exacte `3fb287dc759cc6bd6d121b18a4a3f4d8fb8f9355`, [PR #349](https://github.com/Kharn27/DoomRPG-RE/pull/349) déplace `ESP32/include/SDL.h` en `ESP32/test/oracles/SDL.h` sans modification du blob `da1040d4fa36f70cafe1141f0d6e573741a3d575`. Le header reste exécutable dans les probes de référence SDL-A, desktop et geometry, avec chemins d'includes hôte explicites dans les anciens tests et la CI. Le pré-script SCons rejette un SDL.h revenu sous `ESP32/include` ou manquant sous `test/oracles`, deux scénarios adversariaux réels. Le nouveau test F36 contrôle types C11/ABI et blob exact. Après F35 (`SDL_mixer.h`), **plus de header SDL dans `ESP32/include`**, sans effacer le comportement de référence. Les anciennes branches `#include <SDL.h>` host/geometry et leurs signatures SDL ne sont pas automatiquement supprimées : la véritable fermeture native est vérifiée par les fichiers GCC `.d` F30 et les ELF. Aucun changement `ESP32/src`, du moteur natif partagé, des deux écrans, gammas, framebuffer, PAK ou gameplay. Double CI code [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765337965) **175/175 SUCCESS** et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765333693) **174/174 SUCCESS**. **Pas de flash CYD requis** pour cette isolation hôte. [Rapport de milestone](MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md).

---

## AUDIO-R2e — volume musical final retenu, PASS matériel CYD (15 novembre 2026)

[PR #350](https://github.com/Kharn27/DoomRPG-RE/pull/350) au-dessus de [PR #347 R2d](https://github.com/Kharn27/DoomRPG-RE/pull/347) ; [milestone R2e](MILESTONE_AUDIO_R2E_FINE_GAIN_PENDING_CYD.md), **firmware réellement testé** `63281d7aff25e549aaa5e6963d406d51b5fc3e2b`, log `platformio-device-monitor-261115-234914.log`. Gain mono PCM16 `/14` (+1,16 dB linéaire sur R2d), limitation douce ±96→±112 DAC, `witness=none`. Audio Entrance ~**49 secondes, 0 underrun, 0 recovery**, `pumpCalls=134`, `pumpReads=187`, SD lecture max **4165µs**, préfixe produit/consommé FNV `a69b262c`, DAC codes 23..236. RAM gameplay min observé **59232 octets** près de sortie, `largest8=45044` ; `FINAL` coupe timer/DAC, ferme SD et restaure `heap8=127152`. Gameplay déplacements, porte, dialogues, HUB OK. Utilisateur trouve le son « pas mal » et demande la fusion **des deux PR dans l'ordre**. *PASS fluide + volume accepté* ; « moirage » analogique léger pas éliminé ni diagnostiqué, pas de preuve sur WAV complet ~293s. Ne pas perdre le jalon R2d (pompe/ring/diagnostics). Ajouts post-PASS docs-only.

## AUDIO-R2d — musique Entrance fluide sur vrai CYD, niveau/bruit à peaufiner (15 novembre 2026)

[PR #347](https://github.com/Kharn27/DoomRPG-RE/pull/347), [milestone matériel détaillé](MILESTONE_AUDIO_R2D_CYD_STREAMING_PASS.md), source testée `efae363b8a9c9b2976a4dd5f1f353b699c92c3f3`. Deux sessions réelles `M_STALKS.wav` Entrance (fresh puis LOAD V11), **1 564 383 + 800 251 ticks DAC** (~71 s + 36 s), **0 underrun, 0 reprise, 0 gap>90us**, pump inter-images vérifiée (**195/148 appels**), SD lecture max **4256 µs**. Deux `FINAL reason=SESSION_EXIT` avec DAC et timer arrêtés, fichier fermé, heap8 retour à **127152 B**. `heap8` gameplay minimum publié **56808 B**, `largest8` **45044 B**. Gameplay, dialogue, porte, attaque Malwrath stables, **aucun WDT/panic dans le log**. Retour utilisateur : mouvement fluide et aucun défaut de saturation, mais volume à 100 % encore un peu faible, léger bruit de « moirage » audible. **PASS transport, non PASS qualité finale ni piste 293 s intégrale**. Garder l'empreinte source R2d ; tout ajustement tonal/gain séparé, sans accuser DAC/WAV/backlight sans A/B. Pas de merge automatique.

## AUDIO-R1l — timer PCM propre à froid, maintenant en gameplay actif : PASS matériel limité (15 novembre 2026)

[PR #342](https://github.com/Kharn27/DoomRPG-RE/pull/342) en draft, firmware normal `esp32-cyd`, vrai classic CYD sans PSRAM, HP 8 Ω ; code testé `9bdb8593427e0f788d7af2708616b69f9a40edf3`, [CI push 167/167 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43756187066), [milestone R1l](MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md). **Retour utilisateur : « Ca marche pas mal, pas vu d ralentissement »**. Le probe **n'est plus au boot** : premier gameplay Entrance, préflight 1 s DAC OFF, 8 s PCM 440Hz par timer TG1/T1 ISR IRAM → DAC2/GPIO26 sans I²S, sans DMA, sans lecture SD. `[AUDIOR1L] CLOCK measuredHz=15970 frames=16000` ; `FINAL status=PASS-TRANSPORT playedFrames=128000 toneElapsedUs=8016122 maxGapCycles=22977 gapsOver125us=0 maxIsrCycles=326 cpuMHz=240 heap8Before=84544 heap8After=84516 largest8=61428 timer=OFF dacPad=OFF`. À 240 MHz, **pire intervalle ≈95,74 µs** et **pire corps ISR ≈1,36 µs**, sans gap >125 µs. Déplacements et rotations, deux ramassages Armor Shard, porte et touche simultanés visibles dans le log ; pas de ralentissement signalé. Les dialogues et HUB apparaissent **après** la fin du son, pas comme tests simultanés.

**Statut strict : PASS transport + interactions gameplay concurrentes pour la tonalité bornée, appréciation auditive favorable ; pas de validation WAV/ADPCM, lecteur musique, endurance, sortie anticipée, ni de preuve de nettoyage après EXIT en cours de lecture.** L'ancien I²S/APLL grésillait malgré débit nominal 16kHz. Préserver GPIO25 tactile et les invariants `shapeData=mediaTexels=NULL`. La PR ne doit pas être fusionnée telle quelle (probes I²S/CW historiques encore dans l'arbre et API timer exploratoire) ; prochain jalon : ownership audio permanent, teardown/EXIT et buffers PCM bornés avant streaming SD.

## AUDIO-R1k — PCM direct au DAC : PASS acoustique à froid, gameplay encore non validé (15 novembre 2026)

[PR #342](https://github.com/Kharn27/DoomRPG-RE/pull/342) (draft, non fusionnée), [milestone R1k](MILESTONE_AUDIO_R1_GPIO26_PCM_PENDING_CYD.md), firmware normal `esp32-cyd`, nouveau classic CYD HP 8 Ω sans PSRAM. **Résultat réel** : 440Hz I²S/APLL 16kHz `DONE` mais toujours grésillant périodiquement ; 440Hz **PCM généré par timer TG1/T1 → DAC2 GPIO26 sans I²S ni DMA**, **128000 échantillons en 8,009889s**, `PASS-TRANSPORT`, **propre à l'oreille** ; cosinus matériel 440Hz également propre. R1k utilise 400 octets de table sinus DRAM en ISR IRAM, pas de SD/ZIP/PSRAM, GPIO25 non touché. CADENCE préflight affichée 15838Hz biaisée par polling 10ms ; la régularité ISR/charge CPU n'est **pas encore** établie. I²S `measuredHz=16000 errors=0 dmaErrorEvents=0` et pourtant mauvais son. Boot suivant les tests : TFT, SD 240MiB, PAK 241, MENU_MAIN et ALIVE présents sans WDT dans l'extrait. **Validation limitée au coldboot : backend PCM durant gameplay, coexistence tactile/SD, buffers bornés et streaming musique restent PENDING ; PR non merge-ready.**

## SDL-F35 — `SDL_mixer.h` est désormais uniquement une référence hôte (15 novembre 2026)

[PR #348](https://github.com/Kharn27/DoomRPG-RE/pull/348) : le shim `SDL_mixer.h` n'est plus proposé dans `ESP32/include`. Son blob Git historique `59fe49318cb550277f999b5c6307c746eb7f6ad8` réside sans aucune modification dans [`test/oracles/SDL_mixer.h`](test/oracles/SDL_mixer.h). Les tests hôte F23/F31 utilisent explicitement ce répertoire et continuent de compiler les vrais `Sound_t` / `SoundChannel_t` en C11 avec parité native/desktop/geometry ; F35 ajoute un probe direct du blob et des types. Le pré-script de compilation rejette la résurrection du fichier en production et la perte de l'oracle, les deux cas étant réellement exercés dans le faux projet SCons. Le vrai `src/Sound.h` garde son type pointeur `Mix_Chunk` opaque pour le firmware (F31). Le shim `SDL.h` demeure volontairement disponible pour les autres références historiques. **Double CI source [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762478877)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762438757) : 173/173 SUCCESS chacun**, quatre firmware dont le profil inversé, parité compiledb et audit ELF. Aucun moteur ou rendu modifié ; aucun test CYD supplémentaire nécessaire pour ce déplacement seul. [Compte rendu](MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md).

---

## SDL-F34 — ancienne déclaration d'écran SDL rangée avec ses oracles (15 novembre 2026)

Sur [PR #346](https://github.com/Kharn27/DoomRPG-RE/pull/346), `ESP32/include/esp32_sdl_platform.h` rejoint les sources de référence `ESP32/test/oracles/esp32_sdl_platform.h` sans modification du blob Git `6d89897ebbcccaba4dd7e041520fc7776bae6142`. Le véritable shim `esp32_sdl.cpp` archivé continue de l'inclure depuis le même dossier, et l'oracle SDL-A hôte continue de compiler et exécuter ce code original. Le script de build et son test adversarial refusent explicitement la réapparition du header dans les includes firmware ou la disparition de son oracle ; le test SDL-F3 vérifie le hash du header et les imports des sources natives. Les headers `ESP32/include/SDL.h` et `SDL_mixer.h` sont préservés car des probes ABI host/geometry les compilent encore. [Milestone complet](MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md), [code CI run 43759889292](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43759889292) **172/172 SUCCESS**. Aucun changement de TU compilée, du moteur partagé, des données PAK, du rendu, de la configuration LCD ou du gameplay. Cette séparation source est **CI-only** : aucun flash ni PASS matériel nouveau requis.

---

## SDL-F33 — shim SDL historique classé comme oracle exécutable (15 novembre 2026)

Après [#344](https://github.com/Kharn27/DoomRPG-RE/pull/344), [#345](https://github.com/Kharn27/DoomRPG-RE/pull/345) retire `esp32_sdl.cpp` de `ESP32/src` **sans modifier un octet** de son code : l'implémentation originale vit désormais dans [`test/oracles/esp32_sdl.cpp`](test/oracles/esp32_sdl.cpp), SHA Git `b8385250706b8b5396c3f3808e5084ad1f318425`. C'est une source de référence pour les tests, pas le moteur CYD. `sdl_shim_permanent_host.py` continue de compiler/exécuter le shim hôte ; `sdl_f3_uncompiled_shim_host.py` épingle le blob ; `doomrpg_oracle_retirement_host.py` valide les refus du script SCons si le shim revient dans `src` ou si l'oracle manque. Le filtre source continue d'exclure le shim, et les contrôles compiledb/ELF valident quatre environnements. [Milestone et preuve de CI](MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md) : [run 43758021712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43758021712), **172/172 SUCCESS** avant documentation. Aucun changement du firmware compilé, des données PAK, du framebuffer, des gammas/polarités LCD ou des états gameplay. Aucune validation sur CYD nécessaire pour ce simple déplacement. Les `SDL.h` et `esp32_sdl_platform.h` restants sont des matériaux hôte/oracle ; les traiter dans un autre jalon si leurs dépendances le permettent.

---

## SDL-F32 — sources SDL BMP conservées uniquement comme oracles (15 novembre 2026)

Le vieux décodeur `Esp32Bmp_LoadRW` (SDL_RWops/SDL_Surface) et son header ne vivent plus dans `ESP32/src` ou `ESP32/include`, mais dans [`test/oracles/`](test/oracles/README.md), avec **les blobs Git exacts** `88a62dfd` et `f896aa52`. Ils ne sont pas de nouvelles dépendances runtime : les exclusions fail-closed `-<esp32_bmp.cpp>` et `-<esp32_sdl.cpp>` restent dans PlatformIO. Le runtime lit toujours les BMP depuis `/DoomRPG-ESP32.pak` via `EspNativeIndexedBmp_open` puis `EspNativeImage_loadPack` et `EspNativeTexture_adoptIndexed`. Les tests SDL-F22 et SDL-B7 lisent maintenant les oracles sans changer leurs octets, et l'inventaire compiledb/ELF demeure obligatoire pour chaque build. [PR #344](https://github.com/Kharn27/DoomRPG-RE/pull/344) : [CI de code 172/172 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43755597549), déplacement seul **sans changement firmware ni validation CYD revendiquée**.

---

## Deux CYD / un seul moteur : garde-fou pour toute future modification (15 novembre 2026)

[Contrat du build commun](CYD_DUAL_BUILD_CORE_PARITY.md). `esp-cyd-inverted` hérite de `esp32-cyd`, mêmes 171 unités C/C++ natives et mêmes `-D` hors sélecteur LCD ; validation depuis les **vraies** bases de compilation PlatformIO par `ESP32/test/cyd_dual_build_core_parity_host.py`, en plus du test du code C++ écran. Chaque future modification du gameplay/renderer/PAK entre automatiquement dans **les deux firmwares** ; un écart accidentel fera échouer la CI. Premier candidat `9eed5bdff3a519ec7a52573abadae2bf10e4f64f`, double CI 172/172 SUCCESS. Ajustement du rendu gamma historique sur premier CYD : **milestone séparé après fusion**, par test optique, jamais un fork du raster ou du RGB565. Gamma du second CYD toujours expérimentale tant que version visuelle exacte n'est pas vérifiée.

---

## Architecture — R-A2b CYD matériel + build `esp-cyd-inverted` (15 novembre 2026)

[Rapport de PASS et protocole de comparaison](MILESTONE_PR341_ARCH_RA2B_CYD_PASS_AND_PANEL_VARIANT.md). Firmware normal testé sur vrai CYD : **48 traces FNV**, **10 captures de priming** non-golden, **38 frames post-READY**, **19 poses distinctes**, 2 sessions dont LOAD V11, aucun WDT/panic ; médianes renderer total **85954 us**, TFT present **36664 us**, partition flash brute **5321 us** ; cache SD non mesuré car `backing=flash`. Ancien parseur RA2b corrigé pour invalider l'autorisation `ENGINESESSION READY` lors de `SYSEXIT`/`TRANSITIONLOAD` de la session suivante. Pas de comparaison full-frame desktop. Drop manquant après mort du Malwrath : `3803b605 & 0xff = 5 < 51`, **pas de drop normal**, aucun code combat changé. `esp-cyd-inverted` ajouté à `ESP32/platformio.ini` comme héritage strict du build normal, delta matériel LCD **INV OFF** contre **INV ON** ; gamma, BGR, framebuffer, touch, PAK, GPU/renderer inchangés. Build CI standalone, RAM statique identique 80736 B, flash +32 B ; **confirmation visuelle du nouveau panneau nécessaire**. Code candidat `6b4360b76109c2d25f695df2cae73972c55731d3`, double CI 170/170 SUCCESS, doc-only ensuite.

---
## Architecture R-A2b — capture native des golden frames et séparation SD/flash (15 novembre 2026)

[Protocole de test matériel](MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md) sur [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Le firmware normal `esp32-cyd` inclut temporairement `DOOMRPG_RA2B_CAPTURE=1` : maximum 48 lignes `[RA2B] FRAME` après des compositions cardinales publiées, avec les quatre FNV déjà calculés, les poses, les temps de phases et les lectures physiques PAK, **SD seek+read** versus **flash brute**. Rien ne copie le framebuffer, ne réintroduit le ZIP ni `mediaTexels` et ne modifie le rendu. Parseur hôte `ESP32/test/ra2b_frame_capture_host.py --self-test`, mode `--log ... --pak ... --out ...` puis `--compare ...` avec SHA-256 R-A2a et au moins 3 poses uniques après `ENGINESESSION READY`. Candidat source `f1e7e32ed0a8d7c1db5c28130281a041e63bfed6`, double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734342617) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734337269) **168/168 SUCCESS**. Normal RAM statique 80736 B, flash 861089 B. Le log matériel et le golden résultant **sont encore attendus** ; des FNV natifs ne prouvent pas la parité contre des pixels desktop non capturés. R-B pas démarré.

---

## R-A2a — PAK et ZIP originaux : catalogue mural compact reconstitué et goldens (15 novembre 2026)

[Rapport de validation des originaux](ARCH_RA2A_ORIGINAL_ASSETS_VALIDATION.md), [référence de hashes sans contenu propriétaire](test/ra2_original_asset_fingerprints.json), [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Les uploads ont été inspectés localement : **241/241 fichiers ZIP↔PAK identiques**, BSP Entrance valide, **33 IDs logiques/132 phases/38 blocs uniques**. Atlas legacy *hôte* compact (77824 B) FNV `76568395`; 7 des 37 frontières ne peuvent pas être remplacées par l'octet physiquement suivant du PAK. Frontières CYD vérifiées sur vrais assets : actual40 source20480 → actual68/source32768 : **brut `b5` vs compact `11`**, pixel color différent ; actual112/source65536 → actual116/source69632 : `a7`. Golden FNV pixel RGB565 sur deux murs : `2d6445f1` et `a57dc6c1`. Code runner hôte `--pak ... --zip ... --expect-original` avec SHA256 et comparaisons complètes, sans inscrire les fichiers en GitHub. CI du code [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708950493) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708945976) **SUCCESS 167/167**, fixtures CI **synthétiques**. Le test C sur les deux uploads réels reste à exécuter en hôte ; pas de golden full-frame, pas de mesure SD ou de nouveau PASS CYD. Aucun changement du firmware/PAK runtime/cache/--wrap.

---

## Architecture R-A2a — format PAK-v2 et atlas mural compact, oracle hôte validé (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341) et [audit technique](ARCH_RA2A_PACK_WALL_ATLAS_AUDIT.md). `src/Render.c::Render_loadTexels` trie puis compacte les textures utilisées de la carte. Le test indépendant utilise `intro.bsp`, `mappings.bin`, `wtexels.bin`, `palettes.bin` et les fonctions réelles `Render_SpanMode0` / `sampleWallSpan`. Double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701781214) + [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701777718) **SUCCESS 167/167** au HEAD code `358aeb05adf3e078859e039cf7e3606dfd39034b`. Mini-PAK CI synthétique, **pas le PAK original** : mode `--pak <fichier>` disponible pour comparer les vraies ressources sur hôte. R-A1 PASS CYD inchangé ; R-A2a reste à valider avec le vrai PAK avant R-B et une éventuelle parité full frame. Aucun changement firmware, SRAM, runtime ZIP, renderer ou liens `--wrap`.

---

## Architecture R-A1 — original Render_SpanMode0 comparé au sampler natif : PASS CYD (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [rapport matériel](MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md), [audit/limites](ARCH_RA1_WALL_SPAN_AUDIT.md), [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340). Base `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`, candidat `6a9f4b384649259674e99d3ec82ecc29699be217`. Oracle host réel legacy `src/Render.c::Render_SpanMode0` + fonctions natives extraites, 4098 pixels et FNV golden `ae456812`, ancien corpus fail-closed conservé. Les deux CI 166/166 [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698457010)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698451658) SUCCESS sur le candidat. **Aucun changement du firmware/PAK/mémoire/wrap/RNG**.

Log CYD `platformio-device-monitor-261115-103040.log` SHA256 `fdce8c8f1e85f6f104c619e1239da4f39b0f459e42a41830c7f0922cb8859d2d` : 1997 lignes, 240825 B, 2 sessions Entrance, 9 dialogues, 7 portes, 18 mini-pickups, Malwrath vaincu, EXIT ×2, LOAD V11, marge heap8 27892/27080 B, largest8 61428 B, deux resident resets `empty=1`, 25 ALIVE jusqu'à 133962ms, aucune panne. **14 `BOUNDARY-INLINE`** sur deux vrais couples (10× actual40→68, 4× actual112→116), sans `SPAN_OOB` ni échec de frame. Pas de lecture des vrais `mappings.bin/wtexels.bin` dans l'oracle host, pas de golden complet ni métriques I/O/latence SD et pas de SAVE V11 neuf : ce sont des tâches R-A2, ne pas commencer R-B sur la seule base de R-A1. Post-PASS documents seuls, CI post-doc exigée.

---

## SDL-F31 — Sound.h natif opaque : PASS réel sur classic CYD (15 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [milestone F31](MILESTONE_PR339_SDL_F31_SOUND_OPAQUE_PENDING_CYD.md), [F30 matériel](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md). Candidat F31 source `fbb949ca1b0733a998e9c2856494946bbe5dc1c3` (HEAD doc testé `d007a2b8a5889299d980a58e6b4c8c76fda85288`), `src/Sound.h` déclare `Mix_Chunk` sans importer `SDL_mixer.h` sur ESP32 natif ; hôte/oracle conservent l'import legacy, corps C inchangés, ABI C11 exacte. [CI PR #43629546936](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629546936) et [push #43629542251](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629542251) **SUCCESS 166/166** ; 513 TUs réels via GCC `.d` : zéro `SDL.h`, `SDL_Video.h`, `SDL_mixer.h` et `Z_Zip.h`; 3 firmwares et ELF SDL-free. RAM statique normale 80736 B, flash 860177 B.

**PASS Serial normal `esp32-cyd`** `platformio-device-monitor-261115-094251.log` (**1530 lignes, 176784 octets, SHA256 `c6a4a6bfac49c71d9deedaba34650af9f9edb7f0f4fb6f273f0616d24f98e6fa`**). Boot unique, PSRAM 0, SD/PAK 241, Options thèmes CLASSIC/INFERNO/PHOSPHORE et 4 sauvegardes config V3, intro → Entrance, gameplay/2 caisses/portes/6 dialogues/7 pickups, EXIT propre, LOAD V11 slot04 5604 B exact, Malwrath attaquant puis tué, drop natif Sm Medkit tile285 ramassé (inventaire 4→5), deuxième EXIT, deux `RESIDENTRESET empty=1` (+18008 B), deux `HEADROOM_OK` (margin8 27892/27080), `shapeData=mediaTexels=0` et dernier ALIVE 115631ms sans panics/WDT. **4 `BOUNDARY-INLINE` diagnostics connus**, aucune preuve de drop visible avant pickup et **pas de nouvelle écriture SAVE V11**. L'utilisateur a autorisé la fusion et la poursuite de l'audit SDL. Note : l'ancien paragraphe pré-test F31, s'il est retrouvé dans l'historique, est remplacé par ce PASS.

## PR #336 — palettes MENU_MAIN Classic / Inferno / Phosphore : PASS visuel (14 novembre 2026)

[PR #336](https://github.com/Kharn27/DoomRPG-RE/pull/336) et [milestone](MILESTONE_PR336_NATIVE_MENU_THEMES_VISUAL_PASS.md). Dégradés de glyphes RGB565 : Classic jaune pâle/bronze doré/rouge cuivré `ff34/f5aa/d225` ; Inferno rouge pâle/rouge intermédiaire/rouge historique `fe78/e30c/c002` ; Phosphore vert pâle/vert électrique historique/turquoise `c7b8/87e0/2638`. `EspMainMenuSkin_uiInk()` suit le haut ; six pixels de hauteur de LOADING réaccordés en Classic/Phosphore, **pas de changement** du LOADING rouge Inferno. Aucun changement de géométrie, assets, ownership, PAK, accents de métal, couleurs gameplay ou mémoire mutable. CI [43596365897](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43596365897) **verte 163/163** sur candidat `71f3c2fddf5a06b47482b5241a297c51681a45d2`. Autorisation de fusion donnée par l'utilisateur après retouches visuelles. Ne pas inventer de nouveaux logs Serial ou chiffres RAM pour #336.

## SDL-F30 — dépendances GCC transitives SDL absentes : PASS réel (14 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [rapport matériel](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base F29 `e74e53d1d7db0da5f09af1b72c085d7d4f0a7bf6`, candidat CI+CYD `50f5356d2991ec703dd48d3381ffc3f28c8feb82`. GCC `.d` de 171 C/C++ compilés × trois profils prouve **0 SDL.h et 0 SDL_Video.h** directs et indirects, après découverte `engine_stubs.c → Z_Zip.h → SDL.h` puis garde host/geometry-only de l'unique include ZIP. Original Git blob C intégral restaurable par oracle, desktop intact, 3 builds/ELF vérifiés [43598246206](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43598246206) **SUCCESS**, normal RAM statique 80736 B, flash 860177 B. Serial `platformio-device-monitor-261114-193843.log`, SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab` : boot sain, 0 PSRAM, SD/PAK, intro → Entrance gameplay, loot, portes, dialogues, combats et MONSTER3GOAL, EXIT / LOAD V11 slot04 / second EXIT, config menu, deux `RESIDENTRESET empty=1`, deux `HEADROOM_OK`, `shapeData/mediaTexels=0`, dernier ALIVE 220854 ms. Aucun test de nouvelle écriture SAVE V11. Les 8 `BOUNDARY-INLINE` sont un garde texture connu. `SDL_mixer.h` opaque reste historiquement inclus par Sound.h : **reste à examiner**, ne pas extrapoler « zéro shim SDL résiduel ». L'utilisateur demande de poursuivre sur la même branche #339 sans fusion. Main a reçu séparément PR #336, hors test F30.

## SDL-F29 — dernier groupe menu sans SDL.h direct natif : PASS réel (14 novembre 2026)

[PR #338](https://github.com/Kharn27/DoomRPG-RE/pull/338), [milestone complet](MILESTONE_PR338_SDL_F29_NATIVE_MAIN_MENU_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base `main=e1fd6faabd715ce1b64eea54ecfdf99d64724a8c`, candidat firmware `a8422cf18fe09d8842ba01117aacf113365bb118`, sept TUs C main-menu et onze imports `SDL.h` gardés pour desktop/geometry-oracle. Aucune modification fonctionnelle des corps C, menus, HELP, thème, touch, gameplay, heap, PAK, sauvegardes. Exact Git blobs 7/7 restaurés en inversant 11 guards ; ABI C11 native/host/geometry, compiledb trois profils, 3 ELF sans fonction SDL ; CI du candidat [push #43594578281](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43594578281) et [PR #43594582041](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43594582041) **164/164 SUCCESS** chacun. Normal RAM statique 80736B, flash 860173B sans changement vs F28.

Log matériel `platformio-device-monitor-261114-133512.log` : 1840 lignes / 210034 octets / SHA256 `dee9cfdf2aa9e085b71e36b45e841e6c2ca1ad8ad549e03cd540edd278c82393`, 1 POWERON_RESET, ESP32-D0WD-V3/PSRAM0, SD/PAK241. HELP/BACK, START→intro/disposal (34116B)→Entrance, LOAD V11 slot04 (5604B), deux sessions natives, 6 dialogues complets (5 script + standalone), 4 portes animées, 14 miniatures pickup complètes, 3 MONSTERCOMBAT COMMIT Malwrath HP11→7→3→0 et 3 MONSTERRETAL COMMIT projectiles, 17 MONSTERACTIVESEQ COMPLETE ; drop def99 produit mais masqué `player-tile`. Deux HUB EXIT/RESIDENTRESET empty=1 et deux retours menu 4c01eb2b, puis OPTIONS/VIDEO/LUMINOSITÉ et THEME 1→0 persisté SD, BACK vers menu 27aec59e. 2 HEADROOM_OK, margin8 28092/27280B, largest8 gameplay61428B, `shapeData=mediaTexels=NULL`, 23 ALIVE jusqu'à 121878ms et aucun WDT/panic. Diagnostics `NATIVEFRAME BOUNDARY-INLINE` 8× connus. Aucun MONSTER3GOAL/MONSTERMOVE COMMIT dans ce parcours, ni SAVE neuf/audio physique/visibilité réelle du drop ; ne pas les prétendre validés. Post-PASS seules les trois docs Markdown évoluent. Suite : revue des headers SDL transitifs et du périmètre réellement compilé, sans annoncer « totalement SDL-free » avant l'audit.

---

## SDL-F28 — guards natifs de six sources rendu/intro : PASS matériel (14 novembre 2026)

[PR #337](https://github.com/Kharn27/DoomRPG-RE/pull/337), [milestone](MILESTONE_PR337_SDL_F28_NATIVE_RENDER_INTRO_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Main base exact `2c6a96964b70ec3bc3c1a15e2b21941eb91babb4`, candidat F28 `300e286a0a8d2cb3c283e6fc2a390e8e2b26886e`; 6 unités C `ESP32/src` (dynamic line, intro state, plane/sprite renderers, geometry primitives, first-frame color wrapper) **gardent SDL.h pour desktop/geometry-oracle uniquement**. Le code de rendu, l'intro, leurs allocations et les données ne changent pas. Test F28 Git blobs originaux 6/6, C11 ABI native/desktop/oracle, compiledb 3 profils ; mise à jour SDL-F18 historique limitée au script. CI de candidature [push #43519205006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519205006) et [PR #43519213997](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519213997) **163/163 SUCCESS chacune**, 3 profils ELF 0 fonctions SDL ; normal RAM 80736B flash 860173B.

Log physique `platformio-device-monitor-261114-130441.log` : **1916 lignes / 235856 octets / SHA256 `0baec4673fc62e37551bdd041e8c77e14e938d94008678898edceee9aeae7e6f`**, POWERON_RESET, PSRAM=0, framebuffer160×120 RGB565 et PAK241 ; HELP/BACK/OPTIONS puis thème **INFERNO(1)→CLASSIC(0)** persisté SD v3, menu fingerprint `4c01eb2b` au boot puis `27aec59e` aux deux sorties après changement de thème. Intro complète/disposal récupère 34080B, map Entrance arena14095, 2 sessions (nouvelle partie + LOAD V11 slot04 5604B), 5 dialogues complets (dont 1 standalone), 7 portes, 17 pickups mini complets, 6 combats avec 3 kills, 4 ripostes, 6 mouvements subtype4 MONSTER3GOAL COMMIT, 37 tours complets ; Malwrath triple projectile, gib FX, drop def92 visible=1 dans le runtime (affichage LCD non prouvé). HEADROOM_OK **2× margin8 27892B/27080B**, largest8=61428B, RESIDENTRESET **2× released18008 empty=1**, SYSEXIT **2× menu frame=27aec59e**, 26 ALIVE jusqu'à 137355ms, `shapeData=mediaTexels=NULL`, aucune panne WDT. 12 témoins diagnostiques `NATIVEFRAME BOUNDARY-INLINE` préexistants ; aucun MONSTERMOVE COMMIT générique ; pas de SAVE neuf ni audio/rare-drop. Post-PASS uniquement trois docs Markdown, CI finale requise. Sept imports SDL.h non gardés menu restants (ancien shim exclu), plus audit headers transitive à venir.

---

## SDL-F27 — 10 imports directs SDL.h gameplay isolés : PASS CYD, conservation de HELP #332 (13 novembre 2026)

[PR #335](https://github.com/Kharn27/DoomRPG-RE/pull/335), [milestone](MILESTONE_PR335_SDL_F27_NATIVE_GAMEPLAY_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base F27 originelle `0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca`, candidat testé `5644d7b06623bdb4a4b7fe53d4fd5e9a9ffcc857`, base réellement actuelle après fusion HELP PR332 `17e46f3f2f8bdfe40207c37560d8ba7ff73ac135`, code F27 rejoué `671853fc0b5ddc24e3c2734c964229e13eda83c7` avec **les mêmes Git blobs des 10 sources**. Les gardes autour de `<SDL.h>` gardent SDL pour desktop et geometry oracle, le retirent dans ESP32 natif. Les corps C ne sont pas modifiés, l'oracle F18 historique préservé, le script F27 reconstruit les 10 sources originales exactement et compile les ABI native/host/geometry. Workflow inclut aussi les ajouts HELP #332.

Test Serial matériel `platformio-device-monitor-261113-230223.log` SHA256 `ce8e93a702b9721a7d9fec3df3df42ddb9b05ba06e26d7c00cfbdbf8b75636d8` : 2290 lignes / 283290 octets, 1 boot POWERON_RESET, 0 PSRAM, 241 entrées PAK. HELP/BACK, full intro, 2 sessions Entrance avec LOAD V11 slot04 (5604B), 7 dialogues CLOSE (6 event + 1 standalone), 8× DOORANIM COMPLETE, 22× PICKUPMINI START/END, caisse, 45× tour ordonné, 6× riposte, 6× combats dont trois kills (Malwrath 11→8→4→0), 5× MONSTER3GOAL COMMIT **réels** et aucun MONSTERMOVE COMMIT générique. 2× RAM HEADROOM_OK margin8 28092/27280B, largest8=61428B, 2× RESIDENTRESET released18008 empty=1, 2× SYSEXIT MENU-READY frame=4c01eb2b, 32× ALIVE jusqu'à 167978ms ; shapeData/mediaTexels NULL ; aucun crash/WDT. Drop `def99` committé mais cullé sur player-tile (visibilité pas confirmée), `NATIVEFRAME BOUNDARY-INLINE` déjà connu ; nouveau SAVE, OPTIONS/audio, rare drop non validés. CI pré-rebase [push #43335084464](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335084464) et [PR #43335093544](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335093544) 162/162 SUCCESS chacune. CI post-rebase+docs exigée avant fusion. Après code-replay sur HELP #332, **un seul commit de documentation à trois fichiers Markdown** ; aucune mutation des dix sources suite au test, mais composition du code HELP #332 déjà fusionné à contrôler dans CI. Aucun gain heap dynamique attribué aux guards. SDL hors ELF déjà prouvé ; résidus de headers et autres TUs restent à extraire.

---

## PR #332 — pages d'aide CYD : retouches visuelles validées (13 novembre 2026)

[PR #332](https://github.com/Kharn27/DoomRPG-RE/pull/332) et [milestone](MILESTONE_PR332_HELP_VISUAL_CYD_PASS.md). Après plusieurs retours sur le **vrai classic CYD**, l'utilisateur approuve le rendu par **« ok tu peux fusionner ;) »** ; firmware candidat `e376d109ebfd1a1f5c488633d8a4b360abf1f995`, profil normal `esp32-cyd`. Portée **PASS visuel**, aucun log Serial fourni avec cet accord : ne pas inventer mesures de RAM ni résultats de gameplay. HELP MAIN GAMEPLAY : boucle TURN préservée, chevrons à 3px indépendamment, labels WPN PREV/NEXT centrés. HELP BOTTOM HUD BAR : aperçu PAK remonté, plus d'angles orange **dans l'aide seulement**, bouton munitions complet gris→bleu sur 48×16, légendes LEFT/CENTER/RIGHT réorganisées et « Touch for weapon menu ». HELP WEAPON SELECT : 12/12 armes de démo PAK éclaircies **en place** (cache fixe 17 280 B), bouton de la barre supérieur agrandi à 46×15 et respirant avec le même algo/cadence. Les hitboxes de jeu, le runtime PAK, les vrais états joueur et le HUD gameplay ne changent pas. CI candidat **SUCCESS** [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43333644487) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43333652444), trois builds. Après intégration `main=0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca` au commit `51b3fca33b47165ad8ed0876196489ebb56de5ef`, les **quatre blobs production restent identiques** au candidat. Documentation post-PASS séparée de toute modification du firmware.

## SDL-F26 — retrait des imports SDL.h du groupe mouvement monstre + header RNG : PASS CYD (13 novembre 2026)

[PR #334](https://github.com/Kharn27/DoomRPG-RE/pull/334), [milestone](MILESTONE_PR334_SDL_F26_MONSTER_MOVEMENT_RNG_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Vrai main de départ `3a97726d5ebe57309b84f3c56c0c0ccf6a130f44`, firmware flashé `f4561781dd7f58fd97a802a6a480b4554bdcf2cc`. Cinq TUs compilées `esp_native_gameplay_monster_movement.c`, `esp_native_gameplay_monster_movement_publish.c`, `esp_native_gameplay_monster_three_goal_turn.c`, `esp_native_gameplay_monster_turn.c`, `esp_native_gameplay_monster_state.c` et header public `esp_native_rng_replay_guard.h` importent `SDL.h` uniquement côté desktop/geometry-oracle ; aucun changement de corps C/declarations/header ABI. Oracle six Git blobs reconstitués exactement, C11 ABI des vrais headers en native, desktop et geometry, audit compiledb 3 profils/ELF zéro fonction SDL. CI [push #43331590701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43331590701) et [PR #43331648772](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43331648772) : **SUCCESS 161/161 étapes chacune**.

**Test hardware** `platformio-device-monitor-261113-005232.log` : 1799 lignes / 215667 octets, SHA256 `f941ebe69151bcc7f9c30d480872aec58254cd85fb6a308930aabff24aaf355c` ; classic CYD 4Mo sans PSRAM, un POWERON_RESET. HELP/BACK, intro entière, Entrance, 5 dialogues ouverts/fermés (dont standalone et opcode26), note, 6 portes animées, 16 mini-pickups complets et caisse, 2 sorties au menu avec RESIDENTRESET released=18008 empty=1 et frame=4c01eb2b. LOAD V11 slot04 (5604B) exact ; combat Malwrath HP11→7→3→0, 3 ripostes sérialisées, projectile + RNG, 33 tours complets, **aucun mouvement monstre COMMIT effectif dans cette capture**. 2 HEADROOM_OK marges heap8 28092/27280 B, largest8 jeu 61428 B, shapeData/mediaTexels NULL, 25 ALIVE jusqu'à 128697ms, aucun WDT/panic. Drop def92 créé mais cullé player-tile (visibilité non prouvée), rare defTile100 absent. UI OPTIONS/audio, nouveau SAVE non testés. Aucun gain RAM dynamique imputable à cette suppression d'includes. Après PASS : docs Markdown uniquement puis CI finale. Attention : des includes SDL natifs/hôtes subsistent dans d'autres fichiers, SDL-free global non prouvé.

---

## SDL-F25 — garde SDL.h des quatre unités C de combat monstre : PASS CYD (13 novembre 2026)

[PR #333](https://github.com/Kharn27/DoomRPG-RE/pull/333), [milestone](MILESTONE_PR333_SDL_F25_MONSTER_COMBAT_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base réelle `main=1e352fb3510e1d637a67d693000b7954fb3e21e0`, firmware normal testé `cfb8ca39b8e46221572f4e762725e4fe443ced4a`. Quatre TUs natives réellement compilées (`esp_native_gameplay_monster_active_sequence.c`, `esp_native_gameplay_monster_attack_visual.c`, `esp_native_gameplay_monster_combat.c`, `esp_native_gameplay_monster_retaliation.c`) conservent `SDL.h` uniquement côté desktop/geometry-oracle. Corps C bit-à-bit identiques, blobs Git historiques reconstruits ; nouvel oracle Python C11 ABI des vraies headers, contrôle compiledb des trois profils ; historiques conservés. CI push #43328655140 + PR #43328730991 **SUCCESS 160/160 étapes chacune**, aucun symbole SDL lié ; flash/RAM statique inchangés vs F24 : **859693/80736 B**, **882477/80880 B**, **877845/80776 B** (normal/bringup/trace).

**Test matériel :** `platformio-device-monitor-261113-003300.log`, 1926 lignes / 238904 octets, SHA256 `d9f90bedf23ccac981753a84a123476e77cb4af74a5ac9a90bad18709951fdee` ; vrai classic CYD 4 Mo sans PSRAM, SD+PAK 241, framebuffer 160×120 RGB565. Un seul boot POWERON_RESET, HELP/BACK, intro/Entrance, 6 dialogues ouverts et clos, 7 portes animées terminées, 12 mini-pickups complets, 2 sorties MAIN_MENU avec `RESIDENTRESET released=18008 empty=1`, LOAD V11 slot04 5604 octets entièrement restauré. Malwrath sprite322 HP11→8→5→0 (3 ripostes) plus combats avec sprites279/272 ; total 5 commits de riposte. 2× HEADROOM_OK marges heap8 28092/27280 B, largest8 61428 en gameplay ; shapeData/mediaTexels NULL, 26 ALIVE jusqu'à 136714ms, aucun panic/WDT/reboot parasite. Drop `def92` créé mais cullé sur case joueur, visibilité visuelle non démontrée ; rare `defTile100` absent. OPTIONS/NOTE/SAVE neuf/audio non testés. BOUNDARY-INLINE et coordonnées projectile inhabituelles antérieures. Pas de gain de RAM dynamique attribuable. Code firmware gelé après PASS ; documenter uniquement avant CI finale et fusion.

**Résiduel SDL :** le shim SDL et l'ancien BMP SDL sont hors compiledb/ELF (oracles hôtes seulement). Les autres includes directs et le header transitive `esp_native_rng_replay_guard.h` restent à traiter ; aucun label SDL-free global.

---

## SDL-F24 — 3 TUs C natives sans include SDL.h direct : PASS CYD (13 novembre 2026)

[PR #331](https://github.com/Kharn27/DoomRPG-RE/pull/331), [milestone détaillé](MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base `main=3637922e7ca83147642d2db7c1a0c375b88515ac`, firmware testé `bbe64b159b384722a503ac447dfc525391288130`. Guards `SDL.h` dans `esp_native_bsp_visibility.c`, `esp_native_first_frame.c` et `esp_native_gameplay_event_chain.c` : seul host/geometry-oracle conserve cet include, **corps C identiques** (3 blobs Git pré-F24 exacts) ; oracle F18 reconstruit historiquement ce préfixe après F24 (changement de test Python uniquement), nouvel oracle C11 natif DoomRPG/Render et compiledb 3 profils. CI candidat push #43298475911 + PR #43298489473 : **SUCCESS 159/159 chacune** ; 3 builds/ELF, 0 fonction SDL liée. Flash/RAM statique **identiques F23** : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776 ; **aucun gain heap8 attribué**.

**PASS Serial** `platformio-device-monitor-261113-000408.log` (1690 lignes, 195989 B, SHA256 `470b73fc89c38f34f8c3bfeaeda1e93f46923a933c040e107da723dfbc9488a7`). Un POWERON_RESET, PSRAM 0, PAK 241, HELP/BACK, START→intro complète→Entrance, dialogues/portes/ramassages/caisse, HUB→EXIT→MENU_MAIN **deux fois**, LOAD V11 slot04 5604 B avec world/monster/topology/drops, Malwrath hp11→0 et 2 ripostes, 1 drop def92 logiquement créé mais **RENDER-CULL sur case du joueur** ; 5 DIALOG OPEN/CLOSE (dont standalone), 5 portes COMPLETE, 16 PICKUPMINI START/END, 3 attaques COMMIT, 2 ripostes COMMIT. 2 HEADROOM_OK marges **28092/27280 B**, largest8 **61428 B**, 2 RESIDENTRESET `released=18008 empty=1`, 2 SYSEXIT MENU-READY, 2 ENGINESESSION READY `shapeData=mediaTexels=NULL`, stable jusqu'à uptime 89718 ms. Aucun panic/WDT/OOM réel. **OPTIONS, NOTE, SAVE neuf, drop rare defTile100 et audio non testés** ; BOUNDARY-INLINE 4× et très grandes coordonnées projectile Malwrath préexistants. Après PASS, docs-only, aucune modification au firmware. Les headers SDL restants doivent être ré-audités à partir du nouveau main.

---

## SDL-F23 — rupture de l'include audio SDL transitif, PASS CYD (12 novembre 2026)

[PR #330](https://github.com/Kharn27/DoomRPG-RE/pull/330), [milestone détaillé](MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base main `b0690500662e3ec05e65eb16617efb374029a818`, firmware testé `86f2f22ecf5ebe3f01cc054682b5a530951d5558`. `ESP32/include/SDL_mixer.h` conserve la déclaration opaque `Mix_Chunk`, mais n'inclut `SDL.h` que pour desktop et `DOOMRPG_ESP32_GEOMETRY_ORACLE` ; plus d'import transitive de `SDL.h` via `Sound.h` en natif. Code C/C++ gameplay/audio/rendu/RNG/PAK/V11 et layouts inchangés ; ancien blob exact, hôte C11 3 variantes, tailles et offsets `Sound_t` identiques. CI push #43293111129 et PR #43293193308 **SUCCESS 158/158 chacune**, 3 builds/compiledb/ELF, 0 fonction SDL liée ; normal 859693B flash / 80736B RAM statique, bringup 882477/80880, trace 877845/80776, identiques F22.

**PASS matériel** `platformio-device-monitor-261112-210204.log` (1674 lignes, 189168 B, SHA256 `e619fa7e12ca0acef4a8e2a597bac07906b91c75618d81139400c9e3f06abe3f`). POWERON_RESET unique, PSRAM 0, HELP scroll/BACK, START→intro→Entrance, dialogues/portes/11 pickups complets, HUB EXIT→MENU_MAIN, LOAD V11 slot04 5604 B et deuxième session dont Malwrath mort `hp=11->0`. **2 HEADROOM_OK** (28092/27280B), largest8 61428B, **1 RESIDENTRESET empty=1**, **1 SYSEXIT MENU-READY**, 2 ENGINESESSION READY avec `shapeData/mediaTexels=NULL`, stabilité ALIVE jusqu'à 154572 ms. 3 dialogues OPEN/CLOSE, 6 portes COMPLETE, 11 mini START/END, 1 combat COMMIT, aucun panic/WDT/OOM. **La capture s'arrête sur l'armement du deuxième EXIT, pas sa confirmation**, OPTIONS/NOTE/rare drop defTile100/SAVE neuf/audio non validés, BOUNDARY-INLINE préexistant. Après PASS : docs-only, code firmware du candidat inchangé.

---

## SDL-F22 — décodeur BMP SDL_RWops hors compilation, PASS CYD (12 novembre 2026)

[PR #329](https://github.com/Kharn27/DoomRPG-RE/pull/329), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone détaillé](MILESTONE_PR329_SDL_F22_BMP_TU_CYD_PASS.md). Depuis `main=c848bfcfe6d75c20342450f8103984d50933eb62`, firmware candidat `5f238ae15b43278e9b215e3347fd5e1192b3f0af` : exclusion de `esp32_bmp.cpp` du `build_src_filter` des trois profils ; le décodeur SDL_RWops précédemment compilé mais non lié reste physiquement en source/header comme oracle exact ; pipeline natif PAK `EspNativeIndexedBmp_open`/range inchangé. Deux CI finales du **firmware testé** push #43268208153 et PR #43268222532 **SUCCESS 157/157**, compiledb prouve aucun objet `esp32_bmp.cpp`/shim et ELF conserve parseur PAK natif, 0 fonction SDL liée. Flash CI −64 B par profil, RAM statique identique, aucun gain heap8 attribué.

**PASS matériel :** `platformio-device-monitor-261112-202701.log`, **1628 lignes / 191655 octets**, SHA256 `835bfb8292bf9231335b904e9f912fa3e2fbd979287311451186108ce9daa31e`. POWERON_RESET unique, PSRAM=0, PAK 241 ; HELP/BACK et LOAD selector/BACK, intro complète→Entrance, gameplay/portes/dialogues/caisse/12 pickups complets, combat Malwrath, HUB/EXIT→LOAD V11 slot04 5604 B→HUB/EXIT, menu `ALIVE` jusqu'à 329580 ms. **2 HEADROOM_OK** (marges heap8 28092 et 27280 B, largest8 61428 B en jeu), **2 RESIDENTRESET released=18008 empty=1**, **2 SYSEXIT MENU-READY**, **2 ENGINESESSION READY** avec shapeData/mediaTexels NULL. 4 dialogues OPEN/CLOSE, 4 doors COMPLETE, 3 combats et 2 ripostes ; 1 drop def92 validé logiquement, mais cullé sur case joueur (apparition graphique non prouvée). Aucun panic/WDT/OOM/fail=SPRITES/SETTLE-FAILED. **Pas de test OPTIONS, NOTE, rare drop defTile=100, SAVE neuf ni audio** ; BOUNDARY-INLINE et x projectile haut restent des diagnostics antérieurs hors F22. Après PASS, **docs-only** ; aucune modification du runtime. Reprendre depuis le SHA réel de main post-fusion pour auditer les dernières frontières SDL ; ne pas annoncer SDL-free sans contrôle headers/ELF.

---

## SDL-F21 — zone C native, PASS classic CYD (12 novembre 2026)

[PR #328](https://github.com/Kharn27/DoomRPG-RE/pull/328), [milestone détaillé](MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Firmware CYD validé `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee` depuis main `fcc79365fa278af013183031396181a46eede940`. `engine_stubs.c` détaché de SDL.h sur ESP32 pour les quatre signatures Z_* ; `DOOMRPG_ZONE_CALL` est vide sur ESP32 et demeure `SDLCALL` ailleurs, corps libc strictement identiques. Oracles F12/F16/F19 + nouveau test réel old/new, 2 blobs exacts. CI push #43251295021 et PR #43251308717 **SUCCESS 156/156 chacune**, trois profils PlatformIO / compiledb / ELF. Log `platformio-device-monitor-261112-180431.log` (1940 lignes, SHA256 `d9cbac1253a64f6e37f04f06020fe9dc53ec0855cc17db35d25879adf8e221a5`) : 1 POWERON_RESET / 0 PSRAM, HELP/OPTIONS/intro/Entrance/combat/Malwrath/HUB/EXIT/LOAD V11 slot04 ; 2 HEADROOM_OK (marges heap8 28092/27280 B), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, 2 ENGINESESSION READY (shapeData/mediaTexels=NULL), aucun fail=SPRITES/panic/WDT. NOTE, rare drop defTile=100, SAVE neuf et audio non évalués ; BOUNDARY-INLINE connu hors SDL-F21. Firmware figé après PASS : **docs-only**, pas de suppression globale SDL. Après fusion, repartir du vrai main et contrôler sources compilées/headers/ELF.

---

## PR #323 — MENU_MAIN épuré et LOAD GAME rééquilibré, PASS visuel CYD (12 novembre 2026)

[PR #323](https://github.com/Kharn27/DoomRPG-RE/pull/323), branche `agent/esp32-main-menu-unframe-button-rail`, base de départ `main=9bd225d5564085ac44730761e80fd838e561cb2c`, candidat firmware validé visuellement `280f6e477e44a85aa7eea6fe8543d616f07a2548`. **MENU_MAIN** : suppression du cadre gris entourant collectivement les quatre boutons et de sa rainure à gauche ; plaques individuelles 54×24, thème, logo et hitboxes inchangés, sous-menus Options non modifiés. **LOAD GAME depuis MENU_MAIN** : titre réduit (zone y2..18, accent y19), cinq sauvegardes remontées de 8 px (y24,38,52,66,80), flèches réalignées et BACK agrandi à x34..111 / y97..118 (78×22) avec hitbox identique. SAVE/LOAD du HUB, format V11, IO SD, rendering et PAK inchangés. Régression gardée par `main_menu_skin_integration_host.py`, compilation C++ réelle du dessin et du touch via `main_load_selector_layout_host.py`, et oracle `native_modal_theme_host.py`. **CI du firmware testé** : [PR #43126525497](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43126525497) et [push #43126516017](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43126516017) SUCCESS, trois profils construits. **PASS matériel visuel communiqué par l'utilisateur (« Impeccable tu peux fusionner :) »)** ; pas de nouveau log Serial joint, donc ni preuve chiffrée de heap ni test prolongé revendiqués. Le code UI testé est resté inchangé après ce PASS ; ajout de la documentation seulement, puis intégration de `main` SDL-F16 dans la branche pour satisfaire les contrôles GitHub. [Milestone détaillé](MILESTONE_PR323_MAIN_MENU_LOAD_VISUAL_CYD_PASS.md).

---

## SDL-F17 — menus/texte natifs : alias libc SDL retirés, PASS matériel classic CYD (12 novembre 2026)

[PR #324](https://github.com/Kharn27/DoomRPG-RE/pull/324), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base **vrai main** après #320 : `4e2853c859abade9b7f3b1dac4f43522676d685c`. Tête firmware+test **`9a1ab5ff6cb66bfb30ff7d58cf72bb0f2781672a`**. Dans quatre sources C (`esp_native_text_format.c`, `native_main_menu_model.c`, `native_main_menu_actions.c`, `native_main_menu_touch_layout.c`), **11** alias `SDL_strlen/SDL_memcpy/SDL_memset/SDL_snprintf` remplacés par leurs équivalents libc C définis tels quels dans `ESP32/include/SDL.h`; `SDL_Rect`/ABI rendu et les autres fichiers inchangés, `SDL.h` retiré du seul formateur texte où devenu inutile. Un `string.h` explicite ajouté au modèle. Aucun changement d'allocateur, buffers, PAK, jeu ou audio. Oracle `sdl_f17_native_ui_text_libc_host.py` : quatre blobs Git pré-F17 **SHA exacts** restaurés, vrais corps C old/new du divider et de deux builders menus compilés puis comparés. CI [push #43126627106](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43126627106) et [PR #43126634827](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43126634827) **SUCCESS, 151/151 chacun** ; trois profils PlatformIO et oracles historiques PASS.

**Vrai CYD normal `esp32-cyd` PASS**, capture Serial `platformio-device-monitor-261112-114500.log` (**2840 lignes, 355154B, SHA256 `ed8656c52b6399074dbcd7267a6bf3a1eb816e7bc56e44c76295d1b963626094`**), retour utilisateur « Oui ça marche ». Notre moniteur Python nouveau capte dès `ets Jul 29 2019...`, un `rst:0x1 (POWERON_RESET)`, ESP32-D0WD-V3 240MHz, flash 4MB, **PSRAM=0**, PAK=241, framebuffer 160×120 RGB565 38400B. Options→Video→Luminosité 100→75 sauvegardée en SD→Back→MAIN ; Help natif 112 lignes **5 PAGE-DOWN**→BACK exact `e687f0c7`; intro complète et `INTRODISP recovered=34080B` ; `/intro.bsp` Entrance CRC `623f34e4`, arena 14095B, `FRESH-VISIBLE`. Gameplay réel : **11 DIALOG OPEN et 11 CLOSE**, **12 DOORANIM COMPLETE**, **29 PICKUPMINI START/29 END**, **7 MONSTERRETAL COMMIT**, **8 MONSTERCOMBAT COMMIT**, loot/crates/secret et combats actifs. **EXIT→MENU→LOAD V11 slot04 5604B→RESUME-VISIBLE→EXIT→MENU** ; deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY frame=e687f0c7`. Deux `HEADROOM_OK` : **margin8=27892/27080B**, marginDMA=68852/68040B ; **13** invariants `shapeData=0x0 mediaTexels=0x0` ; aucun panic/Guru/WDT/ERROR/FAILED/abort. Notes : diagnostics préexistants `NATIVEFRAME BOUNDARY-INLINE` et coordonnées `MALWRATHPROJECTILE` présentant un bit haut `0x40000000`, sans crash ni dérive de parcours établie ; pas une preuve d'absence de tout défaut. SHA du firmware non imprimé en Serial, attribution fondée sur flash du candidat.

**Correction d'outillage post-PASS, sans C/CPP firmware :** `monitor_cyd.py` dépose à nouveau ses captures par défaut dans **`ESP32/logs/`** (dossier créé au besoin), quel que soit le CWD, tout en armant le log *avant* l'impulsion RTS ; option `--log-dir` conserve l'override. Test hôte du défaut et CLI, `.gitignore` pour `logs/`, README adaptés. Cette correction ne modifie ni les octets firmware F17 validés, ni la RAM. La CI finale post-outillage doit PASS avant merge. Suite : prochain jalon SDL sur nouvelle branche issue du SHA exact du `main` fusionné, jamais globalement “SDL-free” avant inventaire source/ELF.

**Après validation F17, fusion concurrente #323 :** la branche #324 incorpore le nouveau `main` `ec1f0c561728b607c24803b73396dbeb415e0492` et conserve le rendu menu et LOAD GAME de #323. Les deux remplacements SDL propres à `native_main_menu_touch_layout.c` ont été réappliqués à la version #323 ; l’oracle F17 restaure désormais le blob exact pré-F17 de cette version (`e63ac60d024148dfbbdb758773e96a7976707afc`). Les deux fonctionnalités ont chacune leur PASS utilisateur, mais leur intégration dans une même image est validée en CI, pas par un nouveau log hardware. Aucun autre changement de comportement intentionnel.

---

## PR #322 — prologue Mars : fond vers la droite et grille immobile, PASS visuel CYD (12 novembre 2026)

[PR #322](https://github.com/Kharn27/DoomRPG-RE/pull/322), base exacte `main=e432ffa7ff09d8332a286896dcb4a138a62aa024`, code CYD soumis au PASS visuel **`c6a099d1ec51f6962be26a334b2a2b88b05f05ad`**. Dans `ESP32/src/native_story_fit.c`, scène animée Mars `storyPage=1` : fond étoilé `c.bmp` maintenant vers la **droite** avec mosaïque sans bord découvert (`elapsedAnim/457`), tandis que la grille transparente `d.bmp` reste **fixe**, planète `e.bmp`, vaisseau `f.bmp` et visée inchangés. Les écrans de texte gardent leur cadence plus rapide (`/157`) ; différence de vitesse remarquée et **acceptée par l'utilisateur**. Aucun nouvel asset, framebuffer, chemin PAK ni allocation. Test hôte C réel `native_intro_scroll_direction_host.py` dans la CI et réversibilité strictement contrôlée de l'oracle SDL-F7. Le retour sur le vrai classic CYD après correctif final : **« C'est good pour moi »** = **PASS visuel ciblé** (pas une mesure de vitesse instrumentée). Le Serial transmis à l'itération précédente montrait une intro stable `heap8=100040`, `largest8=63476`, `INTRODISP recovered=34116`, `HEADROOM_OK margin8=28092` après chargement ; **pas de nouveau log Serial final**, donc aucune assertion de PASS série post-dernier commit. Code figé après retour ; seuls changements documentaires autorisés. [Milestone détaillé](MILESTONE_PR322_INTRO_MARS_GRID_SCROLL_CYD_PASS.md).

---

## SDL-F16 — dernières fermetures SDL factices retirées, PASS classic CYD (11 novembre 2026)

[PR #320](https://github.com/Kharn27/DoomRPG-RE/pull/320), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base exacte `main` **`e432ffa7ff09d8332a286896dcb4a138a62aa024`**, tête firmware+tests validée **`0a19c57bb824aff644bd6c3c024d2d9662ae40d9`**. Production **un seul fichier** `ESP32/src/engine_stubs.c` : suppression du dernier `#include "SDL_Video.h"` desktop de cette TU, des deux appels no-op `SDL_CloseAudio(); SDL_Close();` après `DoomRPG_FreeAppData(doomRpg)` dans `DoomRPG_Error`, et de leurs deux fonctions vides. Log/formatage fatal, `DoomRPG_FreeAppData` (Root-J6 owner/menu→render→canvas), `exit(0)`, `SDL_Rect`/types réellement consommés, SD/PAK, renderer, GPIO/touch, game, audio intent silencieux et desktop `src/SDL_Video.h` **inchangés**. Aucune fermeture audio réelle supprimée (corps vides). Tests hôte : inverse **whole-file Git blob pré-F16 `d20b081200a75226d88a7b5279142eab178fd508`** indépendamment confirmé, **5 vrais corps C fatals old/new compilés `-Werror` : sortie strictement identique, teardown once-only avant `exit(0)`**, **4096 cas Root-J6**, oracles historiques F12–F15 chaînés, **359 sources natives** et les **3 ELF** sans fermetures no-op. CI de tête [push #43092970321](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092970321) et [PR #43092980150](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43092980150) : **SUCCESS, 150 étapes chacun** ; builds normal **859317B flash / 80736B RAM statique**, bringup **882049/80880**, trace **877441/80776** ; flash **−4B** vs F15, RAM statique identique, aucun gain heap/performance runtime prétendu. Le premier run CI a révélé une assertion ancienne F12 sur l'include ; elle vérifie maintenant le passé via l'inverse F16, sans modifier de nouveau le firmware.

**Matériel CYD normal `esp32-cyd` PASS**, source Serial **`device-monitor-261111-211704.log` (1471 lignes, 167370B)** : trois `ALIVE` d'une séquence précédente puis **un POWERON_RESET** et un seul démarrage ; ESP32-D0WD-V3 240MHz dual-core, flash 4MB, **0 PSRAM**, SD 240MiB, PAK 241 entrées, framebuffer 160×120×2 **38400B** (présentation 320×240). Options→Video→Back→Options→menu, Help natif 112 lignes **six PAGE-DOWN**→menu exact **FNV 1945fafa**. Intro complète, `INTRODISP READY recovered=34116B`, `/intro.bsp` Entrance CRC `623f34e4`, arena compact **14095B**, `FRESH-VISIBLE` ; quatre dialogues scripts (`opcode=8/26`) + un dialogue standalone d'arme (**5 OPEN / 5 CLOSE**), notes non testées, **4 `DOORANIM COMPLETE`**, **12 `PICKUPMINI START` et 11 END**, dernière miniature démarrée juste avant HUB→EXIT, non terminée car sortie volontaire ; caisse transformée/loot, arsenal et axe, combat Malwrath **1 `MALWRATHPROJECTILE CLEAR`, 1 `MONSTERRETAL COMMIT`, puis 1 `MONSTERCOMBAT COMMIT` et drop loot**. **EXIT→MENU→LOAD V11 slot04 (5604B, tous états et coordonnées restaurés)→`RESUME-VISIBLE`→EXIT→MENU**. **2 `HEADROOM_OK`** : heap8 margins **28468 / 27656B** ; DMA **69428 / 68616B**. **2 `RESIDENTRESET released=18008 empty=1`**, **2 `SYSEXIT MENU-READY frame=1945fafa`** ; **13** mentions `shapeData=0x0 mediaTexels=0x0`, aucun panic/Guru/WDT/abort/ERROR/FAILED. Quatre messages `NATIVEFRAME BOUNDARY-INLINE` préexistants non fatals. Le test physique n'a **pas** forcé le chemin `DoomRPG_Error`, OOM ou toutes les cartes ; les 5 cas C donnent la preuve directe du chemin fatal, Serial ne contient pas de SHA de l'image (attribution par contexte flash).

**Statut : matériel PASS, firmware figé**, documents seulement post-test. Rapport : [`MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md`](MILESTONE_PR320_SDL_F16_FATAL_CLOSE_FACADE_CYD_PASS.md). Après CI finale et fusion explicite, repartir du vrai SHA de main, auditer `ESP32/include/SDL.h` et ses typedefs actifs/consommateurs sur les trois profils ; **ne pas annoncer “SDL-free” sans inventaire compilé complet**. ZIP runtime interdit, `shapeData/mediaTexels` NULL maintenus.

---

## SDL-F15 — bootstrap audio/FluidSynth factice retiré, PASS CYD (11 novembre 2026)

[PR #319](https://github.com/Kharn27/DoomRPG-RE/pull/319), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base réelle après fusion F14 **`d7d62425a8c8bc91361d18e5519b303370187bc8`**, firmware candidat matériel **`ae2c0fd81516284045e77ebf0a9ee518ec1b77eb`**. Un seul TU de production `ESP32/src/engine_stubs.c` : retrait du global **`FluidSynth_t fluidSynth = {NULL, NULL, NULL}`** factice et de l'initialisation **`SDL_InitAudio(void) {}`** no-op. Le moteur `native audio intent` demeure silencieux/différé ; **`SDL_CloseAudio()`**, son appel depuis `DoomRPG_Error`, **`SDL_Close()`**, Root-J6/ordre de destruction, `src/SDL_Video.h` desktop/oracle, `PlatformVideo`, framebuffer, PAK, jeu et audio expérimental #261/#301 inchangés. Oracle hôte F15 reconstruit le **Git blob C intégral pré-F15 `8cf67bc7c31c5982e1f343b30663df9dba1dd594`** indépendamment vérifié via GitHub ; **359 sources/headers** inventoriés et **3 ELF** sans les deux symboles ; inverse F14 appliqué avant ses propres oracles historiques F13/F12, et 4096 cycles Root-J6 réels conservés. CI initiales [push #43088387854](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088387854) et [PR #43088464166](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43088464166) **SUCCESS / 148 étapes**, trois builds PlatformIO : normal **859321B flash / 80736B RAM statique**, bringup **882053/80880**, trace **877445/80776** ; **strictement identiques à F14**, aucun gain heap/performance prétendu.

**PASS matériel `esp32-cyd`**, Serial **`device-monitor-261111-204308.log` (1816 lignes / 208236B)**. Trois ALIVE du lancement antérieur précèdent une **unique séquence POWERON_RESET complète**, pas de reboot inattendu ; classic CYD ESP32-D0WD-V3 240MHz dual-core / 4MB flash / **0 PSRAM** ; SD **240MiB**, PAK **241** entrées, framebuffer **160×120×2=38400B**, `Render=108 Game=0 Canvas=36`. Options→VIDEO→BACK→Options→BACK puis HELP **112 lignes** avec **six PAGE-DOWN** et retour, MENU_MAIN FNV `1945fafa`. START→introduction complète→`INTRODISP READY recovered=34116B`→Entrance `/intro.bsp` CRC `623f34e4`, arena compacte **14095B**. **9 DIALOG OPEN (dont 1 OPEN-STANDALONE) / 9 CLOSE**, dont dialogue forcé opcode26 ; **2 NOTE APPEND**, **4 DOORANIM COMPLETE**, **12 PICKUPMINI START / 11 END** : 12e miniature (logique 96) débute juste avant sortie volontaire via HUB, pas de END à attendre après teardown ; combat Malwrath **3 MONSTERRETAL COMMIT et 3 MALWRATHPROJECTILE CLEAR**. HUB EXIT confirmé→`RESIDENTRESET empty=1`→menu→**LOAD V11 slot04 5604B** ressources/script/lignes/automap/monstres/topologie/positions/activation/drops restaurés→RESUME-VISIBLE→HUB EXIT confirmé→menu. **2 `HEADROOM_OK`**, marges heap8 **28468/27656B**, DMA **69428/68616B** ; **2 `RESIDENTRESET released=18008 empty=1`** ; **2 `SYSEXIT MENU-READY frame=1945fafa`** ; **13 observations** `shapeData=0x0 mediaTexels=0x0`, **0 panic/Guru/WDT/abort/ERROR/FAILED**. Les quelques `NATIVEFRAME BOUNDARY-INLINE` préexistants restent non fatals. Chemin fatal/OOM non forcé, pas de preuve de jeu sur toutes les cartes ni d'A/B temporel ; Serial ne présente pas SHA firmware, attribution par contexte du flash utilisateur. **Après PASS : documentation uniquement**, rapport [ici](MILESTONE_PR319_SDL_F15_INERT_AUDIO_BOOT_CYD_PASS.md).

---

## SDL-F14 — miroir vidéo SDL inerte retiré, PASS CYD (11 novembre 2026)

[PR #318](https://github.com/Kharn27/DoomRPG-RE/pull/318), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base main exacte **`7cd69d5ab4b14e955ed3748a1f93115f8c217c38`** après F13 #317, firmware candidat testé **`03e184c7aca5e9b37bc1fd79f346ef4289378513`**. Un seul fichier C de production `ESP32/src/engine_stubs.c` : retrait de **`SDLVideo_t sdlVideo`**, getter **`SDL_GetVideo`** et init vidéo vide **`SDL_InitVideo`**. Propriétaire natif `PlatformVideo` et framebuffer unique intacts ; **`SDL_Close`** du fatal, `SDL_InitAudio/CloseAudio`, `fluidSynth`, `SDL_Rect`, types/prototypes `src/SDL_Video.h`, `SDL.h`, PAK, gameplay et root inchangés. Oracle hôte exact `sdl_f14_video_mirror_host.py` restitue le **blob Git intégral pré-F14 `de49f01a5883b6c3d8cc2616e0902fe28716b161`**, indépendamment confirmé via GitHub ; **359 sources/headers** scannés et **3 ELF** sans les 3 symboles ; oracles F13/F12 inversent F14 avant l'historique. CI candidat [push #43082985063](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43082985063) et [PR #43083061290](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43083061290) **SUCCESS**, trois builds et compiledb/ELF : normal **859321B flash / 80736B RAM statique**, bringup **882053B / 80880B**, trace **877445B / 80776B**. Retrait -8B flash normal/trace vs F13, aucun gain RAM dynamique prétendu.

**PASS matériel normal `esp32-cyd`, log `device-monitor-261111-202334.log` (1528 lignes, 180854B)** : log commence par une ligne ALIVE précédant reset, puis **une séquence POWERON_RESET** complète sans autre reboot ; ESP32-D0WD-V3 240MHz dual-core / 4MB flash / **0 PSRAM**, SD **240MiB**, PAK **241** ; framebuffer **160×120×2 RGB565 / 38400B**, `Render=108 Game=0 Canvas=36`. Options→VIDEO→THEME **1→0**, luminosité **50→100%**, deux persistences SD-v3 et BACK ; START→INTRO→`INTRODISP READY` récupération **34080B**→Entrance `/intro.bsp` CRC32 **623f34e4**, arena **14095B** et session native ; **2 DIALOG OPEN / 2 CLOSE**, **4 DOORANIM COMPLETE**, **12 PICKUPMINI START / 12 END** ; MENU/EXIT→LOAD V11 **slot04 5604B**→RESUME-VISIBLE, **3 MONSTERRETAL COMMIT** + **3 MALWRATHPROJECTILE CLEAR** et MONSTERCOMBAT non-létal puis létal→MENU/EXIT. **2× HEADROOM_OK**, marges heap8 **28268/27456B**, DMA **69228/68416B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, **13× shapeData/mediaTexels NULL** ; **aucun panic, Guru, WDT, abort, [ERROR], [FAILED]**. Un `[NATIVEFRAME] BOUNDARY-INLINE` diagnostique préexistant, non fatal. **HELP non exercé dans ce log** ; le chemin fatal/OOM, d'autres maps et un benchmark A/B ne sont pas prouvés matériellement ; Serial ne contient pas d'empreinte SHA firmware, attribution du candidat par contexte de flash. **Après ce test, uniquement documentation**. [Rapport complet](MILESTONE_PR318_SDL_F14_VIDEO_MIRROR_CYD_PASS.md).

---

## SDL-F13 — retrait des façades SDL input/modes vidéo inertes, PASS CYD (11 novembre 2026)

[PR #317](https://github.com/Kharn27/DoomRPG-RE/pull/317), [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat firmware `859544efb53b9b8380b43fee85ac2ccdb3182d99` sur **main exact `fdfad091cc0067f19bde64e2adcb4a67cff7bc77`** après fusion F12 #315. `ESP32/src/engine_stubs.c` retire **4 fonctions factices** (`SDL_GameControllerGetButtonID`, `SDL_GameControllerGetNameButton`, `SDL_MouseGetNameButton`, `SDL_JoystickGetButtonID`) et **2 globaux inertes** (`sdlController`, `sdlVideoModes[14]`), sans toucher au tactile natif, `SDLVideo_t sdlVideo`, `SDL_GetVideo`, `SDL_CloseAudio`, `SDL_Close`, aux headers desktop, framebuffer, SD/PAK, racine Root-J6 ou gameplay. Source C complète restaurée au blob Git pré-F13 **`13b622cff53cfe20d4368d0739b1e492ae88ebc4`**, 359 sources natives inventoriées, 6 symboles absents des 3 ELF, tests Root-J2..J6 + SDL-F10..F12 préservés. **CI candidat : push [#43079848048](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43079848048) + PR [#43079925612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43079925612), SUCCESS**, tous les tests, 3 builds et compiledb/ELF. Normal **859329 B flash / 80736 B RAM statique** ; bringup **882053/80880**, trace **877453/80776**. Aucun gain RAM dynamique revendiqué.

**PASS matériel normal `esp32-cyd` : `device-monitor-261111-194711.log` (1759 lignes / 203873 octets)**, un seul POWERON_RESET. ESP32-D0WD-V3 dual core 240MHz, flash 4MB, **PSRAM=0**, SD 240 MiB, PAK 241 entrées, Canvas=36 B/Render=108 B, framebuffer unique 160×120 RGB565 38400 B ; CORE/LAYOUT/PRERENDER/RENDERSTART/CONFIGMAP/MENU READY, mappings.bin 8392 B/payload 8376 B. Options→VIDEO→LUMINOSITÉ **100→50 %** persistée, HELP 112 lignes jusqu'à scroll49 puis BACK, START→INTRO puis `INTRODISP READY` +34080 B→Entrance `/intro.bsp` CRC **623f34e4** arena **14095 B**. Gameplay : **8 DIALOG OPEN (dont 1 standalone) / 8 CLOSE**, **4 DOORANIM COMPLETE**, **13 PICKUPMINI START / 12 END** (dernière miniature démarrée avant second EXIT ; cleanup sans incident), un gameplay session neuf puis EXIT→LOAD V11 slot04 **5604 B**→reprise (3 MONSTERRETAL COMMIT et 3 MALWRATHPROJECTILE CLEAR)→EXIT. **2× HEADROOM_OK** heap8 margins **28268/27456 B**, DMA margins **69228/68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, **13× shapeData=mediaTexels=NULL**, 0 panic/Guru/WDT/abort. **10× NATIVEFRAME BOUNDARY-INLINE** diagnostics préexistants non fatals. Le SHA n'est pas écrit dans le Serial : attribution à la branche flashée par l'utilisateur, non authentification binaire indépendante. Ni chemin fatal/OOM ni tous les niveaux ni benchmark A/B ne sont physiquement prouvés. **Après ce test, uniquement docs**. [Milestone complet](MILESTONE_PR317_SDL_F13_DEAD_INPUT_MODE_CYD_PASS.md).

---

## SDL-F12 — libc des propriétaires root/layout, PASS sur vrai classic CYD (11 novembre 2026)

[PR #315](https://github.com/Kharn27/DoomRPG-RE/pull/315), audit [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Candidat F12 hardware** `8228cd503b693e01813c89d2fc408966e46ac574` basé sur le vrai `main=b46049fc15ccafd817abc5235e745dd07920acf0` après Root-J6 #314. Un seul TU firmware modifié : `ESP32/src/engine_stubs.c`, 3 `SDL_malloc` → `malloc`, 6 `SDL_free` → `free`, 7 `SDL_memset` → `memset` et import `<string.h>`. La garde Root-J6 `doomrpg==NULL || doomrpg!=doomRpg` et l'ordre de libération Menu→Render→Canvas restent inchangés ; `SDL.h`, `SDL_Video.h`, `SDL_Rect`, `SDLVideo_t`, `sdlVideo` et ABI vidéo conservés. Même taille, heap, ressources PAK, rollback, framebuffer et gameplay. Oracle `sdl_f12_engine_stubs_libc_host.py` : **Git blob pré-F12 intégral** restauré `47783298dfcc4824585ef6fbd733ade6a1d5402b`, vérifié indépendamment ; empreintes historiques Root-J5/J6/Render/Canvas préservées, harnais C **4096 essais**. CI **push #43076366303 et PR #43076378039 SUCCESS** : host, normal/bringup/trace et ELF ; normal **859321 B flash / 80736 B RAM statique**, bringup **882053/80880**, trace **877445/80776**.

**PASS matériel** `device-monitor-261111-192453.log` (**1783 lignes / 205807 octets**, un `POWERON_RESET` avec une ligne ALIVE héritée au début) : ESP32-D0WD-V3 240 MHz 4 MB sans PSRAM, SD 240 MiB / PAK 241 entrées, `mappings.bin` 8392 B / payload 8376 B, framebuffer partagé 160×120 RGB565 38400 B. Options→VIDEO→THEME 0→1 persisté, Help 112 lignes avec pagination aller/retour puis BACK ; START→INTRO/INTRODISP libérant **34080 B**→/intro.bsp Entrance (CRC32 **623f34e4**, arena **14095 B**), gameplay avec **5 DIALOG OPEN/CLOSE** (une standalone), **4 DOORANIM COMPLETE**, **14 PICKUPMINI START/END** ; EXIT→LOAD **V11 slot04 5604 B**→reprise avec **3 MONSTERRETAL COMMIT et 3 MALWRATHPROJECTILE CLEAR**→EXIT. **2 HEADROOM_OK**, marges heap8 **28268/27456 B**, DMA **69228/68416 B** ; **2 RESIDENTRESET released=18008 empty=1** ; **2 SYSEXIT MENU-READY** frame `e687f0c7`; **13 observations `shapeData=0x0 mediaTexels=0x0`** ; zéro panic/Guru/WDT/abort. **11 `NATIVEFRAME BOUNDARY-INLINE` non fatals**, diagnostics anciens. SHA du binaire non imprimé ; attribution du PASS au commit flashé selon utilisateur, pas authentification cryptographique. Le scénario fatal/OOM et des cartes non parcourues restent hors champ, pas de mesure comparative runtime. **F12 + Root-J6 conjointement validés physiquement** pour ce parcours ; après le log, **documentation seulement**. [Milestone complet](MILESTONE_PR315_SDL_F12_ENGINE_STUBS_LIBC_CYD_PASS.md).

---

## Root-J6 — teardown fatal à owner explicite, PASS CYD (11 novembre 2026)

[PR #314](https://github.com/Kharn27/DoomRPG-RE/pull/314), audit [Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302), candidat `0d14cb81d502d7d659e31cc1a0327169716ab3e3` sur `main=d819cf41884a8635253c24aa817ae2cf53b5854b`. `DoomRPG_FreeAppData(doomrpg)` vérifie maintenant l'identité `doomrpg != NULL && doomrpg == doomRpg` avant libération, puis passe ce root au teardown du Canvas ; les autres owners, l'ordre Menu→Render→Canvas, la durée de vie du singleton 1 octet, les chemins SDL/audio et le gameplay sont inchangés. Test hôte : **4096 cas du vrai corps C**, deux identités et masques de propriétaires ; restitution exacte du Git blob source `cb5105f498161d2ce4f4679f4edb84435e7cb68a`, anciens gardes renforcés, 3 builds CI et audits ELF. Candidat CI [PR #43071720850](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071720850) / [push #43071710278](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071710278) SUCCESS.

**Serial réel** `device-monitor-261111-190156.log` (1666 lignes/194236 octets) : ESP32 sans PSRAM, SD 240MiB / PAK 241, framebuffer 160×120 RGB565 38400B, CORE/LAYOUT/PRERENDER/RENDERSTART/CONFIGMAP/MENU, Options luminosité 75→100 persistée et Help/BACK, INTRO→`INTRODISP READY` +34080B→Entrance, gameplay, HUB EXIT→LOAD V11 slot04 5604B→gameplay et quatre ripostes Malwrath→second EXIT→HELP/BACK. **3 dialogues OPEN/CLOSE** (1 standalone), **4 portes COMPLETE**, **11 miniatures START/END**, **4 MONSTERRETAL COMMIT + 4 MALWRATHPROJECTILE CLEAR** ; 2 HEADROOM_OK (heap8 margin 28268/27456 B, DMA 69228/68416 B), 2 RESIDENTRESET 18008 B empty=1, 2 SYSEXIT MENU-READY frame=1945fafa, 13 frontières shapeData/mediaTexels NULL ; 0 panic/WDT/abort, 5 BOUNDARY-INLINE non fatals préexistants. SHA firmware non affiché. **Le chemin fatal lui-même n'est pas déclenché physiquement** : validé seulement par harnais hôte.

Après fusion concurrente SDL-F11 #313, intégration sur vrai `main=077e1890e1b567ce8abd7ebbe48e3ca517fae1a2` par `9ec7a5470216fc198d09ef87d78b60536f8136e3`, **5 fichiers J6 byte-identiques** au candidat et workflow conjoint SDL-F11/J6. Aucun second PASS matériel de la combinaison : CI combinée finale à contrôler. Après hardware, **docs-only**. [Rapport complet](MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md).

---

## SDL-F11 — mémoire menu/mappings native sans alias SDL : PASS CYD (11 novembre 2026)

[PR #313](https://github.com/Kharn27/DoomRPG-RE/pull/313), [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `2ee383d106e28f454934457a275d82e598d3d404` basé sur `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après F10. Les trois appels SDL mémoire du `esp_native_menu_storage.c` deviennent `calloc/memset/free`, les huit `SDL_malloc/free` de `esp_legacy_config_mappings_startup.c` deviennent `malloc/free` ; deux imports SDL retirés de mappings. Les macros SDL.h avaient exactement la même implémentation libc. **Aucune modification d'ordre/taille des allocations, initialisation logo, logique PAK, scratch framebuffer, parsing, libération, rollback ni token root Root-J4**. Oracle F11 source intégrale inverse **6c8e1881 / 4c38ad34**, FNV historique parseur 4ab5b50f et hash Git Root-J4 (4096 cycles C) conservés. CI originale push #43069096976 et PR #43069193193 **SUCCESS**, normal **859313B flash/80736B statique** et profils bringup/trace OK.

**Test CYD** `device-monitor-261111-184458.log` (**1586 lignes / 181207 octets**) : SD 240MiB/PAK 241, classic ESP32-D0WD-V3 **PSRAM=0**, `MENUSTORAGE INIT/STARTUP READY`, `CONFIGMAP READY` PAK mappings.bin **8392B / 8376B payload**, texelOffsets 592, bitShapeOffsets 1300, textures 152, sprites 252 ; `RENDERSTART READY`, framebuffer 160×120 RGB565 38400B pitch 320. Options brightness **100→75** persistée, HELP 112 lignes scroll 0→105 puis BACK ; intro 50ms et +34080B à dispose, Entrance gameplay, dialogues/portes/loot, EXIT→LOAD **V11 slot04 5604B**→combat Malwrath et projectile→EXIT. **5 DIALOG OPEN/CLOSE (un standalone)**, **4 DOORANIM COMPLETE**, **16 PICKUPMINI START / 15 END** (le dernier START suivi du HUB/EXIT avant expiry), **1 MONSTERRETAL COMMIT et 1 MALWRATHPROJECTILE CLEAR**. **2 HEADROOM_OK** heap8 margins **28268/27456B**, DMA **69228/68416B**, **2 RESIDENTRESET 18008B empty=1**, **2 SYSEXIT MENU-READY frame=1945fafa**, 13 frontières shapeData/mediaTexels NULL, 0 panic/Guru/WDT/abort/ERROR ; 8 `BOUNDARY-INLINE` non fatals. **PASS ciblé ; SHA firmware non affiché dans le Serial, aucune perf A/B annoncée.** [Milestone détaillé](MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md).

Après le test, Root-J5 [#312](https://github.com/Kharn27/DoomRPG-RE/pull/312) était fusionné sur vrai `main=d819cf41884a8635253c24aa817ae2cf53b5854b`. F11 réintégré au code commit `1ececac966314c8185ac66b17faf76847bb2f373` avec blobs de production F11 identiques et adaptations **uniquement des tests Root-J4/F11 et workflow** pour préserver Root-J5. Le log ne teste pas physiquement cette combinaison ; CI intégration requise. Aucune modification de code post-PASS du candidat. La suite SDL doit auditer les derniers propriétaires et interfaces réellement linkés avant sélection d'un jalon.

---

## Root-J5 — layout sans lecture singleton : PASS hardware (11 novembre 2026)

[PR #312](https://github.com/Kharn27/DoomRPG-RE/pull/312), audit [#302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat `792c56f0d376010423aab1e3767efa7778926cc9` (code Root-J5 gelé) : `DoomRPG_startEngineLayout(root, report)` reçoit le root explicitement depuis le bootstrap et le propage au Canvas ; deux lectures du global `doomRpg` supprimées du chemin layout, sans supprimer le token identitaire encore requis ailleurs. Garde hôte C réel : 4096 cycles, deux roots, refus fail-closed et parité stricte des trois blobs de production avant/après adaptation. CI candidat #43066936982 SUCCESS ; normal 859321 B flash / 80736 B RAM statique, pas de gain de heap mesuré.

**Log matériel** `device-monitor-261111-183021.log` (1659 lignes / 192706 octets) : SD 240 MiB / PAK 241, CORE/LAYOUT/PRERENDER/RENDERSTART/CONFIGMAP READY, OPTIONS et HELP/BACK, intro puis Entrance, dialogues/portes/pickups, HUB→EXIT→LOAD V11 slot04 5604 B→jeu/ripostes Malwrath→EXIT. **5 dialogues OPEN/CLOSE, 4 portes COMPLETE, 13 miniatures START/END, 3 attaques Malwrath COMMIT + 3 projectiles CLEAR** ; **2× HEADROOM_OK** heap8 margins 28268/27456 B et DMA 69228/68416 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY 3721ecf7**, 13 vérifications shapeData/mediaTexels=NULL, 0 panic/Guru/WDT. 8 BOUNDARY-INLINE connus non fatals. SHA firmware non affiché ; le PASS est attribué au candidat flashé selon l'utilisateur, sans preuve binaire indépendante.

Après fusion concurrente SDL-F10 #311, intégration Root-J5 sur vrai `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` au commit `03c348af903d0f26c750eb632b67813cbf1276b6` : 9 blobs production/tests J5 identiques ; workflow contient SDL-F10 et J5. **Pas de PASS matériel combiné revendiqué** ; CI finale du commit documentation indispensable. Aucun changement de code Root-J5 après le test. [Milestone détaillé](MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md).

---

## SDL-F10 — sources natives sans includes SDL : PASS CYD (11 novembre 2026)

[PR #311](https://github.com/Kharn27/DoomRPG-RE/pull/311), candidat **`6289dc9b7862f475ed635009820026a661f8bfc1`** sur `main=1bae29431a1b88afbb21ef4d961e852fc9199dbb` avant Root-J4. Seuls les `#include <SDL.h>` de `esp_doomrpg_image_resources.c`, `esp_native_startup.c` et `native_first_frame_render_wrappers.c` ont été retirés. Leurs corps C, types natifs et chemins PAK sont inchangés, prouvés par reconstruction source intégrale avec FNV **2ec88848, f7991d5e, 303ff885**. Le harnais C1 image compile désormais réellement le mode `DOOMRPG_ESP32=1`, tandis que desktop/oracle restent contrôlés par F5/F6. CI originale [push #43063752695](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063752695) et [PR #43063761798](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063761798) **SUCCESS**, trois profils et ELF ; normal **859313 B flash / 80736 B RAM statique**, inchangés F9, aucun gain heap/CPU attribué.

**Log matériel** `device-monitor-261111-181543.log` (1770 lignes / 206899 octets, deux premières lignes ALIVE pré-reset, SHA binaire non imprimé) : ESP32-D0WD-V3 sans PSRAM, PAK 241, `RENDERSTART READY` FB partagé 160×120/38400 B/pitch 320, config thème 0→2 persistée, OPTIONS/HELP puis INTRO→`INTRODISP READY` (+34080 B)→Entrance. Premier cycle gameplay/portes/dialogues/pickups, sortie HUB, LOAD **V11 slot04 5604B**, second cycle avec riposte Malwrath complète et EXIT. **5 dialogues ouverts/fermés**, **5 portes COMPLETE**, **17 miniatures START/END**, **1 riposte Malwrath COMMIT/1 projectile CLEAR** ; **2× HEADROOM_OK** marges heap8 **28268/27456 B** (DMA 69228/68416), **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY `3721ecf7`**, 13 frontières `shapeData/mediaTexels=NULL`, 0 panic/Guru/WDT/abort, 12 BOUNDARY-INLINE non fatals. PASS ciblé et code gelé : modifications documentaires seulement. [Rapport détaillé](MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md).

Après test, `main` a intégré **Root-J4 #310** SHA `d41194ff2f3768d06269971dc5debeab512fd98f` : F10 a été réintégré au commit `6678913b735f85db614cc9b1338dacfb770f34d2` via les mêmes 7 blobs source/test et workflow CI combiné. **La preuve matérielle F10 ne vaut pas PASS matériel F10+Root-J4 combiné** ; vérifier les CI après réintégration, sans modifier le code. Les includes transitoires restants, l'ABI desktop et l'audio doivent rester des jalons distincts.

---

## Root-J4 — startup mappings.bin avec root explicite : PASS CYD (11 novembre 2026)

[PR #310](https://github.com/Kharn27/DoomRPG-RE/pull/310) et [issue #302](https://github.com/Kharn27/DoomRPG-RE/issues/302), candidat `3b7f209a341d5d70a145e617d78a561cd0377ade` fondé sur `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb`. `EspLegacyConfigMappingsStartup_start(root,renderStartupReady)` ne lit plus le singleton global `doomRpg` ; `main.cpp` transmet son token au préflight Render/PAK et au chargement natif des mappings. Le blob de `EspLegacyMappings_load()` est inchangé : `mappings.bin` dans le PAK, framebuffer partagé comme scratch, quatre tableaux persistants bornés, idempotence `configMappingsAttempted/configMappingsReady`, fail-closed. Tests hôtes C de production **4096 cycles / deux owners**, plus ancien test mappings et les gardes Root-J2/J3 en parité octet exacte ; CI PR #43058391427 et push #43058381041 **SUCCESS**, normal statique 80768 B RAM / 859477 B flash.

**CYD réel** `device-monitor-261111-175021.log` (1626 lignes) : SD 240MiB, PAK 241, LAYOUT/PRERENDER/RENDERSTART READY, `CONFIGMAP READY`, mappings source 8392 B / payload 8376 B (592/1300 offsets, 152/252 IDs), UI HELP/OPTIONS, intro→Entrance, jeu avec dialogue/portes/loot, HUB→EXIT, LOAD V11 slot04 5604 B et combat Malwrath, seconde EXIT. **2× HEADROOM_OK** margin8=28436/27624 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, 13 frontières NULL, 0 panic/Guru/WDT/abort ; six BOUNDARY-INLINE connus et non fatals. **PASS ciblé, post-test docs-only**, SHA firmware non imprimé dans le Serial. [Milestone complet](MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md).

---

## SDL-F9 — démarrage Render sans SDLVideo : PASS hardware (11 novembre 2026)

[PR #309](https://github.com/Kharn27/DoomRPG-RE/pull/309), candidat code `761b52aa24483bdc137d3cf0ca34f80bb782ecdd` sur vrai `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` (Root-J3 inclus). L'unité `render_startup_bridge.c` n'inclut plus `SDL.h` ni `SDL_Video.h`, et n'utilise plus le miroir mutable `sdlVideo` : `platform_video_config.h` impose 160×120, framebuffer 38400 B/pitch 320 avec vérification capacité et cohérence native. Les alias `SDL_malloc/SDL_free` deviennent `malloc/free` identiques ; PAK/trigo/palettes, root explicit et owners inchangés. Oracle inverse FNV `bd5d5bed`, oracles historiques stricts conservés. CI intégrée push/PR **SUCCESS** [#43058624052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058624052) / [#43058636937](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058636937), 3 profils et ELF. Normal **859313 B flash / 80736 B RAM statique**, gain CI F8 −168/−32 B, aucune preuve de gain runtime.

Log réel normal `device-monitor-261111-174631.log` (**1684 lignes**, firmware SHA absent) : boot sans PSRAM, PAK 241, `PRERENDER READY` et `RENDERSTART READY` (320 pitch/3280 palettes), OPTIONS/VIDEO/THEME 2→0 et luminosité 75→100 sauvegardés, START→intro complète→`INTRODISP READY` (+34080 B)→Entrance ; mouvements/dialogues/portes/pickups, EXIT, LOAD V11 slot04 **5604B**, deuxième EXIT, HELP/BACK. **6× dialogue OPEN/CLOSE**, **4× porte COMPLETE**, **11× miniature START/10× END visibles** (teardown après la dernière), **2× Malwrath COMMIT/projectile CLEAR**. **2× HEADROOM_OK** heap8 margins **28268/27456**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY `1945fafa`**, 13 frontières map-wide NULL, 0 panic/Guru/WDT ; huit `BOUNDARY-INLINE` non fatals préexistants. **PASS ciblé : code gelé, uniquement docs post-test**. Voir [rapport détaillé](MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md). Ni test OOM, ni preuve SHA firmware, ni benchmark A/B.

---

## Root-J3 — pré-rendu à identité processus explicite : PASS CYD (11 novembre 2026)

[PR #307](https://github.com/Kharn27/DoomRPG-RE/pull/307) issue [#302](https://github.com/Kharn27/DoomRPG-RE/issues/302), code candidat `72f3e6024c5b9730078f182bdf2ea04374e7bb64` sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` (SDL-F7 #306). `EspLegacyPrerenderStartup_start` reçoit `DoomRPG_t* root` explicitement et relaie vers stockage MENU ; disparition de `extern doomRpg` dans le module pré-rendu. Préflight `layoutReady`, owner menu, assets PAK `j.bmp/p.bmp`, états `preRenderAttempted/preRenderReady` et refus fail-closed inchangés. Une seule modification à l'appel `main.cpp` (plus header), pas de nouvelle allocation, pas de changement rendu ni moteur desktop lié ; singleton processus 1B conservé. Garde host de **4096 cycles du vrai C** + parité exacte Git 3 blobs, garde Root-J2 indépendante normalisant J3, CI [PR #43053365993](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053365993) et [push #43053356031](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053356031) **SUCCESS**. Normal 859477 B flash / 80768 B RAM statique.

**Test matériel** `device-monitor-261111-170847.log` (1623 lignes) : SD montée et PAK 241, `PRERENDER READY` à 4156B et Render shared FB 160×120 38400B, OPTIONS/HELP/VIDEO/THEME 1→2 persisté, intro→Entrance, gameplay natif, 2 Malwrath résolus, HUB→EXIT→LOAD V11 slot04→EXIT. **2× HEADROOM_OK**, marges heap8 28236/27424B, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7** (FNV changé parce que thème 2), 17 vérifications NULL, 0 panic/WDT ; 5 BOUNDARY-INLINE non fatals. **PASS ciblé, code gelé docs-only** ; SHA firmware pas dans log. [Milestone détaillé](MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md).

---

## SDL-F8 — introduction native sans alias SDL (PASS CYD, 11 novembre 2026)

[PR #308](https://github.com/Kharn27/DoomRPG-RE/pull/308) sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` : les quatre unités clock/input/first_frame/dispose de l'introduction n'utilisent plus `SDL.h`. Les quatre macros string/memory/free remplaçables sont des alias libc exacts ; `SDL-F8` vérifie l'identité des corps C par FNV après restauration inverse, garde les tests historiques et compile les trois firmwares. Code testé sur branche `877fc1204cb8e1aff8db87856267ddd7c19221f1`, CI push/PR SUCCESS ; pas de nouveau buffer, owner, SDL runtime ni changement de taille binaire revendiqué.

Le log physique normal `device-monitor-261111-170410.log` (1920 lignes, SHA firmware absent) valide l'horloge 50 ms, les étapes tactiles de l'intro jusqu'à `INTROCLK PARK`, la libération `INTRODISP READY` (+34116 B), Entrance, gameplay/dialogues/portes, HUB EXIT, LOAD V11 et deuxième EXIT. 2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, 13 confirmations des deux pointeurs map-wide NULL, aucune erreur fatale. Les onze `NATIVEFRAME BOUNDARY-INLINE` sont des diagnostics anciens non fatals. Ce PASS est ciblé : il ne couvre pas les chemins OOM ni tous les formats d'image. Après le log, seulement mise à jour de la documentation avant fusion.

---

## Root-J2 — démarrage Render à token explicite : PASS CYD (11 novembre 2026)

[PR #305](https://github.com/Kharn27/DoomRPG-RE/pull/305) sur `main=ae6b78e5fc3773da0ae269f69a90e75a6baed0e2` après Root-J1. Le boot transmet `DoomRPG_t* root` à `EspRenderStartupBridge_start(root, preRenderReady)` ; Render startup ne consulte plus le global `doomRpg` et garde les refus précoces (root NULL, pré-rendu absent, Render/Canvas manquants, assets indisponibles, FB/pitch/palette invalides). Aucune nouvelle allocation ni changement du framebuffer, du PAK ou du gameplay ; singleton 1 B toujours nécessaire aux autres chemins. CI [#43046914423](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046914423) **SUCCESS**, extraction réelle C exécutée 4096 cycles/2 identités, invariance inverse de 3 fichiers sur blobs du main de départ, 3 builds et ELF. Normal **859481 flash / 80768 RAM statique** inchangés.

**Serial `device-monitor-261111-163023.log`** : 1502 lignes, vrai boot SD immédiat PAK 241, **RENDERSTART READY** (FB partagé 38400 B, 3280 palettes), OPTIONS/VIDEO/BACK, HELP/BACK, START/intro/Entrance, dialogues et gameplay, 3 attaques Malwrath complètes, HUB→EXIT→LOAD V11 slot04→EXIT. 2× **HEADROOM_OK** (marges heap8 28436/27624B), 2× **RESIDENTRESET empty=1**, 2× **SYSEXIT MENU-READY** frame e687f0c7, 13 invariants NULL et 0 panic/WDT. Un BOUNDARY-INLINE connu/non fatal ; erreur SD précédente non reproduite, pas d'auto-retry ajouté. **PASS matériel ciblé** et **code gelé : docs-only** ; SHA firmware non imprimé. [Rapport détaillé](MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md).

---

## SDL-F6 — en-tête DoomRPG native sans prototypes SDL clavier/RWops (PASS CYD)

[PR #304](https://github.com/Kharn27/DoomRPG-RE/pull/304) retire de l'API source ESP32 les signatures historiques `Uint8*` de clavier et `SDL_RWops*` de fichier en les gardant exactement pour desktop/oracle. `DoomRPG.h` natif est inclus sans SDL pour cette famille, mais d'autres sources transitoires utilisent toujours SDL.h ; les headers desktop/oracle restent inchangés. `esp_doomrpg_process_clock.c` n'importe plus SDL.h ; le lecteur d'images reste entièrement gelé à cause de son oracle SDL-C1 octet-exact. Aucune modification de timing, d'allocations, de rendu ou de sauvegarde, aucun gain runtime annoncé. CI push/PR **SUCCESS** [#43044492017](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044492017) / [#43044479877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044479877), trois profils compilés et tests hôte C du header en trois modes.

**Test physique normal** `device-monitor-261111-162601.log` (1603 lignes, 186272 octets, SHA firmware absent) : vrai ESP32 sans PSRAM, Canvas=36, SD/PAK 241, OPTIONS/VIDEO, HELP→28/112, START/intro/Entrance, 9 images, 5 dialogues, 13 miniatures START/END, 4 portes, 2 ripostes Malwrath avec projectiles CLEAR, deux retours MENU encadrant LOAD V11 slot04 5604 B. **2× HEADROOM_OK** (marges heap8 28436/27624 B), **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY** frame `e687f0c7`, 13 frontières `shapeData/mediaTexels=NULL`, aucun panic/WDT ; 7 `BOUNDARY-INLINE` préexistants non fatals. Le test ne valide pas les chemins SDL legacy désactivés, OOM, ni la combinaison future avec Root-J1 #303. Après PASS, modifications SDL-F6 docs-only.

---

## Root-J1 — MENU_MAIN tactile sur token capturé : PASS CYD (11 novembre 2026)

[PR #303](https://github.com/Kharn27/DoomRPG-RE/pull/303) à partir de `main=5d92d2236ef00a6175a8bbdc40c986e16f87ceea` après SDL-F5. Suppression de la lecture `extern doomRpg` dans le routeur tactile du MENU_MAIN : `touchDoomRpg` existe déjà dans l'état de préparation, et le triple chemin confirmation/LOAD retour/synchronisation ST_MENU l'utilise maintenant, sous `touchActive`. Pas de buffer ajouté ni changement de rendu, du PAK ou des zones et du double tap. **Le singleton identitaire DoomRPG_t 1 B reste vivant** pour les autres interfaces. CI [#43043389203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43043389203) **SUCCESS**, test hôte 4096 cycles avec 2 propriétaires + fail-closed, garde Root-I, SDL-F5, 3 builds / ELF ; normal **859481 flash / 80768 RAM statique**.

**Serial normal** `device-monitor-261111-155800.log` (1934 lignes) : première tentative **SD f_mount failed** et boot dégradé stable ; **nouveau POWERON_RESET** avec SD 240 MiB et PAK 241, Canvas=36, gameplay utilisable. OPTIONS/VIDEO (luminosité 100→50 sauvegardée)/BACK, HELP jusqu'à 49/112 puis BACK, START→intro→Entrance, images/dialogues/portes/ramassages, EXIT→LOAD V11 slot04→EXIT. **2× HEADROOM_OK** (marges heap8 28236/27424 B), **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, invariants NULL relevés 13 fois ; aucun panic/WDT. **PASS ciblé**, 7 BOUNDARY-INLINE connus non fatals ; **pas de preuve d'auto-remontage SD sans reboot** ni de test LOAD cancel isolé. SHA firmware absent du Serial. Après test, code gelé et documentation uniquement. [Milestone détaillé](MILESTONE_PR303_ROOT_J1_TOUCH_CAPTURE_CYD_PASS.md). Suite de l'audit non-SDL : garder le token root de durée de vie si son retrait n'améliore pas l'architecture ni la RAM.

---

## Root-I — suppression du back-pointer Canvas→DoomRPG : PASS CYD (11 novembre 2026)

[PR #298](https://github.com/Kharn27/DoomRPG-RE/pull/298) : `DoomCanvas_t` compact sur classic CYD **40→36 B** en retirant le champ `doomRpg` natif ; desktop/oracle conservés. Constructeur rootless et passage explicite de `DoomRPG_t*` pour startup, libération, menu/intro, `StoryFit` ; arène PAK, framebuffer 160×120 et propriétaire natif du rendu inchangés. CI du candidat matériel `cd2d8c24d2c25dce2bd0ae7a623472fb9671fadc` [push #43017003705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017003705) / [PR #43017011943](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017011943) **SUCCESS**, trois profils PlatformIO, 360 sources auditées, 4096 cycles constructeur/libération/teardown, 0 symbole SDL lié ; normal **859457 B flash / 80768 B RAM statique** (pas de gain runtime affirmé).

**Serial** `device-monitor-261111-150840.log` (1704 lignes) : vrai boot ESP32-D0WD-V3 sans PSRAM, `Render=108 Game=0 Canvas=36 Total=641`, HELP/OPTIONS, intro texte et hand `p.bmp`, 56 frames clock et disposal récupérant 34116 B, Entrance, 6 dialogues, 4 portes, 12 miniatures START/END, 3 ripostes Malwrath, EXIT→LOAD V11 slot04→EXIT. **2× HEADROOM_OK** marges heap8 **28436/27624 B**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7** et 13 invariants NULL ; aucune erreur fatale ni WDT, 7 BOUNDARY-INLINE connus/non fatals. **PASS ciblé ; SHA firmware non imprimé**. La branche est réintégrée sur `main` après SDL-F4 #299 (SHA `2638820fdd1f4b8ea087690d5ffb450d90be63d4`) avec **20 blobs de code/tests identiques** à ceux du flash, garde CI SDL-F4 + Root-I ; CI combinée indispensable, aucun PASS matériel combiné inventé. Après hardware : **docs-only**. [Milestone détaillé](MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md). Prochaine frontière root : auditer `DoomRPG_t`/global `doomRpg` sans retirer les signatures desktop d'un coup.

---

## SDL-F4 — locaux d'adaptateurs natifs : PASS classic CYD (11 novembre 2026)

[PR #299](https://github.com/Kharn27/DoomRPG-RE/pull/299) : `SDL_Rect` locaux dans le dessin → `EspNativeRect`, `SDL_Texture*` local dans l'import image → `EspNativeTexture*`, `SDL_Video.h` supprimé des deux adaptateurs. **`<SDL.h>` conservé pour l'ABI de types `DoomRPG.h`**, non pour des appels SDL runtime. `PlatformVideo_present`, framebuffer 160×120 RGB565, SD/PAK, ownership des textures et rendu inchangés. Candidat `54831f480ef5587f4be87823dbb81fc94b7d97be`, [CI #43015398875](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43015398875) **SUCCESS** (7 corps différentiels/1600 opérations, image adopt/rollback, 3 builds et ELF sans SDL) ; normal **859361 B flash / 80768 B RAM statique**, identique à F3 intégré avec Root-H.

**PASS matériel ciblé** `device-monitor-261111-131641.log` (1634 lignes, ESP32 réel PSRAM=0, SHA firmware non imprimé) : menu/OPTIONS thème PHOSPHORE persisté ; HELP jusqu'à 56/112, intro/Entrance, 9 images décodées/adoptées, 9 dialogues fermés après ouverture, 3 portes, 8 pickups et 8 miniatures START/END. **EXIT classique puis LOAD V11 slot04 5604B puis mort/DEATHMENU MAIN**, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY` frame `3721ecf7`; 2× `HEADROOM_OK` marges heap8 28232/27420 B, invariants NULL aux 13 frontières, aucun panic/WDT. 4× `BOUNDARY-INLINE` connus, non fatals. **Après test : docs-only**, aucune revendication benchmark. [Rapport détaillé](MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md). Prochain audit des types/prototypes hérités SDL dans les en-têtes, par étapes.

---

## SDL-F5 — `Image_t` sans nom SDL en firmware, PASS CYD (11 novembre 2026)

[PR #300](https://github.com/Kharn27/DoomRPG-RE/pull/300) sur base SDL-F4 : `Image_t::imgBitmap` est `EspNativeTexture*` dans les 3 profils ESP32, `SDL_Texture*` seulement sur desktop/oracle ; `esp_native_texture_bridge.h` est sans include SDL et renvoie la texture native. Pointeur unique, offsets/taille inchangés, ownership indexed/erreurs inchangés. CI push/PR **SUCCESS** ([#43021707258](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021707258), [#43021716978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021716978)), 3 builds, vrai contrat C, 0 SDL dans l'ELF, flash/RAM statique normal 859361/80768 B identiques à F4.

**Test physique** `device-monitor-261111-153931.log` (1623 lignes, SHA firmware non imprimé) : classic CYD sans PSRAM, options/thème, intro et Entrance, 7 images DECODE+ADOPT, 5 dialogues complets, 16 miniatures démarrées/15 terminées observées, 3 ripostes triples Malwrath drainées, retour MENU par EXIT puis LOAD V11 slot04 et deuxième EXIT. 2 `HEADROOM_OK` (marges heap8 28232/27420 B), 2 `RESIDENTRESET empty=1`, 2 `SYSEXIT MENU-READY`, 13 frontières NULL, aucun panic/WDT. Six `BOUNDARY-INLINE` connus non fatals. Le log affiche Canvas=40 B : **ne prouve pas Root-I/SDL-F5 combinés** (Root-I fusionné sur main après la base du firmware). Aucune amélioration de mémoire ou de débit revendiquée. Post-test SDL-F5 : documents uniquement.

---

## SDL-F3 — shim SDL hors build ESP32 : PASS classic CYD (11 novembre 2026)

[PR #297](https://github.com/Kharn27/DoomRPG-RE/pull/297), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : `esp32_sdl.cpp` exclu explicitement des trois builds, `Esp32Sdl_attachDisplay` et header de bootstrap retirés de `main.cpp`; `PlatformVideo_begin/present` propriétaire natif inchangé (framebuffer unique RGB565 160×120, sortie ×2). [CI #43011477981](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011477981) **SUCCESS** sur code `504973472a0ad3f51ae53f3c7450efa056284a73` ; 3 builds, tests hôte/pixels et audit compiledb+ELF : **0 TU SDL compilé, 0 `Esp32Sdl_attachDisplay`, 0 symbole `SDL_*` lié**. Normal : **859445 B flash / 80768 B RAM statique**, −476/0 B par rapport à SDL-F2, sans gain runtime revendiqué.

Log du vrai CYD `device-monitor-261111-123300.log` (**1766 lignes**, PSRAM=0, code attribué par flash utilisateur sans SHA embarqué) : aucun ancien log `[SDL]`, OPTIONS, HELP jusqu'à scroll 49/112, intro et Entrance, 7 dialogues, 7 portes, 14 ramassages (14 miniatures START, **13 END observés**), EXIT→LOAD V11 slot04→EXIT, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, 2× `HEADROOM_OK` marges heap8 **28428/27616 B**, invariants NULL, aucun panic/WDT. 7× `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. **PASS matériel ciblé ; code gelé et clôture docs-only.** [Rapport](MILESTONE_PR297_SDL_F3_UNCOMPILED_SHIM_CYD_PASS.md). L'ancien TU est conservé comme oracle hôte ; aliases `SDL_Texture`, `SDL_Rect` et `SDL.h` sont encore présents en source. Prochaine étape : audit et décapage de ces noms par familles.

---

## Root-H — retrait du back-pointer Render→DoomRPG : PASS matériel classic CYD (11 novembre 2026)

[PR #295](https://github.com/Kharn27/DoomRPG-RE/pull/295) après rebase exact sur SDL-F2 #296 (`main=acdb4751963dc2cc68af457f776d895517b2fe0e`, candidat `07b2e055894ecd6ecec4e831ba22f6325cca594c`) : `Render_t::doomRpg` retiré des builds natifs normal/bringup/trace, conservé desktop/oracle ; taille attendue Xtensa **112→108 B**. `EspNativeEngineRoot_initRender` ne stocke plus de racine ; `sintable.bin` et `palettes.bin` lisent directement via `EspLegacyAssetSource_readAlloc`, source PAK uniquement. Rendu 160×120 RGB565, palette RGB565 et table sinus inchangés ; SDL-F2 reste à **zéro symbole SDL lié**.

**CI** [push #43011962445](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011962445) et [PR #43011970302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011970302) : **SUCCESS**, 4096 cycles chacun constructeur/startup/palettes, audits 360 sources, 3 firmwares ; normal **859817 B flash, 80768 B RAM statique** (vs SDL-F2 seul : −104 B flash, RAM statique stable).

**Serial matériel** `device-monitor-261111-122807.log` (1668 lignes, capture commençant dans OPTIONS après boot) : luminosité 100→75→100 persistée, HELP 0→63/112, intro→Entrance, 8 dialogues, 4 portes, 13 ramassages avec miniatures équilibrées, 3 ripostes Malwrath, LOAD V11 slot04 puis deuxième EXIT ; deux `HEADROOM_OK` marges heap8 28232/27420 B, deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY` frame `1945fafa`, 13 invariants `shapeData/mediaTexels=NULL`, aucun panic/WDT. 13 diagnostics `BOUNDARY-INLINE` existants non fatals. **PASS ciblé, pas de preuve directe boot/Render struct ni benchmark A/B**. [Milestone détaillé](MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md). Après PASS : **docs-only**.

---

## SDL-F2 — présentation native directe et zéro symbole SDL lié : PASS CYD (11 novembre 2026)

[PR #296](https://github.com/Kharn27/DoomRPG-RE/pull/296), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `f5e05d02fd937c9f100f069e1c34b9e7abc9803c` basé sur `main=d11600e4caedbdb1f97c2196d3ae80f136cf8a3b`. Les 13 sites `SDL_RenderPresent` de production pointent maintenant sur `Esp32PlatformVideo_present()` puis `PlatformVideo_present()` **inchangé**, framebuffer 160×120 RGB565 sans second buffer ni cadence modifiée. [CI #43003863136](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43003863136) **SUCCESS** avec pixel-oracle et ELF 3 profils : **0 symbole `SDL_*` lié**, F1→F2 −380 B flash / −24 B RAM statique du build normal (860301→859921 B / 80792→80768 B), aucune revendication runtime.

Le log `device-monitor-261111-120752.log` (1680 lignes, PSRAM=0, SHA firmware non imprimé) valide matériellement orientation NORMAL↔INVERSE et thème persistés, HELP paginé 0→70/112, intro/Entrance, 8 dialogues, 4 portes, 12 ramassages, une riposte Malwrath, EXIT puis LOAD V11 slot04 et second EXIT avec **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, marges heap8 **28228/27416 B**, invariants shapeData/mediaTexels NULL et pas de panic/WDT. 10 diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals, pas de benchmark FPS. **PASS matériel ciblé ; après test uniquement docs-only**. [Rapport](MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md). **À distinguer** : suppression des symboles liés ≠ suppression du shim, types et headers SDL encore présents en source.

---

## SDL-F1 — horloge et erreurs natives, PASS classic CYD (11 novembre 2026)

[PR #294](https://github.com/Kharn27/DoomRPG-RE/pull/294), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : `EspNativeProcessClock_ticks` (tick milliseconde ESP32 modulo 32 bits, `basetime=0` conservé), erreur d'adoption image explicitement native et diagnostic fatal Serial remplacent les derniers services non graphiques `SDL_GetTicks`, `SDL_GetError`, `SDL_ShowMessageBox`. `SDL_RenderPresent` et `PlatformVideo_present()` restent inchangés. L'intégration Root-G est au candidat `bba5947094d24a6d3c880a12699e2ee3c06351a4` ([CI #43000674341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43000674341) **SUCCESS**) ; **4→1 symbole SDL lié, 85→40 B**, normal intégré 860301 B flash / 80792 B RAM statique (aucun benchmark A/B). Le Serial du vrai CYD `device-monitor-261111-111223.log` (**1771 lignes**, SHA firmware non embarqué) montre OPTIONS luminosité 75→100 sauvegardée, HELP paginé, intro, Entrance, 7 dialogues, 4 portes, 14 pickups, EXIT puis LOAD V11 slot04 repris, 2× `HEADROOM_OK` marges heap8 28204/27392 B, 1× `RESIDENTRESET empty=1`, 1× `SYSEXIT MENU-READY`, invariants `shapeData/mediaTexels=NULL` et aucun panic/WDT. 7 alertes `NATIVEFRAME BOUNDARY-INLINE` existantes/non fatales ; deuxième EXIT seulement armé, test fatal/OOM et autres formats d'image non couverts matériellement. **PASS matériel ciblé, code gelé puis docs-only.** [Rapport](MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md). Prochaine étape : dernier `SDL_RenderPresent` lié, sans modification de cadence/pixel du vrai présentateur.

---

## SDL-E1 — primitives RGB565 natives : PASS CYD (10 novembre 2026)

[PR #291](https://github.com/Kharn27/DoomRPG-RE/pull/291), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : les fonctions natives `EspNativeTexture_setDrawColor`, `EspNativeTexture_fillRect` et `EspNativeTexture_drawLine` portent désormais couleur, rectangle et ligne RGB565, en partageant le clip des textures indexées, sans allouer de second framebuffer. `PlatformVideo_present()` et la cadence ne changent pas. [CI finale #42905895343](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42905895343) **SUCCESS** sur 3 profils et tests hôte ; **8→4 symboles SDL liés, 442→85 B**, normal flash **−36 B**, RAM statique **−16 B** vs main après #289 (pas de gain runtime annoncé). **Tests matériels** `device-monitor-261110-230846.log` : 2 sessions gameplay (fresh+LOAD V11), 9 dialogues OPEN/CLOSE, 8 portes complétées, 17 miniatures START/END, 5 ripostes dont trois attaques triples Malwrath, 2 exits, `HEADROOM_OK` marges heap8 28416/27604B et deux `RESIDENTRESET empty=1`, invariants NULL, aucun panic/WDT ; `device-monitor-261110-231208.log` : OPTIONS/VIDEO/LUMINOSITE 50→75 sauvegardée, HELP scroll 0→56/112 lignes, fond/preview natifs, retour opaque menu FNV e687f0c7 avec touch réarmé. 8 `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. **PASS ciblé, pas benchmark A/B ni test des formats 1/8-bpp ou 112 lignes HELP.** [Rapport détaillé](MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md). Toute modification du code après ce PASS impose un nouveau test matériel.

---

## SDL-D1 — propriétaire texture/blit natif : PASS matériel (10 novembre 2026)

[PR #289](https://github.com/Kharn27/DoomRPG-RE/pull/289), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : les textures indexed packed 1/4/8-bpp, palette, clip, colorkey, modulation, blit nearest-neighbor et destruction ont maintenant un propriétaire permanent `EspNativeTexture` ; framebuffer 160×120 unique inchangé, aliases SDL ABI transitoires. [CI #42734310692](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42734310692) **SUCCESS** sur code D1 `c4823b49831c58c12f7a7893a9719a7b03559d1b`, 11→8 fonctions SDL liées (trois exports SDL sortis) et 1027→442 B de corps de symboles SDL ; flash normal +236 B, RAM statique +16 B vs ancien main, sans gain revendiqué. **Hardware `device-monitor-261110-215526.log` PASS ciblé** : classic CYD PSRAM=0, 241 PAK, 9 images indexed 4-bpp décodées/adoptées, OPTIONS/THEME/HELP, intro, Entrance, 3 dialogues, 4 portes, 12 miniatures, HUB/EXIT, LOAD V11 slot04, trois ripostes triples Malwrath (3 drain projectile et commits), sa mort 11→7→3→0, second EXIT ; 2× `HEADROOM_OK` marges8 28188/27376B, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, invariants NULL, aucun panic/WDT. 7 `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Ni formats 1/8-bpp ni OOM ni RETRY sur matériel, pas de prétention exhaustive. `main` a ensuite avancé via Root-F #288 (`317ca310ca4a2f6738cf975e13aced1b64338349`) : **intégration et CI combinée indispensables** avant merge. [Milestone détaillé](MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md).

---

## Root-F — services natifs hors root, PASS classic CYD (10 novembre 2026)

[PR #288](https://github.com/Kharn27/DoomRPG-RE/pull/288), code Root-F testé attribué à `664b2614abd14c63903db838aadaf5aef57edbb2`, **`DoomRPG_t` native 28→12 B** : seules subsistent les identités `doomCanvas/render/menuSystem`. Les sentinelles `game/player` disparaissent ; état de clip et métrique image déplacés dans leurs propriétaires natifs en BSS (+8 B sans gain total affirmé), ABI desktop/oracle maintenue. `device-monitor-261110-213725.log` (1612 lignes) : boot sans PSRAM, `Engine structs Total=660 B`, `[CORE] DoomRPG used=28` coût réel d'allocation, START→Entrance→EXIT→LOAD V11→Malwrath→EXIT, 4 ripostes avec projectile drainé, monstres tués et drops, `2× HEADROOM_OK` (28412/27600 B), `2× RESIDENTRESET empty=1`, `2× SYSEXIT MENU-READY`, invariants `shapeData/mediaTexels=NULL` ; pas de panic/WDT. 3 traces `NATIVEFRAME BOUNDARY-INLINE` connues. **PASS matériel ciblé Root-F, pas un test du code combiné SDL-C1**. Intégration ultérieure du vrai `main` SDL-C1 #287 au SHA `e32951b4141b1bf73af6f9614ef70a54daf82012`, conservation du pipeline indexed natif et adaptation test hôte, à confirmer en CI. [Milestone](MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md). Suite architecturale : retirer les trois propriétaires réels dans un jalon groupé, seulement après audit complet des durées de vie et alias du framebuffer.

---

## SDL-C1 — lecteur et pixels indexés natifs : PASS classic CYD (10 novembre 2026)

[PR #287](https://github.com/Kharn27/DoomRPG-RE/pull/287) · [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). À partir du main B7, puis intégration de `main=76d6bfbaa231a6bd725072d98e769c5e21635723`, **SHA code testé déclaré `8f6c210fa973eaf2c35245134e665060e3d8ae4f`** (attribution par le parcours utilisateur, pas de SHA dans Serial). Le pipeline `PAK → SDL_RWops → Esp32Bmp_LoadRW → SDL_Surface → SDL_CreateTextureFromSurface` est remplacé **en production** par `EspNativeImage_loadPack/decode` : lectures par plages PAK, pixels indexed 1/4/8-bpp compacts et palette quantifiée, puis `EspNativeTexture_adoptIndexed` sans copie vers la texture compatibilité. L'ancien lecteur BMP reste comme source de référence hors ELF ; la présentation, la modulation, `SDL_RenderCopy`, `Image_t`, le colorkey magenta, l'unique framebuffer RGB565 38 400 B et `DoomRPG_freeImage` sont préservés. Tests réels des propriétaires avec fixtures hôte : 1/4/8, packing, pitch, orientation, palette, padding, transparence, erreurs/OOM et rollback. [CI intégrée #42729427684](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42729427684) **SUCCESS** : trois builds, compiledb et audits ELF, **19→11 SDL liés** ; taille firmware normal **−548 B** comparée au main exact sans C1, RAM statique **inchangée** ; ni gain heap8 ni FPS mesuré.

**Preuves CYD** : boot POWERON_RESET, ESP32 sans PSRAM, 241 assets PAK, deux `[NATIVEIMAGE] DECODE/ADOPT` 4-bpp (144×72 5184 o palette3 et 108×74 3996 o palette16), menu READY, heap8=126028 largest8=86004 ; extrait de session montrant animations, armes/combats, pickups, portes, HUB, EXIT `RESIDENTRESET empty=1` et `SYSEXIT MENU-READY`, invariant `shapeData/mediaTexels=0x0`. Pas de panic dans ces extraits. Les BMP 1/8 bpp et OOM sont validés hôte, pas matériellement ; les `NATIVEFRAME BOUNDARY-INLINE` sont préexistants. **PASS matériel ciblé SDL-C1, sans prétendre démontrer tous les cas ni mesurer la mémoire au pic de décodage**. Code figé après test, clôture docs-only. [Rapport détaillé](MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md).

---

## Root-E — RNG de processus native hors `DoomRPG_t` : PASS classic CYD (10 novembre 2026)

[PR #286](https://github.com/Kharn27/DoomRPG-RE/pull/286), **code testé `477eb1aea2e615c7a89b27e6b79a0485bc2f0939`**, [CI #42724675309](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42724675309) **SUCCESS**. L'unique `Random_t` (128B de table + 4B d'index) a été extrait de `DoomRPG_t` sur les trois builds CYD uniquement pour vivre dans la BSS process via `EspNativeProcessRng_live()`. **Root 160→28 B ; structures boot 808→676 B ; `[CORE] DoomRPG used=44` mesuré.** La RAM globale n'est pas diminuée de 132B par simple changement de propriétaire. Les quatre corps originaux du générateur et le générateur caché `_seed/resetRand` ne changent pas ; l'adresse `Random_t*` reste stable à travers LOAD/EXIT/map et les leases/replays. **177 anciens accès dans 15 sources** substitués ; ABI desktop/oracle du root conservée, tests Xtensa/host et signature du générateur validés.

**Vrai CYD `device-monitor-261110-010800.log` : 1385 lignes, 165855 B**, boot complet avec PSRAM=0, 241 fichiers PAK, 160×120 RGB565, `CORERNG SEEDED nonZero=128 next=0 tableFNV=80c007bb` pour ce démarrage. START/intro/Entrance, tir sur caisse + conséquence RNG + ressources, dialogues/portes, sortie menu ; LOAD V11 slot04 5604B avec restauration du monde sans RNG consommée, trois attaques triples du Malwrath précédées de probes `rngRollback=yes playerExact=yes`, animations de trois projectiles purgées `rngExact=yes`, trois vrais commits de riposte, puis 3 attaques joueur et mort du Malwrath avec drop/pickup et deuxième sortie menu. **2× `HEADROOM_OK`** marges8 28396/27596, **2× `RESIDENTRESET empty=1`** 18020/18008 B libérés, **2× `SYSEXIT MENU-READY`** FNV 3721ecf7 ; `shapeData/mediaTexels=NULL` et zéro panic/WDT. **5× `NATIVEFRAME BOUNDARY-INLINE`** non fatal. Le test n'a pas forcé la frontière `nextRand=127→0` ni testé PLAYERDEATH/RETRY, HELP et OPTIONS : ne pas surinterpréter le PASS. Conservation des invariants de la plate-forme ESP32 sans PSRAM, ZIP runtime interdit, stockage PAK natif.

[Milestone détaillé](MILESTONE_PR286_ROOT_E_RNG_PROCESS_OWNER_CYD_PASS.md). Après ce PASS, figer le code testé ; seules modifications documentaires, sauf intégration de `main` plus récent **sans changement de logique RNG** et avec CI obligatoire.

---

## SDL-B7 — retrait du deuxième décodeur BMP, PASS classic CYD (10 novembre 2026)

La [PR #284](https://github.com/Kharn27/DoomRPG-RE/pull/284) enlève **seulement** de `ESP32/src/esp32_sdl.cpp` la copie ancienne `SDL_LoadBMP_RW`, limitée au BMP 8-bpp, et ses helpers `rwSeek`, `readLe16`, `readLe32`, ainsi que sa déclaration SDL locale (moins **4612 octets de texte source shim**). Le **décodage réel reste dans `ESP32/src/esp32_bmp.cpp::Esp32Bmp_LoadRW`**, avec adoption compacte indexée packed **1/4/8 bits** via `ESP32/src/esp_doomrpg_image_resources.c`. Ces deux fichiers de production ne changent pas. Le shim conserve les 19 fonctions liées : RWops de lecture, textures/indexed, palettes, colorkey, RGB565, `SDL_CreateTextureFromSurface`, `SDL_RenderCopy`, `SDL_RenderPresent`, `PlatformVideo_present` et `SDL_ShowMessageBox` pour `DoomRPG_Error`. L'ancien décodeur était déjà absent des ELF de référence, donc **aucun gain binaire propre à B7** n'est prouvé. Gardes hôte sur **352 fichiers**, [CI push #42723462590](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723462590) et [CI PR #42723537286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723537286) **SUCCESS**, trois profils, 19 symboles liés / 1608 B symboliques vs vieux SDL-A 1547 B global.

**PASS matériel** du firmware normal `esp32-cyd` (code candidat `07578e7d2bd9fcd5b6638164c5775f1f50493f0d`) sur le log `device-monitor-261110-005625.log` : 1942 lignes/226829 B, PSRAM=0, 7 décodages BMP et 7 adoptions SDL indexed packed **4-bpp** sans erreur, START/prologue/Entrance, portes et dialogues, 14 miniatures de pickups complètes, première sortie propre, LOAD slot04 V11 5604 B, Malwrath vaincu avec deux ripostes triples et drop, seconde sortie propre. **2× `HEADROOM_OK`** (marges8 28412/27600), `largest8=61428`, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** FNV 3721ecf7 ; `shapeData/mediaTexels=NULL`, aucun crash/panic/WDT observé. Suivi distinct : **11× `NATIVEFRAME BOUNDARY-INLINE`**, repères 15/48/49, sans lien causal B7 démontré. Le rapport ne teste pas directement les formats 1/8-bpp ni OPTIONS/HELP, le chemin fatal ou PLAYERDEATH/RETRY. **PASS ciblé, pas preuve exhaustive ni benchmark A/B**. Les écritures post-test sur la PR sont docs-only. [Milestone détaillé](MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md).

**Suite** : partir du **nouveau SHA exact de `main` après fusion** et auditer les fonctions SDL **réellement liées** avant toute bascule vers API native : isoler un premier petit owner, préserver exactement la sémantique et la RAM sans PSRAM, poser gardes/fixtures hôte et fail-closed, faire flasher le firmware normal pour validation.

---

## SDL-B6 — six utilitaires SDL inactifs retirés : PASS classic CYD (10 novembre 2026)

La [PR #283](https://github.com/Kharn27/DoomRPG-RE/pull/283) ferme six fonctions *non liées* du shim/header ESP32 : `SDL_SwapLE16`, `SDL_SwapLE32`, `SDL_RWwrite`, `SDL_LoadBMP` wrapper chemin, `SDL_SetRenderDrawBlendMode`, `SDL_RenderClear`. **Conserver les vrais propriétaires actifs** : `SDL_RWops` lecture, `SDL_LoadBMP_RW`, bitmap indexé compact 1/4/8bpp, textures RGB565/update (fixture SDL-A), palette/blit, `SDL_RenderPresent` sur `PlatformVideo_present`, et `SDL_ShowMessageBox` (route fatale `DoomRPG_Error`). Le garde nouveau ignore les *commentaires* C/C++ mais interdit toutes les déclarations/appels réels, vérifie 352 fichiers et contrôle positivement les voies actives. Le propriétaire `DoomRPG_createImage` est **octet pour octet identique à main**. Les [CI push #42717122248](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717122248) et [PR #42717130955](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717130955) sont **SUCCESS** au SHA code testé `240877d291615657c7d8e344ad514bce3fbd7ab1`, pour les trois profils. Même ensemble de **19 fonctions SDL liées** ; 1586 B symboliques candidat contre 1547 B baseline SDL-A historique — **pas un changement de coût mesurable propre à B6**.

Sur le CYD réel (normal `esp32-cyd`), `device-monitor-261110-003400.log` **2802 lignes / 342014 octets** : Boot PSRAM=0, OPTIONS→BACK, HELP 112 lignes scroll jusqu'à 56, START/intro/Entrance, portes/dialogues/secret, 22 animations miniature 24×24 500 ms non bloquantes, combat des sprites 220/264, premier EXIT, LOAD V11 slot04 (5604 B), trois ripostes triples Malwrath sprite322, autres combats 279/272 et second EXIT. **2× `HEADROOM_OK`** marges8 28376/27564, plus grand bloc 8-bit gameplay 61428, **2× `RESIDENTRESET empty=1`** avec 18008 B libérés, **2× `SYSEXIT MENU-READY`** FNV 3721ecf7. `shapeData=mediaTexels=NULL` aux checkpoints. Aucun panic/WDT. **10× `NATIVEFRAME BOUNDARY-INLINE`** connus (logical15×7,49×3), sans régression B6 démontrée. Ce log ne teste ni VIDEO, ni HELP au scroll maximum 105, ni death/RETRY/fatal volontaire. **PASS matériel ciblé B6** ; commits post-test docs-only. [Rapport complet](MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md).

Le `main` de départ B6 était `91cdacae...` ; Root-D #282 est entré sur `main` pendant le test. Les deux CI de combinaison sont requises avant intégration, sans en revendiquer un test hardware.

---

## SDL-B5 — Façades clavier et message simple retirées : PASS classic CYD (9 novembre 2026)

La [PR #281](https://github.com/Kharn27/DoomRPG-RE/pull/281), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), retire uniquement `SDL_GetScancodeName` et `SDL_ShowSimpleMessageBox` du shim et de l'en-tête ESP32. **`SDL_ShowMessageBox` reste actif** pour `DoomRPG_Error` depuis `engine_stubs.c` : le premier essai de retrait de cette troisième fonction a échoué en garde CI puis a été corrigé avant le test. Garde B5 sur 350 sources/headers, préservation positive de la route fatale, du framebuffer, de `SDL_GetError`, `RWops`, BMP/indexed 1/4/8 bpp, textures compactes, palette, colorkey, présentation `PlatformVideo_present` et moteur desktop. Les [CI push #42547816894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547816894) et [CI PR #42547821100](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547821100) ont réussi pour le SHA candidat `9e0c2d66243ff94e47efec97cfee31fdbb19c1f3`, **19 fonctions SDL liées inchangées**, aucune économie RAM/ROM/FPS isolée revendiquée.

**CYD normal, rapport `device-monitor-261109-233353.log`** : 1547 lignes / 188056 B. Boot complet, intro, Entrance, portes/caisses/ressources/dialogue26→19, EXIT ; HELP 112 lignes scroll 0→105 et retour MENU ; LOAD slot04 V11 5604 B, Malwrath sprite322, trois ripostes triples, 3 attaques joueur et mort ennemie ; deuxième EXIT. **2× `HEADROOM_OK`** (marges8 30788/29976), **2× `RESIDENTRESET empty=1`** (18008 B libérés chaque), **2× `SYSEXIT MENU-READY`** (FNV 1945fafa). `shapeData/mediaTexels=NULL` aux checkpoints, pas de panic/WDT. Six diagnostics `NATIVEFRAME BOUNDARY-INLINE` préexistants, pas de régression B5 démontrée. Ce log ne couvre pas OPTIONS/VIDEO, death/RETRY, ni l'invocation volontaire du chemin fatal. **PASS pour le périmètre de retrait**, clôture docs-only après test. [Rapport détaillé](MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md).

Les commits de B5 sont issus du `main` initial `797406ad...` ; `main` a avancé durant le test. Toute combinaison ultérieure doit passer sa propre CI et ne peut pas être présentée comme test matériel du code combiné.

---

## Miniature native au ramassage — PAK RGB565 24×24 (PR #280, PASS visuel CYD)

L'effet cosmétique de ramassage est implémenté par `EspPickupMini` (`esp_native_gameplay_pickup_miniature.c/.h`) et appelé après un COMMIT de ressources avec redessin réussi. `EspNativeSpriteRenderer_decodePickupMini()` charge la **vraie bitshape PAK** à la demande via `loadFrame()`, l'adapte en nearest-neighbor au carré borné de 24 pixels **en agrandissant également les petits assets**, et éclaircit sa palette RGB565 (~50 % par canal, saturation sans blanchir le noir). Les sources ne sont pas recopiées en texture map-wide et `DoomRPG.zip` n'est jamais ouvert au runtime.

Le compositeur réserve uniquement deux carrés RGB565 de 576 pixels (**1152 B chacun**) et un masque opaque de **72 B** ; la FIFO logique contient au plus **16** identifiants, sans second framebuffer ni PSRAM. L'icône est rendue dans la zone 3D en `(13,72)`, taille `24×24`, bord bas `y=95`, en dehors du HUD `y=100..119`. Les cycles ON sont **3 × 105 ms** (période 165 ms, fin à 500 ms), gérés par le service d'affichage sans blocage des commandes. Capture locale et restitution du fond sont exactes entre les pulses ; une frame 3D fraîche invalide l'ancien fond. Automap, dialogues et propriétaires d'autres scènes ne doivent pas recevoir de restitution de pixels anciens. L'effet blanc de ramassage a été retiré sans altérer le flash rouge des dégâts.

Pour un objet immuable de carte, la source visuelle vient de `sprite.info & 511` ; pour une **caisse détruite**, l'overlay `EspNativeGameplayCrateState_effectiveDefTile` remplace cette source par la véritable définition du **butin**, car le sprite immuable d'origine reste celui de la caisse ; un drop dynamique utilise directement son `defTile`. Les CROSS pairs `82..90` résolvent l'identifiant graphique à `logical-1`. Aucun échec de miniature, saturation de FIFO ou attente de message « Got … » ne doit annuler un ramassage déjà commité.

**Protocole :** compiler l'environnement normal `esp32-cyd`, ramasser deux ressources rapidement, détruire une caisse puis prendre son contenu, ramasser un drop de monstre, bouger pendant le clignotement, ouvrir une modale et revenir en jeu ; contrôler visuellement la fidélité du sprite, les bords du HUD, la nervosité et les logs `[PICKUPMINI] SOURCE/QUEUE/START/END/SKIP`. Test hôte `ESP32/test/pickup_miniature_host.c` (24 px, fitting, alpha, teinte, FIFO, restauration, masque, garde HUD), exécuté par CI. [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711128560) et [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711137829) **SUCCESS** au SHA `813abea2d31d3ca6e364e10bca8acbd7141e5edc`. **PASS visuel utilisateur sur le vrai CYD** (« C'est parfait, tu peux fusionner ;) ») ; **pas de log Serial fourni pour la révision finale**, donc pas de métrique RAM/latence matérielle revendiquée. Après ce PASS : seulement des commits documentaires. Détails de statut : [PORTING_STATUS.md](PORTING_STATUS.md).

---

## SDL-B4 — Retrait des hooks mémoire SDL inutilisés : PASS CYD (9 novembre 2026)

**Après fusion contrôlée avec le `main` HELP #267**, les CI [push #42545789410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545789410) et [PR #42545793940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545793940) sont SUCCESS. `esp32-cyd` conserve 19 symboles SDL / 1547 octets symboliques. Comparé à **l'ancien baseline SDL-A** et non à la seule PR B4 : sections chargées **+2384 B**, RAM statique nommée **+21384 B**, correspondant à la combinaison d'un `main` HELP plus récent avec B4, **non attribuables à ce retrait SDL**. Pas de PASS matériel spécifique pour cette combinaison ; le log B4 couvre l'état antérieur de HELP.

[PR #278](https://github.com/Kharn27/DoomRPG-RE/pull/278), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Retrait strict des façades `SDL_SetMemoryFunctions` (no-op) et `SDL_GetMemoryFunctions` (retour des pointeurs malloc/calloc/realloc/free), avec leurs seuls prototypes ESP32 ; ownership réel `SDL_RWFromMem`, `SDL_RWFromFile`, `SDL_RWclose`, BMP PAK, textures indexées 1/4/8 bpp, framebuffer partagé et `PlatformVideo_present` inchangés. Garde `ESP32/test/sdl_dead_memory_hooks_host.py` sur **350** fichiers et audit `sdl_shim_build_ownership_host.py` attestant l'absence des deux symboles dans les ELF candidats **et** les ELF SDL-A historiques. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544410670)/[PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544454521) SUCCESS pour SHA code `8b09ea6515cb0efca8b2a3e375cef161aed3f4e1`, **19 fonctions SDL liées / 1547 B symboliques**, RAM statique delta 0, pas de gain isolé B4 prétendu.

**Test réel normal CYD** : `device-monitor-261109-022159.log`, 1414 lignes (171405 B), commence en PRERENDER, pas au boot ROM. HELP (7 page-down), OPTIONS/VIDEO, START+intro+Entrance, caisse/ressources/porte275/dialogue26→opcode19, retour menu, LOAD V11 slot04, Malwrath 3 ripostes triples, tué d'une hache critique 11→0, gib et medkit drop ramassé, porte secrète, second EXIT. **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, largest8=86004 jeu, `shapeData/mediaTexels=NULL`, pas de panne fatale. **6 diagnostics BOUNDARY-INLINE** à suivre séparément. [Rapport complet](MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md).

La PR HELP #267 s'est fusionnée sur `main` entre le code test B4 et la doc ; garder sa nouvelle étape CI et comparer après fusion contrôlée. Le log matériel concerne le code B4 **avant** la combinaison. Aucun chemin SDL actif n'est altéré par B4.

---

## SDL-B3 — Retrait de SDL_RenderDrawRect et SDL_RenderSetIntegerScale inutilisés : PASS CYD (9 novembre 2026)

La [PR #276](https://github.com/Kharn27/DoomRPG-RE/pull/276) de l'[issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) supprime uniquement le wrapper de contours `SDL_RenderDrawRect`, le no-op `SDL_RenderSetIntegerScale`, et leurs prototypes du shim ESP32. Les chemins **vivants** `SDL_RenderDrawLine`, `SDL_RenderFillRect`, `SDL_RenderCopy`, `SDL_RenderSetClipRect`, `SDL_RenderPresent`, BMP/palette/indexed 1/4/8 bpp, `PlatformVideo_present`, PAK, gameplay et moteur desktop restent inchangés. Le garde `ESP32/test/sdl_dead_render_helpers_host.py` vérifie 350 sources/headers et l'audit `sdl_shim_build_ownership_host.py` exige l'absence des symboles retirés dans **les ELF candidat et baseline SDL-A**. CI [push #42542096950](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542096950) et [PR #42542138823](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542138823) **SUCCESS**, 19 symboles SDL liés, RAM statique suivie delta 0 ; aucun gain flash ou vitesse revendiqué.

**CYD normal, SHA code `d7151e59fa6a02792aceb9a10aa17f89e60efde7`**, log `device-monitor-261109-020247.log` : 1432 lignes (démarre uptime 15 s), OPTIONS, HELP 77 lignes défilement, START/intro/Entrance, caisses/ressources/dialogues 8/26/19/portes, sortie propre, LOAD V11 slot04, Malwrath avec **trois ripostes triples** et **quatre tirs joueur** jusqu'à mort, seconde sortie. **2 `HEADROOM_OK`**, **2 `RESIDENTRESET empty=1`**, **2 `SYSEXIT MENU-READY`**, `largest8=86004` en jeu, `shapeData/mediaTexels=NULL`, pas d'erreur fatale. Sept lignes `NATIVEFRAME BOUNDARY-INLINE` présentes sans régression attribuable démontrée. Pas de boot initial complet ni de test death/RETRY. Documentation post-test **sans code modifié**. [Rapport détaillé](MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md).

---

## SDL-B2 — Retrait du diagnostic SDL plein écran dormant : PASS CYD (9 novembre 2026)

La [PR #274](https://github.com/Kharn27/DoomRPG-RE/pull/274), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), retire l'ancien `Esp32Sdl_showTestPattern()`, ses seuls helpers `SDL_RenderDrawCircle()`/`SDL_RenderDrawFillCircle()`, leur déclaration plateforme et l'appel dormant sous macro diagnostics désactivé dans `main.cpp`. Aucun moteur gameplay, rendu actif, `PlatformVideo_present()`, PAK, image/texture indexée 1/4/8 bpp ni desktop n'est modifié. Un test hôte **fail-closed** dans `ESP32/test/sdl_dead_demo_pattern_host.py` scrute 350 fichiers natifs et protège les API actives ; les deux CI [#42539941992](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539941992) et [#42539946603](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539946603) **SUCCESS**, 19 symboles SDL encore liés. Code déjà non lié avant retrait : aucun gain RAM/flash/FPS revendiqué.

**Matériel normal `esp32-cyd`**, SHA de code envoyé au test `e0b19cd96bc2a053b86cf2a22cbf2889722bf9e2`, log `device-monitor-261109-013402.log` : 1432 lignes, OPTIONS/VIDEO/THEME (persisté), NEW GAME et prologue, carte Entrance, dialogues 8/26, portes/loot, EXIT, LOAD V11 slot04, deux ripostes Malwrath à triples projectiles puis mort ennemie, second EXIT. Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`, `largest8=86004`, `shapeData/mediaTexels=NULL`, aucune panic/WDT. Quatre témoins `NATIVEFRAME BOUNDARY-INLINE` non imputables à B2. Pas de test HELP ni death/RETRY dans ce run, ni hardware bringup/trace requis. Code figé et documentation post-PASS. [Rapport détaillé](MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md).

---

## PR #273 — Flag desktop de plans retiré du canvas CYD : PASS matériel (9 novembre 2026)

`DoomCanvas_t::renderFloorCeilingTextures` ne survit que dans le desktop et l'oracle géométrique. Sur le CYD, l'ancien booléen était initialisé à `true` et jamais lu ; les vrais plans raster viennent de `EspMapRuntime` et du PAK. Retrait du membre et de l'écriture de constructeur dans les 3 profils ESP32, `DoomCanvas_t=40 B` (44 auparavant), `Render_t=112 B` stable, total de structures théorique `912 B`. Framebuffer partagé, cache de ressources, textures/plan, cadence gameplay, contrats SDL-B1 et HELP inchangés. Tests hôte de l'en-tête réel en normal/bringup/trace (échec attendu) et desktop/oracle (succès attendu), et constructeur C réel 4 096 cycles avec fail OOM. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539767006) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539808486) **SUCCESS**, trois firmwares.

Log du CYD normal `device-monitor-261109-012856.log` (1 734 lignes) au SHA candidat `561be44c787ac28c770dc93e0b51429779cd29bf` : `DOOMCANVASBRIDGE bytes=40`, `RENDERCORE bytes=112` et `arrays=640B` ; HELP, NEW GAME/INTRO/Entrance (portes, dialogues, loot) et LOAD V11/Malwrath (3 projectiles par riposte, 3 ripostes, mort), **deux EXIT propres**, **2× HEADROOM_OK**, marges 52 040/51 228 octets, `largest8=86004` en jeu, `shapeData/mediaTexels=NULL`, aucune erreur fatale. Code gelé au SHA testé, rapport et indices ajoutés en docs-only post-PASS. Ce jalon ne mesure pas de gain net de mémoire ni la parité pixel-perfect. [Rapport complet](MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md).

---

## SDL-B1 — Retrait de huit stubs SDL dormants, PASS CYD normal (9 novembre 2026)

La [PR #271](https://github.com/Kharn27/DoomRPG-RE/pull/271) retire uniquement les déclarations et implémentations ESP32 de `SDL_SetHint`, `SDL_ShowCursor`, `SDL_SetWindowFullscreen`, `SDL_NumJoysticks`, `SDL_IsGameController`, `SDL_GameControllerRumble`, `SDL_HapticRumblePlay`, `SDL_HapticRumbleStop`. Ces stubs n'étaient pas liés dans l'ELF : aucun gain mémoire/flash promis. Les opérations BMP/texture 1/4/8 bpp, SDL de dessin toujours lié, PAK, native video, gameplay et desktop/oracle ne sont pas modifiés. Un nouveau test fail-closed recense **350** sources et headers ESP32 et interdit la réintroduction de ces huit points d'entrée. CI [#42535863933](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42535863933) **SUCCESS** ; 19 fonctions SDL liées/1547 octets, inchangés.

**Vrai matériel `esp32-cyd` au SHA `a77a31af57a401cdc7fa7005e21d82c0ee73ad26`** : `device-monitor-261109-010645.log`, 1787 lignes ; HELP, intro, Entrance, dialogues/portes/loot, premier EXIT, LOAD V11 slot04, quatre ripostes triple projectile Malwrath, mort du joueur→RETRY→nouvelle session, second EXIT. 3× `HEADROOM_OK`, 3× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, `largest8=86004`, `shapeData/mediaTexels=NULL`, aucune panic/WDT. Code gelé ; clôture docs-only, fusion autorisée. **SDL-B1 seulement**, pas tout SDL-B ; aucun test hardware bringup/trace requis. [Rapport](MILESTONE_PR271_SDL_B1_DEAD_CONTROL_STUBS_CYD_PASS.md).

---

## PR #272 — `Render_t` plane-color arrays : retrait natif, PASS CYD (9 novembre 2026)

Le `Render_t` compact sur ESP32 ne conserve plus `floorColor` ni `ceilingColor` (deux pointeurs desktop sans lecteur raster natif) ; `Render_t=112 B`, au lieu de 120 B, et `EspNativeEngineLayout_setupRender()` ne réserve désormais que `columnScale=160×4=640 B`, contre 1 280 B précédemment. Contrats de caméra, culling, viewport, dessin des plans depuis le BSP/PAK, pitch et unique framebuffer 38 400 B inchangés. Les membres subsistent côté desktop ; les trois profils ESP32 doivent les rejeter. Les tests hôte réalisent 4 096 cycles setup/reentry, OOM fail-closed, destructor, guards ABI et audits des trois ELF. CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537287617) + [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537291171) **SUCCESS**.

Test réel : firmware normal `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`, `device-monitor-261109-010129.log` (1 408 lignes). NEW GAME/Entrance, portes, animations, dialogues, pickups puis EXIT ; LOAD V11 slot04, combat Malwrath (3 triples salves), effets d'impact, mort/drop puis deuxième EXIT. `Render=112 Game=0 Canvas=44 Total=916`, `arrays=640B`, **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, `largest8=86004` en jeu et `shapeData/mediaTexels=NULL`. **PASS ciblé** : allocations de payload 640 B évitées, sans attribuer un gain heap net ni un changement mesuré de fluidité. Le code testé ne change pas après ce PASS ; seules les docs de clôture changent. [Rapport complet](MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md).

---

## SDL-A — Source compact SDL permanent : PASS CYD normal (9 novembre 2026)

La [PR #270](https://github.com/Kharn27/DoomRPG-RE/pull/270), jalon A de l'issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269), remplace l'ancienne génération textuelle de `esp32_sdl.cpp` par un **unique TU permanent** compilé directement par PlatformIO. Les cinq adaptations indexées sont transférées à l'identique (source effectif complet identique sur 26 047 caractères). Le builder garde les protections de désengagement desktop et nettoie tout reliquat généré. Les API SDL toujours liées, le framebuffer RGB565 `160×120` (38 400 B), le PAK, le rendu et le gameplay demeurent inchangés par SDL-A.

**Matériel** : `esp32-cyd` normal, SHA testé `16c6a00dda69ac6db1de4c585361576d87e18e8d`, log `device-monitor-261109-001903.log` (1683 lignes). OPTIONS→VIDEO, HELP, nouveau jeu et intro, Entrance, dialogues et portes, HUB/EXIT, LOAD V11 et combat/ripostes Malwrath puis second EXIT. Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, plus grand bloc 8-bit en jeu 86 004 B, `shapeData/mediaTexels=NULL`. Pas de panic/WDT. **PASS matériel ciblé** et CI [#42533716705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42533716705) verte : test du vrai shim et 3 builds/ELF/compiledb. 19 fonctions SDL liées / 1 547 octets, Δ RAM statique=0, Δ sections chargées normal=0. Aucun gain RAM ou FPS revendiqué. Le matériel testé avait `Render=144` ; le `main` courant a séparément fusionné #268 (`Render=120`), combinaison non vérifiée physiquement par ce log. Les autres profils compilent seulement : aucun flash bringup/trace demandé. [Détails et limites](MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md).

---

## PR #268-C — Retrait du clip rect desktop dans le shell Render : PASS CYD (9 novembre 2026)

Le firmware normal au SHA `22cdb04a7a8eca1b756ebb580ca2a175e395d55a` a confirmé `Render_t=120 B` (contre 136 avant C et 144 avant #268) sur le vrai classic CYD. `Render_t::clipRect` n'était écrit puis relu que dans le startup natif : champ SDL_Rect 16B supprimé pour normal/bringup/trace, conservé desktop/oracle ; contrôle remplacé par gardes explicites `sdlVideo.rendererW/H` contre 160×120 et le framebuffer partagé. CI [push #42532684123](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532684123) / [PR #42532686674](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532686674) **SUCCESS 102/102**. Matériel `device-monitor-261109-000624.log` (1449 lignes) : NEW Entrance (animations, dialogues/portes/loot) puis LOAD V11 Entrance (4 triples salves Malwrath, impacts et mort/drop, secret), deux EXIT exacts. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData=mediaTexels=NULL`, aucune erreur/panic/WDT. PASS ciblé ; code figé au SHA testé, docs-only après PASS. **Fusion PR #268 autorisée explicitement par l'utilisateur**. [Rapport C](MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md).

---

## PR #268-B — Demi-hauteur Render_t native dérivée, PASS matériel (8 novembre 2026)

Au SHA `7aa475e9a9206e43efa235194409043eb20e76f0` le vrai CYD a validé `Render_t` ESP32 **140→136 B** : `halfScreenHeight` désormais gardé uniquement desktop/oracle, midpoint `screenHeight / 2` reconstruit sans allocation par les trois consommateurs natifs mur/sprite/plan. Hauteur de la fenêtre de jeu `160×80`, normalisation paire conservée. CI [push #42528141591](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528141591) et [PR #42528150108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528150108) **SUCCESS 101/101** (trois firmwares, gardes ABI et parity corpus). `device-monitor-261108-234151.log` (1328 lignes) : deux sessions Entrance NEW/LOAD V11, mouvements animés/rotations, deux portes 4 frames, dialog26→19, pickups, trois salves Malwrath et impacts puis mort/drop, secret, Options→Video→Theme enregistré, deux retours menu exacts. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData/mediaTexels=NULL` ; aucun panic/WDT. **PASS ciblé**, pas de comparaison A/B heap ni parité pixels absolue. [Rapport B](MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md). Code figé au SHA validé ; nouvelle étape sur la même branche autorisée, sans fusion.

---

## PR #268-A — Retrait du drapeau desktop skipCull : PASS matériel CYD (8 novembre 2026)

Le firmware `esp32-cyd` normal au SHA `b985b94b4f0a8311c86469f13173e4008e059af9` a confirmé sur le vrai CYD `Render=140 Game=0 Canvas=44`, soit `Render_t 144→140 B` après suppression du flag `skipCull` persistant. Le menu développeur desktop et l'oracle géométrique restent intacts ; deux producteurs BSP natifs utilisent le culling standard constant, sans nouveau propriétaire ni allocation. CI [push #42523265828](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523265828) et [PR #42523269645](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523269645) **SUCCESS 100/100** chacune. `device-monitor-261108-224813.log` : NEW GAME + LOAD V11 Entrance, caisses/portes/dialogues/ramassages, Malwrath trois triples salves puis mort, secret, HUB, deux retours menu, deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, `largest8=86004`, `shapeData/mediaTexels=NULL`, aucun panic/WDT. **PASS ciblé A** ; pas de gain net heap ou de parité pixel-perfect mesurés. **Suite sur la même PR #268 autorisée ; aucune fusion demandée.** [Rapport matériel A](MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md).

---

## PR #266-C — Retrait définitif du miroir Render_t::numLines ESP32 : PASS matériel (8 novembre 2026)

Code C `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a` testé sur le classic CYD ; `Render_t 148→144 B` mesurés, `numLines` déplacé vers `FirstFrameWork.diagnosticLineIndex` transitoire pour conserver les diagnostics du BSP mural, oracle desktop intact. [CI push #42441414866](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441414866) et [PR #42441419274](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441419274) **SUCCESS 99/99**. Le log `device-monitor-261108-210342.log` montre START/LOAD V11 Entrance, dialogues, caisses et ramassages, porte et animation, Malwrath 2 triples salves puis mort, secret, 2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, retour menu exact sans panic/WDT, invariants `shapeData/mediaTexels=NULL`. [Rapport C](MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md). Accord utilisateur pour fusion après PASS et CI ; code C figé, doc-only post-test.

---

## PR #266-B — Render_t n'héberge plus les compteurs de parcours BSP (PASS CYD, 8 novembre 2026)

Le jalon B, code `9899d2af07429dd00923cc73a3cf6ce604a29002`, retire `Render_t::lineCount` et `Render_t::nodeCount` des trois firmwares ESP32 (**156→148 B** mesurés). Desktop/oracle conservent l'ABI ; le décompte d'échec BSP garde `FirstFrameWork.nodesTraversed` sur heap temporaire, `state->nodes` existe toujours dans le culler, et les inventaires `EspMapRuntime` restent inchangés. Les deux CI GitHub push/PR **#42440393287 / #42440396940 SUCCESS**, 99 étapes sur le push.

Test réel normal `device-monitor-261108-040005.log` : START Entrance, portes, dialogues, caisses, CROSS, Malwrath et projectiles/impacts puis LOAD V11 slot02 Sector 1 depuis le HUB ; PAK 241, deux retours menu, trois resets résidents `empty=1`, trois réserves `HEADROOM_OK`, `largest8=86004`, invariants `shapeData/mediaTexels=NULL`, aucune trace panic/WDT. **PASS B**, pas de mesure A/B heap nette ni endurance. Voir [rapport matériel PR266-B](MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md). Code B figé ; nouveau C sur la même branche à tester séparément, aucune fusion `main`.

---

## PR #266 — projection géométrique native sans demi-largeur persistante : PASS CYD (8 novembre 2026)

La branche [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266) a figé le code fonctionnel au SHA `03bd64d70fa20104c80eed29cdecdbeb98361bea`. `Render_t` ESP32 passe de **160 à 156 octets** en supprimant `fracHalfScreenWidth` de l'objet natif, conservé en desktop/oracle. La primitive pure `EspNativeRenderGeometry_fracHalfScreenWidth(width)` reconstruit l'exacte demi-largeur 16.16 avec biais d'un demi-pixel aux **12 points de lecture** BSP, première frame et sprites. Aucun nouveau framebuffer, allocation ou changement d'entrée/gameplay ; builds normal, bringup et trace, tests différentiels et host : **CI push #42438971302 et PR #42438975212 SUCCESS (99 étapes chacun)**.

Test sur le vrai CYD `device-monitor-261108-033922.log` avec acceptation « niquel ! » : boot `Render=156`, entrée et LOAD V11 Entrance, deux ouvertures/fermetures de porte, dialogues 8→19, HUD/HUB exact, Malwrath (3 salves + impacts), automap, pickups, deux retours menu libérant l'état résident, `shapeData/mediaTexels=NULL`, deux `HEADROOM_OK`, `largest8=86004`, aucune trace panic/WDT. Ce test ne démontre pas un gain de heap A/B ou une parité pixel-perfect exhaustive. [Rapport complet #266](MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md). **Les modifications post-test sont uniquement documentaires ; fusion main réservée à l'utilisateur.**

---

## PR #260 — frontière de présentation HUB et retrait du Render desktop : PASS CYD (8 novembre 2026)

La PR #260 conserve seulement `Render_t=160` octets côté ESP32 au lieu de 184 initialement, avec `viewAngle/spanMode`, compteurs de raster et coordonnées desktop retirés des propriétaires natifs et maintenus dans l'oracle desktop. Le monde continue de lire `EspPlayerViewState`. Les expirations de douleur et les autres effets du monde n'ont plus droit de redessiner sous la grille d'armes. Plus important, `EspNativeGameplayActionEngine_present()` emprunte directement le physical-present quand `EspNativeGameplayHub_isActive()`, avant `decoratePlayerImpact` et les autres décorateurs. La fermeture HUB reste un redraw complet et l'expiration de douleur est reprise ensuite. Pas de deuxième framebuffer, de nouvelle ressource PAK ni de changement d'input/monstres.

**Preuve :** correctif code `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`, CI push [#42436230988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436230988) + PR [#42436234682](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436234682) SUCCESS (98 étapes chacune). Essai réel sur le CYD avec Malwrath, grille pendant `PLAYERPAINFX FIRST-PRESENT`, aucune `PLAYERIMPACT` insérée entre `HUBWGRID FRAME` et `HUB FRAME`, deux sorties exactes `exactHud=yes exactBottom=yes`, `heap8=109740 largest8=86004`, `HEADROOM_OK`, retour menu propre. Validation utilisateur « Impeccable tu vas pouvoir merger ces belles modifs ». Rapport détaillé : [`MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md`](MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md).

---

## PR #262 — LOAD GAME : page en bas, titre sobre et dégradés — PASS visuel (8 novembre 2026)

La version finale de [PR #262](https://github.com/Kharn27/DoomRPG-RE/pull/262), code `603de6c884f92c43c36a49050a749751e6972895`, est créée sur `main=a6b151709ee3a083d163b231b090779fbf0231f2` (#259 déjà fusionnée). Sur **MENU_MAIN → LOAD GAME** uniquement, `LOAD GAME` est un vrai titre non cliquable, sans les six hachures latérales du stencil partagé ; un rail bas discret demeure à y27. Le titre et le bouton `BACK` sont rendus avec `EspMainMenuSkin_paintText` : neuf lignes de dégradé propre aux thèmes CLASSIC, INFERNO rose pâle→bronze→rouge, PHOSPHORE. La pagination mini `1/2`/`2/2` est sous les touches UP/DOWN, à x137/y106..110 ; l'emplacement des deux touches et les cinq slots ne changent pas. BACK occupe x34..111/y102..118, châssis métallique partagé, hitbox identique au rectangle dessiné ; aucun autre touch owner n'est modifié.

CI [push #42432149865](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42432149865) / [PR #42432153299](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42432153299) **SUCCESS** (tests hôte réel painter : neuf lignes RGB565 sur les trois thèmes, géométrie/non-overlap, guards, non-régression du HUB ; firmware normal et diagnostics). **Retour utilisateur après la demande de flash du firmware normal : « OK ca me va tu va pouvoir merger. »** → PASS visuel déclaré et autorisation explicite de fusion. Aucun nouveau fichier Serial de cette dernière candidate n'est fourni, donc ne pas déduire de métriques heap, timing ou tests exhaustifs. Après cette validation, ne modifier que la documentation ; recontrôler CI et merge #262.

---

## PR #259 — flèches industrielles LOAD GAME / HUB : PASS visuel (8 novembre 2026)

Le painter natif `EspMainMenuSkin_paintNavKey` remplace uniquement les anciens fonds plats des commandes de page **UP/DOWN** de LOAD GAME et du sélecteur SAVE/LOAD du HUB par la plaque métallique symétrique existante. Les quatre rectangles 39×29/30 et leurs hitboxes originales, le chevron de 2 px, les règles disabled/enabled, les pages 1–5/6–10 et la sélection/confirmation des sauvegardes sont inchangés. Les couleurs s'appuient sur l'état thématique CLASSIC/INFERNO/PHOSPHORE ; le nouveau rose INFERNO des glyphes et le remplissage rouge de LOADING restent intacts. Les rapports et titres non cliquables ne sont pas repeints.

**Code figé testé** `9c78065fbcfcb1994bce571f3b4181614a28f4b0` sur [PR #259](https://github.com/Kharn27/DoomRPG-RE/pull/259) après mise à jour avec le `main` issu de #256. CI [push #42429844894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429844894) et [PR #42429849036](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429849036) SUCCESS : tests hôte + trois firmwares. Retour utilisateur après invitation à tester `esp32-cyd` : **« Impecc, tu vas pouvoir merger »**, donc **PASS visuel déclaré par le testeur et demande explicite de fusion**. Aucun nouveau Serial ni mesure RAM/latence fourni : validation délibérément limitée au rendu et à l'acceptation du testeur. Commits après essai exclusivement documentaires, vérification CI puis merge #259 autorisé.

---

## PR #259 — industrial skin : symétrie haut/bas, approbation visuelle CYD (8 novembre 2026)

Les trois thèmes conservent la trame métallique, les touches et les pixels fonctionnels de leurs écrans respectifs. Le seul changement du painter `EspMainMenuSkin_paintPlate` est de rendre le bas des plaques équivalent au haut : même hauteur de biseau/acier/gorge, coins toujours tronqués et paire de reflets sur les boulons inférieurs ; le relief latéral reste distinct. Six formats de plaque, trois états et trois thèmes sont contrôlés par miroir pixel à pixel et gardes d'écriture. Le texte, les pochoirs non cliquables YOU DIED / LEVEL UP / MISSION COMPLETE et la jauge rouge INFERNO restent inchangés.

**Code fonctionnel gelé** : `3a664b606053cdc9d03a347f59eff1e09b8672e5` dans [PR #259](https://github.com/Kharn27/DoomRPG-RE/pull/259), construite sur `main=63ab8f88591050b3e0f3554bf2b740f9f290aea0`. CI [push #42426992143](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42426992143) / [PR #42426996954](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42426996954) SUCCESS, dont `esp32-cyd` normal, bringup et trace. Retour visuel de l'utilisateur après flash demandé : **« Impec ;) »**. PASS visuel rapporté, **sans nouveau Serial ni mesure RAM/performance vérifiable** ; ne pas extrapoler aux scénarios non testés. Suite : documentation seulement, CI finale, PR merge-ready, fusion par l'utilisateur exclusivement.

---
## PR #260-B — retrait des compteurs de raster desktop, validé sur CYD (8 novembre 2026)

`Render_t::lineRasterCount` et `Render_t::nodeRasterCount` sont absents de l'ABI ESP32 normal/bringup/trace, mais conservés côté desktop/oracle. Les trois propriétaires de rendu ont cessé de les sauvegarder, restaurer ou incrémenter. `Render_t` **176→168 B**, aucune refonte de projection. Code testé `b323fee6213f7195370a66bd68ebbd591df0e593`, [CI #42430844225](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42430844225) SUCCESS. Capture `device-monitor-261108-014743.log` : premières frames et setup identiques, START et LOAD, portes/dialogues/caisse/HUD/HUB, ripostes Malwrath et impacts, deux fermetures HUB exactes, deux EXIT sans échec, `HEADROOM_OK`, PSRAM zéro, `shapeData/mediaTexels==NULL`. **Ce PASS n'autorise pas de déduire la parité pixel-perfect ou un gain de heap mesuré**. Poursuite sur la même PR explicitement demandée, mais nouveau commit de code = nouveau gate matériel. [Rapport #260-B](MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md).

---

## PR #260 — géométrie viewport : origine possédée par ESP32 (8 novembre 2026)

Sur `agent/esp32-render-retire-desktop-screen-origin` (code `995ff6aead71dbf9fd441494e37fbe1c9c591675`), suppression côté firmware de `Render_t::screenX/Y`, conservés pour desktop et oracle géométrique. Les offsets de raster du BSP, de la première frame, des sprites, du compositeur, de l'arme et des diagnostics viennent de `DOOMRPG_VIEWPORT_X=0`, `DOOMRPG_VIEWPORT_Y=20` dans `platform_video_config.h`; le message de setup lit directement `SDL_Rect.x/y`. `Render_t` **184 → 176 B**, sans nouvelle allocation/cache ni changement intentionnel des images, du PAK ou du RNG.

CI code [#42429005622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429005622) **SUCCESS** ; log physique `device-monitor-261108-012736.log` : `[RENDERCORE] INIT bytes=176`, setup `160x80@0,20`, première frame Entrance `71ca7465`, START neuf et LOAD V11 slot04, rendu murs/sprites/arme, Malwrath et impacts, portes, HUD/HUB, deux sorties sans fuite visible, `HEADROOM_OK` et `shapeData/mediaTexels=NULL`. **Validation fonctionnelle, pas parité visuelle absolue** ; aucun SHA embarqué dans la capture, aucune mesure heap A/B attribuable aux seuls huit octets. Code gelé au SHA testé ; clôture docs-only. [Rapport matériel #260](MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md).

---

## PR #256 — clôture impacts du joueur : accepté avec écarts de fidélité (8 novembre 2026)

Sur `agent/esp32-desktop-player-pain-visual-parity`, code final `2cc11cfe50eeedc95aef81164f06eb1051e6a13c` ; CI [#42421101696](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42421101696) SUCCESS. L'utilisateur a observé le système de dégâts combiné sur classic CYD, confirmé « Ca marche bien » puis demandé explicitement le merge. Aucun log Serial récent et exhaustif du dernier SHA ne permet de déclarer toutes les correspondances ennemis/bitshapes conformes au J2ME.

Le moteur conserve **un seul effet DAMAGE visible** : contour rouge, indication de provenance, visage blessé, arme teintée, shake et impact original décodé à partir du PAK ; démarrage simultané au premier `Esp32PlatformVideo_present()` réussi après commit, puis 500 ms visibles. La correction finale rend l'impact Malwrath 184 avec la **somme additive RGB565 `Render_SpanMode7`** et garde les morsures/griffures 188/189/190 en mode 0. Tests hôte vérifiant masque, clipping, rollback, cadence, synchronisation et équation RGB565. La peinture de l'impact centrée est **une adaptation ESP32 améliorée** : le desktop alloue son animation à des coordonnées du monde ; allocation logique et visibilité dans la vue d'origine ne sont pas équivalentes.

**Dette visuelle reportée volontairement** : un Malwrath ne montre pas nécessairement d'impact central dans la vidéo du jeu original ; certains coups de chien/Cerberus affichent un sprite que l'utilisateur interprète comme une morsure de Pinky plutôt que comme une griffure. Le code de référence établit `monsterAttacks[subtype=1]={12,13}` et `monsterAttacks[subtype=5]={13,12}` : ils **partagent** les attaques génériques et leurs bitshapes. Le prochain audit doit comparer les véritables assets 188/189, le type d'attaque alternatif choisi et les positions 3D, **pas remplacer une icône à l'aveugle**. Séparer au besoin la politique `enhanced-center` de `original-world`, sans casser la lease présentée ni réintroduire `shapeData`/`mediaTexels` ou le ZIP runtime.

## PR #256 — blessure joueur : horloge d'affichage corrigée, visage confirmé sur CYD (7 novembre 2026)

La [PR #256](https://github.com/Kharn27/DoomRPG-RE/pull/256) implémente des couches visuelles natives inspirées de `Player_painEvent`, `Hud_drawEffects`, `DoomCanvas_startShake` et des assets PAK : visage `l.bmp` orienté selon l'attaque, palette arme teintée, flèche `n.bmp` selon l'angle, contour rouge 2 px et tremblement borné du viewport 160×80, sur une seule trame RGB565. Une lease de présentation réversible démarre son délai de **500 ms après la première véritable présentation LCD réussie**, et non pendant la riposte/animation des monstres. Aucun nouveau framebuffer ni appel à l'ancienne RNG gameplay ; les routes incompatibles restent fail-closed.

**Vérification matériel ciblée** : code testé `c44dac3e4d0bf5bc69929a4741314b6dead7bbae`, [CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42388050871) hôte + trois profils firmware. Dans `device-monitor-261107-182517.log` (623 lignes), LOAD V11 slot04, trois coups non létaux reçus du Malwrath (dont un critique), `[PLAYERPAINFX] FIRST-PRESENT` 3× (`hiddenMs=200,203,202`, `visibleWindowMs=500`), `[PLAYERPAINFX] EXPIRE` 3×, `[VIEWFLASH]` sans perte de cohérence, `heap8=109772` / `largest8=86004` stable. L'utilisateur confirme explicitement le visage blessé désormais visible. **Ce PASS est celui du visage et de la synchronisation avec la présentation**, pas une mesure photographique des pixels de la teinte/du shake ni une démonstration de tous les types de coups.

Pour un contrôle ciblé sur la carte, flasher le profil normal `esp32-cyd`, charger Entrance (par exemple une sauvegarde V11), subir un coup non létal et constater le changement de visage **après l'animation de l'ennemi**, puis son retour à la normale. Dans Serial, chercher l'ordre `[MONSTERATKVIS] COMPLETE → [MONSTERRETAL] COMMIT → [PLAYERPAINFX] FIRST-PRESENT → [VIEWFLASH] PAINT → [PLAYERPAINFX] EXPIRE`. `FIRST-PRESENT` doit apparaître **une seule fois par commit**. Absence de `[PLAYERPAINFX] FIRST-PRESENT` ou expiration avant la première vraie publication LCD : régression. Ne pas confondre le contour rouge antérieur avec la nouvelle face `l.bmp`.

**Limites restantes** : mort/absorption du familier (sang à 15 particules, cadavres 20/21/22 avec sauvegarde V11), giblets `gibs_24.bmp` et autres familles d'attaque sont couverts par des tests hôte mais **non attestés matériellement** dans cette session ; aucune preuve de son audible (intention audio native en backend silencieux). Il faut conserver ces limites dans le statut de PR. Le code testé est gelé après le PASS ciblé, commits suivants documentaires uniquement ; le merge relève de l'utilisateur.

---

## PR #257 — retour HUB : baseline du HUD corrigée, validée sur classic CYD (7 novembre 2026)

[PR #257](https://github.com/Kharn27/DoomRPG-RE/pull/257) succède au merge #253 sur `main=70da56596a3828545b30da497b10754b606e05fc`. **SHA du code testé : `c0ef902fbe774b96a5cccab92114325a27669087`**, [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42363410335) / [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42363456856) **SUCCESS**. La baseline du HUD inférieur utilisée par le HUB est désormais capturée après un repaint canonique du HUD depuis le PlayerState courant ; ce repaint a lieu une fois à chaque ouverture, sans seconde copie framebuffer. Les gardes de fermeture et de double-repaint pour mutations restent stricts. Une régression hôte compile les vraies fonctions d'ouverture/capture, vérifie le stale-vers-canonique et plusieurs chemins de refus.

Dans l'extrait de Serial matériel fourni après flash, `BASELINE-PRIME` apparaît effectivement pour des HUD inférieurs précédemment périmés. Les **5 fermetures visibles n=2 à n=6** rapportent toutes `exactBottom=yes` et `menuUnderlayRestore=exact`. Les deux fermetures navigatoires sans mutation sont `exactHud=yes`, et les changements d'arme/medkit sont `exactHud=topbar-pending` (recomposition supérieure différée normale). Aucune récupération `HUB-RECOVER status=NOT_READY` dans cet extrait : la dette relevée dans #253 est **résolue sur les scénarios de régression testés**. La session continue (portes, déplacements, tour de monstre), la RAM reste stable `heap8=111276`, `largest8=86004`. Les lignes `BOUNDARY-INLINE` ne sont pas liées à ce correctif dans cette preuve.

**Limites de preuve :** extrait plutôt que log intégral, pas de chronométrage comparatif de l'ouverture du HUB, pas de mesure pixel physique TFT, ni d'invariants `shapeData/mediaTexels` explicitement journalisés ici. Ne pas élargir à tous les niveaux et ne pas effacer le fait historique du bug sur #253. Après PASS, commits de documentation seulement, CI finale et merge à la charge de l'utilisateur. [Rapport matériel détaillé](MILESTONE_PR257_HUB_HUD_EXACT_BASELINE_CYD_PASS.md).

---

## PR #253 — interface industrielle : essai CYD normal et limites (7 novembre 2026)

La composition `agent/esp32-death-menu-industrial-actions` est validée **fonctionnellement sur les parcours observés** au SHA `712348dbced422cbf2497e45876f7db8ee6e89f1` ; CI push/PR SUCCESS. La capture réelle `device-monitor-261107-010724.log` montre : choix THÈME V3 par deux taps (`1→2→0` avec SAVE SD et retour VIDEO), décès Malwrath → menu de mort → **RETRY** de la carte Entrance depuis le PAK, HUB avec onglets INV/STAT/SYS dans la barre supérieure, notebook/items/STATUS, LOAD V11 via SYSTEM, reprise gameplay, et statistiques Entrance→Junction. Pas de PANIC/WDT, 0 PSRAM, `shapeData/mediaTexels=0x0`, marges RAM `HEADROOM_OK`. L'utilisateur confirme « ça marche niquel on va pouvoir merger ».

**Limite importante :** deux fermetures du HUB échouent au contrôle de restitution HUD `exactBottom=NO`, suivies du chemin fail-closed `HUB-RECOVER status=NOT_READY` puis reprise du monde. Ce n'est pas un crash, mais **pas de preuve d'intégrité pixel-exact du HUD pour ces fermetures**. La capture ne teste pas LOAD/JUNCTION/MAIN *depuis le menu de mort*, ni reboot après changement PHOSPHORE, ni LOADING sous PHOSPHORE. Les tests host ne remplacent pas cette preuve. Maintenir ce diagnostic visible à l'occasion de la fusion ; gel du code testé et commits post-test documentaires uniquement.

[Rapport matériel détaillé PR #253](MILESTONE_PR253_DEATH_MENU_THEMES_HUB_CYD_PASS.md) · [PR #253](https://github.com/Kharn27/DoomRPG-RE/pull/253) · [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42315451726) · [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42315456256).

---

### Historique : premier PASS graphique de #253

## PR #253 — menu de mort : validation graphique uniquement (5 novembre 2026)

Sur [PR #253](https://github.com/Kharn27/DoomRPG-RE/pull/253), commit visuel `5e695b8ed0946bea0876919196d697cfb5b208a7`, le vrai CYD présente le bandeau non interactif de type signalétique de danger « YOU DIED / MISSION FAILED » assorti aux quatre plaques industrielles du menu. L'utilisateur accepte explicitement cette variante (« je prends, on va pouvoir merger »). [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42102571837) et [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42102585194) SUCCESS, tests hôte et firmwares trois profils. Aucune nouvelle capture Serial dans ce retour : **PASS visuel ciblé**, pas PASS de gameplay.

**Log matériel complémentaire** `device-monitor-261106-000342.log` : firmware au SHA `5e695b8`, START→Entrance, EXIT, LOAD V11 slot06→Entrance, transitions Entrance→Junction puis Junction→level01, enfin EXIT. Quatre sessions `ENGINESESSION READY`, quatre `DEATHROUTE ENTRY` enregistrant un snapshot joueur de session, `RESIDENTRESET empty=1`, réserve `HEADROOM_OK` et retour au menu sans reset/panic. **Aucun décès ni action du menu de mort dans cette trace** : l'essai confirme des chemins de navigation et de transition, pas RETRY/JUNCTION ni le dispatcher de mort.

Les quatre actions sont implémentées mais **RETRY/JUNCTION non prouvés matériellement**, et le snapshot joueur ne garantit pas encore l'état historique strict avant l'entrée du secteur. Le test graphique n'autorise donc ni déclaration de merge-ready de l'intégralité de #253, ni écriture implicite de sauvegarde ni merge automatique. #253 reste en Draft, empilée sur #251. Détails et limites dans [PORTING_STATUS.md](PORTING_STATUS.md).

---

## Présentation industrielle du chargement — PR #251, PASS visuel ciblé

`EspNativeTransitionPresentation_beginLoading` et `presentOverall` repeignent le fond `c.bmp`, le cadre du titre et la jauge sur le framebuffer logique 160×120 RGB565 sans allocation/cache supplémentaire. Le peintre commun aux boutons du menu dessine `LOADING` x=16..143/y=26..69 (titre jaune, texte `ENTERING` et nom de secteur) et le châssis de jauge x=16..143/y=82..99. La piste est x=20..139/y=88..93 : **120 pixels remplissables**, bordure encastrée d'un pixel. À 100 %, le remplissage couvre toute la piste, sans les deux anciennes cavités noires de 6 pixels observées sur la photo du vrai CYD. Le firmware ne modifie ni l'algorithme de progression, ni le gameplay, ni le tactile, ni les quatre boutons industriels.

[PR #251](https://github.com/Kharn27/DoomRPG-RE/pull/251), code testé initial `08980f1d900e5fddfa4408ca2fd9c13ecb910a91`, rebase fonctionnel équivalent pour ce painter `36eb77cb05a87f03768bcd64db0742ff3f974be8`. CI du code initial [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41935248998) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41935257588) SUCCESS. Le retour final de l'utilisateur approuve le visuel et le merge (« Ok pour moi on peut merger je pense »). **Limite : validation visuelle, non preuve Serial**, et le firmware combiné avec le nouveau `main` a sa propre CI ; test matériel post-rebase non fourni. Pour régression, flasher `esp32-cyd` normal, vérifier la jauge de 0 à 100 % sans blocs noirs latéraux lors de START et LOAD, puis la continuité de la session.

---

## PR #249 — CHANGEMAP natif, statistiques exclusives, progression V11 (4 novembre 2026)

**PASS matériel ciblé / préparation du merge utilisateur.** Sur la [PR #249](https://github.com/Kharn27/DoomRPG-RE/pull/249) (`agent/esp32-level-exit-completion-commit`), le code testé est **`140ea3f1e319d005f251524f90e310f23579aa06`**, rebasé sur `main=c7921728439762ab0506344d90358063e24eb4e6`. Les CI code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41928613987) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41928624314) sont **SUCCESS** pour les tests hôtes et les firmwares normal, bringup et trace.

La frontière réelle n'est pas un moteur de transition universel : uniquement les événements SELECT éligibles `EV_SAVEGAME(27)`, `EV_CHANGEMAP(2)`, éventuellement suivis d'au plus huit commandes natives de porte. Le cible BSP est préflightée depuis le PAK ; un `showStats=1` présente **MISSION COMPLETE** sans libérer la carte source, attend explicitement un tap, puis fait le préflight spawn, la commutation vérifiée du backing flash, la reconfiguration de la session cible et enfin la **publication de la complétion du niveau SOURCE** dans `EspNativeGameplayPlayerState` (suffixe V11), jamais lors du dessin des statistiques. Pendant `WAIT_STATS`, le present gate interdit la publication de frames world et le service resident n'exécute plus ambient/feedback/input source ; le peintre de stats publie directement son écran entier. La présentation du chargement garde son propriétaire existant. La suppression de `SPRITEORDER/SPRITEPHASE/SPRITEFLASH` du profil **normal INFO** retire l'instrumentation des seize premiers rendus, **pas** le travail réel de rendu ; les deux firmwares diagnostiques conservent ces mesures.

**Essai vrai classic CYD, `esp32-cyd` normal** : fichier `device-monitor-261104-235317.log` (417 lignes), LOAD V11 slot06 dans Entrance, mouvement puis sortie par la porte459 vers Junction. La trace montre dans l'ordre `DOOR-COMPLETE`, `LEVELSTATS PRESENT frame=d8b6a110`, `STATS-PRESENTATION`, `STATS-ACK`, `SPAWN-PREFLIGHT targetMap=9 tile=943`, `COMMIT targetMap=9`, un seul `LEVELCOMPLETION MARK bit=1`, `LEVEL-EXIT commit=applied`, `SESSION`, `ENGINESESSION READY map=9`. Après le nouveau test, l'utilisateur approuve la préparation du merge (« On devrait pouvoir merger »), sans rapporter de nouveau glitch. Le Serial prouve l'ordre et l'absence de nouvelle publication world observée, non la fidélité pixel par pixel de l'écran physique.

Invariants : `shapeData/mediaTexels=NULL`, 4 MB flash, 0 PSRAM, PAK 241 entrées, arènes Entrance `14095/c3882516` et Junction `8867/bc432a0f`, `HEADROOM_OK`, heap8 Junction `121736` et largest8 `86004`. **Non testés dans ce log** : nouveau START, SAVE neuf puis LOAD depuis Junction, tous les BSP/CHANGEMAP, Malwrath/slot04, orientation INVERSE, audio, endurance, rollback complet après bascule destructive. Ne jamais étendre ce PASS à ces chemins sans preuve. Le code est gelé ; la clôture #249 consiste uniquement en documentation/CI, puis Ready for review, **sans merge automatique**.

Détails de recovery et derniers SHA : [PORTING_STATUS.md](PORTING_STATUS.md).

---

## PR #248 — ORIENTATION NORMAL / INVERSE : PASS hardware ciblé (3 novembre 2026)

Le classic CYD peut être tenu dans les deux sens en gardant la géométrie **160×120 RGB565** et les hitboxes existantes : **Options → ORIENTATION → NORMAL / INVERSE**. NORMAL est la rotation TFT `1` historique, INVERSE la rotation TFT `3` (180°) ; la préférence est sauvegardée dans `/DoomRPG-ESP32.cfg`. Le XPT2046 est corrigé en amont, sans transformation dans le gameplay. Une ancienne configuration v1 valide garde sa luminosité et démarre en NORMAL ; le codec natif v2 reste **12 B** avec checksum, fichier temporaire, backup et relecture vérifiée.

Code candidat gelé `c2e4340acc5fd6aed071afe66dab835595beddf3`, même [PR #248](https://github.com/Kharn27/DoomRPG-RE/pull/248), branche unique `agent/esp32-native-display-orientation`. CI code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545911114) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545920057) **SUCCESS 78/78** chacune (normal / bringup / trace + hôtes). Sur le firmware **normal** du vrai CYD, l'utilisateur valide la rotation, les bonnes zones tactiles dans START/LOAD/dialogues/HUB/combat et la persistance au reboot : `[ORIENTATION] ... rotation=3 physical=320x240`, `[NATIVECONFIG] ... version=2 brightness=100 orientation=INVERSE`. START/EXIT, LOAD V11 slot04/EXIT et caisse piégée sont observés ; deux `RESIDENTRESET empty=1` et `HEADROOM_OK`, aucun crash signalé. Le retour vers NORMAL et la migration v1 sont vérifiés en tests hôte, pas matériellement documentés séparément dans ces extraits. Le son reste différé.

**Ne pas modifier le gameplay ou le renderer pour l'orientation.** Seul `PlatformVideo` possède `setRotation`, seul `PlatformInput` convertit les samples XPT2046 après calibration. Aucun second framebuffer ; `shapeData/mediaTexels` restent NULL. Code post-PASS gelé, clôture uniquement documentaire, puis CI de clôture et review-ready sur la même PR, **sans merge par l'agent**. Détails, chiffres et limites : [MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md](MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md).

---

## #246 — C PASS hardware ; trois retraits Render prêts au merge (3 novembre 2026)

Même `agent/esp32-render-retire-legacy-map-header` / PR #246 : A puis B et maintenant **C PASS CYD normal**, confirmé par log complet utilisateur et retour « Toujours impeccable !!! ». C : Render=**1228 B**, CORE=**2196 B**, 0 PSRAM, heap8 menu/START prime/LOAD prime/EXIT **153264/112984/112172/158108 B** (+24 B vs B), largest8 jeu/menu **86004/110580**, 2 HEADROOM_OK, shapeData/mediaTexels NULL, arène c3882516, first frame 71ca7465. START Intro/Entrance, dialogues 88/89/84/79, portes, pickups, CROSS, Fire Ext + aide et EXIT. LOAD slot04 V11 exact : Malwrath 11→7→3→0 et trois ripostes triples, **pas de drop dans ce tirage**, secret +5 XP, EXIT. **2× RESIDENTRESET released=18008 empty=1**, 2 menus 0f2c9fc3. CI pré-test et pré-clôture : [push 41540821024](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540821024) et [PR 41540830861](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540830861) **SUCCESS 78/78**. Code C gelé ; commit de clôture **docs-only**, CI de ce commit encore à vérifier avant Ready for review. Aucun merge automatique. [Rapport C](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md).

---
## #246C — nouveaux résidus Render desktop retirés, en attente du CYD (2 novembre 2026)

Sur la même PR #246, A et B **PASS matériel** (voir rapports map-header et BSP-counters). B code gelé, documentation PASS c988ff2e0d4d90330a8435d0c7a9f11597ed644e. Code C 272b6c0bb2f764b0938395250dbe865a94f7d730 : \`floorTex\`, \`ceilingTex\`, \`damageBlend\`, \`animFrameTime\` desktop-only ; références natives supprimées du constructeur, ABI desktop préservée, pas d'autre code fonctionnel changé. Fixtures et assertions ajustées 09631ff87a2a07a28808c9194292e7550c295bf0 / 7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b ; CI push 78/78 SUCCESS. Nouveau \`sizeof(Render_t)=1228U\` compilé ; **CORE used 2196 B attendu et heap8/latence inconnus** jusqu'au vrai normal CYD. Aucun effet voulu sur les animations natives, bruit, RNG, géométrie, CROSS, PAK ou save. Nouveau protocole [MILESTONE_POST245_RENDER_RASTER_RESIDUE.md](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md). PR Draft ; pas de merge par l'agent.

---

## #246B PASS CYD / même PR pour la suite (2 novembre 2026)

Retrait B de quatre compteurs BSP desktop (normal/trace ; desktop/bringup préservés) testé **PASS sur vrai CYD normal** : Render=1240 B, CORE=2208 B, heap8 menu/START prime/LOAD prime/EXIT=153240/112960/112148/158084 B (+4 B vs A malgré −16 B de Render), largest8 jeu/menu 86004/110580 B. START intro/Entrance, dialogues/portes/ressources/HUB EXIT ; LOAD slot04 V11 exact, Malwrath322 avec trois ripostes triples, mort/drop/secret et EXIT ; 2 RESIDENTRESET released=18008 empty=1, 2 menus 0f2c9fc3, HEADROOM_OK, shapeData/mediaTexels NULL. L'utilisateur confirme « Visuellement RAS » ; pas de preuve de latence causale. Code B gelé au HEAD pré-test a4dd92552eee3121ab6c8d4277fc89e581fa3dfb ; CI push/PR SUCCESS (78/78). Continuer **sur la même branche et PR #246** en jalons bornés ; PR reste Draft pour le candidat C, merge utilisateur uniquement. [Rapport B](MILESTONE_POST245_RENDER_BSP_COUNTERS.md).

---

## #246 : A validé sur CYD, B compteurs BSP candidat (2 novembre 2026)

Toujours sur la même branche agent/esp32-render-retire-legacy-map-header et PR #246. A testé sur le vrai CYD normal : Render 1256 B, CORE 2224 B, heap8 menu/START/LOAD/EXIT 153236/112956/112144/158080 B, largest8 jeu/menu 86004/110580, PAK241, arène 14095/c3882516, frame 71ca7465, START/EXIT et LOAD slot04 V11 Malwrath/EXIT, deux resets exacts et aucune anomalie matérielle constatée ; utilisateur satisfait. A code 23f57b9758c47990abc1b5df4347ccc6ba0d7daa, CI push et PR SUCCESS.

B candidate source a6d3b621abc61022f70827fca7c5795362c64529 : quatre compteurs du parser BSP desktop exclus du Render_t normal/trace, conservés en desktop/bringup. Les fixtures/fingerprints hôte ont été adaptés sur la même PR ; Render_t=1240 B et CORE=2208 B **prévus**, pas encore confirmés sur CYD. CI finale et log hardware B nécessaires avant PASS, puis clôture docs-only et Ready for review. Merge réservé à l'utilisateur. Voir [le protocole B](MILESTONE_POST245_RENDER_BSP_COUNTERS.md).

---

## Post-#245 — retrait de la copie desktop d'en-tête BSP dans Render_t (candidat, 2 novembre 2026)

Merge #245 vérifié : **main exact `3142432f5b6870c5a8579a5cd293f82e39f0fa8f`** ; nouvelle et unique branche `agent/esp32-render-retire-legacy-map-header` ; code candidat `23f57b9758c47990abc1b5df4347ccc6ba0d7daa`. `Render_t::{mapName[16],mapNameID,loadMapID,introColor,mapSpawnIndex,mapSpawnDir,mapCameraSpawnIndex}` devient desktop/bringup-only. Le reader BSP, la session native et les données de spawn possèdent déjà ces métadonnées ; **aucun changement BSP runtime, gameplay, sprite/CROSS, preview, présentation, RNG, save ou PAK**. `EspNativeEngineRoot_initRender` ne peut plus écrire le slot `mapCameraSpawnIndex` retiré. Garde C ABI et tests hôte renouvelés. **Attendu, non encore mesuré sur CYD : Render_t 1296→1256 B (−40 B) et CORE used 2264→2224 B** ; baseline #245B normal menu/START prime/LOAD prime/EXIT `153196/112916/112104/158040` heap8, largest8 jeu/menu `86004/110580`. Source de vérité `ESP32/MILESTONE_POST245_RENDER_MAP_HEADER.md`. CI + test utilisateur firmware normal `esp32-cyd` requis avant PASS ; une PR Draft, merge exclusivement utilisateur.

---

## PR #245B — trois slots Render desktop supplémentaires retirés, PASS vrai CYD (2 novembre 2026)

Même branche `agent/esp32-render-world-pointers-post244`, même PR #245, nouveau code `4f81d31665e671283181147a34c00ff13b2602a2`. CI logicielle [push #41371923424](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371923424) et [PR #41371928441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371928441) **SUCCESS 78/78 chacune**. Les pointeurs de liste visible `viewSprites` et les comptes desktop `numSprites/numTileEvents` sont exclus du layout ESP32 normal/trace ; ABI desktop/bringup et tous les compteurs raster actifs sont préservés. Pas de retouche de la boucle sprite #244A/B ni de l'input.

Log matériel normal `device-monitor-261102-022338.log` (1519 lignes), ressenti utilisateur **« Nervosité inchangée pour moi pour l'instant »**. `Render=1296`, `CORE used=2264`, PSRAM zéro, `shapeData/mediaTexels=NULL`, **+12 B** heap8 vs A à chaque frontière menu/START/LOAD/EXIT, largest8 **86004/110580** et `HEADROOM_OK` deux fois. START : Intro/Entrance `c3882516/71ca7465`, caisses, 7 pickups et flash pulsé, dialogues 88/89/79/**60** avec modification de topologie, porte275 et sortie. LOAD slot04 : état exact des monstres/topologie/positions/activation, Malwrath 11→7→3→0, **trois attaques triples projectile204** drainées avant mutation joueur, drop/Flak Jacket/secret +5XP puis EXIT. **103** témoins CROSS `copies=4 accounting=1`, **2** teardown `released=18008 empty=1`, **2** menus `0f2c9fc3`, pas de panic/WDT, `saveWrite=no`. 3 `NATIVEFRAME BOUNDARY-INLINE` et offset projectile x préexistants. Médians : scan **3016,5 µs**, MOVE **85979,5 µs** ; combat moyen **94997,8 µs**, sans protocole A/B causal.

**PASS hardware ciblé code B / code gelé / clôture docs-only puis CI post-doc / PR #245 review-ready à rendre après CI / merge utilisateur uniquement.** Rapport détaillé `ESP32/MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md`.

---

## PR #245 — six pointeurs de monde Render retirés, PASS réel classic CYD (2 novembre 2026)

Après merge #244, `main=2ec2353ddcbc83203a3012d854d25a7c2b6f539f`, branche `agent/esp32-render-world-pointers-post244`, code `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`. Les six pointeurs BSP/world desktop restent seulement dans l'ABI desktop et bringup, sans changer l'admission BSP et la mutualisation CROSS #244. CI code : [push #41367931341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367931341) et [PR #41367989410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367989410), 78/78 SUCCESS chacune.

Firmware normal vrai CYD `device-monitor-261102-014011.log` (1457 lignes), retour **« Le jeu est toujours impeccable pour moi :) »**. Boot `Render=1308`, `CORE used=2276`, PSRAM 0, `shapeData/mediaTexels=NULL`; heap8 +24 B aux frontières menu/START/LOAD/EXIT vs #244B, largest8 stable, 2 `HEADROOM_OK`. START/Entrance intro, caisses/pickups, dialogues/porte275/HUB/EXIT et LOAD slot04 Malwrath 11→7→3→0, trois ripostes triples projectile204 correctement drainées, drop/secret +5XP/EXIT. 101 traces CROSS `copies=4 accounting=1` ; 2 resets `released=18008 empty=1`, 2 menus `0f2c9fc3`, aucun panic/WDT. Timings MOVE et combat proches de #244B sans comparaison A/B strictement contrôlée ; utilisateur confirme ressenti impeccable. `BOUNDARY-INLINE` et positions x projectile décalées restent préexistantes. Le log ne teste pas toute l'automap/event60 ni l'audio.

**PASS matériel ciblé, code gelé au SHA ci-dessus, clôture docs-only puis CI post-doc ; PR #245 review-ready et merge exclusivement utilisateur.** Rapport : `ESP32/MILESTONE_POST244_RENDER_WORLD_POINTERS.md`.

## PR #244B — frames CROSS mutualisées, PASS réel classic CYD (2 novembre 2026)

Sur `agent/esp32-sprite-bsp-early-admission`, code B `e211246de7d76d3b47d83508a8588d9687d22cb7`, CI [#41302501979](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41302501979) **78/78 SUCCESS** (test vraie fonction C normal/trace et 3 firmwares). Le renderer charge une seule frame par groupe de quatre billboards CROSS, avec clé animation vérifiée et fail-closed, sans allocation, cache map-wide, changement de pixels prévu, input ou gameplay. Log normal CYD `device-monitor-261102-011654.log` (1651 lignes), retour utilisateur : « Franchement c'était bien nerveux là !! ». 98 témoins CROSS `copies=4 accounting=1`, START Entrance intro/caisses/ressources/événements/portes et EXIT, LOAD slot04 Malwrath deux ripostes triples projectile204, mort/drop/secret +5XP et EXIT. Deux resets `released=18008 empty=1`, deux menus `0f2c9fc3`, aucun panic/WDT. Boot `Render=1332`, `CORE used=2300`, PSRAM 0, `shapeData/mediaTexels=NULL`, RAM baseline #244A inchangée. Les 16 premières frames instrumentées précèdent les scènes CROSS : elles ne prouvent pas 4→1 lectures PAK sur hardware ni de gain global de temps ; seuls les appels C dans le test hôte prouvent 4→1 pour le groupe simulé. Timings déplacement médian A 87,721 µs / B 87,670 µs, combat moyen A 96,150 µs / B 96,781 µs, donc prudence sur causalité.

**Statut #244A+B : PASS ciblé / code gelé / post-test docs-only / review-ready, merge réservé à l'utilisateur**. Workflow remis au clair : l'autre PR #243 est **fermée sans merge**, branche et retraits 24B archivés pour un jalon futur depuis le prochain `main` après merge #244. Documentation détaillée : `ESP32/MILESTONE_PR244B_CROSS_FRAME_REUSE.md`.

## PR #244 — accélération BSP native, hardware PASS (1er novembre 2026)

Firmware normal `esp32-cyd` testé sur le vrai classic CYD, log `device-monitor-261101-101936.log`, code `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`, branche `agent/esp32-sprite-bsp-early-admission` depuis main après #241. CI [#41246087961](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246087961) **77/77 PASS**, incluant tests de parité C réel, normal, bringup, trace. Retour utilisateur positif (« Franchement ca marche plutot as mal »). L'admission lit d'abord état visuel/HIDDEN et visibilité de feuille BSP : seuls les sprites admis subissent ensuite les décodages sprite/entity ; tri, FNV, previews read-only, activation/automap, fail-closed, sprites transitoires, PAK et cadence gameplay restent inchangés. Le profil trace conserve ses accès diagnostiques complets.

Sur 16 scans instrumentés, 344 sources / 11 hidden / 333 BSP queries / 7–25 candidats, `SPRITEORDER.scanUs` médiane **3,082 ms** contre **~21,6 ms** pour #243 (~−85,7 % du scan), après une première frame froide à 16,67 ms. Les autres timings d'animation et combat baissent également dans les campagnes observées, sans A/B strict ; pas une preuve que la latence totale du toucher a diminué de 86 %. START intro/Entrance, pickups/clignotement, dialogues/automap/EXIT, puis LOAD slot04 V11, Malwrath triples projectiles deux fois, drop/secret/EXIT validés. Deux `RESIDENTRESET released=18008 empty=1`, deux menus `0f2c9fc3`, `HEADROOM_OK`, zéro PSRAM/crash observé, Render **1332** B, `CORE used=2300`, mémoire baseline #241 inchangée. **#243 indépendant n'est pas inclus** (Render 1308B) et conserve sa réserve UX ; ne pas mélanger les statuts. Code #244 gelé, post-test uniquement docs ; PR prête pour review, merge utilisateur. Voir `MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md`.

# Doom RPG ESP32 — guide de travail

## PR #240 — PASS CYD du retrait des listes texels desktop (31 octobre 2026)

Code testé `c23d8925ab0b56f2752e23f9f6c344341d931f31`, `device-monitor-261031-021905.log` : `sizeof(Render_t)=1332` (−16B vs #239B), `CORE used=2300`, heap8 menu `153160`, LOAD prime `112068`, START prime `112880`, EXIT `158004`, largest8 gameplay `86004`/menu `110580`, `shapeData/mediaTexels=NULL`. Mappings 152/252, payload 8376B. Parcours LOAD/Malwrath triple projectile, drop/secret/EXIT puis START intro/caisse/dialogues/EXIT. Deux resets résident `released=18008 empty=1`, deux menus `0f2c9fc3`, première frame `71ca7465`, PSRAM 0. Statut layout/régression : **PASS ciblé** ; firmware normal `esp32-cyd`. CI push et PR code **SUCCESS** ; commits post-test strictement documentaires.

L'utilisateur a néanmoins identifié un déficit de nervosité perçu dans le combat Malwrath, ainsi qu'un flash blanc fixe pour les pickups. Cette appréciation ne prouve pas de ralentissement causé par −16B. Le jalon feedback/saisie distinct PR #241, empilé sur #240, traite le délai visuel de 120ms comme présentation et fait pulser le flash blanc ; son propre test matériel reste à réaliser. Ne pas considérer ce jalon graphique comme validation de l'audio ni de l'ensemble des familles gameplay.

## PR #239B — PASS matériel des compteurs natifs de mappings (31 octobre 2026)

Après le **jalon A PASS** (Render 1356 B), le code B **`f901938c70338bd782364b78e2e8a7845adbc022`** sur la même branche `agent/esp32-render-retire-legacy-bsp-buffer` réserve `Render_t::textureCnt` et `spriteCnt` au desktop. Attention : ces compteurs étaient **encore utilisés** côté ESP32 ! La première CI a exposé les références, puis `ESP32/src/esp_legacy_config_mappings_startup.c` a été corrigé pour lire les comptes de l'owner natif existant `MappingPlan_t installedPlan`. Assertion compilée `sizeof(Render_t)==1348U`, garde hôte, CI [push #41141371978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141371978) et [PR #41141377102](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141377102) **SUCCESS**.

**Boot réel normal `esp32-cyd`**, `device-monitor-261031-004416.log` : `Render=1348 Game=0 Canvas=44 Total=2152`, `RENDERCORE bytes=1348`, `CORE used=2316`, mappings `textures=152 sprites=252` / payload `8376 B` et `CONFIGMAP READY`, PSRAM 0. Attribution via HEAD local vérifié et reflash ; **le log antérieur `device-monitor-261031-000547.log` affichait encore A (1356) et ne doit pas être compté comme B**.

**Parcours B hardware (1727 lignes)** : LOAD slot04 V11 → porte113, Malwrath322 et trois ripostes triple projectile204 correctement drainées, mort/drop, secret +5XP, EXIT ; START intro/Entrance `FIRST_FRAME 71ca7465`, caisse→Shell Clip, porte275, dialogues88/89/79, longue chaîne event60 avec transitions natives show/hide/unlock, EXIT. Deux reset résident `released=18008 empty=1` et menu `0f2c9fc3` ; journal dialogue libéré, `shapeData/mediaTexels=NULL`, `HEADROOM_OK`, pas de crash/WDT/assertion. **Heap8 vs A :** menu initial 153136→153144, LOAD prime 112044→112052, START prime 112856→112864, START avec journal 110900→110908, EXIT 157980→157988 ; largest8 `86004/110580` constant. Les six `NATIVEFRAME BOUNDARY-INLINE` et x projectile décalés sont préexistants ; les durées de rendu ne démontrent pas de lien causal avec −8 B.

**Conclusion : PASS ciblé A+B, code B gelé, post-test docs-only, merge réservé à l'utilisateur**. Pas de preuve de SAVE neuf, endurance, toutes cartes, pixel parity, audio ou équivalence exacte de chaque frame. Référence détaillée : `MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md`, et pour A : `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---



## PR #239A — PASS matériel après reflash vérifié (30 octobre 2026)

Le code `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f` sur `agent/esp32-render-retire-legacy-bsp-buffer` réserve désormais `Render_t::ioBuffer` et `ioBufferPos` au desktop, sans modifier le reader BSP compact du PAK. La compilation normale `esp32-cyd` impose `_Static_assert(sizeof(Render_t)==1356U)`, et le **boot du vrai CYD** `device-monitor-261030-223628.log` fournit `Engine structs: Render=1356 Game=0 Canvas=44 Total=2160`, `RENDERCORE INIT bytes=1356`, `CORE used=2324`, heap8 menu `153136`. PSRAM zéro ; invariants `shapeData/mediaTexels=NULL`.

Dans `device-monitor-261030-234936.log` (1045 lignes) : reprise LOAD slot04 V11 / Malwrath triple projectile / porte / loot / secret → EXIT, puis START / intro / native frame `71ca7465` / crate / dialogue88 reprise / dialogue89 annulé sans mutation / porte275 → EXIT. **Deux reset résident `empty=1 released=18008`, menu `0f2c9fc3`, heap8 après EXIT `157980`**, aucun crash/WDT. Prime gameplay : LOAD `112044`, START `112856`, largest8 `86004`, HEADROOM_OK. Les anciennes captures `Render=1364` n'étaient pas attribuables à #239 ; elles demeurent des témoins historiques, **ce diagnostic est maintenant résolu**. Validation ciblée, pas une preuve de SAVE neuf, endurance ou pixel parity exhaustive. Code A gelé ; clôture docs-only puis prochain jalon sur la même PR si poursuivi. Lire `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---


## PR #239A — boot matériel non conforme au layout candidat, **ne pas déclarer PASS** (29 octobre 2026)

Sur `agent/esp32-render-retire-legacy-bsp-buffer`, le code candidat `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f` exclut le buffer et le curseur BSP desktop de `Render_t`, avec `sizeof(Render_t)==1356U` vérifié en CI push [#40930116152](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930116152) et PR [#40930129599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930129599) (75/75 étapes chaque). Le journal `device-monitor-261029-231601.log`, sans boot, illustre deux parcours fonctionnels LOAD/EXIT puis START/EXIT, mais **le boot transmis séparément annonce `Render=1364`, `RENDERCORE bytes=1364`, `CORE used=2332`**, valeurs #238B. Le firmware de cette session ne peut donc pas être attesté comme #239. RAM LOAD `112028` et EXIT `157972` identiques à #238B ; ne pas attribuer de gain.

**Reprise** : rester sur `agent/esp32-render-retire-legacy-bsp-buffer`, exécuter depuis `ESP32/` `pio run -e esp32-cyd -t clean`, puis `pio run -e esp32-cyd -t upload`, capturer **le boot complet** depuis le flash. Vérifier `Engine structs: Render=1356` et `[RENDERCORE] INIT ... bytes=1356`; si 1364 persiste, examiner branche Git courante, arbre et `platformio.ini` avant de considérer le test comme valide. Une fois 1356 observé, refaire un test LOAD→EXIT/START→EXIT et envoyer le log. Ne pas modifier le code candidat post-test ni préparer le jalon B tant que l'attribution n'est pas solide. Voir `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---


## PR #238, jalon B — cinq champs opaques Render desktop retirés, PASS CYD (29 octobre 2026)

**Statut :** même branche/PR que le jalon A, sans merge intermédiaire, base `main=0883682baa32ae218a6369c2e43b5689060d10dc` ; **code matériel B attribué à la campagne de flash `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`** (jalon A matériel antérieur `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`). CI code B [push #40791105911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791105911) et [PR #40791111176](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791111176) : **SUCCESS 75/75 chacune**.

`Render_t` CYD ne porte plus `unk0`, `viewZOld`, `unk1`, `unk2`, `unk3`, réservés desktop dans `src/Render.h` ; **1364 B** compilés et `[RENDERCORE] INIT ... bytes=1364` relevés sur le CYD (−12 B vs A), `CORE used=2332`. L'ABI desktop et **le véritable `EspPlayerView.viewZOld` sauvegardé** sont conservés. Le premier échec CI de garde hôte était un faux positif `PlayerView.viewZOld` ; correctif de portée sans changer le gameplay. Aucun changement de renderer, SD/PAK, carte, RNG, sauvegarde, caches, framebuffer ou `PlatformVideo_present()`.

**Fichier de test complet :** `device-monitor-261029-185143.log` (1398 lignes), commence après les premières lignes de boot ; la ligne `Engine structs ... Total=2168` attendue n'a donc **pas été capturée**. LOAD slot04 V11/5604 B, arène `14095/c3882516`, FNV monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, exact restore, cache `MAPFLASH REUSE HIT rebuild=no`. Porte113 quatre frames, Malwrath322 trois coups mort, deux attaques triple-projectile `CLEAR` avant dégâts, drop et pickup, secret+5XP, EXIT. START après EXIT, intro `ade0195d`, première frame `71ca7465`, crate127 et pickups, dialogues événements88/89/79 puis 84 cancel sans reprise, porte275, EXIT. **Deux sorties** `RESIDENTRESET released=18008 empty=1`, `menuFNV=0f2c9fc3`, `saveWrite=no`; `shapeData/mediaTexels=NULL`.

**Mémoire (A→B) :** Render 1376→1364 (−12B), heap8 LOAD 112020→112028 (+8 B libre), menu EXIT 157956→157972 (+16B), START cache 112832→112848 (+16B), START dialog journal 110876→110884 (+8B). Largest8 gameplay 86004, menu 110580 ; `RAMBUDGET HEADROOM_OK`. **Chronométrie probe-on comparable :** LOAD LARGE-WARM sprite 37775→33910 µs et total 84756→81621 µs ; premier MOVE après NEXT_WEAPON 117796→115111 µs. Échantillons ponctuels, pas de causalité d'optimisation établie ; surtout ne pas comparer aux retests silencieux. Observations `BOUNDARY-INLINE` (cinq traces), x projectile loggé avec offset restent préexistantes ; pas de HUB CLOSE sur cette campagne, seulement EXIT. Pas de SAVE neuf, full-map, parité pixel exhaustive ou endurance testée.

**Conclusion :** PASS CYD ciblé, code B gelé au SHA ci-dessus ; seuls commits de clôture documentaires après ce test, vérification du diff et de la CI post-doc avant Ready-for-review. Merge à la main par l'utilisateur. Détails : `MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md`. Pour les futurs tests, `pio device monitor --port /dev/ttyUSB0 --baud 115200 --filter default --filter log2file` permet de joindre un seul journal complet.

---

## PR #238 — timers raster desktop retirés du Render_t CYD, PASS matériel (28 octobre 2026)

**Base :** `main=0883682baa32ae218a6369c2e43b5689060d10dc` ; **SHA du code flashé selon campagne utilisateur :** `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`. [PR #238](https://github.com/Kharn27/DoomRPG-RE/pull/238), CI code [push #40777521640](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777521640) et [PR #40777530334](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777530334), SUCCESS 75/75 chacune. Aucun SHA binaire sérialisé par le firmware.

Trois horodatages de `Render_render()` desktop (`currentFrameTime`, `horizonFrameTime`, `frameTime`) sont maintenant desktop-only sous `#ifndef DOOMRPG_ESP32`. Le champ `animFrameTime`, les compteurs live de parcours BSP/sprites, l'ABI desktop, la géométrie et le raster natif restent inchangés. Garde hôte `native_render_raster_abi_retirement_host.py` : pas de référence aux champs retirés dans les owners ESP32, assertions `Render_t==1376`, desktop toujours présent. Sur vrai CYD normal, boot `Render=1376 Game=0 Canvas=44 Total=2180`, `RENDERCORE INIT bytes=1376`, soit −12 B de structure ; `heap8=112020` en LOAD et `157956` au menu après EXIT, soit **+8 B libres vs #237**, largest8 `86004/110580`. Ne pas confondre taille de structure et delta heap effectif.

**Parcours matériel validé :** LOAD checkpoint V11 slot04/5604 B arène `c3882516`, monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, flash `REUSE HIT rebuild=no` ; porte113, Malwrath322 et deux ripostes projectile204 triple et drainées avant COMMIT, sprite324 draws4→2→0, pickup, secret +5 XP, HUB EXIT. START après EXIT : intro `ade0195d`, FIRST_FRAME Entrance `71ca7465`, caisse127, Armor Shard, dialogue88 reprenant opcode19, porte275, EXIT. Deux `RESIDENTRESET released=18008 empty=1` ; menu `0f2c9fc3`, sans SAVE, `shapeData/mediaTexels=NULL`.

**Cadence comparable avec probes actifs :** #237 LARGE-WARM sprite/total `37736/84599 µs`, premier MOVE `117793 µs` ; #238 `37775/84756 µs`, MOVE `117796 µs`. START premier MOVE `99869 µs`, pas de ralentissement répété détecté dans ce parcours. Les traces de phase s'arrêtent après 16 échantillons ; ne pas mêler aux LOAD retest de #237 sans probes (MOVE ~90 ms). `BOUNDARY-INLINE`, positions x de projectiles offset et `HUB CLOSE exactHud=NO` demeurent des observations préexistantes et non résolues. Aucune preuve de parité pixel exhaustive, de SAVE neuf, de all-maps ou d'endurance. Détails : `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`.

**Captures Serial moins pénibles, sans modifier le firmware validé :** depuis `ESP32/`, utiliser `pio device monitor --port /dev/ttyUSB0 --baud 115200 --filter default --filter log2file` (ou ajouter le filtre `log2file` dans son moniteur PlatformIO). Le filtre intégré sauvegarde un `platformio-device-monitor-*.log` dans le répertoire de travail / dossier de logs selon la version. Flasher d'abord, lancer l'enregistrement, puis faire **toute** la session de test ; joindre **un seul fichier .log** à la conversation, avec au plus une phrase indiquant le parcours et les anomalies visuelles ressenties. Ne plus interrompre le gameplay pour copier-coller des blocs. Référence : https://docs.platformio.org/en/latest/core/userguide/device/cmd_monitor.html.

**Décision : code gelé au SHA ci-dessus, clôture docs-only**, CI post-doc et Ready-for-review après contrôle ; merge réservé à l'utilisateur.

---

## PR #237 — retrait des dix compteurs mémoire desktop du shell Render, PASS CYD (28 octobre 2026)

**Version code hardware `ba1f713c620afc5a79b667da1b290c948125525e`**, [PR #237](https://github.com/Kharn27/DoomRPG-RE/pull/237), `main=b90e9dc8b8cc169ba8440ac80d795ad7f0489f31`. CI code push [#40619473318](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619473318) et PR [#40619478493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619478493) **SUCCESS 75/75 étapes**. Aucun fingerprint embarqué du SHA ; attribution par la procédure de flash.

Les dix compteurs des loaders desktop (`mapMemory`, `stringMem`, `eventMem`, `memory`, `bitShapeMemory`, `lineMem`, `spriteMem`, `nodeMem`, `texelMemory`, `mappingMemory`) ne figurent plus dans `Render_t` ESP32, mais restent dans l'ABI desktop. **`paletteMemory` reste** utilisé par le chargeur palette natif. `Render_t=1388` au boot vrai CYD (−40 B), `Game=0 Canvas=44 Total=2192`, framebuffer 38400 B, PSRAM=0. Cache leaf BSP immutable 2048 B de #236 intact ; pas de changement gameplay/raster/sauvegarde/PAK/`PlatformVideo_present()`.

**Preuves sur le normal `esp32-cyd` :** trois LOAD slot04 V11/5604B et EXIT sans SAVE ; restore exact 30 monstres `beaeaccc`, topo `50e16fe3`, pos `e2a9d90a`, arène `c3882516` ; `MAPFLASH REUSE HIT`, porte113, sprite324 4→2→0 draws, combats/ripostes Malwrath (projectiles drainés avant dégâts), drops, pickups, secret +5XP, HUB. START après EXIT : intro `ade0195d`, première frame Entrance `71ca7465`, dialogues88 et79, porte275, caisse et collectibles. À chaque EXIT : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`. `shapeData/mediaTexels=NULL`. Heap8 gameplay `112012/largest86004`, menu `157948/largest110580` : +40 B libre vs #236 à chaque frontière, stable entre LOADs.

**Performances :** initial LOAD avec traces de sprites : LARGE-WARM `37736 µs` sprites / `84599 µs` total, conforme à #236 instrumenté `37950/85205 µs`. Premier MOVE initial `117793 µs` : alerte vérifiée par **deux retests même firmware et même sauvegarde** après épuisement du quota de 16 échantillons ; LARGE-WARM sprites `19814/19920 µs`, total `56644/56538 µs`, premier MOVE `90042/89920 µs`. Ralentissement non reproductible dans cette configuration ; différence probes actifs/inactifs plausible, non isolée causalement, donc ne jamais mélanger ces métriques en A/B strict. FNV frame warm `6f93d442` et `92d59b31` selon contexte : aucune parité pixel exhaustive revendiquée. Les traces `BOUNDARY-INLINE` / décalage de position projectile sont préexistantes, non réglées.

**Décision : PASS matériel ciblé, code figé au SHA ci-dessus, clôture post-test docs-only**, CI post-doc obligatoire puis PR Ready-for-review ; l'utilisateur fera le merge. Pas de test all-maps, endurance ou SAVE neuf. Voir `MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md`.

---


## PR #236 — cache de feuilles BSP natives, PASS CYD ciblé (28 octobre 2026)

Version matérielle testée : `b21b4c651f517749964fbedec316a8020d2f0a85`, PR [#236](https://github.com/Kharn27/DoomRPG-RE/pull/236), base `main=3635b17fbab573ac67343034c1cdbb8408244623`, normal `esp32-cyd`. CI du code testé : [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609389808) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609395639), **SUCCESS**, 75 étapes chacun. Ce résultat **supplante les avertissements antérieurs « B lente, Draft » ci-dessous**, conservés seulement comme historique de diagnostic ; le retrait des sept flags desktop reste actif, `skipCull/spanMode` conservés. Aucun merge fait par l'agent.

Cause instrumentée des latences de sprites : le passage d'ordre interrogeait de nouveau le BSP immuable sur 268 sprites du slot04 (344 records). Solution bornée : index BSS de 2048 octets `uint16_t[1024]`, mappant sprite source → leaf BSP, initialisation lazy, invalidation par identité/FNV d'arène et dimensions, fallback parcours original si >1024 sprites, échec fail-closed pour géométrie incorrecte. **Les overlays mutables et la visibilité courante ne sont pas cachés** ; publication automap et rendu continuent à les consommer. Test hôte dédié avec mini-BSP, cache hit, invalidation, visibilité, oversize et malformed ; pas de `shapeData/mediaTexels`, PSRAM, ZIP runtime, objet pointer-heavy ou allocation frame.

Comparaison hardware instrumentée avant cache `eab4252` → après cache `b21b4c6`, LOAD slot04 : `leafUs 13,405→0,460 ms`, `postScanUs 17,058→0,349 ms`, `orderUs 54,605→17,469 ms`, `LARGE-WARM spriteUs 75,565→37,950 ms` et rendu complet `122,638→85,205 ms`, premier `VIEWANIM MOVE 139,697→91,560 ms`. Sensation de jeu jugée nettement meilleure par l'utilisateur. Les fichiers de traces comptent 16 frames ; des différences de contexte/animation impliquent des FNV framebuffer warm `6f93d442` puis `92d59b31` déjà rencontrés, **ne pas prétendre à une parité pixel prouvée entre sessions**. RAM gameplay `111972/86004` (heap8/largest8), `RAMBUDGET HEADROOM_OK`, heap8 environ 2064 B sous la version sans index. Scénario complet LOAD, combat Malwrath/projectiles, portes, pickups, secret, HUB, EXIT sans écriture save, `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3` PASS. Documentation `MILESTONE_PR236_RENDER_RASTER_FLAGS.md` mise à jour. Limites : pas toutes maps, pas d'endurance, pas de fingerprint binaire. **Après validation CYD, les modifications du code du jalon sont figées ; les commits suivants sont docs-only.**

Retest performance B, toujours le 27 octobre 2026 : nouveau flash puis deux LOAD slot04 successifs. `ENGINECACHE SMALL-WARM spriteMicros=71667/71698 µs`, `LARGE-WARM=67636/67690 µs`, premier MOVE `116594/116798 µs`. Forte reproductibilité par rapport au B précédent `71700/67693/116296 µs`. Le ralentissement relatif à A reste à confirmer par reflash du code A dans les mêmes conditions ; pas de correction speculative de `PlatformVideo_present()`. Premier EXIT propre, second run fini en mort avec `DEATHMENU MAIN` fail-closed explicitement deferred. PR #236 reste DRAFT.

## PR #236 — jalon B : PASS fonctionnel, suspicion de ralentissement à investiguer (27 octobre 2026)

Code matériel `5efbf3966f06d18ebdac761945e84e53e48131c6`, même branche `agent/esp32-render-retire-desktop-handles`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236). Sept drapeaux du raster desktop réservés à `src/Render.h` non-ESP32 ; `skipCull` et `spanMode` natifs conservés. `Render_t=1428 B` au boot (−28), `Total=2232`. CI push [#40576934369](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576934369) et PR [#40576943390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576943390) SUCCESS. START/INTRO/Entrance/dialogues88/89/porte275/EXIT et LOAD slot04 V11/porte113/Malwrath triprojectile×2/loot/secret/EXIT : PASS fonctionnel, `FIRST_FRAME=71ca7465`, `arenaFNV=c3882516`, `menuFNV=0f2c9fc3`, deux `RESIDENTRESET released=18008 empty=1`. Heap8 `114044` gameplay et `159980` menu (+40/+28 vs A), plus gros blocs inchangés.

**NE PAS CLOTURER PERFORMANCE** : le gameplay paraît moins nerveux et les temps de phase sprites sont significativement plus élevés, à lectures physiques quasi équivalentes et frames identiques. LOAD `SMALL-WARM sprites 37952→71700 us`, `LARGE-WARM 34117→67693 us`, premier tir Malwrath `45715→79133 us` ; world/present stables ; MOVE +~24 %, TURN +~24 %. Backing flash natif `MAPFLASH REUSE HIT` (ne pas accuser SD). Aucune preuve de causalité directe par les flags retirés ; comparer des sessions A/B contrôlées avant d'optimiser ou de marquer PR merge-ready. Nouvelle caisse127 vide `BREAK_REMOVE` due au RNG différent, non explosive. `BOUNDARY-INLINE` et log x projectiles préexistants. Voir `MILESTONE_PR236_RENDER_RASTER_FLAGS.md`.

---

## PR #236 — jalon A PASS classic CYD : retrait `spanFunction` et `piDIB` (27 octobre 2026)

[PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236), base `main=3635b17fbab573ac67343034c1cdbb8408244623`, code matériel A `5a90de29184f0cf28ce88d2cdecc6618d6b886c3` (attribution par campagne flash ; logs sans fingerprint). CI hôte + firmwares trois profils : [push #40566333068](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566333068), [PR #40566344525](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566344525), **SUCCESS**. Les deux champs desktop `Render_t::spanFunction` / `piDIB` et la destruction SDL associée disparaissent de la build CYD ; Render `1464→1456 B` au vrai boot, aucun deuxième framebuffer.

Scénarios matériels START/intro/Entrance/dialogues88-89/porte275/EXIT et LOAD V11 slot04/Malwrath triple projectile×2/porte113/sprite324/loot/secret/EXIT : PASS ciblé. FNV : INTRO `ade0195d`, arène `c3882516`, FIRST_FRAME `71ca7465`, MENU `0f2c9fc3`. Deux reset `released=18008 empty=1` ; heap8 gameplay `114004`, post-menu `159952` (blocs max `86004/110580`). `shapeData/mediaTexels=NULL`. Traces BOUNDARY-INLINE et x projectile décalé encore présentes. Pas de test SAVE neuf / toutes cartes / fingerprint firmware. Détails : `MILESTONE_PR236_RENDER_DESKTOP_HANDLES.md`. **Gel code A, clôture docs-only puis nouveau jalon B sur la même branche, nouveaux tests matériels avant merge par l'utilisateur.**

---

## PR #235 — jalon B PASS classic CYD : palettes desktop span retirées (27 octobre 2026)

**Code testé : `ff28238ad441fa6dafc307c326fdd59680f80332`**, branche `agent/esp32-render-retire-tmpline`, base `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`, [PR #235](https://github.com/Kharn27/DoomRPG-RE/pull/235). [CI code push #40560076246](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560076246) et [PR #40560086753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560086753) SUCCESS. `Render_t::spanPalettes` et `newSpanPalette[16]` réservés à `src/Render.c` desktop, exclus du build ESP32 : **`sizeof(Render_t)=1464`** (vs 1500 pour A) confirmé par le boot CYD, `Game=0 Canvas=44 Total=2268`. Garde hôte native ajoutée. Pas de changement de raster, PAK, RNG, gameplay ni sauvegarde.

**START→INTRO→Entrance→EXIT** : intro `ade0195d`, BSP CRC `623f34e4`, arène `14095/c3882516`, première frame **`71ca7465`**, déplacements/strafe/rotations, caisse127→Armor Shard, armure 0→4→8→12, dialogue88 opcode8→19 et annulation seconde boîte, porte275 animée ouverte puis refermée après monster turn, caisse56→Rocket ramassée. **LOAD slot04 V11→Malwrath→EXIT** : checkpoint 5604B, `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 copies4/draws4→2→0, deux ripostes de trois projectiles204 drainés avant dégâts, Malwrath HP11→6→2→0 (shotgun+shotgun+pistolet), drop Health Vial tile284, Bullet Clips sprite324 tile317, Flak Jacket tile253, secret portes112/111 +5XP. Deux `RESIDENTRESET 141928→159936 released=18008 empty=1` ; deux menus `0f2c9fc3`, sortie sans SAVE, `shapeData=mediaTexels=NULL`. Heap8 gameplay `113988/86004` (+16B vs A), menu `159936/110580` (+28B vs A), bloc max inchangé.

Aucun fatal/RNG fail visible, mais `BOUNDARY-INLINE` et décalage de coordonnées x des projectiles de `0x40000000` toujours présents. Ni SAVE neuf, ni endurance/toutes-cartes, ni A/B vitesse ou fingerprint du SHA embarqué. Détails dans `ESP32/MILESTONE_PR235_RENDER_SPAN_PALETTE.md`. **Geler code B `ff28238ad`, terminer uniquement par documentation + CI post-doc, puis PR merge-ready ; merge utilisateur uniquement.**

---

## PR #235 — jalon A : PASS CYD (27 octobre 2026)

Code A `89f22d69a2e4e7d4f6b08bde14f8c8564357ff62` (branche `agent/esp32-render-retire-tmpline`, base `main=47466adb`, PR #235). CI push #40547512112 / PR #40547636830 SUCCESS. Retrait du dernier `Render_t::tmpLine` des firmwares : `Render_t` 1532→1500 B, transaction sprites -32 B, oracle desktop préservé. START/INTRO/Entrance/EXIT et LOAD V11 slot04/Malwrath/EXIT passés matériellement : intro `ade0195d`, FIRST_FRAME `71ca7465`, sprite324 draws 4→2→0, deux salves de projectiles204 drainées, deux `RESIDENTRESET released=18008 empty=1` et menu `0f2c9fc3`. Heap8 gameplay 113972 et menu 159908 (+36 B vs #234), `shapeData=mediaTexels=NULL`. Anomalies préexistantes BOUNDARY-INLINE et abscisses projectiles inchangées ; ni toutes-cartes ni SAVE neuf. Détails dans `ESP32/MILESTONE_PR235_RENDER_TMLINE.md`. Code A gelé ; jalon B sur la même branche, avec nouveaux tests CYD et merge exclusivement utilisateur.

---

## PR #234 — jalon B PASS CYD, visibilité BSP sans snapshot `tmpLine` (27 octobre 2026)

**Code B testé : `675611bb274e89dc39bee12698274dc2d0f033b2`**, branche conservée `agent/esp32-bsp-cull-private-scratch`, [PR #234](https://github.com/Kharn27/DoomRPG-RE/pull/234) sur `main=47d30a74f830720590527b6edc6459d97cf66f6d`. [CI code B #40470486448](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40470486448) SUCCESS. Les logs Serial n'ont pas de fingerprint SHA du firmware ; l'identification du code testé repose sur la procédure flash/branche. Jalon A déjà PASS et documenté plus bas, avec commit docs-only `33b07408`, CI post-doc A `#40470052349` SUCCESS.

`esp_native_bsp_visibility.c::Scratch` cesse de copier/restaurer `Render_t::tmpLine`, champ rendu inutile par le culling privé du jalon A ; autres champs de la transaction préservés et comparés, aucun nouvel état, `_Static_assert(sizeof(Scratch) <= 740U)` et garde ABI hôte. Le vrai CYD `esp32-cyd` a couvert **START→INTRO→Entrance→EXIT** (intro `ade0195d`, CRC `623f34e4`, arena `14095/c3882516`, `FIRST_FRAME=71ca7465`, dialogue88 + opcode19, porte275 ouverture/fermeture, caisse127→Armor Shard, caisse56→Rocket, dialogue89 annulé), puis **LOAD V11 slot04→Malwrath→EXIT** (`5604B`, 30 monstres `beaeaccc`, topo `50e16fe3`, pos `e2a9d90a`, sprite324 quatre copies / `draws=4→2→0`, porte113, deux ripostes Malwrath avec trois projectiles204 drainés avant dégâts, mort Malwrath `11→6→2→0`, drop Health Vial/ramassage, secret +5XP). Les deux `RESIDENTRESET released=18008 empty=1` et menu `0f2c9fc3` ; heap8 `113936/largest8 86004` en gameplay, `159872/110580` au menu, `shapeData=mediaTexels=NULL`.

Pas d'échec manifeste ou divergence RNG dans les extraits ; `NATIVEFRAME BOUNDARY-INLINE` et x projectiles `+0x40000000` préexistants et hors-scope. L'utilisateur signale une meilleure réactivité, préviews MOVE `~95–109ms`, TURN `~198–209ms` ; observation non contrôlée, **pas de gain attribué causalement** au changement. Aucun test all-maps/endurance ou SAVE neuf. **Geler le code B à `675611bb`, clôturer par documentation seule, vérifier diff et CI post-doc, mettre la PR en revue ; ne jamais merger dans main à la place de l'utilisateur.**

---


## PR #234 — jalon A PASS matériel, retrait de la dépendance au `tmpLine` du culling (27 octobre 2026)

[PR #234](https://github.com/Kharn27/DoomRPG-RE/pull/234), même branche `agent/esp32-bsp-cull-private-scratch`, base `main=47d30a74f830720590527b6edc6459d97cf66f6d`. **Code du jalon A éprouvé sur classic CYD normal : `6f278e4fa7919a4e90da4914d530abeb470c851d`** ; [CI #40410357224](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40410357224) SUCCESS, tests hôte et builds trois variantes. Le culler BSP natif possède désormais `Line_t localLine={0}` en interne ; les deux traversées ne copient plus `render->tmpLine`, ne fournissent plus de scratch en paramètre, et conservent les bornes compactes `(short)`, la vue scalaire et les colonnes live. Pas de modification du traitement z dynamique des portes, du renderer wall/sprite, du framebuffer, des assets PAK, de la sauvegarde ou du gameplay.

**Témoins hardware :** START/INTRO `ade0195d` → Entrance arène `14095/c3882516` → `FIRST_FRAME=71ca7465`, mouvements, caisse transformée, trois pickups d'armure, dialogue88 puis opcode19, porte275 et EXIT propre. LOAD V11 slot04 : 30 monstres `beaeaccc`, topo `50e16fe3`, positions `e2a9d90a`, porte113, sprite324 `draws 4→2→0`, deux attaques Malwrath à 3 projectiles204 chacune drainées avant dégâts, shotgun `11→7→0`, drop/ramassage, secret+5XP et EXIT propre. Deux `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, RAM gameplay `113936/86004`, menu `159872/110580`; `shapeData=mediaTexels=NULL`. Pas de fail fatal/RNG visible. Les extraits ne contiennent pas le SHA embarqué ; attribution par contexte du test. Les traces `BOUNDARY-INLINE` et `MALWRATHPROJECTILE` x+`0x40000000` persistent sans diagnostic conclusif. Previews MOVE `~103–126ms`, TURN `~219–227ms` ; souplesse encore perfectible, sans optimisation ni causalité établie.

**Procédure :** code `6f278e4f` figé pour le jalon A ; cette clôture est documentation seule, à contrôler par diff/CI post-doc. L'utilisateur a explicitement demandé de **continuer les jalons suivants sur la même branche** `agent/esp32-bsp-cull-private-scratch` : nouveau code B distinct, nouvelle CI, nouveaux tests matériels, et aucune revendication de PASS B avant les vrais logs. Aucun merge agent dans `main`.

---


## PR #232 — deuxième témoin START/LOAD/EXIT CYD, code gelé (26 octobre 2026)

[PR #232](https://github.com/Kharn27/DoomRPG-RE/pull/232) retire les `Node_t` temporaires dans les deux traversées du BSP au profit des bornes `EspMapNode` (casts `(short)` préservés). Code testé précédemment : `a6bbb6b44d55ce58148482114c57ec68ba3d178d`, base `main=3f6875ee7f2d3572eff867e2426c5072dc0e267c`. Les essais additionnels Serial START/intro/Entrance/EXIT puis LOAD slot04/Malwrath/EXIT confirment `FIRST_FRAME=71ca7465`, dialogue88/89→opcode19, caisse127 BREAK_REMOVE, caisse56 TRANSFORM puis pickup, porte275 avec HOLD/RELEASE, restauration exacte des monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 `draws 4→2→0`, deux ripostes Malwrath à trois projectiles et drop récupéré. Deux EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, RAM gameplay `113936/86004` et menu `159872/110580`, `shapeData=mediaTexels=NULL`. Aucune erreur fatale visible. `NATIVEFRAME BOUNDARY-INLINE` et x projectile déjà connus sont hors-scope ; cadence non optimisée. Aucun SHA de firmware imprimé dans cet extrait : ne pas prétendre qu'il identifie le binaire. Détails dans `PORTING_STATUS.md`. **Code inchangé et merge exclusivement utilisateur.**

---

## PR #231 — BSP culling natif — PASS CYD 2026-10-26 (code efad8a2ffe018bb8319298e29b20065845c5360e)

`EspNativeRenderGeometry_cullBounds` utilise une `EspNativeRenderCullView` scalaire et des colonnes d'occlusion live, avec scratch local sans mutation de `render->tmpLine`. Test matériel normal START/EXIT, LOAD slot04/Malwrath/EXIT : FIRST_FRAME=71ca7465, portes275/113 OK, sprite324 clip OK, RAM gameplay 113936/86004, menu 159872/110580, nettoyage exact. CI push 40236074792 / PR 40236078052 SUCCESS. Fluidité encore peu nerveuse, mesures non contrôlées ; performance hors scope. Aucun changement de code après le PASS.

---

## PR #231 — clipping natif sans dernière ABI Render : PASS CYD (25 octobre 2026)

**SHA firmware réellement testé `esp32-cyd` : `1c1a715e8c23f562f53f301b02449e8ada8b09ce`** ; [PR #231](https://github.com/Kharn27/DoomRPG-RE/pull/231), branche `agent/esp32-retire-last-render-clip-abi`, base exacte `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6`. CI du code testé : [push #40215912165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215912165) et [PR #40215950660](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215950660), **SUCCESS** (host différentiel 10 000 cas, garde 23 anciennes ABI Render, builds normal/bringup/trace). Le code testé est gelé, les commits post-PASS doivent rester docs-only.

**API et règle de non-régression :** remplacer les appels ESP32 `Render_clipLine(Render_t*,Line_t*)` par `EspNativeDynamicLineRender_clipLine(Line_s*)`, qui applique la retouche `z` de porte régulière (contexte temporaire `AnimatedClipContext`, match avant/après y compris inversion de sommet, `GEOMETRY-FAULT` si discordance), puis délègue au clip mathématique pur `EspNativeRenderGeometry_clipLine(Line_s*)`. Les trois consommateurs de clipping murs/BSP profondeur/sprites suivent cet ordre. **Exception volontaire :** le clipping géométrique interne de `EspNativeRenderGeometry_cullBounds` reste pur car l'appel historique same-TU ne passait pas par `--wrap=Render_clipLine`. Éviter toute dépendance cachée ou l'extension au culling sans une nouvelle preuve. `src/Render.c` n'est pas modifié ; `src/Render.h` déclare l'ancienne fonction uniquement desktop ; `ESP32/platformio.ini` ne wrap plus ce symbole. Ni gestion de PAK, ni map mutable, ni framebuffer supplémentaire, ni moteur graph desktop restauré.

**Checkpoints matériels reçus :** START/intro `ade0195d`, `INTRODISP recovered=34056`, Entrance `CRC 623f34e4`, arène `14095/c3882516`, `FIRST_FRAME 71ca7465`, PREVIEW MOVE et TURN, dialogue88 opcode8→19, crates127/56, armure `0→8`, porte275 ouverte en quatre frames puis refermée après HOLD/RELEASE ; HUB EXIT sans SAVE, résident vide. LOAD slot04 V11 `5604B`, 30 monstres/topologie/positions restaurés `beaeaccc/50e16fe3/e2a9d90a`, sprite324 `copies=4`, `draws 4→2→0`, porte113 quatre frames + fermeture différée, Malwrath322 deux ripostes animées complètes de trois projectiles204 chacune, deux COMMIT joueur HP `34→30→25` / armure `23→19→14`, shotgun `hp11→8→4→0`, mort/loot, secret +5 XP, puis EXIT sans SAVE et même MENU `0f2c9fc3`. `RESIDENTRESET released=18008 empty=1` sur deux EXIT ; heap8 gameplay sans journal `113936/largest8 86004`, menu `159872/largest8 110580` ; `shapeData`/`mediaTexels` toujours NULL aux frontières tracées. Aucun `WORLD_POST fail`, crash ou divergence RNG constatés.

**Observations hors de #231 :** `NATIVEFRAME BOUNDARY-INLINE` ancien et écart des coordonnées projectile `0x40000000` réapparaissent sans preuve de corruption. Pas de pixel parity exhaustive, SAVE neuf, all-maps/endurance ou preuve A/B de performance. L'utilisateur confirme **« visuellement c'est ok pour moi, pas de régression »** et juge la fluidité acceptable mais peu nerveuse ; previews ~103–116ms MOVE et ~216–232ms TURN, LARGE-WARM ~83–92ms selon parcours, sans causalité attribuée au clipping. L'amélioration de fluidité doit rester un jalon autonome mesuré ; ne pas modifier `PlatformVideo_present()` ou le flash rouge validé sans preuve. Après CI post-doc verte, PR prête pour review/merge **par l'utilisateur exclusivement**.

---

## PR #230 — Flash rouge unique à 3 impulsions, direction translucide : PASS visuel matériel (25 octobre 2026)

**Firmware normal `esp32-cyd` réellement testé et validé visuellement, SHA exact `27453985033a830f41bf2b516d33fa252c1426fc`** ([PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230), base `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457`). CI [push #40208925698](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40208925698) / [PR #40208929067](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40208929067) SUCCESS. L'utilisateur confirme : « le rendu que je voulais est parfaitement obtenu » ; regrette encore un manque de nervosité. **Ce nouvel état remplace la description historique de la bande autonome dans l'autre sous-section #230**, qui n'est plus l'architecture finale.

**Contrat de réalisation figé :** conserver un seul état `viewportFlash` (500ms) pour **les deux composantes simultanées** : périmètre rouge opaque 2px/944 pixels, extension du côté de l'agresseur à **12px au total**, dont 10px internes composités à 50% sur le monde. Le même service et la même horloge commandent **3 impulsions 105ms ON / 65ms OFF**, avec présentation aux transitions de l'ensemble et restauration exacte à chaque OFF. Pas de queue, pulsation, horloge, présentation ou tâche FreeRTOS **propre à la direction** ; aucun nouveau framebuffer, la BSS de snapshot complémentaire est bornée à 1560×2=3120B. Pickup blanc reste affiché en continu 500ms. Voir `damage_cue_timing_host.c` et `directional_damage_side_host.c` pour toutes les régressions notamment redraw monde pendant OFF, changements de côté, retry écran et isolement AUTOMAP/menus. Les logs normaux donnent `[DAMAGEBORDER] PAINT ... thickness=12 innerTint565=fa20 innerAlpha=50pct blink=shared-500ms`, `[VIEWFLASH] PAINT ... blink=3x105ms-on/65ms-off` et `[VIEWFLASH] EXPIRE ... restored=one-border-including-direction`; les temps ON/OFF physiques intermédiaires ne sont pas instrumentés par le log normal.

**Test utilisateur LOAD V11 slot04 / Malwrath / EXIT :** validé dans les **4 orientations FRONT/RIGHT/BACK/LEFT**, quatre `MONSTERRETAL COMMIT` (HP joueur 34→28→23→17→7, armure23→17→12→6→0), BSP CRC `623f34e4`, arène `c3882516`, monstres `beaeaccc`. `VIEWFLASH EXPIRE` après 503/502/502/500ms ; session `heap8=113936 largest8=86004`, EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159872 largest8=110580`, sans écriture SAVE ; `shapeData/mediaTexels=NULL`. Ne pas inférer un test START avec ce SHA, une sauvegarde fraîche, une exactitude de cadence de pulses sur hardware ou toutes cartes.

**Limite non corrigée — fluidité :** l'utilisateur ressent des animations moins nerveuses malgré le PASS visuel. Mesures non contrôlées sur slot04 : LARGE-WARM `64.370→83.508ms`, contribution sprite `28.087→46.843ms`, première avance `90.149→102.668ms`, rotation complète `185.563→219.432ms` entre le code opaque `59624eeb` et ce SHA. Le surcoût sprite se produit avant l'animation de dégâts et n'est pas attribuable sans profilage complémentaire. Ne pas « optimiser » `PlatformVideo_present()` sans mesure ; isoler plutôt lecture PAK/cache/sprite/rendu dans un futur milestone borné. Ancien log d'abscisse projectile anormale et `NATIVEFRAME BOUNDARY-INLINE` préexistants également hors périmètre. **Après ce PASS, pas de changement de code sans nouveau test matériel ; uniquement documentation, CI et merge par l'utilisateur si accepté malgré la réserve de nervosité.**

---

## PR #230 — pixel ownership des dégâts FRONT/RIGHT, PASS CYD ciblé (25 octobre 2026)

**Firmware normal `esp32-cyd` physiquement validé : code `b1e7733ca81e0dbdf8e40d4586071243426c8a75`**, branche `agent/esp32-damage-cue-border-independence` issue de `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457`, [PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230). CI sur code testé : [push 40139413687](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139413687) + [PR 40139418203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139418203) SUCCESS. **L'essai `f2a3c35c` était FAIL visuel** (fragment de contour rouge restant après extinction du cadre complet), malgré sa CI verte : il ne séparait que la couleur du mélange, sans supprimer le chevauchement des pixels. Le correctif final attribue les 2px du contour (944 pixels) exclusivement au flash, et les bandes directionnelles de 10px à l'intérieur (FRONT 22..31, BACK 88..97, LEFT 2..11, RIGHT 148..157 en coordonnées logiques). Les snapshots/restaurations ont des zones disjointes ; le cadre expire à 500ms indépendamment de la bande (même encore ON). Tests hôte dans `damage_cue_timing_host.c` et `directional_damage_side_host.c` : quatre côtés/corners, chevauchement de hits, ordres inversés d'extinction, bande FRONT encore ON lorsque périmètre déjà éteint, restauration intégrale. Aucun changement gameplay, RNG, PAK, SAVE, allocation ou render world.

**Preuve Serial et visuelle :** LOAD V11 slot04 / Entrance (arène `c3882516`, 30 monstres restaurés), Health Vial, sélection shotgun, porte113, Malwrath sprite322 (trois tirs projectile204 par riposte). `MONSTERRETAL COMMIT` FRONT probe1 : HP 34→29, armure23→18, `DAMAGECUE DONE onMs=122/143 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE 503/500ms`. Puis rotation et PASS_TURN, RIGHT probe2 : HP 29→23, armure18→12, `DAMAGECUE DONE onMs=123/148 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE 504/500ms`. L'utilisateur : « Pour moi c'est ok visuellement ». Heap8 `113768` et largest8 `86004` stables pendant le test, `shapeData/mediaTexels=NULL` au ready. **PASS ciblé FRONT/RIGHT**, sans preuve matérielle LEFT/BACK ou des autres cartes/EXIT/SAVE. Durées des pulses réelles plus longues que leur nominal 85/45ms, et représentation x étrange des logs `MALWRATHPROJECTILE` toujours **hors périmètre**. Code gelé après le test ; seules les docs peuvent changer avant la vérification CI et mise à disposition pour merge utilisateur (jamais merger automatiquement).

---

## PR #229 / Jalon J — clipping des sommets, PASS CYD (24 octobre 2026)

**Code réel `esp32-cyd` : `70e8af2b66357936eb6e6df39ad98b794e59b949`.** CI [push 40133269693](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40133269693), [PR 40133272703](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40133272703) SUCCESS. `Render_clipVertex` devient desktop-only ; les six appels natifs dans `Render_clipLine` utilisent désormais `static clipVertex` avec calcul x/y/z 16.16 inchangé. Original desktop oracle non modifié, 21 ABI Render retirées, deux primitives géométriques historiques restent `Render_clipLine` et `Render_cullBoundingBox`. Aucun changement aux plans, frames, RNG, gameplay, audio, cache ou SAVE.

**START/EXIT matériel :** INTRO `ade0195d`, arène `14095/c3882516`, BSP CRC `623f34e4`, première frame `71ca7465`, cache et `RESIDENTGAMEPLAY READY`. Rotations 64/0/128/192 et strafes, porte275 ouverture/fermeture différée, Armor Shards 0→8, caisse127 `first254 BREAK_REMOVE`, dialogue89 annulé sans mutation, EXIT `RESIDENTRESET empty=1`, MENU `0f2c9fc3`.

**LOAD/EXIT matériel :** slot04 V11 `5604B`, état de 30 monstres et activation13→14 restaurés sans RNG, sprite324 `CROSS copies4` `draws=4/2/0` et `clip=0/2/4`. Trois ripostes de Malwrath322 avec trois projectiles204 par riposte et leurs drains, shotgun `hp11→8→5→0`, mort, aucun drop (`dropMaterialize=none`). Joueur HP 34→30→26→20, armure 23→19→15→9 puis Flak Jacket →23, Bullet Clips et secret +5XP, porte113 et EXIT. `RESIDENTRESET empty=1`, menu `0f2c9fc3`. Heap8 gameplay `113768` / largest `86004`, menu `159704` / largest `110580`, `shapeData/mediaTexels=NULL`.

**Hors périmètre à diagnostiquer séparément :** journal projectile x décalé de `0x40000000`, `DAMAGECUE delayed=yes` observé une fois (`321/309ms` au lieu de nominal 85ms), `NATIVEFRAME BOUNDARY-INLINE` non fatal. Ne pas inférer la parité pixels toutes cartes. Geler code validé, clôture docs-only puis review ; merge uniquement utilisateur.

---

## PR #229 / Jalon I — reset colonnes natif et ordre explicite floor/ceiling : PASS CYD (24 octobre 2026)

**Firmware physique validé : `3fe4011cb4b9c2adb1a292f2cbfc718364b66681`** en environnement normal `esp32-cyd`. [PR #229](https://github.com/Kharn27/DoomRPG-RE/pull/229), base main `d249bb5ab6002e93b498bf12459162b4f502f7c5`. CI push [40090695244](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40090695244), PR [40090699598](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40090699598) SUCCESS. La primitive `Render_initColumnScale` (desktop conserve l'oracle) est remplacée par `EspNativeRenderGeometry_resetColumns(int* columns,int width)`, sans `Render_t`/allocation, strictement width colonnes. Le retrait exige une dépendance **explicite** : `EspNativeWorldPlane_renderAtColumnReset(render)` après reset et avant `walkNodes`, avec validation du contexte compact/PAK et échec fail-closed ; suppression de l'ancien `__wrap_Render_initColumnScale` et du `--wrap` ld, wrapper cull inchangé. Le guard host impose reset→planes→BSP et 20 ABI Render retirées (3 primitives géométriques restantes). Tests différentiels 10000 cas + toutes largeurs 0..160.

**Contre-exemple matériel historique : SHA `d0e102a7ce8b1bb68688522bd3ebcbc549064d4c` FAIL**, `FIRST_FRAME eb943db2`, `WORLD_POST planes=no`, blocage écran de chargement. Les tests purement arithmétiques avaient laissé passer un effet de bord caché du wrapper : injection textures sol/plafond. Ne jamais reprendre un remplacement de fonction avec `--wrap` sans auditer sa sémantique complète.

**Régression matérielle corrigée :** START → INTRO `ade0195d` → Entrance arène `14095/c3882516`, source `623f34e4`, FIRST_FRAME `71ca7465` → cache/RESIDENTGAMEPLAY READY ; déplacements, rotations, strafe, dialogue88 opcode8→19 puis opcode8→11, caisse127 transformée `first131`, armure 0→12, porte275 ; EXIT `RESIDENTRESET released18008 empty=1` / MENU `0f2c9fc3`. LOAD V11 slot04 → restauration 30 monstres et topologie/positions sans RNG, Malwrath322 deux ripostes 3×204, shotgun `hp11→7→0` avec critique et drop d'Armor Shard ramassé, porte113 animée, Flak Jacket, secret +5XP, EXIT avec mêmes témoins. Heap8 gameplay `113768` ou `112624` si journal, menu `159704`; largest gameplay `86004` et menu `110580`. `shapeData/mediaTexels=NULL`, sans crash ni divergence visible.

**Dossiers séparés :** x de journal projectile `10737436xx` contre transient `18xx` (différence constante `0x40000000`, source exacte encore à diagnostiquer), `DAMAGECUE DONE delayed=yes` si rendu synchrone prolonge les impulsions, pas de changement gameplay/animation/cadence dans I. Ne pas raccourcir le code d'invariant pour supprimer les alertes ; préserver RNG et points de commit.

Code I gelé après PASS ; prochain changement sur frontière séparée, build CI + vrai flash requis. Ni merge main ni suppositions hors des scènes testées.

---

## PR #229 / Jalon H — transformation caméra 2D sans Render_t : PASS CYD (24 octobre 2026)

**Code matériel testé `54b4f8db43c297a2e9b6a6c6d1fd9992c62842d6`**, `esp32-cyd`; base main `d249bb5ab6002e93b498bf12459162b4f502f7c5`, branche `agent/esp32-native-point-transform`, [PR #229](https://github.com/Kharn27/DoomRPG-RE/pull/229). CI push [40088929517](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088929517) et PR [40088986033](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088986033) SUCCESS. `Render_transform2DVerts` desktop-only ; `EspNativeRenderGeometry_transformPoint` à six coefficients 2D scalaires + pointeurs x/y, calcul legacy conservé, z inchangé. Host différentiel 10 000 cas/four cardinals/matrices fractionnaires, guard **19 ABI retirées, 4 actives**.

**Serial START/EXIT :** INTRO `ade0195d`, Entrance CRC `623f34e4`, arena `14095/c3882516`, FIRST_FRAME `71ca7465`, mouvements/rotations/strafe, crate `first254 BREAK_REMOVE`, dialogue event88 opcode8→19 stateMutation1, armure 0→8, porte275 fermeture différée, EXIT `RESIDENTRESET released18008 empty=1`, menu `0f2c9fc3`.

**Serial LOAD/EXIT :** slot04 V11 5604B, état exact 30 monstres/positions/topologie, activation13→14, porte113, sprite324 multi-copies, Malwrath sprite322 attaque triple projectiles204 à trois reprises ; HP joueur 34→30→26→20 / armor23→19→15→9, shotgun HP monstre 11→8→5→0, mort ; aucun drop sur cet essai, pickup santé et cartouches. EXIT `empty=1`, menu `0f2c9fc3`, heap8 stable gameplay `113768` avant journal et menu `159704`, `shapeData/mediaTexels=NULL`.

**À suivre sans modifier ce jalon :** ressenti d'un gameplay plus nerveux (les previews restent ~93–107ms MOVE et 189–208ms TURN, pas de causalité A/B), différence de représentation de x dans le log projectile, délais `DAMAGECUE` et rareté des caisses piégées (2/256 dans le legacy). Aucun changement de cadence, RNG, PAK, gameplay, SAVE ou cache. Le test sur vrai CYD porte seulement sur ces deux parcours. Gel code H, docs-only après PASS avant nouvel extrait.

---

## PR #228 / Milestone G — PASS classic CYD (24 octobre 2026)

Code exact testé `0484c7c2a4cd3dcf120dc4daec1f4a4ec460c43a`, environnement `esp32-cyd`, CI push #40086814042 et PR #40086817020 SUCCESS. `Render_projectVertex` est maintenant desktop-only, remplacement par `EspNativeRenderGeometry_projectVertex(screenWidth,fracHalfScreenWidth,&x,&y,&z)`. Le renderer natif appelle une primitive scalaire 16.16 sans Render_t ni allocation. Test différentiel desktop sur 10000 cas, 18 ABI retirées, 5 primitives de géométrie encore actives.

CYD START : Intro `ade0195d`, arène `14095/c3882516`, premier monde `71ca7465`, dialogue event88 repris en opcode19, armure 0→8, porte275 ouverte/fermée, EXIT. CYD LOAD V11 slot04 : restauration de 30 monstres et position/topologie, sprite322 Malwrath avec trois projectiles par attaque, dégâts, mort/drop/pickup, EXIT. Deux retours MENU `0f2c9fc3`, gameplay heap8 `113768` et menu heap8 `159704`, resets `empty=1`, shapeData/mediaTexels NULL. Aucun crash ni divergence RNG dans les extraits.

Caisses : legacy et natif piègent seulement pour un octet RNG inférieur à 2 (2/256 = 0,78 %). Tirages observés 254 (vide) et 102 (transformée) ; explosion non testée. L'input est encore bloqué pendant certaines attaques ; auditer séparément la réactivité et le format du log de projectile. Résultat limité aux parcours testés. Code gelé après PASS ; commits docs-only jusqu'à clôture.

---

## PR #228 / Milestone F — colonne d'occlusion native indépendante de Render_t : PASS CYD ciblé (24 octobre 2026)

**SHA de code réellement testé en firmware normal `esp32-cyd` : `bd34c15e2e9c290deaebe5219ac27660b36ac512`** sur [PR #228](https://github.com/Kharn27/DoomRPG-RE/pull/228), branche `agent/esp32-native-column-occlusion`, issue de `main=c2e3198d1574e411d99066c80258b5fc3e0ea709` (#227 mergée). CI de ce SHA : [push #40082658226](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082658226) et [PR #40082706235](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082706235) **SUCCESS** (test différentiel 10 000 cas/four cardinals, garde des ABI, trois builds normal/bringup/trace). Aucun test local ou hardware non fourni n'est revendiqué.

**Contrat permanent :** l'ABI `Render_occludeClippedLine(Render_t*, Line_t*)` devient uniquement desktop, corps original conservé dans `src/Render.c`. La nouvelle `EspNativeRenderGeometry_occludeProjectedSpan(int*, int, int)` accepte le tableau de colonnes explicitement possédé par le caller et deux extrémités projetées 16.16, avec arrondi/intervalle semi-ouvert identiques ; elle est appelée par les deux consommateurs BSP natifs. Le test host compare les colonnes et leur sentinelle face au desktop, incluant segments fractionnaires, et `native_render_raster_abi_retirement_host.py` protège les **17 symboles** Render retirés. Six primitives de géométrie historiques restent actives (transform, clip, projection, cull, column reset) ; aucun changement à leurs signatures. Aucune allocation supplémentaire, aucun changement à `Render_t`, aux textures PAK, aux états mutables, à l'input, aux animations ou aux RNG.

**Deux preuves Serial du vrai classic CYD :** (1) START/INTRO `ade0195d` → dispose `34056 B` → `/intro.bsp` `CRC 623f34e4`/arena `14095/c3882516` → première frame `71ca7465`, déplacements, Armor Shards `0→4→8`, porte275 quatre frames, dialogue opcode8 annulé sans état muté, EXIT sans SAVE. Journal dialogue libéré `recovered=1144 activeAtTeardown=0`, résident `released=18008 empty=1`. (2) LOAD V11 slot07/5604 B, 30 monstres et topologie/positions restaurés exactement, activation 22→24, porte160, attaque du sprite7 après animation `HP joueur 30→27/armor 10→8`, tirs pistolet sur sprite7 `HP6→3/ammo38→37` puis sprite6 `HP8→2/ammo37→36`, dernier monster attack `MISS-COMMIT` sans dégâts avec RNG engagé, EXIT sans SAVE. Sur les deux parcours : `shapeData=mediaTexels=NULL`, heap8 gameplay `113768/largest8 86004` avant journal et menu final `159704/largest8 110580` stable, FNV menu `0f2c9fc3`.

**Réactivité signalée :** l'utilisateur ressent un gameplay « un peu moins nerveux ». Previews MOVE ~102–132 ms, rotations ~220–225 ms/2 frames, strafe ~201–218 ms/2 frames ; attaque ennemie `phaseMs=500`, et un tap pendant le tour monstre explicitement rejeté `COMBAT-INPUT-BLOCK queued=no`. Aucun benchmark A/B ni élément suffisant pour attribuer une baisse de réactivité à l'extraction de l'occlusion ; audit distinct, sans retoucher le code hardware testé.

**Clôture :** PASS fonctionnel **ciblé**, non preuve de vitesse identique, de pixels exhaustifs, de SAVE neuf ou de toutes cartes ; `NATIVEFRAME BOUNDARY-INLINE` connu, sans nouvelle anomalie. Code gelé au SHA `bd34c15e2e9c290deaebe5219ac27660b36ac512` ; commits suivants docs-only, vérifier la CI post-doc avant Ready for review, merge réservé à l'utilisateur.

---

## PR #227 / Milestone E — ABI Render span-mode desktop-only : PASS classic CYD (24 octobre 2026)

**SHA de code testé sur vrai classic CYD par logs Serial, environnement normal `esp32-cyd` : `40e2d2c2a74a0362617d15daf2d49526e9f54cf2`**, même [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), même branche `agent/esp32-retire-solid-bg-render-abi` ; `main` de base `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`. **CI du SHA** : [push #40022218390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022218390) SUCCESS, [PR #40022225349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022225349) SUCCESS. Tests host, dont garde des ABI raster et test différentiel des primitives géométriques, plus builds normal, bringup et trace PASS. Aucun test matériel non transmis ni build local revendiqué.

**Contrat permanent / frontière retirée :** `Render_getSpanMode` et `Render_SpanMode0..9` ne doivent plus apparaître dans l'ABI ESP32. Leurs 11 prototypes dans `src/Render.h` restent sous `#ifndef DOOMRPG_ESP32`; les 11 corps desktop et le dispatch `spanFunction` sont conservés inchangés dans `src/Render.c` comme oracle. `ESP32/test/native_render_raster_abi_retirement_host.py` interdit maintenant **16 anciens symboles** raster/background/span aux sources et headers CYD, incluant les 5 du précédent milestone. Le host différentiel de géométrie compare toujours 10 000 cas seedés/quatre orientations sur **7 primitives actives** du propriétaire natif `ESP32/src/esp_render_geometry_primitives.c`. Rien n'a été remplacé par des pixels pleins legacy, décompression ZIP runtime, `shapeData`, `mediaTexels`, ni création d'allocation map-wide ; BSP natif, renderer PAK et `Render_t` conservés. **Ne pas désactiver les 7 primitives géométriques actives sans milestone dédié et nouveau contrat de scratch/per-frame.**

**Régression matériel START→EXIT vérifiée :** MENU armée `fec57f30`, INTRO première frame `ade0195d`, dispose `recovered=34056`, Entrance CRC `623f34e4`, arena `14095 B / c3882516`, première scène monde `71ca7465`, gameplay `heap8=113768/largest8=86004` stable. Deux Armor Shards `0→4→8` ; porte275 `DOORANIM` ouverture puis fermeture HOLD/RELEASE post-monster-turn ; dialogue event82 `opcode8→opcode19 stateMutation=1`, deuxième dialogue puis `DIALOG-CANCEL resume=no mutation=no`. Sortie sans SAVE, journal dialogue `recovered=1144 owner=none`, `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest8=110580` stable (deux `ALIVE`).

**Régression matériel LOAD V11→EXIT vérifiée :** slot07 V11 `5604 B`, carte1, 30 monstres restaurés, `22→24` actifs, topologie et positions exactes avec `legacyReplay=0/0/0`, porte160 quatre frames. Après `MONSTERATKVIS COMPLETE`, sprite7 inflige `HP 30→27 / armor 10→8`; tir pistolet sur sprite7 : `HP 6→3/armor 4→2/ammo 38→37`. Tir suivant sur sprite6 : `HP 8→1/armor 2→0/ammo 37→36`, puis riposte `MONSTERPOSTMOVE` animée et commise `HP joueur 27→25/armor 8→6`. `MONSTERCOMBAT COMMIT rollback=closed`, probe en rollback sans gameplay mutation, `HITFX gameplayRng=untouched`. Gameplay `heap8=113768/largest8=86004` constant sur plusieurs `ALIVE`, second EXIT `released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest8=110580` constant sur deux `ALIVE` ; aucun SAVE écrit. `shapeData/mediaTexels=NULL` aux frontières contrôlées.

**Limites et suite :** PASS pour ces parcours, pas parité générale de toutes les cartes, nouveau SAVE ou test d'endurance. `NATIVEFRAME BOUNDARY-INLINE` demeure le fallback BSS connu et `DIALOGCHAIN activeAtTeardown=1` possède une libération explicitement loggée ; ils ne signalent pas de régression constatée. Variabilité des frames de cache/intro due aux timings et chemins d'accès : ne pas prétendre une divergence de pixels sur ces seuls FNV. **SHA `40e2d2c2` du C validé gelé**, modifications ultérieures docs-only, CI post-docs obligatoire, PR à rendre merge-ready sans merger `main`. Le PASS précédent du Milestone D sur `1c480682` reste documenté séparément ci-dessous.

---

## PR #227 / Milestone D — Solid BG Render inutilisée retirée : PASS CYD (23 octobre 2026)

**Code firmware normal `esp32-cyd` matériellement testé : `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`**, branche `agent/esp32-retire-solid-bg-render-abi`, [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), à partir de `main=89b7fa27732cababdbe83f8d89ba1ccf649bae4a` (merge PR #226). [CI push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020264072) et [CI PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020315456) **SUCCESS**, tests différentiels et des ABI retirées PASS, trois firmwares compilés. Le code testé est gelé ; seules les docs peuvent changer avant la clôture.

**Contrat permanent :** `Render_renderFloorAndCeilingSolidBG` était une fonction non liée au firmware malgré sa définition ESP32 dans `esp_render_geometry_primitives.c`. Son corps natif a été retiré, son prototype `src/Render.h` est à présent desktop-only, son vrai corps `src/Render.c` est préservé comme oracle. Le gardien `native_render_raster_abi_retirement_host.py` interdit sa résurrection aux côtés des quatre raster ABI retirées par #226. Le host différentiel `render_geometry_host.py/.c` exerce toujours les **sept primitives géométriques encore actives** sur 10 000 cas seedés et les quatre orientations. **Ne pas retirer ni changer directement ces sept fonctions :** les renderers world/BSP/sprite utilisent encore leurs ABI `Render_t` ; leur désengagement exigera un nouveau contrat de frame-scratch et des tests exacts. Les couches compactes PAK, `EspMapRuntime`, plans natifs, rendu, monster-turn, dialogue, framebuffer 38 400 B, RNG et mémoire ne changent pas dans cette PR.

**Témoins Serial fournis, vrai classic CYD :** START depuis `MENU_MAIN` armée `fec57f30`, PlayerState fresh `e745fce9`, première intro `ade0195d`, `INTRODISP recovered=34056` ; Entrance `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, première world frame `71ca7465`. Déplacements jusqu'à tile839, Armor Shard 0→4, dialogue `event82 opcode8` et continuation `opcode19 stateMutation=1`. EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, MENU final `0f2c9fc3`, heap8 `159704/largest 110580`.

Deuxième parcours LOAD réel V11 slot07 (5604 B), `81` ressources consommées et 30 monstres restaurés, activation `22→24`, porte160 animée 4 frames, riposte après animation HP joueur `30→27` / armure `10→8` ; tir au pistolet sprite7 HP `6→3` / armure `4→2`, balles `38→37`, `gameplayRng=untouched` pour HITFX ; heap8 gameplay `113768/largest 86004` stable sur cinq `ALIVE`. Second EXIT : `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704/largest 110580` stable sur deux `ALIVE`, toujours sans SAVE. `shapeData=mediaTexels=NULL` à toutes les frontières observées.

**Interprétation et limites :** PASS ciblé sans panic/reboot ni anomalie RNG observée. `NATIVEFRAME BOUNDARY-INLINE` est connu. `DIALOGCHAIN activeAtTeardown=1` marque un journal de reprise encore actif au reset, **libéré avec `recovered=1144`**, et ne démontre ni fuite ni rollback fatal exact. Les FNV des frames de cache ou de fin d'animation ne sont pas garanties cross-boot. Pas de SAVE nouvellement écrit, autres cartes ou fatal teardown testés. Après PASS, **aucune modification au C testé** ; commits docs-only, CI verte, PR merge-ready, merge par l'utilisateur.

---

## PR #226 / Milestone C — Derniers rejets raster Render retirés, PASS CYD (23 octobre 2026)

**SHA du code réellement testé sur classic CYD, firmware normal `esp32-cyd` : `71244d1ca94a56c1eb01cecf75c192de95a9c9dc`**, branche `agent/esp32-retire-legacy-plane-test-abi`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), base PR `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. CI de ce SHA [push #39844070050](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844070050) et [PR #39844080187](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844080187) **SUCCESS**, incluant tests host et trois builds. Budgets RAM/flash inchangés : normal **49536/825497 B**, bringup **49688/846301 B**, trace **49584/842265 B**. Aucun build local ni test matériel non fourni par l'utilisateur n'est revendiqué.

**Contrat permanent** : `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` sont des API desktop de référence **absentes de l'ABI ESP32**. Leurs prototypes restent sous `#ifndef DOOMRPG_ESP32` dans `src/Render.h` ; les implémentations d'origine demeurent dans `src/Render.c` uniquement desktop. Le fichier **`ESP32/src/esp_legacy_render_reject.c` n'existe plus** et ne doit jamais revenir : `ESP32/scripts/build_engine.py` bloque sa résurrection pour tout profil. Le test `ESP32/test/native_render_raster_abi_retirement_host.py`, lancé par `.github/workflows/esp32-cyd.yml`, vérifie desktop oracle, gardes des prototypes, absence de références dans toutes les sources et headers natifs, vrai propriétaire `esp_render_geometry_primitives.c` intact. Les anciens tests plane-`*_Test` et BSP/map vérifient eux aussi l'absence du TU. **Ne pas rebrancher les chemins de rendu legacy ni leurs allocations map-wide ; `EspMapRuntime`, planes PAK-native, framebuffer partagé, états mutables compacts restent les propriétaires.** Les véritables primitives géométriques `Render_initColumnScale`, `Render_cullBoundingBox`, projection et clipping n'ont pas été retirées par ce milestone. Le prochain chantier éventuel est de remplacer leurs dépendances résiduelles à `Render_t`, sous un nouveau contrat testable, pas de les supprimer aveuglément.

**Serial physique START→EXIT** : boot sans PSRAM, PAK 241, framebuffer 160×120/38400 B, Render 1532/Game 0/Canvas 44, MENU `0f2c9fc3`, START `fec57f30`, intro première frame `ade0195d`, dispose +34056 B ; Entrance CRC `623f34e4`, arena **14095/`c3882516`**, FIRST_FRAME `71ca7465`. Deux Armor Shards `0→4→8`, porte275 animée quatre frames puis fermeture différée, dialogue **event79 opcode26** puis `DIALOGCHAIN RESUME opcode19` et medkit. `DIALOGCHAIN OWNER-RELEASE activeAtTeardown=1 recovered=1144` signale journal de continuation encore actif au reset mais mémoire récupérée, `RESIDENTRESET released=18008 empty=1`, menu final `0f2c9fc3`, heap8 **159704/largest 110580** stable. `NATIVEFRAME BOUNDARY-INLINE` est un fallback connu, pas une nouvelle assertion de corruption.

**Serial LOAD→combat→EXIT** : slot07 V11 5604 B, 30 monstres/topologie/position/activation/drops exacts restaurés et **22→24** actifs après apparition, porte160, mouvement/strafe, contrôles armes `1→2→3→2`. Monstre sprite7 attaque, rendu d'attaque terminé avant riposte `MONSTERRETAL COMMIT`, HP joueur **30→27** et armure **10→8** ; riposte au pistolet `weapon=2` avec coup réussi sur monstre HP **6→3**, armure **4→2**, ammo **38→37**, `HITFX gameplayRng=untouched`. Heap8 gameplay **113768/largest 86004** stable sur plusieurs `ALIVE` jusqu'à 183 s. **Second EXIT après LOAD confirmé**, `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 menu **159704/largest 110580** jusqu'à 188 s, `saveWrite=no`.

**Frontière de preuve** : PASS du retrait raster et des deux retours menu ; aucune nouvelle écriture SAVE, aucune autre BSP, aucun fatal teardown testés. Ne pas comparer la FNV de la dernière frame animée de l'intro entre deux cadences tactiles différentes. Après ce PASS, **code `71244d1c` gelé, commits docs-only et CI verte avant merge-ready** ; ne jamais merger automatiquement dans main.

---

## PR #226 — Retrait des ABI Render BSP/map/event : contrat et PASS CYD (22 octobre 2026)

**Code exact testé** : `10ff0b4b7b75095f7e12fa1d0fc0bdf15c18d4df`, normal `esp32-cyd`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), branch `agent/esp32-retire-legacy-plane-test-abi`. CI [push #39688241930](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688241930), [PR #39688246727](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688246727) SUCCESS. Statique normal RAM/flash 49536/825497 B, bringup 49688/846301 B, trace 49584/842265 B.

**Contrat** : `Render_relinkSprite`, `Render_renderBSPNoclip`, `Render_findEventIndex`, `Render_beginLoadMap`, `Render_beginLoadMapData`, `Render_renderBSP`, `Render_walkNode` ne sont plus des ABI ESP32 : ni stub de rejet ni prototype natif visible. `src/Render.c` reste l'oracle desktop, `Render.h` garde ses prototypes uniquement desktop. Gardien CI `ESP32/test/native_render_bsp_abi_retirement_host.py`. Les 4 stubs de rendu `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` restent inchangés, à auditer dans un prochain jalon. Les cartes, événements, rendu et PAK demeurent natifs compacts sans `shapeData` ni `mediaTexels`.

**Preuves matérielles** : BOOT/MENU/START/INTRO, 2 Armor Shards, porte 275 et dialogue op8 annulé, puis HUB EXIT sans SAVE, résident vide. FNV MENU `0f2c9fc3`, intro `ade0195d`, Entrance CRC `623f34e4`, arena `c3882516`, premier monde `71ca7465`, dispose 34056 B, resident reset 18008 B, heap menu final 159704/110580 stable. LOAD V11 slot07 5604 B, 30 monstres restaurés, 22→24 activations, porte 160, séquence riposte animée + commit HP 30→27→24, armure 10→8→6. Tir arme1 extincteur sans touche, `No effect!`, ammo 12→11. Heap8 pendant combat 113768/largest 86004 stable sur cinq ALIVE. Aucune erreur visible. `NATIVEFRAME BOUNDARY-INLINE` déjà présent auparavant.

**Limites du PASS** : pas de second EXIT depuis la session LOAD, pas de SAVE nouvelle écrite, autres maps, ni fatal teardown. Le code `10ff0b4b` est gelé après cette preuve ; commits post-test docs-only, CI à valider avant merge-ready, merge réservé à l'utilisateur.

---

## PR #226 — Entrées Render planes *_Test retirées : contrat et PASS CYD (22 octobre 2026)

**Code testé sur firmware normal `esp32-cyd` : `ba758095e82e594c232c410f737e005ccae518fc`**, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226) sur `agent/esp32-retire-legacy-plane-test-abi`, base `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. [CI push #39686642437](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686642437) et [PR #39686742624](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686742624) **SUCCESS**, budgets statiques inchangés **49 536/825 497 B** (normal), **49 688/846 301 B** (bringup), **49 584/842 265 B** (trace).

**Contrat permanent** : les trois fonctions de test desktop `Render_renderFloorAndCeilingBG_Test`, `Render_drawPlane_Test`, `Render_spanPlane_Test` ne doivent plus être des ABI ESP32 : ni stub `esp_legacy_render_reject.c`, ni prototype visible sous `DOOMRPG_ESP32`, ni référence dans les sources natives. `Render.h` garde les prototypes desktop seulement et `src/Render.c` garde les implémentations d'origine comme oracle. Les plans du monde sont toujours rendus via les propriétaires natifs compacts et le PAK ; **ne pas réintroduire `mediaTexels` map-wide ni utiliser les entrées *_Test comme raccourci**. La CI exécute `native_render_plane_test_retirement_host.py` pour bloquer toute réapparition. Aucun remplacement fonctionnel, changement gameplay, allocation framebuffer, RNG, asset source, cadence de `present()` ou mutation World.

**Preuve Serial reçue** : CYD réel sans PSRAM, PAK 241 entrées, framebuffer 160×120 RGB565 / 38 400 B partagé ; `Game=0`, `Canvas exports=0`, `Render=1532`. MENU_MAIN `0f2c9fc3`, START `fec57f30`, INTRO initial `ade0195d`, dispose `34056 B` sans changer le framebuffer ; Entrance CRC `623f34e4`, arena **14095 / `c3882516`**, `FIRST_FRAME=71ca7465`, `FRESH-VISIBLE` ; deux Armor Shards (0→4→8), porte 275 animée, déplacement jusqu'au dialogue opcode26 événement79, continuation native et Sm Medkit. `ALIVE heap8=113768 largest8=86004` stable avant dialogue ; `DIALOGCHAIN` journal de **1128 B** libéré à EXIT (`activeAtTeardown=1` = journal transactionnel encore actif, détruit au reset), `RESIDENTRESET released=18008 empty=1`, retour MENU_MAIN FNV `0f2c9fc3`, puis quatre `ALIVE heap8=159704 largest8=110580` sans dérive observée.

**Limites du PASS** : pas de test nouveau des LOAD/SAVE V11, combat, mort joueur, reboot, fatal root teardown, rollback sur échec de rendu, ni preuve exhaustive multi-session ou pixel par pixel. `BOUNDARY-INLINE` déjà connu et variation des états RNG/cache ne sont pas des régressions attribuables ici. Le **SHA de code hardware est gelé** ; seuls les documents sont modifiés après les logs, et la PR ne devient merge-ready qu'après CI docs-only verte. L'utilisateur effectue lui-même le merge.

---

## PR #225 — Direct mappings PAK natifs : validation CYD et contrat permanent (22 octobre 2026)

**Code gelé réellement testé, normal `esp32-cyd` : `d284329b937204452ceb9d5f2d7b26a37fc99f72`** sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), base main `61bf1519730af5d81aeef5faeeba31bed210bfac`. CI pour ce SHA : [push #39682532690 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682532690), [PR #39682540173 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39682540173). Budgets : normal `RAM=49536 / flash=825497`, bringup `49688 / 846301`, trace `49584 / 842265` octets.

**Contrat logiciel permanent** : `Render_loadMappings(Render_t*)` est retiré de l'ABI ESP32. Son adaptateur ne faisait que transmettre à `EspLegacyMappings_load`. CONFIGMAP appelle directement le vrai chargeur natif : `mappingsResult = EspLegacyMappings_load(render) ? true : false;` ; `src/Render.h` déclare `Render_loadMappings` uniquement sur desktop. Les tableaux persistants `mediaTexelOffsets`, `mediaBitShapeOffsets`, `mediaTexturesIds` et `mediaSpriteIds` conservent leurs plans de mémoire et données. Aucun `mediaTexels` monolithique, `shapeData`, backing ZIP runtime ou décompression carte globale. Source du parseur `EspLegacyMappings_load` **FNV `da45ea1f`** préservée, test host de **4096 cycles** du vrai C startup (succès/réutilisation/fail-closed), guard native ABI du build, audit du test desktop-keybinding recentré sur le propriétaire natif. La source desktop reste l'oracle de comportement, pas un moteur compilé ESP32.

**Témoins matériel Serial `d284329b`** : SD 240 MiB, PAK 241 entrées ; palette 3280 entrées / 6560 B, framebuffer logique partagé 38400 B ; `[MAPPINGS] -> EspLegacyMappings_load()` et `result=1`, `mappings.bin=8392`, `INSTALLED payload=8376`, en-tête `592/1300/152/252`, heap8 `163300→154860` (`used=8440`), `scratch=framebuffer noInflatedHeap=yes`. MENU_MAIN FNV **`0f2c9fc3`**, START armed **`fec57f30`** ; first INTRO **`ade0195d`**, `INTRODISP recovered=34056`; carte Entrance source CRC **`623f34e4`** et arena **14095/c3882516**, `FIRST_FRAME=71ca7465`, `FRESH-VISIBLE/READY` ; navigation/rotation, deux pickups armure **0→4→8**, porte **275** ouverte en 4 frames et franchie ; `ALIVE heap8=113768 largest8=86004` en gameplay ; HUB System EXIT `saveWrite=no`, `RESIDENTRESET released=18008 empty=1`, menu final FNV **`0f2c9fc3`**, heap8 **159704 largest8=110580**.

**Limites explicites** : ce jalon valide uniquement BOOT/START/INTRO/gameplay/EXIT, pas LOAD V11, SAVE, combats, ni le teardown fatal de `DoomRPG_FreeAppData`. Les trames warm-cache peuvent avoir des FNV distincts sans altérer les témoins fixés. Le retrait du wrapper ne modifie pas le corps du parseur PAK ni le gameplay/RNG. Les commits suivant le PASS sont **docs-only** ; PR à rendre prête au merge une fois CI docs-only verte, sans merge dans `main` par l'agent.

---

## PR #225 — Render_setGrayPalettes retiré : PASS CYD ciblé (21 octobre 2026)

**SHA de code firmware normal testé sur classic CYD : `3acd358e15a13430e8aa991f2797da73d75ac91f`**, branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225). [CI push #39677462114](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677462114) et [PR #39677472767](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677472767) **SUCCESS**. Statique normal **49 536 B RAM / 825 509 B flash**, bringup **49 688 / 846 317 B**, trace **49 584 / 842 261 B**.

**Contrat permanent** : suppression de la fonction desktop `Render_setGrayPalettes` du bridge natif ESP32. Son ancien comportement mutait `mediaPalettes` et les couleurs floor/ceiling (et les `mediaPlanes` desktop), donc ne doit jamais être réintroduit comme mutation implicite des buffers carte. Aucun usage dans les sources/headers ESP32 d'après le test `native_render_gray_retirement_host.py` qui inspecte les références non commentées ; l'API desktop dans `src/Render.h` reste disponible uniquement côté non-ESP32 et le vrai corps `src/Render.c` est inchangé, FNV **`6ff4291e`**. Tout nouvel effet grayscale natif doit être un autre jalon, avec propriétaire explicite et buffers bornés.

**Serial normal, ce SHA** : BOOT `PSRAM=0`, PAK **241 entrées**, palette `3280/6560 B`, RGB565 framebuffer partagé **38 400 B** ; `RENDERSTART used=6576 heap8=163300`; MENU_MAIN FNV **`0f2c9fc3`**, `ALIVE heap8=154860 largest8=110580` sans dérive sur échantillons jusqu'à 180 s. START `fec57f30`, `[MAINMENU] Runtime cleanup gained=8440`; première frame INTRO **`ade0195d`**, `INTRODISP recovered=34056`; `/intro.bsp` CRC `623f34e4` arena **14095/c3882516**, `FIRST_FRAME=71ca7465` ; session `FRESH-VISIBLE/READY`, MOVE `904→872→840`, TURN `64→128`, MOVE `840→839→838` ; armure ramassée `0→4→8`, porte **275** ouverte par SELECT avec 4 frames d'animation. Gameplay `ALIVE heap8=113768 largest8=86004`, `shapeData/mediaTexels=0`; HUB System EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, cleanup `gained=0`, menu FNV **`0f2c9fc3`**, `ALIVE heap8=159704 largest8=110580` après retour.

**Ne pas surinterpréter** : `LARGE-LEARN-HOT` durant warm cache, frames d'entraînement cache non constantes et `BOUNDARY-INLINE` déjà connu n'invalident pas ces checkpoints ; absence de perte mémoire observée uniquement sur fenêtres transmises. Pas de LOAD V11, SAVE neuf, combat, teardown fatal du root ni preuve photo des couleurs dans ces logs. **PASS de non-régression hardware de ce périmètre seulement**. Le SHA `3acd358e` reste gelé ; docs-only après PASS ; pour continuer sur cette branche, nouveau SHA de code, CI complète puis test matériel nouveau. Aucun merge automatique.

---

## PR #225 — Palette Render native privée : PASS CYD (21 octobre 2026)

**SHA firmware normal réellement testé : `2080e250a0c60d81d3304988d8c89ea9fd328f7b`**, sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225). [CI push #39675709558](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675709558) et [CI PR #39675715983](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675715983) **SUCCESS**. Normal `esp32-cyd` **49 536 B RAM / 825 517 B flash**, bringup **49 688 / 846 321 B**, trace **49 584 / 842 269 B**. Nouvelle API privée `static EspNativeRenderStartup_loadPalettes` appelée uniquement par `EspNativeRenderStartup_initialize`, ancienne ABI `Render_loadPalettes` exclue côté ESP32 ; fonction source originale conservée à l'octet près hormis déclaration, FNV normalisé **`3573ad2c`**, tests C **4096 cycles** avec pixels RGB565/replacement et `paletteMemory`, startup FNV normalisé **`f6343a76`**. Le loader reste PAK, pas de réouverture du ZIP.

**Hardware logs de ce SHA** : classic CYD ESP32-D0WD-V3 **sans PSRAM**, `PAK entries=241`, `/palettes.bin=6564`, `[RENDER] palettes loaded entries=3280 bytes=6560`, framebuffer `160x120 RGB565 38400` partagé, `RENDERSTART result=1 used=6576 heap8=163300`. MENU_MAIN FNV **`0f2c9fc3`** et `ALIVE heap8=154860 largest8=110580` répété jusqu'à 125s. START initial `fec57f30`, `[MAINMENU] Runtime cleanup gained=8440` sans champs legacy ; intro `ade0195d` puis disposition `recovered=34056` ; `/intro.bsp` CRC `623f34e4` arena `14095/c3882516`, première frame mondiale **`71ca7465`**, HUD 30/30 ; mouvements `904→872→840`, rotation `64→128`, déplacements `840→839→838`, pickup armure **0→4→8** ; gameplay `heap8=113768 largest8=86004`. HUB/SYS EXIT sans SAVE : `RESIDENTRESET released=18008 empty=1`, cleanup `gained=0`, menu FNV **`0f2c9fc3`**, heap après EXIT **159704**, largest8 **110580**. `shapeData/mediaTexels=0` aux frontières.

**Portée exacte** : PASS de non-régression boot, palettes, menu, intro, première scène, gameplay pickups et EXIT. Non couverts sur ce code : LOAD après EXIT, SAVE neuf, combat, teardown fatal root, preuve photographique de pixels ou recherche exhaustive de fuites. La diversité des graines RNG entre boots ne prouve pas une divergence. Code matériel `2080e250` gelé, clôture docs-only ; un jalon ultérieur sur la même branche impose CI et nouveau test CYD. Pas de merge automatique.

---

## PR #225 — Render_freeRuntime retiré, cleanup natif à deux appelants : PASS CYD (21 octobre 2026)

**Nouveau SHA réellement testé en firmware normal `esp32-cyd` : `3b551a6d0c17f28b392fe04675f5f428b4d545a8`**, branche `agent/esp32-retire-render-free-abi` ([PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), base main `61bf1519730af5d81aeef5faeeba31bed210bfac`). [Push CI #39650761704](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650761704) et [PR CI #39650771777](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650771777) **SUCCESS**, trois environnements : RAM/flash normal **49 536/825 529 B**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**.

**API retenue** : `Render_freeRuntime` n'est plus un export ESP32, remplacé par `EspNativeRenderRuntime_releaseCompatibility(Render_t*)` pour **deux cycles de vie** : `DoomRPG_esp32ReleaseMainMenuMemory` (START) et `EspNativeEngineRoot_releaseRender` (teardown fatal). Son nettoyage des slots compatibilité `Render` conserve strictement l'ordre de `SDL_free` et des affectations NULL, sans gérer les compact immutable map arenas ni le framebuffer partagé. La première tentative strictement privée du root (`4b6c93d`) a été corrigée après échec CI : START est un appelant indispensable. FNV de parité `8042d34c` (`Render_freeRuntime`) et `7e988863` (`Render_free`) ; tests C sur les vrais corps **4096 cycles START**, **4096 cycles destructeur**, plus failure guards, partiel/complet/shared/owned/freePtr.

**Serial CYD exact du nouveau code** : MENU `fec57f30`, `[MAINMENU] Runtime cleanup ... gained=8440 heap8=154860->163300`, puis intro `ade0195d` et `INTRODISP recovered=34056` ; Entrance `CRC 623f34e4`, arena `14095/c3882516`, `FRESH-VISIBLE/READY`, ramassage Armor Shards `armor 0→4→8`; premier HUB/System/EXIT `RESIDENTRESET released=18008 empty=1`, `[MAINMENU] ... gained=0`, MENU `0f2c9fc3` ; premier LOAD slot07 V11/5604 B `world=...restored-exact`, `MONSTERSTATE RESTORE rngCalls=0`, 22 monstres activés, `RESUME-VISIBLE/READY` ; PASS_TURN, porte160 quatre frames, activation 22→24, attaque du sprite7 avec `MONSTERATKVIS COMPLETE` puis `MONSTERRETAL COMMIT HP30→27 armor10→8` et `DAMAGECUE DONE delayed=no` ; second HUB/System/EXIT, `released=18008`, `gained=0` et menu FNV `0f2c9fc3`. Heap de gameplay **113 768 B**, largest8 **86 004 B** stable dans les `ALIVE` transmis ; après chaque EXIT **159 704 B**, largest8 **110 580 B**. `shapeData/mediaTexels=0` aux frontières.

**Limites / prochain milestone** : il s'agit d'un **PASS de régression sur matériel**, pas d'un test du teardown fatal `DoomRPG_FreeAppData` sur CYD (preuve hôte seulement) ; pas de nouveau SAVE, reboot, mort joueur, ni garantie de fuite universelle. Le SHA testé `3b551a6` doit rester immuable ; même branche possible pour un futur jalon, mais **nouveau SHA = nouvelle CI + nouveau hardware test**. Le PASS précédent de `Render_free` concernait `dfd77e6` et est conservé ci-dessous. Clôture uniquement documentaire, pas de merge automatique.

---

## PR #225 — Render_free devenu destructeur privé du root : PASS CYD ciblé (21 octobre 2026)

**Firmware normal testé sur le classic CYD : `dfd77e63629a0a457ffe693d28db140cf30d2240`** ([PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), base main exact `61bf1519730af5d81aeef5faeeba31bed210bfac`). [CI push #39554989115](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39554989115) et [CI PR #39555113606](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39555113606) **SUCCESS**. RAM/flash normal **49 536/825 529 B**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**. Le code du destructeur `Render_free` a été déplacé intact, renommé `static EspNativeEngineRoot_releaseRender` dans `engine_stubs.c`. `DoomRPG_FreeAppData` l'appelle à la destruction fatale du root. `Render_freeRuntime` reste pour le prochain jalon ; `Render_free` desktop n'est ni déclaré ni exporté côté ESP32. La protection contre le `free` du framebuffer RGB565 partagé, l'ordre de destruction et `freePtr` restent identiques : fingerprint C normalisé **`7e988863`**, 4096 cycles hôte shared/owned FB, complete/partial, freePtr oui/non et test root 4096 cycles. Les chaînes `[RENDERFREE]` historiques ne signifient pas un export.

**Test matériel transmis** : START/intro `ade0195d` et disposition `34056` B ; `/intro.bsp` `CRC 623f34e4`, arena `14095/c3882516`, `MAPFLASH REUSE HIT` ; MOVE `904→872`, rotation, strafe, puis pickups Armor Shard `0→4→8` ; HUB System EXIT sans SAVE et `RESIDENTRESET released=18008 empty=1` ; menu revenu à `0f2c9fc3`, `heap8=159704 largest8=110580` ; premier MENU_MAIN LOAD → slot07 V11/5604 B, restaurations monde/spatial/monstres exactes, 22 actifs, `MONSTERSTATE RESTORE rngCalls=0`, `RESUME-VISIBLE/READY` ; MOVE/STRAFE, porte160, activation de deux monstres `22→24`, riposte sprite7 `HP30→27 armor10→8` avec RNG commit après animation, puis tir Pistol `hp6→3 ammo38→37`. `ALIVE heap8=113768 largest8=86004` répété sans dérive en jeu neuf et restauré. `shapeData/mediaTexels=0` aux frontières. `NATIVEFRAME BOUNDARY-INLINE` est le fallback antérieur ; un `COMBAT-INPUT-BLOCK queued=no` pendant l'animation reste la politique d'admission préexistante, non corrigée ici.

**Limites de preuve** : PASS matériel de non-régression ; le root fatal n'a **pas** été invoqué physiquement, sa parité provient du vrai C compilé et simulé côté hôte. Le SYS EXIT normal ne lance pas `Render_free`. Pas de SAVE neuf, reboot, mort, teardown fatal ni preuve universelle d'absence de fuite. Le SHA de code matériel `dfd77e6` est **gelé** ; toute suite sur cette même branche reçoit son propre SHA de code, CI et test matériel, sans héritage implicite de ce PASS. Clôture docs-only, pas de merge automatique.

---

## PR #224 — correctif review P2 initial-WORLD / LOAD : test CYD et CI (20 octobre 2026)

**Référence production la plus récente pour `esp32-cyd`** : `f15c412c757c40eceacd353eec3c3439d33462c2` ([PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), main de base `6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`). [CI push #39463831546](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39463831546), [CI PR #39463839288](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39463839288) **SUCCESS**. Normal **49 536 B RAM / 825 581 B flash** ; bringup **49 688/846 385**, trace **49 584/842 329**. La review P2 est fondée : durant `SESSION-ARM`, le premier `present()` du monde précède `gameplayState.active=1`. Le premier garde de la PR masquait le compositeur du label ; le lease `firstWorldPresentArmed`, détenu uniquement durant cette présentation, corrige le cas sans activer input/tours en avance ni autoriser le HUD sur MENU/SAVESLOTS. Annulation explicite du lease même si la présentation échoue. Test C de la vraie composition et garde extrait ×4096. Thread Codex traité et résolu.

**Preuves Serial CYD pour le nouveau code** : START → intro FNV `ade0195d` → `INTRODISP recovered=34056` → Entrance `CRC 623f34e4`, arena `14095/c3882516` → `SESSION-ARM` / `FRESH-VISIBLE` / `RESIDENTGAMEPLAY READY fresh-first-frame`; `MAPFLASH REUSE HIT`; puis MOVE `904→872`. SYS EXIT `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, `heap8=159704`; premier LOAD selector `SAVESLOTS MAIN-OPEN`, restauration réelle slot04 V11/5604 B `world=...restored-exact`, monstres30, actifs13, `RESTORE rngCalls=0`, `RESUME-VISIBLE/READY` ; PASS_TURN, MOVE `281→282` + Health Vial HP33→34, porte113 animée, activation sprite322, attaque Malwrath 3 salves de projectiles, riposte `HP34→28 armor23→17`, `DAMAGECUE DONE delayed=no`. `heap8=113768 largest8=86004` stable sur fenêtre observée avant/après EXIT et reprise. `shapeData/mediaTexels=NULL`. Les logs n'ont pas de hash du label, donc l'absence de défaut de pixels précis n'est **pas** une preuve issue de Serial seul.

**Bruit des logs** : `[NATIVESPRITE] CROSS` et `TRANSIENT` sont actuellement émis par des `printf` sans niveau dans `esp_native_sprite_renderer.c` par frame ; le bon jalon séparé sera de les déplacer vers `DRPG_LOGT` (normal silencieux, `esp32-cyd-trace` explicite), sans modifier les compteurs, les warnings, ni la sémantique sprite. Éviter de retoucher le code de cette PR après son test. L'observation d'input/latence ~300–400 ms reste un audit à part, sans cause prouvée par les seules lignes CROSS.

**Limites** : label initial sans hash/pixel preuve directe, pas de nouveau SAVE, mort joueur, reboot ni fatal teardown. Code `f15c412c` gelé après test, clôture **docs-only**, l'utilisateur conserve le merge de main.

---

## PR #224 — Render_startup 1→0 + premier LOAD après EXIT : PASS matériel ciblé (20 octobre 2026)

**Dernier code CYD normal testé** : `0686740c1361068f3c96d05eab95e4713b37aa49`, [PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), base main `6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`. [CI push #39343404155](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343404155) et [PR #39343408609](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343408609) **SUCCESS**, trois profils et audits ELF. Normal : RAM statique **49 536 B**, flash **825 537 B**. `Render_startup` retiré de l'ABI ESP32, corps privé `EspNativeRenderStartup_initialize` dans `render_startup_bridge.c`, FNV de parité C **`f6343a76`**, hôte 4096 succès et 5 échecs fail-closed. L'ancienne chaîne de log `Render_startup result=1` ne signifie pas un export.

**Correction écran LOAD** : état `facing.dirty` réarmé par reset de session après SYS EXIT provoquait, sur le premier `Esp32PlatformVideo_present` du sélecteur LOAD, un repaint `k.bmp` gris sur les 20 premiers pixels de hauteur via l'ActionEngine gameplay, malgré l'effacement complet 160×120 par SAVESLOTS. La composition gameplay est désormais autorisée seulement quand `EspNativeResidentGameplay_isActive()`, les menus et transitions se présentant directement. Host C vérifie 4096 passages + test réel du wrapper/compositeur de dégâts, sans modifier gameplay/PAK/RNG. Code final `0686740c` = correctif de comportement `98f748b0` et deux commits tests seulement.

**PASS visuel réel** : boot normal (Canvas44, Render1532, Game0), framebuffer 160×120 / palette3280, MENU FNV **`0f2c9fc3`** ; START intro **`ade0195d`**, `INTRODISP recovered=34056`, map Entrance CRC **`623f34e4`**, arena **`14095/c3882516`**, `shapeData=mediaTexels=NULL`, gameplay READY et `heap8=113768 largest8=86004` stable. Mouvements/rotation, Armor Shard `0→4` ; SYS EXIT `released=18008 empty=1`, MENU FNV canonique, `heap8=159704`; **première ouverture LOAD directement après EXIT** `SAVESLOTS MAIN-OPEN` et confirmation utilisateur : **plus de barre grise**. `MAPFLASH REUSE MISS cachedMap=2` explique le chargement initial de 14,67 s dû à une recopie ponctuelle de partition ; ne pas le confondre avec la latence de gameplay à chaque action.

**Non revérifié sur ce SHA** : BACK→LOAD, OPTIONS, LOAD effectif V11 et combats (présents sur le code précédent `82b08e4d`), nouveau SAVE, mort joueur, reboot, teardown fatal. Le retard ressenti **300–400 ms entre actions hors combat** demeure un sujet séparé ; aucun changement de cadence ni de touches ici. Clôture post-PASS **docs-only** ; ne pas merger automatiquement.

---

## PR #223 — Render_setup 1→0 : PASS CYD / observation réactivité (20 octobre 2026)

**Référence matérielle la plus récente** : code `esp32-cyd` **`eb93bf2fefe3aa48cd87b933648d3a84c78f9743`**, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base main `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. [CI push #39338723652](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338723652) et [PR #39338727944](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338727944) **SUCCESS** : normal **49 536 B RAM / 825 525 B flash** ; bringup/trace compilent et passent audits. `Render_setup` n'est plus une ABI ESP32 et son corps est privé au layout natif `EspNativeEngineLayout_setupRender`, FNV source `ec9d1151`. Test vrai C hôte **4096** cycles dimensions paires/impaires + reset allocations + trois OOM. Dimensions CYD `160x80@0,20` et trois tableaux 1280 B inchangés, ainsi que Canvas layout FNV `9166e429`.

**Serial normal confirmé** : `[RENDERCORE] SETUP ... arrays=1280B`, `[LAYOUT] READY`, `Render_startup result=1`, menu FNV `0f2c9fc3` ; START → intro `ade0195d` → libération 34056 B → Entrance CRC `623f34e4` / arena `14095/c3882516`, jeu neuf, deux Armor Shards, porte275 ; EXIT sans SAVE → `RESIDENTRESET released=18008 empty=1` → menu original ; LOAD slot07 V11 / 5604 B, 30 monstres, 22 actifs puis 24, `world=...restored-exact`, porte160 animée, ripostes réelles et esquives, Pistol tue sprite6 `hp8→2→0`, Pistol puis Axe tuent sprite7 `hp6→3→0` avec drop `type6 subtype1` et GIBFX. `shapeData/mediaTexels=0` aux frontières. `heap8=113768 largest8=86004` stable pendant jeu neuf et LOAD/combat jusqu'à 144 s observés. Le `NATIVEFRAME BOUNDARY-INLINE` est un fallback historique borné.

**Point de suivi gameplay input/animations** : utilisateur ressent une perte de nervosité et doit retapoter depuis l'ajout des animations ; confirmation concrète `COMBAT-INPUT-BLOCK tap=8/9 queued=no` pendant `MONSTERATKVIS` 500 ms, `DAMAGECUE delayed=yes` sur certains overlays, mouvements ~100–125 ms et rotations ×2. Les événements tactiles en combat bloqué ne sont pas bufferisés : **pas une panne de touch matériel établie**, mais une politique d'input qui peut rendre les commandes perdues perceptibles. Traiter comme jalon ergonomie distinct : audit input ownership et tour/animations avant tout tampon borné, sémantique fail-closed, pas de mutation anticipée ou de RNG déplacé, pas de boucle FPS aveugle. `MENUTOUCH MISS` isolé hors carte ≠ blocage combat.

**Portée** : pas de nouveau SAVE, mort joueur, reboot, fatal teardown ou EXIT après LOAD. Aucun changement de code après PASS : uniquement documentation de ce SHA ; tout milestone suivant demande CI et nouveau test CYD. Pas de merge dans main.

---

## PR #223 — constructeur Render_init 1→0 : PASS matériel (20 octobre 2026)

**Référence matérielle la plus récente** : code normal `esp32-cyd` **`19f52749b18cf60cc14ecbacd2a32e4756aac2b1`**, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223) sur branche `agent/esp32-retire-final-canvas-free-abi` ; [CI push #39336850874](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336850874) / [PR #39336855926](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336855926) **SUCCESS**. RAM statique **49 536 B**, flash **825 581 B**. `Render_init` (constructeur initialement lié dans `render_startup_bridge.c`) appartient maintenant comme `static EspNativeEngineRoot_initRender` à `engine_stubs.c`; corps conservé, FNV source `884791fe`, test C réel ×4096 allocation / pointeur préexistant / échec d'allocation. `Render_t` reste **1532 B**. `Render_init` imprimé sur Serial est une chaîne de compatibilité et ne signifie pas qu'une ABI legacy est revenue.

**CYD observé** : boot `Canvas exports=0`, `Render used=1548`, `Render_startup result=1`, menu `0f2c9fc3`; START intro `ade0195d`, `FINAL-CONTINUE`, récupération **34 056 B** ; Entrance `CRC 623f34e4`, arena `14095/c3882516`, jeu neuf + deux Armor Shards (`0→4→8`). SYS EXIT sans SAVE, reset `released=18008 empty=1`, menu FNV d'origine ; LOAD slot07 V11 5604 B et reprise effective (30 monstres, 22 actifs puis 24) ; mouvements, STRAFE, porte animée/fermée après tour monstre, attaque ennemie esquivée, ripostes `HP30→28→26`, tirs réels et mort sprite6 `hp8→2→0` avec GIBFX, sprite7 blessé. `shapeData/mediaTexels=0` aux frontières, `heap8=113768 largest8=86004` identiques durant jeu neuf et chargement/combat (ALIVE 128–170 s). `NATIVEFRAME BOUNDARY-INLINE` ponctuel = fallback antérieur et borné.

**Portée** : pas de SAVE neuf, mort joueur, reboot, fatal teardown Render/Canvas ni sortie après LOAD dans ces logs ; pas de preuve universelle de non-fuite. Le SHA n'est pas imprimé par firmware. **Code `19f52749` gelé après PASS**. Commits de clôture docs-only puis, si on poursuit sur la même branche, chaque nouveau SHA de code demandera build/CI et preuve CYD indépendants. Pas de merge automatique.

---

## PR #223 — dernier export Canvas retiré : PASS réel / procédure de suivi (20 octobre 2026)

**Code normal `esp32-cyd` matériellement éprouvé** : `201232031e595563a42ca1e0d0f34d0252b1ab07` sur [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), issue du main exact `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. [CI push #39334948960](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39334948960) et [CI PR #39334955182](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39334955182) **SUCCESS**, normal RAM statique **49 536 B**, flash **825 609 B** ; bringup/trace compilent et passent audits. `[DOOMCANVASBRIDGE] INIT exports=0 nativeText=1 desktopTU=no bytes=44`. L'ancien destructeur compatibilité a été transféré à `EspNativeEngineRoot_releaseCanvas`, ordre story/intro/font/Canvas inchangé. Le raster glyphes reste dans `esp_native_canvas_text.c`, FNV `4c4a9a93`; les gardes hôte empêchent la réintroduction d'un appel `DoomCanvas_free` côté ESP32.

**Parcours réellement vu** : MENU FNV `0f2c9fc3`, Options `0acffb35`, Help/About 83 lignes/pages puis retours exacts ; START → intro `ade0195d` → `FINAL-CONTINUE` → disposer `recovered=34056` → Entrance CRC `623f34e4`, arena `14095/c3882516` → nouveau jeu. HUB SYS EXIT sans sauvegarde, reset résident `released=18008 empty=1`, puis MENU_MAIN LOAD effectif de slot07 V11/5604 B : restore exact, 30 monstres/22 actifs, mouvement, porte et activation à 24. Deux attaques Pistol, ripostes réelles (HP 30→27 puis 27→25), troisième attaque létale contre sprite6 `hp2→0`, sang/GIBFX. `shapeData/mediaTexels=0x0` aux frontières. Boot menu `heap8=154860`, intro `129244`, fresh gameplay `113768`; gameplay chargé `heap8=113768 largest8=86004` stable aux 5 points entre 55 et 76 s. Un `DAMAGECUE TIMEOUT` pendant combat chargé abandonne seulement une cue visuelle, pas la transaction gameplay.

**Précision de couverture** : pas de nouveau SAVE, de mort joueur, de fatal teardown hardware, ni de preuve universelle sans fuite. Le body C du destructeur root a été testé côté host 4096 fois, ce n'est pas une exécution hardware. Le SHA n'est pas inscrit dans le Serial. **Gel du code `201232031e595563a42ca1e0d0f34d0252b1ab07`** ; commit documentaire séparé, puis nouveau jalon de code (et nouveaux tests) possible sur la même `agent/*` avec accord utilisateur. Le PASS ci-dessus ne s'étend pas au code futur. Aucun merge automatique.

---

## PR #222 — Canvas init ABI 2→1 : PASS sur CYD / clôture (20 octobre 2026)

**Dernier code firmware normal `esp32-cyd` réellement éprouvé** : `adb075773c8698fd2cd6fc8a913e07aa00412c21` sur [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222), [CI push #39332204874 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332204874), [CI PR #39332212609 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332212609). RAM **49 536 B**, flash **825 629 B** (−20 B face à 3→2). Sur ESP32, l'allocation du Canvas n'est plus une ABI desktop : `EspNativeEngineRoot_initCanvas` locale à `engine_stubs.c` garde l'allocation, le zéro, les champs par défaut et le diagnostic ; source normalisée verrouillée par FNV **`b621a796`**. `DoomCanvas_free` est **le seul export restant** du bridge Canvas (il contient encore les routines de raster natif privées). **Canvas vaut toujours 44 B**.

**Parcours matériel contrôlé** : `INIT exports=1 bytes=44`, `CORE READY used=2500` ; layout HUD `160x80@0,20`, framebuffer 160×120, MENU FNV `0f2c9fc3`; START → intro `ade0195d`, `FINAL-CONTINUE` puis `INTRODISP recovered=34056` ; Entrance CRC `623f34e4`, arena **14095 B/c3882516**, rendu frais et PlayerState. Deux Armor Shards donnent `armor 0→4→8`. HUB SYS → EXIT (`RESIDENTRESET ... empty=1 saveWrite=no`) → MENU FNV canonique → MENU_MAIN LOAD **slot07 V11/5604 B** réellement restauré (`state=3 intro=skipped`, monde `restored-exact`, 30 monstres / 22 actifs), puis mouvements/portes/activation à **24**. Tir réel sur `sprite7` `MONSTERCOMBAT hp6→3 armor4→2 ammo38→37`, et riposte **après l'animation** `MONSTERRETAL hp30→27 armor10→8 damageTotal=5`, cue de dégâts et feedback clos. `shapeData/mediaTexels=0x0` aux frontières chargement/menu/reprise.

**Mémoire constatée, sans inférence de fuite universelle** : boot MENU `heap8=154860 largest8=110580` aux 5/10/15 s ; intro `129244/98292`; gameplay neuf aux 52, 57, 62, 72 s et gameplay chargé aux 85, 90, 96, 101, 106, 112 s : **`heap8=113768 largest8=86004` constants**. `NATIVEFRAME BOUNDARY-INLINE` isolé est le fallback borné déjà connu ; pas de crash. Pas de SAVE neuf ni de mort sur ce SHA, ni SHA imprimé par le Serial. Les fingerprints et chiffres doivent rester attribués à ce seul code testé.

**Après PASS** : gel strict du code `adb075773c8698fd2cd6fc8a913e07aa00412c21`. Documentation exclusivement après test, CI doc puis revue/merge par l'utilisateur ; **ne pas retirer `DoomCanvas_free` dans cette PR**. Après fusion confirmée, relire le nouveau `main`/SHA et repartir sur une nouvelle branche dédiée au dernier cycle de vie Canvas.

---

## PR #222 — ABI Canvas startup 3→2 : procédure et PASS CYD (19 octobre 2026)

**SHA matériel normal `esp32-cyd`** `5c76e7f73e019200c3296a5567891b21170093df`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222). [CI push SUCCESS #39330881971](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330881971), [CI PR SUCCESS #39330886161](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330886161), RAM **49 536 B** et Flash **825 649 B**. `DoomCanvas_startup` est maintenant une **fonction locale du stage `DoomRPG_startEngineLayout`** `EspNativeEngineLayout_startupCanvas`, plus un export du pont Canvas ; seulement **init/free** restent. `Render_setup`/police `a.bmp` et `startupMap/skipIntro` sont inchangés par contrat hôte (FNV `9166e429`).

**Séquence de test effectuée sur le classic CYD** : `INIT exports=2`, layout `160x80@0,20`, menu FNV `0f2c9fc3`; luminosité 25 % réellement restaurée depuis config SD ; START `state=9`, intro FNV `ade0195d`, disposition récupérant **34 056 B** ; Entrance `CRC=623f34e4`, arena 14095B / `c3882516`, gameplay (mouvements et dialogue event88 : `EV_DIALOG` puis `EV_NEXTSTATE`/`EV_CHANGESTATE` via `DIALOGCHAIN`); EXIT avec `RESIDENTRESET ... empty=1`; puis chargement réel slot07 V11/5604B → `ST_PLAYING=3` sans intro. La reprise conserve 30 monstres, 22 actifs initialement, mouvement/arme/porte ; activation à 24, `MONSTERRETAL COMMIT` réel de `sprite=7` (`HP30→27, armor10→8`, feedback), tir manqué consommant **1 munition**, tours livrés. `shapeData/mediaTexels=0` toujours confirmés. `heap8=113568 largest8=86004` identiques aux derniers `ALIVE` après reload.

**Interprétation** : ce PASS concerne la transition du startup et ses principales non-régressions ; pas de test de mort, nouveau SAVE ni absence universelle de fuite. Les valeurs de RNG peuvent varier lors du seed sans être une erreur ; l'ordre d'intention audio, pas son `seq` absolu, fait foi. La version testée `5c76e7f73e019200c3296a5567891b21170093df` est gelée ; les commits suivants forment un nouveau jalon et demandent une nouvelle validation hardware. Toujours branche agent, aucun merge automatisé.

---

## PR #222 — Canvas state ABI 4→3 : parcours utilisateur matériellement éprouvés (19 octobre 2026)

**Code testé sur `esp32-cyd` : `ebba9c6586ecb8919937f8067442faac08e2a2f8`** ([PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222), base `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`), [CI push verte #39328930441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328930441), [CI PR verte #39328938740](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328938740). `DoomCanvas_setState` est retiré de l'ABI CYD : `INIT exports=3`, désormais init/free/startup uniquement ; MENU, intro START et PLAYING LOAD sont routés via `EspNativeMainMenu_transitionCanvasState` sur les quatre appelants natifs. Aucun nouvel owner lourd, aucune mutation du monde par cette refactorisation ; RAM statique **49 536 B**, Flash **825 653 B** (+8 B par rapport au dernier #221).

**Protocole exécuté sur le vrai classic CYD** : boot `exports=3` et menu FNV `0f2c9fc3`; Help/About 83 lignes (scroll bas/haut, retour), Options → Video → luminosité 100→25 persistée → retour avec FNV exact; START → `ST_INTRO=9`, audio STOP_ALL→5039, première frame `ade0195d` → dernier Continue → teardown **34 056 B** → Entrance `CRC=623f34e4`, arena `14095/c3882516`, jeu jouable. Déplacement, deux pickups Armor Shards, ouverture de porte. HUB SYS → EXIT sans SAVE, reset `released=18008 empty=1` et menu `0f2c9fc3` retrouvés. Enfin LOAD **effectif** du slot07 `V11/5604 B` → `ST_PLAYING=3` directement sans nouvelle intro : 30 monstres, 22 actifs, MOVE/STRAFE et automap opérationnels après reprise. Ce nouveau témoin valide **LOAD depuis MENU_MAIN** après EXIT ; il ne prouve pas un LOAD déclenché depuis le menu de mort.

**RAM / limites** : gameplay neuf à 280112/285451 ms et gameplay rechargé à 316979/321983 ms : `heap8=113568 largest8=86004` constants aux points fournis ; pas de garantie universelle sur toutes les cartes. `shapeData/mediaTexels=0x0` aux frontières START, EXIT et fin de LOAD. `NATIVEFRAME BOUNDARY-INLINE` attendu sur une rotation, sans échec dans ce segment. Aucune mort, aucun coup réellement porté par les 22 monstres, aucune capture visuelle indépendante ni SHA firmware Serial sur ce test. **Code gelé** au commit `ebba9c6586ecb8919937f8067442faac08e2a2f8`; clôture documentaire seulement jusqu'à revue/merge humain.

---

## PR #221 — PASS_TURN sur automap : PASS matériel et clôture (19 octobre 2026)

**Firmware normal `esp32-cyd` éprouvé :** code `c7faa293a702d2a259e51faa8a17b174fe896e32` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)), base `main 90cb0d054e9ec234690c27935e68a19cc805a464` intacte. [CI push #39324723379 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324723379), [PR #39324731800 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39324731800), incluant le nouveau test hôte `pass_turn_automap_host` (turn, hazard, rollback, lethal, WORLD) et le guard de routage. RAM statique normal **49 536 B**, flash **825 645 B**. Ce SHA remplace l'étiquette « dernier code testé » du précédent `bb4668b` décrit ci-dessous ; ses preuves historiques restent valides.

**Comportement utilisateur :** en automap, le bouton `PASS_TURN` **fait réellement jouer les ennemis** et laisse la carte à l'écran ; auparavant, il était ignoré. La route réutilise exactement le même `PassTurn_execute` natif que le gameplay `WORLD`, y compris l'interaction sur danger de sol type10/11 et son rollback. La présentation 3D reste filtrée pendant la carte. Les dégâts ennemis non létaux continuent de faire clignoter le fond rouge/noir avec `N DAMAGE!` ; la fermeture restaure HUD, arme, HP et armure depuis les propriétaires actuels. Un danger de sol lors de `PASS_TURN` ne repeint pas le HUD 3D : sa notification `AUTOMAPDAMAGE` ne peut être armée qu'après acceptation du tour. Aucune nouvelle allocation permanente ni boucle FPS fixe.

**PASS du vrai CYD** : `PASS_TURN` en mode carte aux séquences **14, 20–23, 26–29** ; pour chaque appui `AUTOMAP-PASS status=0`, `MONSTERTURN ORDERED-DISPATCH reason=PASS_TURN` avec `activeCount=24`. Le monstre `sprite=6` frappe et rate selon le RNG ; des `AUTOMAPDAMAGE ARM total=4/6`, `FRAME`, `DONE` puis retour au FNV canonique `ccdb8916` attestent le feedback. Pick-up Armor Shard `8→12` sous carte puis `AUTOMAP-CLOSE` suivi du HUD live `health=25/34 armor=10/23 weapon=2 ammo=38`. En restant dans l'automap, le joueur a également testé la **mort réelle** : `PASS_TURN seq=29` → `PLAYERDEATH ARM hp=0 hudPixels=0` → `LETHAL-COMMIT` → `PLAYERDEATH READY phase=death-menu-ready input=death-menu load=available` après **3010 ms** ; slot01 reconnu lisible. Mémoire stable `heap=179012 heap8=113768 largest8=86004` de 31,909 à 82,531 s. L'utilisateur conclut « Pour moi c'est clean ».

**À ne pas surinterpréter :** les `PASS_TURN` matériels étaient sur `tileTouch=none`, donc ni hazard type10/11 ni rollback n'ont été rejoués sur le CYD (seulement host/CI). Le menu LOAD est disponible et le slot lisible, sans preuve d'un chargement effectif. Pas de CRIT, pas de pixels individuels filmés, pas de SHA imprimé par le firmware. Après cette validation, **aucun changement de code avant merge**, seulement documentation puis CI du commit documentaire. `main` ne doit pas être mergé par l'agent.

---

## PR #221 — automap, feedback de dégâts natif : PASS visuel CYD (19 octobre 2026)

**Dernier code firmware normal effectivement éprouvé par l'utilisateur :** `bb4668b25be487aa80b85f8f3ac5f3871a006acc` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)). [CI push #39301322358 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301322358) et [PR #39301350182 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39301350182). Statique normal **49 536 B**, Flash **825 129 B** ; +16 B de petite mémoire de feedback automap, sans framebuffer supplémentaire. Ce jalon supplante **uniquement l'étiquette « dernier code testé »** des sections historiques P1/P2 ci-dessous.

**Usage / propriété** : ouvrir l'automap via zone tactile supérieure droite, utiliser les mouvements/rotations/select ; les tours et dégâts continuent. L'automap couvre entièrement le framebuffer : les rendus 3D des monstres, leurs topbars, bordures rouges et overlays de direction ne doivent jamais la recouvrir. Lorsqu'un monstre touche réellement le joueur, **après le COMMIT**, la carte affiche une alerte dédiée : le **fond noir pulse deux fois en rouge sombre** (0–120 ms et 220–350 ms depuis l'armement) ; un bandeau supérieur affiche `N DAMAGE!` ou `CRIT N DAMAGE!`, N étant le total santé+armure annoncé par le moteur. Après 900 ms, elle redevient noire, avec FNV de carte canonical. Une phase de pulse peut être déjà écoulée lors du premier repaint si un tour de monstre dure longtemps ; ne pas promettre deux frames visibles à chaque attaque. Les couleurs des éléments du plan sont conservées, aucune mutation de monde ni de tour n'est ajoutée par l'effet. La fermeture de la carte redessine le HUD/arme live et la vue monde ; si elle échoue, la propriété revient à la carte.

**Protocole de validation ciblé** : sur `esp32-cyd`, entrer en automap avant une riposte et capturer `[MONSTERRETAL] COMMIT ... damageTotal=N`, `[AUTOMAPDAMAGE] ARM total=N`, les `FRAME phase=0..3` qui ont pu être présentées, puis `DONE`; confirmer à l'œil l'absence de barre HUD 3D durant la carte. Après fermeture, vérifier `GAMEPLAYHUD REPAINT`, `AUTOMAP-CLOSE` puis arme/munitions conservées. **PASS réel du 19 octobre** : probe=1 `damageTotal=5`, phases `0/1/2/3`, FNV rouge `e4e48586`, noir `dbed1196`, retour `7c0cfbc6`. Probe=2 `damageTotal=4` après animation de porte, phases 2/3 et retour `ed365836` ; normal. `AUTOMAP-CLOSE hudPixels=7522` avec `REPAINT health=27 armor=8 weapon=1 ammo=12`. Confirmation utilisateur explicite de l'effet, non déduite du seul host. `[ALIVE]` à 27–47 s : `heap=179012 heap8=113768 largest8=86004` constants.

**Limites** : coups non létaux seulement sur ce SHA, cas CRIT et wrap horloge couverts côté test host, pas de test CYD simultané ni létal. Le micro-état de feedback appartient au renderer automap, pas au moteur de combat ; les fichiers de sauvegarde et le cycle RNG ne changent pas. Le diagnostic `NATIVEFRAME BOUNDARY-INLINE` observé lors de la session antérieure provient d'un garde borné de textures murales et n'est pas modifié ici. Clôture docs-only après PASS ; pas de merge automatique dans `main`.

---

## PR #221 — clôture après les deux reviews Codex : PASS CYD (19 octobre 2026)

**Dernier code testé sur le vrai classic CYD normal :** `813987e02b09c558364fba0d89b6ae4b62ca7656` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221), branche `agent/esp32-retire-desktop-canvas-text-abi`). [CI push SUCCESS #39251963619](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39251963619) et [PR SUCCESS #39251973504](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39251973504), incluant tests C réels des deux corrections et builds/audits ELF des trois profils ; normal RAM statique **49 520 B**, Flash **823 197 B**. Ce jalon post-review **remplace le statut de dernier code testé** `0482f13` décrit plus bas, dont la preuve antérieure reste valide pour les seuls parcours Pistol→Shotgun→Axe.

**P1** : le render HUD live accepte le tuple réel de mort `HP=0, weapons=0, weapon=0`, `weaponsPresent=0`, afin que le renderer natif cache l'arme sans interrompre la chute. Un joueur vivant sans armes ou une arme non possédée reste fail-closed. **P2** : le bouton tactile `WEAPON_MENU` en bas droit possède désormais son glyphe vectoriel jaune, rendu par le compositor de feedback réversible existant. Le test hôte vérifie `begin`, journal borné, temporisation **120 ms**, `restore`, framebuffer et FNV exacts ; aucun état gameplay mutable. Les deux threads de review GitHub sont résolus.

**Témoins hardware après ces modifications** : `WEAPON_MENU zone=13` ouvre directement les armes à deux reprises ; **Axe 0→Fire Ext 1**, `hudBottom=3ec7786a=expectedBottom`, puis **Fire Ext 1→Shotgun 3**, `hudBottom=e6ba2d3c=expectedBottom` ; à chaque fois `hudRepaint=yes exactBottom=yes`, `GRID-SELECT-CLOSE`, `HUB-CLOSE turnAdvance=no`. Pas de `TOUCHFEEDBACK SKIP` sur les ouvertures fournies ; cela prouve que le routage ne perd plus son feedback, sans prouver à lui seul l'apparence visuelle du glyphe.

**Régression critique de mort** : coup létal `playerHP=5→0`, `[PLAYERDEATH] ARM seq=11 hp=0 weapons=000f->0000 weapon=3->0`, `[MONSTERRETAL] LETHAL-COMMIT deathOwner=armed`, `[PLAYERDEATH] PHASE elapsedMs=836 fall=complete viewZ=6 fade=begin`, puis **`[PLAYERDEATH] READY elapsedMs=3001 frames=50 phase=death-menu-ready input=death-menu load=available`**. Le chemin chûte/fondu/menu est réussi sur le matériel. Les frames FALL individuels sont masqués dans le logging normal, pas attestés une par une. `[NATIVESAVE] READABLE-SPATIAL path=/DoomRPG-ESP32-slot01.sav bytes=5604 result=valid` constate uniquement la lisibilité du slot depuis le menu, sans prouver une action LOAD.

**Mémoire** : de 207 285 ms à 257 871 ms (~50,586 s) `heap=179028 heap8=113784 largest8=86004` constants, combats et mort inclus. Pas de `REBASE-FAILED`, de rollback d'arme ni de `HUB-RECOVER` dans l'extrait. Autres tests non présents : boutons BACK, cases non possédées, onglets INV/STAT/SYS, SAVE/LOAD réel, screenshot du HUD, lecture d'un SHA firmware dans les logs. L'ancien PASS Canvas demeure propre au code `f9d8061`.

**Processus** : clôturer par commit **docs-only** et CI verte. La PR peut repasser en revue une fois ce contrôle réussi ; seul l'utilisateur fusionne `main`. Le repo GitHub garde priorité sur les souvenirs des conversations.

---

## PR #221 — accès direct aux armes depuis le HUD : PASS CYD ciblé (19 octobre 2026)

**Code CYD testé** : `0482f13c2f62b9fc79e650a0b80bfc9695d55bd4` sur `agent/esp32-retire-desktop-canvas-text-abi`. [CI push #39246653544 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39246653544), [CI PR #39246661282 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39246661282), RAM statique **49 520 B**, Flash **823 037 B** en normal. Le PASS Canvas texte précédent reste distinct : `f9d8061`.

**Guide d'usage final** : en jeu, un seul tap dans le bas droit du HUD (munitions/boussole ; zone logique **x100..159 / y100..119**) ouvre l'écran **WEAPONS** avec grille 4×3, arme courante préselectionnée ; les armes possédées sont en couleur, les autres grisées. Un tap sur une arme possédée la sélectionne et **ferme immédiatement le menu sans faire avancer le tour** ; BACK annule sans sélection. La navigation HUB top/menu affiche exclusivement **INV/STAT/SYS** ; l'ancien onglet **WPN** est retiré. Les trois icônes de familiers 9–11 absentes des données sont affichées selon le comportement fail-closed existant ; ne pas leur inventer d'asset.

**Diagnostic causatif** : sur `45a549a5`, une sélection correcte `2→3` produisait un `REBASE-FAILED` (`firstBottom=4ad75e77`, `secondBottom=f1d77c03`) puis `GRID-CLOSE-ROLLBACK` ; le personnage gardait donc son arme précédente. La cause se trouvait dans la coexistence d'un HUD retained obsolète (arme/munitions/angle) et de la réapplication non idempotente de la boussole après un repaint complet. Le correctif `0482f13` a introduit un **instantané local depuis le PlayerState canonique** : HP, armure, arme, ammo-type (même table que le cycle d'armes), quantité et angle. Un même modèle live alimente le HUD et le sprite du weapon en vue subjective. Pas de nouvelle copie persistante, pas de mutation de player par le renderer, pas de suppression du contrôle FNV ; **la fermeture refait encore deux peintures et impose le même FNV de bas HUD**.

**Résultats matériels exacts** : tap `WEAPON_MENU zone=13`, `HUB-OPEN source=hud-ammo-compass`, puis Pistol `2→3` : deux `REPAINT weapon=3 ammo=22 angle=128`, `HUB CLOSE exactBottom=yes` avec `f1d77c03` identique à l'attendu, `GRID-SELECT-CLOSE target=3` et `HUB-CLOSE seq=2`. Réouverture `equipped=3 selected=3` ; sélection Axe `3→0`, deux `REPAINT weapon=0`, `exactBottom=yes` avec `966e71ad`, `GRID-SELECT-CLOSE target=0`, `HUB-CLOSE seq=4`. `turn=no` aux deux sorties. Quatre `[ALIVE]` entre **80,261 s** et **95,362 s**, `heap8=113784 largest8=86004` constants. Le `TOUCHFEEDBACK SKIP ... overlay-unavailable inputQueued=yes fatal=no` indique uniquement l'indisponibilité du feedback facultatif ; les deux inputs ont bien ouvert la grille. `exactHud=topbar-pending` n'invalide pas le bas exact, la barre haute est recomposée au rendu monde.

**Non couvert dans cet extrait** : visibilité subjective vérifiée par capture/inspection visuelle, case grise, BACK, arme identique, test tactile des trois onglets, SAVE/LOAD/combat/EXIT, ni impression de `shapeData/mediaTexels` ou du SHA firmware. Les nouveaux tests C/CI gardent leurs couvertures propres mais ne s'étendent pas au matériel sans log. **État daté avant reviews** : cette clôture concernait `0482f13`. La première section de ce guide documente désormais le nouveau dernier code `813987e`, son PASS matériel post-review et le processus de clôture actualisé.

---

## PR #221 — retrait du texte Canvas desktop : validation réelle CYD (19 octobre 2026)

Base `main 90cb0d054e9ec234690c27935e68a19cc805a464`, branche `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221), **dernier SHA code texte validé** `f9d8061fd342e77d4c83271075c077a470b0207a`. [CI push #39181089435 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181089435) et [CI PR #39181183706 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181183706).

**Canvas desktop ABI désormais à 4** (`init/free/setState/startup`). Le rendu texte passe par `EspNativeCanvas_drawText(DoomCanvas_t*, const char*, x, y, flags)` ; corps du raster inchangé `b4296a8f`, blitter privé `4c4a9a93`. Le moteur desktop original n'est pas modifié pour les builds non ESP32. Tests hôte + symboles ELF empêchent la réintroduction de `DoomCanvas_drawString1` dans les trois profils.

**PASS ciblé sur le vrai CYD** : Help/About 83 lignes, navigation `0→8→16→24→32→40→32→24` et BACK ; FNV stables `5f22cf6b/d0788359/9213df95/b0191189/4c944ee5/943f0b77`, menu `0f2c9fc3`. Options `0acffb35`, luminosité 75→100→25→100 via SD native et retours OK. START→intro première image `ade0195d`→sortie (+34 056 B)→Entrance CRC `623f34e4`, arena `14095 B` FNV `c3882516`, resident ready. Deux `ALIVE` jeu `heap8=113584 largest8=86004` à ~38,7 et ~43,7 s ; `shapeData/mediaTexels=NULL`. L'extrait n'a ni header boot `exports=4` ni SHA embarqué, ni SAVE/LOAD, combat ou EXIT. **Ce témoin reste attaché au code texte `f9d8061`, pas à un firmware UI ultérieur.**

Le jalon B (grille d’armes depuis le HUD, retrait de WPN et fermeture après sélection) a un **premier PASS matériel** sur `0482f13`, puis un **PASS matériel post-review** sur `813987e` détaillé en tête du guide.

---

## Animation d'ambiance native — PR #220, régression post-review validée sur CYD (19 octobre 2026)

[PR #220](https://github.com/Kharn27/DoomRPG-RE/pull/220), base `main` `16155aec8e741151c5f057e95c7fe395a15521e8`.
**Dernier commit de code** : `5b0439f801532cf070d8dae57f13a7345d0eea29`, [CI SUCCESS #39179286818](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39179286818) (56 étapes). Les deux P2 de review sont corrigées ; **la session CYD post-review a été jugée OK par l'utilisateur**, avec limites ci-dessous. L'ancien PASS de respiration rouge était sur `3b8c2135bc2f4307eaa0deb633f7314c93ea1c27`. La PR peut être remise en Ready for review pour le merge humain.

La présentation **reste pilotée par les changements de phase, pas un FPS permanent**. Les sprites immobiles éligibles utilisent la politique `esp_native_ambient_sprite.h`, avec retraitement des animations fixes interdit. Pour les voyants, l'overlay natif des lignes doit être actif *également dans `renderAmbient`* : sinon une porte déverrouillée retombe visuellement sur la texture immutable rouge, ou un rendu sur porte ouverte échoue. Le wrapper `EspNativeGameplayFrame_renderAmbient` dans `esp_native_dynamic_line_render.c` préserve cette frontière.

**Cadences finales** (champs en `esp_native_wall_indicator_animation.h`) : rouge/verrouillé logique 9, `0,0,1,2,3,3,2,1` à 360 ms par phase, respiration **2,88 s** ; vert/déverrouillé logique 10, `0,1,2,3` à 144 ms par phase, **576 ms**. Ce sont des indices dans les quatre textures physiques PAK, sans création d'assets. Le masque de voyants visibles et l'heure d'échantillonnage sont publiés uniquement après le raster mural réussi ; la comparaison des phases absolues décide du prochain rendu. Une action de navigation ne rallonge donc pas le cycle. Jeu/RNG/world/activation jamais mutés par le simple redraw.

**Corrections P2 post-review, CI + régression hardware ciblée** : la famille monstre sous-type 4 anime les frames 0/3 en ~250 ms (les autres monstres en ~4 s) sans mutation de l'état ; les témoins `ambientCandidates` / `ambientFastCandidates` / `ambientRapidCandidates` sont désormais comptés **après écriture effective de pixels** dans `drawAt` et non à l'admission de BSP. Les copies CROSS et sprites glow utilisent leurs compteurs de pixels respectifs. En l'absence de sprites rasterisés et de voyant visible, aucune re-présentation idle ne doit être déclenchée ; les actions restent indépendantes de l'horloge. Ces chemins spécialisés sont prouvés par tests hôte/CI ; le dernier log CYD ne démontre pas individuellement chaque cas de culling ni la cadence Phantom.

**Playtest normal CYD sur le code antérieur** : armor shards et flamme visibles animés, vert durable après EV_UNLOCK dans un essai précédent ; utilisateur approuve le rouge ralenti sur la révision `3b8c2135`. Déplacements, dialogue, pickups et ouverture/fermeture dans le dernier journal ; `heap8` stable à `110216` sur les dernières mesures, plus grand bloc `86004`. `shapeData` / `mediaTexels` NULL, 21 TU desktop toujours exclues. Absence de FAIL limitée aux extraits fournis, pas de garantie sur toutes les cartes. Voir [PORTING_STATUS.md](PORTING_STATUS.md) pour les limites détaillées.

**Régression après corrections P2 sur le CYD** : « Ça m'a l'air ok :) ». Logs `esp32-cyd` avec MOVEs, TURN, dialogue opcode 26 et fermeture, pickups et flashes, sans `[AMBIENT] FAIL` visible dans l'extrait. Entre `[ALIVE] uptime=228293` et `268626 ms`, `heap8=112640 largest8=86004` constants (environ 40 secondes). Les tours de monstre observés ont `activeCount=0`, donc il **n'y a pas de test matériel de l'animation subtype 4** dans ce segment : ne jamais déclarer ce chemin matériellement éprouvé. La CI du code corrige le contrat et les tests hôte. Pas de nouvelle modification de code après ce PASS.

**Reprise après merge** : vérifier le SHA GitHub réel de `main`, et relire `PORTING_STATUS.md`, ce guide et les dernières notes avant tout nouveau `agent/*`. Ne pas modifier la mécanique de combat à l'occasion de ce jalon d'animation ; investiguer séparément le spam `[NATIVESPRITE] CROSS` en idle si un nettoyage des logs est choisi.

---

## Utilisation et validation du firmware courant — PR #219 (18 octobre 2026)

La prise en main et les commandes actuelles sont dans
**[README.md](README.md)** (PAK, flash normal, menu, jeux,
sauvegardes V11, luminosité et HUB). Les détails matériels et
mesures à jour sont dans **[PORTING_STATUS.md](PORTING_STATUS.md)** ;
le design invariant est dans **[ARCHITECTURE.md](ARCHITECTURE.md)**.
Les anciens lots A–D avec leurs SHA/CRC et leurs limites sont
conservés dans [l'archive #219](archive/PR219_DESKTOP_RETIREMENT_MILESTONES.md).
Les sections datées #218 et antérieures ci-dessous sont
**des archives de décisions**, pas des propriétaires runtime.

**Dernier SHA code #219** :
`a59554ed524502d02dbab69149777a94050b0a26`
([CI #39162920720 SUCCESS, 55 étapes](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39162920720)).
`Game_t` n'est plus alloué (`Game=0`), le générateur
`DoomRPG.c` desktop est retiré, le runtime ne lit pas ZIP et
le pont Canvas exporte **cinq** fonctions, contre six avant.
`DoomCanvas_drawImageSpecial` est privé et son corps de rendu
est inchangé. Le label `Loading...` est passé sous forme
d'un tableau `char[]` local à la signature historique.
Les trois warnings de chaîne `BACK/UP/DOWN` de Help/About
restent **connus** en CI pour ce SHA ; ne pas les éliminer
par cast silencieux.

**PASS CYD réel ciblé** : Help/About 83 lignes, défilements
jusqu'au décalage 32 et retour correct ;
Options puis BACK ; START, intro
(six taps dans le dernier extrait car premier texte achevé
naturellement), dispose 34 056 B, Entrance
`FRESH-VISIBLE` et resident gameplay prêt. FNV :
menu `0f2c9fc3`, Options `0acffb35`, première image
d'intro `ade0195d` ; en gameplay,
`heap8=113816 largest8=86004` stables.
`shapeData/mediaTexels=NULL`.
Le dernier extrait n'inclut **pas** son boot, donc ne prouve
pas directement l'affichage `exports=5` sur la carte ;
il ne rejoue pas non plus LOAD, EXIT ou combat.
Ces derniers chemins possèdent des preuves matérielles
antérieures dans l'archive, non extrapolées au nouveau SHA.
Le firmware ne journalise pas son empreinte SHA.

Pour confirmer une future révision :
```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

Contrôler les premiers logs `Game=0` et `exports=5`,
SD/PAK, le FNV menu, un cycle Help/About/Options, l'intro,
puis les invariants et la mémoire en jeu.
`esp32-cyd-bringup` et `esp32-cyd-trace` ne
remplacent jamais le test normal. La CI vérifie
toujours les 21 TU C desktop rejetées, les symboles
retirés, et les trois builds normaux/diagnostiques.

---

## Historique PR #218 — luminosité native et retrait du keybinding desktop (état daté du 18 octobre 2026)

> **Archive historique** : les nombres de fonctions Game et les états
> « à faire » de cette section étaient exacts au SHA #218 mais sont
> remplacés par le statut #219 ci-dessus. Ne pas les appliquer au
> firmware courant.


**Base `main`** :
`8a9c28940b03ab1ee10d5cdc720a26b6f08cbb4e` ;
branche `agent/esp32-native-backlight-options`,
[PR #218](https://github.com/Kharn27/DoomRPG-RE/pull/218).
**Dernier SHA de code validé sur le vrai CYD classic** :
`3c36f7544e537ec96f77c7fa077b66636cd6db0f`.
[CI SUCCESS #39127502174](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127502174)
et [#39127499576](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39127499576)
(host, `esp32-cyd`, bringup, trace, ELF).
Le test matériel transmis couvre boot + Options/Luminosité + Load Game slot09
et déplacements/combats ; il valide cette frontière, pas tout Doom RPG.
L'utilisateur merge lui-même après review.

### Utiliser le réglage sur la carte

1. Flash normal : `cd ESP32 && pio run -e esp32-cyd -t upload -t monitor`.
   À l'initialisation, `PlatformVideo_begin` installe le PWM
   **GPIO21 actif HIGH**, 5 kHz/8 bits, canal 7, valeur initiale
   **100 %** ; puis `SD.begin` et
   `EspNativeConfig_loadAtBoot(sdReady ? 1 : 0)`.
2. Naviguer **MENU_MAIN → Options** (deux taps relâchés sur Options),
   puis **LUMINOSITE** (deux taps relâchés sur sa carte).
   Dans le sous-menu du rail droit, **un tap** choisit
   25, 50, 75 ou 100 %. La carte courante est soulignée
   par le focus rouge. BACK du sous-menu est à un tap ;
   Back d'Options demande deux taps et ramène au menu principal.
   INPUT et SOUND restent désactivés.
3. Le fichier persistant est exclusivement
   **`/DoomRPG-ESP32.cfg` à la racine de la microSD**,
   non `Config`, non `.sav`, non le `.pak` et non le ZIP.
   Format : **12 B**, `DRCF`, version 1, pourcentage (25/50/75/100),
   réservés zéro et checksum FNV-1a LE32.
   Aucune option PC, souris ou manette n'est migrée.
   **Premier boot sans fichier** : c'est valide, 100 %,
   aucun fichier créé automatiquement.
4. Une sélection différente commence par
   `[NATIVECONFIG] SAVE result=committed version=1 percent=75 ...`,
   puis `[BACKLIGHT] SET percent=75 duty=191/255`.
   Écriture : `.cfg.tmp` puis read-back + `.cfg.bak` puis
   renommage et relecture. Si SD en erreur, **pas de
   changement PWM** ; si primaire absente/invalide
   mais backup valide, chargement backup ; sinon
   défaut sûr 100 %. Le loader ne lit jamais une
   entrée desktop `Config` v23.
5. Débranchement/rebranchement réapplique le fichier
   au début du boot. Le **PASS de restauration réellement
   montré** est celui de 50 % sur la première révision du
   sous-menu : `LOAD source=primary ... brightness=50`.
   Le dernier SHA démarre aussi avec fichier valide à
   `brightness=100`, puis enregistre correctement 75 %.
   **Un redémarrage après le changement à 75 % n'a
   pas été fourni** ; ne pas lui attribuer un PASS fictif.

### Ce qui a été désengagé, et ce qui reste

- Le firmware ESP32 ne compile pas `src/Game.c`. Son pont
  `esp_legacy_game_bridge.c` ne possède plus que **3**
  fonctions de compatibilité :
  `Game_init`, `Game_unloadMapData`, `Game_activate`.
  `Game_loadConfig`, ainsi que les lecteurs desktop
  `File_readByte` et `File_readInt` sont retirés,
  anciens tests et audits positifs remplacés.
- Les trois tableaux de configuration clavier
  `keyMapping[12]`, `keyMappingTemp[12]`,
  `keyMappingDefault[12]`, plus leur fonction
  `DoomRPG_setDefaultBinds`, ne sont plus dans
  les TU ESP32. Leurs **1584 B** sont récupérés
  en stockage statique. Le décodage souris/clavier/manette
  de `src/DoomRPG.c` n'est pas lié et ce fichier reste
  référence du port desktop, intact.
- Le toucher sur classic CYD utilise
  `platform_input.cpp`, les dispatchers UI et
  `esp_native_gameplay_input.c`. Le lecteur
  natif de ressources PAK `Render_loadMappings` est
  **maintenu** ; ne pas confondre mappings de textures
  avec key bindings.
- L'audit ELF
  `--require-retired-doomrpg-keybinds` vérifie
  que les six symboles desktop sont absents des
  owners et du binaire final sur les trois profils.
  `desktop_keybind_retirement_host.py` couvre
  les frontières touch/mappings, et
  `native_config_host.py` valide stockage simulé,
  version, corruption, redémarrage et rollback.
  Ils ne remplacent pas les logs réels de la carte.

### Mesures et critères matériels clos

Le firmware normal passe de **51072 à 49488 B**
de RAM statique (**1584 B économisés**), et de
**821881 à 821285 B** en flash (**596 B économisés**).
`heap8` post-mappings progresse de `153308`
à `154892`, `largest8=110580`.
Après changement SD : `154692` (delta
de -200 B dû à l'utilisation SD, observé avant/après retrait).
Sur le gameplay restauré du slot09 :
`heap8=113592`, `largest8=86004` stables.

Trace du 18 octobre, même firmware :
`[NATIVECONFIG] LOAD source=primary ... brightness=100`,
`[OPTIONSBRIGHTNESS] SELECT percent=100->75`,
`[NATIVECONFIG] SAVE ... percent=75`,
`[BACKLIGHT] SET percent=75`,
BACK enfant puis parent, `[NATIVESAVE] LOAD ... version=11
bytes=5604 map=1`, `V9-SPATIAL-STAGE ... exact=yes`,
`[ENGINESESSION] RESUME-VISIBLE map=1`.
Les taps monde confirmés incluent `TURN_LEFT`,
`TURN_RIGHT`, `STRAFE_LEFT`, `STRAFE_RIGHT`,
`NEXT_WEAPON`, `SELECT`, `FORWARD`.
Attaques et ripostes commit, monté de niveau 1→2
avec popup/tap, gib et drop natifs présents.
`shapeData==NULL`, `mediaTexels==NULL`
sur les frontières contrôlées ; aucun avertissement
de divergence RNG dans ces logs.

**Statut : merge-ready sous réserve de la review**,
clôture post-hardware en commits **docs-only**.
Pas de nouveau code après les logs de PASS.
En cas de nouveau commentaire review impliquant un changement
de code, refaire la CI et un test ciblé sur le CYD :
la validation matérielle ne se transmet pas
automatiquement à une variante non flashée.
Ne pas merger dans `main` sans demande explicite.
Au prochain jalon après merge, lire le nouveau SHA de
`main` et ses deux documents de référence.

---

## PR #217 — follow-up de code review : Options aligné sur MENU_MAIN (16 octobre 2026)

Après la clôture initiale `7c866696`/docs `909e7e37`,
la review Codex GitHub a identifié un P2 réel :
`paintOptionsBounded()` composait le logo 102×120 à `x=29`
(car il le centrait dans 160px) tandis que le menu principal
l'affiche à `x=0`. Le rail `x=102..159` masquait sa droite.
**Nouveau SHA de code :**
`e4d0d03844ebfbd431318b8b1e0c9f2936c5d961`.
Le painter Options utilise désormais exactement
`DOOMRPG_CANVAS_X + DOOMRPG_ESP32_MAIN_MENU_DASH_LOGO_X`,
comme MENU_MAIN, sans modifier y/w/h ou les quatre boutons.
Le test hôte vérifie explicitement l'égalité des destinations
`logoDst` dans les deux renderers et interdit le recentrage.

Il s'agit d'une **nouvelle frontière de code** : ne pas
présenter les photos précédentes comme un test matériel de
cette variante. Pour validation sur le classic CYD normal,
ouvrir MENU_MAIN → OPTIONS et vérifier que le logo occupe
la même zone gauche `x=0..101`, puis BACK. Les autres
limitations audio et gameplay listées ci-dessous subsistent.
Seul l'utilisateur merge dans `main`.

---

## PR #217 — clôture et mode d'emploi du menu DOOM / terminal (16 octobre 2026)

Base réelle `main 4434e47a36b70826c401fc17a8b24d371789098c`,
branche `agent/esp32-retire-canvas-sound-abi`,
[PR #217](https://github.com/Kharn27/DoomRPG-RE/pull/217).
**SHA code définitif de ce lot :**
`7c866696f4ce1d263b4a514544d7f83c06146d27`.
[CI du SHA : SUCCESS (51 étapes)](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38877111031) ;
le retour utilisateur du 16 octobre autorise la clôture documentaire
et la préparation au merge, **sans demander à l'agent de merger**.

### Rendu MENU_MAIN : contrat désormais retenu

En logique 160×120, le logo source PAK **108×74** est copié vers
`SDL_Rect{x=0,y=0,w=102,h=120}`. Il est donc aligné **au bord haut**,
occupe toute la hauteur et est **volontairement déformé** ; ne pas
« corriger » son ratio sans nouveau retour visuel. Aucun encadrement
ni montage rouge autour du logo. Le panneau droit, seul habillé,
commence à `x=102` et contient les boutons `START`, `LOAD`,
`OPTIONS`, `HELP` : `x=104..157`, hauteur 20, `top=13+25*i`
pour `i=0..3`. `native_main_menu_160x120_layout.h`
définit la géométrie partagée par dessin, sélections, touch gate,
hitboxes de debug, Options Back et retour `NO SAVE`. La carte
reste neutre jusqu'au premier tap, devient rouge armée, puis
le **second tap après relâchement** confirme ; la logique
d'action/touch existante ne change pas.

### Terminal et code d'accès

L'owner permanent `esp_native_gameplay_password.c` dessine
l'en-tête de question sur deux lignes, un séparateur unique,
un champ de saisie en creux (sans les deux anciens traits
rouges isolés), et un keypad natif 3×4 avec touches différenciées
DEL rouge / VALID vert. Les seules étiquettes déplacées sont
DEL et VALID (`y+5` au lieu de `y+2`) ; rectangles tactiles
inchangés. Un curseur bloc 5×9 (ligne `y=32`) clignote
toutes les 450 ms dans le chemin modal résident, à la suite
du code saisi, sans relecture des glyphes ni tour supplémentaire.
Les 5×9 pixels sont modifiés dans le framebuffer, puis
`Esp32PlatformVideo_present()` est appelé normalement ;
ne pas confondre ce rafraîchissement logique borné avec
un transfert matériel partiel.

### Preuve et test en cas de nouvelle révision

Le dernier firmware avant documentation compile dans les profils
`esp32-cyd`, `bringup` et `trace` ; les tests hôte
`ESP32/test/native_ui_doom_polish_host.py` et
`native_audio_handoff_host.py` ainsi que les gardes
compiledb/ELF passent. L'ancien hardware PASS audio
`b6711e666965dfa7efb2017d18d6cff3ab68b5fc` a prouvé
intro/Entrance/EXIT et les invariants mémoire, mais
**n'est pas un essai matériel du logo final 102×120**.
Le retour visuel utilisateur accepte le jalon pour merge,
sans nouveau Serial/capture indexé au SHA final.

Si le layout doit encore bouger, tester sur carte réelle uniquement
en configuration normale :

```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

Sur les logs, repérer `[MAINOPAQUE] TARGET` indiquant
`logo=102x120@0,0 stretched=yes unframed=yes`,
puis vérifier les quatre doubles taps et Options→Back,
LOAD `NO SAVE`, le champ code et son curseur. Les FNV
de framebuffer seront nécessairement différents des étapes
historisées. Audio : le nouvel `EspNativeAudioIntent_stopAll()`
et le PLAY 5039 utilisent encore un backend **silent**,
sans FIFO ni sortie sonore réelle ; ce chantier sera testé
ultérieurement. Ne pas réintroduire de ZIP runtime, de
`shapeData` ou `mediaTexels`, ni de source desktop
compilée. Pour tout prochain milestone après merge, relire
le vrai `main` et ses SHA de référence.

---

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

## PR #216 — état du firmware natif et retour d'impact (16 octobre 2026)

**Firmware normal `esp32-cyd` joué sur CYD :**
`3361cdd1d4208f69c9d9eb12c41207b9016f1ac4`, depuis
`main 0ca15d756c2c6a64a5b4bc6b3e2b0ec89d83b7bd`.
[PR #216](https://github.com/Kharn27/DoomRPG-RE/pull/216) ;
[CI push PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822809348) /
[PR PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822814390).
La copie générée de `DoomRPG.c` sert encore d'artefact de
vérification, mais **aucune TU desktop C générée n'est liée** ;
la racine `doomRpg` et les fonctions de sortie/cleanup vivent
dans `ESP32/src/engine_stubs.c` (durée process).

### Frontière native du combat

- `MONSTERATKVIS` présente les poses de tir et revient à idle ;
  la **dernière pose idle réellement présentée** publie
  `completedProbe` dans le même passage, sans bail
  `final-idle` de 500 ms supplémentaire. Pour les familles à trois
  tirs, les phases *intermédiaires* gardent leur cadence ; un
  projectile 204 actif impose une dernière frame de CLEAR réussie.
  Une frame non présentée ou altérant le RNG est refusée/retry,
  sans autoriser prématurément le COMMIT.
- `MONSTERRETAL` reste seul responsable du commit HP/armure,
  des RNG gameplay et de la décision létale ; le `MONSTERTURN`
  maintient un seul probe en vol. Le `DAMAGE` non létal
  regroupe **message + contour rouge + première bande de direction**
  dans une frame physique, après le commit et le traitement de
  mouvement du passage courant. Le début réel de la lease de
  1200 ms du message et de 500 ms du contour est mesuré au présent,
  pas à l'intention. Décès/pièges/barils hors de ce regroupement.
- `MONSTERACTIVESEQ` exécute au maximum **un membre vivant
  entier par service**, et sauvegarde l'ordinal/préfixe ordonné
  jusqu'au prochain passage de loopTask. `isBusy()` bloque
  touches et intentions déjà en attente tant que le tour n'est
  pas clos. Aucun `delay`, aucune nouvelle task, aucun nouveau
  buffer map-wide. Le budget est une limite d'actions complètes,
  pas un plafond en microsecondes.

### Reproduction et preuve

```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

Sur `/intro.bsp` / Entrance, reprendre le checkpoint près de la
porte `line=396`, SELECT pour l'ouvrir, laisser attaquer
`sprite=157 subtype=0`, puis PASS_TURN. Les logs validés
pour ce firmware montrent le `STEP phase=final-idle phaseMs=0`,
`COMPLETE finalIdleHoldMs=0`, `MONSTERRETAL COMMIT`,
`DAMAGECUE ON redBorder=visible presented=1` **avant**
`MONSTERACTIVESEQ COMPLETE` : le composeur reçoit désormais une
opportunité de rendu entre les autres membres. Préflight du RNG
`rngRollback=yes` ; dégâts réels `HP 30→26→22` et
armure `20→17→15`. Les `[ALIVE]` disponibles donnent
`heap8=112320 largest8=86004` inchangés. L'utilisateur constate
une amélioration nette, mais ne revendique pas une cadence parfaite.

**Défaut encore ouvert :** sous charge `DAMAGECUE DONE`
`onMs=272/120 gapMs=281 delayed=yes` puis
`onMs=321/120 gapMs=237 delayed=yes` ; malgré un
`VIEWFLASH targetMs=500`, expiration à `675/681ms`.
Ne pas reporter `nominalOnMs=85 nominalGapMs=45` comme temps
physiques atteints. Le prochain jalon doit auditer la durée des
transactions de membre/renderer et établir des opportunités de
service UI réellement bornées ; ne pas accélérer arbitrairement
les tirs 3-shot ni retoucher le RNG.

**Limites de couverture :** ce playtest est un PASS ciblé
porte/riposte/ordonnancement/heap, pas un nouveau test
SAVE→LOAD/EXIT sur ce SHA, ni une preuve de parité frame-à-frame
desktop, de projectile Malwrath physique ou de `Config present=yes`.
Le test hôte de `monster_active_sequence_budget_host.c` valide
la politique du budget, tandis que les logs du vrai CYD valident
l'ordre de présentation ; ne pas intervertir leurs preuves.

**Clôture :** après le dernier SHA de code joué, seules des
modifications documentaires sont admises avant merge utilisateur ;
nouveau jalon de timing sur une branche `agent/*` issue du prochain
`main` réellement fusionné. Ne pas merger automatiquement.

---


## Config key bindings natifs : premier lot PR #216 validé sur CYD (15 octobre 2026)

Branche `agent/esp32-own-config-keybinds`, code firmware
`8436de9caa83c8b3efd1d3d39fbc340c5293c89f`,
[PR #216](https://github.com/Kharn27/DoomRPG-RE/pull/216).
Les 3 tableaux process-lifetime `keyMapping`, `keyMappingTemp`,
`keyMappingDefault` (12 × 44 B chacun) et
`DoomRPG_setDefaultBinds` résident désormais dans
`esp_legacy_config_mappings_startup.c` au lieu de la copie
`DoomRPG.c` générée. Le source desktop reste inchangé.

Le script `build_engine.py` rejette toute dérive CRC ou
textuelle du tableau de defaults et du corps de reset.
Le test hôte `python3 ESP32/test/doomrpg_config_binds_host.py`
compile les définitions native et desktop et exerce 8 192
modifications/restaurations de la map. Le contrôle
`tools/audit_desktop_elf.py --require-native-doomrpg-config-binds`
vérifie compiledb et la propriété native, sur trois
environnements. `COMMON` objet GCC Xtensa est légitime pour
les états non initialisés, la **définition finale doit être BSS**
et unique. [CI push PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38747810890)
et [PR PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38747821709).

Le vrai CYD normal a démarré : `Config file present=no`,
`CONFIGMAP READY`, menu `522dc605`, chargement V11 slot07
CRC/runtime/états spatiaux identiques, déplacements/portes/
combat/FX/pickup/retour EXIT opérationnels ;
`heap8=112328 largest8=86004` constants pendant le gameplay.
Exit sans sauvegarde, resident vidé, menu rétabli.
**Ne pas déclarer le chemin `Config present=yes` validé** :
la lecture positive n'a pas été exercée sur la dalle/SD.
Les logs attestent des présentations de frames, mais aucune
comparaison visuelle pixel à pixel. Le correctif CI post-code
n'a pas modifié le firmware. Ce lot est accepté ;
tout nouveau lot de code sur #216 réclame un nouveau PASS
matériel et une clôture documentaire propre, distincte.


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



## Lecteurs RWops de Config — extraction native (15 octobre 2026)

Code testé `eaa915aacf5171dbd118758ab33bb402f9f9edee`;
[CI PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38717722550).
`src/esp_doomrpg_config_read.c` est maintenant propriétaire
des deux corps identiques au desktop `File_readByte` et
`File_readInt`. Suppression des corps du `DoomRPG.c` généré
avec garde d'empreinte/égalité du générateur et contrôle de
l'ELF (exactement 2 exports dans la TU native, zéro dans le généré).
Preserver `char` signé, `SDL_SwapLE32`, et la sémantique SDL_RWops :
**ne pas prétendre avoir corrigé les lectures courtes ou NULL**.

Tests locaux reproductibles :
```sh
python3 ESP32/test/doomrpg_config_read_host.py
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```
CI : parité hôte 4 096 appels, 8 194 octets, profils
normal/trace/bringup PASS. Vrai CYD normal : boot, absence
de Config traitée correctement, LOAD V11 slot07 via le HUB,
restauration exacte des overlays et activation, gameplay,
attaques et ripostes avec RNG probes intacts, RAM stable,
`shapeData/mediaTexels=NULL`. **La trace indique
`Config file present=no` : aucun fichier Config réel n'a
été lu physiquement.** Ce PASS couvre l'intégration et
l'absence de régression sur ce chemin, pas un parse physique
de Config présent. Si un futur test utilise un Config réel,
valider sa lecture sans modifier le fichier de sauvegarde.
Le renderer signale toujours `LEGACY_GUARD/SPAN_OOB/RECOVERED`,
hors périmètre du lecteur binaire. Pas d'autre changement
de firmware après cette validation.


## RNG provider extracted — hardware PASS (15 October 2026)

Permanent owner: `esp_doomrpg_process_rng.c`. Four exact legacy
functions and process-lifetime hidden globals `_seed` and
`resetRand` moved out of generated DoomRPG.c. Generator pins CRC
and body parity. Byte/int replay guard unchanged.
Code `a7968169a0af2e2ad93322214547089102b2d292`,
[CI PASS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38714139429):
12,000 RNG operations per scenario across 4 initial ticks,
reservation and rollback, word/byte boundary, three builds and ELF.

CYD PASS: LOAD V11 slot07, hundreds of actions, combat,
multi-hit sprite286 `rngExact=yes`, save slot06,
Entrance full 6/6 secrets and 30/30 monsters; transition to Junction.
Real `MONSTERMOVERNG next=127->0 prepared=1` followed by
`COMMIT reservation=consumed-by-live-move`.
Heap and null legacy map invariants preserved.
Repeated compact renderer `LEGACY_GUARD/SPAN_OOB/RECOVERED`
remains unresolved. This is a scoped, non-exhaustive RNG proof.
Run `python3 ESP32/test/doomrpg_process_rng_host.py` and flash
normal `pio run -e esp32-cyd -t upload -t monitor` for regression.


## Process clock natif : validation CYD (15 octobre 2026)

Base du lot : `main e99286b9dc1c3a120f24f76ed3741ee22cc6be0c`,
branche `agent/esp32-extract-doomrpg-process-clock`, commit de code
`d757502976f3eaaa37e5bf28bc8dd63c7e9c002a`.
`esp_doomrpg_process_clock.c` possède les corps intacts de
`DoomRPG_GetTimeMS` / `DoomRPG_GetUpTimeMS` ainsi que
`basetime` ; le générateur les retire strictement de `DoomRPG.c`.
**Ne pas réinitialiser basetime** à l'ouverture d'une carte ou au LOAD ;
respecter la sentinelle zéro et les ticks SDL Uint32.

Validation reproductible :
```sh
python3 ESP32/test/doomrpg_process_clock_host.py
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```
[Test CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38711767983) :
10 000 pas hôte d'horloge en ordre mixte, trois profils compilés,
audit `--require-native-doomrpg-clock` (définitions et BSS).
CYD réel normal : START→intro→Entrance→LOAD slot07, déplacements,
rotations, dialogues, portes, pickup, attaque/riposte de sprite5,
HUB SYS EXIT vers MENU_MAIN `522dc605`, reset résident vide.
LOAD restaure monster/topology/position/activation FNV ; heap8
`112328` stable après LOAD puis `111184` avec contexte dialogue ;
`shapeData/mediaTexels=NULL`. Pas d'écriture SAVE.
Le renderer compact `LEGACY_GUARD/SPAN_OOB` reste un incident
indépendant et ouvert ; ne pas confondre recovery et résolution.
Cette documentation ferme **le lot horloge seulement** ; les commits
RNG ultérieurs imposent une nouvelle validation matérielle.


## Extraction DoomRPG — présentation SDL/clip native (CYD validé le 15 octobre 2026)

La famille de sept méthodes **réellement liées** de présentation
`DoomRPG_setClipFalse/True`, `DoomRPG_setColor`,
`DoomRPG_setFontColor`, `DoomRPG_fillRect`,
`DoomRPG_drawLine` et `DoomRPG_flushGraphics` a un propriétaire
permanent : [`src/esp_doomrpg_presentation.c`](src/esp_doomrpg_presentation.c).
Le script [`scripts/build_engine.py`](scripts/build_engine.py)
contrôle les corps adaptés (CRC + égalité exacte) et enlève ces sept
définitions de la **copie générée** de `DoomRPG.c`.
L'original desktop reste intact. Aucun framebuffer supplémentaire ;
le raster utilise le contexte SDL/CYD existant et le framebuffer
**160×120 RGB565**, avec son clip et les couleurs habituelles.
`drawRect` et `drawCircle` n'étaient pas parmi les exports liés
identifiés : **ne pas les compter comme migrés**.

Vérification hôte :

```sh
python3 ESP32/test/doomrpg_presentation_host.py
```

Le test compare les vraies définitions adaptées aux sources natives
et exerce **1 600 opérations déterministes** de clip, rectangles,
lignes, changement de couleur/font, flush et sentinelles dans un
simulateur SDL/RGB565. Pour le binaire, compiler les trois profils
`esp32-cyd`, `esp32-cyd-trace`, `esp32-cyd-bringup` et utiliser
l'audit `tools/audit_desktop_elf.py` avec
`--require-native-doomrpg-presentation` (intégré en CI).
Dernier code testé `1840009295909088f97d94b806320585ef832e41` ;
[CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38693375415).
Pour flasher le **profil RAM de référence** sur classic CYD sans PSRAM :

```sh
cd ESP32
pio run -e esp32-cyd -t upload -t monitor
```

La validation matérielle de l'utilisateur couvre les transitions
UI et MAP_INTRO, les dialogues et le monde, les déplacements/rotations,
l'attaque des monstres, le chain-blast de trois barils, les effets
visuels et SAVE V11 / LOAD. Test post-trigger utile à conserver :
après ouverture de porte `line=87`, activation
`sprite=10 activeCount=21` ; SAVE slot07 à `1632,992 / 192`
(dos au monstre) puis LOAD et un PASS_TURN **sans rotation**.
`activation FNV aca2058f` et `monster FNV 966ac091` sont
restaurés ; le monstre `sprite=10` attaque avec
`DAMAGECUE side=BACK`. `shapeData/mediaTexels` restent NULL et
`heap8=112128 largest8=86004` dans ce passage.

**Portée limitée** : une même activation après LOAD n'établit pas
que tous les monstres SHOW par trigger sont restaurés correctement.
Les protections `NATIVEFRAME LEGACY_GUARD/SPAN_OOB/RECOVERED`
restent un problème de renderer compact distinct. Tests hôte,
CI et playtest ne prouvent pas la parité absolue des pixels,
ni une accélération. La présentation ne doit pas être utilisée
pour réintroduire un framebuffer ou la dépendance ZIP runtime.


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

## Matériel et stockage

- **ESP32-2432S028R classic CYD**, 4 MB flash, sans PSRAM ; écran ILI9341 320×240, touch XPT2046, carte microSD.
- Framebuffer logique 160×120 RGB565 (38 400 octets), présentation nearest-neighbor ×2.
- Fichier runtime obligatoire sur SD : `/DoomRPG-ESP32.pak`.
- `/DoomRPG.zip` n'est utilisé que comme source/référence pour la génération ; **aucune lecture ZIP en jeu**.
- L'audio est hors périmètre de priorité immédiate. Ne pas déplacer la mémoire graphique vers des buffers map-wide.

## Build, flash et logs

À partir de `ESP32/`, environnement normal (celui à tester sur le vrai CYD) :

```sh
pio run -e esp32-cyd
pio run -e esp32-cyd -t upload -t monitor
```

Selon le poste, PlatformIO peut être invoqué avec `platformio` au lieu de `pio`. La cible d'upload configurée dans le projet peut dépendre du port série (historique : `/dev/ttyUSB0`).

`esp32-cyd-bringup` sert aux diagnostics/probes supplémentaires ; **ne pas** tirer de conclusions RAM production à partir de ce profil. La vérité matérielle vient du boot et des interactions réelles, via Serial.

### Diagnostic d'un incident gameplay

`esp32-cyd-trace` hérite de **la production** : même layout, optimisations
release, stockage et propriétaires. Il active TRACE sans définir
`DOOMRPG_ESP32_BRINGUP_PROBES`, sans overlay tactile et sans probes de startup.
Les écritures Serial modifient le timing : ce n'est ni un benchmark ni une
preuve d'identité du firmware normal. Bringup reste un diagnostic plateforme,
avec d'autres layouts et un démarrage différent, pas un simple « mode debug ».

Les anciens profils `esp32-cyd-story-teardown-probe` et
`esp32-cyd-divider-probe` et leurs blocs firmware sont retirés. Leur couverture
utile est exercée par `test/diagnostic_profiles_host.py` : vrais formatter,
story-hand et `DoomCanvas_free`, I/O image/cleanup intro mockés. Pas de preuve
PAK ou d'équivalence heap ESP32 apportée par ce test hôte.

Pour l'incident zombie actuel, `DOOMRPG_ESP32_TRACE_SPRITE=106` dans
`platformio.ini` sélectionne **l'index immuable du sprite de la carte**, pas
son subtype ni son ordre d'activation. Changer uniquement cette valeur pour
un autre incident, sans créer d'environnement par monstre. `[SPRITETRACE]`
observe les données déjà lues par le renderer : position projetée, tile et
flags topology, pose, caméra, preview, admission hidden/BSP/candidate,
near/backface/clip/frame/span failure ou raster avec nombre de pixels.
`result=rasterized pixels=0` n'est pas une preuve d'affichage visible ; un rejet
ou une frame réussie ne suffit pas à diagnostiquer un rollback gameplay.
Les déplacements commis et décisions de chaque membre deviennent également
visibles via les logs TRACE existants. Aucun buffer ni owner persistant ajouté.

Depuis `ESP32/` :

```sh
pio run -e esp32-cyd-trace
pio run -e esp32-cyd-trace -t upload --upload-port /dev/ttyUSB0
pio device monitor --port /dev/ttyUSB0 --baud 115200
```

Fermer tout autre lecteur Serial avant le monitor. Vérifier au boot
`[TRACEPROFILE] production-path sprite=106 ... bringup=no`, puis charger la
sauvegarde existante près du zombie **sans la réécrire**. Capturer la sortie
depuis LOAD, tous les tirs jusqu'à la disparition, puis le premier mouvement
qui le fait réapparaître. Conserver les lignes complètes, pas seulement les
SPRITETRACE. Une sauvegarde est une reproduction, pas la preuve d'une cause.
Après correction éventuelle, refaire le scénario avec `esp32-cyd` normal.
Ce jalon ajoute l'observabilité ; il ne corrige pas encore la disparition.

Le jalon depuis main `b941048` retire la copie C desktop Render générée dans
les deux profils. L'owner géométrique natif sert maintenant aussi bringup ;
normal reste bit-identique chargé dans la comparaison locale. DoomRPG.c reste
généré pour ses utilitaires/états réellement liés, et le shim SDL packed reste
fonctionnel. Cartographie ELF et priorités : `CONSOLIDATION_AUDIT.md`.

Pour refaire la cartographie sur **un build courant**, depuis ESP32 :

```sh
pio run -e esp32-cyd
pio run -e esp32-cyd -t compiledb
python3 tools/audit_desktop_elf.py .pio/build/esp32-cyd --compiledb compile_commands.json --calls
python3 tools/audit_desktop_elf.py .pio/build/esp32-cyd --compiledb compile_commands.json --require-retired-render
```

Répéter avec bringup et régénérer compiledb pour le profil choisi. Les vieux
Render.o/Render.c de .pio ne prouvent pas une compilation ; SCons/map/ELF sont
croisés. Le CSV b941048 est un snapshot de la base **avant** retrait, pas un
inventaire automatique du HEAD. Un symbole lié ou un call direct ne prouve
jamais un chemin réellement exécuté sur le CYD.

L'ancienne suite graphique `menu.bsp`/ZIP est retirée : son point d'entrée
retournait déjà 0 pour tous les builds ESP32. Le rapport bringup `[MENUBSP]
RETIRED` et `MENU BSP FAIL` reste donc attendu ; il ne teste pas le menu opaque
production. Les diagnostics actifs première frame, CHANGEMAP, opcodes et touch
ne sont pas supprimés avec cette suite historique.

La politique de logs compile-time est définie dans `ESP32/include/doomrpg_log.h` : `DRPG_LOGE/I/D/T`. Normal = INFO, bringup = TRACE. Les messages de succès récurrents sur VIDEO, PAKIO, redraw et tour doivent rester hors du flux INFO ; ne pas masquer les erreurs, transitions, guards et recoveries.

Mouvements de monstres : le normal conserve les résumés BEGIN/COMPLETE,
ORDERED-DISPATCH, les erreurs de mouvement/publication, ainsi que les témoins
attaque-probe/retaliation nécessaires au watcher. Les succès PROBE/ALLOW/COMMIT,
obstacles de pathfinding ordinaires et détails MEMBER/PAUSE/RESUME sont TRACE ;
les mêmes PROBE/prepare/MEMBER restent affichés si rollback/admission/publication
échouent. Utiliser **esp32-cyd** pour juger la latence : bringup garde les logs
exhaustifs. Ce retrait de texte ne change ni le nombre de redraws, ni le RNG,
ni la cadence d'attaque ; pas de gain FPS hardware revendiqué.

Le dernier retour CYD confirme l'absence de gain ressenti et un SAVE V11 slot 3
suivi du retour au jeu/expiration de « Game saved » ; pas de LOAD dans cet
extrait. Le goal 2/3 de sprite 202/subtype 4 reste différé sur une géométrie
special-plane non possédée (premier déplacement déjà commis), code inchangé
depuis la base main. Détails et limites de preuve : `PORTING_STATUS.md`.

Rollback de l'interaction opcode 23 depuis automap : en cas d'échec de
démarrage du script/dialogue, le resident restaure son mode et redessine
l'automap ; depuis WORLD, il redessine le monde. Si le redraw de restauration
échoue, le gameplay se désactive. Le test hôte utilise le vrai routage/mode
resident avec startup/render/assets mockés ; il ne prouve pas un échec I/O
réel sur CYD. Pour un smoke matériel, ouvrir normalement le dialogue depuis
automap ; ne pas retirer/corrompre le PAK pour fabriquer une panne.

## Feedback directionnel des dégâts et réserves post-LOAD

Sur le CYD, un hit monstre non mortel commité affiche le contour rouge
historique de 2 px logiques / 500 ms **et**, pendant cette période lorsque
le compositor publie immédiatement la première impulsion, une bande de
10 px logiques (20 px physiques) dans le côté de provenance réel :
`FRONT` en haut de la vue, `RIGHT` à droite, `BACK` en bas,
`LEFT` à gauche. Deux impulsions de 85 ms avec 45 ms de pause ;
le feedback est distinct du séquenceur IA et ne doit pas retarder
l'attaquant suivant. En INFO, comparer `[MONSTERRETAL] COMMIT`,
`[VIEWFLASH] PAINT/EXPIRE`, `[DAMAGECUE] QUEUE` et
`[DAMAGECUE] ON ... redBorder=visible presented=1`. Le
`concurrent=yes` du log signifie que les deux effets *peuvent* coexister,
pas que chaque impulsion a réellement recouvert le rouge : c'est
`redBorder=visible` qui l'atteste.

Correction de synchronisation après la capture `814a5034...` : le rectangle
était présenté dans la transaction de dégâts, mais la direction ne démarrait
qu'au prochain service, après les autres monstres. Le rectangle expirait
alors avant l'impulsion (818 ms dans le témoin à distance).
L'enqueue **après commit réussi** tente désormais immédiatement la première
impulsion via le compositor existant, sans nouveau rendu monde ni attente
des deux clignotements. La direction est servie avant l'expiration des effets ;
le rouge ne se restaure pas sous une direction active **ou encore en file**.
Les barrières touch/PAK/level-up/transaction et retry/timeout UI restent actifs,
la file reste ordonnée, et un échec du présent UI ne rejoue pas les dégâts.
Ce présent overlay borné peut ajouter le coût d'un transfert écran ; ce n'est
pas une optimisation de performances. Les durées 500/85/45 ms sont nominales :
un loopTask occupé peut allonger l'affichage, sans attendre ni bloquer le tour
logique pour terminer le feedback. Tests hôte du vrai service/compositor
avec clock/assets/présentation mockés. **Acceptation matérielle qualitative
du correctif donnée le 14 octobre 2026** : l'utilisateur n'a pas reproduit la
désynchronisation et accepte le résultat. Aucun nouveau log/SHA de boot/profil
fourni ; ce n'est pas une validation exhaustive des cas ci-dessous ni une
mesure de timings. La preuve logicielle et ce retour matériel restent distincts.

Scénario de non-régression à conserver sur **esp32-cyd normal** : hit zombie à distance avec plusieurs monstres
actifs, puis hit au corps-à-corps ; vérifier la première impulsion sur le rouge,
et l'absence de pixels persistants après un mouvement/changement d'arme.
En Serial, attendre `DAMAGECUE ON ... redBorder=visible` pour le premier hit
avant les traitements suivants, pas `VIEWFLASH EXPIRE` puis `ON ... none`.
Le log `MONSTERRETAL COMMIT` peut suivre le `DAMAGECUE ON` : le commit des
owners player/RNG/frame est déjà clos avant l'enqueue, le texte est imprimé
après. L'incident distinct du zombie invisible reste ouvert/non reproduit.

Pour un tonneau, tester séparément la cible et son explosion.
Un blast **unique** mortel (`chain=1`) peut désormais mettre
`playerHP=0` dans l'API terminale, réserver exactement un octet RNG
de mort après le blast et avant les conséquences monstres, puis armer le
vrai menu de mort une fois la transaction commise. Chercher
`BARRELRADIUS PLAYER-HIT`, `DEATH-RNG-RESERVE`,
`MONSTERRADIUS COMMIT`, `LETHAL-COMMIT`, `PLAYERDEATH ARM/READY`.
Le vrai CYD a validé ce chemin avec deux monstres voisins ; une
**chaîne létale de plusieurs tonneaux** reste explicitement non supportée.

Lorsqu'un monstre né d'un trigger `SHOW` refuse de bouger après
LOAD jusqu'à ce que le joueur se retourne, **ne pas** réactiver tout
le voisinage ou scanner à 360° comme correctif. V9/V11 enregistre déjà
activation + ordre (snapshot 268 B), topologie et positions. Garder
un slot avant le trigger et un autre après apparition/activation,
puis comparer `[MONSTERACT] ACTIVE` avant SAVE,
`[NATIVESAVE] SAVE ... activation=count/FNV`,
`[MONSTERACT] RESTORE ... activeCount/stateFNV` et le premier
`[MONSTERACTIVESEQ] BEGIN/COMPLETE`. Une apparition après rotation
prouve une activation par visibilité BSP, **pas** une perte du snapshot
à elle seule. L'enquête root-cause SAVE/LOAD/SHOW doit rester un
jalon distinct ; détails dans `PORTING_STATUS.md`.

## Playtest libre : captures automatiques des incidents

Pour jouer normalement **sans surveiller le terminal**, depuis `ESP32/` :

```sh
# Python utilisé par PlatformIO a généralement déjà pyserial :
python3 -m pip install pyserial  # seulement si non installé
python3 tools/playtest_watch.py --port /dev/ttyUSB0 --bell
```

Cet outil remplace le moniteur Serial pendant le playtest : **ne pas ouvrir `pio device monitor` simultanément**, car les deux processus se disputeraient le port série. Aucun reflash n'est nécessaire. Les règles explicites reconnaissent les frontières non implémentées ou les anomalies importantes (ex. `[HUB] SELECT-DEFER ... kind=item`, `[RESIDENTGAMEPLAY] SELECT-DEFER`, `[MONSTERMOVE] DEFER`, `[TURNFRAME] DIAG fail=WORLD_RENDER`, `[HUB] CLOSE ... exactHud=NO`). Les simples textes `sound=...-deferred`, `turnAdvance=deferred` et les messages READY ne provoquent **pas** d'alerte.

À chaque incident : une alerte `[WATCH]` et un fichier `playtest-captures/incident-....log` de ~75 lignes précédentes, le déclencheur, puis jusqu'à 20 lignes suivantes. Un cooldown de 45 s par catégorie limite les duplications ; ce n'est **pas** une garantie de capture exhaustive de chaque occurrence. `Ctrl+C` arrête seulement le moniteur PC et écrit `snapshot-....log` contenant les dernières lignes, utile si un problème visuel ne correspond à aucune règle. **Le CYD continue à tourner : aucun arrêt logiciel, watchdog, ou écriture microSD n'est impliqué.** Ne pas confondre capture du contexte et pause du gameplay.

Options : `--echo` réaffiche tous les logs, `--before 120 --after 30` augmente le contexte, `--cooldown 90` réduit les alertes. On peut valider sans matériel avec `python3 tools/playtest_watch.py --self-test`, ou lire un flux enregistré : `python3 tools/playtest_watch.py --stdin < ancien-log.txt`. Les fichiers de capture sont ignorés par Git. Pour une pause du jeu réellement ciblée sur des actions non possédées, ajouter plus tard un mode diagnostic ESP32 **opt-in** avec reprise explicite, jamais un `while(1)` qui déclenche le watchdog.

Cheats : jalon séparé, à auditer par rapport aux commandes réelles du legacy ; ne pas inventer de code secret ni modifier les progressions de sauvegarde dans ce jalon.

## Régression native : projectiles de monstres et tonneaux

Le **sprite logique 204** est une ressource de projectile créée en combat, pas un sprite BSP permanent. Sa paire de mappings est ajoutée *sparsely* au catalogue **avant** le gameplay dès que la topologie contient un Imp (subtype 3) ou un Malwrath/Cacodemon (subtype 6). Ce chemin de présentation est autorisé **uniquement pour l'attaque primaire** de ces deux subtypes : Imp = un projectile, Malwrath = trois. Chaque projectile est un effet monde transitoire, peint aux positions bornées par le renderer, sans ajouter de sprite persistant ni consommer de gameplay RNG. Les autres familles de missiles demeurent hors de ce contrat limité.

Sur le vrai CYD, contrôler `[ENGINESESSION] SPRITES ... monsterProjectile204=primed` si l'une de ces familles est présente ; puis, pour une attaque du Malwrath, `[MONSTERATKVIS] ARM ... projectile=malwrath204-3shots-armed`, les `[MALWRATHPROJECTILE] FRAME ... logical=204 ... presented=1` (trois points par vol) et deux `REARM shot=2/3` / `shot=3/3`. Le `[MONSTERATKVIS] COMPLETE` doit précéder la résolution réelle `[MONSTERRETAL] COMMIT` ou `MISS-COMMIT`; les HP/armure/RNG et le tour restent les propriétaires gameplay existants. Un `projectile=none` sur cette attaque primaire, des `DEFER` de rendu ou un sprite 204 absent ne sont **pas** un PASS. La validation matérielle ciblée du Malwrath est consignée dans `PORTING_STATUS.md`.

Pour les tonneaux, distinguer **visée** (`[ACTIONENGINE] TRACE ... route=BARREL_SUBTYPE1`) et **préflight du rayon d'explosion** (`[BARRELRADIUS] PREFLIGHT` ou `DEFER`). Une ligne liée `type=0` est inerte pour `Game_hurtEntityAt()`, quel que soit son subtype, sans rendre les autres entités destructibles ignorables. Quand plusieurs tonneaux et monstres participent à la chaîne, l'ordre natif est tirage de l'explosion, dégâts/conséquences et RNG des monstres, puis explosion suivante, dans une transaction à rollback borné ; chercher `[MONSTERRADIUS] SEQUENCE-BEGIN`, `[BARRELRADIUS] BLAST` et `[BARRELRADIUS] INTERLEAVED-COMMIT`. **Ne pas qualifier un ancien `DEFER` ou une impression visuelle seule de PASS ciblé** : reproduire le scénario exact et vérifier la consommation d'ammo, les monstres, les drops et l'absence de rollback partiel.

Enfin, si les taps remontent en `[TOUCH]` mais que `[ALIVE] SD=unavailable PAK=unavailable ... MENU=unavailable`, rechercher l'échec du montage SD avant d'incriminer le menu ou les correctifs gameplay. Un firmware qui démarre sans `/DoomRPG-ESP32.pak` ne peut pas initialiser le jeu.

## Validation d'une nouvelle frontière

### Interactions payantes avec dialogue et attente

Le script original ne propose pas de YES/NO : terminer le dialogue d'offre
avance son état, puis une nouvelle interaction contrôle/débite les crédits.
Il est toutefois possible d'interrompre **EV_DIALOG** avec sa carte **BACK**
tactile (en haut à gauche du viewport, au-dessus du texte). Ce tap annule sans
reprise du script ni débit ; ailleurs, le tap reste SELECT (texte/page/suite).
**EV_DIALOGNOBACK**, notamment après paiement, n'a pas cette carte et reste
SELECT-only : aucun remboursement ou nouvelle branche script n'est ajouté.

Le SELECT natif admet maintenant un `EV_REQSTAT` crédits (23, stat 2) suivi
du débit `EV_DECSTAT` correspondant (22), d'un dialogue sans Back (26), des
particules de capture (35, famille 3), d'un son publié comme intent silencieux
(42) et d'une attente (37). Après l'attente : SHOW/HIDE, refresh de vue (36),
note (40) et mutations d'état (11/19/20). Les opérandes et toute cette fermeture
sont préflightés avant le paiement ; SHOW utilise les gardes natives existantes.
Les autres stats, particules et formes de chaîne restent fail-closed.

Fonds insuffisants : texte BSP de l'opcode 23, aucun débit ni continuation.
Paiement : snapshot PlayerState et rollback si l'ouverture du dialogue échoue ;
le débit est commité seulement lorsque le dialogue est présenté. WAIT garde
l'entrée monde fermée, sans sleep ni action différée derrière le timer. Le
timer monotonic démarre après la première frame d'effet réussie, accepte le wrap
32 bits, et reste borné à 10 s. Le fond de l'effet passe par `Frame_composeTurn`
(pas de present/activation/automap/fresh-frame), puis l'effet est ajouté et une
seule frame physique publiée. Ne pas armer PresentGate avant renderTurn : sa
garde refuse cette composition et laisserait le WAIT armé indéfiniment.
Une note est préparée dans le candidate/scratch
NOTE existant et commise après le rendu final ; échec I/O/rendu = rollback du
segment et retry, pas de second paiement. Pas de nouveau fichier moteur ni de
nouveau propriétaire Player/Notebook/topologie/PAK.

**PASS CYD ciblé consigné** : event67/tile675, débit 19→9, effet publié,
HIDE/SHOW/NOTE, activation puis combat/mort du monstre, retour WORLD et aucune
seconde facture dans la trace. Portée précise et réserve d'identité firmware :
PORTING_STATUS. BACK visible est accepté ; son annulation sans débit n'est pas
prouvée par cet extrait. Pour compléter : depuis une sauvegarde pré-paiement,
annuler l'offre via BACK puis réouvrir ; avec <10 crédits, le dialogue de refus
ne doit changer ni crédits ni monde. Vérifier le notebook à l'écran et SAVE/LOAD.
Les logs doivent montrer `SCRIPTWAIT PRESENT` puis `SCRIPTSTAT COMPLETE` ;
`ARM` seul ne vaut pas succès. Garder les logs
`[SCRIPTSTAT]`, `[SCRIPTWAIT]`, `[NOTE]`, et vérifier `shapeData/mediaTexels=0`.
Le timer, le son silencieux et les mocks hôte ne prouvent pas une parité visuelle
ou RNG exhaustive avec le desktop. Ajouter un smoke-test dialogue ordinaire,
HUB/SAVE/LOAD et SHOW/HIDE (les types/formats de sauvegarde restent inchangés).

## Root-B — `errorStr[64]` desktop supprimé du root ESP32 : PASS matériel (9 novembre 2026)

[PR #277](https://github.com/Kharn27/DoomRPG-RE/pull/277) : le buffer `DoomRPG_t::errorStr[64]` est conservé pour le desktop/oracle mais absent de l'ABI CYD normal/bringup/trace. Le fatal natif continue d'utiliser `errMsg[256]` sur la pile ; `graphSetCliping` et le garde intro restent inchangés. Assertions ABI + garde du dépôt et builds CI valident la frontière logicielle. `DoomRPG_t` **264→200 B**, autres structs `Render=112, Game=0, Canvas=40` ; total structurel **848 B**, sans gain net de heap déduit. Firmware normal au SHA `cecab8f6d123e0330860398b8d676a823b09a79a`, `device-monitor-261109-021812.log` : boot complet, OPTIONS/VIDEO, START/intro/Entrance, portes/dialogues/loot, EXIT, LOAD V11 slot04, combat Malwrath avec trois ripostes triples, mort/drop et second EXIT. **2× HEADROOM_OK**, **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY** ; `largest8=86004`, `shapeData/mediaTexels=NULL`, aucune panic/WDT. Quatre diagnostics `BOUNDARY-INLINE` préexistants restent à surveiller. HELP et death/RETRY non testés dans ce log. Ce PASS ne garantit ni parité visuelle intégrale ni performance/gain heap mesurés.

---

## Root-C — suppression de `memoryBeg` desktop du root CYD : PASS matériel (9 novembre 2026)

[PR #279](https://github.com/Kharn27/DoomRPG-RE/pull/279), firmware normal SHA `86615771130812a7b92154eada6e712da3695490`. `DoomRPG_t::memoryBeg` (mémoire au démarrage du moteur desktop) n'avait aucun lecteur natif ; retrait de son unique initialisation et du champ uniquement sur ESP32 normal/bringup/trace, desktop/oracle inchangés. `DoomRPG_t` **200→196 B** ; boot `Render=112 Game=0 Canvas=40 Total=844`, `[CORE] DoomRPG used=212` contre 216 précédemment, sans prétendre à un gain net universel. `imageMemory` est réellement écrit par le chemin image natif et **doit rester** ; `graphSetCliping` reste nécessaire à la garde intro. CI [#42546383792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42546383792) SUCCESS : trois builds et ABI desktop/oracle + scan source fail-closed. `device-monitor-261109-224309.log` (1617 lignes) : boot, START/intro/Entrance, porte, dialogues/ressources, EXIT, LOAD V11 slot04, combat Malwrath triple projectile (trois ripostes), mort/drop, secret, second EXIT ; **2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT MENU-READY**, PAK prêt, `shapeData/mediaTexels=NULL`, zéro panic/WDT. Huit diagnostics `NATIVEFRAME BOUNDARY-INLINE` observés sans lien démontré ; HELP et death/RETRY non exercés. Test CYD normal uniquement, bringup/trace vérifiés logiciellement. **Le firmware testé reste inchangé après PASS**.

---

## Root-D/B — six propriétaires et deux scalaires desktop retirés en une fois : PASS CYD (10 novembre 2026)

**[PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282) : firmware validé `d1661f63bb062fbe721972032a9bfc39fd2d866c`; [CI #42716960340](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42716960340) 2 checks SUCCESS.** À la suite du premier PASS Root-D/A (champ `closeApplet` 4 B), Root-D/B retire d'un bloc sur CYD **24 B de pointeurs** (`entityDef`, `combat`, `hud`, `menu`, `particleSystem`, `sound`) et **8 B de scalaires inertes** (`errorID`, `upTimeMs`). Tous sont conservés dans le struct desktop/oracle, sans changer le comportement de référence ; `DoomRPG_t` **196→160 B**, total structures du boot **808 B**, root `SDL_calloc` mesuré **176 B**. Le destructeur libère uniquement les propriétaires restants `menuSystem`, `render`, `doomCanvas` et root. `player` et `game` restent des sentinelles NULL pour les gardes des autres composants, la RNG legacy reste vivante, `imageMemory` est modifié par les ressources natives et `graphSetCliping` garde l'intro.

**Serial réel `device-monitor-261110-002822.log` : 2265 lignes, 283480 B.** Nouveau boot ROM après 2 lignes `ALIVE` de la session antérieure ; classic CYD 4MB/0PSRAM, PAK, `shapeData/mediaTexels=NULL` dans les étapes contrôlées. START/intro/Entrance, porte275, dialogs opcode26/8→resume19, caisse loot transformée et 20 miniatures non bloquantes ; HUB/EXIT, LOAD V11 slot04, porte113, 3 ripostes Malwrath à 3 projectiles, combats, drop, puis second HUB/EXIT. **2× HEADROOM_OK** marge8=28404/27592 B, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, `heap8=130872` au menu final. Zéro panic/WDT/fatal. **19× `NATIVEFRAME BOUNDARY-INLINE`** connus, à traiter séparément ; HELP et death/RETRY non testés.

**Frontière** : ce PASS couvre seulement le SHA testé ; après le test, docs-only jusqu'au merge. L'ABI réelle Xtensa valide `sizeof(DoomRPG_t)==160`; le compilateur hôte LP64 valide la visibilité positive/négative des champs et la destruction 4096×, mais pas `sizeof` ESP32. Le runtime ne reprend ni la lecture ZIP directe ni les gros buffers desktop.

---

## Root-D/A — `closeApplet` desktop-only : PASS CYD, avant extension (9 novembre 2026)

[PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), firmware réellement flashé `7af835d58b7e6b00a33e70a559ade69337fe4a36`. Seul le flag `DoomRPG_t::closeApplet` et son init native (toujours `false`) sont retirés du CYD, tout en gardant la boucle originale desktop/oracle ; header ABI CYD négative et desktop/oracle positive testés sur tous les sources natifs. `DoomRPG_t` 196→192 B, boot total structures 840 B, root alloué 208 B versus 212 avant. [CI #42707539803](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42707539803) SUCCESS.

Test normal sur classic CYD : `device-monitor-261109-234232.log` (1409 lignes / 171218 B), boot + START/intro/Entrance, porte, dialogues, caisse et pickups, Fire Ext, deux sorties menu, LOAD V11 slot04, Malwrath triple projectile trois ripostes et mort/drop. **2× `HEADROOM_OK` marge8 30796/29984, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `shapeData/mediaTexels=NULL` et aucune panne fatale. Dix diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus, non expliqués par le retrait. HELP et death/RETRY non testés. **Ce PASS couvre uniquement le SHA testé**. Extension du retrait des vieux propriétaires root dans la même branche à la demande utilisateur : CI et nouveau PASS matériel obligatoires avant merge de la branche étendue.

---

### Protocole général

1. Lire le vrai SHA `main`, [`PORTING_STATUS.md`](PORTING_STATUS.md) et [`ARCHITECTURE.md`](ARCHITECTURE.md) ; examiner les fonctions legacy concernées dans le repo.
2. Partir **du SHA exact** après chaque merge ; créer une branche `agent/*`. Jamais de merge automatique dans `main`.
3. Choisir **une famille cohérente bornée** ; introduire uniquement le propriétaire natif durable et les guards de parité nécessaires. Les cas non couverts restent **fail-closed**.
4. CI sur `esp32-cyd` ; vérifier symboles, mémoire, allocations, signatures, flux d'appel, invariants. Les tests locals/CI ne sont pas présentés comme tests hardware.
5. Push de la branche, flash du firmware normal par l'utilisateur, collecte des **logs Serial réels**, comparaison avec le comportement attendu. Diagnostiquer, corriger, committer et push sans redemander.
6. Après PASS : geler la frontière du code testé ; commits suivants **docs-only** avant merge-ready. Toute nouvelle modification de code nécessite sa propre validation.
7. Actualiser **seulement** les faits du statut courant dans `PORTING_STATUS.md`. Pas de nouveau fichier `MILESTONE*.md` par micro-changement. Les commits et PR forment l'historique.

### Mini check-list runtime

- Boot normal, SD et PAK prêts, menu stable.
- Identité de la carte et FNV non contradictoires avec l'état attendu.
- `shapeData == NULL`, `mediaTexels == NULL` ; pas de source ZIP runtime.
- Allocations et cache bornés, pas de changement sournois d'owner mutable.
- Tester uniquement les trajets pertinents à la frontière (START, mouvements, rotations, portes, dialogue, HUD, LOAD, monstres, EXIT si concernés). **Ne jamais présenter les autres comme testés.**
- Sur Render, distinguer explicitement appel réel du chemin retiré et simple non-régression d'une session.
- Le résultat d'un test est documenté avec **SHA de code précis** et éventuelles réserves ; ne pas recopier tous les logs.

## Où trouver les spécifications

| Besoin | Référence |
| --- | --- |
| Objectifs/invariants mémoire/architecture native | [ARCHITECTURE.md](ARCHITECTURE.md) |
| Derniers SHA, RAM, FNV, frontières en cours, caveats | [PORTING_STATUS.md](PORTING_STATUS.md) |
| Implémentation exacte | Code source et scripts de génération dans le repo |
| Parité Doom RPG originale | Sources desktop/J2ME retenues dans le repo |
| Historique d'un jalon | Commits/PR GitHub et fichiers historiques au [snapshot du 8 octobre 2026](https://github.com/Kharn27/DoomRPG-RE/tree/60d34d174bed0d4d4e13137f306070b5018c0fa9/ESP32) |

## Présentation du menu de mort

Après la chute et le fondu existants, le menu de mort occupe le framebuffer
entier et reprend la palette industrielle et les polices partagées du HUB et
du bilan de mission : cadre sombre, bandeau `YOU DIED` rouge, sous-titre
`MISSION FAILED`, puis quatre cartes à deux lignes. Aucun asset ni buffer
supplémentaire n'est chargé ; le propriétaire de mort reste inchangé.

`LOAD GAME` ouvre désormais un sélecteur tactile de **10 slots SD** (deux pages de cinq), qui peut charger l'ancien checkpoint via le slot 1. Deux pressions sur un slot lisible confirment LOAD ; les slots vides sont désactivés. En jeu, HUB → SYSTEM → SAVE/LOAD ouvre le même inventaire de slots, avec sauvegarde V11 atomique indépendante par slot. Pagination : gros chevron supérieur **précédent** (actif page 2), inférieur **suivant** (actif page 1) dans une colonne à droite ; numéro de page dans l'en-tête. Style visuel accepté comme provisoire sur CYD, finition Doom à reprendre en fin de port. Le slot AUTO n'est pas implémenté.
`GO TO JUNCTION`, `RETRY SECTOR` et `MAIN MENU` restent visibles et atténués,
avec `NOT AVAILABLE` : leurs backends ne sont pas implémentés par cette refonte.
Le tap unique LOAD, son dispatch différé au service et les autres actions
fail-closed sont conservés. Les cartes font 140×19 pixels logiques, à
`x=10..149`, `y=33..51 / 54..72 / 75..93 / 96..114` ; peinture et hit-test
utilisent les mêmes constantes. Les marges et interlignes ne déclenchent rien.

Ne pas confondre `MAIN MENU` sur cet écran de mort, encore différé, avec
`SYS → EXIT TO MENU` dans le HUB en jeu : ce dernier possède son propre retour
natif fonctionnel. La refonte graphique ne débranche ni ne modifie cette route.

Validation locale : commande du test dans [`test/README`](test/README), build
`esp32-cyd` et inspection du vrai painter avec/sans sauvegarde. Ces preuves
ne remplacent pas le matériel. Sur CYD : mourir avec un checkpoint, vérifier
la lisibilité puis charger et reprendre le gameplay ; répéter sans checkpoint,
vérifier `NO SAVE` et que les options différées ne quittent pas l'écran.

## Contrat d'évolution

L'audit architectural depuis `main 9d203e5` est dans
[`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md). Son inventaire distingue
sources présentes, unités compilées, sections liées et preuves d'exécution.
Premier lot : retrait de neuf anciens markers post-load Junction inaccessibles,
sans fusion d'états actifs. La comparaison des sections allouées des deux ELF
est stricte (octets/adresses/layout), avec `tools/compare_elf_alloc.py` ; les
tests hôte et la CI n'attribuent aucun nouveau PASS gameplay/matériel.

Deuxième lot sur la même branche : retrait de l'ancien renderer/probes de
menu ZIP (16 sources, 13 headers), quatre directives de wrap inutilisées et
allègement du diagnostic fermé. Après les deux lots : **158 sources C/C++,
152 headers include**. Sections allouées et RAM/flash inchangées dans les deux
profils. Trois fixtures SYS/progress/death-menu sont réalignées et intégrées
à la CI ; elles ne valident pas la restauration SD réelle. Les bridges de menu
et caches encore liés/partagés restent explicitement différés dans l'audit.

Ne pas introduire de runtime propre à une map, de gros index pointer-heavy, ni de nouveaux wrappers universels simplement pour remplacer ceux du desktop. Le PAK reste le backing store, `EspMapRuntime` reste immuable, chaque mutation a un propriétaire explicite. Différer l'optimisation de `PlatformVideo_present()` : Doom RPG est turn-based.

La documentation ne doit plus être un second journal de développement : décrire **le fonctionnement actuel**, son protocole de test et ses limites. L'historique exhaustif vit dans Git.

---

## #247 PASS matériel — trigonométrie native hors Render_t (3 novembre 2026)

Candidat firmware unique `ebf893280db1f91dc81584894b1b41145fa97809`, PR [#247](https://github.com/Kharn27/DoomRPG-RE/pull/247). `sinTable[256]` desktop-only ; propriétaire natif `EspNativeTrig` chargé depuis PAK, 3 lecteurs (first-frame / BSP visibility / sprites) utilisent la table exacte. `sizeof(Render_t)` **1228→204 B (−83,39 %)** sous assertion CI, transfert BSS sans 1 Ko de gain net de RAM prouvé. L'extrait matériel ne contient pas le boot. CI code [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545296838) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545347712) SUCCESS ; vrai CYD normal START + LOAD slot04 V11, FIRST_FRAME `71ca7465`, runtime `14095/c3882516`, Malwrath 11→7→3→0 et **2 ripostes triples drainées avant dégâts**, medkit drop/pickup, secret, dialogues et portes, deux EXIT `0f2c9fc3`, `RESIDENTRESET released=18016 empty=1`, HEADROOM_OK. Heap8 menu/START/LOAD/EXIT `153264/112976/112160/158108` ; largest8 jeu/menu `86004/110580`; aucune régression visuelle/rythme ressentie. NATIVEFRAME BOUNDARY-INLINE et x=1073743xxx préexistants, non corrigés. Après test, aucune modification code ; clôture docs-only. Pendant le test, main a avancé à `b9c49239857309308051196d7ad95f1b02140a99` avec la PR #248 orientation ; le firmware combiné n'a pas été testé par ce log. **Ne pas merger automatiquement**. Détails et limitations dans [MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md](MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md).


## GAME-PICKUP — PR #384 : coalescing de la seconde image de ramassage + mini clignotante (CYD PASS)

Voir [MILESTONE_PR384_GAME_PICKUP_REDRAW_COALESCING_CYD_PASS.md](MILESTONE_PR384_GAME_PICKUP_REDRAW_COALESCING_CYD_PASS.md) et [PR #384](https://github.com/Kharn27/DoomRPG-RE/pull/384). Sur le vrai classic CYD sans PSRAM (capture `platformio-device-monitor-261118-231034.log`, 2423 lignes, 313226 B, SHA256 `9aeeecc8fd5413c028c468866721ab79021e78d3350fa0eede76d7a1b0e0ad35`), 20 commits de pickup complets, 20 miniatures `blink=3x105ms/500ms`, 19 `REDRAW-QUEUE` : 13 `REDRAW-SATISFIED` + 6 `REDRAW-IDLE` et un seul `RESOURCE-PICKUP` synchrone pour l'aide modale de première arme. Double CI sur code HEAD `1bbdb594575dc3fad343890e3c250ffac0838cbc` : [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44407422338), [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44407410447). Comportement gameplay, PAK, musique, save/LOAD/EXIT et invariants mémoire conservés ; FIFO mini 16 bornée, priorité input, timers monotones sans bloquer la simulation, logs compacts en firmware normal. Attention : 30 `AUDIOINTENT OVERFLOW` déjà suivis [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). **PASS matériel borné ; depuis le code testé, commits exclusivement docs-only ; validation d'intégration nécessaire avec ARCH-RC13 déjà présent sur main.**

## Shared type-1 explosion owner — GAME-AI-14 A2 (#471)

Barrels and trapped crates share the coordinate-based radius and wave executor; isolated subtype8 direct death uses the same ordered impact leaf at current MonsterPosition. Cardinal full / diagonal half damage, live topology for moved victims, one player death RNG byte at first lethal cell even during a chain; later cells still resolve. Inert linked targets stop tile lookup without mutation (legacy hurtable rule). Type1 transient visual shake is 200ms, viewport only, no gameplay RNG. Existing transaction retains rollback through terminal death arm. See [milestone evidence and remaining gates](MILESTONE_GAME_AI14_A2_P1A_BLAST_SOURCE_PENDING_HOST.md). No direct subtype8 or trap material claim; mixed special death/radial weapon handling remains deferred. Scope is not full GAME-AI-14 parity.

