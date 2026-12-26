#ifndef ESP_NATIVE_SUBTYPE10_FRAME_COLLECTION_INTERNAL_H
#define ESP_NATIVE_SUBTYPE10_FRAME_COLLECTION_INTERNAL_H

#include "esp_map_automap_state.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_frame_collection.h"
typedef struct ActionOwners_s ActionOwners;

struct EspNativeSubtype10FrameCollection_s {
    EspMapAutomapRevealBatch reveal;
    EspNativeMonsterActivationCapture capture;
    uint32_t ticket;
    uint8_t phase; /* 1=open, 2=collecting, 3=complete, 0=invalid */

};
int EspNativeSubtype10FrameCollection_begin(
    uint32_t arena, EspNativeSubtype10FrameCollection* collection);
int EspNativeSubtype10FrameCollection_ready(
    const EspNativeSubtype10FrameCollection* collection);
int EspNativeSubtype10FrameCollection_commit(
    EspNativeSubtype10FrameCollection* collection, ActionOwners* owners);
int EspNativeSubtype10FrameCollection_abort(
    EspNativeSubtype10FrameCollection* collection);
#endif
