#!/usr/bin/env python3
"""P7h4a: execute shared diagnostic transport with independent IDF event oracle."""
from pathlib import Path
import subprocess
import tempfile
root=Path(__file__).resolve().parents[1]
src=(root/"src/cyd_test_pdm_transport.cpp").read_text()
start=src.index("namespace CydTestPdmTransport {")
leaf=src[start:src.rindex("#endif")]
stereo=(root/"src/cyd_test_pdm_suite.cpp").read_text()
worker=(root/"src/cyd_test_pdm_worker_suite.cpp").read_text()
# Preserve the two different partial-install/partial-route ownership paths.
assert stereo.index("CydTestPdmTransport::install(")<stereo.index("c.installed=true")<stereo.index('return fail("prime_events")')<stereo.index("dac_output_disable")<stereo.index("c.pinRouted=true")<stereo.index("CydTestPdmTransport::route()")
assert worker.index("dac_output_disable")<worker.index("CydTestPdmTransport::install(")<worker.index("installed=true")<worker.index("if(!prime||!drainEvents(q,false))")<worker.index("routed=true")<worker.index("CydTestPdmTransport::route()")
assert "drain(c.events,measured,32U,0U," in stereo
assert "drain(q,measured,40U,bytes," in worker
program=r"""
#include <cassert>
#include <cstdint>
#include <cstddef>
#include <cstring>
enum { I2S_NUM_0=0,I2S_MODE_MASTER=1,I2S_MODE_TX=2,I2S_MODE_PDM=4,
       I2S_BITS_PER_SAMPLE_16BIT=16,I2S_COMM_FORMAT_STAND_I2S=1,I2S_PIN_NO_CHANGE=-1,
       I2S_EVENT_DMA_ERROR=1,I2S_EVENT_TX_Q_OVF=2,I2S_EVENT_TX_DONE=3,pdTRUE=1 };
enum i2s_channel_fmt_t { I2S_CHANNEL_FMT_RIGHT_LEFT=0,I2S_CHANNEL_FMT_ONLY_LEFT=1 };
using i2s_mode_t=int;
using esp_err_t=int;
using QueueHandle_t=void*;
struct i2s_config_t {
    int mode; unsigned sample_rate; int bits_per_sample; i2s_channel_fmt_t channel_format;
    int communication_format,intr_alloc_flags,dma_buf_count,dma_buf_len;
    bool use_apll,tx_desc_auto_clear; int fixed_mclk,extra;
};
struct i2s_pin_config_t { int mck_io_num,bck_io_num,ws_io_num,data_in_num,data_out_num; };
struct i2s_event_t { int type; size_t size; };
static unsigned installCalls,pinCalls,queueCalls,pos,length;
static int installResult,pinResult,expectedDepth;
static i2s_config_t config;
static i2s_pin_config_t pins;
static i2s_event_t input[42];
static int i2s_driver_install(int port,const i2s_config_t* c,int depth,QueueHandle_t* q){
    assert(port==0&&depth==expectedDepth&&q);++installCalls;config=*c;
    if(!installResult)*q=&config;
    return installResult;
}
static int i2s_set_pin(int port,const i2s_pin_config_t* p){
    assert(port==0);++pinCalls;pins=*p;return pinResult;
}
static int xQueueReceive(QueueHandle_t q,i2s_event_t* e,unsigned timeout){
    assert(q==&config&&timeout==0);++queueCalls;
    if(pos==length)return 0;
    *e=input[pos++];return pdTRUE;
}
""" + leaf + r"""
struct Counts { uint32_t errors,overflow,events,bytes; };
static bool historical(bool mono,bool measured,Counts& c){
    i2s_event_t e{};
    if(mono){
        for(unsigned n=0;n<40U&&xQueueReceive(&config,&e,0)==pdTRUE;++n){
            if(e.type==I2S_EVENT_DMA_ERROR)++c.errors;
            if(!measured)continue;
            if(e.type==I2S_EVENT_TX_Q_OVF)++c.overflow;
            if(e.type==I2S_EVENT_TX_DONE){
                if(e.size!=960U)++c.errors;
                ++c.events;c.bytes+=(uint32_t)e.size;
            }
        }
    }else{
        unsigned count=0;
        while(count++<32U&&xQueueReceive(&config,&e,0)==pdTRUE){
            if(e.type==I2S_EVENT_DMA_ERROR)++c.errors;
            if(!measured)continue;
            if(e.type==I2S_EVENT_TX_Q_OVF)++c.overflow;
            if(e.type==I2S_EVENT_TX_DONE){++c.events;c.bytes+=(uint32_t)e.size;}
        }
    }
    return !c.errors&&!c.overflow;
}
int main(){
    using namespace CydTestPdmTransport;
    for(unsigned mode=0;mode<3;++mode)for(int err=0;err<2;++err){
        const bool mono=mode!=0;const unsigned count=mode==1?10:4,frames=mono?480:256;
        const auto channel=mono?I2S_CHANNEL_FMT_ONLY_LEFT:I2S_CHANNEL_FMT_RIGHT_LEFT;
        expectedDepth=mono?40:24;installResult=err;QueueHandle_t q=nullptr;
        installCalls=0;
        assert(install(channel,count,frames,expectedDepth,&q)==err);
        assert(installCalls==1&&q==(err?nullptr:&config));
        assert(config.mode==7&&config.sample_rate==22050&&config.bits_per_sample==16&&
               config.channel_format==channel&&config.communication_format==1&&
               config.intr_alloc_flags==0&&config.dma_buf_count==(int)count&&
               config.dma_buf_len==(int)frames&&!config.use_apll&&config.tx_desc_auto_clear&&
               !config.fixed_mclk&&!config.extra);
    }
    for(pinResult=0;pinResult<2;++pinResult){
        pinCalls=0;assert(route()==pinResult&&pinCalls==1);
        assert(pins.mck_io_num==-1&&pins.bck_io_num==-1&&pins.ws_io_num==-1&&
               pins.data_in_num==-1&&pins.data_out_num==26);
    }
    for(unsigned mono=0;mono<2;++mono)
    for(unsigned measured=0;measured<2;++measured)
    for(length=0;length<=42;++length)
    for(unsigned pattern=0;pattern<16;++pattern)
    for(unsigned initial=0;initial<4;++initial){
        for(unsigned j=0;j<length;++j){
            input[j].type=(int)((pattern+j*(pattern/4))%4);
            input[j].size=(pattern&1)?960:1024;
        }
        Counts a={initial&1,(initial>>1)&1,5,123},b=a;
        pos=queueCalls=0;const bool want=historical(mono,measured,a);
        const unsigned consumed=pos,calls=queueCalls;
        pos=queueCalls=0;
        assert(drain(&config,measured,mono?40:32,mono?960:0,b.errors,b.overflow,b.events,b.bytes)==want);
        assert(pos==consumed&&queueCalls==calls&&!memcmp(&a,&b,sizeof a));
    }
}
"""
with tempfile.TemporaryDirectory() as work:
    path=Path(work)/"pdm.cpp";exe=Path(work)/"pdm"
    for old,new in (("if(exactBytes&&e.size!=exactBytes)","if(e.size!=exactBytes)"),
                    ("n<limit&&","n<=limit&&"),("if(!measured)continue;","if(false)continue;"),
                    ("pins.data_out_num=26","pins.data_out_num=25"),("cfg.sample_rate=22050U","cfg.sample_rate=44100U")):
        assert old in leaf
        path.write_text(program.replace(leaf,leaf.replace(old,new,1),1))
        subprocess.run(["c++","-std=c++11","-Wall","-Wextra",str(path),"-o",str(exe)],check=True)
        assert subprocess.run([str(exe)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,cwd=work).returncode!=0,old
    path.write_text(program)
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P7h4a PDM transport: 11008 historical event outcomes, 6 install/2 route outcomes and 5 negative mutants PASS")
