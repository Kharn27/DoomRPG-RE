/* A1b: actual publisher + probe + RNG provider; injected owner leaves only. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_rng_replay_guard.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_movement_probe.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_player_view_state.h"

static unsigned int tick = 12345;
unsigned int DoomRPG_GetTimeMS(void) { return tick; }
unsigned int DoomRPG_GetUpTimeMS(void) { return tick; }
void Legacy_DoomRPG_setRand(Random_t*);
/* Private generator witness: host test only, deliberately absent from public ABI. */
unsigned int Random_Get(void);
unsigned int Legacy_Random_Get(void);

enum Fault { OK, NO_MOVE, PREPARE_FAIL, POSITION_FAIL, TOPOLOGY_FAIL, RENDER_FAIL, POST_RENDER_FAIL };
static enum Fault fault;
static DoomRPG_t root;
static EspNativeRootOwners_t roots;
static EspNativeGameplayMonsterRecord monster;
static EspNativeGameplayMonsterView monsters;
static EspNativeGameplayMonsterPositionRecord position, before, after;
static EspMapSpriteTopologyView topology;
static EspPlayerViewState player;
static EspNativeGameplayMonsterMovementView movement;
static uint16_t tile, order;
static unsigned renderCalls, postMoveCalls, plannerCalls, fallbackCalls;
static int noMoveCaptureCalls=-1;
static int postMoveResult=1, fallbackResult=1;
static int receipt;
int EspNativeGameplayMonsterTurn_movementGate(uint16_t sprite,uint16_t tile,
        int* ready,uint8_t* aiByte) {
    if (!receipt || sprite!=before.spriteIndex || tile!=before.tileIndex) return 0;
    *ready=receipt==2; *aiByte=*ready?217U:0U; return 1;
}

