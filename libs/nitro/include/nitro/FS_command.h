// Based on pret/pokediamond's NitroSDK decompilation
#ifndef NITRO_FS_COMMAND_H_
#define NITRO_FS_COMMAND_H_

#include "nitro/FS_file.h"

extern FSResult (*const fsi_default_command[])(FSFile *);

void FSi_ReleaseCommand(FSFile * file, FSResult signal);
FSResult FSi_TranslateCommand(FSFile * file, FSCommandType command);

#endif //NITRO_FS_COMMAND_H_
