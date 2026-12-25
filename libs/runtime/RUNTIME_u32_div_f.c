// CodeWarrior runtime: soft-float/integer helper, unsigned 32-bit division `_u32_div_f`, `_u32_div_not_0_f`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x02145c40
asm void _u32_div_f(void)
{
    cmp r1, #0
    bxeq lr
}

// 0x02145c48
asm void _u32_div_not_0_f(void)
{
    cmp r0, r1
    movcc r1, r0
    movcc r0, #0
    bxcc lr
    mov r2, #0x1c
    mov r3, r0, lsr #4
    cmp r1, r3, lsr #12
    suble r2, r2, #0x10
    movle r3, r3, lsr #0x10
    cmp r1, r3, lsr #4
    suble r2, r2, #8
    movle r3, r3, lsr #8
    cmp r1, r3
    suble r2, r2, #4
    movle r3, r3, lsr #4
    mov r0, r0, lsl r2
    rsb r1, r1, #0
    adds r0, r0, r0
    add r2, r2, r2, lsl #1
    add pc, pc, r2, lsl #2
    mov r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    subcc r3, r3, r1
    adcs r0, r0, r0
    mov r1, r3
    bx lr
}
