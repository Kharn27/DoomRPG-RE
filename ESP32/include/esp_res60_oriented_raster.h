#ifndef ESP_RES60_ORIENTED_RASTER_H
#define ESP_RES60_ORIENTED_RASTER_H
#include "esp_res60_billboard_raster.h"

/* P55: native cardinal camera ray / oriented bitshape segment intersection.
 * Legacy Render_renderSprite() endpoints, flip, one/two-sided flags; no
 * billboard -16 depth bias. Pixel-center, half-open texel cells and center
 * sort are RES60 conventions, not a claim of SDL span rounding parity. */
typedef struct EspRes60Orient_s {
    int32_t d,s,dd,ds;
    int32_t facing;
} EspRes60Orient;
static inline int EspRes60Orient_basis(int32_t dx,int32_t dy,uint8_t angle,
    uint32_t info,EspRes60Orient* o) {
    int32_t ux=0,uy=0;
    if(!o||dx< -4096||dx>4096||dy< -4096||dy>4096)return 0;
    switch(info&0x00780000UL){
    case 0x00080000UL:ux=1;break;
    case 0x00100000UL:ux=-1;break;
    case 0x00400000UL:uy=1;break;
    case 0x00200000UL:uy=-1;break;
    default:return 0;
    }
    if(info&0x02000000UL){ux=-ux;uy=-uy;}
    switch(angle){
    case 0:*o=(EspRes60Orient){dx,dy,ux,uy,0};break;
    case 64:*o=(EspRes60Orient){-dy,dx,-uy,ux,0};break;
    case 128:*o=(EspRes60Orient){-dx,-dy,-ux,-uy,0};break;
    case 192:*o=(EspRes60Orient){dy,-dx,uy,-ux,0};break;
    default:return 0;
    }
    const int32_t f=o->d*o->ds-o->s*o->dd;
    o->facing=f>0||(f<0&&(info&0x08000000UL));
    return 1;
}
/* Rational depth (n/q) and source column; all operands bounded to
 * signed 32 bits by the coordinate / width / depth contracts. */
static inline int EspRes60Orient_column(const EspRes60Orient* o,unsigned x,
    int32_t xMin,int32_t xMax,int32_t* n,int32_t* q,unsigned* u) {
    if(!o||!n||!q||!u||x>=192U||xMin<0||xMax>255||xMax<xMin)return -1;
    if(!o->facing)return 0;
    const int32_t k=(int32_t)x*2+1-192;
    int32_t t,den;
    if(o->dd==0){
        *n=o->d;*q=1;
        t=o->ds*(k*o->d-192*o->s);den=192;
    }else{
        *n=192*o->s;*q=k;
        if(*q<0){*q=-*q;*n=-*n;}
        t=o->dd*(*n-o->d*(*q));den=*q;
    }
    if(*n<4*(*q)||*n>4096*(*q))return 0;
    t+=(32-xMin)*den;
    if(t<0||t>=(xMax-xMin+1)*den)return 0;
    *u=(unsigned)(t/den);
    return 1;
}
/* P56: project the two endpoints of the depth-clipped segment.
 * Along a cardinal plane, screen x is monotone over positive depth.
 * The extra pixel on either side covers truncation toward zero and
 * the half-pixel ray convention. Exact column() remains the authority;
 * this is ONLY a conservative range, never a texture/depth approximation.
 * Valid inputs are from basis(), lo/hi in 0..255. No allocation. */
