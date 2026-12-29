#!/usr/bin/env python3
"""Source-backed UAC MENU_MAIN default, fail-closed and bounded zoom guards.

This is deliberately a host architecture oracle rather than a fake SD/LCD
device. The real BMP reader, palette decoder and firmware are tested by the
existing host C and PlatformIO workflows.
"""
from pathlib import Path
import re

root=Path(__file__).resolve().parents[2]
preview=(root/"ESP32/src/esp_uac_menu_preview.cpp").read_text()
options=(root/"ESP32/src/native_main_menu_options_back.c").read_text()
touch=(root/"ESP32/src/native_main_menu_touch.c").read_text()
layout=(root/"ESP32/src/native_main_menu_touch_layout.c").read_text()
video=(root/"ESP32/src/platform_video.cpp").read_text()
proof=(root/"artwork/menu-uac/generic/tools/render_corrected_120.py").read_text()
header=(root/"ESP32/include/esp_uac_menu_preview.h").read_text()

def section(code:str,start:str,end:str)->str:
    assert start in code and end in code,(start,end)
    return code.split(start,1)[1].split(end,1)[0]

assert 'void EspUacMenuPreview_armDefault(void);' in header
assert 'int EspUacMenuPreview_enterDefault(void);' in header
assert 'constexpr int kPaintGlyphW=15,kPaintGlyphH=25,kPaintAdvance=13;' in preview
assert 'constexpr int kMainGlyphW=17,kMainGlyphH=27,kMainGlyphAdvance=13;' in preview
assert 'constexpr int kMainLabelYOffset=3;' in preview
assert 'const bool mainLabel=page==ESP_UAC_OPTIONS_NONE;' in preview
assert '(mainLabel?kMainGlyphW:kPaintGlyphW):advance;' in preview
assert '(mainLabel?kMainGlyphH:kPaintGlyphH));' in preview
assert '(mainLabel?kMainLabelYOffset:' in preview
assert 'constexpr int kLabelYOffset=1;' in preview
assert 'const int sourceY=paintY*kGlyphH/textH;' in preview
assert 'constexpr int kGlyphW=9,kGlyphH=12;' in preview
assert 'bmp.width!=144U || bmp.height!=72U' in preview
assert 'EspNativeIndexedBmp_openSdFontStandalone(' in preview
assert '"a.bmp",&bmp,&stats);' in preview
decoder=(root/"ESP32/src/esp_native_indexed_bmp.c").read_text()
standalone=section(decoder,'EspNativeIndexedBmpStatus EspNativeIndexedBmp_openSdFontStandalone(',
                   'EspNativeIndexedBmpStatus EspNativeIndexedBmp_blit(')
assert 'ESP_NATIVE_FONT_SD_STANDARD' in standalone
assert 'expectedWidth = 144U;' in standalone and 'expectedHeight = 72U;' in standalone
assert 'ESP_NATIVE_FONT_SD_LARGER' in standalone
assert 'expectedWidth = 208U;' in standalone and 'expectedHeight = 102U;' in standalone
assert 'const uint16_t c=ink<bmp.paletteCount?' in preview
assert 'sourceIndex==0U || sourceIndex>=16U' in preview
assert 'sourceIndex==2U' not in preview
assert 'EspNativeIndexedBmp_open("a.bmp",&bmp,&stats);' in preview
assert 'name=a.bmp backing=%s' in preview
assert 'name=larger_font.bmp backing=%s' not in preview
assert 'sizeof(FontInkCache)' in preview
assert 'fontSourceIsSD=fromSD;' in preview
assert 'EspNativeFontTint_apply(' in preview
assert 'EspUacFontTheme_verticalTone(' in preview
assert 'const int sourceX=x*kGlyphW/textW;' in preview
assert 'for(int x=0;x<textW;++x)' in preview
# Historical accepted 14x23 bitmap proofs remain immutable until CYD visual PASS.
assert 'PAINT_W,PAINT_H,ADVANCE=14,23,14' in proof
assert 'LABEL_Y_OFFSET=2' in proof
assert 'y0=TOPS[i]+(40-PAINT_H)//2+LABEL_Y_OFFSET' in proof
assert 'source_y=cy*17//PAINT_H' in proof
assert 'source_x=cx*13//PAINT_W' in proof
assert '12+46*4+kFiveButtonHeight<=240-10' in preview
assert 'static int pageSlotCount(int page){return pageCount(page)==5?5:4;}' in preview
assert 'const int countButtons=pageSlotCount(optionsPage);' in preview
assert "return pageCount(page)==5?12+46*index:kTop[index];" in preview
assert 'for(int i=0;i<pageCount(optionsPage);++i)' in preview  # blank slot noninteractive
assert 'case ESP_UAC_OPTIONS_ROOT: return index<3?' in preview
assert "const char ch=(raw>='a'&&raw<='z')?(char)(raw-'a'+'A'):raw;" in preview
alphabet="%01257ABCDEFHIKLMNOPRSTUV"
labels=("START","LOAD","OPTIONS","HELP","BACK","VIDEO","SOUND",
        "LUMINOSITE","ORIENTATION","THEME","25%","50%","75%","100%",
        "NORMAL","INVERSE","CLASSIC","INFERNO","PHOSPHORE","ON","OFF","VOLUME")
