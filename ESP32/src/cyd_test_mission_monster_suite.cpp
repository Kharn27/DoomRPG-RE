#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <string.h>
#include <stdlib.h>
#include "esp_native_gameplay_session.h"
#include "esp_native_transition_presentation.h"
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "cyd_test_mission_transaction.h"
#include "cyd_test_crate_rng.h"
#include "esp_audio_entrance_music.h"
#include "esp_map_level_exit_stats.h"
#include "esp_map_line_state.h"
#include "esp_map_runtime.h"
#include "esp_map_script_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

extern "C" int EspNativeGameplaySave_cydTestMonsterReload(const EspNativeGameplayPlayerState*,int*,uint16_t);

namespace {
struct Context {
    CydTestLive live;
    EspMapLevelExitStats initial;
    EspNativeGameplayPlayerState savedPlayer;
    EspNativeGameplayMonsterRecord savedMonsters[30];
    uint32_t heapBefore,seq,script,started;
    uint16_t tile,sprite,origin,secretLine;
    uint32_t secretFNV;
    uint8_t savedOpen[60],savedLocked[60];
    uint8_t phase,shots,ammo,hp,angle;
    int soundBefore;
    bool unsafe,soundOwned,rngOwned;
};
static void* contextOwner;
bool seen=false;

bool collect(Context& c, EspMapLevelExitStats& s, unsigned dead) {
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* topology=EspMapSpriteTopology_view();
    if(!monsters||!topology||monsters->count!=30U||topology->enemyCount!=30U||
       monsters->sourceArenaFNV1a!=0xc3882516U||
       EspMapLevelExitStats_collect(1U,1U,&s)!=ESP_MAP_LEVEL_EXIT_STATS_OK||
       s.monstersTotal!=30U||s.monstersDead!=dead||s.markAllMonsters||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return false;
    unsigned logicalDead=0;
    for(unsigned i=0;i<monsters->count;++i) {
        const auto& m=monsters->records[i];
        if(!m.alive){if(m.param1&255U)return false;++logicalDead;}
    }
    return logicalDead==dead;
}
/* P4a: legacy Player_fillSecretStats counts flag8 + CURRENT open64,
 * not ever-opened history. Exercise real map line owner and collector
 * without rendering or script/input dispatch during the fixture. */
bool secretFixture(Context& c) {
    const auto* runtime=EspMapRuntime_view();
    const auto* lines=EspMapLineState_viewBase();
    const auto* topology=EspMapSpriteTopology_view();
    if(!runtime||runtime->arenaFNV1a!=0xc3882516U||runtime->lineCount!=480U||
       !lines||lines->lineCount!=480U||lines->bitsetBytes!=60U||lines->storageBytes!=120U||
       !lines->openBits||!lines->lockedBits||lines->openCount!=0U||!topology)return false;
    uint8_t openBefore[60],lockedBefore[60];
    memcpy(openBefore,lines->openBits,sizeof openBefore);
    memcpy(lockedBefore,lines->lockedBits,sizeof lockedBefore);
    const uint32_t lineFNV=lines->stateFNV1a,topoFNV=topology->stateFNV1a;
    const uint32_t playerFNV=EspNativeGameplayPlayerState_fingerprint();
    const uint32_t scriptFNV=EspMapScriptState_fingerprint();
    unsigned total=0U,secretLine=480U,ordinaryLine=480U;
    for(unsigned i=0;i<480U;++i){
        EspMapLine line{};
        if(!EspMapRuntime_getLineBase(i,&line))return false;
        if(line.flags&8U){++total;if(secretLine==480U)secretLine=i;}
        else if(ordinaryLine==480U)ordinaryLine=i;
    }
    if(!total||secretLine==480U||ordinaryLine==480U||
       c.initial.secretsTotal!=total||c.initial.secretsFound!=0U||
       c.initial.markAllSecrets)return false;
    const auto verify=[&](unsigned expected) {
        EspMapLevelExitStats stats{},suppressed{};
        return collect(c,stats,0U)&&stats.secretsTotal==total&&
            stats.secretsFound==expected&&bool(stats.markAllSecrets)==(expected==total)&&
            bool(stats.effectFlags&ESP_MAP_LEVEL_EXIT_EFFECT_MARK_ALL_SECRETS)==(expected==total)&&
            stats.markCompleted&&
            EspMapLevelExitStats_collect(1U,0U,&suppressed)==ESP_MAP_LEVEL_EXIT_STATS_OK&&
            suppressed.secretsTotal==total&&suppressed.secretsFound==expected&&
            !suppressed.markCompleted&&!suppressed.markAllSecrets&&
            !(suppressed.effectFlags&ESP_MAP_LEVEL_EXIT_EFFECT_MARK_ALL_SECRETS);
    };
    unsigned stage=0U;
    bool ok=verify(0U);
    if(ok){stage=1U;ok=EspMapLineState_setOpen(ordinaryLine,1U)&&verify(0U);}
    if(ok){stage=2U;ok=EspMapLineState_setOpen(secretLine,1U)&&verify(1U);}
    if(ok){stage=3U;ok=EspMapLineState_setOpen(secretLine,1U)&&verify(1U);}
    if(ok){stage=4U;ok=EspMapLineState_setOpen(secretLine,0U)&&verify(0U);}
    if(ok){stage=5U;ok=EspMapLineState_setOpen(secretLine,1U)&&verify(1U);}
    if(ok){
        stage=6U;
        for(unsigned i=0;i<480U&&ok;++i){
            EspMapLine line{};
            ok=EspMapRuntime_getLineBase(i,&line)&&
               (!(line.flags&8U)||EspMapLineState_setOpen(i,1U));
        }
        ok=ok&&verify(total);
    }
    // Always restore each original OPEN bit, even after an assertion fails.
    bool restored=true;
    for(unsigned i=0;i<480U;++i)
        if(!EspMapLineState_setOpen(i,(openBefore[i>>3]>>(i&7U))&1U))restored=false;
    lines=EspMapLineState_viewBase();topology=EspMapSpriteTopology_view();
    restored=restored&&lines&&topology&&lines->stateFNV1a==lineFNV&&
        lines->openCount==0U&&
        !memcmp(lines->openBits,openBefore,sizeof openBefore)&&
        !memcmp(lines->lockedBits,lockedBefore,sizeof lockedBefore)&&
        topology->stateFNV1a==topoFNV&&
        EspNativeGameplayPlayerState_fingerprint()==playerFNV&&
        EspMapScriptState_fingerprint()==scriptFNV&&verify(0U);
    if(!ok||!restored){
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-SECRET FAIL stage=%u restored=%u total=%u line=%u ordinary=%u\n", "[CYDTEST] W1 1028 %u %u %u %u %u !\n"),
            stage,(unsigned)restored,total,secretLine,ordinaryLine);
        return false;
    }
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-SECRET PASS map=1 total=%u line=%u ordinary=%u initial=0 ordinaryOnly=0 opened=1 duplicate=1 closed=0 reopened=1 all=%u markAll=1 suppressed=1 rollback=exact locked=exact player=exact script=exact topology=exact immutable=1 source=line-fixture\n", "[CYDTEST] W1 1029 %u %u %u %u !\n"),
        total,secretLine,ordinaryLine,total);
    return true;
}
/* P4b: select an actual immutable door command referencing a flag8
 * line. Exercise the canonical Base owner, not a fabricated descriptor.
 * This intentionally bypasses the outer event filter/animation/XP route.
 * Save the resulting nonzero line overlay in the existing real checkpoint. */
