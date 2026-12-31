"""Exact inverse of the native configured projectile admission delta."""
import hashlib
EDITS = {'esp_native_gameplay_monster_turn.c': [('/* Ordinary projectile presentation consumes the existing native profile.\n * No new attack, damage, shot timing, RNG draw, or per-monster storage. */\nuint8_t EspNativeMonsterProjectile204_shots(uint8_t subtype,\n                                            uint8_t alternateAttack) {\n    if (subtype >= sizeof(monsterShots) || alternateAttack > 1U ||\n        subtype == TURN_SUBTYPE_SPECIAL_AI) return 0U;\n    const uint8_t weapon = monsterAttacks[(uint32_t)subtype * 2U + alternateAttack];\n    const uint8_t shots = monsterShots[subtype];\n    return weapon == 15U && shots >= 1U && shots <= 3U ? shots : 0U;\n}\n\n', ''), (' * Do not silently substitute a missing projectile for unsupported weapons. */', ' * Do not silently substitute a missing projectile for 7/16/17 or subtype7. */')], 'esp_native_gameplay_monster_attack_visual.c': [('const char* tag = projectileSubtype == 6U ? "MALWRATHPROJECTILE" :\n                      projectileSubtype == 3U ? "IMPPROJECTILE" : "MONSTERPROJECTILE";', 'const char* tag = projectileSubtype == 6U\n                          ? "MALWRATHPROJECTILE" : "IMPPROJECTILE";'), ('projectile=configured204-if-primed', 'projectile=imp-or-malwrath204-if-primed'), ('    /* Use the ordinary projectile owner for the configured native attack.\n     * Capture the live topology tile, not immutable BSP spawn coordinates.', '    /* Weapon-15 sprite 204 is owned for primary Imp and Malwrath attacks.\n     * Capture the live topology tile, not immutable BSP spawn coordinates.'), ('? (projectileSubtype == 6U ? "malwrath204-3shots-armed" :\n                  projectileSubtype == 3U ? "imp204-armed" : "configured204-armed")', '? (projectileShots == 3U ? "malwrath204-3shots-armed"\n                                        : "imp204-armed")')]}
PARENT = {'esp_native_gameplay_monster_turn.c': 'd5f3b1aaa65f9d7133781f68d78e0a0926e2df4c', 'esp_native_gameplay_monster_attack_visual.c': '13dc9c3b70ce0fdccabe70f8c1749727a12052fb'}

def restore_pre_native_projectile_profile(name, data):
    if name not in EDITS:
        return data
    for new, old in reversed(EDITS[name]):
        new, old = new.encode(), old.encode()
        assert data.count(new) == 1, (name, "projectile profile inverse drift")
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == PARENT[name], name
    return data
