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


def restore_pre_cyd_test_weapon(text, *, res60=True):
    # RES60-P78: exact inverse verified against the complete pre-P78 source.
    # Keep both original SDL-F18 and F27 blob witnesses intact.
    edits = [
      [
        "#include \"esp_native_gameplay_player_pain_visual.h\"\n#include \"platform_video_config.h\"\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\n#include \"esp_res60_layout.h\"\n#endif\n\n#define MAP_HEADER 16U\n",
        "#include \"esp_native_gameplay_player_pain_visual.h\"\n#include \"platform_video_config.h\"\n\n#define MAP_HEADER 16U\n"
      ],
      [
        "                          int anchorX,\n                          int anchorY,\n                          int viewportY,\n                          EspNativeGameplayWeaponStats* stats) {\n    uint16_t* framebuffer;\n",
        "                          int anchorX,\n                          int anchorY,\n                          EspNativeGameplayWeaponStats* stats) {\n    uint16_t* framebuffer;\n"
      ],
      [
        "                for (dy = y0; dy < y1; ++dy) {\n                    uint16_t* row = framebuffer +\n                        (viewportY + dy) * pitchPixels +\n                        DOOMRPG_VIEWPORT_X;\n                    int dx;\n",
        "                for (dy = y0; dy < y1; ++dy) {\n                    uint16_t* row = framebuffer +\n                        (DOOMRPG_VIEWPORT_Y + dy) * pitchPixels +\n                        DOOMRPG_VIEWPORT_X;\n                    int dx;\n"
      ],
      [
        "}\n\nstatic int renderWeapon(\n    struct Render_s* renderBase,\n    uint8_t weapon,\n    uint8_t weaponsPresent,\n    EspNativeGameplayWeaponStats* outStats,\n    int hd) {\n    Render_t* render = (Render_t*)renderBase;\n    EspNativeGameplayWeaponStats stats;\n",
        "}\n\nint EspNativeGameplayWeapon_render(\n    struct Render_s* renderBase,\n    uint8_t weapon,\n    uint8_t weaponsPresent,\n    EspNativeGameplayWeaponStats* outStats) {\n    Render_t* render = (Render_t*)renderBase;\n    EspNativeGameplayWeaponStats stats;\n"
      ],
      [
        "    int ok = 0;\n\n    int viewportY = DOOMRPG_VIEWPORT_Y;\n    int geometryOk = render != NULL && DOOMRPG_VIEWPORT_X == 0 &&\n        DOOMRPG_VIEWPORT_Y == 20 && render->screenWidth == 160 &&\n        render->screenHeight == 80;\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\n    if (hd) {\n        viewportY = ESP_RES60_WORLD_Y;\n        geometryOk = render != NULL && DOOMRPG_VIEWPORT_X == 0 &&\n            render->screenWidth == ESP_RES60_WIDTH &&\n            render->screenHeight == ESP_RES60_WORLD_ROWS &&\n            render->pitch == ESP_RES60_WIDTH * sizeof(uint16_t);\n    }\n#else\n    if (hd) return 0;\n#endif\n\n    memset(&stats, 0, sizeof(stats));\n    stats.weapon = weapon;\n",
        "    int ok = 0;\n\n    memset(&stats, 0, sizeof(stats));\n    stats.weapon = weapon;\n"
      ],
      [
        "    if ((workspace != NULL && workspace->busy) ||\n        render == NULL || outStats == NULL ||\n        render->framebuffer == NULL || !geometryOk || render->shapeData != NULL ||\n        render->mediaTexels != NULL || EspAssetPack_isOpen()) {\n        printf(\"[WEAPON] FAILED contract weapon=%u screen=%d,%d/%dx%d clip=%d,%d..%d,%d shapeData=%p mediaTexels=%p pack=%u\\n\",\n",
        "    if ((workspace != NULL && workspace->busy) ||\n        render == NULL || outStats == NULL ||\n        render->framebuffer == NULL || DOOMRPG_VIEWPORT_X != 0 ||\n        DOOMRPG_VIEWPORT_Y != 20 || render->screenWidth != 160 ||\n        render->screenHeight != 80 || render->shapeData != NULL ||\n        render->mediaTexels != NULL || EspAssetPack_isOpen()) {\n        printf(\"[WEAPON] FAILED contract weapon=%u screen=%d,%d/%dx%d clip=%d,%d..%d,%d shapeData=%p mediaTexels=%p pack=%u\\n\",\n"
      ],
      [
        "    clipSaved = 1;\n\n    if (!rasterizeFrame(render, frame, anchorX, anchorY, viewportY, &stats)) {\n        printf(\"[WEAPON] FAILED raster weapon=%u logical=%u actual=%u frame=%u\\n\",\n               (unsigned int)weapon,\n",
        "    clipSaved = 1;\n\n    if (!rasterizeFrame(render, frame, anchorX, anchorY, &stats)) {\n        printf(\"[WEAPON] FAILED raster weapon=%u logical=%u actual=%u frame=%u\\n\",\n               (unsigned int)weapon,\n"
      ],
      [
        "    return ok;\n}\n\nint EspNativeGameplayWeapon_render(struct Render_s* renderBase, uint8_t weapon,\n    uint8_t weaponsPresent, EspNativeGameplayWeaponStats* outStats) {\n    return renderWeapon(renderBase, weapon, weaponsPresent, outStats, 0);\n}\n\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\nint EspNativeGameplayWeapon_renderHD(uint16_t* framebuffer, size_t bytes,\n    uint8_t weapon, uint8_t weaponsPresent, EspNativeGameplayWeaponStats* outStats) {\n    if (outStats) memset(outStats, 0, sizeof(*outStats));\n    if (!framebuffer || bytes != ESP_RES60_FRAMEBUFFER_BYTES || !outStats)\n        return 0;\n    /* Geometry-only adapter, not an engine or resident Render owner.\n     * The shared native decoder/rasterizer retains the sole pose workspace. */\n    Render_t target = {0};\n    target.framebuffer = (byte*)framebuffer;\n    target.pitch = ESP_RES60_WIDTH * sizeof(uint16_t);\n    target.screenWidth = ESP_RES60_WIDTH;\n    target.screenHeight = ESP_RES60_WORLD_ROWS;\n    return renderWeapon(&target, weapon, weaponsPresent, outStats, 1);\n}\n#endif\n",
        "    return ok;\n}\n"
      ]
    ]
    if res60:
        for modern, original in edits:
            assert text.count(modern) == 1, ("P78 weapon history drift", modern[:100])
            text = text.replace(modern, original, 1)
    # Exact P5b insertion; no broad preprocessor stripping or hash update.
    block = "\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n/* The normal process deliberately reuses this lazy decode workspace. The\n * diagnostic lease promises cold, independent cases: only its explicit\n * handback may release it, after the composed session has unwound. */\nint EspNativeGameplayWeapon_cydTestIdle(void) {\n    return weaponWorkspace == NULL && !weaponAttackArmed && !weaponAttackWeapon;\n}\nint EspNativeGameplayWeapon_cydTestRelease(void) {\n    if (weaponWorkspace != NULL && weaponWorkspace->busy) return 0;\n    EspNativeGameplayWeapon_cancelAttack();\n    free(weaponWorkspace);\n    weaponWorkspace = NULL;\n    return EspNativeGameplayWeapon_cydTestIdle();\n}\n#endif\n"
    assert text.count(block) == 1, "CYD test weapon delta drift"
    return text.replace(block, "", 1)
