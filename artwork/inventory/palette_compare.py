#!/usr/bin/env python3
"""P1c host-only: compare Arsenal palettes and verify both menus with production decoder."""
import argparse
import json
import runpy
import struct
import subprocess
import tempfile
import zlib
from pathlib import Path
from PIL import Image, ImageChops, ImageStat

ROOT = Path(__file__).resolve().parents[2]
inv = runpy.run_path(str(ROOT / "artwork/inventory/rom_audit.py"))
ars = runpy.run_path(str(ROOT / "ESP32/scripts/generate_arsenal_focus_rom.py"))
NO_PALETTE = inv["NO_PALETTE"]

def image(raw, size):
    return Image.frombytes("RGB", size, bytes(c for (p,) in struct.iter_unpack("<H",raw) for c in (((p>>11)<<3)|((p>>11)>>2), (((p>>5)&63)<<2)|(((p>>5)&63)>>4), ((p&31)<<3)|((p&31)>>2))))

def quantize(raw):
    im = image(raw, (len(raw)//2,1))
    q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    rgb = q.getpalette()
    palette = [inv["word"](*rgb[i:i+3]) for i in range(0,768,3)]
    return q.tobytes(), palette

def pack(raws, mode):
    data, palettes, entries, decoded = bytearray(), [], [], []
    indices = b""
    if mode != "exact":
        source = b"".join(raws[:48] if mode == "base_index8" else raws)
        indices, palette = quantize(source)
        palettes.append(palette)
    pos = 0
    for i, raw in enumerate(raws):
        n = len(raw)//2
        pi = NO_PALETTE
        if mode == "all_index8" or (mode == "base_index8" and i < 48):
            idx = indices[pos:pos+n]
            assert len(idx)==n
            pos += n
            blob, pi = inv["store"](idx), 0
            expected = struct.pack("<%dH"%n, *(palettes[0][j] for j in idx))
        else:
            blob, palette = ars["encode"](raw)
            if palette is not None:
                pi = len(palettes)
                palettes.append(palette)
            expected = raw
        actual = inv["decode"](blob, n*2 if pi == NO_PALETTE else n)
        if pi != NO_PALETTE:
            actual = struct.pack("<%dH"%n, *(palettes[pi][j] for j in actual))
        assert actual == expected
        entries.append((len(data), zlib.crc32(actual), n, len(blob), pi))
        data.extend(blob)
        decoded.append(actual)
    assert pos==len(indices)
    return data, palettes, entries, decoded

def production_check(data, palettes, entries, expected):
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        header = tmp/"pack.h"
        inv["header"](header, data, palettes, entries)
        header.write_text(header.read_text().replace("kInventoryBlocks[48]", "kInventoryBlocks[%d]"%len(entries)))
        src = tmp/"verify.cpp"
        src.write_text(r'''
#include "pack.h"
#include <cassert>
#include <cstdio>
int main(){
    using namespace EspArsenalAsset;
    uint16_t guard[1602], *out=guard+1;
    size_t cursor=0;
    for(const auto& q:kInventoryBlocks){
        assert(q.offset==cursor && q.pixels>0 && q.pixels<=1600);
        cursor+=q.bytes;
        auto reset=[&](){for(auto& v:guard)v=0xa55a;};
        auto guards=[&](){assert(guard[0]==0xa55a);
            for(size_t j=q.pixels+1;j<1602;++j)assert(guard[j]==0xa55a);};
        auto check=[&](const Block& b,size_t cap){
            return decode(b,kInventoryRom,sizeof(kInventoryRom),
                kInventoryPalettes,kInventoryPaletteCount,out,q.pixels,cap);
        };
        reset();assert(check(q,q.pixels));guards();
        for(size_t j=0;j<q.pixels;++j){
            assert(putchar(out[j]&255)!=EOF);assert(putchar(out[j]>>8)!=EOF);
        }
        reset();assert(!check(q,q.pixels-1));guards();
        auto bad=q;bad.offset=sizeof(kInventoryRom);
        assert(!check(bad,q.pixels));guards();
        bad=q;bad.palette=kInventoryPaletteCount;
        assert(!check(bad,q.pixels));guards();
        if(q.bytes<(q.palette==NoPalette?q.pixels*2:q.pixels)){
            for(unsigned cut=0;cut<q.bytes;++cut){
                reset();bad=q;bad.bytes=cut;assert(!check(bad,q.pixels));guards();
            }
        }
    }
    assert(cursor==sizeof(kInventoryRom));
}
''')
        exe=tmp/"verify"
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-O2",
                        "-I",str(ROOT/"ESP32/include"),str(src),"-o",str(exe)],check=True)
        assert subprocess.check_output([str(exe)])==b"".join(expected)

