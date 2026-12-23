/* input snapshot, round-level update of the two fighters, per-player update (part 4 of 4 of the same module) (0c093254-0c093998) */

/* named globals (symbols.txt) */
extern char g_pl_char_frame_hook_tbl[];
extern char g_pl_char_param_ptr_tbl[];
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
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o50_int {
    char p[0x50];
    int v;
};
struct o718C_int {
    char p[0x718C];
    int v;
};
struct o7190_uint {
    char p[0x7190];
    unsigned int v;
};
struct o7194_uint {
    char p[0x7194];
    unsigned int v;
};
struct o719E_short {
    char p[0x719E];
    short v;
};
struct o71B5_uchar {
    char p[0x71B5];
    unsigned char v;
};
struct o71B6_uchar {
    char p[0x71B6];
    unsigned char v;
};
struct o71B8_short {
    char p[0x71B8];
    short v;
};
struct o71B8_ushort {
    char p[0x71B8];
    unsigned short v;
};
struct o71BA_uchar {
    char p[0x71BA];
    unsigned char v;
};
struct o71BC_uchar {
    char p[0x71BC];
    unsigned char v;
};
struct o71CC_uint {
    char p[0x71CC];
    unsigned int v;
};
struct o71F4_short {
    char p[0x71F4];
    short v;
};
struct o71F8_int {
    char p[0x71F8];
    int v;
};
struct o71F8_uint {
    char p[0x71F8];
    unsigned int v;
};
struct o71FC_uint {
    char p[0x71FC];
    unsigned int v;
};
struct o720C_short {
    char p[0x720C];
    short v;
};
struct o7214_uchar {
    char p[0x7214];
    unsigned char v;
};
struct o7226_uchar {
    char p[0x7226];
    unsigned char v;
};
struct o7228_short {
    char p[0x7228];
    short v;
};
struct o7228_ushort {
    char p[0x7228];
    unsigned short v;
};
struct o7240_uchar {
    char p[0x7240];
    unsigned char v;
};
struct o729C_float {
    char p[0x729C];
    float v;
};
struct o72A0_ushort {
    char p[0x72A0];
    unsigned short v;
};
struct o72A2_ushort {
    char p[0x72A2];
    unsigned short v;
};
struct o72B0_uchar {
    char p[0x72B0];
    unsigned char v;
};
int fx_spawn_joint_glitter(int);
int item_spawn_pickup_popup(int, int);
int game_is_battle_active(void);
int game_should_end_effects(void);
int pl_hitreact_update(int, int, int);
int pl_update_state(int, int, int);
int pl_state_dispatch_720a(int, int, int, int, int, int, int, int);
int pl_state29_update(int, int, int, int, int, int, int, int);
int pl_clear_tint_flag(int);
int pl_set_tint_magenta(int);
int pl_set_tint_orange(int);
int pl_set_tint_cyan(int);
int pl_set_tint_cycle(int);
int pl_start_motion(int, int, int);
int pl_apply_part_changes_by_motion(int, int);
int pl_update_hand_face_by_motion(int, int, int, int, int, int);
int pl_get_held_item_class(int, int, int);
int pl_mash_reduce_counter(int, int);
int pl_check_item_pickup(int);
int pl_update_camera_side_flag(int);
int pl_is_below_wall_kind9(int, int, int);
int pl_update_pos_delta(int);
int pl_change_state(int, int, int);
int snd_play_side_se(int, int);
int obj_clear_slot_contact(int);
int obj_collect_slot_contacts(int);
int _quick_odd_mvn(void);
int pl_end_action_choose_state(int);

