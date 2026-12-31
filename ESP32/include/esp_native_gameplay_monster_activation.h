#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_H

#include <stdint.h>

#include "esp_native_gameplay_monster_turn.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES 1024U
#define ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_BYTES \
    (ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES / 8U)
#define ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER 64U

typedef struct EspNativeGameplayMonsterActivationSnapshot_s {
    uint32_t sourceArenaFNV1a;
    uint32_t stateFNV1a;
    uint16_t activeOrder[ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER];
    uint8_t activeBits[ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_BYTES];
    uint16_t activatedCount;
    uint8_t activeOrderCount;
    uint8_t reserved0;
} EspNativeGameplayMonsterActivationSnapshot;

/*
 * Compact map-session equivalent of legacy Game_activate(). A monster becomes
 * active when the native BSP renderer admits its map sprite, and remains active
 * for the map session. First activation order is retained in one bounded compact
 * array so turn consumers can reproduce the legacy circular-list iteration
 * without importing Entity_t / EntityMonster_t pointer ownership.
 */
/* Explicit composition boundary for MonsterTurn -> activation filtering.
 * serviceTurn() owns deferred destructible-turn flush and producer/filter sync;
 * turnView() is side-effect-free and exposes only the last serviced filtered
 * view to downstream attack/movement consumers. */
int EspNativeGameplayMonsterActivation_serviceTurn(void);
const EspNativeGameplayMonsterTurnView*
EspNativeGameplayMonsterActivation_turnView(void);

int EspNativeGameplayMonsterActivation_observeVisible(uint16_t spriteIndex,
                                                      uint8_t subtype,
                                                      uint16_t tileIndex);
int EspNativeGameplayMonsterActivation_isActive(uint16_t spriteIndex);
uint32_t EspNativeGameplayMonsterActivation_count(void);
/* Number of previously activated members restored from checkpoint. This
 * ephemeral baseline prevents re-playing sight cries for save-loaded actors.
 * Snapshot V9 ABI is unchanged. Fresh maps always return zero. */
uint32_t EspNativeGameplayMonsterActivation_soundRestoreBaseline(void);
int EspNativeGameplayMonsterActivation_getOrdered(uint32_t ordinal,
                                                  uint16_t* outSpriteIndex);

/* Read-only serialized fresh-bootstrap prefix. No ensure/reset, no
 * activation or audio publication. The borrowed array is not a SAVE image. */
int EspNativeGameplayMonsterActivation_currentOrder(uint32_t arena,
    const uint16_t** outSprites,uint32_t* outCount);
int EspNativeGameplayMonsterActivation_initialOrder(uint32_t arena,
    const uint16_t** outSprites,uint32_t* outCount);

/* Transaction-owned ordered observations, not the first-ever gate or a SAVE
 * snapshot. The serialized outer owner keeps this storage alive and does not
 * write it while borrowed. One scope only; no nested capture or turn service.
 * Begin does not ensure/rebind the gate. Ticket is nonzero and never reused
 * even after reset; reset invalidates the borrow. Capture alone cannot commit
 * world history or publish the old gate. The matching outer owner must close
 * or abort before releasing storage. */
#define ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX 100U
typedef struct EspNativeMonsterActivationCapture_s {
    uint32_t arena;
    uint32_t ticket;
    uint16_t sprites[ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX];
    uint16_t count;
    uint8_t failed;
    uint8_t reserved;
} EspNativeMonsterActivationCapture;

int EspNativeGameplayMonsterActivation_beginCapture(uint32_t arena,
    EspNativeMonsterActivationCapture* capture);
const EspNativeMonsterActivationCapture*
EspNativeGameplayMonsterActivation_readCapture(
    const EspNativeMonsterActivationCapture* capture,uint32_t ticket);
int EspNativeGameplayMonsterActivation_abortCapture(
    EspNativeMonsterActivationCapture* capture,uint32_t ticket);

struct EspNativeGameplayMonsterView_s;
struct EspNativeGameplayMonsterPositionView_s;
struct EspNativeSubtype10DeathOrigins_s;
/* Commit only at the serialized outer gameplay success boundary. The exact
 * capture stays open on refusal; success consumes it, including empty/replay
 * batches. World history must be known and consistent with final live owners.
 * Old gate retains its first-ever prefix of 64; overflow is deferred there
 * once per distinct observation in this scope, not lost from the live ring.
 * No other fallible operation may follow unless the caller owns joint undo.
 * No UNKNOWN fallback, automatic death repair or production admission. */
int EspNativeGameplayMonsterActivation_commitCapture(
    EspNativeMonsterActivationCapture* capture,uint32_t ticket,
    const struct EspNativeGameplayMonsterView_s* monsters,
    const struct EspNativeGameplayMonsterPositionView_s* positions,
    const struct EspNativeSubtype10DeathOrigins_s* origins);

/* Atomic re-admission of a revived actor. Callback owns the actual
 * world/record/topology commit; on refusal the gate is untouched. No
 * callbacks, rendering or yield after the commit and before gate reorder. */
typedef int (*EspNativeMonsterRevivalPublish)(void* context);
int EspNativeGameplayMonsterActivation_publishRevival(uint32_t arena,
    uint16_t sprite, EspNativeMonsterRevivalPublish publish, void* context);

void EspNativeGameplayMonsterActivation_reset(void);
int EspNativeGameplayMonsterActivation_snapshot(
    EspNativeGameplayMonsterActivationSnapshot* outSnapshot);
int EspNativeGameplayMonsterActivation_snapshotShapeValid(
    const EspNativeGameplayMonsterActivationSnapshot* snapshot,
    uint32_t expectedArenaFNV1a);
int EspNativeGameplayMonsterActivation_restoreSnapshot(
    const EspNativeGameplayMonsterActivationSnapshot* snapshot);

/* Internal composition controls used only while the multi-active movement
 * sequencer replays one legacy active-list member through the already-proven
 * single-candidate planner. They allocate nothing and never change activation
 * lifetime/order. */
void EspNativeGameplayMonsterActivation_selectOnly(uint16_t spriteIndex);
void EspNativeGameplayMonsterActivation_clearSelection(void);
void EspNativeGameplayMonsterActivation_overrideTurnCounters(
    uint32_t movementDeferredTurns,
    uint32_t noAttackTurns);
void EspNativeGameplayMonsterActivation_clearTurnCounterOverride(void);

#ifdef __cplusplus
}
#endif

#endif
