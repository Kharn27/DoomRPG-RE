#ifndef DOOMRPG_ESP32_NATIVE_BSP_VISIBILITY_H
#define DOOMRPG_ESP32_NATIVE_BSP_VISIBILITY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_NATIVE_BSP_VISIBILITY_COLUMNS 160U
/* A map's immutable BSP may have more than 256 nodes: level02.bsp (map 3)
 * has 283. The previous 256-bit leaf mask failed before any sprite scan and
 * made the entire gameplay session fail at SMALL-COLD. Keep a 1024-node
 * bounded scratch mask (128 bytes, +96 bytes vs the old mask), no map-wide
 * node expansion and no permanent per-map allocation. */
#define ESP_NATIVE_BSP_VISIBILITY_MAX_NODES 1024U
#define ESP_NATIVE_BSP_VISIBILITY_LEAF_WORDS \
    (ESP_NATIVE_BSP_VISIBILITY_MAX_NODES / 32U)

#define ESP_NATIVE_BSP_VISIBILITY_MAX_LINES 1024U
#define ESP_NATIVE_BSP_VISIBILITY_LINE_BYTES \
    (ESP_NATIVE_BSP_VISIBILITY_MAX_LINES / 8U)

/* P2l: caller-owned one-render memo of successful negative queries only.
 * Hidden/unqueried and positive sprites are never skipped by automap. */
#define ESP_NATIVE_BSP_REJECT_MEMO_SPRITES 1024U
#define ESP_NATIVE_BSP_REJECT_MEMO_BYTES (ESP_NATIVE_BSP_REJECT_MEMO_SPRITES / 8U)

typedef struct EspNativeBspVisibilityState_s {
    uint32_t visibleLeaves[ESP_NATIVE_BSP_VISIBILITY_LEAF_WORDS];
    uint8_t visibleAutomapLines[ESP_NATIVE_BSP_VISIBILITY_LINE_BYTES];
    int32_t columnScale[ESP_NATIVE_BSP_VISIBILITY_COLUMNS];
    uint32_t nodes;
    uint32_t leaves;
    uint32_t nodeCull;
    uint32_t lines;
    uint32_t backfaceCull;
    uint32_t clipCull;
    uint32_t occluders;
    uint32_t spriteSpans;
} EspNativeBspVisibilityState;

struct Render_s;

/*
 * Reproduce the stateful compact BSP visibility/depth pass used by the native
 * gameplay renderer. The caller owns outState; this API allocates nothing,
 * touches no framebuffer pixels and restores all borrowed legacy Render
 * projection/depth scratch before returning.
 */
int EspNativeBspVisibility_build(struct Render_s* render,
                                 EspNativeBspVisibilityState* outState);

/* Presentation-only BSP pass over caller-owned camera pose. Does not write
 * PlayerView or publish gameplay/automap visibility. */
struct EspPlayerViewState_s;
int EspNativeBspVisibility_buildForView(
    struct Render_s* render,
    const struct EspPlayerViewState_s* pose,
    EspNativeBspVisibilityState* outState);
int EspNativeBspVisibility_mapSpriteVisibleReadOnly(
    const EspNativeBspVisibilityState* state,
    uint32_t mapSpriteIndex,
    uint32_t* outLeafIndex);

/* Resolve one compact source map sprite through the original BSP ownership
 * rule, then report whether its leaf was admitted by outState. Immutable leaf
 * traversal is cached per source arena in a bounded 2KB native sidecar
 * (maps with >1024 sprites use checked uncached traversal); mutable visibility,
 * overlay state and gameplay activation remain outside this pure query. */
/* Raw admission remains pure: no gameplay activation, for the native
 * composition layer only. Preview uses ReadOnly directly. */
int EspNativeBspVisibility_positionLeaf(uint32_t spriteIndex,
    uint16_t x, uint16_t y, uint32_t* outLeaf);
int EspNativeBspVisibility_positionVisible(
    const EspNativeBspVisibilityState* state, uint32_t spriteIndex,
    uint16_t x, uint16_t y, uint32_t* outLeaf);
int EspNativeBspVisibility_mapSpriteVisibleBase(
    const EspNativeBspVisibilityState* state,
    uint32_t mapSpriteIndex,
    uint32_t* outLeafIndex);
/* Public visible-leaf admission owns the activation side effect only after
 * the raw BSP-visible test has passed and canonical entity checks succeed. */
int EspNativeBspVisibility_mapSpriteVisible(
    const EspNativeBspVisibilityState* state,
    uint32_t mapSpriteIndex,
    uint32_t* outLeafIndex);

/* Publish the exact legacy render-derived Automap reveal side effects:
 * normal wall lines admitted by the BSP/clip walk gain line bit 0x80 semantics,
 * and map sprites in visible leaves gain info bit 0x10000000 semantics.
 * The state is caller-owned transient scratch; no framebuffer pixels change. */
int EspNativeBspVisibility_publishAutomap(
    const EspNativeBspVisibilityState* state,
    uint16_t* outLinesMutated,
    uint16_t* outSpritesMutated);
/* Only for the same serialized sprite render, with no position/geometry
 * mutations since the negative admission queries. NULL uses the old route. */
int EspNativeBspVisibility_publishAutomapWithRejected(
    const EspNativeBspVisibilityState* state,
    const uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES],
    uint16_t* outLinesMutated, uint16_t* outSpritesMutated,
    uint16_t* outReused);


/* Candidate only: collect the definitive successful BSP pass, after the
 * historical sprite-order observations, into an already begun reveal batch.
 * The caller owns a live, exact ActivationGate capture and serialization of
 * runtime, topology, projection, memo and Automap (no reentry or yield).
 * Preview passes must never call this. A NULL memo scans every sprite.
 * Reuse is valid only under the historical no-drop/no-transient contract.
 * Success extends the positive union without publishing either owner.
 * Failure clears the entire batch, including any earlier collected frame;
 * the outer coordinator must discard its capture and never commit the action.
 * A new begin is required to collect again. No production opener here. */
struct EspMapAutomapRevealBatch_s;
struct EspNativeMonsterActivationCapture_s;
int EspNativeBspVisibility_collectAutomapWithRejected(
    const EspNativeBspVisibilityState* state,
    const uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES],
    struct EspMapAutomapRevealBatch_s* batch,
    const struct EspNativeMonsterActivationCapture_s* capture,
    uint32_t ticket, uint16_t* outReused);

#ifdef __cplusplus
}
#endif

#endif
