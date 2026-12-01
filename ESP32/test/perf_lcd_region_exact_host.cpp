#include "esp_lcd_region_exact.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace LcdRegionExact;
static uint16_t fb[Width*Height], panel[Width*Height];
int main() {
    Cache c={};
    auto frame=[&](bool force) {
        const auto p=c.plan(fb,force);
        unsigned rows=0,windows=0;
        for(unsigned y=0;y<Height;) {
            if(omitted(p.skip,y)) { ++y; continue; }
            ++windows;
            const auto end=runEnd(p.skip,y);
            for(;y<end;++y) {
                std::memcpy(panel+y*Width,fb+y*Width,Width*sizeof(uint16_t));
                ++rows;
            }
        }
        assert(windows==p.windows && windows<=4 && rows*RowBytes==p.bytes);
        assert(std::memcmp(panel,fb,sizeof(fb))==0);
        c.commit(fb,p);
        return p;
    };
    for(unsigned y=0;y<Height;++y)
        for(unsigned x=0;x<Width;++x) fb[y*Width+x]=uint16_t((x+y)%16*0x1111);
    auto p=frame(false); assert(!p.skip && c.valid==All);
    p=frame(false); assert(p.skip==All && p.windows==1 && p.bytes==128000);
    fb[Top*Width]=0xffff; // remains representable
    fb[(Top+10)*Width]=0x1234; // 17th color
    p=frame(false); assert(count(p.skip)==18 && !(c.valid&(1u<<10)));
    p=frame(false); assert(count(p.skip)==19 && p.windows==2);
    // More than four windows: full fallback.
    for(unsigned i=1;i<Rows;i+=2) fb[(Top+i)*Width]^=0x4567;
    p=frame(false); assert(!p.skip && p.windows==1);
    // Physical external owner can overwrite the entire screen.
    c.invalidate(); std::memset(panel,0xa5,sizeof(panel));
    p=frame(false); assert(!p.skip && p.bytes==FrameBytes);
    p=frame(true); assert(!p.skip);
    // Palette overflow is never truncated or compared as a valid row.
    for(unsigned i=0;i<Rows;++i)
        for(unsigned x=0;x<Width;++x) fb[(Top+i)*Width+x]=uint16_t(x);
    p=frame(false); assert(c.valid==0 && p.skip==0);
    p=frame(false); assert(p.skip==0 && p.bytes==FrameBytes);
    // Exact 16-bit distinction, and repeated source mutation without publish.
    for(unsigned i=0;i<Rows;++i)
        for(unsigned x=0;x<Width;++x) fb[(Top+i)*Width+x]=0xabcd;
    frame(false);
    fb[Top*Width+5]=0xabce; fb[Top*Width+5]=0xabcd;
    p=frame(false); assert(p.skip==All);
    fb[(Top+19)*Width+159]=0xabce;
    p=frame(false); assert(count(p.skip)==19 && p.windows==2);
    std::printf("LCDREG2 exact host PASS cache=%zu\n",sizeof(c));
}
