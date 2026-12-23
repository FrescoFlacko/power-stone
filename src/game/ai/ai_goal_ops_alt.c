/* AI goal/angle helpers and movement/pick opcodes (0c04fed8-0c050edc) */

struct o20_float {
    char p[0x20];
    float v;
};
struct o28_float {
    char p[0x28];
    float v;
};
struct o60_float {
    char p[0x60];
    float v;
};
struct o68_float {
    char p[0x68];
    float v;
};
int math_atan_angle16(float);
struct o2DC_int {
    char p[0x2DC];
    int v;
};
struct o2DC_uint {
    char p[0x2DC];
    unsigned int v;
};
struct o4C_short {
    char p[0x4C];
    short v;
};
struct o6C_int {
    char p[0x6C];
    int v;
};
int ai_clear_op_state(void);
int ai_calc_goal_angle(int, float);
int ai_calc_dist_to_goal_obj(int);
int ai_angle_to_pad_dir(int);
struct o24_float {
    char p[0x24];
    float v;
};
struct o2A_short {
    char p[0x2A];
    short v;
};
struct o2A_ushort {
    char p[0x2A];
    unsigned short v;
};
struct o270_float {
    char p[0x270];
    float v;
};
struct o278_float {
    char p[0x278];
    float v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};

int ai_calc_angle_to_goal_point(int a4);
int ai_calc_reverse_heading_angle(int a4);

int ai_calc_angle_to_goal_point(int a4)
{
    register int t0;
    register int t1;
    register float u0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;

    t0 = *(signed char *)0xC3673EE;
    u0 = (((struct o20_float *)(a4))->v);
    u1 =
        (((struct o60_float *)(((short)((short)(unsigned char)t0 * (short)0x254) + 0xC366F40)))->v);
    u2 = (((struct o28_float *)(a4))->v);
    u3 =
        (((struct o68_float *)(((short)((short)(unsigned char)t0 * (short)0x254) + 0xC366F40)))->v);
    u4 = (u1 - u0);
    if ((u1 - u0) == 0.0f) {
        u4 = (*(float *)0xC0501B4);
    }
    u0 = (u3 - u2);
    u0 = -u0;
    t0 = math_atan_angle16((u0 / u4));
    t1 = t0;
    if (0.0f > u4) {
        t1 = (t0 + 0x8000);
    }
    return (unsigned short)(t1 + 0x4000);
}

int ai_op1(int a4, float f4)
{
    int stk[3];

    register int R1;
    register int R2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_3 = a4;
    v0_6 = ai_calc_goal_angle(v0_3, f4);
    v0_7 = *(signed char *)0xC3673EE;
    v0_4 = (0x4C);
    v0_1 = (v0_3);
    v0_5 = (v0_6);
    v0_2 = (0xC3673EE);
    v0_0 = (0xC366F40);
    v0_3 = (((short)((short)(unsigned char)v0_7 * (short)0x254) + 0xC366F40));
    if (((int)(unsigned short)((v0_6 - ((((struct o4C_short *)((
                                              (short)((short)(unsigned char)v0_7 * (short)0x254) +
                                              0xC366F40)))
                                             ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C05021A;
    v0_5 = ((*(int *)((v0_3 + v0_4))));
L_C05021C:;
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir(v0_5));
    *(unsigned short *)(((int)stk + 4)) = (ai_angle_to_pad_dir((0x8000 + v0_5)));
    v0_3 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_3 + 0x2);
    *(unsigned short *)(((int)stk + 8)) = (*(short *)((((v0_3 + 0x2) - 2) + 0x0)));
    v0_4 =
        (*(signed char *)((
            ((((struct o6C_int *)((
                   (short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254) +
                   v0_0)))
                  ->v)) +
            0x1))) == 0;
    v0_5 = (0xC3673E8);
    v0_3 = (0xC3673EC);
    v0_6 = ((ai_calc_dist_to_goal_obj(v0_1)));
    if (v0_4)
        goto L_C0502F8;
    v0_9 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254)));
    v0_4 = ((unsigned char)v0_9);
    v0_8 = (0x254);
    v0_7 = (0x0);
    if (((unsigned char)v0_9 == 0))
        goto L_C05027A;
    if ((v0_4 == 1))
        goto L_C05028E;
    if ((v0_4 == 2))
        goto L_C0502F8;
L_C050312:;
    return v0_4;
L_C0502F8:;
    *(unsigned short *)((v0_3 + 0x0)) = 0x1;
    v0_1 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_5 + 0x0)));
    v0_4 = (v0_1);
    goto L_C050312;
