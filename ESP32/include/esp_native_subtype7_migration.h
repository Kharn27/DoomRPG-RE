#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_MIGRATION_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_MIGRATION_H
#include "esp_native_subtype7_catalog.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_activation.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
    ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN=0,
    ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED=1
} EspNativeSubtype7History;
/* Candidate only after outer historical record/CRC and map admission.
 * GUARDED requires independent coordinator proof that the entire checkpoint
 * lineage predates any admitted subtype7 first-death publication. Neither
 * file version nor HP/visibility establishes provenance. Affected V1-V8
 * lack full spatial evidence; unaffected maps need no birth history.
 * No owner writes; output unchanged on every refusal. */
int EspNativeSubtype7Migration_prepareHistorical(
    uint16_t version,EspNativeSubtype7History history,
    const EspNativeSubtype7Catalog* canonical,
    const EspNativeGameplayMonsterStateSnapshot* monsters,
    const EspMapSpriteTopologyMonsterSnapshot* topology,
    const EspNativeGameplayMonsterPositionSnapshot* positions,
    const EspNativeGameplayMonsterActivationSnapshot* activation,
    EspNativeSubtype7Catalog* out);
#ifdef __cplusplus
}
#endif
#endif
