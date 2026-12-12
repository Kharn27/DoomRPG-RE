/* One original GOTO destination per cooperative step, real LCD; no arrival effects. */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "DoomRPG.h"
#include "Render.h"
#include "esp_asset_pack.h"
#include "esp_map_events.h"
#include "esp_map_script_state.h"
#include "esp_map_state.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_automap_state.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_store.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_root_state.h"
#include "esp_native_gameplay_session.h"
#include "esp_script_pose.h"
#include "esp_map_event_filter.h"
#include "esp_native_dynamic_line_render.h"
#include "platform_video_c_bridge.h"
#include <esp_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    EspNativeGameplayPlayerState player, afterPlayer;
    EspMapScriptStateSnapshot script, afterScript;
    Random_t rng;
    uint32_t world[4];
} PreviewBaseline;
typedef struct {
    CydTestLive live;
    PreviewBaseline* base;
    uint16_t cursor,raw,frames,targets,replaced,changed;
} PreviewCase;
static void* contextOwner;
static const uint8_t maps[]={8U,12U};
static int snapshotWorld(uint32_t out[4]) {
    const EspMapStateView* map = EspMapState_view();
    const EspMapLineStateView* lines = EspMapLineState_view();
    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();
    const EspMapAutomapStateView* automap = EspMapAutomapState_view();
    if (!map || !lines || !sprites || !automap) return 0;
    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;
    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;
    return 1;
}


static int p3eArrival(const EspScriptPoseTransaction* tx,
                      uint16_t* eventIndex, unsigned* eligible, uint8_t* gate) {
    EspMapEventRef ref;
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan plan;
    uint8_t flags, state;
    unsigned off;
    const uint16_t tile = (uint16_t)(((uint32_t)tx->afterView.viewY >> 6U)*32U +
                                    ((uint32_t)tx->afterView.viewX >> 6U));
    const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();
    *eventIndex = UINT16_MAX; *eligible = 0U; *gate = 0U;
    uint16_t expected=UINT16_MAX;
    /* Independent target witnesses from the original PAK census (P3a). */
    switch (tx->operand) {
    case 0x00800109U: expected=0U; break;
    case 0x00801c07U: expected=65U; break;
    case 0x00800115U: expected=1U; break;
    case 0x00401510U: expected=30U; break;
    case 0x00401d1eU: expected=37U; break;
    case 0x00400518U: expected=2U; break;
    default: break;
    }
    if (!player || tx->intent.arrivalRunFlags !=
        (tx->afterView.targetMapId==8U?0x8000040fU:0x1000040fU) ||
        !EspMapState_getTileFlags(tile, &flags)) return 0;
    *gate = (flags & ESP_MAP_TILE_EVENTS) != 0U;
    if (!EspMapEvents_findByTile(tile, &ref)) return !*gate && expected==UINT16_MAX;
    *eventIndex = ref.index;
    if (ref.index!=expected) return 0;
    if (!*gate) return 1;
    if (!EspMapEvents_describe(&ref,&descriptor) ||
        !EspMapScriptState_getEventState(ref.index,&state) ||
        !EspMapEventFilter_prepare(&descriptor,state,0U,tx->intent.arrivalRunFlags,
                                   player->keys,&plan)) return 0;
    for (off=0;off<descriptor.commandCount;++off) {
        EspMapEventCommandFilterResult filtered;
        uint8_t removed;
        if (!EspMapScriptState_isCommandRemoved(descriptor.firstCommandIndex+off,&removed) ||
            !EspMapEventFilter_evaluate(&descriptor,&plan,off,removed,&filtered)) return 0;
        if (filtered.decision==ESP_MAP_EVENT_COMMAND_ELIGIBLE) ++*eligible;
    }
    return 1;
}

static int p3ePaint(uint32_t* viewport) {
    EspNativeGameplayFrameStats stats;
    Render_t* render=EspNativeRootOwners_live()->render;
    if (!render || !EspNativeDynamicLineRender_renderAmbient(render,&stats) ||
        !stats.active || !stats.finalPresented || !stats.viewportAfterSpritesFNV ||
        !stats.frameAfterFNV || EspAssetPack_isOpen()) return 0;
    *viewport=stats.viewportAfterSpritesFNV;
    return 1;
}

static int p3eSame(const EspPlayerViewState* view,
                   const EspNativeGameplayTurnState* turn) {
    return EspPlayerView_view() && EspNativeGameplayDispatch_view() &&
           !memcmp(view,EspPlayerView_view(),sizeof(*view)) &&
           !memcmp(turn,EspNativeGameplayDispatch_view(),sizeof(*turn));
}


