// CodeWarrior C++ runtime: exception handling (unwinder, catch matching, throw support).
// Object between ARM_semihosted_console_io and CPLUS_StaticInitializers; no source reference is
// public (zeldaret/st names BinarySearch, CurrentAction, UnwindStack, HandleUnexpected,
// SetupCatchInfo at the same relative positions).
// Decompile by replacing an `asm` function with C/C++ (keep its `// 0xADDRESS` comment);
// check with `python tools/fmatch.py <this file>` and `python tools/build.py`.

typedef unsigned char exaction_type;

#define EXACTION_ENDOFLIST 0
#define EXACTION_BRANCH 1
#define EXACTION_MASK 0x1f
#define EXACTION_ENDBIT 0x80

typedef struct CatchInfo {
    void *location;     // 0x00
    void *typeinfo;     // 0x04
    void *dtor;         // 0x08
    void *sublocation;  // 0x0c
    long pointercopy;   // 0x10
    void *stacktop;     // 0x14
} CatchInfo;

typedef struct ExceptionTableIndex {
    char *functionstart;         // 0x00
    unsigned long functionsize;  // 0x04: bit 0 set = exception record stored in place
    char *exceptionrecord;       // 0x08
} ExceptionTableIndex;

typedef struct ExceptionInfo {
    char *functionstart;                         // 0x00
    char *exceptionrecord;                       // 0x04
    char *action_pointer;                        // 0x08
    ExceptionTableIndex *exception_table_start;  // 0x0c
    ExceptionTableIndex *exception_table_end;    // 0x10
    long unk14;                                  // 0x14
} ExceptionInfo;

// register state of the frame being unwound (a separate struct: struct copies move it as one block)
typedef struct ThrowFrame {
    long regs[16];              // 0x00 (context 0x1c): r0-r15
    char *throwSP;              // 0x40 (0x5c): sp of the throw call
    unsigned long frame_size;   // 0x44 (0x60)
    unsigned long unk64;        // 0x48 (0x64)
    unsigned short saved_regs;  // 0x4c (0x68): bit n = rn saved in the frame
    unsigned char unk6a;        // 0x4e (0x6a): r0-r3 also pushed (16 bytes)
    unsigned char unk6b;        // 0x4f (0x6b): frame has a frame pointer
    unsigned char unk6c;        // 0x50 (0x6c): Thumb frame (frame pointer r7 instead of r11)
} ThrowFrame;

typedef struct ThrowContext {
    char *throwtype;       // 0x00
    void *location;        // 0x04
    void *dtor;            // 0x08
    CatchInfo *catchinfo;  // 0x0c
    char *returnaddr;      // 0x10
    char *SP;              // 0x14
    char *FP;              // 0x18
    ThrowFrame frame;      // 0x1c
} ThrowContext;

typedef struct ex_catchblock {
    char *catch_type;              // 0x00
    unsigned long catch_pcoffset;  // 0x04
    long cinfo_ref;                // 0x08
} ex_catchblock;

typedef struct ex_activecatchblock {
    long cinfo_ref;  // 0x00
} ex_activecatchblock;

typedef struct ActionIterator {
    ExceptionInfo info;    // 0x00
    ThrowContext context;  // 0x18
} ActionIterator;

typedef struct ex_specification {
    unsigned long specs;     // 0x00
    unsigned long pcoffset;  // 0x04
    long cinfo_ref;          // 0x08
    char *spec;              // 0x0c
} ex_specification;

#define DTORCALL_COMPLETE(dtor, objptr) (((void (*)(void *, short))(dtor))((objptr), -1))

extern "C" {

int __FindExceptionTable(ExceptionInfo *info, char *retaddr);
void _u32_div_f(void);
char *DecodeSignedNumber(char *p, long *result);
char *DecodeUnsignedNumber(char *p, unsigned long *result);
void _Z12BinarySearchP19ExceptionTableIndexmPc(void);
void FindExceptionRecord(char *returnaddr, ExceptionInfo *info);
void _Z13CurrentActionPK14ActionIterator(void);
exaction_type NextAction(ActionIterator *iter);
void _Z11UnwindStackP12ThrowContextP13ExceptionInfoPc(void);
CatchInfo *FindMostRecentException(ThrowContext *context, ExceptionInfo *info);
int IsInSpecification(char *extype, ex_specification *spec);
void _Z16HandleUnexpectedP12ThrowContextP13ExceptionInfoP16ex_specificationPc(void);
char *FindExceptionHandler(ThrowContext *context, ExceptionInfo *info, long *result_offset);
void _Z14SetupCatchInfoP12ThrowContextll(void);
void _ZSt9terminatev(void);
int __throw_catch_compare(char *throwtype, char *catchtype, long *offset_result);
char *PopStackFrame(ThrowContext *context, ExceptionInfo *info);
void SetupFrameInfo(ThrowContext *context, ExceptionInfo *info);
char *SkipFrameInfo(char *p);
void TransferToHandler(ThrowContext *context, ExceptionInfo *info, char *address);

}  // extern "C"

namespace std {
void terminate();
}

void UnwindStack(ThrowContext *context, ExceptionInfo *info, char *catcher);
void HandleUnexpected(ThrowContext *context, ExceptionInfo *info, ex_specification *unexp, char *unexp_id);
void SetupCatchInfo(ThrowContext *context, long cinfo_ref, long result_offset);

