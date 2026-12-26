/*
 * Sprite classes (UiScreen.h): the OAM sprite base (vtable _ZTV11UiOamSprite+0x8, ctor OamSprite_Construct),
 * IconSpriteView (_ZTV12UiIconSprite+0x8), the cell-animation sprite base (_ZTV12UiCellSprite+0x8, ctor
 * CellSprite_Construct), the cell sprite ButtonSpriteView (_ZTV14UiButtonSprite+0x8, ctors UiButtonSprite_Construct/UiButtonSprite_Construct2,
 * UiButtonSprite_ConstructAt/UiButtonSprite_ConstructAt2), and buttons made of a sprite and a UiTouchArea:
 *  - IconButton: IconSpriteView + touch area at +0x1C (vtable _ZTV12UiIconButton+0x8 / _ZTV12UiIconButton+0x24);
 *  - UiButton: ButtonSpriteView + touch area at +0x30 (_ZTV13UiTouchButton+0x8 / _ZTV13UiTouchButton+0x24);
 *  - UiButtonY: UiButton + base y at +0x40, moving up (UiTouchButtonUp) or down
 *    (UiTouchButtonDown) by 3 pixels while pressed.
 * The file owns its .data: all ten vtables are emitted by the compiler from the declaration-only
 * hierarchy in game/UiSprite.h, together with the this-adjusting thunks of the touch-area vtables
 * at the end of the file (0x02019148..) [TH].
 */

#include "game/UiScreen.h"
#include "game/UiSprite.h"
#include "game/PlacementNew.h"

/* Cell-animation sprite (ButtonSpriteView) with the fields used here. */
struct CellSprite {
    void *vtable;    /* 0x00 */
    UiPos pos;       /* 0x04 */
    int unk14;       /* 0x14: cell animation (SpriteAnim_Init / SpriteAnim_Play / SpriteAnim_InitFromData) */
    u8 unk18[8];     /* 0x18 */
    u8 unk20;        /* 0x20 */
    u8 unk21;        /* 0x21 */
    u8 unk22[0xA];   /* 0x22 */
    u16 unk2C;       /* 0x2C */
    u8 flag0 : 1;    /* 0x2E */
    u8 flag1 : 1;
    u8 flags2E : 6;
    u8 unk2F;        /* 0x2F */
};

/* IconButton (IconSpriteView + touch area): game/UiScreen.h */

/* Virtual slots of the button classes (declared for the calls only). */
class SpriteV {
public:
    virtual ~SpriteV();
    virtual void Draw();      /* slot 2 (0x08) */
    virtual BOOL Update();    /* slot 3 (0x0C) */
    virtual void VFunc10();   /* slot 4 (0x10): pressed effect */
};

extern "C" {

extern char _ZTV14UiButtonSprite[];
extern char _ZTV12UiCellSprite[];
extern char _ZTV11UiOamSprite[];
extern u8 g_SpriteMgr[];
void _ZN13UiTouchButtonD1Ev(void);
BOOL TouchArea_UpdateAt(UiTouchArea *self, int x, int y);
void OamSprite_SetAffine(void *self, int matrix, BOOL doubleSize);
void OamSprite_SetNormal(void *self);
void *_ZN17UiTouchButtonDownD1Ev(void *self);
void *_ZN17UiTouchButtonDownD0Ev(void *self);
void *_ZN15UiTouchButtonUpD1Ev(void *self);
void *_ZN15UiTouchButtonUpD0Ev(void *self);
void *_ZN13UiTouchButtonD0Ev(void *self);
void *_ZN12UiIconButtonD1Ev(void *self);
void *_ZN12UiIconButtonD0Ev(void *self);
void *CellSprite_Construct(void *self, int a1, int x, int y);
void _ZdlPv(void *p);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void SpriteAnim_Init(void *cell, int a1);
void SpriteAnim_InitFromData(void *src, void *cell);

/* Affine mode with matrix `matrix` (double size if doubleSize). */
// 0x02018c90
void OamSprite_SetAffine(void *self, int matrix, BOOL doubleSize) {
    OamAttrs *a = (OamAttrs *)((u8 *)self + 0x16);
    a->attr0 &= ~0x300;
    a->attr0 |= doubleSize ? 0x300 : 0x100;
    a->attr1 &= ~0x3E00;
    a->attr1 |= matrix << 9;
}

/* Normal (non-affine) mode. */
// 0x02018cd0
void OamSprite_SetNormal(void *self) {
    OamAttrs *a = (OamAttrs *)((u8 *)self + 0x16);
    a->attr0 &= ~0x100;
}

}  // extern "C"

