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

/* Same pure quiescent borrow predicate as bootstrap; does not establish
 * freshness, empty history, or authority inside pending combat/splash. */
const EspNativeSubtype10DeathOrigins*
EspNativeSubtype10World_quiescentDeathOrigins(uint32_t arena);

/* Historical checkpoint admission after authoritative topology/monster
 * restoration. A zero-enemy map owns no MonsterState or Position allocation;
 * only this boundary may construct its empty logical roster from the arena
 * and the independently supplied topology count. Nonempty views must match.
 * Never call for a fresh map, even if a legacy checkpoint has no dead enemies. */
int EspNativeSubtype10World_beginLegacyLoad(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions);

typedef enum EspNativeSubtype10LivingTransition_e {
    ESP_SUBTYPE10_LIVING_ACTIVATE=1,
    ESP_SUBTYPE10_LIVING_DEACTIVATE=2
} EspNativeSubtype10LivingTransition;

typedef enum EspNativeSubtype10LivingResult_e {
    ESP_SUBTYPE10_LIVING_INVALID=0,
    ESP_SUBTYPE10_LIVING_UNCHANGED=1,
    ESP_SUBTYPE10_LIVING_COMMITTED=2
} EspNativeSubtype10LivingResult;

/* Commit-only mutation of a living member at an authenticated, serialized
 * gameplay boundary. Caller supplies already acquired authoritative views and
 * the actual MonsterCombat origins. No ensure, rendering, RNG, sound, turn,
 * allocation, or historical activation-gate mutation. The enclosing caller
 * must have completed fallible work (or own the joint rollback); never call
 * from a speculative render or infer a deactivation from visibility.
 * UNKNOWN history, stale/mismatched owners and dead members reject unchanged.
 * The two ring orders alone may change; DROP-ONCE/reservations/fate/gib
 * history are preserved exactly. Not an admission predicate for resurrection.
 * Production composition is a separate transaction milestone. */
EspNativeSubtype10LivingResult EspNativeSubtype10World_commitLivingTransition(
    EspNativeSubtype10LivingTransition transition,uint16_t sprite,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Commit an ordered batch of distinct living sprite IDs after the enclosing
 * gameplay owner has completed its fallible work. Existing active members
 * are idempotent and do not move; new members append in supplied order.
 * All inputs (including the last member) are checked before any world write.
 * Borrowed views must remain authoritative and stable for this serialized
 * call. This leaf neither captures renderer observations nor authenticates
 * their producer/transaction; that belongs to the enclosing owner. */
EspNativeSubtype10LivingResult EspNativeSubtype10World_commitActivationBatch(
    const uint16_t* sprites,uint32_t count,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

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
