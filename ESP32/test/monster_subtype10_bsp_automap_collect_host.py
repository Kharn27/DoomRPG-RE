#!/usr/bin/env python3
"""Actual candidate TU, BSP leaf/cache/admission and Automap bodies, actual
ActivationGate/world TUs. Synthetic three-node BSP and controlled projection
and topology leaves; no full renderer, LCD, SAVE or material qualification.
"""
from pathlib import Path
import re
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract

PREFIX = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_bsp_visibility.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_sprite_visual_legacy.h"
#include "esp_native_subtype7_owner.h"
#define MAX_BSP_DEPTH 64U
#define MAX_CACHED_SPRITE_LEAVES 1024U
#define UNCACHED_SPRITE_LEAF UINT16_MAX
#define ACTIVESEQ_TYPE_ENEMY 1U
#define ACTIVESEQ_SPRITE_NO_ACTIVATE 0x01000000UL

static EspMapRuntimeView runtime;
static EspMapNode nodes[3];
static uint8_t arenaByte, raw[1024U*ESP_MAP_SPRITE_RECORD_BYTES];
static uint8_t types[1024], subtypes[1024], links[2048];
static EspMapSpriteTopologyView topology;
static uint8_t storage[256], baseline[256];
static uint8_t* automapStorage;
static EspMapAutomapStateView automapView, baselineView;
static EspNativeGameplayMonsterTurnView producer;
static uint32_t generation=100U, badSprite=UINT32_MAX, movedX;
static unsigned projected, topologyReady, calls, allow, queryReads;
static EspMapAutomapRevealBatch* inFlight;

/* This subtype10 fixture has no authored subtype7 pair. The real
 * subtype7 corpus separately exercises first-birth BSP bypass and mutants.
 * Do not fabricate a resident catalog or admit hidden children here. */
