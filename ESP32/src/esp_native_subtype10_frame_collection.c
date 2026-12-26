#include <string.h>
#define ESP_SUBTYPE10_ACTION_OWNERS_TYPE_ONLY
#include "esp_native_subtype10_action_owners.h"
#include "esp_native_subtype10_frame_collection_internal.h"

/* Two existing caller-owned candidates, plus only the ticket and phase.
 * Not a measured stack watermark. No resident state or allocation. */
_Static_assert(sizeof(EspNativeSubtype10FrameCollection)==492U,"frame collection budget");

int EspNativeSubtype10FrameCollection_begin(
    uint32_t arena, EspNativeSubtype10FrameCollection* collection) {
    if (!collection || collection->ticket) return 0;
    memset(collection, 0, sizeof(*collection));
    if (!EspMapAutomapState_beginReveal(arena, &collection->reveal) ||
        !EspNativeGameplayMonsterActivation_beginCapture(arena, &collection->capture)) {
        memset(collection, 0, sizeof(*collection));
        return 0;
    }
    collection->ticket = collection->capture.ticket;
    collection->phase = 1U;
    return 1;
}

int EspNativeSubtype10FrameCollection_canCollect(
    const EspNativeSubtype10FrameCollection* collection) {
    return collection && collection->phase == 1U &&
        EspNativeGameplayMonsterActivation_readCapture(
            &collection->capture, collection->ticket) &&
        EspMapAutomapState_revealBatchValid(&collection->reveal);
}

void EspNativeSubtype10FrameCollection_invalidate(
    EspNativeSubtype10FrameCollection* collection) {
    if (!collection) return;
    collection->phase = 0U;
    memset(&collection->reveal, 0, sizeof(collection->reveal));
}

int EspNativeSubtype10FrameCollection_collectFinal(
    EspNativeSubtype10FrameCollection* collection,
    const EspNativeBspVisibilityState* state,
    const uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES],
    uint16_t* outReused) {
    if (outReused) *outReused = 0U;
    if (!collection) return 0;
    if (!EspNativeSubtype10FrameCollection_canCollect(collection)) goto failed;
    collection->phase = 2U;
    if (!EspNativeBspVisibility_collectAutomapWithRejected(
            state, rejected, &collection->reveal, &collection->capture,
            collection->ticket, outReused) || collection->phase != 2U)
        goto failed;
    collection->phase = 3U;
    return 1;
failed:
    EspNativeSubtype10FrameCollection_invalidate(collection);
    if (outReused) *outReused = 0U;
    return 0;
}

int EspNativeSubtype10FrameCollection_ready(
    const EspNativeSubtype10FrameCollection* collection) {
    return collection && collection->phase == 3U &&
        EspNativeGameplayMonsterActivation_readCapture(
            &collection->capture, collection->ticket) &&
        EspMapAutomapState_revealBatchValid(&collection->reveal);
}

typedef struct FramePublication_s {
    EspNativeSubtype10FrameCollection* collection;
    ActionOwners* owners;
} FramePublication;

static int publishActivations(void* context) {
    FramePublication* p = (FramePublication*)context;
    return EspNativeGameplayMonsterActivation_commitCapture(
        &p->collection->capture, p->collection->ticket,
        p->owners->monsters, p->owners->positions, p->owners->origins);
}

int EspNativeSubtype10FrameCollection_commit(
    EspNativeSubtype10FrameCollection* collection, ActionOwners* owners) {
    if (!owners || !EspNativeSubtype10FrameCollection_ready(collection)) return 0;
    FramePublication publication = {collection, owners};
    if (!EspMapAutomapState_commitReveal(&collection->reveal,
            publishActivations, &publication, NULL, NULL)) return 0;
    memset(collection, 0, sizeof(*collection));
    return 1;
}

int EspNativeSubtype10FrameCollection_abort(
    EspNativeSubtype10FrameCollection* collection) {
    if (!collection || !EspNativeGameplayMonsterActivation_abortCapture(
            &collection->capture, collection->ticket)) return 0;
    memset(collection, 0, sizeof(*collection));
    return 1;
}
