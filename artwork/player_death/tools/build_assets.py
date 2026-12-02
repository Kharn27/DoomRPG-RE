#!/usr/bin/env python3
"""Deterministic offline game asset compiler. Python 3 + Pillow; no firmware changes."""
from pathlib import Path
import hashlib, struct, json, io, argparse
from PIL import Image, ImageChops, ImageDraw
A=Path(__file__).resolve().parents[1]; ROOT=A.parents[1]; SD=ROOT/'sdroot/doomrpg/img'
W,H,S=320,240,4
# x0,y0,x1,y1 (exclusive), on physical LCD; rectangular disjoint tiles.
TILES=[('header_uac',0,0,85,39),('title_mort_du_joueur',85,0,238,39),('header_mars',238,0,320,39),
('frame_scene_left',0,39,6,93),('scene_helmet_demon',6,39,314,93),('frame_scene_right',314,39,320,93),
('warning_transmission',0,93,320,106),
('frame_panels_left',0,106,9,194),('frame_panels_center',178,106,182,194),('frame_panels_right',312,106,320,194),
('report_header',9,106,178,122),('report_cause',9,122,138,142),('report_location',9,142,138,162),('report_time',9,162,138,194),('report_uac_seal',138,122,178,194),
('stats_header',182,106,312,122),('stats_enemies_icon',182,122,204,136),('stats_enemies_row',204,122,312,136),('stats_secrets_icon',182,136,204,150),('stats_secrets_row',204,136,312,150),('stats_items_icon',182,150,204,164),('stats_items_row',204,150,312,164),('stats_xp_icon',182,164,204,178),('stats_xp_row',204,164,312,178),('stats_bottom',182,178,312,194),
('footer_left',0,194,27,228),('button_restart',27,194,138,228),('button_load',138,194,222,228),('button_menu',222,194,296,228),('footer_right',296,194,320,228),('frame_bottom',0,228,320,240)]
# field rectangle x,y,w,h, alignment, rows, example, color; fixed 5x7 cells advance 6.
FIELDS=[('cause',60,123,75,16,'left',2,['TUE PAR UN','MALWRATH'],'#ff5949'),('location',60,143,75,16,'left',2,['SECTOR 1','LABORATOIRE'],'#f1dfca'),('elapsed',60,165,75,10,'left',1,['03:27:46'],'#f1dfca'),('enemies',263,125,43,9,'right',1,['134'],'#f1dfca'),('secrets',263,138,43,10,'right',1,['4/7'],'#f1dfca'),('items_used',263,152,43,10,'right',1,['28'],'#f1dfca'),('xp_gained',263,166,43,10,'right',1,['+4520'],'#f1dfca')]
# Background reconstruction only inside these bounds, from original clean panel texture.
# Dest and source use identical x. y wraps with mirrored repeating texture if necessary.
PATCHES=[(59,122,136,139,174,184),(59,142,136,159,174,184),(59,164,136,175,175,184),(262,124,307,135,178,184),(262,137,307,149,178,184),(262,151,307,163,178,184),(262,165,307,176,178,184)]
# Keep original DOOM RPG branding; remove illustrative v1.4 (not a verified build version).
# Copy a nearby clean region of the same top-right panel, shifted horizontally.
VERSION=(271,18,283,23)
# 5x7 preview glyphs: same advance as current native crisp font. Preview only.
G={'A':[14,17,17,31,17,17,17],'B':[30,17,17,30,17,17,30],'C':[14,17,16,16,16,17,14],'D':[30,17,17,17,17,17,30],'E':[31,16,16,30,16,16,31],'F':[31,16,16,30,16,16,16],'G':[14,17,16,23,17,17,15],'H':[17,17,17,31,17,17,17],'I':[31,4,4,4,4,4,31],'J':[7,2,2,2,2,18,12],'K':[17,18,20,24,20,18,17],'L':[16,16,16,16,16,16,31],'M':[17,27,21,17,17,17,17],'N':[17,25,21,19,17,17,17],'O':[14,17,17,17,17,17,14],'P':[30,17,17,30,16,16,16],'Q':[14,17,17,17,21,18,13],'R':[30,17,17,30,20,18,17],'S':[15,16,16,14,1,1,30],'T':[31,4,4,4,4,4,4],'U':[17,17,17,17,17,17,14],'V':[17,17,17,17,17,10,4],'W':[17,17,17,21,21,21,10],'X':[17,17,10,4,10,17,17],'Y':[17,17,10,4,4,4,4],'Z':[31,1,2,4,8,16,31],':':[0,4,4,0,4,4,0],'+':[0,4,4,31,4,4,0],'-':[0,0,0,31,0,0,0],'/':[1,1,2,4,8,16,16],'?':[14,17,1,2,4,0,4],' ':[0]*7}
for i,r in enumerate([[14,17,19,21,25,17,14],[4,12,4,4,4,4,14],[14,17,1,2,4,8,31],[30,1,1,14,1,1,30],[2,6,10,18,31,2,2],[31,16,16,30,1,1,30],[14,16,16,30,17,17,14],[31,1,2,4,8,8,8],[14,17,17,14,17,17,14],[14,17,17,15,1,1,14]]): G[str(i)]=r

