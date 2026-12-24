/* REFERENCE ONLY, not built: C of behaviour for functions whose matching unit is elsewhere or still assembly */
/* Straight-line functions with calls and guards (batch gen_bs): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_int { int v; };
struct o0_ushort { unsigned short v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4C_uint { char p[0x4C]; unsigned int v; };
struct o71BA_uchar { char p[0x71BA]; unsigned char v; };
struct o71BC_uchar { char p[0x71BC]; unsigned char v; };
struct o71CC_uint { char p[0x71CC]; unsigned int v; };
struct o7236_uchar { char p[0x7236]; unsigned char v; };
struct o78_uint { char p[0x78]; unsigned int v; };
struct o7C_int { char p[0x7C]; int v; };
struct o7C_uint { char p[0x7C]; unsigned int v; };
struct o8_float { char p[0x8]; float v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct o80_int { char p[0x80]; int v; };
struct o98_int { char p[0x98]; int v; };
struct o98_uint { char p[0x98]; unsigned int v; };
struct o9C_int { char p[0x9C]; int v; };
struct o9C_uint { char p[0x9C]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
int ADXB_GetCof(int);
int ADXB_GetLpInsNsmpl(int);
int fx_emit_ring_item_ring_column(int, int);
int fx_spawn_impact_burst(int, int, float);
int obj_destroy(int, int, int, int);
int res_load_file_unpack(int);
int res_model_register(int);
int pl_special_a_start(int);
int pl_special_a_update(int);
int pl_special_b_start(int);
int pl_special_b_update(int);
int pl_special_c_start(int);
int pl_special_c_update(int);
int pl_falcon_state12_phase0(int);
int pl_falcon_state12_phase1(int);
int pl_falcon_state31_phase0(int);
int pl_falcon_state31_phase1(int);
int pl_falcon_special0_start(int);
int pl_falcon_special0_update(int);
int pl_ryoma_motion_sfx(int);
int pl_wangtang_state12_phase0(int, int, int);
int pl_wangtang_state12_phase1(int);
int pl_wangtang_state31_phase0(int);
int pl_wangtang_state31_phase1(int);
int pl_wangtang_special0_start(int);
int pl_wangtang_special0_update(int);
int pl_jack_state31_phase1(int);
int pl_jack_special0_start(int);
int pl_jack_special0_update(int);
int pl_gunrock_state31_phase1(int);
int pl_gunrock_start_motion_reset_slots(int, int, int);
int pl_garuda_state31_phase0(int);
int pl_garuda_state31_phase1(int);
int pl_ayame_state22_phase0(int);
int pl_ayame_state22_phase1(int);
int pl_ayame_play_motion_sounds(int);
int pl_rouge_state31_phase1(int);
int pl_kraken_victim_phase3(int);
int pl_kraken_state22_phase0(int, int, int);
int pl_kraken_state22_phase1(int);
int pl_kraken_state31_phase0(int);
int pl_kraken_state31_phase1(int);
int pl_valgas_state31_phase1(int);
int pl_boss_win_pose_update(int);
int pl_boss_state22_run(int, int, int, int);
int pl_boss_special_id0_phase0(int);
int pl_boss_special_id0_phase1(int);
int pl_state35_phase0(int);
int pl_timer_disable(int);
int pl_start_motion(int, int, int);
int pl_change_state(int, int, int, int);
int obj_set_mode_owner(int, int, int);
int stage_obj_on_break(int);
int game_clear_step_counters(void);
int nl_texture_slot_load_data(int, int);
float math_cos_float(float);
float math_floor_float(float);
float math_ln_float(int, int, int, int, float);
float math_sin_float(float);
int nlStoreMatrix(int);
int nlLoadMatrix(int);
int nl_matrix_multiply_by_previous_entry(void);
int nlPushMatrix(int);
int nl_matrix_rotate_yz_by_sincos(float, float);
int nl_matrix_rotate_xz_by_sincos(float, float);
int nl_matrix_rotate_xy_by_sincos(float, float);
int nlTranslate(float, float, float);
int snd_stream_header_get_param(int, int, int);
int gdGdcReqCmd(int, int);
int gdGdcInitSystem(int, int);
int gdGdcGetDrvStat(int, int);
int gdFsLoadDirG(int, int);
int gdFsTell(int);
int gdFsGetStat(int);
int ADXT_ExecServer(void);
int kmiDiscardRenderPipeline(int, int, int, int);
int kmiRegisterCallback(int, int, int, int);
int kmGetCurrentScanline(int);
int kmGetFreeTextureMem(int, int);
int kmfSetTimeOutCount(int, int);
int syCachePurgeAll(void);
int mwRnaSetFx(int, int, int, int);
int mwRnaGetFx(int, int, int, int);
int mwRnaSetFilter(int, int, int, int);
int kmiResetBoard(void);
int memcpy2(int, int, int);
extern float _builtin_sqrtf(float);
int gdFsOpenG(int, int);
int kdGetDeviceInfo(int);
int kdGetDriverMode(int);
int mwRnaErrCallFunc(int, int, int, int);
int nlRotateXSC(float, float);
int nlRotateYSC(float, float);
int nlRotateZSC_L(float, float);
int nlSysMetricsDiffTime(int, int);
int nlSysMetricsReadTimer(void);
int nlSysMetricsScaleTime(int);
int nlUnitMatrix(void);
int nlRotateRX(float f4);
int nlRotateRY(float f4);
int nlRotateRY_L(float f4);
int nlRotateRZ_L(float f4);
int nlRotateRX_L(float f4);
int nlRotateRZ(float f4);
int kmSetStripOverRunCallback(int a4, int a5);
int kmSetEndOfYUVCallback(int a4, int a5);
int gdDcfReqGdRd_(int a4, int a5);
int gdDcfGetDrvStat_(int a4, int a5);
int gdDcfGetToc_(int a4, int a5);
int vmsfs_c_setprogresscallback(int a4);
int vmsfs_c_setcallbackparam(int a4);
int ADXSTM_GetGdfsStat(int a4, int a5);
int mwRnaGetBitPerSmpl(int a4, int a5, int a6, int a7);
int ai_op26_clear_reg(void);
int pl_falcon_state12_update(int a4);
int pl_falcon_state31_update(int a4);
int pl_ryoma_state31_update(int a4, int a5, int a6, int a7);
int pl_ryoma_update_action_21(int a4, int a5, int a6, int a7);
int pl_special_a_dispatch(int a4);
int pl_special_b_dispatch(int a4);
int pl_special_c_dispatch(int a4);
int pl_falcon_special0_dispatch(int a4);
int pl_wangtang_state12_update(int a4, int a5, int a6);
int pl_wangtang_state31_update(int a4);
int pl_jack_state12_update(int a4, int a5, int a6, int a7);
int pl_jack_state31_update(int a4, int a5, int a6, int a7);
int pl_gunrock_state12_update(int a4, int a5, int a6, int a7);
int pl_garuda_state22_update(int a4, int a5, int a6, int a7);
int pl_garuda_special_id6(int a4, int a5, int a6, int a7);
int pl_garuda_special_id7(int a4, int a5, int a6, int a7);
int pl_garuda_special_id8(int a4, int a5, int a6, int a7);
int pl_gunrock_state31_update(int a4, int a5, int a6, int a7);
int pl_wangtang_special0_dispatch(int a4);
int pl_garuda_state31_update(int a4);
int pl_ayame_state31_update(int a4, int a5, int a6, int a7);
int pl_rouge_special_id0(int a4, int a5, int a6, int a7);
int pl_rouge_state22_update(int a4, int a5, int a6, int a7);
int pl_jack_special0_dispatch(int a4);
int pl_rouge_state31_update(int a4, int a5, int a6, int a7);
int pl_ayame_state22_update(int a4);
int pl_valgas_state22_update(int a4, int a5, int a6, int a7);
int pl_valgas_special_id0(int a4, int a5, int a6, int a7);
int pl_kraken_state22_update(int a4, int a5, int a6);
int pl_kraken_state31_update(int a4);
int pl_valgas_state31_update(int a4, int a5, int a6, int a7);
int pl_hitreact_09_update(int a4, int a5, int a6, int a7);
int pl_hitreact_11_update(int a4, int a5, int a6, int a7);
int pl_state07_update(int a4, int a5, int a6, int a7);
int pl_state33_update(int a4, int a5, int a6, int a7);
int pl_boss_special_id0(int a4);
int pl_boss_state33_update(int a4, int a5, int a6, int a7);
int pl_state35_update(int a4, int a5, int a6, int a7);
int nlClearMatrix(void);
int sys_int_set_vbr_handler(int a4, int a5);
int nl_matrix_push_identity(void);
void p2_cache_set(void);
int gdFsHdlG1DmaEnd(int a4);
int mwRnaGetFilter(int a4, int a5, int a6, int a7);
int demo_tick_timed_sprite(int a4, int a5, int a6, int a7);
int sys_gd_error_callback(int a4, int a5);
int math_asec_angle16(float f4);
int nl_texture_free_memory_total(void);
int nl_texture_free_memory_max_block(void);
int ADXSTM_Tell(int a4);
int mpdrv_get_version(int a4, int a5);
int ADXB_CopyExtraBufMono(int a4, int a5, int a6, int a7);
int stage_type02_break_finish(int a4, int a5, int a6, int a7);
int nl_texture_slot_load_list_entry(int a4, int a5, int a6);
int math_rsqrt_float(float f4);
int fx_restart_ring_emitter_item_ring_column(int a4);
int sys_vsync_handler(int a4, int a5, int a6, int a7);
int pl_enter_state_22(int a4, int a5);
int pl_enter_state_19(int a4);
int gfx_get_current_scanline(void);
int nlSysMetricsCpuPowerEnd(void);
int nlSysMetricsCpuPowerGet(void);
int nlTranslateV(int a4);
int kmResetRenderer(int a4, int a5, int a6, int a7);
void vmu_menu_tick_message(int a4, int a5, int a6, int a7);
void vmu_check_message_update(int a4, int a5, int a6, int a7);
void vmu_menu_tick_destroy_if_closed(int a4, int a5, int a6, int a7);
int pl_falcon_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_ryoma_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_wangtang_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_jack_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_gunrock_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_garuda_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_rouge_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_kraken_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_valgas_special_move_dispatch(int a4, int a5, int a6, int a7);
int pl_enter_state_08(int a4);
int nl_set_light_direction_offset_vector(int a4, int a5, int a6, int a7);
float math_ceil_float(float f4);
int syBtCheckDisc(int a4, int a5, int a6, int a7);
int mwRnaSetStartSmpl(int a4, int a5, int a6, int a7);
int adxb_DefAddWr(int a4, int a5, int a6);
int ending_tick_static_sprite_31(int a4);
int ending_tick_static_sprite_35(int a4);
int fx_tick_burst_slot(int a4, int a5, int a6, int a7);
int res_test_tex_load(int a4, int a5, int a6, int a7);
int pl_falcon_special2_dispatch(int a4, int a5, int a6, int a7);
int pl_ryoma_special2_dispatch(int a4, int a5, int a6, int a7);
int pl_wangtang_special2_dispatch(int a4, int a5, int a6, int a7);
int pl_jack_special2_dispatch(int a4, int a5, int a6, int a7);
int pl_rouge_special_id2(int a4, int a5, int a6, int a7);
int pl_valgas_special_id2(int a4, int a5, int a6, int a7);
int pl_state21_update(int a4, int a5, int a6, int a7);
int pl_state22_update(int a4, int a5, int a6, int a7);
int pl_hitreact_12_update(int a4, int a5, int a6, int a7);
int pl_enter_state_33(int a4);
int stage_type08_update(int a4, int a5, int a6, int a7);
void stage_gimmick_37_update(void);
float math_log2_float(int a4, int a5, int a6, int a7, float f4);
float math_log10_float(int a4, int a5, int a6, int a7, float f4);
int pl_ryoma_frame_hook(int a4);
int pl_ayame_frame_hook(int a4);
int pl_kraken_victim_dispatch(int a4);
int nlSysMetricsCpuPowerStart(void);
int gfx_set_timeout_count(int a4, int a5);
int nl_matrix_push_aux_stack_compose(void);
int pdGunGetFlashColor(void);
int pdGetOptimize(void);
int gdDcfInit_(int a4, int a5);
int sys_int_get_saved_handler(int a4, int a5);
int gdGdcG1DmaEnd(int a4, int a5);
int gdGdcReset(int a4, int a5);
int gdGdcReadAbort(int a4, int a5);
int ADXT_SetFx(int a4, int a5, int a6, int a7);
int ADXT_SetFilter(int a4, int a5, int a6, int a7);
int ADXT_GetFx(int a4, int a5, int a6, int a7);
int ADXT_GetFilter(int a4, int a5, int a6, int a7);
void kdGetGunPosition(int a4, int a5);
int ADXSJD_GetLpInsNsmpl(int a4);
int ADXSJD_GetCof(int a4);
int mw_rna_snd_header_get_param(int a4, int a5, int a6);
int game_mode_handler_8(void);
int pdGetPeripheralInfo(int a4);
int vmsfs_getword_big(int a4, int a5);
int vmu_check_copy_state_to_obj(int a4);
int pl_wangtang_start_motion_3(int a4);
int pl_wangtang_start_motion_0(int a4);
int pl_wangtang_start_motion_21(int a4);
int pl_wangtang_start_motion_28(int a4);
int pl_wangtang_start_motion_1(int a4);
int pl_wangtang_start_motion_19_b(int a4);
int pl_wangtang_start_motion_0_c(int a4);
int pl_wangtang_start_motion_1_b(int a4);
int pl_wangtang_start_motion_2(int a4);
int pl_wangtang_start_motion_28_b(int a4);
int pl_wangtang_start_motion_0_b(int a4);
int pl_wangtang_start_motion_5(int a4);
int pl_wangtang_start_motion_48(int a4);
int pl_wangtang_start_motion_14(int a4);
int pl_wangtang_start_motion_49(int a4);
int pl_wangtang_start_motion_2_b(int a4);
int pl_wangtang_start_motion_3_b(int a4);
int pl_jack_start_motion_16(int a4);
int pl_jack_start_motion_25(int a4);
int pl_jack_start_motion_24(int a4);
int pl_jack_start_motion_17(int a4);
int pl_jack_start_motion_18(int a4);
int pl_jack_start_motion_27(int a4);
int pl_jack_start_motion_20(int a4);
int pl_jack_start_motion_19(int a4);
int pl_jack_start_motion_26_b(int a4);
int pl_jack_start_motion_0(int a4);
int pl_jack_start_motion_28(int a4);
int pl_jack_start_motion_26(int a4);
int pl_jack_start_motion_2(int a4);
int pl_jack_start_motion_3(int a4);
int pl_jack_start_motion_0_b(int a4);
int pl_jack_start_motion_1(int a4);
int pl_jack_start_motion_2_b(int a4);
int pl_jack_start_motion_49(int a4);
int pl_jack_start_motion_48(int a4);
int pl_jack_start_motion_14(int a4);
int pl_jack_start_motion_3_b(int a4);
int pl_gunrock_start_motion_16(int a4);
int pl_gunrock_start_motion_24(int a4);
int pl_gunrock_start_motion_25(int a4);
int pl_gunrock_start_motion_20(int a4);
int pl_gunrock_start_motion_26(int a4);
int pl_gunrock_start_motion_1(int a4);
int pl_gunrock_start_motion_17(int a4);
int pl_gunrock_start_motion_28(int a4);
int pl_gunrock_start_motion_15(int a4);
int pl_gunrock_start_motion_18(int a4);
int pl_gunrock_start_motion_14(int a4);
int pl_gunrock_mode01_03_enter_v0(int a4);
int pl_garuda_move00_init(int a4);
int pl_garuda_move01_init(int a4);
int pl_garuda_move02_init(int a4);
int pl_garuda_move03_init(int a4);
int pl_garuda_move04_init(int a4);
int pl_garuda_move06_init(int a4);
int pl_garuda_move08_init(int a4);
int pl_garuda_move05_init(int a4);
int pl_garuda_move09_init(int a4);
int pl_garuda_move07_init(int a4);
int pl_garuda_move10_init(int a4);
int pl_garuda_move11_init(int a4);
int pl_ayame_move08_init(int a4);
int pl_ayame_move12_init(int a4);
int pl_ayame_move13_init(int a4);
int pl_ayame_move15_init(int a4);
int pl_rouge_move01_init(int a4);
int pl_rouge_move02_init(int a4);
int pl_rouge_move00_init(int a4);
int pl_rouge_move04_init(int a4);
int pl_rouge_move03_init(int a4);
int pl_rouge_move05_init(int a4);
int pl_rouge_move06_init(int a4);
int pl_rouge_move08_init(int a4);
int pl_rouge_move07_init(int a4);
int pl_rouge_move15_init(int a4);
int pl_rouge_move16_init(int a4);
int pl_rouge_move17_init(int a4);
int pl_rouge_move18_init(int a4);
int pl_valgas_move02_init(int a4);
int pl_valgas_move01_init(int a4);
int pl_valgas_move00_init(int a4);
int pl_valgas_move04_init(int a4);
int pl_valgas_move06_init(int a4);
int pl_valgas_move05_init(int a4);
int pl_valgas_move08_init(int a4);
int pl_valgas_move07_init(int a4);
int pl_valgas_move09_init(int a4);
int pl_valgas_move10_init(int a4);
int pl_valgas_move03_init(int a4);
int pl_hitreact_10_update(int a4, int a5, int a6, int a7);
int gdFsGetGlobalErrG(void);
int gdFsGetSysHnG(void);
int gdFsGetWorkHnG(void);
int kdDmaEndHandler1(void);
int vmsfs_getword_little(int a4, int a5);
void vmsfs_setword_big(int a4, int a5, int a6);
int pl_boss_state21_update(int a4);
int pl_boss_state22_update(int a4, int a5, int a6, int a7);
void nl_set_palette_source(int a4);
void gfx_set_display_pending(int a4);
void gfx_set_alpha_ref(int a4);
int nl_sys_metrics_get_param_lo(void);
int nl_sys_metrics_get_param_hi(void);
void math_set_rand_seed(int a4);
void dbg_text_set_rotated(int a4);
int syRtcGetStat(void);
int snd_get_driver_version(void);
void nl_palette_set_release_disabled(int a4);
int gdDcfStop_(int a4, int a5);
int gdDcfSoftReset_(int a4, int a5);
void kdSetGunCallback(int a4);
int kdGetSystemInfo(void);
void SJMEM_EntryErrFunc(int a4, int a5, int a6);
void SJRBF_EntryErrFunc(int a4, int a5, int a6);
void vmsfs_setword_little(int a4, int a5, int a6);
void opt_page4_tick_static_icon(void);
int fx_spawn_impact_burst_kind1(int a4, float f4);
void stage_gimmick_03_04_update(void);
void gfx_fatal_error_ignore(void);
void _quick_mvn_return(void);
void _slow_mvn_return(void);
void kmiNullCallback0(void);
void kmiNullCallback1(void);
void kmiNullCallback2(void);
void kmiNullCallback3(void);
void kmiNullCallback4(void);
void kmiNullCallback5(void);
void kmiNullCallback7(void);
void kmiNullCallback6(void);
int gdFsOpenFastG(int a4, int a5);
void ADXSTM_Finish(void);
int gdFsLoadDirFastG(int a4, int a5);
void SJMEM_Error(void);
int SJMEM_GetUuid(int a4);
void SJRBF_Error(void);
int SJRBF_GetUuid(int a4);
int kmiProcessVertex_15(void);
int kmiProcessVertex_16(void);
int kmiProcessVertex_17(void);
int ADXB_GetPcmBuf(int a4);
int ADXB_GetSfreq(int a4);

int nlRotateRX(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nlRotateXSC(t1, t0);
}

int nlRotateRY(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nlRotateYSC(t1, t0);
}

int nlRotateRY_L(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nl_matrix_rotate_xz_by_sincos(t1, t0);
}

int nlRotateRZ_L(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nlRotateZSC_L(t1, t0);
}

int nlRotateRX_L(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nl_matrix_rotate_yz_by_sincos(t1, t0);
}

int nlRotateRZ(float f4)
{
    register float t0;
    register float t1;

    t0 = math_cos_float(f4);
    t1 = math_sin_float(f4);
    return nl_matrix_rotate_xy_by_sincos(t1, t0);
}

int kmSetStripOverRunCallback(int a4, int a5)
{
    kmiRegisterCallback((*(int *)0xC347628), 0x4, a4, a5);
    return 0x0;
}

int kmSetEndOfYUVCallback(int a4, int a5)
{
    kmiRegisterCallback((*(int *)0xC347628), 0x6, a4, a5);
    return 0x0;
}

int gdDcfReqGdRd_(int a4, int a5)
{
    int stk[2];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    return (gdGdcReqCmd(0x1C, ((int)stk + 0)));
}

int gdDcfGetDrvStat_(int a4, int a5)
{
    register int t0;

    t0 = gdGdcGetDrvStat(a4, a5);
    if (t0 == 1) {
        return 0x0;
    }
    return 0x1;
}

int gdDcfGetToc_(int a4, int a5)
{
    int stk[2];

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a5;
    return (gdGdcReqCmd(0x13, ((int)stk + 0)));
}

int vmsfs_c_setprogresscallback(int a4)
{
    register int t0;

    t0 = 0xC8057B0;
    for (;;) {
        (((struct o78_uint *)(t0))->v) = a4;
        t0 = (t0 + 0x80);
        if ((unsigned int)t0 >= (unsigned int)0xC805BB0) {
            break;
        }
    }
    return 0x78;
}

int vmsfs_c_setcallbackparam(int a4)
{
    register int t0;

    t0 = 0xC8057B0;
    for (;;) {
        (((struct o7C_uint *)(t0))->v) = a4;
        t0 = (t0 + 0x80);
        if ((unsigned int)t0 >= (unsigned int)0xC805BB0) {
            break;
        }
    }
    return 0x7C;
}

int ADXSTM_GetGdfsStat(int a4, int a5)
{
    register int t1;

    t1 = gdFsGetStat((*(int *)((a4 + 0x8))));
    *(unsigned int *)((a5 + 0x0)) = t1;
    return t1;
}

int mwRnaGetBitPerSmpl(int a4, int a5, int a6, int a7)
{
    if (a4 == 0) {
        mwRnaErrCallFunc(0xC15B31C, a5, a6, a7);
        return 0xFFFFFFFF;
    }
    return (*(int *)((a4 + 0x8)));
}

int nlClearMatrix(void)
{
    nlStoreMatrix(0x0);
    (((struct o8_uint *)0xC7FCCB4)->v) = ((((struct o4_int *)0xC7FCCB4)->v));
    (((struct o0_ushort *)0xC7FCCB4)->v) = 0x0;
    return nlLoadMatrix(0x0);
}

int sys_int_set_vbr_handler(int a4, int a5)
{
    *(unsigned int *)(((((unsigned int)((unsigned int)(*(short *)((((a4 - 4) << 1) + 0xC155B10))) >> 2) >> 1) + (0x1C0 + ((int)_builtin_get_vbr()))) + 0x0)) = a5;
    return 0x1;
}

int nl_matrix_push_identity(void)
{
    register int t0;

    t0 = nlPushMatrix(0x0);
    nlUnitMatrix();
    return t0;
}

void p2_cache_set(void)
{
    register int t0;

    *(unsigned int *)0xFF00001C = 0x0;
    t0 = 0xF4000000;
    for (;;) {
        *(unsigned int *)((t0 + 0x0)) = 0x0;
        t0 = (t0 + 0x20);
        if ((int)t0 >= (int)0xF4004000) {
            break;
        }
    }
    *(unsigned int *)0xFF00001C = 0x800;
    *(unsigned int *)0xFF00001C = 0x0;
}

int gdFsHdlG1DmaEnd(int a4)
{
    register int t0;
    register int t5;
    register int t6;
    int t1;

    t0 = *(int *)((a4 + 0x1C));
    t5 = 0x0;
    t6 = 0x0;
    if ((t0 != 0) && (t1 = *(int *)((t0 + 0x2C)), t1 != 0)) {
        t5 = (*(int *)((t0 + 0x2C)));
        t6 = (*(int *)((t0 + 0x30)));
    }
    return gdGdcG1DmaEnd(t5, t6);
}

int mwRnaGetFilter(int a4, int a5, int a6, int a7)
{
    if (a4 == 0) {
        return mwRnaErrCallFunc(0xC15B31C, a5, a6, a7);
    }
    *(unsigned int *)((a5 + 0x0)) = ((((struct o7C_int *)(a4))->v));
    *(unsigned int *)((a6 + 0x0)) = ((((struct o80_int *)(a4))->v));
    return 0x80;
}

int ADXSTM_Tell(int a4)
{
    if ((*(int *)((a4 + 0x8))) != 0) {
        return gdFsTell((*(int *)((a4 + 0x8))));
    }
    return 0x0;
}

int mpdrv_get_version(int a4, int a5)
{
    register int t5;

    if (a4 != 0) {
        *(unsigned int *)((a4 + 0x0)) = ((((struct o0_int *)0xC15B6BC)->v));
    }
    if (a5 != 0) {
        t5 = (((struct o4_int *)0xC15B6BC)->v);
        *(unsigned int *)((a5 + 0x0)) = t5;
    }
    return t5;
}

int ADXB_CopyExtraBufMono(int a4, int a5, int a6, int a7)
{
    return memcpy2(a4, ((a5 << 1) + a4), a7);
}

int nlTranslateV(int a4)
{
    return nlTranslate((*(float *)((a4 + 0x0))), ((((struct o4_float *)(a4))->v)), ((((struct o8_float *)(a4))->v)));
}

int kmResetRenderer(int a4, int a5, int a6, int a7)
{
    kmiDiscardRenderPipeline(a4, a5, a6, a7);
    kmiResetBoard();
    return 0x0;
}

int syBtCheckDisc(int a4, int a5, int a6, int a7)
{
    register int t1;

    syCachePurgeAll();
    t1 = *(int *)0x8C0000E0;
    return ((int (*)(int, int, int, int))(t1))(0x2, a5, a6, a7);
}

int mwRnaSetStartSmpl(int a4, int a5, int a6, int a7)
{
    if (a4 == 0) {
        return mwRnaErrCallFunc(0xC15B31C, a5, a6, a7);
    }
    (((struct o4C_uint *)(a4))->v) = a5;
    return 0x4C;
}

int adxb_DefAddWr(int a4, int a5, int a6)
{
    (((struct o9C_uint *)(a4))->v) = (((((struct o9C_int *)(a4))->v)) + a6);
    (((struct o98_uint *)(a4))->v) = (((((struct o98_int *)(a4))->v)) + a6);
    return 0x98;
}

int nl_matrix_push_aux_stack_compose(void)
{
    nlPushMatrix((*(int *)0xC7FCCD4));
    return nl_matrix_multiply_by_previous_entry();
}

int pdGunGetFlashColor(void)
{
    return (kdGetDriverMode(0x9));
}

int pdGetOptimize(void)
{
    return (kdGetDriverMode(0x0));
}

int gdDcfInit_(int a4, int a5)
{
    gdGdcInitSystem(a4, a5);
    return 0x1;
}

int sys_int_get_saved_handler(int a4, int a5)
{
    *(unsigned int *)((a5 + 0x0)) = (*(int *)(((a4 << 2) + 0xC7FD068)));
    return 0x1;
}

int gdGdcG1DmaEnd(int a4, int a5)
{
    register int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x5);
}

int gdGdcReset(int a4, int a5)
{
    register int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x9);
}

int gdGdcReadAbort(int a4, int a5)
{
    register int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x8);
}

int ADXT_SetFx(int a4, int a5, int a6, int a7)
{
    return mwRnaSetFx((*(int *)((a4 + 0xC))), a5, a6, a7);
}

int ADXT_SetFilter(int a4, int a5, int a6, int a7)
{
    return mwRnaSetFilter((*(int *)((a4 + 0xC))), a5, a6, a7);
}

int ADXT_GetFx(int a4, int a5, int a6, int a7)
{
    return mwRnaGetFx((*(int *)((a4 + 0xC))), a5, a6, a7);
}

int ADXT_GetFilter(int a4, int a5, int a6, int a7)
{
    return mwRnaGetFilter((*(int *)((a4 + 0xC))), a5, a6, a7);
}

void kdGetGunPosition(int a4, int a5)
{
    *(unsigned int *)((a4 + 0x0)) = ((((struct o0_int *)0xC805728)->v));
    *(unsigned int *)((a5 + 0x0)) = ((((struct o4_int *)0xC805728)->v));
}

int ADXSJD_GetLpInsNsmpl(int a4)
{
    return ADXB_GetLpInsNsmpl((*(int *)((a4 + 0x4))));
}

int ADXSJD_GetCof(int a4)
{
    return ADXB_GetCof((*(int *)((a4 + 0x4))));
}

int mw_rna_snd_header_get_param(int a4, int a5, int a6)
{
    int stk[1];

    *(unsigned char *)(((int)stk + 0)) = a6;
    return snd_stream_header_get_param(a4, a5, (*(signed char *)(((int)stk + 0))));
}

int pdGetPeripheralInfo(int a4)
{
    return kdGetDeviceInfo(a4);
}

int vmsfs_getword_big(int a4, int a5)
{
    register int t0;

    t0 = *(short *)(((a4 + a5) + 0x0));
    return (unsigned short)((((unsigned int)t0) & 0xFFFF0000) | ((((unsigned int)t0) & 0xFF) << 8) | ((((unsigned int)t0) >> 8) & 0xFF));
}

int gdFsGetGlobalErrG(void)
{
    return (*(int *)(((*(int *)0xC346BD8) + 0x30)));
}

int gdFsGetSysHnG(void)
{
    return (*(int *)(((*(int *)0xC346BD8) + 0x14)));
}

int gdFsGetWorkHnG(void)
{
    return (*(int *)(((*(int *)0xC346BD8) + 0x1C)));
}

int kdDmaEndHandler1(void)
{
    *(unsigned int *)0xA05F6900 = 0x1000;
    return 0x1000;
}

int vmsfs_getword_little(int a4, int a5)
{
    return (unsigned short)(*(short *)(((a4 + a5) + 0x0)));
}

void vmsfs_setword_big(int a4, int a5, int a6)
{
    *(unsigned short *)(((a4 + a5) + 0x0)) = ((((unsigned int)a6) & 0xFFFF0000) | ((((unsigned int)a6) & 0xFF) << 8) | ((((unsigned int)a6) >> 8) & 0xFF));
}

int syRtcGetStat(void)
{
    return (*(int *)0xC7FD0CC);
}

int snd_get_driver_version(void)
{
    return 0xC155C18;
}

int gdDcfStop_(int a4, int a5)
{
    return gdGdcReadAbort(a4, a5);
}

int gdDcfSoftReset_(int a4, int a5)
{
    return gdGdcReset(a4, a5);
}

void kdSetGunCallback(int a4)
{
    *(unsigned int *)0xC8054C4 = a4;
}

int kdGetSystemInfo(void)
{
    return 0xC805488;
}

void SJMEM_EntryErrFunc(int a4, int a5, int a6)
{
    *(unsigned int *)((a4 + 0x1C)) = a5;
    *(unsigned int *)((a4 + 0x20)) = a6;
}

void SJRBF_EntryErrFunc(int a4, int a5, int a6)
{
    *(unsigned int *)((a4 + 0x28)) = a5;
    *(unsigned int *)((a4 + 0x2C)) = a6;
}

void vmsfs_setword_little(int a4, int a5, int a6)
{
    *(unsigned short *)(((a4 + a5) + 0x0)) = a6;
}




void _quick_mvn_return(void)
{
    
}

void _slow_mvn_return(void)
{
    
}

void kmiNullCallback0(void)
{
    
}

void kmiNullCallback1(void)
{
    
}

void kmiNullCallback2(void)
{
    
}

void kmiNullCallback3(void)
{
    
}


void kmiNullCallback5(void)
{
    
}

void kmiNullCallback7(void)
{
    
}

void kmiNullCallback6(void)
{
    
}

int gdFsOpenFastG(int a4, int a5)
{
    return gdFsOpenG(a4, a5);
}

void ADXSTM_Finish(void)
{
    
}

int gdFsLoadDirFastG(int a4, int a5)
{
    return gdFsLoadDirG(a4, a5);
}

void SJMEM_Error(void)
{
    for (;;) {
    }
}

int SJMEM_GetUuid(int a4)
{
    return (*(int *)((a4 + 0x8)));
}

void SJRBF_Error(void)
{
    for (;;) {
    }
}

int SJRBF_GetUuid(int a4)
{
    return (*(int *)((a4 + 0x8)));
}

int kmiProcessVertex_15(void)
{
    return 0xA;
}

int kmiProcessVertex_16(void)
{
    return 0xA;
}

int kmiProcessVertex_17(void)
{
    return 0xA;
}

int ADXB_GetPcmBuf(int a4)
{
    return (*(int *)((a4 + 0x3C)));
}

int ADXB_GetSfreq(int a4)
{
    return (*(int *)((a4 + 0x14)));
}