L_C05028E:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    v0_5 = *(short *)(((int)stk + 8));
    v0_4 = (v0_5);
    v0_3 = (v0_5);
    v0_7 = ((short)v0_6);
    if (((int)v0_5 >= (int)((short)v0_6 - 20)))
        goto L_C0502AC;
    (((struct o2DC_uint *)(v0_1))->v) =
        (((((struct o2DC_int *)(v0_1))->v)) | (unsigned short)(*(short *)(((int)stk + 0))));
    v0_4 = (0x2DC);
    goto L_C050312;
L_C0502AC:;
    if (((int)v0_3 <= (int)(v0_7 + 0x14)))
        goto L_C0502C4;
    v0_0 = *(short *)(((int)stk + 4));
    (((struct o2DC_uint *)(v0_1))->v) = (((((struct o2DC_int *)(v0_1))->v)) | (unsigned short)v0_0);
    v0_4 = ((unsigned short)v0_0);
    goto L_C050312;
L_C0502C4:;
    v0_1 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050312;
L_C05027A:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    v0_4 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0))) +
         0x1);
    goto L_C05028E;
L_C05021A:;
    *(unsigned int *)((v0_3 + v0_4)) = v0_5;
    goto L_C05021C;
}

int ai_op76(int a4, int a5, int a6, int a7)
{
    int stk[3];

    register int R1;
    register int R2;
    register float F2;
    register float F3;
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
    register int v0_9;
    v0_2 = a4;
    v0_6 = a5;
    v0_7 = a6;
    v0_0 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_0 + 0x2);
    *(unsigned short *)(((int)stk + 8)) = (*(short *)((((v0_0 + 0x2) - 2) + 0x0)));
    v0_6 = ai_calc_angle_to_goal_point(v0_2);
    v0_7 = *(signed char *)0xC3673EE;
    v0_4 = (0x4C);
    v0_5 = (0xC3673E8);
    v0_8 = (v0_6);
    v0_3 = (v0_2);
    v0_1 = (0xC3673EE);
    v0_0 = (0xC366F40);
    v0_2 = (((short)((short)(unsigned char)v0_7 * (short)0x254) + 0xC366F40));
    if (((int)(unsigned short)((v0_6 - ((((struct o4C_short *)((
                                              (short)((short)(unsigned char)v0_7 * (short)0x254) +
                                              0xC366F40)))
                                             ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C050372;
    v0_8 = ((*(int *)((v0_2 + v0_4))));
L_C050374:;
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir(v0_8));
    *(unsigned short *)(((int)stk + 4)) = (ai_angle_to_pad_dir((0x8000 + v0_8)));
    v0_4 =
        (*(signed char *)((
            ((((struct o6C_int *)((
                   (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) +
                   v0_0)))
                  ->v)) +
            0x1))) == 0;
    v0_2 = (0xC3673EC);
    v0_6 = ((ai_calc_dist_to_goal_obj(v0_3)));
    if (v0_4)
        goto L_C05044E;
    v0_9 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254)));
    v0_4 = ((unsigned char)v0_9);
    v0_8 = (0x254);
    v0_7 = (0x0);
    if (((unsigned char)v0_9 == 0))
        goto L_C0503E4;
    if ((v0_4 == 1))
        goto L_C0503F8;
    if ((v0_4 == 2))
        goto L_C05044E;
L_C050468:;
    return v0_4;
L_C05044E:;
    *(unsigned short *)((v0_2 + 0x0)) = 0x1;
    v0_2 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_5 + 0x0)));
    v0_4 = (v0_2);
    goto L_C050468;
