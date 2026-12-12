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
    ]
}
SOURCE_BLOBS = {
    "ESP32/src/cyd_test_mission_monster_suite.cpp": "390892c760b9e71c72126495c0c6d6bd82243a55",
    "ESP32/src/cyd_test_mission_crate_suite.cpp": "97894ff2fbee9a28b7ccf8ebe406462c7eced624",
    "ESP32/src/cyd_test_mission_secret_suite.cpp": "f2b4e6a662fdafee5ea0f6c3fd48e89b7158c610",
    "ESP32/src/cyd_test_mission_stats_suite.cpp": "e4550d16de3328fd9acbfdd3ebbd260c5e3698f3"
}
def restore_mission(path, source):
    for old,new in MIGRATIONS.get(path, ()):
        assert source.count(new)==1, ("missing or changed mission leaf",path,new)
        source=source.replace(new,old,1)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source
