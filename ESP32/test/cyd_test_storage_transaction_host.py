#!/usr/bin/env python3
"""P7h5d: exact historical source inversion and actual diagnostic lease leaves.
The host injects counted path/SD faults, not real filesystem or hardware results.
"""
from pathlib import Path
import hashlib
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
source=(root/"ESP32/src/esp_native_gameplay_save.cpp").read_text()
MIGRATIONS=[
  [
    "    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0; // Preexisting files not owned and never removed.\n        return 0;\n    }\n",
    "    if(!cydTestMissionAcquire(clean))return 0; // Preexisting files not owned and never removed.\n",
    1
  ],
  [
    "    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0;\n        return 0;\n    }\n",
    "    if(!cydTestMissionAcquire(clean))return 0;\n",
    2
  ],
  [
    "    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    const bool removed=!SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);",
    "    const bool removed=cydTestMissionRemove();",
    1
  ],
  [
    "    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    *clean=!SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);",
    "    *clean=cydTestMissionRemove();",
    2
  ],
  [
    "namespace {\nbool missionWriteVersionFixture(uint16_t version, bool corruptCrc) {",
    "namespace {\n// Shared diagnostic slot-10 lease: admission never deletes preexisting data.\n// Callers retain their historical selector preconditions and rollback order.\n__attribute__((noinline,noclone))\nbool cydTestMissionAcquire(int* clean) {\n    selectSaveSlot(10U);\n    const bool paths=CydTestStorage::allows(kSavePath)&&CydTestStorage::allows(kTempPath)&&\n        CydTestStorage::allows(kBackupPath)&&!kLegacySavePath&&!kLegacyBackupPath;\n    if(!paths||SD.exists(kSavePath)||SD.exists(kTempPath)||SD.exists(kBackupPath)){\n        selectSaveSlot(1U);\n        activeReadPath=kSavePath;\n        *clean=paths?1:0;\n        return 0;\n    }\n    return true;\n}\n// Only after successful acquisition of all three absent diagnostic paths.\n// Caller reasserts slot 10 after replacement-session reset when required.\n__attribute__((noinline,noclone))\nbool cydTestMissionRemove() {\n    if(SD.exists(kTempPath))(void)SD.remove(kTempPath);\n    if(SD.exists(kSavePath))(void)SD.remove(kSavePath);\n    if(SD.exists(kBackupPath))(void)SD.remove(kBackupPath);\n    return !SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);\n}\nbool missionWriteVersionFixture(uint16_t version, bool corruptCrc) {",
    1
  ]
]
SOURCE_BLOB="53cf51951911aa17490673e5c62f40739090236d"
# Exact P0f-b SAVE source with only the P7h5d refactor inverted.
# Preflight/result changes are intentional; diagnostic lease behavior is not.
SAVE_CONSOLIDATION_BLOB="c2a6e2cf544ad4f9beb5fff25ae053b25f1bdc49"

