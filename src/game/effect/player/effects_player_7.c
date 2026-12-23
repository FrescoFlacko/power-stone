/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0b9288-0c0b9694) */

struct o101_uchar {
    char p[0x101];
    unsigned char v;
};
struct o102_uchar {
    char p[0x102];
    unsigned char v;
};
struct o105_uchar {
    char p[0x105];
    unsigned char v;
};
struct o106_uchar {
    char p[0x106];
    unsigned char v;
};
struct o107_uchar {
    char p[0x107];
    unsigned char v;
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
struct o28_float {
    char p[0x28];
    float v;
};
struct o38_float {
    char p[0x38];
    float v;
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
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
int obj_set_record_char(int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int _quick_odd_mvn(void);
struct o270_float {
    char p[0x270];
    float v;
};
struct o278_float {
    char p[0x278];
    float v;
};
struct o2D4_float {
    char p[0x2D4];
    float v;
};
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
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
int game_should_end_effects(void);
int obj_destroy(int, int, int, int);

int fx_spawn_12(int a4, int a5, int a6, float f4);

int fx_spawn_12(int a4, int a5, int a6, float f4)
{
    int stk[4];
    register int t0;
    register int t25;
    register int t3;
    register float u7;
    register float u11;
    register int t17;
    register int t18;
    register int t19;
    register int t20;

    *(unsigned int *)(((int)stk + 8)) = a5;
    *(float *)(((int)stk + 4)) = f4;
    *(unsigned char *)(((int)stk + 12)) = a6;
    t0 = obj_create(0x1, 0x1, 0x2, 0x0);
    t25 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x0;
        *(unsigned char *)((t0 + 0x4)) = (*(signed char *)(((int)stk + 8)));
        *(unsigned short *)((t0 + 0x6)) = 0x1F;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC0B9430;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x2C)) = *(struct mv3 *)((a4 + 0x2C));
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x20)) = *(struct mv3 *)((a4 + 0x20));
        }
        *(unsigned int *)((t0 + 0x1C)) = a4;
        t3 = *(int *)((t0 + 0x30));
        *(int *)((int)stk + 0) = (t0 + 0x20);
        u7 = ((((struct o20_float *)(t0))->v));
        u7 = u7 + (*(float *)(((int)stk + 4))) * (math_cos_angle16(((-t3) + 0x14000)));
        (((struct o20_float *)(t0))->v) = u7;
        *(int *)((int)stk + 0) = (t0 + 0x28);
        u11 = ((((struct o28_float *)(t0))->v));
        u11 = u11 + (*(float *)(((int)stk + 4))) * (math_sin_angle16(((-t3) + 0x14000)));
        (((struct o28_float *)(t0))->v) = u11;
        (((struct o24_float *)(t0))->v) = (((((struct o24_float *)(t0))->v)) + 300.0f);
        (((struct o38_float *)(t0))->v) = ((((struct o20_float *)(t0))->v));
        (((struct o40_float *)(t0))->v) = ((((struct o28_float *)(t0))->v));
        (((struct oEC_ushort *)(t0))->v) = (*(signed char *)(((int)stk + 12)));
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 0.0f;
        (((struct o101_uchar *)(t0))->v) = 0x0;
        (((struct o102_uchar *)(t0))->v) = 0x1;
        (((struct o105_uchar *)(t0))->v) = 0x1;
        (((struct o106_uchar *)(t0))->v) = 0x1;
        (((struct o107_uchar *)(t0))->v) = 0x0;
        obj_set_record_char(t0, 0x78);
        t17 = 0x0;
        t18 = 0x0;
        for (;;) {
            t19 = *(int *)((((0x2E0 + t0) + t18) + 0x0));
            *(unsigned char *)((t19 + 0x0)) = 0x1;
            *(unsigned short *)((t19 + 0x2)) = 0x1F;
            t20 = *(signed char *)((a4 + 0x3));
            obj_part_set_model(t19, ((signed char)((((t20 << 1) + t20) << 2) << 1) + 0xC6002D0),
                               0x5);
            t17 = (t17 + 0x1);
            *(unsigned int *)((t19 + 0x14)) = ((*(int *)((t18 + 0xC153160))) - 16384);
            (((struct o24_float *)(t19))->v) = 3.0f;
            (((struct o1C_float *)(t19))->v) = 3.0f;
            t18 = (t18 + 0x4);
            if ((int)t17 >= (int)0x2) {
                break;
            }
        }
        t25 = 0x1C;
    }
    return t25;
}

