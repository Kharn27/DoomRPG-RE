/* Real event/filter/opcode/continuation, frame compositor, dynamic-line scope,
 * PresentGate and capture painter. Raster/assets and external gameplay owners
 * are mocked below those real production boundaries, not renderTurn itself.
 * Raw sequence is the supplied event67 Serial witness, not a firmware special case. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "SDL.h"
#include "DoomRPG.h"
#include "Render.h"
#include "esp_map_automap_state.h"
#include "cyd_test_givemap_cases.h"
#include "esp_map_catalog.h"
#include "esp_map_line_texture_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_ui_intent.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_indexed_bmp.h"
#include "esp_native_first_frame.h"
#include "esp_native_plane_renderer.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_hud_direction.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_gameplay_present_gate.h"
#include "platform_video_c_bridge.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_player_view_state.h"
#ifdef PASSWORD_CORPUS_HOST
#include <stddef.h>
#include "esp_native_gameplay_password.h"
#include "esp_native_gameplay_modal_scratch.h"
typedef struct PasswordCorpusCase_s {
    uint16_t map,event,offset,state,denied,dialogOffset,dialogOpcode,code,prompt;
    const uint32_t* events; unsigned eventCount;
    const EspMapByteCode* codes; unsigned codeCount;
    const uint16_t* lengths; unsigned stringCount;
    const uint32_t* lineFlags; const uint16_t* lineTextures; unsigned lineCount;
    uint32_t expected[9];
    unsigned dialogCount,waitCount,topologyCount,soundCount,messageCount,restoreWeapons;
} PasswordCorpusCase;
#include "doomrpg-password-corpus.h"
static const PasswordCorpusCase* passwordCorpusCase;
static int corpusExecuting;
static uint8_t corpusOpen[1024], corpusLocked[1024];
static uint16_t corpusTexture[1024];
static uint32_t corpusDialogs[32], corpusTopology[32], corpusSounds[32], corpusMessages[32];
static unsigned corpusDialogCount,corpusTopologyCount,corpusSoundCount,corpusMessageCount;
static void corpusAppend(uint32_t* trace,unsigned* count,uint32_t value) {
    assert(*count<32U); trace[(*count)++]=value;
}
static uint32_t corpusHash(const uint32_t* values,unsigned count) {
    uint32_t h=0x811c9dc5U;
    for(unsigned i=0;i<count;++i)
        for(unsigned b=0;b<4;++b) { h^=(values[i]>>(8U*b))&255U; h*=0x01000193U; }
    return h;
}
static uint32_t corpusHash8(const uint8_t* v,unsigned n) {
    uint32_t a[1024]; assert(n<=1024U);
    for(unsigned i=0;i<n;++i) a[i]=v[i];
    return corpusHash(a,n);
}
static uint32_t corpusHash16(const uint16_t* v,unsigned n) {
    uint32_t a[1024]; assert(n<=1024U);
    for(unsigned i=0;i<n;++i) a[i]=v[i];
    return corpusHash(a,n);
}
static union { max_align_t align; unsigned char bytes[1024]; } passwordScratch;
static int passwordLease;
void* EspNativeGameplayModalScratch_acquire(uint8_t owner,size_t size) {
    assert(owner==ESP_NATIVE_GAMEPLAY_MODAL_SCRATCH_PASSWORD);
    if(passwordLease || size>sizeof(passwordScratch.bytes)) return NULL;
    passwordLease=1; memset(passwordScratch.bytes,0,sizeof(passwordScratch.bytes));
    return passwordScratch.bytes;
}
void* EspNativeGameplayModalScratch_view(uint8_t owner) {
    assert(owner==ESP_NATIVE_GAMEPLAY_MODAL_SCRATCH_PASSWORD);
    return passwordLease?passwordScratch.bytes:NULL;
}
int EspNativeGameplayModalScratch_release(uint8_t owner,void* storage) {
    assert(owner==ESP_NATIVE_GAMEPLAY_MODAL_SCRATCH_PASSWORD && passwordLease &&
           storage==passwordScratch.bytes);
    passwordLease=0; memset(passwordScratch.bytes,0,sizeof(passwordScratch.bytes)); return 1;
}
const char* EspNativeGameplayDialog_beginStatusName(EspNativeGameplayDialogBeginStatus status) {
    (void)status; return "host-dialog-status";
}
#endif

/* This host links the real frame compositor but not the independent
 * pickup icon's cosmetic owner. Keep frame invalidation a no-op here. */
void EspPickupMini_markFreshFrame(void) {}

static EspMapRuntimeView runtime;
static EspPlayerViewState view;
#define player (*EspNativeGameplayPlayerState_view())
static int failRemoveIndex = -1;
static unsigned scriptMessages;
static char scriptText[2][24];
static int passwordFixture, passwordFailRead;
static uint8_t passwordLocked, passwordOpen, passwordAnimPending;
static uint16_t passwordTexture, passwordLineIndex, passwordMessageIndex;
static int passwordDoorFail;
static EspMapByteCode commands[400];
static uint32_t events[140], clockMs;
static uint8_t states[140], removedBits[400], topology[16];
static const GiveMapFixture* giveFixture;
static uint8_t giveRevealed, giveOwnerReady, giveApplyOk;
static EspMapSpriteTopologyView topologyView;
static uint16_t pixels[160 * 120 + 2];
static int dialogActive, dialogOk = 1, standalone, frameOk = 1, presentOk = 1;
static uint8_t openedOffset;
static int pack, noteOk = 1, noteStaged, notes, sounds, captures;
static int showOk = 1, hides, shows, renderCalls, presents;
static int automapOwned, automapRenderOk = 1, automapRenders;
static int freshFrames, decoratedPresents, moveFrameResults, spritePublications;
static Render_t renderOwner;
static EspMapLineStateView lineView;
static EspMapLineTextureStateView textureView;
static uint8_t textureBits;
static EspNativePlaneRenderStats planes;
static EspNativeGameplayHudState hud;

/* RC19 uses public getters; this harness only supplies raw Base leaves. */


size_t heap_caps_get_free_size(unsigned int caps) { (void)caps; return 100000U; }
unsigned int DoomRPG_GetUpTimeMS(void) { return clockMs; }
int64_t esp_timer_get_time(void) { return (int64_t)clockMs * 1000; }
const EspMapRuntimeView* EspMapRuntime_view(void) { return &runtime; }
int EspMapRuntime_getEvent(uint32_t index, uint32_t* value) {
    if (index >= runtime.eventCount || value == NULL) return 0;
    *value = events[index]; return 1;
}
int EspMapRuntime_getByteCode(uint32_t index, EspMapByteCode* out) {
    if (index >= runtime.byteCodeCount || out == NULL) return 0;
    *out = commands[index]; return 1;
}
int EspMapScriptState_isReady(void) { return 1; }
int EspMapScriptState_getEventState(uint32_t index, uint8_t* out) {
    if (index >= runtime.eventCount) return 0;
    *out = states[index]; return 1;
}
int EspMapScriptState_setEventState(uint32_t index, uint8_t value) {
    if (index >= runtime.eventCount) return 0;
    states[index] = value; return 1;
}
int EspMapScriptState_isCommandRemoved(uint32_t index, uint8_t* out) {
    if (index >= runtime.byteCodeCount) return 0;
    *out = removedBits[index]; return 1;
}
int EspMapScriptState_setCommandRemoved(uint32_t index, uint8_t value) {
    if (index >= runtime.byteCodeCount || (value == 1U && (int)index == failRemoveIndex)) return 0;
    removedBits[index] = value; return 1;
}
/* Link the real persistent PlayerState owner. Only its new-game save hook is external. */
void EspNativeGameplaySave_clearTransitionRoute(void) {}
const EspPlayerViewState* EspPlayerView_view(void) { return &view; }
int EspMapSpriteTopology_isReady(void) { return 1; }
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) { return &topologyView; }
EspMapSpriteTopologyStatus EspMapSpriteTopology_previewShow(
    const EspMapEventDescriptor* d, uint32_t offset, EspMapShowResult* out) {
    (void)d; (void)offset; memset(out, 0, sizeof(*out));
    return showOk ? ESP_MAP_SPRITE_TOPOLOGY_OK : ESP_MAP_SPRITE_TOPOLOGY_RANDOM_BLOCKER;
}
EspMapSpriteTopologyStatus EspMapSpriteTopology_applyShow(
    const EspMapEventDescriptor* d, uint32_t offset, EspMapShowResult* out) {
    ++shows; topology[0]++;
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) corpusAppend(corpusTopology,&corpusTopologyCount,d->firstCommandIndex+offset);
#endif
    (void)d; (void)offset; memset(out, 0, sizeof(*out)); out->visualAfter = 1U;
    return showOk ? ESP_MAP_SPRITE_TOPOLOGY_OK : ESP_MAP_SPRITE_TOPOLOGY_INVALID;
}
EspMapSpriteTopologyStatus EspMapSpriteTopology_applyHide(
    const EspMapEventDescriptor* d, uint32_t offset, EspMapHideResult* out) {
    ++hides; topology[0]++;
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) corpusAppend(corpusTopology,&corpusTopologyCount,d->firstCommandIndex+offset);
#endif
    (void)d; (void)offset; memset(out, 0, sizeof(*out)); out->effectFlags = 1U;
    return ESP_MAP_SPRITE_TOPOLOGY_OK;
}
int EspMapLineState_isReady(void) { return 1; }
int EspMapLineTextureState_isReady(void) { return 1; }
const EspMapLineStateView* EspMapLineState_viewBase(void) { return &lineView; }
const EspMapLineTextureStateView* EspMapLineTextureState_view(void) { return &textureView; }
int EspMapLineState_getOpen(uint32_t index, uint8_t* open) {
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        if(index>=passwordCorpusCase->lineCount) return 0;
        *open=corpusExecuting?corpusOpen[index]:(passwordCorpusCase->lineFlags[index]&64U)!=0U; return 1;
    }
#endif
    if(passwordFixture && index==passwordLineIndex) { *open=passwordOpen; return 1; }
    if(passwordFixture && index!=0U) return 0;
    assert(index == 0U); *open = 1; return 1;
}
int EspMapLineState_getLocked(uint32_t index,uint8_t* locked) {
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        if(index>=passwordCorpusCase->lineCount) return 0;
        *locked=corpusExecuting?corpusLocked[index]:(passwordCorpusCase->lineFlags[index]&1024U)!=0U; return 1;
    }
#endif
    if(!passwordFixture || index!=passwordLineIndex) return 0;
    *locked=passwordLocked; return 1;
}
int EspMapLineTextureState_getEffectiveTexture(uint32_t index,uint16_t* texture) {
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        if(index>=passwordCorpusCase->lineCount) return 0;
        *texture=corpusExecuting?corpusTexture[index]:passwordCorpusCase->lineTextures[index]; return 1;
    }
#endif
    if(!passwordFixture || index!=passwordLineIndex) return 0;
    *texture=passwordTexture; return 1;
}
int EspMapLineState_setOpen(uint32_t index,uint8_t open) {
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        if(index>=passwordCorpusCase->lineCount || open>1U) return 0;
        corpusOpen[index]=open; return 1;
    }