int pl_update_frame(int a4)
{
    int stk[5];

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R11;
    register int R12;
    register int R13;
    register int R14;
    register float F2;
    register float F3;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register float w0_0;
    v0_1 = a4;
    v0_2 = *(signed char *)((v0_1 + 0x8));
    v0_0 = (v0_2);
    if ((v0_2 == 0))
        goto L_C093262;
    if ((v0_0 == 1))
        goto L_C093266;
    return v0_0;
L_C093266:;
    v0_0 = R14;
    *(int *)((int)stk + 16) = v0_0;
    v0_2 = R13;
    *(int *)((int)stk + 12) = v0_2;
    v0_3 = R12;
    *(int *)((int)stk + 8) = v0_3;
    v0_4 = R11;
    *(int *)((int)stk + 4) = v0_4;
    obj_clear_slot_contact((*(signed char *)((v0_1 + 0x3))));
    v0_5 = *(signed char *)((v0_1 + 0x9));
    *(unsigned int *)(((int)stk + 12)) = v0_0;
    *(unsigned int *)(((int)stk + 8)) = v0_2;
    *(unsigned int *)(((int)stk + 4)) = v0_3;
    *(unsigned int *)(((int)stk + 0)) = v0_4;
    R12 = (0x0);
    R13 = (0xC7F302C);
    R14 = (v0_1);
    v0_1 = (v0_5);
    if ((v0_5 != 0))
        goto L_C093306;
    v0_0 = (*(signed char *)((((*(signed char *)((R14 + 0x71BA))) << 2) + 0xC338D3B))) != 0;
    if (v0_0)
        goto L_C09331C;
L_C093306:;
    if ((v0_1 == 1))
        goto L_C09331C;
    v0_0 = (*(signed char *)((R14 + 0x71BA))) != 16;
    if (v0_0)
        goto L_C09332E;
    v0_0 = (*(signed char *)((R14 + 0xA))) != 1;
    if (v0_0)
        goto L_C09332E;
L_C09331C:;
    v0_0 = (signed char)(pl_get_held_item_class(R14, R5, R6)) != 0;
    if (v0_0)
        goto L_C09332E;
    obj_collect_slot_contacts(R14);
L_C09332E:;
    v0_0 = (*(signed char *)((R14 + 0x9))) != 0;
    if (v0_0)
        goto L_C093396;
    v0_0 = (game_is_battle_active()) == 0;
    if (v0_0)
        goto L_C093396;
    v0_0 = (signed char)(pl_check_item_pickup(R14)) == 1;
    if (v0_0)
        goto L_C093364;
    v0_0 = (*(signed char *)((R14 + 0x71F1))) != 0;
    if (v0_0)
        goto L_C093396;
    v0_0 = (*(signed char *)((R14 + 0x71BA))) == 23;
    if (v0_0)
        goto L_C093396;
    v0_0 = (int)(*(signed char *)((R14 + 0x7230))) < (int)0x3;
    if (v0_0)
        goto L_C093396;
L_C093364:;
    v0_0 = (int)(*(signed char *)((R14 + 0x7230))) >= (int)0x3;
    if (v0_0)
        goto L_C093380;
    snd_play_side_se((*(signed char *)((R14 + 0x3))), 0x12);
    item_spawn_pickup_popup(R14, 0x0);
L_C093380:;
    v0_0 = (*(signed char *)((R14 + 0x71F1))) != 0;
    if (v0_0)
        goto L_C093396;
    v0_0 = (int)(*(signed char *)((R14 + 0x7230))) < (int)0x3;
    if (v0_0)
        goto L_C093396;
L_C093514:;
    *(volatile int *)((int)stk + 0);
    *(volatile int *)((int)stk + 4);
    *(volatile int *)((int)stk + 8);
    *(volatile int *)((int)stk + 12);
    return pl_change_state(R14, 0x17, 0x0);
L_C093396:;
    v0_0 = (*(signed char *)((R13 + 0x166))) != 0;
    if (v0_0)
        goto L_C093400;
    v0_1 = ((((struct o720C_short *)(R14))->v)) == 0;
    v0_0 = (0x720C);
    if (v0_1)
        goto L_C0933AC;
    *(unsigned short *)((R14 + v0_0)) = ((*(short *)((R14 + v0_0))) - 1);
L_C0933AC:;
    v0_1 = (*(signed char *)((R14 + 0x7215))) == 0;
    v0_0 = (0x7215);
    if (v0_1)
        goto L_C093400;
    v0_1 = *(signed char *)((R14 + v0_0));
    *(unsigned char *)((R14 + v0_0)) = (v0_1 - 1);
    v0_0 = ((((unsigned char)(v0_1 - 1) == 0)));
    if ((!v0_0))
        goto L_C093400;
    (((struct o7214_uchar *)(R14))->v) =
        (*(signed char *)((0xC338E12 + (*(signed char *)((R14 + 0x4))))));
L_C093400:;
    v0_0 = ((((struct o7228_short *)(R14))->v)) != 0;
    if (v0_0)
        goto L_C09341A;
    v0_0 = (*(signed char *)((R14 + 0x7226))) != 0;
    if (v0_0)
        goto L_C09341A;
    v0_0 = (game_should_end_effects()) == 0;
    if (v0_0)
        goto L_C0934C4;
L_C09341A:;
    v0_1 = *(signed char *)((R14 + 0x7226));
    v0_0 = (v0_1);
    if ((v0_1 == 32))
        goto L_C093434;
    if ((v0_0 == 64))
        goto L_C093470;
    if ((v0_0 == 96))
        goto L_C09347A;
    if ((v0_0 == 0x80))
        goto L_C0934A8;
L_C0934AE:;
    v0_0 = (((struct o7228_short *)(R14))->v);
    (((struct o7228_ushort *)(R14))->v) = (v0_0 - 1);
    if (((int)(short)(v0_0 - 1) > 0))
        goto L_C0934CA;
    (((struct o7226_uchar *)(R14))->v) = R12;
    (((struct o7228_ushort *)(R14))->v) = R12;
L_C0934C4:;
    pl_clear_tint_flag(R14);
L_C0934CA:;
    v0_0 = (*(signed char *)((R14 + 0x71F1))) == 0;
    R11 = (0xC0555C4);
    if (v0_0)
        goto L_C093580;
    v0_0 = (game_is_battle_active()) == 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (*(signed char *)((R14 + 0x71F1))) == 0;
    if (v0_0)
        goto L_C093528;
    v0_0 = (int)((((struct o71F4_short *)(R14))->v)) > 0;
    if (v0_0)
        goto L_C093528;
    v0_0 = (*(signed char *)((R14 + 0x9))) != 0;
    if (v0_0)
        goto L_C093528;
    v0_0 = (*(signed char *)((R14 + 0x71BA))) == 10;
    if (v0_0)
        goto L_C093528;
    v0_0 = (*(signed char *)((R14 + 0x71BA))) == 11;
    if (v0_0)
        goto L_C093528;
    v0_0 = (*(signed char *)((R14 + 0x71BA))) == 23;
    if (v0_0)
        goto L_C093528;
    v0_0 = (*(signed char *)(((R13 + 0x27) + 0x0))) != 0;
    if (v0_0)
        goto L_C093528;
    goto L_C093514;
L_C093528:;
    v0_1 = ((((struct o71F4_short *)(R14))->v)) == 0;
    v0_0 = (0x71F4);
    if (v0_1)
        goto L_C0935B0;
    v0_1 = (*(signed char *)0xC7F4766) != 0;
    if (v0_1)
        goto L_C09353E;
    *(unsigned short *)((R14 + v0_0)) = ((*(short *)((R14 + v0_0))) - 1);
L_C09353E:;
    v0_0 = (*(signed char *)((R14 + 0x1))) == 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (*(signed char *)((R13 + 0x172))) != 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (game_is_battle_active()) == 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (((((struct o50_int *)(R13))->v)) & 7) == 0;
    if (v0_0)
        goto L_C0935A8;
L_C0935B0:;
    pl_update_camera_side_flag(R14);
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((0x7264 + R14)) = *(struct mv3 *)((R14 + 0x20));
    }
    v0_1 = (*(signed char *)((R14 + 0x105))) == 0;
    v0_0 = (0x105);
    if (v0_1)
        goto L_C0935D2;
    *(unsigned char *)((R14 + v0_0)) = ((*(signed char *)((R14 + v0_0))) - 1);
