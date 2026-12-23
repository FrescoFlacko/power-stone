/* attract/demo screen objects (bank SYUKYAKU/DEMO COMN) (0c028a4c-0c028c88) */

/* named globals (symbols.txt) */
extern char g_res_syukyaku[];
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
struct o60_float {
    char p[0x60];
    float v;
};
struct o64_float {
    char p[0x64];
    float v;
};
struct o68_float {
    char p[0x68];
    float v;
};
struct o98_float {
    char p[0x98];
    float v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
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
struct oEE_short {
    char p[0xEE];
    short v;
};
struct oF0_short {
    char p[0xF0];
    short v;
};
struct oF2_short {
    char p[0xF2];
    short v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int obj_destroy(int, int, int, int);

int demo_spawn_keyframe_mover(int a4, int a5, float f4)
{
    int stk[2];
    register int t0;
    register int t14;

    *(unsigned int *)(((int)stk + 0)) = a4;
    *(unsigned int *)(((int)stk + 4)) = a5;
    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x1, 0x0);
    t14 = t0;
    if (t0 != 0) {
        *(unsigned int *)((t0 + 0x10)) = 0xC028524;
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = 0x2;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x4)) = (*(int *)(((int)stk + 0)));
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x0;
        (((struct o28_float *)(t0))->v) = 0.0f;
        (((struct o24_float *)(t0))->v) = 0.0f;
        (((struct o20_float *)(t0))->v) = 0.0f;
        *(unsigned int *)((t0 + 0x34)) = 0x0;
        *(unsigned int *)((t0 + 0x30)) = 0x0;
        *(unsigned int *)((t0 + 0x2C)) = 0x0;
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x1)) = 0x0;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x101F;
        (((struct o98_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)), ((int)g_res_syukyaku),
                           (*(int *)(((int)stk + 0))));
        *(unsigned char *)((t0 + 0x8)) = 0x0;
        t14 = *(signed char *)(((int)stk + 4));
        *(unsigned char *)((t0 + 0xA)) = t14;
        if (f4 != 1.0f) {
            *(unsigned short *)((t0 + 0x6)) = ((*(short *)((t0 + 0x6))) | 0x200);
            (((struct o60_float *)(t0))->v) = f4;
            (((struct o64_float *)(t0))->v) = f4;
            (((struct o68_float *)(t0))->v) = f4;
            t14 = 0x68;
        }
    }
    return t14;
}

