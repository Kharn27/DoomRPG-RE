#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "esp_native_gameplay_collision.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_script_pose.h"
#include "esp_map_runtime.h"

#define FIXED_ONE 65536L
#define STEP_SIZE 64L

typedef char EspNativeGameplayTurnState_must_be_24_bytes[
    sizeof(EspNativeGameplayTurnState) == 24U ? 1 : -1];
typedef char EspNativeGameplayDispatchResult_must_be_12_bytes[
    sizeof(EspNativeGameplayDispatchResult) == 12U ? 1 : -1];
typedef char EspNativeGameplayMoveResult_must_be_24_bytes[
    sizeof(EspNativeGameplayMoveResult) == 24U ? 1 : -1];

static EspNativeGameplayTurnState turnState;

static int knownAction(uint8_t action) {
    switch (action) {
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:
    case ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN:
    case ESP_NATIVE_GAMEPLAY_ACTION_SELECT:
    case ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
    case ESP_NATIVE_GAMEPLAY_ACTION_PREV_WEAPON:
    case ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON:
    case ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN:
        return 1;
    default:
        return 0;
    }
}

static int movementAction(uint8_t action) {
    return action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD ||
           action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK ||
           action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT ||
           action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT;
}

static int settledView(const EspPlayerViewState* view) {
    return view != NULL && view->active == 1U && view->spawnApplied == 1U &&
           view->viewX == view->destX && view->viewY == view->destY &&
           view->viewAngle == view->destAngle &&
           view->viewAngle >= 0 && view->viewAngle <= 255 &&
           (view->viewAngle & 63) == 0 &&
           view->hudRefreshPending == 0U &&
           view->facingRefreshPending == 0U &&
           view->playerSetupPending == 0U && view->tileEnterPending == 0U;
}

static int deriveOrientation(uint8_t angle,
                             uint32_t sequence,
                             uint8_t action,
                             EspNativeGameplayTurnState* out) {
    EspNativeGameplayTurnState next;
    if (out == NULL || (angle & 63U) != 0U) return 0;
    memset(&next, 0, sizeof(next));
    switch (angle) {
    case 0U:
        next.viewSin = 0;
        next.viewCos = (int32_t)FIXED_ONE;
        next.viewStepX = (int32_t)STEP_SIZE;
        next.viewStepY = 0;
        break;
    case 64U:
        next.viewSin = (int32_t)FIXED_ONE;
        next.viewCos = 0;
        next.viewStepX = 0;
        next.viewStepY = -(int32_t)STEP_SIZE;
        break;
    case 128U:
        next.viewSin = 0;
        next.viewCos = -(int32_t)FIXED_ONE;
        next.viewStepX = -(int32_t)STEP_SIZE;
        next.viewStepY = 0;
        break;
    case 192U:
        next.viewSin = -(int32_t)FIXED_ONE;
        next.viewCos = 0;
        next.viewStepX = 0;
        next.viewStepY = (int32_t)STEP_SIZE;
        break;
    default:
        return 0;
    }
    next.sequence = sequence;
    next.destAngle = angle;
    next.lastAction = action;
    next.active = 1U;
    *out = next;
    return 1;
}

static int intentShapeValid(const EspNativeGameplayInputState* intent) {
    return intent != NULL && intent->active == 1U && intent->pending == 1U &&
           intent->sequence != 0U && knownAction(intent->action);
}

static int candidateMatchesResult(
    const EspPlayerViewState* beforeView,
    const EspPlayerViewState* afterView,
    const EspNativeGameplayTurnState* beforeTurn,
    const EspNativeGameplayTurnState* afterTurn,
    const EspNativeGameplayDispatchResult* result) {
    if (beforeView == NULL || afterView == NULL || beforeTurn == NULL ||
        afterTurn == NULL || result == NULL || result->prepared != 1U ||
        result->committed != 0U || result->rolledBack != 0U) return 0;
    if (result->action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT &&
        result->action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT) return 0;
    if (result->angleDelta != 64 && result->angleDelta != -64) return 0;
    if (result->angleBefore != (uint8_t)beforeView->viewAngle ||
        result->angleAfter != (uint8_t)afterView->viewAngle ||
        afterView->viewAngle != afterView->destAngle ||
        beforeTurn->destAngle != result->angleBefore ||
        afterTurn->destAngle != result->angleAfter ||
        afterTurn->sequence != result->sequence ||
        afterTurn->lastAction != result->action ||
        afterTurn->active != 1U) return 0;
    return 1;
}

