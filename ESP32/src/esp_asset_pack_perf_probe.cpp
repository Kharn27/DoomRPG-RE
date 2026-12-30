#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <esp_timer.h>
#if defined(ARDUINO_ARCH_ESP32)
#include <esp_heap_caps.h>
#endif

#include "esp_asset_pack.h"
#include "esp_asset_pack_io_probe.h"
#include "doomrpg_log.h"
#include "esp_player_view_state.h"
#include "esp_native_transition_presentation.h"

namespace {

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
constexpr uint32_t kReportLogicalCallThreshold = 64U;

struct PakIoSample {
    uint32_t logicalCalls;
    uint64_t logicalMicros;
    uint32_t maxLogicalMicros;
};

PakIoSample ioSample = {};
bool physicalBaselineValid = false;
uint32_t baselinePhysicalReads = 0U;
uint32_t baselinePhysicalBytes = 0U;

#endif

uint32_t elapsedMicros(int64_t start, int64_t end)
{
    if (end <= start) {
        return 0U;
    }
    const uint64_t delta = (uint64_t)(end - start);
    return delta > UINT32_MAX ? UINT32_MAX : (uint32_t)delta;
}

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
void resetIoSample()
{
    memset(&ioSample, 0, sizeof(ioSample));
}

void invalidatePhysicalBaseline()
{
    physicalBaselineValid = false;
    baselinePhysicalReads = 0U;
    baselinePhysicalBytes = 0U;
}

void capturePhysicalBaseline()
{
    EspAssetPackResidentStats stats = {};
    if (!EspAssetPack_isResident()) {
        invalidatePhysicalBaseline();
        return;
    }
    EspAssetPack_residentGetStats(&stats);
    baselinePhysicalReads = stats.physicalReads;
    baselinePhysicalBytes = stats.physicalBytes;
    physicalBaselineValid = true;
}

void reportIoSample(const char* reason)
{
    EspAssetPackResidentStats stats = {};
    uint32_t physicalReads = 0U;
    uint32_t physicalBytes = 0U;

    if (ioSample.logicalCalls == 0U) {
        return;
    }

    if (EspAssetPack_isResident()) {
        EspAssetPack_residentGetStats(&stats);
        if (physicalBaselineValid) {
            physicalReads = stats.physicalReads >= baselinePhysicalReads
                                ? stats.physicalReads - baselinePhysicalReads
                                : 0U;
            physicalBytes = stats.physicalBytes >= baselinePhysicalBytes
                                ? stats.physicalBytes - baselinePhysicalBytes
                                : 0U;
        }
        baselinePhysicalReads = stats.physicalReads;
        baselinePhysicalBytes = stats.physicalBytes;
        physicalBaselineValid = true;
    }
    else {
        invalidatePhysicalBaseline();
    }

    const uint64_t avgLogical =
        ioSample.logicalMicros / (uint64_t)ioSample.logicalCalls;

    DRPG_LOGT("[PAKIO] SAMPLE reason=%s backing=%s logical=%u totalUs=%lluus avgUs=%lluus maxUs=%uus physicalReads=%u physicalBytes=%u resident=%u\n",
           reason != nullptr ? reason : "threshold",
           EspAssetPack_isMapFlashActive() ? "raw-flash" : "sd",
           (unsigned int)ioSample.logicalCalls,
           (unsigned long long)ioSample.logicalMicros,
           (unsigned long long)avgLogical,
           (unsigned int)ioSample.maxLogicalMicros,
           (unsigned int)physicalReads,
           (unsigned int)physicalBytes,
           (unsigned int)EspAssetPack_isResident());
    resetIoSample();
}
#endif

} // namespace