extern "C" {

// 0x02145eec
char *DecodeSignedNumber(char *p, long *result) {
    long v;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    v = *(signed char *)p;
    if (!(v & 1)) {
        *result = v >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(v & 2)) {
        *result = ((v >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(v & 4)) {
        *result = ((v >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    b3 = p[3];
    *result = ((v >> 3) << 24) | (b1 << 16) | (b2 << 8) | b3;
    return p + 4;
}

// 0x02145f78
char *DecodeUnsignedNumber(char *p, unsigned long *result) {
    unsigned long v;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    v = *(unsigned char *)p;
    if (!(v & 1)) {
        *result = v >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(v & 2)) {
        *result = ((v >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(v & 4)) {
        *result = ((v >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    b3 = p[3];
    *result = ((v >> 3) << 24) | (b1 << 16) | (b2 << 8) | b3;
    return p + 4;
}

}  // extern "C"

// 0x02146004
ExceptionTableIndex *BinarySearch(ExceptionTableIndex *table, unsigned long tablesize, char *return_address) {
    ExceptionTableIndex *p;
    char *function_start;
    long i;
    long j;
    long k;

    for (i = 0, j = tablesize - 1; i <= j;) {
        k = (i + j) >> 1;
        p = &table[k];
        function_start = p->functionstart;
        if (return_address < function_start) {
            j = k - 1;
            continue;
        }
        if (return_address > function_start + (p->functionsize & ~1)) {
            i = k + 1;
            continue;
        }
        return p;
    }
    return 0;
}

extern "C" {

// 0x02146068
void FindExceptionRecord(char *returnaddr, ExceptionInfo *info) {
    ExceptionTableIndex *exceptionindex;
    unsigned long returnoffset;
    unsigned long range_start;
    unsigned long range_size;
    unsigned long action_offset;
    unsigned long offset;
    char *p;

    info->exceptionrecord = 0;
    info->action_pointer = 0;
    if (!__FindExceptionTable(info, returnaddr)) {
        return;
    }
    exceptionindex = BinarySearch(info->exception_table_start,
                                  info->exception_table_end - info->exception_table_start, returnaddr);
    if (exceptionindex == 0) {
        return;
    }
    info->exceptionrecord = (exceptionindex->functionsize & 1) ? (char *)&exceptionindex->exceptionrecord
                                                                : exceptionindex->exceptionrecord;
    info->functionstart = exceptionindex->functionstart;
    returnoffset = returnaddr - exceptionindex->functionstart;
    p = SkipFrameInfo(info->exceptionrecord);
    for (offset = 0;;) {
        p = DecodeUnsignedNumber(p, &range_start);
        if (range_start == 0) {
            return;
        }
        p = DecodeUnsignedNumber(p, &range_size);
        p = DecodeUnsignedNumber(p, &action_offset);
        offset += range_start;
        if (returnoffset < offset) {
            return;
        }
        offset += range_size;
        if (returnoffset <= offset) {
            break;
        }
    }
    info->action_pointer = info->exceptionrecord + action_offset;
}

}  // extern "C"

// 0x02146170
exaction_type CurrentAction(const ActionIterator *iter) {
    int action;

    if (iter->info.action_pointer != 0) {
        action = *(exaction_type *)iter->info.action_pointer & EXACTION_MASK;
    } else {
        action = EXACTION_ENDOFLIST;
    }
    return action;
}

extern "C" {

// 0x0214618c
exaction_type NextAction(ActionIterator *iter) {
    // decoded action fields, declared in stack order (all address-taken)
    long dl_local;
    long dlc_local;
    long dlc_cond;
    long dlp_pointer;
    unsigned long dla_element_size;
    unsigned long dla_elements;
    long dla_localarray;
    long db_offset;
    long db_objectptr;
    long dm_offset;
    long dm_objectptr;
    long dmc_offset;
    long dmc_objectptr;
    long dmc_cond;
    unsigned long dma_element_size;
    unsigned long dma_elements;
    long dma_offset;
    long dma_objectptr;
    long dp_objectptr;
    long dpc_objectptr;
    long dpc_cond;
    long cb_cinfo_ref;
    unsigned long cb_pcoffset;
    long acb_cinfo_ref;
    long spec_cinfo_ref;
    unsigned long spec_pcoffset;
    unsigned long spec_specs;
    unsigned long a16_ptr;
    long a16_c;
    long a16_b;
    long a16_a;
    long a17_d;
    long a17_c;
    long a17_b;
    long a17_a;
    unsigned long a18_c;
    long a18_b;
    long a18_a;
    long a19_a;
    long branch_offset;
    char *p;
    unsigned char *q;
    exaction_type action;

    for (;;) {
        if (iter->info.action_pointer == 0 || (*(exaction_type *)iter->info.action_pointer & EXACTION_ENDBIT)) {
            FindExceptionRecord(PopStackFrame(&iter->context, &iter->info), &iter->info);
            if (iter->info.exceptionrecord == 0) {
                return 0xff;
            }
            SetupFrameInfo(&iter->context, &iter->info);
            if (iter->info.action_pointer != 0) {
                break;
            }
            continue;
        } else {
            p = iter->info.action_pointer;
            switch (*(exaction_type *)p & EXACTION_MASK) {
            case 2:
                p = DecodeSignedNumber(p + 1, &dl_local);
                iter->info.action_pointer = p + 4;
                break;
            case 3:
                p = DecodeSignedNumber(p + 1, &dlc_cond);
                p = DecodeSignedNumber(p, &dlc_local);
                iter->info.action_pointer = p + 4;
                break;
            case 4:
                p = DecodeSignedNumber(p + 1, &dlp_pointer);
                iter->info.action_pointer = p + 4;
                break;
            case 5:
                p = DecodeSignedNumber(p + 1, &dla_localarray);
                p = DecodeUnsignedNumber(p, &dla_elements);
                p = DecodeUnsignedNumber(p, &dla_element_size);
                iter->info.action_pointer = p + 4;
                break;
            case 6:
                p = DecodeSignedNumber(p + 1, &db_objectptr);
                p = DecodeSignedNumber(p, &db_offset);
                iter->info.action_pointer = p + 4;
                break;
            case 7:
                p = DecodeSignedNumber(p + 1, &dm_objectptr);
                p = DecodeSignedNumber(p, &dm_offset);
                iter->info.action_pointer = p + 4;
                break;
            case 8:
                p = DecodeSignedNumber(p + 1, &dmc_cond);
                p = DecodeSignedNumber(p, &dmc_objectptr);
                p = DecodeSignedNumber(p, &dmc_offset);
                iter->info.action_pointer = p + 4;
                break;
            case 9:
                p = DecodeSignedNumber(p + 1, &dma_objectptr);
                p = DecodeSignedNumber(p, &dma_offset);
                p = DecodeUnsignedNumber(p, &dma_elements);
                p = DecodeUnsignedNumber(p, &dma_element_size);
                iter->info.action_pointer = p + 4;
                break;
            case 10:
                p = DecodeSignedNumber(p + 1, &dp_objectptr);
                iter->info.action_pointer = p + 4;
                break;
            case 11:
                p = DecodeSignedNumber(p + 1, &dpc_cond);
                p = DecodeSignedNumber(p, &dpc_objectptr);
                iter->info.action_pointer = p + 4;
                break;
            case 12:
                p = DecodeUnsignedNumber(p + 5, &cb_pcoffset);
                p = DecodeSignedNumber(p, &cb_cinfo_ref);
                iter->info.action_pointer = p;
                break;
            case 13:
                p = DecodeSignedNumber(p + 1, &acb_cinfo_ref);
                iter->info.action_pointer = p;
                break;
            case 15:
                p = DecodeUnsignedNumber(p + 1, &spec_specs);
                p = DecodeUnsignedNumber(p, &spec_pcoffset);
                p = DecodeSignedNumber(p, &spec_cinfo_ref);
                iter->info.action_pointer = p + spec_specs * 4;
                break;
            case 16:
                p = DecodeSignedNumber(p + 1, &a16_a);
                p = DecodeSignedNumber(p, &a16_b);
                q = (unsigned char *)p;
                *(unsigned long *)&a16_ptr = q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24);
                p = DecodeSignedNumber(p + 4, &a16_c);
                iter->info.action_pointer = p + 4;
                break;
            case 17:
                p = DecodeSignedNumber(p + 1, &a17_a);
                p = DecodeSignedNumber(p, &a17_c);
                p = DecodeSignedNumber(p + 1, &a17_b);
                p = DecodeSignedNumber(p, &a17_d);
                iter->info.action_pointer = p + 4;
                break;
            case 18:
                p = DecodeSignedNumber(p + 1, &a18_a);
                p = DecodeSignedNumber(p + 1, &a18_b);
                p = DecodeUnsignedNumber(p, &a18_c);
                iter->info.action_pointer = p + 4;
                break;
            case 19:
                p = DecodeSignedNumber(p + 1, &a19_a);
                iter->info.action_pointer = p;
                break;
            default:
                return 0xff;
            }
        }
        break;
    }
    while ((action = *(exaction_type *)iter->info.action_pointer & EXACTION_MASK) == EXACTION_BRANCH) {
        DecodeSignedNumber(iter->info.action_pointer + 1, &branch_offset);
        iter->info.action_pointer += branch_offset;
    }
    return action;
}

}  // extern "C"

// 0x02146514
asm void UnwindStack(ThrowContext *context, ExceptionInfo *info, char *catcher) {
    nofralloc
    dcd 0xe92d4ff0  // push {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    dcd 0xe24dd0a4  // sub sp, sp, #0xa4
    dcd 0xe1a09000  // mov sb, r0
    dcd 0xe1a08001  // mov r8, r1
    dcd 0xe58d2000  // str r2, [sp]
    dcd 0xe5982008  // ldr r2, [r8, #8]
    dcd 0xe3520000  // cmp r2, #0
    dcd 0x1a00000e  // bne #0x2146570
    dcd 0xe1a00009  // mov r0, sb
    dcd 0xe1a01008  // mov r1, r8
    bl PopStackFrame
    dcd 0xe1a01008  // mov r1, r8
    bl FindExceptionRecord
    dcd 0xe5980004  // ldr r0, [r8, #4]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000000  // bne #0x2146558
    bl _ZSt9terminatev
    dcd 0xe1a00009  // mov r0, sb
    dcd 0xe1a01008  // mov r1, r8
    bl SetupFrameInfo
    dcd 0xe5982008  // ldr r2, [r8, #8]
    dcd 0xe3520000  // cmp r2, #0
    dcd 0x0affffed  // beq #0x2146528
    dcd 0xe5d27000  // ldrb r7, [r2]
    dcd 0xe207001f  // and r0, r7, #0x1f
    dcd 0xe3500013  // cmp r0, #0x13
    dcd 0x908ff100  // addls pc, pc, r0, lsl #2
    dcd 0xea000208  // b #0x2146da8
    dcd 0xea000207  // b #0x2146da8
    dcd 0xea000011  // b #0x21465d4
    dcd 0xea000018  // b #0x21465f4
    dcd 0xea00002a  // b #0x2146640
    dcd 0xea000049  // b #0x21466c0
    dcd 0xea000060  // b #0x2146720
    dcd 0xea000080  // b #0x21467a4
    dcd 0xea00009b  // b #0x2146814
    dcd 0xea0000b6  // b #0x2146884
    dcd 0xea0000df  // b #0x214692c
    dcd 0xea00010b  // b #0x21469e0
    dcd 0xea000121  // b #0x2146a3c
    dcd 0xea000144  // b #0x2146acc
    dcd 0xea00014e  // b #0x2146af8
    dcd 0xea0001f9  // b #0x2146da8
    dcd 0xea00015f  // b #0x2146b44
    dcd 0xea00016d  // b #0x2146b80
    dcd 0xea000195  // b #0x2146c24
    dcd 0xea0001bf  // b #0x2146cd0
    dcd 0xea0001ef  // b #0x2146d94
    dcd 0xe28d10a0  // add r1, sp, #0xa0
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeSignedNumber
    dcd 0xe5981008  // ldr r1, [r8, #8]
    dcd 0xe59d00a0  // ldr r0, [sp, #0xa0]
    dcd 0xe0810000  // add r0, r1, r0
    dcd 0xe5880008  // str r0, [r8, #8]
    dcd 0xea0001ed  // b #0x2146dac
    dcd 0xe28d109c  // add r1, sp, #0x9c
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeSignedNumber
    dcd 0xe1a04000  // mov r4, r0
    dcd 0xe5d41000  // ldrb r1, [r4]
    dcd 0xe5d40001  // ldrb r0, [r4, #1]
    dcd 0xe5d42002  // ldrb r2, [r4, #2]
    dcd 0xe5d43003  // ldrb r3, [r4, #3]
    dcd 0xe1810400  // orr r0, r1, r0, lsl #8
    dcd 0xe1800802  // orr r0, r0, r2, lsl #16
    dcd 0xe5995018  // ldr r5, [sb, #0x18]
    dcd 0xe59d109c  // ldr r1, [sp, #0x9c]
    dcd 0xe1802c03  // orr r2, r0, r3, lsl #24
    dcd 0xe0850001  // add r0, r5, r1
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe12fff32  // blx r2
    dcd 0xe2840004  // add r0, r4, #4
    dcd 0xe5880008  // str r0, [r8, #8]
    dcd 0xea0001da  // b #0x2146dac
    dcd 0xe28d1094  // add r1, sp, #0x94
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074040  // and r4, r7, #0x40
    bl DecodeSignedNumber
    dcd 0xe28d1098  // add r1, sp, #0x98
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0094  // ldreq r0, [sp, #0x94]
    dcd 0x07d10000  // ldrbeq r0, [r1, r0]
    dcd 0x0a000003  // beq #0x214669c
    dcd 0xe59d0094  // ldr r0, [sp, #0x94]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe20000ff  // and r0, r0, #0xff
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000004  // beq #0x21466b8
    dcd 0xe5993018  // ldr r3, [sb, #0x18]
    dcd 0xe59d0098  // ldr r0, [sp, #0x98]
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe0830000  // add r0, r3, r0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea0001ba  // b #0x2146dac
    dcd 0xe28d1090  // add r1, sp, #0x90
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0090  // ldreq r0, [sp, #0x90]
    dcd 0x07910000  // ldreq r0, [r1, r0]
    dcd 0x0a000002  // beq #0x2146710
    dcd 0xe59d0090  // ldr r0, [sp, #0x90]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea0001a2  // b #0x2146dac
    dcd 0xe28d1084  // add r1, sp, #0x84
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeSignedNumber
    dcd 0xe28d1088  // add r1, sp, #0x88
    bl DecodeUnsignedNumber
    dcd 0xe28d108c  // add r1, sp, #0x8c
    bl DecodeUnsignedNumber
    dcd 0xe5993018  // ldr r3, [sb, #0x18]
    dcd 0xe59d2084  // ldr r2, [sp, #0x84]
    dcd 0xe59d6088  // ldr r6, [sp, #0x88]
    dcd 0xe5d05000  // ldrb r5, [r0]
    dcd 0xe5d04001  // ldrb r4, [r0, #1]
    dcd 0xe59d108c  // ldr r1, [sp, #0x8c]
    dcd 0xe0832002  // add r2, r3, r2
    dcd 0xe5d0a002  // ldrb sl, [r0, #2]
    dcd 0xe1853404  // orr r3, r5, r4, lsl #8
    dcd 0xe0242196  // mla r4, r6, r1, r2
    dcd 0xe5d02003  // ldrb r2, [r0, #3]
    dcd 0xe183180a  // orr r1, r3, sl, lsl #16
    dcd 0xe3560000  // cmp r6, #0
    dcd 0xe1815c02  // orr r5, r1, r2, lsl #24
    dcd 0xe280b004  // add fp, r0, #4
    dcd 0x0a000007  // beq #0x214679c
    dcd 0xe3e0a000  // mvn sl, #0
    dcd 0xe59d008c  // ldr r0, [sp, #0x8c]
    dcd 0xe1a0100a  // mov r1, sl
    dcd 0xe0444000  // sub r4, r4, r0
    dcd 0xe1a00004  // mov r0, r4
    dcd 0xe12fff35  // blx r5
    dcd 0xe2566001  // subs r6, r6, #1
    dcd 0x1afffff8  // bne #0x2146780
    dcd 0xe588b008  // str fp, [r8, #8]
    dcd 0xea000181  // b #0x2146dac
    dcd 0xe28d107c  // add r1, sp, #0x7c
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1080  // add r1, sp, #0x80
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d007c  // ldreq r0, [sp, #0x7c]
    dcd 0x07913000  // ldreq r3, [r1, r0]
    dcd 0x0a000002  // beq #0x21467fc
    dcd 0xe59d007c  // ldr r0, [sp, #0x7c]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590301c  // ldr r3, [r0, #0x1c]
    dcd 0xe59d0080  // ldr r0, [sp, #0x80]
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe0830000  // add r0, r3, r0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea000165  // b #0x2146dac
    dcd 0xe28d1074  // add r1, sp, #0x74
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1078  // add r1, sp, #0x78
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0074  // ldreq r0, [sp, #0x74]
    dcd 0x07913000  // ldreq r3, [r1, r0]
    dcd 0x0a000002  // beq #0x214686c
    dcd 0xe59d0074  // ldr r0, [sp, #0x74]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590301c  // ldr r3, [r0, #0x1c]
    dcd 0xe59d0078  // ldr r0, [sp, #0x78]
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe0830000  // add r0, r3, r0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea000149  // b #0x2146dac
    dcd 0xe28d1068  // add r1, sp, #0x68
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d106c  // add r1, sp, #0x6c
    bl DecodeSignedNumber
    dcd 0xe28d1070  // add r1, sp, #0x70
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe3170040  // tst r7, #0x40
    dcd 0xe2805004  // add r5, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0068  // ldreq r0, [sp, #0x68]
    dcd 0x019100f0  // ldrsheq r0, [r1, r0]
    dcd 0x0a000004  // beq #0x21468ec
    dcd 0xe59d0068  // ldr r0, [sp, #0x68]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe1a00800  // lsl r0, r0, #0x10
    dcd 0xe1a00840  // asr r0, r0, #0x10
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a00000b  // beq #0x2146924
    dcd 0xe3540000  // cmp r4, #0
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d006c  // ldreq r0, [sp, #0x6c]
    dcd 0x07913000  // ldreq r3, [r1, r0]
    dcd 0x0a000002  // beq #0x2146914
    dcd 0xe59d006c  // ldr r0, [sp, #0x6c]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590301c  // ldr r3, [r0, #0x1c]
    dcd 0xe59d0070  // ldr r0, [sp, #0x70]
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe0830000  // add r0, r3, r0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5885008  // str r5, [r8, #8]
    dcd 0xea00011f  // b #0x2146dac
    dcd 0xe28d1058  // add r1, sp, #0x58
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d105c  // add r1, sp, #0x5c
    bl DecodeSignedNumber
    dcd 0xe28d1060  // add r1, sp, #0x60
    bl DecodeUnsignedNumber
    dcd 0xe28d1064  // add r1, sp, #0x64
    bl DecodeUnsignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1815c05  // orr r5, r1, r5, lsl #24
    dcd 0xe280b004  // add fp, r0, #4
    dcd 0x0a000004  // beq #0x2146990
    dcd 0xe59d1058  // ldr r1, [sp, #0x58]
    dcd 0xe59d005c  // ldr r0, [sp, #0x5c]
    dcd 0xe0891101  // add r1, sb, r1, lsl #2
    dcd 0xe591101c  // ldr r1, [r1, #0x1c]
    dcd 0xea000003  // b #0x21469a0
    dcd 0xe5992018  // ldr r2, [sb, #0x18]
    dcd 0xe59d1058  // ldr r1, [sp, #0x58]
    dcd 0xe59d005c  // ldr r0, [sp, #0x5c]
    dcd 0xe7921001  // ldr r1, [r2, r1]
    dcd 0xe0814000  // add r4, r1, r0
    dcd 0xe59d6060  // ldr r6, [sp, #0x60]
    dcd 0xe59d0064  // ldr r0, [sp, #0x64]
    dcd 0xe3560000  // cmp r6, #0
    dcd 0xe0244096  // mla r4, r6, r0, r4
    dcd 0x0a000007  // beq #0x21469d8
    dcd 0xe3e0a000  // mvn sl, #0
    dcd 0xe59d0064  // ldr r0, [sp, #0x64]
    dcd 0xe1a0100a  // mov r1, sl
    dcd 0xe0444000  // sub r4, r4, r0
    dcd 0xe1a00004  // mov r0, r4
    dcd 0xe12fff35  // blx r5
    dcd 0xe2566001  // subs r6, r6, #1
    dcd 0x1afffff8  // bne #0x21469bc
    dcd 0xe588b008  // str fp, [r8, #8]
    dcd 0xea0000f2  // b #0x2146dac
    dcd 0xe28d1054  // add r1, sp, #0x54
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0054  // ldreq r0, [sp, #0x54]
    dcd 0x07910000  // ldreq r0, [r1, r0]
    dcd 0x0a000002  // beq #0x2146a30
    dcd 0xe59d0054  // ldr r0, [sp, #0x54]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea0000db  // b #0x2146dac
    dcd 0xe28d104c  // add r1, sp, #0x4c
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1050  // add r1, sp, #0x50
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3170040  // tst r7, #0x40
    dcd 0xe1811c05  // orr r1, r1, r5, lsl #24
    dcd 0xe2805004  // add r5, r0, #4
    dcd 0x05992018  // ldreq r2, [sb, #0x18]
    dcd 0x059d004c  // ldreq r0, [sp, #0x4c]
    dcd 0x07d20000  // ldrbeq r0, [r2, r0]
    dcd 0x0a000003  // beq #0x2146a98
    dcd 0xe59d004c  // ldr r0, [sp, #0x4c]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe20000ff  // and r0, r0, #0xff
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000008  // beq #0x2146ac4
    dcd 0xe3540000  // cmp r4, #0
    dcd 0x05992018  // ldreq r2, [sb, #0x18]
    dcd 0x059d0050  // ldreq r0, [sp, #0x50]
    dcd 0x07920000  // ldreq r0, [r2, r0]
    dcd 0x0a000002  // beq #0x2146ac0
    dcd 0xe59d0050  // ldr r0, [sp, #0x50]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe12fff31  // blx r1
    dcd 0xe5885008  // str r5, [r8, #8]
    dcd 0xea0000b7  // b #0x2146dac
    dcd 0xe59d0000  // ldr r0, [sp]
    dcd 0xe1500002  // cmp r0, r2
    dcd 0x028dd0a4  // addeq sp, sp, #0xa4
    dcd 0x08bd8ff0  // popeq {r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe28d1044  // add r1, sp, #0x44
    dcd 0xe2820005  // add r0, r2, #5
    bl DecodeUnsignedNumber
    dcd 0xe28d1048  // add r1, sp, #0x48
    bl DecodeSignedNumber
    dcd 0xe5880008  // str r0, [r8, #8]
    dcd 0xea0000ac  // b #0x2146dac
    dcd 0xe28d1040  // add r1, sp, #0x40
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeSignedNumber
    dcd 0xe5992018  // ldr r2, [sb, #0x18]
    dcd 0xe59d1040  // ldr r1, [sp, #0x40]
    dcd 0xe1a04000  // mov r4, r0
    dcd 0xe0820001  // add r0, r2, r1
    dcd 0xe5902008  // ldr r2, [r0, #8]
    dcd 0xe3520000  // cmp r2, #0
    dcd 0x0a000006  // beq #0x2146b3c
    dcd 0xe5900000  // ldr r0, [r0]
    dcd 0xe5991004  // ldr r1, [sb, #4]
    dcd 0xe1510000  // cmp r1, r0
    dcd 0x05892008  // streq r2, [sb, #8]
    dcd 0x0a000001  // beq #0x2146b3c
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea000099  // b #0x2146dac
    dcd 0xe59d0000  // ldr r0, [sp]
    dcd 0xe1500002  // cmp r0, r2
    dcd 0x028dd0a4  // addeq sp, sp, #0xa4
    dcd 0x08bd8ff0  // popeq {r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe28d1034  // add r1, sp, #0x34
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeUnsignedNumber
    dcd 0xe28d1038  // add r1, sp, #0x38
    bl DecodeUnsignedNumber
    dcd 0xe28d103c  // add r1, sp, #0x3c
    bl DecodeSignedNumber
    dcd 0xe59d1034  // ldr r1, [sp, #0x34]
    dcd 0xe0800101  // add r0, r0, r1, lsl #2
    dcd 0xe5880008  // str r0, [r8, #8]
    dcd 0xea00008a  // b #0x2146dac
    dcd 0xe28d1024  // add r1, sp, #0x24
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1028  // add r1, sp, #0x28
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe28d102c  // add r1, sp, #0x2c
    dcd 0xe2800004  // add r0, r0, #4
    dcd 0xe58d2030  // str r2, [sp, #0x30]
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1812c05  // orr r2, r1, r5, lsl #24
    dcd 0xe2804004  // add r4, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0024  // ldreq r0, [sp, #0x24]
    dcd 0x07915000  // ldreq r5, [r1, r0]
    dcd 0x0a000002  // beq #0x2146c04
    dcd 0xe59d0024  // ldr r0, [sp, #0x24]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590501c  // ldr r5, [r0, #0x1c]
    dcd 0xe59d0028  // ldr r0, [sp, #0x28]
    dcd 0xe59d3030  // ldr r3, [sp, #0x30]
    dcd 0xe59d102c  // ldr r1, [sp, #0x2c]
    dcd 0xe0850000  // add r0, r5, r0
    dcd 0xe0831001  // add r1, r3, r1
    dcd 0xe12fff32  // blx r2
    dcd 0xe5884008  // str r4, [r8, #8]
    dcd 0xea000061  // b #0x2146dac
    dcd 0xe28d1014  // add r1, sp, #0x14
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2075020  // and r5, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d101c  // add r1, sp, #0x1c
    bl DecodeSignedNumber
    dcd 0xe4d02001  // ldrb r2, [r0], #1
    dcd 0xe28d1018  // add r1, sp, #0x18
    dcd 0xe2024020  // and r4, r2, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1020  // add r1, sp, #0x20
    bl DecodeSignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d06003  // ldrb r6, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3550000  // cmp r5, #0
    dcd 0xe1812c06  // orr r2, r1, r6, lsl #24
    dcd 0xe2805004  // add r5, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0014  // ldreq r0, [sp, #0x14]
    dcd 0x07910000  // ldreq r0, [r1, r0]
    dcd 0x0a000002  // beq #0x2146c94
    dcd 0xe59d0014  // ldr r0, [sp, #0x14]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe3540000  // cmp r4, #0
    dcd 0x05993018  // ldreq r3, [sb, #0x18]
    dcd 0x059d1018  // ldreq r1, [sp, #0x18]
    dcd 0x07934001  // ldreq r4, [r3, r1]
    dcd 0x0a000002  // beq #0x2146cb4
    dcd 0xe59d1018  // ldr r1, [sp, #0x18]
    dcd 0xe0891101  // add r1, sb, r1, lsl #2
    dcd 0xe591401c  // ldr r4, [r1, #0x1c]
    dcd 0xe59d301c  // ldr r3, [sp, #0x1c]
    dcd 0xe59d1020  // ldr r1, [sp, #0x20]
    dcd 0xe0800003  // add r0, r0, r3
    dcd 0xe0841001  // add r1, r4, r1
    dcd 0xe12fff32  // blx r2
    dcd 0xe5885008  // str r5, [r8, #8]
    dcd 0xea000036  // b #0x2146dac
    dcd 0xe28d1008  // add r1, sp, #8
    dcd 0xe2820001  // add r0, r2, #1
    dcd 0xe2074020  // and r4, r7, #0x20
    bl DecodeSignedNumber
    dcd 0xe4d02001  // ldrb r2, [r0], #1
    dcd 0xe28d100c  // add r1, sp, #0xc
    dcd 0xe2026020  // and r6, r2, #0x20
    bl DecodeSignedNumber
    dcd 0xe28d1010  // add r1, sp, #0x10
    bl DecodeUnsignedNumber
    dcd 0xe5d02000  // ldrb r2, [r0]
    dcd 0xe5d01001  // ldrb r1, [r0, #1]
    dcd 0xe5d03002  // ldrb r3, [r0, #2]
    dcd 0xe5d05003  // ldrb r5, [r0, #3]
    dcd 0xe1821401  // orr r1, r2, r1, lsl #8
    dcd 0xe1811803  // orr r1, r1, r3, lsl #16
    dcd 0xe3540000  // cmp r4, #0
    dcd 0xe1815c05  // orr r5, r1, r5, lsl #24
    dcd 0xe280b004  // add fp, r0, #4
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d0008  // ldreq r0, [sp, #8]
    dcd 0x07914000  // ldreq r4, [r1, r0]
    dcd 0x0a000002  // beq #0x2146d38
    dcd 0xe59d0008  // ldr r0, [sp, #8]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590401c  // ldr r4, [r0, #0x1c]
    dcd 0xe3560000  // cmp r6, #0
    dcd 0x05991018  // ldreq r1, [sb, #0x18]
    dcd 0x059d000c  // ldreq r0, [sp, #0xc]
    dcd 0x07910000  // ldreq r0, [r1, r0]
    dcd 0x0a000002  // beq #0x2146d58
    dcd 0xe59d000c  // ldr r0, [sp, #0xc]
    dcd 0xe0890100  // add r0, sb, r0, lsl #2
    dcd 0xe590001c  // ldr r0, [r0, #0x1c]
    dcd 0xe59d1010  // ldr r1, [sp, #0x10]
    dcd 0xe0844000  // add r4, r4, r0
    bl _u32_div_f
    dcd 0xe1b06000  // movs r6, r0
    dcd 0x0a000007  // beq #0x2146d8c
    dcd 0xe3e0a000  // mvn sl, #0
    dcd 0xe59d0010  // ldr r0, [sp, #0x10]
    dcd 0xe1a0100a  // mov r1, sl
    dcd 0xe0444000  // sub r4, r4, r0
    dcd 0xe1a00004  // mov r0, r4
    dcd 0xe12fff35  // blx r5
    dcd 0xe2566001  // subs r6, r6, #1
    dcd 0x1afffff8  // bne #0x2146d70
    dcd 0xe588b008  // str fp, [r8, #8]
    dcd 0xea000005  // b #0x2146dac
    dcd 0xe28d1004  // add r1, sp, #4
    dcd 0xe2820001  // add r0, r2, #1
    bl DecodeSignedNumber
    dcd 0xe5880008  // str r0, [r8, #8]
    dcd 0xea000000  // b #0x2146dac
    bl _ZSt9terminatev
    dcd 0xe3170080  // tst r7, #0x80
    dcd 0x13a00000  // movne r0, #0
    dcd 0x15880008  // strne r0, [r8, #8]
    dcd 0xeafffdda  // b #0x2146528
    dcd 0xe28dd0a4  // add sp, sp, #0xa4
    dcd 0xe8bd8ff0  // pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}
}

/* Draft [EX h-EXB, FX h-FXC]: 94.6 %, 30 lines, same size. Every remaining line is one register: the
   action pointer (CSE temp of info->action_pointer) is r0 and the switch index r1, ROM r2 / r0
   (`add r0, r2, #1` in every case). RA dump: the pointer interferes with the 11 per-case flag temps
   (`and rX, r7, #0x20/0x40` is selected and pass-1 scheduled before `add r0, p, #1`), so its degree stays
   >= 14 and it is coloured before the index; `sim.py --cut` of those 11 edges gives exactly the ROM
   (index r0, pointer r2). Found by FXC: CodeWarrior's `#pragma exception_terminate` (exceptions on) for the
   whole body puts a pass-1 block boundary after every call (fixes the `cmp flag, #0` placement after the
   decoder calls), `char *ptr; void *dtor; unsigned long n;` in cases 5/9/18, case 18's ptr as if/else with
   a redundant second assignment in the register arm, case 9's offset added in both arms of an if/else. */
#if 0
#pragma exceptions on
void UnwindStack(ThrowContext *context, ExceptionInfo *info, char *catcher) {
#pragma exception_terminate
    // decoded action fields, declared in stack order (all address-taken)
    long branch_offset;
    long dl_local;
    long dlc_local;
    long dlc_cond;
    long dlp_pointer;
    unsigned long dla_element_size;
    unsigned long dla_elements;
    long dla_localarray;
    long db_offset;
    long db_objectptr;
    long dm_offset;
    long dm_objectptr;
    long dmc_offset;
    long dmc_objectptr;
    long dmc_cond;
    unsigned long dma_element_size;
    unsigned long dma_elements;
    long dma_offset;
    long dma_objectptr;
    long dp_objectptr;
    long dpc_objectptr;
    long dpc_cond;
    long cb_cinfo_ref;
    unsigned long cb_pcoffset;
    long acb_cinfo_ref;
    long spec_cinfo_ref;
    unsigned long spec_pcoffset;
    unsigned long spec_specs;
    unsigned long a16_ptr;
    long a16_c;
    long a16_b;
    long a16_a;
    long a17_d;
    long a17_c;
    long a17_b;
    long a17_a;
    unsigned long a18_c;
    long a18_b;
    long a18_a;
    long a19_a;
    char *p;
    unsigned char *q;
    exaction_type action;
    char *next;
    int reg;
    int reg2;

    for (;;) {
        if (info->action_pointer == 0) {
            FindExceptionRecord(PopStackFrame(context, info), info);
            if (info->exceptionrecord == 0) {
                std::terminate();
            }
            SetupFrameInfo(context, info);
            if (info->action_pointer == 0) {
                continue;
            }
        }
        p = info->action_pointer;
        action = *(exaction_type *)p;
        switch (action & EXACTION_MASK) {
        case EXACTION_BRANCH:
            DecodeSignedNumber(p + 1, &branch_offset);
            info->action_pointer = info->action_pointer + branch_offset;
            break;
        case 2: {
            void *dtor;
            p = DecodeSignedNumber(p + 1, &dl_local);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            DTORCALL_COMPLETE(dtor, context->FP + dl_local);
            info->action_pointer = p + 4;
            break;
        }
        case 3: {
            void *dtor;
            reg = action & 0x40;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dlc_cond);
            p = DecodeSignedNumber(p, &dlc_local);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if (reg ? (unsigned char)context->frame.regs[dlc_cond] : *(unsigned char *)(context->FP + dlc_cond)) {
                DTORCALL_COMPLETE(dtor, context->FP + dlc_local);
            }
            info->action_pointer = next;
            break;
        }
        case 4: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dlp_pointer);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            DTORCALL_COMPLETE(dtor, reg ? (void *)context->frame.regs[dlp_pointer]
                                        : *(void **)(context->FP + dlp_pointer));
            info->action_pointer = next;
            break;
        }
        case 5: {
            char *ptr;
            void *dtor;
            unsigned long n;
            p = DecodeSignedNumber(p + 1, &dla_localarray);
            p = DecodeUnsignedNumber(p, &dla_elements);
            p = DecodeUnsignedNumber(p, &dla_element_size);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ptr = context->FP + dla_localarray;
            n = dla_elements;
            for (ptr += n * dla_element_size; n != 0; n--) {
                ptr -= dla_element_size;
                DTORCALL_COMPLETE(dtor, ptr);
            }
            info->action_pointer = next;
            break;
        }
        case 6: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &db_objectptr);
            p = DecodeSignedNumber(p, &db_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ((void (*)(void *, short))dtor)((reg ? (char *)context->frame.regs[db_objectptr]
                                                 : *(char **)(context->FP + db_objectptr)) + db_offset, 0);
            info->action_pointer = next;
            break;
        }
        case 7: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dm_objectptr);
            p = DecodeSignedNumber(p, &dm_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            DTORCALL_COMPLETE(dtor, (reg ? (char *)context->frame.regs[dm_objectptr]
                                         : *(char **)(context->FP + dm_objectptr)) + dm_offset);
            info->action_pointer = next;
            break;
        }
        case 8: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dmc_cond);
            p = DecodeSignedNumber(p, &dmc_objectptr);
            p = DecodeSignedNumber(p, &dmc_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if ((action & 0x40) ? (short)context->frame.regs[dmc_cond] : *(short *)(context->FP + dmc_cond)) {
                DTORCALL_COMPLETE(dtor, (reg ? (char *)context->frame.regs[dmc_objectptr]
                                             : *(char **)(context->FP + dmc_objectptr)) + dmc_offset);
            }
            info->action_pointer = next;
            break;
        }
        case 9: {
            char *ptr;
            void *dtor;
            unsigned long n;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dma_objectptr);
            p = DecodeSignedNumber(p, &dma_offset);
            p = DecodeUnsignedNumber(p, &dma_elements);
            p = DecodeUnsignedNumber(p, &dma_element_size);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if (reg) {
                ptr = (char *)context->frame.regs[dma_objectptr] + dma_offset;
            } else {
                ptr = *(char **)(context->FP + dma_objectptr) + dma_offset;
            }
            n = dma_elements;
            for (ptr += n * dma_element_size; n != 0; n--) {
                ptr -= dma_element_size;
                DTORCALL_COMPLETE(dtor, ptr);
            }
            info->action_pointer = next;
            break;
        }
        case 10: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dp_objectptr);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ((void (*)(void *))dtor)(reg ? (void *)context->frame.regs[dp_objectptr]
                                         : *(void **)(context->FP + dp_objectptr));
            info->action_pointer = next;
            break;
        }
        case 11: {
            void *dtor;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &dpc_cond);
            p = DecodeSignedNumber(p, &dpc_objectptr);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if ((action & 0x40) ? (unsigned char)context->frame.regs[dpc_cond]
                                : *(unsigned char *)(context->FP + dpc_cond)) {
                ((void (*)(void *))dtor)(reg ? (void *)context->frame.regs[dpc_objectptr]
                                             : *(void **)(context->FP + dpc_objectptr));
            }
            info->action_pointer = next;
            break;
        }
        case 12:
            if (catcher == p) {
                return;
            }
            p = DecodeUnsignedNumber(p + 5, &cb_pcoffset);
            p = DecodeSignedNumber(p, &cb_cinfo_ref);
            info->action_pointer = p;
            break;
        case 13: {
            CatchInfo *catchinfo;
            p = DecodeSignedNumber(p + 1, &acb_cinfo_ref);
            catchinfo = (CatchInfo *)(context->FP + acb_cinfo_ref);
            if (catchinfo->dtor) {
                if (context->location == catchinfo->location) {
                    context->dtor = catchinfo->dtor;
                } else {
                    DTORCALL_COMPLETE(catchinfo->dtor, catchinfo->location);
                }
            }
            info->action_pointer = p;
            break;
        }
        case 15:
            if (catcher == p) {
                return;
            }
            p = DecodeUnsignedNumber(p + 1, &spec_specs);
            p = DecodeUnsignedNumber(p, &spec_pcoffset);
            p = DecodeSignedNumber(p, &spec_cinfo_ref);
            info->action_pointer = p + spec_specs * 4;
            break;
        case 16: {
            void *fn;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &a16_a);
            p = DecodeSignedNumber(p, &a16_b);
            q = (unsigned char *)p;
            *(unsigned long *)&a16_ptr = q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24);
            p = DecodeSignedNumber(p + 4, &a16_c);
            q = (unsigned char *)p;
            fn = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ((void (*)(void *, void *))fn)((reg ? (char *)context->frame.regs[a16_a]
                                                : *(char **)(context->FP + a16_a)) + a16_b,
                                           (char *)a16_ptr + a16_c);
            info->action_pointer = next;
            break;
        }
        case 17: {
            void *fn;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            char *o1;
            p = DecodeSignedNumber(p + 1, &a17_a);
            p = DecodeSignedNumber(p, &a17_c);
            reg2 = *(unsigned char *)p++ & 0x20;
            reg2 = (unsigned char)reg2;
            p = DecodeSignedNumber(p, &a17_b);
            p = DecodeSignedNumber(p, &a17_d);
            q = (unsigned char *)p;
            fn = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            o1 = reg ? (char *)context->frame.regs[a17_a] : *(char **)(context->FP + a17_a);
            ((void (*)(void *, void *))fn)(o1 + a17_c, (reg2 ? (char *)context->frame.regs[a17_b]
                                                              : *(char **)(context->FP + a17_b)) + a17_d);
            info->action_pointer = next;
            break;
        }
        case 18: {
            char *ptr;
            void *fn;
            long size;
            unsigned long n;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(p + 1, &a18_a);
            reg2 = *(unsigned char *)p++ & 0x20;
            reg2 = (unsigned char)reg2;
            p = DecodeSignedNumber(p, &a18_b);
            p = DecodeUnsignedNumber(p, &a18_c);
            q = (unsigned char *)p;
            fn = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if (reg) {
                ptr = (char *)context->frame.regs[a18_a];
                ptr = (char *)(long)ptr;
            } else {
                ptr = *(char **)(context->FP + a18_a);
            }
            size = reg2 ? context->frame.regs[a18_b] : *(long *)(context->FP + a18_b);
            ptr += size;
            for (n = size / a18_c; n != 0; n--) {
                ptr -= a18_c;
                DTORCALL_COMPLETE(fn, ptr);
            }
            info->action_pointer = next;
            break;
        }
        case 19:
            p = DecodeSignedNumber(p + 1, &a19_a);
            info->action_pointer = p;
            break;
        default:
            std::terminate();
        }
        if (action & EXACTION_ENDBIT) {
            info->action_pointer = 0;
        }
    }
