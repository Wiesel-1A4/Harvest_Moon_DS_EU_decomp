// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/MI_uncompress.h"

// 0x0213a134
asm void MI_UncompressLZ8(register const void *srcp, register void *destp)
{
    stmfd sp!, {r4-r6, lr}

    ldr r5, [r0], #4
    mov r2, r5, lsr #8

_020CE534:
    cmp r2, #0
    ble _020CE5B4

    ldrb lr, [r0], #1
    mov r4, #8

_020CE544:
    subs r4, r4, #1
    blt _020CE534

    tst lr, #0x80
    bne _020CE568

    ldrb r6, [r0], #1
    swpb r6, r6, [r1]
    add r1, r1, #1
    sub r2, r2, #1
    b _020CE5A4

_020CE568:
    ldrb r5, [r0, #0]
    mov r6, #3
    add r3, r6, r5, asr #4
    ldrb r6, [r0], #1
    and r5, r6, #0xf
    mov r12, r5, lsl #8
    ldrb r6, [r0], #1
    orr r5, r6, r12
    add r12, r5, #1
    sub r2, r2, r3

_020CE590:
    ldrb r5, [r1, -r12]
    swpb r5, r5, [r1]
    add r1, r1, #1
    subs r3, r3, #1
    bgt _020CE590

_020CE5A4:
    cmp r2, #0
    movgt lr, lr, lsl #1
    bgt _020CE544
    b _020CE534

_020CE5B4:
    ldmfd sp!, {r4-r6, lr}
    bx lr
}

// 0x0213a1d4
// (written from the binary; pokediamond's MI_uncompress.c lacks this function)
asm void MI_UncompressLZ16(register const void *srcp, register void *destp)
{
    stmfd sp!, {r4-r10, lr}

    mov r3, #0
    ldr r8, [r0], #4
    mov r10, r8, lsr #8
    mov r2, #0

@block:
    cmp r10, #0
    ble @end

    ldrb r6, [r0], #1
    mov r7, #8

@flag:
    subs r7, r7, #1
    blt @block

    tst r6, #0x80
    bne @ref

    ldrb r9, [r0], #1
    orr r3, r3, r9, lsl r2
    sub r10, r10, #1
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    b @next

@ref:
    ldrb r9, [r0]
    mov r8, #3
    add r5, r8, r9, asr #4
    ldrb r9, [r0], #1
    and r8, r9, #0xf
    mov r4, r8, lsl #8
    ldrb r9, [r0], #1
    orr r8, r9, r4
    add r4, r8, #1
    rsb r8, r2, #8
    and r9, r4, #1
    eor lr, r8, r9, lsl #3
    sub r10, r10, r5

@copy:
    eor lr, lr, #8
    rsb r8, r2, #8
    add r8, r4, r8, lsr #3
    mov r8, r8, lsr #1
    mov r8, r8, lsl #1
    ldrh r9, [r1, -r8]
    mov r8, #0xff
    and r8, r9, r8, lsl lr
    mov r8, r8, asr lr
    orr r3, r3, r8, lsl r2
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    subs r5, r5, #1
    bgt @copy

@next:
    cmp r10, #0
    movgt r6, r6, lsl #1
    bgt @flag
    b @block

@end:
    ldmfd sp!, {r4-r10, lr}
    bx lr
}
