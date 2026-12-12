#include "platform_video_config.h"
#if DOOMRPG_RES60_P3_WORLD
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_asset_pack.h"
#include "esp_bsp_reader.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_res60_world_probe.h"
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include "esp_map_resident_lifecycle.h"
#include "esp_player_view_state.h"
#include "esp_native_dynamic_line_render.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_native_gameplay_session.h"
#include "esp_native_trig.h"
#include "esp_res60_angle_geometry.h"
#endif

#endif
#if DOOMRPG_RES60_P43_BILLBOARDS
#include "esp_res60_cross_tiles.h"
#if DOOMRPG_RES60_P40_FULL_WALLS
#include "esp_res60_tile_audit.h"
#endif
#endif
#if DOOMRPG_RES60_P25_TEXTURED_PLANES
#include "esp_native_plane_renderer.h"
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
#include "esp_res60_inventory_cache.h"
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
#include "esp_res60_map_lease.h"
#endif
#if DOOMRPG_RES60_P11_PROFILE
#include "esp_res60_profile.h"
#endif
#if DOOMRPG_RES60_P7_NAV
#include "esp_res60_nav.h"
#endif
#if DOOMRPG_RES60_P8_TEXEL
#include "esp_res60_texture_probe.h"
#endif
#if DOOMRPG_RES60_P42_SPRITE_DEPTH
#include "esp_res60_sprite_probe.h"
#endif

/* Native compact immutable world records, read-only. The only per-line
 * transient is a 16-byte scalar; no pointer-heavy desktop shapes are built. */
static int readCompactLine(uint32_t index, EspRes60PreviewLine* out,
                           void* context) {
    EspMapLine source;
    const EspMapRuntimeView* runtime = (const EspMapRuntimeView*)context;
    if (runtime == NULL || out == NULL ||
        index >= runtime->lineCount ||
        !EspMapRuntime_getLine(index, &source)) return 0;
    out->x1 = source.x1;
    out->y1 = source.y1;
    out->x2 = source.x2;
    out->y2 = source.y2;
    out->texture = source.texture;
    out->flags = source.flags;
    return 1;
}

#if DOOMRPG_RES60_P43_BILLBOARDS && DOOMRPG_RES60_P40_FULL_WALLS
static int reportTile(uint32_t index,const EspMapSprite* sprite,int conflict,void* ctx) {
    const unsigned mapId=*(const uint8_t*)ctx;
    const unsigned logical=sprite->info&511U;
    uint32_t source=0U;uint16_t palette=0U;
    const int mapped=!conflict&&EspRes60TextureProbe_describeTexture((uint16_t)logical,&source,&palette);
    printf("[RES60P66] TILE mapId=%u index=%lu logical=%u info=%08lx x=%u y=%u orient=%06lx flip=%u fixed=%u mode=%u crossConflict=%u mapped=%u sourceNibble=%lu paletteOffset=%u\n",
        mapId,(unsigned long)index,logical,(unsigned long)sprite->info,
        (unsigned)sprite->x,(unsigned)sprite->y,(unsigned long)(sprite->info&0x00780000UL),
        (unsigned)((sprite->info&0x02000000UL)!=0U),(unsigned)((sprite->info&0x80000000UL)!=0U),
        (unsigned)((logical==136U||logical==137U||logical==144U)?7U:0U),
        (unsigned)conflict,(unsigned)mapped,(unsigned long)source,(unsigned)palette);
    return conflict||mapped;
}
static int auditTiles(const EspMapRuntimeView* map,uint8_t mapId) {
    EspRes60TileAudit st;
    /* P65c full-feature deferrals; diagnostic oracle only. */
    const unsigned expected=mapId==ESP_MAP_ID_SECTOR_2?4U:
        mapId==ESP_MAP_ID_SECTOR_7?8U:
        (mapId==ESP_MAP_ID_JUNCTION_DESTROYED||mapId==ESP_MAP_ID_REACTOR)?2U:0U;
    if(!EspRes60TileAudit_scan(map,reportTile,&mapId,&st))return 0;
    const int ok=st.active==expected;
    printf("[RES60P66] TILE-AUDIT-%s mapId=%u crc=%08lx total=%lu flagged=%lu hidden=%lu skipped=%lu active=%lu mapped=%lu crossConflict=%lu expected=%u\n",
        ok?"PASS":"FAIL",(unsigned)mapId,(unsigned long)map->sourceCrc32,
        (unsigned long)st.total,(unsigned long)st.flagged,(unsigned long)st.hidden,
        (unsigned long)st.skipped,(unsigned long)st.active,(unsigned long)st.mapped,
        (unsigned long)st.crossConflict,expected);
    return ok;
}
#endif

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)((((uint16_t)(r >> 3U)) << 11U) |
                      (((uint16_t)(g >> 2U)) << 5U) |
                      (uint16_t)(b >> 3U));
}

