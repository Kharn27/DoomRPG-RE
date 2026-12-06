#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include "cyd_test_runner.h"
#include "../test/boot_credits_scroll_fixture.h"
namespace {
CydTestResult setup(void*,uint8_t id){return id==1U||id==2U?CYD_TEST_PASS:CYD_TEST_FAIL;}
CydTestResult step(void*,uint8_t id){
    if(id==1U&&CreditsFixture::header()){
        Serial.println("[CYDTEST] CREDITS-SCROLL PASS case=1 header=1 negative=14");
        return CYD_TEST_PASS;
    }
    if(id==2U&&CreditsFixture::clock()){
        Serial.println("[CYDTEST] CREDITS-SCROLL PASS case=2 holds=4 transitions=3 wrap=1 delayedPresent=1");
        return CYD_TEST_PASS;
    }
    return CYD_TEST_FAIL;
}
int teardown(void*,uint8_t){return 1;}
}
extern const CydTestSuite cydTestCreditsScrollSuite={
    "credits_scroll",2U,5000U,setup,step,teardown,"CREDITS SCROLL",CYD_TEST_RUNTIME_ONLY,nullptr
};
#endif
