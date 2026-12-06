#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <string.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_state.h"
#include "esp_map_script_state.h"

extern "C" int EspNativeGameplaySave_cydTestMissionStorage(int* clean);
extern "C" int EspNativeGameplaySave_cydTestMissionReload(EspNativeGameplayPlayerState*,EspNativeGameplayMonsterDropSnapshot*,int*,uint8_t);

namespace {
struct Context { CydTestLive live; bool unsafe; };
static Context* contextOwner;
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    return CydTestLive_begin(&c.live,9U,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    const auto status=CydTestLive_poll(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    EspNativeGameplayPlayerState before{},after{};
    EspNativeGameplayMonsterDropSnapshot dropsBefore{},dropsAfter{};
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsBefore))return CYD_TEST_FAIL;
    const auto x=v->viewX,y=v->viewY;
    // Existing fixture assertions remain authoritative. Park after cleanup
    // if exact restoration cannot be proven.
    c.unsafe=true;
    if(!EspNativeGameplayPlayerResources_probeMissionStats())return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-RESOURCE PASS accepted=8 refused=4 rollbackCount=6 restored=1");
    if(!EspNativeGameplayMonsterDrop_probeMissionStats())return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-DYNAMIC PASS spawned=12 picked=11 slots=8 legacyUnknown=1 restored=1");
    v=EspPlayerView_view();
    if(!v||v->viewX!=x||v->viewY!=y||v->viewAngle!=64U||v->destAngle!=64U||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&before,&after,sizeof before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsAfter)||memcmp(&dropsBefore,&dropsAfter,sizeof dropsBefore)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return CYD_TEST_FAIL;
    c.unsafe=false;
    Serial.println("[CYDTEST] MISSION-FINAL PASS map=9 player=exact drops=exact immutable=1 queue=empty checkpoint=none");
    return CYD_TEST_PASS;
}
static Context* storageContextOwner;
uint32_t storageBefore=0U;
bool storageSeen=false,storagePassed=false;
CydTestResult storageSetup(void* p,uint8_t id){
    storageBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    storagePassed=false;
    return setup(p,id);
}
CydTestResult storageStep(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    const auto status=CydTestLive_poll(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    EspNativeGameplayPlayerState before{},after{};
    EspNativeGameplayMonsterDropSnapshot dropsBefore{},dropsAfter{};
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending||!EspNativeGameplayPlayerState_snapshot(&before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsBefore))return CYD_TEST_FAIL;
    const auto x=v->viewX,y=v->viewY;
    c.unsafe=true;
    int clean=0;
    const int ok=EspNativeGameplaySave_cydTestMissionStorage(&clean);
    v=EspPlayerView_view();
    if(!clean||!v||v->viewX!=x||v->viewY!=y||v->viewAngle!=64U||v->destAngle!=64U||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&before,&after,sizeof before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsAfter)||memcmp(&dropsBefore,&dropsAfter,sizeof dropsBefore)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return CYD_TEST_FAIL;
    c.unsafe=false;
    if(!ok)return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-STORAGE PASS map=9 slot=10 namespace=CYDTEST player=exact drops=exact immutable=1 queue=empty removed=1 userIO=0 load=section-only");
    storagePassed=true;
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    const int released=CydTestLive_release(&c.live);
    const int ok=released&&!c.unsafe;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
int storageTeardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    const int released=CydTestLive_release(&c.live);
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    // Cold first execution still uses the shared 512/1024-byte guards.
    // Once exercised, any repeated retained byte fails closed.
    const bool plateau=!storageSeen||after==storageBefore;
    Serial.printf("[MISSION-HEAP] stage=world-release pass=%u before=%lu after=%lu repeat=%u exact=%u\n",
                  (unsigned)storagePassed,(unsigned long)storageBefore,(unsigned long)after,
                  (unsigned)storageSeen,(unsigned)(after==storageBefore));
    const int ok=released&&!c.unsafe&&plateau;
    if(ok&&storagePassed)storageSeen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
struct ReloadContext {
    Context base;
    EspNativeGameplayPlayerState player;
    EspNativeGameplayMonsterDropSnapshot drops;
    int32_t x,y;
    uint32_t heapBefore;
    uint8_t phase;
    bool soundOwned;
    int soundBefore;
};
static ReloadContext* reloadContextOwner;
bool reloadSeen=false;
CydTestResult reloadSetup(void* p,uint8_t id){
    auto& c=*static_cast<ReloadContext*>(p);
    if(c.base.live.owns||id<1U||id>2U)return CYD_TEST_FAIL;
    c=ReloadContext{};
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return setup(&c.base,1U);
}
CydTestResult reloadStep(void* p,uint8_t id){
    auto& c=*static_cast<ReloadContext*>(p);
    if(id<1U||id>2U)return CYD_TEST_FAIL;
    const uint8_t version=id==1U?12U:11U;
    const auto status=c.phase==0U?CydTestLive_poll(&c.base.live):CydTestLive_pollResume(&c.base.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||v->destAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending)return CYD_TEST_FAIL;
    if(c.phase==0U){
        c.x=v->viewX;c.y=v->viewY;
        c.base.unsafe=true;
        // Match other gameplay diagnostics: no actual audio consumer.
        // Scope the real SOUND gate to the lease; no production bypass.
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();
        c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        int clean=0;
        if(!EspNativeGameplaySave_cydTestMissionReload(&c.player,&c.drops,&clean,version)||!clean)
            return CYD_TEST_FAIL;
        // The same diagnostic lease owns the replacement session. Poll
        // must service the real resumed coordinator, not reuse active=1.
        c.base.live.active=0U;
        c.phase=1U;
        return CYD_TEST_AGAIN;
    }
    EspNativeGameplayPlayerState player{};
    EspNativeGameplayMonsterDropSnapshot drops{};
    uint32_t count=0U,bsp=0U;
    if(v->viewX!=c.x||v->viewY!=c.y||
       !EspNativeGameplaySession_isActive()||
       EspNativeTransitionPresentation_isLoadingActive()||
       EspNativeAudioIntent_isSoundEnabled()||
       !EspNativeGameplayPlayerState_snapshot(&player)||memcmp(&player,&c.player,sizeof player)||
       !EspNativeGameplayMonsterDrop_snapshot(&drops)||memcmp(&drops,&c.drops,sizeof drops)||
       (EspNativeGameplayMonsterDrop_pickupCount(c.drops.sourceArenaFNV1a,&count)!=0)!=(version==12U)||count!=(version==12U?1U:0U)||
       !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp!=0U||
       !CydTestFixture_matchesResidentRuntime(&c.base.live.source))return CYD_TEST_FAIL;
    c.base.unsafe=false;
    c.phase=2U;
    Serial.printf("[CYDTEST] MISSION-RELOAD-ACTIVE PASS map=9 session=1 loading=0 picked=%s bsp=0 player=exact drops=exact pose=exact immutable=1 queue=empty freshFrame=skipped sound=off\n",version==12U?"1":"unknown");
    return CYD_TEST_PASS;
}
int reloadTeardown(void* p,uint8_t){
    auto& c=*static_cast<ReloadContext*>(p);
    // Close audio before map/PAK release even on failure. Restore runtime
    // SOUND setting exactly, without any config write.
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.base.live);
    bool soundRestored=true;
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&
            EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const bool plateau=!reloadSeen||after==c.heapBefore;
    Serial.printf("[MISSION-HEAP] stage=reload-release before=%lu after=%lu repeat=%u exact=%u\n",
                  (unsigned long)c.heapBefore,(unsigned long)after,(unsigned)reloadSeen,(unsigned)(after==c.heapBefore));
    const int ok=released&&!c.base.unsafe&&plateau&&soundRestored;
    if(ok&&c.phase==2U)reloadSeen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u\n",(unsigned)ok,(unsigned)soundRestored);
    return ok;
}

