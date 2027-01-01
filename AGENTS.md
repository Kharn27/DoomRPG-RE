# DoomRPG-RE — agent instructions

## Read narrowly

Start with `ESP32/PORTING_STATUS.md` for ESP32 work. Read the actual target branch and relevant source/tests before changing behavior. Read only relevant sections of `ESP32/ARCHITECTURE.md`, `ESP32/DOCUMENTATION.md` and `ESP32/CYD_TEST_RUNNER.md` when needed. The [technical handbook](ESP32/DOCUMENTATION.md) holds current contracts; [technical capitalisation](ESP32/reference/README.md) contains the detailed retained records in the checkout, indexed by subject and source filename. Search only the relevant records; never bulk-load them. Historical qualifications are scoped evidence, not current specifications. Current code, configuration and merged PRs take precedence over historical notes. Do not create or reintroduce standalone milestone Markdown files (including on long-lived branches). Record progress, intermediate witnesses and pending work in the existing PR/issue. Add durable technical facts to the relevant existing handbook or in-tree reference section; do not require Git history to recover technical capital. Before opening or updating a PR, verify that it introduces no standalone milestone Markdown files.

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
- Put remaining work in issues, raw development history in PRs/Git, and permanent contracts, binary layouts, constraints, rejected approaches and useful qualification witnesses in focused in-tree documentation. Never delete a unique technical fact just because its milestone is merged. Update the concise current status only when the actual state changes.

Technical record navigation: [ESP32/reference/README.md](ESP32/reference/README.md).
