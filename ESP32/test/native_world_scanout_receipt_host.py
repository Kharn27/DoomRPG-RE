#!/usr/bin/env python3
"""C5b actual platform presenter with controlled transport/owner leaves.

The production driver is deliberately not emulated as fallible/acknowledged:
a completed void transfer is distinct from verified GRAM/optical publication.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"


def body(path, signature):
    source = (SRC / path).read_text()
    assert source.count(signature) == 1, (path, signature)
    start = source.index(signature)
    opening = source.index("{", start)
    depth = 1
    end = opening + 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return source[start:end]


PRESENTER = "\n\n".join(body("platform_video.cpp", sig) for sig in (
    "static bool worldCandidateReady()",
    "static bool presentImpl(Esp32PlatformVideoWorldReceipt* receipt)",
    "bool PlatformVideo_present()",
    "Esp32PlatformVideoWorldReceipt PlatformVideo_presentWorldCandidateBase()",
))
BRIDGE = body("platform_video_c_bridge.cpp",
              'extern "C" Esp32PlatformVideoWorldReceipt Esp32PlatformVideo_presentWorldCandidateBase(void)')
UAC = body("esp_uac_menu_preview.cpp", 'extern "C" int EspUacMenuPreview_canPresentWorld(void)')

PRE = r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"
#include "esp_lcd_region_exact.h"
#define ESP_ARSENAL_NATIVE 1
#define ARDUINO 1
#define DOOMRPG_ESP32 1
#define DOOMRPG_PERF_LCD_REGION_P1 0
#define DOOMRPG_LOG_LEVEL 0
#define DOOMRPG_LOG_TRACE 3
#define DRPG_LOGT(...) ((void)0)

static uint16_t pixels[160*120];
static uint16_t* framebuffer = pixels;
static bool world=true, controls=false, stats=false, arsenal=false, hub=false;
static bool defaultPending=false, optionsPending=false;
static int rootRevealRequested=0;
static constexpr int kClassic=0;
static int mode=kClassic;
static int menuEntries=0, menuDraws=0, lampChanges=0, lampServices=0;
static int fullAudit=0, fullCommit=0, cacheInvalidations=0;
static bool loseWorldOnClose=false;
static bool menuDrawOk=true;
static unsigned sentRows=0, starts=0, closes=0, windows=0;
static unsigned nextY=0, windowEnd=0;
static bool writing=false;
struct TFT_eSPI {
    int w=320,h=240;
    bool swap=true;
    int width() const { return w; }
    int height() const { return h; }
    bool getSwapBytes() const { return swap; }
    void startWrite() {
        assert(!writing); writing=true; ++starts;
        sentRows=0; nextY=windowEnd=0;
    }
    void setAddrWindow(int x,int y,int ww,int hh) {
        assert(writing && nextY==windowEnd && x==0 && ww==320);
        assert(y>=0 && hh>0 && y+hh<=240 && (unsigned)y>=nextY);
        nextY=(unsigned)y; windowEnd=(unsigned)(y+hh); ++windows;
    }
    void pushPixels(const uint16_t* row,unsigned n) {
        assert(writing && n==320 && nextY<windowEnd);
        for(unsigned x=0;x<n;++x)
            assert(row[x]==pixels[(nextY/2)*160+x/2]);
        ++nextY; ++sentRows;
    }
    void endWrite() {
        assert(writing && nextY==windowEnd);
        writing=false; ++closes;
        if(loseWorldOnClose) world=false;
    }
};
static TFT_eSPI lcd;
static TFT_eSPI* platformDisplay=&lcd;
static bool lampWorldFrame=false, backlightReady=true;
static int lampState=0;
constexpr int kLampLeft=152,kLampTop=2,kLampSize=6;
static uint16_t lampUnderlay[kLampSize*kLampSize];
static void EspTurnLamp_replaced(int*) { ++lampChanges; }
static void PlatformVideo_serviceTurnLamp() { ++lampServices; }
static bool EspArsenalUi_active() { return arsenal; }
static bool EspHubHd_active() { return hub; }
static int EspNativeResidentGameplay_turnLampWorld() { return world; }
static int EspNativeGameplayControls_isActive() { return controls; }
static int EspNativeGameplayTransitionHandoff_isStatsPresented() { return stats; }
static int EspUacMenuPreview_mode() { return mode; }
static int EspUacMenuPreview_enterDefault() {
    ++menuEntries;
    if(defaultPending) {defaultPending=false;mode=1;}
    return mode;
}
static int EspUacMenuPreview_enterOptions() {
    ++menuEntries;
    if(optionsPending) {optionsPending=false;mode=1;}
    return mode;
}
static int EspUacMenuPreview_needsRootReveal() {
    const int old=rootRevealRequested;rootRevealRequested=0;return old;
}
static bool EspUacMenuPreview_draw(TFT_eSPI*,const uint16_t*,uint16_t) {
    ++menuDraws;return menuDrawOk;
}
static void EspUacMenuPreview_reset() {mode=0;}
struct RootRevealGuard { explicit RootRevealGuard(bool) {} };
enum { ESP_REDRAW_FULL, ESP_REDRAW_FULL_COMMIT };
static void EspRedrawAudit_event(int kind) {
    if(kind==ESP_REDRAW_FULL) ++fullAudit; else ++fullCommit;
}
static uint32_t micros() {static uint32_t t=0;return ++t;}
struct P7LcdSample { uint32_t last; };
enum class P7LcdStage { Setup,Expand,Push,Close };
static bool EspPerfDualcore_lcdBegin(P7LcdSample&) {return false;}
static void p7LcdMark(P7LcdSample&,P7LcdStage,uint32_t) {}
static void EspPerfDualcore_lcdEnd(P7LcdSample&) {}
#if LCDREG2_ACTIVE
static LcdRegionPool::Cache regionExact={};
static LcdRegionPool::Stats region2={};
static void region2Invalidate() {regionExact.invalidate();++cacheInvalidations;}
static void region2Report() {}
#endif
'''

MAIN = r'''
static void reset() {
    framebuffer=pixels;platformDisplay=&lcd;lcd=TFT_eSPI{};
    world=true;controls=stats=arsenal=hub=false;
    mode=kClassic;defaultPending=optionsPending=false;rootRevealRequested=0;
    menuEntries=menuDraws=lampChanges=lampServices=fullAudit=fullCommit=0;
    cacheInvalidations=0;loseWorldOnClose=false;menuDrawOk=true;
    sentRows=starts=closes=windows=nextY=windowEnd=0;writing=false;
    lampWorldFrame=false;
#if LCDREG2_ACTIVE
    regionExact.invalidate();region2=LcdRegionPool::Stats{};
#endif
    for(unsigned y=0;y<120;++y)
        for(unsigned x=0;x<160;++x) pixels[y*160+x]=uint16_t(y*17+x%4);
}
static void refused() {
    assert(Esp32PlatformVideo_presentWorldCandidateBase()==ESP_WORLD_SCANOUT_NOT_ATTEMPTED);
    assert(starts==0 && closes==0 && windows==0 && menuEntries==0 && menuDraws==0);
    assert(lampChanges==0 && lampServices==0 && fullAudit==0 && fullCommit==0);
}
int main() {
    // Historical bool successes must remain non-receipts.
    reset();arsenal=true;assert(PlatformVideo_present() && starts==0);
    reset();hub=true;assert(PlatformVideo_present() && starts==0);
    reset();mode=1;assert(PlatformVideo_present() && starts==0 && menuDraws==1);
    reset();mode=1;menuDrawOk=false;
    assert(PlatformVideo_present() && starts==1 && closes==1 && sentRows==240);
    reset();platformDisplay=nullptr;assert(!PlatformVideo_present());
    for(unsigned i=0;i<12;++i) {
        reset();
        switch(i) {
        case 0: platformDisplay=nullptr;break;
        case 1: framebuffer=nullptr;break;
        case 2: lcd.w=319;break;
        case 3: lcd.h=239;break;
        case 4: lcd.swap=false;break;
        case 5: world=false;break;
        case 6: controls=true;break;
        case 7: stats=true;break;
        case 8: arsenal=true;break;
        case 9: hub=true;break;
        case 10: mode=1;break;
        case 11: defaultPending=true;break;
        }
        refused();
        if(i==11) assert(defaultPending);
    }
    reset();optionsPending=true;refused();assert(optionsPending);
    reset();rootRevealRequested=2;refused();assert(rootRevealRequested==2);
    reset();
    assert(Esp32PlatformVideo_presentWorldCandidateBase()==ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED);
    assert(starts==1 && closes==1 && windows==1 && sentRows==240 && fullCommit==1);
    assert(lampWorldFrame && lampServices==1 && !writing);
    assert(lampUnderlay[0]==pixels[kLampTop*160+kLampLeft]);
    // The same old owner and transport, even with a warm exact region cache.
    assert(PlatformVideo_present());
#if LCDREG2_ACTIVE
    assert(sentRows<240 && regionExact.valid!=0);
#else
    assert(sentRows==240);
#endif
    assert(Esp32PlatformVideo_presentWorldCandidateBase()==ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED);
    assert(sentRows==240 && starts==3 && closes==3 && fullCommit==3);
    loseWorldOnClose=true;
    assert(Esp32PlatformVideo_presentWorldCandidateBase()==ESP_WORLD_SCANOUT_INDETERMINATE);
    assert(starts==4 && closes==4 && sentRows==240 && fullCommit==4 && !writing);
#if LCDREG2_ACTIVE
    assert(regionExact.valid==0 && cacheInvalidations>0);
#endif
    printf("C5B WORLD scanout PASS cache=%d refused=14 legacy=5 full=2 uncertain=1 rows=240 optical=UNVERIFIED\n",LCDREG2_ACTIVE);
}
'''

MUTANTS = (
    ("admission", "if (!worldCandidateReady()) return false;",
     "if (false) return false;"),
    ("uac", "EspUacMenuPreview_canPresentWorld();", "true;"),
    ("touch", "!EspNativeGameplayControls_isActive() &&", "true &&"),
    ("stats", "!EspNativeGameplayTransitionHandoff_isStatsPresented() &&", "true &&"),
    ("cache", "(receipt != nullptr || region2.forceFull())", "region2.forceFull()"),
    ("rows", "if (receipt) ++candidateRows;", "if (receipt) candidateRows += 0;"),
    ("late", "if (!worldCandidateReady()) {\n#if LCDREG2_ACTIVE",
     "if (false) {\n#if LCDREG2_ACTIVE"),
)


def run():
    assert PRESENTER.count("if (receipt) candidateRows += 1U;")==1, "HD row witness missing"
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        for cache in (0, 1):
            def compile_run(presenter, name, good):
                cpp = tmp / (name + ".cpp")
                exe = tmp / name
                cpp.write_text(PRE + "\n" + UAC + "\n" + presenter + "\n" + BRIDGE + "\n" + MAIN)
                subprocess.run(["c++", "-std=c++11", "-O2", "-Wall", "-Wextra",
                                "-Werror", "-Wno-unused-function",
                                "-I" + str(ROOT / "include"),
                                "-DLCDREG2_ACTIVE=" + str(cache),
                                str(cpp), "-o", str(exe)], check=True)
                result = subprocess.run([str(exe)], cwd=tmp, capture_output=True, text=True)
                if good:
                    assert result.returncode == 0, result.stderr
                    print(result.stdout.strip())
                else:
                    assert result.returncode != 0, "accepted mutant " + name
            compile_run(PRESENTER, "real" + str(cache), True)
            if cache:
                for name, old, new in MUTANTS:
                    assert PRESENTER.count(old) == 1, name
                    compile_run(PRESENTER.replace(old, new), name, False)
    print("C5B WORLD receipt PASS: actual presenter + C bridge + UAC admission, 7 compiled mutants rejected")


if __name__ == "__main__":
    run()
