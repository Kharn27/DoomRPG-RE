#include "esp_lcd_region_audit.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace LcdRegionAudit;
static uint16_t fb[Width*Height];
int main() {
    Observer a={};
    auto frame=[&](bool busy) {
        const auto s=a.observe(fb,busy); a.finish(s); return s;
    };
    auto s=frame(false);
    assert(s.unknown[0]==20 && s.unknown[1]==80 && s.unknown[2]==20 && s.runs==1);
    s=frame(false); assert(s.runs==0 && s.bandRuns==0 && a.rowSaved==FrameBytes);
    fb[20*Width]=1; fb[99*Width+159]=2;
    s=frame(true); assert(s.dirty[1]==2 && s.runs==2 && s.bandRuns==1);
    assert(a.busySaved==118*RowBytes && a.bandSaved==FrameBytes+40*RowBytes);
    a.invalidate(Lamp,2,6,288); s=frame(false);
    assert(s.unknown[0]==6 && s.dirty[0]==6 && s.runs==1 && a.lampBytes==288);
    a.invalidate(Region,19,3,240); s=frame(false);
    assert(s.unknown[0]==1 && s.unknown[1]==2 && s.bandRuns==1 && s.runs==1);
    assert(a.regionBytes==240 && a.regionWindows==1);
    fb[0]=42; fb[119*Width]=42; s=frame(false);
    assert(s.dirty[0]==1 && s.dirty[2]==1 && s.runs==2 && s.bandRuns==2);
    for(Cause c: {Display,Uac,EndMission,Modal,Debug}) {
        a.invalidate(c); s=frame(false);
        assert(s.unknown[0]==20 && s.unknown[1]==80 && s.unknown[2]==20 && s.runs==1);
    }
    a.invalidate(Region,119,2); s=frame(false);
    assert(s.unknown[1]==80);
    fb[10]=77; fb[10]=42; s=frame(false);
    assert(fb[10]==42 && s.dirty[0]==1);
    while(a.frames<Cap) frame(false);
    const auto n=a.invalidations[Modal]; a.invalidate(Modal); a.finish(s);
    assert(a.frames==Cap && a.invalidations[Modal]==n);
    std::printf("LCDREG1 host PASS state=%zu\n",sizeof(a));
}
