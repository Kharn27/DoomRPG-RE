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
 assert(EspPdmMix_routeGain(false)==250U&&EspPdmMix_routeGain(true)==350U);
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
 for(uint16_t gain: {200U,250U,300U,350U}) {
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
 // P9d: real in-place scratch contract, no new buffer in production.
 alignas(int32_t) uint8_t scratch[2041];
 const unsigned n=480;
 uint32_t limitedMix=0,overRange=0,unexpected=0;
 for(unsigned i=0;i<sizeof scratch;++i)scratch[i]=0xA5;
 for(unsigned i=0;i<n;++i)EspPdmMix_put(scratch+2*i,(int16_t)(i%2?-30000:30000));
 EspPdmMix_widen(scratch,n);
 for(unsigned i=0;i<n;++i){
   const int sign=i%2?-1:1;
   assert(EspPdmMix_wideGet(scratch+4*i)==sign*30000);
   EspPdmMix_accumulate(scratch+4*i,(int16_t)(sign*10000),256);
   EspPdmMix_accumulate(scratch+4*i,(int16_t)(-sign*12000),256);
   assert(EspPdmMix_wideGet(scratch+4*i)==sign*28000);
 }
 EspPdmMix_finish(scratch,n,&limitedMix,&overRange,&unexpected);
 for(unsigned i=0;i<n;++i)assert(EspPdmMix_get(scratch+2*i)==(i%2?-28000:28000));
 for(unsigned i=4*n;i<sizeof scratch;++i)assert(scratch[i]==0xA5);
 assert(limitedMix==0&&overRange==0&&unexpected==0);
 // Permutations and integer gain truncation including negative and zero divisor.
 const int16_t voices[3]={20000,-24000,3000};
 const unsigned order[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
 for(const auto& indices:order){
   EspPdmMix_put(scratch,30000);EspPdmMix_widen(scratch,1);
   for(auto i:indices)EspPdmMix_accumulate(scratch,voices[i],512);
   EspPdmMix_accumulate(scratch,32767,0);
   assert(EspPdmMix_wideGet(scratch)==29500);
   EspPdmMix_finish(scratch,1,&limitedMix,&overRange,&unexpected);
   assert(EspPdmMix_get(scratch)==29500);
 }
 for(int v=-31744;v<=31744;++v)
   assert(EspPdmMix_limit(v,&limitedMix,&overRange,&unexpected)==v);
 assert(!limitedMix&&!overRange&&!unexpected);
 // Standalone production music is unchanged by the final knee, including fade.
 for(int v=-32768;v<=32767;++v){
   const int16_t y=EspPdmMix_musicGain((int16_t)v,2205,100,kPdmMusicBoostPct,nullptr);
   assert(EspPdmMix_limit(y,nullptr,nullptr,nullptr)==y);
 }
 int last=31744;
 for(int v=31745;v<=200000;++v){
   const int y=EspPdmMix_limit(v,&limitedMix,&overRange,&unexpected);
   assert(y>=last&&y<32767&&EspPdmMix_limit(-v,nullptr,nullptr,nullptr)==-y);
   last=y;
 }
 assert(limitedMix==200000U-31744U&&overRange==200000U-32767U&&!unexpected);
 assert(EspPdmMix_limit(INT32_MAX,nullptr,nullptr,nullptr)==32766);
 assert(EspPdmMix_limit(INT32_MIN,nullptr,nullptr,nullptr)==-32766);
 EspPdmMix_put(scratch,-32768);EspPdmMix_widen(scratch,1);
 for(unsigned i=0;i<3;++i)EspPdmMix_accumulate(scratch,-32768,1);
 assert(EspPdmMix_wideGet(scratch)==-32768-3*8388608);
 EspPdmMix_finish(scratch,1,nullptr,nullptr,&unexpected);
 assert(EspPdmMix_get(scratch)==-32766&&!unexpected);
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
