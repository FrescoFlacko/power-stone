/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c0411b8-0c041574) */

struct o20_float {
    char p[0x20];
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
struct oEC_short {
    char p[0xEC];
    short v;
};
int game_should_end_effects(void);
int obj_destroy(int);
int obj_part_change_model(int, int, int);
float math_rand_float(void);
int _modlu(int);

int fx_tick_boss_blast(int a4)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register int R6;
    register int R7;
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
    register int v0_8;
    register int v0_9;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_7 = a4;
    v0_3 = (game_should_end_effects()) == 0;
    v0_1 = (0x0);
    v0_0 = (v0_7);
    v0_2 = (0x64);
    v0_4 = (0xC0DF940);
    w0_0 = (1.0f);
    w0_1 = (255.0f);
    w0_2 = (0.125f);
    if (v0_3)
        goto L_C0411EE;
    *(unsigned char *)((v0_0 + 0x8)) = 0x1;
L_C0411EE:;
    v0_6 = (0xEC);
    v0_3 = ((0x308 + v0_0));
    if ((((((struct oEC_short *)(v0_0))->v)) == 0))
        goto L_C041200;
    *(unsigned short *)((v0_0 + v0_6)) = ((*(short *)((v0_0 + v0_6))) - 1);
L_C041200:;
    v0_4 = *(signed char *)((v0_0 + 0x8));
    v0_6 = (v0_4);
    if ((v0_4 == 0))
        goto L_C041212;
    if ((v0_6 != 1))
        goto L_C04120E;
    return obj_destroy(v0_0);
L_C04120E:;
L_C041554:;
    return v0_6;
L_C041212:;
    *(unsigned int *)(((int)stk + 0)) = 0x6;
    v0_4 = (v0_1);
L_C041218:;
    v0_5 = (int)((unsigned int)((int)((unsigned int)v0_4 + (unsigned int)0x0)) +
                 ((((int)0x0 > (int)v0_4)) ? 1u : 0u));
    v0_8 = *(signed char *)(((v0_5 >> 1) + v0_3));
    v0_6 = (v0_8);
    v0_5 = ((v0_5 >> 1));
    v0_7 = ((*(int *)((((v0_4 << 2) + (0x2E0 + v0_0)) + 0x0))));
    v0_9 = ((*(int *)((((v0_4 << 2) + (0x2E0 + v0_0)) + 0x4))));
    if ((v0_8 == 0))
        goto L_C041252;
    if ((v0_6 == 1))
        goto L_C041268;
    if ((v0_6 == 2))
        goto L_C041290;
    if ((v0_6 == 3))
        goto L_C0412A4;
    if ((v0_6 == 4))
        goto L_C0412F8;
    if ((v0_6 == 5))
        goto L_C04131E;
    *(unsigned int *)(((int)stk + 0)) = ((*(int *)(((int)stk + 0))) - 1);
L_C041360:;
    v0_5 = (int)(v0_4 + 0x2) >= (int)0x8;
    v0_4 = ((v0_4 + 0x2));
    if (v0_5)
        goto L_C04136C;
    goto L_C041218;
L_C04136C:;
    *(unsigned int *)(((int)stk + 4)) = 0x8;
    *(unsigned int *)(((int)stk + 12)) = ((0x2E0 + v0_0) + 0x20);
    *(unsigned int *)(((int)stk + 8)) = v0_1;
L_C04137A:;
    v0_5 = *(int *)(((int)stk + 12));
    v0_4 = *(int *)(((int)stk + 8));
    *(unsigned int *)(((int)stk + 12)) = (v0_5 + 0x4);
    v0_7 = *(signed char *)((v0_4 + (v0_3 + 0x8)));
    v0_6 = (v0_7);
    v0_4 = (v0_4);
    v0_5 = ((*(int *)((((v0_5 + 0x4) - 4) + 0x0))));
    if ((v0_7 == 0))
        goto L_C0413BC;
    if ((v0_6 == 1))
        goto L_C0413D2;
    if ((v0_6 == 2))
        goto L_C0413E2;
    if ((v0_6 == 3))
        goto L_C0413FC;
    if ((v0_6 == 4))
        goto L_C041494;
    if ((v0_6 != 5))
        goto L_C0413AA;
    (((struct o8_float *)(v0_5))->v) =
        (((((struct o8_float *)(v0_5))->v)) + ((((struct o2C_float *)(v0_5))->v)));
    (((struct o2C_float *)(v0_5))->v) =
        (((((struct o2C_float *)(v0_5))->v)) + ((((struct o28_float *)(v0_5))->v)));
    v0_7 = *(signed char *)((((v0_3 + 0xA) + v0_4) + 0x0));
    *(unsigned char *)((((v0_3 + 0xA) + v0_4) + 0x0)) = (v0_7 - 1);
    v0_6 = (0x2C);
    if (((signed char)(v0_7 - 1) != 0))
        goto L_C041512;
    *(unsigned char *)(((v0_4 + (v0_3 + 0x8)) + 0x0)) =
        ((*(signed char *)(((v0_4 + (v0_3 + 0x8)) + 0x0))) + 0x1);
    *(unsigned char *)((v0_5 + 0x0)) = v0_1;
L_C041512:;
    v0_4 = *(int *)(((int)stk + 4));
    *(unsigned int *)(((int)stk + 4)) = (v0_4 + 0x1);
    *(unsigned int *)(((int)stk + 8)) = ((*(int *)(((int)stk + 8))) + 0x1);
    v0_7 = (0xA);
    if (((int)(v0_4 + 0x1) >= (int)0xA))
        goto L_C041528;
    goto L_C04137A;
L_C041528:;
    if (((*(int *)(((int)stk + 0))) != 0))
        goto L_C041554;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_6 = ((v0_1 + 0x1));
    goto L_C041554;
L_C0413AA:;
    *(unsigned int *)(((int)stk + 0)) = ((*(int *)(((int)stk + 0))) - 1);
    goto L_C041512;
L_C041494:;
    v0_5 = *(signed char *)((((v0_3 + 0xA) + v0_4) + 0x0));
    *(unsigned char *)((((v0_3 + 0xA) + v0_4) + 0x0)) = (v0_5 - 1);
    if (((signed char)(v0_5 - 1) != 0))
        goto L_C041512;
    *(unsigned char *)((((v0_3 + 0x8) + v0_4) + 0x0)) =
        ((*(signed char *)((((v0_3 + 0x8) + v0_4) + 0x0))) + 0x1);
    *(unsigned char *)(((v0_4 + (v0_3 + 0xA)) + 0x0)) = v0_2;
    goto L_C041512;
L_C0413FC:;
    (((struct o44_float *)(v0_5))->v) = (((((struct o44_float *)(v0_5))->v)) - w0_2);
    (((struct o48_float *)(v0_5))->v) = (((((struct o48_float *)(v0_5))->v)) - w0_2);
    w0_3 = (((struct o4C_float *)(v0_5))->v);
    (((struct o4C_float *)(v0_5))->v) = (w0_3 - w0_2);
    v0_6 = (0x4C);
    if (((w0_3 - w0_2) > 0.0f))
        goto L_C041512;
    w0_5 = math_rand_float();
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_1)))
        goto L_C041430;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C041430:;
    v0_6 = *(signed char *)((v0_0 + 0x3));
    obj_part_change_model(v0_5, ((signed char)((((v0_6 << 1) + v0_6) << 2) << 1) + 0xC6002D0),
                 (((int)((unsigned int)(int)w0_3 % (unsigned int)0x2)) + 0x1F));
    *(unsigned short *)((v0_5 + 0x2)) = 0x1F;
    *(unsigned char *)((((v0_3 + 0x8) + v0_4) + 0x0)) =
        ((*(signed char *)((((v0_3 + 0x8) + v0_4) + 0x0))) + 0x1);
    w0_5 = math_rand_float();
    v0_4 = ((v0_4 + (v0_3 + 0xA)));
    w0_3 = (w0_5);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_1)))
        goto L_C041484;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C041484:;
    v0_5 = (int)((unsigned int)(int)w0_3 % (unsigned int)0x8);
    *(unsigned char *)((v0_4 + 0x0)) = (v0_5 + 0x1);
    v0_6 = ((v0_5 + 0x1));
    FPUL_ = ((int)w0_3);
    goto L_C041512;
