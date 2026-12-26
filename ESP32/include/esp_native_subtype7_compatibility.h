#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_COMPATIBILITY_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_COMPATIBILITY_H
#include "esp_native_subtype7_migration.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ESP_NATIVE_SUBTYPE7_MEMBER_INVALID=0,
    ESP_NATIVE_SUBTYPE7_MEMBER_PARENT=1,
    ESP_NATIVE_SUBTYPE7_MEMBER_DORMANT=2,
    ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED=3,
    ESP_NATIVE_SUBTYPE7_MEMBER_BORN=4
} EspNativeSubtype7Member;

/* Birth history only, never inferred from sprite appearance or logical HP.
 * PARENT and BORN are not resurrection authorization. */
EspNativeSubtype7Member EspNativeSubtype7Compatibility_classify(
    const EspNativeSubtype7PairState* pair,uint32_t arena,uint16_t sprite);

typedef enum {
    ESP_NATIVE_SUBTYPE7_FATE_LIVE=1,
    ESP_NATIVE_SUBTYPE7_FATE_CORPSE=2,
    ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH=3
} EspNativeSubtype7Fate;

/* Ephemeral read of the future common lifecycle/claim owners, not another
 * owner or SAVE section. Provider must explicitly map validated disposition,
 * entity-gib history, real active/inactive ring membership, reservation and
 * DROP-ONCE entitlement. UNKNOWN is not a valid complete publication. */
typedef struct {
    uint8_t fate, entityGib, active, inactive, reserved, dropAvailable;
} EspNativeSubtype7LifeFacts;
typedef int (*EspNativeSubtype7LifeRead)(void* context,uint32_t arena,
    uint16_t sprite,EspNativeSubtype7LifeFacts* out);

/* Pair-local addition to general checkpoint validation. Caller holds the
 * same stable, prevalidated lifecycle/claim image and all snapshots for
 * the duration. Never call ensure or mutate owners. For a future settled
 * native checkpoint, dead pair members must be spatially unlinked/dead;
 * do not use this API for historical V1-V12 migration. Activation here
 * is historical membership, distinct from the provider's actual rings.
 * Empty catalog needs no lifecycle provider or snapshots. */
int EspNativeSubtype7Compatibility_validate(
    const EspNativeSubtype7Catalog* image,
    const EspNativeGameplayMonsterStateSnapshot* monsters,
    const EspMapSpriteTopologyMonsterSnapshot* topology,
    const EspNativeGameplayMonsterPositionSnapshot* positions,
    const EspNativeGameplayMonsterActivationSnapshot* activation,
    EspNativeSubtype7LifeRead read,void* context);

#ifdef __cplusplus
}
#endif
#endif
