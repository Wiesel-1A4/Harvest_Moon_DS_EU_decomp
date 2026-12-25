// ROM file system start-up: FS_Init and the FAT/FNT table cache.

#include "types.h"

extern "C" {

void *FileSys_TableCache;  /* the cached file table (FS_TryLoadTable) */
void *_Znam(u32 size);
void _ZdaPv(void *p);
void FS_Init(u32 dma);
u32 FS_TryLoadTable(void *mem, u32 size);

// 0x020bddd0
void FileSys_Init(int unused) {
    FS_Init(0xffffffff);
    u32 size = FS_TryLoadTable(NULL, 0);
    FileSys_TableCache = _Znam(size);
    FS_TryLoadTable(FileSys_TableCache, size);
}

// 0x020bde08
void FileSys_Exit(void) {
    _ZdaPv(FileSys_TableCache);
    FileSys_TableCache = NULL;
}

}  // extern "C"
