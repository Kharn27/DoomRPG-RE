#!/usr/bin/env python3
"""P91b real native plane sampler, 256 angles, reuse frozen P25 fixture only."""
import ast
import configparser
from pathlib import Path
import subprocess
import tempfile
ESP=Path(__file__).resolve().parents[1]
# Parse (do not execute or edit) the historical P25 harness.
tree=ast.parse((ESP/"test/res60_p25_planes_host.py").read_text())
h=next(ast.literal_eval(n.value) for n in tree.body if isinstance(n,ast.Assign) and any(isinstance(t,ast.Name) and t.id=="HARNESS" for t in n.targets))
def exact(old,new):
    global h
    assert h.count(old)==1, "P25 fixture drift"
    h=h.replace(old,new,1)
exact('#include <assert.h>','#include <assert.h>\n#include <math.h>\n#include "esp_native_trig.h"\nstatic int32_t angleTable[256];')
exact('''    const int c=angle==0?1:angle==128?-1:0;
    const int s=angle==64?1:angle==192?-1:0;
    const int64_t lateral=(int64_t)step*128*(2*col+1-w);
    const uint32_t u=(uint32_t)((int64_t)x*65536+c*(int64_t)projected*8192+s*lateral);
    const uint32_t v=(uint32_t)((int64_t)y*65536-s*(int64_t)projected*8192+c*lateral);''',
'''    const int32_t c=angleTable[(angle+64)&255],s=angleTable[angle];
    const int64_t lateral=2*col+1-w;
    const uint32_t u=(uint32_t)((int64_t)x*65536+((int64_t)c*projected>>3)+((int64_t)step*(s>>8)*lateral>>1));
    const uint32_t v=(uint32_t)((int64_t)y*65536+((int64_t)(-s)*projected>>3)+((int64_t)step*(c>>8)*lateral>>1));''')
h=h[:h.index("int main(void){")]+r"""
int main(void){
    uint8_t bytes[1024];
    for(unsigned i=0;i<256;++i){
        angleTable[i]=(int32_t)llround(sin((double)i*acos(-1.0)/128.0)*65536.0);
        const uint32_t bits=(uint32_t)angleTable[i];
        for(unsigned j=0;j<4;++j)bytes[4*i+j]=(uint8_t)(bits>>(j*8));
    }
    fixture(2);
    fill();
    assert(!EspNativePlaneRenderer_renderRes60WithScratch(fb+1,55296,544,1840,32,36,loan+1,6144));
    assert(!EspNativePlaneRenderer_view());
    for(size_t i=0;i<sizeof(fb)/sizeof(fb[0]);++i)assert(fb[i]==0xdead);
    assert(EspNativeTrig_installLe(bytes,sizeof(bytes)));
    for(int angle=0;angle<256;++angle)trial(192,144,24,angle);
    EspNativePlaneRenderer_resetRes60Metadata();
    puts("PASS P91b actual plane sampler: 256 angles, exact synthetic pixel oracle, HUD and scratch canaries");
    return 0;
}
"""
cfg=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(";",))
assert cfg.read(ESP/"platformio.ini")
flags=["-D"+x for x in cfg["env:esp32-cyd-res60"]["build_flags"].split() if x.startswith("DOOMRPG_RES60_")]
with tempfile.TemporaryDirectory(prefix="res60-p91-plane-") as d:
    p=Path(d)
    (p/"DoomRPG.h").write_text("/* no desktop owner */\n")
    (p/"Render.h").write_text("""
#include <stdint.h>
typedef struct Render_s {
    int screenWidth,screenHeight,screenLeft,screenTop,screenRight,screenBottom;
    int viewX,viewY,viewZ,viewSin,viewCos,pitch;
    uint8_t* framebuffer;
    short* pixels;
} Render_t;
""")
    (p/"test.c").write_text(h)
    exe=p/"test"
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-fsanitize=undefined","-fno-sanitize-recover=all",
      "-DDOOMRPG_ESP32=1","-DDOOMRPG_RES60_LIVE_PRIME=1","-I"+d,"-I"+str(ESP/"include"),*flags,
      str(p/"test.c"),str(ESP/"src/esp_native_plane_renderer.c"),str(ESP/"src/esp_native_trig.c"),"-lm","-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
