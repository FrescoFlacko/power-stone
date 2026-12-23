/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c034530-0c034884) */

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
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o2E8_int {
    char p[0x2E8];
    int v;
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
struct o5C_float {
    char p[0x5C];
    float v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_destroy(int, int, int, int);
int thunk_math_mat_get_translate(int, int);

int fx_spawn_ryoma_atk68_flash(int a4)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x3, 0x0);
    t1 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC034654;
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        (((struct o5C_float *)(t0))->v) = 1.0f;
        (((struct oF2_ushort *)(t0))->v) = 0x0;
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x41F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0x9);
        (((struct o40_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        (((struct o20_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 0.0f;
        *(unsigned char *)((((((struct o2E4_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E4_int *)(t0))->v)) + 0x2)) = 0x41F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E4_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0xA);
        t2 = (((struct o2E4_int *)(t0))->v);
        (((struct o24_float *)(t2))->v) = 0.0f;
        (((struct o1C_float *)(t2))->v) = 0.0f;
        (((struct o20_float *)(((((struct o2E4_int *)(t0))->v))))->v) = 0.0f;
        (((struct o40_float *)(((((struct o2E4_int *)(t0))->v))))->v) = 1.0f;
        *(unsigned char *)((((((struct o2E8_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E8_int *)(t0))->v)) + 0x2)) = 0x41F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E8_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0x18);
        (((struct o40_float *)(((((struct o2E8_int *)(t0))->v))))->v) = 1.0f;
        (((struct o20_float *)(((((struct o2E8_int *)(t0))->v))))->v) = 0.0f;
        t1 = 0x20;
    }
    return t1;
}

int fx_tick_ryoma_atk68_flash(int a4, int a5, int a6)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R7;
    register int R12;
    register int R13;
    register float F3;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    v0_0 = a4;
    v0_2 = *(signed char *)((v0_0 + 0x8));
    v0_1 = (v0_2);
    v0_0 = (v0_0);
    if ((v0_2 == 0))
        goto L_C034690;
    if ((v0_1 == 1))
        goto L_C0346DA;
    if ((v0_1 != 2))
        goto L_C034670;
    return obj_destroy(v0_0, R5, a6, R7);
L_C034670:;
L_C03486C:;
    return v0_1;
L_C0346DA:;
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x14)) = ((*(int *)((v0_1 + 0x14))) + 0x1555);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) + 0.099999994f);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + 0.099999994f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x14)) = ((*(int *)((v0_1 + 0x14))) - 0xE38);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) + 0.049999997f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + 0.049999997f);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x14)) = ((*(int *)((v0_1 + 0x14))) + 0x71C);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) + 0.0599999987f);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + 0.0599999987f);
    v0_2 = *(signed char *)((v0_0 + 0x9));
    v0_1 = (v0_2);
    w0_0 = (0.099999994f);
    w0_1 = (1.0f);
    if ((v0_2 == 0))
        goto L_C034762;
    if ((v0_1 == 1))
        goto L_C0347F0;
    goto L_C03486C;
L_C0347F0:;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) - 0.199999988f);
    w0_2 = (((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v);
    w0_3 = (w0_2);
    w0_3 = (0.0f);
    FPUL_ = (0x3E4CCCCC);
    if ((w0_2 > 0.0f))
        goto L_C03481E;
    (((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = w0_3;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
L_C03481E:;
    (((struct o20_float *)((*(int *)(((0x2E0 + v0_0) + 0x8)))))->v) =
        ((((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v));
    v0_1 = (0x20);
    if ((!(w0_1 > ((((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)))))
        goto L_C03486C;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o40_float *)(v0_1))->v) = (((((struct o40_float *)(v0_1))->v)) - w0_0);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o40_float *)(v0_1))->v) = (((((struct o40_float *)(v0_1))->v)) - w0_0);
    v0_0 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o40_float *)(v0_0))->v) = (((((struct o40_float *)(v0_0))->v)) - w0_0);
    v0_1 = (0x40);
    goto L_C03486C;
L_C034762:;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) + w0_1);
    if ((!(((((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) > 3.0f)))
        goto L_C034784;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
L_C034784:;
    (((struct o20_float *)((*(int *)(((0x2E0 + v0_0) + 0x8)))))->v) =
        ((((struct o20_float *)(((((struct o2E0_int *)(v0_0))->v))))->v));
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) + 0.299999982f);
    v0_1 = (0x20);
    FPUL_ = (0x3E999999);
    if ((!(((((struct o20_float *)(((((struct o2E4_int *)(v0_0))->v))))->v)) > w0_1)))
        goto L_C03486C;
    (((struct o20_float *)(((((struct o2E4_int *)(v0_0))->v))))->v) = w0_1;
    v0_1 = (0x20);
    goto L_C03486C;
L_C034690:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0x4;
    v0_1 = *(signed char *)((v0_0 + 0x3));
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) + 0xC7E40C4) +
                     0x71F1))) *
                 (short)0xDC0)),
        a4 + 0x20);
    (((struct o24_float *)(v0_0))->v) =
        (*(float *)((0xC7E4398 + (unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                                  (unsigned short)0x72D0))));
    goto L_C0346DA;
}
