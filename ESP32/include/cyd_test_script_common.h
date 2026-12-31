#ifndef DOOMRPG_CYD_TEST_SCRIPT_COMMON_H
#define DOOMRPG_CYD_TEST_SCRIPT_COMMON_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "DoomRPG.h"
#include "Render.h"
// Read-only shared diagnostic oracle. No world mutation, storage or lease.
int CydTestScript_snapshotWorld(uint32_t out[4]);
int CydTestScript_worldExact(const Render_t* render,const Random_t* rng,const uint32_t expected[4]);
#endif
#endif
