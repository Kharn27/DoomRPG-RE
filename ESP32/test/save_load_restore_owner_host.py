#!/usr/bin/env python3
"""P0f-d2: actual deferred section restore wrappers and actual pending stages.

Imported by the existing historical codec oracle. Real ABI, CRC, shape
validators, range readers, restore wrappers and MonsterState/Position
stage/reset bodies; controlled catalog, topology, automap, drop and heap
leaves. No resident map, FAT/audio timing or full rollback claim.
"""
PRE = r'''
#include "esp_map_state.h"
#include "esp_map_runtime.h"
'''

LEAVES = r'''
// Independent pending-owner allocator: the actual staging bodies may allocate
// while the sole SAVE tail is live, but never while the SD File is open.
static unsigned pendingAllocs, pendingAttempts, failPendingAt;
static unsigned ownerCalls, failOwnerAt, ownerResets, failPost, replayCalls;
static std::vector<uint8_t> expectedBytes;
static EspMapRuntimeView runtimeView{};
static EspMapSpriteTopologyView topologyView{};
static EspMapAutomapSnapshot liveAutomap{};
static EspMapAutomapStateView automapView{};
static EspNativeGameplayMonsterDropView dropView{};
static uint32_t crateHash, dropHashActual;
static bool legacyReplayRefused, topologyMissing;
#ifndef MALLOC_CAP_8BIT
#define MALLOC_CAP_8BIT 1U
#endif
static void* heap_caps_malloc(size_t n,uint32_t caps) {
    assert(caps==MALLOC_CAP_8BIT&&handles==0&&allocations==1);
    assert(n==1612U||n==812U);
    ++pendingAttempts;
    if(pendingAttempts==failPendingAt)return nullptr;
    void* p=std::malloc(n);assert(p);++pendingAllocs;return p;
}
static void heap_caps_free(void* p) {
    assert(p&&pendingAllocs);--pendingAllocs;std::free(p);
}
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtimeView;}
int EspMapRuntime_isLoaded(void){return 1;}
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) {
    return topologyMissing?nullptr:&topologyView;
}
int EspMapSpriteTopology_isReady(void){return !topologyMissing;}

static bool admit(const void* data,size_t n,size_t off) {
    assert(handles==0&&off+n<=expectedBytes.size());
    assert(!std::memcmp(data,expectedBytes.data()+off,n));
    return ++ownerCalls!=failOwnerAt;
}
int EspNativeGameplayCrateState_snapshotShapeValid(
    const EspNativeGameplayCrateTransformSnapshot* s,uint32_t arena,uint8_t map) {
    // Actual file-shape validator; live catalog resolution is controlled.
    return EspNativeGameplayCrateState_snapshotFileShapeValid(s,arena,map);
}
int EspNativeGameplayCrateState_restore(const EspNativeGameplayCrateTransformSnapshot* s) {
    crateHash=s->stateFNV1a;return admit(s,sizeof(*s),1356);
}
uint32_t EspNativeGameplayCrateState_fingerprint(void){return crateHash^(failPost==1);}
int EspMapAutomapState_restore(const EspMapAutomapSnapshot* s) {
    if(!admit(s,sizeof(*s),1532))return 0;
    liveAutomap=*s;
    automapView.stateFNV1a=automapSnapshotFNV(*s)^(failPost==1);
    automapView.lineRevealedCount=s->lineRevealedCount+(failPost==2);
    automapView.spriteRevealedCount=s->spriteRevealedCount+(failPost==3);
    return 1;
}
const EspMapAutomapStateView* EspMapAutomapState_view(void) {
    return failPost==4?nullptr:&automapView;
}
int EspMapState_getTileFlags(uint32_t tile,uint8_t* flags) {
    assert(tile<ESP_MAP_STATE_TILE_COUNT);
    if(failPost==5)return 0;
    const bool visited=(liveAutomap.visitedBits[tile>>3]>>(tile&7))&1U;
    *flags=(visited^(failPost==6))?ESP_MAP_TILE_VISITED:0U;return 1;
}
int EspMapSpriteTopology_restoreMonsterSnapshot(const EspMapSpriteTopologyMonsterSnapshot* s) {
    return admit(s,sizeof(*s),1936+offsetof(NativeSaveRecordV9Tail,monsterTopology));
}
int EspNativeGameplayMonsterActivation_restoreSnapshot(const EspNativeGameplayMonsterActivationSnapshot* s) {
    return admit(s,sizeof(*s),1936+offsetof(NativeSaveRecordV9Tail,monsterActivation));
}
void EspNativeGameplayMonsterActivation_reset(void){++ownerResets;}
int EspNativeGameplayMonsterDrop_restore(const EspNativeGameplayMonsterDropSnapshot* s) {
    if(!admit(s,sizeof(*s),5460))return 0;
    dropView.sourceArenaFNV1a=s->sourceArenaFNV1a+(failPost==2);
    dropView.spawnSerial=s->spawnSerial+(failPost==3);
    dropView.nextSlot=s->nextSlot+(failPost==4);
    dropHashActual=s->stateFNV1a^(failPost==1);
    return 1;
}
const EspNativeGameplayMonsterDropView* EspNativeGameplayMonsterDrop_view(void) {
    return failPost==5?nullptr:&dropView;
}
uint32_t EspNativeGameplayMonsterDrop_fingerprint(void){return dropHashActual;}
void EspNativeGameplayMonsterDrop_reset(void){++ownerResets;dropView={};dropHashActual=0;}
static bool recoverOneShotTopologyFromScript(
    const NativeSaveCore&,uint16_t*,uint16_t*,uint16_t*) {
    ++replayCalls;return !legacyReplayRefused;
}

static EspNativeGameplayMonsterRecord* monsterRecords;
static EspNativeGameplayMonsterStateSnapshot* pendingMonster;
static EspNativeGameplayMonsterView monsterView;
static uint32_t emptyServiceArenaLogged;
static EspNativeGameplayMonsterPositionRecord* positionRecords;
static EspNativeGameplayMonsterPositionView positionView;
static EspNativeGameplayMonsterPositionSnapshot* pendingPosition;
'''

