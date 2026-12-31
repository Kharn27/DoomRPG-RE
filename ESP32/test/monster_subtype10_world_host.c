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

static void exerciseLivingTransition(void){
    const uint32_t arena=123U;
    const uint16_t ids[]={7U,30U,61U,101U};
    EspNativeGameplayMonsterRecord records[4]={0};
    EspNativeGameplayMonsterPositionRecord position[4]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    monsters.count=positions.count=4U;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<4U;++i){
        records[i].spriteIndex=position[i].spriteIndex=ids[i];
        records[i].defTile=ids[i];records[i].alive=1U;
        records[i].subtype=10U;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
    }
#define MOVE(op,sprite) EspNativeSubtype10World_commitLivingTransition( \
    op,sprite,&monsters,&positions,&origins)
#define ACT ESP_SUBTYPE10_LIVING_ACTIVATE
#define DEACT ESP_SUBTYPE10_LIVING_DEACTIVATE
#define BAD ESP_SUBTYPE10_LIVING_INVALID
#define SAME ESP_SUBTYPE10_LIVING_UNCHANGED
#define DONE ESP_SUBTYPE10_LIVING_COMMITTED
    assert(MOVE(ACT,7U)==BAD&&!EspNativeSubtype10World_boundArena());
    assert(EspNativeSubtype10World_beginLegacyLoad(arena,4U,&monsters,&positions));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World unknown=*bound;
    assert(MOVE(ACT,7U)==BAD&&MOVE(DEACT,7U)==BAD);
    assert(!memcmp(bound,&unknown,sizeof unknown));
    assert(EspNativeSubtype10World_retire(arena));
    const uint16_t prefix[]={30U,101U};
    assert(EspNativeSubtype10World_beginFreshMap(arena,4U,&monsters,&positions,
        &origins,prefix,2U));
    bound=EspNativeSubtype10World_view(arena);
    EspNativeSubtype10World expected=*bound;
    assert(MOVE(ACT,30U)==SAME&&MOVE(DEACT,7U)==SAME);
    assert(!memcmp(bound,&expected,sizeof expected));

    /* Original Game_activate removes inactive head and appends active tail. */
    assert(MOVE(ACT,7U)==DONE);
    expected.lifecycle.activeCount=3U;
    expected.lifecycle.activeOrdinals[2]=0U;
    expected.lifecycle.inactive.count=1U;
    expected.lifecycle.inactive.sprites[0]=61U;
    expected.lifecycle.inactive.sprites[1]=0U;
    assert(!memcmp(bound,&expected,sizeof expected));

    /* Original Game_deactivate removes active head and appends inactive tail. */
    assert(MOVE(DEACT,30U)==DONE);
    expected.lifecycle.activeCount=2U;
    expected.lifecycle.activeOrdinals[0]=3U;
    expected.lifecycle.activeOrdinals[1]=0U;
    expected.lifecycle.activeOrdinals[2]=0U;
    expected.lifecycle.inactive.count=2U;
    expected.lifecycle.inactive.sprites[1]=30U;
    assert(!memcmp(bound,&expected,sizeof expected));

    /* Reactivation belongs to the new tail, not the first-ever observation. */
    assert(MOVE(ACT,30U)==DONE);
    expected.lifecycle.activeCount=3U;
    expected.lifecycle.activeOrdinals[2]=1U;
    expected.lifecycle.inactive.count=1U;
    expected.lifecycle.inactive.sprites[1]=0U;
    assert(!memcmp(bound,&expected,sizeof expected));
    assert(MOVE(ACT,30U)==SAME&&MOVE(DEACT,61U)==SAME);

    /* Each rejected cross-owner input must preserve the entire 404 B image. */
    assert(MOVE((EspNativeSubtype10LivingTransition)0,61U)==BAD);
    assert(MOVE(ACT,999U)==BAD);
    monsters.sourceArenaFNV1a=arena+1U;
    assert(MOVE(ACT,61U)==BAD);monsters.sourceArenaFNV1a=arena;
    positions.sourceArenaFNV1a=arena+1U;
    assert(MOVE(ACT,61U)==BAD);positions.sourceArenaFNV1a=arena;
    records[2].defTile=62U;
    assert(MOVE(ACT,61U)==BAD);records[2].defTile=61U;
    records[2].alive=0U;
    assert(MOVE(ACT,61U)==BAD&&MOVE(DEACT,61U)==BAD);records[2].alive=1U;
    position[2].spriteIndex=62U;
    assert(MOVE(ACT,61U)==BAD);position[2].spriteIndex=61U;
    origins.bits[0]=1U;
    assert(MOVE(ACT,61U)==BAD);origins.bits[0]=0U;
    assert(EspNativeSubtype10World_commitLivingTransition(ACT,61U,&monsters,
        NULL,&origins)==BAD);
    assert(EspNativeSubtype10World_commitLivingTransition(ACT,61U,&monsters,
        &positions,NULL)==BAD);
    assert(!memcmp(bound,&expected,sizeof expected));

    /* Empty inactive ring and then empty active ring, with byte-exact tails. */
    assert(MOVE(ACT,61U)==DONE);
    expected.lifecycle.activeCount=4U;
    expected.lifecycle.activeOrdinals[3]=2U;
    expected.lifecycle.inactive.count=0U;expected.lifecycle.inactive.sprites[0]=0U;
    assert(!memcmp(bound,&expected,sizeof expected));
    const uint16_t drain[]={101U,7U,30U,61U};
    for(unsigned i=0;i<4U;++i)assert(MOVE(DEACT,drain[i])==DONE);
    expected.lifecycle.activeCount=0U;
    memset(expected.lifecycle.activeOrdinals,0,sizeof expected.lifecycle.activeOrdinals);
    expected.lifecycle.inactive.count=4U;
    memcpy(expected.lifecycle.inactive.sprites,drain,sizeof drain);
    assert(!memcmp(bound,&expected,sizeof expected));
    assert(EspNativeSubtype10Reservations_valid(&bound->reservations,&bound->lifecycle,
        &monsters,&positions,&origins));
    assert(EspNativeSubtype10World_retire(arena));
    assert(MOVE(ACT,7U)==BAD&&!EspNativeSubtype10World_boundArena());
#undef MOVE
#undef ACT
#undef DEACT
#undef BAD
#undef SAME
#undef DONE
    puts("[SUBTYPE10-B5MC1-LIVING] PASS transitions=8 idempotence=4 exactImages=yes unknown=closed stale=closed provider=INVALID");
}

