/* AI script opcode handlers (table 0C32D7F8); consecutive rows are one module game_ai (0c051e2c-0c05203c) */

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

int ai_op55(int a4, int a5, int a6, int a7)
{
    int stk[4];

    register int R1;
    register int R2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_10;
    register int v0_11;
    register int v0_12;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_4 = a4;
    v0_6 = a5;
    v0_7 = a6;
    v0_8 = a7;
    v0_6 = ai_calc_angle_to_goal_point(v0_4);
    v0_2 = (0x4C);
    v0_5 = (v0_6);
    v0_3 = (v0_4);
    v0_0 = (0xC366F40);
    v0_1 = (0xC3673EE);
    if (((int)(unsigned short)((v0_6 -
                                ((((struct o4C_short *)((
                                       (short)((short)(unsigned char)(*(signed char *)0xC3673EE) *
                                               (short)0x254) +
                                       0xC366F40)))
                                      ->v))) +
                               0x1000) >= (int)0x2000))
        goto L_C051E7E;
    v0_5 = ((*(int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        v0_2))));
L_C051E8E:;
    *(unsigned short *)(((int)stk + 0)) = (ai_angle_to_pad_dir(v0_5));
    *(unsigned short *)(((int)stk + 4)) = (ai_angle_to_pad_dir((0x8000 + v0_5)));
    v0_2 = *(int *)0xC3673E8;
    *(unsigned int *)0xC3673E8 = (v0_2 + 0x2);
    *(unsigned short *)(((int)stk + 8)) = (*(short *)((((v0_2 + 0x2) - 2) + 0x0)));
    *(unsigned short *)(((int)stk + 12)) = (ai_calc_dist_to_goal_point(v0_3));
    v0_12 = *(signed char *)((
        v0_0 + (short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254)));
    v0_2 = ((unsigned char)v0_12);
    v0_9 = ((unsigned short)(*(short *)(((int)stk + 4))));
    v0_5 = ((unsigned short)(*(short *)(((int)stk + 0))));
    v0_10 = (0x254);
    v0_4 = ((*(short *)(((int)stk + 12))));
    v0_6 = ((*(short *)(((int)stk + 8))));
    v0_7 = (0xC3673EC);
    v0_8 = (0x0);
    v0_11 = (0xC3673E8);
    if (((unsigned char)v0_12 == 0))
        goto L_C051EFC;
    if ((v0_2 == 1))
        goto L_C051F68;
    if ((v0_2 == 2))
        goto L_C051F88;
    if ((v0_2 == 3))
        goto L_C051FA4;
    if ((v0_2 == 4))
        goto L_C051FA8;
    if ((v0_2 != 5))
        goto L_C051EF8;
    *(unsigned short *)((v0_7 + 0x0)) = 0x1;
    v0_2 = ai_clear_op_state();
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0xC)) = (*(int *)((v0_11 + 0x0)));
    v0_2 = (v0_2);
L_C05201E:;
    return v0_2;
L_C051EF8:;
    goto L_C05201E;
L_C051FA8:;
    *(unsigned short *)((v0_7 + 0x0)) = v0_8;
    if (((int)v0_6 >= (int)(v0_4 - 20)))
        goto L_C051FBC;
    (((struct o2DC_uint *)(v0_3))->v) = (((((struct o2DC_int *)(v0_3))->v)) | v0_5);
    v0_2 = (0x2DC);
    goto L_C05201E;
L_C051FBC:;
    if (((int)v0_6 <= (int)(v0_4 + 0x14)))
        goto L_C051FCE;
    (((struct o2DC_uint *)(v0_3))->v) = (((((struct o2DC_int *)(v0_3))->v)) | v0_9);
    v0_2 = (0x2DC);
    goto L_C05201E;
L_C051FCE:;
    v0_7 = (int)v0_6 >= (int)(v0_4 - 10);
    v0_4 = ((v0_4 + 0xA));
    if (v0_7)
        goto L_C051FE0;
    (((struct o2DC_uint *)(v0_3))->v) = (((((struct o2DC_int *)(v0_3))->v)) | v0_5);
    v0_2 = (0x2DC);
L_C051FE0:;
    if (((int)v0_6 <= (int)v0_4))
        goto L_C051FEC;
L_C051FE4:;
    (((struct o2DC_uint *)(v0_3))->v) = (((((struct o2DC_int *)(v0_3))->v)) | v0_9);
    v0_2 = (0x2DC);
L_C051FEC:;
    v0_1 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_1 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C05201E;
L_C051FA4:;
    *(unsigned short *)((v0_7 + 0x0)) = v0_8;
    goto L_C051FEC;
L_C051F88:;
    *(unsigned short *)((v0_7 + 0x0)) = v0_8;
    if (((int)v0_6 >= (int)(v0_4 - 20)))
        goto L_C051F9A;
    (((struct o2DC_uint *)(v0_3))->v) = (((((struct o2DC_int *)(v0_3))->v)) | v0_5);
    v0_2 = (0x2DC);
L_C051F9A:;
    if (((int)v0_6 > (int)(v0_4 + 0x14)))
        goto L_C051FE4;
    goto L_C051FEC;
L_C051F68:;
    *(unsigned short *)((v0_7 + 0x0)) = v0_8;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    v0_3 = *(short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C));
    *(unsigned short *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x1C)) =
        (v0_3 - 1);
    v0_2 = ((unsigned short)(v0_3 - 1));
    if (((unsigned short)(v0_3 - 1) != 0))
        goto L_C05201E;
    goto L_C051FEC;
L_C051EFC:;
    *(unsigned short *)((v0_7 + 0x0)) = v0_8;
    v0_11 = *(signed char *)((v0_3 + 0x71BA));
    v0_2 = (v0_11);
    if ((v0_11 != 31))
        goto L_C051F44;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)v0_10) + v0_0) +
        0x0)) = 0x4;
    goto L_C051FA8;
L_C051F44:;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        0x1C)) = 0x1;
    v0_2 = *(signed char *)((v0_1 + 0x0));
    *(unsigned char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0)) =
        ((*(signed char *)((((short)((short)(unsigned char)v0_2 * (short)0x254) + v0_0) + 0x0))) +
         0x1);
    goto L_C051F68;
L_C051E7E:;
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((v0_1 + 0x0))) * (short)0x254) + v0_0) +
        v0_2)) = v0_5;
    goto L_C051E8E;
}
