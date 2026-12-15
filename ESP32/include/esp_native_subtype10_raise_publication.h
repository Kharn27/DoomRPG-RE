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
#endif
