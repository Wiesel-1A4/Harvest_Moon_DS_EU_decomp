// Card mini-games of the medal card screen (CardGame.h: Double Up, pick a higher card) and the
// screen's base state (layout MenuState: field-state base + sub-engine BG0 screen, vtable
// vtbl_CardScreenBase).

#include "game/CardGame.h"
#include "game/MenuState.h"
#include "game/BottomWindow.h"

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

extern "C" {

extern const void *s_WindowFrameTemplates[];
extern char vtbl_State[];
extern u32 g_VramFreeOffset;
extern char vtbl_CardScreenBase[];
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_KeysRepeated;
extern u16 g_TouchX;
extern char g_MainOamBuffer[];
extern char g_SpriteMgr[];
void _ZN14UiButtonSpriteD1Ev(void *self);
void *ConsObj_Dtor(void *self);
void *SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
void BottomWindow_Construct(void *self);
int BottomWindow_Update(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void BottomWindow_LoadScreen(BottomWindow *self);
void BottomWindow_ModeVfunc14(BottomWindow *self);
void SubScreen_InitDisplay(void);
void MainScreen_InitDisplay(void);
void Oam_SetDefaultAffine(void *self);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void ConsObj_LoadTiles(int index, void *tileDst, int palSlot, BOOL mainScreen);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void CardTable_LoadPart(ConsObj *res, ButtonSpriteView *spr, int part, int anim, s16 x, s16 y, s8 prio, u8 show);
void HighLowGame_FlipDealerCard(HighLowGame *self);
void HighLowGame_FlipPlayerCard(HighLowGame *self);
void HighLowGame_CompareCards(HighLowGame *self);
void PickCardGame_CompareCards(PickCardGame *self);
void PickCardGame_FlipCard(PickCardGame *self, int i);
int Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *mgr, int layer, int prio, UiPos *pos, int flag);
void SpriteAnim_TickOnce(void *anim);
void *G2S_GetBG0ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2S_GetBG0CharPtr(void);
void *G2S_GetBG1CharPtr(void);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

/* Inline destructor chain: screen, then the field-state base. */
static inline void CardStateBase_Destroy(MenuState *self) {
    U16BUF_DESTROY(self->screen);
    FieldStateBase_Destroy((FieldStateBase *)self);
}

// 0x0205a558
HighLowGame *HighLowGame_Construct(HighLowGame *self) {
    __cxa_vec_ctor(self->cards, 2, sizeof(ConsObj), (void *)ConsObj_Construct, (void *)ConsObj_Dtor);
    __cxa_vec_ctor(self->cardSpr, 2, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    ConsObj_Construct(&self->res78);
    UiButtonSprite_Construct2(&self->spr84);
    ConsObj_Construct(&self->resB4);
    UiButtonSprite_Construct2(&self->sprC0);
    ConsObj_Construct(&self->resF0);
    UiButtonSprite_Construct2(&self->sprFC);
    ConsObj_Construct(&self->res12C);
    UiButtonSprite_Construct2(&self->spr138);
    return self;
}

// 0x0205a5f4
HighLowGame *HighLowGame_Dtor(HighLowGame *self) {
    self->res12C.Destroy();
    self->resF0.Destroy();
    self->resB4.Destroy();
    self->res78.Destroy();
    __cxa_vec_cleanup(self->cardSpr, 2, sizeof(ButtonSpriteView), (void *)_ZN14UiButtonSpriteD1Ev);
    __cxa_vec_cleanup(self->cards, 2, sizeof(ConsObj), (void *)ConsObj_Dtor);
    return self;
}

// 0x0205a678
void HighLowGame_Start(HighLowGame *self) {
    s8 card;

    ConsObj_LoadTiles(0x33, (void *)0x6601000, 4, 0);
    CardTable_LoadPart(&self->cards[0], &self->cardSpr[0], 0x35, 0, 0x38, 0x40, 2, 1);
    CardTable_LoadPart(&self->cards[1], &self->cardSpr[1], 0x35, 0, 0x80, 0x40, 2, 1);
    CardTable_LoadPart(&self->res78, &self->spr84, 0x37, 3, 0x20, 0x80, 2, 1);
    CardTable_LoadPart(&self->resB4, &self->sprC0, 0x37, 4, 0x68, 0x80, 2, 1);
    CardTable_LoadPart(&self->resF0, &self->sprFC, 0x37, 6, 0xb0, 0x80, 2, 1);
    CardTable_LoadPart(&self->res12C, &self->spr138, 0x37, 0, 0xb0, 0x30, 2, 1);
    self->state0 = 0;
    self->state1 = 0;
    self->result = 0;
    self->choice = 0;
    self->timer = 0x14;
    self->blink = 0;
    self->outcome = 0;
    self->card0 = Rand_UpTo(0x33);
    card = Rand_UpTo(0x33);
    if (self->card0 == card) {
        card++;
        if (card == 0x34) {
            card = 0;
        }
    }
    self->card1 = card;
}

// 0x0205a844
void HighLowGame_Update(HighLowGame *self) {
    if (self->state1 == 0) {
        if ((g_KeysRepeated | g_KeysPressed) & 0x20) {
            Sound_PlaySeq(0x6b, 2);
            if (self->choice == 0) {
                self->choice = 2;
            } else if (self->choice == 1) {
                self->choice = 0;
            } else if (self->choice == 2) {
                self->choice = 1;
            }
        } else if ((g_KeysRepeated | g_KeysPressed) & 0x10) {
            Sound_PlaySeq(0x6b, 2);
            if (self->choice == 0) {
                self->choice = 1;
            } else if (self->choice == 1) {
                self->choice = 2;
            } else if (self->choice == 2) {
                self->choice = 0;
            }
        }
        if (g_KeysPressed & 1) {
            Sound_PlaySeq(0x65, 2);
            self->state1 = 1;
        } else if (g_TouchFlags & 8) {
            if (g_TouchX >= 0xb0 && g_TouchX <= 0xe0 && g_TouchY >= 0x30 && g_TouchY <= 0x50) {
                Sound_PlaySeq(0x6e, 2);
                self->state1 = 1;
                self->blink = 0xf;
                SpriteAnim_Play(self->spr138.unk14, 1, 0);
            } else if (g_TouchX >= 0x20 && g_TouchX <= 0x50 && g_TouchY >= 0x80 && g_TouchY <= 0xa0) {
                Sound_PlaySeq(0x6d, 2);
                self->choice = 0;
            } else if (g_TouchX >= 0x68 && g_TouchX <= 0x98 && g_TouchY >= 0x80 && g_TouchY <= 0xa0) {
                Sound_PlaySeq(0x6d, 2);
                self->choice = 1;
            } else if (g_TouchX >= 0xb0 && g_TouchX <= 0xe0 && g_TouchY >= 0x80 && g_TouchY <= 0xa0) {
                Sound_PlaySeq(0x6d, 2);
                self->choice = 2;
            }
        }
    }
    SpriteAnim_Play(self->spr84.unk14, 2, 0);
    SpriteAnim_Play(self->sprC0.unk14, 4, 0);
    SpriteAnim_Play(self->sprFC.unk14, 6, 0);
    if (self->choice == 0) {
        SpriteAnim_Play(self->spr84.unk14, 3, 0);
    } else if (self->choice == 1) {
        SpriteAnim_Play(self->sprC0.unk14, 5, 0);
    } else if (self->choice == 2) {
        SpriteAnim_Play(self->sprFC.unk14, 7, 0);
    }
    if (self->blink != 0) {
        self->blink--;
        if (self->blink == 0) {
            SpriteAnim_Play(self->spr138.unk14, 0, 0);
        }
    }
    HighLowGame_FlipDealerCard(self);
    HighLowGame_FlipPlayerCard(self);
    if (self->state1 == 5) {
        if (self->timer == 0) {
            self->state1 = 6;
            HighLowGame_CompareCards(self);
            if (self->result == self->choice) {
                ConsBg_Load(0xf, 0, G2S_GetBG1ScrPtr(), 0, 0);
                Sound_PlaySeq(0xd8, 2);
                if (self->result == 2) {
                    self->outcome = 3;
                } else {
                    self->outcome = 1;
                }
            } else {
                ConsBg_Load(0x10, 0, G2S_GetBG1ScrPtr(), 0, 0);
                Sound_PlaySeq(0xd9, 2);
                self->outcome = 2;
            }
        } else {
            self->timer--;
        }
    }
    ((UiDrawable *)&self->spr84)->VCall2();
    ((UiDrawable *)&self->sprC0)->VCall2();
    ((UiDrawable *)&self->sprFC)->VCall2();
    ((UiDrawable *)&self->spr138)->VCall2();
    if (*(int *)self->cardSpr[0].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[0].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[0].pos, 0);
    }
    if (*(int *)self->cardSpr[1].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[1].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[1].pos, 0);
    }
}

