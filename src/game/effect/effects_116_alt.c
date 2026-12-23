/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c048c18-0c049288) */

/* named globals (symbols.txt) */
extern char g_res_kyoutsuu[];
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
struct o40_float {
    char p[0x40];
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
struct o50_float {
    char p[0x50];
    float v;
};
struct o54_float {
    char p[0x54];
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
int obj_destroy(int);
int obj_part_change_model(int, int, int);
int snd_play_side_se(int, int);
float math_rand_float(void);
int _modlu(int);

int fx_tick_impact_burst(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                   float f9, float f10)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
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
    register int v0_8;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_7 = a4;
    v0_5 = a5;
    v0_0 = a6;
    v0_0 = a7;
    w0_0 = f4;
    w0_0 = f10;
    v0_5 = *(signed char *)((v0_7 + 0x8));
    v0_6 = (v0_5);
    v0_1 = ((0x308 + v0_7));
    v0_2 = (0x2);
    v0_3 = (0x1);
    v0_4 = (0x0);
    v0_0 = (v0_7);
    if ((v0_5 == 0))
        goto L_C048EE8;
    if ((v0_6 != 1))
        goto L_C048EDC;
L_C04904E:;
    v0_6 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)(((int)stk + 4)) = v0_6;
    v0_5 = (0xC06231C);
    v0_5 = (v0_4);
    if (((*(signed char *)((v0_6 + 0x0))) == 0))
        goto L_C0490C8;
    v0_7 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_7 - 1);
    v0_6 = (0xEC);
    v0_5 = ((v0_5 + 0x1));
    if (((short)(v0_7 - 1) != 0))
        goto L_C049098;
    *(unsigned short *)((v0_0 + v0_6)) = 0x4;
    v0_7 = *(short *)((v0_0 + (v0_6 + 0x2)));
    *(unsigned short *)((v0_0 + (v0_6 + 0x2))) = (v0_7 + 0x1);
    if (((int)(short)(v0_7 + 0x1) > (int)0x7))
        goto L_C049094;
    obj_part_change_model((*(int *)(((int)stk + 4))), 0xC4CFA68, ((*(signed char *)((v0_0 + 0xEE))) + 0x48));
L_C049098:;
    if (((*(signed char *)(((*(int *)(((int)stk + 4))) + 0x0))) == 0))
        goto L_C0490C8;
    if (((int)((((struct oEE_short *)(v0_0))->v)) < (int)0x4))
        goto L_C0490C8;
    v0_6 = *(int *)(((int)stk + 4));
    (((struct o44_float *)(v0_6))->v) = (((((struct o44_float *)(v0_6))->v)) - 0.0625f);
    (((struct o48_float *)(v0_6))->v) = (((((struct o48_float *)(v0_6))->v)) - 0.0625f);
    (((struct o4C_float *)(v0_6))->v) = (((((struct o4C_float *)(v0_6))->v)) - 0.0625f);
    w0_0 = (0.0625f);
L_C0490C8:;
    *(unsigned int *)(((int)stk + 12)) = v0_3;
    v0_6 = (0xC049184);
    w0_3 = (16.0f);
    w0_0 = (-2.0f);
    w0_1 = (0.049999997f);
    w0_2 = (2.0f);
