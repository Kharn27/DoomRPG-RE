#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_BIRTH_BATCH_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_BIRTH_BATCH_H
#include "esp_native_subtype7_spatial.h"
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_compatibility.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One 88 B actual catalog receipt per outer direct/radial transaction.
 * Begin before any first birth, pending before spatial publication, record
 * immediately after each birth and common lifecycle staging, commit once
 * at the outer boundary. The caller owns spatial receipts in true mutation
 * order plus the complete combat/common-owner inverse. No renderer/turn
 * publication between record and commit; a later radial hit may kill a
 * born child, which must not invalidate its consumed birth history.
 * LifeRead must read the authoritative, stable staged common owner; no
 * ensure, mutation or yield. This leaf cannot publish that owner itself. */
typedef struct {
    EspNativeSubtype7OwnerRestoreTransaction owner;
} EspNativeSubtype7BirthBatch;

int EspNativeSubtype7BirthBatch_begin(EspNativeSubtype7BirthBatch* batch);
/* 1 first birth pending, 0 already consumed/staged, -1 invalid/stale. */
int EspNativeSubtype7BirthBatch_pending(const EspNativeSubtype7BirthBatch* batch,
    uint16_t parentSprite);
int EspNativeSubtype7BirthBatch_record(EspNativeSubtype7BirthBatch* batch,
    const EspNativeSubtype7SpatialJournal* spatial,EspNativeSubtype7LifeRead read,void* context);
/* Refuses an empty/no-change batch; no catalog write until all checks pass.
 * Must not expose the staged world on refusal; outer caller unwinds it. */
int EspNativeSubtype7BirthBatch_canCommit(const EspNativeSubtype7BirthBatch* batch,
    EspNativeSubtype7LifeRead read,void* context);
int EspNativeSubtype7BirthBatch_commit(const EspNativeSubtype7BirthBatch* batch,
    EspNativeSubtype7LifeRead read,void* context);
/* One immediate inverse of catalog only; outer owner reverses other effects. */
int EspNativeSubtype7BirthBatch_rollback(const EspNativeSubtype7BirthBatch* batch);

#ifdef __cplusplus
}
#endif
#endif