L_C0935D2:;
    v0_1 = (*(signed char *)((R14 + 0x106))) == 0;
    v0_0 = (0x106);
    if (v0_1)
        goto L_C0935E0;
    *(unsigned char *)((R14 + v0_0)) = ((*(signed char *)((R14 + v0_0))) - 1);
L_C0935E0:;
    v0_1 = (*(signed char *)((R14 + 0x107))) == 0;
    v0_0 = (0x107);
    if (v0_1)
        goto L_C0935EE;
    *(unsigned char *)((R14 + v0_0)) = ((*(signed char *)((R14 + v0_0))) - 1);
L_C0935EE:;
    v0_1 = (*(signed char *)((R14 + 0x7241))) == 0;
    v0_0 = (0x7241);
    if (v0_1)
        goto L_C0935FC;
    *(unsigned char *)((R14 + v0_0)) = ((*(signed char *)((R14 + v0_0))) - 1);
L_C0935FC:;
    (((struct o2D9_uchar *)(R14))->v) = R12;
    v0_0 = (*(signed char *)((R14 + 0x71BC))) != 2;
    if (v0_0)
        goto L_C09363E;
    v0_0 = ((((struct o729C_float *)(R14))->v)) != 0.0f;
    if (v0_0)
        goto L_C09363E;
    v0_0 = (signed char)(pl_is_below_wall_kind9(R14, R5, R6)) == 0;
    if (v0_0)
        goto L_C09363E;
    (((struct o729C_float *)(R14))->v) = ((((struct o24_float *)(R14))->v));
    (((struct o72A0_ushort *)(R14))->v) = (int)((((struct o20_float *)(R14))->v));
    w0_0 = (((struct o28_float *)(R14))->v);
    (((struct o72A2_ushort *)(R14))->v) = (int)w0_0;
    FPUL_ = ((int)w0_0);