int fx_update_12(int a4)
{

    register int R1;
    register int R3;
    register int R5;
    register int R6;
    register int R7;
    register int R12;
    register int R13;
    register float F1;
    register float F2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register float w0_0;
    register float w0_1;
    v0_1 = a4;
    v0_0 = R13;
    v0_2 = R12;
    v0_3 = *(signed char *)((v0_1 + 0x8));
    v0_2 = (v0_3);
    R13 = (0x0);
    v0_0 = (v0_1);
    if ((v0_3 == 0))
        goto L_C0B944A;
    if ((v0_2 == 1))
        goto L_C0B9458;
    return ((int (*)(int, int, int, int))(obj_destroy))(v0_0, R5, R6, R7);
L_C0B9458:;
    (((struct oF0_ushort *)(v0_0))->v) = (((((struct oF0_short *)(v0_0))->v)) + 0x1);
    v0_2 = (((((struct oF0_short *)(v0_0))->v)) & 0x1) == 0;
    v0_1 = (0x1);
    w0_0 = (0.099999994f);
    if (v0_2)
        goto L_C0B947C;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_2))->v) = (((((struct o20_float *)(v0_2))->v)) + w0_0);
L_C0B9488:;
    v0_2 = ((((((struct oF0_short *)(v0_0))->v)) + 0x1) & 1) == 0;
    if (v0_2)
        goto L_C0B949E;
    v0_3 = (((struct o2E4_int *)(v0_0))->v);
    w0_1 = (((struct o20_float *)(v0_3))->v);
    v0_2 = (0x20);
    v0_3 = (v0_3);
    w0_0 = ((w0_1 + w0_0));
L_C0B94A8:;
    *(float *)((v0_3 + v0_2)) = w0_0;
    v0_3 = *(signed char *)((v0_0 + 0x9));
    v0_2 = (v0_3);
    R5 = (0xC153168);
    R6 = (0x2);
    if ((v0_3 == 0))
        goto L_C0B94C8;
    if ((v0_2 == 1))
        goto L_C0B94D0;
    if ((v0_2 == 2))
        goto L_C0B9532;
    if ((v0_2 != 3))
        goto L_C0B94C4;
    (((struct o54_float *)(v0_0))->v) =
        (((((struct o54_float *)(v0_0))->v)) -
         ((*(float *)((R5 + ((*(signed char *)((v0_0 + 0x4))) << 2)))) / 12.0f));
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
    R12 = (0xC153158);
    R5 = (R13);
    R7 = (R13);
L_C0B9608:;
    v0_2 = *(int *)((((0x2E0 + v0_0) + R5) + 0x0));
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + (*(int *)((R12 + R5))));
    v0_2 = (int)(R7 + 0x1) < (int)R6;
    R5 = ((R5 + 0x4));
    R7 = ((R7 + 0x1));
    if (v0_2)
        goto L_C0B9608;
    v0_2 = (int)((((struct oEE_short *)(v0_0))->v)) < (int)0xC;
    if (v0_2)
        goto L_C0B9634;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
L_C0B9634:;
    v0_2 = (int)((((struct oEE_short *)(v0_0))->v)) < (int)0x6;
    if (v0_2)
        goto L_C0B9652;
    (((struct o101_uchar *)(v0_0))->v) = R13;
    (((struct o102_uchar *)(v0_0))->v) = R13;
    (((struct o105_uchar *)(v0_0))->v) = v0_1;
    (((struct o106_uchar *)(v0_0))->v) = v0_1;
    (((struct o107_uchar *)(v0_0))->v) = v0_1;
