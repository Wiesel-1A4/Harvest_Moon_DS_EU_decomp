// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/CTRDG_common.h"
#include "nitro/syscall.h"
#include "nitro/OS_cache.h"
#include "nitro/OS_protectionRegion.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/PXI_fifo.h"
#include "nitro/MI_dma.h"
#include "nitro/MI_memory.h"
#include "nitro/mmap.h"

extern CTRDGWork CTRDGi_Work;

extern BOOL CTRDGi_EnableFlag;

// 0x02140110
void CTRDGi_InitCommon(void)
{
    SVC_CpuClear(0, &CTRDGi_Work, sizeof(CTRDGi_Work), 32);

    CTRDGi_Work.lockID = (u16)OS_GetLockID();
}

// 0x02140144
BOOL CTRDG_IsAgbCartridge(void)
{
    return (CTRDG_IsExisting() && CTRDGi_IsAgbCartridgeAtInit());
}

// 0x0214016c
BOOL CTRDGi_IsAgbCartridgeAtInit(void)
{
    CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();

    return cip->isAgbCartridge;
}

// 0x02140184
BOOL CTRDG_IsPulledOut(void)
{
    CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();

    if (cip->moduleID.raw == 0xffff)
    {
        return FALSE;
    }

    if (!cip->detectPullOut)
    {
        (void)CTRDG_IsExisting();
    }

    return cip->detectPullOut;
}

// 0x021401d0
BOOL CTRDG_IsExisting(void)
{
    BOOL ret = TRUE;
    CTRDGLockByProc lockInfo;

    CTRDGHeader *chp = CTRDGi_GetHeaderAddr();
    CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();

    if (cip->moduleID.raw == 0xffff)
    {
        return FALSE;
    }

    if (cip->detectPullOut == TRUE)
    {
        return FALSE;
    }

    CTRDGi_LockByProcessor(CTRDGi_Work.lockID, &lockInfo);

    CTRDGRomCycle rc;

    CTRDGi_ChangeLatestAccessCycle(&rc);
    u8 isRomCode = chp->isRomCode;

    if ((isRomCode == CTRDG_IS_ROM_CODE && cip->moduleID.raw != chp->moduleID)
        || (isRomCode != CTRDG_IS_ROM_CODE && cip->moduleID.raw != *CTRDGi_GetModuleIDImageAddr())
        || ((cip->gameCode != chp->gameCode) && cip->isAgbCartridge))
    {
        cip->detectPullOut = TRUE;
        ret = FALSE;
    }

    CTRDGi_RestoreAccessCycle(&rc);

    CTRDGi_UnlockByProcessor(CTRDGi_Work.lockID, &lockInfo);

    return ret;
}

// 0x021402dc
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *r)
{
    r->c1 = MI_GetCartridgeRomCycle1st();
    r->c2 = MI_GetCartridgeRomCycle2nd();

    MI_SetCartridgeRomCycle1st(MI_CTRDG_ROMCYCLE1_18);
    MI_SetCartridgeRomCycle2nd(MI_CTRDG_ROMCYCLE2_6);
}

// 0x02140324
void CTRDGi_RestoreAccessCycle(CTRDGRomCycle *r)
{
    MI_SetCartridgeRomCycle1st(r->c1);
    MI_SetCartridgeRomCycle2nd(r->c2);
}

// 0x02140358
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    while (TRUE)
    {
        info->irq = OS_DisableInterrupts();
        if (((info->locked = OS_ReadOwnerOfLockCartridge() & CTRDG_LOCKED_BY_MYPROC_FLAG) != 0)
            || (OS_TryLockCartridge(lockID) == OS_LOCK_SUCCESS))
        {
            break;
        }
        (void)OS_RestoreInterrupts(info->irq);

        SVC_WaitByLoop(1);
    }
}

// 0x021403b4
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    if (!info->locked)
    {
        (void)OS_UnLockCartridge(lockID);
    }

    (void)OS_RestoreInterrupts(info->irq);
}

// 0x021403d8
void CTRDGi_SendtoPxi(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, data, FALSE) != PXI_FIFO_SUCCESS)
    {
        SVC_WaitByLoop(1);
    }
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 s_unk022c1a30[4];
CTRDGWork CTRDGi_Work;
