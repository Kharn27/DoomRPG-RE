#!/usr/bin/env python3
"""Attribute RES60 P74 static DRAM growth from linked ELF symbols, not source guesses."""
import argparse
import collections
from pathlib import Path
import subprocess
from compare_elf_alloc import allocated_sections

SECTIONS=(".dram0.bss",".dram0.data")

def measure(elf,nm):
    machine,_,sections=allocated_sections(elf.read_bytes())
    ranges=[(sections[n][2],sections[n][2]+sections[n][3]) for n in SECTIONS]
    symbols=collections.Counter()
    for line in subprocess.check_output([nm,"-S","--defined-only","-C",str(elf)],text=True).splitlines():
        fields=line.split(maxsplit=3)
        if len(fields)!=4: continue
        try: addr,size=int(fields[0],16),int(fields[1],16)
        except ValueError: continue
        if size and any(lo<=addr and addr+size<=hi for lo,hi in ranges):
            symbols[fields[3]]+=size
    if not symbols: raise ValueError("no sized DRAM symbols")
    return machine,{n:sections[n][3] for n in SECTIONS},symbols

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline",type=Path)
    p.add_argument("candidate",type=Path)
    p.add_argument("--nm",default=str(Path.home()/".platformio/packages/toolchain-xtensa-esp32/bin/xtensa-esp32-elf-nm"))
    a=p.parse_args()
    bm,bs,b=measure(a.baseline,a.nm)
    am,cs,c=measure(a.candidate,a.nm)
    if bm!=am: raise ValueError("ELF machine differs")
    for n in SECTIONS:
        print(f"[RES60-DRAM] section={n} before={bs[n]} after={cs[n]} delta={cs[n]-bs[n]:+d}")
    delta=sum(cs.values())-sum(bs.values())
    print(f"[RES60-DRAM] total before={sum(bs.values())} after={sum(cs.values())} delta={delta:+d}")
    changes=sorted(((c[n]-b[n],n) for n in b.keys()|c.keys() if c[n]!=b[n]),key=lambda v:(-abs(v[0]),v[1]))
    for d,n in changes:
        print(f"[RES60-DRAM] symbol before={b[n]} after={c[n]} delta={d:+d} name={n}")
    # Aliases/alignment mean the sum of symbol deltas is not section accounting.
    print(f"[RES60-DRAM] symbolDelta={sum(d for d,_ in changes):+d} sectionDelta={delta:+d}")
    # P75: both formerly static help caches must now be pointer-sized.
    for name in ("helpWeaponMini","helpBottomHudMini"):
        if c[name] > 4: raise ValueError("HELP miniature still statically resident: "+name)
    if delta>33100: raise ValueError("P75 did not recover expected HELP static DRAM")

if __name__=="__main__":
    main()