L_C09363E:;
    v0_0 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(
        (*(int *)((0xC339070 + ((*(signed char *)((R14 + 0x4))) << 2))))))(
        R14, R5, R6, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
        *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
        *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    v0_1 = *(signed char *)((R14 + 0x9));
    v0_0 = (v0_1);
    if ((v0_1 == 0))
        goto L_C093660;
    if ((v0_0 == 1))
        goto L_C093694;
    if ((v0_0 == 2))
        goto L_C09369E;
    if ((v0_0 == 3))
        goto L_C0936A8;
L_C0936AE:;
    pl_apply_part_changes_by_motion(R14, (*(int *)((((*(signed char *)((R14 + 0x4))) << 2) + 0xC3390A4))));
    pl_update_hand_face_by_motion(R14, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 4));
    (((struct o71FC_uint *)(R14))->v) = ((((struct o71F8_int *)(R14))->v));
    (((struct o71F8_uint *)(R14))->v) = ((((struct o2E4_int *)(R14))->v));
    (((struct o71CC_uint *)(R14))->v) = R12;
    pl_update_pos_delta(R14);
    if (((*(signed char *)((R14 + 0x71A4))) != (*(signed char *)((R14 + 0x71B5)))))
        goto L_C09370A;
    v0_0 = (*(signed char *)((R14 + 0x71A5))) != (*(signed char *)((R14 + 0x71B6)));
    if (v0_0)
        goto L_C09370A;
    v0_0 = ((((struct o719E_short *)(R14))->v)) != ((((struct o71B8_short *)(R14))->v));
    if (v0_0)
        goto L_C09370A;
    (((struct o72B0_uchar *)(R14))->v) = 0x1;
