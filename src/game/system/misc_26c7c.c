/* not identified yet (keep old name) (0c026c7c-0c0276c4) */

int cmd_input_step_change_dir(int a4, int a5);
int cmd_input_update(int a4, int a5, int a6, int a7);
struct o2DC_int {
    char p[0x2DC];
    int v;
};

int cmd_input_load_script(int a4, int a5, int a6);
int cmd_input_step_multi_press(int a4, int a5);
int cmd_input_step_press_exact(int a4, int a5);
int cmd_input_step_hold_exact(int a4, int a5);
int cmd_input_step_raw_any(int a4, int a5);
int cmd_input_step_raw_exact(int a4, int a5);
int cmd_input_step_exact(int a4, int a5);
int cmd_input_step_hold_time(int a4, int a5);
int cmd_input_step_change(int a4, int a5);
int cmd_input_step_change_dir(int a4, int a5);
int cmd_input_step_release(int a4, int a5);
int cmd_input_step_complete(int a4, int a5);

int cmd_input_reset_all(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;

    t0 = 0xC362E70;
    t1 = 0x0;
    t2 = 0xC362AB0;
    for (;;) {
        t3 = (0x0 + t0);
        t4 = (0x0 + t2);
        t5 = 0x0;
        for (;;) {
            t5 = (t5 + 0x1);
            *(unsigned short *)((t4 + 0x2)) = 0x0;
            *(unsigned short *)((t4 + 0x0)) = 0x0;
            *(unsigned int *)((t4 + 0x4)) = 0x0;
            *(unsigned short *)((t4 + 0x8)) = 0x0;
            *(unsigned char *)((t3 + 0x4)) = 0x0;
            *(unsigned short *)((t3 + 0x2)) = 0x0;
            *(unsigned char *)((t3 + 0x5)) = 0x0;
            *(unsigned short *)((t3 + 0x0)) = 0x0;
            *(unsigned short *)((t3 + 0x6)) = 0x0;
            t3 = (t3 + 0xA);
            t4 = (t4 + 0xC);
            if ((int)(unsigned char)t5 >= (int)0x28) {
                break;
            }
        }
        t1 = (t1 + 0x1);
        t2 = (t2 + 0x1E0);
        t0 = (t0 + 0x190);
        if ((int)(unsigned char)t1 >= (int)0x2) {
            break;
        }
    }
    return 0x0;
}


int cmd_input_load_script(int a4, int a5, int a6)
{
    register int t1;

    t1 = *(int *)(((*(int *)((((unsigned char)a5 << 2) + 0xC32100C))) + ((unsigned char)a6 << 2)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a6 << 1) + (unsigned char)a6) << 2)) +
                         0x0)) = (*(short *)((t1 + 0x0)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a6 << 1) + (unsigned char)a6) << 2)) +
                         0x2)) = (*(short *)((t1 + 0x2)));
    *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                        (short)((((unsigned char)a6 << 1) + (unsigned char)a6) << 2)) +
                       0x4)) = t1;
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a6 << 1) + (unsigned char)a6) << 2)) +
                         0x8)) = 0x0;
    return 0x0;
}

int cmd_input_step_multi_press(int a4, int a5)
{
    int stk[1];
    register int t4;
    register int t5;
    register int t6;
    register int t8;
    register int t10;
    register int t14;
    register int t21;

    t4 = *(int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                    (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                   0x4));
    *(unsigned short *)(((int)stk + 0)) =
        ((~(*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x2)))) &
         (*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x0))));
    t5 = *(short *)(((int)stk + 0));
    t6 = 0x0;
    if ((0x400 & (unsigned short)t5) != 0) {
        t6 = 0x1;
    }
    t8 = t6;
    if ((0x4 & (unsigned short)t5) != 0) {
        t8 = (t6 + 0x1);
    }
    t10 = t8;
    if (((unsigned short)t5 & 0x2) != 0) {
        t10 = (t8 + 0x1);
    }
    if ((int)(unsigned short)t10 > (int)0x2) {
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x0)) = (*(short *)(((t4 + 0x10) + 0x0)));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (*(short *)(((t4 + 0x10) + 0x2)));
        *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                            (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                           0x4)) = (t4 + 0x10);
        t21 = 0x0;
    } else {
        t14 = *(short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                           (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                          0x2));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (t14 - 1);
        if ((short)(t14 - 1) == 0) {
            *(unsigned short *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                                  (0xC362AB0 + (short)((short)(unsigned char)a4 * (short)0x1E0))) +
                                 0x0)) = 0x0;
        }
        t21 = 0x1;
    }
    return t21;
}

