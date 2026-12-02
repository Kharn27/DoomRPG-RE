#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_fixture.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_asset_pack.h"
#include <stddef.h>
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
    if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    f->pakBytes=EspAssetPack_fileSize();
    f->pakData=EspAssetPack_dataOffset();
    const int entries=EspAssetPack_entryCount();
    f->pakEntries=entries>0?(uint32_t)entries:0U;
    const int ok=f->pakEntries && f->pakData && f->pakBytes>f->pakData &&
        EspBspReader_inventoryPackEntry(EspMapCatalog_nameForId(id),&f->inventory);
    EspAssetPack_close(); /* This fixture opened the lease; no foreign close. */
    return ok && CydTestFixture_idle() && inventoryMatches(f,w);
}
int CydTestFixture_matches(const CydTestFixture* f) {
    if(!f || !f->ownsRuntime || !packIdle()) return 0;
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
int CydTestFixture_acquire(CydTestFixture* f) {
    if(!f || f->ownsRuntime || !CydTestFixture_idle() ||
       !inventoryMatches(f,CydTestFixture_witness(f->mapId))) return 0;
    f->ownsRuntime=1U; /* Only acquired from an entirely idle owner boundary. */
    return EspMapRuntime_loadPackEntry(EspMapCatalog_nameForId(f->mapId),&f->inventory) &&
        CydTestFixture_matches(f);
}
int CydTestFixture_release(CydTestFixture* f) {
    if(!f) return 0;
    if(f->ownsRuntime) {
        EspMapRuntime_reset();
        f->ownsRuntime=0U;
    }
    return CydTestFixture_idle(); /* Never tear down a foreign PAK/flash/session. */
}
#endif
