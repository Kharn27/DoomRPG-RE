#!/usr/bin/env python3
"""P7h2: invert only the shared mission call sites, before lazy/W1 inversion."""
import hashlib
MIGRATIONS = {
    "ESP32/src/cyd_test_mission_monster_suite.cpp": [
        [
            "    uint32_t seq=0;\n    if(!CydTestLive_queueWorldTap(&c.live,80,59,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&seq)||\n       (c.seq&&seq!=c.seq+1U))return false;\n    c.seq=seq;++c.shots;c.started=millis();return true;",
            "    if(!CydTestMission_queue(c.live,80,59,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,c.seq))return false;\n    ++c.shots;c.started=millis();return true;"
        ],
        [
            "        const auto status=CydTestLive_poll(&c.live);\n        if(status!=CYD_TEST_PASS)return status;\n        if(EspNativeResidentGameplay_turnLampBusy()){\n            const auto service=CydTestLive_service(&c.live);\n            return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;\n        }",
            "        const auto status=CydTestMission_pollSettled(c.live);\n        if(status!=CYD_TEST_PASS)return status;"
        ],
        [
            "    const auto closure=CydTestMission_release(c.live,c.soundOwned,c.soundBefore,&c.rngOwned);\n    const int released=closure.released;\n    const bool rngRestored=closure.rngRestored,soundRestored=closure.soundRestored;\n    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);\n    const int ok=released&&!c.unsafe&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);\n    if(ok&&c.phase==5U)seen=true;\n    CydTestMission_reportOwner(1U,ok,closure,true);\n    return ok;",
            "    return CydTestMission_finish(1U,c.live,c.soundOwned,c.soundBefore,&c.rngOwned,\n                                 c.unsafe,c.phase==5U,seen,c.heapBefore);"
        ]
    ],
    "ESP32/src/cyd_test_mission_crate_suite.cpp": [
        [
            "    uint32_t seq=0;\n    if(!CydTestLive_queueWorldTap(&c.live,80,y,action,&seq)||\n       (c.seq&&seq!=c.seq+1U))return false;\n    c.seq=seq;return true;",
            "    return CydTestMission_queue(c.live,80,y,action,c.seq);"
        ],
        [
            "    const auto status=CydTestLive_service(&c.live);\n    if(status!=CYD_TEST_PASS)return status;\n    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;",
            "    const auto status=CydTestMission_serviceIdle(c.live);\n    if(status!=CYD_TEST_PASS)return status;"
        ],
        [
            "    const auto closure=CydTestMission_release(c.live,c.soundOwned,c.soundBefore,&c.rngOwned);\n    const int released=closure.released;\n    const bool rngRestored=closure.rngRestored,soundRestored=closure.soundRestored;\n    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);\n    const int ok=released&&!c.unsafe&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);\n    if(ok&&c.phase==5U)seen=true;\n    CydTestMission_reportOwner(9U,ok,closure,true);\n    return ok;",
            "    return CydTestMission_finish(9U,c.live,c.soundOwned,c.soundBefore,&c.rngOwned,\n                                 c.unsafe,c.phase==5U,seen,c.heapBefore);"
        ]
    ],
    "ESP32/src/cyd_test_mission_stats_suite.cpp": [
        [
            "    uint32_t seq=0U;\n    if(!CydTestLive_queueWorldTap(&c.base.live,m.x,m.y,m.action,&seq)||\n       (c.seq&&seq!=c.seq+1U))return false;\n    c.seq=seq;return true;",
            "    return CydTestMission_queue(c.base.live,m.x,m.y,m.action,c.seq);"
        ],
        [
            "    const auto status=CydTestLive_service(&c.base.live);\n    if(status!=CYD_TEST_PASS)return status;\n    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;",
            "    const auto status=CydTestMission_serviceIdle(c.base.live);\n    if(status!=CYD_TEST_PASS)return status;"
        ],
        [
            "    const auto closure=CydTestMission_release(c.base.live,c.soundOwned,c.soundBefore);\n    const int released=closure.released;\n    const bool soundRestored=closure.soundRestored;\n    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);\n    const int ok=released&&!c.base.unsafe&&(!pickupSeen||after==c.heapBefore)&&soundRestored;\n    if(ok&&c.phase==4U)pickupSeen=true;\n    CydTestMission_reportOwner(9U,ok,closure);\n    return ok;",
            "    return CydTestMission_finish(9U,c.base.live,c.soundOwned,c.soundBefore,nullptr,\n                                 c.base.unsafe,c.phase==4U,pickupSeen,c.heapBefore);"
        ]
    ],
    "ESP32/src/cyd_test_mission_secret_suite.cpp": [
        [
            "        const auto status=CydTestLive_poll(&c.live);\n        if(status!=CYD_TEST_PASS)return status;\n        if(EspNativeResidentGameplay_turnLampBusy()){\n            const auto service=CydTestLive_service(&c.live);\n            return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;\n        }",
            "        const auto status=CydTestMission_pollSettled(c.live);\n        if(status!=CYD_TEST_PASS)return status;"
        ]
    ],
    "ESP32/src/cyd_test_live.c": [
        [
            "static int pickupPair(EspPlayerSpawnState* spawn,uint16_t* target){",
            "/* Only publish the placement already admitted by the scenario's own\n * collision/event/topology checks. Zero spawnParam must not become an\n * override; preserve the historical writes before this refusal. */\nstatic __attribute__((noinline)) int publishFixtureSpawn(EspPlayerSpawnState* spawn,uint16_t tile,uint8_t angle){\n    spawn->tileIndex=tile;spawn->tileX=tile%32U;spawn->tileY=tile/32U;\n    spawn->worldX=spawn->tileX*64U+32U;spawn->worldY=spawn->tileY*64U+32U;\n    spawn->angle=angle;spawn->sourceSpawnParam=(uint32_t)tile|((uint32_t)angle<<10);\n    if(!spawn->sourceSpawnParam)return 0;\n    spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;\n    return 1;\n}\nstatic int pickupPair(EspPlayerSpawnState* spawn,uint16_t* target){"
        ],
        [
            "    spawn->tileIndex=best;spawn->tileX=best%32U;spawn->tileY=best/32U;\n    spawn->worldX=spawn->tileX*64U+32U;spawn->worldY=spawn->tileY*64U+32U;\n    spawn->angle=64U;spawn->sourceSpawnParam=(uint32_t)best|(64UL<<10);\n    spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;",
            "    (void)publishFixtureSpawn(spawn,best,64U); // nonzero by construction"
        ],
        [
            "            spawn->tileIndex=(uint16_t)(y*32+x);spawn->tileX=x;spawn->tileY=y;\n            spawn->worldX=x*64+32;spawn->worldY=y*64+32;spawn->angle=angles[j];\n            spawn->sourceSpawnParam=(uint32_t)spawn->tileIndex|((uint32_t)spawn->angle<<10);\n            if(!spawn->sourceSpawnParam)continue;\n            spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;\n            *target=tile;*spriteIndex=(uint16_t)i;return 1;",
            "            if(!publishFixtureSpawn(spawn,(uint16_t)(y*32+x),angles[j]))continue;\n            *target=tile;*spriteIndex=(uint16_t)i;return 1;"
        ],
        [
            "            spawn->tileIndex=(uint16_t)(y*32+x);spawn->tileX=x;spawn->tileY=y;\n            spawn->worldX=x*64+32;spawn->worldY=y*64+32;spawn->angle=angles[j];\n            spawn->sourceSpawnParam=(uint32_t)spawn->tileIndex|((uint32_t)spawn->angle<<10);\n            if(!spawn->sourceSpawnParam)continue;\n            spawn->spawnSource=ESP_PLAYER_SPAWN_SOURCE_OVERRIDE;spawn->overrideUsed=1U;\n            return 1;",
            "            if(!publishFixtureSpawn(spawn,(uint16_t)(y*32+x),angles[j]))continue;\n            return 1;"
        ]
    ]
}
SOURCE_BLOBS = {
    "ESP32/src/cyd_test_mission_monster_suite.cpp": "390892c760b9e71c72126495c0c6d6bd82243a55",
    "ESP32/src/cyd_test_mission_crate_suite.cpp": "97894ff2fbee9a28b7ccf8ebe406462c7eced624",
    "ESP32/src/cyd_test_mission_secret_suite.cpp": "f2b4e6a662fdafee5ea0f6c3fd48e89b7158c610",
    "ESP32/src/cyd_test_mission_stats_suite.cpp": "e4550d16de3328fd9acbfdd3ebbd260c5e3698f3",
    "ESP32/src/cyd_test_live.c": "3b47e65cad8188bea430a287bd96533c4d06d105"
}
def restore_mission(path, source):
    for old,new in MIGRATIONS.get(path, ()):
        assert source.count(new)==1, ("missing or changed mission leaf",path,new)
        source=source.replace(new,old,1)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source

