#!/usr/bin/env python3
"""All 60 actual source blocks, production C++ decoder, exact bytes and bounds."""
from pathlib import Path
import runpy
import tempfile
import subprocess
import zlib
root=Path(__file__).resolve().parents[2]
g=runpy.run_path(str(root/"ESP32/scripts/generate_arsenal_focus_rom.py"))
blocks=g["encoded_blocks"](root)
assert len(blocks)==60
assert sum(len(raw) for raw,_,_ in blocks)==176100
assert sum(len(blob)+(512 if palette is not None else 0) for _,blob,palette in blocks)<=132108
with tempfile.TemporaryDirectory() as d:
    p=Path(d)
    g["generate"](root,p/"focus.h")
    witness=p/"oracle.cpp"
    witness.write_text(r'''
#include "focus.h"
#include <cassert>
#include <cstdio>
#include <cstring>
int main(){
    using namespace EspArsenalAsset;
    uint16_t guard[1602],*out=guard+1;
    size_t cursor=0;
    for(unsigned i=0;i<60;++i){
        const auto q=kArsenalBlocks[i];
        const size_t pixels=i<48?1600U:i<51?900U:950U;
        assert(q.offset==cursor && q.pixels==pixels);
        cursor+=q.bytes;
        auto reset=[&](){for(auto& v:guard)v=0xa55a;};
        auto guards=[&](){assert(guard[0]==0xa55a);for(size_t j=pixels+1;j<1602;++j)assert(guard[j]==0xa55a);};
        auto decodeQ=[&](const Block& b,size_t cap){
            return decode(b,kArsenalRom,sizeof(kArsenalRom),kArsenalPalettes,kArsenalPaletteCount,out,pixels,cap);
        };
        reset();
        assert(decodeQ(q,pixels));guards();
        for(size_t j=0;j<pixels;++j){assert(putchar(out[j]&255)!=EOF);assert(putchar(out[j]>>8)!=EOF);}
        assert(!decodeQ(q,pixels-1));guards();
        auto bad=q;bad.offset=sizeof(kArsenalRom);assert(!decodeQ(bad,pixels));guards();
        bad=q;bad.palette=kArsenalPaletteCount;assert(!decodeQ(bad,pixels));guards();
        const size_t expected=q.palette==NoPalette?pixels*2:pixels;
        if(q.bytes<expected)for(unsigned cut=0;cut<q.bytes;++cut){
            reset();bad=q;bad.bytes=cut;assert(!decodeQ(bad,pixels));guards();
        }
    }
    assert(cursor==sizeof(kArsenalRom));
}
''')
    exe=p/"oracle"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-O2",
                    "-I",str(root/"ESP32/include"),str(witness),"-o",str(exe)],check=True)
    actual=subprocess.check_output([str(exe)])
    assert actual==b"".join(raw for raw,_,_ in blocks)
    assert [zlib.crc32(raw) for raw,_,_ in blocks]==[zlib.crc32(actual[i:i+3200]) for i in range(0,153600,3200)]+[zlib.crc32(actual[153600+1800*i:153600+1800*(i+1)]) for i in range(3)]+[zlib.crc32(actual[159000+1900*i:159000+1900*(i+1)]) for i in range(9)]
print("PASS ARSENAL P6 exact 60-block production decoder, source CRC, truncations, bounds, canaries; same pack in normal and runner")
