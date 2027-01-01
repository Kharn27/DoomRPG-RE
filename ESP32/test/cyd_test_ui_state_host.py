#!/usr/bin/env python3
"""P7h5c-b: execute restored and actual diagnostic UI control flow on host.

Real geometry and case bodies are compiled; painters and heap/idle leaves are
instrumented. No optical, SD, or physical allocation proof is claimed.
"""
from pathlib import Path
import subprocess
import tempfile
from cyd_test_ui_state_inverse import MIGRATIONS, restore_ui_state

root=Path(__file__).resolve().parents[2]
sources={p:(root/p).read_text() for p in MIGRATIONS}
old={p:restore_ui_state(p,s) for p,s in sources.items()}
inv="ESP32/src/esp_inventory_ui.cpp"
ars="ESP32/src/esp_arsenal_ui.cpp"
load="ESP32/src/esp_load_save_ui.cpp"
fixture="ESP32/src/cyd_test_fixture.c"

def body(src,sig):
    start=src.index(sig)
    begin=src.index("{",start)
    depth=0
    for i in range(begin,len(src)):
        depth+=(src[i]=="{")-(src[i]=="}")
        if depth==0:
            return src[start:i+1]
    raise AssertionError(sig)

def tail(src):
    marker='#include "cyd_test_fixture.h"\n'
    assert src.count(marker)==1
    return src.split(marker,1)[1].rsplit("\n#endif",1)[0]

def namespaced(name,src):
    return "namespace "+name+" {\n"+src+"\n}\n"

leaf="\n".join(body(sources[fixture],s) for s in (
    "CydTestResult CydTestFixture_idleCase(",
    "int CydTestFixture_idleTeardown(",
    "int CydTestFixture_uiPlayerExact("))
