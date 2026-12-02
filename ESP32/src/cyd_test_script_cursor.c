/* Runtime-only lease. No real gameplay effect dispatch. */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_fixture.h"
#include "cyd_test_runner.h"
#include "esp_map_script_state.h"
#include <stdio.h>
extern int EspGcScriptP3_cases(uint8_t map);
static const uint8_t maps[]={7U,8U,12U};
typedef struct {
    CydTestFixture source;
    uint8_t ownsScript;
} CursorCase;
static CursorCase context;
static CydTestResult setup(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(!id||id>sizeof(maps)||c->ownsScript||EspMapScriptState_isReady()||
       !CydTestFixture_idle())return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1U];
    if(!CydTestFixture_inventory(&c->source,map)||!CydTestFixture_acquire(&c->source))
        return CYD_TEST_FAIL;
    c->ownsScript=1U;
    if(!EspMapScriptState_buildFromRuntime()||!EspMapScriptState_isReady())
        return CYD_TEST_FAIL;
    printf("[CYDTEST] SCRIPT-CURSOR BEGIN map=%u arenaFNV=%08lx effects=modeled session=NOT_STARTED\n",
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
    printf("[CYDTEST] SCRIPT-CURSOR PASS map=%u rollback=exact immutable=1 effects=not-dispatched\n",(unsigned)map);
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    CursorCase* c=(CursorCase*)p;
    if(c->ownsScript){EspMapScriptState_reset();c->ownsScript=0;}
    const int ok=CydTestFixture_release(&c->source)&&!EspMapScriptState_isReady();
    printf("[CYDTEST] SCRIPT-CURSOR OWNER map=%u idle=%u\n",
        id&&id<=sizeof(maps)?(unsigned)maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
const CydTestSuite cydTestScriptCursorSuite={
    "scripts_cursor",3U,30000U,setup,step,teardown,
    "SCRIPTS CURSOR",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
