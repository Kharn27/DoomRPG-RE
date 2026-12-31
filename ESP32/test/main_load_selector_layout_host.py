#!/usr/bin/env python3
"""Compile and execute real standalone MENU_MAIN LOAD selector C++ with host stubs.

Test the exact painted rectangles and input dispatch after compacting the
heading, lifting all five slots and granting BACK a full 22-pixel chassis.
The classic HUB fallback keeps its baseline geometry; P2 shares graphical navigation.
"""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / "ESP32/src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")
renderer = (root / "ESP32/src/esp_load_save_ui.cpp").read_text(encoding="utf-8")


def extract_function(marker: str, content: str = source) -> str:
    start = content.index(marker)
    first = content.index("{", start)
    depth = 0
    for pos in range(first, len(content)):
        if content[pos] == "{":
            depth += 1
        elif content[pos] == "}":
            depth -= 1
            if depth == 0:
                return content[start:pos + 1]
    raise AssertionError("unbalanced C++ function: " + marker)


names = (
    "kMainLoadFirstSlotTop", "kMainLoadSlotPitch",
    "kMainLoadPreviousTop", "kMainLoadPreviousBottom",
    "kMainLoadNextTop", "kMainLoadNextBottom",
    "kMainLoadBackLeft", "kMainLoadBackRight",
    "kMainLoadBackTop", "kMainLoadBackBottom",
)
constants = {}
for name in names:
    matches = re.findall(r"^constexpr int " + name + r" = (\d+);$", source, re.M)
    assert len(matches) == 1, (name, matches)
    constants[name] = int(matches[0])

assert constants == {
    "kMainLoadFirstSlotTop": 24, "kMainLoadSlotPitch": 14,
    "kMainLoadPreviousTop": 26, "kMainLoadPreviousBottom": 54,
    "kMainLoadNextTop": 61, "kMainLoadNextBottom": 90,
    "kMainLoadBackLeft": 34, "kMainLoadBackRight": 111,
    "kMainLoadBackTop": 97, "kMainLoadBackBottom": 118,
}, constants

art = extract_function("static bool paintArtSlots(void) {")
duration = extract_function("void formatSlotDuration(", renderer)
render_helpers = "\n".join(extract_function(marker, renderer) for marker in (
    "uint32_t bandsFor(", "bool sameRow(", "uint32_t selectionBands(",
    "void text(", "void paint(uint16_t*",
))
paint = extract_function("static void paintMainSlots(void) {")
begin = extract_function('extern "C" int EspNativeGameplaySave_mainSelectorBegin(void) {')
finish = extract_function('extern "C" void EspNativeGameplaySave_mainSelectorFinish(void) {')
tap = extract_function('extern "C" int EspNativeGameplaySave_mainSelectorTap(int x, int y) {')
physical = extract_function('extern "C" int EspNativeGameplaySave_mainSelectorTapPhysical(int x,int y) {')
reject = extract_function('extern "C" void EspNativeGameplaySave_mainSelectorReject(void) {')
service = extract_function('extern "C" void EspNativeGameplaySave_serviceArt(uint32_t now) {')
hubtap = extract_function('extern "C" int EspNativeGameplaySave_touchSlot(int x, int y) {')
for snippet in (
    "const int y = kMainLoadFirstSlotTop + row * kMainLoadSlotPitch;",
    "drawSlotNav(fb, kMainLoadPreviousTop, kMainLoadPreviousBottom,",
    "drawSlotNav(fb, kMainLoadNextTop, kMainLoadNextBottom,",
    'DOOMRPG_LOGICAL_HEIGHT, 28, 2, 131, 18,',
    '"LOAD GAME", 0, 1)',
    'fb, text, 137, 99, EspMainMenuSkin_uiAccent());',
):
    assert snippet in paint, snippet

