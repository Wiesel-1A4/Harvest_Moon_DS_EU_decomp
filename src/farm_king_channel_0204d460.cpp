#include "game/UiScreen.h"
#include "game/GameData.h"
#include "game/data_table.h"

extern "C" {

extern char vtbl_FarmKingChannel[];
extern char s_Txt_FarmKingChannel_Construct_DE[];
extern char s_Txt_FarmKingChannel_Construct_FR[];
extern char s_Txt_FarmKingChannel_Construct_IT[];
extern char s_Txt_FarmKingChannel_Construct_ES[];
extern char s_Txt_FarmKingChannel_Construct_EN[];
extern GameData *g_GameData;

// 0x0204d460
FarmKingChannel *FarmKingChannel_Construct(FarmKingChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x37, 4, 0);
    self->vtable = vtbl_FarmKingChannel;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsMsg_Init(&self->text1E78);
    if (g_GameData->language == 2) {
        StateMachine_PostText(owner, s_Txt_FarmKingChannel_Construct_FR, 2, 1, 1);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(owner, s_Txt_FarmKingChannel_Construct_DE, 2, 1, 1);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(owner, s_Txt_FarmKingChannel_Construct_IT, 2, 1, 1);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(owner, s_Txt_FarmKingChannel_Construct_ES, 2, 1, 1);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(owner, s_Txt_FarmKingChannel_Construct_EN, 2, 1, 1);
    }
    ConsMsg_LoadBlock(&self->text1E78, 3, 3);
    ConsObj_LoadSub(&self->res1E38, 0x17, 4, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x5000;
    self->obj1E44.pos.y = 0x5000;
    self->state = 0;
    return self;
}

// 0x0204d778
FarmKingChannel *FarmKingChannel_Dtor(FarmKingChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204d7c8
FarmKingChannel *FarmKingChannel_DeletingDtor(FarmKingChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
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
void FarmKingChannel_Dtor(void);
void FarmKingChannel_DeletingDtor(void);
void FarmKingChannel_Update(void);
void FarmKingChannel_Draw(void);
void State_DefaultDrawMain(void);
void FarmKingChannel_Load(void);
void FarmKingChannel_PostVBlank(void);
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
#pragma explicit_zero_data on
u32 data_021815a8[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_FarmKingChannel[] = {
    (void *)FarmKingChannel_Dtor, (void *)FarmKingChannel_DeletingDtor, (void *)FarmKingChannel_Update,
    (void *)FarmKingChannel_Draw, (void *)State_DefaultDrawMain, (void *)FarmKingChannel_Load,
    (void *)FarmKingChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
CharTable<24> s_Txt_FarmKingChannel_Construct_FR = { "\"Le roi de la ferme\"\x05\0\0" };
CharTable<24> s_Txt_FarmKingChannel_Construct_DE = { "\"K\xccnig des Bauernhofs\"\x05" };
CharTable<24> s_Txt_FarmKingChannel_Construct_IT = { "\"Il re della fattoria\"\x05" };
CharTable<24> s_Txt_FarmKingChannel_Construct_ES = { "\"El rey de la granja\"\x05\0" };
CharTable<20> s_Txt_FarmKingChannel_Construct_EN = { "\"The Farm King\"\x05\0\0\0" };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
