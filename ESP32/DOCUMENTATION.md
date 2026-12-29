# ESP32 technical documentation

This is the technical navigation reference, not a chronological development journal. Current source and configuration define the implementation; original desktop code defines reference behavior. For current delivery see [PORTING_STATUS.md](PORTING_STATUS.md).

## Permanent references

- [ARCHITECTURE.md](ARCHITECTURE.md): map runtime, mutable owners, gameplay, scripts, rendering, startup and diagnostics contracts.
- [README.md](README.md): board, asset pack generation, flashing and serial capture.
- [CYD_TEST_RUNNER.md](CYD_TEST_RUNNER.md): registry, adapters, ownership, report and hardware acceptance.
- [platformio.ini](platformio.ini): actual build profiles and flags.
- [include/](include/) and [src/](src/): native API contracts and implementation.
- [test/](test/), [scripts/](scripts/) and [tools/](tools/): executable checks and asset generation.

## Invariants

Classic CYD: 4 MB flash, no PSRAM, 160x120 RGB565 logical framebuffer. Native PAK is runtime backing storage; ZIP is offline only. Keep shapeData and mediaTexels NULL. Prefer bounded storage and explicit ownership. Preserve immutable map data, transaction rollback, RNG order, save compatibility and turn/presentation separation. Do not equate diagnostic runner acceptance with full campaign or optical/audio parity. See architecture and agent rules for details.

## Historical technical reference

The full original technical documentation is preserved at [immutable baseline](https://github.com/Kharn27/DoomRPG-RE/blob/b0b293fc23e0f6c39609b1923384c04aff91015f/ESP32/DOCUMENTATION.md). It contains exact historical binary layouts, fingerprints, API changes, measurements, rejected approaches and qualification scopes. Consult the relevant section when modifying that subsystem; do not load the entire document by default. Some historical contracts may have been superseded. No claim is made that every unique historical technical detail has been migrated into this index.