#pragma exception_arm
}
#pragma exceptions reset
#endif

extern "C" {

// 0x02146dc4
CatchInfo *FindMostRecentException(ThrowContext *context, ExceptionInfo *info) {
    ActionIterator iter;
    ex_activecatchblock acb;
    CatchInfo *catchinfo;
    exaction_type action;

    // rethrow: find the innermost active catch block
    iter.info = *info;
    iter.context = *context;
    for (action = CurrentAction(&iter);; action = NextAction(&iter)) {
        switch (action) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 15:
        case 16:
        case 17:
        case 18:
            continue;
        case 13:
            break;
        default:
            return 0;
        }
        break;
    }
    DecodeSignedNumber(iter.info.action_pointer + 1, &acb.cinfo_ref);
    catchinfo = (CatchInfo *)(iter.context.FP + acb.cinfo_ref);
    context->throwtype = (char *)catchinfo->typeinfo;
    context->location = catchinfo->location;
    context->dtor = 0;
    context->catchinfo = catchinfo;
    return catchinfo;
}

// 0x02146f18
int IsInSpecification(char *extype, ex_specification *spec) {
    unsigned char *p;
    unsigned long i;
    char *catchtype;
    long offset;

    p = (unsigned char *)spec->spec;
    for (i = 0; i < spec->specs; i++, p += 4) {
        // unaligned pointer in the exception table
        *(unsigned long *)&catchtype = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
        if (__throw_catch_compare(extype, catchtype, &offset)) {
            return 1;
        }
    }
    return 0;
}

}  // extern "C"

