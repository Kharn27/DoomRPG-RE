#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "cyd_test_app.h"
#include "cyd_test_fixture.h"
#include "cyd_test_runner.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "platform_input.h"
#ifndef DOOMRPG_CYD_TEST_SHA
#error "runner must embed actual build SHA"
#endif
namespace {
#if defined(DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION) && DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
constexpr const char* profile="inverted";
#else
constexpr const char* profile="normal";
#endif
struct Context {
    CydTestFixture fixture;
    uint32_t pakBytes,pakData,pakEntries;
    uint32_t heapBefore,heapRun,heapMin,largestMin,stackMin;
    uint8_t step,choice;
};
static_assert(sizeof(Context)<=1024,"bounded diagnostic context");
static_assert(sizeof(CydTestRunner)<=128,"bounded runner state");
Context ctx{};
CydTestRunner runner{};
TFT_eSPI* screen=nullptr;
PlatformInput* touch=nullptr;
bool ready=false, armed=false;
uint32_t releaseSince=0;
uint32_t runId=0;
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
uint32_t largest8(){return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
uint32_t stackFree(){return uxTaskGetStackHighWaterMark(nullptr);}
uint32_t clockMs(){return millis();}
void sample(Context& c){
    uint32_t h=heap8(),l=largest8(),s=stackFree();
    if(h<c.heapMin)c.heapMin=h;
    if(l<c.largestMin)c.largestMin=l;
    if(s<c.stackMin)c.stackMin=s;
}
CydTestResult setupCase(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    c.heapBefore=heap8(); c.step=0;
    const bool ok=CydTestFixture_inventory(&c.fixture,id);
    sample(c);
    if(!ok){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=inventory\n",id);return CYD_TEST_FAIL;}
    if(!c.pakEntries){
        c.pakEntries=c.fixture.pakEntries;c.pakBytes=c.fixture.pakBytes;c.pakData=c.fixture.pakData;
        Serial.printf("[CYDTEST] PAK bytes=%lu entries=%lu dataOffset=%lu identity=structural\n",
            (unsigned long)c.pakBytes,(unsigned long)c.pakEntries,(unsigned long)c.pakData);
    }
    if(c.pakEntries!=c.fixture.pakEntries||c.pakBytes!=c.fixture.pakBytes||c.pakData!=c.fixture.pakData){
        Serial.println("[CYDTEST] ASSERT FAIL check=pak_identity");return CYD_TEST_FAIL;
    }
    const auto& i=c.fixture.inventory;
    Serial.printf("[CYDTEST] BSP id=%u path=%s crc=%08lx sourceFNV=%08lx arena=%lu spawn=%u angle=%u\n",
        id,EspMapCatalog_nameForId(id),(unsigned long)i.crc32,(unsigned long)i.fnv1a32,
        (unsigned long)i.plan.persistentBytes,i.spawnIndex,i.spawnDirection);
    return CYD_TEST_PASS;
}
CydTestResult inventoryStep(void*,uint8_t){return CYD_TEST_PASS;}
CydTestResult runtimeStep(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(c.step==0U||c.step==2U){
        const auto* w=CydTestFixture_witness(id);
        if(!w||heap8()<w->arena+32768U||largest8()<w->arena+8192U){
            Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=reserve\n",id);return CYD_TEST_FAIL;
        }
        const bool ok=CydTestFixture_acquire(&c.fixture);
        sample(c);
        if(!ok){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=acquire_fingerprint\n",id);return CYD_TEST_FAIL;}
        const int script=CydTestFixture_scriptSource(&c.fixture);
        if(script<0){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=script_source\n",id);return CYD_TEST_FAIL;}
        if(script>0)Serial.printf("[CYDTEST] SCRIPT-SOURCE PASS map=%u replay=%u effects=NONE\n",id,c.step/2U);
        Serial.printf("[CYDTEST] RUNTIME map=%u replay=%u arenaFNV=%08lx heap8=%lu largest8=%lu\n",
            id,c.step/2U,(unsigned long)EspMapRuntime_view()->arenaFNV1a,
            (unsigned long)heap8(),(unsigned long)largest8());
        ++c.step;return CYD_TEST_AGAIN;
    }
    if(c.step==1U||c.step==3U){
        const bool match=CydTestFixture_matches(&c.fixture);
        const bool released=CydTestFixture_release(&c.fixture);
        sample(c);
        if(!match||!released){Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=release_fingerprint\n",id);return CYD_TEST_FAIL;}
        return ++c.step==4U?CYD_TEST_PASS:CYD_TEST_AGAIN;
    }
    return CYD_TEST_FAIL;
}
int teardownCase(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    const bool clean=CydTestFixture_release(&c.fixture);
    sample(c);
    const uint32_t now=heap8();
    const bool memory=now+512U>=c.heapBefore && now+1024U>=c.heapRun;
    Serial.printf("[CYDTEST] CLEAN map=%u idle=%u heapBefore=%lu heapAfter=%lu memory=%u stackHWM=%lu\n",
        id,clean,(unsigned long)c.heapBefore,(unsigned long)now,memory,(unsigned long)stackFree());
    return clean&&memory;
}
const CydTestSuite suites[]={
    {"bsp_catalog",ESP_MAP_CATALOG_COUNT,30000U,setupCase,inventoryStep,teardownCase},
    {"runtime_replay",ESP_MAP_CATALOG_COUNT,30000U,setupCase,runtimeStep,teardownCase}
};
void report(void*,const char* suite,uint8_t id,CydTestResult result,CydTestReason reason,uint32_t elapsed){
    const char* status=result==CYD_TEST_PASS?"PASS":result==CYD_TEST_SKIP?"SKIP":"FAIL";
    Serial.printf("[CYDTEST] CASE run=%lu suite=%s id=%u result=%s reason=%u ms=%lu\n",
        (unsigned long)runId,suite,id,status,(unsigned)reason,(unsigned long)elapsed);
}
void button(int y,const char* label){
    screen->fillRect(16,y,288,38,0x2108);
    screen->drawRect(16,y,288,38,TFT_CYAN);
    screen->setTextColor(TFT_WHITE,0x2108);screen->setTextSize(2);
    screen->setCursor(26,y+11);screen->print(label);
}
void drawMenu(const char* status){
    screen->fillScreen(TFT_BLACK);screen->setTextSize(2);
    screen->setTextColor(TFT_CYAN,TFT_BLACK);screen->setCursor(12,10);screen->print("UAC TEST CENTER / P1");
    screen->setTextSize(1);screen->setCursor(12,34);screen->print(status);
    if(ready&&!runner.unsafe){
        button(52,"BSP CATALOG (13)");
        button(100,"RUNTIME REPLAY (13)");
        button(148,"FULL P1 (26)");
    } else {
        screen->setTextSize(2);screen->setTextColor(TFT_RED,TFT_BLACK);
        screen->setCursor(12,100);screen->print("PARKED / RESET");
    }
    screen->setTextSize(1);screen->setTextColor(TFT_LIGHTGREY,TFT_BLACK);
    screen->setCursor(12,216);screen->print("Renderer/scripts: not migrated yet");
}
void startRun(uint8_t choice){
    ctx=Context{};
    ctx.choice=choice;ctx.heapRun=heap8();ctx.heapMin=ctx.heapRun;
    ctx.largestMin=largest8();ctx.stackMin=stackFree();
    if(!CydTestRunner_start(&runner,suites,2U,choice,&ctx,clockMs,report)){
        Serial.println("[CYDTEST] RUN FAIL reason=start_rejected");return;
    }
    ++runId;
    screen->fillScreen(TFT_BLACK);screen->setTextSize(2);
    screen->setTextColor(TFT_CYAN,TFT_BLACK);screen->setCursor(12,16);screen->print("UAC TEST RUNNING");
    screen->setCursor(12,52);screen->print("Serial 115200");
    Serial.printf("[CYDTEST] RUN BEGIN run=%lu sha=%s profile=%s mode=runtime-only selection=%u expected=%u\n",
        (unsigned long)runId,DOOMRPG_CYD_TEST_SHA,profile,choice,choice==CYD_TEST_ALL?26U:13U);
}
}
void CydTestApp_begin(TFT_eSPI& display,PlatformInput& input,bool sd,bool video){
    screen=&display;touch=&input;
    ready=sd&&video&&CydTestFixture_idle()&&display.width()==320&&display.height()==240;
    Serial.printf("[CYDTEST] BOOT sha=%s profile=%s ready=%u saves=untouched gameplay=NOT_STARTED\n",
        DOOMRPG_CYD_TEST_SHA,profile,ready);
    if(!ready)Serial.println("[CYDTEST] BOOT FAIL reason=prerequisite");
    if(video)drawMenu(ready?"Select a suite - no save required":"SD/video/owner prerequisite failed");
}
void CydTestApp_service(){
    if(!screen||!touch)return;
    if(runner.running){
        CydTestRunner_tick(&runner);
        if(!runner.running){
            const unsigned expected=ctx.choice==CYD_TEST_ALL?26U:13U;
            const bool pass=runner.passed==expected&&!runner.failed&&!runner.skipped&&!runner.unsafe;
            Serial.printf("[CYDTEST] RUN %s run=%lu pass=%u fail=%u skip=%u expected=%u unsafe=%u heapMin=%lu largestMin=%lu stackMin=%lu\n",
                pass?"PASS":"FAIL",(unsigned long)runId,runner.passed,runner.failed,runner.skipped,
                expected,runner.unsafe,(unsigned long)ctx.heapMin,(unsigned long)ctx.largestMin,(unsigned long)ctx.stackMin);
            if(ctx.choice==CYD_TEST_ALL)Serial.println("[CYDTEST] COVERAGE SKIP renderer scripts gameplay audio save stats transitions perf (not registered P1)");
            char status[64];snprintf(status,sizeof(status),"%s  PASS %u / %u  FAIL %u",pass?"OK":"FAIL",runner.passed,expected,runner.failed);
            drawMenu(status);armed=false;releaseSince=0;
        }
        return;
    }
    if(!ready||runner.unsafe)return;
    const bool down=touch->touched();
    if(!down){
        if(!releaseSince)releaseSince=millis();
        else if(millis()-releaseSince>=50U)armed=true;
        return;
    }
    releaseSince=0;
    if(!armed)return;
    PlatformTouchPoint p{};
    if(!touch->readTouch(p))return;
    armed=false;
    Serial.printf("[CYDTEST] TOUCH x=%d y=%d profile=%s\n",p.x,p.y,profile);
    if(p.x<16||p.x>=304)return;
    if(p.y>=52&&p.y<90)startRun(0U);
    else if(p.y>=100&&p.y<138)startRun(1U);
    else if(p.y>=148&&p.y<186)startRun(CYD_TEST_ALL);
}
#endif
