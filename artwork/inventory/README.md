# INVENTORY HD P1a/P1b — artwork and host ROM candidates

Branch agent/esp32-inventory-hd-p1, PR #534. Main base `99a568280d4d27a62377d366e735809f063dc9fe`.

The user-pushed `source.png` is the already recomposed 1280×960 master (2,020,287 B; blob `e24e807c17c07a6e895ef0114fb5e9500423581f`; SHA256 `5b36fe0ba281570cb3bb401f4fb087b056567758b3e7b6f4af197789843b9d47`). It is byte-identical to the chat-generated master, not the original 1448×1086 artwork. Do not crop it a second time. compose.py also accepts the exact historical original if separately supplied.

From repository root, with Pillow:

```sh
python artwork/inventory/compose.py
python artwork/inventory/rom_audit.py
```

Generated (host only): master, 320×240 preview, half-open layout JSON, two candidate ROM headers, RGB565 previews and ROM audit JSON. The audit uses the repository's existing deterministic P4 LZ4 and P6 exact hybrid encoder; an independent host block decoder verifies all 48 five-row bands per candidate. The exact candidate must reconstruct every RGB565 byte; INDEX8 uses a global 256-entry quantized palette and is intentionally lossy relative to RGB565. Candidate CRCs describe the actual reconstructed pixels. The headers are deliberately not included in the firmware yet. No source artwork is overwritten.

Fixed slots: five consumables (subtypes 25–29, 0–99 each), Notebook always available, four passive key bits Green/Yellow/Blue/Red. Weapons remain Arsenal; credits remain Status. No pagination or information strip. USE/READ, quantity, selection and ownership states remain runtime work. Keep existing gameplay transaction: HUB slots 0–2 only; Berserker and Dog Collar remain deferred. Keys must never select or consume a turn.

Next P1c: inspect candidate previews, choose actual budget based on current normal AND runner ELF headroom; design band-local grayscale/quantity/focus overlays (no duplicate full-screen art), dynamic USE/READ and disabled states. Reuse shared bounded decoder and audio pump, logical fallback, no extra permanent HD framebuffer or artwork SD IO if flash permits. Existing tab and notebook routes, save format and gameplay ownership unchanged. Test actual production decoder CRCs, fixed slot/empty/max counts, all key masks, touch edges, BACK, and audio continuity. No physical CYD PASS or merge readiness claimed.
