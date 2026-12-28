/* PERF-GAME active OWNER deterministic host oracle.
 * Compile the actual esp_native_gameplay_monster_active_sequence.c, not a
 * hand-copied scheduling model. Mock only external world/AI side effects.
 * World rules/geometry still require real CYD + separate parity coverage. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_root_state.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_movement.h"
#include "esp_native_gameplay_monster_movement_probe.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_world.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_frame.h"
#include "esp_player_view_state.h"

enum { MAX_MEMBERS=32, BASE_SPRITE=40 };
static EspNativeGameplayMonsterTurnView turn;
static EspNativeGameplayMonsterRetaliationView retaliation;
static EspNativeGameplayMonsterRecord monsters[MAX_MEMBERS];
static EspNativeGameplayMonsterPositionRecord position[MAX_MEMBERS];
static EspNativeGameplayMonsterView monsterView;
static EspNativeGameplayMonsterPositionView positionView;
static EspNativeSubtype10DeathOrigins origins;
static unsigned orderedReads;
static uint16_t order[MAX_MEMBERS];
static uint16_t tiles[MAX_MEMBERS];
static uint8_t visited[MAX_MEMBERS];
static uint8_t events[MAX_MEMBERS];
static unsigned count, prefix, eventCount, movementCount, primeCount;
static unsigned selected, released, getOrderedFailAt;
static unsigned publishFault, retaliationMissing, doorHeld, playerDead, moveAttackMember;
static uint32_t actualRng, actualHash, actualDraws, deniedProbes;
static EspNativeRootOwners_t root;
static EspPlayerViewState player;

static uint32_t nextRand(uint32_t state) {
    return state * 1664525U + 1013904223U;
}
static void appendEvent(uint8_t code,unsigned i) {
    assert(eventCount<MAX_MEMBERS);
    events[eventCount++]=code;
    actualHash=(actualHash ^ ((uint32_t)code*257U+i))*16777619U;
}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void) {
    return &turn;
}
const EspNativeGameplayMonsterRetaliationView* EspNativeGameplayMonsterRetaliation_view(void) {
    return retaliationMissing?NULL:&retaliation;
}
uint32_t EspNativeGameplayMonsterActivation_count(void) {return count;}
int EspNativeGameplayMonsterActivation_getOrdered(uint32_t i,uint16_t* sprite) {
    ++orderedReads;
    if(i>=count || i==getOrderedFailAt || sprite==NULL) return 0;
    *sprite=order[i];return 1;
}
int EspNativeGameplayMonsterActivation_currentOrder(uint32_t arena,
    const uint16_t** sprites,uint32_t* n){
    if(arena!=turn.sourceArenaFNV1a||!sprites||!n)return 0;
    *sprites=order;*n=count;return 1;
}
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void){
    return &monsterView;
}
int EspNativeGameplayMonsterPosition_borrow(uint32_t arena,
    const EspNativeGameplayMonsterPositionView** out){
    if(arena!=positionView.sourceArenaFNV1a||!out)return 0;
    *out=&positionView;return 1;
}
const EspNativeSubtype10DeathOrigins* EspNativeSubtype10World_quiescentDeathOrigins(uint32_t arena){
    return arena==turn.sourceArenaFNV1a?&origins:NULL;
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t id) {
    if(id<BASE_SPRITE || id>=BASE_SPRITE+MAX_MEMBERS) return NULL;
    return &monsters[id-BASE_SPRITE];
}
void EspNativeGameplayMonsterActivation_selectOnly(uint16_t id) {selected=id;}
void EspNativeGameplayMonsterActivation_clearSelection(void) {selected=UINT16_MAX;}
void EspNativeGameplayMonsterActivation_overrideTurnCounters(uint32_t m,uint32_t n) {(void)m;(void)n;}
void EspNativeGameplayMonsterActivation_clearTurnCounterOverride(void) {}
void EspNativeGameplayMonsterMovement_service(struct DoomRPG_s* r) {(void)r; ++primeCount;}
int EspNativeGameplayPlayerDeath_isActive(void) {return (int)playerDead;}
int EspNativeDoorAnimator_isHoldingDeferredClose(void) {return (int)doorHeld;}
uint8_t EspNativeDoorAnimator_deferredCloseCount(void) {return (uint8_t)doorHeld;}
uint8_t EspNativeDoorAnimator_releaseDeferredCloses(void) {
    const uint8_t held=(uint8_t)doorHeld;
    ++released;doorHeld=0U;return held;
}
EspNativeRootOwners_t* EspNativeRootOwners_live(void) {return &root;}
const EspPlayerViewState* EspPlayerView_view(void) {return &player;}
int EspNativeGameplayFrame_renderTurn(struct Render_s* r,uint8_t angle,
                                     EspNativeGameplayFrameStats* out) {
    (void)r;(void)angle;(void)out;return 1;
}
int EspNativeGameplayMonsterCombat_tryReviveNearby(uint16_t sprite){(void)sprite;return 0;}
EspNativeGameplayMonsterMemberProbeStatus
EspNativeGameplayMonsterTurn_probeActiveMember(struct DoomRPG_s* r,uint16_t id) {
    unsigned i=(unsigned)(id-BASE_SPRITE);
    (void)r;
    assert(i<prefix && monsters[i].alive);
    assert(visited[i]==0U);
    visited[i]=1U;
    actualRng=nextRand(actualRng);++actualDraws;
    if(i%4U==0U) {
        if(publishFault!=3U)turn.attackProbes+=publishFault==1U?2U:1U;
        turn.lastAttackerSpriteIndex=publishFault==2U?(uint16_t)(id+1U):id;
        appendEvent('A',i);
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED;
    }
    return i%4U==1U ? ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE :
                         ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK;
}
int EspNativeGameplayMonsterMovementProbe_serviceMember(
    struct DoomRPG_s* r,const char* trigger,uint8_t* committed) {
    unsigned i;
    (void)r;(void)trigger;
    assert(selected>=BASE_SPRITE && selected<BASE_SPRITE+prefix);
    i=(unsigned)(selected-BASE_SPRITE);
    ++movementCount;
    actualRng=nextRand(actualRng);++actualDraws;
    /* A rejected move publishes no topology; the probe rollback is exact. */
    if(i%6U==3U) {
        *committed=0U;
    } else {
        ++tiles[i];
        *committed=1U;
    }
    appendEvent((i%4U==1U)?'R':'M',i);
    if(i==moveAttackMember){
        ++turn.attackProbes;
        turn.lastAttackerSpriteIndex=(uint16_t)selected;
    }
    return 1;
}
static void start(unsigned n,uint32_t arena,int known) {
    unsigned i;
    const uint32_t previous=EspNativeSubtype10World_boundArena();
    if(previous)assert(EspNativeSubtype10World_retire(previous));
    memset(&monsterView,0,sizeof monsterView);
    memset(&positionView,0,sizeof positionView);
    memset(&origins,0,sizeof origins);
    memset(position,0,sizeof position);
    memset(&turn,0,sizeof(turn));
    memset(&retaliation,0,sizeof(retaliation));
    memset(monsters,0,sizeof(monsters));
    memset(visited,0,sizeof(visited));
    memset(tiles,0,sizeof(tiles));
    memset(events,0,sizeof(events));
    eventCount=movementCount=primeCount=released=actualDraws=deniedProbes=0U;
    selected=UINT16_MAX;publishFault=retaliationMissing=doorHeld=playerDead=0U;
    moveAttackMember=UINT16_MAX;
    getOrderedFailAt=UINT16_MAX;orderedReads=0U;
    actualRng=0x12345678U;actualHash=2166136261U;
    prefix=count=n;
    for(i=0;i<=n;i++) {
        order[i]=(uint16_t)(BASE_SPRITE+i);
        monsters[i].spriteIndex=order[i];
        monsters[i].alive=1U;
        monsters[i].defTile=(uint16_t)i;
        position[i].spriteIndex=order[i];
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
        monsters[i].subtype=(uint8_t)(i%7U==2U?10U:4U);
        tiles[i]=(uint16_t)(100U+i);
    }
    monsterView.records=monsters;monsterView.count=n+1U;monsterView.sourceArenaFNV1a=arena;
    positionView.records=position;positionView.count=n+1U;positionView.sourceArenaFNV1a=arena;
    positionView.active=1U;
    if(known)
        assert(EspNativeSubtype10World_beginFreshMap(arena,n+1U,&monsterView,&positionView,&origins,order,n-1U));
    for(i=0;i<n;i++)if(i%9U==5U){
        monsters[i].alive=0U;
        assert(EspNativeSubtype10DeathOrigin_write(&origins,(uint16_t)i,ESP_SUBTYPE10_DEATH_NORMAL));
        if(known)
            assert(EspNativeSubtype10World_recordCommittedDeath(order[i],0U,&monsterView,&positionView,
                &origins,order,n-1U)==ESP_MONSTER_DEATH_HISTORY_COMMITTED);
    }
    if(!known)
        assert(EspNativeSubtype10World_beginLegacyLoad(arena,n+1U,&monsterView,&positionView));
    turn.sourceArenaFNV1a=arena;
    turn.active=1U;
    retaliation.active=1U;retaliation.sourceArenaFNV1a=arena;
    /* A fresh arena causes a reset/prime without creating an enemy turn. */
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
    turn.noAttackTurns=1U;
    turn.lastReason=ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE;
}
static void checkOracle(unsigned originalCount,int abortedAt) {
    uint32_t refRng=0x12345678U, refHash=2166136261U;
    unsigned i, expected=0U, expectedMoves=0U, expectedDraws=0U;
    for(i=0;i<originalCount;i++) {
        uint8_t code;
        if(abortedAt>=0 && (int)i>=abortedAt) break;
        if(!monsters[i].alive) {
            assert(!visited[i]);
            continue;
        }
        assert(visited[i]==1U);
        refRng=nextRand(refRng);++expectedDraws;
        if(i%4U==0U) code='A';
        else {
            code=i%4U==1U?'R':'M';
            refRng=nextRand(refRng);++expectedDraws;
            ++expectedMoves;
        }
        assert(expected<eventCount && events[expected]==code);
        refHash=(refHash ^ ((uint32_t)code*257U+i))*16777619U;
        if(code!='A' && i%6U!=3U) assert(tiles[i]==101U+i);
        else assert(tiles[i]==100U+i);
        ++expected;
    }
    assert(eventCount==expected && movementCount==expectedMoves);
    assert(actualRng==refRng && actualDraws==expectedDraws);
    assert(actualHash==refHash);
}
static void run(unsigned n,uint32_t arena,int known) {
    unsigned serviceCalls=0U;
    start(n,arena,known);
    while(++serviceCalls<n*4U+8U) {
        unsigned oldCount=eventCount;
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        if(serviceCalls==1U) {
            /* Activate another sprite mid-turn; it must NOT join the prefix. */
            const unsigned capturedReads=orderedReads;
            assert(capturedReads==(known?0U:n));
            if(known){
                unsigned living=0U;
                for(unsigned j=0;j<n;++j)living+=monsters[j].alive;
                assert(EspNativeSubtype10World_view(arena)->lifecycle.activeCount==living);
            }
            /* Receipt must remain usable even if the historical order reader
             * subsequently refuses; no external gate re-read while paused. */
            getOrderedFailAt=1U;
            count=n+1U;
            order[n]=(uint16_t)(BASE_SPRITE+n);
            monsters[n].spriteIndex=order[n];
            monsters[n].alive=1U;
            monsters[n].subtype=4U;
        }
        if(EspNativeGameplayMonsterActiveSequence_isBusy() &&
           retaliation.lastResolvedProbe<turn.attackProbes) {
            /* Confirm the in-flight attack is a strict scheduling barrier. */
            uint32_t rngBefore=actualRng;
            uint32_t hashBefore=actualHash;
            EspNativeGameplayMonsterActiveSequence_service(NULL);
            assert(actualRng==rngBefore && actualHash==hashBefore);
            assert(eventCount==oldCount+1U || eventCount==oldCount);
            ++deniedProbes;
            retaliation.observedAttackProbes=retaliation.lastResolvedProbe=turn.attackProbes;
            retaliation.lastAttackerSpriteIndex=turn.lastAttackerSpriteIndex;
        }
        if(!EspNativeGameplayMonsterActiveSequence_isBusy()) break;
    }
    assert(serviceCalls<n*4U+8U);
    assert(primeCount==1U);
    assert(eventCount<=n && deniedProbes>0U);
    assert(visited[n]==0U); /* new activation deferred to following turn */
    assert(orderedReads==(known?0U:n)); /* no gate reread across pauses/yields */
    checkOracle(n,-1);
}
static void assertStillFenced(uint32_t rng,unsigned draws,unsigned eventsBefore){
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(EspNativeGameplayMonsterActiveSequence_isBusy());
    assert(actualRng==rng&&actualDraws==draws&&eventCount==eventsBefore);
    assert(!released);
}

