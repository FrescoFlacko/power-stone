/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c036a6c-0c036fe4) */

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
struct o38_float {
    char p[0x38];
    float v;
};
struct o3C_float {
    char p[0x3C];
    float v;
};
struct o40_float {
    char p[0x40];
    float v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
struct o105_uchar {
    char p[0x105];
    unsigned char v;
};
struct o106_uchar {
    char p[0x106];
    unsigned char v;
};
struct o107_uchar {
    char p[0x107];
    unsigned char v;
};
struct o1C_float {
    char p[0x1C];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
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
struct oC_float {
    char p[0xC];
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
int game_should_end_effects(void);
int obj_destroy(int);
float math_cos_angle16(int);
float math_rand_float(void);
float math_sin_angle16(int);
int _modlu(int);

int fx_spawn_wangtang_scatter(int a4, int a5)
{
    int stk[1];
    register int t0;
    register int t16;
    register int t6;
    register int t7;
    register int t8;

    *(unsigned char *)(((int)stk + 0)) = a5;
    t0 = ((int (*)(int, int, int, int))obj_create)(0x6, 0x1, 0xA, 0x0);
    t16 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned int *)((t0 + 0x10)) = 0xC036B3C;
        *(unsigned int *)((t0 + 0x1C)) = a4;
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        (((struct o20_float *)(t0))->v) = ((((struct o20_float *)(a4))->v));
        (((struct o24_float *)(t0))->v) = ((((struct o24_float *)(a4))->v));
        (((struct o28_float *)(t0))->v) = ((((struct o28_float *)(a4))->v));
        (((struct o38_float *)(t0))->v) = 0.0f;
        (((struct o3C_float *)(t0))->v) = 0.0f;
        (((struct o40_float *)(t0))->v) = 0.0f;
        *(unsigned int *)((t0 + 0x2C)) = 0x0;
        *(unsigned int *)((t0 + 0x30)) = 0x0;
        *(unsigned int *)((t0 + 0x34)) = 0x0;
        (((struct oF2_ushort *)(t0))->v) = (unsigned char)(*(signed char *)(((int)stk + 0)));
        t6 = 0x0;
        t7 = 0x0;
        for (;;) {
            t8 = *(signed char *)((a4 + 0x3));
            obj_part_set_model((*(int *)((((0x2E0 + t0) + t7) + 0x0))),
                               ((signed char)((((t8 << 1) + t8) << 2) << 1) + 0xC6002D0), 0x6);
            *(unsigned char *)(((*(int *)((((0x2E0 + t0) + t7) + 0x0))) + 0x0)) = 0x1;
            t6 = (t6 + 0x1);
            *(unsigned short *)(((*(int *)((((0x2E0 + t0) + t7) + 0x0))) + 0x2)) = 0x1F;
            t7 = (t7 + 0x4);
            if ((int)t6 >= (int)0xA) {
                break;
            }
        }
        t16 = 0x1F;
    }
    return t16;
}

int fx_tick_wangtang_scatter(int a4)
{
    int stk[7];

    register int R1;
    register int R2;
    register int R7;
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
    register int v0_7;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    register float w0_6;
    v0_4 = a4;
    v0_3 = (game_should_end_effects()) == 0;
    v0_1 = (0x0);
    v0_0 = (v0_4);
    v0_2 = ((0x308 + v0_4));
    if (v0_3)
        goto L_C036B6A;
    *(unsigned char *)((v0_0 + 0x8)) = 0x3;
L_C036B6A:;
    v0_4 = *(signed char *)((v0_0 + 0x8));
    v0_5 = (v0_4);
    v0_3 = (0x168);
    v0_6 = (0xC0DF940);
    w0_0 = (255.0f);
    w0_1 = (655360.0f);
    w0_2 = (360.0f);
    if ((v0_4 == 0))
        goto L_C036BC8;
    if (!((v0_5 != 1)))
        goto L_C036CE6;
    if ((v0_5 != 2))
        goto L_C036B90;
    goto L_C036F96;
L_C036CE6:;
    (((struct o20_float *)(v0_0))->v) = ((((struct o20_float *)((*(int *)((v0_0 + 0x1C)))))->v));
    (((struct o24_float *)(v0_0))->v) = ((((struct o24_float *)((*(int *)((v0_0 + 0x1C)))))->v));
    (((struct o28_float *)(v0_0))->v) = ((((struct o28_float *)((*(int *)((v0_0 + 0x1C)))))->v));
    if (((*(signed char *)((0x71BA + (*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x1C)))))) == 11))
        goto L_C036D10;
    (((struct oF0_ushort *)(v0_0))->v) = 0x1;
L_C036D10:;
    if (((int)(*(signed char *)(((*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x1C))) + 0xB))) <=
         (int)0x2))
        goto L_C036D22;
    (((struct oF0_ushort *)(v0_0))->v) = 0x1;
