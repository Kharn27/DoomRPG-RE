#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_registry.h"
#include "cyd_test_runtime_suite.h"
#include "cyd_test_resident_suite.h"
#include "cyd_test_live.h"
#include "cyd_test_lcd.h"
#include "cyd_test_res60.h"
#include "esp_map_catalog.h"
extern const CydTestSuite cydTestSaveSuite;
extern const CydTestSuite cydTestLoadUiSuite;
extern const CydTestSuite cydTestMissionStatsSuite;
extern const CydTestSuite cydTestMissionStorageSuite;
extern const CydTestSuite cydTestMissionReloadSuite;
extern const CydTestSuite cydTestMissionPickupSuite;
extern const CydTestSuite cydTestMissionCrateSuite;
extern const CydTestSuite cydTestMissionMonsterSuite;
extern const CydTestSuite cydTestMissionSecretSuite;
extern const CydTestSuite cydTestPickupBlinkSuite;
extern "C" const CydTestSuite cydTestScriptEntrySuite;
extern "C" const CydTestSuite cydTestScriptSpriteSuite;
extern "C" const CydTestSuite cydTestScriptCursorSuite;
extern "C" const CydTestSuite cydTestScriptPoseSuite;
extern "C" const CydTestSuite cydTestScriptPreviewSuite;
extern "C" const CydTestSuite cydTestScriptDialogSuite;
extern const CydTestSuite cydTestAudioNativeSuite;
extern const CydTestSuite cydTestPdmSuite;
extern const CydTestSuite cydTestPdmWorkerSuite;
extern const CydTestSuite cydTestPdmResidentSuite;
extern const CydTestSuite cydTestAudioSdGateSuite;
extern const CydTestSuite cydTestCreditsScrollSuite;
extern const CydTestSuite cydTestLevelUpUiSuite;
extern const CydTestSuite cydTestArsenalUiSuite;
extern const CydTestSuite cydTestInventoryUiSuite;
extern const CydTestSuite cydTestSubtype10Suite;
// Adapter registration lives here. No menu/runner changes for a new suite.
using namespace CydTestRuntimeSuite;
const CydTestSuite cydTestSuites[]={
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    cydTestHDPrimeSuite
#else
    {"bsp_catalog",ESP_MAP_CATALOG_COUNT,30000U,setupCase,inventoryStep,teardownCase,
     "BSP CATALOG",CYD_TEST_RUNTIME_ONLY,&context},
    {"runtime_replay",ESP_MAP_CATALOG_COUNT,30000U,setupCase,runtimeStep,teardownCase,
     "RUNTIME REPLAY",CYD_TEST_RUNTIME_ONLY,&context},
    cydTestResidentSuite,
    cydTestSaveSuite,
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
    cydTestRes60DoorSuite,
    cydTestRes60ResidentSuite,
    cydTestRes60EntrySuite
#else
    cydTestLiveSuite,
    cydTestTurnSuite,
    cydTestScriptEntrySuite,
    cydTestScriptSpriteSuite,
    cydTestScriptCursorSuite,
    cydTestScriptPoseSuite,
    cydTestScriptPreviewSuite,
    cydTestScriptDialogSuite,
    cydTestLcdSuite,
    cydTestLcdOwnersSuite,
    cydTestLoadUiSuite,
    cydTestMissionStatsSuite,
    cydTestMissionStorageSuite,
    cydTestMissionReloadSuite,
    cydTestMissionPickupSuite,
    cydTestMissionCrateSuite,
    cydTestMissionMonsterSuite,
    cydTestMissionSecretSuite,
    cydTestPickupBlinkSuite,
    cydTestAudioNativeSuite,
    cydTestPdmSuite,
    cydTestPdmWorkerSuite,
    cydTestPdmResidentSuite,
    cydTestAudioSdGateSuite,
    cydTestCreditsScrollSuite,
    cydTestLevelUpUiSuite,
    cydTestArsenalUiSuite,
    cydTestInventoryUiSuite,
    cydTestSubtype10Suite
#endif
#endif
};
static_assert(sizeof(cydTestSuites)/sizeof(cydTestSuites[0])<CYD_TEST_ALL,"bounded registry");
const uint8_t cydTestSuiteCount=sizeof(cydTestSuites)/sizeof(cydTestSuites[0]);
#endif
