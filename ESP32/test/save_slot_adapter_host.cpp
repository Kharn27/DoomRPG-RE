#include "esp_save_slot_adapter.h"
#include <cassert>
#include <cstring>
#include <map>
#include <string>

using State = EspSaveFileState;
using Result = EspSavePublishResult;
using File = EspSaveFile;
using Space = EspSaveNamespace;
using Presence = EspSavePresence;
struct Entry { uint32_t bytes; State state; bool directory = false; bool fresh = false; };
struct Backend {
    std::map<std::string, Entry> disk;
    bool mountedFlag = true, liveCapture = false, rejectCapture = false;
    bool shortMetadata = false, failMove = false, lieErase = false, failVerify = false;
    int statError = 0;
    unsigned reads = 0, captures = 0, mutations = 0, stats = 0;
    bool mounted() const { return mountedFlag; }
    int statPath(const char* path, struct stat& st, int& err) {
        ++stats;
        assert(std::strncmp(path, "/sd/", 4) == 0);
        if (statError) { err=statError;return -1; }
        auto it=disk.find(path+3);
        if(it==disk.end()) {err=ENOENT;return -1;}
        st.st_mode=it->second.directory?S_IFDIR:S_IFREG;
        st.st_size=it->second.bytes+(shortMetadata&&reads?1:0);
        return 0;
    }
    State readRecord(const char* p) {
        assert(!liveCapture); ++reads;return disk.at(p).state;
    }
    bool capture(uint8_t slot) {
        assert(!liveCapture && slot>=1 && slot<=10);++captures;
        if(rejectCapture)return false;
        liveCapture=true;return true;
    }
    bool erase(const char* p) {
        assert(liveCapture);++mutations;
        if(!lieErase)disk.erase(p);
        return true;
    }
    bool move(const char* a,const char* b) {
        assert(liveCapture && disk.count(a) && !disk.count(b));++mutations;
        if(failMove)return false;
        disk.emplace(b,disk.at(a));disk.erase(a);return true;
    }
    bool writeTemp(const char* p) {
        assert(liveCapture && !disk.count(p));++mutations;
        disk.emplace(p,Entry{5604,State::Valid,false,true});return true;
    }
    bool verify(const char* p) {
        assert(liveCapture);return !failVerify && disk.at(p).fresh;
    }
};
static std::string path(EspSaveSlot slot,File f) {
    char p[48];assert(slot.path(f,false,p));return p;
}
int main() {
    unsigned paths=0, success=0, refusals=0, recovery=0;
    for(auto space:{Space::Gameplay,Space::Diagnostic})for(unsigned n=1;n<=10;++n) {
        const EspSaveSlot slot{space,uint8_t(n)};
        for(auto f:{File::Primary,File::Backup,File::Temp}) {
            char a[48], b[48];assert(slot.path(f,false,a)&&slot.path(f,true,b));
            assert(std::string(b)==std::string("/sd")+a);
            const std::string expected=(space==Space::Gameplay?"/DoomRPG-ESP32-slot":"/CYDTEST-slot")
                + std::string(n<10?"0":"")+std::to_string(n)+".sav"
                +(f==File::Backup?".bak":f==File::Temp?".tmp":"");
            assert(a==expected);++paths;
        }
        for(unsigned initial=0;initial<4;++initial) {
            Backend io;
            auto p=path(slot,File::Primary),b=path(slot,File::Backup),t=path(slot,File::Temp);
            if(initial==1)io.disk[p]={5444,State::Valid};
            if(initial>=2)io.disk[b]={5604,State::Valid};
            if(initial==3)io.disk[p]={5604,State::Invalid};
            io.disk[t]={132,State::Invalid};
            EspSaveSlotAdapter<Backend> adapter(io,slot);
            assert(adapter.run()==Result::Committed);
            assert(io.captures==1 && io.disk.size()==1 && io.disk.at(p).fresh);
            assert(adapter.run()==Result::RefusedPreserved);++success;
        }
    }
    const EspSaveSlot slot{Space::Diagnostic,10};
    const auto p=path(slot,File::Primary),b=path(slot,File::Backup),t=path(slot,File::Temp);
    for(int e:{EIO,ENODEV,EACCES,ENOMEM,ETIMEDOUT,EINVAL,ENOSYS}) {
        Backend io;io.statError=e;io.disk[b]={5604,State::Valid};
        EspSaveSlotAdapter<Backend> adapter(io,slot);
        assert(adapter.run()==Result::RefusedPreserved && io.captures==0 && io.mutations==0);
        ++refusals;
    }
    for(unsigned mode=0;mode<6;++mode) {
        Backend io;io.disk[b]={5604,State::Valid};
        switch(mode) {
        case 0:io.mountedFlag=false;break;
        case 1:io.disk[p]={5604,State::Invalid,true};break;
        case 2:io.disk[p]={5604,State::Indeterminate};break;
        case 3:io.shortMetadata=true;break;
        case 4:io.rejectCapture=true;break;
        case 5:io.disk[t]={132,State::Invalid,true};break;
        }
        EspSaveSlotAdapter<Backend> adapter(io,slot);
        assert(adapter.run()==Result::RefusedPreserved);
        assert(io.mutations==0 && io.disk.at(b).state==State::Valid);++refusals;
    }
    for(unsigned mode=0;mode<3;++mode) {
        Backend io;io.disk[b]={5604,State::Valid};
        if(mode==0)io.failMove=true;
        if(mode==1)io.failVerify=true;
        if(mode==2){io.disk[t]={132,State::Invalid};io.lieErase=true;}
        EspSaveSlotAdapter<Backend> adapter(io,slot);
        const auto result=adapter.run();
        assert(result==(mode==0?Result::RecoveryRequired:Result::RefusedPreserved));
        assert(io.disk.at(b).state==State::Valid);++recovery;
    }
    for(auto invalid:{EspSaveSlot{Space::Diagnostic,0},EspSaveSlot{Space::Gameplay,11},
                       EspSaveSlot{static_cast<Space>(99),1}}) {
        Backend io;EspSaveSlotAdapter<Backend> adapter(io,invalid);
        assert(adapter.run()==Result::RefusedPreserved && !io.stats && !io.mutations);
        ++refusals;
    }
    Backend io;
    assert(EspSave_metadata(io,slot,File::Primary).presence==Presence::Missing);
    assert(EspSave_metadata(io,slot,static_cast<File>(99)).presence==Presence::Unknown);
    assert(paths==60&&success==80&&refusals==16&&recovery==3);
    std::printf("PASS P0e-b3a paths=%u published=%u refused=%u fault=%u metadata=2\n",
                paths,success,refusals,recovery);
}
