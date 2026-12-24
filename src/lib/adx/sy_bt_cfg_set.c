/* @unit 0c105a14-0c105b10 @fill 00 @shc 5.1r13 */
typedef unsigned char U8;

extern int fmMngInit(int part, U8 *work);
extern int fmMngFormat(int mode);
extern int fmMngRead(int blk, void *buf);
extern int fmMngWrite(int blk, void *buf);
extern int fmMngExecServer(void);
extern U8 *sysinfo_bios_get_id(void);

int syBtCfgSet(int flags, U8 *work)
{
    U8 buf[60];
    register U8 *p;
    U8 *s, *d;
    int r, i;
    register int n;
    int (*server)(void);

    r = fmMngInit(2, work);
    if (r == -8) {
        int format_status = fmMngFormat(0);
        if (format_status != 0)
            goto error;
    } else {
        if (r == 0)
            goto read_block;
        goto error;
    }
read_block:
    r = fmMngRead(5, buf);
    if (r != 0)
        goto error;
    server = fmMngExecServer;
    do
        r = server();
    while (r == 2);
    if (r == 1)
        goto setup;
    goto error;
setup:
    p = sysinfo_bios_get_id() + 16;
    if (flags == 0) {
        s = buf;
        for (n = 8; n != 0;) {
            *p++ = *s++;
            --n;
        }
        goto done;
    }
    d = buf + 7;
    p += 7;
    i = 0;
    for (; i < 5; flags >>= 1, d--, p--, i++) {
        if (flags & 1) {
            *d = *p;
            if (i == 4) {
                *--d = *--p;
                *--d = *--p;
                *--d = *--p;
            }
        }
    }
    r = fmMngWrite(5, buf);
    if (r != 0)
        goto error;
    do
        r = server();
    while (r == 2);
    if (r == 1)
        goto done;
error:
    return -1;
done:
    return 0;
}
