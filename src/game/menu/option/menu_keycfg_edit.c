/* key config editing screen (state 0c362378, reset keys) (0c01d304-0c01e798) */

/* named globals (symbols.txt) */
int keycfg_menu_init_elements(int a4, int a5, int a6);
int pause_menu_tick_idle_hint(int a4, int a5, int a6, int a7);
int pause_menu_update(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7,
                      float f8, float f9, float f10);
extern char g_key_config[];
struct o0_uchar {
    unsigned char v;
};
struct o1_uchar {
    char p[0x1];
    unsigned char v;
};
struct o2_uchar {
    char p[0x2];
    unsigned char v;
};
struct o3_uchar {
    char p[0x3];
    unsigned char v;
};
struct o6_uchar {
    char p[0x6];
    unsigned char v;
};
struct o10_int {
    char p[0x10];
    int v;
};
struct o10_uint {
    char p[0x10];
    unsigned int v;
};
struct o4_uchar {
    char p[0x4];
    unsigned char v;
};
struct o5_uchar {
    char p[0x5];
    unsigned char v;
};
struct o7_uchar {
    char p[0x7];
    unsigned char v;
};
struct o8_uchar {
    char p[0x8];
    unsigned char v;
};
struct o9_uchar {
    char p[0x9];
    unsigned char v;
};
struct oA_uchar {
    char p[0xA];
    unsigned char v;
};
struct oB_uchar {
    char p[0xB];
    unsigned char v;
};
struct oC_uchar {
    char p[0xC];
    unsigned char v;
};
struct oD_uchar {
    char p[0xD];
    unsigned char v;
};
int opt_reset_key_config(int);
int pause_menu_update_elements(int, int, int);
extern int keycfg_menu_update_elements();
int snd_play_side_se(int, int);
extern int _modls();
int pause_pad_lost_update_elements(void);
struct at_10_float {
    char p[0x10];
    float alpha;
};
struct at_14_float {
    char p[0x14];
    float scale_x;
};
struct at_18_float {
    char p[0x18];
    float scale_y;
};
struct at_1c_float {
    char p[0x1C];
    float pos_x;
};
struct at_20_float {
    char p[0x20];
    float pos_y;
};
struct at_24_float {
    char p[0x24];
    float pos_z;
};
int ui_sprite_queue_add(int, int, int, int, int, int);
struct o10_float {
    char p[0x10];
    float v;
};
struct o14_float {
    char p[0x14];
    float v;
};
struct o18_float {
    char p[0x18];
    float v;
};
struct o1C_float {
    char p[0x1C];
    float v;
};
struct o20_float {
    char p[0x20];
    float v;
};
struct o24_float {
    char p[0x24];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct o8_float {
    char p[0x8];
    float v;
};
struct o0_float {
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
float math_sin_angle16(int);
int pad_get_type(int);
struct o0_short {
    short v;
};
struct o14_short {
    char p[0x14];
    short v;
};
struct o16_short {
    char p[0x16];
    short v;
};
struct o18_short {
    char p[0x18];
    short v;
};
struct o2_short {
    char p[0x2];
    short v;
};
struct o4_short {
    char p[0x4];
    short v;
};

int ui_draw_element_sprite(int obj);
int pause_menu_init_elements(void);
int keycfg_menu_init_elements(int a4, int a5, int a6);
int pause_pad_lost_init_elements(void);
int pause_menu_pad_pressed(int a4, int a5, int a6);
int keycfg_menu_check_trigger_pair(int a4);
int keycfg_menu_map_button_index(int a4, int a5);

int pause_menu_init(int a4)
{
    (((struct o3_uchar *)0xC362378)->v) = 0x0;
    (((struct o2_uchar *)0xC362378)->v) = 0x0;
    (((struct o1_uchar *)0xC362378)->v) = 0x0;
    (((struct o0_uchar *)0xC362378)->v) = 0x0;
    (((struct o6_uchar *)0xC362378)->v) = a4;
    return a4;
}

int continue_menu_reset(void)
{
    (((struct o3_uchar *)0xC362378)->v) = 0x0;
    (((struct o2_uchar *)0xC362378)->v) = 0x0;
    (((struct o1_uchar *)0xC362378)->v) = 0x0;
    (((struct o0_uchar *)0xC362378)->v) = 0x0;
    return 0x0;
}

int pause_pad_lost_reset(void)
{
    (((struct o3_uchar *)0xC362378)->v) = 0x0;
    (((struct o2_uchar *)0xC362378)->v) = 0x0;
    (((struct o1_uchar *)0xC362378)->v) = 0x0;
    (((struct o0_uchar *)0xC362378)->v) = 0x0;
    return 0x0;
}


int pause_pad_lost_update(void)
{
    register int t0;

    t0 = *(signed char *)0xC362378;
    if ((unsigned char)t0 != 0) {
        if ((unsigned char)t0 != 1) {

            return (unsigned char)t0;
        }
    } else {
        pause_pad_lost_init_elements();
        (((struct o10_uint *)0xC362378)->v) = 0x0;
        (((struct o0_uchar *)0xC362378)->v) = ((*(signed char *)0xC362378) + 0x1);
    }
    (((struct o10_uint *)0xC362378)->v) =
        (unsigned short)(((((struct o10_int *)0xC362378)->v)) + 0x5B0);
    return pause_pad_lost_update_elements();
}

int ui_draw_element_sprite(int obj)
{
    int req_buf[16];
    register int entry;
    register int state;

    entry = *(int *)((obj + 0x2C));
    *(float *)(((int)req_buf + 12)) =
        (((((struct at_1c_float *)(obj))->pos_x)) + (float)(*(short *)((entry + 0x6))));
    *(float *)(((int)req_buf + 16)) =
        (((((struct at_20_float *)(obj))->pos_y)) + (float)(*(short *)((entry + 0x8))));
    *(float *)(((int)req_buf + 20)) = ((((struct at_24_float *)(obj))->pos_z));
    *(float *)(((int)req_buf + 24)) = ((((struct at_14_float *)(obj))->scale_x));
    *(float *)(((int)req_buf + 28)) = ((((struct at_18_float *)(obj))->scale_y));
    *(unsigned int *)(((int)req_buf + 48)) = (*(int *)((obj + 0x28)));
    *(float *)(((int)req_buf + 52)) = ((((struct at_10_float *)(obj))->alpha));
    *(unsigned int *)(((int)req_buf + 60)) = (unsigned short)(*(short *)((entry + 0x4)));
    *(int *)((int)req_buf + 4) = 0x0;
    state = (*(signed char *)((obj + 0xC)));
    *(int *)((int)req_buf + 0) = state;
    return (ui_sprite_queue_add((((int)req_buf + 0) + 0x8), 0xC17FDB0, (*(short *)((entry + 0x0))),
                                (*(short *)((entry + 0x2))), state, 0x0));
}

int pause_menu_tick_row_label(int a4, int a5, float f4)
{
    int t0;
    register int t1;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t1 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)((((signed char)(((t1 << 1) + t1) << 2) + 0xC1807F4) + 0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)(((signed char)(((t1 << 1) + t1) << 2) + 0xC1807F4)))->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)(((signed char)(((t1 << 1) + t1) << 2) + 0xC1807F4)))->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)((a4 + 0x5))) << 2) + 0xC180708) + 0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    t1 = *(signed char *)((a4 + 0x7));
    if ((t1 != 0) && (t0 = *(signed char *)0xC36237C, t0 != 0)) {
        if ((*(signed char *)0xC36237D) != 0) {
            return t1;
        }
        return ui_draw_element_sprite(a4);
    }
    return t1;
}

