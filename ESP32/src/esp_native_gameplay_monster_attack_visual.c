#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "esp_native_process_rng_owner.h"
#include "Render.h"

#include "esp_native_gameplay_controls.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_audio_intent.h"
#include "esp_native_monster_sfx_table.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_monster_ambience.h"
#include "esp_native_monster_projectile204_contract.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_graphics_catalog.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_player_view_state.h"

#define ATTACK_VISUAL_NO_SPRITE 0xffffU
#define ATTACK_VISUAL_PRIMARY_FRAME 1U
#define ATTACK_VISUAL_ALTERNATE_FRAME 5U
#define ATTACK_VISUAL_FRAME_MS 150U
#define ATTACK_IMP_PROJECTILE_LOGICAL 204U
#define ATTACK_IMP_PROJECTILE_STEP_MS 65U
#define ATTACK_IMP_PROJECTILE_STEPS 3U
#define ATTACK_VISUAL_SUBTYPE_COUNT 14U

/* Exact Combat monsterWpInfo table split into its two semantic fields.
 *
 * Legacy Combat_monsterSeq() toggles the attack/idle visual once per
 * (10 * delay) ms and decrements NUMSHOTS on every attack pose.  The separate
 * 150 ms frameTime controls projectile/sound timing, not when the sprite returns
 * to idle; every recovered delay is >= 200 ms, so the visual phase cadence is
 * simply the second monsterWpInfo field * 10.
 *
 * Keeping this table here makes attack presentation generic for every ordinary
 * monster subtype, including the three-shot families, without importing the
 * legacy Combat state machine or allocating per-enemy animation objects. */
static const uint8_t monsterShots[ATTACK_VISUAL_SUBTYPE_COUNT] = {
    1U, 1U, 3U, 1U, 3U, 1U, 3U, 1U, 1U, 1U, 1U, 1U, 1U, 3U
};
static const uint16_t monsterPhaseMs[ATTACK_VISUAL_SUBTYPE_COUNT] = {
    500U, 500U, 200U, 500U, 250U, 500U, 250U,
    300U, 500U, 500U, 500U, 500U, 500U, 250U
};

static EspNativeGameplayMonsterAttackVisualView attackVisual;
static uint8_t activeVisualFrame;
static uint8_t activeAttackFrame;
static uint8_t activeSequence;
static uint8_t activeTotalLoops;
static uint8_t activeCompletedLoops;
static uint32_t painHoldLoggedProbe;
static uint32_t sightHoldLoggedProbe;
static uint16_t pendingAttackSoundId;
static uint32_t pendingAttackSoundAtMs;
static uint16_t activePhaseMs;
static uint32_t projectileNextMs;
static uint16_t projectileSourceTile;
static uint16_t projectileTargetTile;
static uint8_t projectileStep;
static uint8_t projectileEnabled;
static uint8_t projectileSubtype;
static uint8_t projectileShots;

static const char* reasonName(uint8_t reason) {
    switch ((EspNativeGameplayMonsterTurnReason)reason) {
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE: return "MOVE";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_ROTATE: return "ROTATE";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK: return "PLAYER_ATTACK";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN: return "PASS_TURN";
    default: return "NONE";
    }
}

static int syncOwner(void) {
    const EspNativeGameplayMonsterTurnView* turn =
        EspNativeGameplayMonsterActivation_turnView();
    const EspNativeGameplayMonsterView* monsters =
        EspNativeGameplayMonsterState_view();

    if (turn == NULL || turn->active != 1U || turn->sourceArenaFNV1a == 0U ||
        monsters == NULL || monsters->records == NULL ||
        monsters->sourceArenaFNV1a != turn->sourceArenaFNV1a) {
        return 0;
    }

    if (attackVisual.active == 0U ||
        attackVisual.sourceArenaFNV1a != turn->sourceArenaFNV1a) {
        memset(&attackVisual, 0, sizeof(attackVisual));
        activeVisualFrame = 0U;
        activeAttackFrame = 0U;
        activeSequence = 0U;
        activeTotalLoops = 0U;
        activeCompletedLoops = 0U;
        activePhaseMs = 0U;
        projectileNextMs = 0U;
        projectileSourceTile = 0U;
        projectileTargetTile = 0U;
        projectileStep = 0U;
        projectileEnabled = 0U;
        projectileSubtype = 0U;
        projectileShots = 0U;
        attackVisual.sourceArenaFNV1a = turn->sourceArenaFNV1a;
        attackVisual.observedAttackProbes = turn->attackProbes;
        attackVisual.activeSpriteIndex = ATTACK_VISUAL_NO_SPRITE;
        attackVisual.active = 1U;
        printf("[MONSTERATKVIS] READY arena=%08x ownerBytes=%u source=turn-probe primaryFrame=%u alternateFrame=%u projectileFrameMs=%u sequence=generic-1or3-loop cadence=legacy-monsterWpInfo immutableSprite=yes fixedAnim=overlay gameplayRng=guarded projectile=configured204-if-primed attackMessage=deferred sound=deferred\n",
               (unsigned int)attackVisual.sourceArenaFNV1a,
               (unsigned int)sizeof(attackVisual),
               (unsigned int)ATTACK_VISUAL_PRIMARY_FRAME,
               (unsigned int)ATTACK_VISUAL_ALTERNATE_FRAME,
               (unsigned int)ATTACK_VISUAL_FRAME_MS);
    }
    return 1;
}

