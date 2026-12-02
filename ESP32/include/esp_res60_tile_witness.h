#ifndef ESP_RES60_TILE_WITNESS_H
#define ESP_RES60_TILE_WITNESS_H
#include "esp_res60_cross_tiles.h"
#include "esp_res60_tile_raster.h"

/* P68: deterministic nearby clear-cell candidates, perpendicular to the
 * actual TILE plane. Two-sided parents may be viewed from either side.
 * Camera is 16 units behind cell center. Four-ray geometry witness is
 * conservative, not walkability or proof of visibility of the parent.
 * Real raster depth and frame subtraction remain the final authority. */
#define ESP_RES60_TILE_WITNESS_LIMIT 16U
typedef struct EspRes60TileWitness_s {
    uint16_t tile,score;
    uint8_t turn;
} EspRes60TileWitness;
static inline int EspRes60TileWitness_plan(const EspMapRuntimeView* map,
    const EspMapSprite* s,uint8_t spawnDirection,
    EspRes60TileWitness out[ESP_RES60_TILE_WITNESS_LIMIT],unsigned* outCount){
    if(!outCount)return 0;
    *outCount=0;
    if(!map||map!=EspMapRuntime_view()||!s||!out||
       !EspRes60Tile_poseSupported(s->info)||s->x>=2048U||s->y>=2048U||
       (spawnDirection&63U)||!map->lineCount)return 0;
    const int vertical=(s->info&0x00600000UL)!=0U;
    unsigned count=0;
    for(uint16_t tile=0;tile<1024U;++tile){
        const int x=(tile&31U)*64+32,y=(tile>>5U)*64+32;
        const int dx=(int)s->x-x,dy=(int)s->y-y;
        const int normal=vertical?dx:dy,side=vertical?dy:dx;
        const int depth=normal<0?-normal:normal,offset=side<0?-side:side;
        if(!depth||depth>256||offset>256||offset>depth+48)continue;
        const unsigned score=(unsigned)(depth+offset);
        const uint8_t angle=vertical?(normal>0?0U:128U):(normal>0?192U:64U);
        if(count==ESP_RES60_TILE_WITNESS_LIMIT&&
           (score>out[count-1].score||
            (score==out[count-1].score&&tile>=out[count-1].tile)))continue;
        uint8_t flags=0;
        if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
        if(flags)continue;
        const int walls=EspRes60Small_hasWalls(map,(unsigned)x,(unsigned)y);
        if(walls<0)return 0;
        if(!walls)continue;
        unsigned slot=count<ESP_RES60_TILE_WITNESS_LIMIT?count++:count-1;
        while(slot&&(score<out[slot-1].score||
              (score==out[slot-1].score&&tile<out[slot-1].tile))){
            out[slot]=out[slot-1];--slot;
        }
        out[slot].tile=tile;out[slot].score=(uint16_t)score;
        out[slot].turn=(uint8_t)((uint8_t)(angle-spawnDirection)/64U);
    }
    *outCount=count;return 1;
}
#endif
