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
static void resetSpawnOwners(void){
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
int CydTestLive_begin(CydTestLive* c,uint8_t map,uint32_t nowMs){
    EspMapResidentSnapshot resident={0};
    EspPlayerSpawnState spawn={0};
    const EspNativeGameplaySessionConfig config={30,30,0,20,8,2,1,1};
    const CydTestMapWitness* w=CydTestFixture_witness(map);
    uint8_t opcode=0,offset=0;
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
       EspPlayerView_applySpawn(&spawn)!=ESP_PLAYER_VIEW_APPLY_OK||
       EspHudRefresh_routePostSpawn()!=ESP_HUD_REFRESH_OK||
       EspPlayerFreshMap_route(nowMs,0U)!=ESP_PLAYER_FRESH_MAP_OK){
        printf("[CYDTEST] ASSERT FAIL check=live_resident_spawn map=%u\n",map);
        return 0;
    }
    // Actual fresh-map routes from #496, without Reactor preview bypass
    // or Sector7-specific mutations from the parallel script branch.
    if(EspPlayerInitialTile_route(0U,0U,&opcode,&offset)!=ESP_PLAYER_INITIAL_TILE_OK||
       EspPlayerOrientation_route()!=ESP_PLAYER_ORIENTATION_OK||
       EspPlayerFinishRotationTile_route(0U,0U,&opcode,&offset)!=ESP_PLAYER_FINISH_ROTATION_TILE_OK||
       EspPlayerFacing_route()!=ESP_PLAYER_FACING_OK||
       EspHudPostLoadClear_route()!=ESP_HUD_POST_LOAD_CLEAR_OK||
       EspNativeGameplayDispatch_adoptView()!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK||
       !EspNativeGameplaySession_configure(&config)){
        printf("[CYDTEST] ASSERT FAIL check=live_entry map=%u opcode=%u offset=%u\n",map,opcode,offset);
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
    return EspNativeGameplaySession_isActive()?CYD_TEST_PASS:CYD_TEST_AGAIN;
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
    resetSpawnOwners();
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
#endif
