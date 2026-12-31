#ifndef CYD_TEST_SUBTYPE10_DIAGONAL_H
#define CYD_TEST_SUBTYPE10_DIAGONAL_H
#include <stdint.h>
/* Runner-only witnesses pinned to the original PAK/C census. No geometry
 * modification. Goal and visit count are original outputs, not planner inputs. */
typedef struct CydTestSubtype10Diagonal_s {
    uint16_t tile;
    uint8_t angle;
    int16_t goalX,goalY;
    uint16_t dest;
    uint8_t visits,choice;
} CydTestSubtype10Diagonal;
static const CydTestSubtype10Diagonal cydSubtype10Diagonals[]={
    {837,0,416,1696,903,2,1},
    {837,64,352,1632,839,1,0},
    {837,128,288,1696,903,2,1},
    {837,192,352,1760,903,2,1},
    {901,0,416,1824,903,2,1},
    {901,64,352,1760,903,2,1},
    {901,128,288,1824,903,1,1},
    {901,192,352,1888,903,1,1},
    {934,0,480,1888,903,1,1},
    {934,64,416,1824,903,2,1},
    {934,128,352,1888,903,2,1},
    {934,192,416,1952,903,1,1},
    {805,0,416,1632,839,1,0},
    {805,64,352,1568,839,1,0},
    {805,128,288,1632,839,1,0},
    {805,192,352,1696,903,2,1},
    {836,0,352,1696,903,2,1},
    {836,64,288,1632,839,1,0},
    {836,128,224,1696,903,2,1},
    {836,192,288,1760,903,2,1},
    {842,0,736,1696,903,2,1},
    {842,64,672,1632,903,2,1},
    {842,128,608,1696,903,2,1},
    {842,192,672,1760,903,2,1},
    {900,0,352,1824,903,1,1},
    {900,64,288,1760,903,2,1},
    {900,128,224,1824,903,1,1},
    {900,192,288,1888,903,1,1},
    {804,0,352,1632,839,1,0},
    {804,64,288,1568,839,1,0},
    {804,128,224,1632,839,1,0},
    {804,192,288,1696,903,2,1},
    {835,0,288,1696,903,2,1},
    {835,64,224,1632,839,1,0},
    {835,128,160,1696,903,2,1},
    {835,192,224,1760,903,2,1},
    {899,0,288,1824,903,1,1},
    {899,64,224,1760,903,2,1},
    {899,128,160,1824,903,1,1},
    {899,192,224,1888,903,1,1},
    {803,0,288,1632,839,1,0},
    {803,64,224,1568,839,1,0},
    {803,128,160,1632,839,1,0},
    {803,192,224,1696,903,2,1},
};
#define CYD_SUBTYPE10_DIAGONAL_COUNT (sizeof(cydSubtype10Diagonals)/sizeof(cydSubtype10Diagonals[0]))
static inline const CydTestSubtype10Diagonal* CydTestSubtype10Diagonal_find(int32_t x,int32_t y,int32_t angle){
    for(unsigned i=0;i<CYD_SUBTYPE10_DIAGONAL_COUNT;++i){
        const CydTestSubtype10Diagonal* p=&cydSubtype10Diagonals[i];
        if(x==(int32_t)(p->tile%32U)*64+32&&y==(int32_t)(p->tile/32U)*64+32&&angle==p->angle)return p;
    }
    return 0;
}
#endif