int cmd_input_step_press_exact(int a4, int a5)
{
    int stk[1];
    register int t4;
    register int t5;
    register int t14;

    *(unsigned short *)(((int)stk + 0)) =
        ((~(*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x2)))) &
         (*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x0))));
    t4 = *(short *)(((int)stk + 0));
    t5 = *(int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                    (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                   0x4));
    if (((unsigned short)(*(short *)((t5 + 0x8))) & (unsigned short)t4) ==
        (unsigned short)(*(short *)((t5 + 0x6)))) {
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x0)) = (*(short *)(((t5 + 0x10) + 0x0)));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (*(short *)(((t5 + 0x10) + 0x2)));
        *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                            (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                           0x4)) = (t5 + 0x10);
        return 0x0;
    }
    if (((unsigned short)t4 & (unsigned short)(*(short *)((t5 + 0xC)))) !=
        (unsigned short)(*(short *)((t5 + 0xA)))) {
        t14 = *(short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                           (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                          0x2));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (t14 - 1);
        if ((short)(t14 - 1) == 0) {
            *(unsigned short *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                                  (0xC362AB0 + (short)((short)(unsigned char)a4 * (short)0x1E0))) +
                                 0x0)) = 0x0;
        }
    } else {
        *(unsigned short *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                              (0xC362AB0 + (short)((short)(unsigned char)a4 * (short)0x1E0))) +
                             0x0)) = 0x0;
    }
    return 0x1;
}