L_C036D22:;
    v0_4 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_4 - 1);
    v0_6 = ((v0_4 - 1));
    if (((short)v0_6 != 0))
        goto L_C036D64;
    if ((((((struct oF0_short *)(v0_0))->v)) == 0))
        goto L_C036D64;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_5 = ((v0_1 + 0x1));
L_C036FB6:;
    return v0_5;
L_C036D64:;
    v0_5 = (0xEC);
    v0_4 = (v0_2);
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C036D72;
    *(unsigned short *)((v0_0 + v0_5)) = 0x1E;
L_C036D72:;
    *(unsigned int *)(((int)stk + 16)) = v0_4;
    *(unsigned int *)(((int)stk + 12)) = v0_4;
    *(unsigned int *)(((int)stk + 20)) = v0_4;
    *(float *)(((int)stk + 24)) = 1000.0f;
    v0_4 = (0x14000);
    w0_3 = (60.0f);
L_C036D86:;
    v0_6 = *(signed char *)(((v0_2 + v0_1) + 0x0));
    *(unsigned char *)(((v0_2 + v0_1) + 0x0)) = (v0_6 - 1);
    v0_5 = ((v0_1 << 2));
    if (((signed char)(v0_6 - 1) != 0))
        goto L_C036E32;
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_5) + 0x0));
    *(int *)((int)stk + 4) = (0x10 + v0_6);
    w0_6 = math_rand_float();
    *(unsigned int *)(((int)stk + 4)) = (0x10 + v0_6);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_0)))
        goto L_C036DBC;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C036DBC:;
    v0_6 = (int)((unsigned int)(int)w0_4 % (unsigned int)v0_3);
    w0_4 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C036DDA;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C036DDA:;
    *(unsigned int *)(((*(int *)((int)stk + 4)) + 0x0)) = (int)((w0_4 * w0_1) / w0_2);
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_5) + 0x0));
    *(int *)((int)stk + 4) = (0x14 + v0_6);
    w0_6 = math_rand_float();
    *(unsigned int *)(((int)stk + 4)) = (0x14 + v0_6);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_0)))
        goto L_C036E08;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C036E08:;
    v0_6 = (int)((unsigned int)(int)w0_4 % (unsigned int)v0_3);
    w0_4 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C036E26;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C036E26:;
    *(unsigned int *)(((*(int *)((int)stk + 4)) + 0x0)) = (int)((w0_4 * w0_1) / w0_2);
    FPUL_ = ((int)((w0_4 * w0_1) / w0_2));
L_C036E32:;
    if (((*(signed char *)(((v0_2 + v0_1) + 0x0))) != 0))
        goto L_C036E44;
    *(unsigned char *)(((v0_2 + v0_1) + 0x0)) = 0x1E;
L_C036E44:;
    (((struct o24_float *)((*(int *)((((0x2E0 + v0_0) + v0_5) + 0x0)))))->v) =
        ((float)(*(signed char *)(((v0_2 + v0_1) + 0x0))) / w0_3);
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_5) + 0x0));
    *(unsigned int *)(((int)stk + 8)) = v0_6;
    *(int *)((int)stk + 4) = (0x4 + v0_6);
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 20))) + 0x0));
    w0_4 = (((struct o50_float *)((*(int *)((v0_0 + 0x1C)))))->v);
    *(float *)(((int)stk + 0)) = (((float)v0_7 / w0_3) + w0_4);
    w0_5 = math_sin_angle16(((-(*(int *)(((*(int *)(((int)stk + 8))) + 0x10)))) + v0_4));
    *(float *)(((int)stk + 0)) = ((((float)v0_7 / w0_3) + w0_4) * w0_5);
    w0_4 = ((((float)v0_7 / w0_3) + w0_4) * w0_5);
    w0_4 =
        (w0_4 * (math_cos_angle16(
                    ((-(*(int *)(((*(int *)((((0x2E0 + v0_0) + v0_5) + 0x0))) + 0x14)))) + v0_4))));
    (((struct o4_float *)(v0_6))->v) = (-(w0_4 * 1000.0f));
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_5) + 0x0));
    *(unsigned int *)(((int)stk + 8)) = v0_6;
    v0_6 = ((0x8 + v0_6));
    v0_6 = v0_6;
    *(int *)((int)stk + 4) = v0_6;
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 12))) + 0x0));
    w0_4 = (((struct o54_float *)((*(int *)((v0_0 + 0x1C)))))->v);
    w0_5 = *(float *)(((int)stk + 24));
    *(float *)(((int)stk + 0)) = (w0_5 * (((float)v0_7 / w0_3) + w0_4));
    w0_4 = (w0_5 * (((float)v0_7 / w0_3) + w0_4));
    *(float *)((v0_6 + 0x0)) =
        (w0_4 * (math_cos_angle16(((-(*(int *)(((*(int *)(((int)stk + 8))) + 0x10)))) + v0_4))));
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_5) + 0x0));
    *(unsigned int *)(((int)stk + 8)) = v0_6;
    *(int *)((int)stk + 4) = (0xC + v0_6);
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 16))) + 0x0));
    w0_5 = (((struct o58_float *)((*(int *)((v0_0 + 0x1C)))))->v);
    *(float *)(((int)stk + 0)) = (((float)v0_7 / w0_3) + w0_5);
    w0_6 = math_sin_angle16(((-(*(int *)(((*(int *)(((int)stk + 8))) + 0x10)))) + v0_4));
    *(float *)(((int)stk + 0)) = ((((float)v0_7 / w0_3) + w0_5) * w0_6);
    w0_4 = math_sin_angle16(
        ((-(*(int *)(((*(int *)((((0x2E0 + v0_0) + v0_5) + 0x0))) + 0x14)))) + v0_4));
    w0_5 = ((((float)v0_7 / w0_3) + w0_5) * w0_6);
    w0_5 = (w0_5 * w0_4);
    (((struct oC_float *)(v0_6))->v) = (-(w0_5 * 1000.0f));
    *(unsigned int *)(((int)stk + 16)) = ((*(int *)(((int)stk + 16))) + 0x1);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x1);
    v0_6 = (int)(v0_1 + 0x1) >= (int)0xA;
    *(unsigned int *)(((int)stk + 20)) = ((*(int *)(((int)stk + 20))) + 0x1);
    v0_5 = (0xC036FDC);
    v0_1 = ((v0_1 + 0x1));
    w0_4 = (w0_4);
    if (v0_6)
        goto L_C036F92;
    goto L_C036D86;
