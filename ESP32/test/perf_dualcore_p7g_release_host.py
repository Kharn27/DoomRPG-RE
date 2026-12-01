#!/usr/bin/env python3
"""P7g: production flags retain caches + DAC affinity, remove P7 observer.
Compile actual disabled observer and caller stubs, not a surrogate model.
"""
from pathlib import Path
import re
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
src=root/"src"
ini=(root/"platformio.ini").read_text()
normal=ini.split("[env:esp32-cyd]",1)[1].split("\n[env:",1)[0]
for key, val in {
    "DOOMRPG_PERF_GAME_P1":1,
    "DOOMRPG_PERF_GAME_P1_STATS":0,
    "DOOMRPG_PERF_DUALCORE_DAC":1,
    "DOOMRPG_PERF_DUALCORE":0,
    "DOOMRPG_PERF_SPRITE_SAMPLE":0,
    "DOOMRPG_PERF_P2_SHADOW":0,
    "DOOMRPG_PERF_P2_COALESCE":1,
    "DOOMRPG_RA2B_CAPTURE":1,
}.items():
    assert re.findall(r"^\s*-D "+key+r"=(\d+)\s*$",normal,re.M)==[str(val)],key
audio=(src/"esp_audio_entrance_music.cpp").read_text()
assert "#if DOOMRPG_PERF_DUALCORE_DAC\n" in audio
assert "#if DOOMRPG_PERF_DUALCORE\n" not in audio
with tempfile.TemporaryDirectory() as td:
    d=Path(td)
    flags=["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror",
           "-DDOOMRPG_PERF_DUALCORE=0","-I",str(src)]
    obj=d/"observer.o"
    subprocess.run(flags+["-c",str(src/"esp_perf_dualcore.cpp"),"-o",str(obj)],check=True)
    symbols=subprocess.check_output(["nm","--defined-only",str(obj)],text=True)
    assert not symbols.strip(),symbols
    caller=d/"caller.cpp"
    caller.write_text(r'''
#include "esp_perf_dualcore.h"
#include <cassert>
int main() {
    P7LcdSample sample{};
    EspPerfDualcore_begin();
    EspPerfDualcore_phase(P7Phase::Game);
    assert(!EspPerfDualcore_lcdBegin(sample));
    EspPerfDualcore_lcdEnd(sample);
    EspPerfDualcore_report(true);
}
''')
    exe=d/"caller"
    subprocess.run(flags+[str(caller),str(obj),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    symbols=subprocess.check_output(["nm","--defined-only",str(exe)],text=True)
    assert "EspPerfDualcore_" not in symbols,symbols
print("P7g PASS: observer object empty, no-op API, caches and DAC route enabled")
