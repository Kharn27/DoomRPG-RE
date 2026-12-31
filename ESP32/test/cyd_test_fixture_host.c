/* Fault matrix against the actual shared fixture, using fake owners.
 * The artificial FNV-matching arena below is NOT original map data. */
#include "cyd_test_fixture.h"
#include <esp_heap_caps.h>
#include "esp_asset_pack.h"
#include "esp_map_catalog.h"
#include "esp_map_events.h"
#include "esp_map_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int opened,resident,source,flash,loaded,openFail,readFail,crcBad,loadFail;
static unsigned opens,closes,loads,resets,deactivates;
static unsigned adoptOnOpen,blockDeactivate,failOpenAt,readWhileFlash,wrongIdentity;
static uint8_t arena[14095];
static EspMapRuntimeView view;
static size_t freeHeap=1000U;
static unsigned heapQueries;
size_t heap_caps_get_free_size(unsigned int caps){
    assert(caps==MALLOC_CAP_8BIT);++heapQueries;return freeHeap;
}
int EspAssetPack_isOpen(void){return opened;}
int EspAssetPack_isResident(void){return resident;}
int EspAssetPack_isSourceProbeActive(void){return source;}
int EspAssetPack_isMapFlashActive(void){return flash;}
int EspAssetPack_open(const char* path){
    assert(!opened&&!strcmp(path,ESP_ASSET_PACK_DEFAULT_PATH));++opens;
    if(openFail||opens==failOpenAt)return 0;
    opened=1;
    if(adoptOnOpen){--adoptOnOpen;flash=1;}
    return 1;
}
void EspAssetPack_close(void){assert(opened);++closes;opened=0;}
void EspAssetPack_mapFlashDeactivate(void){
    assert(!opened&&!resident&&!source&&flash);++deactivates;
    if(!blockDeactivate)flash=0;
}
uint32_t EspAssetPack_fileSize(void){assert(opened);return 123456U+wrongIdentity;}
int EspAssetPack_entryCount(void){assert(opened);return 241;}
uint32_t EspAssetPack_dataOffset(void){assert(opened);return 5000;}
int EspBspReader_inventoryPackEntry(const char* path,EspBspInventory* i){
    uint8_t id=0;assert(opened&&EspMapCatalog_idForName(path,&id));
    if(flash)++readWhileFlash;
    if(readFail)return 0;
    const CydTestMapWitness* w=CydTestFixture_witness(id);
    memset(i,0,sizeof(*i));i->sourceBytes=i->consumedBytes=w->bytes;
    i->crc32=w->crc^(crcBad?1U:0U);i->expectedCrc32=w->crc;
    i->plan.persistentBytes=w->arena;i->nodes=w->nodes;i->lines=w->lines;
    i->mapSprites=w->sprites;i->spawnIndex=w->spawn;i->spawnDirection=w->angle;
    return 1;
}
int EspMapRuntime_isLoaded(void){return loaded;}
const EspMapRuntimeView* EspMapRuntime_view(void){return loaded?&view:NULL;}
int EspMapRuntime_loadPackEntry(const char* name,const EspBspInventory* i){
    assert(!loaded&&opened&&!flash&&!strcmp(name,"/intro.bsp"));++loads;
    loaded=1; /* Simulate even a partially acquired owner on failure. */
    memset(&view,0,sizeof(view));memset(arena,0,sizeof(arena));
    const uint8_t tail[]={2,93,107,206,223};
    memcpy(arena+sizeof(arena)-sizeof(tail),tail,sizeof(tail));
    view.arena=arena;view.arenaBytes=sizeof(arena);view.arenaFNV1a=0xc3882516U;
    view.sourceBytes=i->sourceBytes;view.sourceCrc32=i->crc32;
    view.nodeCount=i->nodes;view.lineCount=i->lines;view.mapSpriteCount=i->mapSprites;
    return !loadFail;
}
void EspMapRuntime_reset(void){++resets;loaded=0;memset(&view,0,sizeof(view));}
/* Script source witnesses are exercised with real PAK on CYD. These stubs
 * are intentionally not a successful synthetic opcode oracle. */
