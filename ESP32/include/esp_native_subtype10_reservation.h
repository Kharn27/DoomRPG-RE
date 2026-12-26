#ifndef ESP_NATIVE_SUBTYPE10_RESERVATION_H
#define ESP_NATIVE_SUBTYPE10_RESERVATION_H

#include "esp_native_monster_lifecycle.h"
#include "esp_native_subtype10_death_origin.h"
#include "esp_native_subtype10_occupancy.h"

/* Candidate, caller-owned, NOT a resident singleton or SAVE ABI.
 * Original reservation is a target bit, not a caster lock or a timer.
 * Neither trim nor a failed original raise clears it. No release on
 * cancellation is invented here; success resolution is a separate boundary.
 * Only initialize at a proven fresh lifecycle, never from old checkpoint HP. */
#define ESP_SUBTYPE10_RESERVATION_BYTES ((ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT+7U)/8U)
typedef struct EspNativeSubtype10Reservations_s {
    uint32_t arena, roster;
    uint16_t count;
    uint8_t bits[ESP_SUBTYPE10_RESERVATION_BYTES];
    uint8_t known;
} EspNativeSubtype10Reservations;

static inline unsigned EspNativeSubtype10Reservations_raw(
    const EspNativeSubtype10Reservations* owner,uint16_t ordinal){
    return (owner->bits[ordinal>>3U]>>(ordinal&7U))&1U;
}
static inline int EspNativeSubtype10Reservations_valid(
    const EspNativeSubtype10Reservations* owner,const EspNativeMonsterLifecycle* life,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(!owner||!origins||owner->known!=1U||
       !EspNativeMonsterLifecycle_residentValid(life,monsters,positions)||
       owner->arena!=life->drops.arena||owner->roster!=life->drops.roster||
       owner->count!=life->drops.count)return 0;
    for(uint16_t i=0;i<ESP_SUBTYPE10_RESERVATION_BYTES*8U;++i){
        unsigned reserved=EspNativeSubtype10Reservations_raw(owner,i);
        if(i>=owner->count){if(reserved)return 0;continue;}
        unsigned fate=EspNativeMonsterLifecycle_raw(life,i);
        EspNativeSubtype10DeathOrigin origin=EspNativeSubtype10DeathOrigin_classify(
            origins,i,monsters->records[i].alive);
        if(fate==ESP_NATIVE_MONSTER_FATE_LIVE){
            if(reserved||origin!=ESP_SUBTYPE10_DEATH_ALIVE)return 0;
        }else if(fate==ESP_NATIVE_MONSTER_FATE_CORPSE){
            if(origin!=ESP_SUBTYPE10_DEATH_NORMAL)return 0;
        }else if(fate==ESP_NATIVE_MONSTER_FATE_HIDDEN){
            if(origin==ESP_SUBTYPE10_DEATH_SPECIAL){
                /* Explicitly admitted special-death owners: family birth
                 * and the existing combat blast. Neither is a corpse. */
                if(reserved||(monsters->records[i].subtype!=7U&&
                             monsters->records[i].subtype!=8U))return 0;
            }else{
                if(origin!=ESP_SUBTYPE10_DEATH_NORMAL&&origin!=ESP_SUBTYPE10_DEATH_GIB)return 0;
                if(reserved&&origin==ESP_SUBTYPE10_DEATH_GIB)return 0;
            }
        }else return 0;
    }
    return 1;
}
static inline int EspNativeSubtype10Reservations_init(
    EspNativeSubtype10Reservations* out,const EspNativeMonsterLifecycle* life,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,unsigned provenFresh){
    if(!out||provenFresh!=1U||!EspNativeMonsterLifecycle_residentValid(life,monsters,positions))return 0;
    if(life->inactive.count!=monsters->count)return 0;
    for(uint16_t i=0;i<monsters->count;++i)
        if(EspNativeMonsterLifecycle_raw(life,i)!=ESP_NATIVE_MONSTER_FATE_LIVE||
           EspNativeMonsterDropOnce_raw(&life->drops,i)!=ESP_NATIVE_DROP_ONCE_AVAILABLE||
           life->inactive.sprites[i]!=monsters->records[i].spriteIndex)return 0;
    EspNativeSubtype10Reservations next={0};
    next.arena=life->drops.arena;next.roster=life->drops.roster;
    next.count=life->drops.count;next.known=1U;
    if(!EspNativeSubtype10Reservations_valid(&next,life,monsters,positions,origins))return 0;
    *out=next;return 1;
}

/* Pure common-history candidate. Reservation validation authenticates all
 * live members (including both children) as unreserved. Pair catalog and
 * spatial authorization remain the caller's responsibility. The caller
 * must stage SPECIAL provenance and the dead parent MonsterState together,
 * then validate the final image before publication. */
