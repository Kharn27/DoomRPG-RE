"""Compile the production pure C compositor and decoder; use actual 29 BMPs.
No PlatformIO or CYD claims. The generated PNG is a synthetic host fixture."""
import argparse
import ctypes as C
import hashlib
import json
from pathlib import Path
import struct
import runpy
import re
import zlib
import subprocess
import tempfile
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
ART=ROOT/"artwork/end_mission"
IMG=ROOT/"sdroot/doomrpg/img"
MAN=json.loads((ART/"manifest.json").read_text())
HASHES={Path(p).stem.removeprefix("end_mission_"):h
        for h,p in (line.split() for line in (ART/"SHA256SUMS_BMP.txt").read_text().splitlines())}
W,H=320,240
class Asset(C.Structure):
    _fields_=[("id",C.c_char_p),("x",C.c_uint16),("y",C.c_uint16),("w",C.c_uint16),("h",C.c_uint16),("sha256",C.c_char_p)]
class Report(C.Structure):
    _fields_=[("labels",C.c_char_p*6),("values",C.c_char_p*6),("continueText",C.c_char_p)]
class Work(C.Structure):
    _fields_=[("pixels",C.c_uint16*(8*W)),("row",C.c_uint8*(W*4))]
class Result(C.Structure):
    _fields_=[("drawnMask",C.c_uint32),("error",C.c_int),("failedAsset",C.c_int),("validated",C.c_uint16),("bands",C.c_uint16)]
OPEN=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_char_p,C.POINTER(C.c_uint32))
READ=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_uint32,C.c_void_p,C.c_size_t)
CLOSE=C.CFUNCTYPE(None,C.c_void_p)
VERIFY=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_char_p,C.c_void_p,C.c_size_t)
PRESENT=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_uint16,C.c_uint16,C.POINTER(C.c_uint16))
SERVICE=C.CFUNCTYPE(None,C.c_void_p)
class Io(C.Structure):
    _fields_=[("context",C.c_void_p),("open",OPEN),("read",READ),("close",CLOSE),("verify",VERIFY),("present",PRESENT),("service",SERVICE)]

def rgb565(r,g,b):return ((r&248)<<8)|((g&252)<<3)|(b>>3)
def report(labels,values,button):
    return Report((C.c_char_p*6)(*[x.encode() for x in labels]),
                  (C.c_char_p*6)(*[x.encode() for x in values]),button.encode())