def rms(before, after):
    size=(len(before)//2,1)
    return ImageStat.Stat(ImageChops.difference(image(before,size),image(after,size))).rms

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out",type=Path,required=True)
    args=parser.parse_args()
    out=args.out.resolve()
    out.mkdir(parents=True,exist_ok=True)
    # Execute both committed entry points against the exact checked-out master.
    for name in ("compose.py","rom_audit.py"):
        subprocess.run(["python3",str(ROOT/"artwork/inventory"/name),"--out",str(out/"inventory")],check=True)
    layout=json.loads((out/"inventory/layout.json").read_text())
    assert layout["source_is_composed_master"] and layout["size"]==[320,240]
    assert len(layout["items"])==6 and len(layout["passive_keys"])==4
    for group in ("tabs","items","passive_keys","actions"):
        rects=list(layout[group].values())
        for i,(l,t,r,b) in enumerate(rects):
            assert 0<=l<r<=320 and 0<=t<b<=240
            for L,T,R,B in rects[i+1:]:
                assert max(l,L)>=min(r,R) or max(t,T)>=min(b,B)
    src=ROOT/"artwork/inventory/source.png"
    with Image.open(src) as im:
        raw=inv["rgb565"](im.resize((320,240),Image.Resampling.LANCZOS))
    report=json.loads((out/"inventory/rom_audit.json").read_text())
    for mode in ("exact","index8"):
        data,palettes,entries,expected=inv["build"](raw,mode)
        production_check(data,palettes,entries,[expected])
        assert report["candidates"][mode]["decoded_crc"]=="%08x"%zlib.crc32(expected)
        assert report["candidates"][mode]["total_bytes"]==len(data)+512*max(1,len(palettes))+16*len(entries)
    assert report["candidates"]["index8"]["total_bytes"]<report["candidates"]["exact"]["total_bytes"]
    raws=ars["source_blocks"](ROOT)
    assert len(raws)==60 and sum(map(len,raws))==176100
    arsenal={}
    for mode in ("exact","base_index8","all_index8"):
        data,palettes,entries,expected=pack(raws,mode)
        production_check(data,palettes,entries,expected)
        if mode!="all_index8":
            assert expected[48:]==raws[48:]
        if mode=="exact":
            assert expected==raws
        base=b"".join(expected[:48])
        image(base,(320,240)).save(out/("arsenal_"+mode+"_base.png"))
        strip=Image.new("RGB",(50*12,19))
        for i,block in enumerate(expected[48:]):
            strip.paste(image(block,(50,len(block)//100)),(50*i,0))
        strip.save(out/("arsenal_"+mode+"_details.png"))
        arsenal[mode]={
            "total_bytes":len(data)+512*max(1,len(palettes))+16*len(entries),
            "payload_bytes":len(data),"palette_bytes":512*max(1,len(palettes)),
            "descriptor_bytes":16*len(entries),"verified_blocks":len(entries),
            "base_crc":"%08x"%zlib.crc32(base),
            "base_rgb_rms":rms(b"".join(raws[:48]),base),
            "detail_rgb_rms":rms(b"".join(raws[48:]),b"".join(expected[48:])),
            "details_exact":expected[48:]==raws[48:],
        }
    assert arsenal["exact"]["total_bytes"]==127482
    combined={"inventory":report,"arsenal":arsenal}
    for mode, value in arsenal.items():
        value["saving_vs_exact"]=arsenal["exact"]["total_bytes"]-value["total_bytes"]
    result=json.dumps(combined,indent=2)+"\n"
    (out/"combined.json").write_text(result)
    print(result,end="")
    print("PASS P1c host production decoder: 96 inventory + 180 Arsenal blocks, bounds, truncation, canaries; no firmware change")

if __name__=="__main__":
    main()
