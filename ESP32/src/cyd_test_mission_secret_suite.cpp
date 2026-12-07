#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <string.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "esp_audio_entrance_music.h"
#include "esp_map_level_exit_stats.h"
#include "esp_map_line_state.h"
#include "esp_map_script_state.h"
#include "esp_native_audio_intent.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

namespace {
struct Context {
    CydTestLive live;
    CydTestSecretPlan plan;
    EspNativeGameplayPlayerState player;
    uint8_t expectedOpen[60],locked[60],expectedScript[81];
    uint32_t heapBefore,seq,started,lineFNV;
    uint32_t revealStartUs, first220Us, first264Us, firstProbeUs, firstPoseUs;
    uint32_t probeBefore, poseBefore, serviceMaxUs, gapMaxUs, lastServiceEndUs;
    bool sampledService;
    uint16_t origin;
    uint8_t angle,phase;
    int soundBefore;
    bool soundOwned,unsafe;
};
static Context* contextOwner;
bool seen=false;
bool stats(unsigned expected) {
    EspMapLevelExitStats result{};
    return EspMapLevelExitStats_collect(1U,1U,&result)==ESP_MAP_LEVEL_EXIT_STATS_OK&&
        result.secretsTotal==6U&&result.secretsFound==expected&&
        result.monstersTotal==30U&&result.monstersDead==0U&&
        result.markCompleted&&!result.markAllMonsters&&bool(result.markAllSecrets)==(expected==6U);
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_beginSecretPair(&c.live,millis(),&c.plan)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
bool verify(Context& c){
    const auto* lines=EspMapLineState_viewBase();
    const auto* script=EspMapScriptState_view();
    const auto* player=EspNativeGameplayPlayerState_view();
    const auto* v=EspPlayerView_view();
    return lines&&lines->bitsetBytes==60U&&lines->openCount==c.plan.count&&
        !memcmp(lines->openBits,c.expectedOpen,60U)&&!memcmp(lines->lockedBits,c.locked,60U)&&
        script&&script->storageBytes==81U&&!memcmp(script->storage,c.expectedScript,81U)&&
        player&&(player->param1&255U)&&player->level==c.player.level&&
        player->currentXP==c.player.currentXP+5U&&player->xpGained==c.player.xpGained+5U&&
        player->credits==c.player.credits&&player->keys==c.player.keys&&
        !memcmp(player->ammo,c.player.ammo,sizeof player->ammo)&&
        v&&v->viewX==(int32_t)(c.origin%32U*64U+32U)&&v->viewY==(int32_t)(c.origin/32U*64U+32U)&&
        v->viewAngle==c.angle&&v->destAngle==c.angle&&
        stats(c.plan.secrets)&&CydTestFixture_matchesResidentRuntime(&c.live.source)&&
        !EspNativeGameplayInput_peek()->pending&&!EspNativeDoorAnimator_hasPendingFrames()&&
        EspNativeResidentGameplay_turnLampWorld()&&!EspNativeResidentGameplay_turnLampBusy()&&
        !EspNativeAudioIntent_isSoundEnabled();
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(EspNativeResidentGameplay_turnLampBusy()){
            const auto service=CydTestLive_service(&c.live);
            return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;
        }
        CydTestSecretPlan plan{};
        const auto* lines=EspMapLineState_viewBase();
        const auto* script=EspMapScriptState_view();
        const auto* v=EspPlayerView_view();
        if(!v||!lines||lines->bitsetBytes!=60U||lines->openCount||
           !script||script->storageBytes!=81U||script->eventStateBytes!=47U||
           !CydTestLive_secretPlan(c.plan.tile,&plan)||memcmp(&plan,&c.plan,sizeof plan)||
           !stats(0U)||!EspNativeGameplayPlayerState_snapshot(&c.player)||
           c.player.currentXP+5U>=c.player.nextLevelXP)return CYD_TEST_FAIL;
        c.origin=(uint16_t)((v->viewY>>6)*32+(v->viewX>>6));c.angle=(uint8_t)v->viewAngle;
        if(plan.event!=71U||plan.tile!=657U||c.origin!=656U||c.angle!=0U||
           EspNativeGameplayMonsterActivation_isActive(220U)||
           EspNativeGameplayMonsterActivation_isActive(264U))return CYD_TEST_FAIL;
        c.first220Us=c.first264Us=c.firstProbeUs=c.firstPoseUs=UINT32_MAX;
        const auto* turn=EspNativeGameplayMonsterActivation_turnView();
        const auto* visual=EspNativeGameplayMonsterAttackVisual_view();
        c.probeBefore=turn?turn->attackProbes:0U;
        c.poseBefore=visual?visual->presentedAttacks:0U;
        memcpy(c.expectedOpen,lines->openBits,60U);memcpy(c.locked,lines->lockedBits,60U);
        memcpy(c.expectedScript,script->storage,81U);
        for(unsigned i=0;i<plan.count;++i){
            if(plan.lines[i]>=480U||plan.commands[i]>=265U)return CYD_TEST_FAIL;
            c.expectedOpen[plan.lines[i]>>3]|=(uint8_t)(1U<<(plan.lines[i]&7U));
            if(plan.remove[i])c.expectedScript[47U+(plan.commands[i]>>3)]|=(uint8_t)(1U<<(plan.commands[i]&7U));
        }
        c.unsafe=true;c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        c.revealStartUs=micros();
        if(!CydTestLive_queueWorldTap(&c.live,80,59,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&c.seq))return CYD_TEST_FAIL;
        c.started=millis();c.phase=1U;
        Serial.printf("[CYDTEST] MISSION-SECRET-LIVE-ARM PASS map=1 event=%u tile=%u doors=%u secrets=%u total=6 initial=0 seq=%lu source=filtered-bsp-select\n",plan.event,plan.tile,plan.count,plan.secrets,(unsigned long)c.seq);
        return CYD_TEST_AGAIN;
    }
    const uint32_t serviceStart=micros();
    if(c.sampledService){
        const uint32_t gap=serviceStart-c.lastServiceEndUs;
        if(gap>c.gapMaxUs)c.gapMaxUs=gap;
    }
    const auto status=CydTestLive_service(&c.live);
    const uint32_t serviceEnd=micros();
    c.lastServiceEndUs=serviceEnd;c.sampledService=true;
    const uint32_t cost=serviceEnd-serviceStart;
    if(cost>c.serviceMaxUs)c.serviceMaxUs=cost;
    if(status!=CYD_TEST_PASS)return status;
    if(c.phase==1U){
        const uint32_t elapsed=serviceEnd-c.revealStartUs;
        if(c.first220Us==UINT32_MAX&&EspNativeGameplayMonsterActivation_isActive(220U))c.first220Us=elapsed;
        if(c.first264Us==UINT32_MAX&&EspNativeGameplayMonsterActivation_isActive(264U))c.first264Us=elapsed;
        const auto* turn=EspNativeGameplayMonsterActivation_turnView();
        const auto* visual=EspNativeGameplayMonsterAttackVisual_view();
        if(c.firstProbeUs==UINT32_MAX&&turn&&turn->attackProbes>c.probeBefore)c.firstProbeUs=elapsed;
        if(c.firstPoseUs==UINT32_MAX&&visual&&visual->presentedAttacks>c.poseBefore)c.firstPoseUs=elapsed;
    }
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeDoorAnimator_hasPendingFrames())return CYD_TEST_AGAIN;
    const uint32_t worldObservedUs=serviceEnd-c.revealStartUs;
    const uint32_t verifyStartedUs=micros();
    if(!verify(c)){
        if(c.phase==1U&&(uint32_t)(millis()-c.started)<5000U)return CYD_TEST_AGAIN;
        Serial.println("[CYDTEST] MISSION-SECRET-LIVE FAIL stage=commit");
        return CYD_TEST_FAIL;
    }
    const uint32_t verifyUs=micros()-verifyStartedUs;
    const auto* lines=EspMapLineState_viewBase();
    if(c.phase==1U){
        const bool pair=c.first220Us!=UINT32_MAX&&c.first264Us!=UINT32_MAX;
        Serial.printf("[CYDTEST] MONSTER-REVEAL %s event=71 seq=%lu sound=OFF scope=service-observed activate220Us=%lu activate264Us=%lu probeUs=%lu poseUs=%lu settledUs=%lu worldObservedUs=%lu verifyUs=%lu serviceMaxUs=%lu gapMaxUs=%lu absent=4294967295\n",
            pair?"PASS":"FAIL",(unsigned long)c.seq,(unsigned long)c.first220Us,
            (unsigned long)c.first264Us,(unsigned long)c.firstProbeUs,(unsigned long)c.firstPoseUs,
            (unsigned long)(micros()-c.revealStartUs),(unsigned long)worldObservedUs,
            (unsigned long)verifyUs,(unsigned long)c.serviceMaxUs,(unsigned long)c.gapMaxUs);
        if(!pair)return CYD_TEST_FAIL;
        c.lineFNV=lines->stateFNV1a;c.phase=2U;return CYD_TEST_AGAIN;
    }
    if(lines->stateFNV1a!=c.lineFNV)return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] MISSION-SECRET-LIVE PASS map=1 event=%u tile=%u doors=%u found=%u total=6 seq=%lu xpDelta=5 lines=exact script=expected locks=exact pose=exact ammo=exact repeat=exact queue=empty animation=settled immutable=1 fnv=%08lx\n",c.plan.event,c.plan.tile,c.plan.count,c.plan.secrets,(unsigned long)c.seq,(unsigned long)c.lineFNV);
    c.phase=3U;c.unsafe=false;return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.live);
    bool sound=true;
    if(c.soundOwned){sound=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;c.soundOwned=false;}
    const bool ok=released&&!c.unsafe&&sound&&(!seen||heap_caps_get_free_size(MALLOC_CAP_8BIT)==c.heapBefore);
    if(ok&&c.phase==3U)seen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=1 idle=%u root=retained soundRestored=%u\n",(unsigned)ok,(unsigned)sound);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, Context, contextOwner, setup, step, teardown)
extern const CydTestSuite cydTestMissionSecretSuite={"mission_secret",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,"MISSION SECRET",CYD_TEST_LIVE_GAMEPLAY,NULL};
#endif
