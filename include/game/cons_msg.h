#ifndef GAME_CONS_MSG_H
#define GAME_CONS_MSG_H

#include "types.h"

/*
 * Message file accessor (console/cons_msg{E,F,G,I,S}.bin by GameData::language, see
 * src/cons_msg_02026644.cpp): {vptr data_02174f6c = {D1 ConsMsg_Dtor, D0 ConsMsg_DeletingDtor},
 * decompressed block}. Used on the stack as
 *   ConsMsgObj msg; ConsMsg_LoadBlock(&msg, group, block); ConsMsg_Get(&msg, i);
 * The real class has an inline virtual destructor (vptr reset + free); ConsMsgObj reproduces it
 * without virtual functions because the vtable still lives in the original data. Members of
 * objects built with explicit vptr stores call ConsMsg_Init / Destroy() by hand.
 */
extern "C" {

extern char data_02174f6c[];  /* vtable */

struct ConsMsgObj;
void ConsMsg_Init(ConsMsgObj *msg);                             /* constructor (0x02026644) */
void ConsMsg_Free(ConsMsgObj *msg);                             /* frees the block (0x0202665C) */
void ConsMsg_LoadBlock(ConsMsgObj *msg, int group, int block);  /* LZ10 block of a section (0x02026678) */
const char *ConsMsg_Get(ConsMsgObj *msg, int index);            /* string `index` (0x020267F8) */

}  // extern "C"

struct ConsMsgObj {
    void *vtable;  /* 0x0: data_02174f6c */
    void *data;    /* 0x4: decompressed block: u16 string offsets, then the strings */

    ConsMsgObj() { ConsMsg_Init(this); }
    ~ConsMsgObj() {
        vtable = data_02174f6c;
        ConsMsg_Free(this);
    }

    /* Inline destructor of a member (explicit-vptr objects). */
    void Destroy() {
        vtable = data_02174f6c;
        ConsMsg_Free(this);
    }
};

#endif
