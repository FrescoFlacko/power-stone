/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0c6e6c-0c0c74bc) */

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
struct o28_float {
    char p[0x28];
    float v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o40_float {
    char p[0x40];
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
struct oEE_short {
    char p[0xEE];
    short v;
};
struct oEE_ushort {
    char p[0xEE];
    unsigned short v;
};
struct oF0_short {
    char p[0xF0];
    short v;
};
struct oF0_ushort {
    char p[0xF0];
    unsigned short v;
};
struct oF2_short {
    char p[0xF2];
    short v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int game_should_end_effects(void);
int obj_destroy(int);
int fx35_calc_angles_to_point(int, int, int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int _quick_odd_mvn(void);

float fx_update_35(int a4)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register int R6;
    register int R7;
    register int R8;
    register float F0;
    register float F1;
    register float F2;
    register float F12;
    register float F15;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    v0_3 = a4;
    v0_2 = (game_should_end_effects()) == 0;
    v0_1 = (0x0);
    v0_0 = (v0_3);
    if (v0_2)
        goto L_C0C71C0;
    *(unsigned char *)((v0_0 + 0x8)) = 0x3;
L_C0C71C0:;
    v0_3 = *(signed char *)((v0_0 + 0x8));
    v0_2 = (v0_3);
    v0_4 = (0xC0DFA50);
    v0_4 = (0xC0DF4D0);
    if ((v0_3 == 0))
        goto L_C0C71F0;
    if ((v0_2 == 1))
        goto L_C0C720C;
    if ((v0_2 != 2))
        goto L_C0C71D6;
    *(int *)((int)stk + 0) = (v0_0 + 0x20);
    w0_1 = math_sin_angle16((*(int *)((v0_0 + 0x30))));
    w0_0 = (((struct o20_float *)(v0_0))->v);
    w0_1 = (w0_1 * (math_cos_angle16((*(int *)((v0_0 + 0x2C))))));
    w0_0 = w0_0;
    w0_0 = w0_0 + 5.0f * w0_1;
    (((struct o20_float *)(v0_0))->v) = w0_0;
    *(int *)((int)stk + 0) = (v0_0 + 0x28);
    w0_1 = math_cos_angle16((*(int *)((v0_0 + 0x30))));
    w0_0 = (((struct o28_float *)(v0_0))->v);
    w0_1 = (w0_1 * (math_cos_angle16((*(int *)((v0_0 + 0x2C))))));
    w0_0 = w0_0;
    w0_0 = w0_0 + 5.0f * w0_1;
    (((struct o28_float *)(v0_0))->v) = w0_0;
    w0_0 = math_sin_angle16((*(int *)((v0_0 + 0x2C))));
    (((struct o24_float *)(v0_0))->v) = (((((struct o24_float *)(v0_0))->v)) + ((-(w0_0 * 5.0f))));
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o40_float *)(v0_1))->v) = (((((struct o40_float *)(v0_1))->v)) - 0.199999988f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) + 0.799999952f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) + 0.799999952f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    w0_1 = (((struct o24_float *)(v0_1))->v);
    (((struct o24_float *)(v0_1))->v) = (w0_1 - 0.199999988f);
    v0_2 = (0x24);
    F0 = ((-(w0_0 * 5.0f)));
    if (((w0_1 - 0.199999988f) > 0.0f))
        goto L_C0C747A;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
L_C0C747A:;
    return F0;
L_C0C71D6:;
    if ((v0_2 != 3))
        goto L_C0C71DE;
    v0_2 = ((obj_destroy(v0_0)));
    goto L_C0C747A;
L_C0C71DE:;
    goto L_C0C747A;
L_C0C720C:;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x10)) = ((*(int *)((v0_2 + 0x10))) + 0xE38);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x14)) = ((*(int *)((v0_2 + 0x14))) + 0x71C);
    (((struct oF2_ushort *)(v0_0))->v) = (((((struct oF2_short *)(v0_0))->v)) + 0x800);
    w0_1 = math_sin_angle16(((((struct oF2_short *)(v0_0))->v)));
    w0_2 = (0.0f);
    w0_0 = (w0_1);
    if ((w0_1 > 0.0f))
        goto L_C0C723E;
    (((struct oF2_ushort *)(v0_0))->v) = v0_1;
    w0_0 = (w0_2);
