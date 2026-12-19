#ifndef ESP_NATIVE_SUBTYPE10_TURN_CONSUMER_H
#define ESP_NATIVE_SUBTYPE10_TURN_CONSUMER_H

#include "esp_native_subtype10_presentation.h"
#include "esp_native_gameplay_monster_attack_visual.h"

/* Candidate pause identity. The scheduler must capture this independently
 * when it pauses on an actual weapon18 publication; never reconstruct it
 * from the last retaliation or a corpse reservation after the fact.
 * No resident slot or ordinary-attack behavior change in this milestone. */
typedef struct EspNativeSubtype10TurnPause_s {
    uint32_t arena, turn, probe;
    uint16_t caster, reserved;
} EspNativeSubtype10TurnPause;

/* The activation gate renumbers delivered probes independently. Do not
 * equate a raw producer advance with delivery, or accept a later cursor.
 * Read after temporary movement composition overrides have been cleared. */
static inline int EspNativeSubtype10TurnConsumer_delivered(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterTurnView* raw,
    const EspNativeGameplayMonsterTurnView* delivered){
    return pause&&raw&&delivered&&pause->arena&&pause->turn&&pause->probe&&
        !pause->reserved&&pause->caster<ESP_SUBTYPE10_CORPSE_MAX&&
        raw->active==1U&&delivered->active==1U&&
        raw->sourceArenaFNV1a==pause->arena&&delivered->sourceArenaFNV1a==pause->arena&&
        raw->noAttackTurns==pause->turn&&delivered->noAttackTurns==pause->turn&&
        raw->attackProbes==pause->probe&&delivered->attackProbes==pause->probe&&
        raw->lastAttackerSpriteIndex==pause->caster&&
        delivered->lastAttackerSpriteIndex==pause->caster&&
        raw->lastReason==delivered->lastReason;
}

/* The private animation owner must separately report isProbeComplete
 * for this exact probe. Its public view alone cannot prove its private
 * timeline/projectile lease is closed. */
static inline int EspNativeSubtype10TurnConsumer_visualDone(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterAttackVisualView* visual,int complete){
    return pause&&pause->probe&&visual&&complete==1&&visual->active==1U&&
        visual->sourceArenaFNV1a==pause->arena&&
        visual->observedAttackProbes==pause->probe&&visual->completedProbe==pause->probe&&
        !visual->activeProbe&&!visual->poseActive&&!visual->clearAtMs&&
        visual->activeSpriteIndex==UINT16_MAX;
}

static inline EspNativeSubtype10CloseResult EspNativeSubtype10TurnConsumer_close(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterTurnView* raw,const EspNativeGameplayMonsterTurnView* delivered,
    const EspNativeGameplayMonsterAttackVisualView* visual,int complete,
    EspNativeSubtype10Pending* pending,EspNativeGameplayMonsterRetaliationView* ret,
    EspNativeMonsterLifecycle* life,EspNativeSubtype10Reservations* claims,
    const EspNativeGameplayMonsterPositionView* positions,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10SightCandidate* sight,EspNativeSubtype10CloseIntent* effect){
    if(!EspNativeSubtype10TurnConsumer_delivered(pause,raw,delivered)||
       !EspNativeSubtype10TurnConsumer_visualDone(pause,visual,complete)||
       !EspNativeSubtype10Pending_current(pending,raw,ret,claims))
        return ESP_SUBTYPE10_CLOSE_INVALID;
    return EspNativeGameplayMonsterCombat_closeSubtype10(pending,raw,ret,life,claims,
        positions,playerX,playerY,readTypes,context,sight,effect);
}

/* Exact terminal cursor, not the ordinary scheduler's >= comparison.
 * Pending must have been consumed. This predicate is meaningful only for
 * a pause owned by the weapon18 scheduler path. */
