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
    assert(crc(button.data()+122,17600)==kMenuHdPlateCrc);
    unsigned covered=0,spanCount=0,transparent=0;
    for(int local=0;local<40;++local){
        const uint8_t* bgra=button.data()+122+(39-local)*440;
        bool sent[110]={};
        int cursor=0,first=0,count=0;
        while(EspMainMenuHd::nextPlateSpan(bgra,cursor,first,count)){
            assert(first>=0&&count>0&&first+count<=110);
            ++spanCount;
            for(int x=first;x<first+count;++x){
                assert(!sent[x]&&bgra[4*x+3]);sent[x]=true;++covered;
            }
        }
        for(int x=0;x<110;++x){
            assert(sent[x]==(bgra[4*x+3]!=0));
            if(!sent[x])++transparent;
        }
    }
    assert(covered==3767&&transparent==633&&spanCount==49);
    // A nonrectangular mask must also preserve arbitrary disconnected holes.
    uint8_t empty[440]={};
    int cursor=0,first=0,count=0;
    assert(!EspMainMenuHd::nextPlateSpan(empty,cursor,first,count));
    auto dimButton=button;
    for(size_t p=122;p<dimButton.size();p+=4)
        for(unsigned c=0;c<3;++c)dimButton[p+c]=(uint8_t)(dimButton[p+c]*2U/5U);
    unsigned y=0,buttonRows[4]={},overlayCount=0;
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
            assert(EspUacBmp32_blendRow(&f,readAt,&frame,y,0,1,
                       expected,118,scratch,sizeof(scratch)));
            assert(memcmp(out+row*118,expected,sizeof(expected))==0);
            const unsigned first=kMenuHdOverlayOffsets[y],last=kMenuHdOverlayOffsets[y+1];
            assert(first<=last && last<=sizeof(kMenuHdOverlay)/sizeof(kMenuHdOverlay[0]));
            overlayCount+=last-first;
            if(owner>=0){
                ++buttonRows[owner];
                const uint16_t mattes[]={0x1925U,0xa534U,0xf800U,0x87e0U};
                for(uint16_t matte:mattes)for(int dark=0;dark<2;++dark){
                    uint16_t actual[118];
                    memcpy(actual,out+row*118,sizeof(actual));
                    const unsigned local=y-tops[owner];
                    EspMainMenuHd::composePlateRow(actual,button.data()+122+(39-local)*440,
                        dark,kMenuHdOverlay+first,kMenuHdOverlay+last,matte);
                    for(int x=0;x<118;++x)expected[x]=(x>=4&&x<114)?matte:0x1925U;
                    assert(EspUacBmp32_blendRow(&b,readAt,dark?&dimButton:&button,local,4,1,
                        expected,118,scratch,sizeof(scratch)));
                    assert(EspUacBmp32_blendRow(&f,readAt,&frame,y,0,1,
                        expected,118,scratch,sizeof(scratch)));
                    assert(memcmp(actual,expected,sizeof(actual))==0);
                    const uint8_t* bgra=button.data()+122+(39-local)*440;
                    uint16_t bright[118];
                    memcpy(bright,out+row*118,sizeof(bright));
                    EspMainMenuHd::composePlateRow(bright,bgra,false,
                        kMenuHdOverlay+first,kMenuHdOverlay+last,matte);
                    for(unsigned x=0;x<110;++x)
                        if(!bgra[4*x+3]){
                            assert(actual[4+x]==bright[4+x]);
                            if(matte==0x1925U)assert(actual[4+x]==out[row*118+4+x]);
                        }
                }
            }else assert(first==last);
        }
        assert(guard[0]==0xbeef&&guard[EspMainMenuHd::Pixels+1]==0xcafe);
    }
    assert(y==240&&overlayCount==244);for(auto n:buttonRows)assert(n==40);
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
    for(int old=0;old<4;++old)for(int next=0;next<4;++next)
        for(int before=0;before<2;++before)for(int after=0;after<2;++after)
            for(unsigned a=0;a<16;++a)for(unsigned bmask=0;bmask<16;++bmask){
                const unsigned dirty=EspMainMenuHd::socketChanges(old,next,before,after,a,bmask);
                for(int i=0;i<4;++i){
                    const bool oldFocus=before&&old==i&&(a&(1U<<i));
                    const bool newFocus=after&&next==i&&(bmask&(1U<<i));
                    assert(bool(dirty&(1U<<i))==(oldFocus!=newFocus));
                }
            }
    std::puts("MAIN-HD SOCKET HOST PASS: 3 exact theme mattes, alpha-invariant pulse, 16384 focus transitions");
    for(unsigned a=0;a<64;++a)for(unsigned b=0;b<64;++b){
        const unsigned expected=(4U*b+a+2U)/5U;
        assert(EspMainMenuHd::blendText80((uint16_t)(a<<5U),(uint16_t)(b<<5U))==(expected<<5U));
        if(a<32&&b<32)
            assert(EspMainMenuHd::blendText80((uint16_t)((a<<11U)|a),(uint16_t)((b<<11U)|b))==
                   ((expected<<11U)|expected));
    }
    std::printf("MAIN-HD LAYER HOST PASS: exact bright/dim V4 composition, 244 frame pixels, 80 percent ink, 16384 dirty transitions\n");
    std::printf("MAIN-HD ALPHA HOST PASS: 3767 covered, 633 untouched, 49 spans, exact SD CRC\n");
    std::printf("MAIN-MENU-HD HOST PASS: 28320 exact pixels, all 4 regions, CRC and bounds\n");
}
