#!/usr/bin/env python3
"""P0: deterministic baseline JPEG and independently decodable scroll bands."""
import argparse
import hashlib
import io
import struct
from pathlib import Path
from PIL import Image, ImageChops, ImageStat

ROOT = Path(__file__).resolve().parents[2]
WIDTH, HEIGHT, BAND = 320, 960, 15
SOURCE = ROOT / "sdroot/doomrpg/img/credits.bmp"
SHA = "dcee6b2046c0745e033ea413ea0bc9df73993b23567d6f8e20dfae1f4f809f8b"

def source_image():
    raw = SOURCE.read_bytes()
    if hashlib.sha256(raw).hexdigest() != SHA:
        raise ValueError("unexpected source BMP; do not silently change the artwork")
    if len(raw) != 614466 or struct.unpack_from("<IiiHHI", raw, 14) != (40, WIDTH, -HEIGHT, 1, 16, 3):
        raise ValueError("unexpected BMP header")
    if struct.unpack_from("<III", raw, 54) != (0xf800, 0x07e0, 0x001f):
        raise ValueError("unexpected RGB565 masks")
    off = struct.unpack_from("<I", raw, 10)[0]
    rgb = bytearray()
    for (p,) in struct.iter_unpack("<H", raw[off:]):
        r, g, b = p >> 11, (p >> 5) & 63, p & 31
        rgb.extend(((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)))
    return Image.frombytes("RGB", (WIDTH, HEIGHT), bytes(rgb))

def encode(image, quality, subsampling):
    buf = io.BytesIO()
    image.save(buf, format="JPEG", quality=quality, subsampling=subsampling,
               progressive=False, optimize=False)
    data = buf.getvalue()
    assert data[:2] == b"\xff\xd8" and data[-2:] == b"\xff\xd9"
    return data

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", type=Path, default=ROOT / "sdroot/doomrpg/img")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    im = source_image()
    for quality in (85, 90, 95):
        for sub in (0, 2):
            data = encode(im, quality, sub)
            dec = Image.open(io.BytesIO(data)).convert("RGB")
            rms = ImageStat.Stat(ImageChops.difference(im, dec)).rms
            print(f"[JPEG] whole Q{quality} sub={sub} bytes={len(data)} RGB_RMS={rms}")
    whole = encode(im, 95, 0)
    (args.out / "credits.jpg").write_bytes(whole)
    bands = [encode(im.crop((0, y, WIDTH, y+BAND)), 95, 0)
             for y in range(0, HEIGHT, BAND)]
    offsets = [8+4*(len(bands)+1)]
    reconstructed = Image.new("RGB", im.size)
    for i, data in enumerate(bands):
        assert 0 < len(data) <= 32768
        dec = Image.open(io.BytesIO(data))
        assert dec.size == (WIDTH, BAND) and not dec.info.get("progressive")
        reconstructed.paste(dec.convert("RGB"), (0, i*BAND))
        offsets.append(offsets[-1]+len(data))
    pack = b"DRJPG001"+struct.pack("<65I", *offsets)+b"".join(bands)
    assert len(pack) == offsets[-1] and len(bands) == 64
    (args.out / "credits.jpb").write_bytes(pack)
    rms = ImageStat.Stat(ImageChops.difference(im, reconstructed)).rms
    print(f"[JPEG] bands Q95 4:4:4 bytes={len(pack)} maxBand={max(map(len,bands))} RGB_RMS={rms}")
    print(f"[JPEG] BMP=614466 whole={len(whole)} bands={len(pack)} packSHA256={hashlib.sha256(pack).hexdigest()}")
    reconstructed.save(args.out / "credits-jpeg-preview.png")

if __name__ == "__main__":
    main()
