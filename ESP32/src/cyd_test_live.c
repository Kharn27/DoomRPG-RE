#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "esp_native_root_state.h"
#include "Render.h"
#include "engine_metrics.h"
#include "cyd_test_live.h"
#include "esp_asset_pack.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_legacy_asset_source.h"
#include "esp_legacy_prerender_startup.h"
#include "esp_render_startup_bridge.h"
#include "esp_legacy_config_mappings_startup.h"
#include "native_main_menu_start_action.h"
#include "esp_map_catalog.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_font_sd.h"
#include "esp_native_graphics_catalog.h"
#include "esp_native_first_frame.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_audio_intent.h"
#include "esp_player_spawn_state.h"
#include "esp_player_view_state.h"
#include "esp_player_fresh_map_state.h"
#include "esp_player_initial_tile.h"
#include "esp_player_orientation_state.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_facing_state.h"
#include "esp_hud_refresh_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "native_wall_lru_cache.h"
#include "native_sprite_lru_cache.h"
#include "platform_touch_events.h"
#include "platform_video_c_bridge.h"
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <stdio.h>
#include <string.h>

extern DoomRPG_t* doomRpg;
static CydTestLive* lease;
static uint8_t rootReady;
static uint8_t bootAttempted;
static int rootValid(void){
    const EspNativeRootOwners_t* root=EspNativeRootOwners_live();
    const Render_t* r=root->render;
    return doomRpg&&root->doomCanvas&&root->menuSystem&&r&&
        !r->shapeData&&!r->mediaTexels&&!r->mediaTexelOffsets&&
        !r->mediaBitShapeOffsets&&!r->mediaTexturesIds&&!r->mediaSpriteIds&&
        r->framebuffer==Esp32PlatformVideo_framebuffer();
}
static int worldIdle(void){
    return CydTestFixture_idle()&&EspMapResidentLifecycle_isEmpty()&&
        !EspEntityDefTypeCatalog_isReady()&&!EspNativeGameplaySession_canService()&&
        !EspNativeGameplaySession_isActive()&&!EspNativeGameplaySession_hasFailed()&&
        !EspNativeResidentGameplay_isActive()&&!EspNativeResidentGameplay_ownsWorldPresent()&&
        !EspNativeGraphicsCatalog_isReady()&&!EspNativeFirstFrame_isReady()&&
        !EspNativeGameplayHud_isReady()&&!EspNativeWallCache_isActive()&&
        !EspNativeSpriteCache_isActive()&&!EspPlayerView_isReady()&&
        !EspNativeGameplayDispatch_isReady()&&!EspNativeGameplayPresentGate_isArmed()&&
        !EspNativeTransitionPresentation_isLoadingActive()&&
        EspNativeGameplayWeapon_cydTestIdle()&&EspNativeFontSd_cydTestIdle();
}
int CydTestLive_unbootedIdle(void){
    return !bootAttempted&&!rootReady&&!lease&&!doomRpg&&worldIdle();
}
int CydTestLive_idle(void){
    return rootReady&&!lease&&rootValid()&&worldIdle();
}
int CydTestLive_boot(void){
    CydTestFixture source={0};
    DoomRpgCoreInitReport core={0};
    DoomRpgLayoutReport layout={0};
    uint32_t entries=0;
    uint32_t before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if(bootAttempted)return CydTestLive_idle();
    bootAttempted=1;
    // Consume the production one-shot MAPFLASH adoption through the common
    // read-only SD fixture before any process startup asset lease.
    if(doomRpg||!worldIdle()||!CydTestFixture_inventory(&source,9U)||
       !EspLegacyAssetSource_validate(&entries)||entries!=source.pakEntries||
       !DoomRPG_initEngineCore(&core)||!DoomRPG_startEngineLayout(doomRpg,&layout)||
       !EspLegacyPrerenderStartup_start(doomRpg,1)||
       !EspRenderStartupBridge_start(doomRpg,1)||
       !EspLegacyConfigMappingsStartup_start(doomRpg,1)||
       !DoomRPG_esp32ReleaseMainMenuMemory(doomRpg)||!rootValid()){
        printf("[CYDTEST] ASSERT FAIL check=live_root_boot\n");
        return 0;
    }
    EspNativeFontSd_suspend();
    if(!worldIdle())return 0;
    // Process owners deliberately survive cases: the core is one-shot in
    // production. Their heap is charged before the runner's baseline.
    PlatformInput_setTapCallback(NULL);
    rootReady=1;
    printf("[CYDTEST] LIVE-ROOT PASS lifetime=boot heapBefore=%lu heapAfter=%lu entries=%lu world=empty checkpoint=none\n",
        (unsigned long)before,(unsigned long)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned long)entries);
    return 1;
}
void CydTestLive_resetSpawnOwners(void){
    EspPlayerView_reset();
    EspHudRefresh_reset();
    EspPlayerFreshMap_reset();
    EspPlayerInitialTile_reset();
    EspPlayerOrientation_reset();
    EspPlayerFinishRotationTile_reset();
    EspPlayerFacing_reset();
    EspHudPostLoadClear_reset();
    EspNativeGameplayDispatch_reset();
}
int CydTestLive_spawnOwnersIdle(void){
    return !EspPlayerView_isReady()&&!EspHudRefresh_isReady()&&
        !EspPlayerFreshMap_isReady()&&!EspPlayerInitialTile_isReady()&&
        !EspPlayerOrientation_isReady()&&!EspPlayerFinishRotationTile_isReady()&&
        !EspPlayerFacing_isReady()&&!EspHudPostLoadClear_isReady()&&
        !EspNativeGameplayDispatch_isReady();
}
// Same real fresh-map owner chain for the Classic live adapter and the
// rootless HD composition test. Neither consumes obligations directly.
int CydTestLive_settleEntry(uint8_t map,uint32_t nowMs){
    uint8_t opcode=0,offset=0;
    const EspPlayerViewState* v=EspPlayerView_view();
    if(!v||v->targetMapId!=map||
       EspHudRefresh_routePostSpawn()!=ESP_HUD_REFRESH_OK||
       EspPlayerFreshMap_route(nowMs,0U)!=ESP_PLAYER_FRESH_MAP_OK){
        printf("[CYDTEST] ASSERT FAIL check=live_resident_spawn map=%u\n",map);
        return 0;
    }
    if(EspPlayerInitialTile_route(0U,0U,&opcode,&offset)!=ESP_PLAYER_INITIAL_TILE_OK||
       EspPlayerOrientation_route()!=ESP_PLAYER_ORIENTATION_OK||
       EspPlayerFinishRotationTile_route(0U,0U,&opcode,&offset)!=ESP_PLAYER_FINISH_ROTATION_TILE_OK||
       EspPlayerFacing_route()!=ESP_PLAYER_FACING_OK||
       EspHudPostLoadClear_route()!=ESP_HUD_POST_LOAD_CLEAR_OK||
       EspNativeGameplayDispatch_adoptView()!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK){
        printf("[CYDTEST] ASSERT FAIL check=live_entry map=%u opcode=%u offset=%u\n",map,opcode,offset);
        return 0;
    }
    return 1;
}
int CydTestLive_begin(CydTestLive* c,uint8_t map,uint32_t nowMs){
    EspMapResidentSnapshot resident={0};
    EspPlayerSpawnState spawn={0};
    const EspNativeGameplaySessionConfig config={30,30,0,20,8,2,1,1};
    const CydTestMapWitness* w=CydTestFixture_witness(map);
    if(!c||c->owns||!CydTestLive_idle()||!w||map==11U||map==13U)return 0;
    if(!CydTestFixture_inventory(&c->source,map)||!CydTestLive_idle())return 0;
    if(heap_caps_get_free_size(MALLOC_CAP_8BIT)<w->arena+65536U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<w->arena+8192U)return 0;
    lease=c;
    c->owns=1;
    c->active=0;
    // Reset player and intent owners but not the process RNG identity.
    EspNativeAudioIntent_reset();
    EspNativeGameplayPlayerState_resetFresh();
    if(EspMapResidentLifecycle_loadFromEmpty(EspMapCatalog_nameForId(map),
        &c->source.inventory,&resident)!=ESP_MAP_RESIDENT_OK||
       !CydTestFixture_matchesRuntime(&c->source)||
       !EspEntityDefTypeCatalog_isReady()||
       resident.runtimeFNV1a!=w->fnv||
       EspPlayerSpawn_prepareInitial(map,&c->source.inventory,0U,0U,&spawn)!=ESP_PLAYER_SPAWN_OK||
       spawn.tileIndex!=w->spawn||spawn.angle!=w->angle||spawn.overrideUsed||
       EspPlayerView_applySpawn(&spawn)!=ESP_PLAYER_VIEW_APPLY_OK){
        printf("[CYDTEST] ASSERT FAIL check=live_resident_spawn map=%u\n",map);
        return 0;
    }
    if(!CydTestLive_settleEntry(map,nowMs)||
       !EspNativeGameplaySession_configure(&config)){
        printf("[CYDTEST] ASSERT FAIL check=live_session_config map=%u\n",map);
        return 0;
    }
    printf("[CYDTEST] LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=header entry=real checkpoint=none\n",
        map,spawn.tileIndex,spawn.angle,(unsigned long)w->fnv);
    return 1;
}
CydTestResult CydTestLive_service(CydTestLive* c){
    if(!c||lease!=c||!c->owns||!rootValid()||
       EspNativeGameplaySession_hasFailed()||!EspNativeGameplaySession_canService())
        return CYD_TEST_FAIL;
    EspNativeGameplaySessionCoordinator_service(doomRpg);
    if(EspNativeGameplaySession_hasFailed())return CYD_TEST_FAIL;
    return (EspNativeGameplaySession_isActive()||EspNativeGameplaySession_isHDPrimed())?
        CYD_TEST_PASS:CYD_TEST_AGAIN;
}
int CydTestLive_queueWorldTap(CydTestLive* c,int x,int y,uint8_t expected,uint32_t* sequence){
    EspNativeGameplayTouchHit hit={0};
    if(sequence)*sequence=0;
    if(!sequence||!c||lease!=c||!c->owns||!c->active||
       !EspNativeGameplaySession_isActive()||!EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||EspAssetPack_isOpen()||
       EspNativeGameplayInput_peek()->pending||
       EspNativeGameplayInput_classify(x,y,&hit)!=ESP_NATIVE_GAMEPLAY_INPUT_OK||
       hit.action!=expected||
       EspNativeGameplayInput_route(&hit,x,y)!=ESP_NATIVE_GAMEPLAY_INPUT_OK)return 0;
    *sequence=EspNativeGameplayInput_peek()->sequence;
    return *sequence!=0;
}
/* Narrow modal adapter: only the real Automap close action is admitted.
 * Do not weaken the world-only queue or expose a general modal bypass. */
