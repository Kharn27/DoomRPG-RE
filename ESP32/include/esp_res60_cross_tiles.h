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
/* P65c: prove a real renderable center-adjacent ray in each cardinal
 * orientation, using the same two middle pixel rays as P3. A raw AABB
 * can contain exterior gaps between separate rooms. This is a geometric
 * witness contract, not a walkability or general enclosure proof. */
static inline int EspRes60Small_hasWalls(const EspMapRuntimeView* map,unsigned x,unsigned y) {
    static const int16_t rx[4][2]={{192,192},{-1,1},{-192,-192},{1,-1}};
    static const int16_t ry[4][2]={{-1,1},{-192,-192},{1,-1},{192,192}};
    static const int8_t ox[4]={-16,0,16,0},oy[4]={0,16,0,-16};
    unsigned hits=0;
    for(uint32_t i=0;i<map->lineCount;++i){
        EspMapLine l;
        if(!EspMapRuntime_getLineBase(i,&l)||l.x1>2048U||l.x2>2048U||
           l.y1>2048U||l.y2>2048U)return -1;
        if(l.flags&0x20000002UL)continue; /* same non-wall spans as P3 */
        const int64_t sx=(int32_t)l.x2-l.x1,sy=(int32_t)l.y2-l.y1;
        for(unsigned d=0;d<4U;++d){
            if(hits&(1U<<d))continue;
            const int64_t vx=(int32_t)l.x1-(int32_t)x-ox[d];
            const int64_t vy=(int32_t)l.y1-(int32_t)y-oy[d];
            for(unsigned k=0;k<2U;++k){
                int64_t den=rx[d][k]*sy-ry[d][k]*sx;
                int64_t num=vx*sy-vy*sx,u=vx*ry[d][k]-vy*rx[d][k];
                if(den<0){den=-den;num=-num;u=-u;}
                /* Hit beyond tile center (16), not a wall between the
                 * camera offset and center; original far limit retained. */
                if(den&&u>=0&&u<=den&&num*192>16*den&&num*192<=4096*den){
                    hits|=1U<<d;break;
                }
            }
        }
    }
    return hits==15U;
}
/* P65c: retain P65 AABB, clear-cell, cardinal offsets and farthest-first
 * bounds, additionally require four independent positive wall witnesses.
 * No heap, bitmap or new resident owner; full frame guards unchanged. */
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
            const int walls=EspRes60Small_hasWalls(map,x,y);
            if(walls<0)return 0;
            if(!walls)continue;
            best=tile;bestScore=score;
        }
        if(best>=1024U)break;
        tiles[count++]=best;
    }
    *outCount=count;
    return 1;
}
#endif