// 0x0205aca4
void HighLowGame_FlipDealerCard(HighLowGame *self) {
    if (self->state0 == 0) {
        SpriteAnim_Play(self->cardSpr[0].unk14, 1, 0);
        self->state0 = 1;
    } else if (self->state0 == 1) {
        if (!Sprite_Playing(&self->cardSpr[0])) {
            self->state0 = 2;
        }
    } else if (self->state0 == 2) {
        ConsObj_LoadPartCells(&self->cards[0], 0x33, self->card0, 0x20);
        CellSprite_LoadCells(&self->cardSpr[0], &self->cards[0], 2);
        self->cardSpr[0].pos.x = 0x3800;
        self->cardSpr[0].pos.y = 0x4000;
        self->cardSpr[0].pos.unkC = 2;
        self->state0 = 3;
    } else if (self->state0 == 3 && !Sprite_Playing(&self->cardSpr[0])) {
        SpriteAnim_Play(self->cardSpr[0].unk14, 0, 0);
        self->state0 = 4;
    }
}

// 0x0205ad6c
void HighLowGame_FlipPlayerCard(HighLowGame *self) {
    if (self->state1 == 1) {
        SpriteAnim_Play(self->cardSpr[1].unk14, 1, 0);
        self->state1 = 2;
    } else if (self->state1 == 2) {
        if (!Sprite_Playing(&self->cardSpr[1])) {
            self->state1 = 3;
        }
    } else if (self->state1 == 3) {
        ConsObj_LoadPartCells(&self->cards[1], 0x33, self->card1, 0x20);
        CellSprite_LoadCells(&self->cardSpr[1], &self->cards[1], 2);
        self->cardSpr[1].pos.x = 0x8000;
        self->cardSpr[1].pos.y = 0x4000;
        self->cardSpr[1].pos.unkC = 2;
        self->state1 = 4;
    } else if (self->state1 == 4 && !Sprite_Playing(&self->cardSpr[1])) {
        SpriteAnim_Play(self->cardSpr[1].unk14, 0, 0);
        self->state1 = 5;
    }
}

