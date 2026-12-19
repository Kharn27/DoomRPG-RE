#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_RESTORE_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_RESTORE_H
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_checkpoint.h"
#include "esp_native_subtype7_compatibility.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ESP_NATIVE_SUBTYPE7_RESTORE_HISTORICAL=1,
    ESP_NATIVE_SUBTYPE7_RESTORE_CHECKPOINT=2
} EspNativeSubtype7RestoreSource;

/* Borrowed evidence from a single stable, prevalidated enclosing candidate.
 * No disk I/O or allocation. Explicit section uses historicalVersion=0,
 * history=UNKNOWN; historical input must have no section bytes/provider.
 * The external coordinator owns CRC, provenance, all other owners and the
 * quiescent window across commit/rollback. This is not a LOAD entry point. */
typedef struct {
    EspNativeSubtype7RestoreSource source;
    uint16_t historicalVersion;
    EspNativeSubtype7History history;
    const uint8_t* payload;
    size_t payloadBytes;
    const EspNativeGameplayMonsterStateSnapshot* monsters;
    const EspMapSpriteTopologyMonsterSnapshot* topology;
    const EspNativeGameplayMonsterPositionSnapshot* positions;
    const EspNativeGameplayMonsterActivationSnapshot* activation;
    EspNativeSubtype7LifeRead readLife;
    void* lifeContext;
} EspNativeSubtype7RestoreInput;

typedef struct {
    EspNativeSubtype7OwnerRestoreTransaction owner;
    uint16_t historicalVersion;
    uint8_t source,history;
} EspNativeSubtype7RestorePlan;

/* Requires already admitted target resident owner (including empty maps).
 * No retained input pointers. Prepare leaves plan untouched on refusal.
 * Commit revalidates the supplied section/evidence and exact owner revision.
 * Caller must publish all corresponding owners in the same transaction.
 * Rollback is immediate and exact for this owner only; it deliberately does
 * not consult other owners while their inverse publication is in progress.
 * A teardown/reset, intervening mutation or replay invalidates the plan. */
int EspNativeSubtype7Restore_prepare(const EspNativeSubtype7RestoreInput* input,
    EspNativeSubtype7RestorePlan* out);
int EspNativeSubtype7Restore_commit(const EspNativeSubtype7RestoreInput* input,
    const EspNativeSubtype7RestorePlan* plan);
int EspNativeSubtype7Restore_rollback(const EspNativeSubtype7RestorePlan* plan);

#ifdef __cplusplus
}
#endif
#endif
