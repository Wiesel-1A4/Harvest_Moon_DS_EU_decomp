// NitroSystem FND (list, heapcommon, frameheap).
// Based on pret/pokediamond's decompilation (NNS_FND_list.h, NNS_FND_heapcommon.h)
#ifndef NNSYS_FND_H
#define NNSYS_FND_H

#include "nitro/types.h"

typedef struct {
    void *prevObject;
    void *nextObject;
} NNSFndLink;

typedef struct {
    void *headObject;
    void *tailObject;
    u16 numObjects;
    u16 offset;
} NNSFndList;

void NNS_FndInitList(NNSFndList *list, u16 offset);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void NNS_FndPrependListObject(NNSFndList *list, void *object);
void NNS_FndInsertListObject(NNSFndList *list, void *where, void *object);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
void *NNS_FndGetPrevListObject(NNSFndList *list, void *object);

#define NNS_FndInitList_(list, type, member) NNS_FndInitList((list), (u16)&((type *)0)->member)

typedef struct NNSiFndHeapHead NNSiFndHeapHead;

struct NNSiFndHeapHead {
    u32 signature;
    NNSFndLink link;
    NNSFndList childList;
    void *heapStart;
    void *heapEnd;
    u32 attribute;  // [8: option flags]
};

typedef NNSiFndHeapHead *NNSFndHeapHandle;

#define NNS_FND_HEAP_INVALID_HANDLE NULL
#define NNS_FND_HEAP_DEFAULT_ALIGNMENT 4
#define NNS_FND_HEAP_OPT_0_CLEAR (1 << 0)

#define NNSi_FndGetBitValue(data, st, bits) (((data) >> (st)) & ((1 << (bits)) - 1))
#define NNSi_FndSetBitValue(data, st, bits, val)          \
    do {                                                  \
        u32 maskBits = (u32)((1 << (bits)) - 1);          \
        u32 newVal = (val) & maskBits;                    \
        (void)(maskBits <<= st);                          \
        (data) &= ~maskBits;                              \
        (data) |= newVal << (st);                         \
    } while (FALSE)

#define NNSi_FndRoundUp(value, alignment) (((value) + ((alignment) - 1)) & ~((alignment) - 1))
#define NNSi_FndRoundDown(value, alignment) ((value) & ~((alignment) - 1))
#define NNSi_FndRoundUpPtr(ptr, alignment) ((void *)NNSi_FndRoundUp(NNSiGetUIntPtr(ptr), (alignment)))
#define NNSi_FndRoundDownPtr(ptr, alignment) ((void *)NNSi_FndRoundDown(NNSiGetUIntPtr(ptr), (alignment)))

static inline u32 NNSiGetUIntPtr(const void *ptr) {
    return (u32)ptr;
}

static inline u32 GetOffsetFromPtr(const void *start, const void *end) {
    return NNSiGetUIntPtr(end) - NNSiGetUIntPtr(start);
}

static inline void *AddU32ToPtr(void *ptr, u32 val) {
    return (void *)(NNSiGetUIntPtr(ptr) + val);
}

static inline void *SubU32ToPtr(void *ptr, u32 val) {
    return (void *)(NNSiGetUIntPtr(ptr) - val);
}

void NNSi_FndInitHeapHead(NNSiFndHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void NNSi_FndFinalizeHeap(NNSiFndHeapHead *pHeapHd);

// frame heap
#define NNS_FND_FRMHEAP_FREE_HEAD (1 << 0)
#define NNS_FND_FRMHEAP_FREE_TAIL (1 << 1)
#define NNS_FND_FRMHEAP_FREE_ALL (NNS_FND_FRMHEAP_FREE_HEAD | NNS_FND_FRMHEAP_FREE_TAIL)

typedef struct NNSiFndFrmHeapState NNSiFndFrmHeapState;

struct NNSiFndFrmHeapState {
    u32 tagName;
    void *headAllocator;
    void *tailAllocator;
    NNSiFndFrmHeapState *pPrevState;
};

typedef struct {
    void *headAllocator;
    void *tailAllocator;
    NNSiFndFrmHeapState *pState;
} NNSiFndFrmHeapHead;

NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void NNS_FndDestroyFrmHeap(NNSFndHeapHandle heap);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode);
BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName);
BOOL NNS_FndFreeByStateToFrmHeap(NNSFndHeapHandle heap, u32 tagName);

#endif  // NNSYS_FND_H
