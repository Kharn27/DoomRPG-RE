#!/usr/bin/env python3
"""Plain MOVE candidate, actual coordinator/gate/world and extracted private
owner/dispatch/CAS bodies; controlled collision, event, renderer and cues."""
from pathlib import Path
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract
from monster_subtype10_rotation_host import STUBS as ROTATION_STUBS, CHECKS as ROTATION_CHECKS, REVEAL_CHECKS, reveal_bodies

STUBS = r"""
#include "esp_map_events.h"
#include "esp_map_state.h"
#include "esp_map_script_state.h"
#include "esp_map_line_state.h"
#include "esp_native_gameplay_collision.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_subtype10_move.h"
#define RUNTIME_STEP_SIZE 64
#define RUNTIME_MIN_CENTER 32
#define RUNTIME_MAX_CENTER 2016
#define ESP_MAP_OPCODE_SHOW 7U
static EspPlayerViewState playerViewState;
static struct {
    EspNativeGameplayPlayerResourcesView view;
    uint8_t* consumedBits;
    uint32_t consumedCapacity;
    EspPlayerViewState pendingBefore, pendingAfter;
} resources;
static uint8_t consumedBits[128], tileImage[1024];
static uint8_t* stateTiles;
static EspMapStateView stateView;
static unsigned cueCalls, releaseCalls, effectCalls;
static unsigned eventReadFailure, collisionBlocked;
static uint32_t eventImage[2];
int EspMapRuntime_getEvent(uint32_t i, uint32_t* out){
    if(eventReadFailure||i>=runtime.eventCount||!out)return 0;
    *out=eventImage[i];return 1;
}
int EspMapScriptState_isReady(void){return 1;}
int EspMapLineState_isReady(void){return 1;}
int EspNativeGameplayStatusMessage_isReady(void){return 1;}
EspNativeGameplayCollisionStatus EspNativeGameplayCollision_traceCardinalStep(
    int32_t x,int32_t y,int32_t nx,int32_t ny,EspNativeGameplayCollisionResult* out){
    memset(out,0,sizeof *out);
    out->sourceTile=(uint16_t)((y>>6)*32+(x>>6));
    out->destTile=(uint16_t)((ny>>6)*32+(nx>>6));
    out->blockerSpriteIndex=ESP_NATIVE_GAMEPLAY_COLLISION_NO_SPRITE;
    return collisionBlocked?ESP_NATIVE_GAMEPLAY_COLLISION_BLOCKED_WALL:
        ESP_NATIVE_GAMEPLAY_COLLISION_CLEAR;
}
static struct { uint8_t active, previewValid, count; uint16_t eventIndex; } showBatchOwner,mixedBatchOwner;
static void clearShowBatchOwner(void){memset(&showBatchOwner,0,sizeof showBatchOwner);}
static void clearMixedBatchOwner(void){memset(&mixedBatchOwner,0,sizeof mixedBatchOwner);}
static EspNativeGameplayMoveEventStatus inspectPhase(uint16_t tile,uint32_t flags,
    EspNativeGameplayMoveEventResult* out){
    (void)flags;memset(out,0,sizeof *out);
    for(unsigned i=0;i<runtime.eventCount;++i)assert((eventImage[i]&1023U)!=tile);
    return ESP_NATIVE_GAMEPLAY_MOVE_EVENT_NO_EVENT;
}
EspNativeGameplayMoveEventStatus EspNativeGameplayMoveEvents_executePhase(
    uint16_t tile,uint32_t flags,EspNativeGameplayMoveEventResult* out){
    ++effectCalls;return inspectPhase(tile,flags,out);
}
int EspNativeGameplayMoveEvents_rollbackPhase(const EspNativeGameplayMoveEventResult* out){
    (void)out;assert(0);return 0;
}
const char* EspNativeGameplayMoveEvents_statusName(EspNativeGameplayMoveEventStatus status){
    (void)status;return "controlled";
}
static void logPhase(const char* phase,uint32_t seq,EspNativeGameplayMoveEventStatus status,
    const EspNativeGameplayMoveEventResult* out){
    (void)phase;(void)seq;(void)status;(void)out;
}
static void publishCommittedMoveDoorSounds(void){++cueCalls;}
static void releaseShowBatchOwnerForTransaction(const char* reason){
    assert(!strcmp(reason,"frame-commit"));++releaseCalls;
}
"""
CHECKS = r"""
static int renderMove(void* context,const EspPlayerViewState* view,int recovery,EspNativeSubtype10FrameCollection* collection){
    assert(context==&mode&&!memcmp(view,&playerViewState,sizeof *view));
    if(recovery){
        ++recoveries;assert(view->viewX==32 && !resources.view.pendingMove);
        if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(8U,10U,1U));
        finishCollection(collection,1);
        EspNativeGameplayMoveEvents_onFrameResult(1);
        return mode!=4U;
    }
    ++renders;assert(view->viewX==96&&resources.view.pendingMove==1U);
    assert(transaction.active&&transaction.activationFrameHold==1U&&!cueCalls);
    if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(7U,10U,0U));
    if(mode==2U)assert(EspNativeGameplayMonsterActivation_observeVisible(999U,10U,0U));
    if(mode==3U)assert(!EspNativeGameplayMonsterActivation_observeVisible(1024U,10U,0U));
    finishCollection(collection,0);
    EspNativeGameplayMoveEvents_onFrameResult(mode!=1U&&mode!=4U);
    if(mode==5U)EspNativeGameplayMoveEvents_onFrameResult(1);
    return mode!=1U&&mode!=4U&&mode!=22U&&mode!=23U;
}
static void exerciseMove(unsigned count,int known,unsigned testMode,
    EspNativeSubtype10MoveResult expected){
    seed(count,known);mode=testMode;
    memset(&transaction,0,sizeof transaction);
    clearShowBatchOwner();clearMixedBatchOwner();
    memset(&resources,0,sizeof resources);memset(&playerViewState,0,sizeof playerViewState);
    memset(tileImage,0,sizeof tileImage);memset(&stateView,0,sizeof stateView);
    stateTiles=tileImage;stateView.tileFlags=stateTiles;stateView.tileCount=1024U;
    stateView.stateFNV1a=fnv1a32(tileImage,1024U);
    playerViewState.viewX=playerViewState.destX=32;
    playerViewState.viewY=playerViewState.destY=32;
    playerViewState.active=playerViewState.spawnApplied=playerViewState.targetMapId=1U;
    turnState.viewStepX=64;
    resources.view.active=1U;resources.view.targetMapId=1U;
    resources.view.sourceArenaFNV1a=123U;resources.view.spriteCount=1024U;
    resources.view.consumedBytes=sizeof consumedBits;
    resources.consumedBits=consumedBits;resources.consumedCapacity=sizeof consumedBits;
    eventImage[0]=100U;eventImage[1]=101U;runtime.events=(const uint8_t*)eventImage;
    runtime.eventCount=2U;runtime.eventBytes=8U;
    cueCalls=releaseCalls=effectCalls=eventReadFailure=collisionBlocked=0U;
    if(mode==6U)eventImage[1]=1U;
    if(mode==7U)eventImage[0]=0U;
    if(mode==8U)eventReadFailure=1U;
    if(mode==9U)resources.view.pendingMove=1U;
    if(mode==10U)collisionBlocked=1U;
    if(mode==11U)doors=1U;
    if(mode==12U)showBatchOwner.previewValid=1U;
    if(mode==13U)stateTiles=NULL;
    if(mode==14U)resources.view.sourceArenaFNV1a=456U;
    if(mode==24U)automapStorage=NULL;
    EspPlayerViewState before=playerViewState;
    const EspNativeSubtype10World* world=EspNativeSubtype10World_view(123U);
    EspNativeSubtype10World worldBefore=*world;
    uint32_t fnv=stateView.stateFNV1a;
    EspNativeGameplayInputState intent={0};
    intent.active=intent.pending=1U;intent.sequence=5U;
    intent.action=ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD;
    EspNativeGameplayMoveResult result={0};
    assert(EspNativeSubtype10Move_runPlain(123U,&intent,&result,renderMove,&mode)==expected);
    assert(!transaction.active);
    if(expected==ESP_SUBTYPE10_MOVE_COMMITTED){
        assert(renders==1U&&!recoveries&&result.committed&&playerViewState.viewX==96);
        assert(effectCalls==2U&&cueCalls==1U&&releaseCalls==1U);
        assert(EspNativeGameplayPlayerResources_moveLeaseMatches(123U,&before,&playerViewState));
        checkRevealCommitted();
        assert(world->lifecycle.activeCount==(count?1U:0U));
        assert(EspNativeGameplayMonsterActivation_count()==(count?1U:0U));
        assert(tileImage[1U]&ESP_MAP_TILE_VISITED);
        assert(stateView.stateFNV1a!=fnv&&stateView.stateFNV1a==fnv1a32(tileImage,1024U));
    }else{
        checkRevealUnchanged();
        assert(!memcmp(world,&worldBefore,sizeof worldBefore)&&
            !EspNativeGameplayMonsterActivation_count()&&!cueCalls&&!releaseCalls);
        assert(!memcmp(&before,&playerViewState,sizeof before)&&!result.committed);
        assert(stateView.stateFNV1a==fnv);
        for(unsigned i=0;i<1024U;++i)assert(!tileImage[i]);
        if(expected==ESP_SUBTYPE10_MOVE_REJECTED)
            assert(!renders&&!recoveries&&!result.rolledBack&&!effectCalls);
        else assert(renders==1U&&recoveries==1U&&result.rolledBack&&
            EspNativeGameplayPlayerResources_moveLeaseMatches(123U,&before,NULL));
    }
    EspNativeMonsterActivationCapture probe={0};
    assert(EspNativeGameplayMonsterActivation_beginCapture(123U,&probe));
    assert(EspNativeGameplayMonsterActivation_abortCapture(&probe,probe.ticket));
    assert(EspNativeSubtype10World_retire(123U));
}
int main(void){
    exerciseMove(0,1,0,ESP_SUBTYPE10_MOVE_COMMITTED);
    exerciseMove(2,1,0,ESP_SUBTYPE10_MOVE_COMMITTED);
    for(unsigned i=1;i<=3;++i)exerciseMove(2,1,i,ESP_SUBTYPE10_MOVE_ROLLED_BACK);
    exerciseMove(2,1,4,ESP_SUBTYPE10_MOVE_FATAL);
    exerciseMove(2,1,5,ESP_SUBTYPE10_MOVE_ROLLED_BACK);
    for(unsigned i=6;i<=14;++i)exerciseMove(2,1,i,ESP_SUBTYPE10_MOVE_REJECTED);
    exerciseMove(2,0,0,ESP_SUBTYPE10_MOVE_REJECTED);
    puts("[SUBTYPE10-B5MC2B3B2B-MOVE] PASS commit=2 rollback=4 fatal=1 refused=10 pickup=actual recovery=discard-only provider=INVALID");
    for(unsigned i=20U;i<=22U;++i)exerciseMove(2,1,i,ESP_SUBTYPE10_MOVE_ROLLED_BACK);
    exerciseMove(2,1,23U,ESP_SUBTYPE10_MOVE_FATAL);
    exerciseMove(2,1,24U,ESP_SUBTYPE10_MOVE_REJECTED);
    puts("[SUBTYPE10-B5MC2B3B2C3-MOVE] PASS commit=2 extraRollback=3 extraFatal=1 extraRefused=1 automap=actual pickup=actual recovery=discard-only provider=INVALID");
    return 0;
}
"""

