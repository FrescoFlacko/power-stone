/* REFERENCE ONLY, not built: C of behaviour for functions whose matching unit is elsewhere or still assembly */
/* Straight-line functions with calls and guards (batch gen_aj): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_int { int v; };
struct o0_short { short v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o0_ushort { unsigned short v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o10_float { char p[0x10]; float v; };
struct o10_int { char p[0x10]; int v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o10C8_int { char p[0x10C8]; int v; };
struct o118_uint { char p[0x118]; unsigned int v; };
struct o14_float { char p[0x14]; float v; };
struct o14_int { char p[0x14]; int v; };
struct o18_float { char p[0x18]; float v; };
struct o2_short { char p[0x2]; short v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o20_uint { char p[0x20]; unsigned int v; };
struct o24_float { char p[0x24]; float v; };
struct o24_int { char p[0x24]; int v; };
struct o24_uint { char p[0x24]; unsigned int v; };
struct o270_float { char p[0x270]; float v; };
struct o274_float { char p[0x274]; float v; };
struct o278_float { char p[0x278]; float v; };
struct o28_float { char p[0x28]; float v; };
struct o28_int { char p[0x28]; int v; };
struct o2D4_float { char p[0x2D4]; float v; };
struct o2DC_int { char p[0x2DC]; int v; };
struct o2E4_int { char p[0x2E4]; int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o30_int { char p[0x30]; int v; };
struct o30_uint { char p[0x30]; unsigned int v; };
struct o308_int { char p[0x308]; int v; };
struct o38_float { char p[0x38]; float v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o4_ushort { char p[0x4]; unsigned short v; };
struct o40_float { char p[0x40]; float v; };
struct o44_float { char p[0x44]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o4C_float { char p[0x4C]; float v; };
struct o50_float { char p[0x50]; float v; };
struct o54_float { char p[0x54]; float v; };
struct o710A_uchar { char p[0x710A]; unsigned char v; };
struct o710B_uchar { char p[0x710B]; unsigned char v; };
struct o710C_uchar { char p[0x710C]; unsigned char v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71C8_int { char p[0x71C8]; int v; };
struct o71CC_int { char p[0x71CC]; int v; };
struct o71F4_ushort { char p[0x71F4]; unsigned short v; };
struct o71F8_int { char p[0x71F8]; int v; };
struct o71FC_int { char p[0x71FC]; int v; };
struct o7207_uchar { char p[0x7207]; unsigned char v; };
struct o720A_uchar { char p[0x720A]; unsigned char v; };
struct o720E_uchar { char p[0x720E]; unsigned char v; };
struct o7216_uchar { char p[0x7216]; unsigned char v; };
struct o7225_uchar { char p[0x7225]; unsigned char v; };
struct o7232_uchar { char p[0x7232]; unsigned char v; };
struct o7236_uchar { char p[0x7236]; unsigned char v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct oC_float { char p[0xC]; float v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
struct oF2_ushort { char p[0xF2]; unsigned short v; };
struct oFCC_int { char p[0xFCC]; int v; };
struct oFCC_uint { char p[0xFCC]; unsigned int v; };
struct oFD8_int { char p[0xFD8]; int v; };
struct oFD8_uint { char p[0xFD8]; unsigned int v; };
struct oFDC_int { char p[0xFDC]; int v; };
struct oFDC_uint { char p[0xFDC]; unsigned int v; };
int ADXSTM_GetCurOfst(int, int);
int cache_purge_lines(int, int);
int ending_obj_init_basic(int);
int ending_obj_set_sprite(int, int);
int pause_pad_lost_init_elements(void);
int pause_pad_lost_update_elements(void);
int vmu_menu_spawn_message(int);
int vmu_menu_debug_print_stub(void);
int vmu_menu_update_objs(int, int, int, int);
int vmu_menu_poll_confirm_cancel(int);
int ui_draw_text_stub(void);
int fx_spawn_ayame_state22_glint(int);
int fx_spawn_ayame_state22_petals(int);
int fx_spawn_with_params(int, float, float, float, float);
int fx_spawn_hit_freeze_sprites(int, int);
int ai_clear_op_state(void);
int obj_create(int, int, int);
int item_init_hold_pose(int);
int fxslot_start_dim(int);
int res_load_file_raw_c(int);
int res_load_pl_models(int);
int sys_load_file(int, int);
int res_unpack_rle(int, int, int);
int math_vec3_sub(int, int, int);
float math_vec3_length(int);
int math_mat_transform_point(int, int);
int res_load_pl_motion_data(int, int);
int hit_load_player_table(int, int);
int pl_near_obj_set_mode12(int);
int pl_near_obj_set_mode10(int);
int pl_mode10_alt_update(int);
int pl_boss_state33_phase1(int);
int hit_apply_record_extras(int, int, int, int, int, int);
int pl_hitreact_start_vibration(int);
int pl_hitreact_run_reaction(void);
int pl_reset_pose(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_vib_start_preset(int, int);
int pl_get_held_item_class(int, int, int);
int hit_find_wall_entry_by_kind(int, int);
int pl_apply_velocity(int);
int pl_apply_acceleration(int);
int pl_end_action_choose_state(int);
int pl_change_state(int, int, int, int, int, int, int, int, int);
int snd_play_se(int);
int menu_find_cursor_task(void);
int obj_set_mode_owner(int, int);
int obj_can_interact(int, int, int, int, int, int, int, int, int, int, int, int);
int fx_spawn_debris_sprites(int, int);
int stage_obj_play_break_se(int);
float ui_get_text_y_offset(void);
int cam_set_view_matrix(int, float);
int nlObjPutUseViewMatrixTrnsl(int, float);
int nl_model_release_textures(int);
int nl_texture_set_slot_base(int);
int math_atan_angle16(float);
float math_rand_float(void);
float math_sin_reduce_quadrant(int, float);
int nlScale(float, float, float);
int nlTranslate(float, float, float);
int nlUnitMatrix(void);
float math_vec3_distance(int, int);
int syRtcDateToCount(void);
int syCblCheckBroadcast(void);
int snd_bank_load(int, int);
int snd_bank_unload(int);
int snd_send_command(int);
int snd_stream_stop(int);
int _divlu(void);
int _modls(void);
int _modlu(int);
int _quick_evn_mvn(int, int);
int _quick_odd_mvn(void);
int nl_objasm_draw_obj_opaque(void);
int nl_objasm_draw_obj(int, int, float);
int syCblCheckCable(void);
int sysinfo_bios_get_id(void);
int ovGetLibTbl(int);
int pd_peripheral_reset_state(int);
int vib_port_has_vibration(int);
int ADXT_Stop(void);
int ADXT_GetStat(int);
int adxf_CloseSjStm(int);
int kmSetFogDensity(int);
int kmtex_CheckTextureFormat(int, int, int, int);
int syChainAddHandler(int, int, int, int);
int syChainDeleteHandler(int);
int kdExitSystem(void);
int kdSetBlockWrite(int, ...);
int vmsfs_name_length(int);
int search_fat(int, int, int, int);
int check_fat_xross(int, int);
int set_fat(int, int, int);
int kbCfgIni(int, int, int);
int ADXSTM_GetStat(int);
int kmiTXalloc(int, int);
int kmiVQalloc(int);
int kmiInitializeDMA(void);
int kmi_dispatch_callback(int);
int kmiWriteRegister(int, int);
int mw_rna_snd_header_free(int);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);
int memcpy(int, int, int);
int memset(int, int, int);
int pdVmsLcdIsReady(int);
int thunk_math_mat_get_translate(int, int);
int vsprintf(int, int, int);
int sys_int_set_vblank_handler(int a4, int a5);
int pdVmsLcdWrite1(int a4, int a5);
int vmsfs_name_equal(int a4, int a5);
int mw_rna_snd_destroy(int a4);
int pl_is_wall_along_z(int a4);
int res_load_players_for_debug(void);
int snd_play_char_voice(int a4, int a5);
int cam_update_view_matrices(float f4);
int syRtcMakeAgeOfMoon(void);
int pdExitPeripheral(void);
int kmi_set_texture_render_format(int a4);
int mpdrv_dpf(int a4, int a5, int a6, int a7, int a8, int a9, int a10);
int ending_spawn_static_sprite_35(void);
int omake_spawn_page_text_sprite(int a4);
int omake_spawn_page_bar_sprite(int a4);
int omake_spawn_menu_sprite(int a4);
int vmu_menu_step_save_done_notice(int a4, int a5, int a6, int a7);
int conv_s16x6_to_f32(int a4, int a5);
int ui_fade_start(int a4, int a5, int a6, int a7);
int ai_find_contact_obj_kind7(int a4, int a5, int a6, int a7);
int ai_find_contact_obj_kind12(int a4);
int pl_mode10_update(int a4, int a5, int a6, int a7);
int pl_ayame_state22_phase0(int a4);
int pl_boss_state33_run(int a4, int a5, int a6, int a7);
int pl_hitreact_finish(int a4);
int pl_start_hit_freeze(int a4);
int bgm_stop_streams(void);
int snd_play_throw_start_se(int a4);
int menu_ui_spawn_38(void);
int stage_gimmick_20_target_distance(int a4, int a5, float f4);
int dbgmotion_update_pad_repeat(int a4, int a5);
int dbgedit_update_player_editor(int a4, int a5, int a6, int a7);
int snd_stream_get_play_pos(int a4);
int sys_get_video_standard(void);
int syCfgIIDCheckSum(int a4);
int syCfgGetIndividualID(int a4, int a5, int a6);
int adxf_ExecOne(int a4);
int search_fat_free_xross(int a4, int a5, int a6, int a7);
int kmiInitializeTA(void);
int hit_load_cylinder_world(int a4, int a5, int a6);
int draw_object_shadow(int a4, float f4, float f5);
int ai_calc_reverse_heading_angle(int a4);
int obj_power_stone_is_near_fighter(int a4);
int res_textures_release(int a4);
int pl_ryoma_mode04_enter(int a4);
int pl_boss_is_button_pair_pressed(int a4, int a5, int a6);
int pl_state28_sub3_phase1(int a4);
int pl_find_opponent_in_hit_list(int a4);
int pl_find_opponent_in_target_list(int a4);
int pl_check_dual_button_input(int a4);
int pl_try_char_special_move(int a4, int a5, int a6, int a7);
int snd_play_side_se(int a4, int a5);
void snd_play_floor_impact_se(int a4, int a5);
void snd_play_floor_land_se(int a4, int a5);
void snd_play_floor_step_se(int a4, int a5);
int stage_gimmick_38_random_pos(int a4);
int stage_obj_on_break(int a4);
int ui_entry_draw_message(int a4, int a5);
float math_sin_float(float f4);
int snd_stream_header_set_format(int a4, int a5);
int snd_stream_start(int a4);
int ovSearchLib(int a4);
int buCalcCRC(int a4, int a5, int a6, int a7);
int kmCreateTextureSurface(int a4, int a5, int a6, int a7);
int mpdrv_insertnop(int a4);
int pad_state_clear(void);
int vmu_menu_step_no_card_save(int a4, int a5, int a6, int a7);
int cmd_input_load_script(int a4, int a5, int a6);
int ui_hud_close_stone_gap(int a4, float f4, float f5);
int fx_part_anim_set_frame(int a4, int a5, int a6);
int fx_ground_burst_set_frame(int a4, int a5, int a6);
int res_load_file_unpack(int a4);
int pl_mode06_update_obj_mode10(int a4);
int pl_mode06_update_obj_mode12(int a4);
int pl_hitreact_escape_input(int a4);
int pl_set_hand_face_by_char_at_frame(int a4, int a5, int a6);
int vib_is_any_active(void);
int pl_get_hit_count_of_opponent(int a4);
int pl_can_pick_obj_in_air(int a4, int a5, int a6);
int res_load_ending_sound_banks(int a4);
int fx_garuda_throw_follow_part4(int a4);
int nlSetLightDirection(int a4);
int dbg_text_update_texture_word(void);
int gfx_set_fog_density_float(float f4);
int kd_refresh_device_cache(void);
int vmu_menu_step_notice_wait_ok_flag(int a4, int a5, int a6, int a7);
int ai_op87(int a4);
int item_bomb_held_init(int a4);
int pl_held_item_set_mode15(int a4);
int snd_play_test_player_voice(int a4, int a5);
void snd_play_test_common_se(int a4);
int obj_find_hitting_player(int a4);
int math_clamp_angle16(int a4, int a5, int a6, int a7);
int nlobjput_sub(int a4);
int nlPopMatrix(int a4);
int nlobjput_sub_trnsl(int a4, float f4);
int snd_stream_free(int a4);
int kmi_convert_address_32to64(int a4);
int mw_rna_snd_header_alloc(int a4);
int pause_pad_lost_update(void);
int ai_op42_wait_until_idle(int a4);

int sys_int_set_vblank_handler(int a4, int a5)
{
    if (((((struct o0_int *)0xC7FD06C)->v)) != 0) {
        (((struct o0_uint *)0xC7FD06C)->v) = 0x0;
        syChainDeleteHandler(((((struct o30_int *)0xC7FD06C)->v)));
        (((struct o30_uint *)0xC7FD06C)->v) = 0xFFFFFFFF;
    }
    if (a5 != 0) {
        (((struct o0_uint *)0xC7FD06C)->v) = a5;
        (((struct o30_uint *)0xC7FD06C)->v) = (syChainAddHandler(0x900, a5, 0x58, 0x0));
    }
    return 0x1;
}

int pdVmsLcdWrite1(int a4, int a5)
{
    register int t0;

    t0 = pdVmsLcdIsReady(a4);
    if (t0 == 0) {
        return 0xFFFFFFFE;
    }
    t0 = kdSetBlockWrite(0x0, a5, 0x30);
    if ((int)t0 < 0) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int vmsfs_name_equal(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = vmsfs_name_length(a4);
    t1 = vmsfs_name_length(a5);
    if (t0 == t1) {
        if ((int)t0 > 0) {
            t1 = a5;
            t2 = a4;
            t3 = 0x0;
            for (;;) {
                if ((*(signed char *)((t2 + 0x0))) != (*(signed char *)((t1 + 0x0)))) {
                    break;
                }
                t3 = (t3 + 0x1);
                t1 = (t1 + 0x1);
                t2 = (t2 + 0x1);
                if ((int)t3 >= (int)t0) {
                    return 0x1;
                }
            }
            return 0x0;
        }
        return 0x1;
    }
    return 0x0;
}

int mw_rna_snd_destroy(int a4)
{
    register int t13;

    t13 = 0x7000102;
    if (a4 == 0) {
    } else {
        if ((*(int *)((a4 + 0xC))) != 0) {
            snd_stream_stop((*(short *)((a4 + 0x2))));
        }
        snd_stream_free((*(short *)((a4 + 0x2))));
        mw_rna_snd_header_free((*(int *)((a4 + 0x10))));
        *(unsigned int *)((a4 + 0x4)) = 0x0;
        *(unsigned int *)((a4 + 0x8)) = 0x0;
        memset(a4, 0x0, 0x14);
        *(unsigned char *)((a4 + 0x0)) = 0x0;
        t13 = 0x0;
    }
    return t13;
}

int pdExitPeripheral(void)
{
    register int t7;
    register int t8;
    register int t9;

    if ((*(int *)0xC7FE704) != 0) {
        kdExitSystem();
    }
    memset(0xC7FE70C, 0x0, 0x4E0);
    t7 = 0xC7FEBEC;
    t8 = 0xC7FE70C;
    for (;;) {
        t9 = pd_peripheral_reset_state(t8);
        t8 = (t8 + 0x34);
        *(unsigned int *)((t7 + 0x0)) = 0x0;
        t7 = (t7 + 0x4);
        if ((unsigned int)t8 >= (unsigned int)0xC7FEBEC) {
            break;
        }
    }
    return t9;
}

int kmi_set_texture_render_format(int a4)
{
    register int t5;
    register int t12;

    if (((*(int *)((a4 + 0x18))) & 4) == 0) {
        if ((*(int *)((a4 + 0x4))) != 1) {
            return 0x4;
        }
        t5 = *(int *)((a4 + 0x8));
        t12 = 0x3;
        if ((t5 & 0x38000000) != 0) {
            t12 = 0x1;
            if ((t5 & 0x38000000) != 0x8000000) {
                t12 = 0x2;
                if ((t5 & 0x38000000) != 0x10000000) {
                    t12 = a4;
                }
            }
        }
        *(unsigned int *)0xC803CE8 = (((*(int *)0xC817284) & 0xFFFFFFF8) | t12);
        return 0x0;
    }
    return 0x4;
}

int mpdrv_dpf(int a4, int a5, int a6, int a7, int a8, int a9, int a10)
{
    int stk[14];
    register int t10;
    register int t2;
    register int t5;

    stk[3] = a8;
    stk[4] = a9;
    stk[5] = a10;
    t10 = 0x10C8;
    if (((((struct o10C8_int *)((*(int *)0xC843924)))->v)) != 0) {
        t2 = ((((int)stk + 4) + 0x8) + 0x4);
        if ((0x3 & ((((int)stk + 4) + 0x8) + 0x4)) != 0) {
            t2 = ((((int)stk + 4) + 0x8) + 0x8);
        }
        t5 = *(int *)0xC3476EC;
        t10 = (vsprintf(0xC842728, a8, t2));
        if (t5 != 0) {
            t10 = (((int (*)(int, int, int, int, int, int, int, int, int, int, int))(t5))(0xC842728, a5, a6, a7, *(int *)((int)stk + 4), *(int *)((int)stk + 4 + 4), *(int *)((int)stk + 4 + 8), *(int *)((int)stk + 4 + 12), *(int *)((int)stk + 4 + 16), *(int *)((int)stk + 4 + 20), *(int *)((int)stk + 4 + 24)));
        }
    }
    return t10;
}

int snd_stream_get_play_pos(int a4)
{
    int stk[2];
    register int t0;
    register int t4;

    *(unsigned short *)(((((int)stk + 0) + 0x6) + 0x0)) = a4;
    t0 = *(signed char *)(((int)stk + 6));
    if ((*(short *)((0xC7FD110 + (unsigned char)((((t0 << 1) + t0) << 2) << 1)))) != 1) {
        return 0x0;
    }
    t4 = *(short *)(((int)stk + 6));
    *(unsigned int *)(((int)stk + 0)) = (*(int *)(((*(int *)(((unsigned char)((((t4 << 1) + t4) << 2) << 1) + 0xC7FD120))) + 0x0)));
    return (*(int *)(((int)stk + 0)));
}

int sys_get_video_standard(void)
{
    register int t0;
    int t1;

    t0 = syCblCheckCable();
    t1 = syCblCheckBroadcast();
    if (t0 == 0) {
        return 0x1;
    }
    if ((t1 != 1) && (t1 != 3)) {
        return 0x0;
    }
    return 0x2;
}

int syCfgIIDCheckSum(int a4)
{
    int stk[2];
    register int t2;
    register int t3;
    register int t4;
    int t10;

    *(unsigned char *)(((int)stk + 0)) = (*(signed char *)((a4 + 0x0)));
    *(unsigned char *)(((int)stk + 4)) = (*(signed char *)((a4 + 0x1)));
    t2 = 0x0;
    t3 = 0x0;
    for (;;) {
        t4 = *(signed char *)((((t2 + 0x2) + a4) + 0x0));
        t2 = (t2 + 0x1);
        t3 = (t3 + (unsigned char)t4);
        if ((int)t2 >= (int)0x6) {
            break;
        }
    }
    if (((unsigned char)(unsigned char)t3 == (unsigned char)(*(signed char *)(((int)stk + 4)))) && (t10 = *(signed char *)(((int)stk + 0)), (unsigned char)(~(unsigned char)(unsigned char)t3) == (unsigned char)t10)) {
        return 0x1;
    }
    return 0x0;
}

int syCfgGetIndividualID(int a4, int a5, int a6)
{
    register int t0;
    register int t1;

    if (a4 == 0) {
        return 0x0;
    }
    kbCfgIni(0x0, a5, a6);
    t0 = sysinfo_bios_get_id();
    memcpy(a4, (t0 + 0x2), 0x6);
    t1 = syCfgIIDCheckSum(t0);
    t0 = 0x2;
    if (t1 != 0) {
        t0 = 0x1;
    }
    return t0;
}

int adxf_ExecOne(int a4)
{
    int stk[2];
    register int t0;
    register int t13;
    int t6;

    t0 = *(signed char *)((a4 + 0x1));
    t13 = t0;
    if (t0 == 2) {
        *(unsigned char *)((a4 + 0x1)) = (ADXSTM_GetStat((*(int *)((a4 + 0x4)))));
        ADXSTM_GetCurOfst((*(int *)((a4 + 0x4))), ((int)stk + 0));
        *(unsigned int *)((a4 + 0x24)) = (*(int *)(((int)stk + 0)));
        t6 = *(signed char *)((a4 + 0x1));
        t13 = t6;
        if ((t6 != 3) && (t6 != 4)) {
        } else {
            *(unsigned int *)((a4 + 0x18)) = ((*(int *)((a4 + 0x18))) + (*(int *)((a4 + 0x24))));
            t13 = (adxf_CloseSjStm(a4));
        }
    }
    return t13;
}

int search_fat_free_xross(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;

    for (;;) {
        t0 = search_fat(a4, 0xFFFC, a6, a7);
        if ((int)t0 < 0) {
            break;
        }
        t1 = check_fat_xross(a4, t0);
        if ((int)t1 < 0) {
            set_fat(a4, t0, 0xFFFA);
            continue;
        }
        return t0;
    }
    return 0xFFFFFFFF;
}

int kmiInitializeTA(void)
{
    kmiWriteRegister(0x8, 0x1);
    kmiWriteRegister(0x8, 0x0);
    kmiInitializeDMA();
    (((struct o0_uint *)0xC817400)->v) = 0x800000;
    (((struct o8_uint *)0xC817400)->v) = 0x600000;
    (((struct oC_uint *)0xC817400)->v) = ((((struct o8_int *)0xC817400)->v));
    (((struct o24_uint *)0xC817400)->v) = ((unsigned int)((((struct o0_int *)0xC817400)->v)) >> 1);
    (((struct o0_uint *)0xC817444)->v) = 0x0;
    (((struct o20_uint *)0xC817444)->v) = 0x1;
    return 0xC817424;
}

int snd_stream_header_set_format(int a4, int a5)
{
    int stk[3];
    register int t1;
    register int t11;

    *(unsigned int *)(((int)stk + 8)) = a4;
    *(unsigned short *)(((((int)stk + 0) + 0x6) + 0x0)) = a5;
    *(unsigned int *)(((int)stk + 0)) = (*(int *)(((int)stk + 8)));
    t1 = *(short *)(((int)stk + 6));
    if (t1 != 4) {
        if (t1 != 8) {
            t11 = t1;
            if (t1 != 16) {
            } else {
                *(unsigned char *)(((*(int *)(((int)stk + 0))) + 0x8)) = 0x0;
                t11 = 0x0;
            }
        } else {
            *(unsigned char *)(((*(int *)(((int)stk + 0))) + 0x8)) = 0x1;
            t11 = 0x1;
        }
    } else {
        *(unsigned char *)(((*(int *)(((int)stk + 0))) + 0x8)) = 0x3;
        t11 = 0x3;
    }
    return t11;
}

int snd_stream_start(int a4)
{
    int stk[3];
    register int t0;
    register int t3;
    register int t4;

    *(unsigned short *)(((((int)stk + 0) + 0x6) + 0x0)) = a4;
    t0 = *(signed char *)(((int)stk + 6));
    t3 = *(short *)((0xC7FD110 + (unsigned char)((((t0 << 1) + t0) << 2) << 1)));
    if (t3 != 1) {
        return t3;
    }
    t4 = *(short *)(((int)stk + 6));
    *(unsigned int *)(((int)stk + 0)) = ((((t4 << 8) << 2) << 2) + 0x1A1);
    return (snd_send_command(((((t4 << 8) << 2) << 2) + 0x1A1)));
}

int ovSearchLib(int a4)
{
    int stk[2];
    register int t0;
    register int t2;

    *(unsigned int *)(((int)stk + 0)) = a4;
    t0 = ovGetLibTbl((((int)stk + 0) + 0x4));
    if ((int)(*(int *)((t0 + 0x0))) > 0) {
        t2 = 0x0;
        for (;;) {
            if ((*(int *)(((int)stk + 0))) == (*(int *)(((((t2 << 2) << 1) + (t0 + 0x8)) + 0x0)))) {
                break;
            }
            t2 = (t2 + 0x1);
            if ((int)t2 >= (int)(*(int *)((t0 + 0x0)))) {
                return 0xFFFFFFFD;
            }
        }
        return t2;
    }
    return 0xFFFFFFFD;
}

int buCalcCRC(int a4, int a5, int a6, int a7)
{
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    register int t6;
    register int t1;

    t2 = 0x0;
    t3 = 0x0;
    t4 = a7;
    t5 = a4;
    t6 = 0x0;
    for (;;) {
        if ((unsigned int)t6 >= (unsigned int)a5) {
            break;
        }
        t1 = *(signed char *)((t5 + 0x0));
        t5 = (t5 + 0x1);
        t4 = 0x8;
        t1 = (t1 << 8);
        t2 = (t2 ^ t1);
        for (;;) {
            t3 = t2;
            t3 = (t3 << 1);
            if (((t2) & 0x8000) != 0) {
                t2 = t3;
                t2 = (t2 ^ 0x1021);
            } else {
                t2 = t3;
            }
            t4 = (t4 - 0x1);
            if (t4 == 0) {
                break;
            }
        }
        t6 = (t6 + 0x1);
    }
    return t2;
}

int kmCreateTextureSurface(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;

    t0 = kmtex_CheckTextureFormat(a4, a5, a6, a7);
    t1 = t0;
    if (t0 != 0) {
    } else {
        if ((unsigned short)(*(int *)((a4 + 0x0))) == 3) {
            t0 = (kmiVQalloc(a4));
        } else {
            t0 = (kmiTXalloc((*(int *)((a4 + 0x14))), a4));
        }
        if (t0 == 3) {
            kmi_dispatch_callback(0x3);
        }
        t1 = t0;
    }
    return t1;
}

int mpdrv_insertnop(int a4)
{
    register int t0;
    register int t1;

    t0 = *(int *)0xC843924;
    (((struct oFCC_uint *)(t0))->v) = (((((struct oFCC_int *)(t0))->v)) + (((((struct oFD8_int *)(t0))->v)) << 2));
    t0 = (((struct oFCC_int *)((*(int *)0xC843924)))->v);
    if ((int)a4 > 0) {
        t1 = t0;
        t0 = 0x0;
        for (;;) {
            t0 = (t0 + 0x1);
            *(unsigned int *)((t1 + 0x0)) = 0x700;
            t1 = (t1 + 0x4);
            if ((int)t0 >= (int)a4) {
                break;
            }
        }
    }
    (((struct oFD8_uint *)((*(int *)0xC843924)))->v) = a4;
    t0 = *(int *)0xC843924;
    (((struct oFDC_uint *)(t0))->v) = (((((struct oFDC_int *)(t0))->v)) + (a4 << 2));
    return 0x0;
}

int gfx_set_fog_density_float(float f4)
{
    int stk[1];
    register int t0;
    register int t1;
    register int t2;

    *(float *)(((int)stk + 0)) = f4;
    t0 = *(int *)((((int)stk + 0) + 0x0));
    t1 = (((int)t0 >> 23) - 127);
    t2 = (unsigned char)((short)((unsigned int)t0 >> 16) | 0x80);
    if ((int)(((int)t0 >> 23) - 127) < 0) {
        t1 = 0x0;
        t2 = ((int)(unsigned char)((short)((unsigned int)t0 >> 16) | 0x80) << (int)(-(-(((int)t0 >> 23) - 127))));
    }
    kmSetFogDensity(((t2 << 8) | (unsigned char)t1));
    return ((t2 << 8) | (unsigned char)t1);
}

int kd_refresh_device_cache(void)
{
    register int t1;
    register int t2;
    register int t3;
    register int t12;

    t1 = ((*(int *)0xC843924) + 0x28);
    t2 = 0xC805248;
    t3 = 0x0;
    for (;;) {
        t3 = (t3 + 0x1);
        *(unsigned char *)((t2 + 0x0)) = (*(signed char *)((t1 + 0x0)));
        *(unsigned char *)((t2 + 0x1)) = (*(signed char *)((t1 + 0x1)));
        *(unsigned char *)((t2 + 0x2)) = (*(signed char *)((t1 + 0x2)));
        *(unsigned char *)((t2 + 0x3)) = (*(signed char *)((t1 + 0x3)));
        *(unsigned int *)((t2 + 0x8)) = (*(int *)((t1 + 0x10)));
        *(unsigned char *)((t2 + 0x4)) = (*(signed char *)((t1 + 0x8)));
        *(unsigned char *)((t2 + 0x5)) = (*(signed char *)((t1 + 0x9)));
        *(unsigned char *)((t2 + 0x6)) = (*(signed char *)((t1 + 0xA)));
        t12 = *(signed char *)((t1 + 0xB));
        *(unsigned char *)((t2 + 0x7)) = t12;
        *(unsigned int *)((t2 + 0xC)) = (*(int *)((t1 + 0x14)));
        t2 = (t2 + 0x18);
        t1 = (t1 + 0x2C);
        if ((int)t3 >= (int)0x18) {
            break;
        }
    }
    return t12;
}

/* nlPopMatrix(n): drops n matrices (at least 1) from the active stack and loads XMTRX from the new top; returns
   whether the stack held n */
