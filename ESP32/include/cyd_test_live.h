#ifndef DOOMRPG_CYD_TEST_LIVE_H
#define DOOMRPG_CYD_TEST_LIVE_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_fixture.h"
#include "cyd_test_runner.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Exclusive single session lease; process root lives for the test boot.
 * Zero-init the context; every begin attempt requires a matching release.
 * This is a true fresh header-spawn session, not a bypass of deferred scripts.
 * No checkpoint, no real audio consumer, no physical user input service. */
typedef struct CydTestLive {
    CydTestFixture source;
    uint8_t owns;
    uint8_t active;
} CydTestLive;
int CydTestLive_boot(void);
int CydTestLive_idle(void);
int CydTestLive_begin(CydTestLive*,uint8_t map,uint32_t nowMs);
CydTestResult CydTestLive_poll(CydTestLive*);
/* After activation, an adapter may explicitly advance the real coordinator
 * for a pending action/WAIT. Does not itself inject actions or service audio. */
CydTestResult CydTestLive_service(CydTestLive*);
int CydTestLive_release(CydTestLive*);
extern const CydTestSuite cydTestLiveSuite;
#ifdef __cplusplus
}
#endif
#endif
#endif
