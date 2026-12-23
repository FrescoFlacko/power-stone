/* Straight-line functions with calls and guards (batch gen_dn): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_int { int v; };
struct o0_short { short v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o0_ushort { unsigned short v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o101_uchar { char p[0x101]; unsigned char v; };
struct o102_uchar { char p[0x102]; unsigned char v; };
struct o106_uchar { char p[0x106]; unsigned char v; };
struct o14_float { char p[0x14]; float v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_float { char p[0x18]; float v; };
struct o18_int { char p[0x18]; int v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1C_int { char p[0x1C]; int v; };
struct o2_short { char p[0x2]; short v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o2_ushort { char p[0x2]; unsigned short v; };
struct o20_float { char p[0x20]; float v; };
struct o20_int { char p[0x20]; int v; };
struct o20_uint { char p[0x20]; unsigned int v; };
struct o24_float { char p[0x24]; float v; };
struct o24_int { char p[0x24]; int v; };
struct o24_uint { char p[0x24]; unsigned int v; };
struct o274_float { char p[0x274]; float v; };
struct o28_float { char p[0x28]; float v; };
struct o28_uint { char p[0x28]; unsigned int v; };
struct o2C_int { char p[0x2C]; int v; };
struct o2C_uint { char p[0x2C]; unsigned int v; };
struct o2D9_uchar { char p[0x2D9]; unsigned char v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o2E4_int { char p[0x2E4]; int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o30_int { char p[0x30]; int v; };
struct o30E_uchar { char p[0x30E]; unsigned char v; };
struct o34_uint { char p[0x34]; unsigned int v; };
struct o38_float { char p[0x38]; float v; };
struct o38_int { char p[0x38]; int v; };
struct o3C_float { char p[0x3C]; float v; };
struct o3C_int { char p[0x3C]; int v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_uchar { char p[0x4]; unsigned char v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o40_float { char p[0x40]; float v; };
struct o40_int { char p[0x40]; int v; };
struct o44_float { char p[0x44]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o48_ushort { char p[0x48]; unsigned short v; };
struct o4C_float { char p[0x4C]; float v; };
struct o4C_short { char p[0x4C]; short v; };
struct o50_ushort { char p[0x50]; unsigned short v; };
struct o540_float { char p[0x540]; float v; };
struct o5F4_float { char p[0x5F4]; float v; };
struct o70_float { char p[0x70]; float v; };
struct o710A_uchar { char p[0x710A]; unsigned char v; };
struct o710B_uchar { char p[0x710B]; unsigned char v; };
struct o710C_uchar { char p[0x710C]; unsigned char v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71BC_uchar { char p[0x71BC]; unsigned char v; };
struct o723E_uchar { char p[0x723E]; unsigned char v; };
struct o727C_float { char p[0x727C]; float v; };
struct o7284_float { char p[0x7284]; float v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct o800_float { char p[0x800]; float v; };
struct o8B4_float { char p[0x8B4]; float v; };
struct oC_float { char p[0xC]; float v; };
struct oE_short { char p[0xE]; short v; };
struct oE_ushort { char p[0xE]; unsigned short v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_short { char p[0xF0]; short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
struct oF2_ushort { char p[0xF2]; unsigned short v; };
int eyecatch_finish(void);
int hit_get_capsule_entry(int, int, int);
int hit_get_corner_box_entry(int, int, int, int);
int game_is_battle_active(void);
int obj_part_set_model(int, int, int);
int pl_set_jump_to_opponent(int, float, float);
int pl_valgas_steer_by_stick(int);
int pl_valgas_attack_type1(int);
int pl_valgas_attack_type2(int);
int pl_valgas_attack_type3(int);
int pl_valgas_attack_type4(int);
int pl_valgas_attack_type5_phase0(int);
int pl_valgas_attack_type5_phase4(int);
int pl_valgas_attack_type6(int);
int pl_valgas_attack_type7(int, int, int, int);
int pl_valgas_attack_type8(int);
int pl_set_run_velocity(int);
int pl_run_attack_steer(int);
int testmode_start_noop_stub(void);
int pdVibSetStopTime(int, int, int, int);
int pdVibStart(int, int, int);
int kmi_set_texture_render_format(int);
int kmiFlipVertexBuffer(int);
int kmiDiscardRenderPipeline(void);
int kmiWaitVlank(void);
int kmChangeDisplayFilterMode(int, int, int, int);
int kmSetPixelClipping(int, int, int, int);
int kmtex_CheckTextureFormat(int, int, int, int);
int kmiMemCopy4(int, int, int);
int kmiFatalErrorEntry(int, int, int, int);
int kmiTXalloc(int, int);
int kmiVQalloc(int);
int kmiFBfree(int);
int kmiVQFBfree(int);
int kmi_fb_check_range_free(int, int, int);
int kmiQueryFinishDMA(int);
int kmiResetBoard(void);
int kmi_dispatch_callback(int);
extern int _builtin_get_imask(void);
extern void _builtin_prefetch(void *);
extern void _builtin_set_imask(int);
int bgm_stop_all(void);
int cam_set_shake_ramp(int, int);
int dbg_printf(int, int, int, int, int);
int dbg_set_cursor_cell(int, int);
int fx_spawn_rouge_sparks(int, int, int, int, float);
int fx_spawn_valgas_spark_sequence(int, int);
int fx_spawn_joint_marker(int);
int fx_spawn_15(int, int);
int fx_spawn_on_player_part(int, int, int, int, int, int, int, int);
int fx_spawn_trail_chain(int, int);
int game_reset_objects(void);
int gdFsWaitCompleteReq(int);
int gfx_set_background_color(int, int, int);
int hit_offset_point_by_owner(int, int, int);
int kdDevGetFD(int, int);
int kmiReadRegister(int);
int kmiReqRestOfDMA(int);
int kmiStartRenderTextureEntry(int);
int kmiWriteRegister(int, int);
int math_atan_angle16(float);
float math_signed_sqrt(float);
int nlSetViewport(float, float, float, float);
int obj_create(int, int, int, int);
int obj_place_linked_ahead(int, int, float);
int obj_set_owner_hit_record(int, int);
int obj_set_record(int, int);
int pdVibMxStop(int);
int pl_angle_to_opponent(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_apply_velocity(int);
int pl_change_state(int, int, int);
int pl_end_action_choose_state(int, int, int, int, int, int, int, int, int, int, int, int);
int pl_get_held_item_class(int, int, int);
int pl_get_hit_count_of_opponent(int);
int pl_landed(int);
int pl_mash_reduce_counter(int, int);
int pl_start_hit_freeze(int);
int pl_start_motion(int, int, int);
int pl_start_motion_owner(int, int, int);
int pl_step_motion(int);
int snd_send_command(int);
extern int testmode_main();
int thunk_math_mat_get_translate(int, int);
int kmRenderTexture(int a4);
int dbg_vibration_test_screen(void);
int pl_rouge_move_update_trail_fx(int a4, int a5);
int pl_rouge_move_update_part_fx(int a4);
int pl_wangtang_aimed_shot_first(int a4);
int pl_wangtang_aimed_shot_second(int a4);
int kmfSetVirticalFilterMode(int a4);
int stage_gimmick_spawn_hazard_sprite(int a4);
int hit_test_corner_boxes_unused(int a4, int a5, int a6, int a7);
int fx_spawn_player_fan_piece(int a4, int a5);
int pl_jack_stretch_combo_switch_to_a(int a4);
int pl_jack_stretch_combo_switch_to_b(int a4);
int pl_rouge_mode07_phase1(int a4);
int kmCreateCombinedTextureSurface(int a4, int a5, int a6, int a7, int a8);
int pl_rouge_mode07_phase2(int a4);
int snd_midi_set_port_param(int a4, int a5, int a6);
int hit_test_corner_box_capsule_unused(int a4, int a5, int a6, int a7);
void gdFsMovePickup(int a4, int a5, int a6, int a7);
int pl_wangtang_dash_punch_run(int a4, float f4);
int kmResetPointer(void);
int pl_jack_stretch_combo_retract_b(int a4);
int pl_jack_stretch_combo_retract_a(int a4);
int pl_rouge_special_id1_phase0(int a4);
int pl_valgas_attack_type5_phase2(int a4);
int pl_jack_stretch_combo_retract_last(int a4);
int kmi_fb_find_common_free_offset(int a4);
int pl_rouge_special_id1_phase1(int a4);
int pl_rouge_mode07_phase0(int a4);
int attract_unused_screen_wait(void);
int kmStopDisplayFrameBuffer(void);
int ai_calc_relative_angle_to_opponent(int a4);
int pl_valgas_attack_type5_phase1(int a4);
int gfx_update_display_flags(int a4, int a5, int a6, int a7);
int pl_wangtang_aimed_shot_start(int a4);
int pl_valgas_attack_dispatch(int a4, int a5, int a6, int a7);
int attract_unused_screen_start(void);
int kmSetCheapShadowMode(int a4);
int kdDevGetSIPInfo(int a4, int a5);
int pl_hitreact_10_phase1(int a4);
int pl_jack_stretch_combo_land(int a4);
int pl_hitreact_10_phase0(int a4);
int kmChangeContextPaletteBank(int a4, int a5, int a6);
int pl_jack_stretch_combo_hold_a(int a4);
int pl_jack_stretch_combo_hold_last(int a4);
int pl_jack_stretch_combo_hold_b(int a4);
int pl_valgas_attack_type5(int a4);
int pl_has_item_action_copy(int a4, int a5, int a6);
int pl_valgas_attack_type5_phase3(int a4);
int testmode_scene_update(int a4, int a5, int a6, int a7);
int kmQueryFinishLastTextureDMA(void);
int pl_rouge_mode07_update(int a4);

int kmRenderTexture(int a4)
{
    int stk[14];

    register int R5;
    register int R6;
    register int R7;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_6 = a4;
    v0_0 = kmi_set_texture_render_format(v0_6);
    v0_1 = (0xC0F9872);
    v0_1 = (v0_6);
    v0_4 = (v0_0);
    v0_2 = (0xC346FF4);
    if ((v0_0 == 0)) goto L_C0F6E74;
    kmiFlipVertexBuffer((*(int *)((v0_2 + 0x0))));
    v0_0 = (v0_4);
    L_C0F7684:;
    return v0_0;
    L_C0F6E74:;
    (((struct o0_uint *)0xC803CEC)->v) = ((unsigned int)((unsigned int)((unsigned int)(((*(int *)((v0_1 + 0xC))) << 2) << 2) >> 2) >> 2) >> 2);
    (((struct o4_uint *)0xC803CEC)->v) = ((*(int *)((v0_1 + 0x1C))) | 0x1000000);
    v0_4 = (((struct o18_int *)0xC8172FC)->v);
    *(unsigned int *)(((int)stk + 16)) = (v0_4 & 0x1);
    *(unsigned int *)(((int)stk + 0)) = (v0_4 << 2);
    *(unsigned int *)(((int)stk + 12)) = ((v0_4 << 2) + 0xC817338);
    *(unsigned int *)(((int)stk + 4)) = (0xC817388 + (*(int *)(((int)stk + 0))));
    v0_0 = (0x0);
    v0_3 = (0x1);
    v0_4 = (v0_4);
    v0_5 = (0xC803CE8);
    if (!((((((struct o0_int *)0xC8172FC)->v)) == 0))) goto L_C0F6F80;
    v0_7 = (0xC817328);
    *(unsigned int *)((v0_7 + 0x0)) = v0_0;
    *(unsigned int *)(((int)stk + 8)) = v0_0;
    if ((((((struct o4_int *)0xC8171C8)->v)) == 0)) goto L_C0F6F48;
    goto L_C0F6EC8;
    L_C0F6F80:;
    *(unsigned int *)(((*(int *)(((int)stk + 0))) + 0xC817338)) = (*(int *)((((((struct o0_int *)0xC803DF0)->v)) + 0x0)));
    v0_7 = *(int *)(((int)stk + 0));
    *(unsigned int *)((v0_7 + 0xC817348)) = (*(int *)((((((struct o0_int *)0xC803DF0)->v)) + 0x4)));
    *(unsigned int *)((v0_7 + 0xC817358)) = (*(int *)((((((struct o0_int *)0xC803DF0)->v)) + 0x8)));
    *(unsigned int *)((v0_7 + 0xC817368)) = (*(int *)((((((struct o0_int *)0xC803DF0)->v)) + 0xC)));
    *(unsigned int *)((v0_7 + 0xC817378)) = (*(int *)((((((struct o0_int *)0xC803DF0)->v)) + 0x10)));
    *(unsigned int *)(((int)stk + 0)) = v0_0;
    v0_6 = (0xC803DF0);
    R5 = (v0_7);
    L_C0F6FB0:;
    v0_8 = *(int *)((((*(int *)(((int)stk + 0))) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    v0_9 = *(int *)(((*(int *)(((int)stk + 12))) + 0x0));
    v0_7 = ((v0_8 - v0_9));
    v0_6 = ((*(int *)(((int)stk + 4))));
    if (((int)(v0_8 - v0_9) >= 0)) goto L_C0F6FC8;
    v0_7 = ((v0_7 + 0x3));
    L_C0F6FC8:;
    *(unsigned int *)((v0_6 + 0x0)) = (((v0_7 >> 1) >> 1) << 2);
    if ((((((struct o0_int *)0xC8172FC)->v)) == 0)) goto L_C0F6FE2;
    if (((*(int *)(((int)stk + 0))) == (*(int *)0xC8173DC))) goto L_C0F7024;
    L_C0F6FE2:;
    if (((((int)v0_3 << (int)(*(int *)(((int)stk + 0)))) & (*(int *)0xC817420)) == 0)) goto L_C0F7024;
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (v0_6 << 2);
    kmiMemCopy4((*(int *)(((v0_6 << 2) + ((((struct o4_int *)0xC803DF0)->v))))), 0xC15A9D8, 0x4);
    v0_6 = *(int *)(((int)stk + 8));
    v0_7 = (((struct o4_int *)0xC803DF0)->v);
    *(unsigned int *)((v0_7 + v0_6)) = ((*(int *)((v0_7 + v0_6))) + 0x20);
    if (((unsigned int)(*(int *)(((*(int *)(((int)stk + 4))) + 0x0))) <= (unsigned int)(*(int *)(((*(int *)(((int)stk + 8))) + 0xC81747C))))) goto L_C0F7024;
    kmiFatalErrorEntry(0x2, R5, R6, R7);
    L_C0F7024:;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x10);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x10);
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_6 + 0x1);
    v0_8 = *(int *)((((v0_6 + 0x1) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    v0_9 = *(int *)(((*(int *)(((int)stk + 12))) + 0x0));
    v0_7 = ((v0_8 - v0_9));
    v0_6 = ((*(int *)(((int)stk + 4))));
    if (((int)(v0_8 - v0_9) >= 0)) goto L_C0F704C;
    v0_7 = ((v0_7 + 0x3));
    L_C0F704C:;
    *(unsigned int *)((v0_6 + 0x0)) = (((v0_7 >> 1) >> 1) << 2);
    if ((((((struct o0_int *)0xC8172FC)->v)) == 0)) goto L_C0F7066;
    if (((*(int *)(((int)stk + 0))) == (*(int *)0xC8173DC))) goto L_C0F70A8;
    L_C0F7066:;
    if (((((int)v0_3 << (int)(*(int *)(((int)stk + 0)))) & (*(int *)0xC817420)) == 0)) goto L_C0F70A8;
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (v0_6 << 2);
    kmiMemCopy4((*(int *)(((v0_6 << 2) + ((((struct o4_int *)0xC803DF0)->v))))), 0xC15A9D8, 0x4);
    v0_6 = *(int *)(((int)stk + 8));
    v0_7 = (((struct o4_int *)0xC803DF0)->v);
    *(unsigned int *)((v0_7 + v0_6)) = ((*(int *)((v0_7 + v0_6))) + 0x20);
    if (((unsigned int)(*(int *)(((*(int *)(((int)stk + 4))) + 0x0))) <= (unsigned int)(*(int *)(((*(int *)(((int)stk + 8))) + 0xC81747C))))) goto L_C0F70A8;
    kmiFatalErrorEntry(0x2, R5, R6, R7);
    L_C0F70A8:;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x10);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x10);
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_6 + 0x1);
    v0_8 = *(int *)((((v0_6 + 0x1) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    v0_9 = *(int *)(((*(int *)(((int)stk + 12))) + 0x0));
    v0_7 = ((v0_8 - v0_9));
    v0_6 = ((*(int *)(((int)stk + 4))));
    if (((int)(v0_8 - v0_9) >= 0)) goto L_C0F70D0;
    v0_7 = ((v0_7 + 0x3));
    L_C0F70D0:;
    *(unsigned int *)((v0_6 + 0x0)) = (((v0_7 >> 1) >> 1) << 2);
    if ((((((struct o0_int *)0xC8172FC)->v)) == 0)) goto L_C0F70EA;
    if (((*(int *)(((int)stk + 0))) == (*(int *)0xC8173DC))) goto L_C0F712C;
    L_C0F70EA:;
    if (((((int)v0_3 << (int)(*(int *)(((int)stk + 0)))) & (*(int *)0xC817420)) == 0)) goto L_C0F712C;
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (v0_6 << 2);
    kmiMemCopy4((*(int *)(((v0_6 << 2) + ((((struct o4_int *)0xC803DF0)->v))))), 0xC15A9D8, 0x4);
    v0_6 = *(int *)(((int)stk + 8));
    v0_7 = (((struct o4_int *)0xC803DF0)->v);
    *(unsigned int *)((v0_7 + v0_6)) = ((*(int *)((v0_7 + v0_6))) + 0x20);
    if (((unsigned int)(*(int *)(((*(int *)(((int)stk + 4))) + 0x0))) <= (unsigned int)(*(int *)(((*(int *)(((int)stk + 8))) + 0xC81747C))))) goto L_C0F712C;
    kmiFatalErrorEntry(0x2, R5, R6, R7);
    L_C0F712C:;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x10);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x10);
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_6 + 0x1);
    v0_8 = *(int *)((((v0_6 + 0x1) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    v0_9 = *(int *)(((*(int *)(((int)stk + 12))) + 0x0));
    v0_7 = ((v0_8 - v0_9));
    v0_6 = ((*(int *)(((int)stk + 4))));
    if (((int)(v0_8 - v0_9) >= 0)) goto L_C0F7154;
    v0_7 = ((v0_7 + 0x3));
    L_C0F7154:;
    *(unsigned int *)((v0_6 + 0x0)) = (((v0_7 >> 1) >> 1) << 2);
    if ((((((struct o0_int *)0xC8172FC)->v)) == 0)) goto L_C0F716E;
    if (((*(int *)(((int)stk + 0))) == (*(int *)0xC8173DC))) goto L_C0F71B0;
    L_C0F716E:;
    if (((((int)v0_3 << (int)(*(int *)(((int)stk + 0)))) & (*(int *)0xC817420)) == 0)) goto L_C0F71B0;
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (v0_6 << 2);
    kmiMemCopy4((*(int *)(((v0_6 << 2) + ((((struct o4_int *)0xC803DF0)->v))))), 0xC15A9D8, 0x4);
    v0_6 = *(int *)(((int)stk + 8));
    v0_7 = (((struct o4_int *)0xC803DF0)->v);
    *(unsigned int *)((v0_7 + v0_6)) = ((*(int *)((v0_7 + v0_6))) + 0x20);
    if (((unsigned int)(*(int *)(((*(int *)(((int)stk + 4))) + 0x0))) <= (unsigned int)(*(int *)(((*(int *)(((int)stk + 8))) + 0xC81747C))))) goto L_C0F71B0;
    kmiFatalErrorEntry(0x2, R5, R6, R7);
    L_C0F71B0:;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x10);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x10);
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_6 + 0x1);
    if (((unsigned int)(v0_6 + 0x1) >= (unsigned int)v0_3)) goto L_C0F71CA;
    goto L_C0F6FB0;
    L_C0F71CA:;
    if (((unsigned int)(*(int *)(((int)stk + 0))) < (unsigned int)0x5)) goto L_C0F71D6;
    L_C0F72AC:;
    *(unsigned int *)(((int)stk + 20)) = (*(int *)0xC817174);
    (((struct o2C_uint *)0xC8172FC)->v) = v0_0;
    *(unsigned int *)(((int)stk + 4)) = v0_0;
    if ((((((struct o0_int *)0xC8171C8)->v)) == 0)) goto L_C0F72E0;
    L_C0F72C0:;
    v0_6 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(((((struct o0_int *)0xC817228)->v))))(((((struct o4_int *)0xC817228)->v)), R5, R6, R7, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    if (((unsigned int)((((struct o2C_int *)0xC8172FC)->v)) <= (unsigned int)((((struct o1C_int *)0xC8171C8)->v)))) goto L_C0F72D8;
    *(unsigned int *)(((int)stk + 4)) = v0_3;
    L_C0F72E0:;
    if (((*(int *)(((int)stk + 4))) == 0)) goto L_C0F7340;
    (((struct o4_uint *)0xC8171C8)->v) = v0_0;
    L_C0F72EA:;
    kmiFlipVertexBuffer((*(int *)((v0_2 + 0x0))));
    v0_0 = (0xFFFFFFFF);
    goto L_C0F7684;
    L_C0F7340:;
    (((struct o34_uint *)0xC8172FC)->v) = v0_3;
    (((struct o4_uint *)0xC8171C8)->v) = v0_3;
    *(unsigned int *)(((int)stk + 8)) = ((((*(int *)(((int)stk + 16))) << 2) << 2) << 1);
    if ((((((struct o0_int *)0xC8172FC)->v)) != 0)) goto L_C0F73C2;
    kmiWriteRegister(0x8, 0x1);
    kmiWriteRegister(0x8, 0x0);
    kmiWriteRegister(0x124, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0xC))));
    kmiWriteRegister(0x12C, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0x10))));
    kmiWriteRegister(0x128, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0x18))));
    kmiWriteRegister(0x130, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0x1C))));
    kmiWriteRegister(0x164, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0x14))));
    kmiWriteRegister(0x144, 0x80000000);
    kmiReadRegister(0x144);
    L_C0F73C2:;
    (((struct o2C_uint *)0xC8172FC)->v) = v0_0;
    *(unsigned int *)(((int)stk + 16)) = v0_0;
    if ((((((struct o0_int *)0xC8171C8)->v)) == 0)) goto L_C0F73F0;
    L_C0F73D0:;
    v0_6 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(((((struct o0_int *)0xC817228)->v))))(((((struct o4_int *)0xC817228)->v)), R5, R6, R7, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    if (((unsigned int)((((struct o2C_int *)0xC8172FC)->v)) <= (unsigned int)((((struct o1C_int *)0xC8171C8)->v)))) goto L_C0F73E8;
    *(unsigned int *)(((int)stk + 16)) = v0_3;
    L_C0F73F0:;
    if (((*(int *)(((int)stk + 16))) == 0)) goto L_C0F7460;
    (((struct o34_uint *)0xC8172FC)->v) = v0_0;
    kmiFlipVertexBuffer((*(int *)((v0_2 + 0x0))));
    v0_0 = (0xFFFFFFFE);
    goto L_C0F7684;
    L_C0F7460:;
    (((struct o20_uint *)0xC8172FC)->v) = v0_4;
    (((struct o24_uint *)0xC8172FC)->v) = (*(int *)0xC817420);
    (((struct o28_uint *)0xC8172FC)->v) = v0_0;
    if ((((((struct o0_int *)0xC8172FC)->v)) != 0)) goto L_C0F747E;
    v0_6 = (0xFF);
    L_C0F74AC:;
    kmiReqRestOfDMA(v0_6);
    *(unsigned int *)(((int)stk + 0)) = ((((struct o0_int *)0xC81726C)->v));
    *(unsigned int *)(((int)stk + 12)) = ((((struct o4_int *)0xC81726C)->v));
    v0_4 = *(int *)((v0_1 + 0x10));
    *(unsigned int *)(((int)stk + 16)) = v0_4;
    R6 = ((*(int *)((v0_1 + 0xC))));
    if (((unsigned int)v0_4 <= (unsigned int)((((struct o4_int *)0xC817008)->v)))) goto L_C0F74D4;
    R7 = (((((struct o4_int *)0xC817008)->v)));
    L_C0F74D6:;
    *(unsigned int *)(((int)stk + 4)) = R6;
    R5 = (0x0);
    if (((unsigned int)R6 <= (unsigned int)((((struct o0_int *)0xC817008)->v)))) goto L_C0F7560;
    R6 = (((((struct o0_int *)0xC817008)->v)));
    L_C0F7562:;
    kmSetPixelClipping(R5, R5, R6, R7);
    *(unsigned int *)((v0_5 + 0xC)) = ((((struct o0_int *)0xC81726C)->v));
    *(unsigned int *)((v0_5 + 0x10)) = ((((struct o4_int *)0xC81726C)->v));
    (((struct o0_uint *)0xC81726C)->v) = (*(int *)(((int)stk + 0)));
    (((struct o4_uint *)0xC81726C)->v) = (*(int *)(((int)stk + 12)));
    kmiStartRenderTextureEntry(0xC803CE8);
    *(unsigned int *)0xC817174 = (*(int *)(((int)stk + 20)));
    kmiFlipVertexBuffer((*(int *)((v0_2 + 0x0))));
    if (!((((((struct o0_int *)0xC8172FC)->v)) == 1))) goto L_C0F767A;
    (((struct o2C_uint *)0xC8172FC)->v) = v0_0;
    v0_4 = (v0_0);
    if ((((((struct o0_int *)0xC8171C8)->v)) == 0)) goto L_C0F75CC;
    goto L_C0F75AC;
    L_C0F767A:;
    *(unsigned int *)0xC346FF8 = v0_0;
    (((struct o14_uint *)0xC817228)->v) = ((int)stk + 0);
    v0_0 = (0x0);
    goto L_C0F7684;
    L_C0F75AC:;
    v0_1 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(((((struct o0_int *)0xC817228)->v))))(((((struct o4_int *)0xC817228)->v)), R5, R6, R7, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    if (((unsigned int)((((struct o2C_int *)0xC8172FC)->v)) <= (unsigned int)((((struct o1C_int *)0xC8171C8)->v)))) goto L_C0F75C4;
    v0_4 = (v0_3);
    L_C0F75CC:;
    if ((v0_4 == 0)) goto L_C0F7620;
    (((struct o34_uint *)0xC8172FC)->v) = v0_0;
    v0_0 = (0xFFFFFFFD);
    goto L_C0F7684;
    L_C0F7620:;
    kmiWriteRegister(0x8, 0x1);
    kmiWriteRegister(0x8, 0x0);
    kmiWriteRegister(0x124, (*(int *)(((0xC817424 + (*(int *)(((int)stk + 8)))) + 0xC))));
    v0_1 = *(int *)(((int)stk + 8));
    kmiWriteRegister(0x12C, (*(int *)((v0_1 + 0xC817434))));
    kmiWriteRegister(0x128, (*(int *)((v0_1 + 0xC81743C))));
    kmiWriteRegister(0x130, (*(int *)((v0_1 + 0xC817440))));
    kmiWriteRegister(0x164, (*(int *)((v0_1 + 0xC817438))));
    kmiWriteRegister(0x144, 0x80000000);
    kmiReadRegister(0x144);
    v0_4 = (v0_1);
    goto L_C0F767A;
    L_C0F75C4:;
    if ((((((struct o0_int *)0xC8171C8)->v)) != 0)) goto L_C0F75AC;
    goto L_C0F75CC;
    L_C0F7560:;
    R6 = ((*(int *)(((int)stk + 4))));
    goto L_C0F7562;
    L_C0F74D4:;
    R7 = ((*(int *)(((int)stk + 16))));
    goto L_C0F74D6;
    L_C0F747E:;
    (((struct o0_uint *)0xFF000038)->v) = 0x10;
    (((struct o4_uint *)0xFF000038)->v) = 0x10;
    v0_4 = *(int *)((((*(int *)0xC8173DC) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    kmiMemCopy4(((v0_4 & 0x3FFFFFF) | 0xE0000000), 0xC15A9D8, 0x4);
    _builtin_prefetch((void *)((v0_4 & 0x3FFFFFF) | 0xE0000000));
    v0_4 = (((v0_4 & 0x3FFFFFF) | 0xE0000000));
    v0_6 = ((*(int *)0xC8173DC));
    goto L_C0F74AC;
    L_C0F73E8:;
    if ((((((struct o0_int *)0xC8171C8)->v)) != 0)) goto L_C0F73D0;
    goto L_C0F73F0;
    L_C0F72D8:;
    if ((((((struct o0_int *)0xC8171C8)->v)) != 0)) goto L_C0F72C0;
    goto L_C0F72E0;
    L_C0F71D6:;
    v0_8 = *(int *)((((*(int *)(((int)stk + 0))) << 2) + ((((struct o4_int *)0xC803DF0)->v))));
    v0_9 = *(int *)(((*(int *)(((int)stk + 12))) + 0x0));
    v0_7 = ((v0_8 - v0_9));
    v0_6 = ((*(int *)(((int)stk + 4))));
    if (((int)(v0_8 - v0_9) >= 0)) goto L_C0F71EE;
    v0_7 = ((v0_7 + 0x3));
    L_C0F71EE:;
    *(unsigned int *)((v0_6 + 0x0)) = (((v0_7 >> 1) >> 1) << 2);
    if ((((((struct o0_int *)0xC8172FC)->v)) == 0)) goto L_C0F7208;
    if (((*(int *)(((int)stk + 0))) == (*(int *)0xC8173DC))) goto L_C0F7294;
    L_C0F7208:;
    if (((((int)v0_3 << (int)(*(int *)(((int)stk + 0)))) & (*(int *)0xC817420)) == 0)) goto L_C0F7294;
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 8)) = (v0_6 << 2);
    kmiMemCopy4((*(int *)(((v0_6 << 2) + ((((struct o4_int *)0xC803DF0)->v))))), 0xC15A9D8, 0x4);
    v0_6 = *(int *)(((int)stk + 8));
    v0_7 = (((struct o4_int *)0xC803DF0)->v);
    *(unsigned int *)((v0_7 + v0_6)) = ((*(int *)((v0_7 + v0_6))) + 0x20);
    if (((unsigned int)(*(int *)(((*(int *)(((int)stk + 4))) + 0x0))) <= (unsigned int)(*(int *)(((*(int *)(((int)stk + 8))) + 0xC81747C))))) goto L_C0F7294;
    kmiFatalErrorEntry(0x2, R5, R6, R7);
    L_C0F7294:;
    *(unsigned int *)(((int)stk + 4)) = ((*(int *)(((int)stk + 4))) + 0x10);
    *(unsigned int *)(((int)stk + 12)) = ((*(int *)(((int)stk + 12))) + 0x10);
    v0_6 = *(int *)(((int)stk + 0));
    *(unsigned int *)(((int)stk + 0)) = (v0_6 + 0x1);
    if (((unsigned int)(v0_6 + 0x1) < (unsigned int)0x5)) goto L_C0F71D6;
    goto L_C0F72AC;
    L_C0F6EC8:;
    v0_6 = ((int (*)(int, int, int, int, int, int, int, int, int, int, int))(((((struct o0_int *)0xC817228)->v))))(((((struct o4_int *)0xC817228)->v)), R5, R6, R7, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24));
    if (((unsigned int)((((struct o2C_int *)0xC8172FC)->v)) <= (unsigned int)((((struct o20_int *)0xC8171C8)->v)))) goto L_C0F6F40;
    *(unsigned int *)(((int)stk + 8)) = v0_3;
    L_C0F6F48:;
    if (((*(int *)(((int)stk + 8))) == 0)) goto L_C0F6F80;
    (((struct o34_uint *)0xC8172FC)->v) = v0_0;
    (((struct o4_uint *)0xC8171C8)->v) = v0_0;
    goto L_C0F72EA;
    L_C0F6F40:;
    if ((((((struct o4_int *)0xC8171C8)->v)) != 0)) goto L_C0F6EC8;
    goto L_C0F6F48;
}

int dbg_vibration_test_screen(void)
{
    int stk[12];
    register int t3;
    register int t4;
    register int t6;
    register int t7;
    register int t9;
    register int t10;
    register int t12;
    register int t13;
    register int t14;
    register int t16;
    register int t20;
    register int t24;
    register int t70;
    register int t99;
    register int t101;

    *(unsigned char *)(((int)stk + 36)) = (*(signed char *)0xC1509E6);
    *(unsigned char *)(((int)stk + 32)) = (*(signed char *)0xC1509E7);
    dbg_set_cursor_cell(0x14, 0x14);
    t3 = *(signed char *)0xC439E90;
    *(int *)((int)stk + 28) = (unsigned char)t3;
    *(int *)((int)stk + 24) = 0xC1509E8;
    t4 = ((int (*)(int, int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC1509E8, (unsigned char)t3);
    dbg_set_cursor_cell(0x14, 0x15);
    t6 = *(signed char *)0xC439E91;
    *(int *)((int)stk + 20) = (unsigned char)t6;
    *(int *)((int)stk + 16) = 0xC1509F4;
    t7 = ((int (*)(int, int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC1509F4, (unsigned char)t6);
    dbg_set_cursor_cell(0x14, 0x16);
    t9 = *(signed char *)0xC439E92;
    *(int *)((int)stk + 12) = (unsigned char)t9;
    *(int *)((int)stk + 8) = 0xC150A00;
    t10 = ((int (*)(int, int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC150A00, (unsigned char)t9);
    dbg_set_cursor_cell(0x14, 0x17);
    t12 = *(signed char *)0xC439E94;
    *(int *)((int)stk + 4) = (unsigned char)t12;
    *(int *)((int)stk + 0) = 0xC150A0C;
    t13 = ((int (*)(int, int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC150A0C, (unsigned char)t12);
    t14 = *(signed char *)0xC439E93;
    if ((unsigned char)t14 != 0) {
        if ((unsigned char)t14 != 1) {
            if ((unsigned char)t14 != 2) {
            } else {
                dbg_set_cursor_cell(0x14, 0x18);
                *(int *)((int)stk + 28) = 0xC150A30;
                t16 = ((int (*)(int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC150A30);
            }
        } else {
            dbg_set_cursor_cell(0x14, 0x18);
            *(int *)((int)stk + 28) = 0xC150A24;
            t20 = ((int (*)(int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC150A24);
        }
    } else {
        dbg_set_cursor_cell(0x14, 0x18);
        *(int *)((int)stk + 28) = 0xC150A18;
        t24 = ((int (*)(int, int, int, int, int))(dbg_printf))(0x0, 0x0, 0x0, 0x0, 0xC150A18);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x10) != 0) {
        (((struct o0_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E90) + 0x1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x20) != 0) {
        (((struct o0_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E90) - 1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 64) != 0) {
        (((struct o1_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E91) + 0x1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x80) != 0) {
        (((struct o1_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E91) - 1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x20000) != 0) {
        (((struct o2_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E92) + 0x1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x10000) != 0) {
        (((struct o2_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E92) - 1);
    }
    if ((0x10 & ((((struct o0_int *)0xC7F31F8)->v))) != 0) {
        (((struct o4_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E94) + 0x1);
    }
    if ((0x20 & ((((struct o0_int *)0xC7F31F8)->v))) != 0) {
        (((struct o4_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E94) - 1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x2) != 0) {
        (((struct o3_uchar *)0xC439E90)->v) = ((*(signed char *)0xC439E93) + 0x1);
        if ((int)(unsigned char)(*(signed char *)0xC439E93) > (int)0x2) {
            (((struct o3_uchar *)0xC439E90)->v) = 0x0;
        }
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x400) != 0) {
        *(unsigned char *)(((int)stk + 40)) = 0x1;
        t70 = *(signed char *)0xC439E93;
        if ((unsigned char)t70 != 0) {
            if ((unsigned char)t70 != 1) {
                if ((unsigned char)t70 != 2) {
                } else {
                    *(unsigned char *)(((int)stk + 41)) = 0x80;
                }
            } else {
                *(unsigned char *)(((int)stk + 41)) = 0x8;
            }
        } else {
            *(unsigned char *)(((int)stk + 41)) = 0x1;
        }
        *(unsigned char *)(((int)stk + 42)) = (*(signed char *)0xC439E90);
        *(unsigned char *)(((int)stk + 43)) = (*(signed char *)0xC439E91);
        *(unsigned char *)(((int)stk + 44)) = (*(signed char *)0xC439E94);
        *(unsigned char *)((((int)stk + 32) + 0x0)) = (*(signed char *)0xC439E92);
        pdVibStart(0x2, (((int)stk + 32) + 0x8), 0x1);
    }
    if ((((((struct o24_int *)0xC7F31F8)->v)) & 0x200) != 0) {
        *(unsigned char *)((((int)stk + 32) + 0x0)) = (*(signed char *)0xC439E92);
        pdVibSetStopTime(0x2, (((int)stk + 32) + 0x4), ((int)stk + 32), 0x1);
    }
    t99 = (((struct o24_int *)0xC7F31F8)->v);
    t101 = t99;
    if ((t99 & 4) != 0) {
        t101 = (pdVibMxStop(0x2));
    }
    return t101;
}

int pl_rouge_move_update_trail_fx(int a4, int a5)
{
    int stk[9];
    register int t3;
    register int t4;
    register int t7;
    register int t16;
    register float u19;
    register float u21;
    register int t47;
    register int t48;
    register int t51;
    register int t60;
    register float u62;
    register float u65;
    register int t93;
    int t6;
    int t50;

    (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) + 0x1);
    if ((*(int *)((((short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38) + 0xC150230) + 0x0))) != 0) {
        t3 = (((struct oEC_short *)(a4))->v);
        t4 = (((struct oEE_short *)(a4))->v);
        if (((int)(*(int *)((((short)((short)t3 * (short)0x38) + 0xC150230) + 0x0))) <= (int)t4) && (t6 = *(int *)((((short)((short)t3 * (short)0x38) + 0xC150230) + 0x4)), (int)t6 >= (int)t4)) {
            t7 = *(signed char *)((a4 + 0x3));
            *(unsigned int *)(((int)stk + 0)) = ((unsigned short)((unsigned short)t7 * (unsigned short)0x72D0) + 0xC7E40C4);
            thunk_math_mat_get_translate((((((unsigned short)((unsigned short)t7 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) + (short)((short)(*(signed char *)((((unsigned short)((unsigned short)t7 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x71F1))) * (short)0xDC0)) + (short)((short)(*(int *)(((0xC150230 + (short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38)) + 0x8))) * (short)0xB0)), (((int)stk + 0) + 0x4));
            if (((int)((int)((((struct oEE_short *)(a4))->v)) % (int)(*(int *)((((short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38) + 0xC150230) + 0xC))))) == 0) {
                t16 = (((struct oEC_short *)(a4))->v);
                u19 = (((struct o18_float *)((0xC150230 + (short)((short)t16 * (short)0x38))))->v);
                u21 = ((((struct o14_float *)((0xC150230 + (short)((short)t16 * (short)0x38))))->v));
                u21 = u21 + u19 * (float)((((struct oF0_short *)(a4))->v));
                fx_spawn_rouge_sparks(a4, (((int)stk + 0) + 0x4), (*(int *)(((0xC150230 + (short)((short)t16 * (short)0x38)) + 0x10))), 0x2, u21);
                (((struct oF0_ushort *)(a4))->v) = (((((struct oF0_short *)(a4))->v)) + 0x1);
            }
        }
    }
    if ((*(int *)((((short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38) + 0xC150230) + 0x1C))) != 0) {
        t47 = (((struct oEC_short *)(a4))->v);
        t48 = (((struct oEE_short *)(a4))->v);
        if (((int)(*(int *)(((((short)((short)t47 * (short)0x38) + 0xC150230) + 0x1C) + 0x0))) <= (int)t48) && (t50 = *(int *)(((((short)((short)t47 * (short)0x38) + 0xC150230) + 0x1C) + 0x4)), (int)t50 >= (int)t48)) {
            t51 = *(signed char *)((a4 + 0x3));
            *(unsigned int *)(((int)stk + 0)) = ((unsigned short)((unsigned short)t51 * (unsigned short)0x72D0) + 0xC7E40C4);
            thunk_math_mat_get_translate((((((unsigned short)((unsigned short)t51 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) + (short)((short)(*(signed char *)((((unsigned short)((unsigned short)t51 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x71F1))) * (short)0xDC0)) + (short)((short)(*(int *)(((0xC150230 + (short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38)) + 0x24))) * (short)0xB0)), (((int)stk + 0) + 0x4));
            if (((int)((int)((((struct oEE_short *)(a4))->v)) % (int)(*(int *)((((short)((short)((((struct oEC_short *)(a4))->v)) * (short)0x38) + 0xC150230) + 0x28))))) == 0) {
                t60 = (((struct oEC_short *)(a4))->v);
                u62 = (((struct o18_float *)(((0xC150230 + (short)((short)t60 * (short)0x38)) + 0x1C)))->v);
                u65 = ((((struct o14_float *)(((0xC150230 + (short)((short)t60 * (short)0x38)) + 0x1C)))->v));
                u65 = u65 + u62 * (float)((((struct oF0_short *)(a4))->v));
                fx_spawn_rouge_sparks(a4, (((int)stk + 0) + 0x4), (*(int *)((((0xC150230 + (short)((short)t60 * (short)0x38)) + 0x1C) + 0x10))), 0x2, u65);
                (((struct oF0_ushort *)(a4))->v) = (((((struct oF0_short *)(a4))->v)) + 0x1);
            }
        }
    }
    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t93 = 0x71AA;
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        t93 = (pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28)));
    }
    return t93;
}

int pl_rouge_move_update_part_fx(int a4)
{
    int stk[19];
    register int t2;
    register int t8;
    register int t16;
    register int t28;
    register int t33;
    register int t45;
    register int t57;
    register int t69;
    register int t81;
    register int t112;

    { struct mvb19 { char b[19]; }; *(struct mvb19 *)((((int)stk + 16) + 0x28)) = *(struct mvb19 *)(0xC150380); }
    { struct mvb19 { char b[19]; }; *(struct mvb19 *)((((int)stk + 16) + 0x14)) = *(struct mvb19 *)(0xC150393); }
    { struct mvb19 { char b[19]; }; *(struct mvb19 *)(((int)stk + 16)) = *(struct mvb19 *)(0xC1503A6); }
    if ((int)(*(signed char *)(((((int)stk + 16) + 0x28) + (*(signed char *)((a4 + 0x7238)))))) <= 0) {
    } else {
        t2 = (((struct oF0_short *)(a4))->v);
        (((struct oF0_ushort *)(a4))->v) = (t2 + 0x1);
        if ((short)(t2 + 0x1) != (*(signed char *)(((((int)stk + 16) + 0x28) + (*(signed char *)((a4 + 0x7238))))))) {
        } else {
            t8 = *(signed char *)((((int)stk + 16) + (*(signed char *)((a4 + 0x7238)))));
            switch (t8) {
            case 0:
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t81 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t81;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0x8, 0x0, t81, 0x43, 0xC3377E0, 0xC3377EC);
                break;
            case 1:
                *(int *)((int)stk + 12) = 0xC337804;
                *(int *)((int)stk + 8) = 0xC3377F8;
                *(int *)((int)stk + 4) = 0x43;
                t69 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t69;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0xE, 0x0, t69, 0x43, 0xC3377F8, 0xC337804);
                break;
            case 2:
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t57 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t57;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0xC, 0x0, t57, 0x43, 0xC3377E0, 0xC3377EC);
                break;
            case 3:
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t45 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t45;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0x11, 0x0, t45, 0x43, 0xC3377E0, 0xC3377EC);
                break;
            case 4:
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t28 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t28;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0x8, 0x0, t28, 0x43, 0xC3377E0, 0xC3377EC);
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t33 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t33;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0xC, 0x0, t33, 0x43, 0xC3377E0, 0xC3377EC);
                break;
            case 5:
                *(int *)((int)stk + 12) = 0xC337804;
                *(int *)((int)stk + 8) = 0xC3377F8;
                *(int *)((int)stk + 4) = 0x43;
                *(int *)((int)stk + 0) = ((*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238)))))));
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0xE, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12));
                *(int *)((int)stk + 12) = 0xC3377EC;
                *(int *)((int)stk + 8) = 0xC3377E0;
                *(int *)((int)stk + 4) = 0x43;
                t16 = (*(signed char *)(((((int)stk + 16) + 0x14) + (*(signed char *)((a4 + 0x7238))))));
                *(int *)((int)stk + 0) = t16;
                fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0x11, 0x0, t16, 0x43, 0xC3377E0, 0xC3377EC);
                break;
            }
        }
    }
    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t112 = 0x71AA;
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        t112 = (pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 16), *(int *)((int)stk + 16 + 4), *(int *)((int)stk + 16 + 8), *(int *)((int)stk + 16 + 12), *(int *)((int)stk + 16 + 16), *(int *)((int)stk + 16 + 20), *(int *)((int)stk + 16 + 24), *(int *)((int)stk + 16 + 28)));
    }
    return t112;
}

int pl_wangtang_aimed_shot_first(int a4)
{
    int stk[5];
    register int t0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;
    register float u5;
    register float u6;
    register float u7;
    register float u9;
    register float u11;
    register int t13;
    register int t15;
    register float u17;
    register float t18;
    register int t19;
    register int t21;
    register int t32;
    register int t36;
    register int t53;
    register int t46;
    int t37;

    t0 = *(int *)((a4 + 0x1C));
    u1 = (((struct o20_float *)(a4))->v);
    u2 = (((struct o20_float *)(t0))->v);
    u3 = (((struct o24_float *)(t0))->v);
    u4 = (((struct o24_float *)(a4))->v);
    u5 = (((struct o28_float *)(t0))->v);
    u6 = (((struct o28_float *)(a4))->v);
    u7 = (u2 - u1);
    if ((u2 - u1) == 0.0f) {
        u7 = 9.99999997e-07f;
    }
    u9 = (u3 - u4);
    if ((u3 - u4) == 0.0f) {
        u9 = 9.99999997e-07f;
    }
    u11 = (u5 - u6);
    if ((u5 - u6) == 0.0f) {
        u11 = 9.99999997e-07f;
    }
    t13 = math_atan_angle16(((-u11) / u7));
    t15 = t13;
    if (0.0f > u7) {
        t15 = (t13 + 0x8000);
    }
    u17 = (u11 * u11);
    u17 = u17 + u7 * u7;
    *(unsigned int *)((a4 + 0x30)) = (unsigned short)(t15 + 0x4000);
    t18 = math_signed_sqrt(u17);
    t19 = math_atan_angle16(((-t18) / u9));
    t21 = t19;
    if (0.0f > u9) {
        t21 = (t19 + 0x8000);
    }
    *(unsigned int *)((a4 + 0x2C)) = (-(unsigned short)(t21 + 0x4000));
    (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) + 0x1);
    if (((((struct oEC_short *)(a4))->v)) == 14) {
        fx_spawn_15(a4, 0x0);
    }
    t32 = pl_step_motion(a4);
    if ((signed char)t32 != 0) {
        pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28));
    }
    t36 = (((struct oEC_short *)(a4))->v);
    if (((int)t36 >= (int)0x2) && (((int)t36 <= (int)0x16) && (t37 = (((struct o2E4_int *)(a4))->v), (t37 & 0x400) != 0))) {
        (((struct oEE_ushort *)(a4))->v) = 0x1;
    }
    t53 = 0xEC;
    if ((int)((((struct oEC_short *)(a4))->v)) >= (int)0x14) {
        t53 = 0xEE;
        if (((((struct oEE_short *)(a4))->v)) != 0) {
            pl_start_motion(a4, 0x1, 0x61);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            (((struct oEC_ushort *)(a4))->v) = 0x0;
            (((struct oEE_ushort *)(a4))->v) = 0x0;
            t46 = *(signed char *)((a4 + 0xB));
            *(unsigned char *)((a4 + 0xB)) = (t46 + 0x1);
            t53 = (t46 + 0x1);
        }
    }
    return t53;
}

int pl_wangtang_aimed_shot_second(int a4)
{
    int stk[5];
    register int t0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;
    register float u5;
    register float u6;
    register float u7;
    register float u9;
    register float u11;
    register int t13;
    register int t15;
    register float u17;
    register float t18;
    register int t19;
    register int t21;
    register int t32;
    register int t36;
    register int t53;
    register int t46;
    int t37;

    t0 = *(int *)((a4 + 0x1C));
    u1 = (((struct o20_float *)(a4))->v);
    u2 = (((struct o20_float *)(t0))->v);
    u3 = (((struct o24_float *)(t0))->v);
    u4 = (((struct o24_float *)(a4))->v);
    u5 = (((struct o28_float *)(t0))->v);
    u6 = (((struct o28_float *)(a4))->v);
    u7 = (u2 - u1);
    if ((u2 - u1) == 0.0f) {
        u7 = 9.99999997e-07f;
    }
    u9 = (u3 - u4);
    if ((u3 - u4) == 0.0f) {
        u9 = 9.99999997e-07f;
    }
    u11 = (u5 - u6);
    if ((u5 - u6) == 0.0f) {
        u11 = 9.99999997e-07f;
    }
    t13 = math_atan_angle16(((-u11) / u7));
    t15 = t13;
    if (0.0f > u7) {
        t15 = (t13 + 0x8000);
    }
    u17 = (u11 * u11);
    u17 = u17 + u7 * u7;
    *(unsigned int *)((a4 + 0x30)) = (unsigned short)(t15 + 0x4000);
    t18 = math_signed_sqrt(u17);
    t19 = math_atan_angle16(((-t18) / u9));
    t21 = t19;
    if (0.0f > u9) {
        t21 = (t19 + 0x8000);
    }
    *(unsigned int *)((a4 + 0x2C)) = (-(unsigned short)(t21 + 0x4000));
    (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) + 0x1);
    if (((((struct oEC_short *)(a4))->v)) == 12) {
        fx_spawn_15(a4, 0x1);
    }
    t32 = pl_step_motion(a4);
    if ((signed char)t32 != 0) {
        pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28));
    }
    t36 = (((struct oEC_short *)(a4))->v);
    if (((int)t36 >= (int)0x2) && (((int)t36 <= (int)0x16) && (t37 = (((struct o2E4_int *)(a4))->v), (t37 & 0x400) != 0))) {
        (((struct oEE_ushort *)(a4))->v) = 0x1;
    }
    t53 = 0xEC;
    if ((int)((((struct oEC_short *)(a4))->v)) >= (int)0x11) {
        t53 = 0xEE;
        if (((((struct oEE_short *)(a4))->v)) != 0) {
            pl_start_motion(a4, 0x1, 0x60);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            (((struct oEC_ushort *)(a4))->v) = 0x0;
            (((struct oEE_ushort *)(a4))->v) = 0x0;
            t46 = *(signed char *)((a4 + 0xB));
            *(unsigned char *)((a4 + 0xB)) = (t46 + 0x1);
            t53 = (t46 + 0x1);
        }
    }
    return t53;
}

int kmfSetVirticalFilterMode(int a4)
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
    register int t10;
    register int t11;

    t3 = (((struct o38_int *)0xC816FE4)->v);
    t4 = (((struct o3C_int *)0xC816FE4)->v);
    t5 = (((struct o20_int *)0xC816FE4)->v);
    t6 = (((struct o18_int *)0xC817260)->v);
    t7 = (((struct o0_int *)0xC8172B8)->v);
    t8 = t5;
    t9 = ((unsigned short)t7 & 0xFF00);
    t10 = t4;
    t11 = t3;
    if (a4 != 0) {
        t8 = t5;
        t9 = (unsigned short)t7;
        t10 = t4;
        t11 = t3;
        if (a4 != 1) {
            t8 = t5;
            t9 = (unsigned short)t7;
            t10 = t4;
            t11 = t3;
            if (a4 == 2) {
                t8 = t5;
                t5 = (unsigned short)t7;
                t10 = t4;
                t11 = t3;
                if (((((((struct o0_int *)0xC816FE4)->v)) & 3) == 0) && ((t0 = (((struct o0_int *)0xC816FE4)->v), (t0 & 32) != 0) && ((t1 = (((struct o0_int *)0xC816FE4)->v), (t1 & 0x1) == 1) || ((t2 = (((struct o0_int *)0xC816FE4)->v), (t2 & 0x2C) != 32) || (0x1 == 0))))) {
                    t8 = 0xD6;
                    t5 = 0x471;
                    t10 = (t4 + 0xC);
                    t11 = (t3 + 0xC);
                }
                t9 = t5;
            }
        }
    }
    t0 = (((struct o30_int *)0xC816FE4)->v);
    t1 = (((struct o30_int *)0xC816FE4)->v);
    kmiWaitVlank();
    kmiWriteRegister(0x44, (((((struct o20_int *)0xC817260)->v)) & 0xFFFFFFFE));
    kmiWriteRegister(0xE8, (((((struct o4_int *)0xC8172B8)->v)) | 0x8));
    kmiWriteRegister(0xF0, ((t11 + t0) | ((t10 + t1) << 16)));
    kmiWriteRegister(0x5C, ((t6 & 0xFFF003FF) | (((t8 & 0x3FF) << 8) << 2)));
    kmiWriteRegister(0xF4, ((t7 & 0xFFFF0000) | t9));
    (((struct o0_uint *)0xC817260)->v) = 0x1;
    return 0x0;
}

int stage_gimmick_spawn_hazard_sprite(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = obj_create(0x2, 0x1, 0x2, 0x0);
    t1 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = 0x2;
        *(unsigned short *)((t0 + 0x6)) = 0x1;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned char *)((t0 + 0x8)) = 0x0;
        *(unsigned char *)((t0 + 0x9)) = 0x0;
        (((struct oEC_ushort *)(t0))->v) = 0x0;
        (((struct oEE_ushort *)(t0))->v) = 0x0;
        *(unsigned int *)((t0 + 0x10)) = 0xC0B0600;
        *(unsigned char *)((t0 + 0x4)) = 0xD;
        (((struct o30E_uchar *)(t0))->v) = (*(signed char *)((a4 + 0x30E)));
        (((struct o101_uchar *)(t0))->v) = 0x15;
        (((struct o102_uchar *)(t0))->v) = 0x2;
        (((struct o106_uchar *)(t0))->v) = 0x1;
        obj_set_record(t0, 0x37);
        { struct mv3 { int w[3]; }; *(struct mv3 *)((t0 + 0x20)) = *(struct mv3 *)((a4 + 0x20)); }
        { struct mv3 { int w[3]; }; *(struct mv3 *)((t0 + 0x50)) = *(struct mv3 *)(0xC33A36C); }
        t2 = (((struct o2E0_int *)(t0))->v);
        obj_part_set_model(t2, 0xC664958, (*(signed char *)(((((*(signed char *)((t0 + 0x30E))) << 2) << 2) + 0xC33A384))));
        *(unsigned char *)((t2 + 0x0)) = 0x1;
        *(unsigned short *)((t2 + 0x2)) = 0x31;
        t3 = *(signed char *)((t0 + 0x30E));
        switch (t3) {
        case 0:
            (((struct o1C_float *)(t2))->v) = 4.0f;
            (((struct o20_float *)(t2))->v) = 4.0f;
            break;
        case 1:
            (((struct o1C_float *)(t2))->v) = 2.0f;
            (((struct o20_float *)(t2))->v) = 2.0f;
            break;
        case 2:
            (((struct o1C_float *)(t2))->v) = 4.0f;
            (((struct o20_float *)(t2))->v) = 4.0f;
            break;
        }
        t2 = (((struct o2E4_int *)(t0))->v);
        obj_part_set_model(t2, 0xC664958, (*(signed char *)(((*(signed char *)((t0 + 0x30E))) + 0xC33A3C4))));
        *(unsigned char *)((t2 + 0x0)) = 0x1;
        *(unsigned short *)((t2 + 0x2)) = 0x11;
        t1 = 0x11;
    }
    return t1;
}

int hit_test_corner_boxes_unused(int a4, int a5, int a6, int a7)
{
    int stk[48];
    register int t1;
    register int t3;

    t1 = ((int (*)(int, int, int, int))(hit_get_corner_box_entry))(a4, (*(short *)((a6 + 0x2))), (((int)stk + 0) + 0x60), a7);
    t3 = ((int (*)(int, int, int))(hit_get_corner_box_entry))(a5, (*(short *)((a7 + 0x2))), ((int)stk + 0));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x60), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x6C), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x78), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (0x84 + ((int)stk + 0)), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (0x90 + ((int)stk + 0)), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (0x9C + ((int)stk + 0)), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (0xA8 + ((int)stk + 0)), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (0xB4 + ((int)stk + 0)), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a5, ((int)stk + 0), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0xC), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x18), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x24), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x30), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x3C), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x48), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0x54), (*(signed char *)((a7 + 0x0))));
    return 0x0;
}

int fx_spawn_player_fan_piece(int a4, int a5)
{
    int stk[1];
    register int t0;
    register int t19;
    register float u6;
    register int t7;
    register int t14;

    *(unsigned char *)(((int)stk + 0)) = a5;
    t0 = obj_create(0x5, 0x1, 0x1, 0x0);
    t19 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned int *)((t0 + 0x10)) = 0xC036248;
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x1C)) = a4;
        (((struct oF2_ushort *)(t0))->v) = (unsigned char)(*(signed char *)(((int)stk + 0)));
        (((struct o38_float *)(t0))->v) = 0.0f;
        (((struct o3C_float *)(t0))->v) = 0.0f;
        (((struct o40_float *)(t0))->v) = 0.0f;
        (((struct o20_float *)(t0))->v) = ((((struct o20_float *)(a4))->v));
        (((struct o24_float *)(t0))->v) = ((((struct o24_float *)(a4))->v));
        (((struct o28_float *)(t0))->v) = ((((struct o28_float *)(a4))->v));
        u6 = (((struct o0_float *)0xC0362B8)->v);
        t7 = *(signed char *)(((int)stk + 0));
        *(unsigned int *)((t0 + 0x2C)) = ((*(int *)((a4 + 0x2C))) + (int)(((float)(unsigned char)t7 * 0.0f) / u6));
        *(unsigned int *)((t0 + 0x30)) = ((int)(((float)(unsigned char)t7 * ((((struct o4_float *)0xC0362B8)->v))) / u6) + (*(int *)((a4 + 0x30))));
        *(unsigned int *)((t0 + 0x34)) = ((int)(((float)(unsigned char)t7 * 0.0f) / u6) + (*(int *)((a4 + 0x34))));
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x1F;
        t14 = *(signed char *)((a4 + 0x3));
        t19 = (obj_part_set_model(((((struct o2E0_int *)(t0))->v)), ((signed char)((((t14 << 1) + t14) << 2) << 1) + 0xC6002D0), 0x6));
    }
    return t19;
}

int pl_jack_stretch_combo_switch_to_a(int a4)
{
    register int t0;
    register int t1;
    register float u0;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v) = (u0 + 1.0f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x790 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o8B4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v) = (u0 - 0.599999964f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x4D0 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o5F4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        pl_start_motion(a4, 0x1, 0xFFFFFF9E);
        (((struct oEC_ushort *)(a4))->v) = 0x3;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_jack_stretch_combo_switch_to_b(int a4)
{
    register int t0;
    register int t1;
    register float u0;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v) = (u0 - 0.599999964f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x790 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o8B4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v) = (u0 + 1.0f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x4D0 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o5F4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x3;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_rouge_mode07_phase1(int a4)
{
    register int t0;

    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    if ((int)(short)(t0 - 1) > 0) {
        (((struct o2D9_uchar *)(a4))->v) = 0x2;
    }
    if (0.0f > ((((struct o274_float *)(a4))->v))) {
        (((struct o3C_float *)(a4))->v) = (((((struct o3C_float *)(a4))->v)) / 2.0f);
    }
    pl_step_motion(a4);
    if (0.0f > ((((struct o3C_float *)(a4))->v))) {
        t0 = pl_landed(a4);
        if ((signed char)t0 != 0) {
            if ((*(signed char *)((a4 + 0x108))) != 0) {
                t0 = pl_get_hit_count_of_opponent(a4);
                if ((signed char)t0 != 0) {
                    *(unsigned int *)((a4 + 0x30)) = (pl_angle_to_opponent(a4));
                    (((struct oEC_ushort *)(a4))->v) = 0x14;
                    (((struct oEE_ushort *)(a4))->v) = 0x0;
                    pl_start_motion(a4, 0x1, 0xFFFFFF98);
                    (((struct o71A9_uchar *)(a4))->v) = 0x1;
                    (((struct o71A8_uchar *)(a4))->v) = 0x1;
                    t0 = *(signed char *)((a4 + 0xA));
                    *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
                    return (t0 + 0x1);
                }
                return pl_change_state(a4, 0x6, 0x0);
            }
            return pl_change_state(a4, 0x6, 0x0);
        }
    }
    pl_apply_velocity(a4);
    return pl_apply_acceleration(a4);
}

int kmCreateCombinedTextureSurface(int a4, int a5, int a6, int a7, int a8)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = kmtex_CheckTextureFormat(a4, a6, a7, a8);
    t1 = t0;
    if (t0 != 0) {
    } else {
        *(unsigned int *)((a5 + 0x0)) = (*(int *)((a4 + 0x0)));
        *(unsigned int *)((a5 + 0x4)) = (*(int *)((a4 + 0x4)));
        *(unsigned int *)((a5 + 0x8)) = (*(int *)((a4 + 0x8)));
        *(unsigned int *)((a5 + 0xC)) = (*(int *)((a4 + 0xC)));
        *(unsigned int *)((a5 + 0x10)) = (*(int *)((a4 + 0x10)));
        *(unsigned int *)((a5 + 0x14)) = (*(int *)((a4 + 0x14)));
        *(unsigned int *)((a5 + 0x18)) = (*(int *)((a4 + 0x18)));
        if ((unsigned short)(*(int *)((a4 + 0x0))) == 3) {
            t0 = kmiVQalloc(a4);
            if (t0 != 3) {
                t2 = kmiVQalloc(a5);
                if (t2 == 3) {
                    kmiVQFBfree(a4);
                    kmi_dispatch_callback(0x3);
                }
                t3 = t2;
            } else {
                kmi_dispatch_callback(0x3);
                t3 = t0;
            }
            t0 = t3;
        } else {
            t2 = kmiTXalloc((*(int *)((a4 + 0x14))), a4);
            if (t2 == 3) {
                kmi_dispatch_callback(0x3);
                t3 = t2;
            } else {
                t2 = kmiTXalloc((*(int *)((a5 + 0x14))), a5);
                if (t2 == 3) {
                    kmiFBfree((*(int *)((a4 + 0x1C))));
                    kmi_dispatch_callback(0x3);
                }
                t3 = t2;
            }
            t0 = t3;
        }
        t1 = t0;
    }
    return t1;
}

int pl_rouge_mode07_phase2(int a4)
{
    int stk[7];
    register int t2;
    register float u10;
    register int t22;
    register int t25;

    if (((((struct oEC_short *)(a4))->v)) != 0) {
        (((struct oEC_ushort *)(a4))->v) = (((((struct oEC_short *)(a4))->v)) - 1);
        t2 = *(signed char *)((a4 + 0x3));
        *(unsigned int *)(((int)stk + 0)) = ((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) + 0xC7E40C4);
        thunk_math_mat_get_translate((((((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) + (short)((short)(*(signed char *)((((unsigned short)((unsigned short)t2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x71F1))) * (short)0xDC0)) + 0x840), (((int)stk + 0) + 0x4));
        if (((int)((int)((((struct oEC_short *)(a4))->v)) % (int)0x3)) == 0) {
            u10 = ((((struct o0_float *)0xC0818AC)->v));
            u10 = u10 + ((((struct o4_float *)0xC0818AC)->v)) * (float)((((struct oEE_short *)(a4))->v));
            fx_spawn_rouge_sparks(a4, (((int)stk + 0) + 0x4), 0xF, 0x0, u10);
            (((struct oEE_ushort *)(a4))->v) = (((((struct oEE_short *)(a4))->v)) + 0x1);
        }
    }
    t22 = pl_step_motion(a4);
    if ((signed char)t22 != 0) {
        t25 = (pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28)));
    } else {
        t25 = (pl_apply_motion_translation(a4));
    }
    return t25;
}

int snd_midi_set_port_param(int a4, int a5, int a6)
{
    register int t0;
    register int t1;

    if (a5 != 0xA4) {
        if (a5 != 0x10A4) {
            t0 = 0xFFFFFFFE;
            if (a5 != 0x20A4) {
            } else {
                t0 = (snd_send_command(((a5 + ((a4 & 0xF) << 8)) + (((a6 + 0x40) & 0x7F) << 16))));
            }
            t1 = t0;
        } else {
            t1 = (snd_send_command(((a5 + ((a4 & 0xF) << 8)) + ((a6 & 0xF) << 16))));
        }
        t0 = t1;
    } else {
        t1 = snd_send_command((((a6 & 0x7F00) << 8) + 0x70A4));
        t0 = t1;
        if (t1 != 0) {
        } else {
            t0 = (snd_send_command((0xA4 + ((a6 & 0x7F) << 16))));
        }
    }
    return t0;
}

int hit_test_corner_box_capsule_unused(int a4, int a5, int a6, int a7)
{
    int stk[31];

    hit_get_corner_box_entry(a4, (*(short *)((a6 + 0x2))), (((int)stk + 0) + 0x1C), a7);
    hit_get_capsule_entry(a5, (*(short *)((a7 + 0x2))), ((int)stk + 0));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x1C), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x28), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x34), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x40), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x4C), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x58), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x64), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a4, (((int)stk + 0) + 0x70), (*(signed char *)((a6 + 0x0))));
    hit_offset_point_by_owner(a5, ((int)stk + 0), (*(signed char *)((a7 + 0x0))));
    hit_offset_point_by_owner(a5, (((int)stk + 0) + 0xC), (*(signed char *)((a7 + 0x0))));
    return 0x0;
}

void gdFsMovePickup(int a4, int a5, int a6, int a7)
{
    int t0;
    register int t1;
    register int t2;

    if ((a4 != 0) && (t0 = (((struct o4C_short *)(a4))->v), t0 != 0)) {
        if ((*(int *)(((*(int *)((a4 + 0x0))) + 0x1C))) == 0) {
            t0 = _builtin_get_imask();
            _builtin_set_imask(0xF);
            t1 = ((int (*)(int, int, int, int))((*(int *)(((*(int *)(((*(int *)((a4 + 0x0))) + 0xC))) + 0x18)))))(((*(int *)((a4 + 0x8))) + (*(int *)((a4 + 0x14)))), a5, a6, a7);
            if (t1 != 0) {
                *(unsigned int *)((a4 + 0x3C)) = t1;
                (((struct o50_ushort *)(a4))->v) = 0x3;
                (((struct o48_ushort *)(a4))->v) = 0x2;
                *(unsigned int *)(((*(int *)((a4 + 0x0))) + 0x1C)) = a4;
                t2 = ((int (*)(void))(((((struct o40_int *)((*(int *)(((*(int *)((a4 + 0x0))) + 0xC)))))->v))))();
            }
            _builtin_set_imask(((unsigned int)(((t0 & 0xF) << 2) << 2) >> 4));
            if (t1 != 0) {
                gdFsWaitCompleteReq(a4);
            }
        }
    }
}

int pl_wangtang_dash_punch_run(int a4, float f4)
{
    register int t0;
    register int t1;

    pl_run_attack_steer(a4);
    pl_set_run_velocity(a4);
    (((struct o38_float *)(a4))->v) = (((((struct o38_float *)(a4))->v)) * 1.5f);
    (((struct o3C_float *)(a4))->v) = (((((struct o3C_float *)(a4))->v)) * 1.5f);
    (((struct o40_float *)(a4))->v) = (((((struct o40_float *)(a4))->v)) * 1.5f);
    pl_apply_velocity(a4);
    pl_step_motion(a4);
    if ((*(signed char *)((a4 + 0x108))) != 0) {
        pl_start_motion(a4, 0x1, 0x64);
        (((struct o71A9_uchar *)(a4))->v) = 0x1;
        (((struct o71A8_uchar *)(a4))->v) = 0x1;
        t0 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    } else {
        t0 = (((struct oEC_short *)(a4))->v);
        (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
        t1 = 0xEC;
        if ((short)(t0 - 1) == 0) {
            pl_start_motion(a4, 0x1, 0x63);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
            t0 = *(signed char *)((a4 + 0xB));
            *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
            t1 = (t0 + 0x1);
        }
    }
    return t1;
}

int kmResetPointer(void)
{
    register int t1;

    if (((((struct o0_int *)0xC8172FC)->v)) == 1) {
        t1 = (((struct o18_int *)0xC8172FC)->v);
        kmiWriteRegister(0x8, 0x1);
        kmiWriteRegister(0x8, 0x0);
        kmiWriteRegister(0x124, (*(int *)((((((t1 & 0x1) << 2) << 2) << 1) + 0xC817430))));
        kmiWriteRegister(0x12C, (*(int *)((((((t1 & 0x1) << 2) << 2) << 1) + 0xC817434))));
        kmiWriteRegister(0x128, (*(int *)((((((t1 & 0x1) << 2) << 2) << 1) + 0xC81743C))));
        kmiWriteRegister(0x130, (*(int *)((((((t1 & 0x1) << 2) << 2) << 1) + 0xC817440))));
        kmiWriteRegister(0x164, (*(int *)((((((t1 & 0x1) << 2) << 2) << 1) + 0xC817438))));
        kmiWriteRegister(0x144, 0x80000000);
        kmiReadRegister(0x144);
        (((struct o28_uint *)0xC8172FC)->v) = 0x0;
        (((struct o24_uint *)0xC8172FC)->v) = (*(int *)0xC817420);
    }
    return kmiFlipVertexBuffer((*(int *)0xC346FF4));
}

int pl_jack_stretch_combo_retract_b(int a4)
{
    register int t0;
    register int t1;
    register float u0;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x4D0)))->v) = (u0 - 0.599999964f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x4D0 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o5F4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x2;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_jack_stretch_combo_retract_a(int a4)
{
    register int t0;
    register int t1;
    register float u0;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v);
    (((struct o70_float *)((((short)((short)t0 * (short)0xDC0) + (0x300 + a4)) + 0x790)))->v) = (u0 - 0.599999964f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o70_float *)((0x790 + ((short)((short)t0 * (short)0xDC0) + (0x300 + a4)))))->v);
    (((struct o8B4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x2;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_rouge_special_id1_phase0(int a4)
{
    register int t0;

    pl_start_motion(a4, 0x4, 0x7);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    pl_start_motion_owner((*(int *)((a4 + 0x1C))), 0x4, 0x42);
    t0 = *(int *)((a4 + 0x1C));
    (((struct o71A9_uchar *)(t0))->v) = 0x1;
    (((struct o71A8_uchar *)(t0))->v) = 0x1;
    (((struct o710B_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x1;
    (((struct o710C_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x1;
    obj_place_linked_ahead(a4, 0x1, 90.0f);
    *(unsigned char *)(((*(int *)((a4 + 0x1C))) + 0xB)) = 0x1;
    t0 = *(int *)((a4 + 0x1C));
    (((struct o727C_float *)(t0))->v) = ((((struct o20_float *)(t0))->v));
    t0 = *(int *)((a4 + 0x1C));
    (((struct o7284_float *)(t0))->v) = ((((struct o28_float *)(t0))->v));
    (((struct oEC_ushort *)(a4))->v) = 0x37;
    (((struct oEE_ushort *)(a4))->v) = 0x38;
    t0 = *(signed char *)((a4 + 0xA));
    *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
    return (t0 + 0x1);
}

int pl_valgas_attack_type5_phase2(int a4)
{
    register int t0;

    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 39) {
        (((struct o710B_uchar *)(a4))->v) = 0x1;
        (((struct o710C_uchar *)(a4))->v) = 0x1;
    }
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    if ((short)(t0 - 1) != 0) {
        t0 = game_is_battle_active();
        if (t0 == 0) {
            *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
            (((struct oEE_ushort *)(a4))->v) = 0x1;
            (((struct oF0_ushort *)(a4))->v) = 0x10;
            pl_start_motion(a4, 0x1, 0x67);
            (((struct o71A9_uchar *)(a4))->v) = 0x1;
            (((struct o71A8_uchar *)(a4))->v) = 0x1;
            (((struct o710B_uchar *)(a4))->v) = 0x0;
            (((struct o710C_uchar *)(a4))->v) = 0x0;
        }
    } else {
        *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
        (((struct oEE_ushort *)(a4))->v) = 0x1;
        (((struct oF0_ushort *)(a4))->v) = 0x10;
        pl_start_motion(a4, 0x1, 0x67);
        (((struct o71A9_uchar *)(a4))->v) = 0x1;
        (((struct o71A8_uchar *)(a4))->v) = 0x1;
        (((struct o710B_uchar *)(a4))->v) = 0x0;
        (((struct o710C_uchar *)(a4))->v) = 0x0;
    }
    pl_valgas_steer_by_stick(a4);
    pl_step_motion(a4);
    return pl_apply_motion_translation(a4);
}

int pl_jack_stretch_combo_retract_last(int a4)
{
    register int t0;
    register int t1;
    register float u0;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o800_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v);
    (((struct o800_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (u0 - 0.599999964f);
    t0 = *(signed char *)((a4 + 0x71F1));
    u0 = (((struct o540_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v);
    (((struct o8B4_float *)(((short)((short)t0 * (short)0xDC0) + (0x300 + a4))))->v) = (1.0f / u0);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x2;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int kmi_fb_find_common_free_offset(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R10;
    register int R11;
    register int R12;
    register int R13;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    v0_0 = a4;
    v0_1 = R13;
    v0_2 = R12;
    v0_3 = R11;
    v0_4 = R10;
    v0_5 = (int)((int)v0_0 % (int)0x20);
    R12 = (v0_0);
    v0_0 = (v0_5);
    if ((v0_5 == 0)) goto L_C10B5A2;
    R12 = ((R12 + (0x20 - v0_0)));
    L_C10B5A2:;
    v0_0 = *(int *)0xC347650;
    R13 = (v0_0);
    if ((v0_0 == 0)) goto L_C10B5E2;
    R10 = (0xC34763C);
    L_C10B5AC:;
    v0_0 = (int)(*(int *)((R13 + 0x10))) < (int)R12;
    if (v0_0) goto L_C10B5DC;
    v0_2 = *(int *)((R13 + 0x10));
    v0_3 = *(int *)((R13 + 0xC));
    R11 = (((v0_2 + v0_3) - R12));
    v0_1 = (v0_3);
    v0_0 = (v0_3);
    if (((int)v0_3 > (int)((v0_2 + v0_3) - R12))) goto L_C10B5DC;
    L_C10B5C0:;
    v0_2 = kmi_fb_check_range_free(0x1, ((*(int *)((R10 + 0x0))) + v0_1), R12);
    v0_0 = (v0_2);
    if ((v0_2 != 0)) goto L_C10B5D6;
    v0_0 = (v0_1);
    L_C10B5E4:;
    return v0_0;
    L_C10B5D6:;
    v0_0 = (int)(v0_1 + 0x20) <= (int)R11;
    v0_1 = ((v0_1 + 0x20));
    if (v0_0) goto L_C10B5C0;
    L_C10B5DC:;
    v0_0 = *(int *)((R13 + 0x8));
    R13 = (v0_0);
    if ((v0_0 != 0)) goto L_C10B5AC;
    L_C10B5E2:;
    v0_0 = (0xFFFFFFFF);
    goto L_C10B5E4;
}

int pl_rouge_special_id1_phase1(int a4)
{
    int stk[2];
    register int t2;
    register int t10;
    register int t20;
    int t3;
    register int t4;

    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t2 = (((struct oEE_short *)(a4))->v);
    (((struct oEE_ushort *)(a4))->v) = (t2 - 1);
    if (((short)(t2 - 1) == 0) && (t3 = *(int *)((a4 + 0x1C)), t4 = *(signed char *)((t3 + 0x71F1)), t4 == 0)) {
        (((struct o710A_uchar *)((*(int *)((a4 + 0x1C)))))->v) = 0x1;
    }
    t10 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t10 - 1);
    if ((short)(t10 - 1) == 0) {
        obj_set_owner_hit_record(a4, 0x33);
        cam_set_shake_ramp(0xA, 0xA);
    }
    t20 = 0x71AA;
    if ((*(signed char *)((a4 + 0x71AA))) != 0) {
        pl_end_action_choose_state(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20), *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28));
        (((struct o71A9_uchar *)(a4))->v) = 0x1;
        (((struct o71A8_uchar *)(a4))->v) = 0x1;
        t20 = 0x71A8;
    }
    return t20;
}

int pl_rouge_mode07_phase0(int a4)
{
    register int t0;
    register int t1;

    (((struct o2D9_uchar *)(a4))->v) = 0x2;
    pl_step_motion(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((int)(short)(t0 - 1) <= 0) {
        (((struct o71BC_uchar *)(a4))->v) = 0x2;
        *(unsigned int *)((a4 + 0x30)) = (pl_angle_to_opponent(a4));
        pl_set_jump_to_opponent(a4, ((((struct o4_float *)0xC0817A4)->v)), ((((struct o0_float *)0xC0817A4)->v)));
        pl_start_motion(a4, 0x1, 0xFFFFFF97);
        (((struct o71A9_uchar *)(a4))->v) = 0x1;
        (((struct o71A8_uchar *)(a4))->v) = 0x1;
        (((struct oEC_ushort *)(a4))->v) = 0x2;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int attract_unused_screen_wait(void)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = *(signed char *)0xC7F2EE7;
    if ((unsigned char)t0 != 0) {
        if ((unsigned char)t0 != 1) {
            (((struct o0_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE6) + 0x1);
            (((struct o1_uchar *)0xC7F2EE6)->v) = 0x0;
            (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
            t0 = 0x0;
        } else {
            dbg_set_cursor_cell(0x14, 0x14);
            dbg_printf(0x0, 0x0, 0x0, 0x0, 0xC1546D0);
            t1 = (((struct oE_short *)0xC7F2EE6)->v);
            (((struct oE_ushort *)0xC7F2EE6)->v) = (t1 - 1);
            t2 = (short)((t1 - 1) + 0x1);
            if ((short)((t1 - 1) + 0x1) == 0) {
                t1 = *(signed char *)0xC7F2EE7;
                (((struct o1_uchar *)0xC7F2EE6)->v) = (t1 + 0x1);
                t2 = (t1 + 0x1);
            }
            t0 = t2;
        }
        t1 = t0;
    } else {
        (((struct o1_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE7) + 0x1);
        (((struct oE_ushort *)0xC7F2EE6)->v) = 0x12C;
        dbg_set_cursor_cell(0x14, 0x14);
        dbg_printf(0x0, 0x0, 0x0, 0x0, 0xC1546D0);
        t0 = (((struct oE_short *)0xC7F2EE6)->v);
        (((struct oE_ushort *)0xC7F2EE6)->v) = (t0 - 1);
        t2 = (short)((t0 - 1) + 0x1);
        if ((short)((t0 - 1) + 0x1) == 0) {
            t0 = *(signed char *)0xC7F2EE7;
            (((struct o1_uchar *)0xC7F2EE6)->v) = (t0 + 0x1);
            t2 = (t0 + 0x1);
        }
        t1 = t2;
    }
    return t1;
}

int kmStopDisplayFrameBuffer(void)
{
    register int t10;

    kmiWriteRegister(0x44, (((((struct o20_int *)0xC817260)->v)) & 0xFFFFFFFE));
    kmiWriteRegister(0xE8, ((*(int *)0xC8172BC) | 0x8));
    kmiDiscardRenderPipeline();
    kmiResetBoard();
    kmiWriteRegister(0x44, (((((struct o20_int *)0xC817260)->v)) & 0xFFFFFFFE));
    kmiWriteRegister(0xE8, ((*(int *)0xC8172BC) | 0x8));
    t10 = *(int *)0xC817328;
    for (;;) {
        if (t10 != (*(int *)0xC817328)) {
            break;
        }
    }
    (((struct o0_uint *)0xC817260)->v) = 0x1;
    return 0x0;
}

int ai_calc_relative_angle_to_opponent(int a4)
{
    register int t0;
    register int t1;
    register float u0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;

    t0 = *(int *)((a4 + 0x1C));
    u0 = (((struct o20_float *)(t0))->v);
    u1 = (((struct o20_float *)(a4))->v);
    u2 = (((struct o28_float *)(t0))->v);
    u3 = (((struct o28_float *)(a4))->v);
    u4 = (u0 - u1);
    if ((u0 - u1) == 0.0f) {
        u4 = 9.99999997e-07f;
    }
    u0 = (u2 - u3);
    u0 = -u0;
    t0 = math_atan_angle16((u0 / u4));
    t1 = t0;
    if (0.0f > u4) {
        t1 = (t0 + 0x8000);
    }
    return (unsigned short)(((t1 + 0x5000) - (*(int *)((a4 + 0x30)))) + 0x1000);
}

int pl_valgas_attack_type5_phase1(int a4)
{
    register int t5;

    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 31) {
        pl_start_hit_freeze(a4);
    }
    t5 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t5 - 1);
    if ((short)(t5 - 1) == 0) {
        fx_spawn_trail_chain(a4, 0x3);
        fx_spawn_valgas_spark_sequence(a4, 0x3);
        *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
        (((struct oEC_ushort *)(a4))->v) = 0x3C;
        (((struct oEE_ushort *)(a4))->v) = 0x0;
    }
    pl_step_motion(a4);
    return pl_apply_motion_translation(a4);
}

int gfx_update_display_flags(int a4, int a5, int a6, int a7)
{
    (((struct o0_ushort *)0xC7FD4A0)->v) = 0x0;
    if (((a5 + 0x7F) & a4) != 0) {
        (((struct o0_ushort *)0xC7FD4A0)->v) = a5;
    }
    (((struct o2_ushort *)0xC7FD4A0)->v) = 0x0;
    if ((a4 & 0x8000) != 0) {
        (((struct o2_ushort *)0xC7FD4A0)->v) = a5;
    }
    kmChangeDisplayFilterMode(((((struct o0_short *)0xC7FD4A0)->v)), ((((struct o2_short *)0xC7FD4A0)->v)), 0x0, a7);
    gfx_set_background_color(((((struct o0_int *)0xC3468F0)->v)), ((((struct o4_int *)0xC3468F0)->v)), ((((struct o8_int *)0xC3468F0)->v)));
    return nlSetViewport(((((struct o8_float *)0xC7FCF70)->v)), ((((struct oC_float *)0xC7FCF70)->v)), ((((struct o0_float *)0xC7FCF70)->v)), ((((struct o4_float *)0xC7FCF70)->v)));
}

int pl_wangtang_aimed_shot_start(int a4)
{
    register int t1;

    (((struct o3C_float *)(a4))->v) = 0.0f;
    (((struct o40_float *)(a4))->v) = 0.0f;
    (((struct o38_float *)(a4))->v) = 0.0f;
    (((struct o48_float *)(a4))->v) = 0.0f;
    (((struct o4C_float *)(a4))->v) = 0.0f;
    (((struct o44_float *)(a4))->v) = 0.0f;
    (((struct o71BC_uchar *)(a4))->v) = 0x0;
    pl_start_motion(a4, 0x1, 0x60);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    (((struct oEC_ushort *)(a4))->v) = 0x0;
    (((struct oEE_ushort *)(a4))->v) = 0x0;
    t1 = *(signed char *)((a4 + 0xB));
    *(unsigned char *)((a4 + 0xB)) = (t1 + 0x1);
    return (t1 + 0x1);
}

int pl_valgas_attack_dispatch(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x7223));
    if (t0 != 1) {
        if (t0 != 2) {
            if (t0 != 3) {
                if (t0 != 4) {
                    if (t0 != 5) {
                        if (t0 != 6) {
                            if (t0 != 7) {
                                if (t0 != 8) {
                                    return t0;
                                }
                                return pl_valgas_attack_type8(a4);
                            }
                            return pl_valgas_attack_type7(a4, a5, a6, a7);
                        }
                        return pl_valgas_attack_type6(a4);
                    }
                    return pl_valgas_attack_type5(a4);
                }
                return pl_valgas_attack_type4(a4);
            }
            return pl_valgas_attack_type3(a4);
        }
        return pl_valgas_attack_type2(a4);
    }
    return pl_valgas_attack_type1(a4);
}

int attract_unused_screen_start(void)
{
    if ((unsigned char)(*(signed char *)0xC7F2EE7) == 0) {
        (((struct o1_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE7) + 0x1);
        (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
        game_reset_objects();
        bgm_stop_all();
        (((struct o8_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        (((struct o4_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        (((struct o0_uint *)0xC7F31BC)->v) = 0xFFFFFFFF;
        eyecatch_finish();
    }
    (((struct o0_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE6) + 0x1);
    (((struct o1_uchar *)0xC7F2EE6)->v) = 0x0;
    (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
    return 0x0;
}

int kmSetCheapShadowMode(int a4)
{
    if ((int)a4 < 0) {
        *(unsigned int *)0xC347088 = 0x1;
    } else {
        *(unsigned int *)0xC347088 = 0x0;
    }
    kmiWriteRegister(0x74, (((0x1 - (*(int *)0xC347088)) << 8) | (unsigned char)a4));
    return 0x0;
}

int kdDevGetSIPInfo(int a4, int a5)
{
    register int t0;

    t0 = kdDevGetFD(a5, 0x10);
    if (t0 == 0) {
        return 0xFFFFFFFF;
    }
    *(unsigned int *)((a4 + 0x0)) = (((((unsigned char)(*(signed char *)((t0 + 0x1))) << 16) | ((unsigned char)(*(signed char *)((t0 + 0x2))) << 8)) | (((unsigned char)(*(signed char *)((t0 + 0x0))) << 16) << 8)) | (unsigned char)(*(signed char *)((t0 + 0x3))));
    return 0x0;
}

int pl_hitreact_10_phase1(int a4)
{
    register int t2;
    int t3;

    pl_step_motion(a4);
    pl_mash_reduce_counter(a4, (0x723E + a4));
    t2 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t2 - 1);
    if (((short)(t2 - 1) != 0) && (t3 = *(signed char *)((a4 + 0x723E)), (int)(unsigned char)t3 > 0)) {
        return 0x723E;
    }
    *(unsigned int *)((a4 + 0x30)) = (pl_angle_to_opponent(a4));
    return pl_change_state(a4, 0x18, 0x3);
}

int pl_jack_stretch_combo_land(int a4)
{
    register int t0;
    register int t1;

    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = pl_step_motion(a4);
    if ((signed char)t0 == 0) {
        t0 = pl_landed(a4);
        t1 = (signed char)t0;
        if ((signed char)t0 != 0) {
            (((struct o48_float *)(a4))->v) = (*(float *)0xC073BC8);
            t0 = *(signed char *)((a4 + 0xA));
            *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
            t1 = (t0 + 0x1);
        }
        t0 = t1;
    } else {
        (((struct o48_float *)(a4))->v) = (*(float *)0xC073BC8);
        t1 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t1 + 0x1);
        t0 = (t1 + 0x1);
    }
    return t0;
}

int pl_hitreact_10_phase0(int a4)
{
    pl_start_motion(a4, 0x2, 0xAE);
    (((struct o71A9_uchar *)(a4))->v) = 0x1;
    (((struct o71A8_uchar *)(a4))->v) = 0x1;
    (((struct o71BC_uchar *)(a4))->v) = 0x0;
    (((struct oEC_ushort *)(a4))->v) = 0xB4;
    (((struct o723E_uchar *)(a4))->v) = 0x1E;
    *(unsigned char *)((a4 + 0xB)) = ((*(signed char *)((a4 + 0xB))) + 0x1);
    return fx_spawn_joint_marker(a4);
}

int kmChangeContextPaletteBank(int a4, int a5, int a6)
{
    register int t0;

    t0 = *(int *)(((a6 + 0x10) + 0x8));
    if (((t0 & 0x38000000) == 0x28000000) || ((t0 & 0x38000000) == 0x30000000)) {
        *(unsigned int *)(((a6 + 0x10) + 0x8)) = (((*(int *)(((a6 + 0x10) + 0x8))) & 0xF81FFFFF) | ((a4 & 0x3F) << 21));
        *(unsigned int *)0xC34709C = (*(int *)((a6 + 0x18)));
    }
    return 0x0;
}

int pl_jack_stretch_combo_hold_a(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x3;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_jack_stretch_combo_hold_last(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x3;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_jack_stretch_combo_hold_b(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    pl_apply_velocity(a4);
    pl_apply_acceleration(a4);
    t0 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xEC;
    if ((short)(t0 - 1) == 0) {
        (((struct oEC_ushort *)(a4))->v) = 0x3;
        t0 = *(signed char *)((a4 + 0xA));
        *(unsigned char *)((a4 + 0xA)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int pl_valgas_attack_type5(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0xB));
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                if (t0 != 3) {
                    if (t0 != 4) {
                        return t0;
                    }
                    return pl_valgas_attack_type5_phase4(a4);
                }
                return pl_valgas_attack_type5_phase3(a4);
            }
            return pl_valgas_attack_type5_phase2(a4);
        }
        return pl_valgas_attack_type5_phase1(a4);
    }
    return pl_valgas_attack_type5_phase0(a4);
}

int pl_has_item_action_copy(int a4, int a5, int a6)
{
    register int t0;
    int t1;

    t0 = pl_get_held_item_class(a4, a5, a6);
    if (((signed char)t0 == 0) && (t1 = *(signed char *)((a4 + 0x7221)), t1 != 0)) {
        return 0x1;
    }
    return 0x0;
}

int pl_valgas_attack_type5_phase3(int a4)
{
    register int t0;
    register int t1;

    pl_step_motion(a4);
    pl_apply_motion_translation(a4);
    t0 = (((struct oF0_short *)(a4))->v);
    (((struct oF0_ushort *)(a4))->v) = (t0 - 1);
    t1 = 0xF0;
    if ((short)(t0 - 1) == 0) {
        t0 = *(signed char *)((a4 + 0xB));
        *(unsigned char *)((a4 + 0xB)) = (t0 + 0x1);
        t1 = (t0 + 0x1);
    }
    return t1;
}

int testmode_scene_update(int a4, int a5, int a6, int a7)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0x0));
    if ((unsigned char)t0 != 0) {
        if ((unsigned char)t0 != 1) {
            return (unsigned char)t0;
        }
        return ((int (*)(int, int, int, int))(testmode_main))(a4, a5, a6, a7);
    }
    *(unsigned char *)((a4 + 0x0)) = ((*(signed char *)((a4 + 0x0))) + 0x1);
    testmode_start_noop_stub();
    return ((int (*)(void))(testmode_main))();
}

int kmQueryFinishLastTextureDMA(void)
{
    register int t2;

    if (((((struct o4_int *)0xC8173E4)->v)) != 1) {
        t2 = kmiQueryFinishDMA(((((struct o0_int *)0xC8173E4)->v)));
        if (t2 == 1) {
            return 0x0;
        }
        return 0x11;
    }
    return 0x0;
}

int pl_rouge_mode07_update(int a4)
{
    register int t0;

    t0 = *(signed char *)((a4 + 0xA));
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                return t0;
            }
            return pl_rouge_mode07_phase2(a4);
        }
        return pl_rouge_mode07_phase1(a4);
    }
    return pl_rouge_mode07_phase0(a4);
}
