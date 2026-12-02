#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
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
Context context{};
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
        Serial.println("[CYDTEST] LCD-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none");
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
        Serial.printf("[CYDTEST] LCD-ROLLOVER PASS frames=1024 batch=2 cached=%u partialBeforeClose=%lu\n",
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
    Serial.printf("[CYDTEST] LCD-ENDURANCE PASS frames=%lu batch=2 tail=%lu partial=%lu force=%lu bytes=%lu invalid=%lu coldFull=1 partialAfter=1 player=exact position=stable immutable=1\n",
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
}
extern const CydTestSuite cydTestLcdSuite={
    "lcd_endurance",1U,180000U,setup,step,teardown,
    "LCD ENDURANCE",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
