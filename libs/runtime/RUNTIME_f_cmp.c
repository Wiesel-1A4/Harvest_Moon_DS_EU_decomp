// CodeWarrior runtime: soft-float/integer helper, double/float comparisons `_dls`, `_deq`, `_fgr`, `_fls`, `_feq`.
// Hand-written ARM assembly in the original library (byte-identical to the objects in
// pret/pokediamond asm/RUNTIME_*.s); written here as mwcc inline asm with the original
// instructions. Branches into the middle of another function cannot be expressed with
// mwcc inline-asm labels and stay `dcd` words (commented with their target).


// 0x02144cb8
asm void _dls(void)
{
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs _02144d30
    cmn r12, r3, lsl #1
    bcs _02144d44
_02144ccc:
    orrs r12, r3, r1
    bmi _02144cfc
    cmp r1, r3
    cmpeq r0, r2
    movcc r0, #1
    movcs r0, #0
    bx lr
_02144ce8:
    mov r0, #0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
_02144cfc:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    bne _02144d1c
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
_02144d1c:
    cmp r3, r1
    cmpeq r2, r0
    movcc r0, #1
    movcs r0, #0
    bx lr
_02144d30:
    bne _02144ce8
    cmp r0, #0
    bhi _02144ce8
    cmn r12, r3, lsl #1
    bcc _02144ccc
_02144d44:
    bne _02144ce8
    cmp r2, #0
    bhi _02144ce8
    b _02144ccc
}

// 0x02144d54
asm void _deq(void)
{
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs _02144dbc
    cmn r12, r3, lsl #1
    bcs _02144dd0
_02144d68:
    orrs r12, r3, r1
    bmi _02144d98
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    movne r0, #0
    bx lr
_02144d84:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
_02144d98:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    movne r0, #0
    bx lr
_02144dbc:
    bne _02144d84
    cmp r0, #0
    bhi _02144d84
    cmn r12, r3, lsl #1
    bcc _02144d68
_02144dd0:
    bne _02144d84
    cmp r2, #0
    bhi _02144d84
    b _02144d68
}

// 0x02144de0
asm void _fgr(void)
{
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmpcs r3, r1, lsl #1
    bcc _02144e28
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movgt r0, #1
    movle r0, #0
    mrs r12, cpsr
    bicle r12, r12, #0x20000000
    orrgt r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
_02144e28:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}

// 0x02144e3c
asm void _fls(void)
{
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    cmpcs r3, r1, lsl #1
    bcc _02144e84
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movlt r0, #1
    movge r0, #0
    mrs r12, cpsr
    orrge r12, r12, #0x20000000
    biclt r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
_02144e84:
    mov r0, #0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
}

// 0x02144e98
asm void _feq(void)
{
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    bcc _02144eec
    cmp r3, r1, lsl #1
    bcc _02144eec
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #1
    bne _02144ecc
    mrs r12, cpsr
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
_02144ecc:
    cmp r0, r1
    moveq r0, #1
    movne r0, #0
    mrs r12, cpsr
    orreq r12, r12, #0x40000000
    bicne r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
_02144eec:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
}