int pause_menu_tick_player_label(int a4, int a5, float f4)
{
    register int t15;
    register int t16;
    int t17;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        (((struct o1C_float *)(a4))->v) = ((((struct o0_float *)0xC180830)->v));
        (((struct o20_float *)(a4))->v) = ((((struct o4_float *)0xC180830)->v));
        (((struct o24_float *)(a4))->v) = ((((struct o8_float *)0xC180830)->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)0xC36237E) << 2) + 0xC18071C) + 0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    t15 = *(signed char *)((a4 + 0x7));
    if ((t15 != 0) && ((t16 = *(signed char *)0xC36237C, t16 != 0) &&
                       (t17 = *(signed char *)0xC36237D, t17 == 0))) {
        return ui_draw_element_sprite(a4);
    }
    return t15;
}

int pause_menu_tick_cursor(int a4)
{
    register int t0;
    int t1;
    register int t2;
    register float u0;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        *(unsigned int *)((a4 + 0x2C)) = 0xC18058A;
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    t2 = *(signed char *)0xC36237F;
    (((struct o1C_float *)(a4))->v) =
        (*(float *)((((signed char)(((t2 << 2) + t2) << 2) + 0xC180938) + 0x0)));
    (((struct o20_float *)(a4))->v) =
        ((((struct o4_float *)(((signed char)(((t2 << 2) + t2) << 2) + 0xC180938)))->v));
    (((struct o24_float *)(a4))->v) =
        ((((struct o8_float *)(((signed char)(((t2 << 2) + t2) << 2) + 0xC180938)))->v));
    (((struct o14_float *)(a4))->v) =
        ((((struct oC_float *)(((signed char)(((t2 << 2) + t2) << 2) + 0xC180938)))->v));
    (((struct o18_float *)(a4))->v) =
        ((((struct o10_float *)(((signed char)(((t2 << 2) + t2) << 2) + 0xC180938)))->v));
    u0 = ((((struct o0_float *)0xC01DBE8)->v));
    u0 = u0 + ((((struct o4_float *)0xC01DBE8)->v)) * (math_sin_angle16((*(int *)0xC362388)));
    (((struct o10_float *)(a4))->v) = u0;
    t2 = *(signed char *)((a4 + 0x7));
    if ((t2 != 0) &&
        ((t0 = *(signed char *)0xC36237C, t0 != 0) && (t1 = *(signed char *)0xC36237D, t1 == 0))) {
        return ui_draw_element_sprite(a4);
    }
    return t2;
}


