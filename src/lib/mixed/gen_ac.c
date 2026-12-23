/* Straight-line functions with calls and guards (batch gen_ac): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[6]; } Stk6;
struct o0_float { float v; };
struct o0_int { int v; };
struct o0_short { short v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o10_float { char p[0x10]; float v; };
struct o10_int { char p[0x10]; int v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o101_uchar { char p[0x101]; unsigned char v; };
struct o106_uchar { char p[0x106]; unsigned char v; };
struct o108_uchar { char p[0x108]; unsigned char v; };
struct o10C4_int { char p[0x10C4]; int v; };
struct o10E8_int { char p[0x10E8]; int v; };
struct o14_int { char p[0x14]; int v; };
struct o14_short { char p[0x14]; short v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o16_short { char p[0x16]; short v; };
struct o18_int { char p[0x18]; int v; };
struct o18_short { char p[0x18]; short v; };
struct o18_uint { char p[0x18]; unsigned int v; };
struct o1B_uchar { char p[0x1B]; unsigned char v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1C_uchar { char p[0x1C]; unsigned char v; };
struct o1C_uint { char p[0x1C]; unsigned int v; };
struct o1D_uchar { char p[0x1D]; unsigned char v; };
struct o1F_uchar { char p[0x1F]; unsigned char v; };
struct o2_short { char p[0x2]; short v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o20_uint { char p[0x20]; unsigned int v; };
struct o23_uchar { char p[0x23]; unsigned char v; };
struct o24_float { char p[0x24]; float v; };
struct o24_uchar { char p[0x24]; unsigned char v; };
struct o24_uint { char p[0x24]; unsigned int v; };
struct o26_uchar { char p[0x26]; unsigned char v; };
struct o28_float { char p[0x28]; float v; };
struct o28_uint { char p[0x28]; unsigned int v; };
struct o2C_float { char p[0x2C]; float v; };
struct o2C_uint { char p[0x2C]; unsigned int v; };
struct o2DC_int { char p[0x2DC]; int v; };
struct o2E4_int { char p[0x2E4]; int v; };
struct o2E8_int { char p[0x2E8]; int v; };
struct o2F4_int { char p[0x2F4]; int v; };
struct o2F8_int { char p[0x2F8]; int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o30_float { char p[0x30]; float v; };
struct o30_uint { char p[0x30]; unsigned int v; };
struct o34_uint { char p[0x34]; unsigned int v; };
struct o38_float { char p[0x38]; float v; };
struct o38_uint { char p[0x38]; unsigned int v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_short { char p[0x4]; short v; };
struct o4_uchar { char p[0x4]; unsigned char v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o40_float { char p[0x40]; float v; };
struct o40_int { char p[0x40]; int v; };
struct o40_uchar { char p[0x40]; unsigned char v; };
struct o40_uint { char p[0x40]; unsigned int v; };
struct o44_float { char p[0x44]; float v; };
struct o44_uint { char p[0x44]; unsigned int v; };
struct o48_float { char p[0x48]; float v; };
struct o48_ushort { char p[0x48]; unsigned short v; };
struct o4A_ushort { char p[0x4A]; unsigned short v; };
struct o4C_float { char p[0x4C]; float v; };
struct o4C_short { char p[0x4C]; short v; };
struct o4C_ushort { char p[0x4C]; unsigned short v; };
struct o5_uchar { char p[0x5]; unsigned char v; };
struct o5C_float { char p[0x5C]; float v; };
struct o6_uchar { char p[0x6]; unsigned char v; };
struct o7_uchar { char p[0x7]; unsigned char v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71CC_int { char p[0x71CC]; int v; };
struct o71CC_uint { char p[0x71CC]; unsigned int v; };
struct o71F4_short { char p[0x71F4]; short v; };
struct o71F8_int { char p[0x71F8]; int v; };
struct o721E_uchar { char p[0x721E]; unsigned char v; };
struct o7222_uchar { char p[0x7222]; unsigned char v; };
struct o7236_uchar { char p[0x7236]; unsigned char v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uchar { char p[0x8]; unsigned char v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct o9_uchar { char p[0x9]; unsigned char v; };
struct oA_uchar { char p[0xA]; unsigned char v; };
struct oC_float { char p[0xC]; float v; };
struct oC_int { char p[0xC]; int v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_short { char p[0xF0]; short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
struct oF2_short { char p[0xF2]; short v; };
struct oF2_ushort { char p[0xF2]; unsigned short v; };
struct o4E_ushort { char p[0x4E]; unsigned short v; };
struct o50_ushort { char p[0x50]; unsigned short v; };
struct o52_ushort { char p[0x52]; unsigned short v; };
int ADXCRS_Lock(void);
int ADXCRS_Unlock(void);
int ADXERR_CallErrFunc(int, ...);
int ADXSTM_GetCurOfst(int, int);
int pl_reset_model_parts_noop_hook(void);
int ui_sprite_queue_add(int, int, int);
int ui_draw_text_stub(void);
int ui_fade_reset(void);
int obj_create(int, int, int);
int fxslot_start_player_light(int);
int gfx_fog_disable(void);
int obj_part_set_model(int, int, int);
int pl_sway_reset(int);
int pl_held_item_set_mode15(int);
int pl_held_item_release(int);
int pl_falcon_aim_at_target(int);
int pl_for_each_part_slot(int, int, int, int);
int pl_reset_scale(int);
int pl_clear_tint_flag(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_spawn_hit_effect_with_se(int);
int pl_spawn_floor_impact(int);
int pl_can_release_held_item(int);
int pl_apply_velocity(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_landed(int);
int obj_set_record_char(int, int);
int pl_end_action_choose_state(int);
int bgm_stop_all(void);
int snd_play_char_voice(int, int);
int obj_set_mode_owner(int, int);
int stage_gimmick_20_is_turn_negative(int, int);
int fx_spawn_34(int, int);
int dbg_print_at(int, float, float);
int pl_get_part_by_type(int, int, int);
int attract_setup_demo_round(void);
int attract_ranking_step(void);
int attract_urls_end(void);
float ui_get_text_y_offset(void);
int cam_set_shake_ramp(int, int);
int nlObjPutUseViewMatrix(int);
int nlSetLightColor(float, float, float);
int gfx_set_background_color(int, int, int);
int math_atan_angle16(float);
int nlPopMatrix(int);
int nlPushMatrix(int);
int nlScale(float, float, float);
int nlScaleV(int);
int nlTranslateV(int);
int nlUnitMatrix(void);
int math_vec3_normalize_fast(int, int, int, float, float, float, float);
int syRtcDbgWriteLog(int);
int _modls(int);
int _quick_evn_mvn(int);
int _quick_odd_mvn(int, int, int);
int sys_strided_copy_masked(int, int, int, int, int, int);
int kmSetUserClipping(int, int, int, int, int, int);
int gdFsOpenRange(int, int, int);
int vib_port_has_vibration(int);
int pdVibMxStop(int);
int ADXT_Stop(void);
int ADXT_GetErrCode(int);
int ADXT_ClearErrCode(int);
int adxf_CloseSjStm(int);
int kmCreateTextureSurface(int, int, int, int);
int kmLoadTexture(int, int, int, int);
int kmtex_GetTextureLevel(int, int);
int kdRecvFrame(void);
int kdGetDeviceInfo(int);
int kdDevGetLCDInfo(int, int);
int kdSetCallback(int, int, int);
int ADXSTMF_Create(int, int, int, int);
int ADXSTM_Stop(int);
int kmi_fb_alloc_block(int, int, int);
int kmi_convert_address_64to32(int);
int kmiWriteRegister(int, int);
int kmiCopyToFrameBuffer(int, int, int);
int mpdrv_dpf(int, ...);
int mpdrv_set_getminfo_ns(int, int, int);
int mw_rna_snd_set_pan(int, int, int);
extern float _builtin_sqrtf(float);
extern int _builtin_tas(char *);
extern int mwRnaErrCallFunc();
int strncpy(int, int, int);
int fx_spawn_banner_challenge(void);
int fx_spawn_banner_action(void);
int fx_spawn_banner_time_up(void);
int fx_spawn_banner_ko(void);
int fx_spawn_banner_hurry_up(void);
int fx_spawn_banner_double_ko(void);
int fx_spawn_banner_victory(void);
int fx_spawn_banner_continue(void);
int fx_spawn_banner_perfect(void);
int fx_spawn_banner_the_end(void);
int fx_spawn_banner_new_challenger(void);
int fx_spawn_banner_draw(void);
int ai_reaction_check_0(int a4, int a5);
int pl_garuda_mode04_phase2(int a4);
int pl_reset_model_parts(int a4);
int snd_check_adx_errors(void);
int menu_ui_spawn_19(void);
int menu_ui_spawn_25(int a4, int a5, int a6);
int menu_ui_spawn_33(void);
int stage_gimmick_20_turn_to_target(int a4, int a5, int a6);
int item_bomb_init_fuse_parts(int a4, int a5);
int kmtex_load_small_vq(int a4, int a5, int a6, int a7);
int kmiTAallocEx(int a4, int a5, int a6);
int kmiInitializeBackGroundPlane(void);
int opt_game_settings_queue_panel(int a4);
int cmd_input_step_release(int a4, int a5);
int hit_debug_draw_sphere(int a4, float f4, float f5, float f6, float f7);
int cmd_input_step_complete(int a4, int a5);
int hit_debug_draw_box(int a4, int a5, float f4, float f5, float f6);
int item_chest_appear(int a4, int a5, int a6, int a7);
int pl_mode04_phase0(int a4);
int pl_mode04_phase4(int a4);
int pl_mode15_cls09_10_12_f1(int a4);
int pl_init_part_visibility(int a4);
int vib_stop_all(void);
int pl_start_power_form_attack(int a4, int a5, int a6, int a7);
int attract_check_start_button(void);
int attract_screen_urls(void);
int nl_set_user_clip_lists(int a4, int a5, int a6, int a7, int a8);
int nl_texture_slot_load(int a4, int a5, int a6);
int pdVmsLcdIsReady(int a4);
int kmtex_calc_vq_size(int a4);
int mpdrv_read_response(int a4, int a5);
int continue_menu_init_elements(void);
int obj_update_matrices_displaced(int a4, int a5, int a6, int a7);
int game_init_cpu_level(void);
int game_request_exit(int a4);
int pl_mode15_cls11_f0(int a4);
int pl_kraken_step_shot_salvo(int a4, int a5);
int obj_reset_part_transforms(int a4);
float obj_update_distance_cull(int a4);
int testmode_game_config_load(void);
int testmode_draw_text_table(int a4, int a5);
int testmode_draw_text_table_8px(int a4, int a5);
void ui_draw_no_challenge(int a4);
int syRtcAicaGetCount(int a4);
int gdFsCreateHnG(int a4, int a5, int a6, int a7);
int kmi_display_registers_commit(void);
int kmSetPixelClipping(int a4, int a5, int a6, int a7);
int kdSetGetMediaInfoEx(int a4, int a5, int a6, int a7);
int ADXSTM_OpenRange(int a4, int a5, int a6);
int mwRnaSetOutPan(int a4, int a5, int a6, int a7);
int kmiQueryFinishDMA(int a4);
int pl_mode15_cls15_f0_phase1(int a4);
int pl_match_neutral_move_input(int a4, int a5);
int ADXF_Stop(int a4);
int opt_page3_pad_pressed(int a4, int a5, int a6, int a7);
int opt_page4_pad_pressed(int a4, int a5);
int omake_pad_pressed(int a4, int a5);
int continue_menu_pad_pressed(int a4, int a5);
int vec3s_midpoint_to_vec3f(int a4, int a5, int a6, int a7, int a8);
int math_dir_xyz_normalized(int a4, Stk6 s, float f4, float f5, float f6, float f7);
int ai_calc_angle_to_target(int a4);
int game_poll_start_button(void);
int save_unlock_set2_by_clear_count(int a4);
int pl_falcon_attack_kind68_phase3(int a4);
int pl_jack_mode04_phase0(int a4);
int game_get_power_form_side(void);
int math_sin_reduce_quadrant(int a4, int a5, int a6, int a7, float f4);

int kmtex_load_small_vq(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t6;
    register int t7;

    t0 = kmtex_GetTextureLevel(a6, a6);
    if ((a7 & 1) != 0) {
        t6 = ((*(int *)(((t0 << 2) + 0xC15AC04))) + 0xA);
        t7 = (*(int *)(((t0 << 2) + 0xC15AB0C)));
    } else {
        t6 = (*(int *)(((t0 << 2) + 0xC15ABD8)));
        t7 = (*(int *)(((t0 << 2) + 0xC15AAF0)));
    }
    kmiCopyToFrameBuffer(a4, a5, t7);
    return kmiCopyToFrameBuffer((a4 + 0x800), (a5 + t7), t6);
}

int kmiInitializeBackGroundPlane(void)
{
    (((struct o0_uint *)0xC817064)->v) = 0x80800000;
    (((struct o4_uint *)0xC817064)->v) = 0x20800000;
    (((struct o8_uint *)0xC817064)->v) = 0x0;
    (((struct oC_uint *)0xC817064)->v) = 0x40000000;
    (((struct o10_uint *)0xC817064)->v) = 0x43820000;
    (((struct o14_uint *)0xC817064)->v) = 0x3727C5AC;
    (((struct o18_uint *)0xC817064)->v) = 0xFF000000;
    (((struct o1C_uint *)0xC817064)->v) = 0x43160000;
    (((struct o20_uint *)0xC817064)->v) = 0x40000000;
    (((struct o24_uint *)0xC817064)->v) = 0x3727C5AC;
    (((struct o28_uint *)0xC817064)->v) = 0xFF000000;
    (((struct o2C_uint *)0xC817064)->v) = 0x440C0000;
    (((struct o30_uint *)0xC817064)->v) = 0x43820000;
    (((struct o34_uint *)0xC817064)->v) = 0x3727C5AC;
    (((struct o38_uint *)0xC817064)->v) = 0xFF000000;
    (((struct o4_uint *)0xC81716C)->v) = ((((struct o14_int *)0xC817064)->v));
    (((struct o0_uint *)0xC81716C)->v) = 0x1000000;
    return 0x0;
}

int pdVmsLcdIsReady(int a4)
{
    int stk[5];
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    register int t6;
    int t7;

    *(unsigned int *)(((int)stk + 0)) = a4;
    t0 = kdGetDeviceInfo(a4);
    t1 = kdDevGetLCDInfo((((int)stk + 0) + 0x4), t0);
    if (((int)t1 >= 0) && ((t2 = *(int *)((t0 + 0x0)), t2 == 14) && ((t3 = *(short *)(((int)stk + 4)), (unsigned short)t3 == 1) && ((t4 = *(short *)(((int)stk + 6)), (unsigned short)t4 == 0xC0) && ((t5 = *(short *)(((int)stk + 8)), (unsigned short)t5 == 1) && ((t6 = *(signed char *)(((int)stk + 10)), t6 == 0) && (t7 = *(signed char *)(((int)stk + 11)), t7 == 0))))))) {
        return 0x1;
    }
    return 0x0;
}

int kmtex_calc_vq_size(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    register int t6;
    register int t7;
    register int t8;
    register int t9;

    t0 = *(int *)((a4 + 0x10));
    t1 = *(int *)((a4 + 0xC));
    if (((*(int *)((a4 + 0x18))) & 0x1) != 0) {
        t2 = ((unsigned int)((unsigned int)t0 >> 1) >> 1);
        if ((unsigned int)((unsigned int)((unsigned int)t1 >> 1) >> 1) < (unsigned int)((unsigned int)((unsigned int)t0 >> 1) >> 1)) {
            t2 = ((unsigned int)((unsigned int)t1 >> 1) >> 1);
        }
        t3 = ((unsigned int)((unsigned int)t0 >> 1) >> 1);
        t4 = ((unsigned int)((unsigned int)t1 >> 1) >> 1);
        t5 = (((unsigned int)t1 >> 1) * ((unsigned int)t0 >> 1));
        if ((unsigned int)t2 > (unsigned int)0x1) {
            t6 = t2;
            t2 = ((unsigned int)((unsigned int)t0 >> 1) >> 1);
            t7 = ((unsigned int)((unsigned int)t1 >> 1) >> 1);
            t8 = (((unsigned int)t1 >> 1) * ((unsigned int)t0 >> 1));
            for (;;) {
                t9 = (t7 * t2);
                t7 = ((unsigned int)t7 >> 1);
                t2 = ((unsigned int)t2 >> 1);
                t6 = ((unsigned int)t6 >> 1);
                t8 = (t8 + t9);
                if ((unsigned int)t6 <= (unsigned int)0x1) {
                    break;
                }
            }
            t3 = t2;
            t4 = t7;
            t5 = t8;
        }
        t2 = (t5 + (t4 * t3));
        if (t4 == t3) {
            t2 = (t5 + 0x2);
        }
        t3 = (t2 + 0xA);
    } else {
        t2 = (((unsigned int)t1 >> 1) * ((unsigned int)t0 >> 1));
        if ((*(int *)((a4 + 0xC))) == 8) {
            t4 = (((unsigned int)t1 >> 1) * ((unsigned int)t0 >> 1));
            if ((*(int *)((a4 + 0x10))) == 8) {
                t4 = ((((unsigned int)t1 >> 1) * ((unsigned int)t0 >> 1)) + 0x10);
            }
            t2 = t4;
        }
        t3 = t2;
    }
    return (t3 + 0x800);
}

int mpdrv_read_response(int a4, int a5)
{
    int stk[1];
    register int t13;

    *(unsigned int *)(((int)stk + 0)) = (*(int *)((a5 + 0x0)));
    if (((((struct o10C4_int *)((*(int *)0xC843924)))->v)) == 1) {
        *(unsigned char *)((a4 + 0xB)) = (*(signed char *)((((int)stk + 0) + 0x0)));
        *(unsigned char *)((a4 + 0xA)) = (*(signed char *)(((((int)stk + 0) + 0x1) + 0x0)));
        *(unsigned char *)((a4 + 0x9)) = (*(signed char *)((((((int)stk + 0) + 0x1) + 0x1) + 0x0)));
        *(unsigned char *)((a4 + 0x8)) = (*(signed char *)(((((((int)stk + 0) + 0x1) + 0x1) + 0x1) + 0x0)));
    } else {
        *(unsigned char *)((a4 + 0x8)) = (*(signed char *)((((int)stk + 0) + 0x0)));
        *(unsigned char *)((a4 + 0x9)) = (*(signed char *)(((((int)stk + 0) + 0x1) + 0x0)));
        *(unsigned char *)((a4 + 0xA)) = (*(signed char *)((((((int)stk + 0) + 0x1) + 0x1) + 0x0)));
        *(unsigned char *)((a4 + 0xB)) = (*(signed char *)(((((((int)stk + 0) + 0x1) + 0x1) + 0x1) + 0x0)));
    }
    t13 = *(signed char *)((a4 + 0x8));
    if ((unsigned char)t13 == 0xFF) {
        *(unsigned int *)((a4 + 0x14)) = 0xFFFFFFFF;
    } else {
        if ((int)(unsigned char)t13 < (int)0xE0) {
            *(unsigned int *)((a4 + 0x14)) = 0x0;
        } else {
            *(unsigned int *)((a4 + 0x14)) = (*(int *)(((a5 + 0x4) + 0x0)));
        }
    }
    return 0x0;
}

int syRtcAicaGetCount(int a4)
{
    int stk[7];
    register int t0;
    register int t1;
    register int t2;

    *(unsigned int *)(((int)stk + 8)) = a4;
    *(int *)((int)stk + 4) = 0x1;
    *(int *)((int)stk + 0) = 0x1;
    t0 = sys_strided_copy_masked(0xA0710000, (((int)stk + 8) + 0xC), 0x4, 0x2, 0x1, 0x1);
    if (t0 != 0) {
        return 0xFFFFFFFF;
    }
    t1 = *(int *)(((int)stk + 8));
    *(unsigned int *)(((int)stk + 16)) = (((int)stk + 8) + 0xC);
    t2 = *(int *)(((((int)stk + 8) + 0xC) + 0x0));
    *(unsigned int *)(((int)stk + 12)) = ((((int)stk + 8) + 0xC) + 0x4);
    *(unsigned int *)((t1 + 0x0)) = (((t2 << 16) & 0xFFFF0000) | (unsigned short)(*(int *)((((((int)stk + 8) + 0xC) + 0x4) + 0x0))));
    syRtcDbgWriteLog((*(int *)(((*(int *)(((int)stk + 16))) + 0x0))));
    syRtcDbgWriteLog((*(int *)(((*(int *)(((int)stk + 12))) + 0x0))));
    return 0x0;
}

int gdFsCreateHnG(int a4, int a5, int a6, int a7)
{
    if (((((struct o4C_short *)(a4))->v)) != 0) {
        return 0x0;
    }
    *(unsigned int *)((a4 + 0x4)) = a5;
    *(unsigned int *)((a4 + 0x8)) = a6;
    *(unsigned int *)((a4 + 0xC)) = a7;
    *(unsigned int *)((a4 + 0x10)) = ((int)(a7 + 0x7FF) >> 11);
    *(unsigned int *)((a4 + 0x14)) = 0x0;
    *(unsigned int *)((a4 + 0x18)) = 0x0;
    *(unsigned int *)((a4 + 0x1C)) = 0x0;
    *(unsigned int *)((a4 + 0x20)) = 0x0;
    *(unsigned int *)((a4 + 0x24)) = 0x0;
    *(unsigned int *)((a4 + 0x2C)) = 0x0;
    *(unsigned int *)((a4 + 0x34)) = 0x0;
    *(unsigned int *)((a4 + 0x3C)) = 0x0;
    (((struct o40_uint *)(a4))->v) = 0x0;
    (((struct o44_uint *)(a4))->v) = 0x0;
    (((struct o48_ushort *)(a4))->v) = 0x0;
    (((struct o4A_ushort *)(a4))->v) = 0x0;
    (((struct o4C_ushort *)(a4))->v) = 0x1;
    (((struct o4E_ushort *)(a4))->v) = (*(short *)0xC15A274);
    (((struct o50_ushort *)(a4))->v) = 0x0;
    (((struct o52_ushort *)(a4))->v) = 0x0;
    return a4;
}

int kmi_display_registers_commit(void)
{
    kmiWriteRegister(0x68, ((((struct o0_int *)0xC81726C)->v)));
    kmiWriteRegister(0x6C, ((((struct o4_int *)0xC81726C)->v)));
    kmiWriteRegister(0x5C, ((((struct oC_int *)0xC81726C)->v)));
    kmiWriteRegister(0x4C, ((((struct o10_int *)0xC81726C)->v)));
    kmiWriteRegister(0x118, ((((struct o0_int *)0xC8172B4)->v)));
    kmiWriteRegister(0xF4, ((((struct o4_int *)0xC8172B4)->v)));
    kmiWriteRegister(0x48, ((((struct o18_int *)0xC81726C)->v)));
    kmiWriteRegister(0x44, (((((struct o14_int *)0xC81726C)->v)) & 0xFFFFFFFE));
    return (kmiWriteRegister(0xE8, (((((struct o8_int *)0xC8172B4)->v)) | 0x8)));
}

int kmSetPixelClipping(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t2;
    register int t8;
    register int t9;
    register int t10;
    register int t11;

    if (((int)a4 <= (int)a6) && ((int)a5 <= (int)a7)) {
        t0 = a6;
        if ((int)a6 > (int)0x7FF) {
            t0 = 0x7FF;
        }
        t2 = a7;
        if ((int)a7 > (int)0x7FF) {
            t2 = 0x7FF;
        }
        t8 = a4;
        t9 = a5;
        t10 = t0;
        t11 = t2;
        if ((*(int *)0xC816FE8) == 4) {
            t8 = ((a4 + 0x1) & 0xFFFFFFFE);
            t9 = ((a5 + 0x1) & 0xFFFFFFFE);
            t10 = (t0 & 0xFFFFFFFE);
            t11 = (t2 & 0xFFFFFFFE);
        }
        (((struct o0_uint *)0xC81726C)->v) = ((t8 & 0x7FF) | ((t10 & 0x7FF) << 16));
        (((struct o4_uint *)0xC81726C)->v) = (((t11 & 0x7FF) << 16) | (t9 & 0x7FF));
        return 0x0;
    }
    return 0xDDDD;
}

int kdSetGetMediaInfoEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_getminfo_ns(a4, a5, a6);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a7, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int ADXSTM_OpenRange(int a4, int a5, int a6)
{
    register int t0;
    register int t3;

    t0 = gdFsOpenRange(a4, a5, a6);
    if (t0 == 0) {
        ADXERR_CallErrFunc(0xC15B154);
        return 0x0;
    }
    t3 = ADXSTMF_Create(t0, 0x0, (((a5 << 8) << 2) << 1), a6);
    strncpy((t3 + 0x40), 0xC15B18C, 0x20);
    return t3;
}

int mwRnaSetOutPan(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;

    if (a4 == 0) {
        return ((int (*)(int, int, int, int))(mwRnaErrCallFunc))(0xC15B31C, a5, a6, a7);
    }
    t0 = 0xFFFFFFF1;
    if ((int)a6 < (int)0xFFFFFFF1) {
    } else {
        t1 = a6;
        if ((int)a6 > (int)0xF) {
            t1 = 0xF;
        }
        t0 = t1;
    }
    *(unsigned int *)((((a5 << 2) + (a4 + 0x64)) + 0x0)) = t0;
    t1 = mw_rna_snd_set_pan(((((struct o40_int *)(a4))->v)), a5, t0);
    if (t1 != 0) {
        return ((int (*)(int))(mwRnaErrCallFunc))(0xC15B47C);
    }
    return t1;
}

int kmiQueryFinishDMA(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    int t7;

    for (;;) {
        t0 = 0xC8424A8;
        t1 = 0xC8424A8;
        t2 = 0x0;
        t3 = 0x0;
        t4 = 0xC8424A8;
        t5 = 0xC8424A8;
        for (;;) {
            if (((*(int *)((t0 + 0x0))) == a4) && (t7 = *(int *)((t1 + 0x18)), (t7 & 0x3) != 0)) {
                break;
            }
            t2 = (t2 + 0x1);
            t1 = (t1 + 0x20);
            t0 = (t0 + 0x20);
            if ((unsigned int)t2 >= (unsigned int)0x8) {
                t3 = (t3 + 0x1);
                t5 = (t5 + 0x100);
                t4 = (t4 + 0x100);
                if ((unsigned int)t3 >= (unsigned int)0x2) {
                    return 0x1;
                }
                t0 = 0x0;
                t2 = 0x0;
                t1 = 0x0;
                t0 = (t0 + t5);
                t1 = (t1 + t4);
                continue;
            }
        }
        break;
    }
    return 0x0;
}

int ADXF_Stop(int a4)
{
    int stk[1];

    if (a4 == 0) {
        return 0xFFFFFFFD;
    }
    if ((*(int *)((a4 + 0x4))) == 0) {
        return 0xFFFFFFFF;
    }
    if ((*(signed char *)((a4 + 0x1))) != 1) {
        ADXCRS_Lock();
        ADXSTM_Stop((*(int *)((a4 + 0x4))));
        ADXSTM_GetCurOfst((*(int *)((a4 + 0x4))), ((int)stk + 0));
        *(unsigned int *)((a4 + 0x24)) = (*(int *)(((int)stk + 0)));
        adxf_CloseSjStm(a4);
        *(unsigned char *)((a4 + 0x1)) = 0x1;
        ADXCRS_Unlock();
    }
    return (*(int *)((a4 + 0x18)));
}

