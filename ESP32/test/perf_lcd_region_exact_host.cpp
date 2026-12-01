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
    // Rich local palettes, union >16, but exact mixed blocks fit 112B.
    c.invalidate();
    for(unsigned y=Top;y<Height;++y)
        for(unsigned x=0;x<Width;++x)
            fb[y*Width+x]=uint16_t(x<40 ? 0x1000+x%24 : 0x2000+(x/40));
    p=frame(false); assert(!p.skip && c.valid==All && c.blocks==All);
    p=frame(false); assert(p.skip==All);
    fb[Top*Width+39]^=0x8000;
    p=frame(false); assert(count(p.skip)==19 && c.blocks==All);
    // Raw 40-pixel block and three solid blocks fit; exact high/low bytes.
    for(unsigned y=Top;y<Height;++y)
        for(unsigned x=0;x<Width;++x)
            fb[y*Width+x]=uint16_t(x<40 ? 0x3210+x*257 : 0x00ff);
    p=frame(false); assert(c.valid==All && c.blocks==All);
    p=frame(false); assert(p.skip==All);
    fb[(Top+19)*Width+39]^=1;
    p=frame(false); assert(count(p.skip)==19);
    // Switch encoding modes and invalidate without retaining physical pixels.
    for(unsigned x=0;x<Width;++x) fb[Top*Width+x]=0x1234;
    p=frame(false); assert((c.valid&1) && !(c.blocks&1));
    c.invalidate(); assert(!c.valid && !c.blocks);
    std::memset(panel,0x55,sizeof(panel)); p=frame(false); assert(!p.skip);
    // Deterministic varied local palettes, high entropy, repeated frames,
    // boundary mutations and forced full refreshes vs independent panel.
    uint32_t seed=0x12345678;
    for(unsigned iteration=0;iteration<256;++iteration) {
        unsigned y=Top+iteration%Rows;
        for(unsigned x=0;x<Width;++x) {
            seed=seed*1664525u+1013904223u;
            unsigned n=1u+((iteration+x/40)%40);
            fb[y*Width+x]=uint16_t((x/40)*0x1000+(seed>>16)%n*257u);
        }
        frame(iteration%16==0); frame(false);
        assert((c.blocks&~c.valid)==0);
    }
    std::printf("LCDREG3 exact host PASS cache=%zu\n",sizeof(c));
}