int pause_menu_init_elements(void)
{
    register int t0;
    register int t6;
    register int t2;

    t0 = 0x0;
    for (;;) {
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x3)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x2)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x1)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x0)) = 0x0;
        if ((int)t0 < (int)0x5) {
            *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4)) = 0x0;
            *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x5)) = t0;
            t6 = t0;
        } else {
            if ((int)t0 < (int)0x6) {
                *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4)) =
                    0x1;
                *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x5)) =
                    (t0 + 0xFB);
                t6 = (t0 + 0xFB);
            } else {
                if ((int)t0 < (int)0x7) {
                    *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) +
                                        0x4)) = 0x2;
                    t2 = 0xFA;
                } else {
                    *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) +
                                        0x4)) = 0x4;
                    t2 = 0xF9;
                }
                *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x5)) =
                    (t2 + t0);
                t6 = (t2 + t0);
            }
        }
        t0 = (t0 + 0x1);
        if ((int)t0 >= (int)0x8) {
            break;
        }
    }
    return t6;
}

int keycfg_menu_tick_title(int a4, int a5, float f4)
{
    int t0;
    register int t1;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t1 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)((((signed char)(((t1 << 1) + t1) << 2) + 0xC18083C) + 0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)(((signed char)(((t1 << 1) + t1) << 2) + 0xC18083C)))->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)(((signed char)(((t1 << 1) + t1) << 2) + 0xC18083C)))->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)((a4 + 0x5))) << 2) + 0xC180724) + 0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    t1 = *(signed char *)((a4 + 0x7));
    if ((t1 != 0) && (t0 = *(signed char *)0xC36237C, t0 != 0)) {
        t0 = *(signed char *)0xC36237D;
        if ((unsigned char)t0 == 1) {
            return ui_draw_element_sprite(a4);
        }
        return (unsigned char)t0;
    }
    return t1;
}

