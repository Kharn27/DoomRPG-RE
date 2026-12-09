"""MAIN-MENU-HD P1: exact V4 alpha on invariant matte, bounded ROM bands."""
from pathlib import Path
import hashlib
import runpy
import struct
import zlib

WIDTH, HEIGHT, ROWS = 118, 240, 4
TOPS = (20, 74, 128, 182)
MATTE = 0x1925
SOURCES = (
    ("menu_frame_240.bmp",118,240,"343b29a61a665d4a92335bf0155d0686f807687fdeb2240776fa4b83ab7f58a7"),
    ("menu_start_inactive_240.bmp",110,40,"c70c56e7cf9f050c1eeb1f0698a96ecd1f1beace8499894807f94e3b55755319"),
    ("menu_start_active_240.bmp",110,40,"91fd666bde662870c6d1d3934158b0c535ca7919d3df19df7ff6a6704fde9c5a"),
    ("menu_load_inactive_240.bmp",110,40,"0b8e30a1e1dfcd48d2248d306bd111598404cecd417bbb832b06b67a55020062"),
    ("menu_load_active_240.bmp",110,40,"8913ded7eb69e951d6f4176418916b398e14fa6623c9af2651b586826d165abc"),
    ("menu_options_inactive_240.bmp",110,40,"af772df03205a770822434814e8940939cfbbe9f232208313c59c37ede6e4709"),
    ("menu_options_active_240.bmp",110,40,"c8b2bdd076218897c8159be80e7b54fc6e3548dce583955a4dead2d354900463"),
    ("menu_help_inactive_240.bmp",110,40,"a3aae4fb6f2f8de23ca4914110b980b1f2a12a6d47ede24786039f74a329d03d"),
    ("menu_help_active_240.bmp",110,40,"63054b67f2c7c6024e4e1392dd34cb165e074eef6f810b518fca0804ad9ecb55"),
)
# Reuse the exact RGB565/local INDEX8 selection, including palette overhead.
encode=runpy.run_path(str(Path(__file__).with_name("generate_arsenal_focus_rom.py")))["encode"]

def load(folder,name,w,h,sha):
    b=(folder/name).read_bytes()
    if hashlib.sha256(b).hexdigest()!=sha or len(b)!=122+w*h*4:
        raise ValueError("MAIN-HD source mismatch: "+name)
    if (b[:2]!=b"BM" or struct.unpack_from("<I",b,2)[0]!=len(b) or
        struct.unpack_from("<IIII",b,10)!=(122,108,w,h) or
        struct.unpack_from("<HHI",b,26)!=(1,32,3) or
        struct.unpack_from("<IIII",b,54)!=(0xff0000,0xff00,0xff,0xff000000)):
        raise ValueError("MAIN-HD BMP V4 header mismatch: "+name)
    return b[122:]

def blend(dst,p):
    b,g,r,a=p
    if a==0:return dst
    if a!=255:
        inv=255-a
        r=(r*a+((dst>>11)&31)*255//31*inv+127)//255
        g=(g*a+((dst>>5)&63)*255//63*inv+127)//255
        b=(b*a+(dst&31)*255//31*inv+127)//255
    return ((r&248)<<8)|((g&252)<<3)|(b>>3)

def pixel(src,w,h,x,y):
    i=((h-1-y)*w+x)*4
    return src[i:i+4]

def source_bands(root):
    folder=Path(root)/"sdroot/doomrpg/img"
    frame,*plates=(load(folder,*s) for s in SOURCES)
    y=0
    while y<HEIGHT:
        button=next((i for i,t in enumerate(TOPS) if t<=y<t+40),-1)
        n=1
        while n<ROWS and y+n<HEIGHT and next((i for i,t in enumerate(TOPS) if t<=y+n<t+40),-1)==button:
            n+=1
        for active in range(2 if button>=0 else 1):
            raw=bytearray()
            for py in range(y,y+n):
                for x in range(WIDTH):
                    d=MATTE
                    if button>=0 and 4<=x<114:
                        d=blend(d,pixel(plates[button*2+active],110,40,x-4,py-TOPS[button]))
                    d=blend(d,pixel(frame,WIDTH,HEIGHT,x,py))
                    raw.extend(struct.pack("<H",d))
            yield y,n,button,active,bytes(raw)
        y+=n

def generate(root,out):
    data=bytearray()
    palettes=[]
    table=[]
    seen={}
    rgb_only=0
    store=runpy.run_path(str(Path(__file__).with_name("generate_arsenal_focus_rom.py")))["store"]
    for top,rows,button,active,raw in source_bands(root):
        if raw not in seen:
            rgb_only+=len(store(raw))
            blob,palette=encode(raw)
            pi=65535
            if palette is not None:
                if palette not in palettes:palettes.append(palette)
                pi=palettes.index(palette)
            seen[raw]=(len(data),len(blob),pi)
            data.extend(blob)
        offset,size,pi=seen[raw]
        table.append("    {%d,0x%08xU,%d,%d,%d,%d,%d,%d},"%
                     (offset,zlib.crc32(raw),size,pi,top,rows,button,active))
    total=len(data)+512*max(1,len(palettes))+16*len(table)
    if total>80000:
        raise ValueError("MAIN-HD ROM budget exceeded: "+str(total))
    lines=["#pragma once",'#include "esp_main_menu_hd_block.h"',
           "static const EspMainMenuHd::Band kMenuHdBands[]={",*table,"};",
           "static constexpr unsigned kMenuHdPaletteCount=%d;"%len(palettes),
           "alignas(4) static const uint16_t kMenuHdPalettes[%d][256]={"%max(1,len(palettes))]
    for p in palettes or [[0]*256]:
        lines.append("    {"+",".join("0x%04xU"%v for v in p)+"},")
    lines+=["};","alignas(4) static const uint8_t kMenuHdRom[%d]={"%len(data)]
    lines.extend("    "+",".join("0x%02x"%v for v in data[i:i+24])+"," for i in range(0,len(data),24))
    lines+=["};",""]
    out=Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    s="\n".join(lines)
    if not out.exists() or out.read_text()!=s:out.write_text(s,encoding="ascii")
    print("[MAIN-HD-ROM-BUILD] source=baked240 raw=94400 rgbOnly=%d payload=%d paletteBytes=%d descriptors=%d total=%d bands=%d unique=%d"%
          (rgb_only,len(data),512*max(1,len(palettes)),16*len(table),total,len(table),len(seen)))
