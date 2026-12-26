#include "game/BottomWindow.h"
#include "game/StorageMenu.h"
#include "game/MinMax.h"
#include "game/TouchRect.h"
#include "game/TextPrinter.h"
#include "game/PlacementNew.h"

/*
 * The file owns its data [T2]. Vtable shadows of the u16 buffers of this TU (U16BUF_SHADOW,
 * game/U16Buf.h): the compiler emits their vtables and the this-adjusting thunks
 * 0x020252DC..0x0202533C (class definition order: U16Buf256, U16Buf120, U16Buf2); key functions
 * Ptr(int). A compiler vtable is the last object of the .data section current where its class is
 * defined, so the data after the functions (autoall, namespace dp_def) is split into sections:
 *   .data      s_WindowMode_DefaultVfunc14_1 + _ZTVN2vt7U16Buf2E, _ZTVN2vt9U16Buf120E (reverse definition order)
 *   u2_data2   0x02178FC8..0x021791DC (vtable copies) + _ZTVN2vt9U16Buf256E
 *   u2_data3   0x02179230..0x02179534 (vtable copies, the {1, 0, 0} and 0x00100010 words)
 * The field-state base after the thunks is its own TU (field_state_base_0202533c.cpp).
 */
#pragma define_section u2_data2 ".data" ".bss" abs32 RW
#pragma define_section u2_data3 ".data" ".bss" abs32 RW
typedef Array<u16, 256> ShadowU16Buf256Base;
typedef Array<u16, 120> ShadowU16Buf120Base;
typedef Array<u16, 2> ShadowU16Buf2Base;
namespace vt {
#pragma section u2_data2 begin
U16BUF_SHADOW(U16Buf256, ShadowU16Buf256Base)
#pragma section u2_data2 end
U16BUF_SHADOW(U16Buf120, ShadowU16Buf120Base)
U16BUF_SHADOW(U16Buf2, ShadowU16Buf2Base)
}  // namespace vt


/* {x, y, w, h} in tiles. */
struct TileRect {
    int x;
    int y;
    int w;
    int h;
};

/* Static data of this file (s_WindowMode_DefaultVfunc14_1). */
struct BottomWindowStatics {
    u32 unk0[4];
    TileRect clearAll;    /* 0x10: {0, 0, 32, 8} */
    TileRect clearInner;  /* 0x20: {1, 1, 30, 6} */
};

extern "C" {
extern char vtbl_BufRectDst[];
extern char vtbl_RectObj[];
}

/* Rectangle object (vtable vtbl_RectObj, see RectObj in TalkState.h). */
struct WinRect {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    int w;         /* 0x0C */
    int h;         /* 0x10 */

    WinRect(const TileRect &r) : vtable(vtbl_RectObj), x(r.x), y(r.y), w(r.w), h(r.h) {}
    WinRect(int x_, int y_, int w_, int h_) : vtable(vtbl_RectObj), x(x_), y(y_), w(w_), h(h_) {}
};

/*
 * Views of s_WindowMode_DefaultVfunc14_1 for the rectangle copies of BottomWindow_ClearAll / BottomWindow_ClearInner: mwcc
 * schedules a field-wise copy out of a global depending on the global's *declared size*; the ROM's
 * strict load/store pairs (address loaded before the vptr) come out when the object is declared
 * 2 * offset + 4 bytes long (offset = position of the copied rectangle). See "Cleanup W idioms"
 * in docs/MATCHING.md. Until the data pass, each offset gets its own extern "C" redeclaration.
 */
template <int OFF> struct RectView {
    u8 pre[OFF];
    TileRect rect;
    u8 post[OFF - 0xC];
};
namespace view10 { extern "C" RectView<0x10> s_WindowMode_DefaultVfunc14_1; }
namespace view20 { extern "C" RectView<0x20> s_WindowMode_DefaultVfunc14_1; }
namespace view34 { extern "C" RectView<0x34> s_WindowMode_DefaultVfunc14_1; }
namespace view470 { extern "C" RectView<0x470> s_WindowMode_DefaultVfunc14_1; }

/* A polymorphic member destroyed through its vtable (slot 0 = D1). */
class WinVObj {
public:
    virtual ~WinVObj();
};

/* Mode 5 (closing the window; vtable vtbl_WindowMode5, intermediate vtbl_WindowModeAnim). */
class WindowMode5 : public WindowMode {
public:
    int unkC;           /* 0x0C */
    U16Buf<256> buf;    /* 0x10: 32x8 (vtable _ZTVN2vt9U16Buf256E) */
};

/* Text buffer of mode 2 (Array<u8, 128> or HeapArray<u8>, built by WindowMode2_BuildText). */
#define WIN_TEXT(m) ((IArray<u8> *)((u8 *)(m) + 0x16F4))

/* Virtual slots of the mode 2 button (declared for the calls only). */
class WinButtonV {
public:
    virtual ~WinButtonV();
    virtual void Draw();     /* slot 2 (0x08) */
    virtual BOOL Update();   /* slot 3 (0x0C): touched */
};

/* Glyph colors passed to Font_DrawChar16 (TextStyleColors, game/TextPrinter.h). */
struct WinColors {
    u32 w[4];
    WinColors(u32 a, u32 b, u32 c, u32 d) { w[0] = a; w[1] = b; w[2] = c; w[3] = d; }
};

/* Local ArrU16Buf<4> (2x2 tiles, vtables vtbl_ArrU16Buf4 / vtbl_ArrU16Buf4_Array), as LocalU16Buf4 in
   src/rucksack_02026db8.cpp: a base with an empty inline destructor keeps the address in a register. */
