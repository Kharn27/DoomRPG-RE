#!/usr/bin/env python3
"""P7h5c-b exact inverse to the P7h5c-R diagnostic UI source blobs."""
import hashlib
from cyd_test_ui_inverse import LOAD_SAVE_POLISH, LOAD_SAVE_EXPANSION

MIGRATIONS = {
  "ESP32/src/esp_inventory_ui.cpp": [
    [
      "CydTestResult setup(void*,uint8_t id){return id>=1U&&id<=6U&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;}",
      "CydTestResult setup(void*,uint8_t id){return CydTestFixture_idleCase(id,6U);}",
      1
    ],
    [
      "int teardown(void*,uint8_t){return CydTestFixture_idle();}\n",
      "// Shared read-only idle teardown; never releases a foreign owner.\n",
      1
    ],
    [
      ",setup,step,teardown,",
      ",setup,step,CydTestFixture_idleTeardown,",
      1
    ],
    [
      "!memcmp(&before,&p,sizeof(p))&&heap==heap_caps_get_free_size(MALLOC_CAP_8BIT);",
      "CydTestFixture_uiPlayerExact(&before,&p,&heap);",
      1
    ],
    [
      "memcmp(&before,&p,sizeof(p))||heap!=heap_caps_get_free_size(MALLOC_CAP_8BIT))return CYD_TEST_FAIL;",
      "!CydTestFixture_uiPlayerExact(&before,&p,&heap))return CYD_TEST_FAIL;",
      1
    ]
  ],
  "ESP32/src/esp_arsenal_ui.cpp": [
    [
      "CydTestResult setup(void*,uint8_t id){return id>=1U&&id<=4U&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;}",
      "CydTestResult setup(void*,uint8_t id){return CydTestFixture_idleCase(id,4U);}",
      1
    ],
    [
      "int teardown(void*,uint8_t){return CydTestFixture_idle();}\n",
      "// Shared read-only idle teardown; never releases a foreign owner.\n",
      1
    ],
    [
      ",setup,step,teardown,",
      ",setup,step,CydTestFixture_idleTeardown,",
      1
    ],
    [
      "memcmp(&before,&p,sizeof(p))!=0)return CYD_TEST_FAIL;",
      "!CydTestFixture_uiPlayerExact(&before,&p,nullptr))return CYD_TEST_FAIL;",
      1
    ]
  ],
  "ESP32/src/esp_load_save_ui.cpp": [
    [
      "CydTestResult setupUi(void*,uint8_t id){\n    return id>=1U && id<=8U && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;\n}",
      "CydTestResult setupUi(void*,uint8_t id){\n    return CydTestFixture_idleCase(id,14U);\n}",
      1
    ]
  ],
  "ESP32/include/cyd_test_fixture.h": [
    [
      "#include \"esp_bsp_reader.h\"",
      "#include \"esp_bsp_reader.h\"\n#include \"cyd_test_runner.h\"\n#include \"esp_native_gameplay_player_state.h\"",
      1
    ],
    [
      "int CydTestFixture_idle(void);",
      "int CydTestFixture_idle(void);\n/* Diagnostic UI admissions and exact post-render witness. The caller retains\n * snapshot and heap-baseline timing; NULL heap means no historical heap query. */\nCydTestResult CydTestFixture_idleCase(uint8_t id,uint8_t count);\nint CydTestFixture_idleTeardown(void*,uint8_t);\nint CydTestFixture_uiPlayerExact(const EspNativeGameplayPlayerState* before,\n    const EspNativeGameplayPlayerState* after,const unsigned* heap);",
      1
    ]
  ],
  "ESP32/src/cyd_test_fixture.c": [
    [
      "#include \"cyd_test_fixture.h\"",
      "#include \"cyd_test_fixture.h\"\n#include <esp_heap_caps.h>",
      1
    ],
    [
      "int CydTestFixture_idle(void) { return packIdle() && !EspMapRuntime_isLoaded(); }",
      "int CydTestFixture_idle(void) { return packIdle() && !EspMapRuntime_isLoaded(); }\n/* The UI suites share read-only admission and final exact checks, not a\n * synthetic render path. In particular Arsenal retains both real draws before\n * comparison, and Hub retains its single pre-loop heap baseline. */\n__attribute__((noinline,noclone))\nCydTestResult CydTestFixture_idleCase(uint8_t id,uint8_t count) {\n    return id>=1U && id<=count && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;\n}\nint CydTestFixture_idleTeardown(void* context,uint8_t id) {\n    (void)context;(void)id;\n    return CydTestFixture_idle();\n}\n__attribute__((noinline,noclone))\nint CydTestFixture_uiPlayerExact(const EspNativeGameplayPlayerState* before,\n    const EspNativeGameplayPlayerState* after,const unsigned* heap) {\n    return memcmp(before,after,sizeof(*after))==0 &&\n        (!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT));\n}",
      1
    ]
  ]
}
MIGRATIONS["ESP32/src/esp_load_save_ui.cpp"].extend(LOAD_SAVE_POLISH+LOAD_SAVE_EXPANSION)
MIGRATIONS["ESP32/src/esp_inventory_ui.cpp"].extend([('void compose(Band& b,const EspNativeGameplayPlayerState& p,unsigned focus,bool bright){', '// Missing cards share one neutral face; the acquired variants retain their\n// immutable colored art. The yellow slot is one row taller, so repeat only\n// the last edge row rather than scale or shift the logo.\nvoid disabledKey(Band& b,unsigned id){\n    const auto q=EspInventoryUi_rect(id);\n    if(!overlaps(q,b.top,b.rows))return;\n    static_assert(sizeof(kInventoryDisabledKey)==46U*22U/2U,"disabled key ABI");\n    for(int y=q.t>b.top?q.t:b.top;y<q.b&&y<b.top+b.rows;++y){\n        const unsigned sy=(unsigned)(y-q.t)<22U?(unsigned)(y-q.t):21U;\n        for(unsigned x=0;x<46U;++x){\n            const unsigned packed=kInventoryDisabledKey[sy*23U+x/2U];\n            const unsigned v=((x&1U)?packed&15U:packed>>4)*153U/15U;\n            b.pixel(q.l+(int)x,y,(uint16_t)(((v>>3)<<11)|((v>>2)<<5)|(v>>3)));\n        }\n    }\n}\nvoid compose(Band& b,const EspNativeGameplayPlayerState& p,unsigned focus,bool bright){', 1), ('b.dim(EspInventoryUi_rect(16U+i));', 'disabledKey(b,16U+i);', 1)])
MIGRATIONS["ESP32/src/esp_inventory_ui.cpp"].append(('    EspNativeGameplayPlayerState p{};p.active=1;', '    EspNativeGameplayPlayerState p{};p.active=1;p.param1=20U|(30U<<8)|(8U<<16)|(15U<<24);', 1))
SOURCE_BLOBS = {
  "ESP32/src/esp_inventory_ui.cpp": "4b238d303acff1a24eb17fdcec1e05a44a88c74d",
  "ESP32/src/esp_arsenal_ui.cpp": "a65bbc3b0261d1dab75370fea0df81fb5a3843d7",
  "ESP32/src/esp_load_save_ui.cpp": "b78f9876c771155b42ea4e072f583dac4aff6ea3",
  "ESP32/include/cyd_test_fixture.h": "b99b92c8a725c0b2447d5a5826ee04a065456569",
  "ESP32/src/cyd_test_fixture.c": "8a01629dc9cfe05db92450c3c99d001e37389299"
}

def restore_ui_state(path, source):
    if path.endswith("/esp_inventory_ui.cpp"):
        from death_recovery_v15_history import restore_pre_v15
        source=restore_pre_v15("esp_inventory_ui.cpp",source.encode()).decode()
    for old,new,count in reversed(MIGRATIONS[path]):
        assert source.count(new)==count, (path, new)
        source=source.replace(new,old)
    data=source.encode()
    assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source
