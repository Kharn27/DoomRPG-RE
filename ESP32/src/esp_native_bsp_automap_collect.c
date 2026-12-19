#include <stdint.h>
#include <string.h>

#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_bsp_visibility.h"
#include "esp_native_gameplay_monster_activation.h"

/* B5m-c2b3b2c2: candidate sink for the actual definitive BSP pass.
 * No global renderer hook, no resident scratch, no independent activation. */
_Static_assert(ESP_NATIVE_BSP_VISIBILITY_MAX_LINES ==
               ESP_MAP_AUTOMAP_SNAPSHOT_MAX_OBJECTS, "line reveal bound");
_Static_assert(ESP_NATIVE_BSP_REJECT_MEMO_SPRITES ==
               ESP_MAP_AUTOMAP_SNAPSHOT_MAX_OBJECTS, "sprite reveal bound");

int EspNativeBspVisibility_collectAutomapWithRejected(
    const EspNativeBspVisibilityState* state,
    const uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES],
    EspMapAutomapRevealBatch* batch,
    const EspNativeMonsterActivationCapture* capture,
    uint32_t ticket, uint16_t* outReused) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspMapAutomapStateView* automap;
    const EspMapSpriteTopologyView* topology;
    const uint8_t* arenaIdentity;
    uint32_t arena, topologyFNV;
    uint16_t reused = 0U;

    if (outReused) *outReused = 0U;
    if (!batch) return 0;
    /* An unsuccessful build zeroes state, including nodes. A completed
     * culled root still counts as a visited node. A preview is forbidden
     * by the caller contract, not distinguishable by these masks alone. */
    if (!state || !state->nodes || !runtime || !runtime->arena ||
        !runtime->nodeCount ||
        runtime->nodeCount > ESP_NATIVE_BSP_VISIBILITY_MAX_NODES ||
        !EspMapAutomapState_revealBatchValid(batch) ||
        !EspNativeGameplayMonsterActivation_readCapture(capture, ticket) ||
        capture->arena != batch->sourceArenaFNV1a) goto failed;

    /* The historical public admission intentionally tolerates missing
     * topology/raw data. A candidate must not mistake that for a complete
     * capture. Preflight the canonical source decoder and topology shape. */
    topology = EspMapSpriteTopology_view();
    automap = EspMapAutomapState_view();
    if (!topology || !topology->entityTypes || !topology->entitySubTypes ||
        !topology->linkStatesLE || topology->spriteCount != batch->spriteCount ||
        !runtime->mapSprites ||
        runtime->mapSpriteBytes != batch->spriteCount * ESP_MAP_SPRITE_RECORD_BYTES ||
        !automap) goto failed;

    for (uint32_t i = runtime->nodeCount;
         i < ESP_NATIVE_BSP_VISIBILITY_MAX_NODES; ++i)
        if (state->visibleLeaves[i >> 5U] & (1U << (i & 31U))) goto failed;
    for (uint32_t i = batch->lineCount;
         i < ESP_NATIVE_BSP_VISIBILITY_MAX_LINES; ++i)
        if (state->visibleAutomapLines[i >> 3U] &
            (uint8_t)(1U << (i & 7U))) goto failed;

    arenaIdentity = runtime->arena;
    topologyFNV = topology->stateFNV1a;
    arena = batch->sourceArenaFNV1a;
    /* Keep a partially filled batch unpublishable even inside the call.
     * Only the successful end restores the original arena witness. */
    batch->sourceArenaFNV1a = 0U;

    /* The real BSP walk already applied clipping/NO_AUTOMAP rules. The
     * validated owner view supplies exactly the historical P2n line mask. */
    for (uint32_t i = 0U; i < automap->lineBitsetBytes; ++i)
        batch->lineBits[i] |= (uint8_t)(state->visibleAutomapLines[i] &
                                      (uint8_t)~automap->lineRevealedBits[i]);

    /* Historical ascending sprite order, including hidden/unqueried and
     * previously revealed positives. Only trusted successful negatives
     * may be skipped. Public admission preserves projected-leaf lookup
     * and canonical activation eligibility; its observations are captured. */
    for (uint32_t i = 0U; i < batch->spriteCount; ++i) {
        uint32_t leaf = UINT32_MAX;
        uint8_t revealed;
        if (rejected && (i & 7U) == 0U &&
            batch->spriteCount - i >= 8U && rejected[i >> 3U] == 0xffU) {
            reused += 8U;
            i += 7U;
            continue;
        }
        if (rejected && (rejected[i >> 3U] & (uint8_t)(1U << (i & 7U)))) {
            ++reused;
            continue;
        }

        const int visible = EspNativeBspVisibility_mapSpriteVisible(state, i, &leaf);
        /* The public historical facade ignores observeVisible's result.
         * Capture poison (e.g. overflow) must nevertheless stop this path. */
        if (leaf >= runtime->nodeCount ||
            !EspNativeGameplayMonsterActivation_readCapture(capture, ticket))
            goto failed;
        if (!visible) continue;
        if (!EspMapAutomapState_getSpriteRevealed(i, &revealed)) goto failed;
        if (!revealed)
            batch->spriteBits[i >> 3U] |= (uint8_t)(1U << (i & 7U));
    }

    if (EspMapRuntime_view() != runtime || runtime->arena != arenaIdentity ||
        runtime->arenaFNV1a != arena ||
        EspMapSpriteTopology_view() != topology ||
        topology->stateFNV1a != topologyFNV ||
        !EspNativeGameplayMonsterActivation_readCapture(capture, ticket))
        goto failed;
    batch->sourceArenaFNV1a = arena;
    if (!EspMapAutomapState_revealBatchValid(batch)) goto failed;
    if (outReused) *outReused = reused;
    return 1;

failed:
    /* Also discard any prior successful frame's discoveries. The outer
     * owner must abort the still-borrowed capture with its exact ticket. */
    memset(batch, 0, sizeof(*batch));
    return 0;
}
