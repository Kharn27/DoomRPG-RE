#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "esp_gc_script_entry_witness.h"
#include "platform_video_c_bridge.h"
#include <esp_timer.h>
#include <stdio.h>

typedef struct ScriptEntryCase {
    CydTestLive live;
    EspGcScriptEntrySnapshot before;
    uint8_t checked;
} ScriptEntryCase;
static void* contextOwner;

static int capture(void* p,const EspPlayerSpawnState* spawn){
    ScriptEntryCase* c=(ScriptEntryCase*)p;
    return spawn&&spawn->targetMapId==12U&&EspGcScriptEntry_capture(&c->before);
}
static int validate(void* p,const EspPlayerSpawnState* spawn){
    ScriptEntryCase* c=(ScriptEntryCase*)p;
    if(!EspGcScriptEntry_validateReactor(spawn,&c->before))return 0;
    c->checked=1U;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-ENTRY PASS map=12 tile=229 angle=192 event=4 global=83 initial=1 rotation=1 flags=4000040f/40000400 string=2 empty=yes state=0 script=exact world=exact facing=real hudClear=real override=no\n", "[CYDTEST] W1 1015 !\n"));
    return 1;
}
static CydTestResult setup(void* p,uint8_t id){
    ScriptEntryCase* c=(ScriptEntryCase*)p;
    if(id!=1U||c->live.owns)return CYD_TEST_FAIL;
    c->checked=0;
    return CydTestLive_beginObserved(&c->live,12U,
        (uint32_t)(esp_timer_get_time()/1000LL),capture,validate,c)
        ?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static CydTestResult step(void* p,uint8_t id){
    ScriptEntryCase* c=(ScriptEntryCase*)p;
    if(id!=1U||!c->checked)return CYD_TEST_FAIL;
    const CydTestResult status=CydTestLive_poll(&c->live);
    if(status!=CYD_TEST_PASS)return status;
    if(!Esp32PlatformVideo_framebuffer()||Esp32PlatformVideo_framebufferSizeBytes()!=38400U)
        return CYD_TEST_FAIL;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-ACTIVE PASS map=12 session=1 immutable=1 framebuffer=38400 audio=not-serviced checkpoint=none\n", "[CYDTEST] W1 1016 !\n"));
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    ScriptEntryCase* c=(ScriptEntryCase*)p;
    const int ok=CydTestLive_release(&c->live);
    c->checked=0;
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",id==1U?12U:0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, ScriptEntryCase, contextOwner, setup, step, teardown)
const CydTestSuite cydTestScriptEntrySuite={
    "scripts_entry",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS ENTRY",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
#endif