int EspMapEvents_findByTile(uint32_t tile,EspMapEventRef* out){(void)tile;(void)out;return 0;}
int EspMapEvents_describe(const EspMapEventRef* ref,EspMapEventDescriptor* d){(void)ref;(void)d;return 0;}
int EspMapEvents_getCommand(const EspMapEventDescriptor* d,uint32_t offset,EspMapByteCode* b){(void)d;(void)offset;(void)b;return 0;}
int EspMapRuntime_getByteCode(uint32_t index,EspMapByteCode* b){(void)index;(void)b;return 0;}
int main(void){
    CydTestFixture f={0};
    /* Actual shared comparator, with an instrumented host heap leaf. */
    EspNativeGameplayPlayerState before,after;
    memset(&before,0,sizeof(before));memcpy(&after,&before,sizeof(after));
    const unsigned baseline=1000U;
    assert(CydTestFixture_uiPlayerExact(&before,&after,NULL)&&heapQueries==0);
    assert(CydTestFixture_uiPlayerExact(&before,&after,&baseline)&&heapQueries==1);
    freeHeap=999U;
    assert(!CydTestFixture_uiPlayerExact(&before,&after,&baseline)&&heapQueries==2);
    after.reserved=1U;
    assert(!CydTestFixture_uiPlayerExact(&before,&after,&baseline)&&heapQueries==2);
    /* Refuse every foreign owner, without releasing it, using real idle. */
    assert(CydTestFixture_idleCase(1,8)==CYD_TEST_PASS);
    assert(CydTestFixture_idleCase(0,8)==CYD_TEST_FAIL&&CydTestFixture_idleCase(9,8)==CYD_TEST_FAIL);
    int* owners[]={&opened,&resident,&source,&flash,&loaded};
    for(unsigned i=0;i<sizeof(owners)/sizeof(owners[0]);++i){
        *owners[i]=1;
        assert(CydTestFixture_idleCase(1,8)==CYD_TEST_FAIL&&!CydTestFixture_idleTeardown(NULL,1));
        assert(*owners[i]==1&&!closes&&!resets&&!deactivates);
        *owners[i]=0;
    }
    assert(CydTestFixture_idleTeardown(NULL,1));
    assert(!CydTestFixture_witness(0)&&!CydTestFixture_witness(14));
    for(uint8_t id=1;id<=13;++id){
        assert(CydTestFixture_inventory(&f,id));
        assert(f.mapId==id&&f.pakEntries==241&&CydTestFixture_idle());
    }
    assert(opens==13&&closes==13);
    openFail=1;assert(!CydTestFixture_inventory(&f,1));openFail=0;
    assert(opens==14&&closes==13&&CydTestFixture_idle());
    readFail=1;assert(!CydTestFixture_inventory(&f,1));readFail=0;
    crcBad=1;assert(!CydTestFixture_inventory(&f,1));crcBad=0;
    assert(opens==16&&closes==15&&CydTestFixture_idle());
    assert(CydTestFixture_inventory(&f,1));
    opened=1;assert(!CydTestFixture_acquire(&f)&&!CydTestFixture_release(&f));
    assert(opened&&!resets&&!loads);opened=0;
    resident=1;assert(!CydTestFixture_inventory(&f,1)&&!CydTestFixture_release(&f));resident=0;
    source=1;assert(!CydTestFixture_acquire(&f)&&!CydTestFixture_release(&f));source=0;
    flash=1;assert(!CydTestFixture_acquire(&f)&&!CydTestFixture_release(&f));flash=0;
    loaded=1;assert(!CydTestFixture_acquire(&f)&&!CydTestFixture_release(&f));assert(loaded&&!resets);loaded=0;
    assert(CydTestFixture_acquire(&f)&&CydTestFixture_matches(&f));
    assert(CydTestFixture_scriptSource(&f)==0);
    // Live session retains physical PAK ownership but never a logical open.
    // Keep the old runtime-only predicate strict; only the new oracle admits it.
    assert(!CydTestFixture_matchesResidentRuntime(&f));
    resident=1;assert(CydTestFixture_matchesResidentRuntime(&f));
    assert(!CydTestFixture_matchesRuntime(&f));
    flash=1;assert(CydTestFixture_matchesResidentRuntime(&f));flash=0;
    opened=1;assert(!CydTestFixture_matchesResidentRuntime(&f));opened=0;
    source=1;assert(!CydTestFixture_matchesResidentRuntime(&f));source=0;
    arena[0]^=1;assert(!CydTestFixture_matchesResidentRuntime(&f));arena[0]^=1;
    resident=0;assert(CydTestFixture_matchesRuntime(&f));
    assert(!CydTestFixture_inventory(&f,2)&&!CydTestFixture_acquire(&f));
    arena[0]^=1;assert(!CydTestFixture_matches(&f)&&CydTestFixture_scriptSource(&f)==-1);
    assert(CydTestFixture_release(&f)&&resets==1&&loads==1);
    assert(CydTestFixture_acquire(&f)&&CydTestFixture_matches(&f));
    assert(CydTestFixture_release(&f)&&resets==2&&loads==2);
    loadFail=1;assert(!CydTestFixture_acquire(&f)&&f.ownsRuntime&&loaded);
    assert(CydTestFixture_release(&f)&&resets==3&&loads==3&&!loaded);
    f.inventory.crc32^=1;assert(!CydTestFixture_acquire(&f)&&loads==3);
    assert(CydTestFixture_release(&f)&&CydTestFixture_idle());
    /* TNR #500/P1b: the real first open may adopt MAPFLASH. close() does
     * not clear it. Previously all three CYD menu choices parked at map 1. */
    loadFail=0;adoptOnOpen=1;
    unsigned beforeOpen=opens,beforeClose=closes,beforeDeactivate=deactivates;
    assert(CydTestFixture_inventory(&f,1));
    assert(opens==beforeOpen+2&&closes==beforeClose+2&&deactivates==beforeDeactivate+1);
    assert(!readWhileFlash&&CydTestFixture_idle());
    /* Foreign cache is not ours: reject without closing/deactivating it. */
    flash=1;beforeDeactivate=deactivates;
    assert(!CydTestFixture_inventory(&f,1)&&!CydTestFixture_release(&f));
    assert(flash&&deactivates==beforeDeactivate);flash=0;
    /* Boot adoption even during acquire: still use a real SD lease. */
    adoptOnOpen=1;assert(CydTestFixture_acquire(&f)&&CydTestFixture_matches(&f));
    assert(CydTestFixture_release(&f)&&CydTestFixture_idle());
    wrongIdentity=1;unsigned priorLoads=loads;
    assert(!CydTestFixture_acquire(&f)&&loads==priorLoads&&CydTestFixture_idle());
    wrongIdentity=0;
    /* Reopen failure must not retain an acquired backing. */
    adoptOnOpen=1;failOpenAt=opens+2;
    assert(!CydTestFixture_inventory(&f,1)&&CydTestFixture_idle());
    failOpenAt=0;
    adoptOnOpen=2;assert(!CydTestFixture_inventory(&f,1)&&CydTestFixture_idle());
    /* If handback refuses, keep fail-closed instead of force-resetting. */
    adoptOnOpen=1;blockDeactivate=1;
    assert(!CydTestFixture_inventory(&f,1)&&!CydTestFixture_release(&f)&&flash);
    blockDeactivate=0;flash=0;
    assert(!readWhileFlash&&CydTestFixture_idle());
    puts("CYD common fixture host PASS: CRC/open/read, foreign ownership, arena mutation, failed acquisition, boot flash handback and SD reopen");
}
