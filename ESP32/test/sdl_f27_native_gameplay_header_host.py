#!/usr/bin/env python3
"""SDL-F27: ten actual native gameplay C modules do not import SDL.h in
firmware. Reconstruct exact pre-F27 Git source bodies and compile the real
C11 DoomRPG/Render headers with native, host and geometry SDL boundaries.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SOURCES = ROOT / "ESP32/src"
BEFORE = {
    "esp_native_gameplay_action_engine.c": "aa55c75203ccd8ac9acc3c0b4b38f2021e13d214",
    "esp_native_gameplay_frame.c": "5c0cd0bf64beb8279ce992ff99a46f2fb3485884",
    "esp_native_gameplay_gib_fx.c": "12254012ee7c9089ee1a5e1eacbe200dd5626a55",
    "esp_native_gameplay_hazard_touch.c": "91f4b11fb4314007476318592ef4ceaf1825e257",
    "esp_native_gameplay_pickup.c": "19edc71d41586c2d93c754cf094ed34ffc9dd493",
    "esp_native_gameplay_player_death.c": "82f1cb8a4c6c573e6fa399f018b4564b6977ff1d",
    "esp_native_gameplay_player_resources.c": "8681d358abdc69af95c7362d0b295c777dc387f1",
    "esp_native_gameplay_session.c": "b84f7f973993e79135ab84963ae36fbf5ebc34eb",
    "esp_native_gameplay_weapon.c": "c12d2462615e1cd4ac02c02e7e911678f1ba24a3",
    "esp_native_resident_gameplay.c": "47ad4211f07e87dfa98dde050a26802d5cd0b760"
}
GUARD = ("#if !defined(DOOMRPG_ESP32) || "
         "defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)\n"
         "#include <SDL.h>\n"
         "#endif\n")


def git_blob(data: bytes) -> str:
    return hashlib.sha1(
        b"blob " + str(len(data)).encode() + b"\0" + data
    ).hexdigest()


def strip_ra2b_probe(source: bytes) -> bytes:
    """The R-A2b instrumentation is an explicitly opt-in, small diagnostic.
    Remove EXACTLY its four compiler-gated blocks before comparing against the
    immutable pre-F27 Git C body. Do not weaken any other 9 body oracles.
    """
    flag = b"#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE"
    assert source.count(flag) == 4, "R-A2b probe blocks missing or unexpected"
    for witness in (
        b"RA2B_MAX_FRAME_WITNESSES 48U",
        b"EspAssetPack_ra2bSdRangeMicros()",
        b"ra2bFlashBefore = EspAssetPack_mapFlashRuntimeReadMicros()",
        b'printf("[RA2B] FRAME v=1',
    ):
        assert witness in source, "R-A2b diagnostic contract changed"
    stripped, count = re.subn(
        rb"\n#if defined\(DOOMRPG_RA2B_CAPTURE\) && DOOMRPG_RA2B_CAPTURE\n"
        rb".*?^#endif\n",
        b"\n", source, flags=re.MULTILINE | re.DOTALL)
    assert count == 4, "Unexpected R-A2b probe extraction count"
    # The first diagnostic block was inserted after an intentionally empty
    # separator line. Restore the exact historical adjacency for this ONE
    # original C body, leaving every other line byte-identical.
    separator = (b"static GameplayFrameScratch frameScratch;\n\n"
                 b"/* PR236 B probe")
    assert stripped.count(separator) == 1, "R-A2b frame separator changed"
    stripped = stripped.replace(separator,
                                b"static GameplayFrameScratch frameScratch;\n"
                                b"/* PR236 B probe", 1)
    assert b"RA2B" not in stripped, "R-A2b diagnostic escaped its guards"
    return stripped



# RES60 integration: reverse only exact HD hunks before the unchanged upstream
# history chain. Context witnesses make missing or modified HD hunks fail closed.
def restore_pre_res60(filename, current):
    hunks = {
        'esp_native_gameplay_action_engine.c': (
            (b'#include "esp_player_view_state.h"\n#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include "esp_res60_layout.h"\n#endif\n\n\n#define ACTION_TRACE_MASK 0x5687U\n#define ACTION_TRACE_TILES 8U\n', b'#include "esp_player_view_state.h"\n#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n\n#define ACTION_TRACE_MASK 0x5687U\n#define ACTION_TRACE_TILES 8U\n'),
            (b'} FeedbackScratch;\n\nstatic ActionEngineState actionState;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#define HD_FLASH_WIDTH 192U\n#define HD_FLASH_TOP 24U\n#define HD_FLASH_HEIGHT 96U\n#define HD_FLASH_PIXELS ((HD_FLASH_WIDTH+HD_FLASH_HEIGHT-2U*FEEDBACK_BORDER_THICKNESS)*2U*FEEDBACK_BORDER_THICKNESS)\n#define HD_DIRECTION_PIXELS ((HD_FLASH_WIDTH-2U*FEEDBACK_BORDER_THICKNESS)*DAMAGE_BORDER_INNER_THICKNESS)\nstatic uint16_t viewportBorderSnapshot[HD_FLASH_PIXELS];\n#else\nstatic uint16_t viewportBorderSnapshot[FEEDBACK_BORDER_PIXELS];\n#endif\n\n/* One 500ms flash owner, one shared ON/OFF bit. The inner 10px of the\n * chosen side is tinted translucently, never a separate pulse lease. */\n', b'} FeedbackScratch;\n\nstatic ActionEngineState actionState;\nstatic uint16_t viewportBorderSnapshot[FEEDBACK_BORDER_PIXELS];\n\n/* One 500ms flash owner, one shared ON/OFF bit. The inner 10px of the\n * chosen side is tinted translucently, never a separate pulse lease. */\n'),
            (b'    uint8_t stageNonlethalBorder;\n} DirectionalCueOwner;\nstatic DirectionalCueOwner directionCue;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\nstatic uint16_t directionCueSnapshot[HD_DIRECTION_PIXELS];\n#else\nstatic uint16_t directionCueSnapshot[DAMAGE_BORDER_INNER_MAX_PIXELS];\n#endif\n_Static_assert(DAMAGE_BORDER_INNER_MAX_PIXELS == 1560U,\n               "directional tint snapshot must stay within 3.2 KB BSS");\n\n', b'    uint8_t stageNonlethalBorder;\n} DirectionalCueOwner;\nstatic DirectionalCueOwner directionCue;\nstatic uint16_t directionCueSnapshot[DAMAGE_BORDER_INNER_MAX_PIXELS];\n_Static_assert(DAMAGE_BORDER_INNER_MAX_PIXELS == 1560U,\n               "directional tint snapshot must stay within 3.2 KB BSS");\n\n'),
            (b'               FEEDBACK_TRANSPARENT, stats) == ESP_NATIVE_INDEXED_BMP_OK;\n}\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\nstatic int visitHDViewportBorder(uint16_t* framebuffer,\n                               int mode,\n                               uint16_t flashColor) {\n    uint32_t pos = 0U;\n    uint32_t x;\n    uint32_t y;\n    uint32_t top = HD_FLASH_TOP;\n    uint32_t bottom = HD_FLASH_TOP + HD_FLASH_HEIGHT;\n    uint32_t leftEnd = FEEDBACK_BORDER_THICKNESS;\n    uint32_t rightBegin = HD_FLASH_WIDTH - FEEDBACK_BORDER_THICKNESS;\n\n    if (framebuffer == NULL || mode < 0 || mode > 2) return 0;\n#define VISIT_BORDER_PIXEL(index_) do { \\\n        if (mode == 1) framebuffer[(index_)] = viewportBorderSnapshot[pos]; \\\n        else { \\\n            if (mode == 0) viewportBorderSnapshot[pos] = framebuffer[(index_)]; \\\n            framebuffer[(index_)] = flashColor; \\\n        } \\\n        ++pos; \\\n    } while (0)\n    for (y = top; y < top + FEEDBACK_BORDER_THICKNESS; ++y) {\n        for (x = 0U; x < HD_FLASH_WIDTH; ++x) {\n            uint32_t index = y * HD_FLASH_WIDTH + x;\n            VISIT_BORDER_PIXEL(index);\n        }\n    }\n    for (y = bottom - FEEDBACK_BORDER_THICKNESS; y < bottom; ++y) {\n        for (x = 0U; x < HD_FLASH_WIDTH; ++x) {\n            uint32_t index = y * HD_FLASH_WIDTH + x;\n            VISIT_BORDER_PIXEL(index);\n        }\n    }\n    for (y = top + FEEDBACK_BORDER_THICKNESS;\n         y < bottom - FEEDBACK_BORDER_THICKNESS; ++y) {\n        for (x = 0U; x < leftEnd; ++x) {\n            uint32_t index = y * HD_FLASH_WIDTH + x;\n            VISIT_BORDER_PIXEL(index);\n        }\n        for (x = rightBegin; x < HD_FLASH_WIDTH; ++x) {\n            uint32_t index = y * HD_FLASH_WIDTH + x;\n            VISIT_BORDER_PIXEL(index);\n        }\n    }\n#undef VISIT_BORDER_PIXEL\n    return pos == HD_FLASH_PIXELS;\n}\n\n#endif\nstatic int visitViewportBorder(uint16_t* framebuffer,\n                               int mode,\n                               uint16_t flashColor) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(Esp32PlatformVideo_framebufferSizeBytes()==ESP_RES60_FRAMEBUFFER_BYTES)\n        return visitHDViewportBorder(framebuffer,mode,flashColor);\n#endif\n    uint32_t pos = 0U;\n    uint32_t x;\n    uint32_t y;\n', b'               FEEDBACK_TRANSPARENT, stats) == ESP_NATIVE_INDEXED_BMP_OK;\n}\n\nstatic int visitViewportBorder(uint16_t* framebuffer,\n                               int mode,\n                               uint16_t flashColor) {\n    uint32_t pos = 0U;\n    uint32_t x;\n    uint32_t y;\n'),
            (b' * extra INNER 10px uses a 50%-alpha tint over the saved world texels.\n * This function paints/restores ONLY as part of the SAME border pulse.\n * 0=capture, 1=restore, 2=repaint from original snapshot. */\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\nstatic int visitHDDamageBorderInner(uint8_t mode, uint8_t side) {\n    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    const uint32_t inset = FEEDBACK_BORDER_THICKNESS;\n    uint32_t x0 = inset, y0 = HD_FLASH_TOP + inset;\n    uint32_t width = HD_FLASH_WIDTH - 2U * inset;\n    uint32_t height = DAMAGE_BORDER_INNER_THICKNESS;\n    uint32_t i = 0U, x, y;\n    if (fb == NULL || mode > 2U ||\n        Esp32PlatformVideo_framebufferSizeBytes() !=\n            ESP_RES60_FRAMEBUFFER_BYTES) return 0;\n    switch ((EspNativeGameplayDamageSide)side) {\n    case ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_FRONT: break;\n    case ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_BACK:\n        y0 = HD_FLASH_TOP + HD_FLASH_HEIGHT -\n             DAMAGE_BORDER_DIRECTION_THICKNESS;\n        break;\n    case ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_LEFT:\n        width = DAMAGE_BORDER_INNER_THICKNESS;\n        height = HD_FLASH_HEIGHT - 2U * inset;\n        break;\n    case ESP_NATIVE_GAMEPLAY_DAMAGE_SIDE_RIGHT:\n        x0 = HD_FLASH_WIDTH - DAMAGE_BORDER_DIRECTION_THICKNESS;\n        width = DAMAGE_BORDER_INNER_THICKNESS;\n        height = HD_FLASH_HEIGHT - 2U * inset;\n        break;\n    default: return 0;\n    }\n    if (width * height > HD_DIRECTION_PIXELS ||\n        (mode != 0U && (!directionCue.snapshotValid ||\n                        directionCue.snapshotPixels != width * height ||\n                        directionCue.activeSide != side))) return 0;\n    for (y = y0; y < y0 + height; ++y)\n        for (x = x0; x < x0 + width; ++x) {\n            uint16_t* pixel = &fb[y * HD_FLASH_WIDTH + x];\n            if (mode == 0U) directionCueSnapshot[i] = *pixel;\n            *pixel = mode == 1U\n                ? directionCueSnapshot[i]\n                : (uint16_t)(((directionCueSnapshot[i] & 0xf7deU) >> 1U) +\n                             ((DAMAGE_BORDER_TINT565 & 0xf7deU) >> 1U));\n            ++i;\n        }\n    if (mode == 0U) {\n        directionCue.snapshotPixels = (uint16_t)i;\n        directionCue.snapshotValid = 1U;\n        directionCue.activeSide = side;\n    }\n    return 1;\n}\n\n#endif\nstatic int visitDamageBorderInner(uint8_t mode, uint8_t side) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(Esp32PlatformVideo_framebufferSizeBytes()==ESP_RES60_FRAMEBUFFER_BYTES)\n        return visitHDDamageBorderInner(mode,side);\n#endif\n    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    const uint32_t inset = FEEDBACK_BORDER_THICKNESS;\n    uint32_t x0 = inset, y0 = FEEDBACK_VIEW_Y + inset;\n', b' * extra INNER 10px uses a 50%-alpha tint over the saved world texels.\n * This function paints/restores ONLY as part of the SAME border pulse.\n * 0=capture, 1=restore, 2=repaint from original snapshot. */\nstatic int visitDamageBorderInner(uint8_t mode, uint8_t side) {\n    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    const uint32_t inset = FEEDBACK_BORDER_THICKNESS;\n    uint32_t x0 = inset, y0 = FEEDBACK_VIEW_Y + inset;\n'),
            (b"    const int keepClean = actionState.viewportFlashSnapshotValid != 0U &&\n                          actionState.framebufferFresh == 0U;\n    if (framebuffer == NULL ||\n        (Esp32PlatformVideo_framebufferSizeBytes() != expected\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n         && Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES\n#endif\n        )) return 0;\n    if (directionCue.snapshotValid != 0U) {\n        if (!keepClean) {\n            /* World redraw invalidates PIXELS, not the committed attack's\n", b"    const int keepClean = actionState.viewportFlashSnapshotValid != 0U &&\n                          actionState.framebufferFresh == 0U;\n    if (framebuffer == NULL ||\n        Esp32PlatformVideo_framebufferSizeBytes() != expected) return 0;\n    if (directionCue.snapshotValid != 0U) {\n        if (!keepClean) {\n            /* World redraw invalidates PIXELS, not the committed attack's\n"),
            (b'        DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);\n    if (actionState.viewportFlashSnapshotValid == 0U) return 1;\n    if (framebuffer == NULL ||\n        (Esp32PlatformVideo_framebufferSizeBytes() != expected\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n         && Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES\n#endif\n        )) return 0;\n    if (directionCue.snapshotValid != 0U &&\n        !visitDamageBorderInner(1U, directionCue.activeSide)) return 0;\n    if (!visitViewportBorder(framebuffer, 1, 0U)) return 0;\n', b'        DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);\n    if (actionState.viewportFlashSnapshotValid == 0U) return 1;\n    if (framebuffer == NULL ||\n        Esp32PlatformVideo_framebufferSizeBytes() != expected) return 0;\n    if (directionCue.snapshotValid != 0U &&\n        !visitDamageBorderInner(1U, directionCue.activeSide)) return 0;\n    if (!visitViewportBorder(framebuffer, 1, 0U)) return 0;\n'),
            (b'    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    framebufferBytes = Esp32PlatformVideo_framebufferSizeBytes();\n    if (framebuffer == NULL ||\n        (framebufferBytes != (size_t)DOOMRPG_LOGICAL_WIDTH *\n                                DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t)\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n         && framebufferBytes!=ESP_RES60_FRAMEBUFFER_BYTES\n#endif\n        ) ||\n        EspAssetPack_isOpen()) {\n        return 0;\n    }\n', b'    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    framebufferBytes = Esp32PlatformVideo_framebufferSizeBytes();\n    if (framebuffer == NULL ||\n        framebufferBytes != (size_t)DOOMRPG_LOGICAL_WIDTH *\n                                DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t) ||\n        EspAssetPack_isOpen()) {\n        return 0;\n    }\n'),
        ),
        'esp_native_gameplay_frame.c': (
            (b'#include "esp_asset_pack.h"\n#include "doomrpg_log.h"\n#include "esp_native_first_frame.h"\n#include "esp_native_raster_contract.h"\n#include "esp_native_gameplay_frame.h"\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include "esp_native_gameplay_frame_hd.h"\n#include "esp_native_gameplay_session.h"\n#endif\n\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n#include "esp_audio_entrance_music.h"\n#include "esp_perf_move_visibility.h"\n', b'#include "esp_asset_pack.h"\n#include "doomrpg_log.h"\n#include "esp_native_first_frame.h"\n#include "esp_native_gameplay_frame.h"\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n#include "esp_audio_entrance_music.h"\n#include "esp_perf_move_visibility.h"\n'),
            (b'#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n\n#define HUD_ROWS ESP_NATIVE_RASTER_CLASSIC_HUD_ROWS\n#define HUD_BAND_PIXELS (DOOMRPG_LOGICAL_WIDTH * HUD_ROWS)\n#define BOTTOM_HUD_Y (DOOMRPG_LOGICAL_HEIGHT - HUD_ROWS)\n#define WORLD_Y HUD_ROWS\n', b'#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n\n#define HUD_ROWS 20U\n#define HUD_BAND_PIXELS (DOOMRPG_LOGICAL_WIDTH * HUD_ROWS)\n#define BOTTOM_HUD_Y (DOOMRPG_LOGICAL_HEIGHT - HUD_ROWS)\n#define WORLD_Y HUD_ROWS\n'),
            (b'    struct Render_s* render,\n    uint8_t angle,\n    EspNativeGameplayFrameStats* outStats) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHD(render,angle,1U,0U,outStats);\n#endif\n    return renderComposed(render, EspPlayerView_view(), angle, 0, 1, outStats);\n}\n\n', b'    struct Render_s* render,\n    uint8_t angle,\n    EspNativeGameplayFrameStats* outStats) {\n    return renderComposed(render, EspPlayerView_view(), angle, 0, 1, outStats);\n}\n\n'),
            (b'    if (!v || v->active!=1U || v->viewX!=v->destX ||\n        v->viewY!=v->destY || v->viewAngle!=v->destAngle ||\n        (v->viewAngle&63)!=0) return 0;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHD(render,(uint8_t)v->viewAngle,1U,1U,stats);\n#endif\n    return renderComposed(render,v,(uint8_t)v->viewAngle,1,1,stats);\n}\nint EspNativeGameplayFrame_composeTurn(\n', b'    if (!v || v->active!=1U || v->viewX!=v->destX ||\n        v->viewY!=v->destY || v->viewAngle!=v->destAngle ||\n        (v->viewAngle&63)!=0) return 0;\n    return renderComposed(render,v,(uint8_t)v->viewAngle,1,1,stats);\n}\nint EspNativeGameplayFrame_composeTurn(\n'),
            (b'    if (view == NULL || view->viewAngle != (int32_t)angle) return 0;\n    /* Like camera previews, an unpublished effect background must not reveal\n     * automap cells or activate monsters before its owner commits/presents. */\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHD(render,angle,0U,1U,outStats);\n#endif\n    return renderComposed(render, view, angle, 1, 0, outStats);\n}\n\n', b'    if (view == NULL || view->viewAngle != (int32_t)angle) return 0;\n    /* Like camera previews, an unpublished effect background must not reveal\n     * automap cells or activate monsters before its owner commits/presents. */\n    return renderComposed(render, view, angle, 1, 0, outStats);\n}\n\n'),
            (b'    expected.destAngle = visual->destAngle;\n    if (memcmp(&expected, visual, sizeof(expected)) != 0) return 0;\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHDVisualPose(render,visual,settledAngle,outStats);\n#endif\n    return renderComposed(render, visual, settledAngle, 1, 1, outStats);\n}\n\n', b'    expected.destAngle = visual->destAngle;\n    if (memcmp(&expected, visual, sizeof(expected)) != 0) return 0;\n\n    return renderComposed(render, visual, settledAngle, 1, 1, outStats);\n}\n\n'),
            (b'    visual.viewY = before->viewY + dy * (int32_t)step / denominator;\n    visual.destX = visual.viewX;\n    visual.destY = visual.viewY;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(EspNativeGameplaySession_hdGameplayInventory())\n        return EspNativeGameplayFrame_renderLiveHDVisualMove(render,&visual,outStats);\n#endif\n    return renderComposed(\n        render, &visual, (uint8_t)after->viewAngle, 1, 1, outStats);\n}\n', b'    visual.viewY = before->viewY + dy * (int32_t)step / denominator;\n    visual.destX = visual.viewX;\n    visual.destY = visual.viewY;\n    return renderComposed(\n        render, &visual, (uint8_t)after->viewAngle, 1, 1, outStats);\n}\n'),
        ),
        'esp_native_gameplay_gib_fx.c': (
            (b'     * border/arrow physical-present owner. No independent animation loop. */\n    EspNativeGameplayActionEngine_setImpactPainter(decoratePlayerImpact);\n    EspNativeGameplayPlayerResources_sessionService(doomRpg);\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    /* The prime-only regression does not run the real turn coordinator. */\n    if (!EspNativeGameplaySession_isActive()) return;\n#endif\n    EspNativeGameplayMonsterTurn_afterPlayerResourcesService(doomRpg);\n    EspNativeGameplayMonsterAttackVisual_service(doomRpg);\n    /* The first 85ms damage-cue pulse must not begin before synchronous\n', b'     * border/arrow physical-present owner. No independent animation loop. */\n    EspNativeGameplayActionEngine_setImpactPainter(decoratePlayerImpact);\n    EspNativeGameplayPlayerResources_sessionService(doomRpg);\n    EspNativeGameplayMonsterTurn_afterPlayerResourcesService(doomRpg);\n    EspNativeGameplayMonsterAttackVisual_service(doomRpg);\n    /* The first 85ms damage-cue pulse must not begin before synchronous\n'),
        ),
        'esp_native_gameplay_player_resources.c': (
            (b'        }\n    }\n    return count;\n}\n\nint EspNativeGameplayPlayerResources_moveFrameQuiet(void) {\n    return resources.view.pendingMove == 0U && resources.view.fatal == 0U;\n}\n\nint EspNativeGameplayPlayerResources_matchesPendingMove(\n    const EspPlayerViewState* before,\n    const EspPlayerViewState* after,\n    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint) {\n    const EspPlayerViewState* live = EspPlayerView_view();\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n\n    if (!before || !after || !checkpoint || !live || !runtime ||\n        resources.view.active != 1U || resources.view.fatal != 0U ||\n        resources.view.pendingMove != 1U || !resources.consumedBits ||\n        !resources.view.sourceArenaFNV1a ||\n        resources.view.sourceArenaFNV1a != runtime->arenaFNV1a ||\n        checkpoint->sourceArenaFNV1a != runtime->arenaFNV1a ||\n        checkpoint->targetMapId != resources.view.targetMapId ||\n        before->targetMapId != checkpoint->targetMapId ||\n        after->targetMapId != checkpoint->targetMapId ||\n        checkpoint->spriteCount != runtime->mapSpriteCount ||\n        checkpoint->spriteCount != resources.view.spriteCount ||\n        !checkpoint->consumedBytes ||\n        checkpoint->consumedBytes > sizeof(checkpoint->consumedBits) ||\n        checkpoint->consumedBytes != resources.view.consumedBytes ||\n        checkpoint->consumedCount != resources.view.consumedCount ||\n        memcmp(before, after, sizeof(*before)) == 0 ||\n        memcmp(before, &resources.pendingBefore, sizeof(*before)) ||\n        memcmp(after, &resources.pendingAfter, sizeof(*after)) ||\n        memcmp(after, live, sizeof(*after))) return 0;\n\n    return memcmp(checkpoint->consumedBits, resources.consumedBits,\n                  checkpoint->consumedBytes) == 0 &&\n           countConsumedBits(resources.consumedBits, checkpoint->consumedBytes) ==\n               checkpoint->consumedCount;\n}\n\nint EspNativeGameplayPlayerResources_snapshot(\n', b'        }\n    }\n    return count;\n}\n\nint EspNativeGameplayPlayerResources_snapshot(\n'),
            (b'        resources.view.consumedBytes == ((runtime->mapSpriteCount + 7U) >> 3U) &&\n        resources.consumedCapacity >= resources.view.consumedBytes;\n}\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n/* Borrow the current pending native MOVE, without clearing it or fabricating\n * a second movement record. The caller must keep the original owner armed\n * until its normal resource service consumes the move. */\nint EspNativeGameplayPlayerResources_borrowHDMove(\n    EspNativeGameplayResourceMoveLease* lease,\n    EspNativeGameplayPlayerResourcesSnapshot* checkpoint) {\n    if (!lease || !checkpoint || resources.view.pendingMove!=1U ||\n        resources.view.fatal || !resources.consumedBits ||\n        !resources.view.consumedBytes ||\n        resources.view.consumedBytes>sizeof(checkpoint->consumedBits)) return 0;\n    memset(checkpoint,0,sizeof(*checkpoint));\n    checkpoint->sourceArenaFNV1a=resources.view.sourceArenaFNV1a;\n    checkpoint->spriteCount=resources.view.spriteCount;\n    checkpoint->consumedCount=resources.view.consumedCount;\n    checkpoint->consumedBytes=(uint16_t)resources.view.consumedBytes;\n    checkpoint->targetMapId=resources.view.targetMapId;\n    memcpy(checkpoint->consumedBits,resources.consumedBits,checkpoint->consumedBytes);\n    lease->before=&resources.pendingBefore;\n    lease->after=&resources.pendingAfter;\n    lease->checkpoint=checkpoint;\n    return EspNativeGameplayPlayerResources_matchesPendingMove(\n        lease->before,lease->after,checkpoint);\n}\n#endif\n', b'        resources.view.consumedBytes == ((runtime->mapSpriteCount + 7U) >> 3U) &&\n        resources.consumedCapacity >= resources.view.consumedBytes;\n}\n'),
        ),
        'esp_native_gameplay_session.c': (
            (b'#include "esp_native_transition_presentation.h"\n#include "esp_player_view_state.h"\n#include "platform_video_c_bridge.h"\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include "platform_video_config.h"\n#include "esp_native_gameplay_frame_hd.h"\n#include "esp_native_gameplay_player_resources.h"\n#include "esp_map_catalog.h"\n#include "esp_map_runtime.h"\n#include "esp_res60_layout.h"\n#include "esp_res60_world_probe.h"\n#include "esp_native_font_sd.h"\n#if !defined(DOOMRPG_RES60_TEST_RUNNER) || !DOOMRPG_RES60_TEST_RUNNER\n#error "HD session prime requires the isolated RES60 runner"\n#endif\n#endif\n\n#define SESSION_STAGE_IDLE 0U\n#define SESSION_STAGE_FIRST_FRAME 1U\n', b'#include "esp_native_transition_presentation.h"\n#include "esp_player_view_state.h"\n#include "platform_video_c_bridge.h"\n\n#define SESSION_STAGE_IDLE 0U\n#define SESSION_STAGE_FIRST_FRAME 1U\n'),
            (b'#define SESSION_STAGE_LARGE_WARM 9U\n#define SESSION_STAGE_GAMEPLAY 10U\n#define SESSION_STAGE_ACTIVE 11U\n#define SESSION_STAGE_HD_PRIMED 12U\n#define SESSION_STAGE_HD_ACTIVATING 13U\n#define SESSION_STAGE_FAILED 255U\n\n/* Hardware-budget guardrails for this A/B only. They are deliberately\n', b'#define SESSION_STAGE_LARGE_WARM 9U\n#define SESSION_STAGE_GAMEPLAY 10U\n#define SESSION_STAGE_ACTIVE 11U\n#define SESSION_STAGE_FAILED 255U\n\n/* Hardware-budget guardrails for this A/B only. They are deliberately\n'),
            (b'} EspNativeGameplaySessionState;\n\nstatic EspNativeGameplaySessionState sessionState;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n/* One verified, pointer-free BSP inventory per session, not a second map.\n * Retained only by the isolated HD priming profile, not by Classic. */\nstatic EspBspInventory hdInventory;\nstatic uint32_t hdPrimeFNV;\nstatic uint32_t hdPrimeBottom;\nstatic uint8_t hdPrimeSdFont;\nstatic uint32_t hdBandFNV(const uint16_t* fb, size_t first, size_t end) {\n    uint32_t hash=2166136261U;\n    for(size_t i=first;i<end;++i){\n        hash=(hash^(uint8_t)fb[i])*16777619U;\n        hash=(hash^(uint8_t)(fb[i]>>8U))*16777619U;\n    }\n    return hash;\n}\n_Static_assert(sizeof(EspBspInventory)<=512U,"bounded HD session source");\n#endif\n\nstatic uint32_t heap8(void) {\n    return (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);\n', b'} EspNativeGameplaySessionState;\n\nstatic EspNativeGameplaySessionState sessionState;\n\nstatic uint32_t heap8(void) {\n    return (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);\n'),
            (b'    memset(outFrame, 0, sizeof(*outFrame));\n    memset(outPack, 0, sizeof(*outPack));\n    EspAssetPack_residentResetStats();\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    {\n        EspNativeGameplayFrameHDReport hd;\n        if (!EspNativeGameplayFrame_primeSessionHD(&hdInventory,&hd) ||\n            hd.finalPresented || hd.presentMicros || !hd.finalFNV ||\n            !EspAssetPack_isResident() || EspAssetPack_isOpen() ||\n            hd.rawFrameFNV!=0x8dad14a5U || hd.worldFNV!=0x3d3c7da5U ||\n            hd.weaponWorldFNV!=0xc883cc79U) return 0;\n        const uint16_t* fb=(const uint16_t*)Esp32PlatformVideo_framebuffer();\n        const uint32_t top=hdBandFNV(fb,0,ESP_RES60_WORLD_Y*ESP_RES60_WIDTH);\n        const uint32_t bottom=hdBandFNV(fb,ESP_RES60_HUD_BOTTOM_Y*ESP_RES60_WIDTH,\n                                         Esp32PlatformVideo_framebufferSizeBytes()/sizeof(*fb));\n        const uint8_t sdFont=!EspNativeFontSd_cydTestIdle();\n        if (top!=0x40324299U || !bottom || !hd.totalMicros ||\n            hd.hudStats.packReads!=72U ||\n            (!sdFont && (bottom!=0xfad33665U || hd.finalFNV!=0x7ecd9cedU))) return 0;\n        if (!hdPrimeFNV) {\n            hdPrimeFNV=hd.finalFNV;\n            hdPrimeBottom=bottom;\n            hdPrimeSdFont=sdFont;\n        }\n        if (hdPrimeFNV!=hd.finalFNV || hdPrimeBottom!=bottom ||\n            hdPrimeSdFont!=sdFont) return 0;\n        outFrame->active=1U;\n        outFrame->frameAfterFNV=hd.finalFNV;\n        outFrame->totalMicros=hd.totalMicros;\n        outFrame->hudPackReads=hd.hudStats.packReads;\n        EspAssetPack_residentGetStats(outPack);\n        printPackFrame(label,outFrame,outPack);\n        if (outPack->physicalOpens || outPack->validationPasses ||\n            !EspAssetPack_isMapFlashActive()) return 0;\n        printf("[CYDTEST] RES60-PRIME-PHASE phase=%s raw=%08x world=%08x weapon=%08x top=%08x bottom=%08x final=%08x font=%s us=%u present=0 reads=%u hits=%u stores=%u entryHits=%u opens=%u validations=%u large=%u\\n",\n               label,(unsigned)hd.rawFrameFNV,(unsigned)hd.worldFNV,\n               (unsigned)hd.weaponWorldFNV,(unsigned)top,(unsigned)bottom,\n               (unsigned)hd.finalFNV,sdFont?"SD":"PAK",\n               (unsigned)hd.totalMicros,(unsigned)outPack->physicalReads,\n               (unsigned)outPack->rangeCacheHits,(unsigned)outPack->rangeCacheStores,\n               (unsigned)outPack->entryCacheHits,(unsigned)outPack->physicalOpens,\n               (unsigned)outPack->validationPasses,(unsigned)EspAssetPack_isResidentLargeRangeEnabled());\n        return 1;\n    }\n#endif\n    if (!EspNativeGameplayFrame_renderTurn(\n            EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, outFrame)) {\n        return 0;\n', b'    memset(outFrame, 0, sizeof(*outFrame));\n    memset(outPack, 0, sizeof(*outPack));\n    EspAssetPack_residentResetStats();\n    if (!EspNativeGameplayFrame_renderTurn(\n            EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, outFrame)) {\n        return 0;\n'),
            (b'    EspNativeGraphicsCatalog_reset();\n\n    if (EspAssetPack_isOpen()) EspAssetPack_close();\n    #if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    EspRes60WorldProbe_releaseResidentRaster();\n    EspNativeFontSd_suspend();\n#endif\n    if (!EspAssetPack_isOpen() && EspAssetPack_isResident()) {\n        (void)EspAssetPack_residentEnd();\n    }\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    memset(&hdInventory,0,sizeof(hdInventory));\n    hdPrimeFNV=0U;\n    hdPrimeBottom=0U;\n    hdPrimeSdFont=0U;\n#endif\n    memset(&sessionState, 0, sizeof(sessionState));\n}\n\n', b'    EspNativeGraphicsCatalog_reset();\n\n    if (EspAssetPack_isOpen()) EspAssetPack_close();\n    if (!EspAssetPack_isOpen() && EspAssetPack_isResident()) {\n        (void)EspAssetPack_residentEnd();\n    }\n    memset(&sessionState, 0, sizeof(sessionState));\n}\n\n'),
            (b'        config->armor > config->maxArmor) {\n        return 0;\n    }\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    /* No checkpoint/loading/Classic presenter admission in the prime-only\n     * HD profile. Do not silently fall through to Classic. */\n    if (checkpointResume != 0U ||\n        Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES)\n        return 0;\n#endif\n    if (checkpointResume != 0U &&\n        !EspNativeResidentGameplay_armCheckpointResume()) {\n        return 0;\n', b'        config->armor > config->maxArmor) {\n        return 0;\n    }\n    if (checkpointResume != 0U &&\n        !EspNativeResidentGameplay_armCheckpointResume()) {\n        return 0;\n'),
            (b'    return sessionState.failed != 0U;\n}\n\nint EspNativeGameplaySession_isHDPriming(void) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    return sessionState.configured && !sessionState.failed &&\n           sessionState.stage>=SESSION_STAGE_SMALL_COLD &&\n           sessionState.stage<=SESSION_STAGE_LARGE_WARM &&\n           settledView(EspPlayerView_view()) &&\n           !EspNativeResidentGameplay_isActive();\n#else\n    return 0;\n#endif\n}\nint EspNativeGameplaySession_isHDPrimed(void) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    return sessionState.configured && !sessionState.failed &&\n           sessionState.stage==SESSION_STAGE_HD_PRIMED &&\n           hdPrimeFNV && EspAssetPack_isResident() &&\n           EspAssetPack_isMapFlashActive() &&\n           EspAssetPack_isResidentLargeRangeEnabled() && !EspAssetPack_isOpen() &&\n           !EspNativeResidentGameplay_isActive() &&\n           !EspNativeResidentGameplay_ownsWorldPresent();\n#else\n    return 0;\n#endif\n}\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n\n/* HD activation is an ordinary session-state transition, not an input owner. */\nint EspNativeGameplaySession_beginHDGameplay(void) {\n    if (!EspNativeGameplaySession_isHDPrimed()) return 0;\n    sessionState.stage=SESSION_STAGE_HD_ACTIVATING;\n    return 1;\n}\n\nconst EspBspInventory* EspNativeGameplaySession_hdGameplayInventory(void) {\n    const EspPlayerViewState* view=EspPlayerView_view();\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    return sessionState.configured && !sessionState.failed && hdPrimeFNV &&\n        (sessionState.stage==SESSION_STAGE_HD_ACTIVATING ||\n         sessionState.stage==SESSION_STAGE_ACTIVE) &&\n        view && view->targetMapId==ESP_MAP_ID_INTRO && runtime &&\n        hdInventory.crc32==runtime->sourceCrc32 &&\n        Esp32PlatformVideo_framebufferSizeBytes()==ESP_RES60_FRAMEBUFFER_BYTES &&\n        EspAssetPack_isResident() && EspAssetPack_isResidentLargeRangeEnabled()\n            ? &hdInventory : NULL;\n}\n#endif\n\n/* The immutable BSP resource set cannot list runtime-created missiles.\n * Preflight this sprite once during session loading, never during combat. */\nstatic int mapNeedsMonsterProjectile204(void) {\n', b'    return sessionState.failed != 0U;\n}\n\n/* The immutable BSP resource set cannot list runtime-created missiles.\n * Preflight this sprite once during session loading, never during combat. */\nstatic int mapNeedsMonsterProjectile204(void) {\n'),
            (b'\n    view = EspPlayerView_view();\n    if (!settledView(view)) return;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if (sessionState.stage==SESSION_STAGE_HD_PRIMED) return;\n    if (view->targetMapId!=ESP_MAP_ID_INTRO ||\n        EspNativeTransitionPresentation_isLoadingActive() ||\n        (EspNativeResidentGameplay_ownsWorldPresent() &&\n         !EspNativeGameplaySession_hdGameplayInventory())) {\n        failSession("HD prime unsupported owner/map");\n        return;\n    }\n#endif\n\n    /* A level load pays cache priming exactly once. Gameplay input is armed only\n     * after the PR #96/#97 hardware-proven order has completed:\n', b'\n    view = EspPlayerView_view();\n    if (!settledView(view)) return;\n\n    /* A level load pays cache priming exactly once. Gameplay input is armed only\n     * after the PR #96/#97 hardware-proven order has completed:\n'),
            (b'                continue;\n            }\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n            {\n                const EspMapRuntimeView* runtime=EspMapRuntime_view();\n                EspNativeGameplayPlayerResourcesSnapshot resources;\n                /* The real native session owns this verified source; no\n                 * fixture pointer is passed to the renderer or retained. */\n                if (!runtime || !runtime->arena ||\n                    !EspBspReader_inventoryPackEntry(\n                        EspMapCatalog_nameForId(view->targetMapId),&hdInventory) ||\n                    hdInventory.crc32!=runtime->sourceCrc32 ||\n                    hdInventory.sourceBytes!=runtime->sourceBytes ||\n                    hdInventory.plan.persistentBytes!=runtime->arenaBytes ||\n                    !EspNativeGameplayPlayerResources_snapshot(&resources) ||\n                    EspAssetPack_isOpen()) {\n                    failSession("HD source/resource owner");\n                    return;\n                }\n                printf("[RES60P85] SOURCE map=%u crc=%08x arena=%08x inventoryBytes=%u root=real\\n",\n                       (unsigned)view->targetMapId,(unsigned)runtime->sourceCrc32,\n                       (unsigned)runtime->arenaFNV1a,(unsigned)sizeof(hdInventory));\n                sessionState.stage=SESSION_STAGE_HUD;\n                continue;\n            }\n#endif\n            frameStatus = EspNativeFirstFrame_route(EspNativeRootOwners_live()->render, view);\n            if (frameStatus != ESP_NATIVE_FIRST_FRAME_OK) {\n                failSession("first resident frame");\n', b'                continue;\n            }\n\n            frameStatus = EspNativeFirstFrame_route(EspNativeRootOwners_live()->render, view);\n            if (frameStatus != ESP_NATIVE_FIRST_FRAME_OK) {\n                failSession("first resident frame");\n'),
            (b'                failSession("initial HUD ready");\n                return;\n            }\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n            /* The HD HUD is only a partial composition until cache priming. */\n            if (Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES) {\n                failSession("HD initial HUD geometry");\n                return;\n            }\n#else\n            if (!EspNativeTransitionPresentation_isLoadingActive() &&\n                !Esp32PlatformVideo_present()) {\n                failSession("initial HUD present");\n                return;\n            }\n#endif\n            printf("[ENGINESESSION] HUD map=%u hp=%u/%u armor=%u/%u weapon=%u ammo=%u resources=%u pixels=%u reads=%u presented=%u loadingSuppressed=%u\\n",\n                   (unsigned int)view->targetMapId,\n                   (unsigned int)model.health,\n', b'                failSession("initial HUD ready");\n                return;\n            }\n            if (!EspNativeTransitionPresentation_isLoadingActive() &&\n                !Esp32PlatformVideo_present()) {\n                failSession("initial HUD present");\n                return;\n            }\n            printf("[ENGINESESSION] HUD map=%u hp=%u/%u armor=%u/%u weapon=%u ammo=%u resources=%u pixels=%u reads=%u presented=%u loadingSuppressed=%u\\n",\n                   (unsigned int)view->targetMapId,\n                   (unsigned int)model.health,\n'),
            (b'                   (unsigned int)stats.resourcesValidated,\n                   (unsigned int)stats.pixelsWritten,\n                   (unsigned int)stats.packReads,\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n                   0U,1U);\n#else\n                   EspNativeTransitionPresentation_isLoadingActive() ? 0U : 1U,\n                   EspNativeTransitionPresentation_isLoadingActive() ? 1U : 0U);\n#endif\n            sessionState.stage = SESSION_STAGE_DEPENDENCIES;\n            continue;\n        }\n', b'                   (unsigned int)stats.resourcesValidated,\n                   (unsigned int)stats.pixelsWritten,\n                   (unsigned int)stats.packReads,\n                   EspNativeTransitionPresentation_isLoadingActive() ? 0U : 1U,\n                   EspNativeTransitionPresentation_isLoadingActive() ? 1U : 0U);\n            sessionState.stage = SESSION_STAGE_DEPENDENCIES;\n            continue;\n        }\n'),
            (b'            continue;\n        }\n\n        if (sessionState.stage == SESSION_STAGE_GAMEPLAY ||\n            sessionState.stage == SESSION_STAGE_HD_ACTIVATING) {\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n            if (sessionState.stage == SESSION_STAGE_GAMEPLAY) {\n            /* Exactly one complete HD publication. Neither the Classic\n             * first-world lease nor any Classic decorators are admitted. */\n            if (!hdPrimeFNV || EspAssetPack_isOpen() ||\n                !EspAssetPack_isResidentLargeRangeEnabled() ||\n                EspNativeResidentGameplay_ownsWorldPresent() ||\n                EspRes60Layout_fnv((const uint16_t*)Esp32PlatformVideo_framebuffer(),\n                    Esp32PlatformVideo_framebufferSizeBytes())!=hdPrimeFNV ||\n                !Esp32PlatformVideo_present() ||\n                EspRes60Layout_fnv((const uint16_t*)Esp32PlatformVideo_framebuffer(),\n                    Esp32PlatformVideo_framebufferSizeBytes())!=hdPrimeFNV) {\n                failSession("HD final publication");\n                return;\n            }\n            sessionState.stage=SESSION_STAGE_HD_PRIMED;\n            printf("[CYDTEST] RES60-PRIME-PRESENT map=%u frame=%08x present=1 root=real gameplay=NOT_STARTED heap8=%u largest8=%u\\n",\n                   (unsigned)view->targetMapId,(unsigned)hdPrimeFNV,\n                   (unsigned)heap8(),(unsigned)largest8());\n            return;\n            }\n#endif\n            if (!sessionState.gameplayBudgetStarted) {\n                sessionState.gameplayBudgetBefore = ramBudgetSnapshot();\n                sessionState.gameplayBudgetStarted = 1U;\n', b'            continue;\n        }\n\n        if (sessionState.stage == SESSION_STAGE_GAMEPLAY) {\n            if (!sessionState.gameplayBudgetStarted) {\n                sessionState.gameplayBudgetBefore = ramBudgetSnapshot();\n                sessionState.gameplayBudgetStarted = 1U;\n'),
        ),
        'esp_native_gameplay_weapon.c': (
            (b'#include "esp_native_gameplay_weapon.h"\n#include "esp_native_gameplay_player_pain_visual.h"\n#include "platform_video_config.h"\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\n#include "esp_res60_layout.h"\n#endif\n\n#define MAP_HEADER 16U\n#define PALETTE_HEADER 4U\n', b'#include "esp_native_gameplay_weapon.h"\n#include "esp_native_gameplay_player_pain_visual.h"\n#include "platform_video_config.h"\n\n#define MAP_HEADER 16U\n#define PALETTE_HEADER 4U\n'),
            (b'                          const WeaponFrame* frame,\n                          int anchorX,\n                          int anchorY,\n                          int viewportY,\n                          EspNativeGameplayWeaponStats* stats) {\n    uint16_t* framebuffer;\n    int pitchPixels;\n', b'                          const WeaponFrame* frame,\n                          int anchorX,\n                          int anchorY,\n                          EspNativeGameplayWeaponStats* stats) {\n    uint16_t* framebuffer;\n    int pitchPixels;\n'),
            (b'\n                for (dy = y0; dy < y1; ++dy) {\n                    uint16_t* row = framebuffer +\n                        (viewportY + dy) * pitchPixels +\n                        DOOMRPG_VIEWPORT_X;\n                    int dx;\n                    for (dx = x0; dx < x1; ++dx) {\n', b'\n                for (dy = y0; dy < y1; ++dy) {\n                    uint16_t* row = framebuffer +\n                        (DOOMRPG_VIEWPORT_Y + dy) * pitchPixels +\n                        DOOMRPG_VIEWPORT_X;\n                    int dx;\n                    for (dx = x0; dx < x1; ++dx) {\n'),
            (b'    return cursor == frame->active;\n}\n\nstatic int renderWeapon(\n    struct Render_s* renderBase,\n    uint8_t weapon,\n    uint8_t weaponsPresent,\n    EspNativeGameplayWeaponStats* outStats,\n    int hd) {\n    Render_t* render = (Render_t*)renderBase;\n    EspNativeGameplayWeaponStats stats;\n    WeaponSources sources;\n', b'    return cursor == frame->active;\n}\n\nint EspNativeGameplayWeapon_render(\n    struct Render_s* renderBase,\n    uint8_t weapon,\n    uint8_t weaponsPresent,\n    EspNativeGameplayWeaponStats* outStats) {\n    Render_t* render = (Render_t*)renderBase;\n    EspNativeGameplayWeaponStats stats;\n    WeaponSources sources;\n'),
            (b'    int cacheHit = 0;\n    int ok = 0;\n\n    int viewportY = DOOMRPG_VIEWPORT_Y;\n    int geometryOk = render != NULL && DOOMRPG_VIEWPORT_X == 0 &&\n        DOOMRPG_VIEWPORT_Y == 20 && render->screenWidth == 160 &&\n        render->screenHeight == 80;\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\n    if (hd) {\n        viewportY = ESP_RES60_WORLD_Y;\n        geometryOk = render != NULL && DOOMRPG_VIEWPORT_X == 0 &&\n            render->screenWidth == ESP_RES60_WIDTH &&\n            render->screenHeight == ESP_RES60_WORLD_ROWS &&\n            render->pitch == ESP_RES60_WIDTH * sizeof(uint16_t);\n    }\n#else\n    if (hd) return 0;\n#endif\n\n    memset(&stats, 0, sizeof(stats));\n    stats.weapon = weapon;\n    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));\n\n    if ((workspace != NULL && workspace->busy) ||\n        render == NULL || outStats == NULL ||\n        render->framebuffer == NULL || !geometryOk || render->shapeData != NULL ||\n        render->mediaTexels != NULL || EspAssetPack_isOpen()) {\n        printf("[WEAPON] FAILED contract weapon=%u screen=%d,%d/%dx%d clip=%d,%d..%d,%d shapeData=%p mediaTexels=%p pack=%u\\n",\n               (unsigned int)weapon,\n', b'    int cacheHit = 0;\n    int ok = 0;\n\n    memset(&stats, 0, sizeof(stats));\n    stats.weapon = weapon;\n    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));\n\n    if ((workspace != NULL && workspace->busy) ||\n        render == NULL || outStats == NULL ||\n        render->framebuffer == NULL || DOOMRPG_VIEWPORT_X != 0 ||\n        DOOMRPG_VIEWPORT_Y != 20 || render->screenWidth != 160 ||\n        render->screenHeight != 80 || render->shapeData != NULL ||\n        render->mediaTexels != NULL || EspAssetPack_isOpen()) {\n        printf("[WEAPON] FAILED contract weapon=%u screen=%d,%d/%dx%d clip=%d,%d..%d,%d shapeData=%p mediaTexels=%p pack=%u\\n",\n               (unsigned int)weapon,\n'),
            (b'    render->screenBottom = render->screenHeight;\n    clipSaved = 1;\n\n    if (!rasterizeFrame(render, frame, anchorX, anchorY, viewportY, &stats)) {\n        printf("[WEAPON] FAILED raster weapon=%u logical=%u actual=%u frame=%u\\n",\n               (unsigned int)weapon,\n               (unsigned int)logical,\n', b'    render->screenBottom = render->screenHeight;\n    clipSaved = 1;\n\n    if (!rasterizeFrame(render, frame, anchorX, anchorY, &stats)) {\n        printf("[WEAPON] FAILED raster weapon=%u logical=%u actual=%u frame=%u\\n",\n               (unsigned int)weapon,\n               (unsigned int)logical,\n'),
            (b'    workspace->busy = 0U;\n    return ok;\n}\n\nint EspNativeGameplayWeapon_render(struct Render_s* renderBase, uint8_t weapon,\n    uint8_t weaponsPresent, EspNativeGameplayWeaponStats* outStats) {\n    return renderWeapon(renderBase, weapon, weaponsPresent, outStats, 0);\n}\n\n#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER\nint EspNativeGameplayWeapon_renderHD(uint16_t* framebuffer, size_t bytes,\n    uint8_t weapon, uint8_t weaponsPresent, EspNativeGameplayWeaponStats* outStats) {\n    if (outStats) memset(outStats, 0, sizeof(*outStats));\n    if (!framebuffer || bytes != ESP_RES60_FRAMEBUFFER_BYTES || !outStats)\n        return 0;\n    /* Geometry-only adapter, not an engine or resident Render owner.\n     * The shared native decoder/rasterizer retains the sole pose workspace. */\n    Render_t target = {0};\n    target.framebuffer = (byte*)framebuffer;\n    target.pitch = ESP_RES60_WIDTH * sizeof(uint16_t);\n    target.screenWidth = ESP_RES60_WIDTH;\n    target.screenHeight = ESP_RES60_WORLD_ROWS;\n    return renderWeapon(&target, weapon, weaponsPresent, outStats, 1);\n}\n#endif\n', b'    workspace->busy = 0U;\n    return ok;\n}\n'),
        ),
        'esp_native_resident_gameplay.c': (
            (b'#include "platform_touch_events.h"\n#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include "esp_res60_locomotion_policy.h"\n#endif\n\ntypedef struct EspNativeResidentGameplayState_s {\n    uint32_t taps;\n', b'#include "platform_touch_events.h"\n#include "platform_video_c_bridge.h"\n#include "platform_video_config.h"\n\ntypedef struct EspNativeResidentGameplayState_s {\n    uint32_t taps;\n'),
            (b'        EspPerfGameP1_inputAccepted(EspNativeGameplayInput_peek()->sequence,\n                                     (uint64_t)esp_timer_get_time());\n#endif\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n        /* A camera frame is the visible acknowledgement for locomotion.\n         * Never paint a journal that would force two full LCD transfers\n         * before dispatch. A previously active lease follows the old path. */\n        if(EspRes60Locomotion_cameraFeedback(hit.action,\n                EspNativeGameplaySession_hdGameplayInventory()!=NULL &&\n                EspNativeResidentGameplay_turnLampWorld() &&\n                !EspNativeGameplayPresentGate_isArmed(),\n                EspNativeGameplayControls_isActive())){\n            printf("[RESIDENTGAMEPLAY] QUEUE tap=%u action=%s zone=%u logical=%d,%d context=WORLD feedback=camera noPrePresent=1\\n",\n                   (unsigned)gameplayState.taps,\n                   EspNativeGameplayInput_actionName(hit.action),\n                   (unsigned)hit.zone,logicalX,logicalY);\n            return;\n        }\n#endif\n        /* Replace any prior touch pixel lease before drawing a new one.\n         * World input is already admitted; no time-based cooldown. */\n        if (EspNativeGameplayControls_isActive() &&\n', b'        EspPerfGameP1_inputAccepted(EspNativeGameplayInput_peek()->sequence,\n                                     (uint64_t)esp_timer_get_time());\n#endif\n        /* Replace any prior touch pixel lease before drawing a new one.\n         * World input is already admitted; no time-based cooldown. */\n        if (EspNativeGameplayControls_isActive() &&\n'),
            (b'        uint8_t previews = 0U;\n        uint8_t step;\n        uint32_t previewUs = 0U;\n        uint8_t previewCount=2U, denominator=3U;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n        /* P90 on CYD: each HD preview costs ~206ms. One midpoint keeps\n         * a genuine rotation image without doubling that added latency. */\n        if(EspNativeGameplaySession_hdGameplayInventory()){\n            previewCount=1U;denominator=2U;\n        }\n#endif\n\n        for (step = 1U; step <= previewCount && delta != 0; ++step) {\n            EspPlayerViewState visual = afterView;\n            EspNativeGameplayFrameStats intermediate;\n            const int interpolated =\n                ((int)result.angleBefore + (delta * (int)step) / denominator + 256) & 255;\n            visual.viewAngle = interpolated;\n            visual.destAngle = interpolated;\n            memset(&intermediate, 0, sizeof(intermediate));\n', b'        uint8_t previews = 0U;\n        uint8_t step;\n        uint32_t previewUs = 0U;\n\n        for (step = 1U; step <= 2U && delta != 0; ++step) {\n            EspPlayerViewState visual = afterView;\n            EspNativeGameplayFrameStats intermediate;\n            const int interpolated =\n                ((int)result.angleBefore + (delta * (int)step) / 3 + 256) & 255;\n            visual.viewAngle = interpolated;\n            visual.destAngle = interpolated;\n            memset(&intermediate, 0, sizeof(intermediate));\n'),
            (b'            }\n            ++previews;\n            previewUs += intermediate.totalMicros;\n            printf("[VIEWANIM] FRAME mode=rotate step=%u/%u camera=%d logical=%u rendered=yes presented=%u totalUs=%u gameplayStable=yes\\n",\n                   (unsigned int)step,(unsigned int)previewCount, interpolated,\n                   (unsigned int)afterView.viewAngle,\n                   (unsigned int)intermediate.finalPresented,\n                   (unsigned int)intermediate.totalMicros);\n', b'            }\n            ++previews;\n            previewUs += intermediate.totalMicros;\n            printf("[VIEWANIM] FRAME mode=rotate step=%u/2 camera=%d logical=%u rendered=yes presented=%u totalUs=%u gameplayStable=yes\\n",\n                   (unsigned int)step, interpolated,\n                   (unsigned int)afterView.viewAngle,\n                   (unsigned int)intermediate.finalPresented,\n                   (unsigned int)intermediate.totalMicros);\n'),
            (b'            gameplayState.checkpointResumeArmed != 0U;\n        if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL ||\n            !EspNativeGameplayHud_isReady() ||\n            (!EspNativeFirstFrame_isReady() && !checkpointResume\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n             && !EspNativeGameplaySession_hdGameplayInventory()\n#endif\n            ) ||\n            (checkpointResume &&\n             (!EspAssetPack_isResident() ||\n              !EspAssetPack_isResidentLargeRangeEnabled() ||\n', b'            gameplayState.checkpointResumeArmed != 0U;\n        if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL ||\n            !EspNativeGameplayHud_isReady() ||\n            (!EspNativeFirstFrame_isReady() && !checkpointResume) ||\n            (checkpointResume &&\n             (!EspAssetPack_isResident() ||\n              !EspAssetPack_isResidentLargeRangeEnabled() ||\n'),
            (b'             * first visible frame. Clear it on both success and failure; do\n             * not mark gameplay active or install input before publication. */\n            gameplayState.firstWorldPresentArmed = 1U;\n            int presentOk;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n            if(EspNativeGameplaySession_hdGameplayInventory()){\n                EspNativeGameplayFrameStats initial;\n                presentOk=EspNativeGameplayFrame_renderTurn(\n                    EspNativeRootOwners_live()->render,(uint8_t)view->viewAngle,&initial);\n            }else\n#endif\n            presentOk=Esp32PlatformVideo_present();\n            if (!presentOk) {\n                gameplayState.firstWorldPresentArmed = 0U;\n                printf("[RESIDENTGAMEPLAY] WAIT facing-label initial present\\n");\n                return;\n', b'             * first visible frame. Clear it on both success and failure; do\n             * not mark gameplay active or install input before publication. */\n            gameplayState.firstWorldPresentArmed = 1U;\n            if (!Esp32PlatformVideo_present()) {\n                gameplayState.firstWorldPresentArmed = 0U;\n                printf("[RESIDENTGAMEPLAY] WAIT facing-label initial present\\n");\n                return;\n'),
        ),
    }
    for new, old in hunks.get(filename, ()):
        assert current.count(new) == 1, (filename, "RES60 exact delta drift")
        current = current.replace(new, old, 1)
    return current

def original_body_parity() -> None:
    marker = GUARD.encode("ascii")
    for filename, blob in BEFORE.items():
        current = restore_pre_res60(filename, (SOURCES / filename).read_bytes())
        if filename == "esp_native_gameplay_action_engine.c":
            # Reverse the exact radius-transaction delta before the pinned
            # C5c2b predecessor assertion. Never relax the historical hash.
            from native_s7_history import restore_pre_s7
            current = restore_pre_s7(filename, current)
        from world_present_chain_history import restore_pre_world_present_chain
        current = restore_pre_world_present_chain(filename, current)
        if filename == "esp_native_gameplay_player_resources.c":
            resume_guard = (b"    /* HUB LOAD can replace the session during resident input. Let the next\n"
                            b"     * session service adopt the checkpoint before any outer action runs. */\n"
                            b"    if (!EspNativeGameplaySession_isActive()) return;\n")
            assert current.count(resume_guard) == 1
            current = current.replace(resume_guard, b"", 1)
            post_move_guard = (b"    /* A committed MOVE may initiate another map/session or fail its resource\n"
                               b"     * owner. Never dispatch combat on the now-retired map after that call. */\n"
                               b"    if (resources.view.fatal != 0U || !EspNativeGameplaySession_isActive()) return;\n")
            assert current.count(post_move_guard) == 1
            current = current.replace(post_move_guard, b"", 1)
        if filename == "esp_native_gameplay_gib_fx.c":
            from subtype10_c5c4_hit_history import restore_pre_c5c4_hit
            from subtype10_gib_repaint_history import restore_pre_gib_repaint
            current = restore_pre_c5c4_hit(restore_pre_gib_repaint(current))
        from cyd_load_modal_history import restore_pre_cyd_load_modal
        current = restore_pre_cyd_load_modal(filename, current)
        if filename == "esp_native_gameplay_action_engine.c":
            # Reverse only the exact C5c2b candidate delta before frozen history.
            added = (
                b"\n"
                b"/* C5c2b fresh top-bar transaction: no flash snapshot or timer writes. */\n"
                b"enum {\n"
                b"    ACTION_PAINT_PENDING = 1,\n"
                b"    ACTION_PAINT_VISIBLE = 2,\n"
                b"    ACTION_PAINT_STATUS = 3,\n"
                b"    ACTION_PAINT_FACING = 4\n"
                b"};\n"
                b"_Static_assert(sizeof(ActionEngineState) <= UINT16_MAX, \"action witness range\");\n"
                b"#if defined(ESP_PLATFORM)\n"
                b"_Static_assert(sizeof(EspNativeGameplayActionPaintCandidate) <= 64U,\n"
                b"               \"fresh top-bar candidate budget\");\n"
                b"#endif\n"
                b"\n"
                b"static uint32_t actionPaintFingerprint(void) {\n"
                b"    return removedFNV((const uint8_t*)&actionState, (uint16_t)sizeof(actionState));\n"
                b"}\n"
                b"\n"
                b"static int actionPaintAdmitted(void) {\n"
                b"    return EspNativeGameplayActionEngine_isResidentForCurrentMap() &&\n"
                b"        !EspAssetPack_isOpen() &&\n"
                b"        Esp32PlatformVideo_framebuffer() != NULL &&\n"
                b"        Esp32PlatformVideo_framebufferSizeBytes() ==\n"
                b"            (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t) &&\n"
                b"        !actionState.viewportFlashPending && !actionState.viewportFlashVisible &&\n"
                b"        !actionState.viewportFlashSnapshotValid && !actionState.viewportFlashLit &&\n"
                b"        !directionCue.pendingValid && !directionCue.snapshotValid &&\n"
                b"        !directionCue.activeSide && !directionCue.workActive &&\n"
                b"        !directionCue.stageNonlethalBorder;\n"
                b"}\n"
                b"\n"
                b"static int actionPaintSelect(uint8_t* source, uint8_t* kind) {\n"
                b"    const EspMapStatusMessageState* status = EspNativeGameplayStatusMessage_view();\n"
                b"    if (status == NULL) return 0;\n"
                b"    *kind = ACTION_FEEDBACK_NONE;\n"
                b"    if (actionState.feedbackPending) {\n"
                b"        *source = ACTION_PAINT_PENDING;\n"
                b"        *kind = actionState.feedbackKind;\n"
                b"    } else if (actionState.feedbackVisible) {\n"
                b"        *source = ACTION_PAINT_VISIBLE;\n"
                b"        *kind = actionState.feedbackVisibleKind;\n"
                b"    } else {\n"
                b"        *source = EspMapStatusMessage_isActive(status)\n"
                b"            ? ACTION_PAINT_STATUS : ACTION_PAINT_FACING;\n"
                b"        return 1;\n"
                b"    }\n"
                b"    return *kind > ACTION_FEEDBACK_NONE &&\n"
                b"        *kind <= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_STATUS_TEXT &&\n"
                b"        feedbackText(*kind) != NULL;\n"
                b"}\n"
                b"\n"
                b"void EspNativeGameplayActionEngine_abortPaintCandidate(\n"
                b"    EspNativeGameplayActionPaintCandidate* candidate) {\n"
                b"    if (candidate != NULL) memset(candidate, 0, sizeof(*candidate));\n"
                b"}\n"
                b"\n"
                b"int EspNativeGameplayActionEngine_preparePaintCandidate(\n"
                b"    EspNativeGameplayActionPaintCandidate* candidate) {\n"
                b"    if (candidate == NULL) return 0;\n"
                b"    EspNativeGameplayActionEngine_abortPaintCandidate(candidate);\n"
                b"    if (!actionPaintAdmitted() ||\n"
                b"        !actionPaintSelect(&candidate->source, &candidate->kind) ||\n"
                b"        !EspNativeGameplayStatusMessage_preparePaintCandidate(&candidate->status) ||\n"
                b"        !EspNativeGameplayFacingLabel_preparePaintCandidate(&candidate->facing)) {\n"
                b"        EspNativeGameplayActionEngine_abortPaintCandidate(candidate);\n"
                b"        return 0;\n"
                b"    }\n"
                b"    candidate->framebuffer = Esp32PlatformVideo_framebuffer();\n"
                b"    candidate->actionFNV = actionPaintFingerprint();\n"
                b"    candidate->ready = 1U;\n"
                b"    return 1;\n"
                b"}\n"
                b"\n"
                b"static int actionPaintMatches(const EspNativeGameplayActionPaintCandidate* candidate) {\n"
                b"    uint8_t source, kind;\n"
                b"    return candidate != NULL && candidate->ready == 1U &&\n"
                b"        actionPaintAdmitted() &&\n"
                b"        candidate->framebuffer == Esp32PlatformVideo_framebuffer() &&\n"
                b"        candidate->actionFNV == actionPaintFingerprint() &&\n"
                b"        actionPaintSelect(&source, &kind) &&\n"
                b"        source == candidate->source && kind == candidate->kind &&\n"
                b"        EspNativeGameplayStatusMessage_canCommitPaintCandidate(&candidate->status) &&\n"
                b"        EspNativeGameplayFacingLabel_canCommitPaintCandidate(&candidate->facing);\n"
                b"}\n"
                b"\n"
                b"int EspNativeGameplayActionEngine_paintCandidate(\n"
                b"    EspNativeGameplayActionPaintCandidate* candidate) {\n"
                b"    int ok;\n"
                b"    if (candidate == NULL) return 0;\n"
                b"    candidate->painted = 0U;\n"
                b"    if (!actionPaintMatches(candidate)) return 0;\n"
                b"    if (candidate->source == ACTION_PAINT_STATUS) {\n"
                b"        ok = EspNativeGameplayStatusMessage_paintCandidate(&candidate->status);\n"
                b"    } else {\n"
                b"        ok = paintFeedbackImpl(candidate->kind, 0);\n"
                b"    }\n"
                b"    if (!ok) return 0;\n"
                b"    candidate->painted = 1U;\n"
                b"    return 1;\n"
                b"}\n"
                b"\n"
                b"int EspNativeGameplayActionEngine_canCommitPaintCandidate(\n"
                b"    const EspNativeGameplayActionPaintCandidate* candidate) {\n"
                b"    return actionPaintMatches(candidate) && candidate->painted == 1U &&\n"
                b"        (candidate->source != ACTION_PAINT_STATUS ||\n"
                b"         candidate->status.painted == 1U);\n"
                b"}\n"
                b"\n"
                b"int EspNativeGameplayActionEngine_commitPaintCandidate(\n"
                b"    EspNativeGameplayActionPaintCandidate* candidate,\n"
                b"    Esp32PlatformVideoWorldReceipt receipt, uint32_t presentedAtMs) {\n"
                b"    int ok = receipt == ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED &&\n"
                b"        EspNativeGameplayActionEngine_canCommitPaintCandidate(candidate);\n"
                b"    if (ok && candidate->source == ACTION_PAINT_STATUS) {\n"
                b"        ok = EspNativeGameplayStatusMessage_commitPaintCandidate(\n"
                b"            &candidate->status, receipt, 1);\n"
                b"    } else if (ok && candidate->source == ACTION_PAINT_FACING) {\n"
                b"        ok = EspNativeGameplayFacingLabel_commitPaintCandidate(\n"
                b"            &candidate->facing, receipt, 1);\n"
                b"    }\n"
                b"    /* No intervening calls or mutations after validation of all leases.\n"
                b"     * Timed feedback masks BOTH fallback owners; their dirty bits survive.\n"
                b"     * A visible refresh retains its original timestamp and FIFO exactly. */\n"
                b"    if (ok) {\n"
                b"        if (candidate->source == ACTION_PAINT_PENDING) {\n"
                b"            actionState.feedbackPending = 0U;\n"
                b"            actionState.feedbackKind = ACTION_FEEDBACK_NONE;\n"
                b"            actionState.feedbackVisible = 1U;\n"
                b"            actionState.feedbackVisibleKind = candidate->kind;\n"
                b"            actionState.feedbackShownAtMs = presentedAtMs;\n"
                b"        }\n"
                b"        actionState.framebufferFresh = 0U;\n"
                b"    }\n"
                b"    EspNativeGameplayActionEngine_abortPaintCandidate(candidate);\n"
                b"    return ok;\n"
                b"}\n"
            )
            assert current.count(added) == 1 and current.endswith(added), "C5c2b top-bar candidate delta drift"
            current = current[:-len(added)]
            for new, old in (
                (b"#include \"esp_native_gameplay_action_engine.h\"\n#include \"esp_native_gameplay_action_paint_candidate.h\"", b"#include \"esp_native_gameplay_action_engine.h\""),
                (b"static int paintFeedback(uint8_t feedback) {\n    return paintFeedbackImpl(feedback, 1);\n}\n\n", b""),
                (b"static int paintFeedbackImpl(uint8_t feedback, int acknowledgeFacing) {", b"static int paintFeedback(uint8_t feedback) {"),
                (b"            /* Candidate status is painted through its separate lease. */\n            if (!acknowledgeFacing || !EspNativeGameplayStatusMessage_repaintCurrent()) return 0;", b"            if (!EspNativeGameplayStatusMessage_repaintCurrent()) return 0;"),
                (b"    if (ok && feedback == ACTION_FEEDBACK_NONE && acknowledgeFacing) {\n        EspNativeGameplayFacingLabel_markPainted();", b"    if (ok && feedback == ACTION_FEEDBACK_NONE) {\n        EspNativeGameplayFacingLabel_markPainted();"),
            ):
                assert current.count(new) == 1, "C5c2b shared painter delta drift"
                current = current.replace(new, old, 1)
            assert git_blob(current) == "73a5ea8c6bd9cc11786a4b50fddc4b9d6e05da19", "C5c2b predecessor blob drift"
        # C5c2b2: reverse only the exact appended read-only residency leaves.
        if filename == "esp_native_gameplay_action_engine.c":
            added = "\n/* C5c2b2: authenticate existing removed-bit projection without ensureOwner. */\nint EspNativeGameplayActionEngine_isResidentForCurrentMap(void) {\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();\n    const EspPlayerViewState* view = EspPlayerView_view();\n    return runtime != NULL && runtime->arenaFNV1a != 0U &&\n        topology != NULL && view != NULL && view->active == 1U &&\n        view->targetMapId != 0U && runtime->mapSpriteCount == topology->spriteCount &&\n        runtime->mapSpriteCount <= ACTION_MAX_SPRITES &&\n        actionState.ready == 1U && actionState.arenaFNV == runtime->arenaFNV1a &&\n        actionState.spriteCount == runtime->mapSpriteCount &&\n        actionState.targetMapId == view->targetMapId;\n}\n".encode("ascii")
            assert current.count(added) == 1 and current.endswith(added), "C5c2b2 residency delta drift"
            current = current[:-len(added)]
            assert git_blob(current) == "d84d56a833cab20c8969243b3139381a3c1f6d20", "C5c2b1 residency predecessor blob drift"
        if filename == "esp_native_gameplay_player_resources.c":
            added = "\n/* C5c2b2: authenticate consumed-bit projection without ensureOwner.\n * Pending MOVE is allowed; its enclosing lease owns stability. */\nint EspNativeGameplayPlayerResources_isResidentForCurrentMap(void) {\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    const EspPlayerViewState* view = EspPlayerView_view();\n    return runtime != NULL && runtime->arenaFNV1a != 0U &&\n        runtime->mapSpriteCount != 0U && runtime->mapSpriteCount <= UINT16_MAX &&\n        view != NULL && view->active == 1U && view->targetMapId != 0U &&\n        resources.view.active == 1U && resources.view.fatal == 0U &&\n        resources.view.sourceArenaFNV1a == runtime->arenaFNV1a &&\n        resources.view.spriteCount == runtime->mapSpriteCount &&\n        resources.view.targetMapId == view->targetMapId &&\n        resources.consumedBits != NULL &&\n        resources.view.consumedBytes == ((runtime->mapSpriteCount + 7U) >> 3U) &&\n        resources.consumedCapacity >= resources.view.consumedBytes;\n}\n".encode("ascii")
            assert current.count(added) == 1 and current.endswith(added), "C5c2b2 residency delta drift"
            current = current[:-len(added)]
            assert git_blob(current) == "caff4c6de631631972380efa7a1862ee9ee9e085", "C5c2b1 residency predecessor blob drift"
        if filename == "esp_native_gameplay_player_resources.c":
            # Reverse only the exact additive B5m-c2b3b2b pickup lease leaf.
            added = "\n/* Authenticate the actual pickup lease without ensure or fingerprint writes. */\nint EspNativeGameplayPlayerResources_moveLeaseMatches(\n    uint32_t arena, const EspPlayerViewState* before,\n    const EspPlayerViewState* after) {\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    const EspPlayerViewState* live = EspPlayerView_view();\n    const EspPlayerViewState zero = {0};\n    if (!arena || !before || !runtime || runtime->arenaFNV1a != arena ||\n        !live || resources.view.active != 1U || resources.view.fatal ||\n        resources.view.sourceArenaFNV1a != arena ||\n        resources.view.spriteCount != runtime->mapSpriteCount ||\n        resources.view.targetMapId != before->targetMapId ||\n        resources.view.targetMapId != live->targetMapId ||\n        !resources.consumedBits ||\n        resources.view.consumedBytes != ((runtime->mapSpriteCount + 7U) >> 3U) ||\n        resources.consumedCapacity < resources.view.consumedBytes) return 0;\n    if (!after)\n        return resources.view.pendingMove == 0U &&\n            !memcmp(live, before, sizeof(*live)) &&\n            !memcmp(&resources.pendingBefore, &zero, sizeof(zero)) &&\n            !memcmp(&resources.pendingAfter, &zero, sizeof(zero));\n    return resources.view.pendingMove == 1U &&\n        !memcmp(live, after, sizeof(*live)) &&\n        !memcmp(&resources.pendingBefore, before, sizeof(*before)) &&\n        !memcmp(&resources.pendingAfter, after, sizeof(*after));\n}\n".encode("ascii")
            assert current.count(added) == 1 and current.endswith(added), "B5m-c2b3b2b pickup lease delta drift"
            current = current[:-len(added)]
            assert git_blob(current) == "48a213e348edfb2ba4ced12c1bca8eda7ee43b52", "B5m-c2b3b2a resource blob drift"
        if filename == "esp_native_gameplay_session.c":
            from subtype10_world_session_history import restore_pre_subtype10_world_session
            current = restore_pre_subtype10_world_session(current)
        if filename == "esp_native_gameplay_action_engine.c":
            from game_barrel_radius_history import restore_pre_barrel_radius
            current = restore_pre_barrel_radius(current)
        if filename == "esp_native_gameplay_action_engine.c":
            # P9g/h: reverse EXACT audio-only deltas before older inverses.
            # The frozen pre-F27 hashes and all ten source checks stay intact.
            for new, old in (
                ("            /* Desktop Combat_playerSeq: axe vs non-enemy = 5044,\n             * priority 5. Publish once, after successful world presentation\n             * and commit, before the idle pose or monster turn. */\n            (void)EspNativeAudioIntent_publish(5044U,0U,5U);\n            EspEntranceMusic_pumpGameplay();\n".encode("ascii"), b""),
                (b"sound=5044-publish turnAdvance=deferred rollback=closed",
                 b"sound=5044-deferred turnAdvance=deferred rollback=closed"),
                ("        /* Desktop SELECT without a usable target: 5065, not a weapon swing.\n         * Only after the feedback has been presented successfully. */\n        if (pending.feedback == ACTION_FEEDBACK_NOTHING) {\n            (void)EspNativeAudioIntent_publish(5065U,0U,2U);\n            EspEntranceMusic_pumpGameplay();\n        }\n".encode("ascii"), b""),
                ("            /* P9h: the desktop plays the axe even on a committed miss.\n             * Keep trap/barrel attack-frame audio exclusive. Other weapons\n             * retain their existing ordinary-crate policy. */\n            if (barrelExplosionArmed == 0U && crateWeapon != NULL &&\n                crateWeapon->resourceId == 5044U) {\n                (void)EspNativeAudioIntent_publish(5044U, 0U, 5U);\n                EspEntranceMusic_pumpGameplay();\n            }\n            else if (barrelExplosionArmed == 0U && crateWeapon != NULL &&\n                crateWeapon->resourceId != 0U &&\n                crateOutcome != ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_INVALID) {\n                (void)EspNativeAudioIntent_publish((uint16_t)crateWeapon->resourceId,0U,3U);\n                EspEntranceMusic_pumpGameplay();\n            }\n".encode("ascii"),
                 "            /* P8d: original weapon resource, only on committed ordinary\n             * crates. Trap/barrel gun audio was already published at the\n             * visible attack frame. Never duplicate that cue. */\n            if (barrelExplosionArmed == 0U && crateWeapon != NULL &&\n                crateWeapon->resourceId != 0U &&\n                crateOutcome != ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_INVALID) {\n                (void)EspNativeAudioIntent_publish((uint16_t)crateWeapon->resourceId,0U,3U);\n                EspEntranceMusic_pumpGameplay();\n            }\n".encode("ascii")),
            ):
                assert current.count(new) == 1, "P9g/h exact audio delta drift"
                current = current.replace(new, old, 1)
        from end_mission_stats_history import restore_pre_end_mission_stats
        current = restore_pre_end_mission_stats(filename, current)
        if filename == "esp_native_gameplay_action_engine.c":
            # P6c protects physical WAIT_STATS. Undo only the exact additions
            # before comparing the unchanged historical pre-F27 blob.
            for block in (
                "#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n#include \"esp_native_gameplay_transition_handoff.h\"\n#endif\n".encode("ascii"),
                "#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    // The physical stats renderer does not copy its pixels into the logical\n    // world framebuffer. A pass-through present would overwrite its LCD.\n    if (EspNativeGameplayTransitionHandoff_isStatsPresented()) return 1;\n#endif\n\n".encode("ascii"),
                "#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    // Resident input pauses at WAIT_STATS, but the outer coordinator still\n    // visits this action service. Do not expire/repaint source-world feedback.\n    if (EspNativeGameplayTransitionHandoff_isStatsPresented()) return 1;\n#endif\n".encode("ascii"),
            ):
                assert current.count(block) == 1, "P6c stats ownership drift"
                current = current.replace(block, b"", 1)
        if filename == "esp_native_gameplay_player_death.c":
            for new, old in (
                (b'#include "esp_load_save_ui.h"\n', b''),
                (b'printf("[DEATHMENU] SLOT-OPEN slots=%u choice=required\\n",(unsigned)ESP_LOAD_SAVE_SLOTS);',
                 b'printf("[DEATHMENU] SLOT-OPEN slots=10 choice=required\\n");'),
            ):
                assert current.count(new)==1, "20-slot death selector delta drift"
                current=current.replace(new,old,1)
            from uac_sd_history import restore_pre_uac_sd_death
            current = restore_pre_uac_sd_death(current.decode("utf-8")).encode("utf-8")
        if filename == "esp_native_gameplay_weapon.c":
            from cyd_test_runner_history import restore_pre_cyd_test_weapon
            current = restore_pre_cyd_test_weapon(current.decode("utf-8"), res60=False).encode("utf-8")
        from game_ai14_enemy_barrel_history import restore_pre_enemy_barrel
        current = restore_pre_enemy_barrel(filename, current)
        from game_ai14_a2_blast_shake_history import restore_pre_ai14_blast_shake
        current = restore_pre_ai14_blast_shake(filename, current)
        from perf_game_p2a_history import restore_pre_perf_game_p2a
        current = restore_pre_perf_game_p2a(filename, current)
        # Remove ONLY P1 timing additions before historical Git identity.
        if filename == "esp_native_gameplay_frame.c":
            from perf_game_p1_history import restore_pre_perf_game_p1_frame
            current = restore_pre_perf_game_p1_frame(
                current.decode("utf-8")).encode("utf-8")
        elif filename == "esp_native_resident_gameplay.c":
            from perf_game_p1_history import restore_pre_perf_game_p1_resident
            current = restore_pre_perf_game_p1_resident(
                current.decode("utf-8")).encode("utf-8")
        # ARCH-RC24 has no GNU runtime alias; undo only public/physical
        # present spellings for the immutable pre-SDL-F27 source witnesses.
        if filename == "esp_native_gameplay_action_engine.c":
            # Strict inverse: committed monster splash sounds are additive.
            # No relaxation of the 10 immutable historical Git blobs.
            from game_ai14_a2_direct_death_action_history import restore_pre_direct_death_action
            current = restore_pre_direct_death_action(current)
            from game_ai14_a2_ordered_radius_history import restore_pre_ai14_ordered_radius
            current = restore_pre_ai14_ordered_radius(current)
            from game_ai14_a2_terminal_splash_history import restore_pre_ai14_terminal_splash, ACTION
            current = restore_pre_ai14_terminal_splash(current, ACTION)
            from game_ai14_a2_blast_source_history import restore_pre_ai14_blast_source
            current = restore_pre_ai14_blast_source(current)
            from audio_barrel_splash_history import restore_pre_barrel_splash_audio
            current = restore_pre_barrel_splash_audio(filename, current)
        if filename in ("esp_native_gameplay_action_engine.c",
                        "esp_native_gameplay_gib_fx.c"):
            from arch_rc24_history import restore_pre_rc24
            current = restore_pre_rc24(filename, current)
        # Undo RC23 and RC22 native owner renames before frozen Git parity;
        # keep the pre-F27 immutable blob SHAs STRICT and unchanged.
        from arch_rc23_history import restore_pre_rc23
        current = restore_pre_rc23(filename, current)
        from arch_rc22_history import restore_pre_rc22
        current = restore_pre_rc22(filename, current)
        from arch_rc21_history import restore_pre_rc21
        current = restore_pre_rc21(filename, current)
        from arch_rc20_history import restore_pre_rc20
        current = restore_pre_rc20(filename, current)
        from arch_rc14_history import restore_pre_rc14
        current = restore_pre_rc14(filename, current)
        from arch_rc13_history import restore_pre_rc13
        current = restore_pre_rc13(filename, current)
        assert current.startswith(marker), (
            f"{filename}: expected bounded host/geometry-only SDL guard")
        # GAME-PICKUP is a post-F27 presentation optimization. Restore only
        # its exact additive source delta before any older historical inverse.
        if filename == "esp_native_gameplay_player_resources.c":
            # Undo AUDIO-PICKUP #419 BEFORE the older GAME-PICKUP inverse,
            # which rewrites DRPG_LOGD into historical printf spellings.
            # The later inverse must see the exact pre-#419 C bytes.
            from audio_pickup_modal_history import restore_pre_audio_pickup_modal_resources
            current = restore_pre_audio_pickup_modal_resources(current)
            from game_pickup_redraw_history import restore_pre_game_pickup_resources
            current = restore_pre_game_pickup_resources(current)
        elif filename == "esp_native_resident_gameplay.c":
            from audio_door_history import restore_pre_audio_door_resident
            current = restore_pre_audio_door_resident(current)
            from game_pickup_redraw_history import restore_pre_game_pickup_resident
            current = restore_pre_game_pickup_resident(current)

        if filename == "esp_native_gameplay_frame.c":
            # AUDIO-R2d adds a single synchronous SD pump after a successful
            # frame. Reverse ONLY these two additions before checking the
            # immutable pre-F27 Git blob. No weakened hashes or skipped TU.
            audio_import = (b"#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n"
                            b'#include "esp_audio_entrance_music.h"\n'
                            b"#endif\n")
            audio_hook = (
                b"#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n"
                b"    /* AUDIO-R2d cooperative main-task inter-frame refill. Renderer and PAK\n"
                b"     * have completed/released ownership above. Never read SD during raster\n"
                b"     * or the TFT present, and never in the timer ISR. Metrics were frozen\n"
                b"     * above before servicing audio; gameplay state and frame FNV untouched. */\n"
                b"    if (ok && publish) EspEntranceMusic_pumpGameplay();\n"
                b"#endif\n"
            )
            assert current.count(audio_import) == 1
            assert current.count(audio_hook) == 1
            current = current.replace(audio_import, b"", 1)
            current = current.replace(audio_hook, b"", 1)
            current = strip_ra2b_probe(current)
        if filename == "esp_native_gameplay_session.c":
            p8_join = "#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    EspEntranceMusic_stopResidentWorker();\n#endif\n".encode("ascii")
            assert current.count(p8_join) == 1, "P8a worker join boundary drift"
            current = current.replace(p8_join, b"", 1)
            # AUDIO-LOAD-L1 preserves the immutable pre-F27 session body.
            # Reverse ONLY the four new imports and one pre-world audio
            # boundary before comparing the exact historical Git blob.
            l1_import = (
                b'#include "esp_audio_entrance_music.h" /* LOAD-L1: after full loading, before gameplay present */\n'
                b'#include "esp_audio_loading_route.h"\n'
                b'#include "esp_native_audio_intent.h" /* SOUND OFF never scans PAK before first frame */\n'
                b'#include "esp_native_sfx_probe.h" /* drain one-shot PAK metadata before music starts */\n'
            )
            l1_hook = (
                b"                    /* LOAD-L1: the full 3D world and HUD are in the retained\n"
                b"                     * logical framebuffer, but the physical screen is STILL\n"
                b"                     * the final 100% READY loading card. No BSP/flash/cache\n"
                b"                     * access remains. Finish the one-shot SFX PAK scan BEFORE\n"
                b"                     * opening the music SD File; then start selected music\n"
                b"                     * (with bounded clock guard) immediately before presenting\n"
                b"                     * the world. Missing/unknown tracks fail silently. */\n"
                b"                    if (EspAudioLoadingRoute_forMap(view->targetMapId) ==\n"
                b"                            ESP_AUDIO_LOADING_TRACK_M_STALKS &&\n"
                b"                        EspNativeAudioIntent_isSoundEnabled()) {\n"
                b"                        EspNativeSfxProbe_service(true);\n"
                b"                    }\n"
                b"                    (void)EspEntranceMusic_prestartGameplayBeforeFirstFrame(\n"
                b"                        view->targetMapId);\n"
            )
            # Junction-M1 changes only the map-route predicate of the
            # pre-world SFX/music boundary; restore old predicate for
            # immutable SDL-F27 SHA, preserving ARCH-RC11 restorations.
            junction_hook = l1_hook.replace(
                b"EspAudioLoadingRoute_forMap(view->targetMapId) ==",
                b"EspAudioLoadingRoute_forMap(view->targetMapId) !="
            ).replace(
                b"ESP_AUDIO_LOADING_TRACK_M_STALKS &&",
                b"ESP_AUDIO_LOADING_TRACK_DEFERRED &&"
            )
            assert current.count(l1_import)==1, "LOAD-L1 session includes drift"
            assert current.count(junction_hook)==1, "JUNCTION-M1 LOAD-L1 session hook drift"
            current=current.replace(l1_import,b"",1).replace(junction_hook,b"",1)
        # AUDIO-SFX-P1 publishes two *post-commit-only* native PCM intents.
        # Strictly undo exactly their imported header and bounded event hooks
        # before the frozen ten-source pre-F27 Git blob witness. No hashes
        # are rewritten, no legacy semantics are accepted as new baselines.
        if filename == "esp_native_gameplay_action_engine.c":
            # AUDIO-BARREL-VISUAL: reverse just the two newly positioned
            # audio callbacks before verifying the ORIGINAL frozen Git blob.
            # The rollback/no-frame paths remain unmodified.
            gun_visible = (
                b"        /* BARREL-GUN-VISUAL: original Combat_playerSeq sounds the weapon at\n"
                b"         * its firing pose, NOT after all the world/explosion animations.\n"
                b"         * The real attack frame has been presented and PAK is closed. This\n"
                b"         * cue describes that already visible shot even if a later wave\n"
                b"         * needs rollback; a failed/no-present attack never reaches here. */\n"
                b"        if (isBarrel && frame.finalPresented != 0U &&\n"
                b"            crateWeapon != NULL && crateWeapon->resourceId != 0U) {\n"
                b"            (void)EspNativeAudioIntent_publish(\n"
                b"                (uint16_t)crateWeapon->resourceId, 0U, 5U);\n"
                b"            EspEntranceMusic_pumpGameplay();\n"
                b"            printf(\"[BARRELAUDIO] GUN-VISIBLE seq=%u resource=%u priority=5 phase=attack-frame audioPump=immediate\\n\",\n"
                b"                   (unsigned int)pending.sequence,\n"
                b"                   (unsigned int)crateWeapon->resourceId);\n"
                b"        }\n\n"
            )
            blast_visible = (
                b"                    /* BARREL-5061-VISUAL: original Game_gsprite_allocAnim\n"
                b"                     * starts the blast sound when its first actual frame\n"
                b"                     * becomes visible, not after 3 frames and radius work.\n"
                b"                     * Exactly one intent per chain, no speculative sound\n"
                b"                     * if the wave frame was not presented successfully. */\n"
                b"                    if (waveOrdinal == 1U &&\n"
                b"                        barrelExplosionFrame == 0U &&\n"
                b"                        barrelRemoved != 0U && barrelExplosionArmed != 0U &&\n"
                b"                        frame.finalPresented != 0U) {\n"
                b"                        (void)EspNativeAudioIntent_publish(5061U, 0U, 4U);\n"
                b"                        EspEntranceMusic_pumpGameplay();\n"
                b"                        printf(\"[BARRELAUDIO] BLAST-VISIBLE seq=%u resource=5061 priority=4 wave=1 frame=0 audioPump=immediate\\n\",\n"
                b"                               (unsigned int)pending.sequence);\n"
                b"                    }\n"
            )
            music_include=b'#include "esp_audio_entrance_music.h"\n'
            visual_log=(
                b"explosion=%s sound=%u-attack-visible "
                b"barrelExplosionSound=5061-first-wave-visible"
            )
            original_log=(
                b"explosion=%s sound=%u-deferred "
                b"barrelExplosionSound=5061-deferred"
            )
            assert current.count(gun_visible)==1, "BARREL-GUN visual owner drift"
            assert current.count(blast_visible)==1, "BARREL-5061 visual owner drift"
            assert current.count(music_include)==1, "BARREL music pump import drift"
            assert current.count(visual_log)==1, "BARREL audio log drift"
            current=(current.replace(gun_visible,b"",1)
                            .replace(blast_visible,b"",1)
                            .replace(music_include,b"",1)
                            .replace(visual_log,original_log,1))
            # AUDIO-SFX-P2 adds one committed extinguisher hook. Undo only
            # that exact two-line addition before the frozen pre-F27 blob.
            p2_hook = (
                b"            /* P2: only after a committed fire removal, never rollback. */\n"
                b"            (void)EspNativeAudioIntent_publish(5045U,0U,3U);\n"
            )
            assert current.count(p2_hook)==1, "SFX-P2 fire hook drift"
            current = current.replace(p2_hook, b"", 1)
            p1_import = b'#include "esp_native_audio_intent.h"\n'
            p1_hook = (
                b"            /* SFX-P1: publish only a successfully committed pistol/crate\n"
                b"             * hit. No I/O here, and no audio on rollback/invalid outcome. */\n"
                b"            if (crateWeapon != NULL && crateWeapon->resourceId==5046U &&\n"
                b"                crateOutcome != ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_INVALID)\n"
                b"                (void)EspNativeAudioIntent_publish(5046U,0U,3U);\n"
            )
            assert current.count(p1_import) == 1, "SFX-P1 crate import drift"
            assert current.count(p1_hook) == 1, "SFX-P1 crate commit hook drift"
            current = current.replace(p1_import, b"", 1).replace(p1_hook, b"", 1)
        elif filename == "esp_native_gameplay_player_resources.c":
            # Newer AUDIO-PICKUP and GAME-PICKUP inverse already applied above.
            # Continue with the original SFX-P1 inverse, no baseline changes.
            p1_import = b'#include "esp_native_audio_intent.h"\n'
            p1_hook = (
                b"        /* SFX-P1: only after irreversible resource/player/world commit.\n"
                b"         * Original desktop generic pickup cue 5060; no PAK access here. */\n"
                b"        (void)EspNativeAudioIntent_publish(5060U,0U,3U);\n"
            )
            assert current.count(p1_import) == 1, "SFX-P1 pickup import drift"
            assert current.count(p1_hook) == 1, "SFX-P1 pickup commit hook drift"
            current = current.replace(p1_import, b"", 1).replace(p1_hook, b"", 1)
        if filename == "esp_native_resident_gameplay.c":
            from audio_menu_m1_history import restore_pre_menu_audio_resident
            current = restore_pre_menu_audio_resident(current.decode("utf-8")).encode("utf-8")
        if filename == "esp_native_gameplay_gib_fx.c":
            # RC8: reverse only the explicit turn hook/reset after resources.
            added_header = b'#include "esp_native_gameplay_monster_turn.h"\n'
            added_service = (b'    EspNativeGameplayPlayerResources_sessionService(doomRpg);\n'
                             b'    EspNativeGameplayMonsterTurn_afterPlayerResourcesService(doomRpg);\n')
            prior_service = b'    EspNativeGameplayPlayerResources_sessionService(doomRpg);\n'
            added_reset = (b'    EspNativeGameplayMonsterTurn_reset();\n'
                           b'    EspNativeGameplayPlayerResources_sessionReset();\n')
            prior_reset = b'    EspNativeGameplayPlayerResources_sessionReset();\n'
            assert current.count(added_header) == 1 and current.count(added_service) == 1
            assert current.count(added_reset) == 1, "RC8 gibFX drift"
            current = current.replace(added_header, b"", 1)
            current = current.replace(added_service, prior_service, 1)
            current = current.replace(added_reset, prior_reset, 1)

        if filename == "esp_native_gameplay_gib_fx.c":
            # ARCH-RC9: restore only outer wrapper symbols/comment/un-defs
            # before ARCH-RC8's exact historical inverse below has run.
            new_comment = (
                b"/* RC9: explicit native session coordinator. Its service/reset choreography is\n"
                b" * unchanged from the proven outer wrapper, including fatal/early leaf returns. */\n"
            )
            old_comment = (
                b"/* This translation unit now owns the public session wrapper in front of the\n"
                b" * proven player-resource chain. The resource implementation is renamed to the\n"
                b" * private leaves declared by esp_native_gameplay_player_resources.h. */\n"
                b"#undef __wrap_EspNativeGameplaySession_reset\n"
                b"#undef __wrap_EspNativeGameplaySession_service\n\n"
            )
            coordinator_include = b'#include "esp_native_gameplay_session.h" /* RC9 coordinator declarations */\n'
            assert current.count(coordinator_include) == 1, "RC9 coordinator header drift"
            current = current.replace(coordinator_include, b"", 1)
            assert current.count(new_comment) == 1, "RC9 coordinator comment/owner drift"
            assert current.count(b"void EspNativeGameplaySessionCoordinator_service(") == 1
            assert current.count(b"void EspNativeGameplaySessionCoordinator_reset(") == 1
            current = current.replace(new_comment, old_comment, 1)
            current = current.replace(b"void EspNativeGameplaySessionCoordinator_service(",
                                      b"void __wrap_EspNativeGameplaySession_service(", 1)
            current = current.replace(b"void EspNativeGameplaySessionCoordinator_reset(",
                                      b"void __wrap_EspNativeGameplaySession_reset(", 1)
        if filename == "esp_native_gameplay_player_resources.c":
            # The old RC8 private leaves still used preprocessor __wrap
            # source spellings, which RC9 now retires as well.
            before_reset = b"void EspNativeGameplayPlayerResources_sessionReset(void) {"
            before_service = b"void EspNativeGameplayPlayerResources_sessionService(struct DoomRPG_s* doomRpg) {"
            assert current.count(before_reset) == 1 and current.count(before_service) == 1
            current = current.replace(before_reset,
                b"void __wrap_EspNativeGameplaySession_reset(void) {", 1)
            current = current.replace(before_service,
                b"void __wrap_EspNativeGameplaySession_service(struct DoomRPG_s* doomRpg) {", 1)
            # ARCH-RC9: direct raw leaf replaces GNU __real aliases. Undo
            # precisely two callsites and original declarations for F27 SHA.
            assert current.count(b"    EspNativeGameplaySession_service(doomRpg);") == 1
            assert current.count(b"    EspNativeGameplaySession_reset();") == 1
            current = current.replace(b"    EspNativeGameplaySession_service(doomRpg);",
                                      b"    __real_EspNativeGameplaySession_service(doomRpg);", 1)
            current = current.replace(b"    EspNativeGameplaySession_reset();",
                                      b"    __real_EspNativeGameplaySession_reset();", 1)
            anchor = b"    const EspPlayerViewState* preparedAfter);\n"
            prototypes = (b"void __real_EspNativeGameplaySession_service(struct DoomRPG_s* doomRpg);\n"
                          b"void __real_EspNativeGameplaySession_reset(void);\n")
            assert current.count(anchor) == 1, "RC9 resource declarations anchor drift"
            current = current.replace(anchor, anchor + prototypes, 1)
        if filename == "esp_native_resident_gameplay.c":
            from arch_rc11_history import restore_pre_rc11_resident
            from arch_rc10_history import restore_pre_rc10_resident
            current = restore_pre_rc11_resident(current)
            current = restore_pre_rc10_resident(current)
            # ARCH-RC9: the native EXIT route calls the explicit coordinator.
            assert current.count(b"    EspNativeGameplaySessionCoordinator_reset();") == 1
            current = current.replace(b"    EspNativeGameplaySessionCoordinator_reset();",
                                      b"    EspNativeGameplaySession_reset();", 1)
        if filename == "esp_native_gameplay_pickup.c":
            # ARCH-RC9: the historical weapon-only pickup session leaves had
            # no live caller after PlayerResources became canonical. Reconstruct
            # the two exact dormant bodies and the obsolete GNU aliases solely
            # inside this frozen pre-SDL-F27 full-blob oracle.
            old_aliases = "void __real_EspNativeGameplaySession_service(struct DoomRPG_s* doomRpg);\nvoid __real_EspNativeGameplaySession_reset(void);\n\n".encode("utf-8")
            old_leaves = "void __wrap_EspNativeGameplaySession_reset(void) {\n    EspNativeGameplayActionEngine_reset();\n    EspNativeGameplayPickup_reset();\n    __real_EspNativeGameplaySession_reset();\n}\n\nvoid __wrap_EspNativeGameplaySession_service(struct DoomRPG_s* doomRpg) {\n    if (pickup.fatal != 0U) return;\n    __real_EspNativeGameplaySession_service(doomRpg);\n    EspNativeGameplayPickup_logCorpus();\n    EspNativeGameplayInteractionInventory_log();\n    servicePendingMove(doomRpg);\n    if (!EspNativeGameplayActionEngine_service(doomRpg)) {\n        printf(\"[ACTIONENGINE] FAILED reason=service fatal=1\\n\");\n        pickup.fatal = 1U;\n    }\n}\n".encode("utf-8")
            tile_anchor = b"static uint16_t tileForView(const EspPlayerViewState* view) {"
            assert current.count(tile_anchor) == 1, "RC9 pickup tile anchor drift"
            assert current.endswith(b"}\n\n"), "RC9 pickup tail drift"
            assert b"__wrap_EspNativeGameplaySession_" not in current
            current = current.replace(tile_anchor, old_aliases + tile_anchor, 1)
            current += old_leaves
        restored = b"#include <SDL.h>\n" + current[len(marker):]
        assert git_blob(restored) == blob, (
            f"{filename}: original pre-F27 body not preserved exactly")
        assert current.count(b"#include <SDL.h>") == 1, filename
        clean = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "",
                       current.decode("utf-8"))
        clean = clean.replace(GUARD, "")
        assert not re.search(
            r"\b(?:SDL_[A-Za-z0-9_]+|SDLK_[A-Za-z0-9_]+|"
            r"SDL_Texture|SDL_Rect|SDL_RWops|SDLCALL|Uint(?:8|16|32))\b",
            clean), f"{filename}: SDL API retained in body"
        assert '#include "DoomRPG.h"' in clean, filename
    print("SDL-F27 PASS sources: 10 real gameplay C bodies are exact "
          "pre-F27 Git blobs, native SDL.h imports absent")


def header_probe() -> None:
    code = r"""
