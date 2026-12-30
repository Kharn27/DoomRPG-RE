# LOADING UI — industrial Mars

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Maquette source**

<img src="reference.png" width="500" alt="reference.png">

[reference.png](reference.png) · 2627.2 Ko

**Aperçu concept 160 × 120**

<img src="loading_160_preview.png" width="320" alt="loading_160_preview.png">

[loading_160_preview.png](loading_160_preview.png) · 33.3 Ko

**Aperçu optionnel 320 × 240**

<img src="loading_320_preview.png" width="320" alt="loading_320_preview.png">

[loading_320_preview.png](loading_320_preview.png) · 120.3 Ko

### Masters et éléments générés

| Image | Image | Image |
| :---: | :---: | :---: |
| <img src="bar_full_master.png" width="160" alt="bar_full_master.png"><br>[bar_full_master.png](bar_full_master.png)<br>88.5 Ko · PNG | <img src="frame_empty_master.png" width="160" alt="frame_empty_master.png"><br>[frame_empty_master.png](frame_empty_master.png)<br>2154.8 Ko · PNG | <img src="loading_160_bar_on.png" width="160" alt="loading_160_bar_on.png"><br>[loading_160_bar_on.png](loading_160_bar_on.png)<br>2.6 Ko · PNG |
| <img src="loading_160_frame.png" width="160" alt="loading_160_frame.png"><br>[loading_160_frame.png](loading_160_frame.png)<br>22.8 Ko · PNG | <img src="loading_320_bar_on.png" width="160" alt="loading_320_bar_on.png"><br>[loading_320_bar_on.png](loading_320_bar_on.png)<br>7.1 Ko · PNG | <img src="loading_320_frame.png" width="160" alt="loading_320_frame.png"><br>[loading_320_frame.png](loading_320_frame.png)<br>83.1 Ko · PNG |

### RGB565

| Fichier | Taille | Rôle |
|---|---:|---|
| [loading_320_bar_on.rgb565](optional_320/loading_320_bar_on.rgb565) | 6.7 Ko | Option de référence 320 × 240 |
| [loading_320_frame.rgb565](optional_320/loading_320_frame.rgb565) | 153.6 Ko | Option de référence 320 × 240 |
| [loading_160_bar_on.rgb565](../../sdroot/doomrpg/img/loading_160_bar_on.rgb565) | 2.0 Ko | SD actif 160 × 120 |
| [loading_160_frame.rgb565](../../sdroot/doomrpg/img/loading_160_frame.rgb565) | 38.4 Ko | SD actif 160 × 120 |

---

## Documentation technique et historique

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

`python3 artwork/loading/build_assets.py` (Pillow + NumPy). The original image is retained as `reference.png`. The generator extracts/cleans artwork and writes both resolutions; no generative reinterpretation. Artwork uses the fixed colors from the chosen mockup, not current menu theme colors. Runtime integration P3a visually accepted on CYD (CLASSIC and INFERNO). See [`ESP32/MILESTONE_LOADING_UI_P1_PENDING_CYD.md`](../../ESP32/reference/ui-and-artwork.md#record-6d43e14cc2871279) for exact test scope and limitations.
