// mwcc: 2.0/base -lang c99
#include "nitro/CTRDG_common.h"
#include "nitro/syscall.h"
#include "nitro/OS_cache.h"
#include "nitro/OS_interrupt.h"
#include "nitro/PXI_fifo.h"
#include "nitro/PXI_init.h"
#include "nitro/MI_dma.h"
#include "nitro/MI_memory.h"

extern CTRDGWork CTRDGi_Work;

/*
 * The TU's .bss (0x022c1a40..0x022c1b20) [EX]: the pulled-out callback (ctrdg_proc.c reads it through
 * its CTRDGiProcWork view of data_022c1a40), the isInitialized statics of CTRDG_Init (+4) and
 * CTRDGi_InitModuleInfo (+8), then the 0x20-aligned cartridge header buffer (+0x20), defined between
 * the functions as in the NitroSDK source.
 */
CTRDGPulledOutCallback data_022c1a40 = NULL;

// 0x02140428
void CTRDG_Init(void)
{
    static BOOL isInitialized;

    if (isInitialized)
    {
        return;
    }
    isInitialized = TRUE;

    CTRDGi_InitCommon();

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_CTRDG, PXI_PROC_ARM7))
    {
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_CallbackForInitModuleInfo);

    CTRDGi_InitModuleInfo();

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, NULL);
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_PulledOutCallback);

    data_022c1a40 = NULL;
}

static CTRDGHeader data_022c1a60 __attribute__((aligned(32)));

/* MI_GetMainMemoryPriority / MI_SetMainMemoryPriority (NitroSDK inlines; not in MI_exMemory.h here). */
static inline MIProcessor CTRDGi_GetMainMemoryPriority(void)
{
    return (MIProcessor)((reg_MI_EXMEMCNT & 0x8000) >> 15);
}

static inline void CTRDGi_SetMainMemoryPriority(MIProcessor proc)
{
    reg_MI_EXMEMCNT = (u16)((reg_MI_EXMEMCNT & ~0x8000) | (proc << 15));
}

/* Entry-jump loops: the function is compiled at a lower optimization level (as SND_CommandInit) [EX]. */
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
// 0x021404ac
void CTRDGi_InitModuleInfo(void)
{
    CTRDGLockByProc lockInfo;
    OSIrqMask lastIE;
    BOOL lastIME;
    CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();

    static BOOL isInitialized;

    if (isInitialized)
    {
        return;
    }

    isInitialized = TRUE;

    if (!(*(u16 *)0x4000300 & 1))
    {
        return;
    }

    lastIE = OS_SetIrqMask(OS_IE_SPFIFO_RECV);
    lastIME = OS_EnableIrq();

    CTRDGi_LockByProcessor(CTRDGi_Work.lockID, &lockInfo);

    {
        MIProcessor proc = CTRDGi_GetMainMemoryPriority();
        CTRDGRomCycle rc;

        CTRDGi_ChangeLatestAccessCycle(&rc);

        CTRDGi_SetMainMemoryPriority(MI_PROCESSOR_ARM9);

        DC_InvalidateRange(&((u8 *)&data_022c1a60)[0x80], sizeof(data_022c1a60) - 0x80);
        MI_DmaCopy16(1, (void *)(HW_CTRDG_ROM + 0x80), &((u8 *)&data_022c1a60)[0x80], sizeof(data_022c1a60) - 0x80);

        CTRDGi_SetMainMemoryPriority(proc);
        CTRDGi_RestoreAccessCycle(&rc);
    }

    CTRDGi_UnlockByProcessor(CTRDGi_Work.lockID, &lockInfo);

    {
        int i;
        CTRDGHeader *chb = &data_022c1a60;

        cip->moduleID.raw = chb->moduleID;
        for (i = 0; i < 3; i++)
        {
            cip->exLsiID[i] = chb->exLsiID[i];
        }
        cip->makerCode = chb->makerCode;
        cip->gameCode = chb->gameCode;
    }

    MIi_CpuCopy32((void *)0xffff0020, data_022c1a60.nintendoLogo, sizeof(data_022c1a60.nintendoLogo));
    DC_FlushAll();

    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_INIT_MODULE_INFO |
                     (((u32)&data_022c1a60 - HW_MAIN_MEM) >> 5) << CTRDG_PXI_COMMAND_PARAM_SHIFT);

    while (CTRDGi_Work.subpInitialized != TRUE)
    {
        SVC_WaitByLoop(1);
    }

    (void)OS_RestoreIrq(lastIME);
    (void)OS_SetIrqMask(lastIE);
}
#pragma pop
