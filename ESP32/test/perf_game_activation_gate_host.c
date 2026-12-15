/* P4b: real activation owner, identical INFO/TRACE state and ordered logs. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_native_gameplay_monster_activation.h"

static EspMapRuntimeView runtime;
const EspMapRuntimeView* EspMapRuntime_view(void) { return &runtime; }
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void) { return NULL; }
int EspNativeGameplayDestructibleTurn_flush(void) { return 1; }

/* P0b: submit each actual classified enemy sprite in BSP index order.
 * This proves the capacity of the real gate, not renderer visibility or
 * that this artificial sequence is reachable in a normal playthrough. */
static void exerciseCorpus(const char* types) {
    EspNativeGameplayMonsterActivationSnapshot before, after;
    uint16_t order[ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER];
    const size_t n = strlen(types);
    unsigned int seen = 0U, accepted = 0U, rejected = 0U;
    uint16_t sprite;
    assert(n > 0U && n <= ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES);
    runtime.arenaFNV1a = 0x12345678U;
    EspNativeGameplayMonsterActivation_reset();
    for (size_t i = 0; i < n; ++i) {
        assert(types[i] == 'E' || types[i] == 'D' ||
               types[i] == 'H' || types[i] == '.');
        if (types[i] != 'E') continue;
        ++seen;
        assert(EspNativeGameplayMonsterActivation_snapshot(&before));
        const int ok = EspNativeGameplayMonsterActivation_observeVisible(
            (uint16_t)i, 1U, 0U);
        assert(EspNativeGameplayMonsterActivation_snapshot(&after));
        if (accepted < ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER) {
            assert(ok);
            order[accepted++] = (uint16_t)i;
            assert(after.activeOrderCount == accepted);
            assert(EspNativeGameplayMonsterActivation_isActive((uint16_t)i));
        } else {
            assert(!ok);
            assert(!EspNativeGameplayMonsterActivation_isActive((uint16_t)i));
            assert(memcmp(&before, &after, sizeof before) == 0);
            ++rejected;
        }
    }
    assert(EspNativeGameplayMonsterActivation_snapshot(&before));
    assert(before.activeOrderCount == accepted && seen == accepted + rejected);
    assert(EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    for (unsigned int i = 0; i < accepted; ++i) {
        assert(EspNativeGameplayMonsterActivation_getOrdered(i, &sprite));
        assert(sprite == order[i]);
        assert(EspNativeGameplayMonsterActivation_observeVisible(sprite, 1U, 0U));
    }
    assert(!EspNativeGameplayMonsterActivation_getOrdered(accepted, &sprite));
    assert(EspNativeGameplayMonsterActivation_snapshot(&after));
    assert(memcmp(&before, &after, sizeof before) == 0);
    printf("[SAVE-P0b] activation enemies=%u accepted=%u rejected=%u restore=exact\n",
           seen, accepted, rejected);
}

int main(int argc, char** argv) {
    if (argc == 2) {
        exerciseCorpus(argv[1]);
        return 0;
    }
    assert(argc == 1);
    EspNativeGameplayMonsterActivationSnapshot before, after;
    uint16_t sprite = 0;
    runtime.arenaFNV1a = 0x12345678U;
    EspNativeGameplayMonsterActivation_reset();
    assert(EspNativeGameplayMonsterActivation_observeVisible(83,4,231));
    assert(EspNativeGameplayMonsterActivation_observeVisible(202,4,274));
    assert(EspNativeGameplayMonsterActivation_observeVisible(83,4,199));
    assert(EspNativeGameplayMonsterActivation_count() == 2);
    assert(EspNativeGameplayMonsterActivation_getOrdered(0,&sprite) && sprite == 83);
    assert(EspNativeGameplayMonsterActivation_getOrdered(1,&sprite) && sprite == 202);
    assert(!EspNativeGameplayMonsterActivation_getOrdered(2,&sprite));
    assert(EspNativeGameplayMonsterActivation_snapshot(&before));
    assert(EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    assert(EspNativeGameplayMonsterActivation_snapshot(&after));
    assert(memcmp(&before,&after,sizeof before)==0);
    for (uint16_t i=0;i<62;++i)
        assert(EspNativeGameplayMonsterActivation_observeVisible(i,1,i));
    assert(EspNativeGameplayMonsterActivation_count()==64);
    assert(EspNativeGameplayMonsterActivation_snapshot(&before));
    assert(!EspNativeGameplayMonsterActivation_observeVisible(100,2,4));
    assert(!EspNativeGameplayMonsterActivation_observeVisible(1024,2,4));
    assert(EspNativeGameplayMonsterActivation_snapshot(&after));
    assert(memcmp(&before,&after,sizeof before)==0);
    printf("P4b state=%08x count=%u\n",(unsigned)after.stateFNV1a,(unsigned)after.activatedCount);
    return 0;
}
