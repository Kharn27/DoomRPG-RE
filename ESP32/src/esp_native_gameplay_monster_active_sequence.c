#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_root_state.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"

#include "doomrpg_log.h"
#include "esp_native_door_animator.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_bsp_visibility.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_movement.h"
#include "esp_native_gameplay_monster_movement_probe.h"
#include "esp_native_gameplay_monster_retaliation.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "esp_native_subtype10_replay.h"
#endif
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_subtype10_world.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_gameplay_frame.h"
#include "esp_player_view_state.h"
#include "esp_perf_game_p1.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_crate_rng.h"
#endif
#if DOOMRPG_PERF_GAME_P1
#include <esp_timer.h>
#endif

#define ACTIVESEQ_TYPE_ENEMY 1U
#define ACTIVESEQ_SUBTYPE_SPECIAL_AI 10U
#define ACTIVESEQ_SUBTYPE_LIMIT 14U
#define ACTIVESEQ_NO_SPRITE 0xffffU
#define ACTIVESEQ_SPRITE_NO_ACTIVATE 0x01000000UL

typedef struct ActiveMovementSequencer_s {
    uint32_t sourceArenaFNV1a;
    uint32_t actualNoAttackSeen;
    uint32_t actualMovementSeen;
    uint32_t expandedNoAttack;
    uint32_t expandedMovement;
    uint32_t expandedTurns;
    uint32_t deliveredMembers;
    uint32_t deferredTurns;
    uint32_t turnActivationCount;
    uint32_t turnOrdinal;
    uint32_t turnDelivered;
    uint32_t pauseProbe;
    uint8_t active;
    uint8_t turnInProgress;
    uint8_t reserved[2];
    EspNativeMonsterTurnRoster turnRoster;
} ActiveMovementSequencer;

_Static_assert(ESP_NATIVE_MONSTER_TURN_ROSTER_MAX==
    ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER,"turn roster matches gate capacity");
_Static_assert(sizeof(EspNativeMonsterTurnRoster)==144U,"bounded turn-local receipt");

static ActiveMovementSequencer activeSeq;

void EspNativeGameplayMonsterActiveSequence_reset(void) {
    memset(&activeSeq,0,sizeof activeSeq);
}

int EspNativeGameplayMonsterActiveSequence_isBusy(void) {
    return activeSeq.active == 1U && activeSeq.turnInProgress != 0U;
}

static uint16_t read16le(const uint8_t* bytes) {
    if (bytes == NULL) return 0U;
    return (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8U));
}

/* Legacy Render_renderSpriteObject() calls Game_activate() as soon as an
 * admitted non-hidden monster sprite reaches the sprite-object renderer, before
 * near-plane/column clipping. The native BSP-visible admission point is the
 * equivalent permanent boundary, so activation is observed here rather than by
 * the old center-ray approximation. */
int EspNativeBspVisibility_mapSpriteVisible(
    const EspNativeBspVisibilityState* state,
    uint32_t mapSpriteIndex,
    uint32_t* outLeafIndex) {
    const EspMapSpriteTopologyView* topology;
    EspMapSprite sprite;
    uint16_t linkState;
    uint16_t tile;
    uint8_t type;
    uint8_t subtype;
    int visible = EspNativeBspVisibility_mapSpriteVisibleBase(
        state, mapSpriteIndex, outLeafIndex);

    if (!visible || mapSpriteIndex > 0xffffU) return visible;
    topology = EspMapSpriteTopology_view();
    if (topology == NULL || topology->entityTypes == NULL ||
        topology->entitySubTypes == NULL || topology->linkStatesLE == NULL ||
        mapSpriteIndex >= topology->spriteCount) {
        return visible;
    }

    type = topology->entityTypes[mapSpriteIndex];
    subtype = (uint8_t)(topology->entitySubTypes[mapSpriteIndex] & 0x7fU);
    linkState = read16le(&topology->linkStatesLE[mapSpriteIndex * 2U]);
    if (type != ACTIVESEQ_TYPE_ENEMY ||
        (linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                      ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) !=
            (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
             ESP_MAP_SPRITE_TOPOLOGY_ALIVE) ||
        !EspMapRuntime_getMapSpriteBase(mapSpriteIndex, &sprite) ||
        (sprite.info & ACTIVESEQ_SPRITE_NO_ACTIVATE) != 0U) {
        return visible;
    }

    tile = (uint16_t)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
    (void)EspNativeGameplayMonsterActivation_observeVisible(
        (uint16_t)mapSpriteIndex, subtype, tile);
    return visible;
}

static void clearCompositionOverrides(void) {
    EspNativeGameplayMonsterActivation_clearSelection();
    EspNativeGameplayMonsterActivation_clearTurnCounterOverride();
}

