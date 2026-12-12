#include "esp_res60_angle_orient.h"
#include "esp_res60_tile_raster.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
int EspRes60WallMaterial_depthAt(uint32_t x,uint16_t* d){
    if(x>=192||!d)return 0;
    *d=(x%7==0)?48:0;return 1;
}
static uint16_t a[192*144],b[192*144];
int main(void){
    int32_t trig[256];
    for(unsigned i=0;i<256;++i)trig[i]=(int32_t)lround(sin(i*6.283185307179586/256)*65536);
    uint8_t pixels[2048],mask[32];uint16_t pal[16],prefix[17];
    memset(mask,255,sizeof(mask));for(unsigned i=0;i<2048;++i)pixels[i]=(uint8_t)i;
    for(unsigned i=0;i<16;++i)pal[i]=(uint16_t)(i*4093U);
    for(unsigned i=0;i<=16;++i)prefix[i]=(uint16_t)(16*i);
    unsigned long hits=0,checks=0,painted=0;
    for(unsigned angle=0;angle<256;++angle){
        EspRes60AngleBasis basis;assert(EspRes60Angle_basis(trig,(uint8_t)angle,&basis));
        for(unsigned j=0;j<20;++j){
            int x=(int)((j*131+angle*17)%513)-256,y=(int)((j*197+angle*7)%513)-256;
            uint32_t info=(0x00080000U<<(j%4))|0x08000000U|((j&4)?0x02000000U:0);
            EspRes60AngleOrient o;assert(EspRes60AngleOrient_basis(&basis,x,y,info,&o));
            EspRes60Orient old;
            if(!(angle&63))assert(EspRes60Orient_basis(x,y,(uint8_t)angle,info,&old));
            int32_t first,end;EspRes60AngleOrient_range(&o,0,63,&first,&end);
            for(unsigned col=0;col<192;++col){
                int64_t n,q;unsigned u;
                int h=EspRes60AngleOrient_column(&o,col,0,63,&n,&q,&u);assert(h>=0);++checks;
                if(h){assert(col>=(unsigned)first&&col<(unsigned)end&&u<64);++hits;}
                if(!(angle&63)){
                    int32_t nn,qq;unsigned uu;
                    int hh=EspRes60Orient_column(&old,col,0,63,&nn,&qq,&uu);
                    assert(h==hh);
                    if(h)assert(n*qq==(int64_t)nn*q&&u==uu);
                }
            }
            EspRes60BillboardRaster ra,rb;
            memset(a,0,sizeof(a));assert(EspRes60AngleTile_paint(a,sizeof(a),&o,36,pixels,2048,pal,&ra));
            painted+=ra.pixels;
            if(!(angle&63)){
                memset(b,0,sizeof(b));assert(EspRes60Tile_paint(b,sizeof(b),&old,36,pixels,2048,pal,&rb));
                assert(!memcmp(a,b,sizeof(a))&&!memcmp(&ra,&rb,sizeof(ra)));
            }
            memset(a,0,sizeof(a));assert(EspRes60AngleOrient_paint(a,sizeof(a),&o,36,24,24,16,16,2,mask,prefix,pixels,256,128,pal,7,&ra));
            if(!(angle&63)){
                memset(b,0,sizeof(b));assert(EspRes60Orient_paint(b,sizeof(b),&old,36,24,24,16,16,2,mask,prefix,pixels,256,128,pal,7,&rb));
                assert(!memcmp(a,b,sizeof(a))&&!memcmp(&ra,&rb,sizeof(ra)));
            }
        }
    }
    assert(hits&&painted);
    printf("P91c PASS: %lu columns, %lu hits, %lu tile pixels, cardinal exact\n",checks,hits,painted);
}
