#!/usr/bin/env python3
"""P0e-b2: real historical codec + native file-shape validators.

Synthetic canonical fixtures, independent CRC/FNV construction, actual reader.
No resident map, catalog resolution, filesystem or CYD qualification.
"""
from pathlib import Path
import re
import subprocess
import tempfile
from save_read_classification_host import ROOT, SOURCE, TYPES, BODY, PRE, LEAVES
import save_load_restore_owner_host as restore_owner

def body(source, name):
    # Match the definition, never an invocation or forward declaration.
    m = re.search(r"^(?:(?:static|inline) )?(?:int|uint8_t|uint16_t|uint32_t|bool) "
                  + re.escape(name) + r"\([^;{}]*\)\s*\{", source, re.M)
    assert m, name
    start = m.start()
    depth = 1
    end = m.end()
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return source[start:end]

def read(name):
    return (ROOT / "src" / (name + ".c")).read_text(encoding="utf-8")

# Isolated actual C leaf functions retain C linkage and private helpers.
# The crate file validator intentionally defers catalog resolution.
OWNERS = [
    ("esp_map_line_checkpoint", ["esp_map_line_checkpoint.h"], "",
     ["bitsetShapeValid", "EspMapLineCheckpoint_shapeValid"]),
    ("esp_native_gameplay_crate_state", ["esp_native_gameplay_crate_state.h"],
     "static int targetTileForCode(uint8_t c, uint16_t* p) {(void)c;(void)p;abort();}\n",
     ["crateSnapshotFNV", "snapshotShapeValidInternal",
      "EspNativeGameplayCrateState_snapshotFileShapeValid"]),
    ("esp_native_gameplay_monster_state", ["esp_native_gameplay_monster_state.h"],
     "#define ENTITY_SUBTYPE_COUNT 14U\n",
     ["p1Health", "p1MaxHealth", "p1Armor", "p1MaxArmor", "fnvByte", "fnv16", "fnv32",
      "snapshotRecordsFNV", "EspNativeGameplayMonsterState_snapshotShapeValid"]),
    ("esp_map_sprite_topology", ["esp_map_sprite_topology.h"], "",
     ["hashByte", "monsterSnapshotFNV", "EspMapSpriteTopology_monsterSnapshotShapeValid"]),
    ("esp_native_gameplay_monster_position", ["esp_native_gameplay_monster_position.h"],
     "#define POSITION_TILE_SIZE 64\n#define POSITION_TILE_CENTER 32\n"
     "#define POSITION_MAP_WIDTH 32U\n#define POSITION_MAP_MAX_CENTER 2016U\n",
     ["fnvByte", "fnv16", "snapshotRecordsFNV", "centeredCoordinate", "tileIndexFor",
      "EspNativeGameplayMonsterPosition_snapshotShapeValid"]),
    ("esp_native_gameplay_monster_activation_gate", ["esp_native_gameplay_monster_activation.h"],
     "#define MONSTER_ACTIVATION_MAX_SPRITES ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES\n"
     "#define MONSTER_ACTIVATION_BYTES ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_BYTES\n"
     "#define MONSTER_ACTIVATION_MAX_ORDER ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER\n",
     ["activationSnapshotFNV", "EspNativeGameplayMonsterActivation_snapshotShapeValid"]),
    ("esp_native_gameplay_monster_drop", ["esp_native_gameplay_monster_drop.h",
                                         "esp_entity_def_type_catalog.h"], "",
     ["pickupCode", "fnvByte", "fnv16", "fnv32", "snapshotFNV", "recordZero",
      "worldCoordinate", "dogCorpseRecordValid", "EspNativeGameplayMonsterDrop_snapshotShapeValid"]),
    ("esp_map_catalog", ["esp_map_catalog.h"], "", ["EspMapCatalog_isValidId"]),
]

# Real save-local functions: only read-side validators plus their dependencies.
MAGIC = SOURCE[SOURCE.index("constexpr uint8_t kMagicV1[8]"):
               SOURCE.index("constexpr uint8_t kFamiliarAmmoType")]
CODEC = (body(SOURCE, "fnv1aBytes") + "\n"
         + SOURCE[SOURCE.index("uint32_t recordCrcBytes("):SOURCE.index("bool recordCurrentValid(")])
