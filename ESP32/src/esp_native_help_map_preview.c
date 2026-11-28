#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_asset_pack.h"
#include "esp_bsp_reader.h"
#include "esp_native_help_map_preview.h"

#define W ESP_HELP_MAP_PREVIEW_W
#define H ESP_HELP_MAP_PREVIEW_H
#define NEAR 4
#define FAR 4096
#define MAX_LINES 2048U
#define MAX_MATERIALS 32U
#define LINE_BYTES 10U
#define MAP_NAME "/intro.bsp"

/* Same source cardinal camera, 64-high walls and 36-high eye as RES60.
 * A streamed line pass reduces the BSP to exact nearest rational hits.
 * No global EspMapRuntime, player, graphics catalog or mutable map owner. */
typedef struct {
    int64_t num, den;
    uint16_t id, depth;
    int16_t top, bottom;
    uint8_t u;
} HelpHit;
typedef struct {
    EspAssetPackEntry mappings, palettes, walls;
    uint32_t pairs, logical, idBase, paletteEntries;
    uint8_t tile[2048];
    uint16_t palette[16];
    uint8_t planes[2048];
    HelpHit hit[W];
    uint8_t demand[256];
    uint8_t records[32U * LINE_BYTES];
    EspBspInventory inventory;
} HelpWork;
static uint16_t* picture;
static uint8_t attempted;

static uint16_t rd16(const uint8_t* p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t rd32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
        ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}
static uint16_t shade(uint16_t c, unsigned depth) {
    const unsigned loss = depth / 8U > 96U ? 96U : depth / 8U;
    const unsigned k = 256U - loss;
    return (uint16_t)(((((c >> 11) & 31U) * k >> 8) << 11) |
        ((((c >> 5) & 63U) * k >> 8) << 5) | ((c & 31U) * k >> 8));
}
static void basis(unsigned angle, int* fx, int* fy, int* rx, int* ry) {
    *fx = angle == 0U ? 1 : angle == 128U ? -1 : 0;
    *fy = angle == 64U ? -1 : angle == 192U ? 1 : 0;
    *rx = -*fy;
    *ry = *fx;
}
static void consider(HelpWork* w, const uint8_t* p,
                     int cx, int cy, int fx, int fy, int rx, int ry) {
    const uint32_t flags = rd32(p + 6);
    int x1 = p[0] * 8, y1 = p[1] * 8;
    int x2 = p[2] * 8, y2 = p[3] * 8;
    const int id = rd16(p + 4);
    int sx, sy, vx, vy, extent, x;
    /* Same special-line exclusion as the read-only RES60 wall preview. */
    if ((flags & 0x20000002UL) != 0U || id > 255) return;
    /* Match original source-line door offsets, not gameplay mutations. */
    if (flags & 0x200U) {
        const int d = (flags & 8U) ? 3 : (flags & 16U) ? -3 : 0;
        x1 += d; x2 += d;
    } else if (flags & 0x100U) {
        const int d = (flags & 8U) ? 3 : (flags & 16U) ? -3 : 0;
        y1 += d; y2 += d;
    }
    sx = x2 - x1; sy = y2 - y1; vx = x1 - cx; vy = y1 - cy;
    extent = abs(sx) > abs(sy) ? abs(sx) : abs(sy);
    if (!extent) return;
    for (x = 0; x < W; ++x) {
        const int lateral = 2 * x + 1 - W;
        const int dx = fx * W + rx * lateral;
        const int dy = fy * W + ry * lateral;
        int64_t den = (int64_t)dx * sy - (int64_t)dy * sx;
        int64_t num = (int64_t)vx * sy - (int64_t)vy * sx;
        int64_t u = (int64_t)vx * dy - (int64_t)vy * dx;
        HelpHit* h = &w->hit[x];
        if (!den) continue;
        if (den < 0) { den = -den; num = -num; u = -u; }
        if (num <= 0 || u < 0 || u > den ||
            num * W < NEAR * den || num * W > FAR * den ||
            (h->den && num * h->den >= h->num * den)) continue;
        h->num = num; h->den = den; h->id = (uint16_t)id;
        h->depth = (uint16_t)(num * W / den);
        if (flags & 0x8000U) u = den - u;
        h->u = (uint8_t)((extent * u / den) & 63);
    }
}
static int prepareMaterials(HelpWork* w) {
    uint8_t m[16], p[4], t[4];
    uint32_t shapes, sprites, bytes;
    if (!EspAssetPack_findEntry("mappings.bin", &w->mappings) ||
        !EspAssetPack_findEntry("palettes.bin", &w->palettes) ||
        !EspAssetPack_findEntry("wtexels.bin", &w->walls) ||
        !EspAssetPack_readRange(&w->mappings, 0, m, sizeof(m)) ||
        !EspAssetPack_readRange(&w->palettes, 0, p, sizeof(p)) ||
        !EspAssetPack_readRange(&w->walls, 0, t, sizeof(t))) return 0;
    w->pairs = rd32(m); shapes = rd32(m + 4);
    w->logical = rd32(m + 8); sprites = rd32(m + 12);
    bytes = rd32(p);
    if (!w->pairs || w->pairs > 4096U || shapes > 4096U ||
        !w->logical || w->logical > 4096U || sprites > 4096U ||
        w->palettes.size < 4U || w->walls.size < 4U ||
        bytes != w->palettes.size - 4U || (bytes & 1U) ||
        rd32(t) != w->walls.size - 4U) return 0;
    w->idBase = 16U + (w->pairs + shapes) * 8U;
    w->paletteEntries = bytes / 2U;
    return w->mappings.size == w->idBase + (w->logical + sprites) * 2U;
}
static int loadMaterial(HelpWork* w, unsigned id) {
    uint8_t b[2], pair[8], raw[32];
    uint32_t actual, offset, pal;
    unsigned i;
    if (id >= w->logical ||
        !EspAssetPack_readRange(&w->mappings, w->idBase + id * 2U, b, sizeof(b))) return 0;
    actual = rd16(b);
    if (actual >= w->pairs ||
        !EspAssetPack_readRange(&w->mappings, 16U + actual * 8U, pair, sizeof(pair))) return 0;
    offset = rd32(pair); pal = rd32(pair + 4);
    if ((offset & 1U) || offset / 2U > w->walls.size - 4U ||
        2048U > w->walls.size - 4U - offset / 2U ||
        pal > w->paletteEntries || 16U > w->paletteEntries - pal ||
        !EspAssetPack_readRange(&w->walls, 4U + offset / 2U, w->tile, sizeof(w->tile)) ||
        !EspAssetPack_readRange(&w->palettes, 4U + pal * 2U, raw, sizeof(raw))) return 0;
    for (i = 0; i < 16U; ++i) {
        const uint16_t c = rd16(raw + i * 2U);
        w->palette[i] = (uint16_t)(((c & 31U) << 11) | (c & 0x07e0U) | (c >> 11));
    }
    return 1;
}
static uint16_t sample(const HelpWork* w, unsigned index) {
    return w->palette[(w->tile[index >> 1] >> ((index & 1U) * 4U)) & 15U];
}
static int isWall(const HelpHit* h, int y) {
    return h->den && y >= h->top && y < h->bottom;
}
/* Plane map convention matches esp_native_plane_renderer.c:
 * floor first, ceiling second, tile index y*32+x, texel y*64+x.
 * Perspective is a bounded preview, not the gameplay fixed-point raster. */
