#ifndef DOOMRPG_ESP32_ASSET_PACK_H
#define DOOMRPG_ESP32_ASSET_PACK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_ASSET_PACK_DEFAULT_PATH "/DoomRPG-ESP32.pak"
#define ESP_ASSET_PACK_FORMAT_VERSION 2U
#define ESP_ASSET_PACK_MAX_ENTRY_COUNT 4096U
#define ESP_ASSET_PACK_FLAG_DIRECTORY 0x00000001U

typedef struct EspAssetPackEntry_s {
    uint32_t nameHash;
    uint32_t offset;
    uint32_t size;
    uint32_t crc32;
    uint32_t flags;
} EspAssetPackEntry;

typedef struct EspAssetPackResidentStats_s {
    uint32_t logicalOpens;
    uint32_t physicalOpens;
    uint32_t validationPasses;
    uint32_t residentReuses;
    uint32_t physicalReads;
    uint32_t physicalBytes;
    uint32_t entryCacheHits;
    uint32_t entryCacheMisses;
    uint32_t rangeCacheHits;
    uint32_t rangeCacheMisses;
    uint32_t rangeCacheStores;
    uint32_t rangeCacheBypasses;
    uint32_t rangeCacheBytesUsed;
    uint32_t rangeCacheCapacityBytes;
    uint32_t rangeCacheEntries;
    uint32_t rangeCacheEntryCapacity;
    uint32_t ownerBytes;
    uint8_t enabled;
    uint8_t ready;
    uint8_t largeRangeEnabled;
    uint8_t largeRangeEntries;
} EspAssetPackResidentStats;

#define ESP_ASSET_PACK_MAP_FLASH_PROGRESS_ERASE 1U
#define ESP_ASSET_PACK_MAP_FLASH_PROGRESS_COPY 2U
#define ESP_ASSET_PACK_MAP_FLASH_PROGRESS_VERIFY 3U

typedef void (*EspAssetPackMapFlashProgressCallback)(uint8_t phase,
                                                     uint32_t completed,
                                                     uint32_t total);

typedef struct EspAssetPackMapFlashStats_s {
    uint32_t partitionBytes;
    uint32_t sourcePackBytes;
    uint32_t sourceDataBytes;
    uint32_t indexBytes;
    uint32_t metadataBytes;
    uint32_t stagedBytes;
    uint32_t excludedBytes;
    uint32_t buildMicros;
    uint32_t flashReads;
    uint32_t flashBytes;
    uint32_t strictMisses;
    uint16_t entryCount;
    uint8_t currentMapId;
    uint8_t excludedMaps;
    uint8_t active;
    uint8_t verified;
    uint8_t reused;
} EspAssetPackMapFlashStats;

/* Opens and validates the native asset pack. Before map-flash staging this is
 * the authoritative SD PAK. While a staged gameplay slot is active the same
 * logical API is served from raw internal flash; source offsets and entry
 * metadata remain the original PAK coordinates.
 */
int EspAssetPack_open(const char* path);
void EspAssetPack_close(void);
int EspAssetPack_isOpen(void);
/* RES60-P33 diagnostic build only: four validated-index HIT bits of the
 * current open SD reader (map/mappings/palettes/wall); zero outside it. */
uint8_t EspAssetPack_res60ValidatedIndexMask(void);
/* Music SD can run during a logical PAK lease ONLY when PAK reads are
 * internally flash-backed and no physical SD source probe is active. */
int EspAssetPack_musicSdSafe(void);
uint32_t EspAssetPack_fileSize(void);
int EspAssetPack_entryCount(void);
uint32_t EspAssetPack_dataOffset(void);

/* Prepare the complete immutable PAK cache for the requested world.
 * A V2 slot is reusable across map IDs when the requested BSP exists in the
 * source index, source structural identity/index FNV and full flash index +
 * payload FNV match. An immediately preceding full verification of the same
 * active target may transfer its payload proof once, after rechecking the SD
 * plan, committed header and flash index. Deactivation/staging/failure clears
 * the proof; cold boot always verifies the full payload. Requires no open PAK,
 * resident cache or source-probe lease. A V1 header or mismatch triggers staging. Oversize
 * packs fail closed. Gameplay never falls back to SD.
 */
/* Read-only non-world verification; call with audio stopped, never stages. */
int EspAssetPack_prepareMenuReadOnly(void);
int EspAssetPack_mapFlashPrepare(uint8_t targetMapId);

/* Force-stage the complete PAK index and payload into raw "spiffs" (not a
 * filesystem). No BSP exclusions. The original entry-relative coordinates
 * are preserved by a constant translation. The old header is invalidated
 * first; the commit marker is written last after flash readback.
 * Requires no logical PAK lease and no resident RAM cache.
 */
int EspAssetPack_mapFlashStage(uint8_t currentMapId);

/* Optional synchronous presentation heartbeat for map-load operations. The
 * callback must stay bounded and must not mutate map/gameplay ownership. It is
 * invoked only between complete erase/copy/verify chunks, never while a flash
 * primitive is in flight. NULL disables it. */
