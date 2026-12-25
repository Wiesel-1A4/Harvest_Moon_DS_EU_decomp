// CodeWarrior runtime: soft-float/integer helper, float subtraction `_frsb`, `_fsub`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x021455a8  _frsb(a, b) = _fsub(b, a): swaps r0/r1 and falls into _fsub (no dsd function symbol:
// dsd rejects functions starting with `eor`, so it stays a gap block named by address)
asm void gap_021455a8(void)
{
    eor r0, r0, r1
    eor r1, r0, r1
    eor r0, r0, r1
}

// 0x021455b4
asm void _fsub(void)
{
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    dcd 0x4afffd37  // bmi _fadd+0xc
    subs r12, r0, r1
    eorcc r12, r12, #0x80000000
    subcc r0, r0, r12
    addcc r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq _021456dc
    mov r12, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq _0214571c
_021455f8:
    subs r12, r3, r12
    beq _02145640
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl _02145684
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
_02145640:
    subs r0, r0, r1
    beq _021457e8
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt _02145674
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
_02145674:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
_02145684:
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt _021456b0
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
_021456b0:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
_021456dc:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq _02145744
    movs r0, r0, lsl #1
    bne _0214581c
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq _02145810
    cmp r12, #0xff
    blt _02145810
    cmp r1, #0
    beq _02145824
    b _0214581c
_0214571c:
    cmp r12, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq _021457ac
_02145734:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne _0214581c
    b _02145810
_02145744:
    movs r0, r0, lsl #1
    beq _0214577c
    mov r0, r0, lsr #1
    mov r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq _021457ac
    cmp r12, #0xff
    beq _02145734
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b _021455f8
_0214577c:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq _021457a0
    cmp r2, #0xff
    blt _021457c8
    cmp r0, #0
    bne _02145808
    b _02145810
_021457a0:
    cmp r0, #0
    beq _021457e8
    b _021457c8
_021457ac:
    movs r1, r1, lsl #1
    beq _021457d0
    mov r1, r1, lsr #1
    mov r12, #1
    orr r12, r12, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b _021455f8
_021457c8:
    mov r0, r1
    bx lr
_021457d0:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
_021457e8:
    mov r0, #0
    bx lr
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
_02145808:
    mvn r0, #0x80000000
    bx lr
_02145810:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
_0214581c:
    mvn r0, #0x80000000
    bx lr
_02145824:
    mvn r0, #0x80000000
    bx lr
}