L_C04921A:;
    if (((int)(*(int *)(((int)stk + 12))) >= (int)((*(signed char *)((v0_1 + 0x0))) + 0x1)))
        goto L_C049228;
    v0_6 = *(int *)(((((*(int *)(((int)stk + 12))) << 2) + (0x2E0 + v0_0)) + 0x0));
    *(unsigned int *)(((int)stk + 8)) = v0_6;
    *(unsigned int *)(((int)stk + 4)) = (v0_6 + 0x10);
    if (!(((*(signed char *)(((v0_6 + 0x10) + 0x2))) == 0)))
        goto L_C0491F2;
    if (((*(signed char *)(((*(int *)(((int)stk + 4))) + 0x3))) != 0))
        goto L_C0491F2;
    v0_7 = *(int *)(((int)stk + 8));
    (((struct o1C_float *)(v0_7))->v) = (((((struct o1C_float *)(v0_7))->v)) + w0_1);
    (((struct o20_float *)(v0_7))->v) = (((((struct o20_float *)(v0_7))->v)) + w0_1);
    (((struct o24_float *)(v0_7))->v) = (((((struct o24_float *)(v0_7))->v)) + w0_1);
    (((struct o8_float *)(v0_7))->v) = (((((struct o8_float *)(v0_7))->v)) + 0.5f);
    v0_8 = *(int *)(((int)stk + 4));
    v0_6 = *(signed char *)((v0_8 + 0x0));
    *(unsigned char *)((v0_8 + 0x0)) = (v0_6 - 1);
    v0_7 = (v0_7);
    v0_5 = ((v0_5 + 0x1));
    FPUL_ = (0x3F000000);
    if (((signed char)(v0_6 - 1) != 0))
        goto L_C049198;
    *(unsigned char *)(((*(int *)(((int)stk + 4))) + 0x0)) = v0_2;
    v0_6 = *(int *)(((int)stk + 4));
    v0_7 = *(signed char *)((v0_6 + 0x1));
    *(unsigned char *)((v0_6 + 0x1)) = (v0_7 + 0x1);
    if (((int)(signed char)(v0_7 + 0x1) > (int)0xF))
        goto L_C04918C;
    obj_part_change_model((*(int *)(((int)stk + 8))), 0xC4CFA68,
                 ((*(signed char *)(((*(int *)(((int)stk + 4))) + 0x1))) + 0x21));
    goto L_C049198;
L_C0491F2:;
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 4))) + 0x3));
    v0_6 = (v0_7);
    if ((v0_7 != 0))
        goto L_C049214;
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 4))) + 0x2));
    v0_6 = (v0_7);
    if ((v0_7 == 0))
        goto L_C049214;
    v0_6 = *(int *)(((int)stk + 4));
    v0_7 = *(signed char *)((v0_6 + 0x2));
    *(unsigned char *)((v0_6 + 0x2)) = (v0_7 - 1);
    v0_6 = ((signed char)(v0_7 - 1));
    if (((signed char)(v0_7 - 1) != 0))
        goto L_C049214;
    *(unsigned char *)(((*(int *)(((int)stk + 8))) + 0x0)) = v0_3;
L_C049214:;
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x1);
    goto L_C04921A;
L_C049198:;
    if (((int)(*(signed char *)(((*(int *)(((int)stk + 4))) + 0x1))) > (int)0xC))
        goto L_C0491C8;
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 4))) + 0x0));
    (((struct o40_float *)((*(int *)(((int)stk + 8)))))->v) =
        ((((((float)(*(signed char *)(((*(int *)(((int)stk + 4))) + 0x1))) * w0_2)) - (float)v0_7) +
          w0_2) /
         24.0f);
    v0_6 = (0x40);
    FPUL_ = (v0_7);
    goto L_C049214;
L_C0491C8:;
    v0_7 = *(signed char *)(((*(int *)(((int)stk + 4))) + 0x0));
    w0_4 = (float)v0_7;
    w0_4 =
        w0_4 + w0_2 * (((-(float)(*(signed char *)(((*(int *)(((int)stk + 4))) + 0x1)))) + w0_3));
    (((struct o40_float *)((*(int *)(((int)stk + 8)))))->v) = ((w0_4 + w0_0) / 8.0f);
    v0_6 = (0x40);
    w0_4 = (w0_2);
    FPUL_ = (v0_7);
    goto L_C049214;
L_C04918C:;
    *(unsigned char *)(((*(int *)(((int)stk + 8))) + 0x0)) = v0_4;
    *(unsigned char *)(((*(int *)(((int)stk + 4))) + 0x3)) = v0_3;
    goto L_C049198;
L_C049228:;
    if ((v0_5 != 0))
        goto L_C04925C;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_6 = ((v0_1 + 0x1));
L_C04925C:;
    return v0_6;
L_C049094:;
    *(unsigned char *)(((*(int *)(((int)stk + 4))) + 0x0)) = v0_4;
    goto L_C049098;
