/* Straight-line functions with calls and guards (batch gen_bq): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_int { int v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o105_uchar { char p[0x105]; unsigned char v; };
struct o106_uchar { char p[0x106]; unsigned char v; };
struct o107_uchar { char p[0x107]; unsigned char v; };
struct o10E8_int { char p[0x10E8]; int v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_short { char p[0x18]; short v; };
struct o18_uint { char p[0x18]; unsigned int v; };
struct o18_ushort { char p[0x18]; unsigned short v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o24_short { char p[0x24]; short v; };
struct o24_ushort { char p[0x24]; unsigned short v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o308_int { char p[0x308]; int v; };
struct o30D_uchar { char p[0x30D]; unsigned char v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_ushort { char p[0x4]; unsigned short v; };
struct o40_int { char p[0x40]; int v; };
struct o48_float { char p[0x48]; float v; };
struct o710B_uchar { char p[0x710B]; unsigned char v; };
struct o710C_uchar { char p[0x710C]; unsigned char v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71D4_short { char p[0x71D4]; short v; };
struct o7204_uchar { char p[0x7204]; unsigned char v; };
struct o7205_uchar { char p[0x7205]; unsigned char v; };
struct o720C_ushort { char p[0x720C]; unsigned short v; };
struct o723B_uchar { char p[0x723B]; unsigned char v; };
struct o723C_ushort { char p[0x723C]; unsigned short v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o98_int { char p[0x98]; int v; };
struct o9C_int { char p[0x9C]; int v; };
struct oC_int { char p[0xC]; int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_short { char p[0xF0]; short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
struct oF2_short { char p[0xF2]; short v; };
struct oF2_ushort { char p[0xF2]; unsigned short v; };
int ADXSJD_GetSfreq(int, int, int, int);
int ADXSJD_GetTotalNumSmpl(int);
int hit_load_part_cylinder_world(int, int, int);
int hit_find_part_entry(int, int, int, int);
int hit_debug_draw_object_list(int);
int stage_draw_lights(void);
int ui_sprite_queue_flush(void);
int dbg_text_history_draw(void);
int dbg_text_history_draw_secondary(void);
int draw_object_classes(void);
int draw_frame_should_skip(void);
int fx_spawn_falling_random_sprites(int, int);
int ai_clear_op_state(void);
int obj_part_set_model(int, int, int);
int pl_held_item_fire(int);
int pl_falcon_victim_phase2(int);
int pl_ryoma_step_blade_trail_table(int, int);
int pl_wangtang_special3_phase1(int);
int pl_wangtang_mode10_phase2(int);
int pl_wangtang_attack_kind24_phase0(int);
int pl_wangtang_attack_kind24_phase1(int);
int pl_wangtang_attack_kind24_phase2(int, int, int, int);
int pl_wangtang_wait_anim_end_f(int);
int pl_jack_victim_phase2(int);
int pl_gunrock_step_scale_script(int);
int pl_clear_status_timer(int);
int pl_hitreact_21_phase1(int);
int pl_hitreact_21_phase2(int);
int pl_hitreact_23_phase0(int);
int pl_hitreact_23_phase1(int);
int pl_hitreact_23_phase2(int);
int pl_state16_walk_step(int, int, int, int, float);
int pl_state16_phase_dispatch(int);
int pl_state17_phase1(int, int, int);
int pl_state17_phase2(int, int, int);
int pl_state17_phase3(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_step_motion_owner(int);
int pl_motion_length(int);
int pl_motion_keys_noop(void);
int hit_find_interactable_contact(int, int);
int pl_apply_velocity(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_turn_to_opponent(int, int);
int pl_end_action_choose_state(int);
int pl_change_state(int, int, int);
int stage_obj_load_layout_pos(int);
int obj_set_mode_owner(int, int, int);
int stage_obj_on_break(int);
int stage_type12_mode_02(int);
int stage_type04_mode_19(int);
int fx08_gather_particles(int);
int fx08_fly_to_opponent(int);
int fx08_burst(int, int, int, int);
int ui_draw_please_wait(int);
int cam_select_mode0_variant(int);
int cam_request_mode(int, int, int);
int cam_force_mode(int, int, int);
int cam_snap_mode0(int);
int gfx_flip_frame_buffer(void);
float math_sin_angle16(int);
int dbg_set_cursor_cell(void);
int dbg_printf(int, ...);
int nl_matrix_copy(int, int, int, int, float, float, float, float);
int nlStoreMatrix(int);
int nlStoreMatrix8(int);
int nlLoadMatrix8(int, int, int, int);
int nlLUDecompose(int, int);
int nl_matrix_multiply_by_previous_entry(void);
int nl_matrix_stack_drop(int);
int nlPushMatrix(int);
int sys_int_get_handler_invalid(int, int);
int _divls(void);
int gdGdcReqCmd(int, int);
int pdVibSetUnitInfo(int, int, int, int, int, int);
int kmiRegisterCallback(int, int, int, int);
int kmSetEORCallback(int, int);
int kdRecvFrame(void);
int buFbrDestroyServer(int, int, int, int);
extern void _builtin_ftrv(float *, float *);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_prefetch(void *);
extern void _builtin_set_imask(int);
extern void _builtin_st_ext(float (*)[4]);
int gdFsGetStatG(void);
int kdSetDriverMode(int, int);
int kmSetTexOverflowCallback(int, int);
int kmiReadRegister(int);
int kmiWriteRegister(int, int);
int memset(int, int, int);
int mpdrv_set_dreq(int);
int mpdrv_set_transagain(int);
int nlCalcPoint(int, int);
int nlCalcPoint44(int, int);
int nlMultiMatrix(int);
int nlPopMatrix(int);
int syCfgGetIDAddress(int, int, int);
int syRtcDateToCount(void);
int thunk_kmSetFogTable(int);
int pl_wangtang_update_action_22(int a4);
void pdVibGetUnitInfoCallback(int a4, int a5, int a6, int a7);
int kmSetPaletteData(int a4);
int pl_wangtang_mode10_phase3(int a4);
int nl_project_current_point(int a4, int a5);
int syRtcCompareDate(int a4, int a5);
int syCachePREF(int a4, int a5);
int pl_mode15_cls15_f1_phase0(int a4);
int pl_ryoma_mode04_phase2(int a4);
int pl_hitreact_03_update(int a4, int a5, int a6, int a7);
int pl_hitreact_16_update(int a4, int a5, int a6, int a7);
int pl_hitreact_27_update(int a4, int a5, int a6, int a7);
int pl_state18_update(int a4);
int pl_hitreact_22_phase1(int a4);
int pl_state40_phase2(int a4);
int pl_state16_phase0(int a4, int a5, int a6, int a7, float f4);
int stage_type02_respawn_init(int a4);
int stage_type01_mode_02(int a4);
float math_csc_angle16(int a4);
int ADXT_GetNumSctIbuf(int a4, int a5, int a6, int a7);
int SJMEM_GetNumData(int a4, int a5, int a6, int a7);
int ai_op7_nop(void);
int pl_ryoma_special2_phase2(int a4);
int pl_jack_update_action_14(int a4);
int stage_type01_respawn_init(int a4);
int fx_update_08(int a4, int a5, int a6, int a7);
int pl_ryoma_attack_kind4_phase5(int a4);
int pl_falcon_victim_phase1(int a4);
int pl_ryoma_attack_kind2_phase4(int a4);
int pl_jack_victim_phase1(int a4);
int pl_garuda_victim_phase1(int a4);
int ai_reaction_mode4(int a4, int a5);
int math_angle3_noop(int a4, int a5, int a6);
int pl_trigger_obj_on_contact10(int a4, int a5);
int kmSetStrideWidth(int a4);
int buFbrExit(int a4, int a5, int a6, int a7);
int pl_mode08_09_phase4(int a4);
int pl_ryoma_victim_dispatch(int a4, int a5, int a6, int a7);
int pl_wangtang_state12_phase0(int a4);
int pl_wangtang_mode10_update(int a4, int a5, int a6, int a7);
int pl_gunrock_special0_dispatch(int a4, int a5, int a6, int a7);
int pl_gunrock_mode04_phase4(int a4);
int pl_wangtang_attack_kind24(int a4, int a5, int a6, int a7);
int pl_garuda_special_id0(int a4, int a5, int a6, int a7);
int pl_garuda_special_id3(int a4, int a5, int a6, int a7);
int pl_garuda_special_id2(int a4, int a5, int a6, int a7);
int pl_garuda_special_id9(int a4, int a5, int a6, int a7);
int pl_rouge_attack_kind1(int a4, int a5, int a6, int a7);
int pl_rouge_victim_dispatch(int a4, int a5, int a6, int a7);
int pl_kraken_attack_kind3(int a4, int a5, int a6, int a7);
int pl_kraken_state22_phase0(int a4);
int pl_hitreact_19_update(int a4, int a5, int a6, int a7);
int pl_state29_escape_phase0(int a4);
int pl_hitreact_21_update(int a4, int a5, int a6, int a7);
int pl_state17_update(int a4, int a5, int a6, int a7);
int sys_get_interrupt_handler(int a4, int a5, int a6, int a7);
int syCfgGetBroadcastType(int a4, int a5, int a6);
int syCfgGetCountryCode(int a4, int a5, int a6);
int kmGetGunTriggerPos(int a4, int a5);
int fx_spawn_falling_random_sprites_count(int a4, int a5, int a6);
int game_mode_handler_2(int a4, int a5, int a6, int a7);
int draw_debug_viewer_frame(void);
int pl_wangtang_special3_phase2(int a4);
int pl_wangtang_mode07_phase2(int a4);
int pl_jack_update_action_default(int a4);
int pl_garuda_move_update_default(int a4);
int pl_garuda_mode13_phase1(int a4);
int pl_gunrock_update_action_default(int a4);
int pl_ayame_move_update_default(int a4);
int pl_kraken_move_update_default(int a4);
int pl_valgas_move_update_default(int a4);
int pl_valgas_special_id2_phase4(int a4);
int pl_hitreact_08_update(int a4, int a5, int a6, int a7);
int pl_hitreact_13_update(int a4, int a5, int a6, int a7);
int pl_hitreact_14_update(int a4, int a5, int a6, int a7);
int pl_hitreact_17_update(int a4, int a5, int a6, int a7);
int pl_state29_escape_phase1(int a4);
int pl_timer_arm_motion_end(int a4, int a5);
int nlGetPushedMatrix(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7);
int nl_push_composed_matrices(void);
int nl_projection_update_view_proj_screen_matrix(void);
int hit_get_body_cylinder_world(int a4, int a5);
int pl_ryoma_mode10_phase2(int a4);
int pl_rouge_special_id8(int a4);
int pl_valgas_mode04_phase3(int a4);
int pl_boss_attack10_phase0(int a4);
int pl_state39_phase0(int a4);
int pl_state36_phase0(int a4);
int pl_state16_update(int a4, int a5, int a6, int a7);
int gfx_clear_fog_table(void);
int kmUseAnotherModifier(int a4);
void syChainMasterHandlerPVR_H(int a4, int a5, int a6, int a7);
void syChainMasterHandlerPVR_V(int a4, int a5, int a6, int a7);
int kdSetDeviceRequest(int a4, int a5, int a6, int a7);
int kdSetTransmitAgain(int a4, int a5, int a6, int a7);
int pl_falcon_state31_phase0(int a4);
int pl_mode10_alt_phase2(int a4);
int pl_wait_anim_end_move(int a4);
int pl_ryoma_state12_update(int a4, int a5, int a6, int a7);
int pl_wangtang_state31_phase0(int a4);
int pl_rouge_move11_init(int a4);
int pl_rouge_move12_init(int a4);
int pl_rouge_move14_init(int a4);
int pl_rouge_move13_init(int a4);
int pl_rouge_move10_init(int a4);
int pl_kraken_attack_kind2_phase4(int a4);
int pl_kraken_attack_kind6_phase6(int a4);
int pl_kraken_state31_phase0(int a4);
int pl_boss_attack10_phase6(int a4);
int pl_state25_update(int a4);
int ui_entry_draw_wait_unused_a(int a4);
int ui_entry_draw_wait_unused_b(int a4);
float nl_matrix_rotate_xz_by_sincos(float f4, float f5);
float nl_matrix_rotate_yz_by_sincos(float f4, float f5);
float nlRotateZSC_L(float f4, float f5);
float nl_matrix_rotate_xy_by_sincos(float f4, float f5);
int gdFsExecServerG(void);
int pdGunEnter(int a4);
int sy_tmr_int1_handler(int a4, int a5, int a6, int a7);
int sy_tmr_gen_handler(int a4, int a5, int a6, int a7);
int fx_tick_stage_model_fade(int a4, int a5, int a6, int a7);
int sys_debug_print_load_error(int a4, int a5, int a6);
int pl_ryoma_special3_dispatch(int a4, int a5, int a6, int a7);
int pl_falcon_victim_dispatch(int a4, int a5, int a6, int a7);
int pl_wangtang_special3_dispatch(int a4, int a5, int a6, int a7);
int pl_jack_victim_dispatch(int a4, int a5, int a6, int a7);
int pl_rouge_attack_kind3(int a4, int a5, int a6, int a7);
int pl_rouge_special_id3(int a4, int a5, int a6, int a7);
int pl_valgas_victim_dispatch(int a4, int a5, int a6, int a7);
int pl_state05_update(int a4, int a5, int a6, int a7);
int pl_state19_update(int a4);
int pl_hitreact_23_25_26_update(int a4);
int stage_gimmick_19_update(int a4, int a5, int a6, int a7);
int dbgedit_player_task(int a4);
int cam_request_mode_05(int a4, int a5);
int cam_request_mode_18(int a4, int a5);
int nl_matrix_copy_and_invert(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7);
int gdDcfDaPlay_(int a4, int a5, int a6);
int gdDcfDaPlay2_(int a4, int a5, int a6);
int gdDcfGetScd_(int a4, int a5, int a6);
int kdVbOverHandler(void);
int hit_debug_draw_all_objects(void);
int ai_op13_get_target_form(int a4);
int ai_op17_get_target_hp(int a4);
int pl_ryoma_mode01_03_enter_v1(int a4);
int pl_ayame_move03_init(int a4);
int pl_ayame_move04_init(int a4);
int pl_ayame_move02_init(int a4);
int pl_ayame_move09_init(int a4);
int pl_ayame_move01_init(int a4);
int pl_ayame_move11_init(int a4);
int pl_ayame_move14_init(int a4);
int pl_ayame_move07_init(int a4);
int pl_hitreact_22_update(int a4, int a5, int a6, int a7);
int cam_reset_to_default(void);
int nlProjectScreen3D(int a4, int a5);
int nl_projection_update_view_screen_matrix(void);
int kmSetPaletteMode(int a4);
int gdDcfReqStat_(int a4, int a5, int a6, int a7);
int ai_op14_get_own_hp(int a4);
int ai_op23(void);
int game_mode_handler_9(void);
int pl_ayame_move00_init(int a4);
int pl_rouge_move09_init(int a4);
int cam_force_mode_14(int a4, int a5, int a6);
int ADXT_GetNumSmpl(int a4);
int ADXT_GetSfreq(int a4, int a5, int a6, int a7);
int gdDcfSeek_(int a4);
int gdDcfDaRelease_(int a4);
int gdDcfGetVer_(int a4);
int SJMEM_Destroy(int a4);
int SJRBF_Destroy(int a4);
int adxb_DefGetWr(int a4, int a5, int a6, int a7);
int ai_op37_clear_flag25(void);
int ai_op36_clear_flag24(void);
int ai_op35_set_flag25(void);
int ai_op12_get_own_form(int a4);
int ai_op24(void);
int ai_op27_clear_reg(void);
int ai_op28_clear_reg(void);
int game_mode_handler_6(void);
int pl_jack_start_motion_4(int a4);
int stage_type12_update(int a4, int a5, int a6, int a7);
int stage_type04_update(int a4, int a5, int a6, int a7);
void nl_get_virtual_screen(int a4, int a5);
int sys_int_set_eor_handler(int a4, int a5);
int sys_int_set_tex_overflow_handler(int a4, int a5);
int kmSetEndOfVertexCallback(int a4, int a5);

void pdVibGetUnitInfoCallback(int a4, int a5, int a6, int a7)
{
    register int t3;

    if ((*(int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0xC))) != 0) {
        t3 = pdVibSetUnitInfo(a4, a5, a6, a7, ((*(int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x4)))), 0x0);
        ((int (*)(int, int, int, int))((*(int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0xC)))))(t3, (*(int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x8))), a6, a7);
    return;
    }
}

int kmSetPaletteData(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = 0x0;
    t1 = a4;
    t2 = 0x1000;
    for (;;) {
        t3 = *(int *)((t1 + 0x0));
        t1 = (t1 + 0x4);
        kmiWriteRegister(t2, t3);
        t0 = (t0 + 0x1);
        t2 = (t2 + 0x4);
        if ((int)t0 >= (int)0x400) {
            break;
        }
    }
    return 0x0;
}

int nl_project_current_point(int a4, int a5)
{
    int stk[4];
    register float u1;

    nlCalcPoint44(a4, ((int)stk + 0));
    u1 = *(float *)(((int)stk + 12));
    *(float *)((a5 + 0x0)) = ((*(float *)(((int)stk + 0))) * (1.0f / u1));
    (((struct o4_float *)(a5))->v) = ((*(float *)(((int)stk + 4))) * (1.0f / u1));
    (((struct o8_float *)(a5))->v) = (1.0f / u1);
    return 0x8;
}

int syRtcCompareDate(int a4, int a5)
{
    int stk[3];
    register int t4;
    register int t10;

    *(unsigned int *)(((int)stk + 8)) = a5;
    syRtcDateToCount();
    *(volatile int *)(((int)stk + 8));
    syRtcDateToCount();
    t4 = *(int *)(((int)stk + 0));
    t10 = 0x0;
    if ((*(int *)(((int)stk + 4))) == t4) {
    } else {
        t10 = 0xFFFFFFFF;
        if ((unsigned int)(*(int *)(((int)stk + 4))) > (unsigned int)t4) {
            t10 = 0x1;
        }
    }
    return t10;
}

int syCachePREF(int a4, int a5)
{
    register int t1;
    register int t2;

    t1 = (a4 & 0x1FFFFFE0);
    t2 = ((unsigned int)((unsigned int)((unsigned int)((a5 + (a4 & 0x1F)) + 0x1F) >> 2) >> 2) >> 1);
    for (;;) {
        _builtin_prefetch((void *)t1);
        t2 = (t2 - 0x1);
        t1 = (t1 + 0x20);
        if (t2 == 0) {
            break;
        }
    }
    return (a4 & 0x1F);
}

int ADXT_GetNumSctIbuf(int a4, int a5, int a6, int a7)
{
    register int t1;
    register int t6;

    if ((*(int *)((a4 + 0x14))) != 0) {
        t1 = *(int *)((a4 + 0x14));
        t6 = ((int)((int)(((int (*)(int, int, int, int))((*(int *)(((*(int *)((t1 + 0x0))) + 0x24)))))(t1, 0x1, a6, a7)) / (int)0x800));
    }
    return t6;
}

int SJMEM_GetNumData(int a4, int a5, int a6, int a7)
{
    int t0;

    if (a5 == 1) {
        return (*(int *)((a4 + 0xC)));
    }
    if ((a5 != 0) && (t0 = *(int *)((a4 + 0x1C)), t0 != 0)) {
        t0 = ((int (*)(int, int, int, int))((*(int *)((a4 + 0x1C)))))((*(int *)((a4 + 0x20))), 0xFFFFFFFD, a6, a7);
    }
    return 0x0;
}

int kmSetStrideWidth(int a4)
{
    register int t0;

    t0 = kmiReadRegister(0xE4);
    kmiWriteRegister(0xE4, (((int)(a4 & 0x3E0) >> 5) | (t0 & 0xFFFFFFE0)));
    return 0x0;
}

int buFbrExit(int a4, int a5, int a6, int a7)
{
    register int t2;
    register int t3;
    register int t0;

    t2 = 0x0;
    t3 = 0xC8447E0;
    for (;;) {
        if ((*(int *)((t3 + 0x0))) != 0) {
            t0 = (buFbrDestroyServer(t3, a5, a6, a7));
        }
        t2 = (t2 + 0x1);
        t3 = (t3 + (0x2694));
        if ((int)t2 >= (int)0x8) {
            break;
        }
    }
    return t0;
}

int sys_get_interrupt_handler(int a4, int a5, int a6, int a7)
{
    register int t3;

    if ((int)a4 < (int)0xC) {
        t3 = (((int (*)(int, int, int, int))((*(int *)(((a4 << 2) + 0xC346B08)))))(a4, a5, a6, a7));
    } else {
        t3 = (sys_int_get_handler_invalid(0x0, a5));
    }
    return t3;
}

int syCfgGetBroadcastType(int a4, int a5, int a6)
{
    register int t0;

    if (a4 != 0) {
        *(unsigned int *)((a4 + 0x0)) = 0x30;
        t0 = syCfgGetIDAddress(a4, a5, a6);
        if (t0 == 0) {
            return 0xFFFFFFFF;
        }
        *(unsigned int *)((a4 + 0x0)) = (*(signed char *)((t0 + 0xC)));
        return 0x0;
    }
    return 0xFFFFFFFF;
}

int syCfgGetCountryCode(int a4, int a5, int a6)
{
    register int t0;

    if (a4 != 0) {
        *(unsigned int *)((a4 + 0x0)) = 0x30;
        t0 = syCfgGetIDAddress(a4, a5, a6);
        if (t0 == 0) {
            return 0xFFFFFFFF;
        }
        *(unsigned int *)((a4 + 0x0)) = (*(signed char *)((t0 + 0xA)));
        return 0x0;
    }
    return 0xFFFFFFFF;
}

int kmGetGunTriggerPos(int a4, int a5)
{
    register int t0;

    t0 = kmiReadRegister(0xC4);
    *(unsigned int *)((a4 + 0x0)) = (t0 & 0x3FF);
    *(unsigned int *)((a5 + 0x0)) = (((unsigned int)t0 >> 16) & 0x3FF);
    return 0x0;
}

int nlGetPushedMatrix(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7)
{
    register int t0;

    t0 = *(int *)0xC7FCCBC;
    if (a4 == 0) {
        return nlLoadMatrix8((t0 - 64), a5, a6, a7);
    }
    return nl_matrix_copy(a4, (t0 - 64), a6, a7, f4, f5, f6, f7);
}

int nl_push_composed_matrices(void)
{
    nlPushMatrix(0xC7FCEE8);
    nlMultiMatrix(((((struct oC_int *)0xC7FCCD4)->v)));
    nlMultiMatrix(((((struct o0_int *)0xC7FCCD4)->v)));
    nl_matrix_multiply_by_previous_entry();
    return nl_matrix_stack_drop(0x1);
}

int nl_projection_update_view_proj_screen_matrix(void)
{
    nlPushMatrix(((((struct oC_int *)0xC7FCCD4)->v)));
    nlMultiMatrix(((((struct o0_int *)0xC7FCCD4)->v)));
    nl_matrix_multiply_by_previous_entry();
    nlStoreMatrix8(0xC7FCEA8);
    return nlPopMatrix(0x1);
}

int gfx_clear_fog_table(void)
{
    int stk[128];
    register int t0;
    register int t1;

    t0 = ((int)stk + 0);
    t1 = 0x0;
    for (;;) {
        t1 = (t1 + 0x1);
        *(float *)((t0 + 0x0)) = 0.0f;
        t0 = (t0 + 0x4);
        if ((int)t1 >= (int)0x80) {
            break;
        }
    }
    return (thunk_kmSetFogTable(((int)stk + 0)));
}

int kmUseAnotherModifier(int a4)
{
    register int t2;

    if ((a4 & 0x1) != 0) {
        (((struct o14_uint *)0xC817180)->v) = 0x1;
        (((struct o18_uint *)0xC817180)->v) = a4;
        t2 = 0x0;
    } else {
        (((struct o14_uint *)0xC817180)->v) = 0x0;
        t2 = 0xB;
    }
    (((struct o0_uint *)0xC817180)->v) = 0x3;
    return t2;
}

void syChainMasterHandlerPVR_H(int a4, int a5, int a6, int a7)
{
    register int t2;
    register int t5;

    _builtin_set_imask(0x6);
    t2 = (*(int *)0xC8050E8);
    for (;;) {
        if (t2 == 0) {
            break;
        }
        t5 = ((int (*)(int, int, int, int))((*(int *)((t2 + 0x0)))))((*(int *)((t2 + 0x8))), a5, a6, a7);
        t2 = (*(int *)((t2 + 0x4)));
    }
}

void syChainMasterHandlerPVR_V(int a4, int a5, int a6, int a7)
{
    register int t2;
    register int t5;

    _builtin_set_imask(0x6);
    t2 = (*(int *)0xC8050F0);
    for (;;) {
        if (t2 == 0) {
            break;
        }
        t5 = ((int (*)(int, int, int, int))((*(int *)((t2 + 0x0)))))((*(int *)((t2 + 0x8))), a5, a6, a7);
        t2 = (*(int *)((t2 + 0x4)));
    }
}

int kdSetDeviceRequest(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = mpdrv_set_dreq(a4);
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t0;
}

int kdSetTransmitAgain(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = mpdrv_set_transagain(a4);
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t0;
}

float nl_matrix_rotate_xz_by_sincos(float f4, float f5)
{
    float u0[4];
    float u1[4];
    float u2[16];

    u0[0] = f5;
    u0[1] = 0.0f;
    u0[2] = f4;
    u0[3] = 0.0f;
    _builtin_ftrv(u0, u0);
    u1[0] = (-f4);
    u1[1] = 0.0f;
    u1[2] = f5;
    u1[3] = 0.0f;
    _builtin_ftrv(u1, u1);
    _builtin_st_ext((float (*)[4])u2);
    u2[0] = u0[0];
    u2[1] = u0[1];
    u2[2] = u0[2];
    u2[3] = u0[3];
    u2[8] = u1[0];
    u2[9] = u1[1];
    u2[10] = u1[2];
    u2[11] = u1[3];
    _builtin_ld_ext((float (*)[4])u2);
    return u0[0];
}

float nl_matrix_rotate_yz_by_sincos(float f4, float f5)
{
    float u0[4];
    float u1[4];
    float u2[16];

    u0[0] = 0.0f;
    u0[1] = f5;
    u0[2] = f4;
    u0[3] = 0.0f;
    _builtin_ftrv(u0, u0);
    u1[0] = 0.0f;
    u1[1] = f4;
    u1[2] = f5;
    u1[3] = 0.0f;
    _builtin_ftrv(u1, u1);
    _builtin_st_ext((float (*)[4])u2);
    u2[4] = u0[0];
    u2[5] = u0[1];
    u2[6] = u0[2];
    u2[7] = u0[3];
    u2[8] = u1[0];
    u2[9] = u1[1];
    u2[10] = u1[2];
    u2[11] = u1[3];
    _builtin_ld_ext((float (*)[4])u2);
    return u0[0];
}

float nlRotateZSC_L(float f4, float f5)
{
    float u0[4];
    float u1[4];
    float u2[16];

    u0[0] = f5;
    u0[1] = (-f4);
    u0[2] = 0.0f;
    u0[3] = 0.0f;
    _builtin_ftrv(u0, u0);
    u1[0] = f4;
    u1[1] = f5;
    u1[2] = 0.0f;
    u1[3] = 0.0f;
    _builtin_ftrv(u1, u1);
    _builtin_st_ext((float (*)[4])u2);
    u2[0] = u0[0];
    u2[1] = u0[1];
    u2[2] = u0[2];
    u2[3] = u0[3];
    u2[4] = u1[0];
    u2[5] = u1[1];
    u2[6] = u1[2];
    u2[7] = u1[3];
    _builtin_ld_ext((float (*)[4])u2);
    return u0[0];
}

float nl_matrix_rotate_xy_by_sincos(float f4, float f5)
{
    float u0[4];
    float u1[4];
    float u2[16];

    u0[0] = f5;
    u0[1] = f4;
    u0[2] = 0.0f;
    u0[3] = 0.0f;
    _builtin_ftrv(u0, u0);
    u1[0] = (-f4);
    u1[1] = f5;
    u1[2] = 0.0f;
    u1[3] = 0.0f;
    _builtin_ftrv(u1, u1);
    _builtin_st_ext((float (*)[4])u2);
    u2[0] = u0[0];
    u2[1] = u0[1];
    u2[2] = u0[2];
    u2[3] = u0[3];
    u2[4] = u1[0];
    u2[5] = u1[1];
    u2[6] = u1[2];
    u2[7] = u1[3];
    _builtin_ld_ext((float (*)[4])u2);
    return u0[0];
}

int gdFsExecServerG(void)
{
    register int t3;

    t3 = ((int (*)(void))(((((struct o40_int *)((*(int *)(((*(int *)0xC346BD8) + 0xC)))))->v))))();
    if ((*(int *)(((*(int *)0xC346BD8) + 0x1C))) != 0) {
        return gdFsGetStatG();
    }
    return t3;
}

int pdGunEnter(int a4)
{
    register int t2;

    if (a4 != 0) {
        kdSetDriverMode(0x8, a4);
        t2 = kdSetDriverMode(0x9, 0xFFFFFFFF);
        *(unsigned int *)0xC7FE708 = a4;
    }
    return t2;
}

int sy_tmr_int1_handler(int a4, int a5, int a6, int a7)
{
    register int t3;
    register int t4;

    (((struct o0_uchar *)0xFFD80004)->v) = ((*(signed char *)0xFFD80004) & 0xFD);
    (((struct o18_ushort *)0xFFD80004)->v) = (((((struct o18_short *)0xFFD80004)->v)) & 0xFFFFFFDF);
    (((struct o18_ushort *)0xFFD80004)->v) = (((((struct o18_short *)0xFFD80004)->v)) & 0xFFFFFEFF);
    t3 = (((struct o0_int *)0xC8051A8)->v);
    t4 = (((struct o4_int *)0xC8051A8)->v);
    return ((int (*)(int, int, int, int))(t3))(t4, a5, a6, a7);
}

int sy_tmr_gen_handler(int a4, int a5, int a6, int a7)
{
    register int t3;
    register int t4;

    (((struct o0_uchar *)0xFFD80004)->v) = ((*(signed char *)0xFFD80004) & 0xFB);
    (((struct o24_ushort *)0xFFD80004)->v) = (((((struct o24_short *)0xFFD80004)->v)) & 0xFFFFFFDF);
    (((struct o24_ushort *)0xFFD80004)->v) = (((((struct o24_short *)0xFFD80004)->v)) & 0xFFFFFEFF);
    t3 = (((struct o0_int *)0xC8051B0)->v);
    t4 = (((struct o4_int *)0xC8051B0)->v);
    return ((int (*)(int, int, int, int))(t3))(t4, a5, a6, a7);
}

int nl_matrix_copy_and_invert(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7)
{
    int stk[18];

    *(unsigned int *)(((int)stk + 0)) = a4;
    nl_matrix_copy((((int)stk + 0) + 0x4), a4, a6, a7, f4, f5, f6, f7);
    return (nlLUDecompose((((int)stk + 0) + 0x4), (((int)stk + 0) + 0x44)));
}

int gdDcfDaPlay_(int a4, int a5, int a6)
{
    int stk[4];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    *(unsigned int *)((((int)stk + 0) + 0x8)) = a6;
    *(unsigned int *)((((int)stk + 0) + 0xC)) = 0x0;
    return (gdGdcReqCmd(0x14, ((int)stk + 0)));
}

int gdDcfDaPlay2_(int a4, int a5, int a6)
{
    int stk[4];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    *(unsigned int *)((((int)stk + 0) + 0x8)) = a6;
    *(unsigned int *)((((int)stk + 0) + 0xC)) = 0x0;
    return (gdGdcReqCmd(0x15, ((int)stk + 0)));
}

int gdDcfGetScd_(int a4, int a5, int a6)
{
    int stk[4];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    *(unsigned int *)((((int)stk + 0) + 0x8)) = a6;
    *(unsigned int *)((((int)stk + 0) + 0xC)) = 0x0;
    return (gdGdcReqCmd(0x22, ((int)stk + 0)));
}

int kdVbOverHandler(void)
{
    register int t1;
    register int t3;

    *(unsigned int *)0xC8054A0 = ((*(int *)0xC8054A0) + 0x1);
    t1 = *(int *)0xC80570C;
    t3 = *(short *)((((t1 << 1) + 0xC8054BC) + 0x0));
    *(unsigned short *)((((t1 << 1) + 0xC8054BC) + 0x0)) = (t3 + 0x1);
    *(unsigned int *)0xA05F6900 = 0x2000;
    return (t3 + 0x1);
}

int nlProjectScreen3D(int a4, int a5)
{
    nlPushMatrix(0xC7FCE68);
    nlCalcPoint(a4, a5);
    return nlPopMatrix(0x1);
}

int nl_projection_update_view_screen_matrix(void)
{
    nlPushMatrix((*(int *)0xC7FCCD4));
    nl_matrix_multiply_by_previous_entry();
    nlStoreMatrix(0xC7FCE68);
    return nlPopMatrix(0x1);
}

int kmSetPaletteMode(int a4)
{
    if ((0xFFFFFFFC & a4) == 0) {
        *(unsigned int *)0xC81705C = a4;
        kmiWriteRegister(0x108, a4);
    }
    return 0x0;
}

int gdDcfReqStat_(int a4, int a5, int a6, int a7)
{
    int stk[4];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    *(unsigned int *)((((int)stk + 0) + 0x8)) = a6;
    *(unsigned int *)((((int)stk + 0) + 0xC)) = a7;
    return (gdGdcReqCmd(0x24, ((int)stk + 0)));
}

int ADXT_GetNumSmpl(int a4)
{
    if ((int)(*(signed char *)((a4 + 0x1))) >= (int)0x2) {
        return ADXSJD_GetTotalNumSmpl((*(int *)((a4 + 0x4))));
    }
    return 0x0;
}

int ADXT_GetSfreq(int a4, int a5, int a6, int a7)
{
    if ((int)(*(signed char *)((a4 + 0x1))) >= (int)0x2) {
        return ADXSJD_GetSfreq((*(int *)((a4 + 0x4))), a5, a6, a7);
    }
    return 0x0;
}

int gdDcfSeek_(int a4)
{
    int stk[2];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = 0x0;
    return (gdGdcReqCmd(0x1B, ((int)stk + 0)));
}

int gdDcfDaRelease_(int a4)
{
    int stk[2];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = 0x0;
    return (gdGdcReqCmd(0x17, ((int)stk + 0)));
}

int gdDcfGetVer_(int a4)
{
    int stk[2];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = 0x0;
    return (gdGdcReqCmd(0x28, ((int)stk + 0)));
}

int SJMEM_Destroy(int a4)
{
    register int t1;

    if (a4 != 0) {
        t1 = memset(a4, 0x0, 0x24);
        *(unsigned int *)((a4 + 0x4)) = 0x0;
    }
    return t1;
}

int SJRBF_Destroy(int a4)
{
    register int t1;

    if (a4 != 0) {
        t1 = memset(a4, 0x0, 0x30);
        *(unsigned int *)((a4 + 0x4)) = 0x0;
    }
    return t1;
}

int adxb_DefGetWr(int a4, int a5, int a6, int a7)
{
    *(unsigned int *)((a5 + 0x0)) = ((((struct o9C_int *)(a4))->v));
    *(unsigned int *)((a6 + 0x0)) = (((((struct o40_int *)(a4))->v)) - ((((struct o9C_int *)(a4))->v)));
    *(unsigned int *)((a7 + 0x0)) = ((*(int *)((a4 + 0x18))) - ((((struct o98_int *)(a4))->v)));
    return (*(int *)((a4 + 0x3C)));
}

void nl_get_virtual_screen(int a4, int a5)
{
    *(float *)((a4 + 0x0)) = ((((struct o0_float *)0xC7FD05C)->v));
    *(float *)((a5 + 0x0)) = ((((struct o4_float *)0xC7FD05C)->v));
}

int sys_int_set_eor_handler(int a4, int a5)
{
    kmSetEORCallback(a5, 0x0);
    *(unsigned int *)0xC7FD068 = a5;
    return 0x1;
}

int sys_int_set_tex_overflow_handler(int a4, int a5)
{
    kmSetTexOverflowCallback(a5, 0x0);
    *(unsigned int *)0xC7FD094 = a5;
    return 0x1;
}

int kmSetEndOfVertexCallback(int a4, int a5)
{
    kmiRegisterCallback((*(int *)0xC347628), 0x5, a4, a5);
    return 0x0;
}