assert all(set(label)<=set(alphabet) for label in labels)
for label in ("start","options","BACK","SOUND","25%","100%"):
    mapped="".join(chr(ord(c)-32) if "a"<=c<="z" else c for c in label)
    assert mapped==label.upper()
assert '((py-buttonTop(optionsPage,active))*20/buttonHeight(optionsPage))' in preview
assert '((py-buttonTop(optionsPage,active))*40/buttonHeight(optionsPage))' not in preview
# Menu-only bounded caches, never persistent after reset or mode exit.
assert 'static BufferedBmp frameCache{},genericCache{};' in preview
assert 'releaseMenuAssets();' in preview
assert '32720 heap bytes' in preview and 'cacheNativeBmp(' in preview
assert 'frameBatch.bytes=frameCache.pixels;' in preview
assert 'buttonBatch.bytes=genericCache.pixels;' in preview
assert 'const bool patch=previous>=0&&previous<pageCount(optionsPage);' in preview
assert 'const int regions=patch?(previous==selected?1:2):1;' in preview
assert 'const int previous=(current==paintedMode && paintedPage==page &&' in preview
assert 'if(selected<1||selected>4)return;' in preview
assert 'selected-=1;mask=0x0fU;' in preview
assert 'paintedTheme==theme && paintedOrientation==orientation)?' in preview
assert 'paintedTheme=theme;' in preview
assert 'paintedTheme==theme && paintedOrientation==orientation && paintedDark==darkWanted)return true;' in preview
assert 'const bool blinkOnly=' in preview
assert 'if(!blinkOnly)Serial.printf(' in preview
assert 'EspUacMenuPreview_needsBlink()' in (root/'ESP32/src/native_main_menu_actions.c').read_text()
assert 'EspUacMenuPreview_needsBlink' not in (root/'ESP32/src/main.cpp').read_text()
assert 'kOptionsVolume[]={"25%","50%","75%","100%"}' in preview
assert 'page==ESP_UAC_OPTIONS_VOLUME || page==ESP_UAC_OPTIONS_BRIGHTNESS)return 4;' in preview
assert 'if(page==ESP_UAC_OPTIONS_BRIGHTNESS)return 5;' not in preview
assert 'selected-=1;mask=0x0fU;' in preview
assert 'if(soundOpen && uacInstant && item>=0)++item;' in options
assert 'if(luminositeOpen && uacInstant && item>=0)++item;' in options
assert 'if(page==ESP_UAC_OPTIONS_VOLUME || page==ESP_UAC_OPTIONS_BRIGHTNESS){' in preview
# Existing MAIN selection/confirmation gate is retained across all UAC modes.
assert 'if (EspUacMenuPreview_mode() == 1)' not in touch
assert '[UAC] INSTANT action=' not in touch
assert 'if (lastTappedItem == hit) {' in touch
assert 'DoomRPG_esp32MainMenuTouchArmSelected(hit)' in touch
assert 'executeConfirmedAction(hit);' in touch
# ONLY brightness/volume percentage buttons have a one-tap UAC shortcut.
# Both physical pages have four 110x40 cards and map to semantic 1..4.
assert options.count('if (armedItem != item && !uacInstant) {')==2
assert options.count('if (armedItem != item) {')==3
for lower,upper in [
    ('if (soundOpen) {','if (soundMenuOpen) {'),
    ('if (luminositeOpen) {','if (orientationOpen) {')]:
    assert section(options,lower,upper).count('if (armedItem != item && !uacInstant) {')==1
