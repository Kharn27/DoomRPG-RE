#ifndef DOOMRPG_CYD_TEST_PDM_TRANSPORT_H
#define DOOMRPG_CYD_TEST_PDM_TRANSPORT_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <driver/i2s.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <stdint.h>

// Diagnostic-only IDF transport leaves. Callers retain driver/pin/SD
// ownership, core affinity, priming, timing, teardown and stream oracles.
namespace CydTestPdmTransport {
esp_err_t install(i2s_channel_fmt_t channel,uint32_t count,uint32_t frames,
                  int queueDepth,QueueHandle_t* queue);
esp_err_t route();
// exactBytes=0 preserves the stereo historical aggregate-only oracle.
bool drain(QueueHandle_t queue,bool measured,unsigned limit,uint32_t exactBytes,
           uint32_t& errors,uint32_t& overflow,uint32_t& txEvents,uint32_t& txBytes);
}
#endif
#endif
