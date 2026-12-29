"""Strict inverse of the candidate renderer routing, for frozen source witnesses."""

EDITS = {
    "esp_native_dynamic_line_render.c": [
            [
                    "int EspNativeDynamicLineRender_composeCollected(\n    struct Render_s* render, uint8_t angle,\n    EspNativeSubtype10FrameCollection* collection,\n    EspNativeGameplayFrameStats* outStats) {\n    int ok = 0;\n    if (outStats) memset(outStats, 0, sizeof(*outStats));\n    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&\n        !EspNativeDoorAnimator_hasPendingFrames() && beginDynamicPreview()) {\n        ok = EspNativeGameplayFrame_composeCollectedBase(\n            render, angle, collection, outStats);\n        ok = endDynamicPreview(ok, \"collected\");\n    }\n    if (!ok) {\n        if (outStats) outStats->active = 0U;\n        EspNativeSubtype10FrameCollection_invalidate(collection);\n    }\n    return ok;\n}\n\n",
                    ""
            ],
            [
                    "#include \"esp_native_subtype10_frame_collection.h\"\n",
                    ""
            ]
    ],
    "esp_native_gameplay_frame.c": [
        [
            "static int renderComposed(\n    struct Render_s* renderBase,\n    const EspPlayerViewState* view,\n    uint8_t angle,\n    int preview,\n    int publish,\n    EspNativeGameplayFrameStats* outStats) {\n    return renderComposedImpl(renderBase, view, angle, preview, publish,\n                              NULL, outStats);\n}\n\nint EspNativeGameplayFrame_composeCollectedBase(\n    struct Render_s* render, uint8_t angle,\n    EspNativeSubtype10FrameCollection* collection,\n    EspNativeGameplayFrameStats* outStats) {\n    const EspPlayerViewState* view = EspPlayerView_view();\n    int ok = 0;\n    if (outStats) memset(outStats, 0, sizeof(*outStats));\n    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&\n        view && view->active == 1U &&\n        view->viewX == view->destX && view->viewY == view->destY &&\n        view->viewAngle == (int32_t)angle && view->destAngle == view->viewAngle &&\n        !EspNativeResidentGameplay_isAutomapActive() &&\n        !EspNativePlayerPainVisual_isActive(DoomRPG_GetUpTimeMS()))\n        ok = renderComposedImpl(render, view, angle, 0, 0, collection, outStats);\n    if (!ok) EspNativeSubtype10FrameCollection_invalidate(collection);\n    return ok;\n}\n\nint EspNativeGameplayFrame_renderTurnBase(\n",
            "int EspNativeGameplayFrame_renderTurnBase(\n"
        ],
        [
            "        if (collection != NULL || !spriteViewAccountingComplete(sprites) ||\n            renderAfterSpritesFNV != renderBeforeSpritesFNV ||",
            "        if (!spriteViewAccountingComplete(sprites) ||\n            renderAfterSpritesFNV != renderBeforeSpritesFNV ||"
        ],
        [
            "    strictSpriteWitness = collection != NULL\n        ? EspNativeSpriteRenderer_renderCollected(render, collection, sprites)\n        : (preview\n            ? EspNativeSpriteRenderer_renderVisual(render, view, sprites)\n            : EspNativeSpriteRenderer_render(render, sprites));",
            "    strictSpriteWitness = preview\n        ? EspNativeSpriteRenderer_renderVisual(render, view, sprites)\n        : EspNativeSpriteRenderer_render(render, sprites);"
        ],
        [
            "static int renderComposedImpl(\n    struct Render_s* renderBase,\n    const EspPlayerViewState* view,\n    uint8_t angle,\n    int preview,\n    int publish,\n    EspNativeSubtype10FrameCollection* collection,\n    EspNativeGameplayFrameStats* outStats) {",
            "static int renderComposed(\n    struct Render_s* renderBase,\n    const EspPlayerViewState* view,\n    uint8_t angle,\n    int preview,\n    int publish,\n    EspNativeGameplayFrameStats* outStats) {"
        ],
        [
            "#include \"esp_native_sprite_renderer.h\"\n#include \"esp_native_subtype10_frame_collection.h\"",
            "#include \"esp_native_sprite_renderer.h\""
        ]
    ],
    "esp_native_sprite_renderer.c": [
        [
            "    return renderImpl(render, (const EspPlayerViewState*)pose, 1, NULL, outStats);\n}\n\nint EspNativeSpriteRenderer_renderCollected(\n    struct Render_s* render,\n    EspNativeSubtype10FrameCollection* collection,\n    EspNativeSpriteStats* outStats) {\n    const EspPlayerViewState* view = EspPlayerView_view();\n    const uint32_t previousSample = ambientSampleMs;\n    int ok = 0;\n    if (outStats) memset(outStats, 0, sizeof(*outStats));\n    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&\n        view && view->active == 1U &&\n        view->viewX == view->destX && view->viewY == view->destY &&\n        view->viewAngle == view->destAngle && (view->viewAngle & 63) == 0 &&\n        transientWorldBatch.active == 0U) {\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if (subtype10Terminal.active == 0U)\n#endif\n            ok = renderImpl(render, view, 0, collection, outStats);\n    }\n    ambientSampleMs = previousSample;\n    if (!ok) EspNativeSubtype10FrameCollection_invalidate(collection);\n    return ok;\n}",
            "    return renderImpl(render, (const EspPlayerViewState*)pose, 1, outStats);\n}"
        ],
        [
            "return renderImpl(render, EspPlayerView_view(), 0, NULL, outStats);",
            "return renderImpl(render, EspPlayerView_view(), 0, outStats);"
        ],
        [
            "    } else if (collection == NULL) EspNativeSpriteRenderer_suspendAmbient();\n    *outStats = stats;",
            "    } else EspNativeSpriteRenderer_suspendAmbient();\n    *outStats = stats;"
        ],
        [
            "    free(workspace);\n    if (collection == NULL && ok) {",
            "    free(workspace);\n    if (ok) {"
        ],
        [
            "    if (collection != NULL) {\n        /* Same definitive BSP and historical post-order query position.\n         * No memo reuse after drops or transients; never publish here. */\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n        const uint8_t* memo =\n            dropOrderCount == 0U && transientWorldBatch.active == 0U\n                ? workspace->rejected : NULL;\n#else\n        const uint8_t* memo = NULL;\n#endif\n        if (!EspNativeSubtype10FrameCollection_collectFinal(\n                collection, &workspace->visibility, memo, NULL)) goto done;\n    }\n    else if (!preview && EspMapAutomapState_isReady()) {",
            "    if (!preview && EspMapAutomapState_isReady()) {"
        ],
        [
            "                      int preview,\n                      EspNativeSubtype10FrameCollection* collection,\n                      EspNativeSpriteStats* outStats) {",
            "                      int preview,\n                      EspNativeSpriteStats* outStats) {"
        ],
        [
            "#include \"esp_native_sprite_renderer.h\"\n#include \"esp_native_subtype10_frame_collection.h\"",
            "#include \"esp_native_sprite_renderer.h\""
        ]
    ]
}


def restore_pre_subtype10_collected(name, data):
    binary = isinstance(data, bytes)
    source = data.decode("utf-8") if binary else data
    for newer, older in EDITS.get(name, []):
        assert source.count(newer) == 1, (name, "C4 exact source inverse", newer[:80])
        source = source.replace(newer, older, 1)
    return source.encode("utf-8") if binary else source
