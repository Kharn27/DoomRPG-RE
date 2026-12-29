# DoomRPG-RE — agent instructions

## Read narrowly

Start with `ESP32/CURRENT_STATUS.md` for ESP32 work. Read the actual target branch and relevant source/tests before changing behavior. Read only relevant sections of `ESP32/ARCHITECTURE.md`, `ESP32/DOCUMENTATION.md` and `ESP32/CYD_TEST_RUNNER.md` when needed. The old PORTING_STATUS and archived MILESTONE files are historical evidence, not mandatory startup context or current specifications. Do not bulk-load them. Current code, configuration and merged PRs take precedence over historical notes. Do not create a milestone Markdown file by default.

## Permanent constraints

- Classic ESP32-2432S028R, 4 MB flash, no PSRAM; native 160x120 RGB565 framebuffer, nearest-neighbor x2. Separate experimental resolution branches.
- Original desktop/J2ME implementation is a behavioral reference, not a permanent ESP32 runtime dependency.
- Keep shapeData and mediaTexels NULL; bounded caches, compact immutable map data, explicit mutable owners; no map-wide texel/shape allocation.
- Native PAK backing store; original ZIP is an offline asset-generation input only.
- Turn-based input/gameplay and presentation ownership must remain separate. Preserve transaction, rollback, save compatibility and RNG semantics.

## Workflow

- Start agent branches from verified main or continue the explicitly assigned branch. Commit and push; never merge main without explicit authorization.
- Add focused regression tests; preserve existing assertions. CI is not hardware acceptance. Record exact tested commit, profile, scope and limitations in the PR; do not invent hardware results.
- Use production profiles for gameplay and memory acceptance; diagnostic runner/bringup/trace results have distinct scope. Preserve user saves during tests.
- Put remaining work in issues, historical evidence in PRs/Git, permanent contracts in focused documentation. Update the concise current status only when the actual state changes.

Historical milestone archive (immutable Git tree): https://github.com/Kharn27/DoomRPG-RE/tree/b0b293fc23e0f6c39609b1923384c04aff91015f/ESP32
