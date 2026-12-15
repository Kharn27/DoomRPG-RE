#!/usr/bin/env python3
"""Exact inverse of P7h1's ownership/registry-only migration.
No semantic callback body or Serial oracle may be changed by this inverse.
"""
MIGRATIONS = {
    "ESP32/src/cyd_test_resident_suite.cpp": [
        [
            "static Context* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "const CydTestSuite cydTestResidentSuite={\n    \"resident_rollback\",sizeof(maps),30000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"RESIDENT ROLLBACK\",CYD_TEST_RUNTIME_ONLY,NULL\n};",
            "const CydTestSuite cydTestResidentSuite={\n    \"resident_rollback\",sizeof(maps),30000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"RESIDENT ROLLBACK\",CYD_TEST_RUNTIME_ONLY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_live.c": [
        [
            "static CydTestLive* suiteContextOwner;",
            "static void* suiteContextOwner;"
        ],
        [
            "const CydTestSuite cydTestLiveSuite={\n    \"live_session\",sizeof(maps),60000U,suiteContextLazy_setup,suiteContextLazy_step,suiteContextLazy_teardown,\n    \"LIVE SESSION\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestLiveSuite={\n    \"live_session\",sizeof(maps),60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"LIVE SESSION\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(suiteContextLazy)\n};"
        ],
        [
            "static TurnCase* turnContextOwner;",
            "static void* turnContextOwner;"
        ],
        [
            "const CydTestSuite cydTestTurnSuite={\n    \"live_turn\",1U,60000U,turnContextLazy_setup,turnContextLazy_step,turnContextLazy_teardown,\n    \"LIVE TURN\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestTurnSuite={\n    \"live_turn\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"LIVE TURN\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(turnContextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_script_entry.c": [
        [
            "static ScriptEntryCase* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "const CydTestSuite cydTestScriptEntrySuite={\n    \"scripts_entry\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"SCRIPTS ENTRY\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestScriptEntrySuite={\n    \"scripts_entry\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS ENTRY\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_script_sprite.c": [
        [
            "static ScriptSpriteCase* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "const CydTestSuite cydTestScriptSpriteSuite={\n    \"scripts_sprite\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"SCRIPTS SPRITE\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestScriptSpriteSuite={\n    \"scripts_sprite\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS SPRITE\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_script_cursor.c": [
        [
            "static CursorCase* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "const CydTestSuite cydTestScriptCursorSuite={\n    \"scripts_cursor\",3U,30000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"SCRIPTS CURSOR\",CYD_TEST_RUNTIME_ONLY,NULL\n};",
            "const CydTestSuite cydTestScriptCursorSuite={\n    \"scripts_cursor\",3U,30000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS CURSOR\",CYD_TEST_RUNTIME_ONLY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ],
        [
            "static CursorCase* poseContextOwner;",
            "static void* poseContextOwner;"
        ],
        [
            "const CydTestSuite cydTestScriptPoseSuite={\n    \"scripts_pose\",2U,30000U,poseContextLazy_setup,poseContextLazy_step,poseContextLazy_teardown,\n    \"SCRIPTS POSE\",CYD_TEST_RUNTIME_ONLY,NULL\n};",
            "const CydTestSuite cydTestScriptPoseSuite={\n    \"scripts_pose\",2U,30000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS POSE\",CYD_TEST_RUNTIME_ONLY,CYD_TEST_LAZY_CONTEXT(poseContextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_script_preview.c": [
        [
            "static PreviewCase* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "const CydTestSuite cydTestScriptPreviewSuite={\n    \"scripts_preview\",2U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"SCRIPTS PREVIEW\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestScriptPreviewSuite={\n    \"scripts_preview\",2U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS PREVIEW\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_script_dialog.c": [
        [
            "static DialogCase* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "#define context (*contextOwner)",
            "#define context (*(DialogCase*)contextOwner)"
        ],
        [
            "const CydTestSuite cydTestScriptDialogSuite={\n    \"scripts_dialog\",(uint8_t)DIALOG_CASE_COUNT,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"SCRIPTS DIALOG\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "const CydTestSuite cydTestScriptDialogSuite={\n    \"scripts_dialog\",(uint8_t)DIALOG_CASE_COUNT,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"SCRIPTS DIALOG\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_lcd_suite.cpp": [
        [
            "static Context* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestLcdSuite={\n    \"lcd_endurance\",1U,180000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"LCD ENDURANCE\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestLcdSuite={\n    \"lcd_endurance\",1U,180000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"LCD ENDURANCE\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ],
        [
            "static Context* ownersContextOwner;",
            "static void* ownersContextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestLcdOwnersSuite={\n    \"lcd_owners\",1U,60000U,ownersContextLazy_setup,ownersContextLazy_step,ownersContextLazy_teardown,\n    \"LCD OWNERS\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestLcdOwnersSuite={\n    \"lcd_owners\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"LCD OWNERS\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(ownersContextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_mission_stats_suite.cpp": [
        [
            "static Context* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionStatsSuite={\n    \"mission_stats\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"MISSION STATS\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionStatsSuite={\n    \"mission_stats\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION STATS\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ],
        [
            "static Context* storageContextOwner;",
            "static void* storageContextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionStorageSuite={\n    \"mission_storage\",1U,60000U,storageContextLazy_setup,storageContextLazy_step,storageContextLazy_teardown,\n    \"MISSION STORAGE\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionStorageSuite={\n    \"mission_storage\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION STORAGE\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(storageContextLazy)\n};"
        ],
        [
            "static ReloadContext* reloadContextOwner;",
            "static void* reloadContextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionReloadSuite={\n    \"mission_reload\",2U,60000U,reloadContextLazy_setup,reloadContextLazy_step,reloadContextLazy_teardown,\n    \"MISSION RELOAD\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionReloadSuite={\n    \"mission_reload\",2U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION RELOAD\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(reloadContextLazy)\n};"
        ],
        [
            "static PickupContext* pickupContextOwner;",
            "static void* pickupContextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionPickupSuite={\n    \"mission_pickup\",1U,60000U,pickupContextLazy_setup,pickupContextLazy_step,pickupContextLazy_teardown,\n    \"MISSION PICKUP\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionPickupSuite={\n    \"mission_pickup\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION PICKUP\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(pickupContextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_mission_crate_suite.cpp": [
        [
            "static CrateContext* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionCrateSuite={\n    \"mission_crate\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"MISSION CRATE\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionCrateSuite={\n    \"mission_crate\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION CRATE\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_mission_monster_suite.cpp": [
        [
            "static Context* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionMonsterSuite={\n    \"mission_monster\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\n    \"MISSION MONSTER\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestMissionMonsterSuite={\n    \"mission_monster\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"MISSION MONSTER\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)\n};"
        ]
    ],
    "ESP32/src/cyd_test_mission_secret_suite.cpp": [
        [
            "static Context* contextOwner;",
            "static void* contextOwner;"
        ],
        [
            "extern const CydTestSuite cydTestMissionSecretSuite={\"mission_secret\",1U,60000U,contextLazy_setup,contextLazy_step,contextLazy_teardown,\"MISSION SECRET\",CYD_TEST_LIVE_GAMEPLAY,NULL};",
            "extern const CydTestSuite cydTestMissionSecretSuite={\"mission_secret\",1U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\"MISSION SECRET\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(contextLazy)};"
        ]
    ],
    "ESP32/src/cyd_test_pickup_blink_suite.cpp": [
        [
            "Context* context=nullptr;",
            "void* context=nullptr;"
        ],
        [
            "extern const CydTestSuite cydTestPickupBlinkSuite={\n    \"pickup_blink\",5U,60000U,blink_setup,blink_step,blink_teardown,\n    \"PICKUP BLINK\",CYD_TEST_LIVE_GAMEPLAY,nullptr\n};",
            "extern const CydTestSuite cydTestPickupBlinkSuite={\n    \"pickup_blink\",5U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\n    \"PICKUP BLINK\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(blink)\n};"
        ]
    ],
    "ESP32/src/cyd_test_audio_native_suite.cpp": [
        [
            "static Context* ctxOwner;",
            "static void* ctxOwner;"
        ],
        [
            "extern const CydTestSuite cydTestAudioNativeSuite={\n    \"audio_native\",4U,60000U,ctxLazy_setup,ctxLazy_step,ctxLazy_teardown,\"AUDIO NATIVE\",CYD_TEST_LIVE_GAMEPLAY,NULL\n};",
            "extern const CydTestSuite cydTestAudioNativeSuite={\n    \"audio_native\",4U,60000U,CydTestLazy_setup,CydTestLazy_step,CydTestLazy_teardown,\"AUDIO NATIVE\",CYD_TEST_LIVE_GAMEPLAY,CYD_TEST_LAZY_CONTEXT(ctxLazy)\n};"
        ]
    ]
}

def restore_lazy(path, source):
    for old,new in MIGRATIONS.get(path, ()):
        assert source.count(new)==1, ("missing or changed lazy adapter",path,new)
        source=source.replace(new,old,1)
    return source
