#ifndef GAME_SAVESTREAM_H
#define GAME_SAVESTREAM_H

#include "types.h"

/*
 * Save-data stream passed to GameData's serializer (_ZN8GameData9SerializeEP10SaveStream): the same code saves and
 * loads, the stream implementation decides the copy direction. Implementations live in the
 * save code (0x020B5xxx); only the slot used here is known.
 */
class SaveStream {
public:
    virtual ~SaveStream();
    virtual void Transfer(void *data, u32 size);
};

#endif
