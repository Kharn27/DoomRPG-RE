#!/usr/bin/env python3
"""All source CRCs, packed index reconstruction and deterministic ROM bounds."""
from pathlib import Path
import runpy
import tempfile
import zlib
root=Path(__file__).resolve().parents[2]
g=runpy.run_path(str(root/"ESP32/scripts/generate_arsenal_focus_rom.py"))
blocks=g["encoded_blocks"](root)
assert len(blocks)==60
for blob,pixels,bits,crc,error in blocks:
    raw=g["decode"](blob,pixels,bits)
    assert len(raw)==pixels*2 and zlib.crc32(raw)==crc
    assert error>=0
# Synthetic known palette: exact reconstruction for <= palette size.
sample=bytes([0,0,255,255,0,248,224,7])*13
blob,decoded,error=g["encode"](sample,5)
assert decoded==sample and error==0 and g["decode"](blob,52,5)==sample
normal,n=g["variant"](blocks,range(60))
fixture,f=g["variant"](blocks,g["FIXTURE"])
assert n<=72000 and f<=9000
assert sum("0xffffffffU" in v for v in fixture)==53
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"focus.h"
    g["generate"](root,p)
    assert p.read_text().count("static const ArsenalRomBlock kArsenalBlocks[60]")==2
print("ARSENAL indexed ROM: all 60 blocks, source CRC, decoder and size budget PASS")
