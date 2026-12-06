#ifndef DOOMRPG_ESP32_SCRIPT_POSE_H
#define DOOMRPG_ESP32_SCRIPT_POSE_H
#include "esp_native_gameplay_dispatch.h"
#include "esp_map_control_flow.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Serialized script owner only. No ordinary MOVE, collision or source EXIT.
 * Pending GOTO may be replaced before settlement, keeping the old basis.
 * This leaf publishes settled pose only; caller owns timing, rendering,
 * destination ENTER, pickup, facing, automap, advanceTurn and input exclusion.
 * Discard transaction before map teardown or re-entry (even same map).
 * Never retain a transaction across unrelated gameplay actions (ABA). */
typedef struct {
    EspPlayerViewState beforeView, afterView;
    EspNativeGameplayTurnState beforeTurn, afterTurn;
    EspMapGotoIntent intent;
    uint32_t arenaFNV, sourceCrc, operand;
    uint8_t phase;
} EspScriptPoseTransaction;
int EspScriptPose_begin(EspScriptPoseTransaction* tx);
int EspScriptPose_stage(EspScriptPoseTransaction* tx, uint32_t operand);
int EspScriptPose_commit(EspScriptPoseTransaction* tx);
int EspScriptPose_rollback(EspScriptPoseTransaction* tx);
/* Private dispatcher leaf; only the script pose transaction may call it. */
int EspPlayerView_commitScriptPoseBase(const EspPlayerViewState* before,
                                      const EspPlayerViewState* after);
#ifdef __cplusplus
}
#endif
#endif
