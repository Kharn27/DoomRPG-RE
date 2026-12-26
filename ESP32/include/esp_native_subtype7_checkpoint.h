#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_CHECKPOINT_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_CHECKPOINT_H
#include "esp_native_subtype7_catalog.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Candidate section payload, NOT a SAVE version or section identifier.
 * Exact 40-byte little-endian layout, independent of struct padding:
 * arena u32, sprite count u16, pair count u16, eight records
 * (parent sprite u16, definition u8, lifecycle flags u8).
 * Outer SAVE envelope must authenticate length/checksum and map identity.
 * No disk I/O, no owner writes, no migration by guessing health/visibility. */
#define ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES 40U
int EspNativeSubtype7Checkpoint_encode(const EspNativeSubtype7Catalog* image,
                                      uint8_t* out,size_t bytes);
/* canonical is a validated catalog rebuilt from the target raw BSP and
 * definition prefix. Only identities are compared, never its current flags.
 * Output unchanged on every refusal. */
int EspNativeSubtype7Checkpoint_decode(const uint8_t* data,size_t bytes,
    const EspNativeSubtype7Catalog* canonical,EspNativeSubtype7Catalog* out);

#ifdef __cplusplus
}
#endif
#endif
