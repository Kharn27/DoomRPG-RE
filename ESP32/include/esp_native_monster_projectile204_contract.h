#ifndef DOOMRPG_ESP32_NATIVE_MONSTER_PROJECTILE204_CONTRACT_H
#define DOOMRPG_ESP32_NATIVE_MONSTER_PROJECTILE204_CONTRACT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Resolve the already configured native attack profile. The turn owner is
 * the source of weapon and shot-count metadata; no second subtype allowlist.
 * Dedicated presentation owners stay outside this ordinary projectile route. */
uint8_t EspNativeMonsterProjectile204_shots(uint8_t subtype,
                                            uint8_t alternateAttack);

/* A map may contain either attack variant. Prime the shared resource before
 * gameplay whenever any configured variant uses this presentation. */
static inline int EspNativeMonsterProjectile204_needsResource(
    uint8_t subtype) {
    return EspNativeMonsterProjectile204_shots(subtype, 0U) != 0U ||
           EspNativeMonsterProjectile204_shots(subtype, 1U) != 0U;
}

static inline int EspNativeMonsterProjectile204_attackOwned(
    uint8_t subtype, uint8_t alternateAttack) {
    return EspNativeMonsterProjectile204_shots(subtype, alternateAttack) != 0U;
}

#ifdef __cplusplus
}
#endif

#endif
