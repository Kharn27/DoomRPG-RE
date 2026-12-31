#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_TOPOLOGY_RESTORE_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_TOPOLOGY_RESTORE_H
#include "esp_native_subtype7_restore.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ESP_NATIVE_SUBTYPE7_JOINT_REFUSED=0,
    ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED=1,
    ESP_NATIVE_SUBTYPE7_JOINT_RESTORED=2,
    ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED=3
} EspNativeSubtype7JointResult;

typedef struct {
    EspNativeSubtype7RestorePlan birth;
    EspMapSpriteTopologyMonsterSnapshot beforeTopology;
    uint32_t afterTopologyFNV;
} EspNativeSubtype7TopologyJournal;

/* Concrete two-owner leaf for a future common checkpoint coordinator.
 * Explicit checkpoint only, FULL enemy/destructible/human snapshot only.
 * Caller owns journal and separate 816 B scratch; none may overlap inputs.
 * No allocation or retained pointers. Journal valid only on COMMITTED.
 * Other candidate owners and provider must stay stable; no callbacks may
 * mutate live owners, yield, or run rendering. No claim of whole-world
 * atomicity: caller owns wider transaction and recovery/teardown on
 * RECOVERY_REQUIRED. REFUSED means no joint publication remains.
 * The topology's existing snapshot/restore routines own their stack cost.
 * Historical lossy snapshots continue through the existing migration leaf. */
EspNativeSubtype7JointResult EspNativeSubtype7TopologyRestore_publish(
    const EspNativeSubtype7RestoreInput* input,
    EspNativeSubtype7TopologyJournal* journal,
    EspMapSpriteTopologyMonsterSnapshot* scratch);

/* Immediate inverse, while the same serialized coordinator still owns the
 * world. The exact immutable candidate topology must be supplied again.
 * A stale birth receipt or mismatched live topology refuses before writes.
 * Caller must not reuse a receipt across unrelated topology publications:
 * the legacy topology owner has no monotonic epoch of its own.
 * RECOVERY_REQUIRED forbids exposing the partially restored session. */
EspNativeSubtype7JointResult EspNativeSubtype7TopologyRestore_undo(
    const EspNativeSubtype7TopologyJournal* journal,
    const EspMapSpriteTopologyMonsterSnapshot* candidate,
    EspMapSpriteTopologyMonsterSnapshot* scratch);

#ifdef __cplusplus
}
#endif
#endif
