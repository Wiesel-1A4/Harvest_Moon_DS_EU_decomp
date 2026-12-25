/*
 * List menu: GameData::sub6220.bits2 viewer (FlagListMenu, vtable data_0217b76c; constructor
 * FlagListMenu_Construct): 0x260 lines of five flags each.
 */

#include "game/ListMenu.h"

extern "C" {

int sprintf(char *buf, const char *fmt, ...);
void _ZdlPv(void *p);

}  // extern "C"

bool Collection_HasFlag(u32 index);

extern "C" {

// 0x020345e0
void FlagListMenu_Refresh(FlagListMenu *self) {
    self->lineCount = 0;
    int y = 0;
    for (int i = 0; i < LIST_MAX_LINES; i++) {
        bool f0 = Collection_HasFlag(i);
        bool f1 = Collection_HasFlag(i + 0x260);
        bool f2 = Collection_HasFlag(i + 0x4c0);
        bool f3 = Collection_HasFlag(i + 0x720);
        bool f4 = Collection_HasFlag(i + 0x980);
        char buf[32];
        sprintf(buf, "%03d#   %s\x81@%s\x81@%s\x81@%s\x81@%s", i + 1, f0 ? "\x81\x9b" : "\x81@",
                f1 ? "\x81\x9b" : "\x81@", f2 ? "\x81\x9b" : "\x81@",
                f3 ? "\x81\x9b" : "\x81@", f4 ? "\x81\x9b" : "\x81@");
        TextListMenu_AddLine(self, 0, y, "%s", buf);
        y += 2;
    }
    TextListMenu_DrawLines(self);
}

// 0x020346e4
FlagListMenu *FlagListMenu_Dtor(FlagListMenu *self) {
    self->headerCells.Destroy();
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02034718
FlagListMenu *FlagListMenu_DeletingDtor(FlagListMenu *self) {
    self->headerCells.Destroy();
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
