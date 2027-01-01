#!/usr/bin/env python3
"""Guard authored palette admission, neutral fallback and full redraw."""
from pathlib import Path
s=(Path(__file__).resolve().parents[1]/"src"/"esp_uac_menu_preview.cpp").read_text()
for marker in (
    '#include "esp_uac_font_theme.h"',
    'fontSourceIsSD=fromSD;',
    'fontIsNeutral=bmp.paletteCount==16U;',
    '#include "esp_native_font_tint.h"',
    'constexpr int kGlyphW=9,kGlyphH=12;',
    'bmp.width!=144U || bmp.height!=72U',
    'name=a.bmp backing=%s',
    'EspUacFontTheme_tintColor(fontSourcePalette[k],tone);',
    'EspNativeFontTint_apply(fontSourcePalette[k],modR,modG,modB,',
    'fontSourceIsSD?1U:0U',
    'EspUacFontTheme_scale565(color,2U,5U)',
    'EspUacMenuPreview_needsBlink(void)',
    'kBlinkHalfPeriodMs=450U',
    'EspUacFontTheme_isGrayRgb565(c)',
    'EspUacFontTheme_verticalTone(',
    'EspMainMenuSkin_letterTone(0,9)',
    'EspMainMenuSkin_letterTone(4,9)',
    'EspMainMenuSkin_letterTone(8,9)',
    'rowInk[k]=fontIsNeutral?',
    'memcpy(rowInk,fontInk->themePalettes[theme],sizeof(rowInk));',
    'fontInk->authoredMask&(1U<<theme)',
    'EspNativeIndexedBmp_loadThemePalette(theme,&bmp,',
    'EspNativeFontTint_apply(fontSourcePalette[k],modR,modG,modB,',
    'uint16_t color=rowInk[ink];',
    'paintedTheme==theme',
    'paintedTheme=theme;',
    'ramp=vertical-3stops',
): assert marker in s, marker
assert 'EspMainMenuSkin_uiInk()' not in s, "flat single-color UI ink resurrected"
painter=s.split("static void paintLargerTextRow(",1)[1].split("static ",1)[0]
assert "EspNativeIndexedBmp_loadThemePalette" not in painter
assert "EspNativeFontSd_" not in painter
assert s.count("EspNativeIndexedBmp_loadThemePalette(")==1
assert s.count('rowInk[k]=fontIsNeutral?')==1
assert 'kDoomFontInk' not in s, 'old colored-font non-theme fallback resurrected'
assert 'index!=selected || !optionsArmed' not in s, 'inactive labels dimmed again'
assert 'const int previous=(current==paintedMode && paintedPage==page &&' in s
assert 'paintedTheme==theme && paintedOrientation==orientation)?' in s
print("UAC theme/blink source PASS: authored palette or 3-stop fallback, selected-only pulse")

# Compile the actual row painter. Change theme with the same cache, verify
# authored ink is not tinted, and missing palettes still use the old ramp.
import subprocess
import tempfile
root=Path(__file__).resolve().parents[1]
body=s[s.index("static void paintLargerTextRow("):s.index("/* Fail closed on malformed BMP",s.index("static void paintLargerTextRow("))]
cache=s[s.index("struct FontInkCache {"):s.index("static FontInkCache* fontInk")]
alphabet=s[s.index("constexpr char kFontAlphabet"):s.index("/* Pixel-faithful")]
harness=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include "esp_uac_font_theme.h"
#include "esp_native_font_tint.h"
#include "esp_main_menu_hd_block.h"
constexpr int ESP_UAC_BUTTON_WIDTH=110,ESP_UAC_BUTTON_INSET=4,
    ESP_UAC_OPTIONS_NONE=0,kWidth=320,kPanelX=202,
    kMainGlyphW=17,kMainGlyphH=27,kMainGlyphAdvance=13,kMainLabelYOffset=3,
    kPaintGlyphW=15,kPaintGlyphH=25,kPaintAdvance=13,kLabelYOffset=1,kRom240=4;
""" + alphabet + cache + r"""
static FontInkCache storage{},*fontInk=&storage;
static bool fontReady=true,fontIsNeutral=true,fontSourceIsSD=true;
static uint16_t fontSourcePalette[16]={};
static unsigned optionsEnabledMask=1U;
static int mode=1;
static uint8_t theme=0;
static unsigned toneReads=0;
static uint8_t EspMainMenuSkin_getTheme(){return theme;}
static uint16_t EspMainMenuSkin_letterTone(int row,int rows){
    ++toneReads; assert(rows==9);
    const uint16_t tones[3][3]={{0x1812,0x7a60,0xffe0},{0x8000,0xc942,0xffde},{0x0185,0x35e9,0xafff}};
    return tones[theme][row/4];
}
static int pageCount(int){return 1;}
static const char* labelAt(int,int){return "A";}
static int buttonHeight(int){return 40;}
static int buttonTop(int,int){return 0;}
""" + body + r"""
int main(){
    memset(storage.glyph,0x11,sizeof(storage.glyph));
    fontSourcePalette[1]=0xffff;
    storage.themePalettes[0][1]=0x1234;
    storage.themePalettes[1][1]=0x4321;
    storage.themePalettes[2][1]=0x2def;
    storage.authoredMask=1U;
    uint16_t row[110]={};
    paintLargerTextRow(row,15,0,-1,false,true,0);
    assert(row[55]==0x1234 && toneReads==0);
    theme=1; // absent: fallback on same cache, no I/O possible
    paintLargerTextRow(row,15,0,-1,false,true,0);
    assert(row[55]!=0x1234 && row[55]!=0x4321 && toneReads==3);
    storage.authoredMask=7U;
    paintLargerTextRow(row,15,0,-1,false,true,0);
    assert(row[55]==0x4321 && toneReads==3);
    theme=2;
    paintLargerTextRow(row,15,0,0,true,true,0);
    assert(row[55]==EspUacFontTheme_scale565(0x2def,2U,5U));
    mode=kRom240; memset(row,0,sizeof(row));
    paintLargerTextRow(row,15,0,-1,false,true,0);
    assert(row[55]==EspMainMenuHd::blendText80(0,0x2def));
    assert(toneReads==3 && row[0]==0);
}
"""
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"menu.cpp"; p.write_text(harness)
    exe=Path(d)/"menu"
    subprocess.run(["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror",
                    "-I",str(root/"include"),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("UAC actual row painter PASS: authored, missing fallback, instant theme switch, pulse, alpha")
