"""Arsenal ROM: global INDEX8 base, exact details, independent raw/LZ4 blocks."""
from pathlib import Path
import re
import runpy
import struct
import zlib

NAMES=("pistol","shotgun","super_shotgun","chaingun","rocket_launcher","plasma_gun",
       "bfg9000","axe","extinguisher","hellhound_collar","cerberus_collar","demon_wolf_collar")
NO_PALETTE=65535
encode_lz4=runpy.run_path(str(Path(__file__).with_name("generate_level_up_rom.py")))["encode_lz4"]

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


def store(raw):
    compressed=encode_lz4(raw)
    return compressed if len(compressed)<len(raw) else raw

def encode(raw):
    """Choose exact storage including palette cost, never quantize."""
    words=struct.unpack("<%dH"%(len(raw)//2),raw)
    colors=sorted(set(words))
    best=store(raw)
    palette=None
    if len(colors)<=256:
        lookup={v:i for i,v in enumerate(colors)}
        indices=bytes(lookup[v] for v in words)
        indexed=store(indices)
        if len(indexed)+512<len(best):
            palette=colors+[0]*(256-len(colors))
            assert struct.pack("<%dH"%len(words),*(palette[i] for i in indices))==raw
            best=indexed
    return best,palette

def encoded_blocks(root):
    return [(raw,*encode(raw)) for raw in source_blocks(root)]

def quantize(raw):
    from PIL import Image
    rgb = bytearray()
    for (p,) in struct.iter_unpack("<H",raw):
        r,g,b=p>>11,(p>>5)&63,p&31
        rgb.extend(((r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)))
    im = Image.frombytes("RGB",(len(raw)//2,1),bytes(rgb))
    q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    rgb = q.getpalette()
    palette = [((rgb[i]>>3)<<11)|((rgb[i+1]>>2)<<5)|(rgb[i+2]>>3) for i in range(0,768,3)]
    return q.tobytes(), palette

def production_blocks(root):
    """Fixed P1c candidate. Source CRC remains original; base CRC is reconstructed."""
    raws=source_blocks(root)
    indices,palette=quantize(b"".join(raws[:48]))
    result=[]
    for i,raw in enumerate(raws):
        if i<48:
            idx=indices[i*1600:(i+1)*1600]
            assert len(idx)==1600
            decoded=struct.pack("<1600H",*(palette[j] for j in idx))
            result.append((decoded,store(idx),palette))
        else:
            result.append((raw,*encode(raw)))
    assert zlib.crc32(b"".join(raw for raw,_,_ in result[:48]))==0x516f9420
    return result

def generate(root,out):
    out=Path(out)
    blocks=production_blocks(root)
    data=bytearray()
    palettes=[]
    table=[]
    raw_count=lz_count=index_count=index_lz_count=0
    for raw,blob,palette in blocks:
        pixels=len(raw)//2
        pi=NO_PALETTE
        if palette is not None:
            if palette not in palettes:
                palettes.append(palette)
            pi=palettes.index(palette)
            if len(blob)==pixels:index_count+=1
            else:index_lz_count+=1
        elif len(blob)==len(raw):raw_count+=1
        else:lz_count+=1
        table.append("    {%d,0x%08xU,%d,%d,%d},"%(len(data),zlib.crc32(raw),pixels,len(blob),pi))
        data.extend(blob)
    assert len(blocks)==60 and len(data)+512*len(palettes)+960==84969
    lines=["#pragma once","#include <stdint.h>",'#include "esp_arsenal_asset_block.h"',
           "static const EspArsenalAsset::Block kArsenalBlocks[60]={",*table,"};",
           "static constexpr unsigned kArsenalPaletteCount=%d;"%len(palettes),
           "alignas(4) static const uint16_t kArsenalPalettes[%d][256]={"%max(1,len(palettes))]
    for palette in palettes or [[0]*256]:
        lines.append("    {"+",".join("0x%04xU"%v for v in palette)+"},")
    lines+=["};","alignas(4) static const uint8_t kArsenalRom[%d]={"%len(data)]
    lines.extend("    "+",".join("0x%02x"%v for v in data[i:i+24])+"," for i in range(0,len(data),24))
    lines+=["};",""]
    content="\n".join(lines)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text()!=content:out.write_text(content,encoding="ascii")
    print("[ARSENAL-ROM-BUILD] baseIndex8=1 detailsLossless=1 payload=%d paletteBytes=%d descriptors=960 assets=%d raw=%d rgbLz4=%d indexRaw=%d indexLz4=%d blocks=60 runnerBlocks=60"%
          (len(data),512*max(1,len(palettes)),len(data)+512*max(1,len(palettes))+960,
           raw_count,lz_count,index_count,index_lz_count))
