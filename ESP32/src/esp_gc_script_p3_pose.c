/* Test-only exercise of actual native player view and orientation owners. */
#if defined(DOOMRPG_GC_SCRIPT_TEST) || (defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER)
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#define POSE_PREFIX "[CYDTEST] SCRIPT-POSE"
#else
#define POSE_PREFIX "[GC-SCRIPT-P3D]"
#endif
#include <stdio.h>
#include <string.h>
#include "esp_script_pose.h"
#include "esp_map_runtime.h"
#include "esp_map_script_state.h"
#define CHECK(x) do { if (!(x)) { printf(POSE_PREFIX " FAIL line=%d\n",__LINE__); return 0; } } while (0)
static int same(const EspPlayerViewState* v,const EspNativeGameplayTurnState* t) {
    return EspPlayerView_view() && EspNativeGameplayDispatch_view() &&
           memcmp(v,EspPlayerView_view(),sizeof(*v))==0 &&
           memcmp(t,EspNativeGameplayDispatch_view(),sizeof(*t))==0;
}
int EspGcScriptP3_pose(uint8_t map,uint16_t tile,uint8_t angle,uint8_t loadMap) {
    const EspMapRuntimeView* rt=EspMapRuntime_view();
    EspPlayerSpawnState spawn={0};
    EspScriptPoseTransaction tx, bad;
    EspMapScriptStateSnapshot script, after;
    uint32_t i, count=0, rejects=0;
    CHECK(rt && tile<1024U && EspMapScriptState_snapshot(&script));
    EspPlayerView_reset();
    EspNativeGameplayDispatch_reset();
    /* Explicit fixture: use header pose on hardware, consume only view-owner
     * pending bits. No world bootstrap or simulated effects are claimed. */
    spawn.tileIndex=tile; spawn.tileX=tile%32U; spawn.tileY=tile/32U;
    spawn.worldX=spawn.tileX*64U+32U; spawn.worldY=spawn.tileY*64U+32U;
    spawn.angle=angle; spawn.viewZ=36U; spawn.viewZOld=4U;
    spawn.spawnSource=ESP_PLAYER_SPAWN_SOURCE_HEADER; spawn.active=1U;
    spawn.facingRefreshPending=spawn.playerSetupPending=spawn.tileEnterPending=1U;
    spawn.targetMapId=map; spawn.gameplayLoadMapId=loadMap;
    CHECK(EspPlayerView_applySpawn(&spawn)==ESP_PLAYER_VIEW_APPLY_OK);
    CHECK(EspPlayerView_consumeHudRefresh(map,loadMap,0) &&
          EspPlayerView_consumePlayerSetup(map,loadMap,0) &&
          EspPlayerView_consumeTileEnter(map,loadMap,0) &&
          EspPlayerView_consumeFacing(map,loadMap,0) &&
          EspNativeGameplayDispatch_adoptView()==ESP_NATIVE_GAMEPLAY_DISPATCH_OK);
    for (i=0;i<rt->byteCodeCount;++i) {
        EspMapByteCode bc;
        int32_t sin,cos,dx,dy;
        CHECK(EspMapRuntime_getByteCode(i,&bc));
        if (bc.id!=1U) continue;
        CHECK(EspScriptPose_begin(&tx) && EspScriptPose_stage(&tx,bc.arg1));
        CHECK(same(&tx.beforeView,&tx.beforeTurn));
        CHECK(tx.intent.transientX==tx.intent.destX-tx.beforeTurn.viewCos/65536 &&
              tx.intent.transientY==tx.intent.destY+tx.beforeTurn.viewSin/65536);
        bad=tx; ++bad.afterView.viewZ;
        CHECK(!EspScriptPose_commit(&bad) && same(&tx.beforeView,&tx.beforeTurn));
        bad=tx; bad.arenaFNV^=1U;
        CHECK(!EspScriptPose_commit(&bad) && same(&tx.beforeView,&tx.beforeTurn));
        CHECK(!EspScriptPose_stage(&tx,0x20U) && tx.operand==bc.arg1);
        rejects+=3U;
        CHECK(EspScriptPose_commit(&tx) && same(&tx.afterView,&tx.afterTurn));
        CHECK(EspPlayerView_cardinalBasis(tx.intent.angle,&sin,&cos,&dx,&dy,0) &&
              tx.afterTurn.viewSin==sin && tx.afterTurn.viewCos==cos &&
              tx.afterTurn.viewStepX==dx && tx.afterTurn.viewStepY==dy &&
              tx.afterTurn.sequence==tx.beforeTurn.sequence);
        CHECK(tx.afterView.viewX==(int32_t)((bc.arg1&255U)*64U+32U) &&
              tx.afterView.viewY==(int32_t)(((bc.arg1>>8U)&255U)*64U+32U));
        CHECK(!EspScriptPose_commit(&tx));
        CHECK(EspScriptPose_rollback(&tx) && same(&tx.beforeView,&tx.beforeTurn) &&
              !EspScriptPose_rollback(&tx));
        rejects+=2U;
        /* Commit again to make the next real command start from changed pose. */
        CHECK(EspScriptPose_begin(&tx) && EspScriptPose_stage(&tx,bc.arg1) &&
              EspScriptPose_commit(&tx));
        ++count;
    }
    if (map==8U) {
        CHECK(count==15U);
        CHECK(EspScriptPose_begin(&tx) && EspScriptPose_stage(&tx,0x00800108U) &&
              EspScriptPose_stage(&tx,0x00801c07U) &&
              same(&tx.beforeView,&tx.beforeTurn) && EspScriptPose_commit(&tx) &&
              tx.afterView.viewX==480 && tx.afterView.viewY==1824 &&
              EspScriptPose_rollback(&tx) && same(&tx.beforeView,&tx.beforeTurn));
    } else CHECK(map==12U && count==45U);
    CHECK(EspMapScriptState_snapshot(&after) && memcmp(&script,&after,sizeof(script))==0);
    printf(POSE_PREFIX " PASS map=%u goto=%lu rollback=%lu rejected=%lu txBytes=%u script=exact settledPose=real render=no arrival=no\n",
           (unsigned)map,(unsigned long)count,(unsigned long)count,(unsigned long)rejects,
           (unsigned)sizeof(tx));
    EspNativeGameplayDispatch_reset();
    EspPlayerView_reset();
    return 1;
}
#endif
