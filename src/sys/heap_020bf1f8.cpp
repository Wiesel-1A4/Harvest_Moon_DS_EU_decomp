// Game heap and the global operator new/delete (.bss 0x021C0EE8).

#include "types.h"

#define OS_ARENA_MAIN 0

extern "C" {

void *Mem_GameHeap;  /* the game heap (Heap_Init) */
int Heap_Init(void *mem, u32 size);
void *Heap_Alloc(void *mem, u32 size);
int Heap_Free(void *mem, void *ptr);
void *OS_GetArenaHi(int id);
void *OS_GetArenaLo(int id);

// 0x020bf1f8
void Mem_InitHeap(void) {
    Mem_GameHeap = OS_GetArenaLo(OS_ARENA_MAIN);
    u32 hi = (u32)OS_GetArenaHi(OS_ARENA_MAIN);
    Heap_Init(Mem_GameHeap, hi - (u32)Mem_GameHeap);
}

// 0x020bf230
void Mem_Exit(void) {
}

// 0x020bf234
void *Mem_Alloc(u32 size) {
    return Heap_Alloc(Mem_GameHeap, size);
}

// 0x020bf250
void Mem_Free(void *p) {
    if (p != NULL) {
        Heap_Free(Mem_GameHeap, p);
    }
}

}  // extern "C"

// 0x020bf270
void *operator new(unsigned long size) {
    return Mem_Alloc(size);
}

// 0x020bf27c
void *operator new[](unsigned long size) {
    return operator new(size);
}

// 0x020bf288
void operator delete(void *p) {
    Mem_Free(p);
}

// 0x020bf294
void operator delete[](void *p) {
    operator delete(p);
}
