/* shared fighter code: item pickup, mode enter/update handlers (modes 1..15), hit/knock-back states (0c065cb4-0c06734c) */

struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o719E_short {
    char p[0x719E];
    short v;
};
struct o71CC_int {
    char p[0x71CC];
    int v;
};
struct o71CC_uint {
    char p[0x71CC];
    unsigned int v;
};
struct o71F4_short {
    char p[0x71F4];
    short v;
};
struct o7236_uchar {
    char p[0x7236];
    unsigned char v;
};
struct oEE_short {
    char p[0xEE];
    short v;
};
struct oEE_ushort {
    char p[0xEE];
    unsigned short v;
};
int pl_held_item_fire(int);
int pl_held_item_release(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_can_release_held_item(int);
int pl_apply_motion_translation(int);
int pl_end_action_choose_state(int, int, int);
int obj_set_mode_owner(int, int, int);
struct o3C_float {
    char p[0x3C];
    float v;
};

int pl_mode15_cls04_16_f0(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    v0_1 = a4;
    v0_2 = (signed char)(pl_step_motion(v0_1)) == 0;
    v0_0 = (v0_1);
    if (v0_2)
        goto L_C06646E;
    v0_1 = (signed char)(pl_can_release_held_item(v0_0)) == 0;
    if (v0_1)
        goto L_C066456;
    pl_held_item_release(v0_0);
    (((struct o7236_uchar *)(v0_0))->v) = 0x0;
    (((struct o71CC_uint *)(v0_0))->v) = 0x0;
L_C066464:;
    return pl_end_action_choose_state(v0_0, R5, R6);
L_C066456:;
    obj_set_mode_owner(((((struct o71CC_int *)(v0_0))->v)), 0x5, (*(signed char *)((v0_0 + 0x3))));
    goto L_C066464;
L_C06646E:;
    pl_apply_motion_translation(v0_0);
    if (((unsigned short)((((struct o719E_short *)(v0_0))->v)) != 10))
        goto L_C066494;
    if ((((((struct oEE_short *)(v0_0))->v)) != 0))
        goto L_C066494;
    pl_held_item_fire(v0_0);
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
L_C066494:;
    v0_1 = pl_can_release_held_item(v0_0);
    v0_2 = ((signed char)v0_1);
    if (((signed char)v0_1 != 0))
        goto L_C066508;
    v0_3 = *(signed char *)((v0_0 + 0x71F1));
    v0_2 = (0x71F1);
    v0_1 = (v0_3);
    if ((v0_3 == 0))
        goto L_C0664B6;
    if (((signed char)v0_1 == 0))
        goto L_C066508;
    v0_2 = (0x71F4);
    if ((((((struct o71F4_short *)(v0_0))->v)) == 0))
        goto L_C066508;
L_C0664B6:;
    v0_2 = (0xEE);
    if (((int)((((struct oEE_short *)(v0_0))->v)) >= (int)0x5))
        goto L_C066508;
    v0_3 = *(short *)((v0_0 + v0_2));
    v0_2 = (v0_3);
    v0_1 = (v0_3);
    if ((v0_3 != 1))
        goto L_C0664D4;
    v0_2 = (0x719E);
    if (((int)(unsigned short)((((struct o719E_short *)(v0_0))->v)) >= (int)0x18))
        goto L_C0664E6;
L_C0664D4:;
    if (((int)v0_1 < (int)0x2))
        goto L_C066508;
    v0_2 = (0x719E);
    if (((int)(unsigned short)((((struct o719E_short *)(v0_0))->v)) < (int)0xD))
        goto L_C066508;
L_C0664E6:;
    v0_2 = (0x2E4);
    if (((((((struct o2E4_int *)(v0_0))->v)) & 0x600) == 0))
        goto L_C066508;
    pl_start_motion(v0_0, 0x2, 0x57);
    pl_held_item_fire(v0_0);
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
    v0_2 = (0xEE);
L_C066508:;
    return v0_2;
}

int pl_mode15_cls04_16_f1(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register float F3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    v0_1 = a4;
    v0_2 = (signed char)(pl_step_motion(v0_1)) == 0;
    v0_0 = (v0_1);
    if (v0_2)
        goto L_C06658C;
    v0_1 = (signed char)(pl_can_release_held_item(v0_0)) == 0;
    if (v0_1)
        goto L_C06656E;
    pl_held_item_release(v0_0);
    (((struct o7236_uchar *)(v0_0))->v) = 0x0;
    (((struct o71CC_uint *)(v0_0))->v) = 0x0;
L_C06657C:;
    (((struct o3C_float *)(v0_0))->v) = 0.0f;
    return pl_end_action_choose_state(v0_0, R5, R6);
L_C06656E:;
    obj_set_mode_owner(((((struct o71CC_int *)(v0_0))->v)), 0x5, (*(signed char *)((v0_0 + 0x3))));
    goto L_C06657C;
L_C06658C:;
    pl_apply_motion_translation(v0_0);
    if (((unsigned short)((((struct o719E_short *)(v0_0))->v)) != 10))
        goto L_C0665B2;
    if ((((((struct oEE_short *)(v0_0))->v)) != 0))
        goto L_C0665B2;
    pl_held_item_fire(v0_0);
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
L_C0665B2:;
    v0_1 = pl_can_release_held_item(v0_0);
    v0_2 = ((signed char)v0_1);
    if (((signed char)v0_1 != 0))
        goto L_C066610;
    v0_2 = (0xEE);
    if (((int)((((struct oEE_short *)(v0_0))->v)) >= (int)0x5))
        goto L_C066610;
    v0_3 = *(short *)((v0_0 + v0_2));
    v0_2 = (v0_3);
    v0_1 = (v0_3);
    if ((v0_3 != 1))
        goto L_C0665DC;
    v0_2 = (0x719E);
    if (((int)(unsigned short)((((struct o719E_short *)(v0_0))->v)) >= (int)0x1D))
        goto L_C0665EE;
L_C0665DC:;
    if (((int)v0_1 < (int)0x2))
        goto L_C066610;
    v0_2 = (0x719E);
    if (((int)(unsigned short)((((struct o719E_short *)(v0_0))->v)) < (int)0xD))
        goto L_C066610;
L_C0665EE:;
    v0_2 = (0x2E4);
    if (((((((struct o2E4_int *)(v0_0))->v)) & 0x600) == 0))
        goto L_C066610;
    pl_start_motion(v0_0, 0x2, 0x59);
    pl_held_item_fire(v0_0);
    (((struct oEE_ushort *)(v0_0))->v) = (((((struct oEE_short *)(v0_0))->v)) + 0x1);
    v0_2 = (0xEE);
L_C066610:;
    return v0_2;
}
