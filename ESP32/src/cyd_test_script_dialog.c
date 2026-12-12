/* P1/P2 original semantic modal oracles, fresh isolated resident sessions.
 * The runner intentionally does not service audio or spatial SELECT input. */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include "cyd_test_lazy_case.h"
#include "cyd_test_live.h"
#include "cyd_test_givemap_cases.h"
#include "DoomRPG.h"
#include "Render.h"
#include "esp_asset_pack.h"
#include "esp_map_events.h"
#include "esp_map_script_state.h"
#include "esp_map_state.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_automap_state.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_select.h"
#include "esp_native_gameplay_store.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_facing_label.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_root_state.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#include <esp_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DOCTOR=1, STORE=0 };
typedef struct {
    EspNativeGameplayPlayerState originalPlayer,p2Expected;
    EspMapScriptStateSnapshot originalScript,beforeScript,afterScript;
    Random_t originalRng;
    uint32_t world[4],p2WaitStart,p2Audio;
    uint16_t p2NoteBefore;
    uint8_t phase,p2Case,p2Stage,captured;
} DialogBaseline;
typedef struct {
    EspMapAutomapSnapshot initialMap, grantedMap, actualMap;
    EspMapScriptStateSnapshot initialScript, expectedScript, actualScript;
    EspNativeGameplayPlayerState player;
    Random_t rng;
    uint32_t initialWorld[4], audio;
    uint8_t stage;
} GiveMapBaseline;
typedef struct { CydTestLive live; DialogBaseline* base; GiveMapBaseline* give; } DialogCase;
static void* contextOwner;
#define context (*(DialogCase*)contextOwner)
static const uint8_t maps[]={9U,3U,6U,10U};
static const uint8_t starts[]={0U,0U,3U,6U};
static const uint8_t ends[]={7U,3U,6U,7U};
/* Private single lease only; use the original oracle names, no duplicate BSS. */
#define originalPlayer (context.base->originalPlayer)
#define p2Expected (context.base->p2Expected)
#define originalScript (context.base->originalScript)
#define beforeScript (context.base->beforeScript)
#define afterScript (context.base->afterScript)
#define originalRng (context.base->originalRng)
#define world (context.base->world)
#define p2WaitStart (context.base->p2WaitStart)
#define p2Audio (context.base->p2Audio)
#define p2NoteBefore (context.base->p2NoteBefore)
#define phase (context.base->phase)
#define p2Case (context.base->p2Case)
#define p2Stage (context.base->p2Stage)
#define captured (context.base->captured)
static uint32_t probeMs(void){return (uint32_t)(esp_timer_get_time()/1000LL);}
static CydTestResult failure(const char* why){
    printf("[CYDTEST] ASSERT FAIL check=script_dialog reason=%s\n",why);
    return CYD_TEST_FAIL;
}
static int snapshotWorld(uint32_t out[4]) {
    const EspMapStateView* map = EspMapState_view();
    const EspMapLineStateView* lines = EspMapLineState_view();
    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();
    const EspMapAutomapStateView* automap = EspMapAutomapState_view();
    if (!map || !lines || !sprites || !automap) return 0;
    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;
    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;
    return 1;
}

static int invariants(void) {
    uint32_t now[4];
    Render_t* render = EspNativeRootOwners_live()->render;
    return render && !render->shapeData && !render->mediaTexels &&
           Esp32PlatformVideo_framebufferSizeBytes() == 38400U &&
           !EspAssetPack_isOpen() && !EspNativeGameplayDialog_isActive() &&
           !EspNativeGameplayStore_isActive() &&
           !EspNativeGameplayStore_closePending() &&
           memcmp(&originalRng, EspNativeProcessRng_live(), sizeof(originalRng)) == 0 &&
           snapshotWorld(now) && memcmp(now, world, sizeof(now)) == 0;
}

static int paint(void) {
    EspNativeGameplayFrameStats stats;
    const EspPlayerViewState* v = EspPlayerView_view();
    Render_t* render = EspNativeRootOwners_live()->render;
    if (!v || !render || v->viewAngle != v->destAngle ||
        !EspNativeGameplayFacingLabel_refresh("GC-SCRIPT-TEST")) return 0;
    memset(&stats, 0, sizeof(stats));
    return EspNativeGameplayFrame_renderTurn(render, (uint8_t)v->viewAngle, &stats) &&
           stats.finalPresented == 1U;
}