int keycfg_menu_tick_button_label(int a4)
{
    int t0;
    register int t1;
    register int t2;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t1 = *(signed char *)((a4 + 0x6));
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)((((signed char)((((t1 << 2) + t1) << 2) << 1) + 0xC180728) +
                       ((unsigned char)(*(signed char *)((a4 + 0x5))) << 2))));
        t1 = *(signed char *)((a4 + 0x6));
        t2 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)(((((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC180848) +
                          (signed char)(((t2 << 1) + t2) << 2)) +
                         0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)((
                   ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC180848) +
                   (signed char)(((t2 << 1) + t2) << 2))))
                  ->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)((
                   ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC180848) +
                   (signed char)(((t2 << 1) + t2) << 2))))
                  ->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
    }
    t1 = pad_get_type((*(signed char *)((a4 + 0x6))));
    switch (t1) {
    case 0:
        (((struct o10_float *)(a4))->v) = (*(float *)0xC01DF4C);
        break;
    case 1:
        t1 = *(signed char *)((a4 + 0x6));
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((signed char)((((t1 << 2) + t1) << 2) << 1) + 0xC180728) +
                        ((unsigned char)(*(signed char *)((a4 + 0x5))) << 2)) +
                       0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
        break;
    case 2:
        t1 = *(signed char *)((a4 + 0x6));
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)((((((signed char)((((t1 << 2) + t1) << 2) << 1) + 0xC180728) + 0x50) +
                        ((unsigned char)(*(signed char *)((a4 + 0x5))) << 2)) +
                       0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
        break;
    }
    t1 = *(signed char *)((a4 + 0x7));
    if ((t1 != 0) && (t0 = *(signed char *)0xC36237C, t0 != 0)) {
        t0 = *(signed char *)0xC36237D;
        if ((unsigned char)t0 == 1) {
            return ui_draw_element_sprite(a4);
        }
        return (unsigned char)t0;
    }
    return t1;
}

