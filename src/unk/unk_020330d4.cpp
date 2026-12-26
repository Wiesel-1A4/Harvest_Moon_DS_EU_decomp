// Card list screen (Screen02032e24): pages of 6 cards of one collection category.

#include "game/CollectionList.h"
#include "game/GameData.h"
#include "game/data_table.h"

/* Card position (in 8-pixel tiles) of each of the 6 cards of a page. */
struct CardPos {
    int x;
    int y;
};

/* Entry id range of a category. */
struct CategoryRange {
    int start;
    int end;
};

struct CategoryRanges {
    CategoryRange r[5];
};

bool Collection_HasFlag(u32 index);

extern "C" {

extern const CardPos s_CardSlotPos[6];
extern const CategoryRanges s_CardCategoryRanges;
extern char s_Txt_CardListMenu_DrawTitle_FR[];
extern char s_Txt_CardListMenu_DrawTitle_DE[];
extern char s_Txt_CardListMenu_DrawTitle_IT[];
extern char s_Txt_CardListMenu_DrawTitle_ES[];
extern char s_Txt_CardListMenu_DrawTitle_EN[];
extern char s_Txt_CardListMenu_DrawPage_0[];
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
extern u8 g_SpriteMgr[];
void PictureIcon_Load(PictureIcon *self, int id, int tile, int arg);
BOOL TouchArea_IsPressedRepeat(UiTouchArea *self);
void CellSprite_LoadCellsFrom(UiDrawable *self, PictureIcon *src);
void CardElem_Dtor(CardElem *self);
void CardListMenu_DrawPage(Screen02032e24 *self, int a1, int a2);
void CardList_CountCollected(int category, int *count, int *total);
void CardList_GetCategoryRange(int category, int *start, int *end);
void CardListMenu_SetElem(Screen02032e24 *self, int x, int y, int slot, int category, int id);
int CardListMenu_IndexInCategory(Screen02032e24 *self, int id);
const char *FlagListMenu_ShowEntryName(int index);
void _Z18Collection_HasFlagj(void);
void Pal_SetObjBlend(int a0, int a1, int a2);
void Pal_ApplyObjExtBlend(int a0);
void Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void SpritePal_LoadFieldPalettes(int a0);
void SpritePal_LoadCardListPalettes(void);
void __cxa_vec_cleanup(void *array, int count, int size, void (*dtor)(CardElem *));

/* Draws a sprite (its position block) on the sub screen. */
static inline void DrawSprite(UiDrawable *obj) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &obj->pos, 0);
}

/*
 * The name message of CardListMenu_Update: StateMachine_Post(sm, 8, name, 0, 0, 0), written so that the
 * compiler produces the original bytes. Two parts have no effect on what the code does and leave no
 * instruction behind; the original source surely looked different:
 *  - the unused doubles in the copy constructor make the block longer than 100 compiler steps, so mwcc
 *    splits it there (13 to 33 of them work) and no longer sees that b4 and b6 are zero;
 *  - `(int)((u64)... << 32)` is always 0. The read of windowEnabled disappears after mwcc has numbered
 *    the large offsets, which puts two stack slots into the original order.
 * See docs/idioms/scheduling.md [FM].
 */
struct CardNameArg {
    u32 value;
    s8 b4;
    u8 b5;
    u8 b6;
    u8 b7;

    CardNameArg(u32 v, int a, int b, int c) {
        u32 *p = (u32 *)this;
        p[1] = 0;
        p[0] = 0;
        value = v;
        b4 = a;
        b5 = b;
        b6 = c;
    }
    CardNameArg(const CardNameArg &tmp, u32 v) {
        b5 = tmp.b5;
        double z0 = 0, z1 = 0, z2 = 0, z3 = 0, z4 = 0, z5 = 0, z6 = 0, z7 = 0, z8 = 0, z9 = 0, z10 = 0,
               z11 = 0, z12 = 0;
        value = v;
        b4 = tmp.b4;
        b6 = tmp.b6;
        b7 = tmp.b7;
    }
};

