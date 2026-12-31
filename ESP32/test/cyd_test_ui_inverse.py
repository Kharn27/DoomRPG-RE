#!/usr/bin/env python3
"""P7h5c: exact inverse to pre-consolidation LOAD UI source."""
import hashlib
MIGRATIONS = {
    "ESP32/src/esp_load_save_ui.cpp": [
    [
        "bool compareDraw(const EspLoadSaveReport& r,uint8_t* fast,uint8_t* slow,size_t capacity) {\n    BaseRomReader base;\n    RomReader pack{kLoadPackRom,sizeof(kLoadPackRom),0};\n    File referenceBase,reference;\n    bool ok=(r.pulseOnly || openExact(referenceBase,\"/doomrpg/img/load_save/base_p3.rgb565\",kBaseBytes)) &&\n        openExact(reference,\"/doomrpg/img/load_save/overlays_p3.rgb565\",kPackBytes);\n    unsigned fastReads=0,slowReads=0,bands=0;\n    uint32_t cursor=UINT32_MAX;\n    DrawTiming t;\n    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r.focus;\n    const int first=r.pulseOnly?(rowTop/B)*B:0;\n    const int end=r.pulseOnly?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;\n    auto* a=reinterpret_cast<uint16_t*>(fast);\n    auto* b=reinterpret_cast<uint16_t*>(slow);\n    for(int top=first;ok && top<end;top+=B){\n        if(r.pulseOnly)memset(fast,0,kBandBytes);\n        else {\n            ok=readRaw(base,fast,kBandBytes,fastReads,t) &&\n               checkCrc(fast,kBandBytes,kLoadBaseCrc[top/B],t) &&\n               referenceCrc(fast,kBandBytes)==kLoadBaseCrc[top/B];\n            ++slowReads; // same base bytes, one logical read per path\n        }\n        if(!ok)break;\n        if(r.pulseOnly)memset(slow,0,kBandBytes);\n        else ok=referenceBase.read(slow,kBandBytes)==kBandBytes &&\n            referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&\n            memcmp(fast,slow,kBandBytes)==0;\n        if(!ok)break;\n        ok=composeOverlays(pack,a,fast+kBandBytes,capacity,cursor,top,r,fastReads,t) &&\n           referenceOverlays(reference,b,slow+kBandBytes,top,r,slowReads);\n        if(!ok)break;\n        paint(a,top,r);paint(b,top,r);\n        ok=memcmp(fast,slow,kBandBytes)==0;\n        if(ok)++bands;\n    }\n    if(referenceBase)referenceBase.close();\n    if(reference)reference.close();\n    ok=ok && bands==(unsigned)((end-first)/B) &&\n        base.decodedBands==(r.pulseOnly?0U:bands) &&\n        (capacity==kOverlayBytes?fastReads==slowReads:fastReads<slowReads);\n    Serial.printf(CYD_TEST_WIRE(\"[CYDTEST] LOADUI-RGB %s page=%u mode=%s pulse=%u bright=%u bands=%u fastReads=%u rowReads=%u capacity=%u fastSource=ROM referenceSource=SD userIO=0\\n\", \"[CYDTEST] W1 1102 %s %u %s %u %u %u %u %u %u !\\n\"),\n        ok?\"PASS\":\"FAIL\",(unsigned)r.page+1U,r.saving?\"SAVE\":\"LOAD\",(unsigned)r.pulseOnly,\n        (unsigned)r.bright,bands,fastReads,slowReads,(unsigned)capacity);\n    return ok;\n}\n// Bytewise old/new oracle: reconstruct the new screen using only the\n// planned dirty bands; every omitted band must equal the previous image.\nbool compareSelection(const EspLoadSaveReport& old,const EspLoadSaveReport& next,\n                      uint8_t* fast,uint8_t* slow){\n    const uint32_t mask=selectionBands(old,next);\n    BaseRomReader base;\n    RomReader pack{kLoadPackRom,sizeof(kLoadPackRom),0};\n    File referenceBase,reference;\n    bool ok=mask!=kAllBands && openExact(referenceBase,\"/doomrpg/img/load_save/base_p3.rgb565\",kBaseBytes) &&\n        openExact(reference,\"/doomrpg/img/load_save/overlays_p3.rgb565\",kPackBytes);\n    unsigned reads=0,refReads=0,bands=0,skips=0;\n    uint32_t cursor=UINT32_MAX,baseCursor=0;\n    DrawTiming t;\n    for(int top=0;ok && top<H;top+=B){\n        const bool dirty=(mask&(1U<<(top/B)))!=0;\n        ok=readBaseBand(base,fast,top,baseCursor,reads,t);\n        if(!ok)break;\n        ok=referenceBase.read(slow,kBandBytes)==kBandBytes &&\n           referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&\n           memcmp(fast,slow,kBandBytes)==0;\n        if(!ok)break;\n        // Actual regional reader must also cope with gaps in the base.\n        if(dirty){baseCursor=UINT32_MAX;ok=readBaseBand(base,fast,top,baseCursor,reads,t);}\n        const EspLoadSaveReport& retained=dirty?next:old;\n        ok=ok && composeOverlays(pack,reinterpret_cast<uint16_t*>(fast),fast+kBandBytes,\n                   kBatchOverlayBytes,cursor,top,next,reads,t) &&\n           referenceOverlays(reference,reinterpret_cast<uint16_t*>(slow),slow+kBandBytes,\n                   top,retained,refReads);\n        if(!ok)break;\n        paint(reinterpret_cast<uint16_t*>(fast),top,next);\n        paint(reinterpret_cast<uint16_t*>(slow),top,retained);\n        ok=memcmp(fast,slow,kBandBytes)==0;\n        if(dirty)++bands;else ++skips;\n    }\n    if(referenceBase)referenceBase.close();\n    if(reference)reference.close();\n    ok=ok && bands+skips==30U && skips>0U;\n    Serial.printf(CYD_TEST_WIRE(\"[CYDTEST] LOADUI-REGION %s page=%u mode=%s mask=%08lx bands=%u skipped=%u fastSource=ROM referenceSource=SD userIO=0\\n\", \"[CYDTEST] W1 1103 %s %u %s %08lx %u %u !\\n\"),\n                  ok?\"PASS\":\"FAIL\",(unsigned)next.page+1U,next.saving?\"SAVE\":\"LOAD\",\n                  (unsigned long)mask,bands,skips);\n    return ok;\n}\n",
        "// Shared diagnostic transaction. The original SD reference, bitwise CRC,\n// exact pixel oracle and regional re-read remain independent of ROM painting.\n// A failed dirty re-read or overlay must never be replaced by pixel equality.\n__attribute__((noinline,noclone))\nbool compareFrame(const EspLoadSaveReport& r,const EspLoadSaveReport* old,\n                  uint8_t* fast,uint8_t* slow,size_t capacity) {\n    const bool regional=old!=nullptr;\n    const uint32_t mask=regional?selectionBands(*old,r):0U;\n    const bool pulse=!regional && r.pulseOnly;\n    BaseRomReader base;\n    RomReader pack{kLoadPackRom,sizeof(kLoadPackRom),0};\n    File referenceBase,reference;\n    bool ok=(!regional || mask!=kAllBands) &&\n        (pulse || openExact(referenceBase,\"/doomrpg/img/load_save/base_p3.rgb565\",kBaseBytes)) &&\n        openExact(reference,\"/doomrpg/img/load_save/overlays_p3.rgb565\",kPackBytes);\n    unsigned fastReads=0,slowReads=0,bands=0,skips=0;\n    uint32_t cursor=UINT32_MAX,baseCursor=0;\n    DrawTiming t;\n    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r.focus;\n    const int first=pulse?(rowTop/B)*B:0;\n    const int end=pulse?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;\n    auto* a=reinterpret_cast<uint16_t*>(fast);\n    auto* b=reinterpret_cast<uint16_t*>(slow);\n    for(int top=first;ok && top<end;top+=B){\n        const bool dirty=regional && (mask&(1U<<(top/B)))!=0;\n        if(regional)ok=readBaseBand(base,fast,top,baseCursor,fastReads,t);\n        else if(pulse)memset(fast,0,kBandBytes);\n        else {\n            ok=readRaw(base,fast,kBandBytes,fastReads,t) &&\n               checkCrc(fast,kBandBytes,kLoadBaseCrc[top/B],t) &&\n               referenceCrc(fast,kBandBytes)==kLoadBaseCrc[top/B];\n            ++slowReads; // same logical base read as historical full oracle\n        }\n        if(!ok)break;\n        if(pulse)memset(slow,0,kBandBytes);\n        else ok=referenceBase.read(slow,kBandBytes)==kBandBytes &&\n            referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&\n            memcmp(fast,slow,kBandBytes)==0;\n        if(!ok)break;\n        // Real regional reader must also cope with gaps in the base.\n        if(dirty){\n            baseCursor=UINT32_MAX;\n            if(!readBaseBand(base,fast,top,baseCursor,fastReads,t)){ok=false;break;}\n        }\n        const EspLoadSaveReport& retained=regional&&!dirty?*old:r;\n        ok=composeOverlays(pack,a,fast+kBandBytes,capacity,cursor,top,r,fastReads,t) &&\n           referenceOverlays(reference,b,slow+kBandBytes,top,retained,slowReads);\n        if(!ok)break;\n        paint(a,top,r);paint(b,top,retained);\n        ok=memcmp(fast,slow,kBandBytes)==0;\n        if(regional){\n            if(dirty)++bands;else ++skips;\n        }else if(ok)++bands;\n    }\n    if(referenceBase)referenceBase.close();\n    if(reference)reference.close();\n    if(regional){\n        ok=ok && bands+skips==30U && skips>0U;\n        Serial.printf(CYD_TEST_WIRE(\"[CYDTEST] LOADUI-REGION %s page=%u mode=%s mask=%08lx bands=%u skipped=%u fastSource=ROM referenceSource=SD userIO=0\\n\", \"[CYDTEST] W1 1103 %s %u %s %08lx %u %u !\\n\"),\n                      ok?\"PASS\":\"FAIL\",(unsigned)r.page+1U,r.saving?\"SAVE\":\"LOAD\",\n                      (unsigned long)mask,bands,skips);\n    }else{\n        ok=ok && bands==(unsigned)((end-first)/B) &&\n            base.decodedBands==(r.pulseOnly?0U:bands) &&\n            (capacity==kOverlayBytes?fastReads==slowReads:fastReads<slowReads);\n        Serial.printf(CYD_TEST_WIRE(\"[CYDTEST] LOADUI-RGB %s page=%u mode=%s pulse=%u bright=%u bands=%u fastReads=%u rowReads=%u capacity=%u fastSource=ROM referenceSource=SD userIO=0\\n\", \"[CYDTEST] W1 1102 %s %u %s %u %u %u %u %u %u !\\n\"),\n            ok?\"PASS\":\"FAIL\",(unsigned)r.page+1U,r.saving?\"SAVE\":\"LOAD\",(unsigned)r.pulseOnly,\n            (unsigned)r.bright,bands,fastReads,slowReads,(unsigned)capacity);\n    }\n    return ok;\n}\n",
        1
    ],
    [
        "compareDraw(r,fast,slow,kBatchOverlayBytes)",
        "compareFrame(r,nullptr,fast,slow,kBatchOverlayBytes)",
        3
    ],
    [
        "compareDraw(r,fast,slow,kOverlayBytes)",
        "compareFrame(r,nullptr,fast,slow,kOverlayBytes)",
        1
    ],
    [
        "compareSelection(r,next,fast,slow)",
        "compareFrame(next,&r,fast,slow,kBatchOverlayBytes)",
        2
    ]
]
}
# P7h5c-b admission is inverted first, preserving the original P7h5c blob.
MIGRATIONS["ESP32/src/esp_load_save_ui.cpp"].append(["CydTestResult setupUi(void*,uint8_t id){\n    return id>=1U && id<=8U && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;\n}","CydTestResult setupUi(void*,uint8_t id){\n    return CydTestFixture_idleCase(id,14U);\n}",1])
# SAVE/LOAD presentation polish: preserve both immutable historical blobs.
LOAD_SAVE_POLISH = [
  [
    "if(old.focus!=next.focus)mask|=bandsFor(64,170);",
    "if(old.focus!=next.focus || old.selected!=next.selected)mask|=bandsFor(64,170);",
    1
  ],
  [
    "text(band,top,v,55,y+4,188,9,12,white);\n            text(band,top,row.map,70,y+20,188,8,11,green);",
    "text(band,top,row.map,55,y+4,188,9,12,white);\n            text(band,top,v,70,y+20,188,8,11,green);",
    1
  ],
  [
    "    const EspLoadSaveRow& selected=r.rows[r.focus];\n    const bool known=selected.status==ESP_LOAD_SAVE_HEADER;\n    snprintf(v,sizeof(v),\"SLOT %02u\",(unsigned)selected.slot);\n    text(band,top,v,206,64,306,8,10,amber,true);\n    if(known)formatSlotDuration(selected,v,sizeof(v));\n    else strcpy(v,selected.status==ESP_LOAD_SAVE_EMPTY?\"VIDE\":\"INVALIDE\");\n    text(band,top,v,206,80,306,8,11,\n         known && selected.elapsedStatus!=ESP_LOAD_SAVE_TIME_UNKNOWN?green:grey,true);\n    const char* labels[]={\"SANTE\",\"ARMURE\",\"CREDITS\"};\n    for(int i=0;i<3;++i){\n        if(!known)strcpy(v,\"--\");\n        else if(i==0)snprintf(v,sizeof(v),\"%u/%u\",(unsigned)selected.hp,(unsigned)selected.maxHp);\n        else if(i==1)snprintf(v,sizeof(v),\"%u/%u\",(unsigned)selected.armor,(unsigned)selected.maxArmor);\n        else snprintf(v,sizeof(v),\"%lu\",(unsigned long)selected.credits);\n        text(band,top,labels[i],222,104+14*i,265,6,9,white);\n        const int a=strlen(v)>7?4:6;\n        text(band,top,v,267,104+14*i,309,a,9,known?green:grey,true);\n    }\n    const char* prompt=r.rejected?\"SAVE INVALIDE\":!r.armed?\"CHOISIR SLOT\":\n        !r.saving?\"CONFIRMER LOAD\":selected.status==ESP_LOAD_SAVE_EMPTY?\"CONFIRMER SAVE\":\"ECRASER SAVE\";\n    text(band,top,prompt,204,160,308,7,10,amber,true);\n",
    "    if(r.selected){\n        const EspLoadSaveRow& selected=r.rows[r.focus];\n        const bool known=selected.status==ESP_LOAD_SAVE_HEADER;\n        snprintf(v,sizeof(v),\"SLOT %02u\",(unsigned)selected.slot);\n        text(band,top,v,206,64,306,8,10,amber,true);\n        if(known)formatSlotDuration(selected,v,sizeof(v));\n        else strcpy(v,selected.status==ESP_LOAD_SAVE_EMPTY?\"VIDE\":\"INVALIDE\");\n        text(band,top,v,206,80,306,8,11,\n             known && selected.elapsedStatus!=ESP_LOAD_SAVE_TIME_UNKNOWN?green:grey,true);\n        const char* labels[]={\"SANTE\",\"ARMURE\",\"CREDITS\"};\n        for(int i=0;i<3;++i){\n            if(!known)strcpy(v,\"--\");\n            else if(i==0)snprintf(v,sizeof(v),\"%u/%u\",(unsigned)selected.hp,(unsigned)selected.maxHp);\n            else if(i==1)snprintf(v,sizeof(v),\"%u/%u\",(unsigned)selected.armor,(unsigned)selected.maxArmor);\n            else snprintf(v,sizeof(v),\"%lu\",(unsigned long)selected.credits);\n            text(band,top,labels[i],222,104+14*i,265,6,9,white);\n            const int a=strlen(v)>7?4:6;\n            text(band,top,v,267,104+14*i,309,a,9,known?green:grey,true);\n        }\n        const char* prompt=r.rejected?\"SAVE INVALIDE\":!r.armed?\"CHOISIR SLOT\":\n            !r.saving?\"CONFIRMER LOAD\":selected.status==ESP_LOAD_SAVE_EMPTY?\"CONFIRMER SAVE\":\"ECRASER SAVE\";\n        text(band,top,prompt,204,160,308,7,10,amber,true);\n    }\n",
    1
  ],
  [
    "r.armed=1U;r.bright=1U;r.loadEnabled=1U;",
    "r.armed=1U;r.bright=1U;r.loadEnabled=1U;r.selected=1U;",
    1
  ]
]
MIGRATIONS["ESP32/src/esp_load_save_ui.cpp"].extend(LOAD_SAVE_POLISH)
LOAD_SAVE_EXPANSION = [
  [
    "    r.page=(id-1U)%4U;\n    r.saving=id>4U;\n    r.focus=r.page==3U?0U:(id-1U)%3U;",
    "    // Retain original case IDs 1..8; append pages 5..7 for LOAD then SAVE.\n    r.page=id<=8U?(id-1U)%4U:4U+(id-9U)%3U;\n    r.saving=(id>=5U && id<=8U) || id>=12U;\n    r.focus=(r.page==3U || r.page==ESP_LOAD_SAVE_PAGES-1)?0U:(id-1U)%3U;",
    1
  ],
  [
    "\"load_ui_rgb\",8,",
    "\"load_ui_rgb\",14,",
    1
  ]
]
MIGRATIONS["ESP32/src/esp_load_save_ui.cpp"].extend(LOAD_SAVE_EXPANSION)
MIGRATIONS["ESP32/src/cyd_test_save_suite.cpp"] = [
    ["id<=10U","id<=ESP_LOAD_SAVE_SLOTS",1],
    ['"save_isolation",10,','"save_isolation",ESP_LOAD_SAVE_SLOTS,',1],
]
SOURCE_BLOBS = {"ESP32/src/esp_load_save_ui.cpp": "9d739343eb2234bcfb1762fb4020fa5f67cfc401"}
def restore_ui(path, source):
    for old,new,count in reversed(MIGRATIONS.get(path, ())):
        assert source.count(new)==count, ("missing or changed UI executor leaf",path,new)
        source=source.replace(new,old)
    if path in SOURCE_BLOBS:
        data=source.encode()
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==SOURCE_BLOBS[path],path
    return source
