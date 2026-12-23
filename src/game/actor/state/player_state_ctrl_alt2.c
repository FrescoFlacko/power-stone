/* player state change (pl_change_state) power form flags input chords and character move hooks (0c0a18f8-0c0a2ee8) */

/* named globals (symbols.txt) */
extern char g_char_attack_init_tab[];
extern char g_move_cmd_list_tab[];
extern char g_pl_state_enter_tbl[];
extern char g_pl_state_flags_tbl[];
struct o710A_uchar {
    char p[0x710A];
    unsigned char v;
};
struct o710B_uchar {
    char p[0x710B];
    unsigned char v;
};
struct o710C_uchar {
    char p[0x710C];
    unsigned char v;
};
struct o71BA_uchar {
    char p[0x71BA];
    unsigned char v;
};
struct o71C8_int {
    char p[0x71C8];
    int v;
};
struct o71F0_uchar {
    char p[0x71F0];
    unsigned char v;
};
struct o71F4_short {
    char p[0x71F4];
    short v;
};
struct o7200_uint {
    char p[0x7200];
    unsigned int v;
};
struct o7206_uchar {
    char p[0x7206];
    unsigned char v;
};
struct o721C_uchar {
    char p[0x721C];
    unsigned char v;
};
struct o721F_uchar {
    char p[0x721F];
    unsigned char v;
};
struct o7234_uchar {
    char p[0x7234];
    unsigned char v;
};
struct o7239_uchar {
    char p[0x7239];
    unsigned char v;
};
int pl_gauge_on_cpu_state10_a(int);
int pl_gauge_on_cpu_state10_b(int);
int pl_reset_pose(int);
int pl_get_held_item_class(int, int, int);
int pl_angle_to_opponent(int);
int math_angle_between_points_xz(int, int);
int pl_turn_to_opponent(int, int);
int pl_aim_move_at_opponent(int);
extern int pl_start_button_special();
int obj_touched_by_slot(int, int);
int obj_can_interact(int, int, int, int);
struct o71BB_uchar {
    char p[0x71BB];
    unsigned char v;
};
struct o7210_uchar {
    char p[0x7210];
    unsigned char v;
};
struct o7216_uchar {
    char p[0x7216];
    unsigned char v;
};
struct o7238_uchar {
    char p[0x7238];
    unsigned char v;
};
int pl_timer_arm_forever(int);
int pl_reset_combo_counter(int);

int pl_change_state(int a4, int a5, int a6, int a7);

