// CodeWarrior runtime: soft-float/integer helper, float -> unsigned int conversion `_ffixu`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x021452f8
asm void _ffixu(void)
{
    tst r0, #0x80000000
    bne _0214531c
    mov r1, #0x9e
    subs r1, r1, r0, lsr #23
    blt _02145330
    mov r2, r0, lsl #8
    orr r0, r2, #0x80000000
    mov r0, r0, lsr r1
    bx lr
_0214531c:
    mov r2, #0xff000000
    cmp r2, r0, lsl #1
    movcs r0, #0
    mvncc r0, #0
    bx lr
_02145330:
    mvn r0, #0
    bx lr
}
