/* @unit 0c0f4104-0c0f4128 @fill 00 */
/* Shinobi: leave for the boot ROM's menu, and its disc check (sg_sybt.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
/* the boot ROM's system call vector and its function numbers */
#define BOOT_SYSTEM (*(int (**)(int func))0x8c0000e0)
#define BOOT_EXIT 1
#define BOOT_CHECK_DISC 2

extern void syCachePurgeAll(void);

void sys_exit_to_bios(void)
{
    BOOT_SYSTEM(BOOT_EXIT);
}

int syBtCheckDisc(void)
{
    syCachePurgeAll();
    return BOOT_SYSTEM(BOOT_CHECK_DISC);
}
