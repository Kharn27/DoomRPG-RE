"""Exercise the actual GIB repaint with deterministic PAK and display leaves."""
from pathlib import Path
import subprocess
import tempfile

from subtype10_gib_repaint_history import restore_pre_gib_repaint

root = Path(__file__).resolve().parents[1]
src = (root / "src/esp_native_gameplay_gib_fx.c").read_text()


def section(source, start, end):
    return source[source.index(start):source.index(end)]


constants = (
    section(src, "#define GIBFX_MAX_SPRITES", "#define HITFX_MAX_PARTICLES")
    + section(src, "#define GIBFX_RED_DARK", "#if DOOMRPG_LOGICAL_WIDTH")
)
owner = section(src, "typedef struct GibFxOwner_s", "/* One diagnostic")
cache = section(src, "static EspNativeIndexedBmp originalGibs24;", "typedef struct HitFxOwner_s")
raster = section(src, "static int gibUsesBerserk", "/* Matches Combat_worldDistToTileDist")
candidate = section(src, "#if defined(ESP_PLATFORM)\n_Static_assert(sizeof(EspNativeGameplayGibRepaintCandidate)", "static void decorateActiveHit")
previous = restore_pre_gib_repaint(src.encode()).decode()
reference = section(previous, "/* Source ParticleSystem_startup", "/* Matches Combat_worldDistToTileDist")
reference = reference.replace("drawOriginalGibChunks", "referenceAtlas").replace("drawGibPixels", "referenceRaster")