struct EspNativeGameplayResourceMoveLease_s;
static int renderWorldCore(uint16_t* framebuffer,
                           size_t framebufferBytes, uint8_t quarterTurns,
                           uint8_t position,uint16_t tile,EspRes60WorldProbeReport* outReport,
                           uint8_t mapId, const EspBspInventory* residentInventory,
                           const EspRes60PreviewCamera* residentCamera,int projectedSprites,
                            const struct EspNativeGameplayResourceMoveLease_s* moveLease) {
    if(mapId!=ESP_MAP_ID_INTRO && mapId!=ESP_MAP_ID_JUNCTION &&
       !EspMapCatalog_isRes60SweepMap(mapId))return 0;
    const char* const mapName = EspMapCatalog_nameForId(mapId);
    EspBspInventory inv;
    const EspMapRuntimeView* runtime = NULL;
    EspRes60WorldProbeReport report;
    EspRes60PreviewCamera camera;
    uint32_t spawnX, spawnY;
    int32_t viewX, viewY;
    uint8_t cameraAngle;
    int loaded = 0;
    int success = 0;
#if DOOMRPG_RES60_P31_SHARED_PAK
    int planePakOwned = 0;
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    uint8_t inventoryHit = 0U;
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    uint8_t mapLeaseHit = 0U;
#endif

    /* Only the true live HD renderer compacts successful diagnostic lines.
     * Prime and standalone regression runs retain their complete witnesses. */
    const int compactLive =
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        residentInventory && projectedSprites &&
        residentInventory==EspNativeGameplaySession_hdGameplayInventory() &&
        EspNativeDynamicLineRender_isHDFrameScopeActive();
#else
        0;
#endif
    (void)compactLive;
    (void)residentCamera;
    (void)projectedSprites;
    (void)moveLease;
    int32_t dx=0,dy=0;
    if(tile>ESP_MAP_BLOCK_CELL_COUNT||
       (tile<ESP_MAP_BLOCK_CELL_COUNT&&position!=0U))return 0;
#if !DOOMRPG_RES60_P43_BILLBOARDS
    if(tile!=ESP_MAP_BLOCK_CELL_COUNT)return 0;
#endif
#if DOOMRPG_RES60_P7_NAV
    if(!EspRes60Nav_positionOffset(position,&dx,&dy))return 0;
#else
    if(position!=0U)return 0;
#endif
    memset(&inv, 0, sizeof(inv));
    memset(&report, 0, sizeof(report));
    memset(&camera, 0, sizeof(camera));
    if (outReport != NULL) memset(outReport, 0, sizeof(*outReport));
    if (framebuffer == NULL || outReport == NULL || mapName == NULL ||
        framebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES ||
        quarterTurns > 3U || EspAssetPack_isOpen() ||
#if DOOMRPG_RES60_P13_MAP_LEASE
        (EspMapRuntime_isLoaded() && !EspRes60MapLease_isReady() && !residentInventory)) {
#else
        EspMapRuntime_isLoaded()) {
#endif
        printf("[RES60P3] FAIL CLOSED stage=admission alreadyActive=%u pakBusy=%u\n",
               (unsigned int)EspMapRuntime_isLoaded(),
               (unsigned int)EspAssetPack_isOpen());
        return 0;
    }

#if DOOMRPG_RES60_P11_PROFILE
    uint32_t phaseAt=EspRes60Profile_nowUs();
#endif
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
    if (residentInventory) {
        /* Borrow, never adopt: no P13 lease bit and no inventory cache commit.
         * The caller owns the resident lifecycle throughout this synchronous read. */
        runtime=EspMapRuntime_view();
        if (!residentCamera || !runtime || !runtime->arena ||
            EspRes60MapLease_isReady() || mapId!=ESP_MAP_ID_INTRO ||
            runtime->sourceCrc32!=residentInventory->crc32 ||
            runtime->sourceBytes!=residentInventory->sourceBytes ||
            runtime->arenaBytes!=residentInventory->plan.persistentBytes ||
            runtime->lineCount!=residentInventory->lines ||
            runtime->nodeCount!=residentInventory->nodes ||
            runtime->mapSpriteCount!=residentInventory->mapSprites ||
            residentInventory->spawnIndex>=1024U ||
            runtime->lineCount>ESP_RES60_SNAPSHOT_LINE_LIMIT ||
            residentCamera->worldX>=2048U || residentCamera->worldY>=2048U ||
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
            ((residentCamera->angle&63U)!=0U &&
             (!projectedSprites||moveLease||!EspNativeDynamicLineRender_isHDFrameScopeActive()||
              residentInventory!=EspNativeGameplaySession_hdGameplayInventory())) ||
#else
            (residentCamera->angle&63U)!=0U ||
#endif
            residentCamera->viewZ>64U) return 0;
        inv=*residentInventory;
        spawnX=((uint32_t)inv.spawnIndex&31U)*64U+32U;
        spawnY=((uint32_t)inv.spawnIndex>>5U)*64U+32U;
        viewX=residentCamera->worldX;viewY=residentCamera->worldY;
        cameraAngle=residentCamera->angle;
        goto camera_ready;
    }
#else
    if(residentInventory)return 0;
#endif
    /* Original compressed/packed source is never extracted map-wide. The
     * normal BSP reader inventories the real PAK through bounded windows,
     * then native EspMapRuntime builds one compact immutable arena. */
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    if (!EspRes60InventoryCache_read(mapName, &inv, &inventoryHit)) {
        EspRes60InventoryCache_reset();
        printf("[RES60P3] FAIL CLOSED stage=inventory-cache map=%s\n", mapName);
        return 0;
    }
#else
    if (!EspBspReader_inventoryPackEntry(mapName, &inv)) {
        printf("[RES60P3] FAIL CLOSED stage=inventory map=%s\n", mapName);
        return 0;
    }
#endif
#if DOOMRPG_RES60_P11_PROFILE
    report.inventoryUs=EspRes60Profile_nowUs()-phaseAt;
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    report.inventoryCacheHit = inventoryHit;
#endif
    /* P62: report real cold inventory before admitting any arena. The
     * active 6144B snapshot admits 512 full or 682 wide records. */
    if(EspMapCatalog_isRes60SweepMap(mapId)){
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        if(!inventoryHit)
#endif
            printf("[RES60P60] INVENTORY map=%s bytes=%lu crc=%08lx arena=%lu nodes=%lu lines=%lu sprites=%lu wallIds=%lu planeIds=%lu spriteIds=%lu lineCapacity=%u spawn=%u angle=%u strings=%lu stringStart=%lu blockStart=%lu\n",
                mapName,(unsigned long)inv.sourceBytes,(unsigned long)inv.crc32,
                (unsigned long)inv.plan.persistentBytes,(unsigned long)inv.nodes,
                (unsigned long)inv.lines,(unsigned long)inv.mapSprites,
                (unsigned long)inv.uniqueLineTextureIds,(unsigned long)inv.uniquePlaneTextureIds,
                (unsigned long)inv.uniqueMapSpriteIds,(unsigned)ESP_RES60_SNAPSHOT_LINE_LIMIT,(unsigned)inv.spawnIndex,(unsigned)inv.spawnDirection,
                (unsigned long)inv.strings,(unsigned long)inv.sections.stringsOffset,
                (unsigned long)inv.sections.blockMapOffset);
        if(inv.lines>ESP_RES60_SNAPSHOT_LINE_LIMIT){
            printf("[RES60P60] CAPACITY-REJECT map=%s lines=%lu capacity=%u\n",mapName,(unsigned long)inv.lines,(unsigned)ESP_RES60_SNAPSHOT_LINE_LIMIT);
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
            EspRes60InventoryCache_reset();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
            EspRes60MapLease_reset();
#endif
            return 0;
        }
    }
    if (inv.sourceBytes == 0U || inv.crc32 == 0U ||
        inv.expectedCrc32 != inv.crc32 ||
        inv.spawnIndex >= 1024U ||
        (inv.spawnDirection & 63U) != 0U ||
        inv.lines == 0U || inv.lines > ESP_RES60_PREVIEW_MAX_LINES) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
#endif
        printf("[RES60P3] FAIL CLOSED stage=inventory-geometry lines=%lu spawn=%u angle=%u crc=%08lx\n",
               (unsigned long)inv.lines, (unsigned int)inv.spawnIndex,
               (unsigned int)inv.spawnDirection, (unsigned long)inv.crc32);
        return 0;
    }
    cameraAngle=(uint8_t)(inv.spawnDirection + quarterTurns*64U);