extern "C" {

int EspAssetPack_residentBeginBase(uint32_t admissionHeap8);

/* ARCH-RC18: public transaction, no GNU ld interposition. */
int EspAssetPack_residentBegin(void)
{
    /* Budget before map-flash preparation can release the SD font file.
     * That transient free space is needed again by lazy gameplay/HUD. */
#if defined(ARDUINO_ARCH_ESP32)
    const uint32_t admissionHeap8 = heap_caps_get_free_size(MALLOC_CAP_8BIT);
#else
    const uint32_t admissionHeap8 = UINT32_MAX;
#endif
    const EspPlayerViewState* view = EspPlayerView_view();
    const int64_t prepareStart = esp_timer_get_time();
    const int deferredFlash = EspNativeTransitionPresentation_isFlashDeferred();
    if (deferredFlash) {
        /* Same between-chunk heartbeat as CHANGEMAP, without moving
         * the existing residentBegin ownership and staging boundary. */
        EspAssetPack_mapFlashSetProgressCallback(
            EspNativeTransitionPresentation_progress);
    }
    const int prepared = view != nullptr && view->active == 1U &&
                         EspAssetPack_mapFlashPrepare(view->targetMapId);
    if (deferredFlash) {
        EspAssetPack_mapFlashSetProgressCallback(NULL);
        if (prepared) {
            /* REUSE HIT has no chunks; skip immediately to the real boundary. */
            EspNativeTransitionPresentation_flashReady();
        }
    }
    if (!prepared) {
        DRPG_LOGE("[MAPFLASH] ARM failed view=%u map=%u residentBegin=blocked\n",
               view != nullptr ? (unsigned int)view->active : 0U,
               view != nullptr ? (unsigned int)view->targetMapId : 0U);
        return 0;
    }
    const uint32_t prepareUs =
        elapsedMicros(prepareStart, esp_timer_get_time());

    const int result = EspAssetPack_residentBeginBase(admissionHeap8);
    if (!result) {
        DRPG_LOGE("[MAPFLASH] ARM failed map=%u reason=resident-cache-begin\n",
               (unsigned int)view->targetMapId);
        EspAssetPack_mapFlashDeactivate();
        return 0;
    }

    EspAssetPackMapFlashStats flash = {};
    EspAssetPack_mapFlashGetStats(&flash);
    DRPG_LOGI("[MAPFLASH] ARM map=%u active=%u verified=%u reused=%u staged=%u metadata=%u prepareUs=%u buildUs=%u resident=1\n",
           (unsigned int)flash.currentMapId,
           (unsigned int)flash.active,
           (unsigned int)flash.verified,
           (unsigned int)flash.reused,
           (unsigned int)flash.stagedBytes,
           (unsigned int)flash.metadataBytes,
           (unsigned int)prepareUs,
           (unsigned int)flash.buildMicros);
    return 1;
}

/* Native logical read observer: the public readRange entry owns pairing,
 * regardless of the core's early return. This does not mutate PAK data. */
int64_t EspAssetPackIoProbe_beforeReadRange(void)
{
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    if (EspAssetPack_isResident() && !physicalBaselineValid) {
        capturePhysicalBaseline();
    }
    return esp_timer_get_time();
#else
    return 0LL;
#endif
}

void EspAssetPackIoProbe_afterReadRange(int64_t start)
{
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    const uint32_t duration = elapsedMicros(start, esp_timer_get_time());
    ++ioSample.logicalCalls;
    ioSample.logicalMicros += duration;
    if (duration > ioSample.maxLogicalMicros) {
        ioSample.maxLogicalMicros = duration;
    }
    if (ioSample.logicalCalls >= kReportLogicalCallThreshold) {
        reportIoSample("threshold");
    }
#else
    (void)start;
#endif
}

/* These functions are invoked explicitly from the PAK owner; unlike the
 * former linker interposition, the ordering is visible to the compiler.
 * Keep the TRACE behavior exactly as it was; no new resident-cache owner. */
void EspAssetPackIoProbe_beforeResidentStatsReset(void)
{
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    reportIoSample("resident-reset");
#endif
}

void EspAssetPackIoProbe_afterResidentStatsReset(void)
{
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    invalidatePhysicalBaseline();
#endif
}

void EspAssetPackIoProbe_beforeResidentEnd(void)
{
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    reportIoSample("resident-end");
    invalidatePhysicalBaseline();
#endif
}

} // extern "C"
