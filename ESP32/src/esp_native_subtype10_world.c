#include "esp_native_subtype10_world.h"

/* One private owner, no duplicate resident journal or pointers.
 * Actual fresh and LOAD boundaries reference it; CYD RAM/stack cost still
 * belongs to material qualification. */
static EspNativeSubtype10World world;
static uint32_t subtype7Epoch;
static uint8_t subtype7Busy;
/* Private caller journal identity, not a second resident history owner.
 * An epoch alone does not distinguish byte-identical copied journals. */
static const EspNativeSubtype10Subtype7Journal* subtype7Journal;
/* A small integrity seal, not a second snapshot or persistent SAVE owner.
 * The caller may restore a corrupted journal in place before retrying. */
static uint32_t subtype7JournalSeal;
_Static_assert(sizeof(EspNativeMonsterLifecycle)==380U,"lifecycle budget");
_Static_assert(sizeof(EspNativeSubtype10Reservations)==24U,"reservation budget");
_Static_assert(sizeof(EspNativeSubtype10World)==404U,"world history budget");

const EspNativeSubtype10World* EspNativeSubtype10World_view(uint32_t arena){
    return arena&&world.lifecycle.drops.arena==arena?&world:NULL;
}

int EspNativeSubtype10World_tryRevive(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins, uint16_t caster,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,
    void* occupancyContext,EspNativeMonsterRevivalCommit publish,
    void* context,uint16_t* outTarget){
    if(subtype7Busy||!monsters||!publish||!outTarget||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       !world.lifecycle.orderKnown)return 0;
    EspNativeSubtype10World next=world;
    uint16_t target;
    /* The existing selector is a read-only candidate leaf. A generic
     * immediate revival does not consume the diagnostic special RNG. */
    if(EspNativeSubtype10Reservations_prepare(&world.reservations,&world.lifecycle,
        monsters,positions,origins,caster,0U,playerX,playerY,readTypes,
        occupancyContext,&next.reservations,&target)!=ESP_SUBTYPE10_CORPSE_FOUND)
        return 0;
    if(!publish(context,&next.lifecycle,&next.reservations,target))return 0;
    world=next;
    *outTarget=target;
    return 1;
}

static int beginWithPrefix(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* activeSprites,uint32_t activeCount){
    if(subtype7Busy||world.lifecycle.drops.arena||
       (source!=ESP_SUBTYPE10_WORLD_FRESH_MAP&&source!=ESP_SUBTYPE10_WORLD_LEGACY_LOAD))
        return 0;
    EspNativeSubtype10World next={0};
    const unsigned fresh=source==ESP_SUBTYPE10_WORLD_FRESH_MAP;
    if(!EspNativeMonsterLifecycle_init(&next.lifecycle,monsters,fresh))return 0;
    if(fresh){
        const EspNativeSubtype10DeathOrigins empty={0};
        /* Fresh binding may not silently discard any death provenance. */
        if(!origins||memcmp(origins,&empty,sizeof empty)||
           activeCount>monsters->count||(activeCount&&!activeSprites)||
           !EspNativeSubtype10Reservations_init(&next.reservations,&next.lifecycle,
               monsters,positions,origins,1U))return 0;
        /* The first renderer admissions can precede lazy MonsterState
         * generation. Replay only the authenticated existing owner order into
         * the staged history. Duplicates/foreign sprites reject before publish. */
        for(uint32_t i=0U;i<activeCount;++i){
            const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,activeSprites[i]);
            if(ordinal<0||!EspNativeMonsterLifecycle_moveToActive(&next.lifecycle,
                (uint16_t)ordinal,activeSprites[i]))return 0;
        }
        if(!EspNativeSubtype10Reservations_valid(&next.reservations,&next.lifecycle,
            monsters,positions,origins))return 0;
    }else if(activeCount||activeSprites)return 0;
    /* Legacy history remains UNKNOWN, reservation image stays all zero.
     * Never derive entitlement, inactive ring or death origin from LOAD HP.
     * A future versioned SAVE decoder must supply authenticated history. */
    world=next;
    return 1;
}

int EspNativeSubtype10World_begin(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    return beginWithPrefix(source,monsters,positions,origins,NULL,0U);
}

int EspNativeSubtype10World_beginFreshMap(uint32_t arena,uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* activeSprites,uint32_t activeCount){
    if(!arena||enemyCount>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||
       activeCount>enemyCount||(activeCount&&!activeSprites))return 0;
    if(enemyCount==0U){
        if(monsters||positions)return 0;
        EspNativeGameplayMonsterView empty={0};
        EspNativeGameplayMonsterPositionView emptyPositions={0};
        empty.sourceArenaFNV1a=emptyPositions.sourceArenaFNV1a=arena;
        emptyPositions.active=1U;
        return beginWithPrefix(ESP_SUBTYPE10_WORLD_FRESH_MAP,&empty,
            &emptyPositions,origins,NULL,0U);
    }
    if(!monsters||!positions||!monsters->records||!positions->records||
       monsters->sourceArenaFNV1a!=arena||positions->sourceArenaFNV1a!=arena||
       monsters->count!=enemyCount||positions->count!=enemyCount)return 0;
    return beginWithPrefix(ESP_SUBTYPE10_WORLD_FRESH_MAP,monsters,positions,
        origins,activeSprites,activeCount);
}