// 0x0205ae38
void HighLowGame_CompareCards(HighLowGame *self) {
    s8 rank0 = CardRank(self->card0);
    s8 rank1 = CardRank(self->card1);
    if (rank0 == rank1) {
        self->result = 2;
    } else if (rank1 == 0) {
        self->result = 0;
    } else if (rank0 == 0) {
        self->result = 1;
    } else if (rank0 < rank1) {
        self->result = 0;
    } else {
        self->result = 1;
    }
}

// 0x0205af10
PickCardGame *PickCardGame_Construct(PickCardGame *self) {
    __cxa_vec_ctor(self->cards, 5, sizeof(ConsObj), (void *)ConsObj_Construct, (void *)ConsObj_Dtor);
    __cxa_vec_ctor(self->cardSpr, 5, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    ConsObj_Construct(&self->res12C);
    UiButtonSprite_Construct2(&self->spr138);
    ConsObj_Construct(&self->res168);
    UiButtonSprite_Construct2(&self->spr174);
    return self;
}

// 0x0205af8c
PickCardGame *PickCardGame_Dtor(PickCardGame *self) {
    self->res168.Destroy();
    self->res12C.Destroy();
    __cxa_vec_cleanup(self->cardSpr, 5, sizeof(ButtonSpriteView), (void *)_ZN14UiButtonSpriteD1Ev);
    __cxa_vec_cleanup(self->cards, 5, sizeof(ConsObj), (void *)ConsObj_Dtor);
    return self;
}

// 0x0205aff0
void PickCardGame_Start(PickCardGame *self) {
    s8 i;
    s8 card;

    ConsObj_LoadTiles(0x33, (void *)0x6601000, 4, 0);
    CardTable_LoadPart(&self->cards[0], &self->cardSpr[0], 0x35, 0, 0x32, 0x50, 2, 1);
    CardTable_LoadPart(&self->cards[1], &self->cardSpr[1], 0x35, 0, 0x32, 0x98, 2, 1);
    CardTable_LoadPart(&self->cards[2], &self->cardSpr[2], 0x35, 0, 0x66, 0x98, 2, 1);
    CardTable_LoadPart(&self->cards[3], &self->cardSpr[3], 0x35, 0, 0x9a, 0x98, 2, 1);
    CardTable_LoadPart(&self->cards[4], &self->cardSpr[4], 0x35, 0, 0xce, 0x98, 2, 1);
    CardTable_LoadPart(&self->res12C, &self->spr138, 0x37, 0, 0xb8, 0x40, 2, 1);
    CardTable_LoadPart(&self->res168, &self->spr174, 0x39, 2, 0x32, 0x98, 0, 1);
    self->result = 0;
    self->cursor = 0;
    self->timer = 0x14;
    self->decided = 0;
    self->blink = 0;
    self->state[0] = 1;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    s8 used[52] = {0};
    for (i = 0; i < 5; i++) {
        card = Rand_UpTo(0x33);
        if (used[card] == 1) {
            do {
                card++;
                if (card == 0x34) {
                    card = 0;
                }
            } while (used[card] != 0);
        }
        used[card] = 1;
        self->card[i] = card;
    }
}

// 0x0205b254
void PickCardGame_Update(PickCardGame *self) {
    if (self->decided == 0) {
        if ((g_KeysRepeated | g_KeysPressed) & 0x20) {
            Sound_PlaySeq(0x6b, 2);
            if (self->cursor == 0) {
                self->cursor = 3;
            } else if (self->cursor == 1) {
                self->cursor = 0;
            } else if (self->cursor == 2) {
                self->cursor = 1;
            } else if (self->cursor == 3) {
                self->cursor = 2;
            }
        } else if ((g_KeysRepeated | g_KeysPressed) & 0x10) {
            Sound_PlaySeq(0x6b, 2);
            if (self->cursor == 0) {
                self->cursor = 1;
            } else if (self->cursor == 1) {
                self->cursor = 2;
            } else if (self->cursor == 2) {
                self->cursor = 3;
            } else if (self->cursor == 3) {
                self->cursor = 0;
            }
        }
        if (g_KeysPressed & 1) {
            Sound_PlaySeq(0x65, 2);
            if (self->cursor == 0) {
                self->state[1] = 1;
            } else if (self->cursor == 1) {
                self->state[2] = 1;
            } else if (self->cursor == 2) {
                self->state[3] = 1;
            } else if (self->cursor == 3) {
                self->state[4] = 1;
            }
            self->decided = 1;
        } else if (g_TouchFlags & 8) {
            if (g_TouchX >= 0xb8 && g_TouchX <= 0xe8 && g_TouchY >= 0x40 && g_TouchY <= 0x60) {
                Sound_PlaySeq(0x6e, 2);
                if (self->cursor == 0) {
                    self->state[1] = 1;
                } else if (self->cursor == 1) {
                    self->state[2] = 1;
                } else if (self->cursor == 2) {
                    self->state[3] = 1;
                } else if (self->cursor == 3) {
                    self->state[4] = 1;
                }
                self->decided = 1;
                self->blink = 0xf;
                SpriteAnim_Play(self->spr138.unk14, 1, 0);
            }
            if (g_TouchX >= 0x22 && g_TouchX <= 0x42 && g_TouchY >= 0x80 && g_TouchY <= 0xb0) {
                Sound_PlaySeq(0x6d, 2);
                self->cursor = 0;
            } else if (g_TouchX >= 0x56 && g_TouchX <= 0x76 && g_TouchY >= 0x80 && g_TouchY <= 0xb0) {
                Sound_PlaySeq(0x6d, 2);
                self->cursor = 1;
            } else if (g_TouchX >= 0x8a && g_TouchX <= 0xaa && g_TouchY >= 0x80 && g_TouchY <= 0xb0) {
                Sound_PlaySeq(0x6d, 2);
                self->cursor = 2;
            } else if (g_TouchX >= 0xbe && g_TouchX <= 0xde && g_TouchY >= 0x80 && g_TouchY <= 0xb0) {
                Sound_PlaySeq(0x6d, 2);
                self->cursor = 3;
            }
        }
    }
    if (self->result == 0 && self->decided != 0) {
        if (self->state[self->cursor + 1] == 3) {
            self->state[1] = 1;
            self->state[2] = 1;
            self->state[3] = 1;
            self->state[4] = 1;
            self->state[self->cursor + 1] = 3;
        }
        if (self->state[1] == 5 && self->state[2] == 5 && self->state[3] == 5 && self->state[4] == 5) {
            if (self->timer == 0) {
                PickCardGame_CompareCards(self);
                if (self->result == 1) {
                    ConsBg_Load(0xf, 0, G2S_GetBG1ScrPtr(), 0, 0);
                    Sound_PlaySeq(0xd8, 2);
                } else {
                    ConsBg_Load(0x10, 0, G2S_GetBG1ScrPtr(), 0, 0);
                    Sound_PlaySeq(0xd9, 2);
                }
            } else {
                self->timer--;
            }
        }
    }
    if (self->blink != 0) {
        self->blink--;
        if (self->blink == 0) {
            SpriteAnim_Play(self->spr138.unk14, 0, 0);
        }
    }
    PickCardGame_FlipCard(self, 0);
    PickCardGame_FlipCard(self, 1);
    PickCardGame_FlipCard(self, 2);
    PickCardGame_FlipCard(self, 3);
    PickCardGame_FlipCard(self, 4);
    if (self->cursor == 0) {
        self->spr174.pos.x = 0x2a00;
        self->spr174.pos.y = 0x9800;
    } else if (self->cursor == 1) {
        self->spr174.pos.x = 0x5e00;
        self->spr174.pos.y = 0x9800;
    } else if (self->cursor == 2) {
        self->spr174.pos.x = 0x9200;
        self->spr174.pos.y = 0x9800;
    } else if (self->cursor == 3) {
        self->spr174.pos.x = 0xc600;
        self->spr174.pos.y = 0x9800;
    }
    if (*(int *)self->cardSpr[0].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[0].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[0].pos, 0);
    }
    if (*(int *)self->cardSpr[1].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[1].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[1].pos, 0);
    }
    if (*(int *)self->cardSpr[2].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[2].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[2].pos, 0);
    }
    if (*(int *)self->cardSpr[3].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[3].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[3].pos, 0);
    }
    if (*(int *)self->cardSpr[4].unk14 != 0) {
        SpriteAnim_TickOnce(self->cardSpr[4].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cardSpr[4].pos, 0);
    }
    ((UiDrawable *)&self->spr138)->VCall2();
    ((UiDrawable *)&self->spr174)->VCall2();
}

