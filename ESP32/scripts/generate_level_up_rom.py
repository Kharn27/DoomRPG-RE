"""Generate exact immutable LEVEL UP ROM, verified against canonical SD assets."""
from pathlib import Path
import hashlib
import re
import zlib

def generate(root, out):
    root, out = Path(root), Path(out)
    src = (root / "ESP32/src/esp_level_up_ui.c").read_text()
    folder = root / "sdroot/doomrpg/img"
    lines = ["#pragma once", "#include <stdint.h>", "// Exact RGB565 LE in app flash."]
    total = 0
    for name, filename, table, stride, count in [
        ("kLevelUpBaseRom", "base_p1.rgb565", "baseCrc", 5120, 30),
        ("kLevelUpHealthRom", "health_restored_p1.rgb565", "healthCrc", 254, 11),
    ]:
        raw = (folder / filename).read_bytes()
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
    assert total == 156394
    content = "\n".join(lines)+"\n"
    out.parent.mkdir(parents=True,exist_ok=True)
    if not out.exists() or out.read_text() != content:
        out.write_text(content,encoding="ascii")
