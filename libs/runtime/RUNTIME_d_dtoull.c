// CodeWarrior runtime: soft-float/integer helper, double -> unsigned long long conversion `_ll_ufrom_d`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x021442d8
asm void _ll_ufrom_d(void)
{
    tst r1, #0x80000000
    bne _0214433c
    ldr r2, =0x0000043e
    subs r2, r2, r1, lsr #20
    blt _02144354
    cmp r2, #0x40
    bge _02144330
    mov r12, r1, lsl #0xb
    orr r12, r12, #0x80000000
    orr r12, r12, r0, lsr #21
    cmp r2, #0x20
    ble _02144318
    sub r2, r2, #0x20
    mov r1, #0
    mov r0, r12, lsr r2
    bx lr
_02144318:
    mov r3, r0, lsl #0xb
    mov r1, r12, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, r12, lsl r2
    bx lr
_02144330:
    mov r1, #0
    mov r0, #0
    bx lr
_0214433c:
    cmn r1, #0x100000
    cmpeq r0, #0
    bhi _02144354
    mov r1, #0
    mov r0, #0
    bx lr
_02144354:
    mvn r1, #0
    mvn r0, #0
    bx lr
}
