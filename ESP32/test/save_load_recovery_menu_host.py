#!/usr/bin/env python3
"""P0f-f: actual outer menu exit/recovery dispatch, controlled leaf owners.

No physical screen, actual SD, memory reclamation or old-world recreation.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[1]
SOURCE=(ROOT/"src/esp_native_resident_gameplay.c").read_text()

PRE=r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
struct DoomRPG_s {};
using DoomRPG_t=DoomRPG_s;
static DoomRPG_t root;
static int marker;
static struct { void* doomCanvas;void* render;void* menuSystem; } owners;
static auto* EspNativeRootOwners_live(){return &owners;}
static struct { unsigned exitRequested; } gameplayState;
static bool queued,active,open,resident,canService,empty,input,menu;
static bool releaseOK,boundaryOK,modelOK,paintOK,repaintOK;
static unsigned recoverTakes,selectorClears;
static std::vector<unsigned> calls;
constexpr int MENU_MAIN=1;
static void mark(unsigned n){calls.push_back(n);}
static int EspNativeGameplaySave_takeRecovery(){
    if(!queued)return 0;
    queued=false;++recoverTakes;return 1;
}
static bool EspNativeResidentGameplay_isActive(){return active;}
static bool EspAssetPack_isOpen(){return open;}
static void PlatformInput_setTapCallback(void*){input=false;mark(1);}
static void Esp32IntroClock_park(const char*){mark(2);}
static void EspAssetPack_mapFlashSetProgressCallback(void*){mark(3);}
static void EspNativeTransitionPresentation_reset(){mark(4);}
static void EspNativeGameplayPresentGate_cancel(){mark(5);}
static void EspNativeGameplaySessionCoordinator_reset(){
    mark(6);active=false;open=false;resident=false;canService=false;
}
static void EspMapResidentLifecycle_resetAll(){mark(7);empty=true;}
static void EspPlayerView_reset(){mark(8);}
static void EspHudRefresh_reset(){mark(9);}
static void EspPlayerFreshMap_reset(){mark(10);}
static void EspPlayerInitialTile_reset(){mark(11);}
static void EspPlayerOrientation_reset(){mark(12);}
static void EspPlayerFinishRotationTile_reset(){mark(13);}
static void EspPlayerFacing_reset(){mark(14);}
static void EspHudPostLoadClear_reset(){mark(15);}
static void EspNativeGameplayDispatch_reset(){mark(16);}
static void EspNativeGameplaySave_clearTransitionRoute(){mark(17);}
static void EspNativeGameplaySave_mainSelectorFinish(){mark(18);++selectorClears;}
static bool EspNativeGameplaySession_canService(){return canService;}
static bool EspMapResidentLifecycle_isEmpty(){return empty;}
static bool EspAssetPack_isResident(){return resident;}
static bool DoomRPG_esp32ReleaseMainMenuMemory(DoomRPG_t*){mark(19);return releaseOK;}
static bool DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(DoomRPG_t*){mark(20);return boundaryOK;}
static bool DoomRPG_esp32MainMenuModelEnter(DoomRPG_t*,int id){assert(id==MENU_MAIN);mark(21);menu=modelOK;return modelOK;}
static int EspEntranceMusic_prestartMenuBeforeFirstFrame(){mark(22);return 1;}
static void EspUacMenuPreview_requestRootReveal(int v){mark(v?23:25);}
static int DoomRPG_esp32RepaintOpaqueMainMenu(DoomRPG_t*,uint32_t* fnv){
    mark(24);*fnv=123;input=paintOK;return paintOK;
}
static int DoomRPG_esp32MainMenuRecover(DoomRPG_t*,const char* reason){
    assert(!strcmp(reason,"exit-to-menu-paint"));mark(26);input=repaintOK;return repaintOK;
}
static uint32_t DoomRPG_esp32MainMenuFramebufferHash(void*){mark(27);return 123;}
static void fixture(bool recover){
    calls.clear();owners={&marker,&marker,&marker};
    gameplayState.exitRequested=recover?0U:1U;queued=recover;
    active=!recover;open=recover;resident=canService=input=true;empty=menu=false;
    releaseOK=boundaryOK=modelOK=paintOK=repaintOK=true;
    recoverTakes=selectorClears=0;
}
'''

POST=r'''
int main(){
    unsigned success=0,refused=0,failed=0,oneShot=0;
    for(bool recovery:{false,true}){
        fixture(recovery);
        EspNativeResidentGameplay_serviceMenuExit(&root);
        std::vector<unsigned> expected={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17};
        if(recovery){expected.insert(expected.begin(),1);expected.push_back(18);}
        for(unsigned n:{19U,20U,21U,22U,23U,24U,25U,27U})expected.push_back(n);
        assert(calls==expected&&menu&&input&&!active&&!open&&!resident&&empty);
        assert(selectorClears==unsigned(recovery)&&recoverTakes==unsigned(recovery));
        ++success;
        EspNativeResidentGameplay_serviceMenuExit(&root);
        assert(calls==expected);++oneShot;
    }
    fixture(false);active=false;
    EspNativeResidentGameplay_serviceMenuExit(&root);
    assert(calls.empty()&&input&&!menu);++refused;
    fixture(false);open=true;
    EspNativeResidentGameplay_serviceMenuExit(&root);
    assert(calls.empty()&&input&&!menu);++refused;
    fixture(true);owners.render=nullptr;
    EspNativeResidentGameplay_serviceMenuExit(&root);
    assert(calls==std::vector<unsigned>{1}&&!input&&recoverTakes==1);++refused;
    for(unsigned fault=0;fault<4;++fault){
        fixture(true);
        if(fault==0)releaseOK=false;
        if(fault==1)boundaryOK=false;
        if(fault==2)modelOK=false;
        if(fault==3)paintOK=repaintOK=false;
        EspNativeResidentGameplay_serviceMenuExit(&root);
        assert(!input&&!active&&!open&&!resident&&empty&&recoverTakes==1);
        assert(calls.back()==1);
        const auto once=calls;
        EspNativeResidentGameplay_serviceMenuExit(&root);
        assert(calls==once);++failed;++oneShot;
    }
    fixture(true);paintOK=false;
    EspNativeResidentGameplay_serviceMenuExit(&root);
    assert(input&&menu&&calls[calls.size()-2]==26&&calls.back()==27);++success;
    assert(success==3&&refused==3&&failed==4&&oneShot==6);
    std::printf("PASS P0f-f menu-dispatch success=%u refused=%u fail-closed=%u one-shot=%u\n",
                success,refused,failed,oneShot);
}
'''

def main():
    start=SOURCE.index("void EspNativeResidentGameplay_serviceMenuExit(")
    end=SOURCE.index("\nint EspNativeResidentGameplay_redrawAutomap(",start)
    actual=SOURCE[start:end]
    assert actual.count("EspNativeGameplaySessionCoordinator_reset();")==1
    assert "EspNativeGameplaySave_takeRecovery()" in actual
    with tempfile.TemporaryDirectory(prefix="doom-save-menu-recovery-") as directory:
        root=Path(directory);cpp=root/"recovery.cpp";exe=root/"recovery"
        cpp.write_text(PRE+actual+POST)
        subprocess.run(["c++","-std=c++17","-Wall","-Wextra","-Werror",
                        str(cpp),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)

if __name__=="__main__":
    main()