L_C036F92:;
    goto L_C036FB6;
L_C036F96:;
    return obj_destroy(v0_0);
L_C036B90:;
    if ((v0_5 != 3))
        goto L_C036B98;
    goto L_C036F96;
L_C036B98:;
    goto L_C036FB6;
L_C036BC8:;
    v0_5 = (v0_1);
    w0_3 = (0.099999994f);
L_C036BCE:;
    v0_4 = *(int *)((((0x2E0 + v0_0) + (v0_5 << 2)) + 0x0));
    *(int *)((int)stk + 4) = (0x10 + v0_4);
    w0_6 = math_rand_float();
    *(unsigned int *)(((int)stk + 4)) = (0x10 + v0_4);
    v0_4 = ((v0_5 << 2));
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_0)))
        goto L_C036BF4;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C036BF4:;
    v0_6 = (int)((unsigned int)(int)w0_4 % (unsigned int)v0_3);
    w0_4 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C036C12;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C036C12:;
    *(unsigned int *)(((*(int *)((int)stk + 4)) + 0x0)) = (int)((w0_4 * w0_1) / w0_2);
    v0_6 = *(int *)((((0x2E0 + v0_0) + v0_4) + 0x0));
    *(int *)((int)stk + 4) = (0x14 + v0_6);
    w0_6 = math_rand_float();
    *(unsigned int *)(((int)stk + 4)) = (0x14 + v0_6);
    w0_4 = (w0_6);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_0)))
        goto L_C036C40;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C036C40:;
    v0_6 = (int)((unsigned int)(int)w0_4 % (unsigned int)v0_3);
    w0_4 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C036C5E;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C036C5E:;
    *(unsigned int *)(((*(int *)((int)stk + 4)) + 0x0)) = (int)((w0_4 * w0_1) / w0_2);
    *(unsigned int *)(((*(int *)((((0x2E0 + v0_0) + v0_4) + 0x0))) + 0x18)) = v0_1;
    (((struct o1C_float *)((*(int *)((((0x2E0 + v0_0) + v0_4) + 0x0)))))->v) = w0_3;
    (((struct o20_float *)((*(int *)((((0x2E0 + v0_0) + v0_4) + 0x0)))))->v) = w0_3;
    (((struct o24_float *)((*(int *)(((v0_4 + (0x2E0 + v0_0)) + 0x0)))))->v) = 0.0f;
    v0_4 = *(signed char *)((v0_0 + 0xF2));
    *(unsigned char *)(((v0_2 + v0_5) + 0x0)) = (((((v0_4 << 2) + v0_4) << 1) + v0_5) + 0x14);
    v0_4 = (int)(v0_5 + 0x1) < (int)0xA;
    v0_5 = ((v0_5 + 0x1));
    FPUL_ = ((int)((w0_4 * w0_1) / w0_2));
    if (v0_4)
        goto L_C036BCE;
    (((struct o105_uchar *)(v0_0))->v) = 0x1;
    (((struct o106_uchar *)(v0_0))->v) = 0x1;
    (((struct o107_uchar *)(v0_0))->v) = 0x1;
    v0_4 = (((struct oF2_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = ((((v0_4 << 2) + v0_4) << 1) + 0x32);
    (((struct oF0_ushort *)(v0_0))->v) = v0_1;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C036CE6;
}
