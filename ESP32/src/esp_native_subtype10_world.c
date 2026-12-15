#include "esp_native_subtype10_world.h"

/* One private owner, no duplicate resident journal or pointers.
 * Historical LOAD now references it; actual CYD RAM/stack cost still
 * belongs to material qualification. */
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

uint32_t EspNativeSubtype10World_boundArena(void){
    return world.lifecycle.drops.arena;
}

int EspNativeSubtype10World_beginLegacyLoad(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions){
    if(!arena||enemyCount>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT)return 0;
    if(enemyCount==0U){
        if(monsters||positions)return 0;
        EspNativeGameplayMonsterView empty={0};
        empty.sourceArenaFNV1a=arena;
        return EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,
            &empty,NULL,NULL);
    }
    if(!monsters||!positions||!monsters->records||!positions->records||
       monsters->sourceArenaFNV1a!=arena||positions->sourceArenaFNV1a!=arena||
       monsters->count!=enemyCount||positions->count!=enemyCount||
       positions->active!=1U)return 0;
    for(uint32_t i=0U;i<enemyCount;++i){
        if(monsters->records[i].spriteIndex!=positions->records[i].spriteIndex)return 0;
    }
    return EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,
        monsters,positions,NULL);
}
