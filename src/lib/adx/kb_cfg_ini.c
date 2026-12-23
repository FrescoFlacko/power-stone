/* @unit 0c1059ac-0c105a14 @fill 00 */
extern int sysinfo_bios_init(void);
extern int syBtFlRead(int offset, unsigned char *destination, int size);
extern int cache_writeback_range(unsigned char *source, int size);

int kbCfgIni(void)
{
    int status;
    unsigned char reply[2];
    unsigned char *id;

    status = sysinfo_bios_init();
    id = reply;
    if (syBtFlRead(0x1a05e, id, 2) == 0) {
        if (id[0] != 255 || id[1] != 255) {
            unsigned char *saved_id = (unsigned char *)0x8c000070;
            *saved_id++ = id[0];
            *saved_id = id[1];
            cache_writeback_range((unsigned char *)0x8c000070, 2);
        }
    }
    return status;
}
