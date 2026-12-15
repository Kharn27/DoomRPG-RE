#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "cyd_test_lcd.h"
#include "cyd_test_subtype10_diagonal.h"
#include "esp_native_subtype10_inactive_order.h"
#include "esp_native_subtype10_corpse.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_movement.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_retaliation.h"
/* C-only replay layout stays out of this C++ adapter. */
extern "C" uint32_t EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe(void);
extern "C" int EspNativeGameplayMonsterMovement_cydTestSubtype10Path(unsigned closeByte);
extern "C" int EspNativeGameplayMonsterMovement_cydTestSubtype10BlockedPath(void);
extern "C" int CydTestSubtype10_probeDeathProjection(void);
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
    EspNativeGameplayMonsterPositionSnapshot pathPositions;
    EspNativeGameplayPlayerState expectedPlayer;
    uint32_t expectedMonsters, committedBefore, missesBefore;
    int32_t expectedDamage, calcHit;
    Fingerprints before, terminalWorld;
    EspNativeSubtype10TerminalWitness initialTerminal;
    uint32_t holdSample, holdLcd;
    uint32_t blockedPlanned,blockedRollback;
    uint16_t blockedNextOrder;
    uint8_t holdRaster;
    uint32_t heapBefore,heapMin,largestMin,dmaMin,seq,turns,probes;
    uint32_t started,rollbackAt;
    unsigned mode,pathCount;
    int32_t plannedDamage;
    int32_t x,y,angle;
    uint16_t sprite,tile,link,order;
    uint8_t visual,phase;
    int soundBefore;
    bool soundOwned,rngOwned,impactSeen;
};
static void* owner;
static bool seen=false;
static unsigned nextMode=10U;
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
    const int ok=c.mode>=10U?CydTestLive_beginSubtype10Diagonal(&c.live,millis(),&c.tile,&c.sprite):
        c.mode>=6U?CydTestLive_beginSubtype10Path(&c.live,millis(),&c.tile,&c.sprite):
        CydTestLive_beginSubtype10Pair(&c.live,millis(),&c.tile,&c.sprite);
    return ok?CYD_TEST_PASS:fail("pair");
}
/* No scheduled turn here: capture the real activation order before
 * assigning RNG offsets for the next live movement transaction. */
/* P3b-a: reconstruct the fresh-map inactive order from actual native
 * roster/activation, then exercise controlled lifecycle and selection in
 * private scratch only. No claim about historical deaths or real corpses. */
