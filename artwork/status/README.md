# STATUS HD P2b artwork

[← Catalogue graphique général](../README.md)

## Galerie visuelle

**Corps P2c recomposé selon le générateur réel (320 × 150)**

<img src="previews/body_p2c.png" width="320" alt="body_p2c.png">

[body_p2c.png](previews/body_p2c.png)

**Quatre cartes d'accès (34 × 20 chacune, palettes indépendantes)**

<img src="previews/keys.png" width="272" alt="keys.png">

[keys.png](previews/keys.png)

**Corps P2b du pack immuable (historique, six cartes)**

<img src="previews/body_p2b.png" width="320" alt="body_p2b.png">

[body_p2b.png](previews/body_p2b.png)

Les 34 blocs du [pack JSON](pack.json) ont été décodés et leurs CRC RGB565 vérifiés. P2c reproduit les déplacements et extensions de cartes de `rom_audit.py` ; les textes dynamiques, le shell commun et les indicateurs du joueur ne sont pas inclus. Le master original n'est pas présent dans le dépôt.

---

## Documentation technique et historique

Original user upload: 1448 x 1086 RGBA, SHA256 e04e0aa16a18699977bab6d3a739f9d81e6716767b0ac95a273b1b9ed1b03405.
Frozen quantized `pack.json` is the approved candidate's actual recomposed asset, not the original master. Body 320x150 at y40..189; four 34x20 keys at x171+34*i,y211..230. All 34 blocks are packed high nibble first, raw or LZ4, with per-block expanded RGB565 LE CRC. Five palettes (16 entries each). No duplicate shell. Native draw preserves the common tabs and BACK and replaces the unused right button content with passive access cards. Palette tradeoff: dark surface texture flattened and body quantized to 16 colors to fit both full-fidelity normal/runner profiles; key colors use independent palettes. CI compiles identical assets for both profiles. No hardware PASS yet.

P2c: build-time recomposition from the same immutable P2b pack; no new source asset. Four stat cards are rearranged into a 2x2 grid. HP/armor max remain in the ratios above. Header, credits and key block CRCs remain exact. The new generated pack must not exceed the P2b 16129 B total; build logs print actual size. No source artwork regeneration or SD update.
