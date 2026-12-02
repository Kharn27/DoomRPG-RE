#pragma once
#include <stdint.h>
namespace LcdRegionExact {
enum { Width=160, Top=100, Height=120, Rows=20, RowBytes=1280, FrameBytes=153600, Cap=1024 };
constexpr uint32_t All=(1u<<Rows)-1u;
struct Row {
    uint16_t palette[16];
    uint8_t packed[Width/2];
    bool encode(const uint16_t* src) {
        unsigned n=0;
        for(unsigned x=0;x<Width;++x) {
            unsigned i=0;
            while(i<n && palette[i]!=src[x]) ++i;
            if(i==n) {
                if(n==16) return false;
                palette[n++]=src[x];
            }
            if(x&1) packed[x/2]|=uint8_t(i<<4);
            else packed[x/2]=uint8_t(i);
        }
        return true;
    }
    bool equal(const uint16_t* src) const {
        for(unsigned x=0;x<Width;x+=2) {
            const unsigned v=packed[x/2];
            if(palette[v&15]!=src[x] || palette[v>>4]!=src[x+1]) return false;
        }
        return true;
    }
};
inline bool omitted(uint32_t mask,unsigned y) {
    return y>=Top && y<Height && (mask&(1u<<(y-Top)));
}
inline unsigned runEnd(uint32_t mask,unsigned y) {
    while(y<Height && !omitted(mask,y)) ++y;
    return y;
}
inline unsigned count(uint32_t mask) {
    unsigned n=0;
    for(;mask;mask&=mask-1) ++n;
    return n;
}
struct Plan { uint32_t equal, skip; unsigned windows, bytes; };
struct Cache {
    Row row[Rows];
    uint32_t valid;
    void invalidate() { valid=0; }
    Plan plan(const uint16_t* fb,bool forceFull) const {
        Plan p={};
        for(unsigned i=0;i<Rows;++i) {
            const uint32_t bit=1u<<i;
            if((valid&bit) && row[i].equal(fb+(Top+i)*Width)) p.equal|=bit;
        }
        p.skip=p.equal;
        // Bound transactions and prefer full when savings are marginal.
        if(forceFull || count(p.skip)<4) p.skip=0;
        for(unsigned y=0;y<Height;) {
            if(omitted(p.skip,y)) { ++y; continue; }
            ++p.windows; y=runEnd(p.skip,y);
        }
        if(p.windows>4) { p.skip=0; p.windows=1; }
        p.bytes=FrameBytes-count(p.skip)*RowBytes;
        return p;
    }
    // Called only AFTER the synchronous transfer completed. Every non-equal
    // row MUST have been transmitted. Exact equality preserves valid rows.
    void commit(const uint16_t* fb,const Plan& p) {
        for(unsigned i=0;i<Rows;++i) {
            const uint32_t bit=1u<<i;
            if(p.equal&bit) continue;
            valid&=~bit;
            if(row[i].encode(fb+(Top+i)*Width)) valid|=bit;
        }
    }
};
static_assert(sizeof(Row)==112,"exact RGB565 row");
static_assert(sizeof(Cache)==2244,"bounded exact HUD cache");
}

namespace LcdRegionPool {
using LcdRegionExact::Row;
using LcdRegionExact::Plan;
using LcdRegionExact::count;
using LcdRegionExact::Width;
using LcdRegionExact::Height;
using LcdRegionExact::FrameBytes;
using LcdRegionExact::RowBytes;
using LcdRegionExact::Cap;
enum { Slots=20, Candidates=32, Bottom=100, Upper=8, UpperEnd=20 };
/* P6: bounded telemetry batches, never a lifetime limit on exact transport.
 * Cap is a multiple of the proven refresh/retry cadence. Rolling counters
 * neither invalidates the cache nor changes the next frame's refresh phase.
 * All counters are per batch; batch is a zero-based unsigned sequence. */
struct Stats {
    uint32_t frames, partial, bytes, windows, equalRows, cachedRows, forced,
             planUs, commitUs, lcdUs, totalUs, partialUs, fullUs,
             invalid, lastReport, topRows, topSkipped, batch;
    bool forceFull() const { return frames%16u==0u; }
    void finishBatch() {
        if(frames!=Cap) return;
        const uint32_t next=batch+1u;
        *this=Stats{};
        batch=next;
    }
};
static_assert(Cap%16==0,"telemetry rollover preserves refresh cadence");
static_assert(sizeof(Stats)==72,"bounded rolling telemetry");
constexpr uint32_t BottomMask=0x000fffffu, UpperMask=0xfff00000u;
// Rows 0..7 (including the independent lamp) and viewport are never skipped.
// Bit/slot order gives bottom rows priority on a cold fill.
inline unsigned physicalY(unsigned i) { return i<20 ? Bottom+i : Upper+i-20; }
inline bool omitted(uint32_t mask,unsigned y) {
    if(y>=Bottom && y<Height) return (mask&(1u<<(y-Bottom)))!=0;
    if(y>=Upper && y<UpperEnd) return (mask&(1u<<(20+y-Upper)))!=0;
    return false;
}
inline unsigned runEnd(uint32_t mask,unsigned y) {
    while(y<Height && !omitted(mask,y)) ++y;
    return y;
}
struct Cache {
    Row row[Slots];
    uint8_t slot[Candidates]; // zero = absent, otherwise 1..Slots
    uint32_t valid, used;
    bool primed;
    void invalidate() {
        for(unsigned i=0;i<Candidates;++i) slot[i]=0;
        valid=used=0; primed=false;
    }
    Plan plan(const uint16_t* fb,bool forceFull) const {
        Plan p={};
        for(unsigned i=0;i<Candidates;++i) {
            const uint32_t bit=1u<<i;
            if((valid&bit) && slot[i] && slot[i]<=Slots &&
                row[slot[i]-1].equal(fb+physicalY(i)*Width)) p.equal|=bit;
        }
        p.skip=p.equal;
        if(forceFull || count(p.skip)<4) p.skip=0;
        for(unsigned y=0;y<Height;) {
            if(omitted(p.skip,y)) { ++y; continue; }
            ++p.windows; y=runEnd(p.skip,y);
        }
        if(p.windows>4) { p.skip=0; p.windows=1; }
        p.bytes=FrameBytes-count(p.skip)*RowBytes;
        return p;
    }
    // Only called after synchronous endWrite. Unknown rows ALWAYS transmit.
    // Retry absent rows only on cold admission or periodic full refresh;
    // changed resident rows are attempted immediately. Failed encodes free slots.
    // No eviction of equal rows and no speculative validity.
    void commit(const uint16_t* fb,const Plan& p,bool forceFull) {
        const bool retry=!primed || forceFull;
        for(unsigned i=0;i<Candidates;++i) {
            const uint32_t bit=1u<<i;
            if(p.equal&bit) continue;
            const bool resident=(valid&bit)!=0;
            if(!resident && !retry) continue;
            unsigned s=resident ? unsigned(slot[i]-1) : 0;
            if(!resident) {
                while(s<Slots && (used&(1u<<s))) ++s;
                if(s==Slots) continue;
            }
            valid&=~bit; slot[i]=0; used&=~(1u<<s);
            if(row[s].encode(fb+physicalY(i)*Width)) {
                slot[i]=uint8_t(s+1); used|=1u<<s; valid|=bit;
            }
        }
        primed=true;
    }
};
static_assert(sizeof(Cache)==2284,"bounded shared HUD row pool");
}
