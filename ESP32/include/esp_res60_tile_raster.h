#ifndef ESP_RES60_TILE_RASTER_H
#define ESP_RES60_TILE_RASTER_H
#include "esp_res60_oriented_raster.h"

/* Opaque original 64x64 wall tile, row-major low-nibble first. No shape
 * mask, palette-index transparency, billboard depth bias or extra buffer.
 * Same cardinal rational geometry and per-column wall depth as P55.
 * Static frame zero only; not a claim of SDL fixed-point span parity. */
static inline int EspRes60Tile_poseSupported(uint32_t info) {
    const uint32_t orient=info&0x00780000UL;
    return (info&~0x007801ffUL)==0x08060000UL &&
        (orient==0x00080000UL||orient==0x00100000UL||
         orient==0x00200000UL||orient==0x00400000UL) &&
        (info&511U)<256U &&
        !((info&511U)>=82U&&(info&511U)<=90U&&!(info&1U)) &&
        (info&511U)!=136U&&(info&511U)!=137U&&(info&511U)!=144U;
}
static inline int EspRes60Tile_paint(uint16_t* fb,size_t bytes,
    const EspRes60Orient* o,uint8_t viewZ,const uint8_t* texels,
    size_t texelBytes,const uint16_t* raw,EspRes60BillboardRaster* out) {
    EspRes60BillboardRaster st={0,0};
    if(!out)return 0;
    *out=st;
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!o||!texels||
       texelBytes!=2048U||!raw||viewZ>64U||
       o->d< -4096||o->d>4096||o->s< -4096||o->s>4096||
       !((o->dd==0&&(o->ds==1||o->ds==-1))||
         (o->ds==0&&(o->dd==1||o->dd==-1))))return 0;
    int32_t colFirst,colEnd;
    EspRes60Orient_range(o,0,63,&colFirst,&colEnd);
    for(unsigned x=(unsigned)colFirst;x<(unsigned)colEnd;++x){
        int32_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60Orient_column(o,x,0,63,&n,&q,&u);
        if(hit<0)return 0;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&n/q>wall){++st.occludedColumns;continue;}
        const int32_t scale=192*q;
        int32_t first=EspRes60Billboard_ceilDiv(scale*((int)viewZ-64)+95*n,2*n);
        int32_t end=EspRes60Billboard_ceilDiv(scale*(int)viewZ+95*n,2*n);
        if(first<0)first=0;
        if(end>96)end=96;
        for(int32_t y=first;y<end;++y){
            const int32_t a=(y*2+1-96)*n;
            const int32_t v=64-(int)viewZ+(a>=0?a/scale:-((-a+scale-1)/scale));
            if(v<0||v>=64)continue;
            const unsigned ix=(unsigned)v*64U+u;
            const unsigned color=(texels[ix/2U]>>((ix&1U)*4U))&15U;
            const uint16_t c=raw[color];
            fb[((size_t)ESP_RES60_WORLD_Y+(unsigned)y)*192U+x]=
                (uint16_t)(((c&31U)<<11U)|(c&0x07e0U)|((c&0xf800U)>>11U));
            ++st.pixels;
        }
    }
    *out=st;return 1;
}
#endif
