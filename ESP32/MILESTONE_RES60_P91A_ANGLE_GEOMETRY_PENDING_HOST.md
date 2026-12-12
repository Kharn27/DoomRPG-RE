# RES60 P91a — arbitrary-angle geometry foundation (host CI pending)

P90 physical witness: `platformio-device-monitor-261206-211744.log`, SHA256 `ccfec85137d922dc3e02323e532388e813acb1f190e8feeb4cfaf9598734bce0`, embedded firmware `57f26f013eb801eb2dded1ef1e1e9ac8e471f0b3`.
Push CI run 47668632142: PlatformIO and original PAK witness jobs SUCCESS. Main observed `5e1860d38c0309ad5a2512a3dd0ef14d3f7af739`; no sync or merge.

- Prime PASS 1/1; raw 8dad14a5 / world 3d3c7da5 / weapon c883cc79 / top 40324299 / bottom 5cc21aa8 / final 1d25fbb0. LARGE-WARM 182796 and 182749 us, present ~37 ms.
- 42 committed moves (38 forward incl. one dialog, 1 back, 3 right strafe); 39 midpoint and 6 thirds frames rendered and presented, gameplayStable=yes, no move fallback. Left strafe not sampled. 12 committed rotations, 12 expected rotation fallbacks.
- 45 preview durations including present: min 184252, median 205757, max 226812 us; 3 two-preview strafe totals 410488/401732/427616 us, excluding final frame. This is a material latency concern; do not assume two rotation previews are acceptable.
- 76 WORLD / 41 DIALOG queue entries, 8 dialog closes, event79 opcode26 then opcode19 resume, 10 pickup transactions, 4 monster combat commits, 2 kills (220,264), 13 XP, final HP25/30 armor0/20. No crash observed. No post-session FULL1. Audio silent backend in this profile.
- One 55296B framebuffer; prime heap8 70824 largest53236; exact MENU 119036->119036 largest86004; shapeData/mediaTexels NULL. No hardware evidence beyond Entrance or optical quality claim.

## P91a implementation boundary

Add an allocation-free common arbitrary-angle geometry leaf with Q16 source trig basis, legacy signed camera offset, exact ray construction, conservative wedge, 64-bit segment intersection (walls and oriented sources), raw determinant nearest-hit ordering and coherent inverse point projection. No approximation in cardinal rays. This is a host-tested candidate, not yet linked into the active renderer: the existing complete-frame cardinal admission stays fail-closed. No new flags, assets, framebuffer or gameplay mutations. Synthetic 256-angle sine fixture is explicitly not original PAK evidence; later integration must use EspNativeTrig_view() (already loaded from the original PAK).

Inspected dependencies: esp_res60_world_preview.c has cardinal wedge, rays and P21 32-bit intersection bounds; esp_native_plane_renderer.c renderRes60Core uses cardinal sin/cos although generic plane row body already accepts both; esp_res60_sprite_probe.c and the HD sprite queue/projection plus esp_res60_oriented_raster.h require coherent depth and arbitrary segment intersection; esp_res60_world_probe.c and HD compositor retain cardinal guards. The Classic native first-frame uses original table and signed arithmetic shift for eye offset. Merely deleting guards is invalid.

Next: connect leaf to the resident wall raster with the existing cardinal fast path unchanged; connect planes, projected billboards and oriented sprites using the same basis/depth convention, preserve original per-column UV and depth semantics. Only after every layer has host coverage, admit visual-only rotations with canonical player/dispatch/lease untouched; no activation, automap publication or RNG during previews. Measure actual noncardinal render/present duration and consider a single midpoint instead of two previews if latency warrants it. Four cardinal fingerprints and historical oracles remain mandatory. No hardware retest required for this additive leaf alone; P90 left strafe/FULL1 remain open coverage.
