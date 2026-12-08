#include "esp_jpeg_rgb565.h"
#include <string.h>
#include <esp32/rom/tjpgd.h>
namespace EspJpegRgb565 {
namespace {
struct Context {
    Workspace* work;
    Read read;
    void* opaque;
    uint32_t size,pos,window,windowBytes;
    unsigned width,height,first,rows,pixels;
    uint16_t* dst;
    bool failed;
};
UINT input(JDEC* jd,BYTE* dest,UINT requested){
    auto& c=*static_cast<Context*>(jd->device);
    if(c.failed)return 0;
    const UINT available=c.size-c.pos;
    const UINT count=requested<available?requested:available;
    if(!dest){c.pos+=count;return count;}
    UINT done=0;
    while(done<count){
        if(c.pos<c.window||c.pos-c.window>=c.windowBytes){
            c.window=c.pos;
            const uint32_t remain=c.size-c.pos;
            c.windowBytes=remain<sizeof(c.work->input)?remain:sizeof(c.work->input);
            if(!c.read(c.opaque,c.window,c.work->input,c.windowBytes)){
                c.failed=true;return done;
            }
        }
        const unsigned offset=c.pos-c.window;
        unsigned n=c.windowBytes-offset;
        if(n>count-done)n=count-done;
        memcpy(dest+done,c.work->input+offset,n);
        c.pos+=n;done+=n;
    }
    return done;
}
UINT output(JDEC* jd,void* bitmap,JRECT* rect){
    auto& c=*static_cast<Context*>(jd->device);
    if(!bitmap||!rect||rect->left>rect->right||rect->top>rect->bottom||
       rect->right>=c.width||rect->bottom>=c.height)return 0;
    const unsigned w=rect->right-rect->left+1U;
    const unsigned h=rect->bottom-rect->top+1U;
    if(w*h>c.width*c.height-c.pixels)return 0;
    c.pixels+=w*h;
    const auto* src=static_cast<const uint8_t*>(bitmap);
    for(unsigned y=rect->top;y<=rect->bottom;++y){
        if(y<c.first||y-c.first>=c.rows)continue;
        auto* dst=c.dst+(y-c.first)*c.width+rect->left;
        const auto* p=src+(y-rect->top)*w*3U;
        for(unsigned x=0;x<w;++x,p+=3)dst[x]=rgb565(p[0],p[1],p[2]);
    }
    return 1;
}
}
static_assert(JD_FORMAT==0,"ESP32 ROM JPEG output must be RGB888");
int decode(Workspace& work,Read read,void* opaque,uint32_t bytes,
           unsigned width,unsigned height,unsigned first,unsigned rows,uint16_t* dst){
    if(!read||!dst||!bytes||!width||width>4096U||!height||height>4096U||
       !rows||first>=height||rows>height-first)return -1;
    Context c={&work,read,opaque,bytes,0,0,0,width,height,first,rows,0,dst,false};
    JDEC jd={};
    const JRESULT prepared=jd_prepare(&jd,input,work.pool,sizeof(work.pool),&c);
    if(prepared!=JDR_OK)return int(prepared);
    if(c.failed||jd.width!=width||jd.height!=height)return -2;
    const JRESULT result=jd_decomp(&jd,output,0);
    if(result!=JDR_OK)return int(result);
    return !c.failed&&c.pixels==width*height?0:-3;
}
}
