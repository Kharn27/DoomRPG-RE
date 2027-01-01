"""Compile the real V15 scratch lease in isolation, including OOM and nesting."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
source=(root/"src/esp_native_gameplay_save.cpp").read_text()
start=source.index("struct SaveExtraWorkspace {")
end=source.index("\n}",source.index("EspRecoveryCheckpoint* recoveryWorkspace()"))+2
lease=source[start:end]
# The cold credits path must not pay for a save-only 576-byte resident buffer.
assert "EspNotebookCheckpoint notebookWorkspace" not in source
for signature in ("bool saveNow(void) {","bool loadNow(void) {","bool readableSaveExists(void) {"):
    assert "NotebookWorkspaceLease notebookLease;" in source[source.index(signature):source.index(signature)+180]
harness=r'''
#include <cassert>
#include <cstdlib>
#include "esp_notebook_checkpoint.h"
#include "esp_recovery_checkpoint.h"
static unsigned allocations=0, releases=0;
static bool reject=false;
static void* fakeMalloc(size_t n) {
    assert(n==576);
    if(reject)return nullptr;
    ++allocations;
    return std::malloc(n);
}
static void fakeFree(void* p) {assert(p);++releases;std::free(p);}
#define malloc fakeMalloc
#define free fakeFree
'''+lease+r'''
#undef malloc
#undef free
int main() {
    assert(!notebookWorkspace && allocations==0);
    reject=true;
    {NotebookWorkspaceLease failed; assert(!failed);}
    assert(!notebookWorkspace && releases==0);
    reject=false;
    {
        NotebookWorkspaceLease outer;
        assert(outer && allocations==1);
        auto* owned=notebookWorkspace;
        auto* recovery=recoveryWorkspace();
        assert(recovery && sizeof(*recovery)==60U);
        assert((uintptr_t)recovery % alignof(EspRecoveryCheckpoint)==0);
        const auto offset=(uintptr_t)recovery-(uintptr_t)owned;
        assert(offset==516U);
        recovery->deaths=17U;
        {NotebookWorkspaceLease inner; assert(inner && notebookWorkspace==owned && allocations==1);}
        assert(notebookWorkspace==owned && releases==0 && recoveryWorkspace()->deaths==17U);
    }
    assert(!notebookWorkspace && !recoveryWorkspace() && releases==1);
    {NotebookWorkspaceLease again; assert(again && allocations==2);}
    assert(!notebookWorkspace && releases==2);
}
'''
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"lease.cpp"; p.write_text(harness)
    exe=Path(d)/"lease"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-I",str(root/"include"),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    symbols=subprocess.check_output(["nm","-S",str(exe)],text=True)
    symbol=next(line for line in symbols.splitlines() if line.endswith(" notebookWorkspace"))
    assert int(symbol.split()[1],16) in (4,8),symbol
print("NOTEBOOK scratch: cold BSS pointer only, nested lease, OOM, repeated release PASS")
