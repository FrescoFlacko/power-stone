/* ending scene state, groups of ending sprites, staff roll controller (same ending mode) (0c0158d8-0c01628c) */

struct o0_float {
    float v;
};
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
struct o28_float {
    char p[0x28];
    float v;
};
struct o2C_float {
    char p[0x2C];
    float v;
};
struct o30_float {
    char p[0x30];
    float v;
};
struct o34_float {
    char p[0x34];
    float v;
};
struct o38_float {
    char p[0x38];
    float v;
};
struct o3C_float {
    char p[0x3C];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct o40_uint {
    char p[0x40];
    unsigned int v;
};
struct o44_uint {
    char p[0x44];
    unsigned int v;
};
struct oC_float {
    char p[0xC];
    float v;
};
int eyecatch_draw_tile(int);
int obj_step_pos_vel_acc(int);
int math_atan2_angle16(int, int, int, int, float, float);
float math_cos_angle16(int);
float math_rand_float(void);
float math_sin_angle16(int);
int _modlu(int);
int eyecatch_tick_title_tile(int, int, int, int, float, float, float, float, float, float, float);

int eyecatch_tick_flying_tile(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                 float f9);

int eyecatch_tick_flying_tile(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                 float f9)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register int R8;
    register int R10;
    register float F1;
    register int T_;
    register int FPUL_;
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
    register float w0_3;
    register float w0_4;
    v0_3 = a4;
    v0_2 = a7;
    w0_0 = f4;
    w0_0 = f5;
    w0_0 = f9;
    v0_0 = (v0_3);
    if (((*(int *)0xC7F3028) == 0))
        goto L_C015BC0;
L_C015FAA:;
    v0_1 = *(signed char *)((v0_0 + 0x7));
    v0_4 = (v0_1);
    if ((v0_1 == 0))
        goto L_C015FC6;
    return eyecatch_draw_tile(v0_0);
L_C015FC6:;
    return v0_4;
L_C015BC0:;
    v0_5 = *(signed char *)((v0_0 + 0x0));
    v0_4 = ((unsigned char)v0_5);
    v0_1 = (0x0);
    w0_0 = (0.0f);
    if (((unsigned char)v0_5 == 0))
        goto L_C015C08;
    if ((v0_4 == 1))
        goto L_C015C5A;
    goto L_C015FAA;
L_C015C5A:;
    v0_5 = *(signed char *)((v0_0 + 0x1));
    v0_4 = ((unsigned char)v0_5);
    v0_6 = (0xC0DF940);
    w0_1 = (255.0f);
    if (((unsigned char)v0_5 == 0))
        goto L_C015C84;
    if ((v0_4 != 1))
        goto L_C015C70;
    v0_2 = *(signed char *)((v0_0 + 0x2));
    v0_4 = ((unsigned char)v0_2);
    if (((unsigned char)v0_2 == 0))
        goto L_C015EF2;
    if ((v0_4 == 1))
        goto L_C015F26;
    goto L_C015FAA;
L_C015F26:;
    v0_2 = *(int *)((v0_0 + 0x8));
    *(unsigned int *)((v0_0 + 0x8)) = (v0_2 - 1);
    if (((v0_2 - 1) != 0))
        goto L_C015FAA;
    *(unsigned char *)((v0_0 + 0x1)) = ((*(signed char *)((v0_0 + 0x1))) + 0x1);
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    *(unsigned char *)((v0_0 + 0x2)) = v0_1;
    goto L_C015FAA;
L_C015EF2:;
    if (((unsigned char)(*(signed char *)0xC361C79) != 3))
        goto L_C015FAA;
    *(unsigned char *)((v0_0 + 0x2)) = ((*(signed char *)((v0_0 + 0x2))) + 0x1);
    w0_0 = math_rand_float();
    w0_2 = (w0_0);
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_0 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_0 * w0_1)))
        goto L_C015F16;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015F16:;
    *(unsigned int *)((v0_0 + 0x8)) = (((int)((unsigned int)(int)w0_2 % (unsigned int)0x1E)) + 0x1);
    FPUL_ = ((int)w0_2);
    goto L_C015FAA;
L_C015C70:;
    if ((v0_4 != 2))
        goto L_C015C78;
    v0_2 = *(signed char *)((v0_0 + 0x2));
    v0_4 = ((unsigned char)v0_2);
    if (((unsigned char)v0_2 == 0))
        goto L_C015F52;
    if ((v0_4 == 1))
        goto L_C015F74;
    goto L_C015FAA;
L_C015F74:;
    obj_step_pos_vel_acc(v0_0);
    if ((!(((((struct o20_float *)(v0_0))->v)) > ((((struct o4_float *)0xC0160B8)->v)))))
        goto L_C015FAA;
    *(unsigned char *)((v0_0 + 0x1)) = ((*(signed char *)((v0_0 + 0x1))) + 0x1);
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    *(unsigned char *)((v0_0 + 0x2)) = v0_1;
    goto L_C015FAA;
