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

/* P69: independent, read-only ray preflight for the bounded fallback.
 * Same cardinal pixel-center ray, near/far and ignored line flags as P3;
 * floor depth matches P55/P67 depth comparison. No depth-owner writes.
 * A clear cell with a wall behind the target on a sampled ray is a
 * valid positive candidate, even without P65's four-direction enclosure.
 * This is a static camera witness, never a movement/reachability claim. */
typedef struct EspRes60TileRaySearch_s {
    uint32_t clearCells,blockedCells,projected,occluded,openOnly,qualified;
} EspRes60TileRaySearch;
/* P70: expose nearest original line identity, with an explicit read view.
 * skipLine is only for diagnostic pose planning, never the rendered frame. */
typedef int (*EspRes60TileRayReader)(uint32_t,EspMapLine*);
static inline int EspRes60TileWitness_rayHit(const EspMapRuntimeView* map,
    int x,int y,uint8_t angle,unsigned column,EspRes60TileRayReader reader,
    uint32_t skipLine,uint16_t* depth,uint32_t* lineIndex){
    if(!map||!depth||!lineIndex||!reader||column>=192U||x<0||x>=2048||y<0||y>=2048||(angle&63U))return 0;
    *depth=0U;*lineIndex=UINT32_MAX;
    const int32_t k=(int32_t)column*2-191;
    int32_t rx=0,ry=0;
    switch(angle){
    case 0:rx=192;ry=k;break;
    case 64:rx=k;ry=-192;break;
    case 128:rx=-192;ry=-k;break;
    case 192:rx=-k;ry=192;break;
    default:return 0;
    }
    int64_t bestN=0,bestD=1;
    for(uint32_t i=0;i<map->lineCount;++i){
        EspMapLine l;
        if(!reader(i,&l)||l.x1>2048U||l.x2>2048U||
           l.y1>2048U||l.y2>2048U)return 0;
        if(i==skipLine||(l.flags&0x20000002UL))continue;
        const int64_t sx=(int32_t)l.x2-l.x1,sy=(int32_t)l.y2-l.y1;
        const int64_t vx=(int32_t)l.x1-x,vy=(int32_t)l.y1-y;
        int64_t den=rx*sy-ry*sx,num=vx*sy-vy*sx,u=vx*ry-vy*rx;
        if(den<0){den=-den;num=-num;u=-u;}
        if(!den||u<0||u>den||num*192<4*den||num*192>4096*den)continue;
        if(!bestN||num*bestD<bestN*den){bestN=num;bestD=den;*lineIndex=i;}
    }
    *depth=(uint16_t)(bestN*192/bestD);
    return 1;
}
static inline int EspRes60TileWitness_rayDepth(const EspMapRuntimeView* map,
    int x,int y,uint8_t angle,unsigned column,uint16_t* depth){
    uint32_t lineIndex;
    return EspRes60TileWitness_rayHit(map,x,y,angle,column,
        EspMapRuntime_getLineBase,UINT32_MAX,depth,&lineIndex);
}
typedef int (*EspRes60TileBlockerAudit)(uint32_t lineIndex,uint16_t tile,
    uint8_t turn,unsigned column,uint16_t wallDepth,uint32_t targetDepth,void* context);
static inline int EspRes60TileWitness_before(unsigned score,uint16_t tile,uint8_t turn,
    const EspRes60TileWitness* b){
    return score<b->score||(score==b->score&&
        (tile<b->tile||(tile==b->tile&&turn<b->turn)));
}
/* Search every clear block cell and all cardinal views. Five deterministic
 * columns across the projected TILE extent; the exact renderer remains
 * authoritative. A miss is NOT exhaustive per-pixel invisibility proof.
 * Limit 16 actual render attempts; periodically yield on the CYD. */
