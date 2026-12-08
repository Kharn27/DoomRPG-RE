"""Deterministic build-time precomposition of the 29 canonical BMP V4 assets.
Only stdlib, no Pillow dependency for PlatformIO. Output is immutable C++
RGB565 data, not a RAM framebuffer. The host oracle independently compares
every resulting pixel to the production P1 decoder and original preview.
"""
import hashlib
import json
from pathlib import Path
import struct

W,H=320,240

def compose(root):
    root=Path(root)
    art=root/"artwork/end_mission"
    manifest=json.loads((art/"manifest.json").read_text(encoding="utf-8"))
    hashes={Path(p).stem.removeprefix("end_mission_"):h
            for h,p in (line.split() for line in (art/"SHA256SUMS_BMP.txt").read_text().splitlines())}
    assets={a["id"]:a for a in manifest["assets"]}
    order=manifest["draw_order"]
    if len(assets)!=29 or len(order)!=29 or set(assets)!=set(order) or set(hashes)!=set(order):
        raise ValueError("ENDMISSION invalid asset inventory")
    frame=[0]*(W*H)
    covered=bytearray(W*H)
    for name in order:
        a=assets[name]
        x,y,w,h=(a[k] for k in ("x","y","w","h"))
        raw=(root/"sdroot/doomrpg/img"/f"end_mission_{name}.bmp").read_bytes()
        if not (w>0 and h>0 and 0<=x<=W-w and 0<=y<=H-h and
                len(raw)==122+w*h*4 and hashlib.sha256(raw).hexdigest()==hashes[name] and
                raw[:2]==b"BM" and struct.unpack_from("<I",raw,2)[0]==len(raw) and
                struct.unpack_from("<I",raw,10)[0]==122 and
                struct.unpack_from("<IiiHHI",raw,14)==(108,w,h,1,32,3) and
                struct.unpack_from("<IIII",raw,54)==(0xff0000,0xff00,0xff,0xff000000)):
            raise ValueError("ENDMISSION invalid BMP: "+name)
        for j in range(h):
            for i in range(w):
                offset=122+4*((h-1-j)*w+i)
                b,g,r,alpha=raw[offset:offset+4]
                if alpha not in (0,255):
                    raise ValueError("ENDMISSION unsupported alpha: "+name)
                if alpha:
                    dest=(y+j)*W+x+i
                    frame[dest]=((r&248)<<8)|((g&252)<<3)|(b>>3)
                    covered[dest]=1
    if not all(covered):
        raise ValueError("ENDMISSION uncovered physical pixels")
    return frame

def generate(root,out):
    frame=compose(root)
    payload=struct.pack("<%dH"%len(frame),*frame)
    lines=["// Generated from 29 SHA256-verified canonical BMPs; DO NOT EDIT.",
           "// RGB565 LE SHA256: "+hashlib.sha256(payload).hexdigest(),
           "#pragma once","#include <stdint.h>",
           "alignas(4) static const uint16_t kEndMissionBackground[76800] = {"]
    for i in range(0,len(frame),16):
        lines.append("    "+",".join("0x%04x"%v for v in frame[i:i+16])+",")
    lines.append("};")
    content="\n".join(lines)+"\n"
    out=Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text(encoding="ascii")!=content:
        out.write_text(content,encoding="ascii")
    print("[ENDMISSION-BUILD] assets=29 pixels=76800 flashBytes=153600 SHA256="+hashlib.sha256(payload).hexdigest())
    return frame

