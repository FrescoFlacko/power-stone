/* @unit 0c010000-0c010094 @fill 00 */
extern volatile char *k_crt0_library_banner;
extern int k_crt0_library_modules;
extern char *k_crt0_bss_starts;
extern char *k_crt0_bss_starts_end;
extern char *k_crt0_lib_bss_starts;
extern char *k_crt0_lib_bss_starts_end;

extern int ovMdlEntryTbl(int);
extern int ovMdlDeleteTbl(int);
extern void sys_main_loop(void);

void crt0_library_enter(void);
void crt0_library_exit(void);
void crt0_clear_bss_sections(void);

void crt0_program_start(void)
{
    int *p;
    (void)*k_crt0_library_banner;
    for (p = (int *)0x8c00c000; p < (int *)0x8c00f400; p++)
        *p = 0x41474553;
    crt0_clear_bss_sections();
    crt0_library_enter();
    sys_main_loop();
    crt0_library_exit();
}

void crt0_library_enter(void)
{
    ovMdlEntryTbl(k_crt0_library_modules);
}

void crt0_library_exit(void)
{
    ovMdlDeleteTbl(k_crt0_library_modules);
}

void crt0_clear_bss_sections(void)
{
    char *p;
    for (p = k_crt0_bss_starts; p < k_crt0_bss_starts_end; p++)
        *p = 0;
    for (p = k_crt0_lib_bss_starts; p < k_crt0_lib_bss_starts_end; p++)
        *p = 0;
}
