#ifndef CYD_TEST_SUBTYPE10_DIAGONAL_H
#define CYD_TEST_SUBTYPE10_DIAGONAL_H
#include <stdint.h>
/* Runner-only witnesses pinned to the original PAK/C census. No geometry
 * modification. Goal and visit count are original outputs, not planner inputs. */
typedef struct CydTestSubtype10Diagonal_s {
    uint16_t tile;
    uint8_t angle;
    int16_t goalX,goalY;
    uint8_t visits;
} CydTestSubtype10Diagonal;
static const CydTestSubtype10Diagonal cydSubtype10Diagonals[]={
    {934,64,416,1824,2},
    {901,0,416,1824,2},
    {842,128,608,1696,2},
    {837,0,416,1696,2},
    {836,0,352,1696,2},
    {900,0,352,1824,1},
    {899,0,288,1824,1},
    {805,192,352,1696,2},
    {900,64,288,1760,2},
    {804,192,288,1696,2},
    {835,0,288,1696,2},
    {899,64,224,1760,2},
    {803,192,224,1696,2},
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