int nlPopMatrix(int a4)
{
    int n = a4 <= 0 ? 1 : a4;
    int count = *(short *)0xC7FCCB4;
    int limit = *(short *)0xC7FCCB6;
    int top = count < n ? 0 : count - n;
    int base = *(int *)0xC7FCCB8;
    float *m = (float *)(base + ((unsigned int)(top << 8) >> 2));
    float x[16];
    int i;

    *(unsigned short *)0xC7FCCB4 = top;
    if (top < limit) {
        *(int *)0xC7FCCBC = (int)m;
    }
    for (i = 0; i < 16; i++) {
        x[i] = m[i];
    }
    _builtin_ld_ext((float (*)[4])x);
    return count >= n ? 1 : 0;
}

int snd_stream_free(int a4)
{
    int stk[1];
    register int t0;
    register int t3;
    register int t4;

    *(unsigned short *)(((((int)stk + 0) + 0x2) + 0x0)) = a4;
    t0 = *(signed char *)(((int)stk + 2));
    t3 = *(short *)((0xC7FD110 + (unsigned char)((((t0 << 1) + t0) << 2) << 1)));
    if (t3 != 1) {
        return t3;
    }
    t4 = *(short *)(((int)stk + 2));
    *(unsigned short *)(((unsigned char)((((t4 << 1) + t4) << 2) << 1) + 0xC7FD110)) = 0x0;
    return 0xC7FD110;
}

