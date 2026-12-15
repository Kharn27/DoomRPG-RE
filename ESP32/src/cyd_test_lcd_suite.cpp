#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <string.h>
#include "cyd_test_lcd.h"
#include "cyd_test_live.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_input.h"
#include "esp_player_view_state.h"
#include "platform_video.h"

namespace {
constexpr uint32_t cap=1024U, tail=131U, total=cap+tail;
constexpr uint32_t frameBytes=153600U,rowBytes=1280U;
struct Context {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    CydTestLcdSnapshot previous;
    int32_t x,y;
    uint32_t completed, firstPartial;
    uint8_t angle;
    bool started;
};
static void* contextOwner;
static_assert(sizeof(Context)<=1024,"bounded LCD adapter");
CydTestResult fail(const char* check,uint32_t frame){
    Serial.printf("[CYDTEST] ASSERT FAIL check=lcd_%s frame=%lu\n",check,(unsigned long)frame);
    return CYD_TEST_FAIL;
}
bool bounds(const CydTestLcdSnapshot& s){
    return s.frames<cap && s.partial<=s.frames && s.bytes<=s.frames*frameBytes &&
           (s.frames*frameBytes-s.bytes)%rowBytes==0 &&
           s.windows>=s.frames && s.windows<=4U*s.frames &&
           s.forced==(s.frames+15U)/16U &&
           __builtin_popcount(s.valid)==__builtin_popcount(s.used) &&
           __builtin_popcount(s.used)<=20 && !(s.used&~0xfffffU);
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    return CydTestLive_begin(&c.live,9U,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.started){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        const auto* v=EspPlayerView_view();
        if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
           !EspNativeGameplayPlayerState_snapshot(&c.player)||
           !EspNativeResidentGameplay_turnLampWorld()||
           EspNativeResidentGameplay_turnLampBusy()||
           EspNativeGameplayInput_peek()->pending||
           PlatformVideo_framebufferSizeBytes()!=38400U)return fail("admission",0);
        c.x=v->viewX;c.y=v->viewY;c.angle=v->viewAngle;
        // Test menu is an independent physical owner. Start cold only
        // after real session admission; never reset at the rollover.
        CydTestLcd_reset();
        if(!CydTestLcd_snapshot(c.previous)||c.previous.frames||c.previous.batch||
           c.previous.valid||c.previous.used)return fail("cold",0);
        c.started=true;
        Serial.println(CYD_TEST_WIRE("[CYDTEST] LCD-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none", "[CYDTEST] W1 1064 !"));
        return CYD_TEST_AGAIN;
    }
    const uint32_t n=c.completed+1U;
    if(!EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy())
        return fail("owner",n);
    // After 129 frames in batch 2, exercise an independent real region
    // write. The next frame is NOT periodic-force; it must still be full.
    if(n==cap+130U){
        if(!c.previous.valid||!PlatformVideo_presentRegion(0,100,1,1))
            return fail("region_write",n);
        CydTestLcdSnapshot invalid{};
        if(!CydTestLcd_snapshot(invalid)||invalid.valid||invalid.used||
           invalid.invalid!=c.previous.invalid+1U||
           invalid.frames!=c.previous.frames||invalid.bytes!=c.previous.bytes)
            return fail("region_invalidate",n);
        c.previous=invalid;
    }
    if(!PlatformVideo_present())return fail("present",n);
    CydTestLcdSnapshot now{};
    if(!CydTestLcd_snapshot(now)||!bounds(now))return fail("bounds",n);
    if(n==cap){
        // The preceding frame was frame 1023, and the cache must survive
        // telemetry rollover. No artificial counter jump or seed.
        if(c.previous.frames!=cap-1U||c.previous.batch!=0U||
           c.previous.partial==0U||now.batch!=1U||now.frames||
           now.partial||now.bytes||now.windows||now.forced||now.invalid||
           !now.valid||now.valid!=c.previous.valid||now.used!=c.previous.used)
            return fail("rollover",n);
        c.firstPartial=c.previous.partial;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] LCD-ROLLOVER PASS frames=1024 batch=2 cached=%u partialBeforeClose=%lu\n", "[CYDTEST] W1 1065 %u %lu !\n"),
            (unsigned)__builtin_popcount(now.valid),(unsigned long)c.firstPartial);
    }else{
        if(now.batch!=c.previous.batch||now.frames!=c.previous.frames+1U||
           now.bytes<c.previous.bytes||now.windows<c.previous.windows||
           now.partial<c.previous.partial||now.partial>c.previous.partial+1U||
           now.invalid!=c.previous.invalid)return fail("progress",n);
        const uint32_t bytes=now.bytes-c.previous.bytes;
        const uint32_t windows=now.windows-c.previous.windows;
        const bool partial=now.partial!=c.previous.partial;
        const bool force=c.previous.frames%16U==0U;
        if(!bytes||bytes>frameBytes||(frameBytes-bytes)%rowBytes||
           frameBytes-bytes>20U*rowBytes||windows<1U||windows>4U||
           partial!=(bytes<frameBytes)||
           (partial&&(frameBytes-bytes<4U*rowBytes))||
           (force&&(partial||windows!=1U))||
           (n==cap+130U&&(partial||windows!=1U))||
           ((n==2U||n==cap+2U||n==total)&&!partial))
            return fail("transport",n);
    }
    c.previous=now;
    c.completed=n;
    if(n!=total)return CYD_TEST_AGAIN;
    EspNativeGameplayPlayerState after{};
    const auto* v=EspPlayerView_view();
    if(!v||v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&c.player,sizeof(after))||
       !CydTestFixture_matchesResidentRuntime(&c.live.source)||
       now.batch!=1U||now.frames!=tail||now.forced!=9U||now.invalid!=1U||!now.partial)
        return fail("final",n);
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] LCD-ENDURANCE PASS frames=%lu batch=2 tail=%lu partial=%lu force=%lu bytes=%lu invalid=%lu coldFull=1 partialAfter=1 player=exact position=stable immutable=1\n", "[CYDTEST] W1 1066 %lu %lu %lu %lu %lu %lu !\n"),
        (unsigned long)n,(unsigned long)now.frames,(unsigned long)now.partial,
        (unsigned long)now.forced,(unsigned long)now.bytes,(unsigned long)now.invalid);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    const int ok=CydTestLive_release(&c.live);
    CydTestLcd_reset(); // runner menu is next physical owner
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
/* Real modal owner round-trip. No direct toggle, pose or fake cache state.
 * Keep independent suite context, share only the existing lease callbacks. */