static inline int EspNativeSubtype10Reservations_prepareSubtype7Family(
    const EspNativeSubtype10Reservations* claims,
    const EspNativeMonsterLifecycle* life,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    uint16_t parent,uint32_t roll,unsigned firstBlocked,unsigned secondBlocked,
    EspNativeMonsterLifecycle* out,uint8_t* classify){
    if(!EspNativeSubtype10Reservations_valid(claims,life,monsters,positions,origins))
        return 0;
    return EspNativeMonsterLifecycle_prepareSubtype7Family(life,monsters,
        parent,roll,firstBlocked,secondBlocked,out,classify);
}

typedef struct EspNativeSubtype10ReservationContext_s {
    const EspNativeSubtype10Reservations* owner;
    const EspNativeMonsterLifecycle* life;
    const EspNativeGameplayMonsterView* monsters;
    const EspNativeGameplayMonsterPositionView* positions;
    EspNativeSubtype10TileTypes readTypes;
    void* occupancyContext;
    int16_t playerX,playerY;
} EspNativeSubtype10ReservationContext;
static inline int EspNativeSubtype10Reservations_read(
    void* opaque,uint16_t index,EspNativeSubtype10CorpseCandidate* row){
    const EspNativeSubtype10ReservationContext* c=(const EspNativeSubtype10ReservationContext*)opaque;
    if(!c||!row||index>=c->life->inactive.count)return 0;
    uint16_t sprite=c->life->inactive.sprites[index];
    int ordinal=EspNativeMonsterLifecycle_ordinal(c->monsters,sprite);
    if(ordinal<0)return 0;
    const EspNativeGameplayMonsterPositionRecord* p=&c->positions->records[ordinal];
    row->sprite=sprite;row->x=(int16_t)p->worldX;row->y=(int16_t)p->worldY;
    row->corpse=(uint8_t)(EspNativeMonsterLifecycle_raw(c->life,(uint16_t)ordinal)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    row->reserved=(uint8_t)EspNativeSubtype10Reservations_raw(c->owner,(uint16_t)ordinal);
    return 1;
}
static inline int EspNativeSubtype10Reservations_occupied(
    void* opaque,int16_t x,int16_t y,uint16_t mask){
    EspNativeSubtype10ReservationContext* c=(EspNativeSubtype10ReservationContext*)opaque;
    return EspNativeSubtype10Occupancy_query(x,y,c->playerX,c->playerY,mask,
        c->readTypes,c->occupancyContext);
}

/* Consumes no RNG. Caller supplies the already-drawn special byte from the
 * stationary subtype10 decision and owns caster target/attack publication.
 * A complete stable typed-chain provider is mandatory; unavailable is not
 * free. On NONE/INVALID both outputs untouched. On FOUND stage one bit in
 * a separate image; the enclosing serialized journal owns publication,
 * stale-view exclusion and rollback (not a general-purpose commit API).
 * Entire known lifecycle/provenance is authenticated even on gate misses. */
static inline EspNativeSubtype10CorpseResult EspNativeSubtype10Reservations_prepare(
    const EspNativeSubtype10Reservations* owner,const EspNativeMonsterLifecycle* life,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint16_t caster,uint8_t special,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10Reservations* out,uint16_t* selected){
    if(!out||out==owner||!selected||!readTypes||
       !EspNativeSubtype10Corpse_validXY(playerX,playerY)||
       !EspNativeSubtype10Reservations_valid(owner,life,monsters,positions,origins))
        return ESP_SUBTYPE10_CORPSE_INVALID;
    int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,caster);
    if(ordinal<0||monsters->records[ordinal].subtype!=10U||!monsters->records[ordinal].alive||
       EspNativeSubtype10Inactive_index(&life->inactive,caster)>=0)
        return ESP_SUBTYPE10_CORPSE_INVALID;
    if(special>=84U)return ESP_SUBTYPE10_CORPSE_NONE;
    EspNativeSubtype10ReservationContext c={owner,life,monsters,positions,readTypes,context,playerX,playerY};
    const EspNativeGameplayMonsterPositionRecord* p=&positions->records[ordinal];
    uint16_t sprite;
    EspNativeSubtype10CorpseResult result=EspNativeSubtype10Corpse_select(
        (int16_t)p->worldX,(int16_t)p->worldY,life->inactive.count,
        EspNativeSubtype10Reservations_read,EspNativeSubtype10Reservations_occupied,&c,&sprite);
    if(result!=ESP_SUBTYPE10_CORPSE_FOUND)return result;
    ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);
    if(ordinal<0)return ESP_SUBTYPE10_CORPSE_INVALID;
    EspNativeSubtype10Reservations next=*owner;
    next.bits[(unsigned)ordinal>>3U]|=(uint8_t)(1U<<((unsigned)ordinal&7U));
    *out=next;*selected=sprite;
    return result;
}
#endif
