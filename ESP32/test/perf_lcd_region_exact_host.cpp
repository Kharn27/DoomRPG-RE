#include "esp_lcd_region_exact.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace LcdRegionExact;
static uint16_t fb[Width*Height], panel[Width*Height];
static void poolTest() {
    namespace P=LcdRegionPool;
    P::Cache c={};
    auto frame=[&](bool force) {
        const auto p=c.plan(fb,force);
        unsigned rows=0,windows=0;
        for(unsigned y=0;y<Height;) {
            if(P::omitted(p.skip,y)) { ++y; continue; }
            ++windows;
            const auto end=P::runEnd(p.skip,y);
            for(;y<end;++y) {
                std::memcpy(panel+y*Width,fb+y*Width,Width*sizeof(uint16_t)); ++rows;
            }
        }
        assert(windows==p.windows && windows<=4 && rows*RowBytes==p.bytes);
        assert(std::memcmp(panel,fb,sizeof(fb))==0);
        c.commit(fb,p,force);
        assert(P::count(c.valid)==P::count(c.used) && P::count(c.valid)<=P::Slots);
        uint32_t seen=0;
        for(unsigned i=0;i<P::Candidates;++i) {
            if(!(c.valid&(P::Mask(1)<<i))) { assert(c.slot[i]==0); continue; }
            assert(c.slot[i]>0 && c.slot[i]<=P::Slots);
            const uint32_t b=1u<<(c.slot[i]-1);
            assert(!(seen&b)); seen|=b;
            assert(c.row[c.slot[i]-1].equal(fb+P::physicalY(i)*Width));
        }
        assert(seen==c.used);
        return p;
    };
    for(unsigned y=0;y<Height;++y)
        for(unsigned x=0;x<Width;++x) fb[y*Width+x]=uint16_t(y>=Top ? x : y);
    auto p=frame(false); assert(!p.skip && c.valid==P::UpperMask);
    p=frame(false); assert(p.skip==P::UpperMask && p.windows==1);
    // Leading HUD rows all omitted: first window starts at y20, never y0.
    assert(P::omitted(p.skip,0) && !P::omitted(p.skip,20));
    // Lamp physically changes its viewport patch, always sent on the next frame.
    for(unsigned y=81;y<87;++y)
        for(unsigned x=22;x<28;++x) panel[y*Width+x]=0xbeef;
    p=frame(false); assert(p.skip==P::UpperMask);
    // Unknown bottom row becomes representable; no speculative omission,
    // retry on periodic full only, then exact retention.
    for(unsigned x=0;x<Width;++x) fb[Top*Width+x]=0xabcd;
    p=frame(false); assert(!(c.valid&1) && !(p.skip&1));
    // Pool is full of upper rows: no eviction. Free one slot by overflow.
    for(unsigned x=0;x<Width;++x) fb[x]=uint16_t(x);
    p=frame(false); assert(P::count(c.used)==19);
    p=frame(true); assert(!p.skip && (c.valid&1));
    p=frame(false); assert(p.skip==((P::UpperMask&~(P::Mask(1)<<20))|1u));
    fb[Top*Width+159]^=1;
    p=frame(false); assert(!(p.skip&1));
    // An independent owner invalidates all slots.
    c.invalidate(); std::memset(panel,0xa5,sizeof(panel));
    p=frame(false); assert(!p.skip);
    // Entire bottom fits: cold fill gives it priority and remains bounded.
    for(unsigned y=Top;y<Height;++y)
        for(unsigned x=0;x<Width;++x) fb[y*Width+x]=uint16_t(y);
    c.invalidate(); p=frame(false); assert(c.valid==P::BottomMask);
    p=frame(false); assert(p.skip==P::BottomMask && p.windows==1);
    // Release a resident slot on overflow; unknown cannot reuse it until retry.
    for(unsigned x=0;x<Width;++x) fb[Top*Width+x]=uint16_t(x);
    p=frame(false); assert(!(c.valid&1) && P::count(c.used)==19);
    p=frame(true); assert(P::count(c.used)==20 && (c.valid&P::UpperMask));
    // Varied physical changes with invalidations and periodic full refresh.
    uint32_t seed=0xabcdef01;
    for(unsigned i=0;i<256;++i) {
        seed=seed*1664525u+1013904223u;
        const unsigned y=P::physicalY(i%P::Candidates);
        for(unsigned x=0;x<Width;++x)
            fb[y*Width+x]=uint16_t((i%3==0)?x:((x+seed)%13));
        if(i%37==0) { c.invalidate(); std::memset(panel,0x55,sizeof(panel)); }
        frame(i%16==0); frame(false);
    }
    std::printf("LCDREG5 pool host PASS cache=%zu\n",sizeof(c));
}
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
    poolTest();
}
