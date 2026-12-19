"""Exact P1e inverses before the P1d and historical SDL-F25 gates."""
PAIRS = {
  "esp_native_gameplay_monster_retaliation.c": [
    [
      "    if (\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        (subtype10Plan!=NULL&&CydTestCrateRng_subtype10InjectFailure(monster->spriteIndex)) ||\n#endif\n        !((dogAbsorbed != 0U || dogDied != 0U)\n          ? EspNativePlayerPainVisual_stageDog(",
      "    if (!((dogAbsorbed != 0U || dogDied != 0U)\n          ? EspNativePlayerPainVisual_stageDog("
    ],
    [
      "#include \"esp_native_subtype10_replay.h\"\n#include \"cyd_test_crate_rng.h\"\n#endif",
      "#include \"esp_native_subtype10_replay.h\"\n#endif"
    ]
  ],
  "esp_native_gameplay_monster_active_sequence.c": [
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n            if(!CydTestCrateRng_subtype10Resume(retaliation->lastAttackerSpriteIndex)){\n                ++activeSeq.deferredTurns;\n                activeSeq.turnInProgress=0U;\n                activeSeq.pauseProbe=0U;\n                EspPerfGameP1_abort();\n                releaseDeferredDoorVisual(doomRpg,\"subtype10-refill-witness\");\n                return;\n            }\n#endif\n            /* The previous retaliation is committed; only that gameplay",
      "            /* The previous retaliation is committed; only that gameplay"
    ]
  ]
}
def restore_pre_subtype10_p1e(name,data):
    for new,old in PAIRS.get(name,[]):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1,(name,"P1e inverse drift")
        data=data.replace(new,old,1)
    return data
