#!/usr/bin/env python3
"""P7h4a inverse: exact previous PDM sources before shared transport leaves."""
import hashlib
MIGRATIONS = {
    "ESP32/src/cyd_test_pdm_suite.cpp": [
        [
            "#include \"cyd_test_wire.h\"\n",
            "#include \"cyd_test_wire.h\"\n#include \"cyd_test_pdm_transport.h\"\n",
            1
        ],
        [
            "bool events(Context& c,bool measured) {\n    i2s_event_t e{};\n    unsigned count=0;\n    while(count++<32U && xQueueReceive(c.events,&e,0)==pdTRUE) {\n        if(e.type==I2S_EVENT_DMA_ERROR) ++c.dmaErrors;\n        if(!measured) continue;\n        if(e.type==I2S_EVENT_TX_Q_OVF) ++c.overflows;\n        if(e.type==I2S_EVENT_TX_DONE) {++c.txEvents;c.txBytes+=(uint32_t)e.size;}\n    }\n    return c.dmaErrors==0U && c.overflows==0U;\n}",
            "bool events(Context& c,bool measured) {\n    return CydTestPdmTransport::drain(c.events,measured,32U,0U,\n        c.dmaErrors,c.overflows,c.txEvents,c.txBytes);\n}",
            1
        ],
        [
            "    i2s_config_t config{};\n    config.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);\n    config.sample_rate=kRate;\n    config.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;\n    // Duplicate the mono sample into both slots: no ESP32 mono pair swap.\n    config.channel_format=I2S_CHANNEL_FMT_RIGHT_LEFT;\n    config.communication_format=I2S_COMM_FORMAT_STAND_I2S;\n    config.intr_alloc_flags=0;\n    config.dma_buf_count=kDmaCount;\n    config.dma_buf_len=kBlock;\n    config.use_apll=false;\n    config.tx_desc_auto_clear=true;\n    config.fixed_mclk=0;\n    // IDF 4.4.7 default PCM->PDM conversion is enabled by I2S_MODE_PDM.\n    // Do NOT call i2s_set_pdm_tx_up_sample: its TX-only path gives rx->mux.\n    const esp_err_t installed=i2s_driver_install(kPort,&config,24,&c.events);",
            "    // Duplicate the mono sample into both slots: no ESP32 mono pair swap.\n    const esp_err_t installed=CydTestPdmTransport::install(\n        I2S_CHANNEL_FMT_RIGHT_LEFT,kDmaCount,kBlock,24,&c.events);",
            1
        ],
        [
            "    i2s_pin_config_t pins{};\n    pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;\n    pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;\n    pins.data_out_num=kPin;\n    const esp_err_t routed=i2s_set_pin(kPort,&pins);",
            "    const esp_err_t routed=CydTestPdmTransport::route();",
            1
        ]
    ],
    "ESP32/src/cyd_test_pdm_worker_suite.cpp": [
        [
            "#include \"cyd_test_wire.h\"\n",
            "#include \"cyd_test_wire.h\"\n#include \"cyd_test_pdm_transport.h\"\n",
            1
        ],
        [
            "bool drainEvents(QueueHandle_t q,bool measured) {\n    i2s_event_t e{};\n    for(unsigned n=0;n<40U&&xQueueReceive(q,&e,0)==pdTRUE;++n) {\n        if(e.type==I2S_EVENT_DMA_ERROR)++ctx.errors;\n        if(!measured)continue;\n        if(e.type==I2S_EVENT_TX_Q_OVF)++ctx.overflow;\n        if(e.type==I2S_EVENT_TX_DONE) {\n            if(e.size!=bytes)++ctx.errors;\n            ++ctx.txEvents;ctx.txBytes+=(uint32_t)e.size;\n        }\n    }\n    return !ctx.errors&&!ctx.overflow;\n}",
            "bool drainEvents(QueueHandle_t q,bool measured) {\n    return CydTestPdmTransport::drain(q,measured,40U,bytes,\n        ctx.errors,ctx.overflow,ctx.txEvents,ctx.txBytes);\n}",
            1
        ],
        [
            "        i2s_config_t cfg{};\n        cfg.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);\n        cfg.sample_rate=rate;cfg.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;\n        cfg.channel_format=I2S_CHANNEL_FMT_ONLY_LEFT;\n        cfg.communication_format=I2S_COMM_FORMAT_STAND_I2S;\n        cfg.dma_buf_count=ctx.dmaCount;cfg.dma_buf_len=frames;\n        cfg.tx_desc_auto_clear=true;cfg.use_apll=false;\n        if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK||rtc_gpio_deinit(pin)!=ESP_OK)break;\n        if(i2s_driver_install(port,&cfg,40,&q)!=ESP_OK)break;",
            "        if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK||rtc_gpio_deinit(pin)!=ESP_OK)break;\n        if(CydTestPdmTransport::install(I2S_CHANNEL_FMT_ONLY_LEFT,\n            ctx.dmaCount,frames,40,&q)!=ESP_OK)break;",
            1
        ],
        [
            "        i2s_pin_config_t pins{};\n        pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;\n        pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;pins.data_out_num=pin;\n        routed=true;\n        if(i2s_set_pin(port,&pins)!=ESP_OK)break;",
            "        routed=true;\n        if(CydTestPdmTransport::route()!=ESP_OK)break;",
            1
        ]
    ]
}
SOURCE_BLOBS = {
    "ESP32/src/cyd_test_pdm_suite.cpp": "4d6ca56041c22e47607bdbe53e2495f799e18cd4",
    "ESP32/src/cyd_test_pdm_worker_suite.cpp": "dd52cd7c05b7a205b287018f50ea460134878651"
}
def restore_pdm(path, source):
    for old,new,count in reversed(MIGRATIONS.get(path, ())):
        assert source.count(new)==count, ("missing or changed PDM transport leaf",path,new)
        source=source.replace(new,old)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source
