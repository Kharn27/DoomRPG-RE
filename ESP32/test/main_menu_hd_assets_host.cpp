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
    auto frame=load(dir+"/menu_frame_240.bmp"),button=load(dir+"/menu_generic_240.bmp");
    EspUacBmp32 f{},b{};
    assert(EspUacBmp32_open(&f,readAt,&frame,frame.size(),118,240));
    assert(EspUacBmp32_open(&b,readAt,&button,button.size(),110,40));
    unsigned y=0,buttonRows[4]={};
    const int tops[]={20,74,128,182};
    for(const auto& q:kMenuHdBands){
        assert(q.top==y);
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
                ++buttonRows[owner];
                assert(EspUacBmp32_blendRow(&b,readAt,&button,y-tops[owner],4,1,
                           expected,118,scratch,sizeof(scratch)));
            }
            assert(EspUacBmp32_blendRow(&f,readAt,&frame,y,0,1,
                       expected,118,scratch,sizeof(scratch)));
            assert(memcmp(out+row*118,expected,sizeof(expected))==0);
        }
        assert(guard[0]==0xbeef&&guard[EspMainMenuHd::Pixels+1]==0xcafe);
    }
    assert(y==240);for(auto n:buttonRows)assert(n==40);
    // Exhaustive physical dirty-label transitions, including no-op phases.
    for(int old=0;old<4;++old)for(int next=0;next<4;++next)
        for(int before=0;before<2;++before)for(int after=0;after<2;++after){
            unsigned mask=EspMainMenuHd::dirtyLabels(old,next,before,after);
            for(int i=0;i<4;++i){
                bool changed=(i==old&&before)!=(i==next&&after);
                assert(bool(mask&(1U<<i))==changed);
            }
        }
    assert(EspMainMenuHd::dirtyLabels(-1,0,true,true)==0);
    for(int i=0;i<4;++i){
        unsigned rows=0;
        for(const auto& q:kMenuHdBands)if(q.button==i){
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
    // Real V4 source alpha + decoded rail: the chamfered aperture is
    // strictly inside the opaque button and never covers the frame.
    // Preserve all pixels outside it; restore exact ROM in bright phase.
    unsigned aperturePixels=0,blackPixels=0,featherPixels=0;
    const int expectedInset[40]={
        55,55,55,55,55,55,55,27,13,9,
        8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,
        11,15,24,55,55,55,55,55,55
    };
    for(const auto& q:kMenuHdBands)if(q.button>=0){
        uint16_t guard[EspMainMenuHd::Pixels+2]={};
        guard[0]=0xbeef;guard[EspMainMenuHd::Pixels+1]=0xcafe;
        auto out=guard+1;
        assert(EspMainMenuHd::decode(q,kMenuHdRom,sizeof(kMenuHdRom),
               kMenuHdPalettes,kMenuHdPaletteCount,out,EspMainMenuHd::Pixels));
        uint16_t original[EspMainMenuHd::Pixels]={};
        memcpy(original,out,q.rows*118U*2U);
        for(unsigned row=0;row<q.rows;++row){
            const int py=q.top+row;
            const int localY=py-tops[q.button];
            assert(localY>=0&&localY<40);
            const int inset=expectedInset[localY];
            assert(EspMainMenuHd::apertureInset(localY)==inset);
            EspMainMenuHd::blackenButtonRow(out+row*118U,localY);
            for(int x=0;x<118;++x){
                const int bx=x-4;
                const uint16_t before=original[row*118U+x];
                const uint16_t after=out[row*118U+x];
                if(bx>=inset&&bx<110-inset){
                    ++aperturePixels;
                    assert(button[122U+4U*((39U-localY)*110U+bx)+3U]==255U);
                    assert(frame[122U+4U*((239U-py)*118U+x)+3U]==0U);
                    if(bx==inset||bx==109-inset||localY==7||localY==33){
                        const unsigned r=(before>>11U)/2U;
                        const unsigned g=((before>>5U)&63U)/2U;
                        const unsigned b=(before&31U)/2U;
                        assert(after==((r<<11U)|(g<<5U)|b));++featherPixels;
                    }else{assert(after==0U);++blackPixels;}
                }else assert(after==before);
            }
        }
        assert(guard[0]==0xbeef&&guard[EspMainMenuHd::Pixels+1]==0xcafe);
        assert(EspMainMenuHd::decode(q,kMenuHdRom,sizeof(kMenuHdRom),
               kMenuHdPalettes,kMenuHdPaletteCount,out,EspMainMenuHd::Pixels));
        assert(memcmp(out,original,q.rows*118U*2U)==0);
    }
    assert(aperturePixels==9744U&&blackPixels==9072U&&featherPixels==672U);
    // Exhaustive per-channel blend witness; 90% is a rounded native
    // RGB565 mix, not a brightness multiplier or a repeated alpha pass.
    for(unsigned a=0;a<64;++a)for(unsigned b=0;b<64;++b){
        const unsigned expected=(9U*b+a+5U)/10U;
        assert(EspMainMenuHd::blendText90((uint16_t)(a<<5U),(uint16_t)(b<<5U))==(expected<<5U));
        if(a<32&&b<32){
            assert(EspMainMenuHd::blendText90((uint16_t)((a<<11U)|a),(uint16_t)((b<<11U)|b))==
                   ((expected<<11U)|expected));
        }
    }
    assert(EspMainMenuHd::blendText90(0xffffU,0xffffU)==0xffffU);
    assert(EspMainMenuHd::blendText90(0U,0U)==0U);
    unsigned transitions=0;
    for(int old=0;old<4;++old)for(int next=0;next<4;++next)
        for(int before=0;before<2;++before)for(int after=0;after<2;++after)
            for(unsigned a=0;a<16;++a)for(unsigned bmask=0;bmask<16;++bmask){
                const unsigned dirty=EspMainMenuHd::dirtyButtons(old,next,before,after,a,bmask);
                for(int i=0;i<4;++i){
                    const bool ea=(a&(1U<<i))!=0,eb=(bmask&(1U<<i))!=0;
                    const bool ba=ea&&i==old&&before,bb=eb&&i==next&&after;
                    assert(bool(dirty&(1U<<i))==(ba!=bb||ea!=eb));
                }
                ++transitions;
            }
    assert(transitions==16384U);
    std::printf("MAIN-HD APERTURE HOST PASS: 9744 interior pixels, 9072 black, 672 feathered; frame alpha zero; exact ROM restore, 90% RGB565 ink, 16384 dirty transitions\n");
    std::printf("MAIN-MENU-HD HOST PASS: 28320 exact pixels, all 4 regions, CRC and bounds\n");
}
