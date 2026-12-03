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
        assert(count(c.valid)==count(c.used) && count(c.valid)<=P::Slots);
        uint32_t seen=0;
        for(unsigned i=0;i<P::Candidates;++i) {
            if(!(c.valid&(1u<<i))) { assert(c.slot[i]==0); continue; }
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
    p=frame(false); assert(p.skip==P::UpperMask && p.windows==2);
    // Lamp physically changes rows 2..7 independently; next full-equivalent
    // presentation must restore those rows, never rely on the cached HUD.
    for(unsigned y=2;y<8;++y) panel[y*Width+5]=0xbeef;
    p=frame(false); assert(p.skip==P::UpperMask);
    // Unknown bottom row becomes representable; no speculative omission,
    // retry on periodic full only, then exact retention.
    for(unsigned x=0;x<Width;++x) fb[Top*Width+x]=0xabcd;
    p=frame(false); assert(!(c.valid&1) && !(p.skip&1));
    p=frame(true); assert(!p.skip && (c.valid&1));
    p=frame(false); assert(p.skip==(P::UpperMask|1u));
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
    p=frame(false); assert(!(c.valid&1) && count(c.used)==19);
    p=frame(true); assert(count(c.used)==20 && (c.valid&P::UpperMask));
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
    // Real P6 stats policy: roll twice, keep physical cache and refresh phase.
    // The full framebuffer oracle above also verifies lamp rows and every
    // retained row on each of these 2051 consecutive eligible presentations.
    c.invalidate();
    for(unsigned y=0;y<Height;++y)
        for(unsigned x=0;x<Width;++x) fb[y*Width+x]=uint16_t(y>=Top ? x : y);
    P::Stats stats={};
    unsigned afterCapPartial=0;
    for(unsigned i=0;i<2u*P::Cap+3u;++i) {
        assert(stats.batch==i/P::Cap && stats.frames==i%P::Cap);
        assert(stats.forceFull()==(i%16u==0));
        if(i==P::Cap+7u) {
            c.invalidate(); std::memset(panel,0xa5,sizeof(panel));
            ++stats.invalid;
        }
        // Independent physical lamp may write on every frame.
        panel[2u*Width+152u]=0xf800;
        const auto plan=frame(stats.forceFull());
        if(i>=P::Cap && plan.skip) ++afterCapPartial;
        if(i==P::Cap+1u || i==2u*P::Cap+1u)
            assert(plan.skip==P::UpperMask);
        if(i==P::Cap+7u) assert(!plan.skip);
        ++stats.frames;
        stats.bytes+=plan.bytes;
        stats.partial+=plan.skip!=0;
        stats.lastReport=stats.frames;
        const auto savedValid=c.valid, savedUsed=c.used;
        stats.finishBatch();
        assert(c.valid==savedValid && c.used==savedUsed);
        if((i+1u)%P::Cap==0u) {
            assert(!stats.frames && !stats.bytes && !stats.partial &&
                   !stats.lastReport && !stats.invalid);
            assert(c.valid==P::UpperMask);
        }
    }
    assert(afterCapPartial>900);
    std::printf("LCDREG6 pool host PASS cache=%zu stats=%zu afterCapPartial=%u\n",
                sizeof(c),sizeof(stats),afterCapPartial);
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
