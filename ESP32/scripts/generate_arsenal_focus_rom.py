"""ARSENAL P1b: exact neutral source pixels for bounded focus patches.
No image re-encoding, new SD asset, or persistent framebuffer."""
from pathlib import Path
import re
import zlib

def rects():
    for s in range(12):
        x=(13,73,134)[s%3]
        y=(40,80,119,158)[s//3]
        h=36 if s//3==1 else 37
        yield from ((x+2,y,55,2),(x+2,y+h-2,55,2),
                    (x,y+2,2,h-4),(x+57,y+2,2,h-4))
    # Every mutable field except the detail art, which fully overwrites.
    yield from ((207,40,104,7),(210,100,101,11),(274,113,37,7),
                (210,124,101,12),(211,145,98,7),(211,156,98,7),
                (211,167,98,7),(52,214,119,15))

def patches(raw):
    assert len(raw)==320*240*2
    data=bytearray()
    table=[]
    for x,y,w,h in rects():
        assert 0<=x<x+w<=320 and 0<=y<y+h<=240 and w*min(h,5)*2<=3200
        pixels=b"".join(raw[(j*320+x)*2:(j*320+x+w)*2] for j in range(y,y+h))
        table.append((x,y,w,h,len(data),zlib.crc32(pixels)))
        data.extend(pixels)
    assert len(table)==56 and len(data)<24000
    return bytes(data),table

def generate(root,out):
    root,out=Path(root),Path(out)
    raw=(root/"sdroot/doomrpg/img/arsenal/background.rgb565").read_bytes()
    source=(root/"ESP32/src/esp_arsenal_ui.cpp").read_text()
    expected=[int(x,16) for x in re.findall(r"0x([0-9a-fA-F]+)U",re.search(r"baseCrc\[48\]=\{([^}]+)\}",source).group(1))]
    actual=[zlib.crc32(raw[i:i+3200]) for i in range(0,len(raw),3200)]
    if len(raw)!=153600 or actual!=expected:
        raise ValueError("Arsenal focus source CRC mismatch")
    data,table=patches(raw)
    lines=["#pragma once","#include <stdint.h>",
           "struct ArsenalFocusPatch {uint16_t x,y,w,h;uint32_t offset,crc;};",
           "static const ArsenalFocusPatch kArsenalFocusPatches[]={"]
    lines.extend("    {%d,%d,%d,%d,%d,0x%08xU}," % row for row in table)
    lines+=["};","alignas(4) static const uint8_t kArsenalFocusRom[%d]={" % len(data)]
    lines.extend("    "+",".join("0x%02x"%v for v in data[i:i+24])+"," for i in range(0,len(data),24))
    lines+=["};",""]
    content="\n".join(lines)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text()!=content:
        out.write_text(content,encoding="ascii")
    print("[ARSENAL-ROM-BUILD] patches=%d bytes=%d sourceCRC=%08x"%(len(table),len(data),zlib.crc32(raw)))
