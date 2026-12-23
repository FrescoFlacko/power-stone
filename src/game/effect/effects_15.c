/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c034eb0-0c0350e0) */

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
struct o5C_float {
    char p[0x5C];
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
int game_should_end_effects(void);
int obj_destroy(int);
float math_sin_angle16(int);
int _quick_odd_mvn(void);
int thunk_math_mat_get_translate(int, int);

int fx_tick_ryoma_owner_flash(int a4)
{

    register int R1;
    register int R2;
    register int R8;
    register int R12;
    register int R13;
    register float F0;
    register float F2;
    register float F3;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register float w0_0;
    v0_1 = a4;
    v0_3 = *(signed char *)((((unsigned short)((unsigned short)(*(signed char *)((v0_1 + 0x3))) *
                                               (unsigned short)0x72D0) +
                              0xC7E40C4) +
                             0x9));
    v0_0 = (v0_1);
    v0_1 = (0xC7E40C4);
    v0_2 = (v0_3);
    if ((v0_3 == 0))
        goto L_C034EDA;
    if ((v0_2 != 2))
        goto L_C034F22;
L_C034EDA:;
    v0_2 = (0x72D0);
    if (((*(signed char *)((((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) *
                                              (unsigned short)0x72D0) +
                             v0_1) +
                            0x9))) == 2))
        goto L_C034F36;
    v0_1 = *(signed char *)((
        ((unsigned short)((unsigned short)(*(signed char *)((v0_0 + 0x3))) * (unsigned short)v0_2) +
         v0_1) +
        0x71BA));
    v0_2 = (v0_1);
    if ((v0_1 == 10))
        goto L_C034F36;
    if ((v0_2 == 11))
        goto L_C034F36;
    if ((v0_2 == 12))
        goto L_C034F36;
    if ((v0_2 == 22))
        goto L_C034F36;
    if ((v0_2 == 21))
        goto L_C034F36;
L_C034F22:;
    *(unsigned char *)((v0_0 + 0x1)) = 0x0;
    return obj_destroy(v0_0);
L_C034F36:;
    v0_2 = *(signed char *)((v0_0 + 0x8));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C034F50;
    if ((v0_1 == 1))
        goto L_C034F56;
    return obj_destroy(v0_0);
L_C034F56:;
    v0_1 = *(signed char *)((v0_0 + 0x3));
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) + 0xC7E40C4) +
                     0x71F1))) *
                 (short)0xDC0)),
        (v0_0 + 0x20));
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((v0_0 + 0x2C)) = *(struct mv3 *)(((*(int *)((v0_0 + 0x1C))) + 0x2C));
    }
    *(unsigned int *)((v0_0 + 0x30)) = ((*(int *)((v0_0 + 0x30))) + 0x4000);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x14)) = ((*(int *)((v0_1 + 0x14))) + 0x1555);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x18)) = ((*(int *)((v0_1 + 0x18))) + 0xE38);
    v0_2 = *(signed char *)((v0_0 + 0x9));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C034FC6;
    if ((v0_1 == 1))
        goto L_C034FCE;
    if ((v0_1 == 2))
        goto L_C034FD8;
    if (!((v0_1 == 3)))
        goto L_C0350A2;
    (((struct o5C_float *)(v0_0))->v) = (((((struct o5C_float *)(v0_0))->v)) - 0.099999994f);
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    FPUL_ = (0x3DCCCCCC);
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C0350A2;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C0350A2;
L_C0350A2:;
    v0_2 = game_should_end_effects();
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0350C4;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_1 = ((v0_1 + 0x1));
L_C0350C4:;
    return v0_1;
L_C034FD8:;
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    v0_1 = (((struct oEE_short *)(v0_0))->v);
    (((struct o24_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) =
        (((float)((short)v0_1 - ((((struct oEC_short *)(v0_0))->v))) / (float)(short)v0_1) * 0.5f);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    w0_0 = 0.5f;
    w0_0 = w0_0 + 0.099999994f * (math_sin_angle16((((((struct oEC_short *)(v0_0))->v)) << 14)));
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + w0_0);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    w0_0 = (((struct o24_float *)(v0_1))->v);
    (((struct o20_float *)(v0_1))->v) = w0_0;
    (((struct o1C_float *)(v0_1))->v) = w0_0;
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C0350A2;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0xA;
    goto L_C0350A2;
L_C034FCE:;
    *(unsigned char *)((v0_0 + 0x1)) = 0x1;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C034FD8;
L_C034FC6:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C0350A2;
L_C034F50:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C034F56;
}
