// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/FS_rom.h"
#include "nitro/FS_archive.h"
#include "nitro/FS_file.h"
#include "nitro/CARD_pullOut.h"
#include "nitro/CARD_rom.h"
#include "nitro/CARD_common.h"
#include "nitro/MB_mb.h"
#include "nitro/OS_printf.h"

extern u32 fsi_default_dma_no;
extern s32 fsi_card_lock_id;
extern CARDRomRegion fsi_ovt9;
extern CARDRomRegion fsi_ovt7;
extern FSArchive fsi_arc_rom;

// 0x0213d0d4
FSResult FSi_ReadRomCallback(FSArchive * p_arc, void * dst, u32 src, u32 len)
{
    CARD_ReadRomAsync(fsi_default_dma_no, (const void *)src, dst, len, FSi_OnRomReadDone, p_arc);
    return FS_RESULT_PROC_ASYNC;
}

// 0x0213d11c
FSResult FSi_WriteDummyCallback(FSArchive * p_arc, const void *src, u32 dst, u32 len)
{
#pragma unused(p_arc, src, dst, len)
    return FS_RESULT_FAILURE;
}

// 0x0213d124
FSResult FSi_RomArchiveProc(FSFile * p_arc, FSCommandType cmd)
{
#pragma unused(p_arc)
    switch (cmd)
    {
    case FS_COMMAND_ACTIVATE:
        CARD_LockRom((u16)fsi_card_lock_id);
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_IDLE:
        CARD_UnlockRom((u16)fsi_card_lock_id);
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_WRITEFILE:
        return FS_RESULT_UNSUPPORTED;
    default:
        return FS_RESULT_PROC_UNKNOWN;
    }
}

// 0x0213d190
FSResult FSi_ReadDummyCallback(FSArchive *p_arc, void *dst, u32 src, u32 len)
{
#pragma unused (p_arc, dst, src, len)
    return FS_RESULT_FAILURE;
}

// 0x0213d198
FSResult FSi_EmptyArchiveProc(FSFile *p_file, FSCommandType cmd)
{
#pragma unused(p_file, cmd)
    return FS_RESULT_UNSUPPORTED;
}

// 0x0213d1a0
void FSi_InitRom(u32 default_dma_no)
{
    fsi_default_dma_no = default_dma_no;
    fsi_card_lock_id = OS_GetLockID();
    fsi_ovt9.offset = 0;
    fsi_ovt9.length = 0;
    fsi_ovt7.offset = 0;
    fsi_ovt7.length = 0;

    CARD_Init();

    FS_InitArchive(&fsi_arc_rom);
    (void)FS_RegisterArchiveName(&fsi_arc_rom, "rom", 3);  // "rom"

    if (MB_IsMultiBootChild())
    {
        fsi_ovt9.offset = (u32)~0;
        fsi_ovt9.length = 0;
        fsi_ovt7.offset = (u32)~0;
        fsi_ovt7.length = 0;
        FS_SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, (u32)FS_ARCHIVE_PROC_ALL);
        (void)FS_LoadArchive(&fsi_arc_rom, 0x00000000, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    }
    else
    {
        const CARDRomRegion *const fnt = CARD_GetRomRegionFNT();
        const CARDRomRegion *const fat = CARD_GetRomRegionFAT();

        FS_SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc,
                          FS_ARCHIVE_PROC_WRITEFILE |
                          FS_ARCHIVE_PROC_ACTIVATE | FS_ARCHIVE_PROC_IDLE);

        if ((fnt->offset == 0xFFFFFFFF) || (fnt->offset == 0x00000000) ||
            (fat->offset == 0xFFFFFFFF) || (fat->offset == 0x00000000))
        {
            OS_Warning("file-system : no MAKEROM-information in rom header.");
        }
        else
        {
            (void)FS_LoadArchive(&fsi_arc_rom, 0x00000000,
                                 fat->offset, fat->length,
                                 fnt->offset, fnt->length,
                                 FSi_ReadRomCallback, FSi_WriteDummyCallback);
        }
    }
}

// 0x0213d2fc
u32 FS_TryLoadTable(void * p_mem, u32 size)
{
    return FS_LoadArchiveTables(&fsi_arc_rom, p_mem, size);
}

// cp_context.c (SDK 3.0: plain C, written from the binary)

// 0x0213d31c
void CP_SaveContext(CPContext *context)
{
    context->div_numer = reg_CP_DIV_NUMER;
    context->div_denom = reg_CP_DIV_DENOM;
    context->div_mode = (u16)(reg_CP_DIVCNT & 3);
    context->sqrt = reg_CP_SQRT_PARAM;
    context->sqrt_mode = (u16)(reg_CP_SQRTCNT & 1);
}

// 0x0213d370
void CPi_RestoreContext(const CPContext *context)
{
    reg_CP_DIV_NUMER = context->div_numer;
    reg_CP_DIV_DENOM = context->div_denom;
    reg_CP_DIVCNT = context->div_mode;
    reg_CP_SQRT_PARAM = context->sqrt;
    reg_CP_SQRTCNT = context->sqrt_mode;
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 fsi_default_dma_no;
s32 fsi_card_lock_id;
CARDRomRegion fsi_ovt9;
CARDRomRegion fsi_ovt7;
FSArchive fsi_arc_rom;
