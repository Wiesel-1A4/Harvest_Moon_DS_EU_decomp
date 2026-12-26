/*
 * Touch areas (UiTouchArea), the parent-state mapping, the menu-like state base (MenuState.h)
 * and the OAM sprite IconSpriteView.
 */

#include "game/MenuState.h"
#include "game/UiScreen.h"

extern "C" char vtbl_TouchAreaRect[];  /* TouchAreaRect vtable {D1 TouchAreaRect_Dtor, D0 TouchAreaRect_DeletingDtor} */

extern "C" BOOL InRange_Int(const int &v, const int &lo, const int &hi);

/* Polymorphic base part (vptr) with an empty inline destructor. */
struct VtBase {
    void *vtable;  /* 0x00 */
    VtBase(void *vt) : vtable(vt) {}
    ~VtBase() {}
};

/* Touch position (local object). */
struct TouchPoint {
    int x;
    int y;
};

/* Rectangle of a touch area on the screen (local object, vtable vtbl_TouchAreaRect). */
struct TouchAreaRect : VtBase {
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    int w;         /* 0x0C */
    int h;         /* 0x10 */

    TouchAreaRect(int x, int y, int w, int h) : VtBase(vtbl_TouchAreaRect), x(x), y(y), w(w), h(h) {}
    int Right() const { return x + w - 1; }
    int Bottom() const { return y + h - 1; }
    BOOL Contains(const TouchPoint &p) const {
        int bottom;
        int right;
        return InRange_Int(p.x, x, right = Right()) && InRange_Int(p.y, y, bottom = Bottom());
    }
};

extern "C" {

extern const void *s_WindowFrameTemplates[];
extern char vtbl_State[];
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char vtbl_MenuState[];
extern char _ZTV12UiIconSprite[];
extern char vtbl_FieldStateBase[];
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
extern char g_SubOamBuffer[];
void State_Dtor(void *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void *SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
void UiIconSprite_SetOam(IconSpriteView *self, const OamAttrs *attrs);
UiDrawable *OamSprite_Construct(UiDrawable *self, int a1, int x, int y);
void BottomWindow_Construct(void *self);
void BottomWindow_DestroyMode(void *self);
int BottomWindow_Update(void *self);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void BottomWindow_ModeVfunc14(void *self);
int FieldStateBase_OnMessage(void *self, StateMsg *msg);
void SubScreen_InitDisplay(void);
void Oam_SetDefaultAffine(void *p);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

/*
 * Updates a touch area at an offset: state 2 = just touched, 3 = held, 1 = just released,
 * 0 = idle. Returns TRUE while it is touched.
 */
// 0x0201839c
BOOL TouchArea_UpdateAt(UiTouchArea *self, int x, int y) {
    BOOL hit = FALSE;
    if (g_TouchFlags & 0x10) {
        TouchPoint p;
        p.y = g_TouchY;
        p.x = g_TouchX;
        if (TouchAreaRect(self->x + x, self->y + y, self->w, self->h).Contains(p)) {
            hit = TRUE;
        }
    }
    if (hit) {
        switch (self->state) {
        case 0:
        case 1:
            self->state = 2;
            break;
        case 2:
            self->state = 3;
            break;
        }
        return TRUE;
    }
    self->state = (self->state & 2) ? 1 : 0;
    return FALSE;
}

/* lo <= v <= hi */
// 0x020184cc
BOOL InRange_Int(const int &v, const int &lo, const int &hi) {
    BOOL res = FALSE;
    if (lo <= v && v <= hi) {
        res = TRUE;
    }
    return res;
}

/* TouchAreaRect D1 */
// 0x020184ec
TouchAreaRect *TouchAreaRect_Dtor(TouchAreaRect *self) {
    return self;
}

/* The touch area was touched and the pen is ... (input bits 2/3). */
// 0x020184f0
BOOL TouchArea_IsPressedRepeat(UiTouchArea *self) {
    if ((self->state & 2) && (g_TouchFlags & 0xC)) {
        return TRUE;
    }
    return FALSE;
}

/* State to return to from state `id`. */
// 0x0201851c
int State_GetReturnState(int id) {
    switch (id) {
    case 4:
        return 3;
    case 0x2B:
        return 1;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
        return 0x32;
    }
    return id;
}

/* TouchAreaRect D0 */
// 0x020185ac
TouchAreaRect *TouchAreaRect_DeletingDtor(TouchAreaRect *self) {
    _ZdlPv(self);
    return self;
}

/* Inlined destructor chain of the field-state base and State. */
static inline void FieldState_Destroy(MenuState *self) {
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)self->unkC, 0, WindowNoneMsg());
    *(void **)self->unkC = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->unkC);
    IArrayU16_DtorBody(self->unk24);
    SizeBase_Dtor(self->unk18);
    State_Dtor(self);
}

