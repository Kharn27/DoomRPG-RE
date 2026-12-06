#ifndef DOOMRPG_ESP_SD_AUDIO_GATE_H
#define DOOMRPG_ESP_SD_AUDIO_GATE_H
// One shared SD transaction boundary. Core1 creates/destroys only outside
// worker lifetime. Never hold across LCD, PAK flash reads or worker join.
#if defined(ARDUINO_ARCH_ESP32)
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>
#include <cstdlib>
namespace EspSdAudioGate {
inline SemaphoreHandle_t& handle(){static SemaphoreHandle_t value=nullptr;return value;}
inline unsigned& mainDepth(){static unsigned value=0;return value;}
inline bool active(){return handle()!=nullptr;}
inline bool start(){if(active()||mainDepth())return false;handle()=xSemaphoreCreateMutex();return active();}
inline bool take(unsigned ms){return active()&&xSemaphoreTake(handle(),pdMS_TO_TICKS(ms))==pdTRUE;}
inline void give(){if(!active()||xSemaphoreGive(handle())!=pdTRUE)abort();}
inline void stop(){if(mainDepth())abort();if(active()){vSemaphoreDelete(handle());handle()=nullptr;}}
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
class MainGuard {
    bool held=false;
public:
    MainGuard(){
        if(!active())return;
        if(xPortGetCoreID()!=1)abort();
        if(!mainDepth()&&xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();
        ++mainDepth();held=true;
    }
    ~MainGuard(){if(held&&!--mainDepth())give();}
    // Only at complete File/SD operation boundaries, even within nested
    // main-only transactions. No second main writer can run here. The
    // worker has a different read-only File and never sees mainDepth.
    void checkpoint(){if(held){give();if(xSemaphoreTake(handle(),portMAX_DELAY)!=pdTRUE)abort();}}
    MainGuard(const MainGuard&)=delete;MainGuard& operator=(const MainGuard&)=delete;
};
}
#else
// Single-threaded host fixtures have no RTOS or audio worker. Preserve
// the pre-P8a inactive gate used by the real font/config owner tests.
namespace EspSdAudioGate {
class Guard {
public:
    explicit Guard(unsigned=40U){}
    explicit operator bool() const{return true;}
    void release(){}
};
class MainGuard {
public:
    MainGuard(){}
    ~MainGuard(){}
    void checkpoint(){}
    MainGuard(const MainGuard&)=delete;MainGuard& operator=(const MainGuard&)=delete;
};
}
#endif
#endif
