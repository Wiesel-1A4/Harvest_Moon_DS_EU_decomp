// CodeWarrior runtime: NITRO EABI init (process exit through ARM semihosting).

void sys_exit(void);

// 0x021478e8
void _ExitProcess(void) {
    sys_exit();
}
