#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_ACTION_ENGINE_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_ACTION_ENGINE_H

#include "esp_native_gameplay_action.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoomRPG_s;

#define ESP_NATIVE_GAMEPLAY_ACTION_REMOVED_SNAPSHOT_MAX_BYTES 128U
#define ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX 5U
#define ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES 24U

typedef struct EspNativeGameplayActionRemovedSnapshot_s {
    uint32_t sourceArenaFNV1a;
    uint32_t stateFNV1a;
    uint16_t spriteCount;
    uint16_t removedBytes;
    uint16_t removedCount;
    uint8_t targetMapId;
    uint8_t reserved0;
    uint8_t removedBits[ESP_NATIVE_GAMEPLAY_ACTION_REMOVED_SNAPSHOT_MAX_BYTES];
} EspNativeGameplayActionRemovedSnapshot;

typedef enum EspNativeGameplayActionFeedback_e {
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_NONE = 0,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_NOTHING = 1,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_FIRE_CLEARED = 2,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_DOOR_CLEARED = 3,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PASS_TURN = 4,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PICKUP = 5,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_DAMAGE = 6,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT = 7,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_NO_EFFECT = 8,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TRAPPED = 9,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_NO_AMMO = 10,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_COMBAT_TEXT = 11,
    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_STATUS_TEXT = 12
} EspNativeGameplayActionFeedback;

/* Allocation-free transient top-bar queue shared by native gameplay actions.
 * Queue/cancel form a tiny transaction: cancel succeeds only while the same
 * feedback is still pending and has not yet been presented. */
int EspNativeGameplayActionEngine_queueFeedback(
    EspNativeGameplayActionFeedback feedback);
/* Dynamic text remains a bounded transient presentation lease. Pickup feedback
 * requests the recovered 2 px / 500 ms white viewport border; incoming damage
 * uses the recovered legacy 0xBB0000 red border. Player-hit text is top-bar
 * only: enemy blood is owned by a separate bounded viewport overlay. The 944
 * RGB565 border pixels are snapshotted in 1888 B bounded static storage,
 * never heap. */
int EspNativeGameplayActionEngine_queueTextFeedback(
    EspNativeGameplayActionFeedback feedback,
    const char* text,
    uint16_t viewportFlashMs);
/*
 * Monster -> player impact direction in the player's CURRENT cardinal view.
 * The pure contract uses world positions from MonsterPosition and the exact
 * 64-unit step from EspPlayerView_cardinalBasis(). No trig, RNG or allocation.
 * Ties resolve forward/back before left/right. Coincident positions fail closed.
 */
typedef enum EspNativeGameplayDamageSide_e {
    ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_NONE = 0,
    ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_FRONT = 1,
    ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_RIGHT = 2,
    ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_BACK = 3,
    ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_LEFT = 4
} EspNativeGameplayDamageSide;

static inline EspNativeGameplayDamageSide
EspNativeGameplayDamageSide_fromWorld(int32_t playerX, int32_t playerY,
                                      int32_t stepX, int32_t stepY,
                                      int32_t attackerX, int32_t attackerY) {
    int64_t dx;
    int64_t dy;
    int64_t front;
    int64_t right;
    uint64_t absFront;
    uint64_t absRight;
    /* Check the cardinal basis before any multiplication: unknown callers
     * must not overflow the pure projection by supplying arbitrary steps. */
    if (!((stepX == 64 || stepX == -64) && stepY == 0) &&
        !((stepY == 64 || stepY == -64) && stepX == 0)) {
        return ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_NONE;
    }
    dx = (int64_t)attackerX - playerX;
    dy = (int64_t)attackerY - playerY;
    if (dx == 0 && dy == 0) return ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_NONE;
    front = dx * stepX + dy * stepY;
    right = dy * stepX - dx * stepY;
    absFront = (uint64_t)(front < 0 ? -front : front);
    absRight = (uint64_t)(right < 0 ? -right : right);
    if (absFront >= absRight) {
        return front > 0 ? ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_FRONT
                         : ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_BACK;
    }
    return right > 0 ? ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_RIGHT
                     : ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_LEFT;
}

/* Direction is a scalar attribute of the EXISTING red viewport flash:
 * ONE 500ms timer owns three shared 105ms ON / 65ms GAP pulses, for both
 * the 2px red contour and the 10px translucent inner side (12px total).
 * No independent direction FIFO, tick or pulse scheduler belongs here. */
typedef struct EspNativeGameplayDamageCue_s {
    uint32_t probe;
    uint16_t attackerSprite;
    uint8_t side;
    uint8_t reserved;
} EspNativeGameplayDamageCue;

/* Bracket synchronous retaliation -> ordered-member -> FX work.
 * The direction scalar is attached at COMMIT; one ordinary border paint
 * follows synchronous FX work in this same loopTask iteration. */
void EspNativeGameplayActionEngine_beginMonsterVisualWork(void);
void EspNativeGameplayActionEngine_endMonsterVisualWork(void);
/* The single existing DAMAGE flash publisher invokes this optional native
 * visual-only callback immediately BEFORE painting its first red border.
 * In particular, it must NOT invoke it for intermediate monster-visual frames
 * before the flash is eligible. NULL disables optional impact art in host
 * fixtures and during early boot. No second clock or physical present. */
void EspNativeGameplayActionEngine_setImpactPainter(void (*paint)(void));

/* Opt-in only for nonlethal monster retaliation: its frame/feedback is still
 * committed as usual, but postpone the existing border and text until
 * the current monster-visual work ends so both paint in ONE frame.
 * Lethal deaths, traps and barrel damage never opt in. Presentation-only. */