# P7h5a: PICKUP BLINK shares only the identical resident audio lease and
# service-idle leaves. Modal service, LCD and blink oracles remain local.
MIGRATIONS["ESP32/src/cyd_test_pickup_blink_suite.cpp"] = [
    [
        "#include \"cyd_test_live.h\"\n",
        "#include \"cyd_test_live.h\"\n#include \"cyd_test_mission_transaction.h\"\n"
    ],
    [
        "        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;\n        if(!EspNativeAudioIntent_setSoundEnabled(0))return false;\n        EspEntranceMusic_stopBeforeLoading();",
        "        if(!CydTestMission_arm(c.soundOwned,c.soundBefore))return false;"
    ],
    [
        "        const auto status=CydTestLive_service(&c.live);\n        if(status!=CYD_TEST_PASS)return status;\n        if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;",
        "        const auto status=CydTestMission_serviceIdle(c.live);\n        if(status!=CYD_TEST_PASS)return status;"
    ],
    [
        "    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();\n    const int ok=CydTestLive_release(&c.live);\n    bool soundRestored=true;\n    if(c.soundOwned){\n        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;\n        c.soundOwned=false;\n    }\n    CydTestLcd_reset();\n    EspPickupMiniTestSnapshot s{};\n    const int idle=ok&&soundRestored&&EspPickupMini_cydTestSnapshot(&s)&&!s.active&&!s.pending;\n    Serial.printf(\"[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u\\n\",(unsigned)idle,(unsigned)soundRestored);",
        "    const auto closure=CydTestMission_release(c.live,c.soundOwned,c.soundBefore);\n    CydTestLcd_reset();\n    EspPickupMiniTestSnapshot s{};\n    const int idle=closure.released&&closure.soundRestored&&EspPickupMini_cydTestSnapshot(&s)&&!s.active&&!s.pending;\n    CydTestMission_reportOwner(9U,idle,closure);"
    ]
]
SOURCE_BLOBS["ESP32/src/cyd_test_pickup_blink_suite.cpp"] = "b9153f261aa00aa306598a8426467045a15a8a2d"
