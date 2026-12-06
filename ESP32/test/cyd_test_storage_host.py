#!/usr/bin/env python3
"""Exercise real diagnostic SD allowlist and guard against a counted fake SD."""
from pathlib import Path
import tempfile
import subprocess
root=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as td:
    d=Path(td)
    (d/"SD.h").write_text(r'''
#pragma once
#define FILE_READ "r"
struct File { bool valid=false; explicit operator bool() const {return valid;} bool isDirectory() const {return valid;} void close() {} };
struct FakeSD {
    unsigned calls=0;
    bool exists(const char*) {++calls;return true;}
    bool mkdir(const char*) {++calls;return true;}
    File open(const char*,const char* = FILE_READ) {++calls;File f;f.valid=true;return f;}
    bool remove(const char*) {++calls;return true;}
    bool rename(const char*,const char*) {++calls;return true;}
};
static FakeSD SD;
''')
    (d/"test.cpp").write_text(r'''
#include <cassert>
#include <cstdio>
#include "cyd_test_storage.h"
int main() {
    CydTestStorage::Guard g;
    const char* denied[]={nullptr,"","/","/DoomRPG-ESP32.sav","/DoomRPG-ESP32.sav.bak",
        "/DoomRPG-ESP32-slot01.sav","/DoomRPG-ESP32-slot10.sav.tmp","/DoomRPG-ESP32.cfg",
        "/DoomRPG-ESP32.cfg.bak","/CYDTEST-slot00.sav","/CYDTEST-slot11.sav","/CYDTEST-slot",
        "/CYDTEST-slot0","/CYDTEST-slot01.sav/../DoomRPG-ESP32.sav","/CYDTEST-slot01.sav.extra",
        "/CYDTEST.cfg/../DoomRPG-ESP32.cfg","/cydtest-slot01.sav","//CYDTEST-slot01.sav"};
    for(auto p:denied){
        assert(!CydTestStorage::allows(p)&&!g.exists(p)&&!g.open(p).valid&&!g.remove(p));
        assert(!g.rename(p,"/CYDTEST.cfg")&&!g.rename("/CYDTEST.cfg",p));
    }
    assert(SD.calls==0);
    for(unsigned slot=1;slot<=10;++slot){
        for(auto suffix: {".sav",".sav.tmp",".sav.bak"}){
            char p[48];snprintf(p,sizeof(p),"/CYDTEST-slot%02u%s",slot,suffix);
            assert(CydTestStorage::allows(p)&&g.exists(p)&&g.open(p).valid&&g.remove(p));
            assert(g.rename(p,"/CYDTEST.cfg"));
        }
    }
    for(auto p:{"/CYDTEST.cfg","/CYDTEST.cfg.tmp","/CYDTEST.cfg.bak"}){
        assert(CydTestStorage::allows(p)&&g.exists(p)&&g.open(p).valid&&g.remove(p));
    }
    assert(SD.calls==129);
    for(unsigned slot=1;slot<=10;++slot){
        for(auto suffix: {".sav",".sav.tmp",".sav.bak"}){
            char p[52];snprintf(p,sizeof(p),"/CYDTEST-saves/CYDTEST-slot%02u%s",slot,suffix);
            assert(CydTestStorage::allows(p)&&g.exists(p)&&g.open(p).valid&&g.remove(p));
        }
    }
    for(auto p:{"/doomrpg/sav/DoomRPG-ESP32-slot01.sav","/CYDTEST-saves","/CYDTEST-saves/../CYDTEST-slot01.sav","/CYDTEST-saves/CYDTEST-slot01.sav/../x","/CYDTEST-saves//CYDTEST-slot01.sav"}){
        assert(!CydTestStorage::allows(p));
    }
    assert(SD.calls==219);
    assert(g.ensureSaveDirectory()&&SD.calls==221);
    using namespace EspNativeSaveStorage;
    char path[52];
    slotPath(path,sizeof(path),10,false,false,".bak");
    assert(!strcmp(path,"/doomrpg/sav/DoomRPG-ESP32-slot10.sav.bak"));
    slotPath(path,sizeof(path),1,false,true,"");
    assert(!strcmp(path,"/DoomRPG-ESP32-slot01.sav"));
    const char* p[]={"new","newbak","root","rootbak","single","singlebak"};
    // Exhaustive presence/validity combinations, same chooser as LOAD/preview.
    for(unsigned mask=0;mask<64;++mask)for(unsigned valid=0;valid<64;++valid){
        auto index=[&](const char* name){unsigned i=0;while(i<6&&strcmp(p[i],name))++i;return i;};
        auto exists=[&](const char* name){return (mask&(1U<<index(name)))!=0;};
        auto readable=[&](const char* name){assert(exists(name));return (valid&(1U<<index(name)))!=0;};
        bool occupied=false,recovered=false;
        const char* got=choose(p[0],p[1],p[2],p[3],p[4],p[5],exists,readable,&occupied,&recovered);
        unsigned want=6,limit=(mask&3U)?2U:6U;
        for(unsigned i=0;i<limit;++i)if((mask&valid)&(1U<<i)){want=i;break;}
        assert(got==(want<6?p[want]:nullptr));
        assert(occupied==(mask!=0)&&recovered==(want<6&&(want&1U)));
    }
}
'''.replace('#include <cstdio>','#include <cstdio>\n#include <initializer_list>'))
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",
        "-DDOOMRPG_CYD_TEST_RUNNER=1","-I"+td,"-I"+str(root/"include"),
        str(d/"test.cpp"),"-o",str(d/"test")],check=True)
    subprocess.run([str(d/"test")],check=True)
print("CYD storage allowlist: 33 allowed paths, denied IO never reaches fake SD")