new_inv=tail(sources[inv])
# The historical blob was verified above. Both harnesses use the current
# production header, so feed the same valid, damaged player to each UI
# fixture. The old zeroed HP/max fields no longer admit healing.
old_inv=tail(old[inv])
old_seed="EspNativeGameplayPlayerState p{};p.active=1;"
new_seed=old_seed+"p.param1=20U|(30U<<8)|(8U<<16)|(15U<<24);"
assert old_inv.count(old_seed)==1 and new_inv.count(new_seed)==1
old_inv=old_inv.replace(old_seed,new_seed,1)
new_ars=tail(sources[ars])
prefix=r"""
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "cyd_test_fixture.h"
#include "esp_inventory_ui.h"
// The unchanged production geometry header has a GCC enum/uint8_t ternary
// warning (-Wextra). Keep it visible, but do not make that existing header
// warning fatal in this host-only harness. Restore -Werror for all test code.
#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wextra"
#include "esp_arsenal_ui.h"
#pragma GCC diagnostic pop
using Player=EspNativeGameplayPlayerState;
constexpr uint32_t MALLOC_CAP_8BIT=4;
static std::vector<std::string> events;
static size_t faultAt;
static unsigned faultMode;
static bool transient;
static constexpr size_t fieldBytes=offsetof(Player,reserved)+sizeof(Player::reserved);
static void appendPlayer(std::string& s,const Player* p){
    s.append(reinterpret_cast<const char*>(p),fieldBytes);
}
static bool event(char kind,unsigned a=0,unsigned b=0,unsigned c=0,
                  const Player* p=nullptr,const std::string& extra={}){
    std::string s(1,kind);
    s+=":"+std::to_string(a)+":"+std::to_string(b)+":"+std::to_string(c)+":"+extra+":";
    if(p)appendPlayer(s,p);
    events.push_back(s);
    return events.size()==faultAt;
}
int CydTestFixture_idle(void){return !event('D');}
static size_t heap_caps_get_free_size(uint32_t caps){
    assert(caps==MALLOC_CAP_8BIT);
    return event('Q')&&faultMode==3?999U:1000U;
}
static int traceMemcmp(const void* a,const void* b,size_t n){
    assert(n==sizeof(Player));
    std::string second;appendPlayer(second,static_cast<const Player*>(b));
    event('M',static_cast<unsigned>(n),0,0,static_cast<const Player*>(a),second);
    return std::memcmp(a,b,n);
}
static int draw(char kind,const Player* p,unsigned a,unsigned b,unsigned c,
                const std::string& extra={}){
    const bool fault=event(kind,a,b,c,p,extra);
    // A transient Arsenal mutation restored by the second draw must not be
    // observed by a new intermediate comparison (historically none).
    if(transient){const_cast<Player*>(p)->reserved^=1U;transient=false;}
    if(fault&&faultMode==1)return 0;
    if(fault&&(faultMode==2||faultMode==4)){
        const_cast<Player*>(p)->reserved^=1U;
        transient=faultMode==4;
    }
    return 1;
}
int EspInventoryUi_draw(TFT_eSPI* d,const Player* p,uint8_t f,uint8_t prior,bool bright,bool dry){
    assert(!d&&dry);
    return draw('I',p,f,prior,bright);
}
int EspHubHd_draw(TFT_eSPI* d,const Player* p,uint8_t page,const EspHubHdSystemView* s,bool dry){
    assert(!d&&dry);
    std::string extra;
    if(s)for(unsigned i=0;i<3U;++i)
        extra+=std::string(s->labels[i])+":"+std::to_string(s->colors[i])+";";
    return draw('H',p,page,s?s->selected:255U,s?s->confirmExit:255U,extra);
}
int EspArsenalUi_draw(TFT_eSPI* d,const Player* p,uint8_t f,uint8_t prior,bool dry){
    assert(!d&&dry);
    return draw('A',p,f,prior,0);
}
struct SerialStub{
    void printf(const char* fmt,unsigned id){
        char b[128];std::snprintf(b,sizeof(b),fmt,id);
        event('L',0,0,0,nullptr,b);
    }
} Serial;
#define memcmp traceMemcmp
"""
suffix=r"""
#undef memcmp
struct Result{int value;std::vector<std::string> trace;};
template<class F> Result run(F fn,unsigned id,size_t fault=0,unsigned mode=0){
    events.clear();faultAt=fault;faultMode=mode;transient=false;
    const int value=fn(nullptr,static_cast<uint8_t>(id));
    return {value,events};
}
static unsigned compared;
template<class F> Result check(F a,F b,unsigned id,int expected,size_t fault=0,unsigned mode=0){
    const Result x=run(a,id,fault,mode),y=run(b,id,fault,mode);
    assert(x.value==expected&&y.value==expected&&x.trace==y.trace);
    ++compared;return x;
}
int main(){
    const CydTestSuite* a[]={&old_inv::cydTestInventoryUiSuite,&old_ars::cydTestArsenalUiSuite};
    const CydTestSuite* b[]={&new_inv::cydTestInventoryUiSuite,&new_ars::cydTestArsenalUiSuite};
    unsigned inventory=0,hub=0,arsenal=0,heaps=0,comparisons=0,refusals=0,transients=0;
    for(unsigned s=0;s<2;++s){
        assert(a[s]->cases==b[s]->cases&&a[s]->timeoutMs==b[s]->timeoutMs);
        assert(!std::strcmp(a[s]->name,b[s]->name)&&!std::strcmp(a[s]->label,b[s]->label));
        assert(a[s]->mode==b[s]->mode&&!a[s]->context&&!b[s]->context);
        for(unsigned id=0;id<256U;++id){
            const bool valid=id>=1U&&id<=a[s]->cases;
            const auto admitted=check(a[s]->setup,b[s]->setup,id,valid?CYD_TEST_PASS:CYD_TEST_FAIL);
            assert(admitted.trace.size()==(valid?1U:0U));
            if(valid)check(a[s]->setup,b[s]->setup,id,CYD_TEST_FAIL,1,1);
            check(a[s]->teardown,b[s]->teardown,id,1);
            check(a[s]->teardown,b[s]->teardown,id,0,1,1);
            const auto positive=check(a[s]->step,b[s]->step,id,valid?CYD_TEST_PASS:CYD_TEST_FAIL);
            unsigned arsenalInCase=0;
            for(size_t i=0;i<positive.trace.size();++i){
                const char k=positive.trace[i][0];
                if(k=='M'){++comparisons;continue;}
                if(k=='Q'){
                    ++heaps;check(a[s]->step,b[s]->step,id,CYD_TEST_FAIL,i+1,3);
                    ++refusals;continue;
                }
                if(k!='I'&&k!='H'&&k!='A')continue;
                if(k=='I')++inventory;
                if(k=='H')++hub;
                if(k=='A'){
                    ++arsenal;
                    if((arsenalInCase++%2U)==0){
                        check(a[s]->step,b[s]->step,id,CYD_TEST_PASS,i+1,4);
                        ++transients;
                    }
                }
                check(a[s]->step,b[s]->step,id,CYD_TEST_FAIL,i+1,1);
                check(a[s]->step,b[s]->step,id,CYD_TEST_FAIL,i+1,2);
                refusals+=2;
            }
        }
    }
    for(unsigned id=0;id<256U;++id){
        const bool valid=id>=1U&&id<=8U;
        if(id>=9U && id<=14U){
            // New page cases must admit only when the same idle guard succeeds.
            const auto admitted=run(new_load::setupUi,id);
            assert(admitted.value==CYD_TEST_PASS && admitted.trace.size()==1U);
            assert(run(new_load::setupUi,id,1,1).value==CYD_TEST_FAIL);
            assert(run(old_load::setupUi,id).value==CYD_TEST_FAIL);
            continue;
        }
        const auto admitted=check(old_load::setupUi,new_load::setupUi,id,valid?CYD_TEST_PASS:CYD_TEST_FAIL);
        assert(admitted.trace.size()==(valid?1U:0U));
        if(valid)check(old_load::setupUi,new_load::setupUi,id,CYD_TEST_FAIL,1,1);
    }
    assert(inventory==46U&&hub==6U&&arsenal==48U&&heaps==100U&&comparisons==76U);
    assert(refusals==300U&&transients==24U);
    // Full object-byte witness, including any ABI padding; no heap read after
    // a mismatch. This tests the real shared comparator, not a hash surrogate.
    Player before,after;std::memset(&before,0,sizeof(before));
    const unsigned baseline=1000U;
    for(size_t i=0;i<sizeof(Player);++i){
        std::memcpy(&after,&before,sizeof(after));
        reinterpret_cast<unsigned char*>(&after)[i]=1U;
        events.clear();faultAt=0;faultMode=0;
        assert(!CydTestFixture_uiPlayerExact(&before,&after,&baseline));
        assert(events.size()==1U&&events[0][0]=='M');
    }
    std::printf("P7h5c-b: %u exact outcomes, %u render/heap refusals, %u paired transient controls; I/H/A=%u/%u/%u, heap reads=%u, comparisons=%u, %zu object bytes\n",
        compared,refusals,transients,inventory,hub,arsenal,heaps,comparisons,sizeof(Player));
}
"""
program=(prefix+leaf+"\n"+namespaced("old_inv",old_inv)+
         namespaced("old_ars",tail(old[ars]))+namespaced("new_inv",new_inv)+
         namespaced("new_ars",new_ars)+
         namespaced("old_load",body(old[load],"CydTestResult setupUi("))+
         namespaced("new_load",body(sources[load],"CydTestResult setupUi("))+suffix)

