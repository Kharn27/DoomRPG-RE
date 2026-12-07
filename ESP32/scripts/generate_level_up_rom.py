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

def generate(root, out):
    root, out = Path(root), Path(out)
    src = (root / "ESP32/src/esp_level_up_ui.c").read_text()
    folder = root / "sdroot/doomrpg/img"
    lines = ["#pragma once", "#include <stdint.h>", "// P4 recomposed RGB565 LE in app flash."]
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
