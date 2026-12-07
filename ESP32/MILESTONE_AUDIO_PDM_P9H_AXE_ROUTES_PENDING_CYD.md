# AUDIO-PDM P9h — axe route audit (normal CYD PASS in exercised scope)

Base main 06d5562b6c83f400306922c38246d75869efb771. P9f normal inverted log platformio-device-monitor-261207-155312.log, embedded SHA 93add15475bda4354f9ed76d852c6313af70a585: 1,547,520 gameplay frames, 3224 TX, zero DMA overflow/errors/short writes/SD wait misses/reserve empty and all four worker drop reasons zero. Two mix limiter interventions, zero final clipped samples. Axe vs enemy resource 5136 published and admitted twice (intent 27 and 30, 3840 source frames each); jammed door action 113 line201 event72 commits without publishing 5044. Title cooperative overflow1 remains separate PR #520.

Desktop Combat_playerSeq: axe vs type1 enemy = 5136, otherwise 5044, priority5 even when damage/hit fails. DoomCanvas SELECT with no usable target = 5065 priority2. Native enemy normal and death-blast routes already correct; native barrel/trapped-crate cue already uses weapon resource at visible attack frame priority5. P9g adds jammed door 5044 after successful transaction, before settle. P9h makes ordinary crate axe audible even on committed no-effect, priority5, excludes already sounded trapped crates; other weapon crate policies unchanged. Restores generic no-use cue only after successful feedback present. No RNG/world/turn/memory ownership, mixer, asset or profile change. No new test profile: extend existing audio_pdm_runtime_host.py. P9g push CI 47848158422 failed frozen SDL-F27 action-body hash after earlier host tests; exact inverse added for P9g/h source deltas before older inverses, immutable historical hashes preserved.

One normal inverted CYD pass: Entrance axe vs monster, ordinary crate (including range miss if practical), jammed door, barrel/trapped crate if encountered, empty/wall SELECT; confirm 5136/5044/5065 respective cues, no duplication, door opens, clean exit. Do not claim physical acceptance until log. Existing targeted AUDIO NATIVE / AUDIO SD GATE and final FULL remain planned after parallel credits integration. No local PlatformIO claim, no merge.

## Physical acceptance — 7 December 2026

Exact embedded firmware `4e8ed66a4724eab3c3bb52056e2858a1533d023a`, normal esp-cyd-inverted, log `platformio-device-monitor-261207-161406.log` (3193 lines in local capture). User acoustic acceptance: “Ca m'a l'air clean tout ca :)”. Push CI [47850370156](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47850370156) and PR CI [47850381747](https://github.com/Kharn27/DoomRPG-RE/actions/runs/47850381747) SUCCESS on tested SHA; SDL-F27 immutable-body oracle restored. Main verified unchanged at 06d5562b6c83f400306922c38246d75869efb771; PR #521 remains draft, no merge authorization.

Fresh Entrance after full credits/story, one POWERON_RESET, SOUND ON. Exact action / audio intent pairs:

| Route | Action seq | Intent seq | Resource / priority |
|---|---|---|---|
| Enemy hit | 84, 151 | 27, 70 | 5136 / 5 |
| Jammed door (lines 201, 413, 449) | 102, 148, 175 | 38, 63, 91 | 5044 / 5 |
| Ordinary crate BREAK_REMOVE (sprites 82, 11) | 187, 215 | 94, 102 | 5044 / 5 |
| NOTHING_TO_USE | 162, 163, 164, 165, 213 | 85, 86, 87, 88, 101 | 5065 / 2 |

All 12 have exactly one matching PDM-CORE0 CUE witness (source frames 3840/4480/2880 respectively); no duplicate publication observed. All gameplay CUE records match the published resource and sequence, but CUE is mailbox admission, not proof of worker mixing or optical/acoustic measurement of every individual sound. User listening acceptance plus Serial supports the exercised corrections. No ordinary-crate NO_EFFECT, barrel/trap or enemy miss in this capture; no physical claim for those paths. Existing host and CI coverage retained.

Gameplay FINAL: 3,281,760 submitted frames / 6837 TX, 148.83s at 22050 Hz, zero overflow/DMA errors/short writes/SD wait misses/reserve empties/final clipped samples. 99 admitted/consumed SFX, 97 played and 2 rejected; both worker busy-voice drops, last resource 5088 (first ID unknown); zero output/bounds/flash drops, zero queue overflow/cursor gaps, pending0. MixLimited13, mixOverRange5, maxGap64531us, min worker stack1984B, 3840B reserve, maxRead10513us. No voice count or policy change on this evidence. Credits FINAL 408000 frames/850 TX, zero transport/SD/drop errors and no final clipping; 135 frames, all cache blocks released, EXEC exact. Intro cooperative 216480 frames with zero overflow; title cooperative overflow1 remains separate PR #520. Both Core0 owners joined, pin released, file closed, gate OFF. Gameplay clean EXIT to MENU-READY, session off/resident empty/saveWrite=no/checkpoint unchanged. No SAVE transaction or level transition tested in this capture.

No firmware change after physical test. Scope PASS for axe route correction, remaining combined audio qualification after #520 integration: sync main, retain exact TNRs, existing AUDIO SD GATE and AUDIO NATIVE targeted runner cases then final FULL. No new flash request for axe-only scope. Issues #507/#261 not closed by this scoped acceptance.
