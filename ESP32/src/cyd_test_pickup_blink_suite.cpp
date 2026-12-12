#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include <Arduino.h>
#include <string.h>
#include "cyd_test_live.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_lcd.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_state.h"
#include "esp_map_script_state.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"

extern "C" unsigned int DoomRPG_GetUpTimeMS(void);
extern "C" int CydTestPickupBlink_rngBytes(uint8_t* out, unsigned size);
extern "C" uint32_t EspPickupMini_cydTestLcdFrame(void){
    CydTestLcdSnapshot s{};
    return CydTestLcd_snapshot(s)&&s.batch==0U?s.frames:0U;
}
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
    uint8_t rng[132];
    uint32_t arena,script,seq,credits,lastLcd;
    int32_t targetX,targetY;
    uint16_t plannedTile,logical;
    bool soundOwned;
    int soundBefore;
};
void* context=nullptr;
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
    uint8_t rng[132];
    return CydTestPickupBlink_rngBytes(rng,sizeof(rng))&&!memcmp(rng,c.rng,sizeof(rng))&&
        v&&t&&v->viewX==c.x&&v->viewY==c.y&&v->viewAngle==c.angle&&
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
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK EDGE PASS case=%u item=%u logical=%u phase=%u lit=%u at=%lu dt=%lu mask=%u acks=%u lcd=%lu pending=%u pixels=exact\n", "[CYDTEST] W1 1022 %u %u %u %u %u %lu %lu %u %u %lu %u !\n"),
        (unsigned)id,(unsigned)ordinal,(unsigned)s.logical,(unsigned)s.phase,(unsigned)s.lit,
        (unsigned long)s.phaseAtMs,(unsigned long)delta,(unsigned)s.presentedMask,(unsigned)s.ackCount,
        (unsigned long)c.lcd.frames,(unsigned)s.pending);
    c.ordinal=ordinal;c.phase=phase;c.lastAt=s.phaseAtMs;++c.edges;
    return true;
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id<1U||id>5U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    const int ok=id==5U?CydTestLive_beginPickupPair(&c.live,millis(),&c.plannedTile):CydTestLive_begin(&c.live,9U,millis());
    return ok?CYD_TEST_PASS:CYD_TEST_FAIL;
}
// Same collision-checked credit-drop fixture used by MISSION PICKUP.
// Only the seed is diagnostic; actual MOVE owns pickup and icon enqueue.
bool queueRealPickup(Context& c){
    EspNativeGameplayMonsterDropSnapshot drop{};
    uint32_t count=0,bsp=0;
    uint16_t def=0;int32_t parm=0;
    if(!EspNativeGameplayMonsterDrop_snapshot(&drop)||drop.spawnSerial||drop.nextSlot||
       !EspNativeGameplayMonsterDrop_pickupCount(drop.sourceArenaFNV1a,&count)||count||
       !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp||
       !EspEntityDefTypeCatalog_findTileIndex(3U,23U,&def)||
       !EspEntityDefTypeCatalog_getParm(def,&parm)||parm!=5||
       !EspPickupMini_resolveVisualLogical(def,def,0,&c.logical)||
       c.player.credits>UINT32_MAX-5U||!EspMapScriptState_isReady())return false;
    c.arena=drop.sourceArenaFNV1a;c.script=EspMapScriptState_fingerprint();c.credits=c.player.credits;
    const uint8_t actions[]={ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK,
        ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT,ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT};
    const int x[]={80,80,26,133}, y[]={32,86,32,32};
    for(unsigned i=0;i<4U;++i){
        EspNativeGameplayInputState intent{};
        EspPlayerViewState before{},after{};
        EspNativeGameplayMoveResult plan{};
        intent.active=intent.pending=1U;intent.sequence=1U;intent.action=actions[i];
        uint8_t flags=0;
        if(EspNativeGameplayDispatch_prepareMove(&intent,&before,&after,&plan)!=ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED||
           plan.destTile!=c.plannedTile||!EspMapState_getTileFlags(plan.destTile,&flags)||
           (flags&(ESP_MAP_TILE_WALL|ESP_MAP_TILE_SECRET|ESP_MAP_TILE_ENTRANCE|ESP_MAP_TILE_EVENTS)))continue;
        c.targetX=after.viewX;c.targetY=after.viewY;
        EspNativeGameplayMonsterDropSpawnPlan seed{};
        seed.sourceArenaFNV1a=c.arena;seed.outcome=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN;
        seed.record.spawnOrder=1U;seed.record.tileIndex=c.plannedTile;seed.record.defTile=def;
        seed.record.worldX=(uint16_t)c.targetX;seed.record.worldY=(uint16_t)c.targetY;
        seed.record.type=3U;seed.record.subtype=23U;seed.record.active=1U;
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return false;
        EspEntranceMusic_stopBeforeLoading();
        return EspNativeGameplayMonsterDrop_commit(&seed)&&
            CydTestLive_queueWorldTap(&c.live,x[i],y[i],actions[i],&c.seq);
    }
    return false;
}
bool actualEdges(Context& c,const EspPickupMiniTestSnapshot& s){
    if(s.logical!=c.logical||s.pending||s.ackCount>6U)return false;
    for(unsigned q=c.edges;q<6U;++q){
        if(!(s.presentedMask&(1U<<q)))break;
        const uint32_t at=s.ackAt[q],lcd=s.ackLcd[q];
        const uint32_t delta=q?at-c.lastAt:0U;
        if(lcd<=c.lastLcd||lcd>c.lcd.frames||
           (q&&delta<((q&1U)?105U:60U))||
           !((s.pixelMask|s.freshMask)&(1U<<q))||
           (!(q&1U)&&!(s.pixelMask&(1U<<q))))return false;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK EDGE PASS case=5 item=0 logical=%u phase=%u lit=%u at=%lu dt=%lu mask=%u acks=%u lcd=%lu pending=0 pixels=%s\n", "[CYDTEST] W1 1089 %u %u %u %lu %lu %u %u %lu %s !\n"),
            (unsigned)c.logical,q,1U-(q&1U),(unsigned long)at,(unsigned long)delta,
            (1U<<(q+1U))-1U,q+1U,(unsigned long)lcd,(s.pixelMask&(1U<<q))?"exact":"fresh");
        c.lastAt=at;c.lastLcd=lcd;++c.edges;
    }
    return s.presentedMask==((1U<<c.edges)-1U)&&s.ackCount==c.edges;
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
        if(!CydTestPickupBlink_rngBytes(c.rng,sizeof(c.rng)))return fail("rng",id);
        CydTestLcd_reset();
        if(!CydTestLcd_snapshot(c.lcd)||c.lcd.frames||!present(c)||!rect(c,true)||
           !EspPickupMini_cydTestSnapshot(&s)||s.active||s.pending)return fail("prime",id);
        if(id==5U){
            c.lastLcd=c.lcd.frames;
            if(!queueRealPickup(c))return fail("real_seed",id);
            c.stage=6U;return CYD_TEST_AGAIN;
        }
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
    if(c.stage==6U||c.stage==7U){
        const auto status=CydTestLive_service(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;
        if(!CydTestLcd_snapshot(c.lcd)||c.lcd.batch||!EspPickupMini_cydTestSnapshot(&s))
            return fail("real_transport",id);
        if(c.stage==6U){
            const auto* v=EspPlayerView_view();const auto* t=EspNativeGameplayMonsterTurn_view();
            EspNativeGameplayMonsterDropSnapshot drop{};
            uint32_t count=0,bsp=0;
            if(!v||!t||v->viewX!=c.targetX||v->viewY!=c.targetY||
               v->destX!=v->viewX||v->destY!=v->viewY||v->viewAngle!=c.angle||
               !EspNativeGameplayPlayerState_snapshot(&c.player)||c.player.credits!=c.credits+5U||
               !EspNativeGameplayMonsterDrop_snapshot(&drop)||drop.spawnSerial!=1U||
               drop.records[0].active!=1U||drop.records[0].taken!=1U||
               !EspNativeGameplayMonsterDrop_pickupCount(c.arena,&count)||count!=1U||
               !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp||
               EspMapScriptState_fingerprint()!=c.script||!CydTestPickupBlink_rngBytes(c.rng,sizeof(c.rng))||
               (!s.active&&!s.pending&&s.presentedMask!=63U))return fail("real_commit",id);
            c.x=v->viewX;c.y=v->viewY;c.turns=t->scheduledTurns;c.stage=7U;
            Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK REAL PASS case=5 tile=%u seq=%lu logical=%u picked=1 creditDelta=5 serial=1 taken=1 source=synthetic-drop script=exact\n", "[CYDTEST] W1 1023 %u %lu %u !\n"),
                (unsigned)c.plannedTile,(unsigned long)c.seq,(unsigned)c.logical);
        }
        if(!stable(c)||EspMapScriptState_fingerprint()!=c.script)return fail("real_stable",id);
        if(s.pending&&!s.active&&!s.presentedMask)return CYD_TEST_AGAIN;
        if(!actualEdges(c,s))return fail("real_edges",id);
        if(s.active||s.pending)return CYD_TEST_AGAIN;
        if(c.edges!=6U||s.lit||s.awaiting)return fail("real_final",id);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK DONE PASS case=5 edges=6 lcd=%lu player=exact turns=exact rng=exact immutable=1 fifo=empty restored=1 source=real-pickup checkpoint=none\n", "[CYDTEST] W1 1024 %lu !\n"),
            (unsigned long)c.lcd.frames);
        return CYD_TEST_PASS;
    }
    if(c.stage==1U){
        const uint32_t wait=clockNow()-c.waitAt;
        if(wait<500U)return CYD_TEST_AGAIN;
        if(!EspPickupMini_cydTestSnapshot(&s)||!s.awaiting||s.ackCount||s.phase)
            return fail("unacked_expired",id);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK DELAY PASS case=3 phase=0 acks=0 lcd=%lu wait=%lu suppressed=1\n", "[CYDTEST] W1 1025 %lu %lu !\n"),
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
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK MODAL PASS case=4 phase=0 mask=1 acks=2 lcd=%lu at=%lu dt=%lu hidden=%lu pixels=exact\n", "[CYDTEST] W1 1026 %lu %lu %lu %lu !\n"),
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
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PICKUP-BLINK DONE PASS case=%u edges=%u lcd=%lu player=exact turns=exact rng=exact immutable=1 fifo=empty restored=1 source=visual-fixture checkpoint=none\n", "[CYDTEST] W1 1027 %u %u %lu !\n"),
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
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int ok=CydTestLive_release(&c.live);
    bool soundRestored=true;
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    CydTestLcd_reset();
    EspPickupMiniTestSnapshot s{};
    const int idle=ok&&soundRestored&&EspPickupMini_cydTestSnapshot(&s)&&!s.active&&!s.pending;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u\n",(unsigned)idle,(unsigned)soundRestored);
    return idle;
}
CYD_TEST_LAZY_CALLBACKS(blink,Context,context,setup,step,teardown)
}
extern const CydTestSuite cydTestPickupBlinkSuite={
    "pickup_blink",5U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "PICKUP BLINK",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(blink)
};
#endif
