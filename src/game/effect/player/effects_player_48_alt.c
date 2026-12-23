/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0c571c-0c0c6094) */

struct o105_uchar {
    char p[0x105];
    unsigned char v;
};
struct o108_uchar {
    char p[0x108];
    unsigned char v;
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
struct o4_float {
    char p[0x4];
    float v;
};
struct o40_float {
    char p[0x40];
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
struct o8_float {
    char p[0x8];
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
int fx_spawn_kraken_spin_rings(int, int);
int fx_spawn_kraken_spinners(int, int);
int obj_destroy(int, int, int, int);
int pl_get_hit_count_of_opponent(int);
int obj_set_record_char(int, int);
int fx_kraken_hook_has_hit_opponent(int);
int fx_kraken_hook_start_retract(int, int);
int math_atan2_angle16(float, float);
float math_cos_angle16(int);
float math_pow_float(float, float);
float math_sin_angle16(int);
extern float _builtin_sqrtf(float);
int thunk_math_mat_get_translate(int, int);

float fx_update_kraken_hook(int a4, int a5, int a6, int a7, float f4, float f5)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register float F0;
    register float F1;
    register float F2;
    register float F3;
    register float F12;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_10;
    register int v0_11;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    register float w0_0;
    register float w0_1;
    v0_7 = a4;
    v0_8 = a5;
    v0_9 = a6;
    v0_10 = a7;
    w0_0 = f4;
    w0_0 = f5;
    v0_11 = *(signed char *)((v0_7 + 0x8));
    v0_6 = (v0_11);
    v0_0 = (0xC0DF870);
    v0_5 = (0x0);
    v0_3 = ((*(int *)((v0_7 + 0x1C))));
    v0_0 = ((0x308 + v0_7));
    v0_1 = (v0_7);
    v0_2 = (0xC7E40C4);
    v0_4 = (0xFFFFC000);
    if ((v0_11 == 0))
        goto L_C0C598C;
    if ((v0_6 != 1))
        goto L_C0C5954;
L_C0C5A52:;
    if (((*(signed char *)((0x300 +
                            ((short)((short)(*(signed char *)((v0_3 + 0x71F1))) * (short)0x14A0) +
                             (0x1E80 + v0_3))))) != 1))
        goto L_C0C5A82;
    *(unsigned char *)((v0_0 + 0x0)) = v0_5;
    *(unsigned char *)((v0_1 + 0x1)) = v0_5;
    *(unsigned char *)((v0_1 + 0x8)) = 0x2;
    *(unsigned char *)((v0_1 + 0xA)) = v0_5;
    *(unsigned char *)((v0_1 + 0x9)) = v0_5;
    v0_6 = (v0_5);
L_C0C6058:;
    return F0;
L_C0C5A82:;
    v0_7 = *(signed char *)((v0_1 + 0x9));
    v0_6 = (v0_7);
    if ((v0_7 == 0))
        goto L_C0C5AD4;
    if ((v0_6 == 1))
        goto L_C0C5B52;
    if ((v0_6 != 2))
        goto L_C0C5A94;
    v0_7 = *(signed char *)((v0_1 + 0xA));
    v0_6 = (v0_7);
    if ((v0_7 == 0))
        goto L_C0C5BCC;
    if (!((v0_6 != 1)))
        goto L_C0C5D1A;
    goto L_C0C5FAC;
L_C0C5D1A:;
    v0_4 = (((struct oEC_short *)(v0_1))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (v0_4 - 1);
    if (((short)(v0_4 - 1) != 0))
        goto L_C0C5D68;
    v0_4 = *(signed char *)((v0_3 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2);
    v0_7 = ((((((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2) + 0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x580));
    v0_8 = ((v0_1 + 0x20));
L_C0C5D52:;
    thunk_math_mat_get_translate(v0_7, (int)stk + 4);
    *(unsigned char *)((v0_0 + 0x0)) = v0_5;
    *(unsigned char *)((v0_1 + 0x8)) = 0x2;
    *(unsigned char *)((v0_1 + 0xA)) = v0_5;
    v0_6 = (v0_5);
L_C0C5D64:;
    *(unsigned char *)((v0_1 + 0x9)) = v0_6;
L_C0C5FAC:;
    v0_3 = *(signed char *)((v0_3 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + v0_2);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + v0_2) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + v0_2) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x580),
        (int)stk + 4);
    *(float *)(((int)stk + 4)) =
        ((*(float *)(((int)stk + 4))) - ((((struct o20_float *)(v0_1))->v)));
    *(float *)(((int)stk + 8)) =
        ((*(float *)(((int)stk + 8))) - ((((struct o24_float *)(v0_1))->v)));
    *(float *)(((int)stk + 12)) =
        ((*(float *)(((int)stk + 12))) - ((((struct o28_float *)(v0_1))->v)));
    w0_0 = math_pow_float((*(float *)(((int)stk + 4))), 2.0f);
    (((struct o4_float *)(v0_0))->v) =
        _builtin_sqrtf((w0_0 + (math_pow_float((*(float *)(((int)stk + 12))), 2.0f))));
    w0_1 = math_pow_float((*(float *)(((int)stk + 8))), 2.0f);
    w0_0 = math_pow_float(((((struct o4_float *)(v0_0))->v)), 2.0f);
    (((struct o4_float *)(v0_0))->v) = _builtin_sqrtf((w0_1 + w0_0));
    v0_6 = (0x4);
    F0 = (w0_0);
    goto L_C0C6058;
L_C0C5D68:;
    (((struct o20_float *)(v0_1))->v) =
        (((((struct o20_float *)(v0_1))->v)) + ((((struct o38_float *)(v0_1))->v)));
    (((struct o24_float *)(v0_1))->v) =
        (((((struct o24_float *)(v0_1))->v)) + ((((struct o3C_float *)(v0_1))->v)));
    (((struct o28_float *)(v0_1))->v) =
        (((((struct o28_float *)(v0_1))->v)) + ((((struct o40_float *)(v0_1))->v)));
    goto L_C0C5FAC;
L_C0C5BCC:;
    *(unsigned int *)((((((struct o2E0_int *)(v0_1))->v)) + 0x10)) = v0_4;
    *(unsigned int *)((((((struct o2E4_int *)(v0_1))->v)) + 0x10)) = v0_4;
    v0_6 = *(signed char *)((v0_3 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_6 * (unsigned short)0x72D0) + v0_2);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_6 * (unsigned short)0x72D0) + v0_2) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_6 * (unsigned short)0x72D0) + v0_2) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x580),
        (int)stk + 4);
    *(float *)(((int)stk + 4)) =
        ((*(float *)(((int)stk + 4))) - ((((struct o20_float *)(v0_1))->v)));
    *(float *)(((int)stk + 8)) =
        ((*(float *)(((int)stk + 8))) - ((((struct o24_float *)(v0_1))->v)));
    *(float *)(((int)stk + 12)) =
        ((*(float *)(((int)stk + 12))) - ((((struct o28_float *)(v0_1))->v)));
    w0_0 = math_pow_float((*(float *)(((int)stk + 4))), 2.0f);
    (((struct o4_float *)(v0_0))->v) =
        _builtin_sqrtf((w0_0 + (math_pow_float((*(float *)(((int)stk + 12))), 2.0f))));
    w0_0 = math_pow_float((*(float *)(((int)stk + 8))), 2.0f);
    (((struct o4_float *)(v0_0))->v) =
        _builtin_sqrtf((w0_0 + (math_pow_float(((((struct o4_float *)(v0_0))->v)), 2.0f))));
    *(unsigned int *)((v0_1 + 0x30)) =
        ((-(math_atan2_angle16((*(float *)(((int)stk + 12))), (*(float *)(((int)stk + 4)))))) +
         v0_4);
    w0_0 = (((struct o4_float *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (int)(w0_0 / 40.0f);
    v0_6 = (0xEC);
    FPUL_ = ((int)(w0_0 / 40.0f));
    if (((short)(int)(w0_0 / 40.0f) != 0))
        goto L_C0C5CE0;
    v0_4 = *(signed char *)((v0_3 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2);
    v0_7 = ((((((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2) + 0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)v0_4 * (unsigned short)0x72D0) + v0_2) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x580));
    v0_8 = ((v0_1 + 0x20));
    goto L_C0C5D52;
L_C0C5CE0:;
    (((struct o38_float *)(v0_1))->v) =
        ((*(float *)(((int)stk + 4))) / (float)(*(short *)((v0_1 + v0_6))));
    (((struct o3C_float *)(v0_1))->v) =
        ((*(float *)(((int)stk + 8))) / (float)((((struct oEC_short *)(v0_1))->v)));
    v0_4 = (((struct oEC_short *)(v0_1))->v);
    (((struct o40_float *)(v0_1))->v) = ((*(float *)(((int)stk + 12))) / (float)v0_4);
    *(unsigned char *)((v0_1 + 0xA)) = ((*(signed char *)((v0_1 + 0xA))) + 0x1);
    FPUL_ = (v0_4);
    goto L_C0C5D1A;
L_C0C5A94:;
    if ((v0_6 != 3))
        goto L_C0C5A9C;
    if (!(((*(signed char *)((v0_0 + 0x0))) != 9)))
        goto L_C0C5FA6;
    v0_7 = *(signed char *)((v0_1 + 0xA));
    v0_6 = (v0_7);
    if ((v0_7 == 0))
        goto L_C0C5DC0;
    if ((v0_6 != 1))
        goto L_C0C5DAC;
    goto L_C0C5EDC;
L_C0C5FA6:;
    fx_kraken_hook_start_retract(v0_1, v0_0);
    goto L_C0C5FAC;
L_C0C5EDC:;
    v0_5 = (((struct oEE_short *)(v0_1))->v);
    (((struct oEE_ushort *)(v0_1))->v) = (v0_5 - 1);
    if (((short)(v0_5 - 1) != 0))
        goto L_C0C5F5E;
    v0_5 = *(signed char *)((v0_1 + 0x4));
    obj_set_record_char(
        v0_1, (((*(signed char *)(((0xF0 + v0_1) + 0x0))) + ((v0_5 << 1) + v0_5)) + 0x78));
    (((struct oEE_ushort *)(v0_1))->v) = 0xF;
    (((struct oF0_ushort *)(v0_1))->v) = (((((struct oF0_short *)(v0_1))->v)) + 0x1);
    if (((int)((((struct oF0_short *)(v0_1))->v)) < (int)0x3))
        goto L_C0C5F5E;
    *(unsigned char *)((v0_1 + 0xA)) = ((*(signed char *)((v0_1 + 0xA))) + 0x1);
L_C0C5F5E:;
    v0_5 = (((struct oF2_short *)(v0_1))->v);
    v0_7 = (v0_5);
    if (((int)v0_5 <= (int)0x7))
        goto L_C0C5F6E;
    v0_7 = ((0xF - v0_7));
L_C0C5F6E:;
    *(unsigned int *)((((((struct o2E0_int *)(v0_1))->v)) + 0x10)) = ((-(v0_7 * 0x888)) + v0_4);
    *(unsigned int *)((((((struct o2E4_int *)(v0_1))->v)) + 0x10)) = ((v0_7 * 0x888) + v0_4);
    v0_4 = (((struct oF2_short *)(v0_1))->v);
    (((struct oF2_ushort *)(v0_1))->v) = (v0_4 - 1);
    v0_6 = (0xF2);
    if (((int)(short)(v0_4 - 1) >= 0))
        goto L_C0C5F98;
    *(unsigned short *)((v0_1 + v0_6)) = 0xE;
L_C0C5F98:;
    v0_4 = (((struct oEC_short *)(v0_1))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (v0_4 - 1);
    if (((int)(short)(v0_4 - 1) > 0))
        goto L_C0C5FAC;
    goto L_C0C5FA6;
L_C0C5DAC:;
    v0_5 = (signed char)(pl_get_hit_count_of_opponent(v0_1)) == 0;
    if (v0_5)
        goto L_C0C5F5E;
    fx_kraken_hook_start_retract(v0_1, v0_0);
    goto L_C0C5F5E;
L_C0C5DC0:;
    (((struct o108_uchar *)(v0_1))->v) = v0_5;
    (((struct oEC_ushort *)(v0_1))->v) = 0x3C;
    (((struct oEE_ushort *)(v0_1))->v) = 0xF;
    (((struct oF0_ushort *)(v0_1))->v) = 0x1;
    (((struct oF2_ushort *)(v0_1))->v) = v0_5;
    (((struct o58_float *)(v0_1))->v) = 4.0f;
    (((struct o54_float *)(v0_1))->v) = 4.0f;
    (((struct o50_float *)(v0_1))->v) = 4.0f;
    v0_5 = *(int *)(((0x2E0 + v0_1) + 0x8));
    v0_6 = (((struct o2E0_int *)(v0_1))->v);
    v0_7 = *(int *)(((0x2E0 + v0_1) + 0x4));
    (((struct o24_float *)(v0_5))->v) = 0.5f;
    (((struct o20_float *)(v0_5))->v) = 0.5f;
    (((struct o1C_float *)(v0_5))->v) = 0.5f;
    (((struct o24_float *)(v0_7))->v) = 0.5f;
    (((struct o20_float *)(v0_7))->v) = 0.5f;
    (((struct o1C_float *)(v0_7))->v) = 0.5f;
    (((struct o24_float *)(v0_6))->v) = 0.5f;
    (((struct o20_float *)(v0_6))->v) = 0.5f;
    (((struct o1C_float *)(v0_6))->v) = 0.5f;
    v0_7 = (v0_7);
    if (((*(signed char *)(((*(int *)((v0_3 + 0x1C))) + 0x4))) == 10))
        goto L_C0C5ED6;
    v0_5 = *(signed char *)(((*(int *)((v0_3 + 0x1C))) + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_2);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_2) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_2) +
                     0x71F1))) *
                 (short)0xDC0)),
        (int)stk + 4);
    *(float *)(((int)stk + 4)) =
        ((*(float *)(((int)stk + 4))) - (((math_sin_angle16((*(int *)((v0_1 + 0x30))))) * 60.0f)));
    *(float *)(((int)stk + 12)) =
        ((*(float *)(((int)stk + 12))) - (((math_cos_angle16((*(int *)((v0_1 + 0x30))))) * 60.0f)));
    *(float *)(((int)stk + 4)) =
        ((*(float *)(((int)stk + 4))) - ((((struct o20_float *)(v0_1))->v)));
    *(float *)(((int)stk + 8)) =
        ((*(float *)(((int)stk + 8))) - ((((struct o24_float *)(v0_1))->v)));
    *(float *)(((int)stk + 12)) =
        ((*(float *)(((int)stk + 12))) - ((((struct o28_float *)(v0_1))->v)));
    v0_5 = *(int *)((v0_3 + 0x1C));
    (((struct o20_float *)(v0_5))->v) =
        (((((struct o20_float *)(v0_5))->v)) - ((((struct o4_float *)(((int)stk + 0)))->v)));
    v0_5 = *(int *)((v0_3 + 0x1C));
    (((struct o24_float *)(v0_5))->v) =
        (((((struct o24_float *)(v0_5))->v)) - ((((struct o8_float *)(((int)stk + 0)))->v)));
    v0_5 = *(int *)((v0_3 + 0x1C));
    (((struct o28_float *)(v0_5))->v) =
        (((((struct o28_float *)(v0_5))->v)) - ((((struct oC_float *)(((int)stk + 0)))->v)));