static void releaseDeferredDoorVisual(struct DoomRPG_s* doomRpgBase,
                                      const char* reason) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* player;
    EspNativeGameplayFrameStats frame;
    uint8_t held = EspNativeDoorAnimator_deferredCloseCount();
    uint8_t released;

    if (held == 0U) return;
    released = EspNativeDoorAnimator_releaseDeferredCloses();
    if (released == 0U) return;

    player = EspPlayerView_view();
    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL || player == NULL ||
        player->active != 1U || player->viewX != player->destX ||
        player->viewY != player->destY ||
        player->viewAngle != player->destAngle) {
        printf("[DOORANIM] POST-MONSTER-DEFER lines=%u reason=%s redraw=next-world-frame logical=closed\n",
               (unsigned int)released,
               reason != NULL ? reason : "turn-end");
        return;
    }

    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(
            EspNativeRootOwners_live()->render, (uint8_t)player->viewAngle, &frame)) {
        printf("[DOORANIM] POST-MONSTER-FAILED lines=%u reason=%s logical=closed recovery=stable-next-frame\n",
               (unsigned int)released,
               reason != NULL ? reason : "turn-end");
        return;
    }
    printf("[DOORANIM] POST-MONSTER-COMPLETE lines=%u reason=%s frame=%08x presented=%u logical=closed visual=closed\n",
           (unsigned int)released,
           reason != NULL ? reason : "turn-end",
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

static void primeMovementCounters(struct DoomRPG_s* doomRpg) {
    EspNativeGameplayMonsterActivation_clearSelection();
    EspNativeGameplayMonsterActivation_overrideTurnCounters(
        activeSeq.expandedMovement, activeSeq.expandedNoAttack);
    EspNativeGameplayMonsterMovement_service(doomRpg);
    clearCompositionOverrides();
}

static int callMovementMember(struct DoomRPG_s* doomRpg,
                              uint16_t spriteIndex,
                              int selected,
                              const char* trigger,
                              uint8_t* outCommitted) {
    int status;
    if (outCommitted != NULL) *outCommitted = 0U;
    if (selected) {
        EspNativeGameplayMonsterActivation_selectOnly(spriteIndex);
    }
    else {
        EspNativeGameplayMonsterActivation_clearSelection();
    }
    EspNativeGameplayMonsterActivation_overrideTurnCounters(
        activeSeq.expandedMovement, activeSeq.expandedNoAttack);
    status = EspNativeGameplayMonsterMovementProbe_serviceMember(
        doomRpg, trigger, outCommitted);
    clearCompositionOverrides();
    return status;
}

/* Capture the already published gate before touching any member. A known,
 * quiescent world may certify the exact living projection. If a visibility
 * observation arrived since session reconciliation, import that append-only
 * prefix here at the start of the actual turn, then borrow the receipt.
 * Unknown/unsupported history keeps the existing gate behavior; no new
 * AI action or entitlement is granted by a compatibility receipt. */
static int prepareTurnRoster(uint32_t arena){
    EspNativeMonsterTurnRoster next;
    const uint32_t gateCount=EspNativeGameplayMonsterActivation_count();
    if(gateCount>ESP_NATIVE_MONSTER_TURN_ROSTER_MAX)return 0;
    const EspNativeSubtype10World* history=EspNativeSubtype10World_view(arena);
    const uint16_t* observed=NULL;
    uint32_t observedCount=0U;
    int known=0;
    if(history&&history->lifecycle.orderKnown&&history->lifecycle.drops.count&&
       EspNativeGameplayMonsterActivation_initialOrder(arena,&observed,&observedCount)&&
       observedCount==gateCount){
        const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
        const EspNativeGameplayMonsterPositionView* positions=NULL;
        const EspNativeSubtype10DeathOrigins* origins=EspNativeSubtype10World_quiescentDeathOrigins(arena);
        if(origins&&monsters&&monsters->sourceArenaFNV1a==arena&&
           EspNativeGameplayMonsterPosition_borrow(arena,&positions)){
            known=EspNativeSubtype10World_captureTurnRoster(monsters,positions,origins,
                observed,observedCount,&next);
            if(!known&&EspNativeSubtype10World_reconcileObserved(monsters,positions,origins,
                observed,observedCount)!=ESP_SUBTYPE10_LIVING_INVALID)
                known=EspNativeSubtype10World_captureTurnRoster(monsters,positions,origins,
                    observed,observedCount,&next);
        }
    }
    if(!known){
        uint16_t sprites[ESP_NATIVE_MONSTER_TURN_ROSTER_MAX];
        for(uint32_t i=0U;i<gateCount;++i)
            if(!EspNativeGameplayMonsterActivation_getOrdered(i,&sprites[i]))return 0;
        if(!EspNativeMonsterTurnRoster_fromGate(&next,arena,sprites,gateCount))return 0;
    }
    if(activeSeq.turnRoster.source!=next.source)
        printf("[MONSTERACTIVESEQ] ROSTER arena=%08x source=%s slots=%u eligible=%u history=%s\n",
            (unsigned)arena,known?"world":"gate",(unsigned)next.count,
            (unsigned)next.liveCount,known?"certified":"compatibility");
    activeSeq.turnRoster=next;
    return 1;
}

static int readTurnMember(uint32_t ordinal,uint16_t* sprite,int* eligible){
    return activeSeq.turnRoster.count==activeSeq.turnActivationCount&&
        EspNativeMonsterTurnRoster_get(&activeSeq.turnRoster,
            activeSeq.sourceArenaFNV1a,ordinal,sprite,eligible);
}

/* An attack fence belongs to the exact frozen member, turn and probe.
 * Retaliation publishes observedAttackProbes even when its transaction
 * refuses/rolls back. That is a terminal rejection, not a successful receipt
 * and not an indefinitely pending animation. The settled producer and the
 * actual retaliation owner must agree before the suffix can run. */
typedef enum ActiveSequencePauseResult_e {
    ACTIVESEQ_PAUSE_WAIT=0,
    ACTIVESEQ_PAUSE_RESOLVED=1,
    ACTIVESEQ_PAUSE_REFUSED=2
} ActiveSequencePauseResult;

static ActiveSequencePauseResult classifyAttackPause(
    const EspNativeGameplayMonsterTurnView* actual,
    const EspNativeGameplayMonsterRetaliationView* retaliation){
    uint16_t sprite;
    int eligible=0;
    const uint32_t probe=activeSeq.pauseProbe;
    if(!actual||!probe||actual->active!=1U||
       actual->sourceArenaFNV1a!=activeSeq.sourceArenaFNV1a||
       actual->noAttackTurns!=activeSeq.actualNoAttackSeen||
       actual->attackProbes!=probe||!activeSeq.turnOrdinal||
       !readTurnMember(activeSeq.turnOrdinal-1U,&sprite,&eligible)||!eligible||
       actual->lastAttackerSpriteIndex!=sprite)
        return ACTIVESEQ_PAUSE_REFUSED;
    if(!retaliation)return ACTIVESEQ_PAUSE_WAIT;
    if(retaliation->active!=1U||
       retaliation->sourceArenaFNV1a!=activeSeq.sourceArenaFNV1a||
       retaliation->lastResolvedProbe>retaliation->observedAttackProbes)
        return ACTIVESEQ_PAUSE_REFUSED;
    if(retaliation->observedAttackProbes<probe)return ACTIVESEQ_PAUSE_WAIT;
    if(retaliation->observedAttackProbes==probe&&
       retaliation->lastResolvedProbe==probe&&
       retaliation->lastAttackerSpriteIndex==sprite)
        return ACTIVESEQ_PAUSE_RESOLVED;
    return ACTIVESEQ_PAUSE_REFUSED;
}

static void abortAttackFence(struct DoomRPG_s* doomRpg,const char* cause){
    ++activeSeq.deferredTurns;
    printf("[MONSTERACTIVESEQ] DEFER turn=%u ordinal=%u/%u probe=%u cause=%s prefixCommitted=yes suffix=discarded rngConsumed=0-additional\n",
        (unsigned)activeSeq.expandedTurns,(unsigned)activeSeq.turnOrdinal,
        (unsigned)activeSeq.turnActivationCount,(unsigned)activeSeq.pauseProbe,cause);
    activeSeq.turnInProgress=0U;
    activeSeq.pauseProbe=0U;
    clearCompositionOverrides();
    EspPerfGameP1_abort();
    releaseDeferredDoorVisual(doomRpg,cause);
}

static void resetSequencer(const EspNativeGameplayMonsterTurnView* actual,
                           struct DoomRPG_s* doomRpg) {
    memset(&activeSeq, 0, sizeof(activeSeq));
    if (actual == NULL) return;
    activeSeq.sourceArenaFNV1a = actual->sourceArenaFNV1a;
    activeSeq.actualNoAttackSeen = actual->noAttackTurns;
    activeSeq.actualMovementSeen = actual->movementDeferredTurns;
    activeSeq.expandedNoAttack = actual->noAttackTurns;
    activeSeq.expandedMovement = actual->movementDeferredTurns;
    activeSeq.active = 1U;

    /* Prime the existing planner's private observed counters before any player
     * turn delta. This call is a no-op gameplay-wise because both synthetic
     * counters equal their current baselines. */
    primeMovementCounters(doomRpg);
    printf("[MONSTERACTIVESEQ] READY arena=%08x ownerBytes=%u activationOrder=first-render-activation planner=selected-member syntheticCounters=movement-private-only publication=ordinal-pause-resume multiAttack=serialized-one-probe-in-flight allocation=no\n",
           (unsigned int)activeSeq.sourceArenaFNV1a,
           (unsigned int)sizeof(activeSeq));
}

/* Expand one legacy monster turn in exact active-list order.
 *
 * The producer now publishes only one turn token. Each active member is then
 * handled independently:
 *   1. probe its immediate Entity_aiThink attack gate;
 *   2. if no immediate attack, run its selected movement transaction;
 *   3. if movement lands on an attack gate, publish that one attack;
 *   4. pause before the next ordinal until Retaliation resolves the probe.
 *   5. yield after a fully processed non-attacking live member, allowing one
 *      compositor service between members without a wall-clock delay.
 *
 * This preserves the one-probe-in-flight invariant without starving movers that
 * appear before or after an already-adjacent attacker. Newly activated monsters
 * are not appended mid-turn: turnActivationCount snapshots the active-list
 * prefix when the token begins, matching one bounded Game_monsterAI() pass.
 */
static void EspNativeGameplayMonsterActiveSequence_serviceBody(struct DoomRPG_s* doomRpg) {
    const EspNativeGameplayMonsterTurnView* actual =
        EspNativeGameplayMonsterTurn_view();
    const EspNativeGameplayMonsterRetaliationView* retaliation;
    uint32_t activationCount;
    uint32_t ordinal;
    uint32_t handledThisService = 0U;

    if (actual == NULL || actual->active != 1U ||
        actual->sourceArenaFNV1a == 0U) {
        clearCompositionOverrides();
        EspNativeGameplayMonsterMovement_service(doomRpg);
        return;
    }

    if (activeSeq.active == 0U ||
        activeSeq.sourceArenaFNV1a != actual->sourceArenaFNV1a ||
        actual->noAttackTurns < activeSeq.actualNoAttackSeen ||
        actual->movementDeferredTurns < activeSeq.actualMovementSeen) {
        resetSequencer(actual, doomRpg);
        return;
    }

    if (activeSeq.turnInProgress != 0U) {
        if (EspNativeGameplayPlayerDeath_isActive()) {
            EspPerfGameP1_abort();
            printf("[MONSTERACTIVESEQ] TERMINAL turn=%u ordinal=%u/%u probe=%u cause=player-death remaining=discarded sameMonsterTurn=yes\n",
                   (unsigned int)activeSeq.expandedTurns,
                   (unsigned int)activeSeq.turnOrdinal,
                   (unsigned int)activeSeq.turnActivationCount,
                   (unsigned int)activeSeq.pauseProbe);
            activeSeq.turnInProgress = 0U;
            activeSeq.pauseProbe = 0U;
            releaseDeferredDoorVisual(doomRpg, "player-death");
            return;
        }

        if (activeSeq.pauseProbe != 0U) {
            retaliation = EspNativeGameplayMonsterRetaliation_view();
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
            if(EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe()==activeSeq.pauseProbe){
                ++activeSeq.deferredTurns;
                activeSeq.turnInProgress=0U;
                activeSeq.pauseProbe=0U;
                EspPerfGameP1_abort();
                releaseDeferredDoorVisual(doomRpg,"subtype10-suffix-rollback");
                return;
            }
#endif
            const ActiveSequencePauseResult pause=classifyAttackPause(actual,retaliation);
            if(pause==ACTIVESEQ_PAUSE_WAIT)return;
            if(pause==ACTIVESEQ_PAUSE_REFUSED){
                abortAttackFence(doomRpg,"attack-receipt-refused");
                return;
            }
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
            if(CydTestCrateRng_subtype10MoveArmed(retaliation->lastAttackerSpriteIndex)){
                const int ok=CydTestCrateRng_subtype10FallbackResolved(retaliation->lastAttackerSpriteIndex);
                activeSeq.turnInProgress=0U;activeSeq.pauseProbe=0U;
                if(!ok)++activeSeq.deferredTurns;
                EspPerfGameP1_abort();
                printf("[SUBTYPE10] FALLBACK-PREFIX %s ordinal=%u delivered=%u suffix=not-executed\n",
                       ok?"PASS":"FAIL",(unsigned)activeSeq.turnOrdinal,(unsigned)activeSeq.turnDelivered);
                releaseDeferredDoorVisual(doomRpg,"subtype10-fallback-fixture");
                return;
            }
            if(!CydTestCrateRng_subtype10Resume(retaliation->lastAttackerSpriteIndex)){
                ++activeSeq.deferredTurns;
                activeSeq.turnInProgress=0U;
                activeSeq.pauseProbe=0U;
                EspPerfGameP1_abort();
                releaseDeferredDoorVisual(doomRpg,"subtype10-refill-witness");
                return;
            }
#endif
            /* The previous retaliation is committed; only that gameplay
             * barrier matters. The directional overlay is an asynchronous
             * compositor lease and MUST NOT extend the monster's turn.
             * Its FIFO already captured the exact attacking sprite/probe. */
            DRPG_LOGT("[MONSTERACTIVESEQ] RESUME turn=%u nextOrdinal=%u/%u resolvedProbe=%u delivered=%u sameMonsterTurn=yes\n",
                   (unsigned int)activeSeq.expandedTurns,
                   (unsigned int)(activeSeq.turnOrdinal + 1U),
                   (unsigned int)activeSeq.turnActivationCount,
                   (unsigned int)activeSeq.pauseProbe,
                   (unsigned int)activeSeq.turnDelivered);
            activeSeq.pauseProbe = 0U;
        }
    }
    else {
        if (actual->noAttackTurns == activeSeq.actualNoAttackSeen) return;

        if (actual->noAttackTurns != activeSeq.actualNoAttackSeen + 1U) {
            ++activeSeq.deferredTurns;
            printf("[MONSTERACTIVESEQ] DEFER reason=turn-token-gap observed=%u current=%u mutation=no rngConsumed=0\n",
                   (unsigned int)activeSeq.actualNoAttackSeen,
                   (unsigned int)actual->noAttackTurns);
            activeSeq.actualNoAttackSeen = actual->noAttackTurns;
            releaseDeferredDoorVisual(doomRpg, "turn-token-gap");
            return;
        }

        activeSeq.actualNoAttackSeen = actual->noAttackTurns;
        activeSeq.actualMovementSeen = actual->movementDeferredTurns;
        ++activeSeq.expandedTurns;
        if(!prepareTurnRoster(actual->sourceArenaFNV1a)){
            ++activeSeq.deferredTurns;
            activeSeq.turnInProgress=0U;
            EspPerfGameP1_abort();
            printf("[MONSTERACTIVESEQ] DEFER turn=%u cause=turn-roster-capture mutation=no rngConsumed=0\n",
                (unsigned)activeSeq.expandedTurns);
            releaseDeferredDoorVisual(doomRpg,"turn-roster-capture");
            return;
        }
        activeSeq.turnActivationCount=activeSeq.turnRoster.count;
        activeSeq.turnOrdinal = 0U;
        activeSeq.turnDelivered = 0U;
        activeSeq.pauseProbe = 0U;
        activeSeq.turnInProgress = 1U;

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
        printf("[MONSTERACTIVESEQ] BEGIN turn=%u reason=%u activeCount=%u order=snapshot-prefix perMember=immediate-attack-then-move sameMonsterTurn=yes\n",
               (unsigned int)activeSeq.expandedTurns,
               (unsigned int)actual->lastReason,
               (unsigned int)activeSeq.turnActivationCount);
#else
        printf("[MONSTERACTIVESEQ] BEGIN turn=%u reason=%u activeCount=%u sameMonsterTurn=yes\n",
               (unsigned int)activeSeq.expandedTurns,
               (unsigned int)actual->lastReason,
               (unsigned int)activeSeq.turnActivationCount);
#endif
    }

    activationCount = activeSeq.turnActivationCount;
    if (EspNativeGameplayMonsterActivation_count() < activationCount) {
        ++activeSeq.deferredTurns;
        activeSeq.turnInProgress = 0U;
        EspPerfGameP1_abort();
        printf("[MONSTERACTIVESEQ] DEFER turn=%u cause=activation-count-regressed snapshot=%u current=%u mutation=no rngConsumed=0\n",
               (unsigned int)activeSeq.expandedTurns,
               (unsigned int)activationCount,
               (unsigned int)EspNativeGameplayMonsterActivation_count());
        releaseDeferredDoorVisual(doomRpg, "activation-count-regressed");
        return;
    }

    while (activeSeq.turnOrdinal < activationCount) {
        uint16_t spriteIndex = ACTIVESEQ_NO_SPRITE;
        const EspNativeGameplayMonsterRecord* monster;
        EspNativeGameplayMonsterMemberProbeStatus memberStatus;
        const EspNativeGameplayMonsterTurnView* beforeTurn;
        const EspNativeGameplayMonsterTurnView* afterTurn;
        uint32_t attackBefore;
        uint32_t attackAfter;
        uint8_t committed = 0U;
        int transactionStatus = 1;
        int eligible = 0;

        ordinal = activeSeq.turnOrdinal;
        if (!readTurnMember(ordinal,&spriteIndex,&eligible)) {
            ++activeSeq.deferredTurns;
            activeSeq.turnInProgress = 0U;
            EspPerfGameP1_abort();
            printf("[MONSTERACTIVESEQ] DEFER turn=%u ordinal=%u activeCount=%u cause=activation-order-read mutation=no rngConsumed=0\n",
                   (unsigned int)activeSeq.expandedTurns,
                   (unsigned int)ordinal,
                   (unsigned int)activationCount);
            releaseDeferredDoorVisual(doomRpg, "activation-order-read");
            return;
        }
        ++activeSeq.turnOrdinal;
        if(!eligible)continue; /* known dead historical slot */

        monster = EspNativeGameplayMonsterState_find(spriteIndex);
        if (monster == NULL || monster->alive == 0U ||
            monster->subtype >= ACTIVESEQ_SUBTYPE_LIMIT) {
            continue;
        }
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if(!CydTestCrateRng_subtype10PathPrepare(spriteIndex,ordinal+1U,
              activeSeq.turnDelivered,activationCount)){
            ++activeSeq.deferredTurns;activeSeq.turnInProgress=0U;
            EspPerfGameP1_abort();
            releaseDeferredDoorVisual(doomRpg,"subtype10-path-prefix");
            return;
        }
#endif
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        /* Scripted diagnostic leases retain their isolated admission. */
        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI &&
            !CydTestCrateRng_subtype10AttackArmed(spriteIndex)) {
            printf("[MONSTERACTIVESEQ] MEMBER-DEFER turn=%u ordinal=%u/%u sprite=%u subtype=%u cause=special-ai-unowned mutation=no rngConsumed=0\n",
                   (unsigned int)activeSeq.expandedTurns,
                   (unsigned int)(ordinal + 1U),
                   (unsigned int)activationCount,
                   (unsigned int)spriteIndex,
                   (unsigned int)monster->subtype);
            continue;
        }
#else
        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI) {
            /* The frozen receipt excludes the previously dead member until
             * next turn. A successful revival consumes this member's action. */
            if(EspNativeGameplayMonsterCombat_tryReviveNearby(spriteIndex)){
                ++activeSeq.turnDelivered;
                ++activeSeq.deliveredMembers;
                continue;
            }
            printf("[MONSTERACTIVESEQ] MEMBER-GENERIC sprite=%u subtype=%u specialAction=no-revival\n",
                   (unsigned int)spriteIndex, (unsigned int)monster->subtype);
        }
#endif

#if DOOMRPG_PERF_GAME_P1
        const uint64_t perfMemberStart = (uint64_t)esp_timer_get_time();
#endif
        beforeTurn = EspNativeGameplayMonsterTurn_view();
        attackBefore = beforeTurn != NULL ? beforeTurn->attackProbes : 0U;
#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_phaseBegin(0, (uint64_t)esp_timer_get_time());
#endif
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI &&
            CydTestCrateRng_subtype10MoveArmed(spriteIndex))
            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Move(
                doomRpg,spriteIndex) ? (CydTestCrateRng_subtype10DiagonalArmed(spriteIndex)?
                    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK:ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE)
                                    : ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
        else if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI)
            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(
                doomRpg,spriteIndex) ? ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED
                                    : ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
        else
