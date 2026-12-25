// CodeWarrior runtime: soft-float/integer helper, double multiplication `_dmul`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x02144364
asm void _dmul(void)
{
    stmfd sp!, {r4-r7, lr}
    eor lr, r1, r3
    and lr, lr, #0x80000000
    mov r12, r1, lsr #0x14
    mov r1, r1, lsl #0xb
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r6, r12, lsl #0x15
    cmnne r6, #0x200000
    beq _0214446c
    orr r1, r1, #0x80000000
    bic r12, r12, #0x800
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    cmnne r5, #0x200000
    beq _021444b4
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
_021443b8:
    add r12, r4, r12
    umull r5, r4, r0, r2
    umull r7, r6, r0, r3
    adds r4, r7, r4
    adc r6, r6, #0
    umull r7, r0, r1, r2
    adds r4, r7, r4
    adcs r0, r0, r6
    umull r7, r2, r1, r3
    adc r1, r2, #0
    adds r0, r0, r7
    adc r1, r1, #0
    orrs r4, r4, r5
    orrne r0, r0, #1
    cmp r1, #0
    blt _02144404
    sub r12, r12, #1
    adds r0, r0, r0
    adc r1, r1, r1
_02144404:
    add r12, r12, #2
    subs r12, r12, #0x400
    bmi _021445a0
    beq _021445a0
    mov r6, r12, lsl #0x14
    cmn r6, #0x100000
    bmi _021446a0
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
_0214446c:
    bics r12, r12, #0x800
    beq _021444c8
    orrs r6, r0, r1, lsl #1
    bne _02144654
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    beq _021444a8
    cmn r5, #0x200000
    bne _02144640
    orrs r5, r2, r3, lsl #1
    beq _02144640
    b _02144654
_021444a8:
    orrs r5, r3, r2
    beq _02144668
    b _02144640
_021444b4:
    bics r4, r4, #0x800
    beq _0214455c
    orrs r6, r2, r3, lsl #1
    bne _02144654
    b _02144640
_021444c8:
    orrs r6, r0, r1, lsl #1
    beq _02144530
    mov r12, #1
    cmp r1, #0
    bne _021444ec
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0
    bmi _02144508
_021444ec:
    clz r6, r1
    movs r1, r1, lsl r6
    rsb r6, r6, #0x20
    orr r1, r1, r0, lsr r6
    rsb r6, r6, #0x20
    mov r0, r0, lsl r6
    sub r12, r12, r6
_02144508:
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    cmnne r5, #0x200000
    beq _021444b4
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
    b _021443b8
_02144530:
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    beq _021446b4
    cmn r5, #0x200000
    bne _021446b4
    orrs r6, r2, r3, lsl #1
    beq _02144668
    b _02144654
_0214455c:
    orrs r5, r2, r3, lsl #1
    beq _021446b4
    mov r4, #1
    cmp r3, #0
    bne _02144580
    sub r4, r4, #0x20
    movs r3, r2
    mov r2, #0
    bmi _021443b8
_02144580:
    clz r6, r3
    movs r3, r3, lsl r6
    rsb r6, r6, #0x20
    orr r3, r3, r2, lsr r6
    rsb r6, r6, #0x20
    mov r2, r2, lsl r6
    sub r4, r4, r6
    b _021443b8
_021445a0:
    cmn r12, #0x34
    beq _02144638
    bmi _02144690
    mov r2, r1
    mov r3, r0
    add r4, r12, #0x34
    cmp r4, #0x20
    movge r2, r3
    movge r3, #0
    subge r4, r4, #0x20
    rsb r5, r4, #0x20
    mov r2, r2, lsl r4
    orr r2, r2, r3, lsr r5
    movs r3, r3, lsl r4
    orrne r2, r2, #1
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    cmp r2, #0
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
_02144638:
    orr r0, r0, r1, lsl #1
    b _02144678
_02144640:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
_02144654:
    mov r1, r3
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4-r7, lr}
    bx lr
_02144668:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4-r7, lr}
    bx lr
_02144678:
    movs r2, r0
    mov r1, lr
    mov r0, #0
    addne r0, r0, #1
    ldmfd sp!, {r4-r7, lr}
    bx lr
_02144690:
    mov r1, lr
    mov r0, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
_021446a0:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
_021446b4:
    mov r1, lr
    mov r0, #0
    ldmfd sp!, {r4-r7, lr}
    bx lr
}
