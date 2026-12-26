#!/usr/bin/env python3
"""Regression: committed monster movement must not reuse the spawn BSP leaf.

Compiles the actual production spriteLeaf/cachedSpriteLeaf/visibleReadOnly
function bodies with a three-node BSP and a projected map-sprite getter.
Negative mutants remove the MOVE or subtype7 authored-child bypass and MUST fail.
Synthetic BSP only: hardware playtesting remains the final visual witness.
"""
from pathlib import Path
import os
import shlex
import subprocess
import tempfile
import re

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src" / "esp_native_bsp_visibility.c").read_text()
CC = shlex.split(os.environ.get("CC", "cc"))


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def extract(signature):
    require(SOURCE.count(signature) == 1, "missing unique production body: " + signature)
    start = SOURCE.index(signature)
    brace = SOURCE.index("{", start)
    depth = 0
    for pos in range(brace, len(SOURCE)):
        if SOURCE[pos] == "{":
            depth += 1
        elif SOURCE[pos] == "}":
            depth -= 1
            if depth == 0:
                return SOURCE[start:pos + 1]
    raise AssertionError("unbalanced production C function: " + signature)


CACHE = extract("static int cachedSpriteLeaf(")
LEAF = extract("static int spriteLeaf(")
QUERY = extract("int EspNativeBspVisibility_mapSpriteVisibleReadOnly(")
POSITION_LEAF = extract("int EspNativeBspVisibility_positionLeaf(")
POSITION = extract("int EspNativeBspVisibility_positionVisible(")
DECLS = re.findall(
    r"static struct \{\s*const uint8_t\* arena;[\s\S]*?\} spriteLeafCache;",
    SOURCE,
)
require(len(DECLS) == 1, "expected exactly one real 2-KiB cache declaration")
require("esp_native_gameplay_monster_movement_publish.h" in SOURCE,
        "visibility must depend on the explicit native projection owner")
require("EspNativeGameplayMonsterMovementPublish_isProjected(" in CACHE,
        "moving-monster cache bypass missing")
require("spriteLeaf(runtime, &sprite, outLeaf)" in CACHE,
        "projected coordinates must reach the real BSP traversal")

PREFIX = r"""
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define MAX_BSP_DEPTH 64U
#define MAX_CACHED_SPRITE_LEAVES 1024U
#define UNCACHED_SPRITE_LEAF UINT16_MAX
#define ESP_NATIVE_BSP_VISIBILITY_MAX_NODES 512U

typedef struct {
    const uint8_t *arena;
    uint32_t arenaFNV1a, nodeCount, mapSpriteCount;
} EspMapRuntimeView;
typedef struct { uint16_t x, y; uint32_t info; } EspMapSprite;
typedef struct { uint32_t args1, args2; } EspMapNode;
typedef struct { uint32_t visibleLeaves[16]; } EspNativeBspVisibilityState;

static EspMapRuntimeView map;
static EspMapNode nodes[3];
static uint8_t arenaA, arenaB;
static int projected, pairAdmitted;
static uint16_t movedX = 64U, rawX = 64U, birthX[2];
typedef struct { uint8_t flags; } EspNativeSubtype7PairState;
typedef enum { ESP_NATIVE_SUBTYPE7_ROLE_NONE=0, ESP_NATIVE_SUBTYPE7_ROLE_PARENT=1,
    ESP_NATIVE_SUBTYPE7_ROLE_FIRST=2, ESP_NATIVE_SUBTYPE7_ROLE_SECOND=3
} EspNativeSubtype7Role;
static EspNativeSubtype7Role EspNativeSubtype7Owner_find(
    uint32_t arena, uint16_t sprite, EspNativeSubtype7PairState* pair) {
    if (!pairAdmitted || arena != map.arenaFNV1a || !pair ||
        sprite < 280U || sprite > 281U) return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
    pair->flags = 0U; /* before the grouped catalog publication */
    return sprite == 280U ? ESP_NATIVE_SUBTYPE7_ROLE_FIRST :
                            ESP_NATIVE_SUBTYPE7_ROLE_SECOND;
}
static uint32_t spriteReads, nodeReads, projectionChecks;

static const EspMapRuntimeView* EspMapRuntime_view(void) { return &map; }
int EspNativeGameplayMonsterMovementPublish_isProjected(uint16_t index) {
    ++projectionChecks;
    return index == 279U && projected;
}
static int EspMapRuntime_getMapSprite(uint32_t index, EspMapSprite* sprite) {
    if (sprite == NULL || index >= map.mapSpriteCount) return 0;
    ++spriteReads;
    uint16_t x = index == 279U && projected ? movedX : rawX;
    if (pairAdmitted && index >= 280U && index <= 281U)
        x = birthX[index - 280U];
    *sprite = (EspMapSprite){ x, 64U, 0U };
    return 1;
}
static int EspMapRuntime_getNode(uint32_t index, EspMapNode* node) {
    if (node == NULL || index >= map.nodeCount) return 0;
    ++nodeReads;
    *node = nodes[index];
    return 1;
}
static void EspNativeSpriteVisual_coordinates(
    uint16_t x, uint16_t y, uint32_t info, int* outX, int* outY) {
    (void)info;
    *outX = x; *outY = y;
}
"""

