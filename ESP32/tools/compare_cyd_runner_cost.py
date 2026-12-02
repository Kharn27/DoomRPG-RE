#!/usr/bin/env python3
"""Compare separately built production ELF allocations; ignore debug sections."""
import argparse
from pathlib import Path
from compare_elf_alloc import allocated_sections

def sizes(sections):
    return {name: (value[0],value[1],value[3],value[4])
            for name,value in sections.items()}

def compare(before,after,equal=False):
    changes={name:(before.get(name),after.get(name))
             for name in sorted(before.keys()|after.keys())
             if before.get(name)!=after.get(name)}
    for name,(b,a) in changes.items():
        print(f"[CYDTEST-COST] section={name} before={b} after={a}")
    if equal and changes:
        raise ValueError("production allocation layout/size differs from corrected baseline")
    return changes

def self_test():
    sample={".data":(1,3,100,4),".bss":(8,3,200,4)}
    assert not compare(sample,sample,True)
    for mutant in ({**sample,".bss":(8,3,201,4)},
                   {**sample,".rodata":(1,2,4,4)},
                   {".data":sample[".data"]}):
        assert compare(sample,mutant)
        try:
            compare(sample,mutant,True)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted changed allocation")
    print("CYDTEST-COST self-test PASS")

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline",type=Path,nargs="?")
    p.add_argument("candidate",type=Path,nargs="?")
    p.add_argument("--label",default="production")
    p.add_argument("--equal",action="store_true")
    p.add_argument("--self-test",action="store_true")
    a=p.parse_args()
    if a.self_test:
        self_test()
        return
    if not a.baseline or not a.candidate:
        p.error("baseline and candidate required")
    bm,_,b=allocated_sections(a.baseline.read_bytes())
    am,_,c=allocated_sections(a.candidate.read_bytes())
    if bm!=am:
        raise ValueError("ELF machine differs")
    before=a.baseline.with_suffix(".bin").stat().st_size
    after=a.candidate.with_suffix(".bin").stat().st_size
    print(f"[CYDTEST-COST] {a.label} image before={before} after={after} delta={after-before:+d}")
    changes=compare(sizes(b),sizes(c),a.equal)
    if a.equal and before!=after:
        raise ValueError("production flash image size differs")
    print(f"[CYDTEST-COST] {a.label} changedSections={len(changes)} strict={int(a.equal)} PASS")
if __name__=="__main__":
    main()
