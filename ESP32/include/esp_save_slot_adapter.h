#ifndef DOOMRPG_ESP32_SAVE_SLOT_ADAPTER_H
#define DOOMRPG_ESP32_SAVE_SLOT_ADAPTER_H

#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/stat.h>
#include "esp_save_publication.h"

// P0e-b3a candidate: a caller must hold the main-loop exclusive slot lease
// across preflight, capture and publication. Backend owns the real SD gate,
// mount evidence and exact read/write leaves. No persistent owner or new ABI.
enum class EspSaveNamespace : uint8_t { Gameplay, Diagnostic };
enum class EspSavePresence : uint8_t { Missing, Regular, Unknown };
struct EspSaveMetadata {
    EspSavePresence presence;
    uint32_t bytes;
};
struct EspSaveSlot {
    EspSaveNamespace space;
    uint8_t number;
    bool valid() const {
        return number >= 1 && number <= 10 &&
               (space == EspSaveNamespace::Gameplay ||
                space == EspSaveNamespace::Diagnostic);
    }
    // Generated paths only; no arbitrary caller-controlled filename.
    bool path(EspSaveFile f, bool vfs, char (&out)[48]) const {
        out[0] = 0;
        if (!valid()) return false;
        const char* suffix = nullptr;
        switch (f) {
        case EspSaveFile::Primary: suffix = ""; break;
        case EspSaveFile::Backup: suffix = ".bak"; break;
        case EspSaveFile::Temp: suffix = ".tmp"; break;
        default: return false;
        }
        const int n = snprintf(out, sizeof(out), "%s/%s-slot%02u.sav%s",
                               vfs ? "/sd" : "",
                               space == EspSaveNamespace::Diagnostic
                                   ? "CYDTEST" : "DoomRPG-ESP32",
                               unsigned(number), suffix);
        return n > 0 && size_t(n) < sizeof(out);
    }
};

// Backend::mounted() must attest the actual /sd mount lifecycle, not
// SD.exists or stat("/") alone. Backend::statPath returns result and captured
// errno together, under its SD gate. No fallback to a different namespace.
template<class Backend>
EspSaveMetadata EspSave_metadata(Backend& io, EspSaveSlot slot, EspSaveFile f) {
    char path[48];
    if (!slot.path(f, true, path) || !io.mounted())
        return {EspSavePresence::Unknown, 0};
    struct stat st{};
    int error = 0;
    const int rc = io.statPath(path, st, error);
    if (!io.mounted()) return {EspSavePresence::Unknown, 0};
    if (rc != 0)
        return {error == ENOENT ? EspSavePresence::Missing :
                                 EspSavePresence::Unknown, 0};
    if (!S_ISREG(st.st_mode) || st.st_size < 0 ||
        uint64_t(st.st_size) > UINT32_MAX)
        return {EspSavePresence::Unknown, 0};
    return {EspSavePresence::Regular, uint32_t(st.st_size)};
}

// A preflight result is stack-scoped and bound to this immutable slot.
// No readRecord() can occur after capture; the reader may alias the write
// prefix. Backend lifetime covers the entire synchronous call.
template<class Backend>
class EspSaveSlotAdapter {
    Backend& io;
    const EspSaveSlot slot;
    EspSaveFileState primary = EspSaveFileState::Indeterminate;
    EspSaveFileState backup = EspSaveFileState::Indeterminate;
    bool captured = false;

    EspSaveMetadata meta(EspSaveFile f) { return EspSave_metadata(io, slot, f); }
    EspSaveFileState preflight(EspSaveFile f) {
        using P = EspSavePresence;
        using S = EspSaveFileState;
        const auto before = meta(f);
        if (before.presence == P::Missing) return S::Absent;
        if (before.presence != P::Regular) return S::Indeterminate;
        char path[48];
        if (!slot.path(f, false, path)) return S::Indeterminate;
        const auto state = io.readRecord(path);
        const auto after = meta(f);
        if (after.presence != P::Regular || after.bytes != before.bytes ||
            (state != S::Valid && state != S::Invalid))
            return S::Indeterminate;
        return state;
    }
public:
    EspSaveSlotAdapter(Backend& backend, EspSaveSlot selected)
        : io(backend), slot(selected) {}
    EspSaveSlotAdapter(const EspSaveSlotAdapter&) = delete;
    EspSaveSlotAdapter& operator=(const EspSaveSlotAdapter&) = delete;

    EspSavePublishResult run() {
        using S = EspSaveFileState;
        using R = EspSavePublishResult;
        if (captured || !slot.valid() || !io.mounted())
            return R::RefusedPreserved;
        primary = preflight(EspSaveFile::Primary);
        backup = preflight(EspSaveFile::Backup);
        if (primary == S::Indeterminate || backup == S::Indeterminate ||
            !io.capture(slot.number))
            return R::RefusedPreserved;
        captured = true;
        return EspSave_publish(*this);
    }
    EspSaveFileState classify(EspSaveFile f) {
        if (!captured || !io.mounted()) return EspSaveFileState::Indeterminate;
        if (f == EspSaveFile::Primary) return primary;
        if (f == EspSaveFile::Backup) return backup;
        return EspSaveFileState::Indeterminate;
    }
    bool erase(EspSaveFile f) {
        using P = EspSavePresence;
        if (!captured) return false;
        const auto before = meta(f);
        if (before.presence == P::Missing) return true;
        char path[48];
        if (before.presence != P::Regular || !slot.path(f, false, path))
            return false;
        const bool ok = io.erase(path); // backend brackets FAT mutation
        const auto after = meta(f);
        return ok && after.presence == P::Missing;
    }
    bool move(EspSaveFile from, EspSaveFile to) {
        using P = EspSavePresence;
        if (!captured || from == to) return false;
        const auto source = meta(from);
        if (source.presence != P::Regular || meta(to).presence != P::Missing)
            return false;
        char a[48], b[48];
        if (!slot.path(from, false, a) || !slot.path(to, false, b)) return false;
        const bool ok = io.move(a,b);
        const auto srcAfter = meta(from);
        const auto dstAfter = meta(to);
        return ok && srcAfter.presence == P::Missing &&
               dstAfter.presence == P::Regular && dstAfter.bytes == source.bytes;
    }
    bool writeTemp() {
        char path[48];
        return captured && meta(EspSaveFile::Temp).presence == EspSavePresence::Missing &&
               slot.path(EspSaveFile::Temp, false, path) && io.writeTemp(path);
    }
    bool verify(EspSaveFile f) {
        char path[48];
        return captured && meta(f).presence == EspSavePresence::Regular &&
               slot.path(f, false, path) && io.verify(path);
    }
};

#endif
