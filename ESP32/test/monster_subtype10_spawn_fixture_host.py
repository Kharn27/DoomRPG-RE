#!/usr/bin/env python3
"""Pin the original Sector1 subtype10 source geometry; not a live collision oracle."""
import argparse
import hashlib
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from game_complete_script_p3_inventory import PACK_SHA, entity_defs, name_hash, parse_bsp, parse_pack, require

def verify(raw):
    require(hashlib.sha256(raw).hexdigest()==PACK_SHA,"original PAK SHA256")
    entries=parse_pack(raw)
    crc,flags,bsp=entries[name_hash("level01.bsp")]
    require((crc,flags,len(bsp))==(0xf60dfb2b,0,16521),"Sector1 BSP identity")
    events,sprites,lines=parse_bsp(bsp)
    require((len(events),len(sprites),len(lines))==(84,278,448),"Sector1 counts")
    _,flags,defs_raw=entries[name_hash("entities.db")]
    require(flags==0,"entity definitions missing")
    defs=entity_defs(defs_raw)
    require(sprites[133]==bytes([92,68,85,0,0]) and defs[85]==(6,2),"Shell Clip133 identity")
    require(sprites[149]==bytes([100,68,47,0,0]) and defs[47]==(1,10),"Infernis149 identity")
    require(sprites[147]==bytes([100,60,130,0,0]) and defs[130]==(12,1),"north barrel147")
    require(sprites[158]==bytes([108,68,20,0,0]) and defs[20]==(1,1),"east Hellhound158")
    def tile(s): return (s[1]>>3)*32+(s[0]>>3)
    require([i for i,s in enumerate(sprites) if tile(s)==267]==[133],"spawn only Shell Clip")
    require([i for i,s in enumerate(sprites) if tile(s)==268]==[149],"target only Infernis")
    require(not any(e["tile"] in (267,268) for e in events),"pair event free")
    block=bsp[-2304:-2048]
    def cell(i): return (block[i>>2]>>((i&3)*2))&3
    require(tuple(cell(i) for i in (267,268,236,269,300))==(0,0,0,0,1),"block cells")
    print("[SUBTYPE10-SPAWN-SOURCE] PASS map=2 spawn=267 angle=0 pickup=133 target=268 monster=149 scope=immutable-only")