CHECKS = r"""
static void selectLeaf(EspNativeBspVisibilityState* state, unsigned int leaf) {
    memset(state, 0, sizeof(*state));
    state->visibleLeaves[leaf >> 5] = 1UL << (leaf & 31U);
}
static void init(void) {
    memset(nodes, 0, sizeof(nodes));
    /* x > 96 -> leaf 1, x <= 96 -> leaf 2. */
    nodes[0].args1 = 0x00010000UL | 96U;
    nodes[0].args2 = (2UL << 16) | 1UL;
    map = (EspMapRuntimeView){ &arenaA, 0x12345678U, 3U, 320U };
    projected = pairAdmitted = 0;
    movedX = rawX = birthX[0] = birthX[1] = 64U;
    spriteReads = nodeReads = projectionChecks = 0U;
}
int main(void) {
    EspNativeBspVisibilityState visible;
    uint32_t leaf = UINT32_MAX, before;

    init();
    /* First renderer admission caches the immutable spawn leaf. */
    selectLeaf(&visible, 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 2U && spriteReads == 1U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(spriteReads == 1U); /* untouched sprite is still cached */

    /* Door crossing: renderer sees projected x=128, combat/topology moved too.
     * The former immutable cache incorrectly returned leaf 2 here. */
    projected = 1; movedX = 128U;
    selectLeaf(&visible, 1U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 1U && spriteReads == 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 1U && spriteReads == 3U);

    /* Another committed movement / rollback must also take effect. */
    movedX = 64U;
    selectLeaf(&visible, 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 2U && spriteReads == 4U);

    /* Static objects never pay a repeated leaf traversal. */
    before = spriteReads;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,12U,&leaf));
    assert(leaf == 2U && spriteReads == before + 1U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,12U,&leaf));
    assert(spriteReads == before + 1U);

    /* Deactivation: a sprite that never moved is once again cache-only. */
    projected = 0;
    before = spriteReads;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 2U && spriteReads == before);

    /* Authored children may already have cached leaves before admission.
     * Birth uses projected positions without MOVE or consumed catalog flags. */
    assert(!projected);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,280U,&leaf));
    assert(leaf == 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,281U,&leaf));
    assert(leaf == 2U);
    pairAdmitted = 1;
    birthX[0] = 128U;
    selectLeaf(&visible, 1U);
    before = spriteReads;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,280U,&leaf));
    assert(leaf == 1U && spriteReads == before + 1U);
    assert(!EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,281U,&leaf));
    assert(leaf == 2U);
    /* A subsequent read (including a later corpse) remains projected. */
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,280U,&leaf));
    assert(leaf == 1U);
    birthX[1] = 128U;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,281U,&leaf));
    assert(leaf == 1U);
    /* Reverse the spatial staging, without poisoning the immutable cache. */
    birthX[1] = birthX[0] = 64U;
    selectLeaf(&visible, 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,281U,&leaf));
    assert(leaf == 2U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,280U,&leaf));
    assert(leaf == 2U);
    pairAdmitted = 0;
    before = spriteReads;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,280U,&leaf));
    assert(leaf == 2U && spriteReads == before);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,281U,&leaf));
    assert(leaf == 2U && spriteReads == before);

    /* Save/load rebuild of the same map replaces the cached arena identity. */
    map.arena = &arenaB; map.arenaFNV1a += 1U;
    rawX = 128U;
    selectLeaf(&visible, 1U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == 1U && spriteReads == before + 1U);

    /* Large maps already bypass the bounded cache. */
    map.mapSpriteCount = 1100U;
    before = spriteReads;
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,1099U,&leaf));
    assert(leaf == 1U && spriteReads == before + 1U);
    assert(EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,1099U,&leaf));
    assert(spriteReads == before + 2U);

    /* Explicit old position must not use the live projected leaf/cache. */
    assert(!EspNativeBspVisibility_positionVisible(&visible,279U,64U,64U,&leaf));
    assert(leaf == 2U);
    assert(EspNativeBspVisibility_positionVisible(&visible,279U,128U,64U,&leaf));
    assert(leaf == 1U);
    assert(!EspNativeBspVisibility_positionVisible(&visible,1100U,64U,64U,&leaf));
    assert(leaf == UINT32_MAX);

    /* Corrupt BSP child remains fail-closed, no stale leaf admitted. */
    map.arenaFNV1a += 1U;
    nodes[0].args2 = 0xffff0001UL;
    rawX = 64U; map.mapSpriteCount = 320U;
    leaf = 7U;
    assert(!EspNativeBspVisibility_mapSpriteVisibleReadOnly(&visible,279U,&leaf));
    assert(leaf == UINT32_MAX);
    assert(projectionChecks > 0U && nodeReads > 0U);
    puts("native_bsp_moving_sprite_visibility_host: PASS moving leaf, static cache, map reset, invalid BSP");
    return 0;
}
"""