EspNativeSubtype10LivingResult EspNativeSubtype10World_commitLivingTransition(
    EspNativeSubtype10LivingTransition transition,uint16_t sprite,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(subtype7Busy)return ESP_SUBTYPE10_LIVING_INVALID;
    if((transition!=ESP_SUBTYPE10_LIVING_ACTIVATE&&
        transition!=ESP_SUBTYPE10_LIVING_DEACTIVATE)||
       !monsters||!EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,&world.lifecycle,
           monsters,positions,origins))return ESP_SUBTYPE10_LIVING_INVALID;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);
    if(ordinal<0||monsters->records[ordinal].alive!=1U||
       EspNativeMonsterLifecycle_raw(&world.lifecycle,(uint16_t)ordinal)!=
           ESP_NATIVE_MONSTER_FATE_LIVE)return ESP_SUBTYPE10_LIVING_INVALID;
    const int active=EspNativeMonsterLifecycle_activeIndex(
        &world.lifecycle,(uint16_t)ordinal)>=0;
    const int wantActive=transition==ESP_SUBTYPE10_LIVING_ACTIVATE;
    if(active==wantActive)return ESP_SUBTYPE10_LIVING_UNCHANGED;

    /* All cross-owner validation precedes the mutation. The strict ring
     * transfers reject before writing, and after the first write only
     * bounded infallible shifts/append remain. No second 380 B image,
     * no implicit world repair, and no fallible publication after this. */
    const int ok=wantActive
        ? EspNativeMonsterLifecycle_moveToActive(&world.lifecycle,(uint16_t)ordinal,sprite)
        : EspNativeMonsterLifecycle_moveToInactive(&world.lifecycle,(uint16_t)ordinal,sprite);
    return ok?ESP_SUBTYPE10_LIVING_COMMITTED:ESP_SUBTYPE10_LIVING_INVALID;
}

EspNativeSubtype10LivingResult EspNativeSubtype10World_commitActivationBatch(
    const uint16_t* sprites,uint32_t count,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(subtype7Busy||!monsters||!EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       count>monsters->count||(count&&!sprites)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,&world.lifecycle,
           monsters,positions,origins))return ESP_SUBTYPE10_LIVING_INVALID;
    /* Stage only ordinal order and a duplicate mask, never a world image. */
    uint8_t seen[ESP_SUBTYPE10_RESERVATION_BYTES]={0};
    uint8_t appended[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
    uint16_t added=0U;
    for(uint32_t i=0U;i<count;++i){
        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprites[i]);
        if(ordinal<0||monsters->records[ordinal].alive!=1U||
           EspNativeMonsterLifecycle_raw(&world.lifecycle,(uint16_t)ordinal)!=
               ESP_NATIVE_MONSTER_FATE_LIVE)return ESP_SUBTYPE10_LIVING_INVALID;
        const uint8_t mask=(uint8_t)(1U<<((unsigned)ordinal&7U));
        if(seen[(unsigned)ordinal>>3U]&mask)return ESP_SUBTYPE10_LIVING_INVALID;
        seen[(unsigned)ordinal>>3U]|=mask;
        if(EspNativeMonsterLifecycle_activeIndex(&world.lifecycle,(uint16_t)ordinal)<0)
            appended[added++]=(uint8_t)ordinal;
    }
    if(!added)return ESP_SUBTYPE10_LIVING_UNCHANGED;
    /* residentValid proves a unique, complete partition and active members
     * cannot appear in the inactive ring. The preflight above proves every
     * appended ordinal is a distinct living inactive member. Stable compact
     * the inactive list, then append in original observation order. Nothing
     * can reject after the first write; no producer callbacks or yield. */
    EspNativeMonsterLifecycle* life=&world.lifecycle;
    uint16_t kept=0U;
    const uint16_t oldCount=life->inactive.count;
    for(uint16_t i=0U;i<oldCount;++i){
        const uint16_t sprite=life->inactive.sprites[i];
        const unsigned ordinal=(unsigned)EspNativeMonsterLifecycle_ordinal(monsters,sprite);
        if(!(seen[ordinal>>3U]&(1U<<(ordinal&7U))))
            life->inactive.sprites[kept++]=sprite;
    }
    for(uint16_t i=kept;i<oldCount;++i)life->inactive.sprites[i]=0U;
    life->inactive.count=kept;
    for(uint16_t i=0U;i<added;++i)life->activeOrdinals[life->activeCount++]=appended[i];
    return ESP_SUBTYPE10_LIVING_COMMITTED;
}

/* Shared ordered observation bridge. The optional victim mask belongs to a
 * detached death candidate only. No ordinary observation can invent a death
 * or admit a reordered, missing, duplicate or foreign roster member. */
