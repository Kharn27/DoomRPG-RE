#!/usr/bin/env python3
"""Offline converter regression (Python + FFmpeg, no copyrighted assets)."""
import math
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import wave

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts' / 'prepare_native_music.py'

def run(*args, ok=True):
    p = subprocess.run([sys.executable,str(SCRIPT),*map(str,args)],capture_output=True,text=True)
    assert (p.returncode == 0) == ok, p.stdout + p.stderr
    return p.stdout

def main():
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp); master=d/'master.wav'; ref=d/'ref.wav'; out=d/'out.wav'
        with wave.open(str(master),'wb') as w:
            w.setparams((1,2,22050,0,'NONE','not compressed'))
            w.writeframes(struct.pack('<4500h',*(int(12000*math.sin(2*math.pi*440*i/22050)) for i in range(4500))))
        subprocess.run(['ffmpeg','-nostdin','-v','error','-i',str(master),'-c:a','adpcm_ima_wav','-block_size','1024','-trellis','4',str(ref)],check=True)
        b=bytearray(ref.read_bytes()); at=12; fact=None
        while at<len(b):
            tag,n=struct.unpack_from('<4sI',b,at)
            if tag==b'fact': fact=at+8
            if tag==b'data': assert n==3072
            at+=8+n+(n&1)
        assert fact is not None
        struct.pack_into('<I',b,fact,6123); ref.write_bytes(b)
        args=['--reference',ref,'--master',master,'--output',out]
        report=run(*args)
        assert 'ignoredReferenceFrames=1623' in report
        with wave.open(str(out),'rb') as w:
            assert (w.getnchannels(),w.getsampwidth(),w.getframerate(),w.getnframes())==(1,1,22050,4500)
            assert len(w.readframes(6123))==4500
        run(*args,ok=False)
        out.unlink()
        report=run('--master',master,'--output',out)
        assert 'deltaRmsDb=n/a' in report and 'gain=1.00000000' in report
        with wave.open(str(out),'rb') as w:
            assert w.getnframes()==4500
        out.unlink()
        run('--from-reference','--output',out,ok=False)
        report=run('--from-reference','--reference',ref,'--output',out)
        assert 'frames=6123' in report and 'ignoredReferenceFrames=0' in report
        out.unlink()
        struct.pack_into('<I',b,fact,6000); ref.write_bytes(b)
        run(*args,ok=False)
        assert not out.exists()
        struct.pack_into('<I',b,fact,6123); ref.write_bytes(b)
        with wave.open(str(master),'wb') as w:
            w.setparams((1,2,22050,0,'NONE','not compressed'))
            w.writeframes(struct.pack('<4000h',*([1200]*4000)))
        run(*args,ok=False)
        assert not out.exists()
    print('native music master duration and optional reference PASS')

if __name__=='__main__':
    main()
