#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_FACING_LABEL_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_FACING_LABEL_H

#include <stdint.h>
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_NATIVE_GAMEPLAY_FACING_LABEL_NAME_BYTES 17U
#define ESP_NATIVE_GAMEPLAY_FACING_LABEL_NO_INDEX 0xffffU

typedef struct EspNativeGameplayFacingLabelView_s {
    char name[ESP_NATIVE_GAMEPLAY_FACING_LABEL_NAME_BYTES];
    uint16_t spriteIndex;
    uint16_t lineIndex;
    uint16_t defTile;
    uint16_t tileIndex;
    uint8_t type;
    uint8_t subtype;
    uint8_t distance;
    uint8_t isLine;
    uint8_t active;
    uint8_t displayable;
    uint8_t dirty;
    uint8_t reserved;
} EspNativeGameplayFacingLabelView;

/*
 * Compact derived equivalent of legacy Player.facingEntity for top-bar
 * presentation. No Entity_t pointer survives: only the currently resolved
 * target and its one on-demand 16-byte EntityDef name are retained.
 */
void EspNativeGameplayFacingLabel_reset(void);
int EspNativeGameplayFacingLabel_refresh(const char* reason);
/* Read-only facing owner; requires serialized, already resident map owners.
 * Trace settled provisional world outside the dynamic render scope without
 * advancing combat visual timers. Private uninstalled resurrection deltas
 * are not visible. On failure leaves output untouched. Not a publication API. */
int EspNativeGameplayFacingLabel_deriveCandidate(
    EspNativeGameplayFacingLabelView* out);
const EspNativeGameplayFacingLabelView* EspNativeGameplayFacingLabel_view(void);

/* The top-bar compositor clears dirty only after the derived fallback was
 * actually painted (or an empty fallback was explicitly restored). */
int EspNativeGameplayFacingLabel_isDirty(void);
void EspNativeGameplayFacingLabel_markPainted(void);

/* Borrow the already resolved label for a serialized candidate frame.
 * Does not trace or initialize map owners. Caller must exclude refresh/reset
 * and map changes until publication; byte equality is not a generation ID.
 * Only acknowledge when the facing fallback (including empty) was painted,
 * not when timed feedback or a status message took priority. */
typedef struct EspNativeGameplayFacingPaintCandidate_s {
    EspNativeGameplayFacingLabelView baseline;
    uint8_t ready;
} EspNativeGameplayFacingPaintCandidate;
int EspNativeGameplayFacingLabel_preparePaintCandidate(
    EspNativeGameplayFacingPaintCandidate* out);
int EspNativeGameplayFacingLabel_canCommitPaintCandidate(
    const EspNativeGameplayFacingPaintCandidate* candidate);
int EspNativeGameplayFacingLabel_commitPaintCandidate(
    EspNativeGameplayFacingPaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt, int fallbackPainted);
void EspNativeGameplayFacingLabel_abortPaintCandidate(
    EspNativeGameplayFacingPaintCandidate* candidate);

#ifdef __cplusplus
}
#endif

#endif
