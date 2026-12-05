#ifndef ESP_AUDIO_PDM_FLASH_RANGE_H
#define ESP_AUDIO_PDM_FLASH_RANGE_H
#include <esp_partition.h>
#include <stdint.h>
#include <stddef.h>
// Runner-only immutable range. Main owns either the historical logical
// lease or a P7g resident generation pin; join before unpin/deactivate/re-stage.
// The reader touches no shared PAK metadata, cache, statistics or SD.
struct EspPdmFlashRange {
    const esp_partition_t* partition;
    uint32_t offset, bytes;
};
// Core1 only. Acquire with a verified logical resident lease open.
// Logical default open/close may cycle under the pin. Release only after
// joining the worker and closing the last logical lease.
uint32_t EspAssetPack_cydPdmPin();
bool EspAssetPack_cydPdmPinValid(uint32_t epoch);
bool EspAssetPack_cydPdmUnpin(uint32_t epoch);
bool EspAssetPack_cydPdmFlashRange(const char* name,uint32_t relative,
                                  uint32_t length,EspPdmFlashRange* out);
static inline bool EspPdmFlash_read(const EspPdmFlashRange& r,uint32_t at,
                                  void* out,size_t n) {
    return r.partition&&out&&n&&at<=r.bytes&&n<=r.bytes-at&&
        r.offset<=r.partition->size&&r.bytes<=r.partition->size-r.offset&&
        esp_partition_read(r.partition,r.offset+at,out,n)==ESP_OK;
}
#endif
