#include "game/ScriptVM.h"

/* Script VM base class: RIFF parser, run loop and the bytecode interpreter (see docs/systems/scripts-events.md). */

/* Header of a RIFF `SCR ` file (copied byte-wise: the file is not aligned). */
struct ScriptRiffHeader {
    char data[12];  /* "RIFF", u32 size of the whole file, "SCR " */
};

struct ScriptChunkHeader {
    char data[8];   /* "CODE"/"STR "/"JUMP", u32 size */
};

/* Comparator of the `switch` binary search (passed by value). */
struct ScriptCaseLess {
    bool operator()(const ScriptCase &c, const s32 &value) const { return c.value < value; }
};

enum {
    OP_NOP,
    OP_ASSIGN,
    OP_ADD_ASSIGN,
    OP_SUB_ASSIGN,
    OP_MUL_ASSIGN,
    OP_DIV_ASSIGN,
    OP_MOD_ASSIGN,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_MOD,
    OP_LAND,
    OP_LOR,
    OP_INC,
    OP_DEC,
    OP_NEG,
    OP_LNOT,
    OP_CMP,
    OP_PUSHVAR,
    OP_POPVAR,
    OP_DUP,
    OP_DROP,
    OP_PUSH32,
    OP_JMP,
    OP_JLT,
    OP_JLE,
    OP_JEQ,
    OP_JNE,
    OP_JGE,
    OP_JGT,
    OP_JMP_POP,
    OP_END,
    OP_CALL,
    OP_PUSH16,
    OP_PUSH8,
    OP_SWITCH
};

