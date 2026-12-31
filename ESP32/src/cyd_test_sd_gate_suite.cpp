#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <atomic>
#include <cstdlib>
#include "cyd_test_runner.h"
#include "esp_sd_audio_gate.h"

namespace {
std::atomic<unsigned> stage{0U};
std::atomic<bool> stop{false};
TaskHandle_t task=nullptr;
bool ownsGate=false;
void worker(void*) {
    bool ok=xPortGetCoreID()==0;
    {EspSdAudioGate::Guard g(0U);ok=ok&&!g;}
    if(ok){
        EspSdAudioGate::requestRefill(true);
        stage.store(1U,std::memory_order_release);
        const uint32_t start=millis();
        while(!stop.load()&&millis()-start<500U){
            EspSdAudioGate::Guard g(5U);
            if(g){
                EspSdAudioGate::requestRefill(false);
                stage.store(2U,std::memory_order_release);
                break;
            }
        }
        while(stage.load()==2U&&!stop.load())vTaskDelay(1);
        if(stage.load()==3U&&!stop.load()){
            EspSdAudioGate::Guard g(0U);
            ok=!g; // inner MainGuard ended, outer must still own mutex
            EspSdAudioGate::setReserveCapacity(8U);
            EspSdAudioGate::publishReserve(0U,true);
            stage.store(ok?4U:9U,std::memory_order_release);
        } else stage.store(9U,std::memory_order_release);
    }else stage.store(9U,std::memory_order_release);
    while(stage.load()==4U&&!stop.load())vTaskDelay(1);
    if(stage.load()==5U&&!stop.load()){
        const uint32_t start=millis();
        while(!stop.load()&&millis()-start<500U){
            EspSdAudioGate::Guard g(5U);
            if(g){
                stage.store(6U,std::memory_order_release);
                EspSdAudioGate::publishReserve(7U,true);
                break;
            }
        }
    }
    EspSdAudioGate::requestRefill(false);
    vTaskSuspend(nullptr);abort();
}
bool waitStage(unsigned expected) {
    const uint32_t start=millis();
    while(stage.load()!=expected&&stage.load()!=9U&&millis()-start<600U)vTaskDelay(1);
    return stage.load()==expected;
}
bool join(){
    stop.store(true);
    if(task){
        const uint32_t start=millis();
        while(eTaskGetState(task)!=eSuspended&&millis()-start<800U)vTaskDelay(1);
        if(eTaskGetState(task)!=eSuspended)abort();
        vTaskDelete(task);task=nullptr;
    }
    if(ownsGate){EspSdAudioGate::stop();ownsGate=false;}
    return !task&&!EspSdAudioGate::active()&&!EspSdAudioGate::mainDepth()&&!EspSdAudioGate::needsRefill()&&!EspSdAudioGate::reserveStatus()&&EspSdAudioGate::reserveTarget()==4U;
}
CydTestResult setup(void*,uint8_t id){
    if(id!=1U||task||ownsGate||EspSdAudioGate::active()||EspSdAudioGate::mainDepth()||xPortGetCoreID()!=1)return CYD_TEST_FAIL;
    stage.store(0U);stop.store(false);
    ownsGate=EspSdAudioGate::start();
    return ownsGate?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void*,uint8_t){
    bool blocked=false,granted=false,outerHeld=false,depthRestored=false,prefill=false;
    {
        EspSdAudioGate::MainGuard outer;
        {
            EspSdAudioGate::MainGuard inner;
            if(EspSdAudioGate::mainDepth()!=2U||
                xTaskCreatePinnedToCore(worker,"sd_gate_tnr",2048U,nullptr,2,&task,0)!=pdPASS)return CYD_TEST_FAIL;
            blocked=waitStage(1U)&&EspSdAudioGate::needsRefill();
            if(blocked)inner.checkpoint();
            granted=stage.load()==2U&&EspSdAudioGate::mainDepth()==2U;
        }
        if(granted&&EspSdAudioGate::mainDepth()==1U){
            stage.store(3U);
            outerHeld=waitStage(4U);
            if(outerHeld&&EspSdAudioGate::reserveStatus()==1U){
                stage.store(5U);
                outer.prepareWrite();
                prefill=stage.load()==6U&&EspSdAudioGate::reserveStatus()==8U&&EspSdAudioGate::reserveTarget()==8U&&EspSdAudioGate::mainDepth()==1U;
                outer.finishWrite("tnr-prefill");
            }
        }
    }
    depthRestored=EspSdAudioGate::mainDepth()==0U;
    const bool clean=join();
    if(!(blocked&&granted&&outerHeld&&depthRestored&&prefill&&clean))return CYD_TEST_FAIL;
    Serial.println(CYD_TEST_WIRE("[CYDTEST] AUDIO-SD-GATE PASS core=0 blocked=1 granted=1 outerHeld=1 depthRestored=1 joined=1 gateIdle=1 prefill=1", "[CYDTEST] W1 1101 !"));
    return CYD_TEST_PASS;
}
int teardown(void*,uint8_t){return join();}
}
extern const CydTestSuite cydTestAudioSdGateSuite={
    "audio_sd_gate",1U,10000U,setup,step,teardown,"AUDIO SD GATE",CYD_TEST_RUNTIME_ONLY,nullptr
};
#endif