# The classic HUB fallback is deliberately NOT retimed or shifted.
hub_start = source.index("bool paintSaveOverlay(void) {")
hub_end = source.index("}  // namespace", hub_start)
hub = source[hub_start:hub_end]
assert "const int top = 47 + row * 14;" in hub
assert "drawSlotNav(fb, 49, 78, false, page != 0U);" in hub
assert "drawSlotNav(fb, 83, 112, true, page+1U < ESP_LOAD_SAVE_CLASSIC_PAGES);" in hub
assert 'drawCenteredWord(fb, 60, 35, label,' in hub
assert "if (slotMode != 0U)" in hub

prelude = r"""
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "esp_load_save_ui.h"
#include "esp_native_crisp_font.h"
constexpr int W=320,H=240,B=8;
constexpr uint32_t kAllBands=(1U<<(H/B))-1U;
#define DOOMRPG_LOGICAL_WIDTH 160
#define DOOMRPG_LOGICAL_HEIGHT 120
enum { ESP_MAIN_MENU_SKIN_IDLE = 0 };
constexpr uint16_t ESP_HUB_COLOR_BG = 0x0000;
constexpr uint16_t ESP_HUB_COLOR_PANEL = 0x2222;
constexpr uint16_t ESP_HUB_COLOR_PANEL_ALT = 0x3333;
constexpr uint16_t ESP_HUB_COLOR_STEEL_DARK = 0x4444;
constexpr uint16_t ESP_HUB_COLOR_GREEN = 0x5555;
constexpr uint16_t ESP_HUB_COLOR_IVORY = 0x6666;
static uint8_t slotMode = 0, slotFocus = 1, slotArmed = 0, mainSlotReady = 0;
static uint8_t activeSlot = 1;
#define selectedSaveSlot activeSlot
static char kSavePath[48],kTempPath[52],kBackupPath[52],kLogPath[52];
static bool slotSelected=false;
static bool mainArtAllowed=false,mainArtVisible=false,mainArtCanLoad=false,mainArtRejected=false;
static bool artPresentOk=false;
static EspLoadSaveReport artReport{};
static uint32_t artPulseAt=0U;
static uint32_t millis(){return 100U;}
static uint32_t micros(){return 100000U;}
enum {ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM=2};
struct EspNativeGameplayHubView {uint8_t active,page;};
static EspNativeGameplayHubView hub{};
const EspNativeGameplayHubView* EspNativeGameplayHub_view(){return &hub;}
static constexpr uint8_t kNoConfirmation=255U;
static uint8_t confirmationTarget=kNoConfirmation;
static bool paintSaveOverlay(void);
static EspLoadSaveReport lastReport{};
static unsigned artPresents=0, fullValidations=0, previewReads=0;
static bool artLease=false;
extern "C" void EspLoadSave_begin(void){artLease=true;}
extern "C" void EspLoadSave_release(void){artLease=false;}
struct NativeSaveCore {
    uint8_t targetMapId;
    struct {uint8_t level;uint32_t param1, credits;} player;
};
uint8_t previewSlotCore(uint8_t slot,NativeSaveCore* core,EspLoadSaveRow* preview) {
    ++previewReads;
    if(slot==4 || slot==7 || slot==9 || slot==11 || slot==20) {
        core->targetMapId=2;core->player.level=3;
        core->player.param1=0x140a281e;core->player.credits=1234;
        if(slot==4 || slot==7){
            preview->elapsedMs=1477000U;
            preview->elapsedStatus=slot==4?ESP_LOAD_SAVE_TIME_COMPLETE:ESP_LOAD_SAVE_TIME_PARTIAL;
        }
        return ESP_LOAD_SAVE_HEADER;
    }
    return slot==10?ESP_LOAD_SAVE_UNKNOWN:ESP_LOAD_SAVE_EMPTY;
}
const char* slotMapCaption(uint8_t, char*, size_t) { return "SECTOR 1"; }
extern "C" int EspLoadSave_present(const EspLoadSaveReport* report) {
    lastReport=*report;++artPresents;
    return artPresentOk?1:0;
}
static uint16_t frame[DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT];
static int slotY[5], slotCount = 0, navTop[2], navBottom[2], navCount = 0;
static int backTop = -1, backBottom = -1, titleTop = -1, titleBottom = -1;
static int labelY = -1, presentations = 0;

void* Esp32PlatformVideo_framebuffer() { return frame; }
size_t Esp32PlatformVideo_framebufferSizeBytes() { return sizeof(frame); }
int Esp32PlatformVideo_present() { ++presentations; return 1; }
uint16_t EspMainMenuSkin_uiAccent() { return 0xabcd; }
uint16_t EspMainMenuSkin_uiAccentDim() { return 0x1234; }
void fillRect(uint16_t*, int l, int t, int r, int b, uint16_t) {
    if (l == 0 && t == 0 && r == 159 && b == 119) {
        slotCount = 0;
        navCount = 0;
    }
    if (l == 7 && r == 113 && b == t + 12) {
        assert(slotCount < 5);
        slotY[slotCount++] = t;
    }
    assert(l >= 0 && r < 160 && t >= 0 && b < 120);
}
void drawRect(uint16_t*, int, int, int, int, uint16_t) {}
void drawCenteredWord(uint16_t*, int, int, const char*, uint16_t) {}
void drawSlotNav(uint16_t*, int t, int b, bool, bool) {
    assert(navCount < 2);
    navTop[navCount] = t;
    navBottom[navCount++] = b;
}
bool formatSlotCaption(uint8_t slot, bool, char* out, size_t capacity) {
    std::snprintf(out, capacity, "SLOT %u", unsigned(slot));
    return slot == 4 || slot == 7 || slot == 11 || slot == 20;
}
static bool onlyLast=false;
bool readableSaveExists(void) {
    ++fullValidations;
    return onlyLast?activeSlot==20:activeSlot==4 || activeSlot==7 || activeSlot==11 || activeSlot==20;
}
int EspMainMenuSkin_paintPlate(uint16_t*, int, int, int,
                               int l, int t, int r, int b, int state) {
    assert(l == 34 && r == 111 && state == ESP_MAIN_MENU_SKIN_IDLE);
    backTop = t;
    backBottom = b;
    return 1;
}
int EspMainMenuSkin_paintText(uint16_t*, int, int, int,
                              int l, int t, int r, int b,
                              const char* text, int, int) {
    if (std::strcmp(text, "LOAD GAME") == 0) {
        assert(l == 28 && r == 131);
        titleTop = t;
        titleBottom = b;
    } else if (std::strcmp(text, "BACK") == 0) {
        assert(l == 34 && r == 111 && t == backTop && b == backBottom);
    } else {
        assert(false && "unexpected title");
    }
    return 1;
}
void EspNativeGameplayHubTouchUi_drawMiniText(uint16_t*, const char* text,
                                                 int x, int y, uint16_t) {
    assert(x == 137 && text[0]>='1' && text[0]<='4' && !std::strcmp(text+1,"/4"));
    labelY = y;
}
"""