struct CardNameMsg {
    void *vtable;
    int type;
    CardNameArg arg;
    u8 unk10[0x18];

    CardNameMsg(int t, u32 v, int a, int b, int c) : vtable(vtbl_StateMsg), type(t), arg(CardNameArg(v, a, b, c), v) {}
};

static inline int CardListMenu_PostName(StateMachine *sm, Screen02032e24 *self, u32 name) {
    CardNameMsg msg(8, name, (int)((u64)self->windowEnabled << 32), 0, 0);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

// 0x020330d4
int CardListMenu_Update(Screen02032e24 *self, int arg) {
    if (Fade_IsActive(0) || Fade_IsActive(1)) {
        return 0;
    }
    if (ListMenuBase_Update(self, arg)) {
        return 1;
    }
    if (self->lastPage > 0) {
        if (!self->showing) {
            self->prevButton.VCall3();
            self->nextButton.VCall3();
        }
        if (TouchArea_IsPressedRepeat(&self->prevButton.touch)) {
            if (!self->sePlayed) {
                self->sePlayed = 1;
                Sound_PlaySeq(0x6d, 2);
            }
            int page;
            if (self->page <= 0) {
                page = self->lastPage;
            } else {
                page = self->page - 1;
            }
            self->page = page;
            CardListMenu_DrawPage(self, 0, 0);
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
            return 1;
        }
        if (TouchArea_IsPressedRepeat(&self->nextButton.touch)) {
            if (!self->sePlayed) {
                self->sePlayed = 1;
                Sound_PlaySeq(0x6d, 2);
            }
            int page;
            if (self->lastPage <= self->page) {
                page = 0;
            } else {
                page = self->page + 1;
            }
            self->page = page;
            CardListMenu_DrawPage(self, 0, 0);
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
            return 1;
        }
        if (self->prevButton.touch.state == 1 || self->nextButton.touch.state == 1) {
            self->sePlayed = 0;
        }
    }
    if (g_TouchFlags & 8) {
        int x = g_TouchX >> 3;
        BOOL found = FALSE;
        u32 i;
        int y = g_TouchY >> 3;
        for (i = 0; i < 6; i++) {
            if (self->elems[i].enabled) {
                /* table read directly (cx/cy locals give the wrong callee-saved order) */
                if (s_CardSlotPos[i].x <= x && x < s_CardSlotPos[i].x + 6) {
                    if (s_CardSlotPos[i].y <= y && y < s_CardSlotPos[i].y + 8) {
                        u32 col = i % 3;
                        u32 row = i / 3;
                        if (self->selCol != col || self->selRow != row) {
                            self->selCol = col;
                            self->selRow = row;
                            CellSprite_LoadCells(&self->cursor, &self->frameRes, 5);
                            self->cursor.pos.x = s_CardSlotPos[i].x << 11;
                            self->cursor.pos.y = s_CardSlotPos[i].y << 11;
                            self->cursor.pos.unkC = 3;
                            CardListMenu_PostName(self->sm, self, (u32)FlagListMenu_ShowEntryName(CardListMenu_IndexInCategory(self, self->elems[i].id)));
                            self->showing = 1;
                            self->windowEnabled = 0;
                            found = TRUE;
                        }
                    }
                }
            }
        }
        if (!found) {
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
        }
    }
    return 0;
}

// 0x02033530
void CardListMenu_Draw(Screen02032e24 *self, int arg) {
    ListMenuBase_Draw(self, arg);
    if (self->lastPage > 0 && !self->showing) {
        self->prevButton.VCall2();
        self->nextButton.VCall2();
    }
    if (self->selCol != -1) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cursor.pos, 0);
    }
    for (int i = 0; i < 6; i++) {
        if (self->elems[i].enabled) {
            for (int j = 0; j < 3; j++) {
                DrawSprite(&self->elems[i].digits[j]);
            }
            DrawSprite(&self->elems[i].icon);
            DrawSprite(&self->elems[i].frame);
        }
    }
}

