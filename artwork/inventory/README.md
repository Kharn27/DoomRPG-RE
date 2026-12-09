# INVENTORY HD P1a — approved artwork layout preparation

Base: `99a568280d4d27a62377d366e735809f063dc9fe`. This is an asset-only preparation milestone, not a firmware candidate.

The user supplied the approved opaque 1448×1086 PNG in chat (3,204,305 bytes), SHA-256 `f84e42c2e587dd02e3af42a4c38ac1862f33973752c9b2eb4fc7618653935f96`. The chat-to-GitHub binary transfer is not available in this session. Place that exact file at `artwork/inventory/source.png`; do not substitute a different generated image or claim it is committed.

Run from repository root with Pillow installed:

```sh
python artwork/inventory/compose.py --source artwork/inventory/source.png
```

Outputs: 1280×960 master, 320×240 preview, and half-open pixel layout JSON in `artwork/inventory/generated/`. The original is never overwritten. The unused description strip and top UAC logo are removed; tabs receive full-width dedicated hit targets. Existing item illustrations, counter recesses and four passive access cards are retained. The button artwork is aspect-preserving. Review the visual result before freezing dimensions.

Native contract: five inventory slots (subtypes 25–29, 0–99 each), Notebook always available, four passive key bits in Green/Yellow/Blue/Red order. Weapons remain Arsenal; credits remain Status. Fixed slots, no pagination. USE/READ and disabled/unowned states must be dynamic. Do not silently enable deferred Berserker or Dog Collar actions: current HUB only consumes slots 0–2. Preserve gameplay turn semantics, existing tab/system routes, audio ownership, and save format.

P1b after visual review: split dynamic regions, compare exact hybrid RGB565/INDEX8 raw/LZ4 vs lossy quantization where appropriate; select by measured flash/quality, reuse bounded band decoder, no additional permanent HD framebuffer. Keep logical fallback and no artwork SD access if flash budget permits. Test normal and targeted runner partitions, input mapping, empty/unowned/owned/max quantities, key masks, notebook, BACK, and audio continuity. No physical PASS or merge readiness claimed here.
