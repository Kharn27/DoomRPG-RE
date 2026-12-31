#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "esp_gc_script_entry_witness.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_script_state.h"
#include "esp_player_initial_tile.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_view_state.h"
#include "esp_player_facing_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "esp_asset_pack.h"
#include "platform_video_c_bridge.h"
#include <esp_timer.h>
#include <stdio.h>

typedef struct {
    CydTestLive live;
    uint32_t linkedBefore;
    uint8_t checked;
} ScriptSpriteCase;
static void* contextOwner;

static int capture(void* p,const EspPlayerSpawnState* spawn){
    ScriptSpriteCase* c=(ScriptSpriteCase*)p;
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    uint8_t state=255U;
    if(!spawn||spawn->targetMapId!=8U||spawn->tileIndex!=764U||
       spawn->angle!=0U||spawn->overrideUsed||
       spawn->spawnSource!=ESP_PLAYER_SPAWN_SOURCE_HEADER||
       !top||top->linkedCount!=214U||
       !EspMapScriptState_getEventState(53U,&state)||state!=0U||EspAssetPack_isOpen())return 0;
    c->linkedBefore=top->linkedCount;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-SPRITE BEFORE map=8 tile=764 angle=0 event=53 state=0 linked=214 override=no\n", "[CYDTEST] W1 1020 !\n"));
    return 1;
}
static int validate(void* p,const EspPlayerSpawnState* spawn){
    ScriptSpriteCase* c=(ScriptSpriteCase*)p;
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    const EspPlayerFinishRotationTileState* rotation=EspPlayerFinishRotationTile_view();
    const EspPlayerViewState* view=EspPlayerView_view();
    if(!spawn||spawn->targetMapId!=8U||!top||top->stateFNV1a!=0x19f40a1bU||
       !rotation||rotation->tileIndex!=764U||!rotation->eventFound||
       rotation->eventIndex!=53U||rotation->eventState!=1U||rotation->removedCommands||
       !view||view->tileEnterPending||view->facingRefreshPending||
       view->playerSetupPending||view->hudRefreshPending||
       !EspPlayerFacing_view()||!EspHudPostLoadClear_isReady()||EspAssetPack_isOpen()||
       !EspGcScriptEntry_validateSector7(c->linkedBefore))return 0;
    c->checked=1U;
    return 1;
}
static CydTestResult setup(void* p,uint8_t id){
    ScriptSpriteCase* c=(ScriptSpriteCase*)p;
    if(id!=1U||c->live.owns)return CYD_TEST_FAIL;
    c->checked=0;c->linkedBefore=0;
    return CydTestLive_beginObserved(&c->live,8U,
        (uint32_t)(esp_timer_get_time()/1000LL),capture,validate,c)
        ?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static CydTestResult step(void* p,uint8_t id){
    ScriptSpriteCase* c=(ScriptSpriteCase*)p;
    if(id!=1U||!c->checked)return CYD_TEST_FAIL;
    const CydTestResult status=CydTestLive_poll(&c->live);
    if(status!=CYD_TEST_PASS)return status;
    uint8_t state=255U;
    if(!Esp32PlatformVideo_framebuffer()||Esp32PlatformVideo_framebufferSizeBytes()!=38400U||
       !EspMapScriptState_getEventState(53U,&state)||state!=1U)return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-ACTIVE PASS map=8 session=1 immutable=1 framebuffer=38400 audio=not-serviced checkpoint=none\n", "[CYDTEST] W1 1021 !\n"));
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    ScriptSpriteCase* c=(ScriptSpriteCase*)p;
    const int ok=CydTestLive_release(&c->live);
    c->checked=0;c->linkedBefore=0;
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",id==1U?8U:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, ScriptSpriteCase, contextOwner, setup, step, teardown)
const CydTestSuite cydTestScriptSpriteSuite={
    "scripts_sprite",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS SPRITE",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
#endif