float demo_tick_text_slide(int a4, int a5, int a6, int a7)
{

    register int R1;
    register int R2;
    register int R3;
    register int R12;
    register float F0;
    register float F2;
    register float F3;
    register float F4;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register float w0_0;
    register float w0_1;
    v0_3 = a4;
    v0_1 = a6;
    v0_4 = *(signed char *)((v0_3 + 0x8));
    v0_2 = (v0_4);
    v0_0 = (v0_3);
    if ((v0_4 == 0))
        goto L_C028B14;
    if ((v0_2 == 1))
        goto L_C028B22;
L_C028C74:;
    return F0;
L_C028B22:;
    v0_3 = *(signed char *)((v0_0 + 0x9));
    v0_2 = (v0_3);
    if ((v0_3 == 0))
        goto L_C028B34;
    if ((v0_2 == 1))
        goto L_C028BBA;
    if (!((v0_2 == 2)))
        goto L_C028C66;
    v0_3 = *(signed char *)((v0_0 + 0xA));
    v0_2 = (v0_3);
    if ((v0_3 == 0))
        goto L_C028C06;
    if ((v0_2 == 1))
        goto L_C028C14;
    goto L_C028C66;
L_C028C66:;
    (((struct o68_float *)(v0_0))->v) = 1.0f;
    (((struct o64_float *)(v0_0))->v) = 1.0f;
    (((struct o60_float *)(v0_0))->v) = 1.0f;
    v0_2 = (0x60);
    goto L_C028C74;
L_C028C14:;
    if ((((((struct oF0_short *)(v0_0))->v)) == 0))
        goto L_C028C4A;
    w0_1 = (((struct o3C_float *)(v0_0))->v);
    v0_2 = (((struct oF0_short *)(v0_0))->v);
    v0_4 = (((struct oF2_short *)(v0_0))->v);
    w0_0 = w0_1;
    w0_0 = w0_0 + ((float)((short)v0_2 - v0_4)) *
                      (((((((struct o40_float *)(v0_0))->v)) - w0_1) / (float)(short)v0_2));
    (((struct o24_float *)(v0_0))->v) = w0_0;
    v0_3 = (v0_2);
    F0 = ((float)((short)v0_2 - v0_4));
    w0_0 = (w0_0);
    FPUL_ = (((short)v0_2 - v0_4));
L_C028C52:;
    (((struct oF2_ushort *)(v0_0))->v) = (((((struct oF2_short *)(v0_0))->v)) - 1);
    if (((int)((((struct oF2_short *)(v0_0))->v)) > 0))
        goto L_C028C66;
    obj_destroy(v0_0, a5, v0_1, a7);
    goto L_C028C66;
L_C028C4A:;
    (((struct o24_float *)(v0_0))->v) = ((((struct o40_float *)(v0_0))->v));
    goto L_C028C52;
L_C028C06:;
    *(unsigned char *)((v0_0 + 0xA)) = ((*(signed char *)((v0_0 + 0xA))) + 0x1);
    (((struct oF2_ushort *)(v0_0))->v) = ((((struct oF0_short *)(v0_0))->v));
    goto L_C028C14;
L_C028BBA:;
    v0_1 = *(signed char *)((v0_0 + 0xA));
    v0_2 = (v0_1);
    if ((v0_1 == 0))
        goto L_C028BC8;
    if ((v0_2 == 1))
        goto L_C028BDE;
    goto L_C028C66;
L_C028BDE:;
    (((struct oF2_ushort *)(v0_0))->v) = (((((struct oF2_short *)(v0_0))->v)) - 1);
    if (((int)((((struct oF2_short *)(v0_0))->v)) > 0))
        goto L_C028C66;
L_C028BEC:;
    *(unsigned char *)((v0_0 + 0xA)) = 0x0;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C028C66;
L_C028BC8:;
    *(unsigned char *)((v0_0 + 0xA)) = ((*(signed char *)((v0_0 + 0xA))) + 0x1);
    (((struct oF2_ushort *)(v0_0))->v) = ((((struct oEE_short *)(v0_0))->v));
    (((struct o24_float *)(v0_0))->v) = ((((struct o3C_float *)(v0_0))->v));
    goto L_C028BDE;
L_C028B34:;
    v0_1 = *(signed char *)((v0_0 + 0xA));
    v0_2 = (v0_1);
    if ((v0_1 == 0))
        goto L_C028B5C;
    if ((v0_2 == 1))
        goto L_C028B6A;
    goto L_C028C66;
L_C028B6A:;
    if ((((((struct oEC_short *)(v0_0))->v)) == 0))
        goto L_C028BA0;
    w0_0 = (((struct o38_float *)(v0_0))->v);
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    v0_2 = (((struct oF2_short *)(v0_0))->v);
    w0_1 = w0_0;
    w0_1 = w0_1 + ((float)((short)v0_1 - v0_2)) *
                      (((((((struct o3C_float *)(v0_0))->v)) - w0_0) / (float)(short)v0_1));
    (((struct o24_float *)(v0_0))->v) = w0_1;
    F0 = ((float)((short)v0_1 - v0_2));
    w0_0 = (w0_1);
    FPUL_ = (((short)v0_1 - v0_2));
L_C028BA8:;
    (((struct oF2_ushort *)(v0_0))->v) = (((((struct oF2_short *)(v0_0))->v)) - 1);
    if (((int)((((struct oF2_short *)(v0_0))->v)) <= 0))
        goto L_C028BEC;
    goto L_C028C66;
L_C028BA0:;
    (((struct o24_float *)(v0_0))->v) = ((((struct o3C_float *)(v0_0))->v));
    goto L_C028BA8;
L_C028B5C:;
    *(unsigned char *)((v0_0 + 0xA)) = ((*(signed char *)((v0_0 + 0xA))) + 0x1);
    (((struct oF2_ushort *)(v0_0))->v) = ((((struct oEC_short *)(v0_0))->v));
    goto L_C028B6A;
L_C028B14:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    *(unsigned short *)((v0_0 + 0x6)) = ((*(short *)((v0_0 + 0x6))) | 0x200);
    goto L_C028B22;
}
