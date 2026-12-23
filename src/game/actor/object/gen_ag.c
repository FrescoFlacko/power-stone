/* Straight-line functions with calls and guards (batch gen_ag): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_int {
    int v;
};
struct o0_uchar {
    unsigned char v;
};
struct o0_uint {
    unsigned int v;
};
struct o1_uchar {
    char p[0x1];
    unsigned char v;
};
struct o10_short {
    char p[0x10];
    short v;
};
struct o10_ushort {
    char p[0x10];
    unsigned short v;
};
struct o105_uchar {
    char p[0x105];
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
struct o12_ushort {
    char p[0x12];
    unsigned short v;
};
struct o15_uchar {
    char p[0x15];
    unsigned char v;
};
struct o2_uchar {
    char p[0x2];
    unsigned char v;
};
struct o24_float {
    char p[0x24];
    float v;
};
struct o29_uchar {
    char p[0x29];
    unsigned char v;
};
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o3_uchar {
    char p[0x3];
    unsigned char v;
};
struct o4_int {
    char p[0x4];
    int v;
};
struct o4_uchar {
    char p[0x4];
    unsigned char v;
};
struct o4_uint {
    char p[0x4];
    unsigned int v;
};
struct o5_uchar {
    char p[0x5];
    unsigned char v;
};
struct o6_uchar {
    char p[0x6];
    unsigned char v;
};
struct o6C_float {
    char p[0x6C];
    float v;
};
struct o7_uchar {
    char p[0x7];
    unsigned char v;
};
struct o70_float {
    char p[0x70];
    float v;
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
struct o71A8_uchar {
    char p[0x71A8];
    unsigned char v;
};
struct o71A9_uchar {
    char p[0x71A9];
    unsigned char v;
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
struct o720C_ushort {
    char p[0x720C];
    unsigned short v;
};
struct o7214_uchar {
    char p[0x7214];
    unsigned char v;
};
struct o7215_uchar {
    char p[0x7215];
    unsigned char v;
};
struct o7223_uchar {
    char p[0x7223];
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
struct o7241_uchar {
    char p[0x7241];
    unsigned char v;
};
struct o7244_int {
    char p[0x7244];
    int v;
};
struct o7244_uint {
    char p[0x7244];
    unsigned int v;
};
struct o72B0_uchar {
    char p[0x72B0];
    unsigned char v;
};
struct o74_float {
    char p[0x74];
    float v;
};
struct o8_int {
    char p[0x8];
    int v;
};
struct o8_uchar {
    char p[0x8];
    unsigned char v;
};
struct o8_uint {
    char p[0x8];
    unsigned int v;
};
struct o9_uchar {
    char p[0x9];
    unsigned char v;
};
struct oA_uchar {
    char p[0xA];
    unsigned char v;
};
struct oB_uchar {
    char p[0xB];
    unsigned char v;
};
struct oC_uchar {
    char p[0xC];
    unsigned char v;
};
struct oC_uint {
    char p[0xC];
    unsigned int v;
};
struct oD_uchar {
    char p[0xD];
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
int pause_menu_init(int);
int pause_pad_lost_reset(void);
int pause_menu_update(int, int, int);
int pause_pad_lost_update(void);
extern int title_screen_update_intro();
int fx_spawn_state11_accent(int, int);
int fx_spawn_ground_burst(int, int);
int game_frame_noop_hook(void);
int game_is_battle_active(void);
int obj_update_matrices_class(int);
int fxslot_setup_scene_lights(int, int);
int fxslot_update_all(void);
int game_request_exit(int);
int pl_boss_update_limits(int);
int pl_boss_calc_opponent_side(int);
int pl_boss_attack9(int);
int pl_boss_attack10(int, int, int, int);
int pl_boss_update_action_f721e(int);
int pl_boss_update_state(int);
extern int pl_state29_update();
int pl_set_tint_magenta(int);
int pl_set_tint_orange(int);
int pl_set_tint_cyan(int);
int pl_set_tint_cycle(int);
int snd_play_floor_impact_se(int, int);
int fx_spawn_boss_beam(int, int, int, int, int, int, int, int, int, int, int);
extern int fx_spawn_boss_shot();
int fx_spawn_boss_shockwave(int, int, int, int, int, int, int, int);
int fx_spawn_boss_slant_beam(int, int);
int game_get_omake_mode(void);
int game_pause_vibration_and_music(void);
int game_play_request_exit(int);
int menu_option_open_page(int);
int input_get_start_trigger_sides(void);
int _modlu(void);
int _quick_odd_mvn(void);
int bgm_stop_all(void);
int cam_init_records(void);
int cam_request_mode(int, int, int);
int cam_update_view_matrices(void);
int fx_spawn_boss_target_beam(int);
int game_draw_frame(void);
int game_play_dispatch_state(void);
int game_reset_objects(void);
int input_get_active_pads_mask(void);
int input_get_start_pressed_pad(void);
int math_atan_angle16(float);
int math_mat_transform_point(int, int);
float math_rand_float(void);
float math_signed_sqrt(float);
int math_vec3_sub(int, int, int);
int obj_tick_class(int);
int pl_apply_motion_translation(int);
int pl_clear_tint_flag(int);
int pl_end_action_reset(int);
int pl_mash_reduce_counter(int, int);
int pl_rel_angle_to_linked(int);
int pl_start_motion(int, int, int);
extern int pl_state_dispatch_720a();
int pl_step_motion(int);
int pl_update_camera_side_flag(int);
int pl_update_pos_delta(int);
int snd_play_char_voice(int, int);
int snd_play_side_se(int, int);
int thunk_hit_load_object_table(void);
int thunk_bgm_unduck(void);
extern int ui_draw_challenger_info();
extern int ui_draw_win_counts_both();
int pl_boss_attack_dispatch(int a4, int a5, int a6, int a7);
int game_play_step(void);
int pl_boss_update_frame(int a4);
int menu_title_intro_update(int a4, int a5, float f4);

int pl_boss_attack_dispatch(int a4, int a5, int a6, int a7)
{
    int stk[12];
    register int t0;
    register int t1;
    register int t4;
    register int t18;
    register int t20;
    register int t25;
    register int t38;
    register int t44;
    register int t90;
    register int t54;
    register float u59;
    register float u60;
    register float u62;
    register float t63;
    register float u65;
    register int t68;
    register int t69;
    register int t71;
    register int t97;
    register int t100;
    register int t124;
    register int t123;
    register int t128;
    register int t129;
    register int t130;
    register int t131;
    register int t139;
    register int t140;
    register float u141;
    register int t142;
    register float u143;
    register int t144;
    register float u145;
    register int t152;
    register int t153;
    register float u154;
    register int t155;
    register float u156;
    register int t157;
    register float u158;
    register int t168;
    register int t167;
    register int t172;
    register int t175;
    register int t189;
    register int t191;
    register int t196;
    register int t209;
    register int t215;
    register int t261;
    register int t225;
    register float u230;
    register float u231;
    register float u233;
    register float t234;
    register float u236;
    register int t239;
    register int t240;
    register int t242;
    register int t268;
    register int t272;
    register int t271;
    register int t297;
    register int t294;
    register int t303;
    register int t304;
    register int t307;
    register int t316;
    register int t315;
    register int t335;
    register int t341;
    register int t353;
    register int t354;
    register int t361;
    register int t367;
    register int t378;
    register int t377;
    register int t394;
    register int t383;
    register int t385;
    register int t389;
    register int t399;
    register int t401;
    register int t405;
    register int t413;
    register int t422;
    register int t425;
    register float t426;
    register float u429;
    register int t432;
    register int t436;
    register int t444;
    register int t455;
    register int t462;
    register float t464;
    register float u467;
    register int t476;
    register int t493;
    register int t487;
    register int t499;
    register int t504;
    register int t503;
    register int t509;
    register int t511;
    register int t512;
    register int t513;
    int t5;
    register int t30;
    int t39;
    int t176;
    register int t201;
    int t210;
    int t310;
    int t336;
    register int t347;

    t0 = *(signed char *)((a4 + 0x7223));
    if (t0 != 1) {
        if (t0 != 2) {
            if (t0 != 3) {
                if (t0 != 4) {
                    if (t0 != 5) {
                        if (t0 != 6) {
                            if (t0 != 7) {
                                if (t0 != 8) {
                                    if (t0 != 9) {
                                        if (t0 != 10) {
                                            if (t0 != 11) {
                                                return t0;
                                            }
                                            t1 = *(signed char *)((a4 + 0xA));
                                            if (t1 != 0) {
                                                if (t1 != 1) {
                                                    if (t1 != 2) {
                                                        if (t1 != 3) {
                                                            if (t1 != 4) {
                                                                if (t1 != 5) {
                                                                    return t1;
                                                                }
                                                                (((struct o7223_uchar *)(a4))->v) =
                                                                    0x0;
                                                                return pl_end_action_reset(a4);
                                                            }
                                                            pl_step_motion(a4);
                                                            pl_apply_motion_translation(a4);
                                                            t4 = (((struct oEC_short *)(a4))->v);
                                                            (((struct oEC_ushort *)(a4))->v) =
                                                                (t4 - 1);
                                                            if (((short)(t4 - 1) == 0) &&
                                                                (t5 = (((struct oEE_short *)(a4))
                                                                           ->v),
                                                                 t5 == 0)) {
                                                                (((struct oEE_ushort *)(a4))->v) =
                                                                    0x1;
                                                            }
                                                            if (((((struct oEE_short *)(a4))->v)) ==
                                                                0) {
                                                                (((struct o7244_uint *)(a4))->v) =
                                                                    (int)((float)((
                                                                              ((struct o7244_int
                                                                                    *)(a4))
                                                                                  ->v)) -
                                                                          79.1304321f);
                                                            }
                                                            t18 = 0x71AA;
                                                            if ((*(signed char *)((a4 + 0x71AA))) !=
                                                                0) {
                                                                *(unsigned char *)((a4 + 0xA)) =
                                                                    0x5;
                                                                t18 = 0x5;
                                                            }
                                                            return t18;
                                                        }
                                                        (((struct oEC_ushort *)(a4))->v) = 0x2E;
                                                        *(unsigned char *)((a4 + 0xA)) = 0x2;
                                                        t20 = pl_rel_angle_to_linked(a4);
                                                        if ((int)(unsigned short)(t20 + 0x71C) <=
                                                            (int)0xE38) {
                                                            if ((int)((((struct o7244_int *)(a4))
                                                                           ->v)) >= (int)0x1555) {
                                                                *(unsigned char *)((a4 + 0xA)) =
                                                                    0x4;
                                                            }
                                                            t30 = 0x64;
                                                        } else {
                                                            t25 = pl_boss_calc_opponent_side(a4);
                                                            t30 = 0x67;
                                                            if (t25 != 0) {
                                                                t30 = 0x65;
                                                            }
                                                        }
                                                        pl_start_motion(a4, 0x1, t30);
                                                        (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                                        (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                                        return 0x71A8;
                                                    }
                                                    pl_step_motion(a4);
                                                    pl_apply_motion_translation(a4);
                                                    t38 = (((struct oEC_short *)(a4))->v);
                                                    (((struct oEC_ushort *)(a4))->v) = (t38 - 1);
                                                    if (((short)(t38 - 1) == 0) &&
                                                        (t39 = (((struct oEE_short *)(a4))->v),
                                                         t39 == 0)) {
                                                        (((struct oEE_ushort *)(a4))->v) = 0x1;
                                                    }
                                                    t44 = 0x71AA;
                                                    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                                        *(unsigned char *)((a4 + 0xA)) = 0x5;
                                                        t44 = 0x5;
                                                    }
                                                    return t44;
                                                }
                                                pl_step_motion(a4);
                                                pl_apply_motion_translation(a4);
                                                t90 = 0x71AA;
                                                if ((*(signed char *)((a4 + 0x71AA))) == 0) {
                                                } else {
                                                    *(unsigned char *)((a4 + 0xA)) =
                                                        ((*(signed char *)((a4 + 0xA))) + 0x1);
                                                    pl_start_motion(a4, 0x1, 0x64);
                                                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                                    (((struct oEC_ushort *)(a4))->v) = 0x2E;
                                                    (((struct oEE_ushort *)(a4))->v) = 0x0;
                                                    (((struct oF0_ushort *)(a4))->v) = 0x0;
                                                    if ((*(signed char *)((a4 + 0x7223))) == 11) {
                                                        fx_spawn_boss_beam(a4, 0x1, 0x0, 0x0,
                                                                     *(int *)((int)stk + 0),
                                                                     *(int *)((int)stk + 0 + 4),
                                                                     *(int *)((int)stk + 0 + 8),
                                                                     *(int *)((int)stk + 0 + 12),
                                                                     *(int *)((int)stk + 0 + 16),
                                                                     *(int *)((int)stk + 0 + 20),
                                                                     *(int *)((int)stk + 0 + 24));
                                                        (((struct o7244_uint *)(a4))->v) = 0x71C;
                                                    } else {
                                                        fx_spawn_boss_beam(a4, 0x0, 0x0, 0x0,
                                                                     *(int *)((int)stk + 0),
                                                                     *(int *)((int)stk + 0 + 4),
                                                                     *(int *)((int)stk + 0 + 8),
                                                                     *(int *)((int)stk + 0 + 12),
                                                                     *(int *)((int)stk + 0 + 16),
                                                                     *(int *)((int)stk + 0 + 20),
                                                                     *(int *)((int)stk + 0 + 24));
                                                        t54 = pl_rel_angle_to_linked(a4);
                                                        if ((int)(unsigned short)(t54 + 0x4000) >
                                                            (int)0x8000) {
                                                            (((struct o7244_uint *)(a4))->v) =
                                                                0x1555;
                                                        } else {
                                                            {
                                                                struct mv3 {
                                                                    int w[3];
                                                                };
                                                                *(struct mv3 *)((((int)stk + 0) +
                                                                                 0x8)) =
                                                                    *(struct mv3 *)(0xC33C978);
                                                            }
                                                            math_mat_transform_point(
                                                                (((int)stk + 0) + 0x8),
                                                                (0x47C0 + a4));
                                                            *(float *)(((int)stk + 12)) =
                                                                (((((struct o24_float *)(a4))->v)) +
                                                                 200.0f);
                                                            {
                                                                struct mv3 {
                                                                    int w[3];
                                                                };
                                                                *(struct mv3 *)((((int)stk + 0) +
                                                                                 0x14)) =
                                                                    *(struct mv3 *)((
                                                                        (*(int *)((a4 + 0x1C))) +
                                                                        0x20));
                                                            }
                                                            *(float *)(((int)stk + 24)) = 0.0f;
                                                            math_vec3_sub((((int)stk + 0) + 0x8),
                                                                          (((int)stk + 0) + 0x14),
                                                                          (((int)stk + 0) + 0x8));
                                                            u59 = *(float *)(((int)stk + 8));
                                                            *(float *)(((int)stk + 4)) = u59;
                                                            u60 = *(float *)(((int)stk + 16));
                                                            *(float *)(((int)stk + 0)) = u60;
                                                            u62 = (u60 * u60);
                                                            u62 =
                                                                u62 +
                                                                u59 * (*(float *)(((int)stk + 4)));
                                                            t63 = math_signed_sqrt(u62);
                                                            u65 = t63;
                                                            if (t63 == 0.0f) {
                                                                u65 = 9.99999975e-06f;
                                                            }
                                                            t68 = math_atan_angle16(
                                                                ((*(float *)(((int)stk + 12))) /
                                                                 u65));
                                                            t69 = (0xFFFF & ((-t68) + 0x10000));
                                                            if ((int)(0xFFFF & ((-t68) + 0x10000)) >
                                                                (int)0x2AAA) {
                                                                t69 = 0x2AAA;
                                                            }
                                                            t71 = t69;
                                                            if ((int)t69 < (int)0x71C) {
                                                                t71 = 0x71C;
                                                            }
                                                            (((struct o7244_uint *)(a4))->v) = t71;
                                                        }
                                                    }
                                                    t90 = (snd_play_char_voice(a4, 0x31));
                                                }
                                                return t90;
                                            }
                                            *(unsigned char *)((a4 + 0xA)) =
                                                ((*(signed char *)((a4 + 0xA))) + 0x1);
                                            pl_start_motion(a4, 0x1, 0x63);
                                            (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                            (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                            return fx_spawn_boss_target_beam(a4);
                                        }
                                        return pl_boss_attack10(a4, a5, a6, a7);
                                    }
                                    return pl_boss_attack9(a4);
                                }
                                t97 = *(signed char *)((a4 + 0xA));
                                if (t97 != 0) {
                                    if (t97 != 1) {
                                        if (t97 != 2) {
                                            return t97;
                                        }
                                        (((struct o7223_uchar *)(a4))->v) = 0x0;
                                        return pl_end_action_reset(a4);
                                    }
                                    pl_step_motion(a4);
                                    pl_apply_motion_translation(a4);
                                    t100 = (((struct o719E_short *)(a4))->v);
                                    if ((unsigned short)t100 != 30) {
                                        if ((unsigned short)t100 != 42) {
                                            if ((unsigned short)t100 != 43) {
                                                if ((unsigned short)t100 != 53) {
                                                    if (((unsigned short)t100 == 59) ||
                                                        ((unsigned short)t100 == 61)) {
                                                        fx_spawn_boss_shockwave(
                                                            a4, ((((struct oF0_short *)(a4))->v)),
                                                            0x0, 0x0, *(int *)((int)stk + 36),
                                                            *(int *)((int)stk + 36 + 4),
                                                            *(int *)((int)stk + 36 + 8),
                                                            *(int *)((int)stk + 36 + 12));
                                                        (((struct oF0_ushort *)(a4))->v) =
                                                            (((((struct oF0_short *)(a4))->v)) +
                                                             0x1);
                                                    }
                                                } else {
                                                    fx_spawn_state11_accent(a4, 0x2);
                                                    fx_spawn_boss_shockwave(a4,
                                                                 ((((struct oF0_short *)(a4))->v)),
                                                                 0x0, 0x0, *(int *)((int)stk + 36),
                                                                 *(int *)((int)stk + 36 + 4),
                                                                 *(int *)((int)stk + 36 + 8),
                                                                 *(int *)((int)stk + 36 + 12));
                                                    (((struct oF0_ushort *)(a4))->v) =
                                                        (((((struct oF0_short *)(a4))->v)) + 0x1);
                                                }
                                            } else {
                                                fx_spawn_state11_accent(a4, 0x1);
                                                fx_spawn_state11_accent(a4, 0x3);
                                            }
                                        } else {
                                            fx_spawn_boss_slant_beam(a4, 0x0);
                                        }
                                    } else {
                                        fx_spawn_state11_accent(a4, 0x0);
                                    }
                                    t124 = 0x71AA;
                                    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                        t123 = *(signed char *)((a4 + 0xA));
                                        *(unsigned char *)((a4 + 0xA)) = (t123 + 0x1);
                                        t124 = (t123 + 0x1);
                                    }
                                    return t124;
                                }
                                *(unsigned char *)((a4 + 0xA)) =
                                    ((*(signed char *)((a4 + 0xA))) + 0x1);
                                pl_start_motion(a4, 0x1, 0x60);
                                (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                (((struct oF0_ushort *)(a4))->v) = 0x0;
                                return 0xF0;
                            }
                            t128 = *(signed char *)((a4 + 0xA));
                            if (t128 != 0) {
                                if (t128 != 1) {
                                    if (t128 != 2) {
                                        return t128;
                                    }
                                    (((struct o7223_uchar *)(a4))->v) = 0x0;
                                    return pl_end_action_reset(a4);
                                }
                                t129 = (((struct oEC_short *)(a4))->v);
                                (((struct oEC_ushort *)(a4))->v) = (t129 - 1);
                                if ((short)(t129 - 1) == 0) {
                                    t130 = 0x0;
                                    for (;;) {
                                        t131 = ((int (*)(int, int))(fx_spawn_boss_shot))(a4, t130);
                                        t130 = (t130 + 0x1);
                                        if ((int)t130 >= (int)0x6) {
                                            break;
                                        }
                                    }
                                    snd_play_char_voice(a4, 0xA);
                                }
                                t139 = (((struct o719E_short *)(a4))->v);
                                if (((int)(unsigned short)t139 >= (int)0x1) &&
                                    ((int)(unsigned short)t139 <= (int)0x15)) {
                                    t140 = *(signed char *)((a4 + 0x71F1));
                                    u141 = (((struct o6C_float *)((
                                                 ((short)((short)t140 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o6C_float *)((
                                          ((short)((short)t140 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u141 - 0.049999997f);
                                    t142 = *(signed char *)((a4 + 0x71F1));
                                    u143 = (((struct o70_float *)((
                                                 ((short)((short)t142 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o70_float *)((
                                          ((short)((short)t142 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u143 - 0.049999997f);
                                    t144 = *(signed char *)((a4 + 0x71F1));
                                    u145 = (((struct o74_float *)((
                                                 ((short)((short)t144 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o74_float *)((
                                          ((short)((short)t144 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u145 - 0.049999997f);
                                }
                                t152 = (((struct o719E_short *)(a4))->v);
                                if (((int)(unsigned short)t152 >= (int)0x62) &&
                                    ((int)(unsigned short)t152 <= (int)0x6C)) {
                                    t153 = *(signed char *)((a4 + 0x71F1));
                                    u154 = (((struct o6C_float *)((
                                                 ((short)((short)t153 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o6C_float *)((
                                          ((short)((short)t153 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u154 + 0.099999994f);
                                    t155 = *(signed char *)((a4 + 0x71F1));
                                    u156 = (((struct o70_float *)((
                                                 ((short)((short)t155 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o70_float *)((
                                          ((short)((short)t155 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u156 + 0.099999994f);
                                    t157 = *(signed char *)((a4 + 0x71F1));
                                    u158 = (((struct o74_float *)((
                                                 ((short)((short)t157 * (short)0x14A0) +
                                                  (0x1E80 + a4)) +
                                                 0x420)))
                                                ->v);
                                    (((struct o74_float *)((
                                          ((short)((short)t157 * (short)0x14A0) + (0x1E80 + a4)) +
                                          0x420)))
                                         ->v) = (u158 + 0.099999994f);
                                }
                                pl_step_motion(a4);
                                t168 = 0x71AA;
                                if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                    t167 = *(signed char *)((a4 + 0xA));
                                    *(unsigned char *)((a4 + 0xA)) = (t167 + 0x1);
                                    t168 = (t167 + 0x1);
                                }
                                return t168;
                            }
                            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                            pl_start_motion(a4, 0x1, 0x66);
                            (((struct o71A9_uchar *)(a4))->v) = 0x1;
                            (((struct o71A8_uchar *)(a4))->v) = 0x1;
                            (((struct oEC_ushort *)(a4))->v) = 0xC;
                            return 0xEC;
                        }
                        t172 = *(signed char *)((a4 + 0xA));
                        if (t172 != 0) {
                            if (t172 != 1) {
                                if (t172 != 2) {
                                    if (t172 != 3) {
                                        if (t172 != 4) {
                                            if (t172 != 5) {
                                                return t172;
                                            }
                                            (((struct o7223_uchar *)(a4))->v) = 0x0;
                                            return pl_end_action_reset(a4);
                                        }
                                        pl_step_motion(a4);
                                        pl_apply_motion_translation(a4);
                                        t175 = (((struct oEC_short *)(a4))->v);
                                        (((struct oEC_ushort *)(a4))->v) = (t175 - 1);
                                        if (((short)(t175 - 1) == 0) &&
                                            (t176 = (((struct oEE_short *)(a4))->v), t176 == 0)) {
                                            (((struct oEE_ushort *)(a4))->v) = 0x1;
                                        }
                                        if (((((struct oEE_short *)(a4))->v)) == 0) {
                                            (((struct o7244_uint *)(a4))->v) =
                                                (int)((float)((((struct o7244_int *)(a4))->v)) -
                                                      79.1304321f);
                                        }
                                        t189 = 0x71AA;
                                        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                            *(unsigned char *)((a4 + 0xA)) = 0x5;
                                            t189 = 0x5;
                                        }
                                        return t189;
                                    }
                                    (((struct oEC_ushort *)(a4))->v) = 0x2E;
                                    *(unsigned char *)((a4 + 0xA)) = 0x2;
                                    t191 = pl_rel_angle_to_linked(a4);
                                    if ((int)(unsigned short)(t191 + 0x71C) <= (int)0xE38) {
                                        if ((int)((((struct o7244_int *)(a4))->v)) >= (int)0x1555) {
                                            *(unsigned char *)((a4 + 0xA)) = 0x4;
                                        }
                                        t201 = 0x64;
                                    } else {
                                        t196 = pl_boss_calc_opponent_side(a4);
                                        t201 = 0x67;
                                        if (t196 != 0) {
                                            t201 = 0x65;
                                        }
                                    }
                                    pl_start_motion(a4, 0x1, t201);
                                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                    return 0x71A8;
                                }
                                pl_step_motion(a4);
                                pl_apply_motion_translation(a4);
                                t209 = (((struct oEC_short *)(a4))->v);
                                (((struct oEC_ushort *)(a4))->v) = (t209 - 1);
                                if (((short)(t209 - 1) == 0) &&
                                    (t210 = (((struct oEE_short *)(a4))->v), t210 == 0)) {
                                    (((struct oEE_ushort *)(a4))->v) = 0x1;
                                }
                                t215 = 0x71AA;
                                if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                    *(unsigned char *)((a4 + 0xA)) = 0x5;
                                    t215 = 0x5;
                                }
                                return t215;
                            }
                            pl_step_motion(a4);
                            pl_apply_motion_translation(a4);
                            t261 = 0x71AA;
                            if ((*(signed char *)((a4 + 0x71AA))) == 0) {
                            } else {
                                *(unsigned char *)((a4 + 0xA)) =
                                    ((*(signed char *)((a4 + 0xA))) + 0x1);
                                pl_start_motion(a4, 0x1, 0x64);
                                (((struct o71A9_uchar *)(a4))->v) = 0x1;
                                (((struct o71A8_uchar *)(a4))->v) = 0x1;
                                (((struct oEC_ushort *)(a4))->v) = 0x2E;
                                (((struct oEE_ushort *)(a4))->v) = 0x0;
                                (((struct oF0_ushort *)(a4))->v) = 0x0;
                                if ((*(signed char *)((a4 + 0x7223))) == 11) {
                                    fx_spawn_boss_beam(
                                        a4, 0x1, 0x0, 0x0, *(int *)((int)stk + 0),
                                        *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                                        *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
                                        *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
                                    (((struct o7244_uint *)(a4))->v) = 0x71C;
                                } else {
                                    fx_spawn_boss_beam(
                                        a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0),
                                        *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                                        *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
                                        *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
                                    t225 = pl_rel_angle_to_linked(a4);
                                    if ((int)(unsigned short)(t225 + 0x4000) > (int)0x8000) {
                                        (((struct o7244_uint *)(a4))->v) = 0x1555;
                                    } else {
                                        {
                                            struct mv3 {
                                                int w[3];
                                            };
                                            *(struct mv3 *)((((int)stk + 0) + 0x8)) =
                                                *(struct mv3 *)(0xC33C978);
                                        }
                                        math_mat_transform_point((((int)stk + 0) + 0x8),
                                                                 (0x47C0 + a4));
                                        *(float *)(((int)stk + 12)) =
                                            (((((struct o24_float *)(a4))->v)) + 200.0f);
                                        {
                                            struct mv3 {
                                                int w[3];
                                            };
                                            *(struct mv3 *)((((int)stk + 0) + 0x14)) =
                                                *(struct mv3 *)(((*(int *)((a4 + 0x1C))) + 0x20));
                                        }
                                        *(float *)(((int)stk + 24)) = 0.0f;
                                        math_vec3_sub((((int)stk + 0) + 0x8),
                                                      (((int)stk + 0) + 0x14),
                                                      (((int)stk + 0) + 0x8));
                                        u230 = *(float *)(((int)stk + 8));
                                        *(float *)(((int)stk + 4)) = u230;
                                        u231 = *(float *)(((int)stk + 16));
                                        *(float *)(((int)stk + 0)) = u231;
                                        u233 = (u231 * u231);
                                        u233 = u233 + u230 * (*(float *)(((int)stk + 4)));
                                        t234 = math_signed_sqrt(u233);
                                        u236 = t234;
                                        if (t234 == 0.0f) {
                                            u236 = 9.99999975e-06f;
                                        }
                                        t239 = math_atan_angle16(
                                            ((*(float *)(((int)stk + 12))) / u236));
                                        t240 = (0xFFFF & ((-t239) + 0x10000));
                                        if ((int)(0xFFFF & ((-t239) + 0x10000)) > (int)0x2AAA) {
                                            t240 = 0x2AAA;
                                        }
                                        t242 = t240;
                                        if ((int)t240 < (int)0x71C) {
                                            t242 = 0x71C;
                                        }
                                        (((struct o7244_uint *)(a4))->v) = t242;
                                    }
                                }
                                t261 = (snd_play_char_voice(a4, 0x31));
                            }
                            return t261;
                        }
                        *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                        pl_start_motion(a4, 0x1, 0x63);
                        (((struct o71A9_uchar *)(a4))->v) = 0x1;
                        (((struct o71A8_uchar *)(a4))->v) = 0x1;
                        return fx_spawn_boss_target_beam(a4);
                    }
                    t268 = *(signed char *)((a4 + 0xA));
                    if (t268 != 0) {
                        if (t268 != 1) {
                            if (t268 != 2) {
                                if (t268 != 3) {
                                    return t268;
                                }
                                (((struct o7223_uchar *)(a4))->v) = 0x0;
                                return pl_end_action_reset(a4);
                            }
                            pl_step_motion(a4);
                            t272 = 0x71AA;
                            if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                                t271 = *(signed char *)((a4 + 0xA));
                                *(unsigned char *)((a4 + 0xA)) = (t271 + 0x1);
                                t272 = (t271 + 0x1);
                            }
                            return t272;
                        }
                        pl_step_motion(a4);
                        if (((((struct oEE_short *)(a4))->v)) == 0) {
                            if ((unsigned short)((((struct o719E_short *)(a4))->v)) != 2) {
                            } else {
                                snd_play_char_voice(a4, 0x5);
                            }
                        } else {
                            if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 9) {
                                snd_play_char_voice(a4, 0x5);
                            }
                        }
                        t297 = 0x71AA;
                        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                            t294 = 0x10;
                            if (((((struct oEE_short *)(a4))->v)) != 0) {
                                t294 = 0x11;
                            }
                            pl_start_motion(a4, 0x1, t294);
                            (((struct o71A9_uchar *)(a4))->v) = 0x1;
                            (((struct o71A8_uchar *)(a4))->v) = 0x1;
                            t297 = 0x71A8;
                        }
                        return t297;
                    }
                    *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                    t303 = pl_boss_calc_opponent_side(a4);
                    (((struct oEE_ushort *)(a4))->v) = t303;
                    t304 = 0x4;
                    if ((short)t303 != 0) {
                        t304 = 0x5;
                    }
                    pl_start_motion(a4, 0x1, t304);
                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                    return 0x71A8;
                }
                t307 = *(signed char *)((a4 + 0xA));
                if (t307 != 0) {
                    if (t307 != 1) {
                        if (t307 != 2) {
                            if (t307 != 3) {
                                return t307;
                            }
                            (((struct o7223_uchar *)(a4))->v) = 0x0;
                            return pl_end_action_reset(a4);
                        }
                        pl_step_motion(a4);
                        if ((((((struct oEE_short *)(a4))->v)) != 0) &&
                            (t310 = (((struct o719E_short *)(a4))->v), (unsigned short)t310 == 9)) {
                            snd_play_char_voice(a4, 0x3);
                        }
                        t316 = 0x71AA;
                        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                            t315 = *(signed char *)((a4 + 0xA));
                            *(unsigned char *)((a4 + 0xA)) = (t315 + 0x1);
                            t316 = (t315 + 0x1);
                        }
                        return t316;
                    }
                    pl_step_motion(a4);
                    if (((((struct oEE_short *)(a4))->v)) == 0) {
                        if ((unsigned short)((((struct o719E_short *)(a4))->v)) != 23) {
                        } else {
                            snd_play_char_voice(a4, 0x5);
                        }
                    } else {
                        if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 16) {
                            snd_play_char_voice(a4, 0x5);
                        }
                    }
                    t335 = (((struct oEC_short *)(a4))->v);
                    (((struct oEC_ushort *)(a4))->v) = (t335 - 1);
                    if (((short)(t335 - 1) == 0) &&
                        (t336 = (((struct oF0_short *)(a4))->v), t336 != 0)) {
                        *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                        t341 = 0x10;
                        if (((((struct oEE_short *)(a4))->v)) != 0) {
                            t341 = 0x11;
                        }
                        pl_start_motion(a4, 0x1, t341);
                        (((struct o71A9_uchar *)(a4))->v) = 0x1;
                        (((struct o71A8_uchar *)(a4))->v) = 0x1;
                        t347 = 0x71A8;
                    } else {
                        t347 = 0x71AA;
                        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                            *(unsigned char *)((a4 + 0xA)) = 0x3;
                            t347 = 0x3;
                        }
                    }
                    return t347;
                }
                *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                t353 = pl_boss_calc_opponent_side(a4);
                (((struct oEE_ushort *)(a4))->v) = t353;
                t354 = 0x2;
                if ((short)t353 != 0) {
                    t354 = 0x3;
                }
                pl_start_motion(a4, 0x1, t354);
                (((struct o71A9_uchar *)(a4))->v) = 0x1;
                (((struct o71A8_uchar *)(a4))->v) = 0x1;
                if (((((struct oEE_short *)(a4))->v)) == 0) {
                    (((struct oEC_ushort *)(a4))->v) = 0x28;
                } else {
                    (((struct oEC_ushort *)(a4))->v) = 0x2D;
                }
                (((struct oF0_ushort *)(a4))->v) = 0x0;
                return 0xF0;
            }
            t361 = *(signed char *)((a4 + 0xA));
            if (t361 != 0) {
                if (t361 != 1) {
                    if (t361 != 2) {
                        if (t361 != 3) {
                            return t361;
                        }
                        (((struct o7223_uchar *)(a4))->v) = 0x0;
                        return pl_end_action_reset(a4);
                    }
                    pl_step_motion(a4);
                    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 7) {
                        snd_play_floor_impact_se((*(signed char *)((a4 + 0x3))), 0x2);
                        *(float *)(((int)stk + 16)) = 0.0f;
                        *(float *)(((int)stk + 20)) = 50.0f;
                        *(float *)(((int)stk + 24)) = 0.0f;
                        t367 = 0x8;
                        if (((((struct oEC_short *)(a4))->v)) != 0) {
                            t367 = 0xC;
                        }
                        math_mat_transform_point(
                            ((int)stk + 16),
                            (((short)((short)(*(signed char *)((a4 + 0x71F1))) * (short)0xDC0) +
                              (0x300 + a4)) +
                             (short)((short)t367 * (short)0xB0)));
                        *(float *)(((int)stk + 20)) = 0.0f;
                        fx_spawn_ground_burst(((int)stk + 16), 0x2);
                    }
                    t378 = 0x71AA;
                    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                        t377 = *(signed char *)((a4 + 0xA));
                        *(unsigned char *)((a4 + 0xA)) = (t377 + 0x1);
                        t378 = (t377 + 0x1);
                    }
                    return t378;
                }
                pl_step_motion(a4);
                t394 = 0x71AA;
                if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                    *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                    t383 = pl_rel_angle_to_linked(a4);
                    t385 = 0x9;
                    if (((((struct oEC_short *)(a4))->v)) != 0) {
                        t385 = 0xD;
                    }
                    t389 = t385;
                    if ((int)(unsigned short)(0x8E3 + t383) > (int)0x1000) {
                        t389 = (t385 - 1);
                        if ((int)(unsigned short)(t383 + 0x1000) < (int)0x2000) {
                            t389 = ((t385 - 1) - 1);
                        }
                    }
                    pl_start_motion(a4, 0x1, t389);
                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                    t394 = 0x71A8;
                }
                return t394;
            }
            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
            (((struct oEC_ushort *)(a4))->v) = 0x0;
            t399 = pl_boss_calc_opponent_side(a4);
            t401 = 0x6;
            if (t399 != 0) {
                (((struct oEC_ushort *)(a4))->v) = 0x1;
                t401 = 0xA;
            }
            pl_start_motion(a4, 0x1, t401);
        } else {
            t405 = *(signed char *)((a4 + 0xA));
            if (t405 != 0) {
                if (t405 != 1) {
                    if (t405 != 2) {
                        if (t405 != 3) {
                            if (t405 != 4) {
                                return t405;
                            }
                            (((struct o7223_uchar *)(a4))->v) = 0x0;
                            return pl_end_action_reset(a4);
                        }
                        pl_step_motion(a4);
                        pl_apply_motion_translation(a4);
                        if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                        }
                        if (((((struct oF0_short *)(a4))->v)) != 0) {
                            t413 = (((struct oF0_short *)(a4))->v);
                            (((struct oF0_ushort *)(a4))->v) = (t413 - 1);
                            if ((short)(t413 - 1) == 0) {
                                snd_play_char_voice(a4, 0x33);
                            }
                        }
                        if (((((struct oF2_short *)(a4))->v)) != 0) {
                            t422 = (((struct oF2_short *)(a4))->v);
                            (((struct oF2_ushort *)(a4))->v) = (t422 - 1);
                            if ((short)(t422 - 1) == 0) {
                                return snd_play_char_voice(a4, 0x34);
                            }
                            return 0xF2;
                        }
                        return 0xF2;
                    }
                    pl_step_motion(a4);
                    pl_apply_motion_translation(a4);
                    t425 = (((struct oEE_short *)(a4))->v);
                    (((struct oEE_ushort *)(a4))->v) = (t425 - 1);
                    if ((short)(t425 - 1) == 0) {
                        (((struct oEE_ushort *)(a4))->v) = 0x1E;
                        t426 = math_rand_float();
                        u429 = (t426 * 255.0f);
                        if (!(2.14748365e+09f > (t426 * 255.0f))) {
                            u429 = (((t426 * 255.0f)) - (2.14748365e+09f + 2.14748365e+09f));
                        }
                        t432 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int,
                                         int))(fx_spawn_boss_shot))(
                            a4, ((int)((unsigned int)(int)u429 % (unsigned int)0x6)), 0x0, 0x0,
                            *(int *)((int)stk + 40), *(int *)((int)stk + 40 + 4),
                            *(int *)((int)stk + 40 + 8), *(int *)((int)stk + 40 + 12),
                            *(int *)((int)stk + 40 + 16), *(int *)((int)stk + 40 + 20),
                            *(int *)((int)stk + 40 + 24), *(int *)((int)stk + 40 + 28));
                    }
                    t436 = (((struct oEC_short *)(a4))->v);
                    (((struct oEC_ushort *)(a4))->v) = (t436 - 1);
                    if ((short)(t436 - 1) == 0) {
                        *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                        pl_start_motion(a4, 0x1, 0x68);
                        (((struct o71A9_uchar *)(a4))->v) = 0x1;
                        (((struct o71A8_uchar *)(a4))->v) = 0x1;
                    }
                    if (((((struct oF0_short *)(a4))->v)) != 0) {
                        t444 = (((struct oF0_short *)(a4))->v);
                        (((struct oF0_ushort *)(a4))->v) = (t444 - 1);
                        if ((short)(t444 - 1) == 0) {
                            snd_play_char_voice(a4, 0x33);
                        }
                    }
                    if (((((struct oF2_short *)(a4))->v)) != 0) {
                        t455 = (((struct oF2_short *)(a4))->v);
                        (((struct oF2_ushort *)(a4))->v) = (t455 - 1);
                        if ((short)(t455 - 1) == 0) {
                            return snd_play_char_voice(a4, 0x34);
                        }
                        return 0xF2;
                    }
                    return 0xF2;
                }
                pl_step_motion(a4);
                pl_apply_motion_translation(a4);
                if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 10) {
                    snd_play_char_voice(a4, 0x9);
                }
                t462 = (((struct oEC_short *)(a4))->v);
                (((struct oEC_ushort *)(a4))->v) = (t462 - 1);
                if ((short)(t462 - 1) == 0) {
                    *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
                    t464 = math_rand_float();
                    u467 = (t464 * 255.0f);
                    if (!(2.14748365e+09f > (t464 * 255.0f))) {
                        u467 = (((t464 * 255.0f)) - (2.14748365e+09f + 2.14748365e+09f));
                    }
                    (((struct oEC_ushort *)(a4))->v) =
                        ((short)(((int)((unsigned int)(int)u467 % (unsigned int)0x3)) + 0x1) *
                         (short)0x1E);
                    (((struct oEE_ushort *)(a4))->v) = 0x1;
                    pl_start_motion(a4, 0x1, 0x62);
                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                }
                if (((((struct oF0_short *)(a4))->v)) != 0) {
                    t476 = (((struct oF0_short *)(a4))->v);
                    (((struct oF0_ushort *)(a4))->v) = (t476 - 1);
                    if ((short)(t476 - 1) == 0) {
                        snd_play_char_voice(a4, 0x33);
                    }
                }
                t493 = 0xF2;
                if (((((struct oF2_short *)(a4))->v)) != 0) {
                    t487 = (((struct oF2_short *)(a4))->v);
                    (((struct oF2_ushort *)(a4))->v) = (t487 - 1);
                    t493 = 0xF2;
                    if ((short)(t487 - 1) == 0) {
                        t493 = (snd_play_char_voice(a4, 0x34));
                    }
                }
                return t493;
            }
            *(unsigned char *)((a4 + 0xA)) = ((*(signed char *)((a4 + 0xA))) + 0x1);
            (((struct oEC_ushort *)(a4))->v) = 0x1E;
            (((struct oF0_ushort *)(a4))->v) = 0x36;
            (((struct oF2_ushort *)(a4))->v) = 0x58;
            pl_start_motion(a4, 0x1, 0x61);
        }
    } else {
        t499 = *(signed char *)((a4 + 0xA));
        if (t499 != 0) {
            if (t499 != 1) {
                if (t499 != 2) {
                    return t499;
                }
                (((struct o7223_uchar *)(a4))->v) = 0x0;
                return pl_end_action_reset(a4);
            }
            pl_step_motion(a4);
            pl_apply_motion_translation(a4);
            t504 = 0x71AA;
            if ((*(signed char *)((a4 + 0x71AA))) != 0) {
                t503 = *(signed char *)((a4 + 0xA));
                *(unsigned char *)((a4 + 0xA)) = (t503 + 0x1);
                t504 = (t503 + 0x1);
            }
            return t504;
        }
        t509 = 0x0;
        if (!((((((struct o24_float *)(a4))->v)) + 50.0f) >
              ((((struct o24_float *)((*(int *)((a4 + 0x1C)))))->v)))) {
            t509 = 0xE;
        }
        t511 = pl_boss_calc_opponent_side(a4);
        t512 = *(signed char *)((a4 + 0xA));
        t513 = t509;
        if (t511 != 0) {
            t513 = (t509 + 0x1);
        }
        *(unsigned char *)((a4 + 0xA)) = (t512 + 0x1);
        pl_start_motion(a4, 0x1, t513);
    }
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    return 0x71A8;
}

int game_play_step(void)
{
    int stk[9];
    int t1;
    register int t5;
    register int t6;
    register int t13;
    register int t24;
    register int t44;
    register int t54;
    register int t63;
    register int t68;
    register int t90;
    register int t105;
    register int t110;
    register int t132;
    register int t150;
    register int t155;
    register int t174;
    register int t190;
    register int t191;
    register int t203;
    register int t204;
    register int t219;
    int t224;
    register int t227;
    int t237;
    register int t240;
    register int t259;
    register int t260;
    register int t271;
    int t276;
    register int t279;
    int t289;
    register int t292;
    register int t20;
    register int t21;
    register int t22;
    int t69;
    int t70;
    register int t71;
    int t111;
    int t112;
    register int t113;
    int t156;
    int t157;
    register int t158;
    int t199;
    int t220;
    int t221;
    register int t222;
    int t226;
    int t239;
    int t255;
    int t272;
    int t273;
    register int t274;
    int t278;
    int t291;

    (((struct o4_uint *)0xC494AF8)->v) = ((((struct o0_int *)0xC494AF8)->v));
    t1 = input_get_active_pads_mask();
    (((struct o0_uint *)0xC494AF8)->v) = t1;
    (((struct o8_uint *)0xC494AF8)->v) = ((~((((struct o4_int *)0xC494AF8)->v))) & t1);
    (((struct oC_uint *)0xC494AF8)->v) =
        ((~((((struct o0_int *)0xC494AF8)->v))) & ((((struct o4_int *)0xC494AF8)->v)));
    t5 = *(signed char *)0xC7F3071;
    t6 = *(signed char *)0xC7F2EE0;
    if ((unsigned char)t6 != 0) {
        if ((unsigned char)t6 != 1) {
            if ((unsigned char)t6 == 2) {
                if ((((((struct o0_int *)0xC494AF8)->v)) & (unsigned char)t5) !=
                    (unsigned char)t5) {
                    (((struct o0_uchar *)0xC7F2EE0)->v) = 0x3;
                    (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                } else {
                    if ((unsigned char)(*(signed char *)0xC7F2EE1) == 0) {
                        (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
                        snd_play_side_se(0x0, 0x4D);
                        t13 = 0x0;
                        if (((unsigned char)(*(signed char *)0xC7F2EE2) - 0x1) != 0) {
                            t13 = 0x1;
                        }
                        pause_menu_init(t13);
                        (((struct o0_uint *)0xC7F3028)->v) = 0x1;
                    } else {
                        t20 = 0xC7F2EE1;
                        t21 = 0xC7F2EE0;
                        t22 = 0xC494AF8;
                    }
                    t24 = pause_menu_update(t20, t21, t22);
                    switch (t24) {
                    case 0:
                        break;
                    case 1:
                        (((struct o0_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE0) - 1);
                        (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                        thunk_bgm_unduck();
                        snd_play_side_se(0x0, 0x4D);
                        break;
                    case 2:
                        game_play_request_exit(0x1);
                        break;
                    }
                }
                fxslot_update_all();
                return game_draw_frame();
            }
            if ((unsigned char)t6 == 3) {
                t44 = *(signed char *)0xC7F2EE1;
                if ((unsigned char)t44 != 0) {
                    if ((unsigned char)t44 != 1) {
                        if ((unsigned char)t44 != 2) {
                            if ((((((struct o0_int *)0xC494AF8)->v)) & (unsigned char)t5) ==
                                (unsigned char)t5) {
                                (((struct o0_uchar *)0xC7F2EE0)->v) =
                                    ((*(signed char *)0xC7F2EE0) - 1);
                                (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                                if (((((struct o8_int *)0xC494AF8)->v)) != 0) {
                                    t54 = 0x1;
                                    if (((unsigned char)(*(signed char *)0xC7F3071) &
                                         ((((struct o8_int *)0xC494AF8)->v))) == 3) {
                                    } else {
                                        t54 = ((*(signed char *)0xC7F3071) &
                                               (*(signed char *)0xC494B00));
                                    }
                                    (((struct o2_uchar *)0xC7F2EE0)->v) = t54;
                                }
                            }
                        } else {
                            t63 = (((struct o10_short *)0xC7F2EE0)->v);
                            (((struct o10_ushort *)0xC7F2EE0)->v) = (t63 + 0x1);
                            if ((int)(short)(t63 + 0x1) >= (int)0x1E) {
                                (((struct o1_uchar *)0xC7F2EE0)->v) =
                                    ((*(signed char *)0xC7F2EE1) + 0x1);
                            }
                            if ((unsigned char)(*(signed char *)0xC7F2EE4) == 4) {
                                t68 = game_is_battle_active();
                                if ((t68 != 0) &&
                                    (t69 = *(signed char *)0xC7F3071,
                                     t70 = (((struct o0_int *)0xC494AF8)->v),
                                     t71 = *(signed char *)0xC7F3071,
                                     ((unsigned char)t69 & t70) != (unsigned char)t71)) {
                                    (((struct o1_uchar *)0xC7F2EE0)->v) = 0x1;
                                }
                            }
                            if (((((struct o8_int *)0xC494AF8)->v)) != 0) {
                                t90 = 0x1;
                                if (((unsigned char)(*(signed char *)0xC7F3071) &
                                     ((((struct o8_int *)0xC494AF8)->v))) != 3) {
                                    t90 =
                                        ((*(signed char *)0xC7F3071) & (*(signed char *)0xC494B00));
                                }
                                (((struct o2_uchar *)0xC7F2EE0)->v) = t90;
                            }
                        }
                    } else {
                        (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
                        (((struct o10_ushort *)0xC7F2EE0)->v) = 0x0;
                        (((struct o12_ushort *)0xC7F2EE0)->v) = 0x0;
                        t105 = (((struct o10_short *)0xC7F2EE0)->v);
                        (((struct o10_ushort *)0xC7F2EE0)->v) = (t105 + 0x1);
                        if ((int)(short)(t105 + 0x1) >= (int)0x1E) {
                            (((struct o1_uchar *)0xC7F2EE0)->v) =
                                ((*(signed char *)0xC7F2EE1) + 0x1);
                        }
                        if ((unsigned char)(*(signed char *)0xC7F2EE4) == 4) {
                            t110 = game_is_battle_active();
                            if ((t110 != 0) &&
                                (t111 = *(signed char *)0xC7F3071,
                                 t112 = (((struct o0_int *)0xC494AF8)->v),
                                 t113 = *(signed char *)0xC7F3071,
                                 ((unsigned char)t111 & t112) != (unsigned char)t113)) {
                                (((struct o1_uchar *)0xC7F2EE0)->v) = 0x1;
                            }
                        }
                        if (((((struct o8_int *)0xC494AF8)->v)) != 0) {
                            t132 = 0x1;
                            if (((unsigned char)(*(signed char *)0xC7F3071) &
                                 ((((struct o8_int *)0xC494AF8)->v))) != 3) {
                                t132 = ((*(signed char *)0xC7F3071) & (*(signed char *)0xC494B00));
                            }
                            (((struct o2_uchar *)0xC7F2EE0)->v) = t132;
                        }
                    }
                } else {
                    (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
                    snd_play_side_se(0x0, 0x4D);
                    pause_pad_lost_reset();
                    (((struct o0_uint *)0xC7F3028)->v) = 0x1;
                    (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
                    (((struct o10_ushort *)0xC7F2EE0)->v) = 0x0;
                    (((struct o12_ushort *)0xC7F2EE0)->v) = 0x0;
                    t150 = (((struct o10_short *)0xC7F2EE0)->v);
                    (((struct o10_ushort *)0xC7F2EE0)->v) = (t150 + 0x1);
                    if ((int)(short)(t150 + 0x1) >= (int)0x1E) {
                        (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
                    }
                    if ((unsigned char)(*(signed char *)0xC7F2EE4) == 4) {
                        t155 = game_is_battle_active();
                        if ((t155 != 0) && (t156 = *(signed char *)0xC7F3071,
                                            t157 = (((struct o0_int *)0xC494AF8)->v),
                                            t158 = *(signed char *)0xC7F3071,
                                            ((unsigned char)t156 & t157) != (unsigned char)t158)) {
                            (((struct o1_uchar *)0xC7F2EE0)->v) = 0x1;
                        }
                    }
                    if (((((struct o8_int *)0xC494AF8)->v)) != 0) {
                        t174 = 0x1;
                        if (((unsigned char)(*(signed char *)0xC7F3071) &
                             ((((struct o8_int *)0xC494AF8)->v))) != 3) {
                            t174 = ((*(signed char *)0xC7F3071) & (*(signed char *)0xC494B00));
                        }
                        (((struct o2_uchar *)0xC7F2EE0)->v) = t174;
                    }
                }
                pause_pad_lost_update();
                fxslot_update_all();
                return game_draw_frame();
            }
            t190 = *(signed char *)0xC7F2EE1;
            if ((unsigned char)t190 != 0) {
                if ((unsigned char)t190 != 1) {
                    t191 = *(signed char *)0xC7F2EE5;
                    if (((unsigned char)t191 != 0) &&
                        (((unsigned char)t191 != 1) && ((unsigned char)t191 != 2))) {
                        if ((unsigned char)t191 != 3) {
                            return (unsigned char)t191;
                        }
                        *(unsigned int *)(((int)stk + 0)) = (game_get_omake_mode());
                        game_request_exit(0x1);
                        return menu_option_open_page(((*(int *)(((int)stk + 0))) - 1));
                    }
                    return game_request_exit((unsigned char)(*(signed char *)0xC7F2EE5));
                }
            }
            (((struct o1_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE1) + 0x1);
            return (unsigned char)t190;
        }
        if (((*(signed char *)0xC7F300B) == 0) && (t199 = *(signed char *)0xC7F300E, t199 == 0)) {
            if ((*(signed char *)0xC7F301C) == 0) {
                t203 = ((int (*)(int, int, int))(ui_draw_challenger_info))(0xC7F2EE1, 0xC7F2EE0,
                                                                           0xC494AF8);
            } else {
                t204 = ((int (*)(int, int, int))(ui_draw_win_counts_both))(0xC7F2EE1, 0xC7F2EE0,
                                                                           0xC494AF8);
            }
            game_play_dispatch_state();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        (((struct o0_uint *)0xC7F3028)->v) = 0x0;
        if ((unsigned char)(*(signed char *)0xC7F2EE4) == 4) {
            t219 = game_is_battle_active();
            if ((t219 != 0) &&
                (t220 = *(signed char *)0xC7F3071, t221 = (((struct o0_int *)0xC494AF8)->v),
                 t222 = *(signed char *)0xC7F3071,
                 ((unsigned char)t220 & t221) != (unsigned char)t222)) {
                (((struct o0_uchar *)0xC7F2EE0)->v) = 0x3;
                (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                game_pause_vibration_and_music();
            } else {
                t224 = input_get_start_pressed_pad();
                if ((((unsigned char)(*(signed char *)0xC7F3071) & t224) != 0) &&
                    (t226 = *(signed char *)0xC7F2EE4, (unsigned char)t226 == 4)) {
                    t227 = game_is_battle_active();
                    if (t227 != 0) {
                        (((struct o0_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE0) + 0x1);
                        (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                        (((struct o2_uchar *)0xC7F2EE0)->v) = t224;
                        game_pause_vibration_and_music();
                    }
                }
            }
        } else {
            t237 = input_get_start_pressed_pad();
            if ((((unsigned char)(*(signed char *)0xC7F3071) & t237) != 0) &&
                (t239 = *(signed char *)0xC7F2EE4, (unsigned char)t239 == 4)) {
                t240 = game_is_battle_active();
                if (t240 != 0) {
                    (((struct o0_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE0) + 0x1);
                    (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                    (((struct o2_uchar *)0xC7F2EE0)->v) = t237;
                    game_pause_vibration_and_music();
                }
            }
        }
        return game_draw_frame();
    }
    (((struct o0_uchar *)0xC7F2EE0)->v) = 0x1;
    (((struct oD_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct oC_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct oB_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct oA_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o9_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o8_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o7_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o6_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o5_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o4_uchar *)0xC7F2EE0)->v) = 0x0;
    (((struct o1_uchar *)0xC7F3074)->v) = 0x0;
    (((struct o0_uchar *)0xC7F3074)->v) = 0x0;
    (((struct o29_uchar *)0xC7F3028)->v) = 0x0;
    game_reset_objects();
    thunk_hit_load_object_table();
    cam_init_records();
    *(unsigned int *)0xC33F6B8 = 0x0;
    if (((*(signed char *)0xC7F300B) == 0) && (t255 = *(signed char *)0xC7F300E, t255 == 0)) {
        if ((*(signed char *)0xC7F301C) == 0) {
            t259 = ((int (*)(void))(ui_draw_challenger_info))();
        } else {
            t260 = ((int (*)(void))(ui_draw_win_counts_both))();
        }
        game_play_dispatch_state();
        cam_update_view_matrices();
        fxslot_update_all();
        game_frame_noop_hook();
    }
    (((struct o0_uint *)0xC7F3028)->v) = 0x0;
    if ((unsigned char)(*(signed char *)0xC7F2EE4) == 4) {
        t271 = game_is_battle_active();
        if ((t271 != 0) &&
            (t272 = *(signed char *)0xC7F3071, t273 = (((struct o0_int *)0xC494AF8)->v),
             t274 = *(signed char *)0xC7F3071,
             ((unsigned char)t272 & t273) != (unsigned char)t274)) {
            (((struct o0_uchar *)0xC7F2EE0)->v) = 0x3;
            (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
            game_pause_vibration_and_music();
        } else {
            t276 = input_get_start_pressed_pad();
            if ((((unsigned char)(*(signed char *)0xC7F3071) & t276) != 0) &&
                (t278 = *(signed char *)0xC7F2EE4, (unsigned char)t278 == 4)) {
                t279 = game_is_battle_active();
                if (t279 != 0) {
                    (((struct o0_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE0) + 0x1);
                    (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                    (((struct o2_uchar *)0xC7F2EE0)->v) = t276;
                    game_pause_vibration_and_music();
                }
            }
        }
    } else {
        t289 = input_get_start_pressed_pad();
        if ((((unsigned char)(*(signed char *)0xC7F3071) & t289) != 0) &&
            (t291 = *(signed char *)0xC7F2EE4, (unsigned char)t291 == 4)) {
            t292 = game_is_battle_active();
            if (t292 != 0) {
                (((struct o0_uchar *)0xC7F2EE0)->v) = ((*(signed char *)0xC7F2EE0) + 0x1);
                (((struct o1_uchar *)0xC7F2EE0)->v) = 0x0;
                (((struct o2_uchar *)0xC7F2EE0)->v) = t289;
                game_pause_vibration_and_music();
            }
        }
    }
    return game_draw_frame();
}

int pl_boss_update_frame(int a4)
{
    int stk[3];
    register int t0;
    register int t8;
    register int t29;
    register int t55;
    register int t67;
    register int t92;
    register int t93;
    register int t96;
    register int t132;
    register int t150;
    register int t176;
    register int t188;
    register int t213;
    register int t214;
    register int t217;
    int t25;
    int t54;
    register int t110;
    register int t111;
    int t112;
    register int t113;
    int t146;
    int t175;
    register int t231;
    register int t232;
    int t233;
    register int t234;

    t0 = *(signed char *)((a4 + 0x8));
    if (t0 != 0) {
        if (t0 != 1) {
            return t0;
        }
        if ((*(signed char *)0xC7F3192) == 0) {
            if (((((struct o720C_short *)(a4))->v)) != 0) {
                (((struct o720C_ushort *)(a4))->v) = (((((struct o720C_short *)(a4))->v)) - 1);
            }
            if ((*(signed char *)((a4 + 0x7215))) != 0) {
                t8 = *(signed char *)((a4 + 0x7215));
                (((struct o7215_uchar *)(a4))->v) = (t8 - 1);
                if ((unsigned char)(t8 - 1) == 0) {
                    (((struct o7214_uchar *)(a4))->v) =
                        (*(signed char *)((0xC338E12 + (*(signed char *)((a4 + 0x4))))));
                }
            }
        }
        if ((((((struct o7228_short *)(a4))->v)) == 0) &&
            (t25 = *(signed char *)((a4 + 0x7226)), t25 == 0)) {
            pl_clear_tint_flag(a4);
        } else {
            t29 = *(signed char *)((a4 + 0x7226));
            switch (t29) {
            case 32:
                pl_set_tint_magenta(a4);
                pl_mash_reduce_counter(a4, ((0x723E + a4) + 0x2));
                if (((*(signed char *)((a4 + 0x7240))) == 0) &&
                    (t54 = (((struct o7228_short *)(a4))->v), (int)t54 > 0)) {
                    (((struct o7240_uchar *)(a4))->v) = 0x14;
                    t55 = (((struct o7228_short *)(a4))->v);
                    (((struct o7228_ushort *)(a4))->v) = (t55 - 30);
                    if ((int)(short)(t55 - 30) <= 0) {
                        (((struct o7228_ushort *)(a4))->v) = 0x0;
                    }
                }
                break;
            case 64:
                pl_set_tint_orange(a4);
                break;
            case 96:
                pl_set_tint_cycle(a4);
                break;
            case 0x80:
                pl_set_tint_cyan(a4);
                break;
            }
            t67 = (((struct o7228_short *)(a4))->v);
            (((struct o7228_ushort *)(a4))->v) = (t67 - 1);
            if ((int)(short)(t67 - 1) <= 0) {
                (((struct o7226_uchar *)(a4))->v) = 0x0;
                (((struct o7228_ushort *)(a4))->v) = 0x0;
            }
        }
        pl_update_camera_side_flag(a4);
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((0x7264 + a4)) = *(struct mv3 *)((a4 + 0x20));
        }
        if ((*(signed char *)((a4 + 0x105))) != 0) {
            (((struct o105_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x105))) - 1);
        }
        if ((*(signed char *)((a4 + 0x106))) != 0) {
            (((struct o106_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x106))) - 1);
        }
        if ((*(signed char *)((a4 + 0x107))) != 0) {
            (((struct o107_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x107))) - 1);
        }
        if ((*(signed char *)((a4 + 0x7241))) != 0) {
            (((struct o7241_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x7241))) - 1);
        }
        (((struct o2D9_uchar *)(a4))->v) = 0x0;
        pl_boss_update_limits(a4);
        t92 = *(signed char *)((a4 + 0x9));
        switch (t92) {
        case 0:
            pl_boss_update_state(a4);
            break;
        case 1:
            pl_boss_update_action_f721e(a4);
            break;
        case 2:
            t96 = ((int (*)(int, int, int, int, int, int, int, int, int, int))(
                pl_state_dispatch_720a))(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0),
                                         *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                                         *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
                                         *(int *)((int)stk + 0 + 20));
            break;
        case 3:
            t93 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int, int))(
                pl_state29_update))(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0),
                               *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                               *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16),
                               *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24),
                               *(int *)((int)stk + 0 + 28));
            break;
        }
        (((struct o71FC_uint *)(a4))->v) = ((((struct o71F8_int *)(a4))->v));
        (((struct o71F8_uint *)(a4))->v) = ((((struct o2E4_int *)(a4))->v));
        (((struct o71CC_uint *)(a4))->v) = 0x0;
        pl_update_pos_delta(a4);
        if (((*(signed char *)((a4 + 0x71A4))) == (*(signed char *)((a4 + 0x71B5)))) &&
            ((t110 = *(signed char *)((a4 + 0x71A5)), t111 = *(signed char *)((a4 + 0x71B6)),
              t110 == t111) &&
             (t112 = (((struct o719E_short *)(a4))->v), t113 = (((struct o71B8_short *)(a4))->v),
              t112 == t113))) {
            (((struct o72B0_uchar *)(a4))->v) = 0x1;
        } else {
            (((struct o72B0_uchar *)(a4))->v) = 0x0;
        }
        (((struct o71B5_uchar *)(a4))->v) = (*(signed char *)((a4 + 0x71A4)));
        (((struct o71B6_uchar *)(a4))->v) = (*(signed char *)((a4 + 0x71A5)));
        (((struct o71B8_ushort *)(a4))->v) = ((((struct o719E_short *)(a4))->v));
        return 0x71B8;
    }
    *(unsigned char *)((a4 + 0x8)) = ((*(signed char *)((a4 + 0x8))) + 0x1);
    (((struct o71BA_uchar *)(a4))->v) = 0x0;
    (((struct o71BC_uchar *)(a4))->v) = 0x0;
    pl_start_motion(a4, 0x0, 0x0);
    (((struct o7194_uint *)(a4))->v) = ((((struct o718C_int *)(a4))->v));
    (((struct o7190_uint *)(a4))->v) = ((((struct o718C_int *)(a4))->v));
    (((struct o7214_uchar *)(a4))->v) =
        (*(signed char *)((0xC338E12 + (*(signed char *)((a4 + 0x4))))));
    *(int *)((int)stk + 8) = a4;
    if ((*(signed char *)0xC7F3192) == 0) {
        if (((((struct o720C_short *)(a4))->v)) != 0) {
            (((struct o720C_ushort *)(a4))->v) = (((((struct o720C_short *)(a4))->v)) - 1);
        }
        if ((*(signed char *)((a4 + 0x7215))) != 0) {
            t132 = *(signed char *)((a4 + 0x7215));
            (((struct o7215_uchar *)(a4))->v) = (t132 - 1);
            if ((unsigned char)(t132 - 1) == 0) {
                (((struct o7214_uchar *)(a4))->v) =
                    (*(signed char *)((0xC338E12 + (*(signed char *)((a4 + 0x4))))));
            }
        }
    }
    if ((((((struct o7228_short *)(a4))->v)) == 0) &&
        (t146 = *(signed char *)((a4 + 0x7226)), t146 == 0)) {
        pl_clear_tint_flag(a4);
    } else {
        t150 = *(signed char *)((a4 + 0x7226));
        switch (t150) {
        case 32:
            pl_set_tint_magenta(a4);
            pl_mash_reduce_counter(a4, ((0x723E + a4) + 0x2));
            if (((*(signed char *)((a4 + 0x7240))) == 0) &&
                (t175 = (((struct o7228_short *)(a4))->v), (int)t175 > 0)) {
                (((struct o7240_uchar *)(a4))->v) = 0x14;
                t176 = (((struct o7228_short *)(a4))->v);
                (((struct o7228_ushort *)(a4))->v) = (t176 - 30);
                if ((int)(short)(t176 - 30) <= 0) {
                    (((struct o7228_ushort *)(a4))->v) = 0x0;
                }
            }
            break;
        case 64:
            pl_set_tint_orange(a4);
            break;
        case 96:
            pl_set_tint_cycle(a4);
            break;
        case 0x80:
            pl_set_tint_cyan(a4);
            break;
        }
        t188 = (((struct o7228_short *)(a4))->v);
        (((struct o7228_ushort *)(a4))->v) = (t188 - 1);
        if ((int)(short)(t188 - 1) <= 0) {
            (((struct o7226_uchar *)(a4))->v) = 0x0;
            (((struct o7228_ushort *)(a4))->v) = 0x0;
        }
    }
    pl_update_camera_side_flag(a4);
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((0x7264 + a4)) = *(struct mv3 *)((a4 + 0x20));
    }
    if ((*(signed char *)((a4 + 0x105))) != 0) {
        (((struct o105_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x105))) - 1);
    }
    if ((*(signed char *)((a4 + 0x106))) != 0) {
        (((struct o106_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x106))) - 1);
    }
    if ((*(signed char *)((a4 + 0x107))) != 0) {
        (((struct o107_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x107))) - 1);
    }
    if ((*(signed char *)((a4 + 0x7241))) != 0) {
        (((struct o7241_uchar *)(a4))->v) = ((*(signed char *)((a4 + 0x7241))) - 1);
    }
    (((struct o2D9_uchar *)(a4))->v) = 0x0;
    pl_boss_update_limits(a4);
    t213 = *(signed char *)((a4 + 0x9));
    switch (t213) {
    case 0:
        pl_boss_update_state(a4);
        break;
    case 1:
        pl_boss_update_action_f721e(a4);
        break;
    case 2:
        t217 = ((int (*)(int, int, int, int, int))(pl_state_dispatch_720a))(a4, 0x0, 0x0, 0x0, a4);
        break;
    case 3:
        t214 = ((int (*)(int, int, int, int, int))(pl_state29_update))(a4, 0x0, 0x0, 0x0, a4);
        break;
    }
    (((struct o71FC_uint *)(a4))->v) = ((((struct o71F8_int *)(a4))->v));
    (((struct o71F8_uint *)(a4))->v) = ((((struct o2E4_int *)(a4))->v));
    (((struct o71CC_uint *)(a4))->v) = 0x0;
    pl_update_pos_delta(a4);
    if (((*(signed char *)((a4 + 0x71A4))) == (*(signed char *)((a4 + 0x71B5)))) &&
        ((t231 = *(signed char *)((a4 + 0x71A5)), t232 = *(signed char *)((a4 + 0x71B6)),
          t231 == t232) &&
         (t233 = (((struct o719E_short *)(a4))->v), t234 = (((struct o71B8_short *)(a4))->v),
          t233 == t234))) {
        (((struct o72B0_uchar *)(a4))->v) = 0x1;
    } else {
        (((struct o72B0_uchar *)(a4))->v) = 0x0;
    }
    (((struct o71B5_uchar *)(a4))->v) = (*(signed char *)((a4 + 0x71A4)));
    (((struct o71B6_uchar *)(a4))->v) = (*(signed char *)((a4 + 0x71A5)));
    (((struct o71B8_ushort *)(a4))->v) = ((((struct o719E_short *)(a4))->v));
    return 0x71B8;
}

int menu_title_intro_update(int a4, int a5, float f4)
{
    int t0;
    int t1;
    register int t2;
    register int t3;

    t2 = *(signed char *)0xC7F4726;
    if (t2 != 0) {
        if (t2 != 1) {
            if (t2 != 2) {
                if (t2 == 3) {
                    t3 = ((int (*)(int, int, float))(title_screen_update_intro))(0xC7F4726, a5, f4);
                    if (((*(signed char *)0xC7F4728) != 0) &&
                        (t0 = *(signed char *)0xC7F4729, t0 != 0)) {
                        (((struct o0_uchar *)0xC7F4725)->v) = ((*(signed char *)0xC7F4725) + 0x2);
                        (((struct o3_uchar *)0xC7F4725)->v) = 0x0;
                        (((struct o2_uchar *)0xC7F4725)->v) = 0x0;
                        (((struct o1_uchar *)0xC7F4725)->v) = 0x0;
                    }
                    obj_tick_class(0x5);
                    return obj_update_matrices_class(0x5);
                }
                return t2;
            }
            t0 = ((int (*)(int, int, float))(title_screen_update_intro))(0xC7F4726, a5, f4);
            t0 = input_get_start_trigger_sides();
            if (t0 != 0) {
                bgm_stop_all();
                snd_play_side_se(0x0, 0x43);
                (((struct o1_uchar *)0xC7F4725)->v) = ((*(signed char *)0xC7F4726) + 0x1);
                (((struct o15_uchar *)0xC7F4725)->v) = 0x1;
            }
            t0 = *(int *)0xC494B0C;
            *(unsigned int *)0xC494B0C = (t0 - 1);
            if (((t0 - 1) == 0) && (t1 = *(signed char *)0xC7F473A, t1 == 0)) {
                return game_request_exit(0x0);
            }
            obj_tick_class(0x5);
            return obj_update_matrices_class(0x5);
        }
        t0 = ((int (*)(int, int, float))(title_screen_update_intro))(0xC7F4726, a5, f4);
    } else {
        (((struct o1_uchar *)0xC7F4725)->v) = ((*(signed char *)0xC7F4726) + 0x1);
        (((struct o3_uchar *)0xC7F4725)->v) = 0x0;
        (((struct o2_uchar *)0xC7F4725)->v) = 0x0;
        (((struct o4_uchar *)0xC7F4725)->v) = 0x0;
        (((struct o9_uchar *)0xC7F4725)->v) = 0x3C;
        fxslot_setup_scene_lights(0x3, 0x0);
        (((struct o8_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        (((struct o4_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        (((struct o0_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        game_reset_objects();
        cam_request_mode(0x1C, 0x0, 0xF0);
        t0 = ((int (*)(void))(title_screen_update_intro))();
    }
    obj_tick_class(0x5);
    obj_update_matrices_class(0x5);
    if ((*(signed char *)0xC7F472E) != 0) {
        (((struct o9_uchar *)0xC7F4725)->v) = ((*(signed char *)0xC7F472E) - 1);
    }
    if ((*(signed char *)0xC7F472E) == 0) {
        t0 = input_get_start_trigger_sides();
        if (t0 != 0) {
            (((struct o0_uchar *)0xC7F4725)->v) = ((*(signed char *)0xC7F4725) + 0x1);
            (((struct o1_uchar *)0xC7F4725)->v) = 0x0;
            (((struct o2_uchar *)0xC7F4725)->v) = 0x0;
            (((struct o3_uchar *)0xC7F4725)->v) = 0x0;
        }
    }
    t0 = *(signed char *)0xC7F4728;
    t1 = t0;
    if (t0 != 0) {
        t0 = *(signed char *)0xC7F4726;
        (((struct o1_uchar *)0xC7F4725)->v) = (t0 + 0x1);
        *(unsigned int *)0xC494B0C = 0xE10;
        t1 = (t0 + 0x1);
    }
    return t1;
}
