/* Actual production SV1 reader against the indexed PNG fixture emitted by
 * sprite_variant_import_host.py. No PAK/SDK stub reaches gameplay. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_native_sprite_variant.h"

typedef struct Fixture_s {
    uint8_t bytes[8192];
    uint32_t size;
    uint32_t failOffset;
} Fixture;

static Fixture f;
static EspNativeSpriteVariantInfo info;
static uint8_t mask[512], texels[2048], expected[4096];
static uint16_t palette[16], prefix[65];
static uint32_t active, packed;

static uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1]<<8U) |
        ((uint32_t)p[2]<<16U) | ((uint32_t)p[3]<<24U);
}

static uint16_t le16(const uint8_t* p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1]<<8U));
}

static int readFixture(void* context, uint32_t offset, void* dst,
                       uint32_t bytes) {
    Fixture* src = context;
    if (offset == src->failOffset || offset > src->size ||
        bytes > src->size-offset) return 0;
    memcpy(dst, src->bytes+offset, bytes);
    return 1;
}

static int frame(unsigned i, unsigned x, unsigned y,
                 unsigned w, unsigned h) {
    return EspNativeSpriteVariant_readFrame(
        &info, readFixture, &f, i, (uint8_t)x, (uint8_t)y,
        (uint8_t)w, (uint8_t)h, mask, sizeof(mask),
        texels, sizeof(texels), palette, prefix, &active, &packed);
}

static void testSelection(void) {
    EspNativeGameplayMonsterRecord monster = {0}, saved;
    unsigned logical, type, subtype, alt, alive;
    for (logical=0; logical<256; ++logical) {
        monster.defTile=(uint16_t)logical;
        for (type=0; type<3; ++type) {
            for (subtype=0; subtype<14; ++subtype) {
                monster.subtype=(uint8_t)subtype;
                for (alt=0; alt<3; ++alt) {
                    monster.alternateAttack=(uint8_t)alt;
                    for (alive=0; alive<2; ++alive) {
                        monster.alive=(uint8_t)alive;
                        saved=monster;
                        assert(EspNativeSpriteVariant_select(
                            (uint16_t)logical, (uint8_t)type,
                            (uint8_t)subtype, &monster) ==
                            ((logical>=17 && logical<=19 && type==1 &&
                              subtype==0 && alt==1) ?
                                ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY :
                                ESP_NATIVE_SPRITE_VARIANT_ORIGINAL));
                        assert(memcmp(&saved,&monster,sizeof(saved))==0);
                    }
                }
            }
        }
    }
    monster.defTile=17U;
    monster.subtype=0U;
    monster.alternateAttack=1U;
    assert(EspNativeSpriteVariant_select(18,1,0,&monster)==ESP_NATIVE_SPRITE_VARIANT_ORIGINAL);
    assert(EspNativeSpriteVariant_select(17,1,0,NULL)==ESP_NATIVE_SPRITE_VARIANT_ORIGINAL);
    monster.subtype=1U;
    assert(EspNativeSpriteVariant_select(17,1,0,&monster)==ESP_NATIVE_SPRITE_VARIANT_ORIGINAL);
    assert(EspNativeSpriteVariant_entryName(ESP_NATIVE_SPRITE_VARIANT_ORIGINAL)==NULL);
    assert(strcmp(EspNativeSpriteVariant_entryName(ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY),
                  "variants/shotgun_guy.bin")==0);
}

static void testPixels(FILE* pixels) {
    uint8_t expectedPalette[32], geo[4];
    unsigned i, x, y, j, n;
    assert(fread(expectedPalette,1,32,pixels)==32);
    for (i=0; i<7; ++i) {
        const uint8_t* d=f.bytes+20U+i*16U;
        assert(fread(geo,1,4,pixels)==4);
        const unsigned w=geo[2], h=geo[3], pitch=(h+7U)/8U;
        assert(w*h<=sizeof(expected));
        assert(fread(expected,1,w*h,pixels)==w*h);
        assert(frame(i,geo[0],geo[1],w,h));
        assert(prefix[0]==0U);
        n=0U;
        for(x=0;x<w;++x) {
            assert(prefix[x]==n);
            for(y=0;y<h;++y) {
                unsigned v=16U;
                if((mask[x*pitch+y/8U]>>(y%8U))&1U) {
                    v=(texels[n/2U]>>(4U*(n&1U)))&15U;
                    ++n;
                }
                assert(expected[y*w+x]==v);
            }
            assert(prefix[x+1U]==n);
        }
        assert(active==n && packed==(n+1U)/2U && packed==le16(d+14));
        for(j=0;j<16;++j) assert(palette[j]==le16(expectedPalette+2*j));
    }
    assert(fgetc(pixels)==EOF);
    assert(memcmp(f.bytes+20+16,f.bytes+20+5*16,16)==0);
}

static void testFaults(void) {
    EspNativeSpriteVariantInfo invalid;
    uint8_t saved[16], old;
    uint32_t maskOffset=le32(f.bytes+24U), texOffset=le32(f.bytes+28U);
    const uint32_t failures[]={20U,132U,maskOffset,texOffset};
    unsigned i;
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size-1U,17,7,&invalid));
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size,18,7,&invalid));
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size,17,6,&invalid));
    old=f.bytes[0]; f.bytes[0]^=1U;
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size,17,7,&invalid));
    f.bytes[0]=old;
    f.failOffset=20U;
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size,17,7,&invalid));
    f.failOffset=UINT32_MAX;
    memcpy(saved,f.bytes+20U+3U*16U,16U);
    memcpy(f.bytes+20U+3U*16U,f.bytes+20U,16U);
    f.bytes[20U+3U*16U]++; /* same range, non-identical geometry */
    assert(!EspNativeSpriteVariant_open(readFixture,&f,f.size,17,7,&invalid));
    memcpy(f.bytes+20U+3U*16U,saved,16U);
    assert(!frame(0,15,9,50,55));
    assert(!frame(7,14,9,50,55));
    assert(!EspNativeSpriteVariant_readFrame(
        &info, readFixture, &f, 0,14,9,50,55,
        mask,349U,texels,sizeof(texels),palette,prefix,&active,&packed));
    for(i=0;i<sizeof(failures)/sizeof(failures[0]);++i) {
        f.failOffset=failures[i];
        assert(!frame(0,14,9,50,55));
    }
    f.failOffset=UINT32_MAX;
    old=f.bytes[maskOffset+6U];
    f.bytes[maskOffset+6U]|=0x80U; /* 55 live rows, one padding bit */
    assert(!frame(0,14,9,50,55));
    f.bytes[maskOffset+6U]=old;
    assert(frame(0,14,9,50,55)); /* no retained failure or stale output */
    assert(active==1042U && packed==521U);
}

int main(int argc, char** argv) {
    FILE* asset;
    FILE* pixels;
    assert(argc==3);
    asset=fopen(argv[1],"rb");
    pixels=fopen(argv[2],"rb");
    assert(asset!=NULL && pixels!=NULL);
    f.size=(uint32_t)fread(f.bytes,1,sizeof(f.bytes),asset);
    assert(f.size==5019U && fgetc(asset)==EOF);
    fclose(asset);
    f.failOffset=UINT32_MAX;
    assert(EspNativeSpriteVariant_open(readFixture,&f,f.size,17,7,&info));
    testSelection();
    testPixels(pixels);
    fclose(pixels);
    testFaults();
    puts("[SPRITEVARIANT] host PASS: real 7-frame PNG pixel/palette parity, alias, 3 grades, dead/restore-style records, read and corruption matrix");
    return 0;
}
