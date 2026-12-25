#include "game/UiScreen.h"

extern "C" {

extern char vtbl_ValleyNews[];
void ValleyNews_PickNews(ValleyNewsChannel *self);
void ValleyNews_ShowText(ValleyNewsChannel *self, int index);

// 0x0204f090
ValleyNewsChannel *ValleyNews_Construct(ValleyNewsChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x39, 6, 0);
    self->vtable = vtbl_ValleyNews;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsMsg_Init(&self->text1E78);
    ConsMsg_LoadBlock(&self->text1E78, 3, 5);
    ConsObj_LoadSub(&self->res1E38, 0x17, 5, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x5000;
    self->obj1E44.pos.y = 0x5000;
    ValleyNews_PickNews(self);
    self->state = 0;
    return self;
}

// 0x0204f170
ValleyNewsChannel *ValleyNews_Dtor(ValleyNewsChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204f1c0
ValleyNewsChannel *ValleyNews_DeletingDtor(ValleyNewsChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0204f218
BOOL ValleyNews_Update(ValleyNewsChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    switch (self->state) {
    case 0:
        ValleyNews_ShowText(self, self->text1);
        self->state++;
        return FALSE;
    case 1:
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        ValleyNews_ShowText(self, self->text2);
        self->state++;
        return FALSE;
    case 2:
        if (self->text3 != 0x41) {
            ValleyNews_ShowText(self, self->text3);
        }
        self->state++;
        return FALSE;
    }
    return FALSE;
}

// 0x0204f300
void ValleyNews_Draw(ValleyNewsChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
}

// 0x0204f324
void ValleyNews_Load(ValleyNewsChannel *self) {
    StationProgram_Load(self);
}

// 0x0204f330
void ValleyNews_PostVBlank(ValleyNewsChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void ValleyNews_Dtor(void);
void ValleyNews_DeletingDtor(void);
void ValleyNews_Update(void);
void ValleyNews_Draw(void);
void State_DefaultDrawMain(void);
void ValleyNews_Load(void);
void ValleyNews_PostVBlank(void);
void StationProgram_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void StationProgram_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
extern char s_Txt_ValleyNews_PostVBlank_0[];
extern char s_Txt_ValleyNews_PostVBlank_1[];
extern char s_Txt_ValleyNews_PostVBlank_2[];
extern char s_Txt_ValleyNews_PostVBlank_3[];
extern char s_Txt_ValleyNews_PostVBlank_4[];
extern char s_Txt_ValleyNews_PostVBlank_5[];
extern char s_Txt_ValleyNews_PostVBlank_6[];
extern char s_Txt_ValleyNews_PostVBlank_7[];
extern char s_Txt_ValleyNews_PostVBlank_8[];
extern char s_Txt_ValleyNews_PostVBlank_9[];
extern char s_Txt_ValleyNews_PostVBlank_10[];
extern char s_Txt_ValleyNews_PostVBlank_11[];
extern char s_Txt_ValleyNews_PostVBlank_12[];
extern char s_Txt_ValleyNews_PostVBlank_13[];
extern char s_Txt_ValleyNews_PostVBlank_14[];
extern char s_Txt_ValleyNews_PostVBlank_15[];
extern char s_Txt_ValleyNews_PostVBlank_16[];
extern char s_Txt_ValleyNews_PostVBlank_17[];
extern char s_Txt_ValleyNews_PostVBlank_18[];
#pragma explicit_zero_data on
u32 data_021819b0[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
void *s_TextSlot_SetDate_2[] = {
    (void *)s_Txt_ValleyNews_PostVBlank_0, (void *)s_Txt_ValleyNews_PostVBlank_1, (void *)s_Txt_ValleyNews_PostVBlank_2,
    (void *)s_Txt_ValleyNews_PostVBlank_3, (void *)s_Txt_ValleyNews_PostVBlank_4, (void *)s_Txt_ValleyNews_PostVBlank_5,
    (void *)s_Txt_ValleyNews_PostVBlank_6, (void *)s_Txt_ValleyNews_PostVBlank_7, (void *)s_Txt_ValleyNews_PostVBlank_8,
    (void *)s_Txt_ValleyNews_PostVBlank_9, (void *)s_Txt_ValleyNews_PostVBlank_10, (void *)s_Txt_ValleyNews_PostVBlank_3,
    (void *)s_Txt_ValleyNews_PostVBlank_11, (void *)s_Txt_ValleyNews_PostVBlank_12, (void *)s_Txt_ValleyNews_PostVBlank_13,
    (void *)s_Txt_ValleyNews_PostVBlank_14, (void *)s_Txt_ValleyNews_PostVBlank_15, (void *)s_Txt_ValleyNews_PostVBlank_16,
    (void *)s_Txt_ValleyNews_PostVBlank_17, (void *)s_Txt_ValleyNews_PostVBlank_18, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL, NULL,
    NULL,
};
void *vtbl_ValleyNews[] = {
    (void *)ValleyNews_Dtor, (void *)ValleyNews_DeletingDtor, (void *)ValleyNews_Update,
    (void *)ValleyNews_Draw, (void *)State_DefaultDrawMain, (void *)ValleyNews_Load,
    (void *)ValleyNews_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
char s_Txt_ValleyNews_PostVBlank_0[] = "Spring";
char s_Txt_ValleyNews_PostVBlank_1[] = "Summer";
char s_Txt_ValleyNews_PostVBlank_2[] = "Autumn";
char s_Txt_ValleyNews_PostVBlank_3[] = "Winter";
char s_Txt_ValleyNews_PostVBlank_4[] = "Printemps";
char s_Txt_ValleyNews_PostVBlank_5[] = "Et\xc2";
char s_Txt_ValleyNews_PostVBlank_6[] = "Automne";
char s_Txt_ValleyNews_PostVBlank_7[] = "Hiver";
char s_Txt_ValleyNews_PostVBlank_8[] = "Fr\xd0hling";
char s_Txt_ValleyNews_PostVBlank_9[] = "Sommer";
char s_Txt_ValleyNews_PostVBlank_10[] = "Herbst";
char s_Txt_ValleyNews_PostVBlank_11[] = "Primavera";
char s_Txt_ValleyNews_PostVBlank_12[] = "Estate";
char s_Txt_ValleyNews_PostVBlank_13[] = "Autunno";
char s_Txt_ValleyNews_PostVBlank_14[] = "Inverno";
char s_Txt_ValleyNews_PostVBlank_15[] = "primavera";
char s_Txt_ValleyNews_PostVBlank_16[] = "verano";
char s_Txt_ValleyNews_PostVBlank_17[] = "oto\xc8o";
char s_Txt_ValleyNews_PostVBlank_18[] = "invierno";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