#if DOOMRPG_RES60_P7_NAV
    if (!EspRes60Nav_resolveAngle(inv.spawnDirection, quarterTurns,
                                 &cameraAngle)) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
#endif
        return 0;
    }
#else
    if (quarterTurns != 0U) return 0;
#endif
    spawnX = ((uint32_t)inv.spawnIndex & 31U) * 64U + 32U;
    spawnY = ((uint32_t)inv.spawnIndex >> 5U) * 64U + 32U;
    /* Match EspNativeFirstFrame.renderFrame() exactly for cardinal
     * angles: vx = spawnX - (16*cos)>>16,
     * vy = spawnY + (16*sin)>>16. No trig table or approximations. */
    viewX = (int32_t)spawnX + dx;
    viewY = (int32_t)spawnY + dy;
    if(tile<ESP_MAP_BLOCK_CELL_COUNT){
        viewX=(int32_t)(tile&31U)*64+32;
        viewY=(int32_t)(tile>>5U)*64+32;
    }
    switch (cameraAngle) {
        case 0U: viewX -= 16; break;
        case 64U: viewY += 16; break;
        case 128U: viewX += 16; break;
        case 192U: viewY -= 16; break;
        default: return 0;
    }
    if (viewX < 0 || viewX >= 2048 || viewY < 0 || viewY >= 2048) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
#endif
        printf("[RES60P3] FAIL CLOSED stage=legacy-camera-bounds\n");
        return 0;
    }

#if DOOMRPG_RES60_P11_PROFILE
    phaseAt=EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    /* Keep ONE compact arena across rotations, not a second map copy.
     * A HIT checks the real PAK entry metadata and hashes all resident
     * immutable bytes before any pixel is drawn. */
#if DOOMRPG_RES60_P31_SHARED_PAK
    if (!EspRes60MapLease_acquireForPlanes(mapName, &inv, inventoryHit,
                                          &mapLeaseHit)) {
#else
    if (!EspRes60MapLease_acquire(mapName, &inv, inventoryHit,
                                  &mapLeaseHit)) {
#endif
        EspRes60InventoryCache_reset();
        EspRes60MapLease_reset();
        printf("[RES60P13] FAIL CLOSED stage=map-lease map=%s\n", mapName);
        return 0;
    }
    report.mapLeaseHit = mapLeaseHit;
#if DOOMRPG_RES60_P31_SHARED_PAK
    planePakOwned = mapLeaseHit != 0U;
#endif
#else
    if (!EspMapRuntime_loadPackEntry(mapName, &inv)) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#endif
        printf("[RES60P3] FAIL CLOSED stage=compact-runtime map=%s\n", mapName);
        return 0;
    }
#endif
    loaded = 1;
#if DOOMRPG_RES60_P11_PROFILE
    report.loadUs=EspRes60Profile_nowUs()-phaseAt;
#endif
    runtime = EspMapRuntime_view();
    if (runtime == NULL || runtime->lineCount != inv.lines ||
        runtime->nodeCount != inv.nodes ||
        runtime->sourceCrc32 != inv.crc32 ||
        runtime->arenaBytes != inv.plan.persistentBytes ||
        runtime->arenaFNV1a == 0U) {
        printf("[RES60P3] FAIL CLOSED stage=runtime-parity\n");
        goto done;
    }
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    /* Entry CRC/size was checked by EspMapRuntime_loadPackEntry above;
     * reject same-CRC but changed arena bytes before drawing on a HIT. */
    if (inventoryHit &&
        !EspRes60InventoryCache_verify(mapName, &inv,
                                       runtime->arenaFNV1a)) {
        printf("[RES60P12] FAIL CLOSED stage=cached-arena-fnv\n");
        success = 0;
        goto done;
    }
#endif

#if DOOMRPG_RES60_P43_BILLBOARDS
    if(tile<ESP_MAP_BLOCK_CELL_COUNT&&!EspRes60Cross_tileClear(tile)){
        printf("[RES60P53] TILE-REJECT tile=%u\n",(unsigned)tile);
        goto done;
    }
#endif
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
camera_ready:
#endif
    camera.worldX = (uint16_t)viewX;
    camera.worldY = (uint16_t)viewY;
    camera.angle = cameraAngle;
    camera.viewZ = residentCamera ? residentCamera->viewZ : 36U;
    camera.floorRgb565 = rgb565(inv.floorRgb[0], inv.floorRgb[1], inv.floorRgb[2]);
    camera.ceilingRgb565 = rgb565(inv.ceilingRgb[0], inv.ceilingRgb[1], inv.ceilingRgb[2]);

    report.mapBytes = inv.sourceBytes;
    report.mapCrc32 = inv.crc32;
    report.arenaBytes = runtime->arenaBytes;
    report.arenaFNV = runtime->arenaFNV1a;
    report.nodeCount = runtime->nodeCount;
    report.lineCount = runtime->lineCount;
    report.spawnIndex = inv.spawnIndex;
    report.spawnX = spawnX;
    report.spawnY = spawnY;
    report.spawnAngle = cameraAngle;
    report.cameraX = (uint32_t)viewX;
    report.cameraY = (uint32_t)viewY;
    if(!compactLive)printf("[RES60P3] MAP source=PAK map=%s bytes=%lu crc=%08lx arena=%lu arenaFNV=%08lx nodes=%lu lines=%lu spawn=%lu,%lu angle=%lu camera=%lu,%lu heapOwner=compact-only\n",
           mapName, (unsigned long)report.mapBytes,
           (unsigned long)report.mapCrc32, (unsigned long)report.arenaBytes,
           (unsigned long)report.arenaFNV, (unsigned long)report.nodeCount,
           (unsigned long)report.lineCount,
           (unsigned long)report.spawnX, (unsigned long)report.spawnY,
           (unsigned long)report.spawnAngle,
           (unsigned long)report.cameraX, (unsigned long)report.cameraY);

