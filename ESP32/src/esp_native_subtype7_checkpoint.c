#include "esp_native_subtype7_checkpoint.h"
#include <string.h>

static void put16(uint8_t* p,uint16_t v) {
    p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);
}
static uint16_t get16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));
}
static void put32(uint8_t* p,uint32_t v) {
    put16(p,(uint16_t)v);put16(p+2,(uint16_t)(v>>16));
}
static uint32_t get32(const uint8_t* p) {
    return (uint32_t)get16(p)|((uint32_t)get16(p+2)<<16);
}
int EspNativeSubtype7Checkpoint_encode(const EspNativeSubtype7Catalog* image,
                                      uint8_t* out,size_t bytes) {
    if (!image || !out || bytes!=ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES ||
        !EspNativeSubtype7Catalog_valid(image,image->arenaFNV)) return 0;
    uint8_t payload[ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES]={0};
    put32(payload,image->arenaFNV);
    put16(payload+4,image->spriteCount);
    put16(payload+6,image->count);
    for (unsigned i=0;i<image->count;++i) {
        uint8_t* p=payload+8U+4U*i;
        put16(p,image->records[i].parentSprite);
        p[2]=image->records[i].parentDef;
        p[3]=image->records[i].flags;
    }
    memcpy(out,payload,sizeof payload);
    return 1;
}
int EspNativeSubtype7Checkpoint_decode(const uint8_t* data,size_t bytes,
    const EspNativeSubtype7Catalog* canonical,EspNativeSubtype7Catalog* out) {
    if (!data || !canonical || !out ||
        bytes!=ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES ||
        !EspNativeSubtype7Catalog_valid(canonical,canonical->arenaFNV)) return 0;
    EspNativeSubtype7Catalog image={0};
    image.arenaFNV=get32(data);
    image.spriteCount=get16(data+4);
    image.count=get16(data+6);
    if (image.arenaFNV!=canonical->arenaFNV ||
        image.spriteCount!=canonical->spriteCount ||
        image.count!=canonical->count) return 0;
    for (unsigned i=0;i<ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY;++i) {
        const uint8_t* p=data+8U+4U*i;
        image.records[i].parentSprite=get16(p);
        image.records[i].parentDef=p[2];
        image.records[i].flags=p[3];
        if (image.records[i].parentSprite!=canonical->records[i].parentSprite ||
            image.records[i].parentDef!=canonical->records[i].parentDef) return 0;
    }
    if (!EspNativeSubtype7Catalog_valid(&image,canonical->arenaFNV)) return 0;
    *out=image;
    return 1;
}
