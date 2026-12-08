#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "cyd_test_lcd.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_retaliation.h"
/* C-only replay layout stays out of this C++ adapter. */
extern "C" uint32_t EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe(void);
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_resident_gameplay.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_script_state.h"
#include "esp_player_view_state.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <string.h>

extern "C" unsigned int DoomRPG_GetUpTimeMS(void);

namespace {
struct Fingerprints {
    uint32_t monsters,position,topology,activation,player,drops,script;
};
struct Context {
    CydTestLive live;
    EspNativeGameplayMonsterRecord monster;
    EspNativeGameplayMonsterPositionRecord position;
    EspNativeGameplayPlayerState expectedPlayer;
    uint32_t expectedMonsters, committedBefore, missesBefore;
    int32_t expectedDamage, calcHit;
    Fingerprints before;
    uint32_t heapBefore,heapMin,largestMin,dmaMin,seq,turns,probes;
    uint32_t started,rollbackAt;
    unsigned mode;
    int32_t plannedDamage;
    int32_t x,y,angle;
    uint16_t sprite,tile,link,order;
    uint8_t visual,phase;
    int soundBefore;
    bool soundOwned,rngOwned,impactSeen;
};
static Context* owner;
static bool seen=false;
static unsigned nextMode=4U;
static uint32_t hash(const void* data,size_t n){
    uint32_t h=2166136261U;const auto* p=static_cast<const uint8_t*>(data);
    for(size_t i=0;i<n;++i)h=(h^p[i])*16777619U;
    return h;
}
static void sample(Context& c){
    const uint32_t h=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const uint32_t l=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    const uint32_t d=heap_caps_get_largest_free_block(MALLOC_CAP_DMA);
    if(h<c.heapMin)c.heapMin=h;
    if(l<c.largestMin)c.largestMin=l;
    if(d<c.dmaMin)c.dmaMin=d;
}
static bool fingerprints(Fingerprints& f){
    const auto* m=EspNativeGameplayMonsterState_view();
    const auto* t=EspMapSpriteTopology_view();
    EspNativeGameplayMonsterActivationSnapshot a{};
    if(!m||!m->records||!m->count||!t||!EspNativeGameplayMonsterActivation_snapshot(&a))return false;
    f={hash(m->records,m->count*sizeof(*m->records)),EspNativeGameplayMonsterPosition_fingerprint(),
       t->stateFNV1a,a.stateFNV1a,EspNativeGameplayPlayerState_fingerprint(),
       EspNativeGameplayMonsterDrop_fingerprint(),EspMapScriptState_fingerprint()};
    return f.monsters&&f.position&&f.topology&&f.activation&&f.player&&f.script;
}
static void printState(const char* stage,const Context& c,const Fingerprints& f){
    const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
    printf("[CYDTEST] SUBTYPE10-STATE %s map=2 sprite=%u monsters=%08lx position=%08lx topology=%08lx activation=%08lx player=%08lx drops=%08lx script=%08lx target=%08lx\n",
        stage,(unsigned)c.sprite,(unsigned long)f.monsters,(unsigned long)f.position,
        (unsigned long)f.topology,(unsigned long)f.activation,(unsigned long)f.player,
        (unsigned long)f.drops,(unsigned long)f.script,(unsigned long)(target?hash(target,sizeof *target):0U));
}
static CydTestResult fail(const char* reason){
    printf("[CYDTEST] SUBTYPE10-BASELINE FAIL stage=%s\n",reason);
    return CYD_TEST_FAIL;
}
/* Legacy RNG layout stays in the C fixture; this adapter observes only
 * native owner fingerprints and the fixture result. */
static bool previewOrdinary(Context& c){
    const auto* turn=EspNativeGameplayMonsterTurn_view();
    if(!turn||!CydTestCrateRng_exact(0))return false;
    const auto turnBefore=*turn;
    unsigned misses=0;
    if(!CydTestCrateRng_previewSubtype10(c.sprite,c.monster.alternateAttack,
                                       &misses))return false;
    Fingerprints after{};
    const auto* current=EspNativeGameplayMonsterState_find(c.sprite);
    const auto* pos=EspNativeGameplayMonsterPosition_find(c.sprite);
    if(!CydTestCrateRng_exact(0)||!fingerprints(after)||
       memcmp(&after,&c.before,sizeof after)||
       !current||memcmp(current,&c.monster,sizeof c.monster)||
       !pos||memcmp(pos,&c.position,sizeof c.position)||
       memcmp(turn,&turnBefore,sizeof turnBefore))return false;
    printf("[CYDTEST] SUBTYPE10-PREVIEW PASS sprite=%u cases=6 attacks=2 ranged=2 deferred=2 misses=%u weapon=15 alt=toggle rng=exact world=exact boundary=reject probes=0 publication=no\n",
           (unsigned)c.sprite,misses);
    return true;
}
static CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c.mode=nextMode;
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    c.heapMin=c.largestMin=c.dmaMin=UINT32_MAX;sample(c);
    return CydTestLive_beginSubtype10Pair(&c.live,millis(),&c.tile,&c.sprite)?CYD_TEST_PASS:fail("pair");
}
static CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    sample(c);
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(EspNativeResidentGameplay_turnLampBusy()){
            const auto s=CydTestLive_service(&c.live);
            return s==CYD_TEST_FAIL?s:CYD_TEST_AGAIN;
        }
        const auto* v=EspPlayerView_view();
        const auto* m=EspNativeGameplayMonsterState_find(c.sprite);
        const auto* pos=EspNativeGameplayMonsterPosition_find(c.sprite);
        const auto* t=EspNativeGameplayMonsterTurn_view();
        uint8_t type=0,sub=0;
        if(c.sprite!=149U||!v||v->targetMapId!=2U||!m||m->subtype!=10U||!m->alive||
           !(m->param1&255U)||!pos||pos->tileIndex!=c.tile||!t||!t->active||
           !EspNativeGameplayMonsterActivation_isActive(c.sprite)||
           !EspNativeResidentGameplay_turnLampWorld()||
           !EspMapSpriteTopology_getEntity(c.sprite,&type,&sub,&c.link,&c.order)||
           type!=1U||sub!=10U||!c.order||
           (c.link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
             (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
           !EspMapSpriteTopology_getVisualState(c.sprite,&c.visual)||
           !fingerprints(c.before))return fail("admission");
        c.monster=*m;c.position=*pos;c.x=v->viewX;c.y=v->viewY;c.angle=v->viewAngle;
        c.turns=t->scheduledTurns;c.probes=t->attackProbes;
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return fail("sound");
        EspEntranceMusic_stopBeforeLoading();
        if(!CydTestCrateRng_begin())return fail("rng");
        c.rngOwned=true;
        /* An isolated player agility fixture, not a modified hit formula.
         * All possible 8-bit monster accuracies yield calcHit<255 here. */
        if(c.mode==2U){
            EspNativeGameplayPlayerState agile{};
            if(!EspNativeGameplayPlayerState_snapshot(&agile))return fail("agility-snapshot");
            agile.param2=(agile.param2&0xff00ffffU)|0x00ff0000U;
            if(!EspNativeGameplayPlayerState_restore(&agile)||
               !fingerprints(c.before))return fail("agility-fixture");
        }
        if(!previewOrdinary(c))return fail("ordinary-preview");
        const auto* pstate=EspNativeGameplayPlayerState_view();
        const auto* monsters=EspNativeGameplayMonsterState_view();
        const auto* ret=EspNativeGameplayMonsterRetaliation_view();
        if(!pstate||!monsters||!monsters->records||!ret||
           (pstate->param1&255U)!=30U||((pstate->param1>>16)&255U)!=0U||
           !(c.mode>=4U?CydTestCrateRng_armSubtype10Move(c.sprite,c.mode):
             c.mode?CydTestCrateRng_armSubtype10Refill(c.sprite,c.mode,&c.plannedDamage,&c.calcHit):
                     CydTestCrateRng_armSubtype10Attack(c.sprite,&c.plannedDamage,&c.calcHit)))
            return fail("live-attack-fixture");
        c.expectedDamage=c.mode==3U?0:c.plannedDamage;
        c.expectedPlayer=*pstate;
        c.expectedPlayer.param1=(c.expectedPlayer.param1&0xffffff00U)|
            (uint32_t)(30-c.expectedDamage);
        c.committedBefore=ret->committedAttacks;
        c.missesBefore=ret->committedMisses;
        c.expectedMonsters=2166136261U;
        for(unsigned i=0;i<monsters->count;++i){
            auto record=monsters->records[i];
            if(record.spriteIndex==c.sprite)record.alternateAttack^=1U;
            const auto* bytes=reinterpret_cast<const uint8_t*>(&record);
            for(unsigned j=0;j<sizeof record;++j)
                c.expectedMonsters=(c.expectedMonsters^bytes[j])*16777619U;
        }
        CydTestLcd_reset();
        printState("BEFORE",c,c.before);
        c.started=(uint32_t)esp_timer_get_time();
        if(!CydTestLive_queueWorldTap(&c.live,80,10,ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN,&c.seq))
            return fail("queue");
        c.phase=1U;
        if(c.mode>=4U){
            printf("[CYDTEST] SUBTYPE10-ARM PASS map=2 sprite=149 tile=268 active=1 seq=%lu turns=%lu rng=fixture-ranged-move source=bsp aiByte=217 closeByte=%u tieByte=2\n",
                (unsigned long)c.seq,(unsigned long)c.turns,c.mode==4U?37U:38U);
            return CYD_TEST_AGAIN;
        }
        const char* rngMode=c.mode==0U?"fixture-highroll-no-refill":c.mode==1U?"fixture-refill-hit":c.mode==2U?"fixture-refill-miss":"fixture-refill-rollback";
        printf("[CYDTEST] SUBTYPE10-ARM PASS map=2 sprite=%u tile=%u active=1 seq=%lu turns=%lu rng=%s source=bsp hitByte=%u calcHit=%ld expectedDamage=%ld\n",
            (unsigned)c.sprite,(unsigned)c.tile,(unsigned long)c.seq,(unsigned long)c.turns,rngMode,
            (unsigned)(c.mode==0U||c.mode==2U?255U:0U),(long)c.calcHit,(long)c.plannedDamage);
        return CYD_TEST_AGAIN;
    }
    const auto status=CydTestLive_service(&c.live);
    sample(c);
    if(status!=CYD_TEST_PASS)return status;
    uint32_t impactProbe=0U;uint16_t impactLogical=0U;uint8_t impactFrame=0U;
    if(EspNativePlayerPainVisual_impactInfo(DoomRPG_GetUpTimeMS(),
                                            &impactProbe,&impactLogical,&impactFrame)){
        if(!c.expectedDamage||impactProbe!=c.probes+1U||impactLogical!=187U||impactFrame>2U||
           EspNativePlayerPainVisual_impactRenderMode(impactLogical)!=7U)
            return fail("impact9-owner");
        if(!c.impactSeen)
            printf("[CYDTEST] SUBTYPE10-IMPACT PASS sprite=149 probe=%lu logical=187 mode=7 frame=%u witness=committed-lease\n",
                   (unsigned long)impactProbe,(unsigned)impactFrame);
        c.impactSeen=true;
    }
    const auto* t=EspNativeGameplayMonsterTurn_view();
    const auto* ret=EspNativeGameplayMonsterRetaliation_view();
    if(!t)return fail("turn");
    const bool rejected=EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe()==c.probes+1U;
    if(rejected&&c.mode!=3U)return fail("unexpected-replay-reject");
    if(t->scheduledTurns==c.turns||EspNativeGameplayInput_peek()->pending||
       EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayMonsterActiveSequence_isBusy()||
       (!rejected&&t->attackProbes>c.probes&&(!ret||ret->lastResolvedProbe<t->attackProbes)))
        return CYD_TEST_AGAIN;
    if(c.mode==3U){
        if(!rejected)return fail("missing-replay-reject");
        if(!c.rollbackAt){c.rollbackAt=millis();return CYD_TEST_AGAIN;}
        if((uint32_t)(millis()-c.rollbackAt)<1500U)return CYD_TEST_AGAIN;
    }
    const auto* v=EspPlayerView_view();
    const auto* m=EspNativeGameplayMonsterState_find(c.sprite);
    const auto* pos=EspNativeGameplayMonsterPosition_find(c.sprite);
    const auto* pstate=EspNativeGameplayPlayerState_view();
    uint8_t type=0,sub=0,visual=0;uint16_t link=0,order=0;
    Fingerprints after{};CydTestLcdSnapshot lcd{};
    const int cursor=CydTestCrateRng_next();
    if(c.mode>=4U){
        auto expected=c.monster;expected.alternateAttack^=1U;
        if(t->scheduledTurns!=c.turns+1U||!v||v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
           v->destX!=c.x||v->destY!=c.y||v->destAngle!=c.angle||!pstate||
           memcmp(pstate,&c.expectedPlayer,sizeof c.expectedPlayer)||!m||memcmp(m,&expected,sizeof expected)||
           !pos||pos->tileIndex==c.tile||pos->worldX!=(pos->tileIndex%32U)*64U+32U||
           pos->worldY!=(pos->tileIndex/32U)*64U+32U||
           !CydTestCrateRng_subtype10MoveResult(c.sprite,pos->tileIndex)||
           !EspNativeGameplayMonsterMovementPublish_isProjected(c.sprite)||
           !EspNativeGameplayMonsterActivation_isActive(c.sprite)||
           !EspMapSpriteTopology_getEntity(c.sprite,&type,&sub,&link,&order)||type!=1U||sub!=10U||
           (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=pos->tileIndex||
           (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
             (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||!order||
           !EspMapSpriteTopology_getVisualState(c.sprite,&visual)||visual!=c.visual||
           !fingerprints(after)||after.monsters!=c.expectedMonsters||after.script!=c.before.script||
           after.activation!=c.before.activation||after.drops!=c.before.drops||
           !ret||ret->committedAttacks!=c.committedBefore||ret->committedMisses!=c.missesBefore||
           t->attackProbes!=c.probes||c.impactSeen||cursor!=10||
           !CydTestFixture_matchesResidentRuntime(&c.live.source)||!CydTestLcd_snapshot(lcd)||!lcd.frames||
           !EspNativeResidentGameplay_turnLampWorld())return fail("ranged-move-state");
        printState("AFTER",c,after);
        printf("[CYDTEST] SUBTYPE10-MOVE PASS map=2 sprite=149 seq=%lu turns=%lu->%lu sourceTile=268 destTile=%u aiByte=217 closeByte=%u targetX=%u targetY=544 mask=fb87 tieByte=2 rngBytes=10 memberBytes=4 probes=0 player=exact monsters=exact link=destination projected=yes visual=exact immutable=1 prefix=5 suffix=not-executed lcdFrames=%lu heapMin=%lu largestMin=%lu dmaMin=%lu\n",
               (unsigned long)c.seq,(unsigned long)c.turns,(unsigned long)t->scheduledTurns,
               (unsigned)pos->tileIndex,c.mode==4U?37U:38U,c.mode==4U?864U:800U,
               (unsigned long)lcd.frames,(unsigned long)c.heapMin,(unsigned long)c.largestMin,(unsigned long)c.dmaMin);
        c.phase=2U;return CYD_TEST_PASS;
    }
    const int expectedCursor=c.mode==0U?17:c.mode==3U?126:9;
    const int rngBytes=c.mode==3U?7:17;
    auto expectedMonster=c.monster;expectedMonster.alternateAttack^=1U;
    if(t->scheduledTurns!=c.turns+1U||!v||v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
       v->destX!=c.x||v->destY!=c.y||v->destAngle!=c.angle||!pstate||!(pstate->param1&255U)||
       !m||memcmp(m,&expectedMonster,sizeof expectedMonster)||!pos||memcmp(pos,&c.position,sizeof c.position)||
       !EspNativeGameplayMonsterActivation_isActive(c.sprite)||
       !EspMapSpriteTopology_getEntity(c.sprite,&type,&sub,&link,&order)||type!=1U||sub!=10U||
       link!=c.link||order!=c.order||!EspMapSpriteTopology_getVisualState(c.sprite,&visual)||visual!=c.visual||
       cursor!=expectedCursor||!CydTestCrateRng_exact(cursor)||!fingerprints(after)||after.script!=c.before.script||
       after.monsters!=c.expectedMonsters||after.activation!=c.before.activation||
       after.drops!=c.before.drops||memcmp(pstate,&c.expectedPlayer,sizeof c.expectedPlayer)||
       !ret||ret->committedAttacks!=c.committedBefore+(c.mode==3U?0U:1U)||
       ret->lastAttackerSpriteIndex!=c.sprite||
       (c.mode==3U?ret->lastResolvedProbe>=c.probes+1U:ret->lastResolvedProbe!=c.probes+1U)||
       t->attackProbes!=c.probes+1U||ret->renderRollbacks||
       ret->committedMisses!=c.missesBefore+(c.expectedDamage==0&&c.mode!=3U?1U:0U)||
       c.impactSeen!=(c.expectedDamage!=0)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source)||!CydTestLcd_snapshot(lcd)||
       !EspNativeResidentGameplay_turnLampWorld())return fail("baseline-state");
    if(!CydTestCrateRng_subtype10CheckReplay(c.mode))return fail("replay-hidden-exact");
    if(c.mode)
        printf("[CYDTEST] SUBTYPE10-REPLAY PASS sprite=149 mode=%u probe=%lu refill=real hidden=exact table=exact prefix=retained suffix=%s cursor=%d tail=%s delayMs=%u\n",
               c.mode,(unsigned long)(c.probes+1U),c.mode==3U?"rollback":"commit",cursor,
               c.mode==3U?"none":"fixture7",c.mode==3U?1500U:0U);
    printState("AFTER",c,after);
    printf("[CYDTEST] SUBTYPE10-LIVE PASS map=2 sprite=%u seq=%lu turns=%lu->%lu target=alternate-only position=exact link=exact visual=exact active=1 immutable=1 queue=empty rngBytes=%d probes=%lu elapsedUs=%lu heapMin=%lu largestMin=%lu dmaMin=%lu lcdFrames=%lu lcdBytes=%lu audio=not-serviced checkpoint=none weapon=15 damage=%ld hpBefore=30 hpAfter=%u altBefore=%u altAfter=%u player=exact monsters=exact impact9=%s misses=%u hitByte=%u calcHit=%ld outcome=%s\n",
        (unsigned)c.sprite,(unsigned long)c.seq,(unsigned long)c.turns,(unsigned long)t->scheduledTurns,
        rngBytes,(unsigned long)(t->attackProbes-c.probes),(unsigned long)((uint32_t)esp_timer_get_time()-c.started),
        (unsigned long)c.heapMin,(unsigned long)c.largestMin,(unsigned long)c.dmaMin,
        (unsigned long)lcd.frames,(unsigned long)lcd.bytes,(long)c.expectedDamage,
        (unsigned)(pstate->param1&255U),(unsigned)c.monster.alternateAttack,(unsigned)m->alternateAttack,
        c.impactSeen?"lease187":"none",(unsigned)(ret->committedMisses-c.missesBefore),
        (unsigned)(c.mode==0U||c.mode==2U?255U:0U),(long)c.calcHit,c.mode==3U?"rollback":"commit");
    c.phase=2U;
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.live);
    bool rngRestored=true,soundRestored=true;
    if(c.rngOwned)rngRestored=CydTestCrateRng_restore()!=0;
    if(c.soundOwned)soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&
        EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
    CydTestLcd_reset();
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=released&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);
    if(ok&&c.phase==2U){seen=true;nextMode=(c.mode+1U)%6U;}
    printf("[CYDTEST] LIVE-OWNER map=2 idle=%u root=retained soundRestored=%u rngRestored=%u heapBefore=%lu heapAfter=%lu\n",
        (unsigned)ok,(unsigned)soundRestored,(unsigned)rngRestored,(unsigned long)c.heapBefore,(unsigned long)after);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(subtype10Lazy, Context, owner, setup, step, teardown)
extern const CydTestSuite cydTestSubtype10Suite={
    "subtype10",1U,60000U,subtype10Lazy_setup,subtype10Lazy_step,subtype10Lazy_teardown,
    "SUBTYPE10",CYD_TEST_LIVE_GAMEPLAY,NULL
};
#endif