static int exact(PreviewCase* c){
    PreviewBaseline* b=c->base;
    uint32_t now[4];
    Render_t* render=EspNativeRootOwners_live()->render;
    return b&&render&&!render->shapeData&&!render->mediaTexels&&
        Esp32PlatformVideo_framebufferSizeBytes()==38400U&&
        !EspAssetPack_isOpen()&&!EspNativeGameplayDialog_isActive()&&
        !EspNativeGameplayStore_isActive()&&!EspNativeGameplayStore_closePending()&&
        !memcmp(&b->rng,EspNativeProcessRng_live(),sizeof(b->rng))&&
        snapshotWorld(now)&&!memcmp(now,b->world,sizeof(now))&&
        EspNativeGameplayPlayerState_snapshot(&b->afterPlayer)&&
        !memcmp(&b->player,&b->afterPlayer,sizeof(b->player))&&
        EspMapScriptState_snapshot(&b->afterScript)&&
        !memcmp(&b->script,&b->afterScript,sizeof(b->script))&&
        CydTestFixture_matchesResidentRuntime(&c->live.source);
}
static CydTestResult setup(void* p,uint8_t id){
    PreviewCase* c=(PreviewCase*)p;
    if(!id||id>sizeof(maps)||c->live.owns||c->base)return CYD_TEST_FAIL;
    c->cursor=c->raw=c->frames=c->targets=c->replaced=c->changed=0;
    return CydTestLive_begin(&c->live,maps[id-1U],(uint32_t)(esp_timer_get_time()/1000LL))
        ?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static CydTestResult step(void* p,uint8_t id){
    PreviewCase* c=(PreviewCase*)p;
    if(!id||id>sizeof(maps))return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1U];
    const CydTestResult status=CydTestLive_poll(&c->live);
    if(status!=CYD_TEST_PASS)return status;
    if(!c->base){
        c->base=(PreviewBaseline*)calloc(1,sizeof(*c->base));
        if(!c->base||!EspNativeGameplayPlayerState_snapshot(&c->base->player)||
           !EspMapScriptState_snapshot(&c->base->script)||!snapshotWorld(c->base->world))return CYD_TEST_FAIL;
        c->base->rng=*EspNativeProcessRng_live();
        if(!exact(c))return CYD_TEST_FAIL;
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-PREVIEW BEGIN map=%u session=1 framebuffer=38400 entry=real audio=not-serviced checkpoint=none baselineBytes=%u\n", "[CYDTEST] W1 1017 %u %u !\n"),
            (unsigned)map,(unsigned)sizeof(*c->base));
        return CYD_TEST_AGAIN;
    }
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!runtime||!exact(c))return CYD_TEST_FAIL;
    while(c->cursor<runtime->byteCodeCount){
        EspMapByteCode bc;
        const uint16_t global=c->cursor++;
        if(!EspMapRuntime_getByteCode(global,&bc))return CYD_TEST_FAIL;
        if(bc.id!=1U)continue;
        EspScriptPoseTransaction tx;
        uint32_t beforeFNV,destFNV,restoredFNV;
        uint16_t eventIndex;
        unsigned eligible;
        uint8_t gate;
        if(!EspScriptPose_begin(&tx)||!EspScriptPose_stage(&tx,bc.arg1))return CYD_TEST_FAIL;
        ++c->raw;
        if(map==8U&&global==86U){
            if(bc.arg1!=0x00800108U||c->cursor!=87U||
               !EspMapRuntime_getByteCode(c->cursor,&bc)||bc.id!=1U||
               bc.arg1!=0x00801c07U||!EspScriptPose_stage(&tx,bc.arg1))return CYD_TEST_FAIL;
            ++c->cursor;++c->raw;++c->replaced;
        }
        if(!p3eSame(&tx.beforeView,&tx.beforeTurn)||!p3ePaint(&beforeFNV)||
           !EspScriptPose_commit(&tx))return CYD_TEST_FAIL;
        const int painted=p3eSame(&tx.afterView,&tx.afterTurn)&&
            p3eArrival(&tx,&eventIndex,&eligible,&gate)&&p3ePaint(&destFNV)&&
            p3eSame(&tx.afterView,&tx.afterTurn);
        const int rolled=EspScriptPose_rollback(&tx)&&p3eSame(&tx.beforeView,&tx.beforeTurn);
        if(!painted||!rolled||!p3ePaint(&restoredFNV)||!exact(c))return CYD_TEST_FAIL;
        ++c->frames;
        if(eventIndex!=UINT16_MAX)++c->targets;
        if(beforeFNV!=destFNV)++c->changed;
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-PREVIEW FRAME map=%u global=%u operand=%08lx tile=%u flags=%08lx event=%u gate=%u eligible=%u viewport=%08lx/%08lx/%08lx poseRollback=exact\n", "[CYDTEST] W1 1018 %u %u %08lx %u %08lx %u %u %u %08lx %08lx %08lx !\n"),
            (unsigned)map,(unsigned)global,(unsigned long)tx.operand,
            (unsigned)(((uint32_t)tx.afterView.viewY>>6U)*32U+((uint32_t)tx.afterView.viewX>>6U)),
            (unsigned long)tx.intent.arrivalRunFlags,(unsigned)eventIndex,(unsigned)gate,eligible,
            (unsigned long)beforeFNV,(unsigned long)destFNV,(unsigned long)restoredFNV);
        return CYD_TEST_AGAIN;
    }
    if(c->raw!=(map==8U?15U:45U)||c->frames!=(map==8U?14U:45U)||
       c->targets!=3U||c->replaced!=(map==8U?1U:0U)||!c->changed)return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-PREVIEW PASS map=%u raw=%u destinations=%u replaced=%u targetEvents=%u changedViews=%u presentations=%u owners=exact arrival=classified-only immutable=1\n", "[CYDTEST] W1 1019 %u %u %u %u %u %u %u !\n"),
        (unsigned)map,(unsigned)c->raw,(unsigned)c->frames,(unsigned)c->replaced,
        (unsigned)c->targets,(unsigned)c->changed,(unsigned)(3U*c->frames));
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    PreviewCase* c=(PreviewCase*)p;
    free(c->base);c->base=NULL;
    const int ok=CydTestLive_release(&c->live);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=sizeof(maps)?(unsigned)maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, PreviewCase, contextOwner, setup, step, teardown)
const CydTestSuite cydTestScriptPreviewSuite={
    "scripts_preview",2U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS PREVIEW",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
#endif
