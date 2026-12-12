#!/usr/bin/env python3
"""Compare the actual artifacts of the P7 audit matrix, not source sizes."""
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re
import sys
import struct
from compare_elf_alloc import allocated_sections

def union_size(ranges):
    n = 0
    end = 0
    for a,b in sorted(ranges):
        n += max(0,b-max(a,end))
        end = max(b,end)
    return n

def witness_strings(elf, output):
    _,_,sections = allocated_sections(elf.read_bytes())
    all_ranges = defaultdict(list)
    by_tag = defaultdict(list)
    with output.open("w") as f:
        f.write("section\taddress\tbytes_including_nul\tformat_json\n")
        for sec,(_,_,addr,_,_,data) in sections.items():
            if data is None or sec not in (".flash.rodata", ".dram0.data"):
                continue
            for match in re.finditer(rb"\[CYDTEST\]", data):
                a = match.start()
                b = data.find(b"\0", a)
                if b < 0:
                    continue
                value = data[a:b]
                if not all(32 <= x <= 126 or x in (9,10,13) for x in value):
                    continue
                s = value.decode("ascii")
                fields = s.split()
                tag = fields[1] if len(fields)>1 else "(prefix)"
                interval = addr+a,addr+b+1
                all_ranges[sec].append(interval)
                by_tag[(sec,tag)].append(interval)
                f.write(f"{sec}\t{addr+a:08x}\t{b-a+1}\t{json.dumps(s)}\n")
    return {"section_bytes": {sec:union_size(v) for sec,v in all_ranges.items()},
            "tag_bytes": {sec+":"+tag:union_size(v) for (sec,tag),v in by_tag.items()}}

def diag_symbols(path):
    out = Counter()
    for line in path.read_text().splitlines():
        f = line.split(maxsplit=3)
        if len(f)==4 and re.search(r"cyd_?test", f[3], re.I):
            out[(f[2],f[3])] += 1
    return out


def identity_changes(before, after, baseline, candidate, old_bin, new_bin):
    """Only permit exact provenance substitutions at verified ELF locations."""
    section=".flash.rodata"
    assert before.keys()==after.keys()
    unexpected=[k for k in before if k!=section and before[k][-1]!=after[k][-1]]
    assert not unexpected, ("production payload outside rodata changed", unexpected)
    addr=before[section][2]
    a,b=before[section][-1],after[section][-1]
    assert len(a)==len(b)
    allowed=set()
    witnesses=[]
    def record(label, offset, old, new):
        assert len(old)==len(new) and a[offset:offset+len(old)]==old and b[offset:offset+len(new)]==new
        allowed.update(range(offset,offset+len(old)))
        if old!=new:
            witnesses.append({"field":label,"address":f"{addr+offset:08x}",
                              "before":old.rstrip(b"\0").decode("ascii"),
                              "after":new.rstrip(b"\0").decode("ascii")})
    old_sha,new_sha=baseline.encode(),candidate.encode()
    assert re.fullmatch(rb"[0-9a-f]{40}",old_sha) and re.fullmatch(rb"[0-9a-f]{40}",new_sha)
    # Exact, NUL-terminated commit identity at the same linked address.
    matches=list(re.finditer(re.escape(old_sha)+rb"\0",a))
    assert matches, "production source SHA not found in rodata"
    for m in matches:
        record("firmware SHA",m.start(),old_sha+b"\0",new_sha+b"\0")

    # ESP-IDF 4.4 app descriptor: permit only its documented compile
    # time/date fields, not app version, name, ELF hash or reserved bytes.
    def app_desc(path,sections):
        # The ESP32 image header (24 bytes) and first segment header
        # (8 bytes) precede the app descriptor. Bind the actual bootable
        # image bytes to the ELF's linked address; the elf2image SHA256
        # patch at image offset 0xb0 is the only permitted exception.
        image=path.read_bytes()
        assert len(image)>=32+256 and image[0]==0xe9 and image[1]>0, "invalid ESP image header"
        load,size=struct.unpack_from("<II",image,24)
        assert size>=256 and 32+size<=len(image), "invalid ESP first segment"
        matches=[(name,load-v[2],v[-1]) for name,v in sections.items()
                 if v[-1] is not None and 0<=load-v[2]<=len(v[-1])-256]
        assert len(matches)==1, ("app descriptor ELF mapping is ambiguous",hex(load),[m[:2] for m in matches])
        name,p,payload=matches[0]
        desc=image[32:288]; linked=payload[p:p+256]
        assert desc[:4]==linked[:4]==bytes.fromhex("3254cdab"), "unexpected app descriptor magic"
        assert desc[:144]==linked[:144] and desc[176:]==linked[176:], "BIN/ELF app descriptor mismatch"
        return name,p
    desc_section,p=app_desc(old_bin,before)
    assert (desc_section,p)==app_desc(new_bin,after), "app descriptor moved"
    # On the actual CYD linker the app descriptor occupies its own 256-byte
    # allocated section immediately before .flash.rodata. The earlier strict
    # comparison already requires every byte of that separate section to
    # match; permit date/time substitutions only if linked inside rodata.
    for label,offset,pattern in (("app compile time",80,rb"[0-9]{2}:[0-9]{2}:[0-9]{2}"),
                                 ("app compile date",96,rb"[A-Z][a-z]{2} [ 0-9][0-9] [0-9]{4}")):
        if desc_section!=section:
            continue
        old=a[p+offset:p+offset+16]; new=b[p+offset:p+offset+16]
        if old==new:
            continue
        assert all(re.fullmatch(pattern+rb"\0+",v) for v in (old,new)), ("unexpected app descriptor field",label,old,new)
        record(label,p+offset,old,new)
    remaining=[i for i,(x,y) in enumerate(zip(a,b)) if x!=y and i not in allowed]
    assert not remaining, ("unattributed production rodata changes",len(remaining),
                           [(f"{addr+i:08x}",f"{a[i]:02x}",f"{b[i]:02x}") for i in remaining[:64]])
    return witnesses