static void exerciseActivationBatch(unsigned count){
    const uint32_t arena=123U;
    EspNativeGameplayMonsterRecord records[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterPositionRecord position[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    uint16_t order[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT]={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(2U*i+7U);
        records[i].defTile=(uint16_t)i;records[i].alive=1U;records[i].subtype=10U;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)((i%32U)*64U+32U);
        position[i].worldY=(uint16_t)((i/32U)*64U+32U);
        order[count-1U-i]=records[i].spriteIndex;
    }
#define BATCH(ids,n) EspNativeSubtype10World_commitActivationBatch(ids,n,&monsters,&positions,&origins)
#define INVALID ESP_SUBTYPE10_LIVING_INVALID
#define UNCHANGED ESP_SUBTYPE10_LIVING_UNCHANGED
#define COMMITTED ESP_SUBTYPE10_LIVING_COMMITTED
    assert(BATCH(NULL,0U)==INVALID);
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,&monsters,&positions,NULL));
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World unknown=*bound;
    assert(BATCH(order,count)==INVALID&&!memcmp(bound,&unknown,sizeof unknown));
    assert(EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    bound=EspNativeSubtype10World_view(arena);
    EspNativeSubtype10World expected=*bound;
    assert(BATCH(NULL,0U)==UNCHANGED);
    assert(BATCH(NULL,1U)==INVALID&&BATCH(order,count+1U)==INVALID);
    if(count){
        const uint16_t first=order[0];
        assert(EspNativeSubtype10World_commitLivingTransition(ESP_SUBTYPE10_LIVING_ACTIVATE,
            first,&monsters,&positions,&origins)==COMMITTED);
        expected=*bound;
        const uint16_t bad[]={count>1U?order[1]:first,999U};
        const uint16_t duplicate[]={bad[0],bad[0]};
        assert(BATCH(bad,2U)==INVALID&&BATCH(duplicate,2U)==INVALID);
        positions.sourceArenaFNV1a=arena+1U;
        assert(BATCH(order,count)==INVALID);
        positions.sourceArenaFNV1a=arena;
        assert(!memcmp(bound,&expected,sizeof expected));
        const unsigned partial=count>2U?count/2U:count;
        for(unsigned i=1U;i<partial;++i)
            assert(EspNativeMonsterLifecycle_moveToActive(&expected.lifecycle,
                (uint16_t)(count-1U-i),order[i]));
        assert(BATCH(order,partial)==(partial>1U?COMMITTED:UNCHANGED));
        assert(!memcmp(bound,&expected,sizeof expected));
        for(unsigned i=partial;i<count;++i)
            assert(EspNativeMonsterLifecycle_moveToActive(&expected.lifecycle,
                (uint16_t)(count-1U-i),order[i]));
        assert(BATCH(order,count)==(partial<count?COMMITTED:UNCHANGED));
        assert(!memcmp(bound,&expected,sizeof expected));
        assert(bound->lifecycle.activeCount==count&&!bound->lifecycle.inactive.count);
        for(unsigned i=0;i<count;++i)assert(bound->lifecycle.activeOrdinals[i]==count-1U-i);
    }
    assert(BATCH(order,count)==UNCHANGED);
    assert(!memcmp(bound,&expected,sizeof expected));
    assert(EspNativeSubtype10Reservations_valid(&bound->reservations,&bound->lifecycle,
        &monsters,&positions,&origins));
    assert(EspNativeSubtype10World_retire(arena));
    assert(BATCH(order,count)==INVALID);
#undef BATCH
#undef INVALID
#undef UNCHANGED
#undef COMMITTED
    printf("[SUBTYPE10-B5MC2A-BATCH] PASS roster=%u order=exact invalid=atomic replay=unchanged provider=INVALID\n",count);
}

