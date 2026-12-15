#ifndef DOOMRPG_ESP32_SAVE_SD_BACKEND_H
#define DOOMRPG_ESP32_SAVE_SD_BACKEND_H

#include <SD.h>
#include <string.h>
#include "esp_sd_audio_gate.h"
#include "esp_save_slot_adapter.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_storage.h"
#endif

// Include before any local diagnostic '#define SD ...'. Main boot owns the
// mount lifecycle; the audio worker is a read-only client, never a writer.
namespace EspSaveSdMount {
struct State {
    uintptr_t owner = 0;
    bool ready = false;
    bool leased = false;
};
inline State& state() { static State s; return s; }
inline uintptr_t mainTask() {
#if defined(ARDUINO_ARCH_ESP32)
    return xPortGetCoreID() == 1
        ? reinterpret_cast<uintptr_t>(xTaskGetCurrentTaskHandle()) : 0;
#else
    return 1; // single-threaded host oracle
#endif
}
inline bool begin(uint8_t cs, SPIClass& spi, uint32_t hz) {
    auto& s = state();
    const auto task = mainTask();
    if (!task || s.ready || s.leased || (s.owner && s.owner != task))
        return false;
    EspSdAudioGate::MainGuard gate;
    // Do not adopt an already mounted instance of unknown mountpoint:
    // Arduino SD.begin returns true immediately when _pdrv is allocated.
    if (SD.cardType() != CARD_NONE) return false;
    s.owner = task;
    s.ready = SD.begin(cs, spi, hz, "/sd");
    if (s.ready && SD.cardType() == CARD_NONE) {
        s.ready = false;
        SD.end();
    }
    return s.ready;
}
// Current firmware has no unmount call. Any future orderly unmount must
// stop/join the audio reader first and use this boundary, never SD.end alone.
inline bool end() {
    auto& s = state();
    if (!mainTask() || mainTask() != s.owner || s.leased || !s.ready)
        return false;
    EspSdAudioGate::MainGuard gate;
    s.ready = false;
    SD.end();
    return true;
}
class Lease {
    bool held = false;
public:
    Lease() {
        auto& s = state();
        if (mainTask() && mainTask() == s.owner && s.ready &&
            !s.leased && SD.cardType() != CARD_NONE) {
            s.leased = held = true;
        }
    }
    ~Lease() {
        if (held) state().leased = false;
    }
    Lease(const Lease&) = delete;
    Lease& operator=(const Lease&) = delete;
    bool valid() const {
        const auto& s = state();
        return held && mainTask() && mainTask() == s.owner &&
            s.leased && s.ready && SD.cardType() != CARD_NONE;
    }
};
} // namespace EspSaveSdMount

inline EspSaveNamespace EspSave_sdNamespace() {
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    return EspSaveNamespace::Diagnostic;
#else
    return EspSaveNamespace::Gameplay;
#endif
}

// Actual SD transport. Records is the SAVE-local codec/capture leaf owner.
// Its knownHistoricalEnvelope() must check magic + version + declared and
// actual length (including same-length future versions) before readRecord().
// It must use the existing guarded reader/writer, and release read scratch
// before capture. writeTemp() brackets each FAT mutation via MainGuard;
// verify() streams exact expected bytes. No extra record allocation here.
// The SAVE-local owner wires these leaves after old-file preflight.
template<class Records>
class EspSaveSdBackend {
    const EspSaveSlot slot;
    Records& records;
    EspSaveSdMount::Lease lease;
    bool captureAttempted = false;
    bool captured = false;

    bool matches(const char* path, EspSaveFile f, bool vfs = false) const {
        char expected[48];
        return path && slot.path(f, vfs, expected) && !strcmp(path, expected);
    }
    bool allowed(const char* path, bool vfs = false) const {
        return matches(path, EspSaveFile::Primary, vfs) ||
               matches(path, EspSaveFile::Backup, vfs) ||
               matches(path, EspSaveFile::Temp, vfs);
    }
public:
    EspSaveSdBackend(EspSaveSlot selected, Records& owner)
        : slot(selected), records(owner) {}
    EspSaveSdBackend(const EspSaveSdBackend&) = delete;
    EspSaveSdBackend& operator=(const EspSaveSdBackend&) = delete;

    bool mounted() const {
        return slot.valid() && slot.space == EspSave_sdNamespace() && lease.valid();
    }
    int statPath(const char* path, struct stat& st, int& error) {
        error = ENODEV;
        if (!mounted()) return -1;
        if (!allowed(path, true)) { error = EACCES; return -1; }
        EspSdAudioGate::MainGuard gate;
        if (!mounted()) return -1;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        const int rc = CydTestStorage::Guard{}.statPath(path, st, error);
#else
        errno = 0;
        const int rc = ::stat(path, &st);
        error = errno; // capture before checkpoint, logging or any other IO
#endif
        gate.checkpoint();
        if (!mounted()) { error = ENODEV; return -1; }
        return rc;
    }
    EspSaveFileState readRecord(const char* path) {
        using S = EspSaveFileState;
        if (captureAttempted || !mounted() ||
            !(matches(path, EspSaveFile::Primary) || matches(path, EspSaveFile::Backup)))
            return S::Indeterminate;
        EspSdAudioGate::MainGuard gate;
        if (!mounted() || !records.knownHistoricalEnvelope(path))
            return S::Indeterminate;
        gate.checkpoint();
        if (!mounted()) return S::Indeterminate;
        const auto result = records.readRecord(path);
        return mounted() ? result : S::Indeterminate;
    }
    bool capture(uint8_t number) {
        if (captureAttempted || !mounted() || number != slot.number) return false;
        captureAttempted = true; // even a failed capture may alias read scratch
        captured = records.capture(number) && mounted();
        return captured;
    }
    bool erase(const char* path) {
        if (!captured || !mounted() || !allowed(path)) return false;
        EspSdAudioGate::MainGuard gate;
        gate.prepareWrite();
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        const bool ok = mounted() && CydTestStorage::Guard{}.remove(path);
#else
        const bool ok = mounted() && SD.remove(path);
#endif
        gate.finishWrite("save-remove");
        gate.checkpoint();
        return ok && mounted();
    }
    bool move(const char* from, const char* to) {
        using F = EspSaveFile;
        if (!captured || !mounted() ||
            !((matches(from,F::Primary) && matches(to,F::Backup)) ||
              (matches(from,F::Temp) && matches(to,F::Primary))))
            return false;
        EspSdAudioGate::MainGuard gate;
        gate.prepareWrite();
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        const bool ok = mounted() && CydTestStorage::Guard{}.rename(from,to);
#else
        const bool ok = mounted() && SD.rename(from,to);
#endif
        gate.finishWrite("save-rename");
        gate.checkpoint();
        return ok && mounted();
    }
    bool writeTemp(const char* path) {
        return captured && mounted() && matches(path, EspSaveFile::Temp) &&
            records.writeTemp(path) && mounted();
    }
    bool verify(const char* path) {
        return captured && mounted() &&
            (matches(path, EspSaveFile::Temp) || matches(path, EspSaveFile::Primary)) &&
            records.verify(path) && mounted();
    }
};

#endif