int pl_enter_state_10(int a4, int a5, int a6, int a7)
{
    int stk[3];

    register int R1;
    register int R2;
    register int R3;
    register int R6;
    register int R8;
    register int R13;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    v0_2 = a4;
    v0_0 = a5;
    v0_1 = R13;
    *(int *)((int)stk + 8) = v0_1;
    v0_4 = R8;
    *(int *)((int)stk + 4) = v0_4;
    (((struct o71BA_uchar *)(v0_2))->v) = 0xA;
    (((struct o721F_uchar *)(v0_2))->v) = v0_0;
    pl_reset_pose(v0_2);
    (((struct o710A_uchar *)(v0_2))->v) = 0x0;
    (((struct o710B_uchar *)(v0_2))->v) = 0x0;
    (((struct o710C_uchar *)(v0_2))->v) = 0x0;
    v0_3 = (*(signed char *)((v0_2 + 0x7236))) == 0;
    *(unsigned int *)(((int)stk + 4)) = v0_1;
    *(unsigned int *)(((int)stk + 0)) = v0_4;
    R13 = (0x0);
    v0_1 = (v0_2);
    if (v0_3)
        goto L_C0A1B26;
    v0_2 = pl_get_held_item_class(v0_1, v0_0, R6);
    v0_0 = (v0_2);
    if (((signed char)v0_2 == 0))
        goto L_C0A1B26;
    v0_2 = ((signed char)v0_0);
    if (((signed char)v0_0 == 13))
        goto L_C0A1B26;
    v0_0 = v0_2 != 1;
    v0_2 = (v0_1);
    if (v0_0)
        goto L_C0A1B1A;
    (((struct o721F_uchar *)(v0_1))->v) = 0x5;
L_C0A1B20:;
    pl_gauge_on_cpu_state10_b(v0_2);
L_C0A1B26:;
    (((struct o7200_uint *)(v0_1))->v) = R13;
    (((struct o71F0_uchar *)(v0_1))->v) = 0x6;
    (((struct o7206_uchar *)(v0_1))->v) = 0x1;
    (((struct o7239_uchar *)(v0_1))->v) = R13;
    (((struct o7234_uchar *)(v0_1))->v) = (*(signed char *)((
        ((*(int *)((((int)g_move_cmd_list_tab) + ((*(signed char *)((v0_1 + 0x4))) << 2)))) +
         (((*(signed char *)((v0_1 + 0x7238))) << 2) << 2)) +
        0xC)));
    v0_3 = *(signed char *)((v0_1 + 0x721F));
    v0_2 = (((int)g_move_cmd_list_tab));
    v0_0 = (v0_3);
    if ((v0_3 == 0))
        goto L_C0A1B68;
    if ((v0_0 == 2))
        goto L_C0A1B68;
L_C0A1CA4:;
    v0_2 = (*(signed char *)((v0_1 + 0x71F1))) != 0;
    if (v0_2)
        goto L_C0A1CB4;
    v0_2 = ((((struct o71F4_short *)(v0_1))->v)) == 0;
    if (v0_2)
        goto L_C0A1CD8;
L_C0A1CB4:;
    v0_3 = *(signed char *)((v0_1 + 0x721F));
    v0_2 = (v0_3);
    if ((v0_3 == 5))
        goto L_C0A1CD8;
    if ((v0_2 == 15))
        goto L_C0A1CD8;
    v0_2 = (*(signed char *)((((*(signed char *)((v0_1 + 0x721F))) << 1) + 0xC338DE8))) != 0;
    if (v0_2)
        goto L_C0A1CD8;
    v0_2 = ((int (*)(int, int, int))(pl_start_button_special))(v0_1, v0_0, R6);
L_C0A1CD8:;
    v0_2 = *(signed char *)((v0_1 + 0x721F));
    v0_3 = (v0_2);
    R13 = (0xC059B08);
    if ((v0_2 == 1))
        goto L_C0A1D0A;
    if ((v0_3 == 3))
        goto L_C0A1D12;
    if ((v0_3 == 4))
        goto L_C0A1D50;
    if ((v0_3 == 5))
        goto L_C0A1D50;
    if ((v0_3 == 7))
        goto L_C0A1D1C;
    if ((v0_3 == 8))
        goto L_C0A1D50;
    if ((v0_3 == 10))
        goto L_C0A1D28;
    if ((v0_3 == 11))
        goto L_C0A1D30;
    if ((v0_3 == 12))
        goto L_C0A1D30;
    if ((v0_3 == 15))
        goto L_C0A1D38;
    pl_aim_move_at_opponent(v0_1);
L_C0A1D50:;
    v0_2 = *(signed char *)((v0_1 + 0x4));
    *(volatile int *)((int)stk + 0);
    v0_2 = *(int *)((((int)g_char_attack_init_tab) + (v0_2 << 2)));
    *(volatile int *)((int)stk + 4);
    return ((int (*)(int, int, int, int))(v0_2))(v0_1, v0_0, R6, a7);
L_C0A1D38:;
    v0_2 = (*(signed char *)((v0_1 + 0x71BC))) != 2;
    if (v0_2)
        goto L_C0A1D50;
    (((struct o721C_uchar *)(v0_1))->v) = ((*(signed char *)((v0_1 + 0x721C))) + 0x1);
    goto L_C0A1D50;
L_C0A1D30:;
    pl_gauge_on_cpu_state10_a(v0_1);
    goto L_C0A1D50;
L_C0A1D28:;
    pl_turn_to_opponent(v0_1, 0x4000);
    goto L_C0A1D30;
L_C0A1D1C:;
    pl_turn_to_opponent(v0_1, 0x4000);
    goto L_C0A1D30;
L_C0A1D12:;
    *(unsigned int *)((v0_1 + 0x30)) = (pl_angle_to_opponent(v0_1));
    goto L_C0A1D50;
L_C0A1D0A:;
    (((struct o721C_uchar *)(v0_1))->v) = ((*(signed char *)((v0_1 + 0x721C))) + 0x1);
    goto L_C0A1D12;
L_C0A1B68:;
    v0_2 = (*(signed char *)((((*(int *)((v0_2 + ((*(signed char *)((v0_1 + 0x4))) << 2)))) +
                               (((*(signed char *)((v0_1 + 0x7238))) << 2) << 2)) +
                              0x0))) == 0;
    if (v0_2)
        goto L_C0A1B82;
    goto L_C0A1CA4;
L_C0A1B82:;
    v0_3 = *(int *)((v0_1 + 0x30));
    v0_4 = pl_angle_to_opponent(v0_1);
    v0_2 = ((unsigned short)(v0_3 - v0_4));
    if (((0x8000 & (unsigned short)(v0_3 - v0_4)) == 0))
        goto L_C0A1B98;
    v0_2 = ((v0_2 | 0xFFFF0000));
L_C0A1B98:;
    v0_3 = (*(signed char *)((v0_1 + 0x71F1))) != 0;
    if (v0_3)
        goto L_C0A1BF0;
    v0_3 = (*(signed char *)((v0_1 + 0x72AE))) == 0;
    if (v0_3)
        goto L_C0A1BF0;
    if (((int)v0_2 >= (int)0x6000))
        goto L_C0A1BB4;
    if (((int)v0_2 > (int)0xFFFFA000))
        goto L_C0A1BF0;
L_C0A1BB4:;
    (((struct o721F_uchar *)(v0_1))->v) = 0xD;
    goto L_C0A1CA4;
L_C0A1BF0:;
    v0_2 = (*(signed char *)((v0_1 + 0x71F1))) != 0;
    if (v0_2)
        goto L_C0A1CA4;
    v0_2 = ((((struct o71F4_short *)(v0_1))->v)) != 0;
    if (v0_2)
        goto L_C0A1CA4;
    v0_2 = (((struct o71C8_int *)(v0_1))->v);
    R13 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0A1CA4;
    v0_2 = (signed char)(obj_touched_by_slot(R13, (*(signed char *)((v0_1 + 0x3))))) == 0;
    if (v0_2)
        goto L_C0A1CA4;
    v0_2 = (obj_can_interact(R13, 0x7, (*(signed char *)((v0_1 + 0x3))), 0x0)) == 0;
    if (v0_2)
        goto L_C0A1CA4;
    v0_2 = (*(signed char *)((R13 + 0x30D))) != 0;
    if (v0_2)
        goto L_C0A1CA4;
    v0_2 = (*(signed char *)((v0_1 + 0x721E))) != 1;
    if (v0_2)
        goto L_C0A1C62;
    v0_3 = math_angle_between_points_xz((v0_1 + 0x20), (R13 + 0x20));
    v0_4 = *(int *)((v0_1 + 0x30));
    v0_2 = ((unsigned short)(v0_3 - v0_4));
    if (((0x8000 & (unsigned short)(v0_3 - v0_4)) == 0))
        goto L_C0A1C56;
    v0_2 = ((v0_2 | 0xFFFF0000));
L_C0A1C56:;
    if (((int)v0_2 > (int)0x2AAA))
        goto L_C0A1CA4;
    if (((int)v0_2 < (int)0xFFFFD556))
        goto L_C0A1CA4;
L_C0A1C62:;
    pl_change_state(v0_1, 0xA, 0x6, 0x0);
    return pl_gauge_on_cpu_state10_b(v0_1);
L_C0A1B1A:;
    (((struct o721F_uchar *)(v0_1))->v) = 0xF;
    goto L_C0A1B20;
}