def bmp(im):
    w,h=im.size; p=im.transpose(Image.Transpose.FLIP_TOP_BOTTOM).tobytes('raw','BGRA')
    return struct.pack('<2sIHHI',b'BM',122+len(p),0,0,122)+struct.pack('<IiiHHIIiiII',108,w,h,1,32,3,len(p),2835,2835,0,0)+struct.pack('<IIIII',0xff0000,0xff00,0xff,0xff000000,0x73524742)+bytes(48)+p

def rgb565(im):
    return b''.join(struct.pack('<H',((r&248)<<8)|((g&252)<<3)|(b>>3)) for r,g,b,a in (im.get_flattened_data() if hasattr(im, "get_flattened_data") else im.getdata()))

def sha(data): return hashlib.sha256(data).hexdigest()
def box4(b): return tuple(n*S for n in b)
def write(p,b): p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(b)
def save(im,p): p.parent.mkdir(parents=True,exist_ok=True);im.save(p,optimize=True)
def patch(master,ref,dest,source):
    x0,y0,x1,y1=box4(dest); sx0,sy0,sx1,sy1=box4(source)
    tile=ref.crop((sx0,sy0,sx1,sy1)); assert tile.width==x1-x0
    fill=Image.new('RGBA',(x1-x0,y1-y0))
    for i,y in enumerate(range(0,fill.height,tile.height)):
        t=tile if i%2==0 else tile.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
        fill.paste(t,(0,y))
    # Feather only the outer 4 master pixels; all sample glyphs are interior.
    mask=Image.new('L',fill.size);mask.putdata([min(255,round(255*min(x+1,y+1,fill.width-x,fill.height-y)/4)) for y in range(fill.height) for x in range(fill.width)])
    master.paste(fill,(x0,y0),mask)

