#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_SPATIAL_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_SPATIAL_H

#include "esp_native_gameplay_monster_position.h"
#include "esp_native_subtype7_spawn.h"
#include "esp_native_subtype7_topology_restore.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Actual position/topology subtransaction. No owner admission or lifecycle
 * publication: caller must reserve first birth, stage parent death/unlink/DROP,
 * supply read-only occupancy of that world, and publish the common lifecycle
 * and birth catalog before exposing any frame. No callbacks may yield/write.
 * Call only on already resident position owner; never lazily allocate.
 * Distinct journals unwind LIFO within one serialized session (no ABA epoch
 * in position/topology). Both-blocked is a spatial no-op, not a birth receipt. */
typedef struct {
    EspMapSpriteTopologyBirthJournal topology;
    EspNativeGameplayMonsterPositionRecord before[2];
    uint32_t beforePositionFNV,afterPositionFNV,seal;
} EspNativeSubtype7SpatialJournal;

EspNativeSubtype7JointResult EspNativeSubtype7Spatial_publish(
    uint16_t parentSprite,uint16_t playerTile,EspNativeSubtype7Occupancy query,
    void* context,EspNativeSubtype7SpatialJournal* out);
EspNativeSubtype7JointResult EspNativeSubtype7Spatial_undo(
    const EspNativeSubtype7SpatialJournal* journal);
/* Immediate proof before the next radial effect changes the world. Read-only,
 * no ensure, receipt must be the current exact spatial publication. */
int EspNativeSubtype7Spatial_isPublished(const EspNativeSubtype7SpatialJournal* journal);
/* Exact dormant/blocked authored row, for later batch validation. Does not
 * classify lifecycle or grant an entitlement by itself. */
int EspNativeSubtype7Spatial_pristineChild(uint32_t arena,uint16_t sprite);

#ifdef __cplusplus
}
#endif
#endif
