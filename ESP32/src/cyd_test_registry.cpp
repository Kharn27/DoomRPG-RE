#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_registry.h"
#include "cyd_test_runtime_suite.h"
#include "cyd_test_resident_suite.h"
#include "cyd_test_live.h"
#include "cyd_test_lcd.h"
#include "esp_map_catalog.h"
extern const CydTestSuite cydTestSaveSuite;
extern const CydTestSuite cydTestLoadUiSuite;
extern const CydTestSuite cydTestAudioNativeSuite;
extern const CydTestSuite cydTestPdmSuite;
extern const CydTestSuite cydTestPdmWorkerSuite;
extern const CydTestSuite cydTestPdmResidentSuite;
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
    cydTestAudioNativeSuite,
    cydTestPdmSuite,
    cydTestPdmWorkerSuite,
    cydTestPdmResidentSuite,
    cydTestLoadUiSuite
};
static_assert(sizeof(cydTestSuites)/sizeof(cydTestSuites[0])<CYD_TEST_ALL,"bounded registry");
const uint8_t cydTestSuiteCount=sizeof(cydTestSuites)/sizeof(cydTestSuites[0]);
#endif