extern "C" char vtbl_LocalU16Buffer[];
extern "C" char vtbl_ArrU16Buf4[];
extern "C" char vtbl_ArrU16Buf4_Array[];
extern "C" void SizeBase_Construct(void *self, int width, int height);
extern "C" void ArrayU16x4_Construct(void *self);
struct WinVtBase {
    void *vtable;
    ~WinVtBase() {}
};
struct WinSizeBase : WinVtBase {
    int width;
    int height;
    WinSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct WinU16Buffer : WinSizeBase {
    WinU16Buffer(int w, int h) : WinSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};
struct WinU16Buf4 : WinU16Buffer {
    u8 arr[0xC];
    WinU16Buf4() : WinU16Buffer(2, 2) {
        ArrayU16x4_Construct(arr);
        vtable = vtbl_ArrU16Buf4;
        *(void **)arr = vtbl_ArrU16Buf4_Array;
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8) with its inline destructor. */
extern "C" char vtbl_HeapArrayU8[];
struct WinHeapBuf : WinVtBase {
    u32 count;
    u8 *data;
    WinHeapBuf(u32 n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = 0;
        data = new u8[n];
    }
    ~WinHeapBuf() {
        vtable = vtbl_HeapArrayU8;
        if (Arr()->Offset() == 0) {
            delete[] data;
            count = 0;
        }
    }
    IArray<u8> *Arr() { return (IArray<u8> *)this; }
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar, CharBuf in src/diary_0201072c.cpp). */
extern "C" char vtbl_HeapArrayChar[];
extern "C" void IArrayChar_DtorBody(void *self);

struct WinCharBuf : WinVtBase {
    int count;
    char *data;
    WinCharBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = 0;
        data = new char[n];
    }
    ~WinCharBuf() {
        vtable = vtbl_HeapArrayChar;
        if (Arr()->Offset() == 0) {
            delete[] data;
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
    IArray<char> *Arr() { return (IArray<char> *)this; }
};

/* Text style {0, 1, 2, 3, 4} of the menu entries (TextStyle, game/TextPrinter.h). */
struct WinStyle {
    u32 w[5];
    WinStyle(u32 a, u32 b, u32 c, u32 d, u32 e) { w[0] = a; w[1] = b; w[2] = c; w[3] = d; w[4] = e; }
};

/* Local ArrU16Buf<2> (1x2 tiles, vtable _ZTVN2vt7U16Buf2E). */
extern "C" char _ZTVN2vt7U16Buf2E[];
extern "C" void *ArrayU16x2_Construct(void *self);
struct WinU16Buf2 : WinU16Buffer {
    u8 arr[0x8];
    WinU16Buf2() : WinU16Buffer(1, 2) {
        ArrayU16x2_Construct(arr);
        vtable = (_ZTVN2vt7U16Buf2E + 0x8);
        *(void **)arr = (_ZTVN2vt7U16Buf2E + 0x2c);
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

/* Local ArrU16Buf<120> (4x30 tiles, vtable _ZTVN2vt9U16Buf120E). */
extern "C" char _ZTVN2vt9U16Buf120E[];
extern "C" void *ArrayU16x120_Construct(void *self);
struct WinU16Buf120 : WinU16Buffer {
    u8 arr[0xF4];
    WinU16Buf120() : WinU16Buffer(0x1E, 4) {
        ArrayU16x120_Construct(arr);
        vtable = (_ZTVN2vt9U16Buf120E + 0x8);
        *(void **)arr = (_ZTVN2vt9U16Buf120E + 0x2c);
    }
};

/* Mode 2 text parameter (8 bytes, copied as two words). */
struct WinU32x8 {
    u32 w[8];
};

struct WinU32x7 {
    u32 w[7];
};

struct WinU32x2 {
    u32 w[2];
};

/* Rectangle of a u16 buffer (BufRect in TalkState.h; copy ctor BufRect_Copy). */
struct WinBufRect {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    int w;         /* 0x0C */
    int h;         /* 0x10 */
    u32 index;     /* 0x14 */
    void *buf;     /* 0x18 */
};

extern "C" {

extern char vtbl_ArrayU16x2[];
extern char vtbl_ArrayU16x120[];
extern char vtbl_ArrayU16x256[];
extern char g_SpriteMgr[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void _ZdlPv(void *p);
void *WindowMode_Dtor(void *self);
int WindowMode_DefaultVfunc08(WindowMode *self);
void WindowMode_DefaultVfunc0C(WindowMode *self);
void WindowMode_DefaultVfunc10(WindowMode *self);
void WindowMode_DefaultVfunc14(WindowMode *self);
void *_ZN2vt9U16Buf256D1Ev(void *self);
void WindowMode1_Draw(WindowMode *self);
void *_ZN2vt7U16Buf2D1Ev(void *self);
void *_ZN2vt9U16Buf120D1Ev(void *self);
void WindowMode5_Draw(WindowMode *self);
void *_ZN2vt7U16Buf2D0Ev(void *self);
void *_ZN2vt9U16Buf120D0Ev(void *self);
void *_ZN2vt9U16Buf256D0Ev(void *self);
void *ArrayU16x256_Construct(void *self);
void *ArrayU16x120_Construct(void *self);
void *ArrayU16x2_Construct(void *self);
int WindowModeAnim_Update(WindowMode *self);
void UiPos_SetShown(UiPos *pos, int show);
void _ZdaPv(void *p);
BOOL BottomWindow_ShowText(BottomWindow *self, const StateMsgArg &text);
BOOL BottomWindow_OpenMode3(BottomWindow *self, const WindowMode3Data &data);
BOOL BottomWindow_OpenMode4(BottomWindow *self, const WindowMode4Data &data);
void BottomWindow_ChangeMode(BottomWindow *self, int mode, const WindowModeMsg &msg);
void BottomWindow_CreateMode(BottomWindow *self, int mode, const WindowModeMsg *msg);
void BottomWindow_DestroyMode(BottomWindow *self);
int BottomWindow_GetMode(BottomWindow *self);
int BottomWindow_Update(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void BottomWindow_LoadScreen(BottomWindow *self);
void BottomWindow_ModeVfunc14(BottomWindow *self);
BOOL BottomWindow_IsTextShowing(BottomWindow *self);
void WindowMode1_SwitchToNext(WindowMode1 *self);
int WindowMode2_MapModeA(int x);
int WindowMode2_MapModeB(int x);
u32 RoundUp4(const u32 *v);
u32 RoundUpPow2(const u32 *v, u32 n);
void SpriteMgr_AddDefault(int x);
void WindowMode5_Close(WindowMode *self);
void ScreenBuf_Load(void *buf, void (*load)(void), int offset);
void SpriteMgr_Add(void *a, int b, int c, int d, int e);
void DC_FlushRange(const void *p, u32 size);
void GX_LoadBG3Scr(void);
void GXS_LoadBG3Scr(void);
int FieldStateBase_OnMessage(FieldStateBase *self, StateMsg *msg);
FieldStateBase *FieldStateBase_Dtor(FieldStateBase *self);
int FieldStateBase_Update(FieldStateBase *self);
void FieldStateBase_Draw(FieldStateBase *self);
void FieldStateBase_Load(FieldStateBase *self);
FieldStateBase *FieldStateBase_DeletingDtor(FieldStateBase *self);
void State_Dtor(void *self);
void GX_LoadBG3Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void WindowMode2_LoadChars(WindowMode2 *self);
void WindowMode3_LoadChars(WindowMode3 *self);
void WindowMode4_LoadChars(WindowMode4 *self);
void WindowMode3_CloseWhenConfirmed(WindowMode3 *self);
void WindowMode4_CloseWhenConfirmed(WindowMode4 *self);
void WindowMode2_CloseWhenDone(WindowMode2 *self);
void WindowMode3_Draw(WindowMode3 *self);
void WindowMode4_Draw(WindowMode4 *self);
extern BottomWindowStatics s_WindowMode_DefaultVfunc14_1;
extern const u16 s_WindowInnerTile[];
extern const u16 s_WindowClearTile[];
extern char vtbl_WindowMode0[];
extern char vtbl_WindowMode[];
void BottomWindow_ClearAll(BottomWindow *self);
void BottomWindow_ClearInner(BottomWindow *self);
WindowMode *WindowMode0_Construct(WindowMode *self, BottomWindow *owner);
void ScreenBuf_CopyRectFrom(void *dst, const u16 *src, const WinRect &rect);
void *BufRect_Copy(void *self, const void *src);
void BufRect_CopyFrom(void *self, const u16 *src);
void BufRect_DtorBody(void *self);

extern char vtbl_HeapArrayU8[];
extern char vtbl_TouchRect[];
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_BufRectSrc[];
extern char vtbl_HeapArrayChar[];
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
extern char _ZTVN2vt7U16Buf2E[];
extern char _ZTVN2vt9U16Buf120E[];
extern char vtbl_WindowMode4[];
extern char vtbl_WindowMode3[];
extern char vtbl_WindowMode2[];
extern char vtbl_ArrayU8x128[];
extern char vtbl_WindowMode5[];
extern char vtbl_WindowMode1[];
extern char vtbl_WindowModeAnim[];
extern char _ZTVN2vt9U16Buf256E[];
extern char s_WindowMode3_Update_0[];
extern char vtbl_WindowMode4Menu[];
extern char vtbl_WindowMode3Menu[];
extern char vtbl_WindowMode2Base[];
extern char vtbl_WindowMode4Base[];
extern char vtbl_WindowMode3Base[];
extern char vtbl_FieldStateBase[];
extern char s_TalkCells[];
extern char s_TextBoxScreen[];
extern char s_WindowMode1Cells[];
extern char g_TouchFlags[];
extern char g_KeysHeld[];
extern char g_KeysPressed[];
extern char g_TouchY[];
extern char g_KeysRepeated[];
extern char g_TouchX[];
void SizeBase_Construct(void *self, int width, int height);
void *ArrayU16x768_Construct(void *self);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void BufRect_Blit(void *dst, void *src);
void IArrayChar_DtorBody(void *self);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void CellSprite_SetAnimation(void *self, void *a1, int a2, int a3);
void ArrayU16x4_Construct(void *self);
WindowMode1 *WindowMode1_Construct(WindowMode1 *self, BottomWindow *owner, const WindowAnyMsg &msg);
int WindowText_MeasureExpanded(const char *s, int len);
int WindowText_Expand(IArray<u8> *buf, int pos, const char *s);
void WindowMode2_BuildText(WindowMode2 *self, int a1);
WindowMode2 *WindowMode2_Construct(WindowMode2 *self, BottomWindow *owner, const WinU32x2 &text);
BOOL WindowMode2_DrawChar16(WindowMode2 *self, u16 code);
BOOL WindowMode2_DrawChar8(WindowMode2 *self, int c);
WindowMode3 *WindowMode3_Construct(WindowMode3 *self, BottomWindow *owner, const WinU32x8 &data);
WindowMode4 *WindowMode4_Construct(WindowMode4 *self, BottomWindow *owner, const WinU32x7 &data);
WindowMode5 *WindowMode5_Construct(WindowMode5 *self, BottomWindow *owner);
void ScreenBuf_BlitClipped(ScreenBuf *self, ScreenBuf *src, int x, int y);
WindowMode2 *WindowMode2_ConstructBase(WindowMode2 *self, int id, BottomWindow *owner, const WinU32x2 &text);
WindowMode3 *WindowMode3_ConstructMenu(WindowMode3 *self, int id, BottomWindow *owner, const WindowMode3Data &data);
WindowMode4 *WindowMode4_ConstructMenu(WindowMode4 *self, int id, BottomWindow *owner, const WindowMode4Data &data);
WindowMode3 *WindowMode3_ConstructBase(WindowMode3 *self, int id, BottomWindow *owner, const WindowMode3Data &data);
WindowMode4 *WindowMode4_ConstructBase(WindowMode4 *self, int id, BottomWindow *owner, const WindowMode4Data &data);
int GameVar_Get(int id);
const char *EntityName_Get(int index);
const char *TextSlot_Lookup(int slot);
const char *_Z14Entity_GetNamei(int entity);
void PlayerTitle_Format(char *buf);
const char *AnimalText_GetVariant(int a0);
BOOL Font_HasChar16(u16 code);
BOOL Font_DrawChar8(u32 *tiles, int c, const struct TextStyleColors *colors);
BOOL Font_DrawChar16(u32 *tiles, u16 code, const struct TextStyleColors *colors);
void _Znam(void);
int Sound_PlaySeq(int se, int a1);
void MIi_CpuClearFast(u32 data, void *dst, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void *memset(void *dst, int c, u32 n);

// 0x0202258c
BottomWindow *BottomWindow_Construct(BottomWindow *self) {
    self->vtable = vtbl_BottomWindow;
    self->unk4 = -1;
    self->unk8 = -1;
    SCREEN_CONSTRUCT(*(U16Buf<768> *)self->screen);
    self->mainScreen = 0;
    int n = self->ScreenArr()->Size();
    u16 *p = self->ScreenArr()->Begin();
    for (; n != 0; n--) {
        *p++ = 0;
    }
    BottomWindow_CreateMode(self, 0, &WindowNoneMsg());
    return self;
}

/* Shows a text message (mode 2; through the opening mode 1 unless a message/menu mode is active). */
// 0x0202266c
BOOL BottomWindow_ShowText(BottomWindow *self, const StateMsgArg &text) {
    BottomWindow_ChangeMode(self, IsMessageMode(BottomWindow_GetMode(self)) ? 2 : 1, WindowTextMsg(text));
    return TRUE;
}

/* Opens mode 3 with `data`. */
// 0x020226ec
BOOL BottomWindow_OpenMode3(BottomWindow *self, const WindowMode3Data &data) {
    BottomWindow_ChangeMode(self, IsMessageMode(BottomWindow_GetMode(self)) ? 3 : 1, WindowMode3Msg(data));
    return TRUE;
}

/* Opens mode 4 with `data`. */
// 0x02022774
BOOL BottomWindow_OpenMode4(BottomWindow *self, const WindowMode4Data &data) {
    BottomWindow_ChangeMode(self, IsMessageMode(BottomWindow_GetMode(self)) ? 4 : 1, WindowMode4Msg(data));
    return TRUE;
}

/* Replaces the current mode. */
// 0x020227fc
void BottomWindow_ChangeMode(BottomWindow *self, int mode, const WindowModeMsg &msg) {
    BottomWindow_DestroyMode(self);
    BottomWindow_CreateMode(self, mode, &msg);
}

/* Placement constructions of the window modes (the constructors are the C functions). */
struct NewWindowMode0 {
    NewWindowMode0(BottomWindow *o) { WindowMode0_Construct((WindowMode *)this, o); }
};
struct NewWindowMode1 {
    NewWindowMode1(BottomWindow *o, const WindowModeMsg *m) {
        WindowMode1_Construct((WindowMode1 *)this, o, *(const WindowAnyMsg *)m);
    }
};
struct NewWindowMode2 {
    NewWindowMode2(BottomWindow *o, const WinU32x2 &t) { WindowMode2_Construct((WindowMode2 *)this, o, t); }
};
struct NewWindowMode3 {
    NewWindowMode3(BottomWindow *o, const WinU32x8 &d) { WindowMode3_Construct((WindowMode3 *)this, o, d); }
};
struct NewWindowMode4 {
    NewWindowMode4(BottomWindow *o, const WinU32x7 &d) { WindowMode4_Construct((WindowMode4 *)this, o, d); }
};
struct NewWindowMode5 {
    NewWindowMode5(BottomWindow *o) { WindowMode5_Construct((WindowMode5 *)this, o); }
};

// 0x02022824
void BottomWindow_CreateMode(BottomWindow *self, int mode, const WindowModeMsg *msg) {
    switch (mode) {
    case 1:
        new (self->mode) NewWindowMode1(self, msg);
        break;
    case 2:
        new (self->mode) NewWindowMode2(self, WinU32x2(*(const WinU32x2 *)((const WindowAnyMsg *)msg)->data));
        break;
    case 3:
        new (self->mode) NewWindowMode3(self, WinU32x8(*(const WinU32x8 *)((const WindowAnyMsg *)msg)->data));
        break;
    case 4:
        new (self->mode) NewWindowMode4(self, WinU32x7(*(const WinU32x7 *)((const WindowAnyMsg *)msg)->data));
        break;
    case 5:
        new (self->mode) NewWindowMode5(self);
        break;
    case 0:
    default:
        new (self->mode) NewWindowMode0(self);
        break;
    }
}

/* Destroys the current mode (also the destructor body of BottomWindow). */
// 0x02022974
void BottomWindow_DestroyMode(BottomWindow *self) {
    self->Mode()->~WindowMode();
}

/* WindowMode D1 (vtable vtbl_WindowMode) */
// 0x02022990
void *WindowMode_Dtor(void *self) {
    return self;
}

/* Current mode number. */
// 0x02022994
int BottomWindow_GetMode(BottomWindow *self) {
    return self->Mode()->id;
}

// 0x0202299c
int BottomWindow_Update(BottomWindow *self) {
    return self->Mode()->vfunc08();
}

/* WindowMode slot 2 default */
// 0x020229b8
int WindowMode_DefaultVfunc08(WindowMode *self) {
    return 0;
}

// 0x020229c0
void BottomWindow_Draw(BottomWindow *self) {
    self->Mode()->vfunc0C();
}

/* WindowMode slot 3 default */
// 0x020229dc
void WindowMode_DefaultVfunc0C(WindowMode *self) {
}

/* Flushes the screen buffer and loads it into BG3 of the window's screen. */
// 0x020229e0
void BottomWindow_LoadScreen(BottomWindow *self) {
    u32 size = self->ScreenArr()->Size() * 2;
    DC_FlushRange(&self->ScreenArr()->At(0), size);
    ScreenBuf_Load(self->screen, self->mainScreen ? GX_LoadBG3Scr : GXS_LoadBG3Scr, 0);
    self->Mode()->vfunc10();
}

/* WindowMode slot 4 default */
// 0x02022a58
void WindowMode_DefaultVfunc10(WindowMode *self) {
}

// 0x02022a5c
void BottomWindow_ModeVfunc14(BottomWindow *self) {
    self->Mode()->vfunc14();
}

/* WindowMode slot 5 default */
// 0x02022a78
void WindowMode_DefaultVfunc14(WindowMode *self) {
}

/* Clears the whole window area (s_WindowMode_DefaultVfunc14_1.clearAll). */
// 0x02022a7c
void BottomWindow_ClearAll(BottomWindow *self) {
    ScreenBuf_CopyRectFrom(self->screen, s_WindowClearTile, WinRect(view10::s_WindowMode_DefaultVfunc14_1.rect));
}

/* Clears the inside of the window frame (s_WindowMode_DefaultVfunc14_1.clearInner). */
// 0x02022ad4
void BottomWindow_ClearInner(BottomWindow *self) {
    ScreenBuf_CopyRectFrom(self->screen, s_WindowInnerTile, WinRect(view20::s_WindowMode_DefaultVfunc14_1.rect));
}

/* TRUE while a text message (mode 2) is shown and not finished. */
// 0x02022b2c
BOOL BottomWindow_IsTextShowing(BottomWindow *self) {
    if (BottomWindow_GetMode(self) == 2) {
        return *(int *)(self->mode + 0x16D4) != 5;
    }
    return FALSE;
}

/* Mode 0 (closed window) constructor: clears the window area. */
// 0x02022b60
WindowMode *WindowMode0_Construct(WindowMode *self, BottomWindow *owner) {
    *(void **)self = vtbl_WindowMode;
    self->id = 0;
    self->owner = owner;
    *(void **)self = vtbl_WindowMode0;
    BottomWindow_ClearAll(self->owner);
    return self;
}

// 0x02022b9c
WindowMode1 *WindowMode1_Construct(WindowMode1 *self, BottomWindow *owner, const WindowAnyMsg &msg) {
    *(void **)self = vtbl_WindowMode;
    self->id = 1;
    self->owner = owner;
    *(void **)self = vtbl_WindowModeAnim;
    *(int *)self->unkC = 0;
    U16BUF_CONSTRUCT_(*(U16Buf<256> *)(self->unkC + 4), 256, 0x20, 8, ArrayU16x256_Construct, (_ZTVN2vt9U16Buf256E + 0x8), (_ZTVN2vt9U16Buf256E + 0x2c));
    *(void **)self = vtbl_WindowMode1;
    self->msg.vtable = vtbl_WindowModeMsg;
    self->msg.mode = msg.mode;
    self->msg.kind = msg.kind;
    *(WinU32x8 *)self->msg.data = *(const WinU32x8 *)msg.data;
    MIi_CpuCopyFast(s_TextBoxScreen, &self->owner->ScreenArr()->At(0), s_WindowMode1Cells - s_TextBoxScreen);
    return self;
}

/* ArrU16Buf<256> D1 (vtable _ZTVN2vt9U16Buf256E) */
// 0x02022c84
void *_ZN2vt9U16Buf256D1Ev(void *self) {
    IArrayU16_DtorBody((u8 *)self + 0xC);
    SizeBase_Dtor(self);
    return self;
}

/* slot 3 (vtable vtbl_WindowMode1) */
// 0x02022ca4
void WindowMode1_Draw(WindowMode *self) {
}

/* Mode 1 (vtable vtbl_WindowMode1) slot 5: switches to the requested mode. */
// 0x02022ca8
void WindowMode1_SwitchToNext(WindowMode1 *self) {
    BottomWindow_ChangeMode(self->owner, self->msg.mode, self->msg);
}

// 0x02022cc4
int WindowMode2_MapModeA(int x) {
    switch (x) {
    case 1:
        return 11;
    case 2:
        return 5;
    case 3:
    default:
        return 1;
    }
}

// 0x02022cf4
int WindowMode2_MapModeB(int x) {
    return (x == 0) ? 9 : 1;
}

// 0x02022d04
int WindowText_MeasureExpanded(const char *s, int len) {
    while (*s != 0) {
        u32 hi = (u8)s[0];
        u32 lo = (u8)s[1];
        if (Font_HasChar16((u16)((hi << 8) | lo))) {
            s += 2;
            len += 2;
            continue;
        }
        if (hi == 0xff) {
            switch (lo) {
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
                len = WindowText_MeasureExpanded(TextSlot_Lookup(lo & 0xf), len);
                break;
            case 0x24: len = WindowText_MeasureExpanded(EntityName_Get(1), len); break;
            case 0x25: len = WindowText_MeasureExpanded(EntityName_Get(4), len); break;
            case 0x26: len = WindowText_MeasureExpanded(EntityName_Get(5), len); break;
            case 0x27: len = WindowText_MeasureExpanded(EntityName_Get(6), len); break;
            case 0x28: len = WindowText_MeasureExpanded(EntityName_Get(0), len); break;
            case 0x29: len = WindowText_MeasureExpanded(EntityName_Get(2), len); break;
            case 0x2A: len = WindowText_MeasureExpanded(EntityName_Get(3), len); break;
            case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
            case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
            case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
            case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                len = WindowText_MeasureExpanded(EntityName_Get(lo - 0x24), len);
                break;
            case 0x47:
                len += 0x14;
                break;
            case 0x48: case 0x49: case 0x4A: case 0x4B:
                len = WindowText_MeasureExpanded(_Z14Entity_GetNamei(GameVar_Get(0x9a)), len);
                break;
            case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                len = WindowText_MeasureExpanded(AnimalText_GetVariant(GameVar_Get(0x9a)), len);
                break;
            case 0x50: len = WindowText_MeasureExpanded(EntityName_Get(0x23), len); break;
            case 0x52: len = WindowText_MeasureExpanded(EntityName_Get(0x24), len); break;
            case 0x53: len = WindowText_MeasureExpanded(EntityName_Get(0x25), len); break;
            }
            s += 2;
        } else {
            s += 1;
            len += 1;
        }
    }
    return len;
}

/* `hi` is `(u8)c` of the loop-test character (a CSE temp created after the &title hoist, like the ROM's r5). */
// 0x02022fbc
int WindowText_Expand(IArray<u8> *buf, int pos, const char *s) {
    char c;
    while ((c = *s) != 0) {
        u8 lo = s[1];
        if (Font_HasChar16((u16)(((u8)c << 8) | lo))) {
            buf->At(pos) = (u8)c;
            buf->At(pos + 1) = lo;
            pos += 2;
            s += 2;
        } else if ((u8)c == 0xff) {
            switch (lo) {
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
                pos = WindowText_Expand(buf, pos, TextSlot_Lookup(lo & 0xf));
                break;
            case 0x24: pos = WindowText_Expand(buf, pos, EntityName_Get(1)); break;
            case 0x25: pos = WindowText_Expand(buf, pos, EntityName_Get(4)); break;
            case 0x26: pos = WindowText_Expand(buf, pos, EntityName_Get(5)); break;
            case 0x27: pos = WindowText_Expand(buf, pos, EntityName_Get(6)); break;
            case 0x28: pos = WindowText_Expand(buf, pos, EntityName_Get(0)); break;
            case 0x29: pos = WindowText_Expand(buf, pos, EntityName_Get(2)); break;
            case 0x2A: pos = WindowText_Expand(buf, pos, EntityName_Get(3)); break;
            case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
            case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
            case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
            case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                pos = WindowText_Expand(buf, pos, EntityName_Get(lo - 0x24));
                break;
            case 0x47: {
                WinCharBuf title(0x14);
                PlayerTitle_Format(title.data);
                pos = WindowText_Expand(buf, pos, title.data);
                break;
            }
            case 0x48: case 0x49: case 0x4A: case 0x4B:
                pos = WindowText_Expand(buf, pos, _Z14Entity_GetNamei(GameVar_Get(0x9a)));
                break;
            case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                pos = WindowText_Expand(buf, pos, AnimalText_GetVariant(GameVar_Get(0x9a)));
                break;
            case 0x50: pos = WindowText_Expand(buf, pos, EntityName_Get(0x23)); break;
            case 0x52: pos = WindowText_Expand(buf, pos, EntityName_Get(0x24)); break;
            case 0x53: pos = WindowText_Expand(buf, pos, EntityName_Get(0x25)); break;
            }
            s += 2;
        } else {
            buf->At(pos) = (u8)c;
            pos += 1;
            s += 1;
        }
    }
    return pos;
}


// 0x0202339c
void WindowText_ExpandToBuffer(int a0, IArray<u8> *buf) {
    int n = buf->Size();
    memset(buf->Begin(), ((u8 *)&s_WindowMode_DefaultVfunc14_1)[0x30], n);
    WindowText_Expand(buf, 0, (const char *)a0);
}

}  // extern "C"
struct W2ArrBuf {
    void *vtable;
    u8 arr[0x80];
    W2ArrBuf() { vtable = vtbl_ArrayU8x128; }
};
struct W2HeapBuf {
    void *vtable;
    u32 count;
    u8 *data;
    W2HeapBuf(u32 n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = 0;
        data = new u8[n];
    }
};
extern "C" {
// 0x020233f4
/* The text buffer address is spelled three ways (placement-new arms, Size/Begin, Expand): the front
   end CSEs only identical spellings, so the arms keep their own address, Size/Begin share one
   `self + 0x16F4` temp (split by the back end into the `self + 0x2f4` base in r6, numbered after the
   Size() result) and Expand recomputes it from self (the post-RA `mov r0, r6`). */
void WindowMode2_BuildText(WindowMode2 *self, int a1) {
    u32 n = WindowText_MeasureExpanded((const char *)a1, 0) + 2;
    u32 size = RoundUp4(&n);
    if (size <= 0x80) {
        new (WIN_TEXT(self)) W2ArrBuf;
    } else {
        new (WIN_TEXT(self)) W2HeapBuf(size);
    }
    int sz = ((IArray<u8> *)&((u8 *)self)[0x16F4])->Size();
    memset(((IArray<u8> *)&((u8 *)self)[0x16F4])->Begin(), ((u8 *)&s_WindowMode_DefaultVfunc14_1)[0x31], sz);
    WindowText_Expand((IArray<u8> *)((u32)self + 0x16F4), 0, (const char *)a1);
}

// 0x020234b8
u32 RoundUp4(const u32 *v) {
    return RoundUpPow2(v, 4);
}

/* *v rounded up to a multiple of n (a power of two). */
// 0x020234c8
u32 RoundUpPow2(const u32 *v, u32 n) {
    return (*v + (n - 1)) & ~(n - 1);
}

// 0x020234e0
WindowMode2 *WindowMode2_Construct(WindowMode2 *self, BottomWindow *owner, const WinU32x2 &text) {
    WindowMode2_ConstructBase(self, 2, owner, text);
    *(void **)self = vtbl_WindowMode2;
    {
        UiButton *p = (UiButton *)self->button1694;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0xF4, 0x38);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -10;
        p->touch.y = -18;
        p->touch.w = 0x14;
        p->touch.h = 0x12;
        p->touch.state = 0;
        *(void **)self->button1694 = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    ((int *)&self->state)[0] = 0;
    ((int *)&self->state)[1] = 0;
    ((int *)&self->state)[2] = 0;
    ((int *)&self->state)[3] = 0;
    ((int *)&self->state)[4] = 0;
    ((int *)&self->state)[5] = 0;
    ((int *)&self->state)[6] = WindowMode2_MapModeA(((s8 *)self->unkC)[4]);
    ((int *)&self->state)[7] = WindowMode2_MapModeB(((s8 *)self->unkC)[4]);
    BottomWindow_ClearInner(self->owner);
    CellSprite_SetAnimation(self->button1694, s_WindowMode1Cells, 0, 0);
    UiPos_SetShown((UiPos *)(self->button1694 + 4), 0);
    WindowMode2_BuildText(self, *(int *)self->unkC);
    return self;
}

// 0x02023608
BOOL WindowMode2_Update(WindowMode2 *self) {
    int touched = ((WinButtonV *)self->button1694)->Update();
    BOOL next = ((*(u16 *)g_KeysPressed & 0xFF3) | touched) ? 1 : 0;
    BOOL held = (*(u16 *)g_KeysHeld & 0xFF3) ? 1 : 0;
    switch (self->state) {
    case 2:
        if (self->unkC[5] & next) {
            switch (WIN_TEXT(self)->At(++self->textPos)) {
            case 0:
                self->state = 5;
                break;
            case 0xA:
                self->state = 3;
                break;
            case 0xC:
                self->state = 4;
                break;
            default:
                self->state = 1;
                break;
            }
        }
        break;
    case 1:
        if (held) {
            self->delayCounter = self->delay;
        }
        break;
    }
    return self->unkC[5] && self->state != 5;
}


#pragma opt_strength_reduction off
// 0x02023734
/* `row += 1; row %= 3;` (a u32 & reference) in case 0xA and `self->tileRow += 1; self->tileRow %= 3;` in case 3 give the ROM's (row + 1) register. The opt_strength_reduction-off region of DrawChar16 starts here: with it on, the front end hoists the text base `self + 0x16F4` into its preheader ahead of the back end's field-address hoists (r8/r7/r6). */
void WindowMode2_Draw(WindowMode2 *self) {
    ((WinButtonV *)self->button1694)->Draw();
    UiPos_SetShown((UiPos *)(self->button1694 + 4), 0);
    switch (self->state) {
    case 0: {
        BOOL stop = FALSE;
        for (u32 i = 0; i < self->charsPerFrame; i++) {
            u8 c = WIN_TEXT(self)->At(self->textPos);
            u8 c2 = WIN_TEXT(self)->At(self->textPos + 1);
            if (WindowMode2_DrawChar16(self, (u16)((c << 8) | c2))) {
                continue;
            }
            if (WindowMode2_DrawChar8(self, c)) {
                continue;
            }
            switch (c) {
            case 0:
                self->state = 5;
                stop = TRUE;
                break;
            case 0xA:
                if (self->tileY < 4) {
                    self->tileCol = 0;
                    self->delayCounter = 0;
                    u32 &row = self->tileRow;
                    row += 1;
                    row %= 3;
                    self->tileY += 2;
                    self->textPos += 1;
                } else {
                    self->state = 3;
                    stop = TRUE;
                }
                break;
            case 0xC:
                self->state = 4;
                stop = TRUE;
                break;
            case 5:
                self->state = 2;
                stop = TRUE;
                break;
            }
            if (stop) {
                break;
            }
        }
        if (!stop) {
            self->delayCounter = 0;
            self->state = 1;
        }
        break;
    }
    case 1:
        if (++self->delayCounter >= self->delay) {
            Sound_PlaySeq(0x69, 2);
            self->state = 0;
        }
        break;
    case 2:
        UiPos_SetShown((UiPos *)(self->button1694 + 4), 1);
        break;
    case 3: {
        self->textPos++;
        self->tileCol = 0;
        self->delayCounter = 0;
        self->tileRow += 1;
        self->tileRow %= 3;
        WinU16Buf120 buf;
        ScreenBuf_BlitClipped((ScreenBuf *)self->owner->screen, (ScreenBuf *)&buf, 1, 3);
        ScreenBuf_Blit(self->owner->screen, &buf, 1, 1);
        ScreenBuf_CopyRectFrom(self->owner->screen, s_WindowInnerTile, WinRect(view34::s_WindowMode_DefaultVfunc14_1.rect));
        IArrayU16_DtorBody(buf.arr);
        SizeBase_Dtor(&buf);
        self->state = 0;
        break;
    }
    case 4:
        self->textPos++;
        self->tileCol = 0;
        self->tileY = 0;
        self->tileRow = 0;
        self->delayCounter = 0;
        BottomWindow_ClearInner(self->owner);
        Sound_PlaySeq(0x6a, 2);
        self->state = 0;
        break;
    }
    SpriteMgr_AddDefault((int)(self->button1694 + 4));
}


// 0x02023ae4
BOOL WindowMode2_DrawChar16(WindowMode2 *self, u16 code) {
    int tile = self->tileCol * 2 + self->tileRow * 0x3C;
    if (Font_DrawChar16((u32 *)(self->tiles + tile * 0x20), code,
                        (const TextStyleColors *)&WinColors(1, 2, 3, 4))) {
        WinU16Buf4 buf;
        for (int i = 0; (u32)i < 4; i++) {
            buf.Arr()->At(i) = (i + (tile + 0x14C)) & 0x3FF;
        }
        ScreenBuf_Blit(self->owner->screen, &buf, self->tileCol + 1, self->tileY + 1);
        self->tileCol += 2;
        self->textPos += 2;
        IArrayU16_DtorBody(buf.arr);
        SizeBase_Dtor(&buf);
        return TRUE;
    }
    return FALSE;
}
#pragma opt_strength_reduction reset

// 0x02023c28
BOOL WindowMode2_DrawChar8(WindowMode2 *self, int c) {
    int tile = self->tileCol * 2 + self->tileRow * 0x3C;
    if (Font_DrawChar8((u32 *)(self->tiles + tile * 0x20), c,
                       (const TextStyleColors *)&WinColors(1, 2, 3, 4))) {
        WinU16Buf2 buf;
        for (int i = 0; (u32)i < 2; i++) {
            buf.Arr()->At(i) = (i + (tile + 0x14C)) & 0x3FF;
        }
        ScreenBuf_Blit(self->owner->screen, &buf, self->tileCol + 1, self->tileY + 1);
        self->tileCol += 1;
        self->textPos += 1;
        IArrayU16_DtorBody(buf.arr);
        SizeBase_Dtor(&buf);
        return TRUE;
    }
    return FALSE;
}

/* ArrU16Buf<2> D1 (vtable _ZTVN2vt7U16Buf2E) */
// 0x02023d6c
void *_ZN2vt7U16Buf2D1Ev(void *self) {
    IArrayU16_DtorBody((u8 *)self + 0xC);
    SizeBase_Dtor(self);
    return self;
}

}  // extern "C"

// 0x02023d8c
template <> u16 &Array<u16, 2>::At(int i) { return m[i]; }

extern "C" {

// 0x02023d98
void SpriteMgr_AddDefault(int x) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, x, 0);
}

/* ArrU16Buf<120> D1 (vtable _ZTVN2vt9U16Buf120E) */
// 0x02023dbc
void *_ZN2vt9U16Buf120D1Ev(void *self) {
    IArrayU16_DtorBody((u8 *)self + 0xC);
    SizeBase_Dtor(self);
    return self;
}

/* WindowMode2 slot 5: closes the window (mode 5) when the message is finished. */
// 0x02023ddc
void WindowMode2_CloseWhenDone(WindowMode2 *self) {
    if (self->state == 5 && self->unk12) {
        BottomWindow_ChangeMode(self->owner, 5, WindowNoneMsg());
    }
}

/* Draws menu entry `i` (3 rows per column) with text `text`. */
static inline void WinMode3_DrawEntry(WindowMode3 *self, TextPrinter *printer, u32 i) {
    WinHeapBuf buf(0x28);
    int size = buf.Arr()->Size();
    memset(buf.Arr()->Begin(), ((u8 *)&s_WindowMode_DefaultVfunc14_1)[0x44], size);
    WindowText_Expand(buf.Arr(), 0, (const char *)((WindowMode3Data *)self->unkC)->unk4.w[i]);
    TextPrinter_Printf(printer, (i / 3) * 16 + 3, (i % 3) * 2 + 1, (const char *)&buf.Arr()->At(0));
}

// 0x02023e3c
WindowMode3 *WindowMode3_Construct(WindowMode3 *self, BottomWindow *owner, const WinU32x8 &data) {
    WindowMode3_ConstructMenu(self, 3, owner, (const WindowMode3Data &)data);
    *(void **)self = vtbl_WindowMode3;
    BottomWindow_ClearInner(self->owner);
    TextPrinter printer;
    TextPrinter_Construct(&printer, self->owner->screen, 0x14C, self->tiles, &WinStyle(0, 1, 2, 3, 4));
    for (u32 i = 0; i < ((WindowMode3Data *)self->unkC)->unk0; i++) {
        WinMode3_DrawEntry(self, &printer, i);
    }
    return self;
}

/* Draws menu entry `i` (2 rows per column). */
static inline void WinMode4_DrawEntry(WindowMode4 *self, TextPrinter *printer, u32 i) {
    WinHeapBuf buf(0x28);
    int size = buf.Arr()->Size();
    memset(buf.Arr()->Begin(), ((u8 *)&s_WindowMode_DefaultVfunc14_1)[0x46], size);
    WindowText_Expand(buf.Arr(), 0, (const char *)((WindowMode4Data *)self->unkC)->unk8.w[i]);
    TextPrinter_Printf(printer, (i / 2) * 16 + 3, (i % 2) * 2 + 3, (const char *)&buf.Arr()->At(0));
}

// 0x02023fd8
WindowMode4 *WindowMode4_Construct(WindowMode4 *self, BottomWindow *owner, const WinU32x7 &data) {
    WindowMode4_ConstructMenu(self, 4, owner, (const WindowMode4Data &)data);
    *(void **)self = vtbl_WindowMode4;
    BottomWindow_ClearInner(self->owner);
    TextPrinter printer;
    TextPrinter_Construct(&printer, self->owner->screen, 0x14C, self->tiles, &WinStyle(0, 1, 2, 3, 4));
    {
        WinHeapBuf buf(0x28);
        int size = buf.Arr()->Size();
        memset(buf.Arr()->Begin(), ((u8 *)&s_WindowMode_DefaultVfunc14_1)[0x45], size);
        WindowText_Expand(buf.Arr(), 0, (const char *)((WindowMode4Data *)self->unkC)->unk0);
        TextPrinter_Printf(&printer, 1, 1, (const char *)&buf.Arr()->At(0));
    }
    for (u32 i = 0; i < ((WindowMode4Data *)self->unkC)->unk4; i++) {
        WinMode4_DrawEntry(self, &printer, i);
    }
    return self;
}

// 0x02024218
WindowMode5 *WindowMode5_Construct(WindowMode5 *self, BottomWindow *owner) {
    *(void **)self = vtbl_WindowMode;
    self->id = 5;
    self->owner = owner;
    *(void **)self = vtbl_WindowModeAnim;
    self->unkC = 0;
    U16BUF_CONSTRUCT_(self->buf, 256, 0x20, 8, ArrayU16x256_Construct, (_ZTVN2vt9U16Buf256E + 0x8), (_ZTVN2vt9U16Buf256E + 0x2c));
    *(void **)self = vtbl_WindowMode5;
    BottomWindow_ClearAll(self->owner);
    return self;
}

/* slot 3 (vtable vtbl_WindowMode5) */
// 0x020242a0
void WindowMode5_Draw(WindowMode *self) {
}

/* Mode slot 5 (vtable vtbl_WindowMode5): closes the window (mode 0). */
// 0x020242a4
void WindowMode5_Close(WindowMode *self) {
    BottomWindow_ChangeMode(self->owner, 0, WindowNoneMsg());
}

/* ArrU16Buf<2> D0 */
// 0x020242e0
void *_ZN2vt7U16Buf2D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* ArrU16Buf<120> D0 */
// 0x020242f4
void *_ZN2vt9U16Buf120D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 (vtable vtbl_WindowMode4) */
// 0x02024308
void *WindowMode4_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode4) */
// 0x0202431c
void *WindowMode4_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode3) */
// 0x02024320
void *WindowMode3_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode3) */
// 0x02024334
void *WindowMode3_Dtor(void *self) {
    return self;
}

/* Array<u8, 128> D1 (vtable vtbl_ArrayU8x128) */
// 0x02024338
void *ArrayU8x128_Dtor(void *self) {
    return self;
}

/* Array<u8, 128> D0 */
// 0x0202433c
void *ArrayU8x128_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 (vtable vtbl_WindowMode5) */
// 0x02024350
void *WindowMode5_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode5) */
// 0x02024364
void *WindowMode5_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode1) */
// 0x02024368
void *WindowMode1_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode1) */
// 0x0202437c
void *WindowMode1_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowModeAnim) */
// 0x02024380
void *WindowModeAnim_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowModeAnim) */
// 0x02024394
void *WindowModeAnim_Dtor(void *self) {
    return self;
}

