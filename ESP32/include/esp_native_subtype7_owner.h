#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_OWNER_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_OWNER_H
#include "esp_native_subtype7_catalog.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Single map-session owner. Transaction tokens are scoped to a monotonic
 * revision, not just an arena FNV (same-map LOAD/reset invalidates them).
 * All calls are serialized by the gameplay coordinator. No rendering,
 * occupancy publication, RNG, heap or SAVE wire changes here. */
typedef struct {
    uint32_t revision;
    EspNativeSubtype7PairState before, after;
    EspNativeSubtype7SpawnPlan placement;
} EspNativeSubtype7OwnerTransaction;

void EspNativeSubtype7Owner_reset(void);
int EspNativeSubtype7Owner_admit(void);
int EspNativeSubtype7Owner_snapshot(EspNativeSubtype7Catalog* out);
/* Pure authored membership query; no birth entitlement or lifecycle inference. */
EspNativeSubtype7Role EspNativeSubtype7Owner_find(uint32_t arena,uint16_t sprite,
    EspNativeSubtype7PairState* out);
/* In-memory checkpoint leaf, not a disk decoder. Exact canonical identities
 * and legal flags required. Call only inside an enclosing restore boundary. */
int EspNativeSubtype7Owner_restore(const EspNativeSubtype7Catalog* image);
/* Whole-catalog journal for a serialized enclosing checkpoint transaction.
 * Caller owns it; no persistent duplicate. Reserve both revision increments
 * before publication. Seal detects accidental edits, not hostile callers.
 * The restore wrapper supplies cross-owner admission; these are raw leaves. */
typedef struct {
    uint32_t revision;
    EspNativeSubtype7Catalog before, after;
    uint32_t seal;
} EspNativeSubtype7OwnerRestoreTransaction;
int EspNativeSubtype7Owner_prepareRestore(const EspNativeSubtype7Catalog* image,
    EspNativeSubtype7OwnerRestoreTransaction* out);
int EspNativeSubtype7Owner_canCommitRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx);
int EspNativeSubtype7Owner_commitRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx);
int EspNativeSubtype7Owner_canRollbackRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx);
int EspNativeSubtype7Owner_rollbackRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx);

int EspNativeSubtype7Owner_prepare(uint16_t parentSprite,uint16_t parentTile,
    uint16_t playerTile,EspNativeSubtype7Occupancy query,void* context,
    EspNativeSubtype7OwnerTransaction* out);
/* Commit/undo only lifecycle; enclosing spatial transaction must validate
 * placement against its staged world and publish/undo other owners. */
int EspNativeSubtype7Owner_commit(const EspNativeSubtype7OwnerTransaction* tx);
int EspNativeSubtype7Owner_rollback(const EspNativeSubtype7OwnerTransaction* tx);

#ifdef __cplusplus
}
#endif
#endif
