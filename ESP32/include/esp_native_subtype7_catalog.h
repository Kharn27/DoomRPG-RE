#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_CATALOG_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_CATALOG_H
#include "esp_native_subtype7_lifecycle.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Original maximum six pairs per map; two spare slots, no dynamic growth.
 * This is the map-local owner image, not a SAVE wire format. */
#define ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY 8U
typedef struct {
    uint16_t parentSprite;
    uint8_t parentDef, flags;
} EspNativeSubtype7CatalogRecord;
typedef struct {
    uint32_t arenaFNV;
    uint16_t spriteCount, count;
    EspNativeSubtype7CatalogRecord records[ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY];
} EspNativeSubtype7Catalog;
typedef enum {
    ESP_NATIVE_SUBTYPE7_ROLE_NONE=0,
    ESP_NATIVE_SUBTYPE7_ROLE_PARENT=1,
    ESP_NATIVE_SUBTYPE7_ROLE_FIRST=2,
    ESP_NATIVE_SUBTYPE7_ROLE_SECOND=3
} EspNativeSubtype7Role;

/* Build from actual resident raw BSP and topology definition prefix.
 * Fresh-map admission only: never replace a live/loaded lifecycle image.
 * Caller owns destination; on failure it is untouched. No SD/RNG/heap. */
int EspNativeSubtype7Catalog_buildFromRuntime(EspNativeSubtype7Catalog* out);
int EspNativeSubtype7Catalog_valid(const EspNativeSubtype7Catalog* catalog,
                                  uint32_t arenaFNV);
/* Returns NONE for nonmembers or invalid input, leaving out untouched.
 * Identity comes from catalog, never from mutable child visibility. */
EspNativeSubtype7Role EspNativeSubtype7Catalog_find(
    const EspNativeSubtype7Catalog* catalog,uint32_t arenaFNV,
    uint16_t spriteIndex,EspNativeSubtype7PairState* out);

#ifdef __cplusplus
}
#endif
#endif
