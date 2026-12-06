#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <string.h>
#include "cyd_test_live.h"
#include "cyd_test_lcd.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"

extern "C" unsigned int DoomRPG_GetUpTimeMS(void);
namespace {
constexpr uint16_t art[]={81U,83U,85U};
struct Context {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    CydTestLcdSnapshot lcd;
    uint16_t background[ESP_PICKUP_MINI_PIXELS];
    int32_t x,y;
    uint32_t turns,lastAt,waitAt;
    uint8_t angle,stage,ordinal,phase,edges;
};
Context context{};
static_assert(sizeof(Context)<=2048,"bounded blink adapter");
uint32_t clockNow(){return DoomRPG_GetUpTimeMS();}
CydTestResult fail(const char* check,uint8_t id){
    Serial.printf("[CYDTEST] ASSERT FAIL check=pickup_%s id=%u\n",check,(unsigned)id);
    return CYD_TEST_FAIL;
}
bool rect(Context& c,bool capture){
    if(Esp32PlatformVideo_framebufferSizeBytes()!=38400U)return false;
    const auto* fb=static_cast<const uint16_t*>(Esp32PlatformVideo_framebuffer());
    if(!fb)return false;
    for(unsigned y=0;y<24U;++y){
        const auto* row=fb+(72U+y)*160U+13U;
        auto* saved=c.background+y*24U;
        if(capture)memcpy(saved,row,48U);
        else if(memcmp(saved,row,48U))return false;
    }
    return true;
}
bool stable(Context& c){
    EspNativeGameplayPlayerState after{};
    const auto* v=EspPlayerView_view();
    const auto* t=EspNativeGameplayMonsterTurn_view();
    return v&&t&&v->viewX==c.x&&v->viewY==c.y&&v->viewAngle==c.angle&&
        v->destAngle==c.angle&&t->scheduledTurns==c.turns&&
        !EspNativeGameplayInput_peek()->pending&&
        EspNativeGameplayPlayerState_snapshot(&after)&&!memcmp(&after,&c.player,sizeof(after))&&
        CydTestFixture_matchesResidentRuntime(&c.live.source);
}
bool present(Context& c){
    CydTestLcdSnapshot now{};
    if(!Esp32PlatformVideo_present()||!CydTestLcd_snapshot(now)||
       now.batch!=c.lcd.batch||now.frames!=c.lcd.frames+1U||
       now.bytes<=c.lcd.bytes)return false;
    c.lcd=now;
    return true;
}
bool edge(Context& c,uint8_t id,uint8_t ordinal,uint8_t phase,uint8_t extraAck){
    EspPickupMiniTestSnapshot s{};
    if(!EspPickupMini_cydTestSnapshot(&s)||!s.active||s.awaiting||
       s.logical!=art[ordinal]||s.phase!=phase||s.lit!=(1U-(phase&1U))||
       s.presentedMask!=((1U<<(phase+1U))-1U)||s.ackCount!=phase+1U+extraAck||
       !s.pixelsExact||s.pending!=(id==2U?2U-ordinal:0U))return false;
    if((phase&1U) && id!=4U && !rect(c,false))return false;
    if(!phase && id!=4U && rect(c,false))return false;
    const uint32_t delta=c.edges?s.phaseAtMs-c.lastAt:0U;
    const uint32_t minimum=!c.edges?0U:(!phase?55U:(phase&1U)?105U:60U);
    if(delta<minimum||(id==3U&&c.edges&&delta<500U))return false;
    Serial.printf("[CYDTEST] PICKUP-BLINK EDGE PASS case=%u item=%u logical=%u phase=%u lit=%u at=%lu dt=%lu mask=%u acks=%u lcd=%lu pending=%u pixels=exact\n",
        (unsigned)id,(unsigned)ordinal,(unsigned)s.logical,(unsigned)s.phase,(unsigned)s.lit,
        (unsigned long)s.phaseAtMs,(unsigned long)delta,(unsigned)s.presentedMask,(unsigned)s.ackCount,
        (unsigned long)c.lcd.frames,(unsigned)s.pending);
    c.ordinal=ordinal;c.phase=phase;c.lastAt=s.phaseAtMs;++c.edges;
    return true;
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id<1U||id>4U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    return CydTestLive_begin(&c.live,9U,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    EspPickupMiniTestSnapshot s{};
    if(!c.stage){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        const auto* v=EspPlayerView_view();
        const auto* t=EspNativeGameplayMonsterTurn_view();
        if(!v||!t||v->targetMapId!=9U||v->viewAngle!=64U||
           !EspNativeGameplayPlayerState_snapshot(&c.player)||
           !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy())
            return fail("admission",id);
        c.x=v->viewX;c.y=v->viewY;c.angle=v->viewAngle;c.turns=t->scheduledTurns;
        CydTestLcd_reset();
        if(!CydTestLcd_snapshot(c.lcd)||c.lcd.frames||!present(c)||!rect(c,true)||
           !EspPickupMini_cydTestSnapshot(&s)||s.active||s.pending)return fail("prime",id);
        for(unsigned n=0;n<(id==2U?3U:1U);++n)EspPickupMini_enqueue(art[n]);
        if(id==3U){
            // Deliberately compose, then traverse the real coalescing gate.
            EspPickupMini_beforePresent(clockNow());
            const unsigned suppressed=EspNativeGameplayPresentGate_suppressedCount();
            CydTestLcdSnapshot unchanged{};
            if(!EspNativeGameplayPresentGate_armOne()||!Esp32PlatformVideo_present()||
               EspNativeGameplayPresentGate_suppressedCount()!=suppressed+1U||
               !CydTestLcd_snapshot(unchanged)||unchanged.frames!=c.lcd.frames||
               unchanged.bytes!=c.lcd.bytes||!EspPickupMini_cydTestSnapshot(&s)||
               !s.active||!s.awaiting||!s.lit||s.phase||s.ackCount||s.presentedMask||!s.pixelsExact)
                return fail("suppressed",id);
            c.waitAt=clockNow();c.stage=1U;
            return CYD_TEST_AGAIN;
        }
        if(!present(c)||!edge(c,id,0U,0U,0U))return fail("first",id);
        c.stage=2U;
        if(id==4U){
            uint32_t seq=0;
            if(!CydTestLive_queueWorldTap(&c.live,144,10,ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP,&seq))
                return fail("modal_queue",id);
            c.stage=3U;
        }
        return CYD_TEST_AGAIN;
    }
    if(c.stage==1U){
        const uint32_t wait=clockNow()-c.waitAt;
        if(wait<500U)return CYD_TEST_AGAIN;
        if(!EspPickupMini_cydTestSnapshot(&s)||!s.awaiting||s.ackCount||s.phase)
            return fail("unacked_expired",id);
        Serial.printf("[CYDTEST] PICKUP-BLINK DELAY PASS case=3 phase=0 acks=0 lcd=%lu wait=%lu suppressed=1\n",
            (unsigned long)c.lcd.frames,(unsigned long)wait);
        if(!present(c)||!edge(c,id,0U,0U,0U))return fail("late_first",id);
        c.stage=2U;return CYD_TEST_AGAIN;
    }
    if(c.stage==3U){
        const auto status=CydTestLive_service(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        CydTestLcdSnapshot now{};
        if(!EspNativeResidentGameplay_isAutomapActive()||!CydTestLcd_snapshot(now)||
           now.frames!=c.lcd.frames||now.valid||
           !EspPickupMini_cydTestSnapshot(&s)||!s.awaiting||s.phase||s.ackCount!=1U)
            return fail("modal_open",id);
        c.lcd=now;c.waitAt=clockNow();c.stage=4U;return CYD_TEST_AGAIN;
    }
    if(c.stage==4U){
        if(clockNow()-c.waitAt<500U)return CYD_TEST_AGAIN;
        uint32_t seq=0;
        if(!CydTestLive_queueAutomapClose(&c.live,&seq))return fail("modal_close_queue",id);
        c.stage=5U;return CYD_TEST_AGAIN;
    }
    if(c.stage==5U){
        const auto status=CydTestLive_service(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        CydTestLcdSnapshot now{};
        if(EspNativeResidentGameplay_isAutomapActive()||!EspNativeResidentGameplay_turnLampWorld()||
           !CydTestLcd_snapshot(now)||now.frames!=c.lcd.frames+1U||now.bytes!=c.lcd.bytes+153600U||
           !EspPickupMini_cydTestSnapshot(&s)||s.awaiting||!s.active||s.phase||!s.lit||
           s.ackCount!=2U||s.presentedMask!=1U||!s.pixelsExact||s.phaseAtMs-c.waitAt<500U)
            return fail("modal_return",id);
        c.lcd=now;
        Serial.printf("[CYDTEST] PICKUP-BLINK MODAL PASS case=4 phase=0 mask=1 acks=2 lcd=%lu at=%lu dt=%lu hidden=%lu pixels=exact\n",
            (unsigned long)now.frames,(unsigned long)s.phaseAtMs,(unsigned long)(s.phaseAtMs-c.lastAt),
            (unsigned long)(s.phaseAtMs-c.waitAt));
        c.lastAt=s.phaseAtMs;c.stage=2U;return CYD_TEST_AGAIN;
    }
    if(c.stage!=2U||!stable(c))return fail("world_stable",id);
    const uint32_t now=clockNow();
    if(!EspPickupMini_due(now)||(id==3U&&now-c.lastAt<500U))return CYD_TEST_AGAIN;
    if(!present(c))return fail("transport",id);
    const bool next=id==2U&&c.ordinal<2U&&c.phase==1U;
    if(c.phase==5U){
        if(!EspPickupMini_cydTestSnapshot(&s)||s.active||s.pending||s.lit||
           (id!=4U&&!rect(c,false))||!stable(c))return fail("final",id);
        Serial.printf("[CYDTEST] PICKUP-BLINK DONE PASS case=%u edges=%u lcd=%lu player=exact turns=exact immutable=1 fifo=empty restored=1 source=visual-fixture checkpoint=none\n",
            (unsigned)id,(unsigned)c.edges,(unsigned long)c.lcd.frames);
        return CYD_TEST_PASS;
    }
    if(!edge(c,id,next?c.ordinal+1U:c.ordinal,next?0U:c.phase+1U,id==4U?1U:0U))
        return fail("edge",id);
    return CYD_TEST_AGAIN;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    EspNativeGameplayPresentGate_cancel();
    const int ok=CydTestLive_release(&c.live);
    CydTestLcd_reset();
    EspPickupMiniTestSnapshot s{};
    const int idle=ok&&EspPickupMini_cydTestSnapshot(&s)&&!s.active&&!s.pending;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)idle);
    return idle;
}
}
extern const CydTestSuite cydTestPickupBlinkSuite={
    "pickup_blink",4U,60000U,setup,step,teardown,
    "PICKUP BLINK",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