preamble = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_gameplay_gib_fx.h"
#include "esp_native_gameplay_gib_sheet.h"
#include "esp_native_indexed_bmp.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_player_state.h"
#define DOOMRPG_LOGICAL_WIDTH 160
#define DOOMRPG_LOGICAL_HEIGHT 120
static uint16_t screen[160 * 120], reference[160 * 120];
static void* framebuffer = screen;
static int packOpen, world, automap, hub, controls, failOpen, failBlit;
static unsigned metadataOpens, opens, closes, blits;
static EspNativeGameplayMonsterView view;
static EspNativeGameplayPlayerState player;
static void* Esp32PlatformVideo_framebuffer(void) { return framebuffer; }
static size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return sizeof(screen); }
static int EspNativeResidentGameplay_ownsWorldPresent(void) { return world; }
static int EspNativeResidentGameplay_isAutomapActive(void) { return automap; }
static int EspNativeGameplayHub_isActive(void) { return hub; }
static int EspNativeGameplayControls_isActive(void) { return controls; }
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) { return &view; }
const EspNativeGameplayPlayerState* EspNativeGameplayPlayerState_view(void) { return &player; }
int EspAssetPack_isOpen(void) { return packOpen; }
int EspAssetPack_open(const char* path) {
    (void)path;
    assert(!packOpen);
    if (failOpen) return 0;
    ++opens;
    return packOpen = 1;
}
void EspAssetPack_close(void) {
    assert(packOpen);
    ++closes;
    packOpen = 0;
}
EspNativeIndexedBmpStatus EspNativeIndexedBmp_open(
    const char* name, EspNativeIndexedBmp* bmp, EspNativeIndexedBmpStats* stats) {
    (void)name;
    (void)bmp;
    (void)stats;
    ++metadataOpens;
    return ESP_NATIVE_INDEXED_BMP_NOT_FOUND;
}
EspNativeIndexedBmpStatus EspNativeIndexedBmp_blit(
    const EspNativeIndexedBmp* bmp, uint16_t* fb,
    uint16_t fw, uint16_t fh, uint16_t sx, uint16_t sy,
    uint16_t width, uint16_t height, int16_t dx, int16_t dy,
    uint8_t key, EspNativeIndexedBmpStats* stats) {
    assert(packOpen && key && width && height);
    assert(dx >= 0 && dy >= 20 && dx + width <= fw && dy + height <= 100 && fh == 120);
    fb[dy * fw + dx] = bmp->paletteRgb565[0] ^ sx ^ sy;
    stats->pixelsWritten = 1;
    return ++blits == (unsigned)failBlit ? ESP_NATIVE_INDEXED_BMP_READ_FAILED :
        ESP_NATIVE_INDEXED_BMP_OK;
}
'''
main = r'''
static void fixture(uint32_t start) {
    memset(&gibFxOwner, 0, sizeof(gibFxOwner));
    memset(&view, 0, sizeof(view));
    memset(&player, 0, sizeof(player));
    memset(&originalGibs24, 0, sizeof(originalGibs24));
    memset(screen, 0, sizeof(screen));
    memset(reference, 0, sizeof(reference));
    framebuffer = screen;
    originalGibs24.width = 96;
    originalGibs24.height = 144;
    originalGibs24.paletteRgb565[0] = 0x3212;
    originalGibs24Berserk = originalGibs24;
    originalGibs24Berserk.paletteRgb565[0] = 0xc234;
    originalGibs24Ready = originalGibs24BerserkReady = 1;
    originalGibs24Unavailable = originalGibs24Report = 0;
    player.active = world = 1;
    packOpen = automap = hub = controls = failOpen = failBlit = 0;
    metadataOpens = opens = closes = blits = 0;
    view.sourceArenaFNV1a = gibFxOwner.sourceArenaFNV1a = 42;
    gibFxOwner.active = 1;
    gibFxOwner.activeSeed = 1234567;
    gibFxOwner.activeSpriteIndex = 42;
    gibFxOwner.activeDistance = 2;
    gibFxOwner.activeParticles = 24;
    gibFxOwner.clearAtMs = start + GIBFX_DISPLAY_MS;
}
int main(void) {
    EspNativeGameplayGibRepaintCandidate c, copy;
    for (unsigned tint = 0; tint < 2; ++tint) {
        const uint32_t start = UINT32_MAX - 100U;
        fixture(start);
        player.berserkerTics = tint;
        GibFxOwner before = gibFxOwner;
        const uint32_t age = 175;
        const uint32_t now = start + age;
        const uint32_t pixels = referenceRaster(reference, before.activeSeed,
            before.activeParticles, now, age, before.activeDistance);
        assert(EspNativeGameplayGibFx_paintRepaintCandidate(now, &c));
        assert(!memcmp(reference, screen, sizeof(screen)) && c.pixels == pixels);
        assert(!memcmp(&before, &gibFxOwner, sizeof(before)));
        assert(!packOpen && opens == closes && metadataOpens == 0);
        assert(!EspNativeGameplayGibFx_commitRepaintCandidate(&c, ESP_WORLD_SCANOUT_INDETERMINATE));
        copy = c;
        ++copy.pixels;
        assert(!EspNativeGameplayGibFx_canCommitRepaintCandidate(&copy));
        ++gibFxOwner.activeSeed;
        assert(!EspNativeGameplayGibFx_canCommitRepaintCandidate(&c));
        --gibFxOwner.activeSeed;
        player.berserkerTics ^= 1U;
        assert(!EspNativeGameplayGibFx_canCommitRepaintCandidate(&c));
        player.berserkerTics ^= 1U;
        assert(EspNativeGameplayGibFx_commitRepaintCandidate(&c, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
        before.pixels += pixels;
        ++before.activeRepaints;
        assert(!memcmp(&before, &gibFxOwner, sizeof(before)));
        assert(!EspNativeGameplayGibFx_commitRepaintCandidate(&c, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    }
    for (unsigned failure = 0; failure < 9; ++failure) {
        fixture(100U);
        uint32_t now = 120U;
        switch (failure) {
        case 0: hub = 1; break;
        case 1: automap = 1; break;
        case 2: controls = 1; break;
        case 3: packOpen = 1; break;
        case 4: originalGibs24Ready = 0; break;
        case 5: player.berserkerTics = 1; originalGibs24BerserkReady = 0; break;
        case 6: ++view.sourceArenaFNV1a; break;
        case 7: now = gibFxOwner.clearAtMs; break;
        case 8: framebuffer = NULL; break;
        }
        assert(!EspNativeGameplayGibFx_paintRepaintCandidate(now, &c));
        assert(opens == 0 && !memcmp(reference, screen, sizeof(screen)));
    }
    for (unsigned fail = 0; fail < 2; ++fail) {
        fixture(100U);
        failOpen = fail == 0;
        failBlit = fail == 1 ? 2 : 0;
        GibFxOwner before = gibFxOwner;
        assert(!EspNativeGameplayGibFx_paintRepaintCandidate(120, &c));
        assert(!c.framebuffer && !originalGibs24Report && !metadataOpens);
        assert(!packOpen && opens == closes);
        assert(!memcmp(&before, &gibFxOwner, sizeof(before)));
    }
    puts("GIB repaint candidate PASS: historical raster, warm atlas, transfer receipt, refusals and partial read");
    return 0;
}
'''
helpers = (
    section(src, "static uint32_t xorshift32(", "static const EspNativeGameplayMonsterView* syncOwner")
    + section(src, "static void putPixel(", "static uint32_t particleCount(")
    + section(src, "static uint32_t hitPaintHash(", "/* stateFNV1a is")
)
with tempfile.TemporaryDirectory() as td:
    source = Path(td) / "gib.c"
    exe = Path(td) / "gib"
    source.write_text(preamble + constants + owner + cache + helpers + raster + reference + candidate + main)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    "-I", str(root / "include"), str(source),
                    str(root / "src/esp_native_gameplay_gib_sheet.c"), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
