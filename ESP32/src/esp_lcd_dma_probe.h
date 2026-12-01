#pragma once
#include <stdint.h>
class TFT_eSPI;
/* Only call after a successful full legal screen and before menu/audio.
 * On return SPIClass owns SPI2 again; no IDF bus, descriptor or buffer lives. */
void EspLcdDmaProbe_boot(TFT_eSPI& display, const uint16_t* fb);
