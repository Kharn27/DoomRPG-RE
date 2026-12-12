#ifndef ESP_RES60_ANGLE_ORIENT_H
#define ESP_RES60_ANGLE_ORIENT_H
#include "esp_res60_angle_geometry.h"
#include "esp_res60_billboard_raster.h"

/* P91c: exact ray/plane geometry, no early quantization, no owner or buffer.
 * The world-space directed unit segment retains legacy orientation and flip.
 * A valid ray hit carries rational camera depth and a half-open source cell. */
typedef struct EspRes60AngleOrient_s {
    EspRes60AngleBasis basis;
    int32_t dx,dy,ux,uy,depth,facing;
} EspRes60AngleOrient;
static inline int EspRes60AngleOrient_basis(const EspRes60AngleBasis* b,
    int32_t dx,int32_t dy,uint32_t info,EspRes60AngleOrient* o) {
    int32_t ux=0,uy=0;
    int64_t d,s,q;
    if(!o||!EspRes60Angle_project(b,dx,dy,&d,&s,&q))return 0;
    switch(info&0x00780000UL){
    case 0x00080000UL:ux=1;break;
    case 0x00100000UL:ux=-1;break;
    case 0x00400000UL:uy=1;break;
    case 0x00200000UL:uy=-1;break;
    default:return 0;
    }
    if(info&0x02000000UL){ux=-ux;uy=-uy;}
    const int32_t f=dx*uy-dy*ux;
    *o=(EspRes60AngleOrient){*b,dx,dy,ux,uy,(int32_t)(d/q),
        f>0||(f<0&&(info&0x08000000UL))};
    return 1;
}
static inline int EspRes60AngleOrient_column(const EspRes60AngleOrient* o,unsigned x,
    int32_t lo,int32_t hi,int64_t* n,int64_t* q,unsigned* u) {
    if(!o||!n||!q||!u||x>=192U||lo<0||hi>255||hi<lo)return -1;
    if(!o->facing)return 0;
    EspRes60AngleRay ray;
    if(!EspRes60Angle_ray(&o->basis,x,&ray))return -1;
    int64_t den=EspRes60Angle_cross(ray.x,ray.y,o->ux,o->uy);
    int64_t num=EspRes60Angle_cross(o->dx,o->dy,o->ux,o->uy);
    int64_t t=EspRes60Angle_cross(o->dx,o->dy,ray.x,ray.y);
    if(!den)return 0;
    if(den<0){den=-den;num=-num;t=-t;}
    num*=INT64_C(12582912);
    if(num<4*den||num>4096*den)return 0;
    t+=(32-lo)*den;
    if(t<0||t>=(hi-lo+1)*den)return 0;
    *n=num;*q=den;*u=(unsigned)(t/den);return 1;
}
/* Near/far crossing conservatively scans the whole viewport. Other positive
 * depth intervals project monotonically; exact column() decides the hit. */
static inline void EspRes60AngleOrient_range(const EspRes60AngleOrient* o,
    int32_t lo,int32_t hi,int32_t* first,int32_t* end) {
    *first=*end=0;
    if(!o->facing)return;
    const int32_t t0=lo-32,t1=hi+1-32;
    const int32_t x0=o->dx+o->ux*t0,y0=o->dy+o->uy*t0;
    const int32_t x1=o->dx+o->ux*t1,y1=o->dy+o->uy*t1;
    const int64_t c=o->basis.cos,s=o->basis.sin,q=c*c+s*s;
    const int64_t d0=(x0*c-y0*s)*65536,d1=(x1*c-y1*s)*65536;
    if((d0<4*q&&d1<4*q)||(d0>4096*q&&d1>4096*q))return;
    if(d0<4*q||d1<4*q||d0>4096*q||d1>4096*q){*end=192;return;}
    const int64_t s0=(x0*s+y0*c)*65536,s1=(x1*s+y1*c)*65536;
    const int64_t p0=96+96*s0/d0,p1=96+96*s1/d1;
    int64_t a=(p0<p1?p0:p1)-1,b=(p0>p1?p0:p1)+2;
    if(a<0)a=0;
    if(a>192)a=192;
    if(b<0)b=0;
    if(b>192)b=192;
    *first=(int32_t)a;*end=(int32_t)b;
}
static inline int64_t EspRes60AngleOrient_ceil(int64_t n,int64_t d) {
    return n>0?(n+d-1)/d:n/d;
}
static inline int EspRes60AngleOrient_visible(const EspRes60AngleOrient* o,int32_t lo,int32_t hi) {
    if(!o||lo<0||hi>255||hi<lo)return -1;
    int32_t first,end;
    EspRes60AngleOrient_range(o,lo,hi,&first,&end);
    for(unsigned x=(unsigned)first;x<(unsigned)end;++x){
        int64_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60AngleOrient_column(o,x,lo,hi,&n,&q,&u);
        if(hit<0)return -1;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return -1;
        /* Same integer depth convention as P42 column owner. */
        if(!wall||n/q<=wall)return 1;
    }
    return 0;
}
static inline int EspRes60AngleOrient_paint(uint16_t* fb,size_t bytes,
    const EspRes60AngleOrient* o,uint8_t viewZ,int xMin,int yMin,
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
    EspRes60AngleOrient_range(o,xMin,xMin+(int)width-1,&colFirst,&colEnd);
    for(unsigned x=(unsigned)colFirst;x<(unsigned)colEnd;++x){
        int64_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60AngleOrient_column(o,x,xMin,xMin+(int)width-1,&n,&q,&u);
        if(hit<0)return 0;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&n/q>wall){++st.occludedColumns;continue;}
        const int64_t scale=192*q;
        int32_t first=EspRes60AngleOrient_ceil(scale*(yMin-64+(int)viewZ)+95*n,2*n);
        int32_t end=EspRes60AngleOrient_ceil(scale*(yMin+(int)height-64+(int)viewZ)+95*n,2*n);
        if(first<0)first=0;
        if(end>96)end=96;
        const uint8_t* bits=mask+u*pitch;
        for(int32_t y=first;y<end;++y){
            const int64_t a=(y*2+1-96)*n;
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
static inline int EspRes60AngleTile_paint(uint16_t* fb,size_t bytes,
    const EspRes60AngleOrient* o,uint8_t viewZ,const uint8_t* texels,
    size_t texelBytes,const uint16_t* raw,EspRes60BillboardRaster* out) {
    EspRes60BillboardRaster st={0,0};
    if(!out)return 0;
    *out=st;
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!o||!texels||
       texelBytes!=2048U||!raw||viewZ>64U||
       o->dx< -4096||o->dx>4096||o->dy< -4096||o->dy>4096)return 0;
    int32_t colFirst,colEnd;
    EspRes60AngleOrient_range(o,0,63,&colFirst,&colEnd);
    for(unsigned x=(unsigned)colFirst;x<(unsigned)colEnd;++x){
        int64_t n,q;unsigned u;uint16_t wall;
        const int hit=EspRes60AngleOrient_column(o,x,0,63,&n,&q,&u);
        if(hit<0)return 0;
        if(!hit)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&n/q>wall){++st.occludedColumns;continue;}
        const int64_t scale=192*q;
        int32_t first=EspRes60AngleOrient_ceil(scale*((int)viewZ-64)+95*n,2*n);
        int32_t end=EspRes60AngleOrient_ceil(scale*(int)viewZ+95*n,2*n);
        if(first<0)first=0;
        if(end>96)end=96;
        for(int32_t y=first;y<end;++y){
            const int64_t a=(y*2+1-96)*n;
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
