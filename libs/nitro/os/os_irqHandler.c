// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
// (OS_IrqHandler and OS_IrqHandler_ThreadSwitch are in .itcm, not in this file's range)
#include "nitro/OS_irqHandler.h"
#include "nitro/OS_system.h"
#include "nitro/OS_thread.h"

// OSi_IrqThreadQueue is the first object in DTCM (dsd: data_027e0000)
extern char data_027e0000[];
#define OSi_IrqThreadQueue (*(OSThreadQueue *)data_027e0000)

// 0x02137b18
void OS_WaitIrq(BOOL clear, OSIrqMask irqFlags)
{
    OSIntrMode lastIntrMode = OS_DisableInterrupts();
    if (clear)
    {
        OS_ClearIrqCheckFlag(irqFlags);
    }
    (void)OS_RestoreInterrupts(lastIntrMode);

    while (!(OS_GetIrqCheckFlag() & irqFlags))
    {
        OS_SleepThread(&OSi_IrqThreadQueue);
    }
}
