"""Exact inverse of V15 changes for frozen historical witnesses."""
import hashlib

EDITS = {
    'esp_native_gameplay_save.cpp': ('af66e494d803e542dfcf39e9a474f4e79dc5f008', '73ff9393d4173f6f07659944eb075ed2aca180ed', [
        (1310, 1356, b''),
        (6222, 6328, b''),
        (6379, 6440, b'    return version >= kVersionV11 && version <= kVersionV14;\n'),
        (11117, 11437, b''),
        (11903, 12006, b'            notebookWorkspace=static_cast<EspNotebookCheckpoint*>(malloc(sizeof(EspNotebookCheckpoint)));\n'),
        (12392, 12557, b''),
        (12610, 12718, b'    return version == kVersionV14 ? kRecordBytesV14 :\n'),
        (28525, 28668, b'    const EspNotebookCheckpoint* notebook = nullptr) {\n    const uint8_t* segments[8] = {\n'),
        (29039, 29142, b'        reinterpret_cast<const uint8_t*>(notebook)\n'),
        (29149, 29179, b'    const size_t sizes[8] = {\n'),
        (29416, 29501, b'        notebook ? sizeof(*notebook) : 0U\n'),
        (29721, 29771, b'    for (segment = 0U; segment < 8U; ++segment) {\n'),
        (54305, 54413, b'    const EspNotebookCheckpoint* notebook = nullptr) {\n'),
        (54595, 54827, b'                         record.core.version == kVersionV14 ? kMagicV14 : record.core.version == kVersionV13 ? kMagicV13 : record.core.version == kVersionV12 ? kMagicV12 : kMagicV11,\n'),
        (55905, 55985, b'                    v11 ? monsterDrops : nullptr, history, notebook);\n'),
        (57049, 57258, b'        (record.core.version != kVersionV14 || EspNotebookCheckpoint_valid(notebook));\n'),
        (58391, 58510, b'    return coreShapeValid(prefix.core, kMagicV14, kVersionV14,\n                          (uint16_t)kRecordBytesV14) &&\n'),
        (58806, 58910, b'                           &monsterDrops, &historyWorkspace, notebookWorkspace) &&\n'),
        (59454, 59687, b'           monsterSpatialShapeValid(tail, prefix.core) && historyValid(historyWorkspace,tail) && EspNotebookCheckpoint_valid(notebookWorkspace);\n'),
        (60172, 60237, b''),
        (68352, 68488, b'        fileBytes == kRecordBytesV11 || fileBytes == kRecordBytesV13 || fileBytes == kRecordBytesV14) {\n'),
        (71294, 71349, b'        if(sectionsRead && fileBytes==kRecordBytesV14)\n'),
        (71487, 71688, b''),
        (72055, 72218, b'                          fileBytes==kRecordBytesV14?notebookWorkspace:nullptr);\n'),
        (81009, 81051, b'    if(prefix.core.version==kVersionV14){\n'),
        (81248, 81606, b''),
        (82129, 82239, b'           wroteMonsterDrops == sizeof(monsterDrops) && historyWritten && notebookWritten;\n'),
        (82712, 82747, b'    const uint8_t* segments[8] = {\n'),
        (83168, 83291, b'        reinterpret_cast<const uint8_t*>(notebookWorkspace)\n'),
        (83298, 83328, b'    const size_t sizes[8] = {\n'),
        (83572, 83734, b'        expectedPrefix.core.version==kVersionV14?sizeof(*notebookWorkspace):0U\n'),
        (84027, 84077, b'    for (segment = 0U; segment < 8U; ++segment) {\n'),
        (112619, 112886, b'    memcpy(record.core.magic, kMagicV14, sizeof(kMagicV14));\n    record.core.version = kVersionV14;\n    record.core.recordBytes = (uint16_t)kRecordBytesV14;\n'),
        (114453, 114563, b'                    outProgress, outMonsterDrops, &historyWorkspace, notebookWorkspace);\n'),
        (115493, 115605, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=14 stage=v9-tail-workspace bytes=%u failClosed=yes\\n",\n'),
        (116547, 116780, b'        printf("[NATIVESAVE] SAVE-FAILED path=%s version=14 sections=resources+script+lines+action-removals+crate-transforms+automap+monster-state+monster-topology+monster-position+monster-activation+monster-drops failClosed=yes\\n",\n'),
        (117605, 117740, b'        printf("[MONSTERDROP] SAVE version=14 arena=%08x serial=%u next=%u visible=%u stateFNV=%08x snapshotBytes=%u rng=untouched\\n",\n'),
        (118100, 118175, b'    printf("[MISSIONSTATS] SNAPSHOT dynamicCode=%lu bsp=%lu version=14\\n",\n'),
        (121994, 122388, b'    printf("[NOTE] SAVE version=14 bytes=%u history=exact\\n",(unsigned)notebookWorkspace->length);\n    printf("[NATIVESAVE] HISTORY version=14 known=%u bytes=%u\\n",(unsigned)historyWorkspace.world.lifecycle.orderKnown,(unsigned)sizeof(historyWorkspace));\n'),
        (129779, 130073, b''),
        (138947, 139050, b'        (record->version == kVersionV14 && !EspNativeGameplayNotePrefix_restore(notebookWorkspace)) ||\n'),
        (149380, 150261, b''),
        (150395, 150491, b'           (unsigned)notebookWorkspace->length,record->version==kVersionV14?"exact":"unknown");\n'),
        (150514, 150585, b' * V1..V14 all start with the identical on-disk NativeSaveCore prefix.\n'),
        (152999, 153084, b''),
        (201927, 202146, b'        if(version==kVersionV13){\n'),
        (202539, 202773, b'        prefix.core.recordCrc32=recordCrcV9(prefix,crates,automap,*tail,&progress,&drops,version>=kVersionV13?&historyWorkspace:nullptr,version==kVersionV14?notebookWorkspace:nullptr);\n'),
        (204516, 204778, b'    printf("[MISSION-PREVIEW] PASS version=%u slot=10 bytes=5604 elapsedMs=%lu timeStatus=%u header=exact suffix=exact namespace=CYDTEST\\n",\n           (unsigned)version,(unsigned long)row.elapsedMs,(unsigned)row.elapsedStatus);\n'),
        (206882, 207274, b'    if(!saveNow()||!missionReadAndRestore(kVersionV14,true,1U,expected)||!missionWriteVersionFixture(kVersionV13,false)||!missionReadAndRestore(kVersionV13,true,1U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,true,1U,expected))return false;\n'),
        (207642, 207697, b'    if(!missionWriteVersionFixture(kVersionV14,true)||\n'),
        (208393, 208583, b'    if(!saveNow()||!missionReadAndRestore(kVersionV14,false,0U,expected)||!missionWriteVersionFixture(kVersionV12,false)||!missionReadAndRestore(kVersionV12,false,0U,expected))return false;\n'),
        (210792, 211289, b'    bool ok=EspNotebookCheckpoint_capture(notebookWorkspace,savedNote,sizeof(savedNote)-1U)&&\n'),
        (212868, 213108, b'        ok=EspNotebookCheckpoint_capture(notebookWorkspace,dirtyNote,sizeof(dirtyNote)-1U)&&\n'),
        (214407, 214592, b'        if(version==12U)printf("[CYDTEST] MISSION-RELOAD-SAVE PASS version=14 bytes=6550 slot=10 picked=1 dirtyPicked=2 savedSerial=1 dirtySerial=2 creditDelta=9 namespace=CYDTEST\\n");\n'),
        (215432, 216062, b'        ok=noteOk&&EspNativeGameplayPlayerState_snapshot(&player)&&\n'),
        (216947, 217157, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-RELOAD-LOAD PASS version=%u picked=%s player=exact drops=exact resume=pending removed=1 userIO=0\\n",(unsigned)(version==12U?14U:version),version==12U?"1":"unknown");\n'),
        (218309, 218461, b'        readSlotPreviewCore(kSavePath,&preview)&&preview.version==kVersionV14&&\n        preview.recordBytes==kRecordBytesV14&&preview.targetMapId==1U&&\n'),
        (218904, 219085, b'        printf("[CYDTEST] MISSION-MONSTER-SAVE PASS map=1 version=14 bytes=6550 slot=10 dirtyCredits=7 namespace=CYDTEST secretLine=%u savedSecrets=1 dirtySecrets=0\\n",secretLine);\n'),
        (219689, 219852, b'    if(ok&&*clean)printf("[CYDTEST] MISSION-MONSTER-LOAD PASS map=1 version=14 player=exact resume=pending removed=1 userIO=0 secretLine=%u open=1\\n",secretLine);\n'),
    ]),
    'esp_native_gameplay_player_death.c': ('64329142524d6982523a6f83b52735d87ace1314', 'fe49d12520f1589d2cd1a7b28016c4a23a019d34', [
        (2608, 2699, b''),
        (14860, 15843, b''),
        (23836, 23961, b''),
    ]),
    'esp_inventory_ui.cpp': ('f61714f814bef1cc3119f2590641ba78d138ed36', '95b8937dd80a5d487bf610367bd152e60e93d939', [
        (30, 76, b''),
        (24811, 24855, b'bool statusFooter(Band& b,const EspNativeGameplayPlayerState& p,uint16_t* workspace){\n'),
        (24892, 25102, b'    b.text({169,200,311,210},"ACCESS KEYS",1,EspMainMenuSkin_uiInk());\n    for(unsigned i=0;i<4;++i){\n        const int16_t x=(int16_t)(171+34*i);\n        const EspInventoryRect q={x,211,(int16_t)(x+34),231};\n        if(!overlaps(q,b.top,b.rows))continue;\n        if(!decodeStatus(30U+i,workspace,680,960))return false;\n        for(int y=q.t>b.top?q.t:b.top;y<q.b&&y<b.top+b.rows;++y)\n            memcpy(b.p+(y-b.top)*W+q.l,workspace+(y-q.t)*34,34U*sizeof(uint16_t));\n        if(!(p.keys&(1UL<<i)))b.dim(q);\n    }\n    return true;\n'),
        (47188, 47259, b' * same 5-row body band plus a bounded key sprite workspace (5120 B total). */\n'),
        (47873, 47962, b'    const unsigned scratchBytes=status?(unsigned)ESP_LU_BYTES:Scratch,before=heap_caps_get_free_size(MALLOC_CAP_8BIT);\n'),
        (48468, 48542, b''),
        (49254, 49310, b'            if(status&&top>=190&&!statusFooter(b,*p,scratch+Pixels)){ok=false;break;}\n'),
    ]),
}

def restore_pre_v15(name, data):
    if name not in EDITS:
        return data
    current, previous, edits = EDITS[name]
    def sha(b):
        return hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest()
    if sha(data)==previous:
        return data
    assert sha(data)==current, (name,"V15 source drift")
    for start,end,old in reversed(edits):
        data=data[:start]+old+data[end:]
    assert sha(data)==previous, (name,"V15 inverse drift")
    return data