static int settledPlayerView(const EspPlayerViewState* view) {
    return view != NULL && view->active == 1U &&
           view->viewX == view->destX &&
           view->viewY == view->destY &&
           view->viewAngle == view->destAngle;
}

static int guardedRender(DoomRPG_t* runtime,
                         const EspPlayerViewState* view,
                         EspNativeGameplayFrameStats* outFrame,
                         int* outRngExact) {
    Random_t before;
    int rendered;
    int exact;

    if (outFrame != NULL) memset(outFrame, 0, sizeof(*outFrame));
    if (outRngExact != NULL) *outRngExact = 0;
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL ||
        !settledPlayerView(view) || outFrame == NULL) {
        return 0;
    }

    before = (*EspNativeProcessRng_live());
    rendered = EspNativeGameplayFrame_renderTurn(
        EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, outFrame);
    exact = memcmp(EspNativeProcessRng_live(), &before, sizeof(before)) == 0;
    if (!exact) (*EspNativeProcessRng_live()) = before;
    if (outRngExact != NULL) *outRngExact = exact;
    return rendered && exact;
}

static void clearSequence(void) {
    attackVisual.poseActive = 0U;
    attackVisual.activeProbe = 0U;
    attackVisual.clearAtMs = 0U;
    attackVisual.activeSpriteIndex = ATTACK_VISUAL_NO_SPRITE;
    activeVisualFrame = 0U;
    activeAttackFrame = 0U;
    activeSequence = 0U;
    activeTotalLoops = 0U;
    activeCompletedLoops = 0U;
    activePhaseMs = 0U;
    projectileNextMs = 0U;
    projectileSourceTile = 0U;
    projectileTargetTile = 0U;
    projectileStep = 0U;
    projectileEnabled = 0U;
    projectileSubtype = 0U;
    projectileShots = 0U;
    pendingAttackSoundId=0U;
    pendingAttackSoundAtMs=0U;
}

/* The final idle pose has already been presented and verified with exact
 * gameplay RNG. Closing the visual probe here removes a redundant legacy
 * stage-2 idle lease without altering attack shots, their intervals, or
 * committed combat/RNG. The current projectile must have cleared first. */
static void finishVisualProbe(uint32_t probe, uint16_t spriteIndex,
                              uint8_t totalLoops, const char* phase) {
    attackVisual.completedProbe = probe;
    printf("[MONSTERATKVIS] COMPLETE probe=%u sprite=%u loops=%u phase=%s finalIdleHoldMs=0 reason=last-idle-presented+projectile-drained gameplayMutation=no resolution=unblocked-after-animation\n",
           (unsigned int)probe, (unsigned int)spriteIndex,
           (unsigned int)totalLoops, phase);
    clearSequence();
}

/* Legacy Combat_launchProjectile(weapon15) uses logical sprite 204 for
 * ordinary Imps AND Malwrath/Cacodemon (primary subtype 6). Each attack pose
 * launches a missile after 150 ms. Three bounded in-world points approximate
 * its travel, with no combat/RNG mutation. Malwrath's three missile flights
 * continue through their corresponding idle pose; an Imp's already proven
 * one-shot presentation remains unchanged. The projectile never creates an
 * attack or bypasses collision/LOS. */
