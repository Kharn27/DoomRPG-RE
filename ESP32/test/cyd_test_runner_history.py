"""Exact inverse of the three opt-in P1 main.cpp insertions."""
def restore_pre_cyd_test_runner(text):
    blocks = [
        "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"cyd_test_app.h\"\n#endif\n",
        "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    /* Exclusive diagnostic boot: no save/config/gameplay/audio owner is started. */\n    CydTestApp_begin(display,input,sdReady,videoReady);\n    return;\n#endif\n",
        "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    CydTestApp_service();\n    delay(5);\n    return;\n#endif\n",
    ]
    for block in blocks:
        assert text.count(block) == 1, ("CYD test runner main delta drift", block)
        text = text.replace(block, "", 1)
    return text


def restore_pre_cyd_test_weapon(text):
    # Exact P5b insertion; no broad preprocessor stripping or hash update.
    block = "\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n/* The normal process deliberately reuses this lazy decode workspace. The\n * diagnostic lease promises cold, independent cases: only its explicit\n * handback may release it, after the composed session has unwound. */\nint EspNativeGameplayWeapon_cydTestIdle(void) {\n    return weaponWorkspace == NULL && !weaponAttackArmed && !weaponAttackWeapon;\n}\nint EspNativeGameplayWeapon_cydTestRelease(void) {\n    if (weaponWorkspace != NULL && weaponWorkspace->busy) return 0;\n    EspNativeGameplayWeapon_cancelAttack();\n    free(weaponWorkspace);\n    weaponWorkspace = NULL;\n    return EspNativeGameplayWeapon_cydTestIdle();\n}\n#endif\n"
    assert text.count(block) == 1, "CYD test weapon delta drift"
    return text.replace(block, "", 1)