#if DOOMRPG_RES60_P11_PROFILE
    phaseAt=EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P25_TEXTURED_PLANES
    /* The permanent native PAK plane owner paints the SAME framebuffer.
     * Only the diagnostic wall spans overwrite its pixels. */
#if DOOMRPG_RES60_P26_BATCH_INDEX
    const uint32_t planeOpenAt = EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P31_SHARED_PAK
    if (planePakOwned ? !EspAssetPack_isOpen() :
                        !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
#else
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
#endif
        printf("[RES60P25] FAIL CLOSED stage=pak-open\n");
        goto done;
    }
#if DOOMRPG_RES60_P31_SHARED_PAK
    planePakOwned = 1;
#endif
#if DOOMRPG_RES60_P26_BATCH_INDEX
    const uint32_t planeRasterAt = EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH
    size_t loanBytes=0U;
    void* loan=EspRes60Preview_borrowPlaneScratch(&loanBytes);
    if (loan!=NULL) {
        success=EspNativePlaneRenderer_renderRes60WithScratch(
            framebuffer,framebufferBytes,viewX,viewY,cameraAngle,camera.viewZ,loan,loanBytes);
        EspRes60Preview_returnPlaneScratch();
    } else {
        success=0;
    }
#else
    success = EspNativePlaneRenderer_renderRes60(
        framebuffer, framebufferBytes, viewX, viewY, cameraAngle, camera.viewZ);
#endif
#if DOOMRPG_RES60_P26_BATCH_INDEX
    const uint32_t planeCloseAt = EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P33_QUIET_INDEX
    const uint8_t indexMask = EspAssetPack_res60ValidatedIndexMask();
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
    /* On warm views the same validated P31 index stays owned by this
     * function across the allocation-free raycast and wall tile batch.
     * Cold catalog still requires a closed pack. */
    const int deferPlaneClose = success && mapLeaseHit!=0U;
    if (!deferPlaneClose) {
#endif
    EspAssetPack_close();
#if DOOMRPG_RES60_P31_SHARED_PAK
    planePakOwned = 0;
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
    }
#endif
#if DOOMRPG_RES60_P26_BATCH_INDEX
    const uint32_t planeDoneAt = EspRes60Profile_nowUs();
    if(!compactLive)printf("[RES60P26] TIMING angle=%u openUs=%lu rasterUs=%lu closeUs=%lu batchEntries=16"
#if DOOMRPG_RES60_P31_SHARED_PAK
           " sharedPak=%u"
#endif
#if DOOMRPG_RES60_P33_QUIET_INDEX
           " p33Mask=%x"
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
           " deferredClose=%u"
#endif
           "\n", (unsigned)cameraAngle, (unsigned long)(planeRasterAt-planeOpenAt),
           (unsigned long)(planeCloseAt-planeRasterAt),
           (unsigned long)(planeDoneAt-planeCloseAt)
#if DOOMRPG_RES60_P31_SHARED_PAK
           , (unsigned)mapLeaseHit
#endif
#if DOOMRPG_RES60_P33_QUIET_INDEX
           , (unsigned)indexMask
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
           , (unsigned)deferPlaneClose
#endif
           );
#endif
    const EspNativePlaneRenderStats* planes = EspNativePlaneRenderer_view();
    if (!success || planes == NULL || planes->rowsRendered != 96U ||
        planes->pixelsRendered != 18432U ||
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
        (EspAssetPack_isOpen()!=0)!=deferPlaneClose) {
#else
        EspAssetPack_isOpen()) {
#endif
        printf("[RES60P25] FAIL CLOSED stage=planes\n");
        success = 0;
        goto done;
    }
    if(!compactLive)printf("[RES60P25] PLANES angle=%u rows=%lu pixels=%lu textures=%u cache=%luH/%luM/%luE reads=%luB"
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
           " pak=%s\n",
#else
           " pak=CLOSED\n",
#endif
           (unsigned)cameraAngle, (unsigned long)planes->rowsRendered,
           (unsigned long)planes->pixelsRendered, (unsigned)planes->uniqueLogicalTextures,
           (unsigned long)planes->cacheHits, (unsigned long)planes->cacheMisses,
           (unsigned long)planes->cacheEvictions, (unsigned long)planes->texelReadBytes
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
           , deferPlaneClose ? "SHARED-WALLS" : "CLOSED"
#endif
           );
#if DOOMRPG_RES60_P11_PROFILE
    report.planesUs=EspRes60Profile_nowUs()-phaseAt;
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(compactLive)
        success=EspRes60Preview_renderWithPlanesRetainBottom(framebuffer,framebufferBytes,&camera,
            runtime->lineCount,readCompactLine,(void*)runtime,&report.raster);
    else
#endif
    success = EspRes60Preview_renderWithPlanes(framebuffer, framebufferBytes, &camera,
                                     runtime->lineCount, readCompactLine,
                                     (void*)runtime, &report.raster);
#else
    success = EspRes60Preview_render(framebuffer, framebufferBytes, &camera,
                                     runtime->lineCount, readCompactLine,
                                     (void*)runtime, &report.raster);
#endif
#if DOOMRPG_RES60_P11_PROFILE
    report.p3Us=EspRes60Profile_nowUs()-phaseAt;
#endif
    if (!success) {
        printf("[RES60P3] FAIL CLOSED stage=raycast geometry lines=%lu hitColumns=%lu reads=%lu\n",
               (unsigned long)report.lineCount,
               (unsigned long)report.raster.visibleColumns,
               (unsigned long)report.raster.readerCalls);
        goto done;
    }
