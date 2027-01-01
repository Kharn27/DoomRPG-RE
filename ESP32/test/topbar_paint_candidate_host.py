#!/usr/bin/env python3
"""C5c2b: actual status paint + actual fresh action top-bar transaction.
Only raster I/O and residency leaves are controlled. Not a physical LCD test.
"""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
status = (root / "src/esp_native_gameplay_status_message.c").read_text()
action = (root / "src/esp_native_gameplay_action_engine.c").read_text()
facing = (root / "src/esp_native_gameplay_facing_label.c").read_text()

def body(src, sig):
    assert src.count(sig) == 1, sig
    start = src.index(sig)
    opening = src.index("{", start)
    depth = 0
    for i in range(opening, len(src)):
        depth += (src[i] == "{") - (src[i] == "}")
        if depth == 0:
            return src[start:i+1]
    raise AssertionError(sig)

def action_leaf(src):
    macros = "\n".join(line for line in src.splitlines()
        if re.match(r"#define (ACTION_REMOVED_BYTES\b|ACTION_FEEDBACK_|FEEDBACK_)", line)
        and not line.endswith("\\"))
    from sdl_f27_native_gameplay_header_host import restore_pre_res60
    owner_src = restore_pre_res60("esp_native_gameplay_action_engine.c", src.encode()).decode()
    owners = owner_src[owner_src.index("typedef struct ActionPending_s"):
                 owner_src.index("static uint16_t viewportBorderSnapshot")]
    owners += owner_src[owner_src.index("typedef struct DirectionalCueOwner_s"):
                  owner_src.index("static uint16_t directionCueSnapshot")]
    return "\n".join([macros, owners,
        body(src, "static uint32_t removedFNV("),
        body(src, "static const char* feedbackText("),
        "#define drawGlyph actionDrawGlyph",
        body(src, "static int drawGlyph("),
        body(src, "static int paintFeedbackImpl("),
        body(src, "static int paintFeedback("),
        "#undef drawGlyph",
        "/* C5c2b fresh top-bar transaction:" +
        src.split("/* C5c2b fresh top-bar transaction:", 1)[1]])

