#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_pdm_transport.h"

namespace CydTestPdmTransport {
__attribute__((noinline))
esp_err_t install(i2s_channel_fmt_t channel,uint32_t count,uint32_t frames,
                  int queueDepth,QueueHandle_t* queue) {
    i2s_config_t cfg{};
    cfg.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);
    cfg.sample_rate=22050U;
    cfg.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
    cfg.channel_format=channel;
    cfg.communication_format=I2S_COMM_FORMAT_STAND_I2S;
    cfg.intr_alloc_flags=0;
    cfg.dma_buf_count=count;
    cfg.dma_buf_len=frames;
    cfg.use_apll=false;
    cfg.tx_desc_auto_clear=true;
    cfg.fixed_mclk=0;
    // IDF 4.4.7 PCM->PDM conversion is enabled by I2S_MODE_PDM.
    // Do NOT call i2s_set_pdm_tx_up_sample: TX-only path accesses rx->mux.
    return i2s_driver_install(I2S_NUM_0,&cfg,queueDepth,queue);
}
__attribute__((noinline))
esp_err_t route() {
    i2s_pin_config_t pins{};
    pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;
    pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;
    pins.data_out_num=26;
    return i2s_set_pin(I2S_NUM_0,&pins);
}
__attribute__((noinline))
bool drain(QueueHandle_t queue,bool measured,unsigned limit,uint32_t exactBytes,
           uint32_t& errors,uint32_t& overflow,uint32_t& txEvents,uint32_t& txBytes) {
    i2s_event_t e{};
    for(unsigned n=0;n<limit&&xQueueReceive(queue,&e,0)==pdTRUE;++n) {
        if(e.type==I2S_EVENT_DMA_ERROR)++errors;
        if(!measured)continue;
        if(e.type==I2S_EVENT_TX_Q_OVF)++overflow;
        if(e.type==I2S_EVENT_TX_DONE) {
            if(exactBytes&&e.size!=exactBytes)++errors;
            ++txEvents;txBytes+=(uint32_t)e.size;
        }
    }
    return !errors&&!overflow;
}
}
#endif