def verify_movement(raw):
    """P2c host gate: original map geometry, original C AI/trace/path/link.
    No ESP32 publication or activation-order claim."""
    import re
    import struct
    import subprocess
    import tempfile

    require(hashlib.sha256(raw).hexdigest()==PACK_SHA,"original PAK SHA256")
    entries=parse_pack(raw)
    crc,flags,bsp=entries[name_hash("level02.bsp")]
    require((crc,flags,len(bsp))==(0xf39f0256,0,18777),"Sector2 BSP identity")
    events,sprites,lines=parse_bsp(bsp)
    _,flags,defs_raw=entries[name_hash("entities.db")]
    require(flags==0,"entity definitions missing")
    defs=entity_defs(defs_raw)
    require(sprites[129]==bytes([60,220,47,0,0]) and defs[47]==(1,10),"Infernis129 identity")
    require(sprites[128]==bytes([60,212,83,0,0]) and defs[83]==(6,1),"pickup128 identity")
    # All cells reachable by first cardinal + two greedy path steps.
    local={t for t in range(1024) if abs(t%32-7)+abs(t//32-27)<=3}
    block=bsp[-2304:-2048]
    def cell(t): return (block[t>>2]>>((t&3)*2))&3
    require(tuple(cell(t) for t in (839,870,871,872,903))==(0,1,0,1,0),"movement block cells")
    require(not any(e["tile"] in (839,871,903) for e in events),"movement event free")
    def tile(x,y): return (y>>6)*32+(x>>6)
    spr_rows=[]
    occupied=set()
    for i,b in enumerate(sprites):
        info=b[2]|b[3]<<16|b[4]<<24
        if info&0x1010000: continue
        key=(info&511)+(305 if info&0x40000 else 0)
        definition=defs.get(key)
        if definition is None:
            if not info&0x20000: continue
            definition=(15 if (info&511)==216 else 14,0)
        x,y=b[0]*8,b[1]*8
        # Original Render directional nudge, then Game_loadMapEntities link.
        if info&0x800000:
            if info&0x100000: y+=1
            elif info&0x80000: y-=1
            elif info&0x200000: x+=1
            elif info&0x400000: x-=1
        lx,ly=x,y
        if info&0x200000: lx-=64
        elif info&0x100000: ly-=64
        elif info&0x80000: ly+=32
        elif info&0x400000: lx+=32
        t=tile(lx,ly)
        occupied.add(t)
        if t in local:
            spr_rows.append((i,t,*definition,x,y,info))
    line_rows=[]
    for i,b in enumerate(lines):
        texture,flags=struct.unpack_from("<HI",b,4)
        definition=defs.get(305+texture)
        if definition is None:
            if not flags&24: continue
            definition=(9,0)
        x1,y1,x2,y2=(v*8 for v in b[:4])
        delta=3 if flags&8 else -3 if flags&16 else 0
        if flags&512: x1+=delta; x2+=delta
        elif flags&256: y1+=delta; y2+=delta
        x,y=(x1+x2)//2,(y1+y2)//2
        if flags&0x800: y-=1
        elif flags&0x2000: x+=1
        elif flags&0x1000: y+=1
        elif flags&0x4000: x-=1
        t=tile(x,y)
        occupied.add(t)
        if t in local:
            line_rows.append((i,t,*definition,x1,y1,x2,y2))
    require([r[0] for r in spr_rows]==[117,127,128,129,131,155],"local sprite link census")
    require([r[0] for r in line_rows]==[280,297,298],"local line link census")
    require([r[0] for r in spr_rows if r[1]==839]==[128] and
            [r[0] for r in spr_rows if r[1]==871]==[129] and
            not any(r[1]==903 for r in spr_rows) and
            not any(r[1] in (839,871,903) for r in line_rows),"source/spawn/goal links")
    # Player spawn must be an unoccupied, unblocked original cell, not a
    # scripted event tile. Keep all local path leaves exactly as in P2c.
    event_tiles={e["tile"] for e in events}
    spawns=sorted((t for t in range(1024)
        if t%32!=7 and t//32!=27 and
        abs(t%32-7)+abs(t//32-27)<=6 and
        cell(t)==0 and t not in occupied and t not in event_tiles),
        key=lambda t:(abs(t%32-7)+abs(t//32-27),t))
    require(spawns,"no original diagonal spawn around Infernis129")
    root=Path(__file__).resolve().parents[2]
    def read(name): return (root/"src"/name).read_text(encoding="latin-1")
    def extract(c,name):
        matches=list(re.finditer(r"^[A-Za-z_][^\n]*\b"+name+r"\([^\n]*\)\n\{",c,re.M))
        require(len(matches)==1,"original function "+name)
        p=matches[0].start()
        return c[p:c.index("\n}",p)+2]
    entity,game,rng,combat,ce=map(read,("Entity.c","Game.c","DoomRPG.c","Combat.c","CombatEntity.c"))
    attacks=re.search(r"^byte monsterAttacks\[\]\s*=\s*\{[^}]+\};",ce,re.M)
    ranges=re.findall(r"Weapon_initWeapon\(&combat->weaponInfo\[(\d+)\],\s*\d+,\s*\d+,\s*(\d+),",combat)
    require(attacks is not None and [int(i) for i,_ in ranges]==list(range(19)),"original weapons")
    require(dict(ranges)["15"]=="3","original range")
    pre=r"""
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t byte;
typedef bool boolean;
#define RANDTABLESIZE 128
typedef struct Entity Entity_t;
typedef struct DoomRPG DoomRPG_t;
typedef struct {int eType,eSubType;} Def;
typedef struct {int x,y; unsigned info;} Sprite_t;
typedef struct {struct {int x,y;} vert1,vert2;} Line_t;
typedef struct {Sprite_t mapSprites[1024];Line_t lines[1024];} Render;
typedef struct {int destX,destY,viewStepX,viewStepY;} Canvas;
typedef struct {byte randTable[128];int nextRand;} Random_t;
typedef struct {Entity_t *target,*nextOnList;int x,y,frameTime;} Monster;
struct Entity {
    int info,linkIndex,visitOrderCount,visitOrder[4],visitDist[4];
    Entity_t *nextOnTile,*prevOnTile;
    Monster *monster; DoomRPG_t *doomRpg; Def *def;
};
typedef struct {
    Entity_t entities[1024],*entityDb[1024],*traceEntities[8],*inactiveMonsters;
    int numTraceEntities; boolean interpolatingMonsters; DoomRPG_t *doomRpg;
} Game_t;
typedef struct {struct {int rangeMin;} weaponInfo[19];} Combat;
struct DoomRPG {Game_t *game;Render *render;Canvas *doomCanvas;Combat *combat;Random_t random;};
static Game_t g;static Render render;static Canvas canvas;static Combat combat;
static DoomRPG_t root;static Monster m;static Def defs[1024],wall={9,0},player={8,0};
static int allowed[1024],goalCalls,traceCalls,closeByte,diagonal,attackTraceCalls;
static void DoomRPG_setRand(Random_t *r) {(void)r;abort();}
static void Entity_attack(Entity_t *e) {(void)e;abort();}
static boolean Entity_aiMoveToGoal(Entity_t *e) {(void)e;abort();}
"""
    trace=extract(game,"Game_trace").replace("void Game_trace(","void OriginalTrace(",1)
    goal=extract(entity,"Entity_aiGoal_MOVE").replace("boolean Entity_aiGoal_MOVE(","boolean OriginalGoal(",1)
    trace_wrapper=r"""
static void Game_trace(Game_t *game,int sx,int sy,int dx,int dy,Entity_t *e,int mask) {
    int a=(sy>>6)*32+(sx>>6),b=(dy>>6)*32+(dx>>6);
    assert(a>=0&&a<1024&&b>=0&&b<1024&&allowed[a]&&allowed[b]);
    assert((sx==dx||sy==dy)&&(mask==22151||mask==0xfb87));
    /* Only the adjacent attack or one cardinal path step is admitted. */
    assert(abs(sx-dx)+abs(sy-dy)==64);
    if(mask==22151)++attackTraceCalls;
    ++traceCalls;OriginalTrace(game,sx,sy,dx,dy,e,mask);
}
"""
    goal_wrapper=r"""
static boolean Entity_aiGoal_MOVE(Entity_t *e,int sx,int sy,int dx,int dy) {
    assert(sx==480&&sy==1760);
    if(diagonal){
        assert(dx==canvas.destX+canvas.viewStepX&&dy==canvas.destY+canvas.viewStepY);
    }else{
        assert(dx==480&&dy==(closeByte==37?1824:1760));
    }
    ++goalCalls;
    return OriginalGoal(e,sx,sy,dx,dy);
}
"""
    body=[pre,attacks.group(),extract(rng,"DoomRPG_randNextByte")]
    body.extend(extract(game,n) for n in ("Game_linkEntity","Game_unlinkEntity","Game_findMapEntityXY","Game_findMapEntityXYFlag"))
    body.extend([trace,trace_wrapper,extract(entity,"Entity_checkLineOfSight"),
                 '#pragma GCC diagnostic push\n#pragma GCC diagnostic ignored "-Wunused-parameter"',
                 extract(entity,"Entity_calcPath"),'#pragma GCC diagnostic pop',
                 goal,goal_wrapper,extract(entity,"Entity_aiThink")])
    init=[]
    for t in sorted(local): init.append(f"allowed[{t}]=1;")
    for n,(i,t,kind,sub,x,y,info) in enumerate(spr_rows,2):
        init.append(f"defs[{n}]=(Def){{{kind},{sub}}}; g.entities[{n}].def=&defs[{n}]; g.entities[{n}].info={i+1};")
        init.append(f"render.mapSprites[{i}]=(Sprite_t){{{x},{y},{info}U}}; Game_linkEntity(&g,&g.entities[{n}],{t%32},{t//32});")
        if i==129: init.append(f"e=&g.entities[{n}];")
    for n,(i,t,kind,sub,x1,y1,x2,y2) in enumerate(line_rows,2+len(spr_rows)):
        init.append(f"defs[{n}]=(Def){{{kind},{sub}}}; g.entities[{n}].def=&defs[{n}]; g.entities[{n}].info=0x200000|{i+1};")
        init.append(f"render.lines[{i}]=(Line_t){{{{{x1},{y1}}},{{{x2},{y2}}}}}; Game_linkEntity(&g,&g.entities[{n}],{t%32},{t//32});")
    for t in sorted(local):
        if cell(t)&1: init.append(f"if(!g.entityDb[{t}]||!(g.entityDb[{t}]->info&0x200000))g.entityDb[{t}]=&g.entities[0];")
    for i,r in ranges: init.append(f"combat.weaponInfo[{i}].rangeMin={r};")
    # Share the exact original reconstruction between the pinned P2c case
    # and P2e candidate enumeration; no altered collision or path leaves.
    # Cross-check every firmware visibility candidate against real original C.
    candidates=(root/"ESP32/include/cyd_test_subtype10_diagonal.h").read_text()
    pinned=[tuple(map(int,m)) for m in re.findall(r"\{(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+)\}",candidates)]
    require(len(pinned)==44 and len({(t,a) for t,a,*_ in pinned})==44,"diagonal candidates")
    body.append(r"""
static Entity_t *setup(void) {
        memset(&g,0,sizeof(g)); memset(&render,0,sizeof(render)); memset(&root,0,sizeof(root));
        memset(&m,0,sizeof(m)); goalCalls=traceCalls=attackTraceCalls=0;
        root.game=&g;root.render=&render;root.doomCanvas=&canvas;root.combat=&combat;g.doomRpg=&root;
        g.entities[0].def=&wall;g.entities[1].def=&player;
        canvas=(Canvas){480,1696,0,64};
        Entity_t *e=NULL;
"""+ "\n".join(init)+r"""
        assert(e&&g.entityDb[871]==e&&g.entityDb[903]==NULL);
        e->doomRpg=&root;e->monster=&m;e->info|=0x40000;
        m.x=480;m.y=1760;m.frameTime=9;
        return e;
}
int main(void) {
    for(closeByte=37;closeByte<=38;++closeByte) {
        Entity_t *e=setup();
        const int before=closeByte==37?0:0x800000;
        e->info|=before;m.x=480;m.y=1760;m.frameTime=9;
        root.random.randTable[0]=84;root.random.randTable[1]=217;
        root.random.randTable[2]=(byte)closeByte;root.random.randTable[3]=2;
        Entity_aiThink(e);
        assert(goalCalls==1&&traceCalls>0&&root.random.nextRand==4);
        assert((e->info&0x800000)==(before^0x800000)&&!m.target);
        assert(m.frameTime==0&&g.interpolatingMonsters&&e->visitOrderCount==1&&e->visitOrder[0]==1);
        assert(m.x==480&&m.y==1824&&e->linkIndex==903&&g.entityDb[903]==e&&g.entityDb[871]==NULL);
        assert(render.mapSprites[129].x==480&&render.mapSprites[129].y==1760);
        printf("[SUBTYPE10-MOVE-SOURCE] PASS map=3 sprite=129 spawn=839 source=871 dest=903 close=%d rng=4 tie=2 mask=fb87 scope=original-initial-local\n",closeByte);
    }
    diagonal=1;
    const int spawns[]={"""+ ",".join(map(str,spawns))+r"""};
    const int step[4][2]={{64,0},{0,-64},{-64,0},{0,64}};
    const int pinned[][7]={"""+ ",".join("{"+",".join(map(str,row))+"}" for row in pinned)+r"""};
    unsigned tested=0,moved=0,blocked=0,pinnedSeen=0;
    for(unsigned i=0;i<sizeof(spawns)/sizeof(spawns[0]);++i){
        for(unsigned direction=0;direction<4;++direction){
            const int t=spawns[i], px=(t%32)*64+32,py=(t/32)*64+32;
            const int tx=px+step[direction][0],ty=py+step[direction][1];
            if(tx<0||tx>=2048||ty<0||ty>=2048)continue;
            int dest=-1,visits=-1,choice=-1;
            for(int alt=0;alt<2;++alt){
                Entity_t *e=setup();
                canvas=(Canvas){px,py,step[direction][0],step[direction][1]};
                const int before=alt?0x800000:0;
                e->info|=before;
                root.random.randTable[0]=84;
                root.random.randTable[1]=2;
                Entity_aiThink(e);
                assert(goalCalls==1&&attackTraceCalls==0&&traceCalls>0);
                assert((e->info&0x800000)==(before^0x800000)&&!m.target);
                const int didMove=e->visitOrderCount!=0;
                assert(root.random.nextRand==(didMove?2:1));
                assert(g.interpolatingMonsters==didMove);
                const int actual=(m.y>>6)*32+(m.x>>6);
                if(didMove){
                    assert(abs(m.x-480)+abs(m.y-1760)==64);
                    assert(actual!=t&&e->linkIndex==actual&&g.entityDb[actual]==e);
                    assert(g.entityDb[871]==NULL&&m.frameTime==0);
                }else{
                    assert(actual==871&&g.entityDb[871]==e&&m.frameTime==9);
                }
                assert(render.mapSprites[129].x==480&&render.mapSprites[129].y==1760);
                const int selected=didMove?e->visitOrder[2%e->visitOrderCount]:-1;
                if(!alt){dest=actual;visits=e->visitOrderCount;choice=selected;}
                else assert(dest==actual&&visits==e->visitOrderCount&&choice==selected);
            }
            for(unsigned k=0;k<sizeof(pinned)/sizeof(pinned[0]);++k){
                if(pinned[k][0]==t&&pinned[k][1]==(int)(direction*64U)){
                    assert(tx==pinned[k][2]&&ty==pinned[k][3]&&dest==pinned[k][4]&&visits==pinned[k][5]&&choice==pinned[k][6]);
                    ++pinnedSeen;
                }
            }
            ++tested;
            if(visits)++moved;else ++blocked;
            printf("[SUBTYPE10-DIAGONAL-SOURCE] PASS map=3 sprite=129 spawn=%d angle=%u source=871 target=%d,%d dest=%d visits=%d choice=%d rng=%d alternate=both scope=original-initial-local\n",
                   t,direction*64,tx,ty,dest,visits,choice,visits?2:1);
        }
    }
    assert(tested==44&&moved==44&&pinnedSeen==tested&&pinnedSeen==sizeof(pinned)/sizeof(pinned[0]));
    printf("[SUBTYPE10-DIAGONAL-CENSUS] PASS candidates=%u move=%u blocked=%u activation=unqualified\n",tested,moved,blocked);
    /* P2k: keep original PAK geometry and real trace/link/goal bodies.
       Inject ONLY explicit host-side dynamic occupancy on the two open exits.
       This is not a claim that the original fresh map contains these enemies. */
    unsigned blockedCases=0,openCases=0;
    for(unsigned occupiedMask=0;occupiedMask<4;++occupiedMask){
        for(unsigned alt=0;alt<2;++alt){
            Entity_t *e=setup();
            canvas=(Canvas){352,1632,64,0}; /* original spawn805/angle0 */
            e->info|=alt?0x800000:0;
            const int exits[2]={839,903};
            for(unsigned k=0;k<2;++k){
                if(!(occupiedMask&(1U<<k)))continue;
                const int slot=900+(int)k,t=exits[k];
                defs[slot]=(Def){1,1};
                g.entities[slot].def=&defs[slot];
                g.entities[slot].info=slot+1;
                render.mapSprites[slot]=(Sprite_t){(t%32)*64+32,(t/32)*64+32,20U};
                Game_linkEntity(&g,&g.entities[slot],t%32,t/32);
            }
            Entity_t *north=g.entityDb[839],*south=g.entityDb[903];
            root.random.randTable[0]=84;
            root.random.randTable[1]=2;
            Entity_aiThink(e);
            assert(goalCalls==1&&attackTraceCalls==0&&traceCalls>=4);
            assert((e->info&0x800000)==(alt?0:0x800000)&&!m.target);
            assert(render.mapSprites[129].x==480&&render.mapSprites[129].y==1760);
            if(occupiedMask==3U){
                assert(!e->visitOrderCount&&!g.interpolatingMonsters&&m.frameTime==9);
                assert(root.random.nextRand==1&&e->linkIndex==871&&g.entityDb[871]==e);
                assert(m.x==480&&m.y==1760&&g.entityDb[839]==north&&g.entityDb[903]==south);
                ++blockedCases;
            }else{
                const int dest=(occupiedMask&1U)?903:839;
                assert(e->visitOrderCount>0&&g.interpolatingMonsters&&m.frameTime==0);
                assert(root.random.nextRand==2&&e->linkIndex==dest&&g.entityDb[dest]==e);
                assert(m.x==480&&m.y==(dest==839?1696:1824)&&!g.entityDb[871]);
                if(occupiedMask&1U)assert(g.entityDb[839]==north);
                if(occupiedMask&2U)assert(g.entityDb[903]==south);
                ++openCases;
            }
            printf("[SUBTYPE10-BLOCKED-SOURCE] PASS map=3 sprite=129 spawn=805 angle=0 occupancy=%u alt=%u visits=%d dest=%d rng=%d interpolation=%d scope=original-C-controlled-dynamic-links\n",
                   occupiedMask,alt,e->visitOrderCount,e->linkIndex,root.random.nextRand,g.interpolatingMonsters);
        }
    }
    assert(blockedCases==2&&openCases==6);
    printf("[SUBTYPE10-BLOCKED-CENSUS] PASS blocked=%u open=%u source=original-PAK controlledOccupancy=yes publication=no\n",blockedCases,openCases);
    return 0;
}
""")
    with tempfile.TemporaryDirectory(prefix="subtype10-move-source-") as directory:
        p=Path(directory)
        (p/"oracle.c").write_text("\n".join(body),encoding="utf-8")
        exe=p/"oracle"
        subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",str(p/"oracle.c"),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)


if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--pak",type=Path,required=True)
    raw=p.parse_args().pak.read_bytes()
    verify(raw)
    verify_movement(raw)
