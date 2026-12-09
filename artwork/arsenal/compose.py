from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
import json, struct
P=Path(__file__).parent
S=Image.open(P/'source.png').convert('RGB').resize((719,540),Image.Resampling.LANCZOS)
W,H=320,240
A=P/'assets'; A.mkdir(exist_ok=True)
def rect(b):
 return tuple(round(v*(W/719 if i%2==0 else H/540)) for i,v in enumerate(b))
def crop(b):
 x,y,X,Y=rect(b); return S.crop(b).resize((X-x,Y-y),Image.Resampling.LANCZOS)
def save(n,im):
 im.save(A/(n+'.png')); (A/(n+'.rgb565')).write_bytes(b''.join(struct.pack('<H',((r>>3)<<11)|((g>>2)<<5)|(b>>3)) for r,g,b in im.convert('RGB').getdata()))
 return {'file':n+'.rgb565','width':im.width,'height':im.height,'bytes':im.width*im.height*2}
names=['pistol','shotgun','super_shotgun','chaingun','rocket_launcher','plasma_gun','bfg9000','axe','extinguisher','hellhound_collar','cerberus_collar','demon_wolf_collar']
xs=[29,165,301]; ys=[90,179,267,355]; boxes=[(x,y,x+132,y+83) for y in ys for x in xs]
base=S.resize((W,H),Image.Resampling.LANCZOS); manifest={'resolution':[W,H],'byte_order':'little','format':'RGB565','slots':[],'regions':{}}
# Clean plate: retain original framing, replace variable fields with dark textured samples.
def patch(b, sample):
 x,y,X,Y=rect(b); base.paste(S.crop(sample).resize((X-x,Y-y),Image.Resampling.BILINEAR),(x,y))
for b in [(388,31,471,49),(515,31,581,49),(645,10,716,34),(645,35,716,53),(601,6,642,55)]: patch(b,(467,402,559,418))
for b in [(466,86,698,115),(468,124,699,211),(588,225,690,247),(622,253,690,273),(588,281,690,303),(473,324,695,419)]: patch(b,(467,402,559,418))
# Card state: use normal pistol border, preserving shotgun artwork in the inner rectangle.
normal=crop(boxes[0]); selected=crop(boxes[1]); shot=normal.copy(); shot.paste(selected.crop((5,5,selected.width-5,selected.height-5)),(5,5));
# Selection border is an opaque ring, represented by four independent strips.
for side,b in {'top':(0,0,selected.width,5),'bottom':(0,selected.height-5,selected.width,selected.height),'left':(0,5,5,selected.height-5),'right':(selected.width-5,5,selected.width,selected.height-5)}.items(): manifest['regions']['selection_'+side]=save('selection_'+side,selected.crop(b))
for i,(n,b) in enumerate(zip(names,boxes)):
 x,y,X,Y=rect(b); card=shot if i==1 else crop(b); card=card.resize((X-x,Y-y)); base.paste(card,(x,y)); entry=save('card_'+n,card); entry.update(x=x,y=y,name=n,hitbox=[x,y,X-x,Y-y]); manifest['slots'].append(entry)
 # artwork crop for right-hand detail, includes original dark backdrop; no text.
 icon=crop((b[0]+10,b[1]+6,b[2]-10,b[1]+48)); manifest['regions']['art_'+n]=save('art_'+n,icon)
# background includes neutral cards; dynamic fields and selection painted separately.
manifest['background']=save('background',base)
manifest['dynamic_rects']={n:list(rect(b)) for n,b in {'ammo_total':(388,31,471,49),'credits':(515,31,581,49),'health':(645,10,716,34),'health_bar':(645,35,716,53),'face':(601,6,642,55),'title':(466,86,698,115),'art':(468,124,699,211),'damage':(588,225,690,247),'ammo':(622,253,690,273),'range':(588,281,690,303),'description':(473,324,695,419),'select':(103,467,402,526),'back':(412,467,619,526)}.items()}
(P/'manifest.json').write_text(json.dumps(manifest,indent=2))
# Exact reference at target resolution and illustrative composited preview.
S.resize((W,H),Image.Resampling.LANCZOS).save(P/'reference_320x240.png')
preview=base.copy(); x,y,X,Y=rect(boxes[1]); preview.paste(selected.resize((X-x,Y-y)),(x,y));
for n in ['ammo_total','credits','health','health_bar','face','title','art','damage','ammo','range','description']:
 b=manifest['dynamic_rects'][n]; preview.paste(S.resize((W,H),Image.Resampling.LANCZOS).crop(tuple(b)),tuple(b[:2]))
preview.save(P/'preview.png')
# Demonstrate bounded scanline output from the packed background.
assert (A/'background.rgb565').stat().st_size==153600