// 0x0205b860
void PickCardGame_CompareCards(PickCardGame *self) {
    s8 rank0 = CardRank(self->card[0]);
    s8 rank1 = CardRank(self->card[self->cursor + 1]);
    if (rank0 == rank1) {
        self->result = 1;
    } else if (rank1 == 0) {
        self->result = 1;
    } else if (rank0 == 0) {
        self->result = 2;
    } else if (rank0 < rank1) {
        self->result = 1;
    } else {
        self->result = 2;
    }
}

// 0x0205b948
void PickCardGame_FlipCard(PickCardGame *self, int i) {
    if (self->state[i] == 1) {
        Sprite_SetAnim(&self->cardSpr[i], 1);
        self->state[i] = 2;
    } else if (self->state[i] == 2) {
        if (!Sprite_Playing(&self->cardSpr[i])) {
            self->state[i] = 3;
        }
    } else if (self->state[i] == 3) {
        ConsObj_LoadPartCells(&self->cards[i], 0x33, self->card[i], 0x20);
        CellSprite_LoadCells(&self->cardSpr[i], &self->cards[i], 2);
        self->state[i] = 4;
    } else if (self->state[i] == 4) {
        if (!Sprite_Playing(&self->cardSpr[i])) {
            Sprite_SetAnim(&self->cardSpr[i], 0);
            self->state[i] = 5;
        }
    }
}