/* IconButton: drawn with affine matrix 1 while pressed (key function: emits the vtable). */
// 0x02018ce0
void UiIconButton::VFunc10() {
    IconButton *self = (IconButton *)this;
    if (self->touch.state & 2) {
        OamSprite_SetAffine(self, 1, 0);
        return;
    }
    OamSprite_SetNormal(self);
}

extern "C" {

// 0x02018d08
ButtonSpriteView *UiButtonSprite_Construct(ButtonSpriteView *self) {
    CellSprite_Construct(self, 0, 0, 0);
    *(void **)self = (_ZTV14UiButtonSprite + 0x8);
    return self;
}

// 0x02018d34
ButtonSpriteView *UiButtonSprite_Construct2(ButtonSpriteView *self) {
    CellSprite_Construct(self, 0, 0, 0);
    *(void **)self = (_ZTV14UiButtonSprite + 0x8);
    return self;
}

// 0x02018d60
CellSprite *UiButtonSprite_ConstructAt(CellSprite *self, int a1, int a2, int a3, int x, int y) {
    CellSprite_Construct(self, a3, x, y);
    self->vtable = (_ZTV14UiButtonSprite + 0x8);
    self->unk20 = a2;
    self->unk2C = a1;
    return self;
}

// 0x02018d9c
CellSprite *UiButtonSprite_ConstructAt2(CellSprite *self, int a1, int a2, int a3, int x, int y) {
    CellSprite_Construct(self, a3, x, y);
    self->vtable = (_ZTV14UiButtonSprite + 0x8);
    self->unk20 = a2;
    self->unk2C = a1;
    return self;
}

// 0x02018dd8
void CellSprite_SetAnimation(CellSprite *self, int a1, int a2, int a3) {
    SpriteAnim_Init(&self->unk14, a1);
    SpriteAnim_Play(&self->unk14, a2, a3);
    self->unk21 = 1;
    self->flag0 = 1;
    self->flag1 = 1;
}

// 0x02018e24
void CellSprite_LoadCells(UiDrawable *self, ConsObj *res, int anim) {
    CellSprite *s = (CellSprite *)self;
    SpriteAnim_InitFromData(res->data, &s->unk14);
    SpriteAnim_Play(&s->unk14, anim, 0);
}

// 0x02018e50
void CellSprite_LoadCellsFrom(CellSprite *self, u8 *src) {
    SpriteAnim_InitFromData(src + 4, &self->unk14);
    SpriteAnim_Play(&self->unk14, *(u16 *)(src + 0x806), 0);
}

}  // extern "C"

/* UiButton: palette/blend effect 0x41 while pressed. */
// 0x02018e80
void UiTouchButton::VFunc10() {
    UiButton *self = (UiButton *)this;
    self->pos.unkF = (self->touch.state & 2) ? 0x41 : 0;
}

/* UiButtonY: 3 pixels up while pressed. */
// 0x02018e98
void UiTouchButtonUp::VFunc10() {
    UiButtonY *self = (UiButtonY *)this;
    self->pos.y = ((self->touch.state & 2) ? self->baseY - 3 : self->baseY) << 8;
}

/* UiButtonY: 3 pixels down while pressed. */
// 0x02018eb4
void UiTouchButtonDown::VFunc10() {
    UiButtonY *self = (UiButtonY *)this;
    self->pos.y = ((self->touch.state & 2) ? self->baseY + 3 : self->baseY) << 8;
}

