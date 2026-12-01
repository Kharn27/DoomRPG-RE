#!/usr/bin/env python3
"""P7f actual source route helpers compiled with a deterministic fake IPC.
No ESP32 interrupt/stack/timing claim from host execution."""
from pathlib import Path
import tempfile
import subprocess
s=(Path(__file__).resolve().parents[1]/"src/esp_audio_entrance_music.cpp").read_text()
a=s.index("struct P7DacRoute {")
b=s.index("static void p7DacReport(",a)
route=s[a:b]
assert "xTaskCreate" not in s
assert "p7DacUninstall();" in s
close=s[s.index("static void closeMusic("):s.index("static bool refill(")]
assert close.index("__atomic_store_n(&phase") < close.index("timer_pause(") < close.index("p7DacUninstall();") < close.index("timer_deinit(") < close.index("heap_caps_free(ring)")
assert "__atomic_load_n(&phase,__ATOMIC_ACQUIRE)" in s
assert "__atomic_load_n(&ring[r&kRingMask],__ATOMIC_RELAXED)" in s
assert s.count("__atomic_store_n(&ring[slot],EspNativeSfxPcm_mixGain(")==3
assert s.count("reader-caught-up")>=6
assert "if (irqClockCore!=callbackCore)" in s
assert "if (measured<20900U||measured>23200U)" in s
mock=r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#define DOOMRPG_PERF_DUALCORE_DAC 1
using esp_err_t=int;
constexpr int ESP_OK=0,ESP_FAIL=-1,kGroup=1,kTimer=1;
constexpr int ESP_INTR_FLAG_IRAM=1,ESP_INTR_FLAG_LEVEL1=2,MALLOC_CAP_8BIT=1;
constexpr int ESP_AUDIO_LOADING_TRACK_DEFERRED=0,ESP_AUDIO_LOADING_TRACK_M_INTER=3;
static bool activeIntroTrack=false,activeMenuTrack=false,activeSfxOnly=false,callbackAdded=false;
static int activeGameplayTrack=2,callbackCore=-1,cpu=1,handle=-1;
static bool rejectRemote=false,rejectIPC=false,masked=false;
static unsigned adds=0,removes=0,ipcs=0;
static bool onAudioTick(void*) {return false;}
static int xPortGetCoreID(){return cpu;}
static unsigned uxTaskGetStackHighWaterMark(void*){return 512;}
static unsigned uxTaskGetNumberOfTasks(){return 6;}
static unsigned heap_caps_get_free_size(int){return 50000;}
static int timer_isr_callback_add(int,int,bool(*)(void*),void*,int){
 ++adds; assert(handle==-1); if(cpu==0&&rejectRemote) return ESP_FAIL;
 handle=cpu;masked=false;return ESP_OK;
}
static int timer_disable_intr(int,int){masked=true;return ESP_OK;}
static int timer_isr_callback_remove(int,int){
 assert(masked && handle==cpu);++removes;handle=-1;return ESP_OK;
}
static int esp_ipc_call_blocking(uint32_t target,void(*f)(void*),void* arg){
 ++ipcs; if(rejectIPC)return ESP_FAIL;
 int saved=cpu;cpu=(int)target;f(arg);cpu=saved;return ESP_OK;
}
'''
main=r'''
int main(){
 assert(p7DacInstall()&&callbackCore==0&&handle==0&&ipcs==1);
 p7DacUninstall();assert(handle==-1&&!callbackAdded&&callbackCore==-1&&ipcs==2);
 activeMenuTrack=true;
 assert(p7DacInstall()&&callbackCore==1);p7DacUninstall();assert(ipcs==2);
 activeMenuTrack=false;activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_M_INTER;
 assert(p7DacInstall()&&callbackCore==1);p7DacUninstall();
 activeGameplayTrack=2;rejectRemote=true;
 assert(p7DacInstall()&&callbackCore==1);p7DacUninstall();
 rejectRemote=false;rejectIPC=true;
 assert(p7DacInstall()&&callbackCore==1);p7DacUninstall();
 assert(adds==6&&removes==5&&handle==-1&&cpu==1);
 rejectIPC=false;activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;activeSfxOnly=true;
 assert(p7DacInstall()&&callbackCore==0&&handle==0);
 p7DacUninstall();assert(handle==-1&&!callbackAdded&&callbackCore==-1);
 puts("P7f PASS: paired IRQ core lifetime, fallback, no new task");
}
'''
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/"test.cpp"; exe=Path(td)/"test"
 p.write_text(mock+route+main)
 subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