L_C0C723E:;
    (((struct o1C_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = ((w0_0 / 2.0f) + 1.0f);
    (((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = ((w0_0 / 2.0f) + 1.0f);
    (((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = ((w0_0 / 2.0f) + 1.0f);
    (((struct o1C_float *)((*(int *)(((0x2E0 + v0_0) + 0x4)))))->v) =
        (((((struct o1C_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) / 10.0f);
    (((struct o20_float *)((*(int *)(((0x2E0 + v0_0) + 0x4)))))->v) =
        (((((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) / 10.0f);
    (((struct o24_float *)((*(int *)(((0x2E0 + v0_0) + 0x4)))))->v) =
        (((((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) / 10.0f);
    w0_1 = ((w0_0 / 2.0f) + 1.0f);
    v0_2 = (0xF0);
    v0_3 = ((0x2E0 + v0_0));
    w0_0 = (10.0f);
    w0_0 = w0_1;
    if ((((((struct oF0_short *)(v0_0))->v)) == 0))
        goto L_C0C72A4;
    *(unsigned short *)((v0_0 + v0_2)) = ((*(short *)((v0_0 + v0_2))) - 1);
L_C0C72A4:;
    if ((((((struct oEE_short *)(v0_0))->v)) == 0))
        goto L_C0C733E;
    if ((((((struct oF0_short *)(v0_0))->v)) != 0))
        goto L_C0C733E;
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) - 1);
    v0_2 = *(int *)(((*(int *)((v0_0 + 0x1C))) + 0x1C));
    *(int *)((int)stk + 0) = ((int)stk + 4);
    fx35_calc_angles_to_point(v0_2, v0_0, R6, R7, ((int)stk + 4));
    v0_5 = *(int *)((v0_0 + 0x30));
    v0_6 = *(int *)((((int)stk + 4) + 0x4));
    v0_4 = (((int)stk + 4));
    v0_3 = (0x38E);
    v0_2 = ((unsigned short)(v0_6 - v0_5));
    R6 = (0x8000);
    R7 = (0xAAA);
    if (((int)(unsigned short)(v0_6 - v0_5) < (int)0xAAA))
        goto L_C0C72F4;
    if (((int)v0_2 > (int)0xF556))
        goto L_C0C72F4;
    if (((int)v0_2 >= (int)R6))
        goto L_C0C72EE;
    *(unsigned int *)((v0_0 + 0x30)) = ((*(int *)((v0_0 + 0x30))) + v0_3);
L_C0C72F4:;
    v0_5 = *(int *)((v0_0 + 0x2C));
    v0_4 = *(int *)((v0_4 + 0x0));
    v0_2 = ((unsigned short)(v0_4 - v0_5));
    if (((int)(unsigned short)(v0_4 - v0_5) < (int)R7))
        goto L_C0C733E;
    if (((int)v0_2 > (int)0xF556))
        goto L_C0C733E;
    if (((int)v0_2 >= (int)R6))
        goto L_C0C7338;
    *(unsigned int *)((v0_0 + 0x2C)) = ((*(int *)((v0_0 + 0x2C))) + v0_3);
L_C0C733E:;
    *(int *)((int)stk + 0) = (v0_0 + 0x20);
    w0_1 = math_sin_angle16((*(int *)((v0_0 + 0x30))));
    w0_0 = (((struct o20_float *)(v0_0))->v);
    w0_1 = (w0_1 * (math_cos_angle16((*(int *)((v0_0 + 0x2C))))));
    w0_0 = w0_0;
    w0_0 = w0_0 + 20.0f * w0_1;
    (((struct o20_float *)(v0_0))->v) = w0_0;
    *(int *)((int)stk + 0) = (v0_0 + 0x28);
    w0_1 = math_cos_angle16((*(int *)((v0_0 + 0x30))));
    w0_0 = (((struct o28_float *)(v0_0))->v);
    w0_1 = (w0_1 * (math_cos_angle16((*(int *)((v0_0 + 0x2C))))));
    w0_0 = w0_0;
    w0_0 = w0_0 + 20.0f * w0_1;
    (((struct o28_float *)(v0_0))->v) = w0_0;
    w0_0 = math_sin_angle16((*(int *)((v0_0 + 0x2C))));
    (((struct o24_float *)(v0_0))->v) = (((((struct o24_float *)(v0_0))->v)) + ((-(w0_0 * 20.0f))));
    F0 = ((-(w0_0 * 20.0f)));
    if (((*(signed char *)((v0_0 + 0x2D8))) != 0))
        goto L_C0C73A0;
    if (((*(signed char *)((v0_0 + 0x108))) == 0))
        goto L_C0C73C8;
L_C0C73A0:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    *(unsigned char *)((((((struct o2E4_int *)(v0_0))->v)) + 0x0)) = v0_1;
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((((((struct o2E0_int *)(v0_0))->v)) + 0x10)) = *(struct mv3 *)(0xC153214);
    }
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((((((struct o2E0_int *)(v0_0))->v)) + 0x1C)) = *(struct mv3 *)(0xC153208);
    }
L_C0C73C8:;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    v0_2 = (0xEC);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0C747A;
    *(unsigned char *)((v0_0 + 0x8)) = 0x3;
    v0_2 = (0x3);
    goto L_C0C747A;
L_C0C7338:;
    *(unsigned int *)((v0_0 + 0x2C)) = ((*(int *)((v0_0 + 0x2C))) - v0_3);
    goto L_C0C733E;
L_C0C72EE:;
    *(unsigned int *)((v0_0 + 0x30)) = ((*(int *)((v0_0 + 0x30))) - v0_3);
    goto L_C0C72F4;
L_C0C71F0:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0x258;
    (((struct oEE_ushort *)(v0_0))->v) = 0x1E;
    (((struct oF0_ushort *)(v0_0))->v) = 0x5;
    (((struct oF2_ushort *)(v0_0))->v) = v0_1;
    goto L_C0C720C;
}
