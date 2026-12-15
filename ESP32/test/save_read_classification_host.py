#!/usr/bin/env python3
"""P0e-b1: real historical read dispatcher, actual ABI structs, controlled leaves.

Transport classification only. Validator outcomes are controlled, not CRC or
semantic parity claims; no FAT, SD/audio, or physical qualification.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")
TYPES = SOURCE[SOURCE.index("struct NativeSaveCore {"):SOURCE.index("uint8_t statusCursor;")]
BODY = SOURCE[SOURCE.index("EspSaveFileState readRecordPathState("):SOURCE.index("bool readBestRecord(")]

PRE = r'''
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "esp_save_publication.h"
#include "esp_player_view_state.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_map_script_state.h"
#include "esp_map_line_checkpoint.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_map_automap_state.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_player_fresh_map_state.h"
'''

LEAVES = r'''
using State = EspSaveFileState;
static std::vector<uint8_t> disk;
static bool present = true, reject = false, failAlloc = false, changedSize = false;
static unsigned opens = 0, handles = 0, allocations = 0, reads = 0, validations = 0;
static unsigned failOpen = 0, failRead = 0, shortBytes = 0;
static bool failSeek = false;
static uint16_t version = 0;
static constexpr int FILE_READ = 1;
namespace EspSdAudioGate { struct MainGuard { MainGuard() {} ~MainGuard() {} }; }
struct File {
    bool valid = false;
    size_t cursor = 0;
    explicit operator bool() const { return valid; }
    size_t size() const { assert(valid); return disk.size() + (changedSize && opens == 2 ? 1U : 0U); }
    size_t read(uint8_t* out, size_t count) {
        assert(valid && cursor <= disk.size());
        ++reads;
        count = std::min(count, disk.size() - cursor);
        if (reads == failRead) {
            assert(shortBytes < count);
            count = shortBytes;
        }
        if (count) std::memcpy(out, disk.data() + cursor, count);
        cursor += count;
        return count;
    }
    bool seek(size_t off) {
        if (!valid || failSeek || off > disk.size()) return false;
        cursor = off; return true;
    }
    void close() {
        assert(valid && handles == 1);
        valid = false; --handles;
    }
};
static struct SDStub {
    bool exists(const char*) { return present; }
    File open(const char*, int mode) {
        assert(mode == FILE_READ && handles == 0);
        ++opens;
        if (opens == failOpen) return {};
        ++handles;
        return {true, 0};
    }
} SD;
static void* hostMalloc(size_t n) {
    assert(handles == 0 && allocations == 0);
    if (failAlloc) return nullptr;
    void* p = std::malloc(n);
    assert(p); ++allocations;
    return p;
}
static void hostFree(void* p) {
    assert(handles == 0 && allocations == 1 && p);
    --allocations; std::free(p);
}
static bool check(const NativeSaveCore& core, uint16_t expected) {
    ++validations;
    assert(core.version == version && core.recordBytes == disk.size());
    assert(expected == version && core.magic[0] == 0x42);
    return !reject;
}
static bool recordV1Valid(const NativeSaveCore& v) { return check(v, 1); }
static bool recordV2Valid(const NativeSaveRecordV2& v) { return check(v.core, 2); }
static bool recordV3Valid(const NativeSaveRecordV3& v) { return check(v.core, 3); }
static bool recordV4Valid(const NativeSaveRecordV4& v) { return check(v.core, 4); }
static bool loadedV5Valid(const LoadedSaveRecord& v) { return check(v.core, 5); }
static bool loadedV6Valid(const LoadedSaveRecord& v, const EspNativeGameplayCrateTransformSnapshot&) {
    return check(v.core, 6);
}
static bool loadedV7Valid(const LoadedSaveRecord& v, const EspNativeGameplayCrateTransformSnapshot&,
                          const EspMapAutomapSnapshot&) { return check(v.core, 7); }
static bool loadedV8Valid(const LoadedSaveRecord& v, const EspNativeGameplayCrateTransformSnapshot&,
                          const EspMapAutomapSnapshot&, const EspNativeGameplayMonsterStateSnapshot&) {
    return check(v.core, 8);
}
static bool loadedV9Valid(const LoadedSaveRecord& v, const EspNativeGameplayCrateTransformSnapshot&,
                          const EspMapAutomapSnapshot&, const NativeSaveRecordV9Tail&,
                          const EspNativeGameplayMonsterDropSnapshot* drops) {
    assert(version >= 9 && version <= 12 && (drops != nullptr) == (version >= 11));
    return check(v.core, version);
}
'''

POST = r'''
static const size_t lengths[] = {0, 132, 276, 808, 1212, 1356, 1532, 1936,
                                 3548, 5444, 5460, 5604, 5604};
static void fixture(unsigned v) {
    assert(handles == 0 && allocations == 0);
    version = static_cast<uint16_t>(v);
    disk.assign(lengths[v], 0);
    NativeSaveCore core{};
    core.magic[0] = 0x42; core.version = version;
    core.recordBytes = static_cast<uint16_t>(disk.size());
    std::memcpy(disk.data(), &core, sizeof(core));
    present = true; reject = failAlloc = changedSize = false;
    opens = reads = validations = failOpen = failRead = shortBytes = 0;
}
static State run() {
    LoadedSaveRecord out{};
    const auto state = readRecordPathState("checkpoint", &out);
    assert(handles == 0 && allocations == 0);
    if (state == State::Valid) {
        assert(out.core.version == version && out.fileBytes == disk.size());
        assert(out.hasResources == (version >= 2));
        assert(out.hasScript == (version >= 3));
        assert(out.hasLines == (version >= 4));
        assert(out.hasActionRemoved == (version >= 5));
        assert(out.hasAutomap == (version >= 7));
        assert(out.hasMonsterSpatial == (version >= 9));
        assert(out.hasMonsterDrops == (version >= 11));
    }
    return state;
}
int main() {
    unsigned shortReads = 0, collision = 0, io = 0;
    for (unsigned v = 1; v <= 12; ++v) {
        fixture(v);
        assert(run() == State::Valid && validations == 1);
        const unsigned sections = reads;
        assert(sections == (v <= 5 ? 1U : v == 6 ? 2U : v == 7 ? 3U :
                            v <= 9 ? 4U : v == 10 ? 5U : 6U));
        assert(opens == (v >= 8 ? 2U : 1U));

        fixture(v); reject = true;
        assert(run() == State::Invalid && validations == 1);
        for (unsigned part = 1; part <= sections; ++part) {
            fixture(v); failRead = part;
            assert(run() == State::Indeterminate && validations == 0 && reads == part);
            ++shortReads;
        }
        // Historical ambiguity: a short prefix equal to the next section's
        // length must never advance to that section or a validator.
        if (v >= 6) {
            fixture(v); failRead = 1; shortBytes = 176;
            assert(run() == State::Indeterminate && validations == 0 && reads == 1);
            ++collision;
        }
        if (v >= 7) {
            fixture(v); failRead = 1; shortBytes = 404;
            assert(run() == State::Indeterminate && validations == 0 && reads == 1);
            ++collision;
        }
        fixture(v); present = false;
        assert(run() == State::Indeterminate && opens == 0); ++io;
        fixture(v); failOpen = 1;
        assert(run() == State::Indeterminate && validations == 0); ++io;
        if (v >= 8) {
            fixture(v); failAlloc = true;
            assert(run() == State::Indeterminate && opens == 1 && validations == 0); ++io;
            fixture(v); failOpen = 2;
            assert(run() == State::Indeterminate && validations == 0); ++io;
            fixture(v); changedSize = true;
            assert(run() == State::Indeterminate && reads == 0 && validations == 0); ++io;
        }
        fixture(v); LoadedSaveRecord out{};
        assert(readRecordPath("checkpoint", &out));
        fixture(v); reject = true;
        assert(!readRecordPath("checkpoint", &out));
        fixture(v); failRead = 1;
        assert(!readRecordPath("checkpoint", &out));
    }
    fixture(12); disk.clear();
    assert(run() == State::Indeterminate && reads == 0 && validations == 0);
    fixture(12); disk.push_back(0);
    assert(run() == State::Indeterminate && reads == 0 && validations == 0);
    assert(shortReads == 35 && collision == 13 && io == 39);
    std::printf("PASS P0e-b1 real reader versions=12 invalid=12 short=%u "
                "size-collision=%u transport=%u unsupported=2 bool=36\n",
                shortReads, collision, io);
}
'''

def main():
    with tempfile.TemporaryDirectory(prefix="doom-save-read-") as directory:
        root = Path(directory)
        cpp = root / "reader.cpp"
        exe = root / "reader"
        fnv_start = SOURCE.index("uint32_t fnv1aBytes(")
        fnv_end = SOURCE.index("\n}\n", fnv_start) + 3
        cpp.write_text(PRE + TYPES + LEAVES + SOURCE[fnv_start:fnv_end] + "\n#define malloc hostMalloc\n#define free hostFree\n"
                       + BODY + "\n#undef malloc\n#undef free\n" + POST, encoding="utf-8")
        subprocess.run(["c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        "-I" + str(ROOT / "include"), "-I" + str(ROOT / "test/host_include"),
                        str(cpp), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)

if __name__ == "__main__":
    main()
