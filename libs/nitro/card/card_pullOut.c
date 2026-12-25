// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/CARD_common.h"
#include "nitro/CARD_pullOut.h"
#include "nitro/PXI_init.h"
#include "nitro/PXI_fifo.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/OS_system.h"
#include "nitro/PAD_pad.h"
#include "nitro/SPI_pm.h"
#include "nitro/syscall.h"
#include "nitro/mmap.h"

extern CARDPulledOutCallback CARD_UserCallback;
extern BOOL CARDi_IsPulledOutFlag;

static void CARDi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err);
static void CARDi_SendtoPxi(u32 data, u32 wait);

// 0x0213ffa0
void CARD_InitPulledOutCallback(void)
{
    PXI_Init();

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CARD, CARDi_PulledOutCallback);

    CARD_UserCallback = NULL;
}

// 0x0213ffcc
// (SDK 3.0: no "already pulled out" check)
static void CARDi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag, err)
    u32 command = data & CARD_PXI_COMMAND_MASK;

    if (command == CARD_PXI_COMMAND_PULLED_OUT)
    {
        BOOL isTerminateImm = TRUE;
        CARDi_IsPulledOutFlag = TRUE;

        if (CARD_UserCallback)
        {
            isTerminateImm = CARD_UserCallback();
        }

        if (isTerminateImm)
        {
            CARD_TerminateForPulledOut();
        }
    }
    else
    {
        OS_Terminate();
    }
}

// 0x0214001c
BOOL CARD_IsPulledOut(void)
{
    return CARDi_IsPulledOutFlag;
}

// 0x0214002c
// (SDK 3.0: powers off once and always sends the terminate command)
void CARD_TerminateForPulledOut(void)
{
    if (PAD_DetectFold())
    {
        (void)PM_ForceToPowerOff();
    }

    CARDi_SendtoPxi(CARD_PXI_COMMAND_TERMINATE, 1);

    OS_Terminate();
}

// 0x02140060
void CARDi_CheckPulledOutCore(u32 id)
{
    vu32 iplCardID = *(vu32 *)((*(u16 *)HW_CHECK_DEBUGGER_SW == 0) ? HW_RED_RESERVED : HW_BOOT_CHECK_INFO_BUF);

    if (id != (u32)iplCardID)
    {
        OSIntrMode bak_cpsr = OS_DisableInterrupts();
        CARDi_PulledOutCallback(PXI_FIFO_TAG_CARD, CARD_PXI_COMMAND_PULLED_OUT, FALSE);
        (void)OS_RestoreInterrupts(bak_cpsr);
    }
}

// 0x021400c0
static void CARDi_SendtoPxi(u32 data, u32 wait)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CARD, data, FALSE) != PXI_FIFO_SUCCESS)
    {
        SVC_WaitByLoop((u32)wait);
    }
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 s_unk022c1a28[1];
CARDPulledOutCallback CARD_UserCallback;
BOOL CARDi_IsPulledOutFlag;
