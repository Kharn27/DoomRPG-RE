#!/usr/bin/env python3
from pathlib import Path
import configparser
import re
import subprocess
import tempfile
esp=Path(__file__).resolve().parents[1]
cfg=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(";",))
assert cfg.read(esp/"platformio.ini")
flags=["-D"+f for f in re.findall(r"-D\s+(DOOMRPG_RES60_[A-Z0-9_]+=1)",cfg["env:esp32-cyd-res60"]["build_flags"])]
h=r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_res60_billboard_raster.h"
#include "esp_res60_sprite_depth_blocks.h"
#include "esp_res60_billboard_queue.h"
#include "esp_res60_tile_audit.h"
#include "esp_res60_tile_raster.h"
#include "esp_res60_oriented_raster.h"
#include "esp_res60_cross_tiles.h"
#include "esp_res60_tile_witness.h"
static EspMapRuntimeView tileMap;
static EspMapSprite tileSprites[5];
static uint8_t tileFlags[1024];
static int tileFault;
static EspMapLine tileLines[8];
static int lineFault;
static int spriteFault,missingTexture;
int EspMapRuntime_textureRequired(uint32_t id){return !missingTexture&&id==12U;}
int EspMapRuntime_getLineBase(uint32_t i,EspMapLine* l){
    if(i>=tileMap.lineCount||i>=8U||!l||lineFault)return 0;
    *l=tileLines[i];return 1;
}
const EspMapRuntimeView* EspMapRuntime_view(void){return &tileMap;}
int EspMapRuntime_getMapSpriteBase(uint32_t i,EspMapSprite* s){
    if(i>=tileMap.mapSpriteCount||i>=5U||!s||spriteFault)return 0;
    *s=tileSprites[i];return 1;
}
int EspMapRuntime_getBlockCell(uint32_t i,uint8_t* f){
    if(i>=1024U||!f||tileFault)return 0;
    *f=tileFlags[i];return 1;
}
static int visitTile(uint32_t i,const EspMapSprite* s,int conflict,void* ctx){
    unsigned* visits=(unsigned*)ctx;
    assert((i==0&&s->info==0x000c000cUL&&!conflict)||
           (i==3&&(s->info&511U)==82U&&conflict));
    ++*visits;return 1;
}
static void tileAuditTest(void){
    EspRes60TileAudit st;unsigned visits=0;
    tileMap.mapSpriteCount=5;tileMap.mapSpriteBytes=25;
    tileSprites[0]=(EspMapSprite){32,32,0x000c000cUL};
    tileSprites[1]=(EspMapSprite){32,32,0x0005000cUL};
    tileSprites[2]=(EspMapSprite){32,32,0x2004000cUL};
    tileSprites[3]=(EspMapSprite){32,32,0x00040052UL};
    tileSprites[4]=(EspMapSprite){32,32,12U};
    assert(EspRes60TileAudit_scan(&tileMap,visitTile,&visits,&st));
    assert(st.total==5&&st.flagged==4&&st.active==2&&st.hidden==1&&
        st.skipped==1&&st.mapped==1&&st.crossConflict==1&&visits==2);
    missingTexture=1;assert(!EspRes60TileAudit_scan(&tileMap,visitTile,&visits,&st)&&!st.active);
    missingTexture=0;spriteFault=1;
    assert(!EspRes60TileAudit_scan(&tileMap,visitTile,&visits,&st)&&!st.active);
    spriteFault=0;tileMap.mapSpriteBytes=24;
    assert(!EspRes60TileAudit_scan(&tileMap,visitTile,&visits,&st)&&!st.active);
    tileMap.mapSpriteBytes=25;tileSprites[0].x=2048;
    assert(!EspRes60TileAudit_scan(&tileMap,visitTile,&visits,&st)&&!st.active);
    puts("RES60-P66 TILE AUDIT C11 PASS");
}
static void tilePlanTest(void){
    uint16_t tiles[8],again[8];unsigned n=0,m=0;
    tileMap.mapSpriteCount=5;
    tileSprites[0]=(EspMapSprite){32,32,82};
    tileSprites[1]=(EspMapSprite){32,32,84};
    tileSprites[2]=(EspMapSprite){2016,2016,86};
    tileSprites[3]=(EspMapSprite){1024,1024,88|0x10000U};
    tileSprites[4]=(EspMapSprite){512,512,90|0x80000U};
    memset(tileFlags,0,sizeof(tileFlags));tileFlags[1]=1; /* blocked +X */
    assert(EspRes60Cross_planTiles(&tileMap,32,tiles,&n)&&n==6);
    assert(EspRes60Cross_planTiles(&tileMap,32,again,&m)&&n==m);
    assert(!memcmp(tiles,again,n*sizeof(uint16_t)));
    for(unsigned i=0;i<n;++i){
        assert(tiles[i]!=32&&tiles[i]!=1&&EspRes60Cross_tileClear(tiles[i]));
        for(unsigned j=0;j<i;++j)assert(tiles[i]!=tiles[j]);
    }
    memset(tileFlags,1,sizeof(tileFlags));
    assert(EspRes60Cross_planTiles(&tileMap,32,tiles,&n)&&n==0);
    tileFault=1;
    assert(!EspRes60Cross_planTiles(&tileMap,32,tiles,&n)&&n==0);
    assert(!EspRes60Cross_tileClear(0));tileFault=0;
}