// 0x02033698
void CardListMenu_InitCommands(Screen02032e24 *self) {
    self->cmdButtons[6].pos.unkC = 1;
    self->cmdButtons[5].pos.unkC = 1;
    self->cmdButtons[4].pos.unkC = 1;
    self->cmdButtons[3].pos.unkC = 1;
    self->cmdButtons[2].pos.unkC = 1;
    self->cmdButtons[1].pos.unkC = 1;
    self->cmdButtons[0].pos.unkC = 1;
    ListMenuBase_LoadCommandCells(self, 0x11);
    ListMenuBase_AddCommand(self, 6, 5);
    ListMenuBase_AddCommand(self, 5, 0x28);
    int count;
    CardList_CountCollected(4, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 4, 0x27);
    }
    CardList_CountCollected(3, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 3, 0x26);
    }
    CardList_CountCollected(2, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 2, 0x25);
    }
    CardList_CountCollected(1, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 1, 0x24);
    }
    CardList_CountCollected(0, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 0, 0x23);
    }
}

// 0x020337d8
void CardListMenu_DrawTitle(Screen02032e24 *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_FR);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_DE);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_IT);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_ES);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_EN);
    }
}

// 0x020338f4
void CardListMenu_Refresh(Screen02032e24 *self) {
    SpritePal_LoadFieldPalettes(0);
    ConsObj_Load(&self->digitRes, 0x2D, self->cmdCells.NextTileSlot(), 4, 0);
    ConsObj_Load(&self->frameRes, 0x2C, self->digitRes.NextTileSlot(), 5, 0);
    SpritePal_LoadCardListPalettes();
    Pal_SetObjBlend(0, 0, 0);
    Pal_ApplyObjExtBlend(0);
    int count;
    CardList_CountCollected(self->category, &count, 0);
    self->lastPage = count / 6;
    if (count % 6 == 0) {
        self->lastPage--;
    }
    CardListMenu_DrawPage(self, 0, 0);
}

// 0x020339f8
void CardListMenu_DrawPage(Screen02032e24 *self, int a1, int y) {
    int count;
    int total;
    CardList_CountCollected(self->category, &count, &total);
    TextRenderer_PrintAt(&self->text, self->firstChr, &self->window, 0x18, y, s_Txt_CardListMenu_DrawPage_0, count, total);
    for (int i = 0; i < 6; i++) {
        self->elems[i].enabled = 0;
    }
    int start;
    int end;
    CardList_GetCategoryRange(self->category, &start, &end);
    int skip = self->page * 6;
    int id;
    int slot = 0;
    for (id = start; id < end; id++) {
        if (Collection_HasFlag(id)) {
            if (skip > 0) {
                skip--;
                continue;
            }
            CardListMenu_SetElem(self, s_CardSlotPos[slot].x, s_CardSlotPos[slot].y, slot, self->category, id);
            slot++;
        }
        if (slot >= 6) {
            return;
        }
    }
}

// 0x02033b28
void CardList_CountCollected(int category, int *count, int *total) {
    int start;
    int end;
    CardList_GetCategoryRange(category, &start, &end);
    int n = 0;
    int all = 0;
    for (int i = start; i < end; i++) {
        if (Collection_HasFlag(i)) {
            n++;
        }
        all++;
    }
    if (count) {
        *count = n;
    }
    if (total) {
        *total = all;
    }
}

// 0x02033b98
void CardList_GetCategoryRange(int category, int *start, int *end) {
    CategoryRanges ranges = s_CardCategoryRanges;
    *start = ranges.r[category].start;
    *end = ranges.r[category].end;
}

