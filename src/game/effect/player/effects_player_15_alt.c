/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0bbaf8-0c0bc1ec) */

struct o101_uchar {
    char p[0x101];
    unsigned char v;
};
struct o102_uchar {
    char p[0x102];
    unsigned char v;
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
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o2E8_int {
    char p[0x2E8];
    int v;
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
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int game_should_end_effects(void);
int obj_destroy(int);
float math_signed_sqrt(float);
extern int math_atan_angle16();
float math_cos_angle16(int);
float math_rand_float(void);
float math_sin_angle16(int);
int _modlu(int);
int thunk_math_mat_get_translate(int, int);

float fx_update_jack_projectile_alt(int a4)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register int R7;
    register float F0;
    register float F1;
    register float F12;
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
    v0_5 = a4;
    v0_1 = (game_should_end_effects()) == 0;
    v0_6 = (0x7);
    v0_0 = (v0_5);
    v0_2 = (0x3C);
    if (v0_1)
        goto L_C0BBD30;
    *(unsigned char *)((v0_0 + 0x8)) = v0_6;
L_C0BBD30:;
    v0_7 = *(signed char *)((v0_0 + 0x8));
    v0_4 = (v0_7);
    v0_1 = (0x14);
    v0_5 = (0x1);
    v0_3 = (0x0);
    if ((v0_7 == 0))
        goto L_C0BBD78;
    if ((v0_4 == 1))
        goto L_C0BBD88;
    if ((v0_4 == 2))
        goto L_C0BBDAC;
    if ((v0_4 != 3))
        goto L_C0BBD4C;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    v0_4 = (0xEC);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0BC1C0;
    *(unsigned short *)((v0_0 + v0_4)) = v0_2;
    *(unsigned char *)((v0_0 + 0x8)) = 0x4;
    v0_4 = (0x4);
L_C0BC1C0:;
    return F0;
L_C0BBD4C:;
    if ((v0_4 != 4))
        goto L_C0BBD54;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0BC0E6;
    *(unsigned char *)((v0_0 + 0x8)) = v0_6;
L_C0BC0E6:;
    if (((*(signed char *)((v0_0 + 0x2D8))) == 0))
        goto L_C0BC0FE;
    (((struct o101_uchar *)(v0_0))->v) = v0_3;
    (((struct o102_uchar *)(v0_0))->v) = v0_3;
    (((struct oEC_ushort *)(v0_0))->v) = v0_2;
    *(unsigned char *)((v0_0 + 0x8)) = 0x5;
L_C0BC0FE:;
    (((struct o20_float *)(v0_0))->v) =
        (((((struct o20_float *)(v0_0))->v)) + ((((struct o38_float *)(v0_0))->v)));
    (((struct o24_float *)(v0_0))->v) =
        (((((struct o24_float *)(v0_0))->v)) - ((((struct o3C_float *)(v0_0))->v)));
    (((struct o28_float *)(v0_0))->v) =
        (((((struct o28_float *)(v0_0))->v)) + ((((struct o40_float *)(v0_0))->v)));
    v0_4 = (0x28);
    goto L_C0BC1C0;
L_C0BBD54:;
    if ((v0_4 != 5))
        goto L_C0BBD5C;
    v0_2 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_2 - 1);
    v0_4 = (0xEC);
    if (((short)(v0_2 - 1) != 0))
        goto L_C0BC1C0;
    *(unsigned short *)((((((struct o2E0_int *)(v0_0))->v)) + 0x2)) = 0x41F;
    *(unsigned short *)((((((struct o2E4_int *)(v0_0))->v)) + 0x2)) = 0x41F;
    (((struct o40_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = 1.0f;
    (((struct o40_float *)(((((struct o2E4_int *)(v0_0))->v))))->v) = 1.0f;
    (((struct oEC_ushort *)(v0_0))->v) = v0_1;
    *(unsigned char *)((v0_0 + 0x8)) = 0x6;
    v0_4 = (0x6);
    goto L_C0BC1C0;
L_C0BBD5C:;
    if ((v0_4 != 6))
        goto L_C0BBD64;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o40_float *)(v0_1))->v) = (((((struct o40_float *)(v0_1))->v)) - 0.049999997f);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o40_float *)(v0_1))->v) = (((((struct o40_float *)(v0_1))->v)) - 0.049999997f);
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    v0_4 = (0xEC);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0BC1C0;
    *(unsigned char *)((v0_0 + 0x8)) = v0_6;
    v0_4 = (v0_6);
    goto L_C0BC1C0;
