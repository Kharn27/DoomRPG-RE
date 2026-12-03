/* P1/P2 original semantic modal oracles, fresh isolated resident sessions.
 * The runner intentionally does not service audio or spatial SELECT input. */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_live.h"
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
#include "esp_audio_entrance_music.h"
#include "esp_audio_loading_route.h"
#include "esp_audio_entrance_heap_guard.h"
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
#include <esp_heap_caps.h>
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
typedef struct { CydTestLive live; DialogBaseline* base; } DialogCase;
static DialogCase context;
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
    printf("[CYDTEST] SCRIPT-DOCTOR DETAIL doctor offset=%u hp=%u->%u/%u state=%u audioDelta=%u rng=exact\n",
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
    printf("[CYDTEST] SCRIPT-DIALOG CLOSE event=%u offset=%u input=%u expectedResume=%u packOpen=%u\n",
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
static CydTestResult setup(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(maps)||c->base||c->live.owns)return CYD_TEST_FAIL;
    return CydTestLive_begin(&c->live,maps[id-1U],probeMs())?CYD_TEST_PASS:CYD_TEST_FAIL;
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
    printf("[CYDTEST] SCRIPT-DOCTOR PASS name=%s state=%u hp=%u audioDelta=%lu rng=exact\n",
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
        printf("[CYDTEST] SCRIPT-DIALOG CASE name=%s map=%u event=%u\n",c->name,(unsigned)c->map,(unsigned)c->event);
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
        printf("[CYDTEST] SCRIPT-DIALOG WAIT minimum=%u elapsed=%lu\n",(unsigned)c->waitMs,(unsigned long)elapsed);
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
    printf("[CYDTEST] SCRIPT-DIALOG PASS name=%s state=%u resource=%u value=%u noteBytes=%u rng=exact\n",
           c->name,(unsigned)c->finalState,(unsigned)c->resource,(unsigned)c->finalValue,(unsigned)noteLen);

    p2Stage=0;
    return ++p2Case==end?CYD_TEST_PASS:CYD_TEST_AGAIN;
}
static int captureBaseline(DialogCase* c,uint8_t id){
        const EspMapRuntimeView* runtime=EspMapRuntime_view();
        c->base=(DialogBaseline*)calloc(1,sizeof(*c->base));
        if(!c->base||!runtime||runtime->sourceCrc32!=(id==1U?0x4a2c5800U:p2Cases[starts[id-1U]].crc)||
           !EspNativeGameplayPlayerState_snapshot(&originalPlayer)||
           !EspMapScriptState_snapshot(&originalScript)||!snapshotWorld(world))return 0;
        originalRng=*EspNativeProcessRng_live();
        captured=1U;
        p2Case=starts[id-1U];
        if(id==1U){
            EspMapEventRef ref;
            EspNativeGameplayPlayerState injured=originalPlayer;
            if(runtime->eventCount!=66U||runtime->byteCodeCount!=319U||
               !EspMapEvents_findByTile(558U,&ref)||ref.index!=DOCTOR||
               ((injured.param1>>8U)&255U)!=30U)return 0;
            injured.param1=(injured.param1&0xffffff00U)|18U;
            if(!EspNativeGameplayPlayerState_restore(&injured)||
               !EspMapScriptState_setEventState(DOCTOR,0U))return 0;
        }
        if(!invariants())return 0;
    return 1;
}
static CydTestResult step(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(maps))return CYD_TEST_FAIL;
    const uint8_t map=maps[id-1U];
    if(!c->base){
        const CydTestResult status=CydTestLive_poll(&c->live);
        if(status!=CYD_TEST_PASS)return status;
        if(!captureBaseline(c,id))return failure("baseline");
        printf("[CYDTEST] SCRIPT-MODAL BEGIN map=%u cases=%u session=1 audio=intents-only checkpoint=none baselineBytes=%u\n",
            (unsigned)map,(unsigned)(id==1U?7U:ends[id-1U]-starts[id-1U]),(unsigned)sizeof(*c->base));
        return CYD_TEST_AGAIN;
    }
    const CydTestResult status=id==1U?doctorStep():p2Step(ends[id-1U]);
    if(status!=CYD_TEST_PASS)return status;
    if(!restore()||!CydTestFixture_matchesResidentRuntime(&c->live.source))return failure("restore");
    captured=0;
    printf("[CYDTEST] SCRIPT-MODAL PASS map=%u cases=%u player=exact script=exact world=exact rng=exact immutable=1 audio=intents-only\n",
        (unsigned)map,(unsigned)(id==1U?7U:ends[id-1U]-starts[id-1U]));
    return CYD_TEST_PASS;
}
static int teardown(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c->base&&captured){
        EspNativeGameplayDialog_reset();
        EspNativeGameplayStore_reset();
        EspNativeGameplayEventChain_reset();
        EspNativeGameplayNotePrefix_reset();
    }
    free(c->base);c->base=NULL;
    const int ok=CydTestLive_release(&c->live);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=sizeof(maps)?(unsigned)maps[id-1U]:0U,(unsigned)ok);
    return ok;
}
const CydTestSuite cydTestScriptDialogSuite={
    "scripts_dialog",4U,60000U,setup,step,teardown,
    "SCRIPTS DIALOG",CYD_TEST_LIVE_GAMEPLAY,&context
};