#if DOOMRPG_RES60_P37_WALL_COVERAGE
    if (!EspRes60WallMaterial_measure(&report.wallDemand) ||
        report.wallDemand.pixels != report.raster.wallPixels) {
        printf("[RES60P37] FAIL CLOSED stage=wall-demand-parity\n");
        success=0;
        goto done;
    }
#endif
#if DOOMRPG_RES60_P8_TEXEL
    /* P3 raw raster fingerprint was committed BEFORE the P8 inset.
     * Catalog + PAK owners are transient, released before map + LCD present. */
#if DOOMRPG_RES60_P11_PROFILE
    phaseAt=EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P40_FULL_WALLS
    {
        size_t wallLoanBytes=0U;
        void* wallLoan=EspRes60Preview_borrowPlaneScratch(&wallLoanBytes);
        if(wallLoan) {
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
            if(planePakOwned)
                success=EspRes60TextureProbe_renderFullWallsWithOpenPack(
                            framebuffer,framebufferBytes,wallLoan,wallLoanBytes,&report.texture);
            else
#endif
                success=EspRes60TextureProbe_renderFullWalls(framebuffer,framebufferBytes,
                            wallLoan,wallLoanBytes,&report.texture);
            EspRes60Preview_returnPlaneScratch();
        } else success=0;
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK && !DOOMRPG_RES60_P44_SHARED_SPRITES
        if(planePakOwned) {
            if(EspAssetPack_isOpen()) EspAssetPack_close();
            else success=0;
            planePakOwned=0;
        }
#endif
        if(!success)EspRes60TextureProbe_reset();
    }
#else
    success=EspRes60TextureProbe_render(framebuffer,framebufferBytes,
                                        &report.texture);
#if DOOMRPG_RES60_P39_WALL_STREAM
    if(success) {
        /* Raycast no longer owns its snapshot. Do not touch the retained
         * P8 swatch; loan a disjoint tile from the already allocated arena. */
        size_t wallLoanBytes=0U;
        void* wallLoan=EspRes60Preview_borrowPlaneScratch(&wallLoanBytes);
        if(wallLoan) {
            success=EspRes60TextureProbe_streamWalls(framebuffer,framebufferBytes,
                            wallLoan,wallLoanBytes,&report.texture);
            EspRes60Preview_returnPlaneScratch();
        } else success=0;
        if(!success)EspRes60TextureProbe_reset();
    }
#endif
#endif /* P40 */
#if DOOMRPG_RES60_P11_PROFILE
    report.textureUs=EspRes60Profile_nowUs()-phaseAt;
#endif
    if(!success){
        printf("[RES60P8] FAIL CLOSED stage=map-wall-texel-admission\n");
        goto done;
    }
#endif
#if DOOMRPG_RES60_P43_BILLBOARDS && DOOMRPG_RES60_P40_FULL_WALLS
    /* Cold wall lease already validated mapping and bounds. Warm frames
     * retain their exact path; no extra owner or PAK reads. */
    if(!report.texture.cacheHit&&!auditTiles(runtime,mapId)){
        printf("[RES60P66] FAIL CLOSED stage=tile-audit mapId=%u\n",(unsigned)mapId);
        EspRes60TextureProbe_reset();
        success=0;goto done;
    }
#endif
#if DOOMRPG_RES60_P42_SPRITE_DEPTH
    {
        EspRes60SpriteProbeStats sprites;
        const uint32_t spriteAt=EspRes60Profile_nowUs();
        if(!EspRes60SpriteProbe_measure(runtime,&camera,
                                     report.raster.visibleColumns,&sprites)) {
            printf("[RES60P42] FAIL CLOSED stage=sprite-depth-admission\n");
            success=0;
            goto done;
        }
#if DOOMRPG_RES60_P11_PROFILE
        report.spritePlanUs=EspRes60Profile_nowUs()-spriteAt;
#endif
        if(!compactLive)printf("[RES60P42] SPRITE-PLAN angle=%u total=%lu hidden=%lu skip=%lu deferred=%lu near=%lu offscreen=%lu centerFront=%lu centerBehind=%lu depthCols=%u depthFNV=%08lx spriteFNV=%08lx depthBss=384 us=%lu backing=%s pixels=0\n",
            (unsigned)camera.angle,(unsigned long)sprites.total,
            (unsigned long)sprites.hidden,(unsigned long)sprites.skipped,
            (unsigned long)sprites.deferred,(unsigned long)sprites.near,
            (unsigned long)sprites.offscreen,(unsigned long)sprites.centerFront,
            (unsigned long)sprites.centerBehind,(unsigned)sprites.depthColumns,
            (unsigned long)sprites.depthFNV,(unsigned long)sprites.spriteFNV,
            (unsigned long)(EspRes60Profile_nowUs()-spriteAt),
            EspAssetPack_isMapFlashActive()?"flash":"SD");
    }
