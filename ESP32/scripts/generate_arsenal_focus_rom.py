"""ARSENAL P1c: bounded indexed RGB565 ROM, generated from original exports.
Local weighted median-cut palettes; no new dependencies or SD runtime assets.
Normal: all 48 five-row bands and all 12 detail crops. Runner: same codec,
representative subset only, to fit the existing 4 MiB partition layout."""
from pathlib import Path
from collections import Counter
import re
import struct
import zlib

NAMES=("pistol","shotgun","super_shotgun","chaingun","rocket_launcher","plasma_gun",
       "bfg9000","axe","extinguisher","hellhound_collar","cerberus_collar","demon_wolf_collar")
FIXTURE=(0,8,24,31,43,48,57)

def rgb(v):
    return ((v>>11)*2,(v>>5)&63,(v&31)*2)

def encode(raw,bits):
    pixels=struct.unpack("<%dH"%(len(raw)//2),raw)
    hist=Counter(pixels)
    coords={v:rgb(v) for v in hist}
    def ranges(box):
        return tuple(max(coords[v][c] for v in box)-min(coords[v][c] for v in box) for c in range(3))
    boxes=[sorted(hist)]
    limit=1<<bits
    while len(boxes)<limit:
        candidates=[(max(ranges(box))*sum(hist[v] for v in box),i) for i,box in enumerate(boxes) if len(box)>1]
        if not candidates:break
        _,i=max(candidates)
        box=boxes.pop(i);rs=ranges(box);axis=max(range(3),key=lambda c:rs[c])
        box.sort(key=lambda v:(coords[v][axis],v))
        half=sum(hist[v] for v in box)/2
        n=0;k=0
        while k<len(box)-1 and n<half:
            n+=hist[box[k]];k+=1
        k=max(1,min(k,len(box)-1))
        boxes.extend((box[:k],box[k:]))
    palette=[]
    for box in boxes:
        total=sum(hist[v] for v in box)
        # Work in native channel precision; preserve exact singleton colors.
        means=[sum(((v>>shift)&mask)*hist[v] for v in box) for shift,mask in ((11,31),(5,63),(0,31))]
        r,g,b=((n+total//2)//total for n in means)
        palette.append((r<<11)|(g<<5)|b)
    pc=[rgb(v) for v in palette]
    index={}
    error=0
    for v,(r,g,b) in coords.items():
        d,i=min(((r-R)**2+2*(g-G)**2+(b-B)**2,i) for i,(R,G,B) in enumerate(pc))
        index[v]=i;error+=d*hist[v]
    palette.extend([0]*(limit-len(palette)))
    packed=bytearray(struct.pack("<%dH"%limit,*palette))
    acc=used=0
    for v in pixels:
        acc|=index[v]<<used;used+=bits
        if used>=8:
            packed.append(acc&255);acc>>=8;used-=8
    if used:packed.append(acc)
    decoded=struct.pack("<%dH"%len(pixels),*(palette[index[v]] for v in pixels))
    assert len(packed)==limit*2+(len(pixels)*bits+7)//8
    return bytes(packed),decoded,error

def decode(blob,pixels,bits):
    colors=1<<bits
    palette=struct.unpack("<%dH"%colors,blob[:colors*2])
    acc=used=0;pos=colors*2;out=[]
    for _ in range(pixels):
        if used<bits:
            acc|=blob[pos]<<used;pos+=1;used+=8
        out.append(palette[acc&(colors-1)]);acc>>=bits;used-=bits
    assert pos==len(blob)
    return struct.pack("<%dH"%pixels,*out)

def source_blocks(root):
    root=Path(root)
    folder=root/"sdroot/doomrpg/img/arsenal"
    source=(root/"ESP32/src/esp_arsenal_ui.cpp").read_text()
    def crcs(name):
        return [int(x,16) for x in re.findall(r"0x([0-9a-fA-F]+)U",re.search(name+r"\[[^]]+\]=\{([^}]+)\}",source).group(1))]
    raw=(folder/"background.rgb565").read_bytes()
    base=[raw[i:i+3200] for i in range(0,len(raw),3200)]
    art=[(folder/("art_"+name+".rgb565")).read_bytes() for name in NAMES]
    if len(raw)!=153600 or [zlib.crc32(v) for v in base]!=crcs("baseCrc") or [zlib.crc32(v) for v in art]!=crcs("artCrc"):
        raise ValueError("Arsenal original asset CRC mismatch")
    assert [len(v) for v in art]==[1800]*3+[1900]*9
    return base+art

def encoded_blocks(root):
    out=[]
    for i,raw in enumerate(source_blocks(root)):
        # Preserve higher color resolution in all card and detail artwork.
        bits=6 if 8<=i<=38 or i>=48 else 5
        blob,decoded,error=encode(raw,bits)
        assert decode(blob,len(raw)//2,bits)==decoded
        out.append((blob,len(raw)//2,bits,zlib.crc32(decoded),error))
    return out

def variant(blocks,selected):
    data=bytearray();table=[]
    for i,(blob,pixels,bits,crc,_) in enumerate(blocks):
        if i not in selected:
            table.append("    {0xffffffffU,0,0,0,0},")
            continue
        table.append("    {%d,0x%08xU,%d,%d,%d},"%(len(data),crc,pixels,len(blob),bits))
        data.extend(blob)
    assert len(data)<=72000
    lines=["static const ArsenalRomBlock kArsenalBlocks[60]={",*table,"};",
           "alignas(4) static const uint8_t kArsenalRom[%d]={"%len(data)]
    lines.extend("    "+",".join("0x%02x"%v for v in data[i:i+24])+"," for i in range(0,len(data),24))
    lines+=["};"]
    return lines,len(data)

def generate(root,out):
    out=Path(out);blocks=encoded_blocks(root)
    normal,n=variant(blocks,range(60));fixture,f=variant(blocks,FIXTURE)
    assert n<=72000 and f<=9000
    lines=["#pragma once","#include <stdint.h>",
           "struct ArsenalRomBlock {uint32_t offset,crc;uint16_t pixels,bytes;uint8_t bits;};",
           "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER",*fixture,
           "#else",*normal,"#endif",""]
    content="\n".join(lines)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text()!=content:out.write_text(content,encoding="ascii")
    print("[ARSENAL-ROM-BUILD] normalBytes=%d fixtureBytes=%d blocks=60 fixtureBlocks=7 error=%d"%(n,f,sum(v[4] for v in blocks)))
