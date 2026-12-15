#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_subtype10_world.h"

static void exercise(unsigned count){
    EspNativeGameplayMonsterRecord records[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterPositionRecord position[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    const EspNativeSubtype10Reservations emptyClaims={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=123U;
    monsters.records=count?records:NULL;positions.records=count?position:NULL;
    positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=(uint16_t)i;records[i].defTile=(uint16_t)i;
        records[i].alive=1U;records[i].subtype=10U;
        position[i].spriteIndex=(uint16_t)i;position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)((i%32U)*64U+32U);
        position[i].worldY=(uint16_t)((i/32U)*64U+32U);
    }
    const uint32_t arena=monsters.sourceArenaFNV1a;
    assert(!EspNativeSubtype10World_view(arena)&&!EspNativeSubtype10World_view(0U));
    assert(!EspNativeSubtype10World_retire(arena));
    assert(!EspNativeSubtype10World_begin((EspNativeSubtype10WorldSource)0,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,NULL,&origins));
    origins.bits[sizeof origins.bits-1U]=1U;
    assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    memset(&origins,0,sizeof origins);
    if(count){
        records[0].alive=0U;
        assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
        records[0].alive=1U;
    }
    assert(!EspNativeSubtype10World_view(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,&monsters,&positions,&origins));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    assert(bound&&!bound->lifecycle.orderKnown&&!bound->lifecycle.activeCount&&!bound->lifecycle.inactive.count);
    assert(EspNativeMonsterLifecycle_shapeValid(&bound->lifecycle,&monsters));
    assert(!memcmp(&bound->reservations,&emptyClaims,sizeof emptyClaims));
    for(unsigned i=0;i<count;++i){
        assert(EspNativeMonsterLifecycle_raw(&bound->lifecycle,(uint16_t)i)==ESP_NATIVE_MONSTER_FATE_UNKNOWN);
        assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,(uint16_t)i)==ESP_NATIVE_DROP_ONCE_UNKNOWN);
    }
    const EspNativeSubtype10World unknown=*bound;
    assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_retire(arena+1U)&&!EspNativeSubtype10World_view(arena+1U));
    assert(!memcmp(bound,&unknown,sizeof unknown));
    assert(EspNativeSubtype10World_retire(arena)&&!EspNativeSubtype10World_view(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    bound=EspNativeSubtype10World_view(arena);
    assert(bound&&bound->lifecycle.orderKnown&&bound->lifecycle.inactive.count==count&&!bound->lifecycle.activeCount);
    assert(EspNativeSubtype10Reservations_valid(&bound->reservations,&bound->lifecycle,&monsters,&positions,&origins));
    for(unsigned i=0;i<count;++i){
        assert(bound->lifecycle.inactive.sprites[i]==i);
        assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,(uint16_t)i)==ESP_NATIVE_DROP_ONCE_AVAILABLE);
    }
    const EspNativeSubtype10World known=*bound;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena+1U;
    assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_view(arena+1U)&&!memcmp(bound,&known,sizeof known));
    assert(EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_view(arena)&&EspNativeSubtype10World_view(arena+1U));
    assert(EspNativeSubtype10World_retire(arena+1U));
    printf("[SUBTYPE10-B5MA-WORLD] PASS roster=%u bytes=%u unknown=closed duplicate=closed arena=exact retire=exact provider=INVALID\n",count,(unsigned)sizeof known);
}

int main(void){
    exercise(0U);exercise(1U);exercise(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    return 0;
}
