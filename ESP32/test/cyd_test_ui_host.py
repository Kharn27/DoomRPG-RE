#!/usr/bin/env python3
"""Actual LOAD UI frame executor vs restored historical bodies.

Native ROM/SD/painter leaves are instrumented; this proves routing, guards,
read counts, reference provenance and failures, not physical pixels or SD.
Three historical regional failures could be overwritten by memcmp; the
candidate deliberately refuses them before painting.
"""
from pathlib import Path
import tempfile
import subprocess
from cyd_test_ui_inverse import restore_ui

root=Path(__file__).resolve().parents[1]
path="ESP32/src/esp_load_save_ui.cpp"
source=(root.parent/path).read_text()
historical=restore_ui(path,source)
def body(src,sig):
    start=src.index(sig)
    begin=src.index("{",start)
    depth=0
    for i in range(begin,len(src)):
        depth+=(src[i]=="{")-(src[i]=="}")
        if depth==0:
            return src[start:i+1]
    raise AssertionError(sig)
old=body(historical,"bool compareDraw(")+"\n"+body(historical,"bool compareSelection(")
leaf=body(source,"bool compareFrame(")
prefix=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "esp_load_save_ui.h"
#define CYD_TEST_WIRE(old,compact) old
constexpr int W=320,H=240,B=8;
constexpr size_t kBandBytes=W*B*2,kOverlayBytes=W*2,kBatchOverlayBytes=185U*B*2U;
constexpr uint32_t kBaseBytes=153600U,kPackBytes=41520U,kAllBands=(1U<<30)-1;
static const uint8_t kLoadPackRom[1]={0};
static uint32_t kLoadBaseCrc[30];
struct Event{
    char kind;unsigned a,b,c;
    bool operator==(const Event& e)const{return kind==e.kind&&a==e.a&&b==e.b&&c==e.c;}
};
static std::vector<Event> trace;
static std::string logLine;
static size_t faultAt;
static char faultKind;
static uint32_t selectedMask;
static unsigned badCounts;
static bool event(char kind,unsigned a=0,unsigned b=0,unsigned c=0){
    trace.push_back({kind,a,b,c});
    if(trace.size()==faultAt){faultKind=kind;return false;}
    return true;
}
struct File {
    unsigned kind=0,position=0;
    explicit operator bool()const{return kind!=0;}
    void close(){event('X',kind);kind=0;}
    size_t read(uint8_t* dst,size_t count){
        assert(kind==1&&count==kBandBytes);
        const bool ok=event('S',position,count);
        memset(dst,position+1,count);++position;
        return ok?count:count-1;
    }
};
static bool openExact(File& f,const char* path,uint32_t bytes){
    f.kind=strstr(path,"base_p3")?1:2;f.position=0;
    assert(bytes==(f.kind==1?kBaseBytes:kPackBytes));
    return event('O',f.kind,bytes);
}
struct DrawTiming {};
struct BaseRomReader {unsigned position=0,decodedBands=0;};
struct RomReader{const uint8_t* data;size_t size,position;};
static bool readRaw(BaseRomReader& b,uint8_t* dst,size_t n,unsigned& reads,DrawTiming&){
    assert(n==kBandBytes);++reads;
    const bool ok=event('R',b.position,n);
    memset(dst,b.position+1,n);++b.position;
    b.decodedBands+=badCounts==1?2:1;
    return ok;
}
static bool checkCrc(const uint8_t* dst,size_t n,uint32_t expected,DrawTiming&){
    return event('K',expected,n)&&dst[0]==expected;
}
static uint32_t referenceCrc(const uint8_t* p,size_t n){
    return event('F',p[0],n)?p[0]:p[0]^0xffU;
}
static bool readBaseBand(BaseRomReader&,uint8_t* dst,int top,uint32_t& cursor,unsigned& reads,DrawTiming&){
    const bool ok=event(cursor==UINT32_MAX?'D':'B',top,cursor);
    ++reads;memset(dst,top/B+1,kBandBytes);
    if(ok)cursor=(top/B+1)*kBandBytes;
    return ok;
}
static unsigned reportId(const EspLoadSaveReport& r){
    return r.page|(r.focus<<4)|(r.saving<<8)|(r.pulseOnly<<9)|(r.bright<<10)|(r.rejected<<11);
}
static uint32_t selectionBands(const EspLoadSaveReport& old,const EspLoadSaveReport& next){
    event('M',reportId(old),reportId(next));return selectedMask;
}
static bool composeOverlays(RomReader&,uint16_t*,uint8_t*,size_t capacity,uint32_t& cursor,
                            int top,const EspLoadSaveReport& r,unsigned& reads,DrawTiming&){
    const bool ok=event('C',top,reportId(r),capacity);
    reads+=badCounts==2?3:capacity==kOverlayBytes?3:2;
    cursor=top;return ok;
}
static bool referenceOverlays(File& f,uint16_t*,uint8_t*,int top,const EspLoadSaveReport& r,unsigned& reads){
    assert(f.kind==2);reads+=3;return event('Q',top,reportId(r));
}
static void paint(uint16_t* band,int top,const EspLoadSaveReport& r){
    const bool ok=event('P',top,reportId(r));
    band[kBandBytes/2-1]=(uint16_t)(top+(ok?0:1));
}
struct Log{
    template<class... A>void printf(const char* fmt,A... a){
        char b[512];const int n=std::snprintf(b,sizeof(b),fmt,a...);
        assert(n>0&&n<(int)sizeof(b));logLine=b;
    }
} Serial;
"""
suffix=r"""
struct Result{bool ok;std::vector<Event> events;std::string log;char fault;};
static Result run(bool candidate,const EspLoadSaveReport& r,const EspLoadSaveReport* prev,
                  size_t capacity,uint32_t mask,size_t fault=0,unsigned counts=0){
    alignas(uint16_t) uint8_t fast[kBandBytes+kBatchOverlayBytes]={},slow[kBandBytes+kOverlayBytes]={};
    trace.clear();logLine.clear();faultAt=fault;faultKind=0;selectedMask=mask;badCounts=counts;
    const bool ok=candidate?compareFrame(r,prev,fast,slow,capacity):
        prev?compareSelection(*prev,r,fast,slow):compareDraw(r,fast,slow,capacity);
    return {ok,trace,logLine,faultKind};
}
static void exact(const Result& a,const Result& b){
    assert(a.ok==b.ok&&a.events==b.events&&a.log==b.log&&a.fault==b.fault);
}
static unsigned compared,strict;
static void check(const EspLoadSaveReport& r,const EspLoadSaveReport* prev,size_t capacity,
                  uint32_t mask,bool faults,bool expected=true){
    const auto old=run(false,r,prev,capacity,mask),now=run(true,r,prev,capacity,mask);
    exact(old,now);assert(now.ok==expected);++compared;
    if(!faults)return;
    for(size_t i=0;i<old.events.size();++i){
        const char tag=old.events[i].kind;
        // Selection is pure; close is void. All other leaves can fail.
        if(tag=='M'||tag=='X')continue;
        const auto a=run(false,r,prev,capacity,mask,i+1);
        const auto b=run(true,r,prev,capacity,mask,i+1);
        assert(a.fault==tag&&b.fault==tag);
        if(prev&&(tag=='D'||tag=='C'||tag=='Q')){
            // Historical code painted equal buffers and could overwrite a
            // false result from a dirty reread or either overlay path.
            assert(a.ok&&!b.ok&&b.log.find("LOADUI-REGION FAIL")!=std::string::npos);
            assert(b.events.size()==i+3);
            for(size_t j=0;j<=i;++j)assert(a.events[j]==b.events[j]);
            assert(b.events[i+1].kind=='X'&&b.events[i+1].a==1);
            assert(b.events[i+2].kind=='X'&&b.events[i+2].a==2);
            ++strict;
        }else{
            exact(a,b);assert(!b.ok);++compared;
        }
    }
}
int main(){
    for(unsigned i=0;i<30;++i)kLoadBaseCrc[i]=i+1;
    for(unsigned id=1;id<=8;++id){
        EspLoadSaveReport r{};
        r.page=(id-1)%4;r.saving=id>4;r.focus=r.page==3?0:(id-1)%3;r.armed=r.bright=1;
        check(r,nullptr,kBatchOverlayBytes,0,id==1);
        check(r,nullptr,kOverlayBytes,0,id==1);
        r.pulseOnly=1;check(r,nullptr,kBatchOverlayBytes,0,id==1);
        r.bright=0;check(r,nullptr,kBatchOverlayBytes,0,false);
        r.pulseOnly=0;
        EspLoadSaveReport next=r;next.rejected=1;next.bright=1;
        check(next,&r,kBatchOverlayBytes,0x15555555U,id==1);
        check(next,&r,kBatchOverlayBytes,0,false);
        check(next,&r,kBatchOverlayBytes,kAllBands,false,false);
    }
    EspLoadSaveReport r{};
    for(unsigned mode=1;mode<=2;++mode){
        const auto a=run(false,r,nullptr,kBatchOverlayBytes,0,0,mode);
        const auto b=run(true,r,nullptr,kBatchOverlayBytes,0,0,mode);
        exact(a,b);assert(!b.ok);++compared;
    }
    assert(compared>500&&strict>0);
    std::printf("P7h5c LOAD UI: %u exact historical outcomes, %u strengthened regional failures\n",compared,strict);
}
"""
program=prefix+old+"\n"+leaf+"\n"+suffix
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"ui.cpp";exe=Path(d)/"ui"
    cmd=["c++","-std=c++11","-O2","-Wall","-Wextra","-I"+str(root/"include"),str(p),"-o",str(exe)]
    p.write_text(program)
    subprocess.run(cmd+["-Werror"],check=True)
    subprocess.run([str(exe)],check=True,cwd=d)
    for before,after in (
        ("referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&",""),
        ("memcmp(fast,slow,kBandBytes)==0;\n        if(regional)","true;\n        if(regional)"),
        ("regional&&!dirty?*old:r","r"),
        ("if(!readBaseBand(base,fast,top,baseCursor,fastReads,t)){ok=false;break;}","if(false){ok=false;break;}"),
        ("if(!ok)break;\n        paint(a,top,r);","if(!ok && !regional)break;\n        paint(a,top,r);"),
        ("base.decodedBands==(r.pulseOnly?0U:bands) &&",""),
        ("fastReads<slowReads","fastReads<=slowReads"),
        ("if(reference)reference.close();","")
    ):
        assert leaf.count(before)==1,before
        mutant=leaf.replace(before,after,1)
        assert mutant!=leaf
        p.write_text(program.replace(leaf,mutant,1))
        subprocess.run(cmd,check=True)
        assert subprocess.run([str(exe)],cwd=d,stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL).returncode!=0,before
print("P7h5c LOAD UI actual executor and 8 negative mutants PASS")
