#ifndef ESP_AUDIO_PDM_MIX_H
#define ESP_AUDIO_PDM_MIX_H
#include <stdint.h>
// P7h CYD listening adjustment; preserve gameplay/SFX gain; credits have a separate ceiling.
constexpr uint16_t kPdmMusicBoostPct=250U;
constexpr uint16_t kPdmCreditsBoostPct=350U;
static inline uint16_t EspPdmMix_routeGain(bool credits) {
    return credits?kPdmCreditsBoostPct:kPdmMusicBoostPct;
}
// Scale an already mixed sample to zero over a bounded end-of-track fade.
static inline int16_t EspPdmMix_fadeOut(int16_t sample,uint32_t frame,uint32_t frames) {
    if(frames<=1U||frame>=frames-1U)return 0;
    return (int16_t)((int64_t)sample*(frames-1U-frame)/(frames-1U));
}
static inline uint32_t EspPdmMix_abs(int16_t sample) {
    return (uint32_t)(sample<0?-(int32_t)sample:sample);
}
// Finite title: last padded data block plus a complete DMA reserve of zeros.
static inline bool EspPdmMix_titleDrained(uint32_t source,uint32_t submitted,
        uint32_t block,uint32_t dmaCount) {
    if(!source||!block||!dmaCount)return false;
    const uint64_t dataBlocks=((uint64_t)source+block-1U)/block;
    return (uint64_t)submitted>=(dataBlocks+dmaCount)*block;
}
static inline int16_t EspPdmMix_get(const uint8_t* p) {
    return (int16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));
}
static inline void EspPdmMix_put(uint8_t* p,int16_t sample) {
    const uint16_t u=(uint16_t)sample;
    p[0]=(uint8_t)u;p[1]=(uint8_t)(u>>8);
}
static inline int16_t EspPdmMix_music(int16_t sample,uint32_t frame,uint8_t volume) {
    if(volume>100U)return 0;
    int32_t x=sample;
    if(volume!=100U)x=x*volume/100;
    if(frame<2205U)x=x*(int32_t)frame/2205;
    return (int16_t)x;
}
// Optional track gain, monotonic soft knee before user volume/fade. Unity
// is bit exact and SFX never pass here. Products fit signed 32 bits at <=350%.
static inline int16_t EspPdmMix_musicGain(int16_t sample,uint32_t frame,uint8_t volume,
        uint16_t gainPct,uint32_t* limited) {
    if(gainPct==100U)return EspPdmMix_music(sample,frame,volume);
    if(gainPct>kPdmCreditsBoostPct||volume>100U)return 0;
    int32_t x=(int32_t)sample*gainPct/100;
    const bool neg=x<0;
    uint32_t mag=(uint32_t)(neg?-x:x);
    constexpr uint32_t knee=24576U,span=8191U;
    if(mag>knee) {
        const uint32_t over=mag-knee;
        mag=knee+over*span/(over+span);
        if(limited)++*limited;
    }
    return EspPdmMix_music((int16_t)(neg?-(int32_t)mag:(int32_t)mag),frame,volume);
}
static inline int16_t EspPdmMix_add(int16_t music,int16_t sfx,uint16_t divisor,uint32_t* clipped) {
    if(!divisor)return music;
    int32_t sum=(int32_t)music+(int32_t)sfx*256/divisor;
    if(sum>32767){sum=32767;if(clipped)++*clipped;}
    if(sum<-32768){sum=-32768;if(clipped)++*clipped;}
    return (int16_t)sum;
}
/* ESP32 legacy 16-bit mono TX FIFO reverses adjacent samples.
 * Keep pairs inside a single aligned DMA block. No conversion loss. */
static inline void EspPdmMix_monoPairs(uint8_t* block,uint32_t frames) {
    for(uint32_t i=0;i+1U<frames;i+=2U) {
        const int16_t a=EspPdmMix_get(block+i*2U);
        const int16_t b=EspPdmMix_get(block+(i+1U)*2U);
        EspPdmMix_put(block+i*2U,b);
        EspPdmMix_put(block+(i+1U)*2U,a);
    }
}
static inline void EspPdmMix_stereo(uint8_t* block,uint32_t frames) {
    for(uint32_t i=frames;i>0U;--i) {
        const uint32_t n=i-1U;
        const int16_t v=EspPdmMix_get(block+n*2U);
        EspPdmMix_put(block+n*4U,v);EspPdmMix_put(block+n*4U+2U,v);
    }
}
#endif