static int candidateMatchesMoveResult(
    const EspPlayerViewState* beforeView,
    const EspPlayerViewState* afterView,
    const EspNativeGameplayMoveResult* result) {
    if (beforeView == NULL || afterView == NULL || result == NULL ||
        result->prepared != 1U || result->committed != 0U ||
        result->rolledBack != 0U || !movementAction(result->action) ||
        result->collisionStatus != ESP_NATIVE_GAMEPLAY_COLLISION_CLEAR ||
        result->blockerSpriteIndex != ESP_NATIVE_GAMEPLAY_COLLISION_NO_SPRITE) {
        return 0;
    }
    return afterView->viewX - beforeView->viewX == result->deltaX &&
           afterView->viewY - beforeView->viewY == result->deltaY &&
           afterView->viewAngle == beforeView->viewAngle &&
           afterView->destAngle == beforeView->destAngle;
}

static int deriveMoveDelta(uint8_t action,
                           int32_t* outDeltaX,
                           int32_t* outDeltaY) {
    int32_t dx;
    int32_t dy;
    if (outDeltaX == NULL || outDeltaY == NULL || !movementAction(action)) {
        return 0;
    }
    switch (action) {
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
        dx = turnState.viewStepX;
        dy = turnState.viewStepY;
        break;
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
        dx = -turnState.viewStepX;
        dy = -turnState.viewStepY;
        break;
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
        dx = turnState.viewStepY;
        dy = -turnState.viewStepX;
        break;
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
        dx = -turnState.viewStepY;
        dy = turnState.viewStepX;
        break;
    default:
        return 0;
    }
    *outDeltaX = dx;
    *outDeltaY = dy;
    return 1;
}

void EspNativeGameplayDispatch_reset(void) {
    memset(&turnState, 0, sizeof(turnState));
}

int EspNativeGameplayDispatch_isReady(void) {
    return turnState.active == 1U;
}

