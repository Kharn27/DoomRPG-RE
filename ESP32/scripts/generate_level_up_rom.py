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

def encode_bands(raw):
    """Independent 8-row 4:4:4 baseline JPEGs; same P4 geometry."""
    import io
    import struct
    try:
        from PIL import Image, ImageChops, ImageStat
    except ImportError as exc:
        raise RuntimeError("Install Pillow==11.3.0 in the PlatformIO Python environment") from exc
    assert len(raw) == 153600
    rgb = bytearray()
    for (p,) in struct.iter_unpack("<H", raw):
        r, g, b = p >> 11, (p >> 5) & 63, p & 31
        rgb.extend(((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)))
    image = Image.frombytes("RGB", (320, 240), bytes(rgb))
    pack = bytearray()
    offsets, crcs = [0], []
    reconstructed = Image.new("RGB", image.size)
    for y in range(0, 240, 8):
        out = io.BytesIO()
        image.crop((0, y, 320, y+8)).save(out, format="JPEG", quality=90,
                                          subsampling=0, progressive=False, optimize=False)
        data = out.getvalue()
        assert 0 < len(data) <= 32768 and data[:2] == bytes((255,216)) and data[-2:] == bytes((255,217))
        with Image.open(io.BytesIO(data)) as decoded:
            assert decoded.size == (320, 8) and not decoded.info.get("progressive")
            reconstructed.paste(decoded.convert("RGB"), (0, y))
        pack.extend(data)
        offsets.append(len(pack))
        crcs.append(zlib.crc32(data))
    assert len(offsets) == 31 and len(crcs) == 30
    assert len(pack) + 4*(len(offsets)+len(crcs)) < len(raw), "JPEG must save flash"
    rms = ImageStat.Stat(ImageChops.difference(image, reconstructed)).rms
    print("[LEVELUP-JPEG-BUILD] Q90 4:4:4 bytes=%d metadata=%d maxBand=%d RGB_RMS=%s SHA256=%s" %
          (len(pack),4*(len(offsets)+len(crcs)),max(b-a for a,b in zip(offsets,offsets[1:])),
           rms,hashlib.sha256(pack).hexdigest()))
    return bytes(pack), offsets, crcs

def generate(root, out, reference=False):
    root, out = Path(root), Path(out)
    src = (root / "ESP32/src/esp_level_up_ui.c").read_text()
    folder = root / "sdroot/doomrpg/img"
    lines = ["#pragma once", "#include <stdint.h>", "// P4 canonical art; P1 JPEG base, exact RGB565 health overlay."]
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
            raw, offsets, crcs = encode_bands(raw)
            name = "kLevelUpJpegRom"
            for table_name, values in (("kLevelUpJpegOffsets", offsets), ("kLevelUpJpegCrc", crcs)):
                lines.append("static const uint32_t %s[%d] = {%s};" %
                             (table_name, len(values), ",".join("0x%08xU" % v for v in values)))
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