#endif
#if DOOMRPG_RES60_P43_BILLBOARDS
    {
        size_t spriteLoanBytes=0U;
        void* spriteLoan=EspRes60Preview_borrowPlaneScratch(&spriteLoanBytes);
        const uint32_t spriteAt=EspRes60Profile_nowUs();
        success=0;
        if(spriteLoan) {
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
            if(projectedSprites&&moveLease)
                success=EspRes60Billboard_renderResidentMove(framebuffer,framebufferBytes,
                    spriteLoan,spriteLoanBytes,runtime,&camera,moveLease,&report.billboards);
            else if(projectedSprites)
                success=EspRes60Billboard_renderResident(framebuffer,framebufferBytes,
                    spriteLoan,spriteLoanBytes,runtime,&camera,&report.billboards);
            else
#endif
                success=EspRes60Billboard_render(framebuffer,framebufferBytes,
                    spriteLoan,spriteLoanBytes,runtime,&camera,&report.billboards);
            EspRes60Preview_returnPlaneScratch();
        }
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        if(planePakOwned) {
            if(EspAssetPack_isOpen()) EspAssetPack_close();
            else success=0;
            planePakOwned=0;
        }
#endif
        if(!success){
            EspRes60TextureProbe_reset();
            printf("[RES60P43] FAIL CLOSED stage=world-sprites\n");
            goto done;
        }
#if DOOMRPG_RES60_P11_PROFILE
        report.spriteDrawUs=EspRes60Profile_nowUs()-spriteAt;
#endif
        if(!compactLive)printf("[RES60P43] SPRITES angle=%u candidates=%lu deferred=%lu draws=%lu pixels=%lu occludedCols=%lu loads=%lu reads=%lu us=%lu scratch=borrowed pak=CLOSED\n",
            (unsigned)camera.angle,(unsigned long)report.billboards.candidates,
            (unsigned long)report.billboards.deferred,(unsigned long)report.billboards.draws,
            (unsigned long)report.billboards.pixels,(unsigned long)report.billboards.occludedColumns,
            (unsigned long)report.billboards.frameLoads,(unsigned long)report.billboards.packReads,
            (unsigned long)(EspRes60Profile_nowUs()-spriteAt));
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        /* Separate world-only fingerprint from navigation/chrome. */
#if DOOMRPG_RES60_P11_PROFILE
        const uint32_t hashAt=EspRes60Profile_nowUs();
#endif
        uint32_t worldFNV=2166136261U;
        for(size_t i=ESP_RES60_WORLD_Y*ESP_RES60_WIDTH;
            i<(ESP_RES60_WORLD_Y+ESP_RES60_WORLD_ROWS)*ESP_RES60_WIDTH;++i) {
            const uint16_t pixel=framebuffer[i];
            worldFNV=(worldFNV^(uint8_t)pixel)*16777619U;
            worldFNV=(worldFNV^(uint8_t)(pixel>>8))*16777619U;
        }
#if DOOMRPG_RES60_P11_PROFILE
        report.worldHashUs=EspRes60Profile_nowUs()-hashAt;
#endif
        if(!compactLive)printf("[RES60P46] EDGES angle=%u added=%lu worldFNV=%08lx\n",
            (unsigned)camera.angle,(unsigned long)report.billboards.edgeCandidates,
            (unsigned long)worldFNV);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME && DOOMRPG_RES60_P11_PROFILE
        if(residentInventory && projectedSprites){
            int32_t factor=0;
            EspRes60AngleBasis basis;
            if((camera.angle&63U)&&EspRes60Angle_basis(EspNativeTrig_view(),camera.angle,&basis))
                factor=EspRes60Angle_diagonalFactor(&basis);
            printf("[RES60P92] RAYS angle=%u factor=%ld tests=%lu hits=%lu raysUs=%lu worldFNV=%08lx candidates=%lu skipped=%lu\n",
                (unsigned)camera.angle,(long)factor,
                (unsigned long)report.raster.rayTests,(unsigned long)report.raster.intersections,
                (unsigned long)report.raster.raysUs,(unsigned long)worldFNV,
                (unsigned long)report.raster.wedgeCandidates,
                (unsigned long)(report.raster.wedgeCandidates*192U-report.raster.rayTests));
        }
#endif
        /* P51: retain positive admission witnesses, avoid serial traffic
         * for the overwhelmingly common no-edge case. */
        if(report.billboards.edgeCandidates)
            printf("[RES60P50] EDGE-PIXELS angle=%u admitted=%lu drawn=%lu pixels=%lu\n",
                (unsigned)camera.angle,(unsigned long)report.billboards.edgeCandidates,
                (unsigned long)report.billboards.edgeDraws,(unsigned long)report.billboards.edgePixels);
        if(!compactLive)printf("[RES60P44] SPRITE-SOURCE angle=%u sharedPak=%u catalogRebuild=0 directBSP=1 pak=CLOSED\n",
            (unsigned)camera.angle,(unsigned)report.billboards.sharedPak);
#endif
    }
#endif

done:
#if DOOMRPG_RES60_P31_SHARED_PAK
    if (planePakOwned && EspAssetPack_isOpen()) EspAssetPack_close();
#endif
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
    if (residentInventory) {
        /* Critical: even failure cannot enter the preview reset path below. */
        if (!success || EspAssetPack_isOpen() || runtime!=EspMapRuntime_view() ||
            EspRes60MapLease_isReady()) return 0;
        *outReport=report;
        return 1;
    }
#endif
#if DOOMRPG_RES60_P11_PROFILE
    phaseAt=EspRes60Profile_nowUs();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    if (loaded && !success) EspRes60MapLease_reset();
#else
    if (loaded) EspMapRuntime_reset();
#endif
#if DOOMRPG_RES60_P11_PROFILE
    report.releaseUs=EspRes60Profile_nowUs()-phaseAt;
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    if (EspAssetPack_isOpen() ||
        (success && !EspRes60MapLease_isReady()) ||
        (!success && EspMapRuntime_isLoaded())) {
#else
    if (EspMapRuntime_isLoaded() || EspAssetPack_isOpen()) {
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
#endif
        printf("[RES60P3] FAIL CLOSED stage=cleanup compactOrPakStillActive\n");
        return 0;
    }
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    if (success && !EspRes60InventoryCache_commit(mapName, &inv,
                                                   report.arenaFNV)) {
        printf("[RES60P12] FAIL CLOSED stage=cache-commit\n");
        success = 0;
    }
    if (!success) EspRes60InventoryCache_reset();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    if (!success) EspRes60MapLease_reset();
#endif
    if (success) *outReport = report;
    return success;
}

static int renderIntroCore(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint8_t position,uint16_t tile,
    EspRes60WorldProbeReport* outReport,uint8_t mapId) {
    return renderWorldCore(framebuffer,framebufferBytes,quarterTurns,position,tile,
        outReport,mapId,NULL,NULL,0,NULL);
}

