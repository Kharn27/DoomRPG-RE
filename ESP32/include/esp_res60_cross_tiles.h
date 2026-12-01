#ifndef ESP_RES60_CROSS_TILES_H
#define ESP_RES60_CROSS_TILES_H
#include "esp_map_runtime.h"

/* Diagnostic only: a bounded set of distinct clear BSP cells around the
 * actual static CROSS parents. No movement, topology owner or heap. */
#define ESP_RES60_CROSS_TILE_LIMIT 8U
static inline int EspRes60Cross_tileClear(uint16_t tile) {
    uint8_t flags=0;
    return tile<ESP_MAP_BLOCK_CELL_COUNT &&
        EspMapRuntime_getBlockCell(tile,&flags) && flags==0U;
}
static inline int EspRes60Cross_planTiles(const EspMapRuntimeView* map,
    uint16_t spawnTile,uint16_t tiles[ESP_RES60_CROSS_TILE_LIMIT],unsigned* outCount) {
    static const int8_t offsets[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
    unsigned count=0;
    if(!outCount)return 0;
    *outCount=0;
    if(!map||map!=EspMapRuntime_view()||!tiles||spawnTile>=1024U)return 0;
    for(uint32_t i=0;i<map->mapSpriteCount&&count<ESP_RES60_CROSS_TILE_LIMIT;++i){
        EspMapSprite s;
        if(!EspMapRuntime_getMapSpriteBase(i,&s))return 0;
        const unsigned id=s.info&511U;
        if(id<82U||id>90U||(id&1U)||
           (s.info&0x207d0000UL))continue; /* hidden, skipped, TILE, oriented */
        if(s.x>=2048U||s.y>=2048U)return 0;
        const int px=(int)(s.x>>6),py=(int)(s.y>>6);
        unsigned added=0;
        /* Prefer one horizontal and one vertical clear cell; if unavailable
         * use another direction or a farther clear cell. */
        for(unsigned radius=1;radius<=3U&&added<2U&&count<ESP_RES60_CROSS_TILE_LIMIT;++radius){
            for(unsigned k=0;k<4U&&added<2U&&count<ESP_RES60_CROSS_TILE_LIMIT;++k){
                const int x=px+offsets[k][0]*(int)radius,y=py+offsets[k][1]*(int)radius;
                if(x<0||x>=32||y<0||y>=32)continue;
                const uint16_t tile=(uint16_t)(y*32+x);
                uint8_t flags=0;
                if(tile==spawnTile)continue;
                if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
                if(flags!=0U)continue;
                unsigned j=0;
                while(j<count&&tiles[j]!=tile)++j;
                if(j<count)continue;
                tiles[count++]=tile;
                ++added;
            }
        }
    }
    *outCount=count;
    return 1;
}
#endif