struct P3bFixture {
    const EspNativeSubtype10InactiveOrder* order;
    uint16_t nearSprite,farSprite;
    int16_t x,y;
    unsigned reserved,blocked,unavailable;
};
static int p3bRead(void* context,uint16_t ordinal,EspNativeSubtype10CorpseCandidate* row){
    const auto& f=*static_cast<P3bFixture*>(context);
    if(ordinal>=f.order->count)return 0;
    const uint16_t sprite=f.order->sprites[ordinal];
    const bool near=sprite==f.nearSprite,far=sprite==f.farSprite;
    *row={sprite,(int16_t)(f.x+(near?64:far?128:0)),f.y,
        (uint8_t)(near||far),(uint8_t)(far&&f.reserved)};
    return 1;
}
static int p3bOccupied(void* context,int16_t x,int16_t y,uint16_t mask){
    const auto& f=*static_cast<P3bFixture*>(context);
    if(mask!=ESP_SUBTYPE10_CORPSE_MASK||y!=f.y||f.unavailable)return -1;
    return f.blocked&&x==f.x+128;
}
static bool p3bSelect(P3bFixture& f,EspNativeSubtype10CorpseResult expected,uint16_t sprite){
    uint16_t out=UINT16_MAX;
    return EspNativeSubtype10Corpse_select(f.x,f.y,f.order->count,p3bRead,p3bOccupied,&f,&out)==expected&&out==sprite;
}
static bool p3bOrderCensus(const EspNativeGameplayMonsterActivationSnapshot& a){
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* caster=EspNativeGameplayMonsterPosition_find(129U);
    if(!monsters||!monsters->records||monsters->count!=47U||
       monsters->sourceArenaFNV1a!=0xe1cc1826U||!caster||
       caster->worldX!=480U||caster->worldY!=1760U||
       a.activeOrderCount!=1U||a.activatedCount!=1U||a.activeOrder[0]!=129U)return false;
    EspNativeSubtype10InactiveOrder order{};
    for(unsigned i=0;i<monsters->count;++i){
        const auto& m=monsters->records[i];
        uint8_t type=0,sub=0;uint16_t link=0,linkOrder=0;
        if(!m.alive||(i&&m.spriteIndex<=monsters->records[i-1U].spriteIndex)||
           !EspMapSpriteTopology_getEntity(m.spriteIndex,&type,&sub,&link,&linkOrder)||
           type!=1U||sub!=m.subtype||!EspNativeGameplayMonsterPosition_find(m.spriteIndex)||
           !EspNativeSubtype10Inactive_append(&order,m.spriteIndex))return false;
    }
    if(!EspNativeSubtype10Inactive_remove(&order,129U)||order.count!=46U)return false;
    unsigned ordinal=0;
    for(unsigned i=0;i<monsters->count;++i){
        const uint16_t sprite=monsters->records[i].spriteIndex;
        if(sprite==129U){if(!EspNativeGameplayMonsterActivation_isActive(sprite))return false;}
        else if(EspNativeGameplayMonsterActivation_isActive(sprite)||
                ordinal>=order.count||order.sprites[ordinal++]!=sprite)return false;
    }
    if(ordinal!=46U)return false;
    const uint32_t initial=hash(&order,sizeof order);
    const uint16_t near=order.sprites[0],far=order.sprites[1];
    P3bFixture f{&order,near,far,480,1760,0,0,0};
    if(!p3bSelect(f,ESP_SUBTYPE10_CORPSE_FOUND,near)||
       !EspNativeSubtype10Inactive_remove(&order,near)||
       !EspNativeSubtype10Inactive_remove(&order,far)||
       !EspNativeSubtype10Inactive_append(&order,far)||
       !EspNativeSubtype10Inactive_append(&order,near)||
       order.count!=46U||order.sprites[44]!=far||order.sprites[45]!=near)return false;
    ordinal=0;
    for(unsigned i=0;i<monsters->count;++i){
        const uint16_t sprite=monsters->records[i].spriteIndex;
        if(sprite!=129U&&sprite!=near&&sprite!=far&&
           (ordinal>=44U||order.sprites[ordinal++]!=sprite))return false;
    }
    if(ordinal!=44U||!p3bSelect(f,ESP_SUBTYPE10_CORPSE_FOUND,far))return false;
    f.reserved=1;
    if(!p3bSelect(f,ESP_SUBTYPE10_CORPSE_FOUND,near))return false;
    f.reserved=0;f.blocked=1;
    if(!p3bSelect(f,ESP_SUBTYPE10_CORPSE_FOUND,near))return false;
    f.blocked=0;f.unavailable=1;
    if(!p3bSelect(f,ESP_SUBTYPE10_CORPSE_INVALID,UINT16_MAX))return false;
    const uint32_t reordered=hash(&order,sizeof order);
    if(initial==reordered||EspNativeSubtype10Inactive_append(&order,near)||
       EspNativeSubtype10Inactive_remove(&order,129U)||hash(&order,sizeof order)!=reordered)return false;
    printf("[CYDTEST] SUBTYPE10-P3B-ORDER PASS map=3 sprite=129 total=47 inactive=46 active=1 lifecycle=4 selection=5 rejects=2 near=%u far=%u initial=%08lx reordered=%08lx order=exact fixture=synthetic publication=no\n",
           (unsigned)near,(unsigned)far,(unsigned long)initial,(unsigned long)reordered);
    return true;
}
static CydTestResult pathCensus(Context& c){
    const auto* v=EspPlayerView_view();
    const auto* m=EspNativeGameplayMonsterState_find(c.sprite);
    const auto* pos=EspNativeGameplayMonsterPosition_find(c.sprite);
    const auto* turn=EspNativeGameplayMonsterTurn_view();
    EspNativeGameplayMonsterActivationSnapshot activation{};
    uint8_t type=0,sub=0,visual=0;uint16_t link=0,order=0;
    const bool diagonal=c.mode>=10U;
    const auto* witness=diagonal&&v?CydTestSubtype10Diagonal_find(v->destX,v->destY,v->destAngle):nullptr;
    if(diagonal&&!witness)return fail("diagonal-spawn-witness");
    c.x=diagonal?v->destX:480;c.y=diagonal?v->destY:1696;c.angle=diagonal?v->destAngle:192;
    if(c.sprite!=129U||c.tile!=871U||!v||v->targetMapId!=3U||
       v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
       v->destX!=c.x||v->destY!=c.y||v->destAngle!=c.angle||
       !m||!m->alive||m->subtype!=10U||!pos||pos->tileIndex!=871U||
       !turn||!turn->active||
       !EspMapSpriteTopology_getEntity(c.sprite,&type,&sub,&link,&order)||
       type!=1U||sub!=10U||!order||
       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
        (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
       (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=871U||
       !EspMapSpriteTopology_getVisualState(c.sprite,&visual)||
       !EspNativeGameplayMonsterActivation_snapshot(&activation)||
       !fingerprints(c.before)||!CydTestCrateRng_begin())return fail("path-admission");
    c.rngOwned=true;
    const auto savedView=*v;const auto savedTurn=*turn;
    const auto savedMonster=*m;const auto savedPosition=*pos;
    unsigned ordinal=0;
    const unsigned count=EspNativeGameplayMonsterActivation_count();
    if(count>ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER||
       count!=activation.activeOrderCount)return fail("path-order-count");
    for(unsigned i=0;i<count;++i){
        uint16_t sprite=0xffffU;
        if(!EspNativeGameplayMonsterActivation_getOrdered(i,&sprite))return fail("path-order");
        const auto* member=EspNativeGameplayMonsterState_find(sprite);
        const auto* position=EspNativeGameplayMonsterPosition_find(sprite);
        if(!member||!position)return fail("path-member");
        if(sprite==c.sprite){if(ordinal)return fail("path-duplicate");ordinal=i+1U;}
        printf("[CYDTEST] SUBTYPE10-PATH-MEMBER ordinal=%u sprite=%u subtype=%u tile=%u alive=%u\n",
               i+1U,(unsigned)sprite,(unsigned)member->subtype,(unsigned)position->tileIndex,(unsigned)member->alive);
    }
    printf("[SUBTYPE10] PATH-ACTIVATION count=%u ordinal=%u targetActive=%u spawn=%ld,%ld angle=%ld\n",
           count,ordinal,(unsigned)EspNativeGameplayMonsterActivation_isActive(c.sprite),(long)c.x,(long)c.y,(long)c.angle);
    if(!ordinal||!EspNativeGameplayMonsterActivation_isActive(c.sprite))return fail("path-activation-missing");
    if(diagonal&&count!=c.live.diagonalExpectedCount)return fail("diagonal-activation-census-drift");
    Fingerprints after{};
    if(!CydTestCrateRng_exact(0)||
       (diagonal?!EspNativeGameplayMonsterMovement_cydTestSubtype10Path(0U):
       (!EspNativeGameplayMonsterMovement_cydTestSubtype10Path(37U)||
        !EspNativeGameplayMonsterMovement_cydTestSubtype10Path(38U)))||
       (diagonal&&witness->tile==805U&&(!EspNativeGameplayMonsterMovement_cydTestSubtype10BlockedPath()||
        !p3bOrderCensus(activation)||!CydTestSubtype10_probeDeathProjection()))||
       !CydTestCrateRng_exact(0)||!fingerprints(after)||memcmp(&after,&c.before,sizeof after)||
       memcmp(v,&savedView,sizeof savedView)||memcmp(turn,&savedTurn,sizeof savedTurn)||
       memcmp(m,&savedMonster,sizeof savedMonster)||memcmp(pos,&savedPosition,sizeof savedPosition)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source)||
       EspNativeGameplayInput_peek()->pending||EspNativeGameplayMonsterActiveSequence_isBusy()||
       !EspNativeResidentGameplay_turnLampWorld())return fail("path-census");
    sample(c);
    printf("[CYDTEST] SUBTYPE10-PATH-CENSUS PASS map=3 sprite=129 ordinal=%u count=%u activation=%08lx world=exact rng=exact liveRng=0 turns=0 immutable=1 queue=empty heapMin=%lu largestMin=%lu dmaMin=%lu next=%s p3b=%s p3death=%s p3origin=%s\n",
           ordinal,count,(unsigned long)activation.stateFNV1a,(unsigned long)c.heapMin,
           (unsigned long)c.largestMin,(unsigned long)c.dmaMin,c.mode>=8U?"live":"none",diagonal&&witness->tile==805U?"required":"none",diagonal&&witness->tile==805U?"required":"none",diagonal&&witness->tile==805U?"required":"none");
    if(c.mode>=8U){
        uint16_t first=0;
        if(!EspNativeGameplayMonsterActivation_getOrdered(0,&first)||
           (diagonal?(ordinal!=count||!((count==1U&&first==129U)||(count==2U&&first==109U&&
                witness->tile%32U!=933U%32U&&witness->tile/32U!=933U/32U))):
            (count!=2U||ordinal!=2U||activation.stateFNV1a!=0x63eca921U))||
           !EspNativeGameplayMonsterPosition_snapshot(&c.pathPositions))
            return fail("path-live-cohort");
        c.pathCount=count;
        c.monster=*m;c.position=*pos;c.link=link;c.visual=visual;c.order=order;
        if(c.mode>=12U){
            const auto* movement=EspNativeGameplayMonsterMovement_view();
            const auto* topology=EspMapSpriteTopology_view();
            EspNativeSubtype10TerminalWitness terminal{};
            if(!witness||witness->tile!=805U||c.angle!=0||count!=1U||
               activation.stateFNV1a!=0xb42b578aU||!movement||!topology||
               EspNativeGameplayMonsterMovementPublish_isProjected(129U)||
               EspNativeSpriteRenderer_cydTestSubtype10Terminal(&terminal))
                return fail("blocked-live-admission");
            c.blockedPlanned=movement->plannedMoves;
            c.blockedRollback=movement->rollbackMoves;
            c.blockedNextOrder=topology->nextLinkOrder;
        }
        c.turns=turn->scheduledTurns;c.probes=turn->attackProbes;
        const auto* monsters=EspNativeGameplayMonsterState_view();
        c.expectedMonsters=2166136261U;
        for(unsigned i=0;i<monsters->count;++i){
            auto record=monsters->records[i];
            if(record.spriteIndex==129U)record.alternateAttack^=1U;
            const auto* bytes=reinterpret_cast<const uint8_t*>(&record);
            for(unsigned j=0;j<sizeof record;++j)c.expectedMonsters=(c.expectedMonsters^bytes[j])*16777619U;
        }
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return fail("path-sound");
        EspEntranceMusic_stopBeforeLoading();
        if(!(c.mode>=12U?CydTestCrateRng_armSubtype10BlockedPath():
             CydTestCrateRng_armSubtype10Path(c.mode>=10U?0U:c.mode==8U?37U:38U)))return fail("path-arm");
        CydTestLcd_reset();
        if(!CydTestLive_queueWorldTap(&c.live,80,10,ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN,&c.seq))
            return fail("path-queue");
        if(c.mode>=12U)
            printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE-ARM PASS sprite=129 seq=%lu turns=%lu altBefore=%u occupancy=3\n",
                (unsigned long)c.seq,(unsigned long)c.turns,(unsigned)c.monster.alternateAttack);
        else
            printf("[CYDTEST] SUBTYPE10-PATH-LIVE-ARM PASS close=%u seq=%lu turns=%lu terminal=%s\n",
               c.mode>=10U?0U:c.mode==8U?37U:38U,(unsigned long)c.seq,(unsigned long)c.turns,c.mode>=10U?"expiry":"none");
        c.phase=1U;
        return CYD_TEST_AGAIN;
    }
    c.phase=2U;
    return CYD_TEST_PASS;
}
static CydTestResult blockedLive(Context& c){
    const auto* t=EspNativeGameplayMonsterTurn_view();
    if(!t)return fail("blocked-turn");
    if(t->scheduledTurns==c.turns||EspNativeGameplayInput_peek()->pending||
       EspNativeResidentGameplay_turnLampBusy()||EspNativeGameplayMonsterActiveSequence_isBusy())
        return CYD_TEST_AGAIN;
    const auto* m=EspNativeGameplayMonsterState_find(129U);
    const auto* pos=EspNativeGameplayMonsterPosition_find(129U);
    const auto* positions=EspNativeGameplayMonsterPosition_view();
    const auto* v=EspPlayerView_view();
    const auto* movement=EspNativeGameplayMonsterMovement_view();
    const auto* topology=EspMapSpriteTopology_view();
    auto expected=c.monster;expected.alternateAttack^=1U;
    auto world=c.before;world.monsters=c.expectedMonsters;
    Fingerprints after{};CydTestLcdSnapshot lcd{};
    EspNativeSubtype10TerminalWitness terminal{};
    uint8_t type=0,sub=0,visual=0;uint16_t link=0,order=0,first=0;
    if(t->scheduledTurns!=c.turns+1U||t->attackProbes!=c.probes||
       !m||memcmp(m,&expected,sizeof expected)||!pos||memcmp(pos,&c.position,sizeof c.position)||
       !positions||positions->count!=c.pathPositions.count||
       !v||v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
       v->destX!=c.x||v->destY!=c.y||v->destAngle!=c.angle||
       !movement||movement->plannedMoves!=c.blockedPlanned||
       movement->rollbackMoves!=c.blockedRollback||!topology||
       topology->nextLinkOrder!=c.blockedNextOrder||
       !EspMapSpriteTopology_getEntity(129U,&type,&sub,&link,&order)||
       type!=1U||sub!=10U||link!=c.link||order!=c.order||
       !EspMapSpriteTopology_getVisualState(129U,&visual)||visual!=c.visual||
       EspNativeGameplayMonsterMovementPublish_isProjected(129U)||
       EspNativeSpriteRenderer_cydTestSubtype10Terminal(&terminal)||
       !CydTestCrateRng_subtype10MoveResult(129U,871U)||
       !fingerprints(after)||memcmp(&after,&world,sizeof world)||
       EspNativeGameplayMonsterActivation_count()!=1U||
       !EspNativeGameplayMonsterActivation_getOrdered(0,&first)||first!=129U||
       !CydTestFixture_matchesResidentRuntime(&c.live.source)||!CydTestLcd_snapshot(lcd)||!lcd.frames)
        return fail("blocked-live-state");
    for(unsigned i=0;i<positions->count;++i)
        if(memcmp(&positions->records[i],&c.pathPositions.records[i],sizeof positions->records[i]))
            return fail("blocked-live-position");
    printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE PASS map=3 sprite=129 seq=%lu turns=%lu->%lu source=871 dest=871 altBefore=%u altAfter=%u rngBytes=1 probes=0 player=exact monsters=exact positions=exact topology=exact order=exact activation=exact projected=no terminal=none immutable=1 queue=empty lcdFrames=%lu\n",
        (unsigned long)c.seq,(unsigned long)c.turns,(unsigned long)t->scheduledTurns,
        (unsigned)c.monster.alternateAttack,(unsigned)m->alternateAttack,(unsigned long)lcd.frames);
    c.phase=2U;return CYD_TEST_PASS;
}
static CydTestResult pathLive(Context& c){
    if(c.mode>=12U)return blockedLive(c);
    const auto* t=EspNativeGameplayMonsterTurn_view();
    if(!t)return fail("path-turn");
    if(t->scheduledTurns==c.turns||EspNativeGameplayInput_peek()->pending||
       EspNativeResidentGameplay_turnLampBusy()||EspNativeGameplayMonsterActiveSequence_isBusy())
        return CYD_TEST_AGAIN;
    const auto* m=EspNativeGameplayMonsterState_find(129U);
    const auto* pos=EspNativeGameplayMonsterPosition_find(129U);
    const auto* v=EspPlayerView_view();
    const auto* positions=EspNativeGameplayMonsterPosition_view();
    const int prefix=CydTestCrateRng_subtype10PathPrefix();
    const auto* witness=c.mode>=10U?CydTestSubtype10Diagonal_find(c.x,c.y,c.angle):nullptr;
    if(c.mode>=10U&&!witness)return fail("diagonal-final-witness");
    const unsigned dest=witness?witness->dest:903U;
    auto expected=c.monster;expected.alternateAttack^=1U;
    uint8_t type=0,sub=0,visual=0;uint16_t link=0,order=0;
    Fingerprints after{};CydTestLcdSnapshot lcd{};
    if(t->scheduledTurns!=c.turns+1U||t->attackProbes!=c.probes||
       !m||memcmp(m,&expected,sizeof expected)||!pos||pos->tileIndex!=dest||
       pos->worldX!=(dest%32U)*64U+32U||pos->worldY!=(dest/32U)*64U+32U||!v||v->viewX!=c.x||
       v->viewY!=c.y||v->viewAngle!=c.angle||v->destX!=c.x||v->destY!=c.y||v->destAngle!=c.angle||
       !EspMapSpriteTopology_getEntity(129U,&type,&sub,&link,&order)||type!=1U||sub!=10U||!order||
       link!=((c.link&~ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)|dest)||
       !EspMapSpriteTopology_getVisualState(129U,&visual)||visual!=c.visual||
       !EspNativeGameplayMonsterMovementPublish_isProjected(129U)||
       !CydTestCrateRng_subtype10MoveResult(129U,dest)||prefix<0||prefix>1||(c.pathCount==1U&&prefix!=0)||
       !positions||positions->count!=c.pathPositions.count||
       !fingerprints(after)||after.monsters!=c.expectedMonsters||after.player!=c.before.player||
       after.drops!=c.before.drops||after.script!=c.before.script||
       !CydTestFixture_matchesResidentRuntime(&c.live.source)||!CydTestLcd_snapshot(lcd)||!lcd.frames)
        return fail("path-live-state");
    unsigned cohortDest=0;
    for(unsigned i=0;i<positions->count;++i){
        const auto& old=c.pathPositions.records[i];const auto& now=positions->records[i];
        if(old.spriteIndex!=now.spriteIndex)return fail("path-position-order");
        if(old.spriteIndex==129U)continue;
        if(old.spriteIndex==109U){
            cohortDest=now.tileIndex;
            const int dx=(int)now.worldX-old.worldX,dy=(int)now.worldY-old.worldY;
            if(old.tileIndex!=933U||(prefix==0?memcmp(&old,&now,sizeof old)!=0:
                (abs(dx)+abs(dy)!=64||(dx!=0&&dy!=0)||!EspNativeGameplayMonsterMovementPublish_isProjected(109U))))
                return fail("path-cohort-position");
        }else if(memcmp(&old,&now,sizeof old))return fail("path-other-position");
    }
    uint16_t first=0,second=0;
    if(!cohortDest||EspNativeGameplayMonsterActivation_count()!=c.pathCount||!EspNativeGameplayMonsterActivation_getOrdered(0,&first)||
       (c.pathCount==1U?first!=129U:
        (!EspNativeGameplayMonsterActivation_getOrdered(1,&second)||first!=109U||second!=129U)))
        return fail("path-activation-prefix");
    if(c.mode>=10U&&c.phase==1U){
        EspNativeSubtype10TerminalWitness w{};
        const uint32_t delay=4000U+8U*(129U&255U);
        if(!EspNativeSpriteRenderer_cydTestSubtype10Terminal(&w)||
           !w.active||!w.committed||w.sprite!=129U||w.state.frameTime!=1U||
           (w.beforePose!=0U&&w.beforePose!=3U)||
           w.initialPose!=(w.beforePose==0U?3U:0U)||w.state.pose!=w.initialPose||
           w.state.phase!=(129U&255U)||w.state.dueMs-w.startedMs!=delay||
           w.startedMs-w.sourceMs>=delay||w.selected>1U||w.rasterized>1U||
           (w.selected?(w.selectedPose!=w.initialPose||
                       w.selectedMs-w.startedMs>delay):
                      (w.selectedMs!=0U||w.selectedPose!=0U||w.rasterized)))
            return fail("terminal-state");
        printf("[CYDTEST] SUBTYPE10-TERMINAL PASS sprite=129 before=%u pose=%u frameTime=%u phase=%u delay=%lu sourceMs=%lu startedMs=%lu dueMs=%lu selected=%u selectedMs=%lu selectedPose=%u raster=%u committed=1 rng=unchanged\n",
            (unsigned)w.beforePose,(unsigned)w.initialPose,(unsigned)w.state.frameTime,
            (unsigned)w.state.phase,(unsigned long)delay,(unsigned long)w.sourceMs,
            (unsigned long)w.startedMs,(unsigned long)w.state.dueMs,(unsigned)w.selected,
            (unsigned long)w.selectedMs,(unsigned)w.selectedPose,(unsigned)w.rasterized);
        if(!w.selected)return fail("terminal-not-selected");
        c.initialTerminal=w;c.terminalWorld=after;c.phase=3U;
        return CYD_TEST_AGAIN;
    }
    if(c.mode>=10U){
        const auto& initial=c.initialTerminal;
        const uint32_t delay=4000U+8U*initial.state.phase;
        const uint32_t now=(uint32_t)(esp_timer_get_time()/1000LL);
        const uint32_t elapsed=now-initial.startedMs;
        if(memcmp(&after,&c.terminalWorld,sizeof after))return fail("terminal-idle-world");
        if(c.phase!=3U&&c.phase!=4U)return fail("terminal-expiry-phase");
        const bool hold=c.phase==3U;
        if(hold?elapsed<1000U:elapsed<=delay)return CYD_TEST_AGAIN;
        if(hold?elapsed>=delay:elapsed>delay+2000U)return fail("terminal-expiry-timeout");
        EspNativeSubtype10TerminalWitness pre{},w{};
        CydTestLcdSnapshot painted{};
        if(!EspNativeSpriteRenderer_cydTestSubtype10Terminal(&pre)||
           pre.state.pose!=initial.initialPose||pre.state.dueMs!=initial.state.dueMs||
           !CydTestLive_redrawSubtype10Terminal(&c.live)||
           !EspNativeSpriteRenderer_cydTestSubtype10Terminal(&w)||
           !w.active||!w.committed||w.sprite!=129U||!w.lastSelected||
           w.state.frameTime!=1U||w.state.phase!=initial.state.phase||
           w.lastPose!=w.state.pose||w.lastRaster>1U||
           w.lastSelectedMs-initial.startedMs>delay+2000U||
           !fingerprints(after)||memcmp(&after,&c.terminalWorld,sizeof after)||
           !CydTestCrateRng_subtype10MoveResult(129U,dest)||
           t->scheduledTurns!=c.turns+1U||t->attackProbes!=c.probes||
           EspNativeGameplayInput_peek()->pending||EspNativeGameplayMonsterActiveSequence_isBusy()||
           !CydTestLcd_snapshot(painted)||painted.frames<=lcd.frames)
            return fail("terminal-expiry-redraw");
        if(hold){
            if(w.lastSelectedMs-initial.startedMs<1000U||
               w.lastSelectedMs-initial.startedMs>delay||
               w.state.pose!=initial.initialPose||w.state.dueMs!=initial.state.dueMs)
                return fail("terminal-hold");
            c.holdSample=w.lastSelectedMs;c.holdRaster=w.lastRaster;
            c.holdLcd=painted.frames;c.phase=4U;
            printf("[CYDTEST] SUBTYPE10-TERMINAL-HOLD PASS sprite=129 pose=%u sampleMs=%lu dueMs=%lu raster=%u lcdBefore=%lu lcdAfter=%lu world=exact rng=exact turns=unchanged\n",
                (unsigned)w.state.pose,(unsigned long)c.holdSample,
                (unsigned long)w.state.dueMs,(unsigned)c.holdRaster,
                (unsigned long)lcd.frames,(unsigned long)c.holdLcd);
            return CYD_TEST_AGAIN;
        }
        if(w.lastSelectedMs-initial.startedMs<=delay||
           w.state.pose!=3U-initial.initialPose||
           w.state.dueMs-w.lastSelectedMs!=delay||
           lcd.frames<c.holdLcd)return fail("terminal-expiry");
        printf("[CYDTEST] SUBTYPE10-TERMINAL-EXPIRY PASS sprite=129 before=%u pose=%u sampleMs=%lu oldDueMs=%lu newDueMs=%lu delay=%lu frameTime=1 raster=%u lcdBefore=%lu lcdAfter=%lu world=exact rng=exact turns=unchanged\n",
            (unsigned)initial.initialPose,(unsigned)w.state.pose,
            (unsigned long)w.lastSelectedMs,(unsigned long)initial.state.dueMs,
            (unsigned long)w.state.dueMs,(unsigned long)delay,(unsigned)w.lastRaster,
            (unsigned long)lcd.frames,(unsigned long)painted.frames);
        lcd=painted;
    }
    printf("[CYDTEST] SUBTYPE10-PATH-LIVE PASS map=3 sprite=129 close=%u seq=%lu turns=%lu->%lu source=871 dest=%u cohortDest=%u cohortRng=%d memberRng=%u rngBytes=%d probes=0 player=exact monsters=exact positions=exact link=destination projected=yes visual=exact immutable=1 queue=empty lcdFrames=%lu\n",
           c.mode>=10U?0U:c.mode==8U?37U:38U,(unsigned long)c.seq,(unsigned long)c.turns,
           (unsigned long)t->scheduledTurns,dest,cohortDest,prefix,c.mode>=10U?2U:4U,prefix+(c.mode>=10U?2:4),(unsigned long)lcd.frames);
    c.phase=2U;return CYD_TEST_PASS;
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
        if(c.mode>=6U)return pathCensus(c);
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
        if(c.mode==2U||c.mode==5U){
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
           !(c.mode>=4U?CydTestCrateRng_armSubtype10Move(c.sprite,c.mode,&c.plannedDamage,&c.calcHit):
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
            printf("[CYDTEST] SUBTYPE10-ARM PASS map=2 sprite=149 tile=268 active=1 seq=%lu turns=%lu rng=fixture-fallback-%s source=bsp aiByte=217 closeByte=37 hitByte=%u calcHit=%ld expectedDamage=%ld\n",
                (unsigned long)c.seq,(unsigned long)c.turns,c.mode==4U?"hit":"miss",
                c.mode==4U?0U:255U,(long)c.calcHit,(long)c.plannedDamage);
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
    if(c.mode>=8U)return pathLive(c);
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
    const int expectedCursor=c.mode>=4U?11:c.mode==0U?17:c.mode==3U?126:9;
    const int rngBytes=c.mode>=4U?11:c.mode==3U?7:17;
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
    if(c.mode>=4U){
        if(!CydTestCrateRng_subtype10MoveResult(c.sprite,c.tile)||
           EspNativeGameplayMonsterMovementPublish_isProjected(c.sprite))
            return fail("fallback-prefix");
        printf("[CYDTEST] SUBTYPE10-FALLBACK PASS sprite=149 probe=%lu tile=268 targetX=864 targetY=544 mask=fb87 aiByte=217 closeByte=37 visitCount=0 prefixBytes=3 combatBytes=2 tieRng=0 aiReroll=no prefix=5 suffix=not-executed rng=exact\n",
            (unsigned long)(c.probes+1U));
    }else if(!CydTestCrateRng_subtype10CheckReplay(c.mode))return fail("replay-hidden-exact");
    if(c.mode&&c.mode<4U)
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
        (unsigned)(c.mode==0U||c.mode==2U||c.mode==5U?255U:0U),(long)c.calcHit,c.mode==3U?"rollback":"commit");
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
    if(ok&&c.phase==2U){seen=true;nextMode=(c.mode+1U)%14U;}
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained soundRestored=%u rngRestored=%u heapBefore=%lu heapAfter=%lu\n",
        c.mode>=6U?3U:2U,(unsigned)ok,(unsigned)soundRestored,(unsigned)rngRestored,(unsigned long)c.heapBefore,(unsigned long)after);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(subtype10Lazy, Context, owner, setup, step, teardown)
extern const CydTestSuite cydTestSubtype10Suite={
    "subtype10",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SUBTYPE10",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(subtype10Lazy)
};
#endif
