#ifndef ESP_NATIVE_SUBTYPE10_DEATH_ORIGIN_H
#define ESP_NATIVE_SUBTYPE10_DEATH_ORIGIN_H

#include <stdint.h>
#include "esp_native_gameplay_monster_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Provenance only: NORMAL is the original initial corpse flag, NOT final
 * raise eligibility. Pile trimming, inactive order, reservation and typed
 * occupation must still be owned and checked before any selection. Unknown
 * checkpoint deaths must never be inferred from presentation or HP. */
typedef enum EspNativeSubtype10DeathOrigin_e {
    ESP_SUBTYPE10_DEATH_INVALID = -1,
    ESP_SUBTYPE10_DEATH_UNKNOWN = 0,
    ESP_SUBTYPE10_DEATH_NORMAL = 1,
    ESP_SUBTYPE10_DEATH_GIB = 2,
    ESP_SUBTYPE10_DEATH_SPECIAL = 3,
    ESP_SUBTYPE10_DEATH_ALIVE = 4
} EspNativeSubtype10DeathOrigin;

#define ESP_SUBTYPE10_DEATH_ORIGIN_BYTES \
    ((ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT + 3U) / 4U)
typedef struct EspNativeSubtype10DeathOrigins_s {
    uint8_t bits[ESP_SUBTYPE10_DEATH_ORIGIN_BYTES];
} EspNativeSubtype10DeathOrigins;

/* Keyed by stable native monster-record ordinal, not sprite index.
 * All zero means unknown; no allocation and no clock or RNG dependency. */
static inline EspNativeSubtype10DeathOrigin EspNativeSubtype10DeathOrigin_read(
    const EspNativeSubtype10DeathOrigins* origins, uint16_t ordinal) {
    if (!origins || ordinal >= ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT)
        return ESP_SUBTYPE10_DEATH_INVALID;
    return (EspNativeSubtype10DeathOrigin)
        ((origins->bits[ordinal >> 2U] >> ((ordinal & 3U) * 2U)) & 3U);
}

static inline int EspNativeSubtype10DeathOrigin_write(
    EspNativeSubtype10DeathOrigins* origins, uint16_t ordinal,
    EspNativeSubtype10DeathOrigin value) {
    if (!origins || ordinal >= ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||
        value < ESP_SUBTYPE10_DEATH_UNKNOWN ||
        value > ESP_SUBTYPE10_DEATH_SPECIAL) return 0;
    const unsigned shift = (ordinal & 3U) * 2U;
    const unsigned index = ordinal >> 2U;
    origins->bits[index] = (uint8_t)((origins->bits[index] & ~(3U << shift)) |
                                      ((unsigned)value << shift));
    return 1;
}

static inline EspNativeSubtype10DeathOrigin EspNativeSubtype10DeathOrigin_classify(
    const EspNativeSubtype10DeathOrigins* origins, uint16_t ordinal,
    uint8_t alive) {
    const EspNativeSubtype10DeathOrigin value =
        EspNativeSubtype10DeathOrigin_read(origins, ordinal);
    if (value == ESP_SUBTYPE10_DEATH_INVALID || alive > 1U)
        return ESP_SUBTYPE10_DEATH_INVALID;
    if (alive)
        return value == ESP_SUBTYPE10_DEATH_UNKNOWN
            ? ESP_SUBTYPE10_DEATH_ALIVE : ESP_SUBTYPE10_DEATH_INVALID;
    return value;
}

/* Pure read of the already-bound MonsterCombat owner; no syncOwner(),
 * time advancement, visual mutation or admission of corpse selection.
 * INVALID means the resident owner or sprite cannot be authenticated.
 * UNKNOWN means a dead record with no captured native death origin. */
EspNativeSubtype10DeathOrigin EspNativeGameplayMonsterCombat_deathOrigin(
    uint16_t spriteIndex);

#ifdef __cplusplus
}
#endif
#endif
