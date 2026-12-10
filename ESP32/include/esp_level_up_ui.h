#ifndef ESP_LEVEL_UP_UI_H
#define ESP_LEVEL_UP_UI_H
#include <stddef.h>
#include <stdint.h>
#include "esp_native_gameplay_level_up.h"
#ifdef __cplusplus
extern "C" {
#endif
enum { ESP_LU_WIDTH=320, ESP_LU_HEIGHT=240, ESP_LU_ROWS=8,
       ESP_LU_PIXELS=2560, ESP_LU_BYTES=5120, ESP_LU_BANDS=30,
       ESP_LU_HEALTH_X=75, ESP_LU_HEALTH_Y=176,
       ESP_LU_HEALTH_W=169, ESP_LU_HEALTH_H=15 };
#define ESP_LU_BASE_PATH "/doomrpg/img/base_p1.rgb565"
#define ESP_LU_HEALTH_PATH "/doomrpg/img/health_restored_p1.rgb565"
extern const uint32_t EspLevelUpUi_baseCrc[ESP_LU_BANDS];
extern const uint32_t EspLevelUpUi_healthCrc[ESP_LU_HEALTH_H];
uint32_t EspLevelUpUi_crc(const void* bytes,size_t size);
/* Same immutable LEVEL UP ROM, no level event or overlay required. */
int EspLevelUpUi_decodeArtworkBand(uint16_t* pixels,size_t count,unsigned block);
int EspLevelUpUi_validate(const EspNativeGameplayLevelUpView* view);
/* Native XP results retain LAST level deltas, not the aggregate delta.
 * Thus the graphical header and old values describe the final level. */
int EspLevelUpUi_composeBand(uint16_t* pixels,size_t count,int top,
                            const EspNativeGameplayLevelUpView* view);
int EspLevelUpUi_present(const EspNativeGameplayLevelUpView* view);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspLevelUpUi_draw(TFT_eSPI*,const EspNativeGameplayLevelUpView*);
#endif
#endif
