#!/usr/bin/env python3
"""#427: real refill body with deterministic File/decoder mocks and ring probes."""
from pathlib import Path
import tempfile
import subprocess

root=Path(__file__).resolve().parents[1]
s=(root/"src/esp_audio_entrance_music.cpp").read_text()
assert s.count("static File musicFile;")==1
assert s.count("ring=(uint8_t*)heap_caps_malloc(")==1
assert "static bool activeSfxOnly;" in s
assert 'activeSfxOnly=allowSfxOnly && gameplayTrack==ESP_AUDIO_LOADING_TRACK_DEFERRED;' in s
assert s.count("if (!allowSfxOnly) return;")==2
assert 'source=midpoint-ring file=CLOSED' in s
assert '(!fileOpen && !activeSfxOnly)' in s
assert '(fileOpen || activeSfxOnly)' in s
assert "gameplayActive && sdReady && view && !statsAudioOwner" in s
assert 'if ((!configuredGameplay && !intro && !menu) || !soundOn ||' in s
assert 'if (!EspAssetPack_musicSdSafe()) return;' in s
assert 'ESP_NATIVE_AUDIO_STOP_ALL_FLAG' in s
assert 'activeSfxOnly=false;' in s[s.index("static void closeMusic("):s.index("static bool refill(")]
pre=s[s.index("int EspEntranceMusic_prestartGameplayBeforeFirstFrame("):s.index("void EspEntranceMusic_syncIdleOutput(")]
assert "reason=unknown_track" not in pre
assert "EspEntranceMusic_service(true,true);" in pre
start=s.index("static bool refill() {")
refill=s[start:s.index("/* SFX-P1:",start)]
assert "EspEntranceAdpcm_decodeBlockRingObservedGain(" in refill
assert "wav.samplesPerBlock,ring,kRingCapacity,kRingCapacity-q,start," in refill
assert "musicDecode->decoded" not in s
assert refill.index("EspEntranceAdpcm_decodeBlockRingObservedGain(")<refill.index("const uint8_t volume=")<refill.index("__atomic_store_n(&wr,start+samples,__ATOMIC_RELEASE)")
assert "if (!musicDecode)" in refill
assert "static uint8_t raw[kMaxBlockBytes]" not in s
assert "static uint8_t decoded[kMaxBlockSamples]" not in s
workspace=s[s.index("struct MusicDecodeWorkspace {"):s.index("static File musicFile;")]
close=s[s.index("static void closeMusic("):s.index("static bool refill(")]
assert close.index("heap_caps_free(ring)") < close.index("releaseMusicDecode();")
begin=s[s.index("static void begin("):s.index("} // namespace")]
assert begin.index("if (!activeSfxOnly && !acquireMusicDecode())") < begin.index("ring=(uint8_t*)heap_caps_malloc(") < begin.index("const uint32_t postRingHeap8=")
assert 'closeMusic("FAIL-DECODE-WORKSPACE");' in begin
assert "musicDecode" in s[s.index("int EspEntranceMusic_cydTestIdle("):]
prefix=r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
constexpr uint32_t kMaxBlockBytes=1024;
constexpr uint32_t kRingCapacity=16384,kRingMask=16383,kMaxBlockSamples=2041,kHashFrames=4096,kFnvBasis=2166136261U,kPlay=3;
static uint8_t bytes[kRingCapacity],*ring=bytes;
constexpr int MALLOC_CAP_INTERNAL=1,MALLOC_CAP_8BIT=2;
static unsigned allocs=0,frees=0;
static bool failAlloc=false;
static void* heap_caps_malloc(size_t n,int caps){
 assert(caps==(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
 if(failAlloc)return nullptr;
 ++allocs;return std::malloc(n);
}
static void heap_caps_free(void* p){assert(p);++frees;std::free(p);}
static uint32_t rd,wr,phase=kPlay,loops,reads,blocksRead,producedInLoop,maxReadUs,slowReadCount,pcmNonZero,gainLimited,producedDacMin=255,producedDacMax,producedNonMid,producedFrames,publishedPrefixFnv=kFnvBasis,lastMusicPublishMs,maxMusicPublishGapMs,publishGapsOver500Ms;
static int16_t pcmMin=32767,pcmMax=-32768;
static bool activeSfxOnly=true,fileOpen=false,activeMenuTrack=false;
static int activeGameplayTrack=0;
static uint8_t volume=100;
static const char* failure="none";
static struct {uint32_t samplesPerBlock=2041,sampleFrames=4082,dataOffset=44,dataBytes=2048,blockAlign=1024;} wav;
struct EspEntranceAdpcmDecodeStats {int16_t minPcm,maxPcm;uint32_t nonZeroPcm,gainLimited;};
static unsigned fileCalls=0,decodeCalls=0;
static struct { bool seek(uint32_t){++fileCalls;return true;} int read(uint8_t*,uint32_t n){++fileCalls;return (int)n;} } musicFile;
static uint32_t queued(){return wr-rd;}
static int64_t esp_timer_get_time(){return 10;}
static uint32_t millis(){return 123;}
static uint16_t activeGainDiv(){return 15;}
static const char* activeTrackName(){return "TEST";}
static int EspEntranceAdpcm_u16(const uint8_t*){return 0;}
static bool EspEntranceAdpcm_decodeBlockRingObservedGain(const uint8_t*,uint32_t,uint32_t n,uint8_t* d,uint32_t cap,uint32_t freeFrames,uint32_t start,uint32_t,uint16_t,EspEntranceAdpcmDecodeStats* st){++decodeCalls;assert(cap==kRingCapacity&&freeFrames>=n&&start==wr);for(uint32_t i=0;i<n;++i)d[(start+i)&(cap-1)]=150;st->minPcm=0;st->maxPcm=1;return true;}
static uint8_t EspNativeAudioIntent_musicVolumePercent(){return volume;}
static uint8_t EspAudioTrackVolume_effectivePercent(int,uint8_t v){return v;}
'''
suffix=r'''
int main(){
 assert(!musicDecode && !allocs);
 memset(bytes,99,sizeof(bytes));
 rd=wr=16000;
 assert(refill());assert(wr==18041&&rd==16000&&queued()==2041);
 for(uint32_t i=16000;i<18041;++i)assert(bytes[i&kRingMask]==128);
 assert(bytes[15999]==99&&bytes[18041&kRingMask]==99);
 assert(fileCalls==0&&decodeCalls==0&&reads==0&&blocksRead==0&&producedInLoop==0);
 assert(producedFrames==2041&&producedNonMid==0&&producedDacMin==128&&producedDacMax==128);
 for(unsigned i=0;i<7;++i)assert(refill());
 assert(queued()==16328&&producedFrames==16328);
 assert(refill()&&queued()==16328&&fileCalls==0);
 rd+=2041;volume=0;assert(refill()&&queued()==16328);
 assert(producedNonMid==0&&decodeCalls==0);
 rd=0;wr=kRingCapacity+1;assert(!refill());
 rd=wr=UINT32_MAX-100U;volume=100;assert(refill()&&queued()==2041);
 for(uint32_t i=0;i<2041;++i)assert(bytes[(rd+i)&kRingMask]==128);
 rd=wr=0;activeSfxOnly=false;assert(!refill()&&fileCalls==0);
 fileOpen=true;assert(!refill()&&fileCalls==0&&decodeCalls==0);
 assert(!musicDecode && !allocs);
 failAlloc=true;assert(!acquireMusicDecode()&&!musicDecode&&!allocs);
 releaseMusicDecode();assert(!frees);
 failAlloc=false;assert(acquireMusicDecode()&&musicDecode&&allocs==1);
 assert(sizeof(MusicDecodeWorkspace)==1024 && !acquireMusicDecode()&&allocs==1);
 assert(refill()&&queued()==2041&&fileCalls==1&&decodeCalls==1);
 assert(bytes[0]==150&&producedInLoop==2041&&blocksRead==1);
 // Wrap, partial final fact block, and volume applied before publication.
 rd=wr=UINT32_MAX-100U;wav.sampleFrames=2041+17;volume=50;
 assert(refill()&&queued()==17&&producedInLoop==wav.sampleFrames&&blocksRead==2);
 for(uint32_t i=0;i<17;++i)assert(bytes[(rd+i)&kRingMask]==139);
 assert(wr==rd+17U); // padding decoded into free slots but never published

 releaseMusicDecode();releaseMusicDecode();assert(!musicDecode&&frees==1);
 activeSfxOnly=true;fileOpen=false;rd=wr=0;assert(refill()&&bytes[0]==128&&allocs==frees);
 puts("PASS SFX-only actual refill: midpoint, wrap, full/bad ring, music unchanged");
}
'''
with tempfile.TemporaryDirectory() as td:
    p=Path(td)/"test.cpp";exe=Path(td)/"test"
    p.write_text(prefix+workspace+refill+suffix)
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)

# P3f: real service source ordering. A prior soundtrack FIFO purge is
# mandatory, but a newly activated monster may publish only once kPlay
# is live, directly before its consumer. Preserve muted ordinal adoption.
service=s[s.index("void EspEntranceMusic_service("):s.index("void EspEntranceMusic_pumpGameplay(")]
muted="if (!statsAudioOwner && (!gameplayActive || !sdReady || !soundOn))"
start=service.index("begin(intro,menu,gameplayTrack);")
play=service.index("if (phase==kPlay) {")
sight=service.index("if (!statsAudioOwner) EspNativeMonsterAmbience_service(millis(),")
mix=service.index("mixPendingSfx();")
assert service.count("EspNativeMonsterAmbience_service(")==2
assert service.index(muted)<start<play<sight<mix
assert "EspNativeMonsterAmbience_service(millis(),gameplayActive && sdReady,false);" in service[:start]
assert "EspNativeAudioIntent_discardThrough(sfxSeenSequence);" in s[s.index("static void begin("):s.index("} // namespace")]
assert "if (!startPlaying()) closeMusic(failure);" in service[start:play]
assert "if (activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER) {" in service[play:sight]
print("PASS P3f sight: no audible publication before transport startup purge/clock, muted adoption preserved")

# Real shared decoder: compare byte-for-byte with original linear ABI at
# every compressed block size, all gain divisors and wrapped absolute cursors.
# Preserve ring bytes outside the reserved full block and reject bad windows.
real=r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#include "esp_audio_entrance_adpcm.h"
int main(){
 uint8_t raw[1024]={},linear[2041],ring[16384];
 uint32_t rng=0x9e3779b9U;
 for(uint32_t n=8;n<=1024;++n){
   for(uint32_t i=0;i<n;++i){rng=rng*1664525U+1013904223U;raw[i]=(uint8_t)(rng>>24);}
   raw[2]%=89;raw[3]=0;
   const uint16_t samples=(uint16_t)(1U+2U*(n-4U));
   const uint16_t gains[]={14,15,32,33};
   for(uint16_t gain:gains){
     uint32_t fade=(n%3==0)?0U:(n%3==1?4400U:4410U);
     EspEntranceAdpcmDecodeStats a={},b={};
     assert(EspEntranceAdpcm_decodeBlockObservedGain(raw,n,samples,linear,sizeof(linear),fade,gain,&a));
     for(uint32_t start: {0U,16381U,UINT32_MAX-2U}){
       memset(ring,0x55,sizeof(ring));
       assert(EspEntranceAdpcm_decodeBlockRingObservedGain(raw,n,samples,ring,sizeof(ring),samples,start,fade,gain,&b));
       assert(a.minPcm==b.minPcm&&a.maxPcm==b.maxPcm&&a.nonZeroPcm==b.nonZeroPcm&&a.gainLimited==b.gainLimited);
       for(uint32_t i=0;i<sizeof(ring);++i){
          const uint32_t relative=(i-(start&16383U))&16383U;
          assert(ring[i]==(relative<samples?linear[relative]:0x55));
       }
     }
   }
 }
 memset(ring,0x55,sizeof(ring));
 assert(!EspEntranceAdpcm_decodeBlockRingObservedGain(raw,1024,2041,ring,16384,2040,0,0,15,nullptr));
 assert(!EspEntranceAdpcm_decodeBlockRingObservedGain(raw,1024,2041,ring,16383,2041,0,0,15,nullptr));
 assert(!EspEntranceAdpcm_decodeBlockRingObservedGain(raw,1024,2041,ring,16384,16385,0,0,15,nullptr));
 raw[2]=89;
 assert(!EspEntranceAdpcm_decodeBlockRingObservedGain(raw,1024,2041,ring,16384,2041,0,0,15,nullptr));
 for(uint8_t v:ring)assert(v==0x55);
}
'''
with tempfile.TemporaryDirectory() as td:
    p=Path(td)/"ring.cpp";exe=Path(td)/"ring"
    p.write_text("#include <initializer_list>\n"+real)
    subprocess.run(["c++","-O2","-std=c++11","-Wall","-Wextra","-Werror","-I",str(root/"src"),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("AUDIO-MEMORY P2 direct ring: all supported block sizes, gain/fade, wrap and reject witnesses")
