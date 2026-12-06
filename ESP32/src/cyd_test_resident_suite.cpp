#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <string.h>
#include "cyd_test_resident_suite.h"
#include "cyd_test_fixture.h"
#include "esp_map_catalog.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_map_script_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_entity_def_type_catalog.h"
namespace {
// Map 11/13 have zero events/strings: valid immutable BSPs but outside
// production resident gameplay contract. Keep their P1 tests unchanged.
constexpr uint8_t maps[]={1,2,3,4,5,6,7,8,9,10,12};
struct Context {
    CydTestFixture fixture;
    EspMapResidentSnapshot before;
    bool owns;
};
static Context* contextOwner;
static Context* gc380Context;
static_assert(sizeof(Context)<=1024,"bounded resident diagnostic context");
bool idle(){
    return CydTestFixture_idle()&&EspMapResidentLifecycle_isEmpty()&&
           !EspEntityDefTypeCatalog_isReady();
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(!id||id>sizeof(maps)||c.owns||!idle())return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1];
    if(!CydTestFixture_inventory(&c.fixture,map)||!idle())return CYD_TEST_FAIL;
    const auto* w=CydTestFixture_witness(map);
    if(!w||heap_caps_get_free_size(MALLOC_CAP_8BIT)<w->arena+65536U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<w->arena+8192U)return CYD_TEST_FAIL;
    // The source inventory consumed any one-shot boot adoption. Production
    // resident load owns its own PAK open and all seven native owners.
    c.owns=true;
    const auto status=EspMapResidentLifecycle_loadFromEmpty(
        EspMapCatalog_nameForId(map),&c.fixture.inventory,&c.before);
    const auto& i=c.fixture.inventory;
    if(status!=ESP_MAP_RESIDENT_OK||!EspMapResidentLifecycle_isReady()||
       !EspEntityDefTypeCatalog_isReady()||!CydTestFixture_matchesRuntime(&c.fixture)||
       c.before.nodeCount!=i.nodes||c.before.lineCount!=i.lines||
       c.before.spriteCount!=i.mapSprites||c.before.eventCount!=i.events||
       c.before.byteCodeCount!=i.byteCodes||c.before.stringCount!=i.strings||
       c.before.runtimeArenaBytes!=w->arena||c.before.runtimeFNV1a!=w->fnv){
        Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=resident_acquire status=%u\n",map,(unsigned)status);
        return CYD_TEST_FAIL;
    }
    Serial.printf("[CYDTEST] RESIDENT map=%u arenaFNV=%08lx payload=%lu entities=%lu enemies=%lu scriptBytes=%lu session=NOT_STARTED\n",
        map,(unsigned long)c.before.runtimeFNV1a,(unsigned long)c.before.totalPayloadBytes,
        (unsigned long)c.before.entityCount,(unsigned long)c.before.enemyCount,
        (unsigned long)c.before.scriptStateBytes);
    return CYD_TEST_PASS;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    EspMapScriptStateSnapshot original{},work{};
    EspMapResidentSnapshot after{};
    uint8_t state=0,removed=0,actual=0;
    const uint8_t map=maps[id-1];
    // Actual packed script owner: one event nibble and one remove bit.
    // No script execution/dispatch. Prove negative restore is atomic and
    // exact rollback against the entire bounded snapshot, including tail.
    if(!c.owns||!EspMapScriptState_snapshot(&original)||
       !EspMapScriptState_getEventState(0,&state)||
       !EspMapScriptState_isCommandRemoved(0,&removed)||
       !EspMapScriptState_setEventState(0,(state+1U)&15U)||
       !EspMapScriptState_setCommandRemoved(0,!removed)||
       !EspMapScriptState_getEventState(0,&actual)||actual!=((state+1U)&15U)||
       !EspMapScriptState_isCommandRemoved(0,&actual)||actual!=!removed||
       !EspMapScriptState_snapshot(&work)||!memcmp(&original,&work,sizeof(work))){
        Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=resident_mutation\n",map);
        return CYD_TEST_FAIL;
    }
    // Invalid source identity must be rejected before writes.
    const uint32_t mutated=EspMapScriptState_fingerprint();
    work.sourceArenaFNV1a^=1U;
    if(EspMapScriptState_restore(&work)||EspMapScriptState_fingerprint()!=mutated||
       !EspMapScriptState_restore(&original)||!EspMapScriptState_snapshot(&work)||
       memcmp(&original,&work,sizeof(work))||
       !EspMapResidentLifecycle_capture(&after)||memcmp(&c.before,&after,sizeof(after))||
       !CydTestFixture_matchesRuntime(&c.fixture)){
        Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=resident_rollback\n",map);
        return CYD_TEST_FAIL;
    }
    Serial.printf("[CYDTEST] RESIDENT-ROLLBACK PASS map=%u exactScript=1 snapshot=1 rejectedForeign=1 effects=NONE\n",map);
    return CYD_TEST_PASS;
}
/* Two actual PAK-backed resident owner cases, no SD SAVE or user slot IO. */
CydTestResult gc380Setup(void* p,uint8_t id){
    if(id<1U||id>2U)return CYD_TEST_FAIL;
    return setup(p,id+4U);
}
CydTestResult gc380Step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    const auto* v=EspMapSpriteTopology_view();
    EspMapSpriteTopologyMonsterSnapshot original{}, work{};
    const unsigned expected=id==1U?101U:140U;
    if(!c.owns||!v||v->enemyCount!=(id==1U?37U:85U)||
       v->destructibleCount!=(id==1U?54U:48U)||v->humanCount!=(id==1U?10U:7U)||
       !EspMapSpriteTopology_snapshotMonsters(&original)||
       original.count!=expected||original.recordBytes!=5U)return CYD_TEST_FAIL;
    const uint32_t before=v->stateFNV1a;
    EspMapSpriteTopologyRelink relink{};
    EspMapSpriteTopologyMonsterRecord record{};
    bool changed=false;
    for(unsigned i=0;i<original.count&&!changed;++i){
        if(!EspMapSpriteTopology_monsterSnapshotRecordAt(&original,i,&record))return CYD_TEST_FAIL;
        if(!(record.linkState&ESP_MAP_SPRITE_TOPOLOGY_LINKED))continue;
        const uint16_t tile=(uint16_t)((record.linkState+1U)&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
        changed=EspMapSpriteTopology_prepareRelink(record.spriteIndex,tile,&relink)&&
                EspMapSpriteTopology_commitPreparedRelink(&relink);
    }
    if(!changed||v->stateFNV1a==before)return CYD_TEST_FAIL;
    const uint32_t dirty=v->stateFNV1a;
    work=original;
    ((uint8_t*)work.records)[799]^=1U;
    if(EspMapSpriteTopology_restoreMonsterSnapshot(&work)||v->stateFNV1a!=dirty||
       !EspMapSpriteTopology_restoreMonsterSnapshot(&original)||
       !EspMapSpriteTopology_snapshotMonsters(&work)||
       memcmp(&original,&work,sizeof(work))||v->stateFNV1a!=before||
       !CydTestFixture_matchesRuntime(&c.fixture))return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] GC380 PASS map=%u tracked=%u codec=bitmap5 section=816 fnv=%08lx exact=1 dirtyRelink=1 corruptRejected=1 storage=NONE\n",
        id+4U,expected,(unsigned long)original.stateFNV1a);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(c.owns){
        EspMapResidentLifecycle_resetAll();
        if(EspMapResidentLifecycle_isEmpty()){
            EspEntityDefTypeCatalog_cydTestRelease();
            c.owns=false;
        }
    }
    const bool clean=!c.owns&&idle();
    Serial.printf("[CYDTEST] RESIDENT-OWNER map=%u idle=%u\n",maps[id-1],clean);
    return clean;
}
int gc380Teardown(void* p,uint8_t id){return teardown(p,id+4U);}
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, Context, contextOwner, setup, step, teardown)
CYD_TEST_LAZY_CALLBACKS(gc380Lazy, Context, gc380Context, gc380Setup, gc380Step, gc380Teardown)
extern const CydTestSuite cydTestGc380Suite={
    "save_topology",2U,30000U,gc380Lazy_setup,gc380Lazy_step,gc380Lazy_teardown,
    "SAVE TOPOLOGY",CYD_TEST_RUNTIME_ONLY,NULL
};
const CydTestSuite cydTestResidentSuite={
    "resident_rollback",sizeof(maps),30000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,
    "RESIDENT ROLLBACK",CYD_TEST_RUNTIME_ONLY,NULL
};
#endif