for lower,upper in [
    ('if (orientationOpen) {','if (themeOpen) {'),
    ('if (videoOpen) {','/* SOUND is a native ON/OFF + VOLUME intermediate child. */'),
    ('/* SOUND is a native ON/OFF + VOLUME intermediate child. */','if (item == OPTIONS_VIDEO_ITEM) {')]:
    assert 'if (armedItem != item) {' in section(options,lower,upper)
theme_route=section(options,'if (themeOpen) {','/* VIDEO has its own four spacious touch zones.')
assert 'if (armedItem != item)' not in theme_route
assert theme_route.count('themeOpen = 0U;')==1
assert theme_route.index('if (item == 0)')<theme_route.index('themeOpen = 0U;')<theme_route.index('if (item >= 1')
assert 'paintThemeState()' in theme_route and 'stay=THEME' in theme_route
assert 'confirmation=single-tap' in theme_route
assert theme_route.count('PlatformInput_requireFreshTapAfterRelease();')==2
for i in range(32): assert 0<=i*20//32<20

enter=section(preview,'extern "C" int EspUacMenuPreview_enterDefault(void){',
              'extern "C" int EspUacMenuPreview_cycle(void){')
assert 'if(!defaultPending)return mode;' in enter
assert 'defaultPending=false;' in enter
assert 'mode=kClassic;paintedMode=0;paintedSelection=-1;' in enter
assert 'releaseMenuFont();' in enter
assert 'if(!preflight(kRom240)){' in enter
assert 'mode=kRom240;' in enter
assert enter.index('if(!preflight(kRom240)){') < enter.index('mode=kRom240;')
assert '[UAC] DEFAULT FALLBACK' in enter
assert '[UAC] DEFAULT READY' in enter
assert 'MALLOC_CAP_8BIT' in enter
cycle=section(preview,'extern "C" int EspUacMenuPreview_cycle(void){',
              'bool EspUacMenuPreview_draw(')
assert '(mode==kClassic||mode==kNative120)?kRom240:' in cycle
assert 'mode==kRom240?kDirect240:mode==kDirect240?k240As120:kNative120;' in cycle
assert '(mode+1)%4' not in cycle
assert 'if(!preflight(next)){' in cycle and 'mode=kClassic;' in cycle
assert 'return kClassic;' in cycle
assert 'mode=next;' in cycle and 'releaseMenuAssets();' in cycle
assert 'EspUacMenuPreview_reset();' in video

compose=section(layout,'int DoomRPG_esp32RepaintOpaqueMainMenu(',
                'int __wrap_DoomRPG_probeNativeMainMenuOverlay(')
assert 'heapAfter != heapBefore || largestAfter != largestBefore' in compose
assert 'DoomRPG_esp32MainMenuTouchActivate(doomRpg, finalHash)' in compose
assert '(void)EspUacMenuPreview_enterDefault();' not in compose
assert compose.index('heapAfter != heapBefore') < compose.index('(void)Esp32PlatformVideo_present()')
# The source-locked SDL-F17 whole-file oracle owns this original layout.
def git_blob(data:str)->str:
    import hashlib
    raw=data.encode()
    return hashlib.sha1(b"blob "+str(len(raw)).encode()+b"\0"+raw).hexdigest()
assert git_blob(layout)=="8bc87944b6a193b087975c5465d6a6616d37b895"
activate=section(touch,'int DoomRPG_esp32MainMenuTouchActivate(',
                 'int DoomRPG_esp32MainMenuTouchIsActive(')
assert 'EspUacMenuPreview_armDefault();' in activate
assert activate.index('DoomRPG_esp32MainMenuFramebufferHash(') < activate.index('EspUacMenuPreview_armDefault()')
assert activate.index('PlatformInput_setTapCallback(DoomRPG_esp32MainMenuTouchOnTap)') < activate.index('EspUacMenuPreview_armDefault()')
assert 'EspUacMenuPreview_reset();' in touch
assert video.count('bool PlatformVideo_present() {\n    return presentImpl(nullptr);\n}') == 1
present=section(video,'static bool presentImpl(Esp32PlatformVideoWorldReceipt* receipt) {',
               '#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY')
