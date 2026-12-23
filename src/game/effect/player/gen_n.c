/* Straight-line functions with calls and guards (batch gen_n): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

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
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o2E8_int {
    char p[0x2E8];
    int v;
};
struct o44_float {
    char p[0x44];
    float v;
};
struct o48_float {
    char p[0x48];
    float v;
};
struct o4C_float {
    char p[0x4C];
    float v;
};
struct o8_float {
    char p[0x8];
    float v;
};
int mdl_slot_set_model(int, int, int);
int _modlu(void);
int _quick_odd_mvn(int, int, int, float, float, float);
float math_rand_float(void);
float item_bomb_update_fuse(int, int, int, float);

float item_bomb_update_fuse(int a4, int a5, int a6, float f4)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register float F0;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    v0_2 = a4;
    v0_3 = a5;
    v0_0 = a6;
    w0_1 = f4;
    *(unsigned char *)(((int)stk + 0)) = v0_0;
    v0_1 = ((signed char)v0_3);
    v0_0 = (v0_3);
    v0_2 = (v0_2);
    w0_0 = (1.0f);
    w0_1 = ((w0_1 + -1.0f));
    w0_2 = (30.0f);
    if (((signed char)v0_3 == 0))
        goto L_C0C647E;
    if ((v0_1 == 1))
        goto L_C0C6456;
    if ((v0_1 == 2))
        goto L_C0C646C;
L_C0C6488:;
    if (((*(signed char *)(((int)stk + 0))) != 0))
        goto L_C0C6492;
    v0_0 = *(int *)(((0x2E0 + v0_2) + 0x8));
    *(volatile int *)(((0x28 + (*(int *)(((0x2E0 + v0_2) + 0x4)))) + 0x0));
    *(unsigned char *)((v0_0 + 0x0)) = 0x0;
L_C0C6614:;
    return F0;
L_C0C6492:;
    v0_1 = (((struct o2E4_int *)(v0_2))->v);
    w0_1 = (((struct o28_float *)(v0_1))->v);
    v0_3 = (v0_1);
    FPUL_ = ((int)w0_1);
    if (((int)w0_1 != 0))
        goto L_C0C64C0;
    mdl_slot_set_model(
        (0x9C + v0_3), 0xC664988,
        (*(signed char *)(((((signed char)v0_0 << 1) + (*(signed char *)(((int)stk + 0)))) +
                           0xC33C7A8))));
    (((struct o28_float *)(v0_3))->v) = (((((struct o28_float *)(v0_3))->v)) + w0_0);
L_C0C64C0:;
    v0_3 = (((struct o2E8_int *)(v0_2))->v);
    w0_1 = (((struct o28_float *)(v0_3))->v);
    v0_1 = ((int)w0_1);
    v0_3 = (v0_3);
    FPUL_ = ((int)w0_1);
    if (((int)w0_1 == 0))
        goto L_C0C6500;
    if ((v0_1 == 1))
        goto L_C0C6532;
    w0_0 = math_rand_float();
    v0_1 = (0xC0C6648);
    F0 = (w0_0);
    w0_1 = (2.14748365e+09f);
    w0_2 = ((w0_0 * 255.0f));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_0 * 255.0f)))
        goto L_C0C65DC;
    w0_0 = (w0_2 - (w0_1 + w0_1));
    w0_1 = ((w0_1 + w0_1));
    w0_2 = w0_0;
L_C0C65DC:;
    *(unsigned int *)((v0_3 + 0x14)) =
        ((*(int *)((v0_3 + 0x14))) +
         (((((int)((unsigned int)(int)w0_2 % (unsigned int)0x20)) << 8) << 2) << 1));
    *(unsigned int *)((v0_3 + 0x14)) = ((*(int *)((v0_3 + 0x14))) & 0xFFFF);
    (((struct o28_float *)(v0_3))->v) = 0.0f;
    v0_1 = (0x28);
    FPUL_ = ((int)w0_2);
    goto L_C0C6614;
L_C0C6532:;
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((v0_3 + 0x4)) = *(struct mv3 *)((((((struct o2E4_int *)(v0_2))->v)) + 0x4));
    }
    if (((signed char)v0_0 != 1))
        goto L_C0C6552;
    v0_1 = (0x8);
    w0_1 = (35.1999969f);
    FPUL_ = (0x420CCCCC);
L_C0C655A:;
    *(float *)((v0_3 + v0_1)) = ((*(float *)((v0_3 + v0_1))) + w0_1);
    if (((signed char)v0_0 != 0))
        goto L_C0C656C;
    w0_1 = (0.5f);
L_C0C6570:;
    (((struct o1C_float *)(v0_3))->v) = (((((struct o1C_float *)(v0_3))->v)) + w0_1);
    (((struct o20_float *)(v0_3))->v) = (((((struct o20_float *)(v0_3))->v)) + w0_1);
    (((struct o24_float *)(v0_3))->v) = (((((struct o24_float *)(v0_3))->v)) + w0_1);
    (((struct o44_float *)(v0_3))->v) = (((((struct o44_float *)(v0_3))->v)) + -0.199999988f);
    (((struct o48_float *)(v0_3))->v) = (((((struct o48_float *)(v0_3))->v)) + -0.199999988f);
    (((struct o4C_float *)(v0_3))->v) = (((((struct o4C_float *)(v0_3))->v)) + -0.199999988f);
    w0_1 = (((struct o2C_float *)(v0_3))->v);
    (((struct o2C_float *)(v0_3))->v) = (w0_1 - w0_0);
    v0_1 = (0x2C);
    if (((w0_1 - w0_0) > 0.0f))
        goto L_C0C6614;
    *(unsigned char *)((v0_3 + 0x0)) = 0x0;
    (((struct o28_float *)(v0_3))->v) = (((((struct o28_float *)(v0_3))->v)) + w0_0);
    v0_1 = (0x28);
    goto L_C0C6614;
L_C0C656C:;
    w0_1 = (0.299999982f);
    goto L_C0C6570;
L_C0C6552:;
    v0_1 = (0x8);
    w0_1 = (93.0f);
    FPUL_ = (0x42BA0000);
    goto L_C0C655A;
L_C0C6500:;
    *(unsigned char *)((v0_3 + 0x0)) = 0x1;
    (((struct o24_float *)(v0_3))->v) = 0.0f;
    (((struct o20_float *)(v0_3))->v) = 0.0f;
    (((struct o1C_float *)(v0_3))->v) = 0.0f;
    (((struct o4C_float *)(v0_3))->v) = w0_0;
    (((struct o48_float *)(v0_3))->v) = w0_0;
    (((struct o44_float *)(v0_3))->v) = w0_0;
    (((struct o2C_float *)(v0_3))->v) = 5.0f;
    (((struct o28_float *)(v0_3))->v) = (((((struct o28_float *)(v0_3))->v)) + w0_0);
    goto L_C0C6532;
L_C0C646C:;
    w0_3 = -25.0f;
    w0_3 = w0_3 + w0_2 * w0_1;
    (((struct o8_float *)(((((struct o2E4_int *)(v0_2))->v))))->v) = w0_3;
    v0_1 = (0x8);
    F0 = (w0_2);
    goto L_C0C6488;
L_C0C6456:;
    w0_2 = 12.0f;
    w0_2 = w0_2 + 12.0f * w0_1;
    (((struct o8_float *)(((((struct o2E4_int *)(v0_2))->v))))->v) = w0_2;
    v0_1 = (0x8);
    F0 = (12.0f);
    goto L_C0C6488;
L_C0C647E:;
    (((struct o8_float *)(((((struct o2E4_int *)(v0_2))->v))))->v) = (w0_1 * w0_2);
    v0_1 = (0x8);
    goto L_C0C6488;
}
