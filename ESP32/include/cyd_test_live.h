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
/* Runtime-only profiles must never start the Classic process root. */
int CydTestLive_unbootedIdle(void);
/* Shared fresh-entry route; caller owns an exclusive freshly spawned map.
 * Does not configure or activate a gameplay session. */
int CydTestLive_settleEntry(uint8_t map,uint32_t nowMs);
void CydTestLive_resetSpawnOwners(void);
int CydTestLive_spawnOwnersIdle(void);
int CydTestLive_begin(CydTestLive*,uint8_t map,uint32_t nowMs);
CydTestResult CydTestLive_poll(CydTestLive*);
/* After activation, an adapter may explicitly advance the real coordinator
 * for a pending action/WAIT. Does not itself inject actions or service audio. */
CydTestResult CydTestLive_service(CydTestLive*);
/* World-only semantic injection using real classifier + one-slot queue.
 * No modal routing, cosmetic tap feedback or direct dispatch bypass.
 * Coordinates are logical pixels for the current renderer profile.
 * Caller must service and assert semantic outcome; acceptance != commit. */
int CydTestLive_queueWorldTap(CydTestLive*,int x,int y,uint8_t expected,uint32_t* sequence);
/* Narrow real Automap close action; no general modal admission. */
int CydTestLive_queueAutomapClose(CydTestLive*,uint32_t* sequence);
int CydTestLive_release(CydTestLive*);
extern const CydTestSuite cydTestLiveSuite;
extern const CydTestSuite cydTestTurnSuite;
extern const CydTestSuite cydTestHDPrimeSuite;
#ifdef __cplusplus
}
#endif
#endif
#endif
