#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_COMBAT_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_COMBAT_H

#include <stdint.h>

#include "esp_native_gameplay_action.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EspNativeGameplayMonsterCombatView_s {
    uint32_t sourceArenaFNV1a;
    uint32_t attacks;
    uint32_t hits;
    uint32_t crits;
    uint32_t misses;
    uint32_t kills;
    uint32_t xpApplied;
    uint32_t currentMonsterFNV1a;
    uint16_t pendingSpriteIndex;
    uint16_t painSpriteIndex;
    uint8_t pending;
    uint8_t active;
    uint8_t standardWeaponsOwned;
    uint8_t reserved;
} EspNativeGameplayMonsterCombatView;

struct DoomRPG_s;

#define ESP_NATIVE_GAMEPLAY_SPLASH_MAX_HITS 8U

typedef struct EspNativeGameplaySplashHit_s {
    uint16_t spriteIndex;
    uint8_t healthComponent;
    uint8_t armorComponent;
} EspNativeGameplaySplashHit;

/* Each splash batch applies the legacy cardinal/diagonal hit ordering.
 * Multi-barrel chains with monster victims wrap consecutive batches in ONE
 * bounded snapshot transaction, so wave N can roll back wave 1 on failure.
 * Blast RNG must be interleaved with each batch's monster consequence RNG.
 * No legacy CombatEntity/Entity heap graph or map-wide buffers. */
/* One capability dispatch for all radius sources and the common impact
 * consumer. Diagnostic runner keeps its previously qualified owner set. */
#if (defined(ESP_PLATFORM) && (!defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER)) || (defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST)
#define ESP_NATIVE_GAMEPLAY_FAMILY_COMBAT 1
#else
#define ESP_NATIVE_GAMEPLAY_FAMILY_COMBAT 0
#endif
typedef enum {
    ESP_NATIVE_RADIUS_DEATH_UNOWNED=0,
    ESP_NATIVE_RADIUS_DEATH_ORDINARY=1,
    ESP_NATIVE_RADIUS_DEATH_PREPARED_FAMILY=2
} EspNativeRadiusDeathHandler;
static inline EspNativeRadiusDeathHandler EspNativeGameplayMonsterCombat_radiusHandler(uint8_t subtype) {
    if (subtype >= 14U) return ESP_NATIVE_RADIUS_DEATH_UNOWNED;
    switch (subtype) {
        case 7U:
            return ESP_NATIVE_GAMEPLAY_FAMILY_COMBAT ?
                ESP_NATIVE_RADIUS_DEATH_PREPARED_FAMILY : ESP_NATIVE_RADIUS_DEATH_UNOWNED;
        case 8U: case 12U: case 13U:
            return ESP_NATIVE_RADIUS_DEATH_UNOWNED;
        default: return ESP_NATIVE_RADIUS_DEATH_ORDINARY;
    }
}
/* True only while a staged spatial change invalidates a dry-run hit count. */
int EspNativeGameplayMonsterCombat_splashSpatialChanged(uint32_t sequence);
int EspNativeGameplayMonsterCombat_beginSplashSequence(
    struct DoomRPG_s* runtime, uint32_t sequence);
int EspNativeGameplayMonsterCombat_cancelSplashSequence(
    struct DoomRPG_s* runtime);
/* Validate any mixed history before arming an irreversible player death. */
int EspNativeGameplayMonsterCombat_prepareSplashCommit(uint32_t sequence);
int EspNativeGameplayMonsterCombat_commitSplashSequence(
    uint32_t sequence);
/* Terminal success only, after PlayerDeath arm; suppresses obsolete level-up
 * presentation but retains committed gameplay XP and staged audio. */
int EspNativeGameplayMonsterCombat_splashSequenceArmed(uint32_t sequence);
int EspNativeGameplayMonsterCombat_commitTerminalSplashSequence(
    uint32_t sequence);
/* Publish staged original monster pain/death sounds only after the enclosing
 * barrel transaction can no longer roll back. Non-allocating, one shot. */
int EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(
    uint32_t sequence);
int EspNativeGameplayMonsterCombat_applySplash(
    struct DoomRPG_s* runtime,
    const EspNativeGameplaySplashHit* hits,
    uint8_t count,
    uint32_t sequence);

/* Present any XP level-up popup only after the initiating action's
 * final settle frame; never let the action renderer overwrite the modal. */
int EspNativeGameplayMonsterCombat_finishSplashPresentation(
    uint32_t sequence);

/* Explicit SELECT/feedback service/reset chain; old GNU wrappers retired.
 * SELECT: Transition -> MonsterCombat -> ActionEngine -> raw event leaf.
 * Service: HUB gate -> MonsterState -> raw ActionEngine -> pending/redraw.
 * Reset: Combat -> MonsterState -> raw ActionEngine. */
EspNativeGameplayActionStatus EspNativeGameplayMonsterCombat_executeSelect(
    const EspNativeGameplayInputState* intent,
    EspNativeGameplayActionResult* outResult);
int EspNativeGameplayMonsterCombat_actionService(struct DoomRPG_s* runtime);
void EspNativeGameplayMonsterCombat_actionReset(void);

/* Generic immediate revival: one settled eligible corpse, no new RNG,
 * no action on unknown/legacy history. Returns 1 only after publication. */
int EspNativeGameplayMonsterCombat_tryReviveNearby(uint16_t caster);
void EspNativeGameplayMonsterCombat_reset(void);
int EspNativeGameplayMonsterCombat_isReady(void);
const EspNativeGameplayMonsterCombatView* EspNativeGameplayMonsterCombat_view(void);

/* Legacy Render_renderSpriteObject reads monster->damageBlendTime, which is
 * set by Combat_spawnBloodParticles() to exactly +100ms on a real hit.
 * The native pain pose lasts 250ms, so DO NOT brighten the full pose. */
int EspNativeGameplayMonsterCombat_damageBlend(
    uint16_t spriteIndex, uint32_t nowMs);
/* Read-only presentation admission: on a confirmed non-lethal hit, defer
 * THAT monster's retaliation until its native pain6/250ms pose settles.
 * Never advances gameplay RNG, combat state or monster turns. */
int EspNativeGameplayMonsterCombat_painSettling(
    uint16_t spriteIndex, uint32_t nowMs);

#ifdef __cplusplus
}
#endif

#endif
