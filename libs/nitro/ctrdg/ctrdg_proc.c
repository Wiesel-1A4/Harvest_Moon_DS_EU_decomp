// mwcc: 2.0/base -lang c99
#include "nitro/CTRDG_common.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/PXI_fifo.h"

extern CTRDGWork CTRDGi_Work;
extern CTRDGiProcWork data_022c1a40;

// 0x02140660
void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag, err)
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_INIT_MODULE_INFO)
    {
        CTRDGi_Work.subpInitialized = 1;
    }
    else
    {
        OS_Terminate();
    }
}

// 0x0214068c
void CTRDGi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag, err)
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_PULLED_OUT)
    {
        BOOL isTerminateImm = FALSE;

        if (data_022c1a40.userCallback)
        {
            isTerminateImm = data_022c1a40.userCallback();
        }
        if (isTerminateImm)
        {
            CTRDG_TerminateForPulledOut();
        }
    }
    else
    {
        OS_Terminate();
    }
}

// 0x021406d0
void CTRDG_TerminateForPulledOut(void)
{
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_TERMINATE);
    OS_Terminate();
}
