#ifndef ESP_NATIVE_SUBTYPE10_RAISE_PUBLICATION_H
#define ESP_NATIVE_SUBTYPE10_RAISE_PUBLICATION_H

#include <string.h>
#include "esp_native_subtype10_raise.h"
#include "esp_map_sprite_topology.h"

/* Candidate prepublication boundary, not a resident journal or a weapon18
 * executor. The serialized caller authenticates the pending attack, holds
 * stable owner views and supplies the CURRENT player/typed occupancy.
 * No owner writes until the entire logical + spatial candidate is ready.
 * This only commits the canonical reinsert; the enclosing coordinator
 * still owns all record, origin, claims, presentation, sound and turn
 * writes and the exact topology inverse on any subsequent failure. */
typedef struct EspNativeSubtype10RaisePublication_s {
    EspNativeSubtype10RaiseStage logical;
    EspMapSpriteTopologyMonsterReinsert reinsert;
    uint16_t caster;
    uint16_t target;
} EspNativeSubtype10RaisePublication;

static inline EspNativeSubtype10RaiseResult EspNativeSubtype10RaisePublication_prepare(
    const EspNativeMonsterLifecycle* life,const EspNativeSubtype10Reservations* claims,
    const EspNativeSubtype10DeathOrigins* origins,const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,uint16_t caster,uint16_t target,
    uint16_t linkTile,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,EspNativeSubtype10RaisePublication* out){
    if(!out)return ESP_SUBTYPE10_RAISE_INVALID;
    EspNativeSubtype10RaisePublication next={0};
    const EspNativeSubtype10RaiseResult result=EspNativeSubtype10Raise_prepare(
        life,claims,origins,monsters,positions,caster,target,linkTile,
        playerX,playerY,readTypes,context,&next.logical);
    if(result!=ESP_SUBTYPE10_RAISE_READY)return result;
    /* Require the actual public dead projection and exact saved raw tile.
     * Raw topology alone is deliberately insufficient to admit a raise. */
    uint8_t type,sub;
    uint16_t link,order;
    if(!EspMapSpriteTopology_getEntity(target,&type,&sub,&link,&order)||
       type!=ESP_MAP_ENTITY_TYPE_ENEMY||sub!=next.logical.before.subtype||
       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))||order||
       !EspMapSpriteTopology_prepareMonsterRaiseReinsert(target,linkTile,
            next.logical.retainTrimHidden,&next.reinsert)||
       next.reinsert.arenaFNV!=monsters->sourceArenaFNV1a)
        return ESP_SUBTYPE10_RAISE_INVALID;
    next.caster=caster;next.target=target;
    *out=next;
    return ESP_SUBTYPE10_RAISE_READY;
}

/* Compare explicit logical members rather than aggregate padding. Both
 * compact history images have canonical tails; do not compare only HP or
 * the target's bit, as a forged image could overwrite unrelated members. */
static inline int EspNativeSubtype10RaisePublication_same(
    const EspNativeSubtype10RaisePublication* a,const EspNativeSubtype10RaisePublication* b){
    return a&&b&&a->caster==b->caster&&a->target==b->target&&
        a->logical.linkTile==b->logical.linkTile&&
        a->logical.retainTrimHidden==b->logical.retainTrimHidden&&
        a->logical.reserved==b->logical.reserved&&
        !memcmp(&a->logical.lifecycle,&b->logical.lifecycle,sizeof a->logical.lifecycle)&&
        !memcmp(&a->logical.reservations,&b->logical.reservations,sizeof a->logical.reservations)&&
        !memcmp(&a->logical.origins,&b->logical.origins,sizeof a->logical.origins)&&
        !memcmp(&a->logical.before,&b->logical.before,sizeof a->logical.before)&&
        !memcmp(&a->logical.after,&b->logical.after,sizeof a->logical.after)&&
        !memcmp(&a->reinsert,&b->reinsert,sizeof a->reinsert);
}

/* Re-derive using the current independently supplied pending identities
 * and occupancy. A changed relevant owner or stale topology is a technical
 * refusal; BLOCKED at this late boundary is not a commit. No RNG or effects.
 * No call/yield is allowed between this check and the canonical commit. */
static inline int EspNativeSubtype10RaisePublication_commitReinsert(
    const EspNativeSubtype10RaisePublication* prepared,
    const EspNativeMonsterLifecycle* life,const EspNativeSubtype10Reservations* claims,
    const EspNativeSubtype10DeathOrigins* origins,const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,uint16_t caster,uint16_t target,
    uint16_t linkTile,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context){
    EspNativeSubtype10RaisePublication current;
    if(!prepared||prepared->caster!=caster||prepared->target!=target||
       EspNativeSubtype10RaisePublication_prepare(life,claims,origins,monsters,positions,
           caster,target,linkTile,playerX,playerY,readTypes,context,&current)!=ESP_SUBTYPE10_RAISE_READY||
       !EspNativeSubtype10RaisePublication_same(prepared,&current))return 0;
    return EspMapSpriteTopology_commitMonsterReinsert(&current.reinsert);
}