def draw_text(im,fields):
    d=ImageDraw.Draw(im)
    for name,x,y,w,h,align,rows,example,color in fields:
        for i,t in enumerate(example):
            width=len(t)*6-1;assert width<=w and 7+i*8<=h
            tx=x if align=='left' else x+w-width
            ty=y+i*8+(0 if rows==2 else (h-7)//2)
            for k,c in enumerate(t):
                for j,v in enumerate(G[c]):
                    for q in range(5):
                        if v&(16>>q):d.point((tx+k*6+q,ty+j),fill=color)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--verify',action='store_true');args=ap.parse_args()
    source=Image.open(A/'source.png').convert('RGBA');assert source.width*3==source.height*4
    ref=source.resize((W*S,H*S),Image.Resampling.LANCZOS); master=ref.copy()
    for x0,y0,x1,y1,s0,s1 in PATCHES:patch(master,ref,(x0,y0,x1,y1),(x0,s0,x1,s1))
    patch(master,ref,VERSION,(271,8,283,12))
    native=master.resize((W,H),Image.Resampling.LANCZOS)
    # Keep untouched areas pixel-identical to the direct reference at LCD resolution.
    # Filter halo is bounded to 3px; use it in the explicit mutable patch union only.
    base=ref.resize((W,H),Image.Resampling.LANCZOS)
    for b in [p[:4] for p in PATCHES]+[VERSION]:
        x0,y0,x1,y1=b;base.paste(native.crop(b),(x0,y0))
    native=base
    reference_native=ref.resize((W,H),Image.Resampling.LANCZOS)
    diff=ImageChops.difference(native.convert('RGB'),reference_native.convert('RGB'))
    declared=Image.new('L',(W,H)); dd=ImageDraw.Draw(declared)
    for x0,y0,x1,y1 in [p[:4] for p in PATCHES]+[VERSION]:dd.rectangle((x0,y0,x1-1,y1-1),fill=255)
    assert ImageChops.multiply(diff,ImageChops.invert(declared).convert('RGB')).getbbox() is None
    canvas=Image.new('RGBA',(W,H));cover=[0]*(W*H);m=[];sums=[]
    for name,x,y,x1,y1 in TILES:
        w,h=x1-x,y1-y; b=(x,y,x1,y1); im=native.crop(b); big=master.crop(box4(b));raw=bmp(im)
        assert im.getchannel('A').getextrema()==(255,255)
        with Image.open(io.BytesIO(raw)) as dec: assert dec.convert('RGBA').tobytes()==im.tobytes()
        for j in range(y,y1):
            for i in range(x,x1):cover[j*W+i]+=1
        canvas.alpha_composite(im,(x,y)); p=SD/f'player_death_{name}.bmp'
        if args.verify:
            assert p.read_bytes()==raw
            assert Image.open(A/'png_320x240'/f'{name}.png').convert('RGBA').tobytes()==im.tobytes()
            assert (A/'rgb565le'/f'{name}.rgb565').read_bytes()==rgb565(im)
            assert Image.open(A/'png_master_4x'/f'{name}.png').convert('RGBA').tobytes()==big.tobytes()
        else:
            save(im,A/'png_320x240'/f'{name}.png');save(big,A/'png_master_4x'/f'{name}.png');write(p,raw);write(A/'rgb565le'/f'{name}.rgb565',rgb565(im))
        sums.append(f'{sha(raw)}  {p.relative_to(ROOT).as_posix()}')
        m.append(dict(id=name,file=f'{name}.png',x=x,y=y,w=w,h=h,bmp=p.name,opaque=True,rgb565_bytes=w*h*2))
    assert all(c==1 for c in cover); assert canvas.tobytes()==native.tobytes()
    fields=[dict(id=n,x=x,y=y,w=w,h=h,align=al,max_lines=nr,max_chars_per_line=(w+1)//6,color=co,example_only=ex) for n,x,y,w,h,al,nr,ex,co in FIELDS]
    for f in fields: assert 0<=f['x']<f['x']+f['w']<=W and 0<=f['y']<f['y']+f['h']<=H
    manifest=dict(schema=1,screen=dict(w=W,h=H,coordinates='physical LCD',pixel_format='RGB565 LE row-major'),source_sha256=sha((A/'source.png').read_bytes()),draw_order=[t[0] for t in TILES],assets=m,dynamic_fields=fields,hitboxes={'restart':[32,200,103,23],'load':[140,200,80,23],'menu':[224,200,69,23]},hitbox_format='x,y,w,h; half-open',fixed_text_locale='fr',version_caption='DOOM RPG only; sample version removed',texture_reconstruction_rects=[list(p[:4]) for p in PATCHES]+[list(VERSION)],texture_reconstruction_rect_format='x0,y0,x1,y1; half-open',font=dict(glyph_w=5,glyph_h=7,advance=6,line_advance=8),background_rgb565_sha256=sha(rgb565(native)),background_rgb565_bytes=W*H*2)
    header=['#pragma once','#include <stdint.h>','/* Physical LCD coordinates; no firmware integration. */','typedef struct { uint16_t x,y,w,h; } PlayerDeathRect;']
    for a in m:header.append('static const PlayerDeathRect PD_ASSET_'+a['id'].upper()+' = {'+','.join(str(a[k]) for k in ('x','y','w','h'))+'};')
    for f in fields:header.append('static const PlayerDeathRect PD_FIELD_'+f['id'].upper()+' = {'+','.join(str(f[k]) for k in ('x','y','w','h'))+'};')
    for n,r in manifest['hitboxes'].items():header.append('static const PlayerDeathRect PD_HIT_'+n.upper()+' = {'+','.join(map(str,r))+'};')
    files={A/'manifest.json':(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n').encode(),A/'SHA256SUMS_BMP.txt':('\n'.join(sorted(sums))+'\n').encode(),A/'player_death_layout.h':('\n'.join(header)+'\n').encode(),A/'background_320x240.rgb565':rgb565(native)}
    example=native.copy();draw_text(example,FIELDS)
    if args.verify:
        for p,data in files.items():assert p.read_bytes()==data,p
        for p,im in [('preview_empty_320x240.png',native),('preview_empty_master.png',master),('preview_runtime_example.png',example)]:assert Image.open(A/p).convert('RGBA').tobytes()==im.tobytes(),p
        assert {p.name for p in SD.glob('player_death_*.bmp')}=={a['bmp'] for a in m}
    else:
        for p,data in files.items():write(p,data)
        save(native,A/'preview_empty_320x240.png');save(master,A/'preview_empty_master.png');save(example,A/'preview_runtime_example.png')
        save(example.resize((960,720),Image.Resampling.NEAREST),A/'preview_runtime_example_3x.png')
    print(f'PASS {len(m)} BMP V4, {sum((SD/a["bmp"]).stat().st_size for a in m)} bytes; coverage 76800/76800 exactly once; RGB565 {W*H*2} bytes')
if __name__=='__main__':main()