prefix = r'''
#include <assert.h>
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_action_paint_candidate.h"
#include "esp_native_gameplay_destructible.h"
#define DRPG_LOGT(...) do { if (0) printf(__VA_ARGS__); } while (0)
'''
leaves = r'''
static uint16_t screen[160 * 120], other[160 * 120];
static void* fb = screen;
static int pack, failOpen, failRead, failTile, failGlyph, failNotches, resident = 1;
static int hudCandidateBusyMock;
int EspNativeGameplayProjectionOverlay_candidateActive(void) { return hudCandidateBusyMock; }
static int glyphs, tiles;
static EspPlayerViewState pose = {.active=1, .targetMapId=1};
const EspPlayerViewState* EspPlayerView_view(void) { return &pose; }
const char* EspMapCatalog_nameForId(uint8_t id) { return id==1 ? "/intro.bsp" : NULL; }
int EspAssetPack_isOpen(void) { return pack; }
int EspAssetPack_open(const char* path) {
    assert(!pack && !strcmp(path, ESP_ASSET_PACK_DEFAULT_PATH));
    if (failOpen) return 0;
    pack=1; return 1;
}
void EspAssetPack_close(void) { assert(pack); pack=0; }
int EspAssetPack_findEntry(const char* name, EspAssetPackEntry* entry) {
    assert(pack && !strcmp(name, "/intro.bsp")); memset(entry,0,sizeof(*entry)); return 1;
}
EspMapStringReadStatus EspMapStrings_read(const EspAssetPackEntry* entry,
    const EspMapStringRef* ref, char* dest, size_t cap, size_t* count) {
    assert(entry && pack && cap>=5 && ref->length==4);
    if (failRead) return ESP_MAP_STRING_READ_IO_ERROR;
    memcpy(dest,"TEST",5); *count=4; return ESP_MAP_STRING_READ_OK;
}
void* Esp32PlatformVideo_framebuffer(void) { return fb; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return sizeof(screen); }
int EspNativeGameplayHud_paintTopTouchNotches(void) { assert(pack); return !failNotches; }
EspNativeIndexedBmpStatus EspNativeIndexedBmp_open(const char* name,
    EspNativeIndexedBmp* bmp, EspNativeIndexedBmpStats* stats) {
    assert(pack && stats);
    if (!strcmp(name,"k.bmp")) { bmp->width=20; bmp->height=20; }
    else { assert(!strcmp(name,"a.bmp")); bmp->width=144; bmp->height=72; }
    return ESP_NATIVE_INDEXED_BMP_OK;
}
EspNativeIndexedBmpStatus EspNativeIndexedBmp_tile(const EspNativeIndexedBmp* bmp,
    uint16_t* dst, uint16_t fw, uint16_t fh, int16_t x, int16_t y,
    uint16_t w, uint16_t h, uint8_t tr, EspNativeIndexedBmpStats* stats) {
    assert(pack && bmp && dst==fb && fw==160 && fh==120 && x==0 && y==0 &&
           w==160 && h==20 && tr==0 && stats);
    ++tiles; dst[0]=0x1234;
    return failTile ? ESP_NATIVE_INDEXED_BMP_READ_FAILED : ESP_NATIVE_INDEXED_BMP_OK;
}
EspNativeIndexedBmpStatus EspNativeIndexedBmp_blit(const EspNativeIndexedBmp* bmp,
    uint16_t* dst, uint16_t fw, uint16_t fh, uint16_t sx, uint16_t sy,
    uint16_t w, uint16_t h, int16_t x, int16_t y, uint8_t tr,
    EspNativeIndexedBmpStats* stats) {
    assert(pack && bmp && dst==fb && fw==160 && fh==120 && sx<144 && sy<72 &&
           w==9 && h==12 && x>=1 && y==5 && tr==1 && stats);
    ++glyphs; dst[y*160+x]=0xabcd;
    return failGlyph==glyphs ? ESP_NATIVE_INDEXED_BMP_READ_FAILED : ESP_NATIVE_INDEXED_BMP_OK;
}
int EspNativeGameplayActionEngine_isResidentForCurrentMap(void) { return resident; }
static EspNativeGameplayFacingLabelView facing;
'''
tests = r'''
static void fixture(void) {
    assert(!pack);
    fb=screen; failOpen=failRead=failTile=failGlyph=failNotches=0;
    resident=1; tiles=glyphs=0; hudCandidateBusyMock=0;
    EspNativeGameplayStatusMessage_reset();
    owner.state.active=1; owner.state.text.index=7;
    owner.state.text.sourceOffset=42; owner.state.text.length=4; owner.dirty=1;
    memset(&facing,0,sizeof(facing)); facing.dirty=1; facing.displayable=1;
    strcpy(facing.name,"Archvile");
    memset(&actionState,0,sizeof(actionState)); memset(&directionCue,0,sizeof(directionCue));
    actionState.framebufferFresh=1; actionState.ready=1;
}

static void statusCases(void) {
    EspNativeGameplayStatusPaintCandidate c;
    fixture();
    hudCandidateBusyMock=1;
    assert(!EspNativeGameplayStatusMessage_paintIfDirty());
    assert(!EspNativeGameplayStatusMessage_repaintCurrent());
    assert(tiles==0 && glyphs==0 && owner.dirty==1);
    hudCandidateBusyMock=0;
    assert(EspNativeGameplayStatusMessage_paintIfDirty());
    assert(tiles==1 && owner.dirty==0);
    assert(EspNativeGameplayStatusMessage_repaintCurrent());
    assert(tiles==2 && owner.dirty==0);
    hudCandidateBusyMock=1;
    assert(!EspNativeGameplayStatusMessage_paintIfDirty());
    assert(tiles==2 && owner.dirty==0);
    hudCandidateBusyMock=0;
    for (unsigned r=0;r<4;++r) for (int selected=0;selected<2;++selected) {
        fixture();
        assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
        assert(EspNativeGameplayStatusMessage_paintCandidate(&c));
        assert(glyphs==4 && !pack && owner.dirty);
        assert(EspNativeGameplayStatusMessage_commitPaintCandidate(&c,r,selected)==(r==2));
        assert(owner.dirty==!(r==2 && selected));
        assert(!EspNativeGameplayStatusMessage_canCommitPaintCandidate(&c));
    }
    fixture();
    assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    assert(!EspNativeGameplayStatusMessage_commitPaintCandidate(&c,2,1) && owner.dirty);
    for(int failure=0;failure<5;++failure) {
        fixture();
        assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
        assert(EspNativeGameplayStatusMessage_paintCandidate(&c));
        if(failure==0) failOpen=1;
        if(failure==1) failRead=1;
        if(failure==2) failTile=1;
        if(failure==3) failGlyph=glyphs+2;
        if(failure==4) failNotches=1;
        assert(!EspNativeGameplayStatusMessage_paintCandidate(&c));
        assert(!pack && owner.dirty);
        assert(!EspNativeGameplayStatusMessage_commitPaintCandidate(&c,2,1) && owner.dirty);
    }
    fixture();
    assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    assert(EspNativeGameplayStatusMessage_paintCandidate(&c));
    owner.state.text.index++;
    assert(!EspNativeGameplayStatusMessage_commitPaintCandidate(&c,2,1) && owner.dirty);
    fixture();
    assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    owner.state.reserved=1;
    assert(EspNativeGameplayStatusMessage_canCommitPaintCandidate(&c));
    EspNativeGameplayStatusMessage_abortPaintCandidate(&c);
    assert(!EspNativeGameplayStatusMessage_commitPaintCandidate(&c,2,1) && owner.dirty);
    fixture();
    assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    owner.ready=0;
    assert(!EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    owner.ready=1;
    assert(!EspNativeGameplayStatusMessage_canCommitPaintCandidate(&c));
    fixture();
    pack=1;
    assert(EspNativeGameplayStatusMessage_preparePaintCandidate(&c));
    assert(!EspNativeGameplayStatusMessage_paintCandidate(&c) && pack);
    EspAssetPack_close();
    assert(!EspNativeGameplayStatusMessage_commitPaintCandidate(&c,2,1));
}

static void actionCases(void) {
    EspNativeGameplayActionPaintCandidate c;
    for(int source=1;source<=4;++source) for(unsigned r=0;r<4;++r) {
        fixture();
        if(source==1) {
            actionState.feedbackPending=1; actionState.feedbackKind=ACTION_FEEDBACK_PICKUP;
            strcpy(actionState.feedbackText,"Got A");
            actionState.feedbackFollowupCount=2; actionState.feedbackFollowupHead=1;
            actionState.feedbackFollowupKind=ACTION_FEEDBACK_PICKUP;
            strcpy(actionState.feedbackFollowupText[1],"Got B");
        }
        if(source==2) {
            actionState.feedbackVisible=1; actionState.feedbackVisibleKind=ACTION_FEEDBACK_NOTHING;
            actionState.feedbackShownAtMs=123;
        }
        if(source==4) owner.state.active=0;
        ActionEngineState before=actionState, expected=actionState;
        assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
        assert(c.source==source);
        assert(!EspNativeGameplayActionEngine_canCommitPaintCandidate(&c));
        assert(EspNativeGameplayActionEngine_paintCandidate(&c));
        assert(tiles==1 && glyphs>0 && !pack && owner.dirty && facing.dirty);
        assert(!memcmp(&before,&actionState,sizeof(before)));
        assert(EspNativeGameplayActionEngine_canCommitPaintCandidate(&c));
        assert(EspNativeGameplayActionEngine_commitPaintCandidate(&c,r,0xffffffffU)==(r==2));
        assert(!EspNativeGameplayActionEngine_canCommitPaintCandidate(&c));
        if(r==2) {
            expected.framebufferFresh=0;
            if(source==1) {
                expected.feedbackPending=0; expected.feedbackKind=0;
                expected.feedbackVisible=1; expected.feedbackVisibleKind=ACTION_FEEDBACK_PICKUP;
                expected.feedbackShownAtMs=0xffffffffU;
            }
        }
        assert(!memcmp(&expected,&actionState,sizeof(expected)));
        assert(owner.dirty==!(r==2 && source==3));
        assert(facing.dirty==!(r==2 && source==4));
    }
    fixture();
    actionState.feedbackPending=1; actionState.feedbackKind=ACTION_FEEDBACK_NOTHING;
    actionState.feedbackVisible=1; actionState.feedbackVisibleKind=ACTION_FEEDBACK_PASS_TURN;
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c) && c.source==1);
    assert(EspNativeGameplayActionEngine_paintCandidate(&c));
    failNotches=1;
    assert(!EspNativeGameplayActionEngine_paintCandidate(&c));
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88));
    assert(actionState.feedbackPending && actionState.framebufferFresh &&
           actionState.feedbackShownAtMs==0 && owner.dirty && facing.dirty);
    fixture();
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88));
    fixture();
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
    assert(EspNativeGameplayActionEngine_paintCandidate(&c));
    actionState.feedbackFollowupHead++;
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88));
    assert(owner.dirty && actionState.framebufferFresh);
    fixture();
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
    assert(EspNativeGameplayActionEngine_paintCandidate(&c));
    fb=other;
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88));
    assert(owner.dirty);
    fixture();
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
    assert(EspNativeGameplayActionEngine_paintCandidate(&c));
    facing.name[0]='X';
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88) && owner.dirty);
    fixture();
    assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
    assert(EspNativeGameplayActionEngine_paintCandidate(&c));
    EspNativeGameplayActionEngine_abortPaintCandidate(&c);
    assert(!EspNativeGameplayActionEngine_commitPaintCandidate(&c,2,88) && owner.dirty);
    for(int gate=0;gate<7;++gate) {
        fixture();
        assert(EspNativeGameplayActionEngine_preparePaintCandidate(&c));
        if(gate==0) actionState.viewportFlashPending=1;
        if(gate==1) actionState.viewportFlashVisible=1;
        if(gate==2) actionState.viewportFlashSnapshotValid=1;
        if(gate==3) directionCue.stageNonlethalBorder=1;
        if(gate==4) directionCue.pendingValid=1;
        if(gate==5) resident=0;
        if(gate==6) pack=1;
        assert(!EspNativeGameplayActionEngine_preparePaintCandidate(&c) && !c.ready);
        assert(tiles==0 && actionState.framebufferFresh && owner.dirty && facing.dirty);
        if(pack) EspAssetPack_close();
    }
    fixture();
    assert(paintFeedback(ACTION_FEEDBACK_NONE) && !owner.dirty && facing.dirty);
    owner.state.active=0;
    assert(paintFeedback(ACTION_FEEDBACK_NONE) && !facing.dirty);
}
int main(void) { statusCases(); actionCases(); return 0; }
'''

