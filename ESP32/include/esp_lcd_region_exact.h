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
    // P3 fallback: four independent 40-pixel blocks within the SAME 112B
    // storage. Header 1..32 = exact local RGB565 palette, 0 = raw block.
    // Index width is derived from palette count; 40*bits is byte aligned.
    // The byte representation aliases this trivially copyable Row legally.
    static unsigned bitsFor(unsigned n) {
        unsigned b=0;
        while((1u<<b)<n) ++b;
        return b;
    }
    static uint16_t get16(const uint8_t* p) {
        return uint16_t(unsigned(p[0]) | (unsigned(p[1])<<8));
    }
    static void put16(uint8_t* p,uint16_t v) {
        p[0]=uint8_t(v); p[1]=uint8_t(v>>8);
    }
    bool encodeBlocks(const uint16_t* src) {
        auto* out=reinterpret_cast<uint8_t*>(this);
        unsigned pos=0;
        for(unsigned block=0;block<4;++block,src+=40) {
            if(pos>=sizeof(Row)) return false;
            uint8_t* p=out+pos;
            unsigned n=0;
            bool raw=false;
            for(unsigned x=0;x<40;++x) {
                unsigned i=0;
                while(i<n && get16(p+1+2*i)!=src[x]) ++i;
                if(i==n) {
                    if(n==32) { raw=true; break; }
                    if(pos+1+2*(n+1)>sizeof(Row)) return false;
                    put16(p+1+2*n++,src[x]);
                }
            }
            const unsigned bits=bitsFor(n);
            const unsigned len=1+2*n+5*bits;
            if(raw || len>=81) {
                if(pos+81>sizeof(Row)) return false;
                p[0]=0;
                for(unsigned x=0;x<40;++x) put16(p+1+2*x,src[x]);
                pos+=81;
                continue;
            }
            if(pos+len>sizeof(Row)) return false;
            p[0]=uint8_t(n);
            if(bits) {
                uint8_t* dst=p+1+2*n;
                unsigned acc=0,used=0;
                for(unsigned x=0;x<40;++x) {
                    unsigned i=0;
                    while(i<n && get16(p+1+2*i)!=src[x]) ++i;
                    if(i==n) return false;
                    acc|=i<<used; used+=bits;
                    if(used>=8) { *dst++=uint8_t(acc); acc>>=8; used-=8; }
                }
            }
            pos+=len;
        }
        return true;
    }
    bool equalBlocks(const uint16_t* src) const {
        const auto* in=reinterpret_cast<const uint8_t*>(this);
        unsigned pos=0;
        for(unsigned block=0;block<4;++block,src+=40) {
            if(pos>=sizeof(Row)) return false;
            const uint8_t* p=in+pos;
            const unsigned n=p[0];
            if(!n) {
                if(pos+81>sizeof(Row)) return false;
                for(unsigned x=0;x<40;++x) if(get16(p+1+2*x)!=src[x]) return false;
                pos+=81; continue;
            }
            if(n>32) return false;
            const unsigned bits=bitsFor(n),len=1+2*n+5*bits;
            if(pos+len>sizeof(Row)) return false;
            if(!bits) {
                const uint16_t color=get16(p+1);
                for(unsigned x=0;x<40;++x) if(color!=src[x]) return false;
            } else {
                const uint8_t* idx=p+1+2*n;
                unsigned acc=0,used=0;
                for(unsigned x=0;x<40;++x) {
                    if(used<bits) { acc|=unsigned(*idx++)<<used; used+=8; }
                    const unsigned i=acc&((1u<<bits)-1u);
                    if(i>=n || get16(p+1+2*i)!=src[x]) return false;
                    acc>>=bits; used-=bits;
                }
            }
            pos+=len;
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
    uint32_t valid, blocks;
    void invalidate() { valid=0; blocks=0; }
    Plan plan(const uint16_t* fb,bool forceFull) const {
        Plan p={};
        for(unsigned i=0;i<Rows;++i) {
            const uint32_t bit=1u<<i;
            if((valid&bit) && ((blocks&bit) ? row[i].equalBlocks(fb+(Top+i)*Width) :
                row[i].equal(fb+(Top+i)*Width))) p.equal|=bit;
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
            valid&=~bit; blocks&=~bit;
            const uint16_t* src=fb+(Top+i)*Width;
            if(row[i].encode(src)) valid|=bit;
            else if(row[i].encodeBlocks(src)) { valid|=bit; blocks|=bit; }
        }
    }
};
static_assert(sizeof(Row)==112,"exact RGB565 row");
static_assert(sizeof(Cache)==2248,"bounded exact HUD cache");
}
