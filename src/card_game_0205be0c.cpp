// Card screen helpers: text-box tiles, sub-screen BG1 picture and offset.

#include "game/Screen54608.h"
#include "game/GameData.h"
#include "game/data_table.h"

#define REG_DB_BG1OFS (*(vu32 *)0x04001014)

extern "C" {

extern const u8 s_CardTitleWidths[];  /* title width in tiles, by language - 1 */
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void *G2S_GetBG1ScrPtr(void);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);

/* Two rows of label tiles from (x0, y0), as wide as the language's label (palette 4, the second set
   of characters for English). */
// 0x0205be0c
void CardTable_DrawTitleTiles(CardTable *self, u32 x0, u32 y0) {
    u32 chr = g_VramFreeOffset >> 5;
    for (int y = y0; y < y0 + 2; y++) {
        for (int x = x0; x < x0 + s_CardTitleWidths[g_GameData->language - 1]; x++) {
            int ofs = g_GameData->language == 1 ? 0x16 : 0;
            ((ScreenBuf *)&self->base[0x1DA4 - 0xC])->Set(x, y, chr + ofs + 0x4000);
            chr++;
        }
    }
}
// 0x0205bf20
void CardScreen_ShowPicture(CardTable *self, int index, int x, int y) {
    REG_DB_BG1OFS = (-x & 0x1ff) | ((-y << 16) & (0x1ff << 16));
    ConsBg_Load(index, 0, G2S_GetBG1ScrPtr(), 0, 0);
}

// 0x0205bf7c
void CardScreen_ClearPicture(CardTable *self) {
    MI_DmaFill32(3, G2S_GetBG1ScrPtr(), 0, 0x600);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const WindowMode3Data s_CT_PostMenuC_1 = {
    {                    3 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
extern const WindowMode3Data s_CT_PostMenuC_2[] = {
    { 2, { { 0, 0, 0, 0, 0, 0 } }, 0 },
    { 6, { { 0, 0, 0, 0, 0, 0 } }, 0 },
};
/* Bytes 0..4: width in tiles of the title per language; other data follows. */
extern const U8Table<156> s_CardTitleWidths = { {
    4, 3, 4, 5, 5, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
