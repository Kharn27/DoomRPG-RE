#ifndef ESP_NATIVE_SUBTYPE10_CLOSE_H
#define ESP_NATIVE_SUBTYPE10_CLOSE_H

#include "esp_native_subtype10_pending.h"
#include "esp_map_runtime.h"

/* Closed stage2 outcome, distinct from the READY/BLOCKED preparation.
 * A blocked original cast consumes the attack but retains the claim.
 * Technical failure consumes neither. No render, sound or RNG in this leaf.
 * The outer coordinator must hold the presentation and turn service gates
 * until it has applied the transient leases and handed off this intent. */
typedef enum EspNativeSubtype10CloseResult_e {
    ESP_SUBTYPE10_CLOSE_INVALID=-1,
    ESP_SUBTYPE10_CLOSE_BLOCKED=0,
    ESP_SUBTYPE10_CLOSE_RAISED=1
} EspNativeSubtype10CloseResult;

typedef enum EspNativeSubtype10CloseMessage_e {
    ESP_SUBTYPE10_CLOSE_MESSAGE_NONE=0,
    ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED=1,
    ESP_SUBTYPE10_CLOSE_MESSAGE_REVIVED=2
} EspNativeSubtype10CloseMessage;

typedef struct EspNativeSubtype10CloseIntent_s {
    uint32_t arena, probe;
    uint16_t caster, target;
    uint8_t message, refreshFacing, offerSight, reserved;
} EspNativeSubtype10CloseIntent;

/* The blocked path never calls commitReinsert. Still authenticate the raw
 * saved tile, arena and public dead projection, without requiring a spare
 * link serial for an operation which does not link anything. Caller holds
 * stable serialized views (including the current combat projection). */
static inline int EspNativeSubtype10Close_projection(
    const EspNativeSubtype10Pending* p){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(p->target);
    uint8_t type,sub;uint16_t link,order;
    const uint16_t required=ESP_MAP_SPRITE_TOPOLOGY_EXISTS|
        ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT|ESP_MAP_SPRITE_TOPOLOGY_LINKED|
        ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    if(!runtime||runtime->arenaFNV1a!=p->arena||!topology||!m||m->alive||
       !EspMapSpriteTopology_getEntityBase(p->target,&type,&sub,&link,&order)||
       type!=ESP_MAP_ENTITY_TYPE_ENEMY||sub!=m->subtype||
       (link&required)!=required||(link&ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)||
       (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=p->tile||
       !order||order>topology->nextLinkOrder)return 0;
    return EspMapSpriteTopology_getEntity(p->target,&type,&sub,&link,&order)&&
        type==ESP_MAP_ENTITY_TYPE_ENEMY&&sub==m->subtype&&
        !(link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))&&!order;
}

/* Terminal logical closure of the serialized candidate owner group.
 * effect slot is zero-initialized, independent storage, never overwritten
 * while unconsumed. No call/yield/observer between successful core commit
 * and cursor closure. All fallible checks precede these assignments.
 * A late change between READY and authenticated commit is technical INVALID,
 * not a retrospective gameplay failure. A successful journal is deliberately
 * not exposed after closure. The later resident coordinator must integrate
 * the actual presentation leases and sight selector before opening service.
 * committedAttacks counts terminal enemy attempts, including blocked raise;
 * committedMisses remains the ordinary player-damage MISS statistic. */
static inline EspNativeSubtype10CloseResult EspNativeSubtype10Close_resolve(
    EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* turn,
    EspNativeGameplayMonsterRetaliationView* ret,EspNativeMonsterLifecycle* life,
    EspNativeSubtype10Reservations* claims,EspNativeSubtype10DeathOrigins* origins,
    const EspNativeGameplayMonsterPositionView* positions,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,EspNativeSubtype10CloseIntent* effect){
    const EspNativeSubtype10CloseIntent empty={0};
    if(!effect||memcmp(effect,&empty,sizeof empty)||
       !EspNativeSubtype10Pending_current(pending,turn,ret,claims)||
       ret->committedAttacks==UINT32_MAX)return ESP_SUBTYPE10_CLOSE_INVALID;
    EspNativeSubtype10RaisePublication prepared;
    const EspNativeSubtype10RaiseResult result=EspNativeSubtype10Pending_prepare(
        pending,turn,ret,life,claims,origins,positions,playerX,playerY,readTypes,context,&prepared);
    if(result!=ESP_SUBTYPE10_RAISE_READY&&result!=ESP_SUBTYPE10_RAISE_BLOCKED)
        return ESP_SUBTYPE10_CLOSE_INVALID;
    if(result==ESP_SUBTYPE10_RAISE_BLOCKED&&!EspNativeSubtype10Close_projection(pending))
        return ESP_SUBTYPE10_CLOSE_INVALID;
    EspNativeSubtype10CloseIntent next={0};
    next.arena=pending->arena;next.probe=pending->probe;
    next.caster=pending->caster;next.target=pending->target;
    next.message=(uint8_t)(result==ESP_SUBTYPE10_RAISE_READY?
        ESP_SUBTYPE10_CLOSE_MESSAGE_REVIVED:ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED);
    next.refreshFacing=next.offerSight=(uint8_t)(result==ESP_SUBTYPE10_RAISE_READY);
    if(result==ESP_SUBTYPE10_RAISE_READY){
        EspNativeSubtype10RaiseJournal journal={0};
        if(!EspNativeSubtype10Pending_commitOwners(pending,turn,ret,&prepared,life,claims,
            origins,positions,playerX,playerY,readTypes,context,&journal))
            return ESP_SUBTYPE10_CLOSE_INVALID;
        /* The core is now irreversible within this logical close. No
         * further fallible operation or external effect here. */
    }
    ret->lastAttackerSpriteIndex=next.caster;
    ret->observedAttackProbes=ret->lastResolvedProbe=next.probe;
    ++ret->committedAttacks;
    memset(pending,0,sizeof *pending);
    *effect=next;
    return result==ESP_SUBTYPE10_RAISE_READY?ESP_SUBTYPE10_CLOSE_RAISED:ESP_SUBTYPE10_CLOSE_BLOCKED;
}
#endif