def build_and_run(cache_body, directory, label):
    binary = directory / label
    source = directory / (label + ".c")
    source.write_text(
        PREFIX + "\n" + DECLS[0] + "\n" + LEAF + "\n" +
        cache_body + "\n" + QUERY + "\n" + POSITION_LEAF + "\n" + POSITION + "\n" + CHECKS
    )
    command = CC + ["-O2", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    str(source), "-o", str(binary)]
    compile_result = subprocess.run(command, capture_output=True, text=True)
    require(compile_result.returncode == 0,
            label + " compile failed: " + compile_result.stderr)
    return subprocess.run([str(binary)], capture_output=True, text=True)


# P6c: actual production depthColumns versus the frozen P6b scalar loop.
# Keep signed fixed arithmetic and source-column order; test untouched guards,
# equality, clipped spans, empty/reversed and invalid depth (partial writes).
DEPTH_PREFIX = r"""
#include <assert.h>
#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#define MAXINT INT_MAX
typedef struct { int x,y; } Vertex;
typedef struct { Vertex vert1,vert2; } Line_t;
typedef struct { int screenLeft,screenRight; int *columnScale; } Render_t;
static int DoomRPG_FixedMul(int a,int b) {
    return (int)(((int64_t)a*b)>>16);
}
"""
DEPTH_REFERENCE = r"""
static int referenceDepthColumns(Render_t* r, Line_t* line) {
    int dx = line->vert2.x - line->vert1.x;
    int step;
    int dDepth;
    int x;
    int x2;
    int depth;

    if (dx <= 0) return 1;
    step = (MAXINT / dx) << 1;
    dDepth = (int)DoomRPG_FixedMul(line->vert2.y - line->vert1.y, step);
    x = (line->vert1.x + 65535) >> 16;
    x2 = (line->vert2.x + 65535) >> 16;
    if (x < r->screenLeft) x = r->screenLeft;
    if (x2 > r->screenRight) x2 = r->screenRight;
    depth = line->vert1.y +
            DoomRPG_FixedMul((x << 16) - line->vert1.x, dDepth);

    while (x < x2) {
        int scale;
        if (depth <= 0) return 0;
        scale = (0x40000000 / depth) << 2;
        depth += dDepth;
        if (r->columnScale[x] >= scale) r->columnScale[x] = scale;
        ++x;
    }
    return 1;
}
"""
DEPTH_CHECKS = r"""
static uint32_t rng=0x32ab0041U;
static unsigned next(void) { rng=rng*1664525U+1013904223U; return rng; }
static void runDepth(Line_t line,int left,int right,unsigned trial) {
    int a[162],b[162];
    const int scale=line.vert1.y>=4 ? (0x40000000/line.vert1.y)<<2 : 0;
    for(unsigned i=0;i<162;++i)
        a[i]=b[i]=i%4==0 ? scale : i%4==1 ? INT_MAX :
                  i%4==2 ? 0 : (int)(next()&0x7fffffffU);
    a[0]=b[0]=1234567; a[161]=b[161]=7654321;
    Render_t r={left,right,a+1},ref={left,right,b+1};
    int expected=referenceDepthColumns(&ref,&line);
    assert(depthColumns(&r,&line)==expected);
    assert(!memcmp(a,b,sizeof(a)));
    assert(a[0]==1234567 && a[161]==7654321);
    (void)trial;
}
int main(void) {
    for(unsigned i=0;i<50000;++i) {
        int x=(int)(next()%160U), end=x+(int)(next()%(161U-(unsigned)x));
        int x1=x*65536+(int)(next()%65536U);
        int x2=end*65536+(end==160?0:(int)(next()%65536U));
        int depth=4+(int)(next()%2000000U), other=depth;
        if(i%5==1) other=4+(int)(next()%2000000U);
        if(i%5==2) other=depth+1;
        if(i%5==3) depth=other=0;
        if(i%5==4) {depth=1000;other=-1000;}
        if(i%7==0) {int t=x1;x1=x2;x2=t;}
        Line_t line={{x1,depth},{x2,other}};
        int left=(int)(next()%81U),right=80+(int)(next()%81U);
        runDepth(line,left,right,i);
    }
    for(int d=4;d<=65536;d+=7) {
        Line_t line={{0,d},{160*65536,d}};
        runDepth(line,0,160,0);
    }
    /* Positive depth below fast-path admission: historical scalar fallback. */
    {
        Line_t line={{0,3},{160*65536,3}};
        runDepth(line,0,160,0);
    }
    puts("PASS P6c exact BSP column depth: 59363 differential spans");
    return 0;
}
"""

