#ifndef ESP_NATIVE_HELP_MAP_PREVIEW_H
#define ESP_NATIVE_HELP_MAP_PREVIEW_H
#include <stdint.h>
#define ESP_HELP_MAP_PREVIEW_W 144
#define ESP_HELP_MAP_PREVIEW_H 68
/* Read-only Entrance preview, one HELP-owned miniature, no global world. */
int EspNativeHelpMapPreview_prepare(void);
const uint16_t* EspNativeHelpMapPreview_pixels(void);
void EspNativeHelpMapPreview_reset(void);
#endif
