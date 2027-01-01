#ifndef ESP_RES60_BILLBOARD_QUEUE_H
#define ESP_RES60_BILLBOARD_QUEUE_H
#include <stdint.h>
/* Stable far-to-near order, then original parent/copy enumeration.
 * edge bit 0 retains the original diagnostic; bits 1..2 identify CROSS
 * copies even when two have identical depth. No change to 8B record. */
#define ESP_RES60_QUEUE_CAPACITY 64U
typedef struct Res60BillboardCandidate_s {
    uint16_t index,depth;
    int16_t side;
    uint8_t edge;
} Res60BillboardCandidate;
static inline int EspRes60Queue_before(Res60BillboardCandidate a,Res60BillboardCandidate b) {
    if(a.depth!=b.depth)return a.depth>b.depth;
    if(a.index!=b.index)return a.index<b.index;
    return (a.edge>>1U)<(b.edge>>1U);
}
/* Return 1 for every eligible record after the cursor, even when it
 * belongs to a later batch. Keep only the first 64 of that total order. */
static inline int EspRes60Queue_offer(Res60BillboardCandidate* q,unsigned* n,
    Res60BillboardCandidate item,int hasCursor,Res60BillboardCandidate cursor) {
    if(hasCursor&&!EspRes60Queue_before(cursor,item))return 0;
    unsigned slot=*n;
    if(slot==ESP_RES60_QUEUE_CAPACITY){
        if(!EspRes60Queue_before(item,q[slot-1U]))return 1;
        --slot;
    }else ++*n;
    while(slot&&EspRes60Queue_before(item,q[slot-1U])){
        q[slot]=q[slot-1U];--slot;
    }
    q[slot]=item;
    return 1;
}
#endif
