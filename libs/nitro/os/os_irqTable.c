// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_irqTable.h"

// data (not yet owned by this file): OS_IRQTable (.dtcm 0x027e0008), OSi_IrqCallbackInfo, OSi_IrqCallbackInfoIndex
extern OSIrqCallbackInfo OSi_IrqCallbackInfo[8];
extern u16 OSi_IrqCallbackInfoIndex[8];

// 0x02137b8c
void OS_IrqDummy(void)
{
    //noop
}

// 0x02137b90
void OSi_IrqCallback(s32 index)
{
    OSIrqMask mask = (1UL << OSi_IrqCallbackInfoIndex[index]);
    void (*callback)(void *) = OSi_IrqCallbackInfo[index].func;

    OSi_IrqCallbackInfo[index].func = NULL;

    if (callback)
    {
        (callback)(OSi_IrqCallbackInfo[index].arg);
    }

    OS_SetIrqCheckFlag(mask);

    if (!OSi_IrqCallbackInfo[index].enable)
    {
        (void)OS_DisableIrqMask(mask);
    }
}

// 0x02137c18
void OSi_IrqDma0(void)
{
    OSi_IrqCallback(0);
}

// 0x02137c28
void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}

// 0x02137c38
void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}

// 0x02137c48
void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}

// 0x02137c58
void OSi_IrqTimer0(void)
{
    OSi_IrqCallback(4);
}

// 0x02137c68
void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}

// 0x02137c78
void OSi_IrqTimer2(void)
{
    OSi_IrqCallback(6);
}

// 0x02137c88
void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}

/* .bss of the TU (the callback table, 0x60 bytes: dsd split it at 0x022BF04C/50/78/7C/80, folded) [DP2]. */
OSIrqCallbackInfo OSi_IrqCallbackInfo[8];

/* .data of the TU [DP2]. */
u16 OSi_IrqCallbackInfoIndex[8] = {8, 9, 10, 11, 3, 4, 5, 6};