static int appendObservedPrefix(EspNativeMonsterLifecycle* next,
    const EspNativeGameplayMonsterView* monsters,const uint8_t* victims,
    const uint16_t* observed,uint32_t observedCount){
    if(observedCount>monsters->count||(observedCount&&!observed))return 0;
    uint8_t seen[ESP_SUBTYPE10_RESERVATION_BYTES]={0};
    const uint16_t initialActiveCount=next->activeCount;
    uint16_t liveObserved=0U;
    /* Import the real ordered gate, not a BSP rescan. Previously admitted
     * living members must be its exact prefix. A new observation after the
     * attack frame removes only its own inactive member, so it commutes
     * with ordered removals and tail insertions. */
    for(uint32_t i=0U;i<observedCount;++i){
        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,observed[i]);
        if(ordinal<0)return 0;
        uint8_t* bits=&seen[(unsigned)ordinal>>3U];
        const uint8_t mask=(uint8_t)(1U<<((unsigned)ordinal&7U));
        if(*bits&mask)return 0;
        *bits|=mask;
        if(EspNativeMonsterLifecycle_raw(next,(uint16_t)ordinal)!=
            ESP_NATIVE_MONSTER_FATE_LIVE)continue;
        if((!victims||!(victims[(unsigned)ordinal>>3U]&(1U<<((unsigned)ordinal&7U))))&&
           monsters->records[ordinal].alive!=1U)
            return 0;
        if(liveObserved<initialActiveCount){
            if(next->activeOrdinals[liveObserved]!=(uint16_t)ordinal)
                return 0;
        }else if(!EspNativeMonsterLifecycle_moveToActive(
            next,(uint16_t)ordinal,observed[i]))
            return 0;
        ++liveObserved;
    }
    if(liveObserved<initialActiveCount)
        return 0;
    return 1;
}

EspNativeSubtype10LivingResult EspNativeSubtype10World_reconcileObserved(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount){
    if(subtype7Busy||!monsters||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,&world.lifecycle,
           monsters,positions,origins))
        return ESP_SUBTYPE10_LIVING_INVALID;
    EspNativeMonsterLifecycle next=world.lifecycle;
    if(!appendObservedPrefix(&next,monsters,NULL,observed,observedCount)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,&next,
           monsters,positions,origins))
        return ESP_SUBTYPE10_LIVING_INVALID;
    if(next.activeCount==world.lifecycle.activeCount)return ESP_SUBTYPE10_LIVING_UNCHANGED;
    world.lifecycle=next;
    return ESP_SUBTYPE10_LIVING_COMMITTED;
}

int EspNativeSubtype10World_captureTurnRoster(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount,
    EspNativeMonsterTurnRoster* out){
    if(subtype7Busy||!out||!monsters||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       observedCount>monsters->count||
       !EspNativeSubtype10Reservations_valid(&world.reservations,&world.lifecycle,
           monsters,positions,origins))return 0;
    EspNativeMonsterTurnRoster next;
    if(!EspNativeMonsterTurnRoster_fromGate(&next,monsters->sourceArenaFNV1a,
        observed,observedCount))return 0;
    next.source=ESP_NATIVE_MONSTER_TURN_ROSTER_WORLD;
    next.liveCount=0U;
    memset(next.eligible,0,sizeof next.eligible);
    for(uint32_t i=0U;i<observedCount;++i){
        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,observed[i]);
        if(ordinal<0)return 0;
        if(EspNativeMonsterLifecycle_raw(&world.lifecycle,(uint16_t)ordinal)!=
            ESP_NATIVE_MONSTER_FATE_LIVE)continue;
        if(next.liveCount>=world.lifecycle.activeCount||
           world.lifecycle.activeOrdinals[next.liveCount]!=(uint16_t)ordinal)return 0;
        next.eligible[i>>3U]|=(uint8_t)(1U<<(i&7U));
        ++next.liveCount;
    }
    if(next.liveCount!=world.lifecycle.activeCount)return 0;
    *out=next;
    return 1;
}

