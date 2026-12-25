// mwcc: 1.2/sp3 -lang c99
// Based on pret/pokediamond's decompilation (NNS_FND_heapcommon.c)
// NitroSystem is built with mwcc 1.2, which emits functions in reverse source order.
#include "nnsys/fnd.h"

extern BOOL sRootListInitialized;
extern NNSFndList sRootList;

// 0x021314bc
static NNSiFndHeapHead *FindContainHeap(NNSFndList *pList, const void *memBlock) {
    NNSiFndHeapHead *pHeapHd = NULL;

    while ((pHeapHd = NNS_FndGetNextListObject(pList, pHeapHd)) != NULL) {
        if (pHeapHd->heapStart <= memBlock && memBlock < pHeapHd->heapEnd) {
            NNSiFndHeapHead *pChild = FindContainHeap(&pHeapHd->childList, memBlock);
            if (pChild == NULL) {
                pChild = pHeapHd;
            }
            return pChild;
        }
    }
    return NULL;
}

// 0x02131494
static NNSFndList *FindListContainHeap(NNSiFndHeapHead *pHeapHd) {
    NNSFndList *pList = &sRootList;
    NNSiFndHeapHead *pContainHeap = FindContainHeap(&sRootList, pHeapHd);
    if (pContainHeap != NULL) {
        pList = &pContainHeap->childList;
    }
    return pList;
}

// 0x02131408
void NNSi_FndInitHeapHead(NNSiFndHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag) {
    pHeapHd->signature = signature;
    pHeapHd->heapStart = heapStart;
    pHeapHd->heapEnd = heapEnd;
    pHeapHd->attribute = 0;
    NNSi_FndSetBitValue(pHeapHd->attribute, 0, 8, optFlag);

    NNS_FndInitList(&pHeapHd->childList, 4);

    if (!sRootListInitialized) {
        NNS_FndInitList(&sRootList, 4);
        sRootListInitialized = TRUE;
    }
    NNS_FndAppendListObject(FindListContainHeap(pHeapHd), pHeapHd);
}

// 0x021313f0
void NNSi_FndFinalizeHeap(NNSiFndHeapHead *pHeapHd) {
    NNS_FndRemoveListObject(FindListContainHeap(pHeapHd), pHeapHd);
}

/* .bss of the TU, in address order [DP2]. */
BOOL sRootListInitialized;
NNSFndList sRootList;