def check_depth_columns(directory):
    source = directory / "depth.c"
    binary = directory / "depth"
    source.write_text(DEPTH_PREFIX + extract("static int depthColumns(") +
                      "\n" + DEPTH_REFERENCE + DEPTH_CHECKS)
    subprocess.run(CC + ["-O2", "-std=c11", "-Wall", "-Wextra", "-Werror",
                         "-fwrapv", str(source), "-o", str(binary)], check=True)
    subprocess.run([str(binary)], check=True)


def main():
    with tempfile.TemporaryDirectory(prefix="doomrpg-bsp-moving-monster-") as tmp:
        directory = Path(tmp)
        check_depth_columns(directory)
        passed = build_and_run(CACHE, directory, "real")
        require(passed.returncode == 0, passed.stderr + passed.stdout)
        require("PASS moving leaf" in passed.stdout, passed.stdout)
        # Negative witness: reintroduce the former immutable-leaf behavior.
        marker = "(spriteIndex <= UINT16_MAX &&\n" \
                 "         EspNativeGameplayMonsterMovementPublish_isProjected(\n" \
                 "             (uint16_t)spriteIndex))"
        require(CACHE.count(marker) == 1, "mutant precondition changed")
        mutant = CACHE.replace(marker, "0")
        rejected = build_and_run(mutant, directory, "mutant")
        require(rejected.returncode != 0,
                "old stale-leaf implementation unexpectedly passed regression")
        birth_marker = ("role == ESP_NATIVE_SUBTYPE7_ROLE_FIRST ||\n"
                        "            role == ESP_NATIVE_SUBTYPE7_ROLE_SECOND")
        require(CACHE.count(birth_marker) == 1, "birth mutant precondition changed")
        birth_mutant = CACHE.replace(birth_marker, "((void)role, 0)")
        rejected = build_and_run(birth_mutant, directory, "birth_mutant")
        require(rejected.returncode != 0,
                "stale subtype7 birth leaf unexpectedly passed regression")
    print("PASS moving-monster BSP regression: production C + MOVE and birth stale-cache mutants rejected")


if __name__ == "__main__":
    main()
