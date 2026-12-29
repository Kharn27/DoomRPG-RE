# ESP32 — current status / entry point

Baseline: [main b0b293f](https://github.com/Kharn27/DoomRPG-RE/commit/b0b293fc23e0f6c39609b1923384c04aff91015f), 29 December 2026. This is a concise navigation document, not a claim of exhaustive campaign parity.

## Current delivery

- Native gameplay is running on the classic CYD. [PR #523](https://github.com/Kharn27/DoomRPG-RE/pull/523) (subtype10 AI and revival) is merged, with gameplay acceptance recorded in the PR. Its tested head was cd87e854b365a4a9a6d506c771588dd789b47a79.
- Latest documented common runner qualification: [PR #538](https://github.com/Kharn27/DoomRPG-RE/pull/538), 32 suites / 122 cases, two FULL runs 244/244 PASS on inverted hardware. This is historical scoped evidence, not a fresh run on the current main.
- Notebook SAVE persistence is tracked in [#542](https://github.com/Kharn27/DoomRPG-RE/issues/542); verify current issue state before work. Remaining campaign defects and work are tracked in GitHub Issues; do not infer completion from an old milestone.

## Build and validate

From ESP32/: `pio run -e esp32-cyd` (classic) or `pio run -e esp-cyd-inverted` (inverted). Runner profiles: `esp32-cyd-test-runner` and `esp32-cyd-test-runner-inverted`. Confirm options in platformio.ini. Capture full Serial with `./monitorCyd.sh` after flashing. Use the original native PAK on SD; no runtime ZIP. Runner procedures: [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md), read the Run/Add a suite/Ownership sections first.

## Documentation policy

Read [ARCHITECTURE.md](ARCHITECTURE.md) for permanent contracts, [DOCUMENTATION.md](DOCUMENTATION.md) for technical navigation, and [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md) for testing. The registry currently contains 33 suites; the 32-suite qualification above is historical. Check current issues and source before assigning remaining work.

Historical evidence: [original status](https://github.com/Kharn27/DoomRPG-RE/blob/b0b293fc23e0f6c39609b1923384c04aff91015f/ESP32/PORTING_STATUS.md), [original documentation](https://github.com/Kharn27/DoomRPG-RE/blob/b0b293fc23e0f6c39609b1923384c04aff91015f/ESP32/DOCUMENTATION.md), [historical tree](https://github.com/Kharn27/DoomRPG-RE/tree/b0b293fc23e0f6c39609b1923384c04aff91015f/ESP32).
