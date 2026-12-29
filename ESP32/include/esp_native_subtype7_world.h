#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_WORLD_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_WORLD_H
#include "esp_native_subtype7_spatial.h"
#include "esp_native_subtype7_birth_batch.h"
#include "esp_native_subtype10_world.h"

#ifdef __cplusplus
extern "C" {
#endif
int EspNativeSubtype7World_adoptCheckpoint(void);

/* Real current-world occupancy, exact subtype7 mask, no player sentinel
 * (the spawn planner checks the supplied current player tile). Caller owns
 * the serialized post-unlink/post-DROP window, no active rendering scope.
 * Line owners, crate projection, MonsterState and DROP must be resident.
 * Returns -1 on unavailable evidence, never initializes any owner. */
int EspNativeSubtype7World_occupied(uint32_t arena,uint16_t tile,uint16_t mask);

/* Concrete first-birth spatial boundary. Parent must already be logically
 * dead; both existing children must still be logically live. Current DROP
 * owner is read (not reconstructed); caller must have finished root DROP.
 * Consumed catalog entries refuse; this leaf does NOT spend entitlement.
 * Caller must jointly publish common lifecycle and grouped birth catalog,
 * or undo the spatial receipt before exposing gameplay/rendering. */
EspNativeSubtype7JointResult EspNativeSubtype7World_publish(
    uint16_t parentSprite,uint16_t playerTile,EspNativeSubtype7SpatialJournal* out);

/* Compose the existing spatial leaf with the open common journal and birth
 * catalog batch after the caller staged root death and DROP. On refusal
 * unwind the outer transaction, including all previous receipts. On
 * RECOVERY_REQUIRED the receipt is returned for explicit recovery. */
EspNativeSubtype7JointResult EspNativeSubtype7World_stagePrepared(
    uint16_t parentSprite,uint16_t playerTile,
    EspNativeSubtype10Subtype7Journal* history,EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins,EspNativeSubtype7SpatialJournal* out);

/* Irreversible closure of the two histories once all outer owner mutations
 * succeeded. On failure caller restores its external owners and aborts or
 * rolls back the still-open common journal. No renderer or gameplay rules. */
/* Pure closure preflight before an outer irreversible terminal admission. */
int EspNativeSubtype7World_canCommitPrepared(
    EspNativeSubtype10Subtype7Journal* history,const EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins);

EspNativeSubtype7JointResult EspNativeSubtype7World_commitPrepared(
    EspNativeSubtype10Subtype7Journal* history,const EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins);

#ifdef __cplusplus
}
#endif
#endif
