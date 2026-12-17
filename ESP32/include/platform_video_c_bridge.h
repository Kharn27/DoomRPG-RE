#ifndef DOOMRPG_ESP32_PLATFORM_VIDEO_C_BRIDGE_H
#define DOOMRPG_ESP32_PLATFORM_VIDEO_C_BRIDGE_H

#include <stddef.h>
#include <stdint.h>

#ifndef DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
#define DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

void* Esp32PlatformVideo_framebuffer(void);
size_t Esp32PlatformVideo_framebufferSizeBytes(void);
int Esp32PlatformVideo_present(void);
/* Raw physical LCD leaf: only explicit full-screen/modal owners bypass the native gate. */
int Esp32PlatformVideo_presentBase(void);
/* Candidate-only physical leaf. NOT an alternate gameplay present: the outer
 * coordinator must compose PresentGate, GIB/HIT, Action and all independent
 * owners before it may call this leaf. Same serialized main-task framebuffer.
 * No optical/GRAM acknowledgement exists in the synchronous TFT transport.
 * INDETERMINATE requires explicit recovery, never a logical commit. */
typedef uint8_t Esp32PlatformVideoWorldReceipt;
enum {
    ESP_WORLD_SCANOUT_NOT_ATTEMPTED = 0,
    ESP_WORLD_SCANOUT_INDETERMINATE = 1,
    ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED = 2
};
Esp32PlatformVideoWorldReceipt Esp32PlatformVideo_presentWorldCandidateBase(void);
/* Raw bounded LCD region, only for full-opaque transition-owned overlays. */
int Esp32PlatformVideo_presentRegionBase(int logicalLeft, int logicalTop,
                                         int logicalWidth, int logicalHeight);

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
void Esp32PlatformVideo_debugOverlayClear(void);
void Esp32PlatformVideo_debugOverlaySetZone(int index,
                                            int16_t logicalLeft,
                                            int16_t logicalTop,
                                            int16_t logicalRight,
                                            int16_t logicalBottom);
void Esp32PlatformVideo_debugOverlayRefresh(void);
void Esp32PlatformVideo_debugOverlayMarkTouch(int16_t physicalX,
                                              int16_t physicalY,
                                              uint16_t pressure,
                                              uint16_t rawX,
                                              uint16_t rawY);
#endif

#ifdef __cplusplus
}
#endif

#endif
