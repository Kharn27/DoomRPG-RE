#ifndef ESP_NATIVE_SUBTYPE10_RAISE_H
#define ESP_NATIVE_SUBTYPE10_RAISE_H

#include "esp_native_subtype10_reservation.h"

/* Candidate stage2 semantics, not an installed world executor.
 * The caller authenticates the actual pending weapon18 caster/target,
 * stable views, saved link tile and complete typed occupancy. No RNG,
 * render, topology, sound, message, activation owner or SAVE writes.
 *
 * The original rechecks occupation, not the corpse bit. A previously
 * reserved NORMAL corpse trimmed in flight can be revived logically;
 * the old sprite hidden/entity gib flags survive its original masks.
 * A GIB origin, unknown history or arbitrary unreserved hidden target
 * never receives that exception. Hidden-live projection is external. */
typedef enum EspNativeSubtype10RaiseResult_e {
    ESP_SUBTYPE10_RAISE_INVALID=-1,
    ESP_SUBTYPE10_RAISE_BLOCKED=0,
    ESP_SUBTYPE10_RAISE_READY=1
} EspNativeSubtype10RaiseResult;

typedef struct EspNativeSubtype10RaiseStage_s {
    EspNativeMonsterLifecycle lifecycle;
    EspNativeSubtype10Reservations reservations;
    EspNativeSubtype10DeathOrigins origins;
    EspNativeGameplayMonsterRecord before,after;
    uint16_t linkTile;
    uint8_t retainTrimHidden;
    uint8_t reserved;
} EspNativeSubtype10RaiseStage;

/* Output is a separate caller-owned stage image, untouched on INVALID
 * or BLOCKED. BLOCKED is an original gameplay outcome, not a technical
 * failure; it must retain the existing target reservation. The enclosing
 * journal must not publish the image unless ALL other owners can commit.
 * Scope is a living active subtype10 and ordinary known death provenance.
 * No range, special RNG gate or fresh selection at resolution. */
static inline EspNativeSubtype10RaiseResult EspNativeSubtype10Raise_prepare(
    const EspNativeMonsterLifecycle* life,const EspNativeSubtype10Reservations* claims,
    const EspNativeSubtype10DeathOrigins* origins,const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,uint16_t caster,uint16_t target,
    uint16_t linkTile,int16_t playerX,int16_t playerY,
    EspNativeSubtype10TileTypes readTypes,void* context,EspNativeSubtype10RaiseStage* out){
    if(!out||!readTypes||
       !EspNativeSubtype10Corpse_validXY(playerX,playerY)||
       !EspNativeSubtype10Reservations_valid(claims,life,monsters,positions,origins))
        return ESP_SUBTYPE10_RAISE_INVALID;
    int ci=EspNativeMonsterLifecycle_ordinal(monsters,caster);
    int ti=EspNativeMonsterLifecycle_ordinal(monsters,target);
    if(ci<0||ti<0||ci==ti||monsters->records[ci].subtype!=10U||
       !monsters->records[ci].alive||
       EspNativeSubtype10Inactive_index(&life->inactive,caster)>=0||
       monsters->records[ti].alive||
       !EspNativeSubtype10Reservations_raw(claims,(uint16_t)ti)||
       EspNativeSubtype10DeathOrigin_classify(origins,(uint16_t)ti,0U)!=ESP_SUBTYPE10_DEATH_NORMAL)
        return ESP_SUBTYPE10_RAISE_INVALID;
    unsigned fate=EspNativeMonsterLifecycle_raw(life,(uint16_t)ti);
    const EspNativeGameplayMonsterRecord* m=&monsters->records[ti];
    const EspNativeGameplayMonsterPositionRecord* p=&positions->records[ti];
    if((fate!=ESP_NATIVE_MONSTER_FATE_CORPSE&&fate!=ESP_NATIVE_MONSTER_FATE_HIDDEN)||
       p->tileIndex!=linkTile||(m->param1&255U)!=0U||((m->param1>>8U)&255U)==0U||
       EspNativeSubtype10Inactive_index(&life->inactive,target)<0)
        return ESP_SUBTYPE10_RAISE_INVALID;
    EspNativeSubtype10OccupancyResult blocked=EspNativeSubtype10Occupancy_query(
        (int16_t)p->worldX,(int16_t)p->worldY,playerX,playerY,
        ESP_SUBTYPE10_CORPSE_MASK,readTypes,context);
    if(blocked==ESP_SUBTYPE10_OCCUPANCY_BLOCKED)return ESP_SUBTYPE10_RAISE_BLOCKED;
    if(blocked!=ESP_SUBTYPE10_OCCUPANCY_FREE)return ESP_SUBTYPE10_RAISE_INVALID;
    EspNativeSubtype10RaiseStage next={0};
    next.lifecycle=*life;next.reservations=*claims;next.origins=*origins;
    next.before=*m;next.after=*m;next.linkTile=linkTile;
    next.retainTrimHidden=(uint8_t)(fate==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    /* Original setters preserve both maximum bytes and every other record
     * field; do not reroll stats, alternate flag, or DROP-ONCE entitlement. */
    next.after.param1=(m->param1&UINT32_C(0xff00ff00))|
        ((m->param1>>8U)&UINT32_C(0x00ff00ff));
    next.after.alive=1U;
    if(!EspNativeMonsterLifecycle_moveToActive(&next.lifecycle,(uint16_t)ti,target))
        return ESP_SUBTYPE10_RAISE_INVALID;
    EspNativeMonsterLifecycle_write(&next.lifecycle,(uint16_t)ti,ESP_NATIVE_MONSTER_FATE_LIVE);
    next.reservations.bits[(unsigned)ti>>3U]&=(uint8_t)~(1U<<((unsigned)ti&7U));
    if(!EspNativeSubtype10DeathOrigin_write(&next.origins,(uint16_t)ti,ESP_SUBTYPE10_DEATH_UNKNOWN)||
       !EspNativeMonsterLifecycle_shapeValid(&next.lifecycle,monsters))
        return ESP_SUBTYPE10_RAISE_INVALID;
    *out=next;return ESP_SUBTYPE10_RAISE_READY;
}
#endif
