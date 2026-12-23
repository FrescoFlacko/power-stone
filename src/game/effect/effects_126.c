/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c04a4c4-0c04a8ec) */

/* named globals (symbols.txt) */
extern char g_res_kyoutsuu[];
struct o118_uint {
    char p[0x118];
    unsigned int v;
};
struct o2FC_int {
    char p[0x2FC];
    int v;
};
struct o50_float {
    char p[0x50];
    float v;
};
struct o54_float {
    char p[0x54];
    float v;
};
struct o58_float {
    char p[0x58];
    float v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
struct o10_uchar {
    char p[0x10];
    unsigned char v;
};
struct o11_uchar {
    char p[0x11];
    unsigned char v;
};
struct o12_uchar {
    char p[0x12];
    unsigned char v;
};
struct o8_float {
    char p[0x8];
    float v;
};
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_destroy(int);
int obj_part_change_model(int, int, int);
float math_rand_float(void);
int _modls(int);
int _modlu(int);
int memset(int, int, int);
int thunk_math_mat_get_translate(int, int);

int fx_spawn_state13_scatter(int a4)
{
    int stk[1];
    register int t0;
    register int t9;
    register int t6;
    register int t7;
    register int t8;

    *(unsigned char *)(((int)stk + 0)) = a4;
    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x8, 0x0);
    t9 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)(((int)stk + 0)));
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x1;
        *(unsigned int *)((t0 + 0x10)) = 0xC04A558;
        (((struct o118_uint *)(t0))->v) = 0x0;
        *(unsigned int *)((t0 + 0x34)) = 0x0;
        *(unsigned int *)((t0 + 0x30)) = 0x0;
        *(unsigned int *)((t0 + 0x2C)) = 0x0;
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        obj_part_set_model(((((struct o2FC_int *)(t0))->v)), ((int)g_res_kyoutsuu), 0x62);
        *(unsigned char *)((((((struct o2FC_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2FC_int *)(t0))->v)) + 0x2)) = 0x5;
        t6 = 0x0;
        t7 = (0x2E0 + t0);
        for (;;) {
            t8 = *(int *)((t7 + 0x0));
            t7 = (t7 + 0x4);
            *(unsigned char *)((t8 + 0x0)) = 0x0;
            t6 = (t6 + 0x1);
            *(unsigned short *)((t8 + 0x2)) = 0x21;
            if ((int)(signed char)t6 >= (int)0x7) {
                break;
            }
        }
        t9 = 0x21;
    }
    return t9;
}

int fx_tick_state13_scatter(int a4)
{
    int stk[2];

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R7;
    register float F10;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    v0_5 = a4;
    v0_2 = *(signed char *)((v0_5 + 0x8));
    v0_3 = (v0_2);
    v0_0 = (v0_5);
    v0_1 = ((0x308 + v0_5));
    if ((v0_2 == 0))
        goto L_C04A5AC;
    if ((v0_3 == 1))
        goto L_C04A5C2;
    if ((v0_3 != 2))
        goto L_C04A586;
L_C04A8A4:;
    return obj_destroy(v0_0);
L_C04A586:;
    if ((v0_3 != 3))
        goto L_C04A58E;
    goto L_C04A8A4;
L_C04A58E:;
L_C04A8C0:;
    return v0_3;
L_C04A5C2:;
    v0_2 = (((struct o2FC_int *)(v0_0))->v);
    v0_3 = *(signed char *)((v0_0 + 0x3));
    *(unsigned int *)(((int)stk + 4)) =
        ((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x2C0),
        (v0_2 + 0x4));
    (((struct o8_float *)(v0_2))->v) = (((((struct o8_float *)(v0_2))->v)) + 40.0f);
    *(unsigned int *)((v0_2 + 0x14)) = (unsigned short)((*(int *)((v0_2 + 0x14))) + 0xFC00);
    v0_4 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_4 - 1);
    v0_2 = (0x0);
    v0_3 = (0x4);
    FPUL_ = (0x42200000);
    if (!(((short)(v0_4 - 1) == 0)))
        goto L_C04A7E2;
    (((struct oEC_ushort *)(v0_0))->v) = 0x1;
    v0_5 = *(int *)(((((*(signed char *)((v0_1 + 0x10))) << 2) + (0x2E0 + v0_0)) + 0x0));
    v0_4 = (v0_5);
    if (((*(signed char *)((v0_5 + 0x0))) == 0))
        goto L_C04A644;
    goto L_C04A7E2;