#include <stdint.h>
#if EXPECT_SDL
#include <SDL.h>
#endif
#include "DoomRPG.h"
#include "Render.h"
#if EXPECT_SDL
#ifndef DOOMRPG_ESP32_SDL_H
#error "host SDL oracle header no longer included"
#endif
#else
#ifdef DOOMRPG_ESP32_SDL_H
#error "native DoomRPG/Render headers imported SDL"
#endif
_Static_assert(sizeof(EspNativeRect) == 4*sizeof(int),
               "native render rectangle ABI drift");
#endif
_Static_assert(sizeof(Random_t) == 132, "RNG ABI changed");
int main(void) {
    Random_t state = {0};
    return state.nextRand != 0;
}
"""
    with tempfile.TemporaryDirectory(prefix="sdl-f27-gameplay-") as temp:
        root = Path(temp)
        src, exe = root / "probe.c", root / "probe"
        src.write_text(code, encoding="utf-8")
        cmd = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
               "-I", str(ROOT / "ESP32/test/oracles"),
                "-I", str(ROOT / "ESP32/include"),
               "-I", str(ROOT / "src")]
        for label, flags in (
            ("native", ["-DDOOMRPG_ESP32=1", "-DEXPECT_SDL=0"]),
            ("desktop", ["-DEXPECT_SDL=1"]),
            ("geometry", ["-DDOOMRPG_ESP32=1",
                          "-DDOOMRPG_ESP32_GEOMETRY_ORACLE=1",
                          "-DEXPECT_SDL=1"]),
        ):
            subprocess.run(cmd + flags + [str(src), "-o", str(exe)],
                           check=True)
            subprocess.run([str(exe)], check=True)
            print(f"SDL-F27 PASS C11 {label}: native DoomRPG/Render ABI")


def compiled_profile(profile: str) -> None:
    db = ROOT / "ESP32/compile_commands.json"
    elf = ROOT / "ESP32/.pio/build" / profile / "firmware.elf"
    assert db.is_file(), f"{profile}: missing compiledb"
    assert elf.is_file(), f"{profile}: missing ELF"
    compiled = {Path(x["file"]).name for x in
                json.loads(db.read_text(encoding="utf-8"))}
    assert all(name in compiled for name in BEFORE), (
        f"{profile}: F27 native gameplay source not compiled")
    assert "esp32_sdl.cpp" not in compiled, profile
    assert "esp32_bmp.cpp" not in compiled, profile
    print(f"SDL-F27 PASS {profile}: 10 gameplay TUs compiled; "
          "old SDL shim and BMP excluded; existing ELF SDL-F3 audit retained")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", choices=(
        "esp32-cyd", "esp32-cyd-bringup", "esp32-cyd-trace"))
    args = parser.parse_args()
    original_body_parity()
    if args.profile:
        compiled_profile(args.profile)
    else:
        header_probe()


if __name__ == "__main__":
    main()