int pl_change_state(int a4, int a5, int a6, int a7)
{
    int stk[3];
    register int t0;
    register int t8;
    register int t12;
    register int t13;

    *(unsigned char *)(((int)stk + 0)) = a5;
    *(unsigned char *)(((int)stk + 4)) = a6;
    *(unsigned char *)((a4 + 0x9)) = 0x0;
    *(unsigned char *)((a4 + 0xD)) = 0x0;
    *(unsigned char *)((a4 + 0xC)) = 0x0;
    *(unsigned char *)((a4 + 0xB)) = 0x0;
    *(unsigned char *)((a4 + 0xA)) = 0x0;
    t0 = *(signed char *)(((int)stk + 0));
    if (t0 != 9) {
        (((struct o710A_uchar *)(a4))->v) = 0x0;
        (((struct o710B_uchar *)(a4))->v) = 0x0;
        (((struct o710C_uchar *)(a4))->v) = 0x0;
    }
    if (t0 != 10) {
        (((struct o7238_uchar *)(a4))->v) = 0x0;
        (((struct o721F_uchar *)(a4))->v) = 0x0;
    }
    (((struct o71BB_uchar *)(a4))->v) = (*(signed char *)((a4 + 0x71BA)));
    pl_reset_combo_counter(a4);
    (((struct o7210_uchar *)(a4))->v) = 0x0;
    pl_timer_arm_forever(a4);
    t8 = *(signed char *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (t8 << 2);
    (((struct o7216_uchar *)(a4))->v) =
        (*(signed char *)(((t8 << 2) + ((int)g_pl_state_flags_tbl))));
    if ((*(signed char *)0xC7F304A) == 0) {
        t12 = *(int *)(((*(int *)(((int)stk + 8))) + ((int)g_pl_state_enter_tbl)));
        t13 = *(signed char *)(((int)stk + 4));
        return ((int (*)(int, int, int, int))(t12))(a4, t13, a6, a7);
    }
    return 0x7216;
}
