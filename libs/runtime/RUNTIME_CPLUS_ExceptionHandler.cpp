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

/*
 * CodeWarrior's `#pragma exception_terminate` (exceptions on) around the whole body puts a scheduling
 * boundary after every call, as in the original.
 *
 * LATE_ZERO is always 0 and leaves no instruction behind: mwcc only sees that the low half of a value
 * shifted up by 32 bits is 0 after the instructions have been selected. `reg != LATE_ZERO(...)` is
 * therefore just `reg != 0`, but the two locals in it get a second use. That keeps `p + 1` in front of
 * the flag, so p is no longer alive in 7 of the 11 flags and all registers come out as in the original
 * (seven are enough). The `(long *)` casts keep mwcc from putting the address straight into the call.
 * The original source surely looked different. See docs/idioms/regalloc.md [FM].
 */
#define LATE_ZERO(x) ((int)((unsigned long long)(unsigned long)(x) << 32))

// 0x02146514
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
            char *args = p + 1;
            long *first = (long *)&dlc_cond;
            reg = action & 0x40;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            p = DecodeSignedNumber(p, &dlc_local);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if ((reg != LATE_ZERO(args - (char *)first)) ? (unsigned char)context->frame.regs[dlc_cond] : *(unsigned char *)(context->FP + dlc_cond)) {
                DTORCALL_COMPLETE(dtor, context->FP + dlc_local);
            }
            info->action_pointer = next;
            break;
        }
        case 4: {
            void *dtor;
            char *args = p + 1;
            long *first = (long *)&dlp_pointer;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            DTORCALL_COMPLETE(dtor, (reg != LATE_ZERO(args - (char *)first)) ? (void *)context->frame.regs[dlp_pointer]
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
            char *args = p + 1;
            long *first = (long *)&db_objectptr;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            p = DecodeSignedNumber(p, &db_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ((void (*)(void *, short))dtor)(((reg != LATE_ZERO(args - (char *)first)) ? (char *)context->frame.regs[db_objectptr]
                                                 : *(char **)(context->FP + db_objectptr)) + db_offset, 0);
            info->action_pointer = next;
            break;
        }
        case 7: {
            void *dtor;
            char *args = p + 1;
            long *first = (long *)&dm_objectptr;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            p = DecodeSignedNumber(p, &dm_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            DTORCALL_COMPLETE(dtor, ((reg != LATE_ZERO(args - (char *)first)) ? (char *)context->frame.regs[dm_objectptr]
                                         : *(char **)(context->FP + dm_objectptr)) + dm_offset);
            info->action_pointer = next;
            break;
        }
        case 8: {
            void *dtor;
            char *args = p + 1;
            long *first = (long *)&dmc_cond;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            p = DecodeSignedNumber(p, &dmc_objectptr);
            p = DecodeSignedNumber(p, &dmc_offset);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if ((action & 0x40) ? (short)context->frame.regs[dmc_cond] : *(short *)(context->FP + dmc_cond)) {
                DTORCALL_COMPLETE(dtor, ((reg != LATE_ZERO(args - (char *)first)) ? (char *)context->frame.regs[dmc_objectptr]
                                             : *(char **)(context->FP + dmc_objectptr)) + dmc_offset);
            }
            info->action_pointer = next;
            break;
        }
        case 9: {
            char *ptr;
            void *dtor;
            unsigned long n;
            char *args = p + 1;
            long *first = (long *)&dma_objectptr;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            p = DecodeSignedNumber(p, &dma_offset);
            p = DecodeUnsignedNumber(p, &dma_elements);
            p = DecodeUnsignedNumber(p, &dma_element_size);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            if (reg != LATE_ZERO(args - (char *)first)) {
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
            char *args = p + 1;
            long *first = (long *)&dp_objectptr;
            reg = action & 0x20;
            reg = (unsigned char)reg;
            p = DecodeSignedNumber(args, first);
            q = (unsigned char *)p;
            dtor = (void *)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
            next = p + 4;
            ((void (*)(void *))dtor)((reg != LATE_ZERO(args - (char *)first)) ? (void *)context->frame.regs[dp_objectptr]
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
