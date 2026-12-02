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

/* P57: read-only farthest-first coverage of cardinal oriented parents.
 * Candidate tiles are clear cardinal neighbors at radius 1..3. Distance
 * to spawn, P53 witnesses and previously selected tiles spreads cameras.
 * Ties use lower tile index, independent of BSP enumeration order.
 * No bitmap, heap, movement, or permanent map owner. */
static inline unsigned EspRes60Coverage_distance(uint16_t a,uint16_t b) {
    int dx=(int)(a&31U)-(int)(b&31U),dy=(int)(a>>5)-(int)(b>>5);
    return (unsigned)((dx<0?-dx:dx)+(dy<0?-dy:dy));
}
static inline int EspRes60Coverage_plan(const EspMapRuntimeView* map,
    uint16_t spawnTile,const uint16_t* oldTiles,unsigned oldCount,
    uint16_t tiles[ESP_RES60_CROSS_TILE_LIMIT],unsigned* outCount) {
    static const int8_t offsets[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
    if(!outCount)return 0;
    *outCount=0;
    if(!map||map!=EspMapRuntime_view()||!tiles||!oldTiles||
       oldCount>ESP_RES60_CROSS_TILE_LIMIT||spawnTile>=1024U)return 0;
    for(unsigned i=0;i<oldCount;++i)if(oldTiles[i]>=1024U)return 0;
    unsigned count=0;
    while(count<ESP_RES60_CROSS_TILE_LIMIT){
        uint16_t best=1024U;
        unsigned bestScore=0;
        for(uint32_t i=0;i<map->mapSpriteCount;++i){
            EspMapSprite s;
            if(!EspMapRuntime_getMapSpriteBase(i,&s))return 0;
            if(s.info&0x24050000UL)continue; /* hidden, skipped, TILE, CROSS */
            const uint32_t orientation=s.info&0x00780000UL;
            if(orientation!=0x00080000UL&&orientation!=0x00100000UL&&
               orientation!=0x00200000UL&&orientation!=0x00400000UL)continue;
            if((s.info&511U)>=256U||s.x>=2048U||s.y>=2048U)return 0;
            const int px=(int)(s.x>>6),py=(int)(s.y>>6);
            for(unsigned radius=1;radius<=3U;++radius){
                for(unsigned k=0;k<4U;++k){
                    const int x=px+offsets[k][0]*(int)radius,y=py+offsets[k][1]*(int)radius;
                    if(x<0||x>=32||y<0||y>=32)continue;
                    const uint16_t tile=(uint16_t)(y*32+x);
                    unsigned score=EspRes60Coverage_distance(tile,spawnTile);
                    for(unsigned j=0;j<oldCount;++j){
                        unsigned d=EspRes60Coverage_distance(tile,oldTiles[j]);
                        if(d<score)score=d;
                    }
                    for(unsigned j=0;j<count;++j){
                        unsigned d=EspRes60Coverage_distance(tile,tiles[j]);
                        if(d<score)score=d;
                    }
                    if(!score||score<bestScore||(score==bestScore&&tile>=best))continue;
                    uint8_t flags=0;
                    if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
                    if(flags)continue;
                    best=tile;bestScore=score;
                }
            }
        }
        if(best>=1024U)break;
        tiles[count++]=best;
    }
    *outCount=count;
    return 1;
}
/* P59: Junction has no CROSS or oriented parents. Select distinct clear
 * cardinal neighbors of actual ordinary/additive parents instead. Same
 * bounded farthest-first policy; no movement or assertion of reachability.
 * A block-map read failure aborts the plan, never means "clear". */
static inline int EspRes60Junction_plan(const EspMapRuntimeView* map,
    uint16_t spawnTile,uint16_t tiles[ESP_RES60_CROSS_TILE_LIMIT],unsigned* outCount) {
    static const int8_t offsets[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
    if(!outCount)return 0;
    *outCount=0;
    if(!map||map!=EspMapRuntime_view()||!tiles||spawnTile>=1024U)return 0;
    unsigned count=0;
    while(count<ESP_RES60_CROSS_TILE_LIMIT){
        uint16_t best=1024U;
        unsigned bestScore=0;
        for(uint32_t i=0;i<map->mapSpriteCount;++i){
            EspMapSprite s;
            if(!EspMapRuntime_getMapSpriteBase(i,&s))return 0;
            const unsigned id=s.info&511U;
            if(id>=256U||(s.info&0x247d0000UL)||
               (id>=82U&&id<=90U&&!(id&1U)))continue;
            if(s.x>=2048U||s.y>=2048U)return 0;
            const int px=(int)(s.x>>6),py=(int)(s.y>>6);
            for(unsigned radius=1;radius<=3U;++radius){
                for(unsigned k=0;k<4U;++k){
                    const int x=px+offsets[k][0]*(int)radius,y=py+offsets[k][1]*(int)radius;
                    if(x<0||x>=32||y<0||y>=32)continue;
                    const uint16_t tile=(uint16_t)(y*32+x);
                    unsigned score=EspRes60Coverage_distance(tile,spawnTile);
                    for(unsigned j=0;j<count;++j){
                        unsigned d=EspRes60Coverage_distance(tile,tiles[j]);
                        if(d<score)score=d;
                    }
                    if(!score||score<bestScore||(score==bestScore&&tile>=best))continue;
                    uint8_t flags=0;
                    if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
                    if(flags)continue;
                    best=tile;bestScore=score;
                }
            }
        }
        if(best>=1024U)break;
        tiles[count++]=best;
    }
    *outCount=count;
    return 1;
}
/* P65: Items and Endgame are small BSPs, not ordinary sectors. Use
 * distinct clear cells within the raw line bounding box, with the full
 * 16-unit camera offset strictly inside it. Farthest-first, lower tile
 * wins ties, up to 8. This is diagnostic sampling, not walkability or
 * proof that a rectangle is an interior polygon. Render guards still
 * reject missing geometry. No heap, bitmap, or new resident owner. */
static inline int EspRes60Small_plan(const EspMapRuntimeView* map,
    uint16_t spawnTile,uint16_t tiles[ESP_RES60_CROSS_TILE_LIMIT],unsigned* outCount) {
    if(!outCount)return 0;
    *outCount=0;
    if(!map||map!=EspMapRuntime_view()||!tiles||spawnTile>=1024U||
       !map->lineCount||map->lineCount>28U)return 0;
    unsigned minX=2048U,minY=2048U,maxX=0U,maxY=0U;
    for(uint32_t i=0;i<map->lineCount;++i){
        EspMapLine l;
        if(!EspMapRuntime_getLineBase(i,&l)||l.x1>2048U||l.x2>2048U||
           l.y1>2048U||l.y2>2048U)return 0;
        if(l.x1<minX)minX=l.x1;
        if(l.x2<minX)minX=l.x2;
        if(l.y1<minY)minY=l.y1;
        if(l.y2<minY)minY=l.y2;
        if(l.x1>maxX)maxX=l.x1;
        if(l.x2>maxX)maxX=l.x2;
        if(l.y1>maxY)maxY=l.y1;
        if(l.y2>maxY)maxY=l.y2;
    }
    unsigned count=0;
    while(count<ESP_RES60_CROSS_TILE_LIMIT){
        uint16_t best=1024U;
        unsigned bestScore=0;
        for(uint16_t tile=0;tile<1024U;++tile){
            const unsigned x=(tile&31U)*64U+32U,y=(tile>>5U)*64U+32U;
            if(x-16U<=minX||x+16U>=maxX||y-16U<=minY||y+16U>=maxY)continue;
            unsigned score=EspRes60Coverage_distance(tile,spawnTile);
            for(unsigned j=0;j<count;++j){
                unsigned d=EspRes60Coverage_distance(tile,tiles[j]);
                if(d<score)score=d;
            }
            if(!score||score<bestScore||(score==bestScore&&tile>=best))continue;
            uint8_t flags=0;
            if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
            if(flags)continue;
            best=tile;bestScore=score;
        }
        if(best>=1024U)break;
        tiles[count++]=best;
    }
    *outCount=count;
    return 1;
}
#endif