# P0f-c intentional LOAD-only edits; invert exactly before the P7h5d
# historical diagnostic migrations. All pre-existing whole-file hashes stay.
P0FC_MIGRATIONS = [
  [
    "    EspPlayerLevelProgress levelProgress;\n};",
    "    EspPlayerLevelProgress levelProgress;\n    // Raw byte identities from the initial CRC-validated read, not owner FNVs.\n    // V8 state and V9+ spatial tail are mutually exclusive.\n    uint32_t crateRawFNV;\n    uint32_t automapRawFNV;\n    uint32_t monsterRawFNV;\n    uint32_t dropsRawFNV;\n};"
  ],
  [
    "EspSaveFileState readRecordPathState(const char* path, LoadedSaveRecord* outRecord) {",
    "// Bind the exact bytes about to be consumed to the validated candidate.\n// Compare the original 16-byte envelope on the same handle, then check the\n// raw section before any owner receives it. FNV is not cryptographic identity.\nbool readBoundSection(File& file, const NativeSaveCore& core, size_t offset,\n                      void* out, size_t bytes, uint32_t expectedFNV) {\n    uint8_t header[offsetof(NativeSaveCore, sourceBytes)];\n    static_assert(sizeof(header) == 16U, \"save envelope identity\");\n    return file && (size_t)file.size() == core.recordBytes &&\n           file.read(header, sizeof(header)) == sizeof(header) &&\n           memcmp(header, &core, sizeof(header)) == 0 &&\n           file.seek(offset) &&\n           file.read(static_cast<uint8_t*>(out), bytes) == bytes &&\n           fnv1aBytes(static_cast<const uint8_t*>(out), bytes) == expectedFNV;\n}\n\nEspSaveFileState readRecordPathState(const char* path, LoadedSaveRecord* outRecord) {"
  ],
  [
    "        outRecord->fileBytes = (uint16_t)kRecordBytesV6;",
    "        outRecord->crateRawFNV = fnv1aBytes(\n            reinterpret_cast<const uint8_t*>(&crateTransforms), sizeof(crateTransforms));\n        outRecord->fileBytes = (uint16_t)kRecordBytesV6;"
  ],
  [
    "        outRecord->fileBytes = (uint16_t)kRecordBytesV7;",
    "        outRecord->crateRawFNV = fnv1aBytes(\n            reinterpret_cast<const uint8_t*>(&crateTransforms), sizeof(crateTransforms));\n        outRecord->automapRawFNV = fnv1aBytes(\n            reinterpret_cast<const uint8_t*>(&automap), sizeof(automap));\n        outRecord->fileBytes = (uint16_t)kRecordBytesV7;"
  ],
  [
    "        free(monsters);\n        if (!valid) {",
    "        if (valid) {\n            outRecord->crateRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(&crateTransforms), sizeof(crateTransforms));\n            outRecord->automapRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(&automap), sizeof(automap));\n            outRecord->monsterRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(monsters), sizeof(*monsters));\n        }\n        free(monsters);\n        if (!valid) {"
  ],
  [
    "        free(tail);\n        if (!valid) {",
    "        if (valid) {\n            outRecord->crateRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(&crateTransforms), sizeof(crateTransforms));\n            outRecord->automapRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(&automap), sizeof(automap));\n            outRecord->monsterRawFNV = fnv1aBytes(\n                reinterpret_cast<const uint8_t*>(tail), sizeof(*tail));\n            if (fileBytes == kRecordBytesV11)\n                outRecord->dropsRawFNV = fnv1aBytes(\n                    reinterpret_cast<const uint8_t*>(&monsterDrops), sizeof(monsterDrops));\n        }\n        free(tail);\n        if (!valid) {"
  ],
  [
    "bool readCrateSection(\n    const char* path,\n    const NativeSaveCore& core,\n    EspNativeGameplayCrateTransformSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    size_t got;\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV6 && core.version != kVersionV7 &&\n         core.version != kVersionV8 && core.version != kVersionV9 &&\n         core.version != kVersionV10 && !versionHasDrops(core.version))) {\n        return false;\n    }\n    const size_t expectedBytes =\n        versionHasDrops(core.version) ? kRecordBytesV11 : core.version == kVersionV10\n            ? kRecordBytesV10 : core.version == kVersionV9\n            ? kRecordBytesV9\n            : (core.version == kVersionV8\n                   ? kRecordBytesV8\n                   : (core.version == kVersionV7\n                          ? kRecordBytesV7\n                          : kRecordBytesV6));\n    file = SD.open(path, FILE_READ);\n    if (!file || (size_t)file.size() != expectedBytes ||\n        !file.seek(sizeof(NativeSaveRecordV5))) {\n        if (file) file.close();\n        return false;\n    }\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    got = file.read(reinterpret_cast<uint8_t*>(outSnapshot),\n                    sizeof(*outSnapshot));\n    file.close();\n    return got == sizeof(*outSnapshot) &&",
    "bool readCrateSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    EspNativeGameplayCrateTransformSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV6 && core.version != kVersionV7 &&\n         core.version != kVersionV8 && core.version != kVersionV9 &&\n         core.version != kVersionV10 && !versionHasDrops(core.version))) {\n        return false;\n    }\n    const size_t expectedBytes =\n        versionHasDrops(core.version) ? kRecordBytesV11 : core.version == kVersionV10\n            ? kRecordBytesV10 : core.version == kVersionV9\n            ? kRecordBytesV9\n            : (core.version == kVersionV8\n                   ? kRecordBytesV8\n                   : (core.version == kVersionV7\n                          ? kRecordBytesV7\n                          : kRecordBytesV6));\n    if (core.recordBytes != expectedBytes) return false;\n    file = SD.open(path, FILE_READ);\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    const bool sectionRead = readBoundSection(\n        file, core, sizeof(NativeSaveRecordV5), outSnapshot, sizeof(*outSnapshot), expectedRawFNV);\n    if (file) file.close();\n    return sectionRead &&"
  ],
  [
    "bool readAutomapSection(\n    const char* path,\n    const NativeSaveCore& core,\n    EspMapAutomapSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    size_t got;\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV7 && core.version != kVersionV8 &&\n         core.version != kVersionV9 && core.version != kVersionV10 &&\n         !versionHasDrops(core.version))) {\n        return false;\n    }\n    const size_t expectedBytes =\n        versionHasDrops(core.version) ? kRecordBytesV11 : core.version == kVersionV10\n            ? kRecordBytesV10 : core.version == kVersionV9\n            ? kRecordBytesV9\n            : (core.version == kVersionV8 ? kRecordBytesV8 : kRecordBytesV7);\n    file = SD.open(path, FILE_READ);\n    if (!file || (size_t)file.size() != expectedBytes ||\n        !file.seek(kRecordBytesV6)) {\n        if (file) file.close();\n        return false;\n    }\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    got = file.read(reinterpret_cast<uint8_t*>(outSnapshot),\n                    sizeof(*outSnapshot));\n    file.close();\n    return got == sizeof(*outSnapshot) &&",
    "bool readAutomapSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    EspMapAutomapSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV7 && core.version != kVersionV8 &&\n         core.version != kVersionV9 && core.version != kVersionV10 &&\n         !versionHasDrops(core.version))) {\n        return false;\n    }\n    const size_t expectedBytes =\n        versionHasDrops(core.version) ? kRecordBytesV11 : core.version == kVersionV10\n            ? kRecordBytesV10 : core.version == kVersionV9\n            ? kRecordBytesV9\n            : (core.version == kVersionV8 ? kRecordBytesV8 : kRecordBytesV7);\n    if (core.recordBytes != expectedBytes) return false;\n    file = SD.open(path, FILE_READ);\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    const bool sectionRead = readBoundSection(\n        file, core, kRecordBytesV6, outSnapshot, sizeof(*outSnapshot), expectedRawFNV);\n    if (file) file.close();\n    return sectionRead &&"
  ],
  [
    "bool readMonsterDropSection(\n    const char* path,\n    const NativeSaveCore& core,\n    EspNativeGameplayMonsterDropSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    size_t got;\n\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        !versionHasDrops(core.version) ||\n        core.recordBytes != (uint16_t)kRecordBytesV11) {\n        return false;\n    }\n    file = SD.open(path, FILE_READ);\n    if (!file || (size_t)file.size() != kRecordBytesV11 ||\n        !file.seek(kRecordBytesV10)) {\n        if (file) file.close();\n        return false;\n    }\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    got = file.read(reinterpret_cast<uint8_t*>(outSnapshot),\n                    sizeof(*outSnapshot));\n    file.close();\n    return got == sizeof(*outSnapshot) &&",
    "bool readMonsterDropSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    EspNativeGameplayMonsterDropSnapshot* outSnapshot) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n\n    if (path == nullptr || outSnapshot == nullptr || !SD.exists(path) ||\n        !versionHasDrops(core.version) ||\n        core.recordBytes != (uint16_t)kRecordBytesV11) {\n        return false;\n    }\n    if (core.recordBytes != kRecordBytesV11) return false;\n    file = SD.open(path, FILE_READ);\n    memset(outSnapshot, 0, sizeof(*outSnapshot));\n    const bool sectionRead = readBoundSection(\n        file, core, kRecordBytesV10, outSnapshot, sizeof(*outSnapshot), expectedRawFNV);\n    if (file) file.close();\n    return sectionRead &&"
  ],
  [
    "bool restoreCrateSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint16_t* outCount,\n    uint32_t* outFNV) {\n    EspNativeGameplayCrateTransformSnapshot snapshot;\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readCrateSection(path, core, &snapshot) ||",
    "bool restoreCrateSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    uint16_t* outCount,\n    uint32_t* outFNV) {\n    EspNativeGameplayCrateTransformSnapshot snapshot;\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readCrateSection(path, core, expectedRawFNV, &snapshot) ||"
  ],
  [
    "bool restoreAutomapSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint16_t* outLineCount,\n    uint16_t* outSpriteCount,\n    uint16_t* outVisitedCount,\n    uint32_t* outFNV) {\n    EspMapAutomapSnapshot snapshot;\n    const EspMapAutomapStateView* view;\n    uint32_t expectedFNV;\n    uint32_t i;\n    uint16_t visitedCount = 0U;\n\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readAutomapSection(path, core, &snapshot)) return false;",
    "bool restoreAutomapSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    uint16_t* outLineCount,\n    uint16_t* outSpriteCount,\n    uint16_t* outVisitedCount,\n    uint32_t* outFNV) {\n    EspMapAutomapSnapshot snapshot;\n    const EspMapAutomapStateView* view;\n    uint32_t expectedFNV;\n    uint32_t i;\n    uint16_t visitedCount = 0U;\n\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readAutomapSection(path, core, expectedRawFNV, &snapshot)) return false;"
  ],
  [
    "bool restoreMonsterDropSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint8_t* outVisible,\n    uint32_t* outStateFNV,\n    uint32_t* outSpawnSerial,\n    uint8_t* outNextSlot) {\n    EspNativeGameplayMonsterDropSnapshot snapshot;\n    const EspNativeGameplayMonsterDropView* view;\n\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readMonsterDropSection(path, core, &snapshot) ||",
    "bool restoreMonsterDropSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    uint8_t* outVisible,\n    uint32_t* outStateFNV,\n    uint32_t* outSpawnSerial,\n    uint8_t* outNextSlot) {\n    EspNativeGameplayMonsterDropSnapshot snapshot;\n    const EspNativeGameplayMonsterDropView* view;\n\n    memset(&snapshot, 0, sizeof(snapshot));\n    if (!readMonsterDropSection(path, core, expectedRawFNV, &snapshot) ||"
  ],
  [
    "bool stageV8MonsterSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint16_t* outCount,\n    uint32_t* outFNV) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    size_t got;\n    EspNativeGameplayMonsterStateSnapshot* snapshot;\n\n    if (path == nullptr || !SD.exists(path) ||\n        core.version != kVersionV8) {\n        return false;\n    }\n    snapshot = (EspNativeGameplayMonsterStateSnapshot*)malloc(\n        sizeof(*snapshot));\n    if (snapshot == nullptr) return false;\n    memset(snapshot, 0, sizeof(*snapshot));\n\n    file = SD.open(path, FILE_READ);\n    if (!file || (size_t)file.size() != kRecordBytesV8 ||\n        !file.seek(kRecordBytesV7)) {\n        if (file) file.close();\n        free(snapshot);\n        return false;\n    }\n    got = file.read(reinterpret_cast<uint8_t*>(snapshot), sizeof(*snapshot));\n    file.close();\n\n    const bool ok =\n        got == sizeof(*snapshot) &&",
    "bool stageV8MonsterSection(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    uint16_t* outCount,\n    uint32_t* outFNV) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    EspNativeGameplayMonsterStateSnapshot* snapshot;\n\n    if (path == nullptr || !SD.exists(path) ||\n        core.version != kVersionV8 || core.recordBytes != kRecordBytesV8) {\n        return false;\n    }\n    snapshot = (EspNativeGameplayMonsterStateSnapshot*)malloc(\n        sizeof(*snapshot));\n    if (snapshot == nullptr) return false;\n    memset(snapshot, 0, sizeof(*snapshot));\n\n    file = SD.open(path, FILE_READ);\n    const bool sectionRead = readBoundSection(\n        file, core, kRecordBytesV7, snapshot, sizeof(*snapshot), expectedRawFNV);\n    if (file) file.close();\n\n    const bool ok =\n        sectionRead &&"
  ],
  [
    "bool restoreV9MonsterSpatialSections(\n    const char* path,\n    const NativeSaveCore& core,\n    uint16_t* outCount,\n    uint32_t* outMonsterFNV,\n    uint32_t* outTopologyFNV,\n    uint32_t* outPositionFNV,\n    uint32_t* outActivationFNV) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    size_t got;\n    NativeSaveRecordV9Tail* tail;\n    bool ok = false;\n    uint8_t legacyEnemyOnly = 0U;\n    uint8_t humanScope = 0U;\n    uint16_t replayShow = 0U;\n    uint16_t replayAlreadyLinked = 0U;\n    uint16_t replayHide = 0U;\n\n    if (path == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV9 && core.version != kVersionV10 &&\n         !versionHasDrops(core.version))) {\n        return false;\n    }\n\n    tail = (NativeSaveRecordV9Tail*)malloc(sizeof(*tail));\n    if (tail == nullptr) {\n        printf(\"[NATIVESAVE] V9-SPATIAL-FAILED stage=workspace bytes=%u failClosed=yes\\n\",\n               (unsigned int)sizeof(*tail));\n        return false;\n    }\n    memset(tail, 0, sizeof(*tail));\n\n    file = SD.open(path, FILE_READ);\n    if (!file || (size_t)file.size() != core.recordBytes ||\n        !file.seek(kRecordBytesV7)) {\n        if (file) file.close();\n        free(tail);\n        return false;\n    }\n    got = file.read(reinterpret_cast<uint8_t*>(tail), sizeof(*tail));\n    file.close();\n\n    if (got == sizeof(*tail) &&\n        monsterSpatialShapeValid(*tail, core)) {",
    "bool restoreV9MonsterSpatialSections(\n    const char* path,\n    const NativeSaveCore& core,\n    uint32_t expectedRawFNV,\n    uint16_t* outCount,\n    uint32_t* outMonsterFNV,\n    uint32_t* outTopologyFNV,\n    uint32_t* outPositionFNV,\n    uint32_t* outActivationFNV) {\n    EspSdAudioGate::MainGuard sdTransaction;\n    File file;\n    NativeSaveRecordV9Tail* tail;\n    bool ok = false;\n    uint8_t legacyEnemyOnly = 0U;\n    uint8_t humanScope = 0U;\n    uint16_t replayShow = 0U;\n    uint16_t replayAlreadyLinked = 0U;\n    uint16_t replayHide = 0U;\n\n    if (path == nullptr || !SD.exists(path) ||\n        (core.version != kVersionV9 && core.version != kVersionV10 &&\n         !versionHasDrops(core.version))) {\n        return false;\n    }\n\n    tail = (NativeSaveRecordV9Tail*)malloc(sizeof(*tail));\n    if (tail == nullptr) {\n        printf(\"[NATIVESAVE] V9-SPATIAL-FAILED stage=workspace bytes=%u failClosed=yes\\n\",\n               (unsigned int)sizeof(*tail));\n        return false;\n    }\n    memset(tail, 0, sizeof(*tail));\n\n    file = SD.open(path, FILE_READ);\n    const bool sectionRead = readBoundSection(\n        file, core, kRecordBytesV7, tail, sizeof(*tail), expectedRawFNV);\n    if (file) file.close();\n    if (!sectionRead) {\n        free(tail);\n        return false;\n    }\n\n    if (monsterSpatialShapeValid(*tail, core)) {"
  ],
  [
    "EspNativeSaveLoadResult loadNow(void) {",
    "enum class LoadPathRole : uint8_t { Primary, Backup, LegacyPrimary, LegacyBackup };\nstruct LoadCandidatePath {\n    char path[sizeof(kBackupPath)];\n    uint8_t slot;\n    LoadPathRole role;\n};\n\n// readBestRecord and this capture run synchronously on the loop task.\n// No later selector change may redirect a section read to a different slot.\nLoadCandidatePath freezeSelectedLoadPath() {\n    LoadCandidatePath selected{};\n    const char* path = activeReadPath;\n    if (!path || activeSlot < 1U || activeSlot > 10U) return selected;\n    if (path == kSavePath) selected.role = LoadPathRole::Primary;\n    else if (path == kBackupPath) selected.role = LoadPathRole::Backup;\n    else if (activeSlot == 1U && path == kLegacySavePath)\n        selected.role = LoadPathRole::LegacyPrimary;\n    else if (activeSlot == 1U && path == kLegacyBackupPath)\n        selected.role = LoadPathRole::LegacyBackup;\n    else return selected;\n    const size_t length = strlen(path);\n    if (length >= sizeof(selected.path)) return selected;\n    memcpy(selected.path, path, length + 1U);\n    selected.slot = activeSlot;\n    return selected;\n}\n\nEspNativeSaveLoadResult loadNow(void) {"
  ],
  [
    "    uint8_t monsterDropNext = 0U;\n    const char* selectedPath = nullptr;\n",
    "    uint8_t monsterDropNext = 0U;\n"
  ],
  [
    "    selectedPath = activeReadPath;",
    "    const LoadCandidatePath selectedPath = freezeSelectedLoadPath();\n    if (selectedPath.slot == 0U) return ESP_NATIVE_SAVE_LOAD_REJECTED;\n    printf(\"[NATIVESAVE] LOAD-CANDIDATE path=%s slot=%u role=%u version=%u bytes=%u crc=%08lx\\n\",\n           selectedPath.path, (unsigned)selectedPath.slot, (unsigned)selectedPath.role,\n           (unsigned)record->version, (unsigned)loaded.fileBytes,\n           (unsigned long)record->recordCrc32);"
  ],
  [
    "restoreCrateSection(selectedPath, *record,",
    "restoreCrateSection(selectedPath.path, *record, loaded.crateRawFNV,"
  ],
  [
    "restoreAutomapSection(selectedPath, *record,",
    "restoreAutomapSection(selectedPath.path, *record, loaded.automapRawFNV,"
  ],
  [
    "stageV8MonsterSection(selectedPath, *record,",
    "stageV8MonsterSection(selectedPath.path, *record, loaded.monsterRawFNV,"
  ],
  [
    "!restoreV9MonsterSpatialSections(\n             selectedPath, *record,",
    "!restoreV9MonsterSpatialSections(\n             selectedPath.path, *record, loaded.monsterRawFNV,"
  ],
  [
    "selectedPath, *record, &monsterDropVisible, &monsterDropFNV,",
    "selectedPath.path, *record, loaded.dropsRawFNV, &monsterDropVisible, &monsterDropFNV,"
  ],
  [
    "restoreMonsterDropSection(kSavePath,loaded.core,nullptr,nullptr,nullptr,nullptr)",
    "restoreMonsterDropSection(kSavePath,loaded.core,loaded.dropsRawFNV,nullptr,nullptr,nullptr,nullptr)"
  ]
]

