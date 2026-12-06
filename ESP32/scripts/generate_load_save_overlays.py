#!/usr/bin/env python3
"""P3 deterministic 3-row SAVE/LOAD artwork from retained P1 sources."""
import argparse
from pathlib import Path
import zlib

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "sdroot/doomrpg/img/load_save"
HEADER = ROOT / "ESP32/src/esp_load_save_assets.generated.h"

def read(name, size):
    data = (ASSETS / f"{name}.rgb565").read_bytes()
    if len(data) != size:
        raise ValueError(f"{name}: {len(data)} != {size}")
    return data

def crop(a,w,x,y,cw,ch):
    return b"".join(a[((y+j)*w+x)*2:((y+j)*w+x+cw)*2] for j in range(ch))

def blit(d,w,a,aw,ah,x,y):
    for j in range(ah):
        k=((y+j)*w+x)*2
        d[k:k+aw*2]=a[j*aw*2:(j+1)*aw*2]

def row(i, oldpack):
    a=bytearray(oldpack[i*12950:(i+1)*12950])
    raw=read("slot_selected" if i else "slot_normal",12950)
    # Remove clock icon: checkpoint duration is not shown in this layout.
    blit(a,185,crop(raw,185,48,23,12,10),12,10,48,23)
    # Insert nine neutral scanlines outside the floppy, cursor and map icon.
    d=bytearray(16280)
    for y in range(44):
        sy=y if y<5 else 4 if y<9 else y-4 if y<37 else 32 if y<42 else y-9
        d[y*370:(y+1)*370]=a[sy*370:(sy+1)*370]
    return bytes(d)

def button(a,sw,dw):
    d=bytearray(dw*28*2)
    left=(dw-sw)//2
    right=dw-sw-left
    # Preserve 14px native bevel caps and the entire central glyph.
    for y in range(28):
        for x in range(dw):
            sx=(x if x<14 else 14 if x<14+left else x-left if x<sw-14+left
                else sw-15 if x<sw-14+left+right else x-left-right)
            j,k=(y*dw+x)*2,(y*sw+sx)*2
            d[j:j+2]=a[k:k+2]
    return bytes(d)

def table(name,data,stride):
    assert len(data)%stride==0
    values=", ".join(f"0x{zlib.crc32(data[i:i+stride]):08x}U"
                     for i in range(0,len(data),stride))
    return f"static const uint32_t {name}[] = {{\n    {values}\n}};\n"

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--check",action="store_true")
    args=parser.parse_args()
    base=bytearray(read("frame",153600))
    old=read("base_320",153600)
    oldpack=read("overlays",37100)
    base[:58*640]=old[:58*640]
    base[229*640:]=old[229*640:]
    for y in range(201,229):
        k=(y*320+40)*2
        pixel=base[k:k+2]
        for x in range(8,312):
            j=(y*320+x)*2
            base[j:j+2]=pixel
    blit(base,320,read("stats_panel",19936),112,89,200,58)
    blit(base,320,crop(old,320,200,58,112,48),112,48,200,150)
    for sy,dy in [(151,102),(164,116),(177,130)]:
        blit(base,320,crop(old,320,206,sy,13,12),13,12,206,dy)
    for sx,sw,dx,dw in [(8,47,8,80),(166,98,92,136),(265,47,232,80)]:
        blit(base,320,button(crop(old,320,sx,201,sw,28),sw,dw),dw,28,dx,201)
    parts=[row(0,oldpack),row(1,oldpack),button(oldpack[25900:28532],47,80),
           button(oldpack[34468:37100],47,80)]
    pack=b"".join(parts)
    assert len(pack)==41520
    header="#pragma once\n#include <stdint.h>\n// Generated P3 artwork RGB565 sources; CRC32 before mutation.\n"
    header+=table("kLoadBaseCrc",base,5120)
    for i,(part,width) in enumerate(zip(parts,[185,185,80,80])):
        header+=table(f"kLoadPart{i}Crc",part,width*2)
    for path,data in [(ASSETS/"base_p3.rgb565",base),(ASSETS/"overlays_p3.rgb565",pack),(HEADER,header.encode())]:
        if args.check:
            if path.read_bytes()!=data:
                raise SystemExit(f"stale generated output: {path}")
        else:
            path.write_bytes(data)
    print("LOADUI P3 assets PASS: base=153600 overlays=41520 strip=5120")

if __name__=="__main__":
    main()
