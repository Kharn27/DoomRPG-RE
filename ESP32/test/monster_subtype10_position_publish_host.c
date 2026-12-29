/* Host-only bridge: keep the original pointer oracle's isolated types out of
 * DoomRPG.h. Real publisher/position/topology/RNG/projection are linked.
 * Only planner capture, player, logical MonsterState and rendering are controlled. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_rng_replay_guard.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_runtime.h"
#include "esp_player_view_state.h"

static DoomRPG_t root;
static EspNativeRootOwners_t roots;
static EspPlayerViewState player;
static unsigned renderCalls, failFirst;
static unsigned hostClock=12345U;
static const char* deathMap;
void hostDeathExercise(uint16_t sprite,const char* map,unsigned moved);
void hostDeathClock(unsigned now){hostClock=now;}
static EspNativeGameplayMonsterPositionRecord source, dest;
unsigned int DoomRPG_GetTimeMS(void){return 12345U;}
unsigned int DoomRPG_GetUpTimeMS(void){return hostClock;}
EspNativeRootOwners_t* EspNativeRootOwners_live(void){return &roots;}
const EspPlayerViewState* EspPlayerView_view(void){return &player;}
/* This direct capture is deliberately not backed by a scheduler receipt. */
int EspNativeGameplayMonsterTurn_movementGate(uint16_t sprite,uint16_t tile,
        int* ready,uint8_t* aiByte) {
    (void)sprite; (void)tile; (void)ready; (void)aiByte;
    return 0;
}
void hostSetCrateMap(void){memset(&player,0,sizeof player);player.active=1U;player.targetMapId=1U;player.spawnApplied=1U;}
static void checkPosition(const EspNativeGameplayMonsterPositionRecord* expected){
    const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(expected->spriteIndex);
    uint8_t t,s;uint16_t l,o;
    assert(p&&!memcmp(p,expected,sizeof *p));
    assert(EspMapSpriteTopology_getEntity(expected->spriteIndex,&t,&s,&l,&o));
    assert((l&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==expected->tileIndex&&o);
}
int hostDirectFrameActive(void);
int hostDirectFrame(struct Render_s* render,uint8_t angle,EspNativeGameplayFrameStats* stats);
int EspNativeGameplayFrame_renderTurn(struct Render_s* render,uint8_t angle,
                                      EspNativeGameplayFrameStats* stats){
    if(hostDirectFrameActive())return hostDirectFrame(render,angle,stats);
    (void)render;(void)angle;
    ++renderCalls;
    memset(stats,0,sizeof *stats);
    if(renderCalls==1U){
        EspMapSprite sprite;
        checkPosition(&dest);
        assert(EspNativeGameplayMonsterMovementPublish_isProjected(dest.spriteIndex));
        assert(EspMapRuntime_getMapSprite(dest.spriteIndex,&sprite));
        assert(sprite.x==dest.worldX&&sprite.y==dest.worldY);
        if(failFirst)return 0;
    }else{
        assert(failFirst&&renderCalls==2U);
        checkPosition(&source);
        assert(!EspNativeGameplayMonsterMovementPublish_isProjected(source.spriteIndex));
    }
    stats->finalPresented=1U;
    return 1;
}
unsigned hostPublishExercise(const EspNativeGameplayMonsterPositionRecord* before,
                             const EspNativeGameplayMonsterPositionRecord* after,
                             uint8_t subtype,unsigned checkpoint){
    source=*before;dest=*after;
    hostSetCrateMap();
    /* Non-aligned destination player: exactly one move-choice RNG draw.
     * This is an injected planner result, not a legal path or special AI turn. */
    player.viewX=player.destX=(before->worldX==32U?96U:32U);
    player.viewY=player.destY=(before->worldY==32U?96U:32U);
    EspMapSpriteTopologyRelink tx;
    assert(EspMapSpriteTopology_prepareRelink(before->spriteIndex,after->tileIndex,&tx));
    uint32_t posFNV=EspNativeGameplayMonsterPosition_fingerprint();
    uint32_t topoFNV=EspMapSpriteTopology_view()->stateFNV1a;
    EspNativeGameplayMonsterMovementView movement={0};
    movement.plannedMoves=1U;
    movement.lastSpriteIndex=before->spriteIndex;
    movement.lastSourceTile=before->tileIndex;
    movement.lastDestTile=after->tileIndex;
    Random_t* live=EspNativeProcessRng_live();
    Random_t start;
    memset(&start,0,sizeof start);
    for(unsigned i=0;i<RANDTABLESIZE;++i)start.randTable[i]=(uint8_t)(i*13U+7U);
    start.nextRand=4;
    unsigned loaded=0;
    for(unsigned outcome=0;outcome<2U;++outcome){
        EspNativeRngReplayGuard_reset();*live=start;
        EspNativeGameplayMonsterMovementPublish_reset();
        EspNativeGameplayMonsterMovementPublish_capturePrepared(before,after);
        renderCalls=0U;failFirst=outcome==0U;
        EspNativeGameplayMonsterMovementPublishResult result;
        int status=EspNativeGameplayMonsterMovementPublish_afterProbeWithView(
            &root,"NO-IMMEDIATE-ATTACK",NULL,0U,0U,&movement,&result);
        if(subtype==10U){
            /* A special member without a current scheduler receipt is refused. */
            assert(!status&&!result.committed&&!renderCalls&&!memcmp(live,&start,sizeof start));
        }else if(failFirst){
            assert(!status&&!result.committed&&result.recoveryRendered&&renderCalls==2U);
            assert(!memcmp(live,&start,sizeof start));
        }else{
            Random_t expected=start;++expected.nextRand;
            assert(status&&result.committed&&result.rngCalls==1U&&renderCalls==1U);
            assert(!memcmp(live,&expected,sizeof expected));
            assert(result.positionFNVBefore==posFNV&&result.topologyFNVBefore==topoFNV);
            assert(result.positionFNVAfter==EspNativeGameplayMonsterPosition_fingerprint());
            assert(result.topologyFNVAfter==EspMapSpriteTopology_view()->stateFNV1a);
            checkPosition(after);
            if(deathMap)hostDeathExercise(after->spriteIndex,deathMap,1U);
            if(checkpoint){
                /* Restore only the actual position snapshot over still-committed
                 * topology; this is not a full SAVE/LOAD or topology restore. */
                EspNativeGameplayMonsterPositionSnapshot snap,restored;
                assert(EspNativeGameplayMonsterPosition_snapshot(&snap));
                EspNativeGameplayMonsterMovementPublish_reset();
                EspNativeGameplayMonsterPosition_reset();
                assert(EspNativeGameplayMonsterPosition_stageRestore(&snap));
                assert(EspNativeGameplayMonsterPosition_ensure());
                assert(EspNativeGameplayMonsterPosition_snapshot(&restored));
                assert(!memcmp(&snap,&restored,sizeof snap));
                assert(EspNativeGameplayMonsterMovementPublish_adoptCheckpointPositions());
                /* If moved position equals raw source, projection is redundant. */
                EspMapSprite raw,projected;
                assert(EspMapRuntime_getMapSpriteBase(after->spriteIndex,&raw));
                assert(EspNativeGameplayMonsterMovementPublish_isProjected(after->spriteIndex)==
                       (raw.x!=after->worldX||raw.y!=after->worldY));
                assert(EspMapRuntime_getMapSprite(after->spriteIndex,&projected));
                assert(projected.x==after->worldX&&projected.y==after->worldY);
                loaded=1U;
            }
            /* Test teardown of successful commit, not a claimed publisher rollback. */
            EspNativeGameplayMonsterMovementPublish_reset();
            assert(EspMapSpriteTopology_rollbackPreparedRelink(&tx));
            assert(EspNativeGameplayMonsterPosition_rollbackPrepared(after,before));
        }
        checkPosition(before);
        assert(!EspNativeGameplayMonsterMovementPublish_isProjected(before->spriteIndex));
        assert(EspNativeGameplayMonsterPosition_fingerprint()==posFNV);
        assert(EspMapSpriteTopology_view()->stateFNV1a==topoFNV);
    }
    *live=start;
    EspNativeRngReplayGuard_reset();
    EspNativeGameplayMonsterMovementPublish_reset();
    return loaded;
}

void hostDeathMoved(const EspNativeGameplayMonsterPositionRecord* before,const EspNativeGameplayMonsterPositionRecord* after,uint8_t subtype,const char* map){
    assert(!deathMap&&map);
    deathMap=map;
    assert(!hostPublishExercise(before,after,subtype,0U));
    deathMap=NULL;
}