int CydTestLive_queueAutomapClose(CydTestLive* c,uint32_t* sequence){
    EspNativeGameplayTouchHit hit={0};
    if(sequence)*sequence=0;
    if(!sequence||!c||lease!=c||!c->owns||!c->active||
       !EspNativeGameplaySession_isActive()||
       !EspNativeResidentGameplay_isAutomapActive()||
       EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||EspAssetPack_isOpen()||
       EspNativeGameplayInput_peek()->pending||
       EspNativeGameplayInput_classify(144,10,&hit)!=ESP_NATIVE_GAMEPLAY_INPUT_OK||
       hit.action!=ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP||
       EspNativeGameplayInput_route(&hit,144,10)!=ESP_NATIVE_GAMEPLAY_INPUT_OK)return 0;
    *sequence=EspNativeGameplayInput_peek()->sequence;
    return *sequence!=0;
}
CydTestResult CydTestLive_poll(CydTestLive* c){
    if(!c||lease!=c||!c->owns||!rootValid()||
       EspNativeGameplaySession_hasFailed()||!EspNativeGameplaySession_canService())
        return CYD_TEST_FAIL;
    if(!c->active){
        const CydTestResult status=CydTestLive_service(c);
        if(status!=CYD_TEST_PASS)return status;
        c->active=1;
    }
    // No physical input poll or audio service is run in this fixture.
    // The test adapter owns actions; the user cannot alter the case.
    PlatformInput_setTapCallback(NULL);
    if(!EspNativeResidentGameplay_isActive()||!EspNativeGameplayHud_isReady()||
       !EspNativeFirstFrame_isReady()||!EspNativeGameplayDispatch_isReady()||
       !EspNativeGraphicsCatalog_isReady()||!EspAssetPack_isResident()||
       EspAssetPack_isOpen()||!CydTestFixture_matchesResidentRuntime(&c->source)||
       !rootValid())return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
int CydTestLive_release(CydTestLive* c){
    if(!c)return 0;
    if(lease!=c)return !c->owns&&CydTestLive_idle();
    PlatformInput_setTapCallback(NULL);
    EspAssetPack_mapFlashSetProgressCallback(NULL);
    EspNativeTransitionPresentation_reset();
    EspNativeGameplayPresentGate_cancel();
    EspNativeGameplaySessionCoordinator_reset();
    EspMapResidentLifecycle_resetAll();
    CydTestLive_resetSpawnOwners();
    EspNativeGameplaySave_clearTransitionRoute();
    EspNativeGameplayPlayerState_resetFresh();
    EspNativeAudioIntent_reset();
    if(EspMapResidentLifecycle_isEmpty())EspEntityDefTypeCatalog_cydTestRelease();
    // Exactly the production menu-exit compatibility release, but do not
    // enter the game menu or start its audio. Preserve process root identity.
    const uint32_t before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int weaponClean=EspNativeGameplayWeapon_cydTestRelease();
    const uint32_t afterWeapon=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    EspNativeFontSd_suspend();
    const uint32_t afterFont=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int fontClean=EspNativeFontSd_cydTestIdle();
    printf("[CYDTEST] LIVE-RECLAIM map=%u weaponIdle=%u fontIdle=%u heapBefore=%lu afterWeapon=%lu afterFont=%lu\n",
        c->source.mapId,(unsigned)weaponClean,(unsigned)fontClean,
        (unsigned long)before,(unsigned long)afterWeapon,(unsigned long)afterFont);
    if(!weaponClean||!fontClean||
       !DoomRPG_esp32ReleaseMainMenuMemory(doomRpg)||!rootValid()||!worldIdle())return 0;
    c->owns=0;
    c->active=0;
    lease=NULL;
    return CydTestLive_idle();
}
static CydTestLive suiteContext;
static const uint8_t maps[]={9U,1U};
static CydTestResult setup(void* p,uint8_t id){
    if(!id||id>sizeof(maps))return CYD_TEST_FAIL;
    return CydTestLive_begin((CydTestLive*)p,maps[id-1U],
        (uint32_t)(esp_timer_get_time()/1000LL))?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static uint32_t framebufferFNV(void){
    const uint8_t* bytes=(const uint8_t*)Esp32PlatformVideo_framebuffer();
    const size_t count=Esp32PlatformVideo_framebufferSizeBytes();
    uint32_t fnv=2166136261U;
    if(!bytes||!count)return 0;
    for(size_t i=0;i<count;++i)fnv=(fnv^bytes[i])*16777619U;
    return fnv;
}
static CydTestResult step(void* p,uint8_t id){
    CydTestLive* c=(CydTestLive*)p;
    const CydTestResult status=CydTestLive_poll(c);
    if(status!=CYD_TEST_PASS)return status;
    const EspPlayerViewState* v=EspPlayerView_view();
    const CydTestMapWitness* w=CydTestFixture_witness(maps[id-1U]);
    EspNativeGameplayPlayerState before={0},after={0},expected={0};
    const uint32_t frame=framebufferFNV();
    if(!v||!w||!frame||v->targetMapId!=maps[id-1U]||
       v->viewX!=(int32_t)((w->spawn%32U)*64U+32U)||
       v->viewY!=(int32_t)((w->spawn/32U)*64U+32U)||
       v->viewAngle!=w->angle||v->destAngle!=v->viewAngle||
       !EspNativeGameplayPlayerState_snapshot(&before)||before.credits>UINT32_MAX-7U)
        return CYD_TEST_FAIL;
    expected=before;
    expected.credits+=7U;
    if(!EspNativeGameplayPlayerState_addCredits(7U)||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&expected,sizeof(after))||
       !EspNativeGameplayPlayerState_restore(&before)||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&before,sizeof(after))||
       framebufferFNV()!=frame)return CYD_TEST_FAIL;
    printf("[CYDTEST] LIVE-ACTIVE PASS map=%u session=1 hud=1 resident=1 frameFNV=%08lx playerRollback=1 audio=not-serviced checkpoint=none\n",
        maps[id-1U],(unsigned long)frame);
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    const int ok=CydTestLive_release((CydTestLive*)p);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=sizeof(maps)?maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
const CydTestSuite cydTestLiveSuite={
    "live_session",sizeof(maps),60000U,setup,step,teardown,
    "LIVE SESSION",CYD_TEST_LIVE_GAMEPLAY,&suiteContext
};
/* Separate public action witness: use the real input queue and the same
 * composed service, not a direct dispatch commit or synthetic pose. */
typedef struct {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    int32_t x,y;
    uint32_t seq,frame;
    uint8_t phase;
} TurnCase;
static TurnCase turnContext;
static CydTestResult turnSetup(void* p,uint8_t id){
    TurnCase* t=(TurnCase*)p;
    if(id!=1U||t->live.owns)return CYD_TEST_FAIL;
    t->phase=0;
    return setup(&t->live,1U);
}
static CydTestResult turnStep(void* p,uint8_t id){
    TurnCase* t=(TurnCase*)p;
    if(id!=1U)return CYD_TEST_FAIL;
    if(t->phase==0U){
        const CydTestResult q=step(&t->live,1U);
        if(q!=CYD_TEST_PASS)return q;
        const EspPlayerViewState* v=EspPlayerView_view();
        if(!v||!EspNativeGameplayPlayerState_snapshot(&t->player))return CYD_TEST_FAIL;
        t->x=v->viewX;t->y=v->viewY;t->frame=framebufferFNV();
        // Negative admission: mismatch may not queue anything.
        uint32_t rejected=0;
        if(CydTestLive_queueWorldTap(&t->live,26,59,ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT,&rejected)||
           rejected||EspNativeGameplayInput_peek()->pending)return CYD_TEST_FAIL;
        if(!CydTestLive_queueWorldTap(&t->live,26,59,ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT,&t->seq))return CYD_TEST_FAIL;
        if(CydTestLive_queueWorldTap(&t->live,133,59,ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT,&rejected)||
           rejected||EspNativeGameplayInput_peek()->sequence!=t->seq)return CYD_TEST_FAIL;
        t->phase=1U;
        return CYD_TEST_AGAIN;
    }
    const CydTestResult q=CydTestLive_service(&t->live);
    if(q!=CYD_TEST_PASS)return q;
    const EspPlayerViewState* v=EspPlayerView_view();
    const EspNativeGameplayTurnState* turn=EspNativeGameplayDispatch_view();
    EspNativeGameplayPlayerState after={0};
    const uint8_t angle=t->phase==1U?128U:64U;
    const uint8_t action=t->phase==1U?ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT;
    const uint32_t frame=framebufferFNV();
    if(!v||!turn||!frame||frame==t->frame||
       v->targetMapId!=9U||v->viewX!=t->x||v->viewY!=t->y||
       v->viewAngle!=angle||v->destAngle!=angle||turn->destAngle!=angle||
       turn->sequence!=t->seq||turn->lastAction!=action||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&t->player,sizeof(after))||
       !CydTestFixture_matchesResidentRuntime(&t->live.source))return CYD_TEST_FAIL;
    printf("[CYDTEST] LIVE-TURN PASS map=9 step=%u seq=%lu angle=%u frameFNV=%08lx position=stable player=exact immutable=1 queue=empty\n",
        t->phase,(unsigned long)t->seq,angle,(unsigned long)frame);
    if(t->phase==2U)return CYD_TEST_PASS;
    t->frame=frame;
    if(!CydTestLive_queueWorldTap(&t->live,133,59,ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT,&t->seq))return CYD_TEST_FAIL;
    t->phase=2U;
    return CYD_TEST_AGAIN;
}
static int turnTeardown(void* p,uint8_t id){
    return teardown(&((TurnCase*)p)->live,id);
}
const CydTestSuite cydTestTurnSuite={
    "live_turn",1U,60000U,turnSetup,turnStep,turnTeardown,
    "LIVE TURN",CYD_TEST_LIVE_GAMEPLAY,&turnContext
};

