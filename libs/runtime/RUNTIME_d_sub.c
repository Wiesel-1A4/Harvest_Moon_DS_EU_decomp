// CodeWarrior runtime: soft-float/integer helper, double subtraction `_drsb`, `_dsub`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x021446c8  _drsb(a, b) = _dsub(b, a): swaps r0:r1/r2:r3 and falls into _dsub (no dsd function
// symbol: dsd rejects functions starting with `eor`, so it stays a gap block named by address)
asm void gap_021446c8(void)
{
    eor r1, r1, r3
    eor r3, r1, r3
    eor r1, r1, r3
    eor r0, r0, r2
    eor r2, r0, r2
    eor r0, r0, r2
}

// 0x021446e0
asm void _dsub(void)
{
    stmfd sp!, {r4, lr}
    eors r12, r1, r3
    eormi r3, r3, #0x80000000
    dcd 0x4afffe37  // bmi _dadd+0x10
    subs r12, r0, r2
    sbcs lr, r1, r3
    bcs _02144710
    eor lr, lr, #0x80000000
    adds r2, r2, r12
    adc r3, r3, lr
    subs r0, r0, r12
    sbc r1, r1, lr
_02144710:
    mov lr, #0x80000000
    mov r12, r1, lsr #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r4, r12, lsl #0x15
    cmnne r4, #0x200000
    beq _02144914
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq _0214495c
_02144748:
    subs r4, r12, r4
    beq _021447f0
    cmp r4, #0x20
    ble _02144784
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, #0
    bmi _021447ac
    b _0214489c
_02144784:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl _0214489c
_021447ac:
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, r12, lsl #20
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, lr}
    bx lr
_021447f0:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq _02144a80
    mov lr, r12, lsl #0x14
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0
    bmi _02144878
    bne _02144828
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0
    bmi _02144844
_02144828:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub r12, r12, r4
_02144844:
    cmp r12, #0
    bgt _02144880
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    ldmfd sp!, {r4, lr}
    bx lr
_02144878:
    cmp r1, #0
    subges r12, r12, #1
_02144880:
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
_0214489c:
    mov lr, r12, lsl #0x14
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0
    bne _021448c0
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0
    bmi _021448dc
_021448c0:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub r12, r12, r4
_021448dc:
    cmp r12, #0
    orrgt r12, r12, lr, lsr #20
    bgt _021447ac
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    ldmfd sp!, {r4, lr}
    bx lr
_02144914:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bics r12, r12, #0x800
    beq _02144980
    orrs r4, r0, r1, lsl #1
    bne _02144a5c
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq _02144a48
    cmn r4, #0x200000
    bne _02144a48
    orrs r4, r2, r3, lsl #1
    beq _02144a70
    b _02144a5c
_0214495c:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bic r12, r12, #0x800
    bics r4, r4, #0x800
    beq _021449f8
    orrs r4, r2, r3, lsl #1
    bne _02144a5c
    b _02144a48
_02144980:
    orrs r4, r0, r1, lsl #1
    beq _021449c0
    mov r12, #1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    cmnne r4, #0x200000
    mov r4, r4, lsr #0x15
    orr r4, r4, lr, lsr #20
    beq _0214495c
    orr r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    b _02144748
_021449c0:
    mov r12, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #0xb
    movs r4, r12, lsl #0x15
    beq _021449ec
    cmn r4, #0x200000
    bne _02144a14
    orrs r4, r0, r1, lsl #1
    bne _02144a60
    b _02144a48
_021449ec:
    orrs r4, r0, r1, lsl #1
    beq _02144a80
    b _02144a14
_021449f8:
    orrs r4, r2, r3, lsl #1
    beq _02144a24
    mov r4, #1
    bic r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b _02144748
_02144a14:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
_02144a24:
    cmp r1, #0
    subges r12, r12, #1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
_02144a48:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
_02144a5c:
    mov r1, r3
_02144a60:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
_02144a70:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
_02144a80:
    mov r1, #0
    mov r0, #0
    ldmfd sp!, {r4, lr}
    bx lr
}
