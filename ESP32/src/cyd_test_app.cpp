#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "cyd_test_app.h"
#include "cyd_test_fixture.h"
#include "cyd_test_runner.h"
#include "cyd_test_registry.h"
#include "cyd_test_live.h"
#include "cyd_test_lcd.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "platform_input.h"
extern "C" int EspNativeGameplaySave_cydTestSlot(uint8_t,int*);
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
    uint32_t heapBefore,heapRun,heapMin,largestMin,stackMin;
    uint8_t choice;
    uint16_t expected;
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
uint8_t page=0;
constexpr uint8_t perPage=2;
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
uint32_t largest8(){return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
uint32_t stackFree(){return uxTaskGetStackHighWaterMark(nullptr);}
uint32_t clockMs(){return millis();}
// Explicit diagnostic storage initialization, before case/run baselines.
// The first-use cost is independently bounded and two warm repetitions
// must return exactly the same heap. Never relax the shared case guards.
bool primeSaveTransport(){
    for(unsigned pass=1;pass<=3;++pass){
        const uint32_t before=heap8(), largestBefore=largest8();
        int clean=0;
        const bool marker=EspNativeGameplaySave_cydTestSlot(10U,&clean)!=0;
        const uint32_t after=heap8(), largestAfter=largest8();
        const bool idle=CydTestLive_idle();
        const bool memory=pass==1 ? (after<=before && before-after<=644U)
                                  : after==before;
        const bool ok=marker&&clean&&idle&&memory;
        Serial.printf("[CYDTEST] GC380-PRIME %s pass=%u before=%lu after=%lu largestBefore=%lu largestAfter=%lu marker=%u clean=%u idle=%u exact=%u userIO=0\n",
            ok?"PASS":"FAIL",pass,(unsigned long)before,(unsigned long)after,
            (unsigned long)largestBefore,(unsigned long)largestAfter,
            (unsigned)marker,(unsigned)clean,(unsigned)idle,(unsigned)(after==before));
        if(!ok)return false;
    }
    return true;
}
void sample(Context& c){
    uint32_t h=heap8(),l=largest8(),s=stackFree();
    if(h<c.heapMin)c.heapMin=h;
    if(l<c.largestMin)c.largestMin=l;
    if(s<c.stackMin)c.stackMin=s;
}
void beforeCase(void* p,const CydTestSuite* suite,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    CydTestLcd_reset(); // previous case/menu may have overwritten physical GRAM
    c.heapBefore=heap8();
    sample(c);
    Serial.printf("[CYDTEST] CASE BEGIN run=%lu suite=%s id=%u mode=%s heapBefore=%lu\n",
        (unsigned long)runId,suite->name,id,CydTestRunner_modeName(suite->mode),(unsigned long)c.heapBefore);
}
int afterCase(void* p,const CydTestSuite* suite,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    sample(c);
    const uint32_t now=heap8();
    const bool memory=now+512U>=c.heapBefore && now+1024U>=c.heapRun;
    const bool idle=CydTestLive_idle();
    Serial.printf("[CYDTEST] CLEAN suite=%s id=%u heapBefore=%lu heapAfter=%lu memory=%u stackHWM=%lu\n",
        suite->name,id,(unsigned long)c.heapBefore,(unsigned long)now,memory,(unsigned long)stackFree());
    if(!idle)Serial.println("[CYDTEST] ASSERT FAIL check=global_world_idle");
    return memory&&idle;
}
const CydTestHooks hooks={beforeCase,afterCase};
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
    CydTestLcd_reset(); // independent diagnostic TFT owner
    screen->fillScreen(TFT_BLACK);screen->setTextSize(2);
    screen->setTextColor(TFT_CYAN,TFT_BLACK);screen->setCursor(12,10);screen->print("UAC TEST CENTER / P6");
    screen->setTextSize(1);screen->setCursor(12,34);screen->print(status);
    if(ready&&!runner.unsafe){
        for(unsigned i=0;i<perPage;++i){
            const unsigned index=page*perPage+i;
            if(index>=cydTestSuiteCount)break;
            char label[32];snprintf(label,sizeof(label),"%s (%u)",cydTestSuites[index].label,cydTestSuites[index].cases);
            button(52+48*i,label);
        }
        char label[32];snprintf(label,sizeof(label),"FULL REGRESSION (%u)",
            CydTestRunner_expected(cydTestSuites,cydTestSuiteCount,CYD_TEST_ALL));
        button(148,label);
        if(cydTestSuiteCount>perPage){
            screen->setTextSize(2);screen->setTextColor(TFT_CYAN,TFT_BLACK);
            if(page){screen->setCursor(16,202);screen->print("PREV");}
            if((page+1U)*perPage<cydTestSuiteCount){screen->setCursor(256,202);screen->print("NEXT");}
        }
    } else {
        screen->setTextSize(2);screen->setTextColor(TFT_RED,TFT_BLACK);
        screen->setCursor(12,100);screen->print("PARKED / RESET");
    }

}
void startRun(uint8_t choice){
    ctx=Context{};
    ctx.choice=choice;ctx.heapRun=heap8();ctx.heapMin=ctx.heapRun;
    ctx.largestMin=largest8();ctx.stackMin=stackFree();
    ctx.expected=CydTestRunner_expected(cydTestSuites,cydTestSuiteCount,choice);
    if(!CydTestRunner_start(&runner,cydTestSuites,cydTestSuiteCount,choice,&ctx,clockMs,report,&hooks)){
        Serial.println("[CYDTEST] RUN FAIL reason=start_rejected");return;
    }
    ++runId;
    screen->fillScreen(TFT_BLACK);screen->setTextSize(2);
    screen->setTextColor(TFT_CYAN,TFT_BLACK);screen->setCursor(12,16);screen->print("UAC TEST RUNNING");
    screen->setCursor(12,52);screen->print("Serial 115200");
    const unsigned first=choice==CYD_TEST_ALL?0U:choice;
    const unsigned end=choice==CYD_TEST_ALL?cydTestSuiteCount:choice+1U;
    const char* mode=CydTestRunner_modeName(cydTestSuites[first].mode);
    for(unsigned i=first;i<end;++i)if(cydTestSuites[i].mode!=cydTestSuites[first].mode)mode="mixed";
    Serial.printf("[CYDTEST] RUN BEGIN run=%lu sha=%s profile=%s mode=%s selection=%u expected=%u schema=2\n",
        (unsigned long)runId,DOOMRPG_CYD_TEST_SHA,profile,mode,choice,ctx.expected);
}
}
void CydTestApp_begin(TFT_eSPI& display,PlatformInput& input,bool sd,bool video){
    screen=&display;touch=&input;
    ready=sd&&video&&CydTestFixture_idle()&&display.width()==320&&display.height()==240&&
        CydTestRunner_expected(cydTestSuites,cydTestSuiteCount,CYD_TEST_ALL)!=0&&CydTestLive_boot()&&primeSaveTransport();
    Serial.printf("[CYDTEST] BOOT sha=%s profile=%s ready=%u saves=untouched gameplay=NOT_STARTED\n",
        DOOMRPG_CYD_TEST_SHA,profile,ready);
    if(!ready)Serial.println("[CYDTEST] BOOT FAIL reason=prerequisite");
    if(ready)for(unsigned i=0;i<cydTestSuiteCount;++i){
        const auto& s=cydTestSuites[i];
        Serial.printf("[CYDTEST] REGISTRY index=%u suite=%s cases=%u mode=%s timeoutMs=%lu\n",
            i,s.name,s.cases,CydTestRunner_modeName(s.mode),(unsigned long)s.timeoutMs);
    }
    if(video)drawMenu(ready?"Select a suite - no save required":"SD/video/owner prerequisite failed");
}
void CydTestApp_service(){
    if(!screen||!touch)return;
    if(runner.running){
        CydTestRunner_tick(&runner);
        sample(ctx);
        if(!runner.running){
            const unsigned expected=ctx.expected;
            const bool pass=runner.passed==expected&&!runner.failed&&!runner.skipped&&!runner.unsafe;
            Serial.printf("[CYDTEST] RUN %s run=%lu pass=%u fail=%u skip=%u expected=%u unsafe=%u heapMin=%lu largestMin=%lu stackMin=%lu\n",
                pass?"PASS":"FAIL",(unsigned long)runId,runner.passed,runner.failed,runner.skipped,
                expected,runner.unsafe,(unsigned long)ctx.heapMin,(unsigned long)ctx.largestMin,(unsigned long)ctx.stackMin);
            if(ctx.choice==CYD_TEST_ALL)Serial.println("[CYDTEST] COVERAGE scope=registered-only");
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
    if(p.y>=52&&p.y<90)startRun(page*perPage);
    else if(p.y>=100&&p.y<138&&page*perPage+1U<cydTestSuiteCount)startRun(page*perPage+1U);
    else if(p.y>=148&&p.y<186)startRun(CYD_TEST_ALL);
    else if(p.y>=198&&p.y<228){
        if(p.x<100&&page){--page;drawMenu("Select a suite");}
        else if(p.x>=232&&(page+1U)*perPage<cydTestSuiteCount){++page;drawMenu("Select a suite");}
    }
}
#endif