L_C0B9652:;
    v0_1 = game_should_end_effects();
    v0_2 = (v0_1);
    if ((v0_1 == 0))
        goto L_C0B9672;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
L_C0B9672:;
    return v0_2;
L_C0B94C4:;
    goto L_C0B9652;
L_C0B9532:;
    (((struct o2D9_uchar *)(v0_0))->v) = R6;
    (((struct o54_float *)(v0_0))->v) =
        (((((struct o54_float *)(v0_0))->v)) +
         ((*(float *)((R5 + ((*(signed char *)((v0_0 + 0x4))) << 2)))) / 3.0f));
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
    v0_1 = ((((struct oEE_short *)(v0_0))->v)) != 1;
    if (v0_1)
        goto L_C0B95B0;
    v0_1 = ((((struct o270_float *)(v0_0))->v)) != 0.0f;
    w0_0 = (0.0f);
    if (v0_1)
        goto L_C0B9588;
    v0_1 = ((((struct o278_float *)(v0_0))->v)) != w0_0;
    if (v0_1)
        goto L_C0B9588;
    v0_1 = (*(signed char *)((v0_0 + 0x4))) == 0;
    if (v0_1)
        goto L_C0B95B0;
    fx_spawn_12(v0_0, ((*(signed char *)((v0_0 + 0x4))) - 1), ((((struct oEC_short *)(v0_0))->v)),
                225.0f);
L_C0B95B0:;
    v0_1 = (int)((((struct oEE_short *)(v0_0))->v)) < (int)0x3;
    if (v0_1)
        goto L_C0B9652;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = R13;
    goto L_C0B9652;
L_C0B9588:;
    v0_1 = ((((struct oEC_short *)(v0_0))->v)) == 0;
    v0_2 = (0xEC);
    if (v0_1)
        goto L_C0B95A2;
    fx_spawn_12(v0_0, ((*(signed char *)((v0_0 + 0x4))) - 1),
                ((*(signed char *)((v0_0 + v0_2))) - 1), 225.0f);
L_C0B95A2:;
    return ((int (*)(int, int, int, int))(obj_destroy))(v0_0, R5, R6, R7);
L_C0B94D0:;
    *(unsigned char *)((v0_0 + 0x1)) = v0_1;
    (((struct o24_float *)(v0_0))->v) = ((((struct o2D4_float *)(v0_0))->v));
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = R13;
    v0_2 = (*(float *)((R5 + ((*(signed char *)((v0_0 + 0x4))) << 2)))) > 2.0f;
    if (v0_2)
        goto L_C0B9518;
    (((struct o101_uchar *)(v0_0))->v) = 0x5;
L_C0B951E:;
    (((struct o102_uchar *)(v0_0))->v) = R13;
    (((struct o2D9_uchar *)(v0_0))->v) = R6;
    (((struct o105_uchar *)(v0_0))->v) = R13;
    (((struct o106_uchar *)(v0_0))->v) = v0_1;
    (((struct o107_uchar *)(v0_0))->v) = v0_1;
    goto L_C0B9532;
L_C0B9518:;
    (((struct o101_uchar *)(v0_0))->v) = 0x6;
    goto L_C0B951E;
L_C0B94C8:;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C0B9652;
L_C0B949E:;
    v0_3 = (((struct o2E4_int *)(v0_0))->v);
    w0_1 = (((struct o20_float *)(v0_3))->v);
    v0_2 = (0x20);
    v0_3 = (v0_3);
    w0_0 = ((w0_1 - w0_0));
    goto L_C0B94A8;
L_C0B947C:;
    v0_2 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_2))->v) = (((((struct o20_float *)(v0_2))->v)) - w0_0);
    goto L_C0B9488;
L_C0B944A:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = R13;
    (((struct oF0_ushort *)(v0_0))->v) = R13;
    goto L_C0B9458;
}