L_C0503F8:;
    *(unsigned short *)((v0_2 + 0x0)) = v0_7;
    v0_2 = (((short)v0_6 + 0xA));
    if (((int)((short)v0_6 - 10) <= 0))
        goto L_C050412;
    (((struct o2DC_uint *)(v0_3))->v) =
        (((((struct o2DC_int *)(v0_3))->v)) | (unsigned short)(*(short *)(((int)stk + 0))));
L_C050412:;
    if (((int)v0_2 >= 0))
        goto L_C050426;
    (((struct o2DC_uint *)(v0_3))->v) =
        (((((struct o2DC_int *)(v0_3))->v)) | (unsigned short)(*(short *)(((int)stk + 4))));
L_C050426:;
    v0_2 = *(short *)(((int)stk + 8));
    v0_4 = (0x24);
    FPUL_ = (v0_2);
    if (((float)v0_2 > ((((struct o24_float *)(v0_3))->v))))
        goto L_C050468;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050468;
L_C0503E4:;
    *(unsigned short *)((v0_2 + 0x0)) = v0_7;
    v0_4 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0))) +
         0x1);
    goto L_C0503F8;
L_C050372:;
    *(unsigned int *)((v0_2 + v0_4)) = v0_8;
    goto L_C050374;
}

int ai_op51(int a4, float f4)
{
    int stk[1];

    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_10;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_3 = a4;
    v0_0 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_0 + 0x2);
    v0_0 = *(short *)((((v0_0 + 0x2) - 2) + 0x0));
    v0_8 = ai_calc_goal_angle(v0_3, f4);
    v0_9 = *(signed char *)0xC3673EE;
    v0_2 = (0x4C);
    v0_4 = (v0_3);
    v0_6 = (v0_0);
    v0_7 = (v0_8);
    v0_1 = (0xC3673EE);
    v0_0 = (0xC366F40);
    v0_3 = (((short)((short)(unsigned char)v0_9 * (short)0x254) + 0xC366F40));
    v0_5 = (0xC3673E8);
    if (((int)(unsigned short)((v0_8 - ((((struct o4C_short *)((
                                              (short)((short)(unsigned char)v0_9 * (short)0x254) +
                                              0xC366F40)))
                                             ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C0504CA;
    v0_7 = ((*(int *)((v0_3 + v0_2))));
L_C0504CC:;
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir(v0_7));
    v0_2 =
        (*(signed char *)((
            ((((struct o6C_int *)((
                   (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) +
                   v0_0)))
                  ->v)) +
            0x1))) != 0;
    v0_3 = (0xC3673EC);
    v0_9 = (0x1);
    v0_8 = ((ai_angle_to_pad_dir((0x8000 + v0_7))));
    if (!(v0_2))
        goto L_C050608;
    v0_7 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254)));
    v0_2 = ((unsigned char)v0_7);
    v0_10 = (0x0);
    if (((unsigned char)v0_7 == 0))
        goto L_C05053C;
    if ((v0_2 == 1))
        goto L_C0505AA;
    if ((v0_2 == 2))
        goto L_C050608;
    goto L_C050620;
L_C050608:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_9;
    v0_2 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_5 + 0x0)));
    v0_2 = (v0_2);
L_C050620:;
    return v0_2;
L_C0505AA:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_10;
    if ((((((struct o2A_short *)((
                (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) +
                v0_0)))
               ->v)) == 0))
        goto L_C0505D0;
    v0_2 = (0x2DC);
    v0_3 = ((((((struct o2DC_int *)(v0_4))->v)) | (unsigned short)(*(short *)(((int)stk + 0)))));
L_C0505D8:;
    *(unsigned int *)((v0_4 + v0_2)) = v0_3;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    v0_3 = *(short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_3 - 1);
    v0_2 = ((unsigned short)(v0_3 - 1));
    v0_4 = (0x254);
    if (((unsigned short)(v0_3 - 1) != 0))
        goto L_C050620;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)v0_4) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)v0_4) + v0_0) + 0x0))) +
         0x1);
    goto L_C050620;
L_C0505D0:;
    v0_2 = (0x2DC);
    v0_3 = ((((((struct o2DC_int *)(v0_4))->v)) | (unsigned short)v0_8));
    goto L_C0505D8;
L_C05053C:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_10;
    if (((short)v0_6 != 0))
        goto L_C050546;
    v0_6 = (v0_9);
