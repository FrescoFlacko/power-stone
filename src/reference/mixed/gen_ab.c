/* Straight-line functions with calls and guards (batch gen_ab): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_int { int v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o10_float { char p[0x10]; float v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o105_uchar { char p[0x105]; unsigned char v; };
struct o106_uchar { char p[0x106]; unsigned char v; };
struct o107_uchar { char p[0x107]; unsigned char v; };
struct o118_uint { char p[0x118]; unsigned int v; };
struct o14_float { char p[0x14]; float v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_float { char p[0x18]; float v; };
struct o18_uint { char p[0x18]; unsigned int v; };
struct o1B_uchar { char p[0x1B]; unsigned char v; };
struct o1B2_short { char p[0x1B2]; short v; };
struct o1B4_short { char p[0x1B4]; short v; };
struct o1B4_ushort { char p[0x1B4]; unsigned short v; };
struct o1B6_short { char p[0x1B6]; short v; };
struct o1B6_ushort { char p[0x1B6]; unsigned short v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1C_uint { char p[0x1C]; unsigned int v; };
struct o1FC_float { char p[0x1FC]; float v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o20_uint { char p[0x20]; unsigned int v; };
struct o24_float { char p[0x24]; float v; };
struct o24_uint { char p[0x24]; unsigned int v; };
struct o28_float { char p[0x28]; float v; };
struct o28_uint { char p[0x28]; unsigned int v; };
struct o2C_float { char p[0x2C]; float v; };
struct o2D9_uchar { char p[0x2D9]; unsigned char v; };
struct o2DC_int { char p[0x2DC]; int v; };
struct o2DC_uint { char p[0x2DC]; unsigned int v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o2E4_int { char p[0x2E4]; int v; };
struct o2E4_uint { char p[0x2E4]; unsigned int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o30_float { char p[0x30]; float v; };
struct o308_uchar { char p[0x308]; unsigned char v; };
struct o34_float { char p[0x34]; float v; };
struct o38_float { char p[0x38]; float v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_uchar { char p[0x4]; unsigned char v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o40_float { char p[0x40]; float v; };
struct o40_int { char p[0x40]; int v; };
struct o40_uint { char p[0x40]; unsigned int v; };
struct o44_float { char p[0x44]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o4C_float { char p[0x4C]; float v; };
struct o60_float { char p[0x60]; float v; };
struct o68_float { char p[0x68]; float v; };
struct o68_uchar { char p[0x68]; unsigned char v; };
struct o69_uchar { char p[0x69]; unsigned char v; };
struct o6A_uchar { char p[0x6A]; unsigned char v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71BC_uchar { char p[0x71BC]; unsigned char v; };
struct o71CC_int { char p[0x71CC]; int v; };
struct o71CC_uint { char p[0x71CC]; unsigned int v; };
struct o71F4_short { char p[0x71F4]; short v; };
struct o71F4_ushort { char p[0x71F4]; unsigned short v; };
struct o71F8_int { char p[0x71F8]; int v; };
struct o7204_uchar { char p[0x7204]; unsigned char v; };
struct o7222_uchar { char p[0x7222]; unsigned char v; };
struct o7236_uchar { char p[0x7236]; unsigned char v; };
struct o723E_uchar { char p[0x723E]; unsigned char v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct oC_float { char p[0xC]; float v; };
struct oC_int { char p[0xC]; int v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oF2_short { char p[0xF2]; short v; };
struct oF2_ushort { char p[0xF2]; unsigned short v; };
int ADXF_ExecServer(void);
int ADXRNA_ExecServer(void);
int ADXSJD_ExecServer(void);
int ADXSTM_ExecServer(void);
int save_reset_all_data(void);
int vmu_check_select_port(void);
int vmu_check_show_message(int);
int vmu_check_debug_print_stub(void);
int vmu_check_run_objects(void);
int vmu_check_start_pressed(void);
int ui_draw_element_sprite(int);
int pause_menu_tick_row_label(int);
int pause_menu_tick_player_label(int);
int pause_menu_tick_cursor(int);
int pause_menu_tick_idle_hint(int, int, int, int, float, float, float, float, float, float, float);
int hit_build_part_shape(int, int);
extern int hit_lists_push_apart();
int hit_dispatch_shape_pair(int, int, int, int);
int game_is_battle_active(void);
int obj_create(int, int, int);
int item_draw_marker(int, int, int, float, float, float, float);
int math_vec3_sub(int, int, int);
int obj_part_change_model(int, int, int);
int obj_part_set_model(int, int, int);
int pl_held_item_release(int);
int pl_set_jump_to_opponent(int, float, float);
int pl_mode12_phase0(int);
int pl_mode12_phase1(int);
int pl_wait_anim_end_c(int);
int pl_boss_get_grab_side(void);
int ai_dist_class(int);
int ai_pick_reaction(int, int);
int pl_boss_is_button_pair_pressed(int, int, int);
int pl_start_motion(int, int, int);
int pl_start_motion_owner(int, int, int);
int pl_step_motion(int);
int pl_get_held_item_class(int, int, int);
int pl_can_release_held_item(int);
int obj_place_linked_ahead(int, int, float);
int pl_apply_velocity(int);
int pl_angle_to_opponent(int);
int pl_landed(int);
int pl_snap_to_climb_obj_kind1(int, float);
int pl_change_state(int, int, int);
int snd_stop_all_ports(void);
int snd_play_side_se(int, int);
int obj_set_mode_owner(int, int);
int obj_can_interact(int, int, int);
int stage_type01_calc_throw_vec(int);
int stage_gimmick_20_is_turn_negative(int, int);
int dbg_print_at(int, float, float);
int nlObjPutUseViewMatrix(int);
int nlSetLightColor(float, float, float);
float math_signed_sqrt(float);
int math_atan_angle16(float);
float math_rand_float(void);
int dbg_set_cell_size(int, int);
int dbg_set_cursor_cell(int, int);
int dbg_set_text_color(int);
int dbg_printf(int, ...);
int nlPopMatrix(int);
int nlPushMatrix(int);
int nlScale(float, float, float);
int nlTranslateV(int);
int nlUnitMatrix(void);
int nl_sprite_draw(int);
int sys_set_interrupt_handler(int, int);
int sys_set_interrupt_priority(int, int, int, int);
int sys_set_wait_vsync_callback_locked(int);
int snd_bank_check_slot(int, int);
int snd_bank_place(int, int, int, int);
int snd_send_command(int);
int _divls(void);
int _modls(int);
int _modlu(void);
int _slow_mvn(int);
int buMakeBackupFileImage(int, int);
int vib_port_has_vibration(int);
int pdVibMxStop(int);
int ADXT_GetStat(int);
int ADXT_SetOutVol(int, int);
int ADXT_GetOutVol(int);
int kmFreeTexture(int);
int kmtex_load_mipmap_chain(int, int, int);
int kmtex_load_small_vq(int, int, int, int);
int kmiMemCopy8(int, int, int);
int syChainDeleteHandler(int);
int kdSetBlockWrite(int, ...);
int kdDevGetFD(int, int);
int vmsfs_fat_find_in(int, int, int, int);
int get_fat(int, int, int, int);
int direntry(int, int);
int BCDtoDEC(int);
int ADXT_ExecHndl(int);
int kmi_init_vram_layout(void);
int kmi_init_pvr_hw(void);
int kmiInitializeFog(void);
int kmiInitInterrupt(void);
int kmiModuleInitialize(void);
int kmiWriteRegister(int, int);
int kmiCopyToFrameBuffer(int, int, int);
int kmiInitializeTA(void);
int kmi_set_system_config(int, ...);
int mpdrv_exit(void);
int ADXB_DecodeHeaderWav(int, int, int);
int ADXB_DecodeHeaderSpsd(int, int, int);
int ADXB_DecodeHeaderAdx(int, int, int);
extern int _builtin_get_imask(void);
extern void _builtin_prefetch(void *);
extern void _builtin_set_imask(int);
int memcpy(int, int, int);
int memset(int, int, int);
int pdVmsLcdBlt(int, int, int);
int pdVmsLcdIsReady(int);
int strcpy(int, int);
int umemcmp(int, int, int);
int ADXB_DecodeHeader(int a4, int a5, int a6);
int vmu_make_save_image(void);
int dbg_text_history_draw(void);
int fx_anim_flipbook_rouge_flame_burst(int a4);
int ai_select_variant_script(int a4, int a5);
int stage_gimmick_20_set_target_angle(int a4, int a5);
int sys_reset_interrupt_handlers(void);
int kmiInitializeHardware(void);
int omake_spawn_fade_sprite(int a4);
int omake_spawn_page_dimmer(int a4);
int hit_debug_draw_cylinder(int a4, float f4, float f5, float f6, float f7, float f8);
int pl_mode15_cls05_07_f1_land(int a4);
int pl_state28_sub1_phase0(int a4);
int bgm_duck(void);
int pl_can_use_item(int a4, int a5);
int cam_mode_15(int a4, int a5, int a6, int a7);
int kmSetFogTable(int a4);
int ADXT_ExecServer(void);
int opt_reset_key_config(int a4);
int continue_menu_tick_label(int a4, int a5, float f4);
int pl_wangtang_attack_kind24_phase0(int a4);
int ai_select_script_row_by_health(int a4);
int pl_vib_stop(int a4);
int pl_check_power_form_attack_input(int a4, int a5, int a6);
int stage_update_object_culling(void);
int stage_type01_held_init(int a4);
int cam_request_mode(int a4, int a5, int a6);
int snd_stream_cmd_volume(int a4, int a5, int a6);
int snd_stream_cmd_pan(int a4, int a5, int a6);
int pdVmsLcdWrite(int a4, int a5, int a6);
int kmiSetOpaqueDummy(void);
void kdExitSystem(void);
int vmsfs_fat_find_system(int a4, int a5);
int vmsfs_fseek(int a4, int a5, int a6, int a7);
int kmiCreateDummyTranslucentObject(int a4, int a5);
int ADX_DecodeInfoExADPCM2(int a4, int a5, int a6);
int cmd_input_reset_all(void);
int ui_reset_hud_wins(void);
int ai_calc_dist_to_goal_obj(int a4);
int pl_mode12_update(int a4, int a5, int a6, int a7);
int pl_ryoma_mode07_phase0(int a4);
int pl_boss_calc_opponent_side(int a4);
int hit_find_interactable_contact(int a4, int a5);
int pl_is_below_wall_kind10(int a4);
int stage_type01_respawn_wait(int a4);
int fx29_advance_kid_frame(int a4);
int testmode_draw_string_list(int a4, int a5, int a6, int a7);
int testmode_draw_color_bars(void);
int name_entry_replace_listed_initials(int a4);
int nl_texture_slot_alloc(int a4, int a5, int a6);
int nl_texture_surfaces_free_all(int a4, int a5, int a6, int a7);
int kdDevGetStorageInfo(int a4, int a5);
int check_fat_xross(int a4, int a5, int a6, int a7);
int ending_spawn_obj_t07(void);
int vmu_check_mode_03(int a4);
int pause_menu_update_elements(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8, float f9, float f10);
int stage_point_in_box(int a4, int a5, int a6, int a7);
int hit_objects_push_step(int a4, int a5, int a6);
int ai_calc_angle_to_goal_point(int a4);
int item_kind1_tick_use(int a4, int a5, int a6, float f4, float f5, float f6, float f7);
int pl_boss_check_pair_attacks(int a4);
int testmode_adjust_option_value(int a4, int a5, int a6);
int rank_find_time_rank(int a4);
int gfx_init_system_config(int a4);
int snd_bank_load_begin(int a4, int a5, int a6);
float kmiExCallBackFunc(int a4, int a5, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11);
int kmLoadTexture(int a4, int a5, int a6, int a7);
int get_vmstime(int a4, int a5);
int eyecatch_init_tiles(void);
int ai_update_slot(int a4, int a5, int a6, int a7);
int pl_stick_dir_angle(int a4);

int ADXB_DecodeHeader(int a4, int a5, int a6)
{
    register int t0;

    t0 = *(short *)((a5 + 0x0));
    if ((unsigned short)((unsigned char)((int)(unsigned short)t0 >> 8) | (((unsigned short)t0 << 8) & 0xFF00)) == 0x8000) {
        return ADXB_DecodeHeaderAdx(a4, a5, a6);
    }
    t0 = umemcmp(a5, 0xC15B728, 0x4);
    if (t0 == 0) {
        return ADXB_DecodeHeaderSpsd(a4, a5, a6);
    }
    return ADXB_DecodeHeaderWav(a4, a5, a6);
}

int sys_reset_interrupt_handlers(void)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = _builtin_get_cr();
    _builtin_set_cr((_builtin_get_cr() & 0xFFFFFFFF) | 0x10000000);
    t1 = 0x0;
    t2 = 0x0;
    for (;;) {
        t2 = (t2 + 0x1);
        *(unsigned int *)((0xC7FD068 + t1)) = 0x0;
        *(unsigned int *)((0xC7FD098 + t1)) = 0xFFFFFFFF;
        t1 = (t1 + 0x4);
        if ((int)t2 >= (int)0xC) {
            break;
        }
    }
    t1 = 0x0;
    t2 = 0xC155B1E;
    for (;;) {
        sys_set_interrupt_priority((*(short *)((t2 + 0x0))), (*(short *)((t2 + 0x2))), 0xFFFFFFFF, 0xC7FD068);
        t1 = (t1 + 0x1);
        t2 = (t2 + 0x4);
        if ((int)t1 >= (int)0xC) {
            break;
        }
    }
    t1 = 0x0;
    for (;;) {
        sys_set_interrupt_handler(t1, 0x0);
        t1 = (t1 + 0x1);
        if ((int)t1 >= (int)0xC) {
            break;
        }
    }
    t1 = sys_set_wait_vsync_callback_locked(0x0);
    _builtin_set_cr((t0 & 0xFFFFFFFF));
    return t1;
}

int kmiInitializeHardware(void)
{
    register int t7;

    kmiModuleInitialize();
    kmi_init_pvr_hw();
    kmiInitializeTA();
    kmi_init_vram_layout();
    kmiInitInterrupt();
    kmiInitializeFog();
    (((struct o0_uint *)0xC817410)->v) = 0x100000;
    (((struct o4_uint *)0xC817410)->v) = 0x0;
    (((struct o8_uint *)0xC817410)->v) = 0x0;
    (((struct oC_uint *)0xC817410)->v) = 0x0;
    t7 = (*(int *)0xC817028);
    *(volatile int *)0xC817038;
    *(volatile int *)0xC817034;
    *(volatile int *)0xC817030;
    *(volatile int *)0xC81702C;
    return (kmi_set_system_config(t7));
}

int kmSetFogTable(int a4)
{
    register float u0;
    register int t2;
    register int t3;
    register int t5;

    u0 = *(float *)0xC0FBD90;
    t2 = ((int)(((((struct o1FC_float *)(a4))->v)) * u0) & 0xFF);
    t3 = 0x80;
    for (;;) {
        t3 = (t3 - 1);
        t5 = t2;
        t2 = (int)((*(float *)((a4 + (t3 << 2)))) * u0);
        t2 = (t2 & 0xFF);
        kmiWriteRegister(((t3 << 2) + 0x200), (unsigned short)((t2 << 8) | t5));
        if (t3 == 0) {
            break;
        }
    }
    return 0x0;
}

int ADXT_ExecServer(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    ADXSJD_ExecServer();
    (((struct o4_uint *)0xC346FD0)->v) = 0x0;
    ADXRNA_ExecServer();
    (((struct o8_uint *)0xC346FD0)->v) = 0x0;
    ADXF_ExecServer();
    (((struct oC_uint *)0xC346FD0)->v) = 0x0;
    ADXSTM_ExecServer();
    (((struct o10_uint *)0xC346FD0)->v) = 0x0;
    t0 = 0xC346FE0;
    t1 = 0x0;
    for (;;) {
        t3 = *(signed char *)((((short)((short)t1 * (short)0x74) + 0xC346C2C) + 0x0));
        t2 = t3;
        if (t3 == 1) {
            t2 = (ADXT_ExecHndl(((short)((short)t1 * (short)0x74) + 0xC346C2C)));
        } else {
            t3 = t0;
        }
        t0 = t3;
        t1 = (t1 + 0x1);
        if ((int)t1 >= (int)0x8) {
            break;
        }
    }
    (((struct o14_uint *)0xC346FD0)->v) = 0x0;
    (((struct o0_uint *)0xC346FD0)->v) = 0x0;
    return t2;
}

int snd_stream_cmd_volume(int a4, int a5, int a6)
{
    int stk[4];
    register int t0;
    register int t3;

    *(unsigned short *)(((((int)stk + 0) + 0x6) + 0x0)) = a4;
    *(unsigned short *)(((((int)stk + 0) + 0x4) + 0x0)) = a5;
    *(unsigned short *)(((((int)stk + 0) + 0x2) + 0x0)) = a6;
    t0 = *(signed char *)(((int)stk + 6));
    t3 = *(short *)((0xC7FD110 + (unsigned char)((((t0 << 1) + t0) << 2) << 1)));
    if (t3 != 1) {
        return t3;
    }
    return (snd_send_command(((0xA2 | (((*(short *)(((int)stk + 2))) << 16) | ((((*(short *)(((int)stk + 6))) << 8) << 2) << 2))) + ((((*(short *)(((int)stk + 4))) << 8) << 2) << 1))));
}

int snd_stream_cmd_pan(int a4, int a5, int a6)
{
    int stk[4];
    register int t0;
    register int t3;

    *(unsigned short *)(((((int)stk + 0) + 0x6) + 0x0)) = a4;
    *(unsigned short *)(((((int)stk + 0) + 0x4) + 0x0)) = a5;
    *(unsigned short *)(((((int)stk + 0) + 0x2) + 0x0)) = a6;
    t0 = *(signed char *)(((int)stk + 6));
    t3 = *(short *)((0xC7FD110 + (unsigned char)((((t0 << 1) + t0) << 2) << 1)));
    if (t3 != 1) {
        return t3;
    }
    return (snd_send_command((((((((*(short *)(((int)stk + 6))) << 8) << 2) << 2) | ((*(short *)(((int)stk + 2))) << 16)) | 0x1A2) + ((((*(short *)(((int)stk + 4))) << 8) << 2) << 1))));
}

int pdVmsLcdWrite(int a4, int a5, int a6)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = pdVmsLcdIsReady(a4);
    t1 = 0xFFFFFFFE;
    if (t0 == 0) {
    } else {
        t0 = *(signed char *)((a4 + 0xC15A68C));
        pdVmsLcdBlt((((((((unsigned char)t0 << 1) + (unsigned char)t0) << 2) << 2) << 2) + 0xC7FECB4), a5, a6);
        t2 = kdSetBlockWrite(0x0, (((((((unsigned char)t0 << 1) + (unsigned char)t0) << 2) << 2) << 2) + 0xC7FECB4), 0x30);
        t0 = 0x0;
        if ((int)t2 < 0) {
            t0 = 0xFFFFFFFF;
        }
        t1 = t0;
    }
    return t1;
}

int kmiSetOpaqueDummy(void)
{
    int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t7;
    register int t8;

    t1 = *(int *)(((*(int *)0xC803DF4) + 0x0));
    (((struct o0_uint *)0xFF000038)->v) = ((unsigned int)((unsigned int)t1 >> 16) >> 8);
    (((struct o4_uint *)0xFF000038)->v) = ((unsigned int)((unsigned int)t1 >> 16) >> 8);
    t2 = 0x4;
    t3 = 0xC346FFC;
    t4 = ((0x3FFFFFF & t1) | 0xE0000000);
    for (;;) {
        kmiMemCopy8(t4, t3, 0x20);
        _builtin_prefetch((void *)t4);
        t3 = (t3 + 0x20);
        t4 = (t4 + 0x20);
        kmiMemCopy8(t4, t3, 0x20);
        _builtin_prefetch((void *)t4);
        t2 = (t2 - 2);
        t4 = (t4 + 0x20);
        t3 = (t3 + 0x20);
        if (t2 == 0) {
            break;
        }
    }
    t7 = *(int *)0xC803DF4;
    t8 = *(int *)((t7 + 0x0));
    *(unsigned int *)((t7 + 0x0)) = (t8 + 0x80);
    return (t8 + 0x80);
}

void kdExitSystem(void)
{
    register int t0;

    t0 = _builtin_get_imask();
    _builtin_set_imask(0xF);
    *(unsigned int *)0xA05F6920 = ((*(int *)0xA05F6920) & 0xFFFFCFFF);
    syChainDeleteHandler(((((struct o8_int *)0xC8051BC)->v)));
    syChainDeleteHandler(((((struct oC_int *)0xC8051BC)->v)));
    syChainDeleteHandler(((((struct o4_int *)0xC8051BC)->v)));
    syChainDeleteHandler(((((struct o0_int *)0xC8051BC)->v)));
    mpdrv_exit();
    memset(0xC805248, 0x0, 0x240);
    _builtin_set_imask(((unsigned int)(((t0 & 0xF) << 2) << 2) >> 4));
}

int vmsfs_fat_find_system(int a4, int a5)
{
    int stk[2];
    register int t1;
    register int t2;
    register int t3;
    register int t5;
    register int t15;
    register int t6;
    register int t12;

    *(unsigned short *)(((int)stk + 4)) = a5;
    t1 = *(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C));
    t2 = *(int *)((t1 + 0x8));
    t3 = *(int *)((t1 + 0x10));
    t5 = vmsfs_fat_find_in(a4, (*(short *)(((int)stk + 4))), ((t2 - t3) - (*(int *)((t1 + 0x18)))), ((t2 - t3) - 1));
    t15 = t5;
    if ((int)t5 <= 0) {
        t6 = *(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C));
        *(unsigned int *)(((int)stk + 0)) = (*(int *)((t6 + 0x1C)));
        t12 = vmsfs_fat_find_in(a4, (*(short *)(((int)stk + 4))), (*(int *)(((int)stk + 0))), (((*(int *)(((int)stk + 0))) + (*(int *)((t6 + 0x20)))) - 1));
        t15 = 0xFFFFFFFF;
        if ((int)t12 > 0) {
            t15 = t12;
        }
    }
    return t15;
}

int vmsfs_fseek(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = *(int *)((a4 + 0x28));
    (((struct o40_uint *)(a4))->v) = (*(int *)((a4 + 0x38)));
    if ((unsigned int)0x0 < (unsigned int)a5) {
        t1 = 0x0;
        for (;;) {
            if (((((struct o40_int *)(a4))->v)) == 0xFFFA) {
                break;
            }
            if ((*(int *)((a4 + 0x34))) == 0) {
                return 0xFFFF0000;
            }
            t2 = 0x40;
            t1 = (t1 + 0x1);
            t2 = (t2 + a4);
            *(unsigned int *)((t2 + 0x0)) = (unsigned short)(get_fat(t0, ((((struct o40_int *)(a4))->v)), a6, a7));
            *(unsigned int *)((a4 + 0x34)) = ((*(int *)((a4 + 0x34))) - 1);
            if ((unsigned int)t1 >= (unsigned int)a5) {
                return (*(int *)((a4 + 0x34)));
            }
        }
        t0 = 0xFFFF0000;
        if ((*(int *)((a4 + 0x34))) == 0) {
            t0 = 0x0;
        }
        t1 = t0;
    } else {
        t1 = (*(int *)((a4 + 0x34)));
    }
    return t1;
}

int kmiCreateDummyTranslucentObject(int a4, int a5)
{
    register float u0;

    *(unsigned int *)(((0xA5000000 | a4) + 0x0)) = ((((unsigned int)(a4 - a5) >> 2) + 0x2) | 0x80200000);
    *(unsigned int *)(((0xA5000000 | a4) + 0x4)) = 0xF0000000;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x0)) = 0x800000;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x4)) = 0x24900000;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x8)) = 0x0;
    (((struct oC_float *)(((0xA5000000 | a4) + 0x8)))->v) = 0.0f;
    (((struct o10_float *)(((0xA5000000 | a4) + 0x8)))->v) = 0.0f;
    u0 = (((struct o0_float *)0xC110524)->v);
    (((struct o14_float *)(((0xA5000000 | a4) + 0x8)))->v) = u0;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x18)) = 0x80FF0000;
    (((struct o1C_float *)(((0xA5000000 | a4) + 0x8)))->v) = 0.0f;
    (((struct o20_float *)(((0xA5000000 | a4) + 0x8)))->v) = ((((struct o8_float *)0xC110524)->v));
    (((struct o24_float *)(((0xA5000000 | a4) + 0x8)))->v) = u0;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x28)) = 0x8000FF00;
    (((struct o2C_float *)(((0xA5000000 | a4) + 0x8)))->v) = ((((struct o10_float *)0xC110524)->v));
    (((struct o30_float *)(((0xA5000000 | a4) + 0x8)))->v) = 0.0f;
    (((struct o34_float *)(((0xA5000000 | a4) + 0x8)))->v) = u0;
    *(unsigned int *)((((0xA5000000 | a4) + 0x8) + 0x38)) = 0x800000FF;
    return a4;
}

int ADX_DecodeInfoExADPCM2(int a4, int a5, int a6)
{
    register int t0;

    if ((int)a5 >= (int)0x12) {
        t0 = *(short *)((a4 + 0x0));
        if ((unsigned short)((unsigned char)((int)(unsigned short)t0 >> 8) | (((unsigned short)t0 << 8) & 0xFF00)) != 0x8000) {
            return 0xFFFFFFFE;
        }
        t0 = *(short *)((a4 + 0x2));
        if ((int)((unsigned char)((int)t0 >> 8) | ((t0 << 8) & 0xFF00)) < (int)0xE) {
            return 0xFFFFFFFF;
        }
        t0 = *(short *)((a4 + 0x10));
        *(unsigned short *)((a6 + 0x0)) = ((unsigned char)((int)(unsigned short)t0 >> 8) | (((unsigned short)t0 << 8) & 0xFFFFFF00));
        return 0x0;
    }
    return 0xFFFFFFFF;
}

int kdDevGetStorageInfo(int a4, int a5)
{
    register int t0;

    t0 = kdDevGetFD(a5, 0x2);
    if (t0 == 0) {
        return 0xFFFFFFFF;
    }
    *(unsigned short *)((a4 + 0x0)) = ((unsigned char)(*(signed char *)((t0 + 0x0))) + 0x1);
    *(unsigned short *)((a4 + 0x2)) = (((((unsigned char)(*(signed char *)((t0 + 0x1))) + 0x1) << 2) << 2) << 1);
    *(unsigned short *)((a4 + 0x4)) = (((unsigned int)((unsigned int)(unsigned char)(*(signed char *)(((t0 + 0x2) + 0x0))) >> 2) >> 2) & 0xF);
    *(unsigned short *)((a4 + 0x6)) = ((unsigned char)(*(signed char *)(((t0 + 0x2) + 0x0))) & 0xF);
    *(unsigned short *)((a4 + 0x8)) = (((unsigned int)(unsigned char)(*(signed char *)((t0 + 0x3))) >> 7) & 0x1);
    return 0x0;
}

int check_fat_xross(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = 0x0;
    for (;;) {
        if ((int)t0 >= (int)(*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x30)))) {
            return (unsigned short)a5;
        }
        t1 = direntry(a4, t0);
        t2 = *(signed char *)((t1 + 0x0));
        if (((unsigned char)t2 != 51) && ((unsigned char)t2 != 0xCC)) {
            t0 = (t0 + 0x1);
            continue;
        }
        t2 = ((int (*)(int, int, int, int))((*(int *)(((*(int *)0xC80DBC4) + 0xC)))))(t1, 0x2, a6, a7);
        if ((unsigned short)a5 == (unsigned short)t2) {
            break;
        }
        t0 = (t0 + 0x1);
    }
    return 0xFFFFFFFF;
}

int snd_bank_load_begin(int a4, int a5, int a6)
{
    int stk[7];
    register int t2;
    register int t3;

    *(unsigned int *)(((int)stk + 24)) = a4;
    *(unsigned int *)(((int)stk + 20)) = a5;
    *(unsigned int *)(((int)stk + 16)) = a6;
    t2 = snd_bank_check_slot((*(int *)(((int)stk + 24))), (*(int *)(((int)stk + 20))));
    *(unsigned int *)(((int)stk + 4)) = t2;
    if (t2 != 0) {
        return t2;
    }
    t3 = *(int *)(((int)stk + 24));
    *(unsigned int *)(((int)stk + 12)) = (*(int *)((t3 + 0x8)));
    *(unsigned int *)(((int)stk + 8)) = (*(int *)((t3 + 0x4)));
    (((struct o14_uint *)0xC7FD0F8)->v) = (snd_bank_place((*(int *)(((int)stk + 20))), (*(int *)(((int)stk + 8))), (*(int *)(((int)stk + 12))), ((int)stk + 0)));
    (((struct o10_uint *)0xC7FD0F8)->v) = (*(int *)(((int)stk + 24)));
    (((struct o0_uint *)0xC7FD0F8)->v) = 0x1;
    (((struct o4_uint *)0xC7FD0F8)->v) = (*(int *)(((int)stk + 16)));
    (((struct o8_uint *)0xC7FD0F8)->v) = (*(int *)(((int)stk + 12)));
    (((struct oC_uint *)0xC7FD0F8)->v) = (*(int *)(((int)stk + 0)));
    return 0x0;
}

float kmiExCallBackFunc(int a4, int a5, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11)
{
    register int t0;
    register int t6;
    register float u2;

    t0 = _builtin_get_fpscr();
    _builtin_set_fpscr((~((~t0) | 0x100000)));
    t6 = ((int (*)(int, int, float, float, float, float, float, float, float, float))(a4))(a5, a5, f4, f5, f6, f7, f8, f9, f10, f11);
    _builtin_set_fpscr((t0));
    return u2;
}

int kmLoadTexture(int a4, int a5, int a6, int a7)
{
    int t10;

    if ((a6 != 1) && (a7 != 1)) {
        if ((unsigned short)(*(int *)((a4 + 0x0))) == 3) {
            kmtex_load_small_vq((*(int *)((a4 + 0x1C))), a5, (*(int *)((a4 + 0xC))), (*(int *)((a4 + 0x18))));
        } else {
            t10 = *(int *)((a4 + 0x18));
            if (((0x4 & t10) != 0) && (((0x1 & t10) != 0) && (((0x8 & t10) == 0) && ((0x20 & t10) == 0)))) {
                kmtex_load_mipmap_chain((*(int *)((a4 + 0x1C))), a5, (*(int *)((a4 + 0xC))));
            } else {
                kmiCopyToFrameBuffer((*(int *)((a4 + 0x1C))), a5, (*(int *)((a4 + 0x14))));
            }
        }
        return 0x0;
    }
    return 0x4;
}

int get_vmstime(int a4, int a5)
{
    register int t0;

    t0 = BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x0))));
    *(unsigned short *)((a4 + 0x0)) = (((unsigned short)t0 * (unsigned short)0x64) + (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x1))))));
    *(unsigned char *)((a4 + 0x2)) = (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x2)))));
    *(unsigned char *)((a4 + 0x3)) = (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x3)))));
    *(unsigned char *)((a4 + 0x4)) = (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x4)))));
    *(unsigned char *)((a4 + 0x5)) = (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x5)))));
    *(unsigned char *)((a4 + 0x6)) = (BCDtoDEC((unsigned char)(*(signed char *)((a5 + 0x6)))));
    t0 = *(signed char *)((0xC15B0BC + ((unsigned char)(*(signed char *)((a5 + 0x7))) & 0x7)));
    *(unsigned char *)((a4 + 0x7)) = t0;
    return t0;
}