static void resolveExact(void){
    retaliation.observedAttackProbes=retaliation.lastResolvedProbe=turn.attackProbes;
    retaliation.lastAttackerSpriteIndex=turn.lastAttackerSpriteIndex;
}

/* Exercise the real service, not a second model of the classifier. The first
 * member publishes one attack. All refused receipts discard the suffix once
 * and never consume further RNG, including the zero-damage/rollback case. */
static void attackFenceFaults(void){
    for(unsigned fault=0;fault<8U;++fault){
        start(7U,0xa1b2c320U+fault,(int)(fault&1U));
        doorHeld=1U;
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(EspNativeGameplayMonsterActiveSequence_isBusy()&&eventCount==1U);
        const uint32_t rng=actualRng;
        const unsigned draws=actualDraws;
        retaliationMissing=1U;
        assertStillFenced(rng,draws,1U);
        retaliationMissing=0U;
        assertStillFenced(rng,draws,1U); /* still unobserved, previous receipt */
        resolveExact();
        switch(fault){
            case 0: --retaliation.lastResolvedProbe;break; /* observed refusal */
            case 1: ++retaliation.lastAttackerSpriteIndex;break;
            case 2: ++retaliation.sourceArenaFNV1a;break;
            case 3: ++retaliation.observedAttackProbes;break;
            case 4: ++turn.attackProbes;break;
            case 5: ++turn.lastAttackerSpriteIndex;break;
            case 6: retaliation.active=0U;break;
            case 7: --retaliation.observedAttackProbes;break;
        }
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
        assert(released==1U&&!doorHeld&&eventCount==1U&&actualRng==rng&&actualDraws==draws);
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(released==1U&&eventCount==1U&&actualRng==rng&&actualDraws==draws);
        checkOracle(7U,1);
    }
    for(unsigned fault=1U;fault<=3U;++fault){
        start(7U,0xa1b2c340U+fault,0);
        publishFault=fault;
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy()&&eventCount==1U);
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        checkOracle(7U,1);
    }
}

