#ifndef DOOMRPG_ESP_SD_AUDIO_GATE_H
#define DOOMRPG_ESP_SD_AUDIO_GATE_H
// One shared SD transaction boundary. Core1 creates/destroys only outside
// worker lifetime. Never hold across LCD, PAK flash reads or worker join.
#if defined(ARDUINO_ARCH_ESP32)
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>
#include <cstdlib>
#include <atomic>
#include <esp_timer.h>
#include <cstdio>
namespace EspSdAudioGate {
inline SemaphoreHandle_t& handle(){static SemaphoreHandle_t value=nullptr;return value;}
inline unsigned& mainDepth(){static unsigned value=0;return value;}
inline std::atomic<bool>& refillRequested(){static std::atomic<bool> value{false};return value;}
inline void requestRefill(bool needed){refillRequested().store(needed,std::memory_order_release);}
inline bool needsRefill(){return refillRequested().load(std::memory_order_acquire);}
// 0 = no reserve owner; otherwise actual queued blocks + 1 (max 13).
// Set by the worker before publishing a reserve, reset outside its lifetime.
inline std::atomic<unsigned>& reserveCapacity(){static std::atomic<unsigned> value{4U};return value;}
inline void setReserveCapacity(unsigned blocks){if(blocks!=4U&&blocks!=8U&&blocks!=12U)abort();reserveCapacity().store(blocks,std::memory_order_release);}
inline unsigned reserveTarget(){return reserveCapacity().load(std::memory_order_acquire);}
inline std::atomic<unsigned>& reserveLevel(){static std::atomic<unsigned> value{0U};return value;}
inline void publishReserve(unsigned blocks,bool available){reserveLevel().store(available?blocks+1U:0U,std::memory_order_release);}
inline unsigned reserveStatus(){return reserveLevel().load(std::memory_order_acquire);}
// Scoped SAVE request; only the audio worker owns or resizes PCM storage.
inline std::atomic<bool>& saveBoost(){static std::atomic<bool> value{false};return value;}
inline std::atomic<bool>& saveBoostHandled(){static std::atomic<bool> value{false};return value;}
inline bool active(){return handle()!=nullptr;}
inline bool start(){if(active()||mainDepth())return false;requestRefill(false);publishReserve(0U,false);setReserveCapacity(4U);handle()=xSemaphoreCreateMutex();return active();}
inline bool take(unsigned ms){return active()&&xSemaphoreTake(handle(),pdMS_TO_TICKS(ms))==pdTRUE;}
inline void give(){if(!active()||xSemaphoreGive(handle())!=pdTRUE)abort();}
// Only at unlocked main-task transaction boundaries. A long succession of
// small reads must not repeatedly win the mutex against an urgent refill.
inline void yieldToRefill(){
    if(!active()||xPortGetCoreID()!=1||mainDepth())return;
    const TickType_t start=xTaskGetTickCount();
    const TickType_t limit=pdMS_TO_TICKS(30U)+1U;
    while(needsRefill()&&(TickType_t)(xTaskGetTickCount()-start)<limit)vTaskDelay(1);
}
inline void stop(){if(mainDepth())abort();if(active()){vSemaphoreDelete(handle());handle()=nullptr;}requestRefill(false);publishReserve(0U,false);setReserveCapacity(4U);}
class Guard {
    bool held=false,ok=true;
public:
    explicit Guard(unsigned ms=40U){if(active()){held=take(ms);ok=held;}}
    ~Guard(){release();}
    Guard(const Guard&)=delete;Guard& operator=(const Guard&)=delete;
    explicit operator bool() const{return ok;}
    void release(){if(held){give();held=false;}}
};
// Main-only storage transactions can nest existing read/write helpers.
// The worker uses only Guard/take and never touches this nesting counter.
// A storage transaction may exceed a DMA window; the worker reports actual
// gaps/silence instead of racing FAT or dropping a user save operation.
class SaveReserveGuard {
public:
    SaveReserveGuard(){
        if(!active()||!reserveStatus())return;
        saveBoostHandled().store(false,std::memory_order_release);
        saveBoost().store(true,std::memory_order_release);
        const TickType_t start=xTaskGetTickCount();
        while(!saveBoostHandled().load(std::memory_order_acquire)&&
              (TickType_t)(xTaskGetTickCount()-start)<pdMS_TO_TICKS(160U)+1U)vTaskDelay(1);
    }
    ~SaveReserveGuard(){saveBoost().store(false,std::memory_order_release);}
    SaveReserveGuard(const SaveReserveGuard&)=delete;
};
class MainGuard {
    bool held=false;
    int64_t writeStarted=0;
    uint32_t prefillUs=0;
    unsigned beforeWrite=0;
public:
    MainGuard(){
        if(!active())return;
        if(xPortGetCoreID()!=1)abort();
        if(!mainDepth()){
            yieldToRefill();
            if(xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();
        }
        ++mainDepth();held=true;
    }
    ~MainGuard(){if(held&&!--mainDepth())give();}
    // Only at complete File/SD operation boundaries, even within nested
    // main-only transactions. No second main writer can run here. The
    // worker has a different read-only File and never sees mainDepth.
    void checkpoint(){
        if(!held)return;
        give();
        // Nonblocking requests had no queued waiter: an immediate reacquire
        // could starve Core0 across every checkpoint. Yield only on urgency,
        // never beyond a bounded 30ms (rounded up to a FreeRTOS tick).
        const TickType_t start=xTaskGetTickCount();
        const TickType_t limit=pdMS_TO_TICKS(30U)+1U;
        while(needsRefill()&&(TickType_t)(xTaskGetTickCount()-start)<limit)vTaskDelay(1);
        if(xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();
    }
    // Before an indivisible FAT mutation, let the real worker restore at
    // least capacity-1 queued source blocks (3 or 7). No allocation here.
    // The timeout is bounded; SD failure/low RAM never prevents saving.
    void prepareWrite(){
        if(!held)return;
        const int64_t t=esp_timer_get_time();
        unsigned level=reserveStatus();
        const unsigned target=reserveTarget(); // encoded count: capacity-1 + 1
        if(level&&level<target){
            give();
            const TickType_t start=xTaskGetTickCount();
            const TickType_t limit=pdMS_TO_TICKS(target==12U?260U:80U)+1U;
            while((level=reserveStatus())&&level<target&&
                  (TickType_t)(xTaskGetTickCount()-start)<limit)vTaskDelay(1);
            if(xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();
        }
        beforeWrite=reserveStatus();
        writeStarted=esp_timer_get_time();
        prefillUs=(uint32_t)(writeStarted-t);
    }
    void finishWrite(const char* operation){
        if(!held)return;
        const uint32_t ioUs=(uint32_t)(esp_timer_get_time()-writeStarted);
        const unsigned after=reserveStatus();
        // Keep UART entirely outside the physical SD mutex. Report only
        // meaningful latency or a depleted reserve; bounded per save.
        if(ioUs>=20000U||prefillUs>=20000U||(after&&after<3U)){
            give();
            printf("[AUDIO-SD-WRITE] op=%s prefillUs=%u ioUs=%u reserveBefore=%d reserveAfter=%d\n",
                operation,(unsigned)prefillUs,(unsigned)ioUs,
                (int)beforeWrite-1,(int)after-1);
            if(xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();
        }
    }
    MainGuard(const MainGuard&)=delete;MainGuard& operator=(const MainGuard&)=delete;
};
}
#else
// Single-threaded host fixtures have no RTOS or audio worker. Preserve
// the pre-P8a inactive gate used by the real font/config owner tests.
namespace EspSdAudioGate {
inline void yieldToRefill(){}
class Guard {
public:
    explicit Guard(unsigned=40U){}
    explicit operator bool() const{return true;}
    void release(){}
};
class SaveReserveGuard {};
class MainGuard {
public:
    MainGuard(){}
    ~MainGuard(){}
    void checkpoint(){}
    void prepareWrite(){}
    void finishWrite(const char*){}
    MainGuard(const MainGuard&)=delete;MainGuard& operator=(const MainGuard&)=delete;
};
}
#endif
#endif
