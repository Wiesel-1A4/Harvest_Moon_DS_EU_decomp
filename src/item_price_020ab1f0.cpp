#include "game/item.h"

extern "C" {

extern ItemData s_ItemTable[];

}  // extern "C"

// 0x020ab1f0
u32 Item_GetSellPrice(int item) {
    return s_ItemTable[item].sellPrice;
}