#endif
    if(!passwordFixture || index!=passwordLineIndex) return 0;
    passwordOpen=open; return 1;
}
EspMapLineDoorStatus EspMapLineState_previewDoorCommand(
    const EspMapEventDescriptor* d,uint32_t offset,EspMapLineDoorResult* out) {
    EspMapByteCode c=commands[d->firstCommandIndex+offset];
    memset(out,0,sizeof(*out));
    if(c.arg1>UINT16_MAX || !EspMapLineState_getOpen(c.arg1,&out->openBefore) ||
        !EspMapLineState_getLocked(c.arg1,&out->locked)) return ESP_MAP_LINE_DOOR_INVALID;
    out->lineIndex=(uint16_t)c.arg1; out->codeId=c.id;
    out->openAfter=c.id==15U;
    if(out->locked) return ESP_MAP_LINE_DOOR_LOCKED;
    if(out->openBefore==out->openAfter) return ESP_MAP_LINE_DOOR_ALREADY_TARGET;
    out->soundId=out->openAfter?5063U:5064U;
    return ESP_MAP_LINE_DOOR_OK;
}
EspMapLineDoorStatus EspMapLineState_applyDoorCommand(
    const EspMapEventDescriptor* d,uint32_t offset,EspMapLineDoorResult* out) {
    EspMapLineDoorStatus status=EspMapLineState_previewDoorCommand(d,offset,out);
    if(status!=ESP_MAP_LINE_DOOR_OK) return status;
    if(passwordDoorFail) return ESP_MAP_LINE_DOOR_INVALID;
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        assert(!passwordAnimPending);
        corpusOpen[out->lineIndex]=out->openAfter; passwordAnimPending=1U;
        out->mutated=1U; return ESP_MAP_LINE_DOOR_OK;
    }
#endif
    assert(passwordFixture && !passwordAnimPending);
    passwordOpen=out->openAfter; passwordAnimPending=1U;
    out->mutated=1U; return ESP_MAP_LINE_DOOR_OK;
}
int EspMapRuntime_getLineBase(uint32_t index, EspMapLine* out) {
    assert(index == 0U); memset(out, 0, sizeof(*out));
    out->flags = 0x20000000U; out->texture = 9U; return 1;
}
int EspNativeDoorAnimator_getLineDisplacement(uint32_t index, int16_t* out) {
    (void)index; (void)out; return 0;
}
int EspNativeDoorAnimator_hasPendingFrames(void) { return passwordAnimPending; }
const EspNativeDoorAnimatorView* EspNativeDoorAnimator_view(void) { return NULL; }
int EspNativeDoorAnimator_validateLineState(void) {
    assert(passwordFixture && passwordAnimPending);
    passwordAnimPending=0; return 0;
}
int EspNativeDoorAnimator_isHoldingDeferredClose(void) { assert(0); return 0; }
uint8_t EspNativeDoorAnimator_deferredCloseCount(void) { assert(0); return 0; }
int EspNativeDoorAnimator_prepareFrame(EspNativeDoorAnimationFrame* out) { (void)out; assert(0); return 0; }
int EspNativeDoorAnimator_finishFrame(int ok) { (void)ok; assert(0); return 0; }
void EspNativeDoorAnimator_reset(void) { assert(0); }
void EspNativeGameplayMoveEvents_onFrameResult(int ok) { (void)ok; ++moveFrameResults; }
int EspMapLineState_setLocked(uint32_t line, uint8_t locked) {
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        if(line>=passwordCorpusCase->lineCount || locked>1U) return 0;
        corpusLocked[line]=locked; return 1;
    }
#endif
    if (!passwordFixture || line != passwordLineIndex) return 0;
    passwordLocked = locked; return 1;
}
int EspMapLineTextureState_setDoorTexture(uint32_t line, uint16_t texture) {
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        if(line>=passwordCorpusCase->lineCount || (texture!=9U && texture!=10U)) return 0;
        corpusTexture[line]=texture; return 1;
    }
#endif
    if (!passwordFixture || line != passwordLineIndex) return 0;
    passwordTexture = texture; return 1;
}
EspMapLineUnlockStatus EspMapLineTextureState_applyUnlockCommand(
    const EspMapEventDescriptor* d, uint32_t offset, EspMapLineUnlockResult* out) {
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        uint32_t line=commands[d->firstCommandIndex+offset].arg1;
        if(line>=passwordCorpusCase->lineCount) return ESP_MAP_LINE_UNLOCK_INVALID;
        memset(out,0,sizeof(*out)); out->lineIndex=(uint16_t)line;
        out->lockedBefore=corpusLocked[line]; out->textureBefore=corpusTexture[line];
        out->lockedAfter=0; out->textureAfter=out->textureBefore==9U?10U:out->textureBefore;
        out->lockMutated=out->lockedBefore!=0U; out->textureMutated=out->textureBefore!=out->textureAfter;
        if(out->textureMutated) out->soundId=5067U;
        corpusLocked[line]=0; corpusTexture[line]=out->textureAfter;
        return ESP_MAP_LINE_UNLOCK_OK;
    }
#endif
    if (!passwordFixture) return ESP_MAP_LINE_UNLOCK_INVALID;
    assert(commands[d->firstCommandIndex+offset].arg1 == passwordLineIndex);
    memset(out, 0, sizeof(*out));
    out->lineIndex = passwordLineIndex;
    out->lockedBefore = passwordLocked; out->textureBefore = passwordTexture;
    out->lockedAfter = 0U; out->textureAfter = 10U;
    out->lockMutated = passwordLocked != 0U;
    out->textureMutated = passwordTexture != 10U;
    if(out->textureMutated) out->soundId=5067U;
    passwordLocked = 0U; passwordTexture = 10U;
    return ESP_MAP_LINE_UNLOCK_OK;
}
int EspMapAutomapState_isReady(void) { return !giveFixture || giveOwnerReady; }
int EspMapState_isReady(void) { return !giveFixture || giveOwnerReady; }
int EspMapAutomapState_snapshot(EspMapAutomapSnapshot* out) {
    if (!giveFixture || !giveOwnerReady) return 0;
    memset(out,0,sizeof(*out)); out->visitedBits[0]=giveRevealed; return 1;
}
int EspMapAutomapState_restore(const EspMapAutomapSnapshot* out) {
    if (!giveFixture || !giveOwnerReady) return 0;
    giveRevealed=out->visitedBits[0]; return 1;
}
EspMapGiveMapStatus EspMapAutomapState_applyGiveMapCommand(
    const EspMapEventDescriptor* d, uint32_t offset, EspMapGiveMapResult* out) {
    if (!giveFixture || !giveOwnerReady || !giveApplyOk) return ESP_MAP_GIVEMAP_INVALID;
    assert(d->eventIndex==giveFixture->event && commands[d->firstCommandIndex+offset].id==9U);
    memset(out,0,sizeof(*out)); out->sourceEventIndex=d->eventIndex;
    out->sourceCommandOffset=(uint8_t)offset; out->mutated=!giveRevealed;
    giveRevealed=1U; return ESP_MAP_GIVEMAP_OK;
}
EspMapUiIntentStatus EspMapUiIntent_build(const EspMapEventDescriptor* d, uint32_t offset, EspMapUiIntent* out) {
    memset(out, 0, sizeof(*out)); out->kind = ESP_MAP_UI_INTENT_DIALOG;
    out->codeId = commands[d->firstCommandIndex + offset].id;
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        uint32_t index=commands[d->firstCommandIndex+offset].arg1;
        if(index<passwordCorpusCase->stringCount)
            out->text.length=passwordCorpusCase->lengths[index];
    }
#endif
    return ESP_MAP_UI_INTENT_OK;
}
int EspMapStrings_getRef(uint32_t index, EspMapStringRef* out) {
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        if(index>=passwordCorpusCase->stringCount) return 0;
        memset(out,0,sizeof(*out)); out->index=(uint16_t)index;
        out->length=passwordCorpusCase->lengths[index]; return 1;
    }
#endif
    if (passwordFixture) {
        if (index != passwordMessageIndex) return 0;
        memset(out, 0, sizeof(*out)); out->index = passwordMessageIndex;
        out->length = index==19U?19U:15U;
        return 1;
    }
    if (index > 31U && index != 43U && view.targetMapId != 3U &&
        view.targetMapId != 6U && view.targetMapId != 10U) return 0;
    memset(out, 0, sizeof(*out)); out->index = (uint16_t)index; out->length = index == 43U ? 16U : 20U;
    return 1;
}
EspMapStringReadStatus EspMapStrings_read(const EspAssetPackEntry* e, const EspMapStringRef* ref,
    char* dst, size_t cap, size_t* length) {
    (void)e;
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        assert(pack && cap>ref->length);
        memset(dst,ref->index==passwordCorpusCase->code?'1':'A',ref->length);
        dst[ref->length]=0;
        if(length) *length=ref->length;
        return ESP_MAP_STRING_READ_OK;
    }
#endif
    if (passwordFixture) {
        assert(ref->index == passwordMessageIndex && cap > ref->length);
        if (passwordFailRead) return ESP_MAP_STRING_READ_IO_ERROR;
        strcpy(dst,ref->index==19U?"Terminal door open!":"Terminal opened");
        if (length) *length = ref->length;
        return ESP_MAP_STRING_READ_OK;
    }
    if ((ref->index == 43U || (view.targetMapId == 10U && ref->index == 38U)) && cap >= 17U) {
        strcpy(dst, "Health restored."); if (length) *length = 16U;
        return ESP_MAP_STRING_READ_OK;
    }
    (void)length;
    if (view.targetMapId == 3U && ref->index == 36U) {
        assert(cap >= 21U); strcpy(dst, "Not enough armor."); return ESP_MAP_STRING_READ_OK;
    }
    assert((ref->index == 29U || (view.targetMapId == 6U && ref->index == 100U)) && cap >= 21U);
    strcpy(dst, "Not enough credits."); return ESP_MAP_STRING_READ_OK;
}
int EspAssetPack_isOpen(void) { return pack; }
int EspAssetPack_open(const char* path) { (void)path; assert(!pack); pack = 1; return 1; }
void EspAssetPack_close(void) { pack = 0; }
int EspAssetPack_findEntry(const char* name, EspAssetPackEntry* entry) {
    (void)name; memset(entry, 0, sizeof(*entry)); return 1;
}
void EspAssetPack_residentGetStats(EspAssetPackResidentStats* out) { memset(out, 0, sizeof(*out)); }
/* Paid-interaction C harness has no real PAK bitmap bytes. The source
 * geometry/streaming caller stays linked unchanged, but the BMP media
 * provider fails closed exactly as an absent optional gib sheet. */
EspNativeIndexedBmpStatus EspNativeIndexedBmp_open(
    const char* name, EspNativeIndexedBmp* outBmp,
    EspNativeIndexedBmpStats* stats) {
    (void)name;(void)outBmp;(void)stats;
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) {
        memset(outBmp,0,sizeof(*outBmp)); outBmp->width=144; outBmp->height=72;
        return ESP_NATIVE_INDEXED_BMP_OK;
    }
#endif
    return ESP_NATIVE_INDEXED_BMP_NOT_FOUND;
}
EspNativeIndexedBmpStatus EspNativeIndexedBmp_blit(
    const EspNativeIndexedBmp* bmp, uint16_t* framebuffer,
    uint16_t framebufferWidth, uint16_t framebufferHeight,
    uint16_t sourceX,uint16_t sourceY,uint16_t width,uint16_t height,
    int16_t destinationX,int16_t destinationY,
    uint8_t transparentMagenta,EspNativeIndexedBmpStats* stats) {
    (void)bmp;(void)framebuffer;(void)framebufferWidth;
    (void)framebufferHeight;(void)sourceX;(void)sourceY;
    (void)width;(void)height;(void)destinationX;(void)destinationY;
    (void)transparentMagenta;(void)stats;
#ifdef PASSWORD_CORPUS_HOST
    if(passwordCorpusCase) return ESP_NATIVE_INDEXED_BMP_OK;
#endif
    return ESP_NATIVE_INDEXED_BMP_UNSUPPORTED;
}
EspNativeGameplayDialogBeginStatus EspNativeGameplayDialog_begin(
    uint16_t event, uint8_t offset, uint32_t flags) {
    assert(flags == 0x500U);
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        assert(event==passwordCorpusCase->event && !dialogActive && dialogOk);
        uint32_t g=((events[event]>>10)&511U)+offset;
        assert(commands[g].id==8U || commands[g].id==26U);
        corpusAppend(corpusDialogs,&corpusDialogCount,offset);
        openedOffset=offset; dialogActive=1; return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
    }
