#ifndef DOOMRPG_BOOT_CREDITS_SCROLL_H
#define DOOMRPG_BOOT_CREDITS_SCROLL_H
#include <stdint.h>
#include <stddef.h>

namespace EspBootCredits {
constexpr unsigned width=320U, height=240U, pages=4U, sheet=height*pages;
constexpr unsigned rowBytes=width*2U, pixelBytes=rowBytes*sheet;
constexpr unsigned stripRows=60U;
static_assert(stripRows*rowBytes==38400U && height%stripRows==0U,"reuse logical framebuffer in four full strips");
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
