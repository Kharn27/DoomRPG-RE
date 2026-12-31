#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <esp_heap_caps.h>

#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
#include "esp_map_state.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_redraw_audit.h"
#endif

static uint8_t* automapStorage;
static EspMapAutomapStateView automapView;

static uint32_t fnv1a32(const uint8_t* data, uint32_t length) {
    uint32_t hash = 2166136261U;
    uint32_t i;

    if (data == NULL && length != 0U) return 0U;
    for (i = 0U; i < length; ++i) {
        hash ^= data[i];
        hash *= 16777619U;
    }
    return hash;
}

static uint8_t bitGet(const uint8_t* bits, uint32_t index) {
    return (uint8_t)((bits[index >> 3] >> (index & 7U)) & 1U);
}

static void bitSet(uint8_t* bits, uint32_t index, uint8_t value) {
    const uint8_t mask = (uint8_t)(1U << (index & 7U));

    if (value != 0U) bits[index >> 3] = (uint8_t)(bits[index >> 3] | mask);
    else bits[index >> 3] = (uint8_t)(bits[index >> 3] & (uint8_t)~mask);
}

static void refreshFNV(void) {
    automapView.stateFNV1a =
        automapStorage != NULL && automapView.storageBytes != 0U
            ? fnv1a32(automapStorage, automapView.storageBytes)
            : 0U;
}

static int sameDescriptor(const EspMapEventDescriptor* a,
                          const EspMapEventDescriptor* b) {
    return a != NULL && b != NULL &&
           a->value == b->value &&
           a->eventIndex == b->eventIndex &&
           a->tileIndex == b->tileIndex &&
           a->firstCommandIndex == b->firstCommandIndex &&
           a->commandEndIndex == b->commandEndIndex &&
           a->commandCount == b->commandCount &&
           a->initialState == b->initialState &&
           a->flags == b->flags;
}

static int descriptorIsCanonical(const EspMapEventDescriptor* descriptor) {
    EspMapEventRef ref;
    EspMapEventDescriptor canonical;
    uint32_t value;

    if (descriptor == NULL ||
        !EspMapRuntime_getEvent(descriptor->eventIndex, &value)) return 0;

    ref.index = descriptor->eventIndex;
    ref.tileIndex = (uint16_t)(value & ESP_MAP_EVENT_TILE_MASK);
    ref.value = value;
    return EspMapEvents_describe(&ref, &canonical) &&
           sameDescriptor(descriptor, &canonical);
}

static EspMapGiveMapStatus planGiveMapDirect(
    EspMapGiveMapDirectResult* outResult) {
    const EspMapRuntimeView* runtime;
    EspMapLine line;
    uint32_t i;
    uint32_t lineTargets = 0U;
    uint32_t spriteTargets = 0U;
    uint32_t entranceTargets = 0U;
    uint32_t linesMutated = 0U;
    uint32_t spritesMutated = 0U;
    uint32_t tilesMutated = 0U;
    uint8_t revealed;
    uint8_t tileFlags;

    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (outResult == NULL) return ESP_MAP_GIVEMAP_INVALID;
    if (!EspMapAutomapState_isReady() || !EspMapState_isReady()) {
        return ESP_MAP_GIVEMAP_NOT_READY;
    }

    runtime = EspMapRuntime_view();
    if (runtime == NULL || runtime->lineCount != automapView.lineCount ||
        runtime->mapSpriteCount != automapView.spriteCount) {
        return ESP_MAP_GIVEMAP_INVALID;
    }

    for (i = 0U; i < runtime->lineCount; ++i) {
        if (!EspMapRuntime_getLine(i, &line) ||
            !EspMapAutomapState_getLineRevealed(i, &revealed)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if ((line.flags & ESP_MAP_LINE_FLAG_NO_AUTOMAP) != 0U) continue;
        ++lineTargets;
        if (revealed == 0U) ++linesMutated;
    }

    spriteTargets = runtime->mapSpriteCount;
    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        if (!EspMapAutomapState_getSpriteRevealed(i, &revealed)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if (revealed == 0U) ++spritesMutated;
    }

    for (i = 0U; i < ESP_MAP_STATE_TILE_COUNT; ++i) {
        if (!EspMapState_getTileFlags(i, &tileFlags)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if ((tileFlags & ESP_MAP_TILE_ENTRANCE) == 0U) continue;
        ++entranceTargets;
        if ((tileFlags & ESP_MAP_TILE_VISITED) == 0U) ++tilesMutated;
    }

    if (lineTargets > 0xffffU || spriteTargets > 0xffffU ||
        entranceTargets > 0xffffU || linesMutated > 0xffffU ||
        spritesMutated > 0xffffU || tilesMutated > 0xffffU) {
        return ESP_MAP_GIVEMAP_INVALID;
    }

    outResult->lineTargetCount = (uint16_t)lineTargets;
    outResult->spriteTargetCount = (uint16_t)spriteTargets;
    outResult->entranceTargetCount = (uint16_t)entranceTargets;
    outResult->linesMutated = (uint16_t)linesMutated;
    outResult->spritesMutated = (uint16_t)spritesMutated;
    outResult->tilesMutated = (uint16_t)tilesMutated;
    return ESP_MAP_GIVEMAP_OK;
}

void EspMapAutomapState_reset(void) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_REVEAL);
#endif
    if (automapStorage != NULL) {
        heap_caps_free(automapStorage);
        automapStorage = NULL;
    }
    memset(&automapView, 0, sizeof(automapView));
}

