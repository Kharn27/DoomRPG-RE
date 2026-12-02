#!/usr/bin/env python3
"""Read-only P3 control-flow witness extraction from the verified original PAK."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct
import zlib

PACK_SHA = 'cd60f352962531cda0c3b6ffc08a0e02bb5d4a028ac5ab957f063b9c43952464'
MAPS = ('intro', 'level01', 'level02', 'level03', 'level04', 'level05',
        'level06', 'level07', 'junction', 'junction_destroyed', 'items', 'reactor', 'endgame')
# A0 verified corpus: CRC, event count, bytecode count, catalogue order.
PROOF = (
    (0x623f34e4,93,265), (0xf60dfb2b,84,210), (0xf39f0256,75,232),
    (0x08b56a9e,97,254), (0x14e47619,84,265), (0x58fbefae,99,364),
    (0x867c5466,134,388), (0x2ab2d682,73,290), (0x4a2c5800,66,319),
    (0x04cf8f8a,63,245), (0x548142ea,0,0), (0x982c391d,38,270), (0x39999137,0,0))
FLOW = {1:'GOTO', 3:'TRIGGER', 38:'ACTIVE_PORTAL'}
FACING = {0:0x20000000, 64:0x10000000, 128:0x80000000, 192:0x40000000}
KEY_FLAG = {0:0, 1:0x2000, 2:0x1000, 4:0x4000, 8:0x8000}
HEADER, ENTRY = struct.Struct('<8sIIII'), struct.Struct('<IIIII')


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def name_hash(name):
    value = 0x811c9dc5
    for byte in name.lower().lstrip('/').encode('ascii'):
        value = ((value ^ byte) * 0x01000193) & 0xffffffff
    return value


def parse_pack(raw):
    require(len(raw) >= HEADER.size, 'PAK header truncated')
    magic, version, count, index, data = HEADER.unpack_from(raw)
    require(magic == b'DRPGESP2' and version == 2 and index == HEADER.size and
            data == index + count * ENTRY.size and data <= len(raw), 'PAK layout')
    entries, spans, last = {}, [], 0
    for i in range(count):
        h, off, size, crc, flags = ENTRY.unpack_from(raw, index + i * ENTRY.size)
        require(h > last and flags in (0,1) and not (flags and size) and
                data <= off <= len(raw) and size <= len(raw)-off, 'PAK index record')
        payload = raw[off:off+size]
        require(zlib.crc32(payload) == crc, 'PAK entry CRC')
        entries[h] = (crc, flags, payload)
        if size:
            spans.append((off, off+size))
        last = h
    spans.sort()
    require(all(a[1] <= b[0] for a,b in zip(spans,spans[1:])), 'PAK payload overlap')
    return entries


class Cursor:
    def __init__(self, data):
        self.data, self.pos = data, 0

    def take(self, n):
        require(0 <= n <= len(self.data)-self.pos, 'BSP truncated')
        start = self.pos
        self.pos += n
        return self.data[start:self.pos]

    def u16(self):
        return struct.unpack('<H', self.take(2))[0]

    def records(self, width):
        return [self.take(width) for _ in range(self.u16())]


def parse_bsp(data):
    cur = Cursor(data)
    cur.take(33)
    cur.records(10)
    lines = cur.records(10)
    sprites = cur.records(5)
    raw_events = cur.records(4)
    codes = [struct.unpack('<BII', b) for b in cur.records(9)]
    for _ in range(cur.u16()):
        cur.take(cur.u16())  # intentionally omit commercial text
    cur.take(256 + 2048)
    require(cur.pos == len(data), 'BSP trailing bytes')
    events, linked, last = [], set(), -1
    for index, b in enumerate(raw_events):
        value = struct.unpack('<I', b)[0]
        tile, first, count = value & 1023, (value >> 10) & 511, (value >> 19) & 63
        require(tile > last and first+count <= len(codes), 'BSP event tile/window')
        last = tile
        commands = []
        for g in range(first, first+count):
            require(g not in linked, 'BSP multiply linked command')
            linked.add(g)
            op, a1, a2 = codes[g]
            commands.append(dict(global_index=g, offset=g-first, opcode=op, arg1=a1, arg2=a2))
        events.append(dict(index=index, tile=tile, first=first, state=(value>>25)&15,
                           flags=(value>>29)&7, commands=commands))
    require(linked == set(range(len(codes))), 'BSP unlinked commands')
    return events, sprites, lines


def entity_defs(data):
    cur = Cursor(data)
    count = cur.u16()
    require(0 < count <= 1024, 'entity definition count')
    defs = {}
    for _ in range(count):
        record = cur.take(24)
        key = struct.unpack_from('<H', record)[0]
        if key < 1024:
            defs.setdefault(key, (record[2], record[3]&15))
    require(cur.pos == len(data), 'entity definition length')
    return defs


def portal_candidates(sprites, lines, defs):
    result = []
    for i, raw in enumerate(sprites):
        info = raw[2] | raw[3]<<16 | raw[4]<<24
        key = (info&511) + (305 if info&0x40000 else 0)
        if not info&0x1000000 and defs.get(key) == (12,4):
            result.append(dict(kind='sprite', index=i, raw=raw.hex(), definition=key))
    for i, raw in enumerate(lines):
        key = 305 + struct.unpack_from('<H', raw, 4)[0]
        if defs.get(key) == (12,4):
            result.append(dict(kind='line', index=i, raw=raw.hex(), definition=key))
    return result


def eligible(event, state, keys, flags):
    # Game_runEvent freezes the state mask at entry; key priority red/blue/green/yellow.
    if event['flags']&1 and flags&0x400:
        return []
    for k in (8,4,1,2):
        if keys&k:
            flags |= KEY_FLAG[k]
            break
    state_mask = (0x10000 << (state-1)) if state else 0
    return [c['offset'] for c in event['commands'] if
            (bool(c['arg2']&state_mask) if state else not c['arg2']&0x1ff0000) and
            ((c['arg2']&0xf000) in (0, flags&0xf000)) and flags&c['arg2']]


def target_matrix(target, flags):
    if target is None:
        return []
    groups = {}
    for state in range(16):
        for keys in KEY_FLAG:
            offsets = tuple(eligible(target,state,keys,flags))
            groups.setdefault(offsets, []).append([state,keys])
    return [dict(offsets=list(offsets), state_key_pairs=pairs) for offsets,pairs in groups.items()]


def witnesses(events, sprites, lines, defs):
    by_tile = {e['tile']:e for e in events}
    result = []
    for e in events:
        for c in e['commands']:
            op, arg = c['opcode'], c['arg1']
            if op not in FLOW:
                continue
            item = dict(kind=FLOW[op], source=e, command=c)
            if op in (1,3):
                x,y = arg&255, (arg>>8)&255
                valid = x<32 and y<32
                target = by_tile.get(y*32+x) if valid else None
                angle = (arg>>16)&255
                flags = 0x100 if op==3 else 0x40f | FACING.get(angle,0)
                item.update(x=x,y=y,valid_tile=valid,target=target, target_run_flags=flags,
                            target_static_matrix=target_matrix(target,flags))
                if op==1:
                    item.update(angle=angle, cardinal=angle in FACING,
                                dest_center=[x*64+32,y*64+32], movement_flags=[240,15])
            else:
                item['initial_portal_candidates'] = portal_candidates(sprites,lines,defs)
            result.append(item)
    return result


def report(raw):
    require(hashlib.sha256(raw).hexdigest()==PACK_SHA, 'original PAK SHA256 mismatch')
    entries = parse_pack(raw)
    require(len(entries)==241, 'original PAK entry count')
    _, flags, payload = entries[name_hash('entities.db')]
    require(flags==0, 'entities.db is directory')
    defs = entity_defs(payload)
    maps, counts = [], Counter()
    for i,(name,proof) in enumerate(zip(MAPS,PROOF),1):
        crc, flags, payload = entries[name_hash(name+'.bsp')]
        events,sprites,lines = parse_bsp(payload)
        require(flags==0 and (crc,len(events),sum(len(e['commands']) for e in events))==proof,
                'original BSP proof mismatch: '+name)
        if i == 12:
            entry = next(e for e in events if e['tile'] == 229)
            require((entry['index'], entry['first'], entry['state'], entry['flags']) ==
                    (4, 82, 0, 0), 'Reactor original entry identity')
            require([(c['opcode'], c['arg1'], c['arg2']) for c in entry['commands']] ==
                    [(24, 1, 0x10000000), (24, 2, 0xe0000000), (24, 2, 0xf0)],
                    'Reactor original entry commands')
            require(eligible(entry, 0, 0, 0x4000040f) ==
                    eligible(entry, 0, 0, 0x40000400) == [1],
                    'Reactor entry and finishRotation selection')
            cur = Cursor(payload)
            cur.take(33)
            for width in (10, 10, 5, 4, 9):
                cur.records(width)
            require(cur.u16() >= 3, 'Reactor string count')
            for _ in range(2):
                cur.take(cur.u16())
            require(cur.u16() == 0, 'Reactor FORCE_MESSAGE clear string')
        cases = witnesses(events,sprites,lines,defs)
        counts.update((i,c['command']['opcode']) for c in cases)
        maps.append(dict(map_id=i,resource=name+'.bsp',crc32=f'{crc:08x}',witnesses=cases))
    require(counts[8,1]==15 and counts[12,1]==45 and counts[7,3]==2 and counts[8,3]>0 and
            counts[12,38]==1 and all((op==1 and mid in (8,12)) or (op==3 and mid in (7,8)) or
            (op==38 and mid==12) for mid,op in counts), 'A0 rare opcode census mismatch')
    return dict(schema='GAME-COMPLETE-SCRIPT-P3/1', pak_sha256=PACK_SHA, entries=len(entries),
                counts=[dict(map_id=m,opcode=o,count=n) for (m,o),n in sorted(counts.items())],
                maps=maps, note='Static candidates only: no reachability, pauses, removed bits, '
                'prior mutations, actual GOTO completion, or portal spawning simulated.')


def self_test():
    def u16(x): return struct.pack('<H',x)
    def event(tile,first,n,state=0,flags=0):
        return struct.pack('<I',tile | first<<10 | n<<19 | state<<25 | flags<<29)
    def code(op,a1,a2): return struct.pack('<BII',op,a1,a2)
    def bsp(second):
        return (bytes(33)+u16(0)*3+u16(2)+event(1,0,2)+second+u16(3)+
                code(3,2,0x100)+code(1,2|(64<<16),0x100)+code(38,0,0x100)+
                u16(0)+bytes(2304))
    data = bsp(event(2,2,1))
    events,sprites,lines = parse_bsp(data)
    w = witnesses(events,sprites,lines,{})
    assert len(w)==3 and w[0]['target']['index']==1 and w[0]['target_run_flags']==0x100
    assert w[1]['dest_center']==[160,32] and w[1]['target_run_flags']==0x1000040f
    assert eligible(events[1],0,0,0x100)==[0] and eligible(events[1],1,0,0x100)==[]
    e = dict(flags=0,commands=[dict(offset=0,arg2=0x10000|0x8000|0x100)])
    assert eligible(e,1,15,0x100)==[0] and eligible(e,1,7,0x100)==[]
    e['flags']=1
    assert eligible(e,1,15,0x500)==[]
    assert portal_candidates([bytes([0,0,9,0,0]),bytes([0,0,9,0,1])],[],{9:(12,4)}) == [
        dict(kind='sprite',index=0,raw='0000090000',definition=9)]
    def reject(fn,arg):
        try: fn(arg)
        except ValueError: return
        raise AssertionError('malformed input accepted')
    reject(parse_bsp,data[:-1]); reject(parse_bsp,bsp(event(2,1,2)))
    reject(parse_bsp,bsp(event(2,3,1))); reject(parse_bsp,data+b'!')
    payload=b'abc'; start=HEADER.size+ENTRY.size
    pack=HEADER.pack(b'DRPGESP2',2,1,HEADER.size,start)+ENTRY.pack(1,start,3,zlib.crc32(payload),0)+payload
    assert parse_pack(pack)[1][2]==payload
    reject(parse_pack,pack[:-1]+b'd'); reject(parse_pack,pack[:-1]); reject(report,pack)
    print('[GC-SCRIPT-P3-INVENTORY] PASS synthetic operand, filter, linkage, CRC and identity guards')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pak',type=Path)
    parser.add_argument('--output',type=Path)
    parser.add_argument('--self-test',action='store_true')
    args=parser.parse_args()
    if args.self_test:
        self_test()
        return
    if not args.pak or not args.output or args.pak.resolve()==args.output.resolve():
        parser.error('distinct --pak and --output required')
    result=report(args.pak.read_bytes())
    with args.output.open('x',encoding='utf-8') as out:
        json.dump(result,out,indent=2)
        out.write('\n')
    print('[GC-SCRIPT-P3-INVENTORY] VERIFIED',json.dumps(result['counts']))


if __name__=='__main__':
    main()