static void exerciseSubtype7Journal(void){
    const uint32_t arena=123U;
    EspNativeGameplayMonsterRecord records[3]={0};
    EspNativeGameplayMonsterPositionRecord position[3]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    EspNativeSubtype10Subtype7Journal j={0};
    uint8_t classify=0xffU;
    monsters.count=positions.count=3U;
    monsters.records=records;positions.records=position;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    positions.active=1U;
    for(unsigned i=0;i<3U;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(20U+i);
        records[i].defTile=(uint16_t)(38U-(i?9U:0U));
        records[i].alive=1U;records[i].subtype=(uint8_t)(i?4U:7U);
        position[i].tileIndex=0U;position[i].worldX=position[i].worldY=32U;
    }
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
                                        &monsters,&positions,&origins));
    const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
    assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_abortSubtype7(&j));
    /* A first admission which is still private blocks all session resets.
     * Its exact rollback should preserve both canonical owners. */
    assert(EspNativeSubtype10World_prepareSubtype7(20U,100U,1U,0U,
        &monsters,&positions,&origins,&j,&classify));
    assert(classify==1U&&j.open==1U&&j.epoch!=0U&&!j.reserved);
    /* A copied caller journal is never the transaction owner, even when
     * its epoch, before/after images and every field are byte-identical. */
    EspNativeSubtype10Subtype7Journal clone=j;
    assert(!EspNativeSubtype10World_abortSubtype7(&clone));
    assert(!EspNativeSubtype10World_commitSubtype7(&clone,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&clone,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_finishSubtype7(&clone,&monsters,&positions,&origins));
    assert(j.open==1U&&!j.reserved&&
           !memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,0U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    assert(EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,0U));
    assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,1U)==ESP_NATIVE_MONSTER_FATE_LIVE);
    assert(EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,1U));
    assert(!EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,2U));
    assert(EspNativeMonsterDropOnce_raw(&j.after.lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(EspNativeMonsterDropOnce_raw(&j.after.lifecycle.drops,1U)==ESP_NATIVE_DROP_ONCE_AVAILABLE);
    /* A second valid prepare is refused while the first journal owns the
     * session. Neither the output byte nor the original caller-owned
     * journal may be modified by that failed attempt. */
    const EspNativeSubtype10Subtype7Journal pending=j;
    classify=0xa5U;
    assert(!EspNativeSubtype10World_prepareSubtype7(20U,0U,0U,0U,
        &monsters,&positions,&origins,&j,&classify));
    assert(classify==0xa5U);
    assert(!memcmp(&j,&pending,sizeof pending));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    assert(!EspNativeSubtype10World_retire(arena));
    assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    assert(EspNativeSubtype10World_abortSubtype7(&j));
    assert(!EspNativeSubtype10World_abortSubtype7(&j));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    assert(EspNativeSubtype10World_prepareSubtype7(20U,100U,1U,1U,
        &monsters,&positions,&origins,&j,&classify));
    records[0].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
    /* All external commit prerequisites now hold. Only caller identity
     * distinguishes the copied journal from the legitimate one. */
    clone=j;
    assert(!EspNativeSubtype10World_commitSubtype7(&clone,&monsters,&positions,&origins));
    assert(!memcmp(&j,&clone,sizeof j));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    /* An in-place journal edit can retain valid fates and provenance.
     * The common owner must reject its altered candidate anyway. */
    j.after.lifecycle.entityGib[0]^=0x04U;
    assert(EspNativeSubtype10Reservations_valid(
        &j.after.reservations,&j.after.lifecycle,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    j.after.lifecycle.entityGib[0]^=0x04U;
    assert(EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    assert(j.reserved==1U);
    /* The inverse must not publish the LIVE before-image while the
     * authoritative external parent is still dead. */
    assert(!EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(j.reserved==1U);
    assert(!memcmp(EspNativeSubtype10World_view(arena),&j.after,sizeof j.after));
    assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    clone=j;
    assert(!EspNativeSubtype10World_finishSubtype7(&clone,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&clone,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_abortSubtype7(&clone));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&j.after,sizeof j.after));
    assert(!EspNativeSubtype10World_abortSubtype7(&j));
    assert(!EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10Reservations_valid(
        &EspNativeSubtype10World_view(arena)->reservations,
        &EspNativeSubtype10World_view(arena)->lifecycle,&monsters,&positions,&origins));
    records[0].alive=1U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_UNKNOWN));
    /* A tampered before-image cannot roll back an already committed world,
     * even after the authoritative external parent was fully restored. */
    j.before.lifecycle.entityGib[0]^=0x04U;
    assert(EspNativeSubtype10Reservations_valid(
        &j.before.reservations,&j.before.lifecycle,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&j.after,sizeof j.after));
    j.before.lifecycle.entityGib[0]^=0x04U;
    assert(EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_abortSubtype7(&clone));
    assert(!EspNativeSubtype10World_finishSubtype7(&clone,&monsters,&positions,&origins));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(EspNativeSubtype10World_retire(arena));
    /* A second complete path seals the success instead of rolling it
     * back. The open journal excludes competing activation and deactivation. */
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
                                        &monsters,&positions,&origins));
    const EspNativeSubtype10World fresh=*EspNativeSubtype10World_view(arena);
    assert(EspNativeSubtype10World_prepareSubtype7(20U,100U,0U,1U,
        &monsters,&positions,&origins,&j,&classify));
    assert(EspNativeSubtype10World_commitLivingTransition(
        ESP_SUBTYPE10_LIVING_ACTIVATE,21U,&monsters,&positions,&origins)==
        ESP_SUBTYPE10_LIVING_INVALID);
    assert(EspNativeSubtype10World_commitActivationBatch(
        &position[1].spriteIndex,1U,&monsters,&positions,&origins)==
        ESP_SUBTYPE10_LIVING_INVALID);
    assert(!memcmp(EspNativeSubtype10World_view(arena),&fresh,sizeof fresh));
    records[0].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
    assert(EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
    /* A generic HIDDEN/NORMAL image is shape-valid, but may not seal the
     * SPECIAL parent associated with this exact subtype7 journal. */
    const EspNativeSubtype10World committed=*EspNativeSubtype10World_view(arena);
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10Reservations_valid(&committed.reservations,
        &committed.lifecycle,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_finishSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_retire(arena));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&committed,sizeof committed));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
    /* Even an untouched committed world must not release its session lock
     * if the outer caller changed its supposedly immutable rollback image. */
    j.before.lifecycle.entityGib[0]^=0x04U;
    assert(!EspNativeSubtype10World_finishSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_retire(arena));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&committed,sizeof committed));
    j.before.lifecycle.entityGib[0]^=0x04U;
    assert(EspNativeSubtype10World_finishSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_finishSubtype7(&j,&monsters,&positions,&origins));
    assert(!EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
    assert(EspNativeSubtype10World_retire(arena));
    records[0].alive=1U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_UNKNOWN));

    /* Wrong authored child defTile must refuse without writing any output. */
    records[1].defTile=30U;
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
                                        &monsters,&positions,&origins));
    const EspNativeSubtype10World foreign=*EspNativeSubtype10World_view(arena);
    const uint8_t priorClassify=classify;
    assert(!EspNativeSubtype10World_prepareSubtype7(20U,100U,1U,0U,
        &monsters,&positions,&origins,&j,&classify));
    assert(classify==priorClassify);
    assert(!memcmp(EspNativeSubtype10World_view(arena),&foreign,sizeof foreign));
    assert(EspNativeSubtype10World_retire(arena));
    records[1].defTile=29U;
    puts("[SUBTYPE10-S7-JOURNAL] PASS prepare=atomic blocked=LIVE entityGib=historical special=validated commit=once rollback=exact abort=once clone=closed prepareBusy=atomic journalSeal=exact finishSpecial=strict retire=guard");
}

/* Two authored subtype7 families in ONE radial transaction. This uses the
 * real common-history owner, but controlled MonsterState and Position views:
 * it is not an end-to-end MonsterCombat/Spatial/BirthBatch integration test. */
