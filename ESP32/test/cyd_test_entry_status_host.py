#!/usr/bin/env python3
"""P3h-R cold-first TNR: execute the real reset/readiness bodies + fixture helper."""
from pathlib import Path
import tempfile
import subprocess
root=Path(__file__).resolve().parents[1]
live=(root/"src/cyd_test_live.c").read_text()
owner=(root/"src/esp_native_gameplay_status_message.c").read_text()
map_status=(root/"src/esp_map_status_message.c").read_text()
def body(src,sig):
    start=src.index(sig)
    begin=src.index("{",start)
    depth=0
    for i in range(begin,len(src)):
        depth+=(src[i]=="{")-(src[i]=="}")
        if depth==0:
            return src[start:i+1]
    raise AssertionError(sig)
def admission(src):
    begin=body(src,"static int beginMode(")
    observed=body(src,"int CydTestLive_beginObserved(")
    assert "return beginMode(c,map,nowMs,NULL,NULL,NULL,before,after,context);" in observed
    assert begin.index("if(before&&!before(context,&spawn))")<begin.index("EspPlayerInitialTile_route")<begin.index("result=after?after(context,&spawn):1;")
    assert begin.count("if(!resetEntryStatus())")==1
    assert begin.index("lease=c;")<begin.index("if(!resetEntryStatus())")<begin.index("EspMapResidentLifecycle_loadFromEmpty")<begin.index("EspPlayerInitialTile_route")<begin.index("EspPlayerFinishRotationTile_route")
admission(live)
for mutant in (live.replace("if(!resetEntryStatus())","if(0)",1),
               live.replace("if(!resetEntryStatus())","if(0)",1).replace("stage=\"after_witness\";","if(!resetEntryStatus())return 0; stage=\"after_witness\";",1)):
    try:
        admission(mutant)
    except AssertionError:
        pass
    else:
        raise AssertionError("cold reset omission or late reset accepted")
c = r"""
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "esp_map_status_message.h"
#define STATUS_TEXT_CAPACITY 384U
""" + owner[owner.index("typedef struct EspNativeGameplayStatusMessageOwner_s"):owner.index("typedef struct StatusPaintScratch_s")] + r"""
static EspNativeGameplayStatusMessageOwner owner;
static char textScratch[STATUS_TEXT_CAPACITY];
""" + "\n".join(body(map_status,s) for s in ("void EspMapStatusMessage_reset(","int EspMapStatusMessage_isActive(")) + "\n" + "\n".join(body(owner,s) for s in ("void EspNativeGameplayStatusMessage_reset(","int EspNativeGameplayStatusMessage_isReady(","const EspMapStatusMessageState* EspNativeGameplayStatusMessage_view(")) + "\n" + body(live,"static int resetEntryStatus(") + r"""
int main(void){
    assert(!EspNativeGameplayStatusMessage_isReady());
    assert(!EspNativeGameplayStatusMessage_view());
    assert(resetEntryStatus());
    assert(EspNativeGameplayStatusMessage_isReady());
    assert(!EspMapStatusMessage_isActive(EspNativeGameplayStatusMessage_view()));
    for(unsigned i=0;i<100;++i){
        owner.state.active=1;owner.state.text.index=7;owner.dirty=1;owner.corpusLogged=1;
        memset(textScratch,0xff,sizeof(textScratch));
        assert(resetEntryStatus());
        assert(owner.ready==1&&!owner.state.active&&!owner.state.text.index&&!owner.dirty&&!owner.corpusLogged);
        for(unsigned j=0;j<sizeof(textScratch);++j)assert(!textScratch[j]);
    }
}
"""
with tempfile.TemporaryDirectory() as work:
    src=Path(work)/"test.c"; exe=Path(work)/"test"
    src.write_text(c)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-I"+str(root/"include"),str(src),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P3h-R TNR PASS: BSS cold and 100 stale status owners reset; missing/late reset rejected")

# P7h2b: use the actual shared projection leaf and the historical
# independent assignment oracle across every tile and angle. No collision
# or entry-route simulation is used to qualify the physical fixtures.
projection = r"""
#include <assert.h>
#include <string.h>
#include "esp_player_spawn_state.h"
""" + body(live,"static __attribute__((noinline)) int publishFixtureSpawn(") + r"""
static int historical(EspPlayerSpawnState* spawn,int x,int y,uint8_t angle){
    spawn->tileIndex=(uint16_t)(y*32+x);spawn->tileX=x;spawn->tileY=y;
    spawn->worldX=x*64+32;spawn->worldY=y*64+32;spawn->angle=angle;
    spawn->sourceSpawnParam=(uint32_t)spawn->tileIndex|((uint32_t)spawn->angle<<10);
    if(!spawn->sourceSpawnParam)return 0;
    spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;
    return 1;
}
int main(void){
    for(unsigned tile=0;tile<1024;++tile)for(unsigned angle=0;angle<256;++angle){
        EspPlayerSpawnState a,b;
        memset(&a,0xa5,sizeof a);memcpy(&b,&a,sizeof a);
        assert(publishFixtureSpawn(&a,(uint16_t)tile,(uint8_t)angle)==
               historical(&b,(int)(tile%32),(int)(tile/32),(uint8_t)angle));
        assert(memcmp(&a,&b,sizeof a)==0);
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/"projection.c"
    exe=Path(tmp)/"projection"
    path.write_text(projection)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                    "-I"+str(root/"include"),str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h2b shared fixture projection: 262144 exact historical placements including zero rejection PASS")