static EspNativeMonsterDeathHistoryResult stageCommittedDeaths(
    EspNativeSubtype10World* candidate,
    const EspNativeMonsterDeathHistoryEvent* events,uint16_t eventCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount){
    if(!candidate||!monsters||
       !EspNativeMonsterLifecycle_shapeValid(&candidate->lifecycle,monsters))
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    if(!candidate->lifecycle.orderKnown)
        return ESP_MONSTER_DEATH_HISTORY_UNKNOWN;
    if(!events||!eventCount||eventCount>monsters->count||!origins||
       observedCount>monsters->count||(observedCount&&!observed)||
       !positions||positions->active!=1U||
       positions->sourceArenaFNV1a!=monsters->sourceArenaFNV1a||
       positions->count!=monsters->count||!positions->records)
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    /* The trim reader borrows the final spatial records. Authenticate each
     * position before planning; final alive/fate validation comes later. */
    for(uint32_t i=0U;i<positions->count;++i){
        const EspNativeGameplayMonsterPositionRecord* p=&positions->records[i];
        if(p->spriteIndex!=monsters->records[i].spriteIndex||
           p->worldX>=2048U||p->worldY>=2048U||
           (p->worldX&63U)!=32U||(p->worldY&63U)!=32U||
           p->tileIndex!=(p->worldY>>6U)*32U+(p->worldX>>6U))
            return ESP_MONSTER_DEATH_HISTORY_INVALID;
    }
    uint8_t victims[ESP_SUBTYPE10_RESERVATION_BYTES]={0};
    for(uint16_t i=0U;i<eventCount;++i){
        const unsigned ordinal=events[i].ordinal;
        if(ordinal>=monsters->count)return ESP_MONSTER_DEATH_HISTORY_INVALID;
        uint8_t* bits=&victims[ordinal>>3U];
        const uint8_t mask=(uint8_t)(1U<<(ordinal&7U));
        if((*bits&mask)||monsters->records[ordinal].alive||
           EspNativeMonsterLifecycle_raw(&candidate->lifecycle,(uint16_t)ordinal)!=
               ESP_NATIVE_MONSTER_FATE_LIVE||
           EspNativeSubtype10Reservations_raw(&candidate->reservations,(uint16_t)ordinal)||
           EspNativeMonsterDropOnce_raw(&candidate->lifecycle.drops,(uint16_t)ordinal)==
               ESP_NATIVE_DROP_ONCE_UNKNOWN)
            return ESP_MONSTER_DEATH_HISTORY_INVALID;
        const EspNativeSubtype10DeathOrigin origin=EspNativeSubtype10DeathOrigin_read(
            origins,(uint16_t)ordinal);
        if(origin!=ESP_SUBTYPE10_DEATH_NORMAL&&origin!=ESP_SUBTYPE10_DEATH_GIB&&
           !(origin==ESP_SUBTYPE10_DEATH_SPECIAL&&monsters->records[ordinal].subtype==8U))
            return ESP_MONSTER_DEATH_HISTORY_INVALID;
        *bits|=mask;
    }

    EspNativeMonsterLifecycle next=candidate->lifecycle;
    if(!appendObservedPrefix(&next,monsters,victims,observed,observedCount))
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    for(uint16_t i=0U;i<eventCount;++i){
        const uint16_t victim=events[i].ordinal;
        const uint16_t sprite=monsters->records[victim].spriteIndex;
        const EspNativeSubtype10DeathOrigin origin=EspNativeSubtype10DeathOrigin_read(origins,victim);
        EspNativeMonsterDropOncePlan drop;
        if(!EspNativeMonsterDropOnce_prepare(&next.drops,next.drops.arena,
           next.drops.roster,next.drops.count,victim,
           monsters->records[victim].subtype,events[i].dropByte,&drop)||
           !EspNativeMonsterDropOnce_commit(&next.drops,&drop,
           next.drops.arena,next.drops.roster,next.drops.count))
            return ESP_MONSTER_DEATH_HISTORY_INVALID;
        EspNativeMonsterLifecycle_write(&next,victim,
            origin==ESP_SUBTYPE10_DEATH_NORMAL?ESP_NATIVE_MONSTER_FATE_CORPSE:
                                               ESP_NATIVE_MONSTER_FATE_HIDDEN);
        if(origin==ESP_SUBTYPE10_DEATH_NORMAL){
            /* Apply the existing native bounded pile plan before moving a
             * dying active member into the inactive ring. The candidate
             * remains detached until the complete batch validates. */
            EspNativeSubtype10ReservationContext context={
                .owner=&candidate->reservations,.life=&next,.monsters=monsters,
                .positions=positions};
            const EspNativeGameplayMonsterPositionRecord* p=&positions->records[victim];
            EspNativeSubtype10TrimPlan trim;
            if(!EspNativeSubtype10Trim_plan((int16_t)p->worldX,(int16_t)p->worldY,
                &next.inactive,EspNativeSubtype10Reservations_read,&context,&trim))
                return ESP_MONSTER_DEATH_HISTORY_INVALID;
            for(uint16_t j=0U;j<next.inactive.count;++j){
                if(!(trim.bits[j>>3U]&(1U<<(j&7U))))continue;
                const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,next.inactive.sprites[j]);
                if(ordinal<0)return ESP_MONSTER_DEATH_HISTORY_INVALID;
                EspNativeMonsterLifecycle_write(&next,(uint16_t)ordinal,ESP_NATIVE_MONSTER_FATE_HIDDEN);
            }
        }
        if(EspNativeMonsterLifecycle_activeIndex(&next,victim)>=0&&
           !EspNativeMonsterLifecycle_moveToInactive(&next,victim,sprite))
            return ESP_MONSTER_DEATH_HISTORY_INVALID;
    }
    if(!EspNativeSubtype10Reservations_valid(&candidate->reservations,&next,
        monsters,positions,origins))
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    candidate->lifecycle=next;
    return ESP_MONSTER_DEATH_HISTORY_COMMITTED;
}

EspNativeMonsterDeathHistoryResult EspNativeSubtype10World_recordCommittedDeaths(
    const EspNativeMonsterDeathHistoryEvent* events,uint16_t eventCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount){
    if(subtype7Busy||!monsters||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a))
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    return stageCommittedDeaths(&world,events,eventCount,monsters,positions,
        origins,observed,observedCount);
}