void EspAssetPack_mapFlashSetProgressCallback(
    EspAssetPackMapFlashProgressCallback callback);

void EspAssetPack_mapFlashDeactivate(void);
int EspAssetPack_isMapFlashActive(void);
void EspAssetPack_mapFlashGetStats(EspAssetPackMapFlashStats* outStats);

/* Read-only discovery of the active map or the map that built the full PAK
 * cache (a hint, not the last visited map after deactivation). This only
 * peeks at the committed header and map-name identity (NOT a full payload
 * verification). Returns zero if unavailable. Does not reactivate flash,
 * change leases, stage a map, or allocate any RAM. For HELP illustration
 * selection only; actual gameplay always uses verified mapFlashPrepare(). */
uint8_t EspAssetPack_mapFlashCachedMapId(void);

/* Explicit read-only lease on one exact entry in the authoritative SD PAK.
 * P3: with a verified active cache and identical fresh SD index identity,
 * catalog BSP payloads are read from flash after exact entry comparison.
 * The lease retains SD index authority and BSP CRC validation. Once the
 * exact flash entry matches, its physical SD file is closed; logical
 * ownership remains until sourceProbeEnd(). It never retries failed
 * flash reads on SD. Inactive or changed-source preflight
 * keeps the original explicit SD path (not gameplay fallback).
 *
 * This exists for map-load / CHANGEMAP preflight while the current gameplay
 * slot remains staged in raw flash. It never changes the active gameplay
 * backing, never provides a general SD fallback, and EspAssetPack_readRange()
 * will use it only when the requested entry hash+offset+size+CRC+flags exactly
 * match the entry bound by sourceProbeBegin().
 *
 * Callers must keep the normal logical PAK lease closed when beginning/ending
 * the probe. The lease is synchronous and single-entry; renderer/gameplay
 * steady-state code must not use it.
 */
int EspAssetPack_sourceProbeBegin(const char* resourceName);
void EspAssetPack_sourceProbeEnd(void);
/* Logical lease status, independent of physical SD file ownership. */
int EspAssetPack_isSourceProbeActive(void);

/* Opt-in backing-store residency for the native gameplay renderer. The normal
 * open/close contract remains unchanged until begin succeeds. In resident mode
 * close releases only the logical lease on the default PAK; the already
 * validated backing stays owned for the next phase/turn. Small exact immutable
 * ranges are cached in one bounded RAM owner. End is fail-closed while a
 * logical lease is open and also releases the current raw-flash gameplay slot
 * back to SD ownership for the next map load.
 */
int EspAssetPack_residentBegin(void);
int EspAssetPack_residentEnd(void);
int EspAssetPack_isResident(void);
void EspAssetPack_residentResetStats(void);
void EspAssetPack_residentGetStats(EspAssetPackResidentStats* outStats);

/* Optional second-stage cache for exact immutable 2048-byte ranges. It borrows
 * only unused tail bytes from the configured bounded resident payload: no
 * second heap owner is allocated. Small-range entries retain priority and may
 * evict large tail entries when they need payload space. Begin/end require the
 * resident default PAK to be logically closed.
 */
int EspAssetPack_residentLargeRangeBegin(void);
int EspAssetPack_residentLargeRangeEnd(void);
int EspAssetPack_isResidentLargeRangeEnabled(void);

/* Temporary PR236 B latency probe: cumulative microseconds inside runtime
 * esp_partition_read() only. No extra read/allocation, sample differences
 * around one sprite-render phase; reset with resident counters. */
uint32_t EspAssetPack_mapFlashRuntimeReadMicros(void);
/* Nonzero only inside verified internal-flash lease; never recycled. */
uint32_t EspAssetPack_verifiedFlashLeaseEpoch(void);

#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE
/* Temporary R-A2b diagnostic: cumulative resident SD seek+read time for
 * EspAssetPack_readRange() cache misses. Zero for flash-only gameplay.
 * Excludes PAK indexing and boot; NOT a total microSD service benchmark. */
uint32_t EspAssetPack_ra2bSdRangeMicros(void);
#endif

/* Returns one fixed-size source-index record by ordinal. The active backing may
 * be SD or the verified raw-flash copy, but callers always see original PAK
 * offsets/size/CRC/flags.
 */
int EspAssetPack_getEntryByIndex(int index, EspAssetPackEntry* outEntry);

/* Case-insensitive, slash-normalized lookup. The pack index is hash-sorted, so
 * this performs a bounded binary search against the active backing.
 *
 * The offline builder rejects all name-hash collisions, making the 32-bit hash
 * an unambiguous key for a valid pack.
 */
uint32_t EspAssetPack_nameHash(const char* name);
int EspAssetPack_findEntry(const char* name, EspAssetPackEntry* outEntry);

/* Read exactly `length` bytes from an entry-relative offset. No allocation and
 * no decompression occurs in this function. In staged gameplay mode an
 * out-of-bounds/non-staged range is a strict failure, never an SD fallback.
 */
int EspAssetPack_readRange(const EspAssetPackEntry* entry,
                           uint32_t relativeOffset,
                           void* destination,
                           size_t length);

#ifdef __cplusplus
}
#endif

#endif