static void exerciseSubtype7Radial(void){
    const uint32_t arena=4242U;
    EspNativeGameplayMonsterRecord records[6]={0};
    EspNativeGameplayMonsterPositionRecord position[6]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    EspNativeSubtype10Subtype7Journal j={0};
    uint8_t classify=0xffU;
    const uint16_t sprites[]={20U,21U,22U,30U,31U,32U};
    const uint16_t defs[]={38U,29U,29U,39U,30U,30U};
    monsters.count=positions.count=6U;
    monsters.records=records;positions.records=position;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    positions.active=1U;
    for(unsigned i=0U;i<6U;++i){
        records[i].spriteIndex=position[i].spriteIndex=sprites[i];
        records[i].defTile=defs[i];
        records[i].alive=1U;
        records[i].subtype=(uint8_t)((i==0U||i==3U)?7U:4U);
        position[i].tileIndex=0U;
        position[i].worldX=position[i].worldY=32U;
    }
    for(unsigned round=0U;round<2U;++round){
        assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
            &monsters,&positions,&origins));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        assert(EspNativeSubtype10World_prepareSubtype7(20U,100U,1U,0U,
            &monsters,&positions,&origins,&j,&classify));
        /* Parent is still alive: prepared fate cannot be borrowed yet. */
        const EspNativeSubtype10World* leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        records[0].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&j.after);
        const EspNativeSubtype10Subtype7Journal pending=j;
        classify=0xa5U;
        /* The first parent may be shape-valid HIDDEN/NORMAL, but that is
         * not the earlier SPECIAL origin required to extend the batch. */
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
        assert(EspNativeSubtype10Reservations_valid(
            &j.after.reservations,&j.after.lifecycle,&monsters,&positions,&origins));
        assert(!EspNativeSubtype10World_extendSubtype7(&j,30U,100U,0U,1U,
            &monsters,&positions,&origins,&classify));
        assert(classify==0xa5U&&!memcmp(&j,&pending,sizeof pending));
        assert(!memcmp(EspNativeSubtype10World_view(arena),
            &original,sizeof original));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        /* Repeating the already hidden parent cannot change the candidate. */
        assert(!EspNativeSubtype10World_extendSubtype7(&j,20U,100U,0U,0U,
            &monsters,&positions,&origins,&classify));
        assert(classify==0xa5U&&!memcmp(&j,&pending,sizeof pending));
        /* An incorrectly authored second family also fails closed. */
        records[4].defTile=31U;
        assert(!EspNativeSubtype10World_extendSubtype7(&j,30U,100U,0U,1U,
            &monsters,&positions,&origins,&classify));
        assert(classify==0xa5U&&!memcmp(&j,&pending,sizeof pending));
        records[4].defTile=30U;
        assert(EspNativeSubtype10World_extendSubtype7(&j,30U,100U,0U,1U,
            &monsters,&positions,&origins,&classify));
        /* A second uncommitted parent must not be offered to BirthBatch. */
        leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        assert(!memcmp(EspNativeSubtype10World_view(arena),
            &original,sizeof original));
        assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,0U)==
            ESP_NATIVE_MONSTER_FATE_HIDDEN);
        assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,3U)==
            ESP_NATIVE_MONSTER_FATE_HIDDEN);
        assert(EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,1U));
        assert(EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,5U));
        assert(!EspNativeMonsterLifecycle_gibHistory(&j.after.lifecycle,2U));
        records[3].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,3U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&j.after);
        /* Pointer identity and journal integrity matter even for reads. */
        const EspNativeSubtype10Subtype7Journal impostor=j;
        leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &impostor,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        j.after.lifecycle.entityGib[0]^=0x04U;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        j.after.lifecycle.entityGib[0]^=0x04U;
        assert(EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&j.after);
        /* A generic NORMAL/HIDDEN origin can be structurally valid but must
         * not stand in for the second family SPECIAL death at commit. */
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,3U,ESP_SUBTYPE10_DEATH_NORMAL));
        assert(EspNativeSubtype10Reservations_valid(&j.after.reservations,
            &j.after.lifecycle,&monsters,&positions,&origins));
        leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        assert(!EspNativeSubtype10World_commitSubtype7(
            &j,&monsters,&positions,&origins));
        assert(!memcmp(EspNativeSubtype10World_view(arena),
            &original,sizeof original));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,3U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(EspNativeSubtype10World_commitSubtype7(
            &j,&monsters,&positions,&origins));
        leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&original);
        assert(EspNativeSubtype10Reservations_valid(
            &EspNativeSubtype10World_view(arena)->reservations,
            &EspNativeSubtype10World_view(arena)->lifecycle,
            &monsters,&positions,&origins));
        if(round==0U){
            /* The common owner stays committed until BOTH external parent
             * records and their origins have been restored. */
            records[0].alive=1U;
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,0U,ESP_SUBTYPE10_DEATH_UNKNOWN));
            assert(!EspNativeSubtype10World_rollbackSubtype7(
                &j,&monsters,&positions,&origins));
            assert(!memcmp(EspNativeSubtype10World_view(arena),
                &j.after,sizeof j.after));
            records[3].alive=1U;
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,3U,ESP_SUBTYPE10_DEATH_UNKNOWN));
            assert(EspNativeSubtype10World_rollbackSubtype7(
                &j,&monsters,&positions,&origins));
            assert(!memcmp(EspNativeSubtype10World_view(arena),
                &original,sizeof original));
        }else{
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,3U,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(!EspNativeSubtype10World_finishSubtype7(
                &j,&monsters,&positions,&origins));
            assert(!EspNativeSubtype10World_retire(arena));
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,3U,ESP_SUBTYPE10_DEATH_SPECIAL));
            assert(EspNativeSubtype10World_finishSubtype7(
                &j,&monsters,&positions,&origins));
        }
        assert(EspNativeSubtype10World_retire(arena));
    }
    puts("[SUBTYPE10-S7-RADIAL] PASS two-families=one-journal extend=atomic priorSpecial=required finalSpecial=all rollback=global finish=all borrow=precommit-only");
}


/* Mixed death history uses the real shared owner and synthetic external
 * states. Covers generic-first, special-first, final commit and inverse. */