#endif
    if (passwordFixture) {
        assert(event==0U && (offset==4U || offset==10U));
        assert(removedBits[offset+1U]==1U);
    } else if (giveFixture) {
        assert(event==giveFixture->event && (offset==giveFixture->firstDialog || offset==giveFixture->count-1U));
        for (unsigned i=offset+1U;i<giveFixture->count;++i)
            assert(removedBits[giveFixture->first+i]==(states[event]==0U && i<giveFixture->count-1U));
    } else if (view.targetMapId == 3U) {
        assert(event == 29U && (offset == 0U || offset == 3U || offset == 10U));
        unsigned end = offset == 10U ? 11U : 4U;
        for (unsigned i = offset + 1U; i <= end; ++i) assert(removedBits[67U+i] == 1U);
    } else if (view.targetMapId == 6U) {
        assert(event == 26U && (offset == 5U || offset == 12U || offset == 15U));
        unsigned end = offset == 5U ? 7U : 16U;
        for (unsigned i = offset + 1U; i <= end; ++i) assert(removedBits[74U+i] == 1U);
    } else if (view.targetMapId == 10U) {
        assert(event == 44U && (offset == 2U || offset == 6U));
        for (unsigned i = offset + 1U; i <= 7U; ++i) assert(removedBits[155U+i] == 1U);
    } else {
        assert(event == 67U && offset == 13U);
        for (unsigned i = 14U; i < 23U; ++i) assert(removedBits[148U + i] == 1U);
    }
    openedOffset = offset;
    if (!dialogOk) return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_IO_FAILED;
    dialogActive = 1; return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
}
int EspNativeGameplayDialog_isActive(void) { return dialogActive; }
void EspNativeGameplayDialog_reset(void) { dialogActive = 0; }
EspNativeGameplayDialogBeginStatus EspNativeGameplayDialog_beginStandalone(const char* text) {
    assert(strcmp(text, view.targetMapId == 3U ? "Not enough armor." : "Not enough credits.") == 0); ++standalone;
    dialogActive = 1; return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
}
int EspNativeGameplayNotePrefix_prepare(uint16_t event, uint8_t offset) {
    assert(!noteStaged && ((event == 67U && offset == 20U) ||
           (view.targetMapId == 3U && event == 29U && (offset == 2U || offset == 9U))));
    if (!noteOk) return 0;
    noteStaged = 1; return 1;
}
void EspNativeGameplayNotePrefix_commit(void) { assert(noteStaged); ++notes; noteStaged = 0; }
void EspNativeGameplayNotePrefix_cancel(void) { noteStaged = 0; }
int EspNativeAudioIntent_publish(uint16_t sound, uint8_t flags, uint8_t priority) {
    assert(flags==0);
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        assert(priority==((sound==5063U || sound==5064U)?2U:3U));
        corpusAppend(corpusSounds,&corpusSoundCount,sound); ++sounds; return 1;
    }
#endif
    if(passwordFixture) {
        assert(((sound==5063U || sound==5064U) && priority==2U) ||
               ((sound==5067U || sound==5068U || sound==5133U) && priority==3U));
    } else assert((sound==5091U || sound==5134U) && priority==3U);
    ++sounds; return 1;
}
int EspNativeGameplayActionEngine_queuePickupFeedbackBatch(
    const char* const* texts, uint8_t count, uint16_t flash) {
#ifdef PASSWORD_CORPUS_HOST
    if(corpusExecuting) {
        assert(count<=ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX && flash==0U);
        for(unsigned i=0;i<count;++i)
            corpusAppend(corpusMessages,&corpusMessageCount,(uint32_t)strlen(texts[i]));
        scriptMessages=count; return 1;
    }
#endif
    assert(count <= 2U && flash == 0U);
    scriptMessages = count;
    for (unsigned i = 0; i < count; ++i) {
        assert(strlen(texts[i]) < sizeof(scriptText[i]));
        strcpy(scriptText[i], texts[i]);
    }
    return 1;
}
int EspNativeGameplayFacingLabel_refresh(const char* reason) { (void)reason; return 1; }
void* Esp32PlatformVideo_framebuffer(void) { return pixels + 1; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return 160U * 120U * 2U; }
int Esp32PlatformVideo_presentBase(void) {
    ++presents; return presentOk;
}
int __wrap_EspNativeGameplayActionEngine_present(void) {
    ++decoratedPresents;
    return Esp32PlatformVideo_presentBase();
}
void EspNativeGameplayActionEngine_markFreshFrame(void) { ++freshFrames; }
int EspNativeTransitionPresentation_isLoadingActive(void) { return 0; }
/* This scenario runs without a CHANGEMAP owner. Real present-gate guard. */
int EspNativeGameplayTransition_isWaitingStats(void) { return 0; }
int EspNativeGameplayLevelUp_filterGameplayPresent(void) { return 0; }
/* The real frame compositor is compiled into this harness. A monster world
 * redraw must never leak a 3D present while automap owns the display. */
int EspNativeResidentGameplay_isAutomapActive(void) { return automapOwned; }
int EspNativeResidentGameplay_redrawAutomap(struct Render_s* render, const char* reason) {
    assert(automapOwned && render == &renderOwner);
    assert(strcmp(reason, "WORLD-COMPOSITOR") == 0);
    /* The dynamic 3D door scope must have been suspended, so the map sees
     * the immutable BSP line rather than the transient opened-door adapter. */
    {
        EspMapLine originalLine;
        assert(EspMapRuntime_getLine(0U, &originalLine));
        assert(originalLine.texture == 9U);
        assert((originalLine.flags & 0x20000000U) != 0U);
    }
    ++automapRenders;
    if (!automapRenderOk) return 0;
    for (size_t i = 0U; i < 160U * 120U; ++i) pixels[1 + i] = 0xa55aU;
    return Esp32PlatformVideo_present();
}
int EspNativeGameplayLevelUp_repaintOwned(void) { assert(0); return 0; }
void EspNativePlaneRenderer_reset(void) { memset(&planes, 0, sizeof(planes)); }
const EspNativePlaneRenderStats* EspNativePlaneRenderer_view(void) { return &planes; }
const EspNativeGameplayHudState* EspNativeGameplayHud_view(void) { return &hud; }
/* This event-chain harness mocks presentation owners. The real live HUD model
 * implementation is independently exercised by hub_weapon_live_model_host.c.
 * Keep the frame contract anchored to the mock PlayerState. */
int EspNativeGameplayHud_snapshotLive(
    const EspNativeGameplayHudState* retained,
    const EspNativeGameplayPlayerState* current,
    uint8_t angle,
    EspNativeGameplayHudState* out) {
    if (retained == NULL || current == NULL || out == NULL ||
        current->active != 1U) return 0;
    *out = *retained;
    out->model.weapon = current->weapon;
    out->model.weaponsPresent = current->weapons != 0U;
    out->model.destAngle = angle;
    return 1;
}
int EspNativeGameplayWeapon_render(struct Render_s* render, uint8_t weapon,
    uint8_t present, EspNativeGameplayWeaponStats* out) {
    (void)render; (void)weapon; memset(out, 0, sizeof(*out));
    out->drawn = !!present; out->skipped = !present; return 1;
}
int EspNativeGameplayHudDirection_render(uint8_t angle, EspNativeGameplayHudDirectionStats* out) {
    memset(out, 0, sizeof(*out)); out->angle = angle; out->rendered = 1; return 1;
}
/* Credit/WAIT fixture has no active type-1 transient sprite lease.
 * The production clock/viewport implementation is exercised in A2-P1f. */
