#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include <stdio.h>
#include "esp_native_gameplay_hd_navigation.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_frame_hd.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_res60_input.h"
#include "platform_touch_events.h"

static int allowed(uint8_t action) {
    return action==ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT||
        action==ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT||
        action==ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD||
        action==ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK||
        action==ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT||
        action==ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT;
}
static void onHDTap(int16_t px,int16_t py,uint16_t pressure,uint16_t rawX,uint16_t rawY) {
    int x,y;
    EspNativeGameplayTouchHit hit;
    (void)pressure;(void)rawX;(void)rawY;
    if(!EspNativeGameplaySession_isHDPrimed()||
       !EspRes60Input_mapPanel(px,py,&x,&y)||
       EspNativeGameplayInput_classify(x,y,&hit)!=ESP_NATIVE_GAMEPLAY_INPUT_OK)return;
    if(!allowed(hit.action)&&hit.action!=ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN){
        printf("[RES60P86] INPUT-DEFER action=%s mutation=no\n",EspNativeGameplayInput_actionName(hit.action));
        return;
    }
    if(EspNativeGameplayInput_route(&hit,x,y)==ESP_NATIVE_GAMEPLAY_INPUT_OK)
        printf("[RES60P86] TAP panel=%d,%d logical=%d,%d seq=%lu action=%s\n",
            px,py,x,y,(unsigned long)EspNativeGameplayInput_peek()->sequence,
            EspNativeGameplayInput_actionName(hit.action));
}
int EspNativeHDNavigation_start(void) {
    if(!EspNativeGameplaySession_isHDPrimed()||!EspEntityDefTypeCatalog_isReady()||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerResources_moveFrameQuiet()||
       !EspNativeGameplayMoveEvents_moveFrameQuiet())return 0;
    PlatformInput_requireFreshTapAfterRelease();
    PlatformInput_setTapCallback(onHDTap);
    printf("[RES60P86] NAV-READY root=real cache=retained callback=physical dispatch=TURN+MOVE modal=deferred exit=MENU\n");
    return 1;
}
void EspNativeHDNavigation_stop(void) {
    PlatformInput_setTapCallback(NULL);
    PlatformInput_requireFreshTapAfterRelease();
}
static int repaint(const CydTestLive* session,EspNativeGameplayFrameHDReport* frame) {
    return EspNativeGameplayFrame_renderResidentHD(&session->source.inventory,1U,frame)&&
        frame->finalPresented==1U;
}
int EspNativeHDNavigation_service(const CydTestLive* session) {
    EspNativeGameplayInputState intent;
    EspPlayerViewState before,after;
    EspNativeGameplayFrameHDReport frame;
    EspNativeGameplayDispatchStatus status;
    if(!session||!session->owns||!EspNativeGameplaySession_isHDPrimed()||
       !EspNativeGameplayPlayerResources_moveFrameQuiet()||
       !EspNativeGameplayMoveEvents_moveFrameQuiet())return 0;
    const EspNativeGameplayInputStatus input=EspNativeGameplayInput_consume(&intent);
    if(input==ESP_NATIVE_GAMEPLAY_INPUT_EMPTY)return 1;
    if(input!=ESP_NATIVE_GAMEPLAY_INPUT_OK)return 0;
    if(intent.action==ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN)return 2;
    if(intent.action==ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT||
       intent.action==ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT){
        EspNativeGameplayTurnState turnBefore,turnAfter;
        EspNativeGameplayDispatchResult result;
        status=EspNativeGameplayDispatch_prepareTurn(&intent,&before,&after,&turnBefore,&turnAfter,&result);
        if(status!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED)return 0;
        if(EspNativeGameplayDispatch_commitTurn(&before,&after,&turnBefore,&turnAfter,&result)
            !=ESP_NATIVE_GAMEPLAY_DISPATCH_OK)return 0;
        if(!repaint(session,&frame)){
            if(EspNativeGameplayDispatch_rollbackTurn(&after,&before,&turnAfter,&turnBefore,&result)
               !=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK||!repaint(session,&frame))return 0;
            printf("[RES60P86] TURN-ROLLBACK seq=%lu frame=%08lx\n",
                (unsigned long)intent.sequence,(unsigned long)frame.finalFNV);
            return 1;
        }
        printf("[RES60P86] TURN seq=%lu angle=%u->%u frame=%08lx us=%lu\n",
            (unsigned long)intent.sequence,result.angleBefore,result.angleAfter,
            (unsigned long)frame.finalFNV,(unsigned long)frame.totalMicros);
        return 1;
    }
    if(!allowed(intent.action))return 0;
    {
        EspNativeGameplayMoveResult result;
        EspNativeGameplayPlayerResourcesSnapshot resources,projected;
        EspNativeGameplayPlayerState playerBefore;
        status=EspNativeGameplayDispatch_prepareMove(&intent,&before,&after,&result);
        if(status==ESP_NATIVE_GAMEPLAY_DISPATCH_COLLISION_BLOCKED){
            printf("[RES60P86] MOVE-BLOCKED seq=%lu tile=%u->%u type=%u mutation=no\n",
                (unsigned long)intent.sequence,result.sourceTile,result.destTile,result.blockerType);
            return 1;
        }
        const char* defer=NULL;
        if(status!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED)defer="dispatch";
        else if(!EspNativeGameplayMoveEvents_hdQuietStep(&result,&after))defer="event";
        else if(!EspNativeGameplayPlayerResources_hdAdmitTile(result.destTile))defer="contact";
        if(defer){
            printf("[RES60P86] MOVE-DEFER seq=%lu tile=%u->%u reason=%s status=%d mutation=no\n",
                (unsigned long)intent.sequence,result.sourceTile,result.destTile,defer,(int)status);
            return 1;
        }
        if(!EspNativeGameplayPlayerResources_snapshot(&resources)||
           !EspNativeGameplayPlayerState_snapshot(&playerBefore))return 0;
        status=EspNativeGameplayDispatch_commitMove(&before,&after,&result);
        if(status==ESP_NATIVE_GAMEPLAY_DISPATCH_DEFERRED)return 1;
        if(status!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK)return 0;
        const int applied=EspNativeGameplayPlayerResources_applyHDMove(&before,&after,&resources,&projected);
        if(!applied||!EspNativeGameplayFrame_renderResidentMoveHD(&session->source.inventory,&before,&after,
               &projected,1U,&frame)||frame.finalPresented!=1U||
           !EspNativeGameplayPlayerResources_finishHDMove(&before,&after,&projected)){
            if(EspNativeGameplayDispatch_rollbackMove(&after,&before,&result)
                !=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK||
               !EspNativeGameplayPlayerState_restore(&playerBefore)||
               !EspNativeGameplayPlayerResources_restore(&resources)||
               !repaint(session,&frame))return 0;
            printf("[RES60P86] MOVE-ROLLBACK seq=%lu frame=%08lx reason=%s player=%08lx\n",
                (unsigned long)intent.sequence,(unsigned long)frame.finalFNV,
                applied?"render-or-lease":"contact-apply",(unsigned long)EspNativeGameplayPlayerState_fingerprint());
            return 1;
        }
        if(projected.consumedCount!=resources.consumedCount)
            printf("[RES60P86] PICKUP-COMMIT tile=%u count=%lu hidden=%lu player=%08lx feedback=deferred\n",
                result.destTile,(unsigned long)(projected.consumedCount-resources.consumedCount),
                (unsigned long)frame.resourceHidden,(unsigned long)EspNativeGameplayPlayerState_fingerprint());
        printf("[RES60P86] MOVE seq=%lu tile=%u->%u pos=%ld,%ld frame=%08lx us=%lu\n",
            (unsigned long)intent.sequence,result.sourceTile,result.destTile,
            (long)after.viewX,(long)after.viewY,(unsigned long)frame.finalFNV,
            (unsigned long)frame.totalMicros);
        return 1;
    }
}
#endif
