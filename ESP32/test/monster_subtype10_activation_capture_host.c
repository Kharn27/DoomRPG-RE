/* Actual ActivationGate TU, controlled runtime and producer only. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_subtype10_world.h"
#include "esp_native_subtype10_raise_publication.h"

_Static_assert(ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX==
    ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT,"roster capacity");
static EspMapRuntimeView runtime;
static EspNativeGameplayMonsterTurnView producer;
static unsigned flushes;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void){return &producer;}
int EspNativeGameplayDestructibleTurn_flush(void){++flushes;return 1;}

#define BEGIN(c) EspNativeGameplayMonsterActivation_beginCapture(arena,c)
#define READ(c,t) EspNativeGameplayMonsterActivation_readCapture(c,t)
#define ABORT(c,t) EspNativeGameplayMonsterActivation_abortCapture(c,t)
#define OBS(s) EspNativeGameplayMonsterActivation_observeVisible(s,10U,32U)

static void exerciseJoint(unsigned count){
    const uint32_t arena=123U;
    EspNativeGameplayMonsterRecord records[100]={0};
    EspNativeGameplayMonsterPositionRecord position[100]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    EspNativeMonsterActivationCapture capture={0};
    EspNativeGameplayMonsterActivationSnapshot gateBefore,gateAfter;
    const EspNativeMonsterActivationCapture empty={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(i*2U+7U);
        records[i].defTile=(uint16_t)i;records[i].alive=1U;records[i].subtype=10U;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)((i%32U)*64U+32U);
        position[i].worldY=(uint16_t)((i/32U)*64U+32U);
    }
#define COMMIT(t) EspNativeGameplayMonsterActivation_commitCapture(&capture,t,&monsters,&positions,&origins)
    EspNativeGameplayMonsterActivation_reset();
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,&monsters,&positions,NULL));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World unknown=*bound;
    assert(BEGIN(&capture));uint32_t ticket=capture.ticket;
    if(count)assert(OBS(records[0].spriteIndex));
    const EspNativeMonsterActivationCapture unknownCapture=capture;
    assert(!COMMIT(ticket)&&!memcmp(&capture,&unknownCapture,sizeof capture));
    assert(!memcmp(bound,&unknown,sizeof unknown)&&!EspNativeGameplayMonsterActivation_count());
    assert(ABORT(&capture,ticket)&&EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    bound=EspNativeSubtype10World_view(arena);
    EspNativeSubtype10World expected=*bound;
    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(COMMIT(ticket)&&!memcmp(&capture,&empty,sizeof capture));
    assert(!memcmp(bound,&expected,sizeof expected)&&!COMMIT(ticket));

    if(count){
        /* Capture valid member then malformed suffix; world and gate untouched. */
        assert(BEGIN(&capture));ticket=capture.ticket;
        assert(OBS(records[0].spriteIndex)&&OBS(999U));
        const EspNativeMonsterActivationCapture rejected=capture;
        assert(!COMMIT(ticket)&&!memcmp(&rejected,&capture,sizeof capture));
        assert(!memcmp(bound,&expected,sizeof expected)&&!EspNativeGameplayMonsterActivation_count());
        assert(ABORT(&capture,ticket));
    }
    assert(BEGIN(&capture));ticket=capture.ticket;
    for(unsigned i=count;i>0U;--i)assert(OBS(records[i-1U].spriteIndex));
    const EspNativeMonsterActivationCapture staged=capture;
    assert(!COMMIT(ticket+1U));
    positions.sourceArenaFNV1a=arena+1U;
    assert(!COMMIT(ticket));positions.sourceArenaFNV1a=arena;
    if(count){
        records[0].alive=0U;
        assert(!COMMIT(ticket));records[0].alive=1U;
    }
    assert(!memcmp(&capture,&staged,sizeof capture)&&!memcmp(bound,&expected,sizeof expected));
    for(unsigned i=count;i>0U;--i)
        assert(EspNativeMonsterLifecycle_moveToActive(&expected.lifecycle,
            (uint16_t)(i-1U),records[i-1U].spriteIndex));
    assert(COMMIT(ticket)&&!memcmp(&capture,&empty,sizeof capture)&&!COMMIT(ticket));
    assert(!memcmp(bound,&expected,sizeof expected));
    const unsigned gateCount=count>64U?64U:count;
    assert(EspNativeGameplayMonsterActivation_count()==gateCount);
    for(unsigned i=0;i<gateCount;++i){
        uint16_t sprite=0U;
        assert(EspNativeGameplayMonsterActivation_getOrdered(i,&sprite)&&sprite==records[count-1U-i].spriteIndex);
    }
    assert(EspNativeGameplayMonsterActivation_snapshot(&gateBefore));
    assert(EspNativeGameplayMonsterActivation_restoreSnapshot(&gateBefore));
    producer.active=1U;producer.sourceArenaFNV1a=arena;
    producer.attackProbes=1U;producer.lastAttackerSpriteIndex=count?records[count-1U].spriteIndex:UINT16_MAX;
    assert(EspNativeGameplayMonsterActivation_serviceTurn());
    const EspNativeGameplayMonsterTurnView filtered=*EspNativeGameplayMonsterActivation_turnView();
    if(count){
        /* Real reactivation, already known by old gate, appends at live tail. */
        const uint16_t sprite=records[count-1U].spriteIndex;
        assert(EspNativeSubtype10World_commitLivingTransition(ESP_SUBTYPE10_LIVING_DEACTIVATE,sprite,
            &monsters,&positions,&origins)==ESP_SUBTYPE10_LIVING_COMMITTED);
        assert(EspNativeMonsterLifecycle_moveToInactive(&expected.lifecycle,(uint16_t)(count-1U),sprite));
        assert(EspNativeMonsterLifecycle_moveToActive(&expected.lifecycle,(uint16_t)(count-1U),sprite));
        assert(BEGIN(&capture));ticket=capture.ticket;
        assert(OBS(sprite)&&COMMIT(ticket));
    }
    assert(BEGIN(&capture));ticket=capture.ticket;
    for(unsigned i=count;i>0U;--i)assert(OBS(records[i-1U].spriteIndex));
    assert(COMMIT(ticket)&&!memcmp(bound,&expected,sizeof expected));
    assert(EspNativeGameplayMonsterActivation_snapshot(&gateAfter));
    assert(!memcmp(&gateBefore,&gateAfter,sizeof gateBefore));
    assert(EspNativeGameplayMonsterActivation_soundRestoreBaseline()==gateCount);
    assert(!memcmp(&filtered,EspNativeGameplayMonsterActivation_turnView(),sizeof filtered));
    assert(EspNativeSubtype10World_retire(arena));
    EspNativeGameplayMonsterActivation_reset();
