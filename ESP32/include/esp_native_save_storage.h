#ifndef ESP_NATIVE_SAVE_STORAGE_H
#define ESP_NATIVE_SAVE_STORAGE_H
#include <stdio.h>
#include <stdint.h>
namespace EspNativeSaveStorage {
constexpr char directory[]="/doomrpg/sav";
constexpr char diagnosticDirectory[]="/CYDTEST-saves";
template<class FS> bool ensureDirectory(FS& fs,const char* path) {
    if(!fs.exists(path)&&!fs.mkdir(path))return false;
    auto file=fs.open(path);
    const bool ok=file&&file.isDirectory();
    file.close();
    return ok;
}
template<class FS> bool ensureProductionDirectory(FS& fs) {
    return ensureDirectory(fs,"/doomrpg")&&ensureDirectory(fs,directory);
}
inline void slotPath(char* out,size_t n,uint8_t slot,bool diagnostic,bool root,const char* suffix) {
    const char* dir=root?"":diagnostic?diagnosticDirectory:directory;
    snprintf(out,n,"%s/%s-slot%02u.sav%s",dir,diagnostic?"CYDTEST":"DoomRPG-ESP32",
             (unsigned)slot,suffix);
}
// New tier is authoritative when either committed file exists, even if
// invalid. Never silently revive a stale root checkpoint after a new SAVE.
// Caller supplies persistent paths for a real LOAD and local ones for preview.
template<class Exists,class Valid>
const char* choose(const char* primary,const char* backup,
                   const char* oldPrimary,const char* oldBackup,
                   const char* single,const char* singleBackup,
                   Exists exists,Valid valid,bool* occupied,bool* recovered) {
    if(occupied)*occupied=false;
    if(recovered)*recovered=false;
    const char* paths[]={primary,backup,oldPrimary,oldBackup,single,singleBackup};
    for(unsigned tier=0;tier<3;++tier){
        bool present=false;
        for(unsigned j=0;j<2;++j){
            const char* p=paths[tier*2+j];
            if(!p||!exists(p))continue;
            present=true;
            if(occupied)*occupied=true;
            if(valid(p)){
                if(recovered)*recovered=j==1;
                return p;
            }
        }
        // Root multislot vs pre-multislot remains backward compatible;
        // only an existing new-format location prevents stale root fallback.
        if(tier==0&&present)return nullptr;
    }
    return nullptr;
}
}
#endif
