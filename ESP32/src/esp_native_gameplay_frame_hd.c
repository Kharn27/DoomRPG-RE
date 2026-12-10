#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include "platform_video_config.h"  /* Resolve all derived RES60 guards before any dependent type. */
#include <string.h>
#include <stdio.h>
#include <esp_timer.h>
#include "esp_native_gameplay_frame_hd.h"
#include "esp_res60_layout.h"
#include "esp_res60_world_probe.h"
#include "esp_asset_pack.h"
#include "esp_hud_refresh_state.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_level_up.h"
#include "esp_native_gameplay_transition.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_native_gameplay_action_engine.h"
#include "esp_res60_hud.h"
#include "esp_res60_hud_retention.h"
#include "esp_native_bsp_visibility.h"
#include <stdlib.h>
#endif


static uint8_t busy;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
static EspRes60HudRetention bottomRetention;
#endif

static uint32_t worldFNV(const uint16_t* fb) {
    uint32_t hash=2166136261U;
    for(size_t i=ESP_RES60_WORLD_Y*ESP_RES60_WIDTH;
        i<ESP_RES60_HUD_BOTTOM_Y*ESP_RES60_WIDTH;++i){
        uint16_t pixel=fb[i];
        hash=(hash^(uint8_t)pixel)*16777619U;
        hash=(hash^(uint8_t)(pixel>>8U))*16777619U;
    }
    return hash;
}

static int publicationReady(uint8_t priming, struct Render_s* render) {
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if (render) return !EspNativeGameplayPresentGate_isArmed() &&
        !EspNativeTransitionPresentation_isLoadingActive() &&
        !EspNativeGameplayTransition_isWaitingStats() &&
        !EspNativeGameplayLevelUp_isActive() &&
        EspNativeResidentGameplay_ownsWorldPresent() &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        EspNativeGameplaySession_hdGameplayInventory()!=NULL;

#endif
    (void)render;
    return !EspNativeGameplayPresentGate_isArmed() &&
        !EspNativeTransitionPresentation_isLoadingActive() &&
        !EspNativeGameplayTransition_isWaitingStats() &&
        !EspNativeGameplayLevelUp_isActive() &&
        !EspNativeResidentGameplay_ownsWorldPresent() &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        (priming ? EspNativeGameplaySession_isHDPriming() :
                   (!EspNativeGameplaySession_canService() ||
                    EspNativeGameplaySession_isHDPrimed())) &&
        !EspNativeGameplaySession_isActive() &&
        !EspNativeGameplaySession_hasFailed() &&
        EspPickupMini_moveFrameQuiet() &&
        EspNativeGameplayMoveEvents_moveFrameQuiet();
}

static int resourceLeaseReady(const EspPlayerViewState* before,
    const EspPlayerViewState* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint) {
    if (!before && !after && !checkpoint)
        return EspNativeGameplayPlayerResources_moveFrameQuiet();
    return EspNativeGameplayPlayerResources_matchesPendingMove(before,after,checkpoint);
}

