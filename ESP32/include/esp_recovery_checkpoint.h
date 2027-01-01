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
    uint8_t reserved[2];
} EspRecoveryCheckpoint;

static inline int EspRecoveryCheckpoint_valid(
    const EspRecoveryCheckpoint* r, uint8_t mapId) {
    if (!r || !mapId || r->mapId != mapId || r->known > 1U ||
        r->reserved[0] || r->reserved[1]) return 0;
    if (!r->known) {
        EspNativeGameplayPlayerState empty;
        memset(&empty, 0, sizeof(empty));
        return memcmp(&r->entry, &empty, sizeof(empty)) == 0;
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
