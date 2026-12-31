#include "esp_native_subtype7_topology_restore.h"
#include <string.h>

_Static_assert(sizeof(EspNativeSubtype7TopologyJournal)==912U,"joint journal budget");

static int sameRoster(const EspMapSpriteTopologyMonsterSnapshot* a,
    const EspMapSpriteTopologyMonsterSnapshot* b) {
    if (!a || !b || !EspMapSpriteTopology_monsterSnapshotShapeValid(a,b->sourceArenaFNV1a) ||
        !EspMapSpriteTopology_monsterSnapshotShapeValid(b,b->sourceArenaFNV1a) ||
        a->count!=b->count) return 0;
    for (unsigned i=0;i<a->count;++i)
        if (a->records[i].spriteIndex!=b->records[i].spriteIndex) return 0;
    return 1;
}
static int exactLive(const EspMapSpriteTopologyMonsterSnapshot* image,
    EspMapSpriteTopologyMonsterSnapshot* scratch) {
    return EspMapSpriteTopology_snapshotMonsters(scratch) &&
        memcmp(image,scratch,sizeof *image)==0;
}
static int restoreExact(const EspMapSpriteTopologyMonsterSnapshot* image,
    EspMapSpriteTopologyMonsterSnapshot* scratch) {
    /* Even a restore returning false may have written: verify/undo against
     * the actual snapshot, not against a claimed success flag. */
    if (exactLive(image,scratch)) return 1;
    return EspMapSpriteTopology_restoreMonsterSnapshot(image) && exactLive(image,scratch);
}
EspNativeSubtype7JointResult EspNativeSubtype7TopologyRestore_publish(
    const EspNativeSubtype7RestoreInput* input,
    EspNativeSubtype7TopologyJournal* journal,
    EspMapSpriteTopologyMonsterSnapshot* scratch) {
    if (!input || input->source!=ESP_NATIVE_SUBTYPE7_RESTORE_CHECKPOINT ||
        !input->topology || !journal || !scratch ||
        input->topology==scratch || input->topology==&journal->beforeTopology ||
        scratch==&journal->beforeTopology) return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    if (!EspMapSpriteTopology_snapshotMonsters(&journal->beforeTopology) ||
        !sameRoster(input->topology,&journal->beforeTopology) ||
        !EspNativeSubtype7Restore_prepare(input,&journal->birth) ||
        !exactLive(&journal->beforeTopology,scratch))
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    journal->afterTopologyFNV=input->topology->stateFNV1a;
    /* The real topology restore checks source-specific corpse markers and
     * the complete tracked roster before writing, then verifies its state. */
    if (EspMapSpriteTopology_restoreMonsterSnapshot(input->topology) &&
        exactLive(input->topology,scratch) &&
        EspNativeSubtype7Restore_commit(input,&journal->birth)) {
        return ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED;
    }
    const int topRecovered=restoreExact(&journal->beforeTopology,scratch);
    const int birthUnchanged=EspNativeSubtype7Owner_canCommitRestore(&journal->birth.owner);
    return topRecovered && birthUnchanged?ESP_NATIVE_SUBTYPE7_JOINT_REFUSED:
        ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
}
EspNativeSubtype7JointResult EspNativeSubtype7TopologyRestore_undo(
    const EspNativeSubtype7TopologyJournal* journal,
    const EspMapSpriteTopologyMonsterSnapshot* candidate,
    EspMapSpriteTopologyMonsterSnapshot* scratch) {
    if (!journal || !candidate || !scratch || candidate==scratch ||
        scratch==&journal->beforeTopology || candidate==&journal->beforeTopology ||
        candidate->stateFNV1a!=journal->afterTopologyFNV ||
        !sameRoster(candidate,&journal->beforeTopology) ||
        !EspNativeSubtype7Owner_canRollbackRestore(&journal->birth.owner) ||
        !exactLive(candidate,scratch)) return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    /* Reverse publication: birth first, topology second. There are no
     * provider reads after the first inverse write. */
    if (!EspNativeSubtype7Restore_rollback(&journal->birth))
        return ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
    return restoreExact(&journal->beforeTopology,scratch)?
        ESP_NATIVE_SUBTYPE7_JOINT_RESTORED:ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
}