#undef COMMIT
    printf("[SUBTYPE10-B5MC2B2-JOINT] PASS roster=%u gate=%u live=%u exact=1 unknown=closed provider=INVALID\n",
        count,gateCount,count);
}


/* Native generic revival: use the real singleton, activation and core
 * publication with controlled record/position/topology leaves. */
static EspNativeGameplayMonsterRecord reviveRecords[3];
static EspNativeGameplayMonsterPositionRecord revivePositions[3];
static EspNativeGameplayMonsterView reviveMonsters;
static EspNativeGameplayMonsterPositionView revivePositionView;
static EspNativeSubtype10DeathOrigins reviveOrigins;
static unsigned reviveBlocked,reviveFault,reviveCommits;
static uint16_t reviveTarget;
static EspNativeMonsterLifecycle* reviveLife;
static EspNativeSubtype10Reservations* reviveClaims;
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void){
    return &reviveMonsters;
}
EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_findMutable(uint16_t sprite){
    return sprite>=10U&&sprite<13U?&reviveRecords[sprite-10U]:NULL;
}
int EspMapSpriteTopology_getEntity(uint32_t sprite,uint8_t* type,uint8_t* subtype,
        uint16_t* link,uint16_t* order){
    if(sprite<10U||sprite>=13U)return 0;
    unsigned i=sprite-10U;
    *type=ESP_MAP_ENTITY_TYPE_ENEMY;*subtype=reviveRecords[i].subtype;
    *link=revivePositions[i].tileIndex;
    *order=0U;
    if(reviveRecords[i].alive){
        *link|=ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
        *order=1U;
    }
    return 1;
}
int EspMapSpriteTopology_prepareMonsterRaiseReinsert(uint16_t sprite,uint16_t tile,
        uint8_t hidden,EspMapSpriteTopologyMonsterReinsert* out){
    if(hidden||sprite<10U||sprite>=13U||tile!=revivePositions[sprite-10U].tileIndex)return 0;
    memset(out,0,sizeof *out);out->arenaFNV=runtime.arenaFNV1a;
    out->spriteIndex=sprite;out->tileIndex=tile;
    return 1;
}
int EspMapSpriteTopology_commitMonsterReinsert(const EspMapSpriteTopologyMonsterReinsert* r){
    if(reviveFault||r->spriteIndex!=reviveTarget)return 0;
    ++reviveCommits;return 1;
}
static int reviveTypes(void* opaque,uint16_t tile,uint32_t* types){
    (void)opaque;(void)tile;*types=reviveBlocked?UINT32_C(1)<<9U:0U;
    return 1;
}
static int reviveCore(void* opaque){
    (void)opaque;
    EspNativeSubtype10RaisePublication prepared;
    EspNativeSubtype10RaiseJournal journal={0};
    uint16_t tile=revivePositions[reviveTarget-10U].tileIndex;
    assert(EspNativeSubtype10RaisePublication_prepare(reviveLife,reviveClaims,&reviveOrigins,
        &reviveMonsters,&revivePositionView,11U,reviveTarget,tile,
        288,288,reviveTypes,NULL,&prepared)==ESP_SUBTYPE10_RAISE_READY);
    return EspNativeSubtype10RaisePublication_commitOwners(&prepared,reviveLife,
        reviveClaims,&reviveOrigins,&revivePositionView,11U,reviveTarget,tile,
        288,288,reviveTypes,NULL,&journal);
}
static int revivePublish(void* opaque,EspNativeMonsterLifecycle* life,
        EspNativeSubtype10Reservations* claims,uint16_t target){
    (void)opaque;reviveLife=life;reviveClaims=claims;reviveTarget=target;
    return EspNativeGameplayMonsterActivation_publishRevival(runtime.arenaFNV1a,target,reviveCore,NULL);
}
static void exerciseImmediateRevival(void){
    const uint32_t arena=123U;
    const uint16_t order[]={10U,11U,12U};
    memset(&runtime,0,sizeof runtime);runtime.arenaFNV1a=arena;runtime.mapSpriteCount=20U;
    memset(reviveRecords,0,sizeof reviveRecords);memset(revivePositions,0,sizeof revivePositions);
    memset(&reviveMonsters,0,sizeof reviveMonsters);memset(&revivePositionView,0,sizeof revivePositionView);
    memset(&reviveOrigins,0,sizeof reviveOrigins);
    reviveMonsters.records=reviveRecords;revivePositionView.records=revivePositions;
    reviveMonsters.count=revivePositionView.count=3U;
    reviveMonsters.sourceArenaFNV1a=revivePositionView.sourceArenaFNV1a=arena;
    revivePositionView.active=1U;
    EspNativeGameplayMonsterActivation_reset();
    for(unsigned i=0;i<3U;++i){
        reviveRecords[i].spriteIndex=revivePositions[i].spriteIndex=(uint16_t)(10U+i);
        reviveRecords[i].alive=1U;reviveRecords[i].defTile=(uint16_t)i;
        reviveRecords[i].subtype=(uint8_t)(i==1U?10U:3U);
        reviveRecords[i].param1=UINT32_C(0x14142828);
        revivePositions[i].worldX=(uint16_t)(32U+i*64U);revivePositions[i].worldY=32U;
        revivePositions[i].tileIndex=(uint16_t)i;
        assert(OBS((uint16_t)(10U+i)));
    }
    assert(EspNativeSubtype10World_beginFreshMap(arena,3U,&reviveMonsters,&revivePositionView,
        &reviveOrigins,order,3U));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    reviveRecords[0].alive=0U;reviveRecords[0].param1&=UINT32_C(0xffffff00);
    assert(EspNativeSubtype10DeathOrigin_write(&reviveOrigins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&reviveMonsters,&revivePositionView,
        &reviveOrigins,order,3U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    const EspNativeSubtype10World dead=*bound;
    EspNativeMonsterTurnRoster frozen;
    assert(EspNativeSubtype10World_captureTurnRoster(&reviveMonsters,&revivePositionView,
        &reviveOrigins,order,3U,&frozen)&&frozen.liveCount==2U);
    uint16_t target=UINT16_MAX;
#define TRY_REVIVE() EspNativeSubtype10World_tryRevive(&reviveMonsters,&revivePositionView,         &reviveOrigins,11U,288,288,reviveTypes,NULL,revivePublish,NULL,&target)
    reviveBlocked=1U;
    assert(!TRY_REVIVE()&&target==UINT16_MAX&&!memcmp(&dead,bound,sizeof dead));
    reviveBlocked=0U;reviveFault=1U;
    assert(!TRY_REVIVE()&&target==UINT16_MAX&&!reviveCommits&&!reviveRecords[0].alive);
    assert(!memcmp(&dead,bound,sizeof dead));
    uint16_t sprite;
    assert(EspNativeGameplayMonsterActivation_getOrdered(0U,&sprite)&&sprite==10U);
    reviveFault=0U;
    assert(TRY_REVIVE()&&target==10U&&reviveCommits==1U&&reviveRecords[0].alive);
    assert((reviveRecords[0].param1&255U)==40U);
    assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    const uint16_t reordered[]={11U,12U,10U};
    for(unsigned i=0;i<3U;++i)
        assert(EspNativeGameplayMonsterActivation_getOrdered(i,&sprite)&&sprite==reordered[i]);
    EspNativeMonsterTurnRoster next;
    assert(EspNativeSubtype10World_captureTurnRoster(&reviveMonsters,&revivePositionView,
        &reviveOrigins,reordered,3U,&next)&&next.liveCount==3U);
    assert(frozen.liveCount==2U);
    assert(!TRY_REVIVE()); /* no corpse, no double publication */
    /* Kill the revived actor again. SPENT is no longer an invalid history
     * state and the entitlement is never reset. */
    reviveRecords[0].alive=0U;reviveRecords[0].param1&=UINT32_C(0xffffff00);
    assert(EspNativeSubtype10DeathOrigin_write(&reviveOrigins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&reviveMonsters,&revivePositionView,
        &reviveOrigins,reordered,3U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(TRY_REVIVE()&&reviveCommits==2U);
    assert(EspNativeSubtype10World_retire(arena));
    EspNativeGameplayMonsterActivation_reset();
#undef TRY_REVIVE
    puts("PASS native immediate revival: blocked, rollback, restore HP, active tail, frozen roster, second death, second revival, drop entitlement preserved");
}

int main(void){
    exerciseImmediateRevival();
    const uint32_t arena=123U;
    runtime.arenaFNV1a=arena;runtime.mapSpriteCount=1024U;
    EspNativeMonsterActivationCapture capture={0},foreign={0};
    const EspNativeMonsterActivationCapture empty={0};
    EspNativeGameplayMonsterActivationSnapshot before,after;
    const uint16_t* prefix=NULL;uint32_t count=0U;
    EspNativeGameplayMonsterActivation_reset();
    assert(!EspNativeGameplayMonsterActivation_beginCapture(arena+1U,&capture));
    assert(!memcmp(&capture,&empty,sizeof capture));
    assert(BEGIN(&capture));uint32_t ticket=capture.ticket;
    assert(ticket&&OBS(100U)&&OBS(100U)&&OBS(2U));
    assert(READ(&capture,ticket)->count==2U);
    assert(!EspNativeGameplayMonsterActivation_count());
    assert(!BEGIN(&foreign)&&!BEGIN(&capture));
    assert(!READ(&foreign,ticket)&&!ABORT(&foreign,ticket)&&!ABORT(&capture,ticket+1U));
    assert(ABORT(&capture,ticket)&&!memcmp(&capture,&empty,sizeof capture));
    assert(!ABORT(&capture,ticket)&&!READ(&capture,ticket));
    assert(EspNativeGameplayMonsterActivation_initialOrder(arena,&prefix,&count)&&!prefix&&!count);

    /* Old owner full, restored audio baseline, actual producer/delivery and
     * selection state. Capture must not disturb any of them. */
    for(uint16_t i=0U;i<64U;++i)assert(OBS(i));
    assert(EspNativeGameplayMonsterActivation_snapshot(&before));
    assert(EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    producer.active=1U;producer.sourceArenaFNV1a=arena;
    producer.attackProbes=1U;producer.lastAttackerSpriteIndex=3U;
    assert(EspNativeGameplayMonsterActivation_serviceTurn());
    const EspNativeGameplayMonsterTurnView filtered=*EspNativeGameplayMonsterActivation_turnView();
    assert(filtered.attackProbes==1U&&flushes==1U);
    EspNativeGameplayMonsterActivation_selectOnly(3U);
    assert(BEGIN(&capture));const uint32_t fullTicket=capture.ticket;
    assert(fullTicket!=ticket&&!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(OBS(3U));
    for(uint16_t i=199U;i>=101U;--i)assert(OBS(i));
    const EspNativeMonsterActivationCapture* read=READ(&capture,fullTicket);
    assert(read&&read->count==100U&&read->sprites[0]==3U);
    for(uint16_t i=1U;i<100U;++i)assert(read->sprites[i]==200U-i);
    assert(OBS(3U)&&OBS(101U)&&READ(&capture,fullTicket)->count==100U);
    assert(EspNativeGameplayMonsterActivation_count()==64U);
    assert(EspNativeGameplayMonsterActivation_soundRestoreBaseline()==64U);
    assert(EspNativeGameplayMonsterActivation_isActive(3U)&&!EspNativeGameplayMonsterActivation_isActive(2U));
    assert(!EspNativeGameplayMonsterActivation_serviceTurn()&&flushes==1U);
    assert(!EspNativeGameplayMonsterActivation_snapshot(&after));
    assert(!EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    assert(!memcmp(&filtered,EspNativeGameplayMonsterActivation_turnView(),sizeof filtered));
    assert(!OBS(200U)&&capture.failed&&!READ(&capture,fullTicket)&&!OBS(3U));
    assert(ABORT(&capture,fullTicket));
    assert(EspNativeGameplayMonsterActivation_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
    assert(EspNativeGameplayMonsterActivation_soundRestoreBaseline()==64U);
    assert(!memcmp(&filtered,EspNativeGameplayMonsterActivation_turnView(),sizeof filtered));
    assert(EspNativeGameplayMonsterActivation_isActive(3U)&&!EspNativeGameplayMonsterActivation_isActive(2U));
    EspNativeGameplayMonsterActivation_clearSelection();

    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(OBS(5U)&&!OBS(1024U)&&!READ(&capture,ticket)&&ABORT(&capture,ticket));
    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(!EspNativeGameplayMonsterActivation_observeVisible(5U,14U,32U));
    assert(!READ(&capture,ticket)&&ABORT(&capture,ticket));
    assert(BEGIN(&capture));ticket=capture.ticket;
    runtime.arenaFNV1a=arena+1U;
    assert(!OBS(5U)&&!READ(&capture,ticket)&&ABORT(&capture,ticket));
    runtime.arenaFNV1a=arena;
    assert(EspNativeGameplayMonsterActivation_snapshot(&after)&&!memcmp(&before,&after,sizeof before));

    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(OBS(10U));EspNativeGameplayMonsterActivation_reset();
    assert(!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(BEGIN(&capture));assert(capture.ticket!=ticket);
    assert(!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(ABORT(&capture,capture.ticket));
    assert(!EspNativeGameplayMonsterActivation_count());
    puts("[SUBTYPE10-B5MC2B1-CAPTURE] PASS actualGate=yes capacity=100 oldGate=64 exactAbort=yes counters=exact reset=closed provider=INVALID");
    exerciseJoint(0U);exerciseJoint(1U);exerciseJoint(100U);
    return 0;
}
