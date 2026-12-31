#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include <Arduino.h>
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
#include "cyd_test_storage.h"
extern "C" int EspNativeGameplaySave_cydTestSlot(uint8_t,int*);
namespace {
struct Context { int clean; };
Context context{};
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    c.clean=1;
    return id>=1U&&id<=ESP_LOAD_SAVE_SLOTS&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    // Guard denies *before* SD. No production file is opened, read or changed.
    if(CydTestStorage::allows("/DoomRPG-ESP32-slot01.sav")||
       CydTestStorage::allows("/DoomRPG-ESP32.sav")||
       CydTestStorage::allows("/DoomRPG-ESP32.cfg")||
       CydTestStorage::allows("/CYDTEST-slot01.sav/../DoomRPG-ESP32.sav")||
       !CydTestStorage::allows("/CYDTEST.cfg")||
       !CydTestStorage::allows("/CYDTEST.cfg.tmp")||
       !CydTestStorage::allows("/CYDTEST.cfg.bak"))return CYD_TEST_FAIL;
    if(!EspNativeGameplaySave_cydTestSlot(id,&c.clean))return CYD_TEST_FAIL;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] SAVE-ISOLATION PASS slot=%u namespace=CYDTEST legacy=disabled preview=1 rename=1 marker=1 userIO=0\n", "[CYDTEST] W1 1100 %u !\n"),id);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    const bool ok=c.clean&&CydTestFixture_idle();
    Serial.printf("[CYDTEST] SAVE-OWNER slot=%u idle=%u\n",id,ok);
    return ok;
}
}
extern const CydTestSuite cydTestSaveSuite={
    "save_isolation",ESP_LOAD_SAVE_SLOTS,30000U,setup,step,teardown,
    "SAVE ISOLATION",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