L_C0413E2:;
    v0_6 = (0xEC);
    if ((((((struct oEC_short *)(v0_0))->v)) == 0))
        goto L_C0413EE;
    goto L_C041512;
L_C0413EE:;
    *(unsigned char *)(((v0_4 + (v0_3 + 0x8)) + 0x0)) =
        ((*(signed char *)(((v0_4 + (v0_3 + 0x8)) + 0x0))) + 0x1);
    goto L_C041512;
L_C0413D2:;
    w0_3 = (((struct o20_float *)(v0_5))->v);
    (((struct o20_float *)(v0_5))->v) = (w0_3 + w0_2);
    v0_6 = (0x20);
    if ((!(w0_0 > (w0_3 + w0_2))))
        goto L_C0413EE;
    goto L_C041512;
L_C0413BC:;
    v0_5 = *(signed char *)((((v0_3 + 0xA) + v0_4) + 0x0));
    *(unsigned char *)((((v0_3 + 0xA) + v0_4) + 0x0)) = (v0_5 - 1);
    if (((signed char)(v0_5 - 1) == 0))
        goto L_C0413EE;
    goto L_C041512;
L_C04131E:;
    (((struct o8_float *)(v0_7))->v) =
        (((((struct o8_float *)(v0_7))->v)) + ((((struct o2C_float *)(v0_7))->v)));
    (((struct o2C_float *)(v0_7))->v) =
        (((((struct o2C_float *)(v0_7))->v)) + ((((struct o28_float *)(v0_7))->v)));
    v0_6 = *(signed char *)((((v0_3 + 0x4) + v0_5) + 0x0));
    *(unsigned char *)((((v0_3 + 0x4) + v0_5) + 0x0)) = (v0_6 - 1);
    if (((signed char)(v0_6 - 1) != 0))
        goto L_C041360;
    *(unsigned char *)(((v0_5 + v0_3) + 0x0)) = ((*(signed char *)(((v0_5 + v0_3) + 0x0))) + 0x1);
    *(unsigned char *)((v0_7 + 0x0)) = v0_1;
    goto L_C041360;
