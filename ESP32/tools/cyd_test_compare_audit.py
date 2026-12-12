#!/usr/bin/env python3
"""Compare the actual artifacts of the P7 audit matrix, not source sizes."""
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re
import sys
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
    print("P7 linked comparison PASS: both production layouts unchanged, no additional diagnostic symbol, real BIN budgets")

if __name__=="__main__":
    main()
