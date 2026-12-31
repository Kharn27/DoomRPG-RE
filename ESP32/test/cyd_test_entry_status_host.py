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
    assert "return beginMode(c,map,nowMs,NULL,NULL,NULL,before,after,context,0);" in observed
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

# P7h3a: real shared read-only world invariant, with instrumented independent
# owner views. Exhaust every combination of admitted/refused state.
common=(root/"src/cyd_test_script_common.c").read_text()
world_program=r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>
typedef struct { uint32_t stateFNV1a; } EspMapStateView;
typedef EspMapStateView EspMapLineStateView;
typedef EspMapStateView EspMapSpriteTopologyView;
typedef EspMapStateView EspMapAutomapStateView;
typedef struct { void* shapeData; void* mediaTexels; } Render_t;
typedef struct { uint32_t value[8]; } Random_t;
static EspMapStateView views[4]={{11},{22},{33},{44}};
static Random_t liveRng;
static unsigned mask, calls, viewCalls;
static const EspMapStateView* get(unsigned n){viewCalls|=1U<<n;return (mask&(1U<<(8+n)))?0:&views[n];}
static const EspMapStateView* EspMapState_view(void){return get(0);}
static const EspMapLineStateView* EspMapLineState_view(void){return get(1);}
static const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void){return get(2);}
static const EspMapAutomapStateView* EspMapAutomapState_view(void){return get(3);}
static unsigned Esp32PlatformVideo_framebufferSizeBytes(void){calls|=1;return mask&8?0:38400;}
static int EspAssetPack_isOpen(void){calls|=2;return !!(mask&16);}
static int EspNativeGameplayDialog_isActive(void){calls|=4;return !!(mask&32);}
static int EspNativeGameplayStore_isActive(void){calls|=8;return !!(mask&64);}
static int EspNativeGameplayStore_closePending(void){calls|=16;return !!(mask&128);}
static const Random_t* EspNativeProcessRng_live(void){calls|=32;return &liveRng;}
""" + body(common,"int CydTestScript_snapshotWorld(") + "\n" + body(common,"int CydTestScript_worldExact(") + r"""
int main(void){
    for(mask=0;mask<16384;++mask){
        Render_t render={mask&2?(void*)&mask:0,mask&4?(void*)&mask:0};
        Random_t expectedRng={{0}};
        liveRng.value[7]=!!(mask&4096);
        const uint32_t expected[4]={11,22,33,(mask&8192)?45:44};
        uint32_t out[4]={91,92,93,94};
        viewCalls=0;
        assert(CydTestScript_snapshotWorld(out)==!(mask&3840));
        assert(viewCalls==15);
        if(mask&3840)assert(out[0]==91&&out[1]==92&&out[2]==93&&out[3]==94);
        else assert(out[0]==11&&out[1]==22&&out[2]==33&&out[3]==44);
        calls=viewCalls=0;
        assert(CydTestScript_worldExact(mask&1?0:&render,&expectedRng,expected)==(mask==0));
        const unsigned expectedCalls=(mask&7)?0:(mask&8)?1:(mask&16)?3:(mask&32)?7:(mask&64)?15:(mask&128)?31:63;
        assert(calls==expectedCalls);
        assert(viewCalls==((mask&4351)?0:15));
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/"world.c"
    exe=Path(tmp)/"world"
    path.write_text(world_program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                    str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h3a shared world snapshot and exact guards: 16384 owner combinations PASS")


# P7h3b-R: the production owner clears outClose before reading any field.
# Prove the source contract before comparing the actual shared leaf against
# the two historical caller loops with real output initialization semantics.
dialog=(root/"src/cyd_test_script_dialog.c").read_text()
dialog_owner=(root/"src/esp_native_gameplay_dialog.c").read_text()
def owner_zero_contract(src):
    action=body(src,"EspNativeGameplayDialogInputStatus EspNativeGameplayDialog_handleAction(")
    zero="if (outClose != NULL) memset(outClose, 0, sizeof(*outClose));"
    assert action.count(zero)==1
    assert action.index(zero)<action.index("if (!dialog.active || outClose == NULL)")
    assert action[action.index("{"):action.index(zero)].count("outClose")==0
owner_zero_contract(dialog_owner)
try:
    owner_zero_contract(dialog_owner.replace("if (outClose != NULL) memset(outClose, 0, sizeof(*outClose));","",1))
except (AssertionError,ValueError):
    pass
else:
    raise AssertionError("owner zero omission accepted")
dialog_header=(root/"include/esp_native_gameplay_dialog.h").read_text()
input_enum=dialog_header[dialog_header.index("typedef enum EspNativeGameplayDialogInputStatus_e"):dialog_header.index("typedef enum EspNativeGameplayDialogResumeStatus_e")]
close_type=dialog_header[dialog_header.index("typedef struct EspNativeGameplayDialogClose_s"):dialog_header.index("typedef struct EspNativeGameplayDialogResumeResult_s")]
select_leaf=body(dialog,"int selectUntilClose(")
select_program=r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>
""" + input_enum + close_type + r"""
enum { ESP_NATIVE_GAMEPLAY_ACTION_SELECT=7 };
static unsigned calls,redraws,terminal;
static EspNativeGameplayDialogInputStatus EspNativeGameplayDialog_handleAction(
    uint8_t action,EspNativeGameplayDialogClose* close){
    if(close)memset(close,0,sizeof(*close));
    assert(action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
    close->runFlags=calls+1;
    close->sourceEventIndex=(uint16_t)calls;
    return calls++<redraws?ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN:
        (EspNativeGameplayDialogInputStatus)terminal;
}
""" + select_leaf + r"""
static int historical(EspNativeGameplayDialogClose* close,int clear){
    unsigned clicks=0;
    EspNativeGameplayDialogInputStatus input;
    if(clear){
        do {
            memset(close,0,sizeof(*close));
            input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);
            if(++clicks>200U)return -1;
        } while(input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    } else {
        do{
            input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);
            if(++clicks>200U)return -1;
        }while(input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    }
    return input;
}
int main(void){
    for(int clear=0;clear<2;++clear)
    for(redraws=0;redraws<=202;++redraws)
    for(terminal=0;terminal<=5;++terminal){
        EspNativeGameplayDialogClose a,b;
        memset(&a,0xa5,sizeof(a));memcpy(&b,&a,sizeof(a));
        calls=0;
        const int expected=historical(&a,clear);
        const unsigned expectedCalls=calls;
        calls=0;
        assert(selectUntilClose(&b)==expected);
        assert(calls==expectedCalls);
        assert(!memcmp(&a,&b,sizeof(a)));
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/"select.c"; exe=Path(tmp)/"select"
    for old,new in (("if(clicks==200U)","if(clicks==199U)"),
                    ("if(clicks==200U)return -1;","if(clicks==200U)return input;"),
                    ("if(input!=ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN)","if(1)")):
        assert old in select_leaf
        path.write_text(select_program.replace(select_leaf,select_leaf.replace(old,new,1),1))
        subprocess.run(["cc","-std=c11","-Wall","-Wextra",str(path),"-o",str(exe)],check=True)
        assert subprocess.run([str(exe)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,cwd=tmp).returncode!=0,old
    path.write_text(select_program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h3b-R SELECT pagination: 2436 historical outcomes, owner zero contract and 4 negative mutants PASS")


# P7h5b: compile the real diagnostic leaves with the actual native types.
# The historical expressions are independently evaluated, with exact
# owner order and output scratch witnesses even on snapshot failure.
modal_leaves = "\n".join(body(dialog,sig) for sig in (
    "static int playerEquals(",
    "static __attribute__((noinline,noclone)) int scriptEquals(",
    "static __attribute__((noinline,noclone)) int playerScriptExact(",
    "static __attribute__((noinline,noclone)) int closeMatches(",
    "static __attribute__((noinline,noclone)) void expectedState(",
    "static __attribute__((noinline,noclone)) void resetModalOwners("))
modal_program = r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "esp_map_script_state.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_dialog.h"
static EspNativeGameplayPlayerState livePlayer;
static EspMapScriptStateSnapshot liveScript,afterScript;
static int playerOk,scriptOk;
static unsigned trace;
int EspNativeGameplayPlayerState_snapshot(EspNativeGameplayPlayerState* p){
    trace=trace*10+1;memcpy(p,&livePlayer,sizeof(*p));return playerOk;
}
int EspMapScriptState_snapshot(EspMapScriptStateSnapshot* s){
    trace=trace*10+2;memcpy(s,&liveScript,sizeof(*s));return scriptOk;
}
void EspNativeGameplayDialog_reset(void){trace=trace*10+3;}
void EspNativeGameplayStore_reset(void){trace=trace*10+4;}
void EspNativeGameplayEventChain_reset(void){trace=trace*10+5;}
void EspNativeGameplayNotePrefix_reset(void){trace=trace*10+6;}
""" + modal_leaves + r"""
static int historicalPair(const EspNativeGameplayPlayerState* p,
                          const EspMapScriptStateSnapshot* s){
    EspNativeGameplayPlayerState actual;
    return EspNativeGameplayPlayerState_snapshot(&actual)&&
        !memcmp(p,&actual,sizeof(actual))&&
        EspMapScriptState_snapshot(&afterScript)&&
        !memcmp(s,&afterScript,sizeof(afterScript));
}
int main(void){
    EspNativeGameplayPlayerState p;
    EspMapScriptStateSnapshot s,actual,oldScratch,wantScratch;
    memset(&p,0x55,sizeof(p));memset(&s,0xa5,sizeof(s));
    for(unsigned i=0;i<=sizeof(p);++i)
    for(unsigned j=0;j<=sizeof(s);++j)
    for(unsigned mask=0;mask<4;++mask){
        memcpy(&livePlayer,&p,sizeof(p));memcpy(&liveScript,&s,sizeof(s));
        if(i<sizeof(p))((uint8_t*)&livePlayer)[i]^=1;
        if(j<sizeof(s))((uint8_t*)&liveScript)[j]^=1;
        playerOk=!!(mask&1);scriptOk=!!(mask&2);
        memset(&afterScript,0x33,sizeof(afterScript));oldScratch=afterScript;
        trace=0;
        const int want=historicalPair(&p,&s);
        const unsigned calls=trace;wantScratch=afterScript;
        afterScript=oldScratch;trace=0;
        assert(playerScriptExact(&p,&s)==want&&trace==calls&&
            !memcmp(&afterScript,&wantScratch,sizeof(afterScript)));
        trace=0;memset(&actual,0x33,sizeof(actual));
        assert(scriptEquals(&s,&actual)==(scriptOk&&j==sizeof(s))&&trace==2&&
            !memcmp(&actual,&liveScript,sizeof(actual)));
    }
    const uint16_t events[]={0,1,29,255,256,1023};
    const uint8_t offsets[]={0,1,7,255};
    for(unsigned i=0;i<sizeof(events)/sizeof(*events);++i)
    for(unsigned j=0;j<sizeof(offsets)/sizeof(*offsets);++j)
    for(int input=-1;input<=5;++input)
    for(unsigned m=0;m<4;++m){
        EspNativeGameplayDialogClose c={0};
        c.sourceEventIndex=events[i]+!!(m&1);
        c.sourceCommandOffset=offsets[j]^!!(m&2);
        int expected=input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME&&
            c.sourceEventIndex==events[i]&&c.sourceCommandOffset==offsets[j];
        assert(closeMatches(input,&c,events[i],offsets[j])==expected);
    }
    for(unsigned i=0;i<sizeof(events)/sizeof(*events);++i)
    for(unsigned v=0;v<256;++v)
    for(unsigned state=0;state<16;++state){
        EspMapScriptStateSnapshot a,b;
        const unsigned event=events[i],shift=4U*(event&1U);
        memset(&a,0x36,sizeof(a));a.storage[event>>1U]=v;b=a;
        if(event==1U)b.storage[0]=(uint8_t)((v&15U)|(state<<4U));
        else b.storage[event>>1U]=(uint8_t)((v&~(15U<<shift))|(state<<shift));
        expectedState(&a,(uint16_t)event,(uint8_t)state);
        assert(!memcmp(&a,&b,sizeof(a)));
    }
    trace=0;resetModalOwners();assert(trace==3456);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/"modal.c"; exe=Path(tmp)/"modal"
    cmd=["cc","-std=c11","-Wall","-Wextra","-I"+str(root/"include"),str(path),"-o",str(exe)]
    path.write_text(modal_program)
    subprocess.run(cmd+["-Werror"],check=True)
    subprocess.run([str(exe)],check=True,cwd=tmp)
    for old,new in (
        ("playerEquals(player) && scriptEquals(script,&afterScript)","scriptEquals(script,&afterScript)"),
        ("memcmp(expected, actual, sizeof(*actual)) == 0","memcmp(expected, actual, sizeof(*actual)-1U) == 0"),
        ("EspMapScriptState_snapshot(actual) &&","(EspMapScriptState_snapshot(actual),1) &&"),
        ("close->sourceEventIndex==event &&",""),
        ("close->sourceCommandOffset==offset","1"),
        ("input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME &&",""),
        ("unsigned shift=4U*(event&1U);","unsigned shift=0;"),
        ("EspNativeGameplayStore_reset();\n    EspNativeGameplayEventChain_reset();","EspNativeGameplayEventChain_reset();\n    EspNativeGameplayStore_reset();")
    ):
        assert modal_leaves.count(old)==1,old
        mutant=modal_leaves.replace(old,new,1)
        assert mutant!=modal_leaves
        path.write_text(modal_program.replace(modal_leaves,mutant,1))
        subprocess.run(cmd,check=True)
        assert subprocess.run([str(exe)],cwd=tmp,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL).returncode!=0,old
print("P7h5b modal leaves: exact snapshot byte/owner order, close provenance, packed state, reset order and 8 negative mutants PASS")
