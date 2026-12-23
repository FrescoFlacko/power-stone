/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c033cd0-0c0342a0) */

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
struct o2E0_int {
    char p[0x2E0];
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
int obj_destroy(int);
int math_vec3_add(int, int, int);
int math_vec3_sub(int, int, int);
int math_vec3_mul_xyz(int, float, float, float);
int math_vec3i_add(int, int, int);
float math_rand_float(void);
int nlLoadMatrix(int);
int nlSelectMatrixStack(int);
int _modls(int);
int _modlu(int);
int nlCalcPoint(int, int);
int thunk_math_mat_get_translate(int, int);

float fx_tick_ryoma_blade_trail(int a4, int a5, int a6, int a7, float f4, float f5, float f6)
{
    int stk[7];

    register int R1;
    register float F0;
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
    v0_5 = a4;
    v0_0 = a7;
    w0_3 = f4;
    w0_0 = f5;
    w0_0 = f6;
    v0_4 = *(signed char *)((((unsigned short)((unsigned short)(*(signed char *)((v0_5 + 0x3))) *
                                               (unsigned short)0x72D0) +
                              0xC7E40C4) +
                             0x9));
    v0_0 = (v0_5);
    v0_5 = (0x0);
    v0_2 = (0xC7E40C4);
    v0_3 = (v0_4);
    v0_1 = (0xC7E40C4);
    if ((v0_4 == 0))
        goto L_C033D10;
    if ((v0_3 != 2))
        goto L_C033D58;
L_C033D10:;
    v0_3 = (0x72D0);
    if (((*(signed char *)((((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                              (unsigned short)0x72D0) +
                             v0_2) +
                            0x9))) == 2))
        goto L_C033D68;
    v0_2 = *(signed char *)((
        ((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) * (unsigned short)v0_3) +
         v0_2) +
        0x71BA));
    v0_3 = (v0_2);
    if ((v0_2 == 10))
        goto L_C033D68;
    if ((v0_3 == 11))
        goto L_C033D68;
    if ((v0_3 == 12))
        goto L_C033D68;
    if ((v0_3 == 22))
        goto L_C033D68;
    if ((v0_3 == 21))
        goto L_C033D68;
L_C033D58:;
    *(unsigned char *)((v0_0 + 0x1)) = v0_5;
    v0_6 = ((obj_destroy(v0_0)));
L_C03427E:;
    return F0;
L_C033D68:;
    v0_2 = *(signed char *)((v0_0 + 0x8));
    v0_6 = (v0_2);
    if ((v0_2 == 0))
        goto L_C033D8C;
    if ((v0_6 == 1))
        goto L_C033DAA;
    if ((v0_6 != 2))
        goto L_C033D7A;
    v0_6 = ((obj_destroy(v0_0)));
    goto L_C03427E;
L_C033D7A:;
    goto L_C03427E;
L_C033DAA:;
    v0_7 = *(signed char *)((v0_0 + 0x9));
    v0_6 = (v0_7);
    v0_2 = (0x9);
    v0_3 = (0x1);
    v0_4 = (0xC0DF940);
    v0_4 = (0x80);
    w0_4 = (0.0f);
    w0_0 = (0.111111104f);
    w0_1 = (1.0f);
    w0_2 = (255.0f);
    if ((v0_7 == 0))
        goto L_C033DE2;
    if ((v0_6 == 1))
        goto L_C033DFC;
    if ((v0_6 == 2))
        goto L_C033E14;
    if ((v0_6 != 3))
        goto L_C033DD6;
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) + 0x1);
    v0_5 = *(signed char *)((v0_0 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) +
                     0x71F1))) *
                 (short)0xDC0)),
        (v0_0 + 0x20));
    *(float *)(((int)stk + 8)) = w0_4;
    *(float *)(((int)stk + 4)) = w0_4;
    *(float *)(((int)stk + 12)) = 100.0f;
    nlSelectMatrixStack(0x1);
    nlLoadMatrix((((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                    (unsigned short)0x72D0) +
                   v0_1) +
                  0x3690));
    nlCalcPoint((((int)stk + 0) + 0x4), (((int)stk + 0) + 0x10));
    math_vec3_sub((((int)stk + 0) + 0x10), (((int)stk + 0) + 0x10), (v0_0 + 0x20));
    v0_5 = (((struct oF0_short *)(v0_0))->v);
    v0_6 = (((struct oF2_short *)(v0_0))->v);
    v0_7 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_7))->v) = ((float)v0_5 / (float)v0_6);
    (((struct o24_float *)(v0_7))->v) = ((float)v0_5 / (float)v0_6);
    (((struct o20_float *)(v0_7))->v) = ((float)v0_5 / (float)v0_6);
    math_vec3_mul_xyz((((int)stk + 0) + 0x10), (w0_1 - ((float)v0_5 / (float)v0_6)),
                      (w0_1 - ((float)v0_5 / (float)v0_6)), (w0_1 - ((float)v0_5 / (float)v0_6)));
    math_vec3_add((v0_0 + 0x20), (v0_0 + 0x20), (((int)stk + 0) + 0x10));
    v0_5 = (((struct o2E0_int *)(v0_0))->v);
    math_vec3i_add((v0_5 + 0x10), (v0_5 + 0x10), (v0_5 + 0x34));
    if (((*(signed char *)((
             (v0_1 + (unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                      (unsigned short)0x72D0)) +
             0x10B))) == 0))
        goto L_C0340B4;
    (((struct oF0_ushort *)(v0_0))->v) = (((((struct oF0_short *)(v0_0))->v)) + 0x1);
