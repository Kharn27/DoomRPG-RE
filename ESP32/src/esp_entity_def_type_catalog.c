#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <esp_heap_caps.h>

#include "esp_entity_def_type_catalog.h"

#define ENTITY_DEF_RECORD_BYTES 24U
#define ENTITY_DEF_NAME_OFFSET 8U
#define ENTITY_DEF_NAME_BYTES 16U
#define ENTITY_DEF_MAX_COUNT 1024U
#define ENTITY_DEF_LINE_ENTRANCE_TILE_INDEX 312U

typedef struct EntityDefMetadata_s {
    uint16_t tileIndex;
    uint8_t type;
    uint8_t subtype;
    int32_t parm;
} EntityDefMetadata;

typedef char EntityDefMetadata_must_be_8_bytes[
    sizeof(EntityDefMetadata) == 8U ? 1 : -1];

static EntityDefMetadata* entityDefMetadata;
/* Count is capped at 128, so the source record index is exactly one byte.
 * This preserves compact 8 B resident metadata while allowing names to be
 * fetched from the PAK only when presentation actually needs one. */
static uint8_t entityDefSourceIndex[ESP_ENTITY_DEF_TYPE_CATALOG_MAX_DEFINITIONS];
static uint16_t entityDefMetadataCapacity;
static uint32_t entityDefCount;
static uint16_t entityDefMetadataCount;
static uint8_t entityDefTypesReady;

static uint16_t readLe16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static int32_t readLe32s(const uint8_t* p) {
    uint32_t value = (uint32_t)p[0] |
                     ((uint32_t)p[1] << 8) |
                     ((uint32_t)p[2] << 16) |
                     ((uint32_t)p[3] << 24);
    return (int32_t)value;
}

static void clearCatalogFields(void) {
    entityDefCount = 0U;
    entityDefMetadataCount = 0U;
    entityDefTypesReady = 0U;
}

static void clearCatalog(void) {
    if (entityDefMetadata != NULL && entityDefMetadataCapacity != 0U) {
        memset(entityDefMetadata, 0,
               (size_t)entityDefMetadataCapacity * sizeof(*entityDefMetadata));
    }
    memset(entityDefSourceIndex, 0xff, sizeof(entityDefSourceIndex));
    clearCatalogFields();
}

