#ifndef ESP_RES60_SPRITE_DEPTH_BLOCKS_H
#define ESP_RES60_SPRITE_DEPTH_BLOCKS_H
#include "esp_res60_billboard_raster.h"

/* Exact existential wall-depth query for camera-facing billboard admission.
 * A zero wall means unbounded visibility; encode it as 4096 (the largest
 * legal billboard depth). One maximum per 8 columns, 48 bytes frame-local.
 * Full blocks need no depthAt calls; partial blocks retain the old predicate.
 * Build only from a fully published, validated immutable wall plan.
 * Oriented/TILE planes have varying depth and must NOT use this query. */
#define ESP_RES60_DEPTH_BLOCK_WIDTH 8U
typedef struct EspRes60SpriteDepthBlocks_s {
    uint16_t maxDepth[ESP_RES60_WIDTH/ESP_RES60_DEPTH_BLOCK_WIDTH];
} EspRes60SpriteDepthBlocks;
static inline int EspRes60SpriteDepthBlocks_build(EspRes60SpriteDepthBlocks* blocks) {
    if(!blocks)return 0;
    for(unsigned b=0;b<ESP_RES60_WIDTH/ESP_RES60_DEPTH_BLOCK_WIDTH;++b){
        uint16_t maximum=0;
        for(unsigned k=0;k<ESP_RES60_DEPTH_BLOCK_WIDTH;++k){
            uint16_t wall;
            if(!EspRes60WallMaterial_depthAt(b*ESP_RES60_DEPTH_BLOCK_WIDTH+k,&wall) ||
               wall>4096U)return 0;
            if(!wall)wall=4096U;
            if(wall>maximum)maximum=wall;
        }
        blocks->maxDepth[b]=maximum;
    }
    return 1;
}
static inline int EspRes60SpriteDepthBlocks_visible(const EspRes60SpriteDepthBlocks* blocks,
    int32_t rawDepth,int32_t side,int32_t xMin,int32_t xMax) {
    if(!blocks||rawDepth<20||rawDepth>4096||side< -4096||side>4096||
       xMin<0||xMax>255||xMax<xMin)return -1;
    int32_t first,end;
    EspRes60Billboard_columnRange(rawDepth-16,side,xMin,xMax,&first,&end);
    unsigned x=(unsigned)first;
    while(x<(unsigned)end){
        const unsigned block=x/ESP_RES60_DEPTH_BLOCK_WIDTH;
        unsigned limit=(block+1U)*ESP_RES60_DEPTH_BLOCK_WIDTH;
        if(limit>(unsigned)end)limit=(unsigned)end;
        if((uint32_t)rawDepth<=blocks->maxDepth[block]){
            if(x%ESP_RES60_DEPTH_BLOCK_WIDTH==0U &&
               limit-x==ESP_RES60_DEPTH_BLOCK_WIDTH)return 1;
            for(;x<limit;++x){
                uint16_t wall;
                if(!EspRes60WallMaterial_depthAt(x,&wall))return -1;
                if(!wall||rawDepth<=(int32_t)wall)return 1;
            }
        }
        x=limit;
    }
    return 0;
}
#endif
