/* key config editing screen (state 0c362378, reset keys) (0c01d304-0c01e798) */

int keycfg_menu_update_elements(int a4, int a5, int a6, int a7, float f4, float f5, float f6,
                                float f7, float f8, float f9, float f10);
int pause_menu_tick_idle_hint(int, int, int, int);
int keycfg_menu_tick_title(int, int, float);
int keycfg_menu_tick_button_label(int);
int keycfg_menu_tick_cursor(int);
int keycfg_menu_tick_action_label(int);
int continue_menu_tick_label(int);
int continue_menu_tick_cursor(int);


int continue_menu_update_elements(void)
{
    register int t0;
    register int t2;
    register int t9;

    t0 = 0x0;
    for (;;) {
        t2 = *(signed char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4));
        if ((unsigned char)t2 != 0) {
            t9 = (unsigned char)t2;
            if ((unsigned char)t2 != 1) {
            } else {
                t9 = (continue_menu_tick_cursor(((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C)));
            }
        } else {
            t9 = (continue_menu_tick_label(((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C)));
        }
        t0 = (t0 + 0x1);
        if ((int)t0 >= (int)0x4) {
            break;
        }
    }
    return t9;
}