// 0x02033bf0
void CardListMenu_SetElem(Screen02032e24 *self, int x, int y, int slot, int category, int id) {
    self->elems[slot].id = id;
    self->elems[slot].enabled = 1;
    int index = id % 0x260;
    x *= 8;
    y *= 8;
    CellSprite_LoadCells(&self->elems[slot].frame, &self->frameRes, category);
    self->elems[slot].frame.pos.x = x << 8;
    self->elems[slot].frame.pos.y = y << 8;
    self->elems[slot].frame.pos.unkC = 3;
    int tile = slot * 0x3C + 200;
    int pal = slot;
    if (tile == self->elems[slot].gfx.unk804) {
        tile += 0x1E;
        pal += 6;
    }
    PictureIcon_Load(&self->elems[slot].gfx, index, tile, pal);
    int ix = x + 0x18 + self->elems[slot].gfx.unk808;
    int iy = y + 0x30 + self->elems[slot].gfx.unk80c;
    CellSprite_LoadCellsFrom(&self->elems[slot].icon, &self->elems[slot].gfx);
    self->elems[slot].icon.pos.x = ix << 8;
    self->elems[slot].icon.pos.y = iy << 8;
    self->elems[slot].icon.pos.unkC = 2;
    int num = index + 1;
    CellSprite_LoadCells(&self->elems[slot].digits[0], &self->digitRes, num / 100);
    int dy = (y + 8) << 8;
    self->elems[slot].digits[0].pos.x = (x + 8) << 8;
    self->elems[slot].digits[0].pos.y = dy;
    self->elems[slot].digits[0].pos.unkC = 3;
    int rest = num % 100;
    CellSprite_LoadCells(&self->elems[slot].digits[1], &self->digitRes, rest / 10);
    self->elems[slot].digits[1].pos.x = (x + 0x10) << 8;
    self->elems[slot].digits[1].pos.y = dy;
    self->elems[slot].digits[1].pos.unkC = 3;
    CellSprite_LoadCells(&self->elems[slot].digits[2], &self->digitRes, rest % 10);
    self->elems[slot].digits[2].pos.x = (x + 0x18) << 8;
    self->elems[slot].digits[2].pos.y = dy;
    self->elems[slot].digits[2].pos.unkC = 3;
}

// 0x02033e2c
int CardListMenu_IndexInCategory(Screen02032e24 *self, int id) {
    int index = id;
    switch (self->category) {
    case 0:
        index = id;
        break;
    case 1:
        index = id - 0x260;
        break;
    case 2:
        index = id - 0x4C0;
        break;
    case 3:
        index = id - 0x720;
        break;
    case 4:
        index = id - 0x980;
        break;
    }
    return index;
}

// 0x02033e7c
const char *FlagListMenu_ShowEntryName(int index) {
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 10);
    return ConsMsg_Get(&msg, index);
}

// 0x02033ed0
Screen02032e24 *CardListMenu_Dtor(Screen02032e24 *self) {
    __cxa_vec_cleanup(self->elems, 6, sizeof(CardElem), CardElem_Dtor);
    self->frameRes.Destroy();
    self->digitRes.Destroy();
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02033f3c
Screen02032e24 *CardListMenu_DeletingDtor(Screen02032e24 *self) {
    __cxa_vec_cleanup(self->elems, 6, sizeof(CardElem), CardElem_Dtor);
    self->frameRes.Destroy();
    self->digitRes.Destroy();
    ListMenuBase_DtorBody(self);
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
#pragma explicit_zero_data on
extern const CardPos s_CardSlotPos[] = {
    {  6,  6 },
    { 14,  6 },
    { 22,  6 },
    {  6, 15 },
    { 14, 15 },
    { 22, 15 },
};
/* Five {first, end} ranges of card numbers, one per category; the last pair is not read. */
extern const u32 s_CardCategoryRanges[] = {
       0,  608,  608, 1216, 1216, 1824, 1824, 2432, 2432, 3040,   30,  200,
};
extern const MenuTemplates s_MenuTemplates_0214aadc = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 3 }, { 2 }, { 6 }, { 5 }, { 4 } } };
char s_Txt_CardListMenu_DrawTitle_FR[] = "Liste des cartes";
char s_Txt_CardListMenu_DrawTitle_DE[] = "Kartenliste";
char s_Txt_CardListMenu_DrawTitle_IT[] = "Elenco carte";
char s_Txt_CardListMenu_DrawTitle_ES[] = "Lista de cartas";
char s_Txt_CardListMenu_DrawTitle_EN[] = "Card List";
char s_Txt_CardListMenu_DrawPage_0[] = "%03d/%03d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
