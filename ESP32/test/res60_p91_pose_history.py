"""Reverse only P91d source changes for frozen historical oracles."""
_DELTAS = {
    "esp_native_gameplay_frame.c": (
        ("#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHDVisualPose(render,visual,settledAngle,outStats);\n#endif\n    return renderComposed(render, visual, settledAngle, 1, 1, outStats);".encode("utf-8"), "    return renderComposed(render, visual, settledAngle, 1, 1, outStats);".encode("utf-8")),
        ("    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));\n    if (canonical == NULL || visual == NULL ||".encode("utf-8"), "    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())return 0;\n#endif\n    if (canonical == NULL || visual == NULL ||".encode("utf-8")),
    ),
    "esp_native_resident_gameplay.c": (
        ("printf(\"[VIEWANIM] FRAME mode=rotate step=%u/%u camera=%d logical=%u rendered=yes presented=%u totalUs=%u gameplayStable=yes\\n\",\n                   (unsigned int)step,(unsigned int)previewCount, interpolated,".encode("utf-8"), "printf(\"[VIEWANIM] FRAME mode=rotate step=%u/2 camera=%d logical=%u rendered=yes presented=%u totalUs=%u gameplayStable=yes\\n\",\n                   (unsigned int)step, interpolated,".encode("utf-8")),
        ("((int)result.angleBefore + (delta * (int)step) / denominator + 256) & 255;".encode("utf-8"), "((int)result.angleBefore + (delta * (int)step) / 3 + 256) & 255;".encode("utf-8")),
        ("        uint32_t previewUs = 0U;\n        uint8_t previewCount=2U, denominator=3U;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n        /* P90 on CYD: each HD preview costs ~206ms. One midpoint keeps\n         * a genuine rotation image without doubling that added latency. */\n        if(EspNativeGameplaySession_hdGameplayInventory()){\n            previewCount=1U;denominator=2U;\n        }\n#endif\n\n        for (step = 1U; step <= previewCount && delta != 0; ++step) {".encode("utf-8"), "        uint32_t previewUs = 0U;\n\n        for (step = 1U; step <= 2U && delta != 0; ++step) {".encode("utf-8")),
    ),
}
def restore_pre_res60_p91_pose(filename: str, value: bytes) -> bytes:
    for new, old in _DELTAS.get(filename, ()):
        assert value.count(new)==1, f"{filename}: P91d source drift"
        value=value.replace(new,old,1)
    return value
