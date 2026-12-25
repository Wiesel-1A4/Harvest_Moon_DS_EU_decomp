// mwcc: 1.2/sp3 -lang c99
// NitroSystem FND frame heap. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/fnd.h"
#include "nitro/MI_memory.h"

#define NNSI_FRMHEAP_SIGNATURE ('F' << 24 | 'R' << 16 | 'M' << 8 | 'H')
#define MIN_ALIGNMENT 4

static inline NNSiFndFrmHeapHead *GetFrmHeapHeadPtrFromHeapHead(NNSiFndHeapHead *pHHead) {
    return AddU32ToPtr(pHHead, sizeof(NNSiFndHeapHead));
}

static inline NNSiFndHeapHead *GetHeapHeadPtrFromFrmHeapHead(NNSiFndFrmHeapHead *pFrmHeapHd) {
    return SubU32ToPtr(pFrmHeapHd, sizeof(NNSiFndHeapHead));
}

static inline u16 GetOptForHeap(const NNSiFndHeapHead *pHeapHd) {
    return (u16)NNSi_FndGetBitValue(pHeapHd->attribute, 0, 8);
}

static inline void FillAllocMemory(NNSiFndHeapHead *pHeapHd, void *address, u32 size) {
    if (GetOptForHeap(pHeapHd) & NNS_FND_HEAP_OPT_0_CLEAR) {
        MI_CpuFill32(address, 0, size);
    }
}

// 0x021317b0
static NNSiFndHeapHead *InitFrameHeap(void *startAddress, void *endAddress, u16 optFlag) {
    NNSiFndHeapHead *pHeapHd = startAddress;
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(pHeapHd);

    NNSi_FndInitHeapHead(pHeapHd, NNSI_FRMHEAP_SIGNATURE, AddU32ToPtr(pFrmHeapHd, sizeof(NNSiFndFrmHeapHead)), endAddress, optFlag);
    pFrmHeapHd->headAllocator = pHeapHd->heapStart;
    pFrmHeapHd->tailAllocator = pHeapHd->heapEnd;
    pFrmHeapHd->pState = NULL;
    return pHeapHd;
}

// 0x0213174c
static void *AllocFromHead(NNSiFndFrmHeapHead *pFrmHeapHd, u32 size, int alignment) {
    void *newBlock = NNSi_FndRoundUpPtr(pFrmHeapHd->headAllocator, alignment);
    void *endAddress = AddU32ToPtr(newBlock, size);

    if (NNSiGetUIntPtr(endAddress) > NNSiGetUIntPtr(pFrmHeapHd->tailAllocator)) {
        return NULL;
    }
    FillAllocMemory(GetHeapHeadPtrFromFrmHeapHead(pFrmHeapHd), pFrmHeapHd->headAllocator,
                    GetOffsetFromPtr(pFrmHeapHd->headAllocator, endAddress));
    pFrmHeapHd->headAllocator = endAddress;
    return newBlock;
}

// 0x021316e0
static void *AllocFromTail(NNSiFndFrmHeapHead *pFrmHeapHd, u32 size, int alignment) {
    void *newBlock = NNSi_FndRoundDownPtr(SubU32ToPtr(pFrmHeapHd->tailAllocator, size), alignment);

    if (NNSiGetUIntPtr(newBlock) < NNSiGetUIntPtr(pFrmHeapHd->headAllocator)) {
        return NULL;
    }
    FillAllocMemory(GetHeapHeadPtrFromFrmHeapHead(pFrmHeapHd), newBlock,
                    GetOffsetFromPtr(newBlock, pFrmHeapHd->tailAllocator));
    pFrmHeapHd->tailAllocator = newBlock;
    return newBlock;
}

// 0x021316c8
static void FreeHead(NNSiFndHeapHead *pHeapHd) {
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(pHeapHd);

    pFrmHeapHd->headAllocator = pHeapHd->heapStart;
    pFrmHeapHd->pState = NULL;
}

// 0x02131698
static void FreeTail(NNSiFndHeapHead *pHeapHd) {
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(pHeapHd);
    NNSiFndFrmHeapState *pState;

    for (pState = pFrmHeapHd->pState; pState; pState = pState->pPrevState) {
        pState->tailAllocator = pHeapHd->heapEnd;
    }
    pFrmHeapHd->tailAllocator = pHeapHd->heapEnd;
}

// 0x02131654
NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag) {
    void *endAddress = NNSi_FndRoundDownPtr(AddU32ToPtr(startAddress, size), MIN_ALIGNMENT);
    startAddress = NNSi_FndRoundUpPtr(startAddress, MIN_ALIGNMENT);

    if (NNSiGetUIntPtr(startAddress) > NNSiGetUIntPtr(endAddress) ||
        GetOffsetFromPtr(startAddress, endAddress) < sizeof(NNSiFndHeapHead) + sizeof(NNSiFndFrmHeapHead)) {
        return NNS_FND_HEAP_INVALID_HANDLE;
    }
    return InitFrameHeap(startAddress, endAddress, optFlag);
}

// 0x02131648
void NNS_FndDestroyFrmHeap(NNSFndHeapHandle heap) {
    NNSi_FndFinalizeHeap(heap);
}

// 0x02131608
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment) {
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);

    if (size == 0) {
        size = 1;
    }
    size = NNSi_FndRoundUp(size, MIN_ALIGNMENT);
    if (alignment >= 0) {
        return AllocFromHead(pFrmHeapHd, size, alignment);
    } else {
        return AllocFromTail(pFrmHeapHd, size, -alignment);
    }
}

// 0x021315d0
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode) {
    if (mode & NNS_FND_FRMHEAP_FREE_HEAD) {
        FreeHead(heap);
    }
    if (mode & NNS_FND_FRMHEAP_FREE_TAIL) {
        FreeTail(heap);
    }
}

// 0x02131580
BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName) {
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);
    void *oldHeadAllocator = pFrmHeapHd->headAllocator;
    NNSiFndFrmHeapState *pState = AllocFromHead(pFrmHeapHd, sizeof(NNSiFndFrmHeapState), MIN_ALIGNMENT);

    if (!pState) {
        return FALSE;
    }
    pState->tagName = tagName;
    pState->headAllocator = oldHeadAllocator;
    pState->tailAllocator = pFrmHeapHd->tailAllocator;
    pState->pPrevState = pFrmHeapHd->pState;
    pFrmHeapHd->pState = pState;
    return TRUE;
}

// 0x02131524
BOOL NNS_FndFreeByStateToFrmHeap(NNSFndHeapHandle heap, u32 tagName) {
    NNSiFndFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);
    NNSiFndFrmHeapState *pState = pFrmHeapHd->pState;

    if (tagName != 0) {
        for (; pState; pState = pState->pPrevState) {
            if (pState->tagName == tagName) {
                break;
            }
        }
    }
    if (!pState) {
        return FALSE;
    }
    pFrmHeapHd->headAllocator = pState->headAllocator;
    pFrmHeapHd->tailAllocator = pState->tailAllocator;
    pFrmHeapHd->pState = pState->pPrevState;
    return TRUE;
}
