#!/usr/bin/env python3
"""TNR: SDL-F18/F27 diagnostic weapon inverse must stay exact and gated."""
from pathlib import Path
from cyd_test_runner_history import restore_pre_cyd_test_weapon
import hashlib

root=Path(__file__).resolve().parents[1]
source=(root/"src/esp_native_gameplay_weapon.c").read_text()
restored=restore_pre_cyd_test_weapon(source)
data=restored.encode("utf-8")
# Exact main production file identity; do not silently update this witness.
assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()== "cf2126a22ef6d88455ee292990b6800fbf2c9185"
assert "EspNativeGameplayWeapon_cydTestRelease" not in restored
for mutant in (source.replace("#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER","#if 1",1),
               source.replace("    free(weaponWorkspace);","    /* retained */",1),
               source.replace("    weaponWorkspace = NULL;","    weaponWorkspace = NULL; /* drift */",1)):
    assert mutant!=source
    try:
        restore_pre_cyd_test_weapon(mutant)
    except AssertionError:
        pass
    else:
        raise AssertionError("diagnostic inverse accepted changed block")
print("CYD runner weapon historical inverse PASS; changed guard and cleanup rejected")
