#ifndef ESP_RES60_ANGLE_GEOMETRY_H
#define ESP_RES60_ANGLE_GEOMETRY_H
#include <stdint.h>

/* P91a: read-only geometry for arbitrary 8-bit view angles.
 * The caller borrows the original process-owned EspNativeTrig_view() table.
 * No global state, allocation, framebuffer or gameplay angle mutation.
 * Coordinates are bounded to the existing 32x32 world (0..2048).
 * Keep the existing cardinal fast paths until all raster owners agree.
 */
typedef struct EspRes60AngleBasis_s { int32_t sin,cos; } EspRes60AngleBasis;
typedef struct EspRes60AngleRay_s { int32_t x,y; } EspRes60AngleRay;
typedef struct EspRes60AngleHit_s {
    /* depth = numerator * (192 * 65536) / denominator;
     * compare unscaled numerators, NOT scaled depth numerators.
     * u/denominator is the exact fraction along the source segment. */
    int64_t numerator,denominator,u;
} EspRes60AngleHit;

static inline int EspRes60Angle_basis(const int32_t* table,uint8_t angle,
                                      EspRes60AngleBasis* b) {
    if(!table||!b)return 0;
    const int32_t s=table[angle], c=table[(uint8_t)(angle+64U)];
    if(s < -65536 || s > 65536 || c < -65536 || c > 65536)return 0;
    const int64_t norm=(int64_t)s*s+(int64_t)c*c;
    if(norm<INT64_C(65500)*65500 || norm>INT64_C(65572)*65572)return 0;
    if((angle&63U)==0U) {
        const int32_t expectedS=angle==64U?65536:angle==192U?-65536:0;
        const int32_t expectedC=angle==0U?65536:angle==128U?-65536:0;
        if(s!=expectedS||c!=expectedC)return 0;
    }
    b->sin=s;b->cos=c;return 1;
}

/* Signed floor matches legacy arithmetic shift even for negative offsets. */
static inline int32_t EspRes60Angle_floorQ16(int32_t v) {
    return v>=0?v/65536:-(int32_t)((-(int64_t)v+65535)/65536);
}
static inline int EspRes60Angle_camera(const EspRes60AngleBasis* b,
    int32_t x,int32_t y,int32_t* vx,int32_t* vy) {
    if(!b||!vx||!vy||x<0||x>=2048||y<0||y>=2048)return 0;
    const int32_t a=x-EspRes60Angle_floorQ16(16*b->cos);
    const int32_t d=y+EspRes60Angle_floorQ16(16*b->sin);
    if(a<0||a>=2048||d<0||d>=2048)return 0;
    *vx=a;*vy=d;return 1;
}

/* Ray components are Q16 with no early rounding. 192 forward, odd lateral.
 * Max component <= 383*65536; signed 32-bit ray components are sufficient. */
static inline int EspRes60Angle_ray(const EspRes60AngleBasis* b,unsigned col,
                                      EspRes60AngleRay* r) {
    if(!b||!r||col>=192U)return 0;
    const int32_t side=(int32_t)(2U*col)-191;
    r->x=192*b->cos+side*b->sin;
    r->y=-192*b->sin+side*b->cos;
    return 1;
}
static inline int64_t EspRes60Angle_cross(int32_t ax,int32_t ay,
                                           int32_t bx,int32_t by) {
    return (int64_t)ax*by-(int64_t)ay*bx;
}
static inline int EspRes60Angle_validPoint(int32_t x,int32_t y) {
    return x>=0&&x<=2048&&y>=0&&y<=2048;
}

/* Endpoints relative to the camera. The two exact boundary rays define
 * inclusive half-planes. Reject only if BOTH endpoints are strictly outside
 * the same half-plane. No rounded projections and no false edge rejection. */
