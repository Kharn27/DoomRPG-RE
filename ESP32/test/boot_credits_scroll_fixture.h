#ifndef DOOMRPG_BOOT_CREDITS_SCROLL_FIXTURE_H
#define DOOMRPG_BOOT_CREDITS_SCROLL_FIXTURE_H
#include "esp_boot_credits_scroll.h"
namespace CreditsFixture {
using namespace EspBootCredits;
inline void put(uint8_t* p,uint32_t v){for(unsigned n=0;n<4;++n)p[n]=uint8_t(v>>(8*n));}
inline bool header(){
    // Physical viewport range proof for every scroll offset and all four strips.
    if(stripRows*rowBytes!=38400U || height/stripRows!=4U)return false;
    for(unsigned y=0;y<=sheet-height;++y){
        unsigned end=y*rowBytes;
        for(unsigned strip=0;strip<height;strip+=stripRows){
            const unsigned start=(y+strip)*rowBytes;
            if(start!=end || start+stripRows*rowBytes>pixelBytes)return false;
            end=start+stripRows*rowBytes;
        }
        if(end!=(y+height)*rowBytes)return false;
    }
    uint8_t h[66]={};h[0]='B';h[1]='M';
    put(h+2,66+pixelBytes);put(h+10,66);put(h+14,40);put(h+18,width);
    put(h+22,uint32_t(-int32_t(sheet)));put(h+26,0x00100001);put(h+30,3);
    put(h+34,pixelBytes);put(h+54,0xf800);put(h+58,0x07e0);put(h+62,0x001f);
    uint32_t o=0;
    if(!parse(h,sizeof h,66+pixelBytes,o)||o!=66)return false;
    const unsigned offsets[]={2U,10U,14U,18U,22U,26U,30U,34U,54U,58U,62U};
    for(unsigned at:offsets){
        h[at]^=1;const bool rejected=!parse(h,sizeof h,66+pixelBytes,o);
        h[at]^=1;if(!rejected||o)return false;
    }
    return !parse(h,65,66+pixelBytes,o)&&!parse(h,66,65+pixelBytes,o)&&
           !parse(nullptr,66,66+pixelBytes,o);
}
inline bool clock(){
    Clock c;c.reset(0xfffffff0U);uint32_t now=0xfffffff0U;
    for(unsigned page=0;page<4;++page){
        if(c.target(now+2999)!=-1)return false;
        if(page==3){if(c.target(now+3000)!=-2)return false;break;}
        if(c.target(now+3000)!=-1)return false;
        unsigned previous=page*240;
        for(unsigned t=1;t<=2000;++t){
            int y=c.target(now+3000+t);
            if(y>=0){
                if(unsigned(y)<=previous||unsigned(y)>(page+1)*240)return false;
                previous=unsigned(y);
                const bool arrived=c.presented(previous,now+3000+t);
                if(arrived!=(t==2000))return false;
            }
        }
        if(c.page!=page+1||c.shown!=(page+1)*240||c.moving)return false;
        now+=5000;
    }
    Clock late;late.reset(0);
    return late.target(3000)==-1&&late.target(6000)==240&&late.presented(240,6500)&&
        late.target(9499)==-1&&late.target(9500)==-1&&late.moving;
}
}
#endif