L_C015F52:;
    *(unsigned char *)((v0_0 + 0x2)) = ((*(signed char *)((v0_0 + 0x2))) + 0x1);
    (((struct o28_float *)(v0_0))->v) = w0_0;
    (((struct o34_float *)(v0_0))->v) = w0_0;
    (((struct o2C_float *)(v0_0))->v) = w0_0;
    (((struct o38_float *)(v0_0))->v) = ((((struct o0_float *)0xC0160B8)->v));
    (((struct o30_float *)(v0_0))->v) = w0_0;
    (((struct o3C_float *)(v0_0))->v) = w0_0;
    goto L_C015F74;
L_C015C78:;
    if ((v0_4 != 3))
        goto L_C015C80;
    *(unsigned char *)((v0_0 + 0x0)) = ((*(signed char *)((v0_0 + 0x0))) + 0x1);
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    *(unsigned char *)((v0_0 + 0x2)) = v0_1;
    *(unsigned char *)((v0_0 + 0x1)) = v0_1;
    *(unsigned char *)((v0_0 + 0x7)) = v0_1;
    goto L_C015FAA;
L_C015C80:;
    goto L_C015FAA;
L_C015C84:;
    v0_5 = *(signed char *)((v0_0 + 0x2));
    v0_4 = ((unsigned char)v0_5);
    if (((unsigned char)v0_5 == 0))
        goto L_C015CB0;
    if ((v0_4 == 1))
        goto L_C015CDE;
    if ((v0_4 != 2))
        goto L_C015C98;
    obj_step_pos_vel_acc(v0_0);
    v0_2 = *(int *)((v0_0 + 0x8));
    *(unsigned int *)((v0_0 + 0x8)) = (v0_2 - 1);
    if (((v0_2 - 1) != 0))
        goto L_C015EAE;
    *(unsigned char *)((v0_0 + 0x1)) = ((*(signed char *)((v0_0 + 0x1))) + 0x1);
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    *(unsigned char *)((v0_0 + 0x2)) = v0_1;
L_C015EAE:;
    if (((unsigned char)(*(signed char *)0xC361C79) != 2))
        goto L_C015FAA;
    *(unsigned char *)((v0_0 + 0x1)) = 0x1;
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    *(unsigned char *)((v0_0 + 0x2)) = v0_1;
    v0_1 = *(signed char *)((v0_0 + 0x5));
    (((struct o1C_float *)(v0_0))->v) =
        (*(float *)((((((unsigned char)v0_1 << 2) << 1) + 0xC17EA8C) + 0x0)));
    (((struct o20_float *)(v0_0))->v) =
        ((((struct o4_float *)(((((unsigned char)v0_1 << 2) << 1) + 0xC17EA8C)))->v));
    goto L_C015FAA;
L_C015C98:;
    goto L_C015EAE;
L_C015CDE:;
    v0_4 = *(int *)((v0_0 + 0x8));
    *(unsigned int *)((v0_0 + 0x8)) = (v0_4 - 1);
    if (((v0_4 - 1) == 0))
        goto L_C015CEC;
    goto L_C015EAE;