int EspNativeSpriteRenderer_blastShakeOffsets(uint32_t nowMs,
                                               int8_t* outX, int8_t* outY) {
    (void)nowMs; (void)outX; (void)outY;
    return 0;
}
int EspNativeSpriteRenderer_render(struct Render_s* render, EspNativeSpriteStats* out) {
    (void)render; ++spritePublications;
    memset(out, 0, sizeof(*out)); out->objects = out->hidden = 1U; return 0;
}
int EspNativeSpriteRenderer_renderVisual(struct Render_s* render,
    const struct EspPlayerViewState_s* pose, EspNativeSpriteStats* out) {
    (void)render; (void)pose;
    memset(out, 0, sizeof(*out)); out->objects = out->hidden = 1U; return 0;
}
EspNativeFirstFrameStatus EspNativeFirstFrame_renderGameplayViewport(
    struct Render_s* render, const struct EspPlayerViewState_s* pose,
    EspNativeFirstFrameState* out) {
    EspMapLine line;
    assert(render == &renderOwner && pose == &view); ++renderCalls;
    memset(out, 0, sizeof(*out));
    if (!frameOk) return ESP_NATIVE_FIRST_FRAME_RENDER_FAILED;
    /* The REAL dynamic scope must keep an opened door/texture variant usable.
     * Corpus uses authored line0 rather than the synthetic door at index0. */
#ifdef PASSWORD_CORPUS_HOST
    if(!corpusExecuting) {
#endif
    assert(EspMapLineState_view()->openCount == 0U);
    assert(EspMapRuntime_getLine(0, &line) && line.texture == 10U);
    assert((line.flags & 0x20000000U) == 0U && (line.flags & 2U));
#ifdef PASSWORD_CORPUS_HOST
    }
#endif
    for (unsigned y = 20; y < 100; ++y) for (unsigned x = 0; x < 160; ++x)
        pixels[1 + y * 160 + x] = 0;
    ++captures;
    out->rendered = 1U; out->frameAfterFNV = 123U;
    return ESP_NATIVE_FIRST_FRAME_OK;
}
static void seed(unsigned credits) {
    EspNativeGameplayEventChain_reset();
    giveFixture=NULL; giveRevealed=0; giveOwnerReady=giveApplyOk=1;
    memset(&runtime, 0, sizeof(runtime));
    runtime.eventCount = 70; runtime.byteCodeCount = 200; runtime.mapSpriteCount = 44;
    runtime.eventBytes = 70U * ESP_MAP_EVENT_RECORD_BYTES;
    runtime.byteCodeBytes = 200U * ESP_MAP_BYTECODE_RECORD_BYTES;
    runtime.events = (const uint8_t*)events;
    runtime.byteCodes = (const uint8_t*)commands;
    memset(&view, 0, sizeof(view)); view.active = 1; view.targetMapId = 1;
    EspNativeGameplayPlayerState initial;
    memset(&initial, 0, sizeof(initial));
    initial.active = 1U; initial.credits = credits;
    initial.param1 = 0x14031e12U; initial.param2 = 0x100e0c10U;
    initial.level = 1U; initial.currentXP = 7U; initial.xpGained = 7U;
    initial.ammo[2] = 3U;
    assert(EspNativeGameplayPlayerState_restore(&initial));
    failRemoveIndex = -1; scriptMessages = 0U;
    passwordFixture = passwordFailRead = 0;
    passwordLocked = 1U; passwordTexture = 9U;
    passwordOpen=passwordAnimPending=0; passwordDoorFail=0;
    passwordLineIndex=465U; passwordMessageIndex=9U;
    memset(removedBits, 0, sizeof(removedBits)); memset(topology, 0, sizeof(topology));
    memset(&topologyView, 0, sizeof(topologyView)); topologyView.storage = topology;
    topologyView.storageBytes = sizeof(topology);
    for (unsigned i = 0; i < 70; ++i) { states[i] = 1; events[i] = i * 8; }
    events[17] = 132; events[66] = 609; events[67] = 675U | (148U << 10) | (23U << 19) | (4U << 25);
    events[68] = 700; events[69] = 720; states[67] = 4;
    static const EspMapByteCode witness[] = {
        {8,0x18,0x100},{11,0x21301,0x100},{19,0x1503,0x100},
        {40,0x19,0x10300},{8,0x1a,0x10100},{19,0x1503,0x10100},
        {8,0x1b,0x20100},{8,0x1c,0x40100},{19,0x1503,0x40100},
        {23,0x1d0a02,0x80100},{22,0xa02,0x80100},{18,0x1301,0x80300},
        {11,0x41301,0x80100},{26,0x1e,0x80100},{35,0x230080ff,0x80100},
        {42,0x13e3,0x80100},{37,0x15e,0x80100},{18,0x1503,0x80300},
        {7,9,0x80300},{36,0,0x80100},{40,0x1f,0x80300},
        {11,0x10404,0x80100},{19,0x1503,0x80100}
    };
    memset(commands, 0, sizeof(commands)); memcpy(commands + 148, witness, sizeof(witness));
    dialogActive = standalone = noteStaged = notes = sounds = hides = shows = pack = 0;
    EspNativeGameplayPresentGate_cancel();
    dialogOk = noteOk = frameOk = presentOk = showOk = 1;
    captures = presents = renderCalls = freshFrames = decoratedPresents = moveFrameResults = spritePublications = 0;
    automapOwned = automapRenders = 0;
    automapRenderOk = 1;
    clockMs = 1000;
    memset(&renderOwner, 0, sizeof(renderOwner)); renderOwner.framebuffer = (byte*)(pixels + 1);
    renderOwner.screenWidth = 160; renderOwner.screenHeight = 80; renderOwner.screenY = 20;
    memset(&lineView, 0, sizeof(lineView)); lineView.lineCount = lineView.openCount = 1;
    memset(&textureView, 0, sizeof(textureView)); textureView.lineCount = 1;
    textureBits = 1; textureView.texture10Bits = &textureBits;
    memset(&hud, 0, sizeof(hud)); hud.active = hud.painted = hud.model.weaponsPresent = 1;
    for (unsigned i = 0; i < 160 * 120 + 2; ++i) pixels[i] = 0xbeef;
}
static void openPaid(void) {
    EspNativeGameplayDialogResumeResult result;
    unsigned after = player.credits - 10U;
    assert(EspNativeGameplayEventChain_preflightInteraction(67,9,0x500) ==
        ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    assert(EspNativeGameplayEventChain_execute(67,9,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assert(player.credits == after && states[66] == 4 && removedBits[159] == 1);
    assert(dialogActive && !EspNativeGameplayEventChain_isWaiting());
    for (unsigned i = 14; i < 23; ++i) assert(!removedBits[148+i]);
}
static void closePaid(void) {
    EspNativeGameplayDialogClose close = {0}; EspNativeGameplayDialogResumeResult result;
    close.sourceEventIndex = 67; close.resumeCommandOffset = 14;
    close.runFlags = 0x500; close.resumeRequested = 1;
    dialogActive = 0;
    /* Invalid/forged continuation metadata must not advance the journal. */
    {
        EspNativeGameplayDialogClose wrong = close;
        wrong.resumeRequested = 0;
        assert(EspNativeGameplayEventChain_resumeDialog(&wrong, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
        wrong = close; ++wrong.resumeCommandOffset;
        assert(EspNativeGameplayEventChain_resumeDialog(&wrong, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
        wrong = close; wrong.runFlags ^= 1U;
        assert(EspNativeGameplayEventChain_resumeDialog(&wrong, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
        assert(!EspNativeGameplayEventChain_rollbackDialogResume(NULL));
        memset(&result, 0, sizeof(result));
        assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assert(!EspNativeGameplayEventChain_isWaiting());
    }
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assert(EspNativeGameplayEventChain_isWaiting() && notes == 0 && shows == 0);
}
/* Synthetic command sequence, not a reconstruction of Junction's BSP. */
extern int gcScriptLegacyCredit(int before, uint32_t arg1);
extern uint32_t gcScriptLegacyHealth(uint32_t before, uint32_t operand, char* message, size_t cap);
extern uint32_t gcScriptLegacyDebit(uint32_t before, uint32_t operand);
extern int gcScriptLegacyCheck(uint32_t param1, int credits, uint32_t operand);

static EspNativeGameplayDialogClose creditFixture(unsigned credits, uint32_t operand,
                                                  unsigned flags, unsigned count) {
    EspNativeGameplayDialogClose close;
    seed(credits);
    events[1] = 8U | (count << 19) | (1U << 25);
    commands[0] = (EspMapByteCode){8U, 0U, 0x10100U};
    commands[1] = (EspMapByteCode){21U, operand, flags};
    memset(&close, 0, sizeof(close));
    close.sourceEventIndex = 1U; close.resumeCommandOffset = 1U; close.runFlags = 0x500U;
    close.resumeRequested = 1U;
    return close;
}

static void assertPlayer(const EspNativeGameplayPlayerState* expected) {
    EspNativeGameplayPlayerState actual;
    assert(EspNativeGameplayPlayerState_snapshot(&actual));
    assert(memcmp(&actual, expected, sizeof(actual)) == 0);
}

static void creditCases(void) {
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayEventChainMask mask;
    EspNativeGameplayPlayerState before, expected;
    EspNativeGameplayDialogClose close;
    const unsigned amounts[] = {0U, 1U, 15U, 255U};
    puts("[GC-SCRIPT-TEST] BEGIN synthetic-credit-continuation");
    for (unsigned i = 0; i < sizeof(amounts)/sizeof(amounts[0]); ++i) {
        uint32_t operand = 0xa5bc0002U | (amounts[i] << 8);
        close = creditFixture(31U, operand, 0x10300U, 2U);
        assert(EspNativeGameplayPlayerState_snapshot(&before));
        expected = before;
        expected.credits = (uint32_t)gcScriptLegacyCredit(31, operand);
        assert(EspNativeGameplayEventChain_preflight(1U, 1U, 0x500U) ==
               ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
        assertPlayer(&before); assert(!removedBits[1]);
        assert(EspNativeGameplayEventChain_maskForDialogBegin(1U,1U,0x500U,&mask) ==
               ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
        assert(removedBits[1] == 1U); assertPlayer(&before);
        assert(EspNativeGameplayEventChain_restoreDialogMask(&mask));
        assert(!removedBits[1]); assertPlayer(&before);
        assert(EspNativeGameplayEventChain_resumeDialog(&close, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assertPlayer(&expected); assert(removedBits[1] == 1U);
        assert(notes == 0 && sounds == 0 && shows == 0 && hides == 0);
        assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assertPlayer(&before); assert(!removedBits[1]);
        assert(EspNativeGameplayEventChain_resumeDialog(&close, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assertPlayer(&expected);
        assert(EspNativeGameplayEventChain_commit(&result));
        assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assert(EspNativeGameplayEventChain_resumeDialog(&close, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND);
        assertPlayer(&expected);
    }
    puts("[GC-SCRIPT-TEST] PASS legacy-credit amounts/high-bits/remove/rollback");
    close = creditFixture(31U, 0x0f02U, 0x10100U, 2U);
    assert(EspNativeGameplayPlayerState_snapshot(&expected));
    for (unsigned i = 0; i < 2; ++i) {
        expected.credits += 15U;
        assert(EspNativeGameplayEventChain_resumeDialog(&close, &result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assertPlayer(&expected); assert(!removedBits[1]);
        assert(EspNativeGameplayEventChain_commit(&result));
    }
    puts("[GC-SCRIPT-TEST] PASS repeat-without-remove");
    for (unsigned resource = 0; resource < 5; ++resource) {
        if (resource == 0U || resource == 2U) continue;
        close = creditFixture(31U, 0x0f00U | resource, 0x10300U, 2U);
        assert(EspNativeGameplayPlayerState_snapshot(&before));
        assert(EspNativeGameplayEventChain_preflight(1U,1U,0x500U) ==
               ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
        assertPlayer(&before); assert(!removedBits[1]);
    }
    close = creditFixture(31U, 0x0f02U, 0x10300U, 3U);
    commands[2] = (EspMapByteCode){38U, 0U, 0x10100U};
    assert(EspNativeGameplayPlayerState_snapshot(&before));
    assert(EspNativeGameplayEventChain_preflight(1U,1U,0x500U) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    assertPlayer(&before); assert(!removedBits[1]);
    close = creditFixture((unsigned)INT32_MAX-1U, 0x0102U, 0x10100U, 3U);
    commands[2] = (EspMapByteCode){21U, 0x0102U, 0x10100U};
    assert(EspNativeGameplayPlayerState_snapshot(&before));
    assert(EspNativeGameplayEventChain_preflight(1U,1U,0x500U) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    assertPlayer(&before);
    puts("[GC-SCRIPT-TEST] PASS unsupported-operand/tail/cumulative-overflow");
    close = creditFixture(31U, 0x0f02U, 0x10300U, 2U);
    assert(EspNativeGameplayPlayerState_snapshot(&before));
    failRemoveIndex = 1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close, &result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assertPlayer(&before); assert(!removedBits[1]);
    puts("[GC-SCRIPT-TEST] PASS failed-remove-restores-player");
    puts("[GC-SCRIPT-TEST] SUMMARY synthetic-credit-continuation PASS");
}

/* Real Junction event 1 prefix, BSP CRC32 4a2c5800; subsequent branches
 * included verbatim (the runtime state selects the eligible suffix). */
static void doctorCases(void) {
    static const EspMapByteCode witness[] = {
        {26,0x2a,0x100},{21,0x6400,0x100},{42,0x140e,0x100},
        {4,0x2b,0x100},{19,0x110e,0x100},{8,0x2c,0x10100},
        {19,0x110e,0x10100},{8,0x2d,0x20100},{19,0x110e,0x20100},
        {8,0x2e,0x40100},{11,0x110e,0x40100}
    };
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayPlayerState before, expected;
    for (unsigned full = 0; full < 2; ++full) {
        EspNativeGameplayDialogClose close = creditFixture(31U,0x6400,0x100,11U);
        view.targetMapId = 9;
        events[0] = 527U;
        events[1] = 558U | (11U << 19);
        for (unsigned i = 2; i < 70U; ++i) events[i] = 558U + i;
        states[1] = 0U;
        memcpy(commands, witness, sizeof(witness));
        assert(EspNativeGameplayPlayerState_snapshot(&before));
        if (full) before.param1 = (before.param1 & 0xffffff00U) | 30U;
        assert(EspNativeGameplayPlayerState_restore(&before));
        char legacyMessage[24];
        expected = before;
        expected.param1 = gcScriptLegacyHealth(before.param1, 0x6400U, legacyMessage, sizeof(legacyMessage));
        assert(EspNativeGameplayEventChain_preflight(1U,1U,0x500U) ==
               ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
        assertPlayer(&before);
        assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assertPlayer(&expected); assert(states[1] == 1U);
        assert(sounds == 0 && scriptMessages == 0);
        assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assertPlayer(&before); assert(states[1] == 0U && sounds == 0 && scriptMessages == 0);
        assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assert(EspNativeGameplayEventChain_commit(&result));
        assertPlayer(&expected); assert(states[1] == 1U && sounds == 1);
        assert(scriptMessages == (full ? 1U : 2U));
        if (!full) assert(strcmp(scriptText[0], legacyMessage) == 0);
        else assert(legacyMessage[0] == '\0');
        assert(strcmp(scriptText[scriptMessages-1U], "Health restored.") == 0);
        assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
               ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
        assertPlayer(&expected); assert(sounds == 1);
    }
    puts("[GC-SCRIPT-TEST] PASS Junction event1 health saturation/full/rollback/commit/effect order");
}

/* Exact original BSP event bytes; mock raster, strings and notebook storage
 * only below real native filter, journal, timer and player-state owners. */
static void p2Fixture(unsigned map, unsigned credits, unsigned armor, unsigned state) {
    static const EspMapByteCode sector2[] = {
        {26,0x21,0x100},{37,0x3e8,0x100},{40,0x22,0x300},{26,0x23,0x100},
        {19,0xe0d,0x100},{23,0x240a01,0x10100},{22,0xa01,0x10100},
        {11,0x11309,0x10100},{11,0x10d09,0x10100},{40,0x25,0x10300},
        {26,0x26,0x10100},{19,0xe0d,0x10100},{8,0x27,0x20100}
    };
    static const EspMapByteCode sector5[] = {
        {8,0x62,0x100},{19,0xb1e,0x100},{8,0x63,0x10100},{19,0xb1e,0x10100},
        {23,0x641402,0x20100},{26,0x65,0x20100},{22,0x1402,0x20100},
        {19,0xb1e,0x20100},{8,0x66,0x40100},{19,0xb1e,0x40100},
        {8,0x67,0x80100},{19,0xb1e,0x80100},{26,0x68,0x100100},
        {21,0x1402,0x100100},{37,0x1f4,0x100100},{26,0x69,0x100100},
        {19,0xb1e,0x100100},{8,0x6a,0x200100}
    };
    static const EspMapByteCode destroyed[] = {
        {8,0x24,0x100},{19,0x1a07,0x100},{26,0x25,0x10100},
        {21,0x6400,0x10100},{37,0x12c,0x10100},{4,0x26,0x10100},
        {26,0x27,0x10100},{19,0x1a07,0x10100},{8,0x28,0x20100},
        {19,0x1a07,0x20100},{8,0x29,0x40100},{19,0x1a07,0x40100},
        {8,0x2a,0x80100},{11,0x21a07,0x80100}
    };
    EspNativeGameplayPlayerState seeded;
    seed(credits);
    seeded = player;
    seeded.param1 = (seeded.param1 & 0xff00ffffU) | (armor << 16U);
    assert(EspNativeGameplayPlayerState_restore(&seeded));
    view.targetMapId = map;
    memset(commands, 0, sizeof(commands));
    memset(states, 0, sizeof(states));
    for (unsigned i = 0; i < 70U; ++i) events[i] = i * 8U;
    if (map == 3U) {
        events[28] = 425U; events[29] = 461U | (67U<<10) | (13U<<19); events[30] = 617U;
        for (unsigned i = 31U; i < 70U; ++i) events[i] = 617U+i-30U;
        memcpy(commands+67, sector2, sizeof(sector2)); states[29] = state;
    } else if (map == 6U) {
        events[26] = 382U | (74U<<10) | (18U<<19);
        for (unsigned i = 27U; i < 70U; ++i) events[i] = 382U+i-26U;
        memcpy(commands+74, sector5, sizeof(sector5)); states[26] = state;
    } else {
        assert(map == 10U);
        events[44] = 839U | (155U<<10) | (14U<<19);
        for (unsigned i = 45U; i < 70U; ++i) events[i] = 839U+i-44U;
        memcpy(commands+155, destroyed, sizeof(destroyed)); states[44] = state;
    }
}

static EspNativeGameplayDialogResumeStatus p2Close(unsigned event, unsigned offset,
                                                   EspNativeGameplayDialogResumeResult* result) {
    EspNativeGameplayDialogClose close = {0};
    assert(dialogActive && openedOffset == offset);
    dialogActive = 0; close.sourceEventIndex = event; close.sourceCommandOffset = offset;
    close.resumeCommandOffset = offset + 1U; close.runFlags = 0x500U; close.resumeRequested = 1U;
    return EspNativeGameplayEventChain_resumeDialog(&close, result);
}

static void p2Cases(void) {
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayPlayerState before, expected;
    char message[24];

    /* Sector2 initial introduction: real 1000ms pause, then NOTE and dialog.
     * Failed second-modal publication retains the committed WAIT and retries
     * only the note segment, never leaks a removed bit. */
    p2Fixture(3,31,10,0);
    assert(EspNativeGameplayEventChain_beginDialogCommand(29,0,0x500) == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assert(p2Close(29,0,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assert(EspNativeGameplayEventChain_isWaiting());
    presentOk = 0; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    clockMs += 2000; presentOk = 1;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !dialogActive && notes == 0);
    clockMs += 999; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !dialogActive);
    ++clockMs; dialogOk = 0;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert(EspNativeGameplayEventChain_isWaiting() && !dialogActive && !noteStaged && !notes && !removedBits[69]);
    clockMs += 100; dialogOk = 1;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && dialogActive && notes == 1 && removedBits[69]);
    assert(!EspNativeGameplayEventChain_isWaiting() && states[29] == 0);
    assert(p2Close(29,3,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_commit(&result) && states[29] == 1 && notes == 1);
    puts("[GC-SCRIPT-P2] PASS Sector2 introduction 1000ms + NOTE retry");

    p2Fixture(3,100,9,1);
    before = player;
    assert(!gcScriptLegacyCheck(before.param1, (int)before.credits, 0x240a01));
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&before); assert(standalone == 1 && !notes && !removedBits[76]);
    p2Fixture(3,100,10,1);
    before = player; expected = before;
    assert(gcScriptLegacyCheck(before.param1, (int)before.credits, 0x240a01));
    expected.param1 = gcScriptLegacyDebit(before.param1, 0xa01);
    dialogOk = 0;
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assertPlayer(&before); assert(!notes && !removedBits[76] && !states[28] && !states[30]);
    dialogOk = 1;
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&expected); assert(notes == 1 && removedBits[76] && states[28] == 1 && states[30] == 1);
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    assert(p2Close(29,10,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result) && states[29] == 1);
    assert(EspNativeGameplayEventChain_isWaiting());
    clockMs += 100; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert(!EspNativeGameplayEventChain_isWaiting() && states[29] == 2);
    assertPlayer(&expected); assert(notes == 1);
    puts("[GC-SCRIPT-P2] PASS Sector2 armor gate/debit exact rollback/no double debit");
    p2Fixture(3,100,15,1); before = player; expected = before;
    expected.param1 = gcScriptLegacyDebit(before.param1, 0xa01);
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&expected);
    assert(EspNativeGameplayPlayerState_armor() == 5U);
    assert(p2Close(29,10,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_commit(&result) && states[29] == 2);
    assertPlayer(&expected);
    puts("[GC-SCRIPT-P2] PASS Sector2 nonzero armor remainder");

    p2Fixture(6,19,10,2); before = player;
    assert(EspNativeGameplayEventChain_execute(26,4,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&before); assert(standalone == 1);
    p2Fixture(6,31,10,2); before = player; expected = before; expected.credits -= 20U;
    assert(EspNativeGameplayEventChain_execute(26,4,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&before); assert(states[26] == 2);
    assert(p2Close(26,5,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assertPlayer(&expected); assert(states[26] == 3);
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result)); assertPlayer(&before);
    clockMs += 100; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assertPlayer(&expected); assert(states[26] == 3 && !EspNativeGameplayEventChain_isWaiting());
    puts("[GC-SCRIPT-P2] PASS Sector5 credit debit AFTER dialogue and exact retry");

    p2Fixture(6,31,10,5); before = player; expected = before; expected.credits += 20U;
    assert(EspNativeGameplayEventChain_beginDialogCommand(26,12,0x500) == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assert(p2Close(26,12,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&expected);
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    clockMs += 499; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !dialogActive);
    ++clockMs; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && dialogActive);
    assertPlayer(&expected); assert(states[26] == 5);
    assert(p2Close(26,15,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_commit(&result) && states[26] == 6);
    assertPlayer(&expected);
    puts("[GC-SCRIPT-P2] PASS Sector5 credit grant + 500ms WAIT");

    p2Fixture(10,31,10,1); before = player; expected = before;
    expected.param1 = gcScriptLegacyHealth(before.param1,0x6400,message,sizeof(message));
    assert(EspNativeGameplayEventChain_beginDialogCommand(44,2,0x500) == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assert(p2Close(44,2,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assertPlayer(&expected); assert(scriptMessages == 0);
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert(scriptMessages == 1 && !strcmp(scriptText[0],message));
    clockMs += 299; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !dialogActive);
    ++clockMs; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && dialogActive);
    assert(scriptMessages == 1 && !strcmp(scriptText[0],"Health restored."));
    assert(p2Close(44,6,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_commit(&result) && states[44] == 2);
    assertPlayer(&expected); assert(!sounds);
    puts("[GC-SCRIPT-P2] PASS Junction Destroyed heal + 300ms WAIT + message");

    p2Fixture(3,100,10,1); before = player;
    commands[73].arg1 = 0xa02;
    assert(EspNativeGameplayEventChain_execute(29,5,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    assertPlayer(&before);
    p2Fixture(6,31,10,5); before = player;
    commands[88].arg1 = 0;
    assert(EspNativeGameplayEventChain_beginDialogCommand(26,12,0x500) == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_UNSUPPORTED_RESUME);
    assertPlayer(&before);
    puts("[GC-SCRIPT-P2] PASS unsupported gate resource / WAIT duration rejected before UI");
}

/* Real EventChain/filter/executor, original raw terminal bytecodes and exact
 * source/other target identities. Only the UI and automap hardware owners
 * are mocked; existing automap host tests and CYD exercise actual reveal bits. */
static void seedGiveMap(const GiveMapFixture* f) {
    seed(10);
    giveFixture=f; view.targetMapId=f->map;
    runtime.eventCount=(f->otherEvent!=UINT16_MAX && f->otherEvent>f->event?f->otherEvent:f->event)+1U;
    runtime.eventBytes=runtime.eventCount*ESP_MAP_EVENT_RECORD_BYTES;
    runtime.byteCodeCount=f->first+f->count;
    runtime.byteCodeBytes=runtime.byteCodeCount*ESP_MAP_BYTECODE_RECORD_BYTES;
    memset(states,0,sizeof(states)); memset(events,0,sizeof(events));
    memset(commands,0,sizeof(commands));
    unsigned tile=0;
    for (unsigned i=0;i<runtime.eventCount;++i) {
        if (i==f->event) tile=f->tile;
        else if (i==f->otherEvent) tile=f->otherTile;
        else if (i!=0U) ++tile;
        events[i]=tile;
        if (i==f->event) events[i]|=(uint32_t)f->first<<10U | (uint32_t)f->count<<19U;
    }
    memcpy(commands+f->first,f->code,f->count*sizeof(f->code[0]));
}
static void openGiveMap(const GiveMapFixture* f, unsigned offset) {
    EspNativeGameplayDialogResumeResult result;
    if (offset==f->firstDialog && offset!=0U) {
        assert(EspNativeGameplayEventChain_preflight(f->event,0U,0x500U)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
        assert(EspNativeGameplayEventChain_execute(f->event,0U,0x500U,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
        assert(!result.rollbackAvailable && !EspNativeGameplayEventChain_rollbackDialogResume(&result));
    } else assert(EspNativeGameplayEventChain_beginDialogCommand(f->event,(uint8_t)offset,0x500U)==ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assert(dialogActive && openedOffset==offset);
}
static EspNativeGameplayDialogResumeStatus closeGiveMap(const GiveMapFixture* f,unsigned offset,EspNativeGameplayDialogResumeResult* result) {
    EspNativeGameplayDialogClose close={0};
    close.sourceEventIndex=f->event; close.sourceCommandOffset=(uint8_t)offset;
    close.resumeCommandOffset=(uint8_t)(offset+1U); close.runFlags=0x500U;
    close.resumeRequested=1U; close.dialogCodeId=f->code[offset].id;
    close.backAllowed=(uint8_t)(close.dialogCodeId==8U);
    dialogActive=0;
    return EspNativeGameplayEventChain_resumeDialog(&close,result);
}
static void givemapOriginalCases(void) {
    for (unsigned i=0;i<GIVEMAP_CASE_COUNT;++i) {
        const GiveMapFixture* f=&giveMapCases[i];
        EspNativeGameplayDialogResumeResult result;
        seedGiveMap(f); dialogOk=0;
        if (f->firstDialog) {
            assert(EspNativeGameplayEventChain_execute(f->event,0,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
        } else assert(EspNativeGameplayEventChain_beginDialogCommand(f->event,0,0x500)==ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_IO_FAILED);
        assert(!dialogActive && !giveRevealed && states[f->event]==0);
        if(f->otherEvent!=UINT16_MAX)assert(states[f->otherEvent]==0);
        for(unsigned j=0;j<f->count;++j)assert(!removedBits[f->first+j]);
        dialogOk=1;
        openGiveMap(f,f->firstDialog);
        assert(giveRevealed==(f->firstDialog!=0U) && states[f->event]==0U);
        if(f->firstDialog)assert(states[f->otherEvent]==1U);
        if(f->code[f->firstDialog].id==8U) {
            /* BACK cancels the suffix, never the published prefix. */
            dialogActive=0;
            assert(giveRevealed==(f->firstDialog!=0U) && states[f->event]==0U);
            openGiveMap(f,f->firstDialog);
        }
        assert(closeGiveMap(f,f->firstDialog,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assert(giveRevealed && states[f->event]==f->finalState);
        if(f->otherEvent!=UINT16_MAX)assert(states[f->otherEvent]==1U);
        if(f->map==6U)assert(result.opcode.targetTile==248U && result.opcode.targetEventIndex==UINT16_MAX && !result.opcode.mutated);
        assert(result.rollbackAvailable);
        assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assert(states[f->event]==0U && giveRevealed==(f->firstDialog!=0U));
        if(f->otherEvent!=UINT16_MAX)assert(states[f->otherEvent]==(f->firstDialog!=0U));
        openGiveMap(f,f->firstDialog);
        assert(closeGiveMap(f,f->firstDialog,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
        assert(EspNativeGameplayEventChain_commit(&result));
        assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
        assert(giveRevealed && states[f->event]==f->finalState);
        if(f->otherEvent!=UINT16_MAX)assert(states[f->otherEvent]==1U);
        unsigned repeat=f->finalState?f->count-1U:f->firstDialog;
        openGiveMap(f,repeat);
        assert(closeGiveMap(f,repeat,&result)==(f->finalState?ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND:ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK));
        assert(!result.mutated && EspNativeGameplayEventChain_commit(&result));
        assert(giveRevealed && states[f->event]==f->finalState);
        for(unsigned j=0;j<f->count;++j)assert(!removedBits[f->first+j]);
    }
    const GiveMapFixture* f=&giveMapCases[1];
    EspNativeGameplayDialogResumeResult result;
    seedGiveMap(f); commands[f->first+1U].arg1=0x105ffU;
    assert(EspNativeGameplayEventChain_preflight(f->event,0,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    assert(!giveRevealed && !dialogActive);
    seedGiveMap(f); commands[f->first+3U].id=38U;
    assert(EspNativeGameplayEventChain_preflight(f->event,0,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    seedGiveMap(f); commands[f->first+1U].arg1=0x110509U;
    assert(EspNativeGameplayEventChain_preflight(f->event,0,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    seedGiveMap(f); giveOwnerReady=0U;
    assert(EspNativeGameplayEventChain_preflight(f->event,0,0x500)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY);
    seedGiveMap(f); giveApplyOk=0U;
    assert(EspNativeGameplayEventChain_execute(f->event,0,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assert(!giveRevealed && !dialogActive && states[f->otherEvent]==0U);
    seedGiveMap(&giveMapCases[5]); commands[giveFixture->first+2U].arg1=0x106ffU;
    assert(EspNativeGameplayEventChain_beginDialogCommand(giveFixture->event,0,0x500)!=ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assert(!giveRevealed && !dialogActive);
    seed(10);
    puts("[GIVEMAP-HOST] PASS 9 original command sequences, rollback, repeat, BACK boundary, invalid target/opcode/owner");
}

/* Exact Sector 2 event 0 bytecode, original BSP f39f0256. The target
 * event table is reduced to tiles 43/107; lock and string IO are controlled
 * leaves, not claims about the physical renderer/keypad. */
static EspNativeGameplayDialogClose seedPassword(void) {
    static const EspMapByteCode witness[] = {
        {10,0x807,0x100},{13,0x1d1,0x100},{11,0x2030b,0x100},
        {4,9,0x100},{19,0x10b,0x100},{8,10,0x10100}
    };
    seed(10);
    passwordFixture = 1; view.targetMapId = 3;
    runtime.eventCount = 2U; runtime.eventBytes = 2U * ESP_MAP_EVENT_RECORD_BYTES;
    runtime.byteCodeCount = 6U; runtime.byteCodeBytes = 6U * ESP_MAP_BYTECODE_RECORD_BYTES;
    events[0] = 43U | (6U << 19); events[1] = 107U | (6U << 10);
    states[0] = states[1] = 0U;
    memcpy(commands, witness, sizeof(witness));
    EspNativeGameplayDialogClose close = {0};
    close.sourceEventIndex = 0; close.sourceCommandOffset = 0;
    close.resumeCommandOffset = 1; close.runFlags = 0x500;
    close.dialogCodeId = 10; close.resumeRequested = 1;
    return close;
}

static void passwordMessageCases(void) {
    EspNativeGameplayDialogClose close = seedPassword();
    EspNativeGameplayDialogResumeResult result;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    assert(passwordLocked && passwordTexture == 9 && !states[0] && !states[1] && !scriptMessages);
    close.resumeRequested = 0;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    assert(passwordLocked && !states[0] && !states[1]);
    close.resumeRequested = 1;
    passwordFailRead = 1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assert(passwordLocked && passwordTexture == 9 && !states[0] && !states[1] && !scriptMessages && !pack);
    passwordFailRead = 0;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!passwordLocked && passwordTexture == 10 && states[0] == 1 && states[1] == 2);
    assert(result.rollbackAvailable && !scriptMessages &&
           EspNativeGameplayEventChain_hasStagedMessages(&result));
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
    assert(passwordLocked && passwordTexture == 9 && !states[0] && !states[1] && !scriptMessages);
    assert(!EspNativeGameplayEventChain_hasStagedMessages(&result));
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(EspNativeGameplayEventChain_commit(&result));
    assert(scriptMessages == 2 && !strcmp(scriptText[0],"Correct code!") &&
           !strcmp(scriptText[1],"Terminal opened"));
    assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
    assert(!EspNativeGameplayEventChain_hasStagedMessages(&result));
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    close = seedPassword(); commands[0].id = 7U;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    close = seedPassword(); commands[3].id = 38U;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    close = seedPassword(); commands[3].arg1 = 999U;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    close = seedPassword();
    for (unsigned i=1;i<6;++i) commands[i]=(EspMapByteCode){4,9,0x100};
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    close = seedPassword();
    commands[1]=(EspMapByteCode){4,9,0x100};
    assert(EspNativeGameplayEventChain_preflightRange(0,1,2,0x500) ==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    assert(EspNativeGameplayEventChain_executeRange(0,1,2,0x500,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!result.mutated && result.rollbackAvailable && !scriptMessages);
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
    assert(!EspNativeGameplayEventChain_hasStagedMessages(&result));
    assert(EspNativeGameplayEventChain_executeRange(0,1,2,0x500,&result) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    dialogActive = 1; /* controlled successor modal owns publication */
    assert(EspNativeGameplayEventChain_commit(&result));
    assert(scriptMessages == 2 && !presents && !decoratedPresents);
    assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
    seed(10);
    puts("[PASSWORD-HOST] PASS Sector2 event0 exact opcode sequence, message FIFO, invalid resume, IO rollback, state/lock rollback, capacity, modal publication guard");
}

/* Sector2 event70 exact bytecode (one line, one self-state). */
static EspNativeGameplayDialogClose seedPasswordOpen(void) {
    static const EspMapByteCode witness[]={
        {10,0x1211,0x100},{13,0x114,0x100},{15,0x114,0x100},
        {4,0x13,0x100},{19,0x1d08,0x100},{8,0x14,0x10100}
    };
    EspNativeGameplayDialogClose close=seedPassword();
    passwordLineIndex=276U; passwordMessageIndex=19U;
    runtime.eventCount=1; runtime.eventBytes=ESP_MAP_EVENT_RECORD_BYTES;
    events[0]=936U|(6U<<19); memcpy(commands,witness,sizeof(witness));
    return close;
}
static void passwordDoorCases(void) {
    EspNativeGameplayDialogClose close=seedPasswordOpen();
    EspNativeGameplayDialogResumeResult result;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    assert(passwordLocked && !passwordOpen && passwordTexture==9U && !sounds);
    passwordFailRead=1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assert(passwordLocked && !passwordOpen && passwordTexture==9U && !states[0] &&
           !passwordAnimPending && !sounds && !scriptMessages);
    passwordFailRead=0; passwordDoorFail=1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assert(passwordLocked && !passwordOpen && passwordTexture==9U && !sounds);
    passwordDoorFail=0;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!passwordLocked && passwordOpen && passwordTexture==10U && states[0]==1U &&
           passwordAnimPending && !sounds && !scriptMessages);
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
    assert(passwordLocked && !passwordOpen && passwordTexture==9U && !states[0] && !passwordAnimPending);
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    passwordAnimPending=0; /* controlled successful animation/frame publication */
    assert(EspNativeGameplayEventChain_commit(&result));
    assert(passwordOpen && !passwordLocked && sounds==2U && scriptMessages==2U &&
           !EspNativeGameplayEventChain_rollbackDialogResume(&result));
    /* Legacy locked/already-target OPEN/CLOSE are non-handled: no sound or removal. */
    close=seedPasswordOpen(); commands[1]=(EspMapByteCode){15,276,0x300};
    assert(EspNativeGameplayEventChain_executeRange(0,1,2,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!removedBits[1] && !passwordOpen && !sounds && !result.mutated);
    assert(EspNativeGameplayEventChain_commit(&result));
    close=seedPasswordOpen(); passwordLocked=0; passwordTexture=10; passwordOpen=1;
    commands[1]=(EspMapByteCode){15,276,0x300};
    assert(EspNativeGameplayEventChain_executeRange(0,1,2,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!removedBits[1] && passwordOpen && !result.mutated);
    assert(EspNativeGameplayEventChain_commit(&result));
    /* CLOSE->LOCK->SOUND mirrors Sector3 event69 line family, with a synthetic tail. */
    close=seedPasswordOpen(); passwordLocked=0; passwordTexture=10; passwordOpen=1;
    commands[1]=(EspMapByteCode){16,276,0x100};
    commands[2]=(EspMapByteCode){12,276,0x100};
    commands[3]=(EspMapByteCode){42,5068,0x100};
    assert(EspNativeGameplayEventChain_executeRange(0,1,4,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!passwordOpen && passwordLocked && passwordTexture==9U && !sounds);
    assert(EspNativeGameplayEventChain_rollbackDialogResume(&result));
    assert(passwordOpen && !passwordLocked && passwordTexture==10U && !passwordAnimPending && !sounds);
    assert(EspNativeGameplayEventChain_executeRange(0,1,4,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    passwordAnimPending=0;
    assert(EspNativeGameplayEventChain_commit(&result) && sounds==2U);
    close=seedPasswordOpen(); commands[3]=(EspMapByteCode){15,276,0x100};
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    close=seedPasswordOpen(); commands[2].arg1=999U;
    assert(EspNativeGameplayEventChain_preflight(0,1,0x500)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    seed(10);
    puts("[PASSWORD-DOOR-HOST] PASS original event70 closure, open/lock/texture rollback, locked/target noops, close-lock-sound and bounded refusals");
}
/* Sector3 event57 exact bytecode, reduced one-event table. First no-back
 * follows PASSWORD, second follows weapon restore. Native weapon selector
 * and PlayerState are real; modal publication is controlled. */
static EspNativeGameplayDialogClose seedPasswordWeapons(void) {
    static const EspMapByteCode witness[]={
        {26,7,0x100},{10,0x908,0x10100},{26,10,0x10100},
        {32,1,0x10100},{26,11,0x10100},{19,0x140f,0x10100},{8,12,0x20100}
    };
    EspNativeGameplayDialogClose close=seedPassword();
    runtime.eventCount=1; runtime.eventBytes=ESP_MAP_EVENT_RECORD_BYTES;
    runtime.byteCodeCount=7; runtime.byteCodeBytes=7U*ESP_MAP_BYTECODE_RECORD_BYTES;
    events[0]=655U|(7U<<19); memcpy(commands,witness,sizeof(witness));
    states[0]=1U; passwordMessageIndex=11U;
    close.sourceCommandOffset=2U; close.resumeCommandOffset=3U; close.dialogCodeId=26U;
    EspNativeGameplayPlayerState initial;
    assert(EspNativeGameplayPlayerState_snapshot(&initial));
    initial.weapons=0x200U; initial.disabledWeapons=0x408U; initial.weapon=2U;
    assert(EspNativeGameplayPlayerState_restore(&initial));
    return close;
}
static void passwordModalCases(void) {
    EspNativeGameplayDialogClose close=seedPasswordWeapons();
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayPlayerState before, expected;
    assert(EspNativeGameplayPlayerState_snapshot(&before));
    assert(EspNativeGameplayEventChain_preflightDialogCommand(0,2,0x500)==
           ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    assertPlayer(&before);
    dialogOk=0;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assertPlayer(&before);
    assert(!dialogActive);
    assert(states[0]==1U && !removedBits[5]);
    dialogOk=1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    expected=before; expected.weapons=0x208U; expected.disabledWeapons=0U; expected.weapon=3U;
    assertPlayer(&expected);
    assert(dialogActive && openedOffset==4U && states[0]==1U &&
           !result.rollbackAvailable && !EspNativeGameplayEventChain_isWaiting());
    dialogActive=0; close.sourceCommandOffset=4U; close.resumeCommandOffset=5U;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(states[0]==2U && EspNativeGameplayEventChain_commit(&result));
    assertPlayer(&expected);
    assert(!EspNativeGameplayEventChain_rollbackDialogResume(&result));
    close=seedPasswordWeapons(); commands[1].id=7U;
    assert(EspNativeGameplayEventChain_preflightDialogCommand(0,2,0x500)!=ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    close=seedPasswordWeapons(); commands[3].arg1=0U;
    assert(EspNativeGameplayEventChain_preflightDialogCommand(0,2,0x500)!=ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
    close=seedPasswordOpen(); commands[1]=(EspMapByteCode){36,0,0x100};
    assert(EspNativeGameplayEventChain_executeRange(0,1,2,0x500,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(!result.mutated && EspNativeGameplayEventChain_commit(&result));
    close=seedPasswordOpen(); commands[1]=(EspMapByteCode){36,1,0x100};
    assert(EspNativeGameplayEventChain_preflightRange(0,1,2,0x500)==ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    seed(10);
    puts("[PASSWORD-MODAL-HOST] PASS restoreWeapons familiar merge, ammo selection, successor no-back commit/rollback, provenance and REFRESHVIEW");
}
/* Sector3 event39 exact records, reduced source and target table.
 * Real WAIT/frame/shift/journal; external providers modeled. */
static EspNativeGameplayDialogClose seedPasswordShake(void) {
    static const EspMapByteCode witness[]={
        {10,0x3c3b,0x100},{29,0x10005dc,0x100},{42,0x13cb,0x100},
        {42,0x140d,0x100},{37,0x5dc,0x100},{18,0xd0e,0x300},
        {18,0xe0f,0x300},{18,0xf0e,0x300},{18,0xe0d,0x300},
        {11,0x3120d,0x100},{26,0x3d,0x100},{19,0xe09,0x100},{8,0x34,0x10100}
    };
    EspNativeGameplayDialogClose close=seedPassword();
    runtime.byteCodeCount=13U; runtime.byteCodeBytes=13U*ESP_MAP_BYTECODE_RECORD_BYTES;
    events[0]=457U|(13U<<19); events[1]=589U|(13U<<10);
    memcpy(commands,witness,sizeof(witness)); passwordMessageIndex=61U;
    return close;
}
static void passwordShakeCases(void) {
    EspNativeGameplayDialogClose close=seedPasswordShake();
    EspNativeGameplayDialogResumeResult result;
    assert(EspNativeGameplayEventChain_preflightPasswordWait(0,1,0x500)==
           ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    close.resumeRequested=0;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    close.resumeRequested=1;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assert(EspNativeGameplayEventChain_isWaiting() && !sounds && !scriptMessages &&
           !states[0] && !states[1] && !topology[0]);
    frameOk=0;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !sounds && !presents);
    frameOk=1; presentOk=0;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && !sounds);
    presentOk=1;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && sounds==2U &&
           scriptMessages==1U && !strcmp(scriptText[0],"Correct code!"));
    unsigned paints=(unsigned)presents;
    clockMs+=74U; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert((unsigned)presents==paints);
    clockMs++; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert((unsigned)presents>paints && sounds==2U);
    for(unsigned x=0;x<160;++x)
        assert(pixels[1+x]==0xbeef && pixels[1+119*160+x]==0xbeef);
    clockMs+=1424U;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) && EspNativeGameplayEventChain_isWaiting());
    clockMs++; dialogOk=0;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner) &&
           EspNativeGameplayEventChain_isWaiting() && !dialogActive);
    assert(!states[0] && !states[1] && !topology[0] && sounds==2U);
    for(unsigned i=5;i<=8;++i) assert(!removedBits[i]);
    clockMs+=100U; dialogOk=1;
    assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
    assert(dialogActive && openedOffset==10U && !EspNativeGameplayEventChain_isWaiting() &&
           states[1]==3U && states[0]==0U && topology[0]==4U && sounds==2U);
    for(unsigned i=5;i<=8;++i) assert(removedBits[i]);
    dialogActive=0; close.dialogCodeId=26U; close.sourceCommandOffset=10U; close.resumeCommandOffset=11U;
    assert(EspNativeGameplayEventChain_resumeDialog(&close,&result)==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK);
    assert(states[0]==1U && EspNativeGameplayEventChain_commit(&result));
    close=seedPasswordShake(); commands[1].arg1|=0x1000U;
    assert(EspNativeGameplayEventChain_preflightPasswordWait(0,1,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    close=seedPasswordShake(); commands[4].arg1--;
    assert(EspNativeGameplayEventChain_preflightPasswordWait(0,1,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    close=seedPasswordShake(); commands[1].arg1=0x30005dcU;
    assert(EspNativeGameplayEventChain_preflightPasswordWait(0,1,0x500)!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK);
    seed(10);
    puts("[PASSWORD-SHAKE-HOST] PASS early wait, first-present clock, cadence, sound once, HIDE/state rollback/retry and no-back completion");
}
#ifdef PASSWORD_CORPUS_HOST
/* Real Password_begin/taps/takeCompletion and real EventChain preflight.
 * PAK lengths and bytecode are exact; glyphs, string bytes and display IO
 * are controlled leaves. This does not execute the admitted suffix. */
/* The resident's choreography is reproduced here at the public API boundary:
 * execute prefix, model successful animation/presentation, open dialog,
 * commit, then close through real EventChain; WAIT uses real serviceWait.
 * This is not a test of the resident dispatcher, physical display or entities. */
static void passwordCorpusExecute(const PasswordCorpusCase* f,
        const EspNativeGameplayPasswordCompletion* completion) {
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogResumeStatus status;
    EspNativeGameplayDialogClose close=completion->close;
    unsigned waits=0,steps=0;
    assert(completion->correct && completion->pending && !dialogActive && !pack);
    corpusExecuting=1;
    corpusDialogCount=corpusTopologyCount=corpusSoundCount=corpusMessageCount=0;
    assert(f->lineCount<=1024U);
    for(unsigned i=0;i<f->lineCount;++i) {
        corpusOpen[i]=(f->lineFlags[i]&64U)!=0U;
        corpusLocked[i]=(f->lineFlags[i]&1024U)!=0U;
        corpusTexture[i]=f->lineTextures[i];
    }
    EspNativeGameplayPlayerState expected;
    assert(EspNativeGameplayPlayerState_snapshot(&expected));
    /* Explicit synthetic player ownership witness for ENABLEWEAPONS. */
    expected.weapons=0x200U; expected.disabledWeapons=0x408U; expected.weapon=2U;
    assert(EspNativeGameplayPlayerState_restore(&expected));
    if(f->restoreWeapons) {
        expected.weapons=0x208U; expected.disabledWeapons=0; expected.weapon=3U;
    }
    printf("[PASSWORD-SUFFIX] BEGIN map=%u event=%u offset=%u state=%u\n",
           f->map,f->event,f->offset,f->state); fflush(stdout);
    if(completion->resumeDialogOffset!=UINT8_MAX) {
        status=ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;
        if(close.resumeCommandOffset<completion->resumeDialogOffset)
            status=EspNativeGameplayEventChain_executeRange(f->event,close.resumeCommandOffset,
                       completion->resumeDialogOffset,0x500U,&result);
        assert(status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK ||
               status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND);
        passwordAnimPending=0; /* controlled successful frame */
        assert(EspNativeGameplayEventChain_beginDialogCommand(f->event,
                   completion->resumeDialogOffset,0x500U)==ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK);
        if(status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK)
            assert(EspNativeGameplayEventChain_commit(&result));
        status=ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED;
    } else status=EspNativeGameplayEventChain_resumeDialog(&close,&result);
    for(;;) {
        assert(++steps<=12U);
        if(status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK ||
           status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
            passwordAnimPending=0; /* modeled successful frame */
            if(status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK)
                assert(EspNativeGameplayEventChain_commit(&result));
            break;
        }
        assert(status==ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
        if(EspNativeGameplayEventChain_isWaiting()) {
            assert(!dialogActive && !passwordAnimPending);
            ++waits; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
            clockMs+=10001U; assert(EspNativeGameplayEventChain_serviceWait(&renderOwner));
            assert(!EspNativeGameplayEventChain_isWaiting());
            if(!dialogActive) break;
        }
        assert(dialogActive);
        uint32_t g=((events[f->event]>>10)&511U)+openedOffset;
        memset(&close,0,sizeof(close)); close.sourceEventIndex=f->event;
        close.sourceCommandOffset=openedOffset; close.resumeCommandOffset=openedOffset+1U;
        close.dialogCodeId=commands[g].id; close.runFlags=0x500U; close.resumeRequested=1U;
        dialogActive=0;
        status=EspNativeGameplayEventChain_resumeDialog(&close,&result);
    }
    assert(!dialogActive && !EspNativeGameplayEventChain_isWaiting() && !pack && !passwordLease);
    assertPlayer(&expected);
    const uint32_t actual[]={
        corpusHash8(states,f->eventCount),corpusHash8(removedBits,f->codeCount),
        corpusHash8(corpusOpen,f->lineCount),corpusHash8(corpusLocked,f->lineCount),
        corpusHash16(corpusTexture,f->lineCount),corpusHash(corpusDialogs,corpusDialogCount),
        corpusHash(corpusTopology,corpusTopologyCount),corpusHash(corpusSounds,corpusSoundCount),
        corpusHash(corpusMessages,corpusMessageCount)};
    for(unsigned k=0;k<9U;++k) {
        if(actual[k]!=f->expected[k])
            printf("[PASSWORD-SUFFIX] MISMATCH field=%u actual=%08x expected=%08x\n",
                   k,(unsigned)actual[k],(unsigned)f->expected[k]);
        fflush(stdout);
        assert(actual[k]==f->expected[k]);
    }
    assert(corpusDialogCount==f->dialogCount && waits==f->waitCount &&
           corpusTopologyCount==f->topologyCount && corpusSoundCount==f->soundCount &&
           corpusMessageCount==f->messageCount && topology[0]==f->topologyCount);
    printf("[PASSWORD-SUFFIX] PASS map=%u event=%u offset=%u dialogs=%u waits=%u topology=%u sounds=%u messages=%u\n",
           f->map,f->event,f->offset,corpusDialogCount,waits,corpusTopologyCount,corpusSoundCount,corpusMessageCount);
    corpusExecuting=0;
}

static void passwordCorpusCases(void) {
    unsigned opened=0, refused=0, completions=0;
    for(unsigned i=0;i<sizeof(passwordCorpus)/sizeof(passwordCorpus[0]);++i) {
        const PasswordCorpusCase* f=&passwordCorpus[i];
        for(unsigned outcome=0;outcome<(f->denied?1U:3U);++outcome) {
            seed(10);
            passwordCorpusCase=f;
            assert(f->eventCount<=sizeof(events)/sizeof(events[0]) &&
                   f->codeCount<=sizeof(commands)/sizeof(commands[0]));
            memcpy(events,f->events,f->eventCount*sizeof(events[0]));
            memcpy(commands,f->codes,f->codeCount*sizeof(commands[0]));
            runtime.eventCount=f->eventCount; runtime.byteCodeCount=f->codeCount;
            runtime.eventBytes=f->eventCount*ESP_MAP_EVENT_RECORD_BYTES;
            runtime.byteCodeBytes=f->codeCount*ESP_MAP_BYTECODE_RECORD_BYTES;
            for(unsigned j=0;j<f->eventCount;++j) states[j]=(events[j]>>25)&15U;
            states[f->event]=(uint8_t)f->state;
            view.targetMapId=(uint8_t)f->map;
            uint8_t before[sizeof(states)], removedBefore[sizeof(removedBits)];
            memcpy(before,states,sizeof(states)); memcpy(removedBefore,removedBits,sizeof(removedBits));
            EspNativeGameplayPlayerState playerBefore;
            assert(EspNativeGameplayPlayerState_snapshot(&playerBefore));
            EspNativeGameplayPasswordBeginStatus status=EspNativeGameplayPassword_begin(f->event,f->offset,0x500U);
            printf("[PASSWORD-CORPUS-HOST] map=%u event=%u offset=%u state=%u status=%s outcome=%u\n",
                   f->map,f->event,f->offset,f->state,EspNativeGameplayPassword_beginStatusName(status),outcome);
            if(f->denied) {
                assert(status==ESP_NATIVE_GAMEPLAY_PASSWORD_BEGIN_UNSUPPORTED_RESUME);
                assert(!passwordLease && !pack && !presents && !EspNativeGameplayPassword_isActive());
                ++refused;
            } else {
                assert(status==ESP_NATIVE_GAMEPLAY_PASSWORD_BEGIN_OK && passwordLease && pack &&
                       EspNativeGameplayPassword_isActive());
                unsigned length=f->lengths[f->code];
                if(outcome!=0) for(unsigned j=0;j<length;++j)
                    assert(EspNativeGameplayPassword_handleTap(outcome==2?10:65,50)==ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_REDRAWN);
                assert(EspNativeGameplayPassword_handleTap(120,110)==ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_SUBMITTED);
                EspNativeGameplayPasswordCompletion completion;
                assert(EspNativeGameplayPassword_takeCompletion(&completion));
                assert(completion.pending==1U && completion.correct==(outcome==2) &&
                       completion.hadInput==(outcome!=0) &&
                       completion.close.resumeRequested==(outcome==2) &&
                       completion.close.sourceEventIndex==f->event &&
                       completion.close.sourceCommandOffset==f->offset &&
                       completion.close.resumeCommandOffset==f->offset+1U &&
                       completion.resumeDialogOffset==f->dialogOffset &&
                       completion.close.resumeCodeId==f->dialogOpcode &&
                       completion.expectedLength==length &&
                       completion.enteredLength==(outcome?length:0U));
                EspNativeGameplayPasswordCompletion second;
                assert(!EspNativeGameplayPassword_takeCompletion(&second));
                assert(!passwordLease && !pack && !EspNativeGameplayPassword_isActive());
                ++completions;
                if(outcome==0) ++opened;
                assert(!memcmp(before,states,sizeof(states)) &&
                       !memcmp(removedBefore,removedBits,sizeof(removedBits)) &&
                       !dialogActive && !scriptMessages && !sounds);
                assertPlayer(&playerBefore);
                if(outcome==2) passwordCorpusExecute(f,&completion);
            }
            passwordCorpusCase=NULL;
        }
    }
    assert(opened==31 && refused==0 && completions==93);
    seed(10);
    puts("[PASSWORD-CORPUS-HOST] PASS 31/31 source routes, admitted=31 refused=0 completions=93");
    puts("[PASSWORD-SUFFIX] PASS 31/31 authored continuations, 9 oracle witnesses per source, controlled external owners");
}
#endif

int main(void) {
#ifdef PASSWORD_CORPUS_HOST
    passwordCorpusCases();
#endif
    passwordMessageCases();
    passwordDoorCases();
    passwordModalCases();
    passwordShakeCases();
    givemapOriginalCases();
    creditCases();
    doctorCases();
    p2Cases();
    EspNativeGameplayDialogResumeResult result;
    struct Render_s* render = &renderOwner;
    EspNativeGameplayFrameStats frame;
    seed(10);
    assert(EspNativeGameplayPresentGate_armOne());
    /* Regression witness: renderTurn MUST refuse a pre-armed gate. The old
     * WAIT implementation hit exactly this guard forever, before any raster. */
    assert(!EspNativeGameplayFrame_renderTurn(render, 0, &frame));
    assert(!EspNativeDynamicLineRender_composeTurn(render, 0, &frame));
    assert(presents == 0 && renderCalls == 0);
    EspNativeGameplayPresentGate_cancel();
    assert(EspNativeDynamicLineRender_composeTurn(render, 0, &frame));
    assert(frame.active && !frame.finalPresented && !frame.presentMicros);
    assert(presents == 0 && freshFrames == 0 && moveFrameResults == 1);
    assert(spritePublications == 0);
    /* One failed turn above delivered a failed frame result; compose itself
     * consumes neither door frames nor move-event publications. */
    assert(lineView.openCount == 1 && textureBits == 1);
    assert(EspNativeGameplayFrame_renderTurn(render, 0, &frame));
    assert(frame.finalPresented && presents == 1 && freshFrames == 1 && decoratedPresents == 1);
    assert(spritePublications == 1);
    /* World raster/visibility still runs; the map replaces the full frame
     * BEFORE the only physical present. Never expose the transient 3D view. */
    seed(10); automapOwned = 1;
    assert(EspNativeGameplayFrame_renderTurn(render, 0, &frame));
    assert(frame.active && frame.finalPresented && automapRenders == 1);
    assert(renderCalls == 1 && presents == 1 && freshFrames == 0);
    assert(frame.frameAfterFNV != 0U);
    for (size_t i = 0U; i < 160U * 120U; ++i)
        assert(pixels[1 + i] == 0xa55aU);
    /* Even an ambient/preview publication is not allowed to reveal 3D
     * while a modal map owns the screen. */
    seed(10); automapOwned = 1;
    assert(EspNativeDynamicLineRender_renderAmbient(render, &frame));
    assert(frame.active && frame.finalPresented);
    assert(automapRenders == 1 && presents == 1 && freshFrames == 0);
    for (size_t i = 0U; i < 160U * 120U; ++i)
        assert(pixels[1 + i] == 0xa55aU);
    /* Rendering failure must not fall through to a 3D presentation. */
    seed(10); automapOwned = 1; automapRenderOk = 0;
    assert(!EspNativeGameplayFrame_renderTurn(render, 0, &frame));
    assert(automapRenders == 1 && presents == 0 && freshFrames == 0);
    seed(9);
    assert(EspNativeGameplayEventChain_execute(67,9,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED);
    assert(standalone == 1 && player.credits == 9 && hides == 0 && !pack && notes == 0);
    seed(10); dialogOk = 0;
    assert(EspNativeGameplayEventChain_execute(67,9,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED);
    assert(player.credits == 10 && states[66] == 1 && topology[0] == 0 && removedBits[159] == 0);
    dialogOk = 1; openPaid(); closePaid();
    frameOk = 0; clockMs = 50000;
    assert(EspNativeGameplayEventChain_serviceWait(render) && sounds == 0 &&
        !EspNativeGameplayPresentGate_isArmed() && notes == 0 && presents == 0);
    frameOk = 1;
    assert(EspNativeGameplayEventChain_serviceWait(render) && sounds == 1);
    assert(presents == 1 && freshFrames == 0 && decoratedPresents == 0 && moveFrameResults == 0);
    assert(spritePublications == 0);
    unsigned colored = 0;
    for (unsigned i = 0; i < 160U * 120U; ++i) colored += pixels[1+i] == 0xfc00U;
    assert(colored > 45U); /* Canonical RGB565 orange; no red/blue swap. */
    clockMs += 349; assert(EspNativeGameplayEventChain_serviceWait(render) && notes == 0);
    frameOk = 0; clockMs++;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(EspNativeGameplayEventChain_isWaiting() && noteStaged == 0 && notes == 0);
    assert(states[67] == 4 && removedBits[168] == 0 && topology[0] == 1);
    frameOk = 1;
    clockMs += 100;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(!EspNativeGameplayEventChain_isWaiting() && player.credits == 0 && sounds == 1);
    assert(notes == 1 && states[67] == 5 && states[17] == 1 && removedBits[168] == 1);
    for (unsigned x = 0; x < 160; ++x) {
        assert(pixels[1+x] == 0xbeef && pixels[1+119*160+x] == 0xbeef);
    }
    assert(pixels[0] == 0xbeef && pixels[160*120+1] == 0xbeef);
    seed(10); commands[163].id = 38;
    assert(EspNativeGameplayEventChain_execute(67,9,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    assert(player.credits == 10 && !dialogActive && hides == 0);
    seed(10); showOk = 0;
    assert(EspNativeGameplayEventChain_preflightInteraction(67,9,0x500) == ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED);
    assert(player.credits == 10 && topology[0] == 0);
    seed(10); openPaid(); closePaid(); clockMs = UINT32_MAX - 99U;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    clockMs = 249; assert(EspNativeGameplayEventChain_serviceWait(render) && notes == 0);
    clockMs = 250; assert(EspNativeGameplayEventChain_serviceWait(render) && notes == 1);
    assert(sounds == 1);
    seed(30); openPaid();
    assert(EspNativeGameplayEventChain_execute(67,9,0x500,&result) == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID);
    assert(player.credits == 20); /* Repeated SELECT cannot charge a second time. */
    closePaid(); assert(EspNativeGameplayEventChain_serviceWait(render));
    clockMs += 350; noteOk = 0;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(EspNativeGameplayEventChain_isWaiting() && notes == 0 && states[67] == 4);
    noteOk = 1; clockMs += 100;
    assert(EspNativeGameplayEventChain_serviceWait(render) && notes == 1);
    assert(player.credits == 20 && sounds == 1);
    seed(10); openPaid(); closePaid(); presentOk = 0;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    clockMs += 10000;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(sounds == 0 && notes == 0 && EspNativeGameplayEventChain_isWaiting());
    presentOk = 1;
    assert(EspNativeGameplayEventChain_serviceWait(render) && sounds == 1);
    clockMs += 350;
    assert(EspNativeGameplayEventChain_serviceWait(render) && notes == 1);
    seed(30); openPaid(); closePaid();
    assert(EspNativeGameplayEventChain_serviceWait(render));
    clockMs += 350; presentOk = 0;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(EspNativeGameplayEventChain_isWaiting() && player.credits == 20);
    assert(notes == 0 && !noteStaged && states[67] == 4 && topology[0] == 1);
    assert(removedBits[168] == 0 && sounds == 1);
    presentOk = 1; clockMs += 100;
    assert(EspNativeGameplayEventChain_serviceWait(render));
    assert(!EspNativeGameplayEventChain_isWaiting() && notes == 1 && player.credits == 20);
    for (unsigned angle = 64; angle <= 192; angle += 64) {
        seed(20); view.viewAngle = view.destAngle = (int32_t)angle;
        openPaid(); closePaid();
        assert(EspNativeGameplayEventChain_serviceWait(render));
        assert(presents == 1 && sounds == 1 && notes == 0 && decoratedPresents == 0);
        clockMs += 350;
        assert(EspNativeGameplayEventChain_serviceWait(render));
        assert(!EspNativeGameplayEventChain_isWaiting() && notes == 1 && player.credits == 10);
        assert(presents == 2 && freshFrames == 1 && decoratedPresents == 1);
        assert(view.viewAngle == (int32_t)angle && view.destAngle == (int32_t)angle);
    }
    EspNativeGameplayEventChain_reset();
    assert(!EspNativeGameplayEventChain_isWaiting());
    puts("paid_interaction_host: PASS automap retains screen ownership over 3D turn frames, fail-closed, real frame/gate, WAIT and guards");
    return 0;
}