float keycfg_menu_tick_cursor(int a4)
{
    int stk[2];
    register int t10;
    register int t13;
    register int t15;
    register int t30;
    register int t36;
    register float u58;
    register float u59;
    register float u46;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)((a4 + 0x6))) << 2) + 0xC1807EC) + 0x0)));
    }
    t10 = pad_get_type((*(signed char *)((a4 + 0x6))));
    if (t10 != 0) {
        if ((t10 == 1) || (t10 == 2)) {
            *(unsigned char *)((a4 + 0x7)) = 0x1;
        }
    } else {
        *(unsigned char *)((a4 + 0x7)) = 0x0;
    }
    t13 = *(signed char *)((a4 + 0x6));
    t15 = *(signed char *)((((unsigned char)t13 + 0xC362380) + 0x0));
    (((struct o1C_float *)(a4))->v) =
        (*(float *)((((0xC180974 + (unsigned char)(((((t13 << 1) + t13) << 2) << 2) << 1)) +
                      (signed char)(((t15 << 1) + t15) << 2)) +
                     0x0)));
    (((struct o20_float *)(a4))->v) = ((
        ((struct o4_float *)(((0xC180974 + (unsigned char)(((((t13 << 1) + t13) << 2) << 2) << 1)) +
                              (signed char)(((t15 << 1) + t15) << 2))))
            ->v));
    (((struct o24_float *)(a4))->v) = ((
        ((struct o8_float *)(((0xC180974 + (unsigned char)(((((t13 << 1) + t13) << 2) << 2) << 1)) +
                              (signed char)(((t15 << 1) + t15) << 2))))
            ->v));
    if ((*(signed char *)((0xC362380 + (unsigned char)(*(signed char *)((a4 + 0x6)))))) == 7) {
        (((struct o14_float *)(a4))->v) = ((((struct o0_float *)0xC01E198)->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
    } else {
        if ((*(signed char *)((0xC362380 + (unsigned char)(*(signed char *)((a4 + 0x6)))))) == 6) {
            (((struct o14_float *)(a4))->v) = ((((struct o4_float *)0xC01E198)->v));
            u46 = ((((struct o8_float *)0xC01E198)->v));
        } else {
            t30 = *(signed char *)((a4 + 0x6));
            *(unsigned char *)(((int)stk + 4)) = t30;
            *(unsigned int *)(((int)stk + 0)) = (unsigned char)t30;
            t36 = *(signed char *)((
                (((int)g_key_config) + (((unsigned char)t30 << 2) << 1)) +
                (signed char)(keycfg_menu_map_button_index(
                    (*(signed char *)(((int)stk + 4))),
                    (*(signed char *)(((0xC362380 + (*(int *)(((int)stk + 0)))) + 0x0)))))));
            (((struct o14_float *)(a4))->v) = (*(float *)(((0xC180A34 + ((t36 << 2) << 1)) + 0x0)));
            u46 = ((((struct o4_float *)((0xC180A34 + ((t36 << 2) << 1))))->v));
        }
        (((struct o18_float *)(a4))->v) = u46;
    }
    u58 = (((struct o1C_float *)0xC01E198)->v);
    u59 = ((((struct o18_float *)0xC01E198)->v));
    u59 = u59 + u58 * (math_sin_angle16((*(int *)0xC362388)));
    (((struct o10_float *)(a4))->v) = u59;
    if ((*(signed char *)((a4 + 0x7))) != 0) {
        *(volatile signed char *)0xC36237C;
    }
    return u58;
}

int keycfg_menu_tick_action_label(int a4)
{
    int stk[1];
    register int t2;
    register int t9;
    register int t12;
    register int t26;
    register int t27;
    register int t47;
    register int t51;
    int t48;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t2 = *(signed char *)((a4 + 0x6));
        *(unsigned char *)(((int)stk + 0)) = t2;
        *(unsigned int *)((a4 + 0x2C)) = (*(int *)((
            (((*(signed char *)(((((int)g_key_config) + (((unsigned char)t2 << 2) << 1)) +
                                 (signed char)(keycfg_menu_map_button_index((*(signed char *)(((int)stk + 0))),
                                                            (*(signed char *)((a4 + 0x5))))))))
              << 2) +
             0xC1807C8) +
            0x0)));
        t9 = *(signed char *)((a4 + 0x6));
        t12 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)(((((unsigned char)(((((t9 << 2) << 1) + t9) << 2) << 1) + 0xC180A7C) +
                          (signed char)(((t12 << 1) + t12) << 2)) +
                         0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)((
                   ((unsigned char)(((((t9 << 2) << 1) + t9) << 2) << 1) + 0xC180A7C) +
                   (signed char)(((t12 << 1) + t12) << 2))))
                  ->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)((
                   ((unsigned char)(((((t9 << 2) << 1) + t9) << 2) << 1) + 0xC180A7C) +
                   (signed char)(((t12 << 1) + t12) << 2))))
                  ->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
    }
    t26 = pad_get_type((*(signed char *)((a4 + 0x6))));
    if (t26 != 0) {
        if ((t26 == 1) || (t26 == 2)) {
            t27 = *(signed char *)((a4 + 0x6));
            *(unsigned char *)(((int)stk + 0)) = t27;
            *(unsigned int *)((a4 + 0x2C)) = (*(int *)((
                (((*(signed char *)(((((int)g_key_config) + (((unsigned char)t27 << 2) << 1)) +
                                     (signed char)(keycfg_menu_map_button_index((*(signed char *)(((int)stk + 0))),
                                                                (*(signed char *)((a4 + 0x5))))))))
                  << 2) +
                 0xC1807C8) +
                0x0)));
            (((struct o10_float *)(a4))->v) = 1.0f;
        }
    } else {
        (((struct o10_float *)(a4))->v) = (*(float *)0xC01E1CC);
    }
    t47 = *(signed char *)((a4 + 0x7));
    if ((t47 != 0) && (t48 = *(signed char *)0xC36237C, t48 != 0)) {
        t51 = *(signed char *)0xC36237D;
        if ((unsigned char)t51 == 1) {
            return ui_draw_element_sprite(a4);
        }
        return (unsigned char)t51;
    }
    return t47;
}


