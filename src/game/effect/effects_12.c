/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c034884-0c034bfc) */

struct o0_float {
    float v;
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
struct o8_float {
    char p[0x8];
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_destroy(int, int, int, int);
int thunk_math_mat_get_translate(int, int);

int fx_spawn_ryoma_atk2_flash(int a4)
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
        *(unsigned short *)((t0 + 0x6)) = 0x21;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC0349B2;
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x1F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0xB);
        t2 = (((struct o2E0_int *)(t0))->v);
        (((struct o24_float *)(t2))->v) = 0.0f;
        (((struct o20_float *)(t2))->v) = 0.0f;
        (((struct o1C_float *)(t2))->v) = 0.0f;
        (((struct oC_float *)(((((struct o2E0_int *)(t0))->v))))->v) =
            ((((struct o0_float *)0xC0349E8)->v));
        *(unsigned char *)((((((struct o2E4_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E4_int *)(t0))->v)) + 0x2)) = 0x1F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E4_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0xC);
        t2 = (((struct o2E4_int *)(t0))->v);
        (((struct o24_float *)(t2))->v) = 0.0f;
        (((struct o20_float *)(t2))->v) = 0.0f;
        (((struct o1C_float *)(t2))->v) = 0.0f;
        (((struct oC_float *)(((((struct o2E4_int *)(t0))->v))))->v) =
            ((((struct o4_float *)0xC0349E8)->v));
        *(unsigned char *)((((((struct o2E8_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E8_int *)(t0))->v)) + 0x2)) = 0x1F;
        t2 = *(signed char *)((t0 + 0x3));
        obj_part_set_model(((((struct o2E8_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), 0x17);
        t2 = (((struct o2E8_int *)(t0))->v);
        (((struct o24_float *)(t2))->v) = 0.0f;
        (((struct o20_float *)(t2))->v) = 0.0f;
        (((struct o1C_float *)(t2))->v) = 0.0f;
        (((struct oC_float *)(((((struct o2E8_int *)(t0))->v))))->v) =
            ((((struct o8_float *)0xC0349E8)->v));
        t1 = 0xC;
    }
    return t1;
}

int fx_tick_ryoma_atk2_flash(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R7;
    register int R12;
    register int R13;
    register float F2;
    register float F3;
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
    v0_1 = a4;
    v0_3 = *(signed char *)((v0_1 + 0x8));
    v0_2 = (v0_3);
    v0_0 = (v0_1);
    if ((v0_3 == 0))
        goto L_C0349F4;
    if ((v0_2 == 1))
        goto L_C034A2C;
    if ((v0_2 != 2))
        goto L_C0349CE;
    return obj_destroy(v0_0, R5, R6, R7);
L_C0349CE:;
L_C034BDC:;
    return v0_2;
L_C034A2C:;
    v0_3 = *(signed char *)((v0_0 + 0x9));
    v0_2 = (v0_3);
    v0_1 = (0x222);
    w0_0 = (0.0f);
    w0_1 = (0.099999994f);
    if ((v0_3 == 0))
        goto L_C034A4A;
    if ((v0_2 == 1))
        goto L_C034AD4;
    if ((v0_2 != 2))
        goto L_C034A46;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x18)) = ((*(int *)((v0_1 + 0x18))) + 0x888);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) - w0_1);
    if ((!(0.0f > ((((struct o24_float *)(((((struct o2E8_int *)(v0_0))->v))))->v)))))
        goto L_C034BBC;
    (((struct o24_float *)(((((struct o2E8_int *)(v0_0))->v))))->v) = w0_0;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
L_C034BBC:;
    v0_2 = (0x2E8);
L_C034BBE:;
    v0_0 = *(int *)((v0_0 + v0_2));
    w0_0 = (((struct o24_float *)(v0_0))->v);
    (((struct o20_float *)(v0_0))->v) = w0_0;
    (((struct o1C_float *)(v0_0))->v) = w0_0;
    v0_2 = (0x1C);
    goto L_C034BDC;
L_C034A46:;
    goto L_C034BDC;
L_C034AD4:;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + v0_1);
    *(unsigned int *)(((*(int *)(((0x2E0 + v0_0) + 0x8))) + 0x18)) =
        (*(int *)((((((struct o2E0_int *)(v0_0))->v)) + 0x18)));
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) - 0.5f);
    FPUL_ = (0x3F000000);
    if ((!(0.0f > ((((struct o24_float *)(((((struct o2E4_int *)(v0_0))->v))))->v)))))
        goto L_C034B12;
    (((struct o24_float *)(((((struct o2E4_int *)(v0_0))->v))))->v) = w0_0;
L_C034B12:;
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    w0_2 = (((struct o24_float *)(v0_1))->v);
    (((struct o20_float *)(v0_1))->v) = w0_2;
    (((struct o1C_float *)(v0_1))->v) = w0_2;
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) - 0.049999997f);
    w0_3 = (((struct o24_float *)(((((struct o2E8_int *)(v0_0))->v))))->v);
    w0_2 = (w0_3);
    FPUL_ = (0x3D4CCCCC);
    if ((!(0.0f > w0_3)))
        goto L_C034B4A;
    (((struct o24_float *)(((((struct o2E8_int *)(v0_0))->v))))->v) = w0_0;
L_C034B4A:;
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    w0_2 = (((struct o24_float *)(v0_1))->v);
    (((struct o20_float *)(v0_1))->v) = w0_2;
    (((struct o1C_float *)(v0_1))->v) = w0_2;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) - w0_1);
    if ((!(0.0f > ((((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)))))
        goto L_C034B82;
    (((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = w0_0;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
L_C034B82:;
    v0_2 = (0x2E0);
    goto L_C034BBE;
L_C034A4A:;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + v0_1);
    *(unsigned int *)(((*(int *)(((0x2E0 + v0_0) + 0x8))) + 0x18)) =
        (*(int *)((((((struct o2E0_int *)(v0_0))->v)) + 0x18)));
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + 1.0f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    v0_2 = *(int *)(((0x2E0 + v0_0) + 0x8));
    w0_0 = (((struct o24_float *)(v0_1))->v);
    v0_3 = *(int *)(((0x2E0 + v0_0) + 0x4));
    (((struct o20_float *)(v0_1))->v) = w0_0;
    (((struct o1C_float *)(v0_1))->v) = w0_0;
    (((struct o24_float *)(v0_2))->v) = w0_0;
    (((struct o20_float *)(v0_2))->v) = w0_0;
    (((struct o1C_float *)(v0_2))->v) = w0_0;
    (((struct o24_float *)(v0_3))->v) = w0_0;
    (((struct o20_float *)(v0_3))->v) = w0_0;
    (((struct o1C_float *)(v0_3))->v) = w0_0;
    w0_0 = (((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v);
    v0_2 = (0x24);
    w0_2 = (w0_0);
    if ((!(2.0f > w0_0)))
        goto L_C034AAC;
    goto L_C034BDC;
L_C034AAC:;
    v0_1 = *(signed char *)((v0_0 + 0x9));
    *(unsigned char *)((v0_0 + 0x9)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
    goto L_C034BDC;
L_C0349F4:;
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
    goto L_C034A2C;
}