/* Isolated real audio leases, shared dialog context: no modal snapshot
 * on sight/reserve maps, no additional renderer or audio owner. */
static const uint8_t audioMaps[]={3U,10U,8U,9U,6U};
static struct {
    uint32_t start,fence,fenceSequence,heapBefore;
    uint8_t owned,fenceSet,started,passed;
} audioCase;
static int audioStatsClean(const EspNativeAudioIntentStats* a){
    return !a->queueOverflow&&!a->consumerCursorGap&&!a->audibleSfxDropped&&
           !a->handoffDiscarded;
}
static int admissionOk(const EspEntranceMusicCydView* v){
    return EspAudioMusic_heapBeforeRingOk(v->preHeap,v->preLargest)&&
           EspAudioMusic_heapAfterRingOk(v->ringAllocated,v->postHeap,v->postLargest);
}
static CydTestResult audioSetup(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(audioMaps)||c->base||c->live.owns||
       audioCase.owned||!EspEntranceMusic_cydTestIdle()||
       !EspNativeAudioIntent_isSoundEnabled())return CYD_TEST_FAIL;
    memset(&audioCase,0,sizeof(audioCase));
    return CydTestLive_begin(&c->live,audioMaps[id-1U],probeMs())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static int sightIdOk(uint8_t map,uint16_t sound){
    return (map==3U&&(sound==5070U||sound==5071U))||
           (map==10U&&sound==5125U)||(map==8U&&sound==5087U);
}
static CydTestResult audioStep(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(audioMaps))return CYD_TEST_FAIL;
    const uint8_t map=audioMaps[id-1U];
    EspNativeAudioIntentStats a={0};
    EspEntranceMusicCydView v={0};
    if(!audioCase.started){
        const CydTestResult q=CydTestLive_poll(&c->live);
        if(q!=CYD_TEST_PASS)return q;
        EspNativeAudioIntent_getStats(&a);
        if(!EspEntranceMusic_cydTestIdle()||!audioStatsClean(&a)||
           a.pending||a.consumed||EspNativeAudioIntent_count()||EspAssetPack_isOpen())
            return failure("audio-baseline");
        audioCase.owned=1U;
        audioCase.started=1U;
        audioCase.start=probeMs();
        audioCase.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        printf("[CYDTEST] SCRIPT-AUDIO BEGIN map=%u owner=production checkpoint=none\n",map);
    }
    if(!audioCase.owned||EspAssetPack_isOpen())return failure("audio-lease");
    EspEntranceMusic_service(true,true);
    EspEntranceMusic_cydTestView(&v);
    EspNativeAudioIntent_getStats(&a);
    const uint32_t elapsed=probeMs()-audioCase.start;
    const uint32_t published=EspNativeAudioIntent_count();
    if(!audioStatsClean(&a)||v.rejected||v.underruns||v.recoveries)
        return failure("audio-loss");
    if(id==5U&&(v.guard==1U||v.guard==2U)){
        const int valid=v.transportPhase==0U&&!published&&!a.pending&&!a.consumed&&
            (v.guard==1U?!EspAudioMusic_heapBeforeRingOk(v.preHeap,v.preLargest):
             EspAudioMusic_heapBeforeRingOk(v.preHeap,v.preLargest)&&
             !EspAudioMusic_heapAfterRingOk(v.ringAllocated,v.postHeap,v.postLargest));
        if(!valid||!CydTestFixture_matchesResidentRuntime(&c->live.source))
            return failure("audio-reserve-guard");
        printf("[CYDTEST] SCRIPT-AUDIO RESERVE PASS map=6 guard=%u preHeap=%lu preLargest=%lu postHeap=%lu postLargest=%lu allocated=%u playback=no\n",
            v.guard,(unsigned long)v.preHeap,(unsigned long)v.preLargest,
            (unsigned long)v.postHeap,(unsigned long)v.postLargest,v.ringAllocated);
        audioCase.passed=1U;
        return CYD_TEST_PASS;
    }
    if(v.guard==1U||v.guard==2U||(v.guard==3U&&v.transportPhase==0U))
        return failure("audio-admission-or-transport");
    if(v.transportPhase!=3U)return elapsed<4000U?CYD_TEST_AGAIN:failure("audio-start-timeout");
    const EspAudioLoadingTrack expectedTrack=EspAudioLoadingRoute_forMap(map);
    const int expectsMusic=expectedTrack!=ESP_AUDIO_LOADING_TRACK_DEFERRED;
    if(v.guard!=3U||!admissionOk(&v)||v.sfxOnly==expectsMusic||
       v.track!=(uint8_t)expectedTrack||v.musicFileOpen!=expectsMusic||
       (expectsMusic?(!v.musicReads||!v.musicNonMid):(v.musicReads||v.musicNonMid)))
        return failure("audio-route");
    if(id==4U&&!c->base){
        if(published||a.pending||a.consumed||v.mixed||!captureBaseline(c,1U))
            return failure("audio-doctor-baseline");
        return CYD_TEST_AGAIN;
    }
    /* ACK alone is not playback: every voice must complete mixing and the
     * hardware reader must cross a captured writer fence AFTER completion.
     * Absolute cursors cannot wrap in a bounded 60-second lease. */
    if(a.pending||a.consumed!=published||v.mixed!=published||v.voices){
        audioCase.fenceSet=0U;
        return elapsed<(id==4U?40000U:4000U)?CYD_TEST_AGAIN:failure("audio-drain-timeout");
    }
    if(!audioCase.fenceSet||audioCase.fenceSequence!=published){
        audioCase.fence=v.writer;
        audioCase.fenceSequence=published;
        audioCase.fenceSet=1U;
    }
    if(v.reader<audioCase.fence)
        return elapsed<(id==4U?40000U:4000U)?CYD_TEST_AGAIN:failure("audio-fence-timeout");
    if(id==4U&&phase<7U){
        const CydTestResult q=doctorStep();
        audioCase.fenceSet=0U;
        return q==CYD_TEST_FAIL?q:CYD_TEST_AGAIN;
    }
    if(id!=4U&&elapsed<4000U)return CYD_TEST_AGAIN;
    const EspNativeAudioIntent* last=EspNativeAudioIntent_last();
    const uint16_t sound=last?last->resourceId:0U;
    if(!CydTestFixture_matchesResidentRuntime(&c->live.source))return failure("audio-immutable");
    if(id==5U){
        if(published||a.consumed||v.mixed||v.nonMid)
            return failure("audio-reserve-unexpected-sfx");
        printf("[CYDTEST] SCRIPT-AUDIO RESERVE PASS map=6 guard=3 preHeap=%lu preLargest=%lu postHeap=%lu postLargest=%lu allocated=%u playback=midpoint\n",
            (unsigned long)v.preHeap,(unsigned long)v.preLargest,
            (unsigned long)v.postHeap,(unsigned long)v.postLargest,v.ringAllocated);
    }else{
        if(!v.nonMid||published!=(id==4U?2U:1U)||
           (id==4U?sound!=5134U:!sightIdOk(map,sound)))
            return failure("audio-resource-or-signal");
        if(id==4U){
            if(!restore())return failure("audio-doctor-restore");
            captured=0U;
        }
        printf("[CYDTEST] SCRIPT-AUDIO PASS map=%u kind=%s id=%u elapsed=%lu consumed=%lu mixed=%lu non128=%lu reader=%lu fence=%lu discarded=%lu drop=%lu gap=%lu overflow=%lu pending=%u underruns=%lu recoveries=%lu preHeap=%lu preLargest=%lu postHeap=%lu postLargest=%lu sfxOnly=%u track=%s musicReads=%lu musicNon128=%lu witness=mix-plus-reader-not-speaker\n",
            map,id==4U?"heal":"sight",sound,(unsigned long)elapsed,
            (unsigned long)a.consumed,(unsigned long)v.mixed,(unsigned long)v.nonMid,
            (unsigned long)v.reader,(unsigned long)audioCase.fence,
            (unsigned long)a.handoffDiscarded,(unsigned long)a.audibleSfxDropped,
            (unsigned long)a.consumerCursorGap,(unsigned long)a.queueOverflow,a.pending,
            (unsigned long)v.underruns,(unsigned long)v.recoveries,
            (unsigned long)v.preHeap,(unsigned long)v.preLargest,
            (unsigned long)v.postHeap,(unsigned long)v.postLargest,v.sfxOnly,
            EspAudioLoadingRoute_trackName(expectedTrack),(unsigned long)v.musicReads,
            (unsigned long)v.musicNonMid);
    }
    audioCase.passed=1U;
    return CYD_TEST_PASS;
}
static int audioTeardown(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    EspNativeAudioIntentStats before={0},after={0};
    EspEntranceMusicCydView lastView={0};
    EspEntranceMusic_cydTestView(&lastView);
    EspNativeAudioIntent_getStats(&before);
    const int audioIdle=audioCase.owned?EspEntranceMusic_cydTestRelease():EspEntranceMusic_cydTestIdle();
    EspNativeAudioIntent_getStats(&after);
    const int clean=audioIdle&&(!audioCase.passed||
        (audioStatsClean(&after)&&!after.pending&&after.consumed==before.consumed&&
         !lastView.underruns&&!lastView.recoveries&&!lastView.rejected&&!lastView.voices));
    if(!audioIdle)return 0; /* never free map backing with a live audio owner */
    if(c->base&&captured){
        EspNativeGameplayDialog_reset();
        EspNativeGameplayStore_reset();
        EspNativeGameplayEventChain_reset();
        EspNativeGameplayNotePrefix_reset();
    }
    free(c->base);c->base=NULL;
    const uint32_t heapAfter=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    printf("[CYDTEST] SCRIPT-AUDIO OWNER map=%u idle=%u pending=%u discardDelta=%lu heapBefore=%lu heapAfter=%lu underruns=%lu recoveries=%lu\n",
        id&&id<=sizeof(audioMaps)?audioMaps[id-1U]:0U,(unsigned)audioIdle,
        after.pending,(unsigned long)(after.handoffDiscarded-before.handoffDiscarded),
        (unsigned long)audioCase.heapBefore,(unsigned long)heapAfter,
        (unsigned long)lastView.underruns,(unsigned long)lastView.recoveries);
    const int ok=CydTestLive_release(&c->live);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",
        id&&id<=sizeof(audioMaps)?audioMaps[id-1U]:0U,(unsigned)ok);
    memset(&audioCase,0,sizeof(audioCase));
    return ok&&clean;
}
const CydTestSuite cydTestScriptAudioSuite={
    "scripts_audio",5U,60000U,audioSetup,audioStep,audioTeardown,
    "SCRIPTS AUDIO",CYD_TEST_LIVE_GAMEPLAY,&context
};

