#!/usr/bin/env python3
"""Offline Doom RPG sprite extraction. See README in output for conventions."""
import argparse, csv, hashlib, json, re, shutil, struct, zipfile
from collections import Counter, defaultdict
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

def main():
    ap=argparse.ArgumentParser(); ap.add_argument('zip',type=Path); ap.add_argument('output',type=Path); args=ap.parse_args()
    root=args.output; root.mkdir(parents=True,exist_ok=True)
    z=zipfile.ZipFile(args.zip); assert z.testzip() is None
    sources=root/'00_sources'; sources.mkdir(exist_ok=True)
    names=['entities.db','mappings.bin','palettes.bin','bitshapes.bin','stexels.bin','wtexels.bin']
    for n in names: (sources/n).write_bytes(z.read(n))
    m,p,s,t,w,db=[z.read(n) for n in ['mappings.bin','palettes.bin','bitshapes.bin','stexels.bin','wtexels.bin','entities.db']]
    u16=lambda b,o: struct.unpack_from('<H',b,o)[0]
    u32=lambda b,o: struct.unpack_from('<I',b,o)[0]
    nt,nf,nlt,nls=struct.unpack_from('<4I',m); assert len(m)==16+8*(nt+nf)+2*(nlt+nls)
    assert all(u32(b,0)==len(b)-4 for b in [p,s,t,w])
    base=16+8*nt; logical=struct.unpack_from(f'<{nls}H',m,base+8*nf+2*nlt)
    starts=[(i,x) for i,x in enumerate(logical) if x or i==1]; assert starts[0]==(1,0) and all(a[1]<b[1] for a,b in zip(starts,starts[1:])); groups={i:list(range(x,starts[k+1][1] if k+1<len(starts) else nf)) for k,(i,x) in enumerate(starts)}
    entities={}; assert len(db)==2+24*u16(db,0)
    for off in range(2,len(db),24):
        i,typ,sub,parm=struct.unpack_from('<HBBi',db,off); entities[i]={'name':db[off+8:off+24].split(b'\0')[0].decode('latin1'),'type':typ,'subtype':sub,'parm':parm}
    def slug(v): return re.sub(r'[^A-Za-z0-9]+','_',v).strip('_')
    def groupname(i): return f'{i:03d}_{slug(entities.get(i,{}).get("name","sprite"))}'
    catalog=root/'01_catalogue_global'; catalog.mkdir(exist_ok=True)
    frames=[]; paths={}; palette_dict={}; unique_shapes={};
    for i,group in groups.items():
        folder=catalog/groupname(i); folder.mkdir(exist_ok=True)
        for anim,j in enumerate(group):
            so,po=struct.unpack_from('<ii',m,base+8*j); assert so>=0 and po>=0
            tex,opaque_header,x0,x1,y0,y1=struct.unpack_from('<II4B',s,4+so)
            width,height=x1-x0+1,y1-y0+1; pitch=(height+7)//8; masklen=width*pitch
            assert 0<=x0<=x1<64 and 0<=y0<=y1<64
            mask=s[16+so:16+so+masklen]; assert len(mask)==masklen
            active=sum(bool(mask[x*pitch+y//8] & (1<<(y%8))) for x in range(width) for y in range(height)); assert active
            relative=tex-2*(len(w)-4); assert relative>=0 and relative%2==0
            to=4+relative//2; packedlen=(active+1)//2; packed=t[to:to+packedlen]; assert len(packed)==packedlen
            words=struct.unpack_from('<16H',p,4+po*2)
            # Native sprite renderer source565 swaps red and blue in source words.
            colors=[((v&31)*255//31,((v>>5)&63)*255//63,((v>>11)&31)*255//31) for v in words]
            rgb565=[((v&31)<<11)|(v&0x7e0)|((v>>11)&31) for v in words]
            palette_dict[po]={'source_words':[f'{v:04x}' for v in words],'renderer_rgb565':[f'{v:04x}' for v in rgb565],'rgb888':colors}
            data=bytearray([16])*(width*height); k=0
            for x in range(width):
                for y in range(height):
                    if mask[x*pitch+y//8]&(1<<(y%8)):
                        data[y*width+x]=(packed[k//2]>>(4*(k&1)))&15; k+=1
            assert k==active
            im=Image.frombytes('P',(width,height),bytes(data)); im.putpalette([ch for color in colors+[(0,0,0)] for ch in color]); im.info['transparency']=16
            name=f'frame_{anim:02d}_actual_{j:03d}.png'; dest=folder/name; im.save(dest,transparency=16)
            # Reopen actual PNG and reconstruct live mask and 4-bit texels.
            with Image.open(dest) as check:
                assert check.mode=='P' and check.size==(width,height) and check.info['transparency']==16
                indices=check.tobytes(); assert indices==data and check.getpalette()[:48]==[ch for color in colors for ch in color]
            newmask=bytearray(mask); newpacked=bytearray(packed); k=0
            for x in range(width):
                for y in range(height):
                    v=indices[y*width+x]; bit=1<<(y%8); mi=x*pitch+y//8
                    if v==16: newmask[mi]&=~bit
                    else:
                        newmask[mi]|=bit; sh=4*(k&1); newpacked[k//2]=(newpacked[k//2]&~(15<<sh))|(v<<sh); k+=1
            assert k==active and bytes(newmask)==mask and bytes(newpacked)==packed
            paths[j]=dest
            frame={'logical_id':i,'name':entities.get(i,{}).get('name',''),'frame':anim,'actual_id':j,'width':width,'height':height,'x_min':x0,'x_max':x1,'y_min':y0,'y_max':y1,'shape_offset_payload':so,'shape_offset_file':so+4,'shape_header_word2':opaque_header,'mask_offset_file':so+16,'mask_bytes':masklen,'opaque_pixels':active,'texel_offset_combined':tex,'stexels_offset_file':to,'packed_bytes':packedlen,'palette_offset_words':po,'palette_offset_file':4+po*2,'png':str(dest.relative_to(root)),'roundtrip_live_bytes':'PASS'}
            frames.append(frame); unique_shapes[so]=1
    assert len(frames)==nf and set(paths)==set(range(nf))
    def writecsv(path, rows):
        with path.open('w',encoding='utf-8-sig',newline='') as f:
            if rows:
                wr=csv.DictWriter(f,fieldnames=list(rows[0])); wr.writeheader(); wr.writerows(rows)
    writecsv(root/'frames.csv',frames); (root/'frames.json').write_text(json.dumps(frames,indent=2,ensure_ascii=False),encoding='utf8'); (root/'palettes.json').write_text(json.dumps(palette_dict,indent=2),encoding='utf8'); (root/'entities.json').write_text(json.dumps(entities,indent=2),encoding='utf8')
    writecsv(root/'logical_mappings.csv',[{'logical_id':i,'actual_base':x,'group_frame_count':len(groups.get(i,[])),'name':entities.get(i,{}).get('name',''),'note':'group from mapping boundaries' if i in groups else 'zero mapping; not assigned a distinct group'} for i,x in enumerate(logical)])
    maps=root/'02_par_BSP'; maps.mkdir(exist_ok=True); summaries=[]; byid={i:[f for f in frames if f['logical_id']==i] for i in groups}
    def sheet(path, ids, title):
        # One cell per logical group; frame 0 anchored on original 64x64 canvas.
        cols=8; cellw=144; cellh=164; rows=max(1,(len(ids)+cols-1)//cols)
        image=Image.new('RGB',(cols*cellw,40+rows*cellh),(24,27,30)); draw=ImageDraw.Draw(image); draw.text((10,12),title,fill=(245,245,245))
        for n,i in enumerate(ids):
            f=byid[i][0]; x=(n%cols)*cellw+8; y=40+(n//cols)*cellh
            canvas=Image.new('RGBA',(64,64),(0,0,0,0)); im=Image.open(paths[f['actual_id']]).convert('RGBA'); canvas.paste(im,(f['x_min'],f['y_min'])); preview=canvas.resize((128,128),Image.Resampling.NEAREST)
            draw.rectangle((x,y,x+127,y+127),fill=(43,47,51)); image.paste(preview,(x,y),preview); draw.text((x,y+130),f'{i:03d} {f["name"][:16]}',fill=(240,240,240)); draw.text((x,y+143),f'{f["width"]}x{f["height"]}  {len(byid[i])} frames',fill=(155,165,175))
        image.save(path)
    sheet(root/'APERÇU_GLOBAL.png',list(groups),'DOOM RPG / Catalogue global / apercu x2')
    for n in z.namelist():
        if not n.lower().endswith('.bsp'): continue
        data=z.read(n); name=Path(n).stem; folder=maps/name; folder.mkdir(exist_ok=True); (folder/Path(n).name).write_bytes(data); pos=33; sections=[]
        for size in [10,10,5,4,9]:
            count=u16(data,pos); pos+=2; end=pos+count*size; assert end<=len(data); sections.append((count,data[pos:end])); pos=end
        stringcount=u16(data,pos);pos+=2
        for _ in range(stringcount): length=u16(data,pos);pos+=2+length
        assert pos+256+2048<=len(data)
        sprite_records=[]; reasons=defaultdict(set); textures=Counter([data[22],data[23]]); lines=sections[1][1]
        for off in range(0,len(lines),10): textures[u16(lines,off+4)]+=1
        textures.update(data[pos+256:pos+256+2048]); raw=sections[2][1]; changes=[]
        for idx,off in enumerate(range(0,len(raw),5)):
            x,y,i,f1,f2=raw[off:off+5]; info=i|(f1<<16)|(f2<<24); resolved=None
            if 82<=i<=90 and i%2==0: resolved=i-1; kind='companion_pickup'
            elif f2&32: kind='skip_resource'
            elif f1&4: kind='texture'; textures[i]+=1
            else: kind='sprite'; resolved=i
            if resolved is not None: reasons[resolved].add('BSP '+kind)
            sprite_records.append({'record':idx,'raw_x':x,'raw_y':y,'raw_logical_id':i,'flags_hex':f'{info:08x}','kind':kind,'resolved_sprite_id':resolved if resolved is not None else '', 'entity_name':entities.get(i,{}).get('name','')})
        raw=sections[4][1]
        for off in range(0,len(raw),9):
            if raw[off]==34:
                i=u32(raw,off+1)>>13; reasons[i].add('EV_CHANGESPRITE'); changes.append(i)
        if 135 in reasons or 140 in reasons: reasons[136].add('glow dependency')
        if 131 in reasons: reasons[144].add('glow dependency')
        valid=sorted(set(reasons)&set(groups)); unresolved=sorted(set(reasons)-set(groups)); dest=folder/'sprites'; dest.mkdir(exist_ok=True)
        mapframes=[]
        for i in valid:
            shutil.copytree(catalog/groupname(i),dest/groupname(i),dirs_exist_ok=True)
            mapframes.extend(dict(f,reason='; '.join(sorted(reasons[i]))) for f in byid[i])
        writecsv(folder/'sprite_instances.csv',sprite_records); writecsv(folder/'frames.csv',mapframes); writecsv(folder/'texture_references.csv',[{'logical_texture_id':i,'references':v} for i,v in sorted(textures.items())]);
        title=data[:16].split(b'\0')[0].decode('latin1'); summary={'bsp':n,'name':title,'bytes':len(data),'sha256':hashlib.sha256(data).hexdigest(),'sprite_records':sections[2][0],'resolved_groups':len(valid),'frame_pngs':len(mapframes),'unresolved_ids':unresolved,'change_sprite_ids':changes,'trailing_bytes':len(data)-(pos+256+2048)}; summaries.append(summary)
        (folder/'inventory.json').write_text(json.dumps(dict(summary,resource_reasons={i:sorted(v) for i,v in reasons.items()}),indent=2),encoding='utf8'); sheet(folder/'apercu.png',valid,f'{name} / {title} / sprites references x2')
    writecsv(root/'maps.csv',summaries); (root/'maps.json').write_text(json.dumps(summaries,indent=2),encoding='utf8')
    stats={'bsp':len(summaries),'logical_groups':len(groups),'frames':len(frames),'distinct_shape_offsets':len(unique_shapes),'distinct_mapping_pairs':len(set((f['shape_offset_payload'],f['palette_offset_words']) for f in frames)),'palette_offsets':len(palette_dict),'roundtrip_png':len(frames),'map_png_copies':sum(x['frame_pngs'] for x in summaries),'input_sha256':hashlib.sha256(args.zip.read_bytes()).hexdigest()}; (root/'stats.json').write_text(json.dumps(stats,indent=2),encoding='utf8'); print(stats); print(*[(x['bsp'],x['resolved_groups'],x['frame_pngs'],x['unresolved_ids']) for x in summaries],sep='\n')
    # Original UI bitmaps, separately from BSP sprite resources.
    ui=root/'03_bitmaps_UI_originaux';ui.mkdir(exist_ok=True)
    for n in z.namelist():
        if n.lower().endswith('.bmp') and '/' not in n: (ui/n).write_bytes(z.read(n))
    shutil.copy2(Path(__file__),root/'extract_doomrpg_sprites.py')
if __name__=='__main__': main()