/* ArrU16Buf<256> D0 */
// 0x02024398
void *_ZN2vt9U16Buf256D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 (vtable vtbl_WindowMode0) */
// 0x020243ac
void *WindowMode0_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode0) */
// 0x020243c0
void *WindowMode0_Dtor(void *self) {
    return self;
}

}  // extern "C"

// 0x020243c4
template <> int Array<u16, 256>::Offset() const { return 0; }

// 0x020243cc
template <> const u16 &Array<u16, 256>::At(int i) const { return m[i]; }

// 0x020243d8
template <> u16 &Array<u16, 256>::At(int i) { return m[i]; }

// 0x020243e4
template <> int Array<u16, 256>::Size() const { return 256; }

// 0x020243ec
template <> const u16 *Array<u16, 256>::End() const { return m + 256; }

// 0x020243f4
template <> u16 *Array<u16, 256>::End() { return m + 256; }

// 0x020243fc
template <> const u16 *Array<u16, 256>::Begin() const { return m; }

// 0x02024404
template <> u16 *Array<u16, 256>::Begin() { return m; }

extern "C" {

/* Array<u16, 256> constructor (vtable vtbl_ArrayU16x256) */
// 0x0202440c
void *ArrayU16x256_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x256;
    return self;
}

}  // extern "C"