static inline int EspRes60Angle_wedge(const EspRes60AngleBasis* b,
    int32_t ax,int32_t ay,int32_t bx,int32_t by) {
    EspRes60AngleRay l,r;
    if(!EspRes60Angle_ray(b,0U,&l)||!EspRes60Angle_ray(b,191U,&r))return 0;
    if(ax < -2048 || ax > 2048 || ay < -2048 || ay > 2048 ||
       bx < -2048 || bx > 2048 || by < -2048 || by > 2048)return 0;
    if(EspRes60Angle_cross(l.x,l.y,ax,ay)<0 &&
       EspRes60Angle_cross(l.x,l.y,bx,by)<0)return 0;
    if(EspRes60Angle_cross(r.x,r.y,ax,ay)>0 &&
       EspRes60Angle_cross(r.x,r.y,bx,by)>0)return 0;
    return 1;
}

/* Ray/segment intersection for walls and oriented source segments.
 * With endpoints in [0,2048], |num|<=8388608 and |den|<=
 * 2*383*65536*2048. num*den and all clipping/UV products fit int64_t.
 * Keep raw determinant ratios for stable nearest-hit tie ordering. */
static inline int EspRes60Angle_hit(const EspRes60AngleRay* ray,
    int32_t vx,int32_t vy,int32_t ax,int32_t ay,int32_t bx,int32_t by,
    EspRes60AngleHit* hit) {
    if(!ray||!hit||vx<0||vx>=2048||vy<0||vy>=2048||
       !EspRes60Angle_validPoint(ax,ay)||!EspRes60Angle_validPoint(bx,by)||
       ray->x < -25100288 || ray->x > 25100288 ||
       ray->y < -25100288 || ray->y > 25100288)return 0;
    const int32_t sx=bx-ax,sy=by-ay,dx=ax-vx,dy=ay-vy;
    int64_t den=EspRes60Angle_cross(ray->x,ray->y,sx,sy);
    int64_t num=EspRes60Angle_cross(dx,dy,sx,sy);
    int64_t u=EspRes60Angle_cross(dx,dy,ray->x,ray->y);
    if(!den)return 0;
    if(den<0){den=-den;num=-num;u=-u;}
    const int64_t scaled=num*INT64_C(12582912);
    if(num<=0||u<0||u>den||scaled<4*den||scaled>4096*den)return 0;
    *hit=(EspRes60AngleHit){num,den,u};return 1;
}
/* P92b: conservative half-open column interval for a straight segment.
 * For positive endpoint forward distances, perspective is monotone along
 * the segment: k=192*side/forward, column=(k+191)/2.
 * Truncation toward zero is safe after clipping negative columns to zero.
 * A segment touching/crossing the eye plane keeps all columns. No hit can
 * be removed; exact near/far clipping and ties still belong to rayHit. */
typedef struct { uint8_t first,end; } EspRes60AngleColumnSpan;
static inline EspRes60AngleColumnSpan EspRes60Angle_columnSpan(
    const EspRes60AngleBasis* b,int32_t ax,int32_t ay,int32_t bx,int32_t by) {
    const int64_t d0=(int64_t)ax*b->cos-(int64_t)ay*b->sin;
    const int64_t d1=(int64_t)bx*b->cos-(int64_t)by*b->sin;
    if(d0<=0||d1<=0)return (EspRes60AngleColumnSpan){0,192};
    const int64_t s0=(int64_t)ax*b->sin+(int64_t)ay*b->cos;
    const int64_t s1=(int64_t)bx*b->sin+(int64_t)by*b->cos;
    const int64_t x0=(192*s0+191*d0)/(2*d0);
    const int64_t x1=(192*s1+191*d1)/(2*d1);
    int64_t first=x0<x1?x0:x1,end=(x0>x1?x0:x1)+1;
    if(first<0)first=0;
    if(first>192)first=192;
    if(end<0)end=0;
    if(end>192)end=192;
    return (EspRes60AngleColumnSpan){(uint8_t)first,(uint8_t)end};
}

/* P92a: exact diagonal specialization. The original source table must
 * have equal absolute sine/cosine, otherwise use the general Q16 path.
 * No assumed 46341 constant and no quantization of non-diagonal angles. */