def mutate(target,before,after):
    assert target.count(before)==1,before
    mutant=target.replace(before,after,1)
    assert mutant!=target and program.count(target)==1
    return program.replace(target,mutant,1)

mutants=[
    mutate(leaf,"memcmp(before,after,sizeof(*after))==0","1"),
    mutate(leaf,"(!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT))","1"),
    mutate(leaf,"memcmp(before,after,sizeof(*after))==0 &&\n        (!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT))",
           "(!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT)) &&\n        memcmp(before,after,sizeof(*after))==0"),
    mutate(leaf,"(!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT))",
           "(heap ? *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT) : heap_caps_get_free_size(MALLOC_CAP_8BIT)!=0U)"),
    mutate(leaf,"id>=1U && id<=count","id<=count"),
    mutate(leaf,"id>=1U && id<=count","id>=1U"),
    mutate(leaf,"id<=count && CydTestFixture_idle()","id<=count"),
    mutate(leaf,"return CydTestFixture_idle();","return 1;"),
    mutate(new_ars,"!EspArsenalUi_draw(nullptr,&p,focus,255,true)||",
           "!EspArsenalUi_draw(nullptr,&p,focus,255,true)||\n               !CydTestFixture_uiPlayerExact(&before,&p,nullptr)||"),
    mutate(new_inv,"const unsigned heap=heap_caps_get_free_size(MALLOC_CAP_8BIT);\n        for(unsigned i=0;i<3U;++i){",
           "for(unsigned i=0;i<3U;++i){\n            const unsigned heap=heap_caps_get_free_size(MALLOC_CAP_8BIT);"),
]
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"ui_state.cpp";exe=Path(d)/"ui_state"
    cmd=["c++","-std=c++11","-O2","-Wall","-Wextra","-I"+str(root/"ESP32/include"),str(p),"-o",str(exe)]
    p.write_text(program)
    subprocess.run(cmd+["-Werror"],check=True)
    subprocess.run([str(exe)],cwd=d,check=True)
    for i,mutant in enumerate(mutants):
        p.write_text(mutant)
        subprocess.run(cmd,check=True,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        assert subprocess.run([str(exe)],cwd=d,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL).returncode!=0,i
print("P7h5c-b actual UI admission and post-draw checks: 10 compiled negative mutants PASS")
