#pragma once
#include <stdint.h>
// Coordinates on the physical 320x240 LCD.
typedef struct { uint16_t x,y,w,h; } UacRect;
static const UacRect UAC_UAC_BADGE = {96,0,129,23};
static const UacRect UAC_LAMP_TOP_LEFT = {19,1,63,18};
static const UacRect UAC_LAMP_TOP_RIGHT = {239,1,60,18};
static const UacRect UAC_TITLE_FIN_DE_NIVEAU = {29,20,263,36};
static const UacRect UAC_FLAG_UAC = {10,52,29,100};
static const UacRect UAC_WINDOW_MARS = {282,52,31,102};
static const UacRect UAC_LAMP_SIDE_LEFT = {13,156,19,12};
static const UacRect UAC_LAMP_SIDE_RIGHT = {289,156,21,12};
static const UacRect UAC_BANNER_MISSION_ACCOMPLIE = {22,163,277,40};
static const UacRect UAC_BUTTON_CONTINUE = {69,202,182,37};
static const UacRect UAC_ROW_TIME = {51,54,219,17};
static const UacRect UAC_ROW_ENEMIES = {51,71,219,17};
static const UacRect UAC_ROW_SECRETS = {51,88,219,16};
static const UacRect UAC_ROW_ITEMS = {51,104,219,18};
static const UacRect UAC_ROW_XP = {51,126,219,16};
static const UacRect UAC_ROW_CREDITS = {51,142,219,17};
static const UacRect UAC_SEPARATOR = {52,122,216,4};
static const UacRect UAC_STATS_PANEL_FRAME = {40,52,240,112};
static const UacRect UAC_FRAME_TOP = {0,0,320,54};
static const UacRect UAC_FRAME_LEFT = {0,54,47,110};
static const UacRect UAC_FRAME_RIGHT = {274,54,46,110};
static const UacRect UAC_FRAME_BOTTOM = {0,164,320,76};
static const UacRect UAC_ICON_TIME = {61,54,18,16};
static const UacRect UAC_ICON_ENEMIES = {61,72,19,15};
static const UacRect UAC_ICON_SECRETS = {60,89,20,14};
static const UacRect UAC_ICON_ITEMS = {60,105,21,15};
static const UacRect UAC_ICON_XP = {60,127,22,14};
static const UacRect UAC_ICON_CREDITS = {59,143,21,15};
static const UacRect UAC_ICON_PLAY = {99,210,17,17};
static const UacRect UAC_CONTINUE_HITBOX = {69,202,182,37};
