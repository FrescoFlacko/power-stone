/* AI goal/angle helpers and movement/pick opcodes (0c04fed8-0c050edc) */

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
int ai_calc_gap_to_target(int);
int ai_clear_op_state(void);
int ai_calc_goal_angle(int, int, float);
int ai_calc_dist_to_goal_obj(int);
int ai_angle_to_pad_dir(int);

int ai_op4(int a4, int a5, float f4)
{
    int stk[5];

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
    v0_6 = a4;
    v0_5 = a5;
    v0_3 = ai_calc_goal_angle(v0_6, v0_5, f4);
    v0_4 = (0x4C);
    v0_5 = (v0_3);
    v0_2 = (v0_6);
    v0_0 = (0xC366F40);
    v0_1 = (0xC3673EE);
    if (((int)(unsigned short)((v0_3 -
                                ((((struct o4C_short *)((
                                       (short)((short)(unsigned char)(*(signed char *)0xC3673EE) *
                                               (short)0x254) +
                                       0xC366F40)))
                                      ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C0507F6;
    v0_5 = ((*(int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        v0_4))));
L_C050806:;
    *(unsigned short *)(((int)stk + 8)) = (ai_angle_to_pad_dir(v0_5));
    *(unsigned short *)(((int)stk + 12)) = (ai_angle_to_pad_dir((0x8000 + v0_5)));
    v0_3 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_3 + 0x2);
    *(unsigned short *)(((int)stk + 16)) = (*(short *)((((v0_3 + 0x2) - 2) + 0x0)));
    v0_4 =
        (*(signed char *)((
            ((((struct o6C_int *)((
                   (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) +
                   v0_0)))
                  ->v)) +
            0x1))) != 0;
    v0_6 = (0x254);
    v0_5 = ((ai_calc_dist_to_goal_obj(v0_2)));
    v0_3 = (0xC3673EC);
    if (v0_4)
        goto L_C050872;
    v0_4 = (((struct o6C_int *)((
                 (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)v0_6) +
                 v0_0)))
                ->v);
    v0_6 = (v0_4);
    if (!(((*(signed char *)((v0_4 + 0x0))) != 0)))
        goto L_C0509E0;
    if (((*(signed char *)((v0_6 + 0x4))) == 5))
        goto L_C050866;
    goto L_C0509E0;
L_C0509E0:;
    *(unsigned short *)((v0_3 + 0x0)) = 0x1;
    ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)0xC3673E8);
    v0_4 = (0xC3673E8);
L_C0509FC:;
    return v0_4;
L_C050866:;
    if (((*(signed char *)((v0_6 + 0x30D))) == 0))
        goto L_C050872;
    goto L_C0509E0;
L_C050872:;
    v0_6 = *(short *)(((int)stk + 16));
    *(unsigned int *)(((int)stk + 0)) = (unsigned short)(*(short *)(((int)stk + 8)));
    *(unsigned int *)(((int)stk + 4)) = (unsigned short)(*(short *)(((int)stk + 12)));
    v0_7 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254)));
    v0_4 = ((unsigned char)v0_7);
    v0_6 = (v0_6);
    v0_5 = ((short)v0_5);
    v0_8 = (0x0);
    if (((unsigned char)v0_7 == 0))
        goto L_C0508D4;
    if ((v0_4 == 1))
        goto L_C05092C;
    if ((v0_4 == 2))
        goto L_C05094C;
    if ((v0_4 == 3))
        goto L_C05096A;
    if ((v0_4 == 4))
        goto L_C05096E;
    if ((v0_4 != 5))
        goto L_C0508B2;
    goto L_C0509E0;
L_C0508B2:;
    goto L_C0509FC;
L_C05096E:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    if (((int)v0_6 >= (int)(v0_5 - 20)))
        goto L_C050980;
    v0_4 = (0x2DC);
    v0_6 = ((*(int *)(((int)stk + 0))));
L_C05098E:;
    *(unsigned int *)((v0_2 + v0_4)) = ((*(int *)((v0_2 + v0_4))) | v0_6);
    goto L_C0509FC;
L_C050980:;
    if (((int)v0_6 <= (int)(v0_5 + 0x14)))
        goto L_C050996;
    v0_4 = (0x2DC);
    v0_6 = ((*(int *)(((int)stk + 4))));
    goto L_C05098E;
L_C050996:;
    v0_3 = (int)v0_6 >= (int)(v0_5 - 10);
    v0_5 = ((v0_5 + 0xA));
    if (v0_3)
        goto L_C0509AC;
    (((struct o2DC_uint *)(v0_2))->v) =
        (((((struct o2DC_int *)(v0_2))->v)) | (*(int *)(((int)stk + 0))));
L_C0509AC:;
    if (((int)v0_6 <= (int)v0_5))
        goto L_C0509BA;
L_C0509B0:;
    (((struct o2DC_uint *)(v0_2))->v) =
        (((((struct o2DC_int *)(v0_2))->v)) | (*(int *)(((int)stk + 4))));
L_C0509BA:;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    v0_4 = (((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0));
    goto L_C0509FC;
L_C05096A:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    goto L_C0509BA;
L_C05094C:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    if (((int)v0_6 >= (int)(v0_5 - 20)))
        goto L_C050960;
    (((struct o2DC_uint *)(v0_2))->v) =
        (((((struct o2DC_int *)(v0_2))->v)) | (*(int *)(((int)stk + 0))));
L_C050960:;
    if (((int)v0_6 > (int)(v0_5 + 0x14)))
        goto L_C0509B0;
    goto L_C0509BA;
L_C05092C:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    v0_3 = *(signed char *)((v0_1 + 0x0));
    v0_2 = *(short *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_3 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_2 - 1);
    v0_4 = ((unsigned short)(v0_2 - 1));
    if (((unsigned short)(v0_2 - 1) != 0))
        goto L_C0509FC;
    goto L_C0509BA;
L_C0508D4:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_8;
    if (((*(signed char *)((v0_2 + 0x71BA))) == 31))
        goto L_C0508F2;
    v0_4 = ai_calc_gap_to_target(v0_2);
    FPUL_ = ((unsigned short)v0_4);
    if (!((!((float)(unsigned short)v0_4 > 300.0f))))
        goto L_C0508F2;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = 0x1;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C05092C;
L_C0508F2:;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x0)) = 0x4;
    goto L_C05096E;
L_C0507F6:;
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        v0_4)) = v0_5;
    goto L_C050806;
}
