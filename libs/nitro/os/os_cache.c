// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_cache.h"

// 0x0213901c
asm void DC_FlushAll(void)
{
    mov r12, #0
    mov r1, #0

@set:
    mov r0, #0

@line:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4 // drain write buffer
    mcr p15, 0, r2, c7, c14, 2  // clean and invalidate data cache line (set/index)
    add r0, r0, #32
    cmp r0, #0x400
    blt @line

    add r1, r1, #0x40000000
    cmp r1, #0
    bne @set

    bx lr
}

// 0x02139058
asm void DC_InvalidateRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

@loop:
    mcr p15, 0, r0, c7, c6, 1   // invalidate data cache line (VA)
    add r0, r0, #32
    cmp r0, r1
    blt @loop

    bx lr
}

// 0x02139078
asm void DC_StoreRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

@loop:
    mcr p15, 0, r0, c7, c10, 1  // clean data cache line (VA)
    add r0, r0, #32
    cmp r0, r1
    blt @loop

    bx lr
}

// 0x02139098
asm void DC_FlushRange(register const void *startAddr, register u32 nBytes)
{
    mov r12, #0
    add r1, r1, r0
    bic r0, r0, #31

@loop:
    mcr p15, 0, r12, c7, c10, 4 // drain write buffer
    mcr p15, 0, r0, c7, c14, 1  // clean and invalidate data cache line (VA)
    add r0, r0, #32
    cmp r0, r1
    blt @loop

    bx lr
}

// 0x021390c0
asm void DC_WaitWriteBufferEmpty(void)
{
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4  // drain write buffer
    bx lr
}

// 0x021390cc
asm void IC_InvalidateRange(register void *startAddr, register u32 nBytes)
{
    add r1, r1, r0
    bic r0, r0, #31

@loop:
    mcr p15, 0, r0, c7, c5, 1   // invalidate instruction cache line (VA)
    add r0, r0, #32
    cmp r0, r1
    blt @loop

    bx lr
}
