#ifndef ESP_RECOVERY_CHECKPOINT_H
#define ESP_RECOVERY_CHECKPOINT_H

#include <stdint.h>
#include <string.h>
#include "esp_native_gameplay_player_state.h"

/* Fixed-width V15 suffix. The enclosing save CRC and map identity bind it
 * to exactly one manual save generation. Count is independent of the entry
 * player: restoring entry resources must not undo deaths. */
typedef struct {
    EspNativeGameplayPlayerState entry;
    uint32_t deaths;
    uint8_t mapId;
    uint8_t known;
    uint16_t pose; /* 0 unknown; bit15 present, bits0..9 tile, bits10..11 cardinal */
} EspRecoveryCheckpoint;

/* A valid tile 0 / angle 0 must not alias unknown or header spawn. */
#define ESP_RECOVERY_POSE_PRESENT 0x8000U
static inline int EspRecoveryPose_valid(uint16_t pose) {
    return pose == 0U || (pose & 0xf000U) == ESP_RECOVERY_POSE_PRESENT;
}
static inline uint16_t EspRecoveryPose_encode(int32_t x, int32_t y, int32_t angle) {
    if (x < 32 || x > 2016 || y < 32 || y > 2016 ||
        (x & 63) != 32 || (y & 63) != 32 ||
        angle < 0 || angle > 192 || (angle & 63)) return 0U;
    return (uint16_t)(ESP_RECOVERY_POSE_PRESENT | ((uint32_t)x >> 6) |
        (((uint32_t)y >> 6) << 5) | (((uint32_t)angle >> 6) << 10));
}

static inline int EspRecoveryCheckpoint_valid(
    const EspRecoveryCheckpoint* r, uint8_t mapId) {
    if (!r || !mapId || r->mapId != mapId || r->known > 1U ||
        !EspRecoveryPose_valid(r->pose)) return 0;
    if (!r->known) {
        EspNativeGameplayPlayerState empty;
        memset(&empty, 0, sizeof(empty));
        return r->pose==0U && memcmp(&r->entry, &empty, sizeof(empty)) == 0;
    }
    const EspNativeGameplayPlayerState* p = &r->entry;
    const uint32_t hp = p->param1 & 255U, maxHp = (p->param1 >> 8) & 255U;
    const uint32_t armor = (p->param1 >> 16) & 255U, maxArmor = p->param1 >> 24;
    return p->active == 1U && p->level != 0U && hp != 0U &&
        hp <= maxHp && armor <= maxArmor &&
        p->weapon < ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT &&
        !(p->weapons & 0xf000U) && !(p->disabledWeapons & 0xf000U) &&
        p->reserved == 0U;
}
#endif
