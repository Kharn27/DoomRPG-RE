#include <string.h>
#include "esp_map_state.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_subtype10_action_owners.h"
#include "esp_native_subtype10_move.h"
#include "esp_native_subtype10_frame_collection_internal.h"

typedef struct MovePublication_s {
    ActionOwners* owners;
    EspNativeSubtype10FrameCollection* collection;
    const EspPlayerViewState* after;
} MovePublication;

static int publishMoveFrame(void* context) {
    MovePublication* p = (MovePublication*)context;
    return EspNativeSubtype10FrameCollection_commit(p->collection, p->owners);
}

static int publishMoveUncover(void* context) {
    MovePublication* p = (MovePublication*)context;
    return EspMapState_commitUncoverAt(p->after->destX, p->after->destY,
        publishMoveFrame, p, NULL);
}

EspNativeSubtype10MoveResult EspNativeSubtype10Move_runPlain(
    uint32_t arena, const EspNativeGameplayInputState* intent,
    EspNativeGameplayMoveResult* outMove,
    EspNativeSubtype10MoveRender render, void* context) {
    ActionOwners owners = {0};
    EspNativeSubtype10FrameCollection collection = {0};
    EspPlayerViewState before, after;
    EspNativeGameplayDispatchStatus status;
    if (!outMove) return ESP_SUBTYPE10_MOVE_REJECTED;
    memset(outMove, 0, sizeof(*outMove));
    if (!intent || !render || !borrowActionOwners(arena, &owners) ||
        !EspMapState_isReady()) return ESP_SUBTYPE10_MOVE_REJECTED;
    status = EspNativeGameplayDispatch_prepareMove(intent, &before, &after, outMove);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED ||
        !EspNativeGameplayMoveEvents_plainAdmission(outMove) ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL) ||
        !EspNativeSubtype10FrameCollection_begin(arena, &collection))
        return ESP_SUBTYPE10_MOVE_REJECTED;

    status = EspNativeGameplayDispatch_commitMove(&before, &after, outMove);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_OK) {
        const int closed = EspNativeSubtype10FrameCollection_abort(&collection);
        return closed && status != ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED &&
            !outMove->committed && !outMove->rolledBack &&
            EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL)
            ? ESP_SUBTYPE10_MOVE_REJECTED : ESP_SUBTYPE10_MOVE_FATAL;
    }

    MovePublication publication = {&owners, &collection, &after};
    if (EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) &&
        EspNativeGameplayMoveEvents_holdActivationFrame(outMove) &&
        render(context, &after, 0, &collection) &&
        EspNativeSubtype10FrameCollection_ready(&collection) &&
        borrowActionOwners(arena, &owners) &&
        EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) &&
        EspNativeGameplayMoveEvents_commitActivationFrame(
            outMove, publishMoveUncover, &publication))
        return ESP_SUBTYPE10_MOVE_COMMITTED;

    /* Lost scope/lease identity is not permission to mutate a different
     * session or arm a second pickup. Roll back only the exact pending pair. */
    if (!EspNativeSubtype10FrameCollection_abort(&collection) ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) ||
        EspNativeGameplayDispatch_rollbackMove(&after, &before, outMove) !=
            ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL))
        return ESP_SUBTYPE10_MOVE_FATAL;
    if (!EspNativeSubtype10FrameCollection_begin(arena, &collection))
        return ESP_SUBTYPE10_MOVE_FATAL;
    const int recovered = render(context, &before, 1, &collection) &&
        EspNativeSubtype10FrameCollection_ready(&collection);
    const int closed = EspNativeSubtype10FrameCollection_abort(&collection);
    return recovered && closed &&
        EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL)
        ? ESP_SUBTYPE10_MOVE_ROLLED_BACK : ESP_SUBTYPE10_MOVE_FATAL;
}
