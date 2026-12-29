# CYD Test Runner — permanent guide

Current registry: 33 suites / 123 cases at main b0b293f (counted from source descriptors). The source registry and suite descriptors define current case counts; historical FULL counts are not current. Detailed in-tree protocols and measurements: [test-runner technical records](reference/test-runner.md).

## Registered coverage (source census, not new hardware PASS)

| Family | Suites and case counts |
| --- | --- |
| Map/source | bsp_catalog 13, runtime_replay 13, resident_rollback 11 |
| State and turns | save_isolation 10, live_session 3, live_turn 1 |
| Scripts | scripts_entry 1, scripts_sprite 1, scripts_cursor 3, scripts_pose 2, scripts_preview 2, scripts_dialog 13 |
| LCD | lcd_endurance 1, lcd_owners 1, load_ui_rgb 8 |
| Mission and world | mission_stats 1, mission_storage 1, mission_reload 2, mission_pickup 1, mission_crate 1, mission_monster 1, mission_secret 1, pickup_blink 5, subtype10 1 |
| Audio | audio_native 4, audio_pdm 1, audio_pdm_worker 1, audio_pdm_resident 4, audio_sd_gate 1 |
| UI | credits_scroll 2, level_up_ui 3, arsenal_ui 4, inventory_ui 6 |

The registry order is [src/cyd_test_registry.cpp](src/cyd_test_registry.cpp), not the
family grouping above. A two-FULL run of this registry schedules 246 cases;
the previous 244/244 qualification was for the earlier 122-case registry.
`scripts_dialog` comprises four dialog cases and nine indexed GIVEMAP cases.
A registered case may have multiple internal assertions; no extrapolation to
whole-campaign or physical audiovisual parity.

## Run
Build/upload esp32-cyd-test-runner or esp32-cyd-test-runner-inverted (same suites; panel profile only). Original DoomRPG-ESP32.pak on SD. No checkpoint. Serial 115200. Tap named suite or FULL REGRESSION; the registry defines the current cases. Return menu after safe cleanup, park/reset after unsafe cleanup. FULL never implies unregistered coverage.
Report:
```sh
python ESP32/scripts/cyd_test_report.py capture.log --sha <full-clean-commit> --profile inverted --min-full 2
```
Exit 0 only for complete PASS capture; JSON summary; add --require-suite renderer_x or --require-suite scripts_x when those suites are migrated. --min-full 0 for an individual suite. Do not concatenate separate boots. Capture starts at BOOT. SHA dirty suffix is deliberately rejected for acceptance.
## Add a suite
In a separately guarded .cpp/.c, implement setup(ctx,id), step(ctx,id), teardown(ctx,id), with private bounded static context. Append descriptor in cyd_test_registry.cpp; unique lowercase [a-z0-9_] name, label <=17 ASCII characters, 1..254 stable case IDs, explicit mode, deadline <2^31 ms. No menu changes. No heap allocated by runner. Registry validates before execution; ordered full selection; independent suite callback context, observer gets only its own context. Setup PASS enters step; step AGAIN yields until next main loop; PASS/FAIL/SKIP terminate; teardown always runs including partial setup and timeout. Return zero on unsafe owner handback; common memory guard also parks. Cooperative deadline cannot interrupt hung synchronous code, existing watchdog authoritative. Never block waiting for human input. Per-case and run minima are sampled, not continuous. Preserve old assertions; never report PASS for skipped cases.
## Ownership
runtime-only: reuse CydTestFixture_inventory/acquire/matches/release, strict SD PAK lease and 13-map witnesses; release only acquired state, do not call production gameplay or mutate immutable arena. The runtime adapter checks native source scripts without effects; not a live transaction. Real renderer adapter uses production renderer APIs and separate resolution-specific frame fingerprints. RES60 remains separate; inherit/compose diagnostic flags only after adapting its resolution profile, never impose 192x144 on main.
live-gameplay: separate adapter with explicit session/root/audio/mapflash ownership, real native session startup at controlled map/spawn, snapshots + rollback and teardown on every exit. No existing save/checkpoint; isolate persistence into dedicated test files, prove user saves untouched. Use actual scripts/event owners, retain #496 live assertions and WAIT/presentation/audio semantics; do not treat source-only checks as execution.
For all adapters: TNR for each defect, include negative tests, retain historical fingerprints, exact source tests and hardware evidence. New symbols/state guarded by DOOMRPG_CYD_TEST_RUNNER; production ELF excludes diagnostic implementation. CI builds both variants; no code or data in production from the runner. Exact production cost comparison beyond symbol exclusion remains pending.


## Resident and live session contracts

### Resident rollback
New resident_rollback suite: 11 playable/event-bearing BSPs (IDs 1..10,12), actual EspMapResidentLifecycle owner set and entity metadata, independently checked immutable arena, native script snapshot/mutation/rejected foreign restore/exact byte rollback and resident snapshot equality. Items/Endgame remain immutable-only cases because the production resident owner explicitly requires nonzero event/bytecode/string counts. Test-only release of catalog acquired from empty; no root/gameplay/audio/config/save startup. No checkpoint; no actual dispatch, no live-gameplay claim.  Use --require-suite resident_rollback. Scope of this resident-only adapter: storage and live gameplay are covered by separate registered suites.