#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
typedef struct Res60ResidentRead_s {
    uint16_t* framebuffer;
    size_t bytes;
    const EspBspInventory* inventory;
    EspRes60PreviewCamera camera;
    EspRes60WorldProbeReport* report;
    int projectedSprites;
    const struct EspNativeGameplayResourceMoveLease_s* moveLease;
} Res60ResidentRead;
static int composeResidentRead(void* context) {
    Res60ResidentRead* read=(Res60ResidentRead*)context;
    return renderWorldCore(read->framebuffer,read->bytes,0U,0U,ESP_MAP_BLOCK_CELL_COUNT,
        read->report,ESP_MAP_ID_INTRO,read->inventory,&read->camera,read->projectedSprites,read->moveLease);
}
static int renderResidentPlayer(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,EspRes60WorldProbeReport* report,int projectedSprites,
    const struct EspNativeGameplayResourceMoveLease_s* moveLease,
    const EspPlayerViewState* visual) {
    const EspPlayerViewState* player=visual?visual:EspPlayerView_view();
    const EspMapRuntimeView* map=EspMapRuntime_view();
    int32_t sin=0,cos=0;
    if(!framebuffer||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!inventory||!report||
       !map||!map->arena||!player||!EspPlayerView_isReady()||
       !EspMapResidentLifecycle_isReady()||EspRes60MapLease_isReady()||
       EspAssetPack_isOpen()||player->targetMapId!=ESP_MAP_ID_INTRO||
       inventory->crc32!=map->sourceCrc32||inventory->expectedCrc32!=map->sourceCrc32||
       player->viewX!=player->destX||player->viewY!=player->destY||
       player->viewAngle!=player->destAngle||player->viewAngle<0||player->viewAngle>255||
       player->viewZ<0||player->viewZ>64)return 0;
    int32_t x,y;
    if(EspPlayerView_cardinalBasis((uint8_t)player->viewAngle,&sin,&cos,NULL,NULL,NULL)){
        x=player->viewX-(16*cos)/65536;
        y=player->viewY+(16*sin)/65536;
    }
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    else if(visual&&projectedSprites&&!moveLease&&
            inventory==EspNativeGameplaySession_hdGameplayInventory()&&
            EspNativeDynamicLineRender_isHDFrameScopeActive()){
        EspRes60AngleBasis b;
        if(!EspRes60Angle_basis(EspNativeTrig_view(),(uint8_t)player->viewAngle,&b)||
           !EspRes60Angle_camera(&b,player->viewX,player->viewY,&x,&y))return 0;
    }
#endif
    else return 0;
    if(x<0||x>=2048||y<0||y>=2048)return 0;
    Res60ResidentRead read={0};
    read.framebuffer=framebuffer;read.bytes=bytes;read.inventory=inventory;read.report=report;
    read.camera.worldX=(uint16_t)x;read.camera.worldY=(uint16_t)y;
    read.camera.angle=(uint8_t)player->viewAngle;read.camera.viewZ=(uint8_t)player->viewZ;
    read.projectedSprites=projectedSprites;
    read.moveLease=moveLease;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(inventory==EspNativeGameplaySession_hdGameplayInventory() &&
       EspNativeDynamicLineRender_isHDFrameScopeActive())return composeResidentRead(&read);
#endif
    return EspNativeDynamicLineRender_runSettledReadScope(composeResidentRead,&read);
}
int EspRes60WorldProbe_renderResidentPlayer(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,EspRes60WorldProbeReport* report) {
    return renderResidentPlayer(framebuffer,bytes,inventory,report,0,NULL,NULL);
}
int EspRes60WorldProbe_renderResidentPlayerProjected(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,EspRes60WorldProbeReport* report) {
    return renderResidentPlayer(framebuffer,bytes,inventory,report,1,NULL,NULL);
}
int EspRes60WorldProbe_renderResidentPlayerMove(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,const struct EspNativeGameplayResourceMoveLease_s* lease,
    EspRes60WorldProbeReport* report) {
    if(!lease)return 0;
    return renderResidentPlayer(framebuffer,bytes,inventory,report,1,lease,NULL);
}
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
int EspRes60WorldProbe_renderResidentVisualMove(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,const EspPlayerViewState* visual,
    const struct EspNativeGameplayResourceMoveLease_s* lease,
    EspRes60WorldProbeReport* report) {
    const EspPlayerViewState* live=EspPlayerView_view();
    if(!live||!visual||live->active!=1U||
       inventory!=EspNativeGameplaySession_hdGameplayInventory()||
       !EspNativeDynamicLineRender_isHDFrameScopeActive())return 0;
    EspPlayerViewState expected=*live;
    expected.viewX=expected.destX=visual->viewX;
    expected.viewY=expected.destY=visual->viewY;
    if(memcmp(&expected,visual,sizeof(expected))!=0)return 0;
    const int32_t dx=visual->viewX-live->viewX,dy=visual->viewY-live->viewY;
    if(!((dx==0&&dy!=0&&dy>-64&&dy<64)||
         (dy==0&&dx!=0&&dx>-64&&dx<64)))return 0;
    return renderResidentPlayer(framebuffer,bytes,inventory,report,1,lease,visual);
}
int EspRes60WorldProbe_renderResidentVisualPose(uint16_t* framebuffer,size_t bytes,
    const EspBspInventory* inventory,const EspPlayerViewState* visual,
    EspRes60WorldProbeReport* report) {
    const EspPlayerViewState* canonical=EspPlayerView_view();
    if(!canonical||!visual||canonical->active!=1U||
       canonical->viewAngle<0||canonical->viewAngle>255||
       (canonical->viewAngle&63)!=0||canonical->destAngle!=canonical->viewAngle||
       visual->viewAngle<0||visual->viewAngle>255||(visual->viewAngle&63)==0||
       visual->viewAngle!=visual->destAngle||
       inventory!=EspNativeGameplaySession_hdGameplayInventory()||
       !EspNativeDynamicLineRender_isHDFrameScopeActive())return 0;
    const uint8_t difference=(uint8_t)(visual->viewAngle-canonical->viewAngle);
    if(!difference||(difference>=64U&&difference<=192U))return 0;
    EspPlayerViewState expected=*canonical;
    expected.viewAngle=expected.destAngle=visual->viewAngle;
    if(memcmp(&expected,visual,sizeof(expected))!=0)return 0;
    return renderResidentPlayer(framebuffer,bytes,inventory,report,1,NULL,visual);
}
#endif
void EspRes60WorldProbe_releaseResidentRaster(void) {
    /* Only these renderer-owned caches, NEVER the resident lifecycle. */
    EspRes60TextureProbe_reset();
    EspNativePlaneRenderer_resetRes60Metadata();
}
#endif

