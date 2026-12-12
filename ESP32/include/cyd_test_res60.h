#ifndef DOOMRPG_CYD_TEST_RES60_H
#define DOOMRPG_CYD_TEST_RES60_H
#include "platform_video_config.h"
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER || !DOOMRPG_RES60_P1_DIAGNOSTIC || !DOOMRPG_RES60_P43_BILLBOARDS || !DOOMRPG_RES60_P44_SHARED_SPRITES || !DOOMRPG_RES60_P40_FULL_WALLS
#error "RES60 runner requires shared runner and complete isolated RES60 renderer"
#endif
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
extern const CydTestSuite cydTestRes60DoorSuite;
extern const CydTestSuite cydTestRes60ResidentSuite;
extern const CydTestSuite cydTestRes60EntrySuite;
// Renderer owns exactly one existing P13 lease; fixture is read-only.
bool PlatformVideo_cydTestRes60Door(const CydTestFixture* fixture);
#elif defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER && DOOMRPG_RES60_P1_DIAGNOSTIC
#error "HD and runner flags require explicit runtime-only RES60 admission"
#endif
#endif
