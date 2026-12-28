#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_revival_fx.h"
int main(void) {
    enum { W=160,H=80,P=164 };
    static uint16_t screen[H*P+2];
    int cols[W];
    uint32_t count[3], hashes[3];
    for (int x=0;x<W;++x) cols[x]=100;
    for (unsigned phase=0;phase<3;++phase) {
        memset(screen,0x55,sizeof screen);
        count[phase]=EspNativeRevivalFx_paint(screen+1,P,W,H,cols,
            60,100,65,46,100,phase);
        assert(count[phase]>0 && count[phase]<40*46);
        hashes[phase]=2166136261U;
        for(int y=0;y<H;++y)for(int x=0;x<P;++x) {
            uint16_t p=screen[1+y*P+x];
            if(x<60||x>=100||y<19||y>=65)assert(p==0x5555U);
            hashes[phase]=(hashes[phase]^p)*16777619U;
        }
        assert(screen[0]==0x5555U && screen[H*P+1]==0x5555U);
    }
    assert(count[1]>count[0]&&count[1]>count[2]);
    assert(hashes[0]!=hashes[1]&&hashes[1]!=hashes[2]&&hashes[0]!=hashes[2]);
    memset(screen,0x55,sizeof screen);
    for(int x=0;x<W;++x)cols[x]=0;
    assert(!EspNativeRevivalFx_paint(screen+1,P,W,H,cols,-20,20,20,46,100,1));
    for(unsigned i=0;i<sizeof screen/sizeof *screen;++i)assert(screen[i]==0x5555U);
    for(int x=0;x<W;++x)cols[x]=100;
    for(int x=0;x<5;++x)cols[x]=0;
    assert(EspNativeRevivalFx_paint(screen+1,P,W,H,cols,-20,20,20,46,100,1));
    for(int y=0;y<H;++y)for(int x=0;x<P;++x)
        if(x<5||x>=20||y>=20)assert(screen[1+y*P+x]==0x5555U);
    assert(!EspNativeRevivalFx_paint(screen+1,P,W,H,cols,0,20,20,46,100,3));
    assert(!EspNativeRevivalFx_paint(screen+1,P,W,H,cols,0,0,20,46,100,1));
    assert(screen[0]==0x5555U && screen[H*P+1]==0x5555U);
    printf("[REVIVALFX] PASS 3 phases %u/%u/%u pixels, clipping, occlusion, canaries\n",
           (unsigned)count[0],(unsigned)count[1],(unsigned)count[2]);
}
