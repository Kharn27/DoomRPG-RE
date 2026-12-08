"""Generate deterministic P4 LEVEL UP ROM from the immutable P1 artwork."""
from pathlib import Path
import hashlib
import re
import zlib

# Exact immutable user-pushed source; layout work happens only on the host.
SOURCE_SHA = {
    "base_p1.rgb565": "317a44e2330187c00538d812b59a4c5d329b6839021dfb76a374964080b9eff4",
    "health_restored_p1.rgb565": "f5fb89ace0f18f7c27885a742b66353516b256074748ba3a69eaa2ceb8c6818d",
}
# Half-open source/destination row spans. Keep title, face, level field,
# outer footer and CONTINUE pixels fixed. Compress lower portrait/decor
# and expand card labels and their value rows. No interpolation or runtime resize.
ROW_LAYOUT = (
    (0,58,0,58),(58,83,58,66),(83,100,66,80),(100,118,80,101),
    (118,135,101,123),(135,139,123,127),(139,153,127,146),
    (153,171,146,170),(171,174,170,174),(174,240,174,240),
)

def recompose(filename, source):
    if hashlib.sha256(source).hexdigest() != SOURCE_SHA[filename]:
        raise ValueError("LEVELUP source artwork mismatch: " + filename)
    if filename == "base_p1.rgb565":
        assert len(source) == 320*240*2
        output = bytearray()
        for start,end,top,bottom in ROW_LAYOUT:
            assert len(output) == top*640
            for y in range(top,bottom):
                sy = start + (y-top)*(end-start)//(bottom-top)
                output.extend(source[sy*640:(sy+1)*640])
        assert len(output) == 153600
        return bytes(output)
    if filename == "health_restored_p1.rgb565":
        assert len(source) == 127*11*2
        output = bytearray()
        for y in range(15):
            for x in range(169):
                pos = (y*11//15*127+x*127//169)*2
                output.extend(source[pos:pos+2])
        return bytes(output)
    raise ValueError(filename)

def encode_lz4(raw):
    """Deterministic raw LZ4 block, no external package or frame wrapper."""
    data = bytearray()
    last = {}
    anchor = i = 0
    size = len(raw)
    def extra(n):
        while n >= 255:
            data.append(255)
            n -= 255
        data.append(n)
    # LZ4 block termination: last match starts >=12 bytes before end;
    # at least five literal bytes remain after the last match.
    while i + 12 <= size:
        key = raw[i:i+4]
        p = last.get(key)
        last[key] = i
        if p is None or i-p > 65535:
            i += 1
            continue
        match = 4
        while i+match < size-5 and raw[p+match] == raw[i+match]:
            match += 1
        literals = i-anchor
        data.append((min(literals,15)<<4)|min(match-4,15))
        if literals >= 15:
            extra(literals-15)
        data.extend(raw[anchor:i])
        data.extend((i-p).to_bytes(2,"little"))
        if match-4 >= 15:
            extra(match-4-15)
        for j in range(i+1,i+match):
            if j+4 <= size:
                last[raw[j:j+4]] = j
        i += match
        anchor = i
    literals = size-anchor
    data.append(min(literals,15)<<4)
    if literals >= 15:
        extra(literals-15)
    data.extend(raw[anchor:])
    return bytes(data)

def encode_bands(raw):
    pack = bytearray()
    offsets = [0]
    for i in range(0,len(raw),5120):
        band = raw[i:i+5120]
        compressed = encode_lz4(band)
        # Exact raw passthrough when compression cannot save bytes.
        pack.extend(compressed if len(compressed)<len(band) else band)
        offsets.append(len(pack))
    assert len(offsets)==31 and len(pack)+124<len(raw)
    print("[LEVELUP-LZ4-BUILD] bytes=%d metadata=124 maxBand=%d SHA256=%s" %
          (len(pack),max(b-a for a,b in zip(offsets,offsets[1:])),hashlib.sha256(pack).hexdigest()))
    return bytes(pack),offsets

def encode_index8(raw,tag="LEVELUP"):
    """Global 256-color palette, no dithering. RGB565 palette is the runtime truth."""
    import struct
    from PIL import Image, ImageChops, ImageStat
    rgb=bytearray()
    for (p,) in struct.iter_unpack("<H",raw):
        r,g,b=p>>11,(p>>5)&63,p&31
        rgb.extend(((r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)))
    original=Image.frombytes("RGB",(320,240),bytes(rgb))
    quant=original.quantize(colors=256,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    indices=quant.tobytes()
    pal=quant.getpalette()
    assert len(indices)==76800 and len(pal)==768
    palette=[((pal[i]>>3)<<11)|((pal[i+1]>>2)<<5)|(pal[i+2]>>3) for i in range(0,768,3)]
    words=[struct.pack("<H",p) for p in palette]
    expanded=b"".join(words[i] for i in indices)
    crcs=[zlib.crc32(expanded[i:i+5120]) for i in range(0,len(expanded),5120)]
    rgb565pal=[]
    for p in palette:
        r,g,b=p>>11,(p>>5)&63,p&31
        rgb565pal.extend(((r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)))
    quant.putpalette(rgb565pal)
    rms=ImageStat.Stat(ImageChops.difference(original,quant.convert("RGB"))).rms
    future=sum(min(2560,len(encode_lz4(indices[i:i+2560]))) for i in range(0,76800,2560))
    print("[%s-INDEX8-BUILD] indices=76800 palette=512 crc=120 RGB_RMS=%s indexSHA256=%s futureLz4Payload=%d futureTotal=%d" %
          (tag,rms,hashlib.sha256(indices).hexdigest(),future,future+512+124+120))
    return indices,palette,crcs,expanded

# Immutable P3 physical candidate / CI witness. Fail rather than silently
# accepting a different quantizer result or changing the P4 comparison.
P3_INDEX_SHA = "8c1e40f5d543e84da18aa9e051923f4960e203cef9956fc21121e352c211c301"

def encode_index_bands(indices):
    if len(indices)!=76800 or hashlib.sha256(indices).hexdigest()!=P3_INDEX_SHA:
        raise ValueError("LEVELUP P3 INDEX8 identity mismatch")
    pack=bytearray()
    offsets=[0]
    for i in range(0,len(indices),2560):
        band=indices[i:i+2560]
        block=encode_lz4(band)
        pack.extend(block if len(block)<len(band) else band)
        offsets.append(len(pack))
    if len(offsets)!=31 or len(pack)!=57912:
        raise ValueError("LEVELUP P4 payload differs from P3 CI witness")
    print("[LEVELUP-INDEX8-LZ4-BUILD] payload=%d palette=512 offsets=124 crc=120 overlay=5070 assets=%d rawBands=%d maxBand=%d packSHA256=%s" %
          (len(pack),len(pack)+5826,sum(b-a==2560 for a,b in zip(offsets,offsets[1:])),
           max(b-a for a,b in zip(offsets,offsets[1:])),hashlib.sha256(pack).hexdigest()))
    return bytes(pack),offsets

def generate(root, out, reference=False):
    root, out = Path(root), Path(out)
    src = (root / "ESP32/src/esp_level_up_ui.c").read_text()
    folder = root / "sdroot/doomrpg/img"
    lines = ["#pragma once", "#include <stdint.h>", "// P4 same P3 global INDEX8, LZ4 bands, RGB565 palette, exact health overlay."]
    total = 0
    for name, filename, table, stride, count in [
        ("kLevelUpBaseRom", "base_p1.rgb565", "baseCrc", 5120, 30),
        ("kLevelUpHealthRom", "health_restored_p1.rgb565", "healthCrc", 338, 15),
    ]:
        raw = recompose(filename, (folder / filename).read_bytes())
        match = re.search(r"EspLevelUpUi_" + table + r"\[[^\]]+\]=\{([^}]+)\}", src)
        expected = [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]+)U", match.group(1))]
        actual = [zlib.crc32(raw[i:i+stride]) for i in range(0, len(raw), stride)]
        if len(raw) != stride*count or actual != expected:
            raise ValueError("LEVELUP ROM asset mismatch: " + filename)
        total += len(raw)
        if name == "kLevelUpBaseRom" and not reference:
            raw, palette, crcs, _ = encode_index8(raw)
            raw, offsets = encode_index_bands(raw)
            name = "kLevelUpIndexLz4Rom"
            lines.append("static const uint32_t kLevelUpIndexOffsets[31] = {%s};" %
                         ",".join("0x%08xU" % v for v in offsets))
            lines.append("alignas(4) static const uint16_t kLevelUpIndexPalette[256] = {%s};" %
                         ",".join("0x%04xU" % v for v in palette))
            lines.append("static const uint32_t kLevelUpIndexCrc[30] = {%s};" %
                         ",".join("0x%08xU" % v for v in crcs))
        lines.append("alignas(4) static const uint8_t %s[%d] = {" % (name, len(raw)))
        for i in range(0,len(raw),24):
            lines.append("    " + ",".join("0x%02x" % x for x in raw[i:i+24]) + ",")
        lines.append("};")
        print("[LEVELUP-ROM-BUILD] %s bytes=%d SHA256=%s" %
              (filename,len(raw),hashlib.sha256(raw).hexdigest()))
    assert total == 158670
    content = "\n".join(lines)+"\n"
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text() != content:
        out.write_text(content,encoding="ascii")
