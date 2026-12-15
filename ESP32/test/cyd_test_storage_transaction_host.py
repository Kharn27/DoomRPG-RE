#!/usr/bin/env python3
"""P7h5d: exact historical source inversion and actual diagnostic lease leaves.
The host injects counted path/SD faults, not real filesystem or hardware results.
"""
from pathlib import Path
import hashlib
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
source=(root/"ESP32/src/esp_native_gameplay_save.cpp").read_text()
MIGRATIONS=[
  [
    "    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0; // Preexisting files not owned and never removed.\n        return 0;\n    }\n",
    "    if(!cydTestMissionAcquire(clean))return 0; // Preexisting files not owned and never removed.\n",
    1
  ],
  [
    "    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0;\n        return 0;\n    }\n",
    "    if(!cydTestMissionAcquire(clean))return 0;\n",
    2
  ],
  [
    "    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    const bool removed=!SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);",
    "    const bool removed=cydTestMissionRemove();",
    1
  ],
  [
    "    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    *clean=!SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);",
    "    *clean=cydTestMissionRemove();",
    2
  ],
  [
    "namespace {\nbool missionWriteVersionFixture(uint16_t version, bool corruptCrc) {",
    "namespace {\n// Shared diagnostic slot-10 lease: admission never deletes preexisting data.\n// Callers retain their historical selector preconditions and rollback order.\n__attribute__((noinline,noclone))\nbool cydTestMissionAcquire(int* clean) {\n    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0;\n        return 0;\n    }\n    return true;\n}\n// Only after successful acquisition of all three absent diagnostic paths.\n// Caller reasserts slot 10 after replacement-session reset when required.\n__attribute__((noinline,noclone))\nbool cydTestMissionRemove() {\n    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    return !SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);\n}\nbool missionWriteVersionFixture(uint16_t version, bool corruptCrc) {",
    1
  ]
]
SOURCE_BLOB="53cf51951911aa17490673e5c62f40739090236d"
# Exact P0f-b SAVE source with only the P7h5d refactor inverted.
# Preflight/result changes are intentional; diagnostic lease behavior is not.
SAVE_CONSOLIDATION_BLOB="c2a6e2cf544ad4f9beb5fff25ae053b25f1bdc49"

def restore(current):
    for old,new,count in reversed(MIGRATIONS):
        assert current.count(new)==count,new
        current=current.replace(new,old)
    data=current.encode()
    # Both are exact reviewed whole-file inverses, not a relaxed region hash.
    # The SAVE branch changed the codec/writer independently of P7h5d.
    digest=hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()
    assert digest in (SOURCE_BLOB, SAVE_CONSOLIDATION_BLOB), digest
    return current

historical=restore(source)
for old,new,count in MIGRATIONS:
    mutant=source.replace(new,"/* drift */"+new,1)
    assert mutant!=source
    try:
        restore(mutant)
    except AssertionError:
        pass
    else:
        raise AssertionError("inverse accepted drift")

def extract(signature):
    start=source.index(signature)
    begin=source.index("{",start)
    depth=0
    for i in range(begin,len(source)):
        depth+=(source[i]=="{")-(source[i]=="}")
        if depth==0:
            return source[start:i+1]
    raise AssertionError(signature)