#endif
        memberStatus = EspNativeGameplayMonsterTurn_probeActiveMember(
            doomRpg, spriteIndex);
#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_phaseEnd(0, (uint64_t)esp_timer_get_time());
#endif

        if (memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID) {
            ++activeSeq.deferredTurns;
            activeSeq.turnInProgress = 0U;
            EspPerfGameP1_abort();
            printf("[MONSTERACTIVESEQ] DEFER turn=%u ordinal=%u/%u sprite=%u subtype=%u cause=member-probe-failed prefixCommitted=yes mutation=no-additional rngConsumed=0-additional\n",
                   (unsigned int)activeSeq.expandedTurns,
                   (unsigned int)(ordinal + 1U),
                   (unsigned int)activationCount,
                   (unsigned int)spriteIndex,
                   (unsigned int)monster->subtype);
            releaseDeferredDoorVisual(doomRpg, "member-probe-failed");
            return;
        }

#if DOOMRPG_PERF_GAME_P1
        if (memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE ||
            memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK)
            EspPerfGameP1_phaseBegin(1, (uint64_t)esp_timer_get_time());
#endif
        if (memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE) {
            ++activeSeq.expandedMovement;
            transactionStatus = callMovementMember(
                doomRpg, spriteIndex, 1, "RANGED-AI", &committed);
        }
        else if (memberStatus ==
                 ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK) {
            ++activeSeq.expandedNoAttack;
            transactionStatus = callMovementMember(
                doomRpg, spriteIndex, 1, "NO-IMMEDIATE-ATTACK", &committed);
        }

