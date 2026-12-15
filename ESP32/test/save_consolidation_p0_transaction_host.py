#!/usr/bin/env python3
"""P0d baseline: execute actual V12 transport bodies against controlled SD leaves.

Historical section sizes, opaque bytes, no gameplay/CRC/real FAT/audio proof.
Known loss witnesses are expected to reproduce on the unchanged P0 firmware;
replace these expectations with preservation assertions when the writer is fixed.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")


def extract(first, following):
    start = SOURCE.index("bool " + first + "(")
    end = SOURCE.index("bool " + following + "(", start + 1)
    return SOURCE[start:end]


PRE = r'''
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using Bytes = std::vector<uint8_t>;
static std::map<std::string, Bytes> disk;
static std::map<std::string, unsigned> fail;
static const char* kSavePath = "primary";
static const char* kBackupPath = "backup";
static const char* kTempPath = "temp";
static const char* kLegacySavePath = "legacy";
static const char* kLegacyBackupPath = "legacy-backup";
static const char* activeReadPath = nullptr;
static unsigned activeSlot = 2;
static constexpr int FILE_WRITE = 1, FILE_READ = 2;
static constexpr size_t kRecordBytesV11 = 5604;
static bool fault(const std::string& op) {
    auto it = fail.find(op);
    if (it == fail.end() || it->second == 0) return false;
    --it->second;
    return true;
}
struct File {
    std::string path;
    size_t cursor = 0;
    bool valid = false;
    explicit operator bool() const { return valid; }
    size_t size() const { return disk.at(path).size(); }
    size_t write(const uint8_t* src, size_t n) {
        if (fault("write:" + path)) n /= 2;
        auto& dst = disk.at(path);
        dst.insert(dst.end(), src, src + n);
        return n;
    }
    size_t read(uint8_t* dst, size_t n) {
        auto& src = disk.at(path);
        n = std::min(n, src.size() - cursor);
        if (fault("read:" + path)) n /= 2;
        std::memcpy(dst, src.data() + cursor, n);
        cursor += n;
        return n;
    }
    void flush() {}
    void close() { valid = false; }
};
struct SDStub {
    bool exists(const char* p) { return p && disk.count(p); }
    bool remove(const char* p) {
        if (fault(std::string("remove:") + p)) return false;
        return disk.erase(p) == 1;
    }
    bool rename(const char* a, const char* b) {
        if (fault(std::string("rename:") + a + ":" + b) ||
            !exists(a) || exists(b)) return false;
        disk[b] = disk.at(a);
        disk.erase(a);
        return true;
    }
    File open(const char* p, int mode) {
        if (fault(std::string(mode == FILE_WRITE ? "open-write:" : "open-read:") + p))
            return {};
        if (mode == FILE_WRITE) disk[p]; // Arduino append semantics
        if (!exists(p)) return {};
        return {p, 0, true};
    }
};
static SDStub SD;
namespace EspSdAudioGate {
struct MainGuard {
    bool writing = false;
    ~MainGuard() { assert(!writing); }
    void prepareWrite() { assert(!writing); writing = true; }
    void finishWrite(const char*) { assert(writing); writing = false; }
    void checkpoint() { assert(!writing); }
};
}
struct NativeSaveRecordV5 { uint8_t bytes[1356]; };
struct EspNativeGameplayCrateTransformSnapshot { uint8_t bytes[176]; };
struct EspMapAutomapSnapshot { uint8_t bytes[404]; };
struct NativeSaveRecordV9Tail { uint8_t bytes[3508]; };
struct EspPlayerLevelProgress { uint8_t bytes[16]; };
struct EspNativeGameplayMonsterDropSnapshot { uint8_t bytes[144]; };
static NativeSaveRecordV5 prefix;
static EspNativeGameplayCrateTransformSnapshot crates;
static EspMapAutomapSnapshot automap;
static NativeSaveRecordV9Tail tail;
static EspPlayerLevelProgress progress;
static EspNativeGameplayMonsterDropSnapshot drops;
static const Bytes oldRecord(kRecordBytesV11, 0x11);
static const Bytes newRecord(kRecordBytesV11, 0x22);
struct LoadedSaveRecord { uint8_t marker = 0; };
// Deliberately controlled validity leaf: not real record CRC or semantics.
static bool readRecordPath(const char* path, LoadedSaveRecord* out) {
    if (!path || !SD.exists(path)) return false;
    const auto& data = disk.at(path);
    if (data != oldRecord && data != newRecord) return false;
    out->marker = data.front();
    return true;
}
'''

POST = r'''
static void reset() {
    disk.clear(); fail.clear(); activeReadPath = nullptr; activeSlot = 2;
}
static bool commit() {
    return commitRecordAtomicCurrent(prefix, crates, automap, tail, progress, drops);
}
static uint8_t readBest(const char* expected = nullptr, bool expectedBackup = false) {
    LoadedSaveRecord record{};
    bool recovered = false;
    if (!readBestRecord(&record, &recovered)) return 0;
    assert(expected && std::strcmp(expected, activeReadPath) == 0);
    assert(recovered == expectedBackup);
    return record.marker;
}
int main() {
    std::memset(&prefix, 0x22, sizeof(prefix));
    std::memset(&crates, 0x22, sizeof(crates));
    std::memset(&automap, 0x22, sizeof(automap));
    std::memset(&tail, 0x22, sizeof(tail));
    std::memset(&progress, 0x22, sizeof(progress));
    std::memset(&drops, 0x22, sizeof(drops));
    reset();
    disk[kSavePath] = oldRecord;
    assert(commit() && readBest(kSavePath) == 0x22);
    assert(!SD.exists(kBackupPath) && !SD.exists(kTempPath));
    reset();
    assert(commit() && readBest(kSavePath) == 0x22);

    // Every ordinary single fault below preserves an initially valid primary.
    const char* failures[] = {"open-write:temp", "write:temp",
        "open-read:temp", "read:temp", "rename:primary:backup",
        "rename:temp:primary", "open-read:primary", "read:primary"};
    for (auto op : failures) {
        reset(); disk[kSavePath] = oldRecord; fail[op] = 1;
        assert(!commit() && fail[op] == 0);
        assert(readBest(kSavePath) == 0x11);
    }
    reset(); disk[kSavePath] = oldRecord;
    fail["rename:temp:primary"] = 1; fail["rename:backup:primary"] = 1;
    assert(!commit() && fail["rename:backup:primary"] == 0);
    assert(readBest(kBackupPath, true) == 0x11);

    // Actual baseline defect: backup is the only readable record.
    for (bool corruptPrimary : {false, true}) {
        for (auto op : {"open-write:temp", "write:temp", "read:temp"}) {
            reset(); disk[kBackupPath] = oldRecord;
            if (corruptPrimary) disk[kSavePath] = {0xff};
            assert(readBest(kBackupPath, true) == 0x11);
            fail[op] = 1;
            assert(!commit() && fail[op] == 0);
            assert(!SD.exists(kBackupPath) && readBest() == 0);
        }
    }

    // Stale temp is never automatically published or selected by LOAD.
    reset(); disk[kTempPath] = newRecord;
    assert(readBest() == 0);
    reset(); disk[kSavePath] = {0xff}; disk[kBackupPath] = oldRecord;
    disk[kLegacySavePath] = newRecord; activeSlot = 1;
    assert(readBest(kBackupPath, true) == 0x11);
    disk.erase(kBackupPath);
    assert(readBest(kLegacySavePath) == 0x22);
    disk.erase(kLegacySavePath); disk[kLegacyBackupPath] = oldRecord;
    assert(readBest(kLegacyBackupPath, true) == 0x11);
    activeSlot = 2; assert(readBest() == 0);

    // Failed stale-temp unlink must not accidentally validate an appended file.
    reset(); disk[kSavePath] = oldRecord; disk[kTempPath] = newRecord;
    fail["remove:temp"] = 1;
    assert(!commit() && readBest(kSavePath) == 0x11);
    std::puts("PASS P0d transport baseline: 2 success, 8 single faults, "
              "1 rollback-rename fault, 6 known last-good losses, "
              "legacy/slot/temp isolation and append rejection");
}
'''


def main():
    bodies = extract("readBestRecord", "writeExactV8") + extract(
        "writeExactCurrent", "readCrateSection")
    with tempfile.TemporaryDirectory(prefix="doom-save-p0d-") as directory:
        root = Path(directory)
        cpp = root / "transaction.cpp"
        exe = root / "transaction"
        cpp.write_text(PRE + bodies + POST, encoding="utf-8")
        subprocess.run(["c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        str(cpp), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)


if __name__ == "__main__":
    main()
