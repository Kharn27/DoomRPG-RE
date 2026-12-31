#!/usr/bin/env python3
"""C2b3a real rotation/gate/world plus extracted private owner bodies.
Controlled player, topology and render leaves; no CYD or full service emulation.
"""
from pathlib import Path
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract
from monster_subtype10_collected_route_host import route_bodies, CHECKS as COLLECTED_CHECKS

STUBS = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_rotation.h"
#include "esp_native_subtype10_world.h"
static EspMapRuntimeView runtime;
static EspMapSpriteTopologyView topology;
static EspNativeGameplayMonsterRecord records[2];
static EspNativeGameplayMonsterPositionRecord positions[2];
static EspNativeGameplayMonsterView monsters;
static EspNativeGameplayMonsterPositionRecord* positionRecords;
static EspNativeGameplayMonsterPositionView positionView;
static EspNativeGameplayMonsterPositionSnapshot* pendingRestore;
static struct {
    struct { uint8_t active; uint32_t sourceArenaFNV1a; } view;
    struct { uint8_t active; } pending;
    EspNativeSubtype10DeathOrigins deathOrigins;
} combatOwner;
static uint8_t splashSequenceActive;
static EspNativeGameplayTurnState turnState;
static EspPlayerViewState player;
static unsigned renders, recoveries, mode, doors;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
int EspMapRuntime_isLoaded(void){return 1;}
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void){return &topology;}
int EspMapSpriteTopology_isReady(void){return 1;}
int EspNativeDoorAnimator_hasPendingFrames(void){return doors!=0U;}
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void){
    return monsters.count?&monsters:NULL;
}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void){return NULL;}
int EspNativeGameplayDestructibleTurn_flush(void){assert(0);return 0;}
EspPlayerViewTurnStatus EspPlayerView_commitPreparedTurn(
    const EspPlayerViewState* before,const EspPlayerViewState* after){
    if(memcmp(&player,before,sizeof player))return ESP_PLAYER_VIEW_TURN_STALE;
    player=*after;return ESP_PLAYER_VIEW_TURN_OK;
}
"""
STUBS += r"""
#include "esp_map_automap_state.h"
static uint8_t revealStorage[130], revealBaseline[130], rawSprites[5120], rawTypes[1024], rawSubtypes[1024], rawLinks[2048], arenaByte;
static uint8_t* automapStorage;
static EspMapAutomapStateView automapView, revealBaselineView;
static unsigned collectQueries;
static void checkRevealUnchanged(void){
    assert(!memcmp(revealStorage,revealBaseline,sizeof revealStorage));
    assert(!memcmp(&automapView,&revealBaselineView,sizeof automapView));
}
int EspNativeBspVisibility_mapSpriteVisible(
    const EspNativeBspVisibilityState* state,uint32_t sprite,uint32_t* leaf){
    assert(state&&leaf&&(sprite==7U||sprite==8U));
    checkRevealUnchanged();
    assert(!EspNativeGameplayMonsterActivation_count());
    ++collectQueries;*leaf=0U;return 1;
}
"""
REVEAL_CHECKS = r"""
static void seedReveal(void){
    runtime.arena=&arenaByte;runtime.nodeCount=1U;runtime.lineCount=9U;
    runtime.mapSprites=rawSprites;runtime.mapSpriteBytes=sizeof rawSprites;
    topology.entityTypes=rawTypes;topology.entitySubTypes=rawSubtypes;
    topology.linkStatesLE=rawLinks;
    automapStorage=revealStorage;memset(revealStorage,0,sizeof revealStorage);
    memset(&automapView,0,sizeof automapView);
    automapView.lineCount=9U;automapView.spriteCount=1024U;
    automapView.lineBitsetBytes=2U;automapView.spriteBitsetBytes=128U;
    automapView.storageBytes=sizeof revealStorage;
    automapView.lineRevealedBits=revealStorage;
    automapView.spriteRevealedBits=revealStorage+2U;
    refreshFNV();
    assert(EspMapAutomapState_setLineRevealed(0U,1U));
    assert(EspMapAutomapState_setSpriteRevealed(2U,1U));
    memcpy(revealBaseline,revealStorage,sizeof revealStorage);
    revealBaselineView=automapView;collectQueries=0U;
}
static void finishCollection(EspNativeSubtype10FrameCollection* collection,int recovery){
    EspNativeBspVisibilityState state={0};
    uint8_t memo[128];memset(memo,0xff,sizeof memo);
    uint16_t reused=99U;
    unsigned sprite=recovery?8U:7U;
    checkRevealUnchanged();
    if((!recovery&&mode==20U)||(recovery&&mode==23U))return;
    state.nodes=1U;state.visibleLeaves[0]=1U;
    state.visibleAutomapLines[0]=recovery?4U:2U;
    memo[sprite>>3U]&=(uint8_t)~(1U<<(sprite&7U));
    const int ok=EspNativeSubtype10FrameCollection_collectFinal(collection,&state,memo,&reused);
    if(!recovery&&mode==3U)assert(!ok&&reused==0U);
    else assert(ok&&reused==1023U);
    if(!recovery&&mode==21U)
        assert(!EspNativeSubtype10FrameCollection_collectFinal(collection,&state,memo,&reused)&&!reused);
    checkRevealUnchanged();
}
static void checkRevealCommitted(void){
    assert(automapView.lineRevealedCount==2U&&automapView.spriteRevealedCount==2U);
    assert(revealStorage[0]==3U&&revealStorage[2]==0x84U);
    assert(automapView.stateFNV1a==revealFNV32(revealStorage,sizeof revealStorage));
    assert(collectQueries==1U);
}
"""
CHECKS = r"""
static int render(void* context,uint8_t angle,int recovery,EspNativeSubtype10FrameCollection* collection){
    assert(context==&mode&&player.viewAngle==angle);
    if(recovery){
        ++recoveries;
        assert(angle==0U);
        if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(8U,10U,1U));
        finishCollection(collection,1);
        return mode!=4U;
    }
    ++renders;
    assert(angle==64U);
    if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(7U,10U,0U));
    if(mode==2U)assert(EspNativeGameplayMonsterActivation_observeVisible(999U,10U,0U));
    if(mode==3U)assert(!EspNativeGameplayMonsterActivation_observeVisible(1024U,10U,0U));
    finishCollection(collection,0);
    return mode!=1U&&mode!=4U&&mode!=22U&&mode!=23U;
}
static void seed(unsigned count,int known){
    EspNativeGameplayMonsterActivation_reset();
    memset(&runtime,0,sizeof runtime);memset(&topology,0,sizeof topology);
    memset(&monsters,0,sizeof monsters);memset(&positionView,0,sizeof positionView);
    memset(records,0,sizeof records);memset(positions,0,sizeof positions);
    memset(&combatOwner,0,sizeof combatOwner);memset(&player,0,sizeof player);
    memset(&turnState,0,sizeof turnState);
    positionRecords=NULL;pendingRestore=NULL;splashSequenceActive=0U;
    renders=recoveries=mode=doors=0U;
    runtime.arenaFNV1a=123U;runtime.mapSpriteCount=topology.spriteCount=1024U;
    topology.enemyCount=count;monsters.count=count;monsters.sourceArenaFNV1a=123U;
    monsters.records=records;
    EspNativeGameplayMonsterPositionView empty={0};
    empty.sourceArenaFNV1a=123U;empty.active=1U;
    if(count){
        positionRecords=positions;positionView.records=positions;
        positionView.count=count;positionView.active=1U;
        positionView.sourceArenaFNV1a=123U;positionView.ownerBytes=count*sizeof positions[0];
        for(unsigned i=0;i<count;++i){
            records[i].spriteIndex=positions[i].spriteIndex=(uint16_t)(i+7U);
            records[i].alive=1U;records[i].subtype=10U;records[i].defTile=(uint16_t)i;
            positions[i].worldX=(uint16_t)(32U+i*64U);positions[i].worldY=32U;
            positions[i].tileIndex=(uint16_t)i;
        }
        positionView.stateFNV1a=recordsFNV();
    }
    assert(EspNativeSubtype10World_begin(known?ESP_SUBTYPE10_WORLD_FRESH_MAP:
        ESP_SUBTYPE10_WORLD_LEGACY_LOAD,&monsters,count?&positionView:&empty,
        known?&combatOwner.deathOrigins:NULL));
    player.active=1U;turnState.active=1U;
    seedReveal();
}
static void exercise(unsigned count,int known,unsigned testMode,
    EspNativeSubtype10RotationResult expected){
    seed(count,known);mode=testMode;
    if(mode==5U)doors=1U;
    if(mode==6U)records[0].alive=0U; /* unmirrored death */
    if(mode==7U)combatOwner.pending.active=1U;
    if(mode==8U)positionView.stateFNV1a^=1U;
    if(mode==9U)topology.enemyCount=1U;
    if(mode==10U)pendingRestore=(EspNativeGameplayMonsterPositionSnapshot*)&positionView;
    const EspNativeSubtype10World* world=EspNativeSubtype10World_view(123U);
    const EspNativeSubtype10World beforeWorld=*world;
    EspPlayerViewState before=player,after=player;
    EspNativeGameplayTurnState old=turnState,next=turnState;
    after.viewAngle=after.destAngle=64;
    next.destAngle=64U;next.sequence=1U;next.lastAction=ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT;
    EspNativeGameplayDispatchResult result={0};
    result.sequence=1U;result.action=next.lastAction;result.angleDelta=64;
    result.angleAfter=64U;result.prepared=1U;
    if(mode==11U)old.sequence=99U; /* stale dispatch */
    if(mode==24U)automapStorage=NULL;
    assert(EspNativeSubtype10Rotation_run(123U,&before,&after,&old,&next,&result,render,&mode)==expected);
    if(expected==ESP_SUBTYPE10_ROTATION_COMMITTED){
        assert(renders==1U&&!recoveries&&result.committed&&player.viewAngle==64);
        checkRevealCommitted();
        assert(world->lifecycle.activeCount==(count?1U:0U));
        assert(EspNativeGameplayMonsterActivation_count()==(count?1U:0U));
    }else{
        checkRevealUnchanged();
        assert(!memcmp(world,&beforeWorld,sizeof beforeWorld));
        assert(!EspNativeGameplayMonsterActivation_count());
        assert(!memcmp(&player,&before,sizeof before)&&!result.committed);
        if(expected==ESP_SUBTYPE10_ROTATION_REJECTED)assert(!renders&&!recoveries&&!result.rolledBack);
        else assert(renders==1U&&recoveries==1U&&result.rolledBack);
    }
    EspNativeMonsterActivationCapture probe={0};
    assert(EspNativeGameplayMonsterActivation_beginCapture(123U,&probe));
    assert(EspNativeGameplayMonsterActivation_abortCapture(&probe,probe.ticket));
    assert(EspNativeSubtype10World_retire(123U));
}
int main(void){
    exercise(0,1,0,ESP_SUBTYPE10_ROTATION_COMMITTED);
    exercise(2,1,0,ESP_SUBTYPE10_ROTATION_COMMITTED);
    for(unsigned i=1;i<=3;++i)exercise(2,1,i,ESP_SUBTYPE10_ROTATION_ROLLED_BACK);
    exercise(2,1,4,ESP_SUBTYPE10_ROTATION_FATAL);
    exercise(2,0,0,ESP_SUBTYPE10_ROTATION_REJECTED);
    for(unsigned i=5;i<=8;++i)exercise(2,1,i,ESP_SUBTYPE10_ROTATION_REJECTED);
    exercise(0,1,9,ESP_SUBTYPE10_ROTATION_REJECTED);
    exercise(2,1,10,ESP_SUBTYPE10_ROTATION_REJECTED);
    exercise(2,1,11,ESP_SUBTYPE10_ROTATION_REJECTED);
    puts("[SUBTYPE10-B5MC2B3A-ROTATION] PASS commit=2 rollback=3 fatal=1 refused=8 actualOwners=yes recovery=discard-only provider=INVALID");
    for(unsigned i=20U;i<=22U;++i)exercise(2,1,i,ESP_SUBTYPE10_ROTATION_ROLLED_BACK);
    exercise(2,1,23U,ESP_SUBTYPE10_ROTATION_FATAL);
    exercise(2,1,24U,ESP_SUBTYPE10_ROTATION_REJECTED);
    puts("[SUBTYPE10-B5MC2B3B2C3-ROTATION] PASS commit=2 extraRollback=3 extraFatal=1 extraRefused=1 automap=actual recovery=discard-only provider=INVALID");
    return 0;
}
"""


def reveal_bodies(src: Path):
    source=(src/"esp_map_automap_state.c").read_text()
    signatures=("static uint32_t fnv1a32(","static uint8_t bitGet(","static void bitSet(",
        "static void refreshFNV(","int EspMapAutomapState_isReady(",
        "const EspMapAutomapStateView* EspMapAutomapState_view(",
        "int EspMapAutomapState_getSpriteRevealed(","int EspMapAutomapState_setLineRevealed(",
        "int EspMapAutomapState_setSpriteRevealed(","static int revealMaskValid(",
        "static int revealOwnerValid(","int EspMapAutomapState_beginReveal(",
        "int EspMapAutomapState_revealBatchValid(","int EspMapAutomapState_commitReveal(")
    return [extract(source,sig).replace("fnv1a32(","revealFNV32(") for sig in signatures]

def run_rotation(src: Path, include: Path) -> None:
    position = (src / "esp_native_gameplay_monster_position.c").read_text()
    combat = (src / "esp_native_gameplay_monster_combat.c").read_text()
    dispatch = (src / "esp_native_gameplay_dispatch.c").read_text()
    bodies = [
        extract(position, "static uint32_t fnvByte("),
        extract(position, "static uint32_t fnv16("),
        extract(position, "static uint32_t recordsFNV("),
        extract(position, "int EspNativeGameplayMonsterPosition_borrow("),
        extract(combat, "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_freshDeathOrigins("),
        extract(combat, "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_quiescentDeathOrigins("),
        extract(dispatch, "static int candidateMatchesResult("),
        extract(dispatch, "int EspNativeGameplayDispatch_isReady("),
        extract(dispatch, "EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_commitTurn("),
        extract(dispatch, "EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackTurn("),
    ]
    with tempfile.TemporaryDirectory(prefix="subtype10-rotation-") as directory:
        path = Path(directory)
        probe = path / "probe.c"
        exe = path / "probe"
        checks = CHECKS.replace("int main(void){", COLLECTED_CHECKS + "\nint main(void){", 1)
        checks = checks.replace("    return 0;\n}\n", "    runCollectedRoutes();\n    return 0;\n}\n", 1)
        probe.write_text(STUBS + "\n" + "\n\n".join(bodies+reveal_bodies(src)) +
                         "\n" + REVEAL_CHECKS + "\n" + route_bodies(src) + "\n" + checks)
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(include), "-I", str(src), str(probe),
                        str(src / "esp_native_subtype10_rotation.c"),
                        str(src / "esp_native_subtype10_frame_collection.c"),
                        str(src / "esp_native_bsp_automap_collect.c"),
                        str(src / "esp_native_subtype10_world.c"),
                        str(src / "esp_native_gameplay_monster_activation_gate.c"),
                        "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