static inline int32_t EspRes60Angle_diagonalFactor(const EspRes60AngleBasis* b) {
    if(!b||b->sin < -65536||b->sin > 65536||
       b->cos < -65536||b->cos > 65536)return 0;
    const int32_t s=b->sin<0?-b->sin:b->sin;
    const int32_t c=b->cos<0?-b->cos:b->cos;
    return s==c?s:0;
}
static inline int EspRes60Angle_diagonalRay(const EspRes60AngleBasis* b,
    unsigned col,EspRes60AngleRay* r) {
    if(!r||col>=192U||!EspRes60Angle_diagonalFactor(b))return 0;
    const int32_t s=b->sin<0?-1:1,c=b->cos<0?-1:1;
    const int32_t k=(int32_t)(2U*col)-191;
    r->x=192*c+k*s;r->y=-192*s+k*c;
    return 1;
}
/* Reduced ray has components <=383; both determinant and U fit signed
 * 32 bits (2*383*2048). World-only numerator <=2*2048*2048.
 * Reject outside segments before expensive 64-bit products. For admitted
 * hits restore the original Q16 determinants verbatim, so tie order,
 * depth clipping, UV, wall pixels and hashes remain EXACTLY P91a.
 * factor and ray are paired by diagonalFactor/diagonalRay at the caller. */
static inline int EspRes60Angle_hitDiagonal(const EspRes60AngleRay* ray,
    int32_t factor,int32_t vx,int32_t vy,int32_t ax,int32_t ay,
    int32_t bx,int32_t by,EspRes60AngleHit* hit) {
    if(!ray||!hit||factor<=0||factor>65536||
       vx<0||vx>=2048||vy<0||vy>=2048||
       !EspRes60Angle_validPoint(ax,ay)||!EspRes60Angle_validPoint(bx,by)||
       ray->x < -383||ray->x > 383||ray->y < -383||ray->y > 383)return 0;
    const int32_t sx=bx-ax,sy=by-ay,dx=ax-vx,dy=ay-vy;
    int32_t den=ray->x*sy-ray->y*sx;
    if(!den)return 0;
    int32_t num=dx*sy-dy*sx;
    int32_t u=dx*ray->y-dy*ray->x;
    if(den<0){den=-den;num=-num;u=-u;}
    if(num<=0||u<0||u>den)return 0;
    const int64_t fullDen=(int64_t)den*factor;
    const int64_t scaled=(int64_t)num*INT64_C(12582912);
    if(scaled<4*fullDen||scaled>4096*fullDen)return 0;
    *hit=(EspRes60AngleHit){num,fullDen,(int64_t)u*factor};return 1;
}

static inline int EspRes60Angle_nearer(const EspRes60AngleHit* a,
                                       const EspRes60AngleHit* b) {
    return a->numerator*b->denominator<b->numerator*a->denominator;
}
static inline uint16_t EspRes60Angle_depth(const EspRes60AngleHit* h) {
    return (uint16_t)(h->numerator*INT64_C(12582912)/h->denominator);
}

/* Exact inverse of the ray basis (table norm is not assumed to be exactly
 * 65536^2). The common denominator keeps side/depth ratios coherent with
 * the same rays; divide only at the consuming billboard/projection boundary. */
static inline int EspRes60Angle_project(const EspRes60AngleBasis* b,
    int32_t dx,int32_t dy,int64_t* depthNum,int64_t* sideNum,int64_t* den) {
    if(!b||!depthNum||!sideNum||!den||dx < -4096||dx > 4096||
       dy < -4096||dy > 4096)return 0;
    const int64_t norm=(int64_t)b->sin*b->sin+(int64_t)b->cos*b->cos;
    if(!norm)return 0;
    *depthNum=((int64_t)dx*b->cos-(int64_t)dy*b->sin)*65536;
    *sideNum=((int64_t)dx*b->sin+(int64_t)dy*b->cos)*65536;
    *den=norm;return 1;
}
#endif