void EspNativeGameplayActionEngine_stageNonlethalMonsterFlash(void);

/* Attach the committed attack's side to the existing red flash.
 * Multiple hits in one turn resolve to the most recently committed side.
 * The existing viewport flash drives ALL three pulses: 2px opaque perimeter
 * and 10px translucent inner direction are painted/restored TOGETHER.
 * This call itself allocates no new presentation, timestamp or timer. */
int EspNativeGameplayActionEngine_queueDirectionalDamage(
    uint32_t attackProbe, uint16_t attackerSprite,
    EspNativeGameplayDamageSide side);

/* Legacy Hud keeps at most five queued messages. This bounded batch API is
 * intentionally narrow: it lets one committed multi-pickup tile publish the
 * same ordered "Got ..." sequence without importing Hud_t or heap ownership. */
int EspNativeGameplayActionEngine_queuePickupFeedbackBatch(
    const char* const* texts,
    uint8_t count,
    uint16_t viewportFlashMs);
int EspNativeGameplayActionEngine_cancelQueuedFeedback(
    EspNativeGameplayActionFeedback feedback);
/* Full native frame producers call this immediately before present so an active
 * viewport flash can refresh its small border snapshot from fresh world pixels. */
void EspNativeGameplayActionEngine_markFreshFrame(void);

/*
 * Permanent native SELECT fallback behind the already-validated tile-event
 * action path. The legacy ordering remains event first, then an 8-tile trace.
 * This owner contains only compact map-local action state; it never imports
 * legacy Entity_t/Player_t/Combat_t ownership.
 */
/* One direct subtype8 origin. Run requires an active caller-owned splash
 * snapshot and originating attack rollback. No mixed source admission. */
typedef struct EspNativeGameplayDeathBlastPlan_s {
    uint16_t sourceSprite, worldX, worldY;
    uint8_t monsterCount, playerCount;
} EspNativeGameplayDeathBlastPlan;
typedef struct EspNativeGameplayDeathBlastResult_s {
    uint16_t monsterHits, playerMessageDamage;
    uint8_t lethal, deathRand;
} EspNativeGameplayDeathBlastResult;
int EspNativeGameplayActionEngine_prepareDeathBlast(
    uint16_t sourceSprite, EspNativeGameplayDeathBlastPlan* outPlan);
int EspNativeGameplayActionEngine_runDeathBlast(
    struct DoomRPG_s* runtime, uint32_t sequence,
    const EspNativeGameplayDeathBlastPlan* plan,
    EspNativeGameplayDeathBlastResult* outResult);

/* Enemy-owned barrel target, after the existing ordered attack animation.
 * No player ammo or turn request. Preflight is safe before attack admission. */
int EspNativeGameplayActionEngine_enemyBarrelReady(uint16_t sprite);
int EspNativeGameplayActionEngine_enemyBarrelImpact(
    struct DoomRPG_s* runtime, uint32_t sequence, uint16_t rootSprite);

void EspNativeGameplayActionEngine_reset(void);
int EspNativeGameplayActionEngine_service(struct DoomRPG_s* doomRpg);

/* Pointer-free semantic snapshot of map-local sprite removals owned by the
 * action engine (currently fire clears; future destructible removals may reuse
 * the same owner). Transient feedback/animation/counters are never persisted. */
int EspNativeGameplayActionEngine_snapshotRemoved(
    EspNativeGameplayActionRemovedSnapshot* outSnapshot);
int EspNativeGameplayActionEngine_restoreRemoved(
    const EspNativeGameplayActionRemovedSnapshot* snapshot);
uint32_t EspNativeGameplayActionEngine_removedFingerprint(void);

/* Explicit ActionEngine SELECT leaf: after Transition and MonsterCombat, run
 * raw event SELECT before the generic entity trace. No linker indirection. */
EspNativeGameplayActionStatus EspNativeGameplayActionEngine_executeSelect(
    const EspNativeGameplayInputState* intent,
    EspNativeGameplayActionResult* outResult);

/* Read-only cross-layer diagnostic witness: when the generic trace selects an
 * enemy, the native combat trace must resolve the same sprite before arming.
 * Populated only by that specific generic route; no extra world trace or RNG. */
int EspNativeGameplayActionEngine_deferredMonsterTarget(
    uint32_t sequence, uint16_t* outSprite, uint16_t* outTile,
    uint8_t* outSubtype);

/* ActionEngine's read-only action/removed/fire/crate projection is an
 * explicit private layer over canonical EspMapSpriteTopology_*Base getters.
 * The public topology read is owned by MonsterCombat, no linker --wrap. */
int EspNativeGameplayActionEngine_getVisualState(uint32_t spriteIndex,
                                                 uint8_t* outVisualState);
int EspNativeGameplayActionEngine_getEntity(uint32_t spriteIndex,
                                            uint8_t* outType,
                                            uint8_t* outSubType,
                                            uint16_t* outLinkState,
                                            uint16_t* outLinkOrder);

/*
 * esp_native_gameplay_present_gate.c now owns the native public facade for
 * Esp32PlatformVideo_present(). The historical action implementation is now a
 * private base leaf: compact native presentation families may compose in front
 * of it without becoming a second linker wrapper or bypassing action feedback.
 */
int EspNativeGameplayActionEngine_present(void);
int EspNativeGameplayActionEngine_presentBase(void);

/* Pure map identity check; never ensure/reset the removed-bit owner. */
int EspNativeGameplayActionEngine_isResidentForCurrentMap(void);

/* Read-only admission for an invisible continuation frame reuse. */
int EspNativeGameplayActionEngine_moveFrameQuiet(void);

#ifdef __cplusplus
}
#endif

#endif