def run(lib,preview):
    lib.EspEndMission_asset.argtypes=[C.c_uint]
    lib.EspEndMission_asset.restype=C.POINTER(Asset)
    lib.EspEndMission_hitPhysical.argtypes=[C.c_int,C.c_int]
    lib.EspEndMission_hitPhysical.restype=C.c_int
    lib.EspEndMission_preflight.argtypes=[C.POINTER(Io),C.c_void_p,C.c_size_t,C.POINTER(Result)]
    lib.EspEndMission_render.argtypes=[C.POINTER(Io),C.POINTER(Report),C.POINTER(Work),C.POINTER(Result)]
    lib.EspEndMission_renderFlash.argtypes=[C.POINTER(Io),C.POINTER(Report),C.POINTER(C.c_uint16),C.c_size_t,C.POINTER(C.c_uint16),C.c_size_t,C.POINTER(Result)]
    lib.EspEndMission_renderFlash.restype=C.c_int
    lib.EspEndMission_renderSd.argtypes=[C.POINTER(Io),C.POINTER(Report),C.POINTER(C.c_uint32),C.c_size_t,C.POINTER(C.c_uint16),C.c_size_t,C.POINTER(Result)]
    lib.EspEndMission_renderSd.restype=C.c_int
    lib.EspEndMission_preflight.restype=lib.EspEndMission_render.restype=C.c_int
    data={}
    assets={a["id"]:a for a in MAN["assets"]}
    assert len(assets)==len(HASHES)==len(MAN["draw_order"])==29
    assert C.sizeof(Work)==6400
    base=[0]*(W*H)
    for i,name in enumerate(MAN["draw_order"]):
        a=assets[name];v=lib.EspEndMission_asset(i).contents
        assert (v.id.decode(),v.x,v.y,v.w,v.h,v.sha256.decode())==(name,a["x"],a["y"],a["w"],a["h"],HASHES[name])
        raw=(IMG/f"end_mission_{name}.bmp").read_bytes()
        assert hashlib.sha256(raw).hexdigest()==HASHES[name]
        assert len(raw)==122+4*v.w*v.h
        assert raw[:2]==b"BM" and struct.unpack_from("<I",raw,10)[0]==122
        assert struct.unpack_from("<IiiHHI",raw,14)==(108,v.w,v.h,1,32,3)
        assert struct.unpack_from("<IIII",raw,54)==(0xff0000,0xff00,0xff,0xff000000)
        assert 0<=v.x<=W-v.w and 0<=v.y<=H-v.h
        data[name]=raw
        for y in range(v.h):
            for x in range(v.w):
                offset=122+4*((v.h-1-y)*v.w+x)
                b,g,r,alpha=raw[offset:offset+4]
                assert alpha in (0,255)
                if alpha:base[(v.y+y)*W+v.x+x]=rgb565(r,g,b)
    assert not lib.EspEndMission_asset(29)
    empty=list(Image.open(ART/"preview_empty_320x240.png").convert("RGB").getdata())
    assert base==[rgb565(*p) for p in empty],"manifest/BMP composition differs from reference PNG"
    for y in range(-1,H+1):
        for x in range(-1,W+1):
            assert bool(lib.EspEndMission_hitPhysical(x,y))==(69<=x<251 and 202<=y<239)

    class Backend:
        def __init__(self,assets,fail_read=False,fail_present=False):
            self.assets=assets;self.fail_read=fail_read;self.fail_present=fail_present
            self.file=None;self.name=None;self.frame=[];self.errors=[];self.services=0
            self.opens=0
            def check(ok,msg):
                if not ok:self.errors.append(msg)
                return ok
            def op(_,name,size):
                if not check(self.file is None,"overlapping open"):return 0
                self.name=name.decode();self.opens+=1
                self.file=self.assets.get(self.name)
                size[0]=len(self.file) if self.file is not None else 0
                return int(self.file is not None)
            def rd(_,offset,dst,n):
                if not check(self.file is not None and 0<=offset<=len(self.file) and n<=len(self.file)-offset,"out of bounds read"):return 0
                if self.fail_read and len(self.frame)>=8*W and offset>=122:return 0
                C.memmove(dst,self.file[offset:offset+n],n);return 1
            def cl(_):self.file=None;self.name=None
            def ve(_,expected,scratch,cap):
                if not check(self.file is not None and cap>=1280,"verify without open"):return 0
                return int(hashlib.sha256(self.file).hexdigest().encode()==expected)
            def pr(_,y,n,pixels):
                if not check(self.file is None and y*W==len(self.frame) and 1<=n<=8 and y+n<=H,"LCD order/SD ownership"):return 0
                if self.fail_present and y>=8:return 0
                self.frame.extend(pixels[:n*W]);return 1
            def se(_):
                check(self.file is None,"audio service while asset open");self.services+=1
            self.io=Io(None,OPEN(op),READ(rd),CLOSE(cl),VERIFY(ve),PRESENT(pr),SERVICE(se))
        def clean(self):assert self.file is None and not self.errors,self.errors
    work=Work();scratch=(C.c_uint8*5120)();res=Result()
    def pre(b):
        ok=lib.EspEndMission_preflight(C.byref(b.io),scratch,len(scratch),C.byref(res))
        b.clean();assert not b.frame
        return ok
    def draw(b,r):
        ok=lib.EspEndMission_render(C.byref(b.io),C.byref(r),C.byref(work),C.byref(res))
        b.clean();return ok
    b=Backend(data)
    assert pre(b)==1 and res.validated==29 and b.opens==29
    blank=report([""]*6,[""]*6,"")
    assert draw(b,blank)==1 and res.bands==30 and res.drawnMask==(1<<29)-1
    assert b.frame==base,"real decoder/compositor order/alpha mismatch"
    # Compile-time asset generator output must be exact P1 physical pixels.
    generator=runpy.run_path(str(ROOT/"ESP32/scripts/generate_end_mission_background.py"))
    with tempfile.TemporaryDirectory() as d:
        header=Path(d)/"background.h"
        generated=generator["generate"](ROOT,header)
        assert generated==base
        assert [int(v,16) for v in re.findall(r"0x[0-9a-f]{4}",header.read_text())]==base
    flash=(C.c_uint16*(W*H))(*generated)
    strip=(C.c_uint16*(8*W))()
    def flashdraw(b,r,count=W*H,capacity=8*W):
        ok=lib.EspEndMission_renderFlash(C.byref(b.io),C.byref(r),flash,count,strip,capacity,C.byref(res))
        b.clean()
        assert b.opens==0,"flash compositor touched SD"
        return ok
    b=Backend({})
    assert flashdraw(b,blank)==1 and b.frame==base and res.bands==30 and b.services==30
    assert res.drawnMask==(1<<29)-1
    b=Backend({})
    assert flashdraw(b,blank,W*H-1)==0 and not b.frame and res.error==1
    b=Backend({})
    assert flashdraw(b,blank,capacity=8*W-1)==0 and not b.frame and res.error==1
    b=Backend({},fail_present=True)
    assert flashdraw(b,blank)==0 and res.error==6 and res.bands==1
    for name in data:
        missing=dict(data);del missing[name]
        assert pre(Backend(missing))==0 and res.error==2
        bad=dict(data);bad[name]=b"XX"+bad[name][2:]
        assert pre(Backend(bad))==0 and res.error==3
        bad=dict(data);bad[name]=bad[name][:-1]+bytes([bad[name][-1]^1])
        assert pre(Backend(bad))==0 and res.error==4
    b=Backend(data,fail_read=True)
    assert draw(b,blank)==0 and res.error==5 and res.bands==1
    b=Backend(data,fail_present=True)
    assert draw(b,blank)==0 and res.error==6 and res.bands==1
    b=Backend(data)
    assert draw(b,report(["?"]*5+["X"*16],["0"]*6,"CONTINUER"))==0 and res.error==7 and not b.frame
    labels=["TEMPS","ENNEMIS","SECRETS","OBJETS","XP GAGNEE","CREDITS SOLDE"]
    values=["04:32","18/20","2/3","--","+240","85"]
    b=Backend(data);assert draw(b,report(labels,values,"CONTINUER"))==1
    changes=[(i%W,i//W) for i,(p,q) in enumerate(zip(base,b.frame)) if p!=q]
    assert changes
    centers=[f["center_y"] for f in MAN["text_fields"]]
    for x,y in changes:
        assert (88<=x<262 and any(c-6<=y<c+6 for c in centers)) or (117<=x<229 and 212<=y<226),(x,y)
    for center in centers:
        assert any(88<=x<190 and center-6<=y<center+6 for x,y in changes)
        assert any(200<=x<262 and center-6<=y<center+6 for x,y in changes)
    fixture=b.frame
    b=Backend({})
    assert flashdraw(b,report(labels,values,"CONTINUER"))==1 and b.frame==fixture
    # SD candidate: compare all pixels including dynamic text; one file,
    # ordered 5120-byte reads, no active transfer during present/service.
    payload=(IMG/"end_mission_background.rgb565").read_bytes()
    assert payload==struct.pack("<%dH"%(W*H),*base)
    checks=[zlib.crc32(payload[i:i+5120]) for i in range(0,len(payload),5120)]
    with tempfile.TemporaryDirectory() as d:
        assert generator["generate_sd_crc"](ROOT,Path(d)/"sd.h")==checks
    crc=(C.c_uint32*30)(*checks)
    class Stream:
        def __init__(self,source=payload,read_fail=-1,present_fail=-1,expected_name=b"end_mission_background"):
            self.source=source;self.opened=False;self.opens=0;self.closes=0
            self.offset=0;self.frame=[];self.services=0;self.errors=[]
            def op(_,name,size):
                if self.opened or name!=expected_name:self.errors.append("open")
                self.opens+=1
                if self.source is None:return 0
                self.opened=True;size[0]=len(self.source);return 1
            def rd(_,offset,dst,n):
                if not self.opened or offset!=self.offset or n!=5120:
                    self.errors.append("read");return 0
                if offset//5120==read_fail:return 0
                C.memmove(dst,self.source[offset:offset+n],n);self.offset+=n;return 1
            def cl(_):self.opened=False;self.closes+=1
            def pr(_,y,n,pixels):
                if not self.opened or y*W!=len(self.frame) or n!=8 or self.offset!=(y+n)*W*2:
                    self.errors.append("present");return 0
                if y//8==present_fail:return 0
                self.frame.extend(pixels[:n*W]);return 1
            def se(_):self.services+=1
            self.io=Io(None,OPEN(op),READ(rd),CLOSE(cl),VERIFY(),PRESENT(pr),SERVICE(se))
        def draw(self,r,count=30,capacity=8*W):
            ok=lib.EspEndMission_renderSd(C.byref(self.io),C.byref(r),crc,count,strip,capacity,C.byref(res))
            assert not self.opened and not self.errors
            return ok
    bsd=Stream();assert bsd.draw(blank)==1 and bsd.frame==base
    assert (bsd.opens,bsd.closes,bsd.offset,bsd.services,res.bands)==(1,1,153600,30,30)
    bsd=Stream();assert bsd.draw(report(labels,values,"CONTINUER"))==1 and bsd.frame==fixture
    for source,error in [(None,2),(payload[:-1],3),(payload+b"X",3)]:
        bsd=Stream(source);assert bsd.draw(blank)==0 and res.error==error and not bsd.frame and bsd.closes==1
    for band in range(30):
        bad=bytearray(payload);bad[band*5120]^=1
        for bsd,error in [(Stream(bytes(bad)),4),(Stream(read_fail=band),5),(Stream(present_fail=band),6)]:
            assert bsd.draw(blank)==0 and res.error==error and res.bands==band and bsd.closes==1
            assert len(bsd.frame)==band*8*W and bsd.services==band
    for count,capacity in [(29,8*W),(30,8*W-1)]:
        bsd=Stream();assert bsd.draw(blank,count,capacity)==0 and res.error==1 and bsd.opens==0
    bsd=Stream();assert bsd.draw(report(["X"*16]*6,["0"]*6,"CONTINUER"))==0 and res.error==7 and bsd.opens==0
    # Decode the production generated Mission arrays with the shared C++ helper.
    # Compare every output byte to the quantizer and exercise the real C compositor.
    with tempfile.TemporaryDirectory() as d:
        d=Path(d)
        idx,palette,romchecks,expanded=generator["generate_index_rom"](ROOT,d/"mission.h")
        oracle=d/"mission.cpp"
        oracle.write_text(r'''
#include "mission.h"
#include "esp_ui_asset_block.h"
#include <cassert>
#include <cstdio>
int main(){
    uint16_t guard[2562],*band=guard+1;
    for(int order=29;order>=0;--order){
        for(auto& p:guard)p=0xa55a;
        const size_t a=kMissionOffsets[order],b=kMissionOffsets[order+1];
        assert(EspUiAssetBlock::decodeIndices(kMissionPack,sizeof(kMissionPack),a,b,band,2560,2560));
        assert(guard[0]==0xa55a&&guard[2561]==0xa55a);
        for(unsigned i=1280;i<2560;++i)assert(band[i]==0xa55a);
        assert(fwrite(band,1,2560,stdout)==2560);
        assert(EspUiAssetBlock::expand(band,2560,2560,kMissionPalette,256));
        assert(guard[0]==0xa55a&&guard[2561]==0xa55a);
        for(unsigned i=0;i<2560;++i){assert(putchar(band[i]&255)!=EOF);assert(putchar(band[i]>>8)!=EOF);}
        if(b-a<2560)for(size_t cut=a;cut<b;++cut){
            assert(!EspUiAssetBlock::decodeIndices(kMissionPack,sizeof(kMissionPack),a,cut,band,2560,2560));
            assert(guard[0]==0xa55a&&guard[2561]==0xa55a);
        }
    }
}
''')
        exe=d/"mission"
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-O2","-I",str(ROOT/"ESP32/include"),
                        str(oracle),"-o",str(exe)],check=True)
        actual=subprocess.check_output([str(exe)])
        assert actual==b"".join(idx[i*2560:(i+1)*2560]+expanded[i*5120:(i+1)*5120] for i in reversed(range(30)))
    # Existing compositor and CRC guard, on the exact decoded production image.
    original_crc=crc
    crc=(C.c_uint32*30)(*romchecks)
    bsd=Stream(expanded)
    assert bsd.draw(blank)==1 and bsd.frame==list(struct.unpack("<76800H",expanded))
    bsd=Stream(expanded)
    assert bsd.draw(report(labels,values,"CONTINUER"))==1
    quantized=list(struct.unpack("<76800H",expanded))
    # Render the same report on a black sentinel to obtain the exact glyph mask
    # (Mission glyph colors are nonzero), including coincident background colors.
    actual_frame=bsd.frame
    sentinel=bytes(153600)
    crc=(C.c_uint32*30)(*[zlib.crc32(sentinel[i:i+5120]) for i in range(0,len(sentinel),5120)])
    mask=Stream(sentinel)
    assert mask.draw(report(labels,values,"CONTINUER"))==1
    assert actual_frame==[glyph if glyph else p for p,glyph in zip(quantized,mask.frame)]
    crc=(C.c_uint32*30)(*romchecks)
    for band in range(30):
        bad=bytearray(expanded);bad[band*5120]^=1
        bsd=Stream(bytes(bad));assert bsd.draw(blank)==0 and res.error==4 and res.bands==band
    crc=original_crc
    print("ENDMISSION INDEX8 LZ4 PASS: independent blocks, exact quantized bytes, canaries, CRC and dynamic text")
    class DeathReport(C.Structure):
        _fields_=[("lines",C.c_char_p*9),("loadEnabled",C.c_uint8),("retryEnabled",C.c_uint8),("mapId",C.c_uint8),("junctionEnabled",C.c_uint8),("junctionConfirm",C.c_uint8)]
    lib.EspPlayerDeath_renderSd.argtypes=[C.POINTER(Io),C.POINTER(DeathReport),C.POINTER(C.c_uint32),C.c_size_t,C.POINTER(C.c_uint16),C.c_size_t,C.POINTER(Result)]
    lib.EspPlayerDeath_renderSd.restype=C.c_int
    lib.EspPlayerDeath_hitPhysical.argtypes=[C.c_int,C.c_int,C.c_uint8]
    lib.EspPlayerDeath_hitPhysical.restype=C.c_int
    lib.EspPlayerDeath_locationLine.argtypes=[C.c_uint8,C.c_uint]
    lib.EspPlayerDeath_locationLine.restype=C.c_char_p
    lib.EspPlayerDeath_formatCause.argtypes=[C.c_uint,C.c_char_p,C.POINTER(C.c_char),C.POINTER(C.c_char)]
    lib.EspPlayerDeath_formatCause.restype=None
    for cause,name,want in [
        (0,b"Imp",(b"UNKNOWN",b"")),
        (1,b"Imp",(b"BARREL",b"EXPLOSION")),
        (2,b"Malwrath",(b"KILLED BY",b"MALWRATH")),
        (2,b"Hell Knight",(b"KILLED BY",b"HELL KNIGHT")),
        (2,None,(b"KILLED BY",b"MONSTER")),
        (2,b"X"*13,(b"KILLED BY",b"MONSTER")),
        (2,b"bad?name",(b"KILLED BY",b"MONSTER")),
        (255,b"Imp",(b"UNKNOWN",b"")),
    ]:
        first=C.create_string_buffer(13);second=C.create_string_buffer(13)
        lib.EspPlayerDeath_formatCause(cause,name,first,second)
        assert (first.value,second.value)==want
    locations=[("ENTRANCE","")]+[(f"SECTOR {i}","") for i in range(1,8)]+[("JUNCTION",""),("JUNCTION","DESTROYED"),("ITEMS",""),("REACTOR",""),("ENDGAME","")]
    for mid in range(1,14):
        assert tuple(lib.EspPlayerDeath_locationLine(mid,i).decode() for i in range(2))==locations[mid-1]
        rects=[(32,135,3),(140,220,1),(224,293,4)] if mid==1 else [(20,87,3),(91,158,1),(162,229,2),(233,300,4)]
        for y in range(-1,H+1):
            for x in range(-1,W+1):
                want=next((act for l,r,act in rects if l<=x<r),0) if 200<=y<223 else 0
                assert lib.EspPlayerDeath_hitPhysical(x,y,mid)==want
    for mid in (0,14,255):
        assert lib.EspPlayerDeath_locationLine(mid,0) is None
        assert lib.EspPlayerDeath_hitPhysical(50,210,mid)==0
    dp=(IMG/"player_death_background.rgb565").read_bytes()
    dc=(C.c_uint32*30)(*[zlib.crc32(dp[i:i+5120]) for i in range(0,len(dp),5120)])
    four=(IMG/"player_death_four_actions.rgb565").read_bytes()
    fc=(C.c_uint32*30)(*[zlib.crc32(four[i:i+5120]) for i in range(0,len(four),5120)])
    fb=list(struct.unpack("<%dH"%(W*H),four))
    assert len(four)==len(dp)==153600
    def deathdraw(lines,source=None,load=1,retry=1,mid=1,junction=0,confirm=0):
        if source is None:source=dp if mid==1 else four
        b=Stream(source,expected_name=b"player_death_background" if mid==1 else b"player_death_four_actions")
        dr=DeathReport((C.c_char_p*9)(*[x.encode() for x in lines]),load,retry,mid,junction,confirm)
        ok=lib.EspPlayerDeath_renderSd(C.byref(b.io),C.byref(dr),dc if mid==1 else fc,30,strip,8*W,C.byref(res))
        assert not b.opened and not b.errors
        return ok,b
    db=list(struct.unpack("<%dH"%(W*H),dp))
    ok,b=deathdraw([""]*9);assert ok and b.frame==db and res.bands==30 and b.closes==1
    ok,b=deathdraw(["BARREL","EXPLOSION","ENTRANCE","","00:12:34","5","2/6","--","+12"])
    assert ok and b.frame!=db
    fields=[(60,123,75,16),(60,143,75,16),(60,165,75,10),(263,125,43,9),(263,138,43,10),(263,152,43,10),(263,166,43,10)]
    assert all(any(x<=i%W<x+w and y<=i//W<y+h for x,y,w,h in fields)
               for i,(p,q) in enumerate(zip(db,b.frame)) if p!=q)
    ok,b=deathdraw([""]*9,load=0,retry=0);assert ok and b.frame!=db
    assert all(200<=i//W<223 and (32<=i%W<135 or 140<=i%W<220)
               for i,(p,q) in enumerate(zip(db,b.frame)) if p!=q)
    # Four-action variant is exact SD artwork, not a procedural footer.
    # Only the four-action footer differs from the blank Entrance frame.
    for mid in range(2,14):
        ok,b=deathdraw([""]*9,mid=mid,junction=1)
        assert ok and res.bands==30 and b.frame==fb and b.frame!=db
        assert all(194<=i//W<228 and 16<=i%W<304 for i,(p,q) in enumerate(zip(db,b.frame)) if p!=q)
        nominal=b.frame[:]
        ok,b=deathdraw([""]*9,mid=mid,junction=0)
        assert ok and b.frame!=nominal
        assert all(200<=i//W<223 and 162<=i%W<229 for i,(p,q) in enumerate(zip(nominal,b.frame)) if p!=q)
        if mid>=10:
            ok,b=deathdraw([""]*9,mid=mid,junction=1,confirm=1)
            assert ok and b.frame!=nominal
            assert all(200<=i//W<223 and 162<=i%W<229 for i,(p,q) in enumerate(zip(nominal,b.frame)) if p!=q)
    for mid,junction,confirm in [(0,0,0),(14,0,0),(1,1,0),(2,1,1),(10,0,1)]:
        ok,b=deathdraw([""]*9,mid=mid,junction=junction,confirm=confirm)
        assert not ok and res.error==7 and b.opens==0
    bad=bytearray(dp);bad[5120]^=1
    ok,b=deathdraw([""]*9,bytes(bad));assert not ok and res.error==4 and res.bands==1 and b.closes==1
    bad4=bytearray(four);bad4[25*5120]^=1
    ok,b=deathdraw([""]*9,bytes(bad4),mid=2,junction=1)
    assert not ok and res.error==4 and res.bands==25 and b.closes==1
    ok,b=deathdraw([""]*9,dp,mid=2,junction=1)
    assert not ok and res.error==4 and res.bands==24 and b.closes==1
    ok,b=deathdraw(["X"*13]+[""]*8);assert not ok and res.error==7 and b.opens==0
    print("DEATHUI PASS: exact blank pixels, bounded report, disabled states, exhaustive physical hitboxes, corruption/invalid text")
    print("ENDMISSION SD PASS: exact pixels/text, one open, 30 reads, per-band corruption/read/LCD faults, close on all paths")
    print("ENDMISSION P2 PASS: generated flash image exact, dynamic text parity, 30 bounded bands, zero SD opens, invalid size and LCD faults rejected")
    rgb=bytes(c for p in fixture for c in (((p>>11)&31)*255//31,((p>>5)&63)*255//63,(p&31)*255//31))
    Image.frombytes("RGB",(W,H),rgb).save(preview)
    # Worst saved duration and uint32 balance; no label/value collision.
    b=Backend(data)
    assert draw(b,report(["TEMPS REPRISE","ENNEMIS","SECRETS","OBJETS","XP REPRISE","CREDITS SOLDE"],
                         ["1193:02:47","65535/65535","65535/65535","--","+4294967295","4294967295"],"CONTINUER"))==1
    # A physical stats frame must not be overwritten by the old logical world.
    action=(ROOT/"ESP32/src/esp_native_gameplay_action_engine.c").read_text()
    guard="if (EspNativeGameplayTransitionHandoff_isStatsPresented()) return 1;"
    present=action[action.index("int EspNativeGameplayActionEngine_presentBase(void)"): ]
    service=action[action.index("int EspNativeGameplayActionEngine_service(struct DoomRPG_s* doomRpgBase)"): ]
    assert present.index(guard)<present.index("if (!EspNativeResidentGameplay_ownsWorldPresent())")
    assert service.index(guard)<service.index("if (!serviceFeedbackExpiry())")
    # Death LOAD must forward physical touches to the same selector as MAIN;
    # legacy logical hitboxes are permitted only on non-ESP32 host builds.
    death=(ROOT/"ESP32/src/esp_native_gameplay_player_death.c").read_text()
    route=death[death.index("if (EspNativeGameplaySave_mainSelectorActive())"): ]
    assert route.startswith("if (EspNativeGameplaySave_mainSelectorActive()) {\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n        // The shared selector owns its actual physical art/fallback hitboxes.\n        const int result = EspNativeGameplaySave_mainSelectorTapPhysical(physicalX, physicalY);\n        printf(\"[DEATHMENU] SLOT-TOUCH x=%d y=%d result=%d\\n\",physicalX,physicalY,result);\n#else\n        const int result = EspNativeGameplaySave_mainSelectorTap(logicalX, logicalY);\n#endif\n")
    assert route.index("mainSelectorTapPhysical(physicalX, physicalY)")<route.index("if (result == -1)")
    print("ENDMISSION PASS: 29 SHA/header/geometry, exact RGB565 composition, 87 asset faults, strip read/LCD faults, text bounds, 6400 B scratch, exhaustive touch; host fixture",preview)

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("--preview",type=Path,default=Path("/tmp/end-mission-p1.png"));args=p.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        so=Path(temp)/"endmission.so"
        subprocess.run(["cc","-O2","-std=c11","-Wall","-Wextra","-Werror","-fPIC","-shared","-I",str(ROOT/"ESP32/include"),
                        str(ROOT/"ESP32/src/esp_end_mission.c"),str(ROOT/"ESP32/src/esp_uac_bmp32.c"),"-o",str(so)],check=True)
        run(C.CDLL(str(so)),args.preview)
