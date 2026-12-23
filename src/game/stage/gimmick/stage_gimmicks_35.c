typedef struct {
    int w[3];
} Stk3;
/* stage gimmicks (record types 13/15): spawner table 0xC33A09C with their update functions (0c0b45dc-0c0b476c) */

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
struct oF0_short {
    char p[0xF0];
    short v;
};
int stage_obj_load_layout_pos(int);
int fx_spawn_04(int, int, Stk3);
int _quick_odd_mvn(int, int, float);

int stage_gimmick_32_update(int a4)
{
    int stk[3];

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register float F1;
    register float F2;
    register float F3;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register float w0_0;
    v0_3 = a4;
    v0_4 = *(signed char *)((v0_3 + 0x8));
    v0_2 = (v0_4);
    v0_1 = (0x0);
    v0_0 = (v0_3);
    v0_3 = (0x3C);
    w0_0 = (0.5f);
    if ((v0_4 == 0))
        goto L_C0B4608;
    if ((v0_2 == 1))
        goto L_C0B461E;
    if ((v0_2 == 2))
        goto L_C0B4652;
    if ((v0_2 == 3))
        goto L_C0B46A6;
    if ((v0_2 == 4))
        goto L_C0B46E8;
    (((struct o24_float *)(v0_0))->v) = (((((struct o24_float *)(v0_0))->v)) - w0_0);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o8_float *)(v0_2))->v) = (((((struct o8_float *)(v0_2))->v)) - w0_0);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + 0x20);
    v0_4 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_4 + 0x1);
    v0_2 = (0xEC);
    if (((int)(short)(v0_4 + 0x1) < (int)v0_3))
        goto L_C0B4752;
    *(unsigned short *)((v0_0 + v0_2)) = v0_1;
    *(unsigned short *)((v0_0 + (v0_2 + 0x4))) = 0x384;
    *(unsigned char *)((v0_0 + 0x8)) = v0_1;
    v0_2 = ((stage_obj_load_layout_pos(v0_0)));
L_C0B4752:;
    return v0_2;
L_C0B46E8:;
    (((struct o20_float *)(v0_0))->v) = (((((struct o20_float *)(v0_0))->v)) - 2.5f);
    v0_3 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_3 + 0x1);
    v0_2 = (0xEC);
    FPUL_ = (0x40200000);
    if (((int)(short)(v0_3 + 0x1) < (int)0x14))
        goto L_C0B4752;
L_C0B4706:;
    (((struct oEC_ushort *)(v0_0))->v) = v0_1;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
    goto L_C0B4752;
L_C0B46A6:;
    (((struct o20_float *)(v0_0))->v) = (((((struct o20_float *)(v0_0))->v)) + 10.0f);
    v0_3 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_3 + 0x1);
    v0_2 = (0xEC);
    FPUL_ = (0x41200000);
    if (((int)(short)(v0_3 + 0x1) < (int)0x5))
        goto L_C0B4752;
    goto L_C0B4706;
L_C0B4652:;
    v0_3 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_3 + 0x1);
    v0_2 = (0xEC);
    if (((int)(short)(v0_3 + 0x1) < (int)0xA))
        goto L_C0B4752;
    v0_3 = (((struct oEE_short *)(v0_0))->v);
    (((struct oEE_ushort *)(v0_0))->v) = (v0_3 + 0x1);
    v0_2 = (0xEE);
    if (((int)(short)(v0_3 + 0x1) < (int)0x3))
        goto L_C0B4674;
    *(unsigned short *)((v0_0 + v0_2)) = v0_1;
L_C0B4674:;
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)(((int)stk + 0)) = *(struct mv3 *)((v0_0 + 0x20));
    }
    *(float *)(((int)stk + 0)) = ((*(float *)(((int)stk + 0))) - 300.0f);
    *(float *)(((int)stk + 4)) = ((*(float *)(((int)stk + 4))) + 50.0f);
    fx_spawn_04(((int)stk + 0), ((((struct oEE_short *)(v0_0))->v)), *(Stk3 *)(((int)stk + 0)));
    goto L_C0B4706;
L_C0B461E:;
    (((struct o24_float *)(v0_0))->v) = (((((struct o24_float *)(v0_0))->v)) + w0_0);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o8_float *)(v0_2))->v) = (((((struct o8_float *)(v0_2))->v)) + w0_0);
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) - 32);
    v0_4 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_4 + 0x1);
    v0_2 = (0xEC);
    if (((int)(short)(v0_4 + 0x1) >= (int)v0_3))
        goto L_C0B464E;
    goto L_C0B4752;
L_C0B464E:;
    goto L_C0B4706;
L_C0B4608:;
    v0_3 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_3 + 0x1);
    v0_2 = (0xF0);
    if (((int)(short)(v0_3 + 0x1) >= (int)((((struct oF0_short *)(v0_0))->v))))
        goto L_C0B4706;
    goto L_C0B4752;
}
