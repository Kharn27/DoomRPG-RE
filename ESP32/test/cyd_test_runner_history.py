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