EspNativeMonsterDeathHistoryResult EspNativeSubtype10World_recordCommittedDeath(
    uint16_t sprite,uint32_t dropRoll,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount){
    if(!monsters||!EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       subtype7Busy||!EspNativeMonsterLifecycle_shapeValid(&world.lifecycle,monsters))
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    if(!world.lifecycle.orderKnown)return ESP_MONSTER_DEATH_HISTORY_UNKNOWN;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);
    if(ordinal<0||!origins)return ESP_MONSTER_DEATH_HISTORY_INVALID;
    const EspNativeSubtype10DeathOrigin origin=EspNativeSubtype10DeathOrigin_read(origins,(uint16_t)ordinal);
    if(origin!=ESP_SUBTYPE10_DEATH_NORMAL&&origin!=ESP_SUBTYPE10_DEATH_GIB)
        return ESP_MONSTER_DEATH_HISTORY_INVALID;
    const EspNativeMonsterDeathHistoryEvent event={(uint8_t)ordinal,(uint8_t)dropRoll};
    return EspNativeSubtype10World_recordCommittedDeaths(&event,1U,monsters,
        positions,origins,observed,observedCount);
}

/* This identity guards the caller-owned journal against same-arena
 * retirement and admission/reload ABA. A single transaction may be open.
 * Neither counter nor active flag is resident monster history or SAVE data. */

/* Borrowed common-history transaction: no new resident owner, no effects.
 * The external combat journal is responsible for MonsterState, SPECIAL
 * provenance, topology and the subtype7 birth catalog. */
static int subtype7SameWorld(const EspNativeSubtype10World* a,
                             const EspNativeSubtype10World* b){
    return a&&b&&!memcmp(a,b,sizeof *a);
}

/* Seal only immutable journal fields: the open/reserved phase is changed by
 * the lifecycle itself on commit, while before/after images, arena, epoch
 * and parent must stay byte-exact. No allocation, RNG, callbacks or reads of
 * external owners. This detects accidental in-place journal corruption; it
 * is not a cryptographic authenticator for untrusted callers. */
static uint32_t subtype7JournalFingerprint(
    const EspNativeSubtype10Subtype7Journal* j){
    uint32_t hash=2166136261U;
    const uint8_t* bytes=(const uint8_t*)&j->before;
    for(size_t i=0U;i<sizeof j->before;++i)
        hash=(hash^bytes[i])*16777619U;
    bytes=(const uint8_t*)&j->after;
    for(size_t i=0U;i<sizeof j->after;++i)
        hash=(hash^bytes[i])*16777619U;
    bytes=j->stagedOrigins.bits;
    for(size_t i=0U;i<sizeof j->stagedOrigins.bits;++i)
        hash=(hash^bytes[i])*16777619U;
    const uint32_t fields[]={j->arena,j->epoch,(uint32_t)j->parent,
        (uint32_t)j->pendingFamily};
    for(size_t i=0U;i<sizeof fields/sizeof fields[0];++i){
        uint32_t value=fields[i];
        for(unsigned b=0U;b<4U;++b){
            hash=(hash^(uint8_t)value)*16777619U;
            value>>=8U;
        }
    }
    return hash;
}

static int subtype7JournalIntact(
    const EspNativeSubtype10Subtype7Journal* journal){
    return journal&&subtype7JournalFingerprint(journal)==subtype7JournalSeal;
}

/* Each changed fate must match its actual, sealed provenance. In particular
 * a HIDDEN/NORMAL image cannot replace a staged SPECIAL or GIB death. */
static int stagedDeathsValid(
    const EspNativeSubtype10World* before,
    const EspNativeSubtype10World* after,
    const EspNativeSubtype10DeathOrigins* expected,uint16_t parent,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,unsigned allowEmpty){
    if(!monsters||!positions||!origins||
       !EspNativeSubtype10Reservations_valid(&after->reservations,
           &after->lifecycle,monsters,positions,origins))return 0;
    unsigned changed=0U,first=0U;
    for(uint16_t i=0U;i<monsters->count;++i){
        const unsigned prior=EspNativeMonsterLifecycle_raw(&before->lifecycle,i);
        const unsigned fate=EspNativeMonsterLifecycle_raw(&after->lifecycle,i);
        const EspNativeSubtype10DeathOrigin origin=
            EspNativeSubtype10DeathOrigin_read(expected,i);
        if(prior==fate){
            if(origin!=ESP_SUBTYPE10_DEATH_UNKNOWN)return 0;
            continue;
        }
        /* Ordered ordinary deaths can trim an older normal corpse, or
         * a normal death staged earlier in this same mixed journal. This
         * is a visual fate transition, never a new death or drop receipt. */
        const EspNativeSubtype10DeathOrigin actualOrigin=EspNativeSubtype10DeathOrigin_read(origins,i);
        if(prior==ESP_NATIVE_MONSTER_FATE_CORPSE &&
           fate==ESP_NATIVE_MONSTER_FATE_HIDDEN &&
           origin==ESP_SUBTYPE10_DEATH_UNKNOWN && actualOrigin==ESP_SUBTYPE10_DEATH_NORMAL &&
           monsters->records[i].alive==0U) continue;
        if(prior!=ESP_NATIVE_MONSTER_FATE_LIVE||
           origin==ESP_SUBTYPE10_DEATH_UNKNOWN||
           (origin==ESP_SUBTYPE10_DEATH_NORMAL?
               (fate!=ESP_NATIVE_MONSTER_FATE_CORPSE && fate!=ESP_NATIVE_MONSTER_FATE_HIDDEN):
               fate!=ESP_NATIVE_MONSTER_FATE_HIDDEN)||
           monsters->records[i].alive!=0U||actualOrigin!=origin)return 0;
        if(origin==ESP_SUBTYPE10_DEATH_SPECIAL&&
           monsters->records[i].subtype==7U){
            if(monsters->records[i].spriteIndex==parent)first=1U;
        }else if(origin==ESP_SUBTYPE10_DEATH_SPECIAL&&
                 monsters->records[i].subtype!=8U)return 0;
        ++changed;
    }
    return (changed||allowEmpty)&&(parent==UINT16_MAX||first);
}

