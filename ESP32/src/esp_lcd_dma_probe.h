#pragma once
#include <stdint.h>
class TFT_eSPI;
/* Sampled complete world frame only, same main task. True means pixels
 * sent once (or safe repaint) and SPI2 returned to Arduino. False means
 * no ownership acquired, caller sends the ordinary frame. */
bool EspLcdDmaProbe_gameplay(TFT_eSPI& display, const uint16_t* fb);