static inline int EspRes60TileWitness_fallbackWithAudit(const EspMapRuntimeView* map,
    const EspMapSprite* s,uint8_t spawnDirection,
    EspRes60TileWitness out[ESP_RES60_TILE_WITNESS_LIMIT],unsigned* outCount,
    EspRes60TileRaySearch* stats,void (*yieldFn)(void),
    EspRes60TileBlockerAudit audit,void* context){
    if(!outCount||!stats)return 0;
    *outCount=0;
    *stats=(EspRes60TileRaySearch){0,0,0,0,0,0};
    if(!map||map!=EspMapRuntime_view()||!s||!out||
       !EspRes60Tile_poseSupported(s->info)||s->x>=2048U||s->y>=2048U||
       (spawnDirection&63U)||!map->lineCount)return 0;
    static const int8_t ox[4]={-16,0,16,0},oy[4]={0,16,0,-16};
    unsigned count=0;
    for(uint16_t tile=0;tile<1024U;++tile){
        if(yieldFn&&!(tile&15U))yieldFn();
        uint8_t flags=0;
        if(!EspMapRuntime_getBlockCell(tile,&flags))return 0;
        if(flags){++stats->blockedCells;continue;}
        ++stats->clearCells;
        const int cx=(tile&31U)*64+32,cy=(tile>>5U)*64+32;
        const int dx=(int)s->x-cx,dy=(int)s->y-cy;
        const unsigned score=(unsigned)((dx<0?-dx:dx)+(dy<0?-dy:dy));
        for(unsigned a=0;a<4U;++a){
            const uint8_t angle=(uint8_t)(a*64U);
            const uint8_t turn=(uint8_t)((uint8_t)(angle-spawnDirection)/64U);
            const int x=cx+ox[a],y=cy+oy[a];
            EspRes60Orient o;
            if(!EspRes60Orient_basis((int)s->x-x,(int)s->y-y,angle,s->info,&o))return 0;
            int32_t first,end;
            EspRes60Orient_range(&o,0,63,&first,&end);
            if(end<=first)continue;
            int projected=0,open=0,qualified=0;
            /* No rank pruning of the preflight statistics. */
            for(unsigned k=0;k<5U&&!qualified;++k){
                const unsigned column=(unsigned)(first+(end-first-1)*(int)k/4);
                int32_t n,q;unsigned u;
                const int hit=EspRes60Orient_column(&o,column,0,63,&n,&q,&u);
                if(hit<0)return 0;
                if(!hit)continue;
                projected=1;
                uint16_t wall=0;uint32_t blocker;
                if(!EspRes60TileWitness_rayHit(map,x,y,angle,column,
                    EspMapRuntime_getLineBase,UINT32_MAX,&wall,&blocker))return 0;
                if(!wall){open=1;continue;}
                if(n/q<=wall)qualified=1;
                else if(audit&&!audit(blocker,tile,turn,column,wall,(uint32_t)(n/q),context))return 0;
            }
            if(!projected)continue;
            ++stats->projected;
            if(!qualified&&open){
                /* A wall on a different center ray also satisfies P3's
                 * nonempty geometry condition; keep the open target ray. */
                uint16_t wall=0;
                if(!EspRes60TileWitness_rayDepth(map,x,y,angle,95U,&wall))return 0;
                if(!wall&&!EspRes60TileWitness_rayDepth(map,x,y,angle,96U,&wall))return 0;
                qualified=wall!=0U;
            }
            if(!qualified){
                if(open)++stats->openOnly;else ++stats->occluded;
                continue;
            }
            ++stats->qualified;
            if(count==ESP_RES60_TILE_WITNESS_LIMIT&&
               !EspRes60TileWitness_before(score,tile,turn,&out[count-1]))continue;
            unsigned slot=count<ESP_RES60_TILE_WITNESS_LIMIT?count++:count-1;
            while(slot&&EspRes60TileWitness_before(score,tile,turn,&out[slot-1])){
                out[slot]=out[slot-1];--slot;
            }
            out[slot].tile=tile;out[slot].score=(uint16_t)score;out[slot].turn=turn;
        }
    }
    *outCount=count;return 1;
}
static inline int EspRes60TileWitness_fallback(const EspMapRuntimeView* map,
    const EspMapSprite* s,uint8_t spawnDirection,
    EspRes60TileWitness out[ESP_RES60_TILE_WITNESS_LIMIT],unsigned* outCount,
    EspRes60TileRaySearch* stats,void (*yieldFn)(void)){
    return EspRes60TileWitness_fallbackWithAudit(map,s,spawnDirection,
        out,outCount,stats,yieldFn,0,0);
}
#endif
