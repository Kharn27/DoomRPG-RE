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
        ],
        [
            "bool knownFixtureExit() {\n    EspMapEventRef ref{};\n    EspMapEventDescriptor desc{};\n    EspMapByteCode code{};\n    EspMapTopologyEntityRef entity{};\n    uint8_t open=1U;\n    return EspMapEvents_findByTile(entranceSpawn,&ref)&&\n        EspMapEvents_describe(&ref,&desc)&&desc.commandCount==1U&&\n        desc.firstCommandIndex==262U&&EspMapEvents_getCommand(&desc,0U,&code)&&\n        code.id==ESP_MAP_OPCODE_CLOSELINE&&code.arg1==258U&&code.arg2==176U&&\n        EspMapLineState_getOpen(258U,&open)&&!open&&\n        EspMapTopologyQuery_findLinkedOnTile(entranceSpawn,0xffffU,&entity)==0;\n}",
            "// A reviewed spawn event: Entrance has no index requirement, while\n// Junction Destroyed must match event 21. Neither may open a line.\n__attribute__((noinline,noclone)) bool closedSpawnLine(uint16_t tile,uint16_t eventIndex,\n    uint16_t command,uint16_t line,uint16_t arg2) {\n    EspMapEventRef ref{};\n    EspMapEventDescriptor desc{};\n    EspMapByteCode code{};\n    uint8_t open=1U;\n    return EspMapEvents_findByTile(tile,&ref)&&(eventIndex==0xffffU||ref.index==eventIndex)&&\n        EspMapEvents_describe(&ref,&desc)&&desc.commandCount==1U&&\n        desc.firstCommandIndex==command&&EspMapEvents_getCommand(&desc,0U,&code)&&\n        code.id==ESP_MAP_OPCODE_CLOSELINE&&code.arg1==line&&code.arg2==arg2&&\n        EspMapLineState_getOpen(line,&open)&&!open;\n}\nbool knownFixtureExit() {\n    EspMapTopologyEntityRef entity{};\n    return closedSpawnLine(entranceSpawn,0xffffU,262U,258U,176U)&&\n        EspMapTopologyQuery_findLinkedOnTile(entranceSpawn,0xffffU,&entity)==0;\n}",
            1
        ],
        [
            "__attribute__((noinline)) bool planFixtureMove(uint8_t action,uint16_t src,\n                                               uint16_t dst,bool setup) {\n    EspNativeGameplayInputState probe{};\n    EspNativeGameplayMoveResult plan{};\n    EspPlayerViewState before{},after{};\n    probe.action=action;probe.active=1;probe.pending=1;probe.sequence=1;\n    const auto status=EspNativeGameplayDispatch_prepareMove(&probe,&before,&after,&plan);\n    const bool clear=status==ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED&&\n        plan.sourceTile==src&&plan.destTile==dst&&\n        (setup?knownFixtureExit():emptyMoveTile(src))&&emptyMoveTile(dst);\n    if(!clear)Serial.printf(\"[CYDTEST] PDM-MOVE-PLAN-REFUSED setup=%u action=%u from=%u to=%u plannedFrom=%u plannedTo=%u dispatch=%u collision=%u\\n\",\n        (unsigned)setup,(unsigned)action,(unsigned)src,(unsigned)dst,\n        (unsigned)plan.sourceTile,(unsigned)plan.destTile,(unsigned)status,(unsigned)plan.collisionStatus);\n    return clear;\n}",
            "enum MovePlanPolicy : uint8_t { EntranceLive, EntranceSetup, ActivePath };\n__attribute__((noinline,noclone)) bool planMove(uint8_t action,uint16_t src,\n                                               uint16_t dst,MovePlanPolicy policy) {\n    EspNativeGameplayInputState probe{};\n    EspNativeGameplayMoveResult plan{};\n    EspPlayerViewState before{},after{};\n    probe.action=action;probe.active=1;probe.pending=1;probe.sequence=1;\n    const auto status=EspNativeGameplayDispatch_prepareMove(&probe,&before,&after,&plan);\n    const bool prepared=status==ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED&&\n        plan.sourceTile==src&&plan.destTile==dst;\n    // The active path checks its reviewed event/topology in the caller.\n    if(policy==ActivePath)return prepared;\n    const bool setup=policy==EntranceSetup;\n    const bool clear=prepared&&(setup?knownFixtureExit():emptyMoveTile(src))&&emptyMoveTile(dst);\n    if(!clear)Serial.printf(\"[CYDTEST] PDM-MOVE-PLAN-REFUSED setup=%u action=%u from=%u to=%u plannedFrom=%u plannedTo=%u dispatch=%u collision=%u\\n\",\n        (unsigned)setup,(unsigned)action,(unsigned)src,(unsigned)dst,\n        (unsigned)plan.sourceTile,(unsigned)plan.destTile,(unsigned)status,(unsigned)plan.collisionStatus);\n    return clear;\n}",
            1
        ],
        [
            "!planFixtureMove(action,src,dst,setup)",
            "!planMove(action,src,dst,setup?EntranceSetup:EntranceLive)",
            1
        ],
        [
            "!planFixtureMove(ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,moveOrigin,moveNeighbor,false)",
            "!planMove(ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,moveOrigin,moveNeighbor,EntranceLive)",
            1
        ],
        [
            "__attribute__((noinline)) bool planActiveMove(uint16_t src,uint16_t dst) {\n    EspNativeGameplayInputState probe{};EspNativeGameplayMoveResult plan{};\n    EspPlayerViewState before{},after{};\n    probe.action=ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD;probe.active=1;probe.pending=1;probe.sequence=1;\n    return EspNativeGameplayDispatch_prepareMove(&probe,&before,&after,&plan)==ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED&&\n        plan.sourceTile==src&&plan.destTile==dst;\n}\n// Source /junction_destroyed.bsp CRC 04cf8f8a, spawn665, dir128.",
            "// Source /junction_destroyed.bsp CRC 04cf8f8a, spawn665, dir128.",
            1
        ],
        [
            "bool activeSpawnExit() {\n    EspMapEventRef ref{};EspMapEventDescriptor d{};EspMapByteCode code{};\n    uint8_t open=1;\n    return EspMapEvents_findByTile(activeSpawn,&ref)&&ref.index==21U&&\n        EspMapEvents_describe(&ref,&d)&&d.firstCommandIndex==104U&&d.commandCount==1U&&\n        EspMapEvents_getCommand(&d,0,&code)&&code.id==ESP_MAP_OPCODE_CLOSELINE&&\n        code.arg1==42U&&code.arg2==208U&&EspMapLineState_getOpen(42U,&open)&&!open;\n}",
            "bool activeSpawnExit() {\n    return closedSpawnLine(activeSpawn,21U,104U,42U,208U);\n}",
            1
        ],
        [
            "!planActiveMove(hop.from,hop.to)",
            "!planMove(ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,hop.from,hop.to,ActivePath)",
            1
        ],
        [
            "// Core1 only: actual input classifier, dispatcher and rendered rotation.",
            "// Read-only witness over the actual native records, never a copied arena.\n// Caller has already admitted count/records for the initial fingerprint.\n__attribute__((noinline,noclone)) uint32_t monsterRecordsHash(\n    const EspNativeGameplayMonsterView* monsters) {\n    return hashBytes(2166136261U,reinterpret_cast<const uint8_t*>(monsters->records),\n        monsters->count*sizeof(*monsters->records));\n}\n__attribute__((noinline,noclone)) bool monsterExact(\n    const EspNativeGameplayMonsterView* monsters,uint32_t count,\n    uint32_t records,uint32_t position) {\n    return monsters&&monsters->count==count&&monsters->records&&\n        monsterRecordsHash(monsters)==records&&\n        EspNativeGameplayMonsterPosition_fingerprint()==position;\n}\n// Core1 only: actual input classifier, dispatcher and rendered rotation.",
            1
        ],
        [
            "const uint32_t recordsBefore=count?hashBytes(2166136261U,\n        reinterpret_cast<const uint8_t*>(monsters->records),\n        count*sizeof(*monsters->records)):0U;",
            "const uint32_t recordsBefore=count?monsterRecordsHash(monsters):0U;",
            1
        ],
        [
            "(count&&(!monsters||monsters->count!=count||!monsters->records||\n          hashBytes(2166136261U,reinterpret_cast<const uint8_t*>(monsters->records),\n          count*sizeof(*monsters->records))!=recordsBefore||\n          EspNativeGameplayMonsterPosition_fingerprint()!=posBefore)))return false;",
            "(count&&!monsterExact(monsters,count,recordsBefore,posBefore)))return false;",
            1
        ],
        [
            "const uint32_t monsterRecords=hashBytes(2166136261U,\n        reinterpret_cast<const uint8_t*>(monsters->records),\n        monsters->count*sizeof(*monsters->records));",
            "const uint32_t monsterRecords=monsterRecordsHash(monsters);",
            1
        ],
        [
            "!monsters||monsters->count!=30U||!monsters->records||\n       hashBytes(2166136261U,reinterpret_cast<const uint8_t*>(monsters->records),\n          monsters->count*sizeof(*monsters->records))!=monsterRecords||\n       EspNativeGameplayMonsterPosition_fingerprint()!=monsterPos||",
            "!monsterExact(monsters,30U,monsterRecords,monsterPos)||",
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
