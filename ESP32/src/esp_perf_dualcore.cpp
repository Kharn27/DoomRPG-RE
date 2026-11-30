#include "esp_perf_dualcore.h"
#if DOOMRPG_PERF_DUALCORE
#include <Arduino.h>
#include <esp_attr.h>
#include <esp_freertos_hooks.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_task_wdt.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include <stdlib.h>
#include "esp_perf_dualcore_worker.h"
#include "esp_perf_dualcore_worker_hash.h"
#include <stdio.h>
#include <sdkconfig.h>

namespace {
static_assert(portNUM_PROCESSORS == 2, "classic dual-core only");
/* Single writer per core; aligned cumulative counters. Readers never reset
 * them. No RMW, spinlock, allocation, or queue in the callback. */
struct Counts { uint32_t task[p7TaskCount]; uint32_t phase[p7PhaseCount][3]; };
static DRAM_ATTR Counts counts[2] = {};
static DRAM_ATTR P7Known known[2] = {};
static DRAM_ATTR uint32_t ownerCore, activePhase;
static Counts previous[2] = {};
static uint64_t wall[p7PhaseCount] = {};
static uint64_t phaseStart, windowStart;
static unsigned registered;
static bool begun;
/* P7b samples only completed classic full transfers, not UAC/region/lamp. */
static uint32_t lcdOrdinal;
static P7LcdStats lcdStats[2]={};
static TaskHandle_t loopTask, idleTask[2], named[4];
#if DOOMRPG_PERF_DUALCORE_WORKER
constexpr size_t workerFrameBytes=38400U;
constexpr uint32_t workerStackBytes=2048U;
static TaskHandle_t workerTask;
static SemaphoreHandle_t workerDone;
static bool workerBusy, workerDisabled;
static uint32_t workerOrdinal;
struct WorkerJob {
    const void* pixels;
    uint32_t result, core;
    int64_t dispatch, start, finish;
    unsigned kind;
};
static WorkerJob job{};
struct WorkerStats {
    uint32_t jobs, checked, mismatch, beforeJoin, wrongCore;
    uint64_t dispatchUs, workUs, overlapUs, waitUs, verifyUs, wallUs;
    uint32_t maxWaitUs;
};
static WorkerStats workerStats[2]={};
/* Notification and dedicated semaphore synchronize publication in both
 * directions. Worker never accesses job after give, until next notification. */
static void workerMain(void*) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
        job.start=esp_timer_get_time();
        job.core=(uint32_t)xPortGetCoreID();
        job.result=p7WorkerHash(job.pixels,workerFrameBytes);
        job.finish=esp_timer_get_time();
        if (xSemaphoreGive(workerDone)!=pdTRUE) abort();
    }
}
static void workerInit() {
    const size_t before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if (ownerCore==1U && before>=32768U) {
        workerDone=xSemaphoreCreateBinary();
        if (workerDone && xTaskCreatePinnedToCore(workerMain,"p7hash",
                workerStackBytes,nullptr,1,&workerTask,0)!=pdPASS) workerTask=nullptr;
        if (!workerTask && workerDone) {
            vSemaphoreDelete(workerDone);
            workerDone=nullptr;
        }
    }
    const size_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    printf("[P7WORK] BEGIN ready=%u core=0 stackBudgetB=%u heapBefore=%u heapAfter=%u staticB=%u kind=preflight+lcd-shadow owner=loopTask worker=read-only-fnv\n",
           (unsigned)(workerTask!=nullptr),(unsigned)workerStackBytes,(unsigned)before,(unsigned)after,
           (unsigned)(sizeof(workerTask)+sizeof(workerDone)+sizeof(workerBusy)+sizeof(workerDisabled)+sizeof(workerOrdinal)+sizeof(job)+sizeof(workerStats)));
}
static void workerReport() {
    for(unsigned k=0;k<2;++k) {
        const auto& a=workerStats[k];
        if (!a.jobs) continue;
        printf("[P7WORK] WINDOW kind=%s jobs=%u checked=%u mismatch=%u wrongCore=%u beforeJoin=%u dispatchUs=%llu workUs=%llu overlapUs=%llu waitUs=%llu verifyUs=%llu wallUs=%llu maxWaitUs=%u stackFreeB=%u disabled=%u\n",
               k?"lcd-shadow":"preflight",(unsigned)a.jobs,(unsigned)a.checked,(unsigned)a.mismatch,
               (unsigned)a.wrongCore,(unsigned)a.beforeJoin,(unsigned long long)a.dispatchUs,
               (unsigned long long)a.workUs,(unsigned long long)a.overlapUs,(unsigned long long)a.waitUs,
               (unsigned long long)a.verifyUs,(unsigned long long)a.wallUs,(unsigned)a.maxWaitUs,
               (unsigned)uxTaskGetStackHighWaterMark(workerTask),(unsigned)workerDisabled);
        workerStats[k]=WorkerStats{};
    }
}
#endif
static const char* const phaseName[] = {"boot","intro","help","game","exit","sfxProbe","audio","house","delay","report"};
static_assert(sizeof(phaseName)/sizeof(phaseName[0]) == p7PhaseCount, "phase names");
static const char* const taskName[] = {"esp_timer","Tmr Svc","ipc0","ipc1"};
static inline __attribute__((always_inline)) void bump(uint32_t* p) {
    __atomic_store_n(p, __atomic_load_n(p, __ATOMIC_RELAXED)+1U, __ATOMIC_RELAXED);
}
static void IRAM_ATTR sample(unsigned core) {
    const auto task = p7Classify(known[core], xTaskGetCurrentTaskHandleForCPU(core));
    bump(&counts[core].task[static_cast<unsigned>(task)]);
    const unsigned p=__atomic_load_n(&activePhase,__ATOMIC_RELAXED);
    if (p<p7PhaseCount) bump(&counts[core].phase[p][p7PhaseBucket(task)]);
}
static void IRAM_ATTR tick0() { sample(0); }
static void IRAM_ATTR tick1() { sample(1); }
static uint32_t consume(uint32_t* p,uint32_t& last) {
    const uint32_t now=__atomic_load_n(p,__ATOMIC_RELAXED);
    const uint32_t diff=p7Delta(now,last);
    last=now;
    return diff;
}
static void taskInfo(const char* name, TaskHandle_t h) {
    if (!h) { printf("[P7TASK] name=%s present=0\n",name); return; }
    printf("[P7TASK] name=%s present=1 affinity=%d priority=%u stackFreeB=%u wdtStatus=%d\n",
           name,(int)xTaskGetAffinity(h),(unsigned)uxTaskPriorityGet(h),
           (unsigned)uxTaskGetStackHighWaterMark(h),(int)esp_task_wdt_status(h));
}
static void change(P7Phase next,uint64_t now) {
    const unsigned p=__atomic_load_n(&activePhase,__ATOMIC_RELAXED);
    wall[p]+=now-phaseStart;
    phaseStart=now;
    __atomic_store_n(&activePhase,static_cast<unsigned>(next),__ATOMIC_RELAXED);
}
}