/* P2d1: seed only the visible drop. The real input/dispatch/resource
 * transaction owns consumption and all counter/player changes. */
struct PickupContext {
    Context base;
    int32_t x,y,tx,ty;
    uint32_t arena,credits,seq,heapBefore,script;
    uint16_t tile,origin,plannedTile;
    uint8_t phase,choice;
    bool soundOwned;
    int soundBefore;
};
static PickupContext* pickupContextOwner;
bool pickupSeen=false;
struct PickupMove { uint8_t action,x,y,reverse; };
constexpr PickupMove pickupMoves[]={
    {ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,80,32,1},
    {ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK,80,86,0},
    {ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT,26,32,3},
    {ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT,133,32,2}
};
CydTestResult pickupSetup(void* p,uint8_t id){
    auto& c=*static_cast<PickupContext*>(p);
    if(id!=1U||c.base.live.owns)return CYD_TEST_FAIL;
    c=PickupContext{};
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_beginPickupPair(&c.base.live,millis(),&c.plannedTile)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
bool pickupQueue(PickupContext& c,uint8_t choice){
    const auto& m=pickupMoves[choice];
    uint32_t seq=0U;
    if(!CydTestLive_queueWorldTap(&c.base.live,m.x,m.y,m.action,&seq)||
       (c.seq&&seq!=c.seq+1U))return false;
    c.seq=seq;return true;
}
CydTestResult pickupStep(void* p,uint8_t id){
    auto& c=*static_cast<PickupContext*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.base.live);
        if(status!=CYD_TEST_PASS)return status;
        const auto* v=EspPlayerView_view();
        EspNativeGameplayPlayerState player{};
        EspNativeGameplayMonsterDropSnapshot drop{};
        uint32_t count=0U,bsp=0U;
        uint16_t def=0U;int32_t parm=0;
        if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
           !EspNativeGameplayPlayerState_snapshot(&player)||player.credits>UINT32_MAX-5U||
           !EspNativeGameplayMonsterDrop_snapshot(&drop)||drop.spawnSerial||drop.nextSlot||
           !EspNativeGameplayMonsterDrop_pickupCount(drop.sourceArenaFNV1a,&count)||count||
           !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp||
           !EspEntityDefTypeCatalog_findTileIndex(3U,23U,&def)||
           !EspEntityDefTypeCatalog_getParm(def,&parm)||parm!=5)return CYD_TEST_FAIL;
        c.x=v->viewX;c.y=v->viewY;c.arena=drop.sourceArenaFNV1a;c.credits=player.credits;
        c.origin=(uint16_t)((c.y>>6)*32+(c.x>>6));
        c.script=EspMapScriptState_fingerprint();
        if(!EspMapScriptState_isReady())return CYD_TEST_FAIL;
        bool found=false;
        for(uint8_t i=0U;i<4U;++i){
            EspNativeGameplayInputState intent{};
            EspPlayerViewState before{},after{};
            EspNativeGameplayMoveResult plan{};
            intent.active=intent.pending=1U;intent.sequence=1U;intent.action=pickupMoves[i].action;
            uint8_t flags=0U;
            const auto planned=EspNativeGameplayDispatch_prepareMove(&intent,&before,&after,&plan);
            if(planned!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||plan.destTile!=c.plannedTile||
               !EspMapState_getTileFlags(plan.destTile,&flags)||
               (flags&(ESP_MAP_TILE_WALL|ESP_MAP_TILE_SECRET|ESP_MAP_TILE_ENTRANCE|ESP_MAP_TILE_EVENTS)))continue;
            c.choice=i;c.tile=plan.destTile;c.tx=after.viewX;c.ty=after.viewY;found=true;break;
        }
        if(!found){Serial.println("[CYDTEST] ASSERT FAIL check=pickup_neighbor");return CYD_TEST_FAIL;}
        EspNativeGameplayMonsterDropSpawnPlan seed{};
        seed.sourceArenaFNV1a=c.arena;seed.outcome=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN;
        seed.record.spawnOrder=1U;seed.record.tileIndex=c.tile;seed.record.defTile=def;
        seed.record.worldX=(uint16_t)c.tx;seed.record.worldY=(uint16_t)c.ty;
        seed.record.type=3U;seed.record.subtype=23U;seed.record.active=1U;
        c.base.unsafe=true;
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();
        c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        if(!EspNativeGameplayMonsterDrop_commit(&seed)||
           !EspNativeGameplayMonsterDrop_pickupCount(c.arena,&count)||count||
           !pickupQueue(c,c.choice))return CYD_TEST_FAIL;
        Serial.printf("[CYDTEST] MISSION-PICKUP-SEED PASS map=9 tile=%u serial=1 picked=0 credits=5 source=synthetic-drop seq=%lu\n",c.tile,(unsigned long)c.seq);
        c.phase=1U;return CYD_TEST_AGAIN;
    }
    const auto status=CydTestLive_service(&c.base.live);
    if(status!=CYD_TEST_PASS)return status;
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;
    const auto* v=EspPlayerView_view();
    EspNativeGameplayPlayerState player{};
    EspNativeGameplayMonsterDropSnapshot drop{};
    uint32_t count=0U,bsp=0U;
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||
       v->viewX!=(c.phase==2U?c.x:c.tx)||v->viewY!=(c.phase==2U?c.y:c.ty)||
       v->destX!=v->viewX||v->destY!=v->viewY||
       !EspNativeGameplayPlayerState_snapshot(&player)||player.credits!=c.credits+5U||
       !EspNativeGameplayMonsterDrop_snapshot(&drop)||drop.spawnSerial!=1U||
       drop.records[0].active!=1U||drop.records[0].taken!=1U||
       !EspNativeGameplayMonsterDrop_pickupCount(c.arena,&count)||count!=1U||
       !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp||
       EspMapScriptState_fingerprint()!=c.script||EspNativeAudioIntent_isSoundEnabled()||
       !CydTestFixture_matchesResidentRuntime(&c.base.live.source)){
        Serial.printf("[CYDTEST] ASSERT FAIL check=pickup_move phase=%u count=%lu bsp=%lu\n",c.phase,(unsigned long)count,(unsigned long)bsp);
        return CYD_TEST_FAIL;
    }
    Serial.printf("[CYDTEST] MISSION-PICKUP-MOVE PASS map=9 step=%u seq=%lu tile=%u picked=1 bsp=0 creditDelta=5 serial=1 taken=1 immutable=1 queue=empty script=exact sound=off\n",
                  c.phase,(unsigned long)c.seq,c.phase==2U?c.origin:c.tile);
    if(c.phase==3U){c.phase=4U;c.base.unsafe=false;return CYD_TEST_PASS;}
    if(!pickupQueue(c,c.phase==1U?pickupMoves[c.choice].reverse:c.choice))return CYD_TEST_FAIL;
    ++c.phase;return CYD_TEST_AGAIN;
}
int pickupTeardown(void* p,uint8_t){
    auto& c=*static_cast<PickupContext*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.base.live);
    bool soundRestored=true;
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&
            EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=released&&!c.base.unsafe&&(!pickupSeen||after==c.heapBefore)&&soundRestored;
    if(ok&&c.phase==4U)pickupSeen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u\n",(unsigned)ok,(unsigned)soundRestored);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, Context, contextOwner, setup, step, teardown)
