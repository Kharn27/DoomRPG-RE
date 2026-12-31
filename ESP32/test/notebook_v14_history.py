"""Exact inverse of V14 edits for historical source witnesses."""
import hashlib

ESP_NATIVE_GAMEPLAY_SAVE = ('a93a78762bf1ea9006e21e0a0af15c478e67331b', 'f24093c434473f5717059d79260b9312b575c812', [
    (0, 45, b''),
    (6070, 6176, b''),
    (6227, 6288, b'    return version >= kVersionV11 && version <= kVersionV13;\n'),
    (10809, 11188, b''),
    (26874, 27012, b'    const MonsterHistoryV13* history = nullptr) {\n    const uint8_t* segments[7] = {\n'),
    (27332, 27434, b'        reinterpret_cast<const uint8_t*>(history)\n'),
    (27441, 27471, b'    const size_t sizes[7] = {\n'),
    (27667, 27750, b'        history ? sizeof(*history) : 0U\n'),
    (27970, 28020, b'    for (segment = 0U; segment < 7U; ++segment) {\n'),
    (52506, 52609, b'    const MonsterHistoryV13* history = nullptr) {\n'),
    (52791, 53071, b'                         record.core.version == kVersionV13 ? kMagicV13 : record.core.version == kVersionV12 ? kMagicV12 : kMagicV11,\n                         record.core.version, (uint16_t)(record.core.version == kVersionV13 ? kRecordBytesV13 : kRecordBytesV11)) &&\n'),
    (54052, 54122, b'                    v11 ? monsterDrops : nullptr, history);\n'),
    (55084, 55273, b'        dropsOk && (record.core.version != kVersionV13 || (history && historyValid(*history,tail)));\n'),
    (56406, 56525, b'    return coreShapeValid(prefix.core, kMagicV13, kVersionV13,\n                          (uint16_t)kRecordBytesV13) &&\n'),
    (56821, 56905, b'                           &monsterDrops, &historyWorkspace) &&\n'),
    (57449, 57595, b'           monsterSpatialShapeValid(tail, prefix.core) && historyValid(historyWorkspace,tail);\n'),
    (57998, 58058, b''),
    (66173, 66277, b'        fileBytes == kRecordBytesV11 || fileBytes == kRecordBytesV13) {\n'),
    (68894, 68949, b'        if(sectionsRead && fileBytes==kRecordBytesV13)\n'),
    (69083, 69275, b''),
    (69562, 69724, b'                          fileBytes==kRecordBytesV13?&historyWorkspace:nullptr);\n'),
    (78171, 78213, b'    if(prefix.core.version==kVersionV13){\n'),
    (78404, 78753, b''),
    (79276, 79367, b'           wroteMonsterDrops == sizeof(monsterDrops) && historyWritten;\n'),
    (79840, 79875, b'    const uint8_t* segments[7] = {\n'),
    (80235, 80357, b'        reinterpret_cast<const uint8_t*>(&historyWorkspace)\n'),
    (80364, 80394, b'    const size_t sizes[7] = {\n'),
    (80530, 80716, b'        sizeof(expectedMonsterDrops), expectedPrefix.core.version==kVersionV13?sizeof(historyWorkspace):0U\n'),
    (81009, 81059, b'    for (segment = 0U; segment < 7U; ++segment) {\n'),
    (102689, 102760, b'        core.recordBytes != (uint16_t)(core.version==kVersionV13?kRecordBytesV13:kRecordBytesV11)) {\n'),
    (109521, 109759, b'    memcpy(record.core.magic, kMagicV13, sizeof(kMagicV13));\n    record.core.version = kVersionV13;\n    record.core.recordBytes = (uint16_t)kRecordBytesV13;\n'),
    (111326, 111416, b'                    outProgress, outMonsterDrops, &historyWorkspace);\n'),
    (112268, 112380, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=13 stage=v9-tail-workspace bytes=%u failClosed=yes\\n",\n'),
    (113322, 113555, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=13 sections=resources+script+lines+action-removals+crate-transforms+automap+monster-state+monster-topology+monster-position+monster-activation+monster-drops failClosed=yes\\n",\n'),
    (114380, 114515, b'        printf("[MONSTERDROP] SAVE version=13 arena=%08x serial=%u next=%u visible=%u stateFNV=%08x snapshotBytes=%u rng=untouched\\n",\n'),
    (114875, 114950, b'    printf("[MISSIONSTATS] SNAPSHOT dynamicCode=%lu bsp=%lu version=13\\n",\n'),
    (118769, 119023, b'    printf("[NATIVESAVE] HISTORY version=13 known=%u bytes=%u\\n",(unsigned)historyWorkspace.world.lifecycle.orderKnown,(unsigned)sizeof(historyWorkspace));\n'),
    (120582, 120623, b''),
    (135210, 135314, b''),
    (145644, 145873, b'    historyPending=record->version==kVersionV13;\n'),
    (145896, 145967, b' * V1..V13 all start with the identical on-disk NativeSaveCore prefix.\n'),
    (148296, 148381, b''),
    (197068, 197309, b'        if(version==kVersionV11||version==kVersionV12){\n'),
    (197495, 197681, b'        prefix.core.recordCrc32=recordCrcV9(prefix,crates,automap,*tail,&progress,&drops);\n'),
    (198356, 198449, b'       preview.version!=version||preview.recordBytes!=(version==kVersionV13?kRecordBytesV13:kRecordBytesV11))return false;\n'),
    (198605, 198694, b'       loaded.fileBytes!=(version==kVersionV13?kRecordBytesV13:kRecordBytesV11)||!loaded.hasMonsterDrops)return false;\n'),
    (201601, 201891, b'    if(!saveNow()||!missionReadAndRestore(kVersionV13,true,1U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,true,1U,expected))return false;\n'),
    (202190, 202314, b''),
    (203010, 203200, b'    if(!saveNow()||!missionReadAndRestore(kVersionV13,false,0U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,false,0U,expected))return false;\n'),
    (205271, 205582, b'    bool ok=EspNativeGameplayMonsterDrop_snapshot(&original)&&missionSeedDrop(original)&&\n'),
    (206968, 207190, b''),
    (208404, 208589, b'        if(version==12U)printf("[CYDTEST] MISSION-RELOAD-SAVE PASS version=13 bytes=6036 slot=10 picked=1 dirtyPicked=2 savedSerial=1 dirtySerial=2 creditDelta=9 namespace=CYDTEST\\n");\n'),
    (209151, 209497, b'        ok=EspNativeGameplayPlayerState_snapshot(&player)&&\n'),
    (210382, 210592, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-RELOAD-LOAD PASS version=%u picked=%s player=exact drops=exact resume=pending removed=1 userIO=0\\n",(unsigned)(version==12U?13U:version),version==12U?"1":"unknown");\n'),
    (211744, 211896, b'        readSlotPreviewCore(kSavePath,&preview)&&preview.version==kVersionV13&&\n        preview.recordBytes==kRecordBytesV13&&preview.targetMapId==1U&&\n'),
    (212339, 212520, b'        printf("[CYDTEST] MISSION-MONSTER-SAVE PASS map=1 version=13 bytes=6036 slot=10 dirtyCredits=7 namespace=CYDTEST secretLine=%u savedSecrets=1 dirtySecrets=0\\n",secretLine);\n'),
    (213124, 213287, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-MONSTER-LOAD PASS map=1 version=13 player=exact resume=pending removed=1 userIO=0 secretLine=%u open=1\\n",secretLine);\n'),
])
ESP_NATIVE_GAMEPLAY_NOTE_PREFIX = ('ca6fe2dc5136bc8302b4b69d509c53263c48c6ba', '3e95d0f07022fd1e9b51bb84bbed04521ad5d083', [
    (2334, 3375, b''),
])

def restore_pre_notebook_v14(name, data):
    if name == "esp_native_gameplay_save.cpp":
        if b"kVersionV14" not in data: return data
        current, previous, edits = ESP_NATIVE_GAMEPLAY_SAVE
    elif name == "esp_native_gameplay_note_prefix.c":
        if b"EspNativeGameplayNotePrefix_snapshot(" not in data: return data
        current, previous, edits = ESP_NATIVE_GAMEPLAY_NOTE_PREFIX
    else:
        return data
    def sha(blob):
        return hashlib.sha1(b"blob "+str(len(blob)).encode()+b"\0"+blob).hexdigest()
    assert sha(data)==current, (name,"V14 source drift")
    for start,end,old in reversed(edits):
        data=data[:start]+old+data[end:]
    assert sha(data)==previous, (name,"V14 inverse drift")
    return data