WRAP = r'''
void EspNativeGameplayMonsterState_reset(void){++ownerResets;actualMonsterReset();}
void EspNativeGameplayMonsterPosition_reset(void){++ownerResets;actualPositionReset();}
int EspNativeGameplayMonsterState_stageRestore(const EspNativeGameplayMonsterStateSnapshot* s) {
    return admit(s,sizeof(*s),1936)&&actualMonsterStage(s);
}
int EspNativeGameplayMonsterPosition_stageRestore(const EspNativeGameplayMonsterPositionSnapshot* s) {
    return admit(s,sizeof(*s),1936+offsetof(NativeSaveRecordV9Tail,monsterPositions))&&actualPositionStage(s);
}
'''

def extract(source, signature):
    start=source.index(signature)
    begin=source.index("{",start)
    end=begin+1
    depth=1
    while depth:
        depth+=(source[end]=="{")-(source[end]=="}")
        end+=1
    return source[start:end]+"\n"

def sources(root, source, body):
    monster=(root/"src/esp_native_gameplay_monster_state.c").read_text()
    position=(root/"src/esp_native_gameplay_monster_position.c").read_text()
    # Rename only private pending globals and public entrypoint definitions;
    # all owner logic and calls to other public functions remain unchanged.
    stage=(extract(monster,"void EspNativeGameplayMonsterState_reset(")
           .replace("void EspNativeGameplayMonsterState_reset(","static void actualMonsterReset(",1)
           .replace("pendingRestore","pendingMonster")
           +extract(monster,"int EspNativeGameplayMonsterState_stageRestore(")
           .replace("int EspNativeGameplayMonsterState_stageRestore(","static int actualMonsterStage(",1)
           .replace("pendingRestore","pendingMonster")
           +extract(position,"static void resetLivePosition(")
           +extract(position,"void EspNativeGameplayMonsterPosition_reset(")
           .replace("void EspNativeGameplayMonsterPosition_reset(","static void actualPositionReset(",1)
           .replace("pendingRestore","pendingPosition")
           +extract(position,"int EspNativeGameplayMonsterPosition_stageRestore(")
           .replace("int EspNativeGameplayMonsterPosition_stageRestore(","static int actualPositionStage(",1)
           .replace("pendingRestore","pendingPosition"))
    wrappers="\n".join(body(source,n) for n in (
        "readCrateSection","restoreCrateSection","snapshotBit","readAutomapSection",
        "restoreAutomapSection","stageV8MonsterSection","restoreV9MonsterSpatialSections",
        "readMonsterDropSection","restoreMonsterDropSection"))
    return (body(source,"fnv1aAppend")+"\n"+body(source,"automapSnapshotFNV")+"\n"
            +LEAVES+stage+WRAP+"\n#define malloc hostMalloc\n#define free hostFree\n"
            +wrappers+"\n#undef malloc\n#undef free\n")

