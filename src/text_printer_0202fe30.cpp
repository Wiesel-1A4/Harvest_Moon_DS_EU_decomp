/*
 * Number formatting for the text printer (TextPrinter_Format's %d / %x / fullwidth variants): signed
 * decimal and unsigned hex into a char array, in ASCII or as two-byte Shift-JIS fullwidth digits,
 * optionally right-aligned with spaces; padding helper; the Array<char, 36> instance methods.
 */

#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/TextPrinter.h"

extern "C" char vtbl_HeapArrayChar[];  /* HeapArray<char> vtable */
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" void IArrayChar_DtorBody(void *self);

/* Polymorphic base part of the local HeapArray (keeps its address in a register, see diary). */
struct NumBufBase {
    void *vtable;  /* 0x0 */
    ~NumBufBase() {}
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar) with its inline constructor; Destroy() = dtor. */
struct NumBuf : NumBufBase {
    int count;   /* 0x4 */
    char *data;  /* 0x8 */

    HeapArray<char> *Arr() { return (HeapArray<char> *)this; }
    const HeapArray<char> *CArr() const { return (const HeapArray<char> *)this; }
    NumBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = NULL;
        data = (char *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayChar;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
};

/*
 * The formatters are written for a character width W (1: ASCII, 2: Shift-JIS fullwidth); the
 * `/ W * W` in the length limits is kept even for W = 1 (it stops mwcc from folding the
 * following `- W`). Two bugs of the original are kept: hex digits advance with `value %= 0xF`
 * instead of a shift, and for 0 with padding the '0' is written at index 0, not after the pad.
 */

extern "C" {

extern char vtbl_HeapArrayChar[];
extern u8 s_TextPrinter_DrawChar8_2[];  /* bytes 8..11: fill byte of the four formatters (0 in the ROM image) */
void IArrayChar_DtorBody(void *self);
void TextPrinter_PutChar8(TextPrinter *self, int c);
void Num_ToDecPadded(IArray<char> *buf, int value, BOOL pad);
void Num_ToHexPadded(IArray<char> *buf, u32 value, BOOL pad);
void Num_ToDecWidePadded(IArray<char> *buf, int value, BOOL pad);
void Num_ToHexWidePadded(IArray<char> *buf, u32 value, BOOL pad);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void *memset(void *dst, int c, u32 n);

/* Array<char, 36> D1 */
// 0x0202fe30
IArray<char> *CharArray36_Dtor(IArray<char> *self) {
    IArrayChar_DtorBody(self);
    return self;
}

/* Prints spaces so that `text` ends at column `width`. */
// 0x0202fe44
void TextPrinter_PadTo(TextPrinter *self, int width, const char *text) {
    const char *p = text;
    while (*p != 0) {
        p++;
    }
    width -= p - text;
    for (int i = 0; i < width; i++) {
        TextPrinter_PutChar8(self, ' ');
    }
}

/* Buffer size for n in decimal: digits, sign and terminator (one more than needed if n != 0). */
// 0x0202fea0
int Num_DecimalBufSize(int n) {
    int len = 2;
    if (n < 0) {
        n *= -1;
        len++;
    }
    while (n != 0) {
        n /= 10;
        len++;
    }
    return len;
}

/* Decimal without padding (the other three formatters have the same wrapper). */
// 0x0202feec
void Num_ToDec(IArray<char> *buf, int value) {
    Num_ToDecPadded(buf, value, FALSE);
}

/* Signed decimal into buf (ASCII), right-aligned with spaces if pad. */
// 0x0202fefc
void Num_ToDecPadded(IArray<char> *buf, int value, BOOL pad) {
    int n = buf->Size();
    memset(buf->Begin(), s_TextPrinter_DrawChar8_2[8], n);
    u32 i;
    if (value != 0) {
        NumBuf tmp(buf->Size());
        i = 0;
        BOOL neg = value < 0;
        u32 max = (neg ? tmp.count - 1 : tmp.count) - 1;
        if (neg) {
            value *= -1;
        }
        while (value != 0 && i < max) {
            tmp.Arr()->At(i) = value % 10 + '0';
            value /= 10;
            i++;
        }
        if (neg) {
            tmp.Arr()->At(i) = '-';
            i++;
        }
        if (pad) {
            while (i < max) {
                tmp.Arr()->At(i) = ' ';
                i++;
            }
        }
        for (u32 j = 0; j < i; j++) {
            buf->At(j) = tmp.CArr()->At(i - (j + 1));
        }
        tmp.Destroy();
    } else {
        i = 0;
        if (pad) {
            u32 max = (u32)(buf->Size() - 1) / 1 * 1 - 1;
            while (i < max) {
                buf->At(i) = ' ';
                i++;
            }
        }
        buf->At(0) = '0';
    }
}

// 0x02030190
void Num_ToHex(IArray<char> *buf, u32 value) {
    Num_ToHexPadded(buf, value, FALSE);
}

/* Unsigned hex (upper case) into buf (ASCII), right-aligned with '0' if pad. */
// 0x020301a0
void Num_ToHexPadded(IArray<char> *buf, u32 value, BOOL pad) {
    int n = buf->Size();
    memset(buf->Begin(), s_TextPrinter_DrawChar8_2[9], n);
    if (value != 0) {
        NumBuf tmp(buf->Size());
        u32 max = (u32)(tmp.count - 1) / 1 * 1;
        u32 i = 0;
        while (value != 0 && i < max) {
            u32 d = value & 0xF;
            char c = d < 10 ? d + '0' : d + 'A' - 10;
            tmp.Arr()->At(i) = c;
            value %= 0xF;
            i++;
        }
        if (pad) {
            while (i < max) {
                tmp.Arr()->At(i) = '0';
                i++;
            }
        }
        for (u32 j = 0; j < i; j++) {
            buf->At(j) = tmp.CArr()->At(i - (j + 1));
        }
        tmp.Destroy();
    } else {
        u32 max;
        u32 i = 0;
        if (pad) {
            max = (u32)(buf->Size() - 1) / 1 * 1 - 1;
            while (i < max) {
                buf->At(i) = '0';
                i++;
            }
        }
        buf->At(0) = '0';
    }
}

// 0x020303e0
void Num_ToDecWide(IArray<char> *buf, int value) {
    Num_ToDecWidePadded(buf, value, FALSE);
}

/* Signed decimal into buf as Shift-JIS fullwidth digits (0x824F..), right-aligned with 0x8140 if pad. */
// 0x020303f0
void Num_ToDecWidePadded(IArray<char> *buf, int value, BOOL pad) {
    int n = buf->Size();
    memset(buf->Begin(), s_TextPrinter_DrawChar8_2[10], n);
    if (value != 0) {
        NumBuf tmp(buf->Size());
        u32 i = 0;
        BOOL neg = value < 0;
        u32 max = (u32)((neg ? tmp.count - 2 : tmp.count) - 1) / 2 * 2;
        if (neg) {
            value *= -1;
        }
        while (value != 0 && i < max) {
            u16 c = value % 10 + 0x824F;
            tmp.Arr()->At(i) = (c & 0xFF00) >> 8;
            tmp.Arr()->At(i + 1) = c;
            value /= 10;
            i += 2;
        }
        if (neg) {
            tmp.Arr()->At(i) = 0x81;
            tmp.Arr()->At(i + 1) = 0x7C;
            i += 2;
        }
        if (pad) {
            while (i < max) {
                tmp.Arr()->At(i) = 0x81;
                tmp.Arr()->At(i + 1) = 0x40;
                i += 2;
            }
        }
        u32 k;
        for (u32 j = 0; j < i; j += 2) {
            k = j + 1;
            buf->At(j) = tmp.CArr()->At(i - (k + 1));
            buf->At(k) = tmp.CArr()->At(i - k);
        }
        tmp.Destroy();
    } else {
        u32 max;
        u32 i = 0;
        if (pad) {
            max = (u32)(buf->Size() - 1) / 2 * 2 - 2;
            while (i < max) {
                buf->At(i) = 0x81;
                buf->At(i + 1) = 0x40;
                i += 2;
            }
        }
        buf->At(0) = 0x82;
        buf->At(1) = 0x4F;
    }
}

// 0x02030768
void Num_ToHexWide(IArray<char> *buf, u32 value) {
    Num_ToHexWidePadded(buf, value, FALSE);
}

/* Unsigned hex into buf as Shift-JIS fullwidth characters, right-aligned with 0x824F if pad. */
// 0x02030778
void Num_ToHexWidePadded(IArray<char> *buf, u32 value, BOOL pad) {
    int n = buf->Size();
    memset(buf->Begin(), s_TextPrinter_DrawChar8_2[11], n);
    if (value != 0) {
        NumBuf tmp(buf->Size());
        u32 max = (u32)(tmp.count - 1) / 2 * 2;
        u32 i = 0;
        while (value != 0 && i < max) {
            u32 d = value & 0xF;
            u16 c = d < 10 ? d + 0x824F : d + 0x8256;
            tmp.Arr()->At(i) = (c & 0xFF00) >> 8;
            tmp.Arr()->At(i + 1) = c;
            value %= 0xF;
            i += 2;
        }
        if (pad) {
            while (i < max) {
                tmp.Arr()->At(i) = 0x82;
                tmp.Arr()->At(i + 1) = 0x4F;
                i += 2;
            }
        }
        u32 k;
        for (u32 j = 0; j < i; j += 2) {
            k = j + 1;
            buf->At(j) = tmp.CArr()->At(i - (k + 1));
            buf->At(k) = tmp.CArr()->At(i - k);
        }
        tmp.Destroy();
    } else {
        u32 max;
        u32 i = 0;
        if (pad) {
            max = (u32)(buf->Size() - 1) / 2 * 2 - 2;
            while (i < max) {
                buf->At(i) = 0x82;
                buf->At(i + 1) = 0x4F;
                i += 2;
            }
        }
        buf->At(0) = 0x82;
        buf->At(1) = 0x4F;
    }
}

/* Array<char, 36> D0 */
// 0x02030a7c
Array<char, 36> *CharArray36_DeletingDtor(Array<char, 36> *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x02030a90
template <> int Array<char, 36>::Offset() const { return 0; }

// 0x02030a98
template <> const char &Array<char, 36>::At(int i) const { return m[i]; }

// 0x02030aa4
template <> char &Array<char, 36>::At(int i) { return m[i]; }

// 0x02030ab0
template <> int Array<char, 36>::Size() const { return 36; }

// 0x02030ab8
template <> const char *Array<char, 36>::End() const { return m + 36; }

// 0x02030ac0
template <> char *Array<char, 36>::End() { return m + 36; }

// 0x02030ac8
template <> const char *Array<char, 36>::Begin() const { return m; }

// 0x02030ad0
template <> char *Array<char, 36>::Begin() { return m; }

extern "C" {

/* TextPrinter D0 (the D1 is the shared empty destructor TextPrinter_Dtor) */
// 0x02030ad8
TextPrinter *TextPrinter_DeletingDtor(TextPrinter *self) {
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
void HeapArrayChar_Dtor(void);
void HeapArrayChar_DeletingDtor(void);
void HeapArrayChar_Begin(void);
void HeapArrayChar_BeginConst(void);
void HeapArrayChar_End(void);
void HeapArrayChar_EndConst(void);
void HeapArrayChar_Size(void);
void HeapArrayChar_At(void);
void HeapArrayChar_AtConst(void);
void HeapArrayChar_Offset(void);
void CharArray36_Dtor(void);
void CharArray36_DeletingDtor(void);
void _ZN5ArrayIcLi36EE5BeginEv(void);
void _ZNK5ArrayIcLi36EE5BeginEv(void);
void _ZN5ArrayIcLi36EE3EndEv(void);
void _ZNK5ArrayIcLi36EE3EndEv(void);
void _ZNK5ArrayIcLi36EE4SizeEv(void);
void _ZN5ArrayIcLi36EE2AtEi(void);
void _ZNK5ArrayIcLi36EE2AtEi(void);
void _ZNK5ArrayIcLi36EE6OffsetEv(void);
void CharArray20_Dtor(void);
void CharArray20_DeletingDtor(void);
void _ZN5ArrayIcLi20EE5BeginEv(void);
void _ZNK5ArrayIcLi20EE5BeginEv(void);
void _ZN5ArrayIcLi20EE3EndEv(void);
void _ZNK5ArrayIcLi20EE3EndEv(void);
void _ZNK5ArrayIcLi20EE4SizeEv(void);
void _ZN5ArrayIcLi20EE2AtEi(void);
void _ZNK5ArrayIcLi20EE2AtEi(void);
void _ZNK5ArrayIcLi20EE6OffsetEv(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void _ZN2vt7U16Buf4D1Ev(void);
void _ZN2vt7U16Buf4D0Ev(void);
void _ZN2vt7U16Buf43PtrEi(void);
void _ZNK2vt7U16Buf43PtrEi(void);
void _ZN2vt7U16Buf44DataEv(void);
void _ZNK2vt7U16Buf44DataEv(void);
void _ZNK2vt7U16Buf48ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf4D1Ev(void);
void _ZThn12_N2vt7U16Buf4D0Ev(void);
void _ZN5ArrayItLi4EE5BeginEv(void);
void _ZNK5ArrayItLi4EE5BeginEv(void);
void _ZN5ArrayItLi4EE3EndEv(void);
void _ZNK5ArrayItLi4EE3EndEv(void);
void _ZNK5ArrayItLi4EE4SizeEv(void);
void _ZN5ArrayItLi4EE2AtEi(void);
void _ZNK5ArrayItLi4EE2AtEi(void);
void _ZNK5ArrayItLi4EE6OffsetEv(void);
void _ZN2vt7U16Buf2D1Ev(void);
void _ZN2vt7U16Buf2D0Ev(void);
void _ZN2vt7U16Buf23PtrEi(void);
void _ZNK2vt7U16Buf23PtrEi(void);
void _ZN2vt7U16Buf24DataEv(void);
void _ZNK2vt7U16Buf24DataEv(void);
void _ZNK2vt7U16Buf28ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf2D1Ev(void);
void _ZThn12_N2vt7U16Buf2D0Ev(void);
void _ZN5ArrayItLi2EE5BeginEv(void);
void _ZNK5ArrayItLi2EE5BeginEv(void);
void _ZN5ArrayItLi2EE3EndEv(void);
void _ZNK5ArrayItLi2EE3EndEv(void);
void _ZNK5ArrayItLi2EE4SizeEv(void);
void _ZN5ArrayItLi2EE2AtEi(void);
void _ZNK5ArrayItLi2EE2AtEi(void);
void _ZNK5ArrayItLi2EE6OffsetEv(void);
void TextPrinter_Dtor(void);
void TextPrinter_DeletingDtor(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x4_Dtor(void);
void ArrayU16x4_DeletingDtor(void);
void ArrayU16x2_Dtor(void);
void ArrayU16x2_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
#pragma explicit_zero_data on
void *s_TextPrinter_DrawChar8_2[] = {
    NULL, NULL, NULL,
    NULL, NULL, (void *)HeapArrayChar_Dtor,
    (void *)HeapArrayChar_DeletingDtor, (void *)HeapArrayChar_Begin, (void *)HeapArrayChar_BeginConst,
    (void *)HeapArrayChar_End, (void *)HeapArrayChar_EndConst, (void *)HeapArrayChar_Size,
    (void *)HeapArrayChar_At, (void *)HeapArrayChar_AtConst, (void *)HeapArrayChar_Offset,
    NULL, NULL,
};
void *vtbl_CharArray36[] = {
    (void *)CharArray36_Dtor, (void *)CharArray36_DeletingDtor, (void *)_ZN5ArrayIcLi36EE5BeginEv,
    (void *)_ZNK5ArrayIcLi36EE5BeginEv, (void *)_ZN5ArrayIcLi36EE3EndEv, (void *)_ZNK5ArrayIcLi36EE3EndEv,
    (void *)_ZNK5ArrayIcLi36EE4SizeEv, (void *)_ZN5ArrayIcLi36EE2AtEi, (void *)_ZNK5ArrayIcLi36EE2AtEi,
    (void *)_ZNK5ArrayIcLi36EE6OffsetEv, NULL, NULL,
    (void *)CharArray20_Dtor, (void *)CharArray20_DeletingDtor, (void *)_ZN5ArrayIcLi20EE5BeginEv,
    (void *)_ZNK5ArrayIcLi20EE5BeginEv, (void *)_ZN5ArrayIcLi20EE3EndEv, (void *)_ZNK5ArrayIcLi20EE3EndEv,
    (void *)_ZNK5ArrayIcLi20EE4SizeEv, (void *)_ZN5ArrayIcLi20EE2AtEi, (void *)_ZNK5ArrayIcLi20EE2AtEi,
    (void *)_ZNK5ArrayIcLi20EE6OffsetEv, NULL, NULL,
    (void *)IArrayChar_Dtor, (void *)IArrayChar_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)_ZN2vt7U16Buf4D1Ev, (void *)_ZN2vt7U16Buf4D0Ev, (void *)_ZN2vt7U16Buf43PtrEi,
    (void *)_ZNK2vt7U16Buf43PtrEi, (void *)_ZN2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf44DataEv,
    (void *)_ZNK2vt7U16Buf48ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt7U16Buf4D1Ev, (void *)_ZThn12_N2vt7U16Buf4D0Ev, (void *)_ZN5ArrayItLi4EE5BeginEv,
    (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL, NULL,
    (void *)_ZN2vt7U16Buf2D1Ev, (void *)_ZN2vt7U16Buf2D0Ev, (void *)_ZN2vt7U16Buf23PtrEi,
    (void *)_ZNK2vt7U16Buf23PtrEi, (void *)_ZN2vt7U16Buf24DataEv, (void *)_ZNK2vt7U16Buf24DataEv,
    (void *)_ZNK2vt7U16Buf28ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt7U16Buf2D1Ev, (void *)_ZThn12_N2vt7U16Buf2D0Ev, (void *)_ZN5ArrayItLi2EE5BeginEv,
    (void *)_ZNK5ArrayItLi2EE5BeginEv, (void *)_ZN5ArrayItLi2EE3EndEv, (void *)_ZNK5ArrayItLi2EE3EndEv,
    (void *)_ZNK5ArrayItLi2EE4SizeEv, (void *)_ZN5ArrayItLi2EE2AtEi, (void *)_ZNK5ArrayItLi2EE2AtEi,
    (void *)_ZNK5ArrayItLi2EE6OffsetEv, NULL, NULL,
};
void *vtbl_TextPrinter[] = {
    (void *)TextPrinter_Dtor, (void *)TextPrinter_DeletingDtor, NULL,
    NULL, (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
    NULL, NULL, NULL,
    NULL, (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
    (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)ArrayU16x4_Dtor,
    (void *)ArrayU16x4_DeletingDtor, (void *)_ZN5ArrayItLi4EE5BeginEv, (void *)_ZNK5ArrayItLi4EE5BeginEv,
    (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE4SizeEv,
    (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE6OffsetEv,
    NULL, NULL, (void *)ArrayU16x2_Dtor,
    (void *)ArrayU16x2_DeletingDtor, (void *)_ZN5ArrayItLi2EE5BeginEv, (void *)_ZNK5ArrayItLi2EE5BeginEv,
    (void *)_ZN5ArrayItLi2EE3EndEv, (void *)_ZNK5ArrayItLi2EE3EndEv, (void *)_ZNK5ArrayItLi2EE4SizeEv,
    (void *)_ZN5ArrayItLi2EE2AtEi, (void *)_ZNK5ArrayItLi2EE2AtEi, (void *)_ZNK5ArrayItLi2EE6OffsetEv,
    NULL, NULL, (void *)Vt02174c8c_Dtor,
    (void *)Vt02174c8c_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)SizeBase_VDtor,
    (void *)SizeBase_DeletingDtor, NULL, NULL,
    (void *)0x1, NULL, NULL,
    NULL, NULL, (void *)BufRect_Dtor,
    (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
