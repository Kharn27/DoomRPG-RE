#ifndef ESP_NATIVE_SUBTYPE10_FRAME_COLLECTION_H
#define ESP_NATIVE_SUBTYPE10_FRAME_COLLECTION_H

#include "esp_native_bsp_visibility.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Borrowed only for the synchronous render callback. No retention, reentry,
 * publication or direct access to either candidate. Call exactly once for
 * the successful definitive frame, never for camera previews. Recovery
 * follows the same collection protocol but is always discarded. */
typedef struct EspNativeSubtype10FrameCollection_s EspNativeSubtype10FrameCollection;
int EspNativeSubtype10FrameCollection_collectFinal(
    EspNativeSubtype10FrameCollection* collection,
    const EspNativeBspVisibilityState* state,
    const uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES],
    uint16_t* outReused);

#ifdef __cplusplus
}
#endif
#endif