int EspMapAutomapState_buildFromRuntime(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    EspMapLine line;
    EspMapSprite sprite;
    uint32_t lineBytes;
    uint32_t spriteBytes;
    uint32_t storageBytes;
    uint32_t i;
    uint8_t* lineBits;
    uint8_t* spriteBits;
    int ok = 0;

    if (runtime == NULL || runtime->arena == NULL ||
        runtime->lineCount == 0U || runtime->mapSpriteCount == 0U ||
        runtime->lineCount > 0xffffU || runtime->mapSpriteCount > 0xffffU) {
        printf("[MAPAUTOMAP] FAILED native runtime/count unavailable\n");
        return 0;
    }

    lineBytes = (runtime->lineCount + 7U) >> 3;
    spriteBytes = (runtime->mapSpriteCount + 7U) >> 3;
    if (lineBytes == 0U || spriteBytes == 0U ||
        lineBytes > UINT32_MAX - spriteBytes) {
        printf("[MAPAUTOMAP] FAILED bitset sizing\n");
        return 0;
    }
    storageBytes = lineBytes + spriteBytes;

    EspMapAutomapState_reset();
    automapStorage =
        (uint8_t*)heap_caps_malloc(storageBytes, MALLOC_CAP_8BIT);
    if (automapStorage == NULL) {
        printf("[MAPAUTOMAP] FAILED allocation bytes=%u\n",
               (unsigned int)storageBytes);
        return 0;
    }
    memset(automapStorage, 0, storageBytes);

    lineBits = automapStorage;
    spriteBits = automapStorage + lineBytes;
    automapView.lineRevealedBits = lineBits;
    automapView.spriteRevealedBits = spriteBits;
    automapView.lineCount = runtime->lineCount;
    automapView.spriteCount = runtime->mapSpriteCount;
    automapView.lineBitsetBytes = lineBytes;
    automapView.spriteBitsetBytes = spriteBytes;
    automapView.storageBytes = storageBytes;

    for (i = 0U; i < runtime->lineCount; ++i) {
        if (!EspMapRuntime_getLine(i, &line)) {
            printf("[MAPAUTOMAP] FAILED line=%u\n", (unsigned int)i);
            goto done;
        }
        if ((line.flags & ESP_MAP_LINE_FLAG_AUTOMAP_REVEALED) != 0U) {
            bitSet(lineBits, i, 1U);
            ++automapView.lineRevealedCount;
        }
    }

    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        if (!EspMapRuntime_getMapSprite(i, &sprite)) {
            printf("[MAPAUTOMAP] FAILED sprite=%u\n", (unsigned int)i);
            goto done;
        }
        if ((sprite.info & ESP_MAP_SPRITE_INFO_AUTOMAP_REVEALED) != 0U) {
            bitSet(spriteBits, i, 1U);
            ++automapView.spriteRevealedCount;
        }
    }

    refreshFNV();
    printf("[MAPAUTOMAP] READY lines=%u lineBytes=%u lineRevealed=%u sprites=%u spriteBytes=%u spriteRevealed=%u storageBytes=%u stateFNV=%08x\n",
           (unsigned int)automapView.lineCount,
           (unsigned int)automapView.lineBitsetBytes,
           (unsigned int)automapView.lineRevealedCount,
           (unsigned int)automapView.spriteCount,
           (unsigned int)automapView.spriteBitsetBytes,
           (unsigned int)automapView.spriteRevealedCount,
           (unsigned int)automapView.storageBytes,
           (unsigned int)automapView.stateFNV1a);
    ok = 1;