static inline void MenuState_Destroy(MenuState *self) {
    U16BUF_DESTROY(self->screen);
    FieldState_Destroy(self);
}

// 0x020185c0
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_MenuState;
    SCREEN_CONSTRUCT(self->screen);
    SubScreen_InitDisplay();
    U16BUF_COPY(s_WindowFrameTemplates[screen], self->screen);
    U16BUF_FLUSH(self->screen);
    return self;
}

// 0x020186d8
MenuState *MenuState_Dtor(MenuState *self) {
    MenuState_Destroy(self);
    return self;
}

// 0x0201876c
MenuState *MenuState_DeletingDtor(MenuState *self) {
    MenuState_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x02018808
MenuState *MenuState_DtorBody(MenuState *self) {
    MenuState_Destroy(self);
    return self;
}

// 0x0201889c
int MenuState_Update(MenuState *self) {
    return BottomWindow_Update(self->unkC);
}

// 0x020188ac
void MenuState_Draw(MenuState *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
    BottomWindow_Draw(self->unkC);
}

// 0x020188cc
void MenuState_Load(MenuState *self) {
    BottomWindow_LoadScreen(self->unkC);
    ScreenBuf_Load(&self->screen, GXS_LoadBG0Scr, 0);
}

// 0x020188f8
void MenuState_PostVBlank(MenuState *self) {
    BottomWindow_ModeVfunc14(self->unkC);
}

// 0x02018908
int MenuState_OnMessage(MenuState *self, StateMsg *msg) {
    return FieldStateBase_OnMessage(self, msg);
}

/// 0x02018914
IconSpriteView *UiIconSprite_Construct2(IconSpriteView *self) {
    OamSprite_Construct(self, 0, 0, 0);
    *(void **)self = (_ZTV12UiIconSprite + 0x8);
    OamAttrs attrs;
    attrs.attr01 = 0;
    attrs.attr2 = 0;
    UiIconSprite_SetOam(self, &attrs);
    return self;
}

// 0x02018960
IconSpriteView *UiIconSprite_Construct(IconSpriteView *self) {
    OamSprite_Construct(self, 0, 0, 0);
    *(void **)self = (_ZTV12UiIconSprite + 0x8);
    OamAttrs attrs;
    attrs.attr01 = 0;
    attrs.attr2 = 0;
    UiIconSprite_SetOam(self, &attrs);
    return self;
}

/* Sets the OAM attributes. */
// 0x020189ac
void UiIconSprite_SetOam(IconSpriteView *self, const OamAttrs *attrs) {
    self->attr0 = attrs->attr0;
    self->attr1 = attrs->attr1;
    self->attr2 = attrs->attr2;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TouchAreaRect_Dtor(void);
void TouchAreaRect_DeletingDtor(void);
void MenuState_Dtor(void);
void MenuState_DeletingDtor(void);
void MenuState_Update(void);
void MenuState_Draw(void);
void State_DefaultDrawMain(void);
void MenuState_Load(void);
void MenuState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnMessage(void);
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
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_02177608[] = {
    0x00000000, 0x00000000,
};
void *vtbl_TouchAreaRect[] = {
    (void *)TouchAreaRect_Dtor, (void *)TouchAreaRect_DeletingDtor, (void *)0x4,
    (void *)0x2, NULL, NULL,
};
void *vtbl_MenuState[] = {
    (void *)MenuState_Dtor, (void *)MenuState_DeletingDtor, (void *)MenuState_Update,
    (void *)MenuState_Draw, (void *)State_DefaultDrawMain, (void *)MenuState_Load,
    (void *)MenuState_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi,
    (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor, NULL,
    NULL, (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor,
    (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL,
    NULL, (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor,
    NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