static int subtype7FinalValid(const EspNativeSubtype10Subtype7Journal* j,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,unsigned committed,
    unsigned allowEmpty){
    return j&&j->open&&j->reserved==committed&&committed<=1U&&
        monsters&&j->arena==monsters->sourceArenaFNV1a&&
        stagedDeathsValid(&j->before,&j->after,&j->stagedOrigins,j->parent,
            monsters,positions,origins,allowEmpty);
}

/* Open against a quiescent external owner BEFORE the first generic death.
 * Unknown checkpoint history never becomes known through this journal. */
int EspNativeSubtype10World_beginDeathJournal(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10Subtype7Journal* out){
    if(!out||!monsters||!origins||subtype7Busy||subtype7Epoch==UINT32_MAX||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       !world.lifecycle.orderKnown||
       !EspNativeSubtype10Reservations_valid(&world.reservations,
           &world.lifecycle,monsters,positions,origins))return 0;
    EspNativeSubtype10Subtype7Journal j={0};
    j.before=world;
    j.after=world;
    j.arena=monsters->sourceArenaFNV1a;
    j.parent=UINT16_MAX;
    j.epoch=subtype7Epoch+1U;
    j.open=1U;
    subtype7Epoch=j.epoch;
    subtype7Busy=1U;
    subtype7Journal=out;
    subtype7JournalSeal=subtype7JournalFingerprint(&j);
    *out=j;
    return 1;
}

int EspNativeSubtype10World_prepareSubtype7(
    uint16_t parent,uint32_t dropRoll,
    unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10Subtype7Journal* out,uint8_t* classify){
    if(!out||!classify||!monsters||!origins||
       subtype7Busy||subtype7Epoch==UINT32_MAX||
       !EspNativeSubtype10World_view(monsters->sourceArenaFNV1a)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,
           &world.lifecycle,monsters,positions,origins))return 0;
    EspNativeSubtype10Subtype7Journal j={0};
    j.before=world;
    j.after=world;
    j.arena=monsters->sourceArenaFNV1a;
    j.parent=parent;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,parent);
    if(ordinal<0||!EspNativeSubtype10DeathOrigin_write(&j.stagedOrigins,
        (uint16_t)ordinal,ESP_SUBTYPE10_DEATH_SPECIAL))return 0;
    uint8_t candidateClassify=0U;
    if(!EspNativeSubtype10Reservations_prepareSubtype7Family(
        &world.reservations,&world.lifecycle,monsters,positions,origins,
        parent,dropRoll,firstBlocked,secondBlocked,&j.after.lifecycle,&candidateClassify))
        return 0;
    j.open=1U;
    j.epoch=subtype7Epoch+1U;
    subtype7Epoch=j.epoch;
    subtype7Busy=1U;
    subtype7Journal=out;
    subtype7JournalSeal=subtype7JournalFingerprint(&j);
    *out=j;
    *classify=candidateClassify;
    return 1;
}

/* One journal can stage multiple ordered subtype7 families before the
 * outer radial commit. Previous deaths are already reflected in the
 * authoritative external views, while the resident common owner remains
 * exactly at the original before-image. */
int EspNativeSubtype10World_extendSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    uint16_t parent,uint32_t dropRoll,
    unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint8_t* classify){
    if(journal!=subtype7Journal||!journal||!journal->open||
       journal->reserved||journal->pendingFamily||!subtype7Busy||!classify||!monsters||
       journal->epoch!=subtype7Epoch||
       !subtype7JournalIntact(journal)||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->before)||
       monsters->sourceArenaFNV1a!=journal->arena||
       /* A generic NORMAL hidden death can pass reservation validity.
        * It must never authorize advancing an earlier SPECIAL birth. */
       !subtype7FinalValid(journal,monsters,positions,origins,0U,1U))return 0;
    EspNativeSubtype10World next=journal->after;
    uint8_t result;
    if(!EspNativeSubtype10World_stageSubtype7Family(&next,monsters,
        positions,origins,parent,dropRoll,firstBlocked,secondBlocked,
        &result))return 0;
    /* The only permitted history changes are produced by the pure family
     * stage. Never give the caller a mutable alias of the resident world. */
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,parent);
    if(ordinal<0||!EspNativeSubtype10DeathOrigin_write(&journal->stagedOrigins,
        (uint16_t)ordinal,ESP_SUBTYPE10_DEATH_SPECIAL))return 0;
    if(journal->parent==UINT16_MAX)journal->parent=parent;
    journal->after=next;
    subtype7JournalSeal=subtype7JournalFingerprint(journal);
    *classify=result;
    return 1;
}

/* Do not predict or duplicate spatial policy. Stage the root with no blocked
 * flags, seal a pending-placement token, and require the existing spatial
 * owner to supply the actual result before any further publication. */
