/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c035c84-0c036248) */

struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
int _quick_odd_mvn(void);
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
struct o90_uint {
    char p[0x90];
    unsigned int v;
};
struct oEC_short {
    char p[0xEC];
    short v;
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
int obj_destroy(int);
int math_vec3_add(int, int, int);
float math_cos_angle16(int);
float math_rand_float(void);
float math_sin_angle16(int);
int _modls(int);
int _modlu(int);
int thunk_math_mat_get_translate(int, int);

int fx_spawn_ryoma_st11_sparks(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;

    t0 = obj_create(0x5, 0x1, 0x4, 0x0);
    t1 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned int *)((t0 + 0x1C)) = a4;
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        t2 = 0x2;
        if ((*(signed char *)((a4 + 0x3))) != 0) {
            t2 = 0x4;
        }
        *(unsigned char *)((t0 + 0x5)) = t2;
        *(unsigned int *)((t0 + 0x10)) = 0xC035D46;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x20)) = *(struct mv3 *)(0xC1496E0);
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x2C)) = *(struct mv3 *)(0xC1496EC);
        }
        (((struct oEC_ushort *)(t0))->v) = 0x50;
        t2 = 0x0;
        for (;;) {
            if ((int)t2 >= (int)(*(signed char *)((t0 + 0x2DC)))) {
                break;
            }
            t3 = t2;
            t3 = (t3 << 2);
            t4 = *(int *)((((0x2E0 + t0) + t3) + 0x0));
            *(unsigned char *)((t4 + 0x0)) = 0x1;
            *(unsigned short *)((t4 + 0x2)) = 0xF;
            t5 = *(signed char *)(((0x3 + a4) + 0x0));
            obj_part_set_model(t4, ((signed char)((((t5 << 1) + t5) << 2) << 1) + 0xC6002D0),
                               (*(int *)((0xC1496D0 + t3))));
            t2 = (t2 + 0x1);
        }
        t1 = 0x2DC;
    }
    return t1;
}

int fx_tick_ryoma_st11_sparks(int a4, int a5, int a6, int a7)
{
    int stk[3];

    register int R1;
    register int R2;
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
    v0_5 = a5;
    v0_6 = a6;
    v0_0 = a7;
    v0_0 = (v0_4);
    if (((*(signed char *)((0x71BA + (*(int *)((v0_4 + 0x1C)))))) == 21))
        goto L_C035D90;
    return obj_destroy(v0_0);
L_C035D90:;
    v0_5 = *(signed char *)((v0_0 + 0x8));
    v0_4 = (v0_5);
    v0_3 = (0x0);
    v0_1 = (0xC7E40C4);
    v0_2 = (0x840);
    if ((v0_5 == 0))
        goto L_C035DA4;
    if ((v0_4 == 1))
        goto L_C035E3A;
    return obj_destroy(v0_0);
L_C035E3A:;
    v0_5 = *(signed char *)((v0_0 + 0x9));
    v0_4 = (v0_5);
    v0_6 = (0xC0DF940);
    v0_6 = (0xC0DFA50);
    w0_0 = (2.0f);
    w0_1 = (255.0f);
    if ((v0_5 == 0))
        goto L_C035E58;
    if ((v0_4 != 1))
        goto L_C035E54;
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
    if ((((int)((int)((((struct oEE_short *)(v0_0))->v)) % (int)0x8)) != 0))
        goto L_C036060;
    (((struct oF0_ushort *)(v0_0))->v) = (((((struct oF0_short *)(v0_0))->v)) + 0x1);
    v0_4 = (0x2DC);
    if (((int)((((struct oF0_short *)(v0_0))->v)) <= (int)(*(signed char *)((v0_0 + 0x2DC)))))
        goto L_C036060;
    (((struct oF0_ushort *)(v0_0))->v) = (*(signed char *)((v0_0 + v0_4)));
L_C036060:;
    v0_2 = (v0_3);
L_C03609A:;
    if (((int)v0_2 < (int)((((struct oF0_short *)(v0_0))->v))))
        goto L_C036064;
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    v0_4 = (0xEC);
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C036160;
    v0_4 = (v0_3);
L_C03610A:;
    if (((int)v0_4 < (int)(*(signed char *)((v0_0 + 0x2DC)))))
        goto L_C0360B4;
    (((struct oEC_ushort *)(v0_0))->v) = 0xA;
    v0_4 = (0xEC);
L_C036160:;
    return v0_4;
L_C0360B4:;
    v0_3 = *(signed char *)((v0_0 + 0x3));
    v0_2 = *(int *)((((v0_4 << 2) + (0x2E0 + v0_0)) + 0x0));
    w0_2 = math_rand_float();
    v0_3 = (((unsigned short)((unsigned short)v0_3 * (unsigned short)0x72D0) + v0_1));
    v0_2 = (v0_2);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_2 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_2 * w0_1)))
        goto L_C0360E0;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C0360E0:;
    v0_5 = (int)((unsigned int)(int)w0_4 % (unsigned int)0x10);
    v0_3 = *(int *)((v0_3 + 0x30));
    (((struct o28_float *)(v0_2))->v) = ((math_sin_angle16((v0_3 + ((v0_5 << 8) << 2)))) * w0_0);
    w0_2 = math_cos_angle16((v0_3 + ((v0_5 << 8) << 2)));
    (((struct o30_float *)(v0_2))->v) = (w0_2 * w0_0);
    v0_4 = ((v0_4 + 0x1));
    w0_4 = ((w0_2 * w0_0));
    goto L_C03610A;
