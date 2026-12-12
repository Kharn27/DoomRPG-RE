"""P3b-b3: exact inverse of bookkeeping-only death-origin additions."""
import hashlib

PAIRS = [
  [
    "#include \"esp_native_gameplay_monster_combat.h\"\n#include \"esp_native_subtype10_death_origin.h\"\n",
    "#include \"esp_native_gameplay_monster_combat.h\"\n"
  ],
  [
    "    uint8_t corpseBits[MONSTER_CORPSE_BITS_BYTES];\n    EspNativeSubtype10DeathOrigins deathOrigins;\n",
    "    uint8_t corpseBits[MONSTER_CORPSE_BITS_BYTES];\n"
  ],
  [
    "/* Same sorted monster roster as MonsterState. Both direct and splash\n * rollback snapshots copy the entire MonsterCombatOwner, including origin.\n * Reset/reconstruction zeroes provenance (checkpoint has no such field). */\n_Static_assert(sizeof(EspNativeSubtype10DeathOrigins) == 25U,\n               \"death origin must fit 100 records in 25 bytes\");\n\nstatic int deathOriginOrdinal(const EspNativeGameplayMonsterRecord* record,\n                              uint16_t* ordinal) {\n    const EspNativeGameplayMonsterView* view =\n        EspNativeGameplayMonsterState_view();\n    if (!record || !ordinal || !view || !view->records ||\n        !combatOwner.view.active || view->count == 0U ||\n        view->count > ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||\n        view->sourceArenaFNV1a != combatOwner.view.sourceArenaFNV1a ||\n        EspNativeGameplayMonsterState_find(record->spriteIndex) != record)\n        return 0;\n    *ordinal = (uint16_t)(record - view->records);\n    return *ordinal < view->count;\n}\n\nstatic void recordDeathOrigin(const EspNativeGameplayMonsterRecord* record,\n                              EspNativeSubtype10DeathOrigin origin) {\n    uint16_t ordinal;\n    if (deathOriginOrdinal(record, &ordinal))\n        (void)EspNativeSubtype10DeathOrigin_write(\n            &combatOwner.deathOrigins, ordinal, origin);\n}\n\nEspNativeSubtype10DeathOrigin EspNativeGameplayMonsterCombat_deathOrigin(\n    uint16_t spriteIndex) {\n    const EspNativeGameplayMonsterRecord* record =\n        EspNativeGameplayMonsterState_find(spriteIndex);\n    uint16_t ordinal;\n    if (!deathOriginOrdinal(record, &ordinal))\n        return ESP_SUBTYPE10_DEATH_INVALID;\n    return EspNativeSubtype10DeathOrigin_classify(\n        &combatOwner.deathOrigins, ordinal, record->alive);\n}\n\nstatic void expirePain(void) {",
    "static void expirePain(void) {"
  ],
  [
    "            target->alive = 0U;\n            recordDeathOrigin(target, deathBlast ? ESP_SUBTYPE10_DEATH_SPECIAL :\n                (gib ? ESP_SUBTYPE10_DEATH_GIB : ESP_SUBTYPE10_DEATH_NORMAL));\n",
    "            target->alive = 0U;\n"
  ],
  [
    "            monster->alive = 0U;\n            recordDeathOrigin(monster, ESP_SUBTYPE10_DEATH_NORMAL);\n",
    "            monster->alive = 0U;\n"
  ]
]

def restore_pre_subtype10_p3b_b3(name, data):
    if name != "esp_native_gameplay_monster_combat.c":
        return data
    for new, old in reversed(PAIRS):
        new, old = new.encode("utf-8"), old.encode("utf-8")
        assert data.count(new) == 1, (name, "P3b-b3 inverse drift")
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "ee0f80ef793662ea45013f7bf07a4155b5215e4d", "P3b-b3 parent blob drift"
    return data
