#!/usr/bin/env python3
"""Exercise the actual common mission transaction with instrumented owner leaves.
This is a host ordering/failure oracle, not physical owner qualification."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / "src/cyd_test_mission_transaction.cpp").read_text()
body = src[src.index("bool CydTestMission_arm("):src.rindex("#endif")]
program = r"""
#include <cassert>
#include <cstdio>
#include <string>
#include "cyd_test_mission_transaction.h"
struct CydTestLive {};
static std::string calls, line;
static int sound=1, setOk=1, setExact=1, beginOk=1, restoreOk=1, releaseOk=1;
static int EspNativeAudioIntent_isSoundEnabled(){calls+="g";return sound;}
static int EspNativeAudioIntent_setSoundEnabled(int v){
    calls+="s";if(setOk&&setExact)sound=v;return setOk;
}
static void EspEntranceMusic_stopBeforeLoading(){calls+="m";}
static int CydTestCrateRng_begin(){calls+="b";return beginOk;}
static int CydTestCrateRng_restore(){calls+="r";return restoreOk;}
static int CydTestLive_release(CydTestLive*){calls+="l";return releaseOk;}
static int queueOk=1, lampBusy=0;
static uint32_t queueSeq=1, heapAfter=100;
static int queueX,queueY;
static uint8_t queueAction;
static CydTestResult pollStatus=CYD_TEST_PASS, serviceStatus=CYD_TEST_PASS;
struct Input { int pending; };
static Input input{};
static int CydTestLive_queueWorldTap(CydTestLive*,int x,int y,uint8_t action,uint32_t* seq){
    calls+="q";queueX=x;queueY=y;queueAction=action;*seq=queueSeq;return queueOk;
}
static CydTestResult CydTestLive_poll(CydTestLive*){calls+="p";return pollStatus;}
static CydTestResult CydTestLive_service(CydTestLive*){calls+="v";return serviceStatus;}
static int EspNativeResidentGameplay_turnLampBusy(){calls+="t";return lampBusy;}
static const Input* EspNativeGameplayInput_peek(){calls+="i";return &input;}
enum { MALLOC_CAP_8BIT=1 };
static uint32_t heap_caps_get_free_size(unsigned cap){assert(cap==MALLOC_CAP_8BIT);calls+="h";return heapAfter;}
struct Log {
    template<typename... A> void printf(const char* fmt,A... args){
        char b[256];const int n=std::snprintf(b,sizeof b,fmt,args...);
        assert(n>0&&n<(int)sizeof b);line=b;
    }
} Serial;
""" + body + r"""
static void reset(){
    calls.clear();line.clear();sound=1;setOk=setExact=beginOk=restoreOk=releaseOk=1;
}
int main(){
    CydTestLive live;
    for(int initial=0;initial<=1;++initial){
        for(int rng=0;rng<=1;++rng){
            reset();sound=initial;
            bool owned=false, rngOwned=false;int before=-1;
            assert(CydTestMission_arm(owned,before,rng?&rngOwned:nullptr));
            assert(owned&&before==initial&&sound==0&&rngOwned==(rng!=0));
            assert(calls==(rng?"gsmb":"gsm"));
            calls.clear();
            const auto c=CydTestMission_release(live,owned,before,rng?&rngOwned:nullptr);
            assert(c.released&&c.rngRestored&&c.soundRestored&&!owned&&!rngOwned&&sound==initial);
            assert(calls==(rng?"mlrsg":"mlsg"));
            CydTestMission_reportOwner(9U,1,c,rng!=0);
            assert(line==(rng?"[CYDTEST] LIVE-OWNER map=9 idle=1 root=retained soundRestored=1 rngRestored=1\n":"[CYDTEST] LIVE-OWNER map=9 idle=1 root=retained soundRestored=1\n"));
        }
    }
    reset();
    bool owned=false,rngOwned=false;int before=-1;
    setOk=0;
    assert(!CydTestMission_arm(owned,before,&rngOwned)&&owned&&!rngOwned&&calls=="gs");
    setOk=1;calls.clear();
    auto c=CydTestMission_release(live,owned,before,&rngOwned);
    assert(c.released&&c.soundRestored&&!owned&&calls=="mlsg");
    reset();beginOk=0;
    assert(!CydTestMission_arm(owned,before,&rngOwned)&&owned&&!rngOwned&&calls=="gsmb");
    calls.clear();
    c=CydTestMission_release(live,owned,before,&rngOwned);
    assert(c.released&&c.rngRestored&&c.soundRestored&&calls=="mlsg");
    reset();
    assert(CydTestMission_arm(owned,before,&rngOwned));
    releaseOk=restoreOk=setOk=0;calls.clear();
    c=CydTestMission_release(live,owned,before,&rngOwned);
    assert(!c.released&&!c.rngRestored&&!c.soundRestored&&!owned&&!rngOwned&&calls=="mlrs");
    CydTestMission_reportOwner(1U,0,c,true);
    assert(line=="[CYDTEST] LIVE-OWNER map=1 idle=0 root=retained soundRestored=0 rngRestored=0\n");
    reset();
    assert(CydTestMission_arm(owned,before));
    setExact=0;calls.clear();
    c=CydTestMission_release(live,owned,before);
    assert(c.released&&!c.soundRestored&&!owned&&calls=="mlsg");
    reset();
    c=CydTestMission_release(live,owned,before,&rngOwned);
    assert(c.released&&c.soundRestored&&c.rngRestored&&calls=="l");
    // Sequence continuity is checked after the real queue call.
    uint32_t seq=0;
    calls.clear();
    assert(CydTestMission_queue(live,80,59,7,seq)&&seq==1&&calls=="q");
    assert(queueX==80&&queueY==59&&queueAction==7);
    queueSeq=3;
    assert(!CydTestMission_queue(live,80,32,8,seq)&&seq==1);
    queueSeq=2;queueOk=0;
    assert(!CydTestMission_queue(live,80,32,8,seq)&&seq==1);
    queueOk=1;
    assert(CydTestMission_queue(live,80,32,8,seq)&&seq==2);
    for(int p=0;p<=3;++p)for(int v=0;v<=3;++v)for(int busy=0;busy<=1;++busy){
        pollStatus=(CydTestResult)p;serviceStatus=(CydTestResult)v;lampBusy=busy;
        calls.clear();
        const auto expect=p!=CYD_TEST_PASS?pollStatus:!busy?CYD_TEST_PASS:v==CYD_TEST_FAIL?CYD_TEST_FAIL:CYD_TEST_AGAIN;
        assert(CydTestMission_pollSettled(live)==expect);
        assert(calls==(p!=CYD_TEST_PASS?"p":busy?"ptv":"pt"));
        for(int pending=0;pending<=1;++pending){
            input.pending=pending;calls.clear();
            assert(CydTestMission_serviceIdle(live)==(v!=CYD_TEST_PASS?serviceStatus:pending||busy?CYD_TEST_AGAIN:CYD_TEST_PASS));
            assert(calls==(v!=CYD_TEST_PASS?"v":pending?"vi":"vit"));
        }
    }
    for(int rng=0;rng<=1;++rng)for(int wasSeen=0;wasSeen<=1;++wasSeen)
    for(int exact=0;exact<=1;++exact)for(int unsafe=0;unsafe<=1;++unsafe)
    for(int complete=0;complete<=1;++complete)for(int released=0;released<=1;++released){
        reset();bool seen=wasSeen;owned=false;rngOwned=false;
        assert(CydTestMission_arm(owned,before,rng?&rngOwned:nullptr));
        heapAfter=exact?100:99;releaseOk=released;calls.clear();
        const bool ok=released&&!unsafe&&(!wasSeen||exact);
        assert(CydTestMission_finish(9,live,owned,before,rng?&rngOwned:nullptr,unsafe,complete,seen,100)==ok);
        assert(seen==(wasSeen||(ok&&complete)));
        assert(calls==(rng?"mlrsgh":"mlsgh")&&!owned&&!rngOwned);
        assert(line.find(ok?"idle=1":"idle=0")!=std::string::npos);
    }
}
"""
with tempfile.TemporaryDirectory() as d:
    p = Path(d) / "transaction.cpp"
    exe = Path(d) / "transaction"
    p.write_text(program)
    subprocess.run(["c++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
                    "-DDOOMRPG_CYD_TEST_RUNNER=1", "-I"+str(root/"include"),
                    str(p), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print("P7b/P7h2 mission transaction: ordered audio/RNG release, sequence, cooperative status and repeat plateau PASS")
