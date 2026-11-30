#ifndef ESP_PERF_DUALCORE_AUDIO_H
#define ESP_PERF_DUALCORE_AUDIO_H
#include "esp_audio_entrance_adpcm.h"
#include "esp_audio_entrance_heap_guard.h"

enum : uint32_t {
    P7_AUDIO_STACK_BYTES=2048U,
    P7_AUDIO_ADMIT_HEADROOM=3072U,
    P7_AUDIO_POST_HEADROOM=1024U,
    P7_AUDIO_MIN_QUEUED=8192U+2U*2041U
};
/* No change to audio's own pre/post-ring admission. Check the extra task
 * before allocation and verify the actual post-allocation reserve. */
static inline bool p7AudioCanAdmit(uint32_t heap8,uint32_t largest8) {
    return heap8>=ESP_AUDIO_MUSIC_POST_MIN_HEAP8+P7_AUDIO_ADMIT_HEADROOM &&
           largest8>=ESP_AUDIO_MUSIC_POST_MIN_LARGEST8+P7_AUDIO_ADMIT_HEADROOM;
}
static inline bool p7AudioPostAdmit(uint32_t heap8,uint32_t largest8) {
    return heap8>=ESP_AUDIO_MUSIC_POST_MIN_HEAP8+P7_AUDIO_POST_HEADROOM &&
           largest8>=ESP_AUDIO_MUSIC_POST_MIN_LARGEST8;
}
static inline bool p7AudioCanPrefetch(uint32_t q,uint32_t readsThisPump,
                                      uint32_t produced,uint32_t total) {
    return q>=P7_AUDIO_MIN_QUEUED && q<=16384U &&
           readsThisPump<2U && produced<total;
}
struct P7AudioDecodeJob {
    uint16_t blockBytes,samples,gainDiv;
    uint8_t core,ok;
    uint32_t fadeFrame,workUs;
    int64_t dispatchUs;
    EspEntranceAdpcmDecodeStats stats;
};
static inline void p7AudioDecode(P7AudioDecodeJob& job,const uint8_t* raw,
                                 uint8_t* decoded) {
    job.ok=(uint8_t)EspEntranceAdpcm_decodeBlockObservedGain(
        raw,job.blockBytes,job.samples,decoded,2041U,job.fadeFrame,
        job.gainDiv,&job.stats);
}
static inline uint32_t p7AudioHash(const uint8_t* p,uint32_t n) {
    uint32_t h=2166136261U;
    for (uint32_t i=0;i<n;++i) h=(h^p[i])*16777619U;
    return h;
}
static inline bool p7AudioSameStats(const EspEntranceAdpcmDecodeStats& a,
                                    const EspEntranceAdpcmDecodeStats& b) {
    return a.minPcm==b.minPcm && a.maxPcm==b.maxPcm &&
           a.nonZeroPcm==b.nonZeroPcm && a.gainLimited==b.gainLimited;
}
#endif
