#ifndef ESP_AUDIO_NATIVE_PCM_H
#define ESP_AUDIO_NATIVE_PCM_H
#include <stdint.h>
#include <stddef.h>

/* Bounded parser for the offline-produced mono 8/16-bit 22050 Hz RIFF PCM.
 * Metadata before data is permitted within the 512-byte header budget.
 * Require one terminal data chunk, including odd RIFF padding. */
struct EspNativeMusicPcmWav { uint32_t offset, frames; };
static inline uint16_t EspNativeMusicPcm_u16(const uint8_t* p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1]<<8));
}
static inline uint32_t EspNativeMusicPcm_u32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1]<<8) |
           ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
}
static inline bool EspNativeMusicPcm_tag(const uint8_t* p,const char* s) {
    return p[0]==s[0] && p[1]==s[1] && p[2]==s[2] && p[3]==s[3];
}
static inline bool EspNativeMusicPcm_parse(const uint8_t* p,uint32_t n,
        uint32_t size,EspNativeMusicPcmWav* out,uint16_t bits=8U) {
    if ((bits!=8U && bits!=16U) || !p || !out || n<44U || n>512U || n>size ||
        !EspNativeMusicPcm_tag(p,"RIFF") || !EspNativeMusicPcm_tag(p+8,"WAVE") ||
        EspNativeMusicPcm_u32(p+4)!=size-8U) return false;
    const uint16_t align=bits/8U;
    bool fmt=false;
    uint32_t at=12U;
    for (unsigned i=0;i<24U;++i) {
        if (at>n || n-at<8U || at>size || size-at<8U) return false;
        const uint8_t* c=p+at;
        const uint32_t bytes=EspNativeMusicPcm_u32(c+4), payload=at+8U;
        if (bytes>size-payload || (bytes&1U)>size-payload-bytes) return false;
        const uint32_t padded=bytes+(bytes&1U);
        if (EspNativeMusicPcm_tag(c,"fmt ")) {
            if (fmt || bytes!=16U || n-payload<16U) return false;
            const uint8_t* f=p+payload;
            if (EspNativeMusicPcm_u16(f)!=1U || EspNativeMusicPcm_u16(f+2)!=1U ||
                EspNativeMusicPcm_u32(f+4)!=22050U || EspNativeMusicPcm_u32(f+8)!=22050U*align ||
                EspNativeMusicPcm_u16(f+12)!=align || EspNativeMusicPcm_u16(f+14)!=bits) return false;
            fmt=true;
        } else if (EspNativeMusicPcm_tag(c,"data")) {
            if (!fmt || !bytes || bytes%align || padded!=size-payload) return false;
            out->offset=payload;out->frames=bytes/align;return true;
        } else if (EspNativeMusicPcm_tag(c,"fact")) {
            return false; // canonical PCM does not carry an IMA fact count
        }
        at=payload+padded;
    }
    return false;
}
static inline uint8_t EspNativeMusicPcm_scale(uint8_t code,uint32_t frame,uint8_t volume) {
    const int32_t fade=(int32_t)(frame<4410U?frame:4410U);
    const int32_t diff=((int32_t)code-128)*fade/4410;
    return (uint8_t)(128+diff*(int32_t)volume/100);
}
/* Linear PCM16 conversion. No legacy gain divisor or soft knee. Scale
 * volume and startup fade before symmetric rounding; reserve DAC rails.
 * This is still a DAC8 output, not a 16-bit hardware mixer. */
/* Gain coefficient 196/112 = 1.75 (+4.86dB). Clamp only if rounded
 * output exceeds the reserved rails; count those samples at caller. */
static inline uint8_t EspNativeMusicPcm_scale16(int16_t sample,uint32_t frame,uint8_t volume,
        uint32_t* clipped=nullptr,uint16_t gainCodes=196U) {
    if (volume>100U || (gainCodes!=112U && gainCodes!=196U)) return 128U;
    int32_t x=sample;
    if (volume!=100U) x=x*volume/100;
    if (frame<4410U) x=x*(int32_t)frame/4410;
    const int32_t a=x<0?-x:x;
    int32_t code=(a*gainCodes+16384)/32768;
    if (code>112) {code=112;if (clipped) ++*clipped;}
    return (uint8_t)(128+(x<0?-code:code));
}
/* Only write into the caller's reserved free SPSC window. Reader returns
 * exact byte count; even if second span fails, caller MUST NOT publish wr. */
template<class Reader>
static inline bool EspNativeMusicPcm_readFree(Reader& reader,uint8_t* ring,
        uint32_t capacity,uint32_t start,uint32_t count) {
    if (!ring || !capacity || (capacity&(capacity-1U)) || !count || count>capacity) return false;
    const uint32_t offset=start&(capacity-1U);
    const uint32_t first=count<capacity-offset?count:capacity-offset;
    if (reader.read(ring+offset,first)!=(int)first) return false;
    const uint32_t second=count-first;
    return !second || reader.read(ring,second)==(int)second;
}
#endif
