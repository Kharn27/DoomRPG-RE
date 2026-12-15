/* Runtime-only lease. No real gameplay effect dispatch. */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_fixture.h"
#include "cyd_test_runner.h"
#include "esp_map_script_state.h"
#include "esp_native_gameplay_dispatch.h"
#include <stdio.h>
extern int EspGcScriptP3_cases(uint8_t map);
extern int EspGcScriptP3_pose(uint8_t map,uint16_t tile,uint8_t angle,uint8_t loadMap);
static const uint8_t maps[]={7U,8U,12U};
typedef struct {
    CydTestFixture source;
    uint8_t ownsScript;
} CursorCase;
static void* contextOwner;
static void* poseContextOwner;
static CydTestResult acquire(CursorCase* c,uint8_t map){
    if(c->ownsScript||EspMapScriptState_isReady()||EspPlayerView_isReady()||
       EspNativeGameplayDispatch_isReady()||!CydTestFixture_idle())return CYD_TEST_FAIL;
    if(!CydTestFixture_inventory(&c->source,map)||!CydTestFixture_acquire(&c->source))
        return CYD_TEST_FAIL;
    c->ownsScript=1U;
    if(!EspMapScriptState_buildFromRuntime()||!EspMapScriptState_isReady())
        return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
static CydTestResult setup(void* p,uint8_t id){
    if(!id||id>sizeof(maps))return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1U];
    if(acquire((CursorCase*)p,map)!=CYD_TEST_PASS)return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-CURSOR BEGIN map=%u arenaFNV=%08lx effects=modeled session=NOT_STARTED\n", "[CYDTEST] W1 1001 %u %08lx !\n"),
           (unsigned)map,(unsigned long)CydTestFixture_witness(map)->fnv);
    return CYD_TEST_PASS;
}
static CydTestResult step(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(!id||id>sizeof(maps)||!c->ownsScript||!CydTestFixture_matches(&c->source))return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1U];
    const uint32_t before=EspMapScriptState_fingerprint();
    if(!EspGcScriptP3_cases(map)||!EspMapScriptState_isReady()||
       EspMapScriptState_fingerprint()!=before||!CydTestFixture_matches(&c->source))
        return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-CURSOR PASS map=%u rollback=exact immutable=1 effects=not-dispatched\n", "[CYDTEST] W1 1002 %u !\n"),(unsigned)map);
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(c->ownsScript){EspMapScriptState_reset();c->ownsScript=0;}
    const int ok=CydTestFixture_release(&c->source)&&!EspMapScriptState_isReady();
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-CURSOR OWNER map=%u idle=%u\n", "[CYDTEST] W1 1003 %u %u !\n"),
        id&&id<=sizeof(maps)?(unsigned)maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, CursorCase, contextOwner, setup, step, teardown)
const CydTestSuite cydTestScriptCursorSuite={
    "scripts_cursor",3U,30000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS CURSOR",CYD_TEST_RUNTIME_ONLY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};

/* Cursor and pose use independent lazy leases; only the selected case owns RAM. */
static const uint8_t poseMaps[]={8U,12U};
static CydTestResult poseSetup(void* p,uint8_t id){
    if(!id||id>sizeof(poseMaps))return CYD_TEST_FAIL;
    CursorCase* c=(CursorCase*)p;
    const uint8_t map=poseMaps[id-1U];
    if(acquire(c,map)!=CYD_TEST_PASS)return CYD_TEST_FAIL;
    const EspBspInventory* i=&c->source.inventory;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-POSE BEGIN map=%u arenaFNV=%08lx tile=%u angle=%u loadMap=%u session=NOT_STARTED\n", "[CYDTEST] W1 1004 %u %08lx %u %u %u !\n"),
           (unsigned)map,(unsigned long)CydTestFixture_witness(map)->fnv,
           (unsigned)i->spawnIndex,(unsigned)i->spawnDirection,(unsigned)i->loadMapId);
    return CYD_TEST_PASS;
}
static CydTestResult poseStep(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(!id||id>sizeof(poseMaps)||!c->ownsScript||
       EspPlayerView_isReady()||EspNativeGameplayDispatch_isReady()||
       !CydTestFixture_matches(&c->source))return CYD_TEST_FAIL;
    const uint8_t map=poseMaps[id-1U];
    const EspBspInventory* i=&c->source.inventory;
    const uint32_t before=EspMapScriptState_fingerprint();
    const int ok=EspGcScriptP3_pose(map,i->spawnIndex,i->spawnDirection,i->loadMapId);
    /* The shared oracle resets both on success; on assertion failure we
     * still own both, and must release them before releasing the runtime. */
    if(!ok){EspNativeGameplayDispatch_reset();EspPlayerView_reset();return CYD_TEST_FAIL;}
    if(EspPlayerView_isReady()||EspNativeGameplayDispatch_isReady()||
       !EspMapScriptState_isReady()||EspMapScriptState_fingerprint()!=before||
       !CydTestFixture_matches(&c->source))return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-POSE VERIFIED map=%u immutable=1 script=exact replacement=%u viewIdle=1 turnIdle=1\n", "[CYDTEST] W1 1005 %u %u !\n"),
           (unsigned)map,(unsigned)(map==8U));
    return CYD_TEST_PASS;
}
static int poseTeardown(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(c->ownsScript){EspMapScriptState_reset();c->ownsScript=0;}
    const int ok=CydTestFixture_release(&c->source)&&!EspMapScriptState_isReady()&&
        !EspPlayerView_isReady()&&!EspNativeGameplayDispatch_isReady();
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-POSE OWNER map=%u idle=%u\n", "[CYDTEST] W1 1006 %u %u !\n"),
           id&&id<=sizeof(poseMaps)?(unsigned)poseMaps[id-1U]:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(poseContextLazy, CursorCase, poseContextOwner, poseSetup, poseStep, poseTeardown)
const CydTestSuite cydTestScriptPoseSuite={
    "scripts_pose",2U,30000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS POSE",CYD_TEST_RUNTIME_ONLY,CYD_TEST_LAZY_CONTEXT(poseContextLazy)
};
#endif
