#ifndef ESP_RES60_BILLBOARD_RASTER_H
#define ESP_RES60_BILLBOARD_RASTER_H
#include <stdint.h>
#include <stddef.h>
#include "esp_res60_layout.h"
#include "esp_res60_wall_material.h"
#include "esp_native_sprite_mask.h"
/* Native 192-wide perspective matching the P3 ray convention, sampled at
 * pixel centers. 16-world-unit billboard bias matches legacy drawAt.
 * Conservative raw center depth is used for wall occlusion in this pilot. */
static inline int32_t EspRes60Billboard_floor192(int32_t n) {
    return n>=0 ? n/192 : -((-n+191)/192);
}
/* P46: invert the exact pixel-center source projection. The source
 * header stores inclusive x bounds in bytes. Return -1 on invalid depth
 * ownership, 0 if wholly outside/occluded, 1 if any column survives. */
static inline int32_t EspRes60Billboard_ceilDiv(int32_t n,int32_t d) {
    return n>0 ? (n+d-1)/d : n/d;
}
/* P47: share the inverse projection with the actual raster. Inputs
 * have already passed the respective bounds checks. No division per
 * rejected screen column, and no new persistent state. */
static inline void EspRes60Billboard_columnRange(int32_t d,int32_t side,
    int32_t xMin,int32_t xMax,int32_t* first,int32_t* end) {
    *first=EspRes60Billboard_ceilDiv(192*(xMin-32+side)+191*d,2*d);
    *end=EspRes60Billboard_ceilDiv(192*(xMax+1-32+side)+191*d,2*d);
    if(*first<0)*first=0;
    if(*first>(int32_t)ESP_RES60_WIDTH)*first=(int32_t)ESP_RES60_WIDTH;
    if(*end<0)*end=0;
    if(*end>(int32_t)ESP_RES60_WIDTH)*end=(int32_t)ESP_RES60_WIDTH;
}
static inline int EspRes60Billboard_visibleColumns(int32_t rawDepth,int32_t side,
    int32_t xMin,int32_t xMax) {
    if(rawDepth<20||rawDepth>4096||side< -4096||side>4096||
       xMin<0||xMax>255||xMax<xMin)return -1;
    int32_t first,end;
    EspRes60Billboard_columnRange(rawDepth-16,side,xMin,xMax,&first,&end);
    for(int32_t x=first;x<end;++x) {
        uint16_t wall;
        if(!EspRes60WallMaterial_depthAt((uint32_t)x,&wall))return -1;
        if(!wall||rawDepth<=(int32_t)wall)return 1;
    }
    return 0;
}
/* P50: exact inverse of the vertical pixel-center projection.
 * Half-open clipped range, retaining the original occluded-column count
 * even if no vertical sample can intersect the bitshape. */
static inline void EspRes60Billboard_rowRange(int32_t d,uint8_t viewZ,
    int32_t yMin,unsigned height,int32_t* first,int32_t* end) {
    *first=EspRes60Billboard_ceilDiv(192*(yMin-64+(int32_t)viewZ)+95*d,2*d);
    *end=EspRes60Billboard_ceilDiv(192*(yMin+(int32_t)height-64+(int32_t)viewZ)+95*d,2*d);
    if(*first<0)*first=0;
    if(*first>(int32_t)ESP_RES60_WORLD_ROWS)*first=(int32_t)ESP_RES60_WORLD_ROWS;
    if(*end<0)*end=0;
    if(*end>(int32_t)ESP_RES60_WORLD_ROWS)*end=(int32_t)ESP_RES60_WORLD_ROWS;
}
/* Legacy Render_renderSprite: even IDs 82..90 use the previous
 * resource and four translated billboards, in this enumeration order. */
static inline uint16_t EspRes60Cross_resource(uint16_t logical) {
    return (logical>=82U&&logical<=90U&&(logical&1U)==0U)
        ?(uint16_t)(logical-1U):logical;
}
static inline int EspRes60Cross_offset(unsigned copy,int* x,int* y) {
    if(!x||!y||copy>=4U)return 0;
    *x=copy==0U?16:copy==1U?-16:0;
    *y=copy==2U?16:copy==3U?-16:0;
    return 1;
}
typedef struct EspRes60BillboardRaster_s {
    uint32_t pixels,occludedColumns;
} EspRes60BillboardRaster;
/* P54: exactly the classic mode-7 packed RGB565 operation, including
 * its reduced channel precision. Not a generic saturating RGB blend. */
