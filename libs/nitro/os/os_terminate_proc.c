// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_terminate_proc.h"
#include "nitro/OS_system.h"

// 0x021399f8
void OS_Terminate(void)
{
    while (TRUE)
    {
        (void)OS_DisableInterrupts();
        OS_Halt();
    }
}

// 0x02139a08
asm void OS_Halt(void)
{
    mov r0, #0x0
    mcr p15, 0x0, r0, c7, c0, 0x4 //Wait For Interrupt (Halt)
    bx lr
}