static void exerciseDeferredPlacement(void){
    enum { count=6 };
    const uint32_t arena=4244U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    EspNativeSubtype10Subtype7Journal j={0};
    const uint16_t sprites[]={20U,21U,22U,30U,31U,32U};
    const uint16_t defs[]={38U,29U,29U,39U,30U,30U};
    monsters.count=positions.count=count;
    monsters.records=records;positions.records=position;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    positions.active=1U;
    for(unsigned i=0U;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=sprites[i];
        records[i].defTile=defs[i];
        records[i].alive=1U;
        records[i].subtype=(uint8_t)((i==0U||i==3U)?7U:4U);
        position[i].tileIndex=0U;
        position[i].worldX=position[i].worldY=32U;
    }
    for(unsigned flags=0U;flags<4U;++flags){
        assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
            &monsters,&positions,&origins));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        assert(EspNativeSubtype10World_beginDeathJournal(&monsters,&positions,&origins,&j));
        uint8_t classify=0xffU;
        assert(EspNativeSubtype10World_deferSubtype7Placement(&j,20U,100U,
            &monsters,&positions,&origins,&classify));
        const EspNativeSubtype10Subtype7Journal pending=j;
        assert(!EspNativeSubtype10World_completeSubtype7Placement(&j,20U,1U,1U,
            &monsters,&positions,&origins));
        assert(!memcmp(&j,&pending,sizeof pending));
        records[0].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        const EspNativeSubtype10World* leased=&original;
        assert(!EspNativeSubtype10World_borrowSubtype7Candidate(&j,
            &monsters,&positions,&origins,&leased));
        assert(leased==&original);
        assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
        assert(!EspNativeSubtype10World_extendSubtype7(&j,30U,100U,0U,0U,
            &monsters,&positions,&origins,&classify));
        assert(!EspNativeSubtype10World_completeSubtype7Placement(&j,30U,1U,1U,
            &monsters,&positions,&origins));
        assert(!memcmp(&j,&pending,sizeof pending));
        assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        j.pendingFamily=0U; /* attempts to bypass seal and commit */
        assert(!EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
        j.pendingFamily=pending.pendingFamily;
        assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
        assert(!EspNativeSubtype10World_completeSubtype7Placement(&j,20U,1U,1U,
            &monsters,&positions,&origins));
        assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(!EspNativeSubtype10World_completeSubtype7Placement(&j,20U,2U,0U,
            &monsters,&positions,&origins));
        assert(!memcmp(&j,&pending,sizeof pending));
        assert(EspNativeSubtype10World_completeSubtype7Placement(&j,20U,
            flags&1U,(flags>>1U)&1U,&monsters,&positions,&origins));
        assert(!EspNativeSubtype10World_completeSubtype7Placement(&j,20U,0U,0U,
            &monsters,&positions,&origins));
        assert(EspNativeSubtype10World_borrowSubtype7Candidate(&j,
            &monsters,&positions,&origins,&leased));
        assert(leased==&j.after);
        for(unsigned k=1U;k<=2U;++k){
            assert(EspNativeMonsterLifecycle_raw(&leased->lifecycle,(uint16_t)k)==ESP_NATIVE_MONSTER_FATE_LIVE);
            assert(EspNativeMonsterLifecycle_gibHistory(&leased->lifecycle,(uint16_t)k)==((flags>>(k-1U))&1U));
        }
        assert(EspNativeSubtype10World_deferSubtype7Placement(&j,30U,100U,
            &monsters,&positions,&origins,&classify));
        records[3].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(&origins,3U,ESP_SUBTYPE10_DEATH_SPECIAL));
        if(flags==0U){
            /* The outer caller can restore and abort an unresolved receipt. */
            records[0].alive=records[3].alive=1U;
            memset(&origins,0,sizeof origins);
            assert(EspNativeSubtype10World_abortSubtype7(&j));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        }else{
            assert(EspNativeSubtype10World_completeSubtype7Placement(&j,30U,0U,1U,
                &monsters,&positions,&origins));
            assert(EspNativeSubtype10World_commitSubtype7(&j,&monsters,&positions,&origins));
            records[0].alive=records[3].alive=1U;
            memset(&origins,0,sizeof origins);
            assert(EspNativeSubtype10World_rollbackSubtype7(&j,&monsters,&positions,&origins));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        }
        assert(EspNativeSubtype10World_retire(arena));
    }
    puts("[MONSTERHISTORY-DEFERRED-SPATIAL] PASS flags=4 parent-before=required unresolved-commit=closed mismatch/tamper=closed extension=ordered abort/rollback=exact");
}

static void exerciseMixedDeathJournal(void){
    enum { count=6 };
    const uint32_t arena=4243U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    EspNativeSubtype10Subtype7Journal j={0};
    const uint16_t sprites[]={20U,21U,22U,30U,31U,32U};
    const uint16_t defs[]={38U,29U,29U,1U,2U,3U};
    const uint16_t observed[]={30U,20U,31U,32U};
    const EspNativeMonsterDeathHistoryEvent head[]={{3U,100U}};
    const EspNativeMonsterDeathHistoryEvent tail[]={{4U,200U},{5U,10U}};
    monsters.count=positions.count=count;
    monsters.records=records;positions.records=position;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    positions.active=1U;
    for(unsigned i=0U;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=sprites[i];
        records[i].defTile=defs[i];
        records[i].alive=1U;
        records[i].subtype=(uint8_t)(i==0U?7U:(i<3U?4U:(i==5U?8U:0U)));
        position[i].tileIndex=0U;
        position[i].worldX=position[i].worldY=32U;
    }
    for(unsigned round=0U;round<3U;++round){
        assert(EspNativeSubtype10World_beginFreshMap(arena,count,&monsters,
            &positions,&origins,observed,4U));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        const EspNativeSubtype10World* leased=&original;
        uint8_t classify=0xffU;
        if(round<2U){
            assert(EspNativeSubtype10World_beginDeathJournal(
                &monsters,&positions,&origins,&j));
            assert(!EspNativeSubtype10World_commitSubtype7(
                &j,&monsters,&positions,&origins));
            assert(!EspNativeSubtype10World_borrowSubtype7Candidate(
                &j,&monsters,&positions,&origins,&leased));
            assert(leased==&original);
            assert(!EspNativeSubtype10World_retire(arena));
            records[3].alive=0U;
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,3U,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(EspNativeSubtype10World_recordCommittedDeaths(
                head,1U,&monsters,&positions,&origins,observed,4U)==
                ESP_MONSTER_DEATH_HISTORY_INVALID);
            assert(EspNativeSubtype10World_extendCommittedDeaths(
                &j,head,1U,&monsters,&positions,&origins,observed,4U));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
            assert(EspNativeSubtype10World_extendSubtype7(
                &j,20U,100U,1U,0U,&monsters,&positions,&origins,&classify));
        }else{
            assert(EspNativeSubtype10World_prepareSubtype7(
                20U,100U,1U,0U,&monsters,&positions,&origins,&j,&classify));
        }
        records[0].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(EspNativeSubtype10World_borrowSubtype7Candidate(
            &j,&monsters,&positions,&origins,&leased));
        assert(leased==&j.after);
        if(round==2U){
            records[3].alive=0U;
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,3U,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(EspNativeSubtype10World_extendCommittedDeaths(
                &j,head,1U,&monsters,&positions,&origins,observed,4U));
        }
        const EspNativeSubtype10Subtype7Journal pending=j;
        /* Previous child-family origin substitution must not pass through
         * ordinary batch staging, even if the hidden fate is shape-valid. */
        records[4].alive=records[5].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,4U,ESP_SUBTYPE10_DEATH_GIB));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,5U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
        assert(!EspNativeSubtype10World_extendCommittedDeaths(
            &j,tail,2U,&monsters,&positions,&origins,observed,4U));
        assert(!memcmp(&j,&pending,sizeof pending));
        assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
        assert(!EspNativeSubtype10World_extendCommittedDeaths(
            &j,tail,1U,&monsters,&positions,&origins,observed,4U));
        assert(!memcmp(&j,&pending,sizeof pending));
        assert(EspNativeSubtype10World_extendCommittedDeaths(
            &j,tail,2U,&monsters,&positions,&origins,observed,4U));
        assert(!EspNativeSubtype10World_extendCommittedDeaths(
            &j,tail,2U,&monsters,&positions,&origins,observed,4U));
        assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,3U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
        assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,4U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
        assert(EspNativeMonsterLifecycle_raw(&j.after.lifecycle,5U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
        assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        /* GIB vs NORMAL substitutions may have the same hidden fate. */
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,4U,ESP_SUBTYPE10_DEATH_NORMAL));
        assert(!EspNativeSubtype10World_commitSubtype7(
            &j,&monsters,&positions,&origins));
        assert(EspNativeSubtype10DeathOrigin_write(
            &origins,4U,ESP_SUBTYPE10_DEATH_GIB));
        j.stagedOrigins.bits[0]^=1U;
        assert(!EspNativeSubtype10World_commitSubtype7(
            &j,&monsters,&positions,&origins));
        j.stagedOrigins.bits[0]^=1U;
        assert(EspNativeSubtype10World_commitSubtype7(
            &j,&monsters,&positions,&origins));
        assert(!memcmp(EspNativeSubtype10World_view(arena),&j.after,sizeof j.after));
        if(round==0U){
            records[0].alive=1U;
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,0U,ESP_SUBTYPE10_DEATH_UNKNOWN));
            assert(!EspNativeSubtype10World_rollbackSubtype7(
                &j,&monsters,&positions,&origins));
            for(unsigned k=3U;k<count;++k)records[k].alive=1U;
            memset(&origins,0,sizeof origins);
            assert(EspNativeSubtype10World_rollbackSubtype7(
                &j,&monsters,&positions,&origins));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        }else{
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,4U,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(!EspNativeSubtype10World_finishSubtype7(
                &j,&monsters,&positions,&origins));
            assert(EspNativeSubtype10DeathOrigin_write(
                &origins,4U,ESP_SUBTYPE10_DEATH_GIB));
            assert(EspNativeSubtype10World_finishSubtype7(
                &j,&monsters,&positions,&origins));
            for(unsigned k=0U;k<count;++k)records[k].alive=1U;
            memset(&origins,0,sizeof origins);
        }
        assert(EspNativeSubtype10World_retire(arena));
    }
    assert(EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
    const EspNativeSubtype10World legacy=*EspNativeSubtype10World_view(arena);
    assert(!EspNativeSubtype10World_beginDeathJournal(&monsters,&positions,&origins,&j));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&legacy,sizeof legacy));
    assert(EspNativeSubtype10World_retire(arena));
    puts("[MONSTERHISTORY-MIXED] PASS ordinary-first=2 special-first=1 provenance=sealed partial/replay=closed rollback=exact legacy=unknown");
}

