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
struct File { bool valid=false; };
struct FakeSD {
    unsigned calls=0;
    bool exists(const char*) {++calls;return true;}
    File open(const char*,const char*) {++calls;File f;f.valid=true;return f;}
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
        "/DoomRPG-ESP32.cfg.bak","/CYDTEST-slot00.sav","/CYDTEST-slot21.sav","/CYDTEST-slot",
        "/CYDTEST-slot0","/CYDTEST-slot99.sav","/CYDTEST-slot200.sav","/CYDTEST-slot2a.sav","/CYDTEST-slot01.sav/../DoomRPG-ESP32.sav","/CYDTEST-slot01.sav.extra",
        "/CYDTEST.cfg/../DoomRPG-ESP32.cfg","/cydtest-slot01.sav","//CYDTEST-slot01.sav"};
    for(auto p:denied){
        assert(!CydTestStorage::allows(p)&&!g.exists(p)&&!g.open(p).valid&&!g.remove(p));
        assert(!g.rename(p,"/CYDTEST.cfg")&&!g.rename("/CYDTEST.cfg",p));
    }
    assert(SD.calls==0);
    for(unsigned slot=1;slot<=20;++slot){
        for(auto suffix: {".sav",".sav.tmp",".sav.bak"}){
            char p[48];snprintf(p,sizeof(p),"/CYDTEST-slot%02u%s",slot,suffix);
            assert(CydTestStorage::allows(p)&&g.exists(p)&&g.open(p).valid&&g.remove(p));
            assert(g.rename(p,"/CYDTEST.cfg"));
        }
    }
    for(auto p:{"/CYDTEST.cfg","/CYDTEST.cfg.tmp","/CYDTEST.cfg.bak"}){
        assert(CydTestStorage::allows(p)&&g.exists(p)&&g.open(p).valid&&g.remove(p));
    }
    assert(SD.calls==249);
}
'''.replace('#include <cstdio>','#include <cstdio>\n#include <initializer_list>'))
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",
        "-DDOOMRPG_CYD_TEST_RUNNER=1","-I"+td,"-I"+str(root/"include"),
        str(d/"test.cpp"),"-o",str(d/"test")],check=True)
    subprocess.run([str(d/"test")],check=True)
print("CYD storage allowlist: 63 allowed paths, denied IO never reaches fake SD")
