/* Straight-line functions with calls and guards (batch gen_ce): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int pl_hitreact_phase4_slide(int);
int pl_kraken_attack_kind78_phase1(int);
struct o0_float {
    float v;
};
struct o0_uchar {
    unsigned char v;
};
struct o1_uchar {
    char p[0x1];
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
struct o108_uchar {
    char p[0x108];
    unsigned char v;
};
struct o18_float {
    char p[0x18];
    float v;
};
struct o1F_uchar {
    char p[0x1F];
    unsigned char v;
};
struct o2_uchar {
    char p[0x2];
    unsigned char v;
};
struct o20_float {
    char p[0x20];
    float v;
};
struct o20_uchar {
    char p[0x20];
    unsigned char v;
};
struct o21_uchar {
    char p[0x21];
    unsigned char v;
};
struct o23_uchar {
    char p[0x23];
    unsigned char v;
};
struct o24_float {
    char p[0x24];
    float v;
};
struct o26_uchar {
    char p[0x26];
    unsigned char v;
};
struct o268_int {
    char p[0x268];
    int v;
};
struct o268_uint {
    char p[0x268];
    unsigned int v;
};
struct o274_float {
    char p[0x274];
    float v;
};
struct o28_float {
    char p[0x28];
    float v;
};
struct o28_uchar {
    char p[0x28];
    unsigned char v;
};
struct o2D4_float {
    char p[0x2D4];
    float v;
};
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
};
struct o2DC_int {
    char p[0x2DC];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o3_uchar {
    char p[0x3];
    unsigned char v;
};
struct o34C0_uchar {
    char p[0x34C0];
    unsigned char v;
};
struct o38_float {
    char p[0x38];
    float v;
};
struct o3864_float {
    char p[0x3864];
    float v;
};
struct o3C_float {
    char p[0x3C];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct o4_uchar {
    char p[0x4];
    unsigned char v;
};
struct o40_float {
    char p[0x40];
    float v;
};
struct o40_uchar {
    char p[0x40];
    unsigned char v;
};
struct o44_float {
    char p[0x44];
    float v;
};
struct o44_short {
    char p[0x44];
    short v;
};
struct o48_float {
    char p[0x48];
    float v;
};
struct o4C_float {
    char p[0x4C];
    float v;
};
struct o710B_uchar {
    char p[0x710B];
    unsigned char v;
};
struct o710C_uchar {
    char p[0x710C];
    unsigned char v;
};
struct o7198_short {
    char p[0x7198];
    short v;
};
struct o719E_short {
    char p[0x719E];
    short v;
};
struct o71A6_uchar {
    char p[0x71A6];
    unsigned char v;
};
struct o71A7_uchar {
    char p[0x71A7];
    unsigned char v;
};
struct o71A8_uchar {
    char p[0x71A8];
    unsigned char v;
};
struct o71A9_uchar {
    char p[0x71A9];
    unsigned char v;
};
struct o71BC_uchar {
    char p[0x71BC];
    unsigned char v;
};
struct o71D4_short {
    char p[0x71D4];
    short v;
};
struct o71E4_float {
    char p[0x71E4];
    float v;
};
struct o71F1_uchar {
    char p[0x71F1];
    unsigned char v;
};
struct o71F3_uchar {
    char p[0x71F3];
    unsigned char v;
};
struct o71F4_short {
    char p[0x71F4];
    short v;
};
struct o71F4_ushort {
    char p[0x71F4];
    unsigned short v;
};
struct o7205_uchar {
    char p[0x7205];
    unsigned char v;
};
struct o7230_uchar {
    char p[0x7230];
    unsigned char v;
};
struct o7248_int {
    char p[0x7248];
    int v;
};
struct o7248_short {
    char p[0x7248];
    short v;
};
struct o7248_uint {
    char p[0x7248];
    unsigned int v;
};
struct o9_uchar {
    char p[0x9];
    unsigned char v;
};
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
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
struct oF2_short {
    char p[0xF2];
    short v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
struct oF8_int {
    char p[0xF8];
    int v;
};
float hit_get_body_top_or_bottom(int, int);
int cmd_input_reset_all(void);
int ui_hud_hide_wins(void);
int ai_init_slots(void);
int game_update_power_form_bgm(void);
int pl_ryoma_attack_kind3_start_slash(int);
int pl_ryoma_step_blade_trail_table(int, int);
int pl_hitreact_calc_launch_velocity(int);
int pl_hitreact_step_knockback(int, int);
int pl_is_attack_button_pressed(int, int);
int pl_spawn_floor_impact(int);
int snd_stop_port(int);
int snd_play_hit_se(int, int);
int snd_play_floor_impact_se(int, int);
int snd_play_boss_event_se(int);
int snd_play_se_indexed(int);
int fx_spawn_garuda_throw_fx(int, int);
float ui_get_text_y_offset(void);
extern float _builtin_sqrtf(float);
int cam_request_mode_02(int);
int cam_request_mode_03(int, int);
int cam_request_mode_04(int, int);
int cam_set_priority(int, int);
int cam_set_shake_ramp(int, int);
int fx_spawn_falcon_atk57(int, int);
int fx_spawn_ryoma_owner_flash(int, int);
int fx_spawn_ryoma_joint_flash(int);
int fx_spawn_rouge_growing_flash(int, int);
int fx_spawn_valgas_shrinkring(int);
int fx_spawn_banner_challenge(void);
int fx_spawn_11(int);
int fx_spawn_12(int, int, int, float);
int fx_spawn_26(int);
int fx_spawn_eight_point_effect(int, int);
int fx_spawn_falcon_shot(int, int, int, int, int, int, int, int, int, int, int, int);
int fx_spawn_hit_effect(int, int, int, int);
int fx_spawn_on_player_part(int, int, int, int, int, int, int, int);
int fx_spawn_ryoma_spray(int, int);
int fx_spawn_spark_rings(int, int, float, float);
int game_reset_state_block(void);
int hit_find_interactable_contact(int, int);
int math_angle_between_points_xz(int, int);
int math_atan2_angle16(float, float);
float math_cos_angle16(int);
float math_pow_float(float, float);
float math_rand_float(void);
float math_sin_angle16(int);
int obj_force_owner_state27(int, int);
int obj_set_owner_hit_record(int, int);
int obj_set_record_char(int, int);
int pl_angle_to_opponent(int);
int pl_angle_to_target_pos(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_apply_velocity(int);
extern int pl_change_state();
int pl_check_dual_button_input(int);
int pl_check_power_form_attack_input(int, int, int);
int pl_end_action_choose_state(int);
int pl_get_hit_count_of_opponent(int);
int pl_landed(int);
int pl_reset_model_parts(int);
int pl_set_power_form_off(int);
int pl_spawn_hit_effect_with_se(int);
int pl_start_hit_freeze(int);
int pl_start_motion(int, int, int);
int pl_start_motion_owner(int, int, int);
int pl_start_power_form_attack(int, int, int);
int pl_step_motion(int);
int pl_step_motion_owner(int);
int pl_stick_dir_angle(int);
int pl_timer_disable(int);
int pl_try_dual_button_action(int, int, int);
int pl_turn_to_opponent(int, int);
int snd_play_char_voice(int, int);
int sprintf(int, int, ...);
int thunk_math_mat_get_translate(int, int);
int ui_disable_hud(void);
int ui_draw_text_stub(int, int, float, float, float, float);
int ui_fade_start(int, int, int, int);
int ui_init_hud(void);
int game_mode1_boss_intro(int a4, int a5, float f4);
int game_mode2_round_announce_start(void);
int pl_falcon_attack_kind13_phase2(int a4);
int pl_ryoma_attack_kind3_phase1(int a4);
int pl_ryoma_attack_kind2_phase3(int a4);
int pl_ryoma_attack_kind4_phase4(int a4);
int pl_ryoma_attack_kind7_phase1(int a4);
int pl_ryoma_victim_phase2(int a4, int a5, int a6, int a7);
int pl_wangtang_attack_kind68_phase2(int a4);
int pl_garuda_special_id5_dive(int a4);
int pl_rouge_special_id3_phase1(int a4);
int pl_kraken_mode07_phase1(int a4);
int pl_kraken_attack_kind78_phase0(int a4);
int pl_valgas_transform_phase3(int a4);
int pl_hitreact_27_phase0(int a4);
int pl_hitreact_phase4_start_slide(int a4);
int pl_state17_phase0(int a4);
int fx31_attack_throw_out(int a4, float f4);
int ui_entry_draw_playing_slot(int a4, int a5, int a6, int a7);

int game_mode1_boss_intro(int a4, int a5, float f4)
{
    int stk[10];
    register int t1;
    register int t3;
    register float u4;
    register int t7;
    register int t8;
    register float u24;
    register float u27;
    register int t34;
    register int t35;
    register int t38;

    t1 = 0x1;
    if ((unsigned char)(*(signed char *)0xC7F3073) == 1) {
        t1 = 0x0;
    }
    t3 = *(signed char *)0xC7F302E;
    if (t3 != 0) {
        if (t3 != 1) {
            (((struct o0_uchar *)0xC7E40C5)->v) = 0x1;
            (((struct o0_uchar *)0xC7EB395)->v) = 0x1;
            u4 = (((struct o18_float *)0xC053414)->v);
            *(float *)0xC7E40E8 = ((*(float *)0xC7E40E8) - u4);
            *(float *)0xC7EB3B8 = ((*(float *)0xC7EB3B8) - u4);
            (((struct o0_uchar *)0xC7F302D)->v) = 0x63;
            (((struct o1_uchar *)0xC7F302D)->v) = 0x0;
            t38 = 0x0;
        } else {
            t7 = *(short *)0xC7F3036;
            *(unsigned short *)0xC7F3036 = (t7 + 0x1);
            t38 = (short)(t7 + 0x1);
            if ((int)(short)(t7 + 0x1) >= (int)0xA2) {
                t8 = *(signed char *)0xC7F302E;
                (((struct o1_uchar *)0xC7F302D)->v) = (t8 + 0x1);
                t38 = (t8 + 0x1);
            }
        }
    } else {
        (((struct o1_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F302E) + 0x1);
        *(unsigned short *)0xC7F3036 = 0x0;
        ui_fade_start(0xFFFFFFFF, 0x0, 0x0, 0xF);
        (((struct o0_uchar *)0xC7E40C5)->v) = 0x1;
        (((struct o0_uchar *)0xC7EB395)->v) = 0x1;
        pl_change_state(
            ((unsigned short)((unsigned short)(0x1 - (signed char)t1) * (unsigned short)0x72D0) +
             0xC7E40C4),
            0x16, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
            *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16));
        *(unsigned int *)(((int)stk + 0)) =
            ((unsigned short)((unsigned short)(signed char)t1 * (unsigned short)0x72D0) +
             0xC7E40C4);
        pl_change_state(
            ((unsigned short)((unsigned short)(signed char)t1 * (unsigned short)0x72D0) +
             0xC7E40C4),
            0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
            *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16));
        u24 = (((struct o0_float *)0xC053414)->v);
        (((struct o20_float *)((*(int *)(((int)stk + 0)))))->v) = u24;
        (((struct o28_float *)((*(int *)(((int)stk + 0)))))->v) = u24;
        u27 = (((struct o4_float *)0xC053414)->v);
        (((struct o24_float *)((*(int *)(((int)stk + 0)))))->v) = u27;
        (((struct o20_float *)((
              (unsigned short)((unsigned short)(0x1 - (signed char)t1) * (unsigned short)0x72D0) +
              0xC7E40C4)))
             ->v) = 0.0f;
        (((struct o28_float *)((
              (unsigned short)((unsigned short)(0x1 - (signed char)t1) * (unsigned short)0x72D0) +
              0xC7E40C4)))
             ->v) = 0.0f;
        (((struct o24_float *)((
              (unsigned short)((unsigned short)(0x1 - (signed char)t1) * (unsigned short)0x72D0) +
              0xC7E40C4)))
             ->v) = u27;
        *(unsigned int *)0xC7E40F4 = (pl_angle_to_opponent(0xC7E40C4));
        *(unsigned int *)0xC7EB3C4 = (pl_angle_to_opponent(0xC7EB394));
        pl_timer_disable(0xC7E40C4);
        pl_timer_disable(0xC7EB394);
        cam_set_priority(0x0, 0x40);
        cam_request_mode_04(0x6, (0x1 - t1));
        t34 = *(short *)0xC7F3036;
        *(unsigned short *)0xC7F3036 = (t34 + 0x1);
        t38 = (short)(t34 + 0x1);
        if ((int)(short)(t34 + 0x1) >= (int)0xA2) {
            t35 = *(signed char *)0xC7F302E;
            (((struct o1_uchar *)0xC7F302D)->v) = (t35 + 0x1);
            t38 = (t35 + 0x1);
        }
    }
    return t38;
}

int game_mode2_round_announce_start(void)
{
    int stk[5];
    register int t17;
    register float t22;
    register float u23;
    register float u26;
    register float t36;
    register float u37;
    register float u40;
    register float t61;
    register float u62;
    register float u65;
    register int t76;
    register int t77;
    register int t71;

    (((struct o0_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F302D) + 0x1);
    (((struct o1_uchar *)0xC7F302D)->v) = 0x0;
    if ((*(signed char *)0xC7F304B) != 0) {
        game_reset_state_block();
        game_update_power_form_bgm();
    }
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    cmd_input_reset_all();
    ai_init_slots();
    (((struct o28_uchar *)0xC7F302D)->v) = 0x0;
    (((struct o0_uchar *)0xC7F306E)->v) = 0x0;
    (((struct o26_uchar *)0xC7F302D)->v) = 0x0;
    (((struct o20_uchar *)0xC7F302D)->v) =
        (*(int *)((((*(signed char *)0xC7F2F18) << 2) + 0xC14AC34)));
    (((struct o21_uchar *)0xC7F302D)->v) = 0x3C;
    (((struct o9_uchar *)0xC7F306E)->v) = 0x0;
    (((struct o23_uchar *)0xC7F302D)->v) = 0x1;
    (((struct o4_uchar *)0xC7F3198)->v) = 0x0;
    (((struct o3_uchar *)0xC7F3198)->v) = 0x0;
    (((struct o2_uchar *)0xC7F3198)->v) = 0x0;
    (((struct o1_uchar *)0xC7F3198)->v) = 0x0;
    (((struct o0_uchar *)0xC7F3198)->v) = 0x0;
    snd_stop_port(0x2);
    snd_stop_port(0x3);
    snd_stop_port(0x1);
    t17 = *(signed char *)0xC7F3071;
    if ((unsigned char)t17 != 0) {
        if (((unsigned char)t17 != 1) && ((unsigned char)t17 != 2)) {
            (((struct o1F_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F2F15) + 0x1);
            t71 = *(int *)((0xC14AC14 + ((*(signed char *)0xC7F2F15) << 2)));
            t22 = math_rand_float();
            u23 = *(float *)0xC05364C;
            u26 = (t22 * u23);
            if (!(2.14748365e+09f > (t22 * u23))) {
                u26 = (((t22 * u23)) - (2.14748365e+09f + 2.14748365e+09f));
            }
            cam_request_mode_02(((int)((unsigned int)(int)u26 % (unsigned int)0x8)));
        } else {
            if ((int)(*(signed char *)((
                    (unsigned char)((unsigned short)((*(signed char *)0xC7F3071) + 0xFF) *
                                    (unsigned short)0x78) +
                    0xC7F2E46))) >= (int)0x8) {
                (((struct o1F_uchar *)0xC7F302D)->v) = 0x1;
                t71 = (*(int *)0xC14AC14);
            } else {
                (((struct o1F_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F2F14) + 0x1);
                t71 = *(int *)((0xC14AC14 + ((*(signed char *)0xC7F2F14) << 2)));
                t36 = math_rand_float();
                u37 = *(float *)0xC05364C;
                u40 = (t36 * u37);
                if (!(2.14748365e+09f > (t36 * u37))) {
                    u40 = (((t36 * u37)) - (2.14748365e+09f + 2.14748365e+09f));
                }
                cam_request_mode_02(((int)((unsigned int)(int)u40 % (unsigned int)0x8)));
            }
        }
    } else {
        (((struct o1F_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F2F15) + 0x1);
        t71 = *(int *)((0xC14AC14 + ((*(signed char *)0xC7F2F15) << 2)));
        t61 = math_rand_float();
        u62 = *(float *)0xC05364C;
        u65 = (t61 * u62);
        if (!(2.14748365e+09f > (t61 * u62))) {
            u65 = (((t61 * u62)) - (2.14748365e+09f + 2.14748365e+09f));
        }
        cam_request_mode_02(((int)((unsigned int)(int)u65 % (unsigned int)0x8)));
    }
    t76 = *(signed char *)0xC7F304B;
    t77 = t76;
    if ((signed char)t76 == t71) {
        t77 = 0x6;
    }
    snd_play_se_indexed(t77);
    *(unsigned short *)0xC7F3036 = 0x96;
    return fx_spawn_banner_challenge();
}

int pl_falcon_attack_kind13_phase2(int a4)
{
    int stk[2];
    register int t0;
    register int t11;
    register int t29;
    register int t39;
    register int t56;
    register int t59;
    register int t87;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_end_action_choose_state(a4);
    }
    if ((((((struct o2DC_int *)(a4))->v)) & 240) != 0) {
        (((struct o7248_uint *)(a4))->v) =
            (unsigned short)(((pl_stick_dir_angle(a4)) + (*(short *)0xC7F31E0)) -
                             (*(int *)((a4 + 0x30))));
        if ((((((struct o7248_int *)(a4))->v)) & 0x8000) != 0) {
            (((struct o7248_uint *)(a4))->v) = (((((struct o7248_int *)(a4))->v)) | 0xFFFF0000);
        }
        t11 = (((struct o7248_int *)(a4))->v);
        if (((int)t11 > (int)0x16C) || ((int)t11 < (int)0xFFFFFE94)) {
            if ((int)((((struct o7248_int *)(a4))->v)) > 0) {
                (((struct o7248_uint *)(a4))->v) = 0x16C;
            } else {
                (((struct o7248_uint *)(a4))->v) = 0xFFFFFE94;
            }
            *(unsigned int *)((a4 + 0x30)) =
                (unsigned short)((*(int *)((a4 + 0x30))) + ((((struct o7248_short *)(a4))->v)));
        }
    }
    t29 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t29 - 1);
    if ((short)(t29 - 1) == 0) {
        snd_play_char_voice(a4, 0x19);
        snd_play_char_voice(a4, 0x32);
        fx_spawn_falcon_atk57(a4, 0x3);
        fx_spawn_falcon_shot(a4, ((((*(signed char *)((a4 + 0x7223))) == 3)) ? 1 : 0), 0x0, 0x0,
                             *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
                             *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12),
                             *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20),
                             *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28));
        if (((((struct oEE_short *)(a4))->v)) != 0) {
            t39 = (((struct o71F4_short *)(a4))->v);
            (((struct o71F4_ushort *)(a4))->v) = (int)((float)t39 - 240.0f);
            if ((int)(short)(int)((float)t39 - 240.0f) < 0) {
                (((struct o71F4_ushort *)(a4))->v) = 0x0;
            }
        }
        (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) + 0x1);
        t87 = 0xEE;
    } else {
        t87 = 0xEC;
        if ((int)((((struct oEC_short *)(a4))->v)) < 0) {
            t87 = 0xEE;
            if ((int)((((struct oEE_short *)(a4))->v)) < (int)0x3) {
                t87 = 0x71F4;
                if ((int)((((struct o71F4_short *)(a4))->v)) > 0) {
                    t56 = pl_is_attack_button_pressed(a4, 0x400);
                    t87 = (signed char)t56;
                    if ((signed char)t56 != 0) {
                        t59 = 0x63;
                        if ((*(signed char *)((a4 + 0x7223))) != 3) {
                            t59 = 0x62;
                        }
                        pl_start_motion(a4, 0x1, t59);
                        (((struct o71A9_uchar *)(a4))->v) = 0x1;
                        (((struct o71A8_uchar *)(a4))->v) = 0x1;
                        (((struct oEC_ushort *)(a4))->v) = 0x12;
                        t87 = 0xEC;
                    }
                }
            }
        }
    }
    return t87;
}

int pl_ryoma_attack_kind3_phase1(int a4)
{
    register int t0;
    register int t1;
    int t2;
    register int t3;
    register int t4;
    register int t5;
    float u0;

    (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) + 0x1);
    if (((((struct oEC_short *)(a4))->v)) == 1) {
        (((struct o40_uchar *)((0x1600 + (0x1E80 + a4))))->v) = 0x0;
        (((struct o710C_uchar *)(a4))->v) = 0x3;
    } else {
        if (((((struct oEC_short *)(a4))->v)) == 9) {
            t3 = 0x1A;
            if ((*(signed char *)((a4 + 0x71F1))) == 0) {
                t4 = 0xC14EF2C;
                t5 = 0xC14EF20;
                t3 = 0x11;
            } else {
                t4 = 0xC14EF44;
                t5 = 0xC14EF38;
            }
            fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x1, t3, 0x1, 0x12, 0x42, t5,
                                    t4);
            if ((*(signed char *)((a4 + 0x71F1))) == 0) {
                t3 = 0xC14EECC;
                t4 = 0xC14EEC0;
            } else {
                t3 = 0xC14EEE4;
                t4 = 0xC14EED8;
            }
            fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x1, 0x5, 0x1, 0x12, 0x52, t4,
                                    t3);
        } else {
            if (((((struct oEC_short *)(a4))->v)) == 56) {
                (((struct o40_uchar *)((0x1600 + (0x1E80 + a4))))->v) = 0x1;
                (((struct o710C_uchar *)(a4))->v) = 0x0;
            } else {
                if ((((((struct oEC_short *)(a4))->v)) != 40) &&
                    ((t0 = (((struct oEC_short *)(a4))->v), (int)t0 > (int)0x1E) &&
                     ((t1 = (((struct o2E4_int *)(a4))->v), (t1 & 0x400) != 0) &&
                      (t2 = (((struct oEE_short *)(a4))->v), (int)t2 < (int)0x4)))) {
                    pl_ryoma_attack_kind3_start_slash(a4);
                    t0 = (((struct o71F4_short *)(a4))->v);
                    (((struct o71F4_ushort *)(a4))->v) = (int)((float)t0 - 360.0f);
                    if ((int)(short)(int)((float)t0 - 360.0f) < 0) {
                        (((struct o71F4_ushort *)(a4))->v) = 0x0;
                    }
                    (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) + 0x1);
                }
            }
        }
    }
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    pl_apply_motion_translation(a4);
    t0 = pl_landed(a4);
    if (((signed char)t0 != 0) && (u0 = (((struct o3C_float *)(a4))->v), 0.0f > u0)) {
        fx_spawn_eight_point_effect((*(signed char *)((a4 + 0x3))), (a4 + 0x20));
        return pl_change_state(a4, 0x6, 0x0);
    }
    if (((((struct oEC_short *)(a4))->v)) == 15) {
        fx_spawn_11(a4);
        (((struct o3C_float *)(a4))->v) = (*(float *)0xC06B85C);
        (((struct o48_float *)(a4))->v) = ((((struct o71E4_float *)(a4))->v));
    }
    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t0;
}

int pl_ryoma_attack_kind2_phase3(int a4)
{
    register int t0;
    register int t1;
    int t2;

    pl_ryoma_step_blade_trail_table(a4, 0xC14F0CC);
    if ((int)((((struct oEC_short *)(a4))->v)) < (int)0x7) {
        pl_turn_to_opponent(a4, 0x16C);
    }
    if (((((struct oEC_short *)(a4))->v)) == 8) {
        (((struct o3864_float *)(a4))->v) = 2.0f;
        fx_spawn_ryoma_joint_flash(a4);
        fx_spawn_12(a4, 0x9, 0x0, 75.0f);
        fx_spawn_12(a4, 0x9, 0x0, 150.0f);
        fx_spawn_12(a4, 0x9, 0x0, 225.0f);
    }
    if (((((struct oEC_short *)(a4))->v)) == 10) {
        (((struct o3864_float *)(a4))->v) = 1.0f;
    }
    if ((((((struct o2E4_int *)(a4))->v)) & 0x200) != 0) {
        *(unsigned char *)((a4 + 0xC)) = 0x1;
    }
    if (((*(signed char *)((a4 + 0xC))) != 0) &&
        ((t0 = (((struct oEC_short *)(a4))->v), (int)t0 > (int)0xC) &&
         ((t1 = (((struct oEC_short *)(a4))->v), (int)t1 < (int)0xF) &&
          (t2 = (((struct oEE_short *)(a4))->v), t2 != 0)))) {
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) - 1);
        (((struct oEC_ushort *)(a4))->v) = 0xFFFFFFF6;
        (((struct oF0_ushort *)(a4))->v) = 0x0;
        pl_start_motion(a4, 0x1, 0x6F);
        (((struct o71A7_uchar *)(a4))->v) = 0xA;
        (((struct o71A6_uchar *)(a4))->v) = 0xA;
        pl_turn_to_opponent(a4, 0x8000);
        t0 = (((struct o71F4_short *)(a4))->v);
        (((struct o71F4_ushort *)(a4))->v) = (int)((float)t0 - 240.0f);
        if ((int)(short)(int)((float)t0 - 240.0f) < 0) {
            (((struct o71F4_ushort *)(a4))->v) = 0x0;
        }
        t0 = 0x71F4;
    } else {
        pl_apply_motion_translation(a4);
        t1 = pl_step_motion(a4);
        t2 = (signed char)t1;
        if ((signed char)t1 != 0) {
            pl_start_motion(a4, 0x1, 0x70);
            (((struct o710B_uchar *)(a4))->v) = 0x2;
            (((struct o710C_uchar *)(a4))->v) = 0x3;
            *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            t2 = 0x71A8;
        }
        t0 = t2;
    }
    return t0;
}

int pl_ryoma_attack_kind4_phase4(int a4)
{
    register int t0;
    register int t1;
    int t2;

    pl_ryoma_step_blade_trail_table(a4, 0xC14F0CC);
    if ((int)((((struct oEC_short *)(a4))->v)) <= (int)0x8) {
        pl_turn_to_opponent(a4, 0x16C);
    }
    if (((((struct oEC_short *)(a4))->v)) == 8) {
        (((struct o3864_float *)(a4))->v) = 2.0f;
        fx_spawn_ryoma_joint_flash(a4);
        fx_spawn_12(a4, 0x9, 0x1, 75.0f);
        fx_spawn_12(a4, 0x9, 0x1, 150.0f);
        fx_spawn_12(a4, 0x9, 0x1, 225.0f);
    }
    if (((((struct oEC_short *)(a4))->v)) == 10) {
        (((struct o3864_float *)(a4))->v) = 1.0f;
    }
    if ((((((struct o2E4_int *)(a4))->v)) & 0x200) != 0) {
        *(unsigned char *)((a4 + 0xC)) = 0x1;
    }
    if (((*(signed char *)((a4 + 0xC))) != 0) &&
        ((t0 = (((struct oEC_short *)(a4))->v), (int)t0 > (int)0xC) &&
         ((t1 = (((struct oEC_short *)(a4))->v), (int)t1 < (int)0xF) &&
          (t2 = (((struct oEE_short *)(a4))->v), t2 != 0)))) {
        *(unsigned char *)((a4 + 0xC)) = 0x0;
        (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) - 1);
        (((struct oEC_ushort *)(a4))->v) = 0xFFFFFFF6;
        (((struct oF0_ushort *)(a4))->v) = 0x0;
        pl_start_motion(a4, 0x1, 0x6F);
        (((struct o71A7_uchar *)(a4))->v) = 0xA;
        (((struct o71A6_uchar *)(a4))->v) = 0xA;
        pl_turn_to_opponent(a4, 0x8000);
        t0 = (((struct o71F4_short *)(a4))->v);
        (((struct o71F4_ushort *)(a4))->v) = (int)((float)t0 - 240.0f);
        if ((int)(short)(int)((float)t0 - 240.0f) < 0) {
            (((struct o71F4_ushort *)(a4))->v) = 0x0;
        }
        t0 = 0x71F4;
    } else {
        pl_apply_motion_translation(a4);
        t1 = pl_step_motion(a4);
        t2 = (signed char)t1;
        if ((signed char)t1 != 0) {
            pl_start_motion(a4, 0x1, 0x70);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            (((struct o710B_uchar *)(a4))->v) = 0x2;
            (((struct o710C_uchar *)(a4))->v) = 0x3;
            t1 = *(signed char *)((a4 + 0xB));
            *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
            t2 = (t1 + 0x1);
        }
        t0 = t2;
    }
    return t0;
}

int pl_ryoma_attack_kind7_phase1(int a4)
{
    int stk[6];
    register float u18;
    register int t26;
    register int t48;
    register int t4;
    register int t5;
    register int t7;

    (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) + 0x1);
    if (((((struct oEC_short *)(a4))->v)) == 26) {
        if ((*(signed char *)((a4 + 0x71F1))) == 0) {
            *(int *)((int)stk + 12) = 0xC14EF2C;
            *(int *)((int)stk + 8) = 0xC14EF20;
            *(int *)((int)stk + 4) = 0x42;
            *(int *)((int)stk + 0) = 0x70;
            t4 = 0xC14EF2C;
            t5 = 0xC14EF20;
            t7 = 0x11;
        } else {
            *(int *)((int)stk + 12) = 0xC14EF44;
            *(int *)((int)stk + 8) = 0xC14EF38;
            *(int *)((int)stk + 4) = 0x42;
            *(int *)((int)stk + 0) = 0x70;
            t4 = 0xC14EF44;
            t5 = 0xC14EF38;
            t7 = 0x1A;
        }
        fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x1, t7, 0x1, 0x70, 0x42, t5, t4);
    }
    u18 = 2.29999995f;
    if ((((((struct oEC_short *)(a4))->v)) & 32) != 0) {
    } else {
        u18 = (*(float *)0xC06C53C);
    }
    (((struct o3C_float *)(a4))->v) = u18;
    pl_apply_velocity(a4);
    if (((((struct oEC_short *)(a4))->v)) == 25) {
        pl_start_hit_freeze(a4);
        fx_spawn_ryoma_owner_flash(a4, 0x73);
    }
    t26 = (((struct oEC_short *)(a4))->v);
    if (((int)t26 > (int)0x1F) && ((int)t26 < (int)0x88)) {
        if (((int)((int)t26 % (int)0x5)) == 0) {
            fx_spawn_ryoma_spray(a4, (0x3 & ((((struct oEC_short *)(a4))->v))));
            snd_play_char_voice(a4, 0x33);
        }
    }
    if (((((struct oEC_short *)(a4))->v)) == 0x8C) {
        (((struct o34C0_uchar *)(a4))->v) = 0x1;
        (((struct o710B_uchar *)(a4))->v) = 0x0;
        (((struct o710C_uchar *)(a4))->v) = 0x0;
        *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
        (((struct oEE_ushort *)(a4))->v) = 0x3C;
    }
    pl_apply_motion_translation(a4);
    t48 = pl_step_motion(a4);
    if ((signed char)t48 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t48;
}

int pl_ryoma_victim_phase2(int a4, int a5, int a6, int a7)
{
    int t0;
    register int t1;
    register float u0;
    register float u1;

    t1 = *(signed char *)((a4 + 0xC));
    switch (t1) {
    case 0:
        (((struct o40_float *)(a4))->v) = 0.0f;
        (((struct o38_float *)(a4))->v) = 0.0f;
        (((struct o4C_float *)(a4))->v) = 0.0f;
        (((struct o44_float *)(a4))->v) = 0.0f;
        (((struct o3C_float *)(a4))->v) = 14.0f;
        (((struct o48_float *)(a4))->v) = -1.0f;
        (((struct oF0_ushort *)(a4))->v) = 0x0;
        *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
        break;
    case 1:
        pl_apply_velocity(a4);
        pl_apply_acceleration(a4);
        pl_step_motion_owner(a4);
        t0 = (((struct oF0_short *)(a4))->v);
        (((struct oF0_ushort *)(a4))->v) = (t0 + 0x1);
        if ((int)(short)(t0 + 0x1) >= (int)0x1A) {
            (((struct o3C_float *)(a4))->v) = -30.0f;
            *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
            (((struct oF0_ushort *)(a4))->v) = 0x2;
        }
        break;
    case 2:
        (((struct oF0_ushort *)(a4))->v) = (((((struct oF0_short *)(a4))->v)) - 1);
        if (((((struct oF0_short *)(a4))->v)) == 0) {
            (((struct o3C_float *)(a4))->v) = -30.0f;
            *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
        }
        break;
    case 3:
        pl_step_motion_owner(a4);
        pl_apply_velocity(a4);
        t1 = pl_landed(a4);
        if (((signed char)t1 == 0) &&
            (t0 = *(int *)((a4 + 0x1C)), u0 = (((struct o2D4_float *)(t0))->v),
             u1 = (((struct o24_float *)(a4))->v), !(u0 > u1))) {
        } else {
            pl_spawn_floor_impact(a4);
            pl_start_motion_owner(a4, 0x2, 0x83);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
        }
        break;
    default:
        if (t1 != 4) {
            if (t1 == 5) {
                t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
                if (t1 != 2) {
                    return ((int (*)(int, int, int, int))(pl_change_state))(a4, 0xF, 0x1, a7);
                }
                return t1;
            }
            t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
            if (t1 != 2) {
                return pl_end_action_choose_state(a4);
            }
            return t1;
        }
        pl_step_motion_owner(a4);
        pl_apply_motion_translation(a4);
        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
            *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
        }
        t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
        if (t1 != 2) {
            return ((int (*)(int, int, int))(pl_change_state))(a4, 0xF, 0x1);
        }
        return t1;
    }
    t0 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t0 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t0;
}

int pl_wangtang_attack_kind68_phase2(int a4)
{
    register int t0;
    register int t1;

    if ((*(signed char *)((a4 + 0x108))) != 0) {
        t0 = pl_get_hit_count_of_opponent(a4);
        if ((signed char)t0 == 1) {
            (((struct o108_uchar *)(a4))->v) = 0x0;
            t0 = (((struct oEE_short *)(a4))->v);
            (((struct oEE_ushort *)(a4))->v) = (t0 - 1);
            if ((short)(t0 - 1) == 0) {
                if ((*(signed char *)(((*(int *)((a4 + 0x1C))) + 0x4))) != 10) {
                    (((struct o108_uchar *)(a4))->v) = 0x0;
                    (((struct oEC_ushort *)(a4))->v) = 0xA;
                    (((struct oEE_ushort *)(a4))->v) = 0x9;
                    (((struct oF2_ushort *)(a4))->v) = 0x1;
                    *(unsigned char *)((a4 + 0xB)) = 0x3;
                    if ((*(signed char *)0xC7F3053) == 0) {
                        return 0x3;
                    }
                    (((struct o48_float *)(a4))->v) = -1.0f;
                    *(unsigned char *)((a4 + 0xB)) = 0x8;
                    return 0x8;
                }
            } else {
                if ((*(signed char *)(((*(int *)((a4 + 0x1C))) + 0x4))) != 10) {
                    cam_request_mode_03(0x3, (*(signed char *)((a4 + 0x3))));
                }
            }
            pl_start_motion(a4, 0x1, 0x6C);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            (((struct o38_float *)(a4))->v) = 0.0f;
            (((struct o44_float *)(a4))->v) = 0.0f;
            (((struct o3C_float *)(a4))->v) = 36.0f;
            (((struct o48_float *)(a4))->v) = -2.0f;
            (((struct o40_float *)(a4))->v) = 0.0f;
            (((struct o4C_float *)(a4))->v) = 0.0f;
            (((struct oEC_ushort *)(a4))->v) = 0x1E;
            (((struct oF2_ushort *)(a4))->v) = 0x1;
            return 0xF2;
        }
    }
    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    (((struct o38_float *)(a4))->v) =
        (((((struct o38_float *)(a4))->v)) - (((((struct o38_float *)(a4))->v)) / 20.0f));
    (((struct o40_float *)(a4))->v) =
        (((((struct o40_float *)(a4))->v)) - (((((struct o40_float *)(a4))->v)) / 20.0f));
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct o48_float *)(a4))->v) = -1.0f;
        *(unsigned char *)((a4 + 0xB)) = 0x8;
        t1 = 0x8;
    }
    return t1;
}

int pl_garuda_special_id5_dive(int a4)
{
    register int t0;
    register int t1;
    register int t3;
    register float u0;
    register float u1;
    register float u2;

    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)(((*(int *)((a4 + 0x1C))) + 0x20)) = *(struct mv3 *)((a4 + 0x20));
    }
    if (!(((((struct o24_float *)(a4))->v)) > 200.0f)) {
        (((struct o107_uchar *)(a4))->v) = 0x0;
        (((struct o107_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x0;
    } else {
        (((struct o107_uchar *)(a4))->v) = 0x2;
        (((struct o107_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x2;
    }
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    if ((short)(t0 - 1) == 0) {
        u0 = math_rand_float();
        u1 = (((struct o0_float *)0xC07D340)->v);
        u2 = (u0 * u1);
        if (!(2.14748365e+09f > (u0 * u1))) {
            u2 = (((u0 * u1)) - (2.14748365e+09f + 2.14748365e+09f));
        }
        (((struct oEC_ushort *)(a4))->v) =
            (((int)((unsigned int)(int)u2 % (unsigned int)0x2)) + 0x1);
        fx_spawn_garuda_throw_fx(a4, 0x1);
    }
    t0 = 0x3C;
    if (0.0f > ((((struct o3C_float *)(a4))->v))) {
        t1 = pl_landed(a4);
        t0 = (signed char)t1;
        if ((signed char)t1 != 0) {
            obj_set_owner_hit_record(a4, 0x38);
            cam_set_shake_ramp(0x3C, 0x3C);
            fx_spawn_garuda_throw_fx(a4, 0x2);
            fx_spawn_garuda_throw_fx(a4, 0x3);
            fx_spawn_garuda_throw_fx(a4, 0x7);
            fx_spawn_spark_rings((*(signed char *)((a4 + 0x3))), (a4 + 0x20), 1.0f,
                                 ((((struct o18_float *)0xC07D340)->v)));
            snd_play_floor_impact_se((*(signed char *)((a4 + 0x3))), (*(signed char *)((a4 + 0x27C))));
            snd_play_char_voice(a4, 0x34);
            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
            t1 = *(int *)((a4 + 0x1C));
            t3 = *(signed char *)((t1 + 0xC));
            *(unsigned char *)((t1 + 0xC)) = (t3 + 0x1);
            t0 = (t3 + 0x1);
        }
    }
    return t0;
}

int pl_rouge_special_id3_phase1(int a4)
{
    int stk[11];
    register int t18;
    register float t19;
    register float u22;
    register float t26;
    register float u29;
    register int t36;
    register float t43;
    register float u46;

    (((struct o106_uchar *)(a4))->v) = 0xFFFFFFFF;
    (((struct o106_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0xFFFFFFFF;
    if (((((struct oEC_short *)(a4))->v)) != 0) {
    } else {
        (((struct oEC_ushort *)(a4))->v) = 0x16;
        (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) + 0x1);
        if (((((struct oEE_short *)(a4))->v)) == 9) {
            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
            pl_start_motion(a4, 0x4, ((*(signed char *)((a4 + 0xEE))) + 0x9));
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            snd_play_char_voice(a4, 0x5);
            obj_set_owner_hit_record(a4, 0x35);
            obj_force_owner_state27(a4, 0x35);
            snd_play_hit_se(((-(*(signed char *)((a4 + 0x3)))) + 0x1), 0x3);
            (((struct o106_uchar *)(a4))->v) = 0x0;
            (((struct o106_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x0;
        } else {
            pl_start_motion(a4, 0x4, ((*(signed char *)((a4 + 0xEE))) + 0x9));
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            pl_start_motion_owner((*(int *)((a4 + 0x1C))), 0x4,
                                  ((*(signed char *)((a4 + 0xEE))) + 0x39));
            t18 = *(int *)((a4 + 0x1C));
            (((struct o71A9_uchar *)(t18))->v) = 0x1;
            (((struct o71A8_uchar *)(t18))->v) = 0x1;
            t19 = math_rand_float();
            u22 = (t19 * 255.0f);
            if (!(2.14748365e+09f > (t19 * 255.0f))) {
                u22 = (((t19 * 255.0f)) - (2.14748365e+09f + 2.14748365e+09f));
            }
            snd_play_char_voice(a4, (((int)((unsigned int)(int)u22 % (unsigned int)0x3)) + 0x3));
            t26 = math_rand_float();
            u29 = (t26 * 255.0f);
            if (!(2.14748365e+09f > (t26 * 255.0f))) {
                u29 = (((t26 * 255.0f)) - (2.14748365e+09f + 2.14748365e+09f));
            }
            snd_play_char_voice((*(int *)((a4 + 0x1C))),
                                (((int)((unsigned int)(int)u29 % (unsigned int)0x2)) + 0xA));
            obj_set_owner_hit_record(a4, 0x34);
            t36 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x3));
            *(unsigned int *)(((int)stk + 0)) =
                ((unsigned short)((unsigned short)t36 * (unsigned short)0x72D0) + 0xC7E40C4);
            thunk_math_mat_get_translate(
                (((((unsigned short)((unsigned short)t36 * (unsigned short)0x72D0) + 0xC7E40C4) +
                   0x300) +
                  (short)((short)(*(signed char *)((
                              ((unsigned short)((unsigned short)t36 * (unsigned short)0x72D0) +
                               0xC7E40C4) +
                              0x71F1))) *
                          (short)0xDC0)) +
                 (short)((short)(*(int *)(((((((struct oEE_short *)(a4))->v)) << 2) + 0xC1504E8))) *
                         (short)0xB0)),
                (int)stk + 4);
            fx_spawn_hit_effect((((int)stk + 0) + 0x4), (a4 + 0x2C), (*(signed char *)((a4 + 0x3))),
                                0x1);
            t43 = math_rand_float();
            u46 = (t43 * 255.0f);
            if (!(2.14748365e+09f > (t43 * 255.0f))) {
                u46 = (((t43 * 255.0f)) - (2.14748365e+09f + 2.14748365e+09f));
            }
            snd_play_hit_se(((-(*(signed char *)((a4 + 0x3)))) + 0x1),
                         (*(int *)((0xC150518 +
                                    (((int)((unsigned int)(int)u46 % (unsigned int)0x5)) << 2)))));
            fx_spawn_rouge_growing_flash(a4, (((int)stk + 0) + 0x4));
        }
    }
    (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) - 1);
    return 0xEC;
}

int pl_kraken_mode07_phase1(int a4)
{
    int t0;
    register int t2;
    register int t3;
    register float u0;
    register float u1;
    register float u2;

    t2 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t2 - 1);
    if ((int)(short)(t2 - 1) > 0) {
        (((struct o2D9_uchar *)(a4))->v) = 0x2;
    }
    pl_step_motion(a4);
    if (0.0f > ((((struct o274_float *)(a4))->v))) {
        (((struct o3C_float *)(a4))->v) = (((((struct o3C_float *)(a4))->v)) / 2.0f);
    }
    if (0.0f > ((((struct o3C_float *)(a4))->v))) {
        t2 = pl_landed(a4);
        if ((signed char)t2 != 0) {
            *(unsigned int *)((a4 + 0x2C)) = 0x0;
            (((struct o710B_uchar *)(a4))->v) = 0x0;
            pl_spawn_hit_effect_with_se(a4);
            pl_start_motion(a4, 0x1, 0x98);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            t2 = *(signed char *)((a4 + 0xA));
            *(unsigned char *)((a4 + 0xA)) = (t2 + 0x1);
            t3 = (t2 + 0x1);
        } else {
            if ((int)(unsigned short)((((struct o719E_short *)(a4))->v)) >= (int)0x3) {
                (((struct o710B_uchar *)(a4))->v) = 0x3;
                t2 = *(signed char *)((a4 + 0x71F1));
                (((struct o268_uint *)(((short)((short)t2 * (short)0x6E0) + (0x5580 + a4))))->v) =
                    (((((struct o268_int *)(((short)((short)t2 * (short)0x6E0) + (0x5580 + a4))))
                           ->v)) +
                     0x2000);
            }
            if ((*(signed char *)((a4 + 0x108))) != 0) {
                t2 = (((struct oF0_short *)(a4))->v);
                (((struct oF0_ushort *)(a4))->v) = (t2 - 1);
                if (((short)(t2 - 1) == 0) && (t0 = (((struct oEE_short *)(a4))->v), t0 != 0)) {
                    obj_set_record_char(a4, 0x52);
                    (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) - 1);
                    (((struct oF0_ushort *)(a4))->v) = 0x2;
                }
            }
            pl_apply_velocity(a4);
            pl_apply_acceleration(a4);
            u0 = math_pow_float(((((struct o38_float *)(a4))->v)), (*(float *)0xC084B04));
            u1 = math_pow_float(((((struct o40_float *)(a4))->v)), (*(float *)0xC084B04));
            t0 =
                math_atan2_angle16((-((((struct o3C_float *)(a4))->v))), _builtin_sqrtf((u0 + u1)));
            *(unsigned int *)((a4 + 0x2C)) = t0;
            t3 = t0;
            u2 = _builtin_sqrtf((u0 + u1));
        }
        t0 = t3;
        u0 = u2;
    } else {
        if ((int)(unsigned short)((((struct o719E_short *)(a4))->v)) >= (int)0x3) {
            (((struct o710B_uchar *)(a4))->v) = 0x3;
            t2 = *(signed char *)((a4 + 0x71F1));
            (((struct o268_uint *)(((short)((short)t2 * (short)0x6E0) + (0x5580 + a4))))->v) =
                (((((struct o268_int *)(((short)((short)t2 * (short)0x6E0) + (0x5580 + a4))))->v)) +
                 0x2000);
        }
        if ((*(signed char *)((a4 + 0x108))) != 0) {
            t2 = (((struct oF0_short *)(a4))->v);
            (((struct oF0_ushort *)(a4))->v) = (t2 - 1);
            if (((short)(t2 - 1) == 0) && (t0 = (((struct oEE_short *)(a4))->v), t0 != 0)) {
                obj_set_record_char(a4, 0x52);
                (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) - 1);
                (((struct oF0_ushort *)(a4))->v) = 0x2;
            }
        }
        pl_apply_velocity(a4);
        pl_apply_acceleration(a4);
        u1 = math_pow_float(((((struct o38_float *)(a4))->v)), (*(float *)0xC084B04));
        u2 = math_pow_float(((((struct o40_float *)(a4))->v)), (*(float *)0xC084B04));
        t0 = math_atan2_angle16((-((((struct o3C_float *)(a4))->v))), _builtin_sqrtf((u1 + u2)));
        *(unsigned int *)((a4 + 0x2C)) = t0;
        u0 = _builtin_sqrtf((u1 + u2));
    }
    return t0;
}

int pl_kraken_attack_kind78_phase0(int a4)
{
    register int t7;

    *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
    (((struct o40_float *)(a4))->v) = 0.0f;
    (((struct o3C_float *)(a4))->v) = 0.0f;
    (((struct o38_float *)(a4))->v) = 0.0f;
    (((struct o4C_float *)(a4))->v) = 0.0f;
    (((struct o48_float *)(a4))->v) = 0.0f;
    (((struct o44_float *)(a4))->v) = 0.0f;
    (((struct o7248_uint *)(a4))->v) = (*(int *)((a4 + 0x30)));
    (((struct o710B_uchar *)(a4))->v) = 0x0;
    (((struct o710C_uchar *)(a4))->v) = 0x0;
    (((struct o71BC_uchar *)(a4))->v) = 0x2;
    pl_start_motion(a4, 0x1, 0x6E);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    (((struct oEC_ushort *)(a4))->v) = 0xF;
    if ((((((struct o2DC_int *)(a4))->v)) & 240) != 0) {
        t7 = ((pl_stick_dir_angle(a4)) + (*(short *)0xC7F31E0));
    } else {
        t7 = (pl_angle_to_target_pos(a4));
    }
    (((struct o7248_uint *)(a4))->v) = (unsigned short)t7;
    return pl_kraken_attack_kind78_phase1(a4);
}

int pl_valgas_transform_phase3(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R12;
    register float F2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    v0_1 = a4;
    pl_step_motion(v0_1);
    v0_0 = (v0_1);
    if (((*(signed char *)((v0_1 + 0x71F3))) == 0))
        goto L_C0899D4;
L_C089AE4:;
    v0_2 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_2 - 1);
    v0_1 = (0xEC);
    if (((short)(v0_2 - 1) != 0))
        goto L_C089B0C;
    *(unsigned char *)((v0_0 + 0xA)) = ((*(signed char *)((v0_0 + 0xA))) + 0x1);
    pl_start_motion(v0_0, 0x3, 0x10);
    (((struct o71A9_uchar *)(v0_0))->v) = 0x1;
    (((struct o71A8_uchar *)(v0_0))->v) = 0x1;
    v0_1 = (0x71A8);
L_C089B0C:;
    return v0_1;
L_C0899D4:;
    v0_2 = *(signed char *)((v0_0 + 0xB));
    v0_1 = (v0_2);
    v0_3 = (0xC099A24);
    if ((v0_2 == 0))
        goto L_C0899EC;
    if ((v0_1 == 1))
        goto L_C0899F8;
    if ((v0_1 == 2))
        goto L_C089A20;
    if ((v0_1 == 3))
        goto L_C089A84;
    goto L_C089AE4;
L_C089A84:;
    v0_1 = (((struct oF0_short *)(v0_0))->v);
    (((struct oF0_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C089AE4;
    (((struct o71F1_uchar *)(v0_0))->v) = ((*(signed char *)((v0_0 + 0x71F1))) ^ 0x1);
    pl_reset_model_parts(v0_0);
    (((struct oF0_ushort *)(v0_0))->v) =
        (*(short *)(((((*(signed char *)(((0x71F1 + v0_0) + 0x0))) << 1) +
                      (0xC1505D0 + (((-((((struct oEE_short *)(v0_0))->v))) + 0x8) << 2))) +
                     0x0)));
    pl_reset_model_parts(v0_0);
    if (((*(signed char *)((v0_0 + 0x71F1))) == 0))
        goto L_C089AE4;
    v0_1 = (((struct oEE_short *)(v0_0))->v);
    (((struct oEE_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((int)(short)(v0_1 - 1) > 0))
        goto L_C089AE4;
    *(unsigned char *)((v0_0 + 0xB)) = ((*(signed char *)((v0_0 + 0xB))) + 0x1);
    (((struct o71F3_uchar *)(v0_0))->v) = 0x1;
    goto L_C089AE4;
L_C089A20:;
    v0_1 = (((struct oEE_short *)(v0_0))->v);
    (((struct oEE_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C089AE4;
    *(unsigned char *)((v0_0 + 0xB)) = ((*(signed char *)((v0_0 + 0xB))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = 0x8;
    (((struct oF0_ushort *)(v0_0))->v) =
        (*(short *)(((((-((((struct oEE_short *)(v0_0))->v))) + 0x8) << 2) + 0xC1505D0)));
    (((struct o71F1_uchar *)(v0_0))->v) = 0x0;
    pl_reset_model_parts(v0_0);
    goto L_C089AE4;
L_C0899F8:;
    v0_1 = (((struct oEE_short *)(v0_0))->v);
    (((struct oEE_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C089AE4;
    fx_spawn_valgas_shrinkring(v0_0);
    snd_play_boss_event_se(0x2);
    *(unsigned char *)((v0_0 + 0xB)) = ((*(signed char *)((v0_0 + 0xB))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = 0x1E;
    goto L_C089AE4;
L_C0899EC:;
    *(unsigned char *)((v0_0 + 0xB)) = ((*(signed char *)((v0_0 + 0xB))) + 0x1);
    (((struct oEE_ushort *)(v0_0))->v) = 0x1E;
    goto L_C0899F8;
}

int pl_hitreact_27_phase0(int a4)
{
    int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;

    (((struct o71BC_uchar *)(a4))->v) = 0x2;
    pl_hitreact_calc_launch_velocity(a4);
    (((struct o7205_uchar *)(a4))->v) = 0x0;
    if ((int)(*(signed char *)((a4 + 0x7212))) >= (int)0x10) {
        (((struct oF0_ushort *)(a4))->v) = 0x1F4;
    } else {
        (((struct oF0_ushort *)(a4))->v) = 0xA;
    }
    t1 = *(signed char *)((((((struct oF8_int *)(a4))->v)) + 0x6));
    t2 = 0x60;
    if ((unsigned char)t1 != 0) {
        if ((unsigned char)t1 != 1) {
            if ((unsigned char)t1 != 2) {
                if ((unsigned char)t1 != 3) {
                    t3 = 0x61;
                    if ((unsigned char)t1 != 4) {
                        if ((unsigned char)t1 != 5) {
                            t4 = 0x75;
                            if ((unsigned char)t1 != 6) {
                                t4 = 0x60;
                            }
                            t1 = t4;
                        } else {
                            *(unsigned int *)((a4 + 0x30)) =
                                (((*(int *)((a4 + 0x30))) + 0x8000) & 0xFFFF);
                            t1 = 0x61;
                        }
                        t3 = t1;
                    }
                    t1 = t3;
                } else {
                    *(unsigned int *)((a4 + 0x30)) = (((*(int *)((a4 + 0x30))) + 0x8000) & 0xFFFF);
                    (((struct o7205_uchar *)(a4))->v) = 0x1;
                    t1 = 0x80;
                }
                t3 = t1;
            } else {
                *(unsigned int *)((a4 + 0x30)) = (((*(int *)((a4 + 0x30))) + 0x8000) & 0xFFFF);
                t3 = 0x60;
            }
            t1 = t3;
        } else {
            (((struct o7205_uchar *)(a4))->v) = 0x1;
            t1 = 0x80;
        }
        t2 = t1;
    }
    pl_start_motion(a4, 0x2, t2);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t1 = *(signed char *)((a4 + 0x3));
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) + 0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x160),
        a4 + 0x20);
    if (((int)((((struct o71D4_short *)(a4))->v)) < 0) &&
        (t0 = *(signed char *)((a4 + 0x71F3)), t0 != 0)) {
        pl_set_power_form_off(a4);
        (((struct o7230_uchar *)(a4))->v) = 0x0;
    }
    t0 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
    return (t0 + 0x1);
}

int pl_hitreact_phase4_start_slide(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    register int t6;
    register int t7;

    if ((*(signed char *)((a4 + 0x4))) != 2) {
        pl_start_motion(a4, 0x0, 0x26);
    } else {
        if ((*(signed char *)((a4 + 0x71BC))) == 0) {
            t0 = *(signed char *)((a4 + 0x7217));
            t1 = 0x22;
            if (t0 != 0) {
                t2 = 0x24;
                if (t0 != 1) {
                    t2 = 0x22;
                }
                t1 = t2;
            }
            pl_start_motion(a4, 0x0, t1);
        } else {
            pl_start_motion(a4, 0x0, 0x22);
        }
    }
    t0 = *(signed char *)((a4 + 0x719C));
    t1 = (((struct o7198_short *)(a4))->v);
    t2 = *(int *)(((((*(signed char *)(((0x71A4 + a4) + 0x0))) << 2) +
                    (0xA1234 + (((*(signed char *)((a4 + 0x3))) * 0xB5EC8) + 0xC664B50))) +
                   0x0));
    t3 = (((unsigned short)t1 << 2) << 1);
    t4 = (((signed char)t0 << 2) << 1);
    t5 = ((t2 + (((unsigned short)t1 << 2) << 1)) + (((signed char)t0 << 2) << 1));
    t6 = t0;
    t7 = (*(signed char *)((
        ((t2 + (((unsigned short)t1 << 2) << 1)) + (((signed char)t0 << 2) << 1)) + 0x5)));
    for (;;) {
        if ((*(signed char *)((t5 + 0x4))) != 0) {
            break;
        }
        t6 = (t6 + 0x1);
        t4 = 0xA1234;
        t7 = (t7 + (*(signed char *)((t5 + 0x5))));
        t5 = 0x71A4;
        t5 = (t5 + a4);
        t5 = (*(signed char *)((t5 + 0x0)));
        t5 = (t5 << 2);
        t4 = (t4 + (((*(signed char *)((a4 + 0x3))) * 0xB5EC8) + 0xC664B50));
        t5 = (t5 + t4);
        t3 = ((((struct o7198_short *)(a4))->v));
        t4 = (signed char)t6;
        t5 = (*(int *)((t5 + 0x0)));
        t4 = (t4 << 2);
        t3 = (unsigned short)t3;
        t3 = (t3 << 2);
        t3 = (t3 << 1);
        t4 = (t4 << 1);
        t5 = (t5 + t3);
        t5 = (t5 + t4);
    }
    (((struct oF0_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) - (signed char)t7);
    if ((int)((((struct oF0_short *)(a4))->v)) > 0) {
        (((struct o71A8_uchar *)(a4))->v) = 0x0;
    }
    (((struct o71A9_uchar *)(a4))->v) = (*(signed char *)((a4 + 0xF0)));
    *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
    return pl_hitreact_phase4_slide(a4);
}

int pl_state17_phase0(int a4)
{
    int stk[3];

    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register float F0;
    register float F2;
    register float F3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register float w0_0;
    v0_0 = a4;
    v0_1 = (signed char)(pl_check_dual_button_input(v0_0)) == 0;
    v0_0 = (v0_0);
    if (v0_1)
        goto L_C094FDA;
    v0_2 = pl_try_dual_button_action(v0_0, R5, R6);
    v0_1 = ((signed char)v0_2);
    if (((signed char)v0_2 == 0))
        goto L_C094FDA;
L_C0950D2:;
    return v0_1;
L_C094FDA:;
    v0_1 = (signed char)(pl_check_power_form_attack_input(v0_0, R5, R6)) == 0;
    if (v0_1)
        goto L_C094FF2;
    v0_2 = pl_start_power_form_attack(v0_0, R5, R6);
    v0_1 = ((signed char)v0_2);
    if (((signed char)v0_2 != 0))
        goto L_C0950D2;
L_C094FF2:;
    v0_1 = (signed char)(pl_step_motion(v0_0)) == 0;
    if (v0_1)
        goto L_C0950C6;
    pl_start_motion(v0_0, 0x0, 0x39);
    (((struct o71A9_uchar *)(v0_0))->v) = 0x1;
    (((struct o71A8_uchar *)(v0_0))->v) = 0x1;
    (((struct oEE_ushort *)(v0_0))->v) = 0x6;
    v0_1 = hit_find_interactable_contact(v0_0, 0x5);
    *(unsigned char *)(((int)stk + 8)) = v0_1;
    if (((signed char)v0_1 == 0))
        goto L_C09509A;
    v0_1 = *(signed char *)(((int)stk + 8));
    *(unsigned int *)(((int)stk + 4)) = ((v0_1 - 1) << 2);
    (((struct o24_float *)(v0_0))->v) =
        (hit_get_body_top_or_bottom((*(int *)(((((v0_1 - 1) << 2) + (0x294 + v0_0)) + 0x0))), 0x0));
    *(unsigned int *)(((int)stk + 8)) = (math_angle_between_points_xz(
        (v0_0 + 0x20), ((*(int *)((((0x294 + v0_0) + (*(int *)(((int)stk + 4)))) + 0x0))) + 0x20)));
    *(int *)((int)stk + 0) = (v0_0 + 0x20);
    v0_1 = *(int *)(((int)stk + 8));
    *(unsigned int *)(((int)stk + 4)) = (0x14000 - v0_1);
    w0_0 = ((((struct o20_float *)(v0_0))->v));
    w0_0 = w0_0 + 50.0f * (math_cos_angle16((0x14000 - v0_1)));
    (((struct o20_float *)(v0_0))->v) = w0_0;
    *(int *)((int)stk + 0) = (v0_0 + 0x28);
    w0_0 = ((((struct o28_float *)(v0_0))->v));
    w0_0 = w0_0 + 50.0f * (math_sin_angle16((*(int *)(((int)stk + 4)))));
    (((struct o28_float *)(v0_0))->v) = w0_0;
    *(unsigned char *)((v0_0 + 0xA)) = ((*(signed char *)((v0_0 + 0xA))) + 0x1);
L_C0950C6:;
    return pl_apply_velocity(v0_0);
L_C09509A:;
    pl_start_motion(v0_0, 0x0, 0x3A);
    (((struct o71A9_uchar *)(v0_0))->v) = 0x1;
    (((struct o71A8_uchar *)(v0_0))->v) = 0x1;
    *(unsigned char *)((v0_0 + 0xA)) = 0x2;
    (((struct oF0_ushort *)(v0_0))->v) = 0x0;
    return 0xF0;
}

int fx31_attack_throw_out(int a4, float f4)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = *(int *)((a4 + 0x1C));
    t1 = *(signed char *)((a4 + 0xC));
    if (t1 != 0) {
        if (t1 != 1) {
            if (t1 != 2) {
                t1 = *(signed char *)((a4 + 0xA));
                *(unsigned char *)((a4 + 0xA)) = (t1 + 0x1);
                t2 = (t1 + 0x1);
            } else {
                (((struct o38_float *)(a4))->v) =
                    (((((struct o38_float *)(a4))->v)) + ((((struct o44_float *)(a4))->v)));
                (((struct o3C_float *)(a4))->v) =
                    (((((struct o3C_float *)(a4))->v)) + ((((struct o48_float *)(a4))->v)));
                (((struct o40_float *)(a4))->v) =
                    (((((struct o40_float *)(a4))->v)) + ((((struct o4C_float *)(a4))->v)));
                if (((int)((int)((((struct oF2_short *)(a4))->v)) % (int)0x8)) == 0) {
                    fx_spawn_26(a4);
                }
                t1 = (((struct oF2_short *)(a4))->v);
                (((struct oF2_ushort *)(a4))->v) = (t1 - 1);
                if ((short)(t1 - 1) == 0) {
                    *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
                }
                (((struct o20_float *)(a4))->v) =
                    (((((struct o20_float *)(a4))->v)) +
                     ((((((struct o38_float *)(a4))->v)) - ((((struct o20_float *)(a4))->v))) /
                      10.0f));
                (((struct o24_float *)(a4))->v) =
                    (((((struct o24_float *)(a4))->v)) +
                     ((((((struct o3C_float *)(a4))->v)) - ((((struct o24_float *)(a4))->v))) /
                      10.0f));
                (((struct o28_float *)(a4))->v) =
                    (((((struct o28_float *)(a4))->v)) +
                     ((((((struct o40_float *)(a4))->v)) - ((((struct o28_float *)(a4))->v))) /
                      10.0f));
                t2 = 0x28;
            }
            t1 = t2;
        } else {
            t2 = (((struct oF2_short *)(a4))->v);
            (((struct oF2_ushort *)(a4))->v) = (t2 + 0x1);
            if ((short)(t2 + 0x1) == 19) {
                *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
                (((struct oF2_ushort *)(a4))->v) = 0x3C;
                (((struct o44_float *)(a4))->v) =
                    ((math_sin_angle16((*(int *)((a4 + 0x30))))) * 20.0f);
                (((struct o4C_float *)(a4))->v) =
                    ((math_cos_angle16((*(int *)((a4 + 0x30))))) * 20.0f);
                (((struct o48_float *)(a4))->v) = 0.0f;
            }
            t2 = *(signed char *)((t0 + 0x3));
            thunk_math_mat_get_translate(
                (((((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) + 0xC7E40C4) +
                   0x300) +
                  (short)((short)(*(signed char *)((
                              ((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) +
                               0xC7E40C4) +
                              0x71F1))) *
                          (short)0xDC0)) +
                 0x840),
                a4 + 0x38);
            (((struct o20_float *)(a4))->v) =
                (((((struct o20_float *)(a4))->v)) +
                 ((((((struct o38_float *)(a4))->v)) - ((((struct o20_float *)(a4))->v))) / 5.0f));
            (((struct o24_float *)(a4))->v) =
                (((((struct o24_float *)(a4))->v)) +
                 ((((((struct o3C_float *)(a4))->v)) - ((((struct o24_float *)(a4))->v))) / 5.0f));
            (((struct o28_float *)(a4))->v) =
                (((((struct o28_float *)(a4))->v)) +
                 ((((((struct o40_float *)(a4))->v)) - ((((struct o28_float *)(a4))->v))) / 5.0f));
            t1 = 0x28;
        }
        t2 = t1;
    } else {
        *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
        (((struct oF2_ushort *)(a4))->v) = 0x0;
        t1 = (((struct oF2_short *)(a4))->v);
        (((struct oF2_ushort *)(a4))->v) = (t1 + 0x1);
        if ((short)(t1 + 0x1) == 19) {
            *(unsigned char *)((a4 + 0xC)) = ((*(signed char *)((a4 + 0xC))) + 0x1);
            (((struct oF2_ushort *)(a4))->v) = 0x3C;
            (((struct o44_float *)(a4))->v) = ((math_sin_angle16((*(int *)((a4 + 0x30))))) * 20.0f);
            (((struct o4C_float *)(a4))->v) = ((math_cos_angle16((*(int *)((a4 + 0x30))))) * 20.0f);
            (((struct o48_float *)(a4))->v) = 0.0f;
        }
        t1 = *(signed char *)((t0 + 0x3));
        thunk_math_mat_get_translate(
            (((((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) + 0xC7E40C4) +
               0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) +
                           0xC7E40C4) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x840),
            a4 + 0x38);
        (((struct o20_float *)(a4))->v) =
            (((((struct o20_float *)(a4))->v)) +
             ((((((struct o38_float *)(a4))->v)) - ((((struct o20_float *)(a4))->v))) / 5.0f));
        (((struct o24_float *)(a4))->v) =
            (((((struct o24_float *)(a4))->v)) +
             ((((((struct o3C_float *)(a4))->v)) - ((((struct o24_float *)(a4))->v))) / 5.0f));
        (((struct o28_float *)(a4))->v) =
            (((((struct o28_float *)(a4))->v)) +
             ((((((struct o40_float *)(a4))->v)) - ((((struct o28_float *)(a4))->v))) / 5.0f));
        t2 = 0x28;
    }
    return t2;
}

int ui_entry_draw_playing_slot(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;
    register float u0;
    register float u1;

    t0 = *(signed char *)0xC7F2EE4;
    if ((unsigned char)t0 != 4) {
        return (unsigned char)t0;
    }
    t0 = *(signed char *)0xC7F3073;
    if (((unsigned char)t0 != 1) && ((unsigned char)t0 != 2)) {
        t0 = *(signed char *)0xC7F3076;
        if (t0 == 0) {
            return 0x4A;
        }
        if ((signed char)t0 == ((*(signed char *)((a4 + 0x9))) + 0x1)) {
            u0 = ui_get_text_y_offset();
            t0 = 0x1D;
            if ((*(signed char *)((a4 + 0x9))) == 0) {
                t0 = 0x1;
            }
            return ui_draw_text_stub(0xC154FE4, 0x0, ((float)t0 * 16.0f), (u0 + 16.0f), 1.0f, 1.0f);
        }
        if (((((struct o44_short *)(a4))->v)) != 0) {
            if ((int)((((struct o44_short *)(a4))->v)) > (int)0x1) {
                *(volatile short *)((a4 + 0x44));
                if ((*(signed char *)((a4 + 0x9))) == 0) {
                    t0 = 0xC154FF0;
                } else {
                    t0 = 0xC154FFC;
                }
                t1 = t0;
            } else {
                *(volatile short *)((a4 + 0x44));
                if ((*(signed char *)((a4 + 0x9))) == 0) {
                    t0 = 0xC155014;
                } else {
                    t0 = 0xC15501C;
                }
                t1 = t0;
            }
            sprintf(0xC7F36B8, t1, (int)*(short *)(a4 + 0x44)); /* "%1d WIN(S)" */
            u0 = ui_get_text_y_offset();
            u1 = (float)(((short)(*(signed char *)((a4 + 0x9))) * (short)0x13) + 0x1);
            return ui_draw_text_stub(0xC7F36B8, 0x0, (u1 * 16.0f), (u0 + 16.0f), 1.0f, 1.0f);
        }
        return 0x44;
    }
    t0 = *(signed char *)((a4 + 0x9));
    if (((unsigned char)(*(signed char *)0xC7F3071) - 1) != t0) {
        return t0;
    }
    {
        /* the run's time: two laps (minutes, seconds, frames at +0x12 and +0x18) added, carried at 60, the frames
           shown as hundredths: "TIME %2d'%02d`%02d" */
        short *lap = (short *)(a4 + 0x12);
        short min = lap[0] + lap[3];
        short sec = lap[1] + lap[4];
        short fr = lap[2] + lap[5];

        if (fr >= 60) {
            sec++;
            fr -= 60;
        }
        if (sec >= 60) {
            min++;
            sec -= 60;
        }
        sprintf(0xC7F36B8, *(signed char *)(a4 + 0x9) == 0 ? 0xC154FB4 : 0xC154FC8, (int)min,
                (int)sec, (int)((float)fr * 1.66666591f));
    }
    u0 = ui_get_text_y_offset();
    u1 = (float)(((short)(*(signed char *)((a4 + 0x9))) * (short)0x13) + 0x1);
    return ui_draw_text_stub(0xC7F36B8, 0x0, (u1 * 16.0f), (u0 + 16.0f), 1.0f, 1.0f);
}
