"""Compile the real V14 scratch lease in isolation, including OOM and nesting."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
source=(root/"src/esp_native_gameplay_save.cpp").read_text()
start=source.index("EspNotebookCheckpoint* notebookWorkspace=nullptr;")
end=source.index("\n};",start)+3
lease=source[start:end]
# The cold credits path must not pay for a save-only 514-byte resident buffer.
assert "EspNotebookCheckpoint notebookWorkspace" not in source
for signature in ("bool saveNow(void) {","bool loadNow(void) {","bool readableSaveExists(void) {"):
    assert "NotebookWorkspaceLease notebookLease;" in source[source.index(signature):source.index(signature)+180]
harness=r'''
#include <cassert>
#include <cstdlib>
#include "esp_notebook_checkpoint.h"
static unsigned allocations=0, releases=0;
static bool reject=false;
static void* fakeMalloc(size_t n) {
    assert(n==514);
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
        {NotebookWorkspaceLease inner; assert(inner && notebookWorkspace==owned && allocations==1);}
        assert(notebookWorkspace==owned && releases==0);
    }
    assert(!notebookWorkspace && releases==1);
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