int kmi_convert_address_32to64(int a4)
{
    int t0;
    register int t1;
    int t4;
    register int t5;
    register int t12;

    if ((unsigned int)a4 < (unsigned int)0x800000) {
        t0 = a4;
        t1 = 0x0;
        if ((unsigned int)a4 >= (unsigned int)0x400000) {
            t0 = (a4 - 0x400000);
            t1 = 0x4;
        }
        t12 = ((((0xFFFFFFFC & t0) << 1) + (0x3 & t0)) + t1);
    } else {
        t4 = a4;
        t5 = 0x0;
        if ((unsigned int)a4 >= (unsigned int)0xC00000) {
            t4 = (a4 - 0x400000);
            t5 = 0x4;
        }
        t12 = (((((0xFFFFFFFC & t4) << 1) + (0x3 & t4)) + t5) + 0xFF800000);
    }
    return t12;
}

int mw_rna_snd_header_alloc(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    if ((int)(short)a4 < 0) {
        return 0x0;
    }
    t0 = 0x0;
    t1 = 0xC843FA0;
    t2 = 0xC8447A0;
    t3 = 0xC8447A0;
    for (;;) {
        if ((*(int *)((t2 + 0x0))) == 0) {
            break;
        }
        t0 = (t0 + 0x1);
        t1 = (t1 + 0x100);
        t3 = (t3 + 0x8);
        t2 = (t2 + 0x8);
        if ((int)t0 >= (int)0x8) {
            return 0x0;
        }
    }
    *(unsigned int *)((t3 + 0x4)) = t1;
    *(unsigned int *)((t3 + 0x0)) = 0x1;
    return t3;
}

