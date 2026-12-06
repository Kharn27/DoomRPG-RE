#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include <Arduino.h>
#include <cstring>
#include "cyd_test_res60.h"
#include "cyd_test_live.h"
#include "platform_video.h"
#include "esp_asset_pack.h"
#include "esp_native_font_sd.h"
#include "esp_res60_world_probe.h"
#include "esp_res60_map_lease.h"
#include "esp_res60_layout.h"
#include "esp_res60_input.h"
#include "esp_res60_hud.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_gameplay_frame_hd.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_pickup_miniature.h"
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
// The rootless map stays owned by this fixture in both modes. Only the
// PAK lifetime differs; never infer permission from the current backing.
enum class PackExpectation { Idle, FlashResident };
bool arenaExact(Context& c,PackExpectation pack=PackExpectation::Idle){
    const auto* map=EspMapRuntime_view();
    const bool packExact=pack==PackExpectation::FlashResident?
        (EspAssetPack_isMapFlashActive()&&CydTestFixture_matchesResidentRuntime(&c.fixture)):
        CydTestFixture_matchesRuntime(&c.fixture);
    return c.owns&&map&&map->arena==c.arena&&packExact&&noSession();
}
bool exact(Context& c,const EspNativeGameplayPlayerResourcesSnapshot* expectedResources=nullptr,
           const EspPlayerViewState* expectedView=nullptr,const EspNativeGameplayTurnState* expectedTurn=nullptr,
           const EspPlayerViewState* moveBefore=nullptr,
           PackExpectation pack=PackExpectation::Idle){
    EspMapResidentSnapshot resident{};
    EspNativeGameplayPlayerState stats{};
    EspNativeGameplayPlayerResourcesSnapshot resources{};
    const auto* v=EspPlayerView_view();
    const auto* turn=EspNativeGameplayDispatch_view();
    const auto* status=EspNativeGameplayStatusMessage_view();
    return arenaExact(c,pack)&&v&&turn&&status&&
        EspMapResidentLifecycle_capture(&resident)&&
        !std::memcmp(&resident,&c.resident,sizeof(resident))&&
        !std::memcmp(v,expectedView?expectedView:&c.player,sizeof(c.player))&&
        !std::memcmp(turn,expectedTurn?expectedTurn:&c.turn,sizeof(c.turn))&&
        !std::memcmp(status,&c.status,sizeof(c.status))&&
        EspNativeGameplayPlayerState_snapshot(&stats)&&
        !std::memcmp(&stats,&c.stats,sizeof(stats))&&
        EspNativeGameplayPlayerState_completionCheckpoint()==c.completion&&
        (moveBefore?
            EspNativeGameplayPlayerResources_matchesPendingMove(
                moveBefore,expectedView,expectedResources?expectedResources:&c.resources):
            (EspNativeGameplayPlayerResources_snapshot(&resources)&&
             !std::memcmp(&resources,expectedResources?expectedResources:&c.resources,sizeof(resources))))&&
        EspNativeGameplayMoveEvents_moveFrameQuiet()&&
        !EspNativeGameplayInput_peek()->pending;
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if(id!=1U||c.owns||!CydTestLive_unbootedIdle()||
       !EspNativeGameplayCrateState_cydTestIdle()||
       !EspNativeGameplayWeapon_cydTestIdle()||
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
bool compose(Context& c,const EspPlayerViewState& expected,uint16_t x,uint16_t y,uint8_t angle,uint32_t& frame,bool present=true){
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
    if(!frame||(present&&!PlatformVideo_present()))return false;
    if(present)delay(1);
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
uint32_t bandFNV(const uint16_t* fb,unsigned y){
    uint32_t hash=2166136261U;
    for(size_t i=y*ESP_RES60_WIDTH;i<(y+ESP_RES60_HUD_TOP_ROWS)*ESP_RES60_WIDTH;++i){
        const uint16_t pixel=fb[i];
        hash=(hash^(uint8_t)pixel)*16777619U;
        hash=(hash^(uint8_t)(pixel>>8U))*16777619U;
    }
    return hash;
}
struct WeaponWitness {
    EspNativeGameplayWeaponStats cold{},warm{};
    uint32_t world[2]{},frame[2]{};
    uint32_t composeUs{},publishUs{},presentUs{};
    uint32_t resourceIndexPlusOne{},resourceType{},resourcePixels{};
};
bool weaponOverlay(Context& c,WeaponWitness& out){
    auto* fb=PlatformVideo_framebuffer();
    const auto bytes=PlatformVideo_framebufferSizeBytes();
    const auto* hud=EspNativeGameplayHud_viewBase();
    const auto* player=EspNativeGameplayPlayerState_view();
    const auto* dirty=EspHudRefresh_peek();
    const auto* clear=EspHudPostLoadClear_view();
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!hud||!player||!dirty||!clear||
       !EspNativeGameplayWeapon_cydTestIdle()||!exact(c))return false;
    const auto hudBefore=*hud;
    const auto dirtyBefore=*dirty;
    const auto clearBefore=*clear;
    EspNativeGameplayHudState live{};
    if(!EspNativeGameplayHud_snapshotLive(hud,player,(uint8_t)c.player.viewAngle,&live)||
       live.model.weapon!=2U||!live.model.weaponsPresent)return false;
    const auto weapon=live.model.weapon;
    const auto present=live.model.weaponsPresent;
    const auto base=EspRes60Layout_fnv(fb,bytes);
    const auto world=hudWorldFNV(fb);
    const auto top=bandFNV(fb,0),bottom=bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y);
    if(base!=0x23cbc781U||world!=0x3d3c7da5U||
       top!=0x40324299U||bottom!=0xfad33665U)return false;
    EspNativeGameplayWeaponStats negative{};
    if(EspNativeGameplayWeapon_renderHD(fb,bytes-2U,weapon,present,&negative)||
       EspNativeGameplayWeapon_renderHD(fb,bytes,255U,present,&negative)||
       EspRes60Layout_fnv(fb,bytes)!=base||
       !EspNativeGameplayWeapon_cydTestIdle()||EspAssetPack_isOpen())return false;
    auto stable=[&](){
        return exact(c)&&!EspAssetPack_isOpen()&&EspNativeGameplayHud_viewBase()&&
            !std::memcmp(EspNativeGameplayHud_viewBase(),&hudBefore,sizeof(hudBefore))&&
            EspHudRefresh_peek()&&!std::memcmp(EspHudRefresh_peek(),&dirtyBefore,sizeof(dirtyBefore))&&
            EspHudPostLoadClear_view()&&!std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))&&
            bandFNV(fb,0)==top&&bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y)==bottom;
    };
    if(!EspNativeGameplayWeapon_renderHD(fb,bytes,weapon,present,&out.cold)||
       !out.cold.drawn||out.cold.skipped||out.cold.animationFrame||
       out.cold.logicalSprite!=242U||out.cold.anchorX!=48||out.cold.anchorY!=22||
       !out.cold.packReads||!out.cold.pixelsWritten||!out.cold.activePixels||!stable())return false;
    out.world[0]=hudWorldFNV(fb);out.frame[0]=EspRes60Layout_fnv(fb,bytes);
    if(!out.world[0]||out.world[0]==world||!out.frame[0]||out.frame[0]==base||
       !PlatformVideo_present())return false;
    // Frozen P78 physical oracle. Warm composition now uses the native
    // HD gameplay frame backend, not a test-owned assembly of layers.
    if(out.cold.actualSprite!=610U||out.cold.pixelsWritten!=213U||
       out.cold.packReads!=10U||out.world[0]!=0xc883cc79U||
       out.frame[0]!=0x7ecd9cedU)return false;
    EspNativeGameplayFrameHDReport report{};
    const unsigned suppressed=EspNativeGameplayPresentGate_suppressedCount();
    if(EspNativeGameplayFrame_renderResidentHD(nullptr,1U,&report)||
       EspRes60Layout_fnv(fb,bytes)!=out.frame[0]||
       !EspNativeGameplayPresentGate_armOne())return false;
    const bool rejected=!EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
       EspNativeGameplayPresentGate_isArmed()&&
       EspNativeGameplayPresentGate_suppressedCount()==suppressed&&
       EspRes60Layout_fnv(fb,bytes)==out.frame[0];
    EspNativeGameplayPresentGate_cancel();
    if(!rejected||!stable())return false;
    auto validFrame=[&](){
        return report.rawFrameFNV==spawnFrame&&report.worldFNV==world&&
           report.weaponWorldFNV==out.world[0]&&report.finalFNV==out.frame[0]&&
           report.weapon.drawn&&!report.weapon.skipped&&!report.weapon.animationFrame&&
           report.weapon.logicalSprite==out.cold.logicalSprite&&
           report.weapon.actualSprite==out.cold.actualSprite&&
           report.weapon.anchorX==out.cold.anchorX&&report.weapon.anchorY==out.cold.anchorY&&
           report.weapon.activePixels==out.cold.activePixels&&
           report.weapon.frameBytes==out.cold.frameBytes&&
           report.weapon.pixelsWritten==out.cold.pixelsWritten&&!report.weapon.packReads&&
           report.hudStats.packReads==72U&&stable()&&
           EspNativeGameplayPresentGate_suppressedCount()==suppressed&&
           !EspNativeGameplayPresentGate_isArmed();
    };
    if(!EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,0U,&report)||
       report.finalPresented||report.presentMicros||!validFrame())return false;
    out.composeUs=report.totalMicros;
    if(!EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)||
       report.finalPresented!=1U||!report.presentMicros||!validFrame())return false;
    out.publishUs=report.totalMicros;out.presentUs=report.presentMicros;
    if(report.resourceHidden)return false;
    out.resourceIndexPlusOne=report.resourceIndexPlusOne;
    out.resourceType=report.resourceType;
    out.resourcePixels=report.resourcePixels;
    out.warm=report.weapon;
    out.world[1]=hudWorldFNV(fb);out.frame[1]=EspRes60Layout_fnv(fb,bytes);
    return out.world[0]==out.world[1]&&out.frame[0]==out.frame[1];
}
struct ResourceWitness {
    uint32_t index{},type{},pixels{},raw{},world{},frame{};
};
// Keep independent witnesses out of the step stack frame on Xtensa.
__attribute__((noinline)) bool resourceProjection(Context& c,const WeaponWitness& base,ResourceWitness& out){
    auto* fb=PlatformVideo_framebuffer();
    const auto bytes=PlatformVideo_framebufferSizeBytes();
    const auto* retained=EspNativeGameplayHud_viewBase();
    const auto* dirty=EspHudRefresh_peek();
    const auto* clear=EspHudPostLoadClear_view();
    if(!fb||!retained||!dirty||!clear||!exact(c)||c.resources.consumedCount||
       !base.resourceIndexPlusOne||base.resourceIndexPlusOne>c.resources.spriteCount||
       !base.resourcePixels){
        Serial.printf("[CYDTEST] RES60-RESOURCE NO-VISIBLE-FIXTURE indexPlusOne=%lu pixels=%lu\n",
            (unsigned long)base.resourceIndexPlusOne,(unsigned long)base.resourcePixels);
        return false;
    }
    out.index=base.resourceIndexPlusOne-1U;out.type=base.resourceType;out.pixels=base.resourcePixels;
    if(out.index!=99U||out.type!=3U||out.pixels!=133U)return false;
    const auto retainedBefore=*retained;
    const auto dirtyBefore=*dirty;
    const auto clearBefore=*clear;
    EspMapSprite immutable{},live{};
    if(!EspMapRuntime_getMapSpriteBase(out.index,&immutable)||
       !EspMapRuntime_getMapSprite(out.index,&live)||live.info!=immutable.info||
       (immutable.info&0x00010000UL))return false;
    EspNativeGameplayPlayerResourcesSnapshot changed=c.resources;
    changed.consumedBits[out.index>>3U]|=(uint8_t)(1U<<(out.index&7U));
    changed.consumedCount=1U;
    auto foreign=changed;foreign.sourceArenaFNV1a^=1U;
    if(EspNativeGameplayPlayerResources_restore(&foreign)||!exact(c)||
       EspRes60Layout_fnv(fb,bytes)!=0x7ecd9cedU)return false;
    auto stable=[&](){
        return !EspAssetPack_isOpen()&&EspNativeGameplayHud_viewBase()&&
            !std::memcmp(EspNativeGameplayHud_viewBase(),&retainedBefore,sizeof(retainedBefore))&&
            EspHudRefresh_peek()&&!std::memcmp(EspHudRefresh_peek(),&dirtyBefore,sizeof(dirtyBefore))&&
            EspHudPostLoadClear_view()&&!std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))&&
            bandFNV(fb,0)==0x40324299U&&bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y)==0xfad33665U;
    };
    if(!EspNativeGameplayPlayerResources_restore(&changed))return false;
    EspNativeGameplayFrameHDReport report{};
    EspMapSprite immutableAfter{};
    const unsigned suppressed=EspNativeGameplayPresentGate_suppressedCount();
    const bool removed=EspNativeGameplayPlayerResources_isConsumed(out.index)&&
        EspMapRuntime_getMapSpriteBase(out.index,&immutableAfter)&&
        immutableAfter.info==immutable.info&&immutableAfter.x==immutable.x&&immutableAfter.y==immutable.y&&
        EspMapRuntime_getMapSprite(out.index,&live)&&live.info==(immutable.info|0x00010000UL)&&
        live.x==immutable.x&&live.y==immutable.y&&exact(c,&changed)&&
        EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
        report.finalPresented==1U&&report.resourceHidden==1U&&
        report.rawFrameFNV==0xd22b3f57U&&report.worldFNV==0xe0243a57U&&
        report.finalFNV==0xf92ebb33U&&
        report.weapon.drawn&&!report.weapon.packReads&&stable()&&exact(c,&changed)&&
        EspNativeGameplayPresentGate_suppressedCount()==suppressed;
    out.raw=report.rawFrameFNV;out.world=report.worldFNV;out.frame=report.finalFNV;
    // Unconditional handback, including failed renders.
    if(!EspNativeGameplayPlayerResources_restore(&c.resources)||!exact(c)){
        c.unsafe=true;return false;
    }
    if(!removed)return false;
    return !EspNativeGameplayPlayerResources_isConsumed(out.index)&&
        EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
        report.finalPresented==1U&&!report.resourceHidden&&
        report.resourceIndexPlusOne==base.resourceIndexPlusOne&&
        report.resourcePixels==out.pixels&&report.resourceType==out.type&&
        report.rawFrameFNV==spawnFrame&&report.worldFNV==0x3d3c7da5U&&
        report.weaponWorldFNV==0xc883cc79U&&report.finalFNV==0x7ecd9cedU&&
        stable()&&exact(c)&&EspNativeGameplayPresentGate_suppressedCount()==suppressed;
}
// Synthetic panel samples after calibration/orientation; real classifier.
bool panelInputProbe(){
    struct Sample {int x,y;uint8_t action,zone;};
    const Sample samples[]={
        {54,66,9,1},{160,66,1,2},{266,66,10,3},
        {54,119,3,4},{160,119,6,5},{266,119,4,6},
        {54,174,11,7},{160,174,2,8},{266,174,12,9},
        {30,20,5,10},{160,20,14,11},{290,20,7,12},
        {250,220,15,13},{54,220,0,0},
        {106,66,9,1},{107,66,1,2},{213,66,1,2},{214,66,10,3},
        {54,39,5,10},{54,40,9,1},{54,93,9,1},{54,94,3,4},
        {54,146,3,4},{54,147,11,7},{250,199,12,9},{250,200,15,13},
        {199,220,0,0},{200,220,15,13}
    };
    const auto queueBefore=*EspNativeGameplayInput_peek();
    for(const auto& sample:samples){
        int x=-1,y=-1;EspNativeGameplayTouchHit hit{};
        if(!EspRes60Input_mapPanel(sample.x,sample.y,&x,&y))return false;
        const auto status=EspNativeGameplayInput_classify(x,y,&hit);
        if(status!=(sample.action?ESP_NATIVE_GAMEPLAY_INPUT_OK:ESP_NATIVE_GAMEPLAY_INPUT_NO_HIT)||
           hit.action!=sample.action||hit.zone!=sample.zone)return false;
    }
    int x=7,y=9;
    if(EspRes60Input_mapPanel(-1,0,&x,&y)||EspRes60Input_mapPanel(320,0,&x,&y)||
       EspRes60Input_mapPanel(0,-1,&x,&y)||EspRes60Input_mapPanel(0,240,&x,&y)||
       EspRes60Input_mapPanel(0,0,nullptr,&y)||EspRes60Input_mapPanel(0,0,&x,nullptr)||
       EspRes60Input_mapPanel(0,0,&x,&x)||x!=7||y!=9)return false;
    return !std::memcmp(&queueBefore,EspNativeGameplayInput_peek(),sizeof(queueBefore));
}
bool panelTurnIntent(EspNativeGameplayInputState& intent){
    int x=-1,y=-1;EspNativeGameplayTouchHit hit{};
    if(!EspRes60Input_mapPanel(54,119,&x,&y)||x!=26||y!=59||
       EspNativeGameplayInput_classify(x,y,&hit)!=ESP_NATIVE_GAMEPLAY_INPUT_OK||
       hit.action!=ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT||
       EspNativeGameplayInput_route(&hit,x,y)!=ESP_NATIVE_GAMEPLAY_INPUT_OK)return false;
    const auto pending=*EspNativeGameplayInput_peek();
    if(EspNativeGameplayInput_route(&hit,x,y)!=ESP_NATIVE_GAMEPLAY_INPUT_BUSY||
       std::memcmp(&pending,EspNativeGameplayInput_peek(),sizeof(pending)))return false;
    return EspNativeGameplayInput_consume(&intent)==ESP_NATIVE_GAMEPLAY_INPUT_OK&&
       intent.pending&&intent.action==ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT&&
       intent.logicalX==26&&intent.logicalY==59&&intent.sequence==3U&&
       !EspNativeGameplayInput_peek()->pending;
}
struct FullTurnWitness {
    uint32_t full{},weaponWorld{},bottom{},elapsed{};
};
// Real semantic queue -> permanent dispatch transaction -> full native HD
// backend -> public LCD facade. No Classic frame or synthetic camera owner.
// A separate rootless witness, not admission of a live gameplay session.
__attribute__((noinline)) bool fullTurnProjection(Context& c,FullTurnWitness& out){
    auto* fb=PlatformVideo_framebuffer();
    const auto bytes=PlatformVideo_framebufferSizeBytes();
    const auto* retained=EspNativeGameplayHud_viewBase();
    const auto* dirty=EspHudRefresh_peek();
    const auto* clear=EspHudPostLoadClear_view();
    if(!fb||!retained||!dirty||!clear||!exact(c)||
       EspRes60Layout_fnv(fb,bytes)!=0x7ecd9cedU)return false;
    const auto retainedBefore=*retained;
    const auto dirtyBefore=*dirty;
    const auto clearBefore=*clear;
    EspNativeGameplayInputState intent{};
    EspPlayerViewState before{},after{};
    EspNativeGameplayTurnState turnBefore{},turnAfter{};
    EspNativeGameplayDispatchResult result{};
    if(!panelInputProbe()||!panelTurnIntent(intent)||
       EspNativeGameplayDispatch_prepareTurn(&intent,&before,&after,&turnBefore,&turnAfter,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||
       std::memcmp(&before,&c.player,sizeof(before))||std::memcmp(&turnBefore,&c.turn,sizeof(turnBefore))||
       after.viewX!=544||after.viewY!=1824||after.viewAngle!=128||after.destAngle!=128||
       turnAfter.destAngle!=128U||turnAfter.sequence!=3U||!exact(c))return false;
    auto stable=[&](){
        return !EspAssetPack_isOpen()&&EspNativeGameplayHud_viewBase()&&
            !std::memcmp(EspNativeGameplayHud_viewBase(),&retainedBefore,sizeof(retainedBefore))&&
            EspHudRefresh_peek()&&!std::memcmp(EspHudRefresh_peek(),&dirtyBefore,sizeof(dirtyBefore))&&
            EspHudPostLoadClear_view()&&!std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))&&
            bandFNV(fb,0)==0x40324299U;
    };
    if(EspNativeGameplayDispatch_commitTurn(&before,&after,&turnBefore,&turnAfter,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK)return false;
    EspNativeGameplayFrameHDReport report{};
    const unsigned suppressed=EspNativeGameplayPresentGate_suppressedCount();
    const bool rendered=exact(c,nullptr,&after,&turnAfter)&&
        EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
        report.finalPresented==1U&&report.rawFrameFNV==turnFrame&&
        report.worldFNV==0xe48151f3U&&report.finalFNV==0x990bf59eU&&
        report.weaponWorldFNV==0xf8121d4fU&&
        report.weapon.drawn&&!report.weapon.animationFrame&&!report.weapon.packReads&&
        report.weapon.actualSprite==610U&&report.weapon.pixelsWritten==213U&&
        report.hudStats.packReads==72U&&!report.resourceHidden&&
        stable()&&bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y)==0x6475d944U&&
        exact(c,nullptr,&after,&turnAfter)&&
        EspNativeGameplayPresentGate_suppressedCount()==suppressed;
    out.full=report.finalFNV;out.weaponWorld=report.weaponWorldFNV;
    out.bottom=bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y);out.elapsed=report.totalMicros;
    // Always undo the actual committed dispatch, even if rendering failed.
    if(EspNativeGameplayDispatch_rollbackTurn(&after,&before,&turnAfter,&turnBefore,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK||
       !result.rolledBack||!exact(c)){
        c.unsafe=true;return false;
    }
    if(!rendered)return false;
    return EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
        report.finalPresented==1U&&report.rawFrameFNV==spawnFrame&&
        report.worldFNV==0x3d3c7da5U&&report.weaponWorldFNV==0xc883cc79U&&
        report.finalFNV==0x7ecd9cedU&&!report.resourceHidden&&stable()&&
        bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y)==0xfad33665U&&exact(c)&&
        EspNativeGameplayPresentGate_suppressedCount()==suppressed;
}
// Separate noinline witness: the live pickup lease is read only, never
// finalized to manufacture a quiet state. The ordinary HD entry rejects it.
__attribute__((noinline)) bool fullMoveProjection(Context& c){
    auto* fb=PlatformVideo_framebuffer();
    const auto bytes=PlatformVideo_framebufferSizeBytes();
    const auto* retained=EspNativeGameplayHud_viewBase();
    const auto* dirty=EspHudRefresh_peek();
    const auto* clear=EspHudPostLoadClear_view();
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!retained||!dirty||!clear||
       !exact(c)||EspRes60Layout_fnv(fb,bytes)!=0x7ecd9cedU)return false;
    const auto retainedBefore=*retained;
    const auto dirtyBefore=*dirty;
    const auto clearBefore=*clear;
    EspNativeGameplayInputState intent{};
    EspPlayerViewState before{},after{};
    EspNativeGameplayMoveResult result{};
    EspNativeGameplayFrameHDReport report{};
    int x=-1,y=-1;
    if(!EspRes60Input_mapPanel(160,66,&x,&y)||x!=80||y!=32||
       !intentFor(x,y,ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,4U,intent)||
       EspNativeGameplayDispatch_prepareMove(&intent,&before,&after,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||
       std::memcmp(&before,&c.player,sizeof(before))||result.sequence!=4U||
       result.sourceTile!=904U||result.destTile!=872U||result.deltaX!=0||result.deltaY!=-64||
       after.viewX!=544||after.viewY!=1760||after.viewAngle!=64||after.destAngle!=64||
       !exact(c))return false;
    const unsigned suppressed=EspNativeGameplayPresentGate_suppressedCount();
    auto unchanged=[&](uint32_t hash){
        return !EspAssetPack_isOpen()&&!report.finalPresented&&!report.presentMicros&&
            EspRes60Layout_fnv(fb,bytes)==hash&&
            EspNativeGameplayPresentGate_suppressedCount()==suppressed;
    };
    auto stable=[&](){
        return !EspAssetPack_isOpen()&&EspNativeGameplayHud_viewBase()&&
            !std::memcmp(EspNativeGameplayHud_viewBase(),&retainedBefore,sizeof(retainedBefore))&&
            EspHudRefresh_peek()&&!std::memcmp(EspHudRefresh_peek(),&dirtyBefore,sizeof(dirtyBefore))&&
            EspHudPostLoadClear_view()&&!std::memcmp(EspHudPostLoadClear_view(),&clearBefore,sizeof(clearBefore))&&
            bandFNV(fb,0)==0x40324299U&&bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y)==0xfad33665U&&
            EspNativeGameplayPresentGate_suppressedCount()==suppressed;
    };
    // Negative 1: a prepared MOVE is not an owned committed lease.
    if(EspNativeGameplayFrame_renderResidentMoveHD(&c.fixture.inventory,&before,&after,&c.resources,1U,&report)||
       !unchanged(0x7ecd9cedU)||!exact(c))return false;
    if(EspNativeGameplayDispatch_commitMove(&before,&after,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK){
        if(!exact(c))c.unsafe=true;
        return false;
    }
    // Always rollback after successful commit, even if a guard or raster fails.
    const bool rendered=result.committed&&
        exact(c,nullptr,&after,nullptr,&before)&&
        !EspNativeGameplayPlayerResources_moveFrameQuiet()&&
        // Negative 2: ordinary frame route cannot service a pending MOVE.
        !EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)&&
        unchanged(0x7ecd9cedU)&&
        // Negative 3: wrong before/after lease rejected before touching pixels.
        !EspNativeGameplayFrame_renderResidentMoveHD(&c.fixture.inventory,&after,&before,&c.resources,1U,&report)&&
        unchanged(0x7ecd9cedU)&&
        EspNativeGameplayFrame_renderResidentMoveHD(&c.fixture.inventory,&before,&after,&c.resources,1U,&report)&&
        report.finalPresented==1U&&report.rawFrameFNV==moveFrame&&
        report.worldFNV==0x15333f39U&&report.weaponWorldFNV==0xa374253dU&&
        report.finalFNV==0x94556239U&&
        report.weapon.drawn&&!report.weapon.animationFrame&&!report.weapon.packReads&&
        report.weapon.actualSprite==610U&&report.weapon.pixelsWritten==213U&&
        report.hudStats.packReads==72U&&!report.resourceHidden&&stable()&&
        exact(c,nullptr,&after,nullptr,&before);
    const uint32_t moved=report.finalFNV,weapon=report.weaponWorldFNV,elapsed=report.totalMicros;
    if(EspNativeGameplayDispatch_rollbackMove(&after,&before,&result)!=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK||
       !result.rolledBack||!exact(c)||!EspNativeGameplayPlayerResources_moveFrameQuiet()){
        c.unsafe=true;return false;
    }
    if(!rendered)return false;
    // Negative 4: a rolled back lease cannot be replayed.
    if(EspNativeGameplayFrame_renderResidentMoveHD(&c.fixture.inventory,&before,&after,&c.resources,1U,&report)||
       !unchanged(moved)||!exact(c))return false;
    if(!EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,1U,&report)||
       report.finalPresented!=1U||report.rawFrameFNV!=spawnFrame||
       report.worldFNV!=0x3d3c7da5U||report.weaponWorldFNV!=0xc883cc79U||
       report.finalFNV!=0x7ecd9cedU||report.resourceHidden||!stable()||!exact(c))return false;
    Serial.printf("[CYDTEST] RES60-MOVE PASS hdMove=native hdMoveSeq=4 hdMovePanel=160,66 hdMoveLogical=80,32 hdMoveTile=904/872/904 hdMoveCamera=544,1776 hdMoveRaw=8dad14a5/dbd82939/8dad14a5 hdMoveWorld=3d3c7da5/15333f39/3d3c7da5 hdMoveWeapon=c883cc79/%08lx/c883cc79 hdMoveTop=40324299 hdMoveBottom=fad33665 hdMoveFrame=7ecd9ced/%08lx/7ecd9ced hdMoveOwners=exact hdMoveLease=1/0 hdMoveNegative=4 hdMovePresent=2 hdMoveUs=%lu\n",
        (unsigned long)weapon,(unsigned long)moved,(unsigned long)elapsed);
    return true;
}
// P84: exercise the exact production PAK startup owner, not a second cache.
bool exactCache(Context& c){
    return exact(c,nullptr,nullptr,nullptr,nullptr,PackExpectation::FlashResident);
}
struct CacheWitness {
    uint32_t us, reads, hits, stores, entryHits, frame, bottom;
    bool sdFont;
};
__attribute__((noinline)) bool cacheFrame(Context& c, CacheWitness& sample, unsigned phase){
    EspNativeGameplayFrameHDReport report{};
    EspAssetPackResidentStats pack{};
    EspAssetPack_residentResetStats();
    const bool rendered=EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,0U,&report)!=0;
    const auto* fb=PlatformVideo_framebuffer();
    const bool sdFont=!EspNativeFontSd_cydTestIdle();
    const uint32_t top=fb?bandFNV(fb,0):0U;
    const uint32_t bottom=fb?bandFNV(fb,ESP_RES60_HUD_BOTTOM_Y):0U;
    EspAssetPack_residentGetStats(&pack);
    const bool ownersExact=exactCache(c);
    Serial.printf("[RES60P84] GUARDS id=%u owners=%u ready=%u enabled=%u logical=%lu reuses=%lu opens=%lu validations=%lu hudReads=%lu present=%u large=%u\n",
        phase,(unsigned)ownersExact,(unsigned)pack.ready,(unsigned)pack.enabled,
        (unsigned long)pack.logicalOpens,(unsigned long)pack.residentReuses,
        (unsigned long)pack.physicalOpens,(unsigned long)pack.validationPasses,
        (unsigned long)report.hudStats.packReads,(unsigned)report.finalPresented,
        (unsigned)pack.largeRangeEnabled);
    Serial.printf("[RES60P84] PHASE id=%u rendered=%u font=%s raw=%08lx world=%08lx weapon=%08lx top=%08lx bottom=%08lx final=%08lx us=%lu reads=%lu hits=%lu stores=%lu entryHits=%lu\n",
        phase,(unsigned)rendered,sdFont?"SD":"PAK",(unsigned long)report.rawFrameFNV,
        (unsigned long)report.worldFNV,(unsigned long)report.weaponWorldFNV,(unsigned long)top,
        (unsigned long)bottom,(unsigned long)report.finalFNV,(unsigned long)report.totalMicros,
        (unsigned long)pack.physicalReads,(unsigned long)pack.rangeCacheHits,
        (unsigned long)pack.rangeCacheStores,(unsigned long)pack.entryCacheHits);
    if(!rendered||report.finalPresented||report.presentMicros||!report.totalMicros||
       report.rawFrameFNV!=spawnFrame||report.worldFNV!=0x3d3c7da5U||
       report.weaponWorldFNV!=0xc883cc79U||top!=0x40324299U||!bottom||!report.finalFNV||
       (!sdFont&&(bottom!=0xfad33665U||report.finalFNV!=0x7ecd9cedU))||
       report.hudStats.packReads!=72U||report.resourceHidden||
       EspAssetPack_isOpen()||!EspAssetPack_isResident()||
       !EspAssetPack_isMapFlashActive()||!ownersExact||
       !pack.ready||!pack.enabled||!pack.logicalOpens||
       !pack.residentReuses||pack.physicalOpens||pack.validationPasses)return false;
    sample={report.totalMicros,pack.physicalReads,pack.rangeCacheHits,
        pack.rangeCacheStores,pack.entryCacheHits,report.finalFNV,bottom,sdFont};
    return true;
}
bool sameCachePixels(const CacheWitness& a,const CacheWitness& b){
    return a.frame==b.frame&&a.bottom==b.bottom&&a.sdFont==b.sdFont;
}
__attribute__((noinline)) bool cacheAdmission(Context& c){
    if(!exact(c)||exactCache(c)||EspAssetPack_isOpen()||EspAssetPack_isResident()||
       EspAssetPack_isMapFlashActive()||EspAssetPack_isSourceProbeActive()||
       !EspNativeFontSd_cydTestIdle())return false;
    const auto heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const auto suppressed=EspNativeGameplayPresentGate_suppressedCount();
    CacheWitness phases[4]{};
    EspAssetPackResidentStats owner{};
    EspAssetPackMapFlashStats flash{};
    const bool began=EspAssetPack_residentBegin()!=0;
    EspAssetPack_residentGetStats(&owner);
    EspAssetPack_mapFlashGetStats(&flash);
    const auto heapOwned=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    bool ok=began&&owner.ready&&owner.ownerBytes>0U&&
        heapBefore>=heapOwned&&heapBefore-heapOwned>=owner.ownerBytes&&
        flash.active&&flash.verified&&flash.currentMapId==ESP_MAP_ID_INTRO&&
        !EspAssetPack_isOpen()&&!EspAssetPack_isResidentLargeRangeEnabled()&&
        exactCache(c)&&!exact(c); // the idle oracle must reject this active owner
    if(ok)ok=cacheFrame(c,phases[0],0U)&&phases[0].stores>0U&&
        cacheFrame(c,phases[1],1U)&&phases[1].hits>0U&&phases[1].entryHits>0U&&
        sameCachePixels(phases[0],phases[1])&&!EspAssetPack_isResidentLargeRangeEnabled();
    if(ok){
        const auto beforeLarge=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        ok=EspAssetPack_residentLargeRangeBegin()&&EspAssetPack_isResidentLargeRangeEnabled()&&
            !EspAssetPack_isOpen()&&heap_caps_get_free_size(MALLOC_CAP_8BIT)==beforeLarge&&
            cacheFrame(c,phases[2],2U)&&cacheFrame(c,phases[3],3U)&&
            sameCachePixels(phases[0],phases[2])&&sameCachePixels(phases[0],phases[3])&&
            phases[3].hits>0U&&phases[3].entryHits>0U&&EspAssetPack_isResidentLargeRangeEnabled();
    }
    // Flash admits the production SD font override; it owns a separate File.
    // Always return BOTH owners, even on a failed render/guard.
    if(EspAssetPack_isOpen())EspAssetPack_close();
    const auto heapFontLive=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    EspNativeFontSd_suspend();
    const auto heapFontClosed=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const bool ended=EspAssetPack_residentEnd()!=0;
    const auto heapAfter=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    Serial.printf("[RES60P84] RELEASE fontIdle=%u heapFont=%lu/%lu cacheEnded=%u heap=%lu/%lu/%lu\n",
        (unsigned)EspNativeFontSd_cydTestIdle(),(unsigned long)heapFontLive,(unsigned long)heapFontClosed,
        (unsigned)ended,(unsigned long)heapBefore,(unsigned long)heapOwned,(unsigned long)heapAfter);
    if(!ended||EspAssetPack_isOpen()||EspAssetPack_isResident()||
       EspAssetPack_isMapFlashActive()||EspAssetPack_isResidentLargeRangeEnabled()||
       !EspNativeFontSd_cydTestIdle()||heapAfter!=heapBefore||!exact(c)||exactCache(c)){
        c.unsafe=true;
        Serial.printf("[CYDTEST] RES60-CACHE-RELEASE FAIL heap=%lu/%lu/%lu ended=%u\n",
            (unsigned long)heapBefore,(unsigned long)heapOwned,(unsigned long)heapAfter,(unsigned)ended);
        return false;
    }
    if(!ok||EspNativeGameplayPresentGate_suppressedCount()!=suppressed||
       EspRes60Layout_fnv(PlatformVideo_framebuffer(),PlatformVideo_framebufferSizeBytes())!=phases[0].frame)
        return false;
    // Restore the independently measured PAK-font baseline after returning
    // to the original SD backing. Compose only, never touch the physical LCD.
    EspNativeGameplayFrameHDReport restored{};
    if(!EspNativeGameplayFrame_renderResidentHD(&c.fixture.inventory,0U,&restored)||
       restored.finalPresented||restored.presentMicros||
       restored.rawFrameFNV!=spawnFrame||restored.worldFNV!=0x3d3c7da5U||
       restored.weaponWorldFNV!=0xc883cc79U||restored.finalFNV!=0x7ecd9cedU||
       bandFNV(PlatformVideo_framebuffer(),0)!=0x40324299U||
       bandFNV(PlatformVideo_framebuffer(),ESP_RES60_HUD_BOTTOM_Y)!=0xfad33665U||
       !EspNativeFontSd_cydTestIdle()||EspAssetPack_isOpen()||EspAssetPack_isResident()||
       EspAssetPack_isMapFlashActive()||!exact(c)||
       heap_caps_get_free_size(MALLOC_CAP_8BIT)!=heapBefore||
       EspNativeGameplayPresentGate_suppressedCount()!=suppressed)return false;
    Serial.printf("[CYDTEST] RES60-CACHE PASS hdCache=flash-resident hdCachePhases=4 hdCacheFont=%s hdCacheTop=40324299 hdCacheBottom=%08lx hdCacheFrame=%08lx hdCacheFrameRepeat=%08lx/%08lx/%08lx/%08lx hdCacheRestore=7ecd9ced hdCacheFontIdle=1 hdCacheOwner=%lu hdCacheHeap=%lu/%lu/%lu hdCacheUs=%lu/%lu/%lu/%lu hdCacheReads=%lu/%lu/%lu/%lu hdCacheHits=%lu/%lu/%lu/%lu hdCacheColdStores=%lu hdCacheWarmEntry=%lu/%lu hdCacheLargeDelta=0 hdCachePresent=0 hdCacheReleased=1\n",
        phases[0].sdFont?"SD":"PAK",(unsigned long)phases[0].bottom,(unsigned long)phases[0].frame,
        (unsigned long)phases[0].frame,(unsigned long)phases[1].frame,(unsigned long)phases[2].frame,(unsigned long)phases[3].frame,
        (unsigned long)owner.ownerBytes,(unsigned long)heapBefore,(unsigned long)heapOwned,(unsigned long)heapAfter,
        (unsigned long)phases[0].us,(unsigned long)phases[1].us,(unsigned long)phases[2].us,(unsigned long)phases[3].us,
        (unsigned long)phases[0].reads,(unsigned long)phases[1].reads,(unsigned long)phases[2].reads,(unsigned long)phases[3].reads,
        (unsigned long)phases[0].hits,(unsigned long)phases[1].hits,(unsigned long)phases[2].hits,(unsigned long)phases[3].hits,
        (unsigned long)phases[0].stores,(unsigned long)phases[1].entryHits,(unsigned long)phases[3].entryHits);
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
    const auto baseWorldAfter=hudWorldFNV(PlatformVideo_framebuffer());
    const auto baseFrameAfter=EspRes60Layout_fnv(PlatformVideo_framebuffer(),PlatformVideo_framebufferSizeBytes());
    WeaponWitness weapon{};
    if(!weaponOverlay(c,weapon))return CYD_TEST_FAIL;
    ResourceWitness resource{};
    if(!resourceProjection(c,weapon,resource))return CYD_TEST_FAIL;
    FullTurnWitness hdTurn{};
    if(!fullTurnProjection(c,hdTurn)||!fullMoveProjection(c)||!cacheAdmission(c))return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] RES60-ENTRY PASS map=1 source=header entry=real arenaFNV=c3882516 pending=0 turn=64/128/64 move=904/872/904 turnCamera=560,1824 moveCamera=544,1776 seq=1/2 frame=%08lx/%08lx/%08lx/%08lx/%08lx owners=exact rollback=exact negative=2 gameplay=NOT_STARTED hud=base hudWorld=%08lx/%08lx hudTop=%08lx hudBottom=%08lx hudFrame=%08lx/%08lx hudNegative=2 hudDirty=pending hudPack=closed hudReads=%lu hudOwner=retained hudPaint=consumed hudRepaint=exact hudOwnerNegative=2 weapon=idle weaponLogical=%u weaponActual=%u weaponAnchor=%d,%d weaponPixels=%lu weaponReads=%lu/%lu weaponWorld=%08lx/%08lx weaponFrame=%08lx/%08lx weaponHud=exact weaponNegative=2 weaponPack=closed publishRoute=native publishCompose=0 publishCount=1 publishNegative=2 publishSuppressed=0 composeUs=%lu publishUs=%lu presentUs=%lu resourceProjection=consumed resourceIndex=%lu resourceType=%lu resourcePixels=%lu resourceHidden=0/1/0 resourceRaw=8dad14a5/%08lx/8dad14a5 resourceWorld=3d3c7da5/%08lx/3d3c7da5 resourceFrame=7ecd9ced/%08lx/7ecd9ced resourceHud=exact resourceOwners=exact resourcePresent=2 resourceNegative=1 hdTurn=native hdTurnSeq=3 hdTurnAngle=64/128/64 hdTurnRaw=8dad14a5/4700f9f3/8dad14a5 hdTurnWorld=3d3c7da5/e48151f3/3d3c7da5 hdTurnWeapon=c883cc79/%08lx/c883cc79 hdTurnBottom=fad33665/%08lx/fad33665 hdTurnTop=40324299 hdTurnFrame=7ecd9ced/%08lx/7ecd9ced hdTurnOwners=exact hdTurnPresent=2 hdTurnUs=%lu hdInput=panel-mapped hdInputPanel=54,119 hdInputLogical=26,59 hdInputZones=13 hdInputSamples=28 hdInputNegative=7 hdInputBusy=1\n",
       (unsigned long)f[0],(unsigned long)f[1],(unsigned long)f[2],(unsigned long)f[3],(unsigned long)f[4],
       (unsigned long)world,(unsigned long)baseWorldAfter,
       (unsigned long)hud.topFNV,(unsigned long)hud.bottomFNV,(unsigned long)hudFrame,
       (unsigned long)baseFrameAfter,
       (unsigned long)hud.source.packReads,
       (unsigned)weapon.cold.logicalSprite,(unsigned)weapon.cold.actualSprite,
       (int)weapon.cold.anchorX,(int)weapon.cold.anchorY,
       (unsigned long)weapon.cold.pixelsWritten,(unsigned long)weapon.cold.packReads,
       (unsigned long)weapon.warm.packReads,(unsigned long)weapon.world[0],
       (unsigned long)weapon.world[1],(unsigned long)weapon.frame[0],(unsigned long)weapon.frame[1],
       (unsigned long)weapon.composeUs,(unsigned long)weapon.publishUs,(unsigned long)weapon.presentUs,
       (unsigned long)resource.index,(unsigned long)resource.type,(unsigned long)resource.pixels,
       (unsigned long)resource.raw,(unsigned long)resource.world,(unsigned long)resource.frame,
       (unsigned long)hdTurn.weaponWorld,(unsigned long)hdTurn.bottom,(unsigned long)hdTurn.full,(unsigned long)hdTurn.elapsed);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    // Never release a map underneath an unresolved native transaction.
    if(c.unsafe||!EspNativeGameplayMoveEvents_moveFrameQuiet())return 0;
    if(c.owns){
        if(!EspNativeGameplayWeapon_cydTestRelease())return 0;
        // Rootless native public present invalidates only pickup pixels.
        EspPickupMini_reset();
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
    const bool weaponIdle=EspNativeGameplayWeapon_cydTestIdle();
    const bool clean=!c.owns&&crateIdle&&weaponIdle&&heapAfter==c.heapBefore&&CydTestLive_unbootedIdle()&&CydTestLive_spawnOwnersIdle()&&
        noSession()&&!EspNativeGameplayInput_peek()->pending&&(!status||!status->active);
    Serial.printf("[CYDTEST] RES60-ENTRY-OWNER map=%u idle=%u root=none crateIdle=%u heapBefore=%lu heapAfter=%lu weaponIdle=%u\n",id,(unsigned)clean,(unsigned)crateIdle,(unsigned long)c.heapBefore,(unsigned long)heapAfter,(unsigned)weaponIdle);
    return clean;
}
}
// P84b CYD: the complete SD-backed regression plus cache/restore took
// 62.710..62.815 s with all functional and cleanup witnesses passing.
// Keep a bounded 90 s diagnostic budget only for this cumulative suite.
extern const CydTestSuite cydTestRes60EntrySuite={
    "res60_entry",1,90000U,setup,step,teardown,"RES60 ENTRY",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