int EspNativeSubtype10World_deferSubtype7Placement(
    EspNativeSubtype10Subtype7Journal* journal,uint16_t parent,uint32_t dropRoll,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint8_t* classify){
    if(parent==UINT16_MAX||
       !EspNativeSubtype10World_extendSubtype7(journal,parent,dropRoll,0U,0U,
        monsters,positions,origins,classify))return 0;
    journal->pendingFamily=(uint16_t)(parent+1U);
    subtype7JournalSeal=subtype7JournalFingerprint(journal);
    return 1;
}

int EspNativeSubtype10World_canCompleteSubtype7Placement(
    const EspNativeSubtype10Subtype7Journal* journal,uint16_t parent,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    return journal==subtype7Journal&&journal&&journal->open&&
        !journal->reserved&&subtype7Busy&&parent!=UINT16_MAX&&
        journal->pendingFamily==(uint16_t)(parent+1U)&&
        journal->epoch==subtype7Epoch&&subtype7JournalIntact(journal)&&
        EspNativeSubtype10World_view(journal->arena)&&
        subtype7SameWorld(&world,&journal->before)&&
        subtype7FinalValid(journal,monsters,positions,origins,0U,0U);
}

int EspNativeSubtype10World_completeSubtype7Placement(
    EspNativeSubtype10Subtype7Journal* journal,
    uint16_t parent,unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(firstBlocked>1U||secondBlocked>1U||
       !EspNativeSubtype10World_canCompleteSubtype7Placement(journal,parent,
            monsters,positions,origins))return 0;
    EspNativeSubtype10World next=journal->after;
    const unsigned blocked[]={firstBlocked,secondBlocked};
    for(unsigned i=0U;i<2U;++i){
        if(!blocked[i])continue;
        EspNativeMonsterLifecycle life;
        if(!EspNativeMonsterLifecycle_prepareSubtype7Blocked(&next.lifecycle,
            monsters,(uint16_t)(parent+1U+i),&life))return 0;
        next.lifecycle=life;
    }
    if(!stagedDeathsValid(&journal->before,&next,&journal->stagedOrigins,
        journal->parent,monsters,positions,origins,0U))return 0;
    journal->after=next;
    journal->pendingFamily=0U;
    subtype7JournalSeal=subtype7JournalFingerprint(journal);
    return 1;
}

/* Stage generic deaths after the caller staged the matching external
 * mutations. The resident history remains at the first before-image.
 * Validate the WHOLE candidate, including previous sealed origins, before
 * altering the caller's journal. The same path handles ordinary batches
 * before, between and after separately prepared special families. */
int EspNativeSubtype10World_extendCommittedDeaths(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeMonsterDeathHistoryEvent* events,uint16_t eventCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount){
    if(journal!=subtype7Journal||!journal||!journal->open||
       journal->reserved||journal->pendingFamily||!subtype7Busy||!monsters||
       journal->epoch!=subtype7Epoch||
       !subtype7JournalIntact(journal)||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->before)||
       monsters->sourceArenaFNV1a!=journal->arena)return 0;
    EspNativeSubtype10World next=journal->after;
    if(stageCommittedDeaths(&next,events,eventCount,monsters,positions,
        origins,observed,observedCount)!=ESP_MONSTER_DEATH_HISTORY_COMMITTED)
        return 0;
    EspNativeSubtype10DeathOrigins expected=journal->stagedOrigins;
    for(uint16_t i=0U;i<eventCount;++i){
        const uint16_t victim=events[i].ordinal;
        if(!EspNativeSubtype10DeathOrigin_write(&expected,victim,
            EspNativeSubtype10DeathOrigin_read(origins,victim)))return 0;
    }
    if(!stagedDeathsValid(&journal->before,&next,&expected,journal->parent,
        monsters,positions,origins,0U))return 0;
    journal->after=next;
    journal->stagedOrigins=expected;
    subtype7JournalSeal=subtype7JournalFingerprint(journal);
    return 1;
}

/* Borrow only a fully staged candidate: this is the authoritative
 * common-history image a subtype7 BirthBatch provider may inspect before
 * the enclosing outer owner performs its irreversible publication. */
int EspNativeSubtype10World_borrowSubtype7Candidate(
    const EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const EspNativeSubtype10World** out){
    if(!out||journal!=subtype7Journal||!journal||!journal->open||
       journal->reserved||journal->pendingFamily||!subtype7Busy||journal->epoch!=subtype7Epoch||
       !subtype7JournalIntact(journal)||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->before)||
       !subtype7FinalValid(journal,monsters,positions,origins,0U,0U))
        return 0;
    *out=&journal->after;
    return 1;
}

/* Explicit closure after an outer combat abort that never committed the
 * common owner; no opportunistic rollback of other owners. */
int EspNativeSubtype10World_abortSubtype7(
    EspNativeSubtype10Subtype7Journal* journal){
    if(journal!=subtype7Journal||!journal||!journal->open||journal->reserved||!subtype7Busy||
       !subtype7JournalIntact(journal)||
       journal->epoch!=subtype7Epoch||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->before))return 0;
    subtype7Busy=0U;
    subtype7Journal=NULL;
    subtype7JournalSeal=0U;
    memset(journal,0,sizeof *journal);
    return 1;
}

