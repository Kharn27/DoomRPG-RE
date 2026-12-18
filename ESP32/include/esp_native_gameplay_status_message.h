#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_STATUS_MESSAGE_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_STATUS_MESSAGE_H

#include <stdint.h>

#include "esp_map_events.h"
#include "esp_map_status_message.h"
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EspNativeGameplayStatusMessageApplyStatus_e {
    ESP_NATIVE_GAMEPLAY_STATUS_MESSAGE_INVALID = 0,
    ESP_NATIVE_GAMEPLAY_STATUS_MESSAGE_NOT_READY = 1,
    ESP_NATIVE_GAMEPLAY_STATUS_MESSAGE_UNSUPPORTED = 2,
    ESP_NATIVE_GAMEPLAY_STATUS_MESSAGE_IO_FAILED = 3,
    ESP_NATIVE_GAMEPLAY_STATUS_MESSAGE_OK = 4
} EspNativeGameplayStatusMessageApplyStatus;

typedef struct EspNativeGameplayStatusMessageResult_s {
    EspMapStatusMessageState before;
    EspMapStatusMessageState after;
    uint16_t eventIndex;
    uint16_t globalCommandIndex;
    uint8_t commandOffset;
    uint8_t codeId;
    uint8_t removedBefore;
    uint8_t removedAfter;
    uint8_t ownerChanged;
    uint8_t removeIfHandled;
    uint8_t rollbackAvailable;
    uint8_t reserved;
} EspNativeGameplayStatusMessageResult;

/* Permanent gameplay owner for legacy Hud.statBarMessage fallback semantics. */
void EspNativeGameplayStatusMessage_reset(void);
int EspNativeGameplayStatusMessage_isReady(void);
const EspMapStatusMessageState* EspNativeGameplayStatusMessage_view(void);

/* Execute exactly one already-filtered EV_FORCEMESSAGE command. */
EspNativeGameplayStatusMessageApplyStatus EspNativeGameplayStatusMessage_apply(
    const EspMapEventDescriptor* descriptor,
    uint8_t commandOffset,
    EspNativeGameplayStatusMessageResult* outResult);

int EspNativeGameplayStatusMessage_rollback(
    const EspNativeGameplayStatusMessageResult* result);

/* Repaint only the 160x20 legacy top-bar fallback when the owner changed.
 * No present occurs here; the enclosing gameplay frame owns presentation. */
int EspNativeGameplayStatusMessage_paintIfDirty(void);

/* Repaint the current statBarMessage fallback even when its semantic owner did
 * not change. This is used after a fresh world frame or a higher-priority timed
 * message expires. No present occurs here. */
int EspNativeGameplayStatusMessage_repaintCurrent(void);

/* C5c2b captured status fallback paint lease. Only exact acknowledged
 * physical WORLD publication may retire dirty. Timed feedback wins priority
 * over this fallback; in that case statusPainted must remain zero.
 * Serialized scope only: exclude owner reset/apply/rollback and map changes
 * between capture and commit. Semantic equality is not a generation ID.
 * A successful local paint is necessary but not sufficient for acknowledgment. */
typedef struct EspNativeGameplayStatusPaintCandidate_s {
    EspMapStatusMessageState baseline;
    uint8_t dirty;
    uint8_t ready;
    uint8_t painted;
} EspNativeGameplayStatusPaintCandidate;
int EspNativeGameplayStatusMessage_preparePaintCandidate(
    EspNativeGameplayStatusPaintCandidate* candidate);
int EspNativeGameplayStatusMessage_canCommitPaintCandidate(
    const EspNativeGameplayStatusPaintCandidate* candidate);
int EspNativeGameplayStatusMessage_paintCandidate(
    EspNativeGameplayStatusPaintCandidate* candidate);
int EspNativeGameplayStatusMessage_commitPaintCandidate(
    EspNativeGameplayStatusPaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt, int statusPainted);
void EspNativeGameplayStatusMessage_abortPaintCandidate(
    EspNativeGameplayStatusPaintCandidate* candidate);

/* One allocation-free diagnostic dump of the resident FORCE_MESSAGE corpus. */
void EspNativeGameplayStatusMessage_logCorpus(void);

const char* EspNativeGameplayStatusMessage_applyStatusName(
    EspNativeGameplayStatusMessageApplyStatus status);

#ifdef __cplusplus
}
#endif

#endif
