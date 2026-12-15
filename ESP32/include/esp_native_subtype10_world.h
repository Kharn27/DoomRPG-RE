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

/* Explicit session-boundary operations. FRESH_MAP is a caller guarantee
 * from the true map bootstrap,
 * never an inference from living HP, empty drops, or matching arena. A
 * legacy LOAD binds unknown history even if every monster is alive.
 * No lazy initialization, no replacement of an existing same/different
 * arena, no SAVE upgrade, and no weapon18 admission in this milestone.
 * Caller must own the complete serialized map transition. */
int EspNativeSubtype10World_begin(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Fresh bootstrap after the actual MonsterState generation, before action
 * dispatch. The renderer may already have activated a prefix in its original
 * first-visible order; import that actual order atomically, not a rescan.
 * A zero-enemy map owns neither MonsterState nor Position allocations.
 * All views are borrowed from the serialized session; no SAVE migration. */
int EspNativeSubtype10World_beginFreshMap(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* activeSprites, uint32_t activeCount);

/* Pure borrow of the actual private MonsterCombat provenance for initial
 * fresh admission only; rejects pending/splash or wrong bound arena. */
const EspNativeSubtype10DeathOrigins*
EspNativeSubtype10World_freshDeathOrigins(uint32_t arena);

/* Historical checkpoint admission after authoritative topology/monster
 * restoration. A zero-enemy map owns no MonsterState or Position allocation;
 * only this boundary may construct its empty logical roster from the arena
 * and the independently supplied topology count. Nonempty views must match.
 * Never call for a fresh map, even if a legacy checkpoint has no dead enemies. */
int EspNativeSubtype10World_beginLegacyLoad(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions);

/* Pure identity borrow for explicit serialized session teardown, including
 * failed admission after the immutable runtime has ceased to be available. */
uint32_t EspNativeSubtype10World_boundArena(void);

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
