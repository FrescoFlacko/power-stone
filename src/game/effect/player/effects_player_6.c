/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0b8ddc-0c0b9288) */

struct o101_uchar {
    char p[0x101];
    unsigned char v;
};
struct o102_uchar {
    char p[0x102];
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
struct o44_float {
    char p[0x44];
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
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
int obj_set_record_char(int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int _quick_odd_mvn(void);
int thunk_math_mat_get_translate(int, int);
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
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
int fx_spawn_ryoma_spray_fade(int);
int game_should_end_effects(void);
int obj_destroy(int, int, int, int);
int math_vec3_add(int, int, int);
int math_vec3_sub(int, int, int);
float math_signed_sqrt(float);
int math_atan_angle16(int, int, int, int, float);
int math_atan2_angle16(int, int, int, int, float, float);

int fx_spawn_ryoma_spray(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    register int t6;

    t0 = obj_create(0x1, 0x1, 0x1, 0x0);
    t1 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned int *)((t0 + 0x1C)) = (*(int *)((a4 + 0x1C)));
        *(unsigned short *)((t0 + 0x6)) = 0x1F;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC0B8F9A;
        t2 = *(signed char *)((a4 + 0x3));
        ((int (*)(int, int))thunk_math_mat_get_translate)(
            ((((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
             (short)((short)(*(signed char *)((
                         ((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) +
                          0xC7E40C4) +
                         0x71F1))) *
                     (short)0xDC0)),
            (t0 + 0x20));
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x2C)) = *(struct mv3 *)((a4 + 0x2C));
        }
        *(unsigned int *)((t0 + 0x30)) =
            ((*(int *)((t0 + 0x30))) + (*(int *)(((a5 << 2) + 0xC33C300))));
        *(unsigned int *)((t0 + 0x2C)) =
            ((*(int *)((t0 + 0x2C))) + (*(int *)(((a5 << 2) + 0xC33C314))));
        (((struct o38_float *)(t0))->v) =
            ((math_cos_angle16(((-(*(int *)((t0 + 0x30)))) + 0x14000))) * 15.0f);
        (((struct o40_float *)(t0))->v) =
            ((math_sin_angle16(((-(*(int *)((t0 + 0x30)))) + 0x14000))) * 15.0f);
        (((struct o3C_float *)(t0))->v) = ((math_sin_angle16((-(*(int *)((t0 + 0x2C)))))) * 15.0f);
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        (((struct o44_float *)(t0))->v) = 15.0f;
        (((struct o101_uchar *)(t0))->v) = 0x8;
        (((struct o102_uchar *)(t0))->v) = 0x1;
        obj_set_record_char(t0, 0x79);
        t2 = 0x0;
        for (;;) {
            if ((int)t2 >= (int)(*(signed char *)((t0 + 0x2DC)))) {
                break;
            }
            t3 = t2;
            t3 = (t3 << 2);
            t3 = (t3 + (0x2E0 + t0));
            t3 = (*(int *)((t3 + 0x0)));
            *(unsigned char *)((t3 + 0x0)) = 0x1;
            *(unsigned short *)((t3 + 0x2)) = 0x1F;
            t4 = *(signed char *)((a4 + 0x3));
            t5 = 0xC06233A;
            obj_part_set_model(t3, ((signed char)((((t4 << 1) + t4) << 2) << 1) + 0xC6002D0), 0x10);
            (((struct o24_float *)(t3))->v) = 0.599999964f;
            (((struct o20_float *)(t3))->v) = 0.599999964f;
            (((struct o1C_float *)(t3))->v) = 0.599999964f;
            if ((a5 & 0x1) != 0) {
                t4 = 0x2000;
                *(unsigned int *)((t3 + 0x18)) = t4;
                t6 = t4;
            } else {
                t5 = 0xFFFFE000;
                *(unsigned int *)((t3 + 0x18)) = t5;
                t3 = t5;
            }
            t4 = t6;
            t5 = t3;
            t2 = (t2 + 0x1);
        }
        t1 = 0x2DC;
    }
    return t1;
}

float fx_update_ryoma_spray(int a4, int a5, int a6, int a7)
{
    int stk[6];

    register int R1;
    register int R2;
    register int R3;
    register int R8;
    register int R11;
    int R13;
    register float F0;
    register float F1;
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
    register int v0_5;
    register int v0_6;
    register float w0_0;
    register float w0_1;
    v0_1 = a4;
    v0_4 = a5;
    v0_2 = a6;
    v0_3 = a7;
    v0_6 = *(signed char *)((v0_1 + 0x8));
    v0_5 = (v0_6);
    v0_0 = (v0_1);
    if ((v0_6 == 0))
        goto L_C0B8FC8;
    if ((v0_5 == 1))
        goto L_C0B8FE0;
    if ((v0_5 != 2))
        goto L_C0B8FB8;
    w0_0 = (((struct o50_float *)(v0_0))->v);
    (((struct o50_float *)(v0_0))->v) = (w0_0 - 0.099999994f);
    (((struct o58_float *)(v0_0))->v) = (w0_0 - 0.099999994f);
    (((struct o54_float *)(v0_0))->v) = (w0_0 - 0.099999994f);
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    v0_5 = (0xEC);
    FPUL_ = (0x3DCCCCCC);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0B924C;
L_C0B923A:;
    *(unsigned char *)((v0_0 + 0x8)) = 0x4;
    v0_5 = (0x4);
L_C0B924C:;
    return F0;
L_C0B8FB8:;
    if ((v0_5 != 3))
        goto L_C0B8FC0;
    fx_spawn_ryoma_spray_fade(v0_0);
L_C0B9246:;
    v0_5 = ((obj_destroy(v0_0, v0_4, v0_2, v0_3)));
    goto L_C0B924C;
L_C0B8FC0:;
    goto L_C0B9246;
L_C0B8FE0:;
    v0_5 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_5 + 0x14)) = ((*(int *)((v0_5 + 0x14))) + 0x11C7);
    v0_5 = (0xF0);
    if (!((((((struct oF0_short *)(v0_0))->v)) != 0)))
        goto L_C0B91BA;
    *(unsigned short *)((v0_0 + v0_5)) = ((*(short *)((v0_0 + v0_5))) - 1);
    v0_6 = *(short *)((v0_0 + (v0_5 - 2)));
    *(unsigned short *)((v0_0 + (v0_5 - 2))) = (v0_6 - 1);
    if (((short)(v0_6 - 1) == 0))
        goto L_C0B9010;
    goto L_C0B91BA;