L_C048EDC:;
    if ((v0_6 != 2))
        goto L_C048EE4;
    *(unsigned char *)0xC7F3197 = ((*(signed char *)0xC7F3197) - 1);
    return obj_destroy(v0_0);
L_C048EE4:;
    goto L_C04925C;
L_C048EE8:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0x4;
    (((struct oEE_ushort *)(v0_0))->v) = v0_4;
    *(unsigned int *)(((int)stk + 8)) = v0_3;
    v0_5 = (0xC0DF940);
    w0_0 = (-10.0f);
    w0_1 = (-20.0f);
    w0_2 = (255.0f);
L_C048FFE:;
    if (((int)(*(int *)(((int)stk + 8))) < (int)((*(signed char *)((v0_1 + 0x0))) + 0x1)))
        goto L_C048F34;
    if (((*(signed char *)((v0_1 + 0x1))) == 0))
        goto L_C04904E;
    if ((((((struct o50_float *)(v0_0))->v)) > 0.299999982f))
        goto L_C04901E;
    v0_5 = (0x20);
L_C049046:;
    snd_play_side_se((*(signed char *)((v0_0 + 0x3))), v0_5);
    goto L_C04904E;
L_C04901E:;
    if ((((((struct o50_float *)(v0_0))->v)) > 0.599999964f))
        goto L_C049044;
    v0_5 = (0x21);
    goto L_C049046;
L_C049044:;
    v0_5 = (0x22);
    goto L_C049046;
L_C048F34:;
    v0_5 = *(int *)(((((*(int *)(((int)stk + 8))) << 2) + (0x2E0 + v0_0)) + 0x0));
    *(unsigned int *)(((int)stk + 4)) = v0_5;
    *(int *)((int)stk + 0) = (0x4 + v0_5);
    w0_5 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = (0x4 + v0_5);
    v0_5 = ((v0_5 + 0x10));
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C048F62;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C048F62:;
    v0_6 = (int)((unsigned int)(int)w0_3 % (unsigned int)0x28);
    w0_3 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C048F7C;
    w0_3 = ((w0_3 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C048F7C:;
    v0_6 = *(int *)((int)stk + 0);
    w0_4 = (*(float *)((v0_6 + 0x0)));
    w0_4 = w0_4 + ((((struct o50_float *)(v0_0))->v)) * ((w0_3 + w0_1));
    *(float *)((v0_6 + 0x0)) = w0_4;
    v0_6 = *(int *)(((int)stk + 4));
    *(int *)((int)stk + 0) = (0x8 + v0_6);
    w0_5 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = (0x8 + v0_6);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C048FA6;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C048FA6:;
    v0_6 = (int)((unsigned int)(int)w0_3 % (unsigned int)0x14);
    w0_3 = ((float)v0_6);
    FPUL_ = (v0_6);
    if (((int)v0_6 >= 0))
        goto L_C048FC0;
    w0_3 = ((w0_3 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C048FC0:;
    v0_6 = *(int *)((int)stk + 0);
    w0_4 = (*(float *)((v0_6 + 0x0)));
    w0_4 = w0_4 + ((((struct o54_float *)(v0_0))->v)) * ((w0_3 + w0_0));
    *(float *)((v0_6 + 0x0)) = w0_4;
    w0_5 = math_rand_float();
    w0_4 = (w0_5);
    w0_4 = (2.14748365e+09f);
    w0_3 = ((w0_5 * w0_2));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_5 * w0_2)))
        goto L_C048FE2;
    w0_3 = ((w0_3 - (w0_4 + w0_4)));
L_C048FE2:;
    *(unsigned char *)((v0_5 + 0x2)) = ((int)((unsigned int)(int)w0_3 % (unsigned int)0x4));
    *(unsigned char *)((v0_5 + 0x1)) = v0_4;
    *(unsigned char *)((v0_5 + 0x0)) = v0_2;
    *(unsigned char *)((v0_5 + 0x3)) = v0_4;
    *(unsigned int *)(((int)stk + 8)) = ((*(int *)(((int)stk + 8))) + 0x1);
    FPUL_ = ((int)w0_3);
    goto L_C048FFE;
}