assert '(void)EspUacMenuPreview_enterDefault();' in present
assert present.index('EspUacMenuPreview_enterDefault()') < present.index('EspUacMenuPreview_mode()')
assert 'EspUacMenuPreview_reset();' in present

for label in ("START","LOAD","OPTIONS","HELP"):
    width=(len(label)-1)*13+17  # main only: 17x27 glyph, 13px advance
    x=(110-width)//2
    assert x>=6 and x+width<=104,(label,x)
y=(40-27)//2+3
assert y==9 and y+27==36  # lower by 1px, 27px vs 25px high
# Submenus remain exactly as before, sharing the SAME bounded 1500B cache.
assert (40-25)//2+1==8
assert 25*12*5==1500
for w,h in ((17,27),(15,25)):
    for x in range(w):
        sx=x*9//w
        assert 0<=sx<9
    for y in range(h):
        sy=y*12//h
        assert 0<=sy<12

activate_options=(root/"ESP32/src/native_main_menu_options_action.c").read_text()
assert 'EspUacMenuPreview_armOptions();' in activate_options
assert activate_options.index('heapAfter != heapBefore') < activate_options.index('EspUacMenuPreview_armOptions();')
assert 'EspUacMenuPreview_optionsActive()' in touch
assert 'EspUacMenuPreview_optionsHit(screenX,screenY)' in options
assert 'EspUacMenuPreview_enterOptions();' in video
assert 'paintedPage==page' in preview and 'optionsEnabledMask==paintedEnabledMask' not in preview
assert 'kOptionsVideo[]={"BACK","LUMINOSITE","ORIENTATION","THEME"}' in preview
assert 'kOptionsBrightness[]={"25%","50%","75%","100%"}' in preview
assert 'case ESP_UAC_OPTIONS_BRIGHTNESS: return index<4?' in preview
assert 'kOptionsBrightness[]={"BACK","25%","50%","75%","100%"}' not in preview
for name in ('ROOT','VIDEO','BRIGHTNESS','ORIENTATION','THEME','SOUND_ON','SOUND_OFF','VOLUME'):
    assert 'ESP_UAC_OPTIONS_'+name in header