static void coveragePlanTest(void){
    uint16_t tiles[8],again[8],old[2]={1,1022};
    unsigned n=0,m=0;
    tileMap.mapSpriteCount=5;
    tileSprites[0]=(EspMapSprite){32,32,12|0x80000U};
    tileSprites[1]=(EspMapSprite){2016,2016,13|0x100000U};
    tileSprites[2]=(EspMapSprite){32,32,12|0x80000U}; /* duplicate */
    tileSprites[3]=(EspMapSprite){1024,1024,12|0x90000U}; /* hidden */
    tileSprites[4]=(EspMapSprite){512,512,12|0x4080000U}; /* CROSS */
    memset(tileFlags,0,sizeof(tileFlags));tileFlags[2]=1;
    assert(EspRes60Coverage_plan(&tileMap,0,old,2,tiles,&n)&&n==8);
    assert(EspRes60Coverage_plan(&tileMap,0,old,2,again,&m)&&n==m);
    assert(!memcmp(tiles,again,n*sizeof(uint16_t)));
    EspMapSprite tmp=tileSprites[0];tileSprites[0]=tileSprites[1];tileSprites[1]=tmp;
    assert(EspRes60Coverage_plan(&tileMap,0,old,2,again,&m)&&n==m);
    assert(!memcmp(tiles,again,n*sizeof(uint16_t)));
    unsigned nearA=0,nearB=0;
    for(unsigned i=0;i<n;++i){
        assert(tiles[i]!=0&&tiles[i]!=1&&tiles[i]!=2&&tiles[i]!=1022);
        assert(EspRes60Cross_tileClear(tiles[i]));
        const unsigned a=EspRes60Coverage_distance(tiles[i],0);
        const unsigned b=EspRes60Coverage_distance(tiles[i],1023);
        assert((a>=1&&a<=3)||(b>=1&&b<=3));
        if(a<=3)++nearA;
        if(b<=3)++nearB;
        for(unsigned j=0;j<i;++j)assert(tiles[i]!=tiles[j]);
    }
    assert(nearA>0&&nearB>0);
    memset(tileFlags,1,sizeof(tileFlags));
    assert(EspRes60Coverage_plan(&tileMap,0,old,2,tiles,&n)&&n==0);
    tileFault=1;
    assert(!EspRes60Coverage_plan(&tileMap,0,old,2,tiles,&n)&&n==0);
    tileFault=0;
    assert(!EspRes60Coverage_plan(&tileMap,1024,old,2,tiles,&n)&&n==0);
    printf("RES60-P57 COVERAGE PLANNER PASS\n");
}
static void junctionPlanTest(void){
    uint16_t tiles[8],again[8];unsigned n=0,m=0;
    tileMap.mapSpriteCount=5;
    tileSprites[0]=(EspMapSprite){32,32,12};
    tileSprites[1]=(EspMapSprite){2016,2016,13};
    tileSprites[2]=(EspMapSprite){32,32,12}; /* duplicate */
    tileSprites[3]=(EspMapSprite){1024,1024,12|0x80000U}; /* oriented */
    tileSprites[4]=(EspMapSprite){512,512,82}; /* legacy CROSS */
    memset(tileFlags,0,sizeof(tileFlags));tileFlags[1]=1;
    assert(EspRes60Junction_plan(&tileMap,0,tiles,&n)&&n==8);
    EspMapSprite tmp=tileSprites[0];tileSprites[0]=tileSprites[1];tileSprites[1]=tmp;
    assert(EspRes60Junction_plan(&tileMap,0,again,&m)&&n==m);
    assert(!memcmp(tiles,again,n*sizeof(uint16_t)));
    unsigned nearA=0,nearB=0;
    for(unsigned i=0;i<n;++i){
        assert(tiles[i]!=0&&tiles[i]!=1&&EspRes60Cross_tileClear(tiles[i]));
        const unsigned a=EspRes60Coverage_distance(tiles[i],0);
        const unsigned b=EspRes60Coverage_distance(tiles[i],1023);
        assert((a>=1&&a<=3)||(b>=1&&b<=3));
        if(a<=3)++nearA;
        if(b<=3)++nearB;
        for(unsigned j=0;j<i;++j)assert(tiles[i]!=tiles[j]);
    }
    assert(nearA&&nearB);
    memset(tileFlags,1,sizeof(tileFlags));
    assert(EspRes60Junction_plan(&tileMap,0,tiles,&n)&&n==0);
    tileFault=1;
    assert(!EspRes60Junction_plan(&tileMap,0,tiles,&n)&&n==0);
    tileFault=0;
    assert(!EspRes60Junction_plan(&tileMap,1024,tiles,&n)&&n==0);
    tileSprites[0].x=2048U;
    assert(!EspRes60Junction_plan(&tileMap,0,tiles,&n)&&n==0);
    puts("RES60-P59 JUNCTION PLANNER PASS");
}
static void smallPlanTest(void){
    uint16_t tiles[8],again[8];unsigned n=0,m=0;
    tileMap.lineCount=4;
    tileLines[0]=(EspMapLine){64,64,256,64,0,0};
    tileLines[1]=(EspMapLine){256,64,256,192,0,0};
    tileLines[2]=(EspMapLine){256,192,64,192,0,0};
    tileLines[3]=(EspMapLine){64,192,64,64,0,0};
    memset(tileFlags,0,sizeof(tileFlags));tileFlags[34]=1;
    assert(EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==4);
    assert(EspRes60Small_plan(&tileMap,33,again,&m)&&n==m);
    assert(!memcmp(tiles,again,n*sizeof(uint16_t)));
    for(unsigned i=0;i<n;++i){
        assert(tiles[i]==35||tiles[i]==65||tiles[i]==66||tiles[i]==67);
        for(unsigned j=0;j<i;++j)assert(tiles[i]!=tiles[j]);
    }
    memset(tileFlags,1,sizeof(tileFlags));
    assert(EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==0);
    tileFault=1;
    assert(!EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==0);
    tileFault=0;lineFault=1;
    assert(!EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==0);
    lineFault=0;
    /* Two rooms separated along X: AABB includes a large exterior gap. */
    tileMap.lineCount=8;
    tileLines[4]=(EspMapLine){512,64,704,64,0,0};
    tileLines[5]=(EspMapLine){704,64,704,192,0,0};
    tileLines[6]=(EspMapLine){704,192,512,192,0,0};
    tileLines[7]=(EspMapLine){512,192,512,64,0,0};
    memset(tileFlags,0,sizeof(tileFlags));
    assert(!EspRes60Small_hasWalls(&tileMap,352,96));
    assert(EspRes60Small_hasWalls(&tileMap,96,96)==1);
    assert(EspRes60Small_hasWalls(&tileMap,544,96)==1);
    assert(EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==8);
    for(unsigned i=0;i<n;++i){
        unsigned tx=tiles[i]&31U;
        assert((tx>=1&&tx<=3)||(tx>=8&&tx<=10));
    }
    tileMap.lineCount=29;
    assert(!EspRes60Small_plan(&tileMap,33,tiles,&n)&&n==0);
    puts("RES60-P65 SMALL MAP PLANNER PASS");
}
static void tileWitnessTest(void){
    EspRes60TileWitness a[ESP_RES60_TILE_WITNESS_LIMIT],b[ESP_RES60_TILE_WITNESS_LIMIT];
    unsigned n=0,m=0;
    EspMapSprite s={192,128,0x08260011UL};
    tileMap.lineCount=4;
    tileLines[0]=(EspMapLine){64,64,256,64,0,0};
    tileLines[1]=(EspMapLine){256,64,256,192,0,0};
    tileLines[2]=(EspMapLine){256,192,64,192,0,0};
    tileLines[3]=(EspMapLine){64,192,64,64,0,0};
    memset(tileFlags,0,sizeof(tileFlags));
    assert(EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&n==6);
    assert(EspRes60TileWitness_plan(&tileMap,&s,64,b,&m)&&n==m);
    assert(a[0].tile==34&&a[0].turn==3&&a[0].score==64);
    for(unsigned i=0;i<n;++i){
        assert(a[i].tile==b[i].tile&&a[i].turn==b[i].turn&&a[i].score==b[i].score);
        assert(a[i].turn==3||a[i].turn==1);
        assert((a[i].tile&31U)>=1&&(a[i].tile&31U)<=3);
        if(i)assert(a[i-1].score<a[i].score||
            (a[i-1].score==a[i].score&&a[i-1].tile<a[i].tile));
    }
    tileFlags[34]=1;
    assert(EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&n==5&&a[0].tile!=34);
    tileFault=1;
    assert(!EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&!n);
    tileFault=0;lineFault=1;
    assert(!EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&!n);
    lineFault=0;
    assert(!EspRes60TileWitness_plan(&tileMap,&s,1,a,&n)&&!n);
    s.info=0x88260011UL;
    assert(!EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&!n);
    puts("RES60-P68 TILE WITNESS C11 PASS");
}
static int witnessBlocker(uint32_t index,uint16_t tile,uint8_t turn,unsigned column,
    uint16_t wall,uint32_t target,void* context){
    unsigned* count=(unsigned*)context;
    /* The same vertical blocker is visible from both perpendicular and
     * oblique cardinal views. Do not assert a single camera orientation. */
    assert(index==1U&&tile==34U&&turn<4U&&column<192U&&wall<target);
    static const int8_t ox[4]={-16,0,16,0},oy[4]={0,16,0,-16};
    const uint8_t angle=(uint8_t)(64U+turn*64U);
    uint16_t replay=0;
    assert(EspRes60TileWitness_rayDepth(&tileMap,
        160+ox[angle/64U],96+oy[angle/64U],angle,column,&replay)&&replay==wall);
    ++*count;return 1;
}
static int rejectBlocker(uint32_t index,uint16_t tile,uint8_t turn,unsigned column,
    uint16_t wall,uint32_t target,void* context){
    (void)index;(void)tile;(void)turn;(void)column;(void)wall;(void)target;(void)context;
    return 0;
}
static void tileRayWitnessTest(void){
    EspRes60TileWitness a[ESP_RES60_TILE_WITNESS_LIMIT];
    EspRes60TileRaySearch stats;
    unsigned n=0;
    uint16_t depth=0;
    const EspMapSprite s={192,128,0x08260011UL};
    /* A forward wall and no four-direction enclosure. */
    tileMap.lineCount=1;
    tileLines[0]=(EspMapLine){256,64,256,192,0,0};
    memset(tileFlags,1,sizeof(tileFlags));tileFlags[34]=0;
    assert(EspRes60TileWitness_plan(&tileMap,&s,64,a,&n)&&n==0);
    assert(EspRes60TileWitness_rayDepth(&tileMap,144,96,0,95,&depth)&&depth==112);
    assert(EspRes60TileWitness_fallback(&tileMap,&s,64,a,&n,&stats,NULL));
    assert(n>0&&n<=4&&stats.clearCells==1&&stats.blockedCells==1023&&stats.qualified==n);
    int forward=0;
    for(unsigned i=0;i<n;++i){
        assert(a[i].tile==34);
        if(a[i].turn==3)forward=1;
    }
    assert(forward);
    /* Closer wall must not be discarded. Skipped sprite-span is not a wall. */
    tileMap.lineCount=2;
    tileLines[1]=(EspMapLine){176,64,176,192,0,0};
    assert(EspRes60TileWitness_rayDepth(&tileMap,144,96,0,95,&depth)&&depth==32);
    uint32_t lineIndex=UINT32_MAX;
    assert(EspRes60TileWitness_rayHit(&tileMap,144,96,0,95,EspMapRuntime_getLineBase,
        UINT32_MAX,&depth,&lineIndex)&&depth==32&&lineIndex==1);
    assert(EspRes60TileWitness_rayHit(&tileMap,144,96,0,95,EspMapRuntime_getLineBase,
        1,&depth,&lineIndex)&&depth==112&&lineIndex==0);
    tileLines[1].flags=2;
    assert(EspRes60TileWitness_rayDepth(&tileMap,144,96,0,95,&depth)&&depth==112);
    tileLines[1].flags=0;
    assert(EspRes60TileWitness_fallback(&tileMap,&s,64,a,&n,&stats,NULL));
    assert(stats.occluded>0);
    for(unsigned i=0;i<n;++i)assert(a[i].turn!=3);
    unsigned blockerCount=0;
    assert(EspRes60TileWitness_fallbackWithAudit(&tileMap,&s,64,a,&n,&stats,NULL,
        witnessBlocker,&blockerCount)&&blockerCount>0);
    assert(!EspRes60TileWitness_fallbackWithAudit(&tileMap,&s,64,a,&n,&stats,NULL,
        rejectBlocker,NULL)&&n==0);
    lineFault=1;
    assert(!EspRes60TileWitness_fallback(&tileMap,&s,64,a,&n,&stats,NULL)&&!n);
    lineFault=0;tileFault=1;
    assert(!EspRes60TileWitness_fallback(&tileMap,&s,64,a,&n,&stats,NULL)&&!n);
    tileFault=0;
    puts("RES60-P69 TILE RAY WITNESS C11 PASS");
}
static void batchQueueTest(void){
    Res60BillboardCandidate input[716],expected[716],q[64],cursor={0};
    unsigned total=0;
    for(unsigned i=0;i<179;++i)for(unsigned k=0;k<4;++k){
        Res60BillboardCandidate a={(uint16_t)i,(uint16_t)(20+(i*31U+k*13U)%19U),
            (int16_t)i,(uint8_t)((k<<1U)|(i&1U))};
        input[total]=expected[total]=a;++total;
    }
    /* Independent full stable insertion sort over all candidates. */
    for(unsigned i=1;i<total;++i){
        Res60BillboardCandidate a=expected[i];unsigned j=i;
        while(j&&expected[j-1].depth<a.depth){expected[j]=expected[j-1];--j;}
        expected[j]=a;
    }
    const unsigned sizes[]={0,1,63,64,65,134,179,716};
    for(unsigned t=0;t<sizeof(sizes)/sizeof(sizes[0]);++t){
        const unsigned limit=sizes[t];unsigned done=0,batches=0,pending,n;
        /* Recompute independent reference for this prefix. */
        for(unsigned i=0;i<limit;++i)expected[i]=input[i];
        for(unsigned i=1;i<limit;++i){
            Res60BillboardCandidate a=expected[i];unsigned j=i;
            while(j&&expected[j-1].depth<a.depth){expected[j]=expected[j-1];--j;}
            expected[j]=a;
        }
        do{
            n=pending=0;
            for(unsigned i=0;i<limit;++i)
                pending+=(unsigned)EspRes60Queue_offer(q,&n,input[i],batches!=0,cursor);
            assert(pending==limit-done&&n==(pending>64?64:pending));
            for(unsigned i=0;i<n;++i){
                Res60BillboardCandidate a=q[i],b=expected[done+i];
                assert(a.index==b.index&&a.depth==b.depth&&a.side==b.side&&a.edge==b.edge);
            }
            done+=n;if(n)cursor=q[n-1];++batches;
        }while(pending>n);
        assert(done==limit);
    }
    puts("RES60-P65C stable bounded queue 0/1/63/64/65/134/179/716 PASS");
}
static uint16_t frame[192U*144U+2U];
static uint16_t depths[192];
static unsigned depthCalls;
static int depthFault=-1;
int EspRes60WallMaterial_depthAt(uint32_t x,uint16_t* out){
    ++depthCalls;
    if(x>=192||!out||(int)x==depthFault)return 0;
    *out=depths[x];return 1;
}
static void depthBlocksTest(void){
    EspRes60SpriteDepthBlocks blocks;
    uint32_t seed=0x92a60U;
    unsigned long baseline=0,optimized=0;
    assert(sizeof(blocks)==48U);
    for(unsigned plan=0;plan<64U;++plan){
        for(unsigned x=0;x<192U;++x){
            seed=seed*1664525U+1013904223U;
            depths[x]=plan==0?0U:plan==1?20U:plan==2?4096U:
                (uint16_t)((seed>>16U)%4097U);
            if(plan%4U==3U)depths[x]=(x%13U==0U)?0U:70U;
        }
        depthCalls=0;
        assert(EspRes60SpriteDepthBlocks_build(&blocks)&&depthCalls==192U);
        optimized+=depthCalls;
        for(unsigned i=0;i<2048U;++i){
            seed=seed*1664525U+1013904223U;
            const int32_t d=20+(int32_t)(seed%4077U);
            seed=seed*1664525U+1013904223U;
            const int32_t side=(int32_t)(seed%8193U)-4096;
            seed=seed*1664525U+1013904223U;
            const int32_t lo=i%2U?(int32_t)(seed%256U):0;
            int32_t hi=i%2U?lo+(int32_t)((seed>>16U)%64U):255;
            if(hi>255)hi=255;
            depthCalls=0;
            const int expected=EspRes60Billboard_visibleColumns(d,side,lo,hi);
            baseline+=depthCalls;
            depthCalls=0;
            assert(EspRes60SpriteDepthBlocks_visible(&blocks,d,side,lo,hi)==expected);
            optimized+=depthCalls;
        }
    }
    for(unsigned x=0;x<192U;++x)depths[x]=20U;
    assert(EspRes60SpriteDepthBlocks_build(&blocks));
    depthCalls=0;
    assert(EspRes60SpriteDepthBlocks_visible(&blocks,128,0,0,255)==0&&depthCalls==0);
    assert(EspRes60SpriteDepthBlocks_visible(&blocks,19,0,0,255)==-1);
    assert(EspRes60SpriteDepthBlocks_visible(&blocks,20,0,0,256)==-1);
    depthFault=191;assert(!EspRes60SpriteDepthBlocks_build(&blocks));depthFault=-1;
    assert(optimized<baseline);
    memset(depths,0,sizeof(depths));
    printf("RES60-P92j DEPTH BLOCKS PASS cases=131072 calls=%lu->%lu bytes=48\n",baseline,optimized);
}
static inline int referencePaint(uint16_t* fb,size_t bytes,
    int32_t rawDepth,int32_t side,uint8_t viewZ,int xMin,int yMin,
    unsigned width,unsigned height,unsigned pitch,
    const uint8_t* mask,const uint16_t* prefix,const uint8_t* texels,
    uint32_t active,uint32_t packedBytes,const uint16_t* palette,
    int flip,EspRes60BillboardRaster* out) {
    EspRes60BillboardRaster st={0,0};
    if(!out)return 0;
    *out=st;
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!mask||!prefix||!texels||!palette||
       rawDepth<20||rawDepth>4096||side< -4096||side>4096||viewZ>64||
       xMin<0||xMin>255||yMin<0||yMin>255||!width||width>64||!height||height>64||
       pitch!=(height+7U)/8U||!active||active>4096U||packedBytes!=(active+1U)/2U||
       prefix[0]!=0U||prefix[width]!=active)return 0;
    for(unsigned u=0;u<width;++u) {
        if(prefix[u+1U]!=prefix[u]+EspNativeSpriteMask_countColumn(mask+u*pitch,height))return 0;
    }
    const int32_t depth=rawDepth-16;
    for(unsigned x=0;x<ESP_RES60_WIDTH;++x) {
        const int32_t sourceX=32+EspRes60Billboard_floor192(
            ((int32_t)x*2+1-192)*depth-192*side)-xMin;
        uint16_t wall;
        if(sourceX<0||sourceX>=(int32_t)width)continue;
        if(!EspRes60WallMaterial_depthAt(x,&wall))return 0;
        if(wall&&rawDepth>(int32_t)wall){++st.occludedColumns;continue;}
        const unsigned u=flip?width-1U-(unsigned)sourceX:(unsigned)sourceX;
        const uint8_t* bits=mask+u*pitch;
        for(unsigned y=0;y<ESP_RES60_WORLD_ROWS;++y) {
            const int32_t v=64-(int32_t)viewZ+
                EspRes60Billboard_floor192(((int32_t)y*2+1-96)*depth)-yMin;
            if(v<0||v>=(int32_t)height||!(bits[(unsigned)v>>3U]&(1U<<((unsigned)v&7U))))continue;
            const uint32_t ix=prefix[u]+EspNativeSpriteMask_countColumn(bits,(unsigned)v);
            if(ix>=active||ix/2U>=packedBytes)return 0;
            const uint8_t nibble=(uint8_t)((texels[ix/2U]>>((ix&1U)*4U))&15U);
            fb[((size_t)ESP_RES60_WORLD_Y+y)*ESP_RES60_WIDTH+x]=palette[nibble];
            ++st.pixels;
        }
    }
    *out=st;
    return 1;
}

