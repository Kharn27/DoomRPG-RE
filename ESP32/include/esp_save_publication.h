#ifndef DOOMRPG_ESP32_SAVE_PUBLICATION_H
#define DOOMRPG_ESP32_SAVE_PUBLICATION_H

#include <stdint.h>

// P0e candidate: no production caller until classification, workspace and
// SD/audio adapter contracts are qualified. No on-disk ABI or owner here.
enum class EspSaveFile : uint8_t { Primary, Backup, Temp };
enum class EspSaveFileState : uint8_t { Absent, Valid, Invalid, Indeterminate };
enum class EspSavePublishResult : uint8_t {
    RefusedPreserved, RecoveryRequired, Committed, CommittedCleanupPending
};

// IO contract (synchronous exclusive slot lease):
// classify: fully validate historical record; any ambiguous IO is Indeterminate.
// erase: true only if absence is established, including an already absent path.
// move: no overwrite; true only if source absent and destination present.
// writeTemp: write the captured record to the previously cleared temp path.
// verify: exact expected bytes (not a header-only or CRC-only check).
// A false mutator result can mean that the operation nevertheless took effect.
// The reader ignores Temp and prefers Primary, then Backup.
// No assumption of FAT power-loss atomicity, nor concurrent writers.
template<class IO>
EspSavePublishResult EspSave_publish(IO& io) {
    using File = EspSaveFile;
    using State = EspSaveFileState;
    using Result = EspSavePublishResult;
    const State primary = io.classify(File::Primary);
    const State backup = io.classify(File::Backup);
    if (primary == State::Indeterminate || backup == State::Indeterminate)
        return Result::RefusedPreserved;

    if (!io.erase(File::Temp) || !io.writeTemp() || !io.verify(File::Temp))
        return Result::RefusedPreserved;

    if (primary == State::Valid) {
        // Old primary remains the last good record while clearing backup.
        if (backup != State::Absent && !io.erase(File::Backup))
            return Result::RefusedPreserved;
        if (!io.move(File::Primary, File::Backup))
            return Result::RecoveryRequired;
    } else if (primary == State::Invalid) {
        // A verified backup, if any, must survive; never rename bad primary
        // over it. No deletion of a merely unreadable primary.
        if (!io.erase(File::Primary))
            return Result::RefusedPreserved;
    }

    // Backup is now the recovery source (if there was a valid old record).
    // No compensating rename or primary deletion on an ambiguous failure.
    if (!io.move(File::Temp, File::Primary) || !io.verify(File::Primary))
        return Result::RecoveryRequired;

    // New primary is exact. Cleanup failure cannot undo that commit.
    if (!io.erase(File::Backup))
        return Result::CommittedCleanupPending;
    return Result::Committed;
}

#endif
