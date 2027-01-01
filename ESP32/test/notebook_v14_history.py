"""Exact inverse of V14 edits for historical source witnesses."""
import hashlib

ESP_NATIVE_GAMEPLAY_SAVE = ('73ff9393d4173f6f07659944eb075ed2aca180ed', 'f24093c434473f5717059d79260b9312b575c812', [
    (0, 45, b''),
    (6070, 6176, b''),
    (6227, 6288, b'    return version >= kVersionV11 && version <= kVersionV13;\n'),
    (10809, 12103, b''),
    (27789, 27927, b'    const MonsterHistoryV13* history = nullptr) {\n    const uint8_t* segments[7] = {\n'),
    (28247, 28349, b'        reinterpret_cast<const uint8_t*>(history)\n'),
    (28356, 28386, b'    const size_t sizes[7] = {\n'),
    (28582, 28665, b'        history ? sizeof(*history) : 0U\n'),
    (28885, 28935, b'    for (segment = 0U; segment < 7U; ++segment) {\n'),
    (53421, 53524, b'    const MonsterHistoryV13* history = nullptr) {\n'),
    (53706, 53986, b'                         record.core.version == kVersionV13 ? kMagicV13 : record.core.version == kVersionV12 ? kMagicV12 : kMagicV11,\n                         record.core.version, (uint16_t)(record.core.version == kVersionV13 ? kRecordBytesV13 : kRecordBytesV11)) &&\n'),
    (54967, 55037, b'                    v11 ? monsterDrops : nullptr, history);\n'),
    (55999, 56188, b'        dropsOk && (record.core.version != kVersionV13 || (history && historyValid(*history,tail)));\n'),
    (57321, 57440, b'    return coreShapeValid(prefix.core, kMagicV13, kVersionV13,\n                          (uint16_t)kRecordBytesV13) &&\n'),
    (57736, 57819, b'                           &monsterDrops, &historyWorkspace) &&\n'),
    (58363, 58508, b'           monsterSpatialShapeValid(tail, prefix.core) && historyValid(historyWorkspace,tail);\n'),
    (58679, 58784, b'    if (path == nullptr || outRecord == nullptr || !SD.exists(path)) return false;\n'),
    (58933, 58993, b''),
    (67108, 67212, b'        fileBytes == kRecordBytesV11 || fileBytes == kRecordBytesV13) {\n'),
    (69829, 69884, b'        if(sectionsRead && fileBytes==kRecordBytesV13)\n'),
    (70018, 70211, b''),
    (70498, 70659, b'                          fileBytes==kRecordBytesV13?&historyWorkspace:nullptr);\n'),
    (79106, 79148, b'    if(prefix.core.version==kVersionV13){\n'),
    (79339, 79689, b''),
    (80212, 80303, b'           wroteMonsterDrops == sizeof(monsterDrops) && historyWritten;\n'),
    (80776, 80811, b'    const uint8_t* segments[7] = {\n'),
    (81171, 81292, b'        reinterpret_cast<const uint8_t*>(&historyWorkspace)\n'),
    (81299, 81329, b'    const size_t sizes[7] = {\n'),
    (81465, 81652, b'        sizeof(expectedMonsterDrops), expectedPrefix.core.version==kVersionV13?sizeof(historyWorkspace):0U\n'),
    (81945, 81995, b'    for (segment = 0U; segment < 7U; ++segment) {\n'),
    (103625, 103696, b'        core.recordBytes != (uint16_t)(core.version==kVersionV13?kRecordBytesV13:kRecordBytesV11)) {\n'),
    (110457, 110694, b'    memcpy(record.core.magic, kMagicV13, sizeof(kMagicV13));\n    record.core.version = kVersionV13;\n    record.core.recordBytes = (uint16_t)kRecordBytesV13;\n'),
    (112261, 112350, b'                    outProgress, outMonsterDrops, &historyWorkspace);\n'),
    (112506, 112584, b''),
    (113280, 113392, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=13 stage=v9-tail-workspace bytes=%u failClosed=yes\\n",\n'),
    (114334, 114567, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=13 sections=resources+script+lines+action-removals+crate-transforms+automap+monster-state+monster-topology+monster-position+monster-activation+monster-drops failClosed=yes\\n",\n'),
    (115392, 115527, b'        printf("[MONSTERDROP] SAVE version=13 arena=%08x serial=%u next=%u visible=%u stateFNV=%08x snapshotBytes=%u rng=untouched\\n",\n'),
    (115887, 115962, b'    printf("[MISSIONSTATS] SNAPSHOT dynamicCode=%lu bsp=%lu version=13\\n",\n'),
    (119781, 120036, b'    printf("[NATIVESAVE] HISTORY version=13 known=%u bytes=%u\\n",(unsigned)historyWorkspace.world.lifecycle.orderKnown,(unsigned)sizeof(historyWorkspace));\n'),
    (121595, 121636, b''),
    (127323, 127401, b''),
    (136301, 136404, b''),
    (146734, 146964, b'    historyPending=record->version==kVersionV13;\n'),
    (146987, 147058, b' * V1..V13 all start with the identical on-disk NativeSaveCore prefix.\n'),
    (149387, 149472, b''),
    (178644, 178722, b''),
    (197672, 197750, b''),
    (198315, 198556, b'        if(version==kVersionV11||version==kVersionV12){\n'),
    (198742, 198927, b'        prefix.core.recordCrc32=recordCrcV9(prefix,crates,automap,*tail,&progress,&drops);\n'),
    (199263, 199341, b''),
    (199680, 199773, b'       preview.version!=version||preview.recordBytes!=(version==kVersionV13?kRecordBytesV13:kRecordBytesV11))return false;\n'),
    (199929, 200018, b'       loaded.fileBytes!=(version==kVersionV13?kRecordBytesV13:kRecordBytesV11)||!loaded.hasMonsterDrops)return false;\n'),
    (202607, 202685, b''),
    (203003, 203293, b'    if(!saveNow()||!missionReadAndRestore(kVersionV13,true,1U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,true,1U,expected))return false;\n'),
    (203592, 203716, b''),
    (204412, 204602, b'    if(!saveNow()||!missionReadAndRestore(kVersionV13,false,0U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,false,0U,expected))return false;\n'),
    (206446, 206520, b''),
    (206747, 207056, b'    bool ok=EspNativeGameplayMonsterDrop_snapshot(&original)&&missionSeedDrop(original)&&\n'),
    (208442, 208662, b''),
    (209876, 210061, b'        if(version==12U)printf("[CYDTEST] MISSION-RELOAD-SAVE PASS version=13 bytes=6036 slot=10 picked=1 dirtyPicked=2 savedSerial=1 dirtySerial=2 creditDelta=9 namespace=CYDTEST\\n");\n'),
    (210623, 210969, b'        ok=EspNativeGameplayPlayerState_snapshot(&player)&&\n'),
    (211854, 212064, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-RELOAD-LOAD PASS version=%u picked=%s player=exact drops=exact resume=pending removed=1 userIO=0\\n",(unsigned)(version==12U?13U:version),version==12U?"1":"unknown");\n'),
    (213216, 213368, b'        readSlotPreviewCore(kSavePath,&preview)&&preview.version==kVersionV13&&\n        preview.recordBytes==kRecordBytesV13&&preview.targetMapId==1U&&\n'),
    (213811, 213992, b'        printf("[CYDTEST] MISSION-MONSTER-SAVE PASS map=1 version=13 bytes=6036 slot=10 dirtyCredits=7 namespace=CYDTEST secretLine=%u savedSecrets=1 dirtySecrets=0\\n",secretLine);\n'),
    (214596, 214759, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-MONSTER-LOAD PASS map=1 version=13 player=exact resume=pending removed=1 userIO=0 secretLine=%u open=1\\n",secretLine);\n'),
])
ESP_NATIVE_GAMEPLAY_NOTE_PREFIX = ('ca6fe2dc5136bc8302b4b69d509c53263c48c6ba', '3e95d0f07022fd1e9b51bb84bbed04521ad5d083', [
    (2334, 3375, b''),
])

def restore_pre_notebook_v14(name, data):
    if name == "esp_native_gameplay_save.cpp":
        if b"kVersionV14" not in data: return data
        if b"kVersionV15" in data:
            from death_recovery_p3_history import restore_pre_p3
            data=restore_pre_p3(name,data)
            from death_recovery_v15_history import restore_pre_v15
            data=restore_pre_v15(name,data)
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
