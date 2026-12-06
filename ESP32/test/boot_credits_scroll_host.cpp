#include "esp_boot_credits_scroll.h"
#include <cassert>
#include <cstring>
#include <cstdio>
#include <initializer_list>
using namespace EspBootCredits;
static void put(uint8_t* p,uint32_t v){for(unsigned n=0;n<4;++n)p[n]=uint8_t(v>>(8*n));}
int main(){
    uint8_t h[66]={};h[0]='B';h[1]='M';
    put(h+2,66+pixelBytes);put(h+10,66);put(h+14,40);put(h+18,width);
    put(h+22,uint32_t(-int32_t(sheet)));put(h+26,0x00100001);put(h+30,3);
    put(h+34,pixelBytes);put(h+54,0xf800);put(h+58,0x07e0);put(h+62,0x001f);
    uint32_t o=0;assert(parse(h,sizeof h,66+pixelBytes,o)&&o==66);
    for(unsigned at:{2U,10U,14U,18U,22U,26U,30U,34U,54U,58U,62U}){
        h[at]^=1;assert(!parse(h,sizeof h,66+pixelBytes,o));h[at]^=1;
    }
    assert(!parse(h,65,66+pixelBytes,o));
    assert(!parse(h,66,65+pixelBytes,o));
    Clock c;c.reset(0xfffffff0U);uint32_t now=0xfffffff0U;
    for(unsigned page=0;page<4;++page){
        assert(c.target(now+2999)==-1);
        if(page==3){assert(c.target(now+3000)==-2);break;}
        assert(c.target(now+3000)==-1);
        unsigned previous=page*240;
        for(unsigned t=1;t<=2000;t+=1){
            int y=c.target(now+3000+t);
            if(y>=0){assert(unsigned(y)>previous&&unsigned(y)<=(page+1)*240);
                previous=unsigned(y);c.presented(previous,now+3000+t);}
        }
        assert(c.page==page+1&&c.shown==(page+1)*240&&!c.moving);
        now+=5000;
    }
    Clock late;late.reset(0);assert(late.target(3000)==-1);
    assert(late.target(6000)==240);assert(late.presented(240,6500));
    assert(late.target(9499)==-1);assert(late.target(9500)==-1&&late.moving);
    puts("CREDITS-SCROLL host PASS: header mutations, bounds, 4 holds, 3 transitions, wrap, late presentation");
}
