#ifndef ESP_NATIVE_SUBTYPE10_PENDING_H
#define ESP_NATIVE_SUBTYPE10_PENDING_H

#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_subtype10_raise_publication.h"

/* Candidate transient producer-owned slot, never SAVE data. Not installed
 * in MonsterTurn yet. One serialized producer/consumer owns its lifetime;
 * only a successful original ordered reservation may arm it. The caller
 * owns the stationary AI gate and already-drawn special byte. No RNG here.
 * No pending slot may be reconstructed from a reservation bit alone. */
typedef struct EspNativeSubtype10Pending_s {
    uint32_t arena, roster, turn, probe;
    uint16_t caster, target, tile;
    uint8_t weapon, reserved;
} EspNativeSubtype10Pending;

/* At a settled consumer boundary there must be no outstanding probe.
 * Refuse sequence wrap rather than let an old capability become current. */
static inline int EspNativeSubtype10Pending_idle(
    const EspNativeGameplayMonsterTurnView* turn,
    const EspNativeGameplayMonsterRetaliationView* ret){
    return turn&&ret&&turn->active==1U&&ret->active==1U&&
        turn->sourceArenaFNV1a&&turn->sourceArenaFNV1a==ret->sourceArenaFNV1a&&
        turn->noAttackTurns&&turn->attackProbes!=UINT32_MAX&&
        turn->attackProbes==ret->observedAttackProbes&&
        ret->lastResolvedProbe==ret->observedAttackProbes;
}

/* Selection and identity are produced together; no independently supplied
 * target identity or "already reserved" shortcut. No change on NONE/INVALID.
 * The view is the actual producer-owned storage when eventually installed,
 * not a public accessor copy. Until then tests supply controlled views. */
static inline EspNativeSubtype10CorpseResult EspNativeSubtype10Pending_arm(
    EspNativeSubtype10Pending* pending,EspNativeGameplayMonsterTurnView* turn,
    const EspNativeGameplayMonsterRetaliationView* ret,
    EspNativeSubtype10Reservations* claims,const EspNativeMonsterLifecycle* life,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint16_t caster,uint8_t special,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context){
    const EspNativeSubtype10Pending empty={0};
    if(!pending||memcmp(pending,&empty,sizeof empty)||!claims||!monsters||
       !EspNativeSubtype10Pending_idle(turn,ret)||
       turn->sourceArenaFNV1a!=monsters->sourceArenaFNV1a)return ESP_SUBTYPE10_CORPSE_INVALID;
    EspNativeSubtype10Reservations nextClaims;
    uint16_t selected;
    const EspNativeSubtype10CorpseResult result=EspNativeSubtype10Reservations_prepare(
        claims,life,monsters,positions,origins,caster,special,playerX,playerY,readTypes,context,
        &nextClaims,&selected);
    if(result!=ESP_SUBTYPE10_CORPSE_FOUND)return result;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,selected);
    if(ordinal<0)return ESP_SUBTYPE10_CORPSE_INVALID;
    EspNativeSubtype10Pending next={0};
    next.arena=nextClaims.arena;next.roster=nextClaims.roster;
    next.turn=turn->noAttackTurns;next.probe=turn->attackProbes+1U;
    next.caster=caster;next.target=selected;next.tile=positions->records[ordinal].tileIndex;
    next.weapon=18U;
    *claims=nextClaims;
    *pending=next;
    turn->lastAttackerSpriteIndex=caster;
    turn->attackProbes=next.probe;
    return ESP_SUBTYPE10_CORPSE_FOUND;
}

/* Consumer still has the preceding observed/resolved cursor. An independent
 * current producer view binds the pending to exactly one outstanding probe.
 * Pending is trusted producer storage, never a caller-constructed capability.
 * It remains armed through BLOCKED or technical rollback; only the later
 * enclosing close may consume it and advance the consumer cursor. */
static inline int EspNativeSubtype10Pending_current(
    const EspNativeSubtype10Pending* p,const EspNativeGameplayMonsterTurnView* turn,
    const EspNativeGameplayMonsterRetaliationView* ret,const EspNativeSubtype10Reservations* claims){
    return p&&turn&&ret&&claims&&p->weapon==18U&&!p->reserved&&p->probe&&p->turn&&
        p->caster<ESP_SUBTYPE10_CORPSE_MAX&&p->target<ESP_SUBTYPE10_CORPSE_MAX&&
        p->caster!=p->target&&p->tile<1024U&&
        turn->active==1U&&ret->active==1U&&p->arena&&
        p->arena==turn->sourceArenaFNV1a&&p->arena==ret->sourceArenaFNV1a&&
        p->arena==claims->arena&&p->roster==claims->roster&&claims->known==1U&&
        p->turn==turn->noAttackTurns&&p->probe==turn->attackProbes&&
        p->caster==turn->lastAttackerSpriteIndex&&
        ret->observedAttackProbes==p->probe-1U&&ret->lastResolvedProbe==p->probe-1U;
}

static inline EspNativeSubtype10RaiseResult EspNativeSubtype10Pending_prepare(
    const EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* turn,
    const EspNativeGameplayMonsterRetaliationView* ret,
    const EspNativeMonsterLifecycle* life,const EspNativeSubtype10Reservations* claims,
    const EspNativeSubtype10DeathOrigins* origins,const EspNativeGameplayMonsterPositionView* positions,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10RaisePublication* out){
    if(!EspNativeSubtype10Pending_current(pending,turn,ret,claims))return ESP_SUBTYPE10_RAISE_INVALID;
    return EspNativeSubtype10RaisePublication_prepare(life,claims,origins,
        EspNativeGameplayMonsterState_view(),positions,pending->caster,pending->target,pending->tile,
        playerX,playerY,readTypes,context,out);
}

/* Reversible private publication. Revalidate live pending/consumer identity
 * immediately before entering the c2b1 owner journal. No public raw target
 * arguments; no cursor consumption, presentation, or RNG until close. */
static inline int EspNativeSubtype10Pending_commitOwners(
    const EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* turn,
    const EspNativeGameplayMonsterRetaliationView* ret,const EspNativeSubtype10RaisePublication* prepared,
    EspNativeMonsterLifecycle* life,EspNativeSubtype10Reservations* claims,
    EspNativeSubtype10DeathOrigins* origins,const EspNativeGameplayMonsterPositionView* positions,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10RaiseJournal* journal){
    if(!EspNativeSubtype10Pending_current(pending,turn,ret,claims))return 0;
    return EspNativeSubtype10RaisePublication_commitOwners(prepared,life,claims,origins,positions,
        pending->caster,pending->target,pending->tile,playerX,playerY,readTypes,context,journal);
}
#endif