int continue_menu_tick_label(int a4, int a5, float f4)
{
    register int t0;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t0 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)((((signed char)(((t0 << 1) + t0) << 2) + 0xC180B18) + 0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)(((signed char)(((t0 << 1) + t0) << 2) + 0xC180B18)))->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)(((signed char)(((t0 << 1) + t0) << 2) + 0xC180B18)))->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)((a4 + 0x5))) << 2) + 0xC180B0C) + 0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    t0 = *(signed char *)((a4 + 0x7));
    if (t0 != 0) {
        return ui_draw_element_sprite(a4);
    }
    return t0;
}

int continue_menu_init_elements(void)
{
    register int t0;
    register int t5;
    register int t2;

    t0 = 0x0;
    for (;;) {
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x3)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x2)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x1)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x0)) = 0x0;
        if ((int)t0 < (int)0x3) {
            *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4)) = 0x0;
            t2 = t0;
        } else {
            *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4)) = 0x1;
            t2 = (t0 + 0xFD);
        }
        t5 = ((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C);
        t0 = (t0 + 0x1);
        *(unsigned char *)((t5 + 0x5)) = t2;
        if ((int)t0 >= (int)0x4) {
            break;
        }
    }
    return t2;
}

int pause_pad_lost_tick_sprite(int a4, float f4)
{
    register int t0;
    register float u0;

    if ((unsigned char)(*(signed char *)((a4 + 0x0))) == 0) {
        *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
        *(unsigned char *)((a4 + 0x7)) = 0x1;
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        t0 = *(signed char *)((a4 + 0x5));
        (((struct o1C_float *)(a4))->v) =
            (*(float *)((((signed char)(((t0 << 1) + t0) << 2) + 0xC180B7C) + 0x0)));
        (((struct o20_float *)(a4))->v) =
            ((((struct o4_float *)(((signed char)(((t0 << 1) + t0) << 2) + 0xC180B7C)))->v));
        (((struct o24_float *)(a4))->v) =
            ((((struct o8_float *)(((signed char)(((t0 << 1) + t0) << 2) + 0xC180B7C)))->v));
        (((struct o18_float *)(a4))->v) = 1.0f;
        (((struct o14_float *)(a4))->v) = 1.0f;
        *(unsigned int *)((a4 + 0x2C)) =
            (*(int *)(((((unsigned char)(*(signed char *)((a4 + 0x5))) << 2) + 0xC180B64) + 0x0)));
        (((struct o10_float *)(a4))->v) = 1.0f;
    }
    u0 = 0.75f;
    u0 = u0 + 0.25f * (math_sin_angle16((*(int *)0xC362388)));
    (((struct o10_float *)(a4))->v) = u0;
    t0 = *(signed char *)((a4 + 0x7));
    if (t0 != 0) {
        return ui_draw_element_sprite(a4);
    }
    return t0;
}