def main():
    root = Path(sys.argv[1])
    baseline,candidate = sys.argv[2:4]
    report = {"baseline":baseline,"candidate":candidate,"profiles":{},"errors":[]}
    errors = report["errors"]
    for panel,profiles in (
        ("classic",("esp32-cyd","esp32-cyd-test-runner")),
        ("inverted",("esp-cyd-inverted","esp32-cyd-test-runner-inverted"))):
        old = root / ("cyd-runner-audit-main-baseline-"+panel)
        new = root / ("cyd-runner-audit-candidate-"+panel)
        try:
            assert (old/"source-sha.txt").read_text().strip()==baseline
            assert (new/"source-sha.txt").read_text().strip()==candidate
            a = json.loads((old/"budget.json").read_text())
            b = json.loads((new/"budget.json").read_text())
            for profile in profiles:
                try:
                    row = {"baseline":a[profile],"candidate":b[profile]}
                    report["profiles"][profile] = row
                    for key in ("image_bytes","reported_flash_bytes","reported_ram_bytes","elf_file_bytes"):
                        row[key+"_delta"] = b[profile][key]-a[profile][key]
                    assert a[profile]["build_exit"]==b[profile]["build_exit"]==0
                    assert a[profile]["partition_bytes"]==b[profile]["partition_bytes"]
                    assert b[profile]["image_margin_bytes"]>=0
                    eo = old/profile/"firmware.elf"
                    en = new/profile/"firmware.elf"
                    mo,entryo,so = allocated_sections(eo.read_bytes())
                    mn,entryn,sn = allocated_sections(en.read_bytes())
                    assert mo==mn
                    row["section_deltas"] = {
                        k:{"before":so[k][:-1] if k in so else None,
                           "after":sn[k][:-1] if k in sn else None}
                        for k in sorted(so.keys()|sn.keys())
                        if (so[k][:-1] if k in so else None)!=(sn[k][:-1] if k in sn else None)}
                    # Separate build identity/byte differences from section size/layout.
                    row["payload_changed_sections"] = [
                        k for k in sorted(so.keys()&sn.keys()) if so[k][-1]!=sn[k][-1]]
                    row["witness_strings_baseline"] = witness_strings(eo,root/(profile+"-baseline-witness-strings.tsv"))
                    row["witness_strings_candidate"] = witness_strings(en,root/(profile+"-candidate-witness-strings.tsv"))
                    if profile==profiles[0]:
                        assert not row["section_deltas"], ("production allocation changed",row["section_deltas"])
                        assert entryo==entryn
                        assert not row["image_bytes_delta"] and not row["reported_ram_bytes_delta"]
                        unexpected = diag_symbols(new/profile/"symbols.txt")-diag_symbols(old/profile/"symbols.txt")
                        assert not unexpected, ("new diagnostic symbols in production",unexpected)
                        row["production_identity_changes"] = identity_changes(so,sn,baseline,candidate,
                            old/profile/"firmware.bin",new/profile/"firmware.bin")
                        print(profile,"production identity changes",json.dumps(row["production_identity_changes"]))
                    print(profile, "BIN delta",row["image_bytes_delta"],"RAM delta",row["reported_ram_bytes_delta"],
                          "margin",b[profile]["image_margin_bytes"],"payload differences",row["payload_changed_sections"])
                    print(profile,"linked CYDTEST string ranges",row["witness_strings_candidate"]["section_bytes"])
                    print(profile,"largest witness groups (not additive if overlapping)",
                          sorted(row["witness_strings_candidate"]["tag_bytes"].items(),key=lambda x:-x[1])[:20])
                except Exception as e:
                    errors.append(f"{profile}: {type(e).__name__}: {e}")
        except Exception as e:
            errors.append(f"{panel}: {type(e).__name__}: {e}")
    (root/"comparison.json").write_text(json.dumps(report,indent=2)+"\n")
    if errors:
        raise SystemExit("\n".join(errors))
    print("P7 linked comparison PASS: both production layouts unchanged, only verified identity payload changes, no additional diagnostic symbol, real BIN budgets")

if __name__=="__main__":
    main()
