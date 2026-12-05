#!/usr/bin/env python3
"""P5a physical TNR: actual lazy-owner bodies; fake host SD handles, no PAK."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
weapon=(root/"src/esp_native_gameplay_weapon.c").read_text()
font=(root/"src/esp_native_font_sd.cpp").read_text()
live=(root/"src/cyd_test_live.c").read_text()
guard="#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n"

def guarded(src, name):
    pos=src.index(name)
    start=src.rindex(guard,0,pos)
    end=src.index("#endif",pos)+len("#endif")
    return src[start:end]

def body(src, sig):
    start=src.index(sig)
    begin=src.index("{",start)
    depth=0
    for i in range(begin,len(src)):
        depth+=(src[i]=="{")-(src[i]=="}")
        if depth==0:
            return src[start:i+1]
    raise AssertionError(sig)

w=guarded(weapon,"int EspNativeGameplayWeapon_cydTestIdle(")
f=guarded(font,'extern "C" int EspNativeFontSd_cydTestIdle(')
assert "EspNativeGameplayWeapon_cydTestRelease()" in live
assert "EspNativeFontSd_suspend()" in live
assert "EspNativeGameplayWeapon_cydTestIdle()&&EspNativeFontSd_cydTestIdle()" in live
assert live.index("EspNativeGameplaySessionCoordinator_reset();")<live.index("EspNativeGameplayWeapon_cydTestRelease()")
assert 'weaponIdle=%u fontIdle=%u' in live
c=r"""
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
typedef struct { uint8_t busy,cachedValid,cachedWeapon,cachedFrame; } WeaponWorkspace;
static WeaponWorkspace* weaponWorkspace;
static uint8_t weaponAttackArmed,weaponAttackWeapon;
static unsigned frees;
static void countFree(void* p){ if(p)++frees; free(p); }
#define free countFree
"""+body(weapon,"void EspNativeGameplayWeapon_cancelAttack(")+"\n"+w+r"""
int main(void){
    assert(EspNativeGameplayWeapon_cydTestIdle());
    assert(EspNativeGameplayWeapon_cydTestRelease()&&!frees);
    for(unsigned i=0;i<100;++i){
        weaponWorkspace=calloc(1,sizeof(*weaponWorkspace));assert(weaponWorkspace);
        weaponWorkspace->busy=1;
        weaponAttackArmed=1;weaponAttackWeapon=2;
        assert(!EspNativeGameplayWeapon_cydTestRelease());
        assert(weaponWorkspace&&weaponWorkspace->busy&&weaponAttackArmed&&frees==i);
        weaponWorkspace->busy=0;
        assert(!EspNativeGameplayWeapon_cydTestIdle());
        assert(EspNativeGameplayWeapon_cydTestRelease()&&EspNativeGameplayWeapon_cydTestIdle()&&frees==i+1);
        assert(EspNativeGameplayWeapon_cydTestRelease()&&frees==i+1);
    }
}
"""
cpp=r"""
#include <cassert>
#include <cstdint>
#include <cstdlib>
// Extracted owner test has no RTOS; use the actual inactive gate branch.
#undef DOOMRPG_CYD_TEST_RUNNER
#include "esp_sd_audio_gate.h"
#define DOOMRPG_CYD_TEST_RUNNER 1
static unsigned closes;
struct File {
    bool open=false;
    explicit operator bool() const { return open; }
    void close(){assert(open);open=false;++closes;}
};
"""+font[font.index("struct FontSlot {"):font.index("uint8_t sourceForName(")]+body(font,'extern "C" void EspNativeFontSd_suspend(')+"\n"+f+r"""
int main(){
    assert(EspNativeFontSd_cydTestIdle());
    for(unsigned i=0;i<100;++i){
        fonts[0].state=1;fonts[0].size=5302;fonts[0].file.open=true;
        fonts[1].state=2; // rejected: preserve fallback across cases
        fonts[2].state=1;fonts[2].size=1000;fonts[2].file.open=true;
        assert(!EspNativeFontSd_cydTestIdle());
        EspNativeFontSd_suspend();
        assert(EspNativeFontSd_cydTestIdle()&&fonts[0].state==0&&fonts[1].state==2&&closes==2*(i+1));
        EspNativeFontSd_suspend();assert(closes==2*(i+1));
    }
    fonts[0].file.open=true;assert(!EspNativeFontSd_cydTestIdle());
    fonts[0].file.open=false;fonts[0].size=1;assert(!EspNativeFontSd_cydTestIdle());
}
"""
with tempfile.TemporaryDirectory() as tmp:
    for source,ext,cc,std in ((c,"c","cc","c11"),(cpp,"cpp","c++","c++11")):
        path=Path(tmp)/("test."+ext)
        binary=Path(tmp)/"test"
        path.write_text(source)
        subprocess.run([cc,"-std="+std,"-Wall","-Wextra","-Werror","-DDOOMRPG_CYD_TEST_RUNNER=1","-I"+str(root/"src"),str(path),"-o",str(binary)],check=True)
        subprocess.run([str(binary)],check=True)
print("P5a TNR PASS: 100 independent weapon/font handbacks, busy refusal, idempotence and foreign handle detection")
