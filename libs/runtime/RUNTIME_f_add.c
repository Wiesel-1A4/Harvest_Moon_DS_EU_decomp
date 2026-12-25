// CodeWarrior runtime: soft-float/integer helper, float addition `_fadd`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x02144a94
asm void _fadd(void)
{
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    dcd 0x4a0002c7  // bmi _fsub+0xc
    subs r12, r0, r1
    subcc r0, r0, r12
    addcc r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq _02144b34
    mov r12, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq _02144b74
_02144ad4:
    subs r12, r3, r12
    beq _02144aec
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #1
_02144aec:
    adds r0, r0, r1
    bcc _02144b0c
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq _02144c7c
_02144b0c:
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
_02144b34:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq _02144b98
    movs r0, r0, lsl #1
    bne _02144ca8
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq _02144c9c
    cmp r12, #0xff
    blt _02144c9c
    cmp r1, #0
    beq _02144c9c
    b _02144ca8
_02144b74:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq _02144bf4
_02144b8c:
    movs r1, r1, lsl #1
    bne _02144ca8
    b _02144c9c
_02144b98:
    movs r0, r0, lsl #1
    beq _02144bd0
    mov r3, #1
    mov r0, r0, lsr #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq _02144bf4
    cmp r12, #0xff
    beq _02144b8c
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b _02144ad4
_02144bd0:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r3, r3, #0xff
    beq _02144c5c
    cmp r3, #0xff
    blt _02144c5c
    cmp r0, #0
    beq _02144c9c
    b _02144c94
_02144bf4:
    movs r1, r1, lsl #1
    beq _02144c64
    mov r1, r1, lsr #1
    mov r12, #1
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    cmp r0, #0
    bmi _02144ad4
    adds r0, r0, r1
    bcc _02144c28
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r12, r12, #1
_02144c28:
    cmp r0, #0
    subge r12, r12, #1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r12, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
_02144c5c:
    mov r0, r1
    bx lr
_02144c64:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
_02144c7c:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
_02144c94:
    mvn r0, #0x80000000
    bx lr
_02144c9c:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
_02144ca8:
    mvn r0, #0x80000000
    bx lr
    mvn r0, #0x80000000
    bx lr
}
