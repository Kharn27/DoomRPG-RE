#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_COMMON_LIFE_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_COMMON_LIFE_H

#include "esp_native_subtype7_compatibility.h"
#include "esp_native_subtype10_reservation.h"

/* Borrowed common-owner image for BirthBatch and checkpoint validation.
 * Requires the shared lifecycle from #523; no independent history, storage,
 * or production admission. The enclosing transaction owns all four views
 * and must keep them stable for the entire callback sequence. */
typedef struct {
    const EspNativeMonsterLifecycle* life;
    const EspNativeSubtype10Reservations* claims;
    const EspNativeGameplayMonsterView* monsters;
    const EspNativeGameplayMonsterPositionView* positions;
    const EspNativeSubtype10DeathOrigins* origins;
} EspNativeSubtype7CommonLife;

static inline int EspNativeSubtype7CommonLife_read(
    void* opaque,uint32_t arena,uint16_t sprite,EspNativeSubtype7LifeFacts* out) {
    const EspNativeSubtype7CommonLife* c=(const EspNativeSubtype7CommonLife*)opaque;
    if (!c || !out || !arena || !c->monsters ||
        c->monsters->sourceArenaFNV1a!=arena ||
        !EspNativeSubtype10Reservations_valid(c->claims,c->life,c->monsters,
            c->positions,c->origins)) return 0;
    const int ordinal=EspNativeMonsterLifecycle_ordinal(c->monsters,sprite);
    if (ordinal<0) return 0;
    const uint16_t i=(uint16_t)ordinal;
    EspNativeSubtype7LifeFacts facts={0};
    switch (EspNativeMonsterLifecycle_raw(c->life,i)) {
        case ESP_NATIVE_MONSTER_FATE_LIVE:
            facts.fate=ESP_NATIVE_SUBTYPE7_FATE_LIVE; break;
        case ESP_NATIVE_MONSTER_FATE_CORPSE:
            facts.fate=ESP_NATIVE_SUBTYPE7_FATE_CORPSE; break;
        case ESP_NATIVE_MONSTER_FATE_HIDDEN:
            facts.fate=ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH; break;
        default: return 0;
    }
    facts.entityGib=(uint8_t)EspNativeMonsterLifecycle_gibHistory(c->life,i);
    facts.active=(uint8_t)(EspNativeMonsterLifecycle_activeIndex(c->life,i)>=0);
    facts.inactive=(uint8_t)(EspNativeSubtype10Inactive_index(&c->life->inactive,sprite)>=0);
    facts.reserved=(uint8_t)EspNativeSubtype10Reservations_raw(c->claims,i);
    switch (EspNativeMonsterDropOnce_raw(&c->life->drops,i)) {
        case ESP_NATIVE_DROP_ONCE_AVAILABLE: facts.dropAvailable=1U; break;
        case ESP_NATIVE_DROP_ONCE_SPENT: break;
        default: return 0;
    }
    if (facts.active==facts.inactive) return 0;
    *out=facts;
    return 1;
}
#endif
