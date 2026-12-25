// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_reset.h"

#include "nitro/types.h"
#include "nitro/MB_mb.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/OS_interrupt.h"
#include "nitro/OS_system.h"
#include "nitro/OS_spinLock.h"
#include "nitro/OS_cache.h"
#include "nitro/sections.h"
#include "nitro/MI_dma.h"
#include "nitro/CARD_common.h"
#include "nitro/PXI_init.h"
#include "nitro/PXI_fifo.h"

// static .bss of this file (dsd: data_022bf3e4; mwcc addresses statics relative to the section)
extern struct Dp_data_022bf3e4 {
    u16 OSi_IsInitReset;
    vu16 OSi_IsResetOccurred;
} data_022bf3e4;
#define OSi_IsInitReset     data_022bf3e4.OSi_IsInitReset
#define OSi_IsResetOccurred data_022bf3e4.OSi_IsResetOccurred

static void OSi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err);
static void OSi_SendToPxi(u16 data);
static void OSi_DoResetSystem(void);
static void OSi_CpuClear32(register u32 data, register void *destp, register u32 size);
static void OSi_ReloadRomData(void);
static void OSi_ReadCardRom32(u32 src, void *dst, s32 len);

// 0x021398c4
void OS_InitReset(void) {
    if (OSi_IsInitReset) {
        return;
    }
    OSi_IsInitReset = TRUE;
    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_OS, PXI_PROC_ARM7)) { }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_OS, OSi_CommonCallback);
}

// 0x02139918
static void OSi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err) {
#pragma unused(tag, err) //needed because otherwise -W all errors
    u16 command = (u16)((data & OS_PXI_COMMAND_MASK) >> OS_PXI_COMMAND_SHIFT);
    if (command == OS_PXI_COMMAND_RESET)
    {
        OSi_IsResetOccurred = TRUE;
        return;
    }
    OS_Terminate();
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
struct Dp_data_022bf3e4 data_022bf3e4;
