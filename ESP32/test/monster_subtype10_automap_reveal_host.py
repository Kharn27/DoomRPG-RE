#!/usr/bin/env python3
"""Real Automap owner leaves: staged monotonic discovery vs historical setters.
No renderer, SAVE, CYD or production admission claim."""
import hashlib
from pathlib import Path
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract

STUBS = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
static EspMapRuntimeView runtime;
static uint8_t storage[256], baseline[256];
static uint8_t* automapStorage;
static EspMapAutomapStateView automapView, baselineView;
static unsigned calls, allow;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
int EspMapRuntime_isLoaded(void){return 1;}
"""
CHECKS = r"""
static void seed(uint32_t lines,uint32_t sprites){
    memset(&runtime,0,sizeof runtime);
    memset(&automapView,0,sizeof automapView);
    memset(storage,0,sizeof storage);
    runtime.arenaFNV1a=123U;runtime.lineCount=lines;runtime.mapSpriteCount=sprites;
    automapStorage=storage;
    automapView.lineCount=lines;automapView.spriteCount=sprites;
    automapView.lineBitsetBytes=(lines+7U)>>3;
    automapView.spriteBitsetBytes=(sprites+7U)>>3;
    automapView.storageBytes=automapView.lineBitsetBytes+automapView.spriteBitsetBytes;
    automapView.lineRevealedBits=storage;
    automapView.spriteRevealedBits=storage+automapView.lineBitsetBytes;
    refreshFNV();
    calls=0U;allow=1U;
}
static void remember(void){
    baselineView=automapView;memcpy(baseline,storage,sizeof storage);
}
static int publish(void* context){
    assert(context==&allow);
    assert(!memcmp(storage,baseline,sizeof storage));
    assert(!memcmp(&automapView,&baselineView,sizeof baselineView));
    ++calls;return (int)allow;
}
static void compare(uint32_t lines,uint32_t sprites,unsigned pattern){
    EspMapAutomapRevealBatch batch;
    uint8_t expected[256];
    EspMapAutomapStateView expectedView;
    uint16_t l=0,s=0,expectedL=0,expectedS=0;
    seed(lines,sprites);
    for(uint32_t i=0;i<lines;++i)
        if((i+pattern)%3U==0U)assert(EspMapAutomapState_setLineRevealed(i,1U));
    for(uint32_t i=0;i<sprites;++i)
        if((i+pattern)%5U==0U)assert(EspMapAutomapState_setSpriteRevealed(i,1U));
    remember();
    assert(EspMapAutomapState_beginReveal(123U,&batch));
    assert(!memcmp(storage,baseline,sizeof storage)&&!memcmp(&automapView,&baselineView,sizeof baselineView));
    for(uint32_t i=0;i<lines;++i)
        if(pattern==3U||(pattern==1U&&i%2U==0U)||(pattern==2U&&i%3U==0U)){
            bitSet(batch.lineBits,i,1U);
            expectedL+=(uint16_t)!bitGet(automapView.lineRevealedBits,i);
            assert(EspMapAutomapState_setLineRevealed(i,1U));
        }
    for(uint32_t i=0;i<sprites;++i)
        if(pattern==3U||(pattern==1U&&i%2U==1U)||(pattern==2U&&i%5U==0U)){
            bitSet(batch.spriteBits,i,1U);
            expectedS+=(uint16_t)!bitGet(automapView.spriteRevealedBits,i);
            assert(EspMapAutomapState_setSpriteRevealed(i,1U));
        }
    expectedView=automapView;memcpy(expected,storage,sizeof storage);
    memcpy(storage,baseline,sizeof storage);automapView=baselineView;
    assert(EspMapAutomapState_commitReveal(&batch,publish,&allow,&l,&s));
    assert(calls==1U&&l==expectedL&&s==expectedS);
    assert(!memcmp(storage,expected,sizeof storage));
    assert(!memcmp(&automapView,&expectedView,sizeof expectedView));
}
static void refused(unsigned test){
    EspMapAutomapRevealBatch batch;
    uint16_t l=99U,s=99U;
    seed(9U,7U);
    assert(EspMapAutomapState_beginReveal(123U,&batch));
    bitSet(batch.lineBits,8U,1U);bitSet(batch.spriteBits,6U,1U);
    if(test==0U)allow=0U;
    if(test==1U)batch.sourceArenaFNV1a=124U;
    if(test==2U)batch.lineCount=8U;
    if(test==3U)bitSet(batch.lineBits,9U,1U);
    if(test==4U)bitSet(batch.spriteBits,1023U,1U);
    if(test==5U)assert(EspMapAutomapState_setLineRevealed(0U,1U));
    if(test==6U)++automapView.spriteRevealedCount;
    if(test==7U)automapView.stateFNV1a^=1U;
    if(test==8U)runtime.mapSpriteCount=1025U;
    remember();
    assert(!EspMapAutomapState_commitReveal(test==9U?NULL:&batch,
        test==10U?NULL:publish,&allow,&l,&s));
    assert(l==0U&&s==0U&&calls==(test==0U?1U:0U));
    assert(!memcmp(storage,baseline,sizeof storage)&&!memcmp(&automapView,&baselineView,sizeof baselineView));
}
int main(void){
    static const uint32_t counts[]={1U,7U,8U,9U,1023U,1024U};
    for(unsigned i=0;i<6U;++i)
        for(unsigned p=0;p<4U;++p)compare(counts[i],counts[5U-i],p);
    for(unsigned i=0;i<11U;++i)refused(i);
    EspMapAutomapRevealBatch batch;
    seed(1U,1U);remember();
    assert(!EspMapAutomapState_beginReveal(124U,&batch));
    assert(!batch.sourceArenaFNV1a&&!memcmp(storage,baseline,sizeof storage));
    assert(!EspMapAutomapState_beginReveal(123U,NULL));
    puts("[SUBTYPE10-B5MC2B3B2C1-REVEAL] PASS historical=24 refused=11 beginRefused=2 bytes=272 provider=INVALID");
    return 0;
}
"""

def run_automap_reveal(src: Path, include: Path) -> None:
    raw=(src/"esp_map_automap_state.c").read_bytes()
    prefix=raw[:raw.index(b"\n/* B5m-c2b3b2c1: pure preflight")]
    assert hashlib.sha1(b"blob "+str(len(prefix)).encode()+b"\0"+prefix).hexdigest()=="e054e7396fef98683c240a35b4d4688c7c4edff0", "historical automap owner drift"
    source=raw.decode()
    bodies=[extract(source,sig) for sig in (
        "static uint32_t fnv1a32(","static uint8_t bitGet(","static void bitSet(",
        "static void refreshFNV(","int EspMapAutomapState_isReady(",
        "int EspMapAutomapState_setLineRevealed(","int EspMapAutomapState_setSpriteRevealed(",
        "static int revealMaskValid(","static int revealOwnerValid(",
        "int EspMapAutomapState_beginReveal(","int EspMapAutomapState_revealBatchValid(",
        "int EspMapAutomapState_commitReveal(")]
    with tempfile.TemporaryDirectory(prefix="subtype10-automap-reveal-") as directory:
        path=Path(directory)
        probe,exe=path/"probe.c",path/"probe"
        probe.write_text(STUBS+"\n"+"\n\n".join(bodies)+"\n"+CHECKS)
        subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
            "-I",str(include),str(probe),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