static uint16_t reference[192U*144U+2U];
static void parity(void) {
    const uint8_t mask[4]={0x81,0x03,0x55,0xff};
    const uint16_t prefix[5]={0,2,4,8,16};
    const uint8_t texels[8]={0x12,0x34,0x56,0x78,0x9a,0xbc,0xde,0xf0};
    uint16_t palette[16];
    const int d[]={20,21,31,64,95,112,127,255,512,4096};
    for(unsigned i=0;i<16;++i)palette[i]=(uint16_t)(i*1234U);
    for(unsigned i=0;i<192;++i)depths[i]=(i%3U==0U)?70U:0U;
    for(unsigned k=0;k<sizeof(d)/sizeof(d[0]);++k)
    for(int side=-32;side<=32;side+=16)
    for(unsigned z=0;z<=64;z+=16)
    for(int flip=0;flip<=1;++flip) {
        EspRes60BillboardRaster a,b;
        for(unsigned j=0;j<192U*144U+2U;++j)frame[j]=reference[j]=0x5555;
        assert(referencePaint(reference+1,55296,d[k],side,(uint8_t)z,30,28,4,8,1,
            mask,prefix,texels,16,8,palette,flip,&a));
        assert(EspRes60Billboard_paint(frame+1,55296,d[k],side,(uint8_t)z,30,28,4,8,1,
            mask,prefix,texels,16,8,palette,flip,&b));
        assert(a.pixels==b.pixels&&a.occludedColumns==b.occludedColumns);
        assert(memcmp(frame,reference,sizeof(frame))==0);
    }
    memset(depths,0,sizeof(depths));
}

