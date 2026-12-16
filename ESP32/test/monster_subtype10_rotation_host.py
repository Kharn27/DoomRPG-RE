#!/usr/bin/env python3
"""C2b3a real rotation/gate/world plus extracted private owner bodies.
Controlled player, topology and render leaves; no CYD or full service emulation.
"""
from pathlib import Path
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract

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
CHECKS = r"""
static int render(void* context,uint8_t angle,int recovery){
    assert(context==&mode&&player.viewAngle==angle);
    if(recovery){
        ++recoveries;
        assert(angle==0U);
        if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(8U,10U,1U));
        return mode!=4U;
    }
    ++renders;
    assert(angle==64U);
    if(monsters.count)assert(EspNativeGameplayMonsterActivation_observeVisible(7U,10U,0U));
    if(mode==2U)assert(EspNativeGameplayMonsterActivation_observeVisible(999U,10U,0U));
    if(mode==3U)assert(!EspNativeGameplayMonsterActivation_observeVisible(1024U,10U,0U));
    return mode!=1U&&mode!=4U;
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
    assert(EspNativeSubtype10Rotation_run(123U,&before,&after,&old,&next,&result,render,&mode)==expected);
    if(expected==ESP_SUBTYPE10_ROTATION_COMMITTED){
        assert(renders==1U&&!recoveries&&result.committed&&player.viewAngle==64);
        assert(world->lifecycle.activeCount==(count?1U:0U));
        assert(EspNativeGameplayMonsterActivation_count()==(count?1U:0U));
    }else{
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
    return 0;
}
"""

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
        probe.write_text(STUBS + "\n" + "\n\n".join(bodies) + "\n" + CHECKS)
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(include), str(probe),
                        str(src / "esp_native_subtype10_rotation.c"),
                        str(src / "esp_native_subtype10_world.c"),
                        str(src / "esp_native_gameplay_monster_activation_gate.c"),
                        "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
