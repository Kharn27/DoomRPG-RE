// MAIN-MENU-HD P3: host-only visual prototype and exact bounded mask audit.
// No runtime code, SD assets or existing main menu artwork are changed.
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {fileURLToPath} from 'node:url';
function audit(inputs){
 const W=110,H=40,N=W*H,matte=0x1925;
 const labels=["BACK","VIDEO","SOUND","LUMINOSITE","ORIENTATION","THEME","25%","50%","75%","100%","NORMAL","INVERSE","CLASSIC","INFERNO","PHOSPHORE","ON","OFF","VOLUME"];
 const pages=[["BACK","VIDEO","SOUND"],["BACK","LUMINOSITE","ORIENTATION","THEME"],["25%","50%","75%","100%"],["BACK","NORMAL","INVERSE"],["BACK","CLASSIC","INFERNO","PHOSPHORE"],["BACK","ON","VOLUME"],["BACK","OFF","VOLUME"],["25%","50%","75%","100%"]];
 function ok(v,msg){if(!v)throw Error(msg)}
 function u32(b,i){return new DataView(b.buffer,b.byteOffset,b.byteLength).getUint32(i,true)}
 function u16(b,i){return new DataView(b.buffer,b.byteOffset,b.byteLength).getUint16(i,true)}
 function bmp(b,w,h){ok(b[0]===66&&b[1]===77&&u32(b,2)===b.length&&u32(b,10)===122&&u32(b,14)===108&&u32(b,18)===w&&u32(b,22)===h&&u16(b,26)===1&&u16(b,28)===32&&u32(b,30)===3&&u32(b,54)===0xff0000&&u32(b,58)===0xff00&&u32(b,62)===255&&u32(b,66)===0xff000000&&b.length===122+w*h*4,"V4 source geometry");return(x,y)=>{const i=122+4*((h-1-y)*w+x);return [b[i+2],b[i+1],b[i],b[i+3]]}}
 const [g,inact,act,font,frame]=[bmp(inputs[0],W,H),bmp(inputs[1],W,H),bmp(inputs[2],W,H),inputs[3],bmp(inputs[4],118,240)];
 ok(u32(font,18)===208&&u32(font,22)===102&&u16(font,28)===4&&u32(font,10)===118&&font.length===10726,"font geometry");
 const palette=Array.from({length:16},(_,i)=>[font[56+4*i],font[55+4*i],font[54+4*i]]);
 const key=palette.findIndex(p=>p[0]===255&&p[1]===0&&p[2]===255);ok(key>=0,"font key");
 const rgb=(r,g,b)=>((r>>3)<<11)|((g>>2)<<5)|(b>>3);
 const unpack=v=>[Math.floor((v>>11)*255/31),Math.floor(((v>>5)&63)*255/63),Math.floor((v&31)*255/31)];
 function blend(d,p){const [r,g,b,a]=p;if(a===0)return d;if(a===255)return rgb(r,g,b);const q=unpack(d);return rgb(...[r,g,b].map((v,i)=>Math.floor((v*a+q[i]*(255-a)+127)/255)))}
 const bases=[new Uint16Array(N),new Uint16Array(N)];
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){let p=g(x,y);const a=act(x,y),d=inact(x,y);ok(p[3]===a[3],"generic alpha differs");const rim=x<5||x>=105||y<5||y>=35; if(rim)ok(p.every((v,i)=>v===a[i]),"active rim differs");bases[1][y*W+x]=blend(matte,p);const l=Math.round((p[0]*54+p[1]*183+p[2]*19)/256);const dim=p.slice(0,3).map(v=>Math.max(0,Math.round((v*.32+l*.68)*.74)));bases[0][y*W+x]=blend(matte,rim?d:[...dim,p[3]])}
 // Fixed art palette, independent of live theme; 0=unchanged, 1=cast shadow.
 const colors=[
 [0,rgb(20,19,17),rgb(76,70,62),rgb(105,96,83),rgb(136,124,105),rgb(165,153,131),rgb(194,184,164),rgb(227,219,199)],
 [0,rgb(48,22,10),rgb(115,57,20),rgb(159,84,29),rgb(198,117,43),rgb(229,155,66),rgb(248,195,111),rgb(255,235,184)]];
 function ink(ch,x,y){const tile=ch.charCodeAt(0)-33;ok(tile>=0&&tile<96,"glyph");const sx=(tile%16)*13+x,sy=Math.floor(tile/16)*17+y;const b=font[118+(101-sy)*104+(sx>>1)];return sx%2?b&15:b>>4}
 function mask(label){const a=new Uint8Array(N),advance=Math.min(14,Math.floor(96/label.length)),height=advance<11?21:24,x0=Math.floor((W-label.length*advance)/2),y0=Math.floor((H-height)/2);
  const pts=[];for(let j=0;j<label.length;j++)for(let y=0;y<height;y++)for(let x=0;x<advance;x++){let i=ink(label[j],Math.floor(x*13/advance),Math.floor(y*17/height));if(i===key)continue;const p=palette[i];const l=Math.round((p[0]*54+p[1]*183+p[2]*19)/256);const shade=Math.min(7,2+Math.floor(l*6/256));pts.push([x0+j*advance+x,y0+y,shade])}
  ok(pts.length>0,"empty label");for(const [x,y] of pts)a[(y+1)*W+x+1]=1;for(const [x,y,s] of pts)a[y*W+x]=s;
  for(let i=0;i<N;i++)if(a[i])ok(i%W>=5&&i%W<105&&Math.floor(i/W)>=5&&Math.floor(i/W)<35,"label outside core");return a}
 function pack(a){const out=[];for(let i=0;i<a.length;){let n=1;while(n<32&&i+n<a.length&&a[i+n]===a[i])n++;out.push((a[i]<<5)|(n-1));i+=n}return Uint8Array.from(out)}
 function decode(b,n){const a=new Uint8Array(n);let i=0;for(const v of b){let len=(v&31)+1;ok(i+len<=n,"mask overrun");a.fill(v>>5,i,i+len);i+=len}ok(i===n,"mask underrun");return a}
 function crc(a){let c=0xffffffff;for(const v of a){c^=v;for(let i=0;i<8;i++)c=(c>>>1)^((c&1)?0xedb88320:0)}return(c^0xffffffff)>>>0}
 function words(a){const b=new Uint8Array(a.length*2);for(let i=0;i<a.length;i++){b[i*2]=a[i]&255;b[i*2+1]=a[i]>>8}return b}
 const masks=new Map(),targets=new Map();let maskBytes=0,changed=0,checked=0;const report=[];
 for(const label of labels){const m=mask(label),decoded=new Uint8Array(N),blocks=[];for(let y=0;y<H;y+=4){const raw=m.slice(y*W,(y+4)*W),b=pack(raw),d=decode(b,4*W);ok(d.every((v,i)=>v===raw[i]),"mask roundtrip");decoded.set(d,y*W);blocks.push(b);maskBytes+=b.length;try{decode(b.slice(0,-1),4*W);throw Error("accepted truncation")}catch(e){ok(e.message==="mask underrun","unexpected corruption result")}}
 masks.set(label,m);const both=[];for(let s=0;s<2;s++){const expected=Uint16Array.from(bases[s],(v,i)=>m[i]?colors[s][m[i]]:v);const actual=Uint16Array.from(bases[s],(v,i)=>decoded[i]?colors[s][decoded[i]]:v);ok(actual.every((v,i)=>v===expected[i]),"RGB565 mismatch");checked+=N;changed+=m.filter(v=>v!==0).length;both.push(expected)}targets.set(label,both);report.push({label,maskBytes:blocks.reduce((a,b)=>a+b.length,0),crc:both.map(v=>crc(words(v)).toString(16).padStart(8,"0"))})}
 // Bounded 4-row mask streams; 2 raw bases, offsets for each label, CRC per complete target.
 const descriptorBytes=labels.length*(11*2+2*4),baseBytes=2*N*2,paletteBytes=32;
 const reportSummary={labels:labels.length,states:labels.length*2,rawBytes:labels.length*2*N*2,maskBytes,baseBytes,descriptorBytes,paletteBytes,prototypeBytes:maskBytes+baseBytes+descriptorBytes+paletteBytes,checkedPixels:checked,changedPixels:changed,sourceFontKey:key,report};
 function paintPage(page,selected){const a=new Uint16Array(118*240).fill(matte),tops=[20,74,128,182];for(let j=0;j<4;j++){const v=page[j]?targets.get(page[j])[j===selected?1:0]:bases[0];for(let y=0;y<H;y++)a.set(v.subarray(y*W,(y+1)*W),(tops[j]+y)*118+4)}for(let y=0;y<240;y++)for(let x=0;x<118;x++)a[y*118+x]=blend(a[y*118+x],frame(x,y));return a}
 // PNG preview, no external dependencies: zlib stored blocks + PNG CRC.
 function png(w,h,at){const raw=new Uint8Array(h*(w*3+1));for(let y=0;y<h;y++)for(let x=0;x<w;x++){let p=unpack(at(x,y));raw.set(p,y*(w*3+1)+1+x*3)}const be=v=>[(v>>>24)&255,(v>>>16)&255,(v>>>8)&255,v&255];const z=[0x78,0x01];let aa=1,bb=0;for(let i=0;i<raw.length;i+=65535){const n=Math.min(65535,raw.length-i);z.push(i+n===raw.length?1:0,n&255,n>>8,(~n)&255,((~n)>>8)&255);for(let j=i;j<i+n;j++){const v=raw[j];z.push(v);aa=(aa+v)%65521;bb=(bb+aa)%65521}}z.push(...be(((bb<<16)|aa)>>>0));const out=[137,80,78,71,13,10,26,10];function chunk(tag,data){const b=Array.from(tag,c=>c.charCodeAt(0));out.push(...be(data.length),...b);for(const v of data){out.push(v);b.push(v)}out.push(...be(crc(b)))}chunk("IHDR",[...be(w),...be(h),8,2,0,0,0]);chunk("IDAT",z);chunk("IEND",[]);return Uint8Array.from(out)}
 const sheet=png(232,18*44+4,(x,y)=>{const j=Math.floor((y-4)/44),py=(y-4)%44,s=x>=118?1:0,px=x-(s?118:4);return j>=0&&j<labels.length&&py>=0&&py<40&&px>=0&&px<W?targets.get(labels[j])[s][py*W+px]:matte});
 const pageImages=pages.map((p,i)=>paintPage(p, i%p.length));const pagesPng=png(4*126+4,2*248+4,(x,y)=>{const col=Math.floor((x-4)/126),row=Math.floor((y-4)/248),px=(x-4)%126,py=(y-4)%248;return col>=0&&col<4&&row>=0&&row<2&&px>=0&&px<118&&py>=0&&py<240?pageImages[row*4+col][py*118+px]:matte});
 return {summary:reportSummary,sheet,pagesPng};
}
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'../..');
const paths=["sdroot/doomrpg/img/menu_generic_240.bmp","sdroot/doomrpg/img/menu_start_inactive_240.bmp","sdroot/doomrpg/img/menu_start_active_240.bmp","sdroot/doomrpg/img/larger_font.bmp","sdroot/doomrpg/img/menu_frame_240.bmp"];
const hashes=["5cf523434d513f09485b1e65ccead94528aa9e18","a0b27e02dab485cb17cf8f2d220faa0bdafb608b","b8547762e7a8ba4110cd89c05970a929a29c1d90","fc76fafc6150ad320ae24309577fe7367c94cbfb","51278227599b1e1bde8320a269d64a1eb9d0ab86"];
const inputs=paths.map((p,i)=>{const b=fs.readFileSync(path.join(root,p));const h=crypto.createHash('sha1').update('blob '+b.length+'\0').update(b).digest('hex');if(h!==hashes[i])throw Error('source changed: '+p);return b});
const r=audit(inputs);
const dir=path.join(root,'artwork/menu-uac/submenus-p3');
for(const [name,data] of [['buttons.png',r.sheet],['pages.png',r.pagesPng],['report.json',JSON.stringify(r.summary,null,2)+'\n']]){const p=path.join(dir,name);if(process.argv.includes('--write')){fs.mkdirSync(dir,{recursive:true});fs.writeFileSync(p,data)}else if(!fs.readFileSync(p).equals(Buffer.from(data)))throw Error('stale proof '+name)}
console.log('[MAIN-HD-P3] PASS '+JSON.stringify(r.summary));