facing_leaf = facing[facing.index("const EspNativeGameplayFacingLabelView* EspNativeGameplayFacingLabel_view("):
                     facing.index("/* Candidate derivation")]
def run(name, s, a, good):
    with tempfile.TemporaryDirectory(prefix="topbar-") as tmp:
        p = Path(tmp)
        f = p / "test.c"
        f.write_text(s + "\n" + prefix + leaves + facing_leaf + action_leaf(a) + tests)
        subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                        "-ffunction-sections","-fdata-sections",
                        "-I"+str(root/"test/host_include"), "-I"+str(root/"include"),
                        "-I"+str(root/"src"), "-I"+str(root.parent/"src"),
                        str(f),str(root/"src/esp_map_status_message.c"),
                        "-Wl,--gc-sections","-o",str(p/"test")],check=True)
        result = subprocess.run([str(p/"test")],cwd=p,capture_output=True)
        assert (result.returncode==0)==good, (name,result.stderr.decode())
run("real", status, action, True)
mutants = [
    ("status direct repaint interleave", "s",
     "int EspNativeGameplayStatusMessage_repaintCurrent(void) {\n    if (EspNativeGameplayProjectionOverlay_candidateActive()) return 0;",
     "int EspNativeGameplayStatusMessage_repaintCurrent(void) {\n    if (0) return 0;"),
    ("status legacy interleave", "s",
     "if (EspNativeGameplayProjectionOverlay_candidateActive()) return 0;\n    if (!owner.ready) return 0;",
     "if (0) return 0;\n    if (!owner.ready) return 0;"),
    ("status receipt", "s", "receipt == ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED", "((void)receipt, 1)"),
    ("status paint witness", "s", "(!statusPainted || candidate->painted == 1U)", "1"),
    ("status priority", "s", "if (ok && statusPainted)", "if (ok)"),
    ("status stale", "s", "sameState(&candidate->baseline, &owner.state)", "1"),
    ("action receipt", "a", "int ok = receipt == ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED &&", "int ok ="),
    ("action paint witness", "a", "actionPaintMatches(candidate) && candidate->painted == 1U &&", "actionPaintMatches(candidate) &&"),
    ("action stale", "a", "candidate->actionFNV == actionPaintFingerprint() &&", "1 &&"),
    ("action flash gate", "a", "\n        !actionState.viewportFlashPending && !actionState.viewportFlashVisible &&", "\n        !actionState.viewportFlashVisible &&"),
    ("action facing premature", "a", "paintFeedbackImpl(candidate->kind, 0)", "paintFeedbackImpl(candidate->kind, 1)"),
]
for name, which, old, new in mutants:
    src=status if which=="s" else action
    assert src.count(old)==1, name
    changed=src.replace(old,new)
    run(name,changed if which=="s" else status,changed if which=="a" else action,False)
print("C5c2b actual StatusMessage / fresh ActionFeedback + FacingLabel top-bar PASS; eleven compiled mutants rejected")
