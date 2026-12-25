// CodeWarrior C++ runtime: exception type matching, frame unwinding helpers, exception table
// lookup and the throw entry points (continues RUNTIME_CPLUS_ExceptionHandler.cpp).
// Decompile by replacing an `asm` function with C/C++ (keep its `// 0xADDRESS` comment);
// check with `python tools/fmatch.py <this file>` and `python tools/build.py`.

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

// must stay in sync with RUNTIME_CPLUS_ExceptionHandler.cpp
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
    char *throwtype;   // 0x00
    void *location;    // 0x04
    void *dtor;        // 0x08
    void *catchinfo;   // 0x0c
    char *returnaddr;  // 0x10
    char *SP;          // 0x14
    char *FP;          // 0x18
    ThrowFrame frame;  // 0x1c
} ThrowContext;

extern char __exception_table_start__[];
extern char __exception_table_end__[];

char *DecodeUnsignedNumber(char *p, unsigned long *result);
void ThrowHandler(void);

// 0x02147570
int __throw_catch_compare(const unsigned char *throwtype, const unsigned char *catchtype, long *offset_result) {
    const unsigned char *cptr1;
    const unsigned char *cptr2;

    cptr2 = catchtype;
    *offset_result = 0;
    if (catchtype == 0) {
        // catch (...)
        return 1;
    }
    cptr1 = throwtype;
    if (*catchtype == 'P') {
        // catch (cv void *) catches every pointer
        cptr2++;
        if (*cptr2 == 'V') {
            cptr2++;
        }
        if (*cptr2 == 'K') {
            cptr2++;
        }
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return 1;
            }
        }
        cptr2 = catchtype;
    }
    switch (*throwtype) {
    case '*':
    case '!':
        // class (pointer): "!Name!offset!Base!offset!...", match any base class
        if (*cptr1++ != *cptr2++) {
            return 0;
        }
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    long offset;

                    for (offset = 0; *cptr1 != '!';) {
                        offset = offset * 10 + *cptr1++ - '0';
                    }
                    *offset_result = offset;
                    return 1;
                }
            } else {
                while (*cptr1++ != '!') {
                }
                while (*cptr1++ != '!') {
                }
                if (*cptr1 == 0) {
                    return 0;
                }
                cptr2 = catchtype + 1;
            }
        }
        return 0;
    }
    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        // pointer/reference: the catch type may add cv-qualifiers
        cptr1++;
        cptr2++;
        if (*cptr2 == 'K') {
            if (*cptr1 == 'K') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'K') {
            return 0;
        }
        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'V') {
            return 0;
        }
    }
    for (; *cptr1 == *cptr2; cptr1++, cptr2++) {
        if (*cptr1 == 0) {
            return 1;
        }
    }
    return 0;
}

// 0x02147720
char *PopStackFrame(ThrowContext *context, ExceptionInfo *info) {
    unsigned long frame_size;
    long *p;
    int i;

    frame_size = context->frame.frame_size;
    p = (long *)(context->FP + frame_size - (context->frame.unk6a ? 0x10 : 0));
    for (i = 15; i >= 0; i--) {
        if (context->frame.saved_regs & (1 << i)) {
            context->frame.regs[i] = *--p;
        }
    }
    context->SP = context->FP + frame_size;
    return (char *)context->frame.regs[14];
}

// 0x0214777c
void SetupFrameInfo(ThrowContext *context, ExceptionInfo *info) {
    unsigned char *p = (unsigned char *)info->exceptionrecord;
    unsigned char flags = p[0];

    context->frame.unk6b = (flags & 0x40) != 0;
    context->frame.unk6a = (flags & 0x20) != 0;
    context->frame.unk6c = (flags & 0x80) != 0;
    context->frame.saved_regs = p[1] << 4;
    context->frame.saved_regs |= 0x4000;
    p = (unsigned char *)DecodeUnsignedNumber((char *)p + 2, &context->frame.frame_size);
    if (flags & 0x40) {
        p = (unsigned char *)DecodeUnsignedNumber((char *)p, &context->frame.unk64);
    }
    if (flags & 0x40) {
        if (flags & 0x80) {
            context->FP = (char *)context->frame.regs[7];
        } else {
            context->FP = (char *)context->frame.regs[11];
        }
    } else {
        context->FP = context->SP;
    }
}

// 0x0214781c
int __FindExceptionTable(ExceptionInfo *info, char *retaddr) {
    info->exception_table_start = (ExceptionTableIndex *)__exception_table_start__;
    info->exception_table_end = (ExceptionTableIndex *)__exception_table_end__;
    return 1;
}

// 0x0214783c
char *SkipFrameInfo(char *p) {
    unsigned long tmp;
    unsigned char flags;

    // skip the exception record header
    flags = *p;
    p += 2;
    p = DecodeUnsignedNumber(p, &tmp);
    if (flags & 0x40) {
        p = DecodeUnsignedNumber(p, &tmp);
    }
    return p;
}

// 0x0214786c
// hand-written: restore the callee-saved registers and sp of the catching frame, jump to the handler
asm void TransferToHandler(void)
{
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r8, [r0, #0x3c]
    ldr r9, [r0, #0x40]
    ldr r10, [r0, #0x44]
    ldr r11, [r0, #0x48]
    ldr sp, [r0, #0x5c]
    ldr r12, [r0, #0x64]
    sub sp, sp, r12
    mov pc, r2
}

// 0x0214789c
// hand-written: build a ThrowContext on the stack (callee-saved registers, sp, return address) and
// hand it to the throw handler
asm void __rethrow(void)
{
    mov r12, sp
    sub sp, sp, #0x70
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    str r8, [sp, #0x3c]
    str r9, [sp, #0x40]
    str r10, [sp, #0x44]
    str r11, [sp, #0x48]
    str r12, [sp, #0x14]
    str r12, [sp, #0x5c]
    str lr, [sp, #0x10]
    mov r12, #0
    str r12, [sp]
    str r12, [sp, #4]
    str r12, [sp, #8]
    mov r0, sp
    b ThrowHandler
}
