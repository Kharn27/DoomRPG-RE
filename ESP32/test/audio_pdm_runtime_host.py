#!/usr/bin/env python3
"""P8a: assert real production ownership and join order; not hardware proof."""
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"src"
worker=(src/"esp_audio_pdm_runtime.h").read_text()
audio=(src/"esp_audio_entrance_music.cpp").read_text()
pack=(src/"esp_asset_pack.cpp").read_text()
session=(src/"esp_native_gameplay_session.c").read_text()
def body(s, sig):
    start=s.index(sig)
    a=s.index("{",start)
    n=1
    for i in range(a+1,len(s)):
        if s[i]=="{": n+=1
        elif s[i]=="}":
            n-=1
            if not n:return s[start:i+1]
    raise AssertionError(sig)
def worker_boundary(s):
    for sig in ("static bool runtimeMusic(","static void runtimeMix(","static void runtimeWorker("):
        w=body(s,sig)
        assert "EspNativeAudioIntent_" not in w
        assert "EspAssetPack_" not in w
        assert "EspNativeGameplay" not in w
    w=body(s,"static void runtimeWorker(")
    assert "dmaCount=4U" in w and "xPortGetCoreID()!=0" in w
    assert w.index("i2s_driver_uninstall(")<w.index("runtimeState.store(ok?RuntimeDone:RuntimeFailed")
    j=body(s,"static void runtimeJoin(")
    assert j.index("eTaskGetState(runtimeTask)!=eSuspended")<j.index("vTaskDelete(runtimeTask)")
    assert j.index("vTaskDelete(runtimeTask)")<j.index("EspSdAudioGate::stop()")<j.index("EspAssetPack_pdmUnpin(")
    p=body(s,"static bool runtimePoll(")
    assert p.index("xQueueSend(runtimeMailbox")<p.index("EspNativeAudioIntent_acknowledgeThrough")
    assert "uxQueueSpacesAvailable(runtimeMailbox)" in p
    assert "EspSdAudioGate::Guard guard" in body(s,"static bool runtimeMusic(")
    assert "EspPdmFlash_read" in body(s,"static void runtimeMix(")
    assert "xTaskCreatePinnedToCore(runtimeWorker,\"pdm_game\",4096U,nullptr,2,&runtimeTask,0)" in body(s,"static bool runtimeBegin(")
worker_boundary(worker)
for mutant in (worker.replace("runtimeMix(voices);","EspNativeAudioIntent_count();runtimeMix(voices);",1),
               worker.replace("EspAssetPack_pdmUnpin(runtimePin)","false",1),
               worker.replace("EspSdAudioGate::Guard guard;","/* missing SD arbitration */",1)):
    try:worker_boundary(mutant)
    except (AssertionError,ValueError):pass
    else:raise AssertionError("ownership regression accepted")
close=body(audio,"static void closeMusic(")
assert close.index("runtimeJoin();")<close.index("musicFile.close();")
assert "residentWorker?runtimeBegin():pdmBegin()" in body(audio,"static void begin(")
assert body(session,"void EspNativeGameplaySession_reset(").index("EspEntranceMusic_stopResidentWorker();")<body(session,"void EspNativeGameplaySession_reset(").index("EspAssetPack_residentEnd()")
assert "if (pdmPinnedEpoch) return 0;" in body(pack,"int EspAssetPack_mapFlashPrepare(")
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(pack,"int EspAssetPack_sourceProbeBegin(")
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(pack,"bool readSourceProbePayload(")
for name in ("esp_native_gameplay_save.cpp","esp_native_config.cpp","esp_end_mission_flash.cpp"):
    assert "EspSdAudioGate::MainGuard" in (src/name).read_text()
print("P8a production PDM owner, bounded queue, gated SD, join-before-release structural PASS")
