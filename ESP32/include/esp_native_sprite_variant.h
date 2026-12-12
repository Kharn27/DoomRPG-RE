#ifndef ESP_NATIVE_SPRITE_VARIANT_H
#define ESP_NATIVE_SPRITE_VARIANT_H

#include <stdint.h>
#include "esp_native_gameplay_monster_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Appearance is a presentation choice, never a new entity or logical ID.
 * No owner/allocation and no RNG. Dead records retain their weapon choice. */
typedef enum EspNativeSpriteVariantId_e {
    ESP_NATIVE_SPRITE_VARIANT_ORIGINAL = 0,
    ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY = 1
} EspNativeSpriteVariantId;

int EspNativeSpriteVariant_isZombie(uint16_t logical, uint8_t type,
                                    uint8_t subtype);
EspNativeSpriteVariantId EspNativeSpriteVariant_select(
    uint16_t logical, uint8_t type, uint8_t subtype,
    const EspNativeGameplayMonsterRecord* monster);

const char* EspNativeSpriteVariant_entryName(EspNativeSpriteVariantId variant);

/* Generic SV1 reader. Callers retain the actual PAK lease and existing bounded
 * frame scratch. Offsets are entry-relative; no PNG, ZIP, retained decoded
 * payload or new allocation. A failed read is never drawable. */
typedef int (*EspNativeSpriteVariantRead)(void* context, uint32_t offset,
                                          void* dst, uint32_t bytes);
typedef struct EspNativeSpriteVariantInfo_s {
    uint32_t size;
    uint16_t logical;
    uint8_t frames;
} EspNativeSpriteVariantInfo;

int EspNativeSpriteVariant_open(EspNativeSpriteVariantRead read, void* context,
                                uint32_t size, uint16_t expectedLogical,
                                uint8_t expectedFrames,
                                EspNativeSpriteVariantInfo* out);

/* x/y/width/height MUST be the admitted original frame bounds; thus fallback
 * cannot alter projection or clipping. Palette has 16 words, prefix 65 words.
 * Mask and texels are the caller's existing bounded frame scratch. On failure
 * the caller must reload the full original payload before drawing. */
int EspNativeSpriteVariant_readFrame(
    const EspNativeSpriteVariantInfo* info, EspNativeSpriteVariantRead read,
    void* context, uint32_t animation,
    uint8_t x, uint8_t y, uint8_t width, uint8_t height,
    uint8_t* mask, uint32_t maskCapacity,
    uint8_t* texels, uint32_t texelCapacity,
    uint16_t palette[16], uint16_t prefix[65],
    uint32_t* active, uint32_t* packedBytes);

#ifdef __cplusplus
}
#endif
#endif