// 0x0205ba48
MenuState *CardScreenBase_Construct(MenuState *self, StateMachine *owner, int id, int screen) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_CardScreenBase;
    SCREEN_CONSTRUCT(self->screen);
    self->owner->unk28 = 1;
    SubScreen_InitDisplay();
    MainScreen_InitDisplay();
    U16BUF_COPY(s_WindowFrameTemplates[screen], self->screen);
    ConsBg_Load(10, (void *)((g_VramFreeOffset & ~0x1f) + 0x6004000), 0, 4, 1);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x10;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 1;
    ConsBg_Load(0xb, G2S_GetBG0CharPtr(), G2S_GetBG0ScrPtr(), 0, 0);
    ConsBg_Load(0xc, G2S_GetBG1CharPtr(), 0, 4, 0);
    return self;
}

// 0x0205bbd8
MenuState *CardScreenBase_Dtor(MenuState *self) {
    CardStateBase_Destroy(self);
    return self;
}

// 0x0205bc6c
MenuState *CardScreenBase_DeletingDtor(MenuState *self) {
    CardStateBase_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x0205bd08
MenuState *CardScreenBase_DtorBody(MenuState *self) {
    CardStateBase_Destroy(self);
    return self;
}

// 0x0205bd9c
int CardScreenBase_Update(MenuState *self) {
    return BottomWindow_Update((BottomWindow *)self->unkC);
}

// 0x0205bdac
void CardScreenBase_DrawSub(MenuState *self) {
    BottomWindow_Draw((BottomWindow *)self->unkC);
}

// 0x0205bdbc
void CardScreenBase_DrawMain(MenuState *self) {
    Oam_SetDefaultAffine(g_MainOamBuffer);
}

// 0x0205bdd0
void CardScreenBase_VBlank(MenuState *self) {
    BottomWindow_LoadScreen((BottomWindow *)self->unkC);
    ScreenBuf_Load(&self->screen, GX_LoadBG0Scr, 0);
}

// 0x0205bdfc
void CardScreenBase_PostVBlank(MenuState *self) {
    BottomWindow_ModeVfunc14((BottomWindow *)self->unkC);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CardScreenBase_Dtor(void);
void CardScreenBase_DeletingDtor(void);
void CardScreenBase_Update(void);
void CardScreenBase_DrawSub(void);
void CardScreenBase_DrawMain(void);
void CardScreenBase_VBlank(void);
void CardScreenBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultDrawMain(void);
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
u32 data_02183298[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_CardScreenBase[] = {
    (void *)CardScreenBase_Dtor, (void *)CardScreenBase_DeletingDtor, (void *)CardScreenBase_Update,
    (void *)CardScreenBase_DrawSub, (void *)CardScreenBase_DrawMain, (void *)CardScreenBase_VBlank,
    (void *)CardScreenBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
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
