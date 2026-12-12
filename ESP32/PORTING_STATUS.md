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

## PERF-UI P1 — RGB565 CYD PASS, SD bottleneck still open (5 December 2026)

PR [#512](https://github.com/Kharn27/DoomRPG-RE/pull/512), issue [#511](https://github.com/Kharn27/DoomRPG-RE/issues/511), [evidence](MILESTONE_PERF_UI_P1_CYD_PASS.md). Tested runner exact SHA `bb32d4573c4f109f54e1a47f940854dc9a52907e`, production capture contextual same candidate (no embedded SHA), PR CI 47506128344 SUCCESS. One runner boot 8/8 PASS, 32/32 bytewise RGB565 comparisons, zero FAIL/SKIP/UNSAFE; heap113520->113076 first case, exact thereafter, largest73716 stack5036. Production 46/46 full +29/29 pulse PASS, 53/49/49/40 reads vs190/162/162/102, no fallback, scratch8080 B, sampled min43020 B stack1852. Median full501.744ms, SD423.781ms (85.01% cumulative), open190.377ms, read231.634ms, CRC24.890ms, LCD34.905ms. Pulse median120.080ms, open89.886ms. Not a 2x improvement; P7a not matched A/B. Legacy music files absent; SFX-only, no PDM validation. Two clean menu exits checkpoint unchanged. No merge authorization. Separate disposable audio integration branch `agent/esp32-perf-ui-p1-audio-test`, pinned P7b `59819ececed50b38a02a1de3d8f795786b40b697`, replay `d8bc31788678c575fbc3bd0814361e810197dc11`; never merge integration into main. P1b target repeated asset open overhead with explicit ownership/close and heap/SD arbitration review; no asset or production audio change here.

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

## WALL-SD-P1 — Ciel SD cohérent, planète PAK, PASS CYD (22 novembre 2026)

[PR #434](https://github.com/Kharn27/DoomRPG-RE/pull/434) / [rapport matériel](MILESTONE_WALLPAPER_SD_P1_PENDING_CYD.md). Le ciel `c.bmp` BMP4 est lu depuis SD au premier écran de LOADING et à toutes ses étapes, y compris avec la police `a.bmp` thématisée. Le `e.bmp` du jeu reste le BMP4 du PAK, **sans modifier le `e.bmp` SD corrigé** (`0768ffd1d1bb45a3206c347c8022f36689591f3c`). Le log CYD `platformio-device-monitor-261122-185034.log` (SHA256 `b758888db044859d4e03d47fee55d392927dc710c450f89519a3c188a39e5df9`) valide les 8 frames source SD et le chargement Entrance. M_IN_CIT et M_STALKS `PLAY`/`PRESTART`, 0 underrun ; `HEADROOM_OK`, `shapeData/mediaTexels=NULL`. Note séparée : musique du menu en navigation Aide `underruns=13633`, à suivre indépendamment. Code HEAD validé `fef1c4c525c67d9709f41f676bd9950b0fd38457`, double CI vert ; commits post-test docs-only.

---

## AUDIO-S1-P1 — Sector 1 natif : PASS matériel CYD borné (22 novembre 2026)

[PR #428](https://github.com/Kharn27/DoomRPG-RE/pull/428) / [issue #427](https://github.com/Kharn27/DoomRPG-RE/issues/427) / [rapport](MILESTONE_AUDIO_S1_P1_SECTOR1_CYD_PASS.md). Le routage **map catalogue 2 / BSP loadMapId 3** lance `M_E1M3.wav` depuis la microSD, via un seul lecteur SD / ring 16 KiB / DAC2 / mixeur FIFO existants. Le log matériel `platformio-device-monitor-261122-111340.log` (SHA256 `8532cc2abc4a2abe0f524bf24ff480b644065e56e98b1ad09d0875b067dcb7ae`) démontre `WAV_OK → PLAY → PRESTART ready=1 beforeWorldPresent=1`, **23 SFX joués**, porte 5063/5064, pickups 5060/5057, `0 underrun/recovery`, zéro overflow/gap/drop FIFO, `HEADROOM_OK`, EXIT propre et retour musique menu ; `shapeData/mediaTexels=NULL`. Code testé par contexte `319b340024e03c1d568350342569205a474174d2` (SHA binaire absent du Serial). Les **15 WAV** restent sur `agent/esp32-audio-s1-wav-assets` (commit `2eac3ad75c4abff91a523762c791ef6b3ba89c81`), **hors PR code-only**, audit format 15/15 SUCCESS. P2 SFX-only sans musique **reporté** ; pas de test artificiel de piste invalide demandé. Après PASS : changements docs-only, CI finale requise.

---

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

## FIRE-VIS-P2 — feux 4 phases, présentation 375 ms : **PASS CYD borné** (22 novembre 2026)

[PR #421](https://github.com/Kharn27/DoomRPG-RE/pull/421), [issue campagne #416](https://github.com/Kharn27/DoomRPG-RE/issues/416), [rapport matériel complet](MILESTONE_FIRE_VIS_P2_CYD_PASS.md). Après un essai 250 ms affichant bien les quatre phases `logical=129 / actual=382..385` mais pénalisant le toucher, cadence ambiante **375 ms** rétablie pour les feux visibles, quatre phases d'assets restant calculées à 250 ms et **autorisées à sauter à l'écran**. Mode **7 additif** de P1 inchangé, aucun second framebuffer, heap map-wide ni ZIP runtime. Log du vrai CYD `platformio-device-monitor-261122-072543.log`, **1 013 lignes / 129 183 octets**, SHA256 `b0f5c3cdd961a815ff49586f8cb6655b5778154d185f532e638fd8cbdbf46488` : 48 témoins LCD feu (phases 0–3, bitshapes 382–385), 12 MOVE, 4 TURN, **5 FIRE-COMMIT**, 2 portes achevées, LOAD V11 slot09→Entrance→HUB EXIT, **HEADROOM_OK margin8 11 976 B**, `shapeData=mediaTexels=NULL`, 0 underrun/récupération musique, 0 WDT/panic, reset `empty=1`. Retour utilisateur positif sur le compromis. Code testé par contexte `018acd153495386cf5e18814b10dda5ad6c7293f` (pas de SHA binaire dans Serial), double CI du code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44989761964) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44989767313). **Main RC24 `2758ea343720bdec81efa2d7a0638c26cf0e7755` a été synchronisé ensuite** ; combinaison testée par CI seulement, pas physiquement reflashée. Les lacunes de couverture et preuves PAK sont détaillées dans le rapport ; aucune prétention à la parité exhaustive des cartes.

---

## ARCH-RC24 — smoke-test combiné après FIRE-VIS-P1 : **PASS CYD, fusion autorisée** (22 novembre 2026)

**Smoke-test matériel combiné RC24 + FIRE-VIS-P1 #417 + AUDIO-LOAD-V11 #415 — PASS CYD borné (22 novembre 2026).** Nouveau log `platformio-device-monitor-261122-060222.log` : **4 090 lignes / 480 617 octets / SHA256 `00df45bcede2b747c51efee48fe4c12021ec27d95435d147ee20f57f041b728e`**. Test de la branche `agent/esp32-arch-rc24-zero-prod-wrap` après intégration de `main=3956064a3f553a4ef6d34f24830f7bc4247a166a`; aucun SHA firmware n'est imprimé par le Serial, donc attribution par le contexte de test, non preuve binaire indépendante. START/INTRO/Entrance puis **58 MOVE, 22 rotations, 7 DOORANIM COMPLETE (3 HOLD/RELEASE), 16 DIALOG CLOSE, 16 PLAYERRES COMMIT, 6 MONSTERCOMBAT COMMIT, 3 MONSTERRETAL COMMIT, 5 FIRE-COMMIT** ; des frames présentent **glows=922** (preuve d'exercice de la voie glow, sans comparaison pixel-à-pixel). HUB/System EXIT → menu → **LOAD V11 slot04 5604 B, restauration** → gameplay/combat → **mort joueur** et redémarrage d'Entrance → second EXIT/menu. **3 HEADROOM_OK** (margins heap8 13 264 / 12 000 / 12 820 B), **3 RESIDENTRESET empty=1**, **2 SYSEXIT MENU-READY**, `shapeData=0x0 mediaTexels=0x0`. **3 PRESTART M_STALKS.wav ready=1 failClosed=0**, **6 FINAL musique underruns=0 recoveries=0**, **6 AUDIOINTENT AUDIT queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 sfxRejectedTrack=0**. Trois FINALS M_STALKS affichent `gapsOver90us=1` chacun, tous `gapsOver500Ms=0`; aucun panic/WDT/FAIL-HEAP. Aucun CHANGEMAP, WAIT_STATS, LEVEL UP ou test multi-cartes attesté. Les sujets #419 (SFX première arme différé) et #420 (latence/police) restent indépendants. **Cela clôt la condition de test physique combiné demandée par la PR #414**, sous réserve de la CI finale du HEAD documentaire et d'une fusion explicite.

---

> **ATTENTION — RC24 + FIRE-VIS-P1 intégration encore non testée sur le même firmware :** #417 a rejoint `main` au SHA `3956064a3f553a4ef6d34f24830f7bc4247a166a` après le log RC24. La branche #414 a maintenant fusionné ce `main` au HEAD `92a513724c7275f074509dc8e2ef5690030b00f3` ; les preuves RC24 ci-dessous s'appliquent **au candidat précédent `9c529dc9...` seulement**. Rendu feu additif conservé, façade RC24 inchangée. **CI finale + re-test CYD de la combinaison requis** ; aucune fusion automatique.

## ARCH-RC24 — zéro GNU wrapper DoomRPG production : **double CI code SUCCESS + PASS CYD borné** (22 novembre 2026)

[PR #414](https://github.com/Kharn27/DoomRPG-RE/pull/414), [rapport CYD, comparaison et limites](MILESTONE_ARCH_RC24_ZERO_WRAPPERS_CYD_PASS.md). Base `main` combiné avec AUDIO #415 **`826780ff72f43819945d5e1e8028935163a5cc1e`**, candidat RC24 code `9c529dc9bdd95b07b298e7ee13e8ae26812ec9f6`. Façade native `Esp32PlatformVideo_present()` et feuille physique `Esp32PlatformVideo_presentBase()` ; retrait du **dernier GNU `--wrap` production** : **0 wrapper DoomRPG production/trace/inverted**, **3 bringup diagnostic**, 4 vrais ELF audités, tests vrais corps C/14 mutants. **CI code combiné push [SUCCESS #44983817913](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983817913) + PR [SUCCESS #44983821696](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44983821696)**.

**Vrai classic CYD / `esp32-cyd`** : `platformio-device-monitor-261122-052553.log`, **4150 lignes / 478175 B / SHA256 `71110bfef9c23bf3e5552ee07733028b22ad1237990f383b8288adfade4714bb`**. START→INTRO→Entrance→jeu→HUB EXIT→MENU LOAD V11 slot04→jeu→EXIT. **99 VIEWANIM END** (83 MOVE/16 TURN), **10 DOORANIM COMPLETE** avec 5 HOLD/RELEASE, **24 pickups + miniatures terminées**, 16 DIALOG OPEN/CLOSE, 5 MONSTERCOMBAT et 5 MONSTERRETAL, 51 séquences de monstre finies. **2 HEADROOM_OK** (margin8 12820/12000), **2 RESIDENTRESET released=18008 empty=1**, 2 MENU-READY FNV `7a70d304`, `shapeData/mediaTexels=NULL`, absence panic/WDT. Musique LOAD #415 `M_STALKS.wav` **ready=1 failClosed=0**, `heap8 postring=48568`, et **5 FINAL audio underruns/recoveries=0**, aucun SFX perdu comptabilisé. `gapsOver90us=1` par session Entrance sans underrun, `gapsOver500Ms=0`.

**Réserves observées hors RC24** : premier Shotgun SFX `5060` **différé jusqu'à la fermeture de l'aide** (pack lease) : [issue #419](https://github.com/Kharn27/DoomRPG-RE/issues/419). Ressenti léger ralentissement, latence mesurée déjà présente avant RC24 avec police SD : [issue #420](https://github.com/Kharn27/DoomRPG-RE/issues/420), A/B à faire. CHANGEMAP/WAIT_STATS/LEVEL UP non exercés physiquement ; aucune empreinte SHA firmware dans Serial. **PASS matériel borné, pas une parité exhaustive.** **Code gelé après test** ; clôture **docs-only**, double CI finale HEAD documentaire à vérifier ; aucune fusion automatique.

---

## FIRE-VIS-P1 — restitution additive des feux : **PASS visuel CYD borné, audio corrigé par #415** (22 novembre 2026)

[PR #417](https://github.com/Kharn27/DoomRPG-RE/pull/417), [campagne #416](https://github.com/Kharn27/DoomRPG-RE/issues/416). Code candidat testé par contexte de branche **`99fed594f62d8f20d368eea4991228b4dca34d3c`** (aucun SHA de firmware sérialisé). `Entity_initspawn()` legacy attribue `renderMode=7` aux vrais `eType==10`; le natif ne sélectionnait que les IDs 136/137/144. `EspNativeFireVisual_mapMode` force désormais l'additif **sur les feux BSP non-CROSS seulement**, sans modifier les autres sprites, le mode RGB565 existant, les compagnons glow, la profondeur, les masques, les interactions ou la cadence. Aucun nouvel état retenu, framebuffer, décodeur ZIP ou allocation runtime. Les tests hôte compilent les fonctions de lecture PAK/raster réellement utilisées ; BSP/CROSS/SDL-F28 restent PASS. Double CI du code : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44907139324) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44907144744), avec builds normal/inverted/bringup/trace.

**Vrai classic CYD, firmware normal par protocole utilisateur :** log `platformio-device-monitor-261122-044800.log` (**1115 lignes, 140037 octets, SHA256 `4c877e17827ef928c17abde0ff499fc8b0a53020dbe8a1b27e2594c6695b4709`**). Retour direct utilisateur : « Ça rend mieux c'est clair ». LOAD V11 slot09 → Entrance, 48 frames RA2B, 15 MOVE validés + 1 MOVE bloqué, 4 portes terminées, 4 `FIRE-COMMIT`, 2 `HAZARD COMMIT` + 1 `HAZARDPASS COMMIT`, retour SYS EXIT propre. Une réserve `HEADROOM_OK` (margin8 **12444 B**, heap8 **69788 B**, largest8 **47092 B** au préflight), `shapeData=0x0 mediaTexels=0x0`; aucune trace de panic/WDT. **PASS visuel limité aux flammes observées et interactions associées**, pas une preuve de comparaison pixel à pixel avec le legacy : les 48 frames signalent `glows=0`, donc aucun halo de lampe prouvé dans ce parcours. Empreintes réelles des quatre phases feu toujours indisponibles sans lecture du PAK original ; cadence réservée à FIRE-VIS-P2.

**Audio : incident historique observé avant le merge #415, résolu sur le vrai CYD par AUDIO-LOAD-V11.** Notre log FIRE-VIS-P1 sur ancienne base voyait `M_STALKS.wav` trouvé, puis `FAIL-HEAP` après LOAD ; la PR #415 désormais fusionnée a abaissé **uniquement** la réserve post-ring de 49 152 à 47 104 B, maintenu le ring de 16 384 B et démontré `PRIMING heap8=48568 → PLAY → PRESTART ready=1` sur vrai classic CYD (`platformio-device-monitor-261121-143238.log`). Ce sont deux PASS matériels **indépendants** ; la combinaison après rebase nécessite la CI intégrée et aucun PASS matériel combiné n'est revendiqué. Après notre test FIRE, le code propre à FIRE-VIS-P1 est inchangé, seuls les commits documentaires ont suivi. Ne pas confondre preuve visuelle FIRE, validation audio #415 et intégration CI.

---

## AUDIO-LOAD-V11 — musique après LOAD V11 : **PASS CYD borné, double CI code SUCCESS** (21 novembre 2026)

[PR #415](https://github.com/Kharn27/DoomRPG-RE/pull/415), [rapport hardware et limites](MILESTONE_AUDIO_LOAD_V11_HEAP_GUARD_CYD_PASS.md). Depuis main `b6a910d699a69688d94f75d02f55a0ec8f0d7499`, le garde heap8 **post-allocation** du ring audio 16 KiB baisse de **49 152 → 47 104 B**, sans changer préflight, contiguïté, SD, DAC ni allocations. Candidat code `d8e81d3315f023beccf49dcafbf70dde5857af8f` ; vrai C testé avec bornes et 13 mutants. Double CI complète code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904289067) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44904292214).

**CYD réel** : `platformio-device-monitor-261121-143238.log`, 2565 lignes / 308501 B / SHA256 `2b91d882d0eafb1093d1b5c7c4769ffe6e13dc5b6a624d7fd6ceda1a8eeef309`. START/Entrance `ready=1` ; EXIT propre ; LOAD V11 **slot04** / 5604 B `restored-exact` ; `M_STALKS.wav PRIMING` avec **heap8 mesuré=48568** et `largest8=31732` ; `PLAY`, `PRESTART ready=1 failClosed=0` ; ~44 s de jeu avec **0 underrun / 0 recovery**, 34 SFX mixés après LOAD, puis EXIT propre, musique menu prête. Deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY`, `shapeData/mediaTexels=NULL`, aucun panic/WDT ni `FAIL-HEAP`. **Attention** : `gapsOver90us=2`, `maxPublishGapMs=513 gapsOver500Ms=1` sans underrun ; un seul LOAD réellement exercé dans cette capture, pas deux LOAD consécutifs ni toutes cartes. Firmware sans SHA Serial ; attribution au HEAD candidat par contexte. **Post-test docs-only**, double CI documentaire finale à revérifier, pas de merge automatique. RC24 PR #414, indépendant.

---

## ARCH-RC23 — renderTurn façade native : **1 GNU wrapper production restant, PASS CYD borné** (21 novembre 2026)

[PR #410](https://github.com/Kharn27/DoomRPG-RE/pull/410) et [rapport CYD](MILESTONE_ARCH_RC23_RENDER_TURN_FACADE.md). Depuis `main 6dc19d1c25f660cbacbd17046b196c2c9a2ff2b2`, `EspNativeGameplayFrame_renderTurn` devient une façade C explicite, avec feuille `renderTurnBase`; retrait du GNU `--wrap` cardinal : **2→1 production**, **5→4 bringup**. Oracle 20 mutants sur vrais corps C, 4 ELF audités. Code HEAD `6c81d2b04033be3be35950f25373f20a74f5bcf6`, CI push [SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899400332) et PR [SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44899406314).

**CYD réel :** `platformio-device-monitor-261121-122913.log`, 3296 lignes / 428638 B, SHA256 `cd81e3d52d59e1bfdecd9824d1aabd6c14b263a707cbb78fe431975a23eea672`. 118 animations MOVE/TURN, 19 portes complètes dont fermetures différées, 14 pickups, 7 dialogues, 4 combats, 6 ripostes, 5 déplacements de monstre, EXIT → LOAD V11 → EXIT ; 2 HEADROOM_OK (margin8 17736/16476), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, 5 audits SFX sans perte et 5 fins musique sans underrun/recovery ; une occurrence `gapsOver90us=1`, aucun panic/WDT. `shapeData/mediaTexels=NULL`. Firmware exact non fingerprinté dans Serial ; validation bornée. **Après test : docs-only ; double CI finale à revérifier avant merge.** Dernier wrapper production : `Esp32PlatformVideo_present` (RC24).

---

## ARCH-RC22 — 2 GNU wrappers MOVE/HUD supprimés : **double CI code SUCCESS + PASS matériel CYD borné** (21 novembre 2026)

[PR #409](https://github.com/Kharn27/DoomRPG-RE/pull/409), [milestone et protocole](MILESTONE_ARCH_RC22_PLAYER_HUD_FACADES.md). Base **main `0ecf61366140f9ef3c279e33111055ea0f6dd8c8`**, code testé par contexte branche `agent/esp32-arch-rc22-player-view-hud` HEAD **`1eca14a5603297e8d4ebd959f383566ea94fa5ab`** (pas de SHA binaire ni environnement PIO instrumentés dans Serial). Les deux anciennes interpositions `EspPlayerView_commitPreparedMove` et `EspNativeGameplayHud_view` sont remplacées par feuilles raw `Base` + façades natives `PlayerResources` explicites, sans double commit ni nouveau buffer. Les anciens aliases dormant `esp_native_gameplay_pickup.c/.h` sont retirés ; reconstruction SDL-F27 garde les empreintes Git historiques intactes. **4→2 wrappers production/trace/inverted et 7→5 bringup**, quatre vrais ELF audités. **Oracle 12 vrais corps C et 15 mutants adversariaux**, [CI push SUCCESS #44892241255](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44892241255) et [CI PR SUCCESS #44892246962](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44892246962) sur code HEAD.

**Vrai classic CYD** : `platformio-device-monitor-261121-111456.log` (**3 864 lignes / 502 174 octets, SHA256 `3fafdd66310f3f58628431d57c951b96896a7dcdd1431a8928bd1af8f3a34190`**). HELP/Back → NEW GAME/INTRO/Entrance → **107 VIEWANIM END** (89 move, 18 rotation), **30 PLAYERRES COMMIT** (8 armure, 4 santé, 4 munitions, 2 armes, 2 inventaire, 10 crédits), 15 DIALOG CLOSE, 16 DOORANIM COMPLETE dont **8 HOLD/RELEASE + POST-MONSTER-COMPLETE**, 8 MONSTERCOMBAT COMMIT (5 décès/drops), 7 ripostes touchantes + 2 esquives, **12 MONSTER3GOAL COMMIT** → HUB/System EXIT propre → **LOAD V11 slot04 (5604B)** et reprise → arme sélectionnée HUB avec `exact=yes` et HUD repeint deux fois sans mutation → deuxième EXIT. **2 RAM HEADROOM_OK** (margin8 **17 292 / 16 476 B**), 2 RESIDENTRESET `empty=1`, 2 SYSEXIT `MENU-READY`, invariants `shapeData/mediaTexels=0x0`, 5 audits AudioIntent overflow/gap/drop=0 et 5 FINAL musique underruns/recoveries=0, aucun panic/WDT. Tous les STREAM enregistrés `gapsOver500Ms=0`.

**Limites explicitement bornées :** aucune SAVE neuve/CHANGEMAP/inverted/WAITS_STATS ou faute injectée sur CYD ; aucun franchissement physique d'une porte par Pinkie prouvé ici (des mouvements de sprite272 sont prouvés). Deux explosions en chaîne `chain=3` seq 72/73 ont rendu trois frames puis `PLAYER-DEFER` létal et `BARRELRADIUS ROLLBACK ... rng/player/world=yes` : **comportement gameplay préexistant suivi en [issue #371](https://github.com/Kharn27/DoomRPG-RE/issues/371)**, hors du retrait des deux wrappers, nouvelle reproduction commentée dans #371. **PASS matériel borné RC22 :** pas une validation exhaustive du jeu. Après test, **docs-only** ; attendre la double CI documentaire avant merge autorisé.

---

## ARCH-RC21 — projection de sprite et visibilité BSP sans deux wrappers : **PASS CYD borné + double CI code SUCCESS** (21 novembre 2026)

[PR #405](https://github.com/Kharn27/DoomRPG-RE/pull/405), [milestone et preuve matérielle](MILESTONE_ARCH_RC21_SPRITE_VISIBILITY_READS.md). Depuis `main=88c1e58d85001f6cbb26a7b7bee5fea43a37e7cf` (RC20 fusionnée) : retrait de `--wrap=EspMapRuntime_getMapSprite` / `--wrap=EspNativeBspVisibility_mapSpriteVisible` (**6→4 wrappers production, 9→7 bringup**). `EspMapRuntime_getMapSpriteBase` est une feuille source BSP immuable ; la façade publique compose crate, consumed, positions projetées, pain/death/corpses, tandis que `EspNativeBspVisibility_mapSpriteVisibleBase` reste pur et que sa façade publique n'active les monstres qu'après admission. Préviews sans activation, transactions `renderTurn` conservées. Anciens `__real_` remplacés dans ActionEngine, PlayerResources, CrateState et Pickup. Six vrais corps C/14 mutants adversariaux + inventaire quatre ELF et oracles historiques SDL. **Code testé `d7ff4ce874f5bd00407f97695f651d19215d37be` ; double CI SUCCESS : [push 44639511612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639511612) / [PR 44639515680](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44639515680).**

**Vrai classic CYD** : `platformio-device-monitor-261121-100048.log` (**2 180 lignes, 287 798 octets, SHA256 `6be1918aee22418e1f101b84bca0707efe49fee88c9b8a9d56bf0973a3cf945d`**). Options/Back → NEW GAME/INTRO/Entrance → caisse, pickups, portes et dialogues → EXIT → LOAD V11 slot04 5604B (`V9-SPATIAL-STAGE exact=yes`) → activation BSP sprite 322, 3 combats dont décès + cadavre + drop, 2 ripostes → deuxième EXIT propre. **56 VIEWANIM END, 6 DOORANIM COMPLETE (3 HOLD/RELEASE), 3 DIALOG CLOSE, 33 MONSTERACTIVESEQ COMPLETE, 3 MONSTERCOMBAT COMMIT, 2 MONSTERRETAL COMMIT, 1 MONSTERDROP COMMIT, 2 RAM HEADROOM_OK** (marges heap8 17092/16276 octets), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY ; 5 audits AudioIntent sans overflow/gap/drop, 0 underrun/recovery et aucun panic/WDT. **Une mesure `gapsOver90us=1`**, sans underrun, explicitement conservée. `shapeData/mediaTexels=NULL`.

**PASS matériel borné :** aucun déplacement `MONSTERMOVE COMMIT` de Pinkie observé dans cette trace, donc ce chemin relève des tests host et non d'une preuve physique RC21 ; absence de SHA firmware/env dans Serial. **Après capture : docs-only, double CI finale à vérifier, fusion avec autorisation explicite de l'utilisateur.**

---

## ARCH-RC20 — topologie read chain sans deux GNU wrappers : **PASS CYD borné + double CI code SUCCESS** (19 novembre 2026)

[PR #403](https://github.com/Kharn27/DoomRPG-RE/pull/403), [rapport CYD et diagnostic SFX](MILESTONE_ARCH_RC20_TOPOLOGY_READS.md). À partir de `main=f04f16ba73a8f9532f0bffdae8ed459f6711626a`, retrait de `--wrap=EspMapSpriteTopology_getEntity` / `--wrap=EspMapSpriteTopology_getVisualState` (**8→6 production, 11→9 bringup**), propriétaires `Base` bruts et composition ActionEngine→ProjectionOverlay→MonsterCombat publique ; CrateState désormais `getEntityBase` pour éviter une récursion, `renderTurn` conservé. Code testé `971adebd2797fb6a67f2fe886f2c00514fd83f6b`, double CI [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630600220) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44630615163), 9 vraies fonctions C/14 mutants adversariaux et 4 ELF.

**Vrai classic CYD** : `platformio-device-monitor-261119-235308.log` (**2810 lignes, 368057 octets, SHA256 `716a9cb9f1b60b1a5bd75c46e31c38375ef35cf3ae650c8d8101bd3bba1ab050`**) ; NEW GAME/INTRO/Entrance → EXIT → LOAD V11 slot04 (5604 B) → gameplay → EXIT ; 79 VIEWANIM END, 10 DOORANIM COMPLETE, 5 HOLD/RELEASE, 8 DIALOG CLOSE, 40 MONSTERACTIVESEQ COMPLETE, 3 MONSTERRETAL COMMIT, 5 MONSTERCOMBAT COMMIT (2 décès), 2 MONSTERDROP COMMIT, **2 HEADROOM_OK** (marge8=24440/23180 B), 2 RESIDENTRESET empty=1, 2 SYSEXIT MENU-READY, aucun panic/WDT. 6 audits AudioIntent zéro overflow/gap/drop/pending, six finales musique sans underrun/recovery, mais **un `gapsOver500Ms=1` (maxPublishGapMs=514)** sans underrun. Les globals `shapeData/mediaTexels` restent NULL.

**Son zombie (signalement utilisateur) : conforme au Doom RPG original.** Sprite 220 `mType=0 alt=1 weapon=3`, attaque SFX **5047** (shotgun) ; le legacy `src/EntityMonster.c` définit `Attack1=5046` (pistolet) et `Attack2=5047`, `src/CombatEntity.c` armes 2/3, `src/Combat.c` choisit son selon bit alternatif. **Pas de correction audio à faire**, ni issue ouverte sur ce seul cas. Résultats Serial sans SHA firmware/env ; PASS borné, pas validation exhaustive. Après test docs-only, vérifier intégration de main avancé et double CI documentaire avant merge ; **pas de fusion sans ordre explicite**.

---

## ARCH-RC19 — lectures dynamiques getLine/view sans wrappers : **PASS matériel CYD borné, CI finale à vérifier** (19 novembre 2026)

[PR #398](https://github.com/Kharn27/DoomRPG-RE/pull/398), [rapport CYD](MILESTONE_PR398_ARCH_RC19_DYNAMIC_LINE_READS_CYD_PASS.md). Suppression de `--wrap=EspMapRuntime_getLine` et `--wrap=EspMapLineState_view` (10→8 production, 13→11 bringup), remplacement par feuilles raw `Base` + façades publiques de composition scope-only ; transaction `renderTurn` conservée. Test du vrai classic CYD : `platformio-device-monitor-261119-230528.log`, **1 994 lignes / 265 803 B / SHA256 `6bd26164941420518d1a3d63fa84dc912d07f5c457a8eaac7aafffad30d1aa82`** : NEW GAME, HUB EXIT, LOAD V11 slot04, reprise + EXIT ; 44 previews, 4 portes animées complètes dont 2 HOLD/RELEASE, 3 dialogues, 23 séquences monstre, 2 HEADROOM_OK et 2 RESIDENTRESET/SYSEXIT, 5 audits FIFO propres, aucune underflow/recovery audio ni panic/WDT, une unique `gapsOver90us=1`, `shapeData/mediaTexels=NULL`. Ancien CI en échec à cause du harnais `paid_interaction_host` resté sur les aliases retirés ; correction host/workflow uniquement après hardware, **ne pas fusionner sans double CI final**. Serial sans SHA de firmware/env ; PASS strictement borné.

---

## ARCH-RC18 — PAK/flash et callback tactile sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #395](https://github.com/Kharn27/DoomRPG-RE/pull/395), [rapport CYD](MILESTONE_PR395_ARCH_RC18_TRANSITION_HANDOFFS_CYD_PASS.md). Base initiale `95ba27cfd486639f8a03e324aedd380956b21388`, HEAD code `69158c99ce63c24f95de940641bc88b4f81e52ca` ; retrait de `--wrap=EspAssetPack_residentBegin` et `--wrap=PlatformInput_setTapCallback` : **12→10 production, 15→13 bringup**. Façades propriétaires explicites → feuilles `Base`, oracle host vrais corps C++, branche refus/rollback PAK et gate WAIT_STATS ; double CI code [push 44533381922](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533381922) / [PR 44533391533](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44533391533), **SUCCESS 218/218 chacune**.

**CYD réel :** `platformio-device-monitor-261119-145206.log` (**2957 lignes, 389231 B, SHA256 `a0a54972b34acf643123a21f37a861995c5fd0d83ff004cbc684d72b72d84ab2`**). Options/Back double tap → NEW GAME/INTRO/Entrance, flash `MAPFLASH ARM` validé → HUB EXIT / `RESIDENTRESET empty=1` / `SYSEXIT MENU-READY` → LOAD V11 slot04 5604B → reprise gameplay, deuxième `MAPFLASH ARM`. **83 VIEWANIM END, 12 DOORANIM COMPLETE (6 HOLD/RELEASE), 7 DIALOG CLOSE, 20 pickups, 60 MONSTERACTIVESEQ COMPLETE, 50 SFXGEN START/END**, 2× `HEADROOM_OK`, 4 audits AudioIntent sans overflow/gap/drop, 0 underrun/recovery non nul, aucun panic/WDT ; `shapeData/mediaTexels=NULL`. **PASS strictement borné :** aucun `WAIT_STATS`/CHANGEMAP ni refus PAK injecté sur hardware ; Serial sans SHA firmware/env. Après test **docs-only**, revérifier CI documentaire et absence de conflit avec main audio parallèle avant fusion.

---

## PR #391 — Pinkie mobile BSP visible + son 5064 à la première fermeture : **PASS matériel CYD borné, double CI de code SUCCESS** (19 novembre 2026)

[PR #391](https://github.com/Kharn27/DoomRPG-RE/pull/391), [rapport matériel](MILESTONE_PR391_MOVING_PINKIE_DOOR_CLOSE_SFX_CYD_PASS.md). Base de code testée d'après contexte utilisateur `78525ce7e5ae2032d054b09a2d7ab8fda678dd8c` (Serial sans SHA firmware / environnement PIO), build code double CI [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530795604) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44530808665) **SUCCESS**. Le cache des feuilles BSP demeure 2 Ko pour sprites immobiles, tandis que les monstres projetés recalculent leur feuille depuis les coordonnées réelles sans cache de leur feuille de spawn. La fermeture MOVE tenue visuellement ouverte pendant le tour monstre conserve `5064` dans un octet réservé du slot animateur (76B inchangés) et le joue **seulement après le premier frame de fermeture présenté**, sans nouveau heap ni modification de collision/tours/IA.

**CYD** : `platformio-device-monitor-261119-144824.log`, **839 lignes / 123 815 octets / SHA256 `3bdbfd3e96d69e33fe805457b1c129e97ed2ec6c1e5e55c1f3434f491e92290c`**. LOAD V11 Entrance, porte 102 `HOLD` ligne 494 → `CLOSE-STAGED` 501 → Pinkie 279 `345->313` avec attaque 531 → `RELEASE` 553 → frame 556 → `PUBLISH 5064` 557 / `CLOSE-START` 559 → fermeture COMPLETE 565. Pinkie reste visible selon le retour utilisateur « Impeccable », ciblable tile313, PV `13->9->4->0` et mort ; `HEADROOM_OK`, heap8 ~59,7 Ko, `AUDIOINTENT AUDIT overflow/gap/drop=0`, `RESIDENTRESET empty=1` puis `SYSEXIT MENU-READY` sans panic. **PASS borné :** pas de rollback/échec de frame ou batch multi-portes injectés sur hardware ; ceux-ci restent couverts en host, pas preuve du CYD. Commits propres après hardware **docs-only** ; intégration de main post-test + double CI avant fusion explicite.

---

## ARCH-RC17 — RNG public byte/word sans wrappers : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #393](https://github.com/Kharn27/DoomRPG-RE/pull/393), [rapport CYD détaillé](MILESTONE_PR393_ARCH_RC17_RNG_PUBLIC_CYD_PASS.md). Sur base exacte `main=2e8f070cddbd4409c222e9d9c6f4fad4ec7e7193`, code `cc66779aa6856de3a57534d6f4ef2e2d4294ad80`, retrait groupé des `--wrap=DoomRPG_randNextByte` et `DoomRPG_randNextInt` : **14→12 wrappers production, 17→15 bringup**. Corps publics C réels transférés au propriétaire `esp_native_rng_replay_guard.c`, ABI `Random_t` 132B conservée et générateur legacy maintenu comme oracle host, pas comme moteur firmware. Test C de **12 000 opérations + 1 024 tirages mixtes byte/word**, lease mot 126→0, **12 mutants adversariaux rejetés**. Double CI sur le code : [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44521012191) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44521021999).

**Capture vraie CYD** : `platformio-device-monitor-261119-140017.log` — **2 169 lignes / 285 191 B / SHA256 `cc1d3296f9ce75b5cc33e2554ba98f07222e4b8b7be0cf96cc53b3705d6db480`**. NEW GAME Entrance → HUB EXIT → LOAD V11 slot04 (5 604B) → combat, 7 ripostes + mort joueur → MAIN. **31 VIEWANIM END, 20 MOVE, 10 TURN, 5 DOORANIM COMPLETE avec 2 HOLD/RELEASE, 16 DIALOG CLOSE, 7 pickups, 30 SFXGEN START/END**, 2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT MENU-READY, tous 5 audits FIFO sans overflow/gap/drop, aucun underrun/recovery ni panic/WDT constaté, `shapeData/mediaTexels=NULL`. **PASS borné** : Serial sans SHA firmware/env ; pas de preuve instrumentée sur CYD du replay RNG word ni de faute injectée, mais contrôles adversariaux host/CI verts. Après test, documentation uniquement ; revérifier double CI documentaire avant merge.

---

## ARCH-RC16 — transactions MOVE explicites : **double CI code + PASS matériel CYD borné** (19 novembre 2026)

[PR #389](https://github.com/Kharn27/DoomRPG-RE/pull/389), [rapport matériel](MILESTONE_PR389_ARCH_RC16_MOVE_TRANSACTIONS_CYD_PASS.md). Base originale `71b912ffd98e3a11d9dd31a59153a1648e35be77`, intégration code `66702c1751fd0922c3a372adf5223610b3b64374` avec `main=73520c22afa0e849807cd75de3540d9a5f826d45`. **2 wrappers production retirés** (`EspNativeGameplayDispatch_commitMove/rollbackMove`) : MoveEvents publics → Dispatch Base → PlayerView, transactions EXIT/ENTER/rollback/leases conservées, `EspPlayerView_commitPreparedMove` reste interposé. **14 production, 17 bringup** ; 4 ELF, oracle réel 4 C/15 mutants, double CI code **SUCCESS** ([push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437515671) / [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44437523419)).

**Capture réelle** `platformio-device-monitor-261119-123629.log`, **3701 lignes / 479904 B / SHA256 `a5d3e545f0bf33565d55dd94e25f6526eddda959a94b101e5ff3be6b1e8beaf1`** : NEW GAME Entrance → 83 MOVE commit, 107 VIEWANIM END, 11 MOVEEVENT COMMIT + 1 entrée dialogue opcode26, 14 portes ARM/COMPLETE + 7 HOLD/RELEASE, 26 pickups, 10 DIALOG CLOSE → EXIT → LOAD V11 slot04 (5604B) → gameplay/décès → MAIN ; **2× HEADROOM_OK, 2× RESIDENTRESET empty=1, 2× SYSEXIT** ; `shapeData/mediaTexels=NULL`, aucun panic/WDT/FAILED. **99 AUDIOINTENT OVERFLOW** présents dans ce log (antérieur à l'intégration audio #390), hors scope RC16, [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Pas de rollback fautif injecté sur hardware ni CHANGEMAP/inverted/SAVE neuve ; PASS borné. Serial sans SHA binaire. Post-test **docs-only**, double CI documentaire requise avant fusion autorisée.

---

## AUDIO #377 — FIFO AudioIntent acquittée par le consommateur : **double CI code + PASS matériel CYD borné** (19 novembre 2026)

[PR #390](https://github.com/Kharn27/DoomRPG-RE/pull/390), [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377) ; [rapport CYD détaillé](MILESTONE_PR390_AUDIO_INTENT_FIFO_CYD_PASS.md). Base réelle `main=73520c22afa0e849807cd75de3540d9a5f826d45`, code HEAD testé selon contexte utilisateur `81a93de01c755491f26f6a1346d6f33e9fca17a0` (**Serial sans SHA firmware ni environnement PIO**). La FIFO bornée 16×8B conserve le peek non destructeur ; le consommateur acquitte seulement après traitement de STOP_ALL / SFX, et le changement de track purge explicitement les intentions de session. Vrai overflow d'un burst non lu reste visible, distinct de `consumerCursorGap` et des rejets PCM. Double CI de code [push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439414707) / [PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44439421061), avec host FIFO 64 événements / burst 20 / STOP / LOAD et compilations natives.

**CYD :** `platformio-device-monitor-261119-111849.log`, **2580 lignes / 341990 octets, SHA256 `60798a294eb57b2bbec0140bc1eb0851a2e1ab3bb46d9e0988a0222fbf11ec92`**. NEW GAME Entrance → SFX caisses/ramassages/dialogue/portes → EXIT/MENU → LOAD V11 slot04 5604B → SFX monstres, portes, pickups → EXIT/MENU ; **63 PUBLISH + 2 STOP_ALL = 65 intentions, 59 ACK + 6 handoff-discard, pending=0, overflow=0, cursorGap=0, PCM-drop=0** sur 5 AUDIT ; **39 SFXGEN START/END sans DROP, 19 SFXP1 MIX, 5045 long SFXP2 complet, 7× 5063 et 4× 5064**, defer 5060 PAK puis MIX réalisé. Six clocks 22013Hz ; 12 STREAM `underflows=0`, cinq FINAL `underruns=0 recoveries=0`, deux RESIDENTRESET `empty=1` et deux SYSEXIT ; `HEADROOM_OK` deux fois. L'anomalie de rendu indiquée par l'utilisateur est **hors scope**, traitée par un autre dev. PASS borné par les logs de pipeline et le retour du testeur, pas une preuve acoustique instrumentée ; burst matériel >16 non consommé seulement testé en host. Après test **docs-only** ; vérifier double CI finale avant merge explicite, ne pas merger `main` automatiquement.

---

## ARCH-RC15 — 3 wrappers des transactions OPENLINE/destructibles retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #388](https://github.com/Kharn27/DoomRPG-RE/pull/388) ; [rapport matériel détaillé](MILESTONE_PR388_ARCH_RC15_LINE_DOOR_TRANSACTIONS_CYD_PASS.md). Branche repartie du `main=5712961c0c9355ab1196d88d8f4a1791b17a7681`, code HEAD testé d'après contexte `cbee916a7d3b643a556dabb8c9eb9125259e2f53` (**Serial sans SHA firmware ni env PIO**). Suppression de `--wrap=EspMapLineState_applyDoorCommand`, `--wrap=EspNativeGameplayDestructible_executeLineDeath`, `--wrap=EspNativeGameplayDestructible_rollbackLineDeath` ; composition publique portes par `EspMapLineState_applyDoorCommandBase` → animation ou rollback, décès porte bloquée via **Base OPENLINE** sans animation régulière, puis **DESTRUCTIBLETURN ARM → REQUEST** différé (rollback annule l'intent uniquement s'il réussit et correspond à la ligne). Inventaire ELF **19→16** production/inverted/trace et **22→19** bringup ; `renderTurn/getLine/view` conservés ; tests C de **5 corps réels** + **12 mutants rejetés**, scan 178+ TU, quatre profils builds ; double CI code **SUCCESS** [push #44421742410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421742410), [PR #44421812716](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44421812716).

**Capture CYD :** `platformio-device-monitor-261119-014948.log` — **3 124 lignes / 402 864 octets / SHA256 `a1e9fb42518a938f40011468107eace8fb8c6d2b7e0f18adc9bfd67361f0b13b`**. NEW GAME Entrance → **8 DOORANIM ARM / 8 COMPLETE / 4 HOLD–RELEASE–POST-MONSTER-COMPLETE**, **4 SNAP non régulières** ; **porte bloquée ligne 201 détruite à la hache** `DESTRUCTIBLETURN ARM n=1`, `DESTRUCTIBLE COMMIT ... Door cleared! ... open=0->1`, `DESTRUCTIBLETURN REQUEST n=1`, **tour monstre #59 délivré exactement une fois**. HUB/System EXIT → menu → LOAD V11 slot04 (5604B, reprise des overlays/monstres) → nouvelles portes et gameplay → deuxième EXIT/menu. **91 VIEWANIM END, 24 PLAYERRES COMMIT, 12 DIALOG CLOSE, 34 SFXGEN START/END sans DROP, 2× HEADROOM_OK, 2× RESIDENTRESET released=18008 empty=1, 2× SYSEXIT MENU-READY**, shapeData/mediaTexels NULL, aucun panic/WDT/DOORANIM FAILED. **54 AUDIOINTENT OVERFLOW** (26 première session + 28 seconde) : hors scope, [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377), musique sous-débordement/underruns/recoveries à zéro dans les mesures ; ne pas prétendre qu'il n'y a eu aucune perturbation audible. **PASS borné :** pas de rollback/échec d'animation injecté, `DESTRUCTIBLETURN CANCEL` non exercé, pas de SAVE nouvelle ni LOAD dans System HUB, ni CHANGEMAP/inverted. Après test docs-only, double CI documentaire à vérifier avant merge.

---

## ARCH-RC14 — 4 wrappers SAVE/System HUB/input/session retirés : **double CI + PASS matériel CYD borné** (19 novembre 2026)

[PR #386](https://github.com/Kharn27/DoomRPG-RE/pull/386) ; [rapport matériel et limites](MILESTONE_PR386_ARCH_RC14_SAVE_SYSTEM_HUB_CYD_PASS.md). Base intégrée `main=fe85909babd686bb2041cc74dadf69c514edb519` (inclut #384), code HEAD éprouvé d'après le contexte utilisateur `1af71efebfebacefafbba89ff5f14b14a0debc05` (**SHA firmware / env PIO absents du Serial**). Quatre `--wrap` GNU remplacés par la composition publique explicite **SAVE → HUB raw Base**, **SAVE SYS → classifier raw**, **SAVE SYS → input consume raw**, **SAVE reprime-HUD → session configure raw** ; les deux fermetures internes du HUB contournent SAVE pour éviter une réentrance. Inventaire ELF **23→19** normal/inverted/trace, **26→22** bringup, portes `renderTurn/getLine/view` conservées ; scan 178+ TU, vrai `save_touch.c`, 11 mutants rejetés. Double CI code **SUCCESS** : [push #44412808159](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412808159) / [PR #44412820257](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44412820257).

**Capture CYD** `platformio-device-monitor-261119-000640.log` : **2618 lignes / 346835 octets / SHA256 `906a0a354d054e746632082082e874edc4dc2ba59617f404194c28d315350332`**. NEW GAME Entrance → HUB/System EXIT direct ARM/CONFIRM → MENU ; **LOAD V11 slot04 5604B via la carte du menu principal** → `REPRIME-HUD refresh=pending clear=ready`, `ENGINESESSION RESUME`, combats/portes/dialogues/pickups → HUB/System EXIT direct ARM/CONFIRM → MENU. **65 VIEWANIM END, 8 DOOR COMPLETE + 3 HOLD/RELEASE, 8 dialogues CLOSE, 20 PLAYERRES COMMIT, 28 SFXGEN START/END sans DROP**, **2× HEADROOM_OK**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY resident=empty**. `shapeData/mediaTexels=0x0`, aucun panic/WDT/FAILED ; toutes les fins de musique `underruns/recoveries/gapsOver90us=0`. **44 `AUDIOINTENT OVERFLOW` après LOAD** : comportement antérieur suivi dans [#377](https://github.com/Kharn27/DoomRPG-RE/issues/377), pas preuve de dropout audible ; issues audio #382 et barils #371 hors scope. **Couverture limitée : pas d'écriture SAVE nouvelle, pas de LOAD depuis System HUB, ni Back/échec injecté/CHANGEMAP sur cette capture** ; CI teste le compositor et les routes, pas la persistance SD. Après test, uniquement rapport/index docs-only ; double CI documentaire à revérifier avant merge.

---

## AUDIO-DOOR — PR #387 : original 5063 ouverture au premier frame, fermeture 5064 inchangée — **PASS matériel CYD borné** (19 novembre 2026)

[PR #387](https://github.com/Kharn27/DoomRPG-RE/pull/387) ; [rapport détaillé](MILESTONE_PR387_AUDIO_DOOR_SFX_CYD_PASS.md). Code testé selon le contexte utilisateur `30484489fe5d028a130dc7d2e1b466acc75fdfee` (**SHA binaire non présent dans Serial**), double CI code **SUCCESS** [push 44433047532](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433047532) / [PR 44433054831](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44433054831). Publication du `5063` après le **premier frame d'ouverture régulier physiquement présenté**, avec service immédiat du mixeur coopératif au point sûr PAK fermé : plus d'attente des quatre frames ; stage SELECT strict, déduplication au commit, fallback post-commit des lignes non régulières. `5064` conserve ses points de publication de fermeture.

**Capture CYD** `platformio-device-monitor-261119-020828.log`, **1986 lignes / 257251 octets / SHA256 `570088d78f287d98994d5304e5d79c8617775957892bd92815c89f09b5f5219c`** : **3 ouvertures ligne 275**, chacune `RA2B frame1 → OPEN-START 5063 → SFXGEN START/END → frames2..4 → COMPLETE`, **3 fermetures** HOLD/COMMIT 5064/RELEASE/COMPLETE ; après LOAD V11 slot04, **ouverture/fermeture ligne 113** et 2 SNAP non régulières (chacune 5063 post-commit). **8 ARM/COMPLETE, 4 HOLD/RELEASE, 4 OPEN-START, 6 DOORSFX COMMIT (4 close + 2 SNAP), 26 SFXGEN START/END et 0 DROP, 2× HEADROOM_OK, 2× RESIDENTRESET empty=1 et SYSEXIT MENU-READY**. Heap8 gameplay ~59 Ko, `shapeData/mediaTexels=0x0`, aucun panic/WDT ; STREAM `underflows=0` et FINAL `underruns=0 recoveries=0`. **29 AUDIOINTENT OVERFLOW après LOAD** : hors périmètre, [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377), pas preuve d'un jeu audio sans perte d'intents. Utilisateur « C'st mieux :) ». PASS limité : ni erreurs de frame injectées ni fusion ARCH-RC15 prouvées sur hardware ; CI d'intégration après mise à jour avec main requise.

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

## ARCH-RC6 — reset d'input transition-first sans linker --wrap : PASS CYD (17 novembre 2026)

[PR #367](https://github.com/Kharn27/DoomRPG-RE/pull/367), [milestone complet](MILESTONE_PR367_ARCH_RC6_INPUT_RESET_BOUNDARY_CYD_PASS.md). Départ vrai `main=70de375aa7cacb0650ff5bb8001f904b8a053e27`, code testé `6a2c7a2a477cd9255ba17f1dd5ee09e44dd14089`. Suppression unique de `--wrap=EspNativeGameplayInput_reset` : appel direct de `EspNativeGameplayTransition_reset` avant remise à zéro de l'intention input ; lien **fort en firmware**, faible seulement dans tests hôte autonomes. Oracle C de source réelle : 3 modes de liaison/3 resets chacun + 7 mutants négatifs. Double CI sur code [push 43995807158](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995807158) / [PR 43995814330](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43995814330) SUCCESS. Vrais ELFs Xtensa déclaration/liaison/appel-témoin **40/40/40** normal/inverted/trace, **43/43/43** bringup. Capture CYD TFT alternatif `platformio-device-monitor-261117-025241.log`, 1481 lignes SHA256 `10c25dab4a494307119ce3fe17171131bbd66aadb68c87612474030a3199852a` : nouvelle partie Entrance avec dialogue+HUB+EXIT, puis LOAD V11 slot04 5604 B avec portes/Malwrath/combat+HUB+EXIT ; 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× `MAPFLASH REUSE HIT`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RAMBUDGET HEADROOM_OK`, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY resident=empty`. Audio final 0 underrun/recovery/gap>90us et `heap8After=127052` identique à deux reprises ; aucun panic/WDT ni REFRESH-FAILED. **PASS matériel borné** : pas de WAIT_STATS/CHANGEMAP exercé ni de PIXEL golden/re-stage flash. Après PASS, docs-only, CI HEAD documentaire avant fusion. **Nouvelle cadence souhaitée : lots de plusieurs wrappers cohérents par PR/test CYD, jamais 40 flashes successifs.**

---

## ARCH-RC5 — direction HUD postprojection sans linker --wrap : PASS CYD (17 novembre 2026)

[PR #366](https://github.com/Kharn27/DoomRPG-RE/pull/366), [milestone matériel complet](MILESTONE_PR366_ARCH_RC5_HUD_DIRECTION_POSTHOOK_CYD_PASS.md), base `main=174a22fed5a5d254fdeb6a9f576be8fd8d955953`, code/test CYD `4390537a0d6802cee80b4e23a3c8ecac28dbef7c`. Un seul `--wrap=EspNativeGameplayHudDirection_render` retiré : désormais `EspNativeGameplayProjectionOverlay_afterHudDirectionRender()` après clôture PAK et `free(scratch)`, post-projection et `[PLAYERHUD] REFRESH-FAILED` conservés, aucune mutation gameplay/renderer 3D/audio/sampler R-B. Oracle vrai C++ : 12 scénarios + 12 mutants ; doubles CI code [push 43992997441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43992997441) et [PR 43993006010](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43993006010) SUCCESS ; ELFs réels déclaré/lié/témoin **41/41/41** normal/inverted/trace et **44/44/44** bringup. Log CYD `platformio-device-monitor-261117-021636.log` (1762 lignes, SHA256 `036ba6168c57dc1984ece9d3a31046a154a401f68d2c5dbedaf42cc18f321af0`), profil TFT alternatif : fresh Entrance puis LOAD V11 slot04, six rotations dont cinq dans la première session, HUD/porte/dialogue/pickup/combat/SFX/HUB. 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× loading à 100%, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY resident=empty`. Deux `M_STALKS` finales à 0 underrun/recovery/gap>90µs ; `heap8After=127052 largest8=86004` identiques, `[ALIVE]` min échantillonné 59564/60236 B, `HEADROOM_OK` deux fois, aucun panic/WDT ou `PLAYERHUD REFRESH-FAILED`. **PASS matériel borné** ; pas de golden pixel R-B, de nouvelle carte, de flash MISS, de path d'échec PAK réel. Après PASS : docs-only et double CI HEAD documentaire avant fusion, puis reprise sur vrai SHA de `main`.

---

## ARCH-RC4 — observation des lectures PAK sans GNU ld --wrap : PASS CYD inverted (17 novembre 2026)

[PR #363](https://github.com/Kharn27/DoomRPG-RE/pull/363), [rapport matériel](MILESTONE_PR363_ARCH_RC4_READ_RANGE_OBSERVER_CYD_PASS.md), base exacte `main=1e9c1268c30c1051836be6fb066e6d927064415e`. Une seule interposition active retirée : `--wrap=EspAssetPack_readRange` -> paire de hooks C explicites `EspAssetPackIoProbe_beforeReadRange/afterReadRange` autour du cœur PAK inchangé (SD/source-probe/raw-flash/cache/échecs/zéro octet) ; TRACE conserve baseline, chronométrage et flush à 64, INFO ne chronomètre pas. **Code flashé `912678056082d72bbd3291230b1f6427ad4a0221`**, oracle C++ vrai corps : INFO/TRACE, 17 chemins, 64-call threshold + 11 négatifs ; double CI code [push 43984410493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984410493) / [PR 43984421724](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43984421724) SUCCESS ; vrais ELF déclaré/lié/témoin **42/42/42** normal/inverted/trace, **45/45/45** bringup. Vrai CYD inverted : log `platformio-device-monitor-261117-014629.log` (2043 lignes, SHA256 `caf4e52784f66d02744422531d851156c5d044aeb5c7c8dcd6b79159ff0b687e`) : fresh Entrance + LOAD V11 slot04 (5604 B) Entrance, deux `MAPFLASH REUSE HIT`, 2× `ENGINESESSION READY shapeData=mediaTexels=0x0`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RESIDENTRESET heap8=88228->106236 released=18008 ... empty=1`, deux `SYSEXIT MENU-READY resident=empty`. Audio non modifié : 0 underrun/recovery/gap>90µs sur les deux sessions ; `heap8After=127076` les deux fois, `[ALIVE]` min gameplay 59600/60260 B, pas de panic/WDT. **PASS limité aux chemins INFO exercés** : pas de TRACE ni de lecture refusée sur matériel, changement de niveau, re-stage flash ou golden R-B. Après test **docs-only**, double CI HEAD documentaire avant merge, repartir de vrai `main` après fusion.

---

## AUDIO-LOAD-L1 — musique après loading, avant première image gameplay : PASS CYD borné (17 novembre 2026)

[PR #362](https://github.com/Kharn27/DoomRPG-RE/pull/362), code testé `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655`, log CYD `platformio-device-monitor-261117-013031.log` (SHA256 `952d8df08dd923eb806a2be66baed926041e29b43cbcdf3fdfcbbcc8bd679008`). En profil TFT `alternate-panel inversion=off` (compatible inverted, la capture ne fournit pas l'entête de compilation) : `TRANSITIONLOAD READY overall=100` puis `RELEASE elapsedMs=5446 frames=8` ; avant l'unique première présentation gameplay, catalogue SFX `P0=9/9`, `P3=83/83`, `ENTRANCEMUSIC PLAY M_STALKS gainDiv=15`, `LOADAUDIO-L1 PRESTART ready=1 elapsedMs=1092 beforeWorldPresent=1 queued=15784/16384`, et enfin `ENGINESESSION FRESH-VISIBLE`. Flash **REUSE HIT**, aucun transfert MISS. L0 : `maxVisibleGapMs=3493` contre ring `743ms`, `playback=deferred` pendant le loading ; ce gap **n'est pas** une preuve d'underrun DAC. Musique stable pendant au moins **90,289 s** : `underflows=0`, `recoveries=0`, `maxSilentFrames=0`, `gapsOver90us=0`, `minQueued=11928`, `maxReadUs=4279` ; deux pickups `5060` mixés, `heap8=60708 largest8=45044` stables en jeu, `shapeData=mediaTexels=0x0`. **PASS limité à START → intro → Entrance/REUSE HIT avec SOUND ON**. Non éprouvés dans ce log : SOUND OFF, LOAD, autre carte, flash MISS/copier SD→flash, teardown en fin de session et rendu comparatif physique ; capture arrêtée en gameplay. Le palier visuel à 100 % et la synchronisation subjective restent à confirmer par l'utilisateur. [Rapport détaillé L1](MILESTONE_AUDIO_LOADING_L1_PENDING_CYD.md). Deux CI code SUCCESS sur `2ce72ea0a4b9262aa0f114ae9d68df1a439b2655` ; CI documentaire à revérifier après ce commit. **Pas de merge implicite.**

---

## AUDIO-SFX-P3 — catalogue complet des 92 WAV : PASS CYD (16 novembre 2026)

[PR #358](https://github.com/Kharn27/DoomRPG-RE/pull/358), [milestone P3](MILESTONE_AUDIO_SFX_P3_NATIVE_CATALOG_PENDING_CYD.md), code `45668f16804126632ff89f81ac572cc0a2414ff5` sur classic CYD `esp32-cyd`, log utilisateur `platformio-device-monitor-261116-211513.log` (16 novembre 2026). `[SFXP3] END scanned=83 p0=9 totalOriginalWav=92 present=83 pcm=83 ima=0 other=0 invalid=0 heap8=81624->81624 delta=0`. Les 9 WAV P0 sont aussi présents/PCM (9/9), soit **92/92 originaux PCM16 mono 8 kHz**, inventaire complet via PAK flash vérifiée, accès en-têtes ≤512B, sans heap/ZIP/SD SFX. 83 nouveaux WAV de 220 à 3780 ms ; **68/83 >697ms**, durée maximale approximative de lecture monobloc sous ring 16KiB avec lead 1024 frames à 22050Hz : P4 doit donc étendre la **voix segmentée** P2 (5045). Témoin dégâts joueur `5081` =1380ms, douleur monstre `5085` =800ms, `5089` =840ms, mort `5090` =740ms et `5138` =3780ms, sans activation sonore à ce jalon. Six `[SFXP1] MIX` 5046/5060, aucun drop/partial dans la capture. `[ENTRANCEMUSIC] STREAM` jusqu'à 51125ms, 1125807 frames, **0 underflow, 0 recovery, 0 gapsOver90us**, `minQueued=13933`, `maxReadUs=4417`, `heap8=59604` min en activité observée. Le log s'arrête **pendant le gameplay**, donc aucun `FINAL` ni teardown à revendiquer ici. Double CI du code P3 `SUCCESS` [PR 43871839966](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871839966)/[push 43871783941](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43871783941). **PASS CYD P3 strictement pour le scan ; les sons ennemis restent à implémenter.** Demande utilisateur suivante : renforcer légèrement le volume relatif SFX ; ajustement distinct après cette preuve, avec un nouveau test CYD requis.

---

## AUDIO-SFX-P2 — extincteur et volume SFX : PASS CYD sur #357 (16 novembre 2026)

[PR #357](https://github.com/Kharn27/DoomRPG-RE/pull/357), [milestone P2](MILESTONE_AUDIO_SFX_P2_FIRE_GAIN_PENDING_CYD.md), **source testée sur classic CYD normal `esp32-cyd`** : `eb0ab2f1cbc20a8e50ea762bbca9c79e479049f0` (double CI du code SUCCESS [PR 43860394116](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860394116)/[push 43860383855](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43860383855)). Retour Serial utilisateur du 16/11/2026 : **trois** `FIRE-COMMIT` (seq 91/95/99), chacun publie `5045`, mixage segmenté terminé `[SFXP2] MIX id=5045 totalMixed=17640` (0,8 s) sans `PARTIAL` dans les traces fournies ; l'utilisateur confirme entendre l'extincteur. Lors des acquisitions Fire Ext et Axe : `[SFXP2] DEFER id=5060` quand la page d'aide détient le PAK, puis `[SFXP1] MIX id=5060` après fermeture du dialogue. Musique simultanée jusqu'à `FINAL frames=1829217` (~83 s), **0 underrun / 0 recovery / 0 gap>90 µs**, lectures SD max **4298 µs**, RAM gameplay `heap8` min **57180 B**, `largest8=45044`, teardown `heap8After=127080`, `timer=OFF dacPad=OFF file=CLOSED`. `shapeData=mediaTexels=0x0` à la sortie. Aucun nouveau test de volume étalonné, de polyphonie ou de SFX ennemis ; intention `5081` publiée lors d'une attaque de monstre mais hors IDs jouables `{5045,5046,5060}`. **Prochaine étape : [issue audio globale #261](https://github.com/Kharn27/DoomRPG-RE/issues/261), sur une seule branche issue du vrai main après fusion #357.** Aucune mutation gameplay ni du volume musical à cette étape post-test documentaire.

---

## AUDIO-SFX-P0 — inventaire original PAK PCM16 mono 8kHz : PASS CYD (16 novembre 2026)

[PR #352](https://github.com/Kharn27/DoomRPG-RE/pull/352) ; [milestone matériel](MILESTONE_AUDIO_SFX_P0_PAK_FORMAT_PENDING_CYD.md). Source testée `c7562863470f44fc040850b949fca2d6f429bfea`, log `platformio-device-monitor-261116-012759.log` (SHA256 `69fbc83544a4285c2ad9e6b1ce8b0b5c14cd5c26147361b98db3640410a7ce70`). Classic CYD 4Mo, sans PSRAM, firmware normal `esp32-cyd`. Les neuf WAV `5042/5044/5045/5046/5060/5061/5062/5065/5134.wav` ont tous un en-tête RIFF **PCM 16 bits, mono 8000Hz**, `dataOffset=44`, durées 320–1700ms. `[SFXP0] END present=9 pcm=9 ima=0 unsupported=0 invalid=0 heap8=81696->81696 delta=0` depuis flash PAK vérifiée, aucun playback SFX. La musique R2e indépendante reste fluide : **579956 samples (~26,3s), 0 underrun, 0 recovery, 0 ISR gap>90µs**, SD max 4124µs, heap8 min observé 59232B, retour 127152B, DAC/timer/file arrêtés, exit-to-menu propre. PASS P0 pour cet inventaire **partiel de 9 SFX**, pas encore SFX audibles ni preuve pour tous les sons du PAK. P1 : lire PCM16/8k via offsets PAK, mixer borné au producteur 22050Hz DAC2 avec musique sans allouer de fichiers entiers.

## ARCH-RC3 — seconde interposition PAK active retirée : PASS CYD inverted (17 novembre 2026)

[PR #361](https://github.com/Kharn27/DoomRPG-RE/pull/361), [milestone](MILESTONE_PR361_ARCH_RC3_RESIDENT_END_HOOK_CYD_PASS.md), base GitHub réelle `main=661eae9721568cea1e322e8a16d102fc173a656b`. Migration bornée `--wrap=EspAssetPack_residentEnd` → `EspAssetPackIoProbe_beforeResidentEnd()` explicite dans le propriétaire PAK, avant le test `openReady` (flush TRACE `resident-end`, puis invalidation baseline, **même fermeture refusée**). Contrat PAK/cache/flash inchangé ; aucun changement audio, gameplay, LCD, framebuffer, renderer. Code réellement testé `04b9ff315f5714c7180301d734181acbbaf9e978` : oracle hôte vrai C++ **8 parités + 12 négatifs**, double CI [PR 43967112121](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967112121) / [push 43967102641](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43967102641) **SUCCESS**, vrais ELF déclaré/lié/témoin `esp32-cyd 43/43/43`, `esp-cyd-inverted 43/43/43`, `esp32-cyd-bringup 46/46/46`, `esp32-cyd-trace 43/43/43`. Vrai CYD **inverted** (`platformio-device-monitor-261116-235307.log`, SHA256 `7d148e00a91acb7a4850e7ffbf2a9925c122b2098597163fcdfa6e46ed219343`, 2249 lignes) : fresh Entrance + LOAD slot04 V11 (5604 B) Entrance, 2× `MAPFLASH REUSE HIT`, 2× `TRANSITIONLOAD RELEASE progress=100`, 2× `RESIDENTRESET ... released=18008 ... empty=1`, 2× `SYSEXIT MENU-READY resident=empty` ; `shapeData=mediaTexels=NULL`, audio 0 underrun/0 recovery sur chaque session, `gapsOver90us=1/2`, `heap8After=126876` deux fois, heap8 min ALIVE gameplay `56520 B`, aucune panne fatale. Cas TRACE et refus `openReady` couverts hôte, pas sur le matériel ; une seule carte flash réemployée, aucune preuve R-B full-frame. **PASS RC3 ; post-test docs-only, double CI documentaire à valider avant merge**.

---

## ARCH-RC2 — première interposition native active retirée : PASS CYD inverted (16 novembre 2026)

[PR #359](https://github.com/Kharn27/DoomRPG-RE/pull/359), [milestone complet](MILESTONE_PR359_ARCH_RC2_RESIDENT_STATS_HOOK_CYD_PASS.md). Base initiale réelle `main=721e3fe8759f443c30bd7ebcceb1220340e79871`. Remplacement d'une seule interposition **active et liée** `--wrap=EspAssetPack_residentResetStats` par deux hooks C explicites avant/après la vraie remise à zéro des compteurs PAK ; TRACE conserve `reportIoSample("resident-reset")` avant et `invalidatePhysicalBaseline()` après. Code `4856581dae98037c5cbf61f9ad30603783196c32`, quatre modes hôte + six négatifs PASS ; doubles CI code [PR 43951075947](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43951075947) / [push 43950975480](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43950975480) SUCCESS. Vrais ELF : normal/inverted/trace **44/44/44** flags/owners/témoins directs, bringup **47/47/47**, parité release et interdiction de résurrection. **CYD réellement testé en `esp-cyd-inverted`** (le log « alternate-panel inversion=off » signifie bien profil LCD alternatif), `platformio-device-monitor-261116-223920.log` SHA256 `2d2bfe5d1e1e8b959acaa3a016bbdcde3dfed2124f07f9230c4f530e6666f0ad` : fresh Entrance + LOAD V11 Entrance, deux `MAPFLASH REUSE HIT`, deux `RESIDENTRESET ... empty=1`, deux exits menu, `shapeData=mediaTexels=0x0`, `heap8` min ALIVE **57180 B**, deux fins musique avec **0 underrun/0 recovery**, `heap8After=127080`, timer/DAC/fichier fermés, aucun panic/WDT. Aucun changement de carte ni profil normal physique testé dans ce log ; pas de preuve pixel R-B ou TRACE runtime. Le main a avancé en parallèle sur l'audio, laissé hors de cette PR. **Code figé après PASS : docs-only, revalider double CI HEAD documentaire avant merge ; ne pas merger sans accord.**

---

## ARCH-RC1 — suppression des deux derniers flags --wrap bringup non liés, double CI PASS (16 novembre 2026)

[PR #355](https://github.com/Kharn27/DoomRPG-RE/pull/355), [milestone complet](MILESTONE_PR355_ARCH_RC1_DORMANT_BRINGUP_WRAP_RETIREMENT_CI_PASS.md). Base vérifiée du `main` après fusion #354 : `34b9ddce42354fa65cbcf1e7b81aae1568a4ac6f`. Sur la base des vrais quatre ELF ARCH-RC0, seuls `DoomRPG_probeNativeMenuSpriteFrame` et `DoomRPG_probeNativeMainMenuOverlay` étaient déclarés comme `--wrap` en bringup **sans aucun corps `__wrap_*` lié**. Le commit code `7c7e429c29e117840fbf6016d559ddb2d7b8210b` retire **uniquement leurs deux flags bringup** : désormais normal/inverted/trace **45 déclarés/45 liés/45 témoins directs**, bringup **48/48/48** avec ses trois diagnostics conservés ; le test `native_wrap_linkage_inventory_host.py` refuse la résurrection de ces deux flags, un symbole lié résiduel ou toute frontière configurée sans propriétaire. Les trois wrappers logging ESP32 sont distincts des 45 métier. Double CI code [PR 43782887871](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782887871) / [push 43782850481](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43782850481) **SUCCESS**, quatre builds et audits réels, parité release. **Aucun `ESP32/src`, `src`, option production, audio R2e, LCD, PAK ni framebuffer modifié ; aucun résultat hardware nouveau.** Le prochain R-C2 devra migrer **une** frontière active avec preuves de comportement et Serial CYD si firmware modifié. R-B attend toujours le golden original full-frame. Double CI finale post-doc et accord explicite avant fusion.

---

## ARCH-RC0 — 45 frontières linker natives réellement liées sur quatre firmwares, double CI PASS (16 novembre 2026)

[PR #354](https://github.com/Kharn27/DoomRPG-RE/pull/354), [milestone et limites](MILESTONE_PR354_ARCH_RC0_WRAP_ELF_INVENTORY_CI_PASS.md), base réelle du `main` fusionné #351 : `4844d4da3c65e7b4fd9ea4117a76ac676d23e764`. **Aucune extraction renderer engagée prématurément** (R-B attend une preuve desktop originale full-frame). Nouveau test `native_wrap_linkage_inventory_host.py` : lit le vrai `platformio.ini`, vérifie fail-closed doublons/malformed, puis audite avec `nm -S` et `objdump -d` les **quatre ELF** compilés ; rapporte et archive quatre JSON métadonnées. Résultat code `74a3ab8531f6beb574f436fa5cc0ed7e7b6a519a` : **45/45** wrappers natifs du normal et inverted **liés et avec témoin direct call/jump**, idem trace ; bringup 48/50, deux anciennes sondes sans symboles. Trois wrappers `__wrap_esp_log_write`, `__wrap_esp_log_writev`, `__wrap_log_printf` viennent du toolchain, pas des flags métier, avec refus des propriétaires inconnus. Parité normal/inverted préservée. CI [PR 43781252701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781252701) et [push 43781245851](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43781245851) **SUCCESS** sur le code et les quatre builds. **Linké ≠ exécuté au runtime ; absence de call direct ≠ absence de callers indirects.** Aucun `--wrap` supprimé, aucune source C/C++, audio R2e, LCD/FB, PAK, RAM/gameplay modifiés, aucun test CYD nouveau nécessaire. Suite : R-B avec preuve pixel originale, puis R-C1 par interface native et parité strictes sur **une** interposition. CI post-doc à revalider, pas de fusion sans accord.

---

## Architecture post-SDL — chantier SDL firmware terminé ; preuve quatrième build et feuille de route native (16 novembre 2026)

[PR #351](https://github.com/Kharn27/DoomRPG-RE/pull/351), [audit complet](ARCH_POST_SDL_AUDIT.md). Départ du vrai `main=c3be0e7b9bb1a5b521a3962bc0210065add8214f` après fusion #349. **Décision : le désengagement SDL est clos côté firmware**, pas de SDL-F37 artificiel. Les 21 TUs C DoomDesktop ne sont plus compilées ; shims et headers SDL restent uniquement en oracles historiques hôte. Le vrai graphe de dépendances GCC `.d` exclut SDL et ZIP runtime. Cette PR renforce l'audit direct du **quatrième** profil `esp-cyd-inverted` : ses `.d` et son ELF réel sont contrôlés explicitement (les trois autres profils gardent leur comparaison SDL-A historique). **Code CI validé** `5c2e83a2bf8035927a1835b358d85d190395c03f` : [PR #43778489195](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778489195) et [push #43778458637](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43778458637), **SUCCESS** tous deux, quatre firmwares PlatformIO et parité des deux moteurs LCD ; audit inverted direct SUCCESS. Aucun code firmware, flags, écran, audio R2e, PAK, `shapeData` ou `mediaTexels` modifié : CI-only, **pas de nouveau PASS CYD** ni gain RAM/flash annoncé. Dette restante **non-SDL** : ABI de structures legacy, résolution de texels muraux encore mêlée au raster, et 45 `--wrap` natifs. Suite prioritaire : [issue #340](https://github.com/Kharn27/DoomRPG-RE/issues/340), R-B après preuve pixel originale complète, puis R-C par interposition. HEAD documentaire à revalider en double CI avant merge ; **aucune fusion automatique**.

---

## SDL-F36 — dernier header SDL de compatibilité sorti des includes firmware, double CI PASS (15 novembre 2026)

[PR #349](https://github.com/Kharn27/DoomRPG-RE/pull/349), [milestone](MILESTONE_PR349_SDL_F36_CORE_HEADER_ORACLE_CI_PASS.md). Départ sur le vrai `main=3fb287dc759cc6bd6d121b18a4a3f4d8fb8f9355` après fusion vérifiée de #348. `ESP32/include/SDL.h` → `ESP32/test/oracles/SDL.h` **blob exact `da1040d4fa36f70cafe1141f0d6e573741a3d575` (renommage Git 0 ligne modifiée)**. Aucun autre header SDL ne reste dans `ESP32/include` (F35 avait sorti `SDL_mixer.h`). Les tests d'ABI desktop, geometry, SDL-A, Root/Render/RNG utilisent maintenant des includes **explicitement host-only** : adaptations ciblées des scripts Python et des commandes `cc` inline du workflow. Le script SCons refuse toute réintroduction du header dans `include` ou la disparition de l'oracle ; le vrai script est exercé en faux projet adversarial. Nouveau C11 F36 : blob Git, tailles et aliases `SDL_Rect/SDL_Texture/SDL_Color` inchangés. Des imports `<SDL.h>` peuvent encore apparaître **dans des branches host/geometry** des sources communes, mais le compilateur Xtensa réel ne les inclut pas (contrôle F30 `.d`), et aucun code firmware/flags/release LCD n'est modifié.

**Commit de code validé `629c7562215319c88c5b17e7147b43c995cbd101`** : CI [PR 43765337965](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765337965) **175/175 SUCCESS** et [push 43765333693](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43765333693) **174/174 SUCCESS** ; tests hôte, quatre environnements PlatformIO, parité `esp32-cyd`/`esp-cyd-inverted`, audits compiledb/.d/ELF sans symboles SDL. Les premiers runs F36 ont échoué dans des probes hôte historiques utilisant encore l'ancien chemin, puis ces chemins ont été corrigés sur la branche avant le double PASS. **Milestone host-only : pas de nouveau flash matériel, PASS Serial, gain RAM/flash, changement audio/rendu/PAK/gameplay ou calibration LCD revendiqué.** Documentation ajoutée strictement après double PASS ; CI du HEAD documentaire à revérifier avant fusion.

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

## SDL-F35 — compatibilité SDL_mixer retirée des includes de production, double CI PASS (15 novembre 2026)

[PR #348](https://github.com/Kharn27/DoomRPG-RE/pull/348), [milestone](MILESTONE_PR348_SDL_F35_MIXER_HEADER_ORACLE_CI_PASS.md). Départ depuis le vrai GitHub `main=593631bc67c61a23c10acc04780fefa7966bf358` (PR #346 fusionnée). `ESP32/include/SDL_mixer.h` a rejoint `ESP32/test/oracles/SDL_mixer.h`, **renommage strict de blob** `59fe49318cb550277f999b5c6307c746eb7f6ad8`, 0 ligne modifiée. `src/Sound.h` et toutes les sources firmware restent inchangés : `Mix_Chunk` est déjà opaque côté ESP32-native depuis SDL-F31 ; les modes desktop et geometry chargent toujours le véritable header via le chemin d'include test uniquement. F23 et F31 conservent leurs comparaisons C11 avant/après ; F35 vérifie le blob, l'absence de production et l'ABI dans trois modes. Le pré-script SCons refuse le retour du fichier en production et l'absence de l'oracle, avec deux cas adversariaux réels. `SDL.h` reste provisoirement sous `ESP32/include` pour les autres oracles, sans suppression forcée.

**Commit de code `0b9ab6d01407b86e43293d47ed20c0d886125f88`**, double CI [PR 43762478877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762478877) et [push 43762438757](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43762438757) : **173/173 SUCCESS sur chacune**, tests hôte F23/F31/F35 et script adversarial, quatre builds PlatformIO, compiledb/ELF et parité du moteur commun entre `esp32-cyd` / `esp-cyd-inverted`. F35 est un changement **host-only**, aucun flash CYD nouveau nécessaire, aucun PASS hardware, gain de RAM/flash ni changement PAK/ZIP/gamma/FB/render/gameplay revendiqué. Après validation : documentation Markdown uniquement, CI finale post-doc à vérifier avant merge.

---

## SDL-F34 — header d'attachement SDL devenu oracle hôte, CI PASS (15 novembre 2026)

[PR #346](https://github.com/Kharn27/DoomRPG-RE/pull/346), [milestone](MILESTONE_PR346_SDL_F34_PLATFORM_HEADER_ORACLE_CI_PASS.md). Base GitHub `main=84390da3937913db64ecc18876ac328c0f534765` après fusion #345. Renommage **strict** de `ESP32/include/esp32_sdl_platform.h` vers `ESP32/test/oracles/esp32_sdl_platform.h` (Git blob identique `6d89897ebbcccaba4dd7e041520fc7776bae6142`, 0 ligne modifiée). Le header expose seulement `Esp32Sdl_attachDisplay(TFT_eSPI*)`, réservé au shim SDL déjà host-only F33. Le pré-script SCons refuse un header réintroduit en include firmware et exige l'oracle; le faux projet teste les deux refus. Le test SDL-F3 fixe le blob exact et vérifie les imports absents de `src/include`; le test C++ du shim reste exécutable. **CI commit code `597798ac4e283d79fffb47d033167c06be8b0b0e` : [run 43759889292](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43759889292) 172/172 SUCCESS**, tests hôte, quatre firmwares, double build, compiledb/ELF. `SDL.h` / `SDL_mixer.h` restent nécessaires aux oracles desktop/geometry et ne sont pas déplacés. Aucune TU de production compilée ni fonctionnalité modifiée; aucun gain RAM/flash ni **nouveau PASS CYD** revendiqué. Documentation seulement après ce PASS, CI HEAD final à vérifier avant fusion.

---

## SDL-F33 — le shim SDL est un oracle hôte, plus une source firmware : CI PASS (15 novembre 2026)

[PR #345](https://github.com/Kharn27/DoomRPG-RE/pull/345), [milestone](MILESTONE_PR345_SDL_F33_SHIM_ORACLE_CI_PASS.md). Base réelle `main=c69844364118a56b30503065aeed95fbfea70a27` après #344. `ESP32/src/esp32_sdl.cpp` déplacé **blob-identique** dans `ESP32/test/oracles/esp32_sdl.cpp` (Git SHA `b8385250706b8b5396c3f3808e5084ad1f318425`, renommage 0 ligne). Les tests SDL historiques exécutent encore le vrai shim C++ ; le pré-script SCons rejette à présent sa réapparition dans `src` et la disparition de l'oracle, deux erreurs testées par le faux projet adversarial. Les filtres PlatformIO restent fail-closed, les headers SDL hôte ne sont pas supprimés. **CI code `713ee11b2224e0d2d5d086c0de162b722f5d3dd1` : [run 43758021712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43758021712), 172/172 SUCCESS** dont quatre firmware, dual-build parité C/C++, ELF/compiledb. Aucune fonction de production compilée changée, aucun gain RAM/flash ni PASS matériel nouveau revendiqué. Commit(s) suivant(s) documentaire(s) seulement ; vérifier la CI finale avant fusion. Prochain audit séparé : headers SDL host-only.

---

## SDL-F32 — ancien BMP SDL déplacé en oracle hôte : PASS CI, sans changement firmware (15 novembre 2026)

[PR #344](https://github.com/Kharn27/DoomRPG-RE/pull/344), depuis `main=cdf990cff2d94d5b70b7fbbc2d999cb46d15237a` après fusion LCD-C2 #343. Deux blobs Git historiques inchangés sont sortis des répertoires de production : `ESP32/src/esp32_bmp.cpp` → `ESP32/test/oracles/esp32_bmp.cpp` (`88a62dfdd3d4fbb2c991dba4d480d4596834563c`) et `ESP32/include/esp32_bmp.h` → `ESP32/test/oracles/esp32_bmp.h` (`f896aa522c6c1cbf3d38852cadc086331f98405a`). L'ancien décodeur SDL_RWops était **déjà exclu** depuis F22 ; les exclusions PlatformIO restent fail-closed. L'oracle F22 exige les deux fichiers hors src/include, les blobs exacts et le lecteur natif PAK. Le contrôle F-B7 est préservé. **CI source `da7cb3e6093f9bf71b275fb7990284fbe281270b` : [GitHub PR run 43755597549](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43755597549), 172/172 SUCCESS**, hôte + les quatre builds PlatformIO + dual-engine + ELF. Aucune TU native compilée ni propriétaire PAK modifié, aucune performance ou RAM gagnée revendiquée, **aucun PASS matériel nouveau**. Suite : déplacement séparé du shim SDL host-only, qui possède davantage de tests historiques. Détails : [oracles README](test/oracles/README.md).

---

## Architecture — invariant durable de double build CYD (15 novembre 2026)

[Contrat commun et test d'inventaire exact](CYD_DUAL_BUILD_CORE_PARITY.md) sur [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Les deux builds **`esp32-cyd` et `esp-cyd-inverted`** utilisent *le même moteur natif* ; l'inverted hérite des flags et sources du normal, en ajoutant uniquement sélecteur LCD + chemin TFT_eSPI propre. Test nouveau `cyd_dual_build_core_parity_host.py` : comparaison de **171 C/C++ TUs réels PlatformIO** et de leurs `-D` par fichier, différence autorisée exclusivement pour le panneau LCD et la métadonnée d'environnement. CI source `9eed5bdff3a519ec7a52573abadae2bf10e4f64f` : [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43746978622) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43746974168), **172/172 SUCCESS**. Aucun fork moteur autorisé. Le profil inverted actuel expérimente E0/E1 ILI9341_DRIVER ; son PASS chromatique sur la vraie dalle reste à confirmer pour **cette version exacte**. Correction du profil historique à faire séparément, sans changer le framebuffer ni le moteur. **Pas de fusion.** Post-doc CI à vérifier.

---

## Architecture #340 — R-A2b PASS classic CYD ; `esp-cyd-inverted` CI PASS/optique en attente (15 novembre 2026)

[Milestone vérifié](MILESTONE_PR341_ARCH_RA2B_CYD_PASS_AND_PANEL_VARIANT.md), [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341). Vrai Serial `platformio-device-monitor-261115-174641.log` **1374 lignes/178492 B**, SHA256 `2cbc5418077fa6f1a1e8b15b6459b36e4f7de0e8b8051a9bff59c67149e0c5ba` : 48 `[RA2B] FRAME`, **10 priming exclus**, **38 post-READY/19 poses distinctes** sur nouvelle partie + LOAD, pas de panic/WDT, heap8 margin **28524/27712** et `shapeData/mediaTexels=NULL`. `backing=flash` sur 38/38 ; médianes total **85954 us**, présent **36664 us**, raw flash **5321 us** ; **aucune latence SD gameplay mesurée**. Golden metadata-only 19 poses, SHA256 `76661cf474c1d451d9df08f3d6d580e13694f8d76dacf4ef7733df72096c5ad0`, hors Git. Malwrath sprite322 réellement tué et **`dropRoll=3803b605`, byte bas `05<51` : pas de drop légitime RNG**, pas d'objet perdu. Nouveau **`esp-cyd-inverted`** : `invertDisplay(false)` seulement vs normal `true`, gamma/TFT/BGR/FB/touch/PAK inchangés ; compile standalone, RAM statique **80736 B identique**, flash **+32 B**. Code candidat `6b4360b76109c2d25f695df2cae73972c55731d3`, double CI [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738809859)/[push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43738804223) **170/170 SUCCESS**. **Optique second CYD à tester ; parité desktop full-frame et C original PAK encore en attente.** CI post-documentation à confirmer ; pas de merge.

---
## Architecture #340 — R-A2b : candidat golden frames + mesures PAK, **CYD en attente** (15 novembre 2026)

Même branche [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [protocole R-A2b](MILESTONE_PR341_ARCH_RA2B_CAPTURE_PENDING_CYD.md). **Code testé `f1e7e32ed0a8d7c1db5c28130281a041e63bfed6`** : instrumentation temporaire et bornée **48 frames cardinales réussies maximum**, FNV 160×120/viewport/monde/HUD + pose, compteurs physiques PAK et chronos SD seek+read versus `esp_partition_read` brut. Aucun second framebuffer, aucune texture map-wide, aucune lecture ajoutée, aucun changement gameplay ou --wrap. Parseur hôte strict `ESP32/test/ra2b_frame_capture_host.py`, capture seulement après READY 3 poses distinctes minimum, JSON empreintes sans assets. [CI PR 43734342617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734342617) et [push 43734337269](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43734337269) **SUCCESS 168/168** chacune. Normal RAM statique 80736 B, flash 861089 B (diagnostic +912 B). **Aucun test nouveau sur CYD ; aucune image golden issue du nouveau firmware ; pas de parité desktop full-frame.** Le log normal utilisateur doit valider les mesures/poses, puis permettre un corpus golden avant R-B. Les fichiers originaux privés ne sont pas publiés. CI post-documentation à vérifier ; pas de fusion.

---

## Architecture #340 — R-A2a, PAK + ZIP originaux vérifiés : empreintes et preuves de frontières (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [rapport origine + goldens](ARCH_RA2A_ORIGINAL_ASSETS_VALIDATION.md), [empreintes reproductibles](test/ra2_original_asset_fingerprints.json). Les fichiers privés fournis par l'utilisateur, PAK v2 **2 457 398 B** SHA256 `cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464` et ZIP **1 940 320 B** SHA256 `9e783fd6fae7185c2fd62f5578f3a8e58e7ca775e99780cd738a1030eac7baed`, contiennent **241 ressources toutes identiques octet pour octet**. Entrance réel : **33 textures logiques / 132 phases / 38 blocs compacts distincts**, atlas hôte 77824 B, FNV `76568395`, **7 divergences voisin brut PAK vs prochain bloc compact sur 37 frontières**. Preuve CYD logical15/actual40→actual68 : **PAK brut `b5` vs vrai compact `11`**, pixels différents ; logical49/actual112→actual116 : `a7` dans les deux. Golden 4096 pixels RGB565 de chaque source : `2d6445f1` / `a57dc6c1`. Aucune donnée de texture originale ajoutée au repo, seulement hashes. Le runner PAK-v2 hôte accepte désormais `--pak ... --zip ... --expect-original` ; **ce binaire C n'a pas été lancé localement sur les uploads**, alors que la validation PAK/ZIP/palettes/offsets et les golden Python originaux l'a été. [CI code PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708950493) + [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43708945976) **167/167 SUCCESS** sur fixtures synthétiques ; CI post-doc à vérifier. Aucun firmware changé, ni RAM/ZIP runtime/--wrap ; pas de PASS full-frame ni mesure SD. Ne pas merger sans demande.

---

## Architecture #340 — R-A2a, PAK-v2 / atlas mural compact : CI PASS hôte, données originales en attente (15 novembre 2026)

Suite de [PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), même branche `agent/esp32-arch-ra-real-span-oracle`, base main inchangée `839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`. [Audit R-A2a](ARCH_RA2A_PACK_WALL_ATLAS_AUDIT.md). Le vrai `src/Render.c::Render_loadTexels` trie les textures de la carte par source et les **compacte** : le voisin de l'atlas desktop est le prochain bloc **sélectionné**, pas forcément le prochain octet brut dans `wtexels.bin`. L'oracle host R-A2a reconstruit le catalogue depuis `intro.bsp` (lines/companions, sprites-texture, floor/ceiling, planes), les quatre phases depuis `mappings.bin` et les couleurs BGR565→RGB565 depuis `palettes.bin`. Il compare les véritables `Render_SpanMode0` et `sampleWallSpan` sur 8192 pixels + quatre nibbles frontière. Les tests synthétiques PAK-v2 vérifient CRC/bornes, divergence avec raw PAK admise, désaccord avec atlas compact rejeté. Source/code test `358aeb05adf3e078859e039cf7e3606dfd39034b`, CI [PR #43701781214](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701781214) + [push #43701777718](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43701777718) **SUCCESS 167/167** chacun ; la CI du HEAD documentaire final reste à valider. Aucun fichier firmware/PAK/wrap/owner RAM modifié, **aucun test du véritable PAK original** faute d'asset fourni et donc aucun PASS parité réelle/full-frame ni mesure SD. Mode local opt-in `python ESP32/test/native_wall_pak_provenance_host.py --pak /chemin/DoomRPG-ESP32.pak`. R-B reste bloqué sur la vraie preuve d'assets et les frames golden ; aucune fusion autorisée.

---

## Architecture #340 — PR #341 R-A1, oracle mural réel : PASS classic CYD (15 novembre 2026)

[PR #341](https://github.com/Kharn27/DoomRPG-RE/pull/341), [audit du contrat](ARCH_RA1_WALL_SPAN_AUDIT.md), [milestone matériel](MILESTONE_PR341_ARCH_RA1_WALL_PARITY_CYD_PASS.md). Base exacte `main=839cc5440a22d6c0a0310bd5bdeeb2dbd674a6c1`, candidat test/code `6a9f4b384649259674e99d3ec82ecc29699be217`. **Tests hôte seulement** (aucun changement du firmware) : vrai `Render_SpanMode0` legacy contre `sampleWallSpan` + resolver natif réels, 2000 cas préexistants + 4098 comparaisons nibble, FNV `ae456812`, traversée 9 pixels/unroll, source successeur non adjacente ; doubles CI candidat [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698457010) et [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43698451658) **166/166 SUCCESS** chacune.

**PASS matériel normal** `platformio-device-monitor-261115-103040.log` : 1997 lignes/240825 octets/SHA256 `fdce8c8f1e85f6f104c619e1239da4f39b0f459e42a41830c7f0922cb8859d2d`, unique POWERON_RESET, PSRAM0, PAK241, START intro→Entrance, HELP/OPTIONS thème INFERNO→CLASSIC, 9 dialogues fermés, 7 portes, 18 miniatures pickup complètes, combat Malwrath HP11→8→0 avec 3 ripostes au total, un drop def99 (cullé player-tile), EXIT ×2 et LOAD V11 slot04 5604 B. RAM marge heap8 **27892/27080 B**, largest8 **61428 B** en gameplay, deux `RESIDENTRESET released=18008 empty=1`, `shapeData=mediaTexels=NULL`, 25 `ALIVE` jusqu'à 133962ms, aucun panic/WDT. **14 `BOUNDARY-INLINE` bornés** : 10× logical15/actual40→actual68 et 4× logical49/actual112→actual116 ; **0 `NATIVEFRAME FAILED`**. Ces 14 logs ne mesurent pas le nombre de pixels frontière ; pas de SAVE neuf ni validation visuelle du drop. Aucune parité full-frame avec vrais assets : R-A2 reste à faire avant R-B. Après PASS : Markdown uniquement et CI post-doc, **ne pas merger sans demande**.

---

## SDL-F31 — Sound.h natif opaque : PASS réel sur classic CYD (15 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [milestone F31](MILESTONE_PR339_SDL_F31_SOUND_OPAQUE_PENDING_CYD.md), [F30 matériel](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md). Candidat F31 source `fbb949ca1b0733a998e9c2856494946bbe5dc1c3` (HEAD doc testé `d007a2b8a5889299d980a58e6b4c8c76fda85288`), `src/Sound.h` déclare `Mix_Chunk` sans importer `SDL_mixer.h` sur ESP32 natif ; hôte/oracle conservent l'import legacy, corps C inchangés, ABI C11 exacte. [CI PR #43629546936](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629546936) et [push #43629542251](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43629542251) **SUCCESS 166/166** ; 513 TUs réels via GCC `.d` : zéro `SDL.h`, `SDL_Video.h`, `SDL_mixer.h` et `Z_Zip.h`; 3 firmwares et ELF SDL-free. RAM statique normale 80736 B, flash 860177 B.

**PASS Serial normal `esp32-cyd`** `platformio-device-monitor-261115-094251.log` (**1530 lignes, 176784 octets, SHA256 `c6a4a6bfac49c71d9deedaba34650af9f9edb7f0f4fb6f273f0616d24f98e6fa`**). Boot unique, PSRAM 0, SD/PAK 241, Options thèmes CLASSIC/INFERNO/PHOSPHORE et 4 sauvegardes config V3, intro → Entrance, gameplay/2 caisses/portes/6 dialogues/7 pickups, EXIT propre, LOAD V11 slot04 5604 B exact, Malwrath attaquant puis tué, drop natif Sm Medkit tile285 ramassé (inventaire 4→5), deuxième EXIT, deux `RESIDENTRESET empty=1` (+18008 B), deux `HEADROOM_OK` (margin8 27892/27080), `shapeData=mediaTexels=0` et dernier ALIVE 115631ms sans panics/WDT. **4 `BOUNDARY-INLINE` diagnostics connus**, aucune preuve de drop visible avant pickup et **pas de nouvelle écriture SAVE V11**. L'utilisateur a autorisé la fusion et la poursuite de l'audit SDL. Note : l'ancien paragraphe pré-test F31, s'il est retrouvé dans l'historique, est remplacé par ce PASS.

## Thèmes MENU_MAIN — CLASSIC, INFERNO, PHOSPHORE : PASS visuel et CI (14 novembre 2026)

[PR #336](https://github.com/Kharn27/DoomRPG-RE/pull/336), [milestone](MILESTONE_PR336_NATIVE_MENU_THEMES_VISUAL_PASS.md). Après ajustements successifs sur classic CYD, l'utilisateur autorise la fusion des trois palettes RGB565. CLASSIC `0xff34 / 0xf5aa / 0xd225` ; INFERNO `0xfe78 / 0xe30c / 0xc002` (pied rouge historique) ; PHOSPHORE `0xc7b8 / 0x87e0 / 0x2638` (milieu électrique historique). LOADING six rangées harmonisé CLASSIC/PHOSPHORE, INFERNO inchangé ; `uiInk` reflète la tonalité haute. Tests glyphes 5/7/9 rangées, RGB565 et contours inchangés. Dernier code `71f3c2fddf5a06b47482b5241a297c51681a45d2`, CI [run 43596365897](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43596365897) **SUCCESS 163/163**. Retour **visuel uniquement** : aucun nouveau Serial/heap/flash mesuré dans #336. Départ sur `17e46f3f2f8bdfe40207c37560d8ba7ff73ac135` ; main avant fusion `e1fd6faabd715ce1b64eea54ecfdf99d64724a8c` (SDL-F28).

## SDL-F30 — fermeture réelle des includes SDL.h : PASS matériel CYD (14 novembre 2026)

[PR #339](https://github.com/Kharn27/DoomRPG-RE/pull/339), [milestone](MILESTONE_PR339_SDL_F30_COMPILER_CLOSURE_CYD_PASS.md), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat testé `50f5356d2991ec703dd48d3381ffc3f28c8feb82`, base main `e74e53d1d7db0da5f09af1b72c085d7d4f0a7bf6`. Audit compiler `.d` de **171 TUs native ESP32/src × 3 profils = 513**, **zéro SDL.h / SDL_Video.h** direct/transitif ; fuite trouvée `engine_stubs.c -> Z_Zip.h -> SDL.h`, garde host/geometry uniquement, aucun corps C modifié, blob pré-F30 restitué exactement. CI finale [43598246206](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43598246206) **SUCCESS**, normal RAM statique 80736 B, flash 860177 B (+4 B F29).

**PASS Serial** `platformio-device-monitor-261114-193843.log` : 1998 lignes, 240652 B, SHA256 `bc6205a052dbd306f03009e81ad9cf2c62cea3e523385fc683eaa7ace8076dab`. 1 POWERON_RESET, PSRAM 0, SD/PAK 241, HELP/BACK, START intro et 34116 B libérés, Entrance CRC `623f34e4` arena 14095 B, jeu complet portes/dialogues/ramassages/combats/2 chaînes MONSTER3GOAL, deux EXIT `RESIDENTRESET empty=1` (18008 B) et `SYSEXIT MENU-READY`, LOAD V11 slot04 5604 B restauré, config THEME V3 sauvegardée, deux `HEADROOM_OK` marge8 28092/27280, largest8 jeu 61428, `shapeData=mediaTexels=NULL`, `ALIVE` jusqu'à 220854 ms sans panic/WDT. Aucun nouveau SAVE V11 effectué. 8 `BOUNDARY-INLINE` connus, sans erreur. **Sur demande, continuer sur la même branche PR #339, ne pas merger**. Depuis création de F30, main a avancé via PR #336 thèmes (`40a36643efec2a49f733377f02dc033c189ebba6`), hors candidat testé.

## SDL-F29 — 7 modules menu / 11 includes SDL.h : PASS CYD (14 novembre 2026)

[PR #338](https://github.com/Kharn27/DoomRPG-RE/pull/338), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone](MILESTONE_PR338_SDL_F29_NATIVE_MAIN_MENU_CYD_PASS.md). Base réelle `main=e1fd6faabd715ce1b64eea54ecfdf99d64724a8c`, candidat testé `a8422cf18fe09d8842ba01117aacf113365bb118` (`esp32-cyd` normal). Sept C natifs de menu, **11 imports SDL.h gardés** host/geometry-only ; corps C bit-à-bit inchangés. Test F29 restaure les 7 blobs originaux sur 11 sites, ABI C11 native/desktop/geometry, compiledb trois profils et ELF zéro fonction SDL liée ; les oracles historiques F17/F19/Root-J ont été réajustés en Python uniquement. CI avant test [push #43594578281](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43594578281) + [PR #43594582041](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43594582041) **SUCCESS 164/164 chacune**. RAM statique 80736B, flash 860173B, identiques F28.

**PASS Serial réel** `platformio-device-monitor-261114-133512.log` : **1840 lignes, 210034B, SHA256 `dee9cfdf2aa9e085b71e36b45e841e6c2ca1ad8ad549e03cd540edd278c82393`**. Un POWERON_RESET, 0 PSRAM, SD/PAK241, FB160×120, HELP/BACK, START intro/disposal 34116B, Entrance arena14095B CRC623f34e4, fresh + LOAD V11 slot04 5604B, **6 dialogues OPEN/CLOSE** dont standalone, **4 portes animées**, **14 pickups mini complets**, **3 MONSTERCOMBAT COMMIT** Malwrath HP11→7→3→0 et **3 ripostes** avec projectiles, **17 tours ordonnés**, drop def99 committé mais `RENDER-CULL player-tile`. Deux retours HUB/EXIT avec **2× RESIDENTRESET released18008 empty=1**, **2× SYSEXIT frame=4c01eb2b** ; OPTIONS→VIDEO→LUMINOSITÉ puis THEME **1→0** persisté SD, BACK et menu FNV `27aec59e` normal après choix. **2× HEADROOM_OK margin8 28092/27280B**, largest8 jeu 61428B ; shapeData/mediaTexels NULL ; **23 ALIVE** jusqu'à 121878ms. Aucun WDT/panic. **8× BOUNDARY-INLINE** connu, aucun MONSTER3GOAL/MONSTERMOVE COMMIT observé ; SAVE neuf, audio physique et visibilité du drop non couverts. **Après test : docs-only** ; CI finale puis merge. **Reste** audit global des headers SDL transitifs, conditional guards et sources effectivement compilées ; ne pas revendiquer SDL-free général avant cet audit.

---

## SDL-F28 — six imports SDL.h rendu / intro isolés : PASS sur vrai CYD (14 novembre 2026)

[PR #337](https://github.com/Kharn27/DoomRPG-RE/pull/337), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone](MILESTONE_PR337_SDL_F28_NATIVE_RENDER_INTRO_CYD_PASS.md). Base `2c6a96964b70ec3bc3c1a15e2b21941eb91babb4`, candidate F28 testée `300e286a0a8d2cb3c283e6fc2a390e8e2b26886e`, environnements `esp32-cyd` normal + bringup/trace CI. Six C : `esp_native_dynamic_line_render.c, esp_native_intro_state.c, esp_native_plane_renderer.c, esp_native_sprite_renderer.c, esp_render_geometry_primitives.c, native_first_frame_color_probe_wrappers.c` (fichiers sous `ESP32/src/`). **Aucun corps C modifié** : `SDL.h` réservé host/geometry, aucune mutation du rendu, intro, framebuffer, caches, sessions, RNG, gameplay ou UI. Script F28 reconstitue les six Git blobs pré-F28, ABI C11 native/desktop/geometry; l'oracle SDL-F18 préserve sa vérification historique. CI avant test [push #43519205006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519205006) et [PR #43519213997](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43519213997) **SUCCESS 163/163 chacune** ; trois ELF zéro fonctions SDL liées, tailles `esp32-cyd` 80736B RAM statique / 860173B flash.

**PASS physique** `platformio-device-monitor-261114-130441.log` : **1916 lignes, 235856B, SHA256 `0baec4673fc62e37551bdd041e8c77e14e938d94008678898edceee9aeae7e6f`**. Boot POWERON_RESET, PSRAM=0, SD/PAK241, FB160×120→320×240, HELP/BACK et OPTIONS/VIDEO/THEME **1→0 enregistré SD**, donc retour menu nouveau FNV **`27aec59e`** (différent du FNV boot `4c01eb2b`, attendu). Intro complète/disposal **34080B** récupérés, Entrance CRC623f34e4 arena14095B. Deux sessions (fresh et LOAD V11 slot04 5604B), 5 dialogues OPEN/CLOSE, 7 DOORANIM COMPLETE, 17 PICKUPMINI START/END, 6 MONSTERCOMBAT COMMIT dont 3 morts (Malwrath 11→7→3→0), 4 MONSTERRETAL COMMIT dont trois salves projectile Malwrath, 6 MONSTER3GOAL COMMIT véritables, 37 MONSTERACTIVESEQ COMPLETE, gib FX. 2× HEADROOM_OK margin8 **27892/27080B** largest8=61428B ; 2× RESIDENTRESET released18008 empty=1, 2× SYSEXIT MENU-READY frame=27aec59e, shapeData/mediaTexels NULL ; 26× ALIVE jusqu'à 137355ms. Pas de panic/WDT. `MONSTERDROP COMMIT def92 visible=1` enregistré, **rendu visuel non prouvé**. `NATIVEFRAME BOUNDARY-INLINE` 12× témoin connu ; SAVE neuf/audio/rare drop et mouvements génériques non testés. **Seuls 3 Markdown post-PASS** : attendre CI finale et merge autorisé. Ensuite derniers sept imports menu + audit headers, pas de SDL-free global revendiqué.

---

## SDL-F27 — dix unités C gameplay sans SDL.h natif : PASS matériel classic CYD (13 novembre 2026)

[PR #335](https://github.com/Kharn27/DoomRPG-RE/pull/335), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone](MILESTONE_PR335_SDL_F27_NATIVE_GAMEPLAY_CYD_PASS.md). Base initiale vérifiée `0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca`, candidat logiciel **testé par l'utilisateur** `5644d7b06623bdb4a4b7fe53d4fd5e9a9ffcc857` profil normal `esp32-cyd`. Après le test, `main` a avancé par la PR HELP [#332](https://github.com/Kharn27/DoomRPG-RE/pull/332) à `17e46f3f2f8bdfe40207c37560d8ba7ff73ac135`. F27 a été rejouée **bit-à-bit sur les mêmes 10 blobs C guardés** depuis ce main (commit de replay `671853fc0b5ddc24e3c2734c964229e13eda83c7`) ; les ajouts de test CI sont portés sans effacer ceux de #332, puis **uniquement trois Markdown** documentent le PASS. Firmware testé inchangé dans ses dix sources F27 ; l'intégration avec le HELP plus récent relève de la nouvelle CI PR, ne pas l'appeler hardware re-testé.

**PASS Serial** `platformio-device-monitor-261113-230223.log` : 283290 octets / 2290 lignes, SHA256 `ce8e93a702b9721a7d9fec3df3df42ddb9b05ba06e26d7c00cfbdbf8b75636d8`. Un `POWERON_RESET` (ESP32-D0WD-V3, 4Mo flash, 0 PSRAM, PAK 241 entrées), HELP pagination/BACK, START + intro entière, 2 sessions Entrance dont LOAD V11 slot04 (5604B), 6 dialogues event + 1 standalone ouverts/fermés, 8× DOORANIM COMPLETE, 22× PICKUPMINI START/END, transformations de caisses, HUB/EXIT 2 fois, fingerprint stable `4c01eb2b`. **45× MONSTERACTIVESEQ COMPLETE**, **6× MONSTERRETAL COMMIT**, **6× MONSTERCOMBAT COMMIT dont 3 morts** (Malwrath sprite322 HP11→8→4→0, sprites279 et272), **5× MONSTER3GOAL COMMIT** du subtype4 réellement publiés (mais **aucun** `MONSTERMOVE COMMIT` générique). **2× HEADROOM_OK** margin8 28092/27280 B, largest8 gameplay 61428 B, **2× RESIDENTRESET released=18008 empty=1** ; 32× ALIVE jusqu'à 167978ms, dernier heap8=130560B / largest8=86004B ; shapeData/mediaTexels toujours `0x0`. Aucune panne, watchdog, panique ni reboot parasite.

Contexte : F27 ne modifie **aucun corps C**, seulement des guards autour des includes `SDL.h` (10 TUs), avec restauration Git blob originale exacte et vérification ABI C11 native/desktop/geometry. CI candidat avant rebase [push #43335084464](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335084464) et [PR #43335093544](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43335093544) : **SUCCESS 162/162 chacune** ; ELF 3 profils zéro fonction SDL liée. La CI post-rebase+documentation doit aussi réussir avant merge. Drop monstre `def=99` créé, mais rendu `player-tile` cullé : visibilité du drop non prouvée. `NATIVEFRAME BOUNDARY-INLINE` reste un diagnostic connu ; SAVE neuf, OPTIONS/audio matériel et loot rare non couverts. Les fichiers #332 HELP et les headers legacy restent leur propre frontière : pas de revendication SDL-free globale.

---

## HELP CYD — PR #332 : MAIN GAMEPLAY, BOTTOM HUD BAR, WEAPON SELECT — PASS visuel (13 novembre 2026)

[PR #332](https://github.com/Kharn27/DoomRPG-RE/pull/332), [milestone complet](MILESTONE_PR332_HELP_VISUAL_CYD_PASS.md). Firmware **normal `esp32-cyd`** testé par l'utilisateur sur la branche `agent/esp32-help-gameplay-turn-weapon-align`, commit validé `e376d109ebfd1a1f5c488633d8a4b360abf1f995`; retour final **« ok tu peux fusionner ;) »** après plusieurs réglages réels sur son classic CYD = **PASS visuel**, **pas de nouveau log Serial** pour cette PR. Trois pages HELP : (1) MAIN GAMEPLAY : TURN pointes déplacées séparément de leurs boucles de 3px vers les bords, WPN PREV/NEXT centrés y78..92 ; (2) BOTTOM HUD BAR : suppression des coins orange **uniquement dans HELP**, bouton munitions 48×16 gris d'origine→bleu sur toute la surface, texte relevé et « RIGHT: DIRECTION / AMMO » puis « Touch for weapon menu » ; (3) WEAPON SELECT : **12 sprites PAK de démo éclaircis** sur cache existant 144×60 RGB565 = 17280B, bouton supérieur 46×15 à breath complet gris→bleu. Aucun déverrouillage en jeu, nouvelle allocation, buffer ou lecture SD par repaint ; gameplay/HUD réel préservé. CI candidat [push #43333644487](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43333644487) et [PR #43333652444](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43333652444) **SUCCESS**, trois builds CYD. `main` avancé par SDL-F25/F26 : intégré depuis `0bd4d69e43f23e5d1279f9bba3a555fb6b05dfca` via merge `51b3fca33b47165ad8ed0876196489ebb56de5ef`, **4 blobs de production identiques au candidat testé**. Aucun chiffre RAM, stabilité longue durée ou nouvel événement gameplay n'est inféré de cet accord visuel.

## SDL-F26 — 5 sources déplacement/état des monstres et header RNG sans import SDL.h natif : PASS CYD (13 novembre 2026)

[PR #334](https://github.com/Kharn27/DoomRPG-RE/pull/334), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone](MILESTONE_PR334_SDL_F26_MONSTER_MOVEMENT_RNG_CYD_PASS.md). **Base vérifiée `main=3a97726d5ebe57309b84f3c56c0c0ccf6a130f44`**, firmware **effectivement flashé `f4561781dd7f58fd97a802a6a480b4554bdcf2cc`**, profil normal `esp32-cyd`. 5 TUs C de mouvement/état des monstres (movement, movement_publish, three_goal_turn, turn, state) et `ESP32/include/esp_native_rng_replay_guard.h` n'importent directement SDL.h que pour desktop/host/geometry-oracle ; **corps des 5 sources et déclarations du header inchangés**, 6 Git blobs historiques reconstruits bit-à-bit. Oracle C11 compile les vraies ABI RNG/Render en mode natif sans SDL, et host/geometry avec SDL. CI candidate [push #43331590701](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43331590701) + [PR #43331648772](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43331648772) **SUCCESS 161/161 étapes chacune** : trois builds PlatformIO, compiledb, 0 fonction SDL liée dans les trois ELF. Pas de changement intentionnel des allocations ni de gain heap8 revendiqué.

**PASS Serial** `platformio-device-monitor-261113-005232.log` : **1799 lignes, 215667 octets, SHA256 `f941ebe69151bcc7f9c30d480872aec58254cd85fb6a308930aabff24aaf355c`** ; un `POWERON_RESET`, puce ESP32-D0WD-V3 240 MHz, flash 4 Mo, 0 PSRAM, SD/PAK 241 entrées, framebuffer logique 160×120 RGB565. HELP scroll/BACK, new START→intro complète→Entrance, dialogues 5 OPEN/5 CLOSE (dont standalone + opcode26), note native, 6× DOORANIM COMPLETE, 16× PICKUPMINI START/END, caisses, HUB→EXIT→MENU_MAIN **2 fois**. LOAD **V11 slot04 5604 B** avec restauration script, ressources, lines, automap, monster state/topology/positions/activation/drops. Malwrath sprite322 **HP11→7→3→0**, **3× MONSTERRETAL COMMIT** (animation projectile, rollback RNG exact), **33× MONSTERACTIVESEQ COMPLETE** ; **aucun MONSTERMOVE COMMIT réel observé** (le parcours ne valide donc pas exhaustivement la translation d'un monstre). **2× HEADROOM_OK** marge heap8 **28092/27280 B**, largest8 en jeu **61428 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=4c01eb2b**, **2× ENGINESESSION READY shapeData=mediaTexels=0x0**, 25× ALIVE dernier uptime **128697ms** (heap8 **130560B** largest8 **86004B**). Pas de panic/WDT/reboot inattendu. Drop `def=92` committé mais `RENDER-CULL reason=player-tile` : visibilité non prouvée. Position projectile Malwrath à bit haut / `NATIVEFRAME BOUNDARY-INLINE` persistent, déjà observés F25, hors de ce jalon. OPTIONS/audio, test nouveau SAVE, mouvement monstre live et rare drop `defTile=100` non couverts.

**Après PASS : modifications exclusivement Markdown** (`PORTING_STATUS.md`, `DOCUMENTATION.md`, milestone F26) ; conserver le firmware testé immuable, CI finale avant fusion expressément autorisée par l'utilisateur. Des inclusions SDL historiques et natives subsistent ; ne pas déclarer SDL-free global.

---

## SDL-F25 — combat monstre natif sans inclusion SDL.h directe : PASS matériel classic CYD (13 novembre 2026)

[PR #333](https://github.com/Kharn27/DoomRPG-RE/pull/333), suivi [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone détaillé](MILESTONE_PR333_SDL_F25_MONSTER_COMBAT_CYD_PASS.md). **Vrai main de départ `1e352fb3510e1d637a67d693000b7954fb3e21e0`**, **firmware testée `cfb8ca39b8e46221572f4e762725e4fe443ced4a`**, env normal `esp32-cyd`. Quatre TUs C natives du parcours monstre (`esp_native_gameplay_monster_active_sequence.c`, `esp_native_gameplay_monster_attack_visual.c`, `esp_native_gameplay_monster_combat.c`, `esp_native_gameplay_monster_retaliation.c`) n'importent directement `SDL.h` que pour desktop/host/geometry-oracle, pas pour le firmware ESP32. Les quatre corps C sont rigoureusement inchangés (Git blobs historiques exacts reconstruits) ; test C11 des vraies ABI native/desktop/geometry, compiledb et ELF des trois profils. CI firmware testé [push #43328655140](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43328655140) et [PR #43328730991](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43328730991) : **SUCCESS 160/160 étapes chacune**, zéro fonction SDL liée dans les trois ELF. Flash / RAM statique **inchangés F24** : normal **859693/80736 B**, bringup **882477/80880 B**, trace **877845/80776 B** ; aucun gain heap8 imputé à F25.

**PASS matériel** `platformio-device-monitor-261113-003300.log` : **1926 lignes / 238904 octets, SHA256 `d9f90bedf23ccac981753a84a123476e77cb4af74a5ac9a90bad18709951fdee`**. Un seul `POWERON_RESET`, ESP32-D0WD-V3 240 MHz, flash 4 Mo, PSRAM 0, SD/PAK 241 entrées, framebuffer 160×120 RGB565. HELP scroll/BACK, START→intro complète→Entrance ; dialogues **6 OPEN / 6 CLOSE** (incluant opcode 8/26 et standalone), **7× DOORANIM COMPLETE**, **12× PICKUPMINI START/END**, HUB→EXIT→MENU_MAIN **deux fois**, LOAD V11 slot04 **5604 B** restore exact des ressources/scripts/lines/automap/monstres/topology/positions/activation/drops. Malwrath sprite322 **HP 11→8→5→0**, trois ripostes sprite322 ; deux autres monstres sprite279 et 272 également combattus (5 `MONSTERRETAL COMMIT` dans le log). **2× HEADROOM_OK** marges heap8 **28092 / 27280 B**, largest8 jeu **61428 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY** ; **2× ENGINESESSION READY** avec `shapeData=0x0 mediaTexels=0x0`, 26× `ALIVE`, fin uptime **136714 ms** (`heap8=130560 largest8=86004`). Aucune panique, watchdog ou reboot parasite. **Drop def92 committé mais cullé sur player-tile**, visibilité non démontrée ; rare `defTile=100` absent. `NATIVEFRAME BOUNDARY-INLINE` et coordonnées projectile Malwrath à bit haut observés, diagnostics déjà présents avant F25 ; ne pas attribuer à ce jalon. **OPTIONS, NOTE, SAVE neuf et audio matériel non couverts**. Après PASS : **documentation Markdown seulement**, firmware flashé inchangé, CI post-doc puis merge autorisé par l'utilisateur.

**Ne PAS proclamer le projet SDL-free** : `ESP32/include/esp_native_rng_replay_guard.h` importe toujours `SDL.h` directement (transitif) ; d'autres sources C natives gardent des includes directs, tandis que `esp32_sdl.cpp` et `esp32_bmp.cpp` sont exclus du build et servent aux oracles historiques. Le travail suivant doit inventorier les dépendances réellement compilées, une frontière bornée à la fois.

---

## SDL-F24 — trois sources C natives sans SDL.h direct : PASS matériel classic CYD (13 novembre 2026)

[PR #331](https://github.com/Kharn27/DoomRPG-RE/pull/331), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone détaillé](MILESTONE_PR331_SDL_F24_GEOMETRY_EVENT_CYD_PASS.md). **Base réelle `main=3637922e7ca83147642d2db7c1a0c375b88515ac`**, **firmware flashé `bbe64b159b384722a503ac447dfc525391288130`** sur `esp32-cyd`. Trois **unités réellement compilées** `ESP32/src/esp_native_bsp_visibility.c`, `esp_native_first_frame.c`, `esp_native_gameplay_event_chain.c` n'importent `SDL.h` directement que pour host/desktop ou `DOOMRPG_ESP32_GEOMETRY_ORACLE` ; les corps C sont bit-à-bit **inchangés** (3 blobs Git source reconstruits exactement : `1ad4039d8bdf39afec5e9d502a4228a69201cafb`, `2cf08c3317336b95c947a71bb9823ba179b96f0e`, `3052b6bb4a1134252e4f75fe70e5902b1ca1276f`). Oracle F24 compile/exécute `DoomRPG.h`/`Render.h` natifs en C11 sans SDL.h ; l'oracle F18 historique reconstitue le pré-F24, **correction Python seulement**. CI firmware testé **[push #43298475911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298475911) et [PR #43298489473](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43298489473) : SUCCESS 159/159 chacune**. Trois builds + compiledb confirment les trois TUs C compilées, vieux shim/BMP exclus, **zéro fonction SDL liée dans les trois ELF**. Flash/RAM statique **inchangés depuis F23** : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776 ; aucun gain dynamique attribué à F24.

**PASS matériel normal** : `platformio-device-monitor-261113-000408.log`, **1690 lignes / 195989 octets**, SHA256 `470b73fc89c38f34f8c3bfeaeda1e93f46923a933c040e107da723dfbc9488a7`. Un seul `POWERON_RESET` ; ESP32-D0WD-V3 rev3 240 MHz, 4 Mo flash, **0 PSRAM**, SD+PAK 241 entrées, framebuffer 160×120 RGB565 38400 B ; HELP scroll/BACK, START→intro complète→Entrance (`/intro.bsp`, CRC `623f34e4`), caisse transformée en armor shard, portes/dialogues/ramassages, premier **HUB EXIT confirmé et retour MENU_MAIN**, LOAD V11 slot04 **5604 B** avec restauration exacte map/player/scripts/lines/automap/topology/monster-state/positions/activation/drops, deuxième session, Malwrath sprite322 **hp 11→7→3→0** avec 2 ripostes et mort affichée, deuxième **HUB EXIT confirmé et MENU_MAIN**. **2× `HEADROOM_OK`** marges heap8 **28092/27280 B**, largest8 jeu **61428 B** ; **2× `RESIDENTRESET released=18008 empty=1`** et **2× `SYSEXIT MENU-READY`** ; **2× `ENGINESESSION READY`** avec `shapeData=0x0 mediaTexels=0x0`. **5 dialogues OPEN (dont un standalone) / 5 CLOSE**, **5× DOORANIM COMPLETE**, **16× PICKUPMINI START/END**, **3× MONSTERCOMBAT COMMIT**, **2× MONSTERRETAL COMMIT**, **1× MONSTERDROP COMMIT def92** ; la matérialisation graphique de ce drop est **cullée par la case joueur** (2× RENDER-CULL) : apparition à l'écran non prouvée. **17× ALIVE**, dernier gameplay uptime **89718 ms** (`heap8=84584 largest8=61428`). Aucune panique/WDT/reset secondaire/`fail=SPRITES`/`SETTLE-FAILED`/`DEATH-REDRAW-FAILED`. `NATIVEFRAME BOUNDARY-INLINE` 4× et coordonnées anormalement grandes du projectile Malwrath sont des diagnostics connus antérieurs et **ne sont pas corrigés par F24**. **OPTIONS, NOTE, SAVE neuf, drop rare defTile=100 et audio matériel non couverts**. Après hardware PASS, uniquement trois fichiers Markdown de documentation, aucun changement au firmware flashé ; revalider CI post-doc avant merge, puis repartir du SHA exact de `main` post-fusion pour auditer le SDL restant.

---

## SDL-F23 — Sound.h natif libéré de SDL.h transitif, PASS matériel classic CYD (12 novembre 2026)

[PR #330](https://github.com/Kharn27/DoomRPG-RE/pull/330), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), [milestone complet](MILESTONE_PR330_SDL_F23_OPAQUE_MIXER_CYD_PASS.md). Base exacte `main=b0690500662e3ec05e65eb16617efb374029a818`, **firmware testé `86f2f22ecf5ebe3f01cc054682b5a530951d5558`**. Le header **ESP32** `include/SDL_mixer.h` n'importe désormais `SDL.h` que pour les builds host/geometry-oracle, et non pour `DOOMRPG_ESP32` firmware normal/bringup/trace : il ne fournit que `typedef struct Mix_Chunk Mix_Chunk;`. `Sound.h`, `Sound_t`, `engine_stubs.c`, audio natif silencieux, RNG, V11, allocations, BSP, PAK, framebuffer et gameplay sont **inchangés** ; aucun impact sur l'ABI desktop. Test hôte F23 reconstruit le blob Git original du mixer `0f41248cbbb6ecd27e7de86305bb51b479fcc76a` et compile/exécute les **vrais** `Sound.h`/`DoomRPG.h` avant/après en C11 pour native, host, geometry : `SoundChannel_t=24B/align8`, `Sound_t=304B`, offset volume 280, autres offsets identiques. **CI firmware testé** [push #43293111129](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293111129) et [PR #43293193308](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43293193308) **SUCCESS 158/158 chacun**, trois firmwares, compiledb, oracles historiques et ELF avec zéro fonction SDL liée. Flash / RAM statique **inchangés** vs F22 : normal 859693/80736 B, bringup 882477/80880, trace 877845/80776, pas de gain heap8 imputable.

**PASS matériel normal** `platformio-device-monitor-261112-210204.log`, 1674 lignes / 189168 octets, SHA256 `e619fa7e12ca0acef4a8e2a597bac07906b91c75618d81139400c9e3f06abe3f`. ROM `POWERON_RESET` unique, ESP32-D0WD-V3 240 MHz / 4 Mo flash / 0 PSRAM, SD/PAK 241, framebuffer 160×120 RGB565 38400 B ; HELP scrolle jusqu'au bas puis BACK ; intro complète puis Entrance ; caisse transformée en armor shard, portes, dialogues opcode 8/26 + dialogue autonome, pickups et mini-animations ; premier HUB→EXIT→MENU_MAIN ; LOAD V11 slot04 5604 octets restores map/world/monster/topology/drops ; combat Malwrath sprite322 `hp=11->0`, mort visuelle et XP ; second HUB ouvert, EXIT **armé sans confirmation finale dans la capture**. **2× `HEADROOM_OK`** marges heap8 28092 / 27280 B et largest8 61428 B ; **1× `RESIDENTRESET released=18008 empty=1`**, **1× `SYSEXIT MENU-READY`**, 2× `ENGINESESSION READY` avec `shapeData=0x0 mediaTexels=0x0` ; **3× DIALOG OPEN/CLOSE**, **6× DOORANIM COMPLETE**, **11× PICKUPMINI START/END**, **1× MONSTERCOMBAT COMMIT**. `ALIVE` stable jusqu'à uptime **154572 ms** (`heap8=84624 largest8=61428`) en session LOAD. Aucune exception, reset secondaire, watchdog, erreur d'allocation, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED`. `NATIVEFRAME BOUNDARY-INLINE` 10× déjà connu hors F23. Pas de visite OPTIONS, pas de NOTE, rare drop `defTile=100`, aucun drop matérialisé dans cette capture (roll Malwrath sans drop), pas de SAVE neuf, ni audio matériel validé. **Ne pas affirmer deuxième EXIT complet**. Après ce PASS, code testé figé et **modification docs-only** ; CI post-doc puis fusion autorisée explicitement. Pour la suite, auditer les véritables includes SDL compilés à partir du SHA main post-merge plutôt que présumer SDL-free.

---

## SDL-F22 — ancien TU BMP SDL_RWops exclu des builds, PASS matériel classic CYD (12 novembre 2026)

[PR #329](https://github.com/Kharn27/DoomRPG-RE/pull/329), suivi [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base réelle de `main=c848bfcfe6d75c20342450f8103984d50933eb62`. **Firmware candidat testé sur le CYD normal `esp32-cyd` : `5f238ae15b43278e9b215e3347fd5e1192b3f0af`** (modification initiale `e64ac6159d5c5cdde53e96cf42b7f3c8172d9433`, puis correction de l'oracle Python F3 seulement). SDL-F22 exclut le TU `ESP32/src/esp32_bmp.cpp` du `build_src_filter` partagé entre normal/bringup/trace ; ce décodeur `SDL_RWops/SDL_Surface` était **compilé** dans les trois builds mais sa fonction `Esp32Bmp_LoadRW` était déjà absente des trois ELFs. L'implémentation historique et `esp32_bmp.h` sont **conservés inchangés** pour les oracles SDL-B7/C1/D1 (SHA blob Git vérifiés). Le chemin actif `EspNativeIndexedBmp_open` + `EspAssetPack_readRange` et l'adoption `EspNativeImage_loadPack` restent natifs PAK ; **aucun C/C++ gameplay/rendu/mémoire ni source d'assets modifié**. `sdl_f22_bmp_tu_retirement_host.py` verrouille deux blobs anciens, l'absence d'appels actifs, la présence du parseur natif, et compiledb + vrais symboles ELF pour les trois profils ; `sdl_f3_uncompiled_shim_host.py` attend maintenant exactement les deux exclusions. **CI candidat :** [push #43268208153](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43268208153) et [PR #43268222532](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43268222532) **SUCCESS, 157/157 étapes chacun**, builds/compiledb/ELF des trois environnements. Flash CI **−64 B** par profil contre F21, RAM statique identique (normal 859693/80736 B, bringup 882477/80880, trace 877845/80776) ; aucun gain de heap dynamique imputé à F22.

**PASS matériel normal :** `platformio-device-monitor-261112-202701.log`, **1628 lignes / 191655 octets, SHA256 `835bfb8292bf9231335b904e9f912fa3e2fbd979287311451186108ce9daa31e`**. Un seul `rst:0x1 POWERON_RESET`, ESP32-D0WD-V3 240 MHz / flash 4 Mo / PSRAM=0, SD/PAK 241 entrées, framebuffer 160×120×2 RGB565 38400 B. HELP scroll/BACK, sélecteur LOAD page 2/BACK, START→intro complète→`/intro.bsp` Entrance (CRC 623f34e4), mouvements, portes, caisse/loot, dialogues 8 et 26, arme Fire Ext, HUB→EXIT, LOAD V11 slot04 **5604 octets** avec restore map/player/world/monsters/topology, combats Malwrath sprite322 avec projectile puis mort `hp=3->0`, HUB→EXIT et menu stable jusqu'à **uptime 329580 ms**. Observé : **4 ouvertures/4 fermetures de dialogues** (dont une standalone), **4 DOORANIM COMPLETE**, **12 PICKUPMINI START/12 END**, **3 MONSTERCOMBAT COMMIT**, **2 MONSTERRETAL COMMIT**, **1 MONSTERDROP COMMIT def=92** (`visible=1` logique, mais `RENDER-CULL reason=player-tile` ; la visibilité graphique hors case joueur n'est donc pas prouvée). Aucun écran OPTIONS visité dans ce log.

**RAM/session :** **2× `HEADROOM_OK`**, marges heap8 **28092/27280 B** et bloc largest8 **61428 B** en jeu ; **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=4c01eb2b`**, **2× `ENGINESESSION READY`**, toujours `shapeData=0x0 mediaTexels=0x0` aux neuf frontières inspectées. Menu final `heap8=130560 largest8=86004` stable sur les `ALIVE` jusqu'à 329580 ms. Aucun panic/Guru/watchdog, reset secondaire, OOM, `fail=SPRITES`, `SETTLE-FAILED` ni `DEATH-REDRAW-FAILED`. Déjà présents hors F22 : **6× `NATIVEFRAME BOUNDARY-INLINE`** et **18 frames `MALWRATHPROJECTILE`** avec coordonnée x à bit haut `1073743xxx`, sans échec du parcours. Non testés : **OPTIONS**, NOTE, drop rare `defTile=100`/`CATALOG-PRIME`, SAVE neuf, audio. **Code firmware figé après PASS ; documentation Markdown uniquement**, attendre CI post-doc puis merge explicitement demandé par l'utilisateur ; la fin du shim lié ne veut pas dire plus de typedefs SDL dans les headers.

[Milestone détaillé](MILESTONE_PR329_SDL_F22_BMP_TU_CYD_PASS.md).

---

## SDL-F21 — frontière Zone C native, PASS matériel classic CYD (12 novembre 2026)

[PR #328](https://github.com/Kharn27/DoomRPG-RE/pull/328) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base exacte vérifiée `main=fcc79365fa278af013183031396181a46eede940`. **Firmware normal `esp32-cyd` validé sur le CYD : `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee`**, même C/H firmware que le commit initial `abac0c91f1ae43295e69b8ec81bc9ebe7c4da8fe` (correction intermédiaire uniquement oracle hôte F19). Dans `engine_stubs.c`, l'include direct `SDL.h` ne s'applique plus à `DOOMRPG_ESP32` hors oracle geometry ; quatre signatures `Z_Malloc/Z_Calloc/Z_Realloc/Z_Free` passent par `DOOMRPG_ZONE_CALL`, vide en natif et historiquement `SDLCALL` ailleurs via `src/Z_Zone.h`. Les **corps C libc, allocations, durée de vie, ordre de destruction, RNG, V11, framebuffer et PAK restent inchangés**. Les oracles F12/F16/F19 remontent exactement aux anciennes sources ; nouveau test F21 compare deux **blobs Git exacts** (`engine_stubs.c=b4c23e282db3a16f8afad3cb4c1170524cba2199`, `Z_Zone.h=4a78d541f8da06f226090c89b8f5e00516e15828`, CRLF) et exécute les vrais wrappers C natif et desktop. **CI firmware testé :** [push #43251295021](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251295021) et [PR #43251308717](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43251308717), **SUCCESS 156/156 chacun** ; builds normal, bringup, trace, compiledb, ELF. Tailles identiques à F20 : normal flash 859757 B / RAM statique 80736 B, bringup 882541 / 80880, trace 877909 / 80776, **sans inférence sur la RAM dynamique**.

**PASS matériel réel** : `platformio-device-monitor-261112-180431.log` (**1940 lignes, 240652 octets, SHA256 `d9cbac1253a64f6e37f04f06020fe9dc53ec0855cc17db35d25879adf8e221a5`**). Capture ROM unique `POWERON_RESET`, ESP32-D0WD-V3 240 MHz, flash 4194304 B, PSRAM 0, SD et PAK 241 entrées, framebuffer logique RGB565 160×120 38400 B. HELP (scroll+BACK), OPTIONS→BACK, START→intro complète→`/intro.bsp` Entrance, mouvements/rotations et caisses/loot, dialogues EV_DIALOG 8 et EV_DIALOGNOBACK 26 avec reprise NEXTSTATE 19, portes animées, HUB→EXIT, puis LOAD V11 slot04 **5604 B** depuis MENU_MAIN→RESUME et second HUB→EXIT. Comptages : **6 DIALOG OPEN et 6 CLOSE**, **7 DOORANIM COMPLETE**, **16 PICKUPMINI START et 16 END**, **7 MONSTERCOMBAT COMMIT**, **5 MONSTERRETAL COMMIT** (dont Malwrath sprite322 et autres monstres). Deux drops dynamiques **def=92**, dont un `RENDER-CULL reason=player-tile`; aucun `CATALOG-PRIME`/defTile=100 rencontré.

**RAM et frontières de vie** : **2× `HEADROOM_OK`**, marges heap8 **28092/27280 B**, plus grand bloc heap8 **61428 B** en jeu ; **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=4c01eb2b`**, **2× `ENGINESESSION READY`** avec `shapeData=0x0 mediaTexels=0x0`, ainsi que toutes les transitions observées. Aucun panic, Guru, watchdog, OOM, `fail=SPRITES`, `SETTLE-FAILED` ni `DEATH-REDRAW-FAILED`. Diagnostics déjà connus, hors F21 : **9× `NATIVEFRAME BOUNDARY-INLINE`** et grandes coordonnées de projectiles `MALWRATHPROJECTILE` (bit haut), sans panne du parcours. Ce log ne valide pas NOTE, le rare drop defTile=100, la production d'une nouvelle sauvegarde ni l'audio (backend différé). Ne pas annoncer SDL-free : des ABI de transition subsistent et seront inventoriées sur le vrai main après fusion.

**Gel de validation :** C/H firmware identique au commit soumis au test `c39dd5fc9ec338deb16c945f8e5f0ab6cc9c8eee` ; **seuls fichiers Markdown autorisés après le PASS matériel**, puis CI finale et fusion demandée explicitement par l'utilisateur. [Milestone détaillé](MILESTONE_PR328_SDL_F21_ZONE_CALL_CYD_PASS.md).

---

## SDL-F20 — 8 includes SDL.h réservés aux oracles hôte : PASS matériel classic CYD (12 novembre 2026)

[PR #327](https://github.com/Kharn27/DoomRPG-RE/pull/327), suivi [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base vérifiée : `main=fad993ad983c3b9cb337624021ae2a09ceade7d2` (SDL-F19 fusionné). **Firmware effectivement soumis au test : `1a7fd9d56b3bc045490088ec8df4ec7285c9f97e`**, branche `agent/esp32-sdl-f20-native-leaf-header-decoupling`. Huit fichiers C (`esp_doomrpg_process_rng.c`, `esp_native_gameplay_combat_math.c`, `esp_native_gameplay_player_state.c`, `esp_native_rng_replay_guard.c`, `esp_native_gameplay_monster_movement_probe.c`, `native_wall_lru_cache.c`, `native_sprite_lru_cache.c`, `esp_legacy_prerender_startup.c`) conservent désormais leur `#include <SDL.h>` **uniquement sous `#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)`**, pour les compilations historiques hôte/desktop/oracle ; l'include est absent des trois profils firmware ESP32. Aucune autre ligne des huit corps C, ABI, allocation, taille de propriétaire, rythme ou comportement n'a changé. Le test `sdl_f20_native_leaf_header_host.py` reconstruit exactement les 8 anciens blobs Git ; l'oracle historique `root_j3_prerender_owner_host.py` normalise seulement le nouveau préfixe avant comparaison. **[CI #43228759664](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43228759664) SUCCESS**, tests hôte et 3 environnements PlatformIO avec contrôles ELF et ressources.

**PASS matériel normal `esp32-cyd`**, log `platformio-device-monitor-261112-155525.log` (**2164 lignes ; SHA256 `1926fc6920234ea6b03a054dd65880a076692a84ef958c7de073caedac5a9d66`**). Capture ROM `POWERON_RESET`, ESP32-D0WD-V3 dual core / 4 Mo flash / PSRAM=0, PAK 241 entrées. HELP avec défilement puis BACK, OPTIONS→VIDEO et luminosité 100→75→25→100 persistée SD puis BACK, START→intro complète→`/intro.bsp` Entrance, mouvements+rotations fluides, portes animées, caisse transformée et ramassages d'armure/medkit/munitions/extincteur, dialogues EV_DIALOG 8 et EV_DIALOGNOBACK 26 avec reprise `EV_NEXTSTATE 19`, HUB puis EXIT. Deux chargements du checkpoint V11 **slot04 5604 B**, l'un depuis le menu principal et l'autre depuis HUB en session (nettoyage du résident avant la reconstruction). Malwrath sprite322 exécuté/abattu deux fois, dont une mort `hp=3->0` avec `[MONSTERDROP] COMMIT ... def=91 tile=284 visible=1`; ce drop `def=91` est **cullé au rendu car situé sur la case joueur** (`RENDER-CULL reason=player-tile`), donc **ne valide pas** l'apparition graphique d'un drop hors case joueur. Projectiles Malwrath et ripostes sans défaillance de rendu observée.

**RAM et nettoyage prouvés par Serial :** `[RAMBUDGET] ... HEADROOM_OK` **3 fois**, marges heap8 `27892/27080/27080 B`, `largest8=61428 B` en jeu ; `[RESIDENTRESET] released=18008 empty=1` **3 fois** (2 EXIT et 1 LOAD depuis HUB), `[SYSEXIT] MENU-READY frame=4c01eb2b` **2 fois**, no SAVE write ; `[ENGINESESSION] READY` **3 fois** avec `shapeData=0x0 mediaTexels=0x0`, idem aux transitions. Un seul `POWERON_RESET`, aucun panic, watchdog, OOM, `fail=SPRITES`, `SETTLE-FAILED` ou `DEATH-REDRAW-FAILED` dans cette capture. Les diagnostics `NATIVEFRAME BOUNDARY-INLINE` et coordonnées projectile `1073743xxx` sont antérieurs à F20 ; ce milestone ne les modifie pas. Le log ne teste **ni EV_NOTE exécuté, ni drop rare `defTile=100` (pas de `CATALOG-PRIME`), ni SAVE neuf, ni l'audio**. Ne pas déduire de gain RAM ou de résolution du bug rare de ce retrait d'include ; seuls équivalence et non-régression des parcours testés sont établies.

**Politique de clôture :** code firmware testé gelé au commit cité ; après PASS, **documentation seulement** avant fusion. Poursuivre SDL-F21 exclusivement depuis le vrai SHA du `main` *post-fusion* et recenser d'abord les derniers consommateurs de l'ABI SDL dans les propriétaires natifs. Il faut préserver les oracles desktop et les invariants mémoire.

---

## SDL-F19 — propriétaires de rectangles natifs + NOTE autonome : PASS matériel classic CYD (12 novembre 2026)

[PR #326](https://github.com/Kharn27/DoomRPG-RE/pull/326) / [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Base vérifiée **`main=6da2f1932f482284cd38f9a7c4d0744ffca5328b`**, firmware validé sur CYD `08bd4280b797b1fb9681bd46b7bb8a5c31a390ff`. Dans quatre propriétaires C (`engine_stubs.c`, `native_main_menu_actions.c`, `native_main_menu_options_action.c`, `native_main_menu_touch_layout.c`), **8 mentions locales `SDL_Rect` → `EspNativeRect`**, type C strictement identique déjà défini par `typedef EspNativeRect SDL_Rect`, aucune mutation de layout ni d'ABI. `esp_native_gameplay_note_prefix.c` perd son `#include <SDL.h>` direct inutile (libc explicite). Les autres TUs gardent le shim SDL pour les types transitifs des headers legacy, sans suppression risquée. Oracles historiques F12–F18 recalés **uniquement en normalisant les noms de types pour reconstituer les anciens blobs et empreintes FNV**, test F19 dédié `sdl_f19_native_rect_types_host.py` vérifiant cinq blobs Git et parité C11 size/align/offset/pointeurs. **CI #43224974050 SUCCESS, 154 étapes / 3 profils PlatformIO** ; commits de réparation CI après premier jalon source : tests seulement, aucun changement supplémentaire au firmware C.

**PASS matériel environnement normal `esp32-cyd` :** `platformio-device-monitor-261112-141920.log` (1711 lignes), boot `POWERON_RESET`, ESP32-D0WD-V3 / 4 MB flash / PSRAM=0, PAK 241 entrées ; HELP (scroll et retour), OPTIONS (aller/retour), START→INTRO complète→/intro.bsp Entrance, dialogue EV_DIALOG 8 et EV_DIALOGNOBACK 26, script reprise NEXTSTATE 19, caisse+armure et autres pickups, porte animée et secret, nouvel extincteur (dialogue d'aide), HUB→EXIT puis LOAD V11 slot04 (5604 B), combats Malwrath sprite322 + autres monstres et retours gameplay/HUB→EXIT. **Deux `[RAMBUDGET] ... advisory=HEADROOM_OK`**, marges `heap8=28092/27280 B` ; `largest8=61428 B` en jeu ; **deux `[RESIDENTRESET] released=18008 empty=1`** et **deux `[SYSEXIT] MENU-READY frame=4c01eb2b`**. `[ENGINESESSION] READY` deux fois avec `shapeData=0x0 mediaTexels=0x0`, également NULL sur transitions menus ; aucun `fail=SPRITES`, `SETTLE-FAILED`, panic, watchdog, reset secondaire ni OOM dans le log. Source/structure/render gameplay propriétaires inchangés par F19, aucune baisse de RAM attribuée au renommage.

**Limites strictes :** le chemin `MONSTERDROP CATALOG-PRIME` introduit en SDL-F18 n'est toujours pas déclenché matériellement : zéro drop dynamique dans ce log, donc bug rare `defTile=100` **non prouvé résolu**. Aucune commande NOTE n'a été rencontrée (`[NOTE]` absent), le retrait d'include NOTE est couvert par CI/host et par régression des modules chargés, pas par une exécution NOTE réelle. Aucun test prétendu sur toutes cartes, audio, ni nouveau SAVE. Après ce log le code firmware est **gelé** ; ajout documentaire seulement avant fusion.

---

## SDL-F18 — alias SDL d'allocation et catalogue drop visible : PASS parcours matériel (12 novembre 2026)

[PR #325](https://github.com/Kharn27/DoomRPG-RE/pull/325), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base `main=a806b1b8fd25a9ece520c7949f031fd52b896256`, **SHA du firmware testé `10c511afe378dba4e7491b5494bf066e2a4340f0`**. Dans six propriétaires natifs, **22 substitutions exactes** `SDL_malloc/calloc/realloc/free/strlen/memcpy` vers les fonctions libc identiques, sans modifier leurs paramètres ou les états possédés ; `SDL.h` retiré seulement de la source PAK autonome (les autres le gardent pour des types ABI). Oracle hôte `sdl_f18_native_alloc_libc_host.py` sur six blobs pré-F18 exacts, équivalence C11 chaînes intro et lecteur PAK, et CI trois firmwares **[SUCCESS #43215171928](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43215171928)**.

**Correction ciblée déclenchée par le log précédent** `platformio-device-monitor-261112-125434.log` : la mort du Malwrath créait un drop dynamique `defTile=100`, suivi de `[TURNFRAME] DIAG fail=SPRITES` et de redraws refusés, sans panic/reboot. Le renderer natif précharge maintenant dans le **catalogue compact** (depuis PAK, avant son ouverture par le rendu) la ressource d'un drop visible absente de l'inventaire BSP initial. Aucun `shapeData`, `mediaTexels`, ZIP runtime, atlas global, ou mutation RNG. Un test hôte indépendant `native_monster_drop_catalog_host.py` contrôle cache absent/existant, variante CROSS, échec/retry et absence de mutation propriétaire. **L'origine catalogue reste une hypothèse diagnostique non prouvée par ce premier log.**

**Test réel normal `esp32-cyd` :** `platformio-device-monitor-261112-134932.log` (2022 lignes), démarrage ROM `POWERON_RESET`, 4 Mo flash / PSRAM=0 / PAK=241 ; HELP→BACK, OPTIONS/VIDEO→BACK, START/intro complète/Entrance, plusieurs dialogues, portes, caisse et pickups puis HUB→EXIT, LOAD V11 slot04 (5604 B), Malwrath sprite322 11→7→3→0 et un autre monstre sprite279 abattu ; **deux drops dynamiques `defTile=92`** (slots 2 et 3), premier **ramassé** au tile285 avec `Got Armor Shard`, deuxième non ramassé avant EXIT. Mort du Malwrath : `[MONSTERCOMBAT] FRAME ... settle-idle ... presented=1`, `DEATH-FRAME presented=1`, expiration HITFX `presented=1`. **Aucun `fail=SPRITES`, `SETTLE-FAILED`, WDT, panic ni reboot en cours de session**. **2× `[RAMBUDGET] ... HEADROOM_OK`**, marges heap8 de **28092/27280 B** ; `largest8=61428` dans le jeu ; **2× `[RESIDENTRESET] released=18008 empty=1`**, **2× `[SYSEXIT] MENU-READY frame=4c01eb2b`** ; invariants `shapeData=0x0 mediaTexels=0x0` aux frontières observées.

**Limite critique :** le nouveau préchargement `CATALOG-PRIME` pour un sprite dynamique absent, notamment `defTile=100`, **n'a pas été exercé matériellement dans ce second log** : les deux drops 92 utilisaient une ressource déjà cataloguée. PASS de non-régression F18 sur le parcours joué et du traitement de drops 92 ; **pas de PASS du bug rare def100 ni d'assurance sur tous les niveaux**. Conserver une vérification ultérieure lors de l'apparition naturelle du cas, sans forcer les tirages RNG. Après ce log, le code firmware est gelé ; cette entrée est docs-only.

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

## PR #314 — Root-J6 : teardown fatal avec identité processus contrôlée, PASS matériel (11 novembre 2026)

[PR #314](https://github.com/Kharn27/DoomRPG-RE/pull/314), [audit Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat flashé attribué à **`0d14cb81d502d7d659e31cc1a0327169716ab3e3`** sur `main=d819cf41884a8635253c24aa817ae2cf53b5854b` (firmware SHA **non imprimé** dans Serial). `DoomRPG_FreeAppData(doomrpg)` refuse désormais `doomrpg==NULL` ou `doomrpg!=doomRpg` et relaie ce même pointeur à la libération native du Canvas plutôt que relire le global. Ordre fatal **Menu→Render→Canvas**, nettoyage des owners et identité 1 B préservés. Un seul fichier de production modifié : `ESP32/src/engine_stubs.c`, deux remplacements bornés ; pas de nouvelle allocation, de modification world, gameplay, SD/PAK, framebuffer, SDL ou audio. Harnais `root_j6_fatal_teardown_owner_host.py` : restitution stricte du blob Git précédent **`cb5105f498161d2ce4f4679f4edb84435e7cb68a`**, extraction/compilation C réel `cc -Werror`, **4096 cas** avec roots correct/étranger/nul/non initialisé, présence/absence des trois owners, ordre exact et pas de double-free. Gardes Root-I/J5 et build adaptés pour imposer la nouvelle identité. CI candidat [PR #43071720850](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071720850) et [push #43071710278](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43071710278) **SUCCESS** (tests host, 3 PlatformIO, ELF).

**PASS matériel ciblé** `device-monitor-261111-190156.log` (**1666 lignes / 194236 octets**, une ligne ALIVE pré-reset, un POWERON_RESET) : ESP32-D0WD-V3 240MHz 4MB, PSRAM=0, SD 240MiB / PAK 241, CORE `Render=108 Game=0 Canvas=36`, LAYOUT / PRERENDER / RENDERSTART (FB 160×120 38400 B) / CONFIGMAP (mappings.bin 8392 B / payload 8376 B) / MENU prêts ; HELP 0→35/BACK, OPTIONS/VIDEO/LUMINOSITÉ 75→100 persistée/BACK, intro 50ms et `INTRODISP READY` +34080B, Entrance, gameplay/dialogues/portes/pickups, HUB→EXIT→LOAD **V11 slot04 5604 B**→gameplay avec 4 ripostes Malwrath→EXIT, puis HELP/BACK. **3 DIALOG OPEN/CLOSE** (dont 1 standalone), **4 DOORANIM COMPLETE**, **11 PICKUPMINI START/END**, **4 MONSTERRETAL COMMIT / 4 MALWRATHPROJECTILE CLEAR**. **2× HEADROOM_OK**, heap8 margins **28268/27456 B**, DMA margins **69228/68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, **13× shapeData=mediaTexels=NULL**, 0 Guru/panic/WDT/abort, **5 BOUNDARY-INLINE** connus non fatals. Le parcours fatal/OOM n'a **pas été déclenché sur la carte** ; le contrat fatal proprement dit est couvert par le test C hôte, pas ce log.

**Concurrence SDL-F11** [#313](https://github.com/Kharn27/DoomRPG-RE/pull/313) : le vrai `main` est désormais `077e1890e1b567ce8abd7ebbe48e3ca517fae1a2`. Root-J6 réintégré au commit **`9ec7a5470216fc198d09ef87d78b60536f8136e3`** avec **cinq blobs code/tests J6 byte-identiques** au candidat hardware et workflow combinant gardes SDL-F11 + Root-J6. **Pas de PASS physique combiné J6+F11 revendiqué** : CI du SHA documentaire final obligatoire. Après le PASS J6, documentation uniquement. [Milestone détaillé](MILESTONE_PR314_ROOT_J6_FATAL_TEARDOWN_OWNER_CYD_PASS.md).

---

## PR #313 — SDL-F11 : menu et mappings.bin sans alias mémoire SDL, PASS CYD (11 novembre 2026)

[PR #313](https://github.com/Kharn27/DoomRPG-RE/pull/313), [audit SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat code flashé **`2ee383d106e28f454934457a275d82e598d3d404`**, basé sur `main=64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5` après SDL-F10 ; le Serial ne contient pas de SHA binaire. **Menu storage** : 1 `SDL_calloc`, 1 `SDL_memset`, 1 `SDL_free` → libc ; **mappings startup** : 4 `SDL_malloc` / 4 `SDL_free` → libc, imports SDL retirés ; fonctions, tailles, ordre des quatre allocations, PAK `mappings.bin`, scratch framebuffer, guards/rollback et root token Root-J4 inchangés. F11 restitue entièrement les deux sources initiales aux FNV `6c8e1881`/`4c38ad34`, préserve parseur FNV `4ab5b50f` et Root-J4 strict Git parity 4096 essais. CI candidate [push #43069096976](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069096976) et [PR #43069193193](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43069193193) **SUCCESS**, normal **859313B flash / 80736B RAM statique**, bringup/trace OK (identique F10).

**PASS physique** `device-monitor-261111-184458.log` (**1586 lignes / 181207 octets**, 1 ALIVE ancien avant unique POWERON_RESET) : ESP32-D0WD-V3 PSRAM 0, SD 240MiB / PAK 241, `MENUSTORAGE INIT 496B`, `STARTUP READY`, `RENDERSTART READY` FB 38400B, `CONFIGMAP READY` mappings.bin 8392B / payload **8376B**, 592/1300 offsets et 152/252 IDs. Options→luminosité **100→75** persistée, HELP jusqu'à 105→BACK, intro→`INTRODISP READY` +34080B→Entrance/gameplay, **5 dialogues OPEN/CLOSE** (un standalone), **4 portes COMPLETE**, **16 miniatures START / 15 END** (dernière encore active lors du HUB→EXIT, teardown sans incident), riposte **1 Malwrath COMMIT et projectile CLEAR**, HUB→EXIT→LOAD **V11 slot04 5604B**→gameplay→EXIT. **2× HEADROOM_OK** marges heap8 **28268/27456B** et DMA **69228/68416B**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY 1945fafa**, **13× shapeData=mediaTexels=NULL**, zéro ERROR/Guru/WDT/abort ; huit `BOUNDARY-INLINE` diagnostics non fatals. **Gel code flashé ; post-test docs-only.** [Milestone détaillé](MILESTONE_PR313_SDL_F11_NATIVE_LIBC_OWNERS_CYD_PASS.md).

**Concurrence Root-J5 #312** : vrai `main=d819cf41884a8635253c24aa817ae2cf53b5854b`, F11 réintégré au commit `1ececac966314c8185ac66b17faf76847bb2f373`, sources C et oracles F11 octet-identiques, Root-J4 test combiné aux modifications de Root-J5 et workflow inclusif. CI combinée requise, **le log ne prouve pas le firmware conjoint Root-J5+F11 physiquement**. Suite : lire vrai main et auditer les derniers TU SDL encore actifs, aborder par petits owners testables, sans changement de gameplay ni retour ZIP runtime.

---

## PR #312 — Root-J5 : layout à token processus explicite, PASS CYD (11 novembre 2026)

[PR #312](https://github.com/Kharn27/DoomRPG-RE/pull/312), [audit root #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat **`792c56f0d376010423aab1e3767efa7778926cc9`** basé sur `main=d41194ff2f3768d06269971dc5debeab512fd98f`, testé physiquement selon le flash utilisateur (SHA firmware non imprimé). `DoomRPG_startEngineLayout(root, report)` reçoit désormais un `DoomRPG_t*` explicite, refuse `root == NULL` puis transmet ce même token à `EspNativeEngineLayout_startupCanvas(canvas, root)`. Disparition des deux lectures de `doomRpg` dans LAYOUT, sans supprimer l'identité processus de 1 octet requise par les autres propriétaires, ni modifier allocations, assets, framebuffer, ordre de boot ou politique fail-closed. Garde C compilé : **4096 cycles/deux roots**, préconditions et idempotence ; restitution Git octet exacte des trois fichiers de production. CI initiale sur candidat [#43066936982](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43066936982) **SUCCESS**, normal **859321 B flash / 80736 B RAM statique** (vs Root-J4 −156/−32 B, non assimilable à un gain heap runtime).

**PASS CYD** log `device-monitor-261111-183021.log` (**1659 lignes / 192706 octets**) : un POWERON_RESET, ESP32-D0WD-V3 0 PSRAM, SD 240 MiB / PAK 241, CORE `Render=108 Game=0 Canvas=36`, LAYOUT READY (160×120, viewport 160×80), PRERENDER, RENDERSTART, CONFIGMAP, MENU ; OPTIONS→VIDEO/LUMINOSITE 100→25→100 persistée, HELP défilé puis BACK, START→intro→`INTRODISP READY` (+34080 B)→Entrance→gameplay, dialogues, portes, loot, HUB→EXIT→LOAD V11 slot04 5604 B→gameplay/Malwrath→EXIT. **5 dialogues OPEN/CLOSE**, **4 DOORANIM COMPLETE**, **13 PICKUPMINI START/END**, **3 ripostes Malwrath COMMIT et 3 projectile CLEAR**. **2× HEADROOM_OK** marges heap8 **28268 / 27456 B**, DMA **69228 / 68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **13 confirmations `shapeData=mediaTexels=0x0`**, aucun Guru/Panic/WDT/abort. **8 `NATIVEFRAME BOUNDARY-INLINE` connus non fatals** ; `fail-closed` est descriptif des chemins différés. Ce test ne prouve ni OOM ni identité binaire du flash, ni un test hardware conjoint de SDL-F10.

Pendant le test, SDL-F10 [#311](https://github.com/Kharn27/DoomRPG-RE/pull/311) a avancé `main` à **`64fa2c935c75052ce76fb9f4e0f9bd5fe380a3e5`**. Root-J5 est réintégré au commit **`03c348af903d0f26c750eb632b67813cbf1276b6`** sur ce vrai main, avec les **neuf blobs code/tests J5 identiques** au candidat flashé et le workflow combinant Root-J5 + SDL-F10. Cette intégration est **une preuve de conservation des fichiers J5, pas un second PASS matériel combiné** ; exiger CI finale du HEAD documentaire. Après test, modifications Root-J5 limitées à la documentation. [Milestone détaillé](MILESTONE_PR312_ROOT_J5_LAYOUT_EXPLICIT_OWNER_CYD_PASS.md).

---

## PR #311 — SDL-F10 : trois imports SDL supprimés des unités natives, PASS CYD (11 novembre 2026)

[PR #311](https://github.com/Kharn27/DoomRPG-RE/pull/311), [SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat physiquement flashé **`6289dc9b7862f475ed635009820026a661f8bfc1`** depuis `main=1bae29431a1b88afbb21ef4d961e852fc9199dbb` après SDL-F9 ; le SHA du firmware **n'apparaît pas sur Serial**. Uniquement trois `#include <SDL.h>` supprimés de `esp_doomrpg_image_resources.c`, `esp_native_startup.c`, `native_first_frame_render_wrappers.c` : aucun changement de comportement/alloc/pixel/PAK. Test F10 de restitution complète source FNV **2ec88848/f7991d5e/303ff885**. Harnais image C1 corrigé pour compiler avec le vrai define natif ESP32 ; protection desktop/oracle F5/F6 maintenue. CI sur candidat [push #43063752695](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063752695) et [PR #43063761798](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43063761798) **SUCCESS**, normal **859313 B flash / 80736 B RAM statique** (inchangés F9) ; bringup et trace OK.

**PASS matériel** `device-monitor-261111-181543.log` (**1770 lignes / 206899 octets**, deux ALIVE pré-reset), 1 POWERON_RESET ESP32-D0WD-V3 sans PSRAM, SD 240MiB, PAK 241, `RENDERSTART READY`, Options→Video→Theme 0→2 sauvegardé, HELP scroll jusqu'à 35→BACK, introduction 50ms puis `INTRODISP READY` +34080B, Entrance / gameplay. **5 dialogues OPEN/CLOSE** (dont 1 standalone), **5 DOORANIM COMPLETE**, **17 PICKUPMINI START/END**, **1 Malwrath riposte COMMIT et projectile CLEAR**, HUB→EXIT→LOAD **V11 slot04 5604B**→EXIT. **2× HEADROOM_OK** marges heap8 **28268/27456 B**, DMA **69228/68416 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **13× shapeData/mediaTexels=NULL**, zéro panic/Guru/WDT/abort ; 12 BOUNDARY-INLINE connus non fatals. Aucun FAIL opérationnel : mentions `fail-closed` documentent chemins deferred. **Gel code testé, post-test docs-only.** [Milestone détaillé](MILESTONE_PR311_SDL_F10_HEADER_ONLY_CYD_PASS.md).

**Concurrent Root-J4** #310 fusionné : vrai `main=d41194ff2f3768d06269971dc5debeab512fd98f`; F10 réintégré dessus via code commit `6678913b735f85db614cc9b1338dacfb770f34d2` en conservant les 7 fichiers de code/tests byte-identiques et en fusionnant le workflow Root-J4+F10. **Ce log ne démontre pas l'intégration conjointe physiquement** ; CI combinée indispensable. Suite SDL : audit des derniers imports actifs du vrai main en famille bornée, pas d'ABI globale.

---

## PR #310 — Root-J4 : mappings natifs sans singleton processus, PASS CYD (11 novembre 2026)

[PR #310](https://github.com/Kharn27/DoomRPG-RE/pull/310), [audit #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). Candidat CYD `3b7f209a341d5d70a145e617d78a561cd0377ade` sur `main=ed45aae1c0617af7b81cc2cb31da820edb2334cb` après Root-J3, SHA firmware absent du Serial. `EspLegacyConfigMappingsStartup_start(root,renderStartupReady)` reçoit le token processus explicite depuis `main.cpp`, retire `extern doomRpg` du TU mappings et conserve **intacts** `EspLegacyMappings_load`, le lecteur PAK, framebuffer scratch, 4 allocations persistantes, gardes fail-closed et cache single-attempt. Garde C réel 4096 cycles / deux roots + refus, strict parity des blobs Git production et tests J2/J3 ; ancien test mappings 4096 cycles corrigé pour nouvelle ABI, FNV du parseur conservé. CI [PR #43058391427](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058391427) / [push #43058381041](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058381041) **SUCCESS** (3 profils + audits ELF). Normal 859477 B flash / 80768 B RAM statique, inchangé.

**PASS matériel** `device-monitor-261111-175021.log` **1626 lignes / 188731 octets** : ESP32-D0WD-V3, PSRAM=0, SD 240MiB, PAK 241, `PRERENDER READY`, `RENDERSTART READY`, `CONFIGMAP READY` `mappings.bin=8392B`, 592 texel offsets, 1300 bit-shape offsets, 152 textures, 252 sprites, payload=8376 B heap8 126060B, MENU / HELP / OPTIONS / VIDEO / BACK, intro→Entrance et gameplay, dialogues, 4 portes animées, pickups, HUB→EXIT→LOAD V11 slot04 5604B→gameplay/Malwrath→EXIT. **2× HEADROOM_OK** heap8 margin=28436/27624 B DMA=69396/68584 B, **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa** (theme 0), **13 frontières shapeData=mediaTexels=NULL**, 0 panic/WDT/abort. Six diagnostics BOUNDARY-INLINE non fatals. **Gel du candidat code après ce PASS : docs-only.** [Milestone détaillé](MILESTONE_PR310_ROOT_J4_MAPPINGS_EXPLICIT_OWNER_CYD_PASS.md).

---

## PR #309 — SDL-F9 : Render startup sans SDLVideo ni alias SDL, PASS matériel CYD (11 novembre 2026)

[PR #309](https://github.com/Kharn27/DoomRPG-RE/pull/309), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Code candidat **`761b52aa24483bdc137d3cf0ca34f80bb782ecdd`**, réintégré sur **`main=ed45aae1c0617af7b81cc2cb31da820edb2334cb`** après Root-J3 #307 ; le firmware ne diffuse pas son SHA, attribution au candidat flashé selon l'utilisateur. `render_startup_bridge.c` sans `SDL.h`/`SDL_Video.h` ni `sdlVideo.rendererW/H`, utilise la configuration native 160×120 et `malloc/free` au lieu des alias SDL identiques ; garde framebuffer partagé, taille 38400 B, pitch 320, 3280 palettes et refus fail-closed. Test source inverse FNV exact `bd5d5bed` et anciens oracles préservés. CI combinée [push #43058624052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058624052) / [PR #43058636937](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43058636937) **SUCCESS**, trois firmwares/host/ELF. Normal **859313 B flash / 80736 B RAM statique** (−168/−32 vs F8), **pas** de gain runtime revendiqué.

**PASS matériel ciblé** `device-monitor-261111-174631.log` (**1684 lignes / 189980 B**), POWERON_RESET, ESP32-D0WD-V3 sans PSRAM, SD 240MiB / PAK 241, `PRERENDER READY`, `RENDERSTART READY`, menu OPTIONS/VIDEO/THEME/BRIGHTNESS/BACK, intro 50ms et `INTRODISP READY` (+34080 B), Entrance, gameplay et LOAD V11 slot04 **5604 B**. **6 dialogues OPEN/CLOSE**, **4 portes COMPLETE**, **11 miniatures START / 10 END observés** (dernière suivie du teardown), **2 ripostes Malwrath complètes avec 2 projectile CLEAR**. HUB→EXIT→LOAD→EXIT puis HELP/BACK ; **2× HEADROOM_OK** marges heap8 **28268/27456 B** (DMA **69228/68416 B**), **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa**, 13 invariants `shapeData=mediaTexels=NULL`, aucun panic/Guru/WDT/abort, **8 BOUNDARY-INLINE connus non fatals**. **Gel du code testé, commits post-test docs-only**. [Rapport détaillé](MILESTONE_PR309_SDL_F9_RENDER_STARTUP_CYD_PASS.md). Suite : audit des dernières dépendances SDL encore compilées sur le vrai main après fusion, par frontière native bornée.

---

## PR #307 — Root-J3 : PRERENDER sans lecture du processus global, PASS CYD (11 novembre 2026)

[PR #307](https://github.com/Kharn27/DoomRPG-RE/pull/307), [audit #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). **Candidat sur CYD** `72f3e6024c5b9730078f182bdf2ea04374e7bb64` basé sur `main=b78be2101afe04fe9dbb72eae5ad220cc590b525` après SDL-F7 #306 ; SHA firmware non imprimé dans le Serial. Le boot transmet `doomRpg` explicitement à `EspLegacyPrerenderStartup_start(root,layoutReady)` ; `esp_legacy_prerender_startup.c` ne lit plus `extern doomRpg` et relaie le token vers `EspNativeMenuStorage_startup` ; mêmes préconditions fail-closed et une seule tentative. Aucun malloc ou propriétaire world/Render/Canvas changé. Test code C de production **4096 cycles/2 roots** avec parité stricte des 3 blobs source ; garde Root-J2 composée en réversant d'abord la ligne Root-J3 du même fichier main.cpp. **CI combinée** [PR #43053365993](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053365993) / [push #43053356031](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053356031) **SUCCESS** pour 3 profils, garde SDL-F7, audits ELF. Normal : **859477 B flash / 80768 B RAM statique**.

**PASS matériel** `device-monitor-261111-170847.log` (**1623 lignes / 187469 B**), POWERON_RESET, ESP32-D0WD-V3 sans PSRAM, SD=240MiB/PAK=241, `PRERENDER READY` assets `j.bmp/p.bmp` (4156B), `RENDERSTART READY` FB partagé 38400B, OPTIONS/HELP/BACK et THEME **1→2 persisté** (d'où MENU_MAIN FNV `3721ecf7`), START→intro→Entrance natif, dialogues, portes, pickup et 2 ripostes Malwrath complètes, HUB→EXIT→LOAD V11 slot04 5604B→EXIT. **2× HEADROOM_OK** marges heap8 **28236/27424 B**, DMA **69196/68384 B** ; **2× RESIDENTRESET 18008B empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**, **17 frontières `shapeData=mediaTexels=NULL`**, aucun panic/Guru/WDT/abort ; 5 BOUNDARY-INLINE connus non fatals. **PASS ciblé, code et tests gelés : docs-only**. [Rapport détaillé](MILESTONE_PR307_ROOT_J3_PRERENDER_EXPLICIT_OWNER_CYD_PASS.md). Suite : audit restant hors SDL sur vrai main après fusion, conserver processus identité 1B si nécessaire.

---

## PR #308 — SDL-F8 : cycle d'introduction natif sans alias SDL, PASS matériel (11 novembre 2026)

[PR #308](https://github.com/Kharn27/DoomRPG-RE/pull/308), [issue SDL #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), base main `b78be2101afe04fe9dbb72eae5ad220cc590b525`, code testé déclaré `877fc1204cb8e1aff8db87856267ddd7c19221f1` (SHA firmware **non imprimé** par Serial). Les quatre TU d'introduction natifs `native_intro_clock.c`, `native_intro_input.c`, `native_intro_first_frame.c`, `native_intro_dispose.c` n'importent plus `<SDL.h>` ; `SDL_strcmp/memset/strlen/free` remplacés par leurs alias libc strictement équivalents, includes superflus retirés. Test hôte SDL-F8 : quatre FNV avant/après normalisation inverse inchangés, aliases contrôlés ; CI push [#43053643876](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053643876) et PR [#43053711564](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43053711564) **SUCCESS**, 3 profils + ELF. Normal **859481 B flash / 80768 B RAM statique**, aucune revendication de gain runtime. Aucun changement framebuffer, PAK, intro clock 50ms ou gameplay.

**PASS matériel ciblé** `device-monitor-261111-170410.log` (**1920 lignes**, POWERON_RESET, classic CYD sans PSRAM, SD/PAK 241) : OPTIONS→VIDEO/BACK, HELP scroll 0→21/BACK, START→introduction texte/pagination/hand et `INTRODISP READY` avec 34116 B récupérés→Entrance ; 6 dialogues OPEN/CLOSE, 5 portes COMPLETE, 14 miniatures START/END, 3 ripostes Malwrath avec 3 drains projectiles, HUB→EXIT→LOAD V11 slot04 5604B→EXIT. **2× HEADROOM_OK** (marges heap8 **28436/27624 B**), **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, **13× shapeData/mediaTexels=0x0**, **zéro panic/Guru/WDT/abort**, 11 `NATIVEFRAME BOUNDARY-INLINE` antérieurs non fatals. Les tests matériels ne prouvent pas le comportement des cas OOM, tous les BMP ni une équivalence benchmark ; le firmware n'imprime pas son SHA. **Après validation code gelé, commits post-test docs-only.** Suite : auditer séparément les derniers includes SDL des adaptateurs image, stubs et bootstrap, sans migration ABI massive.

---

## PR #305 — Root-J2 : démarrage Render sans lecture du singleton global, PASS CYD (11 novembre 2026)

[PR #305](https://github.com/Kharn27/DoomRPG-RE/pull/305), [Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302). **Candidat testé** `98ec2079254b9918c904767cff5b5772766ec23d` sur `main=ae6b78e5fc3773da0ae269f69a90e75a6baed0e2` (Root-J1 fusionnée). `render_startup_bridge.c` ne lit plus `extern doomRpg`, reçoit le root explicite depuis `main.cpp`, conserve preRenderReady/Render/Canvas/PAK/framebuffer/palettes fail-closed. **Singleton 1 B conservé**, pas d'allocation ajoutée. [CI #43046914423](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046914423) + [push #43046765948](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43046765948) **SUCCESS**, 4096 cycles C réel/2 roots, 3 builds, ELF ; normal **859481 flash / 80768 RAM statique** (inchangé).

**PASS matériel** `device-monitor-261111-163023.log` (**1502 lignes / 174952 octets**) : un boot POWERON_RESET, SD=240 MiB/PAK=241, `RENDERSTART READY` palette 3280, FB 38400B partagé, Canvas=36 Render=108 Game=0 Total=641. OPTIONS→VIDEO/BACK, HELP 0→28/BACK, START→intro/Entrance, dialogues, portes, ramassages, 3 ripostes Malwrath. HUB→EXIT→LOAD V11 slot04 5604 B→EXIT ; **2× HEADROOM_OK** marges heap8 **28436/27624 B**, DMA **69396/68584 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, 13 invariants `shapeData=mediaTexels=NULL`, aucun panic/Guru/WDT/abort ; 1 `BOUNDARY-INLINE` connu non fatal. 9 `PICKUPMINI START` / 8 `END` visibles (dernier suivi de teardown); pas de code post-test, **docs-only**. SHA firmware non imprimé. [Rapport détaillé](MILESTONE_PR305_ROOT_J2_RENDER_STARTUP_TOKEN_CYD_PASS.md). Suite : audit indépendant des dernières dépendances DoomDesktop hors SDL et vérification du vrai main.

---

## PR #304 — SDL-F6 : clavier/RWops desktop-only dans DoomRPG.h, PASS matériel (11 novembre 2026)

[PR #304](https://github.com/Kharn27/DoomRPG-RE/pull/304), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat code `4df00a407967d57b816e8249c22544f9e1b1dfba` sur base exacte `main=5d92d2236ef00a6175a8bbdc40c986e16f87ceea` (SDL-F5 fusionnée). Prototypes legacy `DoomRPG_getEventKey` et `DoomRPG_setBind` avec `Uint8*` et famille `File_read*/File_write*` avec `SDL_RWops*` masqués sur ESP32 normal/bringup/trace ; desktop et géométrie-oracle conservent signatures exactes. `DoomRPG_setDefaultBinds` conservé ; `esp_doomrpg_process_clock.c` n'inclut plus `SDL.h`. Le lecteur `esp_doomrpg_image_resources.c` reste blob-identique au précédent `main`, après échec puis correction d'un test hôte comparant exactement le corps historique du lecteur. Nouveau test hôte C 3 profils ; CI finale [push #43044492017](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044492017) et [PR #43044479877](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43044479877) **SUCCESS** (oracles, compilations normal/bringup/trace, audit ELF/compiledb). Aucun gain mémoire ou flash runtime attribué.

**PASS matériel ciblé** log normal `device-monitor-261111-162601.log` (1603 lignes / 186272 octets ; SHA firmware absent du Serial) : vrai POWERON_RESET ESP32-D0WD-V3 sans PSRAM, PAK 241, `Render=108 Game=0 Canvas=36 Total=641`, OPTIONS/VIDEO→BACK, HELP 0→28/112→BACK, START/intro/Entrance, **9 NATIVEIMAGE DECODE/ADOPT**, **5 DIALOG OPEN/CLOSE**, **13 PICKUPMINI START/END**, **4 DOORANIM COMPLETE**, **2 MONSTERRETAL COMMIT et 2 MALWRATHPROJECTILE CLEAR**, HUB→EXIT→LOAD V11 slot04 5604 B→EXIT, **2× HEADROOM_OK** marges heap8 **28436/27624 B**, DMA **69396/68584 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY e687f0c7**, invariants `shapeData=mediaTexels=0x0` 13×, aucun panic/Guru/WDT/abort. Sept diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus non fatals. Pas de comparaison A/B ni test matériel d'erreur fatale/OOM ; **post-test code SDL-F6 gelé, docs-only**. Le `main` a ensuite avancé via Root-J1 #303 ; réintégration requiert CI combinée, sans nouveau PASS matériel inventé.

---

## PR #303 — Root-J1 : MENU_MAIN touch sans global doomRpg, PASS matériel (11 novembre 2026)

[PR #303](https://github.com/Kharn27/DoomRPG-RE/pull/303), [issue Root-J #302](https://github.com/Kharn27/DoomRPG-RE/issues/302), candidat intégré `a4533256539da936b9a6f7800553137ab09a15d6` sur `main=5d92d2236ef00a6175a8bbdc40c986e16f87ceea` (SDL-F5 #300 fusionnée). Dans `native_main_menu_touch.c`, le callback utilise le **token `touchDoomRpg` déjà capturé** plutôt que `extern DoomRPG_t* doomRpg` pour dispatcher les confirmations, revenir du sélecteur LOAD et synchroniser `ST_MENU` ; garde `touchActive`, fail-closed sans token, aucun nouveau propriétaire/heap/FB, singleton identitaire de 1 B préservé. Test hôte production réel **4096 cycles/2 roots**, équivalence exacte des autres octets du TU, garde Root-I adaptée. [CI PR #43043389203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43043389203) et [push #43043377482](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43043377482) **SUCCESS**, trois profils PlatformIO, tests SDL-F5 + Root-I + Root-J1, ELF sans SDL ; normal **859481 B flash / 80768 B RAM statique**.

**PASS CYD ciblé** `device-monitor-261111-155800.log` (**1934 lignes / 219967 B**) : premier POWERON_RESET **SD f_mount échec (drive cannot work)** puis **second POWERON_RESET** SD montée 240 MiB, PAK 241, Canvas=36, Render=108, Game=0, Total=641. OPTIONS→VIDEO/LUMINOSITE 100→50 % persisté→BACK, HELP 0→49/112→BACK, START→intro/Entrance, **9 NATIVEIMAGE DECODE/ADOPT**, **5 dialogues OPEN/CLOSE**, **4 DOORANIM COMPLETE**, **17 PICKUPMINI START/END**, 2 MONSTERRETAL COMMIT et 2 projectiles CLEAR. HUB→EXIT→LOAD V11 slot04 5604 B→EXIT ; **2× HEADROOM_OK** marges heap8 **28236/27424 B**, DMA **69196/68384 B**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, 13 invariants `shapeData=mediaTexels=NULL`, aucun panic/WDT/abort, 7 diagnostics BOUNDARY-INLINE connus non fatals. **Réserve** : ce log démontre une récupération après reboot, **pas** un auto-retry SD, ni le chemin LOAD cancel isolé ; SHA firmware absent du Serial. **Après PASS code gelé, docs-only.** [Rapport détaillé](MILESTONE_PR303_ROOT_J1_TOUCH_CAPTURE_CYD_PASS.md). Suite : audit après fusion de ce qui reste hors SDL, sans suppression globale du token root 1 B ; AUDIO-A #301 séparée.

---

## PR #298 — Root-I : Canvas sans back-pointer DoomRPG, PASS matériel (11 novembre 2026)

[PR #298](https://github.com/Kharn27/DoomRPG-RE/pull/298) : `DoomCanvas_t::doomRpg` supprimé sur les 3 profils ESP32 (conservé desktop/oracle) ; root explicite dans constructeur/destroy/startup, transitions MENU/INTRO et `Esp32StoryFit`. **Code testé** `cd2d8c24d2c25dce2bd0ae7a623472fb9671fadc` sur base SDL-F3 `5898ba058253965d2de45234051131a65e47b525` ; [CI #43017011943](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43017011943) SUCCESS (3 firmwares, host/ELF, 360 sources et 4096 cycles de durée de vie). **Log CYD `device-monitor-261111-150840.log` : 1704 lignes / 196811 octets**, POWERON_RESET, PSRAM=0, PAK 241, **Engine structs Render=108 Game=0 Canvas=36 Total=641 B** (Canvas 40→36 B). OPTIONS→HELP 0→28/112→START/INTRO avec hand/StoryFit/texte et dispose (+34116 B), Entrance, 9 images indexed, 6 dialogues OPEN/CLOSE, 4 portes COMPLETE, 12 miniatures START/END, 3 ripostes Malwrath avec 3 projectile CLEAR, HUB→EXIT→LOAD V11 slot04 5604 B→EXIT. **2× HEADROOM_OK** (marge heap8 **28436/27624 B**, DMA **69396/68584 B**), **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY FNV=3721ecf7**, `shapeData=mediaTexels=NULL` à 13 frontières, aucun panic/Guru/WDT/abort ; 7 BOUNDARY-INLINE connus non fatals. **PASS matériel ciblé**, SHA firmware absent du Serial, pas de benchmark A/B. Après fusion SDL-F4 #299, réintégration Root-I sur `main=2638820fdd1f4b8ea087690d5ffb450d90be63d4` au SHA `0f2cec89b3345998375d39644aa727853e4ed481` : **20 blobs Root-I inchangés**, workflow CI Root-I + SDL-F4 ; intégration à vérifier en CI, pas de nouveau PASS matériel revendiqué. **Post-test code Root-I gelé : docs-only.** [Rapport détaillé](MILESTONE_PR298_ROOT_I_CANVAS_BACKREF_CYD_PASS.md). Suite Root-J : audit du singleton identitaire `DoomRPG_t` / global `doomRpg`, sans suppression brusque de l'ABI.

---

## PR #299 — SDL-F4 : types natifs locaux, PASS matériel classic CYD (11 novembre 2026)

[PR #299](https://github.com/Kharn27/DoomRPG-RE/pull/299), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), code testé `54831f480ef5587f4be87823dbb81fc94b7d97be`, base exacte `main=5898ba058253965d2de45234051131a65e47b525`. Les locaux `SDL_Rect` de présentation et `SDL_Texture*` de ressources deviennent `EspNativeRect` et `EspNativeTexture*` ; `SDL_Video.h` retiré de ces deux adaptateurs. **`SDL.h` est conservé volontairement pour les types de `DoomRPG.h` ; aucune migration globale ABI.** Aucun changement `PlatformVideo_present`, framebuffer 160×120 RGB565, entrée PAK, alloc map-wide ou cadence. [CI #43015398875](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43015398875) **SUCCESS** : 7 fonctions/1600 opérations RGB565, tests images/native owner, trois builds, zéro symbole SDL lié et shim non compilé. Normal **859361 B flash / 80768 B RAM statique**, *identique à F3+Root-H*.

**PASS matériel** `device-monitor-261111-131641.log` (**1634 lignes / 190105 B**, SHA firmware absent) : vrai reboot ESP32 sans PSRAM, PAK 241, thème CLASSIC→PHOSPHORE persisté, HELP jusqu'à 56/112, intro+Entrance, 9 NATIVEIMAGE DECODE/ADOPT, 9 dialogues OPEN/CLOSE dont standalone Fire Ext, 3 portes, **8 ramassages et 8 miniatures START/END**. Premier **EXIT via HUB**, puis **LOAD V11 slot04 5604 B**, 3 ripostes Malwrath et **mort du joueur → DEATHMENU MAIN** : deux chemins de sortie distincts, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=3721ecf7**. **2× HEADROOM_OK** marges heap8 **28232/27420 B**, DMA **69192/68380 B**, `shapeData/mediaTexels=0x0` à 13 frontières, aucun panic/Guru/WDT/abort. 4× `BOUNDARY-INLINE` connus/non fatals ; pas de benchmark A/B ni test physique de tous formats BMP. **Post-test docs-only**. [Rapport détaillé](MILESTONE_PR299_SDL_F4_NATIVE_LOCALS_CYD_PASS.md). Prochaine frontière : audit headers/ABI transitoire SDL sans toucher aux propriétaires natifs.

---

## PR #300 — SDL-F5 : Image_t texture native, PASS matériel ciblé (11 novembre 2026)

[PR #300](https://github.com/Kharn27/DoomRPG-RE/pull/300), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat code `0c0d9b0bb4169e1c3e0da17525c1876fb436a45d` sur `main=2638820fdd1f4b8ea087690d5ffb450d90be63d4`. Sur ESP32 normal/bringup/trace, `Image_t::imgBitmap` est un `EspNativeTexture*`, desktop/oracle conservent `SDL_Texture*` ; header du bridge sans `SDL.h`, adoption des buffers indexed sans recopie, allocation/rollback et géométrie ABI inchangés. [CI push #43021707258](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021707258) et [CI PR #43021716978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43021716978) SUCCESS : trois builds, tests véritables layouts C et images, 0 symbole SDL lié. Normal 859361 B flash / 80768 B RAM statique (identique SDL-F4 ; aucun gain revendiqué).

**PASS CYD ciblé** `device-monitor-261111-153931.log` (1623 lignes, 193787 octets, SHA firmware absent du Serial) : POWERON_RESET ESP32-D0WD-V3 sans PSRAM, PAK=241, `Render=108 Game=0 Canvas=40 Total=645 B`, OPTIONS→VIDEO→THEME→BACK, START/intro/Entrance, **7 `NATIVEIMAGE DECODE/ADOPT`**, **5 dialogues OPEN/CLOSE**, 16 miniatures START/15 END observés (dernière peut dépasser la capture), 3 ripostes Malwrath et 3 projectiles CLEAR, EXIT→LOAD V11 slot04 5604 B→EXIT, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, **2× HEADROOM_OK** (marges heap8 28232/27420 B, DMA 69192/68380 B), 13 vérifications `shapeData/mediaTexels=0x0`, aucun panic/Guru/WDT/abort ; 6 diagnostics `NATIVEFRAME BOUNDARY-INLINE` déjà connus, non fatals. **Réserve d'intégration :** le firmware du log précède Root-I #298 fusionné ultérieurement sur `main=7fc85592c0b8362d803a1b75884e9d7609d6c0a3` (Canvas 36 B) : ce log ne valide pas physiquement la combinaison. Après PASS, code SDL-F5 gelé, docs-only avant fusion ; intégration finale à vérifier par CI, sans nouveau PASS hardware inventé.

---

## PR #297 — SDL-F3 : shim SDL non compilé, PASS matériel classic CYD (11 novembre 2026)

[PR #297](https://github.com/Kharn27/DoomRPG-RE/pull/297), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269) : candidat `504973472a0ad3f51ae53f3c7450efa056284a73` issu de `main=acdb4751963dc2cc68af457f776d895517b2fe0e`. Le TU `esp32_sdl.cpp` est exclu de `build_src_filter` (normal/bringup/trace), l'appel `Esp32Sdl_attachDisplay` est retiré du boot. L'ancien fichier reste uniquement oracle hôte ; les alias et headers SDL en source subsistent. Le chemin matériel `PlatformVideo_begin/present`, framebuffer 160×120 RGB565 et accès PAK restent inchangés. [CI #43011477981](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011477981) **SUCCESS** sur 3 profils, compiledb/ELF confirment aucun objet `esp32_sdl.cpp.o`, aucun symbole `Esp32Sdl_attachDisplay` ni `SDL_*` ; normal 859445 B flash / 80768 B RAM statique (vs F2 859921/80768 B, −476/0 B).

**PASS matériel ciblé** `device-monitor-261111-123300.log` (**1766 lignes / 204235 octets**, SHA firmware non imprimé) : vrai classic CYD sans PSRAM, **aucun `[SDL]` au boot**, PAK 241 entrées, OPTIONS→MAIN, HELP 0→49/112 et retour MAIN `1945fafa`, intro/Entrance, 9 DECODE/ADOPT indexed 4-bpp, **7 dialogues OPEN/CLOSE**, **7 portes COMPLETE**, 1 caisse, 14 pickups, miniatures **14 START/13 END dans le fichier**, riposte Malwrath 3 coups, EXIT→LOAD V11 slot04 **5604 B**→EXIT, **2× RESIDENTRESET released=18008 empty=1** et **2× SYSEXIT MENU-READY**. **2× HEADROOM_OK**, marges heap8 **28428/27616 B**, DMA **69388/68576 B**, `shapeData/mediaTexels=NULL` aux 13 frontières chacune, aucun panic/Guru/WDT/abort. 7× `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Pas de test d'orientation inverse, OOM/erreur fatale ni benchmark A/B ; après test **docs-only**. [Rapport détaillé](MILESTONE_PR297_SDL_F3_UNCOMPILED_SHIM_CYD_PASS.md). Suite : découpler les alias SDL restants de l'ABI source native.

---

## PR #295 — Root-H : suppression de Render_t::doomRpg, PASS matériel CYD (11 novembre 2026)

[PR #295](https://github.com/Kharn27/DoomRPG-RE/pull/295) ; branche `agent/esp32-root-h-retire-render-backref` ; candidat code **`07b2e055894ecd6ecec4e831ba22f6325cca594c`**, parent exact `main=acdb4751963dc2cc68af457f776d895517b2fe0e` après SDL-F2 #296 fusionnée. Le `Render_t` natif n'a plus de `doomRpg` back-pointer (112→108 B attendu Xtensa), ni le constructeur de paramètre racine. Les chargements `sintable.bin` et `palettes.bin` utilisent directement `EspLegacyAssetSource_readAlloc` adossé au PAK ; compatibilité desktop/oracle conservée. Aucun changement framebuffer, gameplay, cadence ou SDL-F2.

**CI intégrée PASS** : [push #43011962445](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011962445), [PR #43011970302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43011970302) — tests constructeur / startup / palettes (4096 cycles chacun), 360 sources auditées, 3 builds PlatformIO, 0 symbole SDL lié par ELF normal/bringup/trace. Build normal : **859817 B flash / 80768 B RAM statique** (contre 859921/80768 B SDL-F2 seul ; -104 B flash, BSS identique). Aucune mesure runtime A/B déduite.

**PASS matériel ciblé** `device-monitor-261111-122807.log` (**1668 lignes / 200775 octets** ; capture débutant dans OPTIONS, sans boot ni SHA firmware imprimé). OPTIONS/VIDEO luminosité 100→75→100 avec 2 sauvegardes SD ; HELP 0→63/112 puis retour MENU_MAIN FNV `1945fafa` ; START→intro→Entrance, `/intro.bsp` CRC `623f34e4`, PAK natif ; 8 dialogues OPEN/CLOSE, 4 `DOORANIM COMPLETE`, 13 `PLAYERRES COMMIT` et 13 miniatures START/END, ripostes Malwrath (3 COMMIT, projectile/drain/feedback), HUB/EXIT puis LOAD V11 slot04 (5604B)→EXIT. **2× HEADROOM_OK** marges heap8 **28232 / 27420 B**, DMA **69192 / 68380 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=1945fafa** ; `shapeData=0x0 mediaTexels=0x0` à 13 frontières, aucun panic/Guru/WDT/abort. **13× BOUNDARY-INLINE** diagnostics connus non fatals. **Limite** : absence des logs boot/`Render_t`/initialisation palettes-sinus dans cette capture ; leur garde/ABI et l'accès PAK sont couverts par CI, le parcours utilisateur valide le fonctionnement après démarrage. [Rapport détaillé](MILESTONE_PR295_ROOT_H_RENDER_BACKREF_CYD_PASS.md).

**Post-test : documentation seulement**, sans modification de code. Prochain audit racine : `DoomCanvas_t::doomRpg` encore actif et identité globale `DoomRPG_t` / `doomRpg` ; ne pas les retirer sans audit des lecteurs et test propre.

---

## PR #296 — SDL-F2 : 0 fonctions SDL liées, PASS matériel classic CYD (11 novembre 2026)

[PR #296](https://github.com/Kharn27/DoomRPG-RE/pull/296), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269), candidat `f5e05d02fd937c9f100f069e1c34b9e7abc9803c` basé sur `main=d11600e4caedbdb1f97c2196d3ae80f136cf8a3b`. Les 13 présentations de production passent directement par la passerelle native `Esp32PlatformVideo_present()` jusqu'au vrai `PlatformVideo_present()` inchangé, framebuffer 160×120 RGB565 unique et x2. [CI #43003863136](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43003863136) **SUCCESS** (3 profils + hôte + differential 1600 opérations) : **1→0 fonctions SDL liées**, 40→0 octets de corps symboliques SDL ; normal 859921 B flash / 80768 B RAM statique (vs F1+Root-G 860301/80792 B, deltas −380/−24 B de compilation, sans benchmark runtime). Le shim dormant, ses types et headers SDL restent à nettoyer dans un jalon suivant.

**PASS matériel** `device-monitor-261111-120752.log` (**1680 lignes / 193538 octets**, SHA firmware absent du Serial, attribution par parcours utilisateur) : ESP32-D0WD-V3 sans PSRAM, 241 entrées PAK, orientation NORMAL→INVERSE→NORMAL sauvegardée et thème 1→0, HELP jusqu'à la ligne 70/112 puis retour menu FNV `1945fafa`, intro et Entrance, 9 images indexed 4-bpp DECODE/ADOPT, 8 dialogues ouverts/fermés, 4 portes, 12 ramassages et miniatures équilibrées, 1 riposte Malwrath x3, HUB, EXIT → LOAD V11 slot04 (5604B) → EXIT ; **2× HEADROOM_OK** marges heap8 **28228 / 27416 B**, DMA **69188 / 68376 B**, **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY**, `shapeData/mediaTexels=NULL` aux frontières, aucun panic/Guru/WDT/abort. 10× `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals. Pas de test matériel exhaustif, ni preuve FPS/A/B. **Clôture docs-only**, code gelé après hardware PASS. [Milestone détaillé](MILESTONE_PR296_SDL_F2_ZERO_LINKED_PRESENT_CYD_PASS.md). Prochaine frontière : éliminer la compatibilité SDL en **source**, pas seulement les symboles liés.

---

## PR #294 — SDL-F1 : trois derniers services non graphiques SDL natifs, PASS CYD (11 novembre 2026)

[PR #294](https://github.com/Kharn27/DoomRPG-RE/pull/294) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Candidat de code intégré avec Root-G #290 : `bba5947094d24a6d3c880a12699e2ee3c06351a4` (**SHA non imprimé dans Serial**), basé sur `main=2a50651fc6d56e311925a5efc026881f0296db59`. [CI intégrée #43000674341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/43000674341) **SUCCESS**, normal/bringup/trace et ELF. **4→1 symbole SDL lié, 85→40 B**, ne reste que `SDL_RenderPresent`. `SDL_GetTicks` est remplacé par l'horloge ESP32 modulo 32 bits ; `SDL_GetError` par un diagnostic image natif ; `SDL_ShowMessageBox` par un diagnostic fatal Serial. Rendu/present/PAK/ZIP invariants préservés.

**PASS matériel ciblé** `device-monitor-261111-111223.log` (**1771 lignes, 205956 octets**) : vrai ESP32-D0WD-V3 PSRAM=0, 241 entrées PAK, OPTIONS/VIDEO luminosité **75→100%** persistée, HELP paginé 0→35/112 avec preview PAK, INTRO, Entrance, **9 DECODE/9 ADOPT indexed 4-bpp**, **7 dialogues ouverts/fermés**, **4 portes complétées**, **3 caisses**, **14 pickups** et **2 ripostes**, EXIT propre suivi d'un LOAD V11 slot04 **5604 B** et session reprise. **2× HEADROOM_OK**, marges heap8 **28204/27392 B**, DMA **69164/68352 B**, `largest8=61428` en session, **1× RESIDENTRESET released=18008 empty=1**, **1× SYSEXIT MENU-READY frame=e687f0c7** ; `shapeData=mediaTexels=NULL` aux frontières, aucun panic/Guru/WDT/abort. **7× NATIVEFRAME BOUNDARY-INLINE** connus/non fatals. Le deuxième EXIT n'est qu'armé à la fin du log ; aucun test d'erreur fatale/OOM matériel ni benchmark A/B. **Clôture docs-only**, après PASS aucune modification de code F1. [Rapport détaillé](MILESTONE_PR294_SDL_F1_NATIVE_SERVICES_CYD_PASS.md). Suite : retirer le dernier symbole lié `SDL_RenderPresent` avec présentations menu/intro/jeu et maintien strict du chemin `PlatformVideo_present()`.

---

## PR #290 — Root-G : dernier graphe d'owners desktop retiré, PASS CYD (11 novembre 2026)

[PR #290](https://github.com/Kharn27/DoomRPG-RE/pull/290) — code firmware normal attribué à `2c231a2f21e8557262bda65da369c6d1a94e287c` par parcours flash de l'utilisateur (**SHA non imprimé dans Serial**) après intégration du vrai `main=d22de91cf3372bc7a39366808d10fb1150d6c313` (SDL-D1/E1). CI push [#42915035756](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42915035756) + PR [#42915050802](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42915050802) **SUCCESS** avant test. Trois derniers pointeurs propriétaires `doomCanvas/render/menuSystem` déplacés de `DoomRPG_t` vers `EspNativeRootOwners_t` en BSS, racine native à identité statique (1 B) et **zéro allocation heap root**. Le déplacement d'owners n'est pas une économie équivalente de RAM globale ; framebuffer 160×120 RGB565 unique, pipeline `EspNativeTexture` et RNG native conservés ; ABI desktop/oracle préservée.

**Serial matériel** `device-monitor-261110-234935.log` (**2019 lignes**) : POWERON_RESET réel, ESP32-D0WD-V3, **PSRAM=0**, flash 4 MB, PAK 241 entrées ; `Engine structs: Render=112 Game=0 Canvas=40 Total=649 bytes`, `[CORE] DoomRPG used=0`, `[CORE] READY allocatedObjects=3 used=796`. START → intro → Entrance, **7 DECODE + 7 ADOPT** 4-bpp, mouvements/animations, 6 dialogues ouverts/fermés dont un weapon-help autonome, **4 portes animées COMPLETE**, **23 miniatures START/END**, tirs sur caisses/pickups, HUB → EXIT → LOAD V11 slot04 (5604 B) → session reprise, Malwrath avec **3× MEMBER-ATTACK-PROBE / 3× MALWRATHPROJECTILE CLEAR / 3× MONSTERRETAL COMMIT**, combat et second EXIT. **2× HEADROOM_OK**, marges heap8 **28404 / 27592 B**, DMA **69364 / 68552 B** ; **2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=e687f0c7**, menu final heap8=130872/largest8=86004. `shapeData=mediaTexels=NULL` aux checkpoints, aucun Guru/panic/WDT/abort ni erreur d'allocation observé. **9× NATIVEFRAME BOUNDARY-INLINE** connus, non fatals ; pas de lien causal Root-G établi.

**PASS matériel ciblé**, sans prétendre à un benchmark A/B ni à une couverture de HELP/OPTIONS, SAVE neuf, RETRY/PLAYERDEATH, erreurs/OOM ou formats 1/8-bpp sur ce log. Aucun changement de code autorisé après ce test sans nouveau flash ; clôture **docs-only**. Suite SDL : auditer les **quatre derniers exports SDL encore liés** (état SDL-E1 : 4 fonctions / 85 B) sur le vrai `main` post-merge et migrer une famille cohérente sans modifier `PlatformVideo_present()` prématurément.

---

## PR #291 — SDL-E1, primitives de dessin RGB565 natives : PASS matériel classic CYD (10 novembre 2026)

[PR #291](https://github.com/Kharn27/DoomRPG-RE/pull/291) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Le propriétaire `EspNativeTexture` reçoit couleur de dessin, clip partagé, rectangles pleins et lignes Bresenham ; 5 chemins DoomRPG de drawing passés en natif, tandis que `SDL_RenderPresent → PlatformVideo_present` reste inchangé. [CI finale #42905895343](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42905895343) **SUCCESS** (normal/bringup/trace, host pixel-oracle 320 cas + présentation 1600 cas, audits ELF) : **8→4 fonctions SDL liées, 442→85 octets symboliques** ; normal flash **859181→859145 B (−36)**, RAM statique **80792→80776 B (−16)** vs main après #289. Aucun gain heap8/latence/FPS revendiqué.

**Hardware** `device-monitor-261110-230846.log` (**2047 lignes / 243625 B**) : vrai classic CYD **PSRAM=0**, boot complet, intro + Entrance, 7 images packed 4-bpp DECODE/ADOPT, 9 dialogues ouverts/fermés, 8 portes animées complétées, 17 pickups mini START/END, 5 ripostes dont 3 triples attaques Malwrath (3× `MALWRATHPROJECTILE CLEAR`), deux morts de monstres, premier EXIT, LOAD V11 slot04 **5604 B**, second EXIT. 2× `HEADROOM_OK` marges heap8 **28416 / 27604 B**, DMA **69376 / 68564 B**, 2× `RESIDENTRESET released=18008 empty=1`, 2× `SYSEXIT MENU-READY`, menu final heap8=130884/largest8=86004, `shapeData=mediaTexels=NULL` aux frontières, aucun panic/WDT. 8 diagnostics `NATIVEFRAME BOUNDARY-INLINE` connus/non fatals.

**OPTIONS/HELP** `device-monitor-261110-231208.log` (**168 lignes / 15463 B**) : Options→Video→Luminosité **50→75%** sauvée en config SD V3, retour Video/Options/main, HELP 112 lignes (pages testées de scroll 0 à 56, pas exhaustif), 2 images 4-bpp natives, preview PAK active, retour menu `frame=e687f0c7` / touch réarmé, heap8 stable avant/après HELP. **PASS matériel ciblé**, code testé attribué au parcours flash de #291 (pas de SHA firmware dans Serial). [Rapport complet](MILESTONE_PR291_SDL_E1_NATIVE_RASTER_CYD_PASS.md). Après PASS : **docs-only**.

---

## PR #289 — SDL-D1, propriétaire texture/blit natif : PASS matériel classic CYD (10 novembre 2026)

[PR #289](https://github.com/Kharn27/DoomRPG-RE/pull/289) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Code testé attribué à `c4823b49831c58c12f7a7893a9719a7b03559d1b` par parcours utilisateur** (SHA non imprimé dans le Serial). D1 remplace le propriétaire SDL de texture, blit nearest-neighbor, modulation, clip et libération par `EspNativeTexture`, indices/palettes packed 1/4/8 bpp, adoption zéro copie, framebuffer unique 160×120 RGB565 ; `SDL_Texture`/`SDL_Rect` restent des alias ABI ESP32 provisoires. La CI [#42734310692](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42734310692) était **SUCCESS** sur la branche D1 avant flash : **11→8 fonctions SDL liées**, trois symboles `SDL_RenderCopy`/`SDL_SetTextureColorMod`/`SDL_DestroyTexture` retirés ; 1027→442 B de corps de symboles SDL liés. Firmware normal **859085→859321 B (+236)** et RAM statique **80768→80784 B (+16)** vs main SDL-C1 de départ ; pas d'économie RAM/ROM prétendue.

**Serial réel `device-monitor-261110-215526.log`** : 1653 lignes / 193771 octets, préambule de session antérieure suivi d'un POWERON_RESET complet ; ESP32-D0WD-V3, 4MB flash, **PSRAM=0**, PAK indexé 241 entrées ; **9 `NATIVEIMAGE DECODE` / 9 `ADOPT`**, images 4-bpp packed du menu, HELP, introduction et fonts. OPTIONS/VIDEO/THEME persistent (0→1), HELP paginé, START→intro→dispose→Entrance, 3 dialogues OPEN/CLOSE, 4 fins de porte animée, **12 `PICKUPMINI START` / 12 END**, HUB/EXIT, LOAD du checkpoint V11 slot04 **5604 B**, 3 attaques triples du Malwrath sprite322 avec `MALWRATHPROJECTILE CLEAR` 3× et `MONSTERRETAL COMMIT` 3×, `MONSTERCOMBAT COMMIT` 3× jusqu'à **11→7→3→0 PV**, drop dynamique, puis second HUB/EXIT.

**Invariants matériels** : 2× `RAMBUDGET RESERVE HEADROOM_OK` (marges heap8 **28188 / 27376 B** et DMA **69148 / 68336 B**) ; `largest8=61428` en jeu, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`**, menu final `heap8=130656 largest8=86004`, `shapeData=mediaTexels=NULL` aux frontières journalisées. Aucune ligne panic/Guru/abort/WDT. **7 `NATIVEFRAME BOUNDARY-INLINE`** non fatals déjà connus, à suivre séparément. Le cas 1/8-bpp, OOM, fatale modal et RETRY ne sont **pas** démontrés sur matériel, mais couverts partiellement en hôte. **PASS matériel ciblé D1**, sans preuve de performance A/B ni test exhaustif.

**Concurrence :** `main` a avancé avec Root-F #288 vers `317ca310ca4a2f6738cf975e13aced1b64338349` après le flash. Ce PASS couvre le code D1 testée, *pas automatiquement* la combinaison Root-F + D1 ; toute intégration doit conserver les propriétaires des deux jalons, passer CI recombinée avant fusion. [Milestone détaillé](MILESTONE_PR289_SDL_D1_NATIVE_TEXTURE_CYD_PASS.md).

---

## PR #288 — Root-F, état natif et retrait des sentinelles : PASS matériel classic CYD (10 novembre 2026)

[PR #288](https://github.com/Kharn27/DoomRPG-RE/pull/288). **Code Root-F testé** `664b2614abd14c63903db838aadaf5aef57edbb2` (attribution par log, sans SHA imprimé) ; `DoomRPG_t` CYD **28→12 B**, les sentinelles `Game/Player` retirées et les états `graphSetCliping/imageMemory` déplacés vers propriétaires natifs **(+8 B BSS)** sans prétendre une économie nette de RAM. **Serial `device-monitor-261110-213725.log`** : 1612 lignes ; PSRAM=0, 241 fichiers PAK, `Engine structs ... Total=660`, `[CORE] DoomRPG used=28` (coût heap mesuré), START/intro/Entrance, dialogues/portes/caisses/loot, 2× EXIT, LOAD V11 slot04 5604B, 4 ripostes Malwrath avec projectile drainé, Malwrath éliminé 11→7→3→0 ; 2× `HEADROOM_OK` (marges8 28412/27600 B), 2× `RESIDENTRESET empty=1 released=18012`, 2× `SYSEXIT MENU-READY`, menu final heap8=130884 largest8=86004, `shapeData/mediaTexels=NULL`, aucun panic/WDT, 3 `NATIVEFRAME BOUNDARY-INLINE` non fatals connus. **PASS matériel ciblé**, sans test exhaustif, ni attribution automatique au firmware combiné.

Au cours de la validation, le vrai `main` a avancé via **SDL-C1 #287** à `01b4b82dfbecfdb1b857c34e4a6602a01d61c3f3`. Intégration en **`e32951b4141b1bf73af6f9614ef70a54daf82012`** avec adaptation bornée du compteur image dans le nouvel importer natif SDL-C1 et de sa fixture. Cette combinaison nécessite CI complète avant fusion ; le code Root-F hardware-testé ne doit pas changer hors cette intégration indépendante, tandis que les commits de clôture restent **docs-only**. [Rapport détaillé](MILESTONE_PR288_ROOT_F_NATIVE_SERVICES_CYD_PASS.md).

---

## PR #287 — SDL-C1, propriétaire BMP indexé natif : PASS matériel ciblé classic CYD (10 novembre 2026)

**Code intégré présumé flashé** `8f6c210fa973eaf2c35245134e665060e3d8ae4f`, basé sur le vrai `main=76d6bfbaa231a6bd725072d98e769c5e21635723` après intégration contrôlée des PR concurrentes #285/#286 (le Serial ne contient pas de SHA intégré, attribution suivant le parcours utilisateur). [PR #287](https://github.com/Kharn27/DoomRPG-RE/pull/287) / [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). **Migration de production réelle** : `DoomRPG_createImage` passe maintenant du PAK natif aux plages BMP indexées → indices packed 1/4/8 bpp + palette quantifiée → adoption **sans copie** dans le renderer compatibilité. Plus de BMP complet temporaire ni `SDL_RWops`, `SDL_Surface` ou `SDL_CreateTextureFromSurface` dans ce chemin ; framebuffer unique RGB565 160×120 inchangé, `shapeData/mediaTexels=NULL`, ZIP runtime interdit. Les tests hôte couvrent 1/4/8 bpp, orientations, pitch/padding, palette, magenta, OOM/rollback et pixels. **CI finale #42729427684 SUCCESS** : trois profils et audit ELF ; **19→11 fonctions SDL liées**, 8 sorties réellement du binaire, 1608→1027 octets de corps de symboles SDL. **Contre main exact sans C1** : taille binaire normal **859633→859085 o (−548)**, bringup **882173→881621 (−552)**, trace **877709→877189 (−520)** ; RAM statique PlatformIO **inchangée** sur les trois profils, pas de gains heap8/FPS prétendus.

**Serial réel** : nouveau POWERON_RESET ESP32-D0WD-V3, PSRAM=0, PAK 241 entrées, `[NATIVEIMAGE] DECODE/ADOPT` réussis sur **144×72 4-bpp 5184 o palette3** et **108×74 4-bpp 3996 o palette16** (tous deux key=1) ; `MAINBOOT READY`, heap8 menu=126028, largest8=86004. Extrait gameplay associé : déplacements, animations, combats, gibs, pickups, HUB/EXIT, `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY`, heap8 final menu=130872/largest8=86004 et invariants NULL, pas de panic/WDT observé. **PASS matériel ciblé 4-bpp et parcours observé** ; 1/8-bpp seulement testés sur hôte, pas de preuve exhaustive visuelle ou de pic heap. Les `NATIVEFRAME BOUNDARY-INLINE` déjà connus restent indépendants. Après ce PASS : **docs-only**, CI, fusion à la demande de l'utilisateur. [Milestone détaillé](MILESTONE_PR287_SDL_C1_NATIVE_IMAGE_OWNER_CYD_PASS.md).

---

## PR #286 — Root-E : 132 B de RNG détachés du root desktop, PASS CYD normal (10 novembre 2026)

**Code réellement flashé/testé : `477eb1aea2e615c7a89b27e6b79a0485bc2f0939`**, [PR #286](https://github.com/Kharn27/DoomRPG-RE/pull/286), issue root natif ; code combiné avec SDL-B6 `main=0828a245b36762ccb1797da615cf152ffabd5691`, [CI #42724675309](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42724675309) **SUCCESS**, deux checks PlatformIO verts, builds normal/bringup/trace, ABI desktop/oracle conservée. Sur classic CYD seulement, `Random_t` (table 128 B + index 4 B) quitte `DoomRPG_t` pour un `static Random_t` permanent en BSS, accédé par `EspNativeProcessRng_live()` ; **177 références dans 15 sources natives** ont migré sans changer les quatre fonctions originales du générateur, le seed unique ni les réservations du replay-guard. `DoomRPG_t` **160→28 B** ; somme des structures boot **808→676 B**, allocation mesurée `[CORE] DoomRPG used=44`. **Ce déplacement n'économise pas à lui seul 132 B de RAM globale** : la table est maintenant dans la BSS, pas supprimée.

**Preuve Serial `device-monitor-261110-010800.log` : 1385 lignes / 165855 octets**, contient deux lignes `ALIVE` d'une session antérieure puis `POWERON_RESET` complet, ESP32-D0WD-V3 240 MHz, 4MB flash, **PSRAM=0**, SD et PAK natif indexé (241 entrées), framebuffer unique 160×120 RGB565 (38400 B). **`Engine structs: Render=112 Game=0 Canvas=40 Total=676 bytes`**, `[CORE] DoomRPG used=44`, `[CORERNG] SEEDED next=0 bytes=128 nonZero=128 tableFNV=80c007bb` (l'empreinte dépend du seed temporel et n'est pas attendue identique entre boots), `shapeData=mediaTexels=0x0` sur toutes les frontières consignées.

**Parcours réel** : START → prologue → Entrance, caisse transformée par tir avec `rngCombat=2 rngConsequence=1`, pickups, dialogues 8/26 avec continuation 19, ouverture et fermeture de portes animées, HUB→EXIT ; LOAD slot04 **V11 / 5604 B**, 30 monstres restaurés sans consommation RNG à la restauration, Malwrath sprite322 **3× `MONSTERTURN MEMBER-ATTACK-PROBE` avec `rngRollback=yes playerExact=yes`**, chacune suivie de 3 tirs projectile204, `MALWRATHPROJECTILE CLEAR rngExact=yes`, **3× `MONSTERRETAL COMMIT rollback=closed`** ; **3× `MONSTERCOMBAT COMMIT`** culminant en mise à mort 11→7→3→0, drop dynamique puis pickup, suite des actions et second HUB→EXIT. Le log n'exerce pas explicitement un refill RNG 127→0, la mort du joueur, HELP, OPTIONS ni SAVE neuf : les gardes hôtes couvrent indépendamment le refill, mais ce n'est pas une preuve matérielle de tous les cas limites RNG.

**RAM et nettoyage** : `RAMBUDGET RESERVE advisory=HEADROOM_OK` **2×**, marges heap8 **28396 / 27596 B** et DMA **69356 / 68556 B**, `largest8=61428` en jeu ; **2× `RESIDENTRESET empty=1`**, libération **18020 B** puis **18008 B**, tous les états propriétaires remis à zéro ; **2× `SYSEXIT MENU-READY frame=3721ecf7`**, heap8 menu stabilisé à **130876 B** ; 0 panic, fatal, abort ou WDT. **5× `NATIVEFRAME BOUNDARY-INLINE`** non fatals et déjà connus, à auditer séparément sans conclure à une régression Root-E. Attestation matérielle ciblée **PASS** pour le SHA code ; tout commit post-test de la PR doit rester docs-only, exception uniquement pour intégration explicite du nouveau `main` avec code métier testé inchangé et CI recombinée. [Rapport](MILESTONE_PR286_ROOT_E_RNG_PROCESS_OWNER_CYD_PASS.md).

---

## PR #284 — SDL-B7, décodeur BMP SDL 8-bit redondant retiré : PASS classic CYD normal (10 novembre 2026)

**Code candidat testé sur le matériel : `07578e7d2bd9fcd5b6638164c5775f1f50493f0d`**, base initiale `main=0828a245b36762ccb1797da615cf152ffabd5691`, [PR #284](https://github.com/Kharn27/DoomRPG-RE/pull/284), [issue #269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Suppression ESP32-only de `SDL_LoadBMP_RW` 8-bpp et des helpers privés `rwSeek/readLe16/readLe32` (**4612 B de source shim**, pas de flash prouvé) ; `SDL.h` et gardes B5/B6 mis à jour. Le **vrai décodeur propriétaire `Esp32Bmp_LoadRW` packed 1/4/8 bpp** et `esp_doomrpg_image_resources.c` restent inchangés ; RWops, indexed textures, palette, blit/present, framebuffer et voie `DoomRPG_Error→SDL_ShowMessageBox` conservés. Nouveau garde sur **352 sources/headers** ; [CI push #42723462590](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723462590) et [CI PR #42723537286](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42723537286) **SUCCESS**, trois profils, **19 fonctions SDL liées**, **1608 B symboliques candidat** contre baseline SDL-A historique **1547 B** (diff global non imputable à B7).

**Serial `device-monitor-261110-005625.log` : 1942 lignes / 226829 octets, PSRAM=0, 7 décodages BMP + 7 adoptions de textures indexed packed 4-bpp ; START/introduction/Entrance, portes/dialogues/opcodes 8/26→19, ramassages/armes/HUB/EXIT ; LOAD V11 slot04 5604 B, Malwrath trois-tirs 2× avec PV joueur 34→26→19, deux attaques monstre dont mise à mort et drop, deuxième EXIT.** 144 actions QUEUE, 54 MOVE, 8× OPEN/8× CLOSE dialogue, **14× `PICKUPMINI START`/14 END**, **2× `HEADROOM_OK`** (marges8 28412/27600), `largest8=61428`, **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** (FNV `3721ecf7`) ; `shapeData=mediaTexels=NULL` aux checkpoints, aucune panic/WDT. **11× `NATIVEFRAME BOUNDARY-INLINE`** (logical15×5/49×3/48×3), à suivre indépendamment sans causalité B7 prouvée. Aucun test du format BMP 1/8 bpp sur ce parcours (seul 4-bpp matériellement observé), ni OPTIONS/HELP/fatal volontaire/PLAYERDEATH-RETRY. **PASS matériel ciblé B7 ; commits post-test docs-only**, pas de gain ROM/RAM/FPS B7 revendiqué. [Milestone complet](MILESTONE_PR284_SDL_B7_DUPLICATE_BMP_CYD_PASS.md).

---

## PR #283 — SDL-B6 : six utilitaires SDL dormants retirés, PASS CYD normal (10 novembre 2026)

**Code candidat réellement testé** `240877d291615657c7d8e344ad514bce3fbd7ab1`, base initiale `main=91cdacae0ffd1856b57dc0b91d097f90ef71e01f`. [PR #283](https://github.com/Kharn27/DoomRPG-RE/pull/283) / issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Retrait seulement dans le shim/header ESP32 de **`SDL_SwapLE16`, `SDL_SwapLE32`, `SDL_RWwrite`, `SDL_LoadBMP` (wrapper chemin), `SDL_SetRenderDrawBlendMode`, `SDL_RenderClear`** : jamais liés aux ELF historiques/candidats. Les chemins actifs (BMP RW, RWops lecture, indexed 1/4/8bpp, textures/updates, rendering/present et le fatal `DoomRPG_Error → SDL_ShowMessageBox`) survivent ; le fichier propriétaire image n'est pas modifié. Test garde sur **352** fichiers natifs, **19 symboles SDL liés conservés**, baseline historique SDL-A 1547 B symboliques vs candidat 1586 B (comparaison globale, pas un delta B6). [CI push #42717122248](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717122248) et [CI PR #42717130955](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42717130955) **SUCCESS** avant flash.

**Serial `device-monitor-261110-003400.log` : 2802 lignes / 342014 B, POWERON_RESET, `PSRAM=0`, framebuffer 38400 B, OPTIONS→BACK, HELP 112 lignes scroll 0→56 puis menu, START/intro/Entrance, portes, secret, dialogues, pickups, combats, EXIT, LOAD slot04 V11 5604 B, Malwrath trois ripostes triples et mort, autres combats/drop, deuxième EXIT.** 163 entrées input, 8 OPEN/8 CLOSE dialogue, 22× `PICKUPMINI START/END`, 10 ripostes COMMIT, 7 coups monstres COMMIT, 4 drops. **2× HEADROOM_OK** (marges8 28376/27564), **2× RESIDENTRESET empty=1** (18008 B libérés chacun), **2× SYSEXIT MENU-READY** (FNV `3721ecf7`), `shapeData/mediaTexels=NULL` aux checkpoints, aucun panic/WDT. **10 `NATIVEFRAME BOUNDARY-INLINE`** connus (logical15×7,49×3), à suivre distinctement. VIDEO, HELP scroll max105 et DEATH/RETRY non exercés dans ce rapport. **PASS matériel ciblé B6**, clôture docs-only ; **ne pas revendiquer de gain ROM/RAM/FPS**. [Rapport complet](MILESTONE_PR283_SDL_B6_UTILITIES_CYD_PASS.md).

**Concurrence GitHub** : `main` a avancé avec Root-D #282 durant le test ; intégrer et valider logiciellement cette combinaison avant merge, sans l'assimiler à un nouveau test matériel.

---

## PR #281 — SDL-B5, façades clavier/simple message retirées : PASS CYD normal (9 novembre 2026)

**Code candidat testé selon parcours de flash utilisateur : `9e0c2d66243ff94e47efec97cfee31fdbb19c1f3`**, [PR #281](https://github.com/Kharn27/DoomRPG-RE/pull/281), base initiale `main=797406ad4d121b3bdf60e9513acc67d8ce9e36bd`. Retrait ESP32-only de **`SDL_GetScancodeName`** et **`SDL_ShowSimpleMessageBox`**, sans appel natif. **`SDL_ShowMessageBox` est conservé** : appel réel depuis `DoomRPG_Error` (`engine_stubs.c`), protégé par garde hôte. CI [push #42547816894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547816894) et [PR #42547821100](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42547821100) **SUCCESS** ; garde 350 fichiers et audits ELF : même jeu de **19 symboles SDL liés** avant/après (1548 B candidat vs 1547 B ancien SDL-A) ; aucune économie RAM/ROM/FPS isolée attribuée.

**Log `device-monitor-261109-233353.log` (1547 lignes / 188056 B) : boot ROM complet, `PSRAM=0`, framebuffer 38400 B partagé, START/intro/Entrance, portes/caisses/pickups/dialogue opcode26→19, premier EXIT ; HELP 112 lignes jusqu'à scroll 105 et retour ; LOAD V11 slot04 (5604 B), Malwrath sprite322 trois ripostes triples HP 34→28→21→16, trois coups joueur HP ennemi 11→7→3→0, second EXIT. **2× `HEADROOM_OK`** (marges8 30788/29976), **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `shapeData/mediaTexels=NULL` aux checkpoints, aucune panic/WDT. **Six `NATIVEFRAME BOUNDARY-INLINE`** connus, sans régression B5 démontrée. Ni OPTIONS/VIDEO, ni death/RETRY, ni erreur fatale volontairement exercés ; la préservation de `DoomRPG_Error→SDL_ShowMessageBox` est prouvée statiquement. **PASS matériel ciblé B5** ; code figé, clôture uniquement documentation. [Rapport complet](MILESTONE_PR281_SDL_B5_KEYBOARD_MODAL_CYD_PASS.md).

**Attention à l'intégration** : `main` a avancé pendant le test. La CI code historique et le PASS matériel ne suffisent pas à affirmer que les changements concurrents de `main` ont été testés physiquement ensemble. Une nouvelle CI de combinaison est nécessaire avant de déclarer un état logiciel intégré vert.

---

## PR #280 — miniature de ramassage PAK 24×24 : PASS visuel utilisateur (9 novembre 2026)

**PR [#280](https://github.com/Kharn27/DoomRPG-RE/pull/280)**, branche `agent/esp32-pickup-mini-icon-nonblocking`, dernier **commit de code testé selon le retour utilisateur** `813abea2d31d3ca6e364e10bca8acbd7141e5edc`. CI de ce SHA : [push #42711128560](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711128560) et [PR #42711137829](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42711137829) **SUCCESS** (hôte et firmwares CYD). Après essais réels, retour final utilisateur **« C'est parfait, tu peux fusionner ;) »** : **PASS visuel/fonctionnel déclaré par l'utilisateur**. Aucun log Serial de ce dernier essai n'a été fourni : pas de mesures de RAM, de timings ou de fingerprints matériels attribuées à cette révision.

Remplacement du contour blanc de pickup par une miniature du **vrai sprite PAK**, **24×24 RGB565**, pixels logiques `x=13..36,y=72..95` au-dessus du HUD `y>=100`, agrandissement/réduction nearest-neighbor selon l'asset source, proportions conservées et luminosité RGB565 relevée (~50 % par canal, saturation). Trois allumages de **105 ms sur 500 ms**, sans attente d'entrée ; file bornée à **16** sprites en attente, sans mutation de gameplay. Sauvegarde/restauration locale exacte du fond, invalidation sur nouvelle frame et séparation des effets de dégâts. Les caisses détruites utilisent le **`effectiveDefTile`** du butin transformé plutôt que le sprite BSP immuable de la caisse ; autres items et drops dynamiques gardent leur chemin d'origine, CROSS pris en charge. Le texte « Got … » indisponible ne bloque plus un second ramassage. Les tableaux natifs `colors` + `background` font chacun **1152 octets**, masque alpha **72 octets** ; pas de framebuffer supplémentaire, ni PSRAM, ni retour au ZIP runtime. Les tests hôte contrôlent taille/rééchantillonnage, teinte, FIFO, PAK occupé, restitution exacte de l'underlay, bornes HUD et sélection crate-loot. **Gel du code après ce PASS ; clôture docs-only avant fusion.**

---

## PR #278 — SDL-B4, hooks mémoire SDL dormants retirés : PASS CYD normal (9 novembre 2026)

**Contrôle de l'intégration avec la PR HELP #267 (commit `b848954d...`) :** [CI push #42545789410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545789410) et [CI PR #42545793940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42545793940) **SUCCESS**. Les 19 symboles SDL restent liés / 1547 B. Sur le **firmware combiné**, l'audit voit **`ram_named_bytes=+21384 B`** et **`loaded_sections_bytes=+2384 B`** sur `esp32-cyd` **par rapport à l'ancien baseline SDL-A**, du fait du nouveau `main` reçu en cours de B4 ; ces écarts **ne mesurent pas l'effet isolé SDL-B4** (qui était à delta RAM statique 0 avant intégration). La combinaison est couverte logiciellement mais **pas physiquement par ce log**.

**Code testé via procédure de flash utilisateur : `8b09ea6515cb0efca8b2a3e375cef161aed3f4e1`**, [PR #278](https://github.com/Kharn27/DoomRPG-RE/pull/278), base initiale `main=ca1aa9aaef8fd7fe04763be0d9e0b15baaf8cff0`. Suppression ESP32-only de `SDL_SetMemoryFunctions` et `SDL_GetMemoryFunctions` + prototypes, sans changement de `SDL_RWops` (`calloc/free/fclose`), BMP, textures indexées 1/4/8 bpp, palette, blit, framebuffer, présentation `PlatformVideo_present`, PAK, gameplay ni desktop. Garde natif fail-closed sur 350 fichiers et absence vérifiée dans les **ELF candidats ET baseline SDL-A** ; **19 symboles SDL liés / 1547 B symboliques**, RAM statique nommée delta 0 ; ne pas attribuer les **-332 B sections chargées vs ancien SDL-A** à B4. CI [push #42544410670](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544410670) et [PR #42544454521](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42544454521) SUCCESS sur le code testé.

**Log `device-monitor-261109-022159.log` : 1414 lignes / 171405 octets** ; MENU, HELP 77 lignes (scroll 0→49), OPTIONS/VIDEO, START/intro, Entrance, caisse/objets/porte275/dialogue opcode26 repris en 19, EXIT ; LOAD V11 slot04 (5604 B), Malwrath sprite322 **trois ripostes triples** (HP joueur 34→28→21→16), **hache critique une attaque** (ennemi 11→0), GIBFX, butin medkit ramassé, porte secrète puis EXIT. **2× HEADROOM_OK** (marges8 52040/51228), **2× RESIDENTRESET empty=1** (`released=18008`), **2× SYSEXIT MENU-READY** (FNV `1945fafa`), largest8 86004 en session, `shapeData/mediaTexels=NULL` aux checkpoints, pas de crash/WDT. **Six** diagnostics `NATIVEFRAME BOUNDARY-INLINE` observés sans régression SDL-B4 attribuable. Pas de test matériel boot ROM complet ou death/retry. **PASS pour le périmètre**. [Rapport complet](MILESTONE_PR278_SDL_B4_MEMORY_HOOKS_CYD_PASS.md).

**Concurrence GitHub :** une PR HELP #267 a fusionné dans `main` pendant B4 (SHA observé `a6f6f0ca...` après fusion). La combinaison de ces deux branches exige une fusion contrôlée, conservation des tests des deux chantiers, et une CI verte après intégration ; **le log matériel prouve le firmware B4 avant cette combinaison**, pas le nouveau HELP sur le même build.

---

## PR #276 — SDL-B3, contour de rectangle et integer-scale inutilisés retirés : PASS CYD (9 novembre 2026)

**SHA du code flashé selon parcours utilisateur : `d7151e59fa6a02792aceb9a10aa17f89e60efde7`**, [PR #276](https://github.com/Kharn27/DoomRPG-RE/pull/276), base `main=99179777b227c3738f3bc6f72359f81e621ec511`. Retrait de deux entrées dormant dans le shim SDL ESP32 : `SDL_RenderDrawRect` et le no-op `SDL_RenderSetIntegerScale`, leurs prototypes, sans toucher au dessin actif, indexed 1/4/8 bpp, `PlatformVideo`, PAK, gameplay ou desktop. Garde strict **350** sources/headers + audit ELF qui prouve leur absence **dans le candidat comme dans l'ancien baseline SDL-A**, 19 symboles SDL liés inchangés, RAM statique suivie inchangée. [CI push #42542096950](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542096950) et [CI PR #42542138823](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42542138823) **SUCCESS** ; pas de gain RAM/flash/FPS attribuable affirmé.

**Log matériel normal `device-monitor-261109-020247.log` : 1432 lignes, 174227 octets**, débute à uptime 15 s (boot initial non capturé). OPTIONS/VIDEO, HELP 77 lignes page ±, START/intro/Entrance, portes 275, dialogs 8/26 et resume 19 (dont event60 et snapshot topologie), crate/pickups/Fire Ext, EXIT, LOAD V11 slot04, Malwrath sprite322 et **3 ripostes triples drainées / 4 tirs du joueur → mort ennemi**, puis second EXIT. **2× `HEADROOM_OK`** (margins8 52040/51228), **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `largest8=86004` en jeu, dernier `heap8=154508` au menu, `shapeData=mediaTexels=NULL`, sans panic/WDT. **Sept diagnostics `NATIVEFRAME BOUNDARY-INLINE`** présents ; pas imputés au patch ni preuve de parité parfaite. **PASS matériel pour le périmètre**, commits post-test **docs-only**. [Rapport matériel détaillé](MILESTONE_PR276_SDL_B3_RECT_SCALE_CYD_PASS.md).

---

## PR #274 — SDL-B2, retrait ancien pattern de démo SDL : PASS CYD normal (9 novembre 2026)

**Code de la PR envoyé au flash : `e0b19cd96bc2a053b86cf2a22cbf2889722bf9e2`**, [PR #274](https://github.com/Kharn27/DoomRPG-RE/pull/274), base `main=392173acc21878dfbbb45fa92100c4ae42d4c34d`. Retrait strict de `Esp32Sdl_showTestPattern`, `SDL_RenderDrawCircle`, `SDL_RenderDrawFillCircle`, du prototype et du dernier appel masqué derrière `DOOMRPG_ESP32_SCREEN_DIAGNOSTICS=0` ; **aucune opération active SDL (1/4/8 bpp, framebuffer, blit, clip ou present) modifiée**. Garde hôte sur **350** sources et headers ; CI [push #42539941992](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539941992) et [PR #42539946603](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539946603) **SUCCESS**, 19 fonctions SDL liées, RAM statique suivie inchangée. Ne pas inférer de gain RAM/flash : code de démo déjà non lié.

**CYD normal : `device-monitor-261109-013402.log` (1432 lignes, 171117 B)** ; OPTIONS/VIDEO/THEME persistant, START/intro/Entrance, dialogues 8/26 + resume19, caisses, pickups et portes 275, premier EXIT ; LOAD V11 slot04, Malwrath sprite322, deux ripostes à trois projectiles drainées, trois tirs joueur puis mort du Malwrath, second EXIT. **2× `HEADROOM_OK`**, **2× `RESIDENTRESET empty=1`** (`released=18008` chaque), **2× `SYSEXIT MENU-READY`** (FNV menu `1945fafa`), `largest8=86004` en jeu, `heap8=154304` au menu, `Render=112 Game=0 Canvas=44`, `shapeData=mediaTexels=NULL`, aucune panic/WDT. Quatre diagnostics `NATIVEFRAME BOUNDARY-INLINE` subsistent, non attribués à ce retrait. Pas de session HELP, de death/RETRY ni de parité pixel-perfect totale attestée dans ce log. **PASS** : clôture **docs-only** après code testé. [Rapport détaillé](MILESTONE_PR274_SDL_B2_DEMO_PATTERN_CYD_PASS.md).

---

## PR #273 — Canvas-D, drapeau de texture des plans desktop retiré : PASS CYD (9 novembre 2026)

**Code firmware candidat testé : `561be44c787ac28c770dc93e0b51429779cd29bf`**, [PR #273](https://github.com/Kharn27/DoomRPG-RE/pull/273), base `main=392173acc21878dfbbb45fa92100c4ae42d4c34d` (#271 SDL-B1 et #272 Render déjà fusionnées). `renderFloorCeilingTextures` n'avait qu'une écriture et zéro lecteur ESP32, mais restait lu deux fois dans le Render desktop : champ retiré des trois profils CYD, conservé desktop/oracle. `DoomCanvas_t` **44→40 B**, `Render_t=112 B`, total structure théorique **912 B** ; aucun changement raster/PAK/SDL, gain net heap non revendiqué. CI [push #42539767006](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539767006) + [PR #42539808486](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42539808486) **SUCCESS** : normal/bringup/trace, ABI desktop/oracle et tests C/OOM 4 096 cycles.

**Vrai CYD `esp32-cyd` normal, log `device-monitor-261109-012856.log` (1 734 lignes / 205 121 B)** : `DOOMCANVASBRIDGE bytes=40`, `RENDERCORE bytes=112`, `arrays=640B`; HELP 77 lignes, NEW/Entrance et intro, porte275, animations/loot/dialogues 8/26→19, HUB/EXIT ; LOAD V11 slot04 Entrance, porte113, Malwrath (trois attaques triples 204, mort/drop), second HUB/EXIT. **2× HEADROOM_OK** (marges 52 040/51 228 B), **2× RESIDENTRESET empty=1**, **2× SYSEXIT MENU-READY**, `largest8=86004` en jeu / 110 580 au menu, `shapeData=mediaTexels=NULL`, zéro panic/WDT/erreur. **PASS matériel ciblé** ; 11 BOUNDARY-INLINE connus, pas de prétention de delta RAM net/pixel-perfect. Après test uniquement documentation ; fusion de #273 autorisée. [Rapport détaillé](MILESTONE_PR273_CANVAS_PLANE_GATE_CYD_PASS.md).

---

## PR #271 — SDL-B1, huit stubs SDL fenêtre/manettes retirés : PASS CYD (9 novembre 2026)

**Code matériellement validé : `a77a31af57a401cdc7fa7005e21d82c0ee73ad26`**, [PR #271](https://github.com/Kharn27/DoomRPG-RE/pull/271), base `main=c9dc7a289bd932492f9cfcf1d54241168c7e0849` après #270. Retrait ciblé de 8 stubs SDL **déjà absents de l'ELF**, et de leurs déclarations ESP32 seulement ; les **19 fonctions SDL réellement liées / 1547 octets symboliques** restent intactes. Garde hôte `sdl_dead_control_stubs_host.py` : aucune référence dans **350** sources et headers ; CI [#42535863933](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42535863933) **SUCCESS** (normal plus builds diagnostiques en CI, aucun flash matériel diagnostique).

**CYD normal, `device-monitor-261109-010645.log` (1787 lignes, 215533 B)** : HELP 77 lignes, START/intro/Entrance, portes/caisses/pickups/dialogues/EXIT ; LOAD V11 slot04 et Malwrath, 4 ripostes triple-projectile totalement drainées ; mort du joueur et menu **RETRY** exécuté, nouvelle session Entrance puis second EXIT. **3× `HEADROOM_OK`**, `largest8=86004`, **3× `RESIDENTRESET empty=1`** (`released=18008` chaque), **2× `SYSEXIT MENU-READY`**, menu `heap8=153824`, `shapeData=mediaTexels=NULL`, Render=120, PSRAM=0, aucune panic/WDT. **PASS ciblé**, sans gains RAM/flash/FPS prétendus ; pas de parité pixel-perfect totale. [Rapport détaillé](MILESTONE_PR271_SDL_B1_DEAD_CONTROL_STUBS_CYD_PASS.md). **Utilisateur autorise explicitement fusion puis suite**, code post-test figé, clôture docs-only ; SDL-B total n'est pas achevé.

---

## PR #272 — Retrait des deux tableaux de couleur Render desktop : PASS CYD normal (9 novembre 2026)

**SHA firmware matériellement validé : `4dd32d51466d4f7bb85690895d1fd6fef5f1d591`**, [PR #272](https://github.com/Kharn27/DoomRPG-RE/pull/272), base `main=c9dc7a289bd932492f9cfcf1d54241168c7e0849`. `Render_t` **120→112 B** (`Render=112 Game=0 Canvas=44 Total=916`), tableaux legacy `floorColor`/`ceilingColor` **2×320 B supprimés** au setup native ; seul `columnScale` reste : `arrays=640B`. Desktop/oracle conservés, source SDL-A et menu HELP intacts. CI [push #42537287617](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537287617) et [PR #42537291171](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42537291171) **SUCCESS** : trois compilations normal/bringup/trace et tests hôte/ABI/ELF.

**Log CYD vrai `device-monitor-261109-010129.log` (1 408 lignes)** : NEW GAME + Entrance + intro, collisions/animations/pickups/porte275/dialogues 8/26→19, premier EXIT ; LOAD V11 slot04, porte113, Malwrath (3 ripostes triples 204, impact184, mort/drop), exploration, second EXIT. **Deux `HEADROOM_OK`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`**, `largest8=86004` en jeu, `shapeData=mediaTexels=NULL`, aucune erreur/panic/WDT. Marge 8-bit 52 036 puis 51 224 o. **PASS ciblé** ; pas de revendication de FPS, pixel-perfect ou delta heap A/B. Code figé au SHA testé, seul commit de documentation après ce PASS ; utilisateur autorise fusion si conforme. [Rapport #272](MILESTONE_PR272_RENDER_PLANE_COLORS_CYD_PASS.md).

---

## PR #270 — SDL-A, shim compact SDL permanent : PASS matériel normal (9 novembre 2026)

**SHA réellement flashé et matériellement testé : `16c6a00dda69ac6db1de4c585361576d87e18e8d`**, [PR #270](https://github.com/Kharn27/DoomRPG-RE/pull/270), issue [#269](https://github.com/Kharn27/DoomRPG-RE/issues/269). Le shim compact 1/4/8 bpp est désormais un **source permanent** `ESP32/src/esp32_sdl.cpp`, identique aux 26 047 caractères effectifs de l'ancien généré ; `build_engine.py` ne patche plus et ne `BuildSources` plus SDL, efface ses vieux artefacts incrémentaux. Aucune migration d'ABI SDL/rendering et aucune nouvelle allocation voulue. Tests hôte du véritable shim, CI [#42533716705](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42533716705) **SUCCESS** (3 compilations, audit compiledb/ELF, 19 SDL liées / 1547 octets symboliques inchangés ; RAM statique suivie Δ=0, sections chargées normal Δ=0, bringup Δ=0, trace Δ=+4 o).

**Log vrai CYD normal `device-monitor-261109-001903.log` (1 683 lignes) :** OPTIONS/VIDEO, HELP complet, START+INTRO+Entrance, portes/dialogues 8/26→19, pickups/HUD, HUB+EXIT, LOAD V11 slot04, Malwrath (trois attaques, deux ripostes, mort), second EXIT ; **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004` en session, `shapeData=mediaTexels=NULL`, zéro panic/WDT. **PASS ciblé**, pas de preuve de pixel-perfect intégral ni de gain heap/performance ; aucun flash matériel bringup/trace demandé. **Important : le boot du SHA testé annonce `Render=144`** ; depuis, `main` a fusionné [#268](https://github.com/Kharn27/DoomRPG-RE/pull/268) et `Render=120`. Les deux jalons matériels sont indépendants ; la combinaison est contrôlée par CI, non par ce log SDL-A. L'intégration de `main` dans #270 conserve les deux suites de tests ; les modifications SDL-A post-test sont documentaires seulement. **Fusion explicitement autorisée**. [Rapport complet SDL-A](MILESTONE_PR270_SDL_A_PERMANENT_SHIM_CYD_PASS.md). Suite indépendante : SDL-B sur nouveau `main` fusionné, sans retirer de fonction SDL encore liée.

---

## PR #268-C — Retrait du miroir clipRect Render_t : PASS CYD, fusion autorisée (9 novembre 2026)

**Code C validé sur le vrai CYD : `22cdb04a7a8eca1b756ebb580ca2a175e395d55a`**, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`. `Render_t` ESP32 **136→120 B** (`Render=120 Game=0 Canvas=44 Total=924`) ; `clipRect` supprimé des trois profils native et conservé desktop/oracle, contrôle startup remplacé par vérification des **dimensions réelles du renderer** et framebuffer partagé, sans allocation ni modification des chemins raster. CI [push #42532684123](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532684123) et [PR #42532686674](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42532686674) : **SUCCESS, 102/102** chacune, trois firmwares et tests fail-closed.

**Log `device-monitor-261109-000624.log` (1 449 lignes, 175 244 B)** : NEW GAME Entrance, animations tours/mouvements, dialogues 8/26→19, caisse, loot, porte275 4 frames et sortie ; LOAD V11 slot04 Entrance, porte113, Malwrath **4 attaques à triple projectile204**, impacts184, mort/drop, secret event15, deuxième sortie. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`**, `largest8=86004`, `shapeData/mediaTexels=NULL`, zéro erreur/panic/WDT. **PASS ciblé**, pas de mesure nette de heap/parité pixels. [Rapport C](MILESTONE_PR268_C_RENDER_CLIP_RECT_CYD_PASS.md). Le code C reste figé au SHA flashé ; commit post-test docs-only. **Utilisateur autorise explicitement la fusion de PR #268 si PASS**, puis une nouvelle branche depuis le `main` fusionné pour continuer le désengagement desktop.

---

## PR #268-B — Render_t::halfScreenHeight retiré : PASS matériel CYD, suite sur la même branche (8 novembre 2026)

**SHA du firmware et des tests hardware : `7aa475e9a9206e43efa235194409043eb20e76f0`**, sur [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`, base `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. Le midpoint `halfScreenHeight` a quitté `Render_t` en normal/bringup/trace : les rendus mur, sprite et plans calculent désormais exactement `screenHeight/2` après la normalisation de hauteur paire. Desktop/oracle inchangés. **Taille mesurée : 140→136 B** (`Render=136 Game=0 Canvas=44 Total=940`). CI [push #42528141591](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528141591) et [PR #42528150108](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42528150108) **SUCCESS 101/101** chacune, trois firmwares et corpus hôte.

**Log matériel `device-monitor-261108-234151.log` (1328 lignes, 157400 B)** : NEW GAME Entrance, déplacement/tours avec interpolation, portes275/113 sur quatre frames et fermeture différée, dialogue26→19, pickups, EXIT ; Options → Video → Theme `CLASSIC→PHOSPHORE` enregistré en config v3 et retour menu ; LOAD V11 slot04 Entrance, trois attaques Malwrath chacune triple projectile204, impacts sprite184, combat et mort sprite322 avec drop, secret event15 deux portes, second EXIT. **2× `HEADROOM_OK`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, `largest8=86004`, `shapeData=mediaTexels=NULL`, zéro panic/WDT/échec renderer.** PASS matériel ciblé de B : pas de preuve de gain heap net, parité pixel-perfect, comparaison de fluidité A/B ou endurance. [Rapport B](MILESTONE_PR268_B_RENDER_HALF_SCREEN_HEIGHT_CYD_PASS.md). Code B figé au SHA réellement flashé ; commit post-test docs-only ; continuer sur la **même branche** à la demande utilisateur, sans merge.

---

## PR #268-A — Render_t::skipCull retiré : PASS CYD, suite autorisée sur la même branche (8 novembre 2026)

**Code et tests validés sur le vrai CYD : `b985b94b4f0a8311c86469f13173e4008e059af9`**, [PR #268](https://github.com/Kharn27/DoomRPG-RE/pull/268), branche `agent/esp32-render-retire-skipcull-state`, base `main=77649ebf992e57aa5f57ff6efd138b45d871c9c2`. `Render_t` **144→140 B** : `skipCull` desktop developer menu retiré des trois firmwares ESP32, culling natif normal explicitement constant dans les deux appels BSP, desktop/oracle intacts. CI [push #42523265828](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523265828) et [PR #42523269645](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42523269645) **SUCCESS 100/100 chacun**, 3 firmwares + différentiel géométrique.

**Test `device-monitor-261108-224813.log` (1 373 lignes)** : NEW GAME Entrance, pickup/caisses, dialogue8/26→19, porte275, EXIT ; LOAD V11 slot04 Entrance, porte113, Malwrath 3 triples salves projectile204/impacts184 puis mort, secret event15, HUB, deuxième EXIT. **2× `HEADROOM_OK`**, `largest8=86004`, **2× `RESIDENTRESET empty=1`**, **2× `SYSEXIT MENU-READY`**, `shapeData/mediaTexels=NULL`, zéro panic/WDT. **PASS ciblé A**, pas de gain heap net démontré. Retour utilisateur « si c'est ok on continue sur cette branche » : autorisation de poursuivre **sur cette même branche** avec un **nouveau jalon B distinct**, après commit docs-only A ; **aucune autorisation de merge**. [Rapport A](MILESTONE_PR268_A_RENDER_SKIPCULL_CYD_PASS.md). Code A figé au SHA testé.

---

## PR #266-C — Render_t diagnostic numLines retiré : PASS CYD, merge autorisé (8 novembre 2026)

**Code C testé `6f888ce8e4aa4f58aa6f565919426d1d5fbcdb7a`** sur [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266). `Render_t` ESP32 **148→144 octets** (`Render=144 Game=0 Canvas=44 Total=948`), `numLines` retiré du shell natif ; l'identifiant exact de ligne BSP pour les cinq erreurs murales/span réside uniquement dans `FirstFrameWork.diagnosticLineIndex` transitoire. Desktop/oracle inchangés. CI [push #42441414866](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441414866) et [PR #42441419274](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42441419274) **SUCCESS 99/99** chacun, harnais fail-closed ligne161, trois firmwares.

**Test matériel `device-monitor-261108-210342.log` (1279 lignes)**, retour « Ca marche niquel » et **fusion explicitement demandée** : NEW GAME Entrance, portes/caisses/dialogues/loot, EXIT propre, LOAD V11 slot04 Entrance, Malwrath deux triples salves et impacts, mort et XP, secret deux portes, deuxième EXIT propre ; 2× `HEADROOM_OK`, `largest8=86004`, 2× `RESIDENTRESET empty=1`, 2× `SYSEXIT MENU-READY`, `shapeData=mediaTexels=NULL`, zéro panic/WDT/échec renderer. **PASS ciblé, gain de taille de structure seulement**. [Rapport détaillé](MILESTONE_PR266_C_RENDER_NUM_LINES_CYD_PASS.md). Code C figé ; documentation post-test strictement docs-only ; intégrer `main` #265 et vérifier la CI avant fusion effective.

---

## PR #266-B — Retrait des compteurs BSP Render_t : PASS matériel (8 novembre 2026)

**Code B validé : `9899d2af07429dd00923cc73a3cf6ce604a29002`**, même [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266), `Render_t 156→148 B` mesurés sur classic CYD, deux compteurs de parcours hérités `lineCount/nodeCount` retirés du shell normal/bringup/trace mais conservés desktop/oracle. Le diagnostic de nœuds passe en `FirstFrameWork.nodesTraversed` temporaire, visibilité `state->nodes` maintenue et inventaires map inchangés. CI [push #42440393287](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440393287) / [PR #42440396940](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42440396940) : SUCCESS, 99 étapes, trois firmwares.

**Log matériel `device-monitor-261108-040005.log`** (1568 lignes, 187372 B) : NEW GAME Entrance, dialogues et fermeture porte275, caisses et effets, LOAD V11 slot04 Entrance, Malwrath triple projectile204 puis dégâts/impact/gibs/drop, LOAD V11 slot02 Sector 1 en session HUB, 3 `RESIDENTRESET empty=1`, 2 `SYSEXIT MENU-READY`, 3 `HEADROOM_OK` et `largest8=86004`. `shapeData=0x0 mediaTexels=0x0`, aucun panic/WDT/échec renderer relevé. **PASS ciblé B** ; pas de preuve d'un gain net heap, de parité pixels ou d'endurance. Rapport [`MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md`](MILESTONE_PR266_B_BSP_TRAVERSAL_COUNTERS_CYD_PASS.md). **Après B : docs-only puis nouveau jalon C autorisé sur cette branche ; PR Draft, pas de merge.**

---

## PR #266 — Render fractional half-width délogé de Render_t : PASS matériel CYD (8 novembre 2026)

**Code figé validé : `03bd64d70fa20104c80eed29cdecdbeb98361bea`** sur [PR #266](https://github.com/Kharn27/DoomRPG-RE/pull/266), base `main=bb3c03fde1bcafd83656f40893de142c094e3416`. `Render_t` ESP32 **160→156 B** ; le champ fractionnaire de demi-largeur est désormais purement calculé par `EspNativeRenderGeometry_fracHalfScreenWidth` dans les 12 lecteurs BSP/première frame/sprites ; desktop et oracle conservent leur ABI. CI [push #42438971302](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438971302) + [PR #42438975212](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42438975212) : SUCCESS, 99 étapes chacune et les trois firmwares compilés.

**Matériel :** `device-monitor-261108-033922.log` (1213 lignes) et retour testeur « niquel ! ». Boot `Render=156 Game=0 Canvas=44`, framebuffer 160×120×RGB565, `shapeData=0x0` / `mediaTexels=0x0`, NEW GAME et LOAD V11 slot04, HUD, caisses, portes 275/113 avec fermetures différées, dialogue opcode 8 puis 19, automap, HUB, grille d'armes, combat réel Malwrath avec trois salves projectile204 et impact 184, deux EXIT propres `RESIDENTRESET empty=1` / `SYSEXIT MENU-READY`. `heap8=109960` au LOAD, `largest8=86004`, deux `HEADROOM_OK`, aucun panic/WDT relevé. **Ne pas inférer de gain heap net de 4 B, de parité pixel-perfect ni d'endurance**. Rapport : [`MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md`](MILESTONE_PR266_RENDER_FRAC_HALF_WIDTH_CYD_PASS.md). **Après PASS : docs-only ; pas de merge automatique.**

---

## PR #260 — Render natif 184→160 octets + HUB/impact ownership : PASS matériel, merge autorisé (8 novembre 2026)

**Accord explicite utilisateur :** « Impeccable tu vas pouvoir merger ces belles modifs », après reflash du firmware `esp32-cyd` contenant le code `ab1c51fdf369e7a4b84788abc5a79c5f62fcce5c`. La capture Serial jointe au retour montre Malwrath, deux ouvertures de grille d'armes, deux fermetures `exact=yes exactHud=yes exactBottom=yes`, aucune peinture `PLAYERIMPACT` pendant `HUBWGRID FRAME → HUB FRAME`, expiration `PLAYERPAINFX` après reprise du monde, `heap8=109740 largest8=86004`, `HEADROOM_OK`, `shapeData=0x0` et `mediaTexels=0x0`, sortie `RESIDENTRESET empty=1` puis `SYSEXIT MENU-READY`. Validation visuelle déclarée ; aucun panic/WDT montré dans l'extrait, sans présumer un test de longévité complet. **Référence précise :** [`MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md`](MILESTONE_PR260_RENDER_PASSIVE_VIEW_AND_HUB_MODAL_CYD_PASS.md).

**Portée :** `Render_t` natif-only 184→160 B, oracle desktop intact ; collisions entre feedback asynchrone et propriétaire HUB éliminées dans les cinq services de rendu différé ; `EspNativeGameplayActionEngine_present` passe directement au TFT pour le HUB afin de ne jamais dessiner la griffure/impact sur la grille. Aucun nouveau framebuffer, gros buffer, ZIP runtime, mutation joueur ni RNG. [CI push #42436230988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436230988) et [PR #42436234682](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42436234682) **SUCCESS** (98 étapes chacune). Branche synchronisée avec le dernier `main` (#262) avant ce commit de preuve docs-only, puis fusion explicitement demandée.

---

## PR #262 — finition LOAD GAME : PASS visuel utilisateur et fusion demandée (8 novembre 2026)

**Accord explicite de fusion après essai visuel du CYD :** « OK ca me va tu va pouvoir merger. » Ce retour couvre la dernière itération du menu **MENU_MAIN → LOAD GAME** et autorise le merge de [PR #262](https://github.com/Kharn27/DoomRPG-RE/pull/262). **Code fonctionnel gelé : `603de6c884f92c43c36a49050a749751e6972895`**, issu de `main=a6b151709ee3a083d163b231b090779fbf0231f2` après merge #259. La preuve est une **acceptation visuelle déclarée** par le testeur ; **aucun nouveau Serial ni mesure RAM/performance n'est fourni ici**, et le retour n'atteste pas un parcours exhaustif de chaque thème ni tous les slots.

**Présentation finale :** titre non cliquable « LOAD GAME » en peinture de texte 5×9/9 lignes de `EspMainMenuSkin_paintText`, palettes CLASSIC/INFERNO (rose pâle→bronze→rouge)/PHOSPHORE. Suppression sur cet écran seulement des triples hachures de chaque côté du titre, remplacées par un rail horizontal discret y27. La fraction 3×5 `1/2` ou `2/2` est déplacée **sous DOWN**, centrée en x137 à y106..110 : elle ne recouvre ni DOWN (y69..98), ni BACK (x34..111/y102..118). BACK utilise un châssis industriel symétrique 17px et un texte à dégradé 9 lignes ; le rectangle tactile suit exactement x34..111/y102..118. Cinq slots, pagination, flèches, confirmation de LOAD et écran HUB SAVE/LOAD inchangés. Aucun asset, allocation ou second framebuffer ajouté ; backing store PAK et frontières gameplay non touchés.

**Validation :** CI [push #42432149865](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42432149865) et [PR #42432153299](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42432153299) **SUCCESS**, tests hôte de géométrie, pixel rows de gradients, garde mémoire, absence de collision/altération HUB ; firmwares `esp32-cyd` normal, bringup, trace compilés. Après ce PASS visuel, **commits docs-only**, diff et CI finale à vérifier avant fusion expressément autorisée.

---

## PR #259 — touches UP/DOWN industrielles : PASS visuel CYD, fusion autorisée (8 novembre 2026)

**Accord explicite de l'utilisateur :** après essai demandé du firmware normal `esp32-cyd` pour les flèches LOAD GAME, retour **« Impecc, tu vas pouvoir merger »**. Cette acceptation vaut **PASS visuel et autorisation de merge #259**, et ne constitue pas un nouveau log Serial ni une mesure matérielle de RAM/timing. Le précédent PASS « Impec ;) » au SHA `3a664b606053cdc9d03a347f59eff1e09b8672e5` couvre la symétrie des grandes plaques ; la validation des flèches porte sur le **SHA fonctionnel gelé `9c78065fbcfcb1994bce571f3b4181614a28f4b0`**.

La PR unique [#259](https://github.com/Kharn27/DoomRPG-RE/pull/259) a intégré sans altérer les développements de [#256](https://github.com/Kharn27/DoomRPG-RE/pull/256) le `main=ab27bb23d3881bf95e354bef03df55089350f0f7`. Le peintre borné `EspMainMenuSkin_paintNavKey` réutilise `EspMainMenuSkin_paintPlate` pour les touches **UP et DOWN** dans **MENU_MAIN → LOAD GAME** et **HUB → SAVE/LOAD**, avec contours acier, biseaux symétriques et accents CLASSIC/INFERNO/PHOSPHORE, sans modifier leurs rectangles tactiles, le chevron 2 px, la pagination 1–5/6–10 ou le traitement des slots. Les flèches indisponibles gardent une teinte acier atténuée. Aucun nouvel asset, allocation, changement ZIP/runtime PAK, nouveau framebuffer, altération des titres non cliquables ou du remplissage rouge INFERNO.

**Validation avant retour utilisateur :** CI [push #42429844894](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429844894) et [PR #42429849036](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429849036) **SUCCESS**, tests hôte peinture du véritable code (flèches actives/inactives, cadres 39×29/30, 3 thèmes, sentinelles, invalid-input fail-closed), intégration touch, compilation firmware normal/bringup/trace. **Aucune capture Serial nouvelle fournie pour ce jalon :** ne pas en inférer `shapeData/mediaTexels`, RAM, FPS, endurance ou absence de bugs sur parcours non joués. Après accord, derniers commits **docs-only** ; contrôle du diff et CI finale avant fusion expressément demandée.

---

## PR #259 — finition haut/bas des plaques industrielles : PASS visuel utilisateur (8 novembre 2026)

[PR #259](https://github.com/Kharn27/DoomRPG-RE/pull/259), branche unique `agent/esp32-inferno-pale-rose-gradient`, base `main=63ab8f88591050b3e0f3554bf2b740f9f290aea0` (#258 fusionnée). **Code de finition gelé au SHA `3a664b606053cdc9d03a347f59eff1e09b8672e5`**, sur le même HEAD que le dégradé rose pâle INFERNO antérieur. CI [push #42426992143](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42426992143) et [PR #42426996954](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42426996954) : **SUCCESS**, tests hôte et trois firmwares (normal `esp32-cyd`, bringup, trace).

**Cause et correction :** le peintre partagé `EspMainMenuSkin_paintPlate` écrasait les trois dernières rangées de métal par l'ombre sombre alors que les deux rangées supérieures portaient le biseau clair. La distance au bord vertical le plus proche symétrise acier/biseau/gorge ; les deux boulons du bas reçoivent le reflet qui manquait. Les coins, l'ombre latérale droite, les liserés propres à CLASSIC/INFERNO/PHOSPHORE et l'aire centrale restent sous les mêmes limites. Le châssis de LOADING 128×18 conserve son absence de boulons ; la jauge INFERNO reste intégralement rouge ; les glyphes conservent le rose pâle → bronze → rouge.

**Preuve :** tests C de la vraie peinture, miroir pixel à pixel pour six rectangles × trois états × trois thèmes, valeurs RGB565, sentinelles hors rectangle et guards, centre de jauge intact ; autres tests hôte touch, textes et écrans modaux conservés. Après invitation à flasher le firmware normal sur le vrai CYD, retour utilisateur **« Impec ;) »** : **acceptation visuelle de la finition**. **Aucun nouveau log Serial ni capture écran fournis à ce stade** ; ne pas inventer métriques RAM, timings, exactitude pixel photographique, parcours exhaustifs des trois thèmes ou autres validations gameplay.

**Frontière / clôture :** procédure strictement sans assets/heap/second framebuffer ; aucune mutation gameplay, sauvegardes, audio, ZIP runtime ou hiérarchie des écrans. Titres non cliquables YOU DIED / LEVEL UP / MISSION COMPLETE gardés sur leurs pochoirs, hitboxes inchangées. Après le retour, **commits docs-only**, recontrôle CI, PR prête à examiner, **merge `main` réservé à l'utilisateur**.

---
## PR #260-B — retrait de deux compteurs raster : PASS matériel ciblé CYD (8 novembre 2026)

Code testé `b323fee6213f7195370a66bd68ebbd591df0e593` sur [PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260), CI [#42430844225](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42430844225) **SUCCESS** (hôte et firmwares normal/bringup/trace, 97 étapes). `Render_t::lineRasterCount/nodeRasterCount` retirés de l'ESP32 et des 3 snapshots de rendu, conservés desktop/oracle : **176 → 168 octets**, `[RENDERCORE] SETUP ...160x80@0,20` inchangé. Log `device-monitor-261108-014743.log` (1765 lignes) : START→Entrance première frame **`71ca7465`**, portes, dialogues, loot, HUB/EXIT ; LOAD V11 slot04 → Entrance, trois ripostes Malwrath avec `FIRST-PRESENT/EXPIRE` et trois attaques du joueur jusqu'à mort du monstre, deux `HUB CLOSE exactHud=yes exactBottom=yes`, deux `RESIDENTRESET empty=1`, deux retours menu `6221bb63`. `shapeData=mediaTexels=NULL`, PSRAM=0, heap8 gameplay ~109736–109780 B, largest8=86004, deux `HEADROOM_OK` ; aucun panic/WDT/FAILED observé. **PASS fonctionnel ciblé**, pas preuve pixel-perfect ni A/B mémoire. [Rapport #260-B](MILESTONE_PR260_RENDER_RASTER_COUNTERS_CYD_PASS.md). L'utilisateur demande de poursuivre sur **la même branche**, avec jalon et validation suivants indépendants ; pas de merge agent.

---

## PR #260 — retrait des coordonnées de viewport desktop : PASS fonctionnel CYD ciblé (8 novembre 2026)

[PR #260](https://github.com/Kharn27/DoomRPG-RE/pull/260), branche `agent/esp32-render-retire-desktop-screen-origin` depuis `main=ab27bb23d3881bf95e354bef03df55089350f0f7`. Code testé dans le contexte PR : **`995ff6aead71dbf9fd441494e37fbe1c9c591675`** ; CI complète [#42429005622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42429005622) **SUCCESS** (tests hôtes et trois firmwares). Sur ESP32, `Render_t::screenX/Y` sont retirés, desktop/oracle préservés, origine framebuffer confiée à `SDL_Rect` (setup) et `DOOMRPG_VIEWPORT_X/Y` (rendu). **Render_t 184 → 176 octets**, `[RENDERCORE] SETUP ... view=160x80@0,20`, test setup FNV `14bba767`.

Log matériel `device-monitor-261108-012736.log` (1 447 lignes) : START neuf → intro/Entrance, déplacements/portes/dialogues/HUB/EXIT ; LOAD V11 slot04 → Entrance, Malwrath projectiles/retaliations/impacts/combat jusqu'au décès du monstre, second EXIT. Deux `ENGINESESSION READY`, deux `RESIDENTRESET empty=1`, deux `SYSEXIT MENU-READY`; première frame `71ca7465` (égale témoin PR #255), menu `13074b1a`. `PSRAM=0`, `shapeData/mediaTexels=0x0` aux frontières, heap8 de jeu ~109 732–109 776 B, largest8 86 004 B, deux `HEADROOM_OK`, pas de panic/WDT/FAILED constatés. **PASS fonctionnel matériel ciblé, pas preuve pixel-perfect ou comparaison A/B** ; le log ne contient pas de SHA firmware autonome. Après l'essai, **commits docs-only**, aucune mutation code et aucun merge automatique. Rapport : [MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md](MILESTONE_PR260_RENDER_VIEWPORT_ORIGIN_CYD_PASS.md).

---

## PR #256 — clôture du jalon d'impacts joueur natifs (8 novembre 2026)

**Accord utilisateur pour fusion** après essai visuel sur le vrai CYD : « Ca marche bien » puis « OK bon on va pouvoir merger je pense .. on rectifiera quand je testerai d'autre niveau ». Candidate code : `2cc11cfe50eeedc95aef81164f06eb1051e6a13c`, CI [#42421101696](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42421101696) **SUCCESS** (hôte + firmwares normal/bringup/trace). Base `main=63ab8f88591050b3e0f3554bf2b740f9f290aea0`, branche 0 commit de retard avant clôture. Le témoignage couvre le bon fonctionnement visuel global du compositeur d'impact et le rendu additif Malwrath ; **pas de nouveau log Serial exhaustif sur le dernier SHA**, ni de validation de tous les monstres, ni de fidélité parfaite au J2ME.

**Limitations acceptées, à corriger ultérieurement** : les impacts 180–190 du desktop sont des **sprites temporaires spatiaux** `Game_gsprite_allocAnim(...,sprite->x,sprite->y)`; notre peinture centrée dans le viewport est une **amélioration de présentation native**, non une restitution pixel-perfect du placement monde original. Le Malwrath (`subtype=6`, arme 15, sprite 184, `renderMode=7`) reçoit chez nous un impact central que l'utilisateur n'observe pas toujours sur vidéo d'origine. Les chiens/cérbères peuvent montrer une morsure évoquant Pinky plutôt que la griffure attendue. Ne PAS échanger arbitrairement les bitshapes : la table `monsterAttacks` originale donne `subtype=1 : {12,13}`, tandis que `subtype=5 : {13,12}`; les effets originaux sont associés à `weapon=12 -> 188`, `weapon=13 -> 189`, `weapon=14 -> 190` (cas `weapon=12 && subtype=8 -> 190`). Vérifier sur nouveaux niveaux le triplet `subtype/alt/weapon`, le contenu des bitshapes et distinguer `original-world` de `enhanced-center` avant toute modification.

**Frontière** : un seul compositeur DAMAGE, première présentation LCD physique pour contour rouge/provenance/visage/arme/impact, lease 500 ms, frames 150 ms sur shake/redraw existant. `shapeData==NULL`, `mediaTexels==NULL`, PAK natif, aucune nouvelle boucle FPS ni mutation du RNG de combat. **Le prochain jalon de désengagement desktop doit repartir du SHA de `main` après fusion, sur une nouvelle branche `agent/*`.**

## PR #256 — effets de blessure natifs : PASS visuel ciblé vrai CYD (7 novembre 2026)

**Code gelé/testé** : `c44dac3e4d0bf5bc69929a4741314b6dead7bbae` sur `agent/esp32-desktop-player-pain-visual-parity`, PR [#256](https://github.com/Kharn27/DoomRPG-RE/pull/256), base synchronisée avec `main=63ab8f88591050b3e0f3554bf2b740f9f290aea0` (#258 incluse). [CI hôte + firmwares normal/bringup/trace : SUCCESS #42388050871](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42388050871). **Preuve matérielle** : `device-monitor-261107-182517.log` (623 lignes), flash normal `esp32-cyd` sur classic CYD, retour utilisateur : « AH oui j'en ai pris plein la gueule et ca se voyait sur mon visage !!! Niquel ».

**Régression et correctif éprouvé** : avant le patch, `EspNativePlayerPainVisual_stage()` commençait le délai de 500 ms avant la fin de l'animation/riposte du monstre ; l'ancien `[VIEWFLASH]` survivait sur un chronomètre indépendant mais la nouvelle face `l.bmp`, la teinte d'arme, la flèche `n.bmp` et le tremblement pouvaient déjà avoir expiré. Le lease `PAIN_STAGED → PAIN_COMMITTED → PAIN_VISIBLE` démarre désormais **uniquement à la première présentation physique LCD réussie après la barrière des animations**, pas lors de `stage` ou `commit`. Régression hôte : attente cachée de 784 ms / 6 s et vrai compositeur d'action avec 818 ms de tail, puis durée affichée exacte de 499/500 ms. Ni second framebuffer, ni mutation RNG gameplay.

**Observations réelles** : LOAD V11 slot04 → Entrance, Malwrath sprite322/subtype6, **3 `[MONSTERRETAL] COMMIT` non létaux** (dont `crit=1` au deuxième), trois `[PLAYERPAINFX] FIRST-PRESENT` probes 1/2/3 avec respectivement `hiddenMs=200/203/202`, `visibleWindowMs=500`, `side=1`, `dogBlood=0`. Trois `[PLAYERPAINFX] EXPIRE` restaurent face normale et arme après rendu ; trois `[VIEWFLASH] PAINT` rouges et expirations correspondantes ; points de vie `34→27→14→7`, armure `23→16→3→0` ; un son `5081` par commit est publié en **intention backend silencieux**. La riposte Malwrath 3 tirs et les projectiles 204 atteignent `COMPLETE` avant les commits ; l'utilisateur rapporte explicitement la visibilité retrouvée du **visage blessé**. La capture voit aussi 3 `[HITFX] ARM/PAINT/EXPIRE` sur les tirs du joueur contre ce monstre, et sa mort `hp=4→0` avec drop natif et cadavre non-gib. Aucun rollback, panic, WDT ou redémarrage anormal constaté. `[ALIVE]` en gameplay stable : `heap8=109772`, `largest8=86004` ; réserve `HEADROOM_OK`, `PSRAM=0`, `shapeData=0x0`, `mediaTexels=0x0` journalisés à l'entrée de session.

**Portée strictement limitée** : PASS matériel du **visage blessé et de sa fenêtre visible de 500 ms**, ainsi que du parcours Malwrath, effets existants, et retour à l'état normal. Pas de mesure optique individuelle du shake, de la teinte RGB565 ni de la flèche (la trace ne photographie pas l'écran) ; le témoignage visuel porte explicitement sur la face. **Pas de familiar absorption/mort : aucun `[DOGDEATH]` ni `dogBlood=1`** ; les sprites cadavres 20/21/22 et leur persistence V11 restent preuves hôte uniquement. **Pas de mort gib** : `[GIBFX] READY` seulement ; le corps de ce Malwrath est `corpse2` sans gib. Pas d'A/B de fluidité, autres armes/monstres, sauvegarde après cadavre, ni son audible. Ne pas transformer le PASS ciblé en parité universelle. **Après ce test : commits docs-only ; jamais de merge automatique dans `main`.**

---

## PR #257 — baseline HUD canonique : PASS ciblé sur vrai CYD (7 novembre 2026)

[PR #257](https://github.com/Kharn27/DoomRPG-RE/pull/257) créée depuis `main=70da56596a3828545b30da497b10754b606e05fc` (fusion #253). **Code gelé/testé : `c0ef902fbe774b96a5cccab92114325a27669087`** ; [CI push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42363410335) et [CI PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42363456856), hôte et les 3 firmwares, dont normal `esp32-cyd`. Le code `esp_native_gameplay_hub.c` prime le HUD depuis le PlayerState **avant** `menuOverlayCapture()` et ne relâche **aucun** garde d'exactitude ; régression hôte des vraies fonctions avec HUD périmé/canonique et chemins fail-closed.

**Test matériel :** extrait de Serial fourni le 7 novembre 2026, `[HUBHUD] BASELINE-PRIME` affichant notamment `096d67e1→7476e485`, `90427115→911a0d6d` et `83af7893→69343d07`. Les **cinq `[HUB] CLOSE n=2..6` ont `exactBottom=yes`** et `menuUnderlayRestore=exact`, avec `exactHud=yes` pour les deux fermetures navigatoires sans mutation (`n=3,n=5`) et `topbar-pending` normal pour armes/medkit (`n=2,n=4,n=6`). Aucune `HUB-RECOVER status=NOT_READY` dans la capture ; reprises `HUB-CLOSE`, WEAPONS 1→3 et 3→0, medkit HP 30→34, déplacement et porte après fermeture. Plusieurs `[ALIVE]` identiques `heap=176520 heap8=111276 largest8=86004`. Le log fourni ne couvre pas tous les BSP ni les pixels physiques TFT ; `shapeData/mediaTexels` n'y sont pas journalisés. Pas de comparaison A/B de latence : le prime coûte un repaint HUD à l'ouverture (72 reads / 8072 B dans cet extrait).

**Conséquence :** la dette historique HUD #253 est **corrigée et matériellement validée pour ces parcours #257**, sans réécrire la preuve initiale #253. Des diagnostics `BOUNDARY-INLINE` préexistants restent visibles, hors périmètre et sans causalité établie. PASS matériel ciblé, code gelé, **commits post-test docs-only**, puis CI documentaire/Ready for review ; **merge uniquement par l'utilisateur**. Rapport : [MILESTONE_PR257_HUB_HUD_EXACT_BASELINE_CYD_PASS.md](MILESTONE_PR257_HUB_HUD_EXACT_BASELINE_CYD_PASS.md).

---

## PR #253 — PASS matériel fonctionnel ciblé, préparation du merge utilisateur (7 novembre 2026)

[PR #253](https://github.com/Kharn27/DoomRPG-RE/pull/253), branche `agent/esp32-death-menu-industrial-actions` sur `main=67494a4f7b99f04ddd0bbec657ffb685e3c0205e` (PR #255 incluse). **Code gelé et testé sur vrai CYD normal : `712348dbced422cbf2497e45876f7db8ee6e89f1`.** [CI push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42315451726) et [CI PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42315456256). Preuve : `device-monitor-261107-010724.log` (2 593 lignes), retour utilisateur « ça marche niquel on va pouvoir merger ».

- **Validation observée :** OPTIONS → VIDEO → THÈME (config V3 SD 12 B, changements `1→2→0`, double tap/retour automatique) ; LOAD V11 slot04, Malwrath et coups reçus, PLAYERDEATH → menu de mort → **RETRY** réinitialisant Entrance depuis PAK sans écriture SAV ; fresh gameplay/dialogues/portes/pickups ; topbar du HUB (INV/STAT/SYS) et consommation d'items ; LOAD slot06 via SYSTEM ; sortie Entrance→Junction avec statistiques, ACK et session cible. `HEADROOM_OK`, heap8 ~111 276 B en LOAD Entrance, ~112 100 B en RETRY fresh, ~120 900 B à Junction, largest8=86 004 B en jeu, Render_t=184 B, PAK241, PSRAM0, `shapeData/mediaTexels=NULL`. Aucune panic/WDT dans le log.
- **Réserve à ne pas effacer :** deux `[HUB] CLOSE` renvoient `exactHud=NO exactBottom=NO` puis `HUB-RECOVER status=NOT_READY`. La récupération world fonctionne et la session reste jouable, **mais le contrat HUD pixel-exact échoue sur ces fermetures**. Signaler/suivre séparément, ne jamais présenter comme un PASS strict. Les autres fermetures peuvent être exactes ou `topbar-pending` après mutation.
- **Hors preuve de cette capture :** routes **LOAD/JUNCTION/MAIN depuis le menu de mort**, persistance du thème après nouveau reboot et présentation LOADING sous PHOSPHORE (la sélection revient à CLASSIC avant LOAD), tous les BSP, audio. Ne pas les confondre avec LOAD normal, CHANGEMAP de niveau ou tests hôte.
- Après accord utilisateur, **clôture documentation seulement**, CI finale et sortie de Draft ; aucune modification de code et **aucun merge main par l'agent**.

Rapport détaillé : [MILESTONE_PR253_DEATH_MENU_THEMES_HUB_CYD_PASS.md](MILESTONE_PR253_DEATH_MENU_THEMES_HUB_CYD_PASS.md).

---

### Historique : premier PASS visuel #253 (5 novembre 2026)

## PR #253 — écran de mort industriel : PASS visuel ciblé, routes non validées (5 novembre 2026)

**Branche unique** `agent/esp32-death-menu-industrial-actions`, [PR #253](https://github.com/Kharn27/DoomRPG-RE/pull/253) empilée sur [#251](https://github.com/Kharn27/DoomRPG-RE/pull/251) encore ouverte. **Code visible testé** au SHA `5e695b8ed0946bea0876919196d697cfb5b208a7`. Tests hôte et firmwares normal/bringup/trace : [CI push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42102571837), [CI PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42102585194). Après la première version, l'utilisateur a noté que le titre ressemblait trop à un bouton ; la version testée remplace le cinquième faux bouton par une **signalétique de danger fixe**, sans châssis cliquable, avec titre rouge, sous-titre ambre, hachures et rails industriels. Retour réel classic CYD : **« je prends, on va pouvoir merger »**. **PASS visuel seulement**, sans nouveau log Serial ni mesure mémoire matérielle.

**Log complémentaire vrai CYD, firmware normal au SHA visuel `5e695b8` :** `device-monitor-261106-000342.log` (2 147 lignes, environ 231 s). START neuf → Entrance, sortie HUB vers menu principal (`[SYSEXIT] MENU-READY`), LOAD explicite slot06 V11 → Entrance, CHANGEMAP Entrance→Junction avec `[LEVELSTATS] PRESENT` puis `STATS-ACK`, CHANGEMAP direct Junction→`/level01.bsp` (mapId=2) sans bilan, EXIT HUB → menu. Quatre `[ENGINESESSION] READY`, quatre captures `[DEATHROUTE] ENTRY` (cartes 1,1,9,2), quatre `[RESIDENTRESET] ... empty=1`, `HEADROOM_OK` sur toutes les sessions ; en jeu, heap8 observé jusqu'à 107892 B, largest8=86004 B ; après EXIT final, heap8=157404 B, largest8=110580 B. `shapeData/mediaTexels=0x0` maintenus ; aucun reset/panic/WDT observé. **Aucun `[PLAYERDEATH]`, `[DEATHMENU]` ni dispatch RETRY/JUNCTION/LOAD-death/MAIN-death dans cette capture.** Le log étaye la stabilité générale du firmware qui contient l'UI de mort, **pas** la validation matérielle du menu de mort ou de ses actions. La capture visuelle du bandeau est rapportée séparément par l'utilisateur.

**Non démontré par ce retour** : fonctionnement réel des quatre dispatchs, sélection et restauration LOAD, teardown MAIN, reprise RETRY et JUNCTION, restauration fidèle avant entrée de secteur ou rollback après bascule destructive. La PR conserve un snapshot joueur RAM de début de session, non une sauvegarde historique exacte d'avant transition ; le BSP est reconstruit depuis `DoomRPG-ESP32.pak`. L'utilisateur a expressément testé le **design**, pas validé les routes matérielles. **PR #253 maintenue en Draft / pas encore merge-ready intégralement**. Ne pas merger automatiquement ; merge de #251 indépendant à la charge de l'utilisateur. Prévoir test fonctionnel ciblé ou séparation des changements UI avant merge de #253.

---

## PR #251 — présentation LOADING industrielle : PASS visuel CYD, merge-ready (5 novembre 2026)

[PR #251](https://github.com/Kharn27/DoomRPG-RE/pull/251), branche unique `agent/esp32-industrial-loading-card`. Code fonctionnel gelé au commit initial `08980f1d900e5fddfa4408ca2fd9c13ecb910a91`, **rebasé sans changement du peintre LOADING** au SHA `36eb77cb05a87f03768bcd64db0742ff3f974be8` sur le `main` plus récent incluant #249. Les quatre boutons industriels MENU_MAIN, le cadre `LOADING` et la barre partagent un peintre natif borné `EspMainMenuSkin_paintPlate`, sans assets ni état supplémentaires. Plaque du titre 128×44 (x=16..143/y=26..69), barre 128×18 (x=16..143/y=82..99), piste 120×6 (x=20..139/y=88..93), remplissage ambre/cuivre. **L'ancienne marge noire de 6px de chaque côté est supprimée**, cause exacte des blocs noirs montrés par photographie du vrai CYD ; la couleur des coutures latérales est revenue au cuivre d'origine.

**Preuve :** retour utilisateur après correctif « Ok pour moi on peut merger je pense » : **PASS visuel ciblé** du rendu de la jauge et approbation du merge. CI du commit fonctionnel initial [push 41935248998](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41935248998) et [PR 41935257588](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41935257588) **SUCCESS** (tests hôte, firmwares normal/bringup/trace) ; CI du rebase puis documentation à contrôler séparément. **Aucun log Serial fourni pour ce dernier essai : pas de nouveau résultat RAM, timing, gameplay ni fingerprint matériel revendiqué.** Source PAK, STARFIELD `c.bmp`, progression, framebuffer 160×120, touch, orientation, save et invariants `shapeData/mediaTexels=NULL` inchangés. **Après PASS, seuls des changements de documentation sont autorisés ; merge effectué par l'utilisateur, pas par l'agent.**

---

## PR #249 — sortie de niveau CHANGEMAP / bilan de mission : PASS matériel ciblé, merge-ready (4 novembre 2026)

**Branche unique** `agent/esp32-level-exit-completion-commit`, [PR #249](https://github.com/Kharn27/DoomRPG-RE/pull/249), rebasée sur vrai `main=c7921728439762ab0506344d90358063e24eb4e6` incluant #250. **Code et tests gelés** au SHA `140ea3f1e319d005f251524f90e310f23579aa06`. CI code [push #41928613987](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41928613987) et [PR #41928624314](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41928624314) **SUCCESS** (tests hôte, `esp32-cyd` normal/bringup/trace, contrôle ELF des mesures TRACE-only). Les précédents candidats avaient exposé un écran MISSION COMPLETE mélangé à l'ancien niveau ; le dernier code ajoute un present gate `WAIT_STATS` plein écran et suspend le service gameplay source jusqu'à l'ACK. Il ne modifie ni rasterisation des sprites, ni la cadence des actions, ni le format V11.

**Preuve vrai classic CYD, firmware normal** : `device-monitor-261104-235317.log` (417 lignes), chargement du **slot06 V11** vers Entrance (ce log ne teste pas un nouveau START), quelques mouvements puis SELECT sur sortie événement 1 / porte 459. `SAVEGAME(27) -> CHANGEMAP(2)` vers `/junction.bsp`, `WAIT_DOOR`, `DOOR-COMPLETE`, **un seul** `[LEVELSTATS] PRESENT frame=d8b6a110` (`secrets=6/6 monsters=30/30`, temps/moves/XP de provenance full-level), `STATS-PRESENTATION`, puis `STATS-ACK` après interaction utilisateur. L'écran reste propriétaire de la présentation pendant l'attente ; la trace ne contient **aucun nouveau rendu monde** entre PRESENT et ACK, malgré les messages finaux de DOOR-BATCH/SELECT. Le log Serial ne capture pas les pixels physiques ni la durée exacte d'affichage ; l'utilisateur, après ce test, estime explicitement « On devrait pouvoir merger » sans signaler de nouveau glitch. **Validation visuelle acceptée par retour utilisateur, pas par fingerprint seul.**

La suite confirme `SPAWN-PREFLIGHT targetMap=9 tile=943` **avant teardown**, `MAPFLASH READY` vérifié, `COMMIT sourceMap=1 targetMap=9 gameplayLoadMapId=2 arena=8867`, `SPAWN tile=943 pos=992,1888 angle=64`, puis **exactement un** `[LEVELCOMPLETION] MARK bit=00000001 knownMask=0001` **après COMMIT**, `LEVEL-EXIT commit=applied checkpoint=V11-native`, `SESSION configured=yes`, et `ENGINESESSION READY map=9`. Aucune panne, panique ou WDT observée dans cette capture. `shapeData=0x0 mediaTexels=0x0`, PSRAM 0, PAK 241, map Entrance `14095 B / c3882516`, Junction `8867 B / bc432a0f`, `HEADROOM_OK`. Junction stable en fin de log : `heap8=121736`, `largest8=86004`. Aucun `SPRITEORDER/SPRITEPHASE/SPRITEFLASH` dans le normal : les 16 premières mesures de profiling ne sont compilées qu'en niveau TRACE (bringup et trace). **Ne pas attribuer sans A/B mesuré un gain de latence causal à cette suppression.**

**Frontière / réserves** : uniquement ce chemin Entrance→Junction et restauration slot06 observés. Ce log ne démontre pas persistance après nouvelle SAVE/LOAD de Junction, sortie de Junction vers tous les secteurs, inventaire réel des 13 BSP, nouveau START, retour orientation INVERSE, Malwrath slot04, audio, endurance, ni récupération après échec post-COMMIT (qui demeure fail-closed). La source `/DoomRPG-ESP32.pak` reste le backing store natif ; pas de ZIP runtime, pas de gros `shapeData/mediaTexels`. Les événements non éligibles restent fail-closed. **PASS matériel ciblé, code gelé ; commits post-test exclusivement documentaires, CI de clôture puis PR Ready for review. Merge par l'utilisateur uniquement.**

---

## PR #248 — orientation TFT native et tactile INVERSE : PASS vrai classic CYD (3 novembre 2026)

**Unique** [PR #248](https://github.com/Kharn27/DoomRPG-RE/pull/248) / branche `agent/esp32-native-display-orientation` depuis vrai main après merge #246 `653cae0695bc0a9cabd6fa12cfa31cfde0147764`. **Code + tests gelés au SHA `c2e4340acc5fd6aed071afe66dab835595beddf3`**. Firmware normal `esp32-cyd` réellement testé : utilisateur « Les commandes répondent toujours et au bon endroit », persistance après reboot confirmée et verdict final **« Pour moi c'est ok »**. CI de ce code : [push #41545911114](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545911114) / [PR #41545920057](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545920057) **SUCCESS 78/78 chacune**, incluant hôtes et trois builds normal/bringup/trace.

Frontière : `PlatformVideo` seul propriétaire de `TFT_eSPI::setRotation(1/3)` et du profil ILI9341 ; `PlatformInput` calibre les XPT2046 puis inverse **une seule fois** `319-x/239-y` en INVERSE, aucune modification logique 160×120. Options réaffecte INPUT → ORIENTATION (**BACK / NORMAL / INVERSE**) et reprend le rail Doom tactile ; luminosité continue de fonctionner. Config SD `DRCF` **v2 12 B** (octet6 orientation, FNV) à validation stricte, v1 chargé en NORMAL avec luminosité conservée, sauvegarde `tmp/backup/readback`, SD d'abord puis rotation, rollback en cas d'erreur. Zéro second framebuffer (toujours **38 400 B**), ZIP runtime, cache map-wide ou modification gameplay/RNG/SAVE V11.

Log reboot : `[ORIENTATION] SET NORMAL->INVERSE rotation=3 physical=320x240 framebuffer=untouched gamma=preserved` puis `[NATIVECONFIG] LOAD source=primary result=valid version=2 bytes=12 brightness=100 orientation=INVERSE ... write=no`. **START/EXIT**, déplacements/rotations/strafe, dialogues, portes, HUD/HUB, pickups et **caisse piégée déclenchée** ; **LOAD slot04 V11/EXIT** exact (monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, Malwrath322, drop, secret+5XP). Deux `RESIDENTRESET released=18008 empty=1`, deux menus `0f2c9fc3`, deux `HEADROOM_OK`. Boot `Render=1228`, `CORE used=2196`, PSRAM0, PAK241 ; heap8 START prime **112784** / LOAD prime **112172**, largest8 **86004** ; `shapeData/mediaTexels=NULL`.

**PASS ciblé**, pas une preuve CYD distincte du retour vers NORMAL, de migration depuis vraie ancienne cfg v1 ni de toutes cartes ; tests hôte couvrent ces chemins et la corruption/rollback. Diagnostics projectile x=0x40000000 et BOUNDARY-INLINE préexistants, audio deferred. **Post-test documentation seulement**, recontrôler CI et diff docs-only puis rendre #248 Ready for review, **merge utilisateur exclusivement**. Rapport : [MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md](MILESTONE_PR248_NATIVE_DISPLAY_ORIENTATION.md).

---

## PR #246 — A/B/C PASS matériel, merge-ready (3 novembre 2026)

**PR unique #246**, branche `agent/esp32-render-retire-legacy-map-header`, base `main=3142432f5b6870c5a8579a5cd293f82e39f0fa8f`. A et B PASS déjà documentés ; **C PASS sur vrai classic CYD avec firmware normal esp32-cyd** après code C gelé au SHA `7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b`, suivi uniquement de préparation documentaire `31503d6047f9b31ab1e381af29e2a84728c3a86d`. Retour utilisateur : « Toujours impeccable !!! on va pouvoir merger si c'est ok pour toi ». Le nouveau log Serial complet contient START puis LOAD slot04, chacun terminé par EXIT propre. Aucun autre jalon code, aucune nouvelle branche, aucun merge dans main.

**Mesures C** : Render_t=**1228 B** / Game=0 / Canvas=44 / total structs=2032 B ; CORE used=**2196 B** (−12 B vs B). Heap8 réel menu/START prime/LOAD prime/EXIT **153264/112984/112172/158108 B** (**+24 B** vs B), largest8 gameplay/menu **86004/110580 B**, 2x HEADROOM_OK, 0 PSRAM, PAK 241, shapeData/mediaTexels toujours NULL. La RAM libre progresse, sans attribution causale à une vitesse de jeu. FIRST_FRAME **71ca7465**, arène native **14095 B / c3882516**, mappings 152/252.

START : Intro/Entrance, caisses, pickups/flash blanc, dialogues 88/89/**84**/79 et continuations opcode19, porte275 ouverture/fermeture différée, CROSS, récupération Fire Ext + aide, HUB puis EXIT. LOAD slot04 V11 : monstres/topologie/positions/activation restaurés exactement **beaeaccc/50e16fe3/e2a9d90a/df419482** ; porte113 ; Malwrath sprite322 HP11→7→3→0, **3 ripostes triples projectile204 drainées avant chaque commit de dégâts**, overlays rouge/blanc ; **drop monster=none dans ce tirage RNG** (ne pas inventer de medkit), secret +5XP ; HUB puis EXIT.

**2× RESIDENTRESET released=18008 empty=1**, **2× SYSEXIT MENU-READY frame=0f2c9fc3** sans saveWrite ; aucun panic/WDT vu. Diagnostics BOUNDARY-INLINE et x décallé projectile204 déjà connus hors périmètre. Audio backend silent, SAVE neuf, endurance, toutes cartes et automap ouverte non évalués ; pas de benchmark A/B causal. CI pour SHA testé **push #41540821024 et PR #41540830861 SUCCESS 78/78**. Après ce test : **documenter uniquement**, recontrôler CI et diff docs-only, déclarer #246 ready for review et **laisser le merge à l'utilisateur**. Rapport [MILESTONE_POST245_RENDER_RASTER_RESIDUE.md](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md).

---
## PR #246C — résidus desktop raster hors Render_t natif (candidat CI, 2 novembre 2026)

**On reste sur la même PR #246** / branche \`agent/esp32-render-retire-legacy-map-header\`, base main \`3142432f5b6870c5a8579a5cd293f82e39f0fa8f\` ; A et B ont déjà **PASS matériel** sur classic CYD normal. **B gelé** au code et aux tests du HEAD \`a4dd92552eee3121ab6c8d4277fc89e581fa3dfb\`, fermeture PASS docs-only \`c988ff2e0d4d90330a8435d0c7a9f11597ed644e\`.

**C logiciel candidat** : code \`272b6c0bb2f764b0938395250dbe865a94f7d730\`, corrections **tests/layout uniquement** \`09631ff87a2a07a28808c9194292e7550c295bf0\` et \`7710aefc6e5dfdcdcf939216c8a9930cb9f2b47b\`. Retire des profils ESP32 normaux/bringup/trace quatre champs desktop \`Render_t::{floorTex,ceilingTex,damageBlend,animFrameTime}\`, conservés dans \`src/Render.c\` et le layout desktop ; le constructeur natif ne remet plus à zéro trois valeurs inutiles. Lecture BSP native, planes, animations, feedback, palette, renderer sprite CROSS, gameplay, RNG, UI, PAK, save, framebuffer, timing et caches **inchangés**. Les membres \`spanMode\`, \`numLines\`, \`skipCull\`, statistiques, clipping, caméra et \`sinTable\` restent vivants. \`_Static_assert(sizeof(Render_t)==1228U)\` (−12 B vs B) **compilé, pas encore mesuré sur hardware** ; CORE used attendu **2196 B**, mémoire réelle non prédite.

CI C [push #41540422502](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41540422502) **SUCCESS 78/78** (hôtes + esp32-cyd/bringup/trace), CI PR/finale après documentation à contrôler. **La PR #246 reste Draft jusqu'au PASS C matériel**, aucune deuxième branche ni fusion. Contrat et tests : [MILESTONE_POST245_RENDER_RASTER_RESIDUE.md](MILESTONE_POST245_RENDER_RASTER_RESIDUE.md).

---

## PR #246B — PASS matériel sur classic CYD, continuité sur même PR (2 novembre 2026)

**Code B validé sur le CYD normal** : source a6d3b621abc61022f70827fca7c5795362c64529, corrections de tests d9719e4db855ab554f232797cbf81d14e281aeae + 8a3683b96fb798d2cd7afa1c857c910171d2a58f, HEAD pré-test a4dd92552eee3121ab6c8d4277fc89e581fa3dfb (code identique, documentation préparatoire). CI du dernier HEAD **push #41528336540 / PR #41528344232 SUCCESS 78/78** ; log Serial complet utilisateur dans la conversation du 2 novembre : « Visuellement RAS, on continue sur cette branche ! ». **B PASS ciblé matériel**, code B gelé ; la présente entrée est une clôture documentaire avant le jalon suivant sur **la même PR #246**.

Boot **Render_t=1240 B / Game=0 / Canvas=44 / Total=2044**, CORE used **2208 B** : −16 B de structure vs A. Heap8 réel B menu/START prime/LOAD prime/EXIT **153240/112960/112148/158084 B** (+4 B vs A : taille d'alloc arrondie), largest8 gameplay/menu **86004/110580**. PSRAM=0, PAK=241, mapping=152/252, \`shapeData/mediaTexels=NULL\`, 2x HEADROOM_OK. BSP immutable \`14095/c3882516\`, FIRST_FRAME \`71ca7465\`, images/PACK stables.

START Intro/Entrance, caisses/pickups, dialogues 88/89/79 + reprise opcode19, porte275 + fermeture différée, CROSS, HUB/EXIT. LOAD slot04 V11 : état exact monstres/topologie/positions/activation **beaeaccc/50e16fe3/e2a9d90a/df419482**, porte113, Malwrath322 HP11→7→3→0, **trois** ripostes triples projectile204 terminées avant commit, drop medkit/pickup, secret +5XP, HUB/EXIT. **Deux** RESIDENTRESET released=18008 empty=1, **deux** menus FNV 0f2c9fc3, saveWrite=no, aucun panic/WDT observé. RNG startup/monstre varie entre démarrages, sans preuve de régression : le mécanisme natif continue de rapporter ses rollbacks et la restauration exacte. Les diagnostics BOUNDARY-INLINE / x projectile préexistaient. Pas de test audio/SAVE neuf/toutes cartes/endurance ; appréciation visuelle positive seulement, aucun gain de vitesse causal revendiqué.

Rapport : [MILESTONE_POST245_RENDER_BSP_COUNTERS.md](MILESTONE_POST245_RENDER_BSP_COUNTERS.md). **PR #246 maintenue Draft pour le jalon C demandé par l'utilisateur, aucune autre PR ni merge.**

---

## PR #246A — PASS CYD, suivi de #246B sur la même branche (2 novembre 2026)

**Une seule PR #246** : agent/esp32-render-retire-legacy-map-header, fondée sur main SHA 3142432f5b6870c5a8579a5cd293f82e39f0fa8f. Code A 23f57b9758c47990abc1b5df4347ccc6ba0d7daa ; CI A [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41492050151) et [PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41492107380) SUCCESS. Log réel classic CYD normal fourni dans la conversation ; ressenti positif : « Plus on en retire plus ça marche bien !!! ». **A PASS ciblé** : Render=1256, CORE used=2224 B, heap8 menu/START prime/LOAD prime/EXIT **153236/112956/112144/158080 B** (+40 vs #245B), largest8 gameplay/menu **86004/110580**, 0 PSRAM, shapeData/mediaTexels NULL, PAK241, arena 14095/c3882516, FIRST_FRAME 71ca7465, deux HEADROOM_OK.

START Intro/Entrance : caisses, pickups, dialogues 88/89/79 avec reprise opcode19, portes et CROSS, HUB/EXIT. LOAD slot04 V11 : FNV monstres/topologie/positions/activation **beaeaccc/50e16fe3/e2a9d90a/df419482**, Malwrath sprite322 HP11→7→3→0, **deux** ripostes triples projectile204 drainées avant dégâts, drop/pickup, secret+5XP/EXIT. Deux RESIDENTRESET released=18008 empty=1, deux menus 0f2c9fc3, pas de WDT/panic constaté. Audio, SAVE neuf, toutes cartes et endurance non prouvés.

**B candidat, pas encore testé hardware** : toujours PR #246, source a6d3b621abc61022f70827fca7c5795362c64529, tests hôte actualisés d9719e4db855ab554f232797cbf81d14e281aeae et 8a3683b96fb798d2cd7afa1c857c910171d2a58f. Les quatre comptes Render_t nodesLength/linesLength/numMapSprites/mapStringCount restent desktop/bringup seulement ; ESP32 normal/trace ne les porte plus. **Render_t=1240 B et CORE used=2208 B attendus, non mesurés.** CI B + reflash normal + log B et ressenti obligatoires. PR **Draft**, pas de merge. Détails : [MILESTONE_POST245_RENDER_BSP_COUNTERS.md](MILESTONE_POST245_RENDER_BSP_COUNTERS.md).

---

## Post-#245 — retrait de la copie desktop d'en-tête BSP dans Render_t (candidat, 2 novembre 2026)

Merge #245 vérifié : **main exact `3142432f5b6870c5a8579a5cd293f82e39f0fa8f`** ; nouvelle et unique branche `agent/esp32-render-retire-legacy-map-header` ; code candidat `23f57b9758c47990abc1b5df4347ccc6ba0d7daa`. `Render_t::{mapName[16],mapNameID,loadMapID,introColor,mapSpawnIndex,mapSpawnDir,mapCameraSpawnIndex}` devient desktop/bringup-only. Le reader BSP, la session native et les données de spawn possèdent déjà ces métadonnées ; **aucun changement BSP runtime, gameplay, sprite/CROSS, preview, présentation, RNG, save ou PAK**. `EspNativeEngineRoot_initRender` ne peut plus écrire le slot `mapCameraSpawnIndex` retiré. Garde C ABI et tests hôte renouvelés. **Attendu, non encore mesuré sur CYD : Render_t 1296→1256 B (−40 B) et CORE used 2264→2224 B** ; baseline #245B normal menu/START prime/LOAD prime/EXIT `153196/112916/112104/158040` heap8, largest8 jeu/menu `86004/110580`. Source de vérité `ESP32/MILESTONE_POST245_RENDER_MAP_HEADER.md`. CI + test utilisateur firmware normal `esp32-cyd` requis avant PASS ; une PR Draft, merge exclusivement utilisateur.

---

## PR #245B — PASS matériel classic CYD du retrait de trois champs Render (2 novembre 2026)

**Même** `agent/esp32-render-world-pointers-post244` / **même PR #245** après le PASS A, code B testé `4f81d31665e671283181147a34c00ff13b2602a2` ; CI code [push #41371923424](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371923424) et [PR #41371928441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41371928441) **SUCCESS 78/78 chacune**. Les champs desktop `Render_t::viewSprites`, `numSprites` et `numTileEvents` restent uniquement desktop/bringup ; tous les compteurs raster natifs, les caches, #244A/B et la logique gameplay sont conservés. **Log normal CYD `device-monitor-261102-022338.log` (1519 lignes)** ; retour utilisateur **« Nervosité inchangée pour moi pour l'instant »**.

Boot **Render=1296**, **CORE used=2264** (**−12 B** vs #245A ; **−36 B** depuis #244B), PSRAM 0, `shapeData/mediaTexels=NULL`. Heap8 A→B **menu 153184→153196, START prime 112904→112916, LOAD prime 112092→112104, EXIT 158028→158040** (+12 B partout), largest8 gameplay/menu **86004/110580** stable, **2 HEADROOM_OK**. PAK241, BSP Arena `14095/c3882516`, première frame `71ca7465`.

START Entrance : caisses127/56, **7 pickups**, flash pulsé, dialogues88/89/79/**60** avec `DIALOGCHAIN` show et mutation topologique, portes et CROSS, HUB/EXIT. LOAD slot04 V11 : monstres/topologie/positions/activation exactement restaurés `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 HP11→7→3→0, **3 ripostes triples projectile204 complètement drainées avant commit**, drop/Flak Jacket/secret+5XP et EXIT. **103** traces CROSS `copies=4 accounting=1`. **2 RESIDENTRESET released=18008 empty=1**, **2 menus `0f2c9fc3`**, `saveWrite=no`, aucun panic/WDT observé. Les 3 diagnostics `BOUNDARY-INLINE` et offset x de projectile préexistent ; automap-open, audio et endurance non validés.

Timings B : scan sprites médian **3016,5 µs** (16), MOVE médian **85979,5 µs** (30), combat moyen **94997,8 µs** (6) ; sessions non comparables strictement avec A. **PASS hardware ciblé code B**, source gelée au SHA ci-dessus ; commits après ce test **docs-only** + CI puis PR #245 review-ready, **merge utilisateur uniquement**. Rapport : `ESP32/MILESTONE_POST244_RENDER_VIEW_LIST_COUNTERS.md`.

---

## PR #245 — PASS matériel du retrait des six pointeurs Render desktop (2 novembre 2026)

Branche `agent/esp32-render-world-pointers-post244` depuis **main fusionné #244** SHA `2ec2353ddcbc83203a3012d854d25a7c2b6f539f`, code testé `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`, **78/78 SUCCESS** sur les CI [push #41367931341](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367931341) et [PR #41367989410](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41367989410). Les six pointeurs `Render_t::{nodes,lines,mapSprites,tileEvents,mapByteCode,mapStringsIDs}` sont desktop/bringup-only ; #244A admission BSP et #244B optimisation CROSS restent inchangées. Fermeture de #243 sans merge maintenue ; #245 est le seul jalon actif.

**Vrai CYD normal** : `device-monitor-261102-014011.log` (1457 lignes), utilisateur : **« Le jeu est toujours impeccable pour moi :) »**. Boot `Render=1308` (−24 B), `CORE used=2276` (−24 B), 0 PSRAM, `shapeData/mediaTexels=NULL`. Heap8 menu initial/START prime/LOAD prime/EXIT **153184/112904/112092/158028** (gain mesuré +24 B à chaque frontière vs #244B), largest8 `86004/110580`, `HEADROOM_OK` 2 fois. PAK 241, arène `14095/c3882516`, première frame `71ca7465`.

START Entrance : caisses, 7 pickups, flash blanc pulsé, dialogues88/89/79 avec reprise opcode19, porte275/fermeture différée, CROSS/HUB/EXIT. LOAD slot04 V11 : restauration exacte monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 HP11→7→3→0, **trois ripostes de trois projectiles204** entièrement drainées avant dégâts, drop/Flak Jacket/secret +5XP, EXIT. **101 témoins CROSS** `copies=4 accounting=1`. **Deux** `RESIDENTRESET released=18008 empty=1`, **deux** menus `0f2c9fc3`, `saveWrite=no` ; pas de panic/WDT, unsupported positif ou régression UX rapportée. Scan sprite médian `3066,5 µs`, MOVE médian `88145 µs`, combat moyen `95854,5 µs` (sessions différentes de #244B, **pas** d'A/B causal). `NATIVEFRAME BOUNDARY-INLINE` (3) et offset x projectile `0x40000000` restent préexistants/non résolus. Pas de preuve audio, toutes cartes, SAVE neuf, endurance, pixel parity exhaustive ou ouverture automap/event60 dans ce log.

**PASS ciblé hardware fonctionnel+mémoire+ressenti, code gelé `4aa6eb643e68f81820da5f27dd46e6c9be1baff4`. Fermeture post-test documentation seule, CI post-doc puis review-ready ; merge utilisateur uniquement.** Voir [rapport #245](MILESTONE_POST244_RENDER_WORLD_POINTERS.md).

---

## PR #244B — PASS CYD fonctionnel, RAM et nervosité (2 novembre 2026)

**Code testé :** `e211246de7d76d3b47d83508a8588d9687d22cb7` sur `agent/esp32-sprite-bsp-early-admission` après A ; CI [#41302501979](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41302501979) **78/78 SUCCESS**, docs B pre-hardware [#41302722057](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41302722057) **78/78 SUCCESS**. Log normal vrai CYD `device-monitor-261102-011654.log` (1651 lignes). Feedback explicite utilisateur : « Franchement c'était bien nerveux là !! ». `drawLegacyCross` utilise la `Frame` temporaire existante pour dessiner quatre copies en **un seul décodage PAK au lieu de quatre** ; vérification animation/frame fail-closed, pas de nouveau cache ni de changement gameplay/input/RNG/présentation. Test C réel normal+trace FNV `93af917d`, `frameLoads` 4→1, mock `packReads` 28→7, mêmes témoins pixels/compteurs. Le log matériel montre 98 traces `NATIVESPRITE CROSS copies=4 accounting=1` avec clipping cohérent, mais **ne mesure pas lui-même le nombre de lectures PAK CROSS**.

START intro/Entrance première frame `71ca7465`, arène `c3882516`, déplacements/rotations, caisses, pickups, dialogues88/89/79+event60 show/hide/unlock, portes et automap, HUB/EXIT ; LOAD slot04 V11, restauration monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, Malwrath sprite322 HP 11→7→3→0, deux ripostes triples projectile204 puis drop/secret +5XP/EXIT. Deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY frame=0f2c9fc3`, `HEADROOM_OK` deux fois, aucun panic/WDT observé. Boot `Render=1332`, `CORE used=2300`, PSRAM=0, `shapeData/mediaTexels=NULL` ; heap8 menu/START/LOAD/EXIT `153160/112880/112068/158004`, largest8 jeu/menu `86004/110580`.

Les timings **A→B** (parcours non identiques) restent globalement voisins : scan médian 3,082→3,081.5 µs sur 16 échantillons (avant CROSS), mouvement médian 87,721→87,670 µs, rotations complètes moyennes 176,335→177,124 µs, combat moyen 96,150→96,781 µs. Aucun facteur d'accélération total revendiqué ; B évite du décodage répété spécifique CROSS et **l'utilisateur valide la nervosité ressentie**. B **PASS matériel ciblé** ; code gelé et PR #244 prête pour review/merge utilisateur après CI docs-only. #243 (24 B de vieux pointeurs Render) a été **fermée sans merge**, branche conservée ; ne pas mélanger les changements car #244 a été testé avec `Render=1332`, pas `1308`. La suite requiert merge #244, lecture du SHA exact de `main`, puis seulement un nouveau jalon. Détails `ESP32/MILESTONE_PR244B_CROSS_FRAME_REUSE.md`.

---

## PR #244 — PASS matériel classic CYD : accélération admission sprites BSP (1er novembre 2026)

Sur `agent/esp32-sprite-bsp-early-admission` depuis le vrai `main=fe3bf6cf005d0f87d534b51daf938c3473b6cdb6` (après #241), code testé `ea6e8fa12c376bd36fa099e6ebbaaa2de698aae1`, CI code [#41246087961](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246087961) **SUCCESS 77/77** (tests hôte, parité C réelle normal/trace, normal/bringup/trace), CI docs [#41246281612](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41246281612) **SUCCESS**. Log réel `device-monitor-261101-101936.log` (1303 lignes), utilisateur : « Franchement ca marche plutot as mal » — retour positif de fluidité, sans affirmation de perfection.

**Technique :** `buildOrder()` saute le décodage immutable `EspMapRuntime_getMapSprite` et le détail `EspMapSpriteTopology_getEntity` pour les sprites cachés ou rejetés par BSP ; garde identiques recherche de feuille, activation/side effects du mode normal, preview read-only, tri, FNV, fail-closed, pixels/PAK et nombre d'images d'animation. `DOOMRPG_ESP32_TRACE_SPRITE` conserve le parcours historique. Aucun nouveau buffer/alloc résident. 344 sprites source, 11 hidden, 333 feuilles interrogées, seulement 7–25 candidats visibles. Les **16 `SPRITEORDER.scanUs`** donnent médiane `3 082 µs` vs médiane #243 `~21 600 µs` (**−85,7 % du scan**), première frame froide `16 670 µs`, suivantes `2 834–3 644 µs`. Pas de revendication « FPS ×7 » ; `recordUs` n'a plus le même périmètre.

**Timings observés vs log #243 (campagnes différentes, comparaison indicative) :** 25 frames MOVE median `87 721 µs` vs `104 651 µs` ; 8 rotations complètes moyenne `176 335 µs` vs `~219 000 µs` ; 8 redraws pickups median `89 152 µs` vs `108 607 µs` ; 6 frames combat moyenne `96 150 µs` vs `119 980 µs`. Ce sont des durées de présentation et non un protocole A/B doigt→pixel contrôlé.

**Parcours :** START intro/Entrance première frame `71ca7465`, caisse, pickups blancs pulsés, portes, dialogues 88/89/79, automap, HUB EXIT ; LOAD slot04 V11, état arène `c3882516`, restore monstres `beaeaccc`, topology `50e16fe3`, positions `e2a9d90a`, activation `df419482`, porte113, Malwrath322 HP 11→7→3→0, **deux ripostes triples projectile204** terminées avant COMMIT, drop, pickup, secret +5XP, EXIT. Deux `RESIDENTRESET released=18008 empty=1` et deux `SYSEXIT MENU-READY frame=0f2c9fc3` ; pas de panic/WDT/UNSUPPORTED. Boot `Render=1332 Game=0 Canvas=44 Total=2136`, `CORE used=2300`, PSRAM=0, `shapeData/mediaTexels=NULL`. Heap8 menu `153160`, START prime `112880`, LOAD prime `112068`, EXIT `158004`, largest8 jeu/menu `86004/110580`, `HEADROOM_OK` deux fois. Les témoins inline et abscisses projectile décalées préexistants ne sont pas revendiqués corrigés.

**Statut : PASS matériel ciblé, code gelé, clôture docs-only, PR #244 merge-ready sous validation de l'utilisateur.** Aucune fusion automatique. La PR #243 reste indépendante et non mergée (Render=1308, tests de disposition mémoire PASS mais réserve UX) ; ne pas attribuer à #244 les 24 B de retrait Render de #243. Détails `ESP32/MILESTONE_PR244_SPRITE_BSP_EARLY_ADMISSION.md`. Audio, toutes cartes/armes/monstres, endurance et parité pixel exhaustive non validés.

---

# Doom RPG ESP32 — état actuel du port

## PR #240 — PASS structurel classic CYD (31 octobre 2026), retrait listes texels desktop

**HEAD matériel code :** `c23d8925ab0b56f2752e23f9f6c344341d931f31` sur `agent/esp32-render-retire-map-texel-lists`, main base `37bf3546321572fb31c772d428ecf129c56b1eb3`. Le log `device-monitor-261031-021905.log` établit `Render=1332 Game=0 Canvas=44 Total=2136`, `RENDERCORE INIT bytes=1332`, `CORE READY used=2300`, PSRAM 0, mappings `textures=152 sprites=252`, payload 8376B ; `shapeData/mediaTexels=NULL`.

**Parcours matériels :** LOAD slot04 V11 : Malwrath sprite322, deux ripostes triple projectile204 suivies de COMMIT, mort et drop, pickups/secret et EXIT ; START intro Entrance `FIRST_FRAME=71ca7465`, caisse/pickups/portes/dialogues puis EXIT. Deux `RESIDENTRESET released=18008 empty=1`, deux `SYSEXIT MENU-READY frame=0f2c9fc3`, aucun panic/WDT connu. Heap8 versus #239B : menu `153144→153160`, LOAD prime `112052→112068`, START prime `112864→112880`, après EXIT `157988→158004`; largest8 inchangé `86004` in-game / `110580` au menu. Les quatre champs texel-map desktop-only retirent exactement 16B sans changer le renderer natif.

**Limite de validation :** l'utilisateur rapporte un ressenti moins nerveux autour du Malwrath et le flash pickup blanc fixe 500ms. Ce log démontre qu'on peut bouger avant l'expiration du flash mais n'établit aucune comparaison causale de temps #239B→#240. La lease de feedback tactile 120ms et la cadence des projectiles sont des propriétaires distincts. Un jalon indépendant de réactivité (branche empilée `agent/esp32-feedback-input-no-wait-pickup-blink`, PR #241) conserve #240 gelée. Les résultats de #241 ne doivent PAS être attribués à #240.

**Statut : PASS matériel ciblé de retrait ABI/Layout et non-régression fonctionnelle observée ; code #240 gelé, commits post-test docs-only ; merge réservé à l'utilisateur.** Pas de validation de nervosité subjective, audio, toutes cartes, armes ou comportements du desktop.

## PR #239 — Jalon B PASS classic CYD (31 octobre 2026), compteurs de mappings natifs

**PASS matériel après reflash du firmware normal `esp32-cyd`**, code B **`f901938c70338bd782364b78e2e8a7845adbc022`**, branche `agent/esp32-render-retire-legacy-bsp-buffer`, base `main=f605f855f4d9f9e3b1b6edf47072bb8a3cea6196`. L'utilisateur a confirmé HEAD local exact, branche non détachée et `_Static_assert(sizeof(Render_t)==1348U)`. **Le premier log du 31/10 (`device-monitor-261031-000547.log`) était encore A à 1356 B et ne prouve pas B ; le nouveau log complet `device-monitor-261031-004416.log` (1727 lignes) établit B à 1348 B.** Pas de SHA de firmware embarqué ; attribution par campagne locale et signature de structure au boot.

**Frontière permanente :** `Render_t::textureCnt` et `spriteCnt` restent desktop-only (le desktop `src/Render.c` continue de les utiliser), et le chargeur ESP32 des mappings natifs stocke désormais les comptes dans `MappingPlan_t installedPlan` **déjà existant**, pas dans Render. La première CI avait légitimement identifié l'accès encore actif dans le loader ; il a été corrigé, pas masqué. Tests hôtes/normal/bringup/trace : CI B [push #41141371978](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141371978) et [PR #41141377102](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41141377102) **SUCCESS**. Boot CYD B : `Engine structs: Render=1348 Game=0 Canvas=44 Total=2152`, `RENDERCORE bytes=1348`, `CORE Render used=1364`, `CORE READY used=2316` (−8B vs A) ; `[MAPPINGS] Header texelOffsets=592 bitShapeOffsets=1300 textures=152 sprites=252`, `INSTALLED payload=8376`, `CONFIGMAP READY`.

**Deux sessions validées dans le même log** : LOAD slot04 V11/5604 B, `/intro.bsp` CRC `623f34e4`/arène `c3882516`, restauration monstres/topologie/positions/activation exactes, porte113 et Malwrath322 HP 11→7→3→0, trois ripostes x3 projectile204 avec `CLEAR` avant dégât, drop/pickup, Flak Jacket/secret+5XP/EXIT ; START avec intro, `FIRST_FRAME 71ca7465`, caisse127→Shell Clip, portes et pickups, dialogues 88/89/79 et longue chaîne event60 avec `DIALOGCHAIN RESUME` show/hide/unlock, puis EXIT. **Deux `RESIDENTRESET heap8=139980→157988 released=18008 empty=1` et deux `SYSEXIT MENU-READY frame=0f2c9fc3`**, pas d'écriture save ; `shapeData=mediaTexels=NULL`, deux `RAMBUDGET HEADROOM_OK`, pas de panic/WDT/assertion.

**Mémoire #239A→B :** `Render_t 1356→1348` (−8 B), `CORE used 2324→2316` (−8 B), heap8 MENU `153136→153144`, LOAD prime `112044→112052`, START prime `112856→112864`, START journal `110900→110908`, EXIT `157980→157988` (**+8 B libres** aux frontières mesurées). Largest8 gameplay/menu inchangé `86004/110580`. Six traces `NATIVEFRAME BOUNDARY-INLINE` et positions x des projectiles `+0x40000000` préexistantes à suivre séparément, sans attribution au layout ; timings non causalement comparables. Pas de SAVE neuf, endurance, toutes cartes, pixel parity exhaustive ou test audio. **Code B gelé ; clôture post-test uniquement docs**, voir `ESP32/MILESTONE_PR239B_RENDER_MAPPING_COUNTS.md` et jalon A `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---



## PR #239 — Jalon A PASS classic CYD (30 octobre 2026), retrait buffer BSP desktop

**PASS matériel confirmé sur le code `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`** après reconstruction/flash du firmware normal `esp32-cyd` sur la branche `agent/esp32-render-retire-legacy-bsp-buffer` ; main de base `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196`. L'écart précédent (boot `Render=1364`) est résolu : `device-monitor-261030-223628.log` affiche **`Render=1356`**, `RENDERCORE bytes=1356`, `CORE Render used=1372`, `CORE used=2324`, menu heap8 **153136** (+8B vs #238B), PSRAM zéro, PAK 241, framebuffer 160×120/38400B. Assertion compilation `sizeof(Render_t)==1356U` cohérente avec le Serial. Pas de SHA binaire embarqué.

**Validation gameplay `device-monitor-261030-234936.log` (1045 lignes)** : LOAD checkpoint slot04 V11/5604B, source `/intro.bsp` CRC `623f34e4`, arena 14095/`c3882516`, monstres/topologie/positions/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, Malwrath322 HP11→7→3→0 et deux ripostes x3 projectile204 drainées avant COMMIT ; porte113 et fermeture post-tour, drop/pickup et secret +5XP, HUB EXIT. START, intro `ade0195d`, première frame `71ca7465`, crate/Armor Shards, porte275, dialogue88 repris opcode19, dialogue89 annulé sans mutation ; second EXIT. **Deux `RESIDENTRESET released=18008 empty=1`, deux `menu=0f2c9fc3`, `saveWrite=no`**, `shapeData/mediaTexels=NULL`, HEADROOM_OK, aucune trace panic/WDT/assertion.

Heap8 prime LOAD `112044` (+16B vs #238B), START `112856` (+8B), dialogue START `110900` (+16B), EXIT **`157980`** (+8B), largest8 gameplay `86004`, menu `110580`. Timings mesurés, **pas d'interprétation causale**. Pas de SAVE neuf/endurance/pixel parity exhaustive. Anciennes captures affichant 1364 **restent historiquement non attribuables** et ne doivent pas être transformées en PASS #239. **Code A gelé, post-test docs-only** ; poursuivre un éventuel jalon B sur la même branche avant de marquer PR #239 prête. Voir `MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`.

---


## PR #239 — Jalon A : code compilé, **validation CYD NON CONFIRMÉE** (29 octobre 2026)

**Source de vérité matérielle contradictoire avec le code #239** : branche `agent/esp32-render-retire-legacy-bsp-buffer`, base main `f605f855f4d9f9e3b1b6edf47072bb8a3cea6196` après merge #238 ; candidat code `11d0ec6cfc25a08b4c77247fdde5021dbc864f7f`. Les deux champs `Render_t::ioBuffer` et `Render_t::ioBufferPos` sont desktop-only, taille **1356 B attendue et assertée** dans `render_startup_bridge.c`; tests hôte et CI code **SUCCESS 75/75** push [#40930116152](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930116152) et PR [#40930129599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40930129599). La cible desktop/les parses PAK, BSP natif, RNG, gameplay, framebuffer, save et render restent inchangés.

**Le boot complet communiqué ensuite affiche pourtant `Engine structs: Render=1364 Game=0 Canvas=44 Total=2168`, `[RENDERCORE] INIT ... bytes=1364`, `CORE Render used=1380` et `CORE READY used=2332`** — c'est le layout #238B, incompatible avec l'assertion 1356 de la CI #239. Le fichier Serial de gameplay `device-monitor-261029-231601.log` (1047 lignes, sans boot) documente un parcours **fonctionnel** LOAD slot04 V11/5604B → Malwrath/projectiles204/porte113/secret → EXIT → START/intro/Entrance/event79/porte275 → EXIT, deux `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `shapeData/mediaTexels=NULL`, `heap8 LOAD=112028`, `menu EXIT=157972`. **Ce parcours ne valide pas PR #239**, l'identité du binaire exécuté n'étant pas établie. Les traces `BOUNDARY-INLINE` et abscisses projectile +0x40000000 restent préexistantes.

**Statut correctif : NON PASS PR #239 ; PR Draft.** Documentation antérieure indiquant « PASS CYD » rétractée. Garder le candidat code inchangé ; reconstruire proprement + reflasher le **normal `esp32-cyd` depuis la branche agent**, relever `RENDERCORE bytes=1356` puis refaire LOAD/EXIT et START/EXIT avant de documenter un PASS ou commencer le jalon B sur cette même branche. Détails : `ESP32/MILESTONE_PR239A_RENDER_BSP_IO_BUFFER.md`. Aucun merge automatique.

---


## PR #238 — jalon B, retrait des cinq champs opaques Render desktop, PASS CYD (29 octobre 2026)

**Code B testé sur le CYD avec firmware normal `esp32-cyd` selon la campagne utilisateur : `fd39dee47205b5cd50fe6be7d0353f92773eb0fc`**, sur la **même PR #238 / branche** `agent/esp32-render-retire-desktop-frame-timers` ; base `main=0883682baa32ae218a6369c2e43b5689060d10dc`. Code du jalon A, déjà validé sur matériel et conservé historiquement : `5fc43a920dcd9c9f7124d9f199d70bc980efb03d` ; documentation A : `MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`. CI code B : [push #40791105911](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791105911), [PR #40791111176](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40791111176), **SUCCESS 75/75 étapes chacune**, tests hôte et firmwares normal / bringup / trace. Aucun SHA embarqué ni nouvelle mesure PSRAM dans le fichier Serial (capture commence après les premières lignes boot).

**Frontière code B** : `src/Render.h` rend desktop-only cinq membres `unk0`, `viewZOld`, `unk1`, `unk2`, `unk3` ; `Render_t` CYD **1376→1364 B (−12 B)**, assertion `sizeof(Render_t)==1364U` dans `ESP32/src/render_startup_bridge.c` et garde hôte `native_render_raster_abi_retirement_host.py`. L'ABI desktop, `EspPlayerView.viewZOld` (snapshot sauvegarde indépendant), `animFrameTime`, `skipCull`, raster/compteurs live, cache leaf BSP immutable 2048 B et données PAK restent inchangés. Un faux positif hôte sur `viewZOld` de PlayerView a été **corrigé par restriction du garde aux récepteurs Render**, pas en supprimant l'état player/spawn.

**PASS matériel observé dans un seul fichier Serial (`device-monitor-261029-185143.log`, 1398 lignes)** : `[RENDERCORE] INIT ... bytes=1364`, `[CORE] Render used=1380`, `[CORE] READY used=2332` (vs A 1392 et 2344). Le log commence à `[SDL]`, **donc pas de ligne imprimée `Engine structs: ... Total=2168`** ; ce Total est attendu par calcul/build, non confirmé par le Serial capturé. LOAD slot04 V11/5604B, `/intro.bsp` CRC `623f34e4`, arène 14095B FNV `c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, restauration spatiale `exact=yes`, `MAPFLASH REUSE HIT rebuild=no`. NEXT_WEAPON, porte113 quatre frames, sprite324 draws4→2→0, Malwrath322 hp11→7→3→0, deux ripostes x3 projectile204 `CLEAR` avant `MONSTERRETAL COMMIT`, drop Health Vial live + pickup, Flak Jacket, secret +5XP. Premier EXIT : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `saveWrite=no`. Puis START : intro `ade0195d`, FIRST_FRAME Entrance `71ca7465`, crate127→Armor Shard, dialogues88/89 opcode8 et79 opcode26 avec reprise opcode19, event84 annulé par MENU sans reprise, fermeture différée porte275, autres pickups, HUB EXIT : **deuxième `RESIDENTRESET released=18008 empty=1`** et même menu `0f2c9fc3`. `shapeData/mediaTexels=0x0` aux frontières, sans dépendance ZIP runtime.

**RAM observée vs jalon A :** `Render_t 1376→1364` (−12), `CORE used 2344→2332` (−12), mais heap8 LOAD `112020→112028` (+8B libres), menu post-EXIT `157956→157972` (+16B), START cache `112832→112848` (+16B) et START avec journal de dialogue `110876→110884` (+8B). Largest8 stable `86004` gameplay et `110580` menu ; deux réserves `HEADROOM_OK`. Ne pas identifier naïvement −12 B du shell à +12 B heap libre : tailles effectives d'allocations / alignement diffèrent selon frontière.

**Performances comparables LOAD slot04 avec probes actifs (A→B) :** LARGE-WARM `spriteUs 37775→33910 µs` (−3865), total `84756→81621 µs` (−3135), premier MOVE après NEXT_WEAPON `117796→115111 µs` (−2685). Le scan de sprite par frame warm `recordUs 15947→12255 µs` est inférieur ici, sans prouver une causalité due au retrait de champs (bruit, compilation, cache et chemins variables). Première MOVE START `99869→96049 µs`, scènes différentes après initialisation RNG. Comparer sondes activées à sondes activées, pas aux retests silencieux.

**Limites** : aucun SAVE neuf, fingerprint SHA, test toutes cartes, parité pixel stricte, endurance longue ou évaluation du ressenti écran n'est établi. `NATIVEFRAME BOUNDARY-INLINE` (5 traces) et abscisses x projectile `+0x40000000` persistent, préexistants et non corrigés ; `HUB CLOSE exactHud=NO` n'a pas été retesté ici (HUB utilisé pour EXIT). Aucune assertion/panic/WDT observée dans le fichier. **B PASS ciblé ; code gelé `fd39dee47205b5cd50fe6be7d0353f92773eb0fc` ; clôture docs-only**, vérifier diff post-test et CI post-doc puis Ready-for-review ; merge uniquement par l'utilisateur. Détails : `ESP32/MILESTONE_PR238B_RENDER_OPAQUE_SLOTS.md`.

---

## PR #238 — retrait des trois horodatages de phases raster desktop, PASS classic CYD (28 octobre 2026)

**Code testé sur le vrai CYD normal `esp32-cyd` : `5fc43a920dcd9c9f7124d9f199d70bc980efb03d`**, [PR #238](https://github.com/Kharn27/DoomRPG-RE/pull/238), branche `agent/esp32-render-retire-desktop-frame-timers`, base exacte après merge #237 `main=0883682baa32ae218a6369c2e43b5689060d10dc`. CI du code : [push #40777521640](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777521640) et [PR #40777530334](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40777530334), **SUCCESS, 75 étapes chacune** (tests hôte, `esp32-cyd`, bringup et trace). Attribution du SHA par campagne de flash utilisateur, non par empreinte du firmware dans le Serial.

**Frontière :** trois horodatages exclusivement écrits dans `Render_render()` desktop (`currentFrameTime`, `horizonFrameTime`, `frameTime`) deviennent desktop-only dans `src/Render.h`. `animFrameTime`, géométrie, compteurs raster effectivement utilisés par les propriétaires natifs, cache BSP immutable 2048 B, renderer, PAK, gameplay, save et `PlatformVideo_present()` inchangés. **Boot matériel : `Render=1376 Game=0 Canvas=44 Total=2180`, `RENDERCORE INIT bytes=1376`, soit −12 B dans `Render_t` vs #237.** Le gain de heap8 réellement observé est **+8 B**, pas +12 B : gameplay LOAD `112020/largest86004` (vs #237 `112012/86004`), menu post-EXIT `157956/largest110580` (vs `157948/110580`), dialogue START `110876/86004` (vs `110868/86004`). `RAMBUDGET HEADROOM_OK`.

**PASS matériel ciblé — LOAD slot04 V11/5604 B → Malwrath/porte113/secret → HUB EXIT → START intro/Entrance/dialogue/porte275 → HUB EXIT**, même session CYD. PAK=241, écran logique 160×120 RGB565 38400 B, 0 PSRAM. LOAD : `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `df419482`, restore `exact=yes`, `MAPFLASH REUSE HIT rebuild=no`. Porte113 quatre frames, fermeture HOLD/RELEASE, sprite324 `copies4 draws4→2→0`. Malwrath322 `hp11→7→0`, deux ripostes à trois tirs projectile204 chacune intégralement drainés avant dégâts joueurs, drop Sm Medkit/pickup, Flak Jacket et secret portes112/111 +5XP. START : intro `ade0195d`, disposal `recovered=34060`, FIRST_FRAME `71ca7465`, caisse127 transformée en Armor Shard, dialogue88 opcode8→19 repris avec mutation d'état, ramassages, porte275 ouverte puis refermée en différé. Deux sorties : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `saveWrite=no` ; `shapeData=mediaTexels=NULL` aux frontières.

**Cadence avec probes actifs, LOAD même slot et même séquence NEXT_WEAPON → premier MOVE :** #237 LARGE-WARM sprites/total `37736/84599 µs` et premier MOVE `117793 µs` ; #238 `37775/84756 µs`, premier MOVE `117796 µs` : **3 µs d'écart sur le MOVE** (sans prétention de précision absolue ni causalité) et phases stables. #238 LOAD SMALL-WARM `41418/102678 µs` ; START premier MOVE `99869 µs` (témoin #237 ~`99269 µs`). Les probes de #236/#237 restent bornés à 16 échantillons ; **ne pas comparer aux ~90 ms des LOAD ultérieurs silencieux comme si le protocole était identique**.

**Hors périmètre / limites :** `NATIVEFRAME BOUNDARY-INLINE`, abscisses loggées projectiles `+0x40000000`, et `HUB CLOSE exactHud=NO` sont des observations antérieures, pas des régressions attribuées à #238 ; leur cause et portée ne sont pas déclarées résolues. Aucun SAVE neuf, toutes cartes, endurance longue, parité pixel stricte entre sessions ou fingerprint SHA embarqué. Le ressenti visuel n'est pas établi par les seuls logs. **Code gelé à `5fc43a920dcd9c9f7124d9f199d70bc980efb03d` ; clôture uniquement docs**, contrôle diff post-test et CI post-doc avant Ready-for-review. Merge uniquement par l'utilisateur. Voir `ESP32/MILESTONE_PR238_RENDER_DESKTOP_FRAME_TIMERS.md`.

---

## PR #237 — shell Render : dix compteurs desktop retirés, PASS matériel ciblé (28 octobre 2026)

**Code testé : `ba1f713c620afc5a79b667da1b290c948125525e`**, branche `agent/esp32-render-shell-ownership-audit`, [PR #237](https://github.com/Kharn27/DoomRPG-RE/pull/237), base exacte `main=b90e9dc8b8cc169ba8440ac80d795ad7f0489f31` (après merge #236). **CI du code** : [push #40619473318](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619473318) et [PR #40619478493](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40619478493), **SUCCESS, 75 étapes chacun** ; firmwares normal `esp32-cyd`, bringup, trace et tests hôte. L'attribution du code au flash dépend de la campagne utilisateur, **pas d'un fingerprint SHA embarqué dans Serial**.

**Frontière :** dix compteurs de mémoire des loaders desktop (`mapMemory`, `stringMem`, `eventMem`, `memory`, `bitShapeMemory`, `lineMem`, `spriteMem`, `nodeMem`, `texelMemory`, `mappingMemory`) sont desktop-only ; **`paletteMemory` reste natif** car encore écrit par le chargeur de palettes. Le vrai boot CYD confirme `Render=1388 Game=0 Canvas=44 Total=2192` et `RENDERCORE INIT bytes=1388` (**−40 octets** par rapport à #236). Aucun changement de raster, sprite, cache BSP immutable 2048B, save, PAK, gameplay ou `PlatformVideo_present()`.

**CYD normal, PASS fonctionnel :** trois LOAD successifs du même checkpoint slot04 V11/5604B dans une session longue (dont deux retests), puis un START/INTRO/Entrance après EXIT. Pour chaque LOAD : arène `14095/c3882516`, 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, `MAPFLASH REUSE HIT` sans rebuild, armes, porte113 quatre frames, sprite324 `copies=4 draws=4→2→0`, Malwrath322 mort après attaques et ripostes à trois projectiles204 drainés **avant** COMMIT, drop/pickup, Flak Jacket, secret portes112/111 +5XP, HUB et EXIT sans SAVE. Second retest : une troisième riposte complète, `COMBAT-INPUT-BLOCK` conforme à la séquence en cours. START après premier EXIT : intro `ade0195d`, BSP CRC `623f34e4`, arène `c3882516`, FIRST_FRAME `71ca7465` (8 murs, 4430 px), caisse127, dialogues88/opcode8→19 et 79/opcode26→19, porte275, ramassages, EXIT. Tous les EXIT observés : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3` ; heap8 menu `157948`, largest8 `110580` stable, `shapeData=mediaTexels=NULL` aux frontières.

**Performance — retest résolvant l'alerte :** initial LOAD instrumenté (échantillons `SPRITEORDER/SPRITEPHASE/SPRITEFLASH`) : LARGE-WARM `spriteUs=37736 µs, totalUs=84599 µs` contre #236 instrumenté `37950/85205 µs` ; cache de feuilles `leafUs=398 µs`, `orderUs=17252 µs`. Son premier MOVE `117793 µs` était suspect. Deux LOAD répétés sans reboot, **même firmware et checkpoint**, avec les probes bornés à 16 échantillons désormais silencieux : LARGE-WARM `spriteUs=19814/19920 µs`, `totalUs=56644/56538 µs`, premier MOVE après `NEXT_WEAPON` `90042/89920 µs` (écart interne de 122 µs ; baseline #236 premier MOVE `91560 µs`). L'arrêt des probes peut expliquer une partie importante du différentiel mais n'est pas causalement isolé ; ne pas mélanger performances avec/sans diagnostics dans un benchmark. Les frames LARGE-WARM des retests `6f93d442` puis `92d59b31` dépendent du contexte : **pas de preuve de parité pixel stricte entre sessions**. Pas de ralentissement reproductible du code #237 démontré.

**Mémoire :** `heap8=112012/largest8=86004` en gameplay LOAD contre #236 `111972/86004`, `heap8=157948/largest8=110580` au menu contre `157908/110580` : **+40 B libres aux deux frontières**, sans fuite au fil des LOAD/EXIT, `RAMBUDGET HEADROOM_OK`. `NATIVEFRAME BOUNDARY-INLINE` et l'abscisse loggée des projectiles décalée de `0x40000000` demeurent des observations préexistantes, non élucidées et hors-scope.

**Limites :** pas de SAVE neuf, toutes cartes, endurance multi-heures, FNV firmware embarqué, A/B parfaitement contrôlé à instrumentation égale ni validation visuelle/pixel exhaustive. **Code gelé à `ba1f713c`; cette clôture est strictement documentation seule** (les probes sont conservés). Vérifier diff post-test et CI post-doc avant Ready-for-review ; aucun merge sans l'utilisateur. Voir `ESP32/MILESTONE_PR237_RENDER_MEMORY_ACCOUNTING.md`.

---


## PR #236 — jalons A/B + cache immutable BSP : PASS matériel ciblé, performance récupérée (28 octobre 2026)

**État actuellement validé sur vrai classic CYD, profil normal `esp32-cyd` : code `b21b4c651f517749964fbedec316a8020d2f0a85`**, branche `agent/esp32-render-retire-desktop-handles`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236), base `main=3635b17fbab573ac67343034c1cdbb8408244623` (SHA attribué à la campagne de flash, pas de fingerprint binaire embarqué). **CI code testé** : [push #40609389808](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609389808), [PR #40609395639](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40609395639), **SUCCESS 75 étapes chacun**, tests hôte, firmware normal, bringup, trace. Le texte plus bas sur « B lente / PR Draft » est **historique et désormais supplanté** par le présent état : la lenteur était réellement mesurée, puis le parcours BSP répété a été identifié et corrigé de façon bornée. Il n'est pas prouvé que le retrait des sept flags causait ce ralentissement.

**Changement natif permanent :** les 7 flags raster desktop restent inaccessibles depuis la build ESP32 ; `skipCull` et `spanMode` restent. Le renderer partage maintenant un index lazy en BSS `uint16_t[1024]` (2048 B) des **feuilles BSP du sprite source immutable** ; invalidation sur arène pointeur/FNV, compte de nœuds et de sprites ; pour cartes avec plus de 1024 sprites, parcours d'origine ; nœud invalide : fail-closed. Aucun `shapeData`, `mediaTexels`, ZIP runtime, mutation/ownership world/monster, ni allocation par image ajouté. Test hôte réel couvre hit cache, invalidation, état visible courant, fallback oversize et fail-closed. Les profils `[SPRITEORDER]`/`[SPRITEPHASE]`/`[SPRITEFLASH]` bornés (16 samples) restent temporairement dans **le code testé** : ne pas les retirer dans un commit post-PASS sans nouveau test CYD.

**Mesures comparables LOAD V11 slot04 sur CYD, code instrumenté avant cache `eab4252` → avec cache `b21b4c6`** (µs) : `LARGE-WARM leafUs 13405→460`, `postScanUs 17058→349`, `orderUs 54605→17469`, `spriteUs 75565→37950`, `totalUs 122638→85205`; `SMALL-WARM spriteUs 79188→41957`, `totalUs 140603→105151`. Premier `VIEWANIM MOVE` même slot `139697→91560 µs` ; scène post-combat `101153–122442 µs` selon le point de vue. **Ne pas confondre ces comparaisons instrumentées avec A sans trace**, et ne pas comparer deux armes différentes pour le coût des tirs. La phase `world` LOAD LARGE-WARM reste `~25 ms`, flashReads `~0,25 ms` ; le gain est CPU, pas SD. `frameFNV` warm courant `92d59b31` (déjà observé dans les précédentes campagnes lors d'un autre contexte d'animation), versus `6f93d442` dans le témoin immédiatement précédent : **pas de revendication de parité pixel déterministe entre sessions** ; les FNV internes `arena=c3882516`, restore `beaeaccc/50e16fe3/e2a9d90a`, menu `0f2c9fc3` restent cohérents, sans anomalie visuelle signalée.

**Fonctionnel matériel PASS ciblé** : LOAD slot04, snapshot 30 monstres exact, menu armes et changement d'arme, marche/rotation, porte113 en 4 frames, Malwrath322 (trois projectiles 204 par riposte, dénouement après animation), mort/loot du monstre, pickups, portes de secret112/111 (+5 XP), EXIT sans sauvegarde, `[RESIDENTRESET] 139900→157908 released=18008 empty=1`, MENU `0f2c9fc3`. Gameplay `heap8=111972 largest=86004` versus avant cache `114036 largest=86004` (2 Ko BSS + empreinte fixe supplémentaire), marge `RAMBUDGET HEADROOM_OK`. `shapeData=mediaTexels=NULL`. Pas de panne, fuite ou écriture de sauvegarde observée. **Limites** : pas de validation toutes cartes, de SAVE neuf, d'endurance prolongée, de fingerprint binaire ou de parité pixel par instant strict ; ne pas transformer le PASS ciblé en certification exhaustive. La PR est maintenant prête pour revue/merge par l'utilisateur, aucun merge automatique.

**Retest B après nouveau flash, puis deuxième LOAD slot04 sans reboot : ralentissement confirmé, répétable (27 octobre 2026).** LOAD 1 : SMALL-WARM sprites `71667 µs`, LARGE-WARM sprites `67636 µs`, premier MOVE `116594 µs`. LOAD 2 : `71698/67690/116798 µs`. Premier B avant reflash : `71700/67693/116296 µs`. Par comparaison, A affichait sprites `37952/34117 µs` (pas encore reflashé comme témoin contrôlé). Le coût world reste `~24.7–25.0 ms` LARGE-WARM et RAM `114044` ; les volumes physiques et frame de référence `6f93d442` se retrouvent sur le deuxième LOAD, le premier LOAD post-reflash produit `92d59b31` du fait du contexte d'animation. EXIT du premier LOAD propre (`RESIDENTRESET 141972→159980 released=18008 empty=1`). Le second LOAD a entraîné une mort normale en combat ; le menu de mort a refusé MAIN avec `DEATHMENU DEFER route-backend-unowned` : fonctionnalité différée connue, **pas une sortie validée** sur le second run. **Performance non validée, PR DRAFT jusqu'au témoin A/B**, même si B semble stable. Voir milestone PR236 B.

## PR #236 / jalon B — retrait 7 flags raster desktop : PASS fonctionnel CYD, performance NON VALIDÉE (27 octobre 2026)

**Code B matériel : `5efbf3966f06d18ebdac761945e84e53e48131c6`**, sur la même branche `agent/esp32-render-retire-desktop-handles`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236). SHA identifié par procédure/branche de flash, non fingerprinté dans Serial. Suppression native des flags desktop `skipStretch/unk4/skipBSP/skipLines/unk5/skipSprites/skipViewNudge`, conservation de `skipCull` et `spanMode` réellement utilisés. **Render_t 1456→1428 B** au vrai boot, `Game=0 Canvas=44 Total=2232`. CI B code : [push #40576934369](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576934369) et [PR #40576943390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40576943390), **SUCCESS**.

**Fonctionnel : PASS ciblé** : START→INTRO `ade0195d`→Entrance arène `14095/c3882516`, FIRST_FRAME `71ca7465`, caisse127 `BREAK_REMOVE` non explosive (RNG différent, `CORERNG tableFNV=fbefe05e` vs A `b3392759`, ne pas exiger mêmes drops), dialogue88 opcode8→19, dialogue89 annulé, porte275 animée avec HOLD/RELEASE, caisse56→Armor Shard, HUD/armes/mouvements, EXIT. LOAD V11 slot04 restore `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 copies4/draws4→2→0, Malwrath322 `HP11→8→4→0`, deux ripostes de trois projectiles204 avec CLEAR avant COMMIT, drop Health Vial, Flak Jacket, secret +5XP, EXIT. Deux `RESIDENTRESET 141972→159980 released=18008 empty=1` ; deux menus `0f2c9fc3` ; `shapeData=mediaTexels=NULL`. Heap8 gameplay `114044/largest86004`, menu `159980/largest110580` : **+40/+28 B libres** versus code A. Pas de panic ni d'échec RNG visible. État HUD à l'EXIT depuis HUB conforme ; fermeture intermédiaire de HUB inventaire a néanmoins loggué `hudBands exactHud=NO` suivi de `worldRedraw=yes` : ne pas surinterpréter sans témoin.

**Alerte performances : VALIDATION SUSPENDUE**, ressenti utilisateur moins nerveux et télémétrie convergente : START premier MOVE `111465→136046 us`, première rotation `204088→252335 us` ; LOAD premier MOVE `93858→116296 us`, premier tir `133351→164771 us`. START `ENGINECACHE SMALL-WARM` `world=37263→37501`, `sprites=40292→52166` ; LOAD `SMALL-WARM` `world=35132→35481`, `sprites=37952→71700`, `total=88177→122265` ; LOAD `LARGE-WARM` `world=24471→24939`, `sprites=34117→67693`, `total=70522→104583`, même `frameFNV=6f93d442` et lectures quasi égales `18/30744B→19/30776B`. Premier combat `spriteUs=45715→79133`, mais monde et présentation presque constants. Aucun changement de fonction sprite dans diff B ; délai possiblement I/O raw-flash ou disposition/cache binaire, **cause indéterminée**. `MAPFLASH REUSE HIT` : backing gameplay partition raw flash, pas la microSD. Sans A/B contrôlé alterné dans les mêmes conditions, ne pas attribuer B comme cause ni classer les temps PASS. `BOUNDARY-INLINE` et abscisses projectiles +`0x40000000` préexistants et persistants.

Voir `ESP32/MILESTONE_PR236_RENDER_RASTER_FLAGS.md`. **Ne pas marquer #236 merge-ready ni avancer vers jalon C tant que la nervosité n'est pas élucidée.** Refaire au minimum une session répétée B et un témoin A comparable (même alimentation, CPU, scène, carte/PAK, logs normaux) ; conserver timings de phase et CRC/FNV. Ni toutes cartes, ni SAVE neuf, ni endurance, ni fingerprint binaire vérifiés.

---

## PR #236 / jalon A — retrait handles desktop `Render_t` : PASS CYD (27 octobre 2026)

**Code A flashé (attribution par branche, pas de SHA embarqué) : `5a90de29184f0cf28ce88d2cdecc6618d6b886c3`** sur `agent/esp32-render-retire-desktop-handles` depuis le vrai `main=3635b17fbab573ac67343034c1cdbb8408244623`, [PR #236](https://github.com/Kharn27/DoomRPG-RE/pull/236). [CI push #40566333068](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566333068) et [PR #40566344525](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40566344525) **SUCCESS**, après mise à jour tests-only des oracles de lifecycle sur une première CI en échec. `Render_t::spanFunction` et `piDIB` desktop-only, aucun texel/shape map-wide ; **Render=1456 B (−8 B), Game=0 Canvas=44 Total=2260** confirmé par boot réel. Shared framebuffer 38400 B intact ; autres propriétaires natifs inchangés.

**START→INTRO→Entrance→EXIT** : intro `ade0195d`, BSP `623f34e4`, arène `14095/c3882516`, première frame `71ca7465`, déplacements/rotations/strafe, Armor Shards `0→4→8→12`, dialogues88/89→opcode19, porte275 4 frames+HOLD/RELEASE, caisse56→Rocket, retour menu `0f2c9fc3`. **LOAD slot04 V11→Malwrath→EXIT** : monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, porte113, sprite324 draws `4→2→0`, Malwrath HP `11→6→2→0`, deux ripostes de 3 projectiles204 drainées avant dégâts, drop Health Vial, Flak Jacket, secret +5XP. Deux `RESIDENTRESET 141944→159952 released=18008 empty=1` ; SAVE non écrit ; `shapeData=mediaTexels=NULL`.

Heap8 gameplay `114004/largest86004` et menu `159952/largest110580` (vs #235B : +16/+16 B libres) ; aucun crash ou divergence RNG visible. `BOUNDARY-INLINE` et décalage x `0x40000000` des logs projectile préexistants, non corrigés. Pas de SAVE neuf, toutes cartes, endurance, fingerprint ni parité pixel exhaustive. Voir `ESP32/MILESTONE_PR236_RENDER_DESKTOP_HANDLES.md`. **Code A gelé au SHA ci-dessus ; clôture docs-only et CI post-doc, puis jalon B distinct sur cette même branche. Aucune fusion sans utilisateur.**

---

## PR #235 / jalon B — suppression du scratch palettes `Render_t` desktop : PASS CYD (27 octobre 2026)

**Code B testé sur le vrai classic CYD sans PSRAM, environnement normal `esp32-cyd` : `ff28238ad441fa6dafc307c326fdd59680f80332`**, branche `agent/esp32-render-retire-tmpline`, [PR #235](https://github.com/Kharn27/DoomRPG-RE/pull/235), base `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`. SHA attribué par campagne/branche flash (pas de fingerprint de binaire dans les logs). [CI code B push #40560076246](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560076246) et [PR #40560086753](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40560086753) **SUCCESS** (tests hôte et builds normal/bringup/trace). Jalon A PASS gelé à `89f22d69`, docs-only `15bb6e4f3a504dbb8ef3469d03b11827c170ed30`, CI docs push #40559669053/PR #40559679524 SUCCESS.

**Frontière B :** champs `Render_t::spanPalettes` et `newSpanPalette[16]` conditionnés desktop-only dans `src/Render.h` ; fonctions legacy `Render_SpanMode*` de `src/Render.c` non compilées sur CYD. Garde hôte interdisant leur lecture/écriture en natif. `sizeof(Render_t)` **1500→1464 B** statiquement vérifié au build et confirmé par le vrai boot (`Render=1464 Game=0 Canvas=44 Total=2268`, `RENDERCORE INIT bytes=1464`). Palette native `palettes.bin` 6560 B, raster, framebuffer, BSP, sprites, PAK, RNG, SAVE, gameplay inchangés.

**START→INTRO→Entrance→EXIT :** menu `0f2c9fc3`, intro première frame `ade0195d`, `INTRODISP recovered=34056`, BSP `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, **FIRST_FRAME `71ca7465` (8 murs/4430 pixels)**. Déplacements, rotations, strafe ; caisse127 `TRANSFORM` en Armor Shard, armure `0→4→8→12`, dialogue88 EV_DIALOG(8) repris EV_NEXTSTATE(19) `stateMutation=1`, dialogue suivant annulé `stateMutation=no`. Porte275 ouverture 4 frames et fermeture différée HOLD/RELEASE après tour monstre. Caisse56 transformée en Rocket ramassée (ammo3 `0→1`). EXIT sans SAVE, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, **`RESIDENTRESET heap8=141928→159936 released=18008 empty=1`**, menu `0f2c9fc3`, `ALIVE heap8=159936 largest8=110580`.

**LOAD V11 slot04→Malwrath→EXIT :** checkpoint `5604 B`, 30 monstres `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a` restaurés exacts ; activation `13→14` par porte113 ouverte en 4 frames puis refermée HOLD/RELEASE. Sprite324 `copies=4` et `draws=4→2→0` suivant proximité/clipping. Malwrath322 HP **`11→6→2→0`** (2 shotgun puis pistolet), mort `death4→corpse2`, deux ripostes de **3 projectiles204 chacune** avec `MALWRATHPROJECTILE CLEAR` avant chaque `MONSTERRETAL COMMIT`, joueur HP **`34→27→20`**, armure **`23→16→9`**. Drop Health Vial tile284 (HP `20→24`), Bullet Clips sprite324 tile317 (ammo1 `15→25`), Flak Jacket tile253 (armure `9→23`), secret portes112/111 `+5XP`. EXIT sans SAVE : **`RESIDENTRESET 141928→159936 released=18008 empty=1`**, menu `0f2c9fc3`, `ALIVE heap8=159936 largest8=110580`.

**RAM :** gameplay `ALIVE heap8=113988 largest8=86004` contre A `113972/86004` (**+16 B libres**), menu post-EXIT `159936/110580` contre A `159908/110580` (**+28 B libres**). `Render_t` -36 B ; écarts allocator 16/28 non attribués mécaniquement à la seule structure. `shapeData=mediaTexels=NULL` aux frontières. Aucun `panic`, `WORLD_POST fail` ou divergence RNG apparent dans les extraits.

**Limites :** `NATIVEFRAME BOUNDARY-INLINE` et abscisse `MALWRATHPROJECTILE.pos.x` décalée de `0x40000000` relativement à `NATIVESPRITE TRANSIENT.pos.x` persistent, hors-scope et non justifiées. Pas de nouveau SAVE, tests toutes-cartes, endurance, fingerprint embarqué, ni parité pixel à pixel intégrale ou A/B performance. **Geler code B au `ff28238ad` ; clôture docs-only, vérifier diff et CI post-doc puis PR merge-ready. Merge réservé à l'utilisateur.** Détails dans `ESP32/MILESTONE_PR235_RENDER_SPAN_PALETTE.md`.

---

## PR #235 — jalon A : retrait `Render_t::tmpLine`, PASS classic CYD (27 octobre 2026)

**Code A testé `89f22d69a2e4e7d4f6b08bde14f8c8564357ff62`**, branche `agent/esp32-render-retire-tmpline`, base exacte du `main=47466adb879c2e4be0965fd0e62de0bf1b6fb242`. CI code push #40547512112 / PR #40547636830 SUCCESS (host et trois firmwares). `Render_t` ESP32 sans `tmpLine` : 1532→1500 octets (assertion de compilation), transaction sprites -32 B ; oracle desktop/fixture géométrie hôte préservé. START→INTRO→Entrance→EXIT : intro `ade0195d`, première frame `71ca7465`, BSP `623f34e4`, arène `14095/c3882516`, caisse127 puis Armor Shard, dialogue88/EV_NEXTSTATE19 et annulation seconde boîte, porte275 ouverture/fermeture différée, EXIT propre. LOAD slot04 V11→Malwrath→EXIT : 5604 B, monstres/topologie/positions `beaeaccc/50e16fe3/e2a9d90a`, sprite324 quatre copies et draws 4→2→0, porte113, deux ripostes de 3 projectiles204 drainés avant dégâts, Malwrath HP11→7→0, drop Armor Shard, Flak Jacket et secret +5XP. Les deux EXIT donnent `RESIDENTRESET released=18008 empty=1` et menu `0f2c9fc3`. Heap8 gameplay `113972` et menu `159908` (+36 B libres vs PR #234), plus gros blocs 86004/110580 inchangés, `shapeData=mediaTexels=NULL`. Aucun fatal/RNG fail observé. Traces BOUNDARY-INLINE et décalage x projectile +0x40000000 préexistants et non résolus. Pas de toutes-cartes/endurance/SAVE neuf/pixel parity exhaustive/performance A/B. Les logs ne prouvent pas le SHA du binaire : attribution par branche/flash. Voir le dossier `ESP32/MILESTONE_PR235_RENDER_TMLINE.md`. **Code A gelé ; commits post-PASS docs-only, CI post-doc, puis jalon B distinct sur la même branche ; merge uniquement utilisateur.**

---

## PR #234 / jalon B — snapshot de visibilité sans `Render_t::tmpLine` : PASS CYD (27 octobre 2026)

**Code B éprouvé sur le vrai classic CYD sans PSRAM, environnement normal `esp32-cyd` : `675611bb274e89dc39bee12698274dc2d0f033b2`** (attribution par branche et campagne matérielle ; les logs n'impriment pas le SHA du firmware). Même branche `agent/esp32-bsp-cull-private-scratch` et [PR #234](https://github.com/Kharn27/DoomRPG-RE/pull/234) que le jalon A ; base `main=47d30a74f830720590527b6edc6459d97cf66f6d`. [CI du code B #40470486448](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40470486448) **SUCCESS** (gardes hôte, tests différentiels et builds normal/bringup/trace). Le jalon A est déjà documenté/figé au `6f278e4f`, clôture docs-only `33b07408684852937c6668d5f9f616f3e024d95a`, [CI post-doc A #40470052349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40470052349) SUCCESS.

**Contrat de changement B :** `esp_native_bsp_visibility.c` ne contient plus `Line_t tmpLine` dans les deux snapshots `Scratch before/after` et ne lit/restaure plus `r->tmpLine` dans `saveScratch/restoreScratch`. Le culler dispose déjà de son `Line_t` local (jalon A) et les lignes de profondeur sont locales ; transaction et comparaison des autres champs `Render_t` inchangées. `_Static_assert(sizeof(Scratch) <= 740U)` sur hôte 64 bits comme sur CYD 32 bits ; pas de nouveau buffer ou allocation. La garde hôte interdit la réintroduction des accès à `tmpLine` dans ce fichier. BSP immutable, columns live, z des portes, renderer, sprites, RNG, PA K, sauvegarde, HUD, framebuffer, `shapeData=mediaTexels=NULL` restent préservés. Le seul code B est `esp_native_bsp_visibility.c` et sa garde hôte ; cette clôture post-PASS ne doit modifier que les deux documents.

**Campagne matérielle B START → INTRO → Entrance → EXIT :** au boot `Render=1532B`, `Game=0B`, aucun objet `Player` legacy ; menu initial `0f2c9fc3`, intro `ade0195d`, libération `INTRODISP recovered=34056`, `/intro.bsp` `21823B` CRC `623f34e4`, arène `14095/c3882516`. **FIRST_FRAME `71ca7465`, 8 murs et 4430 px**. Déplacements, strafe et rotations, caisse127 `TRANSFORM` puis Armor Shard, armor `0→4→8→12`, dialogue88 `EV_DIALOG(8)` puis `EV_NEXTSTATE(19)` `stateMutation=1`, porte275 ouverte/fermée en quatre frames avec HOLD/RELEASE, caisse56 `TRANSFORM` en Rocket ramassée (`ammo3=1`), dialogue89 annulé sans mutation. EXIT sans SAVE, journal dialogue libéré `recovered=1144`, `RESIDENTRESET 141864→159872 released=18008 empty=1`, menu `0f2c9fc3` ; `ALIVE` ultérieurs `heap8=159872 largest8=110580`.

**Campagne matérielle B LOAD slot04 V11 → Malwrath → EXIT :** fichier `5604B`, 30 monstres restaurés `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a`, activation initiale 13 puis 14 après porte113. Porte113 4 frames puis fermeture différée HOLD/RELEASE, sprite324 `copies=4` et `draws=4→2→0`. Malwrath322 HP `11→6→2→0` sous trois attaques shotgun ; **deux ripostes de trois projectiles204** chacune drainées (`MALWRATHPROJECTILE CLEAR` avant `MONSTERRETAL COMMIT`) ; HP joueur `34→27→20`, armure `23→16→9`, attaque/missile avec `rngExact=yes`. Drop Health Vial au tile284 matérialisé et ramassé (HP `20→24`), Flak Jacket tile253 (armure `9→23`), secret portes112/111 `+5 XP`. EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, deux `ALIVE` post-exit `heap8=159872 largest8=110580`. Heap8 gameplay stable `113936/86004`, après allocation journal START `112792/86004` (caisse56 peut laisser `112752`).

**Limites :** absence de `WORLD_POST fail`, panic et divergence RNG dans les extraits, mais ni toutes-cartes, ni endurance, ni SAVE neuf, ni fingerprint embarqué, ni équivalence pixel à pixel de toutes les vues. `NATIVEFRAME BOUNDARY-INLINE` préexistant et décalage `MALWRATHPROJECTILE.pos.x - NATIVESPRITE TRANSIENT.pos.x = 0x40000000` toujours visibles, non corrigés et non qualifiés. L'utilisateur perçoit une meilleure nervosité ; préviews `MOVE~95–109ms`, `TURN~198–209ms` sur les séquences observées, mais **aucun A/B contrôlé et aucune attribution causale** au retrait du snapshot. Ne pas modifier `PlatformVideo_present()` sans milestone séparé. **Geler le SHA de code B à `675611bb` ; après ce PASS, documentation seulement, comparer le diff, CI post-doc obligatoire, PR ready-for-review si verte ; merge exclusivement par l'utilisateur.**

---


## PR #234 / jalon A — culling BSP à scratch privé, PASS classic CYD (27 octobre 2026)

**Code du jalon matériellement éprouvé : `6f278e4fa7919a4e90da4914d530abeb470c851d`** sur branche `agent/esp32-bsp-cull-private-scratch`, créée depuis le `main=47d30a74f830720590527b6edc6459d97cf66f6d` (merge #232). [PR #234](https://github.com/Kharn27/DoomRPG-RE/pull/234) ; [CI code #40410357224](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40410357224) **SUCCESS** : différentiel géométrique C (10 000 cas), gardes de 23 ABI Render et builds `esp32-cyd` normal, bringup, trace. Les logs Serial fournis ne contiennent **pas de fingerprint embarqué du SHA** ; l'attribution au SHA vient de la branche/code préparé et du parcours de validation demandé, pas d'une auto-identification binaire.

**Frontière A :** `EspNativeRenderGeometry_cullBounds(view, x1,y1,x2,y2)` ne reçoit plus de `Line_t` / `struct Line_s* scratch` ni de copie de `Render_t::tmpLine`. Le seul `Line_t localLine={0}` naît dans le culler ; ses x/y sont écrits avant le clip et les z issus de l'ancien `tmpLine` n'influençaient pas le booléen de culling. `esp_native_first_frame.c::walkNodes` et `esp_native_bsp_visibility.c::walkNode` lui transmettent les bornes `EspMapNode` avec casts `(short)`. Les colonnes d'occlusion restent live et consultées sans mutation ; les transforms/frustum/projection, porte z animée, plancher/plafond, `Render_t` restant, `shapeData/mediaTexels=NULL`, RNG, gameplay, PAK et SAVE ne changent pas. Le comparateur hôte conserve l'oracle desktop pour la décision et exige `native.tmpLine` inchangé ; l'oracle peut muter son propre `tmpLine` sans incidence sur la décision.

**Vrai CYD, parcours START → INTRO → Entrance → EXIT :** menu Start armé, player fresh `e745fce9`, intro `ade0195d`, dispose `recovered=34056`, BSP `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, **FIRST_FRAME `71ca7465`** (8 murs, 4430 px), `RESIDENTGAMEPLAY READY`. Avance/rotation/strafe, caisse127 TRANSFORM en Armor Shard puis ramassage, armure `0→4→8→12`, dialogue88 opcode8 avec reprise opcode19 `stateMutation=1`, porte275 ouverte 4 frames et navigation après ouverture ; EXIT sans SAVE, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, `RESIDENTRESET released=18008 empty=1`, menu FNV `0f2c9fc3`, heap8/largest8 `159872/110580`.

**Vrai CYD, LOAD slot04 V11 → Malwrath → EXIT :** `5604B`, trente monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation restaurée 13 puis 14 après porte113. Clipping sprite324 copies4, dessins `4→2→0`, quatre frames porte113 + fermeture HOLD/RELEASE post-tour. Malwrath322 : **deux salves de trois projectiles204**, drainage intégral avant `MONSTERRETAL COMMIT`, joueur HP `34→27→21`, armure `23→16→10`. Deux coups shotgun : Malwrath HP `11→7→0`, mort `death4→corpse2`, Armor Shard drop au tile285 et ramassé ; Bullet Clips sprite324 ramassées, Flak Jacket, secret portes112/111 +5 XP. EXIT sans SAVE : `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, heap8/largest8 `159872/110580` stable. Gameplay `113936/86004` hors journal ; START avec journal `112792/86004`. `shapeData=mediaTexels=NULL` aux frontières diagnostiquées.

**Observations et limites :** aucun `WORLD_POST fail`, panic ou `RNG_REPLAY_DIVERGED` visible dans ces deux extraits. `NATIVEFRAME BOUNDARY-INLINE` et abscisse `MALWRATHPROJECTILE` supérieure de `0x40000000` à la position `NATIVESPRITE TRANSIENT` restent **préexistants, non corrigés et non qualifiés comme inoffensifs**. Déplacements `~103–126ms` par preview, rotation deux frames `~219–227ms`, sensations encore « un poil molles » : pas de démonstration A/B ni de modification de cadence ou `PlatformVideo_present()`. Pas de parité exhaustive toutes cartes, SAVE neuf, test d'endurance ou fingerprint du firmware. **Gel du code du jalon A au SHA `6f278e4f` : fermeture par documentation uniquement ; le prochain jalon B sera un nouveau changement de code sur la MÊME branche, avec sa propre CI et son test CYD ; merge exclusivement utilisateur.**

---


## PR #232 — traversée BSP depuis EspMapNode sans Node_t desktop, PASS ciblé CYD (26 octobre 2026)

**Deuxième campagne Serial CYD START/EXIT + LOAD slot04/EXIT (26 octobre 2026, après PASS initial, mêmes frontières #232) :** première frame Entrance toujours `71ca7465` / 8 murs / 4430 px, intro frame `ade0195d` et disposal `34056B`, arène `14095/c3882516`. Caisse127 BREAK_REMOVE, caisse56 TRANSFORM puis Armor Shard au tile867 ; pickups armure `0→4→8→12`. Dialogues 88 et 89 `EV_DIALOG(8)` suivis par `EV_NEXTSTATE(19)` (`stateMutation=1`), porte275 ouverte et refermée après séquence HOLD/RELEASE. LOAD V11 slot04 `5604B`, `MONSTERSTATE=beaeaccc`, topo `50e16fe3`, pos `e2a9d90a`, activations `13→14`, porte113 ouverte/fermée, sprite324 quatre copies (`draws=4→2→0`). Malwrath322 : shotgun HP `11→8→4→0`, deux ripostes de 3 projectiles204 entièrement drainées avant `MONSTERRETAL COMMIT` (`playerHP 34→30→25`, armure `23→19→14`), drop Health Vial puis pickup, ammo sprite324 ramassée. Chaque EXIT : `RESIDENTRESET 141864→159872 released=18008 empty=1`, menu FNV `0f2c9fc3`, `heap8/largest8=159872/110580`; gameplay `113936/86004`, `shapeData=mediaTexels=NULL`, SAVE non écrit. Aucun `WORLD_POST fail`, panic ou divergence RNG dans cette série. `NATIVEFRAME BOUNDARY-INLINE` et coordonnée x de `MALWRATHPROJECTILE` restent des traces déjà connues, non corrigées ici. Cette deuxième série n'a pas reproduit le secret +5XP (couvert dans le PASS initial). L'extrait Serial ne contient pas de fingerprint du binaire : il confirme la campagne #232, **sans prouver indépendamment un SHA du firmware**. Aucun changement de code après les PASS ; pas d'affirmation de pixel-parité exhaustive ni d'amélioration de performance.

**Code exact flashé et exécuté sur le vrai classic CYD sans PSRAM (firmware normal `esp32-cyd`) : `a6bbb6b44d55ce58148482114c57ec68ba3d178d`**, branche `agent/esp32-bsp-native-node-direct`, base exacte du vrai `main=3f6875ee7f2d3572eff867e2426c5072dc0e267c` après merge #231 ; [PR #232](https://github.com/Kharn27/DoomRPG-RE/pull/232). [CI du code #40312993500](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40312993500) **SUCCESS** : gardiens d'ABI/tests hôtes et builds `esp32-cyd` normal/bringup/trace. **Aucun test matériel n'est revendiqué au-delà des deux parcours Serial ci-dessous.**

**Contrat natif :** `esp_native_first_frame.c::walkNodes` et `esp_native_bsp_visibility.c::walkNode` consomment directement le `EspMapNode compact` immutable retourné par `EspMapRuntime_getNode` ; plus de `Node_t` desktop temporaire ni de `memset`/copie de champs `args1/args2` dans ces traversées. Les quatre bornes sont passées au `EspNativeRenderGeometry_cullBounds` avec des casts explicites `(short)` identiques à l'ancien élargissement signé 16 bits. L'ordre de récursion/front-to-back, `args1/args2`, le scratch local dérivé de `render->tmpLine`, la lecture live de `columnScale`, les portes z animées et les autres références au petit `Render_t` restent inchangés. Garde hôte ajouté à `native_render_raster_abi_retirement_host.py`. Aucun nouveau backing ZIP, allocation, entité/world mutation ou framebuffer ; `shapeData` et `mediaTexels` restent NULL.

**START → INTRO → Entrance → EXIT, preuve matérielle :** intro `ade0195d`, libération intro `recovered=34056`, `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516`, `FIRST_FRAME=71ca7465` (8 murs/4430 pixels), `RESIDENTGAMEPLAY READY`. Déplacements/rotations, caisse127 `BREAK_REMOVE`, caisse56 `TRANSFORM`, Armor Shards `0→4→8`, dialogue événement82 opcode8 puis continuation opcode19 `stateMutation=1`, porte275 ouverture quatre frames et fermeture différée HOLD/RELEASE post-tour monstre. EXIT sans SAVE, `DIALOGCHAIN OWNER-RELEASE recovered=1144`, `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159872/largest8=110580` stable sur deux témoins ALIVE.

**LOAD slot04 V11 → Malwrath → EXIT :** `5604 B`, restauration exacte de 30 monstres `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `13→14` après ouverture porte113 (quatre frames). Deux ripostes Malwrath322 à **trois projectiles204 chacune** correctement drainées avant chaque `MONSTERRETAL COMMIT` : HP joueur `34→30→25`, armure `23→19→14`; shotgun HP monstre `11→8→4→0` avec mort `death4→corpse2`, drop Health Vial créé puis ramassé, secret portes112/111 +5XP. Sprite324 `copies=4`, `draws 4→2→0` lors du rapprochement ; porte113 fermeture HOLD/RELEASE quatre frames. EXIT sans SAVE, `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3` et `heap8=159872/largest8=110580` stables. `heap8=113936/largest8=86004` pendant les deux sessions hors journal dialogue ; `shapeData=mediaTexels=NULL`.

**Limites non modifiées :** pas de `WORLD_POST fail`, panic ni divergence RNG apparents dans les logs transmis. `NATIVEFRAME BOUNDARY-INLINE` préexistant se reproduit sans autre faute ; `MALWRATHPROJECTILE` affiche encore un x décalé de `0x40000000` face à `NATIVESPRITE TRANSIENT`, observation de journal distincte, pas une preuve de corruption. Cadence peu nerveuse à investiguer séparément : MOVE preview `115–141ms` environ, TURN à deux previews `~249–256ms`, LARGE-WARM START `123.435ms` / LOAD `101.106ms`, sans A/B contrôlé ni attribution causale à #232. Aucune preuve all-maps, SAVE neuf, pixel-parité exhaustive, test d'endurance ou évaluation visuelle explicite dans ce message. **Geler le code matériel à `a6bbb6b4` : commits suivants documentation uniquement sur #232 ; vérifier CI post-doc avant ready-for-review ; merge exclusivement utilisateur.**

---

## PR #231 / 2e jalon — culling BSP indépendant de Render_t, PASS CYD (26 octobre 2026)

**Code exact testé matériellement en `esp32-cyd` : `efad8a2ffe018bb8319298e29b20065845c5360e`**, branche `agent/esp32-retire-last-render-clip-abi`, base `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6`. CI [push #40236074792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40236074792) et [PR #40236078052](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40236078052) **SUCCESS**, différentiel hôte 10 000 cas, 23 ABI Render et builds normal/bringup/trace. Ce PASS est **postérieur et distinct** du premier PASS clipping `1c1a715e8c23f562f53f301b02449e8ada8b09ce` documenté ci-dessous.

**API native validée :** `EspNativeRenderGeometry_cullBounds` ne reçoit plus `Render_t` ni `Node_t` : vue `EspNativeRenderCullView` capturée une fois par traversal, colonne d'occlusion `const int*` consultée en direct et scratch de ligne local (copié depuis `render->tmpLine` avant chaque cull). Le culler ne touche plus le vrai `tmpLine`. Deux consommateurs : `esp_native_first_frame.c` et `esp_native_bsp_visibility.c`, les deux ordres récursifs couverts. Clipping interne pur, adaptation de z des portes animées seulement via l'adaptateur explicite. Les autres usages du graphe Render n'ont pas été retirés.

**START / INTRO / Entrance / EXIT :** `FIRST_FRAME=71ca7465`, BSP CRC `623f34e4`, arène `14095/c3882516`, MOVE/TURN/STRAFE, caisse127, pickups armure 0→4→8→12, dialogue88 BACK-cancel, porte275 4 frames et HOLD/RELEASE différé ; EXIT `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`. **LOAD slot04 / Malwrath / EXIT :** monstres30 `beaeaccc`, topologie `50e16fe3`, position `e2a9d90a` restaurés ; porte113 4 frames, activation monstre322 13→14, clipping sprite324 `draws 4→2→0`, quatre ripostes Malwrath à trois projectiles204 chacune résolues après animation, shotgun HP monstre `11→8→5→0`, drop ramassé, secret +5XP, sortie `empty=1`, même MENU FNV. Utilisateur : « pas vu de glitch ou autre ».

**RAM / limites :** `shapeData=mediaTexels=NULL`, `heap8=113936/largest8=86004` en gameplay, MENU `159872/110580` après EXIT, sans erreur `WORLD_POST`, panique ou anomalie RNG visible. Fluidité jugée encore peu nerveuse : previews MOVE ~102–128ms, TURN ~219–234ms, LARGE-WARM START 117.846ms / LOAD 81.884ms (sans A/B contrôlé). `NATIVEFRAME BOUNDARY-INLINE` et abscisse loggée des projectiles restent à auditer séparément. Ne pas inférer all-maps, pixel parity exhaustive, SAVE neuf ou gain de performance. **Code hardware figé au SHA `efad8a2f` ; commits suivants docs-only, CI post-doc, merge exclusivement par l'utilisateur.**

---

## PR #231 — dernière ABI Render_clipLine retirée : PASS matériel CYD (25 octobre 2026)

**Code exact testé en firmware normal `esp32-cyd` : `1c1a715e8c23f562f53f301b02449e8ada8b09ce`**, branche `agent/esp32-retire-last-render-clip-abi` créée à partir du vrai `main=4e9efc4b064ce65eb311fbaa4fedd4b4f84632a6` (merge #230). [PR #231](https://github.com/Kharn27/DoomRPG-RE/pull/231). CI **SUCCESS** sur ce même code, [push #40215912165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215912165) et [PR #40215950660](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40215950660) : tests hôte, différentiel géométrique sur 10 000 cas, garde des **23 ABI Render retirées**, builds PlatformIO normal/bringup/trace. Les SHAs intermédiaires en échec CI, avant correctifs du comparateur de types et du garde header, ne sont **pas** des firmwares validés.

**Frontière native permanente :** `Render_clipLine(Render_t*,Line_t*)` ne fait plus partie de l'ABI ESP32 et son ancien `--wrap=Render_clipLine` est retiré ; le prototype reste uniquement desktop, et le corps de `src/Render.c` reste oracle inchangé. `EspNativeRenderGeometry_clipLine(struct Line_s*)` effectue en place les six chemins de clipping frustum 16.16 avec interpolation x/y/z, ordre/aliasing des sommets hérités, sans `Render_t` en argument. `EspNativeDynamicLineRender_clipLine` préserve **explicitement** le traitement `z` transitoire des portes animées, les comparaisons de `builtZ/desiredZ`, et le diagnostic fail-closed de géométrie ; tous les points de clipping murs, profondeur BSP et sprites y passent. À l'inverse, le clipping de culling bounds, appelé à l'intérieur du même fichier C et jamais intercepté par le wrapper linker historique, reste **pur**. Ne jamais déplacer l'adaptation de porte dans le clipper pur ou modifier son ordre d'appel sans nouveau jalon. Aucune réintroduction de graphes legacy/ZIP runtime/`shapeData`/`mediaTexels`, framebuffer, allocation, RNG ou mutation gameplay.

**Preuve physique START → INTRO → Entrance → EXIT :** menu Start armé `fec57f30`, PlayerState fresh `e745fce9`, premier écran intro `ade0195d`, dispose `recovered=34056`. `/intro.bsp` CRC `623f34e4`, arène `14095/c3882516` ; `ENGINESESSION FIRST_FRAME=71ca7465` (8 murs, 4430 pixels) puis `RESIDENTGAMEPLAY READY`. PASS_TURN, mouvements/rotations/strafes y compris preview, caisse127 retirée puis caisse56 transformée, deux Armor Shards armure `0→4→8`, dialogue88 opcode8 affiché et continuation opcode19 `stateMutation=1`, porte275 ouverte en **4 frames**, fermée après HOLD/RELEASE à la fin du tour monstre. Aucun `WORLD_POST fail`, panic ou divergence RNG signalés. EXIT sans SAVE : journal dialogue libéré `recovered=1144`, `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 menu `159872`, largest8 `110580`.

**Preuve physique LOAD V11 slot04 → Malwrath → EXIT :** checkpoint `5604 B`, mêmes CRC/arène ; restauration exacte des **30 monstres** `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation `13→14` après ouverture porte113. `NATIVESPRITE CROSS` sprite324 quatre copies avec `draws=4→2→0` et clipping explicite, selon proximité ; porte113 ouverture **4 frames**, fermeture HOLD/RELEASE **4 frames** post-monster-turn. Shotgun trois attaques sur Malwrath322 : HP monstre `11→8→4→0`, mort `death4→corpse2`, drop Health Vial matérialisé/ramassé, trois projectiles204 par riposte sur deux ripostes complètes, résolution `MONSTERRETAL COMMIT` après vidage projectile : HP joueur `34→30→25`, armure `23→19→14`; preflight `rngRollback=yes`, commit RNG seulement au bon moment. Secret portes112/111 +5 XP, autres pickups et mouvements, EXIT sans SAVE `RESIDENTRESET released=18008 empty=1` puis MENU `0f2c9fc3`. Heap8 en gameplay `113936/largest8 86004` stable sur les `ALIVE` sans journal ; START descend temporairement à `112792` avec propriétaire dialogue. `shapeData=mediaTexels=NULL` aux frontières instrumentées.

**Limites / suivi :** verdict utilisateur **« visuellement c'est ok, pas de régression »** sur ces deux parcours, pas une parité de pixels prouvée pour toute la carte ou toutes les maps, ni SAVE neuf, ni test exhaustif des variations des portes. `NATIVEFRAME BOUNDARY-INLINE` est préexistant et observé pendant START sans fail. Décalage préexistant des abscisses `MALWRATHPROJECTILE` de `0x40000000` par rapport à `NATIVESPRITE TRANSIENT` encore visible, **non corrigé** et ne démontre pas un bug de trajectoire. **Nervosité :** l'utilisateur juge le jeu jouable mais pas encore assez nerveux ; MOVE preview `~103–116ms`, TURN total `~216–232ms`, LARGE-WARM `92.299ms` (START) / `83.002ms` (LOAD), chiffres par parcours non contrôlés, sans établir de gain/perte causal par ce jalon. Optimisation uniquement après profilage séparé PAK/cache/sprite/input ; ne pas toucher `PlatformVideo_present()` ou au flash dégâts par intuition. **Code de `1c1a715e` gelé après PASS, commits suivants documentation seulement ; CI post-doc requise ; merge par l'utilisateur, jamais automatique.**

---

## PR #230 / Rendu unifié des dégâts — PASS visuel 4 côtés sur CYD (25 octobre 2026)

**Code exact flashé en firmware normal `esp32-cyd` et accepté visuellement par l'utilisateur : `27453985033a830f41bf2b516d33fa252c1426fc`.** Branche `agent/esp32-damage-cue-border-independence`, base exacte `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457`, [PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230). CI sur le code réellement testé : [push #40208925698](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40208925698) et [PR #40208929067](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40208929067) **SUCCESS**, avec tests C hôte, comparaison d'ABI et builds PlatformIO normal/bringup/trace. Verdict utilisateur : « le rendu que je voulais est parfaitement obtenu », avec réserve explicite sur la nervosité générale. Cette preuve **remplace la conception finale décrite dans le sous-jalon #230 précédent ci-dessous** : l'ancienne bande autonome/FIFO et son extinction indépendante ont été retirées, elles ne décrivent PAS le code final testé.

**Architecture validée :** un seul `viewportFlash` propriétaire du contour opaque rouge RGB565 `b800` de **2px / 944 pixels** et de l'extension directionnelle intérieure translucide **10px** (épaisseur côté totale **12px logiques**, RGB565 blend 50 % avec `fa20`). L'horloge unique de **500ms** commande conjointement trois impulsions demandées **105ms ON / 65ms OFF**, puis restitution commune au plus tard à l'expiration ; les flashes blancs de pickup restent continus pendant 500ms. Aucun FIFO de direction, scheduler/timestamp indépendant, tâche FreeRTOS, seconde animation directionnelle, allocation heap, PAK/SD I/O ou framebuffer supplémentaire. Snapshot statique limité à **1560 texels/3120 B** pour l'extension + contour existant. Les tests hôtes couvrent les quatre côtés, les phases ON/OFF, pixels restaurés, changement d'attaque, retry des présentations, fresh world redraw ON/OFF, entrée AUTOMAP/touch/menu, et la continuité des flashes blancs. Les durées réelles de chaque ON/OFF ne sont **pas** mesurées indépendamment sur CYD par le Serial normal ; le retour visuel confirme néanmoins le clignotement synchronisé.

**Preuve Serial physique LOAD → combat → EXIT :** slot04 V11 `5604B`, carte1 `/intro.bsp` CRC `623f34e4`, arène `14095B/c3882516`, monstres 30 `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation 13→14 ; choix shotgun, déplacement tile281→282, Health Vial 33→34, porte113 quatre frames, Malwrath sprite322 **4 ripostes réelles**, trois tirs projectile204 par riposte. `DAMAGEBORDER DIRECTION/PAINT` en ordre **FRONT probe1 / RIGHT probe2 / BACK probe3 / LEFT probe4** ; dans les quatre cas `innerAlpha=50pct`, `thickness=12`, `additionalPresent=no`, `VIEWFLASH PAINT blink=3x105ms-on/65ms-off` et `EXPIRE elapsedMs=503/502/502/500 targetMs=500 restored=one-border-including-direction`. `MONSTERRETAL COMMIT` joueur HP **34→28→23→17→7**, armure **23→17→12→6→0**, avec `rngRollback=yes` sur les préflights, puis commit et tournants cohérents. Les FNV framebuffer des frames de riposte varient selon pose et contexte comme attendu ; ne pas revendiquer une parité générale de rendu sur toutes les cartes.

**Fin de session et RAM :** `RESIDENTRESET ... released=18008 ... empty=1` ; EXIT confirmé sans écriture SAVE, menu `frame=0f2c9fc3`, `heap8=159872 largest8=110580`. Gameplay `heap8=113936 largest8=86004` stable dans les témoins `ALIVE`; `shapeData=mediaTexels=0` au ready et cleanup. Aucune faute de RNG, crash ou résidu visuel mentionné dans le parcours. Ne pas attribuer de preuve à START/INTRO pour **ce** SHA (essais précédents uniquement), ni à sauvegarde neuve, gauche sur d'autres monstres ou toutes cartes.

**Observation à suivre distinctement — cadence ressentie trop lente :** même checkpoint sur l'essai de code précédent `59624eeb`, LARGE-WARM `64.370ms` (sprite `28.087ms`) et mouvement `90.149ms`, rotation témoin `185.563ms` ; maintenant LARGE-WARM `83.508ms` (sprite `46.843ms`), mouvement `102.668ms`, rotation `219.432ms`. Comparaison NON contrôlée entre runs, mais temps sprite accrus dès le chargement avant tout clignotement : le rendu de dégâts n'est pas une cause démontrée. Ne pas toucher prématurément `PlatformVideo_present()` ni altérer le nouveau flash visuellement validé pour « cacher » la régression ; mesurer PAK/cache/sprite et la cadence input/render dans un jalon borné séparé. Les anciens logs `MALWRATHPROJECTILE x=10737436xx` et `NATIVEFRAME BOUNDARY-INLINE` restent des sujets préexistants hors périmètre. **Code visuel gelé au SHA testé : seulement documentation post-PASS. Performance/nervosité à suivre explicitement, merge utilisateur uniquement.**

---

## PR #230 — séparation pixel-exclusive des signaux de dégâts, PASS CYD ciblé (25 octobre 2026)

**Code firmware normal `esp32-cyd` validé visuellement par l'utilisateur sur le vrai classic CYD sans PSRAM : `b1e7733ca81e0dbdf8e40d4586071243426c8a75`.** Branche `agent/esp32-damage-cue-border-independence`, base du vrai `main=fc75b87cdb3edfaeae974acd8a0141fc47b55457` (merge #229), [PR #230](https://github.com/Kharn27/DoomRPG-RE/pull/230). CI du SHA de code : [push #40139413687](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139413687) et [PR #40139418203](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40139418203) **SUCCESS** (tests host et builds normal/bringup/trace). Le tout premier essai au SHA `f2a3c35c83f6d2af0f48526cdc9119d61c0cb708` était **FAIL visuel matériel** : un fragment du cadre rouge restait après son extinction. La correction du mélange des couleurs ne suffisait pas : la bande et le cadre possédaient encore des pixels communs. **Ne pas considérer ce premier SHA comme validé.**

**Frontière finale :** dans `esp_native_gameplay_action_engine.c`, le cadre rouge conserve ses deux pixels de périmètre du viewport logique 160×80 (944 pixels) et la bande directionnelle conserve 10 pixels d'épaisseur mais occupe seulement l'intérieur : FRONT y22..31 / x2..157, BACK y88..97 / x2..157, LEFT x2..11 / y22..97, RIGHT x148..157 / y22..97. Leurs ensembles de pixels sont disjoints, y compris aux coins. Suppression de la compensation précédente par lecture du snapshot du cadre ; chaque bande continue de restaurer uniquement ses propres pixels. Le flash du périmètre peut maintenant expirer indépendamment d'une bande encore allumée ou de la file des dégâts. Pas de nouveau framebuffer, de BSS ajouté, d'allocation, de lecture PAK, de modification RNG/monster turn/HP/SAVE ni de retard de gameplay. Les tests hôte gardent FRONT/RIGHT/BACK/LEFT, deux impulsions, coexistence de plusieurs impacts, les deux ordres de restauration, et surtout **extinction du cadre alors que la bande frontale est toujours allumée** avec restauration exacte sans résidu.

**Serial matériel utilisateur — LOAD V11 slot04 → Entrance → Malwrath (FRONT puis RIGHT) :** checkpoint `5604 B`, carte1 `/intro.bsp`, BSP CRC `623f34e4`, arène `14095 B / c3882516` ; restauration des 30 monstres et positions `beaeaccc/e2a9d90a`, topologie `50e16fe3`, activation 13→14, session visible. Health Vial 33→34/34, sélection shotgun depuis HUB, porte113 ouverte en quatre frames, Malwrath sprite322 et animation à trois tirs projectile204, puis deux `MONSTERRETAL COMMIT` : **HP joueur 34→29 puis 29→23, armure 23→18 puis 18→12**. Première direction `[DAMAGECUE] QUEUE/ON side=FRONT probe=1 redBorder=visible`, `DONE onMs=122/143 gapMs=79 delayed=no`, `[VIEWFLASH] EXPIRE elapsedMs=503 targetMs=500`. Deuxième direction `RIGHT probe=2`, `DONE onMs=123/148 gapMs=79 delayed=no`, `VIEWFLASH EXPIRE elapsedMs=504 targetMs=500`. Les périodes observées sont supérieures aux 85/45 ms nominaux du fait de la cadence de service ; **ne pas les présenter comme des 85/45 ms exacts**. L'utilisateur confirme « Pour moi c'est ok visuellement ». Le cadre de 500 ms et les bandes finissent proprement dans ce parcours, **sans fragment rouge restant constaté**.

**Invariants et limites :** `heap8=113768` / `largest8=86004` sur les `ALIVE` pendant gameplay avant/après les impacts, `shapeData=mediaTexels=0` à `ENGINESESSION READY`; aucun crash, faute d'invariant ou divergence RNG apparente dans l'extrait. Le log projectile x `10737436xx` face aux transients x `18xx/17xx` reste une anomalie de représentation **préexistante et non corrigée**, sans preuve de trajectoire incorrecte. Le test présent couvre visuellement **FRONT et RIGHT uniquement**, pas LEFT/BACK sur hardware, pas de SAVE/EXIT dans l'extrait, pas de preuve toutes cartes/pixels/endurance. **Geler le code à `b1e7733c` ; après ce PASS, seulement commits docs et CI post-doc. PR merge-ready après vérification, merge par l'utilisateur uniquement.**

---

## PR #229 / Jalon J — interpolation de clipping privée, PASS CYD (24 octobre 2026)

**Code firmware `esp32-cyd` effectivement testé sur le classic CYD sans PSRAM : `70e8af2b66357936eb6e6df39ad98b794e59b949`.** Branche `agent/esp32-native-point-transform`, base main `d249bb5ab6002e93b498bf12459162b4f502f7c5`, [PR #229](https://github.com/Kharn27/DoomRPG-RE/pull/229). CI de ce code : [push #40133269693](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40133269693) et [PR #40133272703](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40133272703) **SUCCESS** (host différentiel, guards, builds normal/bringup/trace). `Render_clipVertex(Render_t*,Vertex_t*,Line_t*,int,int)` retiré de l'ABI ESP32, déclaration `src/Render.h` rendue desktop-only, implémentation remplacée par `static clipVertex(Vertex_t*,Line_t*,int,int)` appelée par les six branches de `Render_clipLine` ; arithmétique `FixedDiv/FixedMul` x/y/z et aliasing des sommets inchangés, desktop `Render.c` toujours oracle. **21 ABI Render retirées, 2 primitives legacy encore exportées** (`Render_cullBoundingBox`, `Render_clipLine`). Ce changement n'affecte ni l'injection explicite des plans du jalon I, ni PAK/cache, RNG/gameplay, UI/animation ou sauvegarde.

**START → INTRO → Entrance → EXIT sur le vrai CYD : PASS.** Intro FNV `ade0195d`, intro dispose `+34056B`, source BSP CRC `623f34e4`, arène `14095B/c3882516`, FIRST_FRAME `71ca7465` (8 murs, 4430 pixels). Cache SMALL-COLD/SMALL-WARM/LARGE-LEARN/LARGE-WARM/FINAL-READY terminé, `TRANSITIONLOAD RELEASE progress=100`, `ENGINESESSION FRESH-VISIBLE` puis `RESIDENTGAMEPLAY READY`. Déplacements 904→872→840→839→838→837→836→835, rotations 64→0→64→128→64→0→192, strafe 835→834, exposition de sommets/clipping ; caisse127 RNG first254 `BREAK_REMOVE` (pas de piège), deux Armor Shards armure 0→4→8, porte275 ouverte puis close HOLD/RELEASE après monster turn, dialogue89 opcode8 ouvert puis annulé `resume=no stateMutation=no`, HUB et EXIT. `RESIDENTRESET released=18008 empty=1`, `SYSEXIT MENU-READY frame=0f2c9fc3`.

**LOAD V11 slot04 → Malwrath → EXIT sur le vrai CYD : PASS.** Slot 5604B, 30 monstres restaurés FNV `beaeaccc`, topologie `50e16fe3`, positions `e2a9d90a`, activation 13→14 et source map1 `c3882516`; première session visible et `RESIDENTGAMEPLAY READY`. Sélection shotgun via HUB weapons (weapon2→3), pickup Health Vial 33→34/34, porte113 quatre frames, sprite324 CROSS copies4 avec `draws=4→2→0` / `clip=0→2→4` selon proximité, Malwrath322 trois ripostes complètes à trois tirs projectile204, `MONSTERRETAL COMMIT` HP joueur 34→30→26→20 et armure23→19→15→9. Trois tirs shotgun ennemi `hp11→8→5→0`, mort visual `death4→corpse2`, `dropMaterialize=none` sur ce run (ne pas inventer de drop), bonus Bullet Clips +10, Flak Jacket armure9→23, secret portes112/111 +5XP. Porte113 fermeture différée HOLD/RELEASE/POST-MONSTER-COMPLETE. EXIT sans SAVE, `RESIDENTRESET empty=1`, MENU `0f2c9fc3`.

**Mémoire et invariants :** heap8 gameplay `113768`, largest8 `86004` stable ; menu `159704`, largest8 `110580` après les deux EXIT ; journal dialogue START `112624`, libéré au teardown. `shapeData=0` et `mediaTexels=0` au démarrage, session et cleanup ; zéro défaillance `WORLD_POST`, crash ou divergence RNG visible dans ces logs. Limite de preuve : ces itinéraires ne couvrent pas toutes les cartes/segments/effets visuels, et la seule equality FNV globale contrôlée ici est la première scène à pose d'origine.

**Observations indépendantes préexistantes toujours ouvertes :** `NATIVEFRAME BOUNDARY-INLINE` observé à certaines rotations sans FAIL ; `MALWRATHPROJECTILE FRAME pos=10737436xx` contre `NATIVESPRITE TRANSIENT pos=18xx` (différence `0x40000000` inexpliquée dans les journaux, pas une preuve de trajectoire fausse) ; `DAMAGECUE DONE delayed=yes` pour probe1 `onMs=321/309 gapMs=440`, probes2/3 `delayed=no`. Rien de ceci n'est corrigé, contourné ni dissimulé dans J. **Geler le code de J au SHA testé ; uniquement docs pour clôturer PR #229, merge utilisateur uniquement.**

---

## PR #229 / Jalon I — reset colonnes explicite + plans texturés : PASS matériel (24 octobre 2026)

**Firmware normal `esp32-cyd` testé sur le classic CYD : code `3fe4011cb4b9c2adb1a292f2cbfc718364b66681`**, branche `agent/esp32-native-point-transform` issue de main `d249bb5ab6002e93b498bf12459162b4f502f7c5`. CI corrective [push 40090695244](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40090695244) et [PR 40090699598](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40090699598) SUCCESS. `Render_initColumnScale` retiré de l'ABI ESP32 (20 Render ABI retirées, 3 primitives géométriques encore actives), `EspNativeRenderGeometry_resetColumns` borné, **plans floor/ceiling injectés explicitement** par `EspNativeWorldPlane_renderAtColumnReset` après reset et avant BSP. Ancien `--wrap=Render_initColumnScale` supprimé ; `Render_cullBoundingBox` wrapper préservé. Test différentiel 10k cas + largeurs 0..160 et garde de l'ordre de rendu.

**Incident du SHA précédent `d0e102a7ce8b1bb68688522bd3ebcbc549064d4c` : FAIL CYD réel** : `FIRST_FRAME eb943db2` au lieu de `71ca7465`, `TURNFRAME fail=WORLD_POST planes=no`, bloqué au chargement. Cause vérifiée : ancienne fonction traversait un wrapper qui peignait aussi les plans ; reset direct supprimait l'effet de bord. Correction ciblée ; jamais compter le SHA défaillant comme validé.

**START → INTRO → Entrance → EXIT, SHA corrigé :** intro premier FNV `ade0195d`, dispose +34056B, source `/intro.bsp` CRC `623f34e4`, runtime 14095B FNV `c3882516`, première frame `71ca7465`, SMALL-COLD/SMALL-WARM/LARGE-LEARN/READY et `RESIDENTGAMEPLAY READY`. Mouvements, rotations, strafe, caisse127 `first=131 TRANSFORM` en shard, 3 pickups d'armure 0→4→8→12, deux dialogues event88 avec reprise opcode19 puis 11, porte275 animée et HUB EXIT sans SAVE. `RESIDENTRESET released=18008 empty=1`, retour menu `0f2c9fc3`.

**LOAD V11 slot04 → Malwrath → EXIT :** 5604B, restauration des 30 monstres FNV `beaeaccc`, topo `50e16fe3`, positions `e2a9d90a`, activation13→14 ; porte113 et sprite324 multi-copies, Malwrath322 deux ripostes (3 projectiles204 chacune) puis shotgun `hp11→7→0`, coup critique, drop dynamique `Armor Shard` ramassé au tile285, fermeture différée de la porte, Flak Jacket puis secret +5XP (portes112/111) ; EXIT sans SAVE, même reset et menu. Gameplay heap8 `113768`/largest `86004` avant dialogue, `112624` avec journal ; menu `159704`/largest `110580` stable. `shapeData=mediaTexels=NULL`. Aucun crash ou échec d'invariant observable dans les extraits.

**Observations non corrigées dans I :** journal `MALWRATHPROJECTILE pos=10737436xx` vs renderer transient `18xx` (différence `0x40000000` inexpliquée, ne pas masquer), `DAMAGECUE` peut être retardé (`onMs 120/448 gap258` lorsque le rendu combat se poursuit), sans preuve de mutation de trajectoire/combat ; suivi isolé. Validité limitée aux parcours testés ; pas de garantie de pixel parity dans toutes les cartes. Code I **gelé après PASS** ; commits documentaires seuls avant prochaine frontière et pas de merge automatique.

---

## PR #229 / Jalon H — transformation 2D native : PASS CYD (24 octobre 2026)

**SHA de code physique testé : `54b4f8db43c297a2e9b6a6c6d1fd9992c62842d6`** en environnement normal `esp32-cyd`, branche `agent/esp32-native-point-transform` sur main mergé `d249bb5ab6002e93b498bf12459162b4f502f7c5`. CI [push 40088929517](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088929517) et [PR 40088986033](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40088986033) SUCCESS. `Render_transform2DVerts(Render_t*,Vertex_t*)` devient desktop-only ; nouvelle `EspNativeRenderGeometry_transformPoint` avec six scalaires caméra et pointeurs x/y explicites, calcul entier et ordre legacy identiques, z non muté. BSP, culling et sprites consommant la nouvelle API. Host: 10 000 cas contre corps desktop, quatre orientations et coefficients fractionnaires. **19 ABI retirées, quatre primitives Render géométriques restantes** ; PAK, framebuffer, RNG, gameplay, animations, sauvegardes et allocations inchangés.

**START → INTRO → Entrance → EXIT, vrai CYD :** INTRO premier FNV `ade0195d`, dispose `+34056B`, source `/intro.bsp` CRC `623f34e4`, arena `14095B FNV c3882516`, première scène `71ca7465` avec 8 murs. Déplacements, rotations, strafe, caisse127 `first=254 BREAK_REMOVE`, dialogue event88 opcode8 puis reprise opcode19 `stateMutation=1`, deux Armor Shards `0→4→8`, porte275 ouverte en quatre frames puis fermée HOLD/RELEASE après tour. EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159704 largest8=110580`; gameplay `113768/86004` puis journal dialogue `112624/86004`.

**LOAD V11 slot04 → combat → EXIT, vrai CYD :** checkpoint 5604B map1, 48 pickups consommés, 10 portes ouvertes, 30 monstres et états/topologie/positions exacts (`beaeaccc/50e16fe3/e2a9d90a`), 13→14 actifs, restaurés sans RNG. Porte113, sprite324 multi-copies 4, Malwrath sprite322 trois ripostes complètes à trois projectiles204 (attente/retaliation après animation), HP joueur `34→30→26→20`, armure `23→19→15→9`. Trois tirs de shotgun `hp monstre 11→8→5→0`, mort/corpse; **dropMaterialize=none** sur cet essai (ne pas prétendre un drop). Pickup santé, puis cartouches. EXIT sans SAVE, résident `empty=1`, retour menu `0f2c9fc3`, RAM gameplay `113768/86004` stable avant dialogue, puis `112624/86004`, menu `159704/110580`; `shapeData=mediaTexels=0`.

**Observations distinctes :** utilisateur ressent gameplay « redevenu plus nerveux » ; previews avance ~93–107 ms et rotations ~189–208 ms selon scène, **sans A/B contrôlé ni preuve de gain causal**. `MALWRATHPROJECTILE` affiche un x `10737436xx` là où `NATIVESPRITE TRANSIENT` affiche un x 16-bit normal, comme précédemment : audit de journal séparé ; pas d'attribution à H. `DAMAGECUE DONE delayed=yes` sur deux effets et `NATIVEFRAME BOUNDARY-INLINE` hérités. Aucun piège de caisse testé ; ne pas modifier sa probabilité legacy 2/256. Aucun crash, dérive de heap ou divergence RNG visible sur ces parcours ; pas de preuve toutes cartes/endurance/pixel parity. **Code H gelé** au SHA ci-dessus ; commits post-test docs-only avant nouveau jalon, sans merge automatique.

---

## PR #228 / Milestone G — PASS CYD (24 octobre 2026)

Code hardware testé : `0484c7c2a4cd3dcf120dc4daec1f4a4ec460c43a` (`esp32-cyd`). START, INTRO, Entrance, dialogue opcode19, portes et pickups, LOAD V11 slot04, Malwrath trois tirs 204, drop, EXIT x2 : PASS. FNV introduction `ade0195d`, première frame `71ca7465`, menu `0f2c9fc3`, arena `c3882516`, reset `empty=1`, heap8 menu `159704`, gameplay `113768`; les deux CI push/PR sont SUCCESS. `Render_projectVertex` est desktop-only ; 18 ABI Render retirées, 5 primitives restantes. Caisse piégée : origine et port utilisent `first<2` sur octet RNG, 2/256 de chance ; tirages observés 254 (vide), 102 (transformée). Aucun piège effectivement testé. Entrée rejetée pendant combat (`COMBAT-INPUT-BLOCK`) et impression de latence : suivi séparé. Code gelé, docs-only après le test.

---

## PR #228 / Milestone F — occlusion colonnes projetées native, sans `Render_t` : PASS matériel ciblé (24 octobre 2026)

**Code firmware testé en environnement normal `esp32-cyd` sur le vrai classic CYD sans PSRAM : `bd34c15e2e9c290deaebe5219ac27660b36ac512`.** Branche `agent/esp32-native-column-occlusion`, [PR #228](https://github.com/Kharn27/DoomRPG-RE/pull/228) issue du vrai `main=c2e3198d1574e411d99066c80258b5fc3e0ea709` après merge #227. CI de ce code [push #40082658226](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082658226) et [PR #40082706235](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40082706235) **SUCCESS** : différentiel hôte, gardes d'ABI, firmwares normal/bringup/trace compilés. Le test physique ci-dessous provient **exclusivement des deux logs Serial utilisateur** ; aucun build ou flash local n'est prétendu.

**Frontière désengagée / contrat permanent :** l'ancien `Render_occludeClippedLine(Render_t*, Line_t*)` devient desktop-only dans `src/Render.h` ; son corps `src/Render.c` reste l'oracle original inchangé. Les deux consommateurs BSP natifs (`esp_native_first_frame.c`, `esp_native_bsp_visibility.c`) appellent `EspNativeRenderGeometry_occludeProjectedSpan(int* columnScale, int x1, int x2)`. Seul le tableau de colonnes fourni par l'appelant est muté ; bornes projetées 16.16, arrondi `(x+0xffff)>>16` et segment semi-ouvert conservés, aucune allocation ou nouvelle carte/buffer. `esp_render_geometry_primitives.c` héberge l'opération permanente ; `render_geometry_host.py/.c` vérifie la parité hôte contre la vraie fonction desktop (10 000 cas, quatre directions, segments projetés fractionnaires/bornés) et `native_render_raster_abi_retirement_host.py` surveille maintenant **17 ABI Render retirées**, laissant **six** primitives `Render_*` actives (clipping, projection, transform, culling, initialisation). **Aucun changement à `Render_t`, framebuffer, raster PAK, événements, gameplay, RNG, caches ou animations.**

**Serial 1 — START → INTRO → Entrance → interactions → EXIT :** menu initial armé `fec57f30`, nouvelle partie `PlayerState=52 B/FNV e745fce9`, INTRO initiale `ade0195d`, disposal `recovered=34056`, fichier `/intro.bsp` `21823 B/CRC 623f34e4`, arène `14095 B/FNV c3882516`, première frame du monde `71ca7465`, `FRESH-VISIBLE`, `shapeData=mediaTexels=NULL`. `heap8=113768/largest8=86004` au début de partie ; déplacements et animations, deux Armor Shards `0→4→8`, porte 275 `DOORANIM COMPLETE frames=4`. Dialogue event88/opcode8 ouvert puis **annulé**, `resume=no stateMutation=no turnAdvance=no` (pas de continuation opcode19 testée ici). Après allocation de journal dialogue `1128 B`, `heap8=112624` observé, puis libération `DIALOGCHAIN OWNER-RELEASE recovered=1144 activeAtTeardown=0`; `RESIDENTRESET released=18008 empty=1`. Retour menu `0f2c9fc3`, `heap8=159704/largest8=110580` stable sur deux `ALIVE` ; `saveWrite=no`.

**Serial 2 — LOAD V11 slot07 → porte → deux tirs/attaque ennemie → EXIT :** sauvegarde V11 `5604 B` carte1, restauration `81` ressources consommées, `20` portes ouvertes/`1` verrouillée, `4` caisses transformées, `30` monstres état `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` (22 actifs), sans replay legacy et `MONSTERSTATE RESTORE rngCalls=0`. `RESUME-VISIBLE` et `heap8=113768/largest8=86004` stables sur plusieurs `ALIVE`. Porte ligne160 `DOORANIM COMPLETE frames=4`, activation sprites6/7 `22→24`. Riposte sprite7 après `MONSTERATKVIS COMPLETE` : joueur HP `30→27`, armure `10→8`, probe en rollback exact puis RNG commis. Tir pistolet 1 : sprite7 HP `6→3`/armure `4→2`/munitions `38→37`; tir 2 : sprite6 HP `8→2`/armure `2→0`/munitions `37→36`, `MONSTERCOMBAT COMMIT rollback=closed`, HITFX `gameplayRng=untouched`. Attaque ultérieure du sprite6 **manquée** : `MONSTERRETAL MISS-COMMIT`, HP/armure joueur inchangés, RNG de gameplay engagé. Second EXIT `RESIDENTRESET released=18008 empty=1`, menu `0f2c9fc3`, `heap8=159704/largest8=110580`, pas de SAVE écrit.

**Performance perçue / point à auditer séparément :** l'utilisateur signale un gameplay « un peu moins nerveux ». Les `VIEWANIM` transmis mesurent ~102–132 ms par preview d'avance, ~201–218 ms pour deux frames de strafe, ~220–225 ms pour deux previews de rotation ; les animations d'attaque monstre conservent `phaseMs=500`. Un `COMBAT-INPUT-BLOCK tap=5 queued=no` est visible pendant un tour monstre. Ces mesures ne sont **pas** un A/B contrôlé avant/après ; aucune régression causale de cette extraction pure d'occlusion n'est établie. Ne pas changer la cadence ou le contrat d'input dans la clôture docs-only de ce jalon : audit distinct si poursuivi.

**Verdict : PASS matériel ciblé de l'occlusion native et non-régression fonctionnelle observée** sur ces parcours. Aucun panic, reset, divergence RNG ou dérive heap visible dans les fenêtres fournies. `NATIVEFRAME BOUNDARY-INLINE` reste le fallback BSS antérieur. Pas de nouveau SAVE, autres cartes, longue endurance, parité pixel exhaustive, ni benchmark comparatif contrôlé. Code `bd34c15e2e9c290deaebe5219ac27660b36ac512` **gelé**, modifications ultérieures exclusivement documentaires et CI post-doc à vérifier avant merge-ready ; ne pas merger `main` automatiquement.

---

## PR #227 / Milestone E — 11 ABI desktop Render span-mode masquées sur ESP32 : PASS matériel CYD (24 octobre 2026)

**Firmware normal `esp32-cyd` réellement vérifié sur classic CYD sans PSRAM, SHA de code exact : `40e2d2c2a74a0362617d15daf2d49526e9f54cf2`.** Même branche `agent/esp32-retire-solid-bg-render-abi`, même [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227), base main `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`. Ce SHA succède au **PASS matériel du Milestone D** sur `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`, déjà documenté ci-dessous, sans repartir de main. CI du nouveau code : [push #40022218390](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022218390) et [PR #40022225349](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40022225349) **SUCCESS**, tests host d'ABI/différentiel et trois firmwares `esp32-cyd`, bringup, trace compilés. Les deux essais ci-dessous proviennent des **logs Serial du vrai CYD transmis par l'utilisateur**, non d'un test local supposé.

**Retrait exact / contrat permanent :** `Render_getSpanMode` et les dix `Render_SpanMode0..9` ne sont plus des prototypes visibles sous `DOOMRPG_ESP32` dans `src/Render.h` (garde `#ifndef DOOMRPG_ESP32`). Leurs implémentations originales **restent intactes dans `src/Render.c` desktop** pour référence/oracle ; aucun nouveau reject/provider natif, aucun changement aux calculs ni au propriétaire du rendu PAK. `ESP32/test/native_render_raster_abi_retirement_host.py` protège désormais **16 ABI retirées** : les 5 anciennes raster/background et ces 11 span-mode (desktop oracle conservé, absence de référence dans tous les `ESP32/src` et `ESP32/include`). `render_geometry_host.py/.c` garde les **7 primitives de géométrie réellement actives**, différentiel 10 000 cas seedés/quatre orientations. `Render_t`, géométrie BSP, framebuffer, plans natifs, caches, gameplay, RNG et allocations sont inchangés. **Ce jalon n'est PAS encore la suppression des 7 API de géométrie Render_t actives.**

**Scénario CYD 1 — MENU_MAIN → START → INTRO → Entrance → porte/dialogues → EXIT :**
- Menu première sélection `fec57f30`, heap8 `154860/largest 110580` ; nettoyage main `+8440 B` ; joueur fresh `PlayerState` FNV `e745fce9`, 52 B, `legacyPlayer=NULL`. Premier frame INTRO `ade0195d`, heap8 `129244/largest 98292` sans allocation par frame. Taps REVEAL/MORE/CONTINUE/SKIP-ANIM/FINAL-CONTINUE, `INTRODISP recovered=34056` et framebuffer préservé pendant dispose ; `shapeData=mediaTexels=NULL`. Les FNV de frames intermédiaires et la durée de l'intro varient selon l'input/clock, **pas des invariants du test**.
- `/intro.bsp` 21823 B CRC `623f34e4`, 223 nodes/480 lines/344 sprites/93 events, arena `14095 B` FNV `c3882516`, première frame monde `71ca7465`, `FRESH-VISIBLE`, `RAMBUDGET advisory=HEADROOM_OK`. Gameplay `heap8=113768/largest8=86004` stable aux `ALIVE` 17, 23, 28 s. Déplacements 904→872→840→839→838, **deux** Armor Shards (`0→4→8`) ; porte 275 ouverte par SELECT, puis fermeture mouvement `HOLD` (collision immédiatement fermée), `RELEASE after-monster-turn`, `POST-MONSTER-COMPLETE`, pas de corruption de rendu visible dans le log.
- `DIALOG` event82/opcode8 string52 : ouverture, pages, fermeture et `DIALOGCHAIN RESUME` offset1/opcode19 `stateMutation=1`. Nouvelle sélection event82 string53/offset3 puis MENU `DIALOG-CANCEL resume=no stateMutation=no turnAdvance=no`. HUB SYSTEM puis EXIT à double confirmation, `saveWrite=no`. Journal dialogue `activeAtTeardown=1` mais `OWNER-RELEASE recovered=1144` et `owner=none` ; `RESIDENTRESET released=18008 empty=1`. Menu `0f2c9fc3`, heap8 `159704/largest8=110580` stable aux `ALIVE` 38 et 43 s.

**Scénario CYD 2 — LOAD V11 → porte/2 tirs/2 ripostes → EXIT :**
- Slot07, `5604 B`, version11, carte1 position `1440,608` angle64, source CRC `623f34e4`, arène `c3882516`. Restaurations exactes rapportées : `81` ressources consommées, lines `open20/locked1`, `4` caisses transformées, `30` monstres FNV `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` avec **22** actifs, drops serial5/next5. `legacyReplay=0/0/0`, restore monster RNG `rngCalls=0`; `RESUME-VISIBLE`, `shapeData=mediaTexels=NULL`. Gameplay `heap8=113768/largest8=86004` stable aux `ALIVE` 79, 85, 90, 95 et 100 s, avec `HEADROOM_OK`.
- Arme `1→2` sans tour ; porte ligne160 ouverte avec 4 frames. Déplacements/visibilité déclenchent les sprites6/7, activation **22→24**, séquence ordonnée active, `MONSTERMOVERNG COMMIT rngCalls=1` exactement quand le déplacement est commis. Les inputs durant les turns/animations sont bloqués (`COMBAT-INPUT-BLOCK`, pas de queue différée).
- **Monstre sprite7** : `MONSTERTURN MEMBER-ATTACK-PROBE` ne mute ni player ni RNG (`rngRollback=yes playerExact=yes`), `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT` ; joueur `HP 30→27`, armure `10→8`, RNG engagé `5705f48f→6681375c`, feedback LEFT, flash rouge.
- **Tir 1** pistolet → sprite7 : `MONSTERCOMBAT COMMIT` `HP 6→3`, armure `4→2`, munitions `38→37`, `rollback=closed`, `HITFX gameplayRng=untouched`, `monsterFNV 8acca67c→ee10e72b`.
- **Tir 2** pistolet → sprite6 : `MONSTERCOMBAT COMMIT` `HP 8→1`, armure `2→0`, munitions `37→36`, `rollback=closed`, `monsterFNV ee10e72b→54f20ae8`. Après mouvement déjà commis, `MONSTERPOSTMOVE ATTACK-PROBE` est en rollback exact ; animation puis `MONSTERRETAL COMMIT` : joueur `HP 27→25`, armure `8→6`, `rng a1aa5180→0415c46e`, feedback FRONT / flash rouge, `sameTurn=yes`.
- EXIT double confirmation sans sauvegarde, `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 `159704/largest8=110580` stable aux `ALIVE` 105 et 110 s.

**Verdict Milestone E : PASS matériel ciblé sur SHA `40e2d2c2`** ; aucune erreur, panic/reboot, divergence RNG ou fuite heap8 visible dans les deux fenêtres. `NATIVEFRAME BOUNDARY-INLINE` est un fallback BSS déjà connu, pas une nouveauté. Écarts de frames de cache et d'animations intermédiaires selon la session ne signifient pas divergence. **Non testé :** nouveau SAVE, progression sur une autre carte, teardown fatal, endurance longue, parité pixel exhaustive. **Gel du code validé ; commits suivants exclusivement documentaires ; vérifier CI post-docs et passage en Ready for review avant merge par l'utilisateur.**

---

## PR #227 / Milestone D — Retrait de Render_renderFloorAndCeilingSolidBG : PASS matériel classic CYD (23 octobre 2026)

**SHA de code exact vérifié sur la branche et flashé pour les deux parcours Serial transmis : `1c480682a3a2fb5e31e87c1b83bcfb7b12ff8c6a`** (normal `esp32-cyd`), [PR #227](https://github.com/Kharn27/DoomRPG-RE/pull/227) sur `agent/esp32-retire-solid-bg-render-abi`, issue du **main mergé `89b7fa27732cababdbe83f8d89ba1ccf649bae4a`**. [CI push #40020264072](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020264072) **SUCCESS**, [CI PR #40020315456](https://github.com/Kharn27/DoomRPG-RE/actions/runs/40020315456) **SUCCESS** ; tests host de géométrie différentielle et d'ABI raster verts et trois firmwares (normal, bringup, trace) compilés. **Aucun build local ou test autre que les logs Serial fournis n'est revendiqué.**

**Frontière retirée :** `Render_renderFloorAndCeilingSolidBG(Render_t*)`, fonction de remplissage framebuffer par bandes qui restait présente mais **non appelée** dans le propriétaire ESP32 `ESP32/src/esp_render_geometry_primitives.c`, n'est plus définie sur CYD ni exposée via `src/Render.h` sous `DOOMRPG_ESP32`. La déclaration reste desktop-only et `src/Render.c` garde son corps original. Le test `ESP32/test/native_render_raster_abi_retirement_host.py` surveille désormais cette cinquième ABI raster/background retirée, toutes les sources/headers ESP32 et le desktop oracle ; `render_geometry_host.py/.c` continuent de comparer **les sept fonctions de géométrie réellement actives** au desktop sur 10 000 cas seedés et quatre orientations. Les calculs de clipping/culling/projection/occlusion et leurs appels restent inchangés, tout comme `Render_t`, le pipeline plans PAK, BSP, caches, RNG, UI, gameplay et framebuffer. **Ce jalon n'est pas encore une migration des sept ABI géométriques actives hors de `Render_t`.**

**Parcours matériel START → INTRO → Entrance → dialogue → EXIT :**
- Menu initial sélection armée `fec57f30` ; START heap8 `154860`, largest8 `110580`, cleanup mappings récupère `8440 B`, PlayerState fresh FNV `e745fce9`. Intro initiale `ade0195d`, final Continue, `INTRODISP recovered=34056`, FNV framebuffer préservée durant dispose ; `shapeData=mediaTexels=NULL`.
- BSP `/intro.bsp` `21823 B` CRC `623f34e4`, arène native `14095 B` FNV `c3882516`, 223 nodes / 480 lines / 344 sprites / 93 events, première frame monde `71ca7465`, `FRESH-VISIBLE`, `RAMBUDGET HEADROOM_OK`. Heap8 gameplay `113768` / largest8 `86004`, stable aux `ALIVE` 24 et 29 secondes environ ; déplacements 904→872→840→839 et Armor Shard armure `0→4`.
- Dialogue `SELECT event82/opcode8` depuis tile807 : ouverture, 2 pages, fermeture, `DIALOGCHAIN RESUME event82 opcode19 stateMutation=1` ; état et rendu natifs. HUB System EXIT double confirmation, `saveWrite=no`. Le journal `DIALOGCHAIN` `1128 B` peut rester actif au teardown (`activeAtTeardown=1`) : `recovered=1144` et owner libéré, pas une preuve de fuite ou de rollback fatal exact. `RESIDENTRESET released=18008 empty=1`, MENU `0f2c9fc3`, heap8 `159704` / largest8 `110580` à `ALIVE` 44 s.

**Parcours matériel LOAD V11 → porte → déplacement/combat → EXIT :**
- Slot07 `5604 B` V11 : restauration map1 pos `1440,608` angle64 ; arène toujours `c3882516`, `81` consommés, portes `open20/locked1`, `4` caisses transformées, `30` monstres `8acca67c`, topologie `ebca87dd`, positions `24bbd504`, activation `6698ed80` avec `22` actifs, drops `serial5 next5`, zéro replay legacy/RNG ; `RESUME-VISIBLE` et `shapeData/mediaTexels=NULL`.
- Heap8 gameplay `113768`, largest8 `86004` stable aux `ALIVE` 92, 98, 103, 108 et 113 s. Porte ligne160 `DOOR_OK`, animation 4 frames ; activations 22→24 (sprites 6/7), ordre des turns préservé et mouvement RNG `COMMIT rngCalls=1`. Riposte du monstre sprite7 seulement après `MONSTERATKVIS COMPLETE` : joueur HP `30→27`, armure `10→8`, feedback rouge/directionnel. Attaque pistolet `weapon=2`, cible sprite7 : mob HP `6→3`, armure `4→2`, balles `38→37`, `MONSTERCOMBAT COMMIT rollback=closed` ; HITFX `gameplayRng=untouched`.
- Second EXIT depuis le LOAD, toujours `saveWrite=no` ; `RESIDENTRESET released=18008 empty=1`, MENU FNV `0f2c9fc3`, heap8 `159704` / largest8 `110580` stables aux `ALIVE` 118 et 123 s.

**Verdict : PASS matériel ciblé des deux parcours sur le SHA de code `1c480682`** ; aucune erreur, panic, reboot, dérive de heap8 visible, divergence RNG ni retour de géométrie desktop observés. `NATIVEFRAME BOUNDARY-INLINE` reste le fallback BSS préexistant ; les FNV de frames chaudes et la cadence tactile de fin d'intro ne sont pas des invariants entre essais. **Ne couvre pas** un nouvel enregistrement SAVE, autres cartes, reboot prolongé, fatal teardown ou une preuve exhaustive de parité pixel par pixel. **Code hardware gelé : clôture docs-only, vérifier CI docs-only avant merge-ready ; merge laissé à l'utilisateur.**

---

## PR #226 / Milestone C — Retrait final des 4 ABI raster Render et de leur TU : PASS matériel CYD (23 octobre 2026)

**SHA exact du firmware normal `esp32-cyd` testé sur vrai ESP32-2432S028R : `71244d1ca94a56c1eb01cecf75c192de95a9c9dc`**, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226) sur `agent/esp32-retire-legacy-plane-test-abi`, base de la PR `main=a7bfffca4f13abd4cbdf5844615ab5559930fb30`. Ce SHA **succède** aux deux PASS de la même PR : `ba758095` (3 plane `*_Test`) et `10ff0b4b` (7 BSP/map/event ABI). CI du code C : [push #39844070050 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844070050), [PR #39844080187 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39844080187), les trois tests host de retrait ABI PASS, trois firmwares compilés. Budgets flash/RAM statiques inchangés : **normal 825 497/49 536 B**, bringup **846 301/49 688 B**, trace **842 265/49 584 B**. Ne pas confondre avec le heap8 runtime.

**Frontière effectivement retirée** : `Render_render`, `Render_renderFloorAndCeilingBG`, `Render_drawplane`, `Render_spanPlane` n'ont plus de déclaration ESP32 ni de provider/reject. L'unité source **`ESP32/src/esp_legacy_render_reject.c` est supprimée** (réduction réelle du nombre de TUs). Leurs prototypes dans `src/Render.h` sont protégés par `#ifndef DOOMRPG_ESP32`, les corps d'origine dans `src/Render.c` restent l'oracle desktop non compilé sur le CYD. Le script `ESP32/scripts/build_engine.py` interdit désormais le retour de l'unité supprimée ; `ESP32/test/native_render_raster_abi_retirement_host.py` contrôle déclarations desktop-only, absence d'appels/références natives et maintien des vraies primitives géométriques `esp_render_geometry_primitives.c` et des plans PAK `esp_native_plane_renderer.c`. Les deux anciens tests ABI ont été adaptés. **Aucune modification du BSP/PAK propriétaire, des caches, du moteur natif, du gameplay ni du framebuffer.**

**Témoins BOOT→START→INTRO→Entrance→EXIT sur le vrai CYD** :
- Boot ESP32-D0WD-V3 240 MHz, flash **4 MB**, **PSRAM 0**, SD 240 MiB, PAK **241 entrées** ; logical framebuffer **160×120 RGB565/38 400 B**, physique 320×240 ×2 ; CORE **Render=1532, Game=0, Canvas=44**, `DOOMCANVASBRIDGE exports=0`, mappings `8392` dont payload `8376`. MENU_MAIN FNV **`0f2c9fc3`**, heap8 **154860 / largest 110580**, START arm `fec57f30`.
- Nouvelle partie PlayerState `e745fce9`, première intro FNV **`ade0195d`**, interactions finales correctes, `INTRODISP recovered=34056` et FNV fin `b93d13d3→b93d13d3` (la valeur de fin varie avec la cadence des taps, ce n'est **pas** un invariant). Intro libérée avant la carte ; `shapeData=mediaTexels=NULL`.
- `/intro.bsp` **21823 B** CRC **`623f34e4`**, MAPRT **14095 B / FNV `c3882516`**, 223 nodes/480 lines/344 sprites/93 events, frame monde initiale **`71ca7465`**, `FRESH-VISIBLE` et `RAMBUDGET HEADROOM_OK`. Heap8 gameplay **113768 / largest 86004** stable aux `ALIVE` 72, 77, 82 s.
- Deux Armor Shards tiles 839 puis 838, armure **0→4→8**, Player FNV `e745fce9→548397a5→363261d1`; porte **275** SELECT `DOOR_OK`, animation **4 frames**, déplacement et fermeture `HOLD→RELEASE→POST-MONSTER-COMPLETE`. Rotations et strafe/marche natifs ; `NATIVEFRAME BOUNDARY-INLINE` est le même fallback BSS connu des jalons antérieurs.
- Déplacement vers tile 738 et dialogue **opcode26/event79/cmd0** : `DIALOG OPEN back=0`, pages, `CLOSE mode=resume`, puis `DIALOGCHAIN RESUME` **opcode19** `stateMutation=1`, `rollbackLease=closed`, et pickup `Got Sm Medkit` (`totalConsumed=3`). HUB System EXIT sans SAVE (`saveWrite=no`). `DIALOGCHAIN OWNER-RELEASE journal=1128 activeAtTeardown=1 recovered=1144` : journal de continuation encore marqué actif au reset, mais bien libéré ; ce log à lui seul **ne démontre ni fuite ni rollback exact lors d'un fatal teardown**. `RESIDENTRESET heap8=141696→159704 released=18008 empty=1` ; MENU FNV **`0f2c9fc3`**, heap8 **159704/largest 110580** stable aux `ALIVE` 97 et 102 s.

**Témoins second parcours : vrai LOAD V11, combat, puis second EXIT depuis la session chargée** :
- Slot07 sauvegarde spatiale **5604 B**, `NATIVESAVE LOAD version=11` map1 pos **1440,608 angle64**, CRC/arène inchangés, **81 consommés**, lines `open20/locked1`, **4 crates transformées**, script et automap restaurés, **30 monstres** `monsterFNV=8acca67c`, topology `ebca87dd`, positions `24bbd504`, activation `6698ed80` (activeCount **22**), drops `serial5 next5` ; reprise `RESUME-VISIBLE`, `shapeData=mediaTexels=NULL`, aucun replay legacy/RNG.
- Heap8 **113768/largest 86004** après reprise, puis `ALIVE` 143, 148, 153, 158, 163, 168, 173, 178, 183 s : stable y compris pendant mouvement, combat et HUB. Strafe/marche, porte **160** `DOOR_OK` animée 4 frames ; activation sprites 6/7 **22→24**, tours ordonnés, `MONSTERMOVERNG COMMIT rngCalls=1` ; `COMBAT-INPUT-BLOCK` pendant l'action monster-turn sans action indue.
- Weapon switch `1→2→3→2` sans tour, pistol `weapon=2`, attaque sur sprite7 : `hitLoops=1 totalDamage=3 armorDamage=2`, mob HP **6→3**, armor **4→2**, ammo **38→37**, `MONSTERCOMBAT COMMIT rollback=closed`, HITFX sang en overlay RNG visuel local, aucun RNG gameplay du HITFX. Riposte du monstre sprite7 après animation `MONSTERATKVIS COMPLETE` puis `MONSTERRETAL COMMIT` : joueur HP **30→27**, armure **10→8**, RNG du probe restauré avant engagement, feedback rouge/directionnel.
- Deuxième HUB EXIT `saveWrite=no` : `RESIDENTRESET released=18008 empty=1`, FNV MENU **`0f2c9fc3`**, heap8 **159704/largest 110580** encore à `ALIVE` 188 s. **Le second EXIT après LOAD était hors périmètre du précédent jalon B et est maintenant matériellement observé PASS.**

**Verdict** : **PASS matériel ciblé pour le SHA `71244d1c`**, aucun panic/reboot, FAIL, divergence RNG ou retour du rendu desktop observé. Les variations FNV de frames chaudes ou le `NATIVEFRAME BOUNDARY-INLINE` préexistant ne sont pas une régression prouvée. Cette preuve ne valide pas l'écriture d'un nouveau SAVE ni les autres cartes ou fatal teardown. **Geler le code testé, enchaîner seulement des commits docs-only puis CI ; l'utilisateur effectuera le merge.**

---

## PR #226 — BSP/map ABI retired: CYD hardware PASS (22 octobre 2026)

Firmware normal `esp32-cyd` testé, code SHA `10ff0b4b7b75095f7e12fa1d0fc0bdf15c18d4df`, branche `agent/esp32-retire-legacy-plane-test-abi`. [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226). [CI push SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688241930) et [CI PR SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39688246727). Builds identiques au précédent code : normal RAM 49 536 B / flash 825 497 B, bringup 49 688 / 846 301 B, trace 49 584 / 842 265 B.

Sept anciennes entrées ESP32 supprimées : `Render_relinkSprite`, `Render_renderBSPNoclip`, `Render_findEventIndex`, `Render_beginLoadMap`, `Render_beginLoadMapData`, `Render_renderBSP`, `Render_walkNode`. Prototypes `Render.h` desktop-only, vrais corps desktop conservés ; CI `native_render_bsp_abi_retirement_host.py` PASS. Quatre stubs raster non concernés restent inchangés.

**Serial START/EXIT** : PSRAM 0, framebuffer 38400 B, PAK 241, MENU_MAIN `0f2c9fc3`, intro `ade0195d`, `INTRODISP recovered=34056`, /intro.bsp CRC `623f34e4`, arena 14095/FNV `c3882516`, FIRST_FRAME `71ca7465`. Deux Armor Shards armure 0→4→8, porte 275 ouverte et fermée en 4 frames, dialogue opcode8/event89 annulé sans mutation. EXIT `saveWrite=no`, `DIALOGCHAIN activeAtTeardown=0`, `RESIDENTRESET released=18008 empty=1`, retour MENU_MAIN `0f2c9fc3`, heap8 après EXIT `159704` largest `110580` stable.

**Serial LOAD/combat** : sauvegarde V11 slot 07, 5604 B, restauration map, overlays et états 30 monstres ; activations 22→24, porte 160, mouvement, deux ripostes après animation HP `30→27→24`, armure `10→8→6`. Extincteur `weapon=1` sans touche `No effect!`, ammo `12→11`. Heap8 `113768`, largest `86004` stable durant LOAD et combat jusqu'à 100s. `shapeData/mediaTexels=NULL`, `NATIVEFRAME BOUNDARY-INLINE` préexistant ; aucun crash ni divergence RNG visible.

**Périmètre** : PASS sur START/EXIT et LOAD/combat, mais second EXIT après LOAD, nouvelle SAVE, autres maps et fatal teardown non testés. SHA de code gelé ; seuls documents modifiés après PASS. Aucun merge dans main.

---

## PR #226 — Retrait des trois entrées Render planes *_Test : PASS matériel CYD (22 octobre 2026)

**Code exactement présenté au test matériel, firmware normal `esp32-cyd` : `ba758095e82e594c232c410f737e005ccae518fc`**, branche `agent/esp32-retire-legacy-plane-test-abi`, [PR #226](https://github.com/Kharn27/DoomRPG-RE/pull/226), créée depuis le **main mergé** `a7bfffca4f13abd4cbdf5844615ab5559930fb30` (merge PR #225). [CI push #39686642437 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686642437) et [CI PR #39686742624 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39686742624), trois builds/contrôles d'exports verts. Budgets statiques inchangés : **normal RAM 49 536 B / flash 825 497 B**, **bringup 49 688 / 846 301 B**, **trace 49 584 / 842 265 B**. Ces nombres ne sont pas les mesures du heap pendant le jeu.

**Frontière retirée sans remplacer le rendu** : `Render_renderFloorAndCeilingBG_Test`, `Render_drawPlane_Test`, `Render_spanPlane_Test`, auparavant de simples stubs de refus côté production `ESP32/src/esp_legacy_render_reject.c`, n'ont désormais **ni provider ni déclaration ESP32**. Leurs prototypes dans `src/Render.h` sont sous `#ifndef DOOMRPG_ESP32` ; leurs vrais corps dans `src/Render.c` restent l'oracle desktop non compilé sur CYD. L'ancien pipeline `mediaTexels` monolithique est interdit ; le rendu natif des plans BSP, son PAK, les géométries/événements, le framebuffer partagé, le RNG, les inputs et le gameplay n'ont pas été modifiés. Nouveau test `ESP32/test/native_render_plane_test_retirement_host.py`, intégré à la CI : absence de ces trois noms dans tous les sources/headers natifs (commentaires et chaînes ignorés), préservation des corps desktop et prototypes conditionnels. **Ce test host a PASS** ; la validation du comportement provient des logs Serial ci-dessous.

**Témoins matériel transmis pour ce jalon** :
- **BOOT/PAK** : vrai classic CYD ESP32-D0WD-V3, 4 MB flash, **PSRAM=0**, écran physique 320×240, logique **160×120 RGB565 / 38 400 B** partagé, SD **240 MiB**, PAK **241 entrées**. `Render=1532 / Game=0 / Canvas=44`, `DOOMCANVASBRIDGE exports=0`. Palette **3280 entrées / 6560 B**, `RENDERSTART result=1 used=6576 heap8=163300`. Mappings directs `mappings.bin=8392`, payload **8376 B**, `EspLegacyMappings_load result=1`, `heap8=154860 largest8=110580`, scratch=framebuffer.
- **MENU/INTRO** : MENU_MAIN `frame=0f2c9fc3`, carte START armée `fec57f30`, `MAINMENU Runtime cleanup gained=8440` et champs `shapeData/mediaTexels/nodes/lines/mapSprites=NULL`. Player fresh `FNV=e745fce9`. Première frame intro `ade0195d`; séquence tactile jusqu'à `FINAL-CONTINUE` ; `INTRODISP recovered=34056`, FNV du framebuffer conservé `c0700aa8->c0700aa8`.
- **Entrance** : `/intro.bsp` **21823 B / CRC `623f34e4`**, `MAPRT arenaBytes=14095 arenaFNV=c3882516`, première frame `71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`. `RAMBUDGET HEADROOM_OK`, `shapeData=0 mediaTexels=0`. Navigation, rotations `64→128→64→0→64`, trajet `904→872→840→839→838→837→836` et après la porte jusqu'à `738`. Deux Armor Shards ramassés `armor 0→4→8`, porte **ligne 275**, `DOOR_OK`, animation d'ouverture **4 frames** puis fermeture différée `HOLD→RELEASE→POST-MONSTER-COMPLETE` sans échec visible.
- **Dialogue natif** : déplacement `770→738`, `MOVEEVENT WORLD-READY opcode26/event79`, `DIALOG OPEN` (113 octets / 7 lignes / no-back) ; touch `FASTFORWARD→PAGE→FASTFORWARD→CLOSE`, `packClosed=yes`, reprise `DIALOGCHAIN RESUME state=1 mutation=1` puis ramassage Sm Medkit. **Cela augmente le périmètre observé au-delà du parcours minimum**, sans constituer un test des autres familles de scripts.
- **Mémoire/EXIT** : relevés `ALIVE` gameplay **heap8=113768 largest8=86004** à 13, 18 et 23 s (dialogue ensuite : `112624` durant l'owner lazy). HUB Inventory → System → EXIT double confirmation, `saveWrite=no`; `DIALOGCHAIN OWNER-RELEASE journal=1128 ... activeAtTeardown=1 ... recovered=1144 owner=none` ; `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, puis `MAINMENU Runtime cleanup gained=0`. `SYSEXIT MENU-READY frame=0f2c9fc3 session=off resident=empty`; `ALIVE heap8=159704 largest8=110580` identique à 33, 38, 43, 48 s.

**Interprétation stricte** : `activeAtTeardown=1` est le marqueur du journal de rollback encore actif au moment de `EspNativeGameplayEventChain_reset()`, **pas** celui d'une fenêtre dialog toujours ouverte ; la destruction de session l'abandonne et libère l'owner, conformément au code. Pas de preuve de fuite dans les fenêtres fournies, mais pas de certification des branches de rollback après échec de présentation. `NATIVEFRAME BOUNDARY-INLINE` est un fallback préexistant ; RNG/FNV des frames de cache non canoniques ne sont pas des invariants cross-boot. **PASS matériel ciblé BOOT→START→INTRO→Entrance→pickups/porte/dialogue→EXIT**, pas de LOAD V11, SAVE écrit, combat, reboot, plusieurs sessions, ni fatal `DoomRPG_FreeAppData`. **Le SHA de code `ba758095` est gelé ; clôture uniquement docs-only après PASS, pas de merge automatique.**

---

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

## PR #225 — Suppression ABI Render_setGrayPalettes : PASS matériel CYD (21 octobre 2026)

**Code normal `esp32-cyd` exactement testé : `3acd358e15a13430e8aa991f2797da73d75ac91f`**, sur `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225) ; base main inchangée `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39677462114 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677462114), [CI PR #39677472767 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39677472767). Budgets statiques : **normal RAM 49 536 B / flash 825 509 B**, bringup **49 688 / 846 317 B**, trace **49 584 / 842 261 B**.

**Retrait** : `Render_setGrayPalettes(Render_t*)` n'est plus défini ni déclaré côté ESP32 ; la fonction desktop de référence subsiste sous `#ifndef DOOMRPG_ESP32`. Aucun appelant natif dans `ESP32/src` ni `ESP32/include` selon test de régression dédié (sources C/C++ et headers, commentaires/chaînes exclus). Fonction legacy supprimée sans remplacement : elle mutait directement palettes et, côté desktop, plans de texture, contraire à l'ownership compact du port. FNV du corps legacy de référence **`6ff4291e`** préservé dans le test ; aucun nouveau chemin grayscale, allocations natives, map-wide textures, ZIP runtime, RNG ou gameplay.

**Serial exact reçu pour ce SHA** :
- **BOOT normal** ESP32-D0WD-V3, 4 MB flash, **PSRAM 0**, SD 240 MiB, PAK **241 entrées**, `palettes.bin` **6564 B**, palette `entries=3280 bytes=6560`, framebuffer partagé `160x120 RGB565` **38 400 B**, `RENDERSTART result=1 used=6576 heap8=169876->163300`, mappings PAK **8376 B** ; `Game=0`, `DOOMCANVASBRIDGE exports=0`.
- **MENU_MAIN** `frame=0f2c9fc3`, `ALIVE heap8=154860 largest8=110580` constant aux relevés 5–45 s puis 180 s ; `MAINSTART` armé `fec57f30`, `[MAINMENU] Runtime cleanup heap8=154860->163300 gained=8440`, `shapeData/mediaTexels/nodes/lines/mapSprites/mappings=NULL`.
- **INTRO** FNV première frame **`ade0195d`** ; touche semantic reveal/more/continue, `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE` ; `INTRODISP recovered=34056`, framebuffer inchangé pendant dispose.
- **MAP_INTRO** `/intro.bsp` CRC **`623f34e4`**, arena **14 095 B / FNV `c3882516`**, `FIRST_FRAME=71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY` ; déplacement `904→872→840`, rotation `64→128`, MOVE `840→839→838` ; `PLAYERRES` armure **0→4→8**. `ACTIONENGINE` SELECT `NOTHING_TO_USE` fail-closed sans mutation, puis porte **ligne 275** `DOORANIM frames=4`, `DOOR_OK`. Les `ALIVE` gameplay transmis donnent `heap8=113768 largest8=86004`, invariant `shapeData=0 mediaTexels=0` aux frontières.
- **EXIT** HUB System double confirmation, `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, cleanup MENU `gained=0`, FNV menu final **`0f2c9fc3`** ; `ALIVE heap8=159704 largest8=110580` répétées après EXIT.

**Interprétation prudente** : le `LARGE-LEARN-HOT` durant la préparation du cache et les FNV variables des frames cache intermédiaires ne démontrent pas de régression : le chargement et la présentation finaux aboutissent ; la première frame de référence et MENU_MAIN gardent leurs FNV historiques. Le `NATIVEFRAME BOUNDARY-INLINE` est un fallback préexistant. Le FNV RNG change naturellement selon la graine de boot ; pas de preuve de divergence. **PASS de non-régression BOOT→START→intro→Entrée→pickups/porte→SYS EXIT**, pas de nouveau LOAD/SAVE, combat, fatal `DoomRPG_FreeAppData`, ni garantie générale sur toutes les cartes/couleurs. Le SHA `3acd358e` est gelé comme frontière hardware ; documentation post-test **docs-only**, tout changement code ultérieur doit repasser CI et CYD. Pas de merge dans main.

---

## PR #225 — Retrait Render_loadPalettes ABI : PASS matériel BOOT → START → EXIT (21 octobre 2026)

**Code exactement flashé/testé sur classic CYD, `esp32-cyd` normal : `2080e250a0c60d81d3304988d8c89ea9fd328f7b`** ; branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), main de base `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39675709558 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675709558), [CI PR #39675715983 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39675715983). Builds normal **49 536 B RAM / 825 517 B flash**, bringup **49 688 / 846 321 B**, trace **49 584 / 842 269 B**. 4 096 cycles du vrai C loader palettes avec remplacement, couleur RGB565 et delta mémoire, corps historique normalisé FNV **`3573ad2c`** ; test initialiseur Render préservé FNV **`f6343a76`**.

**Frontière retirée** : `Render_loadPalettes(Render_t*)` n'est plus exposé côté ESP32. Son corps exact est devenu `static EspNativeRenderStartup_loadPalettes(Render_t*)` dans `render_startup_bridge.c`, et `EspNativeRenderStartup_initialize` appelle ce propriétaire privé. Déclaration desktop gardée sous `#ifndef DOOMRPG_ESP32` ; conversion via `Render_make565RGB` inchangée. Pas de modification de la source native PAK, du `PlatformVideo` partagé, des arènes, du RNG ou du gameplay.

**Preuves Serial sur le vrai CYD** : 
- **Boot complet** : ESP32-D0WD-V3, 4MB flash, **PSRAM=0** ; SD 240MiB, PAK indexé **241 entrées**, `/sintable.bin=1024 B`, `/palettes.bin=6564 B` par PAK ; `[RENDER] palettes loaded: entries=3280 bytes=6560`. Shared framebuffer **160×120 RGB565 / 38 400 B**, `ptr=0x3ffca054`, pitch=320 ; `RENDERSTART result=1 used=6576 heap8=169876->163300` ; mappings **8376 B** puis `heap8=154860`. `DOOMCANVASBRIDGE exports=0`, `Game=0`, objets desktop lourds absents.
- **Menu stable** : `MAINBOOT READY`, FNV final **`0f2c9fc3`**, `[ALIVE] heap8=154860 largest8=110580` à 5s, 10s, 120s, 125s, sans dérive observée. L'armement du bouton START préserve la frame attendue `fec57f30`.
- **START / intro** : `[MAINMENU] Runtime cleanup heap8=154860->163300 gained=8440`, tous les champs legacy `shapeData/mediaTexels/nodes/lines/mapSprites/mappings=NULL` ; player FNV `e745fce9`; intro première frame FNV **`ade0195d`**, `FINAL-TEXT-PRESENTED` → `FINAL-CONTINUE`, `INTRODISP recovered=34056` et FNV inchangé entre début et fin de disposal (la valeur de frame avant disposal dépend de l'horloge et des taps).
- **MAP_INTRO Entrance** : `/intro.bsp` CRC **`623f34e4`**, arena **14095 B / `c3882516`**, `ENGINESESSION FIRST_FRAME frame=71ca7465`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`. MOVE **904→872→840**, TURN **64→128**, MOVE **840→839→838**, `PLAYERRES COMMIT` armure **0→4→8** ; HUD 30/30 ; `shapeData=mediaTexels=0` aux frontières. `NATIVEFRAME BOUNDARY-INLINE` ponctuel déjà connu, pas un incident créé par ce jalon.
- **SYS EXIT** : HUB System, confirmation double `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, `[MAINMENU] Runtime cleanup gained=0` (slots déjà libérés) ; frame MENU_MAIN identique **`0f2c9fc3`** ; `[ALIVE] heap8=159704 largest8=110580` après retour. Pendant gameplay, `ALIVE heap8=113768 largest8=86004` ; stabilité sur les relevés fournis.

**Limites de la preuve** : PASS matériel de non-régression **palette startup + affichage menu/intro/monde + pickups + EXIT**. Le test n'inclut **pas de LOAD après EXIT**, de SAVE écrit, de combat, de reboot après sauvegarde ni d'appel du destructeur fatal `DoomRPG_FreeAppData`. Ne pas extrapoler cette validation aux autres jalons de code. SHA `2080e250` **gelé après PASS** ; seuls des commits documentaires sont permis pour sa clôture, un nouveau changement de code nécessitera sa propre CI et son test matériel. Pas de merge automatique.

---

## PR #225 — Render_freeRuntime 1→0 : PASS matériel CYD avec deux EXIT (21 octobre 2026)

**Dernier code effectivement validé sur le classic CYD, environnement normal `esp32-cyd` : `3b551a6d0c17f28b392fe04675f5f428b4d545a8`**, sur [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), branche `agent/esp32-retire-render-free-abi` issue de main `61bf1519730af5d81aeef5faeeba31bed210bfac`. [CI push #39650761704 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650761704), [CI PR #39650771777 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39650771777). Budgets statiques inchangés : **normal 49 536 B RAM / 825 529 B flash**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**.

**Frontière native et correction d'ownership** : l'ancienne ABI `Render_freeRuntime` ne doit plus être liée côté ESP32 ; le corps de cleanup des seuls champs compatibilité `Render` (ordre des frees/NULL inchangé) est désormais `EspNativeRenderRuntime_releaseCompatibility(Render_t*)` dans `render_startup_bridge.c`, déclarée côté ESP32 dans `esp_render_startup_bridge.h`. Deux appelants **réels** sont conservés : `DoomRPG_esp32ReleaseMainMenuMemory` à START et `EspNativeEngineRoot_releaseRender` au teardown fatal. La première tentative strict-root (`4b6c93d`) a été rejetée par CI parce qu'elle ignorait START, puis corrigée. Tests C : **4096 cycles du vrai nettoyage START** et gardes d'échec, **4096 cycles du vrai destructeur** (framebuffers shared/owned, full/partial, freePtr), empreintes normalisées `Render_freeRuntime=8042d34c` et `Render_free=7e988863`. Les allocations natives de map, le framebuffer PlatformVideo et les overlays restent indépendants. Aucun retour aux ZIP, gros `shapeData` ou `mediaTexels`.

**Preuves Serial de ce nouveau SHA (ne pas confondre avec le PASS antérieur de `dfd77e6`)** :
- **START** : MENU_MAIN sélectionné `fec57f30`; `[MAINMENU] Runtime cleanup ... heap8=154860->163300 gained=8440 largest8=110580->110580`, `nodes/lines/mapSprites/mappings/shapeData/mediaTexels=0x0`. L'intro `ST_INTRO` présente FNV `ade0195d`, séquence complète jusqu'à `FINAL-CONTINUE`; `INTRODISP recovered=34056` sans modifier le framebuffer retenu.
- **Entrée nouvelle partie** : `/intro.bsp` CRC `623f34e4`; `MAPRT arenaBytes=14095 arenaFNV=c3882516`, `MAPFLASH REUSE HIT`, `FRESH-VISIBLE/READY`, `shapeData=0 mediaTexels=0`. MOVE `904→872→840`, TURN `64→128`, MOVE `840→839→838`; Armor Shards `0→4→8` avec mutations et messages locaux bornés.
- **Premier EXIT** : HUB System EXIT double-confirmé `saveWrite=no`, `RESIDENTRESET heap8=141696->159704 released=18008 empty=1`, cleanup MAINMENU `gained=0`, retour MENU_MAIN FNV `0f2c9fc3`; `ALIVE heap8=159704 largest8=110580`.
- **LOAD réel après EXIT** : `SAVESLOTS MAIN-OPEN`, page 2, slot07 confirmé, SAVE **V11 5604 B** ; `NATIVESAVE LOAD world=...restored-exact` (resources, scripts, lignes, transformations, automap, 30 monstres, topology, position, activation, drops), `MONSTERSTATE RESTORE rngCalls=0`, `MONSTERACT RESTORE activeCount=22`, `MAPFLASH REUSE HIT`, `RESUME-VISIBLE/READY`. Un relevé `ALIVE heap8=138888` intervient **pendant** la reprise, avant la réallocation du cache ; ne pas le comparer à un heap steady-state.
- **Gameplay sauvegardé** : PASS_TURN, MOVE `310→278→246`, strafe `246→245`, SELECT porte160 (`DOORANIM` 4 frames, `DOOR_OK`) ; MOVE `245→213→181`, activation sprites6/7 **22→24**. `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT sprite7` : joueur HP **30→27**, armure **10→8**, RNG rollback pendant probe puis commit, `DAMAGECUE DONE delayed=no` et `VIEWFLASH EXPIRE`. Pas de tir du joueur dans ces **nouveaux** logs (ce tir était vérifié sur le SHA antérieur).
- **Deuxième EXIT** : HUB System EXIT double-confirmé sans écriture SAVE, `RESIDENTRESET released=18008 empty=1`, `[MAINMENU] Runtime cleanup ... gained=0`, retour FNV `0f2c9fc3`; `ALIVE heap8=159704 largest8=110580`. Durant jeu frais et LOAD : `ALIVE heap=179012 heap8=113768 largest8=86004` répété, sans dérive observée sur les fenêtres transmises.

**Portée de validation** : **PASS matériel de non-régression des deux appelants en pratique pour START** et des transitions normal START/EXIT/LOAD/EXIT, plus combat ; l'appel à la fonction de cleanup depuis le **teardown fatal** n'est pas exécuté matériellement, seulement testé en vrai C hôte. `SYS EXIT` correspond au reset de session et au cleanup des slots, pas à `DoomRPG_FreeAppData`. Pas de SAVE neuf, reboot, mort joueur, fatal teardown, mesure de fuite hors fenêtres, ni vérification visuelle pixel indépendante. Le code `3b551a6` est **gelé après hardware PASS** ; commits de clôture documentaire **docs-only**. Aucune modification du code ne peut hériter automatiquement de ce PASS.

---

## PR #225 — Retrait ABI Render_free : PASS hardware non-régression / destructor testé en C (21 octobre 2026)

**Code exactement testé sur classic CYD, profil normal `esp32-cyd` : `dfd77e63629a0a457ffe693d28db140cf30d2240`**, branche `agent/esp32-retire-render-free-abi`, [PR #225](https://github.com/Kharn27/DoomRPG-RE/pull/225), créée depuis **main exact** `61bf1519730af5d81aeef5faeeba31bed210bfac` (merge PR #224). [CI push #39554989115 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39554989115) et [CI PR #39555113606 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39555113606). Builds normal, bringup, trace et audits/tests hôte réussis. Budgets statiques : **normal 49 536 B RAM / 825 529 B flash**, bringup **49 688/846 341 B**, trace **49 584/842 281 B**.

**Frontière retirée** : `Render_free` n'est plus exportée ni déclarée pour ESP32. Le corps de destruction, conservé hors nom et `static`, appartient désormais à `engine_stubs.c` sous `EspNativeEngineRoot_releaseRender(Render_t*, boolean)` et n'est appelé que par `DoomRPG_FreeAppData` (teardown fatal root). Ordre préservé : détacher le framebuffer si alias du `PlatformVideo` partagé, `Render_freeRuntime` (slots de compatibilité hérités), libérer plafond/sol/échelle/palettes, puis framebuffer possédé, texture éventuelle et `freePtr`. **Le framebuffer partagé 160×120×2 B n'est jamais libéré par Render**. Le `Render_freeRuntime` reste une ABI et un owner séparé, à ne pas retirer sans nouveau jalon. `src/Render.h` conserve la déclaration desktop sous `#ifndef DOOMRPG_ESP32`. Aucun changement de gameplay, map, RNG, PAK, sauvegarde, rendu, timing ou input. Le libellé Serial `[RENDERFREE] ... owner=esp-native-render-startup` est historique, pas une preuve d'ownership du bridge.

**Preuves de parité hôte CI** : empreinte FNV-1a du corps `Render_free` normalisé **`7e988863`** ; **4096 cycles** du vrai C extrait de production avec full/partial state, framebuffer partagé/possédé, `freePtr` faux/vrai, absence de free du backing PlatformVideo et compteurs de nettoyage ; test root 4096 cycles, test startup 4096 plus échecs fail-closed. Le test startup a été réancré à `EspRenderStartupBridge_start` car il dépendait autrefois du commentaire précédant `Render_free`. Premier commit `3d7b4c8f` avait une CI rouge **test-only** sur l'ancienne ancre ; correction `dfd77e6`, puis deux CI vertes. Les tests hôte n'attestent pas d'un appel fatal réel sur le CYD.

**Preuves Serial réellement transmises sur le firmware normal** :
- **START/intro** : menu armé `fec57f30`, `MAINSTART shapeData=0 mediaTexels=0`, joueur neuf `HP30/30 armor0`; première intro FNV `ade0195d`, séquence jusqu'à `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE`, `INTRODISP recovered=34056`, framebuffer stable à l'évacuation.
- **MAP_INTRO Entrance** : `/intro.bsp` CRC `623f34e4`, arena compacte **14 095 B / FNV `c3882516`**, `MAPFLASH REUSE HIT`, `ENGINESESSION FRESH-VISIBLE/READY`, `shapeData=mediaTexels=0`. MOVE `904→872`, rotation `64→128`, strafe `872→840`, MOVE `840→839→838`; deux Armor Shards `armor 0→4→8`, état joueur confirmé par `PLAYERRES COMMIT`.
- **SYS EXIT** : HUB/System/EXIT double-confirmé, `saveWrite=no`, `RESIDENTRESET released=18008 empty=1`; menu revenu FNV **`0f2c9fc3`**, `heap8=159704 largest8=110580` stable aux relevés transmis. Ceci est un **reset de session**, pas un appel à `Render_free`.
- **Premier LOAD après EXIT** : `SAVESLOTS MAIN-OPEN`, page 2 slot07, V11 **5604 B** ; `world=...restored-exact`, monster-state/positions/topology/activation et overlays rechargés ; `MONSTERSTATE RESTORE rngCalls=0` ; `MAPFLASH REUSE HIT`, `RESUME-VISIBLE/READY`, `shapeData=mediaTexels=0`. Monstres initiaux **30**, activés **22**.
- **Gameplay V11** : MOVE `310→278`, STRAFE `278→277`, MOVE `277→245`, SELECT porte160 avec animation 4 frames puis MOVE `245→213→181`, activation sprites 6/7 (**22→24**). `MONSTERRETAL COMMIT sprite7` : HP **30→27**, armure **10→8**, RNG commit après animation ; `DAMAGECUE DONE delayed=no`. Pistol sur sprite7 : HP **6→3**, armure **4→2**, munitions **38→37**, ordre de tour observé.
- **Mémoire observée** : en gameplay neuf et après LOAD `ALIVE heap=179012 heap8=113768 largest8=86004`, répétée dans les relevés fournis, sans variation. `NATIVEFRAME BOUNDARY-INLINE` ponctuel = fallback borné connu, pas un nouveau crash. Un `COMBAT-INPUT-BLOCK queued=no` durant animation est la politique préexistante, non corrigée ici.

**Portée exacte** : **PASS matériel de non-régression** sur START, intro, resident map, mouvement, pickups, EXIT, LOAD V11, porte et combat ; **PASS hôte du vrai corps de destructeur**, mais **aucune exécution fatale de `DoomRPG_FreeAppData → EspNativeEngineRoot_releaseRender` démontrée sur matériel**, donc ne pas revendiquer cette voie hardware. Aucun SAVE nouveau, reboot, mort joueur ni couverture universelle de fuites ; aucune preuve pixel visuelle indépendante sur la première scène LOAD. Code `dfd77e6` gelé après ces logs ; clôture post-test **docs-only**, pas de merge automatique.

---

## PR #224 — review P2 initial-WORLD lease : validation matérielle CYD ciblée (20 octobre 2026)

**Dernier code de production soumis au test CYD normal `esp32-cyd` : `f15c412c757c40eceacd353eec3c3439d33462c2`**, sur [PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), depuis `main=6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`. [CI push #39463831546 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39463831546), [CI PR #39463839288 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39463839288) : vrais tests C de composition ActionEngine, 4096 cycles du garde extrait EXIT→LOAD→BACK et première présentation WORLD, plus tests 4096 startup/fail-closed, audits ELF et builds normal/bringup/trace. Budgets statiques : **normal 49 536 B RAM / 825 581 B flash**, bringup **49 688/846 385 B**, trace **49 584/842 329 B**. Le code de cette version diffère du dernier test `0686740c` : la review P2 était fondée et le correctif exigeait donc un **nouveau** test matériel, fourni ensuite.

**Revue P2 validée et résolue** : après `EspNativeGameplayFacingLabel_refresh("SESSION-ARM")`, la première présentation du monde intervient avant `gameplayState.active=1`. Le garde antérieur `!isActive()` bloquait ainsi la peinture du label sur cette image initiale. `EspNativeResidentGameplay_ownsWorldPresent()` autorise désormais le compositeur soit en jeu actif, soit pendant un lease synchrone `firstWorldPresentArmed` strictement autour du premier `Esp32PlatformVideo_present()`. Le lease est annulé sur succès **et** échec ; `active`, horloge de jeu et entrée tactile ne s'arment qu'après présentation réussie. Sur MENU_MAIN, INTRO, LOAD/SAVESLOTS et écrans de transition, le garde refuse toujours le compositeur HUD (et conserve le `facing.dirty` pour le prochain WORLD). [Discussion P2 répondue et résolue](https://github.com/Kharn27/DoomRPG-RE/pull/224#discussion_r4322799482). Pas de changements dans RNG, calculs de combat, sauvegarde ou carte.

**Vrai test CYD transmis pour ce SHA, incluant un nouveau jeu et un LOAD V11 après EXIT :**
- **START / entrée** : MENU FNV `fec57f30` une fois armé ; premier ST_INTRO FNV `ade0195d`, séquence complète, `INTRODISP recovered=34056`. `/intro.bsp` CRC `623f34e4`, arena `14095 B` FNV `c3882516`; `MAPFLASH REUSE HIT`, empreintes vérifiées, buildUs=0 ; `SESSION-ARM`, `RESIDENTGAMEPLAY READY entry=fresh-first-frame` et `ENGINESESSION FRESH-VISIBLE` après `GAMEPLAYHUD REPAINT`. Le Serial démontre la séquence de présentation et l'activation, **pas le contenu pixel exact du label sans observation visuelle indépendante**. `shapeData/mediaTexels=0`.
- **Gameplay frais / EXIT** : mouvement `904→872` (`previewUs=108009`), HUB/System/EXIT confirmé sans écriture SAVE, `RESIDENTRESET released=18008 empty=1`; MENU_MAIN FNV `0f2c9fc3`, `heap8=159704 largest8=110580`.
- **Premier LOAD après EXIT** : `SAVESLOTS MAIN-OPEN slots=10 pages=2`, puis slot04 confirmé, SAVE V11 `5604 B`. Le bug historique de barre grise avait déjà été **visuellement confirmé corrigé** par l'utilisateur sur `0686740c`; sur le **nouveau** SHA, les logs prouvent l'ouverture sans anomalie signalée, sans inclure de capture/empreinte du haut d'écran.
- **LOAD restauré** : `NATIVESAVE LOAD ... version=11 ... world=...restored-exact`, 30 monstres, 13 activés, état joueur `HP33/34 armor23/23`, position `1632,544`, `MONSTERSTATE RESTORE rngCalls=0`, `MONSTERPOS RESTORE`, `RESIDENTGAMEPLAY READY entry=checkpoint-resume`, `ENGINESESSION RESUME-VISIBLE/READY`. `MAPFLASH REUSE HIT`, pas de reconstruction. `heap8=113768 largest8=86004` constants dans les échantillons observés, aussi avant EXIT en jeu neuf.
- **Vrai gameplay V11 / attaque** : PASS_TURN, MOVE `281→282`, Health Vial `HP33→34`, SELECT porte113 avec animation 4 frames, activation sprite322 `activeCount 13→14`, projetiles Malwrath 3 salves × 3 frames ; `MONSTERATKVIS COMPLETE`, `MONSTERRETAL COMMIT sprite322 HP34→28 armor23→17 rngRollback=closed`, `DAMAGECUE DONE delayed=no`, `VIEWFLASH EXPIRE`. `heap8=113768 largest8=86004` reste stable aux relevés ~2344, 2349, 2360, 2365, 2370 s. Pas de conclusion extrapolée sur les autres familles d'attaque.
- **Bruit identifié, hors périmètre PR #224** : `[NATIVESPRITE] CROSS` est un `printf` inconditionnel dans `esp_native_sprite_renderer.c:1367`; `TRANSIENT` aussi aux branches cull/draw (autour des lignes 1099, 1116, 1137), répété à chaque frame. Ces impressions détaillées devront passer en `DRPG_LOGT` dans un milestone ultérieur pour assainir `esp32-cyd` normal, tout en préservant `UNSUPPORTED/OVERFLOW`, les vrais compteurs de rendu et la possibilité de les activer avec `esp32-cyd-trace`. Aucun comportement de rendu ou diagnostic n'est modifié ici.

**Frontière de validation** : PASS de parcours hardware et combat ciblés + CI. Les pixels précis du label initial ne sont pas vérifiables par Serial seul ; pas de SAVE neuf, mort joueur, reboot ni fatal teardown. Ancien SHA `0686740c` et nouveau `f15c412c` sont documentés séparément pour ne pas mélanger leurs preuves. Clôture documentaire uniquement après le code testé ; **ne pas modifier de code sans nouveau test CYD**, ni merger automatiquement.

---

## PR #224 — Render_startup privé + correctif HUD sur premier LOAD après EXIT : PASS CYD ciblé (20 octobre 2026)

**Code normal `esp32-cyd` testé sur classic CYD : `0686740c1361068f3c96d05eab95e4713b37aa49`** ([PR #224](https://github.com/Kharn27/DoomRPG-RE/pull/224), `agent/esp32-retire-render-startup-abi`, base exacte main fusionné `6b1d0c44e90414dc95c8650fbe6ad048c5a70ae1`). [CI push #39343404155 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343404155), [CI PR #39343408609 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39343408609), tests hôte C (4096 cycles startup + cinq chemins d'échec, 4096 cycles non-world EXIT/LOAD/BACK avec échec physical present, vrai compositeur de dégâts avec cas facing.dirty), trois builds normal/bringup/trace et audits ELF. **RAM statique normale 49 536 B / flash utilisé CI 825 537 B**, bringup **49 688/846 333 B**, trace **49 584/842 281 B**. Le log de flash local indique `Wrote 825920 bytes ... Hash ... verified` : longueur du firmware écrit distincte de l'occupation `Flash used` calculée par PlatformIO.

**Frontière Render native permanente** : `Render_startup` ne reste plus exporté ni déclaré pour ESP32 ; son unique implémentation native devient `static EspNativeRenderStartup_initialize` dans `esp_native_render_startup` propriétaire (fichier `render_startup_bridge.c`), appelée exclusivement par `EspRenderStartupBridge_start`. Le corps C est conservé à l'identique hors nom/static, FNV normalisé **`f6343a76`** ; lecture PAK de `sintable.bin`, `palettes.bin`, pitch 320, framebuffer unique RGB565 **38 400 B**, erreurs fail-closed et allocations sont inchangés. Les lignes Serial `[RENDERSTART] OWNER api=Render_startup` / `Render_startup result=1` restent des **libellés historiques**, pas des symboles ABI.

**Bug UI reproduit avant ce correctif, puis résolu sur le CYD :** après `SYS EXIT`, le **premier** affichage du sélecteur MENU_MAIN `Load Game` montrait la barre supérieure grise du gameplay ; BACK puis LOAD supprimait le défaut. Cause vérifiée dans le code : `EspNativeResidentGameplay_reset` réinitialise `EspNativeGameplayFacingLabel` avec `facing.dirty=1`. Le sélecteur efface pourtant les **160×120** pixels, mais le wrapper ActionEngine présentait ensuite `paintFeedback(NONE)` et retuilait `k.bmp` sur les 20 pixels supérieurs (et consommait `dirty`). Le correctif final `98f748b0`, suivi de commits **test-only** `39d075ac` et `0686740c`, fait court-circuiter la composition HUD à `__real_Esp32PlatformVideo_present()` tant que `EspNativeResidentGameplay_isActive()==0`. Les écrans MENU_MAIN, INTRO, SAVESLOTS et transition ne sont plus possédés par le feedback gameplay ; monde actif, animations, RNG et tours ne changent pas. **Le propriétaire d'un écran, non le peintre LOAD, porte la correction.**

**Preuves utilisateur sur le firmware normal final (code gelé `0686740c`) :**
- **Boot** : ESP32-D0WD-V3 240 MHz, flash 4 MB, PSRAM=0 ; Canvas 44 B, Game=0, Render 1532 B, `[RENDERCORE] SETUP ...160x80@0,20 arrays=1280B`, `[RENDERSTART] Render_startup result=1 used=6576`, palettes 3280 entrées, mappings 8376 B, `[LAYOUT] READY`; MENU_MAIN FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580` répétables à 5/10/15 s.
- **START → Entrance** : intro premier framebuffer **`ade0195d`**, `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE`, `INTRODISP recovered=34056` ; `/intro.bsp` CRC **`623f34e4`**, runtime compact **14 095 B / FNV `c3882516`**, `shapeData=0` et `mediaTexels=0`. Première exécution FLASH MAP `REUSE MISS cachedMap=2` puis copie interne complète **`buildUs=14665621`** (~14,67 s), empreintes index/payload vérifiées ; c'est une reconstruction ponctuelle du cache flash, pas une latence par action du gameplay. Entrée gameplay `[ENGINESESSION] FRESH-VISIBLE/READY`. RAM en gameplay `heap=179012 heap8=113768 largest8=86004` stable sur plusieurs `ALIVE`.
- **World / EXIT** : mouvements `904→872→840→839`, rotation `64→128`, ramassage Armor Shard `0→4`, HUB→System→EXIT confirmé `saveWrite=no`. `[RESIDENTRESET] ... released=18008 ... empty=1` et retour MENU_MAIN FNV canonique **`0f2c9fc3`**, `heap8=159704 largest8=110580`.
- **Scénario régression exactement défaillant précédemment** : *sur le premier* MENU_MAIN LOAD, `[MENUTOUCH] CONFIRM-PASS item=1` → `[SAVESLOTS] MAIN-OPEN slots=10 pages=2`, le testeur confirme **« plus de barre grise supérieur.. niquel »**, heap menu constant `heap8=159704 largest8=110580` aux relevés ~89/94 s. **PASS matériel visuel ciblé.**

**Précision de portée** : ce **nouveau** SHA n'a pas encore de trace BACK→LOAD, OPTIONS, chargement effectif d'un slot V11 ni combats ; ces trajets ont été éprouvés **sur le premier code `82b08e4d2faeab01f6289b2906ea3bd09c4e8fa1` avant la correction de composition**, pas sur `0686740c`. Ne pas fusionner les observations de SHA. Pas de SAVE nouveau, mort joueur, reboot ni fatal teardown. `NATIVEFRAME BOUNDARY-INLINE` sur rotation est un fallback borné déjà connu. L'utilisateur perçoit toujours ~300–400 ms de temps mort hors combat depuis les animations : **ce jalon ne résout pas la réactivité**, suivi distinct d'input/service. Le SHA n'est pas imprimé dans les logs ; l'identité du firmware repose sur le flash communiqué et le HEAD de branche. **Code gelé après PASS, clôture documentaire exclusivement ; pas de merge automatique.**

---

## PR #223 — retrait de Render_setup : PASS matériel CYD ciblé (20 octobre 2026)

**Nouveau dernier code matériellement éprouvé sur `esp32-cyd` normal : `eb93bf2fefe3aa48cd87b933648d3a84c78f9743`**, branche `agent/esp32-retire-final-canvas-free-abi`, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base main exacte `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. [CI push #39338723652 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338723652), [CI PR #39338727944 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39338727944) : tests host C/Python, builds normal/bringup/trace et audits ELF. Budget statique firmware normal **49 536 B RAM / 825 525 B flash** (−56 B contre `Render_init` déjà retiré), bringup **49 688/846 333 B**, trace **49 584/842 285 B**. Le log de flash local indique une écriture vérifiée de 825 904 B (taille du binaire chargé, distincte de l'attribution `Flash used` CI).

**Changement uniquement de frontière** : l'appel et le symbole ESP32 `Render_setup` ont disparu ; son corps fonctionnel, conservé sans modification hors `static` + nouveau nom, vit dans `engine_stubs.c` en `EspNativeEngineLayout_setupRender`, appelé une fois par `EspNativeEngineLayout_startupCanvas`. Fingerprint corps normalisé **`ec9d1151`** ; test du vrai C hôte sur **4096** cycles dimensions 160×80 paires/impaires, réinitialisation et **trois** échecs d'allocation. Les trois tableaux largeur160 (`ceilingColor`, `floorColor`, `columnScale`) conservent **1280 B** utiles ; hauteur impaire arrondie comme avant, frees/erreurs préservés. Le fingerprint source Canvas layout normalisé reste **`9166e429`**. Aucun changement `Render_startup`, palettes, mappings, RAM du framebuffer, PAK, RNG, gameplay, sauvegardes, moteur de rendu.

**Preuves Serial sur classic CYD ESP32-D0WD-V3, 4 MB flash / PSRAM 0 :**
- **Boot/layout** : `[RENDERCORE] INIT ... bytes=1532`, `[CORE] Render used=1548`, Canvas `exports=0/nativeText=1/bytes=44`, `Game used=0`, `[RENDERCORE] SETUP ... view=160x80@0,20 arrays=1280B`, `[LAYOUT] READY ...`, `[RENDERSTART] Render_startup result=1`, framebuffer logique `160x120 RGB565/38400B` ; menu FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580` identiques à 5, 10, 15 et 40 secondes.
- **START/intro/fresh** : première frame intro FNV **`ade0195d`**, FINAL-CONTINUE, disposer **34 056 B**, `/intro.bsp` CRC **`623f34e4`** ; arena compact **14 095 B, FNV `c3882516`** ; `ENGINESESSION FRESH-VISIBLE/READY`, zéro `shapeData/mediaTexels`. Mouvements `904→872→840→839→838`, pickup Armor Shard `0→4→8`, porte275 ouverte/animée, HUD/HUB OK. `ALIVE heap8=113768 largest8=86004` à 53, 59, 64 s.
- **EXIT** : HUB SYS confirme `saveWrite=no`, `[RESIDENTRESET] ... released=18008 ... empty=1` ; retour menu frame **`0f2c9fc3`**, `heap8=159704 largest8=110580` aux relevés à 69/74 s.
- **LOAD réel** : page2, slot07 **V11 / 5 604 B** ; `NATIVESAVE LOAD ... world=...restored-exact` (ressources, scripts, lignes/textures, suppressions, crates, automap, 30 monstres, topo/positions/activation/drops). `MONSTERSTATE RESTORE rngCalls=0` ; `RESUME-VISIBLE`, `shapeData/mediaTexels=0`. `MONSTERACT` **22→24** après porte160 ; déambulation, STRAFE, porte held-closed pendant le tour monstre, puis `DOORANIM POST-MONSTER-COMPLETE`.
- **Combats réels** : sprite7 `MONSTERRETAL COMMIT HP30→27 armor10→8` ; sprite6 plusieurs ripostes `MISS-COMMIT` avec RNG avancé ; Pistol sprite6 **hp8→2→0**, munitions 38→37→36 et GIBFX ; Pistol sprite7 **hp6→3**, puis Axe `weapon=0` **hp3→0**, `MONSTERDROP COMMIT slot5 type6 subtype1 visible=1`, GIBFX. Sprite7 riposte ensuite `HP27→24 armor12→10`. `ALIVE heap=179012 heap8=113768 largest8=86004` stables sur les échantillons 104, 109, 114, 119, 124, 129, 134, 139 et 144 s après la reprise.
- **Observation utilisateur / fluidité (non causée ni corrigée par ce retrait d'ABI)** : sensation de perte de nervosité depuis les animations, taps répétés. Les logs attestent `[RESIDENTGAMEPLAY] COMBAT-INPUT-BLOCK tap=8/9 ... queued=no` pendant une animation d'attaque monstre, `[MONSTERATKVIS] phaseMs=500`, frames de déplacement axial ~104–127 ms et rotations ×2 ~220–252 ms ; `[DAMAGECUE] DONE ... delayed=yes` avec gap 608 ms puis 349 ms sur certaines cues. Les taps bloqués en combat sont **explicitement abandonnés**, pas conservés pour exécution. Un `MENUTOUCH MISS hit=-1` est un toucher hors carte, à distinguer. La stabilité des ressources ne garantit pas la réactivité. **Suivi requis ultérieur** : analyser la politique d'admission pendant les animations/retaliations et définir, si sémantiquement sûr, un éventuel petit tampon borné (pas de double-tour/replay de tir, pas de mutation ni de RNG avant la clôture du tour). Ne pas masquer ces pertes en supprimant les logs ni optimiser `PlatformVideo_present` prématurément.

**Couverture/limites** : ces logs ne testent ni SAVE nouveau, ni mort joueur, ni reboot, ni teardown fatal du root, ni EXIT après LOAD ; pas de preuve universelle d'absence de fuite. Le SHA n'est pas imprimé en Serial ; attribution par le firmware utilisateur testé. `NATIVEFRAME BOUNDARY-INLINE` deux fois pendant START est un fallback borné déjà antérieur, non échec du setup. **Clôture du code `eb93bf2` = PASS matériel ciblé, code gelé, documentation seulement ; ne pas propager ce PASS à un code ultérieur.** Aucun merge automatique.

---

## PR #223 — retrait du constructeur Render_init : PASS CYD (20 octobre 2026)

**Dernier code réellement validé sur le classic CYD, profil normal `esp32-cyd`** : `19f52749b18cf60cc14ecbacd2a32e4756aac2b1`, sur `agent/esp32-retire-final-canvas-free-abi`, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223), base exacte de `main` `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`. Commit initial code `f97d16eac8895b95f84c5096529cfe6d7071ca8f`, correctif **uniquement de borne du test Canvas** `19f52749`. [CI push #39336850874 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336850874) et [CI PR #39336855926 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39336855926) : host C/Python, trois builds, audit ELF et compilations. **RAM statique normal 49 536 B / flash 825 581 B** (−28 B par rapport au jalon Canvas-only 825 609 B) ; bringup **49 688/846 393 B**, trace **49 584/842 333 B**.

**Frontière et parité** : `Render_init` n'est plus un appel/export ESP32 ; son corps exact, initialisation incluant NULL/stockage fourni/OOM et zéro complet du `Render_t`, est déplacé sous le root natif `EspNativeEngineRoot_initRender` (`static` dans `engine_stubs.c`). FNV source normalisée **`884791fe`** ; vrai corps compilé en test host 4096 cycles d'allocation et de stockage fourni et simulation OOM. Le constructeur Canvas conserve le FNV **`b621a796`**. Les fonctions `Render_setup`, `Render_startup`, `Render_free`, le framebuffer partagé, palettes, mappings et rendu n'ont pas changé. `Render_t=1532 B` normal, `Game=0`, `DoomCanvas=44 B`.

**Preuves Serial du nouveau SHA** :
- **Boot et menu** : `[DOOMCANVASBRIDGE] INIT exports=0 nativeText=1 desktopTU=no bytes=44`, `Render_init` reste une **chaîne diagnostique**, pas un appel au symbole retiré ; `[RENDERCORE] INIT ... bytes=1532` / `[CORE] Render used=1548`; `CORE READY ... heap used=2500`, HUD `160x80@0,20`, framebuffer logique `160x120`, `Render_startup result=1`. Menu FNV **`0f2c9fc3`** et `heap8=154860 largest8=110580` stables aux ALIVE 5/10/55/60 secondes.
- **START→intro→Entrance** : `MAINSTART shapeData=0x0 mediaTexels=0x0`, PlayerState neuf 52 B, intro première frame **`ade0195d`**, `FINAL-TEXT-PRESENTED`/`FINAL-CONTINUE`, `INTRODISP recovered=34056` avec intro `heap8=129244 largest8=98292` ; `/intro.bsp` CRC **`623f34e4`**, native arena **14 095 B / FNV `c3882516`** ; `ENGINESESSION FRESH-VISIBLE/READY`, `shapeData/mediaTexels=0`. Moves `904→872→840→839→838`, deux Armor Shards `armor=0→4→8`, rotation et HUB. ALIVE fresh 71 530/76 533/81 536 ms : **`heap8=113768 largest8=86004`** constants.
- **EXIT / LOAD exact** : HUB SYS → EXIT confirmé `saveWrite=no`, `RESIDENTRESET released=18008 empty=1` ; menu FNV restauré **`0f2c9fc3`**, `heap8=159704 largest8=110580`. MENU_MAIN Load page 2 → slot07, **V11 / 5 604 B** valide ; `NATIVESAVE LOAD ... world=...restored-exact` avec ressources/scripts/lignes/crates/automap/états monstres/topologie/positions/activation/drops ; `MAINLOAD state=3 intro=skipped`, 30 monstres, 22 actifs, `MONSTERSTATE RESTORE rngCalls=0`, `ENGINESESSION RESUME-VISIBLE/READY`, `shapeData/mediaTexels=0`. ALIVE à 128 087, 133 091, 138 129, 143 131, 148 736, 153 810, 160 009, 165 105 et 170 204 ms : **`heap=179012 heap8=113768 largest8=86004`** invariants.
- **Gameplay repris réel** : MOVE `310→278→246`, STRAFE `246→245`, ouverture porte160 (`DOORANIM COMPLETE`), activation ennemis **22→24**, mouvement `245→213→181→180`, fermeture de porte tenue durant riposte puis `DOORANIM POST-MONSTER-COMPLETE`. Player pickup Armor Shard `10→14`. Monstre sprite7 `MONSTERRETAL MISS-COMMIT` (RNG validé, joueur inchangé), sprite6 `MONSTERRETAL COMMIT` deux fois `HP30→28→26`, `armor14→12→10`, `DAMAGECUE DONE`. Deux tirs Pistol contre sprite6 : `hp8→2→0`, `ammo38→37→36`, mort et `GIBFX` peint puis expiré ; tir contre sprite7 `hp6→3`, `ammo36→35` puis riposte esquivée. `MONSTERACTIVESEQ COMPLETE` jusqu'au tour 10, pas d'échec gameplay.
- **Limites** : le `[NATIVEFRAME] BOUNDARY-INLINE` ponctuel après une rotation est un fallback borné antérieur, pas une panne liée au constructeur. Ce test n'a pas exercé SAVE neuf, mort joueur, fatal root cleanup, reboot ni sortie après LOAD ; heap stable sur les fenêtres observées, pas preuve d'absence universelle de fuite ; aucun SHA inscrit dans Serial, attribution fondée sur le firmware flashé déclaré.

**Clôture** : **PASS physique ciblé du code `19f52749b18cf60cc14ecbacd2a32e4756aac2b1`** ; ce SHA doit rester gelé, clôture documentaire uniquement. La poursuite sur cette branche est autorisée mais constitue un **nouveau jalon de code**, avec sa propre CI puis un nouveau PASS matériel obligatoire. Ne pas merger main automatiquement.

---

## PR #223 — Canvas final 1→0, destructeur native-root : PASS CYD ciblé (20 octobre 2026)

**Dernier code physiquement validé : `201232031e595563a42ca1e0d0f34d0252b1ab07`**, branche `agent/esp32-retire-final-canvas-free-abi`, [PR #223](https://github.com/Kharn27/DoomRPG-RE/pull/223) depuis **main fusionné exact `59e5cd90c9360d1b3a08d83d33cd28ed0732e5b1`**. CI [push #39334948960 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39334948960) et [PR #39334955182 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39334955182) : tests hôte C/Python (destructeur réel **4096 cycles NULL/full**, ordre story → intro → font → SDL_free, FNV du glyph blitter `4c4a9a93` et init `b621a796`), builds `esp32-cyd`, bringup, trace, audits ELF. **Normal RAM statique 49 536 B, flash 825 609 B** (−20 B vs dernier code #222) ; bringup **49 688/846 409 B**, trace **49 584/842 357 B**. Ce sont des résultats CI, distincts des relevés heap Serial.

**Frontière native** : dernier appel `DoomCanvas_free(..., true)` retiré du root ; `EspNativeEngineRoot_releaseCanvas` private/static de `engine_stubs.c` conserve exactement **StoryFit → IntroState → DoomRPG_freeImage(font) → SDL_free(Canvas)**. Ancien `esp_legacy_doomcanvas_bridge.c` renommé/dégraissé en `esp_native_canvas_text.c` : texte const-safe et blitter privé inchangés, sans allocation persistante. `src/DoomCanvas.h` n'expose plus `DoomCanvas_free` sous `DOOMRPG_ESP32`. **Zéro export desktop Canvas de cycle de vie** (init, setState, startup, free, drawString1 ; le no-op bringup historique `DoomCanvas_updateLoadingBar` est séparé, non gameplay). Aucun changement PAK, RNG, framebuffer, save ou mutations gameplay.

**Serial classic CYD fourni après flash** :
- **Boot/menus** : ESP32-D0WD-V3/4 MB/no PSRAM, `[DOOMCANVASBRIDGE] INIT exports=0 nativeText=1 desktopTU=no bytes=44`, `CORE READY stages=5 allocatedObjects=4 heap used=2500`, Render 1532/Game 0/Canvas 44 ; framebuffer 160×120 + HUD view 160×80@0,20, `MENU_MAIN finalFNV=0f2c9fc3`, `heap8=154860 largest8=110580`. Options `0acffb35`, Help/About 83 lignes, pages `5f22cf6b/d0788359/9213df95` puis retours menu exacts `0f2c9fc3`, sans rechargement BSP.
- **START/intro** : `MAINSTART shapeData=0 mediaTexels=0`, PlayerState neuf 52 B, `ST_INTRO=9`, premier FNV `ade0195d`, intro active `heap8=129244 largest8=98292` (ALIVE à 10 525 ms), `FINAL-TEXT-PRESENTED` puis `FINAL-CONTINUE`. `INTRODISP READY ... recovered=34056`, `INTROFIT HAND-RELEASE`, `INTROSTATE RELEASE`, pas de load BSP dans disposer. `/intro.bsp` CRC `623f34e4`, compact arena **14 095 B** FNV `c3882516`, `NATIVEBOOT READY` ; `ENGINESESSION FRESH-VISIBLE/READY`, world + HUD présentés, `shapeData/mediaTexels=0`. ALIVE fresh à **19 674 ms** : `heap8=113768 largest8=86004`.
- **EXIT et LOAD réel** : depuis gameplay neuf, HUB INV → SYSTEM → EXIT double-confirmé (`saveWrite=no`), `RESIDENTRESET released=18008 empty=1`, retour `MENU_MAIN FNV=0f2c9fc3`, ALIVE à 44 928 ms `heap8=159704 largest8=110580`. MENU_MAIN LOAD page 2, slot07 existant V11 **5604 B**, `result=valid`. `NATIVESAVE LOAD ... resources/script/lines/action/crates/automap/monsters/topology/positions/activation/drops ... restored-exact`, `MAINLOAD READY intro=skipped state=3`, 30 monstres, 22 actifs et `MONSTERSTATE RESTORE rngCalls=0`. `ENGINESESSION RESUME-VISIBLE/READY`, `shapeData/mediaTexels=0`. ALIVE à **55 098, 60 638, 65 672, 70 826, 75 858 ms** : **`heap=179012 heap8=113768 largest8=86004` identiques**, malgré mouvements/portes/combats dans l'intervalle.
- **Gameplay après restauration** : MOVE `310→278→246`, STRAFE `246→245`, SELECT porte 160 (animation 4 frames), MOVE `245→213→181`, activation visible **22→24**. `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT` sprite7 `HP30→27 armor10→8 damageTotal=5`, puis `DAMAGECUE DONE`. Tir Pistol sprite7 `hp6→3 armor4→2 ammo38→37`; tir sprite6 `hp8→2 armor2→0 ammo37→36`, riposte sprite6 `HP27→25 armor8→6 damageTotal=4` ; dernier tir sprite6 `hp2→0` et `GIBFX` visible, `ammo36→35` ; `MONSTERACTIVESEQ COMPLETE` jusqu'au tour 9. Les effets sanguins s'exécutent sans consommer le RNG gameplay.

**Limites strictes** : aucun SAVE neuf, aucune mort ou reboot de firmware, aucun chemin fatal `DoomRPG_FreeAppData` réellement déclenché ; la fonction native de libération root est prouvée par **test hôte**, pas par une fatal cleanup matérielle. Un `[DAMAGECUE] TIMEOUT probe=2` survient après un COMMIT de riposte valide pendant une séquence de combat chargée : l'intention visuelle est abandonnée selon la politique bornée `combat=untouched sequencer=never-blocked`; ne pas l'étiqueter comme échec de combat ni comme `DONE`. Pas de garantie d'absence universelle de fuite : seulement la fenêtre `ALIVE` fournie. Pas de SHA imprimé par Serial ; attribution fondée sur le flash communiqué.

**Décision** : **PASS matériel ciblé** pour la frontière Canvas ABI 1→0 et les chemins START → INTRO → Entrance → EXIT → LOAD V11 → combat. Geler ce **SHA de code** ; commits ultérieurs de clôture **docs-only**. L'utilisateur autorise la poursuite d'un jalon *distinct* sur la même branche, sans transférer ce PASS au code suivant. Ne pas merger `main` par l'agent.

---

## PR #222 — Canvas constructeur natif, ABI 2→1 : PASS matériel, prêt pour revue (20 octobre 2026)

**Dernier code matériellement validé sur le classic CYD** : `adb075773c8698fd2cd6fc8a913e07aa00412c21`, firmware **normal `esp32-cyd`**, branche `agent/esp32-retire-canvas-state-abi`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222) basée sur `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`. [CI push code SUCCESS #39332204874](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332204874) et [CI PR code SUCCESS #39332212609](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39332212609) : host C/Python, builds normal/bringup/trace, audits ELF et retrait des TUs desktop. **RAM statique normal 49 536 B / flash 825 629 B**, contre 49 536 / 825 649 B sur le jalon 3→2 ; bringup **49 688 / 846 429 B**, trace **49 584 / 842 381 B**. Le SHA firmware n'est pas imprimé sur Serial ; lien au SHA fondé sur la version de branche flashée/testée par l'utilisateur. Les sections 3→2, 4→3 et #221 ci-dessous sont des preuves historiques de leurs SHAs, pas des évaluations de code postérieur.

**Frontière retirée** : `DoomCanvas_init` n'est plus un symbole lié pour ESP32. `EspNativeEngineRoot_initCanvas`, fonction `static` de `ESP32/src/engine_stubs.c`, conserve l'ordre `SDL_malloc` → `SDL_memset` → initialisation de `doomRpg`, `imgFont.imgBitmap=NULL`, `fontColor=0xffffffff`, `renderFloorCeilingTextures=true`. Corps normalisé par test hôte FNV **`b621a796`** (seuls nom du symbole et nombre d'exports dans le log changent). Constantes de layout 44 B et `_Static_assert` restent dans l'en-tête natif existant `engine_metrics.h`. Le bridge `esp_legacy_doomcanvas_bridge.c` conserve **un seul export de compatibilité Canvas : `DoomCanvas_free`** ; il garde également un raster texte natif privé, ce n'est pas encore un fichier entièrement retiré. Aucun nouveau TU, buffer persistant ou accès ZIP runtime ; `shapeData/mediaTexels` demeurent nuls.

**Preuves réelles fournies par Serial** :
- **Boot / allocation** ESP32-D0WD-V3 4 MB sans PSRAM : `[DOOMCANVASBRIDGE] INIT exports=1 ... bytes=44`, `[CORE] DoomCanvas used=60` (inclut overhead d'allocation), `[CORE] READY stages=5 allocatedObjects=4 heap used=2500`, `[LAYOUT] READY ... view=160x80@0,20` / 1 280 B tableaux Render. Menu FNV canonique **`0f2c9fc3`** ; `heap8=154860 largest8=110580` inchangés aux ALIVE 5/10/15 s.
- **START / intro / chargement natif** : `MAINSTART ... state=2 skipIntro=0 startupMap=1 shapeData=0x0 mediaTexels=0x0`, `PLAYERSTATE READY 52B`, intention audio STOP_ALL avant publication resource5039, première frame intro **`ade0195d`**, `heap8=129244 largest8=98292` stable durant l'intro, `INTROIN FINAL-CONTINUE` puis `INTRODISP READY recovered=34056`, pas de map load dans le disposer. `/intro.bsp` source CRC **`623f34e4`**, compact arena **14 095 B**, FNV **`c3882516`**, `NATIVEBOOT READY`, `ENGINESESSION FRESH-VISIBLE/READY`, `shapeData/mediaTexels=0x0`.
- **Gameplay neuf** : mouvements `904→872→840→839→838` avec 2 ramassages Armor Shard (`armor 0→4→8`), rotation sans tour, feedback HUD, `NATIVEFRAME BOUNDARY-INLINE` isolé connu (garde borné, pas d'échec). ALIVE `uptime=52664/57719/62721/72725 ms` : **`heap8=113768 largest8=86004`** constants.
- **EXIT / reprise V11 effective** : HUB SYS → EXIT confirmé, `saveWrite=no`, `RESIDENTRESET ... released=18008 ... empty=1` ; menu `0f2c9fc3` retrouvé ; `heap8=159704 largest8=110580`. MENU_MAIN LOAD page 2 → slot07, sauvegarde **V11 5 604 B** `result=valid` ; `NATIVESAVE LOAD ... world=...restored-exact` (ressources, script, lignes, entités, topologie, positions, activation, drops) ; `MAINLOAD READY intro=skipped state=3` ; `ENGINESESSION RESUME-VISIBLE/READY`, 30 monstres restaurés, 22 actifs, `rngCalls=0` durant RESTORE ; `shapeData/mediaTexels=0x0`. ALIVE `uptime=85973/90973/96487/101907/106908/112674 ms` : **`heap8=113768 largest8=86004`** constants.
- **Gameplay après LOAD et combat** : MOVE/STRAFE/ROTATE, arme changée, portes 152/160 ouvertes (152 ensuite refermée après tour et animation différée), activation des monstres **22→24** ; tir réel `sprite=7` `MONSTERCOMBAT COMMIT hp=6→3 armor=4→2 ammo=38→37`, sang `HITFX` et fermeture du tour ; riposte `MONSTERATKVIS COMPLETE` avant `MONSTERRETAL COMMIT hp joueur=30→27 armor=10→8 damageTotal=5` ; `DAMAGECUE DONE` et flash expiré, sans RNG modifié par le rendu. Ce log démontre une **attaque et une riposte réellement commitées** après reprise V11.
- **Limites** : ni SAVE d'un nouveau slot, ni mort, ni sortie après la reprise dans ces extraits ; pas de preuve générale d'absence de fuite ni comparaison exhaustive visuelle. Le `NATIVEFRAME BOUNDARY-INLINE` n'est pas une nouvelle régression. Aucun crash ni fail-closed non attendu observé dans le parcours transmis.

**Clôture / politique de merge** : le code **`adb075773c8698fd2cd6fc8a913e07aa00412c21` est gelé après PASS matériel**. Jusqu'à la fusion par l'utilisateur, **docs-only** (`PORTING_STATUS.md`, `DOCUMENTATION.md`, mise à jour description PR) et vérification CI. PR prête à être soumise à revue après CI documentaire verte, mais **ne jamais fusionner `main` par l'agent**. Le retrait du dernier export `DoomCanvas_free` est un jalon *futur* et n'appartient pas au code validé ici.

---

## PR #222 — retrait du startup Canvas, ABI 3→2 : PASS ciblé sur classic CYD (19 octobre 2026)

**Dernier SHA de code éprouvé par l'utilisateur sur le vrai classic CYD** : `5c76e7f73e019200c3296a5567891b21170093df`, branche `agent/esp32-retire-canvas-state-abi` ([PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222)), basée sur `main 8b89a46151c1645ae77493b27e4f6925df6d99d1`. [CI push #39330881971 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330881971), [CI PR #39330886161 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39330886161) avec tests hôtes, normal/bringup/trace et audits. **Normal RAM 49 536 B, Flash 825 649 B** (RAM inchangée, −4 B de flash contre le code 4→3 `ebba9c6`), bringup **49 688 / 846 457 B**, trace **49 584 / 842 401 B**. Le SHA firmware n'apparaît pas dans le Serial ; la corrélation est celle de la branche flashée/testée par l'utilisateur. Ce SHA est dorénavant la dernière preuve matérielle, les sections 4→3 et #221 ci-dessous restent historiques.

**Retrait native owner** : `DoomCanvas_startup` ne fait plus partie du lien/ABI CYD : `esp_legacy_doomcanvas_bridge.c` ne publie que `DoomCanvas_init/free` (3→2). La fonction interne `EspNativeEngineLayout_startupCanvas` du propriétaire existant `engine_stubs.c` conserve à sa place exacte `Render_setup`, `startupMap=1`, `skipIntro=false`, chargement `a.bmp`, logs de layout. Le test host fixe le corps complet normalisé FNV `9166e429` et refuse les appels à l'ancienne ABI ; FNV texte `b4296a8f`, blitter `4c4a9a93` inchangés. Aucun nouveau buffer, module, ZIP runtime ni mutation du monde.

**Témoins CYD fournis** :
- Boot ESP32-D0WD-V3 sans PSRAM : `INIT exports=2 nativeText=1 desktopTU=no bytes=44`, `Render=1532 Game=0 Canvas=44`, `[LAYOUT] Begin DoomCanvas_startup`, `[RENDERCORE] SETUP view=160x80@0,20 arrays=1280B`, `[DOOMCANVASBRIDGE] STARTUP ... startupMap=1`, `LAYOUT READY` avec `heap8 180632→174020` (allocation de police, comme auparavant). Menu FNV **`0f2c9fc3`**, `heap8=154860 largest8=110580`. Réglage luminosité **25 %** relu depuis la configuration SD après redémarrage : `NATIVECONFIG LOAD ... brightness=25`.
- START direct : `MAINSTART` FNV attendu `fec57f30`, `state=2→9`, intention audio `STOP_ALL seq=2` puis musique `PUBLISH seq=3 resource=5039` (numéros de séquence dépendants du parcours, ordre préservé) ; première frame intro **`ade0195d`**, intro active stable `heap8=129244 largest8=98292` sur les échantillons 10/15 secondes ; histoire jusqu'au `FINAL-CONTINUE`. `INTRODISP READY` restitue exactement **34 056 B**, sans vieux chargement ZIP.
- `/intro.bsp` Entrance CRC **`623f34e4`**, compact arena **14 095 B** FNV **`c3882516`** ; `NATIVEBOOT READY`, `ENGINESESSION FRESH-VISIBLE/READY`. Les deux pointeurs `shapeData=0x0 mediaTexels=0x0` restent nuls. Jeu neuf `heap8=113768 largest8=86004` à **25 819 ms**, déplacements `904→872→840`, dialogue event **88** natif `EV_DIALOG(8)` suivi des reprises `EV_NEXTSTATE(19)` puis `EV_CHANGESTATE(11)` ; `DIALOGCHAIN RESUME` et mutations natives sans erreur.
- SYS → EXIT confirmé `saveWrite=no`, `RESIDENTRESET released=18008 empty=1` et menu **`0f2c9fc3`** ; chargement effectif slot **07**, V11 **5 604 B**, `world=...restored-exact`, état `3` / `ST_PLAYING`, sans intro. Reprise de 30 monstres, 22 actifs ; positions/topologie/activation restaurées, `MONSTERSTATE RESTORE rngCalls=0`. Frame/HUD chargés, `shapeData/mediaTexels=0x0`, `heap8=113568 largest8=86004` identiques à 168356, 173359, 178572, 184091 ms.
- Gameplay repris : MOVE/STRAFE/weapon SELECT/porte puis activation de **24** monstres. Une attaque réelle `sprite=7` a produit `MONSTERATKVIS ARM→COMPLETE` puis `MONSTERRETAL COMMIT playerHP=30→27 armor=10→8 damageTotal=5`, feedback visuel deux pulses `DAMAGECUE DONE`. Tir Pistol contre le même sprite : `MONSTERCOMBAT ROLL hitLoops=0` puis `COMMIT ammo 38→37 hp=6→6`, monstre turn livré. Vérifie l'ordonnancement combat effectif **après chargement**, et non seulement l'initialisation.
- **Limites** : aucune mort ni cycle SAVEnouveau observé sur ce SHA, pas de preuve d'absence de fuite universelle ; aucun nouveau screenshot indépendant. Le rapport `[ALIVE] heap8=112624` durant dialogue reflète un propriétaire paresseux temporaire, pas une baisse permanente démontrée. Aucun crash ou fatal dans les extraits. La séquence `MONSTERRETAL` est bien un COMMIT réel.

**Clôture du jalon 3→2** : code `5c76e7f73e019200c3296a5567891b21170093df` gelé après PASS matériel ; commit documentaire seulement, puis prochain jalon code séparé sur **la même branche**, avec un nouveau SHA et sa propre CI + validation physique. Ne jamais qualifier le nouveau code de PASS avant Serial CYD, ni fusionner `main` automatiquement.

---

## PR #222 — retrait de l'ABI d'état Canvas : PASS ciblé sur classic CYD (19 octobre 2026)

**Dernier SHA de code éprouvé physiquement** : `ebba9c6586ecb8919937f8067442faac08e2a2f8`, branche `agent/esp32-retire-canvas-state-abi`, [PR #222](https://github.com/Kharn27/DoomRPG-RE/pull/222) issue de `main 8b89a46151c1645ae77493b27e4f6925df6d99d1` après fusion #221. Firmware **normal `esp32-cyd`** : [CI push #39328930441 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328930441) et [CI PR #39328938740 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39328938740), hôtes + 3 builds et audits. RAM statique normale **49 536 B** (identique #221), Flash **825 653 B** (**+8 B**), bringup **49 688 / 846 457 B**, trace **49 584 / 842 405 B**. Ce SHA remplace l'étiquette « dernier code matériellement testé » de #221 dans les sections plus anciennes ; leur preuve historique reste attachée à leurs propres SHAs. Le SHA firmware **n'est pas imprimé** par le journal Serial, l'association repose sur le flash de branche communiqué.

**Frontière supprimée** : le pont `esp_legacy_doomcanvas_bridge.c` ne publie désormais que `DoomCanvas_init/free/startup` (**Canvas exports 4→3**, `DoomCanvas_setState` retiré du build ESP32). La transition native `EspNativeMainMenu_transitionCanvasState` appartient à l'owner existant `native_main_menu_model.c`. Ses quatre appelants réels (activation MENU tactile, entrée modèle MENU, START → INTRO, LOAD → PLAYING) utilisent cette API ; les états hors MENU/INTRO/PLAYING restent rejetés. Le corps de transition + début d'intro est inchangé hors renommage, test hôte FNV source **`2f165f3f`** ; texte `b4296a8f`, blitter `4c4a9a93` inchangés. Pas de nouvelle TU source, pas de mémoire persistante, pas de conversion ZIP runtime, pas d'activation des états desktop hérités.

**Preuves matérielles sur ce code (extraits du 19 octobre)** :
- **Boot** classic ESP32-D0WD-V3, 4 MB, `PSRAM=0`; `[DOOMCANVASBRIDGE] INIT exports=3 nativeText=1 desktopTU=no bytes=44` ; `Render=1532 Game=0 Canvas=44` ; menu tactile état `0→2` / `ST_MENU`. Frame menu canonique **`0f2c9fc3`** ; `heap8=154860 largest8=110580` à 5 et 10 secondes.
- **HELP/OPTIONS** : Help parse 83 lignes, PAINT `0..7=5f22cf6b`, scroll `8..15=d0788359`, `16..23=9213df95`, `24..31=b0191189`, retour BACK canonique `0f2c9fc3`. Options `0acffb35`, luminosité persistée `100→25` via `NATIVECONFIG SAVE result=committed`, retour `OPTIONBACK FAST ... expected=0f2c9fc3 runtime=0f2c9fc3`. `shapeData/mediaTexels=0x0` sur Options et retour. Ne pas confondre le plateau temporaire `heap8=153436` observé pendant HELP avec une fuite après retour.
- **START → INTRO** : `MAINSTART` état `2→9` / `ST_INTRO`, séquence audio `STOP_ALL seq=6` puis `PUBLISH seq=7 resource=5039 flags=11` ; `INTROSTATE READY` (96 B), première frame `ade0195d`; taps/story/FINAL-CONTINUE puis disposer `INTRODISP READY ... recovered=34056` sans carte ZIP/legacy. Chargement Entrance `/intro.bsp` CRC `623f34e4`, compact arena **14 095 B** FNV **`c3882516`** ; `NATIVEBOOT READY`, `ENGINESESSION READY`, `shapeData=0x0 mediaTexels=0x0`.
- **Gameplay neuf + EXIT** : mouvements `904→872→840→839→838`, deux Armor Shards `armor 0→4→8`, porte 275 ouverte via quatre frames, tour SELECT_DOOR dispatché. Deux ALIVE gameplay `uptime=280112,285451` : **`heap8=113568 largest8=86004` identiques**. HUB SYS → EXIT confirmé, `saveWrite=no`, `RESIDENTRESET released=18008 empty=1`, menu FNV `0f2c9fc3`, `shapeData/mediaTexels=0x0`.
- **LOAD réel V11 + reprise** : après EXIT, MENU_MAIN LOAD → page 2 → slot07 armé/confirmé, fichier **5 604 B** `result=valid`, puis `NATIVESAVE LOAD ... version=11 map=1 pos=1440,608 angle=64 ... world=...restored-exact`. `MAINLOAD READY ... intro=skipped state=3` / `ST_PLAYING`, STOP_ALL audio `seq=8`. Restaurations de 30 monstres, dont **22 actifs**, position et topologie; `ENGINESESSION RESUME-VISIBLE`, `READY` ; MOVE/STRAFE et `MONSTERACTIVESEQ COMPLETE` réels, puis `AUTOMAP-OPEN`, mouvement en carte et `WORLD-COMPOSITOR` sans recouvrir la carte. ALIVE `uptime=316979,321983` : **`heap8=113568 largest8=86004` identiques**. Le journal établit l'avancement du séquenceur mais **pas** une attaque/dégât de monstre dans cet extrait.
- `[NATIVEFRAME] BOUNDARY-INLINE` isolé lors d'une rotation : récupération inline bornée déjà connue, sans `RETRY` fatal ni `CRASH` dans l'extrait. Pas de preuve générale d'absence de bug/fuite ni de test de mort dans ce nouvel extrait.

**Clôture** : PASS matériel **ciblé** sur les chemins concernés par l'ABI, confirmé par le log utilisateur (pas un SHA firmware Serial). Geler le code `ebba9c6586ecb8919937f8067442faac08e2a2f8` ; poursuivre uniquement par commits **docs-only** et CI documentaire, puis revue avant merge **humain**. `main` ne doit pas être fusionné par l'agent.

---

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

## PR #221 — régression post-review P1/P2 : PASS matériel CYD ciblé (19 octobre 2026)

**Dernier code réellement testé par l'utilisateur sur le classic CYD normal :** `813987e02b09c558364fba0d89b6ae4b62ca7656`, sur `agent/esp32-retire-desktop-canvas-text-abi` ([PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221)). Base GitHub `main 90cb0d054e9ec234690c27935e68a19cc805a464`, non modifiée. **CI du code** : [push #39251963619 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39251963619), [PR #39251973504 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39251973504) ; tests hôte, builds normaux/bringup/trace et audits compile/ELF. Statique normal RAM **49 520 B** (inchangée), Flash **823 197 B** ; bringup RAM/Flash **49 672 / 843 925 B** ; trace **49 568 / 839 857 B**.

### Deux findings Codex fondés, corrigés, threads GitHub résolus

- **P1 ([commentaire 4313645128](https://github.com/Kharn27/DoomRPG-RE/pull/221#discussion_r4313645128)) — death sans arme** : `EspNativeGameplayPlayerState_enterDeath()` transforme réellement `HP=0, weapon=0, weapons=0` avant les frames FALL. `EspNativeGameplayHud_snapshotLive()` accepte **uniquement** cet état sans arme canonique avec `weaponsPresent=0`, de sorte que la couche arme 1re personne est sautée par le renderer natif sans faire échouer `renderTurn`. `weapons=0` avec HP positif et les armes non possédées restent fail-closed ; ne jamais donner une arme fantôme à un joueur mort. Test hôte C du vrai snapshot répété sur plusieurs frames, modèle retained / PlayerState non mutés.
- **P2 ([commentaire 4313645176](https://github.com/Kharn27/DoomRPG-RE/pull/221#discussion_r4313645176)) — feedback bouton WEAPON_MENU** : `drawActionGlyph()` fournit désormais un glyphe vectoriel **W** jaune pour la zone HUD x100..159/y100..119. Test hôte C avec **vrai compositor de feedback**, framebuffer 160×120, journal d'éditions borné, durée 120 ms et **restauration exacte RGB565/FNV**. Pas d'allocation ni nouvelle mémoire permanente. Les deux fils de review ont reçu une réponse et ont été résolus sur GitHub.

### Témoins matériels réels fournis après les corrections

1. **Axe → Fire Ext** : tap `WEAPON_MENU zone=13 logical=139,111` puis `HUB-OPEN seq=21 page=weapons source=hud-ammo-compass` ; `HUBWGRID equipped=0 selected=0`. Tap `SELECT zone=5 logical=58,46` : deux `[GAMEPLAYHUD] REPAINT health=27/34 armor=8/23 weapon=1 ammo=12 angle=128`, `[HUB] CLOSE n=3 weapon=0->1 ... hudRepaint=yes hudBottom=3ec7786a expectedBottom=3ec7786a exactBottom=yes`, `[HUBWEAPON] GRID-SELECT-CLOSE target=1`, `[RESIDENTGAMEPLAY] HUB-CLOSE seq=22 turnAdvance=no`.
2. **Fire Ext → Shotgun après combat** : nouveau tap `WEAPON_MENU zone=13 logical=138,109` ; `HUBWGRID equipped=1 selected=1` ; `HUB-OPEN seq=25`. `SELECT logical=139,47` → deux `REPAINT health=25/34 armor=6/23 weapon=3 ammo=20 angle=128`, `HUB CLOSE n=4 weapon=1->3 hudRepaint=yes hudBottom=e6ba2d3c expectedBottom=e6ba2d3c exactBottom=yes`, `GRID-SELECT-CLOSE target=3`, `HUB-CLOSE seq=26 turnAdvance=no`. Aucune tentative `REBASE-FAILED` ou `GRID-CLOSE-ROLLBACK` dans l'extrait.
3. **Mort réelle, correctif P1 éprouvé** : `PASS_TURN seq=32`, monstre `sprite=7` inflige un coup létal `playerHP=5->0 lethal=deferred-player-death`, puis `[GAMEPLAYHUD] REPAINT health=0/34 armor=0/23 weapon=0 ammo=12 angle=64`. `[PLAYERDEATH] ARM seq=11 tile=149 playerFNV=b56537cc->71a6dde8 hp=0 weapons=000f->0000 weapon=3->0 ... viewZ=36 ... menu=deferred`, `[MONSTERRETAL] LETHAL-COMMIT ... deathOwner=armed`. `[PLAYERDEATH] PHASE seq=11 elapsedMs=836 fall=complete viewZ=6 fade=begin`, puis `[PLAYERDEATH] READY seq=11 tile=149 elapsedMs=3001 phase=death-menu-ready viewZ=6 fade=0 frames=50 input=death-menu load=available` ; le slot 01 est reconnu `[NATIVESAVE] READABLE-SPATIAL ... bytes=5604 ... result=valid`. **Le chemin létal→armement→chute achevée→fondu→menu fonctionne sur le vrai CYD** ; aucune coupure du service de mort dans le log reçu. Les frames individuelles FALL (niveau de log `DRPG_LOGD`) ne sont pas imprimées ici ; `frames=50` est le compteur de séquence, pas une preuve isolée de chaque frame.
4. **Routage et feedback P2** : `QUEUE action=WEAPON_MENU` puis ouverture directe du HUB à deux reprises, sans `[TOUCHFEEDBACK] SKIP` dans l'extrait sur le dernier code (contrairement au code avant fix). Cela valide l'admission du feedback et du geste ; le Serial normal ne montre ni `[TOUCHFEEDBACK] FLASH` (niveau de log) ni capture du glyphe jaune, dont la réalisation/restauration pixel-exacte est prouvée par test C, **pas par un screenshot matériel**.
5. **Mémoire sur cette session** : `[ALIVE]` de **207 285 ms** à **257 871 ms**, y compris combats, deux HUB et mort/menu : `heap=179028 heap8=113784 largest8=86004` sans variation sur les **50,586 s observées**. Tous les services SD/PAK/VIDEO/CORE/LAYOUT/PRERENDER/RENDER/MAPPINGS/MENU sont `ready`. Pas de preuve d'absence universelle de fuite ; seulement cette fenêtre matériellement mesurée.

**Limites** : le code ne journalise pas son propre SHA firmware ; l'association au commit repose sur le flash déclaré. Pas de capture pixel du glyphe, de tests de cas grisé/BACK/sélection de la même arme ni de reprise de sauvegarde depuis le menu de mort dans cet extrait. Les invariants `shapeData/mediaTexels == NULL` sont protégés par les contrats de rendu/audits ; pas de ligne d'impression explicite fournie dans ce segment. Les preuves précédentes Canvas et sélections Pistol→Shotgun→Axe restent attachées respectivement aux SHAs `f9d8061` et `0482f13`, pas transférées artificiellement.

**Clôture** : corrections P1/P2 de `813987e` désormais **PASS matériel ciblé**. Après ce PASS, uniquement **documentation**, CI du commit documentaire, puis PR `Ready for review` si verte ; aucun merge de `main` sans ordre de l'utilisateur.

---

## PR #221 — jalon B : navigation armes via HUD, PASS CYD ciblé (19 octobre 2026)

**Branche** : `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221), base `main 90cb0d054e9ec234690c27935e68a19cc805a464`. **Dernier commit de code testé sur CYD** : `0482f13c2f62b9fc79e650a0b80bfc9695d55bd4`. [CI push SUCCESS #39246653544](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39246653544), [CI PR SUCCESS #39246661282](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39246661282) : tests hôte (dont le vrai helper C de snapshot HUD live Pistol→Shotgun), normal/bringup/trace, audits compilés/ELF. **Statique normal** RAM **49 520 B**, Flash **823 037 B** ; bringup **49 672 / 843 769 B** ; trace **49 568 / 839 693 B**.

### Contrat natif livré

- Tap HUD munitions/boussole **x100..159/y100..119** en pixels logiques 160×120 (zone 13, action `WEAPON_MENU`), quatre petits repères ambre. Accès direct à la **grille native 4×3 de douze armes** ; mêmes ressources du PAK, scratch statique borné 2 690 B, aucune nouvelle copie de sprites map-wide. La grille démarre sur l'arme courante ; les armes non possédées sont grises et refusées. Les trois familiers 9–11 occupent les trois cases originales, leurs icônes sont absentes du corpus source ; ne pas inventer d'assets.
- Le HUB classique ne comporte désormais que **INV / STAT / SYS** ; WPN a disparu des trois onglets et de leur cycle. La grille d'armes autonome possède une carte BACK. Choisir une arme possédée, y compris déjà équipée, ferme immédiatement le menu. Pas d'avance de tour, d'appel au moteur desktop ni de mutation world/entity.
- **Incident matériel réellement observé sur le code antérieur `45a549a5`** : sélection valide `weapon=2→3`, mais le double rendu de restauration divergeait (`[HUBHUD] REBASE-FAILED firstBottom=4ad75e77 secondBottom=f1d77c03`), fermeture `NOT_READY` puis `GRID-CLOSE-ROLLBACK`. La sélection joueur était annulée ; ne jamais étiqueter ce code intermédiaire PASS.
- **Correctif de cause racine** : `EspNativeGameplayHud_snapshotLive` dérive sur la pile l'état d'affichage à partir du `EspNativeGameplayPlayerState` courant, en reprenant HP/armure, arme, type/quantité de munitions via la table existante `EspNativeGameplayWeaponControl`, et angle de vue actuel ; aucune mutation du HUD immutable conservé à l'entrée. Le HUD se reconstruit une seule fois par peinture complète, sans deuxième overlay boussole potentiellement non idempotent. Le rendu de l'arme en vue subjective consulte le même instantané actuel, pas l'arme chargée historiquement. L'exigence **deux peintures avec FNV de bas de HUD strictement égaux reste active**, fail-closed si divergence, rollback sur échec ; aucun simple assouplissement de comparaison.

### Témoins CYD du code final `0482f13`

**Deux sélections réellement exécutées sur firmware normal**, même session, et pas seulement des tests hôte :

1. Tap `WEAPON_MENU zone=13 logical=130,110` → `HUB-OPEN page=weapons source=hud-ammo-compass`, grille `equipped=2 selected=2`. Tap `SELECT logical=145,44` : deux `[GAMEPLAYHUD] REPAINT health=39/39 armor=26/26 weapon=3 ammo=22 angle=128`. `[HUB] CLOSE n=1 weapon=2->3 playerFNV=d17395e1->f5760d24 exact=yes hudRepaint=yes hudBottom=f1d77c03 expectedBottom=f1d77c03 exactBottom=yes` ; `[HUBWEAPON] GRID-SELECT-CLOSE target=3`, `[RESIDENTGAMEPLAY] HUB-CLOSE seq=2 ... turnAdvance=no`.
2. Réouverture `WEAPON_MENU zone=13 logical=133,108` : grille `equipped=3 selected=3` confirmant persistance de Shotgun. Tap `SELECT logical=20,41` : deux `REPAINT ... weapon=0 ammo=14 angle=128` ; `[HUB] CLOSE n=2 weapon=3->0 playerFNV=f5760d24->856ea10f exact=yes hudRepaint=yes hudBottom=966e71ad expectedBottom=966e71ad exactBottom=yes` ; `GRID-SELECT-CLOSE target=0`, `HUB-CLOSE seq=4 ... turnAdvance=no`. `ammo=14` est le compteur interne rapporté au repaint pour l'arme 0 ; ce champ ne prouve pas à lui seul la typographie visible.
3. `[ALIVE]` aux **80 261, 85 262, 90 361 et 95 362 ms** : `heap=179028`, `heap8=113784`, `largest8=86004` constants sur les ~15 s observées ; SD/PAK/VIDEO/CORE/LAYOUT/PRERENDER/RENDER/MAPPINGS/MENU tous `ready`. Aucun `REBASE-FAILED`, `GRID-CLOSE-ROLLBACK` ni `HUB-RECOVER` dans cette séquence.
4. `[TOUCHFEEDBACK] SKIP ... overlay-unavailable inputQueued=yes fatal=no` survient sur les deux taps du HUD : **l'overlay visuel de feedback n'est pas disponible**, mais le routage et l'ouverture fonctionnent ; non bloquant pour la fonctionnalité validée. `exactHud=topbar-pending` pendant CLOSE est attendu : le bas du HUD est exact et la barre haute est recomposée avec le redraw monde.

**Portée exacte du PASS** : routage HUD→grille, état de sélection Pistol→Shotgun→Axe, réouverture après première sélection, fermeture instantanée, réconciliation pixel-exacte du bas HUD, absence de tour et stabilité RAM observée. Le log ne contient ni screenshot/témoin explicite du sprite d'arme en vue subjective, ni test de sélection d'une case grise, BACK, sélection de la même arme, cycle INV/STAT/SYS, combat/SAVE/LOAD/EXIT ou assertion `shapeData/mediaTexels` à ce nouveau SHA ; ces routes bénéficient des tests/contrats de code mais **ne sont pas proclamées matériellement retestées ici**. Le firmware n'imprime pas de SHA embarqué ; son association au commit est celle du flash déclaré. La preuve du jalon A Canvas reste attachée au SHA `f9d8061` antérieur et n'est pas réinventée.

**Clôture historique avant reviews** : `0482f13` était le dernier code approuvé **à cette étape**. Les deux corrections de review et leurs nouveaux tests matériels sont documentés dans la première section ; ne plus traiter cette ancienne clôture comme le HEAD final.

---

## PR #221 — retrait de l'ABI texte Canvas desktop : PASS CYD ciblé (19 octobre 2026)

**Base `main` réelle** : `90cb0d054e9ec234690c27935e68a19cc805a464` (merge #220).
**Branche** : `agent/esp32-retire-desktop-canvas-text-abi`, [PR #221](https://github.com/Kharn27/DoomRPG-RE/pull/221).
**Dernier SHA de code testé sur CYD** : `f9d8061fd342e77d4c83271075c077a470b0207a` ; [CI push SUCCESS #39181089435](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181089435) et [CI PR SUCCESS #39181183706](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39181183706).
**Jalon A clos sur le code cité** : `DoomCanvas_drawString1(char*)` est retiré de la surface ESP32 (Canvas **5 → 4 exports** : init/free/setState/startup). `EspNativeCanvas_drawText(const char*)` conserve le corps raster exact (FNV `b4296a8f`) et le blitter glyphes privé inchangé (FNV `4c4a9a93`). Les casts de chaînes constantes du menu disparaissent ; l'en-tête desktop garde son API hors ESP32. La CI rejette le symbole legacy et vérifie les trois builds (normal/bringup/trace) et audits ELF. RAM statique normal **49 520 B**, Flash **822 329 B** (−28 B par rapport au #220 en CI) ; diagnostics bringup **49 672 / 843 113 B**, trace **49 568 / 839 061 B**.

**Témoins matériels réels fournis par l'utilisateur**, firmware normal déclaré sur la branche :
- Help/About : **83 lignes**, FNV des offsets `0/8/16/24/32` = `5f22cf6b/d0788359/9213df95/b0191189/4c944ee5`; page 40 `943f0b77` puis retours 32 et 24 aux mêmes FNV ; BACK vers menu `0f2c9fc3`.
- Options : framebuffer `0acffb35` ; presets luminosité **75 → 100 → 25 → 100** sauvegardés nativement dans `/DoomRPG-ESP32.cfg`, BACK enfant et BACK parent ; retour exact au menu `0f2c9fc3`. `shapeData=0 mediaTexels=0` aux frontières.
- START : intro packed PAK, FNV première image `ade0195d`, progression complète de sept taps ; `INTRODISP` récupère **34 056 B** ; `/intro.bsp` CRC `623f34e4`, arena **14 095 B** FNV `c3882516`, `ENGINESESSION READY`, invariants `shapeData=0 mediaTexels=0`.
- Deux `[ALIVE]` en jeu aux uptimes **38 669 ms** et **43 714 ms** : `heap8=113584`, `largest8=86004`, stables sur cette fenêtre de ~5 s. Le log fourni commence au menu (pas d'en-tête boot), donc `exports=4` est prouvé côté code/CI, **pas indépendamment imprimé par le CYD** ; aucun SHA firmware embarqué.

**Limites** : PASS de navigation/texte/startup uniquement ; pas de LOAD, SAVE, combat, EXIT ou parcours multi-cartes à ce SHA. Les tests hôte et CI ne sont pas des mesures de pixels matérielles exhaustives. **Ce PASS ne valide aucun changement de code ultérieur** : le jalon UI armes dispose désormais de son propre PASS distinct, documenté en tête de ce fichier. Ne pas merger sans demande explicite.

---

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

## PR #219 — désengagement desktop C/Game/Canvas : état courant (18 octobre 2026)

**Branche** : `agent/esp32-retire-generated-doomrpg-oracle`, [PR #219](https://github.com/Kharn27/DoomRPG-RE/pull/219).
**Base main** : `6390a6d42e50a058a05ebc0f4483cb02894f065f`.
**Dernier SHA de code** : `a59554ed524502d02dbab69149777a94050b0a26`,
[CI SUCCESS #39162920720](https://github.com/Kharn27/DoomRPG-RE/actions/runs/39162920720)
(**55 étapes**, tests host, builds normal/bringup/trace et audits ELF).
Les commits ultérieurs de clôture sont **documentation uniquement**.
Les témoins, FNV et métriques historiques des lots A-D sont préservés dans
[le journal #219 archivé](archive/PR219_DESKTOP_RETIREMENT_MILESTONES.md).

### Frontière de production actuellement retenue

- **21 unités C desktop exclues** ; aucune génération ni compilation de
  `DoomRPG.c` desktop. Le seul source adapté généré au build reste
  `esp32_sdl.cpp`, shim SDL packed indexed 1/4/8 bpp ; backing store natif
  **`/DoomRPG-ESP32.pak`**, et **aucun accès ZIP runtime**.
- **Game** : pas de `Game_t` alloué, ni de fournisseur/export `Game_init`,
  `Game_activate` ou `Game_unloadMapData`. Le champ `doomRpg->game`
  est encore présent pour compatibilité de layout, mais doit rester
  **NULL** sur les chemins boot/intro/maps/session/teardown. Métrique
  `Game=0` ; le journal de teardown confirme le reset des vrais owners.
- **Canvas** : cinq ABI externes seulement :
  `DoomCanvas_init`, `DoomCanvas_free`,
  `DoomCanvas_drawString1`, `DoomCanvas_setState`,
  `DoomCanvas_startup`. L'ancien
  `DoomCanvas_drawImageSpecial` est maintenant un blitter glyphes
  privé `static EspDoomCanvas_drawImageSpecial`, **corps inchangé**
  (FNV source `4c4a9a93`) ; la CI interdit l'ancien symbole ELF.
- **Diagnostics et const** : le boot annonce désormais
  `[DOOMCANVASBRIDGE] INIT exports=5` dans le source.
  Le libellé intro `Loading...` utilise un buffer local `char[]`
  pour respecter la signature `DoomCanvas_drawString1(char*)`.
  Trois warnings du même type subsistent historiquement sur les
  littéraux `BACK`, `UP`, `DOWN` dans
  `native_main_menu_actions.c` ; **ils ne bloquent pas** la CI et ne
  doivent pas être dissimulés par un cast. Prochain cleanup à traiter
  par API de texte const-correcte, dans un jalon distinct.
- **Taille CI dernier SHA code (normal)** : RAM statique **49 488 B**,
  Flash **820 997 B** ; bringup **49 640 / 841 617 B**, trace
  **49 536 / 837 613 B**. Aucune preuve d'identité ELF bit-à-bit
  n'est revendiquée, ni égalité obligatoire avec les jauges locales
  PlatformIO d'un autre environnement.

### Témoins matériels et limites, normal esp32-cyd

**PASS matériel des lots A–D**, puis **acceptation CYD ciblée du dernier
lot E** d'après les logs transmis par l'utilisateur le 18 octobre 2026.
Le dernier extrait **ne fournit pas l'en-tête boot**, donc ne prouve pas
directement la nouvelle ligne `exports=5` ; en revanche, la CI compile
le nouveau code et son test source confirme la chaîne.

- **MENU_MAIN et texte** : Help/About parse **83 lignes**, pages
  `0→8→16→24→32`, avec FNV `5f22cf6b`,
  `d0788359`, `9213df95`, `b0191189`, `4c944ee5`.
  BACK rétablit exactement le dashboard FNV **`0f2c9fc3`**.
- **Options** : modèle et panneau FNV **`0acffb35`**, bouton BACK
  fonctionnel, nouveau retour au dashboard `0f2c9fc3` ;
  brightness 75 % dans les anciens logs boot de la branche.
- **START / intro** : le nettoyage menu libère **8 440 B**,
  première image FNV **`ade0195d`**, texte de l'intro achevé puis
  navigation validée (six touches dans cet extrait : premier texte
  terminé naturellement, pas par tap). `[INTRODISP] READY`
  libère **34 056 B** (`heap8=129292→163348`) avec ressources
  relâchées exactement, sans moteur ZIP/desktop.
- **Entrance** : `/intro.bsp`, CRC **`623f34e4`**, arena
  **14 095 B** / FNV `c3882516`, `FIRST_FRAME`,
  `FRESH-VISIBLE`, `RESIDENTGAMEPLAY READY`, monstres
  natifs initialisés.
- **RAM stable dans les deux [ALIVE] finaux** (uptime ~211 s et
  ~216 s) : `heap8=113816`, `largest8=86004`,
  `shapeData=0x0`, `mediaTexels=0x0`.
  Le jeu a tourné normalement pendant l'observation.
- **Non exercés dans le dernier extrait E** : LOAD checkpoint,
  combat, retour EXIT, nouvelle sauvegarde, corruption SD,
  audio audible, autres cartes ; **ces scénarios ont des
  témoins distincts sur les lots antérieurs**, pas sur ce
  dernier code. Le log ne fournit pas de SHA firmware imprimé :
  on associe le PASS au flash déclaré de la branche,
  pas à un fingerprint binaire indépendant.

**Bilan de clôture** : lot E validé matériellement **sur les chemins
de texte/intro/Entrance observés** ; le firmware possède désormais
**Game=0** et **Canvas ABI=5**. Les invariants mémoire et
l'architecture native PAK sont tenus sur ce périmètre.
PR #219 préparée pour revue/merge **par l'utilisateur seulement**,
sans modification de code après le SHA validé.

---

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

## PR #217 — correctif de code review P2, écran Options (16 octobre 2026)

**Correctif post-clôture demandé par la review GitHub** :
`e4d0d03844ebfbd431318b8b1e0c9f2936c5d961`
(2 commits de code/test après le HEAD documentaire `909e7e37`).
Le reviewer a identifié une vraie régression : dans
`native_main_menu_options_action.c`, `paintOptionsBounded()`
centrait toujours le logo 102×120 sur x=29 alors que
`MENU_MAIN` le pose en x=0 et que le rail droit débute x=102.
Les 29 pixels de droite du logo pouvaient être écrasés et
une bande noire apparaissait à gauche. Options partage
désormais **exactement** la position du MENU_MAIN via
`DOOMRPG_ESP32_MAIN_MENU_DASH_LOGO_X`. Le test
`native_ui_doom_polish_host.py` compare les quatre paramètres
`logoDst` des deux renderers et interdit le recentrage.
Les actions, hitboxes, PAK, RAM, gameplay et RNG sont inchangés.

**Validations** : la CI de `7c866696` et celle de la clôture
documentaire `909e7e37` étaient SUCCESS (51 étapes chacune).
Le code review-fix **n'a pas encore été flashé et photographié
sur le CYD** : n'attribuer aucune validation matérielle nouvelle
au SHA `e4d0d038`. La revue/CI du nouveau SHA sont distinctes.
Le présent correctif *déplace* la dernière frontière de code ;
la clôture docs-only ci-dessous doit être lue comme le checkpoint
historique précédant cette review. Le merge de `main` reste
exclusivement à l'utilisateur.

---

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

## PR #216 — racine DoomRPG C native et retour d'impact coopératif : CI PASS, acceptation CYD ciblée (16 octobre 2026)

**Base GitHub réelle** : `main 0ca15d756c2c6a64a5b4bc6b3e2b0ec89d83b7bd` ;
branche `agent/esp32-own-config-keybinds`, [PR #216](https://github.com/Kharn27/DoomRPG-RE/pull/216).
**Dernier commit de code effectivement chargé et joué sur le classic CYD normal
`esp32-cyd` : `3361cdd1d4208f69c9d9eb12c41207b9016f1ac4`.**
Ce nouveau témoignage complète le lot Config (déjà clôturé ci-dessous).
La racine process native est validée pour le boot/reprise et ce parcours de combat
sur la vraie carte ; il ne contient **pas** de test d'EXIT jusqu'au menu,
de lecture positive de `Config`, ni de cycle nouveau SAVE→LOAD avec le firmware
présent. Ne pas attribuer ces preuves absentes à ce SHA.

**Ownership natif / retraite desktop :** `engine_stubs.c` détient désormais
`doomRpg`, `DoomRPG_freeMemory`, `DoomRPG_FreeAppData` et
`DoomRPG_Error`. L'outillage peut encore *générer* une copie C pour
vérification, mais elle n'est compilée ni liée dans aucun des trois profils :
`DoomRPG.c`, `Game.c`, `Render.c` et `DoomCanvas.c` desktop
sont tous exclus du firmware. Le test hôte de cleanup exerce
4 096 configurations et les gardes compiledb/ELF vérifient la propriété
native/process et l'absence de définitions en double. Cela ne retire
pas tous les adaptateurs historiques ni tous les comportements legacy.

**Symptôme et résolution des retours de dégâts :** sur l'Imp/monstre distant
`sprite=157 subtype=0`, le rectangle rouge apparaissait trop tôt, puis la
bande directionnelle clignotait tardivement. La première impulsion tenait
**784 ms** au lieu de 85 ms nominaux en présence d'un long traitement
synchrone. L'owner de feedback mesure maintenant les temps physiques
`onMs/gapMs`. Le `DAMAGE` non létal groupe le texte, le contour 2 px et
la première impulsion dans **une même présentation physique après COMMIT**,
avec début de lease mesuré au présent. Les ripostes létales et dommages
pièges/tonneaux conservent leurs chemins distincts ; échec de présent,
FIFO pleine, barrières tactiles/PAK, timeout et restauration bornée restent
testés. Aucun changement au calcul de dégâts/RNG/SAVE.

**Frontière d'animation native :** la pose finale immobile doit être
**présentée avec succès** avant le COMMIT, mais elle ne bloque plus 500 ms
de plus. `MONSTERATKVIS STEP phase=final-idle phaseMs=0`, puis
`COMPLETE finalIdleHoldMs=0` et `MONSTERRETAL COMMIT`. Pour les trois
tirs, les intervalles intermédiaires sont conservés ; le dernier projectile
204 doit être effacé physiquement, avec retry en cas d'échec, avant
résolution. Touch snapshot et RNG guard restent fail-closed.

**Séquenceur coopératif :** `EspNativeGameplayMonsterActiveSequence_service`
conserve préfixe d'activation, ordinal, compteur privé et pause sur probe
de riposte ; il traite au plus **un membre vivant complet par appel** puis
rend la main au service UI. La mutation d'un membre n'est jamais interrompue.
`EspNativeGameplayMonsterActiveSequence_isBusy()` ferme le toucher et
l'admission d'inputs en attente jusqu'à fin du tour. Pas de délai ajouté,
de nouvelle tâche FreeRTOS ou allocation. Les tests hôtes de budget
sont des tests de contrat/politique ; ils ne prouvent pas à eux seuls
l'ordonnancement réel. Le vrai CYD atteste néanmoins
`DAMAGECUE ON` **avant** `MONSTERACTIVESEQ COMPLETE` pour
`SELECT_DOOR` et `PASS_TURN`, contrairement à l'ancien blocage.

**Témoignage matériel utilisateur sur le code `3361cdd1` :**
boot gameplay et cache prêts, porte `line=396` ouverte par événement 22,
dix monstres actifs, sprite 157 armé et riposte réelle :
probe 1 `HP 30→26`, armure `20→17`, RNG
`2c65f990→1ceab6c3`, texte `7 damage!` ; probe 2
`HP 26→22`, armure `17→15`, texte `6 damage!`,
`rngRollback=yes` en préflight, `playerExact=yes`,
`rngExact=yes` lors de l'animation. Les `[ALIVE]` maintiennent
`heap8=112320`, `largest8=86004` avant/après, sans incident de
collision, RNG ou de présentation signalé. Retour visuel utilisateur :
« C'est vraiment pas mal là », **acceptation ciblée de l'amélioration**,
pas preuve d'une animation parfaitement régulière.

**Anomalie résiduelle ouverte — NE PAS masquer :** sous cette charge
coopérative, deux `[DAMAGECUE] DONE` donnent
`onMs=272/120 gapMs=281 delayed=yes` et
`onMs=321/120 gapMs=237 delayed=yes`, pour un nominal
`85/85` et `gap=45`. Les flashs expirent physiquement à
`675` et `681 ms` pour `targetMs=500` ; ce n'est ni
`delayed=no`, ni une stabilité de cadence validée. La
préemption cooperative entre **membres** n'offre pas de deadline UI
lorsqu'un membre, un rendu ou une présentation bloque la boucle ;
résoudre ce point dans un **jalon séparé de scheduling/presentation**,
sans toucher gratuitement à la parité RNG, aux tours ou aux visuels
déjà validés. Les tables `monsterPhaseMs` (200–500 ms),
cadences intermédiaires des trois tirs, lancement projectile 150 ms
et étapes 65 ms restent à auditer par famille, pas à remplacer par zéro.

**CI sur SHA code exact :**
[push 38822809348 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822809348),
[PR 38822814390 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38822814390).
Tests de vrai compositeur `damage_cue_timing_host.c`,
machine d'états réelle `monster_attack_visual_timeline_host.c`,
contrat budget `monster_active_sequence_budget_host.c`,
config/root/clock/RNG et audits ELF ; build
**normal RAM statique 50 984 B / Flash 809 997 B**,
trace **51 032/826 605 B**, bringup **51 136/830 649 B**.
Ces chiffres statiques ne sont pas le heap mesuré sur le CYD.

**Décision de clôture :** ce lot fonctionnel est accepté par l'utilisateur
pour revue/merge **avec latence d'overlay connue et documentée**, non
comme correction exhaustive des timings. Les commits après ce témoin
matériel doivent être exclusivement **docs-only** ; nouvelle correction
du scheduler/timing, et éventuellement vérification dédiée d'EXIT/LOAD,
sur branche/milestone séparé avec nouveau PASS physique. Ne jamais merger
`main` automatiquement.

---


## PR #216 — Config key bindings natifs, CI + CYD PASS de non-régression (15 octobre 2026)

Base réelle : `main 0ca15d756c2c6a64a5b4bc6b3e2b0ec89d83b7bd`.
Branche `agent/esp32-own-config-keybinds` ; **code firmware matériel
testé `8436de9caa83c8b3efd1d3d39fbc340c5293c89f`** ;
commit `7f943508395b375514889c7895072dcd86df12de`
corrige **uniquement le garde CI ELF** (tentative COMMON de GCC Xtensa
dans l'objet → BSS finale), sans modifier le firmware.
[PR #216](https://github.com/Kharn27/DoomRPG-RE/pull/216).

Trois variables à vie process `keyMapping[12]`, `keyMappingTemp[12]`
et `keyMappingDefault[12]` (3 × 528 B) ainsi que
`DoomRPG_setDefaultBinds` sont sorties du `DoomRPG.c` généré.
L'owner permanent existant `esp_legacy_config_mappings_startup.c`
garde le tableau et le corps de reset **strictement identiques**
au legacy. Le générateur pinne les CRC `640ab977` (table) et
`5c83b22a` (fonction), vérifie corps/valeurs et retire leurs
définitions du généré. Aucun nouveau TU de production, aucune
nouvelle allocation, aucun changement de format de sauvegarde,
RNG, input tactile, world ou render.

**CI hôte + 3 profils PASS** :
[push #38747810890](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38747810890)
et [PR #38747821709](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38747821709).
Test compilé : 8 192 séquences de mutation/configuration et reset,
copie des 2 jeux de binds, parité différentielle et 1 584 B de
storage, pas la lecture d'un fichier `Config` réel.
Audit compiledb/ELF trois profils : deux tableaux BSS et un
tableau DATA, une fonction reset, toutes dans l'owner natif ;
zéro doublon/résidu généré. RAM statique/Flash :
normal **50 976/809 517 B**, bringup **51 120/829 997 B**,
trace **51 016/825 953 B**, égales aux budgets du précédent
jalon. Ce n'est pas une mesure de RAM dynamique CYD.

**CYD normal — PASS matériel ciblé de non-régression sur les
logs utilisateur** : boot `[CONFIGMAP] READY`, menu
`frame=522dc605`, `Config file present=no` puis
`loadConfig: (unable to open file)` attendu. Depuis HUB,
LOAD slot07 V11 /intro.bsp : CRC `623f34e4`,
arena `c3882516`, 30 monstres `8acca67c`,
topologie `ebca87dd`, positions `24bbd504`,
activation `6698ed80` (22 actifs), RNG au restore = 0.
Mouvements axiaux + strafe + rotation, porte160
ouverte puis fermée après le tour, activation des sprites
6/7, attaque/riposte, `rngRollback=yes` et
`rngExact=yes`, effets sang/gib, ramassage d'Armor Shard,
changement d'armes ; aucun échec nouveau remonté.
EXIT par double sélection, `saveWrite=no`,
`[RESIDENTRESET] released=18008 empty=1`, retour au menu
`522dc605`. `shapeData=mediaTexels=0x0` au retour.
Snapshots ALIVE gameplay `heap8=112328 largest8=86004`
stables, puis retour menu `158264/110580`.
Ces logs prouvent les frames `presented=1`, **pas**
une validation visuelle exhaustive de tous les pixels.

**Limites** : `Config` absent sur la SD ; pas de validation
matérielle de la lecture positive des binds configurés.
La parité des defaults/reset est logicielle.
Ce PASS valide le **premier lot de code**, pas les prochains
commits firmware sur la même branche. La clôture présente est
**docs-only après hardware PASS** ; toute nouvelle frontière
de code nécessite une **nouvelle validation CYD**. Pas de merge
automatique.


## Décorations murales visibles en oblique — CI + CYD PASS (15 octobre 2026)

Après le PASS `BOUNDARY-INLINE` (code `a71ed3c4`), l'utilisateur
a signalé une **régression visuelle restante** dans la dernière
pièce d'Entrance : des motifs sur un mur rouge disparaissaient selon
l'angle d'observation et réapparaissaient de face. Ce symptôme a
bloqué la PR #215 et conduit à un second correctif distinct,
**code firmware matériel testé `a088b485f3891d515537ae2961a27e0d0a40e5eb`**.

Comparaison avec le vrai `src/Render.c` : les sprites marqués
`0x00800000` sont décalés visuellement d'une unité devant leur
mur suivant les flags directionnels (N/S/E/O). Le renderer native
négligeait ce décalage et utilisait un tri de profondeur générique ;
la priorité legacy des sprites muraux (`INT32_MAX`) et le cas
spécial des IDs 184..190 (`sortZ=0`) manquaient.
`ESP32/include/esp_native_sprite_visual_legacy.h` contient ces
règles de projection en fonctions pures ; le code natif les emploie
pour le tri, le placement à l'écran et la recherche de feuille BSP
(`esp_native_sprite_renderer.c`,
`esp_native_bsp_visibility.c`).
**Aucune modification** des positions du BSP immutable, du
save/checkpoint, de la topologie des monstres, des assets ni du RNG ;
pas de réintroduction de `shapeData` ou `mediaTexels`.

**CI code exact** :
[push #38734975334 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38734975334),
[PR #38734982820 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38734982820).
`ESP32/test/wall_sprite_visual_host.py` compare les règles avec
le legacy et compile leur implémentation permanente : **25 920
cas**, quatre directions, priorités murales et IDs 184..190.
Les trois firmwares compilent : profil normal RAM statique
**50 976 B**, Flash **809 517 B** ; bringup **51 120/829 997 B** ;
trace **51 016/825 953 B**.

**CYD normal — PASS visuel rapporté par l'utilisateur :**
« les murs sont bien dessinés et leurs motifs ne disparaissent pas »,
y compris dans les vues obliques de la pièce initialement en défaut.
Trace fournie : déplacements/strafe/rotations avec preview
`rendered=yes presented=1`, ouverture de la porte 160 et
fermeture différée après le tour des monstres, activation des
sprites 6 et 7, combat et ripostes différées, FX/gibs,
drop dynamique puis collecte de munition et d'armure,
`rngRollback=yes` dans les probes et `rngExact=yes`
sur les animations d'attaque. `heap8=112328` et
`largest8=86004` constants sur les lignes `ALIVE`
observées. Pas de `NATIVEFRAME FAILED` ni anomalie nouvelle
rapportée dans cette trace.

**Portée exacte :** restitution visuelle du mur problématique
validée par l'utilisateur, pas une comparaison pixel à pixel
de toutes les cartes contre le desktop. Le premier PASS
`BOUNDARY-INLINE` reste attribué au code `a71ed3c4` ;
les nouveaux logs ne reproduisent pas explicitement le cas
packed-index 2048. Le second PASS concerne le nouveau code
`a088b485f3891d515537ae2961a27e0d0a40e5eb` et son rendu visuel. Après ce test,
**commit(s) exclusivement docs-only**, sans modification de
firmware ; PR #215 merge-ready après deux checks verts.



## Renderer mural compact : frontiere 2048 resolue inline — CI + PASS materiel cible (15 octobre 2026)

**Base post-merge PR #214 :** `main c5384c7664f062a64b0e7ed3c928b2dcde8cd89b`.
Branche `agent/esp32-wall-boundary-inline` ; **firmware reel teste :
`a71ed3c4cb0b12e2a0ad6ab2e06292637bbb39d5`** ; [PR #215](https://github.com/Kharn27/DoomRPG-RE/pull/215).
Le sampler d'`esp_native_first_frame.c` peut encore produire un indice
2048 pour une texture murale 64x64 / 2048 B. La lecture contigue
historique utilisait un octet de la texture successeur, pas un clamp
sur 2047. Avant : `SPAN_OOB -> LEGACY_GUARD -> RETRY -> RECOVERED`,
avec abandon puis second rendu complet. Maintenant, quand
`packedIndex == 2048`, `prepareLegacyWallGuard(work, source)`
retrouve **le meme octet exact** dans mappings.bin/wtexels.bin
pendant la lease PAK deja ouverte, puis le span continue **sans
relancer le rendu**. Ownership BSS strict : 4 gardes au maximum,
16 B chacun, soit 64 B ; indice >2048, mapping absent/incoherent,
PACK ferme ou gardes epuisees : `SPAN_OOB` fail-closed. La fonction
de rendu n'a plus sa boucle de retry. Aucun `mediaTexels` / gros
buffer monolithique reinstalle.

**CI hote + compilations :** [push #38728936980 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38728936980),
[PR #38729192919 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38729192919).
`ESP32/test/native_wall_boundary_inline_host.py` extrait et compile
les vraies fonctions `prepareLegacyWallGuard` et
`sampleWallSpan` ; 2000 cas deterministes de nibble/pixel,
octet successeur reference 68 depuis offset 32768, source actual40
offset 20480 ; reuse sans lecture PAK supplementaire, violations
>=2049, garde pleine, mapping invalide et PACK ferme restent
bloquees sans peindre. Profil normal statique RAM **50976 B**,
Flash **809333 B** ; bringup **51120 / 829809 B** ; trace
**51016 / 825773 B**. Il s'agit d'un test de span, non de
parite de l'image complete.

**Preuve materielle utilisateur, firmware normal CYD :
PASS cible pour le cas reproduit.** Menu Load Game, slot07
V11 5604 B ; `/intro.bsp` CRC `623f34e4` et arena
`c3882516` ; restore exact monstres `8acca67c`,
topologie `ebca87dd`, positions `24bbd504`,
activation `6698ed80` (22 actifs). Trajet
`STRAFE_LEFT tile=310->309`, puis second passage
`STRAFE_RIGHT tile=308->309` : marqueurs recurrents
`[NATIVEFRAME] BOUNDARY-INLINE logical=15 actual=40
source=20480 successorActual=68 successorSource=32768 byte=11
owner=BSS bytes=16`. Aucun `RETRY`, `RECOVERED`,
`SPAN_OOB` non recupere ni `NATIVEFRAME FAILED` dans
les logs communiques. Animation porte line160 ouverte/fermee
(y compris fermeture differee apres tour), mouvement/rotation,
combat ennemis sprites6/7, riposte differee,
`rngRollback=yes`, `rngExact=yes`, critiques/gib,
drop `MONSTERDROP COMMIT`, pickup et PASS_TURN fonctionnels.
`[ALIVE] heap8=112328 largest8=86004` stables pendant
la session ; `shapeData=0x0 mediaTexels=0x0`.
Scratch rendu transitoire observe 2980 B contre 2960 B dans
le jalon precedent, sans baisse de la RAM libre residente observee.

**Limites :** le PASS concerne la frontiere effective index2048,
pas une preuve de parite pixel pour toutes les vues/textures,
ni un benchmark permettant d'affirmer un gain de FPS ou de temps.
Les incidents historiques figurant dans les milestones precedents
restent de vrais temoins du probleme *avant ce correctif* ;
ne pas les requalifier retrospectivement. Post-test : commits
documentation uniquement ; aucune nouvelle modification firmware
sans revalidation CYD. Jalon pret pour revue et merge manuel.



## Lecteurs de configuration binaires natifs — CI + CYD PASS de non-régression (15 octobre 2026)

Suite sur la **même branche** après le PASS process clock/RNG.
Code firmware testé : `eaa915aacf5171dbd118758ab33bb402f9f9edee`.
Les corps legacy **strictement inchangés** `File_readByte` et
`File_readInt` ont quitté la copie générée de `DoomRPG.c`
pour `ESP32/src/esp_doomrpg_config_read.c`. La comparaison
source CRC + corps est exigée par le générateur. Aucun changement
de l'ABI SDL_RWops, du `char` signé, du little-endian `SDL_SwapLE32`,
de `Game_loadConfig`, du RNG ni du format SAVE.
Le fichier source desktop reste la référence.

[CI #38717722550 SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38717722550) :
hôte différentiel **4 096 appels, 8 194 octets consommés**,
audit ELF 2 définitions propriétaires, 0 dans `DoomRPG.o` généré,
builds normal, trace et bringup. Profil normal :
**50 976 B RAM statique, 809 561 B Flash** ;
bringup **51 120/830 089 B**, trace **51 016/826 041 B**.

**CYD réel normal : PASS d'intégration et de non-régression.**
Boot ESP32-D0WD-V3 sans PSRAM, PAK 241 entrées, startup complet,
CONFIGMAP READY et menu `522dc605`. LOAD depuis HUB du slot07
V11 (5 604 B) avec runtime arena `c3882516` et restauration
exacte des empreintes monstres `8acca67c`, topologie
`ebca87dd`, positions `24bbd504`, activation `6698ed80`
(22 actifs) sans consommation RNG au restore.
Session gameplay prête, `shapeData=mediaTexels=NULL`, mouvements,
ouverture de porte 160, activation monstres 6 et 7,
attaques/ripostes/commits morts, `rngRollback=yes` et
`rngExact=yes`. `heap8=112328`, `largest8=86004`
stables pendant les actions observées, pas de reboot ni anomalie
nouvelle dans les logs communiqués.

**Limite matérielle explicite :** `[CONFIG] Config file present=no`
et `loadConfig: (unable to open file)`. Ces deux fonctions
**n'ont pas été exercées par un vrai fichier Config sur CYD**
dans cette trace ; leur comportement de lecture est validé par
l'exécution hôte comparative, les définitions/liaisons par ELF,
et le matériel ne prouve ici que la non-régression en mode
configuration absente. Ne pas écrire « Config présent validé ».

Reste ouvert indépendamment :
`NATIVEFRAME LEGACY_GUARD -> SPAN_OOB -> RECOVERED`,
notamment ligne 161 pendant déplacement ; le cache mural
récupère par retry, sa cause n'a pas été corrigée.
**Clôture du lot de lecteurs : modifications post-test docs-only ;
aucun nouveau firmware. Branche prête pour merge après revue,
sans merge automatique dans main.**


## Extraction du RNG process natif : PASS matériel ciblé (15 octobre 2026)

Code firmware testé `a7968169a0af2e2ad93322214547089102b2d292`
sur `agent/esp32-extract-doomrpg-process-clock`, base main
`e99286b9dc1c3a120f24f76ed3741ee22cc6be0c`.
Les corps originaux `Random_SetSeed`, `Random_Get`,
`Random_getRand`, `DoomRPG_setRand` sont dans
`esp_doomrpg_process_rng.c`. Etat statique `_seed/resetRand` unique
et process-lifetime ; les wrappers RNG byte/int et replay guard
restent inchangés. Contrat source CRC/égalité des corps et audit ELF
sur les trois profils, zéro définition restante dans le généré.

[CI SUCCESS](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38714139429) :
test hôte différentiel 12 000 opérations par scenario sur 4 ticks
initiaux, tests reservation/rollback/replay byte et word, builds
normaux/trace/bringup. Normal : RAM statique 50976 B, Flash 809565 B.

**CYD firmware normal PASS de non-régression** : MENU_MAIN LOAD
slot07 V11, restauration exacte MAP_INTRO CRC `623f34e4`,
monstres `8acca67c`, topologie `ebca87dd`, positions `24bbd504`,
activation `6698ed80` (22 actifs), `rngCalls=0` au restore.
Plusieurs centaines d'actions, combat et riposte, PASS_TURN, portes,
pickups, SAVE slot06, evenement SHOW-batch 74, fin Entrance
secrets 6/6 et monstres 30/30. Transition reelle vers Junction,
CRC `4a2c5800`, map flash rebuild verified, arena `bc432a0f`;
`shapeData=mediaTexels=NULL`. Heap8 112328 en debut de
session, 109552 en fin d'Entrance, 121716 en Junction ;
largest8=86004 sur ces snapshots.

**Temoin reel RNG limite de table** :
`MONSTERMOVERNG ARM next=127->0 prepared=1 reservation=persistent`
puis `MONSTERMOVERNG COMMIT reservation=consumed-by-live-move
randomLive=advanced-exactly`. Autre combat : trois coups de
sprite286 subtype2, `rngExact=yes` durant animation, resolution
differee apres final-idle. Aucun marqueur RNG divergence ou mismatch
dans les extraits fournis. Ceci ne demontre pas toutes les
sequences RNG possibles ; aucune mesure de perf revendiquee.

Les nombreux `NATIVEFRAME LEGACY_GUARD / SPAN_OOB / RECOVERED`
restent un incident de rendu **ouvert** ; il ne faut pas confondre
recovery et correction. La cloture apres ce PASS ne modifie que
la documentation. Les commits de code suivants doivent etre
valides a nouveau physiquement.


## DoomRPG process clock — CI + vrai CYD PASS ciblé (2026-10-15)

Base après merge PR #213 : `main e99286b9dc1c3a120f24f76ed3741ee22cc6be0c`.
Branche `agent/esp32-extract-doomrpg-process-clock`, code testé
`d757502976f3eaaa37e5bf28bc8dd63c7e9c002a`. Deux fonctions
**réellement liées** `DoomRPG_GetTimeMS` / `DoomRPG_GetUpTimeMS`
et leur `static Uint32 basetime=0` sont déplacées du `DoomRPG.c`
généré vers `src/esp_doomrpg_process_clock.c`. Corps **inchangés**
(CRC source, égalité native/legacy), état **process-lifetime**, sentinelle
`basetime==0`, ticks SDL et soustraction Uint32 conservés. Le
générateur retire les corps + le global de la copie ; le source desktop
de référence reste inchangé. **Aucun reset session / LOAD** ni
couplage au RNG; ce n'est pas une correction de la cadence de jeu.

[CI SUCCESS #38711767983](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38711767983)
sur le **SHA code testé**, trois profils + host différentiel (10 000
étapes mixed-order, zéro, overflow) + audit compiledb/ELF : deux
définitions dans l'owner permanent, zéro dans le généré et un seul
`basetime` en BSS native. RAM statique / Flash rapportées par CI :
normal **50 976 / 809 565 B**, trace **51 016 / 826 041 B**,
bringup **51 120 / 830 089 B**. Pas de gain Flash/heap/FPS revendiqué.

**Validation physique utilisateur, firmware normal : PASS ciblé.**
MENU_MAIN → START, intro texte/animation/skip/final, disposal
`recovered=34056` ; MAP_INTRO source CRC `623f34e4`, runtime
`c3882516`, first frame `71ca7465`, cache cold `a9b263f5` /
warm `20c09fe4`. LOAD V11 slot07 à `1632,992 / angle192` :
monstres `966ac091`, topologie `14ce1a4e`, positions
`eb9553d2`, activation `aca2058f` restitués exactement,
`activeCount=21`. Test tactile réel : rotations et mouvements
axial/strafe, portes 102/113/152 avec fermeture différée,
dialogues paginés events 33/19 et resume opcode 19/11, pickup
Health Vial, monstre `sprite=5 subtype4` activé à l'ouverture,
attaque trois coups et COMMIT de dégâts/riposte, extincteur
sur sprite5 HP 5→0, XP/gib, HUD/HUB puis double confirmation SYS EXIT.
Le SAVE existant n'a **pas** été réécrit (`saveWrite=no`).
Sur les snapshots `[ALIVE]` : heap8 en gameplay fresh
`112328`, après reprise/dialogues `111184`, largest8
`86004`; après EXIT : `[RESIDENTRESET] released=18008 empty=1`,
`MENU_MAIN frame=522dc605`, heap8 `158064` largest8 `110580`.
`shapeData=0x0 mediaTexels=0x0` maintenus.

**Limites :** ni mesure de temps absolu/overflow à 49,7 jours sur
matériel, ni preuve d'égalité des pixels/latences ; logs ne donnent
pas de hash de l'image effectivement flashée. Anomalie préexistante
`[NATIVEFRAME] LEGACY_GUARD→SPAN_OOB→RECOVERED` observée plusieurs
fois : **ouverte**, récupération bornée ≠ correction. L'incident
historique de monstres apparus par trigger après LOAD n'est pas
résolu par ce test. Cette clôture est **docs-only** après PASS ;
la suite RNG sera un **autre commit de code** et exigera un **nouveau
PASS matériel** avant toute déclaration merge-ready.


## DoomRPG — extraction de 7 primitives SDL/clip de la TU générée : CYD PASS ciblé (15 octobre 2026)

Base exacte `main 3dde62507cee7cc335423617759502c217d67651`; branche
`agent/esp32-extract-doomrpg-presentation-sdl`; **dernier commit de code
testé `1840009295909088f97d94b806320585ef832e41`**.
Selon l'inventaire **des symboles réellement liés** du firmware, les
sept définitions `DoomRPG_setClipFalse`, `DoomRPG_setClipTrue`,
`DoomRPG_setColor`, `DoomRPG_setFontColor`,
`DoomRPG_fillRect`, `DoomRPG_drawLine` et
`DoomRPG_flushGraphics` sont sorties du `DoomRPG.c` généré
pour rejoindre `ESP32/src/esp_doomrpg_presentation.c`.
`drawRect` et `drawCircle` ne faisaient **pas** partie de ces
sept symboles liés et n'ont pas été extraits. Le générateur compare
CRC/corps adaptés et échoue sur dérive ; audit ELF : **7 définitions
natives, 0 dans DoomRPG.o généré, 0 unité desktop d'origine liée**.
SDL/clip/couleur/rendu et framebuffer logique partagé **160×120 RGB565**
conservés ; aucun framebuffer secondaire, retour ZIP, `shapeData` ni
`mediaTexels`. Le `DoomRPG.c` généré reste compilé pour le reste
de son périmètre : son retrait total **n'est pas** revendiqué.

**CI du code : SUCCESS**, [run 38693375415](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38693375415),
avec test hôte [`doomrpg_presentation_host.py`](test/doomrpg_presentation_host.py)
(1 600 opérations mixtes, équivalence des corps, raster/clip/RGB565
simulés, sentinelles, couleur/font/present) et trois profils
PlatformIO + audits compiledb/ELF. Mesures **RAM statique / Flash** :
normal `esp32-cyd` **50 976 / 809 565 B** ; trace **51 024 /
826 041 B** ; bringup **51 128 / 830 089 B**.
Ce sont des métriques CI, sans gain FPS/latence revendiqué ; le
raster hôte simulé n'est pas une mesure de la dalle physique.

**Validation utilisateur sur le vrai CYD, firmware normal : PASS ciblé
de non-régression visible**, avec mouvement et rotation animés,
dialogues paginés/continuation, portes animées et événement mixte
`event=74` (six SHOW), ramassage de la clé jaune, HUD/HUB,
combat chiens/zombies/Troop, attaques et ripostes multi-animations,
chaîne de trois barils `283→276+303` et SAVE/LOAD V11.
Après ouverture de la porte `line=87`, une activation
`[MONSTERACT] ACTIVE sprite=10 ... activeCount=21` est observée.
Sauvegarde `slot07` **dos au monstre**, `pos=1632,992 angle=192` :
`monsters=30/966ac091`,
`topology=43/14ce1a4e`, `positions=30/eb9553d2`,
`activation=21/aca2058f`. LOAD restitue ces **quatre FNV exactement**,
`[MONSTERACT] RESTORE activeCount=21 orderCount=21
stateFNV=aca2058f`, puis sans tourner la caméra,
premier `PASS_TURN` : `sprite=10` attaque depuis **BACK** ;
`HP 34→31, armure 20→18`, `DAMAGECUE side=BACK`.
La sauvegarde ne prouve pas à elle seule que `sprite=10` a été
**créé** par SHOW : la ligne d'activation indique
`source=bsp-render-visible`. Cet essai valide la persistance de
l'activation de **ce** monstre, sans résoudre le précédent incident
spécifique à des monstres effectivement apparus par trigger.
`shapeData=0x0 mediaTexels=0x0` après LOAD, `heap8=112128`
et `largest8=86004` stables pendant les tours montrés.

**Restent ouverts, hors périmètre** : cause des répétitions
`[NATIVEFRAME] LEGACY_GUARD → SPAN_OOB → RECOVERED`
(vues pendant ce playtest ; recovery bornée, pas correction) ;
investigation de l'ancienne activation post-trigger après LOAD ;
rendu, son et autres fonctions desktop encore différés ;
preuve de parité pixel-à-pixel sur TFT ou gain de performance non établie.
Les modifications post-PASS de ce jalon sont **documentation uniquement**.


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



## Consolidation : six primitives DoomRPG transférées en natif — CI PASS / CYD PASS ciblé (2026-10-15)

Branche `agent/esp32-extract-doomrpg-pure-primitives` créée depuis le
**main exact `bb5b599fbc56c39bd5ddf4a48bc4bd2cfb7cad0c`** après
PR #211. Frontière de code `9fec89d17ab028062477421277422d448e810679`.
Premier lot P1 après le retrait de Render.c : six corps réellement liés
`DoomRPG_FixedMul`, `DoomRPG_FixedDiv`, `DoomRPG_shortAt`,
`DoomRPG_shortAtNext`, `DoomRPG_intAt`, `DoomRPG_intAtNext`
passent dans l'owner permanent sans état
`src/esp_doomrpg_primitives.c`. Le générateur supprime leurs six définitions
de la copie `DoomRPG.c` et contrôle leurs signatures, CRC de référence et
équivalence textuelle stricte de chaque corps. Le vrai `src/DoomRPG.c`
desktop reste intact/test-only. Aucun changement de comportement volontaire,
de RNG, horloge, PAK, framebuffer, SAVE V11, activation ou gameplay.

Test hôte ajouté au workflow : comparaison des vrais corps natifs contre
six corps desktop isolés, **60 000 vecteurs seeded**, encodage
little-endian/offsets et frontières de signes/saturation (sans couvrir
toutes les combinaisons 32 bits ni prouver un ELF bit-identique).
La **CI [38645127794](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38645127794)
est SUCCESS** sur le SHA de code, comprenant tests hôte, builds normal,
trace et bringup et gardes compiledb/ELF. Mesures du runner GitHub Actions
sur le SHA de code (RAM statique / Flash) : normal **50 976 / 809 569 B**,
trace **51 024 / 826 025 B**, bringup **51 128 / 830 073 B**.
Par rapport aux derniers nombres publiés avant ce lot
(50 976 / 809 593 ; 51 024 / 826 041 ; 51 128 / 830 089),
RAM statique inchangée, Flash -24/-16/-16 B. Ce n'est **pas**
une comparaison stricte de neuf sections ALLOC ni un gain FPS/heap revendiqué.

**Test matériel fourni par l'utilisateur (normal demandé, logs Serial sans
fingerprint SHA firmware) : PASS ciblé boot / LOAD / déplacement / combat.**
Boot : ESP32-D0WD-V3 240 MHz, 4 MB, **PSRAM=0**, TFT 320×240 /
framebuffer logique 160×120 RGB565 38 400 B, SD montée, PAK indexé
241 entrées, menu opaque READY. LOAD du slot 07, SAVE **V11**, map 1
`/intro.bsp` (CRC `623f34e4`), restauration annoncée exacte des
overlays ressources/scripts/lignes/topologie/positions/activation,
`ENGINESESSION READY` et `shapeData=0x0 mediaTexels=0x0`.
Un mouvement vers l'avant est présenté et commité une fois
(`tile=552->520`), une porte jammed-door est ouverte par attaque
(`line=413`), le sprite 106 est activé lors du rendu puis reçoit trois
COMMIT de combat (**HP 7→5→3→0**), mort/cadavre présentés.
La retaliation committée fait **HP joueur 27→23** et montre
`DAMAGECUE side=FRONT redBorder=visible`, `VIEWFLASH EXPIRE`
à 504 ms. Session prête : `heap8=112328 largest8=86004`,
`RAMBUDGET HEADROOM_OK`. Aucun fatal, rollback fermé signalant un
échec, ni divergence RNG dans la capture.

**Limites :** aucun checksum de binaire flashé, de comparaison hardware
avant/après, de parcours save *écrit* puis relu dans cette capture, ni de
parité complète du renderer/simulation. L'incident zombie invisible ou
activation post-LOAD reste **ouvert** : la capture atteste activation
du sprite 106 dans ce parcours, pas la résolution de l'autre reproduction.
Le commit de clôture suivant est **docs-only** ; aucun firmware différent
n'est introduit. PR [#212](https://github.com/Kharn27/DoomRPG-RE/pull/212)
présentable au merge après ce PASS ; jamais de merge automatique.

Suite : migrer de façon séparée images / PAK / adaptateurs SDL liés, puis
RNG, clocks, config et racines avec leurs lifetimes explicites. Ne pas
regrouper les 1 600 B d'états historiques de `DoomRPG.o` ni retirer
un wrapper gameplay sous prétexte de réduire le nombre de TU.



## Correctif : synchronisation rectangle rouge / première impulsion directionnelle — CI PASS / acceptation matérielle ciblée (2026-10-14)

Suite sur la même branche depuis `ef2447e`. Capture `814a5034...` : attaques
ranged de sprite 157, probes 4/5/8, `VIEWFLASH EXPIRE` après 1108/818/567 ms
puis `DAMAGECUE ON redBorder=none`. Probes melee 6/7 de sprite 159 : ON avec
`redBorder=visible`. Ce n'est pas une règle de rendu selon la distance :
le rectangle est déjà présenté lors de la retaliation, puis la direction
est queued post-COMMIT, les membres restants reprennent avant son service.
L'expiration du rectangle était en outre évaluée avant l'admission de la file.

Correctif dans l'owner action-feedback existant : l'enqueue post-COMMIT tente
immédiatement le présent de la première impulsion via le compositor existant ;
le service direction passe avant expiry, et la base attend aussi une file non
vide avant restauration. FIFO, barrières UI, retry/timeout et LIFO conservés.
Pas de nouveau owner/buffer, de boucle d'attente ou de redraw monde ajouté.
Un présent physique overlay borné peut être supplémentaire ; aucun gain FPS
revendiqué. Les durées nominales peuvent s'allonger sous charge. Aucun code
retaliation, AI, dégâts, RNG, SAVE V11, PAK ou layout propriétaire modifié.

Test `damage_cue_timing_host.c` : le vrai service UI et compositor, dont le
premier essai sur ancien code échoue faute de première impulsion immédiate.
Après correction : stall 818 ms, barrières touch/level-up/PAK/transaction,
FIFO/overflow, présent fail→retry/timeout, quatre côtés, clock wrap et nouveau
world-redraw entre impulsions ; restauration des pixels/snapshots et guards
exacte. Assets/horloge/présent et autres propriétaires externes mockés : pas de
preuve de transaction retaliation complète ni de timing/SPI sur le CYD.
La nouvelle suite passe également sous ASan/UBSan (LSan off sous ptrace).
Les **22 étapes hôte du workflow** et les gardes ELF/compiledb des trois
profils passent localement.

Builds locaux PASS : normal **50 976 / 809 593 B RAM/Flash**, trace
**51 024 / 826 041 B**, bringup **51 128 / 830 089 B**. RAM inchangée.
**Le normal chargé change pour ce correctif** (+20 B Flash) ; les preuves
d'identité ALLOC des lots de consolidation ci-dessous restent historiques.
CI code **`c81c2d3f2a4a504504a2e3d6a2aa950a94fc5f95`** :
[push 38559202786](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38559202786)
et [PR 38559211874](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38559211874),
**SUCCESS**. Le commit documentaire suivant ne modifie pas le firmware.
**Acceptation matérielle qualitative donnée par l'utilisateur** après ce
correctif : « pas réussi à reproduire, disons que c'est bon ». Ce retour clôt
le besoin de retest demandé pour la désynchronisation rectangle/direction.
Frontière de code de la branche : `c81c2d3`, head présenté pour essai `24d5901`
(docs-only). Aucun nouveau log, SHA de boot ni profil effectivement flashé
fourni : ne pas prétendre à une mesure exacte de concurrence ni à une
validation exhaustive ranged/multi-monstres/melee/MOVE/weapon-cycle/rollback.
Les tests logiciels détaillés ci-dessus restent une preuve distincte.
La disparition du zombie reste séparément ouverte/non reproduite ; cette
acceptation ne la clôture pas. Aucun nouveau firmware dans ce lot documentaire.

## Diagnostics gameplay : profil production TRACE et retrait de deux probes — CI PASS (2026-10-14)

Suite sur `agent/esp32-retire-generated-render`, parent `d8bf3997`.
Trois profils désormais : normal, trace et bringup. `esp32-cyd-trace` hérite
du normal en release, TRACE + filtre `DOOMRPG_ESP32_TRACE_SPRITE=106`, sans
bringup/overlay. Les logs observent uniquement les lectures existantes du
renderer ; pas d'owner/buffer/lecture gameplay supplémentaire ajouté. Les
traces MOVE/MEMBER/RNG existantes complètent admission et raster par sprite.
Les profils story-teardown/divider et **79 lignes** conditionnelles de startup
sont retirés ; leur couverture utile passe côté hôte, avec I/O image et
cleanup intro mockés, sans preuve hardware de heap/PAK.

Builds locaux des trois profils PASS. Normal **50 976 / 809 573 B RAM/Flash**,
bringup **51 128 / 830 061 B** : leurs **neuf sections SHF_ALLOC strictement
identiques** à celles du parent dans la comparaison contrôlée locale.
Trace **51 024 / 826 013 B**, soit +48 B RAM statique et +16 440 B Flash
par rapport au normal : logs TRACE existants + instrumentation, pas un nouveau
buffer graphique. Ne pas attribuer à ce profil de gain de performance :
Serial et l'expiration des leases changent le timing observé.

`test/diagnostic_profiles_host.py` valide séparation de profils, filtre d'un
sprite, admission hidden/BSP/candidate sur le vrai renderer, counts de lectures
identiques et chemin preview/live conservé ; vrais formatter/story/free testés.
Les essais admission ne couvrent pas le raster complet ni la reproduction CYD.
La CI construit les trois profils et vérifie les mêmes gardes d'exports et
d'admission de Render.c. Procédure matérielle : `DOCUMENTATION.md`.
Vérification locale : **21 étapes hôte du workflow PASS**, nouvelle suite
également sous ASan/UBSan (LSan off sous ptrace), gardes ELF/compiledb PASS
sur les trois profils. CI code **`87fdacce3df9dddf08665d9d9a3373ba62d22d25`** :
[push 38548186622](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38548186622)
et [PR 38548193657](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38548193657),
**SUCCESS**. Le commit documentaire suivant ne change pas le code firmware.

**Incident zombie ouvert, pas de correctif ni PASS matériel revendiqué.**
Capture `7abee51e...` : sprite 106, tirs seq 111–113, HP 7→5→3→1,
armor 4→3→2→0, alive 1→1 et rollback fermé. Aucun échec de rendu signalé.
Le tour 60 livre un membre sans attack-probe ; les déplacements réussis sont
masqués en INFO. La disparition puis réapparition au MOVE peut relever de la
position ou du rendu : cette trace ne permet pas de trancher. Charger la
sauvegarde conservée près du cas, tracer tirs/disparition/premier mouvement,
puis valider une éventuelle réparation sur le profil normal. SAVE V11, RNG,
`shapeData == NULL`, `mediaTexels == NULL` et backing PAK restent inchangés.

## Consolidation : retrait de Render.c généré — CI PASS (2026-10-14)

Nouvelle branche `agent/esp32-retire-generated-render` depuis main exact
`b9410482b67af3158c2095aa7eefaa26c3d0980d`. Audit **ELF renouvelé** dans
[`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md), avec CSV symboles de cette
base : Render.o normal **0 B lié**, bringup **7 fonctions / 776 B** ;
DoomRPG.o conserve **27 fonctions / 7 données nommées**, dont RNG et temps.
Ne pas supprimer celui-ci ni regrouper ses globals sans leurs contrats.

Premier lot : Render.c n'est plus généré/compilé dans aucun des deux profils ;
les sept géométries bringup passent au fichier natif existant. Build script
1 190→568 lignes ; 158 sources/152 headers conservés, aucun nouvel owner
production. SCons 215→214 commandes, 160→159 unités moteur, trois→deux copies
générées (DoomRPG.c et shim SDL packed). Desktop original src/Render.c intact,
référence des tests hôte seulement. Les ABI/helpers natifs et wraps
transactionnels restent ; les features desktop non possédées restent deferred.

Normal **50 976 B RAM / 809 573 B Flash**, neuf sections allouées **strictement
identiques** au main de cette base, bytes/adresses/flags/alignement/layout,
app descriptor compris. Ce n'est pas une identité de tout le .bin/digest ELF.
Bringup **51 128 / 830 061 B**, RAM inchangée,
−44 B Flash par rapport aux 830 105 B du main reconstruit. Pas de gain de
fluidité ni RAM production inventé ; pas d'identité du binaire bringup annoncée.

Tests nouveaux PASS local : attribution ELF/map/homonymes ; différentiel des
sept primitives contre référence, 10 000 cas seeded/quatre cardinaux, guards
colonnes et solid BG aux deux profils ; ASan/UBSan (LSan off sous ptrace).
La garde compiledb/map rejette l'ancienne base et accepte le retrait : elle
distingue les artefacts .pio résiduels des véritables sources admises.
Builds normal/bringup, **20 étapes hôte**, garde des exports retirés et garde
source/admission Render PASS local (Python local = python3). **CI distante
PASS** sur le code `0a1dd49e171760f61aaf01cd9e340525da75971c` :
[push 38541821965](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38541821965)
et [PR 38542095599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38542095599),
suite hôte, les deux builds et les deux gardes, dont compiledb/map régénérés
aux deux profils. [PR #211](https://github.com/Kharn27/DoomRPG-RE/pull/211)
ouverte, pas mergée. Clôture suivante docs-only. La comparaison des neuf
sections avec le main est locale, distincte de cette CI.
Les références desktop ne sont pas des inputs
firmware ; quatre tests parser/admission couvrent aussi l'objet résiduel et
la compilation database vide refusée.

Pas de reflash/PASS CYD demandé pour le normal chargé bit-identique. Aucun
nouveau PASS physique bringup, Render ABI, SD, RNG ou parité globale attribué.
Les anomalies post-LOAD/AI/feedback décrites ci-dessous restent ouvertes,
shapeData/mediaTexels NULL et backing `/DoomRPG-ESP32.pak` préservés. Aucune
modification du gameplay, de ses RNG/timers/journaux ou du format SAVE V11.
Suite : retirer DoomRPG.c par familles/lifetimes (utilitaires, assets/SDL, puis
clock/RNG/config/core), pas copier son monolithe dans un autre fichier.

## Feedback dégâts directionnels + tonneau mortel — clôture CYD (2026-10-14)

**PR #209** sur `agent/esp32-directional-damage-feedback`, base `main`
`65e9e8c5ab199895b0ebbc31088761193576d5b4`. Dernier SHA de code
fonctionnel `6763c9f43f7b8e50a7224748bf9f4e7d4e99698e`; le commit
`56ca2f16d54b8de936c14bb9ae9d72e66097aa2c` annule intégralement
une exploration d'activation post-LOAD (même arbre Git que le dernier
SHA de code fonctionnel). **Aucun scan à 360°, aucune réactivation forcée
au LOAD, aucune modification du format SAVE** dans cette PR.

**Feedback d'attaque — accepté qualitativement par l'utilisateur sur
le vrai CYD après sa dernière passe** (confirmation « C'est good »,
sans nouveau log Serial détaillé dans cette confirmation). Après un
`MONSTERRETAL COMMIT` réel et non létal, un contour rouge 2 px logiques
sur le viewport (500 ms) coexiste avec une bande latérale directionnelle
10 px logiques / 20 physiques, RGB565 mélangé à 50 %. Direction calculée
depuis la position du monstre ayant effectivement commité ses dégâts et
l'orientation du joueur ; `FRONT/RIGHT/BACK/LEFT`. Deux impulsions
de 85 ms séparées par 45 ms, FIFO bornée 8. Aucune barrière de gameplay
ajoutée entre les monstres : le séquenceur reprend sur résolution réelle
`lastResolvedProbe`, pas sur expiration du feedback. Aucune mutation
supplémentaire de RNG/HP/armure/tour, heap, PAK, shapeData ou mediaTexels.

**Réserve observée dans les logs matériels précédant l'acceptation :**
lors de la première attaque immédiatement après une chaîne de déplacements,
`[VIEWFLASH] EXPIRE elapsedMs=803 targetMs=500` précède
`[DAMAGECUE] ON probe=1 ... side=LEFT redBorder=none`. Le premier
clignotement directionnel n'est donc *pas démontré synchrone* avec le rouge
dans cette trace. À l'attaque suivante,
`[DAMAGECUE] ON probe=2 ... side=RIGHT redBorder=visible` prouve bien
la superposition sur la présentation réelle ; autres coups
`probe=3/4 redBorder=visible`. **Acceptation de jalon ne signifie pas
que le décalage après mouvement est corrigé à 100 %.** À isoler si
reproduit, sans réintroduire d'attente du tour de monstre.

**Tonneau mortel — PASS matériel ciblé** sur le log utilisateur :
`BARREL sprite=89`, un seul blast (`chain=1`), le rayon applique
`PLAYER-HIT component=19 hp=15->0 armor=0->0`, réserve le RNG de mort
(`DEATH-RNG-RESERVE value=148`) après celui du blast et avant les
conséquences sur les monstres ; sprites 7 et 8 meurent, 12 XP crédités,
puis `BARRELRADIUS LETHAL-COMMIT ... deathOwner=armed rollback=closed`,
`PLAYERDEATH ARM` et `PLAYERDEATH READY ... death-menu-ready`. Le
checkpoint SD apparaît lisible (`READABLE-SPATIAL result=valid`).
Ce test valide **la mort sur un seul tonneau avec monstres voisins**, pas
la famille létale multi-tonneaux, toujours fail-closed. Un impact
non létal peut émettre son intent directionnel ; le cas mortel laisse
priorité à la présentation de mort. La vraie transition ne réintroduit
pas `applyDamageNonlethal` pour forcer HP=0.

**CI** : push [38476870335](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38476870335)
et PR [38476878889](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38476878889)
**PASS** sur `56ca2f16` (arbre de code inchangé depuis `6763c9f4`) :
fixture 16/16 directions, compositing rouge+direction et restauration
LIFO, death-menu/RNG réservé, barrel terminal/rollback, suite hôte et
builds `esp32-cyd` normal et bringup. Dernières tailles remontées
pour le SHA fonctionnel `6763c9f4` : **50 976 B RAM statique,
809 557 B flash** en normal, **51 128 B / 830 089 B** en bringup.
Ces preuves logicielles ne remplacent pas le test matériel ci-dessus.

**Anomalie ouverte, hors PR : activation des monstres apparus par trigger
après SAVE/LOAD.** Sur map 2, juste après LOAD à
`tile=486 pos=416,992 angle=128`, quatre `PASS_TURN`
consécutifs voient `activeCount=19 delivered=0`. Après deux
`TURN_LEFT`, le rendu BSP déclenche
`MONSTERACT ACTIVE sprite=7 subtype=4 tile=460` et
`sprite=8 tile=521` ; `activeCount=21`, et les deux avancent puis
attaquent. Selon l'utilisateur, ils sont apparus après un ordinateur /
déverrouillage de porte et avaient déjà été vus/activés avant SAVE.
**Cause non tranchée** : instant exact de capture de l'ordre d'activation,
restauration du snapshot V9/V11 (268 B, FNV), possible reset ultérieur,
ou sémantique SHOW/activation BSP. Sur reproduction sauvegardée avant et
après le trigger, comparer `[MONSTERACT] ACTIVE`,
`[NATIVESAVE] SAVE ... activation=<count>/<FNV>`,
`[MONSTERACT] RESTORE ... activeCount=... stateFNV=...`, puis
`MONSTERACTIVESEQ BEGIN`. **Ne pas élargir les monstres actifs par
heuristique de vue arrière avant d'avoir établi la cause en amont.**
Le code de l'IA et de SAVE/LOAD est inchangé pour cette anomalie.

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

## Consolidation des diagnostics de mouvement — logiciel testé (2026-10-13)

Même branche, parent documentaire `e12abcd`. Premier lot performance borné :
**19 sites** de diagnostic dans les six owners mouvement/tour existants ;
16 détails succès/collision deviennent TRACE-only, 3 témoins mixtes restent
visibles en INFO sur échec (prepare refusé, rollback position/RNG non exact,
publication de membre échouée). DEFER/FATAL/ROLLBACK, réservations RNG et les
couples attaque-probe/retaliation du watcher restent visibles. BEGIN/COMPLETE
et ORDERED-DISPATCH conservent le résumé de tour. États, ordre, tirages, frames,
timers/cadences et formats save inchangés ; aucun owner fusionné/supprimé,
toujours 158/152.

Motivation chiffrée sur la capture Troop/zombie fournie : **37 lignes / 8 060 B
de succès** retirables sur 16 833 B (~47,9 %). Équivalent UART 115200 8N1 :
699,7 ms de ligne, **pas** un gain CPU/FPS mesuré ni une garantie d'autant de
latence gagnée (buffers/ordonnancement non mesurés). Le coût des redraws monde
par monstre et des animations demeure ; ne pas raccourcir l'idle final pour
accélérer. Trois redraws successifs affichent le même FNV `7aa4ab0f` dans
la trace : indice de pixels inchangés, pas une preuve d'invisibilité ni un
motif pour sauter un rendu d'après son hash. La géométrie doit être préflightée.

Builds normal/bringup locaux PASS ; RAM/Flash **47 680 / 805 649 B** et
**47 832 / 825 861 B** (normal **−2 692 B Flash**, RAM statique inchangée,
aucune nouvelle allocation gameplay).
Les **neuf sections allouées bringup sont byte-identiques** au parent avec le
même toolchain ; aucune identité binaire annoncée pour INFO. Tests : syntaxe
et préprocessing des six vrais TU aux niveaux INFO/TRACE, 16 sites exclus en
normal, trois guards conservés, capture/admission réelles à deux niveaux avec
leurs dépendances mockées ; ASan/UBSan du gate PASS local (LeakSanitizer désactivé
sous ptrace). **CI distante PASS** sur le code
`3910a7cc7e0cc48eeda848c49698463f6837b057` : les 16 étapes hôte, les deux
builds et la garde des exports retirés
([run 38437582969](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38437582969)).

Pas de nouvelle frontière gameplay dans ce lot ; pas de nouveau PASS matériel
attribué. Pour juger le gain ressenti, jouer avec **esp32-cyd normal**, pas
bringup qui conserve tout le texte. Si la latence reste forte, prioriser les
rendus hors champ après preuve d'activation/automap/overlay/rollback, puis la
réservation audio ; aucun backend sonore ni buffer audio ajouté ici.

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

## Consolidation architecturale — lot post-load Junction (2026-10-13)

Base auditée exacte : `9d203e525a4b8736fadfd34aaf693423bff7f602`, après le merge
de la PR #208. Rapport et priorités :
[`CONSOLIDATION_AUDIT.md`](CONSOLIDATION_AUDIT.md), inventaire des 183 sources
de base dans le CSV associé. Le premier lot retire neuf sources et neuf headers
du ladder historique Junction, 1 691 lignes et 45 exports sans consommateur
extérieur ; aucune section allouée dans normal/bringup, déjà avant retrait.
Après : 174 sources / 165 headers include, sans nouveau propriétaire production.

Vérification locale : builds normal et bringup PASS ; les neuf sections non
vides `SHF_ALLOC` de chaque ELF sont strictement identiques avant/après,
adresses/flags/alignement/taille/octet par octet compris (NOBITS par layout).
RAM/flash utiles inchangées : normal 47 680 / 802 633 B, bringup 47 832 /
820 313 B. Pas de gain RAM revendiqué pour les 108 B de markers des objets
éliminés ; ils étaient déjà absents des ELF. Tests comparateur et garde CI
d'absence d'exports ajoutés. Frontière de code :
`1bd1120550040d0b7060f537bc13783b64af7a5b` sur
`agent/esp32-consolidate-postload-junction`. CI distante
[38385323228](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38385323228) :
**SUCCESS**, tests hôte, builds normal/bringup et garde des exports retirés.
La clôture suivante est docs-only ; aucun nouveau firmware n'est modifié.

À la frontière du lot 1, les tests C/outil du workflow passaient localement,
mais trois fixtures hors CI (SYS touch, level progress, death menu) étaient
désalignées avec les APIs de la base : mocks manquants, pas un PASS. Cette
dette est réparée dans le lot 2 ci-dessus, sans modifier le code firmware testé.

Aucun nouveau trajet exécuté ni PASS matériel revendiqué. Aucun octet chargé
ne change dans cette comparaison contrôlée : pas de reflash/PASS CYD exigé pour
ce lot. RNG, rollback, save V11, PAK et invariants renderer restent hors mutation.
Les preuves/limites matérielles de PR #208 et des autres jalons restent celles
ci-dessous ; ce retrait ne résout aucune de leurs anomalies ouvertes.

## PR #208 — vendeur natif : PASS CYD après les deux correctifs de code review (2026-10-13)

**Témoin sur le vrai classic CYD, firmware normal `esp32-cyd`, frontière de code `f2d85321e6c286289d1021ad6735396aa3987677` + commit documentaire `91635c6d1aaddfe1e064e755b417afe78a1d67b5`.** Le testeur confirme « Allez c'est ok » après un test physique du vendeur `vendor=0`. CI de la frontière : [run 38379283255](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38379283255), **SUCCESS** (normal, bringup, tests hôte). Ce jalon fait suite aux deux commentaires P2 de la PR #208, tous deux corrigés, répondus et résolus.

**Preuves Serial du hit-test store :** `[STORE] OPEN event=0 cmd=0 opcode=33 vendor=0 entries=11 ... credits=12` ; les taps en dehors des cartes, dont `logical=156,74`, `157,75`, `1,75`, reviennent avec `[RESIDENTGAMEPLAY] STORE-TAP ... result=0 worldAction=no queued=no`. Deux validations réelles à l'intérieur des cartes (`logical=124,74` puis `131,76`) déclenchent **exactement deux** `[STORE] PURCHASE` pour `10X BULLETS` au prix de 5 : `credits=12->7`, puis `7->2`, `mutation=player-only rollback=closed turn=no rng=untouched`. Pas de `PURCHASE` causé par les taps hors carte dans ce passage. Les tests hôte vérifient en outre les marges `x=0,11,148,159` et les extrémités inclusives `x=12,147`. Cette preuve porte sur les interactions observées ; elle ne prétend pas tester tous les vendeurs ni toutes les positions de pixels sur matériel.

**Consolidation sans nouveau changement de gameplay :** le correctif `54a88b96` a aligné les rectangles tactiles du vendeur sur le dessin (prompt, YES, NO, notice) ; `da002138` ajoute `/playtest-captures/` au `.gitignore` local, tout en gardant six captures historiques suivies par Git ; `f2d85321` ajoute le test hôte. Le commit `91635c6d` est documentaire. **Après cette validation, seuls des commits docs-only sont admissibles avant le merge** sans nouveau test matériel. PR #208 considérée *merge-ready* à cette frontière, sous réserve de la revue GitHub habituelle ; le propriétaire du repo reste responsable du merge.

## Playtest CYD — Malwrath projectile 204 : PASS matériel ciblé ; barils : acceptation qualitative (2026-10-13)

**Frontière de code matériellement exercée :** `agent/esp32-playtest-incident-capture` à `81fb0361ebe21dfe0769522769730847d5101618` (dernier commit de code/CI avant consolidation documentaire), sur le **vrai classic CYD** sans PSRAM, environnement normal `esp32-cyd`. Confirmation utilisateur : « pour moi c'est ok ». [GitHub Actions 38363323599](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38363323599) **SUCCESS** : tests hôte, build normal et bringup. Le merge de la branche reste à faire par l'utilisateur, pas par l'agent.

**Malwrath (subtype 6, `sprite=75`, arme 15 primaire) — PASS de présentation du projectile et de la séquence d'attaque.** Le legacy `Combat_launchProjectile()` choisit le sprite logique **204** pour l'arme 15 hors subtype 10 ; `CombatEntity.monsterAttacks` attribue cette arme au Malwrath primaire, avec **trois** tirs selon `monsterWpInfo`. Le port n'armait jusque-là `204` que pour l'Imp (subtype 3, déjà PASS). Nouveau contrat compact `esp_native_monster_projectile204_contract.h`, prime sparse du catalogue au chargement si la carte contient subtype 3 **ou 6**, et présentation transitoire `NATIVESPRITE` de trois trajectoires à trois positions sur les trois poses successives. Les autres variantes restent hors de cette extension. Aucun `shapeData` / `mediaTexels` map-wide, aucune mutation du RNG gameplay ou du monde par ce projectile.

**Témoin matériel transmis :** sur `probe=1` puis `probe=2`, `[MONSTERATKVIS] ARM ... subtype=6 ... projectile=malwrath204-3shots-armed`, `[MALWRATHPROJECTILE] FRAME ... step=1/3,2/3,3/3 logical=204 ... presented=1 gameplayRng=untouched`, deux `REARM shot=2/3` et `shot=3/3` par attaque, `[MONSTERATKVIS] COMPLETE ... loops=3 ...` **avant** `[MONSTERRETAL] COMMIT`. Exemple `probe=1` : trois hits, `playerHP=44->32`, `armor=33->21`, `rngCalls=7`, `message="Crit! 24 damage!"` ; `probe=2` : `hitLoops=2`, `playerHP=32->28`, `armor=21->17`, `rngCalls=7`, `message="8 damage!"`. La suite démontre aussi l'attaque du joueur, la mort native du Malwrath (`alive=1->0`), la matérialisation d'un drop (`MONSTERDROP COMMIT`), et le pickup (`Got Sm Medkit`). Cela **ne prouve pas** une parité graphique exhaustive, le son, ni la parité du RNG pour toutes les familles.

**Tonneau à distance / explosions : correctifs livrés, mais PASS ciblé non revendiqué.** Les premiers essais ont démontré la visée du tonneau `sprite=186 tile=241 distance=4` à travers grille et table, puis des refus de préflight distincts : ligne liée `288 type=0 subtype=1` (`BARRELRADIUS DEFER`) et monstre `sprite=202 type=1 subtype=4` dans les voisins d'une chaîne. Les correctifs de la branche autorisent les lignes `type=0` inertes (cf. `Entity_initspawn` / `Game_hurtEntityAt`) et prennent en charge une transaction multi-vagues bornée qui entrelace explosion, impacts de monstres et consommation RNG, avec rollback des états du joueur, monstres et drops ; les familles non possédées restent *fail-closed*. CI verte pour cette logique. Le testeur dit considérer ce conglomérat corrigé, **mais n'a pas retrouvé le tonneau précis ni fourni de `[BARRELRADIUS] BLAST` / `INTERLEAVED-COMMIT` pour ce scénario après correctif**. Consigner l'acceptation pratique sans la présenter comme un PASS de non-régression matériel spécifique. Les derniers logs n'incluent pas cette reproduction.

**Bornes toujours ouvertes :** les précédentes observations `[NATIVEFRAME] LEGACY_GUARD ... RECOVERED` indiquent un chemin de récupération de rendu distinct ; elles ne démontrent pas la disparition de la cause `SPAN_OOB`. Les autres alertes documentées ci-dessous (RNG d'autres branches, collision près de la clé jaune, HUD après switch, etc.) conservent leur statut de validation propre. Le **PASS Malwrath** est attaché précisément au code `81fb0361` ; les deux commits de consolidation `b0dff7a6` et `6c20e2fb` étaient docs-only. **Depuis, la revue PR #208 a nécessité un nouveau correctif de code**, sans rapport avec les projectiles : `54a88b96` borne les taps des cartes du store à leurs rectangles réellement peints, `da002138` ignore les nouvelles captures locales sans dé-suivre les témoins Git existants et `f2d85321` ajoute la régression hôte sur marges et bords. La **nouvelle frontière de code `f2d85321` a désormais un PASS matériel ciblé pour les marges et les achats du store** (voir ci-dessus). Les logs de cette session valident des marges représentatives et deux vrais achats, non le balayage exhaustif de chaque pixel du rectangle ; les bords exacts sont testés par le test hôte. Aucun autre comportement gameplay n'a été intentionnellement modifié par la revue.


## Playtest CYD : attaques à distance des Imps — PASS matériel (2026-10-11)

**Confirmation explicite du testeur sur le vrai classic CYD :** « Les attaques à distance des Imps sont validées ». Les correctifs sur la branche `agent/esp32-playtest-incident-capture` relatifs au sprite de projectile Imp 204 (catalogue sparse `7cb7c00`, composition additive `14f02ad`, instrumentation `362dc91`, test hôte `5210621` et CI `a7fccdc`) sont donc associés à un **PASS matériel de cette interaction**. Ce retour ne contient pas de nouvelles empreintes Serial détaillées et ne constitue pas une validation générale de la parité graphique des projectiles, du RNG de tous les monstres ni de l'audio. Ne pas étendre ce PASS à ces autres familles. Le correctif HUD postérieur `e02b090b` reste séparément en attente de son test CYD.

## Playtest 04:29–04:45 : trois anomalies matériel observées, correctifs à tester (2026-10-10)

**Source matérielle :** six fichiers utilisateur sur `agent/esp32-playtest-incident-capture:ESP32/playtest-captures/` (5 incidents et 1 snapshot), code d'origine des captures `955d739a3dace4d961a554f02bef1bf94c7d1e4f`. `main` demeure `d07a4b0a59c527b1a3792f1c2c38b0f0010affc1`. Aucun nouveau `agent/*`, aucun merge `main`. Plusieurs SAVE V11 sur SD facilitent la reproduction.

**Collision près de la clé jaune : défaut confirmé dans les traces et code.** `snapshot-20261010-044501-465022.log` : `tile=665->697 blocker=286 type=1` répété en FORWARD, puis `tile=665->633 blocker=286 type=1` en BACK. C'est **le même monstre lié à la case de départ**, et non une preuve d'échec du pickup de clé. `esp_native_gameplay_collision.c` trace source+destination et refusait toute fuite lorsqu'un ennemi rejoint la case du joueur. Parallèlement, `esp_native_gameplay_monster_movement.c:cardinalTraceClear` ne simulait pas la sentinelle `flags & 0x100` du `Game_trace()` legacy : un monstre pouvait entrer sur la case du joueur. Correctifs `70301cd9` et `680a33bd` : reconstitution stricte de la sentinelle *uniquement sur les tracés de mouvement avec 0x100*, et échappement des ennemi(s) de **source** seulement lorsque le joueur partage déjà leur case ; les murs/lignes et les ennemis de destination restent bloquants. Sur échappement : `[PLAYEROVERLAP] ESCAPE` (anomalie visible). Le watcher détecte également deux `MOVE-BLOCKED` avec la **même** source et le **même** sprite mais des destinations différentes et déclenche `PLAYER_STUCK_COLLISION` sans cooldown (commits `690286d6`, `c988dec2`). Le bug « clé jaune » n'est **pas encore validé comme résolu sur CYD**. Ne pas qualifier un simple `NO_EVENT` de pickup réussi.

**Renderer : autre SPAN_OOB, distinct des portes ouvertes.** Captures `incident-20261010-044024-406340-00004-FIRSTFRAME_UNRECOVERED.log` et `...00005-WORLD_RENDER_FALLBACK.log` : angle intermédiaire 149, vue `1440,224,36`, première limite compact wall `actual=68 source=32768`, puis seconde `actual=112 source=65536 line=185`. La récupération initiale ne conservait qu'un octet successeur **d'une seule texture**, donc échouait à la deuxième texture hors bornes dans la même frame. Correctif `7e416590` : jusqu'à **4 octets successeurs distincts** de mappings PAK validés, BSS bornée, retry des renders depuis scratch restauré ; aucun débordement autorisé, même limite `WALL_PACKED_BYTES`, échec final `RECOVERY-FAILED` explicite. Aucun framebuffer ni texels map-wide ajouté. À confirmer sur matériel avec angle 149 et rotation depuis `tile=118` après LOAD.

**RNG : première attaque souvent seule à diverger, pas une anomalie masquée.** `incident-20261010-042939-174153-00001-RNG_REPLAY_DIVERGED.log` : `sprite=220 producerProbe=1 firstRandHit=223 firstRandDamage=227`, suivi de `MONSTERRETAL COMMIT probe=1 firstRandHit=149 firstRandDamage=22`, alors que FNV pré-RNG identique `d2cffe4e`; 3 HP et 2 armure soustraits dans les deux cas. Le motif **suggère** une limite de table RNG qui ne concerne pas chaque attaque : `DoomRPG_setRand` modifie un état global caché hors `Random_t`, le garde natif avait une lease de replay de **1000 ms**, or animation d'attaque et idle peuvent dépasser ce délai. Correctifs `97b4f4a1`, `7cb85a5d`, `aa053fdb` : petite transaction native `beginAttackProbe/endAttackProbe` **dans la famille immédiate des monstres actifs**, réserve le post-refill exact jusqu'à la véritable lecture à la frontière, même après 1 s d'animation ; restaurer `Random_t` strictement après le probe, ne changer ni RNG généré ni combat math. Ne prétend pas couvrir d'autres familles de probe (postmove/3-goal) ni prouver la parité complète sans logs hardware. Le watcher continue à signaler `RNG_REPLAY_DIVERGED` **sans cooldown**, et alerte désormais `RNG_GUARD_FAILURE` pour les erreurs internes de réservation (`da1a772d`), également sans cooldown. Il reste possible de manquer un événement si Serial perd des lignes ou si le monitor commence tard ; ne jamais prendre l'absence d'alerte pour preuve d'intégrité.

**Validation CI code HEAD :** `2cab1aae55b30d88c3e24a1633f0d7ae376fa34b`, [CI 38019176441](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38019176441) : autotest de la capture Python, build normal `esp32-cyd` et bringup **SUCCESS**. Les réservations RNG sont maintenant explicitement libérées dans `EspNativeGameplaySession_reset()` pour les handoffs et LOAD (commits `ea4566d8`, `aa1aecd5`, `2cab1aae`). Seul un test CYD peut valider la parité RNG du premier combat et la réparation du passage près de la clé jaune.

**Validation restante :** firmware normal `esp32-cyd` à flasher et tester sur vrai classic CYD. Demander les lignes `[PLAYEROVERLAP]`, `[MONSTERMOVE] TRACE-BLOCK ... player-sentinel`, `[NATIVEFRAME] RECOVERED ... guards=...`, `[RNGGUARD] ATTACK-PROBE-*`, `[MONSTERTURN] MEMBER-ATTACK-PROBE` / `[MONSTERRETAL] COMMIT`, et `[WATCH]`. Sauvegardes et données PAK préexistantes intactes. Les hits d'un monstre ne doivent pas être modifiés hors résolution RNG attendue. Aucun résultat matériel inventé.

## Playtest CYD : captures utilisateur, correction des previews et RNG à traiter (2026-10-10)

**RNG incident coverage follow-up (2026-10-10, logiciel CI PASS, hardware à refaire) :** `RNG_REPLAY_DIVERGED` et `RNG_REPLAY_UNVERIFIED` contournent définitivement le cooldown du watcher (même avec `--cooldown` grand) ; les fichiers ont un numéro unique et ne s'écrasent pas entre attaques rapprochées. Les familles `MONSTERRETAL COMMIT`, `MISS-COMMIT`, `LETHAL-COMMIT` sont prises en compte, ainsi que le garde natif `REPLAY-DIVERGED`. Le firmware ajoute à `LETHAL-COMMIT` les champs `firstRandHit/firstCalcHit/firstCritLimit/firstRandDamage` **à des fins de logs uniquement**, sans aucune modification de RNG/dégâts. Sur ancien firmware, un `LETHAL-COMMIT` apparié sans `firstRandHit` déclenche explicitement `RNG_REPLAY_UNVERIFIED`, jamais un PASS implicite. Le mécanisme ne peut pas garantir la détection si les lignes Serial manquent, si la session du watcher commence après le probe ou si un couple n'est pas journalisé ; la correction permanente exige un propriétaire RNG transactionnel probe/commit. [CI 38016897988](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38016897988) : autotest Python, `esp32-cyd` et bringup **SUCCESS** sur le head du code `c9f3e8b7`. Ne pas attribuer de PASS hardware avant reflash et logs CYD.


**Branche de travail conservée :** `agent/esp32-playtest-incident-capture`, basée sur `main d07a4b0a59c527b1a3792f1c2c38b0f0010affc1`. L'utilisateur a poussé ~30 captures Serial réelles dans `ESP32/playtest-captures/` (à conserver comme preuves, non destinées à la production). Le travail inventaire/Notebook de la branche secondaire est **rapatrié en un commit** `925e60c3ba49408f1046eb661be07b506fc852fe` sur cette branche. La branche inventaire secondaire ne doit plus recevoir de commits.

**Animations : cause précise retrouvée dans le code.** Sur la partie vierge, avant l'ouverture de la porte 275, les previews MOVE/ROTATE publient `[VIEWANIM] FRAME ... rendered=yes presented=1` avec 1 ou 2 intermédiaires. Après `SELECT_DOOR` (`03:33:12`), `[TURNFRAME] DIAG fail=WORLD_RENDER` et `[VIEWANIM] FALLBACK ... intermediates=0` apparaissent dès le déplacement suivant. Or `esp_native_first_frame.c:renderFrame()` refuse `EspMapLineState_view()->openCount != 0` (garde de bringup), et seul le frame cardinal avait `dynamicFrameActive` via `__wrap_EspNativeGameplayFrame_renderTurn`. Les previews `renderVisualPose` et `renderVisualMove` contournaient cet adaptateur, d'où les rejets après portes ouvertes, indépendamment des sauvegardes. Correctif `44aecacc` + flags linker `86f70d38` : wrappers render-only utilisant **la même projection dynamique des lignes et textures** que le rendu cardinal, sans consommer les frames d'animation des portes ni publier des événements/tours. [CI 38014897652](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38014897652) **SUCCESS** sur `esp32-cyd` et bringup. **Hardware non encore validé** : exiger une ouverture de porte, puis MOVE/ROTATE avec `[VIEWANIM] FRAME` et non `FALLBACK`; garder les protections de rendu et les invariants mémoire.

**Difficulté : un défaut réel de parité RNG potentielle apparaît dans les logs, mais n'est pas encore corrigé.** Capture `incident-20261010-033406-440372-WORLD_BACKEND_DEFER.log` : `MEMBER-ATTACK-PROBE ... producerProbe=1 sprite=220 firstRandHit=177 crit=0 ... rng=ba3b467a`, puis `MONSTERRETAL COMMIT probe=1 sprite=220 firstRandHit=5 crit=1 ... playerHP=30->23 armor=8->1 message="Crit! 14 damage!"` avec le **même FNV RNG de départ**. La fréquence/difficulté n'a pas été modifiée par les commits multislot/capture/inventaire, mais l'issue anticipée de ce coup diffère de l'issue appliquée. Piste technique de haute confiance à prouver : `DoomRPG_randNextByte` appelle `DoomRPG_setRand` à la frontière des 128 octets ; `Random_getRand` utilise `_seed` et `resetRand` statiques **hors** du `Random_t` sauvegardé/restauré par le probe. Un refill pendant le probe change donc un état global qui n'est pas annulé par `doomRpg->random = randomBefore`; le commit peut obtenir un autre jet. NE PAS affirmer que l'état du RNG est exact aux limites de refill avant la correction. Nécessite un jalon RNG distinct avec preuve matériel/logicielle de parité probe→commit et fail-closed. Le watcher PC contient désormais une catégorie `RNG_REPLAY_DIVERGED` qui compare `producerProbe/probe, sprite, firstRandHit, crit` et capture automatiquement l'écart ; validation CI à confirmer pour le SHA du watcher.

**Statut :** consolidation de branche effectuée, builds CI réussis pour les wrappers, pas encore PASS hardware des animations, du soin ou du Notebook ; aucune écriture dans `main` et aucun merge automatique.

## Outil PC de capture playtest — autotest et CI PASS, CYD non instrumenté (2026-10-10)

Branche `agent/esp32-playtest-incident-capture` créée depuis `main` exact `d07a4b0a59c527b1a3792f1c2c38b0f0010affc1`. Outil Python autonome `ESP32/tools/playtest_watch.py` : lit UART via pyserial ou stdin, filtre par préfixes d'incidents réellement actionnables plutôt que chaque mot `deferred`, conserve un contexte hôte borné de 75 lignes avant/20 après, capture immédiatement sur disque, limite à un événement par classe par 45 s, option alerte sonore, snapshot des dernières lignes à Ctrl+C. Aucune modification du firmware, aucun buffer embarqué, aucune écriture SD, aucun freeze/watchdog. Commande : depuis `ESP32/`, `python3 tools/playtest_watch.py --port /dev/ttyUSB0 --bell`, **sans lancer simultanément le moniteur PlatformIO**. Logs sous `ESP32/playtest-captures/` ignorés par git.

Code de l'outil `10d4c42494d83d0daebb5a4c55d9c3f46dab38aa` ; workflow test ajouté `5b40bc05`, documentation et ignore ajoutés ensuite. [CI 38012812860](https://github.com/Kharn27/DoomRPG-RE/actions/runs/38012812860) **SUCCESS** : `py_compile` + `--self-test` du filtre et des extraits, builds normaux `esp32-cyd` et diagnostic `esp32-cyd-bringup` SUCCESS. Pas de validation du capteur sur un vrai flux Serial ou de comparaison d'effets gameplay : **outil hôte, pas un jalon firmware CYD**. Les règles explicites peuvent manquer de nouvelles familles ; conserver le contexte entier sur Ctrl+C ou étendre la classification sur preuve. Cheats et pause native des actions demeurent deux sujets séparés.

## Multi-save PR #207 — P1 death-menu CYD PASS, P2 accepted (2026-10-10)

Code head testé : `0824b4c4adc84e0604e9a0ca74075def23f4f91d`; CI GitHub Actions du head : **SUCCESS**. Le code est inchangé après cette validation, les commits ultérieurs de clôture sont documentaires uniquement.

**P1 (death-menu LOAD)** — **PASS sur CYD normal** : attaque létale après `PASS_TURN`, `[PLAYERDEATH] READY ... load=available`, tap LOAD, `[SAVESLOTS] MAIN-OPEN slots=10 pages=2` puis `[DEATHMENU] SLOT-OPEN ... choice=required`. Pagination `MAIN-PAGE page=2` puis `page=1`, retour `[DEATHMENU] SLOT-BACK`, réouverture LOAD, `MAIN-ARM slot=1`, `MAIN-CONFIRM slot=1`, enfin `[DEATHMENU] DISPATCH ... slot=confirmed`. Le checkpoint V11 du slot 1 est restauré à `pos=1184,352 angle=0`, joueur `34/34`, armure `11/23`, `RESIDENTRESET released=18008 empty=1`, `ENGINESESSION RESUME-VISIBLE`, `shapeData/mediaTexels` inchangés. Aucun chargement automatique du premier slot n'a eu lieu à la première pression LOAD.

**P2 (hidden main selector on restore failure)** — correction défensive revue et **acceptée par l'utilisateur sans reproduction matérielle du cas d'échec tardif**. Le chemin de récupération réussie `MENU_MAIN` appelle `EspNativeGameplaySave_mainSelectorFinish()`; pas de test hardware d'injection d'erreur et aucun checkpoint SD n'a été altéré artificiellement.

**Réserves hors périmètre** : polish final des menus, autres slots et coupure électrique non exhaustivement testés, fallbacks de rendu `WORLD_RENDER`, anomalie `exactHud=NO`, tours monstres différés. Pas de slot AUTO.

## Native SD multi-save — CYD gameplay PASS, navigation accepted (2026-10-08)

**Baseline:** `main` `4554ccd68f7928bd8918ffaf8711d82179f5e587`; branch `agent/esp32-native-save-multislot`, code head `c4f1322509237031bd048c57bb7798036271e06c`. [CI 37835789142](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37835789142): **SUCCESS**. Firmware normal `esp32-cyd`, classic CYD sans PSRAM.

**Hardware evidence:** manual SAVE slot 2 `/DoomRPG-ESP32-slot02.sav` V11 5604 bytes, position 544,1760; after moving and collecting two armor shards, LOAD slot 2 restored exactly position 544,1760, armor 0/20, consumed resources 0, monster state/topology/position/activation. LOAD slot 1 also restored a **different earlier checkpoint** position 1184,352, 36 consumed resources, 12 dead monsters, HP 34/34, armor 11/23; legacy single-save file `/DoomRPG-ESP32.sav` was detected as readable at selection entry. MAPRT `c3882516`, `shapeData=0x0`, `mediaTexels=0x0`, heap8 resident after load 117880/largest8 86004. Session reset logged `released=18008 empty=1`. No save version change, no legacy deletion.

**UI review:** MENU_MAIN LOAD now opens its own ten-slot picker; HUB SAVE/LOAD uses five rows per page. Latest revision separates **previous** (upper) and **next** (lower) chevrons on a right-side column, with disabled states, page number in header, and removes the decorative red vertical stripe. User reviewed the display and called it *better*, accepting it for this milestone with additional Doom-style visual polish **deferred**. This is a visual/acceptance report, **not** a complete new serial trace of both page directions or slots 6..10.

### Complément CYD : slot 8, deuxième page et restauration (2026-10-08)

Traces du firmware normal, après le code `c4f13225` : HUB → SYSTEM → SAVE → `[SAVESLOTS] PAGE page=2 via=right-column` → `ARM slot=8` → `CONFIRM slot=8`. `[NATIVESAVE] SAVE path=/sd/DoomRPG-ESP32-slot08.sav version=11 bytes=5604 pos=1248,352 angle=0 resources=37/43B ... atomic=temp+backup+rename`. Après déplacement supplémentaire et ramassage d'armure, HUB → SYSTEM → LOAD → page 2 → `ARM slot=8` → `CONFIRM slot=8` ; `LOAD path=/sd/DoomRPG-ESP32-slot08.sav version=11 bytes=5604 pos=1248,352 angle=0 playerFNV=eeda091c`, `RESTORE consumed=37`, armor `15/23`, monsters/topology/positions/activation restaurés. La progression plus tardive avait atteint armor `19/23` et n'a donc pas remplacé le slot 8. `[RESIDENTRESET] released=18008 empty=1`, `[ENGINESESSION] RESUME-VISIBLE`, `heap8=117880 largest8=86004`. Ceci valide sur hardware le chemin **page 1→2**, le SAVE/LOAD du slot 8 et l'indépendance temporelle du checkpoint. Le chemin de retour page 2→1 n'est pas attesté par ces traces.

**Anomalies ouvertes, indépendantes du multi-save :** en haut de carte Entrance chargée depuis la progression avancée, `[TURNFRAME] DIAG fail=WORLD_RENDER` et `[VIEWANIM] FALLBACK` se répètent (mouvement et rotations) ; le mouvement logique est commité une fois et le rendu cardinal final continue, mais l'animation intermédiaire est perdue. À analyser dans un jalon render dédié, sans masquer ces fallbacks. Un `[HUB] CLOSE ... exactHud=NO` est aussi observé juste après SAVE slot 8, alors que `hudBottom ... exactBottom=yes` et le gameplay reprend. Investiguer ce décalage du témoin HUD séparément ; ne pas le déclarer PASS visuel exact. `[MONSTERMOVE] DEFER cause=active-order-not-owned` avec 12 actifs reste une dette de gameplay connue, non causée ici par le système de slots.

**Still to test separately:** page 1→2→1 on both selectors with actual hardware logs, slots 6, 7, 9, 10, overwrite confirmation, empty-slot fail-closed, MENU_MAIN BACK, and power-loss atomicity. `AUTO` remains explicitly out of scope pending a genuine original-game trigger audit. No merge has yet been reported for this branch.

# Doom RPG ESP32 — état actuel du port

## Prochain jalon — multi-save SD : 10 slots, AUTO conditionnel (2026-10-08)

Branche `agent/esp32-native-save-multislot`, base `main` `4554ccd68f7928bd8918ffaf8711d82179f5e587`. **Périmètre corrigé avec l'utilisateur : exactement 10 slots manuels au maximum, et pas 20.** AUTO est **conditionnel**, non promis tant que les déclencheurs et la sémantique originaux n'ont pas été audités. Legacy `Game.c` possède `EV_SAVEGAME` (27), qui capture un itinéraire/point d'arrivée, ainsi que `Game_saveState` avec fichiers `Player`/`Player2`; cela ne prouve pas un slot AUTO supplémentaire dans l'interface originale. Ne pas transformer EV_SAVEGAME en autosave arbitraire. Le runtime actuel écrit un unique V11 5604 B sous `/DoomRPG-ESP32.sav` sur la microSD, avec `.tmp`/`.bak` ; partition flash interne raw PAK n'est pas le lieu de stockage. V1..V10 restent lisibles. Préserver l'ancien checkpoint et conserver la compatibilité en lecture. Toute écriture doit être atomique par slot et ne jamais toucher à un autre fichier ; pas de cache des dix sauvegardes en RAM. HUB SAVE/LOAD et MENU_MAIN LOAD doivent sélectionner la même source explicite, avec pagination tactile 160x120 et confirmation d'écrasement. Séparer le stockage borné et l'UI en jalons hardware-testables, et vérifier les chemins LOAD/death/changement de carte avant implémentation d'AUTO.


## Render solid background — REAL-CYD NON-REGRESSION PASS (2026-10-08)

Tested code SHA `0503b08b7bd89a7a50706f9d18cda51fd75679e0`; normal esp32-cyd CI [37790502396](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37790502396) **SUCCESS**. `Render_renderFloorAndCeilingSolidBG` is now defined by the permanent `esp_render_geometry_primitives.c`; generator keeps desktop/bringup source and checks exact legacy function parity. No extra allocator, backing store, or mutable world ownership.

Real classic CYD boot: Render/Game/Canvas = 1532/4/44 B; `shapeData=0x0 mediaTexels=0x0`, MAPRT `c3882516`, first gameplay frame `71ca7465`, cache SMALL-COLD `a9b263f5` and SMALL/LARGE-WARM `20c09fe4`. FORWARD midpoint, both TURN previews, crate transform and Armor Shard pickup, event 88 dialogue/opcode-19 resume, HUB pages and double-confirm SYS EXIT all worked. `[RESIDENTRESET] released=18008 ... empty=1`; final MENU_MAIN `522dc605`, heap8 `164184`, largest8 `110580`, `saveWrite=no checkpoint=unchanged`. These traces prove the **session non-regression only**; no direct invocation of the migrated solid BG function was instrumented, no LOAD or live-monster test, and no pixel-level equivalence proof beyond reported FNVs. Future Render changes need a separate CI and CYD PASS.


> Source de vérité : **main GitHub + code + logs Serial du vrai classic CYD**. État de référence au 8 octobre 2026, `main` : [`60d34d174bed0d4d4e13137f306070b5018c0fa9`](https://github.com/Kharn27/DoomRPG-RE/commit/60d34d174bed0d4d4e13137f306070b5018c0fa9). Les SHA ci-dessous décrivent des frontières testées, pas nécessairement des mesures du commit documentaire courant.

## Render shapeData helpers — real-CYD PASS, merge checkpoint (2026-10-08)

Firmware code `f013172b4164b488b4a46a9dd9af72a22e64e232`, followed by documentation-only `4692f2b781272ba21b430e37c7bf1d8d3da0154d`. GitHub normal/PR CI [37809328500](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37809328500) and [37809337192](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37809337192) **SUCCESS**. Normal `esp32-cyd` on physical classic CYD: 4 MB flash, no PSRAM; Render/Game/Canvas = 1532/4/44 B; framebuffer 160x120 RGB565 = 38400 B. Idle main menu `heap8=159340 largest8=110580`, displayed `522dc605`. Full START→intro→Entrance→MOVE/TURN→crate transform→armor pickup→dialogue event 88 with opcode-19 continuation→HUB SYSTEM→double-confirm EXIT→menu. MAPRT arena `c3882516`; first frame `71ca7465`; cache SMALL-COLD `a9b263f5`, SMALL-WARM/LARGE-WARM `20c09fe4`; runtime gameplay idle `heap8=118288 largest8=86004`. Intro disposal reclaimed 34056 B. Exit `[RESIDENTRESET] released=18008 empty=1`; menu `heap8=164184 largest8=110580`, `[SYSEXIT] session=off resident=empty saveWrite=no checkpoint=unchanged`. `shapeData=0x0 mediaTexels=0x0` remain invariant. No crash or divergence observed.

**Scope:** validates non-regression after normal-production exclusion of legacy `Render_getSTexelOffsets` and `Render_getSTexelBufferSize`, **not** execution of those helpers or exhaustive native texture/sprite parity. No save/load cycle, combat with active monsters, or death was exercised in this final test. The ledger's Berserk tint, deferred visuals and earlier WORLD_RENDER preview fallback issues remain OPEN. Post-test change is documentation-only; branch can be merged by the user after checks.

## ShapeData Render_getSTexel helpers — pending CI/hardware (2026-10-08)

Legacy `Render_getSTexelOffsets` and `Render_getSTexelBufferSize` read `render->shapeData` directly. Their known legacy consumer is `Render_loadTexels`, which allocates map-wide `mediaTexels` and is incompatible with native PAK / compact cache ownership. Generator now retains exact originals for desktop and bringup but excludes both helper definitions from normal ESP32; unexpected linked dependencies fail closed. This removal does NOT certify original texture/sprite feature parity; those remain the responsibility of native decoders. New hardware test and CI required.

## Render_draw2DSprite ABI cut — CYD non-regression PASS (2026-10-08)

Code `580fac411ec3ba19514c112e080f12d7308f4664` (followed by docs-only `90659246638b070ad6a6a91e541a12562020dad7`), normal/PR CI [37805150632](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37805150632) and [37805154165](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37805154165) **SUCCESS**. Real ESP32-2432S028R hardware: 160x120 RGB565 38400B, no PSRAM; `shapeData=0x0 mediaTexels=0x0` at entry, map handoff, and EXIT. MENU_MAIN `522dc605`, MAPRT `c3882516`, first gameplay frame `71ca7465`, cold `a9b263f5`, warm `20c09fe4`. MOVE/TURN, blocked BACK, crate transform, armor pickup, dialog event 88 opcode 8→19, HUB system double-confirm EXIT all work; `[RESIDENTRESET] released=18008 empty=1`, menu heap8 164184 / largest8 110580, `saveWrite=no checkpoint=unchanged`. No crash or abnormal heap decline in this scenario.

**Scope**: real-CYD *non-regression* PASS for excluding legacy `Render_draw2DSprite` and preserving native visuals. Does **not** establish full feature parity of all weapon/overlay flash effects; their parity remains OPEN. No SAVE/LOAD, death, or monster-combat test here. Following documentation commit is docs-only.

## Legacy Render_draw2DSprite retirement — awaiting CI and hardware (2026-10-08)

The old Render 2D sprite path indexes `render->shapeData` and is incompatible with the ESP32 `shapeData == NULL` invariant. Audit found its source definition in `src/Render.c`, no other reference in that file, and production desktop DoomCanvas is already retired. The generator now keeps original desktop/bringup source but excludes the legacy routine from normal production compilation; native sprite and weapon rendering remain unchanged. This only retires an unsafe compatibility ABI, **not** a statement that every original weapon flash/overlay behavior has parity. Require fresh CI and CYD normal-env non-regression before closing the increment.

## Render Berserk ABI cut — CYD non-regression PASS (2026-10-08)

Hardware test of code `b57b0d910c2ca05058bc70387e0306e66e15b2f7` (with subsequent docs-only `6d2026617666c04f495ef54c5b13f748801c75e0`). Normal/PR CI [37803814898](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37803814898), [37803820112](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37803820112): **SUCCESS**. Real classic CYD: intro disposal recovers 34056 B; `shapeData=0x0 mediaTexels=0x0`; MAPRT `c3882516`; FIRST_FRAME `71ca7465`; cache COLD `a9b263f5`, WARM `20c09fe4`. MOVE/TURN, crate, dialog 82 with opcode 19 resume, HUB→SYSTEM→double-confirm EXIT completed. Resident cleanup `released=18008 empty=1`; menu FNV `522dc605`, heap8 `164184`, largest8 `110580`, `saveWrite=no`. **PASS is non-regression only**: Berserk item/effect was not tested, and its red-tint behavioral parity remains OPEN. No LOAD, monsters, or death exercised in this run.

## Render Berserk desktop ABI retirement — pending CYD validation (2026-10-08)

Source audit: `Render_setBerserkColor` reads/modifies framebuffer pixels and drives legacy `SDL_UpdateTexture` / `SDL_RenderCopy`; known original call sites are in `src/DoomCanvas.c`, a retired production TU. The normal firmware must not retain this desktop presentation API: generator now guards the original body as desktop/bringup-only and checks body drift, so any remaining production caller would be a linker error rather than silent reactivation. **This does not implement or certify original Berserk behavior.** The red-tint behavior remains a functional parity item (deferred) until native ownership, trigger and CYD visual proof are established. No gameplay, death fade, framebuffer size, or sprite renderer is changed by this cut.

## Render PR #205 — CYD PASS après correction des guards (2026-10-08)

**Firmware testé** : code `291f99fcdf2e46536d5f941f13e033b16338639c` (suivi du commit documentaire `a70a5835e3f02a64cb60893fd1c8497ccaa95d2d`, aucun changement code). CI du head pré-test : [37801938309](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37801938309) et [37801946460](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37801946460), **SUCCESS**. La correction P2 rend désormais `Render_renderFloorAndCeilingSolidBG` compilable sous le guard de production ; l'algorithme n'a pas changé. La nouvelle compilation et le parcours matériel passent, **sans preuve d'appel direct à cet ABI**.

Log Serial sur classic CYD : Render/Game/Canvas `1532/4/44 B`, framebuffer partagé `38400 B`, `shapeData=0x0` et `mediaTexels=0x0`. Menu initial et final `522dc605`; MAPRT `c3882516`; première frame `71ca7465`; cache SMALL-COLD `a9b263f5`, SMALL-WARM/LARGE-WARM `20c09fe4`. Parcours réel : START → intro → Entrance → MOVE/TURN → caisse transformée, pickup armor, dialogue événement 88 avec opcode 19, HUB → SYS EXIT double confirmation → menu. `[RESIDENTRESET] released=18008 empty=1` ; menu final `heap8=164184 largest8=110580`, `saveWrite=no checkpoint=unchanged`. Aucune régression sur ce parcours. Non couvert par ce test : LOAD, monstres actifs et mort, appel positif de la fonction solid BG. La compatibilité fade legacy reste retirée, son comportement de mort est possédé par `fadeViewport()`.

**Conclusion :** PASS de compilation normale/PR et PASS matériel de non-régression, sur le code ci-dessus ; documenté sans nouvelle modification de firmware. Une preuve fonctionnelle du solid BG exigerait un appel explicite distinct ; ne pas confondre linkage et utilisation.

## Code review PR #205 (2026-10-08)

- **P1**: newline perdu par le stripping du témoin fade : corrigé au SHA `d145acf45601aa2d35050fc8f82b798fd250f5fb`, CI normale et PR vertes.
- **P2**: `Render_renderFloorAndCeilingSolidBG` était initialement placé par erreur sous `#if FIXED_VERSION != 1`, donc exclu du firmware normal. Corrigé au SHA `291f99fcdf2e46536d5f941f13e033b16338639c` : corps original inchangé, désormais placé dans le guard production `DOOMRPG_ESP32 && !DOOMRPG_ESP32_BRINGUP_PROBES`. **Les anciens PASS matériels n'éprouvaient pas ce symbole** ; attendre CI et nouveau test CYD pour ce correctif.

## Render fade ABI retirement — implementation awaiting new hardware test

Legacy call census: `src/DoomCanvas.c` invokes `Render_fadeScreen` in its desktop animation paths (lines 824, 1556); the production ESP32 `DoomCanvas.c` translation unit is retired and its live death animation calls `fadeViewport()` in `ESP32/src/esp_native_gameplay_player_death.c`. Source and the previous real-CYD death log confirm native death fade, but not ABI invocation. The latest increment **removes the production `Render_fadeScreen` export entirely**. Desktop/bringup retain original code; a newly introduced normal firmware caller must fail at link time, not silently revive legacy framebuffer semantics. The preceding native fade implementation was a temporary migration, not needed for equivalent game behavior. Pending CI and real-CYD non-regression of this *new* commit, do **not** call it tested.

## Render fade call witness — real-CYD death path (2026-10-08)

Tested firmware head `d145acf45601aa2d35050fc8f82b798fd250f5fb`, normal esp32-cyd CI [37796616566](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37796616566) and PR job [37796635096](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37796635096) both **SUCCESS**. The one-shot `[RENDERFADE] ENTRY` witness is present in the native ABI implementation; **no such entry appears in the provided death-session Serial excerpt**. The trace does show `[PLAYERDEATH] ARM`, `PHASE elapsedMs=807 fade=begin`, `READY elapsedMs=3027 fade=0 frames=51 input=death-menu`, after ordered monster attack and lethal player state commit. Therefore the **native death fade is hardware-exercised**, but no positive runtime call to legacy-named `Render_fadeScreen` is established. Do not claim that its migrated body is functionally exercised; assess whether the ABI can be retired after confirming its complete caller census.

This run also covers monster crit/hit/miss, active move, hazard touch/pass, door close held across monster turn, and stable observed idle heap8=118288 B / largest8=86004 B. `[TURNFRAME] DIAG fail=WORLD_RENDER` preview fallbacks recur, including moves around 1376,384/448 and strafe at 1397,480; this known gap remains **OPEN**, not a Render fade regression attribution. No full LOAD-after-death coverage in supplied excerpt. Hardware results apply to this exact code SHA; following commit is documentary only.

## Render fade — REAL-CYD death-sequence PASS (2026-10-08)

Hardware-tested firmware code SHA `2e541ab86824099fe2e6e9b73095826154cd9aa1`; normal CI [37793287250](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37793287250) **SUCCESS**. Real CYD: boot / MAPRT `c3882516`, first frame `71ca7465`, cache `a9b263f5` / `20c09fe4`, MOVE/TURN, crate, pickups, dialogs 88+79, door 275, active monster movement and attack, and lethal PASS_TURN all proceed. Player death logs `[PLAYERDEATH] ARM ... fadeMs=750..3000`, `PHASE elapsedMs=804 ... fade=begin`, then `READY elapsedMs=3013 phase=death-menu-ready fade=0 frames=51`. During initial stable gameplay, heap8 remains 118288 B and largest8 86004 B; death-menu heap8 114828 B, largest8 86004 B. No crash observed. **This proves the native death fade path, NOT direct invocation or pixel parity of the newly owned legacy-named `Render_fadeScreen`**. The exact call path still requires an invocation witness. The old `[TURNFRAME] ... fail=WORLD_RENDER` midpoint fallbacks, `[NATIVEFRAME] LEGACY_GUARD→RETRY→RECOVERED` and lack of LOAD testing are not silently cleared by this PASS.

## Functional parity ledger — original Doom RPG vs native ESP32

Status vocabulary: **native-validated** = original behavior reproduced and exercised on hardware; **native-partial** = live behavior with recorded gaps; **disconnected/deferred** = legacy call removed/stubbed but user-visible behavior still to reproduce; **compat-only** = old ABI retired because a separate native owner replaces it; **unverified** = original function exists/migrated but runtime invocation not yet shown. Never use a linker/build PASS alone as behavior parity.

| Original family / behavior | Native state / owner | Remaining proof or missing feature |
| --- | --- | --- |
| World BSP visibility and rendering | native-partial: compact runtime + native wall/plane/sprite renderer | Packed-wall guard recovery and some VIEWANIM WORLD_RENDER fallbacks still occur; regression-path investigation pending |
| Screen floor/ceiling solid fill (`Render_renderFloorAndCeilingSolidBG`) | **unverified invocation**, implementation migrated unchanged | First-session regression PASS SHA `0503b08b`; direct-call witness not recorded |
| Framebuffer fade (`Render_fadeScreen`) | **compat-only, retired from production linkage**; no native ABI export | Death fade **native-validated** in SHA `2e541ab8`; prove whether this specific ABI is actually called |
| Player death fall + fade + death menu | native-partial: `PLAYERDEATH` | Fall/fade/death menu real-CYD PASS; legacy shake and death sound intentionally deferred; test LOAD/RETRY from death menu separately |
| Monster activation, movement, retaliation, attack animation | native-partial: `MONSTERACT/MOVELIVE/RETAL/ATKVIS` | **Imp ranged attacks: CYD PASS (2026-10-11)**; generic projectile/attack sound/message/pain face/shake and movement interpolation parity still open |
| Save/load original world semantics | native-partial: save V11 and read-compatible V1–V10 | LOAD animation fallbacks, loaded live-monster lifecycle and older save coverage remain |
| Original sound/music | disconnected/deferred: `AUDIOINTENT` silent backend | Implement native playback independently; don't revive legacy Sound object |
| Legacy plane-test functions / BSP traversal / map loads | compat-only: production `esp_legacy_render_reject.c`; normal owner native | Reject stubs are not validated positive invocations; any missing original effect must get a native owner, not a fallback |
| Legacy `Render_draw2DSprite` / `shapeData` decoding | **production legacy ABI retired**; native weapon/sprite assets read packed PAK | Weapon/HUB visuals are native; **remaining original overlay/effect parity OPEN**, do not restore map-wide `shapeData` |
| Legacy berserk postprocess (`Render_setBerserkColor`) | **disconnected/deferred**: desktop reference retained; ABI absent in both CYD profiles after generated Render retirement | **Berserk red-tint behavior parity remains OPEN**. Audit original trigger, timing and native HUD/framebuffer owner before claiming reproduction; never silently re-enable legacy SDL texture writes |

Update this ledger whenever a legacy function is unlinked or a corresponding native behavior becomes hardware-validated; historic milestones live in Git, not in 123 separate files.

## PR #277 — Root-B, `DoomRPG_t::errorStr[64]` retiré côté CYD : PASS matériel (9 novembre 2026)

**Code réellement soumis au test** : `cecab8f6d123e0330860398b8d676a823b09a79a`, [PR #277](https://github.com/Kharn27/DoomRPG-RE/pull/277), base de développement `main=99179777b227c3738f3bc6f72359f81e621ec511`. Le buffer d'erreur `errorStr[64]` n'a aucun lecteur natif ; `DoomRPG_Error` possède déjà `char errMsg[256]` local et `vsnprintf`. Retrait du seul `DoomRPG_t` ESP32 normal/bringup/trace ; desktop et oracle géométrique conservent le membre. `DoomRPG_t` **264→200 B** (−64 B structurels), `Render=112`, `Game=0`, `Canvas=40`, total structures affiché **848 B** ; aucune revendication de gain net heap. `graphSetCliping` et sa garde de sécurité intro, fatal/logging, rendu, SDL et PAK intacts. Test hôte `native_root_errorstr_retirement_host.py` : vraies ABI positives desktop/oracle, négatives trois CYD, scan natif fail-closed ; [CI push #42543097197](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42543097197) et [CI PR #42543136956](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42543136956) **SUCCESS**, trois firmwares compilés.

**Vrai CYD `esp32-cyd`, log `device-monitor-261109-021812.log` : 1385 lignes / 164150 octets**, boot inclus (`Engine structs: Render=112 Game=0 Canvas=40 Total=848`, `CORE DoomRPG used=216` avec coût allocation). OPTIONS/VIDEO/LUMINOSITÉ 100→50 persistée ; START, prologue, Entrance `c3882516`, portes/dialogue 26→19, ressources et caisse, premier EXIT ; LOAD V11 slot04, Malwrath sprite322 **3 ripostes triples projectile204 terminées**, mort par attaque hache, drop et pickup, second EXIT. **2× `HEADROOM_OK`** (marges heap8 51904/51092 B), `largest8=86004` en session ; **2× `RESIDENTRESET empty=1`** (`released=18008`), **2× `SYSEXIT MENU-READY`** (frame `1945fafa`) ; `shapeData=mediaTexels=NULL`, zéro panic/WDT observé. **Quatre diagnostics `NATIVEFRAME BOUNDARY-INLINE`** restent présents, non liés de manière démontrée à Root-B. HELP, death/RETRY, SAVE neuf et endurance ne sont pas couverts. **PASS ciblé, code testé figé, suite documentaire uniquement sur cette PR** ; aucun test matériel des profils bringup/trace.

---

## PR #279 — Root-C, retrait du compteur desktop `memoryBeg` : PASS CYD (9 novembre 2026)

**Code testé sur le vrai CYD normal** : `86615771130812a7b92154eada6e712da3695490` ([PR #279](https://github.com/Kharn27/DoomRPG-RE/pull/279)), base initiale `main=0926d0f51713cc39af860d0568957a1568e2c9ad`. `DoomRPG_t::memoryBeg` était écrit une seule fois au boot natif et non lu dans les 350 sources/headers ESP32 ; il reste dans les ABI desktop/oracle mais est retiré de normal/bringup/trace, ainsi que son unique initialisation native. **`DoomRPG_t=196 B` vs 200 B**, somme structures au boot `Render=112 Game=0 Canvas=40 Total=844`, coût enregistré du root `[CORE] DoomRPG used=212` vs 216 auparavant (inclut frais d'allocation). **Gain de 4 B de structure confirmé, pas d'extrapolation de delta de heap général**, de FPS ou de flash. `imageMemory` conserve ses mutations actives dans `esp_doomrpg_image_resources.c` et `graphSetCliping` sa garde de sécurité intro ; pas de changement de PAK, framebuffer, gameplay ni fatal. Nouveau test hôte `native_root_memorybeg_retirement_host.py` : scan fail-closed et vraie ABI négative CYD / positive desktop/oracle ; contrat Root-B 196 B ajusté. [CI du SHA code #42546383792](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42546383792) **SUCCESS** (trois profils et harnais hôte).

**Log réel `device-monitor-261109-224309.log` : 1617 lignes / 207681 octets**, contient le boot ROM complet : SD/PAK OK, PSRAM=0, `[CORE] DoomRPG used=212`, `Engine structs Total=844`. START, intro complète, Entrance, mouvements/rotations, porte275, dialogues 26→19, caisses et prises de ressources, premier HUB/EXIT ; LOAD V11 slot04, porte113, Malwrath322 **trois ripostes à trois tirs** et mort avec drop récupéré, ennemis suivants, secret et second HUB/EXIT. **2× `HEADROOM_OK`** (marges8 30792/29980 B), **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY`** (FNV `1945fafa`), `largest8=61428` en sessions une fois cache MAPFLASH activé (`86004` pendant startup) et `shapeData/mediaTexels=NULL`. Pas de panic, WDT ou erreur fatale. Huit `NATIVEFRAME BOUNDARY-INLINE` observés, connus et non imputables à Root-C ; HELP et death/RETRY non testés. **PASS matériel ciblé ; code du SHA flashé figé**, commits post-test de cette PR docs-only jusqu'à intégration contrôlée du nouveau main, puis CI de combinaison obligatoire avant merge.

---

## PR #282 — Root-D/B : retrait groupé 36 B du root desktop — PASS CYD (10 novembre 2026)

**PASS matériel confirmé sur firmware normal `esp32-cyd`**, avant fusion, code vérifié `d1661f63bb062fbe721972032a9bfc39fd2d866c` ; [PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), [CI combinée #42716960340](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42716960340) **SUCCESS (2 checks)**. Ce commit inclut l'intégration à deux parents de `main=91cdacae0ffd1856b57dc0b91d097f90ef71e01f` ; ne pas confondre avec le premier SHA D/A `7af835d58b7e6b00a33e70a559ade69337fe4a36` déjà validé séparément.

**Retraits ESP32-only** : après D/A `closeApplet` (4 B), D/B protège désormais pour desktop/oracle seulement **6 pointeurs** `entityDef`, `combat`, `hud`, `menu`, `particleSystem`, `sound` (24 B), et **2 scalaires** `errorID` / `upTimeMs` (8 B). `DoomRPG_t` **196→160 B (-36 B)** au total ; structure agrégée `Render=112 Game=0 Canvas=40 Total=808` ; allocation physique de root `[CORE] DoomRPG used=176`, tout concorde. Ne PAS retirer `random` (cadence réelle), `imageMemory` (compteur modifié par les images natives), `graphSetCliping` (garde intro), `player/game` (sentinelles NULL utilisées), `menuSystem/render/doomCanvas` (propriétaires réels). `DoomRPG_FreeAppData` préserve l'ordre de libération des propriétaires vivants ; extraction/test hôte 4096 itérations, garde ABI négative CYD normale/bringup/trace et positive desktop/oracle, inventaire 352 fichiers natifs, et `_Static_assert` Xtensa 32 bits.

**Preuve Serial : `device-monitor-261110-002822.log` (2265 lignes / 283480 octets)** ; ouverture contenant 2 lignes `ALIVE` avant nouveau `POWERON_RESET`, vrai ESP32-D0WD-V3 240 MHz, flash 4MB, PSRAM=0, PAK=241 entrées, framebuffer 160×120 RGB565 et `shapeData/mediaTexels=0x0` sur toutes les frontières tracées. **START → prologue → Entrance**, rotations/mouvements, porte 275, dialogues opcode 26/8 avec reprises 19, caisses transformées et pickups ; icônes miniatures PAK 24×24 non bloquantes **20 SOURCE / 20 START / 20 END**, y compris `crate-loot`. Premier menu **EXIT** propre ; **LOAD V11 slot04 5604 B** avec états du monde restaurés ; porte 113, Malwrath322 avec 3 ripostes en 3 tirs, mort et drop, combat avec autres ennemis, second **EXIT** propre. **6× `MONSTERRETAL COMMIT`**, **6× `MONSTERCOMBAT COMMIT`**.

**2× `RAMBUDGET RESERVE advisory=HEADROOM_OK`** (marges8 **28404 / 27592 B**, DMA 69364 / 68552 B), **2× `RESIDENTRESET released=18008 empty=1`**, **2× `SYSEXIT MENU-READY frame=3721ecf7 session=off resident=empty`**, menu final `heap8=130872 largest8=86004`. **Aucun crash, panic, watchdog, failed ou error fatal**. **19× `NATIVEFRAME BOUNDARY-INLINE`** diagnostiques préexistants, non attribués au Root-D : sujet indépendant, pas une preuve de corruption de ce retrait. HELP et death/RETRY non testés. Le log n'inclut pas un hash de firmware : attribution au SHA conforme à la procédure de flash utilisateur. **PASS matériel ciblé D/B ; le SHA de code est figé**, tout commit restant avant la fusion doit être docs-only ; nouvelle combinaison sur `main` plus récent => CI obligatoire.

---

## PR #282 — Root-D/A : retrait `closeApplet` desktop — PASS CYD, extension groupée en cours (9 novembre 2026)

**SHA code matériel vérifié** : `7af835d58b7e6b00a33e70a559ade69337fe4a36`, [PR #282](https://github.com/Kharn27/DoomRPG-RE/pull/282), issue native root. `DoomRPG_t::closeApplet` conservé sur desktop et oracle géométrique, retiré uniquement de l'ABI CYD normal/bringup/trace ainsi que sa seule écriture native. **Structure DoomRPG 196→192 B** ; boot `Engine structs Render=112 Game=0 Canvas=40 Total=840` ; allocation Root `[CORE] DoomRPG used=208` contre 212. `imageMemory`, `graphSetCliping`, `errorID`, RNG, PAK, rendu, gameplay, SDL, fatal restent inchangés. Gardes ABI desktop+oracle/CYD et scan sources strict ; [CI #42707539803](https://github.com/Kharn27/DoomRPG-RE/actions/runs/42707539803) SUCCESS, premier run rouge seulement à cause d'une assertion du nouveau test matchant la chaîne de commentaire de la `_Static_assert`, corrigée sans retouche du moteur.

**Log matériel `device-monitor-261109-234232.log` : 1409 lignes / 171218 octets** ; boot ROM complet, classic ESP32-D0WD-V3 4MB flash, PSRAM=0, `[CORE] DoomRPG used=208`. START→ST_INTRO→Entrance, déplacements, tirs sur caisse transformée, objets, porte 275, dialogue 26→19, dialogue 8, arme Fire Ext, HUB→EXIT ; LOAD V11 slot04 (5604 B), porte 113, Malwrath sprite322 : **trois ripostes à trois tirs**, trois attaques joueur, monstre mort 11→0, drop medkit, deuxième HUB→EXIT. **2× HEADROOM_OK (marge8 30796/29984 B), 2× RESIDENTRESET released=18008 empty=1, 2× SYSEXIT MENU-READY FNV=1945fafa**, largest8=61428 dans gameplay et 86004 au menu, `shapeData/mediaTexels=NULL`, aucun panic/WDT/fatal. **10× NATIVEFRAME BOUNDARY-INLINE**, préexistants et non attribuables à Root-D. HELP/death/RETRY non exercés. **PASS seulement pour Root-D/A et le SHA testé**. L'utilisateur demande d'**étendre le retrait sur la même PR/branche #282**, sans multiplier les PR de 4 B : toute modification code ultérieure nécessite un nouveau test du firmware normal avant fusion. Aucun merge Root-D demandé.

---

## Règles fondamentales

- Cible : ESP32-2432S028R classic CYD, ESP32-D0WD-V3 à 240 MHz, flash 4 MB, **0 PSRAM** ; ILI9341 320×240, XPT2046, microSD.
- Framebuffer partagé : **160×120 RGB565 (38 400 B)** ; présentation nearest-neighbor ×2.
- Source des assets runtime : **`/DoomRPG-ESP32.pak`** sur SD. `/DoomRPG.zip` est un input de génération/référence, **pas** un backing store runtime.
- `shapeData == NULL`, `mediaTexels == NULL`. Ne pas réintroduire de décompression carte entière, de tables de texels globales, ni de graphes d'entités desktop.
- Architecture pérenne : catalogues/parsers natifs → `EspMapRuntime` immuable compact → petits états mutables possédés → moteur événementiel → gameplay et rendu natifs.
- Desktop/J2ME = **spécification comportementale**, jamais l'architecture mémoire imposée au CYD.
- Le redraw doit suivre les événements, et non une boucle vidéo fixe optimisée prématurément.
- Lire aussi [`ARCHITECTURE.md`](ARCHITECTURE.md) (contrat durable) et [`DOCUMENTATION.md`](DOCUMENTATION.md) (utilisation/build).

## Frontière hardware actuellement validée

| Élément | Dernier témoin CYD observé |
| --- | --- |
| Build normal | `esp32-cyd` ; dernier CI production P1 : [37775947093](https://github.com/Kharn27/DoomRPG-RE/actions/runs/37775947093) SUCCESS |
| SHA code hardware P1 | `cccd26d1e3560d1948db3004805d4c8d1a8317a2` |
| Structs Render / Game / Canvas | 1532 / 4 / 44 B |
| Main menu framebuffer FNV | `522dc605` |
| MAP_INTRO / native arena FNV | `c3882516` |
| Première frame gameplay FNV | `71ca7465` |
| Sortie SYS, session libérée | `[RESIDENTRESET] released=18008 empty=1`, journal dialogue : 1036 B |
| Heap8 après retour au menu (échantillon P1) | 164184 B ; largest8 110580 B |
| État PAK / mémoire | invariants shapeData/mediaTexels NULL aux frontières observées |

Ces chiffres **ne sont pas** une promesse universelle pour toutes les cartes ou séquences d'interaction. Les FNV du cache renderer ont changé lors du rétablissement de `FIXED_VERSION=1` : SMALL-COLD `d4151456→a9b263f5`, SMALL-WARM/LARGE-WARM `efb3a31b→20c09fe4`. Il n'y a **pas** de preuve d'équivalence pixel à pixel pour ces caches. La graine RNG varie entre boots.

## Frontières natives et propriétaires actuels

### Storage et cartes
- Backing PAK indexé et accès bornés SD/offsets ; catalogues natifs.
- `EspMapRuntime` compact immuable, accessors sémantiques sans allocations ; `EspMapState`, scripts, lignes/textures, automap et topologie sprite possédés explicitement.
- Identité carte via catalogue ; une nouvelle BSP **ne doit pas** nécessiter un renderer ou un moteur dédié par niveau.
- Les scripts/événements mutent des états explicites, avec rejet des cas non supportés et rollback là où requis.

### Gameplay et UI
- Intro et premier rendu, menu principal tactile, Help/Options, START new game, LOAD checkpoint natif, HUD/HUB, interactions, portes, pickups, armes, ennemis, mort joueur, changement de carte et checkpoint natif ont des chemins ESP32-native.
- Sauvegardes : le format V9 inclut la topologie et l'état spatial monstres/destructibles ; la compatibilité V8 est ciblée (ne rejoue pas arbitrairement les scripts).
- Les parties gameplay vivantes ont leurs propres propriétaires : actions joueur, mouvement/attaque des monstres, état du monde, rendu, feedback et save/load. Ne pas rétablir les structures desktop comme autorité.
- Détail des invariants de modules : [`ARCHITECTURE.md`](ARCHITECTURE.md).

### Menu de mort — candidat graphique, hardware à confirmer

- Refonte limitée à la présentation : palette industrielle et polices HUB
  partagées, titre rouge, quatre cartes alignées avec indications d'état.
- LOAD actif en ambre avec checkpoint ; sinon `NO SAVE`. Junction/Retry/Main
  restent fail-closed et affichent `NOT AVAILABLE`. Aucun nouveau backend.
- `MAIN MENU` du menu de mort est distinct du retour `SYS → EXIT TO MENU`
  fonctionnel du HUB. Ce dernier est inchangé par la refonte graphique.
- Chute, fondu, admission à 3000 ms et dispatch LOAD conservés ; pas de nouvel
  asset, framebuffer ou état permanent. Propriétaire de mort : toujours 28 B.
- Build local `esp32-cyd` : PASS, RAM statique 45056 B / flash 774713 B.
  Test host `test_death_menu.c` : PASS, timing, rendu, hitboxes, guards et routes
  avec backends mockés ; aperçu du vrai painter inspecté avec/sans sauvegarde.
- Validation CYD du nouvel aspect et du LOAD après mort encore à faire, selon
  le protocole de [`DOCUMENTATION.md`](DOCUMENTATION.md#présentation-du-menu-de-mort).

### Render — frontière de désengagement en cours
- `Render_t` 1532 B ; aucun retour des gros membres historiques.
- Le normal `esp32-cyd` a les propriétaires permanents `render_startup_bridge.c`, `esp_render_geometry_primitives.c` et `esp_legacy_render_reject.c` pour les familles déjà migrées.
- `Render_initColumnScale`, `Render_cullBoundingBox`, `Render_transform2DVerts`, `Render_clipLine`, `Render_clipVertex`, `Render_projectVertex`, `Render_occludeClippedLine` sont natifs ; calcul fixed-point `FIXED_VERSION=1` restauré pour la parité legacy.
- `Render_findEventIndex`, `Render_relinkSprite`, `Render_renderBSPNoclip` et trois fonctions plane-test sont retirés du production legacy, via des compatibilités **fail-closed** là où nécessaire. `Render_freeRuntime` a un propriétaire natif.
- Depuis le jalon b941048, Render.c n'est plus généré/compilé dans aucun profil CYD : la cartographie a prouvé zéro code lié en normal et seulement sept primitives géométriques bringup, désormais fournies par l'owner natif existant.
- Les références desktop restent hors firmware pour les tests différentiels ; les builds normal/bringup passent. Le normal chargé est strictement identique dans la comparaison locale ; le binaire bringup change, sans PASS matériel revendiqué.
- Les validations de retrait sans appel effectif sont des **PASS de non-régression**, pas des preuves que les stubs ont été invoqués.
- `SYS EXIT` éprouve le reset résident natif ; il ne prouve **pas** l'exécution directe de `Render_free` / `Render_freeRuntime`.

## Limites et risques à ne pas effacer

- Le chemin **LOAD → aperçu d'animation de déplacement** possède encore un fallback connu ; la séquence monstres actifs après LOAD demande une validation dédiée.
- Les derniers tests Render/P1 fraîche session **ne couvrent ni LOAD, ni attaque/mouvement de monstres vivants**.
- En cache packed-wall, le chemin `[NATIVEFRAME] LEGACY_GUARD → RETRY → RECOVERED` a été observé ; comportement de récupération bornée, pas preuve de correction complète.
- Le dernier test HUB a rapporté `exactHud=NO` pour bandes haut+bas combinées, `exactBottom=yes` ; recomposition de la barre supérieure reportée au redraw.
- Une réussite CI ne remplace **jamais** un PASS Serial du vrai CYD. `esp32-cyd-bringup` n'est pas la référence de RAM production.

## Prochaine direction

Poursuivre le **désengagement de Render** par **famille de fonctions** : auditer les appels réels, comparer au comportement legacy, assigner un propriétaire permanent, fail-closed pour l'incomplet, instrumenter un probe borné, CI normal et preuve matérielle avant d'étendre la frontière. **Aucune nouvelle famille Render ne doit être activée en bloc.**

## Source de l'historique

Les anciens 123 rapports `MILESTONE*.md` ont été supprimés du HEAD pour éviter duplication et fausses informations courantes. Ils restent dans Git au [commit de base documentaire `60d34d174bed0d4d4e13137f306070b5018c0fa9`](https://github.com/Kharn27/DoomRPG-RE/tree/60d34d174bed0d4d4e13137f306070b5018c0fa9/ESP32) et dans les PR/commits antérieurs. Le présent fichier décrit **ce qui est valide maintenant**, non l'ordre des travaux.

---

## PR #247 — extraction de sinTable hors Render_t : PASS matériel (3 novembre 2026)

Branche unique `agent/esp32-render-extract-native-sintable`, commit firmware testé `ebf893280db1f91dc81584894b1b41145fa97809`, base initiale main `653cae0695bc0a9cabd6fa12cfa31cfde0147764` ; PR [#247](https://github.com/Kharn27/DoomRPG-RE/pull/247) (non mergée). Le main a ensuite avancé indépendamment à `b9c49239857309308051196d7ad95f1b02140a99` via #248 orientation ; ne pas rebaser le firmware testé pendant clôture. `Render_t` **1228→204 B (−1024 B, −83,39 %)** via transfert exact de `sinTable[256]` à `EspNativeTrig` BSS, toujours chargé depuis `/sintable.bin` PAK, aucun gain RAM net de 1 Ko affirmé. CI du code [push 41545296838](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545296838) et [PR 41545347712](https://github.com/Kharn27/DoomRPG-RE/actions/runs/41545347712) SUCCESS (normal/bringup/trace+hôte). Test CYD `esp32-cyd` START/intro/Entrance et LOAD slot04 V11 : `FIRST_FRAME=71ca7465`, `MAPRT=14095/c3882516`, dialogues88/89/79 avec opcode19, porte275+fermeture différée, pickups/flash, CROSS ; LOAD FNV monstres/topologie/position/activation `beaeaccc/50e16fe3/e2a9d90a/df419482`, porte113, Malwrath322 11→7→3→0, **2 ripostes triples projectile204 totalement drainées avant commit**, medkit droppé puis ramassé, secret +5XP, deux retours menu propres. Heap8 menu/START prime/LOAD prime/EXIT **153264/112976/112160/158108 B** (delta 0/−8/−12/0 vs #246C), largest8 **86004/110580**, 2 HEADROOM_OK, **2× RESIDENTRESET released=18016 empty=1**, **2× SYSEXIT MENU-READY 0f2c9fc3**. Invariants shapeData/mediaTexels=NULL. Retour utilisateur « wow 83% !!! Et bah on le sent meme pas !!! Trop bien ». Boot omis de l'extrait : Render=204 garanti par assertion/CI mais non lu sur Serial, aucun CORE used mesuré dans ce log. Aucun SAVE neuf, audio, endurance, toutes cartes, ni smoke test de combinaison avec #248. Diagnostics BOUNDARY-INLINE et x marqueur projectile204 préexistants. **Code gelé après ce PASS ; commits suivants docs-only ; pas de merge automatique**. Rapport [MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md](MILESTONE_PR247_NATIVE_TRIG_RENDER_EXTRACTION.md).


## GAME-PICKUP — PR #384 : ramassages non bloquants, clignotement conservé, CYD PASS (18 novembre 2026)

[PR #384](https://github.com/Kharn27/DoomRPG-RE/pull/384) ; [rapport matériel](MILESTONE_PR384_GAME_PICKUP_REDRAW_COALESCING_CYD_PASS.md). Code testé `1bbdb594575dc3fad343890e3c250ffac0838cbc`, double CI SUCCESS ([PR](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44407422338), [push](https://github.com/Kharn27/DoomRPG-RE/actions/runs/44407410447)). Log matériel `platformio-device-monitor-261118-231034.log` : 2423 lignes / 313226 B / SHA256 `9aeeecc8fd5413c028c468866721ab79021e78d3350fa0eede76d7a1b0e0ad35` ; **20 pickups, 20 miniatures 3×105ms, 19 redraws ordinaires coalescés (13 satisfaits par frame normal + 6 rattrapages au repos), un seul redraw synchrone volontaire première arme/dialogue** ; 2 EXIT propres, LOAD V11, musique 0 underrun/recovery, pas de WDT, RAM/NULL invariants conservés. La source du gain de fluidité est une présentation BSP redondante en moins par ramassage et une sortie Serial normale bornée ; la miniature clignote de nouveau, avec priorité à l'input et FIFO bornée. 30 `AUDIOINTENT OVERFLOW` **hors scope** : [issue #377](https://github.com/Kharn27/DoomRPG-RE/issues/377). Seule la documentation a changé après le test matériel. `main` a évolué avec #385 avant fusion : CI du merge ref combiné à revalider.

## GAME-AI-14 A2 — PR #471 shared explosion owner: scoped CYD PASS (27 November 2026)

[PR #471](https://github.com/Kharn27/DoomRPG-RE/pull/471), [evidence and limits](MILESTONE_GAME_AI14_A2_P1A_BLAST_SOURCE_PENDING_HOST.md). Firmware `1f46c99c25d7ad4774fd60ea572e04f8d37d0d13`, double CI SUCCESS. Shared coordinate radius, ordered per-cell RNG/monster splash, terminal player death at any blast ordinal, transient visual shake, unified trapped-crate/barrel origin, inert line/sprite classification. Sector1 slot10 material non-regression: 3 barrels / 3 collateral kills (+19XP), including moved sprite8 at tile518; 6 shake paints, 42 SFX, zero audio overflow/drop/underrun, minimum ALIVE heap8 48740B, clean EXIT. Prior Entrance P1h material first-blast lethal chain PASS. Direct subtype8, crate trap, newly admitted inert families not individually witnessed on CYD; mixed special deaths/radial weapons remain gated (#442). No PAK/SAVE format change, no new post-test code; no claim of full parity.