static inline uint16_t EspRes60Billboard_add(uint16_t source,uint16_t destination) {
    const uint32_t color=(uint32_t)(source&0xf7deU)+(destination&0xf7deU);
    const uint32_t carry=color&0x10820U;
    return (uint16_t)((color&0xf7deU)|(carry>>1)|(carry>>2)|(carry>>3));
}
static inline int EspRes60Billboard_paintMode(uint16_t* fb,size_t bytes,
    int32_t rawDepth,int32_t side,uint8_t viewZ,int xMin,int yMin,
    unsigned width,unsigned height,unsigned pitch,
    const uint8_t* mask,const uint16_t* prefix,const uint8_t* texels,
    uint32_t active,uint32_t packedBytes,const uint16_t* palette,
    int flip,unsigned mode,EspRes60BillboardRaster* out) {
    EspRes60BillboardRaster st={0,0};
    if(!out)return 0;
    *out=st;
    if((mode!=0U&&mode!=7U)||!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!mask||!prefix||!texels||!palette||
       rawDepth<20||rawDepth>4096||side< -4096||side>4096||viewZ>64||
       xMin<0||xMin>255||yMin<0||yMin>255||!width||width>64||!height||height>64||
       pitch!=(height+7U)/8U||!active||active>4096U||packedBytes!=(active+1U)/2U||
       prefix[0]!=0U||prefix[width]!=active)return 0;
    for(unsigned u=0;u<width;++u) {
        if(prefix[u+1U]!=prefix[u]+EspNativeSpriteMask_countColumn(mask+u*pitch,height))return 0;
    }
    const int32_t depth=rawDepth-16;
    /* P50: precompute only rows that actually intersect the shape. */
    int8_t sourceRows[ESP_RES60_WORLD_ROWS];
    int32_t rowFirst,rowEnd;
    EspRes60Billboard_rowRange(depth,viewZ,yMin,height,&rowFirst,&rowEnd);
    for(int32_t y=rowFirst;y<rowEnd;++y) {
        const int32_t v=64-(int32_t)viewZ+
            EspRes60Billboard_floor192((y*2+1-96)*depth)-yMin;
        sourceRows[y]=(int8_t)v;
    }
    int32_t first,end;
    EspRes60Billboard_columnRange(depth,side,xMin,xMin+(int32_t)width-1,&first,&end);
    for(unsigned x=(unsigned)first;x<(unsigned)end;++x) {
        const int32_t sourceX=32+EspRes60Billboard_floor192(
            ((int32_t)x*2+1-192)*depth-192*side)-xMin;
        uint16_t wall;
        if(sourceX<0||sourceX>=(int32_t)width)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&rawDepth>(int32_t)wall){++st.occludedColumns;continue;}
        const unsigned u=flip?width-1U-(unsigned)sourceX:(unsigned)sourceX;
        const uint8_t* bits=mask+u*pitch;
        for(unsigned y=(unsigned)rowFirst;y<(unsigned)rowEnd;++y) {
            const int32_t v=sourceRows[y];
            if(v<0||v>=(int32_t)height||!(bits[(unsigned)v>>3U]&(1U<<((unsigned)v&7U))))continue;
            const uint32_t ix=prefix[u]+EspNativeSpriteMask_countColumn(bits,(unsigned)v);
            if(ix>=active||ix/2U>=packedBytes)return 0;
            const uint8_t nibble=(uint8_t)((texels[ix/2U]>>((ix&1U)*4U))&15U);
            uint16_t* dst=&fb[((size_t)ESP_RES60_WORLD_Y+y)*ESP_RES60_WIDTH+x];
            *dst=mode==7U?EspRes60Billboard_add(palette[nibble],*dst):palette[nibble];
            ++st.pixels;
        }
    }
    *out=st;
    return 1;
}
static inline int EspRes60Billboard_paint(uint16_t* fb,size_t bytes,
    int32_t rawDepth,int32_t side,uint8_t viewZ,int xMin,int yMin,
    unsigned width,unsigned height,unsigned pitch,
    const uint8_t* mask,const uint16_t* prefix,const uint8_t* texels,
    uint32_t active,uint32_t packedBytes,const uint16_t* palette,
    int flip,EspRes60BillboardRaster* out) {
    return EspRes60Billboard_paintMode(fb,bytes,rawDepth,side,viewZ,xMin,yMin,
        width,height,pitch,mask,prefix,texels,active,packedBytes,palette,flip,0U,out);
}
#endif
