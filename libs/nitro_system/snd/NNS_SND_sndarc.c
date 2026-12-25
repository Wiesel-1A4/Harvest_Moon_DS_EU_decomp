// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND sound archive. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"

static inline const void *GET_ADDRESS(const void *base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (const u8 *)base + offset;
}

extern NNSSndArc *sCurrent;

static void InfoDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void FatDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void SymbolDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);

// 0x021331f0
void NNS_SndArcInit(NNSSndArc *arc, const char *filePath, NNSSndHeapHandle heap, BOOL symbolLoadFlag) {
    arc->info = NULL;
    arc->fat = NULL;
    arc->symbol = NULL;

    if (!FS_ConvertPathToFileID(&arc->fileId, filePath)) {
        return;
    }
    FS_InitFile(&arc->file);
    if (!FS_OpenFileFast(&arc->file, arc->fileId)) {
        return;
    }
    arc->file_open = TRUE;

    if (NNS_SndArcSetup(arc, heap, symbolLoadFlag)) {
        sCurrent = arc;
    }
}

// 0x02133004
BOOL NNS_SndArcSetup(NNSSndArc *arc, NNSSndHeapHandle heap, BOOL symbolLoadFlag) {
    s32 readSize;

    if (!FS_SeekFile(&arc->file, 0, FS_SEEK_SET)) {
        return FALSE;
    }
    if (FS_ReadFile(&arc->file, &arc->header, sizeof(arc->header)) != sizeof(arc->header)) {
        return FALSE;
    }

    if (heap != NULL) {
        arc->info = NNS_SndHeapAlloc(heap, arc->header.infoSize, InfoDisposeCallback, (u32)arc, 0);
        if (arc->info == NULL) {
            return FALSE;
        }
        if (!FS_SeekFile(&arc->file, (s32)arc->header.infoOffset, FS_SEEK_SET)) {
            return FALSE;
        }
        readSize = FS_ReadFile(&arc->file, arc->info, (s32)arc->header.infoSize);
        if (readSize != arc->header.infoSize) {
            return FALSE;
        }

        arc->fat = NNS_SndHeapAlloc(heap, arc->header.fatSize, FatDisposeCallback, (u32)arc, 0);
        if (arc->fat == NULL) {
            return FALSE;
        }
        if (!FS_SeekFile(&arc->file, (s32)arc->header.fatOffset, FS_SEEK_SET)) {
            return FALSE;
        }
        readSize = FS_ReadFile(&arc->file, arc->fat, (s32)arc->header.fatSize);
        if (readSize != arc->header.fatSize) {
            return FALSE;
        }

        if (symbolLoadFlag && arc->header.symbolDataSize != 0) {
            arc->symbol = NNS_SndHeapAlloc(heap, arc->header.symbolDataSize, SymbolDisposeCallback, (u32)arc, 0);
            if (arc->symbol == NULL) {
                return FALSE;
            }
            if (!FS_SeekFile(&arc->file, (s32)arc->header.symbolDataOffset, FS_SEEK_SET)) {
                return FALSE;
            }
            readSize = FS_ReadFile(&arc->file, arc->symbol, (s32)arc->header.symbolDataSize);
            if (readSize != arc->header.symbolDataSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// 0x02132fec
NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc) {
    NNSSndArc *old = sCurrent;
    sCurrent = arc;
    return old;
}

// 0x02132fdc
NNSSndArc *NNS_SndArcGetCurrent(void) {
    return sCurrent;
}

#define DEFINE_GET_INFO(func, type, member)                                                  \
    const type *func(int no) {                                                               \
        NNSSndArc *arc = sCurrent;                                                           \
        const NNSSndArcOffsetTable *table = GET_ADDRESS(arc->info, arc->info->member);       \
        if (table == NULL) {                                                                 \
            return NULL;                                                                     \
        }                                                                                    \
        if (no < 0) {                                                                        \
            return NULL;                                                                     \
        }                                                                                    \
        if (no >= table->count) {                                                            \
            return NULL;                                                                     \
        }                                                                                    \
        return GET_ADDRESS(arc->info, table->offset[no]);                                    \
    }

// 0x02132f78
DEFINE_GET_INFO(NNS_SndArcGetSeqInfo, NNSSndArcSeqInfo, seqOffset)

// 0x02132f14
DEFINE_GET_INFO(NNS_SndArcGetSeqArcInfo, NNSSndArcSeqArcInfo, seqArcOffset)

// 0x02132eb0
DEFINE_GET_INFO(NNS_SndArcGetBankInfo, NNSSndArcBankInfo, bankOffset)

// 0x02132e4c
DEFINE_GET_INFO(NNS_SndArcGetWaveArcInfo, NNSSndArcWaveArcInfo, waveArcOffset)

// 0x02132de8
DEFINE_GET_INFO(NNS_SndArcGetStrmInfo, NNSSndArcStrmInfo, strmOffset)

// 0x02132d84
DEFINE_GET_INFO(NNS_SndArcGetPlayerInfo, NNSSndArcPlayerInfo, playerOffset)

// 0x02132d20
DEFINE_GET_INFO(NNS_SndArcGetStrmPlayerInfo, NNSSndArcStrmPlayerInfo, strmPlayerOffset)

// 0x02132cbc
DEFINE_GET_INFO(NNS_SndArcGetGroupInfo, NNSSndArcGroupInfo, groupOffset)

// 0x02132c94
u32 NNS_SndArcGetFileOffset(u32 fileId) {
    const NNSSndArcFat *fat = sCurrent->fat;
    if (fileId >= fat->count) {
        return 0;
    }
    return fat->files[fileId].offset;
}

// 0x02132c6c
u32 NNS_SndArcGetFileSize(u32 fileId) {
    const NNSSndArcFat *fat = sCurrent->fat;
    if (fileId >= fat->count) {
        return 0;
    }
    return fat->files[fileId].size;
}

// 0x02132bf4
s32 NNS_SndArcReadFile(u32 fileId, void *buffer, s32 size, s32 offset) {
    NNSSndArc *arc = sCurrent;
    const NNSSndArcFat *fat = arc->fat;
    const NNSSndArcFileInfo *info;

    if (fileId >= fat->count) {
        return -1;
    }
    info = &fat->files[fileId];
    if ((u32)size > info->size - offset) {
        size = (s32)(info->size - offset);
    }
    if (!FS_SeekFile(&arc->file, (s32)(info->offset + offset), FS_SEEK_SET)) {
        return -1;
    }
    return FS_ReadFile(&arc->file, buffer, size);
}

// 0x02132bd4
void NNS_SndArcGetFileID(FSFileID *fileId) {
    *fileId = sCurrent->fileId;
}

// 0x02132bac
const void *NNS_SndArcGetFileAddress(u32 fileId) {
    const NNSSndArcFat *fat = sCurrent->fat;
    if (fileId >= fat->count) {
        return NULL;
    }
    return fat->files[fileId].mem;
}

// 0x02132b90
void NNS_SndArcSetFileAddress(u32 fileId, const void *address) {
    sCurrent->fat->files[fileId].mem = (void *)address;
}

// 0x02132b84
static void InfoDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(mem, size, data2)
    NNSSndArc *arc = (NNSSndArc *)data1;
    arc->info = NULL;
}

// 0x02132b78
static void FatDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(mem, size, data2)
    NNSSndArc *arc = (NNSSndArc *)data1;
    arc->fat = NULL;
}

// 0x02132b6c
static void SymbolDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(mem, size, data2)
    NNSSndArc *arc = (NNSSndArc *)data1;
    arc->symbol = NULL;
}

/* .bss of the TU, in address order [DP2]. */
NNSSndArc *sCurrent;
