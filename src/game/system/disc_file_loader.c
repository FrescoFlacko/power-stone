/* @unit 0c061094-0c0612f4 @fill 00 -extra=a=400 -macsave=1 */
/* Reads whole files from the disc, also while ADX music streams */
#include "game/globals.h"

extern void dbg_set_cursor_cell(int x, int y);
extern void dbg_printf(char *fmt, ...);
extern void gfx_flip_frame_buffer(void);
extern void sys_vsync_handler_install(void);
extern void *ADXF_Open(char *name, void *atr);
extern int ADXF_GetFsizeSct(void *adxf);
extern int ADXF_GetFsizeByte(void *adxf);
extern int ADXF_ReadNw(void *adxf, int sectors, void *buf);
extern int ADXF_GetStat(void *adxf);
extern void ADXF_Stop(void *adxf);
extern void ADXF_Close(void *adxf);
extern int sys_poll_disc_tray(void);
extern void sys_blank_screen_black(void);
extern void snd_check_adx_errors(void);
extern void sys_shutdown_all(void);
extern int gdFsReinit(void);
extern void _builtin_set_imask(int mask);
typedef struct {
    int busy;
    int pad[8];
} VmuCtl;
extern VmuCtl g_vmu_ctl;

/* Prints a load error on the debug screen */
void sys_debug_print_load_error(int x, int y, int error)
{
    dbg_set_cursor_cell(x, y);
    dbg_printf(k_fmt_load_error_s, k_gdfs_error_names[error]);
    gfx_flip_frame_buffer();
}

int sys_load_file_adx(char *name, void *buf, int *size)
{
    void *adxf;
    int sectors;
    int stat;
    int tick;

    sys_vsync_handler_install();
    adxf = ADXF_Open(name, 0);
    if (adxf == 0) {
        g_disc_load_result = 1;
        return g_disc_load_result;
    }
    sectors = ADXF_GetFsizeSct(adxf);
    if (sectors * 2048 > 0x200000) {
        g_disc_load_result = 3;
        return g_disc_load_result;
    }
    *size = ADXF_GetFsizeByte(adxf);
    ADXF_ReadNw(adxf, sectors, buf);
    tick = g_sys_vblank_tick;
    do {
        sys_vsync_handler_install();
        g_disc_load_poll_count = 0;
        while (tick == g_sys_vblank_tick) {
            g_disc_load_spin_count++;
            g_disc_load_poll_count++;
            if (g_disc_load_poll_count >= 0x600000) {
                _builtin_set_imask(0);
                g_disc_load_poll_count = 0;
            }
        }
        tick = g_sys_vblank_tick;
        if (g_vmu_ctl.busy == 0) {
            if (sys_poll_disc_tray()) {
                ADXF_Stop(adxf);
                ADXF_Close(adxf);
                sys_blank_screen_black();
                g_disc_load_failed = 1;
                sys_shutdown_all();
                while (1) {
                }
            }
        }
        snd_check_adx_errors();
        stat = ADXF_GetStat(adxf);
        if (stat == 4) {
            ADXF_Stop(adxf);
            ADXF_Close(adxf);
            g_disc_load_result = 2;
            return g_disc_load_result;
        }
    } while (stat != 3);
    ADXF_Close(adxf);
    g_disc_load_result = 0;
    return 0;
}

int sys_load_file(void *dest, int file)
{
    char *name;
    int size;
    int err;

    name = g_file_name_tbl[file];
    g_disc_load_name = name;
    while (sys_load_file_adx(name, dest, &size) != 0) {
        g_disc_load_spin_count++;
        err = gdFsReinit();
        while (err != 0) {
            if (err == -23 || err == -5 || err == -33) {
                sys_blank_screen_black();
                g_disc_load_failed = 1;
                sys_shutdown_all();
                while (1) {
                }
            }
            err = gdFsReinit();
        }
    }
    return size;
}