L_C0BBD64:;
    if ((v0_4 != 7))
        goto L_C0BBD6C;
    v0_4 = ((obj_destroy(v0_0)));
    goto L_C0BC1C0;
L_C0BBD6C:;
    goto L_C0BC1C0;
L_C0BBDAC:;
    v0_5 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_5 - 1);
    v0_4 = (0xEC);
    if (((short)(v0_5 - 1) == 0))
        goto L_C0BBDBE;
    goto L_C0BC1C0;
L_C0BBDBE:;
    v0_4 = *(signed char *)(((*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x1C))) + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + 0xC7E40C4) +
                     0x71F1))) *
                 (short)0xDC0)),
        (((int)stk + 0) + 0x4));
    w0_1 = (((struct o20_float *)(v0_0))->v);
    w0_5 = *(float *)(((int)stk + 4));
    w0_2 = (((*(float *)(((int)stk + 12))) - ((((struct o28_float *)(v0_0))->v))));
    w0_3 = ((w0_5 - w0_1));
    w0_0 = (((*(float *)(((int)stk + 8))) - ((((struct o24_float *)(v0_0))->v))));
    w0_4 = (9.99999997e-07f);
    if (((w0_5 - w0_1) != 0.0f))
        goto L_C0BBE18;
    w0_3 = (w0_4);
L_C0BBE18:;
    w0_1 = (0.0f);
    if ((w0_0 != 0.0f))
        goto L_C0BBE22;
    w0_0 = (w0_4);
L_C0BBE22:;
    if ((w0_2 != w0_1))
        goto L_C0BBE28;
    w0_2 = (w0_4);
L_C0BBE28:;
    w0_1 = (w0_2 * w0_2);
    w0_1 = w0_1 + w0_3 * w0_3;
    w0_1 = math_signed_sqrt(w0_1);
    v0_4 = ((((int (*)(float))(math_atan_angle16))(((-w0_1) / w0_0))));
    if ((!(0.0f > w0_0)))
        goto L_C0BBE4C;
    v0_4 = ((v0_4 + 0x8000));
L_C0BBE4C:;
    w0_5 = math_rand_float();
    v0_5 = (0xA);
    v0_6 = (0xC0DF940);
    w0_0 = (255.0f);
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_5 * 255.0f));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * 255.0f)))
        goto L_C0BBE68;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBE68:;
    w0_5 = math_rand_float();
    v0_6 = (((int)((unsigned int)(int)w0_1 % (unsigned int)v0_5)));
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_5 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_0)))
        goto L_C0BBE8C;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBE8C:;
    w0_5 = math_rand_float();
    v0_6 = ((v0_6 + ((int)((unsigned int)(int)w0_1 % (unsigned int)v0_5))));
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_5 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_0)))
        goto L_C0BBEEA;
    w0_4 = ((w0_4 + w0_4));
    w0_1 = ((w0_1 - w0_4));