/* Separate runner profile: the process root is retained for the whole boot.
 * Real session coordinator, not a second gameplay owner. Prime-only mode
 * must not activate resident gameplay or install a gameplay tap callback. */
typedef struct {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    uint32_t heapBefore;
} HDPrimeCase;
static HDPrimeCase hdPrimeContext;
static CydTestResult hdPrimeSetup(void* p,uint8_t id){
    HDPrimeCase* t=(HDPrimeCase*)p;
    t->heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if(id!=1U||Esp32PlatformVideo_framebufferSizeBytes()!=55296U||
       !CydTestLive_begin(&t->live,1U,(uint32_t)(esp_timer_get_time()/1000LL))||
       !EspNativeGameplayPlayerState_snapshot(&t->player))return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
static CydTestResult hdPrimeStep(void* p,uint8_t id){
    HDPrimeCase* t=(HDPrimeCase*)p;
    if(id!=1U)return CYD_TEST_FAIL;
    const CydTestResult q=CydTestLive_service(&t->live);
    if(q!=CYD_TEST_PASS)return q;
    EspNativeGameplayPlayerState after={0};
    const EspPlayerViewState* v=EspPlayerView_view();
    const uint32_t frame=framebufferFNV();
    const uint32_t heap=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if(!EspNativeGameplaySession_isHDPrimed()||
       EspNativeGameplaySession_isActive()||EspNativeResidentGameplay_isActive()||
       EspNativeResidentGameplay_ownsWorldPresent()||EspNativeFirstFrame_isReady()||
       !EspNativeGameplayHud_isReady()||!EspNativeGraphicsCatalog_isReady()||
       !EspNativeGameplayDispatch_isReady()||!EspHudRefresh_isPaintConsumed()||
       !CydTestFixture_matchesResidentRuntime(&t->live.source)||!rootValid()||
       !v||v->targetMapId!=1U||v->viewX!=544||v->viewY!=1824||v->viewAngle!=64||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&t->player,sizeof(after))||
       EspNativeGameplayInput_peek()->pending||!frame||!heap)return CYD_TEST_FAIL;
    /* Another real coordinator service must be completely idle. */
    if(CydTestLive_service(&t->live)!=CYD_TEST_PASS||framebufferFNV()!=frame||
       heap_caps_get_free_size(MALLOC_CAP_8BIT)!=heap||
       EspNativeGameplayInput_peek()->pending||!EspNativeGameplaySession_isHDPrimed())
        return CYD_TEST_FAIL;
    printf("[CYDTEST] RES60-PRIME PASS map=1 root=real coordinator=real session=primed gameplay=NOT_STARTED classicFrame=0 input=empty frame=%08lx player=exact immutable=1 idleRepeat=1 heap=%lu\n",
        (unsigned long)frame,(unsigned long)heap);
    return CYD_TEST_PASS;
}
static int hdPrimeTeardown(void* p,uint8_t id){
    HDPrimeCase* t=(HDPrimeCase*)p;
    const int released=CydTestLive_release(&t->live);
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int clean=id==1U&&released&&after==t->heapBefore&&
        !EspNativeGameplaySession_isHDPrimed()&&CydTestLive_idle();
    printf("[CYDTEST] RES60-PRIME-OWNER map=1 root=retained idle=%u heapBefore=%lu heapAfter=%lu\n",
        (unsigned)clean,(unsigned long)t->heapBefore,(unsigned long)after);
    return clean;
}
const CydTestSuite cydTestHDPrimeSuite={
    "res60_prime",1U,90000U,hdPrimeSetup,hdPrimeStep,hdPrimeTeardown,
    "RES60 PRIME",CYD_TEST_RUNTIME_ONLY,&hdPrimeContext
};
#endif