L_C0B91BA:;
    math_vec3_add((v0_0 + 0x20), (v0_0 + 0x20), (v0_0 + 0x38));
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    v0_1 = (0x0);
    if ((((((struct oEC_short *)(v0_0))->v)) != 0))
        goto L_C0B91EC;
    (((struct o101_uchar *)(v0_0))->v) = v0_1;
    (((struct o102_uchar *)(v0_0))->v) = v0_1;
    *(unsigned char *)((v0_0 + 0x8)) = 0x2;
    (((struct oEC_ushort *)(v0_0))->v) = 0xA;
L_C0B91EC:;
    if (((*(signed char *)((v0_0 + 0x108))) != 0))
        goto L_C0B91FC;
    if (((*(signed char *)((v0_0 + 0x10A))) == 0))
        goto L_C0B9208;
L_C0B91FC:;
    (((struct o101_uchar *)(v0_0))->v) = v0_1;
    (((struct o102_uchar *)(v0_0))->v) = v0_1;
    *(unsigned char *)((v0_0 + 0x8)) = 0x3;
L_C0B9208:;
    v0_1 = game_should_end_effects();
    v0_5 = (v0_1);
    if ((v0_1 != 0))
        goto L_C0B923A;
    goto L_C0B924C;
L_C0B9010:;
    v0_5 = *(signed char *)((v0_0 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)((-v0_5) + 0x1) * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)((-v0_5) + 0x1) * (unsigned short)0x72D0) + 0xC7E40C4) +
          0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)((-v0_5) + 0x1) * (unsigned short)0x72D0) +
                      0xC7E40C4) +
                     0x71F1))) *
                 (short)0xDC0)),
        (int)stk + 12);
    math_vec3_sub((((int)stk + 0) + 0xC), (((int)stk + 0) + 0xC), (v0_0 + 0x20));
    if (((*(float *)(((int)stk + 12))) != 0.0f))
        goto L_C0B9062;
    *(float *)(((int)stk + 12)) = 9.99999997e-07f;
