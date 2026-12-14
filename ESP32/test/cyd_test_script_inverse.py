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
def restore_script_prior(path, source):
    for old,new,count in reversed(MIGRATIONS.get(path, ())):
        assert source.count(new)==count, ("missing or changed script common leaf",path,new)
        source=source.replace(new,old)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source

# P7h3b-R: direct final-to-P7h3a migration. Every replacement is present
# in the current source, so the existing per-leaf mutant loop is meaningful.
MIGRATIONS["ESP32/src/cyd_test_script_dialog.c"].extend([
    [
        "static int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {",
        "/* handleAction clears the entire close output before any inspection.\n * -1 is the test-only budget refusal, distinct from INPUT_INVALID.\n * Action 201 is still performed but must never qualify as a close. */\nstatic __attribute__((noinline,noclone)) int selectUntilClose(\n    EspNativeGameplayDialogClose* close) {\n    for(unsigned clicks=0U;;++clicks){\n        const int input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,close);\n        if(clicks==200U)return -1;\n        if(input!=ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN)return input;\n    }\n}\n\nstatic int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {",
        1
    ],
    [
        "    EspNativeGameplayDialogInputStatus input;",
        "    int input;",
        3
    ],
    [
        "    unsigned clicks = 0U;\n    if (!EspNativeGameplayPlayerState_snapshot(&before) ||",
        "    if (!EspNativeGameplayPlayerState_snapshot(&before) ||",
        1
    ],
    [
        "    do {\n        memset(&close, 0, sizeof(close));\n        input = EspNativeGameplayDialog_handleAction(\n            ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);\n        if (++clicks > 200U) return 0;\n    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);\n    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;\n    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||",
        1
    ],
    [
        "    unsigned clicks = 0;\n    do {\n        memset(&close, 0, sizeof(close));\n        input = EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);\n        if (++clicks > 200U) return 0;\n    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);\n    printf",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;\n    printf",
        1
    ],
    [
        "    unsigned clicks=0;\n    do{\n        input=EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&close);\n        if(++clicks>200U)return 0;\n    }while(input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);\n    return input",
        "    input=selectUntilClose(&close);\n    if(input<0)return 0;\n    return input",
        1
    ]
])

