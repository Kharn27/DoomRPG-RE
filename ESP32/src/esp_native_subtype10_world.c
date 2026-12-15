#include "esp_native_subtype10_world.h"

/* One private owner, no duplicate resident journal or pointers. The source
 * is built as a native TU but no firmware service references it yet. Linker
 * retention and actual CYD RAM/stack cost belong to the integration gate. */
static EspNativeSubtype10World world;
_Static_assert(sizeof(EspNativeMonsterLifecycle)==380U,"lifecycle budget");
_Static_assert(sizeof(EspNativeSubtype10Reservations)==24U,"reservation budget");
_Static_assert(sizeof(EspNativeSubtype10World)==404U,"world history budget");

const EspNativeSubtype10World* EspNativeSubtype10World_view(uint32_t arena){
    return arena&&world.lifecycle.drops.arena==arena?&world:NULL;
}

int EspNativeSubtype10World_begin(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    if(world.lifecycle.drops.arena||
       (source!=ESP_SUBTYPE10_WORLD_FRESH_MAP&&source!=ESP_SUBTYPE10_WORLD_LEGACY_LOAD))
        return 0;
    EspNativeSubtype10World next={0};
    const unsigned fresh=source==ESP_SUBTYPE10_WORLD_FRESH_MAP;
    if(!EspNativeMonsterLifecycle_init(&next.lifecycle,monsters,fresh))return 0;
    if(fresh){
        const EspNativeSubtype10DeathOrigins empty={0};
        /* Fresh binding may not silently discard any death provenance. */
        if(!origins||memcmp(origins,&empty,sizeof empty)||
           !EspNativeSubtype10Reservations_init(&next.reservations,&next.lifecycle,
               monsters,positions,origins,1U))return 0;
    }
    /* Legacy history remains UNKNOWN, reservation image stays all zero.
     * Never derive entitlement, inactive ring or death origin from LOAD HP.
     * A future versioned SAVE decoder must supply authenticated history. */
    world=next;
    return 1;
}

int EspNativeSubtype10World_retire(uint32_t arena){
    if(!EspNativeSubtype10World_view(arena))return 0;
    memset(&world,0,sizeof world);
    return 1;
}
