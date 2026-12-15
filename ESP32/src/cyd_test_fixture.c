#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_fixture.h"
#include <esp_heap_caps.h>
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_map_events.h"
#include "esp_asset_pack.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
static const CydTestMapWitness witnesses[ESP_MAP_CATALOG_COUNT]={
    {21823,0x623f34e4U,14095,0xc3882516U,223,480,344,904,64},
    {16521,0xf60dfb2bU,12476,0x82d2ee25U,187,448,278,477,192},
    {18777,0xf39f0256U,14619,0xe1cc1826U,283,500,377,93,128},
    {19615,0x08b56a9eU,14260,0x8ebd1b09U,209,524,342,638,64},
    {21628,0x14e47619U,15893,0xf674ae16U,287,572,408,880,128},
    {25706,0x58fbefaeU,18110,0x3626820dU,335,592,504,892,128},
    {23860,0x867c5466U,17908,0xb7bfe544U,325,638,336,120,0},
    {20841,0x2ab2d682U,17400,0xcec370ddU,349,676,354,764,0},
    {21051,0x4a2c5800U,8867,0xbc432a0fU,77,207,48,943,64},
    {15496,0x04cf8f8aU,12342,0xce8d49c7U,155,474,215,665,128},
    {3294,0x548142eaU,3345,0x892f55ebU,1,4,179,73,0},
    {13978,0x982c391dU,13179,0x1dfcf8c7U,163,527,251,229,192},
    {3044,0x39999137U,3095,0x303e28b1U,17,28,49,878,64}
};
const CydTestMapWitness* CydTestFixture_witness(uint8_t id) {
    return EspMapCatalog_isValidId(id)?&witnesses[id-ESP_MAP_CATALOG_FIRST_ID]:NULL;
}
static int packIdle(void) {
    return !EspAssetPack_isOpen() && !EspAssetPack_isResident() &&
        !EspAssetPack_isSourceProbeActive() && !EspAssetPack_isMapFlashActive();
}
int CydTestFixture_idle(void) { return packIdle() && !EspMapRuntime_isLoaded(); }
/* The UI suites share read-only admission and final exact checks, not a
 * synthetic render path. In particular Arsenal retains both real draws before
 * comparison, and Hub retains its single pre-loop heap baseline. */
__attribute__((noinline,noclone))
CydTestResult CydTestFixture_idleCase(uint8_t id,uint8_t count) {
    return id>=1U && id<=count && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;
}
int CydTestFixture_idleTeardown(void* context,uint8_t id) {
    (void)context;(void)id;
    return CydTestFixture_idle();
}
__attribute__((noinline,noclone))
int CydTestFixture_uiPlayerExact(const EspNativeGameplayPlayerState* before,
    const EspNativeGameplayPlayerState* after,const unsigned* heap) {
    return memcmp(before,after,sizeof(*after))==0 &&
        (!heap || *heap==heap_caps_get_free_size(MALLOC_CAP_8BIT));
}
/* Called only after our own successful open from an idle boundary. The first
 * default PAK open can activate the verified boot cache (MAPFLASH V5).
 * Close our logical lease first, then deactivate ONLY the backing acquired
 * by this operation. Deactivation is RAM metadata only, never flash erase. */
static int closeOwnedPack(void) {
    const int acquiredFlash=EspAssetPack_isMapFlashActive();
    EspAssetPack_close();
    if(acquiredFlash && !EspAssetPack_isOpen() && !EspAssetPack_isResident() &&
       !EspAssetPack_isSourceProbeActive()) {
        EspAssetPack_mapFlashDeactivate();
        printf("[CYDTEST] BACKING bootFlash=1 closed=%u deactivated=%u\n",
            (unsigned)!EspAssetPack_isOpen(),(unsigned)!EspAssetPack_isMapFlashActive());
    }
    return packIdle();
}
/* The runtime-only suite promises an actual SD source inventory, not merely
 * a verified flash copy. After the one boot adoption, reopen from SD.
 * Refuse a pre-existing foreign backing and a repeated adoption. */