int EspRes60WorldProbe_renderIntro(uint16_t* framebuffer,
                                   size_t framebufferBytes,
                                   EspRes60WorldProbeReport* outReport) {
    return renderIntroCore(framebuffer, framebufferBytes, 0U, 0U, ESP_MAP_BLOCK_CELL_COUNT,outReport,ESP_MAP_ID_INTRO);
}
#if DOOMRPG_RES60_P7_NAV
int EspRes60WorldProbe_renderIntroQuarterTurns(
    uint16_t* framebuffer, size_t framebufferBytes, uint8_t quarterTurns,
    EspRes60WorldProbeReport* outReport) {
    return renderIntroCore(framebuffer, framebufferBytes,
                           quarterTurns, 0U, ESP_MAP_BLOCK_CELL_COUNT,outReport,ESP_MAP_ID_INTRO);
}
int EspRes60WorldProbe_renderIntroPosition(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint8_t position,EspRes60WorldProbeReport* outReport) {
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,position,ESP_MAP_BLOCK_CELL_COUNT,outReport,ESP_MAP_ID_INTRO);
}
#if DOOMRPG_RES60_P43_BILLBOARDS
int EspRes60WorldProbe_renderJunctionQuarterTurns(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,EspRes60WorldProbeReport* outReport) {
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,0U,
                           ESP_MAP_BLOCK_CELL_COUNT,outReport,ESP_MAP_ID_JUNCTION);
}
int EspRes60WorldProbe_renderJunctionTile(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport) {
    if(tile>=ESP_MAP_BLOCK_CELL_COUNT)return 0;
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,0U,tile,outReport,ESP_MAP_ID_JUNCTION);
}
int EspRes60WorldProbe_renderSector1(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport) {
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,0U,tile,outReport,ESP_MAP_ID_SECTOR_1);
}
int EspRes60WorldProbe_renderSector(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,uint8_t mapId,EspRes60WorldProbeReport* outReport) {
    if(!EspMapCatalog_isRes60SweepMap(mapId))return 0;
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,0U,tile,outReport,mapId);
}

int EspRes60WorldProbe_auditCatalog(void) {
    /* Only the diagnostic owns this synchronous loan. Never run with a
     * resident arena, catalog lease or another open PAK consumer. */
    if(EspMapRuntime_isLoaded() || EspAssetPack_isOpen())return 0;
#if DOOMRPG_RES60_P35_BSP_WINDOW
    size_t scratchBytes=0U;
    void* scratch=EspRes60Preview_borrowPlaneScratch(&scratchBytes);
    if(!scratch)return 0;
    if(scratchBytes<2048U){EspRes60Preview_returnPlaneScratch();return 0;}
#endif
    unsigned valid=0,geometryEligible=0;
    uint32_t maxLines=0,maxArena=0;
    for(uint8_t mapId=ESP_MAP_CATALOG_FIRST_ID;mapId<=ESP_MAP_CATALOG_LAST_ID;++mapId){
        EspBspInventory inv;
        memset(&inv,0,sizeof(inv));
        const char* name=EspMapCatalog_nameForId(mapId);
        if(!name || !
#if DOOMRPG_RES60_P35_BSP_WINDOW
            EspBspReader_inventoryPackEntryWithScratch(name,&inv,scratch,2048U)
#else
            EspBspReader_inventoryPackEntry(name,&inv)
#endif
            || EspAssetPack_isOpen() || EspMapRuntime_isLoaded() ||
            !inv.sourceBytes || inv.consumedBytes!=inv.sourceBytes ||
            inv.crc32!=inv.expectedCrc32 || !inv.plan.persistentBytes){
            printf("[RES60P61] CATALOG-REJECT mapId=%u\n",(unsigned)mapId);
            if(EspAssetPack_isOpen() || EspMapRuntime_isLoaded())break;
            continue;
        }
        ++valid;
        const unsigned eligible=inv.lines>0U && inv.lines<=ESP_RES60_SNAPSHOT_LINE_LIMIT &&
            inv.spawnIndex<1024U && !(inv.spawnDirection&63U);
        geometryEligible+=eligible;
        if(inv.lines>maxLines)maxLines=inv.lines;
        if(inv.plan.persistentBytes>maxArena)maxArena=inv.plan.persistentBytes;
        printf("[RES60P61] CATALOG mapId=%u map=%s bytes=%lu crc=%08lx arena=%lu nodes=%lu lines=%lu sprites=%lu wallIds=%lu planeIds=%lu spriteIds=%lu overflow=%lu/%lu/%lu spawn=%u angle=%u geometryEligible=%u\n",
            (unsigned)mapId,name,(unsigned long)inv.sourceBytes,(unsigned long)inv.crc32,
            (unsigned long)inv.plan.persistentBytes,(unsigned long)inv.nodes,
            (unsigned long)inv.lines,(unsigned long)inv.mapSprites,
            (unsigned long)inv.uniqueLineTextureIds,(unsigned long)inv.uniquePlaneTextureIds,
            (unsigned long)inv.uniqueMapSpriteIds,(unsigned long)inv.lineTextureIdsAbove255,
            (unsigned long)inv.textureResourceIdsAbove255,(unsigned long)inv.spriteResourceIdsAbove255,
            (unsigned)inv.spawnIndex,(unsigned)inv.spawnDirection,eligible);
    }
#if DOOMRPG_RES60_P35_BSP_WINDOW
    EspRes60Preview_returnPlaneScratch();
#endif
    const int ok=valid==ESP_MAP_CATALOG_COUNT && !EspMapRuntime_isLoaded() && !EspAssetPack_isOpen();
    printf("[RES60P61] CATALOG-%s valid=%u/%u geometryEligible=%u maxLines=%lu maxArena=%lu capacity=%u\n",
        ok?"PASS":"FAIL",valid,(unsigned)ESP_MAP_CATALOG_COUNT,geometryEligible,
        (unsigned long)maxLines,(unsigned long)maxArena,(unsigned)ESP_RES60_SNAPSHOT_LINE_LIMIT);
    return ok;
}
int EspRes60WorldProbe_renderIntroTile(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport) {
    if(tile>=ESP_MAP_BLOCK_CELL_COUNT)return 0;
    return renderIntroCore(framebuffer,framebufferBytes,quarterTurns,0U,tile,outReport,ESP_MAP_ID_INTRO);
}
#endif
#endif

#endif /* DOOMRPG_RES60_P3_WORLD: production 50% keeps no new world code */
