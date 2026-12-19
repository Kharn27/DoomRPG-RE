"""Exact P2j inverse; preserve existing full-source history and FIRE-VIS policy."""
PAIRS = {
  "esp_native_sprite_renderer.c": [
    [
      "static uint32_t ambientSampleMs, ambientPresentedMs;\nstatic uint8_t ambientCandidates, ambientFastCandidates, ambientRapidCandidates;\nstatic uint8_t ambientSuspended;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\nstatic EspNativeSubtype10TerminalWitness subtype10Terminal, subtype10TerminalFrame;\nstatic uint32_t subtype10LastSettledSampleMs;\nvoid EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void) {\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    memset(&subtype10TerminalFrame, 0, sizeof(subtype10TerminalFrame));\n}\nint EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite) {\n    EspMapSprite raw;\n    uint8_t visual;\n    uint32_t info;\n    if (subtype10Terminal.active || !subtype10LastSettledSampleMs ||\n        !EspMapRuntime_getMapSprite(sprite, &raw) ||\n        !EspMapSpriteTopology_getVisualState(sprite, &visual) ||\n        (visual & 0x80U)) return 0;\n    info = (raw.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);\n    const uint8_t before = EspNativeAmbientSprite_frame(info, 1U, 10U,\n        sprite, subtype10LastSettledSampleMs);\n    if (before != 0U && before != 3U) return 0;\n    const uint32_t now = (uint32_t)(esp_timer_get_time()/1000LL);\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    if (!EspNativeSubtype10Terminal_arrive(&subtype10Terminal.state,\n        before, (uint8_t)(sprite & 255U), now)) return 0;\n    subtype10Terminal.sprite = sprite;\n    subtype10Terminal.beforePose = before;\n    subtype10Terminal.initialPose = subtype10Terminal.state.pose;\n    subtype10Terminal.sourceMs = subtype10LastSettledSampleMs;\n    subtype10Terminal.startedMs = now;\n    subtype10Terminal.active = 1U;\n    return 1;\n}\nvoid EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && subtype10Terminal.sprite == sprite)\n        subtype10Terminal.committed = 1U;\n}\nvoid EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && !subtype10Terminal.committed &&\n        subtype10Terminal.sprite == sprite)\n        EspNativeSpriteRenderer_cydTestResetSubtype10Terminal();\n}\nint EspNativeSpriteRenderer_cydTestSubtype10Terminal(\n    EspNativeSubtype10TerminalWitness* out) {\n    if (!out || !subtype10Terminal.active || !subtype10Terminal.committed)\n        return 0;\n    *out = subtype10Terminal;\n    return 1;\n}\n#endif\n",
      "static uint32_t ambientSampleMs, ambientPresentedMs;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\nstatic EspNativeSubtype10TerminalWitness subtype10Terminal, subtype10TerminalFrame;\nstatic uint32_t subtype10LastSettledSampleMs;\nvoid EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void) {\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    memset(&subtype10TerminalFrame, 0, sizeof(subtype10TerminalFrame));\n}\nint EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite) {\n    EspMapSprite raw;\n    uint8_t visual;\n    uint32_t info;\n    if (subtype10Terminal.active || !subtype10LastSettledSampleMs ||\n        !EspMapRuntime_getMapSprite(sprite, &raw) ||\n        !EspMapSpriteTopology_getVisualState(sprite, &visual) ||\n        (visual & 0x80U)) return 0;\n    info = (raw.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);\n    const uint8_t before = EspNativeAmbientSprite_frame(info, 1U, 10U,\n        sprite, subtype10LastSettledSampleMs);\n    if (before != 0U && before != 3U) return 0;\n    const uint32_t now = (uint32_t)(esp_timer_get_time()/1000LL);\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    if (!EspNativeSubtype10Terminal_arrive(&subtype10Terminal.state,\n        before, (uint8_t)(sprite & 255U), now)) return 0;\n    subtype10Terminal.sprite = sprite;\n    subtype10Terminal.beforePose = before;\n    subtype10Terminal.initialPose = subtype10Terminal.state.pose;\n    subtype10Terminal.sourceMs = subtype10LastSettledSampleMs;\n    subtype10Terminal.startedMs = now;\n    subtype10Terminal.active = 1U;\n    return 1;\n}\nvoid EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && subtype10Terminal.sprite == sprite)\n        subtype10Terminal.committed = 1U;\n}\nvoid EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && !subtype10Terminal.committed &&\n        subtype10Terminal.sprite == sprite)\n        EspNativeSpriteRenderer_cydTestResetSubtype10Terminal();\n}\nint EspNativeSpriteRenderer_cydTestSubtype10Terminal(\n    EspNativeSubtype10TerminalWitness* out) {\n    if (!out || !subtype10Terminal.active || !subtype10Terminal.committed)\n        return 0;\n    *out = subtype10Terminal;\n    return 1;\n}\n#endif\nstatic uint8_t ambientCandidates, ambientFastCandidates, ambientRapidCandidates;\nstatic uint8_t ambientSuspended;\n"
    ],
    [
      "        animation = subtype10TerminalFrame.state.pose;\n        subtype10TerminalFrame.lastSelected = 1U;\n        subtype10TerminalFrame.lastSelectedMs = ambientSampleMs;\n        subtype10TerminalFrame.lastPose = (uint8_t)animation;\n",
      "        animation = subtype10TerminalFrame.state.pose;\n"
    ],
    [
      "        subtype10TerminalFrame.lastSelected &&\n        subtype10TerminalFrame.lastSelectedMs == ambientSampleMs &&\n        animation == subtype10TerminalFrame.lastPose &&\n        stats->pixelsDrawn > rasterPixelsBefore) {\n        subtype10TerminalFrame.lastRaster = 1U;\n        if (subtype10TerminalFrame.selectedMs == ambientSampleMs)\n            subtype10TerminalFrame.rasterized = 1U;\n    }\n",
      "        subtype10TerminalFrame.selected &&\n        subtype10TerminalFrame.selectedMs == ambientSampleMs &&\n        animation == subtype10TerminalFrame.selectedPose &&\n        stats->pixelsDrawn > rasterPixelsBefore)\n        subtype10TerminalFrame.rasterized = 1U;\n"
    ],
    [
      "    subtype10TerminalFrame = subtype10Terminal;\n    subtype10TerminalFrame.lastSelected = 0U;\n    subtype10TerminalFrame.lastSelectedMs = 0U;\n    subtype10TerminalFrame.lastPose = 0U;\n    subtype10TerminalFrame.lastRaster = 0U;\n",
      "    subtype10TerminalFrame = subtype10Terminal;\n"
    ]
  ],
  "esp_native_sprite_renderer.h": [
    [
      "    uint32_t sourceMs, startedMs, selectedMs, lastSelectedMs;\n",
      "    uint32_t sourceMs, startedMs, selectedMs;\n"
    ],
    [
      "    uint8_t active, committed, selected, rasterized;\n    uint8_t lastSelected, lastPose, lastRaster;\n",
      "    uint8_t active, committed, selected, rasterized;\n"
    ]
  ]
}

def restore_pre_subtype10_p2j(name,data):
    from game_ai14_subtype10_p2l_b_history import restore_pre_subtype10_p2l_b
    data=restore_pre_subtype10_p2l_b(name,data)
    pairs=PAIRS.get(name,[])
    if not pairs or pairs[0][0].encode() not in data: return data
    for new,old in reversed(pairs):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1, (name,"P2j inverse drift")
        data=data.replace(new,old,1)
    return data