L_C0340B4:;
    (((struct oF0_ushort *)(v0_0))->v) = (((((struct oF0_short *)(v0_0))->v)) - 1);
    if ((((((struct oF0_short *)(v0_0))->v)) != 0))
        goto L_C0340CC;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    (((struct oF0_ushort *)(v0_0))->v) = v0_2;
L_C0340CC:;
    v0_1 = (int)((int)((((struct oEC_short *)(v0_0))->v)) % (int)v0_2);
    *(unsigned int *)(((int)stk + 0)) = ((0x2E0 + v0_0) + 0x4);
    v0_6 = (v0_1);
    v0_5 = (((-v0_1) + 0x9));
    v0_1 = (v0_2);
L_C0341C2:;
    if ((v0_1 != 0))
        goto L_C034120;
    goto L_C03427E;
L_C034120:;
    v0_0 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_0 + 0x4);
    v0_6 = (int)(v0_5 - 1) >= (int)v0_3;
    v0_0 = ((*(int *)((((v0_0 + 0x4) - 4) + 0x0))));
    v0_5 = ((v0_5 - 1));
    if (v0_6)
        goto L_C0341A8;
    *(unsigned char *)((v0_0 + 0x0)) = v0_3;
    w0_5 = math_rand_float();
    v0_5 = (v0_2);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C034148;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C034148:;
    *(unsigned int *)((v0_0 + 0x10)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    w0_5 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C034170;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C034170:;
    *(unsigned int *)((v0_0 + 0x14)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    w0_5 = math_rand_float();
    F0 = (w0_5);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C034198;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C034198:;
    *(unsigned int *)((v0_0 + 0x18)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    FPUL_ = ((int)w0_3);
L_C0341A8:;
    (((struct o20_float *)(v0_0))->v) = ((float)v0_5 * w0_1);
    (((struct o1C_float *)(v0_0))->v) = ((float)v0_5 * w0_0);
    (((struct o24_float *)(v0_0))->v) = ((float)v0_5 * w0_0);
    v0_6 = (0x24);
    v0_1 = ((v0_1 - 1));
    w0_3 = (((float)v0_5 * w0_0));
    FPUL_ = (v0_5);
    goto L_C0341C2;
L_C033DD6:;
    if ((v0_6 != 4))
        goto L_C033DDE;
    *(float *)(((int)stk + 8)) = w0_4;
    *(float *)(((int)stk + 4)) = w0_4;
    *(float *)(((int)stk + 12)) = 100.0f;
    nlSelectMatrixStack(0x1);
    nlLoadMatrix((((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                    (unsigned short)0x72D0) +
                   v0_1) +
                  0x3690));
    nlCalcPoint((((int)stk + 0) + 0x4), (v0_0 + 0x20));
    v0_2 = (v0_2);
    v0_3 = (((0x2E0 + v0_0) + 0x4));
L_C03423C:;
    if ((v0_2 != 0))
        goto L_C03420A;
    (((struct oF0_ushort *)(v0_0))->v) = (((((struct oF0_short *)(v0_0))->v)) - 1);
    v0_6 = (0xF0);
    if ((((((struct oF0_short *)(v0_0))->v)) != 0))
        goto L_C03427E;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_6 = ((v0_1 + 0x1));
    goto L_C03427E;
L_C03420A:;
    v0_1 = *(int *)((v0_3 + 0x0));
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) - w0_1);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) - w0_0);
    v0_6 = (0x20);
    v0_5 = (v0_1);
    v0_3 = ((v0_3 + 0x4));
    w0_3 = (0.0f);
    if ((!(0.0f > ((((struct o20_float *)(v0_1))->v)))))
        goto L_C03422A;
    *(float *)((v0_5 + v0_6)) = w0_4;
L_C03422A:;
    v0_6 = (0x1C);
    if ((!(w0_3 > ((((struct o1C_float *)(v0_5))->v)))))
        goto L_C034234;
    *(float *)((v0_5 + v0_6)) = w0_4;
L_C034234:;
    (((struct o24_float *)(v0_5))->v) = (*(float *)((v0_5 + v0_6)));
    v0_2 = ((v0_2 - 1));
    goto L_C03423C;
L_C033DDE:;
    goto L_C03427E;