extern "C" {

extern const s32 s_CompareResults[3];  /* results of OP_CMP: greater, less, equal */
extern char vtbl_ScriptVM[];        /* ScriptVM vtable */
extern char vtbl_ScriptStack[];        /* ScriptStack vtable */
void _ZdlPv(void *p);
int ScriptVM_GetOpcode(ScriptVM *self);
BOOL ScriptVM_IsFrameRelative(ScriptVM *self);
s32 ScriptVM_ReadOperand32(ScriptVM *self);
s32 ScriptVM_ReadOperand16(ScriptVM *self);
s32 ScriptVM_ReadOperand8(ScriptVM *self);
int ScriptVM_Step(ScriptVM *self);
const ScriptCase *ScriptVM_FindCase(const ScriptCase *first, const ScriptCase *last, const s32 &value,
                                ScriptCaseLess less);
void *memset(void *dst, int c, u32 n);
void _s32_div_f(void);

// 0x0212bd20
ScriptStack *ScriptStack_Dtor(ScriptStack *self) {
    return self;
}

// 0x0212bd24
ScriptVM *ScriptVM_Construct(ScriptVM *self) {
    *(void **)self = vtbl_ScriptVM;
    self->state = 0;
    self->stack.vtable = vtbl_ScriptStack;
    self->stack.sp = 0;
    return self;
}

// 0x0212bd4c
ScriptVM *ScriptVM_Dtor(ScriptVM *self) {
    return self;
}

// 0x0212bd50
ScriptVM *ScriptVM_DeletingDtor(ScriptVM *self) {
    _ZdlPv(self);
    return self;
}

// 0x0212bd64
ScriptVM *ScriptVM_BaseDtor(ScriptVM *self) {
    return self;
}

// 0x0212bd68
/* MATCH [FX]: the unaligned header copies are explicit 2-bytes-per-iteration loops whose counter/source/
   destination locals are declared at the top, the chunk loop's first (k2, s2, d2, k1, s1, d1: first declared =
   highest number, so source after destination and the chunk copy coloured before the RIFF copy, as in the ROM;
   a struct assignment creates the source pointer first). STR case: strOffsets through a block-local pointer
   (`so`). pos = 0 shares r0 with the early return 0. */
BOOL ScriptVM_Load(ScriptVM *self, const u8 *file) {
    u32 k2;
    const u8 *s2;
    u8 *d2;
    u32 k1;
    const u8 *s1;
    u8 *d1;
    u32 pos = 0;
    if (file == NULL) {
        return FALSE;
    }
    ScriptRiffHeader riff;
    k1 = 6;
    s1 = file;
    d1 = (u8 *)riff.data;
    do {
        u8 a = s1[0];
        u8 b = s1[1];
        s1 += 2;
        d1[0] = a;
        d1[1] = b;
        d1 += 2;
    } while (--k1 != 0);
    pos += sizeof(ScriptRiffHeader);
    if (riff.data[0] != 'R' || riff.data[1] != 'I' || riff.data[2] != 'F' || riff.data[3] != 'F' ||
        riff.data[8] != 'S' || riff.data[9] != 'C' || riff.data[10] != 'R' || riff.data[11] != ' ') {
        return FALSE;
    }
    u32 size = *(u32 *)&riff.data[4];
    self->code = NULL;
    while (pos <= size) {
        ScriptChunkHeader chunk;
        k2 = 4;
        s2 = file + pos;
        d2 = (u8 *)chunk.data;
        do {
            u8 a = s2[0];
            u8 b = s2[1];
            s2 += 2;
            d2[0] = a;
            d2[1] = b;
            d2 += 2;
        } while (--k2 != 0);
        pos += sizeof(ScriptChunkHeader);
        if (chunk.data[0] == 'C' && chunk.data[1] == 'O' && chunk.data[2] == 'D' && chunk.data[3] == 'E') {
            self->pc = 0;
            self->codeSize = *(const u32 *)(file + pos);
            self->code = file + pos + 4;
        } else if (chunk.data[0] == 'S' && chunk.data[1] == 'T' && chunk.data[2] == 'R' && chunk.data[3] == ' ') {
            self->numStrings = *(const u32 *)(file + pos);
            {
                const u32 *so = (const u32 *)(file + (pos + 4));
                self->strOffsets = so;
                self->strData = (const char *)(so + self->numStrings);
            }
        } else if (chunk.data[0] == 'J' && chunk.data[1] == 'U' && chunk.data[2] == 'M' && chunk.data[3] == 'P') {
            self->numJumpTables = *(const u32 *)(file + pos);
            self->jumpTables = (const u32 *)(file + pos + 4);
        }
        pos += *(u32 *)&chunk.data[4];
    }
    if (self->code == NULL) {
        return FALSE;
    }
    self->stack.sp = 0;
    self->frameBase = 0;
    memset(self->vars, 0, sizeof(self->vars));
    self->state = 1;
    return TRUE;
}

// 0x0212bf4c
int _ZN8ScriptVM3RunEv(ScriptVM *self) {
    int result;
    switch (self->state) {
    case 0:
        break;
    case 1:
        do {
            result = ScriptVM_Step(self);
            switch (result) {
            case 2:
                self->state = 0;
                break;
            case -1:
                self->state = 0;
                break;
            case -2:
                self->state = 0;
                break;
            case -3:
                self->state = 0;
                break;
            }
        } while (result == 0);
        break;
    }
    return self->state;
}

// 0x0212bfd4
int ScriptVM_GetState(ScriptVM *self) {
    return self->state;
}

// 0x0212bfdc
void ScriptVM_Stop(ScriptVM *self) {
    self->state = 0;
}

// 0x0212bfe8
int ScriptVM_GetOpcode(ScriptVM *self) {
    return self->code[self->pc] & 0x7F;
}

// 0x0212bffc
BOOL ScriptVM_IsFrameRelative(ScriptVM *self) {
    return (self->code[self->pc] & 0x80) != 0;
}

// 0x0212c018
s32 ScriptVM_ReadOperand32(ScriptVM *self) {
    BOOL relative = ScriptVM_IsFrameRelative(self);
    s32 value = self->code[self->pc + 1] | (self->code[self->pc + 2] << 8) |
                (self->code[self->pc + 3] << 16) | (self->code[self->pc + 4] << 24);
    if (relative) {
        value += self->frameBase;
    }
    return value;
}

// 0x0212c068
s32 ScriptVM_ReadOperand16(ScriptVM *self) {
    BOOL relative = ScriptVM_IsFrameRelative(self);
    s32 value = (s16)(self->code[self->pc + 1] | (self->code[self->pc + 2] << 8));
    if (relative) {
        value += self->frameBase;
    }
    return value;
}

// 0x0212c0a8
s32 ScriptVM_ReadOperand8(ScriptVM *self) {
    BOOL relative = ScriptVM_IsFrameRelative(self);
    s32 value = (s8)self->code[self->pc + 1];
    if (relative) {
        value += self->frameBase;
    }
    return value;
}

// 0x0212c0d4
int ScriptVM_Step(ScriptVM *self) {
    switch (ScriptVM_GetOpcode(self)) {
    case OP_NOP:
        self->pc += 1;
        break;
    case OP_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        self->stack.Top() = v;
        self->vars[i] = v;
        self->pc += 1;
        break;
    }
    case OP_ADD_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        s32 r = self->vars[i] + v;
        self->stack.Top() = r;
        self->vars[i] = r;
        self->pc += 1;
        break;
    }
    case OP_SUB_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        s32 r = self->vars[i] - v;
        self->stack.Top() = r;
        self->vars[i] = r;
        self->pc += 1;
        break;
    }
    case OP_MUL_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        s32 r = self->vars[i] * v;
        self->stack.Top() = r;
        self->vars[i] = r;
        self->pc += 1;
        break;
    }
    case OP_DIV_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        if (v == 0) {
            return -2;
        }
        s32 r = self->vars[i] / v;
        self->stack.Top() = r;
        self->vars[i] = r;
        self->pc += 1;
        break;
    }
    case OP_MOD_ASSIGN: {
        s32 v = self->stack.Pop();
        s32 i = self->stack.Top();
        if (v == 0) {
            return -2;
        }
        s32 r = self->vars[i] % v;
        self->stack.Top() = r;
        self->vars[i] = r;
        self->pc += 1;
        break;
    }
    case OP_ADD: {
        s32 v = self->stack.Pop();
        self->stack.Top() = self->stack.Top() + v;
        self->pc += 1;
        break;
    }
    case OP_SUB: {
        s32 v = self->stack.Pop();
        self->stack.Top() = self->stack.Top() - v;
        self->pc += 1;
        break;
    }
    case OP_MUL: {
        s32 v = self->stack.Pop();
        self->stack.Top() = self->stack.Top() * v;
        self->pc += 1;
        break;
    }
    case OP_DIV: {
        s32 v = self->stack.Pop();
        if (v == 0) {
            return -2;
        }
        self->stack.Top() = self->stack.Top() / v;
        self->pc += 1;
        break;
    }
    case OP_MOD: {
        s32 v = self->stack.Pop();
        if (v == 0) {
            return -2;
        }
        self->stack.Top() = self->stack.Top() % v;
        self->pc += 1;
        break;
    }
    case OP_LAND: {
        s32 v = self->stack.Pop();
        self->stack.Top() = self->stack.Top() != 0 && v != 0;
        self->pc += 1;
        break;
    }
    case OP_LOR: {
        s32 v = self->stack.Pop();
        self->stack.Top() = self->stack.Top() != 0 || v != 0;
        self->pc += 1;
        break;
    }
    case OP_INC:
        self->stack.Top()++;
        self->pc += 1;
        break;
    case OP_DEC:
        self->stack.Top()--;
        self->pc += 1;
        break;
    case OP_NEG:
        self->stack.Top() = -self->stack.Top();
        self->pc += 1;
        break;
    case OP_LNOT:
        self->stack.Top() = !self->stack.Top();
        self->pc += 1;
        break;
    case OP_PUSHVAR:
    s32 i = ScriptVM_ReadOperand32(self);
