#include "../src/esp_perf_dualcore_sample.h"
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
    puts("P7a classification / missing handle / wrap HOST PASS");
}
