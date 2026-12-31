#!/usr/bin/env python3
"""P7h4a: execute shared diagnostic transport with independent IDF event oracle."""
from pathlib import Path
import subprocess
import tempfile
root=Path(__file__).resolve().parents[1]
src=(root/"src/cyd_test_pdm_transport.cpp").read_text()
start=src.index("namespace CydTestPdmTransport {")
leaf=src[start:src.rindex("#endif")]
stereo=(root/"src/cyd_test_pdm_suite.cpp").read_text()
worker=(root/"src/cyd_test_pdm_worker_suite.cpp").read_text()
# Preserve the two different partial-install/partial-route ownership paths.
assert stereo.index("CydTestPdmTransport::install(")<stereo.index("c.installed=true")<stereo.index('return fail("prime_events")')<stereo.index("dac_output_disable")<stereo.index("c.pinRouted=true")<stereo.index("CydTestPdmTransport::route()")
assert worker.index("dac_output_disable")<worker.index("CydTestPdmTransport::install(")<worker.index("installed=true")<worker.index("if(!prime||!drainEvents(q,false))")<worker.index("routed=true")<worker.index("CydTestPdmTransport::route()")
assert "drain(c.events,measured,32U,0U," in stereo
assert "drain(q,measured,40U,bytes," in worker
program=r"""
#include <cassert>
#include <cstdint>
#include <cstddef>
#include <cstring>
enum { I2S_NUM_0=0,I2S_MODE_MASTER=1,I2S_MODE_TX=2,I2S_MODE_PDM=4,
       I2S_BITS_PER_SAMPLE_16BIT=16,I2S_COMM_FORMAT_STAND_I2S=1,I2S_PIN_NO_CHANGE=-1,
       I2S_EVENT_DMA_ERROR=1,I2S_EVENT_TX_Q_OVF=2,I2S_EVENT_TX_DONE=3,pdTRUE=1 };
enum i2s_channel_fmt_t { I2S_CHANNEL_FMT_RIGHT_LEFT=0,I2S_CHANNEL_FMT_ONLY_LEFT=1 };
using i2s_mode_t=int;
using esp_err_t=int;
using QueueHandle_t=void*;
struct i2s_config_t {
    int mode; unsigned sample_rate; int bits_per_sample; i2s_channel_fmt_t channel_format;
    int communication_format,intr_alloc_flags,dma_buf_count,dma_buf_len;
    bool use_apll,tx_desc_auto_clear; int fixed_mclk,extra;
};
struct i2s_pin_config_t { int mck_io_num,bck_io_num,ws_io_num,data_in_num,data_out_num; };
struct i2s_event_t { int type; size_t size; };
static unsigned installCalls,pinCalls,queueCalls,pos,length;
static int installResult,pinResult,expectedDepth;
static i2s_config_t config;
static i2s_pin_config_t pins;
static i2s_event_t input[42];
static int i2s_driver_install(int port,const i2s_config_t* c,int depth,QueueHandle_t* q){
    assert(port==0&&depth==expectedDepth&&q);++installCalls;config=*c;
    if(!installResult)*q=&config;
    return installResult;
}
static int i2s_set_pin(int port,const i2s_pin_config_t* p){
    assert(port==0);++pinCalls;pins=*p;return pinResult;
}
static int xQueueReceive(QueueHandle_t q,i2s_event_t* e,unsigned timeout){
    assert(q==&config&&timeout==0);++queueCalls;
    if(pos==length)return 0;
    *e=input[pos++];return pdTRUE;
}
""" + leaf + r"""
struct Counts { uint32_t errors,overflow,events,bytes; };
static bool historical(bool mono,bool measured,Counts& c){
    i2s_event_t e{};
    if(mono){
        for(unsigned n=0;n<40U&&xQueueReceive(&config,&e,0)==pdTRUE;++n){
            if(e.type==I2S_EVENT_DMA_ERROR)++c.errors;
            if(!measured)continue;
            if(e.type==I2S_EVENT_TX_Q_OVF)++c.overflow;
            if(e.type==I2S_EVENT_TX_DONE){
                if(e.size!=960U)++c.errors;
                ++c.events;c.bytes+=(uint32_t)e.size;
            }
        }
    }else{
        unsigned count=0;
        while(count++<32U&&xQueueReceive(&config,&e,0)==pdTRUE){
            if(e.type==I2S_EVENT_DMA_ERROR)++c.errors;
            if(!measured)continue;
            if(e.type==I2S_EVENT_TX_Q_OVF)++c.overflow;
            if(e.type==I2S_EVENT_TX_DONE){++c.events;c.bytes+=(uint32_t)e.size;}
        }
    }
    return !c.errors&&!c.overflow;
}
int main(){
    using namespace CydTestPdmTransport;
    for(unsigned mode=0;mode<3;++mode)for(int err=0;err<2;++err){
        const bool mono=mode!=0;const unsigned count=mode==1?10:4,frames=mono?480:256;
        const auto channel=mono?I2S_CHANNEL_FMT_ONLY_LEFT:I2S_CHANNEL_FMT_RIGHT_LEFT;
        expectedDepth=mono?40:24;installResult=err;QueueHandle_t q=nullptr;
        installCalls=0;
        assert(install(channel,count,frames,expectedDepth,&q)==err);
        assert(installCalls==1&&q==(err?nullptr:&config));
        assert(config.mode==7&&config.sample_rate==22050&&config.bits_per_sample==16&&
               config.channel_format==channel&&config.communication_format==1&&
               config.intr_alloc_flags==0&&config.dma_buf_count==(int)count&&
               config.dma_buf_len==(int)frames&&!config.use_apll&&config.tx_desc_auto_clear&&
               !config.fixed_mclk&&!config.extra);
    }
    for(pinResult=0;pinResult<2;++pinResult){
        pinCalls=0;assert(route()==pinResult&&pinCalls==1);
        assert(pins.mck_io_num==-1&&pins.bck_io_num==-1&&pins.ws_io_num==-1&&
               pins.data_in_num==-1&&pins.data_out_num==26);
    }
    for(unsigned mono=0;mono<2;++mono)
    for(unsigned measured=0;measured<2;++measured)
    for(length=0;length<=42;++length)
    for(unsigned pattern=0;pattern<16;++pattern)
    for(unsigned initial=0;initial<4;++initial){
        for(unsigned j=0;j<length;++j){
            input[j].type=(int)((pattern+j*(pattern/4))%4);
            input[j].size=(pattern&1)?960:1024;
        }
        Counts a={initial&1,(initial>>1)&1,5,123},b=a;
        pos=queueCalls=0;const bool want=historical(mono,measured,a);
        const unsigned consumed=pos,calls=queueCalls;
        pos=queueCalls=0;
        assert(drain(&config,measured,mono?40:32,mono?960:0,b.errors,b.overflow,b.events,b.bytes)==want);
        assert(pos==consumed&&queueCalls==calls&&!memcmp(&a,&b,sizeof a));
    }
}
"""
with tempfile.TemporaryDirectory() as work:
    path=Path(work)/"pdm.cpp";exe=Path(work)/"pdm"
    for old,new in (("if(exactBytes&&e.size!=exactBytes)","if(e.size!=exactBytes)"),
                    ("n<limit&&","n<=limit&&"),("if(!measured)continue;","if(false)continue;"),
                    ("pins.data_out_num=26","pins.data_out_num=25"),("cfg.sample_rate=22050U","cfg.sample_rate=44100U")):
        assert old in leaf
        path.write_text(program.replace(leaf,leaf.replace(old,new,1),1))
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra",str(path),"-o",str(exe)],check=True)
        assert subprocess.run([str(exe)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,cwd=work).returncode!=0,old
    path.write_text(program)
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h4a PDM transport: 11008 historical event outcomes, 6 install/2 route outcomes and 5 negative mutants PASS")

# P7h4b: execute actual resident planning/closed-line leaves, not a model.
from cyd_test_pdm_inverse import MIGRATIONS, restore_pdm
path="ESP32/src/cyd_test_pdm_worker_suite.cpp"
current=worker
# The migration inverse remains exact across both PDM consolidation steps.
restore_pdm(path,current)
def body(source,signature):
    at=source.index(signature)
    begin=source.index("{",at)
    level=1
    end=begin+1
    while level:
        level+=(source[end]=="{")-(source[end]=="}")
        end+=1
    return source[at:end]
leaves="\n".join(body(current,sig) for sig in (
    "bool emptyMoveTile(","__attribute__((noinline,noclone)) bool closedSpawnLine(",
    "bool knownFixtureExit(","__attribute__((noinline,noclone)) bool planMove(",
    "bool activeSpawnExit("))
leaves="enum MovePlanPolicy : uint8_t { EntranceLive, EntranceSetup, ActivePath };\n"+leaves
# Pull the original independent functions verbatim from the inverse.
old="\n".join(a for a,b,n in MIGRATIONS[path] if a.startswith("bool knownFixtureExit()") or
    a.startswith("__attribute__((noinline)) bool planFixtureMove(") or
    a.startswith("__attribute__((noinline)) bool planActiveMove(") or a.startswith("bool activeSpawnExit()"))
assert old.count("bool ")>=4
old=old.replace("knownFixtureExit(","historicalEntrance(").replace("activeSpawnExit(","historicalActive(")
program=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
constexpr uint16_t entranceSpawn=904,activeSpawn=665;
constexpr unsigned ESP_MAP_OPCODE_CLOSELINE=16, ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD=1,
    ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED=1;
struct EspMapEventRef {uint16_t index,tileIndex;};
struct EspMapEventDescriptor {uint16_t firstCommandIndex;uint8_t commandCount;};
struct EspMapByteCode {unsigned id,arg1,arg2;};
struct EspMapTopologyEntityRef {unsigned dummy;};
struct EspNativeGameplayInputState {unsigned action,active,pending,sequence;};
struct EspNativeGameplayMoveResult {unsigned sourceTile,destTile,collisionStatus;};
struct EspPlayerViewState {unsigned x,y;};
static unsigned fault,mode,logCount,callCount,trace[32],actionSeen;
static char logText[256];
static bool mark(unsigned x){assert(callCount<32);trace[callCount++]=x;return true;}
struct Logger {
    template<typename... Args> void printf(const char* fmt,Args... args){
        ++logCount;snprintf(logText,sizeof(logText),fmt,args...);
    }
} Serial;
int EspMapEvents_findByTile(unsigned tile,EspMapEventRef* out){
    mark(1);assert(out->index==0&&out->tileIndex==0);
    if(tile!=entranceSpawn&&tile!=activeSpawn)return fault==11;
    out->tileIndex=tile;out->index=fault==2?22:21;return fault!=1;
}
int EspMapEvents_describe(const EspMapEventRef* ref,EspMapEventDescriptor* d){
    mark(2);assert(!d->firstCommandIndex&&!d->commandCount);
    d->firstCommandIndex=ref->tileIndex==entranceSpawn?262:104;
    if(fault==4)++d->firstCommandIndex;
    d->commandCount=fault==5?2:1;
    return fault!=3;
}
int EspMapEvents_getCommand(const EspMapEventDescriptor* d,unsigned at,EspMapByteCode* b){
    mark(3);assert(at==0&&!b->id&&!b->arg1&&!b->arg2);
    b->id=fault==7?15:16;b->arg1=d->firstCommandIndex==262?258:42;
    b->arg2=d->firstCommandIndex==262?176:208;
    if(fault==8)++b->arg1;
    if(fault==9)++b->arg2;
    return fault!=6;
}
int EspMapLineState_getOpen(unsigned line,uint8_t* open){
    mark(4);assert((line==258||line==42)&&*open==1);
    *open=fault==10;return fault!=12;
}
int EspMapTopologyQuery_findLinkedOnTile(unsigned tile,unsigned after,EspMapTopologyEntityRef* e){
    mark(5);assert(tile<1024&&after==0xffff&&!e->dummy);return fault==13;
}
unsigned EspNativeGameplayDispatch_prepareMove(const EspNativeGameplayInputState* i,
        EspPlayerViewState* a,EspPlayerViewState* b,EspNativeGameplayMoveResult* result){
    mark(6);assert(i->active==1&&i->pending==1&&i->sequence==1);
    assert(!a->x&&!a->y&&!b->x&&!b->y&&!result->sourceTile&&!result->destTile&&!result->collisionStatus);
    actionSeen=i->action;result->sourceTile=mode==1?904:872;result->destTile=840;
    if(fault==15)++result->sourceTile;
    if(fault==16)++result->destTile;
    result->collisionStatus=7;return fault==14?0:1;
}
""" + leaves + "\n" + old + r"""
struct Outcome {bool ok;unsigned n,trace[32],logs,action;char text[256];};
static Outcome run(bool historical,bool plan){
    callCount=logCount=actionSeen=0;memset(trace,0,sizeof(trace));memset(logText,0,sizeof(logText));
    bool ok;
    if(!plan)ok=mode==0?(historical?historicalEntrance():knownFixtureExit()):
        (historical?historicalActive():activeSpawnExit());
    else if(mode==2)ok=historical?planActiveMove(872,840):planMove(1,872,840,ActivePath);
    else ok=historical?planFixtureMove(3,mode==1?904:872,840,mode==1):
        planMove(3,mode==1?904:872,840,mode==1?EntranceSetup:EntranceLive);
    Outcome out{};out.ok=ok;out.n=callCount;out.logs=logCount;out.action=actionSeen;
    memcpy(out.trace,trace,sizeof trace);memcpy(out.text,logText,sizeof logText);return out;
}
int main(){
    for(mode=0;mode<3;++mode)for(fault=0;fault<17;++fault)for(unsigned plan=0;plan<2;++plan){
        const auto a=run(true,plan),b=run(false,plan);
        assert(a.ok==b.ok&&a.n==b.n&&a.logs==b.logs&&a.action==b.action&&
               !memcmp(a.trace,b.trace,sizeof a.trace)&&!strcmp(a.text,b.text));
    }
}
"""
with tempfile.TemporaryDirectory() as work:
    path=Path(work)/"plan.cpp";exe=Path(work)/"plan"
    for old,new in (("eventIndex==0xffffU||ref.index==eventIndex","true"),
        ("desc.firstCommandIndex==command","true"),("code.arg2==arg2","true"),
        ("&& !open",""), # replaced by exact compact token below
        ("if(policy==ActivePath)return prepared;","if(policy==ActivePath)return true;"),
        ("plan.sourceTile==src&&plan.destTile==dst","plan.destTile==dst"),
        ("&&emptyMoveTile(dst)","")):
        if old=="&& !open":old="&& !open".replace(" ","")
        assert old in leaves,old
        path.write_text(program.replace(leaves,leaves.replace(old,new,1),1))
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra",str(path),"-o",str(exe)],check=True)
        assert subprocess.run([str(exe)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,cwd=work).returncode!=0,old
    path.write_text(program)
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h4b resident preflight: 102 historical outcomes, exact native call order/logs and 7 negative mutants PASS")

# P7h4c: exact raw-record and position witnesses, with no snapshot storage.
# Retain the null/count/records short circuit and defer position lookup until
# the raw record hash has matched. Before-state admission stays in the callers.
leaves="\n".join(body(current,sig) for sig in (
    "uint32_t hashBytes(","__attribute__((noinline,noclone)) uint32_t monsterRecordsHash(",
    "__attribute__((noinline,noclone)) bool monsterExact("))
program=r"""
#include <cassert>
#include <cstdint>
#include <cstddef>
struct EspNativeGameplayMonsterRecord {
    uint32_t param1,param2;uint16_t spriteIndex,defTile;
    uint8_t subtype,mType,alternateAttack,alive;
};
static_assert(sizeof(EspNativeGameplayMonsterRecord)==16,"historical raw record");
struct EspNativeGameplayMonsterView {
    const EspNativeGameplayMonsterRecord* records;uint32_t count;
};
static unsigned posCalls;
static uint32_t actualPosition;
uint32_t EspNativeGameplayMonsterPosition_fingerprint(){++posCalls;return actualPosition;}
""" + leaves + r"""
static uint32_t historicalHash(const EspNativeGameplayMonsterView* m,uint32_t count){
    const auto* p=reinterpret_cast<const uint8_t*>(m->records);
    uint32_t h=2166136261U;
    for(size_t i=0;i<count*sizeof(*m->records);++i)h=(h^p[i])*16777619U;
    return h;
}
static bool historicalExact(const EspNativeGameplayMonsterView* m,uint32_t count,
    uint32_t records,uint32_t pos){
    return m&&m->count==count&&m->records&&
        historicalHash(m,count)==records&&EspNativeGameplayMonsterPosition_fingerprint()==pos;
}
int main(){
    EspNativeGameplayMonsterRecord records[31]{};
    for(unsigned i=0;i<31;++i){
        records[i].param1=i*17;records[i].param2=0xaabbccddu^i;
        records[i].spriteIndex=i+12;records[i].defTile=i*4;
        records[i].subtype=i%14;records[i].alive=1;
    }
    const EspNativeGameplayMonsterView baseline{records,30};
    const uint32_t hash=historicalHash(&baseline,30);
    assert(monsterRecordsHash(&baseline)==hash);
    // A matching fingerprint over a wrong-sized view must still be refused.
    const EspNativeGameplayMonsterView wrongCount{records,31};
    actualPosition=17;posCalls=0;
    assert(!monsterExact(&wrongCount,30,historicalHash(&wrongCount,31),17)&&posCalls==0);
    for(unsigned count=1;count<=30;++count){
        const EspNativeGameplayMonsterView m{records,count};
        assert(monsterRecordsHash(&m)==historicalHash(&m,count));
    }
    for(unsigned byte=0;byte<=480;++byte)
    for(unsigned shape=0;shape<4;++shape)
    for(unsigned hashMatch=0;hashMatch<2;++hashMatch)
    for(unsigned positionMatch=0;positionMatch<2;++positionMatch){
        auto* raw=reinterpret_cast<uint8_t*>(records);
        if(byte<480)raw[byte]^=0x80;
        const EspNativeGameplayMonsterView m{shape==2?nullptr:records,shape==3?31U:30U};
        const auto* view=shape==1?nullptr:&m;
        const uint32_t expectedHash=hashMatch?hash:hash^1U;
        actualPosition=positionMatch?17U:19U;
        posCalls=0;const bool want=historicalExact(view,30,expectedHash,17);
        const unsigned calls=posCalls;posCalls=0;
        assert(monsterExact(view,30,expectedHash,17)==want&&posCalls==calls);
        if(byte<480)raw[byte]^=0x80;
    }
}
"""
with tempfile.TemporaryDirectory() as work:
    path=Path(work)/"monsters.cpp";exe=Path(work)/"monsters"
    for old,new in (("monsters->count==count&&",""),("monsterRecordsHash(monsters)==records&&",""),
                    ("EspNativeGameplayMonsterPosition_fingerprint()==position","true"),
                    ("monsters->count*sizeof(*monsters->records)","monsters->count")):
        assert old in leaves,old
        path.write_text(program.replace(leaves,leaves.replace(old,new,1),1))
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra",str(path),"-o",str(exe)],check=True)
        assert subprocess.run([str(exe)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,cwd=work).returncode!=0,old
    path.write_text(program)
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h4c monster witnesses: 7696 historical outcomes, 30 raw hash lengths, exact position short circuit and 4 negative mutants PASS")
