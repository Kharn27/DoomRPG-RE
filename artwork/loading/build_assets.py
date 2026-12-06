#!/usr/bin/env python3
"""Extract LOADING UI from approved concept; requires Pillow and NumPy."""
from pathlib import Path
import sys, json, hashlib
from PIL import Image, ImageDraw
import numpy as np

root=Path(__file__).resolve().parents[2]
art=root/'artwork/loading'; sd=root/'sdroot/doomrpg/img'
art.mkdir(parents=True,exist_ok=True);sd.mkdir(parents=True,exist_ok=True)
src=Image.open(sys.argv[1] if len(sys.argv)>1 else art/'reference.png').convert('RGB').resize((1408,1056),Image.Resampling.LANCZOS)
# The screen outline is traced on the approved concept, not redrawn.
outline=[(132,258),(184,206),(215,206),(244,165),(280,130),(343,130),(382,90),(513,90),(532,107),(593,107),(633,69),(775,69),(817,107),(880,107),(899,90),(1028,90),(1068,130),(1128,130),(1168,170),(1168,205),(1214,205),(1270,258),(1270,344),(1264,355),(1264,594),(1270,611),(1270,825),(1245,855),(1196,908),(995,908),(979,921),(870,921),(847,941),(558,941),(534,921),(426,921),(410,908),(206,908),(132,832),(132,611),(143,592),(143,354),(132,342)]
mask=Image.new('L',src.size);ImageDraw.Draw(mask).polygon(outline,fill=255)
frame=src.copy()
# Clean the sample status by borrowing adjacent unlettered screen texture.
# Feather only the seam, preserving the original printed border.
box=(225,336,835,386); patch=src.crop((225,404,835,454)); blend=Image.new('L',patch.size,255)
a=np.array(blend); yy,xx=np.indices(a.shape);a=np.minimum(255,np.minimum(np.minimum(xx, a.shape[1]-1-xx),np.minimum(yy,a.shape[0]-1-yy))*42).astype('uint8');blend=Image.fromarray(a)
frame.paste(patch,box[:2],blend)
# Actual original segment centers, with original dark cells reused for the lit region.
centers=[298,339,381,423,465,506,548,589,630,672,714,755,796,838,879,920,958,996,1034,1073,1111]
edges=[277]+[(a+b)//2 for a,b in zip(centers,centers[1:])]+[1131]
y0,y1=769,835
strip=src.crop((edges[0],y0,edges[-1],y1)); empty=strip.copy(); full=strip.copy()
for i in range(len(centers)):
    x0,x1=edges[i],edges[i+1]; w=x1-x0
    if i<16:
        j=16+(i%5); cell=src.crop((edges[j],y0,edges[j+1],y1)).resize((w,y1-y0),Image.Resampling.LANCZOS);empty.paste(cell,(x0-edges[0],0))
    else:
        j=11+(i-16); cell=src.crop((edges[j],y0,edges[j+1],y1)).resize((w,y1-y0),Image.Resampling.LANCZOS);full.paste(cell,(x0-edges[0],0))
frame.paste(empty,(edges[0],y0)); frame.putalpha(mask)
# Resize full canvas once. Exact same target geometry for the two states.
frame.save(art/'frame_empty_master.png'); full.save(art/'bar_full_master.png')
# Convert RGB565 LE; magenta reserved exclusively for transparent pixels.
def raw565(im,path,key=False):
    a=np.asarray(im.convert('RGBA'),dtype=np.uint16); v=((a[:,:,0]>>3)<<11)|((a[:,:,1]>>2)<<5)|(a[:,:,2]>>3)
    if key:
        v=np.where(v==0xf81f,0xf81e,v);v=np.where(a[:,:,3]<128,0xf81f,v)
    path.write_bytes(v.astype('<u2').tobytes())

def target(size):
    W,H=size; sx=W/1408;sy=H/1056
    bounds=(round(edges[0]*sx),round(y0*sy),round(edges[-1]*sx),round(y1*sy))
    # Full progress strip rendered in screen-aligned coordinates, using the exact same resampling as frame.
    full_canvas=frame.copy();full_canvas.paste(full,(edges[0],y0))
    em=frame.resize(size,Image.Resampling.LANCZOS); fm=full_canvas.resize(size,Image.Resampling.LANCZOS)
    # Use a slightly padded crop to avoid resampling seam; dynamic strip includes the filtered edge.
    x0,y0t,x1,y1t=bounds; bounds=(x0-1,y0t-1,x1+1,y1t+1)
    bar=fm.crop(bounds); dark=em.crop(bounds)
    # Only output 2 runtime assets per resolution, plus editable PNGs.
    stem=f'loading_{W}'; dest=sd if W==160 else art/'optional_320'; dest.mkdir(parents=True,exist_ok=True); em.save(art/f'{stem}_frame.png');bar.save(art/f'{stem}_bar_on.png')
    raw565(em,dest/f'{stem}_frame.rgb565',True);raw565(bar,dest/f'{stem}_bar_on.rgb565')
    cut=[0]+[round(x*sx)-bounds[0] for x in edges[1:-1]]+[bounds[2]-bounds[0]]
    text=[round(235*sx),round(331*sy),round(1170*sx),round(680*sy)]
    # Show the original concept backdrop only in the preview; runtime keeps c.bmp.
    bg=src.resize(size,Image.Resampling.LANCZOS).convert('RGBA');bg.alpha_composite(em)
    n=14; bg.paste(bar.crop((0,0,cut[n],bar.height)),(bounds[0],bounds[1]))
    bg.convert('RGB').save(art/f'{stem}_preview.png')
    return {'size':[W,H],'frame':{'file':f'{stem}_frame.rgb565','bytes':W*H*2,'transparent_key':'0xF81F'},'bar':{'file':f'{stem}_bar_on.rgb565','rect':[bounds[0],bounds[1],bar.width,bar.height],'bytes':bar.width*bar.height*2,'segment_edges':cut,'segments':21},'text_rect_xyxy_exclusive':text}
manifest={'format':'RGB565 little-endian top-down, tightly packed','background':'existing c.bmp; preview only uses original concept backdrop','variants':[target((160,120)),target((320,240))]}
for variant in manifest['variants']:
    for key in ('frame','bar'):
        item=variant[key];p=(sd if variant['size'][0]==160 else art/'optional_320')/item['file'];item['repo_path']=str(p.relative_to(root));assert p.stat().st_size==item['bytes'];item['sha256']=hashlib.sha256(p.read_bytes()).hexdigest()
(art/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