cases = r"""
static void checkPresentation() {
    // Exercise the real pixel painter and regional invalidation both ways.
    for (unsigned saving=0;saving<2;++saving) {
        EspLoadSaveReport r{};
        r.saving=saving;
        r.rows[0].slot=1;
        r.rows[0].status=ESP_LOAD_SAVE_HEADER;
        strcpy(r.rows[0].map,"ENTRANCE");
        r.rows[0].level=2;
        r.rows[0].hp=30;r.rows[0].maxHp=40;
        r.rows[0].elapsedStatus=ESP_LOAD_SAVE_TIME_COMPLETE;
        auto selected=r;selected.selected=1;
        const uint32_t dirty=selectionBands(r,selected);
        assert(dirty!=kAllBands && dirty==selectionBands(selected,r));
        assert((dirty&bandsFor(64,170))==bandsFor(64,170));
        bool detailInk=false,pageInk=false,whiteInk=false,greenInk=false;
        for(int top=0;top<H;top+=B){
            uint16_t before[W*B]{},after[W*B]{},expected[W*B]{};
            paint(before,top,r);
            paint(after,top,selected);
            text(expected,top,"ENTRANCE",55,62,188,9,12,0xffff);
            text(expected,top,"NIVEAU 2",70,78,188,8,11,0x77e0);
            for(int y=0;y<B;++y){
                for(int x=55;x<188;++x){
                    const auto pixel=before[y*W+x];
                    if(top+y>=58 && top+y<102){
                        assert(pixel==expected[y*W+x]);
                        whiteInk|=pixel==0xffff;
                        greenInk|=pixel==0x77e0;
                    }
                }
                for(int x=204;x<310;++x){
                    if(top+y>=64 && top+y<170){
                        assert(before[y*W+x]==0);
                        detailInk|=after[y*W+x]!=0;
                    }
                    if(top+y>=180 && top+y<190)pageInk|=before[y*W+x]!=0;
                }
            }
            if(!(dirty&(1U<<(top/B))))assert(!memcmp(before,after,sizeof(before)));
        }
        assert(detailInk && pageInk && whiteInk && greenInk);
    }
}
int main() {
    checkPresentation();
    static_assert(ESP_LOAD_SAVE_SLOTS==20 && ESP_LOAD_SAVE_PAGES==7 &&
                  ESP_LOAD_SAVE_CLASSIC_PAGES==4);
    // Actual path formatter: no migration, no alias, reject slots 0 and 21.
    for(unsigned slot=1;slot<=20;++slot){
        selectSaveSlot(slot);
        char expected[52];
        snprintf(expected,sizeof(expected),"/DoomRPG-ESP32-slot%02u.sav",slot);
        assert(activeSlot==slot && !strcmp(kSavePath,expected));
        snprintf(expected,sizeof(expected),"/DoomRPG-ESP32-slot%02u.sav.tmp",slot);
        assert(!strcmp(kTempPath,expected));
        snprintf(expected,sizeof(expected),"/DoomRPG-ESP32-slot%02u.sav.bak",slot);
        assert(!strcmp(kBackupPath,expected));
        snprintf(expected,sizeof(expected),"/sd/DoomRPG-ESP32-slot%02u.sav",slot);
        assert(!strcmp(kLogPath,expected));
    }
    selectSaveSlot(0);selectSaveSlot(21);
    assert(activeSlot==20 && !strcmp(kSavePath,"/DoomRPG-ESP32-slot20.sav"));
    // The global LOAD-availability scan must find a checkpoint only in slot 20.
    onlyLast=true;fullValidations=0;
    assert(EspNativeGameplaySave_hasReadableCheckpoint()==1);
    assert(activeSlot==20 && fullValidations==20);
    onlyLast=false;
    char time[24];
    EspLoadSaveRow timed{};
    formatSlotDuration(timed,time,sizeof(time));
    assert(!std::strcmp(time,"--:--:--"));
    timed.elapsedStatus=ESP_LOAD_SAVE_TIME_COMPLETE;
    formatSlotDuration(timed,time,sizeof(time));
    assert(!std::strcmp(time,"00:00:00"));
    timed.elapsedMs=1477999U;
    formatSlotDuration(timed,time,sizeof(time));
    assert(!std::strcmp(time,"00:24:37"));
    timed.elapsedStatus=ESP_LOAD_SAVE_TIME_PARTIAL;
    timed.elapsedMs=UINT32_MAX;
    formatSlotDuration(timed,time,sizeof(time));
    assert(!std::strcmp(time,"1193:02:47+"));
    for(int y=0;y<240;++y)for(int x=0;x<320;++x){
        int expected=0;
        if(x>=8 && x<193 && y>=58 && y<194 && (y-58)%46<44)
            expected=1+(y-58)/46;
        else if(y>=201 && y<229){
            if(x>=8 && x<88)expected=ESP_LOAD_SAVE_PREV;
            else if(x>=92 && x<228)expected=ESP_LOAD_SAVE_BACK;
            else if(x>=232 && x<312)expected=ESP_LOAD_SAVE_NEXT;
        }
        assert(EspLoadSave_hit(x,y)==expected);
    }
    assert(EspNativeGameplaySave_mainSelectorBegin() == 1);
    assert(slotMode == 3 && slotFocus == 1 && slotArmed == 0);
    assert(selectedSaveSlot == 1);
    assert(titleTop == 2 && titleBottom == 18);
    assert(labelY == 99 && backTop == 97 && backBottom == 118);
    assert(backBottom - backTop + 1 == 22);
    assert(slotCount == 5 && navCount == 2);
    for (int row = 0; row < 5; ++row)
        assert(slotY[row] == 24 + row * 14);
    assert(slotY[4] + 12 == 92 && slotY[4] + 12 < backTop - 1);
    assert(navTop[0] == 26 && navBottom[0] == 54);
    assert(navTop[1] == 61 && navBottom[1] == 90);
    assert(navBottom[1] < labelY);

    // Empty slot and dead zone between final slot and BACK.
    assert(EspNativeGameplaySave_mainSelectorTap(60, 24) == 0);
    assert(slotFocus == 1 && slotArmed == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 94) == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 96) == 0);
    assert(slotFocus == 1);

    // Live save: first tap arms, second confirms, no page/border collision.
    assert(EspNativeGameplaySave_mainSelectorTap(60, 66) == 0);
    assert(slotFocus == 4 && slotArmed == 4 && mainSlotReady == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 66) == 1);
    assert(mainSlotReady == 1);

    // Reopen, PAGE DOWN -> 6..10, occupied slot 7 and PAGE UP.
    assert(EspNativeGameplaySave_mainSelectorBegin() == 1);
    assert(EspNativeGameplaySave_mainSelectorTap(137, 70) == 0);
    assert(slotFocus == 6 && selectedSaveSlot == 6);
    assert(EspNativeGameplaySave_mainSelectorTap(137, 70) == 0);
    assert(slotFocus == 11);
    assert(EspNativeGameplaySave_mainSelectorTap(137,70)==0 && slotFocus==16);
    assert(EspNativeGameplaySave_mainSelectorTap(137,70)==0 && slotFocus==16);
    assert(EspNativeGameplaySave_mainSelectorTap(60,80)==0 && slotFocus==20 && slotArmed==20);
    assert(EspNativeGameplaySave_mainSelectorTap(60,80)==1 && mainSlotReady);
    assert(EspNativeGameplaySave_mainSelectorTap(137,26)==0 && slotFocus==11);
    assert(EspNativeGameplaySave_mainSelectorTap(137,26)==0 && slotFocus==6);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 38) == 0);
    assert(slotFocus == 7 && slotArmed == 7);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 38) == 1);
    assert(mainSlotReady == 1);
    assert(EspNativeGameplaySave_mainSelectorTap(137, 26) == 0);
    assert(slotFocus == 1);
    assert(EspNativeGameplaySave_mainSelectorTap(137, 60) == 0);
    assert(slotFocus == 1); // Gap between nav chevrons does nothing.

    // BACK is 22px high and only its exact x34..111/y97..118.
    assert(EspNativeGameplaySave_mainSelectorTap(60, 96) == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(120, 97) == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 97) == -1);
    assert(slotMode == 0 && mainSlotReady == 0);
    assert(EspNativeGameplaySave_mainSelectorTap(60, 97) == 0);
    assert(presentations >= 6);

    // P3: exactly three physical rows, two-pixel gutters, seven pages.
    artPresentOk=true;
    fullValidations=0;
    assert(EspNativeGameplaySave_mainSelectorBegin()==1);
    assert(mainArtVisible && lastReport.page==0 && lastReport.focus==0);
    assert(lastReport.rows[0].slot==1 && lastReport.rows[2].slot==3);
    assert(!lastReport.armed && !lastReport.selected);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,201)==0);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(193,104)==0);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,102)==0);
    assert(fullValidations==0 && slotFocus==1 && !lastReport.selected);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,58)==0);
    assert(lastReport.selected && !lastReport.armed); // explicit empty slot
    fullValidations=0;
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(232,201)==0);
    assert(slotFocus==4 && lastReport.page==1 && !lastReport.armed && !lastReport.selected);
    const unsigned beforeArmPreview=previewReads;
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,58)==0);
    assert(previewReads==beforeArmPreview); // same page, validated selection
    assert(slotFocus==4 && lastReport.selected && lastReport.armed && lastReport.bright && !mainSlotReady);
    assert(lastReport.rows[0].hp==30 && lastReport.rows[0].maxHp==40);
    assert(lastReport.rows[0].armor==10 && lastReport.rows[0].maxArmor==20);
    assert(lastReport.rows[0].credits==1234);
    assert(lastReport.rows[0].elapsedMs==1477000U &&
           lastReport.rows[0].elapsedStatus==ESP_LOAD_SAVE_TIME_COMPLETE);
    const unsigned beforePulse=artPresents;
    EspNativeGameplaySave_serviceArt(599U);
    assert(artPresents==beforePulse);
    EspNativeGameplaySave_serviceArt(600U);
    assert(artPresents==beforePulse+1 && lastReport.pulseOnly && !lastReport.bright && lastReport.armed && lastReport.selected);
    assert(lastReport.rows[0].elapsedMs==1477000U &&
           lastReport.rows[0].elapsedStatus==ESP_LOAD_SAVE_TIME_COMPLETE);
    EspNativeGameplaySave_serviceArt(1100U);
    assert(artPresents==beforePulse+2 && lastReport.bright);
    assert(fullValidations==1);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,58)==1);
    assert(fullValidations==2 && mainSlotReady==1);
    const unsigned beforeRejectPreview=previewReads;
    EspNativeGameplaySave_mainSelectorReject();
    assert(previewReads==beforeRejectPreview+3);
    assert(lastReport.rejected && lastReport.selected && !lastReport.armed && !mainSlotReady);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,58)==0);
    assert(lastReport.armed && !lastReport.rejected);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(232,201)==0);
    assert(slotFocus==7 && lastReport.page==2 && !lastReport.armed && !lastReport.selected);
    assert(lastReport.rows[0].elapsedStatus==ESP_LOAD_SAVE_TIME_PARTIAL);
    assert(lastReport.rows[2].elapsedStatus==ESP_LOAD_SAVE_TIME_UNKNOWN);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(232,201)==0);
    assert(slotFocus==10 && lastReport.page==3);
    assert(lastReport.rows[0].slot==10 && lastReport.rows[1].slot==11 && lastReport.rows[2].slot==12);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,58)==0);
    assert(lastReport.rows[0].status==ESP_LOAD_SAVE_UNKNOWN && lastReport.selected && !lastReport.armed);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,104)==0 && slotFocus==11 && lastReport.armed);
    for(unsigned page=4;page<=6;++page){
        assert(EspNativeGameplaySave_mainSelectorTapPhysical(232,201)==0);
        assert(lastReport.page==page && slotFocus==page*3+1 && !lastReport.selected);
        assert(lastReport.rows[0].slot==page*3+1 && lastReport.rows[1].slot==page*3+2);
    }
    assert(lastReport.rows[0].slot==19 && lastReport.rows[1].slot==20 && !lastReport.rows[2].slot);
    const unsigned beforeMissing=fullValidations;
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(312,201)==0);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(232,201)==0);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,150)==0);
    assert(slotFocus==19 && !lastReport.selected && fullValidations==beforeMissing);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,104)==0 && slotFocus==20 && lastReport.armed);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(8,104)==1 && mainSlotReady);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(92,201)==-1);
    assert(slotMode==0 && !mainArtVisible && !artLease);

    // Later asset failure: current slot is kept but paint/touch atomically
    // return to the proven classic five-row page and remain there.
    const unsigned beforeReopen=previewReads;
    assert(EspNativeGameplaySave_mainSelectorBegin()==1);
    assert(previewReads==beforeReopen+3);
    artPresentOk=false;
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(265,201)==0);
    assert(slotFocus==4 && !mainArtAllowed && !mainArtVisible && slotCount==5);
    unsigned attempts=artPresents;
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(274,140)==0);
    assert(slotFocus==6 && artPresents==attempts);
    assert(EspNativeGameplaySave_mainSelectorTapPhysical(120,194)==-1);
    assert(!mainArtVisible && !slotMode && !artLease);

    // Reuse actual HUB touch leaf; SYS remains sole owner of SELECT commit.
    hub={1,ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM};
    artPresentOk=true; mainArtAllowed=true;
    slotMode=1U;slotFocus=1U;slotArmed=0U;
    assert(paintArtSlots() && lastReport.saving && !lastReport.armed && !lastReport.selected);
    for(unsigned mode=1;mode<=2;++mode){
        slotMode=mode;slotFocus=1;slotArmed=0;slotSelected=false;mainArtAllowed=true;
        assert(paintArtSlots());
        for(unsigned page=1;page<=6;++page){
            assert(EspNativeGameplaySave_touchSlot(130,110)==1);
            assert(slotFocus==page*3+1 && lastReport.page==page && !lastReport.selected);
        }
        assert(lastReport.rows[0].slot==19 && lastReport.rows[1].slot==20 && !lastReport.rows[2].slot);
        assert(EspNativeGameplaySave_touchSlot(130,110)==1 && slotFocus==19);
        assert(EspNativeGameplaySave_touchSlot(20,75)==1 && slotFocus==19); // nonexistent 21
        assert(EspNativeGameplaySave_touchSlot(20,52)==2 && slotFocus==20 && slotSelected);
        slotArmed=slotFocus;
        assert(paintArtSlots() && lastReport.saving==(mode==1) && lastReport.armed && lastReport.selected);
        assert(EspNativeGameplaySave_touchSlot(20,52)==2 && slotArmed==20);
        assert(EspNativeGameplaySave_touchSlot(80,110)==1);
        assert(!slotMode && !mainArtVisible && !slotArmed && !artLease);
    }
    // HUB fallback also reaches slot 20; no next page beyond 16..20.
    slotMode=1;slotFocus=1;slotArmed=0;mainArtAllowed=false;
    for(unsigned slot=6;slot<=16;slot+=5)
        assert(EspNativeGameplaySave_touchSlot(137,100)==1 && slotFocus==slot);
    assert(EspNativeGameplaySave_touchSlot(137,100)==1 && slotFocus==16);
    assert(EspNativeGameplaySave_touchSlot(60,103)==1 && slotFocus==20 && slotArmed==20);
    assert(EspNativeGameplaySave_touchSlot(137,60)==1 && slotFocus==11);
    return 0;
}
"""