static int planePixel(const HelpWork* w, int cx, int cy,
                      int fx, int fy, int rx, int ry, int x, int y,
                      unsigned* id, unsigned* uv, unsigned* depth) {
    const int distance = abs(2 * y + 1 - H);
    const int d = W * (y < H / 2 ? 28 : 36) / distance;
    const int side = (2 * x + 1 - W) * d / W;
    const int wx = cx + fx * d + rx * side;
    const int wy = cy + fy * d + ry * side;
    if (wx < 0 || wy < 0 || wx >= 2048 || wy >= 2048) return 0;
    *id = w->planes[(y < H / 2 ? 1024 : 0) + (wy / 64) * 32 + wx / 64];
    *uv = (unsigned)((wy & 63) * 64 + (wx & 63));
    *depth = (unsigned)d;
    return 1;
}
void EspNativeHelpMapPreview_reset(void) {
    free(picture); picture = NULL; attempted = 0;
}
const uint16_t* EspNativeHelpMapPreview_pixels(void) { return picture; }

int EspNativeHelpMapPreview_prepare(void) {
    HelpWork* w = NULL;
    uint16_t* next = NULL;
    EspAssetPackEntry bsp;
    int fx, fy, rx, ry, cx, cy, x, y;
    uint32_t base, count, i, materials = 0, wallColumns = 0;
    unsigned wallPixels = 0, planePixels = 0;
    int opened = 0, ok = 0;
    const char* stage = "admission";
    if (attempted) return picture != NULL;
    attempted = 1;
    if (EspAssetPack_isOpen()) goto done;
    w = (HelpWork*)calloc(1, sizeof(*w));
    next = (uint16_t*)malloc(W * H * sizeof(*next));
    if (!w || !next) { stage = "heap"; goto done; }
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;
    opened = 1;
    stage = "bsp";
    if (!EspBspReader_inventoryPackEntry(MAP_NAME, &w->inventory) ||
        !EspAssetPack_findEntry(MAP_NAME, &bsp) ||
        bsp.size != w->inventory.sourceBytes ||
        bsp.crc32 != w->inventory.crc32 ||
        w->inventory.trailingBytes || w->inventory.spawnIndex >= 1024U ||
        (w->inventory.spawnDirection & 63U) ||
        !w->inventory.lines || w->inventory.lines > MAX_LINES ||
        w->inventory.plan.planeMapBytes != sizeof(w->planes)) goto done;
    basis(w->inventory.spawnDirection, &fx, &fy, &rx, &ry);
    cx = (w->inventory.spawnIndex % 32U) * 64 + 32 - 16 * fx;
    cy = (w->inventory.spawnIndex / 32U) * 64 + 32 - 16 * fy;
    stage = "lines";
    for (base = 0; base < w->inventory.lines; base += count) {
        count = w->inventory.lines - base;
        if (count > 32U) count = 32U;
        if (!EspAssetPack_readRange(&bsp, w->inventory.sections.linesOffset + base * LINE_BYTES,
                                    w->records, count * LINE_BYTES)) goto done;
        for (i = 0; i < count; ++i)
            consider(w, w->records + i * LINE_BYTES, cx, cy, fx, fy, rx, ry);
    }
    for (x = 0; x < W; ++x) {
        HelpHit* h = &w->hit[x];
        if (!h->den) continue;
        h->top = (int16_t)(H / 2 - 28 * W / (2 * h->depth));
        h->bottom = (int16_t)(h->top + 64 * W / (2 * h->depth));
        w->demand[h->id] = 1;
        ++wallColumns;
    }
    if (!wallColumns) goto done;
    stage = "planes";
    if (!EspAssetPack_readRange(&bsp, w->inventory.sections.planeTexturesOffset,
                                w->planes, sizeof(w->planes))) goto done;
    for (y = 0; y < H; ++y) {
        const uint8_t* c = y < H / 2 ? w->inventory.ceilingRgb : w->inventory.floorRgb;
        for (x = 0; x < W; ++x) {
            unsigned id, uv, depth;
            next[y * W + x] = rgb(c[0], c[1], c[2]);
            if (!isWall(&w->hit[x], y) &&
                planePixel(w, cx, cy, fx, fy, rx, ry, x, y, &id, &uv, &depth))
                w->demand[id] = 1;
        }
    }
    stage = "materials";
    if (!prepareMaterials(w)) goto done;
    for (i = 0; i < 256U; ++i) {
        if (!w->demand[i]) continue;
        if (++materials > MAX_MATERIALS || !loadMaterial(w, i)) goto done;
        for (x = 0; x < W; ++x) {
            const HelpHit* h = &w->hit[x];
            for (y = 0; y < H; ++y) {
                unsigned id, uv, depth;
                if (isWall(h, y)) {
                    if (h->id != i) continue;
                    uv = (unsigned)h->u * 64U + (unsigned)((y - h->top) * 64 / (h->bottom - h->top));
                    next[y * W + x] = shade(sample(w, uv), h->depth);
                    ++wallPixels;
                } else if (planePixel(w, cx, cy, fx, fy, rx, ry, x, y, &id, &uv, &depth) && id == i) {
                    next[y * W + x] = shade(sample(w, uv), depth);
                    ++planePixels;
                }
            }
        }
    }
    if (!wallPixels) goto done;
    picture = next; next = NULL; ok = 1;
    printf("[HELPMAP] READY map=Entrance crc=%08x camera=%d,%d angle=%u lines=%u columns=%u materials=%u walls=%u planes=%u cache=%u scratch=%u world=no\n",
           (unsigned)w->inventory.crc32, cx, cy, (unsigned)w->inventory.spawnDirection,
           (unsigned)w->inventory.lines, (unsigned)wallColumns, (unsigned)materials,
           wallPixels, planePixels, (unsigned)(W * H * sizeof(uint16_t)), (unsigned)sizeof(*w));
done:
    if (opened) EspAssetPack_close();
    free(next); free(w);
    if (!ok) printf("[HELPMAP] FALLBACK stage=%s source=original-wall\n", stage);
    return ok;
}