for label in ("LUMINOSITE","ORIENTATION","PHOSPHORE"):
    advance=min(14,98//len(label))
    assert 0<advance and len(label)*advance<=98
for count in (3,4,5):
    positions=[12+46*i for i in range(5)] if count==5 else [20,74,128,182]
    height=32 if count==5 else 40
    assert len(positions)==(5 if count==5 else 4)
    assert all(positions[i+1]>=positions[i]+height for i in range(len(positions)-1))
    assert positions[0]>=0 and positions[-1]+height<=240
    if count==3:
        assert positions[3]==182 and 3 not in range(count)  # blank, noninteractive
for y in range(32):
    sy=y*20//32
    # When passing a 2x-expanded coordinate to the BMP blender:
    assert (y*40//32)//2==sy
    assert 0<=sy<20
assert 'esp_uac_menu_preview.h' in options and 'EspUacMenuPreview_optionsPage(' in options
print("UAC-DEFAULT+OPTIONS HOST PASS: same a.bmp as HELP, MAIN 17x27 / submenu 15x25, 1500B bounded font cache,")
print("                              cached SD BMP, two-tap navigation, one-tap percentages only, bounded rows")

# P3b: ROM generic default with the exact streamed P2 logo, not old 120 cache.
rom=section(preview,'static bool drawRom240(', '/* Full paint only')
logo=section(preview,'static bool drawHdLogo(', '/* P4:')
preflight=section(preview,'static bool preflight(int m){','/* SD logo:')
assert '!prepareMenuFont()){' in preflight
assert 'if(logoNeeded&&!drawHdLogo(fb,stride,lcd,stats))return false;' in rom
assert 'EspMainMenuHd::dirtyButtons(' in rom
assert 'paintLargerTextRow(' in rom and 'q.crc' in rom
assert 'SD.open(' not in rom and 'readAt(' not in rom
assert 'EspLevelUpUi_crc(frameRows+4,bytes)!=crc' in logo
assert 'EspSdAudioGate::MainGuard' in logo and 'return finish(false);' in logo
assert 'source=%s rows=240 bytes=%u' in logo
assert 'mode=kRom240;optionsPage=ESP_UAC_OPTIONS_ROOT;' in preview
import struct, zlib
art=(root/'sdroot/doomrpg/img/menu_logo_240.rgb565').read_bytes()
assert len(art)==97208 and art[:8]==b'DML1'+struct.pack('<HH',202,240)
for i in range(60):
    p=8+i*1620
    assert struct.unpack_from('<I',art,p)[0]==zlib.crc32(art[p+4:p+1620])
print("MAIN-HD P3b DML1: 60 strip CRCs, guarded full-only logo and generic default source contract PASS")

# P4 shared ROM owner: all eight OPTIONS pages, the blank fourth rail,
# changed enable bits, retained native logo and orientation invalidation.
opts=section(preview,'extern "C" int EspUacMenuPreview_enterOptions(void){','extern "C" void EspUacMenuPreview_armDefault')
assert 'if(!preflight(kRom240)){' in opts and 'preflight(kNative120)' not in opts
assert 'return mode==kRom240 && optionsPage!=ESP_UAC_OPTIONS_NONE;' in preview
assert 'pageSlotCount(optionsPage)!=4' in rom and 'previous<pageCount(optionsPage)' in rom
assert 'paintedEnabledMask&valid' in rom and 'optionsEnabledMask&valid' in rom
assert 'paintedDark,dark,oldEnabled,enabled' in rom
assert 'paintedOrientation!=Esp32Orientation_get()' in rom
assert 'nativeLogoRetained=native;' in logo and 'nativeLogoRetained=false;' in preview
assert 'paintedMode!=kRom240' in rom and 'logoRows=%u' in rom
assert 'logoNeeded?240U:0U' in rom
for label in labels[4:]:
    adv=min(13,98//len(label)); w=15 if adv==13 else adv
    h=25 if adv==13 else 21
    x=(110-(len(label)*adv+w-adv))//2; y=(40-h)//2+1
    assert x>=6 and x+len(label)*adv+w-adv<=104,(label,x)
    assert 8<=y and y+h<=33,(label,y,h)
for top in (20,74,128,182):
    # ROM 4-row bands intersect the whole 25-row options corridor once.
    assert sum(max(0,min(top+33,b+4)-max(top+8,b)) for b in range(top,top+40,4))==25
print("MAIN-HD P4: shared OPTIONS ROM240, 25-row label bounds, orientation and logo lease guards PASS")

# Layer blink: genuine cached SD V4 plate, exact frame replay.
assert 'EspMainMenuHd::composePlateRow(rail,bgra,dim,' in rom
assert 'EspMainMenuHd::blackMask(selected,dark,enabled)' in rom
assert 'target,selected,dim,true,optionsPage' in rom
assert 'wanted+=EspMainMenuHd::ButtonHeight;' in rom
assert 'while(EspMainMenuHd::nextPlateSpan(bgra,cursor,first,count))' in rom
assert 'lcd->setAddrWindow(kPanelX+ESP_UAC_BUTTON_INSET+first,q.top+row,count,1)' in rom
assert 'const uint16_t socketTone=0x0000U;' in rom
# All four sockets stay black, independent of selection, theme or phase.
assert 'kMenuHdOverlay+kMenuHdOverlayOffsets[py+1],\n                socketTone);' in rom
assert 'socketChanges' not in rom and 'socketDirty' not in rom
assert 'const unsigned mask=patch?EspMainMenuHd::dirtyButtons(previous,selected,' in rom
assert 'socketMask=f socketTone=%04x' in rom
assert 'if(patch){\n            // Only source-alpha spans may change.' in rom
assert 'paintedTheme==theme && paintedOrientation==orientation)?' in preview
assert 'dimMask=%x' in rom
assert 'const bool alphaText=mode==kRom240 && patch;' in preview
assert 'uint8_t inkRow[ESP_UAC_BUTTON_WIDTH]={};' in preview
assert 'if(alphaText){inkRow[dx]=(uint8_t)ink;continue;}' in preview
assert 'dst[x]=EspMainMenuHd::blendText80(dst[x],color);' in preview
assert 'blink=alpha-spans textOpacity=80' in preview
assert 'cacheNativeBmp(genericCache,"/doomrpg/img/menu_generic_240.bmp",110U,40U,nullptr)' in preflight
assert 'genericCache.pixels+(39-localY)*110U*4U' in rom
assert 'kMenuHdOverlayOffsets[py+1]' in rom
assert 'EspUacMenuPreview_armedItem()' in preview
assert 'int EspUacMenuPreview_armedItem(void) { return lastTappedItem; }' in touch
assert '(current!=kRom240||armed)' in preview
assert 'changedSelection||changedArm' in preview
assert 'else if (wasArmed)' in touch
print("MAIN-HD P4d: SD V4 layer, frame replay, 80 percent ink, genuine arm gate")

# MAIN reveal: only fresh root ownership may gate the physical PWM. The
# guard lives across both successful HD presentation and CLASSIC fallback.
reveal=section(preview,'extern "C" int EspUacMenuPreview_needsRootReveal(void){','}')
assert '(requested==2 && mode==kClassic)' in reveal
assert '(requested==1 && mode==kRom240 && optionsPage==ESP_UAC_OPTIONS_NONE &&' in reveal
assert 'const int requested=rootRevealRequested;' in reveal
assert 'rootRevealRequested=0;' in reveal
assert 'paintedMode!=kRom240' in reveal
assert 'int EspUacMenuPreview_needsRootReveal(void);' in header
guard=section(video,'struct RootRevealGuard {','extern "C" int EspLoadSave_present(')
assert 'ledcWrite(kBacklightChannel,0U);' in guard
assert '~RootRevealGuard()' in guard
assert '((uint32_t)backlightPercent*255U+50U)/100U' in guard
assert 'ledcWrite(kBacklightChannel,duty);' in guard
assert 'backlightPercent =' not in guard and 'Esp32Backlight_setPercent' not in guard
assert 'rootReveal(EspUacMenuPreview_needsRootReveal() && backlightReady);' in present
assert present.index('EspUacMenuPreview_enterOptions();') < present.index('rootReveal(')
assert present.index('rootReveal(') < present.index('EspUacMenuPreview_draw(')
assert present.index('EspUacMenuPreview_draw(') < present.index('EspUacMenuPreview_reset();')
assert present.index('EspUacMenuPreview_reset();') < present.index('platformDisplay->endWrite();')
print("MAIN-REVEAL: fresh ROM root only; scoped PWM restore also on fallback; no new frame buffer")

# Only cold boot and actual gameplay exit request the one-shot reveal.
# Menu cache reset or submenu reentry must never trigger it.
boot=(root/"ESP32/src/main.cpp").read_text()
game=(root/"ESP32/src/esp_native_resident_gameplay.c").read_text()
boot_init=section(boot,'void initializeMainMenu()','[MAINBOOT] READY')
exit_route=section(game,'void EspNativeResidentGameplay_serviceMenuExit(', 'int EspNativeResidentGameplay_redrawAutomap(')
for route in (boot_init,exit_route):
    assert route.index('EspUacMenuPreview_requestRootReveal(')<route.index('DoomRPG_esp32RepaintOpaqueMainMenu(')
    assert route.index('DoomRPG_esp32RepaintOpaqueMainMenu(')<route.index('EspUacMenuPreview_requestRootReveal(0);')
assert 'EspUacMenuPreview_requestRootReveal(menuBuilt ? 1 : 0);' in boot_init
assert 'EspUacMenuPreview_requestRootReveal(1);' in exit_route
for path in ('native_main_menu_options_back.c','native_main_menu_touch_layout.c',
             'esp_native_gameplay_save.cpp'):
    assert 'EspUacMenuPreview_requestRootReveal(' not in (root/'ESP32/src'/path).read_text()
assert 'EspUacMenuPreview_requestRootReveal(fullChild?2:0);' in touch
assert 'EspUacMenuPreview_requestRootReveal(1);' in touch
assert 'EspUacMenuPreview_logoHandoff(1);' in touch and 'EspUacMenuPreview_logoHandoff(0);' in touch
assert options.index('EspUacMenuPreview_logoHandoff(1);') < options.index('const int returned=returnToMainMenu(')
assert 'EspUacMenuPreview_logoHandoff(0);' in options
assert 'logoHandoff=false;' in rom and '!handoff && (!nativeLogoRetained' in rom
assert 'logoHandoffOrientation==Esp32Orientation_get()' in rom
assert 'if(handoff)nativeLogoRetained=true;' in rom
assert 'RootRevealGuard rootReveal(!report->pulseOnly && EspUacMenuPreview_needsRootReveal() && backlightReady);' in video
print("MAIN-REVEAL P5c: OPTIONS LCD logo handoff; one-shot HELP/LOAD and root reveals")