#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_phaseEnd(1, (uint64_t)esp_timer_get_time());
#endif
#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_member(perfMemberStart, (uint64_t)esp_timer_get_time(),
                              activeSeq.turnActivationCount);
#endif
        ++activeSeq.turnDelivered;
        ++activeSeq.deliveredMembers;
        afterTurn = EspNativeGameplayMonsterTurn_view();
        attackAfter = afterTurn != NULL ? afterTurn->attackProbes : attackBefore;
        if(!afterTurn||afterTurn->active!=1U||
           afterTurn->sourceArenaFNV1a!=activeSeq.sourceArenaFNV1a||
           afterTurn->noAttackTurns!=activeSeq.actualNoAttackSeen||
           (attackAfter!=attackBefore&&
            (attackBefore==UINT32_MAX||attackAfter!=attackBefore+1U||
             afterTurn->lastAttackerSpriteIndex!=spriteIndex))||
           (memberStatus==ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED&&
            attackAfter==attackBefore)){
            abortAttackFence(doomRpg,"attack-publication-identity");
            return;
        }

        /* Keep failed publication visible; successful members are TRACE-only. */
#if DOOMRPG_LOG_LEVEL < DOOMRPG_LOG_TRACE
        if (!transactionStatus)
#endif
        printf("[MONSTERACTIVESEQ] MEMBER turn=%u ordinal=%u/%u sprite=%u subtype=%u decision=%s movement=%s attackProbe=%u->%u publication=%s sameMonsterTurn=yes\n",
               (unsigned int)activeSeq.expandedTurns,
               (unsigned int)(ordinal + 1U),
               (unsigned int)activationCount,
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED
                   ? "immediate-attack"
                   : (memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE
                          ? "ranged-move"
                          : "goal-move"),
               committed != 0U ? "committed" :
               (memberStatus == ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED
                    ? "none"
                    : (transactionStatus != 0 ? "none" : "deferred")),
               (unsigned int)attackBefore,
               (unsigned int)attackAfter,
               attackAfter > attackBefore ? "probe-before-next" :
               "closed-before-next");

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if(!CydTestCrateRng_subtype10PathCohort(spriteIndex,ordinal+1U,
              transactionStatus,committed,attackAfter==attackBefore)){
            ++activeSeq.deferredTurns;activeSeq.turnInProgress=0U;
            EspPerfGameP1_abort();
            releaseDeferredDoorVisual(doomRpg,"subtype10-path-cohort");
            return;
        }
        /* Bound P2a to the real ordered prefix through ordinal5. Later
         * members may see a changed topology; their unrelated decisions
         * are not part of this fixture. Do not claim a complete full turn. */
        if(CydTestCrateRng_subtype10BlockedArmed(spriteIndex)){
            if(!transactionStatus||committed||attackAfter!=attackBefore||
               activationCount!=1U||activeSeq.turnOrdinal!=1U||activeSeq.turnDelivered!=1U||
               !CydTestCrateRng_subtype10BlockedDelivered(spriteIndex)){
                ++activeSeq.deferredTurns;activeSeq.turnInProgress=0U;
                EspPerfGameP1_abort();
                printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE-COMMIT FAIL\n");
                releaseDeferredDoorVisual(doomRpg,"subtype10-blocked-fixture");
                return;
            }
            printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE-COMMIT PASS ordinal=1 delivered=1 memberRng=1 probes=0 movement=none\n");
        }else if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)&&
           CydTestCrateRng_subtype10PathPrefix()>=0&&transactionStatus&&
           committed&&attackAfter==attackBefore&&activeSeq.turnOrdinal==activationCount&&
           activeSeq.turnDelivered==activationCount&&
           (activationCount==2U||(activationCount==1U&&CydTestCrateRng_subtype10DiagonalArmed(spriteIndex)))&&
           CydTestCrateRng_subtype10MoveCommitted(spriteIndex,committed)){
            printf("[CYDTEST] SUBTYPE10-PATH-COMMIT PASS ordinal=%u delivered=%u cohortRng=%d memberRng=%u probes=0\n",
                   (unsigned)activeSeq.turnOrdinal,(unsigned)activeSeq.turnDelivered,
                   CydTestCrateRng_subtype10PathPrefix(),CydTestCrateRng_subtype10DiagonalArmed(spriteIndex)?2U:4U);
        }else if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)&&
           (!transactionStatus||committed||attackAfter!=attackBefore+1U||
            CydTestCrateRng_subtype10PathPrefix()>=0)){
            const int ok=0;
            activeSeq.turnInProgress=0U;activeSeq.pauseProbe=0U;
            if(!ok)++activeSeq.deferredTurns;
            EspPerfGameP1_abort();
            printf("[SUBTYPE10] MOVE-PREFIX %s ordinal=%u delivered=%u suffix=not-executed\n",
                   ok?"PASS":"FAIL",(unsigned)activeSeq.turnOrdinal,(unsigned)activeSeq.turnDelivered);
            releaseDeferredDoorVisual(doomRpg,"subtype10-move-fixture");
            return;
        }