L_C0C5ED6:;
    *(unsigned char *)((v0_1 + 0xA)) = ((*(signed char *)((v0_1 + 0xA))) + 0x1);
    goto L_C0C5EDC;
L_C0C5A9C:;
    goto L_C0C5FAC;
L_C0C5B52:;
    if (((*(signed char *)((v0_0 + 0x0))) != 9))
        goto L_C0C5B5C;
    goto L_C0C5FA6;
L_C0C5B5C:;
    v0_4 = *(signed char *)((v0_1 + 0xA));
    v0_6 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0C5B6A;
    if ((v0_6 == 1))
        goto L_C0C5B76;
    goto L_C0C5FAC;
L_C0C5B76:;
    v0_4 = (((struct o2E0_int *)(v0_1))->v);
    *(unsigned int *)((v0_4 + 0x10)) = ((*(int *)((v0_4 + 0x10))) + 0x1000);
    v0_4 = (((struct o2E4_int *)(v0_1))->v);
    *(unsigned int *)((v0_4 + 0x10)) = ((*(int *)((v0_4 + 0x10))) - 4096);
    v0_4 = (((struct oEC_short *)(v0_1))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (v0_4 - 1);
    if (((short)(v0_4 - 1) == 0))
        goto L_C0C5BA0;
    goto L_C0C5FAC;
L_C0C5BA0:;
    *(unsigned char *)((v0_1 + 0xA)) = ((*(signed char *)((v0_1 + 0xA))) + 0x1);
    goto L_C0C5FAC;
L_C0C5B6A:;
    (((struct oEC_ushort *)(v0_1))->v) = 0x4;
    *(unsigned char *)((v0_1 + 0xA)) = ((*(signed char *)((v0_1 + 0xA))) + 0x1);
    goto L_C0C5B76;
L_C0C5AD4:;
    if (((*(signed char *)((v0_1 + 0x108))) == 0))
        goto L_C0C5AF0;
    v0_4 = (signed char)(pl_get_hit_count_of_opponent(v0_1)) == 0;
    if (v0_4)
        goto L_C0C5AEC;
    v0_6 = (0x3);
    goto L_C0C5D64;
L_C0C5AEC:;
    (((struct o108_uchar *)(v0_1))->v) = v0_5;
L_C0C5AF0:;
    if (((*(signed char *)((v0_1 + 0x2D8))) != 0))
        goto L_C0C5B00;
    v0_4 = (fx_kraken_hook_has_hit_opponent(v0_1)) == 0;
    if (!(v0_4))
        goto L_C0C5B00;
    if ((((((struct oEC_short *)(v0_1))->v)) != 0))
        goto L_C0C5B1E;
    goto L_C0C5FA6;
L_C0C5B00:;
    *(unsigned char *)((v0_0 + 0x0)) = 0x2;
    *(unsigned char *)(((0x105 + v0_1) + 0x2)) = 0x1;
    *(unsigned char *)(((0x105 + v0_1) + 0x1)) = 0x1;
    (((struct o105_uchar *)(v0_1))->v) = 0x1;
    v0_6 = (0x1);
    goto L_C0C5D64;
L_C0C5B1E:;
    (((struct o20_float *)(v0_1))->v) =
        (((((struct o20_float *)(v0_1))->v)) + ((((struct o38_float *)(v0_1))->v)));
    (((struct o24_float *)(v0_1))->v) =
        (((((struct o24_float *)(v0_1))->v)) + ((((struct o3C_float *)(v0_1))->v)));
    (((struct o28_float *)(v0_1))->v) =
        (((((struct o28_float *)(v0_1))->v)) + ((((struct o40_float *)(v0_1))->v)));
    (((struct oEC_ushort *)(v0_1))->v) = (((((struct oEC_short *)(v0_1))->v)) - 1);
    goto L_C0C5FAC;
L_C0C5954:;
    if ((v0_6 != 2))
        goto L_C0C595C;
    *(unsigned char *)((v0_0 + 0x0)) = v0_5;
    *(unsigned char *)((v0_1 + 0x8)) = ((*(signed char *)((v0_1 + 0x8))) + 0x1);
    *(unsigned char *)((v0_1 + 0x1)) = v0_5;
    v0_6 = (v0_5);
    goto L_C0C6058;
L_C0C595C:;
    if ((v0_6 != 3))
        goto L_C0C5964;
    v0_6 = ((obj_destroy(v0_1, v0_8, v0_9, v0_10)));
    goto L_C0C6058;
L_C0C5964:;
    goto L_C0C6058;
L_C0C598C:;
    (((struct oEC_ushort *)(v0_1))->v) = 0x21;
    (((struct o3C_float *)(v0_1))->v) = 0.0f;
    (((struct o38_float *)(v0_1))->v) =
        ((math_cos_angle16(((-(*(int *)((v0_1 + 0x30)))) + 0x14000))) * 30.0f);
    (((struct o40_float *)(v0_1))->v) =
        ((math_sin_angle16(((-(*(int *)((v0_1 + 0x30)))) + 0x14000))) * 30.0f);
    (((struct o58_float *)(v0_1))->v) = 2.0f;
    (((struct o54_float *)(v0_1))->v) = 2.0f;
    (((struct o50_float *)(v0_1))->v) = 2.0f;
    *(unsigned int *)((((((struct o2E0_int *)(v0_1))->v)) + 0x10)) = v0_4;
    *(unsigned int *)((((((struct o2E4_int *)(v0_1))->v)) + 0x10)) = v0_4;
    *(unsigned int *)((((((struct o2E0_int *)(v0_1))->v)) + 0x18)) = 0x4000;
    *(unsigned int *)((((((struct o2E4_int *)(v0_1))->v)) + 0x18)) = 0x4000;
    *(unsigned int *)((((((struct o2E8_int *)(v0_1))->v)) + 0x18)) = 0x4000;
    v0_6 = (((struct o2E8_int *)(v0_1))->v);
    (((struct o4_float *)(v0_6))->v) = (((((struct o4_float *)(v0_6))->v)) + -10.0f);
    v0_6 = (((struct o2E8_int *)(v0_1))->v);
    (((struct oC_float *)(v0_6))->v) = (((((struct oC_float *)(v0_6))->v)) + -5.0f);
    v0_6 = (((struct o2E0_int *)(v0_1))->v);
    *(unsigned int *)((v0_6 + 0x10)) = ((*(int *)((v0_6 + 0x10))) + v0_4);
    v0_6 = (((struct o2E4_int *)(v0_1))->v);
    *(unsigned int *)((v0_6 + 0x10)) = ((*(int *)((v0_6 + 0x10))) + 0x4000);
    fx_spawn_kraken_spin_rings(v0_1, 0x1);
    *(unsigned int *)(((int)stk + 0)) = v0_5;
L_C0C5A44:;
    if (((int)(*(int *)(((int)stk + 0))) < (int)0xA))
        goto L_C0C5A36;
    *(unsigned char *)((v0_1 + 0x8)) = ((*(signed char *)((v0_1 + 0x8))) + 0x1);
    goto L_C0C5A52;
L_C0C5A36:;
    fx_spawn_kraken_spinners(v0_1, (*(int *)(((int)stk + 0))));
    *(unsigned int *)(((int)stk + 0)) = ((*(int *)(((int)stk + 0))) + 0x1);
    goto L_C0C5A44;
}
