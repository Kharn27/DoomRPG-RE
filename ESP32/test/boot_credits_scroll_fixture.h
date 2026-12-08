#ifndef DOOMRPG_BOOT_CREDITS_SCROLL_FIXTURE_H
#define DOOMRPG_BOOT_CREDITS_SCROLL_FIXTURE_H
#include "esp_boot_credits_scroll.h"
#include "esp_boot_credits_jpeg.h"
#include "esp_jpeg_rgb565.h"
namespace CreditsFixture {
using namespace EspBootCredits;
inline void put(uint8_t* p,uint32_t v){for(unsigned n=0;n<4;++n)p[n]=uint8_t(v>>(8*n));}
inline bool ring(){
    // Distinct row sentinels in the exact production ring mapping. Test
    // every offset and wrap, plus big skipped frame jumps.
    unsigned slots[height]={};
    unsigned previous=0, bytes=0;
    auto verify=[&](unsigned y,bool initial){
        const unsigned first=initial?y:incomingStart(previous,y);
        for(unsigned row=first;row<y+height;){
            const Span s=span(row,y+height-row);
            if(!s.rows||s.block>=cacheBlocks||s.within+s.rows>cacheRows)return false;
            for(unsigned k=0;k<s.rows;++k)slots[s.block*cacheRows+s.within+k]=row+k+1;
            bytes+=s.rows*rowBytes;row+=s.rows;
        }
        for(unsigned row=y;row<y+height;){
            const Span s=span(row,y+height-row);
            for(unsigned k=0;k<s.rows;++k)
                if(slots[s.block*cacheRows+s.within+k]!=row+k+1)return false;
            row+=s.rows;
        }
        previous=y;return true;
    };
    if(!verify(0,true))return false;
    for(unsigned y=1;y<=sheet-height;++y)if(!verify(y,false))return false;
    if(bytes!=pixelBytes)return false;
    bytes=0;
    if(!verify(0,true)||!verify(17,false)||!verify(240,false)||
       !verify(479,false)||!verify(720,false))return false;
    return bytes==pixelBytes-rowBytes; // one skipped source row on jump 479 -> 720
}
inline bool lookahead(){
    // Same mapping used for 240..300 rows; prefetch after each hold,
    // monotonic presentation at every possible Y, no duplicate SD rows.
    for(unsigned n=cacheBlocks;n<=maxBlocks;++n){
        const unsigned capacity=n*cacheRows;
        unsigned slots[maxBlocks*cacheRows]={},end=0,reads=0;
        auto fill=[&](unsigned first,unsigned limit){
            while(first<limit){
                const Span s=span(first,limit-first,capacity);
                if(!s.rows||s.block>=n||s.within+s.rows>cacheRows)return false;
                for(unsigned k=0;k<s.rows;++k)slots[s.block*cacheRows+s.within+k]=first+k+1;
                first+=s.rows;reads+=s.rows;
            }
            end=limit;return true;
        };
        for(unsigned y=0;y<=sheet-height;++y){
            if(end<y+height&&!fill(readStart(end,y),y+height))return false;
            if(y%height==0 && !fill(end,reserveEnd(y,capacity)))return false;
            for(unsigned k=y;k<y+height;++k)
                if(slots[k%capacity]!=k+1)return false;
        }
        if(reads!=sheet||end!=sheet)return false;
    }
    uint32_t in[4]={0x1234abcdU,0xdeadbeefU,0xff00ff00U,0x0000ffffU},out[4]={};
    copyWords(out,in,4);
    for(unsigned i=0;i<4;++i)if(out[i]!=in[i])return false;
    return true;
}
inline bool jpeg(){
    uint8_t h[jpegHeaderBytes]={};
    memcpy(h,"DRJPG001",8);
    for(unsigned i=0;i<=jpegBands;++i)put(h+8+4*i,jpegHeaderBytes+i*100);
    JpegIndex index={};
    const unsigned size=jpegHeaderBytes+jpegBands*100;
    if(!index.parse(h,sizeof h,size)||index.offsets[jpegBands]!=size)return false;
    h[0]^=1;if(index.parse(h,sizeof h,size))return false;h[0]^=1;
    put(h+12,jpegHeaderBytes);
    if(index.parse(h,sizeof h,size))return false;
    put(h+12,jpegHeaderBytes+100);
    if(index.parse(h,sizeof h,size-1))return false;
    for(unsigned n=cacheBlocks;n<=maxBlocks;++n){
        const unsigned capacity=n*cacheRows;
        unsigned slots[maxBlocks*cacheRows]={},end=0;
        for(unsigned y=0;y<=sheet-height;++y){
            const unsigned next=jpegFillEnd(y,y+height,capacity);
            if(next<y+height||next>y+capacity||next>sheet)return false;
            if(end<next){
                for(unsigned row=readStart(end,y);row<next;++row)slots[row%capacity]=row+1;
                end=next;
            }
            if(y%height==0){
                const unsigned reserve=reserveEnd(y,capacity);
                for(unsigned row=end;row<reserve;++row)slots[row%capacity]=row+1;
                end=reserve;
            }
            for(unsigned k=y;k<y+height;++k)if(slots[k%capacity]!=k+1)return false;
        }
    }
    using EspJpegRgb565::rgb565;
    return rgb565(255,0,0)==0xf800&&rgb565(0,255,0)==0x07e0&&
        rgb565(0,0,255)==0x001f&&rgb565(255,255,255)==0xffff;
}
inline bool header(){
    if(!ring()||!lookahead()||!jpeg())return false;
    // Physical viewport range proof for every scroll offset and all four strips.
    if(stripRows*rowBytes!=38400U || height/stripRows!=4U)return false;
    for(unsigned y=0;y<=sheet-height;++y){
        unsigned end=y*rowBytes;
        for(unsigned strip=0;strip<height;strip+=stripRows){
            const unsigned start=(y+strip)*rowBytes;
            if(start!=end || start+stripRows*rowBytes>pixelBytes)return false;
            end=start+stripRows*rowBytes;
        }
        if(end!=(y+height)*rowBytes)return false;
    }
    uint8_t h[66]={};h[0]='B';h[1]='M';
    put(h+2,66+pixelBytes);put(h+10,66);put(h+14,40);put(h+18,width);
    put(h+22,uint32_t(-int32_t(sheet)));put(h+26,0x00100001);put(h+30,3);
    put(h+34,pixelBytes);put(h+54,0xf800);put(h+58,0x07e0);put(h+62,0x001f);
    uint32_t o=0;
    if(!parse(h,sizeof h,66+pixelBytes,o)||o!=66)return false;
    const unsigned offsets[]={2U,10U,14U,18U,22U,26U,30U,34U,54U,58U,62U};
    for(unsigned at:offsets){
        h[at]^=1;const bool rejected=!parse(h,sizeof h,66+pixelBytes,o);
        h[at]^=1;if(!rejected||o)return false;
    }
    return !parse(h,65,66+pixelBytes,o)&&!parse(h,66,65+pixelBytes,o)&&
           !parse(nullptr,66,66+pixelBytes,o);
}
inline bool clock(){
    Clock c;c.reset(0xfffffff0U);uint32_t now=0xfffffff0U;
    for(unsigned page=0;page<4;++page){
        if(c.target(now+2999)!=-1)return false;
        if(page==3){if(c.target(now+3000)!=-2)return false;break;}
        if(c.target(now+3000)!=-1)return false;
        unsigned previous=page*240;
        for(unsigned t=1;t<=2000;++t){
            int y=c.target(now+3000+t);
            if(y>=0){
                if(unsigned(y)<=previous||unsigned(y)>(page+1)*240)return false;
                previous=unsigned(y);
                const bool arrived=c.presented(previous,now+3000+t);
                if(arrived!=(t==2000))return false;
            }
        }
        if(c.page!=page+1||c.shown!=(page+1)*240||c.moving)return false;
        now+=5000;
    }
    Clock late;late.reset(0);
    return late.target(3000)==-1&&late.target(6000)==240&&late.presented(240,6500)&&
        late.target(9499)==-1&&late.target(9500)==-1&&late.moving;
}
}
#endif