/* Reversible core publication under one serialized caller, not an installed
 * weapon18 pending owner. The caller owns a zero-initialized temporary
 * journal, keeps the prepared image immutable until closure, and guarantees
 * that all owner addresses remain valid and distinct. No external service,
 * observer, render, yield or irreversible effect while this journal is open.
 * Pointers are transaction-local only; none are persisted or map-resident.
 * Presentation leases, pending consumption, sight selection and turn cursor
 * remain outside this core until the enclosing coordinator exists. */
typedef struct EspNativeSubtype10RaiseJournal_s {
    EspNativeMonsterLifecycle beforeLife;
    EspNativeSubtype10Reservations beforeClaims;
    EspNativeSubtype10DeathOrigins beforeOrigins;
    const EspNativeSubtype10RaisePublication* publication;
    EspNativeMonsterLifecycle* life;
    EspNativeSubtype10Reservations* claims;
    EspNativeSubtype10DeathOrigins* origins;
    EspNativeGameplayMonsterRecord* record;
} EspNativeSubtype10RaiseJournal;

static inline int EspNativeSubtype10RaisePublication_commitOwners(
    const EspNativeSubtype10RaisePublication* prepared,
    EspNativeMonsterLifecycle* life,EspNativeSubtype10Reservations* claims,
    EspNativeSubtype10DeathOrigins* origins,
    const EspNativeGameplayMonsterPositionView* positions,uint16_t caster,uint16_t target,
    uint16_t linkTile,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,EspNativeSubtype10RaiseJournal* journal){
    if(!journal||journal->publication||!prepared||!life||!claims||!origins)return 0;
    /* Bind the actual mutable MonsterState record, not a detached view or a
     * caller-provided record with the same sprite index. */
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,target);
    EspNativeGameplayMonsterRecord* record=EspNativeGameplayMonsterState_findMutable(target);
    if(ordinal<0||!record||record!=&monsters->records[ordinal]||
       memcmp(record,&prepared->logical.before,sizeof *record))return 0;
    /* Only fallible write is the authenticated canonical topology leaf.
     * Its refusal leaves every owner and the journal untouched. After it
     * succeeds, all remaining writes are bounded, infallible assignments. */
    if(!EspNativeSubtype10RaisePublication_commitReinsert(prepared,life,claims,origins,
        monsters,positions,caster,target,linkTile,playerX,playerY,readTypes,context))return 0;
    journal->beforeLife=*life;
    journal->beforeClaims=*claims;
    journal->beforeOrigins=*origins;
    journal->life=life;journal->claims=claims;journal->origins=origins;journal->record=record;
    *record=prepared->logical.after;
    *life=prepared->logical.lifecycle;
    *claims=prepared->logical.reservations;
    *origins=prepared->logical.origins;
    journal->publication=prepared;
    return 1;
}

/* Undo only the current, still-private publication. A stale/changed image is
 * an invariant failure for the enclosing caller, not permission to overwrite
 * another transaction. The canonical inverse is validated before any owner
 * restoration. No allocation, RNG, callback, or whole-map snapshot. */
static inline int EspNativeSubtype10RaisePublication_rollbackOwners(
    EspNativeSubtype10RaiseJournal* journal){
    if(!journal||!journal->publication)return 0;
    const EspNativeSubtype10RaisePublication* p=journal->publication;
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,p->target);
    if(ordinal<0||!journal->record||!journal->life||!journal->claims||!journal->origins||
       journal->record!=&monsters->records[ordinal]||
       journal->record!=EspNativeGameplayMonsterState_findMutable(p->target)||
       memcmp(journal->record,&p->logical.after,sizeof *journal->record)||
       memcmp(journal->life,&p->logical.lifecycle,sizeof *journal->life)||
       memcmp(journal->claims,&p->logical.reservations,sizeof *journal->claims)||
       memcmp(journal->origins,&p->logical.origins,sizeof *journal->origins)||
       !EspMapSpriteTopology_rollbackMonsterReinsert(&p->reinsert))return 0;
    *journal->record=p->logical.before;
    *journal->life=journal->beforeLife;
    *journal->claims=journal->beforeClaims;
    *journal->origins=journal->beforeOrigins;
    memset(journal,0,sizeof *journal);
    return 1;
}
#endif