def restore(current):
    from save_recovery_history import restore_pre_load_recovery
    current=restore_pre_load_recovery("esp_native_gameplay_save.cpp",current)
    from save_resume_history import restore_pre_resume_publication
    current=restore_pre_resume_publication("esp_native_gameplay_save.cpp",current)
    for old,new in reversed(P0FC_MIGRATIONS):
        assert current.count(new)==1,new
        current=current.replace(new,old)
    for old,new,count in reversed(MIGRATIONS):
        assert current.count(new)==count,new
        current=current.replace(new,old)
    data=current.encode()
    # Both are exact reviewed whole-file inverses, not a relaxed region hash.
    # The SAVE branch changed the codec/writer independently of P7h5d.
    digest=hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()
    assert digest in (SOURCE_BLOB, SAVE_CONSOLIDATION_BLOB), digest
    return current

historical=restore(source)
for old,new,count in MIGRATIONS:
    mutant=source.replace(new,"/* drift */"+new,1)
    assert mutant!=source
    try:
        restore(mutant)
    except AssertionError:
        pass
    else:
        raise AssertionError("inverse accepted drift")

def extract(signature):
    start=source.index(signature)
    begin=source.index("{",start)
    depth=0
    for i in range(begin,len(source)):
        depth+=(source[i]=="{")-(source[i]=="}")
        if depth==0:
            return source[start:i+1]
    raise AssertionError(signature)

