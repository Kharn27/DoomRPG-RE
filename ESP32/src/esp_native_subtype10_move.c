#include <string.h>
#include "esp_map_state.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_subtype10_action_owners.h"
#include "esp_native_subtype10_move.h"

typedef struct MovePublication_s {
    ActionOwners* owners;
    EspNativeMonsterActivationCapture* capture;
    const EspPlayerViewState* after;
    uint32_t ticket;
} MovePublication;

static int publishMoveActivations(void* context) {
    MovePublication* p = (MovePublication*)context;
    return EspNativeGameplayMonsterActivation_commitCapture(
        p->capture, p->ticket, p->owners->monsters,
        p->owners->positions, p->owners->origins);
}

static int publishMoveUncover(void* context) {
    MovePublication* p = (MovePublication*)context;
    return EspMapState_commitUncoverAt(p->after->destX, p->after->destY,
        publishMoveActivations, p, NULL);
}

EspNativeSubtype10MoveResult EspNativeSubtype10Move_runPlain(
    uint32_t arena, const EspNativeGameplayInputState* intent,
    EspNativeGameplayMoveResult* outMove,
    EspNativeSubtype10MoveRender render, void* context) {
    ActionOwners owners = {0};
    EspNativeMonsterActivationCapture capture = {0};
    EspPlayerViewState before, after;
    EspNativeGameplayDispatchStatus status;
    uint32_t ticket;
    if (!outMove) return ESP_SUBTYPE10_MOVE_REJECTED;
    memset(outMove, 0, sizeof(*outMove));
    if (!intent || !render || !borrowActionOwners(arena, &owners) ||
        !EspMapState_isReady()) return ESP_SUBTYPE10_MOVE_REJECTED;
    status = EspNativeGameplayDispatch_prepareMove(intent, &before, &after, outMove);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED ||
        !EspNativeGameplayMoveEvents_plainAdmission(outMove) ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL) ||
        !EspNativeGameplayMonsterActivation_beginCapture(arena, &capture))
        return ESP_SUBTYPE10_MOVE_REJECTED;

    ticket = capture.ticket;
    status = EspNativeGameplayDispatch_commitMove(&before, &after, outMove);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_OK) {
        const int closed = EspNativeGameplayMonsterActivation_abortCapture(&capture, ticket);
        return closed && status != ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED &&
            !outMove->committed && !outMove->rolledBack &&
            EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL)
            ? ESP_SUBTYPE10_MOVE_REJECTED : ESP_SUBTYPE10_MOVE_FATAL;
    }

    MovePublication publication = {&owners, &capture, &after, ticket};
    if (EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) &&
        EspNativeGameplayMoveEvents_holdActivationFrame(outMove) &&
        render(context, &after, 0) &&
        borrowActionOwners(arena, &owners) &&
        EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) &&
        EspNativeGameplayMoveEvents_commitActivationFrame(
            outMove, publishMoveUncover, &publication))
        return ESP_SUBTYPE10_MOVE_COMMITTED;

    /* Lost scope/lease identity is not permission to mutate a different
     * session or arm a second pickup. Roll back only the exact pending pair. */
    if (!EspNativeGameplayMonsterActivation_abortCapture(&capture, ticket) ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, &after) ||
        EspNativeGameplayDispatch_rollbackMove(&after, &before, outMove) !=
            ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
        !EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL))
        return ESP_SUBTYPE10_MOVE_FATAL;
    if (!EspNativeGameplayMonsterActivation_beginCapture(arena, &capture))
        return ESP_SUBTYPE10_MOVE_FATAL;
    ticket = capture.ticket;
    const int recovered = render(context, &before, 1);
    const int closed = EspNativeGameplayMonsterActivation_abortCapture(&capture, ticket);
    return recovered && closed &&
        EspNativeGameplayPlayerResources_moveLeaseMatches(arena, &before, NULL)
        ? ESP_SUBTYPE10_MOVE_ROLLED_BACK : ESP_SUBTYPE10_MOVE_FATAL;
}
