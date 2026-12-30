/* Exercise the actual native configured projectile contract, linked from
 * the turn owner. The resource census and per-variant attack gate must agree.
 * Keep the established one-/three-shot and excluded dedicated-owner cases. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "esp_native_monster_projectile204_contract.h"
#include "esp_native_gameplay_monster_attack_visual.h"

int main(void) {
    /* Independent expectation for the already configured native profiles.
     * Every other variant remains unowned; resource need is the union. */
    const uint8_t expected[14][2] = {
        {0,0},{0,0},{0,0},{1,0},{0,0},{0,0},{3,0},
        {1,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}
    };
    for (unsigned subtype = 0U; subtype <= 255U; ++subtype) {
        const int needs = subtype < 14U &&
            (expected[subtype][0] != 0U || expected[subtype][1] != 0U);
        assert(EspNativeMonsterProjectile204_needsResource((uint8_t)subtype) == needs);
        for (unsigned alternate = 0U; alternate <= 255U; ++alternate) {
            const uint8_t want = subtype < 14U && alternate < 2U ?
                expected[subtype][alternate] : 0U;
            assert(EspNativeMonsterProjectile204_shots((uint8_t)subtype,
                       (uint8_t)alternate) == want);
            assert(EspNativeMonsterProjectile204_attackOwned((uint8_t)subtype,
                       (uint8_t)alternate) == (want != 0U));
        }
    }
    /* Native impact boundary: all shots visible + no still-live projectile.
     * The old final-idle dwell has no combat/RNG role. */
    for (uint8_t shots = 1U; shots <= 3U; shots += 2U) {
        for (uint8_t completed = 0U; completed < shots; ++completed)
            assert(!EspNativeGameplayMonsterAttackVisual_impactReady(
                completed, shots, 0U));
        assert(EspNativeGameplayMonsterAttackVisual_impactReady(
            shots, shots, 0U));
        assert(!EspNativeGameplayMonsterAttackVisual_impactReady(
            shots, shots, 1U));
        assert(!EspNativeGameplayMonsterAttackVisual_impactReady(
            (uint8_t)(shots + 1U), shots, 0U));
    }
    assert(!EspNativeGameplayMonsterAttackVisual_impactReady(0U, 0U, 0U));

    /* Weapon 15 subtype 10 is special: legacy sets missileAnim=0. */
    assert(!EspNativeMonsterProjectile204_needsResource(10U));
    assert(!EspNativeMonsterProjectile204_attackOwned(6U, 1U));
    puts("MONSTER_PROJECTILE204_HOST PASS profiles=28 all-invalid-inputs=reject resource=shared impact=last-idle projectile=drain");
    return 0;
}
