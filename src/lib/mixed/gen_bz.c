/* Straight-line functions with calls and guards (batch gen_bz): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_uchar { unsigned char v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o10_float { char p[0x10]; float v; };
struct o101_uchar { char p[0x101]; unsigned char v; };
struct o102_uchar { char p[0x102]; unsigned char v; };
struct o14_float { char p[0x14]; float v; };
struct o18_float { char p[0x18]; float v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o24_float { char p[0x24]; float v; };
struct o28_float { char p[0x28]; float v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o308_int { char p[0x308]; int v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o5C_float { char p[0x5C]; float v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71BC_uchar { char p[0x71BC]; unsigned char v; };
struct o7223_uchar { char p[0x7223]; unsigned char v; };
struct o7254_float { char p[0x7254]; float v; };
struct o7258_float { char p[0x7258]; float v; };
struct o8_float { char p[0x8]; float v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
int pl_boss_state33_run(int, int, int, int);
int menu_check_start_for_mode(void);
int stage_type01_free_init(int);
int stage_type02_break_finish(int, int, int, int);
int ui_entry_draw_blinking_start_a(int);
int ui_entry_draw_blinking_start_b(int);
int fx_spawn_ayame_atk_flash(int);
int menu_vs_announce_names(void);
int menu_vs_intro_step(void);
int obj_destroy(int);
int pl_angle_to_opponent(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_apply_velocity(int);
int pl_change_state(int, int, int);
int pl_end_action_choose_state(int);
int pl_end_action_reset(int);
int pl_garuda_mode13_phase0(int);
int pl_garuda_mode13_phase1(int);
int pl_gunrock_mode01_03_update_v0(int);
int pl_gunrock_mode01_03_update_v1(int);
int pl_gunrock_mode11_phase0(int);
int pl_gunrock_mode11_phase1(int);
int pl_gunrock_start_motion_reset_slots(int, int, int);
int pl_gunrock_wait_anim_end(int);
int pl_mode08_09_update_v1(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_step_motion_owner(int);
int pl_timer_arm_forever(int);
int snd_play_char_voice(int, int);
int stage_type01_init_kind_row(int);
int stage_type01_init_move_vector(int);
int stage_type01_reset_anim_from_kind(int);
int stage_type02_start_thrown(int);
int ui_draw_please_wait(int);
int pl_jack_mode11_finish(int a4);
int pl_garuda_attack_kind7_phase3(int a4);
int math_acos_angle16(float f4);
int pl_garuda_attack_kind7_phase4(int a4);
int menu_vs_screen_dispatch(int a4, int a5, int a6, int a7);
int pl_ayame_state31_phase0(int a4);
int pl_valgas_victim_phase0(int a4);
int pl_hitreact_07_phase0(int a4);
int pl_hitreact_20_phase0(int a4);
int pl_mode15_cls14_f1_phase1(int a4);
int pl_rouge_state31_phase0(int a4);
int pl_rouge_victim_phase1(int a4);
int pl_valgas_victim_phase1(int a4);
int pl_boss_state33_phase0(int a4);
int pl_hitreact_09_phase1(int a4);
int pl_hitreact_16_phase2(int a4);
int pl_hitreact_20_phase1(int a4);
int pl_jack_state12_phase0(int a4);
int pl_gunrock_state12_phase0(int a4);
int pl_garuda_state22_phase0(int a4);
int pl_rouge_attack_kind3_phase1(int a4);
int pl_valgas_state22_phase0(int a4);
int pl_hitreact_14_phase1(int a4);
int pl_hitreact_15_phase2(int a4);
int ui_entry_draw_empty_slot(int a4);
int ui_entry_draw_waiting_slot(int a4);
int pl_wangtang_attack_kind68_phase9(int a4);
int pl_garuda_special_id6_phase1(int a4);
int pl_garuda_special_id7_phase1(int a4);
int nl_set_light_direction_offset(float f4, float f5, float f6);
int pl_gunrock_special2_phase4(int a4);
int pl_garuda_special_id2_phase3(int a4);
int pl_rouge_attack_kind1_phase3(int a4);
int pl_rouge_attack_kind3_phase3(int a4);
int pl_hitreact_19_phase3(int a4);
int pl_hitreact_20_phase4(int a4);
int pl_hitreact_21_phase3(int a4);
int pl_hitreact_27_phase2(int a4);
int fx_stage_model_fade_phase1(int a4);
int pl_jack_state31_phase0(int a4);
int pl_kraken_mode07_phase2(int a4);
int pl_kraken_attack_kind3_phase2(int a4);
int pl_kraken_attack_kind78_phase6(int a4);
int pl_valgas_state31_phase0(int a4);
int ui_entry_draw_continue_slot(int a4);
int pl_ryoma_victim_phase0(int a4);
int pl_gunrock_mode11_update(int a4);
int pl_gunrock_state31_phase0(int a4);
int pl_garuda_special_id0_phase3(int a4);
int stage_type02_mode_01_shake(int a4, int a5, int a6, int a7);
int pl_ayame_state31_phase1(int a4);
int pl_gunrock_mode08_09_update(int a4, int a5, int a6, int a7);
int menu_stage_select_auto_start(void);
int obj_can_interact_rule1(int a4, int a5);
int obj_can_interact_rule2(int a4, int a5);
int obj_can_interact_rule11(int a4, int a5);
int game_mode5_continue_menu_dispatch(void);
int pl_gunrock_mode01_03_update(int a4);
int pl_garuda_mode13_update(int a4);
int obj_can_interact_rule5(int a4);
int obj_can_interact_rule6(int a4);
int stage_type01_mode_00_free(int a4, int a5, int a6, int a7);
int stage_type01_mode_12(int a4, int a5, int a6, int a7);
int stage_type01_mode_10(int a4, int a5, int a6, int a7);
int stage_type01_mode_11(int a4, int a5, int a6, int a7);
int stage_type02_mode_00_free(int a4, int a5, int a6, int a7);
int stage_type02_mode_04_dropped(int a4, int a5, int a6, int a7);
int stage_type02_mode_02_break(int a4, int a5, int a6, int a7);
int stage_type04_mode_00_spin(int a4);
int attract_logo_screen_end(void);
int pl_falcon_victim_phase0(int a4);
int pl_jack_victim_phase0(int a4);
int pl_rouge_victim_phase0(int a4);
int pl_rouge_victim_phase3(int a4);
int obj_can_interact_rule0(int a4);
int pl_state33_phase0(int a4, int a5, int a6, int a7);
int fx_stage_model_fade_phase0(int a4);
int game_mode6_advance_a(void);
int game_mode6_advance_b(void);
int pl_kraken_attack_kind5_phase4(int a4);
int pl_kraken_attack_kind3_phase3(int a4);
int pl_kraken_attack_kind78_phase7(int a4);
int pl_boss_attack10_phase2_miss(int a4);
int pl_boss_attack10_phase7(int a4);
int obj_can_interact_rule9(int a4);
int attract_ranking_scene_end(void);
int obj_can_interact_rule7(int a4);
int fx_stage_model_fade_phase2(int a4);
int pl_kraken_special_id3_phase5(int a4);
int pl_valgas_transform_phase4(int a4);
int pl_state33_phase1(int a4);
int pl_boss_state33_step0(int a4, int a5, int a6, int a7);
int fx08_destroy(int a4);
int obj_can_interact_rule10(void);
int stage_type01_mode_06_thrown(void);
int stage_type01_mode_07_thrown(void);
int stage_type01_mode_08_thrown(void);
int stage_type01_mode_09_thrown(void);
void stage_type12_mode_00_noop(void);
void stage_type08_mode_00_noop(void);
void attract_press_start_noop_stub_b(void);

int pl_jack_mode11_finish(int a4)
{
    register int t2;

    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t2 = pl_step_motion(a4);
    if ((signed char)t2 != 0) {
        *(unsigned int *)((a4 + 0x30)) = (unsigned short)((*(int *)((a4 + 0x30))) + 0x8000);
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t2;
}

int pl_garuda_attack_kind7_phase3(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        pl_start_motion(a4, 0x1, 0x6A);
        t0 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int math_acos_angle16(float f4)
{
    register int t0;

    if (_builtin_fabsf(f4) > 1.0f) {
        return 0x0;
    }
    t0 = ((int (*)(float))(0xC0DF2E0))(f4);
    return (((-t0) + 0x4000) & 0xFFFF);
}

int pl_garuda_attack_kind7_phase4(int a4)
{
    register int t0;
    register int t1;

    pl_apply_motion_translation(a4);
    t0 = pl_step_motion(a4);
    t1 = (signed char)t0;
    if ((signed char)t0 != 0) {
        (((struct o3C_float *)(a4))->v) = ((((struct o0_float *)0xC07C434)->v));
        (((struct o48_float *)(a4))->v) = ((((struct o4_float *)0xC07C434)->v));
        t0 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int menu_vs_screen_dispatch(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)0xC7F2EE6;
    if ((unsigned char)t0 != 0) {
        if ((unsigned char)t0 != 1) {
            (((struct o0_uchar *)0xC7F2EE5)->v) = ((*(signed char *)0xC7F2EE5) + 0x1);
            (((struct o1_uchar *)0xC7F2EE5)->v) = 0x0;
        } else {
            menu_vs_announce_names();
        }
    } else {
        menu_vs_intro_step();
    }
    return menu_check_start_for_mode();
}

int pl_ayame_state31_phase0(int a4)
{
    register int t3;

    pl_timer_arm_forever(a4);
    pl_start_motion(a4, 0x3, 0x7);
    fx_spawn_ayame_atk_flash(a4);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t3 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t3 + 0x1);
    return (t3 + 0x1);
}

int pl_valgas_victim_phase0(int a4)
{
    register int t6;

    if ((*(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9))) != 2) {
        pl_end_action_choose_state(a4);
    }
    t6 = (((struct o719E_short *)(a4))->v);
    if ((unsigned short)t6 == 55) {
        return snd_play_char_voice(a4, 0xA);
    }
    return (unsigned short)t6;
}

int pl_hitreact_07_phase0(int a4)
{
    *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
    (((struct oEC_ushort *)(a4))->v) = 0x78;
    (((struct oEE_ushort *)(a4))->v) = 0x0;
    (((struct o7254_float *)(a4))->v) = ((((struct o20_float *)(a4))->v));
    (((struct o7258_float *)(a4))->v) = ((((struct o28_float *)(a4))->v));
    (((struct o101_uchar *)(a4))->v) = 0x0;
    (((struct o102_uchar *)(a4))->v) = 0x0;
    return 0x102;
}

int pl_hitreact_20_phase0(int a4)
{
    register int t1;

    pl_start_motion(a4, 0x2, 0xBD);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    (((struct o71BC_uchar *)(a4))->v) = 0x2;
    (((struct oEC_ushort *)(a4))->v) = 0x4B;
    t1 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
    return (t1 + 0x1);
}

int pl_mode15_cls14_f1_phase1(int a4)
{
    register int t0;
    register int t1;

    t0 = (((struct oEE_short *)(a4))->v);
    (((struct oEE_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEE;
    if ((short)(t0 - 1) == 0) {
        pl_start_motion(a4, 0x2, 0x66);
        *(unsigned int *)((a4 + 0x2C)) = 0x0;
        t0 = *(signed char *)((a4 + 0xC));
        *(unsigned char *)((a4 + 0xC)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_rouge_state31_phase0(int a4)
{
    register int t2;

    *(unsigned int *)((a4 + 0x30)) = (pl_angle_to_opponent(a4));
    pl_start_motion(a4, 0x3, 0x7);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_rouge_victim_phase1(int a4)
{
    pl_step_motion_owner(a4);
    pl_apply_motion_translation(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_change_state(a4, 0xF, 0x0);
    }
    return 0x71AA;
}

int pl_valgas_victim_phase1(int a4)
{
    pl_step_motion_owner(a4);
    pl_apply_motion_translation(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_change_state(a4, 0xF, 0x0);
    }
    return 0x71AA;
}

int pl_boss_state33_phase0(int a4)
{
    register int t2;

    pl_start_motion(a4, 0x3, 0x0);
    snd_play_char_voice(a4, 0x1);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_hitreact_09_phase1(int a4)
{
    register int t1;

    pl_step_motion(a4);
    t1 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t1 - 1);
    if ((short)(t1 - 1) == 0) {
        return pl_change_state(a4, 0x18, 0x0);
    }
    return 0xEC;
}

int pl_hitreact_16_phase2(int a4)
{
    pl_apply_motion_translation(a4);
    pl_step_motion(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_change_state(a4, 0xF, 0x1);
    }
    return 0x71AA;
}

int pl_hitreact_20_phase1(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct o48_float *)(a4))->v) = (*(float *)0xC091664);
        t0 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_jack_state12_phase0(int a4)
{
    register int t2;

    pl_start_motion(a4, 0x3, ((((*(signed char *)((a4 + 0xB))) == 0)) ? 1 : 0));
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xA));
    *(unsigned char *)((a4 + 0xA)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_gunrock_state12_phase0(int a4)
{
    register int t2;

    pl_start_motion(a4, 0x3, ((((*(signed char *)((a4 + 0xB))) == 0)) ? 1 : 0));
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xA));
    *(unsigned char *)((a4 + 0xA)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_garuda_state22_phase0(int a4)
{
    register int t2;

    pl_start_motion(a4, 0x3, ((((*(signed char *)((a4 + 0xB))) == 0)) ? 1 : 0));
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xA));
    *(unsigned char *)((a4 + 0xA)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_rouge_attack_kind3_phase1(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
        return pl_start_motion(a4, 0x0, 0x8);
    }
    return (signed char)t0;
}

int pl_valgas_state22_phase0(int a4)
{
    register int t2;

    pl_start_motion(a4, 0x3, ((((*(signed char *)((a4 + 0xB))) == 0)) ? 1 : 0));
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t2 = *(signed char *)((a4 + 0xA));
    *(unsigned char *)((a4 + 0xA)) = (t2 + 0x1);
    return (t2 + 0x1);
}

int pl_hitreact_14_phase1(int a4)
{
    register int t1;

    pl_apply_motion_translation(a4);
    t1 = pl_step_motion(a4);
    if ((signed char)t1 != 0) {
        return pl_change_state(a4, 0x18, 0x0);
    }
    return (signed char)t1;
}

int pl_hitreact_15_phase2(int a4)
{
    register int t1;

    pl_apply_motion_translation(a4);
    t1 = pl_step_motion(a4);
    if ((signed char)t1 != 0) {
        return pl_change_state(a4, 0xF, 0x0);
    }
    return (signed char)t1;
}

int ui_entry_draw_empty_slot(int a4)
{
    int t1;

    if (((*(signed char *)0xC7F306F) == 0) && (t1 = *(signed char *)0xC7F306E, t1 == 0)) {
        return ui_entry_draw_blinking_start_a((*(signed char *)((a4 + 0x9))));
    }
    return ui_draw_please_wait((*(signed char *)((a4 + 0x9))));
}

int ui_entry_draw_waiting_slot(int a4)
{
    int t1;

    if (((*(signed char *)0xC7F306F) == 0) && (t1 = *(signed char *)0xC7F306E, t1 == 0)) {
        return ui_entry_draw_blinking_start_b((*(signed char *)((a4 + 0x9))));
    }
    return ui_draw_please_wait((*(signed char *)((a4 + 0x9))));
}

int pl_wangtang_attack_kind68_phase9(int a4)
{
    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_end_action_choose_state(a4);
    }
    return 0x71AA;
}

int pl_garuda_special_id6_phase1(int a4)
{
    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_end_action_choose_state(a4);
    }
    return 0x71AA;
}

int pl_garuda_special_id7_phase1(int a4)
{
    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        return pl_end_action_choose_state(a4);
    }
    return 0x71AA;
}

int nl_set_light_direction_offset(float f4, float f5, float f6)
{
    (((struct o10_float *)0xC346880)->v) = (((((struct o0_float *)0xC346880)->v)) + f4);
    (((struct o14_float *)0xC346880)->v) = (((((struct o4_float *)0xC346880)->v)) + f5);
    (((struct o18_float *)0xC346880)->v) = (((((struct o8_float *)0xC346880)->v)) + f6);
    (((struct o20_float *)0xC346880)->v) = f4;
    (((struct o24_float *)0xC346880)->v) = f5;
    (((struct o28_float *)0xC346880)->v) = f6;
    return 0x8;
}

int pl_gunrock_special2_phase4(int a4)
{
    register int t1;

    pl_apply_motion_translation(a4);
    t1 = pl_step_motion(a4);
    if ((signed char)t1 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t1;
}

int pl_garuda_special_id2_phase3(int a4)
{
    register int t1;

    pl_apply_motion_translation(a4);
    t1 = pl_step_motion(a4);
    if ((signed char)t1 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t1;
}

int pl_rouge_attack_kind1_phase3(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        (((struct o7223_uchar *)(a4))->v) = 0x0;
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t0;
}

int pl_rouge_attack_kind3_phase3(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        (((struct o7223_uchar *)(a4))->v) = 0x0;
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t0;
}

int pl_hitreact_19_phase3(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_change_state(a4, 0xD, 0x0);
    }
    return (signed char)t0;
}

int pl_hitreact_20_phase4(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_change_state(a4, 0xD, 0x0);
    }
    return (signed char)t0;
}

int pl_hitreact_21_phase3(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_change_state(a4, 0xF, 0x0);
    }
    return (signed char)t0;
}

int pl_hitreact_27_phase2(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_change_state(a4, 0xF, (*(signed char *)((a4 + 0x7205))));
    }
    return (signed char)t0;
}

int fx_stage_model_fade_phase1(int a4)
{
    register int t0;

    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 + 0x1);
    if ((short)(t0 + 0x1) == 5) {
        *(unsigned char *)((a4 + 0x8)) = ((*(signed char *)((a4 + 0x8))) + 0x1);
    }
    (((struct o5C_float *)(a4))->v) = (((((struct o5C_float *)(a4))->v)) - 0.099999994f);
    return 0x5C;
}

int pl_jack_state31_phase0(int a4)
{
    register int t1;

    pl_start_motion(a4, 0x3, 0x7);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t1 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
    return (t1 + 0x1);
}

int pl_kraken_mode07_phase2(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return pl_apply_motion_translation(a4);
}

int pl_kraken_attack_kind3_phase2(int a4)
{
    register int t4;
    register int t3;

    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t4 = 0x71AA;
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        t3 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t3 + 0x1);
        t4 = (t3 + 0x1);
    }
    return t4;
}

int pl_kraken_attack_kind78_phase6(int a4)
{
    register int t4;
    register int t3;

    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t4 = 0x71AA;
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        t3 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t3 + 0x1);
        t4 = (t3 + 0x1);
    }
    return t4;
}

int pl_valgas_state31_phase0(int a4)
{
    register int t1;

    pl_start_motion(a4, 0x3, 0x7);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t1 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
    return (t1 + 0x1);
}

int ui_entry_draw_continue_slot(int a4)
{
    int t1;

    if (((*(signed char *)0xC7F306F) == 0) && (t1 = *(signed char *)0xC7F306E, t1 == 0)) {
        return 0x42;
    }
    return ui_draw_please_wait((*(signed char *)((a4 + 0x9))));
}

int pl_ryoma_victim_phase0(int a4)
{
    register int t2;

    pl_step_motion_owner(a4);
    t2 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t2 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t2;
}

int pl_gunrock_mode11_update(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0xA));
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                return t0;
            }
            return pl_gunrock_wait_anim_end(a4);
        }
        return pl_gunrock_mode11_phase1(a4);
    }
    return pl_gunrock_mode11_phase0(a4);
}

int pl_gunrock_state31_phase0(int a4)
{
    register int t1;

    pl_gunrock_start_motion_reset_slots(a4, 0x3, 0x7);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    t1 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
    return (t1 + 0x1);
}

int pl_garuda_special_id0_phase3(int a4)
{
    register int t0;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        return pl_end_action_choose_state(a4);
    }
    return (signed char)t0;
}

int stage_type02_mode_01_shake(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                return t0;
            }
            return ((int (*)(int, int, int, int))(0xC0AE488))(a4, a5, a6, a7);
        }
        return ((int (*)(int, int, int, int))(0xC0AE3EC))(a4, a5, a6, a7);
    }
    return ((int (*)(int, int, int, int))(0xC0AE3E4))(a4, a5, a6, a7);
}

int pl_ayame_state31_phase1(int a4)
{
    register int t0;
    register int t1;

    t0 = pl_step_motion(a4);
    t1 = (signed char)t0;
    if ((signed char)t0 != 0) {
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_gunrock_mode08_09_update(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x721E));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return pl_mode08_09_update_v1(a4);
    }
    return ((int (*)(int, int, int, int))(0xC077DB2))(a4, a5, a6, a7);
}

int menu_stage_select_auto_start(void)
{
    if ((unsigned char)(*(signed char *)0xC7F2EE7) == 0) {
        (((struct o0_uchar *)0xC7F2EE6)->v) = 0x2;
    } else {
        (((struct o0_uchar *)0xC7F2EE6)->v) = 0x1;
    }
    (((struct o1_uchar *)0xC7F2EE6)->v) = 0x0;
    return 0x0;
}

int obj_can_interact_rule1(int a4, int a5)
{
    int t1;

    if (((*(signed char *)((((signed char)a5 + (0x310 + a4)) + 0x0))) != 0) && (t1 = *(signed char *)((a4 + 0x4)), t1 == 2)) {
        return 0x1;
    }
    return 0x0;
}

int obj_can_interact_rule2(int a4, int a5)
{
    int t1;

    if (((*(signed char *)((((signed char)a5 + (0x310 + a4)) + 0x0))) != 0) && (t1 = *(signed char *)((a4 + 0x4)), t1 == 3)) {
        return 0x1;
    }
    return 0x0;
}

int obj_can_interact_rule11(int a4, int a5)
{
    int t1;

    if (((*(signed char *)((((signed char)a5 + (0x310 + a4)) + 0x0))) != 0) && (t1 = *(signed char *)((a4 + 0x4)), t1 == 4)) {
        return 0x1;
    }
    return 0x0;
}

int game_mode5_continue_menu_dispatch(void)
{
    register int t0;

    t0 = *(signed char *)0xC7F302E;
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(void))(0xC0546C6))();
    }
    return ((int (*)(void))(0xC0546B6))();
}

int pl_gunrock_mode01_03_update(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x721E));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return pl_gunrock_mode01_03_update_v1(a4);
    }
    return pl_gunrock_mode01_03_update_v0(a4);
}

int pl_garuda_mode13_update(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x721E));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return pl_garuda_mode13_phase1(a4);
    }
    return pl_garuda_mode13_phase0(a4);
}

int obj_can_interact_rule5(int a4)
{
    int t1;
    register int t2;

    if (((*(signed char *)((a4 + 0x4))) == 1) && (t1 = (((struct o308_int *)(a4))->v), t2 = *(signed char *)((t1 + 0xB)), t2 != 0)) {
        return 0x1;
    }
    return 0x0;
}

int obj_can_interact_rule6(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x4));
    if (t0 != 1) {
        if (t0 == 6) {
            return 0x1;
        }
        return 0x0;
    }
    return 0x1;
}

int stage_type01_mode_00_free(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0AD2F2))(a4, a5, a6, a7);
    }
    return stage_type01_free_init(a4);
}

int stage_type01_mode_12(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0AD91C))(a4, a5, a6, a7);
    }
    return stage_type01_init_move_vector(a4);
}

int stage_type01_mode_10(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0ADAA6))(a4, a5, a6, a7);
    }
    return stage_type01_init_kind_row(a4);
}

int stage_type01_mode_11(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0ADC60))(a4, a5, a6, a7);
    }
    return stage_type01_reset_anim_from_kind(a4);
}

int stage_type02_mode_00_free(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0AE258))(a4, a5, a6, a7);
    }
    return ((int (*)(int, int, int, int))(0xC0AE224))(a4, a5, a6, a7);
}

int stage_type02_mode_04_dropped(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return ((int (*)(int, int, int, int))(0xC0AE682))(a4, a5, a6, a7);
    }
    return stage_type02_start_thrown(a4);
}

int stage_type02_mode_02_break(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        return stage_type02_break_finish(a4, a5, a6, a7);
    }
    return ((int (*)(int, int, int, int))(0xC0AE4B2))(a4, a5, a6, a7);
}

int stage_type04_mode_00_spin(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x30E));
    if (t0 == 1) {
        *(unsigned int *)((a4 + 0x30)) = (unsigned short)((*(int *)((a4 + 0x30))) + 0x16C);
    }
    return t0;
}

int attract_logo_screen_end(void)
{
    (((struct o0_uchar *)0xC7F2EE5)->v) = ((*(signed char *)0xC7F2EE5) + 0x1);
    (((struct o3_uchar *)0xC7F2EE5)->v) = 0x0;
    (((struct o2_uchar *)0xC7F2EE5)->v) = 0x0;
    (((struct o1_uchar *)0xC7F2EE5)->v) = 0x0;
    return 0x0;
}

int pl_falcon_victim_phase0(int a4)
{
    register int t1;

    t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t1 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t1;
}

int pl_jack_victim_phase0(int a4)
{
    register int t1;

    t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t1 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t1;
}

int pl_rouge_victim_phase0(int a4)
{
    register int t1;

    t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t1 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t1;
}

int pl_rouge_victim_phase3(int a4)
{
    register int t1;

    t1 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x9));
    if (t1 != 2) {
        return pl_end_action_choose_state(a4);
    }
    return t1;
}

int obj_can_interact_rule0(int a4)
{
    if ((*(signed char *)((a4 + 0x2DA))) == 1) {
        return 0x0;
    }
    return 0x1;
}

int pl_state33_phase0(int a4, int a5, int a6, int a7)
{
    register int t1;

    t1 = *(int *)((0xC339230 + ((*(signed char *)((a4 + 0x4))) << 2)));
    return ((int (*)(int, int, int, int))(t1))(a4, a5, a6, a7);
}

int fx_stage_model_fade_phase0(int a4)
{
    *(unsigned char *)((a4 + 0x8)) = ((*(signed char *)((a4 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(a4))->v) = 0x0;
    return 0xEC;
}

int game_mode6_advance_a(void)
{
    (((struct o0_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F302D) + 0x1);
    (((struct o1_uchar *)0xC7F302D)->v) = 0x0;
    return 0x0;
}

int game_mode6_advance_b(void)
{
    (((struct o0_uchar *)0xC7F302D)->v) = ((*(signed char *)0xC7F302D) + 0x1);
    (((struct o1_uchar *)0xC7F302D)->v) = 0x0;
    return 0x0;
}

int pl_kraken_attack_kind5_phase4(int a4)
{
    (((struct o7223_uchar *)(a4))->v) = 0x0;
    return pl_end_action_choose_state(a4);
}

int pl_kraken_attack_kind3_phase3(int a4)
{
    (((struct o7223_uchar *)(a4))->v) = 0x0;
    return pl_end_action_choose_state(a4);
}

int pl_kraken_attack_kind78_phase7(int a4)
{
    (((struct o7223_uchar *)(a4))->v) = 0x0;
    return pl_end_action_choose_state(a4);
}

int pl_boss_attack10_phase2_miss(int a4)
{
    (((struct o7223_uchar *)(a4))->v) = 0x0;
    return pl_end_action_reset(a4);
}

int pl_boss_attack10_phase7(int a4)
{
    (((struct o7223_uchar *)(a4))->v) = 0x0;
    return pl_end_action_reset(a4);
}

int obj_can_interact_rule9(int a4)
{
    return ((((*(signed char *)((a4 + 0x2D9))) == 0)) ? 1 : 0);
}

int attract_ranking_scene_end(void)
{
    (((struct o0_uchar *)0xC7F2EE5)->v) = 0x0;
    (((struct o1_uchar *)0xC7F2EE5)->v) = 0x0;
    (((struct o2_uchar *)0xC7F2EE5)->v) = 0x0;
    return 0x0;
}

int obj_can_interact_rule7(int a4)
{
    return ((((*(signed char *)((a4 + 0x4))) == 1)) ? 1 : 0);
}

int fx_stage_model_fade_phase2(int a4)
{
    return obj_destroy(a4);
}

int pl_kraken_special_id3_phase5(int a4)
{
    return pl_end_action_choose_state(a4);
}

int pl_valgas_transform_phase4(int a4)
{
    return pl_step_motion(a4);
}

int pl_state33_phase1(int a4)
{
    return pl_end_action_choose_state(a4);
}

int pl_boss_state33_step0(int a4, int a5, int a6, int a7)
{
    return pl_boss_state33_run(a4, a5, a6, a7);
}

int fx08_destroy(int a4)
{
    return obj_destroy(a4);
}

int obj_can_interact_rule10(void)
{
    return 0x1;
}

int stage_type01_mode_06_thrown(void)
{
    return ((int (*)(void))(0xC0AD744))();
}

int stage_type01_mode_07_thrown(void)
{
    return ((int (*)(void))(0xC0AD744))();
}

int stage_type01_mode_08_thrown(void)
{
    return ((int (*)(void))(0xC0AD766))();
}

int stage_type01_mode_09_thrown(void)
{
    return ((int (*)(void))(0xC0AD766))();
}

void stage_type12_mode_00_noop(void)
{
    
}

void stage_type08_mode_00_noop(void)
{
    
}

void attract_press_start_noop_stub_b(void)
{
    
}
