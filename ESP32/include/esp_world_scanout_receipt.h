#ifndef DOOMRPG_ESP32_WORLD_SCANOUT_RECEIPT_H
#define DOOMRPG_ESP32_WORLD_SCANOUT_RECEIPT_H

#include <stdint.h>

/* Value-only ABI shared by the physical presenter and transaction owners.
 * FULL_TRANSFER_RETURNED witnesses synchronous driver completion, not
 * optical/GRAM acknowledgement or successful logical publication. */
typedef uint8_t Esp32PlatformVideoWorldReceipt;
enum {
    ESP_WORLD_SCANOUT_NOT_ATTEMPTED = 0,
    ESP_WORLD_SCANOUT_INDETERMINATE = 1,
    ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED = 2
};

#endif