EspNativeRootOwners_t* EspNativeRootOwners_live(void) { return &roots; }
const EspPlayerViewState* EspPlayerView_view(void) { return &player; }
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) { return &monsters; }
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t sprite) {
    return sprite == monster.spriteIndex ? &monster : NULL;
}
const EspNativeGameplayMonsterPositionRecord* EspNativeGameplayMonsterPosition_find(uint16_t sprite) {
    return sprite == position.spriteIndex ? &position : NULL;
}
uint32_t EspNativeGameplayMonsterPosition_fingerprint(void) { return position.tileIndex; }
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) { return &topology; }
int EspMapSpriteTopology_getEntity(uint32_t sprite, uint8_t* type, uint8_t* sub,
                                  uint16_t* link, uint16_t* outOrder) {
    if (sprite != monster.spriteIndex) return 0;
    *type = ESP_MAP_ENTITY_TYPE_ENEMY; *sub = monster.subtype;
    *link = tile | ESP_MAP_SPRITE_TOPOLOGY_LINKED | ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    *outOrder = order;
    if (fault == POST_RENDER_FAIL && renderCalls == 1U) *outOrder = 999U;
    return 1;
}
int EspMapSpriteTopology_prepareRelink(uint16_t sprite, uint16_t dest, EspMapSpriteTopologyRelink* p) {
    if (fault == PREPARE_FAIL) return 0;
    memset(p, 0, sizeof(*p)); p->spriteIndex = sprite;
    p->sourceTile = tile; p->destTile = dest;
    p->linkOrderBefore = order; p->linkOrderAfter = topology.nextLinkOrder;
    p->nextLinkOrderBefore = topology.nextLinkOrder;
    p->nextLinkOrderAfter = topology.nextLinkOrder + 1U;
    return 1;
}
int EspMapSpriteTopology_commitPreparedRelink(const EspMapSpriteTopologyRelink* p) {
    if (fault == TOPOLOGY_FAIL) return 0;
    assert(tile == p->sourceTile && order == p->linkOrderBefore);
    tile = p->destTile; order = p->linkOrderAfter;
    topology.nextLinkOrder = p->nextLinkOrderAfter; topology.stateFNV1a = tile;
    return 1;
}
int EspMapSpriteTopology_rollbackPreparedRelink(const EspMapSpriteTopologyRelink* p) {
    assert(tile == p->destTile && order == p->linkOrderAfter);
    tile = p->sourceTile; order = p->linkOrderBefore;
    topology.nextLinkOrder = p->nextLinkOrderBefore; topology.stateFNV1a = tile;
    return 1;
}
int EspNativeGameplayMonsterPosition_commitPrepared(
    const EspNativeGameplayMonsterPositionRecord* b, const EspNativeGameplayMonsterPositionRecord* a) {
    if (fault == POSITION_FAIL) return 0;
    assert(memcmp(&position, b, sizeof(position)) == 0); position = *a; return 1;
}
int EspNativeGameplayMonsterPosition_rollbackPrepared(
    const EspNativeGameplayMonsterPositionRecord* a, const EspNativeGameplayMonsterPositionRecord* b) {
    assert(memcmp(&position, a, sizeof(position)) == 0); position = *b; return 1;
}
int EspNativeGameplayFrame_renderTurn(struct Render_s* render, uint8_t angle,
                                    EspNativeGameplayFrameStats* stats) {
    (void)render; (void)angle; ++renderCalls;
    memset(stats, 0, sizeof(*stats));
    return !(fault == RENDER_FAIL && renderCalls == 1U);
}
const EspNativeGameplayMonsterMovementView* EspNativeGameplayMonsterMovement_view(void) { return &movement; }
void EspNativeGameplayMonsterMovement_service(struct DoomRPG_s* d) {
    assert(d == &root); ++plannerCalls;
    if (fault == NO_MOVE) {
        if (noMoveCaptureCalls>=0) EspNativeGameplayMonsterMovementPublish_captureNoMove(&before,(uint8_t)noMoveCaptureCalls);
        return;
    }
    ++movement.plannedMoves;
    movement.lastSpriteIndex = before.spriteIndex;
    movement.lastSourceTile = before.tileIndex; movement.lastDestTile = after.tileIndex;
    EspNativeGameplayMonsterMovementPublish_capturePrepared(&before, &after);
}
int EspNativeGameplayMonsterTurn_postMoveGoal(struct DoomRPG_s* d, uint16_t sprite,
                                              uint16_t source, uint16_t dest) {
    assert(d == &root && sprite == before.spriteIndex && source == before.tileIndex && dest == after.tileIndex);
    ++postMoveCalls; return postMoveResult;
}
int EspNativeGameplayMonsterTurn_fallbackNoMove(struct DoomRPG_s* d,uint16_t sprite,uint16_t tileIndex) {
    assert(d==&root && sprite==before.spriteIndex && tileIndex==before.tileIndex);
    ++fallbackCalls; return fallbackResult;
}
static void fixture(unsigned subtype, enum Fault failure) {
    fault = failure; renderCalls = postMoveCalls = plannerCalls = fallbackCalls = 0;
    noMoveCaptureCalls=-1;
    receipt=0;
    postMoveResult=fallbackResult=1;
    memset(&monster, 0, sizeof(monster)); monster.spriteIndex = 17; monster.subtype = subtype; monster.alive = 1;
    monsters.records = &monster; monsters.count = 1;
    before = (EspNativeGameplayMonsterPositionRecord){17,99,224,224};
    after = (EspNativeGameplayMonsterPositionRecord){17,100,288,224};
    position = before; tile = 99; order = 4; topology.nextLinkOrder = 5; topology.stateFNV1a = tile;
    memset(&movement, 0, sizeof(movement));
    memset(&player, 0, sizeof(player)); player.active = 1;
    player.viewX = player.destX = 224; player.viewY = player.destY = 288;
    EspNativeGameplayMonsterMovementPublish_reset();
}
static void exact(const Random_t* a, const Random_t* b) { assert(memcmp(a,b,sizeof(*a)) == 0); }
static uint8_t legacyByte(Random_t* r) {
    if (r->nextRand + 1 >= RANDTABLESIZE) Legacy_DoomRPG_setRand(r);
    return r->randTable[r->nextRand++];
}
int main(void) {
    Random_t* live = EspNativeProcessRng_live();
    Random_t ref = {0};
    unsigned cases = 0, commits = 0, rollbacks = 0;
    const int offsets[] = {0, 124, 125, 126, 127};
    /* Generic release admission: the same native publisher checks a
     * current movement receipt before any mutation or RNG consumption. */
    for (unsigned admitted=0;admitted<2;++admitted) {
        fixture(10U,OK);
        receipt=(int)admitted;
        player.viewX=player.destX=288;
        player.viewY=player.destY=288; /* non-cardinal: one draw */
        EspNativeRngReplayGuard_reset();
        DoomRPG_setRand(live); Legacy_DoomRPG_setRand(&ref); exact(live,&ref);
        live->nextRand=ref.nextRand=0;
        uint8_t committed=255;
        const int status=EspNativeGameplayMonsterMovementProbe_serviceMember(
            &root,"NO-IMMEDIATE-ATTACK",&committed);
        assert(status==(int)admitted && committed==admitted);
        if(admitted) (void)legacyByte(&ref);
        exact(live,&ref);
        assert(tile==99U+admitted && renderCalls==admitted);
    }
    /* Legacy Entity_aiThink: melee no-z 1 draw; ranged close no-z 2;
       ranged close >=217 branch 3. Planner decision is injected, not tested. */
    for (unsigned mode = 0; mode < 3; ++mode) {
        unsigned calls = mode + 1;
        const char* trigger = mode == 2 ? "RANGED-AI" : "NO-IMMEDIATE-ATTACK";
        for (unsigned o = 0; o < sizeof(offsets)/sizeof(offsets[0]); ++o) {
            for (enum Fault f = OK; f <= POST_RENDER_FAIL; ++f) {
                fixture(mode == 0 ? 1 : 0, f);
                EspNativeRngReplayGuard_reset();
                DoomRPG_setRand(live); Legacy_DoomRPG_setRand(&ref); exact(live,&ref);
                live->nextRand = ref.nextRand = offsets[o];
                Random_t start = *live;
                uint8_t committed = 255;
                int canReplay = offsets[o] == 127 || offsets[o] + (int)calls < RANDTABLESIZE;
                int wantCommit = f == OK && canReplay;
                int status = EspNativeGameplayMonsterMovementProbe_serviceMember(&root, trigger, &committed);
                assert(status == (wantCommit || f == NO_MOVE));
                assert(committed == wantCommit && plannerCalls == 1);
                if (wantCommit) {
                    for (unsigned i = 0; i < calls; ++i) (void)legacyByte(&ref);
                    exact(live,&ref);
                    assert(memcmp(&position,&after,sizeof(position)) == 0);
                    assert(tile == 100 && order == 5 && topology.nextLinkOrder == 6 && topology.stateFNV1a == 100);
                    assert(EspNativeGameplayMonsterMovementPublish_isProjected(17));
                    assert(renderCalls == 1 && postMoveCalls == (mode != 2));
                    ++commits;
                } else {
                    exact(live,&start);
                    assert(memcmp(&position,&before,sizeof(position)) == 0);
                    assert(tile == 99 && order == 4 && topology.nextLinkOrder == 5 && topology.stateFNV1a == 99);
                    assert(!EspNativeGameplayMonsterMovementPublish_isProjected(17) && postMoveCalls == 0);
                    assert(renderCalls == ((canReplay && (f == RENDER_FAIL || f == POST_RENDER_FAIL)) ? 2U : 0U));
                    ++rollbacks;
                }
                /* Consume after the ordinary 1s lease, including persistent
                   reservations at 127. Then compare entire table and hidden seed. */
                tick += 4000;
                assert(DoomRPG_randNextByte(live) == legacyByte(&ref));
                exact(live,&ref);
                assert(Random_Get() == Legacy_Random_Get());
                ++cases;
            }
        }
    }
    assert(cases == 105 && commits == 12 && rollbacks == 93);
    /* Exact no-path outcome has no tie byte and no world change. It is
     * different from the earlier no-capture and failed-publication cases. */
    unsigned noMoveCases=0;
    for (unsigned mode=0;mode<3;++mode) {
        const unsigned calls=mode;
        const char* trigger=mode==2?"RANGED-AI":"NO-IMMEDIATE-ATTACK";
        for(unsigned o=0;o<sizeof offsets/sizeof offsets[0];++o) {
            fixture(mode==0?1:0,NO_MOVE);
            EspNativeRngReplayGuard_reset();
            DoomRPG_setRand(live); Legacy_DoomRPG_setRand(&ref); exact(live,&ref);
            live->nextRand=ref.nextRand=offsets[o];
            noMoveCaptureCalls=(int)calls;
            uint8_t committed=255;
            Random_t start=*live;
            int canReplay=offsets[o]==127 || offsets[o]+(int)calls<RANDTABLESIZE;
            assert(EspNativeGameplayMonsterMovementProbe_serviceMember(&root,trigger,&committed)==canReplay);
            if(canReplay) for(unsigned k=0;k<calls;++k) (void)legacyByte(&ref);
            else exact(live,&start);
            exact(live,&ref);
            assert(!committed && !renderCalls && !postMoveCalls &&
                   fallbackCalls==(unsigned)(canReplay&&mode==2) &&
                   memcmp(&position,&before,sizeof position)==0 && tile==99 && order==4);
            tick+=4000;
            assert(DoomRPG_randNextByte(live)==legacyByte(&ref));
            exact(live,&ref);
            assert(Random_Get()==Legacy_Random_Get());
            ++noMoveCases;
        }
    }
    /* SUBTYPE10 P0c: a later attack result cannot decide whether earlier
     * movement RNG was consumed. Exercise actual probe/publisher/guard
     * with an injected failed attack leaf, including the hidden generator.
     * These are existing ordinary members, not a new special AI path. */
    unsigned lateCases=0;
    for (unsigned mode=0;mode<2;++mode) {
        const unsigned calls=mode==0?1U:2U;
        const char* trigger=mode==0?"NO-IMMEDIATE-ATTACK":"RANGED-AI";
        for(unsigned o=0;o<sizeof offsets/sizeof offsets[0];++o) {
            fixture(mode==0?1:0,mode==0?OK:NO_MOVE);
            postMoveResult=fallbackResult=0;
            if(mode==1) noMoveCaptureCalls=(int)calls;
            EspNativeRngReplayGuard_reset();
            DoomRPG_setRand(live); Legacy_DoomRPG_setRand(&ref); exact(live,&ref);
            live->nextRand=ref.nextRand=offsets[o];
            const int canReplay=offsets[o]==127 || offsets[o]+(int)calls<RANDTABLESIZE;
            uint8_t committed=255;
            const int status=EspNativeGameplayMonsterMovementProbe_serviceMember(&root,trigger,&committed);
            /* Post-move attack is advisory, but a failed ranged no-move
             * fallback returns false AFTER committing its prefix. */
            assert(status==(mode==0 && canReplay));
            assert(committed==(mode==0 && canReplay));
            assert(plannerCalls==1U);
            assert(postMoveCalls==(unsigned)(mode==0 && canReplay));
            assert(fallbackCalls==(unsigned)(mode==1 && canReplay));
            if(canReplay)
                for(unsigned k=0;k<calls;++k) (void)legacyByte(&ref);
            exact(live,&ref);
            if(mode==0 && canReplay) {
                assert(memcmp(&position,&after,sizeof position)==0);
                assert(tile==100 && order==5 && topology.nextLinkOrder==6);
                assert(topology.stateFNV1a==100 && renderCalls==1U);
                assert(EspNativeGameplayMonsterMovementPublish_isProjected(17));
            } else {
                assert(memcmp(&position,&before,sizeof position)==0);
                assert(tile==99 && order==4 && topology.nextLinkOrder==5);
                assert(topology.stateFNV1a==99 && renderCalls==0U);
                assert(!EspNativeGameplayMonsterMovementPublish_isProjected(17));
            }
            tick+=4000;
            assert(DoomRPG_randNextByte(live)==legacyByte(&ref));
            exact(live,&ref);
            assert(Random_Get()==Legacy_Random_Get());
            ++lateCases;
        }
    }
    assert(lateCases==10U);
    /* P1b: full four-byte ordinary subtype10 attack prefix + combat draw
     * replay. Keep the reservation through arbitrary visual/rollback delay.
     * Actual native guard and independent original generator, no AI mock
     * asserted as gameplay. Exercise commit, explicit rollback, mismatch. */
    unsigned replayCases=0;
    for(unsigned o=0;o<sizeof offsets/sizeof offsets[0];++o) {
        for(unsigned outcome=0;outcome<3U;++outcome) {
            EspNativeRngReplayGuard_reset();
            DoomRPG_setRand(live); Legacy_DoomRPG_setRand(&ref); exact(live,&ref);
            live->nextRand=ref.nextRand=offsets[o];
            const Random_t start=*live;
            uint8_t bytes[4];
            assert(EspNativeRngReplayGuard_beginAttackProbe(live));
            for(unsigned k=0;k<4U;++k) bytes[k]=DoomRPG_randNextByte(live);
            const Random_t planned=*live;
            *live=start;
            assert(EspNativeRngReplayGuard_endAttackProbe(live,&start));
            tick+=4000;
            assert(EspNativeRngReplayGuard_beginAttackProbe(live));
            for(unsigned k=0;k<4U;++k) assert(DoomRPG_randNextByte(live)==bytes[k]);
            exact(live,&planned);
            tick+=4000;
            Random_t expected=planned;
            if(outcome==2U) expected.randTable[0]^=1U;
            assert(EspNativeRngReplayGuard_finishAttackReplay(
                live,&start,&expected,outcome!=1U)==(outcome!=2U));
            if(outcome==0U) {
                for(unsigned k=0;k<4U;++k) assert(legacyByte(&ref)==bytes[k]);
                exact(live,&ref);
            } else {
                exact(live,&start);
                tick+=4000;
                for(unsigned k=0;k<4U;++k)
                    assert(DoomRPG_randNextByte(live)==legacyByte(&ref));
                exact(live,&ref);
            }
            tick+=4000;
            assert(DoomRPG_randNextByte(live)==legacyByte(&ref));
            exact(live,&ref);
            assert(Random_Get()==Legacy_Random_Get());
            ++replayCases;
        }
    }
    assert(replayCases==15U);
    /* P1d: the original special byte commits BEFORE the delayed suffix.
     * Reserve a refill prospectively, commit the prefix separately, then
     * replay the three-byte suffix across all possible boundary positions.
     * On failure retain the committed prefix and the exact next refill. */
    unsigned splitCases=0;
    const int splitOffsets[]={0,123,124,125,126};
    for(unsigned o=0;o<sizeof splitOffsets/sizeof splitOffsets[0];++o){
        for(unsigned outcome=0;outcome<3U;++outcome){
            EspNativeRngReplayGuard_reset();
            DoomRPG_setRand(live);Legacy_DoomRPG_setRand(&ref);exact(live,&ref);
            live->nextRand=ref.nextRand=splitOffsets[o];
            const Random_t start=*live;
            uint8_t bytes[4];
            assert(EspNativeRngReplayGuard_beginAttackProbe(live));
            for(unsigned k=0;k<4U;++k)bytes[k]=DoomRPG_randNextByte(live);
            const Random_t planned=*live;
            *live=start;
            assert(EspNativeRngReplayGuard_endAttackProbe(live,&start));
            Random_t prefix=start;
            ++prefix.nextRand;
            assert(EspNativeRngReplayGuard_beginAttackProbe(live));
            assert(DoomRPG_randNextByte(live)==bytes[0]);
            assert(EspNativeRngReplayGuard_finishAttackReplay(live,&start,&prefix,1));
            assert(legacyByte(&ref)==bytes[0]);exact(live,&ref);
            tick+=4000;
            assert(EspNativeRngReplayGuard_beginAttackProbe(live));
            for(unsigned k=1;k<4U;++k)assert(DoomRPG_randNextByte(live)==bytes[k]);
            exact(live,&planned);
            tick+=4000;
            Random_t expected=planned;
            if(outcome==2U)expected.randTable[0]^=1U;
            assert(EspNativeRngReplayGuard_finishAttackReplay(
                live,&prefix,&expected,outcome!=1U)==(outcome!=2U));
            if(outcome==0U){
                for(unsigned k=1;k<4U;++k)assert(legacyByte(&ref)==bytes[k]);
                exact(live,&ref);
            }else{
                exact(live,&prefix);
                tick+=4000;
                for(unsigned k=1;k<4U;++k)
                    assert(DoomRPG_randNextByte(live)==legacyByte(&ref));
                exact(live,&ref);
            }
            tick+=4000;
            assert(DoomRPG_randNextByte(live)==legacyByte(&ref));exact(live,&ref);
            assert(Random_Get()==Legacy_Random_Get());
            ++splitCases;
        }
    }
    assert(splitCases==15U);
    puts("PASS SUBTYPE10 P1d split special-prefix/suffix replay: 15 commit/rollback/mismatch cases; exact original stream and hidden generator");

    puts("PASS SUBTYPE10 P1b delayed replay close: 15 commit/rollback/mismatch cases; exact original stream and hidden generator");

    puts("PASS SUBTYPE10 P0c late attack failure: 10 real movement transaction cases; committed prefix and hidden RNG preserved");
    printf("PASS P11 real no-move prefix publication cases=%u, no tie draw, refill parity, fallback only on proven ranged no-path\n",noMoveCases);
    printf("PASS GAME-AI-14 A1b real publication/probe/RNG: cases=%u commits=%u no-commit=%u\n",
           cases, commits, rollbacks);
    return 0;
}