static void releaseCatalog(void) {
    if (entityDefMetadata != NULL) heap_caps_free(entityDefMetadata);
    entityDefMetadata = NULL;
    entityDefMetadataCapacity = 0U;
    clearCatalogFields();
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
/* Test-only release of the process-lifetime catalog, after the diagnostic
 * resident lease is gone. Caller must have acquired from an empty boundary. */
void EspEntityDefTypeCatalog_cydTestRelease(void) {
    releaseCatalog();
}
#endif

static int ensureCatalogCapacity(uint16_t capacity) {
    EntityDefMetadata* next;
    size_t oldBytes;
    size_t newBytes;

    if (capacity == 0U) return 0;
    if (entityDefMetadata != NULL && entityDefMetadataCapacity >= capacity) {
        return 1;
    }

    oldBytes = (size_t)entityDefMetadataCapacity * sizeof(*entityDefMetadata);
    newBytes = (size_t)capacity * sizeof(*entityDefMetadata);
    next = (EntityDefMetadata*)heap_caps_realloc(entityDefMetadata,
                                                  newBytes,
                                                  MALLOC_CAP_8BIT);
    if (next == NULL) return 0;
    if (newBytes > oldBytes) {
        memset((uint8_t*)next + oldBytes, 0, newBytes - oldBytes);
    }
    entityDefMetadata = next;
    entityDefMetadataCapacity = capacity;
    return 1;
}

static int insertMetadata(uint16_t tileIndex,
                          uint8_t type,
                          uint8_t subtype,
                          int32_t parm,
                          uint8_t sourceIndex) {
    uint16_t pos = 0U;

    if (entityDefMetadata == NULL) return 0;
    while (pos < entityDefMetadataCount &&
           entityDefMetadata[pos].tileIndex < tileIndex) {
        ++pos;
    }
    /* Legacy type-only catalog retained the first definition for duplicate
     * tile indices. Preserve that exact first-wins rule for all metadata. */
    if (pos < entityDefMetadataCount &&
        entityDefMetadata[pos].tileIndex == tileIndex) {
        return 1;
    }
    if (entityDefMetadataCount >= entityDefMetadataCapacity) {
        return 0;
    }
    if (pos < entityDefMetadataCount) {
        memmove(&entityDefMetadata[pos + 1U],
                &entityDefMetadata[pos],
                (size_t)(entityDefMetadataCount - pos) *
                    sizeof(entityDefMetadata[0]));
        memmove(&entityDefSourceIndex[pos + 1U],
                &entityDefSourceIndex[pos],
                (size_t)(entityDefMetadataCount - pos));
    }
    entityDefMetadata[pos].tileIndex = tileIndex;
    entityDefMetadata[pos].type = type;
    entityDefMetadata[pos].subtype = subtype;
    entityDefMetadata[pos].parm = parm;
    entityDefSourceIndex[pos] = sourceIndex;
    ++entityDefMetadataCount;
    return 1;
}

static const EntityDefMetadata* findMetadata(uint16_t tileIndex) {
    uint16_t lo = 0U;
    uint16_t hi = entityDefMetadataCount;

    if (!entityDefTypesReady || entityDefMetadata == NULL ||
        tileIndex >= ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT) {
        return NULL;
    }
    while (lo < hi) {
        uint16_t mid = (uint16_t)(lo + ((hi - lo) >> 1));
        uint16_t candidate = entityDefMetadata[mid].tileIndex;
        if (candidate < tileIndex) lo = (uint16_t)(mid + 1U);
        else hi = mid;
    }
    if (lo >= entityDefMetadataCount ||
        entityDefMetadata[lo].tileIndex != tileIndex) {
        return NULL;
    }
    return &entityDefMetadata[lo];
}

int EspEntityDefTypeCatalog_buildFromPackEntry(
    const EspAssetPackEntry* entityDefsEntry) {
    uint8_t header[2];
    uint8_t record[ENTITY_DEF_RECORD_BYTES];
    uint32_t count;
    uint32_t sourceBytes;
    uint32_t i;
    const EntityDefMetadata* entrance;

    if (entityDefTypesReady) return 1;
    if (entityDefsEntry == NULL ||
        (entityDefsEntry->flags & ESP_ASSET_PACK_FLAG_DIRECTORY) != 0U ||
        !EspAssetPack_isOpen() ||
        !EspAssetPack_readRange(entityDefsEntry, 0U, header, sizeof(header))) {
        return 0;
    }

    count = readLe16(header);
    if (count == 0U || count > ENTITY_DEF_MAX_COUNT ||
        count > ESP_ENTITY_DEF_TYPE_CATALOG_MAX_DEFINITIONS) {
        return 0;
    }
    sourceBytes = 2U + (count * ENTITY_DEF_RECORD_BYTES);
    if (sourceBytes > entityDefsEntry->size) return 0;

    clearCatalog();
    if (!ensureCatalogCapacity((uint16_t)count)) {
        releaseCatalog();
        return 0;
    }
    for (i = 0U; i < count; ++i) {
        uint16_t tileIndex;
        if (!EspAssetPack_readRange(entityDefsEntry,
                                    2U + (i * ENTITY_DEF_RECORD_BYTES),
                                    record, sizeof(record))) {
            releaseCatalog();
            return 0;
        }
        tileIndex = readLe16(record);
        if (tileIndex >= ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT) continue;
        if (!insertMetadata(tileIndex, record[2], record[3],
                            readLe32s(record + 4U), (uint8_t)i)) {
            releaseCatalog();
            return 0;
        }
    }

    entityDefCount = count;
    entityDefTypesReady = 1U;
    entrance = findMetadata(ENTITY_DEF_LINE_ENTRANCE_TILE_INDEX);
    printf("[ENTITYDEFTYPE] READY defs=%u metadata=%u cache=%uB recordBytes=%u tile312=%s%u subtype=%s%u parm=%ld\n",
           (unsigned int)entityDefCount,
           (unsigned int)entityDefMetadataCount,
           (unsigned int)((uint32_t)entityDefMetadataCapacity *
                          (uint32_t)sizeof(*entityDefMetadata)),
           (unsigned int)sizeof(*entityDefMetadata),
           entrance == NULL ? "none/" : "type/",
           (unsigned int)(entrance == NULL ? 0xffU : entrance->type),
           entrance == NULL ? "none/" : "subtype/",
           (unsigned int)(entrance == NULL ? 0xffU : entrance->subtype),
           (long)(entrance == NULL ? 0 : entrance->parm));
    return 1;
}

int EspEntityDefTypeCatalog_isReady(void) {
    return entityDefTypesReady != 0U;
}

int EspEntityDefTypeCatalog_getMetadata(uint16_t tileIndex,
                                        uint8_t* outType,
                                        uint8_t* outSubtype,
                                        int32_t* outParm) {
    const EntityDefMetadata* metadata;
    if (outType == NULL || outSubtype == NULL || outParm == NULL) return 0;
    metadata = findMetadata(tileIndex);
    if (metadata == NULL) return 0;
    *outType = metadata->type;
    *outSubtype = metadata->subtype;
    *outParm = metadata->parm;
    return 1;
}

int EspEntityDefTypeCatalog_getTypeAndSubtype(uint16_t tileIndex,
                                              uint8_t* outType,
                                              uint8_t* outSubtype) {
    const EntityDefMetadata* metadata;
    if (outType == NULL || outSubtype == NULL) return 0;
    metadata = findMetadata(tileIndex);
    if (metadata == NULL) return 0;
    *outType = metadata->type;
    *outSubtype = metadata->subtype;
    return 1;
}

int EspEntityDefTypeCatalog_getType(uint16_t tileIndex, uint8_t* outType) {
    const EntityDefMetadata* metadata;
    if (outType == NULL) return 0;
    metadata = findMetadata(tileIndex);
    if (metadata == NULL) return 0;
    *outType = metadata->type;
    return 1;
}

int EspEntityDefTypeCatalog_getSubtype(uint16_t tileIndex,
                                       uint8_t* outSubtype) {
    const EntityDefMetadata* metadata;
    if (outSubtype == NULL) return 0;
    metadata = findMetadata(tileIndex);
    if (metadata == NULL) return 0;
    *outSubtype = metadata->subtype;
    return 1;
}

int EspEntityDefTypeCatalog_getParm(uint16_t tileIndex, int32_t* outParm) {
    const EntityDefMetadata* metadata;
    if (outParm == NULL) return 0;
    metadata = findMetadata(tileIndex);
    if (metadata == NULL) return 0;
    *outParm = metadata->parm;
    return 1;
}

int EspEntityDefTypeCatalog_findTileIndex(uint8_t type,
                                          uint8_t subtype,
                                          uint16_t* outTileIndex) {
    uint16_t pos;
    uint16_t bestPos = UINT16_MAX;
    uint8_t bestSource = 0xffU;

    if (outTileIndex == NULL || !entityDefTypesReady ||
        entityDefMetadata == NULL) {
        return 0;
    }
    for (pos = 0U; pos < entityDefMetadataCount; ++pos) {
        if (entityDefMetadata[pos].type != type ||
            entityDefMetadata[pos].subtype != subtype ||
            entityDefSourceIndex[pos] == 0xffU) {
            continue;
        }
        if (bestPos == UINT16_MAX || entityDefSourceIndex[pos] < bestSource) {
            bestPos = pos;
            bestSource = entityDefSourceIndex[pos];
        }
    }
    if (bestPos == UINT16_MAX) return 0;
    *outTileIndex = entityDefMetadata[bestPos].tileIndex;
    return 1;
}

static int readNameFromOpenPack(uint16_t tileIndex,
                                char* outName,
                                uint32_t capacity) {
    const EntityDefMetadata* metadata;
    EspAssetPackEntry entry;
    uint8_t raw[ENTITY_DEF_NAME_BYTES];
    uint16_t pos;
    uint8_t sourceIndex;
    uint32_t copy = 0U;

    if (outName == NULL || capacity < 2U) return 0;
    outName[0] = '\0';
    metadata = findMetadata(tileIndex);
    if (metadata == NULL || entityDefMetadata == NULL || !EspAssetPack_isOpen()) {
        return 0;
    }
    pos = (uint16_t)(metadata - entityDefMetadata);
    if (pos >= entityDefMetadataCount) return 0;
    sourceIndex = entityDefSourceIndex[pos];
    if (sourceIndex == 0xffU) return 0;

    memset(&entry, 0, sizeof(entry));
    memset(raw, 0, sizeof(raw));
    if (!EspAssetPack_findEntry("/entities.db", &entry) ||
        (entry.flags & ESP_ASSET_PACK_FLAG_DIRECTORY) != 0U ||
        !EspAssetPack_readRange(&entry,
                      2U + ((uint32_t)sourceIndex * ENTITY_DEF_RECORD_BYTES) +
                          ENTITY_DEF_NAME_OFFSET,
                      raw, sizeof(raw))) {
        return 0;
    }
    while (copy + 1U < capacity && copy < ENTITY_DEF_NAME_BYTES &&
           raw[copy] != 0U) {
        outName[copy] = (char)raw[copy];
        ++copy;
    }
    outName[copy] = '\0';
    return copy != 0U;
}

int EspEntityDefTypeCatalog_readNameFromOpenPack(uint16_t tileIndex,
                                                 char* outName,
                                                 uint32_t capacity) {
    return readNameFromOpenPack(tileIndex, outName, capacity);
}

int EspEntityDefTypeCatalog_readName(uint16_t tileIndex,
                                     char* outName,
                                     uint32_t capacity) {
    int ok;
    if (outName == NULL || capacity < 2U || EspAssetPack_isOpen()) return 0;
    outName[0] = '\0';
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    ok = readNameFromOpenPack(tileIndex, outName, capacity);
    EspAssetPack_close();
    if (!ok) outName[0] = '\0';
    return ok;
}

uint32_t EspEntityDefTypeCatalog_definitionCount(void) {
    return entityDefTypesReady ? entityDefCount : 0U;
}