L_C050546:;
    v0_7 = ((short)v0_6);
    if (((int)(short)v0_6 <= 0))
        goto L_C050574;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = v0_6;
    (((struct o2A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0)))
         ->v) = v0_9;
L_C050596:;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C0505AA;
L_C050574:;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = (-v0_7);
    (((struct o2A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0)))
         ->v) = v0_10;
    goto L_C050596;
L_C0504CA:;
    *(unsigned int *)((v0_3 + v0_2)) = v0_7;
    goto L_C0504CC;
}

int ai_op5(int a4, float f4)
{

    register int R1;
    register int R2;
    register int R3;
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
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_3 = a4;
    v0_6 = ai_calc_goal_angle(v0_3, f4);
    v0_7 = *(signed char *)0xC3673EE;
    v0_2 = (0x4C);
    v0_4 = (v0_3);
    v0_5 = (v0_6);
    v0_1 = (0xC3673EE);
    v0_0 = (0xC366F40);
    v0_3 = (((short)((short)(unsigned char)v0_7 * (short)0x254) + 0xC366F40));
    if (((int)(unsigned short)((v0_6 - ((((struct o4C_short *)((
                                              (short)((short)(unsigned char)v0_7 * (short)0x254) +
                                              0xC366F40)))
                                             ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C050688;
    v0_5 = ((*(int *)((v0_3 + v0_2))));
L_C05068A:;
    v0_2 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_2 + 0x2);
    v0_8 = ai_angle_to_pad_dir(
        ((int)(((float)(*(short *)((((v0_2 + 0x2) - 2) + 0x0))) * 65536.0f) / 360.0f) + v0_5));
    v0_6 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254)));
    v0_2 = ((unsigned char)v0_6);
    v0_5 = (0xC3673E8);
    v0_3 = (0xC3673EC);
    v0_7 = (0x0);
    v0_9 = ((unsigned short)v0_8);
    v0_8 = (0x1);
    if (((unsigned char)v0_6 == 0))
        goto L_C0506E4;
    if ((v0_2 == 1))
        goto L_C0506FE;
    if ((v0_2 == 2))
        goto L_C05071E;
    if ((v0_2 == 3))
        goto L_C05072A;
    if ((v0_2 == 4))
        goto L_C050744;
    if ((v0_2 == 5))
        goto L_C050762;
L_C05077A:;
    return v0_2;
L_C050762:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    v0_2 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_5 + 0x0)));
    v0_2 = (v0_2);
    goto L_C05077A;
L_C050744:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    (((struct o2DC_uint *)(v0_4))->v) = (((((struct o2DC_int *)(v0_4))->v)) | v0_9);
    v0_2 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050762;
L_C05072A:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
L_C05072C:;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C05077A;
L_C05071E:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    (((struct o2DC_uint *)(v0_4))->v) = (((((struct o2DC_int *)(v0_4))->v)) | v0_9);
    v0_2 = (0x2DC);
    goto L_C05072C;
L_C0506FE:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    v0_3 = *(short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_3 - 1);
    v0_2 = ((unsigned short)(v0_3 - 1));
    if (((unsigned short)(v0_3 - 1) != 0))
        goto L_C05077A;
    goto L_C05072C;
L_C0506E4:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_7;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = v0_8;
    v0_2 = (v0_8);
    goto L_C05072C;
L_C050688:;
    *(unsigned int *)((v0_3 + v0_2)) = v0_5;
    goto L_C05068A;
}

int ai_calc_reverse_heading_angle(int a4)
{
    register float u0;
    register float u1;
    register float u3;
    register int t5;
    register int t7;

    u0 = (((struct o270_float *)(a4))->v);
    u1 = (((struct o278_float *)(a4))->v);
    u3 = (-u0);
    if ((-u0) == 0.0f) {
        u3 = 9.99999997e-07f;
    }
    t5 = math_atan_angle16(((-(-u1)) / u3));
    t7 = t5;
    if (0.0f > u3) {
        t7 = (t5 + 0x8000);
    }
    return (unsigned short)(t7 + 0x4000);
}