# The old snippets are literal verified fragments, not reimplemented logic.
old_admit=MIGRATIONS[1][0]
old_remove=MIGRATIONS[2][0]
assert historical.count(old_admit)==2 and historical.count(old_remove)==1
leaf=extract("bool cydTestMissionAcquire(")+"\n"+extract("bool cydTestMissionRemove(")
prefix=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
static uint8_t activeSlot;
static char kSavePath[40],kTempPath[40],kBackupPath[40];
static const char* kLegacySavePath;
static const char* kLegacyBackupPath;
static const char* activeReadPath;
static unsigned occupied,denied,removeFail;
static std::vector<std::string> trace;
static void selectSaveSlot(uint8_t slot) {
    assert(slot==1U||slot==10U);
    activeSlot=slot;
    trace.push_back("S"+std::to_string(slot));
    std::snprintf(kSavePath,sizeof kSavePath,"/CYDTEST-slot%02u.sav",unsigned(slot));
    std::snprintf(kTempPath,sizeof kTempPath,"/CYDTEST-slot%02u.sav.tmp",unsigned(slot));
    std::snprintf(kBackupPath,sizeof kBackupPath,"/CYDTEST-slot%02u.sav.bak",unsigned(slot));
}
static unsigned bit(const char* p) {
    assert(activeSlot==10U);
    if(!std::strcmp(p,"/CYDTEST-slot10.sav"))return 1U;
    if(!std::strcmp(p,"/CYDTEST-slot10.sav.tmp"))return 2U;
    assert(!std::strcmp(p,"/CYDTEST-slot10.sav.bak"));return 4U;
}
namespace CydTestStorage {
bool allows(const char* p) {
    const unsigned b=bit(p);trace.push_back("A"+std::to_string(b));
    return !(denied&b);
}
}
struct FakeSD {
    bool exists(const char* p) {
        const unsigned b=bit(p);trace.push_back("E"+std::to_string(b));
        assert(!(denied&b));return occupied&b;
    }
    bool remove(const char* p) {
        const unsigned b=bit(p);trace.push_back("R"+std::to_string(b));
        assert(!(denied&b));
        if(removeFail&b)return false;
        occupied&=~b;return true;
    }
} SD;
"""
suffix=r"""
struct Result {
    bool ok;
    int clean;
    unsigned slot,files;
    bool readPath;
    std::vector<std::string> calls;
    bool operator==(const Result& b)const {
        return ok==b.ok&&clean==b.clean&&slot==b.slot&&files==b.files&&
            readPath==b.readPath&&calls==b.calls;
    }
};
static void reset(unsigned slot,unsigned files,unsigned reject,unsigned legacy,unsigned failure) {
    selectSaveSlot(static_cast<uint8_t>(slot));trace.clear();
    occupied=files;denied=reject;removeFail=failure;
    kLegacySavePath=(legacy&1U)?"foreign":nullptr;
    kLegacyBackupPath=(legacy&2U)?"foreign":nullptr;
    activeReadPath=nullptr;
}
static Result acquire(bool(*fn)(int*),unsigned files,unsigned reject,unsigned legacy) {
    reset(1U,files,reject,legacy,0U);
    int clean=0;
    const bool ok=fn(&clean);
    return {ok,clean,activeSlot,occupied,activeReadPath==kSavePath,trace};
}
static Result removeFiles(bool(*fn)(),unsigned files,unsigned failure) {
    reset(10U,files,0U,0U,failure);
    const bool ok=fn();
    return {ok,0,activeSlot,occupied,activeReadPath==kSavePath,trace};
}
int main() {
    unsigned admits=0,releases=0;
    for(unsigned files=0;files<8;++files)
        for(unsigned denied=0;denied<8;++denied)
            for(unsigned legacy=0;legacy<4;++legacy) {
                const auto a=acquire(oldAcquire,files,denied,legacy);
                const auto b=acquire(cydTestMissionAcquire,files,denied,legacy);
                assert(a==b);
                assert(b.ok==(!files&&!denied&&!legacy));
                assert(b.files==files&&b.slot==(b.ok?10U:1U));
                assert(b.clean==int(!b.ok&&!denied&&!legacy));
                assert(b.readPath==!b.ok);
                for(const auto& call:b.calls)assert(call[0]!='R');
                ++admits;
            }
    for(unsigned files=0;files<8;++files)
        for(unsigned fault=0;fault<8;++fault) {
            const auto a=removeFiles(oldRemove,files,fault);
            const auto b=removeFiles(cydTestMissionRemove,files,fault);
            assert(a==b&&b.files==(files&fault)&&b.ok==!(files&fault));
            assert(b.slot==10U&&!b.readPath);
            ++releases;
        }
    std::printf("P7h5d: %u exact slot admissions and %u exact cleanup outcomes, ordered path/IO/owner traces\n",admits,releases);
}
"""
old="bool oldAcquire(int* clean){\n"+old_admit+"    return true;\n}\n"
old+="bool oldRemove(){\n"+old_remove+"\n    return removed;\n}\n"
program=prefix+old+leaf+suffix
mutations=[
    ("&& !kLegacySavePath",""), # replaced by exact pattern below
    ("&&!kLegacyBackupPath",""),
    ("SD.exists(kSavePath)||",""),
    ("selectSaveSlot(1U);","selectSaveSlot(10U);"),
    ("*clean=paths?1:0;","*clean=0;"),
    ("if(SD.exists(kTempPath))(void)SD.remove(kTempPath);",""),
    ("if(SD.exists(kSavePath))(void)SD.remove(kSavePath);","if(SD.exists(kSavePath))(void)SD.remove(kBackupPath);"),
    ("return !SD.exists(kTempPath)&&!SD.exists(kSavePath)&&!SD.exists(kBackupPath);","return true;"),
]
mutations[0]=("&&!kLegacySavePath","")
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"storage.cpp";exe=Path(d)/"storage"
    cmd=["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)]
    p.write_text(program)
    subprocess.run(cmd,check=True)
    subprocess.run([str(exe)],cwd=d,check=True)
    for i,(before,after) in enumerate(mutations):
        assert leaf.count(before)==1,before
        mutant=leaf.replace(before,after,1)
        p.write_text(prefix+old+mutant+suffix)
        subprocess.run(cmd,check=True,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        assert subprocess.run([str(exe)],cwd=d,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL).returncode!=0,i
print("P7h5d actual diagnostic storage leaves: 8 compiled negative mutants PASS")