static void serviceMonsterProjectile(DoomRPG_t* runtime,
                                 const EspPlayerViewState* view,
                                 uint32_t now) {
    EspNativeGameplayFrameStats frame;
    const uint32_t sourceX =
        ((uint32_t)(projectileSourceTile & 31U) << 6U) + 32U;
    const uint32_t sourceY =
        ((uint32_t)(projectileSourceTile >> 5U) << 6U) + 32U;
    const uint32_t targetX =
        ((uint32_t)(projectileTargetTile & 31U) << 6U) + 32U;
    const uint32_t targetY =
        ((uint32_t)(projectileTargetTile >> 5U) << 6U) + 32U;
    int32_t worldX;
    int32_t worldY;
    uint8_t step;
    int rngExact = 0;
    int rendered;
    const char* tag = projectileSubtype == 6U ? "MALWRATHPROJECTILE" :
                      projectileSubtype == 3U ? "IMPPROJECTILE" : "MONSTERPROJECTILE";

    if (!projectileEnabled || activeSequence == 0U ||
        (attackVisual.poseActive == 0U && projectileShots <= 1U) ||
        (int32_t)(now - projectileNextMs) < 0 ||
        runtime == NULL || !settledPlayerView(view) ||
        EspNativeGameplayControls_isActive()) {
        return;
    }
    step = projectileStep;
    if (step >= ATTACK_IMP_PROJECTILE_STEPS) {
        /* The transient is not resident in the renderer; repaint once
         * without it so the final fireball cannot remain frozen in the
         * framebuffer until the attack-pose cadence expires. */
        rendered = guardedRender(runtime, view, &frame, &rngExact);
        if (rendered) {
            projectileEnabled = 0U;
            printf("[%s] CLEAR probe=%u steps=%u frame=%08x presented=%u rngExact=yes gameplayMutation=no\n",
    tag,
                   (unsigned int)attackVisual.activeProbe,
                   (unsigned int)projectileStep,
                   (unsigned int)frame.frameAfterFNV,
                   (unsigned int)frame.finalPresented);
        }
        else {
            projectileNextMs = DoomRPG_GetUpTimeMS() + 1U;
        }
        return;
    }
    worldX = (int32_t)sourceX +
             ((int32_t)targetX - (int32_t)sourceX) * (step + 1) /
                 (ATTACK_IMP_PROJECTILE_STEPS + 1);
    worldY = (int32_t)sourceY +
             ((int32_t)targetY - (int32_t)sourceY) * (step + 1) /
                 (ATTACK_IMP_PROJECTILE_STEPS + 1);

    if (!EspNativeSpriteRenderer_armTransient(
            ATTACK_IMP_PROJECTILE_LOGICAL, 0U,
            (int16_t)worldX, (int16_t)worldY)) {
        projectileEnabled = 0U;
        printf("[%s] DEFER probe=%u reason=transient-not-ready catalog204=%s gameplayRng=untouched\n",
    tag,
               (unsigned int)attackVisual.activeProbe,
               EspNativeGraphicsCatalog_findSprite(ATTACK_IMP_PROJECTILE_LOGICAL)
                   != NULL ? "present" : "missing");
        return;
    }
    rendered = guardedRender(runtime, view, &frame, &rngExact);
    EspNativeSpriteRenderer_clearTransient();
    if (!rendered) {
        projectileEnabled = 0U;
        printf("[%s] DEFER probe=%u step=%u reason=%s gameplayRng=restored gameplayMutation=no\n",
    tag,
               (unsigned int)attackVisual.activeProbe, (unsigned int)step,
               rngExact ? "render-failed" : "rng-guard");
        return;
    }
    projectileStep = (uint8_t)(step + 1U);
    projectileNextMs = DoomRPG_GetUpTimeMS() +
                       ATTACK_IMP_PROJECTILE_STEP_MS;
    printf("[%s] FRAME probe=%u sprite=%u step=%u/%u logical=%u pos=%d,%d sourceTile=%u playerTile=%u frame=%08x presented=%u gameplayRng=untouched\n",
    tag,
           (unsigned int)attackVisual.activeProbe,
           (unsigned int)attackVisual.activeSpriteIndex,
           (unsigned int)projectileStep,
           (unsigned int)ATTACK_IMP_PROJECTILE_STEPS,
           (unsigned int)ATTACK_IMP_PROJECTILE_LOGICAL,
           (int)worldX, (int)worldY,
           (unsigned int)projectileSourceTile,
           (unsigned int)projectileTargetTile,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

static void serviceTimeline(DoomRPG_t* runtime) {
    const EspPlayerViewState* view;
    EspNativeGameplayFrameStats frame;
    uint32_t now;
    uint32_t probe;
    uint16_t spriteIndex;
    uint8_t attackFrame;
    uint8_t totalLoops;
    uint8_t completedLoops;
    uint16_t phaseMs;
    int wasAttackPose;
    int rngExact = 0;

    if (activeSequence == 0U || attackVisual.clearAtMs == 0U) return;
    now = DoomRPG_GetUpTimeMS();
    serviceMonsterProjectile(runtime, EspPlayerView_view(), now);
    /* Legacy attack sound at +150ms from the successfully presented pose.
     * No sound on render rollback. No gameplay RNG or PAK I/O here. */
    if (pendingAttackSoundAtMs!=0U &&
        (int32_t)(now-pendingAttackSoundAtMs)>=0) {
        if (pendingAttackSoundId!=0U) {
            (void)EspNativeAudioIntent_publish(pendingAttackSoundId,0U,3U);
            printf("[MONSTERSFX] ATTACK probe=%u sprite=%u shot=%u/%u id=%u timing=pose+150ms\n",
                   (unsigned)attackVisual.activeProbe,
                   (unsigned)attackVisual.activeSpriteIndex,
                   (unsigned)activeCompletedLoops,(unsigned)activeTotalLoops,
                   (unsigned)pendingAttackSoundId);
        }
        pendingAttackSoundAtMs=0U;
    }
    if ((int32_t)(now - attackVisual.clearAtMs) < 0) return;

    /* Touch feedback owns a bounded framebuffer snapshot.  A world redraw under
     * that lease could be resurrected when the snapshot restores, so all attack
     * timeline transitions retry after touch feedback releases ownership. */
    if (EspNativeGameplayControls_isActive()) return;

    view = EspPlayerView_view();
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL || !settledPlayerView(view)) {
        return;
    }

    probe = attackVisual.activeProbe;
    spriteIndex = attackVisual.activeSpriteIndex;
    attackFrame = activeAttackFrame;
    totalLoops = activeTotalLoops;
    completedLoops = activeCompletedLoops;
    phaseMs = activePhaseMs;
    wasAttackPose = attackVisual.poseActive != 0U;

    if (wasAttackPose) {
        /* Imp's existing one-shot contract ends on pose exit; three-shot
         * Malwrath missiles may continue across the intervening idle pose. */
        if (projectileShots <= 1U) projectileEnabled = 0U;
        /* Attack -> idle. Intermediate idle poses retain their recovered
         * cadence; a successful FINAL idle frame permits immediate impact
         * except while the last multi-shot projectile is still resident. */
        attackVisual.poseActive = 0U;
        activeVisualFrame = 0U;
        if (!guardedRender(runtime, view, &frame, &rngExact)) {
            attackVisual.poseActive = 1U;
            activeVisualFrame = attackFrame;
            attackVisual.clearAtMs = now + 1U;
            ++attackVisual.expiryRetries;
            printf("[MONSTERATKVIS] STEP-RETRY probe=%u sprite=%u shot=%u/%u phase=attack->idle cause=%s rngExact=%s gameplayMutation=no\n",
                   (unsigned int)probe,
                   (unsigned int)spriteIndex,
                   (unsigned int)completedLoops,
                   (unsigned int)totalLoops,
                   rngExact ? "render-failed" : "render-touched-gameplay-rng",
                   rngExact ? "yes" : "NO");
            return;
        }

        if (completedLoops >= totalLoops) {
            printf("[MONSTERATKVIS] STEP probe=%u sprite=%u shot=%u/%u phase=final-idle phaseMs=0 frame=%08x presented=%u rngExact=yes gameplayMutation=no resolution=%s\n",
                   (unsigned int)probe, (unsigned int)spriteIndex,
                   (unsigned int)completedLoops, (unsigned int)totalLoops,
                   (unsigned int)frame.frameAfterFNV,
                   (unsigned int)frame.finalPresented,
                   projectileEnabled != 0U ? "projectile-drain" :
                                              "next-transaction");
            if (EspNativeGameplayMonsterAttackVisual_impactReady(
                    completedLoops, totalLoops, projectileEnabled)) {
                finishVisualProbe(probe, spriteIndex, totalLoops,
                                  "final-idle-presented");
            } else {
                /* Malwrath: last projectile may still need 65ms steps and
                 * its transient-clear present; no arbitrary idle timeout. */
                attackVisual.clearAtMs = DoomRPG_GetUpTimeMS() + 1U;
            }
            return;
        }

        attackVisual.clearAtMs = DoomRPG_GetUpTimeMS() + phaseMs;
        printf("[MONSTERATKVIS] STEP probe=%u sprite=%u shot=%u/%u phase=idle nextShot=%u phaseMs=%u frame=%08x presented=%u rngExact=yes gameplayMutation=no\n",
               (unsigned int)probe,
               (unsigned int)spriteIndex,
               (unsigned int)completedLoops,
               (unsigned int)totalLoops,
               (unsigned int)(completedLoops + 1U),
               (unsigned int)phaseMs,
               (unsigned int)frame.frameAfterFNV,
               (unsigned int)frame.finalPresented);
        return;
    }

    if (completedLoops >= totalLoops) {
        /* The final idle is already visible; only a pending projectile
         * transient/clear may hold the probe. No extra legacy dwell. */
        if (EspNativeGameplayMonsterAttackVisual_impactReady(
                completedLoops, totalLoops, projectileEnabled)) {
            finishVisualProbe(probe, spriteIndex, totalLoops,
                              "final-projectile-cleared");
        }
        return;
    }

    /* Idle -> next attack shot. */
    attackVisual.poseActive = 1U;
    activeVisualFrame = attackFrame;
    ++activeCompletedLoops;
    if (!guardedRender(runtime, view, &frame, &rngExact)) {
        --activeCompletedLoops;
        attackVisual.poseActive = 0U;
        activeVisualFrame = 0U;
        attackVisual.clearAtMs = now + 1U;
        ++attackVisual.expiryRetries;
        printf("[MONSTERATKVIS] STEP-RETRY probe=%u sprite=%u shot=%u/%u phase=idle->attack cause=%s rngExact=%s gameplayMutation=no\n",
               (unsigned int)probe,
               (unsigned int)spriteIndex,
               (unsigned int)(completedLoops + 1U),
               (unsigned int)totalLoops,
               rngExact ? "render-failed" : "render-touched-gameplay-rng",
               rngExact ? "yes" : "NO");
        return;
    }

    pendingAttackSoundAtMs=DoomRPG_GetUpTimeMS()+ATTACK_VISUAL_FRAME_MS;
    if (projectileShots > 1U) {
        /* Re-arm at the same 150 ms legacy launch point for each of the
         * remaining Malwrath shots, only after presentation succeeded. */
        projectileEnabled = 1U;
        projectileStep = 0U;
        projectileNextMs = DoomRPG_GetUpTimeMS() +
                           ATTACK_VISUAL_FRAME_MS;
        printf("[MALWRATHPROJECTILE] REARM probe=%u shot=%u/%u logical=%u launchAfterMs=%u gameplayRng=untouched\n",
               (unsigned int)probe,
               (unsigned int)activeCompletedLoops,
               (unsigned int)totalLoops,
               (unsigned int)ATTACK_IMP_PROJECTILE_LOGICAL,
               (unsigned int)ATTACK_VISUAL_FRAME_MS);
    }
    attackVisual.clearAtMs = DoomRPG_GetUpTimeMS() + phaseMs;
    printf("[MONSTERATKVIS] STEP probe=%u sprite=%u shot=%u/%u phase=attack visual=%u phaseMs=%u frame=%08x presented=%u rngExact=yes gameplayMutation=no\n",
           (unsigned int)probe,
           (unsigned int)spriteIndex,
           (unsigned int)activeCompletedLoops,
           (unsigned int)totalLoops,
           (unsigned int)attackFrame,
           (unsigned int)phaseMs,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

void EspNativeGameplayMonsterAttackVisual_reset(void) {
    memset(&attackVisual, 0, sizeof(attackVisual));
    activeVisualFrame = 0U;
    activeAttackFrame = 0U;
    activeSequence = 0U;
    activeTotalLoops = 0U;
    activeCompletedLoops = 0U;
    activePhaseMs = 0U;
    projectileNextMs = 0U;
    projectileSourceTile = 0U;
    projectileTargetTile = 0U;
    projectileStep = 0U;
    projectileEnabled = 0U;
    projectileSubtype = 0U;
    projectileShots = 0U;
    pendingAttackSoundId=0U;
    pendingAttackSoundAtMs=0U;
    painHoldLoggedProbe=0U;
    sightHoldLoggedProbe=0U;
    attackVisual.activeSpriteIndex = ATTACK_VISUAL_NO_SPRITE;
}

const EspNativeGameplayMonsterAttackVisualView*
EspNativeGameplayMonsterAttackVisual_view(void) {
    return attackVisual.active == 1U ? &attackVisual : NULL;
}

int EspNativeGameplayMonsterAttackVisual_apply(uint32_t spriteIndex,
                                               uint8_t* ioVisualState) {
    if (ioVisualState == NULL || attackVisual.active != 1U ||
        attackVisual.poseActive != 1U || activeVisualFrame == 0U ||
        spriteIndex != attackVisual.activeSpriteIndex) {
        return 0;
    }
    *ioVisualState = (uint8_t)((*ioVisualState & 0xf0U) | activeVisualFrame);
    return 1;
}

int EspNativeGameplayMonsterAttackVisual_isPoseSprite(uint32_t spriteIndex) {
    return attackVisual.active == 1U && attackVisual.poseActive == 1U &&
           spriteIndex == attackVisual.activeSpriteIndex;
}

int EspNativeGameplayMonsterAttackVisual_isBusy(void) {
    const EspNativeGameplayMonsterTurnView* delivered;
    const EspNativeGameplayMonsterTurnView* producer;

    if (attackVisual.active != 1U) return 0;
    if (activeSequence != 0U) return 1;

    /*
     * Movement/ActiveSequence runs after Activation_serviceTurn() in the
     * gameplay-session composition. A member can therefore publish a raw
     * MonsterTurn attack probe after the filtered activation view for this tick
     * has already been copied. World input must close at publication time, not
     * one service tick later: otherwise a new player action can runProbe(),
     * clear lastAttackerSpriteIndex and strand the still-undelivered probe.
     *
     * Treat any raw producer advance as combat-owned immediately. The filtered
     * view remains the normal delivery contract once Activation services the
     * next tick. Using '>' is intentionally fail-closed for an unexpected probe
     * gap as well.
     */
    producer = EspNativeGameplayMonsterTurn_view();
    if (producer != NULL && producer->active == 1U &&
        producer->sourceArenaFNV1a == attackVisual.sourceArenaFNV1a &&
        producer->attackProbes > attackVisual.observedAttackProbes) {
        return 1;
    }

    /* A delivered-but-not-yet-armed probe also remains combat-owned until its
     * first attack frame presents successfully. observedAttackProbes advances
     * only after that presentation succeeds, so guardedRender() rollback keeps
     * world input blocked for retry. */
    delivered = EspNativeGameplayMonsterActivation_turnView();
    return delivered != NULL && delivered->active == 1U &&
           delivered->sourceArenaFNV1a == attackVisual.sourceArenaFNV1a &&
           delivered->attackProbes > attackVisual.observedAttackProbes;
}

int EspNativeGameplayMonsterAttackVisual_isProbeComplete(uint32_t probe) {
    return attackVisual.active == 1U && probe != 0U &&
           attackVisual.completedProbe == probe && activeSequence == 0U;
}

void EspNativeGameplayMonsterAttackVisual_service(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* runtime = (DoomRPG_t*)doomRpgBase;
    const EspNativeGameplayMonsterTurnView* turn;
    const EspNativeGameplayMonsterRecord* monster;
    const EspPlayerViewState* view;
    EspNativeGameplayFrameStats frame;
    EspNativeGameplayFrameStats recoveryFrame;
    uint8_t visualFrame;
    int rngExact = 0;
    int recoveryRngExact = 0;
    int recoveryRendered = 0;

    if (!syncOwner()) return;
    serviceTimeline(runtime);

    turn = EspNativeGameplayMonsterActivation_turnView();
    if (turn == NULL || turn->attackProbes == attackVisual.observedAttackProbes) {
        return;
    }

    if (turn->attackProbes != attackVisual.observedAttackProbes + 1U) {
        printf("[MONSTERATKVIS] DEFER probes=%u->%u cause=probe-sequence-gap presentation=no gameplayMutation=no\n",
               (unsigned int)attackVisual.observedAttackProbes,
               (unsigned int)turn->attackProbes);
        attackVisual.observedAttackProbes = turn->attackProbes;
        return;
    }
    if (activeSequence != 0U) {
        printf("[MONSTERATKVIS] REPLACE probe=%u reason=%s sprite=%u priorProbe=%u priorSprite=%u priorShot=%u/%u cause=new-turn-probe presentation=continues gameplayMutation=no\n",
               (unsigned int)turn->attackProbes,
               reasonName(turn->lastReason),
               (unsigned int)turn->lastAttackerSpriteIndex,
               (unsigned int)attackVisual.activeProbe,
               (unsigned int)attackVisual.activeSpriteIndex,
               (unsigned int)activeCompletedLoops,
               (unsigned int)activeTotalLoops);
        clearSequence();
    }

    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL ||
        turn->lastAttackerSpriteIndex == ATTACK_VISUAL_NO_SPRITE) {
        printf("[MONSTERATKVIS] DEFER probe=%u reason=%s cause=not-ready presentation=no gameplayMutation=no\n",
               (unsigned int)turn->attackProbes,
               reasonName(turn->lastReason));
        return;
    }

    monster = EspNativeGameplayMonsterState_find(turn->lastAttackerSpriteIndex);
    if (monster == NULL || monster->alive == 0U ||
        monster->subtype >= ATTACK_VISUAL_SUBTYPE_COUNT) {
        printf("[MONSTERATKVIS] DEFER probe=%u reason=%s sprite=%u cause=attacker-not-live presentation=no gameplayMutation=no\n",
               (unsigned int)turn->attackProbes,
               reasonName(turn->lastReason),
               (unsigned int)turn->lastAttackerSpriteIndex);
        return;
    }

    view = EspPlayerView_view();
    if (!settledPlayerView(view)) {
        printf("[MONSTERATKVIS] DEFER probe=%u reason=%s sprite=%u cause=unsettled-player-view presentation=no gameplayMutation=no\n",
               (unsigned int)turn->attackProbes,
               reasonName(turn->lastReason),
               (unsigned int)monster->spriteIndex);
        return;
    }

    /* Let the first sight cry become audible before the first attack pose.
     * This guard is only presentation time; the committed attack probe waits
     * untouched, with world input blocked and gameplay RNG unchanged. */
    /* Audio installs deadlines in boot milliseconds (millis), NOT engine uptime. */
    const uint32_t sightCheckMs=DoomRPG_GetTimeMS();
    if (EspNativeMonsterAmbience_sightSettling(
            monster->spriteIndex,sightCheckMs)) {
        if (sightHoldLoggedProbe!=turn->attackProbes) {
            sightHoldLoggedProbe=turn->attackProbes;
            printf("[MONSTERSFX] SIGHT-HOLD probe=%u sprite=%u "
                   "guardMs=350 turnMutation=no gameplayRng=untouched checkMs=%u\n",
                   (unsigned)turn->attackProbes,
                   (unsigned)monster->spriteIndex,(unsigned)sightCheckMs);
        }
        return;
    }

    /* A confirmed hit owns pain6 for 250ms. Previously the monster's reply
     * attack pose was admitted immediately after the player's settle frame,
     * often BEFORE the queued pain sound became audible. Keep the existing
     * delivered probe pending (and world input blocked) until that exact
     * presentation deadline; no artificial turn, RNG draw or redraw loop. */
    if (turn->lastReason==ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK &&
        EspNativeGameplayMonsterCombat_painSettling(
            monster->spriteIndex,DoomRPG_GetUpTimeMS())) {
        if (painHoldLoggedProbe!=turn->attackProbes) {
            painHoldLoggedProbe=turn->attackProbes;
            printf("[MONSTERSFX] PAIN-HOLD probe=%u sprite=%u "
                   "reason=committed-pain6/250ms next=existing-attack-probe "
                   "turnMutation=no gameplayRng=untouched\n",
                   (unsigned)turn->attackProbes,
                   (unsigned)monster->spriteIndex);
        }
        return;
    }

    visualFrame = monster->alternateAttack != 0U
                      ? ATTACK_VISUAL_ALTERNATE_FRAME
                      : ATTACK_VISUAL_PRIMARY_FRAME;
    attackVisual.completedProbe = 0U;
    attackVisual.activeProbe = turn->attackProbes;
    attackVisual.activeSpriteIndex = monster->spriteIndex;
    attackVisual.poseActive = 1U;
    activeVisualFrame = visualFrame;
    activeAttackFrame = visualFrame;
    activeSequence = 1U;
    activeTotalLoops = monsterShots[monster->subtype];
    activeCompletedLoops = 1U;
    activePhaseMs = monsterPhaseMs[monster->subtype];

    if (!guardedRender(runtime, view, &frame, &rngExact)) {
        clearSequence();
        ++attackVisual.renderRollbacks;
        recoveryRendered = guardedRender(runtime, view, &recoveryFrame,
                                         &recoveryRngExact);
        printf("[MONSTERATKVIS] ROLLBACK probe=%u reason=%s sprite=%u subtype=%u alt=%u visual=%u cause=%s poseCleared=yes probeConsumed=no retry=yes worldInput=blocked rngExact=%s recoveryRender=%s recoveryRngExact=%s gameplayMutation=no\n",
               (unsigned int)turn->attackProbes,
               reasonName(turn->lastReason),
               (unsigned int)monster->spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)monster->alternateAttack,
               (unsigned int)visualFrame,
               rngExact ? "attack-frame-render-failed" :
                          "render-touched-gameplay-rng",
               rngExact ? "yes" : "NO",
               recoveryRendered ? "yes" : "NO",
               recoveryRngExact ? "yes" : "NO");
        return;
    }

    pendingAttackSoundId=EspNativeMonsterSfx_lookup(monster->mType,
        (uint8_t)(monster->alternateAttack!=0U ? 5U : 4U));
    pendingAttackSoundAtMs=DoomRPG_GetUpTimeMS()+ATTACK_VISUAL_FRAME_MS;

    /* Use the ordinary projectile owner for the configured native attack.
     * Capture the live topology tile, not immutable BSP spawn coordinates.
     * Subsequent shots reuse this tile while combat owns world input. */
    if (EspNativeMonsterProjectile204_attackOwned(
            monster->subtype, monster->alternateAttack)) {
        uint8_t type = 0U, sub = 0U;
        uint16_t link = 0U, order = 0U;
        if (EspMapSpriteTopology_getEntity(monster->spriteIndex,
                                            &type, &sub, &link, &order) &&
            type == 1U && sub == monster->subtype &&
            (link & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                     ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) ==
                (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                 ESP_MAP_SPRITE_TOPOLOGY_ALIVE) &&
            view->destX >= 0 && view->destY >= 0 &&
            view->destX < 2048 && view->destY < 2048) {
            projectileSourceTile =
                (uint16_t)(link & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
            projectileTargetTile =
                (uint16_t)((((uint32_t)view->destY >> 6U) * 32U) +
                           ((uint32_t)view->destX >> 6U));
            {
                uint16_t targetSprite,targetTile;
                if (EspNativeGameplayMonsterTurn_barrelTarget(
                        turn->attackProbes,&targetSprite,&targetTile))
                    projectileTargetTile=targetTile;
            }
            projectileStep = 0U;
            projectileEnabled = 1U;
            projectileSubtype = monster->subtype;
            projectileShots = EspNativeMonsterProjectile204_shots(
                monster->subtype, monster->alternateAttack);
            projectileNextMs = DoomRPG_GetUpTimeMS() +
                               ATTACK_VISUAL_FRAME_MS;
        }
    }

    /* Start the first visual phase only after physical presentation so render
     * cost cannot consume the recovered attack cadence. Retaliation remains a
     * separate gameplay transaction but cannot resolve until the final idle
     * phase has held for its full recovered cadence. */
    attackVisual.observedAttackProbes = turn->attackProbes;
    attackVisual.clearAtMs = DoomRPG_GetUpTimeMS() + activePhaseMs;
    ++attackVisual.presentedAttacks;
    printf("[MONSTERSFX] SIGHT-READY probe=%u sprite=%u checkMs=%u presentedMs=%u held=%u\n",
           (unsigned)turn->attackProbes,(unsigned)monster->spriteIndex,
           (unsigned)sightCheckMs,(unsigned)DoomRPG_GetTimeMS(),
           (unsigned)(sightHoldLoggedProbe==turn->attackProbes));
    printf("[MONSTERATKVIS] ARM probe=%u reason=%s sprite=%u subtype=%u alt=%u loops=%u shot=1/%u phase=attack visual=%u fixedAnim=yes phaseMs=%u projectileFrameMs=%u frame=%08x presented=%u rngExact=yes immutableSprite=yes retaliation=blocked-until-final-idle projectile=%s attackMessage=deferred sound=deferred gameplayMutation=no\n",
           (unsigned int)turn->attackProbes,
           reasonName(turn->lastReason),
           (unsigned int)monster->spriteIndex,
           (unsigned int)monster->subtype,
           (unsigned int)monster->alternateAttack,
           (unsigned int)activeTotalLoops,
           (unsigned int)activeTotalLoops,
           (unsigned int)visualFrame,
           (unsigned int)activePhaseMs,
           (unsigned int)ATTACK_VISUAL_FRAME_MS,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented,
           projectileEnabled != 0U
               ? (projectileSubtype == 6U ? "malwrath204-3shots-armed" :
                  projectileSubtype == 3U ? "imp204-armed" : "configured204-armed")
               : "none");
}
