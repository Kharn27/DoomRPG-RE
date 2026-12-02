#ifndef DOOMRPG_CYD_TEST_RUNNER_H
#define DOOMRPG_CYD_TEST_RUNNER_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* All suite callbacks are cooperative, synchronous, bounded and run on the
 * main task. The timeout detects late returns; it cannot preempt a hung call.
 * The existing hardware/task watchdog remains authoritative for a hard hang. */
typedef enum CydTestResult {
    CYD_TEST_AGAIN=0, CYD_TEST_PASS=1, CYD_TEST_FAIL=2, CYD_TEST_SKIP=3
} CydTestResult;
typedef enum CydTestReason {
    CYD_TEST_OK=0, CYD_TEST_SETUP, CYD_TEST_STEP, CYD_TEST_TIMEOUT,
    CYD_TEST_CLEANUP, CYD_TEST_SKIPPED
} CydTestReason;
typedef struct CydTestSuite {
    const char* name;
    uint8_t cases;
    uint32_t timeoutMs;
    CydTestResult (*setup)(void*,uint8_t);
    CydTestResult (*step)(void*,uint8_t);
    int (*teardown)(void*,uint8_t);
} CydTestSuite;
typedef struct CydTestRunner {
    const CydTestSuite* suites;
    void* context;
    uint32_t (*clockMs)(void);
    void (*report)(void*,const char*,uint8_t,CydTestResult,CydTestReason,uint32_t);
    uint32_t started;
    uint16_t passed, failed, skipped;
    uint8_t suiteCount, suiteIndex, caseId, endSuite, phase, running, unsafe;
    CydTestResult result;
    CydTestReason reason;
} CydTestRunner;
#define CYD_TEST_ALL 255U
int CydTestRunner_start(CydTestRunner*,const CydTestSuite*,uint8_t,uint8_t,void*,
    uint32_t (*)(void),void (*)(void*,const char*,uint8_t,CydTestResult,CydTestReason,uint32_t));
void CydTestRunner_tick(CydTestRunner*);
#ifdef __cplusplus
}
#endif
#endif
