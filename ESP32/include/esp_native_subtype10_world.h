#ifndef ESP_NATIVE_SUBTYPE10_WORLD_H
#define ESP_NATIVE_SUBTYPE10_WORLD_H

#include "esp_native_subtype10_reservation.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Persistent logical history, owned together because reservation validity
 * depends on lifecycle. DeathOrigins remains in MonsterCombat. Pending cast,
 * pause, sight and UI intents are transient and must keep their own owners.
 * This is an in-memory owner, NOT a SAVE wire format. */
typedef struct EspNativeSubtype10World_s {
    EspNativeMonsterLifecycle lifecycle;
    EspNativeSubtype10Reservations reservations;
} EspNativeSubtype10World;

typedef enum EspNativeSubtype10WorldSource_e {
    ESP_SUBTYPE10_WORLD_FRESH_MAP=1,
    ESP_SUBTYPE10_WORLD_LEGACY_LOAD=2
} EspNativeSubtype10WorldSource;

/* Explicit session-boundary operations, not called from any production
 * service yet. FRESH_MAP is a caller guarantee from the true map bootstrap,
 * never an inference from living HP, empty drops, or matching arena. A
 * legacy LOAD binds unknown history even if every monster is alive.
 * No lazy initialization, no replacement of an existing same/different
 * arena, no SAVE upgrade, and no weapon18 admission in this milestone.
 * Caller must own the complete serialized map transition. */
int EspNativeSubtype10World_begin(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Pure read of the bound history, including UNKNOWN. Not a readiness
 * predicate: later consumers must cross-check live owners and provider.
 * Returned pointer is borrowed only within a serialized owner operation. */
const EspNativeSubtype10World* EspNativeSubtype10World_view(uint32_t arena);

/* Retire the exact bound arena only after all transactions are quiescent.
 * Same-arena reload still requires explicit retirement at the boundary.
 * No forced reset or hidden replacement on read. */
int EspNativeSubtype10World_retire(uint32_t arena);

#ifdef __cplusplus
}
#endif
#endif
