# ESP32 — current status / entry point

Baseline: [main b0b293f](https://github.com/Kharn27/DoomRPG-RE/commit/b0b293fc23e0f6c39609b1923384c04aff91015f), 29 December 2026. This is a concise navigation document, not a claim of exhaustive campaign parity.

## Current delivery

- Native gameplay is running on the classic CYD. [PR #523](https://github.com/Kharn27/DoomRPG-RE/pull/523) (subtype10 AI and revival) is merged, with gameplay acceptance recorded in the PR. Its tested head was cd87e854b365a4a9a6d506c771588dd789b47a79.
- Latest documented common runner qualification: [PR #538](https://github.com/Kharn27/DoomRPG-RE/pull/538), 32 suites / 122 cases, two FULL runs 244/244 PASS on inverted hardware. This is historical scoped evidence, not a fresh run on the current main.
- Death recovery P3 ([#505](https://github.com/Kharn27/DoomRPG-RE/issues/505), [PR #550](https://github.com/Kharn27/DoomRPG-RE/pull/550)): V15 entry checkpoint/pose and persistent death count, STATUS footer; cross-map JUNCTION preflight and exact RETRY host PASS. P2 CI PASS; P3 firmware and physical qualification pending. Synchronized with main `47f0710` after merged #548/#551.
- Notebook SAVE V14 ([#542](https://github.com/Kharn27/DoomRPG-RE/issues/542), [PR #548](https://github.com/Kharn27/DoomRPG-RE/pull/548)): inverted CYD PASS for two notes / 77 bytes, slot15 SAVE/LOAD and credits audio on tested head `ba0d2c443ce3967154110e563b6d71d535544e81` (31 Dec 2026). See the scoped witness in DOCUMENTATION.md; check GitHub for current merge state. Remaining campaign defects and work are tracked in GitHub Issues; do not infer completion from an old milestone.

## Build and validate

From ESP32/: `pio run -e esp32-cyd` (classic) or `pio run -e esp-cyd-inverted` (inverted). Runner profiles: `esp32-cyd-test-runner` and `esp32-cyd-test-runner-inverted`. Confirm options in platformio.ini. Capture full Serial with `./monitorCyd.sh` after flashing. Use the original native PAK on SD; no runtime ZIP. Runner procedures: [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md), read the Run/Add a suite/Ownership sections first.

## Documentation policy

Read [ARCHITECTURE.md](ARCHITECTURE.md) for permanent contracts, [DOCUMENTATION.md](DOCUMENTATION.md) for technical navigation, and [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md) for testing. The registry currently contains 33 suites / 123 cases (source census); the 32-suite qualification above is historical. Check current issues and source before assigning remaining work.

## Where the technical capital is maintained

[DOCUMENTATION.md](DOCUMENTATION.md) contains active contracts including the current raw PAK partition, SAVE V15, ownership, audio, scripts and renderer. [reference/README.md](reference/README.md) retains the detailed technical records by subsystem in this checkout, with source-file/section labels and links. No Git history excavation is necessary. Do not bulk-load the reference corpus; look up the specific contract or witness. Old qualification statements retain their original scope, not a fresh hardware claim.

This status records scoped prior hardware evidence; consult the PR for subsequent CI and merge status.
