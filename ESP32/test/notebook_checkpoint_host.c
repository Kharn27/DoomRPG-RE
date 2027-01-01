#include <assert.h>
#include "esp_notebook_checkpoint.h"

int main(void) {
    EspNotebookCheckpoint snapshot;
    assert(sizeof(snapshot)==514);
    assert(EspNotebookCheckpoint_capture(&snapshot,"",0));
    assert(EspNotebookCheckpoint_valid(&snapshot));
    const char repeated[]="one||two||one||";
    assert(EspNotebookCheckpoint_capture(&snapshot,repeated,sizeof(repeated)-1));
    assert(EspNotebookCheckpoint_valid(&snapshot));
    assert(!memcmp(snapshot.text,repeated,sizeof(repeated)));
    snapshot.text[1]=0;
    assert(!EspNotebookCheckpoint_valid(&snapshot));
    assert(EspNotebookCheckpoint_capture(&snapshot,repeated,sizeof(repeated)-1));
    snapshot.text[sizeof(repeated)]='x';
    assert(!EspNotebookCheckpoint_valid(&snapshot));
    char full[512];
    memset(full,'x',sizeof(full));
    assert(!EspNotebookCheckpoint_capture(&snapshot,full,512));
    assert(EspNotebookCheckpoint_capture(&snapshot,full,511));
    assert(EspNotebookCheckpoint_valid(&snapshot));
    assert(snapshot.text[511]==0);
    snapshot.text[511]='x';
    assert(!EspNotebookCheckpoint_valid(&snapshot));
    snapshot.length=512;
    assert(!EspNotebookCheckpoint_valid(&snapshot));
    assert(!EspNotebookCheckpoint_capture(&snapshot,"a\0b",3));
    return 0;
}