int ai_op86(int a4, int a5, int a6, int a7)
{

    register int R1;
    register int R2;
    register int R8;
    register int R11;
    register float F3;
    register float F6;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    v0_3 = a4;
    v0_4 = a5;
    v0_5 = a6;
    v0_0 = a7;
    v0_5 = ai_calc_reverse_heading_angle(v0_3);
    v0_8 = *(signed char *)((
        0xC366F40 + (short)((short)(unsigned char)(*(signed char *)0xC3673EE) * (short)0x254)));
    v0_6 = ((unsigned char)v0_8);
    v0_1 = (v0_3);
    v0_0 = (0xC366F40);
    v0_2 = (0xC3673EE);
    v0_7 = (0x254);
    v0_3 = (0xC3673EC);
    v0_4 = (0x0);
    v0_5 = ((ai_angle_to_pad_dir(v0_5)));
    if (((unsigned char)v0_8 == 0))
        goto L_C050A96;
    if ((v0_6 == 1))
        goto L_C050ABA;
    if ((v0_6 == 2))
        goto L_C050AE4;
    if ((v0_6 == 3))
        goto L_C050B34;
L_C050B50:;
    return v0_6;
L_C050B34:;
    *(unsigned short *)((v0_3 + 0x0)) = 0x1;
    ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)0xC3673E8);
    v0_6 = (0xC3673E8);
    goto L_C050B50;
L_C050AE4:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_4;
L_C050AE6:;
    (((struct o2DC_uint *)(v0_1))->v) = (((((struct o2DC_int *)(v0_1))->v)) | 0x600);
    v0_1 = *(signed char *)((v0_2 + 0x0));
    v0_2 = *(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        (v0_2 + 0x1);
    v0_6 = ((v0_2 + 0x1));
    goto L_C050B50;
L_C050ABA:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_4;
    (((struct o2DC_uint *)(v0_1))->v) = (((((struct o2DC_int *)(v0_1))->v)) | (unsigned short)v0_5);
    v0_4 = *(signed char *)((v0_2 + 0x0));
    v0_3 = *(short *)((((short)((short)(unsigned char)v0_4 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_4 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_3 - 1);
    v0_6 = ((unsigned short)(v0_3 - 1));
    if (((unsigned short)(v0_3 - 1) == 0))
        goto L_C050AE6;
    goto L_C050B50;
L_C050A96:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)v0_7) + v0_0) +
        0x1C)) = 0x2;
    v0_6 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_6 * (short)v0_7) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_6 * (short)v0_7) + v0_0) + 0x0))) +
         0x1);
    goto L_C050ABA;
}

int ai_op3(int a4, int a5, int a6, int a7)
{
    int stk[2];

    register int R1;
    register int R2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    v0_2 = a4;
    v0_4 = a5;
    v0_3 = a6;
    v0_6 = a7;
    v0_0 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_0 + 0x2);
    v0_0 = *(short *)((((v0_0 + 0x2) - 2) + 0x0));
    v0_1 = ai_calc_angle_to_goal_point(v0_2);
    *(unsigned short *)(((int)stk + 4)) = (ai_angle_to_pad_dir(v0_1));
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir((0x8000 + v0_1)));
    v0_8 = *(signed char *)((
        0xC366F40 + (short)((short)(unsigned char)(*(signed char *)0xC3673EE) * (short)0x254)));
    v0_4 = ((unsigned char)v0_8);
    v0_6 = (0xC3673E8);
    v0_5 = (v0_2);
    v0_7 = (v0_0);
    v0_1 = (0xC3673EE);
    v0_0 = (0xC366F40);
    v0_2 = (0x0);
    v0_3 = (0xC3673EC);
    if (((unsigned char)v0_8 == 0))
        goto L_C050BBA;
    if ((v0_4 == 1))
        goto L_C050C2A;
    if ((v0_4 != 2))
        goto L_C050BB6;
    *(unsigned short *)((v0_3 + 0x0)) = v0_2;
    v0_2 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_6 + 0x0)));
    v0_4 = (v0_2);
L_C050CCE:;
    return v0_4;
L_C050BB6:;
    goto L_C050CCE;