bool openSecretForCheckpoint(Context& c) {
    const auto* rt=EspMapRuntime_view();
    const auto* lines=EspMapLineState_viewBase();
    if(!rt||rt->arenaFNV1a!=0xc3882516U||rt->lineCount!=480U||
       !lines||lines->bitsetBytes!=60U||lines->openCount!=0U||
       c.initial.secretsTotal!=6U||c.initial.secretsFound!=0U)return false;
    const uint32_t originalFNV=lines->stateFNV1a;
    const uint32_t playerFNV=EspNativeGameplayPlayerState_fingerprint();
    const uint32_t scriptFNV=EspMapScriptState_fingerprint();
    const auto* topo=EspMapSpriteTopology_view();
    if(!topo)return false;
    const uint32_t topologyFNV=topo->stateFNV1a;
    memcpy(c.savedLocked,lines->lockedBits,sizeof c.savedLocked);
    EspMapEventDescriptor selected{};
    unsigned offset=0U;
    EspMapLineDoorResult preview{};
    bool found=false;
    for(unsigned i=0;i<rt->eventCount&&!found;++i){
        uint32_t value=0;
        EspMapEventDescriptor d{};
        if(!EspMapRuntime_getEvent(i,&value))return false;
        EspMapEventRef ref{};
        ref.index=(uint16_t)i;ref.tileIndex=(uint16_t)(value&ESP_MAP_EVENT_TILE_MASK);ref.value=value;
        if(!EspMapEvents_describe(&ref,&d))return false;
        for(unsigned j=0;j<d.commandCount;++j){
            EspMapByteCode cmd{};
            EspMapLine line{};
            if(!EspMapEvents_getCommand(&d,j,&cmd))return false;
            if(cmd.id!=ESP_MAP_OPCODE_MOVELINE&&cmd.id!=ESP_MAP_OPCODE_OPENLINE&&cmd.id!=ESP_MAP_OPCODE_MOVELINE2)continue;
            if(cmd.arg1>=rt->lineCount||!EspMapRuntime_getLineBase(cmd.arg1,&line))return false;
            if(!(line.flags&ESP_MAP_LEVEL_EXIT_LINE_FLAG_SECRET))continue;
            EspMapLineDoorResult candidate{};
            if(EspMapLineState_previewDoorCommand(&d,j,&candidate)!=ESP_MAP_LINE_DOOR_OK||
               candidate.openBefore||!candidate.openAfter||candidate.locked)continue;
            selected=d;offset=j;preview=candidate;found=true;break;
        }
    }
    if(!found){Serial.println("[CYDTEST] MISSION-SECRET-COMMAND FAIL stage=no-canonical-open");return false;}
    lines=EspMapLineState_viewBase();
    if(!lines||lines->stateFNV1a!=originalFNV)return false;
    EspMapLineDoorResult applied{};
    EspMapLevelExitStats stats{};
    if(EspMapLineState_applyDoorCommandBase(&selected,offset,&applied)!=ESP_MAP_LINE_DOOR_OK||
       !applied.mutated||applied.lineIndex!=preview.lineIndex||
       applied.globalCommandIndex!=preview.globalCommandIndex||
       applied.codeId!=preview.codeId||applied.openBefore||!applied.openAfter||
       !collect(c,stats,1U)||stats.secretsFound!=1U||stats.secretsTotal!=6U||
       EspNativeGameplayPlayerState_fingerprint()!=playerFNV||
       EspMapScriptState_fingerprint()!=scriptFNV)return false;
    lines=EspMapLineState_viewBase();topo=EspMapSpriteTopology_view();
    if(!lines||!topo||topo->stateFNV1a!=topologyFNV||
       lines->openCount!=1U||lines->stateFNV1a==originalFNV||
       memcmp(lines->lockedBits,c.savedLocked,sizeof c.savedLocked))return false;
    c.secretLine=applied.lineIndex;c.secretFNV=lines->stateFNV1a;
    memcpy(c.savedOpen,lines->openBits,sizeof c.savedOpen);
    for(unsigned i=0;i<480U;++i)
        if(bool(c.savedOpen[i>>3]&(1U<<(i&7U)))!=(i==c.secretLine))return false;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-SECRET-COMMAND PASS map=1 line=%u event=%u command=%u opcode=%u before=0 after=1 found=1 total=6 source=bsp-command-base player=exact script=exact locks=exact immutable=1 fnv=%08lx\n", "[CYDTEST] W1 1030 %u %u %u %u %08lx !\n"),
        c.secretLine,selected.eventIndex,applied.globalCommandIndex,applied.codeId,(unsigned long)c.secretFNV);
    return true;
}
bool secretCheckpointExact(const Context& c) {
    const auto* lines=EspMapLineState_viewBase();
    return lines&&lines->bitsetBytes==60U&&lines->openCount==1U&&
        lines->stateFNV1a==c.secretFNV&&
        !memcmp(lines->openBits,c.savedOpen,sizeof c.savedOpen)&&
        !memcmp(lines->lockedBits,c.savedLocked,sizeof c.savedLocked);
}
/* P3c: visibility is not death. Exercise the real checkpoint topology
 * owner with one deliberately hidden/unlinked ALIVE monster, then roll back
 * before any input, render or session service. No monster HP/state mutation. */
