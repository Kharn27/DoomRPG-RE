#!/usr/bin/env python3
"""P7h3a: exact inverse to the pre-consolidation script source blobs."""
import hashlib
MIGRATIONS = {
    "ESP32/src/cyd_test_script_dialog.c": [
        [
            "static int snapshotWorld(uint32_t out[4]) {\n    const EspMapStateView* map = EspMapState_view();\n    const EspMapLineStateView* lines = EspMapLineState_view();\n    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();\n    const EspMapAutomapStateView* automap = EspMapAutomapState_view();\n    if (!map || !lines || !sprites || !automap) return 0;\n    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;\n    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;\n    return 1;\n}\n\nstatic int invariants(void) {\n    uint32_t now[4];\n    Render_t* render = EspNativeRootOwners_live()->render;\n    return render && !render->shapeData && !render->mediaTexels &&\n           Esp32PlatformVideo_framebufferSizeBytes() == 38400U &&\n           !EspAssetPack_isOpen() && !EspNativeGameplayDialog_isActive() &&\n           !EspNativeGameplayStore_isActive() &&\n           !EspNativeGameplayStore_closePending() &&\n           memcmp(&originalRng, EspNativeProcessRng_live(), sizeof(originalRng)) == 0 &&\n           snapshotWorld(now) && memcmp(now, world, sizeof(now)) == 0;\n}",
            "static int invariants(void) {\n    Render_t* render = EspNativeRootOwners_live()->render;\n    return CydTestScript_worldExact(render,&originalRng,world);\n}",
            1
        ],
        [
            "#include \"cyd_test_live.h\"\n",
            "#include \"cyd_test_live.h\"\n#include \"cyd_test_script_common.h\"\n",
            1
        ],
        [
            "snapshotWorld(",
            "CydTestScript_snapshotWorld(",
            3
        ]
    ],
    "ESP32/src/cyd_test_script_preview.c": [
        [
            "static int snapshotWorld(uint32_t out[4]) {\n    const EspMapStateView* map = EspMapState_view();\n    const EspMapLineStateView* lines = EspMapLineState_view();\n    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();\n    const EspMapAutomapStateView* automap = EspMapAutomapState_view();\n    if (!map || !lines || !sprites || !automap) return 0;\n    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;\n    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;\n    return 1;\n}\n\n\nstatic int p3eArrival(",
            "static int p3eArrival(",
            1
        ],
        [
            "    uint32_t now[4];\n    Render_t* render=EspNativeRootOwners_live()->render;\n    return b&&render&&!render->shapeData&&!render->mediaTexels&&\n        Esp32PlatformVideo_framebufferSizeBytes()==38400U&&\n        !EspAssetPack_isOpen()&&!EspNativeGameplayDialog_isActive()&&\n        !EspNativeGameplayStore_isActive()&&!EspNativeGameplayStore_closePending()&&\n        !memcmp(&b->rng,EspNativeProcessRng_live(),sizeof(b->rng))&&\n        snapshotWorld(now)&&!memcmp(now,b->world,sizeof(now))&&",
            "    Render_t* render=EspNativeRootOwners_live()->render;\n    return b&&CydTestScript_worldExact(render,&b->rng,b->world)&&",
            1
        ],
        [
            "#include \"cyd_test_live.h\"\n",
            "#include \"cyd_test_live.h\"\n#include \"cyd_test_script_common.h\"\n",
            1
        ],
        [
            "snapshotWorld(",
            "CydTestScript_snapshotWorld(",
            1
        ]
    ]
}
SOURCE_BLOBS = {
    "ESP32/src/cyd_test_script_dialog.c": "881d30039ee97a775c85a26cd1f9c506bc88a46d",
    "ESP32/src/cyd_test_script_preview.c": "d4dd5edccd9acc3024a0954ebc4f74ede30a8506"
}
def restore_script(path, source):
    for old,new,count in reversed(MIGRATIONS.get(path, ())):
        assert source.count(new)==count, ("missing or changed script common leaf",path,new)
        source=source.replace(new,old)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source

# P7h3b: undo SELECT pagination consolidation before P7h3a world helpers.
MIGRATIONS["ESP32/src/cyd_test_script_dialog.c"].extend([
    [
        "static int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {",
        "/* Preserve each historical caller's initialization and the post-action\n * limit: action 201 is performed but must never qualify as a close. */\nstatic __attribute__((noinline,noclone)) int selectUntilClose(\n    EspNativeGameplayDialogClose* close, EspNativeGameplayDialogInputStatus* input,\n    int clearBeforeAction) {\n    unsigned clicks=0U;\n    do {\n        if(clearBeforeAction)memset(close,0,sizeof(*close));\n        *input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);\n        if(++clicks>200U)return 0;\n    } while(*input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);\n    return 1;\n}\n\nstatic int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {",
        1
    ],
    [
        "    unsigned clicks = 0U;\n    if (!EspNativeGameplayPlayerState_snapshot(&before) ||",
        "    if (!EspNativeGameplayPlayerState_snapshot(&before) ||",
        1
    ],
    [
        "    do {\n        memset(&close, 0, sizeof(close));\n        input = EspNativeGameplayDialog_handleAction(\n            ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);\n        if (++clicks > 200U) return 0;\n    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);",
        "    if (!selectUntilClose(&close,&input,1)) return 0;",
        1
    ],
    [
        "    unsigned clicks = 0;\n    do {\n        memset(&close, 0, sizeof(close));\n        input = EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);\n        if (++clicks > 200U) return 0;\n    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);",
        "    if(!selectUntilClose(&close,&input,1))return 0;",
        1
    ],
    [
        "    unsigned clicks=0;\n    do{\n        input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&close);\n        if(++clicks>200U)return 0;\n    }while(input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);",
        "    if(!selectUntilClose(&close,&input,0))return 0;",
        1
    ]
])

# P7h3b-R: invert the smaller enum-returning leaf before P7h3b.
MIGRATIONS["ESP32/src/cyd_test_script_dialog.c"].extend([
    [
        "/* Preserve each historical caller's initialization and the post-action\n * limit: action 201 is performed but must never qualify as a close. */\nstatic __attribute__((noinline,noclone)) int selectUntilClose(\n    EspNativeGameplayDialogClose* close, EspNativeGameplayDialogInputStatus* input,\n    int clearBeforeAction) {\n    unsigned clicks=0U;\n    do {\n        if(clearBeforeAction)memset(close,0,sizeof(*close));\n        *input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);\n        if(++clicks>200U)return 0;\n    } while(*input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);\n    return 1;\n}",
        "/* handleAction clears the entire close output before any inspection.\n * -1 is the test-only budget refusal, distinct from INPUT_INVALID.\n * Action 201 is still performed but must never qualify as a close. */\nstatic __attribute__((noinline,noclone)) int selectUntilClose(\n    EspNativeGameplayDialogClose* close) {\n    for(unsigned clicks=0U;;++clicks){\n        const int input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);\n        if(clicks==200U)return -1;\n        if(input!=ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN)return input;\n    }\n}",
        1
    ],
    [
        "    EspNativeGameplayDialogInputStatus input;",
        "    int input;",
        3
    ],
    [
        "    if (!selectUntilClose(&close,&input,1)) return 0;",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;",
        1
    ],
    [
        "    if(!selectUntilClose(&close,&input,1))return 0;\n    printf",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;\n    printf",
        1
    ],
    [
        "    if(!selectUntilClose(&close,&input,0))return 0;\n    return input",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;\n    return input",
        1
    ]
])
