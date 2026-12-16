#!/usr/bin/env python3
"""P0e-c2: real V12 transport and transaction owner, controlled SD/capture.

The original six last-good-loss witnesses now require preservation. Codec
validity and gameplay capture are separate oracles; no physical FAT claim.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")

def extract(first, following):
    start = SOURCE.index("bool " + first + "(")
    end = SOURCE.index("bool " + following + "(", start + 1)
    return SOURCE[start:end]

PRE = r'''
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <sys/stat.h>
#include "esp_save_publication.h"

using Bytes = std::vector<uint8_t>;
static std::map<std::string, Bytes> disk;
static std::map<std::string, unsigned> fail;
static const char* kSavePath = "/DoomRPG-ESP32-slot02.sav";
static const char* kBackupPath = "/DoomRPG-ESP32-slot02.sav.bak";
static const char* kTempPath = "/DoomRPG-ESP32-slot02.sav.tmp";
static const char* kLegacySavePath = "/DoomRPG-ESP32.sav";
static const char* kLegacyBackupPath = "/DoomRPG-ESP32.sav.bak";
static const char* activeReadPath = nullptr;
static uint8_t activeSlot = 2;
static constexpr int FILE_WRITE = 1, FILE_READ = 2;
static constexpr size_t kRecordBytesV11 = 5604;
static bool writeWindow=false;
static unsigned windows=0, fatOperations=0;
static void fatMutation(){assert(writeWindow);++fatOperations;}
static bool fault(const std::string& op) {
    auto it = fail.find(op);
    if (it == fail.end() || it->second == 0) return false;
    --it->second;
    return true;
}
static std::string key(const char* op,const char* path) {
    return std::string(op)+":"+path;
}
struct File {
    std::string path;
    size_t cursor = 0;
    bool valid = false;
    bool writable = false;
    explicit operator bool() const { return valid; }
    size_t size() const { return disk.at(path).size(); }
    size_t write(const uint8_t* src, size_t n) {
        assert(writable);fatMutation();
        if (fault(key("write",path.c_str()))) n /= 2;
        auto& dst = disk.at(path);
        dst.insert(dst.end(), src, src+n);
        return n;
    }
    size_t read(uint8_t* dst, size_t n) {
        auto& src = disk.at(path);
        n = std::min(n, src.size()-cursor);
        if (fault(key("read",path.c_str()))) n /= 2;
        std::memcpy(dst,src.data()+cursor,n);cursor+=n;return n;
    }
    void flush() {assert(writable);fatMutation();}
    void close() {if(writable)fatMutation();valid=false;}
};
struct SPIClass {};
enum {CARD_NONE,CARD_SD};
struct SDStub {
    bool ready=false;
    bool begin(uint8_t,SPIClass&,uint32_t,const char* p) {
        assert(!strcmp(p,"/sd"));ready=true;return true;
    }
    int cardType(){return ready?CARD_SD:CARD_NONE;}
    void end(){ready=false;}
    bool exists(const char* p) { return p && disk.count(p); }
    bool remove(const char* p) {
        fatMutation();
        if(fault(key("remove",p)))return false;
        const bool erased=disk.erase(p)==1;
        return erased&&!fault(key("remove-after",p));
    }
    bool rename(const char* a,const char* b) {
        fatMutation();
        if(fault(key("rename",a)+":"+b)||!exists(a)||exists(b))return false;
        disk[b]=disk.at(a);disk.erase(a);
        return !fault(key("rename-after",a)+":"+b);
    }
    File open(const char* p,int mode) {
        if(mode==FILE_WRITE)fatMutation();
        if(fault(key(mode==FILE_WRITE?"open-write":"open-read",p)))return {};
        if(mode==FILE_WRITE)disk[p];
        if(!exists(p))return {};
        return {p,0,true,mode==FILE_WRITE};
    }
};
static SDStub SD;
extern "C" int __wrap_stat(const char* p,struct stat* st) {
    assert(!strncmp(p,"/sd/",4));
    if(fault(key("stat",p+3))){errno=EIO;return -1;}
    auto it=disk.find(p+3);
    if(it==disk.end()){errno=ENOENT;return -1;}
    st->st_mode=S_IFREG;st->st_size=it->second.size();errno=0;return 0;
}
#define DOOMRPG_ESP_SD_AUDIO_GATE_H
namespace EspSdAudioGate {
struct MainGuard {
    bool writing=false;
    ~MainGuard(){assert(!writing);}
    void prepareWrite(){assert(!writing&&!writeWindow);writing=writeWindow=true;++windows;}
    void finishWrite(const char*){assert(writing&&writeWindow);writing=writeWindow=false;}
    void checkpoint(){assert(!writing&&!writeWindow);}
};
}
#include "esp_save_sd_backend.h"
struct NativeSaveRecordV5 { uint8_t bytes[1356]; };
struct EspNativeGameplayCrateTransformSnapshot { uint8_t bytes[176]; };
struct EspMapAutomapSnapshot { uint8_t bytes[404]; };
struct NativeSaveRecordV9Tail { uint8_t bytes[3508]; };
struct EspPlayerLevelProgress { uint8_t bytes[16]; };
struct EspNativeGameplayMonsterDropSnapshot { uint8_t bytes[144]; };
static const Bytes oldRecord(kRecordBytesV11,0x11);
static const Bytes newRecord(kRecordBytesV11,0x22);
static const Bytes badRecord(kRecordBytesV11,0xff);
struct LoadedSaveRecord { uint8_t marker; };
static union {LoadedSaveRecord loaded;NativeSaveRecordV5 write;} saveWorkspace;
static bool captureStarted=false, captureRefused=false;
static unsigned oldReads=0, captures=0;
static bool knownHistoricalEnvelope(const char* p) {
    assert(!captureStarted);
    const auto& d=disk.at(p);
    return d==oldRecord||d==newRecord||d==badRecord;
}
static EspSaveFileState readRecordPathState(const char* p,LoadedSaveRecord* out) {
    assert(!captureStarted);++oldReads;
    const auto& d=disk.at(p);
    out->marker=d.front(); // deliberately aliases new capture prefix
    return d==oldRecord||d==newRecord?EspSaveFileState::Valid:EspSaveFileState::Invalid;
}
static bool readRecordPath(const char* p,LoadedSaveRecord* out) {
    if(!p||!SD.exists(p))return false;
    const auto& d=disk.at(p);
    if(d!=oldRecord&&d!=newRecord)return false;
    out->marker=d.front();return true;
}
static bool captureRecord(NativeSaveRecordV5* p,EspNativeGameplayCrateTransformSnapshot* c,
    EspMapAutomapSnapshot* a,NativeSaveRecordV9Tail* t,EspPlayerLevelProgress* g,
    EspNativeGameplayMonsterDropSnapshot* d) {
    assert(!captureStarted);captureStarted=true;++captures;
    std::memset(p,0x22,sizeof(*p));std::memset(c,0x22,sizeof(*c));
    std::memset(a,0x22,sizeof(*a));std::memset(t,0x22,sizeof(*t));
    std::memset(g,0x22,sizeof(*g));std::memset(d,0x22,sizeof(*d));
    return !captureRefused;
}
'''

POST = r'''
using R=EspSavePublishResult;
static void reset() {
    disk.clear();fail.clear();activeReadPath=nullptr;activeSlot=2;
    captureStarted=captureRefused=false;oldReads=captures=0;
}
static R commit() {
    SaveCurrentRecords transaction(activeSlot);
    const unsigned beforeWindows=windows,beforeOps=fatOperations;
    const auto result=transaction.publish();
    assert(!writeWindow&&windows-beforeWindows==fatOperations-beforeOps);
    return result;
}
static uint8_t readBest(const char* expected=nullptr,bool expectedBackup=false) {
    LoadedSaveRecord record{};
    bool recovered=false;
    if(!readBestRecord(&record,&recovered))return 0;
    assert(expected&&!strcmp(expected,activeReadPath));
    assert(recovered==expectedBackup);return record.marker;
}
static bool hasGood() {
    for(auto p:{kSavePath,kBackupPath})if(disk.count(p)&&
        (disk.at(p)==oldRecord||disk.at(p)==newRecord))return true;
    return false;
}
int main() {
    SPIClass spi;assert(EspSaveSdMount::begin(5,spi,1));
    reset();disk[kSavePath]=oldRecord;
    assert(commit()==R::Committed&&readBest(kSavePath)==0x22&&oldReads==1&&captures==1);
    assert(!SD.exists(kBackupPath)&&!SD.exists(kTempPath));
    reset();assert(commit()==R::Committed&&readBest(kSavePath)==0x22);
    const std::string failures[]={key("open-write",kTempPath),key("write",kTempPath),
        key("open-read",kTempPath),key("read",kTempPath),
        key("rename",kSavePath)+":"+kBackupPath,key("rename",kTempPath)+":"+kSavePath,
        key("open-read",kSavePath),key("read",kSavePath)};
    for(const auto& op:failures){
        reset();disk[kSavePath]=oldRecord;fail[op]=1;
        auto r=commit();assert(r!=R::Committed&&r!=R::CommittedCleanupPending&&fail[op]==0);
        assert(hasGood());
        if(disk.count(kSavePath)&&disk.at(kSavePath)==newRecord)
            assert(disk.at(kBackupPath)==oldRecord&&readBest(kSavePath)==0x22);
        else if(disk.count(kSavePath))assert(readBest(kSavePath)==0x11);
        else assert(readBest(kBackupPath,true)==0x11);
    }
    reset();disk[kSavePath]=oldRecord;
    fail[key("rename",kTempPath)+":"+kSavePath]=1;
    fail[key("rename",kBackupPath)+":"+kSavePath]=1;
    assert(commit()==R::RecoveryRequired&&readBest(kBackupPath,true)==0x11);
    assert(fail[key("rename",kBackupPath)+":"+kSavePath]==1); // no compensating rename
    for(bool corruptPrimary:{false,true})
        for(auto op:{"open-write","write","read"}){
            reset();disk[kBackupPath]=oldRecord;
            if(corruptPrimary)disk[kSavePath]=badRecord;
            assert(readBest(kBackupPath,true)==0x11);
            fail[key(op,kTempPath)]=1;
            assert(commit()==R::RefusedPreserved&&fail[key(op,kTempPath)]==0);
            assert(disk.at(kBackupPath)==oldRecord&&readBest(kBackupPath,true)==0x11);
        }
    reset();disk[kTempPath]=newRecord;assert(readBest()==0);
    reset();disk[kSavePath]=badRecord;disk[kBackupPath]=oldRecord;
    disk[kLegacySavePath]=newRecord;activeSlot=1;
    assert(readBest(kBackupPath,true)==0x11);disk.erase(kBackupPath);
    assert(readBest(kLegacySavePath)==0x22);disk.erase(kLegacySavePath);
    disk[kLegacyBackupPath]=oldRecord;assert(readBest(kLegacyBackupPath,true)==0x11);
    activeSlot=2;assert(readBest()==0);
    reset();disk[kSavePath]=oldRecord;disk[kTempPath]=newRecord;
    fail[key("remove",kTempPath)]=1;
    assert(commit()==R::RefusedPreserved&&readBest(kSavePath)==0x11);
    reset();disk[kSavePath]=oldRecord;fail[key("remove",kBackupPath)]=1;
    assert(commit()==R::CommittedCleanupPending&&readBest(kSavePath)==0x22);
    assert(disk.at(kBackupPath)==oldRecord);
    reset();disk[kSavePath]={0xff};disk[kBackupPath]=oldRecord;
    assert(commit()==R::RefusedPreserved&&!captures&&disk.at(kBackupPath)==oldRecord);
    reset();disk[kSavePath]=oldRecord;captureRefused=true;
    assert(commit()==R::RefusedPreserved&&disk.size()==1&&readBest(kSavePath)==0x11);
    reset();disk[kBackupPath]=oldRecord;fail[key("stat",kSavePath)]=1;
    assert(commit()==R::RefusedPreserved&&!captures&&disk.at(kBackupPath)==oldRecord);
    // A FAT operation can take effect even if its API returns false.
    reset();disk[kSavePath]=oldRecord;disk[kBackupPath]=oldRecord;
    fail[key("remove-after",kBackupPath)]=1;
    assert(commit()==R::RefusedPreserved&&readBest(kSavePath)==0x11&&!disk.count(kBackupPath));
    reset();disk[kSavePath]=oldRecord;
    fail[key("rename-after",kSavePath)+":"+kBackupPath]=1;
    assert(commit()==R::RecoveryRequired&&readBest(kBackupPath,true)==0x11);
    reset();disk[kBackupPath]=oldRecord;
    fail[key("rename-after",kTempPath)+":"+kSavePath]=1;
    assert(commit()==R::RecoveryRequired&&readBest(kSavePath)==0x22&&disk.at(kBackupPath)==oldRecord);
    reset();disk[kSavePath]=oldRecord;
    fail[key("remove-after",kBackupPath)]=1;
    assert(commit()==R::CommittedCleanupPending&&readBest(kSavePath)==0x22&&!disk.count(kBackupPath));
    assert(windows==fatOperations&&windows>0);
    assert(EspSaveSdMount::end());
    std::puts("PASS P0e-c2 real transaction: 2 success, 8 single faults, "
              "1 no-rollback witness, 6 last-good preserved, legacy/slot/temp isolation, "
              "append rejection, cleanup pending, unknown/capture/stat refusal");
    std::printf("PASS P0e-c3 after-effect=4 FAT-windows=%u FAT-operations=%u\n",windows,fatOperations);
}
'''

def main():
    bodies = extract("readBestRecord", "writeExactV8") + extract("writeExactCurrent", "readCrateSection")
    owner = SOURCE[SOURCE.index("struct SaveCurrentRecords {"):SOURCE.index("bool saveNow(void) {")]
    with tempfile.TemporaryDirectory(prefix="doom-save-p0c2-") as directory:
        root=Path(directory)
        (root/"SD.h").write_text("#pragma once\n",encoding="utf-8")
        cpp=root/"transaction.cpp";exe=root/"transaction"
        cpp.write_text(PRE+bodies+owner+POST,encoding="utf-8")
        subprocess.run(["c++","-std=c++17","-Wall","-Wextra","-Werror",
                        "-I"+str(root),"-I"+str(ROOT/"include"),"-I"+str(ROOT/"src"),
                        str(cpp),"-Wl,--wrap=stat","-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)

if __name__=="__main__":
    main()
