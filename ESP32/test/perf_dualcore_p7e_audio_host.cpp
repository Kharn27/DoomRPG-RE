#include "../src/esp_perf_dualcore_audio.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <initializer_list>
int main() {
    const uint32_t floor=ESP_AUDIO_MUSIC_POST_MIN_HEAP8;
    const uint32_t largest=ESP_AUDIO_MUSIC_POST_MIN_LARGEST8;
    assert(!p7AudioCanAdmit(floor+3071,largest+3072));
    assert(!p7AudioCanAdmit(floor+3072,largest+3071));
    assert(p7AudioCanAdmit(floor+3072,largest+3072));
    assert(p7AudioCanAdmit(50020,34804));
    assert(!p7AudioPostAdmit(floor+1023,largest));
    assert(!p7AudioPostAdmit(floor+1024,largest-1));
    assert(p7AudioPostAdmit(floor+1024,largest));
    assert(!p7AudioCanPrefetch(P7_AUDIO_MIN_QUEUED-1,0,0,2041));
    assert(p7AudioCanPrefetch(P7_AUDIO_MIN_QUEUED,1,0,2041));
    assert(!p7AudioCanPrefetch(16384,2,0,2041));
    assert(!p7AudioCanPrefetch(16385,0,0,2041));
    assert(!p7AudioCanPrefetch(16384,0,2041,2041));
    uint8_t raw[1024]={}, out[2041]={}, reference[2041]={};
    for (unsigned i=4;i<sizeof(raw);++i) raw[i]=(uint8_t)(i*37U);
    for (uint16_t size: {uint16_t(8),uint16_t(1024)}) {
        for (uint16_t gain: {uint16_t(14),uint16_t(15),uint16_t(32),uint16_t(33)}) {
            for (uint32_t fade: {0U,4409U,4410U,50000U}) {
                P7AudioDecodeJob job={};
                job.blockBytes=size; job.samples=1U+2U*(size-4U);
                job.gainDiv=gain; job.fadeFrame=fade;
                EspEntranceAdpcmDecodeStats stats={};
                p7AudioDecode(job,raw,out);
                assert(job.ok && EspEntranceAdpcm_decodeBlockObservedGain(
                    raw,size,job.samples,reference,sizeof(reference),fade,gain,&stats));
                assert(memcmp(out,reference,job.samples)==0);
                assert(p7AudioSameStats(job.stats,stats));
                assert(p7AudioHash(out,job.samples)==p7AudioHash(reference,job.samples));
            }
        }
    }
    P7AudioDecodeJob invalid={};
    invalid.blockBytes=1024; invalid.samples=2041; invalid.gainDiv=15;
    raw[2]=89; p7AudioDecode(invalid,raw,out); assert(!invalid.ok);
    puts("P7e PASS: bounded admission/prefetch, exact decoded bytes and stats, invalid input");
}
