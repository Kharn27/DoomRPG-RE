#!/usr/bin/env python3
"""P42 actual C: published depth, center classification, immutable input."""
import configparser
from pathlib import Path
import re
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
esp=root/"ESP32"
cfg=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(";",))
assert cfg.read(esp/"platformio.ini")
flags=["-D"+f for f in re.findall(r"-D\s+(DOOMRPG_RES60_[A-Z0-9_]+=1)",cfg["env:esp32-cyd-res60"]["build_flags"])]
src=r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_res60_sprite_probe.h"
#include "esp_res60_wall_material.h"
static EspMapRuntimeView map;
static EspMapSprite sprites[7];
static int failRead;
int EspMapRuntime_isLoaded(void){return 1;}
const EspMapRuntimeView* EspMapRuntime_view(void){return &map;}
int EspMapRuntime_getMapSpriteBase(uint32_t i,EspMapSprite* out){
    if(failRead || i>=7 || !out)return 0;
    *out=sprites[i];return 1;
}
static void point(unsigned i,int depth,int side,uint8_t angle,uint32_t info){
    int x=1024,y=1024;
    switch(angle){
      case 0:x+=depth;y+=side;break;
      case 64:x+=side;y-=depth;break;
      case 128:x-=depth;y-=side;break;
      case 192:x-=side;y+=depth;break;
      default:assert(0);
    }
    sprites[i]=(EspMapSprite){(uint16_t)x,(uint16_t)y,info};
}
int main(void){
    EspRes60SpriteProbeStats st,again;
    EspRes60PreviewCamera cam={1024,1024,0,36,0,0};
    uint16_t d=999;
    map.mapSpriteCount=7;map.mapSpriteBytes=35;
    EspRes60WallMaterial_reset();
    assert(!EspRes60WallMaterial_depthAt(0,&d)&&d==0);
    assert(!EspRes60WallMaterial_recordDepth(96,64));
    assert(EspRes60WallMaterial_record(96,7,0,96,0));
    assert(!EspRes60WallMaterial_recordDepth(96,3));
    assert(!EspRes60WallMaterial_recordDepth(96,4097));
    assert(EspRes60WallMaterial_recordDepth(96,64));
    assert(!EspRes60WallMaterial_recordDepth(96,65));
    EspRes60WallMaterial_publish();
    assert(EspRes60WallMaterial_depthAt(96,&d)&&d==64);
    assert(EspRes60WallMaterial_depthAt(95,&d)&&d==0);
    assert(!EspRes60WallMaterial_recordDepth(96,70));
    assert(!EspRes60SpriteProbe_measure(&map,&cam,2,&st)&&st.total==0);
    for(unsigned a=0;a<256;a+=64){
        cam.angle=(uint8_t)a;
        point(0,32,0,cam.angle,1);
        point(1,128,0,cam.angle,2);
        point(2,32,0,cam.angle,0x10000U);
        point(3,32,0,cam.angle,0x20000000U);
        point(4,32,0,cam.angle,0x80000U);
        point(5,-32,0,cam.angle,3);
        point(6,32,32,cam.angle,4);
        EspMapSprite copy[7];memcpy(copy,sprites,sizeof(copy));
        assert(EspRes60SpriteProbe_measure(&map,&cam,1,&st));
        assert(st.total==7&&st.hidden==1&&st.skipped==1&&st.deferred==1);
        assert(st.near==1&&st.offscreen==1&&st.centerFront==1&&st.centerBehind==1);
        assert(st.depthColumns==1&&st.depthFNV&&st.spriteFNV);
        assert(EspRes60SpriteProbe_measure(&map,&cam,1,&again));
        assert(st.spriteFNV==again.spriteFNV&&st.depthFNV==again.depthFNV);
        assert(!memcmp(copy,sprites,sizeof(copy)));
    }
    failRead=1;
    assert(!EspRes60SpriteProbe_measure(&map,&cam,1,&st)&&st.total==0);
    failRead=0;map.mapSpriteBytes=34;
    assert(!EspRes60SpriteProbe_measure(&map,&cam,1,&st));
    map.mapSpriteBytes=35;
    EspRes60WallMaterial_reset();
    assert(EspRes60WallMaterial_record(96,7,0,96,0));
    EspRes60WallMaterial_publish();
    assert(!EspRes60SpriteProbe_measure(&map,&cam,1,&st));
    puts("RES60-P42 SPRITE DEPTH C11 PASS");
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p42-") as temp:
    p=Path(temp)
    (p/"fixture.c").write_text(src)
    common=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-I",str(esp/"include")]
    module=str(esp/"src/esp_res60_sprite_probe.c")
    subprocess.run(common+flags+[module,str(esp/"src/esp_res60_wall_material.c"),str(p/"fixture.c"),"-o",str(p/"test")],check=True)
    subprocess.run([str(p/"test")],check=True)
    subprocess.run(common+["-c",module,"-o",str(p/"prod.o")],check=True)
    assert "EspRes60SpriteProbe_measure" not in subprocess.check_output(["nm","-g",str(p/"prod.o")],text=True)