// 0x02146f9c
/* CodeWarrior's ExceptionHandler.cp form: the unwinding call between `#pragma exception_terminate` and
   `#pragma exception_arm` (exceptions on) ends the pass-1 block after the call, so the argument copy
   `mov r2, r4` is scheduled before the parameter copies `mov r7, r0; mov r6, r1`. */
#pragma exceptions on
void HandleUnexpected(ThrowContext *context, ExceptionInfo *info, ex_specification *unexp, char *unexp_id) {
    CatchInfo *catchinfo;

#pragma exception_terminate
    UnwindStack(context, info, unexp_id);
#pragma exception_arm
    catchinfo = (CatchInfo *)(context->FP + unexp->cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    catchinfo->stacktop = unexp_id;
    TransferToHandler(context, info, info->functionstart + unexp->pcoffset);
}
#pragma exceptions reset

extern "C" {

// 0x02146ffc
char *FindExceptionHandler(ThrowContext *context, ExceptionInfo *info, long *result_offset) {
    ActionIterator iter;
    ex_catchblock catchblock;
    ex_specification spec;
    exaction_type action;
    unsigned char *p;
    char *q;

    iter.info = *info;
    iter.context = *context;
    for (action = CurrentAction(&iter);; action = NextAction(&iter)) {
        switch (action) {
        case 12:
            p = (unsigned char *)iter.info.action_pointer;
            *(unsigned long *)&catchblock.catch_type = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
            DecodeSignedNumber(DecodeUnsignedNumber((char *)p + 5, &catchblock.catch_pcoffset), &catchblock.cinfo_ref);
            // note: the branch sense here depends on the functions compiled before this one
            // (compiled alone, `if (!compare) continue; break;` is what matches)
            if (__throw_catch_compare(context->throwtype, catchblock.catch_type, result_offset)) {
                break;
            }
            continue;
        case 15:
            q = DecodeUnsignedNumber(iter.info.action_pointer + 1, &spec.specs);
            q = DecodeUnsignedNumber(q, &spec.pcoffset);
            spec.spec = DecodeSignedNumber(q, &spec.cinfo_ref);
            if (!IsInSpecification(context->throwtype, &spec)) {
                HandleUnexpected(context, info, &spec, iter.info.action_pointer);
            }
            continue;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 16:
        case 17:
        case 18:
        case 19:
            continue;
        default:
            std::terminate();
            break;
        }
        break;
    }
    return iter.info.action_pointer;
}

}  // extern "C"

// 0x021471d8
void SetupCatchInfo(ThrowContext *context, long cinfo_ref, long result_offset) {
    CatchInfo *catchinfo = (CatchInfo *)(context->FP + cinfo_ref);

    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    if (*(unsigned char *)context->throwtype == '*') {
        // pointer to class: catch a copy of the adjusted pointer
        catchinfo->sublocation = &catchinfo->pointercopy;
        catchinfo->pointercopy = *(long *)context->location + result_offset;
    } else {
        catchinfo->sublocation = (char *)context->location + result_offset;
    }
}

extern "C" {

// 0x02147234
void ThrowHandler(ThrowContext *context) {
    ExceptionInfo info;
    ex_catchblock catchblock;
    long offset;
    char *catchaction;
    unsigned char *p;

    FindExceptionRecord(context->returnaddr, &info);
    if (info.exceptionrecord == 0) {
        std::terminate();
    }
    SetupFrameInfo(context, &info);
    if (context->throwtype) {
        context->catchinfo = 0;
    } else {
        // rethrow
        if ((context->catchinfo = FindMostRecentException(context, &info)) == 0) {
            std::terminate();
        }
    }
    catchaction = FindExceptionHandler(context, &info, &offset);
    p = (unsigned char *)catchaction;
    // unaligned pointer in the exception table
    *(unsigned long *)&catchblock.catch_type = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
    DecodeSignedNumber(DecodeUnsignedNumber(catchaction + 5, &catchblock.catch_pcoffset), &catchblock.cinfo_ref);
    UnwindStack(context, &info, catchaction);
    SetupCatchInfo(context, catchblock.cinfo_ref, offset);
    TransferToHandler(context, &info, info.functionstart + catchblock.catch_pcoffset);
}

// 0x02147320
void __end__catch(CatchInfo *catchinfo) {
    if (catchinfo->location && catchinfo->dtor) {
        DTORCALL_COMPLETE(catchinfo->dtor, catchinfo->location);
    }
}

}  // extern "C"