extern const CydTestSuite cydTestMissionStatsSuite={
    "mission_stats",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,
    "MISSION STATS",CYD_TEST_LIVE_GAMEPLAY,NULL
};
CYD_TEST_LAZY_CALLBACKS(storageContextLazy, Context, storageContextOwner, storageSetup, storageStep, storageTeardown)
extern const CydTestSuite cydTestMissionStorageSuite={
    "mission_storage",1U,60000U,storageContextLazy_setup,storageContextLazy_step,storageContextLazy_teardown,
    "MISSION STORAGE",CYD_TEST_LIVE_GAMEPLAY,NULL
};
CYD_TEST_LAZY_CALLBACKS(reloadContextLazy, ReloadContext, reloadContextOwner, reloadSetup, reloadStep, reloadTeardown)
extern const CydTestSuite cydTestMissionReloadSuite={
    "mission_reload",2U,60000U,reloadContextLazy_setup,reloadContextLazy_step,reloadContextLazy_teardown,
    "MISSION RELOAD",CYD_TEST_LIVE_GAMEPLAY,NULL
};
CYD_TEST_LAZY_CALLBACKS(pickupContextLazy, PickupContext, pickupContextOwner, pickupSetup, pickupStep, pickupTeardown)
extern const CydTestSuite cydTestMissionPickupSuite={
    "mission_pickup",1U,60000U,pickupContextLazy_setup,pickupContextLazy_step,pickupContextLazy_teardown,
    "MISSION PICKUP",CYD_TEST_LIVE_GAMEPLAY,NULL
};
#endif