static void exerciseCommittedDeath(void){
    enum { count=5 };
    const uint32_t arena=123U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(i+10);
        records[i].alive=1U;records[i].defTile=(uint16_t)i;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
    }
    const uint16_t initial[]={12U};
    const uint16_t observed[]={12U,10U,14U};
    assert(EspNativeSubtype10World_beginFreshMap(arena,count,
        &monsters,&positions,&origins,initial,1U));
    const EspNativeSubtype10World* resident=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World before=*resident;
    /* Live victims, wrong order, duplicate, wrong position and foreign
     * unrelated dead records must never publish a partial history. */
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    records[0].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
    const uint16_t duplicate[]={12U,10U,10U};
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,duplicate,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    const uint16_t wrongPrefix[]={10U,12U,14U};
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,wrongPrefix,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    const uint16_t foreign[]={12U,10U,99U};
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,foreign,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,NULL,0U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    positions.sourceArenaFNV1a=arena+1U;
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    positions.sourceArenaFNV1a=arena;
    records[1].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    records[1].alive=1U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_UNKNOWN));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(!memcmp(resident,&before,sizeof before));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(resident->lifecycle.activeCount==2U&&
        resident->lifecycle.activeOrdinals[0]==2U&&resident->lifecycle.activeOrdinals[1]==4U);
    assert(resident->lifecycle.inactive.count==3U&&
        resident->lifecycle.inactive.sprites[0]==11U&&
        resident->lifecycle.inactive.sprites[1]==13U&&
        resident->lifecycle.inactive.sprites[2]==10U);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,0U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    const EspNativeSubtype10World first=*resident;
    assert(EspNativeSubtype10World_recordCommittedDeath(10U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(!memcmp(resident,&first,sizeof first));
    /* A second committed death keeps the prior dead observation in the old
     * gate, admits a new living member, and records the real hidden fate. */
    const uint16_t nextObserved[]={12U,10U,14U,13U};
    records[4].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,4U,ESP_SUBTYPE10_DEATH_GIB));
    const uint16_t duplicateDead[]={12U,10U,10U,14U,13U};
    assert(EspNativeSubtype10World_recordCommittedDeath(14U,0U,&monsters,
        &positions,&origins,duplicateDead,5U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(!memcmp(resident,&first,sizeof first));
    assert(EspNativeSubtype10World_recordCommittedDeath(14U,0U,&monsters,
        &positions,&origins,nextObserved,4U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(resident->lifecycle.activeCount==2U&&
        resident->lifecycle.activeOrdinals[0]==2U&&resident->lifecycle.activeOrdinals[1]==3U);
    assert(resident->lifecycle.inactive.sprites[0]==11U&&
        resident->lifecycle.inactive.sprites[1]==10U&&resident->lifecycle.inactive.sprites[2]==14U);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,4U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,4U)==ESP_NATIVE_DROP_ONCE_AVAILABLE);
    assert(EspNativeSubtype10Reservations_valid(&resident->reservations,
        &resident->lifecycle,&monsters,&positions,&origins));
    /* Death of an unobserved, still-inactive member retains its ordinal. */
    records[1].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(11U,100U,&monsters,
        &positions,&origins,nextObserved,4U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(resident->lifecycle.inactive.sprites[0]==11U);
    assert(EspNativeSubtype10Reservations_valid(&resident->reservations,
        &resident->lifecycle,&monsters,&positions,&origins));
    assert(EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
    const EspNativeSubtype10World old=*EspNativeSubtype10World_view(arena);
    assert(EspNativeSubtype10World_recordCommittedDeath(11U,255U,&monsters,
        &positions,&origins,nextObserved,4U)==ESP_MONSTER_DEATH_HISTORY_UNKNOWN);
    assert(!memcmp(&old,EspNativeSubtype10World_view(arena),sizeof old));
    assert(EspNativeSubtype10World_retire(arena));
    puts("[MONSTERHISTORY-HOST] PASS direct=3 duplicate/prefix/foreign/position/origin/other-death=closed unknown=unchanged");
}

static void exerciseCommittedDeathBatch(void){
    enum { count=5 };
    const uint32_t arena=321U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(i+10);
        records[i].alive=1U;records[i].defTile=(uint16_t)i;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
    }
    records[0].subtype=8U; /* existing combat blast root */
    const uint16_t initial[]={10U,12U};
    const uint16_t observed[]={10U,12U,14U,13U};
    assert(EspNativeSubtype10World_beginFreshMap(arena,count,&monsters,
        &positions,&origins,initial,2U));
    const EspNativeSubtype10World* resident=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World before=*resident;
    const EspNativeMonsterDeathHistoryEvent batch[]={{0U,255U},{4U,0U},{2U,100U}};
    const EspNativeMonsterDeathHistoryEvent duplicate[]={{0U,255U},{4U,0U},{0U,0U}};
    const EspNativeMonsterDeathHistoryEvent foreign[]={{0U,255U},{4U,0U},{5U,100U}};
    records[0].alive=records[2].alive=records[4].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,0U,ESP_SUBTYPE10_DEATH_SPECIAL));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,2U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,4U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeaths(duplicate,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(EspNativeSubtype10World_recordCommittedDeaths(foreign,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,2U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,3U,&monsters,
        &positions,&origins,observed+1,3U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(EspNativeSubtype10DeathOrigin_write(&origins,4U,ESP_SUBTYPE10_DEATH_SPECIAL));
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(!memcmp(resident,&before,sizeof before));
    assert(EspNativeSubtype10DeathOrigin_write(&origins,4U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    assert(resident->lifecycle.activeCount==1U&&resident->lifecycle.activeOrdinals[0]==3U);
    const uint16_t expected[]={11U,10U,14U,12U};
    assert(resident->lifecycle.inactive.count==4U&&
        !memcmp(resident->lifecycle.inactive.sprites,expected,sizeof expected));
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,0U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,2U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,4U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,0U)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,4U)==ESP_NATIVE_DROP_ONCE_AVAILABLE);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,2U)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(EspNativeSubtype10Reservations_valid(&resident->reservations,
        &resident->lifecycle,&monsters,&positions,&origins));
    const EspNativeSubtype10World after=*resident;
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
    assert(!memcmp(resident,&after,sizeof after));
    assert(EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
    const EspNativeSubtype10World old=*EspNativeSubtype10World_view(arena);
    assert(EspNativeSubtype10World_recordCommittedDeaths(batch,3U,&monsters,
        &positions,&origins,observed,4U)==ESP_MONSTER_DEATH_HISTORY_UNKNOWN);
    assert(!memcmp(&old,EspNativeSubtype10World_view(arena),sizeof old));
    assert(EspNativeSubtype10World_retire(arena));
    puts("[MONSTERHISTORY-HOST] PASS batch=3 order=exact special-root=hidden invalid/replay=atomic unknown=unchanged");
}

static void exerciseObservationReconcile(void){
    enum { count=5 };
    const uint32_t arena=752U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(i+10);
        records[i].alive=1U;records[i].defTile=(uint16_t)i;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
    }
    const uint16_t initial[]={12U};
    const uint16_t observed[]={12U,14U,10U};
    assert(EspNativeSubtype10World_beginFreshMap(arena,count,&monsters,
        &positions,&origins,initial,1U));
    const EspNativeSubtype10World* resident=EspNativeSubtype10World_view(arena);
    const EspNativeSubtype10World before=*resident;
    const uint16_t duplicate[]={12U,14U,14U};
    const uint16_t wrongPrefix[]={14U,12U,10U};
    const uint16_t foreign[]={12U,14U,99U};
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        duplicate,3U)==ESP_SUBTYPE10_LIVING_INVALID);
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        wrongPrefix,3U)==ESP_SUBTYPE10_LIVING_INVALID);
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        foreign,3U)==ESP_SUBTYPE10_LIVING_INVALID);
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        NULL,0U)==ESP_SUBTYPE10_LIVING_INVALID);
    records[1].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        observed,3U)==ESP_SUBTYPE10_LIVING_INVALID);
    records[1].alive=1U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_UNKNOWN));
    assert(!memcmp(resident,&before,sizeof before));
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        observed,3U)==ESP_SUBTYPE10_LIVING_COMMITTED);
    assert(resident->lifecycle.activeCount==3U&&resident->lifecycle.activeOrdinals[0]==2U&&
        resident->lifecycle.activeOrdinals[1]==4U&&resident->lifecycle.activeOrdinals[2]==0U);
    assert(resident->lifecycle.inactive.count==2U&&resident->lifecycle.inactive.sprites[0]==11U&&
        resident->lifecycle.inactive.sprites[1]==13U);
    assert(!memcmp(&resident->lifecycle.drops,&before.lifecycle.drops,sizeof before.lifecycle.drops));
    assert(!memcmp(&resident->reservations,&before.reservations,sizeof before.reservations));
    const EspNativeSubtype10World after=*resident;
    EspNativeMonsterTurnRoster receipt={0}, empty={0};
    assert(!EspNativeSubtype10World_captureTurnRoster(&monsters,&positions,&origins,
        wrongPrefix,3U,&receipt)&&!memcmp(&receipt,&empty,sizeof receipt));
    assert(!EspNativeSubtype10World_captureTurnRoster(&monsters,&positions,&origins,
        duplicate,3U,&receipt)&&!memcmp(&receipt,&empty,sizeof receipt));
    assert(EspNativeSubtype10World_captureTurnRoster(&monsters,&positions,&origins,
        observed,3U,&receipt)&&receipt.source==ESP_NATIVE_MONSTER_TURN_ROSTER_WORLD);
    assert(receipt.count==3U&&receipt.liveCount==3U&&receipt.eligible[0]==7U);
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        observed,3U)==ESP_SUBTYPE10_LIVING_UNCHANGED);
    assert(!memcmp(resident,&after,sizeof after));
    /* After real death publication, its old visibility entry is retained
     * by the gate but must not be reactivated during a later append. */
    records[4].alive=0U;
    assert(EspNativeSubtype10DeathOrigin_write(&origins,4U,ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeSubtype10World_recordCommittedDeath(14U,255U,&monsters,
        &positions,&origins,observed,3U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    const uint16_t more[]={12U,14U,10U,13U};
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        more,4U)==ESP_SUBTYPE10_LIVING_COMMITTED);
    assert(resident->lifecycle.activeCount==3U&&resident->lifecycle.activeOrdinals[2]==3U);
    assert(EspNativeSubtype10World_captureTurnRoster(&monsters,&positions,&origins,
        more,4U,&receipt)&&receipt.count==4U&&receipt.liveCount==3U);
    uint16_t sprite=0U;int eligible=-1;
    assert(EspNativeMonsterTurnRoster_get(&receipt,arena,1U,&sprite,&eligible)&&sprite==14U&&!eligible);
    assert(EspNativeMonsterTurnRoster_get(&receipt,arena,3U,&sprite,&eligible)&&sprite==13U&&eligible);
    assert(!EspNativeMonsterTurnRoster_get(&receipt,arena+1U,3U,&sprite,&eligible));
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,4U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,4U)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(EspNativeSubtype10World_retire(arena));
    assert(EspNativeSubtype10World_beginLegacyLoad(arena,count,&monsters,&positions));
    const EspNativeSubtype10World old=*EspNativeSubtype10World_view(arena);
    assert(EspNativeSubtype10World_reconcileObserved(&monsters,&positions,&origins,
        more,4U)==ESP_SUBTYPE10_LIVING_INVALID);
    const EspNativeMonsterTurnRoster last=receipt;
    assert(!EspNativeSubtype10World_captureTurnRoster(&monsters,&positions,&origins,
        more,4U,&receipt)&&!memcmp(&receipt,&last,sizeof last));
    assert(!memcmp(&old,EspNativeSubtype10World_view(arena),sizeof old));
    assert(EspNativeSubtype10World_retire(arena));
    puts("[MONSTERHISTORY-HOST] PASS activation-reconcile append=2 duplicate/prefix/foreign/other-death=closed replay=unchanged legacy=unknown");
}