void EspPerfDualcore_begin() {
    if (begun) return;
    loopTask=xTaskGetCurrentTaskHandle();
    ownerCore=(unsigned)xPortGetCoreID();
    for (unsigned i=0;i<4;++i) named[i]=xTaskGetHandle(taskName[i]);
    for (unsigned c=0;c<2;++c) {
        idleTask[c]=xTaskGetIdleTaskHandleForCPU(c);
        known[c]={idleTask[c],loopTask,named[0],named[1],named[2],named[3]};
    }
    activePhase=static_cast<unsigned>(P7Phase::Boot);
    phaseStart=windowStart=esp_timer_get_time();
    begun=true;
    /* IDF 4.4 FreeRTOS linker maps tasks to IRAM unless this flag is set.
     * Tick interrupts can run when flash cache is disabled. */
#if !defined(CONFIG_FREERTOS_PLACE_FUNCTIONS_INTO_FLASH) || !CONFIG_FREERTOS_PLACE_FUNCTIONS_INTO_FLASH
    if (esp_register_freertos_tick_hook_for_cpu(tick0,0)==ESP_OK) registered|=1U;
    if (esp_register_freertos_tick_hook_for_cpu(tick1,1)==ESP_OK) registered|=2U;
#endif
    printf("[P7CORE] BEGIN owner=%u tickHz=%u hooks=%u trace=%u runtimeStats=%u observerStaticB=%u taskCount=%u method=tick-sample-not-runtime\n",
           ownerCore,(unsigned)configTICK_RATE_HZ,registered,
           (unsigned)configUSE_TRACE_FACILITY,(unsigned)configGENERATE_RUN_TIME_STATS,
           (unsigned)(sizeof(counts)+sizeof(previous)+sizeof(known)+sizeof(wall)+sizeof(ownerCore)+sizeof(activePhase)+sizeof(phaseStart)+sizeof(windowStart)+sizeof(registered)+sizeof(begun)+sizeof(loopTask)+sizeof(idleTask)+sizeof(named)+sizeof(lcdOrdinal)+sizeof(lcdStats)),
           (unsigned)uxTaskGetNumberOfTasks());
    printf("[P7B] BEGIN lcd=1/16 sprite=existing-P2J-sample owners=unchanged worker=see-P7WORK\n");
#if DOOMRPG_PERF_DUALCORE_WORKER
    workerInit();
#endif
    taskInfo("loopTask",loopTask); taskInfo("IDLE0",idleTask[0]); taskInfo("IDLE1",idleTask[1]);
    for (unsigned i=0;i<4;++i) taskInfo(taskName[i],named[i]);
}
#if DOOMRPG_PERF_DUALCORE_WORKER
extern "C" int EspP7Worker_start(const void* pixels,size_t bytes,unsigned kind) {
    if (!workerTask || workerDisabled || xTaskGetCurrentTaskHandle()!=loopTask ||
        !pixels || bytes!=workerFrameBytes || kind>1U) return 0;
    /* A nested start would violate the lifetime guarantee. Never silently
     * switch to serial while a previous borrower can still read the pixels. */
    if (workerBusy) abort();
    workerBusy=true;
    job.pixels=pixels;
    job.kind=kind;
    job.dispatch=esp_timer_get_time();
    xTaskNotifyGive(workerTask);
    return 1;
}
extern "C" uint32_t EspP7Worker_join(void) {
    if (!workerBusy || xTaskGetCurrentTaskHandle()!=loopTask) abort();
    const int64_t join=esp_timer_get_time();
    if (xSemaphoreTake(workerDone,pdMS_TO_TICKS(1000))!=pdTRUE) {
        printf("[P7WORK] FATAL join-timeout framebuffer lease outstanding\n");
        abort();
    }
    const int64_t done=esp_timer_get_time();
    auto& a=workerStats[job.kind];
    ++a.jobs;
    a.dispatchUs+=(uint64_t)(job.start-job.dispatch);
    a.workUs+=(uint64_t)(job.finish-job.start);
    if (job.start<join) a.overlapUs+=(uint64_t)((job.finish<join?job.finish:join)-job.start);
    if (job.finish<=join) ++a.beforeJoin;
    const uint32_t wait=(uint32_t)(done-join);
    a.waitUs+=wait;
    if (wait>a.maxWaitUs) a.maxWaitUs=wait;
    uint32_t result=job.result;
    const bool wrong=job.core!=0U;
    if (wrong) { ++a.wrongCore; workerDisabled=true; }
    if (job.kind==1U || (++workerOrdinal & 15U)==1U || wrong) {
        ++a.checked;
        const int64_t v=esp_timer_get_time();
        const uint32_t ref=p7WorkerReference(job.pixels,workerFrameBytes);
        a.verifyUs+=(uint64_t)(esp_timer_get_time()-v);
        if (result!=ref) { ++a.mismatch; workerDisabled=true; }
        result=ref; /* sampled output always authoritative serial witness */
    }
    a.wallUs+=(uint64_t)(esp_timer_get_time()-job.dispatch);
    job.pixels=nullptr;
    workerBusy=false;
    return result;
}
#endif
void EspPerfDualcore_phase(P7Phase next) {
    if (begun) change(next,esp_timer_get_time());
}
bool EspPerfDualcore_lcdBegin(P7LcdSample& s) {
    if (!begun || (++lcdOrdinal & 15U)!=0U) return false;
    s=P7LcdSample{};
    s.group=__atomic_load_n(&activePhase,__ATOMIC_RELAXED)==static_cast<unsigned>(P7Phase::Game)?1U:0U;
    s.idle0=__atomic_load_n(&counts[0].task[static_cast<unsigned>(P7Task::Idle)],__ATOMIC_RELAXED);
    s.ipc0=__atomic_load_n(&counts[0].task[static_cast<unsigned>(P7Task::Ipc0)],__ATOMIC_RELAXED);
    return true;
}
void EspPerfDualcore_lcdEnd(const P7LcdSample& s) {
    if (!begun || s.group>1U) return;
    p7LcdAdd(lcdStats[s.group],s,
             __atomic_load_n(&counts[0].task[static_cast<unsigned>(P7Task::Idle)],__ATOMIC_RELAXED),
             __atomic_load_n(&counts[0].task[static_cast<unsigned>(P7Task::Ipc0)],__ATOMIC_RELAXED));
}
void EspPerfDualcore_report(bool gameplay) {
    if (!begun) return;
    const uint64_t now=esp_timer_get_time();
    if (now-windowStart<10000000ULL) return; /* 10s minimum, heartbeat only */
    const auto resume=static_cast<P7Phase>(__atomic_load_n(&activePhase,__ATOMIC_RELAXED));
    change(P7Phase::Report,now);
    const uint64_t window=now-windowStart;
    windowStart=now;
    uint32_t task[2][p7TaskCount], phase[2][p7PhaseCount][3];
    for (unsigned c=0;c<2;++c)
        for (unsigned t=0;t<p7TaskCount;++t)
            task[c][t]=consume(&counts[c].task[t],previous[c].task[t]);
    for (unsigned c=0;c<2;++c)
        for (unsigned p=0;p<p7PhaseCount;++p)
            for (unsigned b=0;b<3;++b)
                phase[c][p][b]=consume(&counts[c].phase[p][b],previous[c].phase[p][b]);
    printf("[P7CORE] WINDOW us=%llu game=%u owner=%u hooks=%u tasks=%u heap8=%u min8=%u largest8=%u loopStackB=%u idle0StackB=%u idle1StackB=%u\n",
           (unsigned long long)window,(unsigned)gameplay,ownerCore,registered,
           (unsigned)uxTaskGetNumberOfTasks(),(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
           (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT),(unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
           (unsigned)uxTaskGetStackHighWaterMark(loopTask),(unsigned)uxTaskGetStackHighWaterMark(idleTask[0]),(unsigned)uxTaskGetStackHighWaterMark(idleTask[1]));
    for (unsigned c=0;c<2;++c) {
        uint32_t total=0;
        for (unsigned t=0;t<p7TaskCount;++t) total+=task[c][t];
        printf("[P7CORE] cpu=%u ticks=%u idle=%u loop=%u espTimer=%u timerSvc=%u ipc0=%u ipc1=%u other=%u\n",c,(unsigned)total,(unsigned)task[c][0],(unsigned)task[c][1],(unsigned)task[c][2],(unsigned)task[c][3],(unsigned)task[c][4],(unsigned)task[c][5],(unsigned)task[c][6]);
    }
    /* Wall includes nested rendering/I/O/preemption. Tick buckets observe
     * scheduled tasks, not actual instruction execution or ISR time. */
    printf("[P7PHASE] format=wallUs,L0,I0,O0,L1,I1,O1");
    for (unsigned p=0;p<p7PhaseCount;++p) {
        if (wall[p]||phase[0][p][0]||phase[0][p][1]||phase[0][p][2]||
                    phase[1][p][0]||phase[1][p][1]||phase[1][p][2])
            printf(" %s=%llu,%u,%u,%u,%u,%u,%u",phaseName[p],
                   (unsigned long long)wall[p],(unsigned)phase[0][p][0],(unsigned)phase[0][p][1],
                   (unsigned)phase[0][p][2],(unsigned)phase[1][p][0],(unsigned)phase[1][p][1],(unsigned)phase[1][p][2]);
        wall[p]=0;
    }
    printf("\n");
    for (unsigned g=0;g<2;++g) {
        const auto& a=lcdStats[g];
        if (!a.count) continue;
        const uint64_t total=a.sum[0]+a.sum[1]+a.sum[2]+a.sum[3];
        printf("[P7LCD] group=%s samples=%u totalUs=%llu setupUs=%llu expandUs=%llu pushUs=%llu closeUs=%llu maxTotalUs=%u idle0Ticks=%llu ipc0Ticks=%llu sample=1/16 kind=elapsed\n",
               g?"game-phase":"other-phase",(unsigned)a.count,(unsigned long long)total,
               (unsigned long long)a.sum[0],(unsigned long long)a.sum[1],
               (unsigned long long)a.sum[2],(unsigned long long)a.sum[3],
               (unsigned)a.maxTotal,(unsigned long long)a.idle0,(unsigned long long)a.ipc0);
        lcdStats[g]=P7LcdStats{};
    }
#if DOOMRPG_PERF_DUALCORE_WORKER
    workerReport();
#endif
    change(resume,esp_timer_get_time()); /* next window accounts for report */
}
#endif