L_C036064:;
    v0_4 = *(int *)((((v0_2 << 2) + (0x2E0 + v0_0)) + 0x0));
    math_vec3_add((v0_4 + 0x4), (v0_4 + 0x4), (v0_4 + 0x28));
    *(unsigned int *)((v0_4 + 0x10)) = ((*(int *)((v0_4 + 0x10))) + (*(int *)((v0_4 + 0x34))));
    *(unsigned int *)((v0_4 + 0x14)) = ((*(int *)((v0_4 + 0x14))) + (*(int *)((v0_4 + 0x38))));
    *(unsigned int *)((v0_4 + 0x18)) = ((*(int *)((v0_4 + 0x18))) + (*(int *)((v0_4 + 0x3C))));
    v0_2 = ((v0_2 + 0x1));
    goto L_C03609A;
L_C035E54:;
    goto L_C036160;
L_C035E58:;
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    v0_4 = (0xEC);
    if ((((((struct oEC_short *)(v0_0))->v)) == 0))
        goto L_C035E6A;
    goto L_C036160;
L_C035E6A:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    *(unsigned int *)(((int)stk + 8)) = v0_3;
    w0_2 = (360.0f);
    w0_3 = (65536.0f);
L_C035FEA:;
    v0_4 = ((((int)(*(int *)(((int)stk + 8))) >= (int)(*(signed char *)((v0_0 + 0x2DC))))));
    if ((v0_4))
        goto L_C036022;
    v0_5 = *(signed char *)((v0_0 + 0x3));
    v0_4 = *(int *)(((((*(int *)(((int)stk + 8))) << 2) + (0x2E0 + v0_0)) + 0x0));
    *(unsigned int *)(((int)stk + 4)) =
        ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_5 * (unsigned short)0x72D0) + v0_1) +
                      0x71F1))) *
                  (short)0xDC0)) +
         v0_2),
        (v0_4 + 0x4));
    (((struct o90_uint *)(v0_4))->v) = v0_3;
    v0_5 = (*(int *)((((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                        (unsigned short)0x72D0) +
                       v0_1) +
                      0x30)));
    *(int *)((int)stk + 0) = v0_5;
    w0_6 = math_rand_float();
    *(unsigned int *)(((int)stk + 0)) = v0_5;
    v0_4 = (v0_4);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_1)))
        goto L_C035F04;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C035F04:;
    v0_5 = (int)((unsigned int)(int)w0_4 % (unsigned int)0x10);
    v0_6 = *(int *)((int)stk + 0);
    *(unsigned int *)(((int)stk + 4)) = (((v0_5 << 8) << 2) + v0_6);
    (((struct o28_float *)(v0_4))->v) = ((math_sin_angle16((((v0_5 << 8) << 2) + v0_6))) * w0_0);
    (((struct o30_float *)(v0_4))->v) = ((math_cos_angle16((*(int *)(((int)stk + 4))))) * w0_0);
    (((struct o2C_float *)(v0_4))->v) = -1.0f;
    w0_6 = math_rand_float();
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_1)))
        goto L_C035F4A;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C035F4A:;
    v0_5 = (int)((unsigned int)(int)w0_4 % (unsigned int)0x10);
    w0_4 = ((float)(v0_5 - 8));
    FPUL_ = ((v0_5 - 8));
    if (((int)(v0_5 - 8) >= 0))
        goto L_C035F66;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C035F66:;
    *(unsigned int *)((v0_4 + 0x34)) = (int)((w0_4 * w0_3) / w0_2);
    w0_6 = math_rand_float();
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_1)))
        goto L_C035F84;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C035F84:;
    v0_5 = (int)((unsigned int)(int)w0_4 % (unsigned int)0x10);
    w0_4 = ((float)(v0_5 - 8));
    FPUL_ = ((v0_5 - 8));
    if (((int)(v0_5 - 8) >= 0))
        goto L_C035FA0;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C035FA0:;
    *(unsigned int *)((v0_4 + 0x38)) = (int)((w0_4 * w0_3) / w0_2);
    w0_6 = math_rand_float();
    w0_4 = (w0_6);
    w0_5 = (2.14748365e+09f);
    w0_4 = ((w0_6 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_6 * w0_1)))
        goto L_C035FBE;
    w0_4 = ((w0_4 - (w0_5 + w0_5)));
