#!/usr/bin/env python3
"""Prepare a DAC-domain PCM_U8 candidate against the actual legacy IMA gain."""
import argparse
import array
import collections
import hashlib
import math
from pathlib import Path
import struct
import subprocess
import sys

RATE = 22050
STEPS = (7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767)


def reference_pcm(path):
    """Native decoder arithmetic, including fact trim (not FFmpeg's rounding)."""
    b = path.read_bytes()
    if len(b) < 12 or b[:4] != b'RIFF' or b[8:12] != b'WAVE':
        raise ValueError('not RIFF/WAVE')
    end = struct.unpack_from('<I', b, 4)[0] + 8
    if end > len(b) or end < 12:
        raise ValueError('RIFF bounds')
    chunks = {}
    at = 12
    while at < end:
        if end - at < 8:
            raise ValueError('truncated chunk header')
        tag, n = struct.unpack_from('<4sI', b, at)
        at += 8
        if at + n + (n & 1) > end:
            raise ValueError('chunk bounds')
        if tag in (b'fmt ', b'fact', b'data'):
            if tag in chunks:
                raise ValueError('duplicate chunk')
            chunks[tag] = memoryview(b)[at:at+n]
        at += n + (n & 1)
    fmt, fact, data = (chunks[k] for k in (b'fmt ', b'fact', b'data'))
    if len(fmt) < 20 or len(fact) < 4:
        raise ValueError('missing IMA format/fact fields')
    codec, channels, rate, byte_rate, align, bits, extra, frames = struct.unpack_from('<HHIIHHHH', fmt)
    count = struct.unpack_from('<I', fact)[0]
    if (codec, channels, rate, bits) != (17, 1, RATE, 4) or not byte_rate or extra < 2 or not 8 <= align <= 1024 or frames != 1+2*(align-4) or not len(data) or len(data) % align:
        raise ValueError('unsupported IMA WAV layout')
    blocks = len(data)//align
    if not (blocks-1)*frames < count <= blocks*frames:
        raise ValueError('fact/data mismatch')
    out = array.array('h')
    for pos in range(0, len(data), align):
        predictor, index, reserved = struct.unpack_from('<hBB', data, pos)
        if index > 88 or reserved:
            raise ValueError('invalid IMA block')
        out.append(predictor)
        for packed in data[pos+4:pos+align]:
            for nib in (packed & 15, packed >> 4):
                step = STEPS[index]
                delta = (step >> 3) + ((step >> 2) if nib & 1 else 0) + ((step >> 1) if nib & 2 else 0) + (step if nib & 4 else 0)
                predictor = max(-32768, min(32767, predictor + (-delta if nib & 8 else delta)))
                index = max(0, min(88, index + (-1,-1,-1,-1,2,4,6,8)[nib & 7]))
                out.append(predictor)
    return out[:count], frames, blocks*frames


def master_pcm(path):
    raw = subprocess.check_output(['ffmpeg','-nostdin','-v','error','-i',str(path),'-map','0:a:0','-ac','1','-ar',str(RATE),'-c:a','pcm_s16le','-f','s16le','-'])
    out = array.array('h'); out.frombytes(raw)
    if sys.byteorder != 'little':
        out.byteswap()
    return out


def magnitude(pcm, divisor, gain=1.0):
    m = int(pcm*gain/divisor)
    if m > 96:
        excess = m-96
        m = 96 + excess*16//(excess+16)
    return m


def energy(hist, divisor, gain=1.0):
    return sum(n*magnitude(x, divisor, gain)**2 for x,n in hist.items()) / sum(hist.values())


def wav_bytes(data):
    fmt = struct.pack('<HHIIHH',1,1,RATE,RATE,1,8)
    body = b'WAVEfmt '+struct.pack('<I',len(fmt))+fmt+b'data'+struct.pack('<I',len(data))+data+(b'\0' if len(data)&1 else b'')
    return b'RIFF'+struct.pack('<I',len(body))+body


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--reference', type=Path, help='optional IMA WAV for A/B level matching (unchanged)')
    group = p.add_mutually_exclusive_group(required=True)
    group.add_argument('--master', type=Path, help='original uncompressed recording; authoritative duration')
    group.add_argument('--from-reference', action='store_true', help='codec-path control; no quality improvement claim')
    p.add_argument('--output', type=Path, required=True)
    p.add_argument('--divisor', type=int, choices=(15,33), default=15)
    a = p.parse_args()
    if a.from_reference and not a.reference:
        p.error('--from-reference requires --reference')
    inputs = [x.resolve() for x in (a.reference,a.master) if x is not None]
    if a.output.exists() or a.output.resolve() in inputs:
        p.error('output must be a new distinct file')
    ref, block_frames, capacity = reference_pcm(a.reference) if a.reference else (None,0,0)
    src = ref if a.from_reference else master_pcm(a.master)
    master_frames = len(src) if a.master else None
    reference_frames = len(ref) if ref is not None else None
    ignored_reference_frames = 0
    if not src:
        p.error('empty input')
    if ref is not None and len(src) != len(ref):
        excess = len(ref) - len(src)
        if len(ref) == capacity and 0 < excess < block_frames:
            # Only compare the common musical interval. Never extend the master.
            ignored_reference_frames = excess
            ref = ref[:len(src)]
        else:
            p.error(f'frame mismatch master={len(src)} reference={len(ref)} blockFrames={block_frames} capacity={capacity}; align recordings first')
    hist = collections.Counter(map(abs,src))
    gain = 1.0
    delta = None
    if ref is not None:
        target = energy(collections.Counter(map(abs,ref)), a.divisor)
        if not target or not energy(hist,a.divisor,4.0):
            p.error('silent input/reference; cannot match level')
        if not a.from_reference:
            lo, hi = 0.0, 4.0
            for _ in range(24):
                mid = (lo+hi)/2
                if energy(hist,a.divisor,mid) < target:
                    lo = mid
                else:
                    hi = mid
            gain = min((lo,hi), key=lambda g: abs(energy(hist,a.divisor,g)-target))
        actual = energy(hist,a.divisor,gain)
        delta = 10*math.log10(actual/target) if actual else -math.inf
        if abs(delta) > 0.1:
            p.error(f'cannot match RMS within 0.1 dB: {delta:.3f} dB')
    lut = {x:magnitude(x,a.divisor,gain) for x in hist}
    data = bytes(128+(-lut[-x] if x<0 else lut[x]) for x in src)
    out = wav_bytes(data)
    a.output.parent.mkdir(parents=True,exist_ok=True)
    with a.output.open('xb') as f:
        f.write(out)
    delta_report = 'n/a' if delta is None else f'{delta:+.4f}'
    print(f'frames={len(data)} masterFrames={master_frames} referenceFrames={reference_frames} ignoredReferenceFrames={ignored_reference_frames} rate={RATE} divisor={a.divisor} gain={gain:.8f} deltaRmsDb={delta_report} range={min(data)}..{max(data)} sha256={hashlib.sha256(out).hexdigest()}')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, struct.error, subprocess.CalledProcessError) as exc:
        sys.exit(f'error: {exc}')
