/* Straight-line functions with calls and guards (batch gen_z): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int vmsfs_read_retry(int, int, int);
struct o0_float { float v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o10_float { char p[0x10]; float v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o118_uint { char p[0x118]; unsigned int v; };
struct o14_float { char p[0x14]; float v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_float { char p[0x18]; float v; };
struct o18_uint { char p[0x18]; unsigned int v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1D_uchar { char p[0x1D]; unsigned char v; };
struct o1E_uchar { char p[0x1E]; unsigned char v; };
struct o1F_uchar { char p[0x1F]; unsigned char v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o24_float { char p[0x24]; float v; };
struct o28_float { char p[0x28]; float v; };
struct o2C_float { char p[0x2C]; float v; };
struct o2D8_uchar { char p[0x2D8]; unsigned char v; };
struct o2DC_int { char p[0x2DC]; int v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o3_uchar { char p[0x3]; unsigned char v; };
struct o30_float { char p[0x30]; float v; };
struct o308_float { char p[0x308]; float v; };
struct o34_float { char p[0x34]; float v; };
struct o38_float { char p[0x38]; float v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_uchar { char p[0x4]; unsigned char v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o40_float { char p[0x40]; float v; };
struct o42_short { char p[0x42]; short v; };
struct o44_float { char p[0x44]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o4C_float { char p[0x4C]; float v; };
struct o5_uchar { char p[0x5]; unsigned char v; };
struct o50_float { char p[0x50]; float v; };
struct o54_float { char p[0x54]; float v; };
struct o58_float { char p[0x58]; float v; };
struct o5C_float { char p[0x5C]; float v; };
struct o719E_short { char p[0x719E]; short v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71CC_int { char p[0x71CC]; int v; };
struct o71F0_uchar { char p[0x71F0]; unsigned char v; };
struct o7248_int { char p[0x7248]; int v; };
struct o7248_short { char p[0x7248]; short v; };
struct o7248_uint { char p[0x7248]; unsigned int v; };
struct o7270_float { char p[0x7270]; float v; };
struct o7278_float { char p[0x7278]; float v; };
struct o72AD_uchar { char p[0x72AD]; unsigned char v; };
struct o72AE_uchar { char p[0x72AE]; unsigned char v; };
struct o8_float { char p[0x8]; float v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct o90_uint { char p[0x90]; unsigned int v; };
struct o9C_int { char p[0x9C]; int v; };
struct oC_float { char p[0xC]; float v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
struct o44_short { char p[0x44]; short v; };
int ADXRNA_SetOutPan(int, int, int);
int ui_draw_element_sprite(int);
int vmu_menu_pad_pressed(int);
int hit_find_part_entry(int, int, int, int);
int hit_get_sphere_entry(int, int, int);
int hit_get_cylinder_entry(int, int, int);
int hit_get_box_entry(int, int, int);
int hit_build_part_shape(int, int);
int hit_refresh_body_volume(int);
int hit_dispatch_shape_pair(int, int, int, int);
float hit_get_body_top_or_bottom(int, int);
int ui_sprite_queue_add(int, int, int);
int ui_fade_start(int, int, int, int);
int fx_spawn_ground_burst(int, int);
int obj_system_init(void);
int obj_create(int, int, int);
int fxslot_setup_scene_lights(int, int);
int res_load_file_raw_c(int);
int res_textures_release(int);
int res_switch_scene(int);
int math_vec3_add(int, int, int);
float math_vec2_cos_between(float, float, float, float);
int math_mat_transform_point(int, int);
int mdl_slot_set_model(int, int, int);
int mdl_vtx_iter_begin(int, int);
int mdl_vtx_iter_next(void);
int mdl_vtx_get_uv(int, int);
int mdl_vtx_set_uv(int, int);
int pl_boss_attack9_hold_opponent(int);
int pl_boss_attack9_spawn_hit_fx(int);
int ai_dist_class(int);
int ai_roll_chance(void);
int obj_force_owner_state27(int, int);
int obj_set_owner_hit_record(int, int);
int pl_start_motion(int, int, int);
int pl_start_motion_owner(int, int, int);
int pl_step_motion(int);
int pl_step_motion_owner(int);
int pl_start_hit_freeze(int);
int pl_step_extra_pushback(int);
int pl_get_held_item_class(int, int, int);
int obj_place_linked_ahead(int, int, float);
int hit_find_interactable_contact(int, int);
int pl_tick_hitstop(int);
int pl_apply_velocity(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_angle_to_opponent(int);
int pl_turn_to_opponent(int);
int pl_stick_dir_angle(int);
int pl_is_moving_toward_obj(int, int, float);
int pl_end_action_choose_state(int);
int bgm_stop_all(void);
int bgm_play_capcom(void);
int snd_play_hit_se(int, int);
int snd_play_side_se(int, int);
int snd_play_char_voice(int, int);
int snd_play_floor_impact_se(int, int);
int obj_set_mode_owner(int, int);
int fx_spawn_08(int, int);
int cam_request_mode(int, int, int);
extern int nl_texture_size_code();
int nl_texture_create_default(void);
float math_signed_sqrt(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int syRtcAicaGetCount(int);
int snd_driver_upload(int, int);
int snd_bank_load(int, int);
int snd_bank_unload(int);
int snd_stream_setup(int, int, int);
int _divls(void);
extern int _quick_evn_mvn();
extern int _quick_odd_mvn();
int ovGetLibTbl(int);
int ovSearchLibByUuid(int);
int ADXT_Create(int, int, int);
int kmActivateFrameBuffer(int, int, int, int);
extern int kmCreateFrameBufferSurface();
int kmCreateVertexBuffer(int, int, int, int);
int gdFsStrcmpi(int, int);
int gdFsGetSearchID(int);
int kdDevGetFD(int, int);
int vmsfs_write_retry(int, int, int);
int get_fat(int, int, int, int);
int ADXSJD_GetNumChan(int);
int SJMEM_Reset(int);
int SJRBF_Reset(int);
int kmiWriteRegister(int, int);
int mpdrv_get_timeout(void);
int mpdrv_get_swapmode(void);
int mpdrv_get_nopcount(void);
int mpdrv_get_speed(void);
int mpdrv_get_debugmode(void);
int mpdrv_get_dreqcount(void);
int mpdrv_get_optimize(void);
int mpdrv_rootplay(void);
int mpdrv_gunmode(void);
int mpdrv_get_autoflash(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int gdFsStrcmp(void);
int adxt_set_outpan(int a4);
int pl_mode15_cls05_07_f1_move(int a4);
int pl_boss_attack9_phase3(int a4);
int pl_start_run_motion(int a4, int a5, int a6);
float pl_set_velocity_forward(int a4, int a5, float f4);
int snd_init_adx(void);
int nl_texture_surface_words(int a4, int a5, int a6, int a7);
int ovLibEntryTbl(int a4);
int kmiInitializeFog(void);
int vmu_menu_poll_yes_no(int a4);
int hit_get_body_entry_and_shape(int a4, int a5);
int fx_spawn_stage_corner_frame(int a4);
int fx_spawn_knockback_sprite(int a4, int a5);
int fx_spawn_falling_sprite_kind84(int a4);
int pl_boss_attack10_spawn_slam_fx(int a4);
int pl_boss_update_state(int a4, int a5, int a6, int a7);
int pl_calc_wall_bounce_angle(int a4, int a5);
int pl_is_below_wall_kind9(int a4, int a5, int a6);
float obj_update_distance_cull_b(int a4);
int fx34_pulse_scale(int a4);
int gdFsSearchName(int a4, int a5, int a6);
int kmiDMAHazardReset(void);
int ending_spawn_obj_t06(int a4);
int ending_spawn_obj_t04(int a4);
int keycfg_queue_table_sprite_scaled(int a4, float f4, float f5);
int fx_spawn_hud_popup_marker(int a4);
int fx_spawn_bgm_volume_fader(int a4, int a5, int a6, int a7);
int fx_scroll_model_uv_capcom_logo_burst(int a4);
int pl_boss_spawn_footstep_fx(int a4, int a5);
int pl_is_running_at_vault_obj(int a4);
int kmtex_GetTextureLevel(int a4, int a5);
int kdGetDriverMode(int a4);
int vmsfs_check_links(int a4, int a5, int a6, int a7);
int hit_record_stage_contact(int a4, int a5, int a6, int a7);
int res_pl_textures_release(int a4);
int obj_part_set_model(int a4, int a5, int a6);
int pl_mode07_phase2(int a4);
int pl_ryoma_mode04_phase0(int a4);
int pl_valgas_steer_by_stick(int a4);
int ai_reaction_check_1(int a4, int a5);
int pl_boss_attack9_phase5(int a4);
int pl_state29_escape_update(int a4, int a5, int a6, int a7);
int stage_gimmick_28_roll(int a4);
int attract_capcom_logo_start(void);
int nlMakeProjConvMat(int a4);
int syRtcGetCountForce(void);
int gfx_create_vertex_buffers(int a4, int a5, int a6, int a7);
int kdDevGetLCDInfo(int a4, int a5);
int vmsfs_read_disk_image(int a4, int a5);
int vmsfs_write_disk_image(int a4, int a5);
int pause_menu_tick_player_label(int a4, int a5, float f4);
int pl_falcon_attack_kind57_phase1(int a4);
int pl_update_distance_flags(int a4);
int math_exp_float(int a4, int a5, int a6, int a7, float f4);
void math_ln_float(int a4, int a5, int a6, int a7, float f4);
int kmtex_calc_palette_size(int a4);
int SJMEM_Create(int a4, int a5);
int SJRBF_Create(int a4, int a5, int a6);
int keycfg_commit_screen_to_settings(void);
float math_interval_overlap(float f4, float f5, float f6, float f7, float f8, float f9, float f10);
int stage_point_in_sphere(int a4, int a5);
int fx_fade_core_boss_random_shards(int a4);
int cam_is_target_pad_kind4(int a4, int a5, int a6, int a7);

int adxt_set_outpan(int a4)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = ADXSJD_GetNumChan((*(int *)((a4 + 0x4))));
    if (t0 == 1) {
        t0 = *(int *)((a4 + 0xC));
        t1 = 0x0;
        if (((((struct o42_short *)(a4))->v)) == -128) {
        } else {
            t1 = ((((struct o42_short *)(a4))->v));
        }
        t2 = (ADXRNA_SetOutPan(t0, 0x0, t1));
    } else {
        t0 = 0xFFFFFFF1;
        if (((((struct o42_short *)(a4))->v)) == -128) {
        } else {
            t0 = ((((struct o42_short *)(a4))->v));
        }
        ADXRNA_SetOutPan((*(int *)((a4 + 0xC))), 0x0, t0);
        t0 = 0xF;
        if (((((struct o44_short *)(a4))->v)) == -128) {
        } else {
            t0 = ((((struct o44_short *)(a4))->v));
        }
        t2 = (ADXRNA_SetOutPan((*(int *)((a4 + 0xC))), 0x1, t0));
    }
    return t2;
}

int ovLibEntryTbl(int a4)
{
    int stk[4];
    register int t1;
    register int t3;
    register int t4;

    *(unsigned int *)(((int)stk + 4)) = a4;
    *(unsigned int *)((((int)stk + 0) + 0x0)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
    t1 = ovGetLibTbl((((int)stk + 0) + 0x8));
    t3 = ovSearchLibByUuid(((*(int *)(((int)stk + 4))) + 0x10));
    if ((int)t3 < 0) {
        t4 = *(int *)((t1 + 0x0));
        *(unsigned int *)((((t1 + 0x8) + ((t4 << 2) << 1)) + 0x0)) = (*(int *)(((int)stk + 4)));
        *(unsigned int *)(((((t4 << 2) << 1) + (t1 + 0x8)) + 0x4)) = 0x0;
        *(unsigned int *)((t1 + 0x0)) = ((*(int *)((t1 + 0x0))) + 0x1);
    }
    _builtin_set_imask(((unsigned int)((((*(int *)((((int)stk + 0) + 0x0))) & 0xF) << 2) << 2) >> 4));
    return 0x0;
}

int kmiInitializeFog(void)
{
    register int t3;
    register int t4;
    register int t5;
    register int t6;
    register int t8;

    kmiWriteRegister(0xB8, 0xFF07);
    kmiWriteRegister(0xB4, 0x7F7F7F);
    kmiWriteRegister(0xB0, 0x7F7F7F);
    t3 = 0x0;
    t4 = 0x200;
    t5 = 0xFE;
    t6 = 0xFF;
    for (;;) {
        kmiWriteRegister(t4, (unsigned short)(((unsigned char)t6 << 8) | (unsigned char)t5));
        t6 = (t6 - 1);
        t5 = (t5 - 1);
        t4 = (t4 + 0x4);
        t8 = kmiWriteRegister(t4, (unsigned short)(((unsigned char)t6 << 8) | (unsigned char)t5));
        t3 = (t3 + 0x2);
        t5 = (t5 - 1);
        t4 = (t4 + 0x4);
        t6 = (t6 - 1);
        if ((int)t3 >= (int)0x80) {
            break;
        }
    }
    return t8;
}

int gdFsSearchName(int a4, int a5, int a6)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;

    t0 = *(int *)((a5 + 0x0));
    t1 = gdFsGetSearchID(a4);
    t2 = 0x0;
    if ((int)t0 > 0) {
        t3 = 0x0;
        t4 = (a5 + 0x10);
        for (;;) {
            if ((unsigned char)(*(signed char *)((t4 + 0x9))) == (unsigned char)t1) {
                if (a6 == 1) {
                    t5 = gdFsStrcmp();
                    if (t5 != 1) {
                        t3 = (t3 + 0x1);
                        t4 = (t4 + 0x2C);
                        if ((int)t3 >= (int)t0) {
                            return 0x0;
                        }
                        continue;
                    }
                    break;
                }
                t5 = gdFsStrcmpi(a4, (t4 + 0xA));
                if (t5 == 1) {
                    break;
                }
                t3 = (t3 + 0x1);
                t4 = (t4 + 0x2C);
                if ((int)t3 >= (int)t0) {
                    return 0x0;
                }
                continue;
            }
            t3 = (t3 + 0x1);
            t4 = (t4 + 0x2C);
            if ((int)t3 >= (int)t0) {
                return 0x0;
            }
        }
        t2 = (t3 + 0x1);
    }
    return t2;
}

int kmiDMAHazardReset(void)
{
    register int t2;
    register int t3;
    register int t4;
    register int t5;

    *(unsigned int *)0xA05F6808 = 0x0;
    *(unsigned int *)0xA05F8008 = 0x1;
    *(unsigned int *)0xA05F8008 = 0x0;
    for (;;) {
        if ((*(int *)0xA05F6808) == 0) {
            break;
        }
    }
    *(unsigned int *)0xFFA0002C = ((*(int *)0xFFA0002C) & 0xFFFFFFFE);
    *(unsigned int *)0xA05F8008 = 0x1;
    *(unsigned int *)0xA05F8008 = 0x0;
    (((struct o0_uint *)0xC8426A8)->v) = 0x0;
    (((struct o4_uint *)0xC8426A8)->v) = 0x0;
    (((struct oC_uint *)0xC8426A8)->v) = 0x0;
    (((struct o10_uint *)0xC8426A8)->v) = 0x0;
    (((struct o8_uint *)0xC8426A8)->v) = 0x0;
    (((struct o14_uint *)0xC8426A8)->v) = 0x7;
    (((struct o18_uint *)0xC8426A8)->v) = 0x7;
    t2 = 0x0;
    t3 = 0x0;
    for (;;) {
        t4 = (0xC8424A8 + t3);
        t5 = ((0xC8424A8 + t3) + 0x100);
        t3 = (t3 + 0x20);
        *(unsigned int *)((t4 + 0x18)) = 0x0;
        *(unsigned int *)((t5 + 0x18)) = 0x8;
        t2 = (t2 + 0x2);
        *(unsigned int *)(((0xC8424A8 + t3) + 0x18)) = 0x0;
        *(unsigned int *)((((0xC8424A8 + t3) + 0x100) + 0x18)) = 0x8;
        t3 = (t3 + 0x20);
        if ((unsigned int)t2 >= (unsigned int)0x8) {
            break;
        }
    }
    return 0x0;
}

int kmtex_GetTextureLevel(int a4, int a5)
{
    register int t0;

    t0 = a4;
    if ((int)a4 >= (int)a5) {
        t0 = a5;
    }
    if (t0 != 1) {
        if (t0 != 2) {
            if (t0 != 4) {
                if (t0 != 8) {
                    if (t0 != 16) {
                        if (t0 != 32) {
                            if (t0 != 64) {
                                if (t0 != 0x80) {
                                    if (t0 != 0x100) {
                                        if (t0 != 0x200) {
                                            if (t0 != 0x400) {
                                                return 0x3;
                                            }
                                            return 0xA;
                                        }
                                        return 0x9;
                                    }
                                    return 0x8;
                                }
                                return 0x7;
                            }
                            return 0x6;
                        }
                        return 0x5;
                    }
                    return 0x4;
                }
                return 0x3;
            }
            return 0x2;
        }
        return 0x1;
    }
    return 0x0;
}

int kdGetDriverMode(int a4)
{
    if (a4 != 1) {
        if (a4 != 2) {
            if (a4 != 4) {
                if (a4 != 3) {
                    if (a4 != 6) {
                        if (a4 != 5) {
                            if (a4 != 0) {
                                if (a4 != 7) {
                                    if (a4 != 8) {
                                        if (a4 != 9) {
                                            return 0xFFFFFFFF;
                                        }
                                        return mpdrv_get_autoflash();
                                    }
                                    return mpdrv_gunmode();
                                }
                                return mpdrv_rootplay();
                            }
                            return mpdrv_get_optimize();
                        }
                        return mpdrv_get_swapmode();
                    }
                    return mpdrv_get_debugmode();
                }
                return mpdrv_get_speed();
            }
            return mpdrv_get_dreqcount();
        }
        return mpdrv_get_timeout();
    }
    return mpdrv_get_nopcount();
}

int vmsfs_check_links(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t3;

    t0 = 0x0;
    for (;;) {
        if ((int)t0 >= (int)((*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x0))) + 0x1)) {
            return 0x0;
        }
        t3 = get_fat(a4, t0, a6, a7);
        if (((unsigned short)t3 != 0xFFFC) && (((unsigned short)t3 != 0xFFFF) && ((unsigned short)t3 != 0xFFFA))) {
            if ((int)t0 < (int)(*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x30)))) {
                if ((int)(unsigned short)t3 < (int)(*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x30)))) {
                    t0 = (t0 + 0x1);
                    continue;
                }
                break;
            }
            if ((int)(unsigned short)t3 >= (int)((*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x0))) + 0x1)) {
                break;
            }
            t0 = (t0 + 0x1);
            continue;
        }
        t0 = (t0 + 0x1);
    }
    return 0xFFFFFFFF;
}

int nlMakeProjConvMat(int a4)
{
    register float u0;

    *(float *)((a4 + 0x0)) = (((((struct o0_float *)0xC346AC4)->v)) * 0.5f);
    (((struct o4_float *)(a4))->v) = 0.0f;
    (((struct o8_float *)(a4))->v) = 0.0f;
    (((struct oC_float *)(a4))->v) = 0.0f;
    (((struct o10_float *)(a4))->v) = 0.0f;
    (((struct o14_float *)(a4))->v) = (-(((((struct o4_float *)0xC346AC4)->v)) * 0.5f));
    (((struct o18_float *)(a4))->v) = 0.0f;
    (((struct o1C_float *)(a4))->v) = 0.0f;
    (((struct o20_float *)(a4))->v) = 0.0f;
    (((struct o24_float *)(a4))->v) = 0.0f;
    (((struct o28_float *)(a4))->v) = -0.5f;
    (((struct o2C_float *)(a4))->v) = 0.0f;
    u0 = ((((struct o8_float *)0xC346AC4)->v));
    u0 = u0 + 0.5f * ((((struct o0_float *)0xC346AC4)->v));
    (((struct o30_float *)(a4))->v) = u0;
    u0 = ((((struct oC_float *)0xC346AC4)->v));
    u0 = u0 + 0.5f * ((((struct o4_float *)0xC346AC4)->v));
    (((struct o34_float *)(a4))->v) = u0;
    (((struct o38_float *)(a4))->v) = 0.5f;
    (((struct o3C_float *)(a4))->v) = 1.0f;
    return 0x3C;
}

int syRtcGetCountForce(void)
{
    int stk[2];
    register int t0;
    register int t1;
    register int t14;
    register int t3;
    register int t4;
    register int t5;
    int t6;
    register int t7;

    t0 = 0x0;
    for (;;) {
        t1 = syRtcAicaGetCount((((int)stk + 0) + 0x4));
        if (t1 == 0) {
            t0 = 0x1;
        }
        if (t0 != 0) {
            break;
        }
    }
    t14 = 0xFFFFFFFF;
    if (t0 == 0) {
    } else {
        t3 = 0x0;
        for (;;) {
            t4 = 0x0;
            for (;;) {
                t5 = syRtcAicaGetCount(((int)stk + 0));
                if ((t5 == 0) && (t6 = *(int *)(((int)stk + 4)), t7 = *(int *)(((int)stk + 0)), t6 == t7)) {
                    t4 = (t4 + 0x1);
                    *(unsigned int *)(((int)stk + 4)) = (*(int *)(((int)stk + 0)));
                    if ((int)t4 >= (int)0x3) {
                        break;
                    }
                    continue;
                }
                break;
            }
            if (t4 == 3) {
                t3 = 0x1;
            }
            if (t3 != 0) {
                break;
            }
        }
        t14 = (*(int *)(((int)stk + 0)));
    }
    return t14;
}

int kdDevGetLCDInfo(int a4, int a5)
{
    register int t0;

    t0 = kdDevGetFD(a5, 0x4);
    if (t0 == 0) {
        return 0xFFFFFFFF;
    }
    *(unsigned short *)((a4 + 0x0)) = ((unsigned char)(*(signed char *)((t0 + 0x0))) + 0x1);
    *(unsigned short *)((a4 + 0x2)) = (((((unsigned char)(*(signed char *)((t0 + 0x1))) + 0x1) << 2) << 2) << 1);
    *(unsigned short *)((a4 + 0x4)) = (((unsigned int)((unsigned int)(unsigned char)(*(signed char *)((t0 + 0x2))) >> 2) >> 2) & 0xF);
    *(unsigned char *)((a4 + 0x6)) = (((unsigned int)((unsigned int)((unsigned int)(unsigned char)(*(signed char *)(((t0 + 0x3) + 0x0))) >> 2) >> 2) >> 2) & 0x3);
    *(unsigned char *)((a4 + 0x7)) = (((unsigned int)((unsigned int)((unsigned int)(unsigned char)(*(signed char *)(((t0 + 0x3) + 0x0))) >> 2) >> 2) >> 1) & 0x1);
    return 0x0;
}

int vmsfs_read_disk_image(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;

    *(unsigned int *)((((a4 * 0x148) + 0xC80DBC8) + 0x30)) = 0x1;
    t0 = *(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x4));
    *(unsigned int *)((((a4 * 0x148) + 0xC80DBC8) + 0x34)) = (*(int *)((((((t0 << 2) + t0) << 2) << 2) + 0xC34723C)));
    t0 = a5;
    t1 = 0x0;
    for (;;) {
        if ((int)t1 >= (int)((*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x0))) + 0x1)) {
            return 0x0;
        }
        t2 = vmsfs_read_retry(a4, t1, t0);
        if ((int)t2 < 0) {
            break;
        }
        t1 = (t1 + 0x1);
        t0 = (t0 + 0x200);
    }
    return t2;
}

int vmsfs_write_disk_image(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;

    *(unsigned int *)((((a4 * 0x148) + 0xC80DBC8) + 0x30)) = 0x1;
    t0 = *(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x4));
    *(unsigned int *)((((a4 * 0x148) + 0xC80DBC8) + 0x34)) = (*(int *)((((((t0 << 2) + t0) << 2) << 2) + 0xC347240)));
    t0 = a5;
    t1 = 0x0;
    for (;;) {
        if ((int)t1 >= (int)((*(int *)(((*(int *)((((a4 * 0x148) + 0xC80DBC8) + 0x1C))) + 0x0))) + 0x1)) {
            return 0x0;
        }
        t2 = vmsfs_write_retry(a4, t1, t0);
        if ((int)t2 < 0) {
            break;
        }
        t1 = (t1 + 0x1);
        t0 = (t0 + 0x200);
    }
    return t2;
}

int kmtex_calc_palette_size(int a4)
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

    t0 = *(int *)((a4 + 0x10));
    t1 = *(int *)((a4 + 0xC));
    t2 = (t1 * t0);
    if (((*(int *)((a4 + 0x18))) & 0x1) != 0) {
        t3 = ((unsigned int)t0 >> 1);
        if ((unsigned int)((unsigned int)t1 >> 1) < (unsigned int)((unsigned int)t0 >> 1)) {
            t3 = ((unsigned int)t1 >> 1);
        }
        t4 = (t1 * t0);
        t5 = ((unsigned int)t1 >> 1);
        t6 = ((unsigned int)t0 >> 1);
        if ((unsigned int)t3 > (unsigned int)0x1) {
            t7 = t3;
            t3 = (t1 * t0);
            t8 = ((unsigned int)t1 >> 1);
            t1 = ((unsigned int)t0 >> 1);
            for (;;) {
                t0 = (t8 * t1);
                t8 = ((unsigned int)t8 >> 1);
                t1 = ((unsigned int)t1 >> 1);
                t7 = ((unsigned int)t7 >> 1);
                t3 = (t3 + t0);
                if ((unsigned int)t7 <= (unsigned int)0x1) {
                    break;
                }
            }
            t4 = t3;
            t5 = t8;
            t6 = t1;
        }
        t0 = (t4 + (t5 * t6));
        if (t5 == t6) {
            t0 = (t4 + 0x1);
        }
        t1 = (t0 + 0xB);
        if ((*(int *)((a4 + 0x8))) == 0x28000000) {
            t1 = (t0 + 0x2B);
        }
        t2 = t1;
    }
    t0 = t2;
    if ((*(int *)((a4 + 0x8))) == 0x28000000) {
        t1 = 0x1;
        if (t2 == 1) {
        } else {
            t1 = ((unsigned int)t2 >> 1);
        }
        t0 = t1;
    }
    return t0;
}

int SJMEM_Create(int a4, int a5)
{
    register int t0;

    t0 = 0x0;
    for (;;) {
        if ((*(int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x4))) != 0) {
            t0 = (t0 + 0x1);
            if ((int)t0 >= (int)0x20) {
                break;
            }
            continue;
        }
        break;
    }
    if (t0 == 32) {
        return 0x0;
    }
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x4)) = 0x1;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x0)) = 0xC347354;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x14)) = a4;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x18)) = a5;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x8)) = 0xC15B50C;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x1C)) = 0xC1084A4;
    *(unsigned int *)((((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C) + 0x20)) = ((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C);
    SJMEM_Reset(((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C));
    return ((short)((((t0 << 2) << 1) + t0) << 2) + 0xC81653C);
}

int SJRBF_Create(int a4, int a5, int a6)
{
    register int t0;

    t0 = 0x0;
    for (;;) {
        if ((*(int *)((((short)((((t0 << 1) + t0) << 2) << 2) + 0xC8169BC) + 0x4))) != 0) {
            t0 = (t0 + 0x1);
            if ((int)t0 >= (int)0x20) {
                break;
            }
            continue;
        }
        break;
    }
    if (t0 == 32) {
        return 0x0;
    }
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x4)) = 0x1;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x0)) = 0xC347384;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x1C)) = a4;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x20)) = a5;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x24)) = a6;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x8)) = 0xC15B51C;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x28)) = 0xC108764;
    *(unsigned int *)(((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)) + 0x2C)) = (0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2));
    SJRBF_Reset((0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2)));
    return (0xC8169BC + (short)((((t0 << 1) + t0) << 2) << 2));
}