static void* ownersContextOwner;
CydTestResult ownersStep(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    auto stable=[&](){
        EspNativeGameplayPlayerState after{};
        const auto* v=EspPlayerView_view();
        return v&&v->viewX==c.x&&v->viewY==c.y&&v->viewAngle==c.angle&&
            v->destAngle==c.angle&&!EspNativeGameplayInput_peek()->pending&&
            EspNativeGameplayPlayerState_snapshot(&after)&&!memcmp(&after,&c.player,sizeof(after));
    };
    if(!c.started){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        const auto* v=EspPlayerView_view();
        if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
           !EspNativeGameplayPlayerState_snapshot(&c.player)||
           !EspNativeResidentGameplay_turnLampWorld()||
           EspNativeResidentGameplay_turnLampBusy())return fail("owners_admission",0);
        c.x=v->viewX;c.y=v->viewY;c.angle=v->viewAngle;
        CydTestLcd_reset();
        if(!PlatformVideo_present()||!PlatformVideo_present()||
           !CydTestLcd_snapshot(c.previous)||c.previous.frames!=2U||
           c.previous.partial!=1U||!c.previous.valid||!stable())return fail("owners_prime",0);
        c.started=true;
        Serial.println(CYD_TEST_WIRE("[CYDTEST] LCD-OWNER-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none", "[CYDTEST] W1 1067 !"));
        uint32_t seq=0;
        if(!CydTestLive_queueWorldTap(&c.live,144,10,ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP,&seq))
            return fail("owners_open_queue",0);
        c.completed=1;
        return CYD_TEST_AGAIN;
    }
    const auto status=CydTestLive_service(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    CydTestLcdSnapshot now{};
    if(!CydTestLcd_snapshot(now)||!bounds(now)||!stable())return fail("owners_state",c.completed);
    if(c.completed==1U){
        if(!EspNativeResidentGameplay_isAutomapActive()||EspNativeResidentGameplay_turnLampWorld()||
           now.valid||now.used||now.frames!=c.previous.frames||
           now.bytes!=c.previous.bytes||now.partial!=c.previous.partial||
           now.invalid!=c.previous.invalid+1U)return fail("owners_modal",1);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] LCD-OWNER-MODAL PASS map=9 frames=%lu invalid=%lu valid=0 world=0 player=exact position=stable\n", "[CYDTEST] W1 1068 %lu %lu !\n"),
            (unsigned long)now.frames,(unsigned long)now.invalid);
        c.previous=now;
        uint32_t seq=0;
        // World-only admission must reject even a correctly classified tap.
        if(CydTestLive_queueWorldTap(&c.live,144,10,ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP,&seq)||
           seq||!CydTestLive_queueAutomapClose(&c.live,&seq))return fail("owners_close_queue",1);
        c.completed=2;
        return CYD_TEST_AGAIN;
    }
    if(c.completed!=2U||EspNativeResidentGameplay_isAutomapActive()||
       !EspNativeResidentGameplay_turnLampWorld()||now.batch!=0U||
       now.invalid!=c.previous.invalid||now.frames!=c.previous.frames+1U||
       now.partial!=c.previous.partial||now.bytes!=c.previous.bytes+frameBytes||
       now.windows!=c.previous.windows+1U||now.forced!=c.previous.forced||!now.valid)
        return fail("owners_return",2);
    // Cold return was an actual non-periodic full present. A subsequent
    // stable physical present must again use retention.
    CydTestLcdSnapshot after{};
    if(!PlatformVideo_present()||!CydTestLcd_snapshot(after)||!bounds(after)||
       after.frames!=now.frames+1U||after.partial!=now.partial+1U||
       after.bytes<=now.bytes||after.bytes>=now.bytes+frameBytes||
       after.invalid!=now.invalid||!stable()||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))
        return fail("owners_resume",2);
    Serial.println(CYD_TEST_WIRE("[CYDTEST] LCD-OWNER-RETURN PASS map=9 frames=4 fullReturn=1 partialAfter=1 forceUnchanged=1 rejectedWorldTap=1 player=exact position=stable immutable=1 queue=empty", "[CYDTEST] W1 1069 !"));
    return CYD_TEST_PASS;
}
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, Context, contextOwner, setup, step, teardown)
extern const CydTestSuite cydTestLcdSuite={
    "lcd_endurance",1U,180000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "LCD ENDURANCE",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
CYD_TEST_LAZY_CALLBACKS(ownersContextLazy, Context, ownersContextOwner, setup, ownersStep, teardown)
extern const CydTestSuite cydTestLcdOwnersSuite={
    "lcd_owners",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "LCD OWNERS",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(ownersContextLazy)
};
#endif
