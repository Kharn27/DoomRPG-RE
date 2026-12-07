#include <cassert>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include "../src/esp_audio_pdm_mix.h"
#include "../src/esp_audio_pdm_budget.h"
int main(){
 assert(EspPdmMix_abs(-32768)==32768U&&EspPdmMix_abs(32767)==32767U);
 assert(!EspPdmMix_titleDrained(481,480*17,480,16));
 assert(EspPdmMix_titleDrained(481,480*18,480,16));
 assert(!EspPdmMix_titleDrained(480,480*16,480,16));
 assert(EspPdmMix_titleDrained(480,480*17,480,16));
 assert(!EspPdmMix_titleDrained(0,480*18,480,16));
 assert(!EspPdmMix_titleDrained(100,480*18,0,16));
 assert(!EspPdmMix_titleDrained(UINT32_MAX,UINT32_MAX,480,18));
 assert(EspPdmBudget_count(63808)==16);
 assert(EspPdmBudget_count(65535)==16);
 assert(EspPdmBudget_count(65536)==18);
 assert(EspPdmBudget_count(65812)==18);
 assert(EspPdmBudget_smaller(18)==16&&EspPdmBudget_smaller(16)==14);
 assert(EspPdmBudget_smaller(14)==12&&EspPdmBudget_smaller(12)==0);
 for(uint32_t count: {12U,14U,16U,18U}) {
   uint32_t c=0;
   for(uint32_t n=0;n<40;++n)c=EspPdmBudget_credit(c,count,false);
   assert(c==count-1U);
   assert(EspPdmBudget_credit(0,count,true)==count-1U);
   assert(!EspPdmBudget_urgent(count/2U-1U,count));
   assert(EspPdmBudget_urgent(count/2U,count));
   assert(EspPdmBudget_limit(count,false)==8U);
   assert(EspPdmBudget_limit(count,true)==count-1U);
 }
 assert(EspPdmBudget_us(false)==12000U&&EspPdmBudget_us(true)==24000U);
 uint8_t b[24]={};
 for(int v=-32768;v<=32767;++v){
   EspPdmMix_put(b,(int16_t)v);assert(EspPdmMix_get(b)==v);
   assert(EspPdmMix_music((int16_t)v,2205,100)==v);
   assert(EspPdmMix_music((int16_t)v,0,100)==0);
   assert(EspPdmMix_music((int16_t)v,2205,0)==0);
 }
 assert(kPdmMusicBoostPct==250U);
 assert(EspPdmMix_routeGain(false)==250U&&EspPdmMix_routeGain(true)==400U);
 for(int v: {-32768,-12345,0,12345,32767}){
   assert(EspPdmMix_fadeOut((int16_t)v,0,960)==v);
   assert(EspPdmMix_fadeOut((int16_t)v,959,960)==0);
   assert(EspPdmMix_fadeOut((int16_t)v,960,960)==0);
   assert(EspPdmMix_fadeOut((int16_t)v,0,0)==0);
   uint32_t last=EspPdmMix_abs((int16_t)v);
   for(unsigned i=1;i<960;++i){
     int16_t s=EspPdmMix_fadeOut((int16_t)v,i,960);
     assert(EspPdmMix_abs(s)<=last&&(s==0||(s<0)==(v<0)));
     last=EspPdmMix_abs(s);
   }
 }
 uint32_t limited=0;
 assert(EspPdmMix_musicGain(6046,2205,100,300,&limited)==18138);
 assert(EspPdmMix_musicGain(-12158,2205,100,200,&limited)==-24316);
 assert(limited==0);
 const int boosted=EspPdmMix_musicGain(12158,2205,100,kPdmMusicBoostPct,&limited);
 assert(boosted==27978&&limited==1);
 assert(EspPdmMix_musicGain(12158,2205,100,300,nullptr)>boosted);
 assert(EspPdmMix_musicGain(-12158,2205,100,kPdmMusicBoostPct,nullptr)==-boosted);
 for(uint16_t gain: {200U,250U,300U,400U}) {
   int last=-32768;
   for(int v=-32768;v<=32767;++v){
     int y=EspPdmMix_musicGain((int16_t)v,2205,100,gain,&limited);
     assert(y>=last&&y>=-32767&&y<=32767);last=y;
     assert(EspPdmMix_musicGain((int16_t)v,2205,0,gain,nullptr)==0);
     assert(EspPdmMix_musicGain((int16_t)v,0,100,gain,nullptr)==0);
     assert(EspPdmMix_musicGain((int16_t)v,2205,100,100,nullptr)==v);
   }
 }
 assert(limited>0);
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
