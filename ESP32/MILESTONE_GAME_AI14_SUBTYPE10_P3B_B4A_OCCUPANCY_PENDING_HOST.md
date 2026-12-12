# GAME-AI-14 SUBTYPE10 P3b-b4a — typed tile occupancy contract (pending host)

Parent d5ad0686139a56195d72783b0785cee8ec69f9e6: P3b-b3 scoped physical PASS 3/3 on ab7b401850c63f7ca9b0c4ddf64518aefe198a63, evidence-only 42ef3de42a31fca26e13207e88a4468c9c231f33; historical Chaingun CI inverse fixed test-only in parent, replacement CI pending. No new firmware in this delta.

## Original contract

Game_findMapEntityXYFlag: destination player tile sentinel (type8, mask bit0x100) wins before chain traversal; otherwise match ANY entity type in actual reachable entityDb chain under mask 16263/0x3f87. No segment/plane query. Original final Game_loadMapEntities wall pass replaces the entire tile head with sentinel type9 when BIT_AM_WALL and no line entity at the actual head, even if a sprite was linked before it. This is an initialization operation, not a per-query wall OR. Later Game_linkEntity prepends to the actual head; Game_unlinkEntity reconnects it. Native sprite/line queries are not equivalent by themselves. Mask includes types0,1,2,7,8,9,10,11,12,13; excludes3,4,5,6,14,15,16. Boolean occupancy needs a complete reachable type set, not identity or order of matching entities, but chain construction still needs exact ordering and lifecycle.

## Boundary

Header-only EspNativeSubtype10Occupancy_initialTypes and _query, 32-bit type set passed by caller, zero persistent bytes. Exact original 0x3f87 only; bounded native coordinates, destination tile first, complete provider or INVALID. The initial head replacement helper must only be used at map construction. No runtime provider yet, no production call, no allocation/RNG/world or visual change. Do not infer free from absent/unready provider or reuse a filtered navigation query.

Actual extracted Game_loadMapEntities final wall loop, Game_findMapEntityXYFlag, Game_linkEntity and Game_unlinkEntity run in existing controlled host fixture; independently compute type set for lengths0..3, all types0..16, wall/head-line combinations (20878 chains), two edge queries and player sentinel, 5220 later link/unlink cases, ten invalid API calls. Compare exact reachable type mask, not just bool. Current view differs from destination. No original full BSP load or actual native occupancy claim. No new flash necessary.

## Remaining

Need native read-only provider over actual initial and mutable chain semantics, including line definition fallback **type9** (existing navigation helper maps fallback to0), line placement/open state, raw wall-head replacement and later links, composed sprite state, drops/taken/consumed and script overlays. Audit shared wall sentinel and out-of-chain legacy link flags under actual map transitions; cannot assume a union of raw linked bits is complete. Native public composed getter currently calls syncOwner (can promote death), so a genuinely pure occupancy adapter needs a non-mutating composition boundary. Next differential original PAK census / line and sprite adapters before real near-corpse selection. No SAVE/PAK/partition change, no production admission, no merge. Local PlatformIO not run.

## Host qualification — 2026-12-12

Exact HEAD e7af2a5e240f3124fbbb178bbb7dea99922d9c07: push48914159743 / PR48914164405, all six jobs SUCCESS. Actual push marker SUBTYPE10-P3B-B4A-ORIGINAL PASS initialChains=20878 laterLinkUnlink=5220 mask=3f87 sentinel=destination invalid=10 scope=controlled-chain. Historical Chaingun/SDL-F25 restored. P3b-b3 physical qualification remains the earlier tested ab7b4018, not this host-only delta. No new flash required.