// 0x0202441c
template <> int Array<u8, 128>::Offset() const { return 0; }

// 0x02024424
template <> const u8 &Array<u8, 128>::At(int i) const { return m[i]; }

// 0x02024430
template <> u8 &Array<u8, 128>::At(int i) { return m[i]; }

// 0x0202443c
template <> int Array<u8, 128>::Size() const { return 128; }

// 0x02024444
template <> const u8 *Array<u8, 128>::End() const { return m + 128; }

// 0x0202444c
template <> u8 *Array<u8, 128>::End() { return m + 128; }

// 0x02024454
template <> const u8 *Array<u8, 128>::Begin() const { return m; }

// 0x0202445c
template <> u8 *Array<u8, 128>::Begin() { return m; }

// 0x02024464
template <> int Array<u16, 120>::Offset() const { return 0; }

// 0x0202446c
template <> const u16 &Array<u16, 120>::At(int i) const { return m[i]; }

// 0x02024478
template <> u16 &Array<u16, 120>::At(int i) { return m[i]; }

// 0x02024484
template <> int Array<u16, 120>::Size() const { return 120; }

// 0x0202448c
template <> const u16 *Array<u16, 120>::End() const { return m + 120; }

// 0x02024494
template <> u16 *Array<u16, 120>::End() { return m + 120; }

