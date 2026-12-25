// Based on pret/pokediamond's NitroSDK decompilation
#ifndef POKEDIAMOND_ARM9_OS_INIT_H
#define POKEDIAMOND_ARM9_OS_INIT_H

#include "nitro/types.h"
#include "nitro/consts.h"
#include "nitro/OS_tcm.h"
#include "nitro/OS_spinLock.h"
#include "nitro/OS_context.h"
#include "nitro/OS_timer.h"
#include "nitro/OS_tick.h"
#include "nitro/OS_alarm.h"
#include "nitro/OS_mutex.h"
#include "nitro/OS_thread.h"
#include "nitro/OS_protectionRegion.h"
#include "nitro/OS_protectionUnit.h"
#include "nitro/OS_entropy.h"
#include "nitro/OS_emulator.h"
#include "nitro/OS_arena.h"
#include "nitro/OS_alloc.h"
#include "nitro/OS_system.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/OS_irqHandler.h"
#include "nitro/OS_irqTable.h"
#include "nitro/OS_interrupt.h"
#include "nitro/OS_reset.h"
#include "nitro/OS_exception.h"
#include "nitro/OS_message.h"
#include "nitro/OS_valarm.h"
#include "nitro/OS_vramExclusive.h"

void OS_Init(void);

#endif //POKEDIAMOND_ARM9_OS_INIT_H
