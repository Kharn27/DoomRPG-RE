#ifndef ESP_NATIVE_SUBTYPE10_ROTATION_H
#define ESP_NATIVE_SUBTYPE10_ROTATION_H

#include "esp_native_gameplay_dispatch.h"
#include "esp_native_subtype10_frame_collection.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EspNativeSubtype10RotationResult_e {
    ESP_SUBTYPE10_ROTATION_REJECTED=0,
    ESP_SUBTYPE10_ROTATION_COMMITTED=1,
    ESP_SUBTYPE10_ROTATION_ROLLED_BACK=2,
    ESP_SUBTYPE10_ROTATION_FATAL=3
} EspNativeSubtype10RotationResult;

/* Candidate for the serialized, settled WORLD rotation owner only.
 * Caller must own the complete prepared dispatch and guarantee no other
 * gameplay/door/move/modal lease, no arena replacement or turn service,
 * and cumulative history synchronization. NOT an admission predicate.
 * Callback may present previews, but must collect exactly one definitive BSP
 * frame through the borrowed collection (also during recovery); recovery
 * must only render the restored view, with no logical mutations.
 * No production caller until deaths and other publishers are synchronized. */
typedef int (*EspNativeSubtype10RotationRender)(void* context,
    uint8_t angle,int recovery,EspNativeSubtype10FrameCollection* collection);
EspNativeSubtype10RotationResult EspNativeSubtype10Rotation_run(
    uint32_t arena,const EspPlayerViewState* beforeView,
    const EspPlayerViewState* afterView,const EspNativeGameplayTurnState* beforeTurn,
    const EspNativeGameplayTurnState* afterTurn,EspNativeGameplayDispatchResult* result,
    EspNativeSubtype10RotationRender render,void* context);

#ifdef __cplusplus
}
#endif
#endif
