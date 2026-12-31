#!/usr/bin/env python3
"""AUDIO-S1-P1: real C11 65,536-pair routing/ADPCM oracle, source owner audit.

The original M_E1M3.wav is user-supplied on microSD; never copy it into
Git/PAK. This is a host proof, not CYD acoustic validation.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[1]
INC=ROOT/"include"
SRC=ROOT/"src"
music=(SRC/"esp_audio_entrance_music.cpp").read_text()
session=(SRC/"esp_native_gameplay_session.c").read_text()
transition=(SRC/"esp_native_transition_presentation.c").read_text()
workflow=(ROOT.parent/".github/workflows/esp32-cyd.yml").read_text()
c=r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "esp_audio_loading_route.h"
#include "esp_audio_track_volume.h"
#include "esp_audio_entrance_adpcm.h"

static void u16(uint8_t* p, uint16_t n) {
    p[0]=(uint8_t)n; p[1]=(uint8_t)(n>>8);
}
static void u32(uint8_t* p, uint32_t n) {
    p[0]=(uint8_t)n; p[1]=(uint8_t)(n>>8);
    p[2]=(uint8_t)(n>>16); p[3]=(uint8_t)(n>>24);
}
static void wavFixture(uint8_t* w) {
    memset(w,0,68);
    memcpy(w,"RIFF",4);u32(w+4,60);memcpy(w+8,"WAVE",4);
    memcpy(w+12,"fmt ",4);u32(w+16,20);
    u16(w+20,0x11);u16(w+22,1);u32(w+24,22050);
    u32(w+28,11025);u16(w+32,8);u16(w+34,4);
    u16(w+36,2);u16(w+38,9);
    memcpy(w+40,"fact",4);u32(w+44,4);u32(w+48,9);
    memcpy(w+52,"data",4);u32(w+56,8);
}
int main(void) {
    assert(ESP_MAP_ID_SECTOR_1==2U);
    assert(ESP_AUDIO_LOADING_TRACK_M_E1M3!=ESP_AUDIO_LOADING_TRACK_M_STALKS);
    assert(ESP_AUDIO_LOADING_TRACK_M_E1M3!=ESP_AUDIO_LOADING_TRACK_M_DEAD);
    assert(EspAudioLoadingRoute_forMap(2U)==ESP_AUDIO_LOADING_TRACK_M_E1M3);
    assert(strcmp(EspAudioLoadingRoute_trackName(
        ESP_AUDIO_LOADING_TRACK_M_E1M3),"M_E1M3.wav")==0);
    assert(strcmp(EspAudioLoadingRoute_trackName(
        (EspAudioLoadingTrack)255),"none")==0);
    for(unsigned map=0;map<256;map++) {
        const EspAudioLoadingTrack plan=
            map==1 ? ESP_AUDIO_LOADING_TRACK_M_STALKS :
            map==2 ? ESP_AUDIO_LOADING_TRACK_M_E1M3 :
            map==3 ? ESP_AUDIO_LOADING_TRACK_M_E2M2 :
            map==4 ? ESP_AUDIO_LOADING_TRACK_M_E1M2 :
            map==9 ? ESP_AUDIO_LOADING_TRACK_M_DEAD :
            map==10 ? ESP_AUDIO_LOADING_TRACK_M_E3M6 :
            ESP_AUDIO_LOADING_TRACK_DEFERRED;
        assert(EspAudioLoadingRoute_forMap((uint8_t)map)==plan);
        for(unsigned bsp=0;bsp<256;bsp++) {
            const EspAudioLoadingTrack route=
                map==1 && bsp==1 ? ESP_AUDIO_LOADING_TRACK_M_STALKS :
                map==2 && bsp==3 ? ESP_AUDIO_LOADING_TRACK_M_E1M3 :
                map==3 && bsp==4 ? ESP_AUDIO_LOADING_TRACK_M_E2M2 :
                map==4 && bsp==5 ? ESP_AUDIO_LOADING_TRACK_M_E1M2 :
                map==9 && bsp==2 ? ESP_AUDIO_LOADING_TRACK_M_DEAD :
                map==10 && bsp==10 ? ESP_AUDIO_LOADING_TRACK_M_E3M6 :
                ESP_AUDIO_LOADING_TRACK_DEFERRED;
            assert(EspAudioLoadingRoute_forView(
                (uint8_t)map,(uint8_t)bsp)==route);
            assert(EspAudioLoadingRoute_forPresentation(route,0)==route);
            assert(EspAudioLoadingRoute_forPresentation(route,1)==ESP_AUDIO_LOADING_TRACK_M_INTER);
        }
    }
    assert(strcmp(EspAudioLoadingRoute_trackName(ESP_AUDIO_LOADING_TRACK_M_E2M2),"M_E2M2.wav")==0);
    assert(strcmp(EspAudioLoadingRoute_trackName(ESP_AUDIO_LOADING_TRACK_M_E1M2),"M_E1M2.wav")==0);
    assert(EspAudioLoadingRoute_forView(2,2)==ESP_AUDIO_LOADING_TRACK_DEFERRED);
    assert(EspAudioLoadingRoute_forView(2,1)==ESP_AUDIO_LOADING_TRACK_DEFERRED);
    assert(EspAudioLoadingRoute_forView(2,9)==ESP_AUDIO_LOADING_TRACK_DEFERRED);
    assert(EspAudioLoadingRoute_forView(9,2)==ESP_AUDIO_LOADING_TRACK_M_DEAD);
    assert(EspAudioLoadingRoute_forView(1,1)==ESP_AUDIO_LOADING_TRACK_M_STALKS);
    assert(EspAudioLoadingRoute_forView(10,3)==ESP_AUDIO_LOADING_TRACK_DEFERRED);
    assert(EspAudioLoadingRoute_forView(10,10)==ESP_AUDIO_LOADING_TRACK_M_E3M6);
    assert(strcmp(EspAudioLoadingRoute_trackName(ESP_AUDIO_LOADING_TRACK_M_E3M6),"M_E3M6.wav")==0);
    assert(strcmp(EspAudioLoadingRoute_trackName(ESP_AUDIO_LOADING_TRACK_M_INTER),"M_INTER.wav")==0);
    for(unsigned v=0;v<=100;v++) {
        assert(EspAudioTrackVolume_effectivePercent(ESP_AUDIO_LOADING_TRACK_M_E2M2,(uint8_t)v)==v);
        assert(EspAudioTrackVolume_effectivePercent(ESP_AUDIO_LOADING_TRACK_M_E1M2,(uint8_t)v)==v);
        assert(EspAudioTrackVolume_effectivePercent(ESP_AUDIO_LOADING_TRACK_M_E3M6,(uint8_t)v)==v);
        assert(EspAudioTrackVolume_effectivePercent(ESP_AUDIO_LOADING_TRACK_M_INTER,(uint8_t)v)==v);
        assert(EspAudioTrackVolume_effectivePercent(
            ESP_AUDIO_LOADING_TRACK_M_E1M3,(uint8_t)v)==v);
        assert(EspAudioTrackVolume_effectivePercent(
            ESP_AUDIO_LOADING_TRACK_M_DEAD,(uint8_t)v)==(v*75)/100);
    }
    assert(EspAudioTrackVolume_effectivePercent(
        ESP_AUDIO_LOADING_TRACK_M_E1M3,101)==0);
    /* Exercise the exact IMA parser used after SD.open, not a mock format. */
    uint8_t w[68];EspEntranceAdpcmWav info={0};
    wavFixture(w);
    assert(EspEntranceAdpcm_parse(w,68,68,&info));
    assert(info.sampleFrames==9 && info.blockAlign==8);
    u32(w+24,16000);
    assert(!EspEntranceAdpcm_parse(w,68,68,&info));
    wavFixture(w);u16(w+22,2);
    assert(!EspEntranceAdpcm_parse(w,68,68,&info));
    wavFixture(w);u16(w+20,1);
    assert(!EspEntranceAdpcm_parse(w,68,68,&info));
    wavFixture(w);u32(w+56,7);
    assert(!EspEntranceAdpcm_parse(w,68,68,&info));
    wavFixture(w);u32(w+48,0);
    assert(!EspEntranceAdpcm_parse(w,68,68,&info));
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="audio-s1-p1-") as td:
    source=Path(td)/"s1.c"
    binary=Path(td)/"s1"
    source.write_text(c)
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
                    "-pedantic","-I",str(INC),"-I",str(SRC),
                    str(source),"-o",str(binary)],
                   cwd=ROOT.parent,check=True)
    subprocess.run([str(binary)],cwd=ROOT.parent,check=True)

# C++ music is compiled by PlatformIO builds; these guards check integration
# and known fail-closed branches rather than claiming a mocked SD playback.
assert 'kSector1Primary[]="/doomrpg/music/opl/M_E1M3.wav"' in music
assert 'kSector1Fallback[]="/M_E1M3.wav"' in music
assert "activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M3" in music
assert 'else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E2M2) {\n        requested="/doomrpg/music/pcm/M_E2M2.wav";activePcm16=true;' in music
assert 'if (activePcm16) fallback=requested;' in music
assert "requested=kSector1Primary;" in music and "fallback=kSector1Fallback;" in music
assert "const char* requested=activeIntroTrack?kIntroPrimary:" in music
assert "const char* fallback=activeIntroTrack?kIntroFallback:" in music
assert "musicFile=SD.open(requested,FILE_READ);" in music
assert "musicFile=SD.open(fallback,FILE_READ);" in music
assert 'EspEntranceAdpcm_parse(header,n,fileBytes,&wav)' in music
assert 'SILENT reason=missing_file' in music
assert 'SILENT reason=invalid_wav' in music
assert "if (!EspNativeAudioIntent_isSoundEnabled())" in music
assert "reason=SOUND_OFF beforeWorldPresent=1" in music
assert "activeGameplayTrack!=gameplayTrack" in music
assert "activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;" in music
assert 'closeMusic("LOAD_START_BEFORE_BSP");' in music
assert 'closeMusic("MENU_ACTION_BEFORE_PAK");' in music
assert 'closeMusic("MENU_END_ONCE");' in music
assert "ESP_NATIVE_AUDIO_STOP_ALL_FLAG" in music
assert "EspNativeAudioIntent_discardThrough(sfxSeenSequence);" in music
assert "EspNativeAudioIntent_notePlaybackDrop();" in music
assert "mixPendingSfx(); /* SFX over music or midpoint samples. */" in music
assert "if (phase!=kPlay || ring==nullptr) return;" in music
assert music.count("static File musicFile;")==1
assert music.count("static uint8_t* ring;")==1
assert music.count("ring=(uint8_t*)heap_caps_malloc(")==1
assert "kRingCapacity=16384U" in music
assert "DAC_CHANNEL_2" in music and "DAC_CHANNEL_1" not in music
assert "EspAudioLoadingRoute_forMap(view->targetMapId)" in session
assert "EspAudioLoadingRoute_forMap(targetMapId)" in transition
assert 'EspAudioLoadingRoute_forView(view->targetMapId,' in music
assert "EspEntranceMusic_prestartGameplayBeforeFirstFrame(" in session
assert "view->targetMapId)" in session
assert "Test AUDIO-S1-P1 Sector 1 native track" in workflow
print("PASS AUDIO-S1-P1: 65536 C11 map/BSP pairs, IMA format refusals, "
      "single SD music owner, prestart/LOAD/EXIT, SFX/STOP_ALL contract")

# INTER: same real reader, presented-only ownership, no level SFX, early ACK.
handoff=(SRC/"esp_native_gameplay_transition_handoff.c").read_text()
assert 'kInterPrimary[]="/doomrpg/music/opl/M_INTER.wav"' in music
assert 'kInterFallback[]="/M_INTER.wav"' in music
assert "requested=kInterPrimary;" in music and "fallback=kInterFallback;" in music
assert "EspNativeGameplayTransitionHandoff_isStatsPresented()!=0" in music
assert "mapTrack, (uint8_t)(statsAudioOwner&&sdReady)" in music
assert "if (!statsAudioOwner) EspNativeMonsterAmbience_service" in music
assert "if (activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER)" in music
assert 'closeMusic("INTERMISSION_ACK_BEFORE_BSP");' in music
assert "handoff.armed != 0U && handoff.busy == 0U" in handoff
assert "handoff.failed == 0U && EspNativeGameplayTransition_isWaitingStats()" in handoff
arm=handoff.split("int EspNativeGameplayTransitionHandoff_tryArmNullCallback(void)",1)[1]
assert arm.index("EspNativeTransitionPresentation_showStats(transition)") < arm.index("handoff.armed = 1U;")
perform=handoff.split("static void performHandoff(",1)[1].split("static void onStatsAcknowledged(",1)[0]
assert perform.index("handoff.busy = 1U;") < perform.index("EspEntranceMusic_stopIntermissionAtAck();") < perform.index("inventoryForMap(sourceMapId")
assert "if (acknowledgeStats != 0U) EspEntranceMusic_stopIntermissionAtAck();" in perform
assert music.count("static File musicFile;")==1
assert music.count("static uint8_t* ring;")==1
print("PASS INTER: 65536 map/BSP pairs with stats override, one reader, present/ACK ownership")

# R3: prestart before physical present; synchronous ownership is not a
# publication of the stats callback and cannot start SFX or a second ring.
pre=music.split("int EspEntranceMusic_prestartIntermissionBeforeFirstFrame(void)",1)[1].split("void EspEntranceMusic_abortIntermissionPresent",1)[0]
assert "statsPresented||intermissionPrestartWindow" in music
assert pre.index('closeMusic("INTERMISSION_ENTRY_REPLACE_PRIOR")') < pre.index("intermissionPrestartWindow=true;")
assert pre.index("intermissionPrestartWindow=true;") < pre.index("EspEntranceMusic_service(true,true);") < pre.index("intermissionPrestartWindow=false;")
assert "1800U" in pre and "delay(1);" in pre
assert "EspAssetPack_isOpen()" in pre and "!EspAssetPack_musicSdSafe()" in pre
assert pre.index("intermissionPrestartWindow=false;") < pre.rindex("attempted=true;")
assert arm.index("EspEntranceMusic_prestartIntermissionBeforeFirstFrame();") < arm.index("EspNativeTransitionPresentation_showStats(transition)") < arm.index("handoff.armed = 1U;")
assert arm.index("EspNativeTransitionPresentation_showStats(transition)") < arm.index("EspEntranceMusic_abortIntermissionPresent();") < arm.index("handoff.armed = 1U;")
assert "[INTERMUSIC] PRESENT ready=%d readyToPresentMs=%u" in handoff
print("PASS INTER R3: bounded pre-present prime/clock, abort cleanup, ACK ownership")

assert 'requested="/doomrpg/music/pcm/M_E1M2.wav";activePcm16=true;' in music
assert 'else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E3M6) {\n' + '        requested="/doomrpg/music/pcm/M_E3M6.wav";activePcm16=true;' in music