def run_move_coordinator(src: Path, include: Path) -> None:
    def read(name):
        return (src / name).read_text()
    position=read("esp_native_gameplay_monster_position.c")
    combat=read("esp_native_gameplay_monster_combat.c")
    dispatch=read("esp_native_gameplay_dispatch.c")
    player=read("esp_player_view_state.c")
    resources=read("esp_native_gameplay_player_resources.c")
    events=read("esp_native_gameplay_move_events.c")
    mapstate=read("esp_map_state.c")
    macros="\n".join(line for line in events.splitlines()
        if line.startswith(("#define MOVE_BLOCK_INPUT_FLAG", "#define MOVE_EXIT_", "#define MOVE_ENTER_", "#define FACING_")))
    begin=events.index("typedef struct MoveEventTransaction_s {")
    end=events.index("} MoveEventTransaction;",begin)+len("} MoveEventTransaction;")
    bodies=[]
    for source,signatures in (
        (position,("static uint32_t fnvByte(","static uint32_t fnv16(","static uint32_t recordsFNV(","int EspNativeGameplayMonsterPosition_borrow(")),
        (combat,("const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_freshDeathOrigins(","const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_quiescentDeathOrigins(")),
        (player,("int EspPlayerView_isReady(","const EspPlayerViewState* EspPlayerView_view(","static int runtimeCenterCoordinate(","static int viewSettledForRuntimeAction(","static int cardinalStep(","static int sameExceptRuntimePosition(","EspPlayerViewMoveStatus EspPlayerView_prepareCardinalMove(","EspPlayerViewMoveStatus EspPlayerView_commitPreparedMoveBase(")),
        (resources,("static void clearPending(","EspPlayerViewMoveStatus EspPlayerView_commitPreparedMove(","int EspNativeGameplayPlayerResources_moveLeaseMatches(")),
        (dispatch,("static int knownAction(","static int movementAction(","static int settledView(","static int intentShapeValid(","static int candidateMatchesMoveResult(","static int deriveMoveDelta(","int EspNativeGameplayDispatch_isReady(","EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_prepareMove(","EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_commitMoveBase(","EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackMoveBase(")),
        (events,("static int movementFlags(","static int phaseUnsafe(","static int rollbackTransaction(","int EspNativeGameplayMoveEvents_plainAdmission(","void EspNativeGameplayMoveEvents_onFrameResult(","int EspNativeGameplayMoveEvents_holdActivationFrame(","int EspNativeGameplayMoveEvents_commitActivationFrame(","EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_commitMove(","EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackMove(")),
        (mapstate,("static uint32_t fnv1a32(","int EspMapState_isReady(","int EspMapState_commitUncoverAt(")),
    ):
        bodies.extend(extract(source,sig) for sig in signatures)
    seed=extract(ROTATION_CHECKS,"static void seed(")
    with tempfile.TemporaryDirectory(prefix="subtype10-move-coordinator-") as directory:
        path=Path(directory)
        probe,exe=path/"probe.c",path/"probe"
        probe.write_text(ROTATION_STUBS+"\n"+STUBS+"\n"+macros+"\n"+
            events[begin:end]+"\nstatic MoveEventTransaction transaction;\n"+
            "\n\n".join(bodies+reveal_bodies(src))+"\n"+REVEAL_CHECKS+"\n"+seed+"\n"+CHECKS)
        subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
            "-I",str(include),str(probe),
            str(src/"esp_native_subtype10_move.c"),
            str(src/"esp_native_subtype10_frame_collection.c"),
            str(src/"esp_native_bsp_automap_collect.c"),
            str(src/"esp_native_subtype10_world.c"),
            str(src/"esp_native_gameplay_monster_activation_gate.c"),
            "-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