L_C035FBE:;
    v0_5 = (int)((unsigned int)(int)w0_4 % (unsigned int)0x10);
    w0_4 = ((float)(v0_5 - 8));
    FPUL_ = ((v0_5 - 8));
    if (((int)(v0_5 - 8) >= 0))
        goto L_C035FDA;
    w0_4 = ((w0_4 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C035FDA:;
    *(unsigned int *)((v0_4 + 0x3C)) = (int)((w0_4 * w0_3) / w0_2);
    *(unsigned int *)(((int)stk + 8)) = ((*(int *)(((int)stk + 8))) + 0x1);
    FPUL_ = ((int)((w0_4 * w0_3) / w0_2));
    goto L_C035FEA;
L_C036022:;
    (((struct oEC_ushort *)(v0_0))->v) = 0x1E;
    (((struct oEE_ushort *)(v0_0))->v) = v0_3;
    (((struct oF0_ushort *)(v0_0))->v) = 0x1;
    v0_4 = (0xF0);
    goto L_C036160;
L_C035DA4:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    v0_4 = (v0_3);
    v0_6 = (0x1600);
L_C035E32:;
    if (((int)v0_4 < (int)(*(signed char *)((v0_0 + 0x2DC)))))
        goto L_C035DE4;
    goto L_C035E3A;
L_C035DE4:;
    v0_7 = (0x72D0);
    v0_5 = ((*(int *)((((v0_4 << 2) + (0x2E0 + v0_0)) + 0x0))));
    if (((*(signed char *)((0x71F1 +
                            ((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                              (unsigned short)0x72D0) +
                             v0_1)))) != 0))
        goto L_C035E1C;
    (((struct o90_uint *)(v0_5))->v) =
        ((0x300 + ((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                    (unsigned short)v0_7) +
                   v0_1)) +
         v0_2);
L_C035E30:;
    v0_4 = ((v0_4 + 0x1));
    goto L_C035E32;
L_C035E1C:;
    (((struct o90_uint *)(v0_5))->v) =
        ((0x300 + ((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                    (unsigned short)v0_7) +
                   v0_1)) +
         v0_6);
    goto L_C035E30;
}
