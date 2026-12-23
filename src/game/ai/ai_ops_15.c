/* AI script opcode handlers (table 0C32D7F8); consecutive rows are one module game_ai (0c051ce4-0c051e2c) */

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
int ai_clear_op_state(void);
int ai_calc_angle_to_goal_point(int);
int ai_calc_dist_to_goal_point(int);
int ai_angle_to_pad_dir(int);

int ai_op54(int a4, int a5, int a6, int a7)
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
    v0_6 = a5;
    v0_7 = a6;
    v0_6 = ai_calc_angle_to_goal_point(v0_3);
    v0_7 = *(signed char *)0xC3673EE;
    v0_4 = (0x4C);
    v0_1 = (v0_3);
    v0_2 = (0xC3673EE);
    v0_5 = (v0_6);
    v0_0 = (0xC366F40);
    v0_3 = (((short)((short)(unsigned char)v0_7 * (short)0x254) + 0xC366F40));
    if (((int)(unsigned short)((v0_6 - ((((struct o4C_short *)((
                                              (short)((short)(unsigned char)v0_7 * (short)0x254) +
                                              0xC366F40)))
                                             ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C051D24;
    v0_5 = ((*(int *)((v0_3 + v0_4))));
L_C051D26:;
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir(v0_5));
    *(unsigned short *)(((int)stk + 4)) = (ai_angle_to_pad_dir((0x8000 + v0_5)));
    v0_3 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_3 + 0x2);
    *(unsigned short *)(((int)stk + 8)) = (*(short *)((((v0_3 + 0x2) - 2) + 0x0)));
    v0_9 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254)));
    v0_4 = ((unsigned char)v0_9);
    v0_5 = (0xC3673E8);
    v0_8 = (0x254);
    v0_3 = (0xC3673EC);
    v0_6 = (0x0);
    v0_7 = ((ai_calc_dist_to_goal_point(v0_1)));
    if (((unsigned char)v0_9 == 0))
        goto L_C051D72;
    if ((v0_4 == 1))
        goto L_C051D86;
    if (!((v0_4 == 2)))
        goto L_C051DEE;
    *(unsigned short *)((v0_3 + 0x0)) = 0x1;
    v0_1 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_2 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_5 + 0x0)));
    v0_4 = (v0_1);
    goto L_C051DEE;
L_C051DEE:;
    return v0_4;
L_C051D86:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_6;
    v0_5 = *(short *)(((int)stk + 8));
    v0_4 = (v0_5);
    v0_3 = (v0_5);
    v0_6 = ((short)v0_7);
    if (((int)v0_5 >= (int)((short)v0_7 - 20)))
        goto L_C051DA4;
    (((struct o2DC_uint *)(v0_1))->v) =
        (((((struct o2DC_int *)(v0_1))->v)) | (unsigned short)(*(short *)(((int)stk + 0))));
    v0_4 = (0x2DC);
    goto L_C051DEE;
L_C051DA4:;
    if (((int)v0_3 <= (int)(v0_6 + 0x14)))
        goto L_C051DBC;
    v0_0 = *(short *)(((int)stk + 4));
    (((struct o2DC_uint *)(v0_1))->v) = (((((struct o2DC_int *)(v0_1))->v)) | (unsigned short)v0_0);
    v0_4 = ((unsigned short)v0_0);
    goto L_C051DEE;
L_C051DBC:;
    v0_1 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C051DEE;
L_C051D72:;
    *(unsigned short *)((v0_3 + 0x0)) = v0_6;
    v0_4 = *(signed char *)((v0_2 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_4 * (short)v0_8) + v0_0) + 0x0))) +
         0x1);
    goto L_C051D86;
L_C051D24:;
    *(unsigned int *)((v0_3 + v0_4)) = v0_5;
    goto L_C051D26;
}