static inline int EspNativeSubtype10TurnConsumer_closed(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterTurnView* raw,const EspNativeGameplayMonsterTurnView* delivered,
    const EspNativeGameplayMonsterRetaliationView* ret,const EspNativeSubtype10Pending* pending){
    const EspNativeSubtype10Pending empty={0};
    return EspNativeSubtype10TurnConsumer_delivered(pause,raw,delivered)&&
        ret&&ret->active==1U&&ret->sourceArenaFNV1a==pause->arena&&
        ret->observedAttackProbes==pause->probe&&ret->lastResolvedProbe==pause->probe&&
        ret->lastAttackerSpriteIndex==pause->caster&&pending&&
        !memcmp(pending,&empty,sizeof empty);
}

/* Acknowledge only AFTER the actual HUD/facing owner has received the exact
 * intent. This leaf cannot deliver those effects itself. Sight has already
 * been offered by combat; its later drain is not a turn-resume barrier.
 * A mismatched/repeated acknowledgement leaves the slot unchanged. */
static inline int EspNativeSubtype10TurnConsumer_ack(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterTurnView* raw,const EspNativeGameplayMonsterTurnView* delivered,
    const EspNativeGameplayMonsterRetaliationView* ret,const EspNativeSubtype10Pending* pending,
    EspNativeSubtype10CloseIntent* effect,const EspNativeSubtype10CloseIntent* handedOff){
    if(!EspNativeSubtype10TurnConsumer_closed(pause,raw,delivered,ret,pending)||
       !effect||!handedOff||effect==handedOff||
       memcmp(effect,handedOff,sizeof *effect)||
       effect->arena!=pause->arena||effect->probe!=pause->probe||effect->caster!=pause->caster||
       effect->target>=ESP_SUBTYPE10_CORPSE_MAX||effect->target==pause->caster||
       effect->reserved||effect->offerSight||
       !((effect->message==ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED&&!effect->refreshFacing)||
         (effect->message==ESP_SUBTYPE10_CLOSE_MESSAGE_REVIVED&&effect->refreshFacing==1U)))
        return 0;
    memset(effect,0,sizeof *effect);
    return 1;
}

/* Caller clears its owned pause only after this gate passes. No advancement
 * of an ordinal, playback, RNG, or publication of a new attack here. */
static inline int EspNativeSubtype10TurnConsumer_canResume(
    const EspNativeSubtype10TurnPause* pause,
    const EspNativeGameplayMonsterTurnView* raw,const EspNativeGameplayMonsterTurnView* delivered,
    const EspNativeGameplayMonsterRetaliationView* ret,const EspNativeSubtype10Pending* pending,
    const EspNativeSubtype10CloseIntent* effect){
    const EspNativeSubtype10CloseIntent empty={0};
    return EspNativeSubtype10TurnConsumer_closed(pause,raw,delivered,ret,pending)&&
        effect&&!memcmp(effect,&empty,sizeof empty);
}

/* Actual owner adapters, candidate entry points only. No resident weapon18
 * call site yet. raw() never syncs/initializes; capturePause() is read-only
 * and requires an existing scheduler pause. The weapon18 producer must own
 * the pause kind and keep it through handoff, including a final member. */
const EspNativeGameplayMonsterTurnView* EspNativeSubtype10TurnConsumer_raw(void);
int EspNativeSubtype10TurnConsumer_capturePause(EspNativeSubtype10TurnPause* out);
int EspNativeSubtype10TurnConsumer_pauseCurrent(const EspNativeSubtype10TurnPause* pause);
EspNativeSubtype10CloseResult EspNativeSubtype10TurnConsumer_closeResident(
    const EspNativeSubtype10TurnPause* pause,EspNativeSubtype10Pending* pending,
    EspNativeMonsterLifecycle* life,EspNativeSubtype10Reservations* claims,
    const EspNativeGameplayMonsterPositionView* positions,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10SightCandidate* sight,EspNativeSubtype10CloseIntent* effect);
int EspNativeSubtype10TurnConsumer_ackResident(
    const EspNativeSubtype10TurnPause* pause,const EspNativeSubtype10Pending* pending,
    EspNativeSubtype10CloseIntent* effect,const EspNativeSubtype10CloseIntent* handedOff);
int EspNativeSubtype10TurnConsumer_canResumeResident(
    const EspNativeSubtype10TurnPause* pause,const EspNativeSubtype10Pending* pending,
    const EspNativeSubtype10CloseIntent* effect);
#endif
