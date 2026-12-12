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
print("P7b mission transaction: ordered audio/RNG release, partial arm, failed release and exact historical witness PASS")
