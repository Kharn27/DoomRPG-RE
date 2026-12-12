#include "esp_res60_sprite_probe.h"
#if DOOMRPG_RES60_P42_SPRITE_DEPTH
#include <string.h>
#include "esp_res60_wall_material.h"
#include "esp_native_sprite_visual_legacy.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_res60_angle_geometry.h"
#include "esp_native_trig.h"
#endif

/* Original sprite info bits from the native visual renderer. */
#define P42_HIDDEN 0x00010000UL
#define P42_SKIP 0x20000000UL
#define P42_DEFER (0x00040000UL | 0x04000000UL | 0x00780000UL)
static uint32_t hashWord(uint32_t h,uint32_t word) {
    for(unsigned i=0;i<4U;++i) {
        h=(h^(uint8_t)word)*16777619U;
        word>>=8U;
    }
    return h;
}
int EspRes60SpriteProbe_measure(const EspMapRuntimeView* runtime,
    const EspRes60PreviewCamera* camera,uint32_t expectedDepthColumns,
    EspRes60SpriteProbeStats* out) {
    EspRes60SpriteProbeStats st={0};
    if(!out)return 0;
    memset(out,0,sizeof(*out));
    if(!runtime || !camera || !EspMapRuntime_isLoaded() ||
       EspMapRuntime_view()!=runtime || camera->worldX>=2048U ||
       camera->worldY>=2048U ||
#if !defined(DOOMRPG_RES60_LIVE_PRIME) || !DOOMRPG_RES60_LIVE_PRIME
       (camera->angle&63U) ||
#endif
       expectedDepthColumns>ESP_RES60_WIDTH ||
       runtime->mapSpriteCount>UINT16_MAX ||
       (uint64_t)runtime->mapSpriteCount*5U!=runtime->mapSpriteBytes)return 0;
    st.depthFNV=st.spriteFNV=2166136261U;
    for(uint32_t x=0;x<ESP_RES60_WIDTH;++x) {
        uint16_t d;
        if(!EspRes60WallMaterial_depthAt(x,&d))return 0;
        if(d)++st.depthColumns;
        st.depthFNV=hashWord(st.depthFNV,d);
    }
    if(st.depthColumns!=expectedDepthColumns)return 0;
    for(uint32_t i=0;i<runtime->mapSpriteCount;++i) {
        EspMapSprite sprite;
        int sx,sy;
        int32_t depth=0,side=0;
        uint32_t col=UINT32_MAX,kind;
        uint16_t wall=0;
        if(!EspMapRuntime_getMapSpriteBase(i,&sprite))return 0;
        ++st.total;
        EspNativeSpriteVisual_coordinates(sprite.x,sprite.y,sprite.info,&sx,&sy);
        const int32_t dx=sx-(int32_t)camera->worldX;
        const int32_t dy=sy-(int32_t)camera->worldY;
        switch(camera->angle) {
        case 0: depth=dx;side=dy;break;
        case 64: depth=-dy;side=dx;break;
        case 128: depth=-dx;side=-dy;break;
        case 192: depth=dy;side=-dx;break;
        default:
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        {
            EspRes60AngleBasis b;
            int64_t d,s,q;
            if(!EspRes60Angle_basis(EspNativeTrig_view(),camera->angle,&b)||
               !EspRes60Angle_project(&b,dx,dy,&d,&s,&q))return 0;
            depth=(int32_t)(d/q);side=(int32_t)(s/q);
            break;
        }
#else
            return 0;
#endif
        }
        if(sprite.info&P42_HIDDEN) {++st.hidden;kind=1;}
        else if(sprite.info&P42_SKIP) {++st.skipped;kind=2;}
        else if(sprite.info&P42_DEFER) {++st.deferred;kind=3;}
        else if(depth<4) {++st.near;kind=4;}
        else if(side< -depth || side>=depth) {++st.offscreen;kind=5;}
        else {
            /* Same 192-wide cardinal camera convention as P3 rayForColumn.
             * This bins only the sprite center; not a clipped billboard. */
            col=(uint32_t)((side+depth)*(int32_t)(ESP_RES60_WIDTH/2U)/depth);
            if(!EspRes60WallMaterial_depthAt(col,&wall))return 0;
            if(wall && depth>(int32_t)wall) {++st.centerBehind;kind=6;}
            else {++st.centerFront;kind=7;}
        }
        st.spriteFNV=hashWord(st.spriteFNV,i);
        st.spriteFNV=hashWord(st.spriteFNV,sprite.info);
        st.spriteFNV=hashWord(st.spriteFNV,(uint32_t)sx);
        st.spriteFNV=hashWord(st.spriteFNV,(uint32_t)sy);
        st.spriteFNV=hashWord(st.spriteFNV,(uint32_t)depth);
        st.spriteFNV=hashWord(st.spriteFNV,(uint32_t)side);
        st.spriteFNV=hashWord(st.spriteFNV,col);
        st.spriteFNV=hashWord(st.spriteFNV,wall);
        st.spriteFNV=hashWord(st.spriteFNV,kind);
    }
    if(st.total!=runtime->mapSpriteCount ||
       st.hidden+st.skipped+st.deferred+st.near+st.offscreen+
       st.centerFront+st.centerBehind!=st.total)return 0;
    *out=st;
    return 1;
}
#endif
