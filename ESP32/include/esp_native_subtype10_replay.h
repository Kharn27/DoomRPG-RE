#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE10_REPLAY_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE10_REPLAY_H

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_rng_replay_guard.h"

/* One transient plan in the existing MonsterTurn owner, never persisted.
 * The before state is AFTER the already committed special byte. */
typedef struct EspNativeSubtype10ReplayPlan_s {
    Random_t before;
    Random_t after;
    EspNativeSubtype10Preview preview;
    uint32_t probe;
    uint32_t playerFNV;
    uint16_t sprite;
} EspNativeSubtype10ReplayPlan;

const EspNativeSubtype10ReplayPlan* EspNativeGameplayMonsterTurn_cydTestReplayPlan(
    uint32_t probe, uint16_t sprite);
uint32_t EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe(void);
#endif
#endif