const EspNativeGameplayTurnState* EspNativeGameplayDispatch_view(void) {
    return EspNativeGameplayDispatch_isReady() ? &turnState : NULL;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_adoptView(void) {
    const EspPlayerViewState* view;
    EspNativeGameplayTurnState next;
    if (EspNativeGameplayDispatch_isReady()) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_ALREADY_ACTIVE;
    }
    view = EspPlayerView_view();
    if (!settledView(view)) return ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    if (!deriveOrientation((uint8_t)view->viewAngle, 0U,
                           ESP_NATIVE_GAMEPLAY_ACTION_NONE, &next)) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }
    turnState = next;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_OK;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_prepareTurn(
    const EspNativeGameplayInputState* intent,
    EspPlayerViewState* outBeforeView,
    EspPlayerViewState* outAfterView,
    EspNativeGameplayTurnState* outBeforeTurn,
    EspNativeGameplayTurnState* outAfterTurn,
    EspNativeGameplayDispatchResult* outResult) {
    EspPlayerViewTurnStatus viewStatus;
    int32_t delta;

    if (outBeforeView != NULL) memset(outBeforeView, 0, sizeof(*outBeforeView));
    if (outAfterView != NULL) memset(outAfterView, 0, sizeof(*outAfterView));
    if (outBeforeTurn != NULL) memset(outBeforeTurn, 0, sizeof(*outBeforeTurn));
    if (outAfterTurn != NULL) memset(outAfterTurn, 0, sizeof(*outAfterTurn));
    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (!intentShapeValid(intent) || outBeforeView == NULL || outAfterView == NULL ||
        outBeforeTurn == NULL || outAfterTurn == NULL || outResult == NULL) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }

    outResult->sequence = intent->sequence;
    outResult->action = intent->action;
    if (intent->action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT &&
        intent->action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_DEFERRED;
    }
    if (!EspNativeGameplayDispatch_isReady()) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }

    delta = intent->action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT ? 64 : -64;
    viewStatus = EspPlayerView_prepareQuarterTurn(
        delta, outBeforeView, outAfterView);
    if (viewStatus != ESP_PLAYER_VIEW_TURN_OK) {
        return viewStatus == ESP_PLAYER_VIEW_TURN_STALE
                   ? ESP_NATIVE_GAMEPLAY_DISPATCH_STALE
                   : ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }
    if (turnState.destAngle != (uint8_t)outBeforeView->viewAngle) {
        memset(outBeforeView, 0, sizeof(*outBeforeView));
        memset(outAfterView, 0, sizeof(*outAfterView));
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    *outBeforeTurn = turnState;
    if (!deriveOrientation((uint8_t)outAfterView->viewAngle,
                           intent->sequence, intent->action, outAfterTurn)) {
        memset(outBeforeView, 0, sizeof(*outBeforeView));
        memset(outAfterView, 0, sizeof(*outAfterView));
        memset(outBeforeTurn, 0, sizeof(*outBeforeTurn));
        return ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }

    outResult->angleDelta = (int8_t)delta;
    outResult->angleBefore = (uint8_t)outBeforeView->viewAngle;
    outResult->angleAfter = (uint8_t)outAfterView->viewAngle;
    outResult->prepared = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_commitTurn(
    const EspPlayerViewState* expectedBeforeView,
    const EspPlayerViewState* preparedAfterView,
    const EspNativeGameplayTurnState* expectedBeforeTurn,
    const EspNativeGameplayTurnState* preparedAfterTurn,
    EspNativeGameplayDispatchResult* ioResult) {
    EspPlayerViewTurnStatus viewStatus;

    if (!candidateMatchesResult(expectedBeforeView, preparedAfterView,
                                expectedBeforeTurn, preparedAfterTurn, ioResult)) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }
    if (!EspNativeGameplayDispatch_isReady() ||
        memcmp(&turnState, expectedBeforeTurn, sizeof(turnState)) != 0) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    viewStatus = EspPlayerView_commitPreparedTurn(expectedBeforeView,
                                                  preparedAfterView);
    if (viewStatus != ESP_PLAYER_VIEW_TURN_OK) {
        return viewStatus == ESP_PLAYER_VIEW_TURN_STALE
                   ? ESP_NATIVE_GAMEPLAY_DISPATCH_STALE
                   : ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED;
    }

    turnState = *preparedAfterTurn;
    ioResult->committed = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_OK;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackTurn(
    const EspPlayerViewState* expectedAfterView,
    const EspPlayerViewState* restoreBeforeView,
    const EspNativeGameplayTurnState* expectedAfterTurn,
    const EspNativeGameplayTurnState* restoreBeforeTurn,
    EspNativeGameplayDispatchResult* ioResult) {
    EspPlayerViewTurnStatus viewStatus;

    if (expectedAfterView == NULL || restoreBeforeView == NULL ||
        expectedAfterTurn == NULL || restoreBeforeTurn == NULL ||
        ioResult == NULL || ioResult->prepared != 1U ||
        ioResult->committed != 1U || ioResult->rolledBack != 0U) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }
    if (!EspNativeGameplayDispatch_isReady() ||
        memcmp(&turnState, expectedAfterTurn, sizeof(turnState)) != 0) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    viewStatus = EspPlayerView_commitPreparedTurn(expectedAfterView,
                                                  restoreBeforeView);
    if (viewStatus != ESP_PLAYER_VIEW_TURN_OK) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED;
    }
    turnState = *restoreBeforeTurn;
    ioResult->committed = 0U;
    ioResult->rolledBack = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_prepareMove(
    const EspNativeGameplayInputState* intent,
    EspPlayerViewState* outBeforeView,
    EspPlayerViewState* outAfterView,
    EspNativeGameplayMoveResult* outResult) {
    const EspPlayerViewState* liveView;
    EspNativeGameplayCollisionResult collision;
    EspNativeGameplayCollisionStatus collisionStatus;
    EspPlayerViewMoveStatus viewStatus;
    int32_t deltaX;
    int32_t deltaY;

    if (outBeforeView != NULL) memset(outBeforeView, 0, sizeof(*outBeforeView));
    if (outAfterView != NULL) memset(outAfterView, 0, sizeof(*outAfterView));
    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (!intentShapeValid(intent) || outBeforeView == NULL || outAfterView == NULL ||
        outResult == NULL) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }

    outResult->sequence = intent->sequence;
    outResult->action = intent->action;
    outResult->blockerSpriteIndex = ESP_NATIVE_GAMEPLAY_COLLISION_NO_SPRITE;
    outResult->blockerType = 0xffU;
    if (!movementAction(intent->action)) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_DEFERRED;
    }
    if (!EspNativeGameplayDispatch_isReady()) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }

    liveView = EspPlayerView_view();
    if (!settledView(liveView) ||
        turnState.destAngle != (uint8_t)liveView->viewAngle ||
        !deriveMoveDelta(intent->action, &deltaX, &deltaY)) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    outResult->deltaX = deltaX;
    outResult->deltaY = deltaY;
    collisionStatus = EspNativeGameplayCollision_traceCardinalStep(
        liveView->viewX, liveView->viewY,
        liveView->viewX + deltaX, liveView->viewY + deltaY,
        &collision);
    outResult->sourceTile = collision.sourceTile;
    outResult->destTile = collision.destTile;
    outResult->blockerSpriteIndex = collision.blockerSpriteIndex;
    outResult->blockerType = collision.blockerType;
    outResult->collisionStatus = (uint8_t)collisionStatus;

    if (collisionStatus == ESP_NATIVE_GAMEPLAY_COLLISION_BLOCKED_WALL ||
        collisionStatus == ESP_NATIVE_GAMEPLAY_COLLISION_BLOCKED_ENTITY) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_COLLISION_BLOCKED;
    }
    if (collisionStatus != ESP_NATIVE_GAMEPLAY_COLLISION_CLEAR) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_COLLISION_UNSUPPORTED;
    }

    viewStatus = EspPlayerView_prepareCardinalMove(
        deltaX, deltaY, outBeforeView, outAfterView);
    if (viewStatus != ESP_PLAYER_VIEW_MOVE_OK) {
        return viewStatus == ESP_PLAYER_VIEW_MOVE_STALE
                   ? ESP_NATIVE_GAMEPLAY_DISPATCH_STALE
                   : ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY;
    }
    if (turnState.destAngle != (uint8_t)outBeforeView->viewAngle) {
        memset(outBeforeView, 0, sizeof(*outBeforeView));
        memset(outAfterView, 0, sizeof(*outAfterView));
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    outResult->prepared = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_commitMoveBase(
    const EspPlayerViewState* expectedBeforeView,
    const EspPlayerViewState* preparedAfterView,
    EspNativeGameplayMoveResult* ioResult) {
    EspPlayerViewMoveStatus viewStatus;

    if (!candidateMatchesMoveResult(expectedBeforeView, preparedAfterView, ioResult)) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }
    if (!EspNativeGameplayDispatch_isReady() ||
        turnState.destAngle != (uint8_t)expectedBeforeView->viewAngle) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_STALE;
    }

    viewStatus = EspPlayerView_commitPreparedMove(expectedBeforeView,
                                                  preparedAfterView);
    if (viewStatus != ESP_PLAYER_VIEW_MOVE_OK) {
        return viewStatus == ESP_PLAYER_VIEW_MOVE_STALE
                   ? ESP_NATIVE_GAMEPLAY_DISPATCH_STALE
                   : ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED;
    }
    ioResult->committed = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_OK;
}

EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackMoveBase(
    const EspPlayerViewState* expectedAfterView,
    const EspPlayerViewState* restoreBeforeView,
    EspNativeGameplayMoveResult* ioResult) {
    EspPlayerViewMoveStatus viewStatus;

    if (expectedAfterView == NULL || restoreBeforeView == NULL ||
        ioResult == NULL || ioResult->prepared != 1U ||
        ioResult->committed != 1U || ioResult->rolledBack != 0U ||
        !EspNativeGameplayDispatch_isReady() ||
        turnState.destAngle != (uint8_t)expectedAfterView->viewAngle) {
        return ESP_NATIVE_GAMEPLAY_DISPATCH_INVALID;
    }

    viewStatus = EspPlayerView_commitPreparedMove(expectedAfterView,
                                                  restoreBeforeView);
    if (viewStatus != ESP_PLAYER_VIEW_MOVE_OK) {
        return viewStatus == ESP_PLAYER_VIEW_MOVE_STALE
                   ? ESP_NATIVE_GAMEPLAY_DISPATCH_STALE
                   : ESP_NATIVE_GAMEPLAY_DISPATCH_COMMIT_FAILED;
    }
    ioResult->committed = 0U;
    ioResult->rolledBack = 1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK;
}

/* Script-only settled relocation transaction. All ownership checks happen
 * before writing either live owner. No input sequence is invented. */