### Diagnostic storage namespace
SAVE/LOAD TU and native config TU use compile-time isolated /CYDTEST-slot01..10.sav (+.tmp/.bak), /CYDTEST.cfg (+.tmp/.bak) and no legacy fallback. Diagnostic-only guard rejects every other exact path before exists/open/remove/rename, including both rename sides; production branches retain their original literals and direct SD calls. Never use raw SD for persistence in adapters. The 10-case save_isolation suite invokes the actual save owner slot selector/preview and real SD marker temp->primary->backup transaction, rejects invalid save preview, verifies marker, occupied/empty, and removes only newly owned paths. Preexisting diagnostic files are refused and preserved; if a reset leaves residue, inspect/remove only the explicitly reserved test slot files before retrying. The original marker test alone does not establish valid checkpoint restore or physical config writes.  Use --require-suite save_isolation. Production no diagnostic paths/symbols per CI.

### Live session lifecycle
CydTestLive_boot uses the actual root/layout/prerender/render/mappings startup and production menu-compatibility handback once before the runner baseline; no intro, checkpoint, native config load or physical audio producer. The core is intentionally process-lifetime (one-shot init). CydTestLive_begin(ctx,map,nowMs) acquires the exclusive empty-world lease, validates pinned source, starts production resident owners and the real original header spawn + entry/rotation/facing/HUD routes, configures the actual session. A failed begin can own partial state: ALWAYS release(ctx). poll(ctx) drives the production composed coordinator until active; adapter owns actions after PASS. It does not poll physical taps or service audio. release(ctx) resets session, resident and spawn owners in dependency order, clears route/audio intents, releases the owned catalog, requires global world idle. No foreign session is torn down. Do not retain runtime pointers across release. All cases share process root/RNG identity, not a new process seed per case. Historical P5a startup scope was original Entrance/Junction; no bypass for unsupported entry opcodes and no hardcoded frame hash (ambient timing). Exact player credits mutation+rollback, real frame witness and handback. This startup-specific witness does not itself establish gameplay actions or audio; separate registered suites exercise those owners.  Root bootstrap now required before menu. Save/config namespace still in effect.

P5a review: CydTestLive_service(ctx) exposes the same gated composed coordinator for adapter-owned actions after startup PASS; no duplicate coordinator callsite. It does not inject actions, service audio, or claim successful map transitions. Poll is startup-specific and retains its exact source witness. Dispatch adoption requires the exact OK enum, not truthiness.

P5b TNR: the P5a Junction activation passed but retained 7024 B on return; diagnostic lease now explicitly frees the lazy weapon workspace (only if not busy) and suspends the optional read-only SD BMP handles. The ordinary production cache policy is unchanged. Global idle includes both owner predicates; LIVE-RECLAIM logs separate heap deltas, parser requires both idle witnesses, original memory limits unchanged.


## Integration and acceptance

Use the actual classifier geometry and exclusive live owner. Queue world actions through the native semantic queue and service the composed coordinator; assert effects and consumed sequence, not merely admission. Keep RNG process-lifetime unless a bounded explicit lease restores it. Preserve all existing suite witnesses, negative tests and deadlines. Extend the reporter alongside new suites. Never weaken a test to make CI green. Audio adapters require explicit worker/reader/IRQ/ring/file/DAC handback before releasing resident owners. LCD transport witnesses do not establish optical parity or GRAM readback. Production gameplay and physical audio acceptance remain separate.

## Historical hardware qualification

### P7 — 15 December 2026

[PR #538](https://github.com/Kharn27/DoomRPG-RE/pull/538), refs #500, [qualification et mesures ELF/BIN](reference/test-runner.md). Firmware testé `98931c38d2cdc4677c3bf5fe4e74ad0aa4160a78`, profil `esp32-cyd-test-runner-inverted`, un seul boot, deux FULL : **244/244 PASS, 0 FAIL/SKIP/UNSAFE**, 32 suites / 122 cas stables. 244 CLEAN memory=1 ; 122/122 restitutions heap exactes au second FULL (plateau 112052 B). Heap minimum échantillonné 46832 B, largest minimum 36852 B, stack HWM minimum 1516 B. Double CI et audit liés SUCCESS (49408875416/49408885886/49408875658). Gains BIN réels 12320 B Classic / 12304 B Inverted, marges 12752/12720 B ; production RAM/BIN delta 0, seules identités SHA attendues en rodata. Contrôle indépendant du log complet : registre exact, ordre, délais, gardes, syntaxe 1181 W1 et témoins ciblés UI/STORAGE ; exécution du validateur Python officiel non attestée dans cet environnement (sources GitHub accessibles séparément du log). Portée limitée aux suites enregistrées sur panneau Inverted ; pas de claim de full game parity, ni de qualification physique Classic. Post-test documentation only.


Earlier qualifications, suite-specific protocols, measurements and exact witnesses are retained in the in-tree test-runner records linked above. Inspect the current suite source and reporter before using historical protocols.