static int playerEquals(const EspNativeGameplayPlayerState* expected) {
    EspNativeGameplayPlayerState actual;
    return EspNativeGameplayPlayerState_snapshot(&actual) &&
           memcmp(expected, &actual, sizeof(actual)) == 0;
}

static int scriptEquals(const EspMapScriptStateSnapshot* expected) {
    return EspMapScriptState_snapshot(&afterScript) &&
           memcmp(expected, &afterScript, sizeof(afterScript)) == 0;
}

static int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {
    EspNativeGameplayPlayerState before, expected;
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogInputStatus input;
    uint32_t audioBefore = EspNativeAudioIntent_count();
    unsigned clicks = 0U;
    if (!EspNativeGameplayPlayerState_snapshot(&before) ||
        !EspMapScriptState_snapshot(&beforeScript)) return 0;
    expected = before;
    if (heal) expected.param1 = (before.param1 & 0xffffff00U) |
                                  ((before.param1 >> 8U) & 255U);
    if (EspNativeGameplayNotePrefix_beginDialog(DOCTOR, offset,
            ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS) !=
            ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK || !playerEquals(&before) ||
        !scriptEquals(&beforeScript)) return 0;
    do {
        memset(&close, 0, sizeof(close));
        input = EspNativeGameplayDialog_handleAction(
            ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);
        if (++clicks > 200U) return 0;
    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||
        close.sourceEventIndex != DOCTOR || close.sourceCommandOffset != offset ||
        !playerEquals(&before) || !scriptEquals(&beforeScript)) return 0;

    memset(&result, 0, sizeof(result));
    if (EspNativeGameplayEventChain_resumeDialog(&close, &result) !=
            ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK) return 0;
    /* Event 1 is the high nibble of the first packed state byte. No remove
     * flags are set in this source event. Compare ALL other script bytes. */
    {
        uint8_t old = beforeScript.storage[0];
        beforeScript.storage[0] = (uint8_t)((old & 15U) | (nextState << 4U));
        int exact = playerEquals(&expected) && scriptEquals(&beforeScript);
        beforeScript.storage[0] = old;
        if (!exact || EspNativeAudioIntent_count() != audioBefore) {
            (void)EspNativeGameplayEventChain_rollbackDialogResume(&result);
            return 0;
        }
    }
    if (rollback) {
        return EspNativeGameplayEventChain_rollbackDialogResume(&result) &&
               playerEquals(&before) && scriptEquals(&beforeScript) &&
               EspNativeAudioIntent_count() == audioBefore && invariants();
    }
    if (!paint() || !EspNativeGameplayEventChain_commit(&result)) return 0;
    beforeScript.storage[0] = (uint8_t)((beforeScript.storage[0] & 15U) | (nextState << 4U));
    if (!playerEquals(&expected) || !scriptEquals(&beforeScript) || !invariants() ||
        EspNativeAudioIntent_count() != audioBefore + (heal ? 1U : 0U)) return 0;
    if (heal) {
        const EspNativeAudioIntent* sound = EspNativeAudioIntent_last();
        if (!sound || sound->resourceId != 5134U || sound->priority != 3U ||
            sound->flags != 0U) return 0;
    }
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DOCTOR DETAIL doctor offset=%u hp=%u->%u/%u state=%u audioDelta=%u rng=exact\n", "[CYDTEST] W1 1007 %u %u %u %u %u %u !\n"),
           (unsigned)offset, (unsigned)(before.param1 & 255U),
           (unsigned)(expected.param1 & 255U), (unsigned)((before.param1 >> 8U) & 255U),
           (unsigned)nextState, (unsigned)(EspNativeAudioIntent_count() - audioBefore));
    return 1;
}

