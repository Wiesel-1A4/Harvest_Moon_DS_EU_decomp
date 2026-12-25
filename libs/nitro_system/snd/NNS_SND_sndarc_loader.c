// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND sound archive loader. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"
#include "nitro/OS_system.h"
#include "nitro/OS_cache.h"
#include "nitro/MI_memory.h"
#include "nitro/SND_bank.h"
#include "nitro/SND_interface.h"

#define LOAD_SEQARC (1 << 3)
#define LOAD_ALL 0xff

#define GROUP_SEQ 0
#define GROUP_BANK 1
#define GROUP_WAVEARC 2
#define GROUP_SEQARC 3

extern struct SNDWaveArc data_022be174;  // wave archive header buffer

static const NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
static const void *LoadSeqArc(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
static struct SNDBankData *LoadBank(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
static struct SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
static struct SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
static BOOL LoadSingleWaves(struct SNDWaveArc *waveArc, const struct SNDBankData *bank, int index, u32 fileId,
                            NNSSndHeapHandle heap);
static BOOL LoadSingleWave(struct SNDWaveArc *waveArc, int index, u32 fileId, NNSSndHeapHandle heap);
static void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
static void SeqDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void BankDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void WaveArcDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void WaveArcTableDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void SingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);

// 0x0213410c
BOOL NNS_SndArcLoadGroup(int groupNo, NNSSndHeapHandle heap) {
    return NNSi_SndArcLoadGroup(groupNo, heap) == 0;
}

// Named NNS_SndArcLoadWaveArc in symbols.txt, but it loads a sequence (= NNS_SndArcLoadSeq).
// 0x021340d8
BOOL NNS_SndArcLoadWaveArc(int seqNo, NNSSndHeapHandle heap) {
    return NNSi_SndArcLoadSeq(seqNo, LOAD_ALL, heap, TRUE, NULL) == 0;
}

// 0x02133fb0
int NNSi_SndArcLoadGroup(int groupNo, NNSSndHeapHandle heap) {
    const NNSSndArcGroupInfo *info;
    u32 i;
    int result;

    info = NNS_SndArcGetGroupInfo(groupNo);
    if (info == NULL) {
        return 1;
    }
    for (i = 0; i < info->count; i++) {
        const NNSSndArcGroupItem *item = &info->item[i];
        switch (item->type) {
        case GROUP_SEQ:
            result = NNSi_SndArcLoadSeq((int)item->index, item->loadFlag, heap, TRUE, NULL);
            if (result != 0) {
                return result;
            }
            break;
        case GROUP_SEQARC:
            result = NNSi_SndArcLoadSeqArc((int)item->index, item->loadFlag, heap, TRUE, NULL);
            if (result != 0) {
                return result;
            }
            break;
        case GROUP_BANK:
            result = NNSi_SndArcLoadBank((int)item->index, item->loadFlag, heap, TRUE, NULL);
            if (result != 0) {
                return result;
            }
            break;
        case GROUP_WAVEARC:
            result = NNSi_SndArcLoadWaveArc((int)item->index, item->loadFlag, heap, TRUE, NULL);
            if (result != 0) {
                return result;
            }
            break;
        }
    }
    return 0;
}

// 0x02133f14
int NNSi_SndArcLoadSeq(int seqNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr, const NNSSndSeqData **pData) {
    const NNSSndArcSeqInfo *info;
    const NNSSndSeqData *seq;
    int result;

    info = NNS_SndArcGetSeqInfo(seqNo);
    if (info == NULL) {
        return 2;
    }
    result = NNSi_SndArcLoadBank(info->bankNo, loadFlag, heap, bSetAddr, NULL);
    if (result != 0) {
        return result;
    }
    if (loadFlag & NNS_SND_ARC_LOAD_SEQ) {
        seq = LoadSeq(info->fileId, heap, bSetAddr);
        if (seq == NULL) {
            return 6;
        }
    } else {
        seq = NNS_SndArcGetFileAddress(info->fileId);
    }
    if (pData != NULL) {
        *pData = seq;
    }
    return 0;
}

// 0x02133eb0
int NNSi_SndArcLoadSeqArc(int seqArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr, const void **pData) {
    const NNSSndArcSeqArcInfo *info;
    const void *seqArc;

    info = NNS_SndArcGetSeqArcInfo(seqArcNo);
    if (info == NULL) {
        return 3;
    }
    if (loadFlag & LOAD_SEQARC) {
        seqArc = LoadSeqArc(info->fileId, heap, bSetAddr);
        if (seqArc == NULL) {
            return 7;
        }
    } else {
        seqArc = NNS_SndArcGetFileAddress(info->fileId);
    }
    if (pData != NULL) {
        *pData = seqArc;
    }
    return 0;
}

// 0x02133d68
int NNSi_SndArcLoadBank(int bankNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                        const struct SNDBankData **pData) {
    const NNSSndArcBankInfo *info;
    struct SNDBankData *bank;
    struct SNDWaveArc *waveArc;
    int i;

    info = NNS_SndArcGetBankInfo(bankNo);
    if (info == NULL) {
        return 4;
    }
    if (loadFlag & NNS_SND_ARC_LOAD_BANK) {
        bank = LoadBank(info->fileId, heap, bSetAddr);
        if (bank == NULL) {
            return 8;
        }
    } else {
        bank = (struct SNDBankData *)NNS_SndArcGetFileAddress(info->fileId);
    }

    for (i = 0; i < 4; i++) {
        const NNSSndArcWaveArcInfo *waveArcInfo;
        int result;

        if (info->waveArcNo[i] == 0xffff) {
            continue;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(info->waveArcNo[i]);
        if (waveArcInfo == NULL) {
            return 5;
        }
        result = NNSi_SndArcLoadWaveArc(info->waveArcNo[i], loadFlag, heap, bSetAddr, &waveArc);
        if (result != 0) {
            return result;
        }
        if ((waveArcInfo->flags & NNS_SND_ARC_WAVEARC_SINGLE_LOAD) && (loadFlag & NNS_SND_ARC_LOAD_WAVE)) {
            if (!LoadSingleWaves(waveArc, bank, i, waveArcInfo->fileId, heap)) {
                return 9;
            }
        }
        if (bank != NULL && waveArc != NULL) {
            SND_AssignWaveArc(bank, i, waveArc);
        }
    }
    if (pData != NULL) {
        *pData = bank;
    }
    return 0;
}

// 0x02133ccc
int NNSi_SndArcLoadWaveArc(int waveArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                           struct SNDWaveArc **pData) {
    const NNSSndArcWaveArcInfo *info;
    struct SNDWaveArc *waveArc;

    info = NNS_SndArcGetWaveArcInfo(waveArcNo);
    if (info == NULL) {
        return 5;
    }
    if (loadFlag & NNS_SND_ARC_LOAD_WAVE) {
        if (info->flags & NNS_SND_ARC_WAVEARC_SINGLE_LOAD) {
            waveArc = LoadWaveArcTable(info->fileId, heap, bSetAddr);
        } else {
            waveArc = LoadWaveArc(info->fileId, heap, bSetAddr);
        }
        if (waveArc == NULL) {
            return 9;
        }
    } else {
        waveArc = (struct SNDWaveArc *)NNS_SndArcGetFileAddress(info->fileId);
    }
    if (pData != NULL) {
        *pData = waveArc;
    }
    return 0;
}

// 0x02133c2c
void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2,
                          NNSSndHeapHandle heap) {
    u32 fileSize;
    void *buffer;

    fileSize = NNS_SndArcGetFileSize(fileId);
    if (fileSize == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }
    buffer = NNS_SndHeapAlloc(heap, fileSize + 32, callback, data1, data2);
    if (buffer == NULL) {
        return NULL;
    }
    if (fileSize != NNS_SndArcReadFile(fileId, buffer, (s32)fileSize, 0)) {
        return NULL;
    }
    DC_StoreRange(buffer, fileSize);
    return buffer;
}

// 0x02133bb4
static const NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr) {
    const NNSSndSeqData *data = NNS_SndArcGetFileAddress(fileId);
    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId,
                                   heap);
        if (bSetAddr && data != NULL) {
            NNS_SndArcSetFileAddress(fileId, data);
        }
    }
    return data;
}

