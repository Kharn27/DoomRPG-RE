#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "esp_native_root_state.h"
#include "Render.h"
#include "engine_metrics.h"
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_asset_pack.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_legacy_asset_source.h"
#include "esp_legacy_prerender_startup.h"
#include "esp_render_startup_bridge.h"
#include "esp_legacy_config_mappings_startup.h"
#include "native_main_menu_start_action.h"
#include "esp_map_catalog.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_native_gameplay_collision.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_select.h"
#include "esp_map_line_state.h"
#include "esp_map_script_state.h"
#include "esp_map_event_filter.h"
#include "esp_map_events.h"
#include "esp_map_state.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_status_message.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_font_sd.h"
#include "esp_native_graphics_catalog.h"
#include "esp_native_first_frame.h"
#include "esp_native_bsp_visibility.h"
#include "cyd_test_subtype10_diagonal.h"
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
/* A fresh fixture can execute FORCE_MESSAGE before the first session reset.
 * Reset the real owner at every acquisition, not after entry or on retry. */
static int resetEntryStatus(void){
    EspNativeGameplayStatusMessage_reset();
    const EspMapStatusMessageState* status=EspNativeGameplayStatusMessage_view();
    return EspNativeGameplayStatusMessage_isReady()&&status&&
        !EspMapStatusMessage_isActive(status);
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
/* Diagnostic-only placement: pick two empty event-free cells from the real
 * resident BSP. The ordinary header entry remains unchanged for every other
 * suite. Never alter map flags, line state, topology or script state. */
static int pickupCellExcept(uint16_t tile,uint32_t except){
    uint8_t flags=0;
    EspMapEventRef event={0};
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    if(!topology||!EspMapState_getTileFlags(tile,&flags)||
       (flags&(ESP_MAP_TILE_WALL|ESP_MAP_TILE_SECRET|ESP_MAP_TILE_ENTRANCE|ESP_MAP_TILE_EVENTS))||
       EspMapEvents_findByTile(tile,&event))return 0;
    for(uint32_t i=0;i<topology->spriteCount;++i){
        uint8_t type,subtype;
        uint16_t link,order;
        if(!EspMapSpriteTopology_getEntity(i,&type,&subtype,&link,&order)||
           (i!=except&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)&&
            (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile))return 0;
    }
    return 1;
}
static int pickupCell(uint16_t tile){return pickupCellExcept(tile,UINT32_MAX);}
/* Only publish the placement already admitted by the scenario's own
 * collision/event/topology checks. Zero spawnParam must not become an
 * override; preserve the historical writes before this refusal. */
static __attribute__((noinline)) int publishFixtureSpawn(EspPlayerSpawnState* spawn,uint16_t tile,uint8_t angle){
    spawn->tileIndex=tile;spawn->tileX=tile%32U;spawn->tileY=tile/32U;
    spawn->worldX=spawn->tileX*64U+32U;spawn->worldY=spawn->tileY*64U+32U;
    spawn->angle=angle;spawn->sourceSpawnParam=(uint32_t)tile|((uint32_t)angle<<10);
    if(!spawn->sourceSpawnParam)return 0;
    spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;
    return 1;
}
static int pickupPair(EspPlayerSpawnState* spawn,uint16_t* target){
    uint16_t best=1024U,bestTarget=1024U;
    int bestDistance=65;
    const int hx=spawn->tileX,hy=spawn->tileY;
    static const int dx[]={0,0,-1,1},dy[]={-1,1,0,0};
    for(uint16_t tile=0;tile<1024U;++tile){
        const int x=tile%32U,y=tile/32U;
        const int distance=(x>hx?x-hx:hx-x)+(y>hy?y-hy:hy-y);
        if(distance>=bestDistance||!pickupCell(tile))continue;
        for(unsigned j=0;j<4U;++j){
            const int nx=x+dx[j],ny=y+dy[j];
            if(nx<0||nx>=32||ny<0||ny>=32)continue;
            const uint16_t dest=(uint16_t)(ny*32+nx);
            if(!pickupCell(dest))continue;
            EspNativeGameplayCollisionResult forward={0},back={0};
            if(EspNativeGameplayCollision_traceCardinalStep(x*64+32,y*64+32,nx*64+32,ny*64+32,&forward)!=ESP_NATIVE_GAMEPLAY_COLLISION_CLEAR||
               EspNativeGameplayCollision_traceCardinalStep(nx*64+32,ny*64+32,x*64+32,y*64+32,&back)!=ESP_NATIVE_GAMEPLAY_COLLISION_CLEAR)continue;
            best=tile;bestTarget=dest;bestDistance=distance;break;
        }
    }
    if(best>=1024U){printf("[CYDTEST] ASSERT FAIL check=pickup_pair none=1\n");return 0;}
    /* Shape the already identity-checked initial spawn as an explicit test
     * override BEFORE publishing it through the ordinary view/spawn routes. */
    (void)publishFixtureSpawn(spawn,best,64U); // nonzero by construction
    *target=bestTarget;
    return 1;
}
/* Find a real linked pistol-breakable crate, sole entity on its cell,
 * with an empty adjacent firing cell. Collision must identify that very
 * crate, not a wall/door/other blocker. No world mutation during selection. */
/* Choose an actual renderer-visible original pose, without publishing
 * activation, touching PlayerView or presenting any frame. The settled
 * session still has to activate the exact ordered cohort independently. */
static int diagonalPair(CydTestLive* c,EspPlayerSpawnState* spawn,uint16_t* target,uint16_t* spriteIndex){
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    const EspNativeRootOwners_t* root=EspNativeRootOwners_live();
    if(!topology||!root||!root->render||!pickupCellExcept(871U,129U)||!pickupCell(903U)||!pickupCellExcept(839U,128U))return 0;
    uint8_t type,sub;uint16_t link,order;
    if(!EspMapSpriteTopology_getEntity(129U,&type,&sub,&link,&order)||type!=1U||sub!=10U||!order||
       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
        (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
       (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=871U)return 0;
    if(!EspMapSpriteTopology_getEntity(128U,&type,&sub,&link,&order)||type!=6U||sub!=1U||!order||
       !(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)||(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=839U)return 0;
    EspNativeBspVisibilityState* state=heap_caps_malloc(sizeof(*state),MALLOC_CAP_8BIT);
    if(!state)return 0;
    const CydTestSubtype10Diagonal* best=NULL;
    unsigned bestCount=3U;
    for(unsigned i=0;i<CYD_SUBTYPE10_DIAGONAL_COUNT;++i){
        const CydTestSubtype10Diagonal* p=&cydSubtype10Diagonals[i];
        if(!pickupCell(p->tile)){
            printf("[SUBTYPE10] DIAGONAL-VIS SKIP tile=%u angle=%u cause=spawn-cell\n",(unsigned)p->tile,(unsigned)p->angle);
            continue;
        }
        EspPlayerViewState pose={0};
        pose.viewX=pose.destX=(p->tile%32U)*64+32;
        pose.viewY=pose.destY=(p->tile/32U)*64+32;
        pose.viewAngle=pose.destAngle=p->angle;
        pose.viewZ=spawn->viewZ;pose.viewZOld=spawn->viewZOld;
        pose.targetMapId=spawn->targetMapId;pose.active=1U;
        if(!EspNativeBspVisibility_buildForView(root->render,&pose,state)){
            heap_caps_free(state);return 0;
        }
        unsigned count=0,targetVisible=0,other=0,hound=0;
        uint32_t leaf=UINT32_MAX;
        targetVisible=EspNativeBspVisibility_mapSpriteVisibleReadOnly(state,129U,&leaf)!=0;
        if(leaf==UINT32_MAX){heap_caps_free(state);return 0;}
        for(uint32_t s=0;s<topology->spriteCount;++s){
            if(!EspMapSpriteTopology_getEntity(s,&type,&sub,&link,&order)){
                heap_caps_free(state);return 0;
            }
            if(type!=1U||!order||
               (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
               (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))continue;
            uint32_t here=UINT32_MAX;
            if(!EspNativeBspVisibility_mapSpriteVisibleReadOnly(state,s,&here))continue;
            ++count;
            if(targetVisible)printf("[SUBTYPE10] DIAGONAL-MEMBER spawn=%u angle=%u sprite=%lu subtype=%u tile=%u leaf=%lu\n",
                (unsigned)p->tile,(unsigned)p->angle,(unsigned long)s,(unsigned)sub,
                (unsigned)(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),(unsigned long)here);
            if(s==129U){if(!targetVisible||leaf!=here){heap_caps_free(state);return 0;}}
            else if(s==109U&&sub==1U&&(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==933U)hound=1U;
            else ++other;
        }
        /* An ordinary prefix must itself have no immediate cardinal target.
         * Do not assume a Hellhound on the same row/column will only move. */
        const int houndDiagonal=(p->tile%32U!=933U%32U&&p->tile/32U!=933U/32U);
        printf("[SUBTYPE10] DIAGONAL-VIS tile=%u angle=%u target=%u leaf=%lu count=%u hound=%u other=%u\n",
               (unsigned)p->tile,(unsigned)p->angle,targetVisible,(unsigned long)leaf,count,hound,other);
        if(targetVisible&&!other&&(!hound||houndDiagonal)&&count<bestCount&&p->dest!=p->tile){
            best=p;bestCount=count;
        }
    }
    heap_caps_free(state);
    if(!best){printf("[SUBTYPE10] DIAGONAL-VIS FAIL cause=no-visible-qualified-cohort\n");return 0;}
    spawn->tileIndex=best->tile;spawn->tileX=best->tile%32U;spawn->tileY=best->tile/32U;
    spawn->worldX=spawn->tileX*64+32;spawn->worldY=spawn->tileY*64+32;spawn->angle=best->angle;
    spawn->sourceSpawnParam=(uint32_t)best->tile|((uint32_t)best->angle<<10);
    spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;
    *target=871U;*spriteIndex=129U;c->diagonalExpectedCount=(uint8_t)bestCount;
    printf("[CYDTEST] SUBTYPE10-DIAGONAL-PAIR PASS spawn=%u angle=%u target=871 sprite=129 goal=%u cells=exact mutation=no visibility=readonly count=%u\n",
           (unsigned)best->tile,(unsigned)best->angle,(unsigned)best->dest,bestCount);
    return 1;
}
static int attackPair(EspPlayerSpawnState* spawn,uint16_t* target,uint16_t* spriteIndex,int monster){
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    static const int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
    static const uint8_t angles[]={64,0,192,128};
    if(!topology||(monster==1?topology->enemyCount!=30U:monster==0?topology->enemyCount!=0U:topology->enemyCount==0U))return 0;
    for(uint32_t i=0;i<topology->spriteCount;++i){
        uint8_t type,subtype;
        uint16_t link,order;
        EspMapSprite sprite={0};
        int32_t parm=0;
        if(!EspMapSpriteTopology_getEntity(i,&type,&subtype,&link,&order))return 0;
        if(!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)||
           (monster>=2?(i!=(monster==2?149U:129U)||type!=1U||subtype!=10U):monster?(type!=1U||subtype>3U):(type!=12U||subtype!=2U)))continue;
        if(!EspMapRuntime_getMapSpriteBase(i,&sprite))return 0;
        const uint16_t tile=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        const uint16_t def=(uint16_t)((sprite.info&511U)+((sprite.info&0x00040000UL)?305U:0U));
        if((!monster&&(!EspEntityDefTypeCatalog_getParm(def,&parm)||!((uint32_t)parm&(1UL<<2))))||
           !pickupCellExcept(tile,i))continue;
        const int tx=tile%32U,ty=tile/32U;
        for(unsigned j=0;j<4U;++j){
            const int x=tx-dx[j],y=ty-dy[j];
            if(x<0||x>=32||y<0||y>=32)continue;
            const uint16_t cell=(uint16_t)(y*32+x);
            if(monster==2){
                /* Original Sector1: west cell267 contains only Shell Clip
                 * sprite133 (type6/sub2). North236 has a barrel, east269
                 * a Hellhound, south300 is wall. The test only stands on
                 * the clip; no removal, pickup or collision bypass here.
                 * Keep event/static guards and all other linked blockers. */
                uint8_t clipType=0,clipSub=0;
                uint16_t clipLink=0,clipOrder=0;
                if(tile!=268U||cell!=267U||angles[j]!=0U||
                   !EspMapSpriteTopology_getEntity(133U,&clipType,&clipSub,&clipLink,&clipOrder)||
                   clipType!=6U||clipSub!=2U||!clipOrder||
                   !(clipLink&ESP_MAP_SPRITE_TOPOLOGY_LINKED)||
                   (clipLink&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=cell||
                   !pickupCellExcept(cell,133U))continue;
            }else if(monster==3){
                uint8_t clipType=0,clipSub=0;
                uint16_t clipLink=0,clipOrder=0;
                if(tile!=871U||cell!=839U||angles[j]!=192U||
                   !EspMapSpriteTopology_getEntity(128U,&clipType,&clipSub,&clipLink,&clipOrder)||
                   clipType!=6U||clipSub!=1U||!clipOrder||
                   !(clipLink&ESP_MAP_SPRITE_TOPOLOGY_LINKED)||
                   (clipLink&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=cell||
                   !pickupCellExcept(cell,128U)||!pickupCell(903U))continue;
            }else if(!pickupCell(cell))continue;
            EspNativeGameplayCollisionResult hit={0};
            if(EspNativeGameplayCollision_traceCardinalStep(x*64+32,y*64+32,tx*64+32,ty*64+32,&hit)!=ESP_NATIVE_GAMEPLAY_COLLISION_BLOCKED_ENTITY||
               hit.blockerSpriteIndex!=i||hit.blockerType!=type||hit.blockerSubType!=subtype||hit.linkedBlockers!=1U)continue;
            if(!publishFixtureSpawn(spawn,(uint16_t)(y*32+x),angles[j]))continue;
            if(monster==2)printf("[CYDTEST] SUBTYPE10-PAIR PASS spawn=267 target=268 sprite=149 pickup=133 type=6 subtype=2 collision=exact mutation=no\n");
            if(monster==3)printf("[CYDTEST] SUBTYPE10-PATH-PAIR PASS spawn=839 target=871 sprite=129 pickup=128 goal=903 collision=exact mutation=no\n");
            *target=tile;*spriteIndex=(uint16_t)i;return 1;
        }
    }
    printf("[CYDTEST] ASSERT FAIL check=%s_pair none=1\n",monster==2?"subtype10":monster?"monster":"crate");return 0;
}
/* Select only actual initially eligible, pure opening batches. Unlike P4b,
 * this is a real SELECT target, not a command invoked below its filter. */
int CydTestLive_secretPlan(uint16_t tile,CydTestSecretPlan* out){
    EspMapEventRef ref={0}; EspMapEventDescriptor d={0};
    EspMapEventFilterPlan filter={0}; uint8_t state=0,hasReward=0;
    const EspNativeGameplayPlayerState* player=EspNativeGameplayPlayerState_view();
    if(!out)return 0;
    memset(out,0,sizeof(*out));
    if(!player||!EspMapEvents_findByTile(tile,&ref)||!EspMapEvents_describe(&ref,&d)||
       !EspMapScriptState_getEventState(d.eventIndex,&state)||
       !EspMapEventFilter_prepare(&d,state,0U,ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS,player->keys,&filter))return 0;
    out->tile=tile;out->event=d.eventIndex;
    for(unsigned j=0;j<d.commandCount;++j){
        EspMapEventCommandFilterResult f={0};uint8_t removed=0;
        EspMapLineDoorResult door={0};EspMapLine line={0};
        if(!EspMapScriptState_isCommandRemoved(d.firstCommandIndex+j,&removed)||
           !EspMapEventFilter_evaluate(&d,&filter,j,removed,&f))return 0;
        if(f.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE)continue;
        if(out->count>=8U||(f.codeId!=ESP_MAP_OPCODE_MOVELINE&&f.codeId!=ESP_MAP_OPCODE_OPENLINE&&f.codeId!=ESP_MAP_OPCODE_MOVELINE2)||
           EspMapLineState_previewDoorCommand(&d,j,&door)!=ESP_MAP_LINE_DOOR_OK||
           door.openBefore||!door.openAfter||door.locked||!EspMapRuntime_getLineBase(door.lineIndex,&line))return 0;
        for(unsigned k=0;k<out->count;++k)if(out->lines[k]==door.lineIndex)return 0;
        if(line.flags&8U)++out->secrets;
        if(!(line.flags&4U))hasReward=1U;
        out->lines[out->count]=door.lineIndex;out->commands[out->count]=door.globalCommandIndex;
        out->remove[out->count++]=door.removeCommandIfHandled;
    }
    return out->count&&out->secrets&&hasReward;
}
static int secretPair(EspPlayerSpawnState* spawn,CydTestSecretPlan* plan){
    const EspMapRuntimeView* rt=EspMapRuntime_view();
    static const int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
    static const uint8_t angles[]={64,0,192,128};
    if(!rt||rt->arenaFNV1a!=0xc3882516U)return 0;
    for(unsigned i=0;i<rt->eventCount;++i){
        uint32_t value=0;
        if(!EspMapRuntime_getEvent(i,&value))return 0;
        uint16_t tile=(uint16_t)(value&ESP_MAP_EVENT_TILE_MASK);
        if(!CydTestLive_secretPlan(tile,plan))continue;
        for(unsigned j=0;j<4U;++j){
            int x=(int)(tile%32U)-dx[j],y=(int)(tile/32U)-dy[j];
            if(x<0||x>=32||y<0||y>=32||!pickupCell((uint16_t)(y*32+x)))continue;
            if(!publishFixtureSpawn(spawn,(uint16_t)(y*32+x),angles[j]))continue;
            return 1;
        }
    }
    printf("[CYDTEST] ASSERT FAIL check=secret_pair none=1\n");return 0;
}
static int beginMode(CydTestLive* c,uint8_t map,uint32_t nowMs,uint16_t* pickupTarget,uint16_t* crateSprite,CydTestSecretPlan* secret,
    CydTestLiveEntryWitness before,CydTestLiveEntryWitness after,void* context,int diagonal){
    EspMapResidentSnapshot resident={0};
    EspPlayerSpawnState spawn={0};
    const EspNativeGameplaySessionConfig config={30,30,0,20,8,2,1,1};
    const CydTestMapWitness* w=CydTestFixture_witness(map);
    uint8_t opcode=0,offset=0;
    if(!c||c->owns||!CydTestLive_idle()||!w||map==11U||map==13U||
       ((before==NULL)!=(after==NULL)))return 0;
    if(!CydTestFixture_inventory(&c->source,map)||!CydTestLive_idle())return 0;
    if(heap_caps_get_free_size(MALLOC_CAP_8BIT)<w->arena+65536U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<w->arena+8192U)return 0;
    lease=c;
    c->owns=1;
    c->active=0;
    c->diagonalExpectedCount=0;
    // Reset player and intent owners but not the process RNG identity.
    EspNativeAudioIntent_reset();
    EspNativeGameplayPlayerState_resetFresh();
    if(!resetEntryStatus()){
        printf("[CYDTEST] ASSERT FAIL check=live_status_init map=%u\n",map);
        return 0;
    }
    printf(CYD_TEST_WIRE("[CYDTEST] ENTRY-STATUS map=%u ready=1 active=0 stage=before-entry\n", "[CYDTEST] W1 1070 %u !\n"),map);
    if(EspMapResidentLifecycle_loadFromEmpty(EspMapCatalog_nameForId(map),
        &c->source.inventory,&resident)!=ESP_MAP_RESIDENT_OK||
       !CydTestFixture_matchesRuntime(&c->source)||
       !EspEntityDefTypeCatalog_isReady()||
       resident.runtimeFNV1a!=w->fnv||
       EspPlayerSpawn_prepareInitial(map,&c->source.inventory,0U,0U,&spawn)!=ESP_PLAYER_SPAWN_OK||
       spawn.tileIndex!=w->spawn||spawn.angle!=w->angle||spawn.overrideUsed||
       (secret&&!secretPair(&spawn,secret))||
       (pickupTarget&&!(crateSprite?(diagonal?diagonalPair(c,&spawn,pickupTarget,crateSprite):attackPair(&spawn,pickupTarget,crateSprite,map==3U?3:map==2U?2:map==1U?1:0)):pickupPair(&spawn,pickupTarget)))||
       EspPlayerView_applySpawn(&spawn)!=ESP_PLAYER_VIEW_APPLY_OK||
       EspHudRefresh_routePostSpawn()!=ESP_HUD_REFRESH_OK||
       EspPlayerFreshMap_route(nowMs,0U)!=ESP_PLAYER_FRESH_MAP_OK){
        printf("[CYDTEST] ASSERT FAIL check=live_resident_spawn map=%u\n",map);
        return 0;
    }
    // Real entry, with optional read-only witnesses at the exact boundary.
    if(before&&!before(context,&spawn))return 0;
    /* Keep exact stage and enum in Serial; no ambiguous opcode=0 failure. */
    const char* stage="initial_tile";
    int result=EspPlayerInitialTile_route(0U,0U,&opcode,&offset);
    if(result!=ESP_PLAYER_INITIAL_TILE_OK)goto entryFailed;
    stage="orientation";
    result=EspPlayerOrientation_route();
    if(result!=ESP_PLAYER_ORIENTATION_OK)goto entryFailed;
    stage="finish_rotation";
    result=EspPlayerFinishRotationTile_route(0U,0U,&opcode,&offset);
    if(result!=ESP_PLAYER_FINISH_ROTATION_TILE_OK)goto entryFailed;
    stage="facing";
    result=EspPlayerFacing_route();
    if(result!=ESP_PLAYER_FACING_OK)goto entryFailed;
    stage="hud_clear";
    result=EspHudPostLoadClear_route();
    if(result!=ESP_HUD_POST_LOAD_CLEAR_OK)goto entryFailed;
    stage="after_witness";
    result=after?after(context,&spawn):1;
    if(!result)goto entryFailed;
    stage="dispatch";
    result=EspNativeGameplayDispatch_adoptView();
    if(result!=ESP_NATIVE_GAMEPLAY_DISPATCH_OK)goto entryFailed;
    stage="configure";
    result=EspNativeGameplaySession_configure(&config);
    if(!result)goto entryFailed;
    if(secret)
        printf(CYD_TEST_WIRE("[CYDTEST] LIVE-SPAWN map=1 tile=%u angle=%u arenaFNV=%08lx source=fixture-secret entry=real checkpoint=none pairTile=%u event=%u doors=%u secrets=%u\n", "[CYDTEST] W1 1071 %u %u %08lx %u %u %u %u !\n"),spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,secret->tile,secret->event,secret->count,secret->secrets);
    else if(crateSprite&&map==3U&&diagonal)
        printf("[CYDTEST] LIVE-SPAWN map=3 tile=%u angle=%u arenaFNV=%08lx source=fixture-subtype10-diagonal entry=real checkpoint=none pairTile=%u monsterSprite=%u\n",spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget,*crateSprite);
    else if(crateSprite&&map==3U)
        printf("[CYDTEST] LIVE-SPAWN map=3 tile=%u angle=%u arenaFNV=%08lx source=fixture-subtype10-path entry=real checkpoint=none pairTile=%u monsterSprite=%u\n",spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget,*crateSprite);
    else if(crateSprite&&map==2U)
        printf("[CYDTEST] LIVE-SPAWN map=2 tile=%u angle=%u arenaFNV=%08lx source=fixture-subtype10 entry=real checkpoint=none pairTile=%u monsterSprite=%u\n",spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget,*crateSprite);
    else if(crateSprite&&map==1U)
        printf(CYD_TEST_WIRE("[CYDTEST] LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-monster entry=real checkpoint=none pairTile=%u monsterSprite=%u\n", "[CYDTEST] W1 1072 %u %u %u %08lx %u %u !\n"),
            map,spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget,*crateSprite);
    else if(crateSprite)
        printf(CYD_TEST_WIRE("[CYDTEST] LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-crate entry=real checkpoint=none pairTile=%u crateSprite=%u\n", "[CYDTEST] W1 1073 %u %u %u %08lx %u %u !\n"),
            map,spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget,*crateSprite);
    else if(pickupTarget)
        printf(CYD_TEST_WIRE("[CYDTEST] LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-pair entry=real checkpoint=none pairTile=%u\n", "[CYDTEST] W1 1074 %u %u %u %08lx %u !\n"),
            map,spawn.tileIndex,spawn.angle,(unsigned long)w->fnv,*pickupTarget);
    else
        printf(CYD_TEST_WIRE("[CYDTEST] LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=header entry=real checkpoint=none\n", "[CYDTEST] W1 1075 %u %u %u %08lx !\n"),
            map,spawn.tileIndex,spawn.angle,(unsigned long)w->fnv);
    return 1;
entryFailed:
    printf("[CYDTEST] ASSERT FAIL check=live_entry map=%u stage=%s status=%d opcode=%u offset=%u statusReady=%u\n",
        map,stage,result,opcode,offset,(unsigned)EspNativeGameplayStatusMessage_isReady());
    return 0;
}
int CydTestLive_begin(CydTestLive* c,uint8_t map,uint32_t nowMs){
    return beginMode(c,map,nowMs,NULL,NULL,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginPickupPair(CydTestLive* c,uint32_t nowMs,uint16_t* target){
    if(!target)return 0;
    *target=1024U;
    return beginMode(c,9U,nowMs,target,NULL,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginCratePair(CydTestLive* c,uint32_t nowMs,uint16_t* target,uint16_t* sprite){
    if(!target||!sprite)return 0;
    *target=1024U;*sprite=UINT16_MAX;
    return beginMode(c,9U,nowMs,target,sprite,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginMonsterPair(CydTestLive* c,uint32_t nowMs,uint16_t* target,uint16_t* sprite){
    if(!target||!sprite)return 0;
    *target=1024U;*sprite=UINT16_MAX;
    return beginMode(c,1U,nowMs,target,sprite,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginSubtype10Pair(CydTestLive* c,uint32_t nowMs,uint16_t* target,uint16_t* sprite){
    if(!target||!sprite)return 0;
    *target=1024U;*sprite=UINT16_MAX;
    return beginMode(c,2U,nowMs,target,sprite,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginSubtype10Path(CydTestLive* c,uint32_t nowMs,uint16_t* target,uint16_t* sprite){
    if(!target||!sprite)return 0;
    *target=1024U;*sprite=UINT16_MAX;
    return beginMode(c,3U,nowMs,target,sprite,NULL,NULL,NULL,NULL,0);
}
int CydTestLive_beginSubtype10Diagonal(CydTestLive* c,uint32_t nowMs,uint16_t* target,uint16_t* sprite){
    if(!target||!sprite)return 0;
    *target=1024U;*sprite=UINT16_MAX;
    return beginMode(c,3U,nowMs,target,sprite,NULL,NULL,NULL,NULL,1);
}
int CydTestLive_beginSecretPair(CydTestLive* c,uint32_t nowMs,CydTestSecretPlan* plan){
    return plan&&beginMode(c,1U,nowMs,NULL,NULL,plan,NULL,NULL,NULL,0);
}
int CydTestLive_beginObserved(CydTestLive* c,uint8_t map,uint32_t nowMs,
    CydTestLiveEntryWitness before,CydTestLiveEntryWitness after,void* context){
    return beginMode(c,map,nowMs,NULL,NULL,NULL,before,after,context,0);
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
int CydTestLive_redrawSubtype10Terminal(CydTestLive* c){
    const EspPlayerViewState* v=EspPlayerView_view();
    EspNativeGameplayFrameStats frame={0};
    if(!c||lease!=c||!c->owns||!c->active||!rootValid()||
       !EspNativeGameplaySession_isActive()||!EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||EspNativeGameplayInput_peek()->pending||
       EspNativeGameplayPresentGate_isArmed()||EspAssetPack_isOpen()||
       !v||v->targetMapId!=3U||v->viewX!=v->destX||v->viewY!=v->destY||
       v->viewAngle!=v->destAngle)return 0;
    return EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,
        (uint8_t)v->viewAngle,&frame)&&frame.finalPresented&&rootValid();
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
static CydTestResult pollMode(CydTestLive* c,int resume){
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
    const int first=EspNativeFirstFrame_isReady();
    if(!EspNativeResidentGameplay_isActive()||!EspNativeGameplayHud_isReady()||
       (resume?first:!first)||!EspNativeGameplayDispatch_isReady()||
       !EspNativeGraphicsCatalog_isReady()||!EspAssetPack_isResident()||
       EspAssetPack_isOpen()||!CydTestFixture_matchesResidentRuntime(&c->source)||
       (resume&&EspNativeTransitionPresentation_isLoadingActive())||
       !rootValid()){
        printf("[CYDTEST] ASSERT FAIL check=live_poll resume=%d first=%d resident=%d hud=%d dispatch=%d graphics=%d packResident=%d packOpen=%d loading=%d\n",
            resume,first,EspNativeResidentGameplay_isActive(),EspNativeGameplayHud_isReady(),
            EspNativeGameplayDispatch_isReady(),EspNativeGraphicsCatalog_isReady(),
            EspAssetPack_isResident(),EspAssetPack_isOpen(),EspNativeTransitionPresentation_isLoadingActive());
        return CYD_TEST_FAIL;
    }
    return CYD_TEST_PASS;
}
CydTestResult CydTestLive_poll(CydTestLive* c){return pollMode(c,0);}
CydTestResult CydTestLive_pollResume(CydTestLive* c){return pollMode(c,1);}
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
    printf(CYD_TEST_WIRE("[CYDTEST] LIVE-RECLAIM map=%u weaponIdle=%u fontIdle=%u heapBefore=%lu afterWeapon=%lu afterFont=%lu\n", "[CYDTEST] W1 1076 %u %u %u %lu %lu %lu !\n"),
        c->source.mapId,(unsigned)weaponClean,(unsigned)fontClean,
        (unsigned long)before,(unsigned long)afterWeapon,(unsigned long)afterFont);
    if(!weaponClean||!fontClean||
       !DoomRPG_esp32ReleaseMainMenuMemory(doomRpg)||!rootValid()||!worldIdle())return 0;
    c->owns=0;
    c->active=0;
    lease=NULL;
    return CydTestLive_idle();
}
static void* suiteContextOwner;
static const uint8_t maps[]={9U,1U,4U};
static uint8_t barrelSafe=1U;
static CydTestResult setup(void* p,uint8_t id){
    if(!id||id>sizeof(maps))return CYD_TEST_FAIL;
    if(id==3U)barrelSafe=1U;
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
/* Real Sector 3 resident, original barrel pair and lamp. Exercise the
 * production enemy-origin blast executor (no synthetic player shot, no
 * teleport, no checkpoint) from the header spawn outside the radius.
 * The normal firmware separately exercises the user's pistol/shotgun path. */
static int barrelCase(CydTestLive* live){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    EspMapSprite lamp,root,second;
    EspNativeGameplayActionRemovedSnapshot before,after;
    EspNativeGameplayPlayerState playerBefore,playerAfter;
    uint8_t type,sub,visualBefore,visualAfter;
    uint16_t linkBefore,linkAfter,orderBefore,orderAfter;
    int32_t parm;
    if(!runtime||runtime->sourceCrc32!=0x08b56a9eU||!topology||
       !EspMapRuntime_getMapSpriteBase(156U,&lamp)||(lamp.info&511U)!=135U||
       lamp.x!=800U||lamp.y!=1568U||
       !EspMapRuntime_getMapSpriteBase(166U,&root)||(root.info&511U)!=130U||
       root.x!=864U||root.y!=1632U||
       !EspMapRuntime_getMapSpriteBase(182U,&second)||(second.info&511U)!=130U||
       ((second.y>>6U)*32U+(second.x>>6U))!=846U||
       !EspEntityDefTypeCatalog_getMetadata(135U,&type,&sub,&parm)||
       type!=7U||sub!=0U||parm!=0||
       !EspNativeGameplayActionEngine_getEntity(156U,&type,&sub,&linkBefore,&orderBefore)||
       type!=7U||sub!=0U||!(linkBefore&ESP_MAP_SPRITE_TOPOLOGY_LINKED)||
       (linkBefore&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=780U||
       !EspNativeGameplayActionEngine_getVisualState(156U,&visualBefore)||
       !EspNativeGameplayActionEngine_snapshotRemoved(&before)||
       before.spriteCount<=182U||before.removedCount>UINT16_MAX-2U||
       (before.removedBits[166U>>3U]&(1U<<(166U&7U)))||
       (before.removedBits[182U>>3U]&(1U<<(182U&7U)))||
       !EspNativeGameplayPlayerState_snapshot(&playerBefore)||
       !EspNativeGameplayActionEngine_enemyBarrelReady(166U))return 0;
    const uint32_t script=EspMapScriptState_fingerprint();
    const uint32_t topo=topology->stateFNV1a;
    const int sound=EspNativeAudioIntent_isSoundEnabled();
    if(!EspNativeAudioIntent_setSoundEnabled(0))return 0;
    if(!CydTestCrateRng_begin()){
        barrelSafe=(uint8_t)(EspNativeAudioIntent_setSoundEnabled(sound)!=0);
        return 0;
    }
    const int impact=EspNativeGameplayActionEngine_enemyBarrelImpact(doomRpg,1U,166U);
    const int exactRng=CydTestCrateRng_exact(8);
    const int restoredRng=CydTestCrateRng_restore();
    const int restoredSound=EspNativeAudioIntent_setSoundEnabled(sound)&&
        EspNativeAudioIntent_isSoundEnabled()==sound;
    barrelSafe=(uint8_t)(restoredRng&&restoredSound&&impact>=0);
    if(!barrelSafe||impact!=1||!exactRng||
       !EspNativeGameplayPlayerState_snapshot(&playerAfter)||
       memcmp(&playerBefore,&playerAfter,sizeof(playerBefore))||
       !EspNativeGameplayActionEngine_snapshotRemoved(&after)||
       after.removedCount!=before.removedCount+2U||
       after.removedBytes!=before.removedBytes||
       after.sourceArenaFNV1a!=before.sourceArenaFNV1a||
       !EspNativeGameplayActionEngine_getEntity(156U,&type,&sub,&linkAfter,&orderAfter)||
       type!=7U||sub!=0U||linkBefore!=linkAfter||orderBefore!=orderAfter||
       !EspNativeGameplayActionEngine_getVisualState(156U,&visualAfter)||visualAfter!=visualBefore||
       EspMapScriptState_fingerprint()!=script||
       EspMapSpriteTopology_view()!=topology||topology->stateFNV1a!=topo||
       !CydTestFixture_matchesResidentRuntime(&live->source)||!rootValid()||
       EspAssetPack_isOpen())return 0;
    before.removedBits[166U>>3U]|=(uint8_t)(1U<<(166U&7U));
    before.removedBits[182U>>3U]|=(uint8_t)(1U<<(182U&7U));
    if(memcmp(before.removedBits,after.removedBits,sizeof(before.removedBits)))return 0;
    printf(CYD_TEST_WIRE("[CYDTEST] BARREL-RADIUS PASS map=4 root=166 second=182 lamp=156 tile=780 def=135 parm=0 chain=2 rngBytes=8 player=exact topology=exact script=exact lampState=exact removed=exact immutable=1 soundRestored=1 rngRestored=1 route=enemy-origin\n", "[CYDTEST] W1 1077 !\n"));
    return 1;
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
    printf(CYD_TEST_WIRE("[CYDTEST] LIVE-ACTIVE PASS map=%u session=1 hud=1 resident=1 frameFNV=%08lx playerRollback=1 audio=not-serviced checkpoint=none\n", "[CYDTEST] W1 1078 %u %08lx !\n"),
        maps[id-1U],(unsigned long)frame);
    if(id==3U&&!barrelCase(c))return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    const int released=CydTestLive_release((CydTestLive*)p);
    const int ok=released&&(id!=3U||barrelSafe);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=sizeof(maps)?maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(suiteContextLazy, CydTestLive, suiteContextOwner, setup, step, teardown)
const CydTestSuite cydTestLiveSuite={
    "live_session",sizeof(maps),60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "LIVE SESSION",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(suiteContextLazy)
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
static void* turnContextOwner;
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
    printf(CYD_TEST_WIRE("[CYDTEST] LIVE-TURN PASS map=9 step=%u seq=%lu angle=%u frameFNV=%08lx position=stable player=exact immutable=1 queue=empty\n", "[CYDTEST] W1 1079 %u %lu %u %08lx !\n"),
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
CYD_TEST_LAZY_CALLBACKS(turnContextLazy, TurnCase, turnContextOwner, turnSetup, turnStep, turnTeardown)
const CydTestSuite cydTestTurnSuite={
    "live_turn",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "LIVE TURN",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(turnContextLazy)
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
