// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_system.h"
#include "nitro/OS_irqHandler.h"
#include "nitro/syscall.h"

// 0x02139820
asm OSIntrMode OS_EnableInterrupts(void)
{
    mrs r0, cpsr
    bic r1, r0, #HW_PSR_DISABLE_IRQ
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_DISABLE_IRQ
    bx lr
}

// 0x02139834
asm OSIntrMode OS_DisableInterrupts(void)
{
    mrs r0, cpsr
    orr r1, r0, #HW_PSR_DISABLE_IRQ
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_DISABLE_IRQ
    bx lr
}

// 0x02139848
asm OSIntrMode OS_RestoreInterrupts(OSIntrMode state)
{
    mrs r1, cpsr
    bic r2, r1, #HW_PSR_DISABLE_IRQ
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #HW_PSR_DISABLE_IRQ
    bx lr
}

// 0x02139860
asm OSIntrMode OS_DisableInterrupts_IrqAndFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #HW_PSR_DISABLE_IRQ_FIQ
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_DISABLE_IRQ_FIQ
    bx lr
}

// 0x02139874
asm OSIntrMode OS_RestoreInterrupts_IrqAndFiq(OSIntrMode state)
{
    mrs r1, cpsr
    bic r2, r1, #HW_PSR_DISABLE_IRQ_FIQ
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #HW_PSR_DISABLE_IRQ_FIQ
    bx lr
}

// 0x0213988c
asm OSProcMode OS_GetProcMode(void)
{
    mrs r0, cpsr
    and r0, r0, #HW_PSR_CPU_MODE_MASK
    bx lr
}

// 0x02139898
asm void OS_SpinWait(u32 cycles)
{
@loop:
    subs r0, r0, #4
    bhs @loop
    bx lr
}

// 0x021398a8
void OS_WaitVBlankIntr(void)
{
    SVC_WaitByLoop(0x1);
    OS_WaitIrq(TRUE, OS_IE_VBLANK);
}