# P7h5b is a separate stage: two h3b pagination leaves are nested
# in the newer provenance changes. Exercise each inverse on its own input.
MODAL_MIGRATIONS = {
    "ESP32/src/cyd_test_script_dialog.c": [
    [
        "static int scriptEquals(const EspMapScriptStateSnapshot* expected) {\n    return EspMapScriptState_snapshot(&afterScript) &&\n           memcmp(expected, &afterScript, sizeof(afterScript)) == 0;\n}",
        "/* Keep the existing per-family scratch and compare the entire snapshot,\n * including its identity, lengths, reserved and unused storage bytes. */\nstatic __attribute__((noinline,noclone)) int scriptEquals(\n    const EspMapScriptStateSnapshot* expected, EspMapScriptStateSnapshot* actual) {\n    return EspMapScriptState_snapshot(actual) &&\n           memcmp(expected, actual, sizeof(*actual)) == 0;\n}\nstatic __attribute__((noinline,noclone)) int playerScriptExact(\n    const EspNativeGameplayPlayerState* player,const EspMapScriptStateSnapshot* script) {\n    return playerEquals(player) && scriptEquals(script,&afterScript);\n}\nstatic __attribute__((noinline,noclone)) int closeMatches(\n    int input,const EspNativeGameplayDialogClose* close,uint16_t event,uint8_t offset) {\n    return input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME &&\n        close->sourceEventIndex==event && close->sourceCommandOffset==offset;\n}\n/* Independent test oracle, not the production state setter. */\nstatic __attribute__((noinline,noclone)) void expectedState(\n    EspMapScriptStateSnapshot* s,uint16_t event,uint8_t state) {\n    unsigned shift=4U*(event&1U);\n    s->storage[event>>1U]=(uint8_t)((s->storage[event>>1U]&~(15U<<shift))|(state<<shift));\n}\nstatic __attribute__((noinline,noclone)) void resetModalOwners(void) {\n    EspNativeGameplayDialog_reset();\n    EspNativeGameplayStore_reset();\n    EspNativeGameplayEventChain_reset();\n    EspNativeGameplayNotePrefix_reset();\n}",
        1
    ],
    [
        "ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK || !playerEquals(&before) ||\n        !scriptEquals(&beforeScript)",
        "ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK || !playerScriptExact(&before,&beforeScript)",
        1
    ],
    [
        "\n        !playerEquals(&before) || !scriptEquals(&beforeScript)",
        "\n        !playerScriptExact(&before,&beforeScript)",
        1
    ],
    [
        "int exact = playerEquals(&expected) && scriptEquals(&beforeScript)",
        "int exact = playerScriptExact(&expected,&beforeScript)",
        1
    ],
    [
        "               playerEquals(&before) && scriptEquals(&beforeScript)",
        "               playerScriptExact(&before,&beforeScript)",
        1
    ],
    [
        "!playerEquals(&expected) || !scriptEquals(&beforeScript)",
        "!playerScriptExact(&expected,&beforeScript)",
        1
    ],
    [
        "playerEquals(&player) && scriptEquals(&beforeScript)",
        "playerScriptExact(&player,&beforeScript)",
        1
    ],
    [
        "playerEquals(&originalPlayer)&&\n        scriptEquals(&originalScript)",
        "playerScriptExact(&originalPlayer,&originalScript)",
        1
    ],
    [
        "!playerEquals(&p2Expected) || !scriptEquals(&beforeScript)",
        "!playerScriptExact(&p2Expected,&beforeScript)",
        3
    ],
    [
        "!playerEquals(&seed) || !scriptEquals(&beforeScript)",
        "!playerScriptExact(&seed,&beforeScript)",
        2
    ],
    [
        "EspMapScriptState_snapshot(&b->actualScript)&&\n        memcmp(&b->expectedScript,&b->actualScript,sizeof(b->actualScript))==0",
        "scriptEquals(&b->expectedScript,&b->actualScript)",
        1
    ],
    [
        "input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||\n        close.sourceEventIndex != DOCTOR || close.sourceCommandOffset != offset",
        "!closeMatches(input,&close,DOCTOR,offset)",
        1
    ],
    [
        "input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||\n        close.sourceEventIndex != c->event || close.sourceCommandOffset != offset",
        "!closeMatches(input,&close,c->event,offset)",
        1
    ],
    [
        "input==ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME&&\n        close.sourceEventIndex==f->event&&close.sourceCommandOffset==offset",
        "closeMatches(input,&close,f->event,offset)",
        1
    ],
    [
        "        beforeScript.storage[0] = (uint8_t)((old & 15U) | (nextState << 4U));",
        "        expectedState(&beforeScript,DOCTOR,nextState);",
        1
    ],
    [
        "\n    beforeScript.storage[0] = (uint8_t)((beforeScript.storage[0] & 15U) | (nextState << 4U));",
        "\n    expectedState(&beforeScript,DOCTOR,nextState);",
        1
    ],
    [
        "static void p2ExpectedState(uint16_t event, uint8_t state) {\n    unsigned shift = 4U * (event & 1U);\n    beforeScript.storage[event >> 1U] =\n        (uint8_t)((beforeScript.storage[event >> 1U] & ~(15U << shift)) | (state << shift));\n}\n\nstatic void p2ExpectedRemoved(",
        "static void p2ExpectedRemoved(",
        1
    ],
    [
        "p2ExpectedState(26U,1U);",
        "expectedState(&beforeScript,26U,1U);",
        1
    ],
    [
        "p2ExpectedState(48U,1U);",
        "expectedState(&beforeScript,48U,1U);",
        1
    ],
    [
        "p2ExpectedState(c->event,c->finalState);",
        "expectedState(&beforeScript,c->event,c->finalState);",
        1
    ],
    [
        "static void giveState(EspMapScriptStateSnapshot* s,uint16_t event,uint8_t state){\n    unsigned shift=4U*(event&1U);\n    s->storage[event>>1U]=(uint8_t)((s->storage[event>>1U]&~(15U<<shift))|(state<<shift));\n}\nstatic int giveExact(",
        "static int giveExact(",
        1
    ],
    [
        "giveState(&b->expectedScript,",
        "expectedState(&b->expectedScript,",
        2
    ],
    [
        "    EspNativeGameplayDialog_reset();\n    EspNativeGameplayStore_reset();\n    EspNativeGameplayEventChain_reset();\n    EspNativeGameplayNotePrefix_reset();\n    return EspNativeGameplayPlayerState_restore",
        "    resetModalOwners();\n    return EspNativeGameplayPlayerState_restore",
        1
    ],
    [
        "        EspNativeGameplayDialog_reset();\n        EspNativeGameplayStore_reset();\n        EspNativeGameplayEventChain_reset();\n        EspNativeGameplayNotePrefix_reset();",
        "        resetModalOwners();",
        1
    ]
]
}
MODAL_SOURCE_BLOBS = {
    "ESP32/src/cyd_test_script_dialog.c": "a2ad6c5ecf9e1b5dc6348ac0e37d0c523d656528"
}
def restore_script_latest(path, source):
    for old,new,count in reversed(MODAL_MIGRATIONS.get(path, ())):
        assert source.count(new)==count, ("missing or changed modal leaf",path,new)
        source=source.replace(new,old)
    if path in MODAL_SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==MODAL_SOURCE_BLOBS[path],path
    return source

def restore_script(path, source):
    return restore_script_prior(path, restore_script_latest(path, source))