L_C04A7E2:;
    *(unsigned int *)(((int)stk + 4)) = v0_1;
    v0_6 = ((v0_1 + 0x8));
    v0_4 = (v0_2);
    v0_7 = ((v0_1 + 0x8));
L_C04A7F0:;
    v0_8 = *(int *)((((v0_4 << 2) + (0x2E0 + v0_0)) + 0x0));
    v0_5 = (v0_8);
    if (((*(signed char *)((v0_8 + 0x0))) == 0))
        goto L_C04A856;
    v0_8 = *(signed char *)(((v0_1 + v0_4) + 0x0));
    *(unsigned char *)(((v0_1 + v0_4) + 0x0)) = (v0_8 - 1);
    if (((signed char)(v0_8 - 1) != 0))
        goto L_C04A856;
    *(unsigned char *)(((*(int *)(((int)stk + 4))) + 0x0)) = v0_3;
    v0_8 = *(signed char *)((v0_7 + 0x0));
    *(unsigned char *)((v0_7 + 0x0)) = (v0_8 + 0x1);
    if (((int)(signed char)(v0_8 + 0x1) <= (int)0x3))
        goto L_C04A84C;
    *(unsigned char *)((v0_5 + 0x0)) = v0_2;
    (((struct o11_uchar *)(v0_1))->v) = ((*(signed char *)((v0_1 + 0x11))) - 1);
L_C04A856:;
    v0_5 = (int)(v0_4 + 0x1) < (int)0x7;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x1);
    v0_6 = ((v0_6 + 0x1));
    v0_4 = ((v0_4 + 0x1));
    v0_7 = ((v0_7 + 0x1));
    if (v0_5)
        goto L_C04A7F0;
    if (((*(signed char *)((0xC7EB27E +
                            (unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                             (unsigned short)0x72D0)))) == 13))
        goto L_C04A88E;
    if (((*(signed char *)((v0_1 + 0x12))) != 0))
        goto L_C04A88E;
    (((struct o12_uchar *)(v0_1))->v) = 0x1;
    *(unsigned char *)((((((struct o2FC_int *)(v0_0))->v)) + 0x0)) = v0_2;
L_C04A88E:;
    v0_3 = (0x12);
    if (((*(signed char *)((v0_1 + 0x12))) == 0))
        goto L_C04A8C0;
    v0_3 = (0x11);
    if (((*(signed char *)((v0_1 + 0x11))) != 0))
        goto L_C04A8C0;
    *(unsigned char *)((v0_0 + 0x8)) = 0x2;
    v0_3 = (0x2);
    goto L_C04A8C0;
L_C04A84C:;
    obj_part_change_model(v0_5, 0xC4CFA68, ((*(signed char *)((v0_6 + 0x0))) + 0x65));
    goto L_C04A856;
L_C04A644:;
    if (((*(signed char *)((v0_1 + 0x12))) == 0))
        goto L_C04A650;
    goto L_C04A7E2;
