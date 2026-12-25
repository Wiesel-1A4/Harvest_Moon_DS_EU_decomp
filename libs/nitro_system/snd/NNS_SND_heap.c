// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND heap. mwcc 1.2 emits functions in reverse source order.
#include "nitro/nitro.h"
#include "nitro/SND_command.h"
#include "nnsys/snd.h"

typedef struct NNSSndHeapBlock {
    NNSFndLink link;
    u32 size;
    NNSSndHeapDisposeCallback callback;
    u32 data1;
    u32 data2;
    u32 padding[2];
} NNSSndHeapBlock;  // followed by the 32-byte aligned buffer

typedef struct NNSSndHeapSection {
    NNSFndList blockList;
    NNSFndLink link;
} NNSSndHeapSection;

#define BLOCK_BUFFER(block) ((void *)((u8 *)(block) + sizeof(NNSSndHeapBlock)))

static BOOL InitHeap(NNSSndHeap *heap, NNSFndHeapHandle handle);
static BOOL NewSection(NNSSndHeap *heap);
static void InitHeapSection(NNSSndHeapSection *section);
static void EraseSync(void);

// 0x0213358c
NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size) {
    NNSSndHeap *heap;
    void *endAddress = (u8 *)startAddress + size;
    NNSFndHeapHandle frameHeap;

    startAddress = (void *)(((u32)startAddress + 3) & ~3);
    if (startAddress > endAddress) {
        return NNS_SND_HEAP_INVALID_HANDLE;
    }
    size = (u32)endAddress - (u32)startAddress;
    if (size < sizeof(NNSSndHeap)) {
        return NNS_SND_HEAP_INVALID_HANDLE;
    }
    size -= sizeof(NNSSndHeap);

    heap = startAddress;
    frameHeap = NNS_FndCreateFrmHeapEx((u8 *)startAddress + sizeof(NNSSndHeap), size, 0);
    if (frameHeap == NULL) {
        return NNS_SND_HEAP_INVALID_HANDLE;
    }
    if (!InitHeap(heap, frameHeap)) {
        NNS_FndDestroyFrmHeap(frameHeap);
        return NNS_SND_HEAP_INVALID_HANDLE;
    }
    return heap;
}

// 0x02133574
void NNS_SndHeapDestroy(NNSSndHeapHandle heap) {
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->handle);
}

// 0x021334b8
void NNS_SndHeapClear(NNSSndHeapHandle heap) {
    NNSSndHeapSection *section;
    NNSSndHeapBlock *block;
    BOOL doCallback = FALSE;

    while ((section = NNS_FndGetPrevListObject(&heap->sectionList, NULL)) != NULL) {
        block = NULL;
        while ((block = NNS_FndGetPrevListObject(&section->blockList, block)) != NULL) {
            if (block->callback != NULL) {
                block->callback(BLOCK_BUFFER(block), block->size, block->data1, block->data2);
                doCallback = TRUE;
            }
        }
        NNS_FndRemoveListObject(&heap->sectionList, section);
    }
    NNS_FndFreeToFrmHeap(heap->handle, NNS_FND_FRMHEAP_FREE_ALL);
    if (doCallback) {
        EraseSync();
    }
    NewSection(heap);
}

// 0x02133450
void *NNS_SndHeapAlloc(NNSSndHeapHandle heap, u32 size, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2) {
    NNSSndHeapSection *section;
    NNSSndHeapBlock *block;

    block = NNS_FndAllocFromFrmHeapEx(heap->handle, ((size + 31) & ~31) + sizeof(NNSSndHeapBlock), 32);
    if (block == NULL) {
        return NULL;
    }
    section = NNS_FndGetPrevListObject(&heap->sectionList, NULL);
    block->size = size;
    block->callback = callback;
    block->data1 = data1;
    block->data2 = data2;
    NNS_FndAppendListObject(&section->blockList, block);
    return BLOCK_BUFFER(block);
}

// 0x02133404
int NNS_SndHeapSaveState(NNSSndHeapHandle heap) {
    if (!NNS_FndRecordStateForFrmHeap(heap->handle, heap->sectionList.numObjects)) {
        return -1;
    }
    if (!NewSection(heap)) {
        NNS_FndFreeByStateToFrmHeap(heap->handle, 0);
        return -1;
    }
    return heap->sectionList.numObjects - 1;
}

// 0x02133320
void NNS_SndHeapLoadState(NNSSndHeapHandle heap, int level) {
    NNSSndHeapSection *section;
    NNSSndHeapBlock *block = NULL;
    BOOL doCallback = FALSE;

    if (level == 0) {
        NNS_SndHeapClear(heap);
        return;
    }
    while (level < heap->sectionList.numObjects) {
        section = NNS_FndGetPrevListObject(&heap->sectionList, NULL);
        while ((block = NNS_FndGetPrevListObject(&section->blockList, block)) != NULL) {
            if (block->callback != NULL) {
                block->callback(BLOCK_BUFFER(block), block->size, block->data1, block->data2);
                doCallback = TRUE;
            }
        }
        NNS_FndRemoveListObject(&heap->sectionList, section);
    }
    NNS_FndFreeByStateToFrmHeap(heap->handle, (u32)level);
    if (doCallback) {
        EraseSync();
    }
    NNS_FndRecordStateForFrmHeap(heap->handle, heap->sectionList.numObjects);
    NewSection(heap);
}

// 0x02133310
static void InitHeapSection(NNSSndHeapSection *section) {
    NNS_FndInitList(&section->blockList, 0);
}

// 0x021332d4
static BOOL InitHeap(NNSSndHeap *heap, NNSFndHeapHandle handle) {
    NNS_FndInitList(&heap->sectionList, 12);
    heap->handle = handle;
    if (!NewSection(heap)) {
        return FALSE;
    }
    return TRUE;
}

// 0x0213328c
static BOOL NewSection(NNSSndHeap *heap) {
    NNSSndHeapSection *section = NNS_FndAllocFromFrmHeapEx(heap->handle, sizeof(NNSSndHeapSection), 4);
    if (section == NULL) {
        return FALSE;
    }
    InitHeapSection(section);
    NNS_FndAppendListObject(&heap->sectionList, section);
    return TRUE;
}

// 0x0213326c
static void EraseSync(void) {
    u32 tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
