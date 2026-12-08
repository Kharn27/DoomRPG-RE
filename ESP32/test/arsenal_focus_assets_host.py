#!/usr/bin/env python3
"""Exact dirty-patch geometry and source reconstruction, no image dependencies."""
from pathlib import Path
import runpy
import tempfile
import zlib
root=Path(__file__).resolve().parents[2]
g=runpy.run_path(str(root/"ESP32/scripts/generate_arsenal_focus_rom.py"))
raw=(root/"sdroot/doomrpg/img/arsenal/background.rgb565").read_bytes()
data,table=g["patches"](raw)
for x,y,w,h,off,crc in table:
    assert zlib.crc32(data[off:off+w*h*2])==crc
    for j in range(h):
        assert data[off+j*w*2:off+(j+1)*w*2]==raw[((y+j)*320+x)*2:((y+j)*320+x+w)*2]
# Ring restoration must never overlap the tinted interior or another slot.
for s in range(12):
    x,y=(13,73,134)[s%3],(40,80,119,158)[s//3]
    h=36 if s//3==1 else 37
    region=set()
    for l,t,w,r,_,_ in table[s*4:s*4+4]:
        points={(i,j) for i in range(l,l+w) for j in range(t,t+r)}
        assert not region.intersection(points)
        assert not any(x+3<=i<x+56 and y+3<=j<y+23 for i,j in points)
        region.update(points)
    assert len(region)==220+4*(h-4)
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"focus.h"
    g["generate"](root,p)
    first=p.read_bytes()
    g["generate"](root,p)
    assert p.read_bytes()==first
print("ARSENAL focus ROM: 12 rings, 8 exact field patches, CRC and deterministic generation PASS")
