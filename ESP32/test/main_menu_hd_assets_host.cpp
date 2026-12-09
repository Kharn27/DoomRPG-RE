#include "esp_main_menu_hd.generated.h"
#include "esp_uac_bmp32.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using Bytes=std::vector<uint8_t>;
static Bytes load(const std::string& path){
    std::ifstream f(path,std::ios::binary);
    assert(f);
    return Bytes(std::istreambuf_iterator<char>(f),std::istreambuf_iterator<char>());
}
static int readAt(void* ctx,uint32_t offset,void* out,size_t n){
    const auto& b=*static_cast<const Bytes*>(ctx);
    if(offset>b.size()||n>b.size()-offset)return 0;
    memcpy(out,b.data()+offset,n);
    return 1;
}
static uint32_t crc(const void* ptr,size_t n){
    auto p=static_cast<const uint8_t*>(ptr);
    uint32_t c=~0U;
    while(n--){
        c^=*p++;
        for(int k=0;k<8;++k)c=(c>>1)^((c&1U)?0xedb88320U:0U);
    }
    return ~c;
}
int main(int argc,char** argv){
    assert(argc==2);
    const std::string dir=argv[1];
    auto frame=load(dir+"/menu_frame_240.bmp");
    EspUacBmp32 f{},b[8]{};
    Bytes buttons[8];
    const char* names[]={"start","load","options","help"};
    assert(EspUacBmp32_open(&f,readAt,&frame,frame.size(),118,240));
    for(int i=0;i<8;++i){
        buttons[i]=load(dir+"/menu_"+names[i/2]+(i%2?"_active_240.bmp":"_inactive_240.bmp"));
        assert(EspUacBmp32_open(&b[i],readAt,&buttons[i],buttons[i].size(),110,40));
    }
    unsigned buttonRows[8]={},chassisRows=0;
    const int tops[]={20,74,128,182};
    for(const auto& q:kMenuHdBands){
        unsigned y=q.top;
        uint16_t guard[EspMainMenuHd::Pixels+2]={};
        guard[0]=0xbeef;guard[EspMainMenuHd::Pixels+1]=0xcafe;
        auto out=guard+1;
        const size_t n=q.rows*118U;
        assert(EspMainMenuHd::decode(q,kMenuHdRom,sizeof(kMenuHdRom),
               kMenuHdPalettes,kMenuHdPaletteCount,out,EspMainMenuHd::Pixels));
        assert(crc(out,n*2U)==q.crc);
        assert(!EspMainMenuHd::decode(q,kMenuHdRom,sizeof(kMenuHdRom),
               kMenuHdPalettes,kMenuHdPaletteCount,out,n-1));
        auto invalid=q;invalid.offset=sizeof(kMenuHdRom);
        assert(!EspMainMenuHd::decode(invalid,kMenuHdRom,sizeof(kMenuHdRom),
               kMenuHdPalettes,kMenuHdPaletteCount,out,EspMainMenuHd::Pixels));
        for(unsigned row=0;row<q.rows;++row,++y){
            int owner=-1;
            for(int i=0;i<4;++i)
                if(int(y)>=tops[i]&&int(y)<tops[i]+40)owner=i;
            assert(owner==q.button);
            uint16_t expected[118];for(auto& p:expected)p=0x1925;
            uint8_t scratch[118*4];
            if(owner>=0){
                const int i=owner*2+q.active;
                ++buttonRows[i];
                assert(EspUacBmp32_blendRow(&b[i],readAt,&buttons[i],y-tops[owner],4,1,
                           expected,118,scratch,sizeof(scratch)));
            }else{assert(!q.active);++chassisRows;}
            assert(EspUacBmp32_blendRow(&f,readAt,&frame,y,0,1,
                       expected,118,scratch,sizeof(scratch)));
            assert(memcmp(out+row*118,expected,sizeof(expected))==0);
        }
        assert(guard[0]==0xbeef&&guard[EspMainMenuHd::Pixels+1]==0xcafe);
    }
    assert(chassisRows==80);for(auto n:buttonRows)assert(n==40);
    // Exhaustive physical dirty-label transitions, including no-op phases.
    for(int old=0;old<4;++old)for(int next=0;next<4;++next)
        for(int before=0;before<2;++before)for(int after=0;after<2;++after){
            unsigned mask=EspMainMenuHd::dirtyButtons(old,next,before,after);
            for(int i=0;i<4;++i){
                bool changed=(i==old&&!before)!=(i==next&&!after);
                assert(bool(mask&(1U<<i))==changed);
            }
        }
    assert(EspMainMenuHd::dirtyLabels(-1,0,true,true)==0);
    for(int i=0;i<4;++i){
        unsigned rows=0;
        for(const auto& q:kMenuHdBands)if(q.button==i&&!q.active){
            int first=EspMainMenuHd::textFirst(tops[i],q.top);
            int end=EspMainMenuHd::textEnd(tops[i],q.top,q.rows);
            if(first>=end)continue;
            for(int row=first;row<end;++row){
                assert(q.top+row>=tops[i]+EspMainMenuHd::TextY);
                assert(q.top+row<tops[i]+EspMainMenuHd::TextY+EspMainMenuHd::TextHeight);
                ++rows;
            }
        }
        assert(rows==27U);
    }
    std::printf("MAIN-MENU-HD HOST PASS: 47200 exact pixels, all 4 regions, CRC and bounds\n");
}
