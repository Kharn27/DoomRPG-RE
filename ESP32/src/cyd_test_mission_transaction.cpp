#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_mission_transaction.h"
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "esp_native_gameplay_input.h"
#include "esp_native_resident_gameplay.h"

// Out-of-line diagnostic leaf: do not clone the same transaction into
// every scenario. No extra storage or heap allocation.
__attribute__((noinline))
bool CydTestMission_arm(bool& soundOwned,int& soundBefore,bool* rngOwned) {
    soundBefore=EspNativeAudioIntent_isSoundEnabled();
    soundOwned=true;
    if(!EspNativeAudioIntent_setSoundEnabled(0))return false;
    EspEntranceMusic_stopBeforeLoading();
    if(rngOwned){
        if(!CydTestCrateRng_begin())return false;
        *rngOwned=true;
    }
    return true;
}
__attribute__((noinline))
CydTestMissionRelease CydTestMission_release(CydTestLive& live,bool& soundOwned,
                                             int soundBefore,bool* rngOwned) {
    if(soundOwned)EspEntranceMusic_stopBeforeLoading();
    CydTestMissionRelease result{CydTestLive_release(&live),true,true};
    if(rngOwned&&*rngOwned){
        result.rngRestored=CydTestCrateRng_restore()!=0;
        *rngOwned=false;
    }
    if(soundOwned){
        result.soundRestored=EspNativeAudioIntent_setSoundEnabled(soundBefore)&&
            EspNativeAudioIntent_isSoundEnabled()==soundBefore;
        soundOwned=false;
    }
    return result;
}
__attribute__((noinline))
void CydTestMission_reportOwner(unsigned map,int ok,const CydTestMissionRelease& result,
                                bool withRng) {
    if(withRng)
        Serial.printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained soundRestored=%u rngRestored=%u\n",
                      map,(unsigned)ok,(unsigned)result.soundRestored,(unsigned)result.rngRestored);
    else
        Serial.printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained soundRestored=%u\n",
                      map,(unsigned)ok,(unsigned)result.soundRestored);
}
__attribute__((noinline))
bool CydTestMission_queue(CydTestLive& live,int x,int y,uint8_t action,uint32_t& previous){
    uint32_t seq=0;
    if(!CydTestLive_queueWorldTap(&live,x,y,action,&seq)||(previous&&seq!=previous+1U))return false;
    previous=seq;
    return true;
}
__attribute__((noinline))
CydTestResult CydTestMission_pollSettled(CydTestLive& live){
    const auto status=CydTestLive_poll(&live);
    if(status!=CYD_TEST_PASS)return status;
    if(EspNativeResidentGameplay_turnLampBusy()){
        const auto service=CydTestLive_service(&live);
        return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;
    }
    return CYD_TEST_PASS;
}
__attribute__((noinline))
CydTestResult CydTestMission_serviceIdle(CydTestLive& live){
    const auto status=CydTestLive_service(&live);
    if(status!=CYD_TEST_PASS)return status;
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;
    return CYD_TEST_PASS;
}
__attribute__((noinline))
int CydTestMission_finish(unsigned map,CydTestLive& live,bool& soundOwned,int soundBefore,
                          bool* rngOwned,bool unsafe,bool completed,bool& seen,uint32_t heapBefore){
    const auto closure=CydTestMission_release(live,soundOwned,soundBefore,rngOwned);
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=closure.released&&!unsafe&&closure.rngRestored&&closure.soundRestored&&(!seen||after==heapBefore);
    if(ok&&completed)seen=true;
    CydTestMission_reportOwner(map,ok,closure,rngOwned!=nullptr);
    return ok;
}
#endif