/* The last member must retain the input fence even without a door/animation
 * lease. Only a committed receipt, refusal or terminal player death retires it. */
static void finalAttackFence(void){
    for(unsigned variant=0U;variant<4U;++variant){
        start(1U,0xa1b2c350U+variant,(int)(variant&1U));
        doorHeld=variant&1U;
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(EspNativeGameplayMonsterActiveSequence_isBusy()&&eventCount==1U);
        const uint32_t rng=actualRng;
        const unsigned draws=actualDraws;
        assertStillFenced(rng,draws,1U);
        if(variant==3U)playerDead=1U;
        else{
            resolveExact();
            if(variant==2U)--retaliation.lastResolvedProbe;
        }
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy()&&!doorHeld);
        assert(released==(variant&1U)&&actualRng==rng&&actualDraws==draws);
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(released==(variant&1U)&&eventCount==1U&&actualRng==rng&&actualDraws==draws);
        checkOracle(1U,-1);
    }
}

/* An attack published by movement (rather than the immediate leaf) must
 * acquire the same exact fence; an older successful receipt cannot satisfy
 * the second probe in a single turn, including at the final member. */
static void movementAttackFence(void){
    start(2U,0xa1b2c360U,1);
    moveAttackMember=1U;
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(eventCount==1U&&EspNativeGameplayMonsterActiveSequence_isBusy());
    resolveExact();
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(eventCount==2U&&movementCount==1U&&turn.attackProbes==2U);
    assertStillFenced(actualRng,actualDraws,2U);
    resolveExact();
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
    checkOracle(2U,-1);
}

