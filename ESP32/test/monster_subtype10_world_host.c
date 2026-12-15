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

static void exerciseLegacyBoundary(unsigned count){
    EspNativeGameplayMonsterRecord records[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterPositionRecord position[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    const uint32_t arena=123U;
    const EspNativeSubtype10Reservations emptyClaims={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records; positions.records=position; positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)i;
        records[i].defTile=(uint16_t)i; records[i].subtype=10U;
        records[i].alive=(uint8_t)(i%2U);
    }
    assert(EspNativeSubtype10World_boundArena()==0U);
    assert(!EspNativeSubtype10World_beginLegacyLoad(0U,count,&monsters,&positions));
    assert(!EspNativeSubtype10World_beginLegacyLoad(arena,101U,&monsters,&positions));
    assert(!EspNativeSubtype10World_beginLegacyLoad(arena,0U,&monsters,NULL));
    assert(!EspNativeSubtype10World_beginLegacyLoad(arena,0U,NULL,&positions));
    if(count){
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,NULL,&positions));
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,NULL));
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena+1U,count,&monsters,&positions));
        positions.count=0U;
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
        positions.count=count; positions.active=0U;
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
        positions.active=1U; position[0].spriteIndex=1000U;
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
        position[0].spriteIndex=0U;
    }
    assert(EspNativeSubtype10World_boundArena()==0U);
    for(unsigned reload=0;reload<3U;++reload){
        /* Mixed dead/alive, then all alive: legacy provenance remains UNKNOWN. */
        if(reload==1U)for(unsigned i=0;i<count;++i)records[i].alive=1U;
        const EspNativeGameplayMonsterView* m=count?&monsters:NULL;
        const EspNativeGameplayMonsterPositionView* p=count?&positions:NULL;
        assert(EspNativeSubtype10World_beginLegacyLoad(arena,count,m,p));
        const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
        assert(bound&&EspNativeSubtype10World_boundArena()==arena);
        assert(!bound->lifecycle.orderKnown&&!bound->lifecycle.activeCount&&
               !bound->lifecycle.inactive.count);
        assert(!memcmp(&bound->reservations,&emptyClaims,sizeof emptyClaims));
        for(unsigned i=0;i<count;++i){
            assert(EspNativeMonsterLifecycle_raw(&bound->lifecycle,(uint16_t)i)==ESP_NATIVE_MONSTER_FATE_UNKNOWN);
            assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,(uint16_t)i)==ESP_NATIVE_DROP_ONCE_UNKNOWN);
        }
        const EspNativeSubtype10World before=*bound;
        assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,m,p));
        assert(!EspNativeSubtype10World_retire(arena+1U));
        assert(!memcmp(bound,&before,sizeof before));
        /* Same arena is only admissible after the explicit session retirement. */
        assert(EspNativeSubtype10World_retire(EspNativeSubtype10World_boundArena()));
        assert(!EspNativeSubtype10World_boundArena()&&!EspNativeSubtype10World_view(arena));
    }
    printf("[SUBTYPE10-B5MB1-LOAD] PASS roster=%u reload=3 unknown=exact refusals=closed retire=exact provider=INVALID\n",count);
}

static void exerciseFreshPrefix(unsigned count){
    EspNativeGameplayMonsterRecord records[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterPositionRecord position[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    const uint32_t arena=123U;
    uint16_t prefix[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    const unsigned active=count>1U?64U:count;
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)i;
        records[i].defTile=(uint16_t)i;records[i].alive=1U;records[i].subtype=10U;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)((i%32U)*64U+32U);
        position[i].worldY=(uint16_t)((i/32U)*64U+32U);
    }
    for(unsigned i=0;i<active;++i)prefix[i]=(uint16_t)(count-1U-i);
    const EspNativeGameplayMonsterView* m=count?&monsters:NULL;
    const EspNativeGameplayMonsterPositionView* p=count?&positions:NULL;
    assert(!EspNativeSubtype10World_beginFreshMap(0U,count,m,p,&origins,prefix,active));
    assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,count+1U));
    assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,NULL,prefix,active));
    origins.bits[sizeof origins.bits-1U]=1U;
    assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
    memset(&origins,0,sizeof origins);
    if(count){
        assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,NULL,active));
        assert(!EspNativeSubtype10World_beginFreshMap(arena+1U,count,m,p,&origins,prefix,active));
        const uint16_t saved=prefix[0];prefix[0]=1000U;
        assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
        prefix[0]=saved;
        records[0].alive=0U;
        assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
        records[0].alive=1U;
        position[0].worldX=0U;
        assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
        position[0].worldX=32U;
        if(active>1U){
            const uint16_t second=prefix[1];prefix[1]=prefix[0];
            assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
            prefix[1]=second;
        }
    }else assert(!EspNativeSubtype10World_beginFreshMap(arena,0U,&monsters,NULL,&origins,NULL,0U));
    assert(!EspNativeSubtype10World_boundArena());
    assert(EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,
        active?prefix:NULL,active));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    assert(bound&&bound->lifecycle.orderKnown&&bound->reservations.known&&
        bound->lifecycle.activeCount==active&&bound->lifecycle.inactive.count==count-active);
    assert(EspNativeSubtype10Reservations_valid(&bound->reservations,&bound->lifecycle,
        &monsters,&positions,&origins));
    for(unsigned i=0;i<active;++i)assert(bound->lifecycle.activeOrdinals[i]==prefix[i]);
    for(unsigned i=0;i<count-active;++i)assert(bound->lifecycle.inactive.sprites[i]==i);
    for(unsigned i=0;i<count;++i){
        assert(EspNativeMonsterLifecycle_raw(&bound->lifecycle,(uint16_t)i)==ESP_NATIVE_MONSTER_FATE_LIVE);
        assert(EspNativeMonsterDropOnce_raw(&bound->lifecycle.drops,(uint16_t)i)==ESP_NATIVE_DROP_ONCE_AVAILABLE);
    }
    const EspNativeSubtype10World before=*bound;
    assert(!EspNativeSubtype10World_beginFreshMap(arena,count,m,p,&origins,prefix,active));
    assert(!EspNativeSubtype10World_beginLegacyLoad(arena,count,m,p));
    assert(!memcmp(bound,&before,sizeof before));
    assert(EspNativeSubtype10World_retire(arena)&&!EspNativeSubtype10World_boundArena());
    printf("[SUBTYPE10-B5MB2-FRESH] PASS roster=%u activePrefix=%u inactive=%u history=known refusal=closed provider=INVALID\n",count,active,count-active);
}

int main(void){
    exercise(0U);exercise(1U);exercise(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    exerciseLegacyBoundary(0U);exerciseLegacyBoundary(1U);
    exerciseLegacyBoundary(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    exerciseFreshPrefix(0U);exerciseFreshPrefix(1U);
    exerciseFreshPrefix(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    return 0;
}