#endif
        if (attackAfter > attackBefore) {
            /* The final member owns exactly the same fence as any other.
             * Neither input nor deferred door release may get ahead of its
             * gameplay receipt, even without an animation/door lease. */
            activeSeq.pauseProbe = attackAfter;
            if(activeSeq.turnOrdinal<activationCount){
                DRPG_LOGT("[MONSTERACTIVESEQ] PAUSE turn=%u afterOrdinal=%u/%u probe=%u reason=attack-in-flight nextOrdinal=%u sameMonsterTurn=yes\n",
                       (unsigned int)activeSeq.expandedTurns,
                       (unsigned int)activeSeq.turnOrdinal,
                       (unsigned int)activationCount,
                       (unsigned int)activeSeq.pauseProbe,
                       (unsigned int)(activeSeq.turnOrdinal + 1U));
            }else{
                DRPG_LOGT("[MONSTERACTIVESEQ] PAUSE-FINAL turn=%u ordinal=%u/%u probe=%u reason=final-attack-receipt sameMonsterTurn=yes\n",
                       (unsigned int)activeSeq.expandedTurns,
                       (unsigned int)activeSeq.turnOrdinal,
                       (unsigned int)activationCount,
                       (unsigned int)activeSeq.pauseProbe);
            }
            return;
        }
        /* One complete LIVE member per service. Preserve the same immutable
         * active-list prefix, ordinal, counter overrides and RNG/turn state.
         * Never yield inside a member or in the middle of attack publication.
         * The caller's compositor can now run between movement members. */
        ++handledThisService;
        if (EspNativeGameplayMonsterActiveSequence_shouldYield(
                handledThisService, activationCount - activeSeq.turnOrdinal)) {
            DRPG_LOGT("[MONSTERACTIVESEQ] YIELD turn=%u nextOrdinal=%u/%u handled=%u budget=%u mode=cooperative-loop-task turn=still-locked\n",
                      (unsigned int)activeSeq.expandedTurns,
                      (unsigned int)(activeSeq.turnOrdinal + 1U),
                      (unsigned int)activationCount,
                      (unsigned int)handledThisService,
                      (unsigned int)ESP_NATIVE_GAMEPLAY_ACTIVESEQ_MEMBER_BUDGET);
            return;
        }
    }

    /* If an activation-order prefix exists but every member was skipped
     * (typically defeated monsters, whose first-render activation is retained
     * for checkpoint parity), there is no current monster to move. Do not
     * replay a synthetic unselected planner: it reports a misleading
     * active-order-not-owned despite having no living member to dispatch.
     * Preserve the zero-activation counter synchronization only. Unsupported
     * living subtypes remain explicitly MEMBER-DEFER above, not masked. */
    if (activeSeq.turnDelivered == 0U && activationCount == 0U) {
        uint8_t committed = 0U;
        ++activeSeq.expandedNoAttack;
        (void)callMovementMember(doomRpg, ACTIVESEQ_NO_SPRITE, 0,
                                 "NO-IMMEDIATE-ATTACK", &committed);
    }

    activeSeq.turnInProgress = 0U;
    activeSeq.pauseProbe = 0U;
    if (activationCount == 0U && activeSeq.turnDelivered == 0U) {
        DRPG_LOGT("[MONSTERACTIVESEQ] COMPLETE turn=%u reason=%u activeCount=%u delivered=%u sameMonsterTurn=yes ordered=yes publication=serialized-per-member multiAttack=one-probe-at-a-time\n",
                  (unsigned int)activeSeq.expandedTurns,
                  (unsigned int)actual->lastReason,
                  (unsigned int)activationCount,
                  (unsigned int)activeSeq.turnDelivered);
    }
    else {
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
        DRPG_LOGI("[MONSTERACTIVESEQ] COMPLETE turn=%u reason=%u activeCount=%u delivered=%u sameMonsterTurn=yes ordered=yes publication=serialized-per-member multiAttack=one-probe-at-a-time\n",
                  (unsigned int)activeSeq.expandedTurns,
                  (unsigned int)actual->lastReason,
                  (unsigned int)activationCount,
                  (unsigned int)activeSeq.turnDelivered);
#else
        DRPG_LOGI("[MONSTERACTIVESEQ] COMPLETE turn=%u reason=%u activeCount=%u delivered=%u sameMonsterTurn=yes ordered=yes\n",
                  (unsigned int)activeSeq.expandedTurns,
                  (unsigned int)actual->lastReason,
                  (unsigned int)activationCount,
                  (unsigned int)activeSeq.turnDelivered);
#endif
    }
    releaseDeferredDoorVisual(doomRpg, "monster-turn-complete");
}