done:
    if (!ok) EspMapAutomapState_reset();
    return ok;
}

int EspMapAutomapState_isReady(void) {
    return automapStorage != NULL &&
           automapView.lineRevealedBits == automapStorage &&
           automapView.spriteRevealedBits ==
               automapStorage + automapView.lineBitsetBytes &&
           automapView.lineCount != 0U && automapView.spriteCount != 0U &&
           automapView.lineBitsetBytes != 0U &&
           automapView.spriteBitsetBytes != 0U &&
           automapView.storageBytes ==
               automapView.lineBitsetBytes + automapView.spriteBitsetBytes;
}

const EspMapAutomapStateView* EspMapAutomapState_view(void) {
    return EspMapAutomapState_isReady() ? &automapView : NULL;
}

int EspMapAutomapState_getLineRevealed(uint32_t lineIndex,
                                       uint8_t* outRevealed) {
    if (!EspMapAutomapState_isReady() || outRevealed == NULL ||
        lineIndex >= automapView.lineCount) return 0;
    *outRevealed = bitGet(automapView.lineRevealedBits, lineIndex);
    return 1;
}

int EspMapAutomapState_setLineRevealed(uint32_t lineIndex,
                                       uint8_t revealed) {
    uint8_t before;
    uint8_t* lineBits;

    if (!EspMapAutomapState_isReady() || revealed > 1U ||
        lineIndex >= automapView.lineCount) return 0;
    lineBits = automapStorage;
    before = bitGet(lineBits, lineIndex);
    if (before == revealed) return 1;
    bitSet(lineBits, lineIndex, revealed);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_REVEAL);
#endif
    if (revealed != 0U) ++automapView.lineRevealedCount;
    else --automapView.lineRevealedCount;
    refreshFNV();
    return 1;
}

int EspMapAutomapState_getSpriteRevealed(uint32_t spriteIndex,
                                         uint8_t* outRevealed) {
    if (!EspMapAutomapState_isReady() || outRevealed == NULL ||
        spriteIndex >= automapView.spriteCount) return 0;
    *outRevealed = bitGet(automapView.spriteRevealedBits, spriteIndex);
    return 1;
}

int EspMapAutomapState_setSpriteRevealed(uint32_t spriteIndex,
                                         uint8_t revealed) {
    uint8_t before;
    uint8_t* spriteBits;

    if (!EspMapAutomapState_isReady() || revealed > 1U ||
        spriteIndex >= automapView.spriteCount) return 0;
    spriteBits = automapStorage + automapView.lineBitsetBytes;
    before = bitGet(spriteBits, spriteIndex);
    if (before == revealed) return 1;
    bitSet(spriteBits, spriteIndex, revealed);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_REVEAL);
#endif
    if (revealed != 0U) ++automapView.spriteRevealedCount;
    else --automapView.spriteRevealedCount;
    refreshFNV();
    return 1;
}

