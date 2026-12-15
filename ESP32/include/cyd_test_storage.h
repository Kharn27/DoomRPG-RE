#ifndef DOOMRPG_CYD_TEST_STORAGE_H
#define DOOMRPG_CYD_TEST_STORAGE_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <SD.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
namespace CydTestStorage {
// Exact allowlist, not a prefix check: no alias, traversal, extra suffix,
// production save, config, legacy backup or asset can reach SD through it.
inline bool allows(const char* path) {
    if(!path)return false;
    if(!strcmp(path,"/CYDTEST.cfg")||!strcmp(path,"/CYDTEST.cfg.tmp")||
       !strcmp(path,"/CYDTEST.cfg.bak"))return true;
    const char prefix[]="/CYDTEST-slot";
    if(strncmp(path,prefix,sizeof(prefix)-1U))return false;
    const char* slot=path+sizeof(prefix)-1U;
    if(!slot[0]||!slot[1])return false;
    if(!((slot[0]=='0'&&slot[1]>='1'&&slot[1]<='9')||
         (slot[0]=='1'&&slot[1]=='0')))return false;
    const char* suffix=slot+2;
    return !strcmp(suffix,".sav")||!strcmp(suffix,".sav.tmp")||
           !strcmp(suffix,".sav.bak");
}
struct Guard {
    // Metadata uses the same exact logical allowlist, including VFS prefix.
    int statPath(const char* path, struct stat& st, int& error) const {
        if(!path || strncmp(path,"/sd/",4) || !allows(path+3)) {
            error=EACCES;return -1;
        }
        errno=0;
        const int rc=::stat(path,&st);
        error=errno;
        return rc;
    }
    bool exists(const char* path) const {return allows(path)&&SD.exists(path);}
    File open(const char* path,const char* mode=FILE_READ) const {
        return allows(path)?SD.open(path,mode):File();
    }
    bool remove(const char* path) const {return allows(path)&&SD.remove(path);}
    bool rename(const char* from,const char* to) const {
        return allows(from)&&allows(to)&&SD.rename(from,to);
    }
};
}
#endif
#endif