int EspNativeSubtype10World_commitSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(journal!=subtype7Journal||!journal||!journal->open||journal->reserved||journal->pendingFamily||!subtype7Busy||
       !subtype7JournalIntact(journal)||
       journal->epoch!=subtype7Epoch||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->before)||
       !subtype7FinalValid(journal,monsters,positions,origins,0U,0U))
        return 0;
    /* All fallible validation precedes the only 404 B resident write.
     * No callbacks or observer may run between validation and assignment. */
    world=journal->after;
    journal->reserved=1U; /* committed, forbids duplicate admission */
    return 1;
}

int EspNativeSubtype10World_rollbackSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(journal!=subtype7Journal||!journal||!journal->open||journal->reserved!=1U||!subtype7Busy||
       !subtype7JournalIntact(journal)||
       journal->epoch!=subtype7Epoch||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->after)||
       !monsters||!origins||!positions||
       !EspNativeSubtype10Reservations_valid(&journal->before.reservations,
            &journal->before.lifecycle,monsters,positions,origins))return 0;
    /* Refuse any interposed world publication; inverse belongs to the outer
     * transaction, which already restored the authoritative external owners. */
    world=journal->before;
    subtype7Busy=0U;
    subtype7Journal=NULL;
    subtype7JournalSeal=0U;
    memset(journal,0,sizeof *journal);
    return 1;
}

/* Explicit successful closure: the external combat and subtype7 birth
 * catalog have committed, and the renderer may now observe the new world.
 * No more rollback is possible after seal. This is serialized by caller. */
int EspNativeSubtype10World_finishSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(journal!=subtype7Journal||!journal||!journal->open||journal->reserved!=1U||!subtype7Busy||
       !subtype7JournalIntact(journal)||
       journal->epoch!=subtype7Epoch||
       !EspNativeSubtype10World_view(journal->arena)||
       !subtype7SameWorld(&world,&journal->after)||
       !EspNativeSubtype10Reservations_valid(&world.reservations,
           &world.lifecycle,monsters,positions,origins))
        return 0;
    /* Reauthenticate EVERY newly hidden parent before the final seal.
     * No additional whole journal copy on the gameplay task stack. */
    if(!subtype7FinalValid(journal,monsters,positions,origins,1U,0U))return 0;
    subtype7Busy=0U;
    subtype7Journal=NULL;
    subtype7JournalSeal=0U;
    memset(journal,0,sizeof *journal);
    return 1;
}

int EspNativeSubtype10World_retire(uint32_t arena){
    if(subtype7Busy||!EspNativeSubtype10World_view(arena))return 0;
    memset(&world,0,sizeof world);
    return 1;
}

uint32_t EspNativeSubtype10World_boundArena(void){
    return world.lifecycle.drops.arena;
}

int EspNativeSubtype10World_beginLegacyLoad(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions){
    if(!arena||enemyCount>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT)return 0;
    if(enemyCount==0U){
        if(monsters||positions)return 0;
        EspNativeGameplayMonsterView empty={0};
        empty.sourceArenaFNV1a=arena;
        return EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,
            &empty,NULL,NULL);
    }
    if(!monsters||!positions||!monsters->records||!positions->records||
       monsters->sourceArenaFNV1a!=arena||positions->sourceArenaFNV1a!=arena||
       monsters->count!=enemyCount||positions->count!=enemyCount||
       positions->active!=1U)return 0;
    for(uint32_t i=0U;i<enemyCount;++i){
        if(monsters->records[i].spriteIndex!=positions->records[i].spriteIndex)return 0;
    }
    return EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,
        monsters,positions,NULL);
}

/* Check ordered live projection, not the historical dead observations. */
int EspNativeSubtype10World_checkpointValid(const EspNativeSubtype10World* candidate,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,const uint16_t* observed,uint32_t observedCount){
    if(!candidate||!monsters||observedCount>monsters->count||
       (observedCount&&!observed)||!EspNativeSubtype10Reservations_valid(
       &candidate->reservations,&candidate->lifecycle,monsters,positions,origins))return 0;
    uint32_t live=0;
    for(uint32_t i=0;i<observedCount;++i){
        int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,observed[i]);
        if(ordinal<0)return 0;
        for(uint32_t j=0;j<i;++j)if(observed[j]==observed[i])return 0;
        if(!monsters->records[ordinal].alive)continue;
        if(live>=candidate->lifecycle.activeCount||
           candidate->lifecycle.activeOrdinals[live++]!=(uint16_t)ordinal)return 0;
    }
    for(uint16_t i=(uint16_t)monsters->count;i<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++i)
        if(EspNativeSubtype10DeathOrigin_read(origins,i)!=ESP_SUBTYPE10_DEATH_UNKNOWN)return 0;
    return live==candidate->lifecycle.activeCount;
}

int EspNativeSubtype10World_beginCheckpoint(const EspNativeSubtype10World* candidate,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,const uint16_t* observed,uint32_t observedCount){
    if(subtype7Busy||world.lifecycle.drops.arena||
       !EspNativeSubtype10World_checkpointValid(candidate,monsters,positions,origins,observed,observedCount))return 0;
    world=*candidate;
    return 1;
}
