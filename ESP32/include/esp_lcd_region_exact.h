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
