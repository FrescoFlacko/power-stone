/* boot/init/shutdown of the system, file loader with retry (gd error handler), boot sequence returning the next scene (0c061434-0c062050) */

extern void _builtin_set_imask(int);
void sys_set_exception_area(int);
void syHwInit(void);
void sys_set_boot_state(void);
void sys_init_display(int);
void syMallocInit(int, int);
void syHwInit2(void);
void sys_reset_interrupt_handlers(void);
void sys_vsync_handler_remove(void);
void sys_init_all(void);
void sys_main_loop_step(void);
void gfx_flip_frame_buffer(void);
void snd_check_adx_errors(void);
void sys_shutdown_all(void);

void sys_main_loop(void)
{
    *(int *)0xC7F3024 = 1;
    _builtin_set_imask(14);
    sys_set_exception_area(0xC386828);
    syHwInit();
    sys_set_boot_state();
    sys_init_display(*(int *)0xC7F3020);
    syMallocInit((0xC3B9D48 & -32) + 32, 0x80000);
    _builtin_set_imask(14);
    syHwInit2();
    sys_reset_interrupt_handlers();
    sys_vsync_handler_remove();
    _builtin_set_imask(0);
    sys_init_all();
    do {
        _builtin_set_imask(0);
        *(int *)0xC386838 = *(int *)0xC386838 + 1;
        if (*(int *)0xC386830 != 0)
            *(int *)0xC386834 = 1;
        *(int *)0xC4CD1B4 = -1;
        if (*(int *)0xC386834 != 0 && *(int *)0xC386838 > 4)
            *(int *)0xC4CD1B4 = 0;
        sys_main_loop_step();
        if (*(int *)0xC386834 != 0 && *(int *)0xC386838 > 4) {
            *(int *)0xC386838 = 0;
            *(int *)0xC4CD1B4 = -1;
            sys_main_loop_step();
        }
        gfx_flip_frame_buffer();
        _builtin_set_imask(0);
        snd_check_adx_errors();
    } while (*(int *)0xC7F3024 != 0);
    sys_shutdown_all();
}