// 0x0202449c
template <> const u16 *Array<u16, 120>::Begin() const { return m; }

// 0x020244a4
template <> u16 *Array<u16, 120>::Begin() { return m; }

extern "C" {

/* Array<u16, 120> constructor (vtable vtbl_ArrayU16x120) */
// 0x020244ac
void *ArrayU16x120_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x120;
    return self;
}

}  // extern "C"

// 0x020244bc
template <> int Array<u16, 2>::Offset() const { return 0; }

// 0x020244c4
template <> const u16 &Array<u16, 2>::At(int i) const { return m[i]; }

// 0x020244d0
template <> int Array<u16, 2>::Size() const { return 2; }

// 0x020244d8
template <> const u16 *Array<u16, 2>::End() const { return m + 2; }

// 0x020244e0
template <> u16 *Array<u16, 2>::End() { return m + 2; }

// 0x020244e8
template <> const u16 *Array<u16, 2>::Begin() const { return m; }

// 0x020244f0
template <> u16 *Array<u16, 2>::Begin() { return m; }

extern "C" {

/* Array<u16, 2> constructor (vtable vtbl_ArrayU16x2) */
// 0x020244f8
void *ArrayU16x2_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x2;
    return self;
}

/* Fills `rect` of the u16 buffer `dst` from `src`. */
// 0x02024508
void ScreenBuf_CopyRectFrom(void *dst, const u16 *src, const WinRect &rect) {
    WinBufRect r;
    BufRect_Copy(&r, &rect);
    r.vtable = vtbl_BufRectDst;
    r.buf = dst;
    BufRect_CopyFrom(&r, src);
    BufRect_DtorBody(&r);
}

// 0x02024550
void ScreenBuf_BlitClipped(ScreenBuf *self, ScreenBuf *src, int x, int y) {
    WinBufRect from;
    WinBufRect to;
    u32 w = Min<u32>(src->width, self->width - x);
    u32 h = Min<u32>(src->height, self->height - y);
    BufRect_Copy(&from, &WinRect(view470::s_WindowMode_DefaultVfunc14_1.rect.x, view470::s_WindowMode_DefaultVfunc14_1.rect.y, w, h));
    from.vtable = vtbl_BufRectDst;
    from.buf = src;
    BufRect_Copy(&to, &WinRect(x, y, w, h));
    to.vtable = vtbl_BufRectSrc;
    to.buf = self;
    BufRect_Blit(&from, &to);
    BufRect_DtorBody(&to);
    BufRect_DtorBody(&from);
}

