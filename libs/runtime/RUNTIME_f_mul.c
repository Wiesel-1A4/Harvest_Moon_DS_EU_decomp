// CodeWarrior runtime: soft-float/integer helper, float multiplication `_fmul`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x021453c8
asm void _fmul(void)
{
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov r12, #0xff
    ands r3, r12, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq _02145444
    orr r0, r0, #0x80000000
    ands r12, r12, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne r12, #0xff
    beq _02145484
    orr r1, r1, #0x80000000
_021453fc:
    add r12, r3, r12
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl r12, r12, #1
    subs r12, r12, #0x7f
    bmi _02145510
    cmp r12, #0xfe
    bge _0214557c
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, r12, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
_02145444:
    cmp r3, #0
    beq _02145498
    movs r0, r0, lsl #1
    bne _0214556c
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq _02145478
    cmp r12, #0xff
    blt _02145560
    cmp r1, #0
    beq _02145560
    b _0214556c
_02145478:
    cmp r1, #0
    beq _02145574
    b _02145560
_02145484:
    cmp r12, #0
    beq _021454f4
_0214548c:
    movs r1, r1, lsl #1
    bne _0214556c
    b _02145560
_02145498:
    movs r0, r0, lsl #1
    beq _021454d0
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq _021454f4
    cmp r12, #0xff
    beq _0214548c
    orr r1, r1, #0x80000000
    b _021453fc
_021454d0:
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq _021455a0
    cmp r12, #0xff
    blt _021455a0
    cmp r1, #0
    beq _02145574
    b _0214556c
_021454f4:
    movs r1, r1, lsl #1
    beq _021455a0
    mov r1, r1, lsr #1
    clz r12, r1
    movs r1, r1, lsl r12
    rsb r12, r12, #1
    b _021453fc
_02145510:
    cmn r12, #0x18
    beq _02145558
    bmi _02145598
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb r12, r12, #0
    orr r0, r2, r0, lsr r12
    rsb r12, r12, #0x18
    movs r1, r3, lsl r12
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
_02145558:
    mov r0, r0, lsl #1
    b _02145588
_02145560:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
_0214556c:
    mvn r0, #0x80000000
    bx lr
_02145574:
    mvn r0, #0x80000000
    bx lr
_0214557c:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
_02145588:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
_02145598:
    mov r0, r2
    bx lr
_021455a0:
    mov r0, r2
    bx lr
}
