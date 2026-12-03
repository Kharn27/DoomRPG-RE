#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include <Arduino.h>
#include <cstring>
#include "cyd_test_res60.h"
#include "cyd_test_live.h"
#include "platform_video.h"
#include "esp_asset_pack.h"
#include "esp_res60_world_probe.h"
#include "esp_res60_map_lease.h"
#include "esp_res60_layout.h"
#include "esp_res60_hud.h"
#include "esp_hud_refresh_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_crate_state.h"
#include <esp_heap_caps.h>
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_status_message.h"
#include "esp_native_audio_intent.h"
#include "esp_player_initial_tile.h"
#include "esp_player_finish_rotation_tile.h"
namespace {
constexpr uint32_t spawnFrame=0x8dad14a5U; // independent P73 hardware
constexpr uint32_t turnFrame=0x4700f9f3U, moveFrame=0xdbd82939U; // P74 CYD
struct Context {
    CydTestFixture fixture;
    EspMapResidentSnapshot resident;
    EspPlayerViewState player;
    EspNativeGameplayTurnState turn;
    EspNativeGameplayPlayerState stats;
    EspNativeGameplayPlayerResourcesSnapshot resources;
    EspMapStatusMessageState status;
    const uint8_t* arena;
    uint16_t completion;
    bool owns;
    bool unsafe;
    uint32_t heapBefore;
};
Context context{};
static_assert(sizeof(Context)<=1536,"bounded HD entry witness");

bool noSession(){
    return !EspNativeGameplaySession_canService()&&!EspNativeGameplaySession_isActive()&&
        !EspNativeGameplaySession_hasFailed()&&!EspRes60MapLease_isReady();
}
bool arenaExact(Context& c){
    const auto* map=EspMapRuntime_view();
    return c.owns&&map&&map->arena==c.arena&&
        CydTestFixture_matchesRuntime(&c.fixture)&&noSession();
}
bool exact(Context& c){
    EspMapResidentSnapshot resident{};
    EspNativeGameplayPlayerState stats{};
    EspNativeGameplayPlayerResourcesSnapshot resources{};
    const auto* v=EspPlayerView_view();
    const auto* turn=EspNativeGameplayDispatch_view();
    const auto* status=EspNativeGameplayStatusMessage_view();
    return arenaExact(c)&&v&&turn&&status&&
        EspMapResidentLifecycle_capture(&resident)&&
        !std::memcmp(&resident,&c.resident,sizeof(resident))&&
        !std::memcmp(v,&c.player,sizeof(c.player))&&
        !std::memcmp(turn,&c.turn,sizeof(c.turn))&&
        !std::memcmp(status,&c.status,sizeof(c.status))&&
        EspNativeGameplayPlayerState_snapshot(&stats)&&
        !std::memcmp(&stats,&c.stats,sizeof(stats))&&
        EspNativeGameplayPlayerState_completionCheckpoint()==c.completion&&
        EspNativeGameplayPlayerResources_snapshot(&resources)&&
        !std::memcmp(&resources,&c.resources,sizeof(resources))&&
        EspNativeGameplayMoveEvents_moveFrameQuiet()&&
        !EspNativeGameplayInput_peek()->pending;
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if(id!=1U||c.owns||!CydTestLive_unbootedIdle()||
       !EspNativeGameplayCrateState_cydTestIdle()||
       !CydTestLive_spawnOwnersIdle()||!EspNativeGameplayMoveEvents_moveFrameQuiet()||
       !CydTestFixture_inventory(&c.fixture,ESP_MAP_ID_INTRO)||
       !CydTestLive_unbootedIdle())return CYD_TEST_FAIL;
    c.owns=true;c.unsafe=false;
    EspNativeGameplayInput_reset();
    EspNativeGameplayPlayerState_resetFresh();
    EspNativeGameplayStatusMessage_reset();
    EspNativeAudioIntent_reset();
    EspMapResidentSnapshot initial{};
    EspPlayerSpawnState spawn{};
    if(EspMapResidentLifecycle_loadFromEmpty(EspMapCatalog_nameForId(ESP_MAP_ID_INTRO),
       &c.fixture.inventory,&initial)!=ESP_MAP_RESIDENT_OK||
       !CydTestFixture_matchesRuntime(&c.fixture)||
       EspPlayerSpawn_prepareInitial(ESP_MAP_ID_INTRO,&c.fixture.inventory,0,0,&spawn)!=ESP_PLAYER_SPAWN_OK||
       spawn.overrideUsed||spawn.tileIndex!=904U||spawn.worldX!=544U||spawn.worldY!=1824U||spawn.angle!=64U||
       EspPlayerView_applySpawn(&spawn)!=ESP_PLAYER_VIEW_APPLY_OK)return CYD_TEST_FAIL;
    c.arena=EspMapRuntime_view()->arena;
    // Negative: dispatch must refuse a genuinely pending spawn.
    if(EspNativeGameplayDispatch_adoptView()!=ESP_NATIVE_GAMEPLAY_DISPATCH_VIEW_NOT_READY||
       EspNativeGameplayDispatch_isReady()||
       !CydTestLive_settleEntry(ESP_MAP_ID_INTRO,millis()))return CYD_TEST_FAIL;
    const auto* v=EspPlayerView_view();
    const auto* turn=EspNativeGameplayDispatch_view();
    const auto* status=EspNativeGameplayStatusMessage_view();
    const auto* first=EspPlayerInitialTile_view();
    const auto* second=EspPlayerFinishRotationTile_view();
    if(!v||!turn||!status||!first||!second||first->tileIndex!=904U||second->tileIndex!=904U||
       first->executedCommands!=first->eligibleCommands||
       second->executedCommands!=second->eligibleCommands||
       v->viewX!=544||v->viewY!=1824||v->viewAngle!=64||
       v->hudRefreshPending||v->facingRefreshPending||v->playerSetupPending||v->tileEnterPending||
       turn->destAngle!=64U||turn->sequence!=0U||
       EspNativeGameplayDispatch_adoptView()!=ESP_NATIVE_GAMEPLAY_DISPATCH_ALREADY_ACTIVE||
       !arenaExact(c)||!EspMapResidentLifecycle_capture(&c.resident)||
       !EspNativeGameplayPlayerState_snapshot(&c.stats)||
       !EspNativeGameplayPlayerResources_snapshot(&c.resources))return CYD_TEST_FAIL;
    c.player=*v;c.turn=*turn;c.status=*status;
    c.completion=EspNativeGameplayPlayerState_completionCheckpoint();
    return exact(c)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
// Production semantic queue/classifier uses the existing 160x120 coordinate
// contract here; this is not yet HD physical input admission or a live turn.
bool intentFor(int x,int y,uint8_t action,uint32_t sequence,EspNativeGameplayInputState& intent){
    EspNativeGameplayTouchHit hit{};
    return EspNativeGameplayInput_classify(x,y,&hit)==ESP_NATIVE_GAMEPLAY_INPUT_OK&&
        hit.action==action&&
        EspNativeGameplayInput_route(&hit,x,y)==ESP_NATIVE_GAMEPLAY_INPUT_OK&&
        EspNativeGameplayInput_consume(&intent)==ESP_NATIVE_GAMEPLAY_INPUT_OK&&
        intent.pending&&intent.action==action&&intent.sequence==sequence&&
        !EspNativeGameplayInput_peek()->pending;
}
bool compose(Context& c,const EspPlayerViewState& expected,uint16_t x,uint16_t y,uint8_t angle,uint32_t& frame){
    auto* fb=PlatformVideo_framebuffer();
    const size_t bytes=PlatformVideo_framebufferSizeBytes();
    EspMapResidentSnapshot before{},after{};
    EspRes60WorldProbeReport report{};
    if(!arenaExact(c)||!fb||bytes!=55296U||!EspPlayerView_view()||
       std::memcmp(EspPlayerView_view(),&expected,sizeof(expected))||
       !EspMapResidentLifecycle_capture(&before)||
       !EspRes60WorldProbe_renderResidentPlayer(fb,bytes,&c.fixture.inventory,&report)||
       report.arenaFNV!=0xc3882516U||report.cameraX!=x||report.cameraY!=y||
       report.spawnAngle!=angle||report.raster.visibleColumns!=192U||
       !arenaExact(c)||!EspMapResidentLifecycle_capture(&after)||
       std::memcmp(&before,&after,sizeof(before))||!EspPlayerView_view()||
       std::memcmp(EspPlayerView_view(),&expected,sizeof(expected)))return false;
    frame=EspRes60Layout_fnv(fb,bytes);
    if(!frame||!PlatformVideo_present())return false;
    delay(1);
    return true;
}
bool turnAndRollback(Context& c,uint32_t& frame){
    EspNativeGameplayInputState intent{};
    EspPlayerViewState before{},after{};
    EspNativeGameplayTurnState turnBefore{},turnAfter{};
    EspNativeGameplayDispatchResult result{};
    if(!intentFor(26,59,ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT,1U,intent)||
       EspNativeGameplayDispatch_prepareTurn(&intent,&before,&after,&turnBefore,&turnAfter,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||
       std::memcmp(&before,&c.player,sizeof(before))||std::memcmp(&turnBefore,&c.turn,sizeof(turnBefore))||
       after.viewX!=544||after.viewY!=1824||after.viewAngle!=128||after.destAngle!=128||
       turnAfter.destAngle!=128U||turnAfter.sequence!=1U||!exact(c))return false;
    if(EspNativeGameplayDispatch_commitTurn(&before,&after,&turnBefore,&turnAfter,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK)return false;
    const auto* live=EspNativeGameplayDispatch_view();
    const bool rendered=live&&!std::memcmp(live,&turnAfter,sizeof(turnAfter))&&
        compose(c,after,560,1824,128,frame);
    // Always undo the real committed owner, including after a failed render.
    const bool rolled=EspNativeGameplayDispatch_rollbackTurn(&after,&before,&turnAfter,&turnBefore,&result)==ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK;
    if(!rolled)c.unsafe=true;
    return rendered&&rolled&&result.rolledBack&&exact(c);
}
bool moveAndRollback(Context& c,uint32_t& frame){
    EspNativeGameplayInputState intent{};
    EspPlayerViewState before{},after{};
    EspNativeGameplayMoveResult result{};
    // Independent Classic hardware route in DOCUMENTATION.md: 904 -> 872.
    if(!intentFor(79,32,ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,2U,intent)||
       EspNativeGameplayDispatch_prepareMove(&intent,&before,&after,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||
       std::memcmp(&before,&c.player,sizeof(before))||
       result.sourceTile!=904U||result.destTile!=872U||result.deltaX!=0||result.deltaY!=-64||
       after.viewX!=544||after.viewY!=1760||after.viewAngle!=64||!exact(c))return false;
    // Public transaction, not the raw position leaf: actual EXIT/ENTER,
    // collision proof and pickup lease. We roll back, never finalize a turn.
    if(EspNativeGameplayDispatch_commitMove(&before,&after,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK){
        if(!EspNativeGameplayMoveEvents_moveFrameQuiet()||!exact(c))c.unsafe=true;
        return false;
    }
    const auto* resources=EspNativeGameplayPlayerResources_view();
    const bool rendered=resources&&resources->pendingMove==1U&&
        compose(c,after,544,1776,64,frame);
    const bool rolled=EspNativeGameplayDispatch_rollbackMove(&after,&before,&result)==ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK;
    if(!rolled||!EspNativeGameplayMoveEvents_moveFrameQuiet())c.unsafe=true;
    return rendered&&rolled&&result.rolledBack&&exact(c);
}
uint32_t hudWorldFNV(const uint16_t* fb){
    uint32_t hash=2166136261U;
    for(size_t i=ESP_RES60_WORLD_Y*ESP_RES60_WIDTH;i<ESP_RES60_HUD_BOTTOM_Y*ESP_RES60_WIDTH;++i){
        const uint16_t pixel=fb[i];
        hash=(hash^(uint8_t)pixel)*16777619U;
        hash=(hash^(uint8_t)(pixel>>8U))*16777619U;
    }
    return hash;
}
bool baseHud(Context& c,EspRes60HudReport& out,uint32_t& world,uint32_t& frame){
    auto* fb=PlatformVideo_framebuffer();
    const auto bytes=PlatformVideo_framebufferSizeBytes();
    const auto* dirty=EspHudRefresh_peek();
    const auto* clear=EspHudPostLoadClear_view();
    const auto* player=EspNativeGameplayPlayerState_view();
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!dirty||!clear||!player||
       !dirty->refreshPending||EspHudRefresh_isPaintConsumed()||
       EspNativeGameplayHud_isReady()||!exact(c))return false;
    const EspHudRefreshState dirtyBefore=*dirty;
    const EspHudPostLoadClearState clearBefore=*clear;
    // Local map-context seed, not a retained HUD owner. Real player resources
    // and angle are projected by the production snapshotLive function.
    EspNativeGameplayHudState seed{},live{};
    seed.active=seed.painted=1U;
    seed.model.targetMapId=c.player.targetMapId;
    seed.model.gameplayLoadMapId=c.player.gameplayLoadMapId;
    seed.model.loadType=c.player.loadType;
    if(!EspNativeGameplayHud_snapshotLive(&seed,player,(uint8_t)c.player.viewAngle,&live)||
       live.model.health!=30U||live.model.maxHealth!=30U||live.model.armor!=0U||
       live.model.maxArmor!=20U||live.model.weapon!=2U||live.model.ammo!=8U||
       live.model.destAngle!=64U)return false;
    const uint32_t before=EspRes60Layout_fnv(fb,bytes);
    world=hudWorldFNV(fb);
    EspRes60HudReport rejected{},again{};
    auto invalid=live.model;
    invalid.maxHealth=0U;
    if(EspRes60Hud_composeBase(fb,bytes-2U,&live.model,&rejected)||
       EspRes60Hud_composeBase(fb,bytes,&invalid,&rejected)||
       EspRes60Layout_fnv(fb,bytes)!=before||
       !EspRes60Hud_composeBase(fb,bytes,&live.model,&out)||
       !out.topFNV||!out.bottomFNV||!out.source.packReads||
       hudWorldFNV(fb)!=world||!exact(c))return false;
    frame=EspRes60Layout_fnv(fb,bytes);
    if(!frame||frame==before||
       !EspRes60Hud_composeBase(fb,bytes,&live.model,&again)||
       again.topFNV!=out.topFNV||again.bottomFNV!=out.bottomFNV||
       EspRes60Layout_fnv(fb,bytes)!=frame||hudWorldFNV(fb)!=world||
       EspAssetPack_isOpen()||EspNativeGameplayHud_isReady()||
       EspHudRefresh_isPaintConsumed()||!EspHudRefresh_peek()||
       !EspHudPostLoadClear_view()||
       std::memcmp(EspHudRefresh_peek(),&dirtyBefore,sizeof(dirtyBefore))||
       std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))||
       !exact(c)||!PlatformVideo_present())return false;
    // Now exercise the real retained initial HUD route, not a local mock.
    // Foreign identity must not consume the real map's paint request.
    auto foreign=live.model;
    foreign.gameplayLoadMapId=2U;
    EspNativeGameplayHudStats initial{},repaint{};
    if(EspNativeGameplayHud_routeInitial(&foreign,&initial)!=ESP_NATIVE_GAMEPLAY_HUD_DIRTY_NOT_READY||
       EspHudRefresh_isPaintConsumed()||EspNativeGameplayHud_isReady()||
       EspRes60Layout_fnv(fb,bytes)!=frame||
       EspNativeGameplayHud_routeInitial(&live.model,&initial)!=ESP_NATIVE_GAMEPLAY_HUD_OK||
       !EspHudRefresh_isPaintConsumed()||!EspNativeGameplayHud_isReady()||
       !initial.packReads||EspRes60Layout_fnv(fb,bytes)!=frame||
       hudWorldFNV(fb)!=world||!exact(c))return false;
    const auto* retained=EspNativeGameplayHud_viewBase();
    const auto* consumed=EspHudRefresh_peek();
    if(!retained||!consumed||std::memcmp(retained,&live,sizeof(live)))return false;
    const EspNativeGameplayHudState retainedBefore=*retained;
    const EspHudRefreshState consumedBefore=*consumed;
    if(EspNativeGameplayHud_routeInitial(&live.model,&initial)!=ESP_NATIVE_GAMEPLAY_HUD_ALREADY_ACTIVE||
       !EspHudRefresh_peek()||
       std::memcmp(EspHudRefresh_peek(),&consumedBefore,sizeof(consumedBefore))||
       EspRes60Layout_fnv(fb,bytes)!=frame||
       EspNativeGameplayHud_repaintLive(retained,player,(uint8_t)c.player.viewAngle,&repaint)!=ESP_NATIVE_GAMEPLAY_HUD_OK||
       !repaint.packReads||!EspNativeGameplayHud_viewBase()||
       std::memcmp(EspNativeGameplayHud_viewBase(),&retainedBefore,sizeof(retainedBefore))||
       !EspHudRefresh_peek()||std::memcmp(EspHudRefresh_peek(),&consumedBefore,sizeof(consumedBefore))||
       !EspHudPostLoadClear_view()||std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))||
       !EspHudRefresh_isPaintConsumed()||EspAssetPack_isOpen()||
       EspRes60Layout_fnv(fb,bytes)!=frame||hudWorldFNV(fb)!=world||!exact(c)||
       !PlatformVideo_present())return false;
    return true;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    uint32_t f[5]={};
    if(id!=1U||!exact(c)||
       !compose(c,c.player,544,1840,64,f[0])||f[0]!=spawnFrame||
       !turnAndRollback(c,f[1])||f[1]!=turnFrame||
       !compose(c,c.player,544,1840,64,f[2])||f[2]!=f[0]||
       !moveAndRollback(c,f[3])||f[3]!=moveFrame||
       !compose(c,c.player,544,1840,64,f[4])||f[4]!=f[0]||!exact(c))
        return CYD_TEST_FAIL;
    EspRes60HudReport hud{};
    uint32_t world=0U,hudFrame=0U;
    if(!baseHud(c,hud,world,hudFrame))return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] RES60-ENTRY PASS map=1 source=header entry=real arenaFNV=c3882516 pending=0 turn=64/128/64 move=904/872/904 turnCamera=560,1824 moveCamera=544,1776 seq=1/2 frame=%08lx/%08lx/%08lx/%08lx/%08lx owners=exact rollback=exact negative=2 gameplay=NOT_STARTED hud=base hudWorld=%08lx/%08lx hudTop=%08lx hudBottom=%08lx hudFrame=%08lx/%08lx hudNegative=2 hudDirty=pending hudPack=closed hudReads=%lu hudOwner=retained hudPaint=consumed hudRepaint=exact hudOwnerNegative=2\n",
       (unsigned long)f[0],(unsigned long)f[1],(unsigned long)f[2],(unsigned long)f[3],(unsigned long)f[4],
       (unsigned long)world,(unsigned long)hudWorldFNV(PlatformVideo_framebuffer()),
       (unsigned long)hud.topFNV,(unsigned long)hud.bottomFNV,(unsigned long)hudFrame,
       (unsigned long)EspRes60Layout_fnv(PlatformVideo_framebuffer(),PlatformVideo_framebufferSizeBytes()),
       (unsigned long)hud.source.packReads);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    // Never release a map underneath an unresolved native transaction.
    if(c.unsafe||!EspNativeGameplayMoveEvents_moveFrameQuiet())return 0;
    if(c.owns){
        EspNativeGameplayHud_reset();
        EspRes60WorldProbe_releaseResidentRaster();
        EspNativeGameplayPlayerResources_reset();
        EspNativeGameplayCrateState_reset();
        EspNativeGameplayInput_reset();
        EspNativeGameplayStatusMessage_reset();
        EspNativeAudioIntent_reset();
        EspNativeGameplayPlayerState_resetFresh();
        CydTestLive_resetSpawnOwners();
        EspMapResidentLifecycle_resetAll();
        if(EspMapResidentLifecycle_isEmpty()){
            EspEntityDefTypeCatalog_cydTestRelease();
            c.owns=false;
        }
    }
    const auto* status=EspNativeGameplayStatusMessage_view();
    const uint32_t heapAfter=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const bool crateIdle=EspNativeGameplayCrateState_cydTestIdle();
    const bool clean=!c.owns&&crateIdle&&heapAfter==c.heapBefore&&CydTestLive_unbootedIdle()&&CydTestLive_spawnOwnersIdle()&&
        noSession()&&!EspNativeGameplayInput_peek()->pending&&(!status||!status->active);
    Serial.printf("[CYDTEST] RES60-ENTRY-OWNER map=%u idle=%u root=none crateIdle=%u heapBefore=%lu heapAfter=%lu\n",id,(unsigned)clean,(unsigned)crateIdle,(unsigned long)c.heapBefore,(unsigned long)heapAfter);
    return clean;
}
}
extern const CydTestSuite cydTestRes60EntrySuite={
    "res60_entry",1,60000U,setup,step,teardown,"RES60 ENTRY",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
