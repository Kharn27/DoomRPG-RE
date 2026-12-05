#ifndef DOOMRPG_ESP_SD_AUDIO_GATE_H
#define DOOMRPG_ESP_SD_AUDIO_GATE_H
// P7f first shared SD boundary. Only enabled in the runner; activation on
// Core1 before worker launch, destruction on Core1 after verified join.
// Never acquire recursively; never retain across rendering, flash or audio mix.
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <cstdlib>
namespace EspSdAudioGate {
inline SemaphoreHandle_t& handle(){static SemaphoreHandle_t value=nullptr;return value;}
inline bool active(){return handle()!=nullptr;}
inline bool start(){if(active())return false;handle()=xSemaphoreCreateMutex();return active();}
inline bool take(unsigned ms){return active()&&xSemaphoreTake(handle(),pdMS_TO_TICKS(ms))==pdTRUE;}
inline void give(){if(!active()||xSemaphoreGive(handle())!=pdTRUE)abort();}
inline void stop(){if(active()){vSemaphoreDelete(handle());handle()=nullptr;}}
class Guard {
    bool held=false,ok=true;
public:
    explicit Guard(unsigned ms=40U){if(active()){held=take(ms);ok=held;}}
    ~Guard(){release();}
    Guard(const Guard&)=delete;Guard& operator=(const Guard&)=delete;
    explicit operator bool() const{return ok;}
    void release(){if(held){give();held=false;}}
};
}
#else
namespace EspSdAudioGate {
class Guard {
public:
    explicit Guard(unsigned=40U){}
    explicit operator bool() const{return true;}
    void release(){}
};
}
#endif
#endif