# Exclude write-only functions that require live crate catalog resolution.
for name in ("recordV6Valid", "recordV7Valid", "recordV8Valid"):
    CODEC = CODEC.replace(body(CODEC, name), "")
STORAGE = LEAVES[:LEAVES.index("static bool check(")]
STORAGE = STORAGE.replace("present = true, reject = false, failAlloc", "present = true, failAlloc")
STORAGE = STORAGE.replace(", validations = 0", "")

FIXTURE = r'''
static constexpr uint32_t arena = 0x12345678U;
static const size_t lengths[] = {0,132,276,808,1212,1356,1532,1936,3548,5444,5460,5604,5604};
static const uint8_t* magic[] = {nullptr,kMagicV1,kMagicV2,kMagicV3,kMagicV4,kMagicV5,kMagicV6,
                                kMagicV7,kMagicV8,kMagicV9,kMagicV10,kMagicV11,kMagicV12};
static uint32_t independentFNV(const uint8_t* bytes, size_t count) {
    uint32_t h=2166136261U;
    while(count--) { h ^= *bytes++; h *= 16777619U; }
    return h;
}
// Table-driven CRC, independent of production's per-bit stream functions.
static uint32_t independentCRC(const std::vector<uint8_t>& bytes) {
    uint32_t table[256];
    for (unsigned i=0;i<256;++i) {
        uint32_t x=i;
        for(unsigned j=0;j<8;++j) x=(x&1U)?(x>>1)^0xedb88320U:x>>1;
        table[i]=x;
    }
    uint32_t crc=0xffffffffU;
    for(size_t i=0;i<bytes.size();++i) {
        const uint8_t b=(i>=12 && i<16)?0:bytes[i];
        crc=(crc>>8)^table[(crc^b)&255U];
    }
    return ~crc;
}
static void seal() {
    uint32_t crc=independentCRC(disk);
    assert(crc!=0);
    std::memcpy(disk.data()+12,&crc,4);
}
template<class T> static void append(const T& value) {
    const auto* p=reinterpret_cast<const uint8_t*>(&value);
    disk.insert(disk.end(),p,p+sizeof(value));
}
template<class T> static void set(size_t off,T value) {
    assert(off+sizeof(T)<=disk.size());
    std::memcpy(disk.data()+off,&value,sizeof(value));
}
static uint32_t dropHash(bool known) {
    std::vector<uint8_t> bytes={0x78,0x56,0x34,0x12,0,0,0,0,0};
    bytes.resize(9+128,0);
    if(known) {bytes.push_back(1);bytes.push_back(0);bytes.push_back(0);}
    return independentFNV(bytes.data(),bytes.size());
}
static void fixture(unsigned v,bool known=false) {
    version=v; disk.clear();
    present=true; failAlloc=changedSize=failSeek=false;
    opens=reads=failOpen=failRead=shortBytes=0;
    NativeSaveRecordV5 p{};
    auto& c=p.core;
    std::memcpy(c.magic,magic[v],8); c.version=v;c.recordBytes=lengths[v];
    c.sourceBytes=123;c.sourceCrc32=456;c.runtimeFNV1a=arena;c.playerFNV1a=789;
    c.targetMapId=c.gameplayLoadMapId=1;c.loadType=ESP_PLAYER_SPAWN_LOAD_FRESH_MAP;
    c.player.active=1;c.player.level=1;
    auto& q=c.view;
    q.active=q.spawnApplied=1;q.targetMapId=q.gameplayLoadMapId=1;q.loadType=c.loadType;
    q.viewX=q.destX=32;q.viewY=q.destY=96;
    q.viewZ=ESP_PLAYER_SPAWN_VIEW_Z;q.viewZOld=ESP_PLAYER_SPAWN_VIEW_Z_OLD;
    auto& res=p.resources;
    res.sourceArenaFNV1a=arena;res.targetMapId=1;res.spriteCount=9;res.consumedBytes=2;
    res.consumedCount=1;res.consumedBits[0]=1;
    auto& script=p.script;
    script.sourceArenaFNV1a=arena;script.eventCount=3;script.byteCodeCount=9;
    script.eventStateBytes=2;script.removedCommandBytes=2;script.storageBytes=4;
    script.storage[0]=0x21;script.storage[1]=3;script.storage[2]=1;
    auto& line=p.lines;
    line.sourceArenaFNV1a=arena;line.lineCount=9;line.bitsetBytes=2;line.openBits[0]=2;
    auto& rm=p.actionRemoved;
    rm.sourceArenaFNV1a=arena;rm.targetMapId=1;rm.spriteCount=9;rm.removedBytes=2;
    rm.removedBits[0]=4;rm.removedCount=1;
    rm.stateFNV1a=independentFNV(rm.removedBits,2);
    const auto* base=reinterpret_cast<const uint8_t*>(&p);
    disk.insert(disk.end(),base,base+lengths[std::min(v,5U)]);
    if(v>=6) {
        EspNativeGameplayCrateTransformSnapshot crates{};
        crates.sourceArenaFNV1a=arena;crates.targetMapId=1;crates.spriteCount=9;
        crates.transformedBytes=2;crates.transformedCount=1;crates.transformedBits[0]=8;
        crates.defCodes[0]=1;
        const uint8_t bits[]={8,0,1};crates.stateFNV1a=independentFNV(bits,3);
        append(crates);
    }
    if(v>=7) {
        EspMapAutomapSnapshot a{};
        a.sourceArenaFNV1a=arena;a.lineCount=a.spriteCount=9;
        a.lineBitsetBytes=a.spriteBitsetBytes=2;a.lineBits[0]=1;a.lineRevealedCount=1;
        append(a);
    }
    if(v>=8) {
        NativeSaveRecordV9Tail t{};
        t.monsters.sourceArenaFNV1a=arena;
        t.monsters.recordBytes=sizeof(EspNativeGameplayMonsterRecord);
        t.monsters.stateFNV1a=2166136261U;
        t.monsterPositions.sourceArenaFNV1a=arena;
        t.monsterPositions.recordBytes=sizeof(EspNativeGameplayMonsterPositionRecord);
        t.monsterPositions.stateFNV1a=2166136261U;
        t.monsterTopology.sourceArenaFNV1a=arena;
        t.monsterTopology.recordBytes=sizeof(EspMapSpriteTopologyMonsterRecord);
        const uint8_t zeros[131]={};
        t.monsterTopology.stateFNV1a=independentFNV(zeros,2);
        t.monsterActivation.sourceArenaFNV1a=arena;
        t.monsterActivation.stateFNV1a=independentFNV(zeros,131);
        if(v==8)append(t.monsters);else append(t);
    }
    if(v>=10) {
        EspPlayerLevelProgress pgr{};pgr.targetMapId=1;
        if(known)pgr.reserved[1]=0x80;
        append(pgr);
    }
    if(v>=11) {
        EspNativeGameplayMonsterDropSnapshot drops{};
        drops.sourceArenaFNV1a=arena;
        if(known)drops.reserved[0]=1;
        drops.stateFNV1a=dropHash(known);append(drops);
    }
    assert(disk.size()==lengths[v]);seal();
}
static State run() {
    LoadedSaveRecord loaded{};
    auto state=readRecordPathState("synthetic",&loaded);
    assert(handles==0&&allocations==0);
    if(state==State::Valid) {
        assert(loaded.core.version==version&&loaded.fileBytes==disk.size());
        assert(loaded.hasMonsterDrops==(version>=11));
    }
    return state;
}

static void bytesAppend(std::vector<uint8_t>& out, const void* p, size_t n) {
    const auto* b=static_cast<const uint8_t*>(p);
    out.insert(out.end(),b,b+n);
}
static void le16(std::vector<uint8_t>& out,uint16_t v) {
    out.push_back(static_cast<uint8_t>(v));out.push_back(static_cast<uint8_t>(v>>8));
}
static void le32(std::vector<uint8_t>& out,uint32_t v) {
    le16(out,static_cast<uint16_t>(v));le16(out,static_cast<uint16_t>(v>>16));
}
static void rehashSpatial(NativeSaveRecordV9Tail& t) {
    auto& m=t.monsters;
    m.stateFNV1a=independentFNV(reinterpret_cast<const uint8_t*>(m.records),
                               m.count*sizeof(m.records[0]));
    auto& p=t.monsterPositions;
    p.stateFNV1a=independentFNV(reinterpret_cast<const uint8_t*>(p.records),
                               p.count*sizeof(p.records[0]));
    auto& top=t.monsterTopology;
    std::vector<uint8_t> b;
    for(unsigned i=0;i<top.count;++i) {
        const auto& row=top.records[i];
        le16(b,row.spriteIndex);le16(b,row.linkState);le16(b,row.linkOrder);
        b.push_back(row.visualState);
    }
    le16(b,top.nextLinkOrder);
    top.stateFNV1a=independentFNV(b.data(),b.size());
    auto& a=t.monsterActivation;
    b.clear();bytesAppend(b,a.activeBits,sizeof(a.activeBits));
    for(unsigned i=0;i<a.activeOrderCount;++i)le16(b,a.activeOrder[i]);
    le16(b,a.activatedCount);b.push_back(a.activeOrderCount);
    a.stateFNV1a=independentFNV(b.data(),b.size());
}
static void activationOrder(EspNativeGameplayMonsterActivationSnapshot& a,
                            const std::vector<uint16_t>& order) {
    assert(order.size()<=64);
    std::memset(a.activeOrder,0,sizeof(a.activeOrder));
    std::memset(a.activeBits,0,sizeof(a.activeBits));
    a.activatedCount=a.activeOrderCount=static_cast<uint8_t>(order.size());
    for(unsigned i=0;i<order.size();++i) {
        assert(order[i]<1024);
        a.activeOrder[i]=order[i];
        a.activeBits[order[i]>>3]|=static_cast<uint8_t>(1U<<(order[i]&7));
    }
}
static NativeSaveRecordV9Tail populated(bool human,bool rawDeadAlive) {
    NativeSaveRecordV9Tail t{};
    auto& m=t.monsters;auto& p=t.monsterPositions;
    auto& top=t.monsterTopology;auto& a=t.monsterActivation;
    m.sourceArenaFNV1a=p.sourceArenaFNV1a=top.sourceArenaFNV1a=a.sourceArenaFNV1a=arena;
    m.recordBytes=sizeof(m.records[0]);p.recordBytes=sizeof(p.records[0]);
    top.recordBytes=sizeof(top.records[0]);m.count=p.count=3;
    m.records[0]={0x00003020U,0x11223344U,4,50,1,1,0,1};
    m.records[1]={0x00003000U,0x55667788U,5,51,2,2,1,0};
    m.records[2]={0x00004040U,0x01020304U,6,52,10,10,0,1};
    p.records[0]={4,34,160,96}; // committed moved tile
    p.records[1]={5,35,224,96}; // dead monster retains last position
    p.records[2]={6,67,224,160}; // initially hidden/unlinked
    constexpr uint16_t exists=ESP_MAP_SPRITE_TOPOLOGY_EXISTS;
    constexpr uint16_t entity=ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT;
    constexpr uint16_t alive=ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    constexpr uint16_t linked=ESP_MAP_SPRITE_TOPOLOGY_LINKED;
    top.nextLinkOrder=24;
    top.records[0]={4,uint16_t(exists|entity|alive|linked|34),24,0,0};
    top.records[1]={5,uint16_t(exists|entity|linked|35|(rawDeadAlive?alive:0)),9,2,0};
    top.records[2]={6,uint16_t(exists|entity|alive),0,0x80,0};
    top.count=3;
    if(human)top.records[top.count++]={7,uint16_t(exists|entity|0x4000),0,2,0};
    top.records[top.count++]={8,uint16_t(exists|entity|alive|linked|70),12,0,0};
    activationOrder(a,{5,4}); // cumulative includes dead member, not sprite order
    rehashSpatial(t);
    return t;
}
static void assertSpatialLeaves(const NativeSaveRecordV9Tail& t) {
    assert(EspNativeGameplayMonsterState_snapshotShapeValid(&t.monsters,arena));
    assert(EspMapSpriteTopology_monsterSnapshotShapeValid(&t.monsterTopology,arena));
    assert(EspNativeGameplayMonsterPosition_snapshotShapeValid(&t.monsterPositions,arena));
    assert(EspNativeGameplayMonsterActivation_snapshotShapeValid(&t.monsterActivation,arena));
}
static void putSpatial(const NativeSaveRecordV9Tail& t) {
    assert(version>=8);
    if(version==8)set(1936,t.monsters);else set(1936,t);
    seal();
}
static void rehashDrops(EspNativeGameplayMonsterDropSnapshot& d) {
    std::vector<uint8_t> b;
    le32(b,d.sourceArenaFNV1a);le32(b,d.spawnSerial);b.push_back(d.nextSlot);
    bytesAppend(b,d.records,sizeof(d.records));
    if(d.reserved[0]||d.reserved[1]||d.reserved[2])
        bytesAppend(b,d.reserved,sizeof(d.reserved));
    d.stateFNV1a=independentFNV(b.data(),b.size());
}
static EspNativeGameplayMonsterDropSnapshot rotating(uint32_t serial,bool known) {
    EspNativeGameplayMonsterDropSnapshot d{};
    d.sourceArenaFNV1a=arena;d.spawnSerial=serial;d.nextSlot=serial%8;
    for(unsigned i=0;i<8;++i) {
        if(serial<i+1)continue;
        // Independent expected sequence: last order congruent to slot+1.
        const uint32_t order=serial-((serial-i-1)%8);
        d.records[i]={order,uint16_t(34+i),50,uint16_t(160+64*i),96,3,1,1,
                      uint8_t(i==0)};
        if(i==1) {
            d.records[i].type=ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE;
            d.records[i].subtype=21;d.records[i].defTile=21;
        }
    }
    if(known)d.reserved[0]=serial>=2?3:1;
    rehashDrops(d);
    return d;
}
static void putDrops(const EspNativeGameplayMonsterDropSnapshot& d) {
    assert(version>=11);set(5460,d);seal();
}
static void populatedCampaign() {
    unsigned valid=0,cross=0,local=0,ring=0;
    for(unsigned v=8;v<=12;++v) {
        for(bool human:{false,true})for(bool raw:{false,true}) {
            fixture(v);
            auto t=populated(human,raw);assertSpatialLeaves(t);
            putSpatial(t);assert(run()==State::Valid);++valid;
        }
    }
    // Each cross-owner negative is locally valid with recomputed owner hashes.
    // The full record CRC is also correct. Only composition must reject.
    for(unsigned v=9;v<=12;++v) {
        fixture(v);
        const auto base=populated(true,true);
        for(unsigned mutation=0;mutation<5;++mutation) {
            auto t=base;
            switch(mutation) {
            case 0: t.monsterPositions.records[2].spriteIndex=7;break;
            case 1: t.monsterPositions.records[0].worldX+=64;
                    ++t.monsterPositions.records[0].tileIndex;break;
            case 2: t.monsterTopology.records[0].linkState&=
                        uint16_t(~ESP_MAP_SPRITE_TOPOLOGY_ALIVE);break;
            case 3: activationOrder(t.monsterActivation,{5,8});break;
            case 4: t.monsterPositions.records[2]={};--t.monsterPositions.count;break;
            }
            rehashSpatial(t);assertSpatialLeaves(t);putSpatial(t);
            assert(run()==State::Invalid);++cross;
        }
        // Local malformed rows, recomputed hashes: sorted identity, order
        // witness, corpse encoding, HP and canonical unused record tail.
        for(unsigned mutation=0;mutation<5;++mutation) {
            auto t=base;
            switch(mutation) {
            case 0:t.monsters.records[1].spriteIndex=4;break;
            case 1:t.monsterTopology.records[0].linkOrder=25;break;
            case 2:t.monsterTopology.records[3].visualState=0;break;
            case 3:t.monsters.records[0].param1=0x00003031U;break;
            case 4:t.monsterPositions.records[3].spriteIndex=8;break;
            }
            rehashSpatial(t);putSpatial(t);assert(run()==State::Invalid);++local;
        }
    }
    for(unsigned v:{11U,12U})for(uint32_t serial:{0U,1U,7U,8U,9U,16U,19U,65535U}) {
        for(bool known:{false,true}) {
            if(v==11&&known)continue;
            fixture(v);putSpatial(populated(true,true));
            auto d=rotating(serial,known);
            assert(EspNativeGameplayMonsterDrop_snapshotShapeValid(&d,arena));
            putDrops(d);assert(run()==State::Valid);++ring;
        }
    }
    fixture(12);putSpatial(populated(true,true));
    const auto good=rotating(19,true);
    for(unsigned mutation=0;mutation<6;++mutation) {
        auto d=good;
        switch(mutation) {
        case 0:++d.nextSlot;break;
        case 1:--d.records[0].spawnOrder;break;
        case 2:d.records[1].taken=1;break;
        case 3:d.records[1].defTile=22;break;
        case 4:++d.records[2].worldX;break;
        case 5:d.reserved[0]=21;break;
        }
        rehashDrops(d);putDrops(d);assert(run()==State::Invalid);++local;
    }
    // Same-size V11 must still reject nonzero provenance even with a valid
    // populated drop leaf and correct record CRC.
    fixture(11);putSpatial(populated(true,true));putDrops(good);
    assert(EspNativeGameplayMonsterDrop_snapshotShapeValid(&good,arena));
    assert(run()==State::Invalid);++cross;
    assert(valid==20&&cross==21&&local==26&&ring==24);
    std::printf("PASS P0e-b2b populated=%u cross-owner=%u local=%u rotating=%u\n",
                valid,cross,local,ring);
}

static void publicationEnvelope() {
    unsigned known=0, refused=0, corrupt=0, transport=0;
    for(unsigned v=1;v<=12;++v) {
        fixture(v);assert(knownHistoricalEnvelope("checkpoint"));
        assert(handles==0&&allocations==0&&reads==1);++known;
        fixture(v);disk[16]^=1;
        assert(knownHistoricalEnvelope("checkpoint"));
        assert(run()==State::Invalid);++corrupt;
        fixture(v);disk[0]^=1;assert(!knownHistoricalEnvelope("checkpoint"));++refused;
        fixture(v);set<uint16_t>(8,13);assert(!knownHistoricalEnvelope("checkpoint"));++refused;
        fixture(v);set<uint16_t>(10,uint16_t(disk.size()-1));
        assert(!knownHistoricalEnvelope("checkpoint"));++refused;
        fixture(v);disk.push_back(0);assert(!knownHistoricalEnvelope("checkpoint"));++refused;
        fixture(v);disk.pop_back();assert(!knownHistoricalEnvelope("checkpoint"));++refused;
        fixture(v);failOpen=1;assert(!knownHistoricalEnvelope("checkpoint"));++transport;
        fixture(v);failRead=1;shortBytes=11;assert(!knownHistoricalEnvelope("checkpoint"));++transport;
        assert(handles==0&&allocations==0);
    }
    // A plausible future envelope with the exact current V12 length.
    fixture(12);disk[7]='3';set<uint16_t>(8,13);seal();
    assert(!knownHistoricalEnvelope("checkpoint"));++refused;
    fixture(12);disk.resize(12);set<uint16_t>(10,12);
    assert(!knownHistoricalEnvelope("checkpoint"));++refused;
    fixture(12);assert(!knownHistoricalEnvelope(nullptr));++transport;
    assert(known==12&&corrupt==12&&refused==62&&transport==25);
    std::printf("PASS P0e-c1 envelope known=%u corrupt=%u refused=%u transport=%u\n",
                known,corrupt,refused,transport);
}


// Real initial codec + independent reference FNV, controlled transport.
static bool bound(const LoadedSaveRecord& candidate, size_t off, size_t n,
                  uint32_t fnv) {
    std::vector<uint8_t> bytes(n);
    File f=SD.open("checkpoint",FILE_READ);
    const bool ok=readBoundSection(f,candidate.core,off,bytes.data(),n,fnv);
    if(f)f.close();
    assert(handles==0&&allocations==0);
    return ok;
}
static void boundCampaign() {
    unsigned clean=0, suffix=0, replaced=0, retainedHeader=0, transport=0;
    for(unsigned v=1;v<=12;++v) {
        fixture(v);
        LoadedSaveRecord candidate{};
        assert(readRecordPathState("checkpoint",&candidate)==State::Valid);
        assert(candidate.fileBytes==disk.size()&&candidate.core.version==v);
        const auto initial=disk;
        struct Section { size_t off,n;uint32_t hash; };
        const Section sections[]={
            {1356,v>=6?176U:0U,candidate.crateRawFNV},
            {1532,v>=7?404U:0U,candidate.automapRawFNV},
            {1936,v>=9?3508U:v==8?1612U:0U,candidate.monsterRawFNV},
            {5460,v>=11?144U:0U,candidate.dropsRawFNV}
        };
        for(unsigned i=0;i<4;++i) {
            const auto part=sections[i];
            if(!part.n) {assert(part.hash==0);continue;}
            disk=initial;
            assert(part.hash==independentFNV(disk.data()+part.off,part.n));
            assert(bound(candidate,part.off,part.n,part.hash));++clean;
            disk[part.off+part.n-1]^=1;
            assert(!bound(candidate,part.off,part.n,part.hash));++suffix;
            disk=initial;
            // Another valid same-size/version/map checkpoint, re-sealed.
            if(i==0) {
                EspNativeGameplayCrateTransformSnapshot c{};
                std::memcpy(&c,disk.data()+part.off,sizeof(c));
                c.transformedBits[0]=16;
                const uint8_t b[]={16,0,1};
                c.stateFNV1a=independentFNV(b,sizeof(b));
                set(part.off,c);seal();
            } else if(i==1) {
                EspMapAutomapSnapshot a{};
                std::memcpy(&a,disk.data()+part.off,sizeof(a));
                a.lineBits[0]=2;set(part.off,a);seal();
            } else if(i==2) {
                putSpatial(populated(true,true));
            } else {
                putDrops(rotating(1,false));
            }
            assert(disk.size()==initial.size()&&run()==State::Valid);
            assert(!bound(candidate,part.off,part.n,part.hash));++replaced;
            std::memcpy(disk.data(),initial.data(),16);
            assert(!bound(candidate,part.off,part.n,part.hash));++retainedHeader;
            disk=initial;
            failSeek=true;
            assert(!bound(candidate,part.off,part.n,part.hash));failSeek=false;++transport;
            failRead=reads+1;shortBytes=15;
            assert(!bound(candidate,part.off,part.n,part.hash));failRead=0;++transport;
            failRead=reads+2;shortBytes=static_cast<unsigned>(part.n-1);
            assert(!bound(candidate,part.off,part.n,part.hash));failRead=0;++transport;
            failOpen=opens+1;
            assert(!bound(candidate,part.off,part.n,part.hash));failOpen=0;++transport;
            disk.push_back(0);
            assert(!bound(candidate,part.off,part.n,part.hash));++transport;
        }
    }
    assert(clean==20&&suffix==20&&replaced==20&&retainedHeader==20&&transport==100);
    std::printf("PASS P0f-c bound clean=%u suffix=%u replaced=%u retained-header=%u transport=%u\n",
                clean,suffix,replaced,retainedHeader,transport);
}

int main() {
    publicationEnvelope();
    boundCampaign();
    unsigned crc=0,semantic=0,shape=0,unknown=0;
    for(unsigned v=1;v<=12;++v) {
        fixture(v);assert(run()==State::Valid);
        auto original=disk;
        // Every payload byte, including reserved and unused records, is covered.
        for(size_t off=16;off<disk.size();++off) {
            disk[off]^=1;assert(run()==State::Invalid);disk[off]^=1;++crc;
        }
        // Re-seal deliberately malformed records to test shape independently.
        for(size_t off : {size_t(0),size_t(8),size_t(10),size_t(35)}) {
            disk=original;disk[off]^=1;seal();assert(run()==State::Invalid);++semantic;
        }
        disk=original;disk.pop_back();assert(run()==State::Indeterminate);++unknown;
        disk=original;disk.push_back(0);assert(run()==State::Indeterminate);++unknown;
        disk=original;set<uint32_t>(12,0);assert(run()==State::Invalid);++shape;
    }
    fixture(12,true);assert(run()==State::Valid);
    fixture(11,true);assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint16_t>(offsetof(NativeSaveRecordV5,actionRemoved)+
        offsetof(EspNativeGameplayActionRemovedSnapshot,removedBytes),65535);
    set<uint16_t>(1356+offsetof(EspNativeGameplayCrateTransformSnapshot,transformedBytes),65535);
    seal();assert(run()==State::Invalid);++semantic; // previously unbounded cross-check
    fixture(12);set<uint8_t>(offsetof(NativeSaveRecordV5,resources)+
        offsetof(EspNativeGameplayPlayerResourcesSnapshot,consumedBits),0xff);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint8_t>(offsetof(NativeSaveRecordV5,script)+
        offsetof(EspMapScriptStateSnapshot,storage)+1,0xf3);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint8_t>(1356+offsetof(EspNativeGameplayCrateTransformSnapshot,defCodes),0xf1);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint8_t>(1532+offsetof(EspMapAutomapSnapshot,lineBits)+1,0x80);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint32_t>(1936+offsetof(NativeSaveRecordV9Tail,monsters)+
        offsetof(EspNativeGameplayMonsterStateSnapshot,sourceArenaFNV1a),0);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint8_t>(5444+offsetof(EspPlayerLevelProgress,complete),2);
    seal();assert(run()==State::Invalid);++semantic;
    fixture(12);set<uint8_t>(5460+offsetof(EspNativeGameplayMonsterDropSnapshot,nextSlot),1);
    seal();assert(run()==State::Invalid);++semantic;
    std::printf("PASS P0e-b2 versions=12 CRC-bytes=%u semantic=%u zero-CRC=%u lengths=%u known-v12=1\n",
                crc,semantic,shape,unknown);
    populatedCampaign();
}
'''

