"""Exact inverse of the live fresh-world presentation route."""
from hashlib import sha256

def restore_pre_world_present_chain(filename, data):
    if filename == "esp_native_gameplay_gib_fx.c":
        marker = b'\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n#include "esp_native_gameplay_present_gate.h"'
        assert data.count(marker) == 1
        i = data.index(marker)
        assert sha256(data[i:]).hexdigest() == "f73fd286f83a6f15653ce9f41429eebe7e4b80f95680700dca4c22448e2e8f2d"
        return data[:i]
    if filename == "esp_native_gameplay_frame.c":
        marker = b'#include "esp_native_gameplay_gib_fx.h"\n'
        new = b'            int candidatePresent = 0;\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n            if (!preview && !blastShake && !painShakePainted &&\n                view->viewX == view->destX && view->viewY == view->destY &&\n                view->viewAngle == view->destAngle)\n                candidatePresent = EspNativeGameplayGibFx_presentFreshWorldCandidate(\n                    DoomRPG_GetUpTimeMS());\n#endif\n            if (candidatePresent < 0) goto done;\n            if (candidatePresent == 0) {\n                if (!preview) EspNativeGameplayActionEngine_markFreshFrame();\n                /* Both settled frames and movement previews replace icon pixels. */\n                EspPickupMini_markFreshFrame();\n                if (!Esp32PlatformVideo_present()) {\n                    printf("[TURNFRAME] DIAG fail=PRESENT\\n");\n                    goto done;\n                }\n            }\n'
        old = b'            if (!preview) EspNativeGameplayActionEngine_markFreshFrame();\n            /* Both settled frames and movement previews replace icon pixels. */\n            EspPickupMini_markFreshFrame();\n            if (!Esp32PlatformVideo_present()) {\n                printf("[TURNFRAME] DIAG fail=PRESENT\\n");\n                goto done;\n            }\n'
        assert data.count(marker) == data.count(new) == 1
        return data.replace(marker, b'', 1).replace(new, old, 1)
    return data