// 0x02133b3c
static const void *LoadSeqArc(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr) {
    const void *data = NNS_SndArcGetFileAddress(fileId);
    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId,
                                   heap);
        if (bSetAddr && data != NULL) {
            NNS_SndArcSetFileAddress(fileId, data);
        }
    }
    return data;
}

// 0x02133ac4
static struct SNDBankData *LoadBank(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr) {
    struct SNDBankData *data = (struct SNDBankData *)NNS_SndArcGetFileAddress(fileId);
    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, BankDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId,
                                   heap);
        if (bSetAddr && data != NULL) {
            NNS_SndArcSetFileAddress(fileId, data);
        }
    }
    return data;
}

// 0x02133a4c
static struct SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr) {
    struct SNDWaveArc *data = (struct SNDWaveArc *)NNS_SndArcGetFileAddress(fileId);
    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, WaveArcDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL),
                                   fileId, heap);
        if (bSetAddr && data != NULL) {
            NNS_SndArcSetFileAddress(fileId, data);
        }
    }
    return data;
}

// 0x0213392c
static struct SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr) {
    struct SNDWaveArc *waveArc;
    u32 size;
    u32 tableSize;
    s32 readSize;

    waveArc = (struct SNDWaveArc *)NNS_SndArcGetFileAddress(fileId);
    if (waveArc == NULL) {
        if (NNS_SndArcReadFile(fileId, &data_022be174, sizeof(struct SNDWaveArc), 0) != sizeof(struct SNDWaveArc)) {
            return NULL;
        }
        tableSize = data_022be174.waveCount * sizeof(u32);
        size = sizeof(struct SNDWaveArc) + tableSize * 2;
        if (heap == NULL) {
            return NULL;
        }
        waveArc = NNS_SndHeapAlloc(heap, size + 32, WaveArcTableDisposeCallback,
                                   (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId);
        if (waveArc == NULL) {
            return NULL;
        }
        readSize = NNS_SndArcReadFile(fileId, waveArc, (s32)(sizeof(struct SNDWaveArc) + tableSize), 0);
        if (readSize != sizeof(struct SNDWaveArc) + tableSize) {
            return NULL;
        }
        MI_CpuCopy8(waveArc->waveOffsets, &waveArc->waveOffsets[waveArc->waveCount], tableSize);
        MI_CpuFill8(waveArc->waveOffsets, 0, tableSize);
        DC_StoreRange(waveArc, size);
        if (bSetAddr) {
            NNS_SndArcSetFileAddress(fileId, waveArc);
        }
    }
    return waveArc;
}

// 0x021338c8
static void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId) {
    NNSSndArc *old;
    OSIntrMode enabled;

    if (arc == NULL) {
        return;
    }
    enabled = OS_DisableInterrupts();
    old = NNS_SndArcSetCurrent(arc);
    if (mem == NNS_SndArcGetFileAddress(fileId)) {
        NNS_SndArcSetFileAddress(fileId, NULL);
    }
    NNS_SndArcSetCurrent(old);
    OS_RestoreInterrupts(enabled);
}