static int storeCase(void) {
    EspMapEventRef ref;
    EspMapEventDescriptor descriptor;
    EspMapByteCode command;
    EspNativeGameplayPlayerState player;
    uint32_t audio = EspNativeAudioIntent_count();
    if (!EspMapEvents_findByTile(527U, &ref) || ref.index != STORE ||
        !EspMapEvents_describe(&ref, &descriptor) || descriptor.commandCount != 1U ||
        !EspMapEvents_getCommand(&descriptor, 0U, &command) ||
        command.id != 33U || command.arg1 != 0U || command.arg2 != 0x100U ||
        !EspNativeGameplayPlayerState_snapshot(&player) ||
        !EspMapScriptState_snapshot(&beforeScript) ||
        !EspNativeGameplayStore_begin((uint8_t)command.arg1, STORE, 0U) ||
        EspNativeGameplayStore_handleTap(80, 60) != 1 ||
        EspNativeGameplayStore_handleTap(60, 110) != 2) return 0;
    EspNativeGameplayStore_finishClose();
    return paint() && playerEquals(&player) && scriptEquals(&beforeScript) &&
           EspNativeAudioIntent_count() == audio && invariants();
}



typedef struct {
    const char* name;
    uint32_t crc;
    uint16_t tile, event, first, waitMs;
    uint8_t map, count, state, finalState, offset, modal, second;
    uint8_t resource, initial, finalValue, gate, refusal, note;
} P2Case;

/* resource: 0 none, 1 armor, 2 credits, 3 HP.  Seed only RAM. */
static const P2Case p2Cases[] = {
    {"sector2-intro",0xf39f0256U,461,29,67,1000,3,13,0,1,0,0,3,0,0,0,0,0,1},
    {"sector2-armor-refused",0xf39f0256U,461,29,67,0,3,13,1,1,5,0,0,1,9,9,1,1,0},
    {"sector2-armor-paid",0xf39f0256U,461,29,67,0,3,13,1,2,5,10,0,1,15,5,1,0,1},
    {"sector5-credit-refused",0x58fbefaeU,382,26,74,0,6,18,2,2,4,0,0,2,19,19,1,1,0},
    {"sector5-credit-paid",0x58fbefaeU,382,26,74,0,6,18,2,3,4,5,0,2,31,11,1,0,0},
    {"sector5-credit-grant",0x58fbefaeU,382,26,74,500,6,18,5,6,12,12,15,2,11,31,0,0,0},
    {"junction-destroyed-heal",0x04cf8f8aU,839,44,155,300,10,14,1,2,2,2,6,3,18,30,0,0,0}
};

static void p2ExpectedState(uint16_t event, uint8_t state) {
    unsigned shift = 4U * (event & 1U);
    beforeScript.storage[event >> 1U] =
        (uint8_t)((beforeScript.storage[event >> 1U] & ~(15U << shift)) | (state << shift));
}

static void p2ExpectedRemoved(uint16_t global) {
    beforeScript.storage[beforeScript.eventStateBytes + (global >> 3U)] |=
        (uint8_t)(1U << (global & 7U));
}

static void p2Resource(EspNativeGameplayPlayerState* player, uint8_t resource, uint8_t value) {
    if (resource == 1U) player->param1 = (player->param1 & 0xff00ffffU) | ((uint32_t)value << 16U);
    if (resource == 2U) player->credits = value;
    if (resource == 3U) player->param1 = (player->param1 & 0xffffff00U) | value;
}

static int p2Close(const P2Case* c, uint8_t offset, int standalone,
                   EspNativeGameplayDialogResumeStatus expected) {
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogInputStatus input;
    unsigned clicks = 0;
    do {
        memset(&close, 0, sizeof(close));
        input = EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);
        if (++clicks > 200U) return 0;
    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DIALOG CLOSE event=%u offset=%u input=%u expectedResume=%u packOpen=%u\n", "[CYDTEST] W1 1008 %u %u %u %u %u !\n"),
           (unsigned)c->event,(unsigned)offset,(unsigned)input,
           (unsigned)expected,(unsigned)EspAssetPack_isOpen());
    if (standalone) return input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_STANDALONE && paint();
    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||
        close.sourceEventIndex != c->event || close.sourceCommandOffset != offset) return 0;
    if (EspNativeGameplayEventChain_resumeDialog(&close,&result) != expected) return 0;
    if (expected == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED)
        return EspNativeGameplayEventChain_isWaiting();
    return paint() && EspNativeGameplayEventChain_commit(&result);
}


