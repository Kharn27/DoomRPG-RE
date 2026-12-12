#!/usr/bin/env python3
"""Reject every unexplained production payload byte, including app descriptor fields."""
from pathlib import Path
from tempfile import TemporaryDirectory
import sys
import struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from cyd_test_compare_audit import identity_changes

base="a"*40
head="b"*40
addr=0x3f400020
a=bytearray(512)
a[:4]=bytes.fromhex("3254cdab")
a[80:96]=b"12:34:56".ljust(16,b"\0")
a[96:112]=b"Dec  9 2026".ljust(16,b"\0")
a[300:341]=base.encode()+b"\0"
b=bytearray(a)
b[80:96]=b"12:35:00".ljust(16,b"\0")
b[96:112]=b"Dec 12 2026".ljust(16,b"\0")
b[300:341]=head.encode()+b"\0"
def sections(buf):
    return {".flash.rodata":(1,2,addr,len(buf),4,bytes(buf)),
            ".flash.text":(1,6,0x400d0000,4,4,b"code")}
with TemporaryDirectory() as tmp:
    def image(name,payload):
        path=Path(tmp)/name
        header=bytes((0xe9,1))+bytes(22)
        path.write_bytes(header+struct.pack("<II",addr,len(payload))+bytes(payload))
        return path
    old,new=image("old.bin",a),image("new.bin",b)
    assert len(identity_changes(sections(a),sections(b),base,head,old,new))==3
    # Actual CYD: descriptor in a separate allocated section, with the
    # source SHA in rodata at the next linked address.
    def split(buf):
        x=sections(buf)
        x[".flash.appdesc"]=(1,2,addr,256,4,bytes(buf[:256]))
        x[".flash.rodata"]=(1,2,addr+256,len(buf)-256,4,bytes(buf[256:]))
        return x
    b_same=bytearray(b); b_same[:256]=a[:256]
    split_new=image("split-new.bin",b_same)
    assert len(identity_changes(split(a),split(b_same),base,head,old,split_new))==1
    for offset in (0,16,48,112,144,250,299,340,400):
        mutant=bytearray(b); mutant[offset]^=1
        try:
            identity_changes(sections(a),sections(mutant),base,head,old,new)
        except AssertionError:
            pass
        else:
            raise AssertionError(f"unattributed change accepted at {offset}")
    c=sections(b); c[".flash.text"]=(*c[".flash.text"][:-1],b"bad!")
    try:
        identity_changes(sections(a),c,base,head,old,new)
    except AssertionError:
        pass
    else:
        raise AssertionError("code mutation accepted")
print("P7 identity attribution host PASS: SHA, app time/date, unrelated bytes rejected")