/* LOAD into the identical immutable arena: explicit teardown must clear a
 * paused turn before the first restored tick, without replay or RNG draws.
 * Reused token/probe numbers are not a session identity. */
static void sameArenaReload(void){
    for(unsigned known=0U;known<2U;++known){
        const uint32_t arena=0xa1b2c370U+known;
        start(7U,arena,(int)known);
        doorHeld=1U;
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(EspNativeGameplayMonsterActiveSequence_isBusy()&&eventCount==1U);
        const uint32_t rng=actualRng;
        const unsigned draws=actualDraws;
        const EspNativeGameplayMonsterTurnView oldTurn=turn;
        const EspNativeSubtype10World before=*EspNativeSubtype10World_view(arena);
        EspNativeGameplayMonsterActiveSequence_reset();
        EspNativeGameplayMonsterActiveSequence_reset(); /* idempotent */
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
        assert(actualRng==rng&&actualDraws==draws&&eventCount==1U);
        assert(!memcmp(&turn,&oldTurn,sizeof turn)&&
               !memcmp(EspNativeSubtype10World_view(arena),&before,sizeof before));
        /* The receipt must not resume even if the old numeric token still
         * appears on the transitional producer view. Prime, never dispatch. */
        resolveExact();
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
        assert(eventCount==1U&&actualRng==rng&&actualDraws==draws);
        EspNativeGameplayMonsterActiveSequence_reset();
        /* Outer session now restores the same arena and its numeric tokens
         * from zero. A new turn must have an independently owned pause. */
        start(7U,arena,(int)known);
        EspNativeGameplayMonsterActiveSequence_service(NULL);
        assert(turn.attackProbes==1U&&eventCount==1U&&
               EspNativeGameplayMonsterActiveSequence_isBusy());
        assertStillFenced(actualRng,actualDraws,1U);
        resolveExact();
        for(unsigned n=0U;n<20U&&EspNativeGameplayMonsterActiveSequence_isBusy();++n){
            EspNativeGameplayMonsterActiveSequence_service(NULL);
            if(retaliation.lastResolvedProbe<turn.attackProbes)resolveExact();
        }
        assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
        checkOracle(7U,-1);
    }
}

int main(void) {
    run(7U,0xa1b2c301U,0);
    run(24U,0xa1b2c302U,0);
    run(7U,0xa1b2c304U,1);
    run(24U,0xa1b2c305U,1);
    /* Late slot read failure must reject the entire uncaptured turn before
     * the first member, rather than discovering it after a committed prefix. */
    start(7U,0xa1b2c303U,0);
    getOrderedFailAt=2U;
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(!EspNativeGameplayMonsterActiveSequence_isBusy());
    assert(!eventCount&&!actualDraws&&orderedReads==3U);
    EspNativeGameplayMonsterActiveSequence_service(NULL);
    assert(!eventCount&&!actualDraws&&orderedReads==3U); /* no replay */
    checkOracle(7U,0);
    attackFenceFaults();
    finalAttackFence();
    movementAttackFence();
    sameArenaReload();
    assert(EspNativeSubtype10World_retire(EspNativeSubtype10World_boundArena()));
    puts("PERF-GAME real active-sequence owner oracle PASS 7/24 gate+world, RNG, topology, death skips, immutable roster, capture refusal, 11 attack-fence faults, 4 final fences, chained movement attack, same-arena reload");
    return 0;
}
