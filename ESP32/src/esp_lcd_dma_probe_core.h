#pragma once
#include <stdint.h>
#include "platform_video_config.h"

namespace EspLcdDmaCore {
static_assert(DOOMRPG_LOGICAL_WIDTH == 160 && DOOMRPG_LOGICAL_HEIGHT == 120 &&
              DOOMRPG_PHYSICAL_WIDTH == 320 && DOOMRPG_PHYSICAL_HEIGHT == 240 &&
              DOOMRPG_INTEGER_SCALE == 2, "classic CYD only");
constexpr unsigned kWordsPerPair = 320;
constexpr unsigned kPairBytes = kWordsPerPair * sizeof(uint32_t);
constexpr unsigned kBufferBytes = 2 * kPairBytes;
constexpr unsigned kWireBytes = 153600;

enum class Mode { Batch2, Pipeline1 };
struct Stats {
    uint32_t prepareUs = 0, overlapPrepareUs = 0, queueUs = 0, waitUs = 0, workUs = 0;
    unsigned submitted = 0, completed = 0, bytes = 0;
};

inline uint32_t clockHz(uint32_t apb, uint32_t reg) {
    return (reg & 0x80000000u) ? apb :
        apb / ((((reg >> 18) & 0x1fffu) + 1u) *
               (((reg >> 12) & 0x3fu) + 1u));
}

inline void preparePair(const uint16_t* source, uint32_t* dest) {
    for (unsigned x = 0; x < 160; ++x) {
        const uint32_t c = source[x];
        const uint32_t b = ((c & 255u) << 8) | (c >> 8);
        const uint32_t packed = b | (b << 16);
        dest[x] = packed;
        dest[x + 160] = packed;
    }
}

/* One in-flight descriptor. Transport queue(false) means nothing accepted;
 * drain returns only after ownership is recovered, false if recovered late.
 * A transport unable to establish ownership MUST NOT return from drain.
 * In pipeline mode only the other 1280B half may be written before drain.
 * The caller owns LCD window, CS and memory until this function returns. */
template<class Transport, class Clock, class Work>
bool runWithWork(Transport& bus, Clock now, const uint16_t* fb, uint32_t* buffer,
                 Mode mode, Stats& s, Work work) {
    s = Stats{};
    if (!fb || !buffer || (reinterpret_cast<uintptr_t>(buffer) & 3u) ||
        (mode != Mode::Batch2 && mode != Mode::Pipeline1)) return false;
    const bool pipeline = mode == Mode::Pipeline1;
    const unsigned rows = pipeline ? 1u : 2u;
    bool pending = false;
    unsigned slot = 0;
    for (unsigned y = 0; y < 120; y += rows) {
        uint32_t* const dest = buffer + (pipeline ? slot*kWordsPerPair : 0u);
        uint32_t t = now();
        for (unsigned i = 0; i < rows; ++i)
            preparePair(fb + (y+i)*160, dest + i*kWordsPerPair);
        const uint32_t prep = now()-t;
        s.prepareUs += prep;
        if (pending) {
            s.overlapPrepareUs += prep; // descriptor outstanding, not proven on-wire overlap
            t = now();
            const bool ok = bus.drain();
            s.waitUs += now()-t;
            ++s.completed;
            s.bytes += rows*kPairBytes;
            pending = false;
            if (!ok) return false;
        }
        t = now();
        const bool ok = bus.queue(dest, rows*kPairBytes);
        s.queueUs += now()-t;
        if (!ok) return false;
        ++s.submitted;
        pending = true;
        // The last descriptor is accepted, immutable and still owned by DMA.
        // Work never accesses framebuffer, LCD, descriptor or DMA buffer.
        // Even a work failure MUST be reported later, not bypass drain.
        if (y + rows == 120u) {
            t = now();
            work();
            s.workUs = now()-t;
        }
        if (!pipeline) {
            t = now();
            const bool done = bus.drain();
            s.waitUs += now()-t;
            ++s.completed;
            s.bytes += rows*kPairBytes;
            pending = false;
            if (!done) return false;
        }
        slot ^= 1u;
    }
    if (pending) {
        const uint32_t t = now();
        const bool ok = bus.drain();
        s.waitUs += now()-t;
        ++s.completed;
        s.bytes += rows*kPairBytes;
        if (!ok) return false;
    }
    return s.bytes == kWireBytes && s.submitted == s.completed;
}
template<class Transport, class Clock>
bool run(Transport& bus, Clock now, const uint16_t* fb, uint32_t* buffer,
         Mode mode, Stats& s) {
    return runWithWork(bus, now, fb, buffer, mode, s, [](){});
}
} // namespace EspLcdDmaCore