static int scriptPoseIdentity(const EspScriptPoseTransaction* tx) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    return tx && runtime && tx->arenaFNV && runtime->arenaFNV1a == tx->arenaFNV &&
           runtime->sourceCrc32 == tx->sourceCrc;
}
static int scriptPoseLive(const EspPlayerViewState* view,
                          const EspNativeGameplayTurnState* turn) {
    const EspPlayerViewState* live = EspPlayerView_view();
    return live && EspNativeGameplayDispatch_isReady() &&
           memcmp(live,view,sizeof(*view)) == 0 &&
           memcmp(&turnState,turn,sizeof(*turn)) == 0;
}
static int scriptPoseCandidate(const EspScriptPoseTransaction* tx, uint32_t operand,
                               EspPlayerViewState* view,
                               EspNativeGameplayTurnState* turn,
                               EspMapGotoIntent* intent) {
    if (!EspMapControlFlow_buildGoto(operand,tx->beforeTurn.viewSin,
                                   tx->beforeTurn.viewCos,intent)) return 0;
    *view = tx->beforeView;
    view->viewX = view->destX = intent->destX;
    view->viewY = view->destY = intent->destY;
    view->viewAngle = view->destAngle = intent->angle;
    return deriveOrientation(intent->angle,tx->beforeTurn.sequence,
                             tx->beforeTurn.lastAction,turn);
}
int EspScriptPose_begin(EspScriptPoseTransaction* tx) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayTurnState expected;
    if (!tx) return 0;
    memset(tx,0,sizeof(*tx));
    if (!runtime || !runtime->arenaFNV1a || !settledView(view) ||
        !EspNativeGameplayDispatch_isReady() ||
        !deriveOrientation((uint8_t)view->destAngle,turnState.sequence,
                           turnState.lastAction,&expected) ||
        memcmp(&expected,&turnState,sizeof(expected)) != 0) return 0;
    tx->beforeView = *view;
    tx->beforeTurn = turnState;
    tx->arenaFNV = runtime->arenaFNV1a;
    tx->sourceCrc = runtime->sourceCrc32;
    tx->phase = 1U;
    return 1;
}
int EspScriptPose_stage(EspScriptPoseTransaction* tx, uint32_t operand) {
    EspPlayerViewState view;
    EspNativeGameplayTurnState turn;
    EspMapGotoIntent intent;
    if (!scriptPoseIdentity(tx) || (tx->phase != 1U && tx->phase != 2U) ||
        !scriptPoseLive(&tx->beforeView,&tx->beforeTurn) ||
        !scriptPoseCandidate(tx,operand,&view,&turn,&intent)) return 0;
    tx->operand = operand;
    tx->afterView = view;
    tx->afterTurn = turn;
    tx->intent = intent;
    tx->phase = 2U;
    return 1;
}
static int scriptPoseValid(const EspScriptPoseTransaction* tx) {
    EspPlayerViewState view;
    EspNativeGameplayTurnState turn;
    EspMapGotoIntent intent;
    return scriptPoseIdentity(tx) &&
           scriptPoseCandidate(tx,tx->operand,&view,&turn,&intent) &&
           memcmp(&view,&tx->afterView,sizeof(view)) == 0 &&
           memcmp(&turn,&tx->afterTurn,sizeof(turn)) == 0 &&
           memcmp(&intent,&tx->intent,sizeof(intent)) == 0;
}
int EspScriptPose_commit(EspScriptPoseTransaction* tx) {
    if (!scriptPoseIdentity(tx) || tx->phase != 2U ||
        !scriptPoseValid(tx) || !scriptPoseLive(&tx->beforeView,&tx->beforeTurn) ||
        !EspPlayerView_commitScriptPoseBase(&tx->beforeView,&tx->afterView)) return 0;
    turnState = tx->afterTurn;
    tx->phase = 3U;
    return 1;
}
int EspScriptPose_rollback(EspScriptPoseTransaction* tx) {
    if (!scriptPoseIdentity(tx) || tx->phase != 3U ||
        !scriptPoseValid(tx) || !scriptPoseLive(&tx->afterView,&tx->afterTurn) ||
        !EspPlayerView_commitScriptPoseBase(&tx->afterView,&tx->beforeView)) return 0;
    turnState = tx->beforeTurn;
    tx->phase = 4U;
    return 1;
}
