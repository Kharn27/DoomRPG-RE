#ifndef ESP_GC_SCRIPT_ENTRY_WITNESS_H
#define ESP_GC_SCRIPT_ENTRY_WITNESS_H
#if defined(DOOMRPG_GC_SCRIPT_TEST) || (defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER)
#include "esp_player_spawn_state.h"
#include "esp_map_script_state.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct EspGcScriptEntrySnapshot {
    uint32_t world[4];
    EspMapScriptStateSnapshot script;
} EspGcScriptEntrySnapshot;
int EspGcScriptEntry_capture(EspGcScriptEntrySnapshot*);
int EspGcScriptEntry_validateSector7(uint32_t linkedBefore);
int EspGcScriptEntry_validateReactor(const EspPlayerSpawnState*,const EspGcScriptEntrySnapshot*);
#ifdef __cplusplus
}
#endif
#endif
#endif