consts = "\n".join(f"constexpr int {name} = {value};"
                   for name, value in constants.items()) + "\n"
hubpaint_stub = "static bool paintSaveOverlay(void) { return slotMode ? paintArtSlots() : true; }"
select = extract_function("void selectSaveSlot(uint8_t slot) {")
scan = extract_function('extern "C" int EspNativeGameplaySave_hasReadableCheckpoint(void) {')
code = "\n".join([prelude, consts, select, scan, duration, art, hubpaint_stub, render_helpers, paint, finish, begin, tap, physical, reject, service, hubtap, cases])
with tempfile.TemporaryDirectory(prefix="doom-main-load-layout-") as temp:
    path = Path(temp)
    cpp = path / "selector.cpp"
    exe = path / "selector"
    cpp.write_text(code, encoding="utf-8")
    subprocess.run(["c++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror",
                    "-DARDUINO=1", "-DDOOMRPG_ESP32=1",
                    "-I"+str(root/"ESP32/include"),
                    str(cpp), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

print("[MAIN-LOAD-LAYOUT] PASS real C++ paint + taps: title compact, "
      "classic five rows + graphical three rows, double-tap LOAD, 20 slots, 7 HD / 4 classic pages, "
      "failed validation, pulse cadence, art-to-classic handoff, shared HUB taps")
