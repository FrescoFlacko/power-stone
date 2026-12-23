/* model matrix building from euler angles and scale (0c099c08-0c09a808) */

/* named globals (symbols.txt) */
extern char g_model_scale_tab[];
int nlRotateAX(int);
int nlRotateAY(int);
int nlRotateAZ(int);
int nlTranslateV(int);
int nlScaleV(int);
struct o18_float {
    char p[0x18];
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
struct o54_int {
    char p[0x54];
    int v;
};
struct o58_float {
    char p[0x58];
    float v;
};
struct o58_int {
    char p[0x58];
    int v;
};
struct o5C_int {
    char p[0x5C];
    int v;
};
struct o723B_uchar {
    char p[0x723B];
    unsigned char v;
};
struct o723C_short {
    char p[0x723C];
    short v;
};
int math_vec3_mul_xyz(int, float, float, float);
float math_vec3_length(int);
int pl_aim_joint_at_target(int);
int nlStoreMatrix(int);
int nlLoadMatrix(int, int, int, int, float, float, float);
int nlSelectMatrixStack(int);
int _quick_odd_mvn(int, int, int, int, float, float, float);
int nlCalcVector(int, int);
int nlScale(float, float, float);
int nlUnitMatrix(void);
struct o723C_ushort {
    char p[0x723C];
    unsigned short v;
};
int pl_motion_length(int);

int draw_set_euler_rotation(int a4, int a5);
int draw_apply_transform(int a4, int a5, int a6);

int draw_set_euler_rotation(int a4, int a5)
{
    nlTranslateV(a5);
    nlRotateAZ((*(int *)((a4 + 0x8))));
    nlRotateAY((*(int *)((a4 + 0x4))));
    return nlRotateAX((*(int *)((a4 + 0x0))));
}

int draw_apply_transform(int a4, int a5, int a6)
{
    nlTranslateV(a5);
    nlRotateAZ((*(int *)((a4 + 0x8))));
    nlRotateAY((*(int *)((a4 + 0x4))));
    nlRotateAX((*(int *)((a4 + 0x0))));
    return nlScaleV(a6);
}

float pl_build_model_matrix(int a4)
{
    int stk[34];

    register int R1;
    register int R2;
    register int R3;
    register int R6;
    register int R7;
    register float F0;
    register float F3;
    register float F4;
    register float F5;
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
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    v0_5 = a4;
    nlSelectMatrixStack(0x1);
    nlUnitMatrix();
    draw_set_euler_rotation((v0_5 + 0x2C), (v0_5 + 0x20));
    nlScale(((((struct o50_float *)(v0_5))->v)), ((((struct o54_float *)(v0_5))->v)),
            ((((struct o58_float *)(v0_5))->v)));
    nlStoreMatrix((v0_5 + 0x6C));
    nlTranslateV((0x7110 + v0_5));
    v0_6 = (0x71B4);
    v0_0 = (0xC0E2020);
    v0_0 = (0xC0E2140);
    v0_0 = (0x0);
    v0_1 = (0xC0E0AE0);
    v0_1 = (v0_5);
    if (((*(signed char *)((v0_5 + 0x71B4))) == 0))
        goto L_C099D12;
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((((int)stk + 0) + 0x2C)) = *(struct mv3 *)((0x711C + v0_1));
    }
    v0_2 = *(int *)((v0_1 + 0x1C));
    w0_0 = *(float *)(((((*(signed char *)(((0x71F1 + v0_2) + 0x0))) << 2) +
                        (0xC150C60 + (((*(signed char *)((v0_2 + 0x4))) << 2) << 1))) +
                       0x0));
    w0_1 = *(float *)(((((*(signed char *)(((0x71F1 + v0_1) + 0x0))) << 2) +
                        (0xC150C60 + (((*(signed char *)((v0_1 + 0x4))) << 2) << 1))) +
                       0x0));
    math_vec3_mul_xyz((((int)stk + 0) + 0x2C), (w0_0 / w0_1), (w0_0 / w0_1), (w0_0 / w0_1));
    v0_4 = ((((int)stk + 0) + 0x2C));
L_C099D16:;
    draw_set_euler_rotation((0x7134 + v0_1), v0_4);
    v0_2 = nlStoreMatrix((((int)stk + 0) + 0x44));
    *(unsigned int *)(((((int)stk + 0) + 0x38) + 0x0)) = v0_0;
    *(unsigned int *)(((int)stk + 12)) = 0xC150C60;
    v0_6 = (v0_2);
    v0_2 = ((((int)stk + 0) + 0x38));
    v0_3 = (((((int)stk + 0) + 0x38) + 0x4));
L_C09A24C:;
    if (((int)(*(int *)((v0_2 + 0x0))) >= (int)0x5))
        goto L_C09A258;
    v0_7 = *(int *)((0xC150B60 + ((*(int *)((v0_2 + 0x0))) << 2)));
    v0_6 = (v0_7);
    v0_5 = (v0_7);
    if ((v0_7 == 0))
        goto L_C099D94;
    if ((v0_6 == 1))
        goto L_C099DB6;
    if ((v0_6 == 2))
        goto L_C099DDA;
    if ((v0_6 == 3))
        goto L_C099DFE;
    if (!((v0_6 == 4)))
        goto L_C099E48;
    *(unsigned int *)(((int)stk + 0)) =
        (((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x6340 + v0_1)) +
         (short)((short)(*(signed char *)((v0_1 + 0x710C))) * (short)0xB0));
    goto L_C099E44;
L_C099E48:;
    *(unsigned int *)((v0_3 + 0x0)) = v0_0;
    *(unsigned int *)(((int)stk + 8)) = (((v0_5 == 0)) ? 1 : 0);
    v0_6 = ((((v0_5 == 0)) ? 1 : 0));
L_C09A23A:;
    if (((int)(*(int *)((v0_3 + 0x0))) >= (int)(*(int *)(((int)stk + 16)))))
        goto L_C09A246;
    if (!(((*(int *)(((int)stk + 8))) != 0)))
        goto L_C099FDA;
    if (((*(int *)((v0_3 + 0x0))) == 4))
        goto L_C099E66;
    goto L_C099FDA;
L_C099FDA:;
    v0_6 = (0x41);
    if (!(((*(signed char *)(((*(int *)(((int)stk + 0))) + 0x41))) == 0)))
        goto L_C09A22C;
    v0_5 = *(signed char *)((0x42 + (*(int *)(((int)stk + 0)))));
    v0_6 = (v0_5);
    if ((v0_5 == 0))
        goto L_C09A006;
    if ((v0_6 == 1))
        goto L_C09A02C;
    if ((v0_6 == 2))
        goto L_C09A052;
    if ((v0_6 == 3))
        goto L_C09A078;
    if ((v0_6 == 4))
        goto L_C09A0BC;
    v0_5 = ((((int)stk + 0) + 0x44));
    goto L_C09A0E6;
L_C09A22C:;
    *(unsigned int *)(((int)stk + 0)) = ((*(int *)(((int)stk + 0))) + 0xB0);
    *(unsigned int *)((v0_3 + 0x0)) = ((*(int *)((v0_3 + 0x0))) + 0x1);
    goto L_C09A23A;
L_C09A0E6:;
    nlLoadMatrix(v0_5, v0_4, R6, R7, F4, F5, F6);
    if (!(((*(signed char *)((v0_1 + 0x4))) == 3)))
        goto L_C09A218;
    v0_6 = (0x71F1);
    if (((*(signed char *)((v0_1 + 0x71F1))) != 0))
        goto L_C09A102;
    goto L_C09A218;
L_C09A218:;
    draw_apply_transform(((*(int *)(((int)stk + 0))) + 0x54), ((*(int *)(((int)stk + 0))) + 0x98),
                 ((*(int *)(((int)stk + 0))) + 0x6C));
L_C09A228:;
    v0_6 = ((nlStoreMatrix((*(int *)(((int)stk + 0))))));
    goto L_C09A22C;
L_C09A102:;
    *(float *)(((int)stk + 4)) = ((((struct o18_float *)((((*(signed char *)((v0_1 + v0_6))) << 2) +
                                                          (*(int *)(((int)stk + 12))))))
                                       ->v));
    nlTranslateV(((*(int *)(((int)stk + 0))) + 0x98));
    *(float *)(((int)stk + 32)) = 1.0f;
    *(float *)(((int)stk + 36)) = 0.0f;
    *(float *)(((int)stk + 40)) = 0.0f;
    nlCalcVector((((int)stk + 0) + 0x20), (((int)stk + 0) + 0x14));
    w0_3 = math_vec3_length((((int)stk + 0) + 0x14));
    w0_0 = (9.99999997e-07f);
    w0_1 = (w0_3);
    w0_2 = (0.0f);
    if ((w0_3 != 0.0f))
        goto L_C09A14C;
    w0_1 = (w0_0);
L_C09A14C:;
    w0_3 = *(float *)(((int)stk + 4));
    *(float *)(((int)stk + 32)) = w0_2;
    *(float *)(((int)stk + 36)) = 1.0f;
    *(float *)(((int)stk + 40)) = w0_2;
    nlCalcVector((((int)stk + 0) + 0x20), (((int)stk + 0) + 0x14));
    w0_4 = math_vec3_length((((int)stk + 0) + 0x14));
    w0_1 = ((w0_3 / w0_1));
    w0_3 = (w0_4);
    if ((w0_4 != 0.0f))
        goto L_C09A180;
    w0_3 = (w0_0);
L_C09A180:;
    w0_4 = *(float *)(((int)stk + 4));
    *(float *)(((int)stk + 32)) = w0_2;
    *(float *)(((int)stk + 36)) = w0_2;
    *(float *)(((int)stk + 40)) = 1.0f;
    nlCalcVector((((int)stk + 0) + 0x20), (((int)stk + 0) + 0x14));
    w0_2 = math_vec3_length((((int)stk + 0) + 0x14));
    w0_3 = ((w0_4 / w0_3));
    F6 = (w0_2);
    if ((w0_2 != 0.0f))
        goto L_C09A1B4;
    F6 = (w0_0);
L_C09A1B4:;
    nlScale(w0_1, w0_3, ((*(float *)(((int)stk + 4))) / F6));
    nlRotateAZ(((((struct o5C_int *)((*(int *)(((int)stk + 0)))))->v)));
    nlRotateAY(((((struct o58_int *)((*(int *)(((int)stk + 0)))))->v)));
    nlRotateAX(((((struct o54_int *)((*(int *)(((int)stk + 0)))))->v)));
    nlScaleV(((*(int *)(((int)stk + 0))) + 0x6C));
    goto L_C09A228;
L_C09A0BC:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x6340 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C09A0E6;
L_C09A078:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x5580 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C09A0E6;
L_C09A052:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x47C0 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C09A0E6;
L_C09A02C:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x14A0) + (0x1E80 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C09A0E6;
L_C09A006:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0xDC0) + (0x300 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C09A0E6;
L_C099E66:;
    if (((*(signed char *)((v0_1 + 0x723B))) != 0))
        goto L_C099E9C;
    v0_6 = ((pl_aim_joint_at_target(v0_1)));
    goto L_C09A22C;
L_C099E9C:;
    if (!(((*(signed char *)(((*(int *)(((int)stk + 0))) + 0x41))) == 0)))
        goto L_C099FB8;
    v0_5 = *(signed char *)((0x42 + (*(int *)(((int)stk + 0)))));
    v0_6 = (v0_5);
    if ((v0_5 == 0))
        goto L_C099EC8;
    if ((v0_6 == 1))
        goto L_C099EEE;
    if ((v0_6 == 2))
        goto L_C099F14;
    if ((v0_6 == 3))
        goto L_C099F3A;
    if ((v0_6 == 4))
        goto L_C099F60;
    v0_5 = ((((int)stk + 0) + 0x44));
    goto L_C099F9E;
L_C099FB8:;
    v0_6 = (0x723C);
    if (((int)((((struct o723C_short *)(v0_1))->v)) > 0))
        goto L_C099FC4;
    goto L_C09A22C;
L_C099FC4:;
    *(unsigned short *)((v0_1 + v0_6)) = ((*(short *)((v0_1 + v0_6))) - 1);
    if (((int)(*(short *)((v0_1 + v0_6))) <= 0))
        goto L_C099FD4;
    goto L_C09A22C;
L_C099FD4:;
    (((struct o723B_uchar *)(v0_1))->v) = v0_0;
    v0_6 = (0x723B);
    goto L_C09A22C;
L_C099F9E:;
    nlLoadMatrix(v0_5, v0_4, R6, R7, F4, F5, F6);
    draw_apply_transform(((*(int *)(((int)stk + 0))) + 0x54), ((*(int *)(((int)stk + 0))) + 0x98),
                 ((*(int *)(((int)stk + 0))) + 0x6C));
    nlStoreMatrix((*(int *)(((int)stk + 0))));
    goto L_C099FB8;
L_C099F60:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x6340 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C099F9E;
L_C099F3A:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x5580 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C099F9E;
L_C099F14:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x47C0 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C099F9E;
L_C099EEE:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x14A0) + (0x1E80 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C099F9E;
L_C099EC8:;
    v0_5 =
        ((((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0xDC0) + (0x300 + v0_1)) +
          (short)((short)(*(signed char *)(((*(int *)(((int)stk + 0))) + 0x43))) * (short)0xB0)));
    goto L_C099F9E;
L_C09A246:;
    *(unsigned int *)((v0_2 + 0x0)) = ((*(int *)((v0_2 + 0x0))) + 0x1);
    goto L_C09A24C;
L_C099E44:;
    *(unsigned int *)(((int)stk + 16)) = 0x1;
    v0_4 = (0x1);
    goto L_C099E48;
L_C099DFE:;
    *(unsigned int *)(((int)stk + 0)) =
        (((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x5580 + v0_1)) +
         (short)((short)(*(signed char *)((v0_1 + 0x710B))) * (short)0xB0));
    goto L_C099E44;
L_C099DDA:;
    *(unsigned int *)(((int)stk + 0)) =
        (((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) + (0x47C0 + v0_1)) +
         (short)((short)(*(signed char *)((v0_1 + 0x710A))) * (short)0xB0));
    goto L_C099E44;
L_C099DB6:;
    v0_4 = *(signed char *)((v0_1 + 0x71F1));
    *(unsigned int *)(((int)stk + 0)) =
        ((short)((short)(signed char)v0_4 * (short)0x14A0) + (0x1E80 + v0_1));
    v0_4 = (((signed char)v0_4 + (0x7102 + v0_1)));
L_C099DD4:;
    *(unsigned int *)(((int)stk + 16)) = (*(signed char *)((v0_4 + 0x0)));
    goto L_C099E48;
L_C099D94:;
    v0_4 = *(signed char *)((v0_1 + 0x71F1));
    *(unsigned int *)(((int)stk + 0)) =
        ((short)((short)(signed char)v0_4 * (short)0xDC0) + (0x300 + v0_1));
    v0_4 = (((signed char)v0_4 + (0x7100 + v0_1)));
    goto L_C099DD4;
L_C09A258:;
    return F0;
L_C099D12:;
    v0_4 = ((0x711C + v0_1));
    goto L_C099D16;
}

int pl_timer_disable(int a4)
{
    (((struct o723B_uchar *)(a4))->v) = 0x0;
    return 0x723B;
}

int pl_timer_arm_forever(int a4)
{
    (((struct o723B_uchar *)(a4))->v) = 0x1;
    (((struct o723C_ushort *)(a4))->v) = 0xFFFFFFFF;
    return 0x723C;
}

int pl_timer_arm_motion_end(int a4, int a5)
{
    int stk[1];

    *(unsigned short *)(((int)stk + 0)) = a5;
    (((struct o723B_uchar *)(a4))->v) = 0x1;
    (((struct o723C_ushort *)(a4))->v) = ((pl_motion_length(a4)) - (*(short *)(((int)stk + 0))));
    return 0x723C;
}