uint32_t topologySnapshotFNV(const EspMapSpriteTopologyMonsterSnapshot& s) {
    uint32_t h=2166136261U;
    // Arduino.h defines word(...) as makeWord(...): never use it as
    // a local callable name, even though its declaration compiles.
    const auto hashU8=[&h](uint8_t v){h=(h^v)*16777619U;};
    const auto hashLE16=[&hashU8](uint16_t v){hashU8((uint8_t)v);hashU8((uint8_t)(v>>8));};
    for(unsigned i=0;i<s.count;++i){
        const auto& m=s.records[i];
        hashLE16(m.spriteIndex);hashLE16(m.linkState);hashLE16(m.linkOrder);hashU8(m.visualState);
    }
    hashLE16(s.nextLinkOrder);return h;
}
bool projection(uint16_t sprite,bool alive,bool linked,bool hidden) {
    uint8_t type=0,subtype=0,visual=0;
    uint16_t state=0,order=0;
    return EspMapSpriteTopology_getEntity(sprite,&type,&subtype,&state,&order)&&
        EspMapSpriteTopology_getVisualState(sprite,&visual)&&type==ESP_MAP_ENTITY_TYPE_ENEMY&&
        (state&ESP_MAP_SPRITE_TOPOLOGY_EXISTS)&&
        bool(state&ESP_MAP_SPRITE_TOPOLOGY_ALIVE)==alive&&
        bool(state&ESP_MAP_SPRITE_TOPOLOGY_LINKED)==linked&&
        bool(order)==linked&&bool(visual&0x80U)==hidden;
}
const char* deadProjection(uint16_t sprite) {
    uint8_t visual=0;
    if(!EspMapSpriteTopology_getVisualState(sprite,&visual))return nullptr;
    const bool hidden=(visual&0x80U)!=0U;
    if(!projection(sprite,false,false,hidden))return nullptr;
    return hidden?"hidden":(visual&15U)==2U?"corpse":nullptr;
}
bool visibilityFixture(Context& c) {
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* topology=EspMapSpriteTopology_view();
    if(!monsters||!monsters->records||monsters->count!=30U||!topology||
       !projection(c.sprite,true,true,false))return false;
    const uint32_t topologyBefore=topology->stateFNV1a;
    const uint32_t playerBefore=EspNativeGameplayPlayerState_fingerprint();
    const uint32_t scriptBefore=EspMapScriptState_fingerprint();
    auto* snapshots=static_cast<EspMapSpriteTopologyMonsterSnapshot*>(malloc(2U*sizeof(EspMapSpriteTopologyMonsterSnapshot)));
    if(!snapshots)return false;
    auto& original=snapshots[0];auto& fixture=snapshots[1];
    if(!EspMapSpriteTopology_snapshotMonsters(&original)||original.count!=58U){free(snapshots);return false;}
    const uint32_t recomputed=topologySnapshotFNV(original);
    if(recomputed!=original.stateFNV1a){
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-VISIBILITY FAIL stage=original-fnv expected=%08lx got=%08lx\n", "[CYDTEST] W1 1031 %08lx %08lx !\n"),
            (unsigned long)original.stateFNV1a,(unsigned long)recomputed);
        free(snapshots);return false;
    }
    memcpy(c.savedMonsters,monsters->records,sizeof c.savedMonsters);
    fixture=original;
    EspMapSpriteTopologyMonsterRecord* target=nullptr;
    for(unsigned i=0;i<fixture.count;++i)
        if(fixture.records[i].spriteIndex==c.sprite)target=&fixture.records[i];
    if(!target){free(snapshots);return false;}
    target->visualState|=0x80U;
    target->linkState&=(uint16_t)~ESP_MAP_SPRITE_TOPOLOGY_LINKED;
    target->linkOrder=0U;
    fixture.stateFNV1a=topologySnapshotFNV(fixture);
    if(!EspMapSpriteTopology_monsterSnapshotShapeValid(&fixture,original.sourceArenaFNV1a)){
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-VISIBILITY FAIL stage=fixture-shape fnv=%08lx\n", "[CYDTEST] W1 1032 %08lx !\n"),
            (unsigned long)fixture.stateFNV1a);
        free(snapshots);return false;
    }
    EspMapLevelExitStats hiddenStats{};
    const bool applied=EspMapSpriteTopology_restoreMonsterSnapshot(&fixture)!=0;
    const bool projected=applied&&projection(c.sprite,true,false,true);
    const bool collected=projected&&collect(c,hiddenStats,0U);
    const bool hiddenOk=collected&&hiddenStats.secretsFound==c.initial.secretsFound&&
        hiddenStats.secretsTotal==c.initial.secretsTotal;
    // Attempt exact rollback even if admission or the witness failed.
    const bool restored=EspMapSpriteTopology_restoreMonsterSnapshot(&original)&&
        EspMapSpriteTopology_snapshotMonsters(&fixture)&&
        !memcmp(&original,&fixture,sizeof original);
    free(snapshots);
    const auto* after=EspNativeGameplayMonsterState_view();
    const auto* topoAfter=EspMapSpriteTopology_view();
    EspMapLevelExitStats restoredStats{};
    const bool exact=restored&&after&&after->records&&after->count==30U&&topoAfter&&
        topoAfter->stateFNV1a==topologyBefore&&
        !memcmp(after->records,c.savedMonsters,sizeof c.savedMonsters)&&
        EspNativeGameplayPlayerState_fingerprint()==playerBefore&&
        EspMapScriptState_fingerprint()==scriptBefore&&projection(c.sprite,true,true,false)&&
        collect(c,restoredStats,0U)&&restoredStats.secretsFound==c.initial.secretsFound&&
        restoredStats.secretsTotal==c.initial.secretsTotal;
    if(!hiddenOk||!exact){
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-VISIBILITY FAIL stage=transaction applied=%u projected=%u collected=%u hiddenOk=%u restored=%u exact=%u total=%u dead=%u\n", "[CYDTEST] W1 1033 %u %u %u %u %u %u %u %u !\n"),
            (unsigned)applied,(unsigned)projected,(unsigned)collected,(unsigned)hiddenOk,
            (unsigned)restored,(unsigned)exact,hiddenStats.monstersTotal,hiddenStats.monstersDead);
        return false;
    }
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-VISIBILITY PASS map=1 sprite=%u total=30 dead=0 hidden=1 alive=1 linked=0 source=topology-fixture rollback=exact records=exact player=exact script=exact immutable=1\n", "[CYDTEST] W1 1034 %u !\n"),c.sprite);
    return true;
}
bool shoot(Context& c) {
    uint32_t seq=0;
    if(!CydTestLive_queueWorldTap(&c.live,80,59,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&seq)||
       (c.seq&&seq!=c.seq+1U))return false;
    c.seq=seq;++c.shots;c.started=millis();return true;
}
CydTestResult setup(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_beginMonsterPair(&c.live,millis(),&c.tile,&c.sprite)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(EspNativeResidentGameplay_turnLampBusy()){
            const auto service=CydTestLive_service(&c.live);
            return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;
        }
        const auto* v=EspPlayerView_view();
        const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
        const auto* player=EspNativeGameplayPlayerState_view();
        if(!v||v->targetMapId!=1U||!target||!target->alive||target->subtype>3U||
           !(target->param1&255U)||!player||player->weapon!=2U||player->ammo[1]!=8U||
           !EspMapScriptState_isReady()||!collect(c,c.initial,0U))return CYD_TEST_FAIL;
        c.origin=(uint16_t)((v->viewY>>6)*32+(v->viewX>>6));
        c.angle=(uint8_t)v->viewAngle;c.hp=(uint8_t)target->param1;c.ammo=player->ammo[1];
        c.script=EspMapScriptState_fingerprint();
        c.unsafe=true;
        if(!secretFixture(c)||!visibilityFixture(c))return CYD_TEST_FAIL;
        if(!CydTestMission_arm(c.soundOwned,c.soundBefore,&c.rngOwned))return CYD_TEST_FAIL;
        if(!shoot(c))return CYD_TEST_FAIL;
        c.phase=1;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-ARM PASS map=1 sprite=%u tile=%u seq=%lu hp=%u total=30 dead=0 ammo=8 source=bsp rng=fixture-no-refill\n", "[CYDTEST] W1 1035 %u %u %lu %u !\n"),c.sprite,c.tile,(unsigned long)c.seq,c.hp);
        return CYD_TEST_AGAIN;
    }
    if(c.phase==3U||c.phase==4U){
        const auto resumed=c.phase==3U?CydTestLive_pollResume(&c.live):CydTestLive_service(&c.live);
        if(resumed!=CYD_TEST_PASS)return resumed;
        if(EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;
        const auto* v=EspPlayerView_view();
        const auto* monsters=EspNativeGameplayMonsterState_view();
        const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
        EspNativeGameplayPlayerState player{};
        EspMapLevelExitStats stats{};
        if(!v||v->targetMapId!=1U||v->viewAngle!=c.angle||v->destAngle!=c.angle||
           v->viewX!=(int32_t)(c.origin%32U*64U+32U)||v->viewY!=(int32_t)(c.origin/32U*64U+32U)||
           !EspNativeGameplaySession_isActive()||EspNativeTransitionPresentation_isLoadingActive()||
           !EspNativeResidentGameplay_turnLampWorld()||EspNativeGameplayInput_peek()->pending||
           EspNativeAudioIntent_isSoundEnabled()||EspMapScriptState_fingerprint()!=c.script||
           !collect(c,stats,1U)||!monsters||!monsters->records||
           memcmp(monsters->records,c.savedMonsters,sizeof c.savedMonsters)||
           !target||target->alive||(target->param1&255U)||
           stats.secretsFound!=1U||stats.secretsTotal!=6U||!secretCheckpointExact(c)||
           !EspNativeGameplayPlayerState_snapshot(&player)||memcmp(&player,&c.savedPlayer,sizeof player))return CYD_TEST_FAIL;
        const char* visual=deadProjection(c.sprite);
        // Ordinary enemies normalize to a corpse on resume, not exact gib replay.
        if(!visual||strcmp(visual,"corpse"))return CYD_TEST_FAIL;
        if(c.phase==3U){c.phase=4U;return CYD_TEST_AGAIN;}
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-RESUME PASS map=1 sprite=%u total=30 dead=1 records=exact player=exact pose=exact script=exact immutable=1 repeat=exact queue=empty freshFrame=skipped sound=off visual=corpse alive=0 linked=0 secrets=1 secretTotal=6 lines=exact secretLine=%u lineFNV=%08lx\n", "[CYDTEST] W1 1036 %u %u %08lx !\n"),c.sprite,c.secretLine,(unsigned long)c.secretFNV);
        c.phase=5U;c.unsafe=false;return CYD_TEST_PASS;
    }
    const auto status=CydTestLive_service(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* combat=EspNativeGameplayMonsterCombat_view();
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy()||
       (combat&&combat->pending))return CYD_TEST_AGAIN;
    const auto* v=EspPlayerView_view();
    const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
    const auto* player=EspNativeGameplayPlayerState_view();
    if(!v||v->targetMapId!=1U||v->viewAngle!=c.angle||v->destAngle!=c.angle||
       v->viewX!=(int32_t)(c.origin%32U*64U+32U)||v->viewY!=(int32_t)(c.origin/32U*64U+32U)||
       !target||!player||!(player->param1&255U)||!combat||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeAudioIntent_isSoundEnabled()||
       EspMapScriptState_fingerprint()!=c.script||!CydTestCrateRng_exact(CydTestCrateRng_next()))return CYD_TEST_FAIL;
    const unsigned hp=target->param1&255U,dead=target->alive?0U:1U;
    EspMapLevelExitStats stats{};
    if(!collect(c,stats,dead)||stats.secretsFound!=c.initial.secretsFound||
       stats.secretsTotal!=c.initial.secretsTotal||combat->kills!=dead)return CYD_TEST_FAIL;
    if(c.phase==2U){
        if(!dead||hp||player->ammo[1]!=c.ammo-c.shots)return CYD_TEST_FAIL;
        const char* visual=deadProjection(c.sprite);
        if(!visual)return CYD_TEST_FAIL;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-FINAL PASS map=1 sprite=%u shots=%u total=30 dead=1 repeat=exact immutable=1 script=exact queue=empty visual=%s alive=0 linked=0\n", "[CYDTEST] W1 1088 %u %u %s !\n"),c.sprite,c.shots,visual);
        const auto* monsters=EspNativeGameplayMonsterState_view();
        if(!monsters||!monsters->records||monsters->count!=30U||
           !EspNativeGameplayPlayerState_snapshot(&c.savedPlayer))return CYD_TEST_FAIL;
        memcpy(c.savedMonsters,monsters->records,sizeof c.savedMonsters);
        // Restore the diagnostic attack RNG before entering the real checkpoint path.
        if(!CydTestCrateRng_restore())return CYD_TEST_FAIL;
        c.rngOwned=false;
        if(!openSecretForCheckpoint(c))return CYD_TEST_FAIL;
        int clean=0;
        if(!EspNativeGameplaySave_cydTestMonsterReload(&c.savedPlayer,&clean,c.secretLine)||!clean)return CYD_TEST_FAIL;
        c.live.active=0U;c.phase=3U;return CYD_TEST_AGAIN;
    }
    if(player->ammo[1]!=c.ammo-c.shots){
        return (uint32_t)(millis()-c.started)<5000U?CYD_TEST_AGAIN:CYD_TEST_FAIL;
    }
    if(hp>=c.hp||(dead!=(hp==0U)))return CYD_TEST_FAIL;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] MISSION-MONSTER-HIT PASS map=1 sprite=%u seq=%lu shot=%u hpBefore=%u hpAfter=%u dead=%u total=30 ammo=%u rngBytes=%d immutable=1 script=exact\n", "[CYDTEST] W1 1037 %u %lu %u %u %u %u %u %d !\n"),c.sprite,(unsigned long)c.seq,c.shots,c.hp,hp,dead,player->ammo[1],CydTestCrateRng_next());
    c.hp=(uint8_t)hp;
    if(dead){c.phase=2;return CYD_TEST_AGAIN;}
    if(c.shots>=4U||!shoot(c))return CYD_TEST_FAIL;
    return CYD_TEST_AGAIN;
}
int teardown(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    const auto closure=CydTestMission_release(c.live,c.soundOwned,c.soundBefore,&c.rngOwned);
    const int released=closure.released;
    const bool rngRestored=closure.rngRestored,soundRestored=closure.soundRestored;
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=released&&!c.unsafe&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);
    if(ok&&c.phase==5U)seen=true;
    CydTestMission_reportOwner(1U,ok,closure,true);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, Context, contextOwner, setup, step, teardown)
extern const CydTestSuite cydTestMissionMonsterSuite={
    "mission_monster",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "MISSION MONSTER",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
#endif
