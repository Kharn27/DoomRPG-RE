#ifndef ESP_NATIVE_MONSTER_LIFECYCLE_H
#define ESP_NATIVE_MONSTER_LIFECYCLE_H

#include "esp_native_monster_drop_once.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_subtype10_corpse_trim.h"

/* Candidate caller-owned composition, NOT a resident singleton or SAVE ABI.
 * DeathOrigin remains separate provenance. Final disposition here is logical,
 * never a rendering lease or an occupancy/raise authorization. A caller must
 * bind the immutable roster, hold the external world journal, and publish
 * only after its complete transaction succeeds. Unknown old checkpoint
 * histories cannot establish an inactive ring or infer spent entitlements. */
typedef enum EspNativeMonsterDisposition_e {
    ESP_NATIVE_MONSTER_FATE_UNKNOWN=0,
    ESP_NATIVE_MONSTER_FATE_LIVE=1,
    ESP_NATIVE_MONSTER_FATE_CORPSE=2,
    ESP_NATIVE_MONSTER_FATE_HIDDEN=3
} EspNativeMonsterDisposition;

typedef struct EspNativeMonsterLifecycle_s {
    EspNativeMonsterDropOnce drops;
    EspNativeSubtype10InactiveOrder inactive;
    uint8_t fate[ESP_NATIVE_DROP_ONCE_BYTES];
    uint8_t orderKnown;
    /* Original Entity.info 0x20000, stable roster ordinal; never sprite hide. */
    uint8_t entityGib[(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT+7U)/8U];
    uint8_t activeCount;
    uint8_t reserved[2];
    /* Ordered compact roster ordinals, not first-ever visibility history.
     * Live inactive members and dead members remain in the inactive ring. */
    uint8_t activeOrdinals[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
} EspNativeMonsterLifecycle;

typedef int (*EspNativeMonsterLifecyclePosition)(void*,uint16_t,int16_t*,int16_t*);

/* FNV binds only immutable identity, not HP, position, flags or pool state.
 * Same canonical order/fields as the earlier DROP-ONCE corpus. */
static inline uint32_t EspNativeMonsterLifecycle_roster(
    const EspNativeGameplayMonsterView* view) {
    if(!view||!view->sourceArenaFNV1a||view->count>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       (view->count&&!view->records))return 0U;
    uint32_t hash=2166136261U;
    for(uint32_t i=0;i<view->count;++i){
        const EspNativeGameplayMonsterRecord* m=&view->records[i];
        if(m->spriteIndex>=ESP_SUBTYPE10_CORPSE_MAX||m->defTile>=1024U||m->subtype>=14U||
           (i&&m->spriteIndex<=view->records[i-1U].spriteIndex))return 0U;
        const uint8_t bytes[]={(uint8_t)m->spriteIndex,(uint8_t)(m->spriteIndex>>8U),
            (uint8_t)m->defTile,(uint8_t)(m->defTile>>8U),m->subtype};
        for(unsigned j=0;j<sizeof bytes;++j)hash=(hash^bytes[j])*16777619U;
    }
    return hash;
}
static inline int EspNativeMonsterLifecycle_ordinal(
    const EspNativeGameplayMonsterView* view,uint16_t sprite){
    if(!view||view->count>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       (view->count&&!view->records))return -1;
    for(uint32_t i=0;i<view->count;++i)if(view->records[i].spriteIndex==sprite)return (int)i;
    return -1;
}
static inline unsigned EspNativeMonsterLifecycle_raw(
    const EspNativeMonsterLifecycle* owner,uint16_t ordinal){
    return (owner->fate[ordinal>>2U]>>((ordinal&3U)*2U))&3U;
}
static inline unsigned EspNativeMonsterLifecycle_gibHistory(
    const EspNativeMonsterLifecycle* owner,uint16_t ordinal){
    return (owner->entityGib[ordinal>>3U]>>(ordinal&7U))&1U;
}
/* Only semantic ordinary-death/trim transitions write HIDDEN here.
 * Raising a corpse, moving, and showing/hiding a sprite never clear history. */
static inline void EspNativeMonsterLifecycle_write(
    EspNativeMonsterLifecycle* owner,uint16_t ordinal,unsigned fate){
    const unsigned shift=(ordinal&3U)*2U;
    uint8_t* p=&owner->fate[ordinal>>2U];
    *p=(uint8_t)((*p&~(3U<<shift))|(fate<<shift));
    if(fate==ESP_NATIVE_MONSTER_FATE_HIDDEN)
        owner->entityGib[ordinal>>3U]|=(uint8_t)(1U<<(ordinal&7U));
}
/* The active and inactive lists are one owned partition of the roster.
 * Insertion is always at the tail; removing the head preserves the next
 * original head. These raw transfers are only used inside a validated
 * lifecycle transition, never as independent resident publications. */
static inline int EspNativeMonsterLifecycle_activeIndex(
    const EspNativeMonsterLifecycle* owner,uint16_t ordinal){
    if(!owner||owner->activeCount>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       ordinal>=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT)return -1;
    for(uint16_t i=0;i<owner->activeCount;++i)
        if(owner->activeOrdinals[i]==ordinal)return (int)i;
    return -1;
}
static inline int EspNativeMonsterLifecycle_moveToActive(
    EspNativeMonsterLifecycle* owner,uint16_t ordinal,uint16_t sprite){
    if(ordinal>=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       owner->activeCount>=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       EspNativeMonsterLifecycle_activeIndex(owner,ordinal)>=0||
       !EspNativeSubtype10Inactive_remove(&owner->inactive,sprite))return 0;
    owner->activeOrdinals[owner->activeCount++]=(uint8_t)ordinal;
    return 1;
}
static inline int EspNativeMonsterLifecycle_moveToInactive(
    EspNativeMonsterLifecycle* owner,uint16_t ordinal,uint16_t sprite){
    const int index=EspNativeMonsterLifecycle_activeIndex(owner,ordinal);
    if(index<0||!EspNativeSubtype10Inactive_append(&owner->inactive,sprite))return 0;
    for(uint16_t i=(uint16_t)index;i+1U<owner->activeCount;++i)
        owner->activeOrdinals[i]=owner->activeOrdinals[i+1U];
    owner->activeOrdinals[--owner->activeCount]=0U;
    return 1;
}
/* Structural validation intentionally ignores current logical HP/alive: the
 * prepared image is allowed to be ahead of the external MonsterState until
 * atomic publication. Production admission must cross-check both owners. */
static inline int EspNativeMonsterLifecycle_shapeValid(
    const EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view){
    const uint32_t roster=EspNativeMonsterLifecycle_roster(view);
    if(!owner||!roster||owner->orderKnown>1U||
       owner->reserved[0]||owner->reserved[1]||
       !EspNativeMonsterDropOnce_shapeValid(&owner->drops,view->sourceArenaFNV1a,roster,(uint16_t)view->count)||
       owner->inactive.count>view->count||owner->activeCount>view->count||
       (owner->orderKnown?owner->inactive.count+owner->activeCount!=view->count:
                         owner->inactive.count||owner->activeCount))return 0;
    for(uint16_t i=0;i<ESP_SUBTYPE10_INACTIVE_MAX;++i){
        if(i<owner->inactive.count){
            const uint16_t sprite=owner->inactive.sprites[i];
            if(EspNativeMonsterLifecycle_ordinal(view,sprite)<0||
               EspNativeSubtype10Inactive_index(&owner->inactive,sprite)!=(int)i)return 0;
        }else if(owner->inactive.sprites[i])return 0;
    }
    for(uint16_t i=0;i<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++i){
        const uint16_t ordinal=owner->activeOrdinals[i];
        if(i<owner->activeCount){
            if(ordinal>=view->count||
               EspNativeMonsterLifecycle_activeIndex(owner,ordinal)!=(int)i||
               EspNativeMonsterLifecycle_raw(owner,ordinal)!=ESP_NATIVE_MONSTER_FATE_LIVE||
               EspNativeSubtype10Inactive_index(&owner->inactive,view->records[ordinal].spriteIndex)>=0)return 0;
        }else if(ordinal)return 0;
    }
    for(uint16_t i=0;i<sizeof owner->entityGib*8U;++i)
        if((i>=view->count||!owner->orderKnown)&&EspNativeMonsterLifecycle_gibHistory(owner,i))return 0;
    for(uint16_t i=0;i<ESP_NATIVE_DROP_ONCE_BYTES*4U;++i){
        unsigned fate=EspNativeMonsterLifecycle_raw(owner,i);
        if(i>=view->count){if(fate)return 0;continue;}
        unsigned entitlement=EspNativeMonsterDropOnce_raw(&owner->drops,i);
        if(!owner->orderKnown){if(fate||entitlement)return 0;continue;}
        if(!fate||!entitlement)return 0;
        if(fate==ESP_NATIVE_MONSTER_FATE_HIDDEN&&!EspNativeMonsterLifecycle_gibHistory(owner,i))return 0;
        if(fate==ESP_NATIVE_MONSTER_FATE_CORPSE&&EspNativeMonsterLifecycle_gibHistory(owner,i))return 0;
        if(fate!=ESP_NATIVE_MONSTER_FATE_LIVE&&
           EspNativeSubtype10Inactive_index(&owner->inactive,view->records[i].spriteIndex)<0)return 0;
    }
    return 1;
}
/* Pure cross-owner validation of an already acquired resident view pair.
 * Never call ensure(), read the clock, or derive history from alive/position.
 * Position identity is a sorted one-to-one roster, with valid tile centers.
 * The caller still owns arena binding and lifetime of these two views. */
static inline int EspNativeMonsterLifecycle_residentValid(
    const EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions){
    if(!EspNativeMonsterLifecycle_shapeValid(owner,monsters)||!owner->orderKnown||
       !positions||positions->active!=1U||positions->sourceArenaFNV1a!=monsters->sourceArenaFNV1a||
       positions->count!=monsters->count||(positions->count&&!positions->records))return 0;
    for(uint32_t i=0;i<monsters->count;++i){
        const EspNativeGameplayMonsterRecord* m=&monsters->records[i];
        const EspNativeGameplayMonsterPositionRecord* p=&positions->records[i];
        unsigned fate=EspNativeMonsterLifecycle_raw(owner,(uint16_t)i);
        if(m->alive>1U||(m->alive!=0U)!=(fate==ESP_NATIVE_MONSTER_FATE_LIVE)||
           p->spriteIndex!=m->spriteIndex||p->worldX>=2048U||p->worldY>=2048U||
           (p->worldX&63U)!=32U||(p->worldY&63U)!=32U||
           p->tileIndex!=(p->worldY>>6U)*32U+(p->worldX>>6U))return 0;
    }
    return 1;
}
/* provenFresh must come from the actual fresh-map boundary, not from HP,
 * absence of drops, activation count or a reconstructed checkpoint. */
static inline int EspNativeMonsterLifecycle_init(
    EspNativeMonsterLifecycle* out,const EspNativeGameplayMonsterView* view,unsigned provenFresh){
    const uint32_t roster=EspNativeMonsterLifecycle_roster(view);
    if(!out||!roster||provenFresh>1U)return 0;
    EspNativeMonsterLifecycle next={0};
    if(!EspNativeMonsterDropOnce_init(&next.drops,view->sourceArenaFNV1a,roster,
                                     (uint16_t)view->count,provenFresh))return 0;
    next.orderKnown=(uint8_t)provenFresh;
    if(provenFresh)for(uint16_t i=0;i<view->count;++i){
        if(view->records[i].alive!=1U||
           !EspNativeSubtype10Inactive_append(&next.inactive,view->records[i].spriteIndex))return 0;
        EspNativeMonsterLifecycle_write(&next,i,ESP_NATIVE_MONSTER_FATE_LIVE);
    }
    if(!EspNativeMonsterLifecycle_shapeValid(&next,view))return 0;
    *out=next;return 1;
}
static inline int EspNativeMonsterLifecycle_restore(
    EspNativeMonsterLifecycle* out,const EspNativeMonsterLifecycle* image,
    const EspNativeGameplayMonsterView* view){
    if(!out||!EspNativeMonsterLifecycle_shapeValid(image,view))return 0;
    *out=*image;return 1;
}
/* Idempotent original Game_activate on living members; no sight/turn effects.
 * A corpse requires the separate already-authorized raise transition. */
static inline int EspNativeMonsterLifecycle_activate(
    EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view,uint16_t sprite){
    if(!EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)return 0;
    int ordinal=EspNativeMonsterLifecycle_ordinal(view,sprite);
    if(ordinal<0||EspNativeMonsterLifecycle_raw(owner,(uint16_t)ordinal)!=ESP_NATIVE_MONSTER_FATE_LIVE)return 0;
    if(EspNativeMonsterLifecycle_activeIndex(owner,(uint16_t)ordinal)>=0)return 1;
    return EspNativeMonsterLifecycle_moveToActive(owner,(uint16_t)ordinal,sprite);
}
/* Live deactivation, e.g. explicit original list transition. Dead members
 * already belong to the inactive list; no duplicate insertion. */
static inline int EspNativeMonsterLifecycle_deactivate(
    EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view,uint16_t sprite){
    if(!EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)return 0;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(view,sprite);
    if(ordinal<0)return 0;
    if(EspNativeSubtype10Inactive_index(&owner->inactive,sprite)>=0)return 1;
    return EspNativeMonsterLifecycle_moveToInactive(owner,(uint16_t)ordinal,sprite);
}
typedef struct EspNativeMonsterLifecycleTrimContext_s {
    const EspNativeMonsterLifecycle* owner;
    const EspNativeGameplayMonsterView* view;
    EspNativeMonsterLifecyclePosition position;
    void* context;
} EspNativeMonsterLifecycleTrimContext;
static inline int EspNativeMonsterLifecycle_trimRead(
    void* context,uint16_t index,EspNativeSubtype10CorpseCandidate* row){
    const EspNativeMonsterLifecycleTrimContext* c=(const EspNativeMonsterLifecycleTrimContext*)context;
    if(!c||!row||index>=c->owner->inactive.count)return 0;
    uint16_t sprite=c->owner->inactive.sprites[index];
    int ordinal=EspNativeMonsterLifecycle_ordinal(c->view,sprite);
    if(ordinal<0||c->position(c->context,sprite,&row->x,&row->y)!=1)return 0;
    row->sprite=sprite;
    row->corpse=(uint8_t)(EspNativeMonsterLifecycle_raw(c->owner,(uint16_t)ordinal)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    row->reserved=0U; /* Original trim does not exempt reserved corpses. */
    return 1;
}
/* Query BEFORE death sound/trim/provenance/RNG planning. A caller supplies
 * fresh overkill evidence; a historical gib survives resurrection and SHOW.
 * No mutation and no output on rejection. */
static inline int EspNativeMonsterLifecycle_deathGib(
    const EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view,
    uint16_t sprite,unsigned freshGib,uint8_t* effective){
    if(!effective||freshGib>1U||!EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)return 0;
    int ordinal=EspNativeMonsterLifecycle_ordinal(view,sprite);
    if(ordinal<0||EspNativeMonsterLifecycle_raw(owner,(uint16_t)ordinal)!=ESP_NATIVE_MONSTER_FATE_LIVE)return 0;
    const uint8_t subtype=view->records[ordinal].subtype;
    if(subtype==7U||subtype==8U||subtype==12U||subtype==13U)return 0;
    *effective=(uint8_t)(freshGib||EspNativeMonsterLifecycle_gibHistory(owner,(uint16_t)ordinal));
    return 1;
}
/* Ordinary death ONLY, after caller has drawn exactly one drop word. Stage
 * the complete image without touching the input, pool, RNG or world. Trim
 * AFTER setting the logical corpse bit and BEFORE deactivation, including
 * an already-inactive victim in its original ordinal. classify says whether
 * the original drop classifier is entitled to run, not whether an item exists.
 * Caller must reject special deaths and commit/rollback all external owners. */
static inline int EspNativeMonsterLifecycle_prepareDeath(
    const EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view,
    uint16_t sprite,unsigned gib,uint32_t roll,EspNativeMonsterLifecyclePosition position,
    void* context,EspNativeMonsterLifecycle* out,uint8_t* classify){
    uint8_t effective;
    if(!out||out==owner||!classify||!position||
       !EspNativeMonsterLifecycle_deathGib(owner,view,sprite,gib,&effective))return 0;
    gib=effective;
    int ordinal=EspNativeMonsterLifecycle_ordinal(view,sprite);
    const uint8_t subtype=view->records[ordinal].subtype;
    int16_t x,y;
    if(position(context,sprite,&x,&y)!=1||!EspNativeSubtype10Corpse_validXY(x,y))return 0;
    EspNativeMonsterLifecycle next=*owner;
    EspNativeMonsterDropOncePlan drop;
    if(!EspNativeMonsterDropOnce_prepare(&next.drops,next.drops.arena,next.drops.roster,
         next.drops.count,(uint16_t)ordinal,subtype,roll,&drop)||
       !EspNativeMonsterDropOnce_commit(&next.drops,&drop,next.drops.arena,next.drops.roster,next.drops.count))return 0;
    EspNativeMonsterLifecycle_write(&next,(uint16_t)ordinal,
        gib?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE);
    if(!gib){
        EspNativeSubtype10TrimPlan trim;
        EspNativeMonsterLifecycleTrimContext tc={&next,view,position,context};
        if(!EspNativeSubtype10Trim_plan(x,y,&next.inactive,EspNativeMonsterLifecycle_trimRead,&tc,&trim))return 0;
        for(uint16_t i=0;i<next.inactive.count;++i)if(trim.bits[i>>3]&(1U<<(i&7U))){
            int trimmed=EspNativeMonsterLifecycle_ordinal(view,next.inactive.sprites[i]);
            if(trimmed<0)return 0;
            EspNativeMonsterLifecycle_write(&next,(uint16_t)trimmed,ESP_NATIVE_MONSTER_FATE_HIDDEN);
        }
    }
    if(EspNativeSubtype10Inactive_index(&next.inactive,sprite)<0&&
       !EspNativeMonsterLifecycle_moveToInactive(&next,(uint16_t)ordinal,sprite))return 0;
    if(!EspNativeMonsterLifecycle_shapeValid(&next,view))return 0;
    *out=next;*classify=drop.classify;return 1;
}
/* Special first death of subtype7: a parent leaves the live partition but
 * does not become an ordinary resurrectable corpse. The two authored child
 * records are handled by the existing subtype7 birth owner and staged spatial
 * journal, never by allocation or reconstruction here.
 *
 * The enclosing combat transaction has already drawn the original drop word,
 * staged the original drop and death provenance, and must publish these
 * lifecycle bytes with MonsterState, topology, activation and the grouped
 * birth catalog. This pure candidate does no owner write, RNG or rendering.
 * On refusal, every output remains untouched. */
static inline int EspNativeMonsterLifecycle_prepareSubtype7Death(
    const EspNativeMonsterLifecycle* owner,
    const EspNativeGameplayMonsterView* view,
    uint16_t parentSprite,uint32_t dropRoll,
    EspNativeMonsterLifecycle* out,uint8_t* classify){
    if(!out||out==owner||!classify||
       !EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)
        return 0;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(view,parentSprite);
    if(ordinal<0||view->records[ordinal].subtype!=7U||
       view->records[ordinal].alive!=1U||
       EspNativeMonsterLifecycle_raw(owner,(uint16_t)ordinal)!=
           ESP_NATIVE_MONSTER_FATE_LIVE)
        return 0;
    EspNativeMonsterLifecycle next=*owner;
    EspNativeMonsterDropOncePlan drop;
    if(!EspNativeMonsterDropOnce_prepare(&next.drops,next.drops.arena,
           next.drops.roster,next.drops.count,(uint16_t)ordinal,7U,
           dropRoll,&drop)||
       !EspNativeMonsterDropOnce_commit(&next.drops,&drop,
           next.drops.arena,next.drops.roster,next.drops.count))
        return 0;
    /* SPECIAL is non-resurrectable and unlinked. It stays in the original
     * inactive ring; a parent first seen by the renderer is active instead. */
    /* Keep a hidden parent in the inactive list. When it was active,
     * move it first, while its disposition is still LIVE: shapeValid
     * only permits live members in the active ring. */
    if(EspNativeSubtype10Inactive_index(&next.inactive,parentSprite)<0 &&
       !EspNativeMonsterLifecycle_moveToInactive(
           &next,(uint16_t)ordinal,parentSprite))
        return 0;
    EspNativeMonsterLifecycle_write(&next,(uint16_t)ordinal,
                                    ESP_NATIVE_MONSTER_FATE_HIDDEN);
    if(!EspNativeMonsterLifecycle_shapeValid(&next,view))return 0;
    *out=next;
    *classify=drop.classify;
    return 1;
}

/* Authored subtype7 children blocked on FIRST birth remain alive and
 * unreserved, in the inactive ring, with DROP_AVAILABLE. Their original
 * entity.info gib bit is historical presentation, NOT logical death. This
 * staged update never inserts, activates or changes entitlements. Caller
 * must prove pair membership/blocked birth and current zero reservation via
 * its already-owned subtype7 catalog and reservation image, before invoking.
 * A born or dead child is never eligible for this transition. */
static inline int EspNativeMonsterLifecycle_prepareSubtype7Blocked(
    const EspNativeMonsterLifecycle* owner,
    const EspNativeGameplayMonsterView* view,
    uint16_t childSprite,
    EspNativeMonsterLifecycle* out){
    if(!out||out==owner||
       !EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)
        return 0;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(view,childSprite);
    if(ordinal<0||view->records[ordinal].subtype!=4U||
       view->records[ordinal].alive!=1U||
       EspNativeMonsterLifecycle_raw(owner,(uint16_t)ordinal)!=
           ESP_NATIVE_MONSTER_FATE_LIVE||
       EspNativeMonsterLifecycle_activeIndex(owner,(uint16_t)ordinal)>=0||
       EspNativeSubtype10Inactive_index(&owner->inactive,childSprite)<0||
       EspNativeMonsterDropOnce_raw(&owner->drops,(uint16_t)ordinal)!=
           ESP_NATIVE_DROP_ONCE_AVAILABLE||
       EspNativeMonsterLifecycle_gibHistory(owner,(uint16_t)ordinal))
        return 0;
    EspNativeMonsterLifecycle next=*owner;
    next.entityGib[(unsigned)ordinal>>3U]|=
        (uint8_t)(1U<<((unsigned)ordinal&7U));
    if(!EspNativeMonsterLifecycle_shapeValid(&next,view))return 0;
    *out=next;
    return 1;
}

/* Execute a special death as a candidate pair, not a resident journal.
 * The native subtype7 pair catalog must independently authenticate the
 * authored parent and both existing child records. The external combat
 * coordinator must still prove that no child is reserved and must close
 * the complete rollback of topology, MonsterState and producer state.
 * This function only stages common lifecycle history. A blocked child is
 * LIVE (not a corpse), inactive, DROP_AVAILABLE and has the historic
 * entity-gib bit; a successfully born child is unchanged here, awaiting
 * its separate spatial publication. No activation is synthesized. */
static inline int EspNativeMonsterLifecycle_prepareSubtype7Family(
    const EspNativeMonsterLifecycle* owner,
    const EspNativeGameplayMonsterView* view,
    uint16_t parentSprite,uint32_t dropRoll,
    unsigned firstBlocked,unsigned secondBlocked,
    EspNativeMonsterLifecycle* out,uint8_t* classify){
    if(!out||out==owner||!classify||firstBlocked>1U||secondBlocked>1U||
       parentSprite>UINT16_MAX-2U||
       !EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)
        return 0;
    const int pi=EspNativeMonsterLifecycle_ordinal(view,parentSprite);
    const int c1=EspNativeMonsterLifecycle_ordinal(view,(uint16_t)(parentSprite+1U));
    const int c2=EspNativeMonsterLifecycle_ordinal(view,(uint16_t)(parentSprite+2U));
    if(pi<0||c1<0||c2<0||view->records[pi].subtype!=7U||
       view->records[c1].subtype!=4U||view->records[c2].subtype!=4U||
       view->records[pi].defTile<9U||
       view->records[c1].defTile!=(uint16_t)(view->records[pi].defTile-9U)||
       view->records[c2].defTile!=(uint16_t)(view->records[pi].defTile-9U)||
       view->records[c1].alive!=1U||view->records[c2].alive!=1U||
       EspNativeMonsterLifecycle_raw(owner,(uint16_t)c1)!=ESP_NATIVE_MONSTER_FATE_LIVE||
       EspNativeMonsterLifecycle_raw(owner,(uint16_t)c2)!=ESP_NATIVE_MONSTER_FATE_LIVE||
       EspNativeMonsterLifecycle_activeIndex(owner,(uint16_t)c1)>=0||
       EspNativeMonsterLifecycle_activeIndex(owner,(uint16_t)c2)>=0||
       EspNativeSubtype10Inactive_index(&owner->inactive,(uint16_t)(parentSprite+1U))<0||
       EspNativeSubtype10Inactive_index(&owner->inactive,(uint16_t)(parentSprite+2U))<0||
       EspNativeMonsterDropOnce_raw(&owner->drops,(uint16_t)c1)!=ESP_NATIVE_DROP_ONCE_AVAILABLE||
       EspNativeMonsterDropOnce_raw(&owner->drops,(uint16_t)c2)!=ESP_NATIVE_DROP_ONCE_AVAILABLE||
       EspNativeMonsterLifecycle_gibHistory(owner,(uint16_t)c1)||
       EspNativeMonsterLifecycle_gibHistory(owner,(uint16_t)c2))
        return 0;
    EspNativeMonsterLifecycle next;
    uint8_t doClassify;
    if(!EspNativeMonsterLifecycle_prepareSubtype7Death(owner,view,
        parentSprite,dropRoll,&next,&doClassify))return 0;
    if(firstBlocked){
        next.entityGib[(unsigned)c1>>3U]|=
            (uint8_t)(1U<<((unsigned)c1&7U));
    }
    if(secondBlocked){
        next.entityGib[(unsigned)c2>>3U]|=
            (uint8_t)(1U<<((unsigned)c2&7U));
    }
    if(!EspNativeMonsterLifecycle_shapeValid(&next,view))return 0;
    *out=next;
    *classify=doClassify;
    return 1;
}

/* Controlled semantic transition AFTER external authorization; NOT an
 * occupancy/reservation/HP/weapon18 implementation. Preserve DROP-ONCE. */
static inline int EspNativeMonsterLifecycle_afterAuthorizedRaise(
    EspNativeMonsterLifecycle* owner,const EspNativeGameplayMonsterView* view,uint16_t sprite){
    if(!EspNativeMonsterLifecycle_shapeValid(owner,view)||!owner->orderKnown)return 0;
    int ordinal=EspNativeMonsterLifecycle_ordinal(view,sprite);
    if(ordinal<0||EspNativeMonsterLifecycle_raw(owner,(uint16_t)ordinal)!=ESP_NATIVE_MONSTER_FATE_CORPSE||
       !EspNativeMonsterLifecycle_moveToActive(owner,(uint16_t)ordinal,sprite))return 0;
    EspNativeMonsterLifecycle_write(owner,(uint16_t)ordinal,ESP_NATIVE_MONSTER_FATE_LIVE);
    return 1;
}

#endif
