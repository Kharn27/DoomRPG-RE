#!/usr/bin/env python3
"""Export and verify the 29 final 320x240-layout sprites as BMP V4 BGRA."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import struct
from PIL import Image, ImageChops

ART = Path(__file__).resolve().parents[1]
ROOT = ART.parents[1]
SD = ROOT / 'sdroot/doomrpg/img'


def encode(im):
    w, h = im.size
    pixels = im.transpose(Image.Transpose.FLIP_TOP_BOTTOM).tobytes('raw', 'BGRA')
    file_header = struct.pack('<2sIHHI', b'BM', 122 + len(pixels), 0, 0, 122)
    dib = struct.pack('<IiiHHIIiiII', 108, w, h, 1, 32, 3, len(pixels), 2835, 2835, 0, 0)
    dib += struct.pack('<IIIII', 0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000, 0x73524742)
    dib += bytes(48)
    assert len(dib) == 108
    return file_header + dib + pixels


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--write', action='store_true', help='regenerate final BMP and hashes')
    args = p.parse_args()
    m = json.loads((ART / 'manifest.json').read_text(encoding='utf-8'))
    assets = {a['id']: a for a in m['assets']}
    assert len(assets) == 29 and set(assets) == set(m['draw_order'])
    if args.write:
        SD.mkdir(parents=True, exist_ok=True)
    canvas = Image.new('RGBA', (320, 240))
    sums = []
    total = 0
    for id in m['draw_order']:
        a = assets[id]
        x,y,w,h = (a[k] for k in ('x','y','w','h'))
        assert 0 <= x < x+w <= 320 and 0 <= y < y+h <= 240
        with Image.open(ART / 'png_320x240' / a['file']) as image:
            im = image.convert('RGBA')
        assert im.size == (w,h) and set(im.getchannel('A').getdata()) <= {0,255}
        data = encode(im)
        path = SD / f'end_mission_{id}.bmp'
        if args.write:
            path.write_bytes(data)
        actual = path.read_bytes()
        assert actual == data, path
        assert struct.unpack_from('<I', actual, 14)[0] == 108
        assert struct.unpack_from('<ii', actual, 18) == (w,h)
        assert struct.unpack_from('<H', actual, 28)[0] == 32
        assert struct.unpack_from('<I', actual, 30)[0] == 3
        assert struct.unpack_from('<IIII', actual, 54) == (0x00ff0000,0xff00,0xff,0xff000000)
        with Image.open(io.BytesIO(actual)) as decoded:
            bmp = decoded.convert('RGBA')
        assert bmp.tobytes() == im.tobytes(), id
        canvas.alpha_composite(bmp,(x,y))
        sums.append(f'{hashlib.sha256(actual).hexdigest()}  {path.relative_to(ROOT).as_posix()}')
        total += len(actual)
    assert canvas.getchannel('A').getextrema() == (255,255)
    with Image.open(ART / 'preview_empty_320x240.png') as ref:
        assert canvas.convert('RGB').tobytes() == ref.convert('RGB').tobytes()
    assert {p.name for p in SD.glob('end_mission_*.bmp')} == {f'end_mission_{id}.bmp' for id in assets}
    checksums = '\n'.join(sorted(sums))+'\n'
    if args.write:
        (ART/'SHA256SUMS_BMP.txt').write_text(checksums, encoding='utf-8')
    assert (ART/'SHA256SUMS_BMP.txt').read_text(encoding='utf-8') == checksums
    print(f'PASS: 29 BMP V4, {total} bytes, pixel-identical RGBA and full composition 320x240')

if __name__ == '__main__':
    main()