self->stack.Push(self->vars[i]);
            self->pc += 5;
        break;
    case OP_POPVAR: {
        s32 i = ScriptVM_ReadOperand32(self);
        self->vars[i] = self->stack.Top();
        self->stack.Drop();
        self->pc += 5;
        break;
    }
    case OP_DUP: {
        s32 v = self->stack.Top();
        self->stack.Push(v);
        self->pc += 1;
        break;
    }
    case OP_DROP:
        self->stack.Drop();
        self->pc += 1;
        break;
    case OP_PUSH32:
        self->stack.Push(ScriptVM_ReadOperand32(self));
        self->pc += 5;
        break;
    case OP_PUSH16:
        self->stack.Push(ScriptVM_ReadOperand16(self));
        self->pc += 3;
        break;
    case OP_PUSH8:
        self->stack.Push(ScriptVM_ReadOperand8(self));
        self->pc += 2;
        break;
    case OP_CMP: {
        s32 b = self->stack.Pop();
        s32 a = self->stack.Pop();
        if (a > b) {
            self->stack.Push(s_CompareResults[0]);
        } else if (a < b) {
            self->stack.Push(s_CompareResults[1]);
        } else {
            self->stack.Push(s_CompareResults[2]);
        }
        self->pc += 1;
        break;
    }
    case OP_JMP:
        self->pc = ScriptVM_ReadOperand32(self);
        break;
    case OP_JLT: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() < 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JLE: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() <= 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JEQ: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() == 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JNE: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() != 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JGE: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() >= 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JGT: {
        u32 target = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        if (self->stack.Top() > 0) {
            self->pc = target;
        }
        self->stack.Drop();
        break;
    }
    case OP_JMP_POP:
        self->pc = self->stack.Top();
        self->stack.Drop();
        break;
    case OP_END:
        self->state = 0;
        self->pc += 1;
        return 1;
    case OP_CALL: {
        int id = ScriptVM_ReadOperand32(self);
        self->pc += 5;
        return self->CallNative(id);
    }
    case OP_SWITCH: {
s32 t = ScriptVM_ReadOperand32(self);
const ScriptJumpTable *table = (const ScriptJumpTable *)((const u8 *)self->jumpTables + self->jumpTables[t]);
const ScriptCase *first = table->cases;
const ScriptCase *end = first + table->count;
s32 value = self->stack.Top();
self->stack.Drop();
const ScriptCase *c = ScriptVM_FindCase(first, end, value, ScriptCaseLess());
        if (c != end && c->value == value) {
            self->pc = c->target;
        } else if (table->defaultTarget > 0) {
            self->pc = table->defaultTarget;
        }
        break;
    }
    default:
        return -1;
    }
    return 0;
}

