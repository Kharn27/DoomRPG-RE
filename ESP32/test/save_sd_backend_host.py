#!/usr/bin/env python3
"""Real SD backend + adapter, fake Arduino SD and wrapped VFS stat, both namespaces."""
from pathlib import Path
import tempfile
import subprocess

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as td:
    d = Path(td)
    (d / "SD.h").write_text(r'''
#pragma once
#include <stdint.h>
#include <map>
#include <string>
#define FILE_READ "r"
struct File {};
struct SPIClass {};
enum {CARD_NONE, CARD_SD};
struct Entry { uint32_t bytes; bool known; bool good; bool fresh; bool directory; };
struct FakeSD {
    std::map<std::string, Entry> disk;
    unsigned calls=0, mounts=0, ends=0;
    bool ready=false, failMount=false, loseCard=false;
    bool begin(uint8_t, SPIClass&, uint32_t, const char* p) {
        ++mounts; if (std::string(p)!="/sd" || failMount) return false;
        ready=true; return true;
    }
    void end() { ++ends; ready=false; }
    int cardType() {return ready&&!loseCard?CARD_SD:CARD_NONE;}
    bool exists(const char* p) {++calls;return disk.count(p);}
    File open(const char*,const char*) {++calls;return File();}
    bool remove(const char* p) {++calls;return disk.erase(p)==1;}
    bool rename(const char* a,const char* b) {
        ++calls;if (!disk.count(a)||disk.count(b))return false;
        disk.emplace(b,disk.at(a));disk.erase(a);return true;
    }
};
static FakeSD SD;
''')
    (d / "test.cpp").write_text(r'''
#include "esp_save_sd_backend.h"
#include <cassert>
#include <cstdio>
#include <string>

using F=EspSaveFile;using S=EspSaveFileState;using P=EspSavePresence;
using R=EspSavePublishResult;
static unsigned stats=0;
static int statFault=0;
extern "C" int __wrap_stat(const char* p,struct stat* st) {
    ++stats;
    assert(std::string(p).find("/sd/")==0);
    if(statFault){errno=statFault;return -1;}
    auto it=SD.disk.find(p+3);
    if(it==SD.disk.end()){errno=ENOENT;return -1;}
    st->st_mode=it->second.directory?S_IFDIR:S_IFREG;
    st->st_size=it->second.bytes;
    errno=0;return 0;
}
struct Records {
    unsigned reads=0, headers=0, captures=0, writes=0, verifies=0;
    bool live=false, failCapture=false;
    bool knownHistoricalEnvelope(const char* p) {
        assert(!live);++headers;return SD.disk.at(p).known;
    }
    S readRecord(const char* p) {
        assert(!live);++reads;return SD.disk.at(p).good?S::Valid:S::Invalid;
    }
    bool capture(uint8_t n) {
        assert(!live&&n>=1&&n<=10);++captures;live=true;return !failCapture;
    }
    bool writeTemp(const char* p) {
        assert(live&&!SD.disk.count(p));++writes;
        SD.disk.emplace(p,Entry{5604,true,true,true,false});return true;
    }
    bool verify(const char* p) {
        assert(live);++verifies;return SD.disk.at(p).fresh;
    }
};
static std::string path(EspSaveSlot slot,F f,bool vfs=false) {
    char p[48];assert(slot.path(f,vfs,p));return p;
}
int main() {
    SPIClass spi;
    const auto space=EspSave_sdNamespace();
    const auto other=space==EspSaveNamespace::Gameplay?EspSaveNamespace::Diagnostic:
                                                      EspSaveNamespace::Gameplay;
    const EspSaveSlot slot{space,10};
    const auto p=path(slot,F::Primary),b=path(slot,F::Backup),t=path(slot,F::Temp);
    const auto vp=path(slot,F::Primary,true);
    using Backend=EspSaveSdBackend<Records>;
    {Records r;Backend io(slot,r);assert(!io.mounted());
     assert(EspSave_metadata(io,slot,F::Primary).presence==P::Unknown&&!stats);}
    SD.ready=true;
    assert(!EspSaveSdMount::begin(5,spi,1)&&!SD.mounts);
    SD.ready=false;SD.failMount=true;
    assert(!EspSaveSdMount::begin(5,spi,1)&&SD.mounts==1);
    SD.failMount=false;assert(EspSaveSdMount::begin(5,spi,1)&&SD.mounts==2);
    unsigned paths=0, transactions=0, refusals=0;
    for(unsigned n=1;n<=10;++n) {
        const EspSaveSlot selected{space,uint8_t(n)};
        Records r;Backend io(selected,r);assert(io.mounted());
        assert(!EspSaveSdMount::end()&&!EspSaveSdMount::begin(5,spi,1));
        Records second;Backend competing(selected,second);assert(!competing.mounted());
        for(auto f:{F::Primary,F::Backup,F::Temp}){
            assert(EspSave_metadata(io,selected,f).presence==P::Missing);++paths;
        }
        struct stat st{};int err=0;const unsigned before=stats;
        const std::string wrong=path({other,uint8_t(n)},F::Primary,true);
        const char* denied[]={nullptr,"/sd/","/sd/CYDTEST.cfg","/sd/../file",
                             wrong.c_str(),vp.c_str()};
        for(unsigned i=0;i<5;++i)
            assert(io.statPath(denied[i],st,err)==-1&&err==EACCES);
        if(n!=10)assert(io.statPath(denied[5],st,err)==-1&&err==EACCES);
        assert(stats==before);
        assert(!io.erase(p.c_str())&&!io.capture(n==10?1:10));
    }
    {Records r;Backend io({other,10},r);assert(!io.mounted());
     assert(EspSave_metadata(io,{other,10},F::Primary).presence==P::Unknown);}
    for(int e:{EIO,ENODEV,EACCES,ENOMEM,EINVAL,ETIMEDOUT}) {
        Records r;Backend io(slot,r);statFault=e;
        assert(EspSave_metadata(io,slot,F::Primary).presence==P::Unknown);
        EspSaveSlotAdapter<Backend> adapter(io,slot);
        assert(adapter.run()==R::RefusedPreserved&&!r.captures);++refusals;
        statFault=0;
    }
    for(unsigned mode=0;mode<5;++mode) {
        SD.disk.clear();SD.disk[b]={5604,true,true,false,false};
        if(mode==0)SD.disk[p]={5604,false,false,false,false}; // same-size future
        if(mode==1)SD.disk[p]={17,false,false,false,false}; // unknown length
        if(mode==2)SD.disk[p]={5604,true,false,false,true}; // directory
        if(mode==3)SD.loseCard=true;
        Records r;Backend io(slot,r);
        if(mode==4)r.failCapture=true;
        EspSaveSlotAdapter<Backend> adapter(io,slot);
        const unsigned calls=SD.calls;
        assert(adapter.run()==R::RefusedPreserved&&SD.calls==calls&&SD.disk.at(b).good);
        if(mode<=2)assert(!r.reads||r.reads==1);
        if(mode==4)assert(io.readRecord(b.c_str())==S::Indeterminate);
        SD.loseCard=false;++refusals;
    }
    for(unsigned mode=0;mode<4;++mode){
        SD.disk.clear();
        if(mode==1)SD.disk[p]={5604,true,true,false,false};
        if(mode>=2)SD.disk[b]={5604,true,true,false,false};
        if(mode==3)SD.disk[p]={5604,true,false,false,false};
        SD.disk[t]={17,false,false,false,false}; // reserved stale scratch
        Records r;Backend io(slot,r);EspSaveSlotAdapter<Backend> adapter(io,slot);
        assert(adapter.run()==R::Committed&&SD.disk.size()==1&&SD.disk.at(p).fresh);
        assert(r.captures==1&&r.writes==1&&r.verifies==2);
        unsigned calls=SD.calls;
        assert(io.readRecord(p.c_str())==S::Indeterminate);
        assert(!io.move(p.c_str(),t.c_str())&&!io.erase("/CYDTEST.cfg"));
        assert(!io.writeTemp(p.c_str())&&!io.verify(b.c_str())&&SD.calls==calls);
        SD.loseCard=true;assert(!io.mounted()&&!io.erase(p.c_str()));
        SD.loseCard=false;++transactions;
    }
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    {CydTestStorage::Guard g;struct stat st{};int err=0;unsigned before=stats;
     assert(g.statPath("/sd/DoomRPG-ESP32-slot01.sav",st,err)==-1&&err==EACCES);
     assert(g.statPath("/sd//CYDTEST-slot01.sav",st,err)==-1&&err==EACCES);
     assert(g.statPath("/sd/CYDTEST-slot01.sav/../CYDTEST.cfg",st,err)==-1&&err==EACCES);
     assert(stats==before);}
#endif
    assert(EspSaveSdMount::end()&&SD.ends==1);
    {Records r;Backend io(slot,r);assert(!io.mounted());}
    assert(EspSaveSdMount::begin(5,spi,1)&&EspSaveSdMount::end());
    assert(paths==30&&transactions==4&&refusals==11);
    printf("PASS P0e-b3b namespace=%u paths=%u published=%u refused=%u\n",
        unsigned(space),paths,transactions,refusals);
}
''')
    for diagnostic in (0, 1):
        binary = d / ("test-" + str(diagnostic))
        subprocess.run(["c++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
                        "-DDOOMRPG_CYD_TEST_RUNNER=" + str(diagnostic),
                        "-I" + td, "-I" + str(root / "include"),
                        "-I" + str(root / "src"), str(d / "test.cpp"),
                        "-Wl,--wrap=stat", "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True)