int cmd_input_step_hold_exact(int a4, int a5)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_0 = a4;
    v0_2 = a5;
    *(unsigned short *)(((int)stk + 0)) =
        (*(short *)(((((unsigned char)v0_0 << 2) << 1) + 0xC362A90)));
    v0_3 = *(short *)(((int)stk + 0));
    v0_4 = *(int *)(((((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0) +
                      (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2)) +
                     0x4));
    v0_5 = (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2);
    v0_1 = (((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0));
    v0_2 = (v0_4);
    v0_5 = v0_5;
    v0_6 = ((unsigned short)v0_3);
    if ((((unsigned short)(*(short *)((v0_4 + 0x8))) & (unsigned short)v0_3) !=
         (unsigned short)(*(short *)((v0_4 + 0x6)))))
        goto L_C027122;
    *(unsigned short *)(((v0_1 + v0_5) + 0x0)) = (*(short *)(((v0_2 + 0x10) + 0x0)));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (*(short *)(((v0_2 + 0x10) + 0x2)));
    *(unsigned int *)(((v0_1 + v0_5) + 0x4)) = (v0_2 + 0x10);
    v0_0 = (0x0);
L_C027154:;
    return v0_0;
L_C027122:;
    if (((v0_6 & (unsigned short)(*(short *)((v0_2 + 0xC)))) ==
         (unsigned short)(*(short *)((v0_2 + 0xA)))))
        goto L_C02713E;
    v0_2 = *(short *)(((v0_1 + v0_5) + 0x2));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (v0_2 - 1);
    v0_1 = ((v0_1 + v0_5));
    if (((short)(v0_2 - 1) != 0))
        goto L_C027152;
L_C02713E:;
    *(unsigned short *)(((v0_5 + (0xC362AB0 + (short)((short)(unsigned char)v0_0 * (short)0x1E0))) +
                         0x0)) = 0x0;
L_C027152:;
    v0_0 = (0x1);
    goto L_C027154;
}

int cmd_input_step_raw_any(int a4, int a5)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_0 = a4;
    v0_2 = a5;
    *(unsigned short *)(((int)stk + 0)) =
        (*(short *)(((((unsigned char)v0_0 << 2) << 1) + 0xC362AA0)));
    v0_3 = *(short *)(((int)stk + 0));
    v0_4 = *(int *)(((((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0) +
                      (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2)) +
                     0x4));
    v0_5 = (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2);
    v0_1 = (((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0));
    v0_2 = (v0_4);
    v0_5 = v0_5;
    v0_6 = ((unsigned short)v0_3);
    if (((((unsigned short)(*(short *)((v0_4 + 0x8))) & (unsigned short)v0_3) &
          (unsigned short)(*(short *)((v0_4 + 0x6)))) == 0))
        goto L_C0271C4;
    *(unsigned short *)(((v0_1 + v0_5) + 0x0)) = (*(short *)(((v0_2 + 0x10) + 0x0)));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (*(short *)(((v0_2 + 0x10) + 0x2)));
    *(unsigned int *)(((v0_1 + v0_5) + 0x4)) = (v0_2 + 0x10);
    v0_0 = (0x0);
L_C0271F6:;
    return v0_0;
L_C0271C4:;
    if ((((v0_6 & (unsigned short)(*(short *)((v0_2 + 0xC)))) &
          (unsigned short)(*(short *)((v0_2 + 0xA)))) != 0))
        goto L_C0271E0;
    v0_2 = *(short *)(((v0_1 + v0_5) + 0x2));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (v0_2 - 1);
    v0_1 = ((v0_1 + v0_5));
    if (((short)(v0_2 - 1) != 0))
        goto L_C0271F4;
L_C0271E0:;
    *(unsigned short *)(((v0_5 + (0xC362AB0 + (short)((short)(unsigned char)v0_0 * (short)0x1E0))) +
                         0x0)) = 0x0;
L_C0271F4:;
    v0_0 = (0x1);
    goto L_C0271F6;
}

int cmd_input_step_raw_exact(int a4, int a5)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_0 = a4;
    v0_2 = a5;
    *(unsigned short *)(((int)stk + 0)) =
        (*(short *)(((((unsigned char)v0_0 << 2) << 1) + 0xC362AA0)));
    v0_3 = *(short *)(((int)stk + 0));
    v0_4 = *(int *)(((((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0) +
                      (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2)) +
                     0x4));
    v0_5 = (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2);
    v0_1 = (((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0));
    v0_2 = (v0_4);
    v0_5 = v0_5;
    v0_6 = ((unsigned short)v0_3);
    if ((((unsigned short)(*(short *)((v0_4 + 0x8))) & (unsigned short)v0_3) !=
         (unsigned short)(*(short *)((v0_4 + 0x6)))))
        goto L_C02725A;
    *(unsigned short *)(((v0_1 + v0_5) + 0x0)) = (*(short *)(((v0_2 + 0x10) + 0x0)));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (*(short *)(((v0_2 + 0x10) + 0x2)));
    *(unsigned int *)(((v0_1 + v0_5) + 0x4)) = (v0_2 + 0x10);
    v0_0 = (0x0);
L_C02728C:;
    return v0_0;
L_C02725A:;
    if (((v0_6 & (unsigned short)(*(short *)((v0_2 + 0xC)))) ==
         (unsigned short)(*(short *)((v0_2 + 0xA)))))
        goto L_C027276;
    v0_2 = *(short *)(((v0_1 + v0_5) + 0x2));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (v0_2 - 1);
    v0_1 = ((v0_1 + v0_5));
    if (((short)(v0_2 - 1) != 0))
        goto L_C02728A;
L_C027276:;
    *(unsigned short *)(((v0_5 + (0xC362AB0 + (short)((short)(unsigned char)v0_0 * (short)0x1E0))) +
                         0x0)) = 0x0;
L_C02728A:;
    v0_0 = (0x1);
    goto L_C02728C;
}

int cmd_input_step_exact(int a4, int a5)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_0 = a4;
    v0_2 = a5;
    *(unsigned short *)(((int)stk + 0)) =
        (*(short *)(((((unsigned char)v0_0 << 2) << 1) + 0xC362A90)));
    v0_3 = *(short *)(((int)stk + 0));
    v0_4 = *(int *)(((((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0) +
                      (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2)) +
                     0x4));
    v0_5 = (short)((((unsigned char)v0_2 << 1) + (unsigned char)v0_2) << 2);
    v0_1 = (((short)((short)(unsigned char)v0_0 * (short)0x1E0) + 0xC362AB0));
    v0_2 = (v0_4);
    v0_5 = v0_5;
    v0_6 = ((unsigned short)v0_3);
    if ((((unsigned short)(*(short *)((v0_4 + 0x8))) & (unsigned short)v0_3) !=
         (unsigned short)(*(short *)((v0_4 + 0x6)))))
        goto L_C0272FC;
    *(unsigned short *)(((v0_1 + v0_5) + 0x0)) = (*(short *)(((v0_2 + 0x10) + 0x0)));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (*(short *)(((v0_2 + 0x10) + 0x2)));
    *(unsigned int *)(((v0_1 + v0_5) + 0x4)) = (v0_2 + 0x10);
    v0_0 = (0x0);
L_C02732E:;
    return v0_0;
L_C0272FC:;
    if (((v0_6 & (unsigned short)(*(short *)((v0_2 + 0xC)))) ==
         (unsigned short)(*(short *)((v0_2 + 0xA)))))
        goto L_C027318;
    v0_2 = *(short *)(((v0_1 + v0_5) + 0x2));
    *(unsigned short *)(((v0_1 + v0_5) + 0x2)) = (v0_2 - 1);
    v0_1 = ((v0_1 + v0_5));
    if (((short)(v0_2 - 1) != 0))
        goto L_C02732C;
L_C027318:;
    *(unsigned short *)(((v0_5 + (0xC362AB0 + (short)((short)(unsigned char)v0_0 * (short)0x1E0))) +
                         0x0)) = 0x0;
L_C02732C:;
    v0_0 = (0x1);
    goto L_C02732E;
}

int cmd_input_step_hold_time(int a4, int a5)
{
    int stk[1];
    register int t4;
    register int t7;

    *(unsigned short *)(((int)stk + 0)) =
        (*(short *)(((((unsigned char)a4 << 2) << 1) + 0xC362A90)));
    t4 = *(int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                    (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                   0x4));
    if (((unsigned short)(*(short *)(((int)stk + 0))) & (unsigned short)(*(short *)((t4 + 0x8)))) ==
        (unsigned short)(*(short *)((t4 + 0x6)))) {
        t7 = *(short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                         0x2));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (t7 - 1);
        if ((short)(t7 - 1) == 0) {
            *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                                  (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                                 0x0)) = (*(short *)(((t4 + 0x10) + 0x0)));
            *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                                  (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                                 0x2)) = (*(short *)(((t4 + 0x10) + 0x2)));
            *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                                (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                               0x4)) = (t4 + 0x10);
            return 0x0;
        }
        return 0x1;
    }
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                         0x0)) = 0x0;
    return 0x1;
}

