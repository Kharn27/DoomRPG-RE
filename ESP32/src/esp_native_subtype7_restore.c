#include "esp_native_subtype7_restore.h"
#include <string.h>

_Static_assert(sizeof(EspNativeSubtype7RestorePlan)==92U,"restore plan budget");

static int candidate(const EspNativeSubtype7RestoreInput* input,
    EspNativeSubtype7Catalog* out) {
    if (!input || !out) return 0;
    EspNativeSubtype7Catalog canonical;
    if (!EspNativeSubtype7Owner_snapshot(&canonical)) return 0;
    if (input->source==ESP_NATIVE_SUBTYPE7_RESTORE_CHECKPOINT) {
        if (input->historicalVersion || input->history!=ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN)
            return 0;
        return EspNativeSubtype7Checkpoint_decode(input->payload,input->payloadBytes,
            &canonical,out);
    }
    if (input->source!=ESP_NATIVE_SUBTYPE7_RESTORE_HISTORICAL ||
        input->payload || input->payloadBytes || input->readLife || input->lifeContext ||
        !EspNativeSubtype7Catalog_buildFromRuntime(&canonical)) return 0;
    return EspNativeSubtype7Migration_prepareHistorical(input->historicalVersion,
        input->history,&canonical,input->monsters,input->topology,input->positions,
        input->activation,out);
}
static int compatible(const EspNativeSubtype7RestoreInput* input,
    const EspNativeSubtype7Catalog* image) {
    /* Historical migration already proved its narrower contract. Do not
     * fabricate known common lifecycle/claim history for old checkpoints. */
    return input->source==ESP_NATIVE_SUBTYPE7_RESTORE_HISTORICAL ||
        EspNativeSubtype7Compatibility_validate(image,input->monsters,input->topology,
            input->positions,input->activation,input->readLife,input->lifeContext);
}
int EspNativeSubtype7Restore_prepare(const EspNativeSubtype7RestoreInput* input,
    EspNativeSubtype7RestorePlan* out) {
    EspNativeSubtype7Catalog image;
    EspNativeSubtype7RestorePlan plan={0};
    if (!out || !candidate(input,&image) ||
        !EspNativeSubtype7Owner_prepareRestore(&image,&plan.owner)) return 0;
    plan.source=(uint8_t)input->source;
    plan.history=(uint8_t)input->history;
    plan.historicalVersion=input->historicalVersion;
    if (!compatible(input,&image) ||
        !EspNativeSubtype7Owner_canCommitRestore(&plan.owner)) return 0;
    *out=plan;
    return 1;
}
int EspNativeSubtype7Restore_commit(const EspNativeSubtype7RestoreInput* input,
    const EspNativeSubtype7RestorePlan* plan) {
    EspNativeSubtype7Catalog image;
    if (!input || !plan || input->source!=plan->source ||
        input->history!=plan->history || input->historicalVersion!=plan->historicalVersion ||
        !EspNativeSubtype7Owner_canCommitRestore(&plan->owner) ||
        !candidate(input,&image) || memcmp(&image,&plan->owner.after,sizeof image) ||
        !compatible(input,&image)) return 0;
    /* Recheck the exact revision and before image AFTER all borrowed reads.
     * No callbacks or other fallible operation after publication. */
    return EspNativeSubtype7Owner_commitRestore(&plan->owner);
}
int EspNativeSubtype7Restore_rollback(const EspNativeSubtype7RestorePlan* plan) {
    return plan && EspNativeSubtype7Owner_rollbackRestore(&plan->owner);
}
