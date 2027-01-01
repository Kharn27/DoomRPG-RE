"""Strict inverse of P25/P27 native plane additions; frozen Git SHA stays unchanged."""

def restore_pre_res60_planes(source: bytes) -> bytes:
    # P92h live-only Serial compaction: reverse exact additions before historical checks.
    if b"#define RES60_LIVE_QUIET()" in source:
        for new, old in (
            (b"if (res60 && !RES60_LIVE_QUIET()) DRPG_LOGI(\"[RES60P30]", b"if (res60) DRPG_LOGI(\"[RES60P30]"),
            (b"if(!RES60_LIVE_QUIET()) DRPG_LOGI(\"[RES60P27] RESOLVE us=", b"DRPG_LOGI(\"[RES60P27] RESOLVE us="),
            (b"if(!RES60_LIVE_QUIET()) DRPG_LOGI(\"[RES60P29] CACHE heapSlots=6", b"DRPG_LOGI(\"[RES60P29] CACHE heapSlots=6"),
            (b"if(!RES60_LIVE_QUIET()) DRPG_LOGI(\"[RES60P28] META cache=HIT", b"DRPG_LOGI(\"[RES60P28] META cache=HIT"),
            (b"#include \"esp_native_raster_contract.h\"\n#if defined(ARDUINO) && defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER && defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include \"esp_native_dynamic_line_render.h\"\n#define RES60_LIVE_QUIET() EspNativeDynamicLineRender_isHDFrameScopeActive()\n#else\n#define RES60_LIVE_QUIET() 0\n#endif\n", b"#include \"esp_native_raster_contract.h\"\n"),
        ):
            assert source.count(new) == 1, "P92h Serial inverse drift"
            source = source.replace(new, old, 1)
    # Undo the exact P91b arbitrary-angle additions before all historical inverses.
    for new, old in (
        ("    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n    if(angle&63){\n        EspRes60AngleBasis basis;\n        if(!EspRes60Angle_basis(EspNativeTrig_view(),(uint8_t)angle,&basis))return 0;\n        render.viewSin=basis.sin;render.viewCos=basis.cos;\n    }\n#endif".encode("utf-8"), "    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;".encode("utf-8")),
        ("#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n        (angle < 0 || angle > 255) ||\n#else\n        (angle != 0 && angle != 64 && angle != 128 && angle != 192) ||\n#endif".encode("utf-8"), "        (angle != 0 && angle != 64 && angle != 128 && angle != 192) ||".encode("utf-8")),
        ("#include \"esp_native_raster_contract.h\"\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n#include \"esp_native_trig.h\"\n#include \"esp_res60_angle_geometry.h\"\n#endif\n".encode("utf-8"), "#include \"esp_native_raster_contract.h\"\n".encode("utf-8")),
    ):
        assert source.count(new) == 1, 'P91b plane historical inverse drift'
        source = source.replace(new, old, 1)
    # Undo P30 exactly before the frozen P29/P28/P27 inverses.
    p30 = [
        [
            "#if DOOMRPG_RES60_P30_SPAN_REUSE\n    if (res60) DRPG_LOGI(\"[RES60P30] SPAN reuseHits=%lu pixels=%lu\\n\",\n        (unsigned long)work->spanReuseHits,(unsigned long)work->stats.pixelsRendered);\n#endif\n    work->stats.rendered = 1U;\n    work->stats.active = 1U;",
            "    work->stats.rendered = 1U;\n    work->stats.active = 1U;"
        ],
        [
            "#if DOOMRPG_RES60_P30_SPAN_REUSE\n    if (work->render->screenWidth == 192)\n        return spanPlaneRes60(work,x,y,planeCells,param5,param6,param7,param8,count);\n#endif\n    pitch = work->render->pitch >> 1;\n    pixels =",
            "    pitch = work->render->pitch >> 1;\n    pixels ="
        ],
        [
            "/* P30: row-local last material/slot, no extra texel allocation.\n * No other acquisition happens while reusing the slot. Refresh LRU age\n * and hit count exactly once per pixel, including across uint32 wrap. */\n#if DOOMRPG_RES60_P30_SPAN_REUSE\nstatic int spanPlaneRes60(PlaneWork* work, int x, int y,\n                         const uint8_t* planeCells,\n                         int32_t param5, int32_t param6,\n                         int32_t param7, int32_t param8, int count) {\n    uint16_t* pixels = (uint16_t*)work->render->pixels +\n                       (work->render->pitch >> 1)*y+x;\n    const PlaneTextureDesc* desc = NULL;\n    PlaneCacheSlot* slot = NULL;\n    while (--count >= 0) {\n        const uint32_t u5 = (uint32_t)param5;\n        const uint32_t u6 = (uint32_t)param6;\n        const uint32_t cellIndex =\n            ((u6 >> 17) & 0x3e0U) + ((u5 << 5) >> 27);\n        const uint32_t texelIndex =\n            ((u6 >> 10) & 0x0fc0U) + ((u5 << 10) >> 26);\n        if (cellIndex >= ESP_MAP_PLANE_CELL_COUNT || texelIndex >= 4096U)\n            return 0;\n        const uint8_t logicalId = planeCells[cellIndex];\n        if (slot != NULL && desc->logicalId == logicalId) {\n            ++work->cacheClock;\n            if (work->cacheClock == 0U) work->cacheClock = 1U;\n            slot->lastUse = work->cacheClock;\n            ++work->stats.cacheHits;\n            ++work->spanReuseHits;\n        } else {\n            const int descIndex = findTextureIndex(work, logicalId);\n            if (descIndex < 0) return 0;\n            desc = &work->textures[descIndex];\n            if (!acquireTexture(work, desc, &slot) ||\n                slot == NULL || !slot->valid) return 0;\n        }\n        const uint8_t packed = slot->texels[texelIndex >> 1];\n        const uint8_t paletteIndex = (uint8_t)((texelIndex & 1U)\n            ? ((packed >> 4) & 0x0fU) : (packed & 0x0fU));\n        *pixels++ = desc->paletteRgb565[paletteIndex];\n        ++work->stats.pixelsRendered;\n        param5 = (int32_t)((uint32_t)param5 + (uint32_t)param7);\n        param6 = (int32_t)((uint32_t)param6 + (uint32_t)param8);\n    }\n    return 1;\n}\n#endif\n\n",
            ""
        ],
        [
            "    uint32_t cacheClock;\n#if DOOMRPG_RES60_P30_SPAN_REUSE\n    uint32_t spanReuseHits;\n#endif\n    EspNativePlaneRenderStats stats;",
            "    uint32_t cacheClock;\n    EspNativePlaneRenderStats stats;"
        ],
        [
            "#define EXPECTED_PLANE_MAP_BYTES 2048U\n#ifndef DOOMRPG_RES60_P30_SPAN_REUSE\n#define DOOMRPG_RES60_P30_SPAN_REUSE DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\n#endif\n",
            "#define EXPECTED_PLANE_MAP_BYTES 2048U\n"
        ]
    ]
    for new, original in p30:
        new, original = new.encode('utf-8'), original.encode('utf-8')
        assert source.count(new) == 1, 'P30 historical inverse drift'
        source = source.replace(new, original, 1)
    p29 = [
    [
        "#define PLANE_TEXTURE_BYTES 2048U\n#define PLANE_PALETTE_COLORS 16U\n#define MAX_PLANE_TEXTURES 24U\n#define PLANE_HEAP_CACHE_SLOTS 6U\n#if DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\n#define PLANE_CACHE_SLOTS 9U\n#else\n#define PLANE_CACHE_SLOTS 6U\n#endif\n#define EXPECTED_PLANE_MAP_BYTES 2048U\n\ntypedef struct PlaneTextureDesc_s {",
        "#define PLANE_TEXTURE_BYTES 2048U\n#define PLANE_PALETTE_COLORS 16U\n#define MAX_PLANE_TEXTURES 24U\n#define PLANE_CACHE_SLOTS 6U\n#define EXPECTED_PLANE_MAP_BYTES 2048U\n\ntypedef struct PlaneTextureDesc_s {"
    ],
    [
        "    uint32_t i;\n    if (work == NULL) return;\n    for (i = 0U; i < PLANE_CACHE_SLOTS; ++i) {\n#if DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\n        /* Slots 6..8 are borrowed, never freed by this owner. */\n        if (i < PLANE_HEAP_CACHE_SLOTS)\n#endif\n        free(work->cache[i].texels);\n        work->cache[i].texels = NULL;\n        work->cache[i].source = NULL;",
        "    uint32_t i;\n    if (work == NULL) return;\n    for (i = 0U; i < PLANE_CACHE_SLOTS; ++i) {\n        free(work->cache[i].texels);\n        work->cache[i].texels = NULL;\n        work->cache[i].source = NULL;"
    ],
    [
        "    uint32_t i;\n    if (work == NULL) return 0;\n    memset(work->cache, 0, sizeof(work->cache));\n    for (i = 0U; i < PLANE_HEAP_CACHE_SLOTS; ++i) {\n        work->cache[i].texels = (uint8_t*)malloc(PLANE_TEXTURE_BYTES);\n        if (work->cache[i].texels == NULL) {\n            if (i == 0U) {",
        "    uint32_t i;\n    if (work == NULL) return 0;\n    memset(work->cache, 0, sizeof(work->cache));\n    for (i = 0U; i < PLANE_CACHE_SLOTS; ++i) {\n        work->cache[i].texels = (uint8_t*)malloc(PLANE_TEXTURE_BYTES);\n        if (work->cache[i].texels == NULL) {\n            if (i == 0U) {"
    ],
    [
        "    return planeStats.active == 1U ? &planeStats : NULL;\n}\n\nstatic int renderPlanes(struct Render_s* renderBase, int res60, void* scratch, size_t scratchBytes) {\n#if !DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\n    (void)scratch;\n    (void)scratchBytes;\n#endif\n    Render_t* render = (Render_t*)renderBase;\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    PlaneWork* work;",
        "    return planeStats.active == 1U ? &planeStats : NULL;\n}\n\nstatic int renderPlanes(struct Render_s* renderBase, int res60) {\n    Render_t* render = (Render_t*)renderBase;\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    PlaneWork* work;"
    ],
    [
        "        const uint32_t metaAt=EspRes60Profile_nowUs();\n#endif\n        if (!resolveTextures(work)) goto done;\n#if DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\n        /* P27 metadata used slot zero only; the P17 loan is independent.\n         * Append only to a full six-slot heap cache: preserve contiguous\n         * valid slot scan and existing allocation-pressure fallback. */\n        if (scratch != NULL && scratchBytes == 3U*PLANE_TEXTURE_BYTES &&\n            work->cache[PLANE_HEAP_CACHE_SLOTS-1U].texels != NULL) {\n            for (uint32_t i=PLANE_HEAP_CACHE_SLOTS;i<PLANE_CACHE_SLOTS;++i)\n                work->cache[i].texels=(uint8_t*)scratch+(i-PLANE_HEAP_CACHE_SLOTS)*PLANE_TEXTURE_BYTES;\n            DRPG_LOGI(\"[RES60P29] CACHE heapSlots=6 borrowedSlots=3 bytes=6144\\n\");\n        } else {\n            DRPG_LOGI(\"[RES60P29] CACHE borrowedSlots=0 fallback=1\\n\");\n        }\n#endif\n#if defined(ARDUINO)\n        DRPG_LOGI(\"[RES60P27] RESOLVE us=%lu\\n\",\n                  (unsigned long)(EspRes60Profile_nowUs()-metaAt));",
        "        const uint32_t metaAt=EspRes60Profile_nowUs();\n#endif\n        if (!resolveTextures(work)) goto done;\n#if defined(ARDUINO)\n        DRPG_LOGI(\"[RES60P27] RESOLVE us=%lu\\n\",\n                  (unsigned long)(EspRes60Profile_nowUs()-metaAt));"
    ],
    [
        "}\n \nint EspNativePlaneRenderer_render(struct Render_s* renderBase) {\n    return renderPlanes(renderBase, 0, NULL, 0U);\n}\n\n#if DOOMRPG_RES60_P25_TEXTURED_PLANES\nstatic int renderRes60Core(uint16_t* framebuffer, size_t bytes,\n                                      int x, int y, int angle, int viewZ,\n                                      void* scratch, size_t scratchBytes) {\n    EspNativeRasterWorldViewport viewport;\n    Render_t render;\n    EspNativePlaneRenderer_reset();",
        "}\n \nint EspNativePlaneRenderer_render(struct Render_s* renderBase) {\n    return renderPlanes(renderBase, 0);\n}\n\n#if DOOMRPG_RES60_P25_TEXTURED_PLANES\nint EspNativePlaneRenderer_renderRes60(uint16_t* framebuffer, size_t bytes,\n                                      int x, int y, int angle, int viewZ) {\n    EspNativeRasterWorldViewport viewport;\n    Render_t render;\n    EspNativePlaneRenderer_reset();"
    ],
    [
        "    render.viewCos = angle == 0 ? 65536 : angle == 128 ? -65536 : 0;\n    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n    const int ok=renderPlanes(&render, 1, scratch, scratchBytes);\n    if (!ok) EspNativePlaneRenderer_resetRes60Metadata();\n    return ok;\n#else\n    return renderPlanes(&render, 1, scratch, scratchBytes);\n#endif\n}\nint EspNativePlaneRenderer_renderRes60(uint16_t* framebuffer, size_t bytes,\n                                      int x, int y, int angle, int viewZ) {\n    return renderRes60Core(framebuffer,bytes,x,y,angle,viewZ,NULL,0U);\n}\n#if DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH\nint EspNativePlaneRenderer_renderRes60WithScratch(uint16_t* framebuffer, size_t bytes,\n                      int x, int y, int angle, int viewZ, void* scratch, size_t scratchBytes) {\n    /* Reject a bad or overlapping loan without touching either buffer. */\n    const uintptr_t f=(uintptr_t)framebuffer, s=(uintptr_t)scratch;\n    if (framebuffer==NULL || scratch==NULL || scratchBytes!=6144U ||\n        bytes!=55296U || f>UINTPTR_MAX-bytes || s>UINTPTR_MAX-scratchBytes ||\n        (f<s+scratchBytes && s<f+bytes)) {\n        EspNativePlaneRenderer_reset();\n        return 0;\n    }\n    return renderRes60Core(framebuffer,bytes,x,y,angle,viewZ,scratch,scratchBytes);\n}\n#endif\n#endif\n",
        "    render.viewCos = angle == 0 ? 65536 : angle == 128 ? -65536 : 0;\n    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n    const int ok=renderPlanes(&render, 1);\n    if (!ok) EspNativePlaneRenderer_resetRes60Metadata();\n    return ok;\n#else\n    return renderPlanes(&render, 1);\n#endif\n}\n#endif\n"
    ]
]
    for new, original in p29:
        new = new.encode("utf-8")
        original = original.encode("utf-8")
        assert source.count(new) == 1, "P29 historical inverse drift"
        source = source.replace(new, original, 1)
    # P28 exact inverse first; then the unchanged P25/P27 inverse below.
    p28 = [
    [
        "\nstatic EspNativePlaneRenderStats planeStats;\n\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n/* Compact metadata only. All texel bytes remain transient. The exact-size\n * allocation is owned by the preview map lease, never Classic gameplay. */\ntypedef struct PlaneDescriptorLease_s {\n    const uint8_t* planeMap;\n    uint32_t arenaFNV, sourceCRC;\n    EspAssetPackEntry mappings, palettes, wall;\n    uint16_t count;\n    PlaneTextureDesc desc[];\n} PlaneDescriptorLease;\nstatic PlaneDescriptorLease* descriptorLease;\nstatic size_t descriptorBytes(uint16_t count) {\n    return sizeof(PlaneDescriptorLease)+(size_t)count*sizeof(PlaneTextureDesc);\n}\nvoid EspNativePlaneRenderer_resetRes60Metadata(void) {\n    if (descriptorLease != NULL) {\n        DRPG_LOGI(\"[RES60P28] RELEASE bytes=%u\\n\",\n                  (unsigned)descriptorBytes(descriptorLease->count));\n        free(descriptorLease);\n        descriptorLease=NULL;\n    }\n}\nstatic int sameEntry(const EspAssetPackEntry* a,const EspAssetPackEntry* b) {\n    return a->nameHash==b->nameHash && a->offset==b->offset &&\n           a->size==b->size && a->crc32==b->crc32 && a->flags==b->flags;\n}\nstatic int restoreDescriptors(PlaneWork* work,const EspAssetPackEntry* mappings,\n                              const EspAssetPackEntry* palettes) {\n    const PlaneDescriptorLease* c=descriptorLease;\n    if (c==NULL || c->planeMap!=work->runtime->planeMap ||\n        c->arenaFNV!=work->runtime->arenaFNV1a || c->sourceCRC!=work->runtime->sourceCrc32 ||\n        c->count!=work->textureCount || c->count>MAX_PLANE_TEXTURES ||\n        !sameEntry(&c->mappings,mappings) || !sameEntry(&c->palettes,palettes) ||\n        !sameEntry(&c->wall,&work->wallTexels)) return 0;\n    for (uint16_t i=0;i<c->count;++i)\n        if (c->desc[i].logicalId!=work->textures[i].logicalId) return 0;\n    memcpy(work->textures,c->desc,(size_t)c->count*sizeof(PlaneTextureDesc));\n    DRPG_LOGI(\"[RES60P28] META cache=HIT bytes=%u textures=%u\\n\",\n              (unsigned)descriptorBytes(c->count),(unsigned)c->count);\n    return 1;\n}\nstatic void retainDescriptors(const PlaneWork* work,const EspAssetPackEntry* mappings,\n                              const EspAssetPackEntry* palettes) {\n    PlaneDescriptorLease* c;\n    const size_t bytes=descriptorBytes(work->textureCount);\n    if (descriptorLease!=NULL) return;\n    c=(PlaneDescriptorLease*)malloc(bytes);\n    if (c==NULL) {\n        DRPG_LOGI(\"[RES60P28] META cache=FALLBACK bytes=%u\\n\",(unsigned)bytes);\n        return;\n    }\n    c->planeMap=work->runtime->planeMap;\n    c->arenaFNV=work->runtime->arenaFNV1a;\n    c->sourceCRC=work->runtime->sourceCrc32;\n    c->mappings=*mappings;\n    c->palettes=*palettes;\n    c->wall=work->wallTexels;\n    c->count=work->textureCount;\n    memcpy(c->desc,work->textures,(size_t)c->count*sizeof(PlaneTextureDesc));\n    descriptorLease=c;\n    DRPG_LOGI(\"[RES60P28] META cache=MISS bytes=%u textures=%u\\n\",\n              (unsigned)bytes,(unsigned)c->count);\n}\n#endif\n\nstatic uint16_t readLe16(const uint8_t* p) {\n    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));\n}",
        "\nstatic EspNativePlaneRenderStats planeStats;\n\nstatic uint16_t readLe16(const uint8_t* p) {\n    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));\n}"
    ],
    [
        "        !EspAssetPack_findEntry(\"wtexels.bin\", &work->wallTexels) ||\n        mappings.size < MAPPINGS_HEADER_BYTES ||\n        palettes.size < PALETTES_HEADER_BYTES ||\n        work->wallTexels.size < WALL_TEXEL_HEADER_BYTES) return 0;\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n    if (scratch != NULL && descriptorLease != NULL) {\n        /* P13 has already checked the immutable arena on warm frames.\n         * Recheck all three PAK entry identities before using cached metadata. */\n        if (!restoreDescriptors(work,&mappings,&palettes)) {\n            DRPG_LOGE(\"[RES60P28] FAIL CLOSED stage=descriptor-identity\\n\");\n            return 0;\n        }\n        return 1;\n    }\n#endif\n    if (!EspAssetPack_readRange(&mappings, 0U, mappingHeader,\n                                sizeof(mappingHeader)) ||\n        !EspAssetPack_readRange(&palettes, 0U, paletteHeader,\n                                sizeof(paletteHeader)) ||",
        "        !EspAssetPack_findEntry(\"wtexels.bin\", &work->wallTexels) ||\n        mappings.size < MAPPINGS_HEADER_BYTES ||\n        palettes.size < PALETTES_HEADER_BYTES ||\n        work->wallTexels.size < WALL_TEXEL_HEADER_BYTES ||\n        !EspAssetPack_readRange(&mappings, 0U, mappingHeader,\n                                sizeof(mappingHeader)) ||\n        !EspAssetPack_readRange(&palettes, 0U, paletteHeader,\n                                sizeof(paletteHeader)) ||"
    ],
    [
        "                  (unsigned)idWindow.hits,(unsigned)pairWindow.hits,(unsigned)paletteWindow.hits);\n    }\n#endif\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n    if (scratch != NULL) retainDescriptors(work,&mappings,&palettes);\n#endif\n    return 1;\n}\n",
        "                  (unsigned)idWindow.hits,(unsigned)pairWindow.hits,(unsigned)paletteWindow.hits);\n    }\n#endif\n    return 1;\n}\n"
    ],
    [
        "    render.viewZ = viewZ;\n    render.viewCos = angle == 0 ? 65536 : angle == 128 ? -65536 : 0;\n    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n#if DOOMRPG_RES60_P28_DESCRIPTOR_LEASE\n    const int ok=renderPlanes(&render, 1);\n    if (!ok) EspNativePlaneRenderer_resetRes60Metadata();\n    return ok;\n#else\n    return renderPlanes(&render, 1);\n#endif\n}\n#endif\n",
        "    render.viewZ = viewZ;\n    render.viewCos = angle == 0 ? 65536 : angle == 128 ? -65536 : 0;\n    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n    return renderPlanes(&render, 1);\n}\n#endif\n"
    ]
]
    for new, original in p28:
        new = new.encode("utf-8")
        original = original.encode("utf-8")
        assert source.count(new) == 1, "P28 historical inverse drift"
        source = source.replace(new, original, 1)
    pairs = [
    [
        "#include \"esp_map_runtime.h\"\n#include \"esp_native_plane_renderer.h\"\n#include \"esp_render_geometry_primitives.h\"\n#include \"esp_native_raster_contract.h\"\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS && defined(ARDUINO)\n#include \"esp_res60_profile.h\"\n#endif\n\n#define MAPPINGS_HEADER_BYTES 16U\n#define MAPPING_PAIR_BYTES 8U",
        "#include \"esp_map_runtime.h\"\n#include \"esp_native_plane_renderer.h\"\n#include \"esp_render_geometry_primitives.h\"\n\n#define MAPPINGS_HEADER_BYTES 16U\n#define MAPPING_PAIR_BYTES 8U"
    ],
    [
        "    return work->textureCount > 0U;\n}\n\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n/* Three independent 512-byte entry-relative windows occupy 1536 bytes of\n * the FIRST EXISTING 2048-byte texel lease before it holds any texel.\n * No additional payload allocation; the LRU is still invalid at this point. */\ntypedef struct PlaneMetadataWindow_s {\n    uint32_t base, length, reads, hits;\n} PlaneMetadataWindow;\nstatic int readMetadata(const EspAssetPackEntry* entry, uint32_t offset,\n                        void* dst, size_t length, PlaneMetadataWindow* w,\n                        uint8_t* scratch) {\n    uint32_t base, available;\n    if (offset > entry->size || length > entry->size - offset) return 0;\n    if (scratch == NULL) return EspAssetPack_readRange(entry, offset, dst, length);\n    if (w->length && offset >= w->base &&\n        offset-w->base <= w->length && length <= w->length-(offset-w->base)) {\n        memcpy(dst, scratch+offset-w->base, length);\n        ++w->hits;\n        return 1;\n    }\n    base = offset & ~511U;\n    if (length > 512U-(offset-base)) base=offset;\n    available=entry->size-base;\n    if (available>512U) available=512U;\n    w->length=0U;\n    if (length>available-(offset-base) ||\n        !EspAssetPack_readRange(entry,base,scratch,available)) return 0;\n    ++w->reads;\n    w->base=base;\n    w->length=available;\n    memcpy(dst,scratch+offset-base,length);\n    return 1;\n}\n#endif\n\nstatic int resolveTextures(PlaneWork* work) {\n    EspAssetPackEntry mappings;\n    EspAssetPackEntry palettes;",
        "    return work->textureCount > 0U;\n}\n\nstatic int resolveTextures(PlaneWork* work) {\n    EspAssetPackEntry mappings;\n    EspAssetPackEntry palettes;"
    ],
    [
        "    uint8_t wallHeader[WALL_TEXEL_HEADER_BYTES];\n    uint32_t wallDataBytes;\n    uint16_t i;\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n    PlaneMetadataWindow idWindow={0}, pairWindow={0}, paletteWindow={0};\n    uint8_t* scratch = work != NULL ? work->cache[0].texels : NULL;\n#endif\n\n    if (work == NULL || !EspAssetPack_isOpen() ||\n        !EspAssetPack_findEntry(\"mappings.bin\", &mappings) ||",
        "    uint8_t wallHeader[WALL_TEXEL_HEADER_BYTES];\n    uint32_t wallDataBytes;\n    uint16_t i;\n\n    if (work == NULL || !EspAssetPack_isOpen() ||\n        !EspAssetPack_findEntry(\"mappings.bin\", &mappings) ||"
    ],
    [
        "        uint32_t p;\n\n        if ((uint32_t)out->logicalId >= textureIdCount ||\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n            !readMetadata(&mappings, textureIdBase + (uint32_t)out->logicalId*2U,\n                          idBytes,sizeof(idBytes),&idWindow,scratch)) return 0;\n#else\n            !EspAssetPack_readRange(&mappings,\n                                    textureIdBase +\n                                        (uint32_t)out->logicalId * 2U,\n                                    idBytes, sizeof(idBytes))) return 0;\n#endif\n\n        actual = readLe16(idBytes);\n        if (actual >= texelPairs || actual > UINT16_MAX ||\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n            !readMetadata(&mappings,MAPPINGS_HEADER_BYTES+actual*MAPPING_PAIR_BYTES,\n                          pair,sizeof(pair),&pairWindow,scratch ? scratch+512U : NULL)) return 0;\n#else\n            !EspAssetPack_readRange(&mappings,\n                                    MAPPINGS_HEADER_BYTES +\n                                        actual * MAPPING_PAIR_BYTES,\n                                    pair, sizeof(pair))) return 0;\n#endif\n\n        sourceOffset = (int32_t)readLe32(pair);\n        paletteOffset = (int32_t)readLe32(pair + 4U);",
        "        uint32_t p;\n\n        if ((uint32_t)out->logicalId >= textureIdCount ||\n            !EspAssetPack_readRange(&mappings,\n                                    textureIdBase +\n                                        (uint32_t)out->logicalId * 2U,\n                                    idBytes, sizeof(idBytes))) return 0;\n\n        actual = readLe16(idBytes);\n        if (actual >= texelPairs || actual > UINT16_MAX ||\n            !EspAssetPack_readRange(&mappings,\n                                    MAPPINGS_HEADER_BYTES +\n                                        actual * MAPPING_PAIR_BYTES,\n                                    pair, sizeof(pair))) return 0;\n\n        sourceOffset = (int32_t)readLe32(pair);\n        paletteOffset = (int32_t)readLe32(pair + 4U);"
    ],
    [
        "                    (WALL_TEXEL_HEADER_BYTES +\n                     ((uint32_t)sourceOffset >> 1))) return 0;\n\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n        if (!readMetadata(&palettes,PALETTES_HEADER_BYTES+(uint32_t)paletteOffset*2U,\n                          paletteRaw,sizeof(paletteRaw),&paletteWindow,\n                          scratch ? scratch+1024U : NULL)) return 0;\n#else\n        if (!EspAssetPack_readRange(\n                &palettes,\n                PALETTES_HEADER_BYTES + (uint32_t)paletteOffset * 2U,\n                paletteRaw, sizeof(paletteRaw))) return 0;\n#endif\n\n        out->actualId = (uint16_t)actual;\n        out->sourceTexelOffset = (uint32_t)sourceOffset;",
        "                    (WALL_TEXEL_HEADER_BYTES +\n                     ((uint32_t)sourceOffset >> 1))) return 0;\n\n        if (!EspAssetPack_readRange(\n                &palettes,\n                PALETTES_HEADER_BYTES + (uint32_t)paletteOffset * 2U,\n                paletteRaw, sizeof(paletteRaw))) return 0;\n\n        out->actualId = (uint16_t)actual;\n        out->sourceTexelOffset = (uint32_t)sourceOffset;"
    ],
    [
        "                sourceToFramebuffer565(readLe16(&paletteRaw[p * 2U]));\n        }\n    }\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n    if (scratch != NULL) {\n        DRPG_LOGI(\"[RES60P27] META reads=%u/%u/%u hits=%u/%u/%u scratch=existing-lease\\n\",\n                  (unsigned)idWindow.reads,(unsigned)pairWindow.reads,(unsigned)paletteWindow.reads,\n                  (unsigned)idWindow.hits,(unsigned)pairWindow.hits,(unsigned)paletteWindow.hits);\n    }\n#endif\n    return 1;\n}\n",
        "                sourceToFramebuffer565(readLe16(&paletteRaw[p * 2U]));\n        }\n    }\n    return 1;\n}\n"
    ],
    [
        "    return planeStats.active == 1U ? &planeStats : NULL;\n}\n\nstatic int renderPlanes(struct Render_s* renderBase, int res60) {\n    Render_t* render = (Render_t*)renderBase;\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    PlaneWork* work;",
        "    return planeStats.active == 1U ? &planeStats : NULL;\n}\n\nint EspNativePlaneRenderer_render(struct Render_s* renderBase) {\n    Render_t* render = (Render_t*)renderBase;\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    PlaneWork* work;"
    ],
    [
        "    if (render == NULL || runtime == NULL ||\n        !EspMapRuntime_isLoaded() || !EspAssetPack_isOpen() ||\n        render->pixels == NULL || render->framebuffer == NULL ||\n        (!res60 && (render->screenWidth != 160 || render->screenHeight != 80)) ||\n        (res60 && (!DOOMRPG_RES60_P25_TEXTURED_PLANES ||\n                   render->screenWidth != 192 || render->screenHeight != 96)) ||\n        render->screenLeft != 0 || render->screenTop != 0 ||\n        render->screenRight != render->screenWidth ||\n        render->screenBottom != render->screenHeight ||",
        "    if (render == NULL || runtime == NULL ||\n        !EspMapRuntime_isLoaded() || !EspAssetPack_isOpen() ||\n        render->pixels == NULL || render->framebuffer == NULL ||\n        render->screenWidth != 160 || render->screenHeight != 80 ||\n        render->screenLeft != 0 || render->screenTop != 0 ||\n        render->screenRight != render->screenWidth ||\n        render->screenBottom != render->screenHeight ||"
    ],
    [
        "    work->render = render;\n    work->runtime = runtime;\n\n#if DOOMRPG_RES60_P27_METADATA_WINDOWS\n    if (res60) {\n        if (!collectTextures(work) || !initCache(work)) goto done;\n#if defined(ARDUINO)\n        const uint32_t metaAt=EspRes60Profile_nowUs();\n#endif\n        if (!resolveTextures(work)) goto done;\n#if defined(ARDUINO)\n        DRPG_LOGI(\"[RES60P27] RESOLVE us=%lu\\n\",\n                  (unsigned long)(EspRes60Profile_nowUs()-metaAt));\n#endif\n    } else\n#endif\n    if (!collectTextures(work) || !resolveTextures(work) || !initCache(work)) {\n        goto done;\n    }",
        "    work->render = render;\n    work->runtime = runtime;\n\n    if (!collectTextures(work) || !resolveTextures(work) || !initCache(work)) {\n        goto done;\n    }"
    ],
    [
        "    }\n    return ok;\n}\n \nint EspNativePlaneRenderer_render(struct Render_s* renderBase) {\n    return renderPlanes(renderBase, 0);\n}\n\n#if DOOMRPG_RES60_P25_TEXTURED_PLANES\nint EspNativePlaneRenderer_renderRes60(uint16_t* framebuffer, size_t bytes,\n                                      int x, int y, int angle, int viewZ) {\n    EspNativeRasterWorldViewport viewport;\n    Render_t render;\n    EspNativePlaneRenderer_reset();\n    if (framebuffer == NULL || x < 0 || x >= 2048 ||\n        y < 0 || y >= 2048 || viewZ < 0 || viewZ > 64 ||\n        (angle != 0 && angle != 64 && angle != 128 && angle != 192) ||\n        !EspNativeRasterContract_prepareWorld(\n            ESP_NATIVE_RASTER_RES60, bytes, 384, 192, 96,\n            ESP_NATIVE_RASTER_COLUMN_CAPACITY, &viewport)) return 0;\n    memset(&render, 0, sizeof(render));\n    render.framebuffer = (uint8_t*)framebuffer;\n    render.pixels = (short*)(framebuffer + viewport.worldFirstPixel);\n    render.pitch = (int)viewport.raster.pitchPixels * 2;\n    render.screenWidth = render.screenRight = viewport.raster.worldWidth;\n    render.screenHeight = render.screenBottom = viewport.raster.worldHeight;\n    render.viewX = x;\n    render.viewY = y;\n    render.viewZ = viewZ;\n    render.viewCos = angle == 0 ? 65536 : angle == 128 ? -65536 : 0;\n    render.viewSin = angle == 64 ? 65536 : angle == 192 ? -65536 : 0;\n    return renderPlanes(&render, 1);\n}\n#endif\n",
        "    }\n    return ok;\n}"
    ]
]
    for new, original in pairs:
        new = new.encode("utf-8")
        original = original.encode("utf-8")
        assert source.count(new) == 1, "RES60 plane historical inverse drift"
        source = source.replace(new, original, 1)
    return source
