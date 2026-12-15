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

def body(source, name):
    # Match the definition, never an invocation or forward declaration.
    m = re.search(r"^(?:static )?(?:int|uint8_t|uint16_t|uint32_t|bool) "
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
    present=true; failAlloc=changedSize=false;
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
int main() {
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
}
'''

def main():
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
        cpp.write_text(PRE+'\n#include "esp_map_catalog.h"\n'+MAGIC+TYPES+STORAGE
                       +"\n#define printf(...) ((void)0)\n"+CODEC
                       +"\n#define malloc hostMalloc\n#define free hostFree\n"+BODY
                       +"\n#undef malloc\n#undef free\n#undef printf\n"+FIXTURE,encoding="utf-8")
        subprocess.run(["c++","-std=c++17",*flags,str(cpp),*objects,"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
if __name__=="__main__":
    main()