/* AUDIO-MEMORY P1: measure real admission, not a playback acceptance gate.
 * Reuse existing exclusive live/dialog/audio contexts, no new map snapshot. */
static const uint8_t memoryMaps[]={1U,2U,3U,4U,5U,6U,7U,8U,9U,10U,12U};
static CydTestResult memorySetup(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(memoryMaps)||c->base||c->live.owns||
       audioCase.owned||!EspEntranceMusic_cydTestIdle()||
       !EspNativeAudioIntent_isSoundEnabled())return CYD_TEST_FAIL;
    memset(&audioCase,0,sizeof(audioCase));
    return CydTestLive_begin(&c->live,memoryMaps[id-1U],probeMs())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
static CydTestResult memoryStep(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    if(c!=&context||!id||id>sizeof(memoryMaps))return CYD_TEST_FAIL;
    const uint8_t map=memoryMaps[id-1U];
    const EspAudioLoadingTrack assigned=EspAudioLoadingRoute_forMap(map);
    const EspAudioLoadingTrack track=assigned==ESP_AUDIO_LOADING_TRACK_DEFERRED?
        ESP_AUDIO_LOADING_TRACK_M_E2M2:assigned;
    EspEntranceMusicCydView v={0};
    EspNativeAudioIntentStats a={0};
    if(!audioCase.started){
        const CydTestResult q=CydTestLive_poll(&c->live);
        if(q!=CYD_TEST_PASS)return q;
        EspNativeAudioIntent_getStats(&a);
        if(!audioStatsClean(&a)||a.pending||a.consumed||EspNativeAudioIntent_count()||
           !EspEntranceMusic_cydTestArmMemory(map))return failure("memory-admission-baseline");
        audioCase.owned=audioCase.started=1U;
        audioCase.start=probeMs();
        audioCase.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        printf("[CYDTEST] AUDIO-MEMORY BEGIN map=%u track=%s route=%s heap=%lu checkpoint=none\n",
            map,EspAudioLoadingRoute_trackName(track),assigned?"assigned":"test-only",
            (unsigned long)audioCase.heapBefore);
    }
    if(EspAssetPack_isOpen())return failure("memory-pack-open");
    EspEntranceMusic_service(true,true);
    EspEntranceMusic_cydTestView(&v);
    EspNativeAudioIntent_getStats(&a);
    const uint32_t elapsed=probeMs()-audioCase.start;
    const uint32_t published=EspNativeAudioIntent_count();
    if(!audioStatsClean(&a)||v.rejected||v.underruns||v.recoveries)
        return failure("memory-audio-loss");
    if(v.requestedTrack!=(uint8_t)track||v.preHeap!=audioCase.heapBefore)
        return failure("memory-route-or-heap");
    const char* decision=NULL;
    if(v.guard==1U){
        if(v.transportPhase||v.wavValid||v.ringAllocated||v.fileHeap||v.decodeHeap||
           v.postHeap||v.postLargest||published||a.pending||a.consumed||
           EspAudioMusic_heapBeforeRingOk(v.preHeap,v.preLargest))
            return failure("memory-pre-guard");
        decision="pre-reject";
    }else if(v.guard==2U){
        if(v.transportPhase||!v.wavValid||!v.fileHeap||!v.decodeHeap||
           v.fileHeap>v.preHeap||v.decodeHeap>v.fileHeap||v.postHeap>v.decodeHeap||
           published||a.pending||a.consumed||
           !EspAudioMusic_heapBeforeRingOk(v.preHeap,v.preLargest)||
           EspAudioMusic_heapAfterRingOk(v.ringAllocated,v.postHeap,v.postLargest))
            return failure("memory-post-guard");
        decision="post-reject";
    }else if(v.guard==3U){
        if(!v.wavValid||!v.fileHeap||!v.decodeHeap||v.fileHeap>v.preHeap||
           v.decodeHeap>v.fileHeap||v.postHeap>v.decodeHeap||
           !admissionOk(&v)||!v.transportPhase)return failure("memory-wav-or-transport");
        if(v.transportPhase!=3U)return elapsed<6000U?CYD_TEST_AGAIN:failure("memory-clock");
        if(v.sfxOnly||!v.musicFileOpen||v.track!=(uint8_t)track||
           !v.musicReads||!v.musicNonMid)return failure("memory-real-wav");
        if(elapsed<4000U||a.pending||v.voices||a.consumed!=published||v.mixed!=published){
            audioCase.fenceSet=0U;
            return elapsed<7000U?CYD_TEST_AGAIN:failure("memory-drain");
        }
        if(!audioCase.fenceSet||audioCase.fenceSequence!=published){
            audioCase.fence=v.writer;
            audioCase.fenceSequence=published;
            audioCase.fenceSet=1U;
        }
        if(v.reader<audioCase.fence)
            return elapsed<7500U?CYD_TEST_AGAIN:failure("memory-fence");
        if(v.reader<44000U||!v.nonMid)return failure("memory-signal");
        decision="playing";
    }else return failure("memory-no-decision");
    if(!CydTestFixture_matchesResidentRuntime(&c->live.source))
        return failure("memory-immutable");
    printf("[CYDTEST] AUDIO-MEMORY MEASURE map=%u track=%s result=%s guard=%u wav=%u allocated=%u pre=%lu preLargest=%lu file=%lu decode=%lu post=%lu postLargest=%lu reader=%lu fence=%lu reads=%lu musicNon128=%lu non128=%lu mixed=%lu consumed=%lu pending=%u drop=%lu gap=%lu overflow=%lu discarded=%lu underruns=%lu recoveries=%lu immutable=1\n",
        map,EspAudioLoadingRoute_trackName(track),decision,v.guard,v.wavValid,v.ringAllocated,
        (unsigned long)v.preHeap,(unsigned long)v.preLargest,(unsigned long)v.fileHeap,
        (unsigned long)v.decodeHeap,(unsigned long)v.postHeap,(unsigned long)v.postLargest,
        (unsigned long)v.reader,(unsigned long)audioCase.fence,(unsigned long)v.musicReads,
        (unsigned long)v.musicNonMid,(unsigned long)v.nonMid,(unsigned long)v.mixed,
        (unsigned long)a.consumed,a.pending,(unsigned long)a.audibleSfxDropped,
        (unsigned long)a.consumerCursorGap,(unsigned long)a.queueOverflow,
        (unsigned long)a.handoffDiscarded,(unsigned long)v.underruns,(unsigned long)v.recoveries);
    audioCase.passed=1U;
    return CYD_TEST_PASS;
}
static int memoryTeardown(void* p,uint8_t id){
    DialogCase* c=(DialogCase*)p;
    EspNativeAudioIntentStats before={0},after={0};
    EspEntranceMusicCydView last={0};
    EspEntranceMusic_cydTestView(&last);
    EspNativeAudioIntent_getStats(&before);
    const int idle=audioCase.owned?EspEntranceMusic_cydTestRelease():EspEntranceMusic_cydTestIdle();
    EspNativeAudioIntent_getStats(&after);
    if(!idle)return 0;
    const int clean=!audioCase.passed||(audioStatsClean(&after)&&!after.pending&&
        before.consumed==after.consumed&&!last.voices&&!last.rejected&&!last.underruns&&!last.recoveries);
    const uint8_t map=id&&id<=sizeof(memoryMaps)?memoryMaps[id-1U]:0U;
    printf("[CYDTEST] AUDIO-MEMORY OWNER map=%u idle=%u before=%lu after=%lu pending=%u discardDelta=%lu\n",
        map,(unsigned)idle,(unsigned long)audioCase.heapBefore,
        (unsigned long)heap_caps_get_free_size(MALLOC_CAP_8BIT),after.pending,
        (unsigned long)(after.handoffDiscarded-before.handoffDiscarded));
    const int ok=CydTestLive_release(&c->live);
    printf("[CYDTEST] LIVE-OWNER map=%u idle=%u root=retained\n",map,(unsigned)ok);
    memset(&audioCase,0,sizeof(audioCase));
    return clean&&ok;
}
const CydTestSuite cydTestAudioMemorySuite={
    "audio_memory",sizeof(memoryMaps),60000U,memorySetup,memoryStep,memoryTeardown,
    "AUDIO MEMORY",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