L_C0B9062:;
    v0_5 = !(0.0f > (*(float *)(((int)stk + 12))));
    R13 = (0x8000);
    v0_1 =
        ((0xFFFF &
          (math_atan_angle16(v0_1, v0_4, v0_2, v0_3,
                             ((-(*(float *)(((int)stk + 20)))) / (*(float *)(((int)stk + 12))))))));
    if (v0_5)
        goto L_C0B9086;
    v0_1 = ((v0_1 + R13));
L_C0B9086:;
    v0_4 = *(int *)((v0_0 + 0x30));
    v0_5 = ((unsigned short)((unsigned short)(0x4000 + v0_1) - v0_4) & R13) == 0;
    v0_1 = ((unsigned short)((unsigned short)(0x4000 + v0_1) - v0_4));
    if (v0_5)
        goto L_C0B909C;
    v0_1 = ((v0_1 | 0xFFFF0000));
L_C0B909C:;
    if (((int)v0_1 <= 0))
        goto L_C0B90E0;
    v0_4 = (0xAAA);
    if (((int)v0_1 <= (int)0xAAA))
        goto L_C0B90E8;
    v0_1 = (v0_4);
L_C0B90E8:;
    *(unsigned int *)((v0_0 + 0x30)) = (unsigned short)((*(int *)((v0_0 + 0x30))) + v0_1);
    w0_0 = *(float *)(((int)stk + 12));
    *(float *)(((int)stk + 8)) = w0_0;
    w0_1 = *(float *)(((int)stk + 20));
    *(float *)(((int)stk + 4)) = w0_1;
    w0_1 = (w0_1 * w0_1);
    w0_1 = w0_1 + w0_0 * (*(float *)(((int)stk + 8)));
    w0_0 = math_signed_sqrt(w0_1);
    w0_1 = (w0_0);
    if ((w0_0 != 0.0f))
        goto L_C0B911C;
    w0_1 = (9.99999997e-07f);
L_C0B911C:;
    v0_2 = math_atan2_angle16(v0_1, v0_4, v0_2, v0_3, (-(*(float *)(((int)stk + 16)))), w0_1);
    v0_3 = *(int *)((v0_0 + 0x2C));
    v0_1 = ((unsigned short)(v0_2 - v0_3));
    if (((R13 & (unsigned short)(v0_2 - v0_3)) == 0))
        goto L_C0B9136;
    v0_1 = ((v0_1 | 0xFFFF0000));
L_C0B9136:;
    if (((int)v0_1 <= 0))
        goto L_C0B9158;
    v0_4 = (0x71C);
    if (((int)v0_1 <= (int)0x71C))
        goto L_C0B9160;
    v0_1 = (v0_4);
L_C0B9160:;
    *(unsigned int *)((v0_0 + 0x2C)) = (unsigned short)((*(int *)((v0_0 + 0x2C))) + v0_1);
    (((struct oEE_ushort *)(v0_0))->v) = 0x1;
    (((struct o44_float *)(v0_0))->v) = (((((struct o44_float *)(v0_0))->v)) + 0.277777761f);
    (((struct o3C_float *)(v0_0))->v) =
        ((math_sin_angle16((-(*(int *)((v0_0 + 0x2C)))))) * ((((struct o44_float *)(v0_0))->v)));
    (((struct o38_float *)(v0_0))->v) =
        ((math_cos_angle16(((-(*(int *)((v0_0 + 0x30)))) + 0x14000))) *
         ((((struct o44_float *)(v0_0))->v)));
    (((struct o40_float *)(v0_0))->v) =
        ((math_sin_angle16(((-(*(int *)((v0_0 + 0x30)))) + 0x14000))) *
         ((((struct o44_float *)(v0_0))->v)));
    goto L_C0B91BA;
L_C0B9158:;
    v0_4 = (0xFFFFF8E4);
    if (((int)v0_1 >= (int)0xFFFFF8E4))
        goto L_C0B9160;
    v0_1 = (v0_4);
    goto L_C0B9160;
L_C0B90E0:;
    v0_4 = (0xFFFFF556);
    if (((int)v0_1 >= (int)0xFFFFF556))
        goto L_C0B90E8;
    v0_1 = (v0_4);
    goto L_C0B90E8;
L_C0B8FC8:;
    (((struct oEC_ushort *)(v0_0))->v) = 0x5A;
    (((struct oEE_ushort *)(v0_0))->v) = 0x19;
    (((struct oF0_ushort *)(v0_0))->v) = 0x28;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C0B8FE0;
}