static void edgeParity(void) {
    const int d[]={20,21,31,64,95,112,127,255,512,4096};
    for(unsigned k=0;k<sizeof(d)/sizeof(d[0]);++k)
    for(int side=-512;side<=512;side+=17)
    for(int lo=0;lo<=255;lo+=17)
    for(int mode=0;mode<3;++mode) {
        const int hi=lo+31>255?255:lo+31;
        int expected=0;
        int32_t first,end;
        EspRes60Billboard_columnRange(d[k]-16,side,lo,hi,&first,&end);
        assert(first>=0&&first<=end&&end<=192);
        for(unsigned x=0;x<192;++x) {
            depths[x]=(mode==0)?0U:(mode==1?20U:(x%3U==0U?0U:70U));
            const int u=32+EspRes60Billboard_floor192(((int)x*2+1-192)*(d[k]-16)-192*side);
            assert(((int)x>=first&&(int)x<end)==(u>=lo&&u<=hi));
            if(u>=lo&&u<=hi&&(!depths[x]||d[k]<=(int)depths[x]))expected=1;
        }
        assert(EspRes60Billboard_visibleColumns(d[k],side,lo,hi)==expected);
    }
    memset(depths,0,sizeof(depths));
}
static void rowParity(void) {
    const int d[]={20,21,31,64,95,112,127,255,512,4096};
    for(unsigned k=0;k<sizeof(d)/sizeof(d[0]);++k)
    for(unsigned z=0;z<=64;++z)
    for(int lo=0;lo<=255;lo+=5)
    for(unsigned h=1;h<=64;h+=7) {
        int32_t first,end;
        EspRes60Billboard_rowRange(d[k]-16,(uint8_t)z,lo,h,&first,&end);
        assert(first>=0&&first<=end&&end<=96);
        for(int y=0;y<96;++y){
            const int v=64-(int)z+EspRes60Billboard_floor192((y*2+1-96)*(d[k]-16))-lo;
            assert((y>=first&&y<end)==(v>=0&&v<(int)h));
        }
    }
}
/* Multi-byte columns, arbitrary padding, palette zero, skipped rows,
 * repeated rows, horizontal flip and wall occlusion against the original
 * unoptimized raster. Exercise all source heights, including partial bytes. */
