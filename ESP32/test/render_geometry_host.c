/* Differential geometry versus the seven desktop reference bodies extracted
 * by render_geometry_host.py. This host-only oracle fixture retains the desktop
 * tmpLine field; actual ESP32 Render_t has no such field. No live game RNG,
 * raster, SD or CYD is mocked into existence here. */
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <SDL.h>
#include "DoomRPG.h"
#include "Render.h"
#include "esp_render_geometry_primitives.h"

void Reference_Render_initColumnScale(Render_t*);
boolean Reference_Render_cullBoundingBox(Render_t*, Node_t*);
void Reference_Render_transform2DVerts(Render_t*, Vertex_t*);
boolean Reference_Render_clipLine(Render_t*, Line_t*);
void Reference_Render_clipVertex(Render_t*, Vertex_t*, Line_t*, int, int);
void Reference_Render_projectVertex(Render_t*, Vertex_t*);
void Reference_Render_occludeClippedLine(Render_t*, Line_t*);

/* Same inherited fixed arithmetic, using multiplication rather than a signed
 * negative left shift so UBSan can check the geometry itself. */
fixed_t DoomRPG_FixedMul(fixed_t a, fixed_t b) {
    return (fixed_t)(((int64_t)a * b) >> FRACBITS);
}
fixed_t DoomRPG_FixedDiv(fixed_t a, fixed_t b) {
    int64_t aa = a < 0 ? -(int64_t)a : a;
    int64_t bb = b < 0 ? -(int64_t)b : b;
    return (aa >> 14) >= bb ? ((a ^ b) >> 31) ^ INT_MAX :
        (fixed_t)(((int64_t)a * FRACUNIT) / b);
}

static uint32_t sample = 0x12345678U;
static int pick(int maximum) {
    sample ^= sample << 13; sample ^= sample >> 17; sample ^= sample << 5;
    return (int)(sample % (uint32_t)maximum);
}
static Render_t native, reference;
static int columns[160 + 2], refColumns[160 + 2];

static void seed(unsigned angle) {
    const int sine[4] = {0, 65536, 0, -65536};
    const int cosine[4] = {65536, 0, -65536, 0};
    memset(&native, 0, sizeof(native));
    native.screenWidth = 160; native.screenHeight = 80;
    native.screenY = 20; native.pitch = 320;
    native.fracHalfScreenWidth = 80 * FRACUNIT;
    native.viewX = pick(2048); native.viewY = pick(2048);
    native.viewCos_ = cosine[angle]; native.viewSin_ = sine[angle];
    native.viewCos = -sine[angle]; native.viewSin = cosine[angle];
    native.viewTransX = -native.viewX * native.viewCos_ - native.viewY * native.viewSin_;
    native.viewTransY = -native.viewX * native.viewSin - native.viewY * native.viewCos;
    reference = native;
    native.columnScale = columns + 1; reference.columnScale = refColumns + 1;
    for (unsigned i = 0; i < 162; ++i) columns[i] = refColumns[i] = 0xbeef;
}
static void sameScratch(void) {
    assert(memcmp(&native.tmpLine, &reference.tmpLine, sizeof(native.tmpLine)) == 0);
    assert(memcmp(columns, refColumns, sizeof(columns)) == 0);
    assert(columns[0] == 0xbeef && columns[161] == 0xbeef);
    assert(native.shapeData == NULL && native.mediaTexels == NULL);
    assert(reference.shapeData == NULL && reference.mediaTexels == NULL);
}

/* P6b: exercise the actual production projection against the frozen
 * desktop body. Include all low-depth residues, aligned and fractional
 * lateral coordinates, both signs, near-clip and large-depth boundaries,
 * legacy saturation and the independent 192-wide fallback. */
static void projectionCase(int width, int depth, int lateral, int extent) {
    Vertex_t actual = {0}, expected = {0};
    actual.x = expected.x = depth;
    actual.y = expected.y = lateral;
    actual.z = expected.z = extent;
    reference.screenWidth = width;
    reference.fracHalfScreenWidth = EspNativeRenderGeometry_fracHalfScreenWidth(width);
    EspNativeRenderGeometry_projectVertex(width, reference.fracHalfScreenWidth,
        &actual.x, &actual.y, &actual.z);
    Reference_Render_projectVertex(&reference, &expected);
    assert(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z);
}

static void projectionP6b(void) {
    for (unsigned i = 0; i < 32768U; ++i) {
        const int depth = 0x40000 + (int)(i * 256U);
        const int lateral = (int)(i % 65536U) - 16384;
        projectionCase(160, depth, lateral * FRACUNIT, (int)(i % 3U) - 1);
        projectionCase(160, depth, lateral * FRACUNIT + 127, 0);
    }
    for (unsigned i = 0; i < 256U; ++i) {
        projectionCase(160, 0x40000 + (int)i, -3 * FRACUNIT, 1);
        projectionCase(160, 0x3ff00 + (int)i, 3 * FRACUNIT + 1, -1);
        projectionCase(160, INT_MAX - (int)i, INT_MIN, 0);
        projectionCase(192, 0x40000 + (int)i, -7 * FRACUNIT, 1);
    }
    projectionCase(160, 1, -FRACUNIT, 0);
    projectionCase(160, 640, FRACUNIT, 0);
    projectionCase(160, 641, FRACUNIT, 0);
    puts("PASS P6b 66563 production projection cases vs frozen desktop");
}

