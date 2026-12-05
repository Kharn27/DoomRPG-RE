#ifndef ESP_RES60_TILE_AUDIT_H
#define ESP_RES60_TILE_AUDIT_H
#include "esp_map_runtime.h"
/* Immutable source classification; CROSS logical IDs precede TILE in
 * legacy resource loading, but TILE precedes CROSS at rendering. */
typedef struct EspRes60TileAudit_s {
    uint32_t total, flagged, hidden, skipped, active, mapped, crossConflict;
} EspRes60TileAudit;
typedef int (*EspRes60TileAuditVisit)(uint32_t index,const EspMapSprite* s,
    int crossConflict,void* context);
static inline int EspRes60TileAudit_scan(const EspMapRuntimeView* map,
    EspRes60TileAuditVisit visit,void* context,EspRes60TileAudit* out) {
    EspRes60TileAudit st={0};
    if(!out)return 0;
    *out=st;
    if(!map||map!=EspMapRuntime_view()||!visit||
       (uint64_t)map->mapSpriteCount*ESP_MAP_SPRITE_RECORD_BYTES!=map->mapSpriteBytes)return 0;
    for(uint32_t i=0;i<map->mapSpriteCount;++i){
        EspMapSprite s;
        if(!EspMapRuntime_getMapSpriteBase(i,&s))return 0;
        ++st.total;
        if(!(s.info&0x00040000UL))continue;
        ++st.flagged;
        if(s.info&0x00010000UL){++st.hidden;continue;}
        if(s.info&0x20000000UL){++st.skipped;continue;}
        if(s.x>=2048U||s.y>=2048U)return 0;
        ++st.active;
        const unsigned logical=s.info&511U;
        const int conflict=(logical>=82U&&logical<=90U&&!(logical&1U))||
            (s.info&0x04000000UL)!=0U;
        if(conflict)++st.crossConflict;
        else {
            if(logical>=256U||!EspMapRuntime_textureRequired(logical))return 0;
            ++st.mapped;
        }
        if(!visit(i,&s,conflict,context))return 0;
    }
    if(st.total!=map->mapSpriteCount||st.flagged!=st.hidden+st.skipped+st.active||
       st.active!=st.mapped+st.crossConflict)return 0;
    *out=st;
    return 1;
}
#endif