/* Exactly the same one-member cooperative service; P1 only surrounds it
 * with monotonic wall-clock samples. Macro OFF compiles out the probes. */
void EspNativeGameplayMonsterActiveSequence_service(struct DoomRPG_s* doomRpg) {
#if DOOMRPG_PERF_GAME_P1
    const uint64_t startUs = (uint64_t)esp_timer_get_time();
    const uint32_t beforeTurn = activeSeq.expandedTurns;
    const uint8_t beforeBusy = activeSeq.turnInProgress;
    EspPerfGameP1_serviceEnter();
#endif
    EspNativeGameplayMonsterActiveSequence_serviceBody(doomRpg);
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_sequence(startUs, (uint64_t)esp_timer_get_time(),
        beforeTurn, activeSeq.expandedTurns, beforeBusy,
        activeSeq.turnInProgress, activeSeq.turnActivationCount,
        activeSeq.turnDelivered, activeSeq.pauseProbe);
#endif
}

/* Capture an existing private scheduler pause, not a cursor reconstructed
 * from Retaliation. Every attack now retains its fence at the last member
 * too. This read-only adapter does not publish an action. */
#include "esp_native_subtype10_turn_consumer.h"
int EspNativeSubtype10TurnConsumer_capturePause(EspNativeSubtype10TurnPause* out) {
    const EspNativeGameplayMonsterTurnView* raw=EspNativeSubtype10TurnConsumer_raw();
    uint16_t caster;
    int eligible=0;
    if(!out||!raw||activeSeq.active!=1U||activeSeq.turnInProgress!=1U||
       activeSeq.sourceArenaFNV1a!=raw->sourceArenaFNV1a||
       !activeSeq.actualNoAttackSeen||activeSeq.actualNoAttackSeen!=raw->noAttackTurns||
       !activeSeq.pauseProbe||activeSeq.pauseProbe!=raw->attackProbes||
       !activeSeq.turnOrdinal||activeSeq.turnOrdinal>activeSeq.turnActivationCount||
       !readTurnMember(activeSeq.turnOrdinal-1U,&caster,&eligible)||!eligible||
       caster>=ESP_SUBTYPE10_CORPSE_MAX||caster!=raw->lastAttackerSpriteIndex)return 0;
    const EspNativeSubtype10TurnPause next={raw->sourceArenaFNV1a,raw->noAttackTurns,
        raw->attackProbes,caster,0U};
    *out=next;
    return 1;
}

int EspNativeSubtype10TurnConsumer_pauseCurrent(const EspNativeSubtype10TurnPause* pause) {
    EspNativeSubtype10TurnPause current;
    return pause&&EspNativeSubtype10TurnConsumer_capturePause(&current)&&
        !memcmp(pause,&current,sizeof current);
}
