# COMBAT-MULTILOOP P1 — Chaingun direct player attack (PENDING CI/CYD)
Issue #491. Base main `6b37623908a45da6310779bb1083278bb450ba08`. Original CYD log 261201-010130: seq16 barrel weapon4 three rolls, ammo73->70; seq17–21 sprite202 correctly traced but deferred; seq23 shotgun kill.

## Design
Legacy Combat.c wpinfo[4] = three shots, 150ms attack / 75ms idle; no projectile for weapon4. Existing native CombatMath already rolls all three on the same initial monster stats, aggregates HP/armor damage and promotes crit only on first roll. One ammo transaction (3), one target transaction, one XP/drop consequence, one normal enemy turn. Two preview attack/idle pairs use the current standing preview renderer (no automap/activation publication), old target state, single framebuffer; third attack is existing authoritative render. Shot audio 5048 published at each physically confirmed pose, cooperative audio pumping with existing task and timer. Hold measured after physical present, so LCD/render latency is additive. No new persistent owner, allocation, buffer, task, timer, PAK format or music transport. HP/pain/death feedback aggregated on last pose, not per-hit visual parity. As with other existing transactional presentations, a heard or displayed preview is irreversible on later rollback; gameplay snapshots restore on failure. Existing special-death admission remains fail-closed; Kronos multi-loop teleport explicitly deferred. Plasma (projectile200), radial and familiar families not enabled.

## Gates
Host source/actual presentation helper oracle: preview pose order, two lead sound intents, 150/75ms holds, final 150ms hold, every failed/nonpresented preview and weapon-arm failure, invalid loop/weapon rejection; byte-exact inverse restores base combat blob and existing SDL-F25 chain. Full transaction, actual render, SFX and hardware remain unverified until CI/CYD. No local PlatformIO claim.

## CYD test after CI
Normal esp32-cyd. LOAD Sector1 slot before Chaingun pickup or already owned. Fire on live non-special monster at 1–3 tiles; observe 3 muzzle poses and 3 cues, HP result, ammo delta exactly 3, one enemy turn. Exercise survivor, kill and miss if possible; also try barrel and shotgun. If ammo <3, no successful burst. Logs: READY directWeaponMask=3f, ARM weapon=4, CHAINGUN SHOT 1/3 and 2/3 phase=preview, ROLL loops=3, SHOT 3/3 phase=commit-frame, COMMIT once, PLAYER_ATTACK once. Check audio drops/underruns, heap and NULL invariants. Test clean exit; no merge until verdict. No music/SFX-only changes (#427).

## P1 CYD FAIL → P1b correction (1 décembre 2026)
Log `platformio-device-monitor-261201-085412.log`, 1669 lines; READY mask=3f line276; weapon4 ammo73 line1615. Five admitted attacks seq71–75 on Phantom sprite83 subtype4 distance1 HP3/6 armor0/3 all fail WORLD_RENDER before first shot, then rollback; no shots committed. Existing Shotgun seq54/56/68 succeeds. Cause: P1 called raw EspNativeGameplayFrame_renderAmbient instead of scoped EspNativeDynamicLineRender_renderAmbient; opened doors (checkpoint open3, subsequent door mutations) invalidate the historical closed-only preflight. The existing dynamic-line facade owns mutable line/texture reads and closes scope on failure. P1b replaces BOTH lead-frame calls, leaves combat admission and transaction unchanged. Oracle compiles actual facade begin/end plus production Chaingun helper with a stub world rejecting raw opened-door renders; tests success, failure, nonpresent, adapter fault and nested rejection, checks exact inverse. No subtype-specific workaround. CI/CYD pending.

## P1b — CYD PASS (1 décembre 2026)
Firmware contextual `b4e918d3919f0ee8cd3ecf97ff18edaea15534d6`; capture `platformio-device-monitor-261201-091205.log` SHA256 `6b0087c0bd82fc77b9a52284808b394f14c69da691b82c8ba2c6c9520689a671`.

| seq | sprite/subtype | distance | HP | armor | ammo | hits | turn |
|---|---|---:|---|---|---|---:|---:|
|74|83/4|3|6→0|3→0|70→67|3|57|
|75|82/0|3|7→0|5→0|67→64|3|58|
|76|99/5|5|10→6|4→1|64→61|3|59|
|77|99/5|4|6→0|1→0|61→58|3|60|
|78|84/0|2|6→0|4→0|58→55|3|61|
|81|113/3|2|8→0|4→0|55→52|3|64|

Log lines 1663–1949: 18 presented shots, 18 matching SFX5048 starts/ends, one commit and one ordered attack turn per burst; 5 death settles, one pain, 4 live drops. No WORLD_RENDER/CHAINGUN rollback. Barrel seq19 (754–819) 3 rolls, 73→70, two radius kills and one turn; shotgun seq61, axe seq89/90 survive/kill. Gameplay final line2326: underruns=0 recoveries=0 gapsOver90us=0, maxPublishGapMs=418; audit line2327 queueOverflow=0 consumerCursorGap=0 audibleSfxDropped=0 sfxPlayedTrack=81 sfxRejectedTrack=0 handoffDiscarded=3. Entry heap8=48616 largest=34804; exit MENU-READY line2354 checkpoint unchanged. P1b accepted for tested ordinary families; no claim all subtype coverage, full miss/low ammo or acoustic/visual fidelity beyond logs. Existing post-test CI failure RC11 allowlist (runs 46602986079/46602978676): authorize exactly the two scoped calls inside chaingunPresentLead; no raw-leaf expansion. This follow-up touches tests and docs only. Full CI pending.