L_C0412F8:;
    v0_6 = *(signed char *)((((v0_3 + 0x4) + v0_5) + 0x0));
    *(unsigned char *)((((v0_3 + 0x4) + v0_5) + 0x0)) = (v0_6 - 1);
    if (((signed char)(v0_6 - 1) != 0))
        goto L_C041360;
    *(unsigned char *)(((v0_3 + v0_5) + 0x0)) = ((*(signed char *)(((v0_3 + v0_5) + 0x0))) + 0x1);
    *(unsigned char *)(((v0_5 + (v0_3 + 0x4)) + 0x0)) = v0_2;
    goto L_C041360;
L_C0412A4:;
    (((struct o44_float *)(v0_9))->v) = (((((struct o44_float *)(v0_9))->v)) - w0_2);
    (((struct o48_float *)(v0_9))->v) = (((((struct o48_float *)(v0_9))->v)) - w0_2);
    w0_3 = (((struct o4C_float *)(v0_9))->v);
    (((struct o4C_float *)(v0_9))->v) = (w0_3 - w0_2);
    if (((w0_3 - w0_2) > 0.0f))
        goto L_C041360;
    *(unsigned char *)((v0_9 + 0x0)) = v0_1;
    *(unsigned char *)(((v0_3 + v0_5) + 0x0)) = ((*(signed char *)(((v0_3 + v0_5) + 0x0))) + 0x1);
    w0_5 = math_rand_float();
    v0_5 = ((v0_5 + (v0_3 + 0x4)));
    w0_3 = (w0_5);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_1)))
        goto L_C0412E8;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C0412E8:;
    *(unsigned char *)((v0_5 + 0x0)) = (((int)((unsigned int)(int)w0_3 % (unsigned int)0x8)) + 0x1);
    FPUL_ = ((int)w0_3);
    goto L_C041360;
L_C041290:;
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C041360;
L_C041298:;
    *(unsigned char *)(((v0_5 + v0_3) + 0x0)) = ((*(signed char *)(((v0_5 + v0_3) + 0x0))) + 0x1);
    goto L_C041360;
L_C041268:;
    w0_3 = (((struct o20_float *)(v0_7))->v);
    (((struct o20_float *)(v0_7))->v) = (w0_3 + w0_2);
    if ((w0_0 > (w0_3 + w0_2)))
        goto L_C041360;
    goto L_C041298;
L_C041252:;
    v0_6 = *(signed char *)((((v0_3 + 0x4) + v0_5) + 0x0));
    *(unsigned char *)((((v0_3 + 0x4) + v0_5) + 0x0)) = (v0_6 - 1);
    if (((signed char)(v0_6 - 1) == 0))
        goto L_C041298;
    goto L_C041360;
}
