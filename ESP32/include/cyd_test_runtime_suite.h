#ifndef DOOMRPG_CYD_TEST_RUNTIME_SUITE_H
#define DOOMRPG_CYD_TEST_RUNTIME_SUITE_H
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
struct CydTestRuntimeContext {
    CydTestFixture fixture;
    uint32_t pakBytes,pakData,pakEntries;
    uint8_t step;
};
namespace CydTestRuntimeSuite {
extern CydTestRuntimeContext context;
CydTestResult setupCase(void*,uint8_t);
CydTestResult inventoryStep(void*,uint8_t);
CydTestResult runtimeStep(void*,uint8_t);
int teardownCase(void*,uint8_t);
}
#endif