int EspMapAutomapState_snapshot(EspMapAutomapSnapshot* outSnapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;

    if (outSnapshot != NULL) memset(outSnapshot, 0, sizeof(*outSnapshot));
    if (outSnapshot == NULL || runtime == NULL ||
        !EspMapAutomapState_isReady() || !EspMapState_isReady() ||
        runtime->lineCount != automapView.lineCount ||
        runtime->mapSpriteCount != automapView.spriteCount ||
        automapView.lineBitsetBytes > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_BYTES ||
        automapView.spriteBitsetBytes > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_BYTES) {
        return 0;
    }

    outSnapshot->sourceArenaFNV1a = runtime->arenaFNV1a;
    outSnapshot->lineCount = automapView.lineCount;
    outSnapshot->spriteCount = automapView.spriteCount;
    outSnapshot->lineBitsetBytes = (uint16_t)automapView.lineBitsetBytes;
    outSnapshot->spriteBitsetBytes = (uint16_t)automapView.spriteBitsetBytes;
    outSnapshot->lineRevealedCount =
        (uint16_t)automapView.lineRevealedCount;
    outSnapshot->spriteRevealedCount =
        (uint16_t)automapView.spriteRevealedCount;
    memcpy(outSnapshot->lineBits, automapStorage,
           automapView.lineBitsetBytes);
    memcpy(outSnapshot->spriteBits,
           automapStorage + automapView.lineBitsetBytes,
           automapView.spriteBitsetBytes);

    for (i = 0U; i < ESP_MAP_STATE_TILE_COUNT; ++i) {
        uint8_t flags;
        if (!EspMapState_getTileFlags(i, &flags)) return 0;
        if ((flags & ESP_MAP_TILE_VISITED) != 0U) {
            bitSet(outSnapshot->visitedBits, i, 1U);
        }
    }
    return 1;
}

int EspMapAutomapState_restore(const EspMapAutomapSnapshot* snapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;

    if (snapshot == NULL || runtime == NULL ||
        !EspMapAutomapState_isReady() || !EspMapState_isReady() ||
        snapshot->sourceArenaFNV1a != runtime->arenaFNV1a ||
        snapshot->lineCount != automapView.lineCount ||
        snapshot->spriteCount != automapView.spriteCount ||
        snapshot->lineBitsetBytes != automapView.lineBitsetBytes ||
        snapshot->spriteBitsetBytes != automapView.spriteBitsetBytes ||
        snapshot->lineBitsetBytes > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_BYTES ||
        snapshot->spriteBitsetBytes > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_BYTES ||
        snapshot->lineRevealedCount > snapshot->lineCount ||
        snapshot->spriteRevealedCount > snapshot->spriteCount) {
        return 0;
    }

    memcpy(automapStorage, snapshot->lineBits,
           automapView.lineBitsetBytes);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_REVEAL);
#endif
    memcpy(automapStorage + automapView.lineBitsetBytes,
           snapshot->spriteBits, automapView.spriteBitsetBytes);
    automapView.lineRevealedCount = snapshot->lineRevealedCount;
    automapView.spriteRevealedCount = snapshot->spriteRevealedCount;
    refreshFNV();

    for (i = 0U; i < ESP_MAP_STATE_TILE_COUNT; ++i) {
        if (!EspMapState_setVisited(
                i, bitGet(snapshot->visitedBits, i))) {
            return 0;
        }
    }
    return 1;
}

EspMapGiveMapStatus EspMapAutomapState_planGiveMapDirect(
    EspMapGiveMapDirectResult* outResult) {
    return planGiveMapDirect(outResult);
}

