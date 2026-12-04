#include <cassert>
#include <cstring>
#include <cstdio>
#include <initializer_list>
#include "../src/esp_audio_native_pcm.h"
struct Reader {
    unsigned calls=0, pos=0, fail=0;
    int read(uint8_t* dst,uint32_t n) {
        ++calls;
        if (calls==fail) {if(n) dst[0]=42;return 0;}
        for(uint32_t i=0;i<n;++i) dst[i]=(uint8_t)(pos++);
        return n;
    }
};
int main() {
    uint8_t wav[]={ 'R','I','F','F',40,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,
        1,0,1,0,34,86,0,0,34,86,0,0,1,0,8,0,'d','a','t','a',3,0,0,0,128,100,200,0};
    EspNativeMusicPcmWav info{};
    assert(EspNativeMusicPcm_parse(wav,sizeof(wav),sizeof(wav),&info));
    assert(info.offset==44 && info.frames==3);
    assert(EspNativeMusicPcm_parse(wav,44,sizeof(wav),&info));
    assert(!EspNativeMusicPcm_parse(wav,43,sizeof(wav),&info));
    assert(!EspNativeMusicPcm_parse(wav,47,47,&info));
    for(unsigned offset: {20U,22U,24U,28U,32U,34U,40U}) {
        uint8_t old=wav[offset];wav[offset]^=1;
        if(offset==40U) wav[offset]=5; // invalid padded size
        assert(!EspNativeMusicPcm_parse(wav,sizeof(wav),sizeof(wav),&info));
        wav[offset]=old;
    }
    uint8_t wav16[]={ 'R','I','F','F',40,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,
        1,0,1,0,34,86,0,0,68,172,0,0,2,0,16,0,'d','a','t','a',4,0,0,0,0,128,255,127};
    assert(EspNativeMusicPcm_parse(wav16,44,sizeof(wav16),&info,16));
    assert(info.frames==2 && info.offset==44);
    assert(!EspNativeMusicPcm_parse(wav16,44,sizeof(wav16),&info));
    wav16[40]=3;assert(!EspNativeMusicPcm_parse(wav16,44,sizeof(wav16),&info,16));wav16[40]=4;
    for(int v=-32768;v<=32767;++v) {
        const auto code=EspNativeMusicPcm_scale16((int16_t)v,4410,100);
        assert(code>=16 && code<=240);
        assert(EspNativeMusicPcm_scale16((int16_t)v,0,100)==128);
        assert(EspNativeMusicPcm_scale16((int16_t)v,4410,0)==128);
        if(v<32767) assert(code<=EspNativeMusicPcm_scale16((int16_t)(v+1),4410,100));
    }
    assert(EspNativeMusicPcm_scale16(-32768,4410,100)==16);
    assert(EspNativeMusicPcm_scale16(32767,4410,100)==240);
    assert(EspNativeMusicPcm_scale16(16384,4410,50)==177);
    assert(EspNativeMusicPcm_scale16(16384,4410,50,nullptr,112)==156);
    assert(EspNativeMusicPcm_scale16(32767,2205,100)==226);
    uint32_t clipped=0;
    assert(EspNativeMusicPcm_scale16(18641,4410,100,&clipped)==240 && clipped==0);
    assert(EspNativeMusicPcm_scale16(32767,4410,100,&clipped)==240 && clipped==1);
    assert(EspNativeMusicPcm_scale16(-32768,4410,100,&clipped)==16 && clipped==2);
    assert(EspNativeMusicPcm_scale16(32767,4410,0,&clipped)==128 && clipped==2);
    assert(EspNativeMusicPcm_scale16(-15323,4410,100,&clipped)==36 && clipped==2);
    assert(EspNativeMusicPcm_scale(240,0,100)==128);
    assert(EspNativeMusicPcm_scale(16,2205,100)==72);
    assert(EspNativeMusicPcm_scale(240,4410,50)==184);
    assert(EspNativeMusicPcm_scale(16,4410,0)==128);
    uint8_t ring[16];memset(ring,99,sizeof(ring));Reader a;
    assert(EspNativeMusicPcm_readFree(a,ring,16,14,5));
    assert(a.calls==2 && ring[14]==0 && ring[15]==1 && ring[0]==2 && ring[2]==4);
    for(unsigned i=3;i<14;i++) assert(ring[i]==99);
    Reader b;b.fail=2;assert(!EspNativeMusicPcm_readFree(b,ring,16,14,5));
    assert(b.calls==2);
    Reader c;assert(!EspNativeMusicPcm_readFree(c,ring,16,0,17));assert(c.calls==0);
    puts("PASS native PCM parser, fade, volume, wrap, short read");
}