static int openSdPack(void) {
    if(!packIdle() || !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    if(!EspAssetPack_isMapFlashActive()) return 1;
    if(!closeOwnedPack() || !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    if(!EspAssetPack_isMapFlashActive()) {
        printf("[CYDTEST] BACKING SD-REOPEN PASS\n");
        return 1;
    }
    (void)closeOwnedPack();
    printf("[CYDTEST] ASSERT FAIL check=repeated_boot_adoption\n");
    return 0;
}
static int inventoryMatches(const CydTestFixture* f,const CydTestMapWitness* w) {
    const EspBspInventory* i=&f->inventory;
    return w && i->sourceBytes==w->bytes && i->consumedBytes==w->bytes &&
        i->crc32==w->crc && i->expectedCrc32==w->crc && i->trailingBytes==0U &&
        i->plan.persistentBytes==w->arena && i->nodes==w->nodes &&
        i->lines==w->lines && i->mapSprites==w->sprites &&
        i->spawnIndex==w->spawn && i->spawnDirection==w->angle &&
        !i->lineTextureIdsAbove255 && !i->textureResourceIdsAbove255 &&
        !i->spriteResourceIdsAbove255;
}
int CydTestFixture_inventory(CydTestFixture* f,uint8_t id) {
    const CydTestMapWitness* w=CydTestFixture_witness(id);
    if(!f || f->ownsRuntime || !w || !CydTestFixture_idle()) return 0;
    memset(f,0,sizeof(*f));
    f->mapId=id;
    if(!openSdPack()) return 0;
    f->pakBytes=EspAssetPack_fileSize();
    f->pakData=EspAssetPack_dataOffset();
    const int entries=EspAssetPack_entryCount();
    f->pakEntries=entries>0?(uint32_t)entries:0U;
    const int ok=f->pakEntries && f->pakData && f->pakBytes>f->pakData &&
        EspBspReader_inventoryPackEntry(EspMapCatalog_nameForId(id),&f->inventory);
    const int closed=closeOwnedPack();
    return ok && closed && CydTestFixture_idle() && inventoryMatches(f,w);
}
int CydTestFixture_matches(const CydTestFixture* f) {
    return f && f->ownsRuntime && CydTestFixture_matchesRuntime(f);
}
/* Read-only oracle, usable by a distinct owner of a resident arena.
 * Never grant permission to release the other owner's runtime. */
static int matchesArena(const CydTestFixture* f) {
    if(!f) return 0;
    const CydTestMapWitness* w=CydTestFixture_witness(f->mapId);
    const EspMapRuntimeView* v=EspMapRuntime_view();
    if(!w || !v || !v->arena || v->arenaBytes!=w->arena ||
       v->sourceBytes!=w->bytes || v->sourceCrc32!=w->crc ||
       v->nodeCount!=w->nodes || v->lineCount!=w->lines || v->mapSpriteCount!=w->sprites ||
       v->arenaFNV1a!=w->fnv) return 0;
    uint32_t hash=2166136261U;
    for(uint32_t n=0;n<v->arenaBytes;++n) hash=(hash^v->arena[n])*16777619U;
    return hash==w->fnv;
}
int CydTestFixture_matchesRuntime(const CydTestFixture* f) {
    return packIdle()&&matchesArena(f);
}
int CydTestFixture_matchesResidentRuntime(const CydTestFixture* f) {
    // Read-only witness for an exclusive live-session lease. Unlike the
    // immutable fixture, a healthy live session deliberately retains PAK
    // backing between logical opens. Never grant teardown rights here.
    return !EspAssetPack_isOpen()&&EspAssetPack_isResident()&&
        !EspAssetPack_isSourceProbeActive()&&matchesArena(f);
}
int CydTestFixture_acquire(CydTestFixture* f) {
    if(!f || f->ownsRuntime || !CydTestFixture_idle() ||
       !inventoryMatches(f,CydTestFixture_witness(f->mapId))) return 0;
    if(!openSdPack()) return 0;
    /* Runtime loader borrows this explicitly opened PAK, then returns it
     * still open. Keep ownership local even if the native load fails. */
    const int identity=EspAssetPack_fileSize()==f->pakBytes &&
        EspAssetPack_dataOffset()==f->pakData &&
        EspAssetPack_entryCount()==(int)f->pakEntries;
    int loaded=0;
    if(identity) {
        f->ownsRuntime=1U;
        loaded=EspMapRuntime_loadPackEntry(EspMapCatalog_nameForId(f->mapId),&f->inventory);
    }
    const int closed=closeOwnedPack();
    return identity && loaded && closed && CydTestFixture_matches(f);
}
int CydTestFixture_release(CydTestFixture* f) {
    if(!f) return 0;
    if(f->ownsRuntime) {
        EspMapRuntime_reset();
        f->ownsRuntime=0U;
    }
    return CydTestFixture_idle(); /* Never tear down a foreign PAK/flash/session. */
}
/* #496 P2 has seven live cases over these three immutable descriptors.
 * Deduplicate the descriptors, NOT the future live-case assertions. */
static int descriptorWitness(uint16_t tile,uint16_t event,uint16_t first,uint8_t count) {
    EspMapEventRef ref;
    EspMapEventDescriptor d;
    EspMapByteCode a,b;
    if(!EspMapEvents_findByTile(tile,&ref) || ref.index!=event ||
       !EspMapEvents_describe(&ref,&d) || d.eventIndex!=event ||
       d.tileIndex!=tile || d.firstCommandIndex!=first || d.commandCount!=count ||
       d.commandEndIndex!=(uint16_t)(first+count)) return 0;
    for(uint32_t i=0;i<count;++i) {
        if(!EspMapEvents_getCommand(&d,i,&a) ||
           !EspMapRuntime_getByteCode(first+i,&b) ||
           a.id!=b.id || a.arg1!=b.arg1 || a.arg2!=b.arg2) return 0;
    }
    return !EspMapEvents_getCommand(&d,count,&a);
}
/* #496 P3c raw original corpus: same 15+45 GOTO / 2+1 TRIGGER /
 * 1 portal records. Here only source shape and target descriptors are tested.
 * The branch's actual cursor/pose/rollback and live GOTO tests stay separate. */
static int censusWitness(uint8_t map,uint16_t go,uint16_t trigger,uint16_t portal) {
    const EspMapRuntimeView* v=EspMapRuntime_view();
    uint16_t g=0,t=0,p=0;
    if(!v)return 0;
    for(uint32_t i=0;i<v->byteCodeCount;++i) {
        EspMapByteCode b;
        if(!EspMapRuntime_getByteCode(i,&b))return 0;
        if(b.id==1U) {
            if((map!=8U&&map!=12U)||(b.arg1&255U)>=32U||
               ((b.arg1>>8U)&255U)>=32U||
               (uint8_t)(b.arg1>>16U)!=(map==8U?128U:64U))return 0;
            ++g;
        } else if(b.id==3U) {
            uint32_t x=b.arg1&255U,y=(b.arg1>>8U)&255U;
            EspMapEventRef target;
            if(x>=32U||y>=32U||!EspMapEvents_findByTile(y*32U+x,&target)||
               !((map==7U&&target.index==4U&&target.tileIndex==116U)||
                 (map==8U&&target.index==0U&&target.tileIndex==41U)))return 0;
            ++t;
        } else if(b.id==38U) {
            if(map!=12U||b.arg1!=0U)return 0;
            ++p;
        }
    }
    return g==go&&t==trigger&&p==portal;
}
int CydTestFixture_scriptSource(const CydTestFixture* f) {
    if(!f||!f->ownsRuntime||!CydTestFixture_matches(f))return -1;
    switch(f->mapId) {
        case 3: return descriptorWitness(461U,29U,67U,13U)?1:-1;
        case 6: return descriptorWitness(382U,26U,74U,18U)?1:-1;
        case 10: return descriptorWitness(839U,44U,155U,14U)?1:-1;
        case 7: return censusWitness(7U,0U,2U,0U)?1:-1;
        case 8: return censusWitness(8U,15U,1U,0U)?1:-1;
        case 12: return censusWitness(12U,45U,0U,1U)?1:-1;
        default: return 0;
    }
}
#endif