L_C050C2A:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_2;
    (((struct o2DC_uint *)(v0_5))->v) = (((((struct o2DC_int *)(v0_5))->v)) | 0x4);
    if ((((((struct o2A_short *)((
                (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) +
                v0_0)))
               ->v)) == 0))
        goto L_C050C7C;
    (((struct o2DC_uint *)(v0_5))->v) =
        (((((struct o2DC_int *)(v0_5))->v)) | (unsigned short)(*(short *)(((int)stk + 4))));
L_C050C88:;
    v0_3 = *(signed char *)((v0_1 + 0x0));
    v0_2 = *(short *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_2 - 1);
    v0_4 = ((unsigned short)(v0_2 - 1));
    v0_3 = (0x254);
    if (((unsigned short)(v0_2 - 1) != 0))
        goto L_C050CCE;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)v0_3) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)v0_3) + v0_0) + 0x0))) +
         0x1);
    goto L_C050CCE;
L_C050C7C:;
    (((struct o2DC_uint *)(v0_5))->v) =
        (((((struct o2DC_int *)(v0_5))->v)) | (unsigned short)(*(short *)(((int)stk + 0))));
    goto L_C050C88;
L_C050BBA:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_2;
    v0_6 = (0x1);
    if (((short)v0_7 != 0))
        goto L_C050BC6;
    v0_7 = (v0_6);
L_C050BC6:;
    v0_4 = ((short)v0_7);
    if (((int)(short)v0_7 <= 0))
        goto L_C050BF4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = v0_7;
    (((struct o2A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0)))
         ->v) = v0_6;
L_C050C16:;
    v0_4 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_4 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_4 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050C2A;
L_C050BF4:;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = (-v0_4);
    (((struct o2A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0)))
         ->v) = v0_2;
    goto L_C050C16;
}

int ai_op83(int a4, float f4)
{

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_1 = a4;
    v0_0 = ai_calc_goal_angle(v0_1, f4);
    v0_9 = ai_angle_to_pad_dir(v0_0);
    v0_8 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_8 + 0x2);
    v0_7 = *(signed char *)((
        0xC366F40 + (short)((short)(unsigned char)(*(signed char *)0xC3673EE) * (short)0x254)));
    v0_3 = ((unsigned char)v0_7);
    v0_4 = (0xC3673E8);
    v0_0 = (0xC366F40);
    v0_2 = (0xC3673EE);
    v0_5 = (v0_1);
    v0_1 = (0xC3673EC);
    v0_6 = (0x0);
    v0_8 = ((*(short *)((((v0_8 + 0x2) - 2) + 0x0))));
    v0_9 = (v0_9);
    if (((unsigned char)v0_7 == 0))
        goto L_C050DFE;
    if ((v0_3 == 1))
        goto L_C050E1C;
    if ((v0_3 == 2))
        goto L_C050E2A;
    if ((v0_3 == 3))
        goto L_C050E3C;
    if ((v0_3 == 4))
        goto L_C050E56;
L_C050E70:;
    return v0_3;
L_C050E56:;
    *(unsigned short *)((v0_1 + 0x0)) = 0x1;
    v0_1 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_4 + 0x0)));
    v0_3 = (v0_1);
    goto L_C050E70;
L_C050E3C:;
    *(unsigned short *)((v0_1 + 0x0)) = v0_6;
L_C050E3E:;
    v0_1 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050E70;
L_C050E2A:;
    *(unsigned short *)((v0_1 + 0x0)) = v0_6;
    (((struct o2DC_uint *)(v0_5))->v) =
        (((((struct o2DC_int *)(v0_5))->v)) | ((unsigned short)v0_8 | (unsigned short)v0_9));
    v0_3 = (0x2DC);
    goto L_C050E3E;
L_C050E1C:;
    *(unsigned short *)((v0_1 + 0x0)) = v0_6;
    (((struct o2DC_uint *)(v0_5))->v) = (((((struct o2DC_int *)(v0_5))->v)) | (unsigned short)v0_8);
    v0_3 = (0x2DC);
    goto L_C050E3E;
L_C050DFE:;
    *(unsigned short *)((v0_1 + 0x0)) = v0_6;
    v0_3 = (0x2E0);
    if ((((((struct o2E0_int *)(v0_5))->v)) != 0))
        goto L_C050E70;
    v0_3 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C050E1C;
}