extern "C" {

// 0x02018ed0
void *_ZN17UiTouchButtonDownD1Ev(void *self) {
    return self;
}

// 0x02018ed4
void *_ZN17UiTouchButtonDownD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018ee8
void *_ZN15UiTouchButtonUpD1Ev(void *self) {
    return self;
}

// 0x02018eec
void *_ZN15UiTouchButtonUpD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018f00
void *_ZN13UiTouchButtonD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018f14
void *_ZN14UiButtonSpriteD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018f28
void *_ZN12UiIconButtonD1Ev(void *self) {
    return self;
}

// 0x02018f2c
void *_ZN12UiIconButtonD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018f40
void *_ZN12UiIconSpriteD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02018f54
void *_ZN12UiIconSpriteD1Ev(void *self) {
    return self;
}

/* OAM sprite base constructor (vtable _ZTV11UiOamSprite+0x8). */
// 0x02018f58
UiDrawable *OamSprite_Construct(UiDrawable *self, int a1, int x, int y) {
    UiPos *p = &self->pos;
    *(void **)self = (_ZTV11UiOamSprite + 0x8);
    p->unk8 = 0;
    p->unkC = 0;
    p->unkD = 0;
    p->flagsE = 1;
    p->unk8 = 0;
    p->unkD = 0;
    p->flagsE = 0;
    p->unkC = a1;
    p->x = x << 8;
    p->y = y << 8;
    UiPos_SetVisible(p, 1);
    return self;
}

/* Shows / hides a sprite. */
// 0x02018fb8
void UiPos_SetVisible(UiPos *pos, int show) {
    if (show) {
        pos->flagsE |= 1;
    } else {
        pos->flagsE &= ~1;
    }
}

/* Cell-animation sprite base constructor (vtable _ZTV12UiCellSprite+0x8). */
// 0x02018fd0
void *CellSprite_Construct(void *self, int a1, int x, int y) {
    CellSprite *s = (CellSprite *)self;
    UiPos *p = &s->pos;
    s->vtable = (_ZTV12UiCellSprite + 0x8);
    p->unk8 = 0;
    p->unkC = 0;
    p->unkD = 0;
    p->flagsE = 1;
    p->unkF = 0;
    s->unk14 = 0;
    p->unk8 = 0;
    p->unkD = 0;
    p->flagsE = 0;
    p->unkC = a1;
    p->x = x << 8;
    p->y = y << 8;
    UiPos_SetShown(p, 1);
    return self;
}

}  // extern "C"

/* IconSpriteView::Draw */
// 0x02019038
void UiIconSprite::Draw() {
    IconSpriteView *self = (IconSpriteView *)this;
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->pos, 1);
}

extern "C" {

/* IconButton::Update */
// 0x02019064
BOOL _ZN16UiIconButtonBase6UpdateEv(IconButton *self) {
    return TouchArea_UpdateAt(&self->touch, self->pos.x >> 8, self->pos.y >> 8);
}

/* IconButton::Draw */
// 0x02019080
void _ZN16UiIconButtonBase4DrawEv(IconButton *self) {
    ((SpriteV *)self)->VFunc10();
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->pos, 1);
}

// 0x020190c0
void _ZN16UiIconButtonBase7VFunc10Ev(void *self) {
}

/* UiButtonY (up)::Update */
// 0x020190c4
BOOL _ZN15UiTouchButtonUp6UpdateEv(UiButtonY *self) {
    return TouchArea_UpdateAt(&self->touch, self->pos.x >> 8, self->baseY);
}

/* UiButtonY (down)::Update */
// 0x020190e0
BOOL _ZN17UiTouchButtonDown6UpdateEv(UiButtonY *self) {
    return TouchArea_UpdateAt(&self->touch, self->pos.x >> 8, self->baseY);
}

// 0x020190fc
void *_ZN12UiCellSpriteD1Ev(void *self) {
    return self;
}

// 0x02019100
void *_ZN12UiCellSpriteD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02019114
void *_ZN11UiOamSpriteD1Ev(void *self) {
    return self;
}

// 0x02019118
void *_ZN11UiOamSpriteD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x0201912c
void *_ZN8UiSpriteD1Ev(void *self) {
    return self;
}

// 0x02019130
void *_ZN8UiSpriteD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* UiSprite::Draw (empty; key function of UiSprite). */
// 0x02019144
void UiSprite::Draw() {
}

/*
 * Never called: its placement constructions make mwcc emit the vtables of the classes without a
 * key function in this file (UiOamSprite, UiCellSprite, ClosingFile, UiButtonSprite) [TH]. The
 * code of this static function is dead-stripped at link. The thunks of UiIconButton/UiTouchButton*
 * (0x02019148..0x020191B8) are compiler-generated at the end of the file.
 */
static void EmitVtables(void *p) {
    new (p) UiOamSprite;
    new (p) UiCellSprite;
    new (p) ClosingFile;
    new (p) UiButtonSprite;
}
