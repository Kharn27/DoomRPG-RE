#!/usr/bin/env python3
"""P89: compile the real reversible touch overlay in both framebuffer sizes."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = root / "ESP32/src/esp_native_gameplay_controls.c"
inc = root / "ESP32/include"
code = r"""
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "esp_native_gameplay_controls.h"
static uint16_t storage[192*144+2], original[192*144];
static size_t bytes;
static int presents;
static int64_t clockUs;
void* Esp32PlatformVideo_framebuffer(void) { return storage+1; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return bytes; }
int Esp32PlatformVideo_present(void) { ++presents; return 1; }
int64_t esp_timer_get_time(void) { return clockUs; }
int main(void) {
    const unsigned actions[3][3]={{9,1,10},{3,6,4},{11,2,12}};
    const unsigned xl[]={0,53,106}, xr[]={52,105,159};
    const unsigned yt[]={20,46,73}, yb[]={45,72,99};
    EspNativeGameplayTouchHit hits[13];
    unsigned n=0;
    for(unsigned y=0;y<3;y++) for(unsigned x=0;x<3;x++) {
        hits[n]=(EspNativeGameplayTouchHit){actions[y][x],n+1,xl[x],yt[y],xr[x],yb[y]};
        ++n;
    }
    hits[n++]=(EspNativeGameplayTouchHit){5,10,0,0,31,19};
    hits[n++]=(EspNativeGameplayTouchHit){14,11,32,0,127,19};
    hits[n++]=(EspNativeGameplayTouchHit){7,12,128,0,159,19};
    hits[n++]=(EspNativeGameplayTouchHit){15,13,50,100,109,119};
    for(unsigned w=160;w<=192;w+=32) {
        const unsigned h=w*3/4;
        bytes=w*h*2;
        storage[0]=0xbeef; storage[w*h+1]=0xcafe;
        for(unsigned i=0;i<w*h;i++) original[i]=(uint16_t)(i%0x4210);
        for(unsigned j=0;j<n;j++) {
            memcpy(storage+1,original,bytes);
            clockUs=0;
            EspNativeGameplayControlsStats stats;
            assert(EspNativeGameplayControls_begin(&hits[j],&stats));
            assert(stats.edits<=640 && stats.edits>0 && stats.overlayFNV!=stats.baselineFNV);
            unsigned l=hits[j].left*w/160,r=(hits[j].right+1)*w/160;
            unsigned t=hits[j].top*h/120,b=(hits[j].bottom+1)*h/120;
            for(unsigned y=0;y<h;y++) for(unsigned x=0;x<w;x++)
                if(x<l||x>=r||y<t||y>=b) assert(storage[1+y*w+x]==original[y*w+x]);
            assert(!EspNativeGameplayControls_isExpired());
            clockUs=120000;
            assert(EspNativeGameplayControls_isExpired());
            assert(EspNativeGameplayControls_restore(1,&stats));
            assert(stats.restoredFNV==stats.baselineFNV && stats.conflicts==0);
            assert(!memcmp(storage+1,original,bytes));
            assert(storage[0]==0xbeef && storage[w*h+1]==0xcafe);
        }
    }
    /* A large HD modal hit may exceed 640 edits: roll back exactly. */
    EspNativeGameplayTouchHit wide={1,1,0,0,159,119};
    assert(!EspNativeGameplayControls_begin(&wide,NULL));
    assert(!EspNativeGameplayControls_isActive());
    assert(!memcmp(storage+1,original,bytes));
    assert(storage[0]==0xbeef && storage[192*144+1]==0xcafe);
    bytes=100;
    assert(!EspNativeGameplayControls_begin(&hits[0],NULL));
    assert(presents==26);
    puts("P89 touch feedback PASS Classic/HD 26 zones + bounded rollback");
    return 0;
}
"""
with tempfile.TemporaryDirectory() as d:
    p=Path(d)
    (p/"esp_timer.h").write_text("#include <stdint.h>\nint64_t esp_timer_get_time(void);\n")
    (p/"test.c").write_text(code)
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
                    "-I",str(p),"-I",str(inc),str(src),str(p/"test.c"),
                    "-o",str(p/"test")],check=True)
    subprocess.run([str(p/"test")],check=True)
