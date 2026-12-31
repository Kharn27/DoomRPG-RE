#!/usr/bin/env python3
"""P7 baseline registry contract. Does not equate case counts with coverage."""
import json
from pathlib import Path
import re

root = Path(__file__).resolve().parents[2]
manifest = json.loads((root / "ESP32/test/cyd_test_p7_baseline.json").read_text())
# Keep the material P7 baseline immutable; extend only the current registry.
assert manifest["registered_suites"] == 32 and manifest["registered_cases"] == 122
suites = manifest["suites"] + [{
    "name": "subtype10", "cases": 1, "case_ids": [1], "timeout_ms": 60000,
    "mode": "LIVE_GAMEPLAY", "label": "SUBTYPE10",
    "source": "ESP32/src/cyd_test_subtype10_suite.cpp", "symbol": "cydTestSubtype10Suite",
}]
# Existing IDs remain unchanged; append 10 storage and 6 RGB cases.
suites = [dict(x,cases=20,case_ids=list(range(1,21))) if x["name"]=="save_isolation"
          else dict(x,cases=14,case_ids=list(range(1,15))) if x["name"]=="load_ui_rgb"
          else x for x in suites]
registry = (root / "ESP32/src/cyd_test_registry.cpp").read_text()
body = re.search(r"\bcydTestSuites\[\]\s*=\s*\{(.*?)\};", registry, re.S).group(1)
# Preserve exact Classic census, while checking the two independent HD registries.
prime = "#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    cydTestHDPrimeSuite\n#else\n"
hd = ("#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\n"
      "    cydTestRes60DoorSuite,\n    cydTestRes60ResidentSuite,\n    cydTestRes60EntrySuite\n#else\n")
assert body.startswith("\n"+prime) and body.endswith("#endif\n#endif\n")
assert body.count(hd)==1
body=body[len(prime)+1:-len("#endif\n#endif\n")].replace(hd, "", 1)
tokens = re.findall(r"\{[^{}]*\}|cydTest\w+Suite", body, re.S)
assert not re.sub(r"\{[^{}]*\}|cydTest\w+Suite|[\s,]", "", body), "unparsed registry data"
assert len(tokens) == len(suites) == manifest["registered_suites"] + 1

def count(expr, source):
    if re.fullmatch(r"\d+U?", expr):
        return int(expr.rstrip("U"))
    if expr == "ESP_LOAD_SAVE_SLOTS":
        header = (root / "ESP32/include/esp_load_save_ui.h").read_text()
        return int(re.search(r"ESP_LOAD_SAVE_SLOTS=(\d+)", header).group(1))
    if expr == "ESP_MAP_CATALOG_COUNT":
        header = (root / "ESP32/include/esp_map_catalog.h").read_text()
        return int(re.search(r"#define ESP_MAP_CATALOG_COUNT\s+(\d+)U?", header).group(1))
    if expr in ("sizeof(maps)", "(uint8_t)DIALOG_CASE_COUNT"):
        maps = re.search(r"\bmaps\[\]\s*=\s*\{([^{}]*)\}", source).group(1)
        n = len(re.findall(r"\b\d+U?\b", maps))
        if expr == "(uint8_t)DIALOG_CASE_COUNT":
            hdr = (root / "ESP32/include/cyd_test_givemap_cases.h").read_text()
            fixtures = re.search(r"\bgiveMapCases\[\]\s*=\s*\{(.*?)\n\};", hdr, re.S).group(1)
            n += len(re.findall(r"^\s*\{\d+U,", fixtures, re.M))
        return n
    raise AssertionError(("unknown count expression", expr))

for item, token in zip(suites, tokens):
    source = (root / item["source"]).read_text()
    if item["symbol"] is None:
        assert token.startswith("{"), item
        desc = token[1:-1]
    else:
        assert token == item["symbol"], (item, token)
        desc = re.search(r"\bCydTestSuite\s+" + re.escape(token) +
                         r"\s*=\s*\{(.*?)\};", source, re.S).group(1)
    f = [v.strip() for v in desc.split(",")]
    assert len(f) == 9, (item["name"], f)
    actual = (json.loads(f[0]), count(f[1], source), int(f[2].rstrip("U")),
              json.loads(f[6]), f[7])
    expected = (item["name"], item["cases"], item["timeout_ms"],
                item["label"], "CYD_TEST_" + item["mode"])
    assert actual == expected, (actual, expected)
    assert item["case_ids"] == list(range(1, item["cases"] + 1))
assert sum(x["cases"] for x in suites) == manifest["registered_cases"] + 17
print("P7 registry contract PASS: 32 original suites / 122 stable IDs plus SUBTYPE10 and 20-slot expansion (33 / 139)")
