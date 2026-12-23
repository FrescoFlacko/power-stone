/* same module: burst sprite placement and state machine (0c0c7c2c-0c0c82b8) */

struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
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
int obj_part_change_model(int, int, int);
float math_rand_float(void);
int _modlu(int);
int _quick_evn_mvn(int);
int _quick_odd_mvn(void);
struct o44_float {
    char p[0x44];
    float v;
};
struct o4C_float {
    char p[0x4C];
    float v;
};


float fx_burst_place_sprites(int a4, int a5, int a6, int a7)
{

    register int R1;
    register int R2;
    register int R3;
    register float F0;
    register float F1;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    v0_2 = a4;
    v0_0 = a5;
    v0_0 = a6;
    v0_0 = a7;
    v0_1 = (((struct oEE_short *)(v0_2))->v);
    (((struct oEE_ushort *)(v0_2))->v) = (v0_1 - 1);
    v0_3 = (0xEE);
    v0_0 = (0xC0DF940);
    v0_0 = (v0_2);
    w0_0 = (1.0f);
    w0_1 = (255.0f);
    if (((short)(v0_1 - 1) == 0))
        goto L_C0C7C5C;
L_C0C7DB8:;
    v0_2 = *(signed char *)((v0_0 + 0x9));
    v0_3 = (v0_2);
    v0_1 = (0xC06231C);
    v0_1 = (0xC6002D0);
    if ((v0_2 == 0))
        goto L_C0C7DE4;
    if ((v0_3 == 1))
        goto L_C0C7E48;
    if ((v0_3 == 2))
        goto L_C0C7DE4;
    if ((v0_3 == 3))
        goto L_C0C7E48;
L_C0C7F14:;
    return F0;
L_C0C7E48:;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    w0_4 = math_rand_float();
    v0_2 = ((v0_2 + 0x44));
    F0 = (w0_4);
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C0C7E64;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C0C7E64:;
    v0_3 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x4);
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)(v0_2) =
            *(struct mv3 *)(((signed char)(((v0_3 << 1) + v0_3) << 2) + 0xC153294));
    }
    {
        struct mv4 {
            int w[4];
        };
        *(struct mv4 *)(((*(int *)(((0x2E0 + v0_0) + 0x4))) + 0x40)) =
            *(struct mv4 *)((((((struct o2E0_int *)(v0_0))->v)) + 0x40));
    }
    v0_4 = (((struct oF0_short *)(v0_0))->v);
    (((struct oF0_ushort *)(v0_0))->v) = (v0_4 - 1);
    v0_3 = (0xF0);
    v0_2 = ((0x2E0 + v0_0));
    FPUL_ = ((int)w0_2);
    if (((short)(v0_4 - 1) != 0))
        goto L_C0C7F14;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    v0_2 = *(signed char *)((v0_0 + 0x3));
    obj_part_change_model(((((struct o2E0_int *)(v0_0))->v)),
                 ((signed char)((((v0_2 << 1) + v0_2) << 2) << 1) + v0_1), 0x21);
    v0_2 = *(signed char *)((v0_0 + 0x3));
    obj_part_change_model(((((struct o2E4_int *)(v0_0))->v)),
                 ((signed char)((((v0_2 << 1) + v0_2) << 2) << 1) + v0_1), 0x21);
    *(unsigned short *)((((((struct o2E0_int *)(v0_0))->v)) + 0x2)) = 0x21F;
    *(unsigned short *)(((*(int *)(((0x2E0 + v0_0) + 0x4))) + 0x2)) =
        (*(short *)((((((struct o2E0_int *)(v0_0))->v)) + 0x2)));
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o4C_float *)(v0_1))->v) = w0_0;
    (((struct o44_float *)(v0_1))->v) = w0_0;
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)(((*(int *)(((0x2E0 + v0_0) + 0x4))) + 0x44)) =
            *(struct mv3 *)((((((struct o2E0_int *)(v0_0))->v)) + 0x44));
    }
    (((struct oF0_ushort *)(v0_0))->v) = 0x6;
    v0_3 = (0x6);
    goto L_C0C7F14;
L_C0C7DE4:;
    v0_2 = (((struct oF0_short *)(v0_0))->v);
    (((struct oF0_ushort *)(v0_0))->v) = (v0_2 - 1);
    v0_3 = (0xF0);
    if (((short)(v0_2 - 1) == 0))
        goto L_C0C7DF6;
    goto L_C0C7F14;
