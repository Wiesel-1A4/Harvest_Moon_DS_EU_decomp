// CodeWarrior runtime: soft-float/integer helper, long long division/modulo `_ll_mod`, `_ll_sdiv`, `_ll_udiv`, `_ull_mod`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).

void _s32_div_f(void);
void _u32_div_not_0_f(void);

// 0x0214582c
asm void _ll_mod(void)
{
    stmfd sp!, {r4-r7, r11-r12, lr}
    mov r4, r1
    orr r4, r4, #1
    dcd 0xea000003  // b _ll_sdiv+0x10
}

// 0x0214583c
asm void _ll_sdiv(void)
{
    stmfd sp!, {r4-r7, r11-r12, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
    orrs r5, r3, r2
    bne _0214585c
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
_0214585c:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne _02145890
    mov r1, r2
    bl _s32_div_f
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
_02145890:
    cmp r1, #0
    bge _021458a0
    rsbs r0, r0, #0
    rsc r1, r1, #0
_021458a0:
    cmp r3, #0
    bge _021458b0
    rsbs r2, r2, #0
    rsc r3, r3, #0
_021458b0:
    orrs r5, r1, r0
    beq _021459d4
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi _021458dc
_021458c8:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl _021458c8
    add r6, r6, r5
_021458dc:
    cmp r1, #0
    blt _021458fc
_021458e4:
    cmp r6, #1
    beq _021458fc
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl _021458e4
_021458fc:
    mov r7, #0
    mov r12, #0
    mov r11, #0
    b _02145924
_0214590c:
    orr r12, r12, #1
    subs r6, r6, #1
    beq _0214597c
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
_02145924:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge _0214590c
_02145940:
    subs r6, r6, #1
    beq _02145974
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge _0214590c
    b _02145940
_02145974:
    adds r0, r0, r2
    adc r1, r1, r3
_0214597c:
    ands r7, r4, #1
    moveq r0, r12
    moveq r1, r11
    beq _021459b4
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge _021459d8
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b _021459b4
    mov r0, r1, lsr r7
    mov r1, #0
_021459b4:
    cmp r4, #0
    blt _021459c4
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
_021459c4:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
_021459d4:
    mov r0, #0
_021459d8:
    mov r1, #0
    cmp r4, #0
    blt _021459c4
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
}

// 0x021459ec
asm void _ll_udiv(void)
{
    stmfd sp!, {r4-r7, r11-r12, lr}
    mov r4, #0
    dcd 0xea000001  // b _ull_mod+0x8
}

// 0x021459f8
asm void _ull_mod(void)
{
    stmfd sp!, {r4-r7, r11-r12, lr}
    mov r4, #1
    orrs r5, r3, r2
    bne _02145a10
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
_02145a10:
    orrs r5, r1, r3
    dcd 0x1affffa5  // bne _ll_sdiv+0x74
    mov r1, r2
    bl _u32_div_not_0_f
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmfd sp!, {r4-r7, r11-r12, lr}
    bx lr
}
