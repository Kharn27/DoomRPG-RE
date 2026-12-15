#ifndef DOOMRPG_ESP32_SAVE_RESUME_H
#define DOOMRPG_ESP32_SAVE_RESUME_H

#include <stdint.h>

// SAVE-owned receipt: one serialized checkpoint admission, never an SD write
// or a second map. Identity fields are frozen before the priming phase.
typedef enum EspSaveResumeState_e {
    ESP_SAVE_RESUME_IDLE = 0,
    ESP_SAVE_RESUME_PENDING,
    ESP_SAVE_RESUME_PUBLISHED,
    ESP_SAVE_RESUME_FAILED
} EspSaveResumeState;

typedef struct EspSaveResumeReceipt_s {
    uint32_t runtimeFNV, sourceBytes, sourceCrc, recordCrc;
    uint16_t version, fileBytes;
    uint8_t slot, role, map, state;
} EspSaveResumeReceipt;

// Caller owns final-world presentation. An active resident session alone
// is not evidence that the final world/HUD reached the physical screen.
static inline int EspSaveResume_tryPublish(EspSaveResumeReceipt* receipt,
    uint8_t map, uint32_t runtimeFNV, uint32_t sourceBytes, uint32_t sourceCrc,
    int active, int loading) {
    if (!receipt || receipt->state != ESP_SAVE_RESUME_PENDING ||
        !active || loading || map != receipt->map ||
        runtimeFNV != receipt->runtimeFNV || sourceBytes != receipt->sourceBytes ||
        sourceCrc != receipt->sourceCrc) return 0;
    receipt->state = ESP_SAVE_RESUME_PUBLISHED;
    return 1;
}

static inline int EspSaveResume_abort(EspSaveResumeReceipt* receipt) {
    if (!receipt || receipt->state != ESP_SAVE_RESUME_PENDING) return 0;
    receipt->state = ESP_SAVE_RESUME_FAILED;
    return 1;
}

// Cooperative deadline starts after synchronous restore, not before BSP I/O.
// Unsigned subtraction tolerates millis() wrap; no retry or blocking loop.
enum { ESP_SAVE_RESUME_TIMEOUT_MS = 120000U };
static inline int EspSaveResume_expired(uint32_t now, uint32_t started) {
    return (uint32_t)(now - started) >= ESP_SAVE_RESUME_TIMEOUT_MS;
}

#endif