L_C04A650:;
    (((struct oEC_ushort *)(v0_0))->v) = 0x8;
    *(unsigned char *)((v0_4 + 0x0)) = 0x1;
    *(unsigned char *)((((*(signed char *)((v0_1 + 0x10))) + (v0_1 + 0x8)) + 0x0)) = v0_2;
    *(unsigned char *)((((*(signed char *)((v0_1 + 0x10))) + v0_1) + 0x0)) = v0_3;
    obj_part_change_model(
        v0_4, 0xC4CFA68,
        ((*(signed char *)((((*(signed char *)((v0_1 + 0x10))) + (v0_1 + 0x8)) + 0x0))) + 0x65));
    v0_5 = *(signed char *)((v0_0 + 0x3));
    *(unsigned int *)(((int)stk + 4)) =
        ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x2C0),
        (v0_4 + 0x4));
    *(int *)((int)stk + 0) = (0x4 + v0_4);
    w0_3 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = (0x4 + v0_4);
    v0_6 = (0xC0DF940);
    w0_1 = (255.0f);
    w0_2 = (2.14748365e+09f);
    w0_0 = ((w0_3 * 255.0f));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_3 * 255.0f)))
        goto L_C04A6D2;
    w0_0 = ((w0_0 - (w0_2 + w0_2)));
L_C04A6D2:;
    v0_5 = (int)((unsigned int)(int)w0_0 % (unsigned int)0x3C);
    w0_0 = ((float)v0_5);
    FPUL_ = (v0_5);
    if (((int)v0_5 >= 0))
        goto L_C04A6EC;
    w0_0 = ((w0_0 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C04A6EC:;
    v0_5 = *(int *)((int)stk + 0);
    *(float *)((v0_5 + 0x0)) = ((*(float *)((v0_5 + 0x0))) + (w0_0 + -30.0f));
    *(int *)((int)stk + 0) = (0x8 + v0_4);
    w0_3 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = (0x8 + v0_4);
    w0_2 = (2.14748365e+09f);
    w0_0 = ((w0_3 * w0_1));
    v0_5 = (((2.14748365e+09f > (w0_3 * w0_1))));
    FPUL_ = (0x4F000000);
    if ((v0_5))
        goto L_C04A75E;
    w0_0 = ((w0_0 - (w0_2 + w0_2)));
L_C04A75E:;
    v0_5 = (int)((unsigned int)(int)w0_0 % (unsigned int)0x28);
    w0_0 = ((float)v0_5);
    FPUL_ = (v0_5);
    if (((int)v0_5 >= 0))
        goto L_C04A778;
    w0_0 = ((w0_0 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C04A778:;
    v0_5 = *(int *)((int)stk + 0);
    *(float *)((v0_5 + 0x0)) = ((*(float *)((v0_5 + 0x0))) + (w0_0 + 30.0f));
    *(int *)((int)stk + 0) = (0xC + v0_4);
    w0_3 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = (0xC + v0_4);
    w0_0 = (w0_3);
    w0_2 = (2.14748365e+09f);
    w0_0 = ((w0_3 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_3 * w0_1)))
        goto L_C04A7A0;
    w0_0 = ((w0_0 - (w0_2 + w0_2)));
L_C04A7A0:;
    v0_4 = (int)((unsigned int)(int)w0_0 % (unsigned int)0x3C);
    w0_0 = ((float)v0_4);
    FPUL_ = (v0_4);
    if (((int)v0_4 >= 0))
        goto L_C04A7BA;
    w0_0 = ((w0_0 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C04A7BA:;
    v0_4 = *(int *)((int)stk + 0);
    w0_1 = *(float *)((v0_4 + 0x0));
    *(float *)((v0_4 + 0x0)) = (w0_1 + (w0_0 + -30.0f));
    (((struct o10_uchar *)(v0_1))->v) =
        ((int)((int)((*(signed char *)((v0_1 + 0x10))) + 0x1) % (int)0x6));
    (((struct o11_uchar *)(v0_1))->v) = ((*(signed char *)((v0_1 + 0x11))) + 0x1);
    w0_0 = ((w0_1 + (w0_0 + -30.0f)));
    goto L_C04A7E2;
L_C04A5AC:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0x8;
    memset(v0_1, 0x0, 0x14);
    goto L_C04A5C2;
}
