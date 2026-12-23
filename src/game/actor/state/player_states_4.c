/* state update functions of the player state machine (table 0xC3390D4) (part 4 of 14 of the same module) (0c09468c-0c094950) */

/* named globals (symbols.txt) */
extern char g_char_attack_update_tab[];
struct o24_float {
    char p[0x24];
    float v;
};
struct o274_float {
    char p[0x274];
    float v;
};
struct o71E4_float {
    char p[0x71E4];
    float v;
};
struct o71E8_float {
    char p[0x71E8];
    float v;
};
struct o7206_uchar {
    char p[0x7206];
    unsigned char v;
};
struct o7238_uchar {
    char p[0x7238];
    unsigned char v;
};
struct o7239_uchar {
    char p[0x7239];
    unsigned char v;
};
int fx_spawn_player_afterimage(int, int);
int pl_tick_hitstop(int);
int pl_aim_move_at_opponent(int);
int pl_is_airborne(int);
extern int pl_check_any_combo_input();
int pl_check_next_combo_move(int);
int pl_can_enter_state34_climb(int, int, int);
int pl_can_enter_state26_climb(int, int, int);
int pl_can_enter_state36_hang(int, int, int);
int pl_can_enter_state39_hang(int);
int pl_can_pick_obj_in_air(int, int, int);
int pl_check_dual_button_input(int);
int pl_check_power_form_attack_input(int, int, int);
int pl_try_dual_button_action(int, int, int);
int pl_start_power_form_attack(int, int, int);
int pl_change_state(int, int, int, int, int, int, int, int, int);
int _modlu(int);

int pl_state_attack_update(int a4, int a5, int a6, int a7)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register float F2;
    register float F3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    v0_3 = a4;
    v0_0 = a5;
    v0_1 = a6;
    v0_2 = (0xC0A2E26);
    v0_2 = (v0_3);
    if (((int)(unsigned char)(*(signed char *)((v0_3 + 0x7206))) <= (int)0x1))
        goto L_C0946A8;
L_C0947CE:;
    v0_4 = *(signed char *)((v0_2 + 0x721F));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0947DE;
    if ((v0_3 != 2))
        goto L_C094860;
L_C0947DE:;
    v0_4 = *(signed char *)((v0_2 + 0x7206));
    v0_3 = ((unsigned char)v0_4);
    if (((int)(*(signed char *)((v0_2 + 0x7234))) <= (int)(unsigned char)v0_4))
        goto L_C0947F2;
    if (((int)v0_3 > (int)0x2))
        goto L_C094814;
L_C0947F2:;
    if (((*(signed char *)((v0_2 + 0x7239))) != 0))
        goto L_C094814;
    v0_4 = ((int (*)(int, int, int, int))(pl_check_any_combo_input))(v0_2, v0_0, v0_1, a7);
    v0_3 = (v0_4);
    if (((signed char)v0_4 == 0))
        goto L_C094814;
    if (((*(signed char *)((v0_2 + 0x10B))) == 0))
        goto L_C09483E;
    (((struct o7239_uchar *)(v0_2))->v) = v0_3;
L_C094814:;
    if (((int)(*(signed char *)((v0_2 + 0x7234))) >
         (int)(unsigned char)(*(signed char *)((v0_2 + 0x7206)))))
        goto L_C094860;
    v0_4 = pl_check_next_combo_move(v0_2);
    v0_3 = (v0_4);
    if (((signed char)v0_4 == 0))
        goto L_C094860;
    if (((*(signed char *)((v0_2 + 0x10B))) == 0))
        goto L_C09483E;
    (((struct o7239_uchar *)(v0_2))->v) = v0_3;
L_C094860:;
    v0_3 = (signed char)(pl_tick_hitstop(v0_2)) == 0;
    if (v0_3)
        goto L_C094890;
    v0_3 = (0x10B);
    if (((*(signed char *)((v0_2 + 0x10B))) != 0))
        goto L_C094920;
    v0_3 = (0x7239);
    if (((*(signed char *)((v0_2 + 0x7239))) == 0))
        goto L_C094920;
    *(unsigned char *)((v0_2 + (v0_3 - 1))) = ((*(signed char *)((v0_2 + v0_3))) - 1);
L_C094884:;
    v0_0 = (0xA);
    v0_1 = (0x0);
L_C094888:;
    v0_3 = ((pl_change_state(v0_2, v0_0, v0_1, 0x0, *(int *)((int)stk + 0),
                             *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                             *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16))));
L_C094920:;
    return v0_3;
L_C094890:;
    v0_4 = *(signed char *)((v0_2 + 0x721F));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0948CC;
    if ((v0_3 == 1))
        goto L_C0948CC;
    if ((v0_3 == 2))
        goto L_C0948CC;
    if ((v0_3 == 3))
        goto L_C0948CC;
    if ((v0_3 == 5))
        goto L_C0948CC;
    if ((v0_3 == 6))
        goto L_C0948CC;
    if ((v0_3 == 13))
        goto L_C0948CC;
    if ((v0_3 == 15))
        goto L_C0948CC;
    if ((((int)((unsigned int)(*(int *)0xC7F307C) % (unsigned int)0xC)) != 0))
        goto L_C0948CC;
    fx_spawn_player_afterimage((*(signed char *)((v0_2 + 0x3))), 0x0);
