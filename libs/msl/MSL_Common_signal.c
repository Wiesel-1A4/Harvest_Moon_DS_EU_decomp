// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/signal.c
#include "nitro/OS_mutex.h"

typedef void (*__signal_func_ptr)(int signal);

extern OSThreadInfo OSi_ThreadInfo;
extern int __cs_id[];                  // __cs_id[num_critical_regions]
extern int __cs_ref[];                  // __cs_ref[num_critical_regions]
extern OSMutex __cs[];              // __cs[num_critical_regions] (MSL_ARM_abort_exit.c)
extern __signal_func_ptr data_022c2050[7];   // signal_funcs[7]
void exit(int status);

#define signal_funcs_access 7

static inline u32 OS_GetThreadId(const OSThread *thread) {
    return thread->id;
}

static inline void __begin_critical_region(int region) {
    OSThread *currentThread;

    if (OS_TryLockMutex(&__cs[region]) == 0) {
        currentThread = OS_GetCurrentThread();
        __cs_id[region] = OS_GetThreadId(currentThread);
        __cs_ref[region] = 1;
    } else {
        currentThread = OS_GetCurrentThread();
        if (OS_GetThreadId(currentThread) == __cs_id[region]) {
            __cs_ref[region]++;
        } else {
            OS_LockMutex(&__cs[region]);
            currentThread = OS_GetCurrentThread();
            __cs_id[region] = OS_GetThreadId(currentThread);
            __cs_ref[region] = 1;
        }
    }
}

static inline void __end_critical_region(int region) {
    if (--__cs_ref[region] == 0) {
        OS_UnlockMutex(&__cs[region]);
    }
}

// 0x02142e10
int raise(int sig) {
    __signal_func_ptr temp_r31;

    if (sig < 1 || sig > 7) {
        return -1;
    }

    __begin_critical_region(signal_funcs_access);

    temp_r31 = data_022c2050[sig - 1];

    if ((unsigned int) temp_r31 != 1) {
        data_022c2050[sig - 1] = 0;
    }

    __end_critical_region(signal_funcs_access);

    if ((unsigned int) temp_r31 == 1 || ((int) temp_r31 == 0 && sig == 1)) {
        return 0;
    }

    if ((unsigned int) temp_r31 == 0) {
        exit(0);
    }

    temp_r31(sig);
    return 0;
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
__signal_func_ptr data_022c2050[7];
u32 data_022c1f50[64];
u32 data_022c1e50[64];
u32 data_022c1d50[64];