static inline void EspRes60Orient_range(const EspRes60Orient* o,
    int32_t lo,int32_t hi,int32_t* first,int32_t* end) {
    *first=*end=0;
    if(!o->facing)return;
    const int32_t t0=lo-32,t1=hi+1-32;
    int32_t d0=o->d+o->dd*t0,d1=o->d+o->dd*t1;
    const int32_t s0=o->s+o->ds*t0,s1=o->s+o->ds*t1;
    if(d0>d1){const int32_t tmp=d0;d0=d1;d1=tmp;}
    if(d1<4||d0>4096)return;
    if(d0<4)d0=4;
    if(d1>4096)d1=4096;
    /* When depth endpoints are swapped, side is constant (dd != 0).
     * Otherwise both depths are identical, so side order is immaterial. */
    const int32_t x0=96+96*s0/d0,x1=96+96*s1/d1;
    int32_t a=(x0<x1?x0:x1)-1;
    int32_t b=(x0>x1?x0:x1)+2;
    if(a<0)a=0;
    if(a>192)a=192;
    if(b<0)b=0;
    if(b>192)b=192;
    *first=a;*end=b;
}
static inline int EspRes60Orient_visible(const EspRes60Orient* o,int32_t lo,int32_t hi) {
    if(!o||lo<0||hi>255||hi<lo)return -1;
    int32_t first,end;
    EspRes60Orient_range(o,lo,hi,&first,&end);
    for(unsigned x=(unsigned)first;x<(unsigned)end;++x){
        int32_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60Orient_column(o,x,lo,hi,&n,&q,&u);
        if(hit<0)return -1;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return -1;
        /* Same integer depth convention as P42 column owner. */
        if(!wall||n/q<=wall)return 1;
    }
    return 0;
}
static inline int EspRes60Orient_paint(uint16_t* fb,size_t bytes,
    const EspRes60Orient* o,uint8_t viewZ,int xMin,int yMin,
    unsigned width,unsigned height,unsigned pitch,const uint8_t* mask,
    const uint16_t* prefix,const uint8_t* texels,uint32_t active,
    uint32_t packedBytes,const uint16_t* palette,unsigned mode,
    EspRes60BillboardRaster* out) {
    EspRes60BillboardRaster st={0,0};
    if(!out)return 0;
    *out=st;
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!o||!mask||!prefix||!texels||!palette||
       (mode!=0U&&mode!=7U)||viewZ>64U||xMin<0||xMin>255||yMin<0||yMin>255||
       !width||width>64U||xMin+(int)width>256||!height||height>64U||
       pitch!=(height+7U)/8U||!active||active>4096U||packedBytes!=(active+1U)/2U||
       prefix[0]!=0U||prefix[width]!=active)return 0;
    for(unsigned u=0;u<width;++u)
        if(prefix[u+1U]!=prefix[u]+EspNativeSpriteMask_countColumn(mask+u*pitch,height))return 0;
    int32_t colFirst,colEnd;
    EspRes60Orient_range(o,xMin,xMin+(int)width-1,&colFirst,&colEnd);
    for(unsigned x=(unsigned)colFirst;x<(unsigned)colEnd;++x){
        int32_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60Orient_column(o,x,xMin,xMin+(int)width-1,&n,&q,&u);
        if(hit<0)return 0;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&n/q>wall){++st.occludedColumns;continue;}
        const int32_t scale=192*q;
        int32_t first=EspRes60Billboard_ceilDiv(scale*(yMin-64+(int)viewZ)+95*n,2*n);
        int32_t end=EspRes60Billboard_ceilDiv(scale*(yMin+(int)height-64+(int)viewZ)+95*n,2*n);
        if(first<0)first=0;
        if(end>96)end=96;
        const uint8_t* bits=mask+u*pitch;
        for(int32_t y=first;y<end;++y){
            const int32_t a=(y*2+1-96)*n;
            const int32_t v=64-(int)viewZ-yMin+(a>=0?a/scale:-((-a+scale-1)/scale));
            if(v<0||v>=(int32_t)height||!(bits[(unsigned)v>>3U]&(1U<<((unsigned)v&7U))))continue;
            const uint32_t ix=prefix[u]+EspNativeSpriteMask_countColumn(bits,(unsigned)v);
            if(ix>=active||ix/2U>=packedBytes)return 0;
            const uint8_t nibble=(uint8_t)((texels[ix/2U]>>((ix&1U)*4U))&15U);
            uint16_t* dst=&fb[((size_t)ESP_RES60_WORLD_Y+(unsigned)y)*192U+x];
            *dst=mode==7U?EspRes60Billboard_add(palette[nibble],*dst):palette[nibble];
            ++st.pixels;
        }
    }
    *out=st;return 1;
}
#endif
