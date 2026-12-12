# GAME-AI-14 SUBTYPE10 P3b-b4f-a — actual mutable line owners / reachability gap (pending host)

Parent dc94bf1156270a5a626104c265948e7c63ed3a72. See P3b-b4e evidence for exact old CI and integrated remaster corpus. This is the first bounded slice of mutable composition, not a complete provider.

Compile actual esp_map_line_state.c and esp_map_line_texture_state.c in the existing PAK fixture, replacing its controlled line-state view with the real packed owners. Public line decoder is a controlled adapter to the actual raw Base decoder, without render-scope animation. Check every source line's initial open/locked/texture, real bit toggles and restoration, real 9/10 texture toggles and restoration. Full owner bytes, counts and fingerprints must return exactly, no allocation or PAK reads during these mutations.

For every original linked line, execute actual Game_remove with the existing recording-only recursive tile stub, compare ordered reachable chain before/after, count original 0x3f87 query changes with destination-player elsewhere. The native line/texture owners have no membership write in this seam; identical owner bytes despite distinct original reachable chain demonstrate the insufficiency of their current representation, not a proven production REMOVE bug. Also exercise original link/unlink of a controlled synthetic sprite with each real linked line, and a synthetic line/sprite pair over one real wall sentinel tile per map when present. Original link prepends across kinds. All original fixtures restored byte-exact. These mixed cases are synthetic, not a qualified native ordered composer. No changes to any production TU, SAVE, PAK, partition, runner, or selector. CI pending; no local compile or new hardware claim.

## b4f-a host qualification

Exact HEAD f97962669fc87c00531616c0b8407f6ce597176b: push run 48966815319 and PR run 48966820814 both 3/3 success. Original-corpus jobs 150608372377 and 150608498992 independently reported identical aggregate results: 13 maps, 5670 lines, 79 texture variants, 523 linked-line REMOVE witnesses, 415 changed original occupation queries despite byte-identical native line/texture owners, 523 synthetic mixed relinks, 13 wall mixed cases. Exact restoration, no extra allocations or PAK reads during controlled mutations. PlatformIO and inventory/arsenal jobs also passed. No new hardware qualification.

## b4f-b1 — executable sprite read-boundary audit (pending CI)

Compile 18 verbatim production function bodies and production public headers in an independent controlled five-sprite fixture. The real crate ensure/reset, metadata resolution, transformed definition, action removal, consumed resource check, projection and combat synchronization are exercised. External catalog data, raw topology storage, transform record insertion, monster/player records, clock/presentation leaves and crate outcome probe remain controlled; this is not a full gameplay transaction, corpus differential, or native provider.

The assertions distinguish raw/removed/consumed/dead memberships, retained versus cleared link order, stale arena identity, real lazy allocation/reinitialization, missing combat/player owner, failed crate allocation and fatal crate initialization, and non-atomic output on malformed metadata. Exercise the real sync body's reconstructed ordinary corpse versus subtype8 hidden state and pending guard; clock effects are controlled. Compare raw and logical record bytes across reads. Six negative mutations must compile and be rejected at runtime. Original RC20 tests stay unchanged. New fixture runs in the original-corpus CI job, no PAK dependency of its own.

No changes to firmware source, PAK, SAVE, partition, selector, or hardware test runner. Provider remains INVALID; no admission, local compile, or new CYD qualification claimed.

## b4f-b1 host qualification

Exact HEAD 6f64027f9c320704136ab3b853d4cc0cc14b28e8: push 48967978683 / PR 48967982489 original-corpus jobs 150612039777 / 150612052649 independently PASS with 18 real bodies and all six mutants rejected. Both inventory/arsenal jobs passed. PR PlatformIO passed; push PlatformIO was still executing at authoring time. No production changes or hardware claim.

## b4f-b2 — real raw relink transactions in original corpus (pending CI)

Extend the existing full-translation-unit native topology fixture, not a parallel mock. For each initially linked original sprite, prepare/commit/rollback the actual native relink into a representative available empty, sprite-headed, line-headed and wall-sentinel tile. The same actual original Game_unlinkEntity / Game_linkEntity operations act on the original entity. Compare both affected ordered chains against original pre-move pointers, first matching 0x3f87 entity, and native raw sprite subsequence (descending real link order, complete linked count, definitions and tile). Original line/wall suffixes are frozen witnesses; not a native composed provider. These artificial topology moves deliberately include blocked destinations; not a movement legality test.

Check invalid same-tile/out-of-range/unlinked prepares, pre-commit rollback, duplicate commit and rollback, one nested relink per map with out-of-order rollback rejected, byte-exact native storage/view restoration and no additional allocations, PAK reads or projection calls. Original fixture restores the complete saved Game state rather than claiming that a normal reverse legacy relink preserves order. All prior corpus tests remain in place. Actual Position owner/publish transaction, cross-kind native order, dynamic overlays and LOAD remain unqualified. Provider INVALID. No production, runner, PAK, SAVE or partition changes.

## Remaining contract

- Line owner contains only OPEN/LOCKED and texture variant bits; retain independent membership and cross-kind relink ordering, including script REMOVE and jammed-door bypass, without per-tile persistent arrays.
- ActionEngine removal clears LINKED/ALIVE but does not clear order; CrateState applies a transformed definition; ProjectionOverlay repeats crate composition and clears consumed membership/order; MonsterCombat public entity projection invokes syncOwner (may initialize/mutate). A pure current provider cannot call it. Actual composed sprite ownership, position relink, drop/taken, corpse/death/gib and reset/load still require differential qualification.
- Qualify real script effects (recursive REMOVE, UNLOCK and all line membership mutations), owner lifecycle, and a bounded read-only merge of complete reachable entities before enabling selection. Keep the provider INVALID. No production admission or main merge.
