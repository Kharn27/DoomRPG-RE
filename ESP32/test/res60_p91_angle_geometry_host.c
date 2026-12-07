/* Independent C11 host witness; generated sine fixture is NOT PAK evidence. */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include "esp_res60_angle_geometry.h"
#include "esp_res60_locomotion_policy.h"
#include "esp_res60_hud_retention.h"
static uint32_t seed=0x91a60U;
static uint32_t next(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static int32_t coord(void){return (int32_t)(next()%2049U);}
static void cardinal(unsigned a,int32_t side,int32_t* x,int32_t* y){
    switch(a){case 0:*x=192;*y=side;break;case 64:*x=side;*y=-192;break;
    case 128:*x=-192;*y=-side;break;default:*x=-side;*y=192;break;}
}
static void retainedHudTest(void){
    static uint16_t fb[192*144],other[192*144];
    EspNativeGameplayHudModel m={0};
    EspRes60HudRetention c={0};
    for(unsigned i=0;i<192*144;++i)fb[i]=(uint16_t)(i*113U);
    assert(!EspRes60Hud_canRetainBottom(&c,fb,1,&m));
    EspRes60Hud_rememberBottom(&c,fb,1,&m);
    assert(EspRes60Hud_canRetainBottom(&c,fb,1,&m));
    assert(!EspRes60Hud_canRetainBottom(&c,fb,0,&m));
    assert(!EspRes60Hud_canRetainBottom(&c,fb,2,&m));
    assert(!EspRes60Hud_canRetainBottom(&c,other,1,&m));
    for(unsigned i=0;i<sizeof(m);++i){
        ((uint8_t*)&m)[i]^=1;
        assert(!EspRes60Hud_canRetainBottom(&c,fb,1,&m));
        ((uint8_t*)&m)[i]^=1;
    }
    fb[0]^=1;fb[192*24]^=1;
    assert(EspRes60Hud_canRetainBottom(&c,fb,1,&m));
    for(unsigned i=192*120;i<192*144;i+=31){
        fb[i]^=1;
        assert(!EspRes60Hud_canRetainBottom(&c,fb,1,&m));
        fb[i]^=1;
    }
    assert(EspRes60Hud_canRetainBottom(&c,fb,1,&m));
    c.epoch=0;assert(!EspRes60Hud_canRetainBottom(&c,fb,1,&m));
    puts("PASS P92d retained HUD model/epoch/framebuffer/pixel guards");
}
int main(void){
    retainedHudTest();
    for(unsigned action=0;action<256;++action)
    for(unsigned hd=0;hd<2;++hd)
    for(unsigned lease=0;lease<2;++lease){
        const int expected=hd&&!lease&&
            (action==1||action==2||action==3||action==4||action==9||action==10);
        assert(EspRes60Locomotion_cameraFeedback(action,hd,lease)==expected);
    }
    puts("PASS P92c locomotion feedback admission: 1024 combinations");
    int32_t trig[256];
    for(unsigned a=0;a<256;++a)
        trig[a]=(int32_t)llround(sin((double)a*acos(-1.0)/128.0)*65536.0);
    EspRes60AngleBasis bad;
    assert(!EspRes60Angle_basis(NULL,0,&bad));
    int32_t zero[256]={0};assert(!EspRes60Angle_basis(zero,0,&bad));
    unsigned long hits=0,cardinalHits=0,diagonalChecks=0,diagonalHits=0;
    const EspRes60AngleBasis unequal={46340,46341};
    assert(!EspRes60Angle_diagonalFactor(&unequal));
    for(unsigned a=0;a<256;++a){
        EspRes60AngleBasis b;assert(EspRes60Angle_basis(trig,(uint8_t)a,&b));
        const int32_t factor=EspRes60Angle_diagonalFactor(&b);
        assert((factor>0)==((a&63U)==32U));
        int32_t vx,vy;
        assert(EspRes60Angle_camera(&b,1024,1024,&vx,&vy));
        assert(vx==1024-(int32_t)floor(16.0*b.cos/65536.0));
        assert(vy==1024+(int32_t)floor(16.0*b.sin/65536.0));
        for(unsigned col=0;col<192;++col){
            EspRes60AngleRay r;assert(EspRes60Angle_ray(&b,col,&r));
            EspRes60AngleRay reduced={0,0};
            if(factor){
                assert(EspRes60Angle_diagonalRay(&b,col,&reduced));
                assert(reduced.x*factor==r.x&&reduced.y*factor==r.y);
            }
            const int32_t k=(int32_t)col*2-191;
            if(!(a&63U)){int32_t x,y;cardinal(a,k,&x,&y);
                assert(r.x==x*65536&&r.y==y*65536);}
            /* Every ray must be collinear with the independent inverse
             * projection (scaled down to fit the world coordinate contract). */
            const int32_t dx=r.x/65536,dy=r.y/65536;
            int64_t dn,sn,pd;assert(EspRes60Angle_project(&b,dx,dy,&dn,&sn,&pd));
            assert(dn>0&&pd>0);
            assert(fabsl((long double)sn/dn-(long double)k/192)<0.012L);
            for(unsigned n=0;n<40;++n){
                int32_t ax=coord(),ay=coord(),bx=coord(),by=coord();
                if(n<4){ /* actual closed room, including cardinal seams */
                    static const int32_t x[4]={0,2048,2048,0},y[4]={0,0,2048,2048};
                    ax=x[n];ay=y[n];bx=x[(n+1)&3U];by=y[(n+1)&3U];
                }
                const int32_t sx=bx-ax,sy=by-ay,px=ax-vx,py=ay-vy;
                const long double rx=(long double)r.x/65536,ry=(long double)r.y/65536;
                const long double det=rx*sy-ry*sx;
                const long double num=(long double)px*sy-(long double)py*sx;
                const long double un=(long double)px*ry-(long double)py*rx;
                const long double t=det?num/det:0, u=det?un/det:0;
                const int ref=det!=0 && t*192>=4 && t*192<=4096 && u>=0 && u<=1;
                EspRes60AngleHit h;
                const int hit=EspRes60Angle_hit(&r,vx,vy,ax,ay,bx,by,&h);
                assert(hit==ref);
                if(factor){
                    EspRes60AngleHit fast;
                    const int same=EspRes60Angle_hitDiagonal(&reduced,factor,vx,vy,ax,ay,bx,by,&fast);
                    ++diagonalChecks;
                    assert(same==hit);
                    if(same){
                        assert(fast.numerator==h.numerator&&fast.denominator==h.denominator&&fast.u==h.u);
                        ++diagonalHits;
                    }
                }
                if(!hit)continue;
                ++hits;
                assert(EspRes60Angle_wedge(&b,ax-vx,ay-vy,bx-vx,by-vy));
                const EspRes60AngleColumnSpan span=EspRes60Angle_columnSpan(&b,ax-vx,ay-vy,bx-vx,by-vy);
                assert(span.first<=col&&col<span.end);
                assert(fabsl((long double)h.u/h.denominator-u)<1e-12L);
                assert(fabsl((long double)h.numerator*12582912/h.denominator-t*192)<1e-9L);
                assert(!EspRes60Angle_nearer(&h,&h));
                if(!(a&63U)){
                    int32_t x,y;cardinal(a,k,&x,&y);
                    int64_t d=(int64_t)x*sy-(int64_t)y*sx;
                    int64_t v=(int64_t)px*sy-(int64_t)py*sx;
                    int64_t z=(int64_t)px*y-(int64_t)py*x;
                    if(d<0){d=-d;v=-v;z=-z;}
                    assert(h.numerator==v&&h.denominator==d*65536&&h.u==z*65536);
                    assert(EspRes60Angle_depth(&h)==v*192/d);
                    ++cardinalHits;
                }
            }
        }
    }
    assert(hits>100000&&cardinalHits>1000);
    assert(diagonalChecks==4U*192U*40U&&diagonalHits>0);
    printf("PASS P92a exact diagonal determinants: %lu cases, %lu hits\n",diagonalChecks,diagonalHits);
    printf("PASS RES60-P91a all 256 angles, 192 rays, %lu hits, %lu exact cardinal hits\n",hits,cardinalHits);
    return 0;
}
