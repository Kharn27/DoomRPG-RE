#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "cyd_test_runtime_suite.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
namespace CydTestRuntimeSuite {
CydTestRuntimeContext context{};
static_assert(sizeof(context)<=1024,"bounded diagnostic runtime context");
static uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
static uint32_t largest8(){return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
CydTestResult setupCase(void* p,uint8_t id){
    auto& c=*static_cast<CydTestRuntimeContext*>(p);
    c.step=0;
    const bool ok=CydTestFixture_inventory(&c.fixture,id);
    if(!ok){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=inventory\n",id);return CYD_TEST_FAIL;}
    if(!c.pakEntries){
        c.pakEntries=c.fixture.pakEntries;c.pakBytes=c.fixture.pakBytes;c.pakData=c.fixture.pakData;
    }
    if(c.pakEntries!=c.fixture.pakEntries||c.pakBytes!=c.fixture.pakBytes||c.pakData!=c.fixture.pakData){
        Serial.println("[CYDTEST] ASSERT FAIL check=pak_identity");return CYD_TEST_FAIL;
    }
    if(id==1U)Serial.printf(CYD_TEST_WIRE("[CYDTEST] PAK bytes=%lu entries=%lu dataOffset=%lu identity=structural\n", "[CYDTEST] W1 1094 %lu %lu %lu !\n"),
        (unsigned long)c.pakBytes,(unsigned long)c.pakEntries,(unsigned long)c.pakData);
    const auto& i=c.fixture.inventory;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] BSP id=%u path=%s crc=%08lx sourceFNV=%08lx arena=%lu spawn=%u angle=%u\n", "[CYDTEST] W1 1095 %u %s %08lx %08lx %lu %u %u !\n"),
        id,EspMapCatalog_nameForId(id),(unsigned long)i.crc32,(unsigned long)i.fnv1a32,
        (unsigned long)i.plan.persistentBytes,i.spawnIndex,i.spawnDirection);
    return CYD_TEST_PASS;
}
CydTestResult inventoryStep(void*,uint8_t){return CYD_TEST_PASS;}
CydTestResult runtimeStep(void* p,uint8_t id){
    auto& c=*static_cast<CydTestRuntimeContext*>(p);
    if(c.step==0U||c.step==2U){
        const auto* w=CydTestFixture_witness(id);
        if(!w||heap8()<w->arena+32768U||largest8()<w->arena+8192U){
            Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=reserve\n",id);return CYD_TEST_FAIL;
        }
        const bool ok=CydTestFixture_acquire(&c.fixture);
        if(!ok){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=acquire_fingerprint\n",id);return CYD_TEST_FAIL;}
        const int script=CydTestFixture_scriptSource(&c.fixture);
        if(script<0){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=script_source\n",id);return CYD_TEST_FAIL;}
        if(script>0)Serial.printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-SOURCE PASS map=%u replay=%u effects=NONE\n", "[CYDTEST] W1 1096 %u %u !\n"),id,c.step/2U);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] RUNTIME map=%u replay=%u arenaFNV=%08lx heap8=%lu largest8=%lu\n", "[CYDTEST] W1 1097 %u %u %08lx %lu %lu !\n"),
            id,c.step/2U,(unsigned long)EspMapRuntime_view()->arenaFNV1a,
            (unsigned long)heap8(),(unsigned long)largest8());
        ++c.step;return CYD_TEST_AGAIN;
    }
    if(c.step==1U||c.step==3U){
        const bool match=CydTestFixture_matches(&c.fixture);
        const bool released=CydTestFixture_release(&c.fixture);
        if(!match||!released){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=release_fingerprint\n",id);return CYD_TEST_FAIL;}
        return ++c.step==4U?CYD_TEST_PASS:CYD_TEST_AGAIN;
    }
    return CYD_TEST_FAIL;
}
int teardownCase(void* p,uint8_t id){
    auto& c=*static_cast<CydTestRuntimeContext*>(p);
    const bool clean=CydTestFixture_release(&c.fixture);
    Serial.printf("[CYDTEST] OWNER map=%u idle=%u\n",id,clean);
    return clean;
}
}
#endif