static int restore(void){
    if(!captured)return 0;
    EspNativeGameplayDialog_reset();
    EspNativeGameplayStore_reset();
    EspNativeGameplayEventChain_reset();
    EspNativeGameplayNotePrefix_reset();
    return EspNativeGameplayPlayerState_restore(&originalPlayer)&&
        EspMapScriptState_restore(&originalScript)&&playerEquals(&originalPlayer)&&
        scriptEquals(&originalScript)&&invariants();
}
/* Preserve original four stable case IDs. One bounded lazy test lease. */
#define DIALOG_CASE_COUNT (sizeof(maps)+GIVEMAP_CASE_COUNT)
static uint8_t dialogMap(uint8_t id){
    return id<=sizeof(maps)?maps[id-1U]:giveMapCases[id-sizeof(maps)-1U].map;
}
static int giveSetBit(uint8_t* bits,uint32_t i){
    const uint8_t mask=(uint8_t)(1U<<(i&7U));
    const int changed=!(bits[i>>3U]&mask);
    bits[i>>3U]|=mask;
    return changed;
}
static int giveExpected(GiveMapBaseline* b,const GiveMapFixture* f){
    EspMapEventRef ref;
    EspMapEventDescriptor d;
    uint8_t value;
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!runtime||runtime->sourceCrc32!=f->crc||
       !EspMapEvents_findByTile(f->tile,&ref)||ref.index!=f->event||
       !EspMapEvents_describe(&ref,&d)||d.firstCommandIndex!=f->first||
       d.commandCount!=f->count||
       !EspMapScriptState_getEventState(f->event,&value)||value!=0U||
       !EspMapAutomapState_snapshot(&b->initialMap)||
       !EspMapScriptState_snapshot(&b->initialScript)||
       !EspNativeGameplayPlayerState_snapshot(&b->player)||
       !snapshotWorld(b->initialWorld))return 0;
    for(uint8_t i=0;i<f->count;++i){
        EspMapByteCode code;
        if(!EspMapEvents_getCommand(&d,i,&code)||code.id!=f->code[i].id||
           code.arg1!=f->code[i].arg1||code.arg2!=f->code[i].arg2||
           !EspMapScriptState_isCommandRemoved(f->first+i,&value)||value)return 0;
    }
    if(f->otherEvent!=UINT16_MAX&&(!EspMapEvents_findByTile(f->otherTile,&ref)||
       ref.index!=f->otherEvent))return 0;
    if(f->finalState==0U&&(EspMapEvents_findByTile(217U,&ref)||
       EspMapEvents_findByTile(248U,&ref)))return 0;
    b->rng=*EspNativeProcessRng_live();
    b->audio=EspNativeAudioIntent_count();
    b->grantedMap=b->initialMap;
    for(uint32_t i=0;i<b->grantedMap.lineCount;++i){
        EspMapLine line;
        if(!EspMapRuntime_getLine(i,&line))return 0;
        if(!(line.flags&0x20U))
            b->grantedMap.lineRevealedCount+=(uint16_t)giveSetBit(b->grantedMap.lineBits,i);
    }
    for(uint32_t i=0;i<b->grantedMap.spriteCount;++i)
        b->grantedMap.spriteRevealedCount+=(uint16_t)giveSetBit(b->grantedMap.spriteBits,i);
    for(uint32_t i=0;i<1024U;++i){
        if(!EspMapState_getTileFlags(i,&value))return 0;
        if(value&0x04U)(void)giveSetBit(b->grantedMap.visitedBits,i);
    }
    return 1;
}
static void giveState(EspMapScriptStateSnapshot* s,uint16_t event,uint8_t state){
    unsigned shift=4U*(event&1U);
    s->storage[event>>1U]=(uint8_t)((s->storage[event>>1U]&~(15U<<shift))|(state<<shift));
}
static int giveExact(GiveMapBaseline* b,const GiveMapFixture* f,int granted,int completed){
    uint32_t now[4];
    Render_t* render=EspNativeRootOwners_live()->render;
    b->expectedScript=b->initialScript;
    if(granted&&f->otherEvent!=UINT16_MAX)giveState(&b->expectedScript,f->otherEvent,1U);
    if(completed)giveState(&b->expectedScript,f->event,f->finalState);
    return render&&!render->shapeData&&!render->mediaTexels&&
        Esp32PlatformVideo_framebufferSizeBytes()==38400U&&
        playerEquals(&b->player)&&
        memcmp(&b->rng,EspNativeProcessRng_live(),sizeof(b->rng))==0&&
        EspNativeAudioIntent_count()==b->audio&&
        EspMapScriptState_snapshot(&b->actualScript)&&
        memcmp(&b->expectedScript,&b->actualScript,sizeof(b->actualScript))==0&&
        EspMapAutomapState_snapshot(&b->actualMap)&&
        memcmp(granted?&b->grantedMap:&b->initialMap,&b->actualMap,sizeof(b->actualMap))==0&&
        snapshotWorld(now)&&now[1]==b->initialWorld[1]&&now[2]==b->initialWorld[2]&&
        (granted||memcmp(now,b->initialWorld,sizeof(now))==0);
}
static int giveOpen(const GiveMapFixture* f,uint8_t offset){
    const uint32_t flags=ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS;
    EspNativeGameplayDialogResumeResult result;
    if(offset==f->firstDialog&&offset!=0U){
        if(EspNativeGameplayEventChain_preflight(f->event,0U,flags)!=
            ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK||
           EspNativeGameplayEventChain_execute(f->event,0U,flags,&result)!=
            ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED||result.rollbackAvailable)return 0;
    }else if(EspNativeGameplayNotePrefix_beginDialog(f->event,offset,flags)!=
        ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK)return 0;
    return EspNativeGameplayDialog_isActive();
}
static int giveClose(const GiveMapFixture* f,uint8_t offset,
    EspNativeGameplayDialogResumeResult* result,EspNativeGameplayDialogResumeStatus expected){
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogInputStatus input;
    unsigned clicks=0;
    do{
        input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&close);
        if(++clicks>200U)return 0;
    }while(input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    return input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME&&
        close.sourceEventIndex==f->event&&close.sourceCommandOffset==offset&&
        close.dialogCodeId==f->code[offset].id&&
        close.backAllowed==(f->code[offset].id==8U)&&!EspAssetPack_isOpen()&&
        EspNativeGameplayEventChain_resumeDialog(&close,result)==expected;
}
static CydTestResult givemapStep(DialogCase* c,const GiveMapFixture* f){
    if(!c->give){
        const CydTestResult status=CydTestLive_poll(&c->live);
        if(status!=CYD_TEST_PASS)return status;
        c->give=(GiveMapBaseline*)calloc(1,sizeof(*c->give));
        if(!c->give||!giveExpected(c->give,f))return failure("givemap-fixture");
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-GIVEMAP BEGIN map=%u event=%u tile=%u first=%u count=%u crc=%08lx firstDialog=%u baselineBytes=%u session=1 checkpoint=none\n", "[CYDTEST] W1 1009 %u %u %u %u %u %08lx %u %u !\n"),
            (unsigned)f->map,(unsigned)f->event,(unsigned)f->tile,(unsigned)f->first,
            (unsigned)f->count,(unsigned long)f->crc,(unsigned)f->firstDialog,(unsigned)sizeof(*c->give));
        return CYD_TEST_AGAIN;
    }
    GiveMapBaseline* b=c->give;
    EspNativeGameplayDialogResumeResult result;
    const int prefix=f->firstDialog!=0U;
    if(b->stage==0U){
        EspNativeGameplayDialogClose close;
        const int back=f->code[f->firstDialog].id==8U;
        if(!giveOpen(f,f->firstDialog)||!giveExact(b,f,prefix,0))return failure("givemap-open");
        const EspNativeGameplayDialogInputStatus input=EspNativeGameplayDialog_handleAction(
            ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN,&close);
        if(back){
            if(input!=ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_CANCEL||close.resumeRequested||
               EspAssetPack_isOpen()||!giveExact(b,f,prefix,0)||!paint()||
               !giveOpen(f,f->firstDialog))return failure("givemap-back");
        }else if(input!=ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_IGNORED||
                 !EspNativeGameplayDialog_isActive())return failure("givemap-no-back");
        if(!giveClose(f,f->firstDialog,&result,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK)||
           !giveExact(b,f,1,1)||!result.rollbackAvailable||
           !EspNativeGameplayEventChain_rollbackDialogResume(&result)||
           !giveExact(b,f,prefix,0)||!paint())return failure("givemap-rollback");
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-GIVEMAP ROLLBACK map=%u event=%u prefix=exact back=%s\n", "[CYDTEST] W1 1090 %u %u %s !\n"),
            (unsigned)f->map,(unsigned)f->event,back?"cancel":"ignored");
        ++b->stage;
        return CYD_TEST_AGAIN;
    }
    if(b->stage==1U){
        if(!giveOpen(f,f->firstDialog)||
           !giveClose(f,f->firstDialog,&result,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK)||
           !giveExact(b,f,1,1)||!paint()||!EspNativeGameplayEventChain_commit(&result)||
           EspNativeGameplayEventChain_rollbackDialogResume(&result))
            return failure("givemap-commit");
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-GIVEMAP COMMIT map=%u event=%u state=%u reveal=exact\n", "[CYDTEST] W1 1010 %u %u %u !\n"),
            (unsigned)f->map,(unsigned)f->event,(unsigned)f->finalState);
        ++b->stage;
        return CYD_TEST_AGAIN;
    }
    const uint8_t repeat=f->finalState?(uint8_t)(f->count-1U):f->firstDialog;
    if(!giveOpen(f,repeat)||!giveExact(b,f,1,1)||
       !giveClose(f,repeat,&result,f->finalState?ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND:
          ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK)||result.mutated||!paint()||
       !EspNativeGameplayEventChain_commit(&result)||!giveExact(b,f,1,1)||
       !EspMapScriptState_restore(&b->initialScript)||!EspMapAutomapState_restore(&b->initialMap)||
       !giveExact(b,f,0,0)||EspAssetPack_isOpen()||EspNativeGameplayDialog_isActive()||
       !CydTestFixture_matchesResidentRuntime(&c->live.source))return failure("givemap-repeat-restore");
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-GIVEMAP PASS map=%u event=%u state=%u repeat=%u missingTargets=%u reveal=exact script=exact player=exact rng=exact rollback=exact immutable=1 saveFileIO=none\n", "[CYDTEST] W1 1011 %u %u %u %u %u !\n"),
        (unsigned)f->map,(unsigned)f->event,(unsigned)f->finalState,(unsigned)repeat,
        f->finalState?0U:2U);
    return CYD_TEST_PASS;
}
static CydTestResult setup(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>DIALOG_CASE_COUNT||c->base||c->give||c->live.owns)return CYD_TEST_FAIL;
    return CydTestLive_begin(&c->live,dialogMap(id),probeMs())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static CydTestResult doctorStep(void){
    static const char* names[]={"rollback-injured","commit-injured","dialog-state1","dialog-state2","dialog-state3","heal-at-full","store"};
    static const uint8_t states[]={0,1,2,3,0,1,1};
    const uint32_t before=EspNativeAudioIntent_count();
    int ok=0;
    switch(phase){
    case 0:ok=doctor(0,1,1,1);break;
    case 1:ok=doctor(0,1,1,0);break;
    case 2:ok=doctor(5,2,0,0);break;
    case 3:ok=doctor(7,3,0,0);break;
    case 4:ok=doctor(9,0,0,0);break;
    case 5:ok=doctor(0,1,1,0);break;
    case 6:ok=storeCase();break;
    default:return CYD_TEST_FAIL;
    }
    uint8_t state=255U;
    const EspNativeGameplayPlayerState* player=EspNativeGameplayPlayerState_view();
    if(!ok||!player||!EspMapScriptState_getEventState(DOCTOR,&state)||state!=states[phase]||
       (player->param1&255U)!=(phase==0U?18U:30U)||
       EspNativeAudioIntent_count()-before!=(phase==1U||phase==5U?1U:0U))
        return failure(names[phase]);
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DOCTOR PASS name=%s state=%u hp=%u audioDelta=%lu rng=exact\n", "[CYDTEST] W1 1091 %s %u %u %lu !\n"),
        names[phase],(unsigned)state,(unsigned)(player->param1&255U),
        (unsigned long)(EspNativeAudioIntent_count()-before));
    return ++phase==7U?CYD_TEST_PASS:CYD_TEST_AGAIN;
}
static CydTestResult p2Step(uint8_t end){
    const P2Case* c=&p2Cases[p2Case];
    const uint32_t flags=ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS;
    EspNativeGameplayDialogResumeResult result;
    uint16_t noteLen=0;
    if (p2Stage == 0U) {
        EspMapEventRef ref;
        EspMapEventDescriptor descriptor;
        EspNativeGameplayPlayerState seed;
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DIALOG CASE name=%s map=%u event=%u\n", "[CYDTEST] W1 1092 %s %u %u !\n"),c->name,(unsigned)c->map,(unsigned)c->event);
        if (!EspMapEvents_findByTile(c->tile,&ref) || ref.index != c->event ||
            !EspMapEvents_describe(&ref,&descriptor) || descriptor.commandCount != c->count ||
            descriptor.firstCommandIndex != c->first ||
            !EspNativeGameplayPlayerState_snapshot(&seed) ||
            !EspMapScriptState_setEventState(c->event,c->state)) return failure("case-seed");
        p2Resource(&seed,c->resource,c->initial);
        if (!EspNativeGameplayPlayerState_restore(&seed) ||
            !EspMapScriptState_snapshot(&beforeScript) || !invariants()) return failure("case-baseline");
        p2Expected = seed;
        p2Resource(&p2Expected,c->resource,c->finalValue);
        p2Audio = EspNativeAudioIntent_count();
        (void)EspNativeGameplayNotePrefix_text(&p2NoteBefore);
        if (c->gate) {
            if (EspNativeGameplayEventChain_execute(c->event,c->offset,flags,&result) !=
                ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED ||
                !EspNativeGameplayDialog_isActive()) return failure("gate-open");
            if (c->resource == 1U && !c->refusal) {
                p2ExpectedState(26U,1U);
                p2ExpectedState(48U,1U);
                p2ExpectedRemoved(76U);
                if (!playerEquals(&p2Expected) || !scriptEquals(&beforeScript))
                    return failure("armor-prefix");
            } else if (!playerEquals(&seed) || !scriptEquals(&beforeScript))
                return failure("gate-prefix");
        } else if (EspNativeGameplayNotePrefix_beginDialog(c->event,c->offset,flags) !=
                   ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK ||
                   !playerEquals(&seed) || !scriptEquals(&beforeScript))
            return failure("dialog-open");
        if (c->waitMs) {
            if (!p2Close(c,c->modal,0,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED) ||
                !playerEquals(&p2Expected) || !scriptEquals(&beforeScript))
                return failure("wait-arm");
            p2WaitStart = probeMs();
            p2Stage = 2U;
            return CYD_TEST_AGAIN;
        }
        if (!p2Close(c,c->modal,c->refusal,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK))
            return failure("dialog-close");
    } else if (p2Stage == 2U) {
        uint32_t elapsed;
        if (!EspNativeGameplayEventChain_serviceWait(EspNativeRootOwners_live()->render))
            return failure("wait-service");
        elapsed = probeMs() - p2WaitStart;
        if (elapsed > 15000U) return failure("wait-timeout");
        if (EspNativeGameplayEventChain_isWaiting()) return CYD_TEST_AGAIN;
        if (elapsed < c->waitMs || !EspNativeGameplayDialog_isActive())
            return failure("wait-early-or-no-modal");
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DIALOG WAIT minimum=%u elapsed=%lu\n", "[CYDTEST] W1 1012 %u %lu !\n"),(unsigned)c->waitMs,(unsigned long)elapsed);
        if (!p2Close(c,c->second,0,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK))
            return failure("second-dialog-close");
        if (p2Case == 0U) p2ExpectedRemoved(69U);
    } else return failure("case-stage");
    p2ExpectedState(c->event,c->finalState);
    (void)EspNativeGameplayNotePrefix_text(&noteLen);
    if (!playerEquals(&p2Expected) || !scriptEquals(&beforeScript) || !invariants() ||
        EspNativeGameplayEventChain_isWaiting() || EspNativeAudioIntent_count() != p2Audio ||
        (c->note ? noteLen <= p2NoteBefore : noteLen != p2NoteBefore))
        return failure("case-invariants");
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-DIALOG PASS name=%s state=%u resource=%u value=%u noteBytes=%u rng=exact\n", "[CYDTEST] W1 1093 %s %u %u %u %u !\n"),
           c->name,(unsigned)c->finalState,(unsigned)c->resource,(unsigned)c->finalValue,(unsigned)noteLen);

    p2Stage=0;
    return ++p2Case==end?CYD_TEST_PASS:CYD_TEST_AGAIN;
}
static CydTestResult step(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>DIALOG_CASE_COUNT)return CYD_TEST_FAIL;
    if(id>sizeof(maps))return givemapStep(c,&giveMapCases[id-sizeof(maps)-1U]);
    const uint8_t map=maps[id-1U];
    if(!c->base){
        const CydTestResult status=CydTestLive_poll(&c->live);
        if(status!=CYD_TEST_PASS)return status;
        const EspMapRuntimeView* runtime=EspMapRuntime_view();
        c->base=(DialogBaseline*)calloc(1,sizeof(*c->base));
        if(!c->base||!runtime||runtime->sourceCrc32!=(id==1U?0x4a2c5800U:p2Cases[starts[id-1U]].crc)||
           !EspNativeGameplayPlayerState_snapshot(&originalPlayer)||
           !EspMapScriptState_snapshot(&originalScript)||!snapshotWorld(world))return failure("baseline");
        originalRng=*EspNativeProcessRng_live();
        captured=1U;
        p2Case=starts[id-1U];
        if(id==1U){
            EspMapEventRef ref;
            EspNativeGameplayPlayerState injured=originalPlayer;
            if(runtime->eventCount!=66U||runtime->byteCodeCount!=319U||
               !EspMapEvents_findByTile(558U,&ref)||ref.index!=DOCTOR||
               ((injured.param1>>8U)&255U)!=30U)return failure("doctor-fixture");
            injured.param1=(injured.param1&0xffffff00U)|18U;
            if(!EspNativeGameplayPlayerState_restore(&injured)||
               !EspMapScriptState_setEventState(DOCTOR,0U))return failure("doctor-seed");
        }
        if(!invariants())return failure("baseline-invariants");
        printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-MODAL BEGIN map=%u cases=%u session=1 audio=intents-only checkpoint=none baselineBytes=%u\n", "[CYDTEST] W1 1013 %u %u %u !\n"),
            (unsigned)map,(unsigned)(id==1U?7U:ends[id-1U]-starts[id-1U]),(unsigned)sizeof(*c->base));
        return CYD_TEST_AGAIN;
    }
    const CydTestResult status=id==1U?doctorStep():p2Step(ends[id-1U]);
    if(status!=CYD_TEST_PASS)return status;
    if(!restore()||!CydTestFixture_matchesResidentRuntime(&c->live.source))return failure("restore");
    captured=0;
    printf(CYD_TEST_WIRE("[CYDTEST] SCRIPT-MODAL PASS map=%u cases=%u player=exact script=exact world=exact rng=exact immutable=1 audio=intents-only\n", "[CYDTEST] W1 1014 %u %u !\n"),
        (unsigned)map,(unsigned)(id==1U?7U:ends[id-1U]-starts[id-1U]));
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if((c->base&&captured)||c->give){
        EspNativeGameplayDialog_reset();
        EspNativeGameplayStore_reset();
        EspNativeGameplayEventChain_reset();
        EspNativeGameplayNotePrefix_reset();
    }
    free(c->base);c->base=NULL;
    free(c->give);c->give=NULL;
    const int ok=CydTestLive_release(&c->live);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=DIALOG_CASE_COUNT?(unsigned)dialogMap(id):0U,(unsigned)ok);
    return ok;
}
CYD_TEST_LAZY_CALLBACKS(contextLazy, DialogCase, contextOwner, setup, step, teardown)
const CydTestSuite cydTestScriptDialogSuite={
    "scripts_dialog",(uint8_t)DIALOG_CASE_COUNT,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,
    "SCRIPTS DIALOG",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)
};
#endif