# The old snippets are literal verified fragments, not reimplemented logic.
old_admit=MIGRATIONS[1][0]
old_remove=MIGRATIONS[2][0]
assert historical.count(old_admit)==2 and historical.count(old_remove)==1
leaf=extract("bool cydTestMissionAcquire(")+"\n"+extract("bool cydTestMissionRemove(")
prefix=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
static uint8_t activeSlot;
static char kSavePath[40],kTempPath[40],kBackupPath[40];
static const char* kLegacySavePath;
static const char* kLegacyBackupPath;
static const char* activeReadPath;
static unsigned occupied,denied,removeFail;
static std::vector<std::string> trace;
static void selectSaveSlot(uint8_t slot) {
    assert(slot==1U||slot==10U);
    activeSlot=slot;
    trace.push_back("S"+std::to_string(slot));
    std::snprintf(kSavePath,sizeof kSavePath,"/CYDTEST-slot%02u.sav",unsigned(slot));
    std::snprintf(kTempPath,sizeof kTempPath,"/CYDTEST-slot%02u.sav.tmp",unsigned(slot));
    std::snprintf(kBackupPath,sizeof kBackupPath,"/CYDTEST-slot%02u.sav.bak",unsigned(slot));
}
static unsigned bit(const char* p) {
    assert(activeSlot==10U);
    if(!std::strcmp(p,"/CYDTEST-slot10.sav"))return 1U;
    if(!std::strcmp(p,"/CYDTEST-slot10.sav.tmp"))return 2U;
    assert(!std::strcmp(p,"/CYDTEST-slot10.sav.bak"));return 4U;
}
namespace CydTestStorage {
bool allows(const char* p) {
    const unsigned b=bit(p);trace.push_back("A"+std::to_string(b));
    return !(denied&b);
}
}
struct FakeSD {
    bool exists(const char* p) {
        const unsigned b=bit(p);trace.push_back("E"+std::to_string(b));
        assert(!(denied&b));return occupied&b;
    }
    bool remove(const char* p) {
        const unsigned b=bit(p);trace.push_back("R"+std::to_string(b));
        assert(!(denied&b));
        if(removeFail&b)return false;
        occupied&=~b;return true;
    }
} SD;
"""
suffix=r"""
struct Result {
    bool ok;
    int clean;
    unsigned slot,files;
    bool readPath;
    std::vector<std::string> calls;
    bool operator==(const Result& b)const {
        return ok==b.ok&&clean==b.clean&&slot==b.slot&&files==b.files&&
            readPath==b.readPath&&calls==b.calls;
    }
};
static void reset(unsigned slot,unsigned files,unsigned reject,unsigned legacy,unsigned failure) {
    selectSaveSlot(static_cast<uint8_t>(slot));trace.clear();
    occupied=files;denied=reject;removeFail=failure;
    kLegacySavePath=(legacy&1U)?"foreign":nullptr;
    kLegacyBackupPath=(legacy&2U)?"foreign":nullptr;
    activeReadPath=nullptr;
}
static Result acquire(bool(*fn)(int*),unsigned files,unsigned reject,unsigned legacy) {
    reset(1U,files,reject,legacy,0U);
    int clean=0;
    const bool ok=fn(&clean);
    return {ok,clean,activeSlot,occupied,activeReadPath==kSavePath,trace};
}
static Result removeFiles(bool(*fn)(),unsigned files,unsigned failure) {
    reset(10U,files,0U,0U,failure);
    const bool ok=fn();
    return {ok,0,activeSlot,occupied,activeReadPath==kSavePath,trace};
}
int main() {
    unsigned admits=0,releases=0;
    for(unsigned files=0;files<8;++files)
        for(unsigned denied=0;denied<8;++denied)
            for(unsigned legacy=0;legacy<4;++legacy) {
                const auto a=acquire(oldAcquire,files,denied,legacy);
                const auto b=acquire(cydTestMissionAcquire,files,denied,legacy);
                assert(a==b);
                assert(b.ok==(!files&&!denied&&!legacy));
                assert(b.files==files&&b.slot==(b.ok?10U:1U));
                assert(b.clean==int(!b.ok&&!denied&&!legacy));
                assert(b.readPath==!b.ok);
                for(const auto& call:b.calls)assert(call[0]!='R');
                ++admits;
            }
    for(unsigned files=0;files<8;++files)
        for(unsigned fault=0;fault<8;++fault) {
            const auto a=removeFiles(oldRemove,files,fault);
            const auto b=removeFiles(cydTestMissionRemove,files,fault);
            assert(a==b&&b.files==(files&fault)&&b.ok==!(files&fault));
            assert(b.slot==10U&&!b.readPath);
            ++releases;
        }
    std::printf("P7h5d: %u exact slot admissions and %u exact cleanup outcomes, ordered path/IO/owner traces\n",admits,releases);
}
"""
old="bool oldAcquire(int* clean){\n"+old_admit+"    return true;\n}\n"
old+="bool oldRemove(){\n"+old_remove+"\n    return removed;\n}\n"
program=prefix+old+leaf+suffix
mutations=[
    ("&& !kLegacySavePath",""), # replaced by exact pattern below
    ("&&!kLegacyBackupPath",""),
    ("SD.exists(kSavePath)||",""),
    ("selectSaveSlot(1U);","selectSaveSlot(10U);"),
    ("*clean=paths?1:0;","*clean=0;"),
    ("if(SD.exists(kTempPath))(void)SD.remove(kTempPath);",""),
    ("if(SD.exists(kSavePath))(void)SD.remove(kSavePath);","if(SD.exists(kSavePath))(void)SD.remove(kBackupPath);"),
    ("return !SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);","return true;"),
]
mutations[0]=("&&!kLegacySavePath","")
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"storage.cpp";exe=Path(d)/"storage"
    cmd=["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)]
    p.write_text(program)
    subprocess.run(cmd,check=True)
    subprocess.run([str(exe)],cwd=d,check=True)
    for i,(before,after) in enumerate(mutations):
        assert leaf.count(before)==1,before
        mutant=leaf.replace(before,after,1)
        p.write_text(prefix+old+mutant+suffix)
        subprocess.run(cmd,check=True,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        assert subprocess.run([str(exe)],cwd=d,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL).returncode!=0,i
print("P7h5d actual diagnostic storage leaves: 8 compiled negative mutants PASS")
