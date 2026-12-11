#!/usr/bin/env python3
"""Nested native Options -> VIDEO geometry and navigation contract.
No SDL/ESP32 state, SD writes, or framebuffer allocation is needed.
The real layout header drives an exhaustive pixel hitbox check.
"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
inc = root / "ESP32/include"
src = root / "ESP32/src"
layout = (inc / "native_main_menu_160x120_layout.h").read_text()
model = (src / "native_main_menu_model.c").read_text()
touch = (src / "native_main_menu_options_back.c").read_text()
paint = (src / "native_main_menu_touch_layout.c").read_text()
action = (src / "native_main_menu_options_action.c").read_text()

assert '#define DOOMRPG_ESP32_OPTIONS_CARD_COUNT 3' in layout
assert '#define DOOMRPG_ESP32_VIDEO_CARD_COUNT 4' in layout
assert all(x in model for x in ('"Back"', '"Video"', '"Sound"',
                                'return menuSystem->numItems == DOOMRPG_ESP32_OPTIONS_CARD_COUNT;'))
assert '"Orientation", 0' not in model[model.index("static int buildFixedOptionsModel("):
                                    model.index("static int buildBoundedHelpModel(")]
assert 'const char* expectedOptionsItems[OPTIONS_ITEM_COUNT]' in action
assert '"Back", "Video", "Sound"' in action
assert 'DoomRPG_esp32OptionsCardRect(item, &left, &top, &right, &bottom);' in touch
assert 'DoomRPG_esp32OptionsCardRect(item, &left, &top, &right, &bottom);' in paint
assert 'DoomRPG_esp32VideoCardRect(item, &l, &t, &r, &b);' in touch
assert 'DoomRPG_esp32OptionsCardRect(item, &left, &top, &right, &bottom);' in touch
orientHit = touch[touch.index("static int orientationItemAt("):
                  touch.index("static int themeItemAt(")]
themeHit = touch[touch.index("static int themeItemAt("):
                 touch.index("#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY", touch.index("static int themeItemAt("))]
assert 'DoomRPG_esp32OptionsCardRect(item, &left, &top, &right, &bottom);' in orientHit
assert 'DoomRPG_esp32VideoCardRect(item, &l, &t, &r, &b);' in themeHit
assert 'DoomRPG_esp32VideoCardRect(item, &l, &t, &r, &b);' in paint
assert 'DoomRPG_esp32PaintVideoMenuCards(' in paint
assert '"BACK", "LUMINOSITE", "ORIENTATION", "THEME"' in paint
assert '"BACK", "CLASSIC", "INFERNO", "PHOSPHORE"' in paint
assert '#define DOOMRPG_ESP32_THEME_CARD_COUNT 4' in layout
assert 'mask |= (1U << OPTIONS_VIDEO_ITEM);' in action
assert 'DoomRPG_esp32PaintMainMenuVideoDashboardSelection(' in action

# Distinct pages, native session Sound volume, and no direct VIDEO child->root Back.
route = touch[touch.index("static void optionsBackTap("):
              touch.index("int DoomRPG_esp32OptionsBackActivate(")]
assert route.index("if (luminositeOpen) {") < route.index("if (orientationOpen) {")
assert route.index("if (orientationOpen) {") < route.index("if (themeOpen) {")
assert route.index("if (themeOpen) {") < route.index("if (videoOpen) {")
assert '(luminositeOpen || soundOpen) ? luminositeItemAt' in route
assert '(videoOpen ? videoItemAt(screenX, screenY)' in route
assert route.count("if (!paintVideoState(VIDEO_BACK_ITEM, 0))") >= 4
assert route.count('if (armedItem != item && !uacInstant)')==2
assert route.count('if (armedItem != item)')==3
assert 'const int uacInstant=EspUacMenuPreview_optionsActive();' in route
assert 'videoOpen = 1U;' in route
assert 'videoOpen = 0U;' in route
assert 'item != OPTIONS_SOUND_ITEM' in route
assert '#define OPTIONS_SOUND_ITEM 2' in touch
assert 'OPTIONS_SOUND_ITEM' in action and 'OPTIONS_ENABLED_MASK' in action
assert 'if (soundOpen) {' in route
assert 'paintSoundState(item)' in route
assert 'EspNativeAudioIntent_setMusicVolumePercent(after)' in route
assert 'soundOpen=0U;' in route and 'soundOpen=1U;' in route
assert 'persistence=session' in route
assert 'EspNativeConfig_saveSound' not in route
assert 'EspNativeConfig_saveVolume' not in route
assert 'printf("[OPTIONSVIDEO] BACK to=Options' in route
assert 'printf("[OPTIONSVIDEO] OPEN from=Options' in route
assert 'printf("[OPTIONSBRIGHTNESS] BACK to=VIDEO' in route
assert 'printf("[OPTIONSORIENTATION] BACK to=VIDEO' in route
assert 'printf("[OPTIONSTHEME] BACK to=VIDEO' in route
assert 'EspNativeConfig_saveTheme(after)' in route
assert 'EspNativeConfig_saveOrientation(after)' in route
assert 'EspNativeConfig_saveBrightness(after)' in route
assert 'DoomRPG_esp32MainMenuModelEnter' not in route
assert 'returnToMainMenu(optionsDoomRpg)' in route
assert 'DoomRPG_esp32MainMenuReturnToMain(' in touch
assert 'videoOpen != 0U || luminositeOpen != 0U' in touch
assert 'paintArmedPreference(1, item)' in route
assert 'paintArmedPreference(2, item)' in route
theme = route[route.index("if (themeOpen) {"):route.index("/* VIDEO has its own four spacious touch zones.")]
assert 'paintArmedPreference(3, item)' not in theme
assert 'if (armedItem != item)' not in theme
assert theme.count("themeOpen = 0U;")==1
selection=theme[theme.index("if (item >= 1"):]
assert "themeOpen = 0U;" not in selection and "paintVideoState(" not in selection
assert selection.index("if (after != before)") < selection.index("EspNativeConfig_saveTheme(after)") < selection.index("EspMainMenuSkin_setTheme(after)") < selection.index("paintThemeState()")
assert "EspNativeConfig_saveTheme(before)" in selection
assert "confirmation=single-tap stay=THEME" in selection
assert theme.count("PlatformInput_requireFreshTapAfterRelease();")==2
assert 'confirmation=two-tap autoBack=VIDEO' in route
assert 'PlatformInput_requireFreshTapAfterRelease();' in route
assert 'luminositeOpen = 0U;' in route
assert 'orientationOpen = 0U;' in route
assert 'themeOpen = 0U;' in route
assert 'DoomRPG_esp32VideoCardRect(item, &l, &t, &r, &b)' in touch

code = r"""
#include <assert.h>
#include <stdio.h>
#include "native_main_menu_160x120_layout.h"
typedef void (*rect_fn)(int, int*, int*, int*, int*);
static void inspect(rect_fn rect, int count, int firstTop,
                    int pitch, int height) {
    int previousBottom = -1;
    for (int i=0; i<count; ++i) {
        int l,t,r,b;
        rect(i,&l,&t,&r,&b);
        assert(l == 104 && r == 157 && t == firstTop+i*pitch);
        assert(b == t+height-1 && t > 4 && b < 116);
        assert(i == 0 || t - previousBottom >= 2);
        previousBottom = b;
    }
    /* Exhaustively compare each actual card rectangle to the generated
     * logical touch coordinates (physical pixel / 2). Every slot unique. */
    for (int py=0;py<240;++py) {
        for (int px=0;px<320;++px) {
            int x=px/2, y=py/2, match=-1;
            for (int i=0;i<count;++i) {
                int l,t,r,b;
                rect(i,&l,&t,&r,&b);
                if (x>=l && x<=r && y>=t && y<=b) {
                    assert(match == -1);
                    match=i;
                }
            }
            assert(x<104 || x>157 ? match == -1 : 1);
            if (match>=0) assert(x>=104 && x<=157 && y>4 && y<116);
        }
    }
}
int main(void) {
    assert(DOOMRPG_ESP32_OPTIONS_CARD_COUNT == 3);
    assert(DOOMRPG_ESP32_VIDEO_CARD_COUNT == 4);
    inspect(DoomRPG_esp32OptionsCardRect, 3, 8, 36, 32);
    inspect(DoomRPG_esp32VideoCardRect, 4, 6, 28, 26);
    inspect(DoomRPG_esp32BrightnessCardRect, 5, 6, 22, 21);
    puts("PASS VIDEO Options/Orientation 3x32, VIDEO/Theme 4x26, brightness 5x21 hitboxes");
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="doom-video-nested-") as temp:
    source = Path(temp) / "layout.c"
    binary = Path(temp) / "layout"
    source.write_text(code)
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                    "-I", str(inc), str(source), "-o", str(binary)], check=True)
    subprocess.run([str(binary)], check=True)
print("PASS native VIDEO root/child/back contracts and session-only AUDIO Sound volume")
