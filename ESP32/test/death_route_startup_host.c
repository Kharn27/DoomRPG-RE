/* Compile actual startup + spawn code; only SD/flash, render and owner
 * boundaries are mocked. No test opens a player save or touches hardware. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "DoomRPG.h"
#include "Render.h"
#include "esp_native_root_state.h"
#include "esp_native_startup.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_combat_math.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_transition_presentation.h"
#include "esp_map_catalog.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_map_runtime.h"
#include "esp_asset_pack.h"
#include "esp_player_view_state.h"
#include "esp_player_fresh_map_state.h"
#include "esp_player_initial_tile.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_orientation_state.h"
#include "esp_player_facing_state.h"
#include "esp_hud_refresh_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "platform_touch_events.h"
#include "native_sprite_lru_cache.h"
#include "native_wall_lru_cache.h"

static DoomRPG_t doom;
static Render_t render;
static EspNativeRootOwners_t root;
static EspMapRuntimeView runtime;
static EspPlayerViewState view;
static EspNativeGameplayTurnState turn;
static EspNativeGameplayPlayerState player, entry;
static EspNativeGameplaySessionConfig session;
static EspPlayerSpawnState applied;
static unsigned resetCalls, mapResets, restoreCalls, configCalls, cancelCalls, inputBlocks;
static int active, menu, ready, probe, loading, flash, fault;
static uint8_t target;

EspNativeRootOwners_t* EspNativeRootOwners_live(void){return &root;}
unsigned int DoomRPG_GetUpTimeMS(void){return 1U;}
int EspNativeGameplaySession_isActive(void){return active;}
int EspNativeGameplayPlayerDeath_isMenuReady(void){return menu;}
void EspNativeGameplayPlayerDeath_cancelQueuedRoute(void){assert(menu && active);++cancelCalls;}
int EspMapResidentLifecycle_isReady(void){return ready;}
int EspAssetPack_isOpen(void){return 0;}
int EspAssetPack_isSourceProbeActive(void){return probe;}
int EspNativeWallCache_isActive(void){return 0;}
int EspNativeSpriteCache_isActive(void){return 0;}
int EspAssetPack_sourceProbeBegin(const char* name){assert(active&&ready&&!probe&&name);if(fault==1)return 0;probe=1;return 1;}
void EspAssetPack_sourceProbeEnd(void){assert(probe);probe=0;}
static EspBspInventory inventory(uint8_t map){
    EspBspInventory i={0};
    i.sourceBytes=1000U+map;
    i.consumedBytes=i.structuralEndOffset=i.sections.endOffset=i.sourceBytes;
    i.crc32=i.expectedCrc32=0x12340000U+map;
    i.fnv1a32=0x78900000U+map;
    i.plan.persistentBytes=400U+map;
    i.loadMapId=map==9U?2U:3U;
    i.spawnIndex=33U;
    i.spawnDirection=192U;
    return i;
}
static void install(const EspBspInventory* i){
    runtime.sourceBytes=i->sourceBytes;runtime.sourceCrc32=i->crc32;
    runtime.arenaBytes=i->plan.persistentBytes;
}
int EspBspReader_inventoryPackEntry(const char* name,EspBspInventory* i){
    uint8_t map=0;assert(EspMapCatalog_idForName(name,&map));
    assert(probe || (ready&&flash&&map==target));
    *i=inventory(map);
    if(probe&&fault==2)i->crc32^=1U;
    if(probe&&fault==3)i->spawnIndex=1024U;
    return 1;
}
const EspMapRuntimeView* EspMapRuntime_view(void){return ready?&runtime:NULL;}
int EspNativeTransitionPresentation_beginLoading(uint8_t map){
    assert(active&&menu&&ready&&!probe);if(fault==4)return 0;target=map;loading=1;return 1;
}
int EspNativeTransitionPresentation_isLoadingActive(void){return loading;}
void EspNativeTransitionPresentation_abortLoading(const char* why){assert(why);loading=0;}
void EspNativeTransitionPresentation_progress(uint8_t p,uint32_t a,uint32_t b){(void)p;(void)a;(void)b;}
void EspNativeTransitionPresentation_checkpointProgress(uint8_t p,const char* stage){assert(loading&&p<=100U&&stage);}
void PlatformInput_setTapCallback(PlatformTapCallback callback){assert(!callback&&loading);++inputBlocks;}
void EspNativeGameplaySessionCoordinator_reset(void){assert(loading&&active&&menu);++resetCalls;active=menu=0;}
void EspMapResidentLifecycle_resetAll(void){assert(!active);++mapResets;ready=0;}
void EspAssetPack_mapFlashSetProgressCallback(EspAssetPackMapFlashProgressCallback cb){(void)cb;}
int EspAssetPack_mapFlashPrepare(uint8_t map){assert(!ready&&!active&&map==target);flash=1;return 1;}
int EspAssetPack_isMapFlashActive(void){return flash;}
EspMapResidentLifecycleStatus EspMapResidentLifecycle_loadFromEmpty(const char* name,const EspBspInventory* i,EspMapResidentSnapshot* s){
    uint8_t map=0;assert(!ready&&flash&&EspMapCatalog_idForName(name,&map)&&map==target);
    install(i);ready=1;memset(s,0,sizeof(*s));s->runtimeArenaBytes=i->plan.persistentBytes;
    return ESP_MAP_RESIDENT_OK;
}
int EspMapResidentLifecycle_capture(EspMapResidentSnapshot* s){assert(ready);memset(s,0,sizeof(*s));return 1;}
const EspNativeGameplayWeaponSpec* EspNativeGameplayCombatMath_weapon(uint8_t id){
    static EspNativeGameplayWeaponSpec w;assert(id==3U);w.ammoType=2U;return &w;
}
int EspNativeGameplayPlayerState_restore(const EspNativeGameplayPlayerState* in){assert(!active&&ready);++restoreCalls;player=*in;return 1;}
const EspNativeGameplayPlayerState* EspNativeGameplayPlayerState_view(void){return &player;}
const EspPlayerViewState* EspPlayerView_view(void){return &view;}
void EspPlayerView_reset(void){memset(&view,0,sizeof view);}
EspPlayerViewApplyStatus EspPlayerView_applySpawn(const EspPlayerSpawnState* s){
    assert(ready&&s->targetMapId==target&&!view.active);
    applied=*s;
    view.active=1;view.targetMapId=s->targetMapId;view.gameplayLoadMapId=s->gameplayLoadMapId;
    view.viewX=view.destX=s->worldX;view.viewY=view.destY=s->worldY;view.viewAngle=view.destAngle=s->angle;
    return ESP_PLAYER_VIEW_APPLY_OK;
}
#define RESET(name) void name(void){}
RESET(EspHudRefresh_reset) RESET(EspPlayerFreshMap_reset) RESET(EspPlayerInitialTile_reset)
RESET(EspPlayerOrientation_reset) RESET(EspPlayerFinishRotationTile_reset) RESET(EspPlayerFacing_reset)
RESET(EspHudPostLoadClear_reset) RESET(EspNativeGameplayDispatch_reset)
EspHudRefreshStatus EspHudRefresh_routePostSpawn(void){return ESP_HUD_REFRESH_OK;}
EspPlayerFreshMapStatus EspPlayerFreshMap_route(uint32_t now,uint32_t disabled){assert(now==1&&!disabled);return ESP_PLAYER_FRESH_MAP_OK;}
EspPlayerInitialTileStatus EspPlayerInitialTile_route(uint32_t keys,uint8_t blocked,uint8_t* a,uint8_t* b){assert(keys==entry.keys&&!blocked&&a&&b);return ESP_PLAYER_INITIAL_TILE_OK;}
EspPlayerOrientationStatus EspPlayerOrientation_route(void){return ESP_PLAYER_ORIENTATION_OK;}
EspPlayerFinishRotationTileStatus EspPlayerFinishRotationTile_route(uint32_t keys,uint8_t blocked,uint8_t* a,uint8_t* b){assert(keys==entry.keys&&!blocked&&a&&b);return ESP_PLAYER_FINISH_ROTATION_TILE_OK;}
EspPlayerFacingStatus EspPlayerFacing_route(void){return ESP_PLAYER_FACING_OK;}
EspHudPostLoadClearStatus EspHudPostLoadClear_route(void){return ESP_HUD_POST_LOAD_CLEAR_OK;}
EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_adoptView(void){return ESP_NATIVE_GAMEPLAY_DISPATCH_OK;}
const EspNativeGameplayTurnState* EspNativeGameplayDispatch_view(void){return &turn;}
int EspNativeGameplaySession_configure(const EspNativeGameplaySessionConfig* c){assert(ready&&view.active&&!active);++configCalls;session=*c;return 1;}
static void source(void){
    active=menu=ready=1;probe=loading=flash=0;
    EspBspInventory i=inventory(2U);install(&i);view.active=1;view.targetMapId=2U;
    player=entry;player.param1&=~0xffU;player.credits+=99U;player.currentXP+=77U;
}
int main(void){
    root.render=&render;
    entry.active=1U;entry.level=2U;entry.weapon=3U;entry.weapons=1U<<3;
    entry.param1=8U|(30U<<8)|(4U<<16)|(20U<<24);
    entry.credits=12U;entry.currentXP=45U;entry.ammo[2]=16U;entry.keys=2U;
    source();
    for(fault=1;fault<=4;++fault){
        EspNativeGameplayPlayerState before=player;EspMapRuntimeView old=runtime;
        assert(EspNativeStartup_queueDeathRoute(9U,&entry,0U));
        assert(!EspNativeStartup_queueDeathRoute(9U,&entry,0U));
        EspNativeStartup_serviceDeathRoute(&doom);
        assert(active&&menu&&ready&&!probe&&!loading);
        assert(!resetCalls&&!mapResets&&!inputBlocks&&!restoreCalls&&!configCalls);
        assert(cancelCalls==(unsigned)fault&&!memcmp(&before,&player,sizeof player)&&!memcmp(&old,&runtime,sizeof runtime));
        EspNativeStartup_serviceDeathRoute(&doom);
        assert(cancelCalls==(unsigned)fault);
    }
    fault=0;assert(!EspNativeStartup_queueDeathRoute(2U,&entry,0U));
    assert(!EspNativeStartup_queueDeathRoute(9U,&entry,EspRecoveryPose_encode(32,32,0)));
    assert(EspNativeStartup_queueDeathRoute(9U,&entry,0U));
    EspNativeStartup_serviceDeathRoute(&doom);
    assert(resetCalls==1U&&mapResets==1U&&restoreCalls==1U&&configCalls==1U&&inputBlocks==1U);
    assert(target==9U&&applied.tileIndex==33U&&applied.angle==192U);
    assert(!memcmp(&player,&entry,sizeof entry)&&session.health==8U&&session.ammo==16U);
    source();const uint16_t pose=EspRecoveryPose_encode(288,1952,64);
    assert(EspNativeStartup_queueDeathRoute(2U,&entry,pose));
    EspNativeStartup_serviceDeathRoute(&doom);
    assert(resetCalls==2U&&mapResets==2U&&restoreCalls==2U&&configCalls==2U&&inputBlocks==2U);
    assert(target==2U&&applied.tileIndex==964U&&applied.angle==64U);
    assert(!memcmp(&player,&entry,sizeof entry));
    puts("DEATH ROUTE production startup: four preflight refusals non-destructive; Junction cross-map + RETRY exact PASS");
    return 0;
}
