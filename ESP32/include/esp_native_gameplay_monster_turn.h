#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_TURN_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_MONSTER_TURN_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct DoomRPG_s;

typedef enum EspNativeGameplayMonsterTurnReason_e {
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_NONE = 0,
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE = 1,
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_ROTATE = 2,
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK = 3,
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN = 4,
    ESP_NATIVE_GAMEPLAY_MONSTER_TURN_SELECT_DOOR = 5
} EspNativeGameplayMonsterTurnReason;

typedef enum EspNativeGameplayMonsterMemberProbeStatus_e {
    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID = 0,
    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK = 1,
    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED = 2,
    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE = 3
} EspNativeGameplayMonsterMemberProbeStatus;

typedef struct EspNativeGameplayMonsterTurnView_s {
    uint32_t sourceArenaFNV1a;
    uint32_t scheduledTurns;
    uint32_t probes;
    uint32_t attackProbes;
    uint32_t noAttackTurns;
    uint32_t ambiguousTurns;
    uint32_t movementDeferredTurns;
    uint32_t observedPlayerAttacks;
    uint16_t lastAttackerSpriteIndex;
    /* Exact producer identity for the ranged >=217 movement branch.  This is
     * distinct from lastAttackerSpriteIndex because no attack probe exists
     * when the legacy AI chooses movement. */
    uint16_t lastMovementSpriteIndex;
    uint8_t lastReason;
    uint8_t active;
} EspNativeGameplayMonsterTurnView;

/* Explicit session-coordinator hook after the full player-resource leaf,
 * including early fatal exits. Preserve legacy ordered monster admission. */
void EspNativeGameplayMonsterTurn_afterPlayerResourcesService(struct DoomRPG_s* doomRpg);
int EspNativeGameplayMonsterTurn_barrelTarget(uint32_t probe,
                                              uint16_t* sprite, uint16_t* tile);
/* Exact ephemeral producer gate for the selected synchronous movement.
 * The no-move fallback consumes no second AI byte. */
int EspNativeGameplayMonsterTurn_movementGate(uint16_t spriteIndex,
                                              uint16_t sourceTile,
                                              int* ready, uint8_t* aiByte);
int EspNativeGameplayMonsterTurn_fallbackNoMove(struct DoomRPG_s* doomRpg,
                                                uint16_t spriteIndex,
                                                uint16_t sourceTile);
int EspNativeGameplayMonsterTurn_isFallbackProbe(uint32_t probe);
void EspNativeGameplayMonsterTurn_reset(void);
/* Explicit semantic request for non-monster player attacks (for example
 * destructibles) that still call legacy Game_advanceTurn(). The request is
 * observed after the action service returns, just like the existing combat
 * counter path, and can be cancelled while a caller still owns rollback. */
int EspNativeGameplayMonsterTurn_requestPlayerAttack(uint32_t inputSequence);
int EspNativeGameplayMonsterTurn_cancelPlayerAttack(uint32_t inputSequence);
/* Preflight the turn producer before committing an inventory consumable. */
int EspNativeGameplayMonsterTurn_canRequestPassTurn(void);
int EspNativeGameplayMonsterTurn_requestPassTurn(uint32_t inputSequence);
/* Successful SELECT door events call legacy Game_advanceTurn() unless the
 * script explicitly paused progression (dialog/password). Ordinary native door
 * commits use this explicit producer after their shared render succeeds, so a
 * newly revealed monster can participate in the same semantic turn. */
int EspNativeGameplayMonsterTurn_requestSelectDoor(uint32_t inputSequence);
int EspNativeGameplayMonsterTurn_requestBlockedAutomapMove(
    uint32_t inputSequence);

/* Prospective stationary subtype10 ordinary branch. No candidate-selection
 * owner yet: special draws <84 must remain deferred. No turn publication,
 * movement, animation or player mutation. Bounded no-refill preview only. */
typedef enum EspNativeSubtype10PreviewDecision_e {
    ESP_NATIVE_SUBTYPE10_PREVIEW_INVALID=0,
    ESP_NATIVE_SUBTYPE10_PREVIEW_DEFER_CORPSE=1,
    ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK=2,
    ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE=3,
    ESP_NATIVE_SUBTYPE10_PREVIEW_NO_IMMEDIATE_MOVE=4
} EspNativeSubtype10PreviewDecision;
typedef struct EspNativeSubtype10Preview_s {
    int32_t calcHit;
    int32_t damage;
    int32_t armorDamage;
    uint8_t decision, specialByte, aiByte, alternateBefore, alternateAfter;
    uint8_t weapon, loops, draws, hitLoops, missProjectileRng;
} EspNativeSubtype10Preview;
int EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(
    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,
    EspNativeSubtype10Preview* out);

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
int EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(
    struct DoomRPG_s* doomRpg, uint16_t spriteIndex);
#endif

/*
 * Ordered active-list leaf. The turn scheduler calls this for exactly one
 * activated monster at a time. It performs only Entity_aiThink's immediate
 * attack gate against the settled player:
 *   NO_IMMEDIATE_ATTACK -> caller may run aiMoveToGoal
 *   RANGED_MOVE         -> caller runs the >=217 movement branch
 *   ATTACK_PUBLISHED    -> one rollback-exact probe is now in flight
 *
 * It never scans or chooses another monster.
 */
EspNativeGameplayMonsterMemberProbeStatus
EspNativeGameplayMonsterTurn_probeActiveMember(
    struct DoomRPG_s* doomRpg,
    uint16_t spriteIndex);

/*
 * Resume the exact legacy Entity_aiMoveToGoal() attack gate after live movement
 * has committed. Ordinary i==1 subtypes (1/5) are handled directly here;
 * i==3 subtypes (4/13) dispatch to ThreeGoalTurn, which may append one bounded
 * three-loop attack probe after its committed movement chain.
 */
int EspNativeGameplayMonsterTurn_postMoveGoal(struct DoomRPG_s* doomRpg,
                                              uint16_t spriteIndex,
                                              uint16_t sourceTile,
                                              uint16_t destTile);

/*
 * Permanent producer boundary used by ThreeGoalTurn once subtype 4/13 reaches
 * the exact post-move attack gate. It validates the committed destination,
 * cardinal trace, three-loop weapon contract and rollback-exact prospective
 * combat roll, then appends at most one undelivered attack probe to the current
 * monster turn. A second simultaneous attack remains fail-closed until ordered
 * multi-attacker delivery has its own owner.
 */
int EspNativeGameplayMonsterTurn_publishThreeGoalAttack(
    struct DoomRPG_s* doomRpg,
    uint16_t spriteIndex,
    uint16_t sourceTile,
    uint16_t destTile,
    uint8_t goalStep);

const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void);

#ifdef __cplusplus
}
#endif

#endif