L_C015CEC:;
    *(unsigned char *)((v0_0 + 0x2)) = ((*(signed char *)((v0_0 + 0x2))) + 0x1);
    *(unsigned char *)((v0_0 + 0x3)) = v0_1;
    w0_4 = math_rand_float();
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C015D0C;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015D0C:;
    *(unsigned int *)((v0_0 + 0x8)) = (((int)((unsigned int)(int)w0_2 % (unsigned int)0x6)) + 0x5);
    *(unsigned char *)((v0_0 + 0x7)) = 0x1;
    v0_4 = *(short *)0xC361C7E;
    *(unsigned short *)0xC361C7E = (v0_4 - 1);
    w0_2 = 6.0f;
    w0_2 = w0_2 + 0.00999999978f * ((float)(short)((v0_4 - 1) + 0x1));
    (((struct o24_float *)(v0_0))->v) = w0_2;
    w0_4 = math_rand_float();
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C015D50;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015D50:;
    (((struct o40_uint *)(v0_0))->v) =
        ((((int)((unsigned int)(int)w0_2 % (unsigned int)0x15)) - 10) * 0xB6);
    v0_2 =
        math_atan2_angle16(v0_3, 0x0, 0x0, v0_2, ((-((((struct o20_float *)(v0_0))->v))) + 240.0f),
                           ((-((((struct o1C_float *)(v0_0))->v))) + 320.0f));
    w0_4 = math_rand_float();
    v0_2 = ((v0_2 + 0x7FFF));
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C015DA2;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015DA2:;
    *(float *)(((int)stk + 4)) = ((((struct o1C_float *)(v0_0))->v));
    *(float *)(((int)stk + 8)) = ((((struct o20_float *)(v0_0))->v));
    w0_4 = math_rand_float();
    v0_2 = ((v0_2 + ((((int)((unsigned int)(int)w0_2 % (unsigned int)0x3D)) - 30) * 0xB6)));
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C015DD8;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015DD8:;
    v0_3 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x8);
    *(int *)((int)stk + 0) = (v0_0 + 0x1C);
    w0_1 = math_cos_angle16(v0_2);
    w0_2 = (float)(v0_3 * v0_3);
    (((struct oC_float *)(((int)stk + 0)))->v) = (w0_2 + 320.0f);
    w0_3 = ((((struct o1C_float *)(v0_0))->v));
    w0_3 = w0_3 + ((w0_2 + 320.0f)) * w0_1;
    (((struct o1C_float *)(v0_0))->v) = w0_3;
    FPUL_ = (0x43A00000);
    *(int *)((int)stk + 0) = (v0_0 + 0x20);
    w0_1 = *(float *)(((int)stk + 12));
    w0_2 = ((((struct o20_float *)(v0_0))->v));
    w0_2 = w0_2 + w0_1 * (math_sin_angle16(v0_2));
    (((struct o20_float *)(v0_0))->v) = w0_2;
    (((struct o28_float *)(v0_0))->v) =
        (((*(float *)(((int)stk + 4))) - ((((struct o1C_float *)(v0_0))->v))) /
         (float)(*(int *)((v0_0 + 0x8))));
    v0_2 = *(int *)((v0_0 + 0x8));
    (((struct o2C_float *)(v0_0))->v) =
        (((*(float *)(((int)stk + 8))) - ((((struct o20_float *)(v0_0))->v))) / (float)v0_2);
    (((struct o34_float *)(v0_0))->v) = w0_0;
    (((struct o38_float *)(v0_0))->v) = w0_0;
    w0_2 = (w0_1);
    FPUL_ = (v0_2);
    goto L_C015EAE;
L_C015CB0:;
    *(unsigned char *)((v0_0 + 0x2)) = ((*(signed char *)((v0_0 + 0x2))) + 0x1);
    w0_4 = math_rand_float();
    w0_2 = (w0_4);
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C015CCA;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C015CCA:;
    v0_3 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x4);
    *(unsigned int *)((v0_0 + 0x8)) = ((v0_3 + 0x1) * (v0_3 + 0x1));
    v0_3 = ((v0_3 + 0x1));
    FPUL_ = ((int)w0_2);
    goto L_C015CDE;
L_C015C08:;
    *(unsigned char *)((v0_0 + 0x0)) = ((*(signed char *)((v0_0 + 0x0))) + 0x1);
    *(unsigned char *)((v0_0 + 0x7)) = v0_1;
    *(unsigned char *)((v0_0 + 0xC)) = v0_1;
    v0_3 = *(signed char *)((v0_0 + 0x5));
    (((struct o1C_float *)(v0_0))->v) =
        (*(float *)((((((unsigned char)v0_3 << 2) << 1) + 0xC17EA8C) + 0x0)));
    (((struct o20_float *)(v0_0))->v) =
        ((((struct o4_float *)(((((unsigned char)v0_3 << 2) << 1) + 0xC17EA8C)))->v));
    (((struct o18_float *)(v0_0))->v) = 2.5f;
    (((struct o14_float *)(v0_0))->v) = 2.5f;
    (((struct o30_float *)(v0_0))->v) = w0_0;
    (((struct o3C_float *)(v0_0))->v) = w0_0;
    v0_3 = *(signed char *)((v0_0 + 0x5));
    (((struct o44_uint *)(v0_0))->v) = (*(int *)(((((unsigned char)v0_3 << 2) + 0xC361C80) + 0x0)));
    (((struct o10_float *)(v0_0))->v) = 1.0f;
    v0_3 = ((((unsigned char)v0_3 << 2) + 0xC361C80));
    goto L_C015C5A;
}

int eyecatch_update_tiles(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                 float f9, float f10)
{
    register int t0;
    register int t3;
    register int t10;

    t0 = 0x0;
    for (;;) {
        t3 = *(signed char *)((((short)(((((t0 << 2) << 1) + t0) << 2) << 1) + 0xC361CD0) + 0x4));
        if ((unsigned char)t3 != 0) {
            t10 = (unsigned char)t3;
            if ((unsigned char)t3 != 1) {
            } else {
                t10 = (eyecatch_tick_title_tile(((short)(((((t0 << 2) << 1) + t0) << 2) << 1) + 0xC361CD0), a5,
                                    a6, a7, f4, f5, f6, f7, f8, f9, f10));
            }
        } else {
            t10 = (eyecatch_tick_flying_tile(((short)(((((t0 << 2) << 1) + t0) << 2) << 1) + 0xC361CD0), a5, a6,
                                a7, f4, f5, f6, f7, f8, f9));
        }
        t0 = (t0 + 0x1);
        if ((int)t0 >= (int)0x15) {
            break;
        }
    }
    return t10;
}
