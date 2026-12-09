"""ARSENAL P6: exact RGB565 or exact local INDEX8, independent raw/LZ4 blocks."""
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

def generate(root,out):
    out=Path(out)
    blocks=encoded_blocks(root)
    data=bytearray()
    palettes=[]
    table=[]
    raw_count=lz_count=index_count=index_lz_count=0
    for raw,blob,palette in blocks:
        pixels=len(raw)//2
        pi=NO_PALETTE
        if palette is not None:
            pi=len(palettes)
            palettes.append(palette)
            if len(blob)==pixels:index_count+=1
            else:index_lz_count+=1
        elif len(blob)==len(raw):raw_count+=1
        else:lz_count+=1
        table.append("    {%d,0x%08xU,%d,%d,%d},"%(len(data),zlib.crc32(raw),pixels,len(blob),pi))
        data.extend(blob)
    assert len(blocks)==60 and len(data)+512*len(palettes)<=132108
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
    print("[ARSENAL-ROM-BUILD] lossless=1 payload=%d paletteBytes=%d descriptors=960 assets=%d raw=%d rgbLz4=%d indexRaw=%d indexLz4=%d blocks=60 runnerBlocks=60"%
          (len(data),512*max(1,len(palettes)),len(data)+512*max(1,len(palettes))+960,
           raw_count,lz_count,index_count,index_lz_count))
