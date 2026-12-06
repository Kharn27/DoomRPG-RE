#ifndef DOOMRPG_BOOT_CREDITS_SCROLL_H
#define DOOMRPG_BOOT_CREDITS_SCROLL_H
#include <stdint.h>
#include <stddef.h>

namespace EspBootCredits {
constexpr unsigned width=320U, height=240U, pages=4U, sheet=height*pages;
constexpr unsigned rowBytes=width*2U, pixelBytes=rowBytes*sheet;
constexpr unsigned stripRows=60U;
static_assert(stripRows*rowBytes==38400U && height%stripRows==0U,"reuse logical framebuffer in four full strips");
// Full physical window is split into small fixed allocations so no single
// 153600-byte contiguous heap block is required. Four blocks are borrowed.
constexpr unsigned cacheRows=15U, cacheBlocks=height/cacheRows;
constexpr unsigned blockBytes=cacheRows*rowBytes, borrowedBlocks=38400U/blockBytes;
constexpr unsigned maxBlocks=20U, stagingBlocks=1U;
constexpr unsigned ownedBytes=(cacheBlocks-borrowedBlocks)*blockBytes;
static_assert(cacheBlocks==16U && borrowedBlocks==4U && maxBlocks*cacheRows==300U &&
              ownedBytes==115200U && blockBytes%4U==0U,
              "full viewport and up to 60 lookahead rows");
struct Span {
    unsigned block, within, rows;
};
inline Span span(unsigned sourceY,unsigned count,unsigned ringRows=height) {
    const unsigned ringY=sourceY%ringRows;
    const unsigned within=ringY%cacheRows;
    const unsigned available=cacheRows-within;
    return {ringY/cacheRows,within,count<available?count:available};
}
inline unsigned incomingStart(unsigned oldTop,unsigned newTop) {
    return oldTop+height>newTop?oldTop+height:newTop;
}
inline unsigned reserveEnd(unsigned top,unsigned ringRows) {
    const unsigned end=top+ringRows;
    return end<sheet?end:sheet;
}
inline unsigned readStart(unsigned loadedEnd,unsigned newTop) {
    return loadedEnd>newTop?loadedEnd:newTop;
}
// IRAM (including aliases) must never be accessed in bytes or halfwords.
// Volatile aligned word accesses prevent compiler memcpy/vector substitution.
inline void copyWords(volatile uint32_t* dst,const volatile uint32_t* src,unsigned words) {
    for(unsigned i=0;i<words;++i)dst[i]=src[i];
}
constexpr uint32_t holdMs=3000U, moveMs=2000U;
inline uint32_t le32(const uint8_t* p) {
    return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);
}
inline bool parse(const uint8_t* h,size_t n,uint32_t size,uint32_t& offset) {
    offset=0;
    if(!h||n<66U||h[0]!='B'||h[1]!='M'||le32(h+2)!=size||
       le32(h+14)!=40U||le32(h+18)!=width||le32(h+22)!=uint32_t(-int32_t(sheet))||
       le32(h+26)!=0x00100001U||le32(h+30)!=3U||le32(h+34)!=pixelBytes||
       le32(h+54)!=0xf800U||le32(h+58)!=0x07e0U||le32(h+62)!=0x001fU)
        return false;
    const uint32_t at=le32(h+10);
    if(at<66U||at>size||size-at!=pixelBytes)return false;
    offset=at;return true;
}
struct Clock {
    uint32_t started=0;
    unsigned page=0, shown=0;
    bool moving=false;
    void reset(uint32_t now) {started=now;page=shown=0;moving=false;}
    // -1 unchanged, -2 complete; other values are physical source Y.
    int target(uint32_t now) {
        uint32_t elapsed=now-started;
        if(!moving) {
            if(elapsed<holdMs)return -1;
            if(page+1U==pages)return -2;
            moving=true;started=now;elapsed=0;
        }
        unsigned delta=height;
        if(elapsed<moveMs) {
            const uint64_t t=uint64_t(elapsed)*1024U/moveMs;
            delta=unsigned(uint64_t(height)*t*t*(3072U-2U*t)/(1024ULL*1024U*1024U));
        }
        const unsigned y=page*height+delta;
        return y>shown?int(y):-1;
    }
    // A hold begins only once the destination was actually displayed.
    bool presented(unsigned y,uint32_t now) {
        shown=y;
        if(moving&&y==(page+1U)*height) {
            ++page;moving=false;started=now;return true;
        }
        return false;
    }
};
}
#endif