static void rankParity(void) {
    uint8_t mask[3U*8U],texels[96U];
    uint16_t prefix[4],palette[16];
    const int depthsToTest[]={20,31,64,112,255,512,4096};
    for(unsigned i=0;i<16;++i)palette[i]=(uint16_t)(i*4171U);
    for(unsigned i=0;i<sizeof(texels);++i)texels[i]=(uint8_t)(i*73U);
    for(unsigned h=1;h<=64;++h) {
        const unsigned pitch=(h+7U)/8U;
        prefix[0]=0;
        for(unsigned u=0;u<3;++u) {
            for(unsigned j=0;j<pitch;++j)
                mask[u*pitch+j]=(uint8_t)(u==0?255U:u==1?(0x81U^(j*17U)):0x55U);
            /* Force nonzero padding: reference must ignore it. */
            if(h&7U)mask[u*pitch+pitch-1U]|=(uint8_t)(255U<<(h&7U));
            prefix[u+1]=prefix[u]+EspNativeSpriteMask_countColumn(mask+u*pitch,h);
        }
        for(unsigned k=0;k<sizeof(depthsToTest)/sizeof(depthsToTest[0]);++k)
        for(int flip=0;flip<=1;++flip) {
            EspRes60BillboardRaster a,b;
            for(unsigned x=0;x<192;++x)depths[x]=(x%5U==0U)?64U:0U;
            for(unsigned j=0;j<192U*144U+2U;++j)frame[j]=reference[j]=0x5555;
            assert(referencePaint(reference+1,55296,depthsToTest[k],0,36,31,0,3,h,pitch,
                mask,prefix,texels,prefix[3],(prefix[3]+1U)/2U,palette,flip,&a));
            assert(EspRes60Billboard_paint(frame+1,55296,depthsToTest[k],0,36,31,0,3,h,pitch,
                mask,prefix,texels,prefix[3],(prefix[3]+1U)/2U,palette,flip,&b));
            assert(a.pixels==b.pixels&&a.occludedColumns==b.occludedColumns);
            assert(memcmp(frame,reference,sizeof(frame))==0);
        }
    }
    memset(depths,0,sizeof(depths));
}
static void tileRasterTest(void){
    static uint8_t packed[2048];
    uint16_t raw[16];
    EspRes60Orient o;EspRes60BillboardRaster st;
    assert(EspRes60Tile_poseSupported(0x08260030UL));
    assert(EspRes60Tile_poseSupported(0x080e0047UL));
    assert(!EspRes60Tile_poseSupported(0x00040030UL));
    assert(!EspRes60Tile_poseSupported(0x88260030UL));
    assert(!EspRes60Tile_poseSupported(0x08260052UL));
    assert(!EspRes60Tile_poseSupported(0x08260088UL));
    for(unsigned i=0;i<16;++i)raw[i]=(uint16_t)i;
    for(unsigned v=0;v<64;++v)for(unsigned u=0;u<64;u+=2){
        const unsigned a=(u+3*v)&15U,b=(u+1U+3*v)&15U;
        packed[v*32U+u/2U]=(uint8_t)(a|(b<<4U));
    }
    memset(depths,0,sizeof(depths));
    for(unsigned i=0;i<192U*144U+2U;++i)frame[i]=0x5555;
    assert(EspRes60Orient_basis(96,0,0,0x08400000UL,&o));
    assert(EspRes60Tile_paint(frame+1,55296,&o,32,packed,sizeof(packed),raw,&st));
    assert(st.pixels==4096&&st.occludedColumns==0);
    for(unsigned y=0;y<144;++y)for(unsigned x=0;x<192;++x){
        uint16_t want=0x5555;
        if(x>=64&&x<128&&y>=40&&y<104)
            want=(uint16_t)(((x-64U+3U*(y-40U))&15U)<<11U);
        assert(frame[1+y*192U+x]==want);
    }
    assert(frame[0]==0x5555&&frame[192U*144U+1]==0x5555);
    depths[64]=95;
    assert(EspRes60Tile_paint(frame+1,55296,&o,32,packed,sizeof(packed),raw,&st));
    assert(st.pixels==4032&&st.occludedColumns==1);
    assert(!EspRes60Tile_paint(frame+1,55296,&o,32,packed,2047,raw,&st)&&!st.pixels);
    memset(depths,0,sizeof(depths));
    puts("RES60-P67 OPAQUE TILE C11 PASS");
}
int main(void){
    depthBlocksTest();
    tileRasterTest();tileAuditTest();tilePlanTest();
    coveragePlanTest();
    junctionPlanTest();smallPlanTest();tileWitnessTest();tileRayWitnessTest();batchQueueTest();
    parity();
    edgeParity();
    rowParity();
    rankParity();
    /* 2x2 source: column 0 opaque row 0, column 1 opaque both rows.
     * Three packed texels, low nibble first; palette zero is a color,
     * not transparency. At depth 96+16 each source pixel is one pixel. */
    uint8_t mask[2]={1,3},texels[2]={0x21,0x03};
    uint16_t prefix[3]={0,1,3},palette[16]={0,0xf800,0x07e0,0x001f};
    EspRes60BillboardRaster st;
    for(unsigned i=0;i<192U*144U+2U;++i)frame[i]=0x5555;
    assert(EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&st));
    assert(st.pixels==3&&st.occludedColumns==0);
    assert(frame[1+72U*192U+96U]==0xf800);
    assert(frame[1+73U*192U+96U]==0x5555);
    assert(frame[1+72U*192U+97U]==0x07e0);
    assert(frame[1+73U*192U+97U]==0x001f);
    assert(frame[0]==0x5555&&frame[192U*144U+1]==0x5555);
    assert(frame[1+23U*192U+96U]==0x5555&&frame[1+120U*192U+96U]==0x5555);
    depths[97]=80;
    assert(EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,1,&st));
    assert(st.pixels==2&&st.occludedColumns==1);
    assert(frame[1+72U*192U+96U]==0x07e0);
    prefix[1]=2;
    assert(!EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&st)&&st.pixels==0);
    /* P52: actual legacy CROSS resource/offset mapping, including invalid
     * copy rejection. An off-center source must really paint pixels. */
    for(unsigned id=0;id<256U;++id)
        assert(EspRes60Cross_resource((uint16_t)id)==
            ((id>=82U&&id<=90U&&!(id&1U))?id-1U:id));
    const int offsets[4][2]={{16,0},{-16,0},{0,16},{0,-16}};
    for(unsigned i=0;i<4U;++i){
        int x=0,y=0;
        assert(EspRes60Cross_offset(i,&x,&y));
        assert(x==offsets[i][0]&&y==offsets[i][1]);
    }
    int x=7,y=8;
    assert(!EspRes60Cross_offset(4U,&x,&y)&&x==7&&y==8);
    prefix[1]=1;
    memset(depths,0,sizeof(depths));
    assert(EspRes60Billboard_visibleColumns(112,112,0,1)>0);
    assert(EspRes60Billboard_paint(frame+1,55296,112,112,36,0,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&st));
    assert(st.pixels==3);
    /* Exact native mode-7 formula, masked pixels, untouched holes/HUD,
     * occluded column and invalid mode fail before any writes. */
    assert(EspRes60Billboard_add(0xffffU,0xffffU)==0xe79cU);
    assert(EspRes60Billboard_add(0xf800U,0x001fU)==0xf01eU);
    assert(EspRes60Billboard_add(0U,0x5555U)==0x5554U);
    for(unsigned i=0;i<192U*144U+2U;++i)frame[i]=0x5555U;
    assert(EspRes60Billboard_paintMode(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,7U,&st)&&st.pixels==3);
    assert(frame[1+72U*192U+96U]==EspRes60Billboard_add(0xf800U,0x5555U));
    assert(frame[1+73U*192U+96U]==0x5555U);
    assert(frame[1+72U*192U+97U]==EspRes60Billboard_add(0x07e0U,0x5555U));
    assert(frame[1+73U*192U+97U]==EspRes60Billboard_add(0x001fU,0x5555U));
    assert(frame[0]==0x5555U&&frame[192U*144U+1]==0x5555U);
    depths[97]=80;
    memcpy(reference,frame,sizeof(frame));
    assert(EspRes60Billboard_paintMode(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,1,7U,&st)&&st.occludedColumns==1&&st.pixels==2);
    assert(frame[1+72U*192U+97U]==reference[1+72U*192U+97U]);
    memcpy(reference,frame,sizeof(frame));
    assert(!EspRes60Billboard_paintMode(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,6U,&st)&&st.pixels==0);
    assert(!memcmp(frame,reference,sizeof(frame)));
    /* P55: facing plane at depth 96, source 32..33; same pixel-center
     * raster as a billboard at raw depth 112, but no 16-unit bias. */
    EspRes60Orient o;
    memset(depths,0,sizeof(depths));
    assert(EspRes60Orient_basis(96,0,0,0x00400000U,&o)&&o.facing);
    for(unsigned i=0;i<192U*144U+2U;++i)frame[i]=reference[i]=0x5555U;
    assert(EspRes60Orient_paint(frame+1,55296,&o,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0U,&st)&&st.pixels==3);
    EspRes60BillboardRaster refStats;
    assert(EspRes60Billboard_paint(reference+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&refStats));
    assert(!memcmp(frame,reference,sizeof(frame)));
    assert(EspRes60Orient_basis(96,0,0,0x00200000U,&o)&&!o.facing);
    assert(EspRes60Orient_visible(&o,32,33)==0);
    assert(EspRes60Orient_basis(96,0,0,0x08200000U,&o)&&o.facing);
    int32_t n,q;unsigned u;
    assert(EspRes60Orient_column(&o,95,32,33,&n,&q,&u)==1&&n==96&&q==1&&u==0);
    assert(EspRes60Orient_column(&o,96,32,33,&n,&q,&u)==0);
    assert(EspRes60Orient_basis(96,0,0,0x02400000U,&o)&&!o.facing);
    assert(!EspRes60Orient_basis(96,0,0,0x00600000U,&o));
    /* Perpendicular plane: ray x=144 intersects at 192*48/97,
     * source offset 95.01-96 = -0.99 => source x=31. */
    assert(EspRes60Orient_basis(96,48,0,0x00100000U,&o)&&o.facing);
    assert(EspRes60Orient_column(&o,144,31,33,&n,&q,&u)==1&&n==9216&&q==97&&u==1);
    depths[144]=94;
    assert(EspRes60Orient_column(&o,144,31,33,&n,&q,&u)==1&&n/q==95);
    /* All camera rotations preserve the same facing geometry. */
    assert(EspRes60Orient_basis(0,-96,64,0x00080000U,&o)&&o.d==96&&o.ds==1&&o.facing);
    assert(EspRes60Orient_basis(-96,0,128,0x00200000U,&o)&&o.d==96&&o.ds==1&&o.facing);
    assert(EspRes60Orient_basis(0,96,192,0x00100000U,&o)&&o.d==96&&o.ds==1&&o.facing);
    depths[97]=80;
    assert(EspRes60Orient_paint(frame+1,55296,&o,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,7U,&st)&&st.pixels==1&&st.occludedColumns==1);
    /* P56: prove no accepted P55 ray is removed by the conservative
     * envelope, including near-plane clipping, reversed directions,
     * backfaces, offscreen ranges, and the full header envelope. */
    uint32_t rng56=0xa51c1234U;
    uint32_t admitted56=0,range56=0,full56=0;
    const uint32_t directions56[]={0x80000U,0x100000U,0x200000U,0x400000U};
    for(unsigned i=0;i<12000U;++i){
        rng56=rng56*1664525U+1013904223U;
        int32_t dx=(int32_t)(rng56%8193U)-4096;
        rng56=rng56*1664525U+1013904223U;
        int32_t dy=(int32_t)(rng56%8193U)-4096;
        if(i&1U){dx%=300;dy%=300;}
        const uint32_t info=directions56[(i>>2)&3U]|
            ((i&16U)?0x08000000U:0U)|((i&32U)?0x02000000U:0U);
        assert(EspRes60Orient_basis(dx,dy,(uint8_t)((i&3U)*64U),info,&o));
        rng56=rng56*1664525U+1013904223U;
        const int32_t lo=(i%3U)?(int32_t)(rng56%256U):0;
        int32_t hi=(i%3U)?lo+(int32_t)((rng56>>16U)%64U):255;
        if(hi>255)hi=255;
        int32_t first,end;
        EspRes60Orient_range(&o,lo,hi,&first,&end);
        assert(first>=0&&first<=end&&end<=192);
        range56+=(uint32_t)(end-first);
        full56+=192U;
        int expected=0;
        for(unsigned x=0;x<192U;++x){
            int32_t n56,q56;unsigned u56;
            const int hit=EspRes60Orient_column(&o,x,lo,hi,&n56,&q56,&u56);
            assert(hit>=0);
            if(hit){
                assert(x>=(unsigned)first&&x<(unsigned)end);
                ++admitted56;
                if(!depths[x]||n56/q56<=depths[x])expected=1;
            }
        }
        assert(EspRes60Orient_visible(&o,lo,hi)==expected);
    }
    assert(admitted56>0U&&range56<full56/2U);
    printf("RES60-P56 RANGE PASS cases=12000 full=%u range=%u admitted=%u\n",
        (unsigned)full56,(unsigned)range56,(unsigned)admitted56);
    puts("RES60-P43 BILLBOARD RASTER C11 PASS");
    return 0;
}
"""
with tempfile.TemporaryDirectory() as t:
    p=Path(t);(p/"test.c").write_text(h)
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",*flags,"-I",str(esp/"include"),str(p/"test.c"),"-o",str(p/"test")],check=True)
    subprocess.run([str(p/"test")],check=True)
source=(esp/"src/esp_native_sprite_renderer.c").read_text()
block=source.split("typedef struct Res60BillboardScratch_s",1)[1].split("#endif\n\n/* Original Combat",1)[0]
assert "loadFrame(&sources" in block and "EspRes60Billboard_paint" in block
assert "malloc(" not in block and "EspMapRuntime_getMapSpriteBase" in block

# P44 must preserve the exact P43 packed decoder/raster and avoid a catalog
# rebuild when the direct immutable BSP path is active.
assert "EspMapRuntime_spriteRequired(logical)" in source
assert "const int borrowed=EspAssetPack_isOpen()!=0;" in block
assert "#if !DOOMRPG_RES60_P44_SHARED_SPRITES\n    stage=\"catalog\";" in block
assert "(EspAssetPack_isOpen()!=0)!=borrowed" in block
world=(esp/"src/esp_res60_world_probe.c").read_text()
assert "DOOMRPG_RES60_P41_SHARED_WALL_PAK && !DOOMRPG_RES60_P44_SHARED_SPRITES" in world
assert "[RES60P44] SPRITE-SOURCE" in world