static int renderResidentHD(const EspBspInventory* inventory,
    const EspPlayerViewState* before, const EspPlayerViewState* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint,
    uint8_t publish, uint8_t priming, struct Render_s* render, uint8_t preview,
    const EspPlayerViewState* visual, EspNativeGameplayFrameHDReport* report) {
    uint16_t* fb=(uint16_t*)Esp32PlatformVideo_framebuffer();
    const size_t bytes=Esp32PlatformVideo_framebufferSizeBytes();
    const EspPlayerViewState* view=EspPlayerView_view();
    const EspNativeGameplayTurnState* turn=EspNativeGameplayDispatch_view();
    const EspNativeGameplayPlayerState* player=EspNativeGameplayPlayerState_view();
    const EspNativeGameplayHudState* retained=EspNativeGameplayHud_viewBase();
    EspNativeGameplayHudState live;
    EspRes60WorldProbeReport world;
    int64_t start, presentStart;
    int64_t worldEnd=0,weaponEnd=0,hudEnd=0,composeEnd=0;
#if DOOMRPG_RES60_P11_PROFILE
    int64_t hashesStart=0;
    uint32_t frameHashUs=0U;
#endif
    unsigned int suppressed;
    int ok=0;
    int reusedBottom=0;
    uint32_t hudEpoch=0U;

    if(report) memset(report,0,sizeof(*report));
    if(busy||!inventory||!report||publish>1U||priming>1U||
       (priming&&(publish||before||after||checkpoint||!EspAssetPack_isResident()||
                  !EspAssetPack_isMapFlashActive()))||!fb||
       bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!view||!player||!retained||
       view->viewAngle<0||view->viewAngle>255||
       view->viewAngle!=view->destAngle||(view->viewAngle&63)!=0||
       !EspNativeGameplayDispatch_isReady()||!turn||turn->destAngle!=(uint8_t)view->viewAngle||
       !EspNativeGameplayHud_isReady()||!EspHudRefresh_isPaintConsumed()||
       EspAssetPack_isOpen()||!publicationReady(priming,render)||
       !resourceLeaseReady(before,after,checkpoint)||
       !EspNativeGameplayHud_snapshotLive(retained,player,
          (uint8_t)view->viewAngle,&live)||
       live.model.targetMapId!=view->targetMapId||
       live.model.gameplayLoadMapId!=view->gameplayLoadMapId)return 0;

    busy=1U;
    start=esp_timer_get_time();
    suppressed=EspNativeGameplayPresentGate_suppressedCount();
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    hudEpoch=render?EspRes60Hud_residentEpoch():0U;
    const int retainBottom=EspRes60Hud_canRetainBottom(&bottomRetention,fb,hudEpoch,&live.model);
    /* Any unsuccessful compose loses its witness. */
    bottomRetention.epoch=0U;
#endif
    memset(&world,0,sizeof(world));
    const EspNativeGameplayResourceMoveLease moveLease={before,after,checkpoint};
    int rendered;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(visual){
        if(!render||!publish||!preview||priming)goto done;
        if(visual->viewAngle!=view->viewAngle){
            if(before||after||checkpoint)goto done;
            rendered=EspRes60WorldProbe_renderResidentVisualPose(fb,bytes,inventory,visual,&world);
        }else
            rendered=EspRes60WorldProbe_renderResidentVisualMove(fb,bytes,inventory,visual,
                        before?&moveLease:NULL,&world);
    }else
#endif
    {
        if(visual)goto done;
        rendered=before?EspRes60WorldProbe_renderResidentPlayerMove(fb,bytes,inventory,&moveLease,&world):
                        EspRes60WorldProbe_renderResidentPlayerProjected(fb,bytes,inventory,&world);
    }
    if(!rendered||
       world.raster.visibleColumns!=ESP_RES60_WIDTH||EspAssetPack_isOpen())goto done;
    worldEnd=esp_timer_get_time();
    report->wallPixels=world.raster.wallPixels;
    report->spriteDraws=world.billboards.draws;
    report->spritePixels=world.billboards.pixels;
    report->spritePackReads=world.billboards.packReads;
    report->resourceHidden=world.billboards.resourceHidden;
    report->resourceIndexPlusOne=world.billboards.resourceIndexPlusOne;
    report->resourceType=world.billboards.resourceType;
    report->resourcePixels=world.billboards.resourcePixels;
#if DOOMRPG_RES60_P11_PROFILE
    hashesStart=esp_timer_get_time();
#endif
    report->rawFrameFNV=render?EspRes60Layout_rawPreviewFNV(fb,bytes):EspRes60Layout_fnv(fb,bytes);
    report->worldFNV=worldFNV(fb);
#if DOOMRPG_RES60_P11_PROFILE
    frameHashUs=(uint32_t)(esp_timer_get_time()-hashesStart);
#endif
    if(!EspNativeGameplayWeapon_renderHD(fb,bytes,live.model.weapon,
       live.model.weaponsPresent,&report->weapon)||EspAssetPack_isOpen()||
       (live.model.weaponsPresent&&!report->weapon.drawn)||
       (!live.model.weaponsPresent&&!report->weapon.skipped))goto done;
    report->weaponWorldFNV=worldFNV(fb);
    weaponEnd=esp_timer_get_time();
    int hudOk;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(retainBottom && hudEpoch==EspRes60Hud_residentEpoch() &&
       EspRes60Hud_bottomFNV(fb)==bottomRetention.bottomFNV){
        hudOk=EspRes60Hud_composeTop(fb,bytes,&report->hudStats);
        reusedBottom=hudOk && EspRes60Hud_bottomFNV(fb)==bottomRetention.bottomFNV;
        if(!reusedBottom)goto done;
    }else
#endif
    hudOk=EspNativeGameplayHud_repaintLive(retained,player,(uint8_t)view->viewAngle,
       &report->hudStats)==ESP_NATIVE_GAMEPLAY_HUD_OK;
    if(!hudOk||EspAssetPack_isOpen()||
       worldFNV(fb)!=report->weaponWorldFNV||!publicationReady(priming,render)||
       !resourceLeaseReady(before,after,checkpoint)||
       EspNativeGameplayPresentGate_suppressedCount()!=suppressed)goto done;
    report->finalFNV=EspRes60Layout_fnv(fb,bytes);
    if(!report->finalFNV)goto done;
    hudEnd=esp_timer_get_time();
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(render && hudEpoch==EspRes60Hud_residentEpoch())
        EspRes60Hud_rememberBottom(&bottomRetention,fb,hudEpoch,&live.model);
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if (render && publish && !preview) {
        EspNativeBspVisibilityState* visibility=malloc(sizeof(*visibility));
        if(!visibility)goto done;
        uint16_t lines=0,sprites=0;
        const int visible=EspNativeBspVisibility_buildForView(render,view,visibility) &&
            EspNativeBspVisibility_publishAutomap(visibility,&lines,&sprites);
        free(visibility);
        if(!visible)goto done;
    }
    if(render && publish){
        if(!preview)EspNativeGameplayActionEngine_markFreshFrame();
        EspPickupMini_markFreshFrame();
    }
#endif
    (void)preview;
    composeEnd=esp_timer_get_time();
    if(publish){
        presentStart=esp_timer_get_time();
        /* Real native public facade, not a diagnostic TFT call. With no
         * resident world-present lease, its existing ActionEngine path
         * passes the completed framebuffer to the physical presenter. */
        if(!Esp32PlatformVideo_present()||
           EspNativeGameplayPresentGate_suppressedCount()!=suppressed||
           (!render && EspRes60Layout_fnv(fb,bytes)!=report->finalFNV)||
           !resourceLeaseReady(before,after,checkpoint))goto done;
        report->presentMicros=(uint32_t)(esp_timer_get_time()-presentStart);
        report->finalPresented=1U;
        if(render)report->finalFNV=EspRes60Layout_fnv(fb,bytes);
    }
    ok=1;
done:
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(!ok)bottomRetention.epoch=0U;
#endif
    report->totalMicros=(uint32_t)(esp_timer_get_time()-start);
    busy=0U;
    if(ok&&render&&publish){
        printf("[RES60P92C] FRAME preview=%u angle=%u worldUs=%lu weaponUs=%lu hudUs=%lu composeUs=%lu presentUs=%lu totalUs=%lu reads=%u hudRetained=%u hudEpoch=%lu final=%08lx"
#if DOOMRPG_RES60_P11_PROFILE
            " planesUs=%lu rayStageUs=%lu raysUs=%lu rawHashUs=%lu wallUs=%lu spritePlanUs=%lu spriteDrawUs=%lu worldHashUs=%lu frameHashUs=%lu spriteReads=%lu spriteLoads=%lu"
#endif
            "\n",
            (unsigned)preview,(unsigned)(visual?visual->viewAngle:view->viewAngle),
            (unsigned long)(worldEnd-start),(unsigned long)(weaponEnd-worldEnd),
            (unsigned long)(hudEnd-weaponEnd),(unsigned long)(composeEnd-hudEnd),
            (unsigned long)report->presentMicros,(unsigned long)report->totalMicros,
            (unsigned)report->hudStats.packReads,(unsigned)reusedBottom,
            (unsigned long)hudEpoch,(unsigned long)report->finalFNV
#if DOOMRPG_RES60_P11_PROFILE
            ,(unsigned long)world.planesUs,
            (unsigned long)(world.p3Us>=world.planesUs?world.p3Us-world.planesUs:0U),
            (unsigned long)world.raster.raysUs,(unsigned long)world.raster.hashUs,
            (unsigned long)world.textureUs,(unsigned long)world.spritePlanUs,
            (unsigned long)world.spriteDrawUs,(unsigned long)world.worldHashUs,
            (unsigned long)frameHashUs,(unsigned long)world.billboards.packReads,
            (unsigned long)world.billboards.frameLoads
#endif
            );
    }
    return ok;
}

