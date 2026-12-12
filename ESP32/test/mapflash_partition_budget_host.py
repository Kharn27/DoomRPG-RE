#!/usr/bin/env python3
"""Check the real pinned PAK against the complete classic CYD flash layout."""
import argparse
import csv
from pathlib import Path

from mapflash_v2_audit_host import inspect, SECTOR

FLASH_BYTES = 4 * 1024 * 1024
TABLE_END = 0x9000

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pak", required=True, type=Path)
    args = parser.parse_args()
    path = Path(__file__).resolve().parents[1] / "partitions_cyd_raw_pak.csv"
    with path.open() as stream:
        rows = list(csv.reader(line for line in stream
                               if line.strip() and not line.lstrip().startswith("#")))
    spans = {}
    for row in rows:
        name, kind, subtype = (field.strip() for field in row[:3])
        offset, size = (int(field.strip(), 0) for field in row[3:5])
        assert name not in spans, name
        assert offset >= TABLE_END and size > 0, (name, offset, size)
        assert offset % SECTOR == 0 and size % SECTOR == 0, name
        assert offset + size <= FLASH_BYTES, name
        if kind == "app":
            assert offset % 0x10000 == 0, name
        spans[name] = (offset, offset + size, kind, subtype)
    ordered = sorted(spans.values())
    assert all(a[1] <= b[0] for a, b in zip(ordered, ordered[1:])), "partition overlap"
    assert spans["nvs"] == (0x9000, 0xe000, "data", "nvs")
    assert spans["otadata"] == (0xe000, 0x10000, "data", "ota")
    assert spans["coredump"] == (0x3f0000, FLASH_BYTES, "data", "coredump")
    app, pak = spans["app0"], spans["spiffs"]
    assert app[0] == 0x10000 and app[2:] == ("app", "factory")
    assert pak[2:] == ("data", "spiffs")
    assert app[1] == pak[0] and pak[1] == spans["coredump"][0]
    assert sum(row[2] == "app" for row in spans.values()) == 1
    raw_bytes = pak[1] - pak[0]
    report = inspect(args.pak.read_bytes(), partition_bytes=raw_bytes, verify_crc=True)
    assert sum(item["present"] for item in report["bsp"]) == 13
    assert report["full_fits"] and report["single_fits"] and report["all_fits_lower_bound"], report
    assert report["full_headroom"] >= SECTOR, "no full spare erase sector"
    print("[MAPFLASH-PARTITION] PASS app=%d raw=%d fullErase=%d rawHeadroom=%d maps=13 crc=exact"
          % (app[1] - app[0], raw_bytes, report["full_erase_end"], report["full_headroom"]))

if __name__ == "__main__":
    main()
