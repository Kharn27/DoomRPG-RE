#!/usr/bin/env python3
from pathlib import Path
import configparser
import re
import subprocess
import tempfile
esp=Path(__file__).resolve().parents[1]
cfg=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(";",))
assert cfg.read(esp/"platformio.ini")
flags=["-D"+f for f in re.findall(r"-D\s+(DOOMRPG_RES60_[A-Z0-9_]+=1)",cfg["env:esp32-cyd-res60"]["build_flags"])]
h=r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_res60_billboard_raster.h"
static uint16_t frame[192U*144U+2U];
static uint16_t depths[192];
int EspRes60WallMaterial_depthAt(uint32_t x,uint16_t* out){
    if(x>=192||!out)return 0;
    *out=depths[x];return 1;
}
int main(void){
    /* 2x2 source: column 0 opaque row 0, column 1 opaque both rows.
     * Three packed texels, low nibble first; palette zero is a color,
     * not transparency. At depth 96+16 each source pixel is one pixel. */
    uint8_t mask[2]={1,3},texels[2]={0x21,0x03};
    uint16_t prefix[3]={0,1,3},palette[16]={0,0xf800,0x07e0,0x001f};
    EspRes60BillboardRaster st;
    for(unsigned i=0;i<192U*144U+2U;++i)frame[i]=0x5555;
    assert(EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&st));
    assert(st.pixels==3&&st.occludedColumns==0);
    assert(frame[1+72U*192U+96U]==0xf800);
    assert(frame[1+73U*192U+96U]==0x5555);
    assert(frame[1+72U*192U+97U]==0x07e0);
    assert(frame[1+73U*192U+97U]==0x001f);
    assert(frame[0]==0x5555&&frame[192U*144U+1]==0x5555);
    assert(frame[1+23U*192U+96U]==0x5555&&frame[1+120U*192U+96U]==0x5555);
    depths[97]=80;
    assert(EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,1,&st));
    assert(st.pixels==2&&st.occludedColumns==1);
    assert(frame[1+72U*192U+96U]==0x07e0);
    prefix[1]=2;
    assert(!EspRes60Billboard_paint(frame+1,55296,112,0,36,32,28,2,2,1,
        mask,prefix,texels,3,2,palette,0,&st)&&st.pixels==0);
    puts("RES60-P43 BILLBOARD RASTER C11 PASS");
    return 0;
}
"""
with tempfile.TemporaryDirectory() as t:
    p=Path(t);(p/"test.c").write_text(h)
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",*flags,"-I",str(esp/"include"),str(p/"test.c"),"-o",str(p/"test")],check=True)
    subprocess.run([str(p/"test")],check=True)
source=(esp/"src/esp_native_sprite_renderer.c").read_text()
block=source.split("typedef struct Res60BillboardCandidate_s",1)[1].split("#endif\n\n/* Original Combat",1)[0]
assert "loadFrame(&sources" in block and "EspRes60Billboard_paint" in block
assert "malloc(" not in block and "EspMapRuntime_getMapSpriteBase" in block

# P44 must preserve the exact P43 packed decoder/raster and avoid a catalog
# rebuild when the direct immutable BSP path is active.
assert "EspMapRuntime_spriteRequired(logical)" in source
assert "const int borrowed=EspAssetPack_isOpen()!=0;" in block
assert "#if !DOOMRPG_RES60_P44_SHARED_SPRITES\n    stage=\"catalog\";" in block
assert "(EspAssetPack_isOpen()!=0)!=borrowed" in block
world=(esp/"src/esp_res60_world_probe.c").read_text()
assert "DOOMRPG_RES60_P41_SHARED_WALL_PAK && !DOOMRPG_RES60_P44_SHARED_SPRITES" in world
assert "[RES60P44] SPRITE-SOURCE" in world