CAMPAIGN = r'''
struct OwnerOutputs {
    uint16_t count,lines,sprites,visited;
    uint32_t hash,topology,position,activation,serial;
    uint8_t visible,next;
};
static OwnerOutputs outputs;
static void resetOwnerFixture(const std::vector<uint8_t>& original) {
    actualMonsterReset();actualPositionReset();
    assert(!pendingAllocs&&!allocations&&!handles);
    disk=original;expectedBytes=original;
    present=true;failAlloc=changedSize=failSeek=false;
    failOpen=failRead=shortBytes=0;
    ownerCalls=ownerResets=failOwnerAt=failPost=pendingAttempts=failPendingAt=replayCalls=0;
    topologyMissing=legacyReplayRefused=false;
    runtimeView.arenaFNV1a=arena;
    topologyView.enemyCount=3;topologyView.destructibleCount=1;topologyView.humanCount=1;
    std::memset(&outputs,0xa5,sizeof(outputs));
}
static bool applySection(const LoadedSaveRecord& c,unsigned part) {
    auto& o=outputs;
    bool ok=false;
    switch(part) {
    case 0:ok=restoreCrateSection("checkpoint",c.core,c.crateRawFNV,&o.count,&o.hash);break;
    case 1:ok=restoreAutomapSection("checkpoint",c.core,c.automapRawFNV,
                                     &o.lines,&o.sprites,&o.visited,&o.hash);break;
    case 2:
        if(c.core.version==8)
            ok=stageV8MonsterSection("checkpoint",c.core,c.monsterRawFNV,&o.count,&o.hash);
        else ok=restoreV9MonsterSpatialSections("checkpoint",c.core,c.monsterRawFNV,
                   &o.count,&o.hash,&o.topology,&o.position,&o.activation);
        break;
    case 3:ok=restoreMonsterDropSection("checkpoint",c.core,c.dropsRawFNV,
                                        &o.visible,&o.hash,&o.serial,&o.next);break;
    default:assert(false);
    }
    assert(!allocations&&!handles);
    if(!ok) {
        const auto* p=reinterpret_cast<const uint8_t*>(&outputs);
        for(size_t i=0;i<sizeof(outputs);++i)assert(p[i]==0xa5);
    }
    return ok;
}
static void ownerCampaign() {
    unsigned clean=0,refused=0,validReplacement=0,lateAlloc=0,pendingFault=0,
             ownerFault=0,postFault=0,pendingReset=0,topologyRefused=0,legacyControls=0,legacyRefused=0;
    for(unsigned v=6;v<=12;++v) {
        fixture(v);
        const auto empty=disk;
        if(v>=8)putSpatial(populated(true,true));
        if(v>=11)putDrops(rotating(1,false));
        const auto original=disk;
        LoadedSaveRecord c{};
        assert(readRecordPathState("checkpoint",&c)==State::Valid);
        const size_t offsets[]={1356,1532,1936,5460};
        const size_t sizes[]={176,v>=7?404U:0U,v>=9?3508U:v==8?1612U:0U,v>=11?144U:0U};
        for(unsigned part=0;part<4;++part) {
            if(!sizes[part])continue;
            const unsigned calls=part==2&&v>=9?4:1;
            const unsigned pending=part==2?(v>=9?2:1):0;
            resetOwnerFixture(original);
            assert(applySection(c,part)&&ownerCalls==calls&&pendingAllocs==pending);++clean;
            if(pending) {
                // Both real stage bodies retain an exact private snapshot.
                assert(pendingMonster&&std::memcmp(pendingMonster,original.data()+1936,1612)==0);
                if(v>=9)assert(pendingPosition&&std::memcmp(pendingPosition,
                    original.data()+1936+offsetof(NativeSaveRecordV9Tail,monsterPositions),812)==0);
                // The SAVE tail has gone, pending owners are still alive.
                // Real owner reset bodies, not an assertion about outer rollback.
                EspNativeGameplayMonsterState_reset();EspNativeGameplayMonsterPosition_reset();
                assert(!pendingAllocs&&!pendingMonster&&!pendingPosition);++pendingReset;
            }
            for(unsigned f=0;f<8;++f) {
                resetOwnerFixture(original);
                switch(f) {
                case 0:disk[offsets[part]+sizes[part]-1]^=1;break;
                case 1:disk[12]^=1;break;
                case 2:present=false;break;
                case 3:failOpen=opens+1;break;
                case 4:failSeek=true;break;
                case 5:failRead=reads+1;shortBytes=15;break;
                case 6:failRead=reads+2;shortBytes=static_cast<unsigned>(sizes[part]-1);break;
                case 7:disk.push_back(0);break;
                }
                assert(!applySection(c,part)&&!ownerCalls&&!pendingAllocs);++refused;
            }
            resetOwnerFixture(original);
            if(part==0) {
                EspNativeGameplayCrateTransformSnapshot s{};
                std::memcpy(&s,disk.data()+offsets[part],sizeof(s));
                s.transformedBits[0]=16;
                const uint8_t b[]={16,0,1};s.stateFNV1a=independentFNV(b,sizeof(b));
                set(offsets[part],s);seal();
            } else if(part==1) {
                EspMapAutomapSnapshot s{};
                std::memcpy(&s,disk.data()+offsets[part],sizeof(s));
                s.lineBits[0]=2;set(offsets[part],s);seal();
            } else {
                // Earlier empty state is another valid same-version checkpoint.
                std::memcpy(disk.data()+offsets[part],empty.data()+offsets[part],sizes[part]);
                seal();
            }
            assert(run()==State::Valid);
            // Retain original envelope but swap in structurally valid new bytes.
            std::memcpy(disk.data(),original.data(),16);
            assert(!applySection(c,part)&&!ownerCalls&&!pendingAllocs);++validReplacement;
            if(pending) {
                resetOwnerFixture(original);failAlloc=true;
                assert(!applySection(c,part)&&!ownerCalls&&!pendingAllocs);++lateAlloc;
                for(unsigned f=1;f<=pending;++f) {
                    resetOwnerFixture(original);failPendingAt=f;
                    assert(!applySection(c,part)&&pendingAttempts==f&&!pendingAllocs);
                    // V9 failure after successful first owner allocation must
                    // execute actual resets, including pending monster release.
                    if(v>=9)assert(ownerResets==3);
                    ++pendingFault;
                }
            }
            for(unsigned f=1;f<=calls;++f) {
                resetOwnerFixture(original);failOwnerAt=f;
                assert(!applySection(c,part)&&ownerCalls==f&&!pendingAllocs);
                if(part==2&&v>=9)assert(ownerResets==3);
                ++ownerFault;
            }
            if(part==2&&v>=9) {
                resetOwnerFixture(original);topologyMissing=true;
                assert(!applySection(c,part)&&!ownerCalls&&!pendingAllocs&&ownerResets==3);
                ++topologyRefused;
            }
            const unsigned posts=part==0?1:part==1?6:part==3?5:0;
            for(unsigned f=1;f<=posts;++f) {
                resetOwnerFixture(original);failPost=f;
                assert(!applySection(c,part)&&ownerCalls==1&&!pendingAllocs);
                if(part==3)assert(ownerResets==1);
                ++postFault;
            }
        }
        resetOwnerFixture(original);
        if(v>=9) {
            // Historical enemy-only topology: replay is a separate admission
            // gate before any staged monster owner is allowed to see data.
            fixture(v);
            auto legacy=populated(false,true);
            legacy.monsterTopology.count=3;
            legacy.monsterTopology.records[3]={};
            rehashSpatial(legacy);putSpatial(legacy);
            const auto bytes=disk;
            LoadedSaveRecord lc{};
            assert(readRecordPathState("checkpoint",&lc)==State::Valid);
            resetOwnerFixture(bytes);
            assert(applySection(lc,2)&&replayCalls==1&&ownerCalls==4&&pendingAllocs==2);
            ++legacyControls;
            resetOwnerFixture(bytes);legacyReplayRefused=true;
            assert(!applySection(lc,2)&&replayCalls==1&&!ownerCalls&&!pendingAllocs&&ownerResets==3);
            ++legacyRefused;
            resetOwnerFixture(bytes);
        }
    }
    assert(clean==20&&refused==160&&validReplacement==20&&lateAlloc==5&&
           pendingFault==9&&ownerFault==32&&postFault==53&&pendingReset==5&&
           topologyRefused==4&&legacyControls==4&&legacyRefused==4);
    std::printf("PASS P0f-d2 restore clean=%u transport-or-identity=%u valid-replacement=%u "
                "tail-OOM=%u pending-OOM=%u owner-refusal=%u postcondition=%u real-pending-reset=%u\n",
                clean,refused,validReplacement,lateAlloc,pendingFault,ownerFault,postFault,pendingReset);
    std::printf("PASS P0f-d2 spatial topology-refused=%u legacy-controls=%u legacy-refused=%u\n",
                topologyRefused,legacyControls,legacyRefused);
}
'''
