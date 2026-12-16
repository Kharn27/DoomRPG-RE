"""Compile adversarial mutations of the real EventChain; require assertion rejection."""
import resource
import signal
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[2]
source = "ESP32/src/esp_native_gameplay_event_chain.c"
original = (root / source).read_text()
command = ["cc","-std=c11","-Wall","-Wextra","-Werror","-ffunction-sections","-fdata-sections","-IESP32/test/host_include","-IESP32/test/oracles","-IESP32/include","-Isrc","ESP32/test/paid_interaction_host.c","ESP32/src/esp_native_gameplay_event_chain.c","ESP32/src/esp_native_gameplay_player_state.c","ESP32/src/esp_native_gameplay_weapon_control.c","/tmp/doomrpg-script-credit-oracle.c","ESP32/src/esp_map_events.c","ESP32/src/esp_map_event_filter.c","ESP32/src/esp_map_opcode_executor.c","ESP32/src/esp_map_catalog.c","ESP32/src/esp_native_gameplay_gib_fx.c","ESP32/src/esp_native_gameplay_frame.c","ESP32/src/esp_native_gameplay_player_pain_visual.c","ESP32/src/esp_native_gameplay_gib_sheet.c","ESP32/src/esp_native_dynamic_line_render.c","ESP32/src/esp_native_gameplay_present_gate.c","-Wl,--gc-sections","-Wl,--wrap=EspNativeGameplayActionEngine_present","-o","/tmp/doomrpg-paid-interaction-test"]
mutations = [["wrong-credit-direction","next.credits += amount;","next.credits -= amount;"],["reject-legacy-high-bits","else if ((stat.arg1 & 255U) != 2U) {","else if ((stat.arg1 & 255U) != 2U || (stat.arg1 >> 16U) != 0U) {"],["lose-player-rollback","if (transaction.playerCaptured &&\n        !EspNativeGameplayPlayerState_restore(&transaction.playerBefore)) ok = 0;","if (0 && transaction.playerCaptured &&\n        !EspNativeGameplayPlayerState_restore(&transaction.playerBefore)) ok = 0;"]]
mutations += [
    ("skip-healing", "EspNativeGameplayPlayerState_addHealth(amount, &added)",
     "EspNativeGameplayPlayerState_addHealth(0U, &added)"),
    ("lose-map-message", "!stageMessage(text)) goto failed;\n        }\n        else if (command.id == 21U)",
     "0) goto failed;\n        }\n        else if (command.id == 21U)"),
]
mutations += [
    ("armor-debit-wrong-field", "((before - amount) << 16U)", "((before - amount) << 8U)"),
    ("plain-wait-expire-too-early", "age < transaction.continuation.durationMs", "age + 1U < transaction.continuation.durationMs"),
    ("reject-late-debit", "!(count == 3U && dialog == 1U)", "1"),
]
resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
with tempfile.TemporaryDirectory(prefix="gc-script-mutants-") as directory:
    work = Path(directory)
    for name, old, new in mutations:
        assert original.count(old) == 1, name
        mutant = work / (name + ".c")
        mutant.write_text(original.replace(old, new, 1))
        executable = work / name
        argv = [str(mutant) if a == source else str(executable) if a == "/tmp/doomrpg-paid-interaction-test" else a for a in command]
        subprocess.run(argv + ["-IESP32/src"], cwd=root, check=True)
        ran = subprocess.run([str(executable)], cwd=root, capture_output=True, text=True, timeout=30)
        assert ran.returncode == -signal.SIGABRT and "Assertion" in ran.stderr, (name, ran.returncode, ran.stderr[-1000:])
        print("[GC-SCRIPT-MUTANT] REJECTED", name)
print("[GC-SCRIPT-MUTANT] SUMMARY rejected=%d/%d" % (len(mutations), len(mutations)))