// 0x0212cb04
const ScriptCase *ScriptVM_FindCase(const ScriptCase *first, const ScriptCase *last, const s32 &value,
                                ScriptCaseLess less) {
    int len = last - first;
    while (len > 0) {
        int half = len / 2;
        const ScriptCase *mid = first + half;
        if (less(*mid, value)) {
            first = mid + 1;
            len -= half + 1;
        } else {
            len = half;
        }
    }
    return first;
}

// 0x0212cb58
ScriptStack *ScriptStack_DeletingDtor(ScriptStack *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ScriptVM_Dtor(void);
void ScriptVM_DeletingDtor(void);
void _ZN8ScriptVM3RunEv(void);
void ScriptStack_Dtor(void);
void ScriptStack_DeletingDtor(void);
#pragma explicit_zero_data on
// pushed by OP_CMP: greater, less, equal (the other two words are not read)
s32 s_CompareResults[] = {
     1, -1,  0,  0,  0,
};
void *vtbl_ScriptVM[] = {
    (void *)ScriptVM_Dtor, (void *)ScriptVM_DeletingDtor, (void *)_ZN8ScriptVM3RunEv,
    NULL, NULL, NULL,
};
void *vtbl_ScriptStack[] = {
    (void *)ScriptStack_Dtor, (void *)ScriptStack_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
