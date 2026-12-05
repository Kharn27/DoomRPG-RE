# LOADING UI — industrial Mars

Artwork extraction from the user-approved mockup. Base checked: `54b9a05d6e71df8826cf6f5669539c637aa2fb37`.

## Runtime assets (160×120 logical CYD)

The `sdroot/doomrpg/img/` folder contains exactly two files:

- `loading_160_frame.rgb565`: 160×120, 38,400 bytes on disk; full logical canvas, title baked, empty text region and unlit bar. Pixels equal to `0xF81F` are transparent (all opaque magenta collisions remapped).
- `loading_160_bar_on.rgb565`: 100×10, 2,000 bytes on disk; fully lit strip. Destination `(30,86)`.

Raw RGB565 little-endian, top-down, tightly packed, no header or row padding. Sizes and SHA-256 are in `manifest.json`. The 320×240 variants in `optional_320/` are artwork/reference options, not production SD files.

## P1–P3a compositor contract (CYD accepted)

Keep the existing `c.bmp` loading background and existing `EspNativeTransitionPresentation_beginLoading` / `presentOverall` semantics. Draw the background, stream the frame row by row to the existing logical framebuffer, skipping key pixels. Render the current variable text inside the exclusive rectangle `(27,38)-(133,77)`, using the game's own font and line layout with bounds checks. No static sample text or fake progress. Paint the bar from the left to the edge of segment `n = floor(clamp(overall,0,100)*21/100)`, using `segment_edges` in the manifest. At 0% there are no lit pixels; at 100% all 21 segments are lit. The existing transition clamps progress monotonically; each new loading begins with the empty base. Read the lit strip once (2,000 B temporary heap), stream the frame with a 320-byte stack row, and retain the dark suffix on the LCD. Progress updates are SD-free even while the PAK owns SD or the BSP overwrites the shared FB. No permanent full-frame allocation. Validate expected length, handle short reads, and fall back to the existing software UI if the art is absent or unreadable. Do not mix the legacy title/bar with the new frame. No change to loading checkpoints, audio, map state or framebuffer ownership.

The previews use the approved concept's corridor background for illustration; the actual game continues using the existing `c.bmp`.

## Rebuild on host

`python3 artwork/loading/build_assets.py` (Pillow + NumPy). The original image is retained as `reference.png`. The generator extracts/cleans artwork and writes both resolutions; no generative reinterpretation. Artwork uses the fixed colors from the chosen mockup, not current menu theme colors. Runtime integration P3a visually accepted on CYD (CLASSIC and INFERNO). See ESP32/MILESTONE_LOADING_UI_P1_PENDING_CYD.md for exact test scope and limitations.