L_C0C7DF6:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    v0_2 = *(signed char *)((v0_0 + 0x3));
    obj_part_change_model(((((struct o2E0_int *)(v0_0))->v)),
                 ((signed char)((((v0_2 << 1) + v0_2) << 2) << 1) + v0_1), 0x12);
    v0_2 = *(signed char *)((v0_0 + 0x3));
    obj_part_change_model(((((struct o2E4_int *)(v0_0))->v)),
                 ((signed char)((((v0_2 << 1) + v0_2) << 2) << 1) + v0_1), 0x12);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned short *)((v0_2 + 0x2)) = ((*(short *)((v0_2 + 0x2))) | 0x200);
    v0_2 = (((struct o2E4_int *)(v0_0))->v);
    *(unsigned short *)((v0_2 + 0x2)) = ((*(short *)((v0_2 + 0x2))) | 0x200);
    (((struct oF0_ushort *)(v0_0))->v) = 0x6;
    v0_2 = (0x200);
    goto L_C0C7E48;
L_C0C7C5C:;
    *(unsigned short *)((v0_0 + v0_3)) = 0x2;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    w0_4 = math_rand_float();
    v0_2 = ((v0_1 + 0x18));
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C0C7C7A;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C0C7C7A:;
    v0_1 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x20);
    w0_2 = ((float)(((v0_1 << 2) + v0_1) << 1));
    FPUL_ = ((((v0_1 << 2) + v0_1) << 1));
    if (((int)(((v0_1 << 2) + v0_1) << 1) >= 0))
        goto L_C0C7C9C;
    w0_2 = ((w0_2 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0C7C9C:;
    *(unsigned int *)((v0_2 + 0x0)) = (int)((w0_2 * 65536.0f) / 360.0f);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    w0_4 = math_rand_float();
    v0_2 = ((v0_1 + 0x18));
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C0C7CC8;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C0C7CC8:;
    v0_1 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x20);
    w0_2 = ((float)(((v0_1 << 2) + v0_1) << 1));
    FPUL_ = ((((v0_1 << 2) + v0_1) << 1));
    if (((int)(((v0_1 << 2) + v0_1) << 1) >= 0))
        goto L_C0C7CEA;
    w0_2 = ((w0_2 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0C7CEA:;
    *(unsigned int *)((v0_2 + 0x0)) = (int)((w0_2 * 65536.0f) / 360.0f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    w0_4 = math_rand_float();
    v0_2 = ((v0_1 + 0x24));
    v0_1 = ((v0_1 + 0x1C));
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C0C7D1E;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C0C7D1E:;
    v0_3 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x1E);
    w0_2 = ((float)v0_3);
    FPUL_ = (v0_3);
    if (((int)v0_3 >= 0))
        goto L_C0C7D38;
    w0_2 = ((w0_2 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0C7D38:;
    *(float *)((v0_2 + 0x0)) = ((w0_2 / 100.0f) + w0_0);
    *(float *)((v0_1 + 0x0)) = ((w0_2 / 100.0f) + w0_0);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    w0_4 = math_rand_float();
    v0_2 = ((v0_1 + 0x24));
    v0_1 = ((v0_1 + 0x1C));
    F0 = (w0_4);
    w0_3 = (2.14748365e+09f);
    w0_2 = ((w0_4 * w0_1));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_1)))
        goto L_C0C7D66;
    w0_2 = ((w0_2 - (w0_3 + w0_3)));
L_C0C7D66:;
    v0_3 = (int)((unsigned int)(int)w0_2 % (unsigned int)0x1E);
    w0_2 = ((float)v0_3);
    v0_4 = ((((int)v0_3 >= 0)));
    FPUL_ = (v0_3);
    if ((v0_4))
        goto L_C0C7DAC;
    w0_2 = ((w0_2 + 4.2949673e+09f));
    FPUL_ = (0x4F800000);
L_C0C7DAC:;
    *(float *)((v0_2 + 0x0)) = ((w0_2 / 100.0f) + w0_0);
    *(float *)((v0_1 + 0x0)) = ((w0_2 / 100.0f) + w0_0);
    goto L_C0C7DB8;
}
