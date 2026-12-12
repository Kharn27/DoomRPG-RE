"""Exact P2i inverse for historical whole-source proofs; no hash exemptions."""
PAIRS = {
  "esp_native_sprite_renderer.h": [
    [
      "void EspNativeSpriteRenderer_resetAmbient(void);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"esp_native_subtype10_terminal.h\"\ntypedef struct EspNativeSubtype10TerminalWitness_s {\n    EspNativeSubtype10TerminalState state;\n    uint32_t sourceMs, startedMs, selectedMs;\n    uint16_t sprite;\n    uint8_t beforePose, initialPose, selectedPose;\n    uint8_t active, committed, selected, rasterized;\n} EspNativeSubtype10TerminalWitness;\n/* One diagnostic-only settled movement lease, never an entity/save owner. */\nint EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite);\nvoid EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite);\nvoid EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite);\nvoid EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void);\nint EspNativeSpriteRenderer_cydTestSubtype10Terminal(\n    EspNativeSubtype10TerminalWitness* out);\n#endif\n",
      "void EspNativeSpriteRenderer_resetAmbient(void);\n"
    ]
  ],
  "esp_native_sprite_renderer.c": [
    [
      "static uint32_t ambientSampleMs, ambientPresentedMs;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\nstatic EspNativeSubtype10TerminalWitness subtype10Terminal, subtype10TerminalFrame;\nstatic uint32_t subtype10LastSettledSampleMs;\nvoid EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void) {\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    memset(&subtype10TerminalFrame, 0, sizeof(subtype10TerminalFrame));\n}\nint EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite) {\n    EspMapSprite raw;\n    uint8_t visual;\n    uint32_t info;\n    if (subtype10Terminal.active || !subtype10LastSettledSampleMs ||\n        !EspMapRuntime_getMapSprite(sprite, &raw) ||\n        !EspMapSpriteTopology_getVisualState(sprite, &visual) ||\n        (visual & 0x80U)) return 0;\n    info = (raw.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);\n    const uint8_t before = EspNativeAmbientSprite_frame(info, 1U, 10U,\n        sprite, subtype10LastSettledSampleMs);\n    if (before != 0U && before != 3U) return 0;\n    const uint32_t now = (uint32_t)(esp_timer_get_time()/1000LL);\n    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));\n    if (!EspNativeSubtype10Terminal_arrive(&subtype10Terminal.state,\n        before, (uint8_t)(sprite & 255U), now)) return 0;\n    subtype10Terminal.sprite = sprite;\n    subtype10Terminal.beforePose = before;\n    subtype10Terminal.initialPose = subtype10Terminal.state.pose;\n    subtype10Terminal.sourceMs = subtype10LastSettledSampleMs;\n    subtype10Terminal.startedMs = now;\n    subtype10Terminal.active = 1U;\n    return 1;\n}\nvoid EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && subtype10Terminal.sprite == sprite)\n        subtype10Terminal.committed = 1U;\n}\nvoid EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite) {\n    if (subtype10Terminal.active && !subtype10Terminal.committed &&\n        subtype10Terminal.sprite == sprite)\n        EspNativeSpriteRenderer_cydTestResetSubtype10Terminal();\n}\nint EspNativeSpriteRenderer_cydTestSubtype10Terminal(\n    EspNativeSubtype10TerminalWitness* out) {\n    if (!out || !subtype10Terminal.active || !subtype10Terminal.committed)\n        return 0;\n    *out = subtype10Terminal;\n    return 1;\n}\n#endif\n",
      "static uint32_t ambientSampleMs, ambientPresentedMs;\n"
    ],
    [
      "    ambientSampleMs = (uint32_t)(esp_timer_get_time()/1000LL);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    /* A failed frame or visual preview never publishes the sampled timer. */\n    subtype10TerminalFrame = subtype10Terminal;\n#endif\n",
      "    ambientSampleMs = (uint32_t)(esp_timer_get_time()/1000LL);\n"
    ],
    [
      "    if (ok) {\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if (!preview) {\n            subtype10LastSettledSampleMs = ambientSampleMs;\n            subtype10Terminal = subtype10TerminalFrame;\n        }\n#endif\n        ambientSuspended=0U;",
      "    if (ok) {\n        ambientSuspended=0U;"
    ],
    [
      "                                              parent->index,ambientSampleMs);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if (!glow && entityType == 1U && entitySubtype == 10U &&\n        (entityLink & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) &&\n        subtype10TerminalFrame.active &&\n        subtype10TerminalFrame.sprite == parent->index &&\n        (animation == 0U || animation == 3U)) {\n        if (!(parent->info & FIXED_ANIM))\n            (void)EspNativeSubtype10Terminal_sample(\n                &subtype10TerminalFrame.state, ambientSampleMs);\n        animation = subtype10TerminalFrame.state.pose;\n        if (!subtype10TerminalFrame.selected) {\n            subtype10TerminalFrame.selected = 1U;\n            subtype10TerminalFrame.selectedMs = ambientSampleMs;\n            subtype10TerminalFrame.selectedPose = (uint8_t)animation;\n        }\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n        EspPerfMoveVisibility_noteUnsafe();\n#endif\n    }\n#endif\n",
      "                                              parent->index,ambientSampleMs);\n"
    ],
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if (!glow && entityType == 1U && entitySubtype == 10U &&\n        subtype10TerminalFrame.active &&\n        subtype10TerminalFrame.sprite == parent->index &&\n        subtype10TerminalFrame.selected &&\n        subtype10TerminalFrame.selectedMs == ambientSampleMs &&\n        animation == subtype10TerminalFrame.selectedPose &&\n        stats->pixelsDrawn > rasterPixelsBefore)\n        subtype10TerminalFrame.rasterized = 1U;\n#endif\n    if (EspNativeAmbientSprite_rasterCandidate(\n            parent->info, entityType, rasterPixelsBefore,",
      "    if (EspNativeAmbientSprite_rasterCandidate(\n            parent->info, entityType, rasterPixelsBefore,"
    ]
  ],
  "esp_native_gameplay_monster_movement_publish.c": [
    [
      "    memset(projectedBits, 0, sizeof(projectedBits));\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    EspNativeSpriteRenderer_cydTestResetSubtype10Terminal();\n#endif\n}\n\nvoid EspNativeGameplayMonsterMovementPublish_capturePrepared",
      "    memset(projectedBits, 0, sizeof(projectedBits));\n}\n\nvoid EspNativeGameplayMonsterMovementPublish_capturePrepared"
    ],
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(before->spriteIndex);\n#endif\n    setProjected(before->spriteIndex, projectedBefore);\n",
      "    setProjected(before->spriteIndex, projectedBefore);\n"
    ],
    [
      "    setProjected(publishCapture.after.spriteIndex, 1);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    /* Native snap is the settled endpoint of the original one-goal\n     * continuation. Stage its visual state before the transactional render;\n     * every rollback path clears this uncommitted visual lease. */\n    const int subtype10TerminalMove = monster->subtype == 10U &&\n        CydTestCrateRng_subtype10DiagonalArmed(monster->spriteIndex);\n    if (subtype10TerminalMove &&\n        !EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(monster->spriteIndex)) {\n        (void)restorePublishedOwners(&relink, &publishCapture.before,\n                                     &publishCapture.after, projectedBefore);\n        (*EspNativeProcessRng_live()) = replayStart;\n        return 0;\n    }\n#endif\n\n    memset(&frame, 0, sizeof(frame));",
      "    setProjected(publishCapture.after.spriteIndex, 1);\n\n    memset(&frame, 0, sizeof(frame));"
    ],
    [
      "    outResult->committed = 1U;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if (subtype10TerminalMove)\n        EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(monster->spriteIndex);\n#endif\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    /* Seed/re-arm",
      "    outResult->committed = 1U;\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    /* Seed/re-arm"
    ],
    [
      "    if (\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        (subtype10TerminalMove && !frame.finalPresented) ||\n#endif\n        topology == NULL || currentPosition == NULL ||\n        memcmp(currentPosition, &publishCapture.after,",
      "    if (topology == NULL || currentPosition == NULL ||\n        memcmp(currentPosition, &publishCapture.after,"
    ]
  ]
}

def restore_pre_subtype10_p2i(name,data):
    from game_ai14_subtype10_p2j_history import restore_pre_subtype10_p2j
    data=restore_pre_subtype10_p2j(name,data)
    pairs=PAIRS.get(name,[])
    if not pairs: return data
    # Some historical proof pipelines already strip this exact delta upstream.
    if pairs[0][0].encode() not in data: return data
    for new,old in reversed(pairs):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1, (name,"P2i inverse drift")
        data=data.replace(new,old,1)
    return data