EspMapGiveMapStatus EspMapAutomapState_applyGiveMapDirect(
    EspMapGiveMapDirectResult* outResult) {
    const EspMapRuntimeView* runtime;
    EspMapGiveMapDirectResult planned;
    EspMapLine line;
    EspMapGiveMapStatus status;
    uint32_t i;
    uint32_t linesMutated = 0U;
    uint32_t spritesMutated = 0U;
    uint32_t tilesMutated = 0U;
    uint8_t revealed;
    uint8_t tileFlags;

    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (outResult == NULL) return ESP_MAP_GIVEMAP_INVALID;

    status = planGiveMapDirect(&planned);
    if (status != ESP_MAP_GIVEMAP_OK) return status;

    runtime = EspMapRuntime_view();
    if (runtime == NULL) return ESP_MAP_GIVEMAP_INVALID;

    /* Cooperative runtime: after the complete pure preflight above there is no
     * owner teardown or concurrent writer between these bounded mutations. */
    for (i = 0U; i < runtime->lineCount; ++i) {
        if (!EspMapRuntime_getLine(i, &line)) return ESP_MAP_GIVEMAP_INVALID;
        if ((line.flags & ESP_MAP_LINE_FLAG_NO_AUTOMAP) != 0U) continue;
        if (!EspMapAutomapState_getLineRevealed(i, &revealed)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if (revealed == 0U) {
            if (!EspMapAutomapState_setLineRevealed(i, 1U)) {
                return ESP_MAP_GIVEMAP_INVALID;
            }
            ++linesMutated;
        }
    }

    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        if (!EspMapAutomapState_getSpriteRevealed(i, &revealed)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if (revealed == 0U) {
            if (!EspMapAutomapState_setSpriteRevealed(i, 1U)) {
                return ESP_MAP_GIVEMAP_INVALID;
            }
            ++spritesMutated;
        }
    }

    for (i = 0U; i < ESP_MAP_STATE_TILE_COUNT; ++i) {
        if (!EspMapState_getTileFlags(i, &tileFlags)) {
            return ESP_MAP_GIVEMAP_INVALID;
        }
        if ((tileFlags & ESP_MAP_TILE_ENTRANCE) != 0U &&
            (tileFlags & ESP_MAP_TILE_VISITED) == 0U) {
            if (!EspMapState_setVisited(i, 1U)) return ESP_MAP_GIVEMAP_INVALID;
            ++tilesMutated;
        }
    }

    planned.linesMutated = (uint16_t)linesMutated;
    planned.spritesMutated = (uint16_t)spritesMutated;
    planned.tilesMutated = (uint16_t)tilesMutated;
    *outResult = planned;
    return ESP_MAP_GIVEMAP_OK;
}

EspMapGiveMapStatus EspMapAutomapState_applyGiveMapCommand(
    const EspMapEventDescriptor* descriptor,
    uint32_t commandOffset,
    EspMapGiveMapResult* outResult) {
    EspMapByteCode command;
    EspMapGiveMapDirectResult direct;
    EspMapGiveMapStatus status;
    uint32_t globalCommandIndex;

    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (descriptor == NULL || outResult == NULL) return ESP_MAP_GIVEMAP_INVALID;
    if (!EspMapAutomapState_isReady() || !EspMapState_isReady()) {
        return ESP_MAP_GIVEMAP_NOT_READY;
    }
    if (!descriptorIsCanonical(descriptor) ||
        commandOffset >= descriptor->commandCount || commandOffset > 0xffU ||
        !EspMapEvents_getCommand(descriptor, commandOffset, &command)) {
        return ESP_MAP_GIVEMAP_INVALID;
    }
    if (command.id != ESP_MAP_OPCODE_GIVEMAP) return ESP_MAP_GIVEMAP_UNSUPPORTED;

    globalCommandIndex =
        (uint32_t)descriptor->firstCommandIndex + commandOffset;
    if (globalCommandIndex > 0xffffU) return ESP_MAP_GIVEMAP_INVALID;

    status = EspMapAutomapState_applyGiveMapDirect(&direct);
    if (status != ESP_MAP_GIVEMAP_OK) return status;

    outResult->sourceEventIndex = descriptor->eventIndex;
    outResult->globalCommandIndex = (uint16_t)globalCommandIndex;
    outResult->lineTargetCount = direct.lineTargetCount;
    outResult->spriteTargetCount = direct.spriteTargetCount;
    outResult->entranceTargetCount = direct.entranceTargetCount;
    outResult->linesMutated = direct.linesMutated;
    outResult->spritesMutated = direct.spritesMutated;
    outResult->tilesMutated = direct.tilesMutated;
    outResult->sourceCommandOffset = (uint8_t)commandOffset;
    outResult->mutated =
        (uint8_t)((direct.linesMutated != 0U || direct.spritesMutated != 0U ||
                   direct.tilesMutated != 0U) ? 1U : 0U);
    outResult->legacyReturnValue = 1U;
    outResult->removeCommandIfHandled =
        (uint8_t)((command.arg2 & ESP_MAP_GIVEMAP_COMMAND_FLAG_REMOVE) != 0U ? 1U : 0U);
    return ESP_MAP_GIVEMAP_OK;
}

/* B5m-c2b3b2c1: pure preflight of the existing compact reveal owner.
 * Do not ensure, allocate or borrow a SAVE snapshot to stage discoveries. */
typedef char EspMapAutomapRevealBatch_must_be_272_bytes[
    sizeof(EspMapAutomapRevealBatch) == 272U ? 1 : -1];

static int revealMaskValid(const uint8_t* bits, uint32_t count,
                           uint32_t bytes, uint32_t* outCount) {
    uint32_t total = 0U;
    if (!bits || !outCount || count == 0U ||
        count > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_OBJECTS ||
        bytes < ((count + 7U) >> 3U) ||
        bytes > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_BYTES) return 0;
    for (uint32_t i = 0U; i < bytes * 8U; ++i) {
        if (!bitGet(bits, i)) continue;
        if (i >= count) return 0;
        ++total;
    }
    *outCount = total;
    return 1;
}

static int revealOwnerValid(uint32_t arena) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t lines, sprites;
    if (!arena || !runtime || !EspMapRuntime_isLoaded() ||
        runtime->arenaFNV1a != arena || !EspMapAutomapState_isReady() ||
        automapView.lineCount != runtime->lineCount ||
        automapView.spriteCount != runtime->mapSpriteCount ||
        automapView.lineCount > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_OBJECTS ||
        automapView.spriteCount > ESP_MAP_AUTOMAP_SNAPSHOT_MAX_OBJECTS ||
        automapView.lineBitsetBytes != ((automapView.lineCount + 7U) >> 3U) ||
        automapView.spriteBitsetBytes != ((automapView.spriteCount + 7U) >> 3U) ||
        !revealMaskValid(automapView.lineRevealedBits, automapView.lineCount,
                         automapView.lineBitsetBytes, &lines) ||
        !revealMaskValid(automapView.spriteRevealedBits, automapView.spriteCount,
                         automapView.spriteBitsetBytes, &sprites)) return 0;
    return lines == automapView.lineRevealedCount &&
        sprites == automapView.spriteRevealedCount &&
        fnv1a32(automapStorage, automapView.storageBytes) == automapView.stateFNV1a;
}

