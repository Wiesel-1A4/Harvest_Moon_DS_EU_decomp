#include "game/UiScreen.h"

extern "C" {

extern char data_02181a30[];
void ValleyNews_PickNews(ValleyNewsChannel *self);
void ValleyNews_ShowText(ValleyNewsChannel *self, int index);

// 0x0204f090
ValleyNewsChannel *ValleyNews_Construct(ValleyNewsChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x39, 6, 0);
    self->vtable = data_02181a30;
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
extern char data_02181a8c[];
extern char data_02181a94[];
extern char data_02181a9c[];
extern char data_02181aa4[];
extern char data_02181aac[];
extern char data_02181ab8[];
extern char data_02181abc[];
extern char data_02181ac4[];
extern char data_02181acc[];
extern char data_02181ad8[];
extern char data_02181ae0[];
extern char data_02181ae8[];
extern char data_02181af4[];
extern char data_02181afc[];
extern char data_02181b04[];
extern char data_02181b0c[];
extern char data_02181b18[];
extern char data_02181b20[];
extern char data_02181b28[];
#pragma explicit_zero_data on
u32 data_021819b0[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
void *data_021819c0[] = {
    (void *)data_02181a8c, (void *)data_02181a94, (void *)data_02181a9c,
    (void *)data_02181aa4, (void *)data_02181aac, (void *)data_02181ab8,
    (void *)data_02181abc, (void *)data_02181ac4, (void *)data_02181acc,
    (void *)data_02181ad8, (void *)data_02181ae0, (void *)data_02181aa4,
    (void *)data_02181ae8, (void *)data_02181af4, (void *)data_02181afc,
    (void *)data_02181b04, (void *)data_02181b0c, (void *)data_02181b18,
    (void *)data_02181b20, (void *)data_02181b28, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL, NULL,
    NULL,
};
void *data_02181a30[] = {
    (void *)ValleyNews_Dtor, (void *)ValleyNews_DeletingDtor, (void *)ValleyNews_Update,
    (void *)ValleyNews_Draw, (void *)State_DefaultDrawMain, (void *)ValleyNews_Load,
    (void *)ValleyNews_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
char data_02181a8c[] = "Spring";
char data_02181a94[] = "Summer";
char data_02181a9c[] = "Autumn";
char data_02181aa4[] = "Winter";
char data_02181aac[] = "Printemps";
char data_02181ab8[] = "Et\xc2";
char data_02181abc[] = "Automne";
char data_02181ac4[] = "Hiver";
char data_02181acc[] = "Fr\xd0hling";
char data_02181ad8[] = "Sommer";
char data_02181ae0[] = "Herbst";
char data_02181ae8[] = "Primavera";
char data_02181af4[] = "Estate";
char data_02181afc[] = "Autunno";
char data_02181b04[] = "Inverno";
char data_02181b0c[] = "primavera";
char data_02181b18[] = "verano";
char data_02181b20[] = "oto\xc8o";
char data_02181b28[] = "invierno";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