L_C0948CC:;
    (((struct o7206_uchar *)(v0_2))->v) = ((*(signed char *)((v0_2 + 0x7206))) + 0x1);
    v0_0 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(
        (*(int *)((0xC339180 + ((*(signed char *)((v0_2 + 0x4))) << 2))))))(
        v0_2, v0_0, v0_1, a7, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
        *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
        *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    if (((*(signed char *)((v0_2 + 0x71BC))) == 2))
        goto L_C09491A;
    if ((((((struct o274_float *)(v0_2))->v)) > 0.0f))
        goto L_C09491A;
    if (((*(signed char *)((v0_2 + 0x2D9))) == 2))
        goto L_C09491A;
    (((struct o71E8_float *)(v0_2))->v) =
        (((((struct o71E8_float *)(v0_2))->v)) + ((((struct o71E4_float *)(v0_2))->v)));
    (((struct o24_float *)(v0_2))->v) =
        (((((struct o24_float *)(v0_2))->v)) + ((((struct o71E8_float *)(v0_2))->v)));
    v0_3 = (0x24);
    goto L_C094920;
L_C09491A:;
    (((struct o71E8_float *)(v0_2))->v) = 0.0f;
    v0_3 = (0x71E8);
    goto L_C094920;
L_C09483E:;
    (((struct o7238_uchar *)(v0_2))->v) = (v0_3 - 1);
    v0_3 = ((v0_3 - 1));
    goto L_C094884;
L_C0946A8:;
    v0_3 = (signed char)(pl_check_power_form_attack_input(v0_2, v0_0, v0_1)) == 0;
    if (v0_3)
        goto L_C0946C4;
    v0_4 = pl_start_power_form_attack(v0_2, v0_0, v0_1);
    v0_3 = ((signed char)v0_4);
    if (((signed char)v0_4 == 0))
        goto L_C0946C4;
    goto L_C094920;
L_C0946C4:;
    v0_3 = (signed char)(pl_check_dual_button_input(v0_2)) == 0;
    if (v0_3)
        goto L_C0947B8;
    v0_4 = *(signed char *)((v0_2 + 0x721F));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0946E8;
    if ((v0_3 == 2))
        goto L_C0946E8;
    if ((v0_3 != 1))
        goto L_C0946F8;
L_C0946E8:;
    v0_4 = pl_try_dual_button_action(v0_2, v0_0, v0_1);
    v0_3 = ((signed char)v0_4);
    if (((signed char)v0_4 == 0))
        goto L_C0946F8;
    goto L_C094920;
L_C0946F8:;
    v0_3 = (signed char)(pl_can_enter_state34_climb(v0_2, v0_0, v0_1)) == 0;
    if (v0_3)
        goto L_C09470A;
    v0_0 = (0x22);
    v0_1 = (0x0);
    goto L_C094888;
L_C09470A:;
    v0_3 = (signed char)(pl_can_enter_state26_climb(v0_2, v0_0, v0_1)) == 0;
    if (v0_3)
        goto L_C09471C;
    v0_0 = (0x1A);
    v0_1 = (0x0);
    goto L_C094888;
L_C09471C:;
    v0_3 = (signed char)(pl_can_pick_obj_in_air(v0_2, v0_0, v0_1)) == 0;
    if (v0_3)
        goto L_C09472E;
    v0_0 = (0x29);
    v0_1 = (0x0);
    goto L_C094888;
L_C09472E:;
    v0_4 = pl_can_enter_state36_hang(v0_2, v0_0, v0_1);
    *(unsigned char *)(((int)stk + 0)) = v0_4;
    v0_3 = ((signed char)v0_4);
    if (((signed char)v0_4 == 0))
        goto L_C09474E;
    v0_0 = (0x24);
    if (((signed char)v0_3 != 1))
        goto L_C094748;
    v0_1 = (0x0);
L_C09474A:;
    goto L_C094888;
L_C094748:;
    v0_1 = (0x2);
    goto L_C09474A;
L_C09474E:;
    v0_3 = (signed char)(pl_can_enter_state39_hang(v0_2)) == 0;
    if (v0_3)
        goto L_C09478C;
    v0_0 = (0x27);
    v0_1 = (0x0);
    goto L_C094888;
L_C09478C:;
    v0_4 = *(signed char *)((v0_2 + 0x721F));
    v0_3 = (v0_4);
    if ((v0_4 == 8))
        goto L_C0947A6;
    if ((v0_3 == 1))
        goto L_C0947A6;
    if ((v0_3 != 9))
        goto L_C0947B8;
L_C0947A6:;
    v0_3 = (signed char)(pl_is_airborne(v0_2)) == 0;
    if (v0_3)
        goto L_C0947B8;
    v0_0 = (0xA);
    v0_1 = (0x4);
    goto L_C094888;
L_C0947B8:;
    v0_4 = *(signed char *)((v0_2 + 0x721F));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0947C8;
    if ((v0_3 != 13))
        goto L_C0947CE;
L_C0947C8:;
    pl_aim_move_at_opponent(v0_2);
    goto L_C0947CE;
}
