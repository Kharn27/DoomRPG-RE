#include "../src/esp_perf_dualcore_sample.h"
#include "../src/esp_perf_dualcore_lcd.h"
#include "../src/esp_perf_dualcore_worker_hash.h"
#include <assert.h>
#include <stdio.h>
int main() {
    int h[7]={};
    P7Known k{&h[0],&h[1],&h[2],&h[3],&h[4],&h[5]};
    for (unsigned i=0;i<7;++i) {
        const auto t=p7Classify(k,&h[i]);
        assert(static_cast<unsigned>(t)==i);
        assert(p7PhaseBucket(t)==(i==1?0U:i==0?1U:2U));
    }
    P7Known missing{&h[0],&h[1],nullptr,nullptr,nullptr,nullptr};
    assert(p7Classify(missing,nullptr)==P7Task::Other);
    assert(p7Classify(missing,&h[2])==P7Task::Other);
    assert(p7Delta(0,UINT32_MAX)==1U);
    assert(p7Delta(12,UINT32_MAX-4U)==17U);
    assert(p7Delta(100,70)==30U);
    assert(p7Delta(99,99)==0U);
    P7LcdSample a{};
    a.last=UINT32_MAX-4U;
    a.idle0=UINT32_MAX-1U;
    a.ipc0=10U;
    p7LcdMark(a,P7LcdStage::Setup,3U); // wrap: 8us
    p7LcdMark(a,P7LcdStage::Expand,13U);
    p7LcdMark(a,P7LcdStage::Push,113U);
    p7LcdMark(a,P7LcdStage::Expand,123U);
    p7LcdMark(a,P7LcdStage::Push,223U);
    p7LcdMark(a,P7LcdStage::Close,225U);
    P7LcdStats totals{};
    p7LcdAdd(totals,a,2U,11U);
    assert(totals.count==1U && totals.maxTotal==230U);
    assert(totals.sum[0]==8U && totals.sum[1]==20U &&
           totals.sum[2]==200U && totals.sum[3]==2U);
    assert(totals.idle0==4U && totals.ipc0==1U);
    P7LcdSample b{};
    p7LcdMark(b,P7LcdStage::Push,100U);
    p7LcdAdd(totals,b,0U,0U);
    assert(totals.count==2U && totals.maxTotal==230U && totals.sum[2]==300U);
    const char known[]="hello";
    assert(p7WorkerHash(known,5)==0x4f9f2cabU);
    uint8_t pixels[38401];
    for(size_t i=0;i<sizeof(pixels);++i) pixels[i]=(uint8_t)(i*37U+(i>>8));
    for(size_t n=0;n<33;++n)
        assert(p7WorkerHash(pixels+1,n)==p7WorkerReference(pixels+1,n));
    assert(p7WorkerHash(pixels+1,38400)==p7WorkerReference(pixels+1,38400));
    puts("P7a/P7b oracle + P7c exact byte hash HOST PASS");
}
