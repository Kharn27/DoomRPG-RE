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
assert "activeSfxOnly?0:(int32_t)musicDecode->decoded[i]-128" in refill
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
static bool EspEntranceAdpcm_decodeBlockObservedGain(const uint8_t*,uint32_t,uint32_t n,uint8_t* d,uint32_t,uint32_t,uint16_t,EspEntranceAdpcmDecodeStats* st){++decodeCalls;memset(d,150,n);st->minPcm=0;st->maxPcm=1;return true;}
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
 assert(sizeof(MusicDecodeWorkspace)==3065 && !acquireMusicDecode()&&allocs==1);
 assert(refill()&&queued()==2041&&fileCalls==1&&decodeCalls==1);
 assert(bytes[0]==150&&producedInLoop==2041&&blocksRead==1);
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
