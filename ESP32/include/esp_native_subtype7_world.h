#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_WORLD_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_WORLD_H
#include "esp_native_subtype7_spatial.h"

#ifdef __cplusplus
extern "C" {
#endif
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

#ifdef __cplusplus
}
#endif
#endif
