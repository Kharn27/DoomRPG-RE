"""Build the exact P3 RGB565 art into immutable app flash; no generated assets tracked."""
from pathlib import Path
import re
import hashlib
import zlib

def generate(root, out):
    root = Path(root)
    folder = root / "sdroot/doomrpg/img/load_save"
    base = (folder / "base_p3.rgb565").read_bytes()
    pack = (folder / "overlays_p3.rgb565").read_bytes()
    if len(base) != 153600 or len(pack) != 41520:
        raise ValueError("LOADUI ROM size mismatch")
    header = (root / "ESP32/src/esp_load_save_assets.generated.h").read_text()
    for name, data, stride in [
        ("kLoadBaseCrc", base, 5120),
        ("kLoadPart0Crc", pack[:16280], 370),
        ("kLoadPart1Crc", pack[16280:32560], 370),
        ("kLoadPart2Crc", pack[32560:37040], 160),
        ("kLoadPart3Crc", pack[37040:], 160),
    ]:
        match = re.search(r"\b" + name + r"\[\]\s*=\s*\{([^}]+)\}", header)
        expected = [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]+)U", match.group(1))] if match else []
        actual = [zlib.crc32(data[i:i+stride]) for i in range(0,len(data),stride)]
        if actual != expected:
            raise ValueError("LOADUI ROM CRC mismatch: " + name)
    lines = ["#pragma once", "#include <stdint.h>", "// Generated exact P3 RGB565 LE; read-only app flash."]
    for name, data in [("kLoadBaseRom", base), ("kLoadPackRom", pack)]:
        lines.append("alignas(4) static const uint8_t %s[%d] = {" % (name,len(data)))
        for i in range(0,len(data),24):
            lines.append("    " + ",".join("0x%02x" % x for x in data[i:i+24]) + ",")
        lines.append("};")
    content = "\n".join(lines) + "\n"
    out = Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text() != content:
        out.write_text(content,encoding="ascii")
    print("[LOADUI-ROM-BUILD] bytes=%d baseSHA256=%s packSHA256=%s" %
          (len(base)+len(pack), hashlib.sha256(base).hexdigest(), hashlib.sha256(pack).hexdigest()))
