"""P7d: telemetry is optional; the three real P1 cache owners are not."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = root / "ESP32/src/esp_perf_game_p1.c"
includes = root / "ESP32/include"
owners = {"EspPerfGameP1_sharedTraceCache", "EspPerfGameP1_spatialSpriteIndex",
          "EspPerfGameP1_spatialLineIndex"}

def symbols(obj):
    out = subprocess.check_output(["nm", "-S", "--defined-only", str(obj)], text=True)
    return {p[3]: (int(p[1], 16), p[2]) for line in out.splitlines()
            if len(p := line.split()) == 4}

with tempfile.TemporaryDirectory() as td:
    d = Path(td)
    base = ["cc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Werror",
            "-DDOOMRPG_PERF_GAME_P1=1", "-I", str(includes)]
    for stats in (0, 1):
        subprocess.run(base + [f"-DDOOMRPG_PERF_GAME_P1_STATS={stats}",
                              "-c", str(src), "-o", str(d / f"p{stats}.o")], check=True)
    off, on = symbols(d / "p0.o"), symbols(d / "p1.o")
    assert owners <= off.keys() and owners <= on.keys()
    for owner in owners:
        assert off[owner] == on[owner], (owner, off[owner], on[owner])
    funcs = lambda s: {name for name, (_, kind) in s.items() if kind == "T"}
    assert funcs(off) == funcs(on), (funcs(off), funcs(on))
    data = lambda s: {name: size for name, (size, kind) in s.items()
                      if kind.lower() in ("b", "d", "s", "g")}
    assert set(data(off)) == owners, data(off)
    savings = sum(data(on).values()) - sum(data(off).values())
    assert savings >= 1600, savings
    probe = d / "probe.c"
    probe.write_text(r'''
#include <assert.h>
#include <string.h>
#include "esp_perf_game_p1.h"
#include "esp_perf_trace_cache.h"
#include "esp_perf_spatial_sprite.h"
#include "esp_perf_spatial_line.h"
int main(void) {
    int sideEffect = 0, value = 0;
    EspPerfGameP1Snapshot a, before;
    EspPerfGameP1Load b;
    EspPerfGameP1Phase c;
    memset(&a, 0x5a, sizeof(a)); before = a;
    EspPerfGameP1_lineBuild(++sideEffect);
    assert(sideEffect == 1);
    EspPerfTraceCache_begin(&EspPerfGameP1_sharedTraceCache);
    EspPerfTraceCache_store(&EspPerfGameP1_sharedTraceCache, 1, 2, 3, 4, 5, 6, 0, 1);
    assert(EspPerfTraceCache_lookup(&EspPerfGameP1_sharedTraceCache, 1, 2, 3, 4, 5, 6, 0, &value) && value == 1);
    EspPerfGameP1_spatialLineIndex.active = 1;
    EspPerfGameP1_spatialLineIndex.lineCount = 10;
    EspPerfGameP1_spatialSpriteIndex.active = 1;
    EspPerfGameP1_spatialSpriteIndex.spriteCount = 10;
    EspPerfGameP1_serviceEnter();
    EspPerfGameP1_phaseBegin(1, 10);
    EspPerfGameP1_phaseEnd(1, 20);
    EspPerfGameP1_frame(100, 50, 0, 1, 1);
    EspPerfGameP1_sequence(1, 2, 0, 1, 0, 0, 20, 1, 0);
    assert(!EspPerfGameP1_snapshot(0, &a) && memcmp(&a, &before, sizeof(a)) == 0);
    assert(!EspPerfGameP1_loadSnapshot(0, &b));
    assert(!EspPerfGameP1_phaseSnapshot(0, &c));
    EspPerfGameP1_reset();
    assert(!EspPerfGameP1_spatialLineIndex.active && !EspPerfGameP1_spatialLineIndex.lineCount);
    assert(!EspPerfGameP1_spatialSpriteIndex.active && !EspPerfGameP1_spatialSpriteIndex.spriteCount);
    /* Original reset does not end the independently scoped trace cache. */
    assert(EspPerfGameP1_sharedTraceCache.active && EspPerfGameP1_sharedTraceCache.count == 1);
    EspPerfTraceCache_end(&EspPerfGameP1_sharedTraceCache);
    return 0;
}
''')
    subprocess.run(base + [str(probe), str(d / "p0.o"), "-o", str(d / "probe")], check=True)
    subprocess.run([str(d / "probe")], check=True)
    print(f"P7d HOST PASS: identical cache symbols/API, stats-off no telemetry data; host symbol bytes reclaimed={savings}")
