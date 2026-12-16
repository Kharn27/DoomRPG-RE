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
/* In-memory checkpoint leaf, not a disk decoder. Exact canonical identities
 * and legal flags required. Call only inside an enclosing restore boundary. */
int EspNativeSubtype7Owner_restore(const EspNativeSubtype7Catalog* image);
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
