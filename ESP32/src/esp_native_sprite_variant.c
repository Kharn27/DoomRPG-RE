#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "esp_native_sprite_mask.h"
#include "esp_native_sprite_variant.h"

#define SV_HEADER 20U
#define SV_DESC 16U
#define SV_PALETTE 32U
#define SV_MAX_FRAMES 16U
#define SV_MAX_MASK 512U
#define SV_MAX_TEXELS 2048U

int EspNativeSpriteVariant_isZombie(uint16_t logical, uint8_t type,
                                    uint8_t subtype) {
    return type == 1U && subtype == 0U && logical >= 17U && logical <= 19U;
}

EspNativeSpriteVariantId EspNativeSpriteVariant_select(
    uint16_t logical, uint8_t type, uint8_t subtype,
    const EspNativeGameplayMonsterRecord* monster) {
    if (EspNativeSpriteVariant_isZombie(logical, type, subtype) &&
        monster != NULL && monster->subtype == 0U &&
        monster->defTile == logical && monster->alternateAttack == 1U) {
        return ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY;
    }
    return ESP_NATIVE_SPRITE_VARIANT_ORIGINAL;
}

const char* EspNativeSpriteVariant_entryName(EspNativeSpriteVariantId variant) {
    return variant == ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY
        ? "variants/shotgun_guy.bin" : NULL;
}

static uint16_t le16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8U));
}

static uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8U) |
        ((uint32_t)p[2] << 16U) | ((uint32_t)p[3] << 24U);
}

static uint32_t payloadStart(uint8_t frames) {
    return SV_HEADER + (uint32_t)frames * SV_DESC + SV_PALETTE;
}

/* SV1 stores each physical mask immediately followed by its texels.
 * Exact duplicate descriptors are aliases; partially overlapping records
 * are never accepted. Geometry and all arithmetic are bounded first. */
static int descriptorValid(const uint8_t* d, uint32_t start, uint32_t size) {
    const uint32_t w = d[2], h = d[3];
    const uint32_t mo = le32(d+4), to = le32(d+8);
    const uint32_t ml = le16(d+12), tl = le16(d+14);
    return w > 0U && h > 0U && w <= 64U && h <= 64U &&
        (uint32_t)d[0] + w <= 64U && (uint32_t)d[1] + h <= 64U &&
        ml == w * ((h+7U)/8U) && ml <= SV_MAX_MASK &&
        tl > 0U && tl <= SV_MAX_TEXELS && tl <= (w*h+1U)/2U &&
        mo >= start && mo <= size && ml <= size-mo &&
        to == mo+ml && to <= size && tl <= size-to;
}

int EspNativeSpriteVariant_open(EspNativeSpriteVariantRead read, void* context,
                                uint32_t size, uint16_t expectedLogical,
                                uint8_t expectedFrames,
                                EspNativeSpriteVariantInfo* out) {
    uint8_t header[SV_HEADER];
    uint8_t table[SV_MAX_FRAMES * SV_DESC];
    uint32_t i, j, total = 0U, start;
    if (out != NULL) memset(out, 0, sizeof(*out));
    if (out == NULL || read == NULL || expectedLogical == 0U ||
        expectedLogical >= 256U || expectedFrames == 0U ||
        expectedFrames > SV_MAX_FRAMES) return 0;
    start = payloadStart(expectedFrames);
    if (size <= start || !read(context, 0U, header, sizeof(header)) ||
        memcmp(header, "DRPGSV1", 8U) != 0 ||
        le16(header+8) != 1U || le16(header+10) != expectedLogical ||
        le16(header+12) != expectedFrames || le16(header+14) != 16U ||
        le32(header+16) != size ||
        !read(context, SV_HEADER, table, (uint32_t)expectedFrames*SV_DESC)) {
        return 0;
    }
    for (i = 0U; i < expectedFrames; ++i) {
        const uint8_t* d = table+i*SV_DESC;
        uint32_t begin, end;
        int alias = 0;
        if (!descriptorValid(d, start, size)) return 0;
        begin = le32(d+4);
        end = le32(d+8) + le16(d+14);
        for (j = 0U; j < i; ++j) {
            const uint8_t* p = table+j*SV_DESC;
            if (memcmp(d, p, SV_DESC) == 0) {
                alias = 1;
                break;
            }
            if (begin < le32(p+8)+le16(p+14) && le32(p+4) < end) return 0;
        }
        if (!alias) {
            if (end-begin > size-start-total) return 0;
            total += end-begin;
        }
    }
    if (total != size-start) return 0;
    out->size = size;
    out->logical = expectedLogical;
    out->frames = expectedFrames;
    return 1;
}

int EspNativeSpriteVariant_readFrame(
    const EspNativeSpriteVariantInfo* info, EspNativeSpriteVariantRead read,
    void* context, uint32_t animation,
    uint8_t x, uint8_t y, uint8_t width, uint8_t height,
    uint8_t* mask, uint32_t maskCapacity,
    uint8_t* texels, uint32_t texelCapacity,
    uint16_t palette[16], uint16_t prefix[65],
    uint32_t* active, uint32_t* packedBytes) {
    uint8_t d[SV_DESC], colors[SV_PALETTE];
    uint32_t ml, tl, pitch, column, count = 0U;
    if (info == NULL || read == NULL || mask == NULL || texels == NULL ||
        palette == NULL || prefix == NULL || active == NULL ||
        packedBytes == NULL || info->frames == 0U ||
        info->frames > SV_MAX_FRAMES || animation >= info->frames ||
        !read(context, SV_HEADER+animation*SV_DESC, d, sizeof(d)) ||
        !descriptorValid(d, payloadStart(info->frames), info->size) ||
        d[0] != x || d[1] != y || d[2] != width || d[3] != height) return 0;
    ml = le16(d+12);
    tl = le16(d+14);
    if (ml > maskCapacity || tl > texelCapacity ||
        !read(context, SV_HEADER+(uint32_t)info->frames*SV_DESC,
              colors, sizeof(colors)) ||
        !read(context, le32(d+4), mask, ml)) return 0;
    pitch = ((uint32_t)height+7U)/8U;
    prefix[0] = 0U;
    for (column = 0U; column < width; ++column) {
        const uint8_t* bits = mask+column*pitch;
        const uint32_t tail = height & 7U;
        if (tail != 0U && (bits[pitch-1U] >> tail) != 0U) return 0;
        count += EspNativeSpriteMask_countColumn(bits, height);
        prefix[column+1U] = (uint16_t)count;
    }
    if (count == 0U || tl != (count+1U)/2U ||
        !read(context, le32(d+8), texels, tl) ||
        ((count & 1U) != 0U && (texels[tl-1U] & 0xf0U) != 0U)) return 0;
    for (column = 0U; column < 16U; ++column) {
        const uint16_t raw = le16(colors+2U*column);
        palette[column] = (uint16_t)(((raw & 31U) << 11U) |
                                     (raw & 0x7e0U) | (raw >> 11U));
    }
    *active = count;
    *packedBytes = tl;
    return 1;
}