def main():
    # Static wiring complements (does not replace) the real byte-gate campaign.
    for name in ("readCrateSection","readAutomapSection","readMonsterDropSection",
                 "stageV8MonsterSection","restoreV9MonsterSpatialSections"):
        leaf = body(SOURCE,name)
        assert leaf.count("readBoundSection(")==1 and "expectedRawFNV" in leaf
    for name,reader,owner in (
        ("restoreCrateSection","readCrateSection","EspNativeGameplayCrateState_restore"),
        ("restoreAutomapSection","readAutomapSection","EspMapAutomapState_restore"),
        ("restoreMonsterDropSection","readMonsterDropSection","EspNativeGameplayMonsterDrop_restore"),
        ("stageV8MonsterSection","readBoundSection","EspNativeGameplayMonsterState_stageRestore"),
        ("restoreV9MonsterSpatialSections","readBoundSection","EspNativeGameplayMonsterState_stageRestore")):
        leaf=body(SOURCE,name)
        assert leaf.index(reader+"(")<leaf.index(owner+"(")
    assert "sectionRead &&" in body(SOURCE,"stageV8MonsterSection")
    assert "if (!sectionRead)" in body(SOURCE,"restoreV9MonsterSpatialSections")
    for field in ("crateRawFNV","automapRawFNV","monsterRawFNV","dropsRawFNV"):
        assert "selectedPath.path, *record, loaded."+field in SOURCE
    with tempfile.TemporaryDirectory(prefix="doom-save-codec-") as directory:
        root=Path(directory)
        flags=["-I"+str(ROOT/"include"),"-I"+str(ROOT/"test/host_include"),
               "-O1","-Wall","-Wextra","-Werror","-fsanitize=undefined",
               "-fno-sanitize-recover=all"]
        objects=[]
        for name,headers,defines,functions in OWNERS:
            src=root/(name+".c");obj=root/(name+".o")
            src.write_text("#include <stdint.h>\n#include <stddef.h>\n#include <stdlib.h>\n#include <string.h>\n"
                           +"".join('#include "'+h+'"\n' for h in headers)+defines
                           +"\n".join(body(read(name),fn) for fn in functions),encoding="utf-8")
            subprocess.run(["cc","-std=c11",*flags,"-c",str(src),"-o",str(obj)],check=True)
            objects.append(str(obj))
        cpp=root/"codec.cpp";exe=root/"codec"
        # Suppress verbose failure logs only, preserve real validator execution.
        restore_code=restore_owner.sources(ROOT,SOURCE,body)
        fixture=FIXTURE.replace("int main() {\n    publicationEnvelope();",
            restore_owner.CAMPAIGN+"\nint main() {\n    ownerCampaign();\n    publicationEnvelope();")
        assert fixture!=FIXTURE
        cpp.write_text(PRE+restore_owner.PRE+'\n#include "esp_map_catalog.h"\n'+MAGIC+TYPES+STORAGE
                       +"\n#define printf(...) ((void)0)\n"+CODEC
                       +"\n"+body(SOURCE,"knownHistoricalEnvelope")
                       +"\n"+body(SOURCE,"readBoundSection")
                       +"\n#define malloc hostMalloc\n#define free hostFree\n"+BODY
                       +"\n#undef malloc\n#undef free\n"+restore_code
                       +"\n#undef printf\n"+fixture,encoding="utf-8")
        subprocess.run(["c++","-std=c++17",*flags,str(cpp),*objects,"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
if __name__=="__main__":
    main()