int EspMapAutomapState_beginReveal(uint32_t arena,
                                  EspMapAutomapRevealBatch* outBatch) {
    if (!outBatch) return 0;
    memset(outBatch, 0, sizeof(*outBatch));
    if (!revealOwnerValid(arena)) return 0;
    outBatch->sourceArenaFNV1a = arena;
    outBatch->lineCount = automapView.lineCount;
    outBatch->spriteCount = automapView.spriteCount;
    outBatch->baselineFNV1a = automapView.stateFNV1a;
    return 1;
}

int EspMapAutomapState_revealBatchValid(const EspMapAutomapRevealBatch* batch) {
    uint32_t ignored;
    return batch && revealOwnerValid(batch->sourceArenaFNV1a) &&
        batch->lineCount == automapView.lineCount &&
        batch->spriteCount == automapView.spriteCount &&
        batch->baselineFNV1a == automapView.stateFNV1a &&
        revealMaskValid(batch->lineBits, batch->lineCount,
                        sizeof(batch->lineBits), &ignored) &&
        revealMaskValid(batch->spriteBits, batch->spriteCount,
                        sizeof(batch->spriteBits), &ignored);
}

int EspMapAutomapState_commitReveal(
    const EspMapAutomapRevealBatch* batch,
    EspMapAutomapRevealPublish publish, void* context,
    uint16_t* outLines, uint16_t* outSprites) {
    uint16_t lines = 0U, sprites = 0U;
    if (outLines) *outLines = 0U;
    if (outSprites) *outSprites = 0U;
    if (!publish || !EspMapAutomapState_revealBatchValid(batch)) return 0;

    /* Serialized publisher owns the other transaction participants.
     * It must not change this owner or the caller-owned batch. */
    if (!publish(context)) return 0;

    uint8_t* spriteBits = automapStorage + automapView.lineBitsetBytes;
    for (uint32_t i = 0U; i < batch->lineCount; ++i) {
        if (!bitGet(batch->lineBits, i) || bitGet(automapStorage, i)) continue;
        bitSet(automapStorage, i, 1U);
        ++lines;
    }
    for (uint32_t i = 0U; i < batch->spriteCount; ++i) {
        if (!bitGet(batch->spriteBits, i) || bitGet(spriteBits, i)) continue;
        bitSet(spriteBits, i, 1U);
        ++sprites;
    }
    if (lines || sprites) {
        automapView.lineRevealedCount += lines;
        automapView.spriteRevealedCount += sprites;
        refreshFNV();
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        for (uint32_t i = 0U; i < (uint32_t)lines + sprites; ++i)
            EspRedrawAudit_event(ESP_REDRAW_REVEAL);
#endif
    }
    if (outLines) *outLines = lines;
    if (outSprites) *outSprites = sprites;
    return 1;
}
