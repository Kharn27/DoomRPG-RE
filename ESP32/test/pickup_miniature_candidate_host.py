#!/usr/bin/env python3
"""Actual pickup owner, historical byte parity and compiled adversarial mutants."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src/esp_native_gameplay_pickup_miniature.c"
TEST = ROOT / "test/pickup_miniature_candidate_host.c"
source = SRC.read_text()
old, candidate = source.split("/* C5c: stage only the metadata", 1)
candidate = "/* C5c: stage only the metadata" + candidate
mutants = (
    ("early-fifo", "    out->ready = 1U;", "    state.head = out->head;\n    state.count = out->count;\n    out->ready = 1U;"),
    ("skip-receipt", "receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED ||", "((void)receipt, 0) ||"),
    ("skip-owner", "c->baselineFNV == freshCandidateOwnerFNV()", "1"),
    ("skip-ack", "    EspPickupMini_afterPresent(presentedAtMs);", "    (void)presentedAtMs;"),
    ("skip-abort", "    EspPickupMini_abortFreshCandidate(c);\n    return 1;", "    return 1;"),
    ("stale-underlay", "memcpy(state.background, c->underlay, sizeof(state.background));", "memcpy(state.background, state.colors, sizeof(state.background));"),
)
# Preserve strict warnings for all mutants as well as both real profiles.
with tempfile.TemporaryDirectory() as tmp:
    d = Path(tmp)
    base_fixture = (ROOT / "test/pickup_miniature_host.c").read_text()
    include = '#include "../src/esp_native_gameplay_pickup_miniature.c"'
    assert base_fixture.count(include) == 1
    (d / "pickup_miniature_host.c").write_text(base_fixture.replace(include, '#include "owner.c"'))
    (d / TEST.name).write_text(TEST.read_text())
    def execute(name, body, runner, expected):
        (d / "owner.c").write_text(body)
        exe = d / name
        subprocess.run(["cc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-I" + str(ROOT / "test/host_include"),
                        "-I" + str(ROOT / "test/oracles"),
                        "-I" + str(ROOT / "include"), "-I" + str(ROOT / "src"),
                        "-I" + str(ROOT.parent / "src"),
                        "-DDOOMRPG_CYD_TEST_RUNNER=" + str(runner),
                        str(d / TEST.name), "-o", str(exe)], check=True)
        p = subprocess.run([str(exe)], cwd=d, capture_output=True, text=True)
        if expected:
            assert p.returncode == 0, p.stderr
            print(p.stdout.strip().splitlines()[-1])
        else:
            assert p.returncode != 0, "accepted mutant " + name
    execute("real", source, 0, True)
    execute("runner", source, 1, True)
    for name, a, b in mutants:
        assert candidate.count(a) == 1, name
        execute(name, old + candidate.replace(a, b), 0, False)
print("C5C PICKUP candidate PASS: both profiles, six compiled mutants rejected")
