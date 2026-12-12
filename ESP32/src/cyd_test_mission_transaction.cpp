#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_mission_transaction.h"
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"
#include <Arduino.h>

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
#endif