int pause_pad_lost_init_elements(void)
{
    register int t0;
    register int t2;
    register int t5;

    t0 = 0x0;
    for (;;) {
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x3)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x2)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x1)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x0)) = 0x0;
        *(unsigned char *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C) + 0x4)) = 0x0;
        t2 = ((short)((((t0 << 1) + t0) << 2) << 2) + 0xC36238C);
        t5 = t0;
        t0 = (t0 + 0x1);
        *(unsigned char *)((t2 + 0x5)) = t5;
        if ((int)t0 >= (int)0x6) {
            break;
        }
    }
    return t5;
}

int continue_menu_pad_pressed(int a4, int a5)
{
    if ((signed char)a4 != 0) {
        if ((signed char)a4 != 1) {
            if ((signed char)a4 != 2) {
                return 0x0;
            }
            if (((unsigned short)((((struct o4_short *)0xC361BF8)->v)) & a5) == 0) {
                if (((unsigned short)((((struct o18_short *)0xC361BF8)->v)) & a5) != 0) {
                    return 0x1;
                }
                return 0x0;
            }
            return 0x1;
        }
        if (((unsigned short)((((struct o2_short *)0xC361BF8)->v)) & a5) == 0) {
            if (((unsigned short)((((struct o16_short *)0xC361BF8)->v)) & a5) != 0) {
                return 0x1;
            }
            return 0x0;
        }
        return 0x1;
    }
    if (((unsigned short)((((struct o0_short *)0xC361BF8)->v)) & a5) == 0) {
        if (((unsigned short)((((struct o14_short *)0xC361BF8)->v)) & a5) != 0) {
            return 0x1;
        }
        return 0x0;
    }
    return 0x1;
}

int pause_menu_pad_pressed(int a4, int a5, int a6)
{
    if ((signed char)a5 != 0) {
        if ((signed char)a5 != 1) {
            if ((signed char)a5 != 2) {
                return 0x0;
            }
            if (((unsigned short)(*(
                     short *)((((signed char)(((a4 << 2) + a4) << 2) + 0xC361BF0) + 0xC))) &
                 a6) != 0) {
                return 0x1;
            }
            return 0x0;
        }
        if (((unsigned short)(*(
                 short *)((((signed char)(((a4 << 2) + a4) << 2) + 0xC361BF0) + 0xA))) &
             a6) != 0) {
            return 0x1;
        }
        return 0x0;
    }
    if (((unsigned short)(*(short *)((((signed char)(((a4 << 2) + a4) << 2) + 0xC361BF0) + 0x8))) &
         a6) == 0) {
        return 0x0;
    }
    return 0x1;
}

int keycfg_menu_check_trigger_pair(int a4)
{
    if ((int)(unsigned char)(*(signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x0))) >
        0) {
        *(unsigned char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x0)) =
            ((*(signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x0))) - 1);
    }
    if ((int)(unsigned char)(*(signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x1))) >
        0) {
        *(unsigned char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x1)) =
            ((*(signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x1))) - 1);
    }
    if (((unsigned short)(*(short *)((((signed char)(((a4 << 2) + a4) << 2) + 0xC361BF0) + 0xC))) &
         0x400) != 0) {
        *(unsigned char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x0)) = 0x5;
    }
    if (((unsigned short)(*(short *)((((signed char)(((a4 << 2) + a4) << 2) + 0xC361BF0) + 0xC))) &
         0x200) != 0) {
        *(unsigned char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x1)) = 0x5;
    }
    if (((unsigned short)(unsigned char)(*(
             signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x0))) *
         (unsigned short)(unsigned char)(*(
             signed char *)(((((unsigned char)a4 << 1) + 0xC362382) + 0x1)))) != 0) {
        return 0x1;
    }
    return 0x0;
}

int keycfg_menu_map_button_index(int a4, int a5)
{
    int t0;
    register int t3;

    t0 = pad_get_type(a4);
    t3 = a5;
    if ((t0 != 0) && ((t0 != 1) && (t0 == 2))) {
        t3 = (*(signed char *)(((signed char)a5 + 0xC11C618)));
    }
    return t3;
}