int EspNativeGameplayFrame_renderResidentHD(const EspBspInventory* inventory,
    uint8_t publish, EspNativeGameplayFrameHDReport* report) {
    return renderResidentHD(inventory,NULL,NULL,NULL,publish,0U,NULL,0U,NULL,report);
}

int EspNativeGameplayFrame_primeSessionHD(const EspBspInventory* inventory,
    EspNativeGameplayFrameHDReport* report) {
    return renderResidentHD(inventory,NULL,NULL,NULL,0U,1U,NULL,0U,NULL,report);
}

int EspNativeGameplayFrame_renderResidentMoveHD(const EspBspInventory* inventory,
    const EspPlayerViewState* before, const EspPlayerViewState* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint,
    uint8_t publish, EspNativeGameplayFrameHDReport* report) {
    if (!before || !after || !checkpoint) {
        if (report) memset(report,0,sizeof(*report));
        return 0;
    }
    return renderResidentHD(inventory,before,after,checkpoint,publish,0U,NULL,0U,NULL,report);
}
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
static int renderLiveHD(struct Render_s* render,uint8_t angle,
    uint8_t publish,uint8_t preview,const EspPlayerViewState* visual,EspNativeGameplayFrameStats* stats) {
    if(!stats)return 0;
    memset(stats,0,sizeof(*stats));
    const EspBspInventory* inventory=EspNativeGameplaySession_hdGameplayInventory();
    const EspPlayerViewState* view=EspPlayerView_view();
    if(!inventory||!render||!view||view->viewAngle!=angle)return 0;
    EspNativeGameplayPlayerResourcesSnapshot checkpoint;
    EspNativeGameplayResourceMoveLease lease={0};
    if(!EspNativeGameplayPlayerResources_moveFrameQuiet() &&
       !EspNativeGameplayPlayerResources_borrowHDMove(&lease,&checkpoint))return 0;
    const uint16_t* fb=(const uint16_t*)Esp32PlatformVideo_framebuffer();
    if(!fb)return 0;
    stats->frameBeforeFNV=EspRes60Layout_fnv(fb,ESP_RES60_FRAMEBUFFER_BYTES);
    EspNativeGameplayFrameHDReport hd;
    if(!renderResidentHD(inventory,lease.before,lease.after,lease.checkpoint,
         publish,0U,render,preview,visual,&hd))return 0;
    stats->worldFrameFNV=hd.rawFrameFNV;
    stats->frameAfterFNV=hd.finalFNV;
    stats->viewportAfterWorldFNV=hd.worldFNV;
    stats->viewportAfterSpritesFNV=hd.weaponWorldFNV;
    stats->wallPixels=hd.wallPixels;
    stats->spriteDraws=hd.spriteDraws;
    stats->spritePixels=hd.spritePixels;
    stats->spritePackReads=hd.spritePackReads;
    stats->hudPackReads=hd.hudStats.packReads;
    stats->hudPixels=hd.hudStats.pixelsWritten;
    stats->presentMicros=hd.presentMicros;
    stats->totalMicros=hd.totalMicros;
    stats->angle=angle;
    stats->worldRouteNoPresent=1U;
    stats->finalPresented=hd.finalPresented;
    stats->active=1U;
    return 1;
}
int EspNativeGameplayFrame_renderLiveHD(struct Render_s* render,uint8_t angle,
    uint8_t publish,uint8_t preview,EspNativeGameplayFrameStats* stats) {
    return renderLiveHD(render,angle,publish,preview,NULL,stats);
}
int EspNativeGameplayFrame_renderLiveHDVisualMove(struct Render_s* render,
    const EspPlayerViewState* visual,EspNativeGameplayFrameStats* stats) {
    if(!visual||visual->viewAngle<0||visual->viewAngle>255)return 0;
    return renderLiveHD(render,(uint8_t)visual->viewAngle,1U,1U,visual,stats);
}
int EspNativeGameplayFrame_renderLiveHDVisualPose(struct Render_s* render,
    const EspPlayerViewState* visual,uint8_t settledAngle,EspNativeGameplayFrameStats* stats) {
    if(!visual||(visual->viewAngle&63)==0||
       !EspNativeGameplayPlayerResources_moveFrameQuiet())return 0;
    return renderLiveHD(render,settledAngle,1U,1U,visual,stats);
}
#endif
#endif