int main(void) {
    projectionP6b();
    /* Render_t no longer stores this projection scalar on CYD. Keep exact
     * J2ME half-pixel bias for all bounded widths, odd and even. */
    assert(FRACBITS == 16);
    for (int width = 0; width <= 160; ++width) {
        assert(EspNativeRenderGeometry_fracHalfScreenWidth(width) ==
               ((width / 2) * FRACUNIT - 0x8000));
    }
    /* Desktop setup uses screenHeight/2 after rounding odd heights down.
     * Native world planes and sprite/wall projection reconstruct that scalar
     * from the same screenHeight. No retained Render_t half-height needed. */
    for (int height = 0; height <= 161; ++height) {
        const int normalized = height & ~1;
        assert(EspNativeRenderGeometry_halfScreenHeight(normalized) ==
               (normalized / 2));
    }
    /* Independent width corpus: the native caller controls bounded storage,
     * and no element outside the inherited viewport may be modified. */
    for (int width = 0; width <= 160; ++width) {
        seed((unsigned)width % 4U);
        native.screenWidth = reference.screenWidth = width;
        EspNativeRenderGeometry_resetColumns(native.columnScale, width);
        Reference_Render_initColumnScale(&reference);
        sameScratch();
        for (int column = 0; column < 160; ++column) {
            assert(columns[column + 1] ==
                   (column < width ? COLUMN_SCALE_INIT : 0xbeef));
        }
    }
    for (unsigned i = 0; i < 10000; ++i) {
        Line_t line, other;
        Vertex_t vertex, refVertex;
        Node_t node;
        seed(i % 4);
        EspNativeRenderGeometry_resetColumns(
            native.columnScale, native.screenWidth);
        Reference_Render_initColumnScale(&reference);
        sameScratch();
        memset(&line, 0, sizeof(line));
        line.vert1.x = (pick(37) - 4) * FRACUNIT;
        line.vert1.y = (pick(65) - 32) * FRACUNIT;
        line.vert1.z = pick(13) * FRACUNIT;
        line.vert2.x = (pick(37) - 4) * FRACUNIT;
        line.vert2.y = (pick(65) - 32) * FRACUNIT;
        line.vert2.z = pick(13) * FRACUNIT;
        other = line;
        assert(EspNativeRenderGeometry_clipLine(&line) == (int)Reference_Render_clipLine(&reference, &other));
        assert(memcmp(&line, &other, sizeof(line)) == 0);
        /* Exercise project/occlude only on admitted, forward-facing segments. */
        if (line.vert1.x >= 4 * FRACUNIT && line.vert2.x >= 4 * FRACUNIT &&
            line.vert1.y >= -line.vert1.x && line.vert1.y <= line.vert1.x &&
            line.vert2.y >= -line.vert2.x && line.vert2.y <= line.vert2.x) {
            EspNativeRenderGeometry_projectVertex(
                native.screenWidth, native.fracHalfScreenWidth,
                &line.vert1.x, &line.vert1.y, &line.vert1.z);
            EspNativeRenderGeometry_projectVertex(
                native.screenWidth, native.fracHalfScreenWidth,
                &line.vert2.x, &line.vert2.y, &line.vert2.z);
            Reference_Render_projectVertex(&reference, &other.vert1);
            Reference_Render_projectVertex(&reference, &other.vert2);
            assert(memcmp(&line, &other, sizeof(line)) == 0);
            EspNativeRenderGeometry_occludeProjectedSpan(native.columnScale,
                                                 line.vert1.x, line.vert2.x);
            Reference_Render_occludeClippedLine(&reference, &other);
            sameScratch();
        }
        /* The column owner must also match desktop for unaligned projected
         * endpoints, reversed/empty intervals, and the rightmost column. */
        {
            Line_t projected = {0};
            Line_t projectedRef;
            int from = pick(160);
            int to = from + pick(161 - from);
            projected.vert1.x = from * FRACUNIT + pick(FRACUNIT);
            projected.vert2.x = to * FRACUNIT +
                                (to == 160 ? 0 : pick(FRACUNIT));
            projectedRef = projected;
            EspNativeRenderGeometry_occludeProjectedSpan(native.columnScale,
                       projected.vert1.x, projected.vert2.x);
            Reference_Render_occludeClippedLine(&reference, &projectedRef);
            sameScratch();
        }
        /* Separate direct projection parity corpus with unaligned positive
         * depths and both signs of vertical extent, without clipping. */
        {
            Vertex_t projected, projectedRef;
            projected.x = (4 + pick(125)) * FRACUNIT + pick(FRACUNIT);
            projected.y = (pick(257) - 128) * FRACUNIT;
            projected.z = pick(65) - 32;
            projectedRef = projected;
            EspNativeRenderGeometry_projectVertex(
                native.screenWidth, native.fracHalfScreenWidth,
                &projected.x, &projected.y, &projected.z);
            Reference_Render_projectVertex(&reference, &projectedRef);
            assert(memcmp(&projected, &projectedRef,
                          sizeof(projected)) == 0);
            sameScratch();
        }
        memset(&vertex, 0, sizeof(vertex));
        vertex.x = pick(2048); vertex.y = pick(2048); vertex.z = pick(64);
        refVertex = vertex;
        EspNativeRenderGeometry_transformPoint(
            native.viewCos_, native.viewSin_, native.viewSin,
            native.viewCos, native.viewTransX, native.viewTransY,
            &vertex.x, &vertex.y);
        Reference_Render_transform2DVerts(&reference, &refVertex);
        assert(memcmp(&vertex, &refVertex, sizeof(vertex)) == 0);
        /* Fractional camera coefficients and view translations: compare
         * the exact desktop C oracle, not a duplicate arithmetic formula.
         * Restore the orientation fields before BSP culling below. */
        {
            Vertex_t actual = {0}, expected;
            actual.x = (pick(257) - 128) * FRACUNIT + pick(FRACUNIT);
            actual.y = (pick(257) - 128) * FRACUNIT + pick(FRACUNIT);
            actual.z = pick(65536) - 32768;
            expected = actual;
            reference.viewCos_ = pick(2 * FRACUNIT) - FRACUNIT;
            reference.viewSin_ = pick(2 * FRACUNIT) - FRACUNIT;
            reference.viewSin = pick(2 * FRACUNIT) - FRACUNIT;
            reference.viewCos = pick(2 * FRACUNIT) - FRACUNIT;
            reference.viewTransX = (pick(1025) - 512) * FRACUNIT;
            reference.viewTransY = (pick(1025) - 512) * FRACUNIT;
            EspNativeRenderGeometry_transformPoint(
                reference.viewCos_, reference.viewSin_,
                reference.viewSin, reference.viewCos,
                reference.viewTransX, reference.viewTransY,
                &actual.x, &actual.y);
            Reference_Render_transform2DVerts(&reference, &expected);
            assert(memcmp(&actual, &expected, sizeof(actual)) == 0);
            reference.viewCos_ = native.viewCos_;
            reference.viewSin_ = native.viewSin_;
            reference.viewSin = native.viewSin;
            reference.viewCos = native.viewCos;
            reference.viewTransX = native.viewTransX;
            reference.viewTransY = native.viewTransY;
        }
        memset(&node, 0, sizeof(node));
        node.x1 = pick(1800); node.y1 = pick(1800);
        node.x2 = node.x1 + pick(248); node.y2 = node.y1 + pick(248);
        native.skipCull = reference.skipCull = (i % 13 == 0);
        /* The columns stay live after the camera was captured: occlusion
         * writes elsewhere in the BSP walk must be observed by the culler. */
        {
            EspNativeRenderCullView cullView = {
                .viewX = native.viewX,
                .viewY = native.viewY,
                .skipCull = native.skipCull,
                .viewCosNeg = native.viewCos_,
                .viewSinNeg = native.viewSin_,
                .viewSin = native.viewSin,
                .viewCos = native.viewCos,
                .viewTransX = native.viewTransX,
                .viewTransY = native.viewTransY,
                .screenWidth = native.screenWidth,
                .fracHalfScreenWidth = native.fracHalfScreenWidth,
                .columnScale = native.columnScale,
            };
            Line_t callerLine;
            int result, expected;
            assert(sizeof(EspNativeRenderCullView) <= 64U);
            native.tmpLine.vert1.z = reference.tmpLine.vert1.z =
                (pick(17) - 8) * FRACUNIT;
            native.tmpLine.vert2.z = reference.tmpLine.vert2.z =
                (pick(17) - 8) * FRACUNIT;
            callerLine = native.tmpLine;
            {
                const int column = pick(160);
                native.columnScale[column] = COLUMN_SCALE_OCCLUDED;
                reference.columnScale[column] = COLUMN_SCALE_OCCLUDED;
            }
            result = EspNativeRenderGeometry_cullBounds(
                &cullView, node.x1, node.y1, node.x2, node.y2);
            expected = (int)Reference_Render_cullBoundingBox(&reference, &node);
            assert(result == expected);
            /* The oracle rewrites tmpLine and interpolates z; the native
             * culler returns the exact decision using private zeroed scratch. */
            assert(memcmp(&native.tmpLine, &callerLine,
                          sizeof(callerLine)) == 0);
            reference.tmpLine = callerLine; /* desktop wrapper's restore */
            sameScratch();
        }
    }
    puts("render_geometry_host: PASS 10000 seeded geometry cases, function-private BSP cull scratch and live columns, native reset/2D transforms/projections, cardinals and fractional matrices");
    return 0;
}