int cmd_input_step_change(int a4, int a5)
{
    int stk[1];
    register int t5;
    register int t9;

    *(unsigned short *)(((int)stk + 0)) =
        ((*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x2))) ^
         (*(short *)((((((unsigned char)a4 << 2) << 1) + 0xC362A90) + 0x0))));
    t5 = *(int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                    (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                   0x4));
    if (((unsigned short)(*(short *)(((int)stk + 0))) & (unsigned short)(*(short *)((t5 + 0x8)))) !=
        0) {
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x0)) = (*(short *)(((t5 + 0x10) + 0x0)));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (*(short *)(((t5 + 0x10) + 0x2)));
        *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                            (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                           0x4)) = (t5 + 0x10);
    } else {
        t9 = *(short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                         0x2));
        *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                              (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                             0x2)) = (t9 - 1);
        if ((short)(t9 - 1) == 0) {
            *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                                  (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                                 0x0)) = 0x0;
        }
    }
    return 0x1;
}


int cmd_input_step_release(int a4, int a5)
{
    register int t3;

    t3 = *(int *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                    ((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0)) +
                   0x4));
    if (((unsigned short)(*(short *)(((((unsigned char)a4 << 2) << 1) + 0xC362A90))) &
         (unsigned short)(*(short *)((t3 + 0x8)))) != (unsigned short)(*(short *)((t3 + 0x6)))) {
        *(unsigned short *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                              ((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0)) +
                             0x0)) = (*(short *)(((t3 + 0x10) + 0x0)));
        *(unsigned short *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                              ((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0)) +
                             0x2)) = (*(short *)(((t3 + 0x10) + 0x2)));
        *(unsigned int *)((((short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2) +
                            ((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0)) +
                           0x4)) = (t3 + 0x10);
        return 0x0;
    }
    return 0x1;
}

int cmd_input_step_complete(int a4, int a5)
{
    register int t1;

    t1 = *(int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                    (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                   0x4));
    *(unsigned char *)(((((short)((short)(unsigned char)a4 * (short)0x190) + 0xC362E70) +
                         (short)((((unsigned char)a5 << 2) + (unsigned char)a5) << 1)) +
                        0x4)) = 0x1;
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x190) + 0xC362E70) +
                          (short)((((unsigned char)a5 << 2) + (unsigned char)a5) << 1)) +
                         0x2)) = (*(short *)((t1 + 0x2)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x190) + 0xC362E70) +
                          (short)((((unsigned char)a5 << 2) + (unsigned char)a5) << 1)) +
                         0x0)) = (*(short *)((t1 + 0x0)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x190) + 0xC362E70) +
                          (short)((((unsigned char)a5 << 2) + (unsigned char)a5) << 1)) +
                         0x6)) = (*(short *)((t1 + 0x4)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                         0x0)) = (*(short *)(((t1 + 0x12) + 0x0)));
    *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                        (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                       0x4)) = (t1 + 0x12);
    return 0x0;
}

int cmd_input_step_restart(int a4, int a5)
{
    register int t1;

    t1 = *(int *)(((*(int *)((((unsigned char)a4 << 2) + 0xC32100C))) + ((unsigned char)a5 << 2)));
    *(unsigned short *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                          (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                         0x0)) = 0x0;
    *(unsigned int *)(((((short)((short)(unsigned char)a4 * (short)0x1E0) + 0xC362AB0) +
                        (short)((((unsigned char)a5 << 1) + (unsigned char)a5) << 2)) +
                       0x4)) = t1;
    return 0x1;
}