EspNativeSubtype7Role EspNativeSubtype7Owner_find(
    uint32_t arena,uint16_t sprite,EspNativeSubtype7PairState* out){
    (void)arena;(void)sprite;(void)out;
    return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
}
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
int EspMapRuntime_isLoaded(void){return runtime.arena!=NULL;}
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void){
    return topologyReady ? &topology : NULL;
}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void){
    return &producer;
}
int EspNativeGameplayDestructibleTurn_flush(void){assert(0);return 0;}
int EspMapRuntime_getNode(uint32_t i,EspMapNode* out){
    if(!out||i>=runtime.nodeCount)return 0;
    *out=nodes[i];return 1;
}
int EspNativeGameplayMonsterMovementPublish_isProjected(uint16_t i){
    return i==badSprite||(i==17U&&projected);
}
static void unchanged(void){
    assert(!memcmp(storage,baseline,sizeof storage));
    assert(!memcmp(&automapView,&baselineView,sizeof baselineView));
    assert(EspNativeGameplayMonsterActivation_count()==0U);
}
int EspMapRuntime_getMapSprite(uint32_t i,EspMapSprite* out){
    ++queryReads;
    if(inFlight){
        unchanged();
        /* Even a reentrant accidental publisher cannot accept this batch. */
        assert(inFlight->sourceArenaFNV1a==0U);
        assert(!EspMapAutomapState_revealBatchValid(inFlight));
    }
    if(i==badSprite||!EspMapRuntime_getMapSpriteBase(i,out))return 0;
    if(i==17U&&projected)out->x=(uint16_t)movedX;
    return 1;
}
"""

CHECKS = r"""
static void remember(void){
    baselineView=automapView;memcpy(baseline,storage,sizeof storage);
}
static int publish(void* ctx){
    assert(ctx==&allow);unchanged();++calls;return (int)allow;
}
static void seed(uint32_t n){
    EspNativeGameplayMonsterActivation_reset();
    memset(&runtime,0,sizeof runtime);memset(nodes,0,sizeof nodes);
    memset(&topology,0,sizeof topology);memset(raw,0,sizeof raw);
    memset(types,1,sizeof types);memset(subtypes,10,sizeof subtypes);
    memset(links,0,sizeof links);memset(storage,0,sizeof storage);
    memset(&automapView,0,sizeof automapView);
    runtime.arena=&arenaByte;runtime.arenaFNV1a=++generation;
    runtime.nodeCount=3U;runtime.lineCount=9U;runtime.mapSpriteCount=n;
    runtime.mapSprites=raw;runtime.mapSpriteBytes=n*ESP_MAP_SPRITE_RECORD_BYTES;
    nodes[0].args1=0x10000U|96U;nodes[0].args2=(2U<<16)|1U;
    for(uint32_t i=0;i<n;++i){
        raw[5U*i]=8U;raw[5U*i+1U]=8U;
        links[2U*i+1U]=0x14U; /* linked + alive, tile zero */
    }
    if(n==19U){
        raw[0]=raw[5U*2U]=raw[5U*16U]=raw[5U*18U]=16U;
        raw[5U*16U+4U]=1U; /* immutable NO_ACTIVATE */
        links[2U*18U+1U]=4U; /* linked but dead */
    }
    topology.entityTypes=types;topology.entitySubTypes=subtypes;
    topology.linkStatesLE=links;topology.spriteCount=n;
    topology.stateFNV1a=77U;
    automapStorage=storage;
    automapView.lineCount=9U;automapView.spriteCount=n;
    automapView.lineBitsetBytes=2U;automapView.spriteBitsetBytes=(n+7U)>>3;
    automapView.storageBytes=2U+automapView.spriteBitsetBytes;
    automapView.lineRevealedBits=storage;
    automapView.spriteRevealedBits=storage+2U;
    refreshFNV();
    assert(EspMapAutomapState_setLineRevealed(0U,1U));
    assert(EspMapAutomapState_setSpriteRevealed(2U,1U));
    remember();calls=0U;allow=1U;topologyReady=1U;
    badSprite=UINT32_MAX;projected=0U;movedX=128U;queryReads=0U;inFlight=NULL;
}
static void stateFor(EspNativeBspVisibilityState* s,unsigned leaf){
    memset(s,0,sizeof *s);s->nodes=3U;
    s->visibleLeaves[0]=1U<<leaf;
    s->visibleAutomapLines[0]=(uint8_t)(leaf==1U?0x55U:0xaaU);
    s->visibleAutomapLines[1]=(uint8_t)(leaf==1U);
}
static uint32_t begin(EspNativeMonsterActivationCapture* c,
                      EspMapAutomapRevealBatch* b){
    assert(EspNativeGameplayMonsterActivation_beginCapture(runtime.arenaFNV1a,c));
    assert(EspMapAutomapState_beginReveal(runtime.arenaFNV1a,b));
    return c->ticket;
}
static void preOrder(EspNativeMonsterActivationCapture* c,
                     const EspNativeBspVisibilityState* state){
    uint32_t leaf;
    /* Prime the immutable spawn cache. A preview is pure. A committed
     * movement crosses the partition; the true public admission observes
     * the projected leaf, even though its activation uses immutable info. */
    assert(!EspNativeBspVisibility_mapSpriteVisibleReadOnly(state,17U,&leaf));
    assert(leaf==2U&&c->count==0U);
    projected=1U;
    assert(EspNativeBspVisibility_mapSpriteVisible(state,17U,&leaf));
    assert(leaf==1U&&c->count==1U&&c->sprites[0]==17U);
}
static int collect(const EspNativeBspVisibilityState* s,const uint8_t* memo,
                   EspMapAutomapRevealBatch* b,
                   const EspNativeMonsterActivationCapture* c,uint32_t ticket,
                   uint16_t* reused){
    inFlight=b;
    const int ok=EspNativeBspVisibility_collectAutomapWithRejected(
        s,memo,b,c,ticket,reused);
    inFlight=NULL;
    return ok;
}
static void compare(unsigned useMemo){
    EspNativeBspVisibilityState first,second;
    EspNativeMonsterActivationCapture capture;
    EspMapAutomapRevealBatch batch;
    uint8_t memo[128]={0}, expected[256];
    uint16_t order[100], count, l,s,reused,l0,s0,totalL,totalS;
    uint32_t lineCount,spriteCount,fnv,ticket;
    memo[0]=0xeaU;memo[1]=0xffU;memo[2]=0xf8U; /* 5+8 actual negatives */
    stateFor(&first,1U);stateFor(&second,2U);

    seed(19U);ticket=begin(&capture,&batch);preOrder(&capture,&first);
    assert(EspNativeBspVisibility_publishAutomapWithRejected(
        &first,useMemo?memo:NULL,&l,&s,&reused));
    assert(reused==(useMemo?13U:0U));
    assert(capture.count==3U&&capture.sprites[1]==0U&&capture.sprites[2]==2U);
    assert(bitGet(automapView.spriteRevealedBits,17U));
    totalL=l;totalS=s;movedX=64U;
    assert(EspNativeBspVisibility_publishAutomapWithRejected(
        &second,NULL,&l,&s,&reused));
    totalL+=l;totalS+=s;
    count=capture.count;memcpy(order,capture.sprites,count*sizeof(uint16_t));
    assert(count==17U);
    memcpy(expected,storage,sizeof expected);
    fnv=automapView.stateFNV1a;
    lineCount=automapView.lineRevealedCount;spriteCount=automapView.spriteRevealedCount;
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));

    seed(19U);ticket=begin(&capture,&batch);preOrder(&capture,&first);
    assert(collect(&first,useMemo?memo:NULL,&batch,&capture,ticket,&reused));
    assert(reused==(useMemo?13U:0U));unchanged();
    assert(capture.count==3U&&capture.sprites[0]==17U&&
           capture.sprites[1]==0U&&capture.sprites[2]==2U);
    assert(bitGet(batch.spriteBits,17U)&&!bitGet(batch.spriteBits,2U));
    assert(EspMapAutomapState_revealBatchValid(&batch));
    movedX=64U;
    uint32_t leaf;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&second,17U,&leaf));
    assert(leaf==2U&&capture.count==3U); /* preview remains pure */
    assert(collect(&second,NULL,&batch,&capture,ticket,&reused));
    unchanged();
    assert(reused==0U&&capture.count==count&&
           !memcmp(capture.sprites,order,count*sizeof(uint16_t)));
    allow=0U;l0=s0=99U;
    assert(!EspMapAutomapState_commitReveal(&batch,publish,&allow,&l0,&s0));
    assert(calls==1U&&l0==0U&&s0==0U);unchanged();
    allow=1U;
    assert(EspMapAutomapState_commitReveal(&batch,publish,&allow,&l0,&s0));
    assert(calls==2U&&l0==totalL&&s0==totalS&&
           !memcmp(storage,expected,sizeof expected));
    assert(automapView.stateFNV1a==fnv&&automapView.lineRevealedCount==lineCount&&
           automapView.spriteRevealedCount==spriteCount);
    assert(EspNativeGameplayMonsterActivation_count()==0U);
    /* Standalone test publisher is controlled; real joint commit is c3. */
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));
}
static void rejectedBatch(EspMapAutomapRevealBatch* batch){
    const EspMapAutomapRevealBatch zero={0};
    uint16_t l=99U,s=99U;
    assert(!memcmp(batch,&zero,sizeof zero));
    assert(!EspMapAutomapState_revealBatchValid(batch));
    assert(!EspMapAutomapState_commitReveal(batch,publish,&allow,&l,&s));
    assert(calls==0U&&l==0U&&s==0U);unchanged();
}
static void failure(uint32_t at){
    EspNativeMonsterActivationCapture capture;
    EspMapAutomapRevealBatch batch;
    EspNativeBspVisibilityState state;
    uint16_t reused=99U;
    seed(19U);stateFor(&state,1U);
    uint32_t ticket=begin(&capture,&batch);
    preOrder(&capture,&state);
    assert(collect(&state,NULL,&batch,&capture,ticket,&reused));
    assert(bitGet(batch.spriteBits,17U)&&bitGet(batch.lineBits,8U));
    unchanged();
    /* Even a warm cache must use the live path for the injected failure. */
    badSprite=at;stateFor(&state,2U);
    reused=99U;
    assert(!collect(&state,NULL,&batch,&capture,ticket,&reused));
    assert(reused==0U);rejectedBatch(&batch);
    assert(!collect(&state,NULL,&batch,&capture,ticket,&reused));
    rejectedBatch(&batch); /* no recovery by retrying a partial batch */
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));
}
static void preflight(unsigned mode){
    EspNativeMonsterActivationCapture capture;
    EspMapAutomapRevealBatch batch;
    EspNativeBspVisibilityState state;
    uint16_t reused=99U;
    seed(19U);stateFor(&state,1U);
    uint32_t ticket=begin(&capture,&batch);
    switch(mode){
        case 0:state.nodes=0U;break;
        case 1:state.visibleAutomapLines[1]|=2U;break;
        case 2:state.visibleLeaves[0]|=8U;break;
        case 3:topologyReady=0U;break;
        case 4:--runtime.mapSpriteBytes;break;
        case 5:batch.baselineFNV1a^=1U;break;
        case 6:batch.spriteBits[127]=0x80U;break;
        case 7:break; /* wrong ticket below */
        default:assert(0);
    }
    assert(!collect(&state,NULL,&batch,&capture,ticket+(mode==7U),&reused));
    assert(reused==0U&&queryReads==0U&&capture.count==0U);
    rejectedBatch(&batch);
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));
}
static void overflow(void){
    EspNativeMonsterActivationCapture capture;
    EspMapAutomapRevealBatch batch;
    EspNativeBspVisibilityState state;
    uint16_t reused=99U;
    seed(101U);stateFor(&state,1U);
    for(unsigned i=0;i<101U;++i)raw[5U*i]=16U;
    uint32_t ticket=begin(&capture,&batch);
    assert(!collect(&state,NULL,&batch,&capture,ticket,&reused));
    assert(capture.count==100U&&capture.failed&&reused==0U);
    assert(!EspNativeGameplayMonsterActivation_readCapture(&capture,ticket));
    rejectedBatch(&batch);
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));
}
static void empty(void){
    EspNativeMonsterActivationCapture capture;
    EspMapAutomapRevealBatch batch;
    EspNativeBspVisibilityState state={0};
    uint8_t memo[128];memset(memo,0xff,sizeof memo);
    uint16_t l=99U,s=99U,reused=0U;
    seed(11U);state.nodes=1U;
    uint32_t ticket=begin(&capture,&batch);
    assert(collect(&state,memo,&batch,&capture,ticket,&reused));
    assert(reused==11U&&queryReads==0U&&capture.count==0U);
    unchanged();
    assert(EspMapAutomapState_commitReveal(&batch,publish,&allow,&l,&s));
    assert(calls==1U&&l==0U&&s==0U);unchanged();
    assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket));
}
int main(void){
    compare(0U);compare(1U);
    failure(0U);failure(9U);failure(18U);
    for(unsigned i=0;i<8U;++i)preflight(i);
    overflow();empty();
    puts("[SUBTYPE10-B5MC2B3B2C2-BSP] PASS historical=2 frames=4 failed=3 preflight=8 overflow=1 empty=1 moved=actual-leaf provider=INVALID");
    return 0;
}
"""

def run_bsp_automap_collect(src: Path, include: Path) -> None:
    bsp=(src/"esp_native_bsp_visibility.c").read_text()
    cache=re.findall(r"static struct \{\s*const uint8_t\* arena;[\s\S]*?\} spriteLeafCache;",bsp)
    assert len(cache)==1
    automap=(src/"esp_map_automap_state.c").read_text()
    active=(src/"esp_native_gameplay_monster_active_sequence.c").read_text()
    access=(src/"esp_map_access.c").read_text()
    bodies=[extract(access,sig) for sig in (
        "static uint16_t readLe16(","int EspMapRuntime_getMapSpriteBase(")]
    bodies+=cache+[extract(bsp,sig) for sig in (
        "static int spriteLeaf(","static int cachedSpriteLeaf(",
        "int EspNativeBspVisibility_mapSpriteVisibleReadOnly(",
        "int EspNativeBspVisibility_mapSpriteVisibleBase(",
        "int EspNativeBspVisibility_publishAutomapWithRejected(")]
    bodies += [extract(active,sig) for sig in (
        "static uint16_t read16le(","int EspNativeBspVisibility_mapSpriteVisible(")]
    bodies += [extract(automap,sig) for sig in (
        "static uint32_t fnv1a32(","static uint8_t bitGet(","static void bitSet(",
        "static void refreshFNV(","int EspMapAutomapState_isReady(",
        "const EspMapAutomapStateView* EspMapAutomapState_view(",
        "int EspMapAutomapState_getLineRevealed(","int EspMapAutomapState_setLineRevealed(",
        "int EspMapAutomapState_getSpriteRevealed(","int EspMapAutomapState_setSpriteRevealed(",
        "static int revealMaskValid(","static int revealOwnerValid(",
        "int EspMapAutomapState_beginReveal(","int EspMapAutomapState_revealBatchValid(",
        "int EspMapAutomapState_commitReveal(")]
    with tempfile.TemporaryDirectory(prefix="subtype10-bsp-collect-") as directory:
        path=Path(directory)
        probe,exe=path/"probe.c",path/"probe"
        probe.write_text(PREFIX+"\n"+"\n\n".join(bodies)+"\n"+CHECKS)
        subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
            "-I",str(include),str(probe),
            str(src/"esp_native_bsp_automap_collect.c"),
            str(src/"esp_native_gameplay_monster_activation_gate.c"),
            str(src/"esp_native_subtype10_world.c"),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