L_C09370E:;
    (((struct o71B5_uchar *)(R14))->v) = (*(signed char *)((R14 + 0x71A4)));
    (((struct o71B6_uchar *)(R14))->v) = (*(signed char *)((R14 + 0x71A5)));
    (((struct o71B8_ushort *)(R14))->v) = ((((struct o719E_short *)(R14))->v));
    *(volatile int *)((int)stk + 0);
    *(volatile int *)((int)stk + 4);
    *(volatile int *)((int)stk + 8);
    *(volatile int *)((int)stk + 12);
    return 0x71B8;
L_C09370A:;
    (((struct o72B0_uchar *)(R14))->v) = R12;
    goto L_C09370E;
L_C0936A8:;
    pl_state29_update(R14, R5, R6, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 4),
                 *(int *)((int)stk + 8), *(int *)((int)stk + 12));
    goto L_C0936AE;
L_C09369E:;
    pl_state_dispatch_720a(R14, R5, R6, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 4),
                           *(int *)((int)stk + 8), *(int *)((int)stk + 12));
    goto L_C0936AE;
L_C093694:;
    pl_hitreact_update(R14, R5, R6);
    goto L_C0936AE;
L_C093660:;
    pl_update_state(R14, R5, R6);
    goto L_C0936AE;
L_C0935A8:;
    fx_spawn_joint_glitter((*(signed char *)((R14 + 0x3))));
    goto L_C0935B0;
L_C093580:;
    v0_0 = (int)(*(signed char *)((R14 + 0x7230))) < (int)0x2;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (*(signed char *)((R14 + 0x1))) == 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (*(signed char *)((R13 + 0x172))) != 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (game_is_battle_active()) == 0;
    if (v0_0)
        goto L_C0935B0;
    v0_0 = (((((struct o50_int *)(R13))->v)) & 7) != 0;
    if (v0_0)
        goto L_C0935B0;
    goto L_C0935A8;
L_C0934A8:;
    pl_set_tint_cyan(R14);
    goto L_C0934AE;
L_C09347A:;
    pl_set_tint_cycle(R14);
    goto L_C0934AE;
L_C093470:;
    pl_set_tint_orange(R14);
    goto L_C0934AE;
L_C093434:;
    pl_set_tint_magenta(R14);
    pl_mash_reduce_counter(R14, ((0x723E + R14) + 0x2));
    v0_0 = (*(signed char *)((R14 + 0x7240))) != 0;
    if (v0_0)
        goto L_C0934AE;
    v0_0 = (int)((((struct o7228_short *)(R14))->v)) <= 0;
    if (v0_0)
        goto L_C0934AE;
    (((struct o7240_uchar *)(R14))->v) = 0x14;
    v0_0 = (((struct o7228_short *)(R14))->v);
    (((struct o7228_ushort *)(R14))->v) = (v0_0 - 30);
    if (((int)(short)(v0_0 - 30) > 0))
        goto L_C0934AE;
    (((struct o7228_ushort *)(R14))->v) = R12;
    goto L_C0934AE;
L_C093262:;
    *(int *)((int)stk + 16) = (R14);
    *(unsigned char *)((v0_1 + 0x8)) = ((*(signed char *)((v0_1 + 0x8))) + 0x1);
    (((struct o71BA_uchar *)(v0_1))->v) = 0x0;
    (((struct o71BC_uchar *)(v0_1))->v) = 0x0;
    pl_start_motion(v0_1, 0x0, 0x0);
    (((struct o7194_uint *)(v0_1))->v) = ((((struct o718C_int *)(v0_1))->v));
    (((struct o7190_uint *)(v0_1))->v) = ((((struct o718C_int *)(v0_1))->v));
    (((struct o7214_uchar *)(v0_1))->v) =
        (*(signed char *)((0xC338E12 + (*(signed char *)((v0_1 + 0x4))))));
    return pl_change_state(v0_1, 0x0, 0x0);
}

int pl_state08_update(int a4)
{
    register int t0;

    t0 = game_is_battle_active();
    if (t0 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return t0;
}
