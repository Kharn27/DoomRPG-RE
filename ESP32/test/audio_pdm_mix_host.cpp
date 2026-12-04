#include <cassert>
#include <cstdint>
#include <cstdio>
#include "../src/esp_audio_pdm_mix.h"
int main(){
 uint8_t b[24]={};
 for(int v=-32768;v<=32767;++v){
   EspPdmMix_put(b,(int16_t)v);assert(EspPdmMix_get(b)==v);
   assert(EspPdmMix_music((int16_t)v,2205,100)==v);
   assert(EspPdmMix_music((int16_t)v,0,100)==0);
   assert(EspPdmMix_music((int16_t)v,2205,0)==0);
 }
 uint32_t clip=0;
 assert(EspPdmMix_add(32000,30000,512,&clip)==32767&&clip==1);
 assert(EspPdmMix_add(-32000,-30000,512,&clip)==-32768&&clip==2);
 assert(EspPdmMix_add(0,1000,512,&clip)==500&&clip==2);
 assert(EspPdmMix_add(100,0,112,&clip)==100&&clip==2);
 assert(EspPdmMix_music(-10000,2205,50)==-5000);
 const int16_t expected[6]={-32768,-1,0,1,12345,32767};
 for(unsigned i=0;i<6;++i)EspPdmMix_put(b+i*2,expected[i]);
 EspPdmMix_stereo(b,6);
 for(unsigned i=0;i<6;++i){assert(EspPdmMix_get(b+i*4)==expected[i]);assert(EspPdmMix_get(b+i*4+2)==expected[i]);}
 for(unsigned i=0;i<6;++i)EspPdmMix_put(b+i*2,expected[i]);
 EspPdmMix_monoPairs(b,6);
 for(unsigned i=0;i<6;++i)assert(EspPdmMix_get(b+i*2)==expected[i^1U]);
 EspPdmMix_monoPairs(b,6);
 for(unsigned i=0;i<6;++i)assert(EspPdmMix_get(b+i*2)==expected[i]);
 puts("PASS PDM PCM16 unity, fade, saturation, stereo expansion and mono FIFO pair ordering");
}
