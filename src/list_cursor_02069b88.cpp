// List cursor (include/game/ListCursor.h): a cursor sprite moving over the entries of a
// scrolling TextWindow list.

#include "game/ListCursor.h"

extern "C" {

extern char s_TalkState_Construct_0[];
extern u16 g_KeysPressed;  /* keys pressed this frame */
extern u16 g_KeysRepeated;  /* keys repeated */
void CellSprite_SetAnimation(UiDrawable *self, const void *cells, int a2, int a3);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextWindow_ScrollTo(TextWindow *self, int scrollY);

// 0x02069b88
void ListCursor_Init(ListCursor *self, UiDrawable *sprite, int x, int y, s8 count) {
    CellSprite_SetAnimation(sprite, s_TalkState_Construct_0, 0, 0);
    self->x = x;
    self->y = y;
    self->x0 = x;
    self->y0 = y;
    self->index = 0;
    self->count = count;
    self->scroll = 0;
    self->selected = -1;
    self->ones = 1;
    self->tens = 0;
    self->step = 2;
    self->SetQtyLayout(5, 0, 2, 0);
    self->unk18 = 0;
    self->unkC = 0;
}

// 0x02069c18
int ListCursor_Update(ListCursor *self, TextWindow *window, int pageKeys) {
    u16 keys = g_KeysPressed | g_KeysRepeated;
    if (self->selected != -1) {
        return -2;
    }
    u16 scrollY = window->scrollY;
    if (scrollY == 0 && self->y == 0) {
        self->index = 0;
    }
    if (keys & 0x40) {
        self->unk18 = 0;
        self->y -= self->step;
        self->index--;
        if (self->index < 0) {
            self->y += self->step;
            self->index = 0;
        } else if (self->y < self->y0) {
            self->y += self->step;
            TextWindow_ScrollTo(window, scrollY - ((u32)self->step >> 1) * 16);
            self->scroll--;
        }
        return self->index;
    }
    if (keys & 0x80) {
        self->unk18 = 0;
        self->y += self->step;
        self->index++;
        if (self->index == self->count) {
            self->y -= self->step;
            self->index = self->count - 1;
        } else if (self->y > 0x17) {
            self->y -= self->step;
            TextWindow_ScrollTo(window, scrollY + ((u32)self->step >> 1) * 16);
            self->scroll++;
        }
        return self->index;
    }
    if ((keys & 0x200) && pageKeys == 1) {
        if (self->scroll != 0) {
            self->unk18 = 0;
            TextWindow_ScrollTo(window, scrollY - ((u32)self->step >> 1) * 16);
            if (self->y < 0x17) {
                self->y += self->step;
            } else {
                self->index--;
            }
            self->scroll--;
        }
        return self->index;
    }
    if (window->up.touch.state & 2) {
        if (self->scroll != 0) {
            self->unk18 = 0;
            if (self->y < 0x17) {
                self->y += self->step;
            } else {
                self->index--;
            }
            self->scroll--;
        }
        return self->index;
    }
    if ((keys & 0x100) && pageKeys == 1) {
        int rows;
        if (self->step == 4) {
            rows = 5;
        } else {
            rows = 10;
        }
        if (self->scroll < self->count - rows) {
            self->unk18 = 0;
            TextWindow_ScrollTo(window, scrollY + ((u32)self->step >> 1) * 16);
            if (self->y > self->y0) {
                self->y -= self->step;
            } else {
                self->index++;
            }
            self->scroll++;
        }
        return self->index;
    }
    if (window->down.touch.state & 2) {
        int rows;
        if (self->step == 4) {
            rows = 5;
        } else {
            rows = 10;
        }
        if (self->scroll < self->count - rows) {
            self->unk18 = 0;
            if (self->y > self->y0) {
                self->y -= self->step;
            } else {
                self->index++;
            }
            self->scroll++;
        }
        return self->index;
    }
    if (keys & 2) {
        self->selected = -1;
        self->onesDrawn = -1;
        self->tensDrawn = -1;
        self->qtyShown = 0;
        return -1;
    }
    if (g_KeysPressed & 1) {
        self->selected = self->index;
        self->onesDrawn = -1;
        self->tensDrawn = -1;
        self->qtyShown = 0;
        return -2;
    }
    return self->index;
}

// 0x02069fc4
void ListCursor_DrawSprite(ListCursor *self, UiDrawable *sprite) {
    sprite->pos.x = self->x << 11;
    sprite->pos.y = self->y << 11;
    sprite->VCall2();
}

// 0x02069ff4
void ListCursor_SetQtyLayout(ListCursor *self, u8 a, u8 b, u8 c, u8 d) {
    self->qtyX = a;
    self->unk15 = b;
    self->rowStep = c;
    self->qtyY = d;
}

// 0x0206a00c
void ListCursor_SetChr(ListCursor *self, u16 chr) {
    self->chr = chr;
    ConsBg_Load(0x1b, (void *)((self->chr << 5) + 0x6018000), 0, 1, 1);
}

}  // extern "C"