/* Exercise the published world owner, not a detached lifecycle candidate. */
static void exerciseCommittedCorpsePile(int batchMode){
    enum { count=5 };
    const uint32_t arena=841U;
    EspNativeGameplayMonsterRecord records[count]={0};
    EspNativeGameplayMonsterPositionRecord position[count]={0};
    EspNativeGameplayMonsterView monsters={0};
    EspNativeGameplayMonsterPositionView positions={0};
    EspNativeSubtype10DeathOrigins origins={0};
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=arena;
    monsters.count=positions.count=count;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)(10U+i);
        records[i].defTile=(uint16_t)i;records[i].alive=1U;
        position[i].tileIndex=0U;position[i].worldX=position[i].worldY=32U;
    }
    const uint16_t active[]={11U,12U,13U,14U};
    const EspNativeMonsterDeathHistoryEvent deaths[]={{1U,255U},{2U,255U},{3U,255U},{4U,255U}};
    assert(EspNativeSubtype10World_beginFreshMap(arena,count,&monsters,&positions,
        &origins,active,4U));
    const EspNativeSubtype10World* resident=EspNativeSubtype10World_view(arena);
    if(batchMode){
        for(unsigned i=1;i<count;++i){
            records[i].alive=0U;
            assert(EspNativeSubtype10DeathOrigin_write(&origins,i,ESP_SUBTYPE10_DEATH_NORMAL));
        }
        const EspNativeSubtype10World before=*resident;
        position[3].spriteIndex=99U;
        assert(EspNativeSubtype10World_recordCommittedDeaths(deaths,4U,&monsters,&positions,
            &origins,active,4U)==ESP_MONSTER_DEATH_HISTORY_INVALID);
        assert(!memcmp(&before,resident,sizeof before));
        position[3].spriteIndex=13U;
        assert(EspNativeSubtype10World_recordCommittedDeaths(deaths,4U,&monsters,&positions,
            &origins,active,4U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    }else{
        for(unsigned i=1;i<count;++i){
            records[i].alive=0U;
            assert(EspNativeSubtype10DeathOrigin_write(&origins,i,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(EspNativeSubtype10World_recordCommittedDeath((uint16_t)(10U+i),255U,
                &monsters,&positions,&origins,active,4U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
        }
    }
    assert(resident->lifecycle.inactive.count==count&&!resident->lifecycle.activeCount);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,0U)==ESP_NATIVE_MONSTER_FATE_LIVE);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,1U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,2U)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,3U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeMonsterLifecycle_raw(&resident->lifecycle,4U)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    for(unsigned i=1;i<count;++i){
        assert(EspNativeMonsterDropOnce_raw(&resident->lifecycle.drops,i)==ESP_NATIVE_DROP_ONCE_SPENT);
        assert(EspNativeSubtype10DeathOrigin_read(&origins,i)==ESP_SUBTYPE10_DEATH_NORMAL);
    }
    assert(EspNativeSubtype10Reservations_valid(&resident->reservations,&resident->lifecycle,
        &monsters,&positions,&origins));
    /* Save/load exact native history with four dead observations, two
     * eligible corpses, spent drops and hidden fates. */
    const EspNativeSubtype10World checkpoint=*resident;
    const EspNativeSubtype10DeathOrigins savedOrigins=origins;
    assert(EspNativeSubtype10World_checkpointValid(&checkpoint,&monsters,&positions,&savedOrigins,active,4U));
    assert(EspNativeSubtype10World_retire(arena));
    EspNativeSubtype10World bad=checkpoint;
    bad.lifecycle.drops.arena++;
    assert(!EspNativeSubtype10World_beginCheckpoint(&bad,&monsters,&positions,&savedOrigins,active,4U));
    EspNativeSubtype10DeathOrigins corrupt=savedOrigins;
    assert(EspNativeSubtype10DeathOrigin_write(&corrupt,3U,ESP_SUBTYPE10_DEATH_GIB));
    assert(!EspNativeSubtype10World_beginCheckpoint(&checkpoint,&monsters,&positions,&corrupt,active,4U));
    assert(!EspNativeSubtype10World_view(arena));
    assert(EspNativeSubtype10World_beginCheckpoint(&checkpoint,&monsters,&positions,&savedOrigins,active,4U));
    assert(!memcmp(EspNativeSubtype10World_view(arena),&checkpoint,sizeof checkpoint));
    printf("[MONSTERHISTORY-HOST] PASS checkpoint corpse+hidden+drop exact invalid=closed\n");
    assert(EspNativeSubtype10World_retire(arena));
    printf("[MONSTERHISTORY-HOST] PASS corpse-pile mode=%s hidden=2 eligible=2\n",batchMode?"batch":"direct");
}

int main(void){
    exerciseCommittedCorpsePile(0);exerciseCommittedCorpsePile(1);
    exerciseObservationReconcile();
    exerciseCommittedDeath();
    exerciseCommittedDeathBatch();
    exerciseDeferredPlacement();
    exerciseMixedDeathJournal();
    exerciseSubtype7Radial();
    exerciseSubtype7Journal();
    exercise(0U);exercise(1U);exercise(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    exerciseLegacyBoundary(0U);exerciseLegacyBoundary(1U);
    exerciseLegacyBoundary(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    exerciseFreshPrefix(0U);exerciseFreshPrefix(1U);
    exerciseFreshPrefix(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    exerciseLivingTransition();
    exerciseActivationBatch(0U);exerciseActivationBatch(1U);
    exerciseActivationBatch(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
    return 0;
}
