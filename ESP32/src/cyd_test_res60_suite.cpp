#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include <Arduino.h>
#include "cyd_test_res60.h"
#include "cyd_test_live.h"
namespace {
constexpr uint8_t maps[]={3,8,10,12};
struct Context { CydTestFixture fixture; };
Context context{};
static_assert(sizeof(Context)<=1024,"bounded RES60 runner context");
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    return id>=1U&&id<=sizeof(maps)&&CydTestLive_unbootedIdle()&&
        CydTestFixture_inventory(&c.fixture,maps[id-1U])?
        CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    return id>=1U&&id<=sizeof(maps)&&c.fixture.mapId==maps[id-1U]&&
        CydTestLive_unbootedIdle()&&PlatformVideo_cydTestRes60Door(&c.fixture)?
        CYD_TEST_PASS:CYD_TEST_FAIL;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    // The renderer has already handed back its own lease. Never reset a
    // foreign runtime; this fixture was used only for source identity.
    const bool ok=!c.fixture.ownsRuntime&&CydTestFixture_release(&c.fixture)&&CydTestLive_unbootedIdle();
    Serial.printf("[CYDTEST] RES60-OWNER map=%u idle=%u root=none\n",
        id>=1U&&id<=sizeof(maps)?maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
}
extern const CydTestSuite cydTestRes60DoorSuite={
    "res60_doors",4,60000U,setup,step,teardown,
    "RES60 DOORS",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