// 0x02133898
static void SeqDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
    DisposeCallback(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateSeqData(mem, (u8 *)mem + size);
}

// 0x02133860
static void BankDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
    DisposeCallback(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateBankData(mem, (u8 *)mem + size);
    SND_DestroyBank(mem);
}

// 0x02133828
static void WaveArcDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
    DisposeCallback(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateWaveData(mem, (u8 *)mem + size);
    SND_DestroyWaveArc(mem);
}

// 0x02133808
static void WaveArcTableDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(size)
    DisposeCallback(mem, (NNSSndArc *)data1, data2);
    SND_DestroyWaveArc(mem);
}

// 0x021337b8
static void SingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
    struct SNDWaveArc *waveArc = (struct SNDWaveArc *)data1;
    int index = (int)data2;

    if (mem == SND_GetWaveDataAddress(waveArc, index)) {
        SND_SetWaveDataAddress(waveArc, index, NULL);
    }
    SND_InvalidateWaveData(mem, (u8 *)mem + size);
}

// 0x021336d8
static BOOL LoadSingleWave(struct SNDWaveArc *waveArc, int index, u32 fileId, NNSSndHeapHandle heap) {
    void *buffer;
    u32 size;
    u32 offset;
    u32 next;

    if (SND_GetWaveDataAddress(waveArc, index) != NULL) {
        return TRUE;
    }
    next = SND_GetWaveDataCount(waveArc);
    offset = waveArc->waveOffsets[waveArc->waveCount + index];
    size = ((index < next - 1) ? waveArc->waveOffsets[waveArc->waveCount + index + 1] : waveArc->fileHeader.fileSize) -
           offset;
    if (heap == NULL) {
        return FALSE;
    }
    buffer = NNS_SndHeapAlloc(heap, size + 32, SingleWaveDisposeCallback, (u32)waveArc, (u32)index);
    if (buffer == NULL) {
        return FALSE;
    }
    if (size != NNS_SndArcReadFile(fileId, buffer, (s32)size, (s32)offset)) {
        return FALSE;
    }
    DC_StoreRange(buffer, size);
    SND_SetWaveDataAddress(waveArc, index, buffer);
    return TRUE;
}

// 0x02133614
static BOOL LoadSingleWaves(struct SNDWaveArc *waveArc, const struct SNDBankData *bank, int index, u32 fileId,
                            NNSSndHeapHandle heap) {
    struct SNDInstPos pos = SND_GetFirstInstDataPos(bank);
    struct SNDInstData inst;

    if (bank == NULL) {
        return FALSE;
    }
    while (SND_GetNextInstData(bank, &inst, &pos)) {
        if (inst.type == SND_INST_PCM && index == inst.param.wave[1]) {
            if (!LoadSingleWave(waveArc, inst.param.wave[0], fileId, heap)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* .bss of the TU, in address order [DP2]. */
struct SNDWaveArc data_022be174;
