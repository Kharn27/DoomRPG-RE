#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_registry.h"
#include "cyd_test_runtime_suite.h"
#include "cyd_test_resident_suite.h"
#include "cyd_test_live.h"
#include "cyd_test_lcd.h"
#include "esp_map_catalog.h"
extern const CydTestSuite cydTestSaveSuite;
extern const CydTestSuite cydTestMissionStatsSuite;
extern const CydTestSuite cydTestMissionStorageSuite;
extern const CydTestSuite cydTestMissionReloadSuite;
extern const CydTestSuite cydTestMissionPickupSuite;
extern const CydTestSuite cydTestMissionCrateSuite;
extern const CydTestSuite cydTestMissionMonsterSuite;
extern const CydTestSuite cydTestMissionSecretSuite;
// Adapter registration lives here. No menu/runner changes for a new suite.
using namespace CydTestRuntimeSuite;
const CydTestSuite cydTestSuites[]={
    {"bsp_catalog",ESP_MAP_CATALOG_COUNT,30000U,setupCase,inventoryStep,teardownCase,
     "BSP CATALOG",CYD_TEST_RUNTIME_ONLY,&context},
    {"runtime_replay",ESP_MAP_CATALOG_COUNT,30000U,setupCase,runtimeStep,teardownCase,
     "RUNTIME REPLAY",CYD_TEST_RUNTIME_ONLY,&context},
    cydTestResidentSuite,
    cydTestSaveSuite,
    cydTestLiveSuite,
    cydTestTurnSuite,
    cydTestLcdSuite,
    cydTestLcdOwnersSuite,
    cydTestMissionStatsSuite,
    cydTestMissionStorageSuite,
    cydTestMissionReloadSuite,
    cydTestMissionPickupSuite,
    cydTestMissionCrateSuite,
    cydTestMissionMonsterSuite,
    cydTestMissionSecretSuite
};
static_assert(sizeof(cydTestSuites)/sizeof(cydTestSuites[0])<CYD_TEST_ALL,"bounded registry");
const uint8_t cydTestSuiteCount=sizeof(cydTestSuites)/sizeof(cydTestSuites[0]);
#endif