def generate_sd_crc(root,out,include_mission=True):
    """Build only a 120-byte table, independently from canonical BMPs."""
    import zlib
    # PlatformIO and the host oracle load this generator with runpy, so
    # resolve its sibling explicitly rather than relying on sys.path.
    import runpy
    compose_death_four_actions=runpy.run_path(str(Path(__file__).with_name(
        "compose_death_footer.py")))["compose_death_four_actions"]
    root=Path(root)
    checks=[]
    content="#pragma once\n#include <stdint.h>\n"
    if include_mission:
        # Historical host SD oracle only; production builds use canonical BMPs
        # directly for Mission and no longer require a regenerated SD copy.
        frame=compose(root)
        payload=struct.pack("<%dH"%len(frame),*frame)
        if (root/"sdroot/doomrpg/img/end_mission_background.rgb565").read_bytes()!=payload:
            raise ValueError("ENDMISSION stale SD background: regenerate offline")
        checks=[zlib.crc32(payload[i:i+5120]) for i in range(0,len(payload),5120)]
        if len(checks)!=30:
            raise ValueError("ENDMISSION invalid strip count")
        content+=("static const uint32_t kEndMissionStripCrc[30] = {\n"
                  +",".join("0x%08xU"%v for v in checks)+"\n};\n")
    # Death canonical payload is also independently verified by the offline
    # exporter in CI. Build refuses stale or missing SD copies.
    art=root/"artwork/player_death"
    death=(root/"sdroot/doomrpg/img/player_death_background.rgb565").read_bytes()
    m=json.loads((art/"manifest.json").read_text(encoding="utf-8"))
    if (len(death)!=153600 or death!=(art/"background_320x240.rgb565").read_bytes()
            or hashlib.sha256(death).hexdigest()!=m["background_rgb565_sha256"]):
        raise ValueError("PLAYERDEATH stale SD background")
    dchecks=[zlib.crc32(death[i:i+5120]) for i in range(0,len(death),5120)]
    content+=("static const uint32_t kPlayerDeathStripCrc[30] = {\n"
              +",".join("0x%08xU"%v for v in dchecks)+"\n};\n")
    four=compose_death_four_actions(death)
    if (root/"sdroot/doomrpg/img/player_death_four_actions.rgb565").read_bytes()!=four:
        raise ValueError("PLAYERDEATH stale four-action SD background")
    fchecks=[zlib.crc32(four[i:i+5120]) for i in range(0,len(four),5120)]
    content+=("static const uint32_t kPlayerDeathFourStripCrc[30] = {\n"
              +",".join("0x%08xU"%v for v in fchecks)+"\n};\n")
    out=Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text(encoding="ascii")!=content:
        out.write_text(content,encoding="ascii")
    if include_mission:
        print("[ENDMISSION-BUILD] source=sd-rgb565 bytes=153600 crcTableBytes=120 SHA256="
              +hashlib.sha256(payload).hexdigest())
    else:
        print("[DEATHUI-BUILD] source=sd-rgb565 variants=2 crcTableBytes=240")
    return checks

def generate_index_rom(root,out):
    """Mission only: canonical precomposition, P4 no-dither quantizer and raw LZ4 blocks."""
    import runpy
    root=Path(root)
    raw=struct.pack("<76800H",*compose(root))
    codec=runpy.run_path(str(Path(__file__).with_name("generate_level_up_rom.py")))
    indices,palette,crcs,expanded=codec["encode_index8"](raw,tag="ENDMISSION")
    pack=bytearray()
    offsets=[0]
    for i in range(0,len(indices),2560):
        band=indices[i:i+2560]
        block=codec["encode_lz4"](band)
        pack.extend(block if len(block)<len(band) else band)
        offsets.append(len(pack))
    if len(offsets)!=31 or len(crcs)!=30 or len(palette)!=256:
        raise ValueError("ENDMISSION invalid indexed geometry")
    total=len(pack)+512+124+120
    if total>80000:
        raise ValueError("ENDMISSION candidate exceeds 80000 B artwork budget")
    lines=["#pragma once","#include <stdint.h>",
           "// Mission only; quantized RGB565 CRC before dynamic text."]
    for name,values,kind,fmt in [
        ("kMissionPack",pack,"uint8_t","0x%02x"),
        ("kMissionOffsets",offsets,"uint32_t","0x%08xU"),
        ("kMissionPalette",palette,"uint16_t","0x%04xU"),
        ("kMissionCrc",crcs,"uint32_t","0x%08xU"),
    ]:
        lines.append("alignas(4) static const %s %s[%d] = {"%(kind,name,len(values)))
        for i in range(0,len(values),24):
            lines.append("    "+",".join(fmt%v for v in values[i:i+24])+",")
        lines.append("};")
    out=Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    content="\n".join(lines)+"\n"
    if not out.exists() or out.read_text(encoding="ascii")!=content:
        out.write_text(content,encoding="ascii")
    print("[ENDMISSION-ROM-BUILD] sourceColors=%d payload=%d palette=512 offsets=124 crc=120 assets=%d indexSHA256=%s expandedSHA256=%s packSHA256=%s"%(
        len(set(struct.iter_unpack("<H",raw))),len(pack),total,
        hashlib.sha256(indices).hexdigest(),hashlib.sha256(expanded).hexdigest(),hashlib.sha256(pack).hexdigest()))
    return indices,palette,crcs,expanded