L_C0BBEEA:;
    v0_7 = (int)((unsigned int)(int)w0_1 % (unsigned int)v0_5);
    w0_1 = ((float)((v0_6 + v0_7) + 0x4B));
    FPUL_ = (((v0_6 + v0_7) + 0x4B));
    if (((int)((v0_6 + v0_7) + 0x4B) >= 0))
        goto L_C0BBF0C;
    w0_1 = ((w0_1 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0BBF0C:;
    *(unsigned int *)((v0_0 + 0x2C)) =
        (-(unsigned short)(v0_4 + (int)((w0_1 * 65536.0f) / 360.0f)));
    v0_4 = ((((int (*)(int, int, int, int, float))(math_atan_angle16))(
        (-(unsigned short)(v0_4 + (int)((w0_1 * 65536.0f) / 360.0f))), v0_3, v0_2, R7,
        ((-w0_2) / w0_3))));
    if ((!(0.0f > w0_3)))
        goto L_C0BBF3A;
    v0_4 = ((v0_4 + 0x8000));
L_C0BBF3A:;
    w0_2 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_2 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_0)))
        goto L_C0BBF50;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBF50:;
    w0_2 = math_rand_float();
    v0_6 = (((int)((unsigned int)(int)w0_1 % (unsigned int)v0_5)));
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_2 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_0)))
        goto L_C0BBF74;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBF74:;
    w0_2 = math_rand_float();
    v0_6 = ((v0_6 + ((int)((unsigned int)(int)w0_1 % (unsigned int)v0_5))));
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_2 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_0)))
        goto L_C0BBF98;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBF98:;
    v0_2 = (int)((unsigned int)(int)w0_1 % (unsigned int)v0_5);
    w0_1 = ((float)((v0_6 + v0_2) + 0x4B));
    FPUL_ = (((v0_6 + v0_2) + 0x4B));
    if (((int)((v0_6 + v0_2) + 0x4B) >= 0))
        goto L_C0BBFBA;
    w0_1 = ((w0_1 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0BBFBA:;
    *(unsigned int *)((v0_0 + 0x30)) = (unsigned short)(v0_4 + (int)((w0_1 * 65536.0f) / 360.0f));
    w0_2 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_2 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_0)))
        goto L_C0BBFE4;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BBFE4:;
    v0_2 = (int)((unsigned int)(int)w0_1 % (unsigned int)0x168);
    w0_1 = ((float)v0_2);
    FPUL_ = (v0_2);
    if (((int)v0_2 >= 0))
        goto L_C0BBFFE;
    w0_1 = ((w0_1 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0BBFFE:;
    *(unsigned int *)((v0_0 + 0x34)) = (int)w0_1;
    w0_2 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_1 = ((w0_2 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_0)))
        goto L_C0BC018;
    w0_1 = ((w0_1 - (w0_4 + w0_4)));
L_C0BC018:;
    v0_2 = (int)((unsigned int)(int)w0_1 % (unsigned int)v0_1);
    w0_4 = ((float)(v0_2 + 0x32));
    v0_3 = (((0.0f > (float)(v0_2 + 0x32))));
    FPUL_ = ((v0_2 + 0x32));
    if ((!v0_3))
        goto L_C0BC062;
    w0_0 = ((w0_4 + 4.2949673e+09f));
L_C0BC064:;
    w0_1 = (w0_0 * (math_sin_angle16(((-(*(int *)((v0_0 + 0x2C)))) + 0x14000))));
    (((struct o38_float *)(v0_0))->v) =
        (w0_1 * (math_cos_angle16(((-(*(int *)((v0_0 + 0x30)))) + 0x14000))));
    (((struct o3C_float *)(v0_0))->v) =
        (w0_0 * (math_cos_angle16(((-(*(int *)((v0_0 + 0x2C)))) + 0x14000))));
    w0_2 = math_sin_angle16(((-(*(int *)((v0_0 + 0x2C)))) + 0x14000));
    w0_1 = math_sin_angle16(((-(*(int *)((v0_0 + 0x30)))) + 0x14000));
    w0_0 = (w0_0 * w0_2);
    (((struct o40_float *)(v0_0))->v) = (w0_0 * w0_1);
    (((struct oEC_ushort *)(v0_0))->v) = v0_1;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_4 = ((v0_1 + 0x1));
    F0 = (w0_1);
    goto L_C0BC1C0;
L_C0BC062:;
    w0_0 = (w0_4);
    goto L_C0BC064;
L_C0BBD88:;
    v0_4 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_4 - 1);
    if (((short)(v0_4 - 1) != 0))
        goto L_C0BBDAC;
    *(unsigned char *)((((((struct o2E4_int *)(v0_0))->v)) + 0x0)) = v0_5;
    *(unsigned char *)((((((struct o2E8_int *)(v0_0))->v)) + 0x0)) = v0_3;
    (((struct oEC_ushort *)(v0_0))->v) = v0_5;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C0BBDAC;
L_C0BBD78:;
    (((struct o2D9_uchar *)(v0_0))->v) = 0x2;
    (((struct oEC_ushort *)(v0_0))->v) = v0_5;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C0BBD88;
}
