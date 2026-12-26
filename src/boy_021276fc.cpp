#include "game/CharaGfx.h"
#include "game/human_npc.h"

extern "C" {

extern const char s_CharaGfx_Init_0[];  /* "/chara/boy.bin" */
extern CharaGfx g_CharaGfx;
extern CharaGfxSlot g_CharaGfxLoaded[3];
extern CharaGfxSlot g_CharaGfxStreamed[5];
FSFileID FileObj_PathToId(const char *path);
void MIi_CpuClear32(u32 value, void *dest, u32 size);

// 0x021276fc
void CharaGfx_Init(void) {
    g_CharaGfx.file = FileObj_PathToId(s_CharaGfx_Init_0);
    MIi_CpuClear32(0, g_CharaGfxLoaded, sizeof(g_CharaGfxLoaded));
    MIi_CpuClear32(0, g_CharaGfxStreamed, sizeof(g_CharaGfxStreamed));
    g_CharaGfx.slot14.id = 0;
    g_CharaGfx.slot14.data = NULL;
    g_CharaGfx.slot2C.id = 0;
    g_CharaGfx.slot2C.data = NULL;
    g_CharaGfx.current = NULL;
    g_CharaGfx.numLoaded = 0;
    g_CharaGfx.numStreamed = 0;
    g_CharaGfx.pending = NULL;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern const ScheduleVariant s_Schedule_Celia[];
extern const ScheduleVariant s_Schedule_Muffy[];
extern const ScheduleVariant s_Schedule_Nami[];
extern const ScheduleVariant s_Schedule_Romana[];
extern const ScheduleVariant s_Schedule_Sebastian[];
extern const ScheduleVariant s_Schedule_Lumina[];
extern const ScheduleVariant s_Schedule_Wally[];
extern const ScheduleVariant s_Schedule_Chris[];
extern const ScheduleVariant s_Schedule_Grant[];
extern const ScheduleVariant s_Schedule_Kate[];
extern const ScheduleVariant s_Schedule_Hugh[];
extern const ScheduleVariant s_Schedule_Carter[];
extern const ScheduleVariant s_Schedule_Flora[];
extern const ScheduleVariant s_Schedule_Vesta[];
extern const ScheduleVariant s_Schedule_Marlin[];
extern const ScheduleVariant s_Schedule_Ruby[];
extern const ScheduleVariant s_Schedule_Rock[];
extern const ScheduleVariant s_Schedule_DrHardy[];
extern const ScheduleVariant s_Schedule_Galen[];
extern const ScheduleVariant s_Schedule_Nina[];
extern const ScheduleVariant s_Schedule_Daryl[];
extern const ScheduleVariant s_Schedule_Cody[];
extern const ScheduleVariant s_Schedule_Gustafa[];
extern const ScheduleVariant s_Schedule_Griffin[];
extern const ScheduleVariant s_Schedule_Van[];
extern const ScheduleVariant s_Schedule_Kassey[];
extern const ScheduleVariant s_Schedule_Patrick[];
extern const ScheduleVariant s_Schedule_Murrey[];
extern const ScheduleVariant s_Schedule_Takakura[];
extern const ScheduleVariant s_Schedule_Mukumuku[];
extern const ScheduleVariant s_Schedule_Popuri[];
extern const ScheduleVariant s_Schedule_Ann[];
extern const ScheduleVariant s_Schedule_Karen[];
extern const ScheduleVariant s_Schedule_Elli[];
extern const ScheduleVariant s_Schedule_Mary[];
extern const ScheduleVariant s_Schedule_Kai[];
extern const ScheduleVariant s_Schedule_Cliff[];
extern const ScheduleVariant s_Schedule_Rick[];
extern const ScheduleVariant s_Schedule_DrTrent[];
extern const ScheduleVariant s_Schedule_Gray[];
extern const ScheduleVariant s_Schedule_Thomas[];
extern const ScheduleVariant s_Schedule_Gotz[];
extern const ScheduleVariant s_Schedule_Leia[];
extern const ScheduleVariant s_Schedule_Keira[];
extern const ScheduleVariant s_Schedule_WitchPrincess[];
#pragma explicit_zero_data on
char s_CharaGfx_Init_0[] = "/chara/boy.bin";
const ScheduleVariant *s_NpcSchedules[] = {  /* by entity */
    NULL,                       /* 0x00 PLAYER */
    NULL,                       /* 0x01 CHILD */
    s_Schedule_Celia,           /* 0x02 CELIA */
    s_Schedule_Muffy,           /* 0x03 MUFFY */
    s_Schedule_Nami,            /* 0x04 NAMI */
    s_Schedule_Romana,          /* 0x05 ROMANA */
    s_Schedule_Sebastian,       /* 0x06 SEBASTIAN */
    s_Schedule_Lumina,          /* 0x07 LUMINA */
    s_Schedule_Wally,           /* 0x08 WALLY */
    s_Schedule_Chris,           /* 0x09 CHRIS */
    s_Schedule_Grant,           /* 0x0A GRANT */
    s_Schedule_Kate,            /* 0x0B KATE */
    s_Schedule_Hugh,            /* 0x0C HUGH */
    s_Schedule_Carter,          /* 0x0D CARTER */
    s_Schedule_Flora,           /* 0x0E FLORA */
    s_Schedule_Vesta,           /* 0x0F VESTA */
    s_Schedule_Marlin,          /* 0x10 MARLIN */
    s_Schedule_Ruby,            /* 0x11 RUBY */
    s_Schedule_Rock,            /* 0x12 ROCK */
    s_Schedule_DrHardy,         /* 0x13 DR_HARDY */
    s_Schedule_Galen,           /* 0x14 GALEN */
    s_Schedule_Nina,            /* 0x15 NINA */
    s_Schedule_Daryl,           /* 0x16 DARYL */
    s_Schedule_Cody,            /* 0x17 CODY */
    s_Schedule_Gustafa,         /* 0x18 GUSTAFA */
    s_Schedule_Griffin,         /* 0x19 GRIFFIN */
    s_Schedule_Van,             /* 0x1A VAN */
    s_Schedule_Kassey,          /* 0x1B KASSEY */
    s_Schedule_Patrick,         /* 0x1C PATRICK */
    s_Schedule_Murrey,          /* 0x1D MURREY */
    s_Schedule_Takakura,        /* 0x1E TAKAKURA */
    s_Schedule_Mukumuku,        /* 0x1F MUKUMUKU */
    NULL,                       /* 0x20 DANIEL */
    NULL,                       /* 0x21 BARNEY */
    NULL,                       /* 0x22 MIMI */
    s_Schedule_Popuri,          /* 0x23 POPURI */
    s_Schedule_Ann,             /* 0x24 ANN */
    s_Schedule_Karen,           /* 0x25 KAREN */
    s_Schedule_Elli,            /* 0x26 ELLI */
    s_Schedule_Mary,            /* 0x27 MARY */
    s_Schedule_Kai,             /* 0x28 KAI */
    s_Schedule_Cliff,           /* 0x29 CLIFF */
    s_Schedule_Rick,            /* 0x2A RICK */
    s_Schedule_DrTrent,         /* 0x2B DR_TRENT */
    s_Schedule_Gray,            /* 0x2C GRAY */
    NULL,                       /* 0x2D HARVEST_GODDESS */
    s_Schedule_Thomas,          /* 0x2E THOMAS */
    s_Schedule_Gotz,            /* 0x2F GOTZ */
    NULL,                       /* 0x30 GOURMET */
    s_Schedule_Leia,            /* 0x31 LEIA */
    s_Schedule_Keira,           /* 0x32 KEIRA */
    s_Schedule_WitchPrincess,   /* 0x33 WITCH_PRINCESS */
    s_Schedule_Celia,           /* 0x34 not a villager */
    s_Schedule_Celia,           /* 0x35 not a villager */
    s_Schedule_Celia,           /* 0x36 not a villager */
    s_Schedule_Celia,           /* 0x37 not a villager */
    s_Schedule_Celia,           /* 0x38 not a villager */
    s_Schedule_Celia,           /* 0x39 not a villager */
    s_Schedule_Celia,           /* 0x3A not a villager */
    s_Schedule_Celia,           /* 0x3B not a villager */
    s_Schedule_Celia,           /* 0x3C not a villager */
    s_Schedule_Celia,           /* 0x3D not a villager */
    s_Schedule_Celia,           /* 0x3E not a villager */
    s_Schedule_Celia,           /* 0x3F not a villager */
    s_Schedule_Celia,           /* 0x40 not a villager */
    s_Schedule_Celia,           /* 0x41 not a villager */
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