L_C033E14:;
    v0_5 = *(signed char *)((v0_0 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) +
                     0x71F1))) *
                 (short)0xDC0)),
        (v0_0 + 0x20));
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) + 0x1);
    w0_3 = (0.299999982f);
    if (((((((struct oEC_short *)(v0_0))->v)) & 2) == 0))
        goto L_C033E84;
    v0_7 = (((struct o2E0_int *)(v0_0))->v);
    v0_6 = (0x1C);
    v0_5 = (v0_7);
    w0_3 = ((((((struct o1C_float *)(v0_7))->v)) - w0_3));
L_C033E8E:;
    *(float *)((v0_5 + v0_6)) = w0_3;
    v0_5 = (((struct o2E0_int *)(v0_0))->v);
    w0_3 = (((struct o1C_float *)(v0_5))->v);
    (((struct o24_float *)(v0_5))->v) = w0_3;
    (((struct o20_float *)(v0_5))->v) = w0_3;
    v0_5 = (((struct o2E0_int *)(v0_0))->v);
    math_vec3i_add((v0_5 + 0x10), (v0_5 + 0x10), (v0_5 + 0x34));
    if (((*(signed char *)((
             (v0_1 + (unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                      (unsigned short)0x72D0)) +
             0x10B))) == 0))
        goto L_C033ED0;
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
L_C033ED0:;
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) - 1);
    if ((((((struct oEE_short *)(v0_0))->v)) != 0))
        goto L_C033EE4;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
L_C033EE4:;
    v0_1 = (int)((int)((((struct oEC_short *)(v0_0))->v)) % (int)v0_2);
    *(unsigned int *)(((int)stk + 0)) = ((0x2E0 + v0_0) + 0x4);
    v0_6 = (v0_1);
    v0_5 = (((-v0_1) + 0x9));
    v0_1 = (v0_2);
L_C033FA0:;
    if ((v0_1 != 0))
        goto L_C033EFE;
    goto L_C03427E;
L_C033EFE:;
    v0_0 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_0 + 0x4);
    v0_6 = (int)(v0_5 - 1) >= (int)v0_3;
    v0_0 = ((*(int *)((((v0_0 + 0x4) - 4) + 0x0))));
    v0_5 = ((v0_5 - 1));
    if (v0_6)
        goto L_C033F86;
    *(unsigned char *)((v0_0 + 0x0)) = v0_3;
    w0_5 = math_rand_float();
    v0_5 = (v0_2);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C033F26;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C033F26:;
    *(unsigned int *)((v0_0 + 0x10)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    w0_5 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C033F4E;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C033F4E:;
    *(unsigned int *)((v0_0 + 0x14)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    w0_5 = math_rand_float();
    F0 = (w0_5);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C033F76;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C033F76:;
    *(unsigned int *)((v0_0 + 0x18)) =
        ((((int)((unsigned int)(int)w0_3 % (unsigned int)v0_4)) << 8) << 1);
    FPUL_ = ((int)w0_3);
L_C033F86:;
    (((struct o20_float *)(v0_0))->v) = ((float)v0_5 * w0_1);
    (((struct o1C_float *)(v0_0))->v) = ((float)v0_5 * w0_0);
    (((struct o24_float *)(v0_0))->v) = ((float)v0_5 * w0_0);
    v0_6 = (0x24);
    v0_1 = ((v0_1 - 1));
    w0_3 = (((float)v0_5 * w0_0));
    FPUL_ = (v0_5);
    goto L_C033FA0;
L_C033E84:;
    v0_7 = (((struct o2E0_int *)(v0_0))->v);
    v0_6 = (0x1C);
    v0_5 = (v0_7);
    w0_3 = ((((((struct o1C_float *)(v0_7))->v)) + w0_3));
    goto L_C033E8E;
L_C033DFC:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    *(unsigned char *)((v0_0 + 0x1)) = v0_3;
    (((struct o58_float *)(v0_0))->v) = w0_1;
    (((struct o54_float *)(v0_0))->v) = w0_1;
    (((struct o50_float *)(v0_0))->v) = w0_1;
    goto L_C033E14;
L_C033DE2:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    *(unsigned char *)((v0_0 + 0x1)) = v0_5;
    (((struct o58_float *)(v0_0))->v) = w0_4;
    (((struct o54_float *)(v0_0))->v) = w0_4;
    (((struct o50_float *)(v0_0))->v) = w0_4;
    v0_6 = (0x50);
    goto L_C03427E;
L_C033D8C:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    *(unsigned int *)((((((struct o2E0_int *)(v0_0))->v)) + 0x34)) = 0x1555;
    *(unsigned int *)((((((struct o2E0_int *)(v0_0))->v)) + 0x38)) = 0x71C;
    *(unsigned int *)((((((struct o2E0_int *)(v0_0))->v)) + 0x3C)) = 0x1C71;
    (((struct oEC_ushort *)(v0_0))->v) = v0_5;
    goto L_C033DAA;
}
