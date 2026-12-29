#ifndef ESP_NATIVE_SUBTYPE10_MOVE_H
#define ESP_NATIVE_SUBTYPE10_MOVE_H
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_subtype10_frame_collection.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum EspNativeSubtype10MoveResult_e {
    ESP_SUBTYPE10_MOVE_REJECTED = 0,
    ESP_SUBTYPE10_MOVE_COMMITTED = 1,
    ESP_SUBTYPE10_MOVE_ROLLED_BACK = 2,
    ESP_SUBTYPE10_MOVE_FATAL = 3
} EspNativeSubtype10MoveResult;

/* Candidate only: serialized settled WORLD, no endpoint event record,
 * no modal, door or independent publication lease, known synchronized history.
 * Owns actual prepare/commit/rollback from the consumed intent.
 * Render must collect the definitive BSP exactly once (including recovery),
 * issue exactly one real MOVE frame notification and must not
 * publish independent logical effects (BSP discoveries, pickup acknowledgement
 * or cues), reenter service or change the arena. Recovery is discard-only.
 * No production caller until those owners and deaths are composed.
 * REJECTED is not fallback authorization; FATAL requires session failure
 * policy, never another blind commit. */
typedef int (*EspNativeSubtype10MoveRender)(void* context,
    const EspPlayerViewState* view, int recovery,
    EspNativeSubtype10FrameCollection* collection);
EspNativeSubtype10MoveResult EspNativeSubtype10Move_runPlain(
    uint32_t arena, const EspNativeGameplayInputState* intent,
    EspNativeGameplayMoveResult* outMove,
    EspNativeSubtype10MoveRender render, void* context);

#ifdef __cplusplus
}
#endif
#endif