/* ArrU16Buf<256> (vtable _ZTVN2vt9U16Buf256E): ByteSize */
// 0x02024650
int _ZNK2vt9U16Buf2568ByteSizeEv(ArrU16Buf<256> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<256>: Data() const */
// 0x02024668
const u16 *_ZNK2vt9U16Buf2564DataEv(ArrU16Buf<256> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<256>: Data() */
// 0x02024680
u16 *_ZN2vt9U16Buf2564DataEv(ArrU16Buf<256> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<256>: At(i) const */
// 0x02024698
const u16 *_ZNK2vt9U16Buf2563PtrEi(ArrU16Buf<256> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

/* ArrU16Buf<256>: At(i) */
}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x020246ac
u16 *vt::U16Buf256::Ptr(int i) {
    ArrU16Buf<256> *self = (ArrU16Buf<256> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* ArrU16Buf<120> (vtable _ZTVN2vt9U16Buf120E): ByteSize */
// 0x020246c0
int _ZNK2vt9U16Buf1208ByteSizeEv(ArrU16Buf<120> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<120>: Data() const */
// 0x020246d8
const u16 *_ZNK2vt9U16Buf1204DataEv(ArrU16Buf<120> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<120>: Data() */
// 0x020246f0
u16 *_ZN2vt9U16Buf1204DataEv(ArrU16Buf<120> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<120>: At(i) const */
// 0x02024708
const u16 *_ZNK2vt9U16Buf1203PtrEi(ArrU16Buf<120> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

/* ArrU16Buf<120>: At(i) */
}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0202471c
u16 *vt::U16Buf120::Ptr(int i) {
    ArrU16Buf<120> *self = (ArrU16Buf<120> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* ArrU16Buf<2> (vtable _ZTVN2vt7U16Buf2E): ByteSize */
// 0x02024730
int _ZNK2vt7U16Buf28ByteSizeEv(ArrU16Buf<2> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<2>: Data() const */
// 0x02024748
const u16 *_ZNK2vt7U16Buf24DataEv(ArrU16Buf<2> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<2>: Data() */
// 0x02024760
u16 *_ZN2vt7U16Buf24DataEv(ArrU16Buf<2> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<2>: At(i) const */
// 0x02024778
const u16 *_ZNK2vt7U16Buf23PtrEi(ArrU16Buf<2> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

/* ArrU16Buf<2>: At(i) */
}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0202478c
u16 *vt::U16Buf2::Ptr(int i) {
    ArrU16Buf<2> *self = (ArrU16Buf<2> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* WindowMode2 slot 4: loads the text/menu characters into BG3 (after the screen). */
// 0x020247a0
void WindowMode2_LoadChars(WindowMode2 *self) {
    DC_FlushRange(self->tiles, 0x1680);
    if (self->owner->mainScreen) {
        GX_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    } else {
        GXS_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    }
}

// 0x020247e4
WindowMode2 *WindowMode2_ConstructBase(WindowMode2 *self, int id, BottomWindow *owner, const WinU32x2 &text) {
    *(void **)self = vtbl_WindowMode;
    self->id = id;
    self->owner = owner;
    *(void **)self = vtbl_WindowMode2Base;
    *(WinU32x2 *)self->unkC = text;
    MIi_CpuClearFast(0, self->tiles, 0x1680);
    self->owner->unk4 = -1;
    return self;
}

/* WindowMode3 slot 4: loads the text/menu characters into BG3 (after the screen). */
// 0x0202483c
void WindowMode3_LoadChars(WindowMode3 *self) {
    DC_FlushRange(self->tiles, 0x1680);
    if (self->owner->mainScreen) {
        GX_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    } else {
        GXS_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    }
}

/* WindowMode4 slot 4: loads the text/menu characters into BG3 (after the screen). */
// 0x02024880
void WindowMode4_LoadChars(WindowMode4 *self) {
    DC_FlushRange(self->tiles, 0x1680);
    if (self->owner->mainScreen) {
        GX_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    } else {
        GXS_LoadBG3Char(self->tiles, 0x2980, 0x1680);
    }
}

/* WindowMode3 slot 5: closes the menu (mode 5) once an entry was confirmed. */
// 0x020248c4
void WindowMode3_CloseWhenConfirmed(WindowMode3 *self) {
    if (self->confirmed) {
        BottomWindow_ChangeMode(self->owner, 5, WindowNoneMsg());
    }
}

/* WindowMode3 slot 3: moves the cursor sprite to the selected entry (3 rows per column). */
// 0x02024914
void WindowMode3_Draw(WindowMode3 *self) {
    self->Cursor()->pos.x = ((self->selected / 3) * 16 + 3) << 11;
    self->Cursor()->pos.y = ((self->selected % 3) * 2 + 2) << 11;
    self->Cursor()->VCall2();
}

}  // extern "C"
/* TouchRect whose height is taken by reference (read in the init list, after the other stores). */
struct TouchRectH {
    void *vtable;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    TouchRectH(u16 x, u16 y, u16 w, const u16 &h) : vtable(vtbl_TouchRect), x(x), y(y), w(w), h(h) {}
    BOOL ContainsX(const u16 &px) {
        u16 right = x + w - 1;
        return InRange_U16(&px, &x, &right);
    }
    BOOL ContainsY(const u16 &py) {
        u16 bottom = y + h - 1;
        return InRange_U16(&py, &y, &bottom);
    }
    BOOL Contains(const u16 &px, const u16 &py) { return ContainsX(px) && ContainsY(py); }
};
extern "C" {
// 0x02024980
BOOL WindowMode3_Update(WindowMode3 *self) {
    ((WinButtonV *)self->cursor)->Update();
    if (((UiButton *)self->cursor)->touch.state != 2 && (*(u8 *)g_TouchFlags & 8)) {
        u32 i;
        const u16 w = (((WindowMode3Data *)self->unkC)->unk0 > 3 ? 1 : 2) * 0x70;
        for (i = 0; i < ((WindowMode3Data *)self->unkC)->unk0; i++) {
            if (TouchRectH(((i / 3) * 16 + 1) * 8, ((i % 3) * 2 + 1) * 8, w, *(u16 *)(s_WindowMode3_Update_0 + 0x6E))
                    .Contains(*(u16 *)g_TouchX, *(u16 *)g_TouchY)) {
                self->selected = i;
                self->owner->unk8 = i;
            }
        }
    } else {
        u16 trg = *(u16 *)g_KeysPressed;
        u16 keys = trg | *(u16 *)g_KeysRepeated;
        u32 old = self->selected;
        u32 col = old / 3;
        u32 row = old % 3;
        u32 rows = ((WindowMode3Data *)self->unkC)->unk0;
        if (rows > 3) {
            rows = col == 0 ? 3 : rows - 3;
        }
        if (keys & 0x40) {
            row = row == 0 ? rows - 1 : row - 1;
        } else if (keys & 0x80) {
            row = row == rows - 1 ? 0 : row + 1;
        } else if (keys & 0x30) {
            col = col == 0 ? 1 : 0;
        }
        self->selected = row + col * 3;
        if (self->selected > ((WindowMode3Data *)self->unkC)->unk0 - 1) {
            self->selected = ((WindowMode3Data *)self->unkC)->unk0 - 1;
        }
        if (self->selected != old) {
            Sound_PlaySeq(0x6B, 2);
            self->owner->unk8 = self->selected;
        } else if ((trg & 1) | (((UiButton *)self->cursor)->touch.state == 2)) {
            Sound_PlaySeq(0x65, 2);
            self->owner->unk4 = self->selected;
            self->confirmed = 1;
        }
    }
    return TRUE;
}

// 0x02024c2c
WindowMode3 *WindowMode3_ConstructMenu(WindowMode3 *self, int id, BottomWindow *owner, const WindowMode3Data &data) {
    WindowMode3_ConstructBase(self, id, owner, data);
    *(void **)self = vtbl_WindowMode3Menu;
    self->selected = ((WindowMode3Data *)self->unkC)->unk1C;
    self->confirmed = 0;
    {
        UiButton *p = (UiButton *)self->cursor;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -0x10;
        p->touch.y = -4;
        p->touch.w = 0x10;
        p->touch.h = 0x10;
        p->touch.state = 0;
        *(void **)self->cursor = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    CellSprite_SetAnimation(self->cursor, s_TalkCells, 0, 0);
    self->owner->unk8 = self->selected;
    return self;
}

/* WindowMode4 slot 5: closes the menu (mode 5) once an entry was confirmed. */
// 0x02024cfc
void WindowMode4_CloseWhenConfirmed(WindowMode4 *self) {
    if (self->confirmed) {
        BottomWindow_ChangeMode(self->owner, 5, WindowNoneMsg());
    }
}

/* WindowMode4 slot 3: moves the cursor sprite to the selected entry (2 rows per column). */
// 0x02024d4c
void WindowMode4_Draw(WindowMode4 *self) {
    self->Cursor()->pos.x = ((self->selected / 2) * 16 + 3) << 11;
    self->Cursor()->pos.y = ((self->selected % 2) * 2 + 4) << 11;
    self->Cursor()->VCall2();
}


// 0x02024d9c
BOOL WindowMode4_Update(WindowMode4 *self) {
    ((WinButtonV *)self->cursor)->Update();
    if (((UiButton *)self->cursor)->touch.state != 2 && (*(u8 *)g_TouchFlags & 8)) {
        u32 i;
        const u16 w = (((WindowMode4Data *)self->unkC)->unk4 > 2 ? 1 : 2) * 0x70;
        for (i = 0; i < ((WindowMode4Data *)self->unkC)->unk4; i++) {
            if (TouchRectH(((i / 2) * 16 + 1) * 8, ((i % 2) * 2 + 3) * 8, w, *(u16 *)(s_WindowMode3_Update_0 + 0x6C))
                    .Contains(*(u16 *)g_TouchX, *(u16 *)g_TouchY)) {
                self->selected = i;
                self->owner->unk8 = i;
            }
        }
    } else {
        u16 trg = *(u16 *)g_KeysPressed;
        u16 keys = trg | *(u16 *)g_KeysRepeated;
        u32 old = self->selected;
        u32 col = old >> 1;
        u32 row = old & 1;
        u32 rows = ((WindowMode4Data *)self->unkC)->unk4;
        if (rows > 2) {
            rows = col == 0 ? 2 : rows - 2;
        }
        if (keys & 0x40) {
            row = row == 0 ? rows - 1 : row - 1;
        } else if (keys & 0x80) {
            row = row == rows - 1 ? 0 : row + 1;
        } else if (keys & 0x30) {
            col = col == 0 ? 1 : 0;
        }
        self->selected = row + col * 2;
        if (self->selected > ((WindowMode4Data *)self->unkC)->unk4 - 1) {
            self->selected = ((WindowMode4Data *)self->unkC)->unk4 - 1;
        }
        if (self->selected != old) {
            Sound_PlaySeq(0x6B, 2);
            self->owner->unk8 = self->selected;
        } else if ((trg & 1) | (((UiButton *)self->cursor)->touch.state == 2)) {
            Sound_PlaySeq(0x65, 2);
            self->owner->unk4 = self->selected;
            self->confirmed = 1;
        }
    }
    return TRUE;
}

// 0x02025010
WindowMode4 *WindowMode4_ConstructMenu(WindowMode4 *self, int id, BottomWindow *owner, const WindowMode4Data &data) {
    WindowMode4_ConstructBase(self, id, owner, data);
    *(void **)self = vtbl_WindowMode4Menu;
    self->selected = ((WindowMode4Data *)self->unkC)->unk18;
    self->confirmed = 0;
    {
        UiButton *p = (UiButton *)self->cursor;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -0x10;
        p->touch.y = -4;
        p->touch.w = 0x10;
        p->touch.h = 0x10;
        p->touch.state = 0;
        *(void **)self->cursor = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    CellSprite_SetAnimation(self->cursor, s_TalkCells, 0, 0);
    self->owner->unk8 = self->selected;
    return self;
}

/* WindowMode D0 (vtable vtbl_WindowMode) */
// 0x020250e0
void *WindowMode_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* slot 2 (vtables vtbl_WindowMode5 / 021791a4 / 021791c4) */
// 0x020250f4
int WindowModeAnim_Update(WindowMode *self) {
    return 1;
}

// 0x020250fc
void *WindowMode2_Dtor(WindowMode2 *self) {
    *(void **)self = vtbl_WindowMode2;
    ((WinVObj *)((u8 *)self + 0x16F4))->~WinVObj();
    return self;
}

// 0x0202512c
void *WindowMode2_DeletingDtor(WindowMode2 *self) {
    *(void **)self = vtbl_WindowMode2;
    ((WinVObj *)((u8 *)self + 0x16F4))->~WinVObj();
    _ZdlPv(self);
    return self;
}

/* Array<u16, 2> D1 (vtable vtbl_ArrayU16x2) */
// 0x02025164
void *ArrayU16x2_Dtor(void *self) {
    return self;
}

/* Array<u16, 2> D0 */
// 0x02025168
void *ArrayU16x2_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 120> D1 (vtable vtbl_ArrayU16x120) */
// 0x0202517c
void *ArrayU16x120_Dtor(void *self) {
    return self;
}

/* Array<u16, 120> D0 */
// 0x02025180
void *ArrayU16x120_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode2Base) */
// 0x02025194
void *WindowMode2Base_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode2Base) */
// 0x02025198
void *WindowMode2Base_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 256> D1 (vtable vtbl_ArrayU16x256) */
// 0x020251ac
void *ArrayU16x256_Dtor(void *self) {
    return self;
}

/* Array<u16, 256> D0 */
// 0x020251b0
void *ArrayU16x256_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020251c4
WindowMode3 *WindowMode3_ConstructBase(WindowMode3 *self, int id, BottomWindow *owner, const WindowMode3Data &data) {
    *(void **)self = vtbl_WindowMode;
    self->id = id;
    self->owner = owner;
    *(void **)self = vtbl_WindowMode3Base;
    *(WinU32x8 *)self->unkC = (const WinU32x8 &)data;
    MIi_CpuClearFast(0, self->tiles, 0x1680);
    self->owner->unk4 = -1;
    return self;
}

// 0x02025220
WindowMode4 *WindowMode4_ConstructBase(WindowMode4 *self, int id, BottomWindow *owner, const WindowMode4Data &data) {
    *(void **)self = vtbl_WindowMode;
    self->id = id;
    self->owner = owner;
    *(void **)self = vtbl_WindowMode4Base;
    *(WinU32x7 *)self->unkC = (const WinU32x7 &)data;
    MIi_CpuClearFast(0, self->tiles, 0x1680);
    self->owner->unk4 = -1;
    return self;
}

/* D1 (vtable vtbl_WindowMode3Menu) */
// 0x0202527c
void *WindowMode3Menu_Dtor(void *self) {
    return self;
}

/* D1 (vtable vtbl_WindowMode4Menu) */
// 0x02025280
void *WindowMode4Menu_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode3Menu) */
// 0x02025284
void *WindowMode3Menu_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 (vtable vtbl_WindowMode4Menu) */
// 0x02025298
void *WindowMode4Menu_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode4Base) */
// 0x020252ac
void *WindowMode4Base_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode4Base) */
// 0x020252b0
void *WindowMode4Base_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 (vtable vtbl_WindowMode3Base) */
// 0x020252c4
void *WindowMode3Base_Dtor(void *self) {
    return self;
}

/* D0 (vtable vtbl_WindowMode3Base) */
// 0x020252c8
void *WindowMode3Base_DeletingDtor(void *self) {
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
void _ZN2vt9U16Buf120D1Ev(void);
void _ZN2vt9U16Buf120D0Ev(void);
void _ZN2vt9U16Buf1203PtrEi(void);
void _ZNK2vt9U16Buf1203PtrEi(void);
void _ZN2vt9U16Buf1204DataEv(void);
void _ZNK2vt9U16Buf1204DataEv(void);
void _ZNK2vt9U16Buf1208ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf120D1Ev(void);
void _ZThn12_N2vt9U16Buf120D0Ev(void);
void _ZN5ArrayItLi120EE5BeginEv(void);
void _ZNK5ArrayItLi120EE5BeginEv(void);
void _ZN5ArrayItLi120EE3EndEv(void);
void _ZNK5ArrayItLi120EE3EndEv(void);
void _ZNK5ArrayItLi120EE4SizeEv(void);
void _ZN5ArrayItLi120EE2AtEi(void);
void _ZNK5ArrayItLi120EE2AtEi(void);
void _ZNK5ArrayItLi120EE6OffsetEv(void);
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
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
void _ZN2vt9U16Buf768D1Ev(void);
void _ZN2vt9U16Buf768D0Ev(void);
void _ZN2vt9U16Buf7683PtrEi(void);
void _ZNK2vt9U16Buf7683PtrEi(void);
void _ZN2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7688ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf768D1Ev(void);
void _ZThn12_N2vt9U16Buf768D0Ev(void);
void _ZN5ArrayItLi768EE5BeginEv(void);
void _ZNK5ArrayItLi768EE5BeginEv(void);
void _ZN5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE4SizeEv(void);
void _ZN5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE6OffsetEv(void);
void WindowMode4_Dtor(void);
void WindowMode4_DeletingDtor(void);
void WindowMode4_Update(void);
void WindowMode4_Draw(void);
void WindowMode4_LoadChars(void);
void WindowMode4_CloseWhenConfirmed(void);
void WindowMode3_Dtor(void);
void WindowMode3_DeletingDtor(void);
void WindowMode3_Update(void);
void WindowMode3_Draw(void);
void WindowMode3_LoadChars(void);
void WindowMode3_CloseWhenConfirmed(void);
void WindowMode2_Dtor(void);
void WindowMode2_DeletingDtor(void);
void WindowMode2_Update(void);
void WindowMode2_Draw(void);
void WindowMode2_LoadChars(void);
void WindowMode2_CloseWhenDone(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void ArrayU8x128_Dtor(void);
void ArrayU8x128_DeletingDtor(void);
void _ZN5ArrayIhLi128EE5BeginEv(void);
void _ZNK5ArrayIhLi128EE5BeginEv(void);
void _ZN5ArrayIhLi128EE3EndEv(void);
void _ZNK5ArrayIhLi128EE3EndEv(void);
void _ZNK5ArrayIhLi128EE4SizeEv(void);
void _ZN5ArrayIhLi128EE2AtEi(void);
void _ZNK5ArrayIhLi128EE2AtEi(void);
void _ZNK5ArrayIhLi128EE6OffsetEv(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void WindowMode5_Dtor(void);
void WindowMode5_DeletingDtor(void);
void WindowModeAnim_Update(void);
void WindowMode5_Draw(void);
void WindowMode_DefaultVfunc10(void);
void WindowMode5_Close(void);
void WindowMode1_Dtor(void);
void WindowMode1_DeletingDtor(void);
void WindowMode1_Draw(void);
void WindowMode1_SwitchToNext(void);
void WindowModeAnim_Dtor(void);
void WindowModeAnim_DeletingDtor(void);
void WindowMode_DefaultVfunc0C(void);
void WindowMode_DefaultVfunc14(void);
void _ZN2vt9U16Buf256D1Ev(void);
void _ZN2vt9U16Buf256D0Ev(void);
void _ZN2vt9U16Buf2563PtrEi(void);
void _ZNK2vt9U16Buf2563PtrEi(void);
void _ZN2vt9U16Buf2564DataEv(void);
void _ZNK2vt9U16Buf2564DataEv(void);
void _ZNK2vt9U16Buf2568ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf256D1Ev(void);
void _ZThn12_N2vt9U16Buf256D0Ev(void);
void _ZN5ArrayItLi256EE5BeginEv(void);
void _ZNK5ArrayItLi256EE5BeginEv(void);
void _ZN5ArrayItLi256EE3EndEv(void);
void _ZNK5ArrayItLi256EE3EndEv(void);
void _ZNK5ArrayItLi256EE4SizeEv(void);
void _ZN5ArrayItLi256EE2AtEi(void);
void _ZNK5ArrayItLi256EE2AtEi(void);
void _ZNK5ArrayItLi256EE6OffsetEv(void);
void WindowMode0_Dtor(void);
void WindowMode0_DeletingDtor(void);
void WindowMode_DefaultVfunc08(void);
void WindowMode_Dtor(void);
void WindowMode_DeletingDtor(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void ArrayU16x4_Dtor(void);
void ArrayU16x4_DeletingDtor(void);
void ArrayU16x2_Dtor(void);
void ArrayU16x2_DeletingDtor(void);
void ArrayU16x120_Dtor(void);
void ArrayU16x120_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void WindowMode4Menu_Dtor(void);
void WindowMode4Menu_DeletingDtor(void);
void WindowMode3Menu_Dtor(void);
void WindowMode3Menu_DeletingDtor(void);
void WindowMode2Base_Dtor(void);
void WindowMode2Base_DeletingDtor(void);
void ArrayU16x256_Dtor(void);
void ArrayU16x256_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void WindowMode4Base_Dtor(void);
void WindowMode4Base_DeletingDtor(void);
void WindowMode3Base_Dtor(void);
void WindowMode3Base_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_WindowFrameScreen_0[];
extern char s_WindowFrameScreen_1[];
extern char s_WindowFrameScreen_2[];
extern char s_WindowFrameScreen_3[];
extern char s_WindowFrameScreen_4[];
extern char s_WindowFrameScreen_5[];
extern char s_WindowFrameScreen_6[];
extern char s_WindowFrameScreen_7[];
extern char s_WindowFrameScreen_8[];
#pragma explicit_zero_data on
/* Screen entry not referenced by name. */
extern const u16 data_02149e04[] = {
    0x0ff3,
};
/* Screen entry repeated over a window's inner rectangle (ScreenBuf_CopyRectFrom). */
extern const u16 s_WindowInnerTile[] = {
    1,
};
/* Screen entry 0, repeated to clear a window rectangle. */
extern const u16 s_WindowClearTile[] = {
    0, 0,
};
/* Nine window frame screens; the words after them are MenuTemplates. */
extern void *const s_WindowFrameTemplates[] = {
    (void *)s_WindowFrameScreen_0, (void *)s_WindowFrameScreen_1, (void *)s_WindowFrameScreen_2,
    (void *)s_WindowFrameScreen_3, (void *)s_WindowFrameScreen_4, (void *)s_WindowFrameScreen_5,
    (void *)s_WindowFrameScreen_6, (void *)s_WindowFrameScreen_7, (void *)s_WindowFrameScreen_8,
    NULL, (void *)0x4, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x3,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x2, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x6, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x5,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x2, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x4, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x3,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};
void *s_WindowMode_DefaultVfunc14_1[] = {
    (void *)0xffff0000, (void *)0x2, NULL,
    (void *)0x4, NULL, NULL,
    (void *)0x20, (void *)0x8, (void *)0x1,
    (void *)0x1, (void *)0x1e, (void *)0x6,
    NULL, (void *)0x1, (void *)0x5,
    (void *)0x1e, (void *)0x2, NULL,
    NULL, NULL, (void *)_ZN2vt7U16Buf4D1Ev,
    (void *)_ZN2vt7U16Buf4D0Ev, (void *)_ZN2vt7U16Buf43PtrEi, (void *)_ZNK2vt7U16Buf43PtrEi,
    (void *)_ZN2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf48ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt7U16Buf4D1Ev,
    (void *)_ZThn12_N2vt7U16Buf4D0Ev, (void *)_ZN5ArrayItLi4EE5BeginEv, (void *)_ZNK5ArrayItLi4EE5BeginEv,
    (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE4SizeEv,
    (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE6OffsetEv,
};
/* (compiler-emitted vtable here) */
#pragma section u2_data2 begin
void *data_02178fc8[] = {
    NULL, NULL, (void *)HeapArrayChar_Dtor,
    (void *)HeapArrayChar_DeletingDtor, (void *)HeapArrayChar_Begin, (void *)HeapArrayChar_BeginConst,
    (void *)HeapArrayChar_End, (void *)HeapArrayChar_EndConst, (void *)HeapArrayChar_Size,
    (void *)HeapArrayChar_At, (void *)HeapArrayChar_AtConst, (void *)HeapArrayChar_Offset,
    NULL, NULL, (void *)IArrayChar_Dtor,
    (void *)IArrayChar_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi,
    (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
};
void *vtbl_WindowMode4[] = {
    (void *)WindowMode4_Dtor, (void *)WindowMode4_DeletingDtor, (void *)WindowMode4_Update,
    (void *)WindowMode4_Draw, (void *)WindowMode4_LoadChars, (void *)WindowMode4_CloseWhenConfirmed,
    NULL, NULL,
};
void *vtbl_WindowMode3[] = {
    (void *)WindowMode3_Dtor, (void *)WindowMode3_DeletingDtor, (void *)WindowMode3_Update,
    (void *)WindowMode3_Draw, (void *)WindowMode3_LoadChars, (void *)WindowMode3_CloseWhenConfirmed,
    NULL, NULL,
};
void *vtbl_WindowMode2[] = {
    (void *)WindowMode2_Dtor, (void *)WindowMode2_DeletingDtor, (void *)WindowMode2_Update,
    (void *)WindowMode2_Draw, (void *)WindowMode2_LoadChars, (void *)WindowMode2_CloseWhenDone,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL,
};
void *vtbl_ArrayU8x128[] = {
    (void *)ArrayU8x128_Dtor, (void *)ArrayU8x128_DeletingDtor, (void *)_ZN5ArrayIhLi128EE5BeginEv,
    (void *)_ZNK5ArrayIhLi128EE5BeginEv, (void *)_ZN5ArrayIhLi128EE3EndEv, (void *)_ZNK5ArrayIhLi128EE3EndEv,
    (void *)_ZNK5ArrayIhLi128EE4SizeEv, (void *)_ZN5ArrayIhLi128EE2AtEi, (void *)_ZNK5ArrayIhLi128EE2AtEi,
    (void *)_ZNK5ArrayIhLi128EE6OffsetEv, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_WindowMode5[] = {
    (void *)WindowMode5_Dtor, (void *)WindowMode5_DeletingDtor, (void *)WindowModeAnim_Update,
    (void *)WindowMode5_Draw, (void *)WindowMode_DefaultVfunc10, (void *)WindowMode5_Close,
    NULL, NULL,
};
void *vtbl_WindowMode1[] = {
    (void *)WindowMode1_Dtor, (void *)WindowMode1_DeletingDtor, (void *)WindowModeAnim_Update,
    (void *)WindowMode1_Draw, (void *)WindowMode_DefaultVfunc10, (void *)WindowMode1_SwitchToNext,
    NULL, NULL,
};
void *vtbl_WindowModeAnim[] = {
    (void *)WindowModeAnim_Dtor, (void *)WindowModeAnim_DeletingDtor, (void *)WindowModeAnim_Update,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode_DefaultVfunc10, (void *)WindowMode_DefaultVfunc14,
};
#pragma section u2_data2 end
/* (compiler-emitted vtable here) */
#pragma section u2_data3 begin
u32 data_02179230[] = {
    0x00000000, 0x00000000,
};
void *vtbl_WindowMode0[] = {
    (void *)WindowMode0_Dtor, (void *)WindowMode0_DeletingDtor, (void *)WindowMode_DefaultVfunc08,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode_DefaultVfunc10, (void *)WindowMode_DefaultVfunc14,
    NULL, NULL,
};
void *vtbl_WindowMode[] = {
    (void *)WindowMode_Dtor, (void *)WindowMode_DeletingDtor, (void *)WindowMode_DefaultVfunc08,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode_DefaultVfunc10, (void *)WindowMode_DefaultVfunc14,
    NULL, NULL, (void *)WindowModeMsg_Dtor,
    (void *)WindowModeMsg_DeletingDtor, NULL,
};
void *s_WindowMode3_Update_0[] = {
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
    (void *)0x100010, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
    (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)TouchRect_Dtor,
    (void *)TouchRect_DeletingDtor, NULL, NULL,
    (void *)ArrayU16x4_Dtor, (void *)ArrayU16x4_DeletingDtor, (void *)_ZN5ArrayItLi4EE5BeginEv,
    (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL, NULL,
};
void *vtbl_ArrayU16x2[] = {
    (void *)ArrayU16x2_Dtor, (void *)ArrayU16x2_DeletingDtor, (void *)_ZN5ArrayItLi2EE5BeginEv,
    (void *)_ZNK5ArrayItLi2EE5BeginEv, (void *)_ZN5ArrayItLi2EE3EndEv, (void *)_ZNK5ArrayItLi2EE3EndEv,
    (void *)_ZNK5ArrayItLi2EE4SizeEv, (void *)_ZN5ArrayItLi2EE2AtEi, (void *)_ZNK5ArrayItLi2EE2AtEi,
    (void *)_ZNK5ArrayItLi2EE6OffsetEv, NULL, NULL,
};
void *vtbl_ArrayU16x120[] = {
    (void *)ArrayU16x120_Dtor, (void *)ArrayU16x120_DeletingDtor, (void *)_ZN5ArrayItLi120EE5BeginEv,
    (void *)_ZNK5ArrayItLi120EE5BeginEv, (void *)_ZN5ArrayItLi120EE3EndEv, (void *)_ZNK5ArrayItLi120EE3EndEv,
    (void *)_ZNK5ArrayItLi120EE4SizeEv, (void *)_ZN5ArrayItLi120EE2AtEi, (void *)_ZNK5ArrayItLi120EE2AtEi,
    (void *)_ZNK5ArrayItLi120EE6OffsetEv, NULL, NULL,
    (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
};
void *vtbl_WindowMode4Menu[] = {
    (void *)WindowMode4Menu_Dtor, (void *)WindowMode4Menu_DeletingDtor, (void *)WindowMode4_Update,
    (void *)WindowMode4_Draw, (void *)WindowMode4_LoadChars, (void *)WindowMode4_CloseWhenConfirmed,
    NULL, NULL,
};
void *vtbl_WindowMode3Menu[] = {
    (void *)WindowMode3Menu_Dtor, (void *)WindowMode3Menu_DeletingDtor, (void *)WindowMode3_Update,
    (void *)WindowMode3_Draw, (void *)WindowMode3_LoadChars, (void *)WindowMode3_CloseWhenConfirmed,
    NULL, NULL,
};
void *vtbl_WindowMode2Base[] = {
    (void *)WindowMode2Base_Dtor, (void *)WindowMode2Base_DeletingDtor, (void *)WindowMode_DefaultVfunc08,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode2_LoadChars, (void *)WindowMode_DefaultVfunc14,
    NULL, NULL,
};
void *vtbl_ArrayU16x256[] = {
    (void *)ArrayU16x256_Dtor, (void *)ArrayU16x256_DeletingDtor, (void *)_ZN5ArrayItLi256EE5BeginEv,
    (void *)_ZNK5ArrayItLi256EE5BeginEv, (void *)_ZN5ArrayItLi256EE3EndEv, (void *)_ZNK5ArrayItLi256EE3EndEv,
    (void *)_ZNK5ArrayItLi256EE4SizeEv, (void *)_ZN5ArrayItLi256EE2AtEi, (void *)_ZNK5ArrayItLi256EE2AtEi,
    (void *)_ZNK5ArrayItLi256EE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL, (void *)0x1, NULL,
    NULL, NULL, NULL,
};
void *vtbl_WindowMode4Base[] = {
    (void *)WindowMode4Base_Dtor, (void *)WindowMode4Base_DeletingDtor, (void *)WindowMode_DefaultVfunc08,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode4_LoadChars, (void *)WindowMode_DefaultVfunc14,
    NULL, NULL,
};
void *vtbl_WindowMode3Base[] = {
    (void *)WindowMode3Base_Dtor, (void *)WindowMode3Base_DeletingDtor, (void *)WindowMode_DefaultVfunc08,
    (void *)WindowMode_DefaultVfunc0C, (void *)WindowMode3_LoadChars, (void *)WindowMode_DefaultVfunc14,
    NULL, NULL, (void *)BufRect_Dtor,
    (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
#pragma section u2_data3 end
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
